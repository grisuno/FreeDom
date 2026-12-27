/*
 * tab_child — the worker (child) side: page state, the view codec writer
 * (write_view) and DOM/computed-style signatures.
 */

#define _GNU_SOURCE

#include "tab_internal.h"
#include "sri.h"
#include "js_webauthn.h"
#include "gl_wire.h"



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

uint64_t child_now_us(void) {
    return (uint64_t)(prof_now_ms() * 1000.0);
}

shc_cache *child_sheets(child_state *cs) {
    if (cs->sheets == NULL) {
        cs->sheets = shc_new(0);
        shc_set_clock(cs->sheets, child_now_us);
    }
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
    child_motion_free(cs);
    memset(&cs->state_drawn, 0, sizeof cs->state_drawn);
    cs->hover_left = 0;
    pv_computed_free(cs->computed);
    cs->computed = NULL;
    if (cs->xport != NULL) cs->xseq = jx_port_seq(cs->xport);
    jx_port_free(cs->xport);
    cs->xport = NULL;
    jdbg_free(cs->dbg);
    cs->dbg = NULL;
    if (cs->js != NULL) { js_context_free(cs->js); cs->js = NULL; }
    jme_state_free(cs->mse);
    cs->mse = NULL;
    jau_state_free(cs->audio);
    cs->audio = NULL;
    cs->repl_api = 0;
    if (cs->click != NULL) { jd_click_state_free(cs->click); cs->click = NULL; }
    if (cs->idx != NULL) { dom_free(cs->idx); cs->idx = NULL; }
    if (cs->doc != NULL) { hp_document_free(cs->doc); cs->doc = NULL; }
    free(cs->extern_css);
    cs->extern_css = NULL;
    cs->extern_css_len = 0;
    free(cs->faces);
    cs->faces = NULL;
    cs->faces_parse = 0;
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
    child_base_forget(cs);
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
    pv_computed_stamp(cs->computed, gen * 1099511628211ULL + child_state_serial(cs) + 1);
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
    int which = strncmp(prop, "::before ", 9) == 0 ? CSS_PSEUDO_BEFORE : strncmp(prop, "::after ", 8) == 0 ? CSS_PSEUDO_AFTER : 0;
    if (which != 0) {
        prop = strchr(prop, ' ') + 1;
        if (pv_computed_pseudo(cs->computed, dom_native_node(cs->idx, h), which, &st, &font_px, &inherited) != 0) return 0;
        const char *text = which == CSS_PSEUDO_BEFORE ? st.content_before_str : st.content_after_str;
        if (text[0] == '\0') text = st.content_str;
        if (strcmp(prop, "content") == 0) {                   /* "none" when the pseudo-element is not made */
            int on = st.content_on == 1 || (which == CSS_PSEUDO_BEFORE ? st.content_before_on : st.content_after_on) == 1 || text[0] != '\0';
            int n = on ? snprintf(out, cap, "\"%s\"", text) : snprintf(out, cap, "none");
            if (n < 0 || (size_t)n >= cap) { out[0] = '\0'; return 0; }
            return n;
        }
        ccm_input pin = { &st, font_px, inherited, "span", 0, -1.0, -1.0 };
        return (int)ccm_get(&pin, prop, out, cap);
    }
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
    ccm_input in = { &st, font_px, inherited, tagbuf[0] != '\0' ? tagbuf : NULL, item, -1.0, -1.0 };
    jg_rect box;
    int client[2];
    if ((strncmp(prop, "transform", 9) == 0 || strcmp(prop, "perspective-origin") == 0) && child_rect(cs, h, &box, client)) {
        in.box_w = box.lw;
        in.box_h = box.lh;
    }
    return (int)ccm_get(&in, prop, out, cap);
}

static void net_reply_free(net_reply *r) { free(r->body); free(r->ctype); free(r->hdrs); memset(r, 0, sizeof *r); }

