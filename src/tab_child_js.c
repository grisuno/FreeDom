/*
 * tab_child_js — the worker's script host: ES modules (spec/js_sandbox.md 7b),
 * data: scripts, stylesheet text and script evaluation.
 */

#define _GNU_SOURCE

#include "tab_internal.h"
#include "js_webgl.h"
#include "data_url.h"


/* --- ES module host (plan B6, spec/js_sandbox.md 7b) --- */

/* Resolves a module specifier against the importing module's URL. Relative
 * ("./", "../", "/") and absolute specifiers resolve like any subresource URL (https,
 * or a local file confined to its document's directory); a bare specifier needs an
 * import map, which is not supported: it fails (TypeError in the page). */
/* Plain URL resolution of ref against base (https, or a local file confined to its
 * document's directory): the resolver both the module loader and the import map use. */
static int tab_url_resolve(void *ctx, const char *base, const char *ref,
                           char *out, size_t outsz) {
    (void)ctx;
    if (base == NULL || ref == NULL) return -1;
    if (url_is_https(base)) return url_resolve_https(base, ref, out, outsz) == URL_OK ? 0 : -1;
    if (url_is_file(base)) return url_resolve_file(base, ref, out, outsz) == URL_OK ? 0 : -1;
    return -1;
}

static int tab_mod_resolve(void *host, const char *base, const char *spec,
                           char *out, size_t outsz) {
    child_state *cs = (child_state *)host;
    if (base == NULL || spec == NULL) return -1;
    /* A classic script's "base" is its display name ("inline #1", a file), not a URL: its base
     * URL is the document's (HTML 8.1.3.8), so a dynamic import() resolves against the page. A
     * base that IS a URL (a module, a data: URL) is left alone. */
    if (!url_has_scheme(base) && cs != NULL && cs->page_url != NULL) base = cs->page_url;
    /* A data: importer has no hierarchical base (RFC 2397): relative specifiers cannot join
     * against it, but an absolute one needs no base -- the document stands in for it. */
    if (du_is_data_url(base) && url_has_scheme(spec) && cs != NULL && cs->page_url != NULL)
        base = cs->page_url;
    if (du_is_data_url(spec)) {                    /* a data: module is its own URL */
        size_t n = strlen(spec);
        if (n >= outsz) return -1;
        memcpy(out, spec, n + 1);
        return 0;
    }
    /* The page's import map maps bare specifiers (spec/import_map.md); without one a
     * bare specifier fails, as in any browser. */
    if (cs != NULL && cs->imap != NULL)
        return im_resolve(cs->imap, base, spec, tab_url_resolve, NULL, out, outsz);
    int rel = (spec[0] == '/' || strncmp(spec, "./", 2) == 0 || strncmp(spec, "../", 3) == 0);
    if (!rel && !url_has_scheme(spec)) return -1;
    return tab_url_resolve(NULL, base, spec, out, outsz);
}

/* Loads a module's source through the trusted parent (TAG_SUBREQ: the full network
 * policy applies), only inside a TRUSTED load's network window, and only when it is
 * served as JavaScript. Anything else fails the import, never the page. */
static char *tab_mod_fetch(void *host, const char *url, size_t *len) {
    child_state *cs = (child_state *)host;
    *len = 0;
    if (du_is_data_url(url)) return data_script(url, len);   /* no network involved */
    if (!cs->last_net || !cs->net_active) return NULL;
    int st = 0;
    char *body = NULL, *ctype = NULL;
    size_t blen = 0;
    int fr = child_fetch(cs, "GET", url, NULL, 0, rqm_dest_line(RQM_MODULE), &st, &body, &blen, &ctype, NULL);
    if (fr != 0 || st < 200 || st >= 300 || !ctype_is_javascript(ctype)) {
        log_external_skip(&cs->log, "module", fr != 0 ? "blocked or failed" : "refused", url);
        free(body);
        free(ctype);
        return NULL;
    }
    free(ctype);
    *len = blen;
    return body;
}

/* Writes the history block of a response: [len][ops "K url\n"...][go:int32]
 * (spec/js_dom.md 7e). Empty when JS is absent. */
int write_history(int wfd, child_state *cs) {
    int go = 0;
    char *ops = (cs->js != NULL) ? jd_take_history(cs->js, &go) : NULL;
    size_t n = (ops != NULL) ? strlen(ops) : 0;
    if (n > TAB_MAX_HIST_BYTES) n = 0;      /* cannot happen (bounded ops): fail closed */
    int32_t g = (int32_t)go;
    int rc = (tab_write_full(wfd, &n, sizeof n) == 0
           && (n == 0 || tab_write_full(wfd, ops, n) == 0)
           && tab_write_full(wfd, &g, sizeof g) == 0) ? 0 : -1;
    free(ops);
    return rc;
}

/* The target's computed scroll-margin-top/bottom in px (spec/scroll_req.md 3), 0 when the
 * cascade cannot answer (fail-safe: no margin is the CSS initial value). */
void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom) {
    *top = 0.0;
    *bottom = 0.0;
    css_style st;
    double font_px = 0.0;
    int inherited = -1;
    if (child_computed_style(cs, h, &st, &font_px, &inherited) != 0) return;
    if (st.scroll_margin_top != CSS_LEN_UNSET && st.scroll_margin_top != CSS_LEN_AUTO)
        *top = (double)st.scroll_margin_top;
    if (st.scroll_margin_bottom != CSS_LEN_UNSET && st.scroll_margin_bottom != CSS_LEN_AUTO)
        *bottom = (double)st.scroll_margin_bottom;
}

/* The page's pending scroll request (spec/scroll_req.md): [SRQ_WIRE_N x int32] then, for
 * SRQ_ELEMENT, the target's anc_collect handles. The JS values are page data: anything out
 * of range is dropped here, and the parent re-checks the record anyway (srq_decode). The
 * document's focused element closes the block: [focus:dom_node_id]. */
