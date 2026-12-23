/*
 * tab_child — the worker (child) side: page state, the view codec writer
 * (write_view) and DOM/computed-style signatures.
 */

#define _GNU_SOURCE

#include "tab_internal.h"
#include "js_webauthn.h"
#include "gl_wire.h"

static int write_view_raw(int wfd, const pv_view *v);


/* pv_cq_src.width: the element's laid-out border-box width from the last geometry
 * table the parent sent, or -1 (no table: an untrusted page never gets one). */
static int child_cq_width(void *ctx, dom_node_id node) {
    const child_state *cs = (const child_state *)ctx;
    const jg_rect *r = jg_find(&cs->geom, node);
    return (r != NULL && r->w >= 0) ? (int)r->w : -1;
}

/* pv_node_ids.id_of: the live DOM handle of an element, so every id the view carries
 * (clicks, events, geometry) names the SAME node the page's JS holds, whatever the
 * scripts inserted before it (spec/page_view.md "Los ids de la vista..."). */
dom_node_id child_node_id(void *ctx, const void *native) {
    child_state *cs = (child_state *)ctx;
    return (cs->idx != NULL) ? dom_handle_of_native(cs->idx, native) : DOM_NODE_NONE;
}

pv_cq_src *child_cq(child_state *cs) {
    cs->cq.width = child_cq_width;
    cs->cq.ctx = cs;
    return &cs->cq;
}

/* A new geometry table arrived: when a query container of the view the parent holds
 * now measures differently from the width that view was derived with, the view is
 * stale (its @container rules were gated on the old width) and the next tick
 * re-derives it. Bounded per DOM generation so a container whose width follows its
 * content can never oscillate forever. */
void child_cq_geometry_changed(child_state *cs) {
    if (!cs->view_gen_ok || cs->cq.n == 0) return;
    if (cs->cq_gen != cs->view_gen) { cs->cq_gen = cs->view_gen; cs->cq_rederives = 0; }
    if (cs->cq_rederives >= TAB_CQ_REDERIVE_MAX) return;
    for (size_t i = 0; i < cs->cq.n && i < PV_CQ_MAX; ++i) {
        int bw = child_cq_width(cs, cs->cq.node[i]);
        int w = (bw < 0) ? -1 : (bw > cs->cq.edges[i] ? bw - cs->cq.edges[i] : 0);
        if (w != cs->cq.used[i]) {
            cs->view_gen_ok = 0;
            ++cs->cq_rederives;
            return;
        }
    }
}

shc_cache *child_sheets(child_state *cs) {
    if (cs->sheets == NULL) cs->sheets = shc_new(0);
    return cs->sheets;
}

/* The document's dynamic state, or NULL without a document. */
static cch_state *child_state_now(child_state *cs) {
    return (cs->doc != NULL) ? cch_state_of((lxb_dom_node_t *)hp_document_root(cs->doc)) : NULL;
}

static unsigned child_state_serial(child_state *cs) {
    const cch_state *s = child_state_now(cs);
    return (s != NULL) ? s->serial : 0u;
}

void child_state_drawn(child_state *cs, double ms) {
    const cch_state *s = child_state_now(cs);
    if (s != NULL) cs->state_drawn = *s;
    cs->view_ms = ms;
}

int child_state_stale(child_state *cs) {
    const cch_state *s = child_state_now(cs);
    if (s == NULL || s->serial == cs->state_drawn.serial || cs->hover_left) return 0;
    int moved = cch_state_matters(shc_current(cs->sheets), &cs->state_drawn, s);
    if (!moved) cs->state_drawn = *s;
    return moved;
}

void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last) {
    cch_state *s = child_state_now(cs);
    if (s == NULL || cs->idx == NULL) return;
    /* A page whose view takes long to derive keeps its resting look: a late hover is worse than none. */
    const void *el = (cs->view_ms <= FC_HOVER_VIEW_MS) ? dom_native_node(cs->idx, node) : NULL;
    const void *hover = s->hover, *active = s->active;
    cs->hover_left = 0;
    if (strstr(events, "mouseover") != NULL) hover = el;
    else if (strstr(events, "mouseout") != NULL) { hover = NULL; cs->hover_left = !last; }
    else if (strstr(events, "mousedown") != NULL) active = el;
    else if (strstr(events, "mouseup") != NULL) active = NULL;
    if (hover == s->hover && active == s->active) return;
    s->hover = hover;
    s->active = active;
    ++s->serial;
}

void child_reset_page(child_state *cs) {
    child_cookie_forget(cs);
    memset(&cs->state_drawn, 0, sizeof cs->state_drawn);
    cs->hover_left = 0;
    pv_computed_free(cs->computed);
    cs->computed = NULL;
    if (cs->xport != NULL) cs->xseq = jx_port_seq(cs->xport);
    jx_port_free(cs->xport);
    cs->xport = NULL;
    if (cs->js != NULL) { js_context_free(cs->js); cs->js = NULL; }
    jme_state_free(cs->mse);
    cs->mse = NULL;
    cs->repl_api = 0;
    if (cs->click != NULL) { jd_click_state_free(cs->click); cs->click = NULL; }
    if (cs->idx != NULL) { dom_free(cs->idx); cs->idx = NULL; }
    if (cs->doc != NULL) { hp_document_free(cs->doc); cs->doc = NULL; }
    free(cs->extern_css);
    cs->extern_css = NULL;
    cs->extern_css_len = 0;
    free(cs->adopted_css);
    cs->adopted_css = NULL;
    cs->adopted_len = 0;
    cs->ext_given = 0;
    free(cs->user_css);
    cs->user_css = NULL;
    cs->user_len = 0;
    child_links_free(cs);
    pv_free(cs->preserved_view);
    cs->preserved_view = NULL;
    cs->view_gen_ok = 0;
    cs->cq.n = 0;
    jg_free(&cs->geom);   /* after js: the context held the only pointer to it */
    free(cs->page_url);
    cs->page_url = NULL;
    im_free(cs->imap);
    cs->imap = NULL;
}

static uint64_t sig_mix(uint64_t h, const char *s, size_t n) {
    for (size_t i = 0; i < n; ++i) h = (h ^ (uint8_t)s[i]) * 1099511628211ULL;
    return (h ^ 0xff) * 1099511628211ULL;
}

/* What the retained cascade depends on: every <style> text plus the attributes of
 * <html>/<body> (class/data-* theme palettes are scoped by them). Cheap, and unchanged
 * by the style/class writes of a script that merely reads computed values back. */
static uint64_t computed_signature(dom_index *idx) {
    uint64_t h = 1469598103934665603ULL;
    dom_node_id ids_stack[256];
    dom_node_id *ids = ids_stack;
    dom_node_id *ids_heap = NULL;
    size_t n = dom_get_by_tag(idx, "style", ids, 256);
    if (n > 256) {
        /* A design system keeps one <style> per component: a cap here would let a late rewrite of
         * the 257th stylesheet go unseen and serve a stale cascade. */
        if (n <= SIZE_MAX / sizeof *ids_heap) ids_heap = (dom_node_id *)calloc(n, sizeof *ids_heap);
        if (ids_heap != NULL) { ids = ids_heap; n = dom_get_by_tag(idx, "style", ids, n); }
        else n = 256;
    }
    for (size_t i = 0; i < n; ++i) {
        size_t len = 0;
        const char *t = dom_text_content(idx, ids[i], &len);
        if (t != NULL && !dom_sheet_off(idx, ids[i])) h = sig_mix(h, t, len);
    }
    free(ids_heap);
    static const char *const roots[2] = { "html", "body" };
    for (int r = 0; r < 2; ++r) {
        dom_node_id id;
        if (dom_get_by_tag(idx, roots[r], &id, 1) == 0) continue;
        const char *names[32];
        size_t lens[32];
        size_t na = dom_attribute_names(idx, id, names, lens, 32);
        if (na > 32) na = 32;
        for (size_t k = 0; k < na; ++k) {
            char nm[64];
            if (lens[k] >= sizeof nm) continue;
            memcpy(nm, names[k], lens[k]);
            nm[lens[k]] = '\0';
            const char *v = dom_get_attribute(idx, id, nm, NULL);
            h = sig_mix(h, nm, lens[k]);
            if (v != NULL) h = sig_mix(h, v, strlen(v));
        }
    }
    return h;
}

/* Element h's style from the page's CURRENT cascade (spec/js_computed_style.md). The
 * retained sheet is a snapshot, so it is rebuilt when its inputs changed (a script added a
 * <style>, flipped a root theme class). 0 on success, -1 when any piece is missing. */
int child_computed_style(child_state *cs, dom_node_id h, css_style *st,
                                double *font_px, int *inherited, int *item) {
    if (cs->doc == NULL || cs->idx == NULL) return -1;
    /* An unchanged mutation count proves an unchanged tree, hence the same signature. */
    uint64_t gen = dom_mutation_count(cs->idx);
    if (cs->computed_last.ok && cs->computed_last.node == h && cs->computed_last.gen == gen
        && cs->computed_last.state == child_state_serial(cs)) {
        *st = cs->computed_last.st;
        *font_px = cs->computed_last.font_px;
        *inherited = cs->computed_last.inherited;
        *item = cs->computed_last.item;
        return 0;
    }
    uint64_t sig = (cs->computed != NULL && gen == cs->computed_gen) ? cs->computed_sig
                                                                      : computed_signature(cs->idx);
    cs->computed_gen = gen;
    if (cs->computed == NULL || sig != cs->computed_sig) {
        pv_computed_free(cs->computed);
        cs->computed = pv_computed_new_cached(cs->doc, cs->last_prefers_dark, cs->extern_css,
                                              cs->extern_css_len, cs->last_viewport_w,
                                              child_sheets(cs));
        cs->computed_sig = sig;
    }
    const void *native = dom_native_node(cs->idx, h);
    if (cs->computed == NULL || native == NULL
        || pv_computed_get(cs->computed, native, st, font_px, inherited, item) != 0) return -1;
    cs->computed_last.ok = 1;
    cs->computed_last.node = h;
    cs->computed_last.gen = gen;
    cs->computed_last.state = child_state_serial(cs);
    cs->computed_last.st = *st;
    cs->computed_last.font_px = *font_px;
    cs->computed_last.inherited = *inherited;
    cs->computed_last.item = *item;
    return 0;
}

