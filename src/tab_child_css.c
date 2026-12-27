/*
 * tab_child_css — the worker's author stylesheets: fetching a sheet through the trusted parent,
 * its @import tree, and the <link> elements of the live page (spec/link_sheets.md).
 */

#define _GNU_SOURCE

#include "tab_internal.h"
#include "js_adopt.h"
#include "json_lite.h"
#include "data_url.h"
#include "js_link.h"
#include "link_sheets.h"
#include "req_meta.h"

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
 * policy applies) and accepts it only as a 2xx CSS body its integrity (NULL = none)
 * admits. Returns the owned body or NULL (logged). */
static char *child_get_sheet(child_state *cs, const char *kind, const char *url, const char *integrity, size_t *len) {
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
    if (!child_sri_ok(cs, integrity, body, blen, url)) {
        free(body);
        return NULL;
    }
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
        char *cbody = child_get_sheet(cs, "@import", target, NULL, &clen);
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
/* Appends t to the external CSS. Page and extension text is defanged (css_defang_origin) so only
 * this file's own marks and the user-origin wrapper can carry U+FFFF; raw is for those. */
static void extern_append(child_state *cs, const css_text *t, const char *src, int raw) {
    if (t->n == 0) return;
    if (t->n > TAB_MAX_EXTERN_CSS || cs->extern_css_len > TAB_MAX_EXTERN_CSS - t->n - 1) {
        log_external_skip(&cs->log, "stylesheet", "dropped (over budget)", src);
        return;
    }
    char *grown = (char *)realloc(cs->extern_css, cs->extern_css_len + t->n + 2);
    if (grown == NULL) return;
    cs->extern_css = grown;
    memcpy(cs->extern_css + cs->extern_css_len, t->p, t->n);
    if (!raw) (void)css_defang_origin(cs->extern_css + cs->extern_css_len, t->n);
    cs->extern_css_len += t->n;
    cs->extern_css[cs->extern_css_len++] = '\n';
    cs->extern_css[cs->extern_css_len] = '\0';
}

static void extern_css_append(child_state *cs, const css_text *t, const char *src) {
    extern_append(cs, t, src, 0);
}

/* The sheet's own text after its @import tree. NULL text (t->p) for an empty sheet. */
static int sheet_text(child_state *cs, const char *url, const char *body, size_t blen, css_text *out) {
    int left = CI_MAX_PER_PAGE;
    if (blen == 0) return 0;
    if (sheet_expand(cs, url, body, blen, 0, 1, &left, out) == 0) return 0;
    log_external_skip(&cs->log, "stylesheet", "dropped (over budget or unbalanced)", url);
    free(out->p);
    *out = (css_text){ NULL, 0, 0 };
    return -1;
}

/* cs->extern_css = the applied <link> sheets in tree order, each under its media condition, then
 * the @import trees of the document's inline sheets. Whatever was derived from it is stale. */
static void ext_css_first(child_state *cs) {
    free(cs->extern_css);
    cs->extern_css = NULL;
    cs->extern_css_len = 0;
    if (cs->ext_css_len == 0) return;
    css_text t = { cs->ext_css, cs->ext_css_len, cs->ext_css_len };
    extern_css_append(cs, &t, "extension content script");
}

/* The adopted sheets close the text, after the page's own (collect_page_css splits at the mark). */
static void adopted_last(child_state *cs) {
    if (cs->adopted_len == 0) return;
    static const char mark[] = PV_ADOPTED_MARK;
    css_text m = { (char *)mark, sizeof mark - 1, sizeof mark - 1 };
    css_text t = { cs->adopted_css, cs->adopted_len, cs->adopted_len };
    extern_append(cs, &m, "adopted", 1);
    extern_css_append(cs, &t, "adoptedStyleSheets");
}

/* The extensions' user-origin CSS, wrapped in the one at-rule only this composer writes. Its
 * place in the text does not matter: the origin outranks (or yields to) every author rule. */
static void user_last(child_state *cs) {
    if (cs->user_len == 0) return;
    static const char open[] = "@" CSS_USER_ORIGIN_AT "{\n", close[] = "\n}";
    css_text o = { (char *)open, sizeof open - 1, sizeof open - 1 };
    css_text b = { cs->user_css, cs->user_len, cs->user_len };   /* defanged when taken */
    css_text c = { (char *)close, sizeof close - 1, sizeof close - 1 };
    extern_append(cs, &o, "user", 1);
    extern_append(cs, &b, "user", 1);
    extern_append(cs, &c, "user", 1);
}

void child_ext_css_compose(child_state *cs) {
    ext_css_first(cs);
    adopted_last(cs);
    user_last(cs);
    pv_computed_free(cs->computed);
    cs->computed = NULL;
}

static void links_compose(child_state *cs) {
    ext_css_first(cs);
    for (size_t i = 0; i < lks_count(cs->links); ++i) {
        const lks_entry *e = lks_at(cs->links, i);
        if (!lks_applies(e)) continue;
        /* <link media> is a media query list: wrapped like an @import so the
         * parser's own gate decides with the render width (spec/css_import.md). */
        ci_import cond;
        memset(&cond, 0, sizeof cond);
        int lm = ci_link_media(e->media, e->media != NULL ? strlen(e->media) : 0,
                               cond.media, sizeof cond.media);
        if (lm == CI_LM_SKIP) {
            log_external_skip(&cs->log, "stylesheet", "dropped (media not wrappable)", e->url);
            continue;
        }
        css_text t = { NULL, 0, 0 };
        if (css_text_put(&t, e->text, e->len) == 0 && (lm != CI_LM_WRAP || css_text_wrap(&t, &cond) == 0))
            extern_css_append(cs, &t, e->url);
        else
            log_external_skip(&cs->log, "stylesheet", "dropped (over budget or unbalanced)", e->url);
        free(t.p);
    }
    extern_css_append(cs, &cs->inline_imports, "inline <style> @import");
    adopted_last(cs);
    user_last(cs);
    pv_computed_free(cs->computed);
    cs->computed = NULL;
    if (cs->idx != NULL) dom_note_repaint(cs->idx);
}

/* Brings cs->links up to date with the connected <link> elements. Returns lks_sync's verdict. */
static int links_scan(child_state *cs) {
    size_t n = dom_get_by_tag(cs->idx, "link", NULL, 0);
    if (n > 4 * LKS_MAX) n = 4 * LKS_MAX;
    dom_node_id *h = (dom_node_id *)calloc(n > 0 ? n : 1, sizeof *h);
    lks_item *it = (lks_item *)calloc(LKS_MAX, sizeof *it);
    char **own = (char **)calloc(LKS_MAX, sizeof *own);
    int rc = -1;
    size_t k = 0;
    if (h != NULL && it != NULL && own != NULL) {
        n = n > 0 ? dom_live_by_tag(cs->idx, "link", h, n) : 0;
        for (size_t i = 0; i < n && k < LKS_MAX; ++i) {
            const char *href = dom_get_attribute(cs->idx, h[i], "href", NULL);
            lks_kind kind = lks_classify(dom_get_attribute(cs->idx, h[i], "rel", NULL), href,
                                         dom_get_attribute(cs->idx, h[i], "as", NULL));
            if (kind == LKS_NONE) continue;
            char abs[CI_URL_MAX];
            if (cs->page_url != NULL && !du_is_data_url(href)
                && tab_url_resolve(NULL, child_base(cs), href, abs, sizeof abs) == 0
                && (own[k] = strdup(abs)) != NULL) href = own[k];
            it[k++] = (lks_item){ h[i], kind, href, dom_get_attribute(cs->idx, h[i], "media", NULL),
                                  dom_get_attribute(cs->idx, h[i], "disabled", NULL) != NULL || dom_sheet_off(cs->idx, h[i]) };
        }
        rc = lks_sync(cs->links, it, k);
    }
    for (size_t i = 0; own != NULL && i < k; ++i) free(own[i]);
    free(own);
    free(it);
    free(h);
    return rc;
}

/* The @import trees of the document's inline <style> sheets (their own text is read from the DOM
 * by page_view). */
static void inline_imports_fetch(child_state *cs) {
    int left = CI_MAX_PER_PAGE;
    size_t nst = dom_get_by_tag(cs->idx, "style", NULL, 0);
    dom_node_id *st = (nst > 0) ? (dom_node_id *)calloc(nst, sizeof *st) : NULL;
    if (st != NULL) nst = dom_get_by_tag(cs->idx, "style", st, nst); else nst = 0;
    for (size_t i = 0; i < nst && left > 0; i++) {
        size_t tl = 0;
        const char *txt = dom_text_content(cs->idx, st[i], &tl);
        if (txt == NULL || tl == 0) continue;
        css_text t = { NULL, 0, 0 };
        ci_import cond;
        memset(&cond, 0, sizeof cond);
        const char *media = dom_get_attribute(cs->idx, st[i], "media", NULL);
        int lm = ci_link_media(media, media != NULL ? strlen(media) : 0, cond.media, sizeof cond.media);
        if (lm == CI_LM_SKIP) continue;   /* its own text is dropped too (page_view) */
        if (sheet_expand(cs, child_base(cs), txt, tl, 0, 0, &left, &t) == 0
            && (lm != CI_LM_WRAP || t.n == 0 || css_text_wrap(&t, &cond) == 0)
            && css_text_put(&cs->inline_imports, t.p, t.n) == 0 && t.n > 0)
            (void)css_text_put(&cs->inline_imports, "\n", 1);
        free(t.p);
    }
    free(st);
}

/* Script of the page's own origin may read a sheet it could have fetched as text (CSSOM 6.6.1). */
#define TAB_EXT_PATH_CAP 1024   /* over any package path */
static void sheet_keep_source(child_state *cs, uint32_t id, const char *url, const char *body, size_t len) {
    char page[512], sheet[512], path[TAB_EXT_PATH_CAP];
    if (cs->page_url == NULL) return;
    if (wx_ext_url(cs->page_url, page, sizeof page, path, sizeof path) == 0) {   /* a package is an origin */
        if (wx_ext_url(url, sheet, sizeof sheet, path, sizeof path) != 0) return;
    } else if (rqm_origin_of(cs->page_url, page, sizeof page) != 0 || rqm_origin_of(url, sheet, sizeof sheet) != 0) {
        return;
    }
    if (strcmp(page, sheet) != 0) return;
    (void)lks_keep_source(cs->links, id, body, len);
}

/* jd_link_sheet_fn. */
static int link_sheet(void *vctx, dom_node_id h, int who, const char *set, size_t set_len, const char **text, size_t *len) {
    child_state *cs = (child_state *)vctx;
    const lks_entry *e = NULL;
    for (size_t i = 0; i < lks_count(cs->links) && e == NULL; ++i)
        if (lks_at(cs->links, i)->node == h && lks_at(cs->links, i)->kind == LKS_SHEET) e = lks_at(cs->links, i);
    if (e == NULL || e->state == LKS_NEW || e->state == LKS_PENDING) return JD_LS_NONE;
    if (who == JD_LS_TOOLS) {
        if (!lks_applies(e)) return JD_LS_NONE;
        if (set != NULL && lks_replace(cs->links, e->id, set, set_len) == 0) {
            /* What script of the same origin reads from now on. */
            if (e->src != NULL) (void)lks_keep_source(cs->links, e->id, set, set_len);
            links_compose(cs);
        }
        *text = e->text;
        *len = e->len;
        return JD_LS_TEXT;
    }
    if (e->src == NULL) return JD_LS_OPAQUE;
    if (set != NULL) {
        css_text t = { NULL, 0, 0 };
        if (sheet_text(cs, e->url, set, set_len, &t) == 0
            && lks_replace(cs->links, e->id, t.p != NULL ? t.p : "", t.n) == 0
            && lks_keep_source(cs->links, e->id, set, set_len) == 0) links_compose(cs);
        free(t.p);
    }
    *text = e->src;
    *len = e->src_len;
    return JD_LS_TEXT;
}

static int element_policy(child_state *cs, dom_node_id node) {
    const char *v = dom_get_attribute(cs->idx, node, "referrerpolicy", NULL);
    return (int)rqm_rp_attr(v, v != NULL ? strlen(v) : 0);
}

/* Loads the document's own <link rel=stylesheet> sheets before its scripts, as a browser does, each
 * a blocking GET through the trusted parent (TAG_SUBREQ; the confined worker never touches a
 * socket). Every failure is fail-open for the PAGE (the sheet is skipped with a Freebug warn) and
 * fail-closed for the SHEET (non-2xx, non-CSS or over-budget bodies are never parsed). Caller opens
 * the net window (cs->net_active). */
void child_fetch_stylesheets(child_state *cs) {
    if (cs->idx == NULL) return;
    if (cs->links == NULL) cs->links = lks_new();
    if (cs->links == NULL || links_scan(cs) < 0) return;
    for (const lks_entry *e; (e = lks_take_new(cs->links)) != NULL;) {
        css_text t = { NULL, 0, 0 };
        size_t blen = 0;
        uint32_t id = e->id;
        cs->csp_who.nonce = dom_get_attribute(cs->idx, e->node, "nonce", NULL);
        cs->who_rp = element_policy(cs, e->node);
        char *body = (e->kind == LKS_SHEET)
            ? child_get_sheet(cs, "stylesheet", e->url, dom_get_attribute(cs->idx, e->node, "integrity", NULL), &blen) : NULL;
        int ok = body != NULL && sheet_text(cs, e->url, body, blen, &t) == 0;
        cs->csp_who.nonce = NULL;
        cs->who_rp = 0;
        if (lks_deliver(cs->links, id, ok ? (t.p != NULL ? t.p : "") : NULL, t.n) == 0 && ok)
            sheet_keep_source(cs, id, e->url, body, blen);
        free(t.p);
        free(body);
    }
    inline_imports_fetch(cs);
    links_compose(cs);
    cs->links_gen = dom_mutation_count(cs->idx);
    if (cs->js != NULL) (void)jd_set_link_sheet(cs->js, link_sheet, cs);
}

void child_links_free(child_state *cs) {
    lks_free(cs->links);
    cs->links = NULL;
    free(cs->inline_imports.p);
    cs->inline_imports = (css_text){ NULL, 0, 0 };
}

/* Stores link id's sheet and applies it. Returns 1 accepted, 0 refused, -1 the link is gone. */
static int link_accept(child_state *cs, uint32_t id, const char *body, size_t len) {
    const lks_entry *e = NULL;
    for (size_t i = 0; i < lks_count(cs->links) && e == NULL; ++i)
        if (lks_at(cs->links, i)->id == id) e = lks_at(cs->links, i);
    if (e == NULL || e->state != LKS_PENDING) return -1;
    int sheet = e->kind == LKS_SHEET;
    css_text t = { NULL, 0, 0 };
    int ok = body != NULL && (!sheet || sheet_text(cs, e->url, body, len, &t) == 0);
    if (lks_deliver(cs->links, id, ok ? (t.p != NULL ? t.p : "") : NULL, t.n) != 0) ok = 0;
    if (ok && sheet) sheet_keep_source(cs, id, e->url, body, len);
    free(t.p);
    if (ok && sheet) links_compose(cs);
    return ok;
}

/* jl_reply_fn: the gated reply of a link a script put in the page. */
static int link_reply(void *vctx, uint32_t id, int status, const char *ctype,
                      const char *body, size_t len) {
    child_state *cs = (child_state *)vctx;
    const char *url = "link";
    const char *meta = NULL;
    lks_kind kind = LKS_SHEET;
    for (size_t i = 0; i < lks_count(cs->links); ++i) {
        const lks_entry *e = lks_at(cs->links, i);
        if (e->id != id) continue;
        url = e->url;
        kind = e->kind;
        meta = dom_get_attribute(cs->idx, e->node, "integrity", NULL);
    }
    int ok = status >= 200 && status < 300 && (kind != LKS_SHEET || ctype_is_css(ctype));
    if (!ok) log_external_skip(&cs->log, "stylesheet", status == 0 ? "blocked or failed" : "refused", url);
    else if (kind == LKS_SHEET) ok = child_sri_ok(cs, meta, body, len, url);
    return link_accept(cs, id, ok ? body : NULL, len);
}

int child_links_install(child_state *cs) {
    return jl_install(cs->js, link_reply, cs) == JD_OK ? 0 : -1;
}

/* Follows what scripts did to the page's <link> elements: new sheets are requested, removed,
 * disabled or re-targeted ones stop applying. Trusted page with the network window open only. */
void child_links_sync(child_state *cs) {
    if (cs->last_net) (void)child_csp_styles(cs);
    if (cs->js == NULL || cs->idx == NULL || cs->links == NULL || !cs->net_active || !cs->last_net) return;
    uint64_t gen = dom_mutation_count(cs->idx);
    if (gen == cs->links_gen) return;
    cs->links_gen = gen;
    if (links_scan(cs) == 1) links_compose(cs);
    for (const lks_entry *e; (e = lks_take_new(cs->links)) != NULL; cs->csp_who.nonce = NULL, cs->who_rp = 0) {
        uint32_t id = e->id, node = e->node;
        cs->csp_who.nonce = dom_get_attribute(cs->idx, node, "nonce", NULL);
        cs->who_rp = element_policy(cs, node);
        if (du_is_data_url(e->url)) {          /* the sheet is in the URL: no request */
            size_t blen = 0;
            char *body = child_get_sheet(cs, "stylesheet", e->url, dom_get_attribute(cs->idx, node, "integrity", NULL), &blen);
            int r = link_accept(cs, id, body, blen);
            free(body);
            if (r >= 0) (void)jl_fire(cs->js, node, r);
        } else if (jl_start(cs->js, id, node, e->url,
                            e->kind == LKS_PRELOAD_SCRIPT ? "script" : "style") != 0) {
            (void)link_accept(cs, id, NULL, 0);
            (void)jl_fire(cs->js, node, 0);
        }
    }
}

void child_user_css(child_state *cs, const char *code, size_t n, int remove) {
    if (cs == NULL || code == NULL || n == 0 || n > TAB_MAX_USER_CSS) return;
    char *t = (char *)malloc(n + 2);
    if (t == NULL) return;
    memcpy(t, code, n);
    (void)css_defang_origin(t, n);
    for (size_t i = 0; i < n; ++i) if (t[i] == '\0') t[i] = ' ';
    t[n] = '\n';
    t[n + 1] = '\0';
    size_t bl = n + 1;
    int changed = 0;
    if (remove) {   /* the last block insertCSS added with this text; every block ends in '\n' */
        for (size_t at = cs->user_len; at >= bl && !changed; --at) {
            char *p = cs->user_css + (at - bl);
            if ((p != cs->user_css && p[-1] != '\n') || memcmp(p, t, bl) != 0) continue;
            memmove(p, p + bl, cs->user_len - at + 1);
            cs->user_len -= bl;
            changed = 1;
        }
    } else if (cs->user_len <= TAB_MAX_USER_CSS - bl) {
        char *g = (char *)realloc(cs->user_css, cs->user_len + bl + 1);
        if (g != NULL) {
            memcpy(g + cs->user_len, t, bl + 1);
            cs->user_len += bl;
            cs->user_css = g;
            changed = 1;
        }
    }
    free(t);
    if (changed) links_compose(cs);
}

void child_js_flush(child_state *cs) {
    if (cs == NULL || cs->js == NULL) return;
    jd_flush_custom_elements(cs->js);
    char *t = NULL;
    size_t n = 0;
    if (!jad_take(cs->js, &t, &n)) return;
    free(cs->adopted_css);
    cs->adopted_css = t;
    cs->adopted_len = n;
    links_compose(cs);
}