int write_scroll(int wfd, child_state *cs) {
    double q[JD_SCROLL_N];
    srq_req r;
    memset(&r, 0, sizeof r);
    int32_t *hv = NULL;
    if (cs->js != NULL && jd_take_scroll(cs->js, q) && isfinite(q[0])) {
        int kind = (int)q[0];
        int beh = (isfinite(q[2]) && q[2] >= SRQ_AUTO && q[2] <= SRQ_SMOOTH) ? (int)q[2] : SRQ_AUTO;
        int blk = (isfinite(q[3]) && q[3] >= SRQ_START && q[3] <= SRQ_NEAREST) ? (int)q[3] : SRQ_START;
        if ((kind == SRQ_TO || kind == SRQ_BY) && !isnan(q[1])) {
            r.kind = kind;
            r.behavior = beh;
            r.y = q[1];
        } else if (kind == SRQ_ELEMENT && cs->idx != NULL && isfinite(q[4])
                   && q[4] > 0.0 && q[4] <= (double)INT32_MAX) {
            dom_node_id target = (dom_node_id)q[4];
            _Static_assert(sizeof(dom_node_id) == sizeof(int32_t), "handles travel as int32");
            hv = (int32_t *)calloc(ANC_MAX_HANDLES, sizeof *hv);
            size_t n = 0, nsub = 0;
            if (hv != NULL && dom_is_connected(cs->idx, target))
                n = anc_collect(cs->idx, target, (dom_node_id *)hv, ANC_MAX_HANDLES, &nsub);
            if (n > 0) {
                r.kind = SRQ_ELEMENT;
                r.behavior = beh;
                r.block = blk;
                r.n = n;
                r.nsub = nsub;
                child_scroll_margins(cs, target, &r.margin_top, &r.margin_bottom);
            }
        }
    }
    dom_node_id focus = (cs->js != NULL) ? jd_focus_node(cs->js) : DOM_NODE_NONE;
    int32_t rec[SRQ_WIRE_N];
    srq_encode(&r, rec);
    int rc = (tab_write_full(wfd, rec, sizeof rec) == 0
              && (r.n == 0 || tab_write_full(wfd, hv, r.n * sizeof *hv) == 0)
              && tab_write_full(wfd, &focus, sizeof focus) == 0) ? 0 : -1;
    free(hv);
    return rc;
}

static int css_text_put(css_text *t, const char *s, size_t n) {
    if (n == 0) return 0;
    if (n > TAB_MAX_EXTERN_CSS || t->n > TAB_MAX_EXTERN_CSS - n) return -1;
    if (t->n + n + 1 > t->cap) {
        size_t want = (t->cap < 4096) ? 4096 : t->cap * 2;
        if (want < t->n + n + 1) want = t->n + n + 1;
        char *g = (char *)realloc(t->p, want);
        if (g == NULL) return -1;
        t->p = g;
        t->cap = want;
    }
    memcpy(t->p + t->n, s, n);
    t->n += n;
    t->p[t->n] = '\0';
    return 0;
}

static int css_text_emit(void *ctx, const char *s, size_t n) {
    return css_text_put((css_text *)ctx, s, n);
}

/* GETs one stylesheet through the trusted parent (TAG_SUBREQ: the full network
 * policy applies) and accepts it only as a 2xx CSS body. Returns the owned body or
 * NULL (logged). */
static char *child_get_sheet(child_state *cs, const char *kind, const char *url, size_t *len) {
    int st = 0;
    char *body = NULL, *ctype = NULL;
    size_t blen = 0;
    *len = 0;
    int fr;
    if (du_is_data_url(url)) {          /* the sheet is in the URL: nothing to ask the parent for */
        char mime[128];
        uint8_t *bytes = NULL;
        fr = (du_decode(url, mime, sizeof mime, &bytes, &blen) == DU_OK
              && (ctype = strdup(mime)) != NULL) ? 0 : -1;
        body = (char *)bytes;
        st = 200;
    } else {
        fr = child_fetch(cs, "GET", url, NULL, 0, rqm_dest_line(RQM_STYLE), &st, &body, &blen, &ctype, NULL);
    }
    if (fr != 0 || st < 200 || st >= 300 || !ctype_is_css(ctype)) {
        char why[96];
        int why_r;
        if (fr != 0)
            why_r = snprintf(why, sizeof why, "blocked or failed");
        else
            why_r = snprintf(why, sizeof why, "refused (status %d, type %s)",
                             st, (ctype != NULL && ctype[0] != '\0') ? ctype : "none");
        if (why_r < 0 || (size_t)why_r >= sizeof why) why[sizeof why - 1] = '\0';
        log_external_skip(&cs->log, kind, why, url);
        free(body);
        free(ctype);
        return NULL;
    }
    free(ctype);
    *len = blen;
    return body;
}

/* Replaces t with "<open>t\n<close>" for cond's layer/supports/media wrapper.
 * A stray '}' or an open comment would close the wrapper early and leak rules
 * past their gate: strays are repaired first, an unterminated comment or string fails.
 * Returns 0, or -1. */
static int css_text_wrap(css_text *t, const ci_import *cond) {
    char open[3 * CI_COND_MAX + 64], close[8];
    if (ci_wrap(cond, open, sizeof open, close, sizeof close) != 0) return -1;
    if (open[0] == '\0') return 0;
    /* An author's stray '}' or unclosed block is repaired the way the parser recovers
     * (ci_repair_braces), never allowed to close the wrapper; only an unterminated
     * comment or string still drops the sheet. */
    size_t missing = 0;
    if (t->p != NULL && ci_repair_braces(t->p, t->n, &missing) != 0) return -1;
    for (; missing > 0; --missing)
        if (css_text_put(t, "}", 1) != 0) return -1;
    if (!ci_balanced(t->p != NULL ? t->p : "", t->n)) return -1;
    css_text w = { NULL, 0, 0 };
    if (css_text_put(&w, open, strlen(open)) != 0 || css_text_put(&w, t->p, t->n) != 0
        || css_text_put(&w, "\n", 1) != 0 || css_text_put(&w, close, strlen(close)) != 0) {
        free(w.p);
        return -1;
    }
    free(t->p);
    *t = w;
    return 0;
}

/* Writes into out the sheet's @import tree (spec/css_import.md) -- each imported
 * sheet fetched like a <link>, expanded recursively and wrapped in its
 * layer/supports/media condition -- followed by the sheet's own text when
 * with_body. base is the sheet's URL (imports resolve against it). *left bounds the
 * imports followed per load. Returns 0, or -1 when out would overflow (the caller
 * drops the sheet whole). */