/* jd_computed_fn: the computed value of `prop` for element h from the page's CURRENT
 * cascade (spec/js_computed_style.md). The retained sheet is a snapshot, so it is
 * rebuilt when its inputs changed (a script added a <style>, flipped a root theme class).
 * prop == NULL lists the supported names. Fail closed: any missing piece yields "". */
int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap) {
    child_state *cs = (child_state *)ctx;
    if (out == NULL || cap == 0) return 0;
    out[0] = '\0';
    if (prop == NULL) {
        size_t n = 0;
        for (size_t i = 0; i < ccm_property_count(); ++i) {
            const char *name = ccm_property_name(i);
            size_t nl = strlen(name);
            size_t need = nl + (n != 0 ? 1 : 0);
            if (n + need + 1 > cap) break;
            if (n != 0) out[n++] = '\n';
            memcpy(out + n, name, nl);
            n += nl;
            out[n] = '\0';
        }
        return (int)n;
    }
    css_style st;
    double font_px = 0.0;
    int inherited = -1;
    int item = 0;
    if (child_computed_style(cs, h, &st, &font_px, &inherited, &item) != 0) return 0;
    if (strncmp(prop, "--", 2) == 0) {
        int vn = pv_computed_var(cs->computed, dom_native_node(cs->idx, h), prop, out, cap);
        return vn > 0 ? vn : 0;
    }
    /* HTML 15.3.1: `[hidden]{display:none}` is a UA rule -- an author display wins over it,
     * exactly as the renderer applies it (page_view in_hidden_subtree). */
    if (st.display == CSS_DISP_UNSET && dom_get_attribute(cs->idx, h, "hidden", NULL) != NULL)
        st.display = CSS_DISP_NONE;
    size_t tl = 0;
    const char *tag = dom_tag_name(cs->idx, h, &tl);
    char tagbuf[32];
    if (tag != NULL && tl < sizeof tagbuf) { memcpy(tagbuf, tag, tl); tagbuf[tl] = '\0'; }
    else tagbuf[0] = '\0';
    for (char *c = tagbuf; *c != '\0'; ++c) if (*c >= 'A' && *c <= 'Z') *c = (char)(*c + 32);
    ccm_input in = { &st, font_px, inherited, tagbuf[0] != '\0' ? tagbuf : NULL, item };
    return (int)ccm_get(&in, prop, out, cap);
}

static void net_reply_free(net_reply *r) { free(r->body); free(r->ctype); free(r->hdrs); memset(r, 0, sizeof *r); }

/* Writes one subrequest frame under `tag`; validates like every other worker-side limit. */
static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url,
                              const char *body, size_t body_len, const char *req_headers) {
    if (cs == NULL || !cs->net_active) return -1;
    if (cs->subreq_used >= TAB_MAX_SUBREQ) return -1;
    size_t mlen = (method != NULL) ? strlen(method) : 0;
    size_t ulen = (url != NULL) ? strlen(url) : 0;
    if (ulen == 0 || ulen > TAB_MAX_URL || mlen > 16 || body_len > TAB_MAX_SUBRESOURCE)
        return -1;
    size_t hlen = (req_headers != NULL) ? strlen(req_headers) : 0;
    if (hlen > RP_HDR_MAX_BYTES) hlen = 0;      /* over the cap: the page's headers are dropped */
    cs->subreq_used++;
    if (tab_write_full(cs->wfd, &tag, 1) != 0
     || tab_write_full(cs->wfd, &mlen, sizeof mlen) != 0
     || (mlen != 0 && tab_write_full(cs->wfd, method, mlen) != 0)
     || tab_write_full(cs->wfd, &ulen, sizeof ulen) != 0
     || tab_write_full(cs->wfd, url, ulen) != 0
     || tab_write_full(cs->wfd, &body_len, sizeof body_len) != 0
     || (body_len != 0 && tab_write_full(cs->wfd, body, body_len) != 0)
     || tab_write_full(cs->wfd, &hlen, sizeof hlen) != 0
     || (hlen != 0 && tab_write_full(cs->wfd, req_headers, hlen) != 0))
        return -1;
    return 0;
}

void child_cookie_forget(child_state *cs) { free(cs->cookie); cs->cookie = NULL; }

/* jck_fn: one answer serves until something may change the jar (a write, a response, the next
 * operation); outside the network window the last one is all there is. */
const char *child_cookie(void *vctx, const char *set) {
    child_state *cs = (child_state *)vctx;
    if (cs == NULL || !cs->net_active || (set == NULL && cs->cookie != NULL)) return cs != NULL ? cs->cookie : NULL;
    uint8_t tag = TAG_COOKIE, has = set != NULL;
    size_t n = set != NULL ? strlen(set) : 0, rl = 0;
    if (n > CK_MAX_LINE) return cs->cookie;
    child_cookie_forget(cs);
    if (tab_write_full(cs->wfd, &tag, 1) != 0 || tab_write_full(cs->wfd, &has, 1) != 0
        || tab_write_full(cs->wfd, &n, sizeof n) != 0 || (n != 0 && tab_write_full(cs->wfd, set, n) != 0)
        || tab_read_full(cs->rfd, &rl, sizeof rl) != 0 || rl > TAB_MAX_COOKIES) return NULL;
    char *s = (char *)malloc(rl + 1);
    if (s == NULL || (rl != 0 && tab_read_full(cs->rfd, s, rl) != 0)) { free(s); return NULL; }
    s[rl] = '\0';
    cs->cookie = s;
    return s;
}

/* Reads one reply [status][body][ctype][headers][ms] (the format tab_write_reply produces). */
static int child_read_reply(child_state *cs, net_reply *out) {
    child_cookie_forget(cs);        /* the response may have set some */
    memset(out, 0, sizeof *out);
    size_t rlen = 0, clen = 0, xlen = 0;
    if (tab_read_full(cs->rfd, &out->status, sizeof out->status) != 0
     || tab_read_full(cs->rfd, &rlen, sizeof rlen) != 0
     || rlen > TAB_MAX_SUBRESOURCE || rlen == (size_t)-1)
        return -1;
    out->body = (char *)malloc(rlen + 1);
    if (out->body == NULL) return -1;
    if (rlen != 0 && tab_read_full(cs->rfd, out->body, rlen) != 0) { net_reply_free(out); return -1; }
    out->body[rlen] = '\0';
    out->body_len = rlen;
    if (tab_read_full(cs->rfd, &clen, sizeof clen) != 0 || clen > 256 || clen == (size_t)-1) { net_reply_free(out); return -1; }
    out->ctype = (char *)malloc(clen + 1);
    if (out->ctype == NULL) { net_reply_free(out); return -1; }
    if (clen != 0 && tab_read_full(cs->rfd, out->ctype, clen) != 0) { net_reply_free(out); return -1; }
    out->ctype[clen] = '\0';
    if (tab_read_full(cs->rfd, &xlen, sizeof xlen) != 0 || xlen > SF_RESPONSE_HEADERS_MAX || xlen == (size_t)-1) {
        net_reply_free(out); return -1;
    }
    out->hdrs = (char *)malloc(xlen + 1);
    if (out->hdrs == NULL) { net_reply_free(out); return -1; }
    if (xlen != 0 && tab_read_full(cs->rfd, out->hdrs, xlen) != 0) { net_reply_free(out); return -1; }
    out->hdrs[xlen] = '\0';
    if (tab_read_full(cs->rfd, &out->ms, sizeof out->ms) != 0) { net_reply_free(out); return -1; }
    return 0;
}

int child_fetch(void *vctx, const char *method, const char *url,
                       const char *body, size_t body_len, const char *req_headers,
                       int *out_status, char **out_body, size_t *out_body_len,
                       char **out_ctype, char **out_headers) {
    child_state *cs = (child_state *)vctx;
    *out_status = 0; *out_body = NULL; *out_body_len = 0; *out_ctype = NULL;
    if (out_headers != NULL) *out_headers = NULL;
    if (child_write_subreq(cs, TAG_SUBREQ, method, url, body, body_len, req_headers) != 0) return -1;
    net_reply r;
    if (child_read_reply(cs, &r) != 0) return -1;
    *out_status = (int)r.status; *out_body = r.body; *out_body_len = r.body_len; *out_ctype = r.ctype;
    if (out_headers != NULL) *out_headers = r.hdrs; else free(r.hdrs);
    return 0;
}

static int fd_read_io(void *c, void *buf, size_t n) { return tab_read_full(*(int *)c, buf, n); }
int fd_write_io(void *c, void *buf, size_t n) { return tab_write_full(*(int *)c, buf, n); }

/* jm_frames_fn: the media bytes go to the trusted parent, which decodes them in the isolated
 * decoder process; the reply is validated frame by frame (mf_read). Same window and quota as a
 * subrequest. */
