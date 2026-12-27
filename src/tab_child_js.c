/*
 * tab_child_js — the worker's script host: ES modules (spec/js_sandbox.md 7b),
 * data: scripts, stylesheet text and script evaluation.
 */

#define _GNU_SOURCE

#include "json_lite.h"
#include "tab_internal.h"
#include "js_webgl.h"
#include "data_url.h"


/* --- ES module host (plan B6, spec/js_sandbox.md 7b) --- */

int tab_url_resolve(void *ctx, const char *base, const char *ref,
                    char *out, size_t outsz) {
    (void)ctx;
    if (base == NULL || ref == NULL) return -1;
    if (url_is_https(base)) return url_resolve_https(base, ref, out, outsz) == URL_OK ? 0 : -1;
    if (url_is_file(base)) return url_resolve_file(base, ref, out, outsz) == URL_OK ? 0 : -1;
    if (url_is_extension(base)) return url_resolve_extension(base, ref, out, outsz) == URL_OK ? 0 : -1;
    return -1;
}

/* Resolves a module specifier against the importing module's URL. Relative
 * ("./", "../", "/") and absolute specifiers resolve like any subresource URL (https,
 * or a local file confined to its document's directory); a bare specifier needs an
 * import map, which is not supported: it fails (TypeError in the page). */
static int tab_mod_resolve(void *host, const char *base, const char *spec,
                           char *out, size_t outsz) {
    child_state *cs = (child_state *)host;
    if (base == NULL || spec == NULL) return -1;
    /* A classic script's "base" is its display name ("inline #1", a file), not a URL: its base
     * URL is the document's (HTML 8.1.3.8), so a dynamic import() resolves against the page. A
     * base that IS a URL (a module, a data: URL) is left alone. */
    if (!url_has_scheme(base) && cs != NULL && cs->page_url != NULL) base = child_base(cs);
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
    int inherited = -1, item = 0;
    if (child_computed_style(cs, h, &st, &font_px, &inherited, &item) != 0) return;
    if (st.scroll_margin_top != CSS_LEN_UNSET && st.scroll_margin_top != CSS_LEN_AUTO)
        *top = (double)st.scroll_margin_top;
    if (st.scroll_margin_bottom != CSS_LEN_UNSET && st.scroll_margin_bottom != CSS_LEN_AUTO)
        *bottom = (double)st.scroll_margin_bottom;
}

/* Without page script the element autofocus names still takes the focus (HTML 6.6.7). */
static dom_node_id autofocus_node(const dom_index *idx) {
    for (dom_node_id n = 0; idx != NULL && n < (dom_node_id)dom_node_count(idx); ++n) {
        size_t len = 0, tl = 0;
        if (dom_get_attribute(idx, n, "autofocus", &len) == NULL) continue;
        const char *tag = dom_tag_name(idx, n, &tl);
        int field = tag != NULL && ((tl == 5 && strncasecmp(tag, "input", tl) == 0)
                                    || (tl == 8 && strncasecmp(tag, "textarea", tl) == 0));
        if (!field || dom_get_attribute(idx, n, "disabled", &len) != NULL) continue;
        const char *ty = dom_get_attribute(idx, n, "type", &len);
        if (ty == NULL || len != 6 || strncasecmp(ty, "hidden", 6) != 0) return n;
    }
    return DOM_NODE_NONE;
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
    if (cs->js != NULL && r.kind != SRQ_ELEMENT) {   /* with SRQ_ELEMENT they wait for the next reply */
        int32_t in[2 * JD_INNER_MAX];
        size_t n = jd_take_inner_scroll(cs->js, in, sizeof in / sizeof in[0]);
        if (n != 0 && (hv = (int32_t *)calloc(n, sizeof *hv)) != NULL) {
            memcpy(hv, in, n * sizeof *hv);
            r.n = n;
        }
    }
    dom_node_id focus = (cs->js != NULL) ? jd_focus_node(cs->js) : DOM_NODE_NONE;
    if (focus == DOM_NODE_NONE && !cs->last_run_js) focus = autofocus_node(cs->idx);
    int32_t rec[SRQ_WIRE_N];
    srq_encode(&r, rec);
    int rc = (tab_write_full(wfd, rec, sizeof rec) == 0
              && (r.n == 0 || tab_write_full(wfd, hv, r.n * sizeof *hv) == 0)
              && tab_write_full(wfd, &focus, sizeof focus) == 0) ? 0 : -1;
    free(hv);
    return rc;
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
           && (tl == 0 || tab_write_full(wfd, title, tl) == 0) && child_write_view(wfd, cs, v) == 0);
    hp_free(title);
    pv_free(v);
}