/* Writes one subrequest frame under `tag`; validates like every other worker-side limit. */
static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url,
                              const char *body, size_t body_len, const char *req_headers) {
    if (cs == NULL || !cs->net_active) return -1;
    if (cs->subreq_used >= TAB_MAX_SUBREQ) return -1;
    char abs[URL_MAX_LEN];
    url = child_abs(cs, url, abs, sizeof abs);
    size_t mlen = (method != NULL) ? strlen(method) : 0;
    size_t ulen = (url != NULL) ? strlen(url) : 0;
    if (ulen == 0 || ulen > TAB_MAX_URL || mlen > 16 || body_len > TAB_MAX_UPLOAD)
        return -1;
    /* The line that names the destination also says which element asks: the parent judges the redirects. */
    rqm_ask ask = { .dest = RQM_FETCH };
    char who[RQM_NONCE_MAX + 16];
    const char *rest = rqm_take_ask(req_headers, &ask);
    if (ask.nonce[0] == '\0' && !ask.inserted && (cspr_kind(ask.dest) == CSPM_SCRIPT || ask.dest == RQM_STYLE))
        (void)rqm_take_ask(rqm_ask_line(ask.dest, cs->csp_who.nonce, 0, rqm_ask_rpolicy(&ask, cs->who_rp), who), &ask);
    if (!child_csp_request_ok(cs, url, &ask)) return -1;
    (void)rqm_ask_line(ask.dest, ask.nonce, ask.inserted, ask.own_rp, who);
    size_t wlen = strlen(who), hlen = (rest != NULL) ? strlen(rest) : 0;
    if (hlen > RP_HDR_MAX_BYTES - wlen) hlen = 0;      /* over the cap: the page's headers are dropped */
    size_t block = wlen + hlen;
    cs->subreq_used++;
    if (tab_write_full(cs->wfd, &tag, 1) != 0
     || tab_write_full(cs->wfd, &mlen, sizeof mlen) != 0
     || (mlen != 0 && tab_write_full(cs->wfd, method, mlen) != 0)
     || tab_write_full(cs->wfd, &ulen, sizeof ulen) != 0
     || tab_write_full(cs->wfd, url, ulen) != 0
     || tab_write_full(cs->wfd, &body_len, sizeof body_len) != 0
     || (body_len != 0 && tab_write_full(cs->wfd, body, body_len) != 0)
     || tab_write_full(cs->wfd, &block, sizeof block) != 0
     || tab_write_full(cs->wfd, who, wlen) != 0
     || (hlen != 0 && tab_write_full(cs->wfd, rest, hlen) != 0))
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

/* jc_text_fn: the trusted parent shapes; what comes back is checked before it is drawn. */
int child_text(void *vctx, const cvt_req *q, const char *family, const char *text, cvt_metrics *m, float **path) {
    child_state *cs = (child_state *)vctx;
    *path = NULL;
    if (cs == NULL || !cs->net_active || !cvt_req_ok(q)) return -1;
    uint8_t tag = TAG_TEXT;
    uint32_t ok = 0;
    if (tab_write_full(cs->wfd, &tag, 1) != 0 || tab_write_full(cs->wfd, q, sizeof *q) != 0 ||
        tab_write_full(cs->wfd, family, q->family_len) != 0 || tab_write_full(cs->wfd, text, q->text_len) != 0 ||
        tab_read_full(cs->rfd, &ok, sizeof ok) != 0) return -1;
    if (ok == 0) return -1;
    if (tab_read_full(cs->rfd, m, sizeof *m) != 0 || m->npath > CVT_MAX_PATH) return -1;
    if (m->npath == 0) return 0;
    float *p = (float *)calloc(m->npath, sizeof *p);
    if (p == NULL || tab_read_full(cs->rfd, p, m->npath * sizeof *p) != 0 || !cvt_check(p, m->npath)) { free(p); return -1; }
    *path = p;
    return 0;
}

/* jm_frames_fn: the media bytes go to the trusted parent, which decodes them in the isolated
 * decoder process; the reply is validated frame by frame (mf_read). Same window and quota as a
 * subrequest. */
static int send_media(child_state *cs, uint8_t tag, const uint8_t *bytes, size_t len) {
    if (cs == NULL || !cs->net_active || cs->subreq_used >= TAB_MAX_SUBREQ
        || bytes == NULL || len == 0 || len > MF_MAX_INPUT) return -1;
    cs->subreq_used++;
    return tab_write_full(cs->wfd, &tag, 1) == 0 && tab_write_full(cs->wfd, &len, sizeof len) == 0
           && tab_write_full(cs->wfd, bytes, len) == 0 ? 0 : -1;
}

int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out) {
    child_state *cs = (child_state *)vctx;
    mf_init(out);
    return send_media(cs, TAG_MEDIA, bytes, len) == 0 ? mf_read(fd_read_io, &cs->rfd, out) : -1;
}