int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out) {
    child_state *cs = (child_state *)vctx;
    mf_init(out);
    if (cs == NULL || !cs->net_active || cs->subreq_used >= TAB_MAX_SUBREQ
        || bytes == NULL || len == 0 || len > MF_MAX_INPUT) return -1;
    cs->subreq_used++;
    uint8_t tag = TAG_MEDIA;
    if (tab_write_full(cs->wfd, &tag, 1) != 0 || tab_write_full(cs->wfd, &len, sizeof len) != 0
        || tab_write_full(cs->wfd, bytes, len) != 0)
        return -1;
    return mf_read(fd_read_io, &cs->rfd, out);
}

/* jme_request_fn: one MediaSource request to the trusted parent (spec/mse.md). */
int child_mse(void *vctx, const mw_req *q, mw_rep *rep) {
    child_state *cs = (child_state *)vctx;
    if (cs == NULL || !cs->net_active || !mw_req_ok(q)) return -1;
    uint8_t tag = TAG_MSE;
    if (tab_write_full(cs->wfd, &tag, 1) != 0 || mw_write_req(fd_write_io, &cs->wfd, q) != 0) return -1;
    return mw_read_rep(fd_read_io, &cs->rfd, rep);
}

/* jgl_exec_fn: a WebGL command stream goes to the trusted parent, which runs it in the tab's
 * isolated GPU process (spec/webgl.md). 0 = replies in *reply (malloc'd), 1 = no GPU, -1 = the
 * pipe broke. Shares the subrequest window: only a trusted page with the network window open. */
int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen) {
    child_state *cs = (child_state *)vctx;
    *reply = NULL;
    *rlen = 0;
    if (cs == NULL || !cs->net_active || stream == NULL || len == 0 || len > GLW_MAX_STREAM) return 1;
    uint8_t tag = TAG_GL;
    if (tab_write_full(cs->wfd, &tag, 1) != 0 || tab_write_full(cs->wfd, &len, sizeof len) != 0
        || tab_write_full(cs->wfd, stream, len) != 0)
        return -1;
    uint32_t st = 0;
    size_t rl = 0;
    if (tab_read_full(cs->rfd, &st, sizeof st) != 0 || tab_read_full(cs->rfd, &rl, sizeof rl) != 0) return -1;
    if (rl > GLW_MAX_STREAM + (size_t)GLW_MAX_REPLY || (st != 0 && rl != 0)) return -1;
    if (st != 0) return 1;
    uint8_t *b = (uint8_t *)malloc(rl ? rl : 1);
    if (b == NULL) return -1;
    if (rl && tab_read_full(cs->rfd, b, rl) != 0) { free(b); return -1; }
    *reply = b;
    *rlen = rl;
    return 0;
}

/* Deferred request (jd_fetch_async_fn): the frame goes out, the reply is read by child_net_drain. */
static int child_fetch_async(void *vctx, const char *method, const char *url,
                             const char *body, size_t body_len, const char *req_headers) {
    child_state *cs = (child_state *)vctx;
    if (cs == NULL || cs->async_pending >= TAB_MAX_ASYNC_PENDING) return -1;
    if (child_write_subreq(cs, TAG_SUBREQ_ASYNC, method, url, body, body_len, req_headers) != 0) return -1;
    cs->async_pending++;
    return 0;
}

/* Asks the parent for the deferred replies and hands each to its callback (issue order); the
 * callbacks may queue more, so it repeats (bounded). Called with the network window open, before
 * the view is derived: whatever the callbacks changed is part of this operation's result. All
 * replies are READ first, then delivered: JS never writes a frame while the parent is still
 * writing replies (no pipe deadlock). */
/* Delivers the deferred replies that arrive within settle_ms (all rounds share it; 0 = only
 * what is already finished). What is still in flight stays pending for a later tick. */
void child_net_drain(child_state *cs, int settle_ms) {
    if (cs == NULL || cs->js == NULL || !cs->net_active) return;
    child_links_sync(cs);
    struct timespec d0;
    clock_gettime(CLOCK_MONOTONIC, &d0);
    for (int round = 0; cs->async_pending > 0 && round < TAB_MAX_NET_ROUNDS; ++round) {
        struct timespec dn;
        clock_gettime(CLOCK_MONOTONIC, &dn);
        long spent = (long)((dn.tv_sec - d0.tv_sec) * 1000L + (dn.tv_nsec - d0.tv_nsec) / 1000000L);
        uint32_t wait_ms = (settle_ms > spent) ? (uint32_t)(settle_ms - spent) : 0u;
        uint8_t tag = TAG_NETWAIT;
        uint32_t k32 = 0;
        if (tab_write_full(cs->wfd, &tag, 1) != 0 || tab_write_full(cs->wfd, &wait_ms, sizeof wait_ms) != 0
            || tab_read_full(cs->rfd, &k32, sizeof k32) != 0) { cs->async_pending = 0; return; }
        if (k32 > (uint32_t)cs->async_pending) { cs->async_pending = 0; return; }   /* desync: fail closed */
        int n = (int)k32;
        int queued = cs->async_pending;
        cs->async_pending -= n;
        if (n == 0) return;                        /* nothing ready: never spin */
        net_reply *rep = (net_reply *)calloc((size_t)n, sizeof *rep);
        uint32_t *pos = (uint32_t *)calloc((size_t)n, sizeof *pos);
        if (rep == NULL || pos == NULL) { free(rep); free(pos); cs->async_pending = 0; return; }
        int got = 0;
        for (; got < n; ++got) {
            /* pos indexes the queue as it stands once the earlier replies left it. */
            if (tab_read_full(cs->rfd, &pos[got], sizeof pos[got]) != 0
                || pos[got] >= (uint32_t)(queued - got)) break;
            if (child_read_reply(cs, &rep[got]) != 0) break;
        }
        for (int i = 0; i < got; ++i) {
            (void)jd_net_deliver(cs->js, (int)pos[i], rep[i].status != 0 ? 0 : -1, (int)rep[i].status,
                                 rep[i].body, rep[i].body_len, rep[i].ctype, rep[i].hdrs, (int)rep[i].ms);
            net_reply_free(&rep[i]);
        }
        free(rep);
        free(pos);
        if (got < n) { cs->async_pending = 0; return; }   /* pipe broken / desync: fail closed */
        (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
        child_links_sync(cs);
    }
}

/* Hands a parser-inserted <script async src> to the page's dynamic-script loader (js_dom_ext
 * __startParserAsync). The src travels as a JS string literal: every byte outside [A-Za-z0-9] is
 * escaped (\xHH below 0x80, %HH above, which is what a URL means by it), so no src can close the
 * literal. 0 = handed over; -1 = not available (the caller fetches it the blocking way). */
int child_start_parser_async(child_state *cs, const char *src) {
    if (cs->js == NULL || src == NULL) return -1;
    size_t n = strlen(src);
    if (n > URL_MAX_LEN) return -1;
    static const char pre[] = "typeof __startParserAsync==='function'?(__startParserAsync(\"";
    static const char post[] = "\"),1):0";
    size_t cap = sizeof pre + n * 4 + sizeof post + 1;
    char *code = (char *)malloc(cap);
    if (code == NULL) return -1;
    size_t w = 0;
    memcpy(code, pre, sizeof pre - 1);
    w = sizeof pre - 1;
    static const char hex[] = "0123456789abcdef";
    for (size_t i = 0; i < n; ++i) {
        unsigned char c = (unsigned char)src[i];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
            code[w++] = (char)c;
        } else if (c < 0x80) {
            code[w++] = '\\'; code[w++] = 'x'; code[w++] = hex[c >> 4]; code[w++] = hex[c & 15];
        } else {
            code[w++] = '%'; code[w++] = hex[c >> 4]; code[w++] = hex[c & 15];
        }
    }
    memcpy(code + w, post, sizeof post - 1);
    w += sizeof post - 1;
    js_result r;
    memset(&r, 0, sizeof r);
    int ok = js_eval(cs->js, code, w, &r) == JS_OK && r.value != NULL && strcmp(r.value, "1") == 0;
    js_result_free(&r);
    free(code);
    if (ok) (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
    return ok ? 0 : -1;
}

/* FREEDOM_JS_PROFILE=1: wall time of each worker load phase, on the worker's stderr. */
double prof_now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1.0e6;
}
int prof_on(void) {
    static int on = -1;
    if (on < 0) on = (getenv("FREEDOM_JS_PROFILE") != NULL);
    return on;
}
void prof_lap(const char *what, double *t0) {
    if (!prof_on()) return;
    double t = prof_now_ms();
    fprintf(stderr, "tab-profile %-14s %7.1f ms\n", what, t - *t0);
    *t0 = t;
}

/* Parse + index + fresh JS context bound to the page and the anti-fp env. When
 * run_js, inline <script>s are kept (not stripped) so child_handle_load can execute
 * them; event-handler attributes (on*) are stripped regardless. page_url (may be
 * NULL/empty) backs the page JS's real `location.*`; navigation capture is armed
 * regardless of run_js (a no-JS load simply never records a request). */
/* Installs the page-independent part of the JS environment into a spare context, once, before
 * the worker's first request. Any failure just leaves no prepared context and child_load builds
 * one the ordinary way. */