static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,
                        int depth, int with_body, int *left, css_text *out) {
    ci_import *ims = (blen > 0) ? (ci_import *)calloc(CI_MAX_PER_SHEET, sizeof *ims) : NULL;
    size_t n = (ims != NULL) ? ci_scan(body, blen, ims, CI_MAX_PER_SHEET) : 0;
    int rc = 0;
    for (size_t i = 0; i < n && rc == 0; i++) {
        char url[CI_URL_MAX];
        if (*left <= 0 || depth >= CI_MAX_DEPTH) {
            log_external_skip(&cs->log, "@import", "dropped (import bound)", ims[i].url);
            continue;
        }
        --*left;
        const char *target = ims[i].url;
        if (base != NULL && tab_url_resolve(NULL, base, ims[i].url, url, sizeof url) == 0)
            target = url;
        size_t clen = 0;
        char *cbody = child_get_sheet(cs, "@import", target, &clen);
        if (cbody == NULL) continue;
        css_text sub = { NULL, 0, 0 };
        if (sheet_expand(cs, target, cbody, clen, depth + 1, 1, left, &sub) != 0
            || css_text_wrap(&sub, &ims[i]) != 0) {
            log_external_skip(&cs->log, "@import", "dropped (unbalanced or over budget)", target);
        } else {
            size_t mark = out->n;
            if (css_text_put(out, sub.p, sub.n) != 0 || css_text_put(out, "\n", 1) != 0) {
                out->n = mark;                          /* never a half-written wrapper */
                if (out->p != NULL) out->p[mark] = '\0';
                log_external_skip(&cs->log, "@import", "dropped (over budget)", target);
            }
        }
        free(sub.p);
        free(cbody);
    }
    free(ims);
    /* A relative url() names a file next to the SHEET (CSS Values 4 4.5.1); the
     * sheets are joined into one text and the image gate only knows the page, so
     * the references are made absolute here, against this sheet's own URL. */
    if (with_body) {
        int put = (base != NULL)
            ? ci_rebase_urls(body, blen, base, tab_url_resolve, NULL, css_text_emit, out)
            : css_text_put(out, body, blen);
        if (put != 0) rc = -1;
    }
    return rc;
}

/* Appends one expanded sheet to cs->extern_css, newline-terminated, or drops it
 * whole (fail closed, never truncated mid-rule). */
static void extern_css_append(child_state *cs, const css_text *t, const char *src) {
    if (t->n == 0) return;
    if (t->n > TAB_MAX_EXTERN_CSS || cs->extern_css_len > TAB_MAX_EXTERN_CSS - t->n - 1) {
        log_external_skip(&cs->log, "stylesheet", "dropped (over budget)", src);
        return;
    }
    char *grown = (char *)realloc(cs->extern_css, cs->extern_css_len + t->n + 2);
    if (grown == NULL) return;
    cs->extern_css = grown;
    memcpy(cs->extern_css + cs->extern_css_len, t->p, t->n);
    cs->extern_css_len += t->n;
    cs->extern_css[cs->extern_css_len++] = '\n';
    cs->extern_css[cs->extern_css_len] = '\0';
}

/* Fetches the page's <link rel=stylesheet> sheets through the trusted parent
 * (TAG_SUBREQ; the confined worker never touches a socket) and accumulates the
 * accepted bodies into cs->extern_css, newline-separated, in document order, each
 * preceded by its @import tree; then the @import trees of the inline <style>
 * sheets (their own text is read from the DOM by page_view). Every failure is
 * fail-open for the PAGE (the sheet is skipped with a Freebug warn and the load
 * continues) and fail-closed for the SHEET (status non-2xx, non-CSS Content-Type
 * or over-budget bodies are never parsed). Caller opens the net window
 * (cs->net_active). */
static void child_fetch_stylesheets(child_state *cs) {
    size_t nlinks = 0;
    int left = CI_MAX_PER_PAGE;
    hp_stylesheet *links = hp_extract_stylesheets(cs->doc, &nlinks);
    for (size_t i = 0; i < nlinks; i++) {
        const char *raw = links[i].href;
        /* <link media> is a media query list: wrapped like an @import so the
         * parser's own gate decides with the render width (spec/css_import.md). */
        ci_import cond;
        memset(&cond, 0, sizeof cond);
        int lm = ci_link_media(links[i].media,
                               links[i].media != NULL ? strlen(links[i].media) : 0,
                               cond.media, sizeof cond.media);
        if (lm == CI_LM_SKIP) {
            log_external_skip(&cs->log, "stylesheet", "dropped (media not wrappable)", raw);
            continue;
        }
        char abs[CI_URL_MAX];
        const char *base = raw;
        if (cs->page_url != NULL
            && tab_url_resolve(NULL, cs->page_url, raw, abs, sizeof abs) == 0)
            base = abs;
        size_t blen = 0;
        char *body = child_get_sheet(cs, "stylesheet", base, &blen);
        if (body == NULL) continue;
        css_text t = { NULL, 0, 0 };
        if (blen > 0 && sheet_expand(cs, base, body, blen, 0, 1, &left, &t) == 0
            && (lm != CI_LM_WRAP || css_text_wrap(&t, &cond) == 0))
            extern_css_append(cs, &t, raw);
        else if (blen > 0)
            log_external_skip(&cs->log, "stylesheet", "dropped (over budget or unbalanced)", raw);
        free(t.p);
        free(body);
    }
    hp_free_stylesheets(links, nlinks);

    size_t nst = (cs->idx != NULL) ? dom_get_by_tag(cs->idx, "style", NULL, 0) : 0;
    dom_node_id *st = (nst > 0) ? (dom_node_id *)calloc(nst, sizeof *st) : NULL;
    if (st != NULL) nst = dom_get_by_tag(cs->idx, "style", st, nst); else nst = 0;
    for (size_t i = 0; i < nst && left > 0; i++) {
        size_t tl = 0;
        const char *txt = dom_text_content(cs->idx, st[i], &tl);
        if (txt == NULL || tl == 0) continue;
        css_text t = { NULL, 0, 0 };
        if (sheet_expand(cs, cs->page_url, txt, tl, 0, 0, &left, &t) == 0)
            extern_css_append(cs, &t, "inline <style> @import");
        free(t.p);
    }
    free(st);
}

/*
 * The pre-script view, rebuilt on demand. It used to be built eagerly before every script run
 * (a full second cascade, ~55 ms on Wikipedia and far more on a design-system page) only to be
 * thrown away unless the scripts shrank the DOM. It is now rebuilt from the page SOURCE, after
 * the fact, and only when the DOM lost elements: a fresh parse plus the same native video
 * extraction is exactly the pre-script tree, and node ids are document-order so the view agrees
 * with the live index. Returns NULL on any failure (the caller keeps the post-script view).
 */