wx_item *child_ext_decode(child_state *cs, size_t *n) {
    *n = 0;
    free(cs->ext_css);
    cs->ext_css = NULL;
    cs->ext_css_len = 0;
    if (cs->ext == NULL || cs->ext_len == 0) return NULL;
    wx_item *it = (wx_item *)calloc(WX_MAX_ITEMS, sizeof *it);
    if (it == NULL) return NULL;
    if (wx_bundle_decode(cs->ext, cs->ext_len, it, WX_MAX_ITEMS, n) != 0) {
        static const char why[] = "extension bundle refused (malformed): no content script applied";
        fb_buffer_push(&cs->log, FB_ERROR, why, sizeof why - 1);
        free(it);
        *n = 0;
        return NULL;
    }
    size_t total = 0;
    for (size_t i = 0; i < *n; ++i)
        if (it[i].kind == WX_ITEM_CSS && it[i].len <= TAB_MAX_EXTERN_CSS - total - 1) total += it[i].len + 1;
    if (total > 0 && (cs->ext_css = (char *)malloc(total + 1)) != NULL) {
        for (size_t i = 0; i < *n; ++i) {
            if (it[i].kind != WX_ITEM_CSS || it[i].len + 1 > total - cs->ext_css_len) continue;
            memcpy(cs->ext_css + cs->ext_css_len, it[i].data, it[i].len);
            cs->ext_css_len += it[i].len;
            cs->ext_css[cs->ext_css_len++] = '\n';
        }
        cs->ext_css[cs->ext_css_len] = '\0';
    }
    return it;
}

/* The world of the ord-th user script of a bundle; an extension's own world is its index. */
#define EXT_USER_KEY(ext, ord) ((((uint32_t)(ord) + 1u) << 16) | (ext))

/* One program of extension ext, in the world of that key (a user script's), or on its behalf. */
static void ext_eval_in(child_state *cs, uint16_t ext, int world, uint32_t key, const char *what, const char *src, size_t len);

/* One program of extension ext: in its isolated world, or (background, own page) in the page's
 * own global. A throw is reported and never stops the next program. */
static void ext_eval(child_state *cs, uint16_t ext, int world, const char *what, const char *src, size_t len) {
    ext_eval_in(cs, ext, world, ext, what, src, len);
}

static void ext_eval_in(child_state *cs, uint16_t ext, int world, uint32_t key, const char *what, const char *src, size_t len) {
    char name[64];
    int nr = snprintf(name, sizeof name, "extension #%u %s", (unsigned)ext, what);
    if (nr < 0 || (size_t)nr >= sizeof name) name[sizeof name - 1] = '\0';
    js_set_time_budget(cs->js, world ? FC_WEBEXT_TASK_BUDGET_MS : FC_TRUSTED_TASK_BUDGET_MS);
    js_result r;
    memset(&r, 0, sizeof r);
    js_status st = world ? js_world_eval(cs->js, key, src, len, name, &r)
                         : js_eval_named(cs->js, src, len, name, &r);
    if (st != JS_OK && r.is_exception && r.value != NULL)
        fb_buffer_push_loc(&cs->log, FB_ERROR, r.value, r.value_len, r.file != NULL ? r.file : name, r.line, r.col);
    js_result_free(&r);
}