void child_prepare_js(child_state *cs) {
    if (cs->prep_js != NULL) return;
    static const char blank[] = "<html><head></head><body></body></html>";
    hp_config cfg = hp_config_default();
    cfg.strip_scripts = 1;
    hp_document *d = NULL;
    dom_index *ix = NULL;
    js_context *js = NULL;
    if (hp_parse(blank, sizeof blank - 1, &cfg, &d) != HP_OK) return;
    if (dom_build(d, &ix) != DOM_OK) { hp_document_free(d); return; }
    if (js_context_new(NULL, &js) != JS_OK) { dom_free(ix); hp_document_free(d); return; }
    if (jd_install(js, ix, &cs->prep_op) != JD_OK) {
        js_context_free(js); dom_free(ix); hp_document_free(d);
        return;
    }
    /* The bulk of the seal is page-independent: pay for it here, off the load path. The
     * load seals again, which then only covers what the per-page installs added. */
    (void)jn_seal(js);
    cs->prep_js = js;
    cs->prep_doc = d;
    cs->prep_idx = ix;
}

int child_load(child_state *cs, const char *html, size_t len, int run_js,
                      int net_allowed, const char *page_url) {
    child_reset_page(cs);
    cs->subreq_used = 0;
    cs->async_pending = 0;          /* the parent discards its batch at OP_LOAD */
    double pt = prof_now_ms();

    hp_config cfg = hp_config_default();
    cfg.strip_scripts = run_js ? 0 : 1; /* keep scripts only when JS will run */
    cfg.scripting = run_js ? 1 : 0;     /* scripts run => <noscript> is text, never styles */

    hp_document *doc = NULL;
    if (hp_parse(html, len, &cfg, &doc) != HP_OK) return -1;
    prof_lap("html-parse", &pt);

    dom_index *idx = NULL;
    if (dom_build(doc, &idx) != DOM_OK) { hp_document_free(doc); return -1; }
    prof_lap("dom-index", &pt);

    js_context *js = NULL;
    int adopted = 0;
    if (cs->prep_js != NULL) {
        /* The shims are already installed (child_prepare_js): move the context onto this page. */
        js = cs->prep_js;
        if (jd_rebind(js, idx, &cs->prep_op, &cs->jd_op) == JD_OK) {
            adopted = 1;
            dom_free(cs->prep_idx);
            hp_document_free(cs->prep_doc);
            cs->prep_js = NULL; cs->prep_idx = NULL; cs->prep_doc = NULL;
        } else {
            js = NULL;       /* unusable: drop it and build the ordinary way */
            js_context_free(cs->prep_js);
            dom_free(cs->prep_idx);
            hp_document_free(cs->prep_doc);
            cs->prep_js = NULL; cs->prep_idx = NULL; cs->prep_doc = NULL;
        }
    }
    if (js == NULL && js_context_new(NULL, &js) != JS_OK) {
        dom_free(idx); hp_document_free(doc); return -1;
    }
    prof_lap("js-context-new", &pt);
    /* Per-origin canvas/audio readback key: combine the per-worker session secret
     * with the page's registrable domain (eTLD+1) so two sites rendered by the same
     * worker get unlinkable poisoning. A URL with no host (file://, empty) yields no
     * registrable domain -> NULL -> a stable per-session namespace key. */
    char rb_host[256], rb_site[256];
    const char *rb_origin = NULL;
    if (page_url != NULL
     && rp_host_of(page_url, rb_host, sizeof rb_host) == 0
     && rp_site_of(rb_host, rb_site, sizeof rb_site) == 0) {
        rb_origin = rb_site;
    }
    cs->click = jd_click_state_new();
    if (cs->click == NULL) {
        js_context_free(js); dom_free(idx); hp_document_free(doc); return -1;
    }
    uint64_t readback_key = fp_origin_key(cs->session_key, rb_origin);
    idn_config idn_cfg;
    idn_parse(&idn_cfg, cs->identity);              /* an unreadable line is the default identity */
    if ((!adopted && jd_install(js, idx, &cs->jd_op) != JD_OK)
     || jd_install_events(js, cs->click) != JD_OK
     || je_install_identity_trusted(js, TAB_SCREEN_W, TAB_SCREEN_H, idn_cfg.user_agent, idn_cfg.languages,
                                    net_allowed && run_js) != JE_OK
     || je_install_canvas(js, (net_allowed && run_js) ? JE_READBACK_EXACT : readback_key) != JE_OK) {
        js_context_free(js); jd_click_state_free(cs->click); cs->click = NULL;
        dom_free(idx); hp_document_free(doc); return -1;
    }
    prof_lap("js-install", &pt);   /* ~13 ms: the document/modern/url/ext shims are compiled per page */
    /* Capturing console for Freebug: a fresh page starts with an empty transcript;
     * the buffer (stable child_state member) is wired into the new context's runtime
     * opaque. Installed regardless of run_js so the REPL works on any page. */
    fb_buffer_reset(&cs->log);
    (void)jd_install_console(js, &cs->log);
    /* Install a real `location` over the page URL (https, or a local file:// page with an
     * opaque origin); any other URL still gets href + navigation capture (parts == NULL). */
    if (page_url != NULL && page_url[0] != '\0') {
        url_parts parts;
        int have = (url_split_location(page_url, &parts) == URL_OK);
        (void)jd_set_location(js, page_url, have ? &parts : NULL);
    }
    /* Network APIs (XMLHttpRequest/fetch) are installed ONLY when the trusted parent
     * granted net access for this host (allow.conf AND js.conf). Otherwise they stay
     * undefined (Same-Origin-by-construction holds). child_fetch still refuses unless
     * net_active is set during the script window, so install is safe regardless. */
    if (run_js && net_allowed) {
        (void)jd_install_xhr_ex(js, child_fetch, cs, child_fetch_async, cs);
        js_devtools_enable(js);   /* trusted page: record, so Freebug's Profile / Throws tabs have data */
    }
    /* indexedDB lives in page memory and only for a trusted host (like localStorage in RAM). */
    if (run_js && net_allowed) (void)jd_install_indexeddb(js);
    if (run_js && net_allowed) (void)jrf_install_navigator(js);
    if (run_js && net_allowed) (void)jwa_install(js);   /* after navigator.credentials */
    if (run_js && net_allowed) (void)js_set_memory_limit(js, FC_TRUSTED_JS_HEAP_BYTES);
    /* navigator.geolocation: only a trusted host, only when the user fixed a place. */
    if (run_js && net_allowed && idn_cfg.geo_mode == IDN_GEO_FIXED)
        (void)jd_install_geolocation(js, idn_cfg.geo_lat, idn_cfg.geo_lon, idn_cfg.geo_accuracy_m);

    prof_lap("js-net-install", &pt);
    /* A page whose scripts will run is sealed later, after the trusted runtime is enabled
     * (child_handle_load); one that runs none is sealed here, for the REPL. */
    if (!run_js) { (void)jn_seal(js); (void)jnm_install(js); }

    cs->doc = doc; cs->idx = idx; cs->js = js;
    return 0;
}

/* Writes one length-prefixed string field (the write mirror of read_field): a size_t
 * length then the bytes, with NULL/empty encoded as length 0. */
static int write_field(int fd, const char *s) {
    size_t len = (s != NULL) ? strlen(s) : 0;
    if (tab_write_full(fd, &len, sizeof len) != 0) return -1;
    if (len != 0 && tab_write_full(fd, s, len) != 0) return -1;
    return 0;
}

static int write_links(int wfd, const pv_links *l) {
    uint32_t h[3] = { (uint32_t)l->nhref, (uint32_t)l->n, (uint32_t)l->nblank };
    if (tab_write_full(wfd, h, sizeof h) != 0) return -1;
    for (size_t i = 0; i < l->nhref; ++i)
        if (write_field(wfd, l->href[i]) != 0) return -1;
    for (size_t i = 0; i < l->n; ++i) {
        int32_t e[2] = { (int32_t)l->entry[i].node, l->entry[i].href };
        if (tab_write_full(wfd, e, sizeof e) != 0) return -1;
    }
    for (size_t i = 0; i < l->nblank; ++i)
        if (tab_write_full(wfd, &l->blank[i], sizeof l->blank[i]) != 0) return -1;
    return 0;
}

int write_view(int wfd, const pv_view *v) {
    int saved_armed = tl_wbuf.armed, saved_fd = tl_wbuf.fd;
    tl_wbuf.fd = wfd;
    tl_wbuf.len = 0;
    tl_wbuf.armed = 1;
    int rc = write_view_raw(wfd, v);
    if (tab_wflush() != 0) rc = -1;
    tl_wbuf.armed = saved_armed;
    tl_wbuf.fd = saved_fd;
    return rc;
}