static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,
                                     const char *page_url, int run_js, int reader,
                                     int prefers_dark) {
    hp_config cfg = hp_config_default();
    cfg.strip_scripts = run_js ? 0 : 1;
    cfg.scripting = run_js ? 1 : 0;
    hp_document *doc = NULL;
    if (hp_parse(html, len, &cfg, &doc) != HP_OK) return NULL;
    dom_index *idx = NULL;
    if (dom_build(doc, &idx) != DOM_OK) { hp_document_free(doc); return NULL; }
    size_t nscripts = 0;
    hp_script *scripts = hp_extract_script_list(doc, &nscripts);
    if (nscripts > 0) {
        const char **texts = (const char **)calloc(nscripts, sizeof(char *));
        size_t *lens = (size_t *)calloc(nscripts, sizeof(size_t));
        if (texts != NULL && lens != NULL) {
            for (size_t i = 0; i < nscripts; i++) { texts[i] = scripts[i].text; lens[i] = scripts[i].len; }
            (void)jd_video_from_scripts(idx, texts, lens, nscripts, page_url);
        }
        free(texts);
        free(lens);
    }
    hp_free_scripts(scripts, nscripts);
    pv_view *view = NULL;
    if (pv_build_cq(doc, run_js, reader, prefers_dark, cs->extern_css, cs->extern_css_len,
                        cs->last_viewport_w, child_sheets(cs), child_cq(cs), &view) != PV_OK) view = NULL;
    dom_free(idx);
    hp_document_free(doc);
    return view;
}

/* TAG_PREVIEW: what the page looks like before its scripts, when running them may take long. */
static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n) {
    size_t bytes = 0;
    int slow = 0;
    for (size_t i = 0; i < n && !slow; ++i) {
        bytes += scripts[i].len;
        slow = scripts[i].src != NULL || bytes >= FC_PREVIEW_SCRIPT_BYTES;
    }
    if (!cs->preview || !slow) return;
    pv_view *v = NULL;
    if (pv_build_live(cs->doc, cs->last_run_js, cs->last_reader, cs->last_prefers_dark,
                      cs->extern_css, cs->extern_css_len, cs->last_viewport_w, child_sheets(cs),
                      child_cq(cs), &(pv_node_ids){ child_node_id, cs }, &v) != PV_OK) return;
    size_t tl = 0;
    char *title = hp_get_title(cs->doc, &tl);
    if (title == NULL) tl = 0;
    uint8_t tag = TAG_PREVIEW;
    (void)(tab_write_full(wfd, &tag, 1) == 0 && tab_write_full(wfd, &tl, sizeof tl) == 0
           && (tl == 0 || tab_write_full(wfd, title, tl) == 0) && write_view(wfd, v) == 0);
    hp_free(title);
    pv_free(v);
}