static void ext_settle(child_state *cs) {
    (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
    child_js_flush(cs);
    (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
}

/* Offers a channel to ext in the page's global. 1 when chan was filled. */
static int ext_offer(child_state *cs, uint16_t ext, char *chan) {
    if (cs->xport == NULL && (cs->xport = jx_port_new(cs->js)) != NULL) jx_port_set_seq(cs->xport, cs->xseq);
    return cs->xport != NULL && jx_port_offer(cs->xport, ext, chan) == 0;
}

/* Runs a program that takes chan; without one (out of memory) the offer is withdrawn. Frees src. */
static void ext_boot(child_state *cs, uint16_t ext, int world, const char *what, char *src, size_t len, const char *chan) {
    char del[JX_NAME_LEN + 16];
    if (src != NULL) {
        ext_eval(cs, ext, world, what, src, len);
    } else if (chan != NULL) {
        int dl = snprintf(del, sizeof del, "delete %s", chan);
        if (dl > 0 && (size_t)dl < sizeof del) ext_eval(cs, ext, 0, "script", del, (size_t)dl);
    }
    free(src);
}

/* Observers hear what the parser inserted up to the script about to run, or up to the end of the
 * document (all != 0). `parsed` is how many elements the parser made (spec/js_mutation.md). */
static void child_parser_reaches(child_state *cs, size_t parsed, int all) {
    char code[128];
    int n = snprintf(code, sizeof code, "__parserTo(%s,%zu)", all ? "-1" : "(document.currentScript||0)._h", parsed);
    if (cs->js == NULL || n < 0 || (size_t)n >= sizeof code) return;
    js_result r;
    memset(&r, 0, sizeof r);
    (void)js_eval(cs->js, code, (size_t)n, &r);
    js_result_free(&r);
    (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
}

/* Opens the ord-th user script's world and tells the extension's api script. 0 or -1. */
static int ext_user_open(child_state *cs, uint16_t ext, uint32_t ord, const wx_item *it) {
    uint32_t key = EXT_USER_KEY(ext, ord);
    size_t n = 0;
    char *p = ord < 0xfffe && js_world_open(cs->js, key) == 1 ? wx_js_user_world(&n) : NULL;
    if (p == NULL) return -1;
    ext_eval_in(cs, ext, 1, key, "user script world", p, n);
    free(p);
    if ((p = wx_js_user_begin(it->data, it->len, &n)) != NULL && js_world_share(cs->js, key, ext, WX_USER_GLOBAL) == 0)
        ext_eval(cs, ext, 1, "onBeforeScript", p, n);
    free(p);
    return 0;
}

/* The scripts of ext at a phase, in the bundle's order, each in the world its kind names. */
static void ext_scripts(child_state *cs, const wx_item *it, size_t n, uint16_t ext, wx_run_at at, int content) {
    uint32_t ord = 0;
    int open = 0;
    for (size_t k = 0; k < n; ++k) {
        if (it[k].kind == WX_ITEM_USER) ++ord;
        if (it[k].ext != ext || it[k].run_at != at) continue;
        switch (it[k].kind) {
        case WX_ITEM_JS: ext_eval(cs, ext, content, content ? "content script" : "script", it[k].data, it[k].len); break;
        case WX_ITEM_JS_MAIN: ext_eval(cs, ext, 0, "content script", it[k].data, it[k].len); break;
        case WX_ITEM_USER:
            open = ext_user_open(cs, ext, ord, &it[k]) == 0;
            if (!open) {
                static const char why[] = "extension: no room for a user script's world, it did not run";
                fb_buffer_push(&cs->log, FB_ERROR, why, sizeof why - 1);
            }
            break;
        case WX_ITEM_USER_JS:
            if (open) ext_eval_in(cs, ext, 1, EXT_USER_KEY(ext, ord), "user script", it[k].data, it[k].len);
            break;
        default: break;
        }
    }
}

void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at) {
    if (cs->js == NULL || it == NULL) return;
    int content = at != WX_RUN_BG && at != WX_RUN_PAGE;
    for (size_t i = 0; i < n; ++i) {
        if (it[i].kind != WX_ITEM_META) continue;
        uint16_t ext = it[i].ext;
        size_t js = 0, own = 0, pl = 0;
        for (size_t k = 0; k < n; ++k)
            if (it[k].ext == ext && it[k].kind != WX_ITEM_META && it[k].kind != WX_ITEM_CSS) {
                js += it[k].run_at == at;
                own += it[k].run_at == WX_RUN_BG || it[k].run_at == WX_RUN_PAGE;
            }
        if (content ? own > 0 : js == 0) continue;
        /* a content script's world opens with the document, before any script of the page */
        int fresh = content ? js_world_open(cs->js, ext) : 1;
        if (fresh < 0) {
            static const char why[] = "extension: no room for its isolated world, its content scripts did not run";
            fb_buffer_push(&cs->log, FB_ERROR, why, sizeof why - 1);
            continue;
        }
        if (fresh) {
            char chan[JX_NAME_LEN + 1];
            const char *ch = ext_offer(cs, ext, chan) ? chan : NULL;
            char *src = content ? wx_js_world(&it[i], ch, &pl) : wx_js_program_ch(it, n, ext, at, ch, &pl);
            ext_boot(cs, ext, content, content ? "world" : "script", src, pl, ch);
        }
        ext_scripts(cs, it, n, ext, at, content);
        if (js > 0) ext_settle(cs);
    }
}

typedef struct inject_msg { uint64_t id; const char *json; size_t len; } inject_msg;

/* "i\t<id>\t<json>" -> its parts. 0 or -1. */
static int inject_head(const char *d, size_t len, inject_msg *o) {
    size_t i = 2;
    o->id = 0;
    if (d == NULL || len < 5 || d[0] != 'i' || d[1] != '\t') return -1;
    for (; i < len && i < 18 && d[i] >= '0' && d[i] <= '9'; ++i) o->id = o->id * 10u + (uint64_t)(d[i] - '0');
    if (i == 2 || i + 1 >= len || d[i] != '\t') return -1;
    o->json = d + i + 1;
    o->len = len - i - 1;
    return 0;
}

static void inject_failed(child_state *cs, uint16_t ext, uint64_t id) {
    char m[80];
    int n = snprintf(m, sizeof m, "I\t%llu\t0\"the script could not run in this page\"", (unsigned long long)id);
    if (id != 0 && cs->xport != NULL && n > 0 && (size_t)n < sizeof m) (void)jx_port_push(cs->xport, ext, m, (size_t)n);
}

void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len) {
    inject_msg pi;
    if (ext >= 64 || inject_head(data, len, &pi) != 0 || cs->js == NULL) return;
    cs->ext_given |= (uint64_t)1 << ext;
    if (cs->xport == NULL && (cs->xport = jx_port_new(cs->js)) != NULL) jx_port_set_seq(cs->xport, cs->xseq);
    jsl_doc *d = jsl_parse(pi.json, pi.len, 0);
    if (d == NULL) { inject_failed(cs, ext, pi.id); return; }
    int root = jsl_root(d), css = (int)jsl_num(d, jsl_get(d, root, "css"));
    size_t n = 0, ml = 0, pl = 0;
    char chan[JX_NAME_LEN + 1];
    if (css == 2) {   /* user origin: applied here, never by code the page can reach */
        const char *code = jsl_str(d, jsl_get(d, root, "code"), &n);
        child_user_css(cs, code, n, jsl_type_of(d, jsl_get(d, root, "remove")) == JSL_TRUE);
    } else if (css == 0 && jsl_type_of(d, jsl_get(d, root, "main")) == JSL_TRUE) {
        const char *ch = ext_offer(cs, ext, chan) ? chan : NULL;
        char *src = wx_js_inject_main(ch, pi.id, pi.json, pi.len, &pl);
        if (src == NULL) inject_failed(cs, ext, pi.id);
        ext_boot(cs, ext, 0, "injected script", src, pl, ch);
        ext_settle(cs);
    } else {
        int fresh = js_world_open(cs->js, ext);
        const char *meta = jsl_str(d, jsl_get(d, root, "meta"), &ml);
        if (fresh == 1 && meta != NULL) {
            wx_item it = { .kind = WX_ITEM_META, .run_at = WX_RUN_IDLE, .ext = ext, .data = meta, .len = ml };
            const char *ch = ext_offer(cs, ext, chan) ? chan : NULL;
            char *src = wx_js_world(&it, ch, &pl);
            ext_boot(cs, ext, 1, "world", src, pl, ch);
        }
        if (fresh < 0 || cs->xport == NULL || jx_port_deliver(cs->xport, ext, data, len) == 0) inject_failed(cs, ext, pi.id);
        ext_settle(cs);
    }
    jsl_free(d);
}

/* The document of an <iframe> nobody runs, read for its video: frame-src rules it too (spec/csp.md). */
static int child_frame_fetch(void *ctx, const char *method, const char *url, const char *body, size_t body_len,
                             const char *req_headers, int *out_status, char **out_body, size_t *out_body_len,
                             char **out_ctype, char **out_headers) {
    child_state *cs = (child_state *)ctx;
    char abs[URL_MAX_LEN];
    const char *to = child_abs(cs, url, abs, sizeof abs);
    if (to == NULL || !cspm_url_ok(cs->csp, CSPM_FRAME, to, cs->page_url, NULL, 0)) return -1;
    return child_fetch(ctx, method, url, body, body_len, req_headers, out_status, out_body, out_body_len, out_ctype, out_headers);
}

void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,
                              int run_js, int net, int reader, int prefers_dark,
                              int css, int viewport_w, const char *page_url,
                              const tab_stored *storage) {
    double ph0 = prof_now_ms(), ph = ph0;
    char address[URL_MAX_LEN + 2];
    if (page_url != NULL && url_serialize(page_url, address, sizeof address) == URL_OK) page_url = address;
    memset(cs->phase_us, 0, sizeof cs->phase_us);
    shc_stats css0;
    shc_stats_get(cs->sheets, &css0);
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
    child_base_forget(cs);
    free(cs->page_url);
    cs->page_url = (page_url != NULL && page_url[0] != '\0') ? strdup(page_url) : NULL;
    if (ok && run_js) js_set_module_host(cs->js, tab_mod_resolve, tab_mod_fetch, cs);
    /* document.cookie through the parent's jar, only on a trusted load (spec/cookie.md). */
    if (ok && net && run_js) (void)jck_install(cs->js, child_cookie, cs);
    /* localStorage and sessionStorage (spec/web_storage.md): trusted host only, seeded from
     * the parent's stores for this origin before any script runs. */
    if (ok && net && run_js && jt_enable_storage(cs->js) == JD_OK)
        for (int a = 0; a < WST_AREAS; ++a)
            (void)jt_seed_storage(cs->js, (wst_area)a, storage[a].blob, storage[a].len);
    /* WebExtension content scripts (spec/webext.md): the sheets lead the external CSS whether or
     * not author sheets are fetched; the scripts run only where the page's own JS runs. */
    size_t wxn = 0;
    wx_item *wxi = ok ? child_ext_decode(cs, &wxn) : NULL;
    if (ok && !css && cs->ext_css_len > 0) child_ext_css_compose(cs);
    if (ok && ((net && run_js) || css)) ok = child_csp_metas(cs) == 0 && child_csp_styles(cs) == 0 && child_csp_style_attrs(cs) == 0;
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
                     if (cs->inline_on) (void)jwb_install_inline(cs->js);
                     (void)jcb_install(cs->js);
                     if (cs->frame_id == 0) (void)jam_install(cs->js, page_url);
                     (void)jw_install(cs->js); prof_lap("en-wasm", &ph);
                     (void)jt_enable_worker(cs->js); prof_lap("en-worker", &ph);
                     (void)jt_enable_observers(cs->js); prof_lap("en-observers", &ph);
                     (void)jd_set_computed(cs->js, child_computed, cs);
                     (void)jd_set_rect(cs->js, child_rect, cs);
                     (void)jd_set_layout(cs->js, child_layout, cs);
                     (void)jd_set_point(cs->js, child_elements_at, cs); }
        /* Last install step, before any page script: the host surface describes itself as a
         * native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */
        (void)jc_install(cs->js, net, net ? child_text : NULL, cs);   /* 2D canvas; script images on a trusted page */
        if (net) {
            jme_state_free(cs->mse);
            cs->mse = jme_state_new(child_mse, cs);
            (void)jme_install(cs->js, cs->mse);   /* MediaSource, before the elements it drives (spec/mse.md) */
        }
        if (net) {
            jau_state_free(cs->audio);
            cs->audio = jau_state_new(child_mse, child_media_pcm, cs);
            (void)jau_install(cs->js, cs->audio);   /* Web Audio (spec/web_audio.md) */
        }
        if (net) (void)jm_install(cs->js, child_media_frames, cs);   /* <video>/<audio> that load (spec/media_probe.md) */
        if (net) (void)child_links_install(cs);   /* <link>s a script inserts (spec/link_sheets.md) */
        prof_lap("en-canvas", &ph);
        if (net && cs->webgl) (void)jgl_install(cs->js, child_gl_exec, cs);   /* spec/webgl.md */
        prof_lap("en-webgl", &ph);
        if (net && child_csp_install(cs) != 0) { hp_free_scripts(scripts, nscripts); scripts = NULL; nscripts = 0; }
        (void)jn_seal(cs->js);
        (void)jnm_install(cs->js);
        prof_lap("js-seal", &ph);
        child_send_preview(wfd, cs, scripts, nscripts);
        prof_lap("preview", &ph);
        /* Open the network window: XHR/fetch (if installed) may now reach the parent.
         * Closed again before deriving the view so a later REPL eval cannot use it. */
        cs->net_active = 1;
        cs->lay_open = net;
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
        if (cs->dbg_on) child_debug_attach(cs);        /* after every shim: only the page is instrumented */
        struct timespec t0;
        clock_gettime(CLOCK_MONOTONIC, &t0);
        /* R7: three-pass execution — sync first, async second, deferred last.
         * Each pass shares the same page-wide budget. When both async and defer
         * are present, async wins per HTML spec (handled during extraction). */
        /* The first <script type=importmap> governs every module specifier of the page
         * (spec/import_map.md); it is data, never executed. */
        for (size_t i = 0; i < nscripts && cs->imap == NULL; i++)
            if (scripts[i].importmap && scripts[i].text != NULL && cs->page_url != NULL)
                cs->imap = im_parse(scripts[i].text, scripts[i].len, child_base(cs),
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
        if (cs->ext_len > 0) (void)js_world_prepare(cs->js);   /* a world opened later is as clean as one opened now */
        size_t parsed = dom_node_count(cs->idx);  /* no script has added a node yet */
        child_ext_run(cs, wxi, wxn, WX_RUN_BG);   /* only a background bundle has these */
        child_ext_run(cs, wxi, wxn, WX_RUN_PAGE); /* only an extension page's bundle has these */
        child_ext_run(cs, wxi, wxn, WX_RUN_START);
        /* Document line of each inline script, found in document order (hp_line_of). */
        size_t *slines = (size_t *)calloc(nscripts > 0 ? nscripts : 1, sizeof *slines);
        if (slines != NULL) {
            size_t script_from = 0;
            for (size_t i = 0; i < nscripts; i++)
                if (scripts[i].src == NULL && scripts[i].text != NULL)
                    slines[i] = hp_line_of(html, len, scripts[i].text, scripts[i].len, &script_from);
        }
        for (int pass = 0; pass < 3; ++pass) {
        if (pass == 1) child_parser_reaches(cs, parsed, 1);
        for (size_t i = 0; i < nscripts; i++) {
            if (pass == 0 && (scripts[i].defer || scripts[i].async)) continue; /* first pass: sync only */
            if (pass == 1 && !scripts[i].async) continue;  /* second pass: async only */
            if (pass == 2 && !scripts[i].defer) continue;   /* third pass: deferred only */
            uint64_t rem = budget_remaining_ms(&t0, total_budget + jdbg_paused_ms(cs->dbg));
            if (rem == 0) break; /* page JS budget spent; stop running scripts */
            js_set_time_budget(cs->js, rem);
            const char *code = scripts[i].text;
            size_t code_len  = scripts[i].len;
            char  *ext_body  = NULL;
            if (!child_csp_script_ok(cs, &scripts[i])) {
                if (scripts[i].src != NULL) jd_parser_script(cs->js, scripts[i].src, 0);
                continue;
            }
            cs->who_rp = (int)rqm_rp_attr(scripts[i].rpolicy, scripts[i].rpolicy != NULL ? strlen(scripts[i].rpolicy) : 0);
            cs->csp_who.nonce = scripts[i].nonce;        /* its own download, and its graph's */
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
                             && tab_url_resolve(NULL, child_base(cs), scripts[i].src, sname, sizeof sname) == 0;
                        if (named) ext_body = tab_mod_fetch(cs, sname, &code_len);
                    }
                    if (!named || ext_body == NULL) {
                        log_external_skip(&cs->log, "module", "unresolvable or refused",
                                          scripts[i].src);
                        jd_parser_script(cs->js, scripts[i].src, 0);
                        continue;
                    }
                    if (!child_sri_ok(cs, scripts[i].integrity, ext_body, code_len, scripts[i].src)) {
                        free(ext_body);
                        jd_parser_script(cs->js, scripts[i].src, 0);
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
                    if (!child_sri_ok(cs, scripts[i].integrity, ext_body, code_len, "data:")) {
                        free(ext_body);
                        jd_parser_script(cs->js, scripts[i].src, 0);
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
                if (pass == 1 && cs->net_active && child_start_parser_async(cs, scripts[i].src, scripts[i].integrity) == 0)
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
                    jd_parser_script(cs->js, scripts[i].src, 0);
                    continue;
                }
                free(ctype);
                if (!child_sri_ok(cs, scripts[i].integrity, ext_body, blen, scripts[i].src)) {
                    free(ext_body);
                    jd_parser_script(cs->js, scripts[i].src, 0);
                    continue;
                }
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
            if (pass == 0) child_parser_reaches(cs, parsed, 0);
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
            if (!scripts[i].module) { cs->csp_who.nonce = NULL; cs->who_rp = 0; }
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
            /* The microtasks of the script run before the next one, still inside its "execute the script
             * element": they see it as currentScript (HTML 4.12.1.1). */
            (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
            js_set_current_script(cs->js, NULL, NULL);
            if (scripts[i].src != NULL) jd_parser_script(cs->js, scripts[i].src, 1);
            free(ext_body);
            /* Custom elements: upgrade what this script defined, run the lifecycle. */
            child_js_flush(cs);
            (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
        }
        } /* pass loop: sync first, then deferred */
        free(slines);
        hp_free_scripts(scripts, nscripts);
        child_ext_run(cs, wxi, wxn, WX_RUN_END);
        prof_lap("js-run", &ph);
        /* Async scripts (and the page's own early XHR) that land within the plazo run before
         * DOMContentLoaded/load, as they mostly would in a browser; both drains share it. */
        struct timespec settle0;
        clock_gettime(CLOCK_MONOTONIC, &settle0);
        child_net_drain(cs, FC_NET_LOAD_SETTLE_MS);
        /* Fire synthetic DOMContentLoaded/load handlers + flush queued timers once
         * (bounded; not a real event loop), so onload-wrapped code runs -- under the
         * same remaining page budget. */
        uint64_t rem = budget_remaining_ms(&t0, total_budget + jdbg_paused_ms(cs->dbg));
        if (rem > 0) {
            js_set_time_budget(cs->js, rem);
            static const char fire[] = "if(typeof __fireDeferred==='function')__fireDeferred();";
            js_result fr;
            memset(&fr, 0, sizeof fr);
            (void)js_eval(cs->js, fire, sizeof fire - 1, &fr);
            js_result_free(&fr);
            (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS); /* drain deferred promise jobs */
        }
        cs->who_rp = 0;
        cs->csp_who.nonce = NULL;                        /* the scripts it pointed into go away */
        child_ext_run(cs, wxi, wxn, WX_RUN_IDLE);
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
            jd_process_iframes(cs->js, cs->idx, child_frame_fetch, cs);
        /* Close the network window: no XHR/fetch outside the load script phase. */
        cs->net_active = 0;
        /* Every later task (timer, handler, REPL) gets its own budget: Firefox's slow-script
         * threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */
        js_set_time_budget(cs->js, cs->last_net ? (uint64_t)FC_TRUSTED_TASK_BUDGET_MS : JS_DEFAULT_TIME_BUDGET);
        /* Capture any navigation the script requested (location.href=/assign/replace/
         * reload). Raw and unresolved: the parent gates it (Zero Trust). */
        int rep = 0;
        (void)jd_take_nav_request(cs->js, navbuf, sizeof navbuf, &rep);
        nav_replace = rep;
    } else {
        /* Scripts were extracted for native video extraction but not executed
         * (run_js == 0). Free them explicitly since hp_free_scripts is inside
         * the run_js branch above. */
        if (scripts != NULL) hp_free_scripts(scripts, nscripts);
        /* The user's extensions run although the page's JS does not, as in Firefox with
         * javascript.enabled=false: their code is the user's opt-in, not the page's. */
        if (ok) {
            size_t parsed = dom_node_count(cs->idx);
            child_ext_run(cs, wxi, wxn, WX_RUN_BG);
            child_ext_run(cs, wxi, wxn, WX_RUN_PAGE);
            child_ext_run(cs, wxi, wxn, WX_RUN_START);
            if (wxn > 0) child_parser_reaches(cs, parsed, 1);
            child_ext_run(cs, wxi, wxn, WX_RUN_END);
            child_ext_run(cs, wxi, wxn, WX_RUN_IDLE);
        }
    }
    uint64_t t_view = 0;
    if (ok) {
        child_js_flush(cs);
        cs->lay_open = 0;
        jt_scan_frames(cs->js);
        prof_lap("scripts", &ph);
        t_view = child_now_us();
        cs->phase_us[TAB_PH_SCRIPT] = t_view - (uint64_t)(ph0 * 1000.0) - cs->phase_us[TAB_PH_PARSE];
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
                     child_state_drawn(cs, prof_now_ms() - pt2);
                     if (cs->js != NULL) (void)jc_take_dirty(cs->js);
                     child_attach_canvases(cs->js, view);
                     child_motion(cs, view); }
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
    if (t_view != 0) {
        shc_stats css1;
        shc_stats_get(cs->sheets, &css1);
        uint64_t all = child_now_us() - t_view, sheets = css1.parse_us - css0.parse_us;
        cs->phase_us[TAB_PH_STYLE] = sheets;          /* a script that asks for a computed style parses them earlier */
        cs->phase_us[TAB_PH_VIEW] = all > sheets ? all - sheets : 0;
    }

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
            && child_write_view(wfd, cs, write_which) == 0
            && tab_write_full(wfd, &nlen, sizeof nlen) == 0
            && (nlen == 0 || tab_write_full(wfd, navbuf, nlen) == 0)
            && tab_write_full(wfd, &nav_replace, sizeof nav_replace) == 0
            && write_history(wfd, cs) == 0
            && write_opens(wfd, cs) == 0
            && write_ws(wfd, cs) == 0
            && write_storage(wfd, cs) == 0
            && write_console(wfd, &cs->log) == 0
            && tab_write_full(wfd, &next_ms, sizeof next_ms) == 0
            && write_scroll(wfd, cs) == 0
            && tab_write_full(wfd, cs->phase_us, sizeof cs->phase_us) == 0);
    }
    prof_lap("write-response", &ph);
    if (prof_on()) fprintf(stderr, "tab-profile %-14s %7.1f ms\n", "WORKER-TOTAL", prof_now_ms() - ph0);
    hp_free(title);
    hp_free(text);
    pv_free(view);
    free(wxi);
    cs->ext_given = wx_bundle_ext_mask(cs->ext, cs->ext_len);   /* who may still speak to this page */
    free(cs->ext);       /* the items pointed into it; the sheets live on in cs->ext_css */
    cs->ext = NULL;
    cs->ext_len = 0;
}