static int write_view_raw(int wfd, const pv_view *v) {
    size_t n = pv_count(v);
    if (tab_write_full(wfd, &n, sizeof n) != 0) return -1;
    for (size_t i = 0; i < n; ++i) {
        const pv_run *r = pv_at(v, i);
        int32_t head[6] = {
            (int32_t)r->kind, (int32_t)r->heading, (int32_t)r->bold,
            (int32_t)r->italic, (int32_t)r->indent, (int32_t)r->block_break,
        };
        /* Block A: fixed-width scalars between the head strings and the grid array
         * (image dims, colors, the whole text-presentation set, container params). */
        int32_t a[TAB_WIRE_A_N] = {
            (int32_t)r->img_w, (int32_t)r->img_h, (int32_t)r->fg_rgb, (int32_t)r->bg_rgb,
            (int32_t)r->text_align, (int32_t)r->font_scale, (int32_t)r->line_scale,
            (int32_t)r->text_decoration, (int32_t)r->font_family, (int32_t)r->text_transform,
            (int32_t)r->letter_spacing, (int32_t)r->word_spacing,
            (int32_t)r->shadow_dx, (int32_t)r->shadow_dy, (int32_t)r->shadow_color,
            (int32_t)r->opacity, (int32_t)r->valign, (int32_t)r->text_indent,
            (int32_t)r->white_space, (int32_t)r->text_overflow, (int32_t)r->word_break,
            (int32_t)r->text_decoration_color, (int32_t)r->text_decoration_style,
            (int32_t)r->text_decoration_thickness,
            (int32_t)r->tab_size, (int32_t)r->direction, (int32_t)r->font_variant,
            (int32_t)r->list_style_pos, (int32_t)r->image_rendering, (int32_t)r->caret_color,
            (int32_t)r->object_fit,
            (int32_t)r->cont_id, (int32_t)r->cont_display, (int32_t)r->cont_gap,
            (int32_t)r->cont_justify, (int32_t)r->cont_cols, (int32_t)r->cont_rows,
            /* inherited visibility (appended; read_view mirrors this) */
            (int32_t)r->visibility,
            (int32_t)r->object_pos,
            (int32_t)r->text_underline_offset,
        };
        int32_t gtw[PV_GRID_TRACKS + 1];
        for (int gk = 0; gk < PV_GRID_TRACKS; ++gk)
            gtw[gk] = (int32_t)r->cont_col_w[gk];
        gtw[PV_GRID_TRACKS] = (int32_t)r->grid_span;
        /* Block B: fixed-width scalars after the grid array (flex item, float, author
         * box model, block/node id, form control). */
        int32_t b[TAB_WIRE_B_N] = {
            (int32_t)r->flex_grow, (int32_t)r->flex_shrink, (int32_t)r->flex_basis,
            (int32_t)r->flex_order, (int32_t)r->flex_direction, (int32_t)r->cont_item,
            (int32_t)r->cont_wrap, (int32_t)r->cont_row_gap, (int32_t)r->cont_align_items,
            (int32_t)r->flex_align_self,
            (int32_t)r->float_side, (int32_t)r->float_id, (int32_t)r->float_clear,
            (int32_t)r->box_l, (int32_t)r->box_r, (int32_t)r->box_w, (int32_t)r->box_center,
            (int32_t)r->box_mt, (int32_t)r->box_mb, (int32_t)r->box_w_pct,
            (int32_t)r->block_id, (int32_t)r->node_id,
            (int32_t)r->input_type, (int32_t)r->form_id, (int32_t)r->form_method,
            (int32_t)r->checked,
            (int32_t)r->row_span,
            /* gradient text, 2026-07-19 (appended; read_view mirrors this) */
            (int32_t)r->grad_text_n, (int32_t)r->grad_text_angle,
            (int32_t)r->grad_text_c[0], (int32_t)r->grad_text_c[1],
            (int32_t)r->grad_text_c[2], (int32_t)r->grad_text_c[3],
            /* the box enclosing this run's flex/grid container (appended) */
            (int32_t)r->cont_box_id,
            /* font-size absolute flag, 2026-07-31 (appended; read_view mirrors this).
             * Without it an author `font-size:40px` on an <h1> reached the painter as
             * a bare 250% and got multiplied by the UA heading scale -> 80px. */
            (int32_t)r->font_abs,
            /* user-agent box identity of the source block, 2026-08-10 (appended;
             * read_view mirrors this). Without it the painter cannot tell a <div>
             * from a <p> and gives both a paragraph's 1em margins. */
            (int32_t)r->ua_tag,
            /* <length-percentage> halves of the run's box placement,
             * 2026-08-12 (appended; read_view mirrors this). */
            (int32_t)r->box_l_pct, (int32_t)r->box_r_pct,
            (int32_t)r->box_mt_pct, (int32_t)r->box_mb_pct,
            /* Resolved named-grid cell, 2026-08-14 (appended; read_view mirrors
             * this). -1/-1 = auto-placed. */
            (int32_t)r->grid_row_start, (int32_t)r->grid_col_start,
            /* The replaced element's OWN box, 2026-08-15 (appended; read_view
             * mirrors this). Distinct from block_id -- see pv_run.own_box_id. An
             * unavailable <img> reads its declared width and aspect-ratio from it,
             * which is what keeps a blocked thumbnail the size its author reserved
             * instead of collapsing to a text-height bar. */
            (int32_t)r->own_box_id,
            /* Out-of-flow subtree membership (appended; read_view mirrors
             * this). See pv_run.oof_subtree. */
            (int32_t)r->oof_subtree,
            /* The float founder's own horizontal margins, 2026-09-07 (appended;
             * read_view mirrors this). See pv_run.float_ml. Without them the
             * band packer sizes border boxes and a negative-margin pull-up
             * (the holy-grail rail) wraps below instead of beside. */
            (int32_t)r->float_ml, (int32_t)r->float_ml_pct,
            (int32_t)r->float_mr, (int32_t)r->float_mr_pct,
            /* The OUTERMOST float founder, 2026-09-07 (appended; read_view
             * mirrors this). See pv_run.float_oid. Without it the painter
             * cannot see that an inner float lives inside a pulled outer
             * column, so the rail lays out below the articles instead of
             * beside them. */
            (int32_t)r->float_oid, (int32_t)r->float_oside,
            (int32_t)r->float_oml, (int32_t)r->float_oml_pct,
            (int32_t)r->float_omr, (int32_t)r->float_omr_pct,
            /* Main-axis auto margins of the flex item, 2026-09-29 (appended;
             * read_view mirrors this). See pv_run.flex_mauto. */
            (int32_t)r->flex_mauto,
            /* max-width as its own <length-percentage>, tanda 40 (appended;
             * read_view mirrors this). See pv_run.box_mw. */
            (int32_t)r->box_mw, (int32_t)r->box_mw_pct,
            /* Author @font-face match, spec/webfont.md (appended; read_view
             * mirrors this). See pv_run.fontface. A wf_name_hash, 0 = none;
             * bits ride the int32 channel untouched. */
            (int32_t)r->fontface,
            /* ::placeholder color of a text control, tanda 43 (appended;
             * read_view mirrors this). See pv_run.ph_color. */
            (int32_t)r->ph_color,
            /* text-wrap-style: balance, tanda 43 (appended). */
            /* bit 0 = text_balance; bit 1 = ctl_bare (the control's frame was cleared);
             * bit 2 = bg_inline (the background is an inline element's); bit 3 = ctl_dark;
             * bit 4 = unselectable; bits 5-6 = ctl_lock. */
            (int32_t)(r->text_balance | (r->ctl_bare << 1) | ((r->bg_inline & 1) << 2) | (r->ctl_dark << 3) | (r->unselectable << 4) | ((r->ctl_lock & 3) << 5)),
            /* the image's height is its CSS px height, tanda 43 (appended). */
            (int32_t)(r->img_h_css | (r->img_inline << 1) | (r->img_lazy << 2) | (r->img_strut << 3)),
            /* the float founder's own width halves, tanda 44 (appended). */
            (int32_t)r->float_w, (int32_t)r->float_w_pct, (int32_t)r->float_box,
            /* the empty line a <br> leaves, br-line tanda (appended). */
            (int32_t)r->br_line,
            /* the run's block element, br-line tanda (appended). */
            (int32_t)r->block_node,
            /* the item's justify-self (appended). */
            (int32_t)r->justify_self,
            /* the OUTERMOST float founder's own width halves (appended). */
            (int32_t)r->float_ow, (int32_t)r->float_ow_pct, (int32_t)r->float_obox,
            /* position:relative of the inline elements around the text (appended). */
            (int32_t)r->rel_dx, (int32_t)r->rel_dy,
            /* a text field's size in characters and lines (appended). */
            (int32_t)r->ctl_cols, (int32_t)r->ctl_rows,
            /* the hanging list marker (appended). */
            (int32_t)r->marker_len, (int32_t)r->marker_rgb,
            /* pv_run.clear_before (appended; read_view mirrors this). */
            (int32_t)r->clear_before,
            (int32_t)r->strut_fs, (int32_t)r->strut_lh, (int32_t)r->strut_family, (int32_t)r->strut_face
        };
        /* Wire order (unchanged): head, text|href|src|poster, A, grid, B,
         * select_opts|name|value. */
        if (tab_write_full(wfd, head, sizeof head) != 0
         || write_field(wfd, r->text) != 0
         || write_field(wfd, r->href) != 0
         || write_field(wfd, r->src) != 0
         || write_field(wfd, r->poster_src) != 0
         || tab_write_full(wfd, a, sizeof a) != 0
         || tab_write_full(wfd, gtw, sizeof gtw) != 0
         || tab_write_full(wfd, b, sizeof b) != 0
         || write_field(wfd, r->select_opts) != 0
         || write_field(wfd, r->name) != 0
         || write_field(wfd, r->value) != 0
         || write_field(wfd, r->font_list) != 0)
            return -1;
    }

    /* Box engine (Step D): the box TREE, after the run array. [nbox] then per box the
     * fixed-width fields in the SAME order read_view reconstructs them (the desync
     * gotcha). block_id is per-run above; here boxes[block_id] gives the decoration
     * + parent link. 2026-07-10 batch: 4 author-vertical-dimension fields appended
     * (height/min_h/max_h/min_w) -- the painter uses them in open_box. */
    size_t nb = pv_box_count(v);
    if (tab_write_full(wfd, &nb, sizeof nb) != 0) return -1;
    for (size_t bi = 0; bi < nb; ++bi) {
        const pv_box_def *bd = pv_box_at(v, bi);
        int32_t f[TAB_WIRE_BOX_F_N] = {
            (int32_t)bd->parent_id, (int32_t)bd->box_sizing,
            (int32_t)bd->pad_t, (int32_t)bd->pad_r, (int32_t)bd->pad_b, (int32_t)bd->pad_l,
            (int32_t)bd->bord_tw, (int32_t)bd->bord_rw, (int32_t)bd->bord_bw, (int32_t)bd->bord_lw,
            (int32_t)bd->bord_ts, (int32_t)bd->bord_rs, (int32_t)bd->bord_bs, (int32_t)bd->bord_ls,
            (int32_t)bd->bord_tc, (int32_t)bd->bord_rc, (int32_t)bd->bord_bc, (int32_t)bd->bord_lc,
            (int32_t)bd->border_radius,
            (int32_t)bd->bsh_dx, (int32_t)bd->bsh_dy, (int32_t)bd->bsh_blur,
            (int32_t)bd->bsh_spread, (int32_t)bd->bsh_color, (int32_t)bd->bsh_inset,
            (int32_t)bd->outline_w, (int32_t)bd->outline_style, (int32_t)bd->outline_color,
            (int32_t)bd->box_l, (int32_t)bd->box_r, (int32_t)bd->box_w, (int32_t)bd->box_center,
            (int32_t)bd->bg_rgb,
            /* positioning (appended; read_view reads these at the same indices) */
            (int32_t)bd->position,
            (int32_t)bd->inset_top, (int32_t)bd->inset_right,
            (int32_t)bd->inset_bottom, (int32_t)bd->inset_left,
            (int32_t)bd->z_index,
            /* visibility / overflow / cursor (appended; read_view mirrors this) */
            (int32_t)bd->visibility,
            (int32_t)bd->overflow_x, (int32_t)bd->overflow_y,
            (int32_t)bd->cursor,
            /* outline-offset + aspect-ratio (appended; read_view mirrors this) */
            (int32_t)bd->outline_offset,
            (int32_t)bd->aspect_num, (int32_t)bd->aspect_den,
            /* 2026-07-10 author vertical dimensions (appended; read_view mirrors this) */
            (int32_t)bd->box_h, (int32_t)bd->box_min_h, (int32_t)bd->box_max_h,
            (int32_t)bd->box_min_w,
            /* 2026-07-10 wiring batch: pointer-events (appended; read_view mirrors this) */
            (int32_t)bd->pointer_events,
            /* Hito 32: symbolic per-mille width cap (appended; read_view mirrors this) */
            (int32_t)bd->box_w_pct,
            /* linear-gradient background (2026-07-11; read_view mirrors this) */
            (int32_t)bd->grad_n, (int32_t)bd->grad_angle,
            (int32_t)bd->grad_c0, (int32_t)bd->grad_c1,
            (int32_t)bd->grad_c2, (int32_t)bd->grad_c3,
            /* box-level opacity, M1.1 increment 3 (appended; read_view mirrors this) */
            (int32_t)bd->opacity,
            /* mix-blend-mode / isolation, M1.1 increment 4 (appended; read_view mirrors) */
            (int32_t)bd->mix_blend, (int32_t)bd->isolation,
            /* transform translate offsets, M1.2 (appended; read_view mirrors this) */
            (int32_t)bd->transform_tx, (int32_t)bd->transform_ty,
            /* transform scale/rotate, M1.2b (appended; read_view mirrors this) */
            (int32_t)bd->transform_sx, (int32_t)bd->transform_sy,
            (int32_t)bd->transform_rotate,
            /* background-image size/repeat, 2026-07-16 (appended; read_view mirrors) */
            (int32_t)bd->bg_size, (int32_t)bd->bg_repeat,
            /* animation-duration, Phase R1 (appended; read_view mirrors this) */
            (int32_t)bd->anim_duration_ms,
            /* filter, Phase R3 */
            (int32_t)bd->filter_blur, (int32_t)bd->filter_grayscale,
            /* background-position, R5a */
            (int32_t)bd->bg_pos_x, (int32_t)bd->bg_pos_y,
            /* radial gradient flag, R5c */
            (int32_t)bd->bg_grad_radial,
            /* gradient stop positions, R5d */
            (int32_t)bd->bg_grad_pos[0], (int32_t)bd->bg_grad_pos[1],
            (int32_t)bd->bg_grad_pos[2], (int32_t)bd->bg_grad_pos[3],
            /* animation iterations/timing, Phase R1b */
            (int32_t)bd->anim_iterations, (int32_t)bd->anim_timing,
            /* Phase R4: animation direction, fill-mode, delay */
            (int32_t)bd->anim_direction, (int32_t)bd->anim_fill_mode,
            (int32_t)bd->anim_delay_ms,
            /* Phase R1c: resolved @keyframes data */
            (int32_t)bd->anim_nkf,
            (int32_t)bd->anim_kf_pct[0], (int32_t)bd->anim_kf_pct[1],
            (int32_t)bd->anim_kf_pct[2], (int32_t)bd->anim_kf_pct[3],
            (int32_t)bd->anim_kf_pct[4], (int32_t)bd->anim_kf_pct[5],
            (int32_t)bd->anim_kf_pct[6], (int32_t)bd->anim_kf_pct[7],
            (int32_t)bd->anim_kf_val[0], (int32_t)bd->anim_kf_val[1],
            (int32_t)bd->anim_kf_val[2], (int32_t)bd->anim_kf_val[3],
            (int32_t)bd->anim_kf_val[4], (int32_t)bd->anim_kf_val[5],
            (int32_t)bd->anim_kf_val[6], (int32_t)bd->anim_kf_val[7],
            /* Phase R1d: transform keyframe values */
            (int32_t)bd->anim_kf_tx[0],  (int32_t)bd->anim_kf_tx[1],
            (int32_t)bd->anim_kf_tx[2],  (int32_t)bd->anim_kf_tx[3],
            (int32_t)bd->anim_kf_tx[4],  (int32_t)bd->anim_kf_tx[5],
            (int32_t)bd->anim_kf_tx[6],  (int32_t)bd->anim_kf_tx[7],
            (int32_t)bd->anim_kf_ty[0],  (int32_t)bd->anim_kf_ty[1],
            (int32_t)bd->anim_kf_ty[2],  (int32_t)bd->anim_kf_ty[3],
            (int32_t)bd->anim_kf_ty[4],  (int32_t)bd->anim_kf_ty[5],
            (int32_t)bd->anim_kf_ty[6],  (int32_t)bd->anim_kf_ty[7],
            (int32_t)bd->anim_kf_sx[0],  (int32_t)bd->anim_kf_sx[1],
            (int32_t)bd->anim_kf_sx[2],  (int32_t)bd->anim_kf_sx[3],
            (int32_t)bd->anim_kf_sx[4],  (int32_t)bd->anim_kf_sx[5],
            (int32_t)bd->anim_kf_sx[6],  (int32_t)bd->anim_kf_sx[7],
            (int32_t)bd->anim_kf_sy[0],  (int32_t)bd->anim_kf_sy[1],
            (int32_t)bd->anim_kf_sy[2],  (int32_t)bd->anim_kf_sy[3],
            (int32_t)bd->anim_kf_sy[4],  (int32_t)bd->anim_kf_sy[5],
            (int32_t)bd->anim_kf_sy[6],  (int32_t)bd->anim_kf_sy[7],
            (int32_t)bd->anim_kf_rot[0], (int32_t)bd->anim_kf_rot[1],
            (int32_t)bd->anim_kf_rot[2], (int32_t)bd->anim_kf_rot[3],
            (int32_t)bd->anim_kf_rot[4], (int32_t)bd->anim_kf_rot[5],
            (int32_t)bd->anim_kf_rot[6], (int32_t)bd->anim_kf_rot[7],
            /* Phase R1e: background/foreground color keyframes */
            (int32_t)bd->anim_kf_bg[0],  (int32_t)bd->anim_kf_bg[1],
            (int32_t)bd->anim_kf_bg[2],  (int32_t)bd->anim_kf_bg[3],
            (int32_t)bd->anim_kf_bg[4],  (int32_t)bd->anim_kf_bg[5],
            (int32_t)bd->anim_kf_bg[6],  (int32_t)bd->anim_kf_bg[7],
            (int32_t)bd->anim_kf_fg[0],  (int32_t)bd->anim_kf_fg[1],
            (int32_t)bd->anim_kf_fg[2],  (int32_t)bd->anim_kf_fg[3],
            (int32_t)bd->anim_kf_fg[4],  (int32_t)bd->anim_kf_fg[5],
            (int32_t)bd->anim_kf_fg[6],  (int32_t)bd->anim_kf_fg[7],
            /* Phase R3b: expanded filter functions */
            (int32_t)bd->filter_brightness, (int32_t)bd->filter_contrast,
            (int32_t)bd->filter_sepia, (int32_t)bd->filter_invert,
            (int32_t)bd->filter_saturate, (int32_t)bd->filter_hue_rotate,
            /* M1.2c: skew + transform-origin (appended; read_view mirrors this) */
            (int32_t)bd->transform_skx, (int32_t)bd->transform_sky,
            (int32_t)bd->transform_ox, (int32_t)bd->transform_oy,
            /* backdrop-filter blur, 2026-07-19 (appended; read_view mirrors) */
            (int32_t)bd->backdrop_blur,
            /* background alpha percent, 2026-07-19 (appended; read_view mirrors) */
            (int32_t)bd->bg_alpha,
            /* filter: drop-shadow, 2026-07-19 (appended; read_view mirrors) */
            (int32_t)bd->filter_drop_dx, (int32_t)bd->filter_drop_dy,
            (int32_t)bd->filter_drop_blur, (int32_t)bd->filter_drop_color,
            /* clip: rect() (P3) + explicit-height flag (Stage 2c), 2026-07-30.
             * These were set by page_view but never crossed the pipe: the read
             * side zero-filled them, and clip 0/0/0/0 (a VALID rect, not the
             * PV_LEN_UNSET sentinel) clipped every positioned box to nothing. */
            (int32_t)bd->clip_top, (int32_t)bd->clip_right,
            (int32_t)bd->clip_bottom, (int32_t)bd->clip_left,
            (int32_t)bd->box_h_set,
            /* css display, 2026-07-30 (appended; read_view mirrors). An
             * inline-level box shrink-wraps instead of filling its line. */
            (int32_t)bd->display,
            /* <length-percentage> halves, 2026-08-12 (appended; read_view
             * mirrors). A percentage cannot be resolved before layout, so it
             * crosses the pipe symbolically beside its px twin. */
            (int32_t)bd->box_l_pct, (int32_t)bd->box_r_pct,
            (int32_t)bd->box_min_w_pct,
            (int32_t)bd->pad_t_pct, (int32_t)bd->pad_r_pct,
            (int32_t)bd->pad_b_pct, (int32_t)bd->pad_l_pct,
            (int32_t)bd->inset_top_pct, (int32_t)bd->inset_right_pct,
            (int32_t)bd->inset_bottom_pct, (int32_t)bd->inset_left_pct,
            /* Multi-column container params, 2026-08-12 (appended; read_view
             * mirrors this). */
            (int32_t)bd->col_count, (int32_t)bd->col_width, (int32_t)bd->col_gap,
            (int32_t)bd->col_fill, (int32_t)bd->col_span,
            (int32_t)bd->col_rule_w, (int32_t)bd->col_rule_style,
            (int32_t)bd->col_rule_color,
            /* border-radius corners + their percentage halves, 2026-08-12
             * (appended; read_view mirrors this). */
            (int32_t)bd->border_radius_tr, (int32_t)bd->border_radius_br,
            (int32_t)bd->border_radius_bl,
            (int32_t)bd->radius_tl_pct, (int32_t)bd->radius_tr_pct,
            (int32_t)bd->radius_br_pct, (int32_t)bd->radius_bl_pct,
            /* translate() percentage halves, 2026-08-12. */
            (int32_t)bd->transform_tx_pct, (int32_t)bd->transform_ty_pct,
            /* line-clamp, 2026-08-12. */
            (int32_t)bd->line_clamp,
            /* The box's OWN vertical margins + the UA identity to fall back on,
             * 2026-08-14 (appended; read_view mirrors this). Without them the
             * painter has no margin to collapse against its neighbour and a
             * text-less decorated block loses its vertical spacing entirely. */
            (int32_t)bd->box_mt, (int32_t)bd->box_mb,
            (int32_t)bd->box_mt_pct, (int32_t)bd->box_mb_pct,
            (int32_t)bd->ua_tag, (int32_t)bd->font_px,
            /* background-position percentage halves + background-size's explicit
             * component pair, 2026-08-16 (appended; read_view mirrors this). */
            (int32_t)bd->bg_pos_x_pct, (int32_t)bd->bg_pos_y_pct,
            (int32_t)bd->bg_size_w, (int32_t)bd->bg_size_h,
            (int32_t)bd->bg_size_w_pct, (int32_t)bd->bg_size_h_pct,
            (int32_t)bd->node_id,
            /* max-width as its own <length-percentage>, tanda 40 (appended). */
            (int32_t)bd->box_mw, (int32_t)bd->box_mw_pct,
            /* explicit min-width (incl. 0), 2026-10-15 (read_view mirrors). */
            (int32_t)bd->box_min_w_set,
            /* the line's text-align for an inline-level box, tanda 43. */
            (int32_t)bd->line_align,
            (int32_t)bd->box_w_intrinsic,
            /* flex-column free-space share (read_view mirrors). */
            (int32_t)bd->col_grow, (int32_t)bd->col_mauto,
            /* box-shadow layer count + layers 2..4 (read_view mirrors). */
            (int32_t)bd->bsh_n,
            (int32_t)bd->bsh_x[0][0], (int32_t)bd->bsh_x[0][1], (int32_t)bd->bsh_x[0][2],
            (int32_t)bd->bsh_x[0][3], (int32_t)bd->bsh_x[0][4], (int32_t)bd->bsh_x[0][5],
            (int32_t)bd->bsh_x[1][0], (int32_t)bd->bsh_x[1][1], (int32_t)bd->bsh_x[1][2],
            (int32_t)bd->bsh_x[1][3], (int32_t)bd->bsh_x[1][4], (int32_t)bd->bsh_x[1][5],
            (int32_t)bd->bsh_x[2][0], (int32_t)bd->bsh_x[2][1], (int32_t)bd->bsh_x[2][2],
            (int32_t)bd->bsh_x[2][3], (int32_t)bd->bsh_x[2][4], (int32_t)bd->bsh_x[2][5],
            /* unresolved height percentage of an absolute box (read_view mirrors). */
            (int32_t)bd->box_h_pct,
            /* radial-gradient geometry, 2026-10-20 */
            (int32_t)bd->bg_rad_size, (int32_t)bd->bg_rad_cx, (int32_t)bd->bg_rad_cy,
            (int32_t)bd->bg_rad_rx, (int32_t)bd->bg_rad_ry,
            (int32_t)bd->canvas_bg,
            /* mask, 2026-10-20 */
            (int32_t)bd->mask_n, (int32_t)bd->mask_comp, (int32_t)bd->mask_clip,
            (int32_t)bd->mask_w[0], (int32_t)bd->mask_w[1], (int32_t)bd->mask_w[2],
            (int32_t)bd->mask_w[3], (int32_t)bd->mask_w[4], (int32_t)bd->mask_w[5],
            (int32_t)bd->mask_ref1,
            /* clip-path: inset() per-mille halves of the clip edges, 2026-10-21 */
            (int32_t)bd->clip_top_pm, (int32_t)bd->clip_right_pm,
            (int32_t)bd->clip_bottom_pm, (int32_t)bd->clip_left_pm,
            /* background-clip padding-box/content-box, 2026-10-24 (appended; read_view mirrors) */
            (int32_t)bd->bg_clip,
            /* mask-image url() layer geometry, tanda 83 (CSS_MG_* order) */
            (int32_t)bd->mask_geo[0], (int32_t)bd->mask_geo[1], (int32_t)bd->mask_geo[2],
            (int32_t)bd->mask_geo[3], (int32_t)bd->mask_geo[4], (int32_t)bd->mask_geo[5],
            (int32_t)bd->mask_geo[6], (int32_t)bd->mask_geo[7], (int32_t)bd->mask_geo[8],
            (int32_t)bd->mask_geo[9],
            /* static position of an inline-level out-of-flow box, tanda 108 */
            (int32_t)bd->oof_inline,
            /* a <button> centres its contents vertically, tanda 125 */
            (int32_t)bd->vcenter,
            /* the box reaches below its floats, tanda 126 */
            (int32_t)bd->holds_floats,
            (int32_t)bd->clear, (int32_t)bd->box_min_h_set,
            (int32_t)bd->box_max_h_zero, (int32_t)bd->legend, (int32_t)bd->valign,
        };
        if (tab_write_full(wfd, f, sizeof f) != 0) return -1;
        /* background-image url() text, 2026-07-16: length-prefixed like the run
         * string fields above (bg_image_url is bounded PV_BG_URL_MAX but travels
         * as a normal string field, not padded raw bytes -- read_view bounds it
         * the same way read_field already bounds every other string here). */
        if (write_field(wfd, bd->bg_image_url) != 0) return -1;
        if (write_field(wfd, bd->bg_image_url2) != 0) return -1;
        if (write_field(wfd, bd->mask_url) != 0) return -1;
        /* R8: ::before/::after generated content text. */
        if (write_field(wfd, bd->content_str) != 0) return -1;
        if (write_field(wfd, bd->content_before_str) != 0) return -1;
        if (write_field(wfd, bd->content_after_str) != 0) return -1;
        /* Phase R4: @keyframes animation name (forward compat, requires the
         * @keyframes engine to be useful). */
        if (write_field(wfd, bd->anim_name) != 0) return -1;
    }

    /* Container table (2026-07-31), after the box tree: [ncont] then per container
     * its fixed-width fields, same order read_view reconstructs them. A run's
     * cont_id indexes this array; parent_id/parent_item make a nested container one
     * item of its parent. Without this the whole nesting feature would be invisible
     * on the far side -- the recurring "a field that does not cross the codec is a
     * dead feature" trap. */
    size_t nc = pv_cont_count(v);
    if (tab_write_full(wfd, &nc, sizeof nc) != 0) return -1;
    for (size_t ci = 0; ci < nc; ++ci) {
        const pv_cont_def *cd = pv_cont_at(v, ci);
        int32_t cf[33 + 3 * PV_GRID_TRACKS];
        size_t k = 0;
        cf[k++] = (int32_t)cd->parent_id;
        cf[k++] = (int32_t)cd->parent_item;
        cf[k++] = (int32_t)cd->display;
        cf[k++] = (int32_t)cd->gap;
        cf[k++] = (int32_t)cd->justify;
        cf[k++] = (int32_t)cd->cols;
        cf[k++] = (int32_t)cd->rows;
        cf[k++] = (int32_t)cd->direction;
        cf[k++] = (int32_t)cd->wrap;
        cf[k++] = (int32_t)cd->row_gap;
        cf[k++] = (int32_t)cd->align_items;
        cf[k++] = (int32_t)cd->align_content;
        cf[k++] = (int32_t)cd->justify_items;
        cf[k++] = (int32_t)cd->grid_flow;
        cf[k++] = (int32_t)cd->box_id;
        cf[k++] = (int32_t)cd->anon_row;
        cf[k++] = (int32_t)cd->is_table;
        cf[k++] = (int32_t)cd->box_own;
        cf[k++] = (int32_t)cd->is_item;
        /* item flex props of a nested container (2026-08-01; read_view mirrors). */
        cf[k++] = (int32_t)cd->item_grow;
        cf[k++] = (int32_t)cd->item_shrink;
        cf[k++] = (int32_t)cd->item_basis;
        cf[k++] = (int32_t)cd->item_order;
        cf[k++] = (int32_t)cd->item_align_self;
        cf[k++] = (int32_t)cd->item_mauto;
        cf[k++] = (int32_t)cd->item_col_start;
        cf[k++] = (int32_t)cd->item_col_span;
        cf[k++] = (int32_t)cd->item_row_start;
        cf[k++] = (int32_t)cd->item_row_span;
        cf[k++] = (int32_t)cd->node_id;
        cf[k++] = (int32_t)cd->item_justify_self;
        for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) cf[k++] = (int32_t)cd->col_w[gk];
        for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) cf[k++] = (int32_t)cd->row_h[gk];
        for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) cf[k++] = (int32_t)cd->col_min[gk];
        cf[k++] = (int32_t)cd->auto_col;
        cf[k++] = (int32_t)cd->auto_col_min;
        if (tab_write_full(wfd, cf, sizeof cf) != 0) return -1;
    }
    /* CSS 2.1 §14.2: canvas background + root <html> layout properties. These
     * are pv_view-level fields (not per-run or per-box). Written after the box
     * tree; read_view reads them in the same order. */
    {
        int32_t view_hdr[11] = {
            (int32_t)v->canvas_bg, (int32_t)v->html_max_width,
            (int32_t)v->html_margin_top, (int32_t)v->html_center,
            (int32_t)v->root_m[0], (int32_t)v->root_m[1],
            (int32_t)v->root_m[2], (int32_t)v->root_m[3],
            (int32_t)v->scroll_smooth,
            (int32_t)v->scroll_pad_top, (int32_t)v->scroll_pad_bottom,
        };
        if (tab_write_full(wfd, view_hdr, sizeof view_hdr) != 0) return -1;
    }
    /* The long data: images its boxes name (spec/data_refs.md): count, then each content. */
    {
        uint32_t nd = (uint32_t)v->data.n;
        if (tab_write_full(wfd, &nd, sizeof nd) != 0) return -1;
        for (uint32_t i = 0; i < nd; ++i)
            if (write_field(wfd, v->data.v[i].url) != 0) return -1;
    }
    /* Scripted canvas pixels (spec/js_canvas.md 4): count, then per canvas node/w/h + bytes. */
    {
        uint32_t ncanv = (uint32_t)pv_canvas_count(v);
        if (tab_write_full(wfd, &ncanv, sizeof ncanv) != 0) return -1;
        for (uint32_t i = 0; i < ncanv; ++i) {
            const pv_canvas *c = pv_canvas_at(v, i);
            int32_t hdr[3] = { c->node, (int32_t)c->w, (int32_t)c->h };
            if (tab_write_full(wfd, hdr, sizeof hdr) != 0
                || tab_write_full(wfd, c->data, (size_t)c->stride * c->h) != 0) return -1;
        }
    }
    return write_links(wfd, &v->links);
}