void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,
                              int run_js, int net, int reader, int prefers_dark,
                              int css, int viewport_w, const char *page_url,
                              const char *cookies, const char *storage, size_t storage_len) {
    double ph0 = prof_now_ms(), ph = ph0;
    cs->last_run_js = run_js;
    cs->last_net = net;
    cs->last_reader = reader;
    cs->last_prefers_dark = prefers_dark;
    if (!(net && run_js)) viewport_w = PV_VIEWPORT_W(viewport_w);   /* the real height is identity */
    cs->last_viewport_w = viewport_w;

    char  *title = NULL, *text = NULL;
    size_t tl = 0, xl = 0;
    pv_view *view = NULL;
    char navbuf[LN_MAX_TARGET];
    navbuf[0] = '\0';
    int32_t nav_replace = 0;
    int ok = (child_load(cs, html, len, run_js, net, page_url) == 0);
    prof_lap("child-load", &ph);
    free(cs->page_url);
    cs->page_url = (page_url != NULL && page_url[0] != '\0') ? strdup(page_url) : NULL;
    if (ok && run_js) js_set_module_host(cs->js, tab_mod_resolve, tab_mod_fetch, cs);
    /* Enable + seed document.cookie ONLY for a trusted host (net => allow.conf AND
     * js.conf). Untrusted stays a no-op jar (Zero Knowledge). The cookie bytes are a
     * JS string value, never interpolated into source. */
    if (ok && net && cookies != NULL)       /* an empty seed still ENABLES the jar */
        (void)jd_set_cookies(cs->js, cookies);
    /* In-memory localStorage (spec/web_storage.md): trusted host only, seeded from
     * the parent's store for this origin before any script runs. */
    if (ok && net && run_js) (void)jt_enable_storage(cs->js, storage, storage_len);
    if (ok && css) {
        /* External stylesheets (Hito 27) come before the scripts, as a browser
         * fetches them. Independent of run_js: author CSS needs no JS. The parent
         * gates each frame on ITS OWN css grant (GET only), so this window adds
         * nothing a compromised worker could not already request. */
        cs->net_active = 1;
        child_fetch_stylesheets(cs);
        cs->net_active = 0;
        prof_lap("stylesheets", &ph);
    }
    /* Extract inline scripts BEFORE the preserve_view snapshot, so the native
     * video data scanner can read their text and create <iframe> elements in the
     * Lexbor tree while it is still uncorrupted by jQuery's DOM support tests.
     * The iframes are captured by the preserve_view snapshot, survive the jQuery
     * corruption fallback, and are later fetched by jd_process_iframes(). */
    size_t nscripts = 0;
    hp_script *scripts = NULL;
    if (ok) {
        scripts = hp_extract_script_list(cs->doc, &nscripts);
        prof_lap("script-list", &ph);
        /* Native (non-JS) extraction of video data from inline scripts: scan for
         * `video[N]='<iframe src=...>'` or `video_data='<iframe src=...>'` and
         * create <iframe> elements in the DOM. This runs BEFORE JS execution, so
         * the iframes are already in the Lexbor tree when the preserve_view
         * snapshot is taken. The JS shim (jd_inject_video_shim) remains as a
         * fallback for pages whose video data is populated by executed scripts. */
        if (nscripts > 0 && cs->idx != NULL) {
            const char **texts = (const char **)calloc(nscripts, sizeof(char *));
            size_t *lens = (size_t *)calloc(nscripts, sizeof(size_t));
            if (texts != NULL && lens != NULL) {
                for (size_t i = 0; i < nscripts; i++) {
                    texts[i] = scripts[i].text;
                    lens[i] = scripts[i].len;
                }
                (void)jd_video_from_scripts(cs->idx, texts, lens, nscripts, page_url);
            }
            free(texts);
            free(lens);
        }
    }
    /* Pre-script DOM snapshot: build the view BEFORE scripts run, for a
     * fallback when the post-script view is smaller (jQuery's DOM support
     * tests can corrupt Lexbor's sibling pointers). The snapshot wins when
     * it has more blocks -- and now includes the <iframe> elements created
     * by the native video extractor above, so video blocks survive the
     * fallback. */
    prof_lap(run_js ? "video-scan[js]" : "video-scan[nojs]", &ph);
    /* Only scripts can corrupt the DOM, so the fallback exists only when some will run. It is NOT
     * built here: the element count is the cheap tripwire (a sibling-pointer corruption or a
     * removal makes the traversal see fewer elements), and the view is rebuilt from the source
     * only if the count dropped (child_prescript_view). */
    size_t pre_elems = (ok && run_js && nscripts > 0) ? hp_element_count(cs->doc) : 0;
    if (ok && run_js) {
        /* window.open exists only for a trusted host (plan B4c); installed before the
         * scripts so feature detection sees it. */
        if (net) { if (viewport_w > 0) (void)jt_viewport_hint(cs->js, PV_VIEWPORT_W(viewport_w), PV_VIEWPORT_H(viewport_w));
                     (void)jt_enable_open(cs->js); prof_lap("en-open", &ph);
                     (void)jt_enable_ws(cs->js); prof_lap("en-ws", &ph);
                     (void)jt_enable_frames(cs->js, cs->frame_id);
                     if (cs->frame_names[0] != '\0')
                         (void)jt_ws_event(cs->js, 0, JT_WSE_FRAME_MSG, 0, cs->frame_names, strlen(cs->frame_names));
                     prof_lap("en-frames", &ph);
                     (void)jt_enable_windows(cs->js, cs->frame_id == 0 && cs->has_opener);
                     (void)jw_install(cs->js); prof_lap("en-wasm", &ph);
                     (void)jt_enable_worker(cs->js); prof_lap("en-worker", &ph);
                     (void)jt_enable_observers(cs->js); prof_lap("en-observers", &ph);
                     (void)jd_set_computed(cs->js, child_computed, cs); }
        /* Last install step, before any page script: the host surface describes itself as a
         * native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */
        (void)jc_install(cs->js, net);   /* 2D canvas; script images on a trusted page */
        if (net) (void)jm_install(cs->js, child_media_frames, cs);   /* <video>/<audio> that load (spec/media_probe.md) */
        prof_lap("en-canvas", &ph);
        if (net && cs->webgl) (void)jgl_install(cs->js, child_gl_exec, cs);   /* spec/webgl.md */
        prof_lap("en-webgl", &ph);
        (void)jn_seal(cs->js);
        prof_lap("js-seal", &ph);
        child_send_preview(wfd, cs, scripts, nscripts);
        prof_lap("preview", &ph);
        /* Open the network window: XHR/fetch (if installed) may now reach the parent.
         * Closed again before deriving the view so a later REPL eval cannot use it. */
        cs->net_active = 1;
        /* Execute the page's inline scripts in the sandboxed context, THEN derive
         * the view, so DOM mutations (document.title / textContent) are reflected.
         * Each <script> is run as its own program, exactly as a browser does: an
         * uncaught error in one is surfaced to the Freebug console but does NOT abort
         * the others (concatenating them would let the first failure kill them all --
         * the root cause of "loads nothing" on script-heavy pages). A single page-wide
         * wall-clock budget is shared across every script and the synthetic load/timer
         * pump, so isolating scripts never multiplies the cap. The DOM bridge is
         * read-mostly (safe mutators), so a script cannot corrupt the tree. */
        /* scripts/nscripts extracted above; reuse the same arrays */
        /* Trusted hosts (allow.conf AND js.conf) get a larger JS budget: they
         * load heavier libraries (jQuery, Bootstrap, etc.) that need more time.
         * Untrusted hosts get the default budget (1s) to limit abuse. */
        prof_lap("js-enable", &ph);
        uint64_t total_budget = net ? FC_TRUSTED_JS_BUDGET_MS : JS_DEFAULT_TIME_BUDGET;
        struct timespec t0;
        clock_gettime(CLOCK_MONOTONIC, &t0);
        /* R7: three-pass execution — sync first, async second, deferred last.
         * Each pass shares the same page-wide budget. When both async and defer
         * are present, async wins per HTML spec (handled during extraction). */
        /* The first <script type=importmap> governs every module specifier of the page
         * (spec/import_map.md); it is data, never executed. */
        for (size_t i = 0; i < nscripts && cs->imap == NULL; i++)
            if (scripts[i].importmap && scripts[i].text != NULL && cs->page_url != NULL)
                cs->imap = im_parse(scripts[i].text, scripts[i].len, cs->page_url,
                                    tab_url_resolve, NULL);
        /* FREEDOM_JS_PRELUDE=file.js (read before the worker confined itself, see child main): a
         * debugging prelude evaluated before any page script, so a real site can be instrumented
         * (wrap fetch, trace events) without a local copy that would change its origin. */
        if (cs->prelude_len > 0) {
            js_result pr;
            memset(&pr, 0, sizeof pr);
            (void)js_eval_named(cs->js, cs->prelude, cs->prelude_len, "<prelude>", &pr);
            js_result_free(&pr);
        }
        /* Document line of each inline script, found in document order (hp_line_of). */
        size_t *slines = (size_t *)calloc(nscripts > 0 ? nscripts : 1, sizeof *slines);
        if (slines != NULL) {
            size_t script_from = 0;
            for (size_t i = 0; i < nscripts; i++)
                if (scripts[i].src == NULL && scripts[i].text != NULL)
                    slines[i] = hp_line_of(html, len, scripts[i].text, scripts[i].len, &script_from);
        }
        for (int pass = 0; pass < 3; ++pass) {
        for (size_t i = 0; i < nscripts; i++) {
            if (pass == 0 && (scripts[i].defer || scripts[i].async)) continue; /* first pass: sync only */
            if (pass == 1 && !scripts[i].async) continue;  /* second pass: async only */
            if (pass == 2 && !scripts[i].defer) continue;   /* third pass: deferred only */
            uint64_t rem = budget_remaining_ms(&t0, total_budget);
            if (rem == 0) break; /* page JS budget spent; stop running scripts */
            js_set_time_budget(cs->js, rem);
            const char *code = scripts[i].text;
            size_t code_len  = scripts[i].len;
            char  *ext_body  = NULL;
            /* Module policy by trust (plan B6): a host that can load modules (net)
             * skips the nomodule fallbacks, as a module-capable browser does; one that
             * cannot skips EXTERNAL modules and runs the author's nomodule fallback. */
            if (scripts[i].importmap) continue;          /* data, parsed above */
            if (scripts[i].nomodule && net) continue;
            int is_data = (scripts[i].src != NULL && du_is_data_url(scripts[i].src));
            if (scripts[i].module && scripts[i].src != NULL && !net && !is_data) {
                log_external_skip(&cs->log, "module",
                    "skipped (host not granted network)", scripts[i].src);
                continue;
            }
            /* Name each script so an uncaught error in it reports a meaningful
             * "file": inline ones by document position, external ones by src. A
             * module is named by its absolute URL: that is its import.meta.url and
             * the base its own imports resolve against. */
            char sname[URL_MAX_LEN];
            int sline = 1;
            if (scripts[i].module) {
                if (scripts[i].src != NULL) {
                    /* A script's src is a URL (relative paths included), never a module
                     * specifier: "main.mjs" is fine and the import map does not apply. */
                    int named;
                    if (is_data) {
                        /* The body comes from the attribute itself: a data: module may be
                         * longer than any URL buffer (reddit ships one > 8 KiB). Its name is
                         * the URL when it fits, else a per-script synthetic data: name. */
                        int r = snprintf(sname, sizeof sname, "%s", scripts[i].src);
                        if (r < 0 || (size_t)r >= sizeof sname)
                            snprintf(sname, sizeof sname, "data:text/javascript,/*module-%zu*/", i);
                        ext_body = data_script(scripts[i].src, &code_len);
                        named = 1;
                    } else {
                        named = cs->page_url != NULL
                             && tab_url_resolve(NULL, cs->page_url, scripts[i].src, sname, sizeof sname) == 0;
                        if (named) ext_body = tab_mod_fetch(cs, sname, &code_len);
                    }
                    if (!named || ext_body == NULL) {
                        log_external_skip(&cs->log, "module", "unresolvable or refused",
                                          scripts[i].src);
                        continue;
                    }
                    code = ext_body;
                } else {
                    int sn_r = snprintf(sname, sizeof sname, "%s",
                                        cs->page_url != NULL ? cs->page_url : "inline module");
                    if (sn_r < 0 || (size_t)sn_r >= sizeof sname) sname[sizeof sname - 1] = '\0';
                }
            } else if (scripts[i].src != NULL) {
                /* External <script src> (Hito 24 EXT): runs ONLY for a doubly-trusted
                 * host (allow.conf AND js.conf => net). The confined worker has no
                 * socket; the bytes come from the TRUSTED parent via the same
                 * TAG_SUBREQ channel as XHR, under the full network policy. Every
                 * failure below is fail-closed: the script simply does not run and
                 * the load continues. */
                if (is_data) {
                    ext_body = data_script(scripts[i].src, &code_len);
                    if (ext_body == NULL) {
                        log_external_skip(&cs->log, "script", "data: URL not JavaScript or malformed",
                                          "data:");
                        continue;
                    }
                    code = ext_body;
                    int sn_r = snprintf(sname, sizeof sname, "inline data: #%zu", i + 1);
                    if (sn_r < 0 || (size_t)sn_r >= sizeof sname) sname[sizeof sname - 1] = '\0';
                    goto run_script;
                }
                if (!net) {
                    log_external_skip(&cs->log, "script",
                        "skipped (host not granted network)", scripts[i].src);
                    continue;
                }
                /* <script async src>: never blocks the scripts after it (HTML 4.12.1). It goes
                 * through the dynamic-script loader -- the same gated deferred fetch as XHR --
                 * and runs when it lands, before `load` if it lands within the plazo. */
                if (pass == 1 && cs->net_active && child_start_parser_async(cs, scripts[i].src) == 0)
                    continue;
                int st = 0;
                size_t blen = 0;
                char *ctype = NULL;
                int fr = child_fetch(cs, "GET", scripts[i].src, NULL, 0, rqm_dest_line(RQM_SCRIPT),
                                     &st, &ext_body, &blen, &ctype, NULL);
                if (fr != 0 || st < 200 || st >= 300 || !ctype_is_javascript(ctype)) {
                    char why[96];
                    int why_r;
                    if (fr != 0)
                        why_r = snprintf(why, sizeof why, "blocked or failed");
                    else
                        why_r = snprintf(why, sizeof why, "refused (status %d, type %s)",
                                         st, (ctype != NULL && ctype[0] != '\0') ? ctype : "none");
                    if (why_r < 0 || (size_t)why_r >= sizeof why) why[sizeof why - 1] = '\0';
                    log_external_skip(&cs->log, "script", why, scripts[i].src);
                    free(ext_body);
                    free(ctype);
                    continue;
                }
                free(ctype);
                code = ext_body;
                code_len = blen;
                int sn_r = snprintf(sname, sizeof sname, "%s", scripts[i].src);
                if (sn_r < 0 || (size_t)sn_r >= sizeof sname) sname[sizeof sname - 1] = '\0';
            } else {
                /* An inline classic script is the document's code: named by its URL and
                 * numbered by its lines, as a browser reports a frame of it. */
                size_t at = slines != NULL ? slines[i] : 0;
                int sn_r = (page_url != NULL && page_url[0] != '\0' && at > 0 && at < 1000000)
                    ? snprintf(sname, sizeof sname, "%s", page_url)
                    : snprintf(sname, sizeof sname, "inline #%zu", i + 1);
                if (sn_r < 0 || (size_t)sn_r >= sizeof sname) {
                    sn_r = snprintf(sname, sizeof sname, "inline #%zu", i + 1);
                    if (sn_r < 0 || (size_t)sn_r >= sizeof sname) sname[sizeof sname - 1] = '\0';
                } else if (page_url != NULL && strcmp(sname, page_url) == 0) {
                    sline = (int)at;
                }
            }
        run_script:
            /* HTML: document.currentScript is null while a MODULE runs. */
            if (scripts[i].module) js_set_current_script(cs->js, NULL, NULL);
            else js_set_current_script(cs->js, scripts[i].src != NULL ? scripts[i].src : "",
                                       scripts[i].type);
            js_result r;
            memset(&r, 0, sizeof r);
            struct timespec pt0, pt1;
            if (getenv("FREEDOM_JS_PROFILE") != NULL) {   /* selector counters on (idempotent) */
                const char *pm = getenv("FREEDOM_JS_PROFILE");
                if (pm[0] == '2') js_profile_enable(cs->js);
                if (pm[0] == '3') js_throws_enable(cs->js);
                static const char on[] = "if(!__selProf)__selProf=Object.create(null);0";
                js_result pr0;
                memset(&pr0, 0, sizeof pr0);
                (void)js_eval(cs->js, on, sizeof on - 1, &pr0);
                js_result_free(&pr0);
            }
            clock_gettime(CLOCK_MONOTONIC, &pt0);
            js_status es = scripts[i].module
                ? js_eval_module(cs->js, code, code_len, sname, &r)
                : js_eval_named_at(cs->js, code, code_len, sname, sline, &r);
            clock_gettime(CLOCK_MONOTONIC, &pt1);
            /* FREEDOM_JS_PROFILE=1: wall time of each script's evaluation (module graphs
             * count their evaluation, not their fetch) into the Freebug console. */
            if (getenv("FREEDOM_JS_PROFILE") != NULL) {
                long ms = (long)((pt1.tv_sec - pt0.tv_sec) * 1000 + (pt1.tv_nsec - pt0.tv_nsec) / 1000000);
                char pl[320];
                int pn = snprintf(pl, sizeof pl, "js-profile %ld ms %zu B %s", ms, code_len, sname);
                if (pn > 0 && (size_t)pn < sizeof pl) fb_buffer_push(&cs->log, FB_INFO, pl, (size_t)pn);
            }
            /* A native throw carries no stack location: name the script that ran, so
             * the console still says WHERE (a module's URL, "inline #n", a src). */
            if (es != JS_OK && r.is_exception && r.value != NULL)
                fb_buffer_push_loc(&cs->log, FB_ERROR, r.value, r.value_len,
                                   r.file != NULL ? r.file : sname, r.line, r.col);
            else if (es != JS_OK && !r.is_exception) {
                /* A script the engine REFUSED (over the source cap, out of memory) never ran:
                 * say so, or the page just silently never starts (a 10 MB bundle did). */
                char why[320];
                int wn = snprintf(why, sizeof why, "script not run (%s, %zu bytes): %s",
                                  es == JS_ERR_TOO_LARGE ? "over the source limit"
                                  : es == JS_ERR_OOM ? "out of memory" : "engine refused it",
                                  code_len, sname);
                if (wn > 0 && (size_t)wn < sizeof why) fb_buffer_push(&cs->log, FB_ERROR, why, (size_t)wn);
            }
            js_result_free(&r);
            js_set_current_script(cs->js, NULL, NULL);
            free(ext_body);
            /* Drain promise microtasks queued by this script (e.g. fetch().then),
             * so continuations run before the next script / view derivation. */
            (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
            /* Custom elements: upgrade what this script defined, run the lifecycle. */
            jd_flush_custom_elements(cs->js);
            (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
        }
        } /* pass loop: sync first, then deferred */
        free(slines);
        hp_free_scripts(scripts, nscripts);
        prof_lap("js-run", &ph);
        /* Async scripts (and the page's own early XHR) that land within the plazo run before
         * DOMContentLoaded/load, as they mostly would in a browser; both drains share it. */
        struct timespec settle0;
        clock_gettime(CLOCK_MONOTONIC, &settle0);
        child_net_drain(cs, FC_NET_LOAD_SETTLE_MS);
        /* Fire synthetic DOMContentLoaded/load handlers + flush queued timers once
         * (bounded; not a real event loop), so onload-wrapped code runs -- under the
         * same remaining page budget. */
        uint64_t rem = budget_remaining_ms(&t0, total_budget);
        if (rem > 0) {
            js_set_time_budget(cs->js, rem);
            static const char fire[] = "if(typeof __fireDeferred==='function')__fireDeferred();";
            js_result fr;
            memset(&fr, 0, sizeof fr);
            (void)js_eval(cs->js, fire, sizeof fire - 1, &fr);
            js_result_free(&fr);
            (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS); /* drain deferred promise jobs */
        }
        /* Deferred XHR/fetch: the parent ran them in parallel; settle what arrives in time
         * before the first view, the rest lands on later ticks. */
        {
            struct timespec settle1;
            clock_gettime(CLOCK_MONOTONIC, &settle1);
            long used = (long)((settle1.tv_sec - settle0.tv_sec) * 1000L
                               + (settle1.tv_nsec - settle0.tv_nsec) / 1000000L);
            child_net_drain(cs, used < FC_NET_LOAD_SETTLE_MS ? (int)(FC_NET_LOAD_SETTLE_MS - used) : 0);
        }
        /* Inject the video shim if the page defines `video[]` / `video_data`
         * (e.g. jkanime.net whose video_min.js is 404). It creates <iframe>
         * elements from the array, which the next step fetches and scans. */
        if (cs->js != NULL && getenv("FREEDOM_JS_PROFILE") != NULL) {
            char hot[16384];
            if (js_profile_report(cs->js, hot, sizeof hot, 14) > 0)
                fb_buffer_push(&cs->log, FB_INFO, hot, strlen(hot));
            if (js_throws_report(cs->js, hot, sizeof hot, 20) > 0)
                fb_buffer_push(&cs->log, FB_INFO, hot, strlen(hot));
            static const char rep[] = "typeof __selReport==='function'?__selReport():''";
            js_result pr;
            memset(&pr, 0, sizeof pr);
            js_set_time_budget(cs->js, 2000);   /* the page may have spent the whole budget */
            if (js_eval(cs->js, rep, sizeof rep - 1, &pr) == JS_OK && pr.value != NULL && pr.value_len > 0)
                fb_buffer_push(&cs->log, FB_INFO, pr.value, pr.value_len);
            js_result_free(&pr);
        }
        prof_lap("js-fire-drain", &ph);
        if (cs->js != NULL)
            jd_inject_video_shim(cs->js);
        prof_lap("video-shim", &ph);
        /* Process any <iframe src=...> elements created by the page's scripts
         * (including via innerHTML= or the video shim above). Fetch the iframe
         * content (same-origin fetches through the trusted parent), scan for
         * video URLs (.m3u8), and create <video> elements in the DOM for any
         * found. */
        if (cs->idx != NULL && !cs->live_frames)
            jd_process_iframes(cs->js, cs->idx, child_fetch, cs);
        /* Close the network window: no XHR/fetch outside the load script phase. */
        cs->net_active = 0;
        /* Every later task (timer, handler, REPL) gets its own budget: Firefox's slow-script
         * threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */
        js_set_time_budget(cs->js, cs->last_net ? (uint64_t)FC_TRUSTED_TASK_BUDGET_MS : JS_DEFAULT_TIME_BUDGET);
        /* Capture any navigation the script requested (location.href=/assign/replace/
         * reload). Raw and unresolved: the parent gates it (Zero Trust). */
        int rep = 0;
        (void)jd_take_nav_request(cs->js, navbuf, sizeof navbuf, &rep);
        nav_replace = rep ? 1 : 0;
    } else if (scripts != NULL) {
        /* Scripts were extracted for native video extraction but not executed
         * (run_js == 0). Free them explicitly since hp_free_scripts is inside
         * the run_js branch above. */
        hp_free_scripts(scripts, nscripts);
    }
    if (ok) {
        if (cs->js != NULL) jd_flush_custom_elements(cs->js);
        prof_lap("scripts", &ph);
        title = hp_get_title(cs->doc, &tl);
        text  = hp_extract_text(cs->doc, &xl);
        prof_lap("extract-text", &ph);
        double pt2 = prof_now_ms();
        uint64_t gen_at_build = dom_mutation_count(cs->idx);
        int pv_ok = !(title == NULL || text == NULL
            || pv_build_live(cs->doc, run_js, reader, prefers_dark,
                               cs->extern_css, cs->extern_css_len,
                               cs->last_viewport_w, child_sheets(cs), child_cq(cs), &(pv_node_ids){ child_node_id, cs }, &view) != PV_OK);
        if (pv_ok) { cs->view_gen = gen_at_build; cs->view_gen_ok = 1;
                     if (cs->js != NULL) (void)jc_take_dirty(cs->js);
                     child_attach_canvases(cs->js, view); }
        prof_lap("pv-build-styled", &pt2);
        if (!pv_ok) {
            ok = 0;
            child_reset_page(cs);
        } else {
            /* Preserve pre-script DOM: keep the snapshot for the initial load
             * AND for mutation fallback (jQuery's support tests corrupt the tree).
             * Ownership goes to cs->preserved_view; the initial write below uses
             * whichever view is fuller without transferring ownership. */
            if (pre_elems > 0 && hp_element_count(cs->doc) + 1 < pre_elems) {
                pv_free(cs->preserved_view);
                cs->preserved_view = child_prescript_view(cs, html, len, page_url, run_js,
                                                          reader, prefers_dark);
            }
        }
    }
    /* Decide which view to write. The preserved view (pre-script snapshot)
     * carries all page text; when jQuery corrupts Lexbor, the post-script
     * view has fewer blocks. We inject video into both views so whichever
     * wins carries the .m3u8 block. The duplicate guard in inject_video_into_view
     * ensures the preserved view gets the video only once (initial load). */
    inject_video_into_view(cs, &view);
    inject_video_into_view(cs, &cs->preserved_view);

    pv_view *write_which = view;
    /* Prefer the post-script view for rendering. The preserved
     * snapshot is a fallback only when the post-script view lost
     * >= 2 blocks (severe DOM corruption, e.g. jQuery sibling
     * pointer breakage). A diff of exactly 1 is almost always a
     * display:none hiding an element via class swap (CSS, not
     * DOM removal). */
    if (ok && view != NULL && cs->preserved_view != NULL
        && pv_count(cs->preserved_view) > pv_count(view) + 1) {
        write_which = cs->preserved_view;
    }

    /* Dump the page's cookie jar so the parent can fold JS-set session cookies back
     * into its network jar (empty when the jar was disabled -- untrusted host). */
    char ckdump[4096];
    size_t cklen = (size_t)jd_get_cookies(cs->js, ckdump, sizeof ckdump);

    /* TAG_RESULT marks the end of any subresource frames: the page result follows. */
    uint8_t rtag = TAG_RESULT;
    int32_t k = ok ? 1 : 0;
    int32_t next_ms = child_next_timer_ms(cs);
    prof_lap("scripts+pv+misc", &ph);
    if (tab_write_full(wfd, &rtag, 1) == 0 && tab_write_full(wfd, &k, sizeof k) == 0 && ok) {
        size_t nlen = strlen(navbuf);
        (void)(tab_write_full(wfd, &tl, sizeof tl) == 0
            && (tl == 0 || tab_write_full(wfd, title, tl) == 0)
            && tab_write_full(wfd, &xl, sizeof xl) == 0
            && (xl == 0 || tab_write_full(wfd, text, xl) == 0)
            && write_view(wfd, write_which) == 0
            && tab_write_full(wfd, &nlen, sizeof nlen) == 0
            && (nlen == 0 || tab_write_full(wfd, navbuf, nlen) == 0)
            && tab_write_full(wfd, &nav_replace, sizeof nav_replace) == 0
            && write_history(wfd, cs) == 0
            && write_opens(wfd, cs) == 0
            && write_ws(wfd, cs) == 0
            && write_storage(wfd, cs) == 0
            && write_console(wfd, &cs->log) == 0
            && tab_write_full(wfd, &next_ms, sizeof next_ms) == 0
            && tab_write_full(wfd, &cklen, sizeof cklen) == 0
            && (cklen == 0 || tab_write_full(wfd, ckdump, cklen) == 0)
            && write_scroll(wfd, cs) == 0);
    }
    prof_lap("write-response", &ph);
    if (prof_on()) fprintf(stderr, "tab-profile %-14s %7.1f ms\n", "WORKER-TOTAL", prof_now_ms() - ph0);
    hp_free(title);
    hp_free(text);
    pv_free(view);
}