/* jau_decode_fn */
int child_media_pcm(void *vctx, const uint8_t *bytes, size_t len, mpc_set *out) {
    child_state *cs = (child_state *)vctx;
    mpc_init(out);
    return send_media(cs, TAG_PCM, bytes, len) == 0 ? mpc_read(fd_read_io, &cs->rfd, out) : -1;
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

/* Writes s at w as the inside of a JS string literal: every byte outside [A-Za-z0-9] is escaped (\xHH below
 * 0x80, %HH above, which is what a URL means by it), so no value can close the literal. Up to 4 bytes each. */
static char *put_literal(char *w, const char *s) {
    static const char hex[] = "0123456789abcdef";
    for (; *s != '\0'; ++s) {
        const unsigned char c = (unsigned char)*s;
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) { *w++ = (char)c; continue; }
        if (c < 0x80) { *w++ = '\\'; *w++ = 'x'; } else *w++ = '%';
        *w++ = hex[c >> 4];
        *w++ = hex[c & 15];
    }
    return w;
}

/* Hands a parser-inserted <script async src> to the page's dynamic-script loader (js_dynscript
 * __startParserAsync), with its integrity. 0 = handed over; -1 = not available (the caller fetches it the
 * blocking way). */
int child_start_parser_async(child_state *cs, const char *src, const char *integrity) {
    if (cs->js == NULL || src == NULL) return -1;
    const char *meta = integrity != NULL ? integrity : "";
    const size_t n = strlen(src), m = strlen(meta);
    if (n > URL_MAX_LEN || m > URL_MAX_LEN) return -1;
    static const char pre[] = "typeof __startParserAsync==='function'?(__startParserAsync(\"";
    static const char mid[] = "\",\"", post[] = "\"),1):0";
    char *code = (char *)malloc(sizeof pre + sizeof mid + sizeof post + (n + m) * 4);
    if (code == NULL) return -1;
    memcpy(code, pre, sizeof pre - 1);
    char *w = put_literal(code + sizeof pre - 1, src);
    memcpy(w, mid, sizeof mid - 1);
    w = put_literal(w + sizeof mid - 1, meta);
    memcpy(w, post, sizeof post - 1);
    w += sizeof post - 1;
    js_result r;
    memset(&r, 0, sizeof r);
    int ok = js_eval(cs->js, code, (size_t)(w - code), &r) == JS_OK && r.value != NULL && strcmp(r.value, "1") == 0;
    js_result_free(&r);
    free(code);
    if (ok) (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
    return ok ? 0 : -1;
}

int child_sri_ok(child_state *cs, const char *integrity, const char *body, size_t len, const char *url) {
    if (sri_ok(integrity, body, len)) return 1;
    char msg[512];
    int m = snprintf(msg, sizeof msg, SRI_REFUSED "%s", url);
    if (m > 0) (void)fb_buffer_push(&cs->log, FB_ERROR, msg, (size_t)m < sizeof msg ? (size_t)m : sizeof msg - 1);
    return 0;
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
 * them; event-handler attributes (on*) are stripped unless the parent admitted them (spec/csp.md). page_url (may be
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
    uint64_t t0 = child_now_us();

    hp_config cfg = hp_config_default();
    cfg.strip_scripts = run_js ? 0 : 1; /* keep scripts only when JS will run */
    cfg.strip_event_handlers = !(run_js && net_allowed && cs->inline_on);
    cfg.scripting = run_js ? 1 : 0;     /* scripts run => <noscript> is text, never styles */

    hp_document *doc = NULL;
    if (hp_parse(html, len, &cfg, &doc) != HP_OK) return -1;
    prof_lap("html-parse", &pt);

    dom_index *idx = NULL;
    if (dom_build(doc, &idx) != DOM_OK) { hp_document_free(doc); return -1; }
    cs->phase_us[TAB_PH_PARSE] = child_now_us() - t0;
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
    if (run_js) (void)jwb_install_page(js);
    if (!(run_js && net_allowed)) (void)jwb_no_network(js);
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
    /* The place navigator.geolocation answers with: only a trusted host, only when the user fixed one. */
    if (run_js && net_allowed && idn_cfg.geo_mode == IDN_GEO_FIXED)
        (void)jd_install_geolocation(js, idn_cfg.geo_lat, idn_cfg.geo_lon, idn_cfg.geo_accuracy_m);

    if (run_js) (void)jnv_install(js);   /* over the history jd_set_location made */
    prof_lap("js-net-install", &pt);
    /* A page whose scripts will run is sealed later, after the trusted runtime is enabled
     * (child_handle_load); one that runs none is sealed here, for the REPL. */
    if (!run_js) { (void)jn_seal(js); (void)jnm_install(js); }

    cs->doc = doc; cs->idx = idx; cs->js = js;
    return 0;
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