/* Console section (Freebug): [n:int32] then per entry
 * [level:int32][line:int32][col:int32][flen:size_t][file][elen:size_t][text].
 * n is bounded by FB_MAX_ENTRIES, elen by FB_MAX_ENTRY_BYTES and flen by
 * FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify
 * the stream. file is the source name of an error's throw site (developer aid). */
int write_console(int wfd, const fb_buffer *log) {
    int32_t n = (int32_t)fb_buffer_count(log);
    if (tab_write_full(wfd, &n, sizeof n) != 0) return -1;
    for (int32_t i = 0; i < n; ++i) {
        const fb_entry *e = fb_buffer_at(log, (size_t)i);
        int32_t level = e->level;
        int32_t line  = e->line;
        int32_t col   = e->col;
        size_t  flen  = (e->file != NULL) ? strlen(e->file) : 0;
        size_t  elen  = e->len;
        if (flen > FB_MAX_FILE_BYTES) flen = FB_MAX_FILE_BYTES;
        if (tab_write_full(wfd, &level, sizeof level) != 0
         || tab_write_full(wfd, &line, sizeof line) != 0
         || tab_write_full(wfd, &col, sizeof col) != 0
         || tab_write_full(wfd, &flen, sizeof flen) != 0
         || (flen != 0 && tab_write_full(wfd, e->file, flen) != 0)
         || tab_write_full(wfd, &elen, sizeof elen) != 0
         || (elen != 0 && tab_write_full(wfd, e->text, elen) != 0))
            return -1;
    }
    return 0;
}

/* Response: [ok:int32][title_len][title][text_len][text][view][navreq_len][navreq][nav_replace:int32][console].
 * navreq is the RAW (unresolved) navigation the page's JS requested; the parent gates it
 * with ln_resolve. On any failure the page is reset and ok==0 is reported (no partial state). */
/* Milliseconds of `budget_ms` still left since `start` (CLOCK_MONOTONIC), 0 if spent.
 * Used to share one page-wide JS budget across the inline scripts run individually. */
uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms) {
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    int64_t elapsed = (int64_t)(now.tv_sec - start->tv_sec) * 1000
                    + (now.tv_nsec - start->tv_nsec) / 1000000;
    if (elapsed < 0) elapsed = 0;
    if ((uint64_t)elapsed >= budget_ms) return 0;
    return budget_ms - (uint64_t)elapsed;
}

/* Content-Type gate for an external script's response (anti type-confusion, fail
 * closed for real content types): accept a missing/empty type -- classic-script
 * behaviour -- or one containing "javascript"/"ecmascript"; refuse anything else,
 * so an HTML error page or a JSON body is never evaluated as script. */
int ctype_is_javascript(const char *ctype) {
    if (ctype == NULL || ctype[0] == '\0') return 1;
    return strcasestr(ctype, "javascript") != NULL
        || strcasestr(ctype, "ecmascript") != NULL;
}

/* Content-Type gate for an external stylesheet (Hito 27), same shape as the script
 * gate: a missing/empty type is accepted, anything else must mention "css" -- an
 * HTML 404 page or a script body is never parsed as a sheet. */
int ctype_is_css(const char *ctype) {
    if (ctype == NULL || ctype[0] == '\0') return 1;
    return strcasestr(ctype, "css") != NULL;
}

/* Freebug note about an external subresource (script/stylesheet) that was not
 * used (skipped or refused). The raw hostile src is bounded by the message
 * buffer; freebug caps the entry. */
void log_external_skip(fb_buffer *log, const char *kind, const char *why,
                              const char *src) {
    char msg[512];
    int m = snprintf(msg, sizeof msg, "external %s %s: %s", kind, why, src);
    if (m < 0) return;
    size_t ml = ((size_t)m < sizeof msg) ? (size_t)m : sizeof msg - 1;
    (void)fb_buffer_push(log, FB_WARN, msg, ml);
}

/* Injects PV_VIDEO runs from DOM-index video elements directly into the view,
 * bypassing the Lexbor tree walk which may miss them due to jQuery corruption
 * of sibling/child pointers. Scans cs->idx for <video> elements with non-empty
 * src, connected to the document, and appends the first one found via pv_append_video. Skips if the view
 * already contains a PV_VIDEO run (avoids duplicates on repeated injection).
 * Call after every pv_build_styled so video survives both the initial load and
 * timer ticks. */
void inject_video_into_view(child_state *cs, pv_view **vp) {
    if (cs == NULL || cs->idx == NULL || vp == NULL || *vp == NULL) return;
    /* Skip if the view already has a video run (already injected). */
    size_t nviews = pv_count(*vp);
    for (size_t i = 0; i < nviews; i++) {
        const pv_run *r = pv_at(*vp, i);
        if (r != NULL && r->kind == PV_VIDEO) return;
    }
    if (dom_get_by_tag(cs->idx, "video", NULL, 0) == 0) return;
    size_t nvids = dom_get_by_tag(cs->idx, "video", NULL, 0);
    dom_node_id *vids = (dom_node_id *)calloc(nvids, sizeof(dom_node_id));
    if (vids == NULL) return;
    size_t filled = dom_get_by_tag(cs->idx, "video", vids, nvids);
    for (size_t i = 0; i < filled; i++) {
        size_t sl = 0;
        /* A media element outside the document has no box (script-made, never inserted). */
        if (!dom_is_connected(cs->idx, vids[i])) continue;
        const char *src = dom_get_attribute(cs->idx, vids[i], "src", &sl);
        if (src != NULL && sl > 0) {
            pv_append_video(*vp, 0, 1, NULL, src, NULL, -1, -1);
            break;
        }
    }
    free(vids);
}

/* A data: script/module (spec/data_url.md 2b): decoded locally -- it opens no
 * network, so it runs for any JS page -- and only when its type is JavaScript.
 * Returns the owned source (length in *len) or NULL. */
char *data_script(const char *url, size_t *len) {
    char mime[128];
    uint8_t *bytes = NULL;
    size_t n = 0;
    *len = 0;
    if (du_decode(url, mime, sizeof mime, &bytes, &n) != DU_OK) return NULL;
    if (!ctype_is_javascript(mime)) { free(bytes); return NULL; }
    *len = n;
    return (char *)bytes;
}
