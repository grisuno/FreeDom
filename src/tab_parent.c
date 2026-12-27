/*
 * tab_parent — the parent side at run time: subrequest batches, previews, results,
 * clicks, input delivery and background jobs (tab_tick_async/tab_geometry_async).
 */

#define _GNU_SOURCE

#include "dbg_core.h"
#include "file_grant.h"
#include "tab_internal.h"
#include <stdatomic.h>
#include "gl_wire.h"
#include "gpu_proc.h"

static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
                         char **frag_out);
tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out);
tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
                         int run_js, int reader, int prefers_dark, tab_page *out);
tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out);
static tab_status tab_await_result_inner(tab *t);
static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture);
static void tab_async_sync(tab *t);
static void tab_async_join(tab *t);
static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
                        tab_page *out);
tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
                               unsigned flags, tab_anchor *out, tab_page *page);


static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out) {
    const tab_net_fn *nf = (const tab_net_fn *)vn;
    int status = 0; char *rbody = NULL; size_t rlen = 0; char *rctype = NULL, *rhdrs = NULL;
    int ok = tab_fetch_with(nf->fn, nf->ctx, rq->ask, rq->method, rq->url, rq->body, rq->body_len,
                            rq->headers, &status, &rbody, &rlen, &rctype, &rhdrs);
    return tab_batch_fill(ok, status, rbody, rlen, rctype, rhdrs, out);
}

static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out) {
    tab *t = (tab *)vt;
    int status = 0; char *rbody = NULL; size_t rlen = 0; char *rctype = NULL, *rhdrs = NULL;
    int ok = tab_fetch_one(t, rq->ask, rq->method, rq->url, rq->body, rq->body_len, rq->headers,
                           &status, &rbody, &rlen, &rctype, &rhdrs);
    return tab_batch_fill(ok, status, rbody, rlen, rctype, rhdrs, out);
}

/* The batch, created on first use: with a stable fetcher it owns a copy of the pair and its
 * requests may be abandoned; without one it runs through the tab and is always joined. */
static sqb *tab_batch(tab *t) {
    if (t->batch != NULL) return t->batch;
    if (t->async_fetcher != NULL) {
        tab_net_fn *nf = (tab_net_fn *)calloc(1, sizeof *nf);
        if (nf == NULL) return NULL;
        nf->fn = t->async_fetcher;
        nf->ctx = t->async_fetcher_ctx;
        nf->free_ctx = t->async_fetcher_free;
        t->batch = sqb_new_owned(TAB_ASYNC_THREADS, tab_batch_run_stable, nf, tab_net_fn_free);
        if (t->batch == NULL) { free(nf); return NULL; }
        t->batch_stable = 1;
        t->async_fetcher_free = NULL;        /* the batch owns ctx now */
    } else {
        t->batch = sqb_new(TAB_ASYNC_THREADS, tab_batch_run, t);
        t->batch_stable = 0;
    }
    return t->batch;
}

/* TAG_SUBREQ_ASYNC: reads and gates the frame like tab_serve_subreq, then starts the fetch on a
 * batch thread and goes back to reading frames; the reply is written at TAG_NETWAIT. A frame the
 * batch cannot take is queued as a refusal when it can, and otherwise ends the load (the worker
 * counts replies, so silently dropping one would desync the protocol). */
static int tab_submit_async(tab *t, int net_granted, int css_granted) {
    size_t blen = 0, hlen = 0;
    char *method, *url, *body, *rawh;
    if (tab_read_subreq_fields(t, &method, &url, &body, &blen, &rawh, &hlen) != 0) return -1;
    (void)tab_batch(t);
    int rc = -1;
    if (t->batch != NULL) {
        /* It costs this operation nothing: only a fetch the worker waits for spends its network time. */
        int over = !t->batch_stable && t->in_op && t->op_net_us >= tab_op_budget_us(t);
        int refused = over || !tab_subreq_permitted(net_granted, css_granted, method)
                      || t->fetcher == NULL || url[0] == '\0' || hlen > RP_HDR_MAX_BYTES;
        char hdrs[RP_HDR_MAX_BYTES + 1];
        hdrs[0] = '\0';
        rqm_ask ask = { .initiator = t->page_url, .rpolicy = t->page_rpolicy, .csp = tab_csp(t), .opaque = t->opaque, .apart = t->apart };
        const char *lines = rqm_take_ask(rawh, &ask);
        if (!refused && lines != NULL) (void)rp_sanitize_request_headers(lines, hdrs, sizeof hdrs);
        sqb_req rq = { method, url, body, blen, hdrs, ask };
        rc = sqb_submit(t->batch, refused, &rq);
    }
    free(method); free(url); free(body); free(rawh);
    return rc;
}

/* TAG_NETWAIT [wait_ms:uint32]: waits up to wait_ms (everything, without a stable fetcher) and writes [k:uint32] plus, per
 * FINISHED request, [pos:uint32] + its reply; the rest keeps running (spec/subreq_async.md,
 * "Entrega con plazo"). The operation's network time is the wall
 * time of the wait, not the sum of the requests. */
static int tab_serve_netwait(tab *t) {
    int rc = 0;
    uint32_t wait_ms = 0;
    if (tab_read_full(t->resp_fd, &wait_ms, sizeof wait_ms) != 0) return -1;
    long wait = (long)(wait_ms > (uint32_t)SF_DEFAULT_TIMEOUT_MS ? (uint32_t)SF_DEFAULT_TIMEOUT_MS : wait_ms);
    struct timespec f0, f1;
    size_t idx[SQB_MAX_JOBS];
    clock_gettime(CLOCK_MONOTONIC, &f0);
    /* Without a stable fetcher nothing may outlive the load's fetcher: wait for everything. */
    if (!t->batch_stable) sqb_wait_all(t->batch);
    size_t n = sqb_wait_ready(t->batch, t->batch_stable ? wait : 0, idx, SQB_MAX_JOBS);
    clock_gettime(CLOCK_MONOTONIC, &f1);
    if (t->in_op) t->op_net_us += (int64_t)(f1.tv_sec - f0.tv_sec) * 1000000
                                + (f1.tv_nsec - f0.tv_nsec) / 1000;
    uint32_t k32 = (uint32_t)n;
    if (tab_write_full(t->req_fd, &k32, sizeof k32) != 0) return -1;
    for (size_t i = 0; i < n && rc == 0; ++i) {
        uint32_t pos = (uint32_t)(idx[i] - i);   /* its index once the earlier ones left */
        if (tab_write_full(t->req_fd, &pos, sizeof pos) != 0) return -1;
        const sqb_res *r = sqb_result(t->batch, idx[i]);
        int ok = r->ok;
        if (ok && t->batch_bytes + r->body_len > TAB_MAX_BATCH_BYTES) ok = 0;   /* anti-amplification */
        if (ok) t->batch_bytes += r->body_len;
        rc = tab_write_reply(t, ok, r->status, r->body, r->body_len, r->ctype, r->resp_headers, r->elapsed_ms);
    }
    sqb_remove(t->batch, idx, n);
    return rc;
}

/* TAG_MEDIA, TAG_PCM: decodes the worker's media bytes only on a load the parent granted network to
 * and with a decoder installed; otherwise answers nothing decoded (the protocol stays in step). */
static int tab_serve_media(tab *t, int net_granted, int sound) {
    size_t len = 0;
    if (tab_read_full(t->resp_fd, &len, sizeof len) != 0 || len == 0 || len > MF_MAX_INPUT) return -1;
    uint8_t *b = (uint8_t *)malloc(len);
    if (b == NULL || tab_read_full(t->resp_fd, b, len) != 0) { free(b); return -1; }
    mf_set fr;
    mpc_set pcm;
    mf_init(&fr);
    mpc_init(&pcm);
    int go = net_granted && !(t->in_op && t->op_net_us >= tab_op_budget_us(t));
    struct timespec f0, f1;
    clock_gettime(CLOCK_MONOTONIC, &f0);
    if (go && !sound && t->media_dec != NULL && t->media_dec(b, len, &fr) != 0) mf_free(&fr);
    if (go && sound && t->pcm_dec != NULL && t->pcm_dec(b, len, &pcm) != 0) mpc_free(&pcm);
    clock_gettime(CLOCK_MONOTONIC, &f1);
    if (t->in_op) t->op_net_us += (int64_t)(f1.tv_sec - f0.tv_sec) * 1000000 + (f1.tv_nsec - f0.tv_nsec) / 1000;
    free(b);
    int rc = sound ? mpc_write(fd_write_io, &t->req_fd, &pcm) : mf_write(fd_write_io, &t->req_fd, &fr);
    mf_free(&fr);
    mpc_free(&pcm);
    return rc;
}

/* TAG_TEXT: shapes one canvas string, only on a load the parent granted network to: a font's
 * measures are the page's to know under the same rule as its geometry (spec/js_geom.md). */
static int tab_serve_text(tab *t, int net_granted) {
    cvt_req q;
    if (tab_read_full(t->resp_fd, &q, sizeof q) != 0 || !cvt_req_ok(&q)) return -1;
    char fam[CVT_MAX_FAMILY + 1], *txt = (char *)malloc((size_t)q.text_len + 1);
    if (txt == NULL || tab_read_full(t->resp_fd, fam, q.family_len) != 0 || tab_read_full(t->resp_fd, txt, q.text_len) != 0) { free(txt); return -1; }
    fam[q.family_len] = '\0';
    txt[q.text_len] = '\0';
    cvt_metrics m;
    float *path = NULL;
    uint32_t ok = net_granted && t->text != NULL && t->text(&q, fam, txt, &m, &path) == 0;
    free(txt);
    int rc = tab_write_full(t->req_fd, &ok, sizeof ok) == 0 && (!ok || (tab_write_full(t->req_fd, &m, sizeof m) == 0 &&
             (m.npath == 0 || tab_write_full(t->req_fd, path, m.npath * sizeof *path) == 0))) ? 0 : -1;
    free(path);
    return rc;
}

static int32_t *geometry_encode(const jg_table *g, size_t *words_out);

/* TAG_LAYOUT: a load script measures the page (spec/js_geom.md 11). Same trust as OP_GEOM. */
static int tab_serve_layout(tab *t, int net_granted) {
    pv_view *v = NULL;
    if (read_view(t->resp_fd, &v) != 0) return -1;
    jg_table g;
    jg_init(&g);
    size_t n = 0;
    int32_t *w = NULL;
    if (net_granted && t->layout != NULL && t->layout(t->layout_ctx, v, &g) == 0) w = geometry_encode(&g, &n);
    if (w == NULL) n = 0;
    jg_free(&g);
    pv_free(v);
    int rc = tab_write_full(t->req_fd, &n, sizeof n) == 0 && (n == 0 || tab_write_full(t->req_fd, w, n * sizeof *w) == 0) ? 0 : -1;
    free(w);
    return rc;
}

/* TAG_GL: a WebGL command stream, run in this tab's GPU process only on a load the parent granted
 * network to (allow∩js) and with WebGL on; otherwise "no GPU". The stream is validated here and
 * again in the GPU process; the reply is forwarded only if well formed (gpu_client_exec). */
static int tab_serve_gl(tab *t, int net_granted) {
    size_t len = 0;
    if (tab_read_full(t->resp_fd, &len, sizeof len) != 0 || len < GLW_HDR_BYTES || len > GLW_MAX_STREAM) return -1;
    uint8_t *b = (uint8_t *)malloc(len);
    if (b == NULL || tab_read_full(t->resp_fd, b, len) != 0) { free(b); return -1; }
    uint32_t st = GPU_NO_GPU;
    uint8_t *rep = NULL;
    size_t rl = 0;
    if (net_granted && t->webgl) {
        if (t->gpu == NULL) t->gpu = gpu_client_new(t->gpu_exe);
        if (t->gpu != NULL) {
            struct timespec f0, f1;
            clock_gettime(CLOCK_MONOTONIC, &f0);
            st = (uint32_t)gpu_client_exec(t->gpu, b, len, &rep, &rl);
            clock_gettime(CLOCK_MONOTONIC, &f1);
            if (t->in_op) t->op_net_us += (int64_t)(f1.tv_sec - f0.tv_sec) * 1000000 + (f1.tv_nsec - f0.tv_nsec) / 1000;
        }
    }
    free(b);
    if (st != GPU_OK) rl = 0;
    int rc = (tab_write_full(t->req_fd, &st, sizeof st) == 0 && tab_write_full(t->req_fd, &rl, sizeof rl) == 0
              && (rl == 0 || tab_write_full(t->req_fd, rep, rl) == 0)) ? 0 : -1;
    free(rep);
    return rc;
}

static int fd_read_io(void *c, void *buf, size_t n) { return tab_read_full(*(int *)c, buf, n); }

/* TAG_MSE: one MediaSource request, answered only on a load the parent granted network to. */
static int tab_serve_mse(tab *t, int net_granted) {
    mw_req q;
    if (mw_read_req(fd_read_io, &t->resp_fd, &q) != 0) return -1;
    mw_rep rep;
    memset(&rep, 0, sizeof rep);
    rep.status = -1;
    if (net_granted && t->mse != NULL) t->mse(t->mse_ctx, &q, &rep);
    free(q.bytes);
    return mw_write_rep(fd_write_io, &t->req_fd, &rep);
}

/* TAG_COOKIE: document.cookie of the page THIS side loaded, never of a URL the worker names, on a
 * load the parent granted network to; anything else reads "". */
static int tab_serve_cookie(tab *t, int net_granted) {
    uint8_t has = 0;
    size_t n = 0;
    if (tab_read_full(t->resp_fd, &has, 1) != 0 || tab_read_full(t->resp_fd, &n, sizeof n) != 0 || n > CK_MAX_LINE) return -1;
    char *set = (char *)malloc(n + 1);
    if (set == NULL || (n != 0 && tab_read_full(t->resp_fd, set, n) != 0)) { free(set); return -1; }
    set[n] = '\0';
    char *s = net_granted && t->cookie != NULL && t->page_url != NULL ? t->cookie(t->page_url, t->cookie_top, has ? set : NULL) : NULL;
    free(set);
    size_t sl = s != NULL ? strlen(s) : 0;
    if (sl > TAB_MAX_COOKIES) sl = 0;
    int rc = tab_write_full(t->req_fd, &sl, sizeof sl) == 0 && (sl == 0 || tab_write_full(t->req_fd, s, sl) == 0) ? 0 : -1;
    free(s);
    return rc;
}

/* TAG_PAUSE: a script stopped. The text is the worker's: bounded, and only ever shown. */
static int tab_serve_pause(tab *t) {
    size_t n = 0;
    if (tab_read_full(t->resp_fd, &n, sizeof n) != 0 || n > DBG_STATE_MAX) return -1;
    char *state = (char *)malloc(n + 1);
    if (state == NULL || (n != 0 && tab_read_full(t->resp_fd, state, n) != 0)) { free(state); return -1; }
    state[n] = '\0';
    char *cmd = t->dbg_pause != NULL && !tab_debug_must_go(t) ? t->dbg_pause(t->dbg_ctx, t, state, n) : NULL;
    free(state);
    size_t cl = cmd != NULL ? strlen(cmd) : 0;
    if (cl > DBG_CMD_MAX) cl = 0;
    int rc = tab_write_full(t->req_fd, &cl, sizeof cl) == 0 && (cl == 0 || tab_write_full(t->req_fd, cmd, cl) == 0) ? 0 : -1;
    free(cmd);
    return rc;
}

void tab_set_debugger(tab *t, tab_pause_fn pause, tab_poke_fn poke, void *ctx) {
    if (t == NULL) return;
    t->dbg_pause = pause;
    t->dbg_poke = poke;
    t->dbg_ctx = ctx;
}

int tab_debug_must_go(tab *t) {
    return t == NULL || atomic_load(&t->dbg_go) || (t->cancel != NULL && t->cancel(t->cancel_ctx));
}

static int debug_send(tab *t, int on, const char *text, size_t n) {
    uint8_t op = OP_DEBUG, flag = on ? 1 : 0;
    return tab_write_full(t->req_fd, &op, 1) == 0 && tab_write_full(t->req_fd, &flag, 1) == 0
        && tab_write_full(t->req_fd, &n, sizeof n) == 0 && (n == 0 || tab_write_full(t->req_fd, text, n) == 0) ? 0 : -1;
}

tab_status tab_set_breaks(tab *t, const char *text, size_t n) {
    if (t == NULL || (text == NULL && n > 0)) return TAB_ERR_NULL_ARG;
    if (n > DBG_TEXT_MAX) return TAB_ERR_TOO_LARGE;
    if (tab_async_busy(t)) return TAB_ERR_BUSY;
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;
    return debug_send(t, t->dbg_pause != NULL, text, n) == 0 ? TAB_OK : io_failure(t);
}

tab_status tab_resize(tab *t, int w, int h) {
    if (t == NULL) return TAB_ERR_NULL_ARG;
    const int32_t vp = PV_VIEWPORT(w, h);
    if (w <= 0 || vp == t->viewport_w) return TAB_OK;
    if (tab_async_busy(t)) return TAB_ERR_BUSY;
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;
    const uint8_t op = OP_RESIZE;
    if (tab_write_full(t->req_fd, &op, 1) != 0 || tab_write_full(t->req_fd, &vp, sizeof vp) != 0) return io_failure(t);
    t->viewport_w = vp;
    return TAB_OK;
}

static int tab_take_preview(tab *t) {
    char *title = NULL;
    size_t tl = 0;
    pv_view *v = NULL;
    if (read_field(t->resp_fd, &title, &tl) != 0 || read_view(t->resp_fd, &v) != 0) {
        free(title);
        return -1;
    }
    if (t->preview != NULL) t->preview(t->preview_ctx, title, v);
    else { free(title); pv_free(v); }
    return 0;
}

/* TAG_POLICY [len][list]: the document's own <meta> policies, before it asks for anything. They only add to
 * what its headers said (spec/csp.md). One that cannot be kept ends the tab. */
static int tab_take_policy(tab *t) {
    char *metas = NULL;
    size_t n = 0;
    if (read_field_max(t->resp_fd, &metas, &n, CSPM_LIST_MAX) != 0) return -1;
    const size_t had = t->csp != NULL ? strlen(t->csp) : 0;
    char *all = (char *)calloc(had + n + 2, 1);
    if (all != NULL) {
        if (had > 0) { memcpy(all, t->csp, had); all[had] = ','; }
        if (n > 0) memcpy(all + strlen(all), metas, strnlen(metas, n));
        free(t->page_csp);
        t->page_csp = all;
    }
    free(metas);
    return all != NULL ? 0 : -1;
}

/* Serves the frame kinds the worker may send while it runs: 1 = served, 0 = not a subrequest
 * tag, -1 = pipe/protocol error. */
static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted) {
    if (tag == TAG_SUBREQ)       return tab_serve_subreq(t, net_granted, css_granted) == 0 ? 1 : -1;
    if (tag == TAG_SUBREQ_ASYNC) return tab_submit_async(t, net_granted, css_granted) == 0 ? 1 : -1;
    if (tag == TAG_NETWAIT)      return tab_serve_netwait(t) == 0 ? 1 : -1;
    if (tag == TAG_POLICY)       return tab_take_policy(t) == 0 ? 1 : -1;
    if (tag == TAG_PREVIEW)      return tab_take_preview(t) == 0 ? 1 : -1;
    if (tag == TAG_MEDIA)        return tab_serve_media(t, net_granted, 0) == 0 ? 1 : -1;
    if (tag == TAG_PAUSE)        return tab_serve_pause(t) == 0 ? 1 : -1;
    if (tag == TAG_PCM)          return tab_serve_media(t, net_granted, 1) == 0 ? 1 : -1;
    if (tag == TAG_LAYOUT)       return tab_serve_layout(t, net_granted) == 0 ? 1 : -1;
    if (tag == TAG_TEXT)         return tab_serve_text(t, net_granted) == 0 ? 1 : -1;
    if (tag == TAG_MSE)          return tab_serve_mse(t, net_granted) == 0 ? 1 : -1;
    if (tag == TAG_COOKIE)       return tab_serve_cookie(t, net_granted) == 0 ? 1 : -1;
    if (tag == TAG_GL)           return tab_serve_gl(t, net_granted) == 0 ? 1 : -1;
    return 0;
}

/* A new load abandons whatever the previous page left in flight. */
static void tab_batch_discard(tab *t) {
    if (t->batch != NULL) {
        if (t->batch_stable) sqb_abandon(t->batch);   /* a hung request never holds the next load */
        else sqb_reset(t->batch);                     /* it runs through this tab: join it */
    }
    t->batch_bytes = 0;
}

static void hist_ops_free(tab_hist_op *ops, size_t n) {
    if (ops == NULL) return;
    for (size_t i = 0; i < n; ++i) free(ops[i].url);
    free(ops);
}

/* Parses the worker's "K url\n" history lines into owned ops, keeping only those
 * whose kind is P/R and whose URL is the same-origin target of itself against the
 * page URL (url_history_target: the parent's own re-check, Zero Trust -- a
 * compromised worker cannot spoof another origin into the URL bar). Bounded by
 * TAB_MAX_HIST_OPS. Returns 0, or -1 on OOM. */
static int parse_hist_ops(const char *page_url, const char *s, size_t n,
                          tab_hist_op **out, size_t *nout) {
    *out = NULL;
    *nout = 0;
    if (s == NULL || n == 0 || page_url == NULL) return 0;
    tab_hist_op *ops = (tab_hist_op *)calloc(TAB_MAX_HIST_OPS, sizeof *ops);
    if (ops == NULL) return -1;
    size_t k = 0;
    char chk[URL_MAX_LEN];
    for (size_t i = 0; i < n && k < TAB_MAX_HIST_OPS; ) {
        size_t e = i;
        while (e < n && s[e] != '\n') ++e;
        size_t len = e - i;
        if (len >= 3 && (s[i] == 'P' || s[i] == 'R') && s[i + 1] == ' '
            && len - 2 < sizeof chk) {
            memcpy(chk, s + i + 2, len - 2);
            chk[len - 2] = '\0';
            char tgt[URL_MAX_LEN];
            if (url_history_target(page_url, chk, tgt, sizeof tgt) == URL_OK
                && strcmp(tgt, chk) == 0) {
                ops[k].replace = (s[i] == 'R');
                ops[k].url = strdup(chk);
                if (ops[k].url == NULL) { hist_ops_free(ops, k); return -1; }
                ++k;
            }
        }
        i = e + 1;
    }
    if (k == 0) { free(ops); return 0; }
    *out = ops;
    *nout = k;
    return 0;
}

/* Reads the history block of a response (see write_history). The ops are owned by
 * the caller (hist_ops_free on a later failure, else moved into the tab_page). */
static tab_status read_history(tab *t, const char *page_url, tab_hist_op **hist,
                               size_t *nhist, int *go) {
    char *ops = NULL;
    size_t n = 0;
    int32_t g = 0;
    *hist = NULL; *nhist = 0; *go = 0;
    if (read_field(t->resp_fd, &ops, &n) != 0) return io_failure(t);
    if (tab_read_full(t->resp_fd, &g, sizeof g) != 0) { free(ops); return io_failure(t); }
    if (n > TAB_MAX_HIST_BYTES) { free(ops); return io_failure(t); }
    int rc = parse_hist_ops(page_url, ops, n, hist, nhist);
    free(ops);
    if (rc != 0) return TAB_ERR_OOM;
    *go = (int)g;
    return TAB_OK;
}

/* HTML 6.4.2 activation-triggering input events: only these let a page open a
 * window. A timer, a load, a focus or a mouse move never do. */
static int is_activation_event(const char *type) {
    static const char *const k[] = { "click", "keydown", "mousedown", "mouseup",
                                     "pointerdown", "pointerup", "touchend" };
    if (type == NULL) return 0;
    for (size_t i = 0; i < sizeof k / sizeof k[0]; ++i)
        if (strcmp(type, k[i]) == 0) return 1;
    return 0;
}

static void open_urls_free(char **u, size_t n) {
    if (u == NULL) return;
    for (size_t i = 0; i < n; ++i) free(u[i]);
    free(u);
}

/* Reads the window.open block (see write_opens): "token\turl" lines. Targets survive only when
 * the operation was a user gesture, each gated exactly like a JS navigation; "" is about:blank
 * (spec/popup_link.md). Outside a gesture (or when the gate refuses the target) the WindowProxy
 * token lands in dropped[], so the caller can tell the page its window is closed. A token
 * outside 0..65535 or a line without one drops the line. */
static tab_status read_opens(tab *t, const char *page_url, int gesture,
                             char ***urls, int *tokens, size_t *nurl,
                             int *dropped, size_t *ndropped) {
    *urls = NULL;
    *nurl = 0;
    *ndropped = 0;
    char *o = NULL;
    size_t n = 0;
    if (read_field(t->resp_fd, &o, &n) != 0) return io_failure(t);
    if (n > TAB_MAX_OPEN_BYTES) { free(o); return io_failure(t); }
    if (n == 0) { free(o); return TAB_OK; }
    char **out = (char **)calloc(TAB_MAX_OPENS, sizeof *out);
    if (out == NULL) { free(o); return TAB_ERR_OOM; }
    size_t k = 0;
    for (size_t i = 0; i < n && k < TAB_MAX_OPENS && *ndropped < TAB_MAX_OPENS; ) {
        size_t e = i;
        while (e < n && o[e] != '\n') ++e;
        if (e < n) o[e] = '\0';   /* read_field already NUL-terminates o[n] */
        long tok = -1;
        size_t u = i;
        const int quiet = e - i > 2 && memcmp(o + i, "-1\t", 3) == 0;     /* noreferrer: noopener, and says nothing */
        if (quiet) { tok = 0; u += 2; }
        if (u < e && o[u] >= '0' && o[u] <= '9') {
            tok = 0;
            while (u < e && o[u] >= '0' && o[u] <= '9' && tok <= 65535) tok = tok * 10 + (o[u++] - '0');
        }
        if (tok >= 0 && tok <= 65535 && u < e && o[u] == '\t') {
            ++u;
            char *g = NULL;
            if (gesture) {
                int oom = 0;
                char *gfrag = NULL;
                g = (e > u) ? gate_js_nav(page_url, o + u, e - u, &oom, &gfrag) : strdup("");
                free(gfrag);
                if (oom || (e == u && g == NULL)) { open_urls_free(out, k); free(o); return TAB_ERR_OOM; }
            }
            if (g != NULL) { tokens[k] = quiet ? -1 : (int)tok; out[k++] = g; }
            else if (tok > 0) dropped[(*ndropped)++] = (int)tok;
        }
        i = e + 1;
    }
    free(o);
    if (k == 0) { free(out); return TAB_OK; }
    *urls = out;
    *nurl = k;
    return TAB_OK;
}

static void ws_ops_free(tab_ws_op *ops, size_t n) {
    if (ops == NULL) return;
    for (size_t i = 0; i < n; ++i) free(ops[i].data);
    free(ops);
}

/* Reads the WebSocket block (see write_ws), bounded by JT_WS_MAX_OPS ops and JT_WS_MAX_BYTES of
 * payload for the page plus JX_MAX_QUEUE messages and JX_MAX_QUEUE_BYTES for its extensions. Kept only for a load the parent granted net (trusted);
 * otherwise read and discarded -- a compromised worker cannot open a socket. */
static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout) {
    *out = NULL;
    *nout = 0;
    int32_t cnt = 0;
    if (tab_read_full(t->resp_fd, &cnt, sizeof cnt) != 0) return io_failure(t);
    if (cnt < 0 || (size_t)cnt > JT_WS_MAX_OPS + JX_MAX_QUEUE) return io_failure(t);   /* page ops + extension messages */
    if (cnt == 0) return TAB_OK;
    tab_ws_op *ops = (tab_ws_op *)calloc((size_t)cnt, sizeof *ops);
    if (ops == NULL) return TAB_ERR_OOM;
    size_t bytes = 0, k = 0;
    int upload = 0;
    for (int32_t i = 0; i < cnt; ++i) {
        int32_t kind = 0, id = 0;
        size_t len = 0;
        if (tab_read_full(t->resp_fd, &kind, sizeof kind) != 0
         || tab_read_full(t->resp_fd, &id, sizeof id) != 0
         || tab_read_full(t->resp_fd, &len, sizeof len) != 0
         || len > (kind == TAB_WS_FORM_MULTIPART && !upload ? JT_WS_MAX_UPLOAD : JT_WS_MAX_BYTES + JX_MAX_QUEUE_BYTES - bytes)) {
            ws_ops_free(ops, k);
            return io_failure(t);
        }
        char *d = (char *)malloc(len + 1);
        if (d == NULL) { ws_ops_free(ops, k); return TAB_ERR_OOM; }
        if (len != 0 && tab_read_full(t->resp_fd, d, len) != 0) {
            free(d); ws_ops_free(ops, k);
            return io_failure(t);
        }
        d[len] = '\0';
        if (kind == TAB_WS_FORM_MULTIPART) upload = 1;      /* one per reply, on its own bound */
        else bytes += len;
        int ext_ok = kind == TAB_WS_EXT_MSG && id >= 0 && id < 64 && (((t->ext_mask | t->ext_injected) >> id) & 1u);
        if (!ext_ok && (((kind < TAB_WS_OPEN || kind > TAB_WS_FORM_POST) && (kind < TAB_WS_CLIPBOARD || kind > TAB_WS_FULLSCREEN)) || !t->last_net_granted)) {
            free(d);
            continue;
        }
        ops[k].kind = kind; ops[k].id = id; ops[k].data = d; ops[k].len = len;
        ops[k].injected = ext_ok && ((t->ext_injected >> id) & 1u);
        ++k;
    }
    if (k == 0) { free(ops); return TAB_OK; }
    *out = ops;
    *nout = k;
    return TAB_OK;
}

static void stored_free(tab_stored *s) {
    for (int a = 0; a < WST_AREAS; ++a) { free(s[a].blob); s[a].blob = NULL; s[a].len = 0; }
}

/* Reads the storage block (see write_storage) into s[WST_AREAS]. A snapshot is kept only for a
 * trusted load and only when it passes wst_decode_check (the worker is hostile). On failure s is empty. */
static tab_status read_storage(tab *t, tab_stored *s) {
    tab_status st = TAB_OK;
    memset(s, 0, WST_AREAS * sizeof *s);
    for (int a = 0; a < WST_AREAS && st == TAB_OK; ++a) {
        int32_t dirty = 0;
        size_t len = 0;
        if (tab_read_full(t->resp_fd, &dirty, sizeof dirty) != 0
         || tab_read_full(t->resp_fd, &len, sizeof len) != 0
         || len > TAB_MAX_STORAGE) { st = io_failure(t); break; }
        if (len == 0) continue;
        char *b = (char *)malloc(len);
        if (b == NULL || tab_read_full(t->resp_fd, b, len) != 0) { free(b); st = io_failure(t); break; }
        if (!dirty || !t->last_net_granted || wst_decode_check(b, len) != 0) { free(b); continue; }
        s[a].blob = b;
        s[a].len = len;
    }
    if (st != TAB_OK) stored_free(s);
    return st;
}

/* Reads the scroll block of a response (see write_scroll) into out->scroll /
 * out->scroll_handles. Every field is range-checked (srq_decode): a bad record is a desync,
 * the worker is treated as compromised. */
static tab_status read_scroll(tab *t, tab_page *out) {
    int32_t rec[SRQ_WIRE_N];
    srq_req r;
    if (tab_read_full(t->resp_fd, rec, sizeof rec) != 0) return io_failure(t);
    if (srq_decode(rec, ANC_MAX_HANDLES, &r) != 0) return io_failure(t);
    dom_node_id *h = NULL;
    if (r.n != 0) {
        int32_t *hv = (int32_t *)calloc(r.n, sizeof *hv);
        h = (dom_node_id *)calloc(r.n, sizeof *h);
        if (hv == NULL || h == NULL || tab_read_full(t->resp_fd, hv, r.n * sizeof *hv) != 0) {
            free(hv); free(h);
            return io_failure(t);   /* the reply cannot be drained: resync by death */
        }
        for (size_t i = 0; i < r.n; ++i) h[i] = (dom_node_id)hv[i];
        free(hv);
    }
    if (tab_read_full(t->resp_fd, &out->focus_node, sizeof out->focus_node) != 0) {
        free(h);
        return io_failure(t);
    }
    out->scroll = r;
    out->scroll_handles = h;
    return TAB_OK;
}

/* Gates a raw JS navigation request against the page URL in the trusted parent
 * (Zero Trust: a compromised worker cannot drive the browser off-policy): ln_resolve
 * allows only https / a local file under a local base; a downgrade, a foreign scheme
 * or a same-document fragment yields no navigation. Returns an owned target, NULL
 * for none; *oom is set when the copy failed. */
static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
                         char **frag_out) {
    *oom = 0;
    *frag_out = NULL;
    if (nlen == 0 || page_url == NULL || navreq == NULL) return NULL;
    ln_result ln;
    if (ln_resolve(page_url, navreq, &ln) != LN_OK) return NULL;
    int has_frag = (memchr(navreq, '#', nlen) != NULL);
    if (ln.action != LN_NAVIGATE && !(ln.action == LN_SAME_DOCUMENT && has_frag)) return NULL;
    if (has_frag) {   /* spec/anchor.md 3b: the fragment is data for the caller */
        *frag_out = strdup(ln.fragment);
        if (*frag_out == NULL) { *oom = 1; return NULL; }
    }
    if (ln.action != LN_NAVIGATE) return NULL;
    char buf[LN_MAX_TARGET + LN_MAX_FRAGMENT + 1];
    int n = has_frag ? snprintf(buf, sizeof buf, "%s#%s", ln.target, ln.fragment)
                     : snprintf(buf, sizeof buf, "%s", ln.target);
    char *nav = (n >= 0 && (size_t)n < sizeof buf) ? strdup(buf) : strdup(ln.target);
    if (nav == NULL) { *oom = 1; free(*frag_out); *frag_out = NULL; }
    return nav;
}

tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out) {
    return tab_load_ex(t, html, len, 0, out); /* JS off by default */
}

void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx) {
    if (t == NULL) return;
    t->preview = fn;
    t->preview_ctx = ctx;
}

void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx) {
    if (t == NULL) return;
    t->cancel = cancelled;
    t->cancel_ctx = ctx;
}
static int wait_reply(tab *t) {
    if (t->cancel == NULL || (tl_rbuf.fd == t->resp_fd && tl_rbuf.pos < tl_rbuf.len)) return 0;
    for (;;) {
        if (t->cancel(t->cancel_ctx)) {
            if (!t->reaped) kill(t->pid, SIGKILL);
            return -1;
        }
        struct pollfd p = { t->resp_fd, POLLIN, 0 };
        if (poll(&p, 1, TAB_CANCEL_POLL_MS) != 0) return 0;   /* a frame, or an error read_full reports */
    }
}

tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out) {
    return tab_load_full(t, html, len, NULL, run_js, 0, 0, out);
}

/* The storage seeds of OP_LOAD, one per area; none unless the load is trusted (the worker also
 * re-checks net). */
static int write_seeds(tab *t, int trusted) {
    for (int a = 0; a < WST_AREAS; ++a) {
        const tab_stored *s = &t->storage_in[a];
        size_t n = (trusted && s->blob != NULL) ? s->len : 0;
        if (tab_write_full(t->req_fd, &n, sizeof n) != 0
         || (n != 0 && tab_write_full(t->req_fd, s->blob, n) != 0)) return -1;
    }
    return 0;
}

tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
                         int run_js, int reader, int prefers_dark, tab_page *out) {
    tab_async_sync(t);
    if (t == NULL || out == NULL || html == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    if (len > TAB_MAX_INPUT) return TAB_ERR_TOO_LARGE;
    size_t ulen = (page_url != NULL) ? strlen(page_url) : 0;
    if (ulen > TAB_MAX_URL) return TAB_ERR_TOO_LARGE;

    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;
    tab_batch_discard(t);
    gpu_client_reset(t->gpu);   /* a new document starts with no GPU state of the previous one */
    t->lazy_ok = 0;

    /* OP_LOAD framing: [op][run_js:1][net:1][reader:1][dark:1][css:1][frame:1][vpw:4][url_len][url]
     * [st_len][storage] x WST_AREAS [id_len][identity][fn_len][frame names][csp_len][policies][ext_len][ext bundle][len][html] (the flags, viewport width and URL
     * precede the payload so the html stays zero-copy). net grants XHR/fetch and is only
     * meaningful with JS on; css grants GET-only external stylesheet fetches (Hito 27);
     * vpw is the @media render width. */
    uint8_t op = OP_LOAD, jflag = run_js ? (uint8_t)(t->preview != NULL ? 3 : 1) : 0,   /* bit 1: preview */
            nflag = (run_js && t->net_allowed) ? (uint8_t)(1u | (t->webgl ? TAB_NET_WEBGL_BIT : 0u)
                                                        | (t->inline_handlers ? TAB_NET_INLINE_BIT : 0u)
                                                        | (t->live_frames ? TAB_NET_FRAMES_BIT : 0u)) : 0,
            rflag = reader ? 1 : 0, dflag = prefers_dark ? 1 : 0,
            cflag = t->css_allowed ? 1 : 0,
            fflag = (uint8_t)(((nflag && t->frame_id > 0 && t->frame_id <= 15) ? t->frame_id : 0)
                              | ((nflag && t->has_opener) ? TAB_FRAME_OPENER_BIT : 0));
    int32_t vpw = (int32_t)t->viewport_w;
    size_t idlen = strlen(t->identity);
    size_t cslen = ((nflag || cflag) && t->csp != NULL) ? strlen(t->csp) : 0;
    size_t fnlen = (nflag && t->frame_names != NULL) ? strlen(t->frame_names) : 0;
    if (tab_write_full(t->req_fd, &op, 1) != 0
     || tab_write_full(t->req_fd, &jflag, 1) != 0
     || tab_write_full(t->req_fd, &nflag, 1) != 0
     || tab_write_full(t->req_fd, &rflag, 1) != 0
     || tab_write_full(t->req_fd, &dflag, 1) != 0
     || tab_write_full(t->req_fd, &cflag, 1) != 0
     || tab_write_full(t->req_fd, &fflag, 1) != 0
     || tab_write_full(t->req_fd, &vpw, sizeof vpw) != 0
     || tab_write_full(t->req_fd, &ulen, sizeof ulen) != 0
     || (ulen != 0 && tab_write_full(t->req_fd, page_url, ulen) != 0)
     || write_seeds(t, nflag) != 0
     || tab_write_full(t->req_fd, &idlen, sizeof idlen) != 0
     || (idlen != 0 && tab_write_full(t->req_fd, t->identity, idlen) != 0)
     || tab_write_full(t->req_fd, &fnlen, sizeof fnlen) != 0
     || (fnlen != 0 && tab_write_full(t->req_fd, t->frame_names, fnlen) != 0)
     || tab_write_full(t->req_fd, &cslen, sizeof cslen) != 0
     || (cslen != 0 && tab_write_full(t->req_fd, t->csp, cslen) != 0)
     || tab_write_full(t->req_fd, &t->ext_in_len, sizeof t->ext_in_len) != 0
     || (t->ext_in_len != 0 && tab_write_full(t->req_fd, t->ext_in, t->ext_in_len) != 0)
     || tab_write_full(t->req_fd, &len, sizeof len) != 0
     || (len != 0 && tab_write_full(t->req_fd, html, len) != 0)) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }
    t->ext_injected = 0;
    fg_clear(t->files);                /* another document: what the user gave the last one is not its */
    t->ext_mask = wx_bundle_ext_mask(t->ext_in, t->ext_in_len);
    tab_set_extensions(t, NULL, 0);   /* one load only: never reaches another document */

    t->last_net_granted = nflag & 1u;
    free(t->page_csp);
    t->page_csp = NULL;                /* the last document's */
    free(t->page_url);
    t->page_url = (ulen != 0) ? strdup(page_url) : NULL;
    t->page_rpolicy = (int)rqm_rp_document((rqm_rpolicy)t->header_rpolicy, html, len);

    /* While the worker runs the page's scripts it may issue subresource (XHR/fetch)
     * requests, each a TAG_SUBREQ frame the trusted parent services in policy. Loop
     * until TAG_RESULT, which precedes the page result. */
    t->subreq_n = 0;
    t->subreq_us = 0;
    for (;;) {
        uint8_t tag = 0;
        if (wait_reply(t) != 0 || tab_read_full(t->resp_fd, &tag, 1) != 0) return io_failure(t);
        if (tag == TAG_RESULT) break;
        struct timespec s0, s1;
        clock_gettime(CLOCK_MONOTONIC, &s0);
        if (tab_serve_tag(t, tag, nflag, cflag) != 1) return io_failure(t);   /* desync / pipe error */
        clock_gettime(CLOCK_MONOTONIC, &s1);
        int64_t d = (int64_t)(s1.tv_sec - s0.tv_sec) * 1000000
                  + (s1.tv_nsec - s0.tv_nsec) / 1000;
        if (d > 0) t->subreq_us += (uint64_t)d;
        ++t->subreq_n;
    }

    int32_t ok = 0;
    if (tab_read_full(t->resp_fd, &ok, sizeof ok) != 0) return io_failure(t);
    if (!ok) return TAB_ERR_RENDER;

    char *title = NULL, *text = NULL;
    size_t tl = 0, xl = 0;
    if (read_field(t->resp_fd, &title, &tl) != 0
     || read_field(t->resp_fd, &text, &xl) != 0) {
        free(title); free(text);
        return io_failure(t);
    }
    pv_view *view = NULL;
    if (read_view(t->resp_fd, &view) != 0) {
        free(title); free(text);
        return io_failure(t);
    }
    /* Raw (unresolved) navigation the page's JS requested + its replace flag. */
    char *navreq = NULL;
    size_t nlen = 0;
    int32_t nav_replace = 0;
    if (read_field(t->resp_fd, &navreq, &nlen) != 0
     || tab_read_full(t->resp_fd, &nav_replace, sizeof nav_replace) != 0) {
        free(title); free(text); free(navreq); pv_free(view);
        return io_failure(t);
    }
    /* History operations the load scripts performed (spec/js_dom.md 7e). */
    tab_hist_op *hist = NULL;
    size_t nhist = 0;
    int hist_go = 0;
    tab_status hs = read_history(t, page_url, &hist, &nhist, &hist_go);
    if (hs != TAB_OK) { free(title); free(text); free(navreq); pv_free(view); return hs; }
    char **no_opens = NULL;
    size_t no_nopen = 0;
    int no_tokens[TAB_MAX_OPENS];
    hs = read_opens(t, page_url, 0, &no_opens, no_tokens, &no_nopen,
                    out->open_dropped, &out->ndropped);   /* a load is no gesture */
    if (hs != TAB_OK) {
        free(title); free(text); free(navreq); pv_free(view);
        hist_ops_free(hist, nhist);
        return hs;
    }
    tab_ws_op *wsops = NULL;
    size_t nws = 0;
    hs = read_ws(t, &wsops, &nws);
    if (hs != TAB_OK) {
        free(title); free(text); free(navreq); pv_free(view);
        hist_ops_free(hist, nhist);
        return hs;
    }
    tab_stored stor[WST_AREAS];
    hs = read_storage(t, stor);
    if (hs != TAB_OK) {
        free(title); free(text); free(navreq); pv_free(view);
        hist_ops_free(hist, nhist); ws_ops_free(wsops, nws);
        return hs;
    }
    /* Captured console transcript for Freebug. */
    fb_buffer console;
    fb_buffer_init(&console);
    if (read_console(t->resp_fd, &console) != 0) {
        free(title); free(text); free(navreq); pv_free(view);
        hist_ops_free(hist, nhist); ws_ops_free(wsops, nws); stored_free(stor);
        fb_buffer_free(&console);
        return io_failure(t);
    }
    /* Smallest pending JS timer delay (2026-07-11). */
    int32_t next_ms = -1;
    if (tab_read_full(t->resp_fd, &next_ms, sizeof next_ms) != 0) {
        free(title); free(text); free(navreq); pv_free(view);
        hist_ops_free(hist, nhist); ws_ops_free(wsops, nws); stored_free(stor);
        fb_buffer_free(&console);
        return io_failure(t);
    }
    if (read_scroll(t, out) != TAB_OK || tab_read_full(t->resp_fd, t->phase_us, sizeof t->phase_us) != 0) {
        free(title); free(text); free(navreq); pv_free(view);
        hist_ops_free(hist, nhist); ws_ops_free(wsops, nws); stored_free(stor);
        fb_buffer_free(&console);
        return TAB_ERR_IO;
    }

    /* Gate the raw request HERE (trusted parent, Zero Trust): a compromised worker
     * cannot drive the browser off-policy. ln_resolve allows only https / a local
     * file under a local base; a downgrade / foreign scheme / fragment yields no nav. */
    int nav_oom = 0;
    char *nav_frag = NULL;
    char *nav_url = gate_js_nav(page_url, navreq, nlen, &nav_oom, &nav_frag);
    free(navreq);
    if (nav_oom) {
        free(title); free(text); pv_free(view);
        hist_ops_free(hist, nhist); ws_ops_free(wsops, nws); stored_free(stor);
        fb_buffer_free(&console);
        free(out->scroll_handles); out->scroll_handles = NULL;
        memset(&out->scroll, 0, sizeof out->scroll);
        return TAB_ERR_OOM;
    }

    out->title = title; out->title_len = tl;
    out->text  = text;  out->text_len  = xl;
    out->view  = view;
    out->nav_url = nav_url;
    out->nav_fragment = nav_frag;
    out->nav_replace = (nav_url != NULL || nav_frag != NULL) ? (nav_replace & 1) : 0;
    out->nav_quiet = nav_url != NULL && (nav_replace & 2) != 0;
    out->console = console; /* ownership moves to the caller (tab_page_free) */
    out->next_timer_ms = (next_ms >= 0) ? (int)next_ms : -1;
    out->hist = hist; out->nhist = nhist; out->hist_go = hist_go;
    out->ws = wsops; out->nws = nws;
    memcpy(out->storage, stor, sizeof stor);
    t->lazy_ok = 1;                    /* the caller holds the page's current view */
    return TAB_OK;
}

/* Request/response for the short mutation command OP_TICK (elapsed ms): the worker fires handlers, re-derives
 * the view and answers with the OP_LOAD tail (no navigation) + next_timer_ms. */
static tab_status tab_mutation_request(tab *t, uint8_t op, int32_t arg, tab_page *out) {
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;

    /* Only while the last view-carrying reply reached the caller may the worker omit one. */
    if (write_op(t, op) != 0
     || tab_write_full(t->req_fd, &arg, sizeof arg) != 0) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }

    return tab_read_view_ex(t, out, 0);
}

tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out) {
    return tab_click_at(t, node_id, 0, 0, out);
}

static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out) {
    if (t == NULL || out == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;
    uint8_t op = OP_CLICK;
    int32_t nid = (int32_t)node_id, cx = client_x, cy = client_y;
    if (write_op(t, op) != 0 || tab_write_full(t->req_fd, &nid, sizeof nid) != 0
     || tab_write_full(t->req_fd, &cx, sizeof cx) != 0 || tab_write_full(t->req_fd, &cy, sizeof cy) != 0) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }
    return tab_read_view_ex(t, out, 1);   /* a click is a user gesture */
}

tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out) {
    tab_async_sync(t);
    return do_click_at(t, node_id, client_x, client_y, out);
}

tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out) {
    tab_async_sync(t);
    if (t == NULL || out == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    return tab_mutation_request(t, OP_TICK,
                                (int32_t)(elapsed_ms >= 0 ? elapsed_ms : 0), out);
}

/* Dispatches a submit event on the form enclosing node_id. Simple response:
 * [TAG_RESULT][ok:int32][prevented:int32]. No view re-derivation. */
static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented) {
    if (t == NULL || prevented == NULL) return TAB_ERR_NULL_ARG;
    *prevented = 0;
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;

    uint8_t op = OP_SUBMIT;
    int32_t arg = (int32_t)node_id;
    if (tab_write_full(t->req_fd, &op, 1) != 0
     || tab_write_full(t->req_fd, &arg, sizeof arg) != 0) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }

    for (;;) {          /* the handlers may use the network, like any other event's */
        uint8_t tag = 0;
        if (tab_read_full(t->resp_fd, &tag, 1) != 0) return io_failure(t);
        if (tag == TAG_RESULT) break;
        if (tab_serve_tag(t, tag, t->last_net_granted, 0) != 1) return io_failure(t);
    }

    int32_t ok = 0, p = 1;
    if (tab_read_full(t->resp_fd, &ok, sizeof ok) != 0) return io_failure(t);
    if (tab_read_full(t->resp_fd, &p, sizeof p) != 0) return io_failure(t);
    *prevented = (ok && !p) ? 1 : 0;
    return TAB_OK;
}

tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented) {
    tab_async_sync(t);
    return do_submit(t, node_id, prevented);
}

/* Sends a generic DOM event to the worker. Wire format:
 * OP_EVENT(1) + node_id:int32 + event_type_len:size_t + event_type +
 * key_len:size_t + key + key_code:int32 + value_len:size_t + value.
 * Returns TAB_OK if the event was dispatched and the worker replied (which
 * includes a re-derived view for repainting). If *out is populated on TAB_OK,
 * it must be released with tab_page_free. */
static tab_status do_dispatch_event(tab *t, dom_node_id node_id,
                              const char *event_type,
                              const char *key, int key_code,
                              const char *value,
                              tab_page *out) {
    if (t == NULL || out == NULL || event_type == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    /* "hostkey" names no node: it goes to the document's focused element (spec/js_dom.md 7d). */
    if (node_id == DOM_NODE_NONE && strncmp(event_type, "hostkey", 7) != 0) return TAB_ERR_NULL_ARG;

    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;

    size_t tlen = strlen(event_type);
    size_t klen = (key != NULL) ? strlen(key) : 0;
    size_t vlen = (value != NULL) ? strlen(value) : 0;

    uint8_t op = OP_EVENT;
    int32_t nid = (int32_t)node_id;
    int32_t kc = key_code;
    if (write_op(t, op) != 0
     || tab_write_full(t->req_fd, &nid, sizeof nid) != 0
     || tab_write_full(t->req_fd, &tlen, sizeof tlen) != 0
     || (tlen > 0 && tab_write_full(t->req_fd, event_type, tlen) != 0)
     || tab_write_full(t->req_fd, &klen, sizeof klen) != 0
     || (klen > 0 && tab_write_full(t->req_fd, key, klen) != 0)
     || tab_write_full(t->req_fd, &kc, sizeof kc) != 0
     || tab_write_full(t->req_fd, &vlen, sizeof vlen) != 0
     || (vlen > 0 && tab_write_full(t->req_fd, value, vlen) != 0)) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }

    /* The worker replies with TAG_RESULT + TAG_VIEW (re-derived page view). */
    return tab_read_view_ex(t, out, is_activation_event(event_type));
}

tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const char *event_type,
                              const char *key, int key_code,
                              const char *value,
                              tab_page *out) {
    tab_async_sync(t);
    return do_dispatch_event(t, node_id, event_type, key, key_code, value, out);
}

/* Sends a mouse DOM event to the worker. Wire format:
 * OP_MOUSE(1) + node_id:int32 + event_type_len:size_t + event_type +
 * client_x:int32 + client_y:int32 + button:int32.
 * Returns TAB_OK if the event was dispatched and the worker replied (which
 * includes a re-derived view for repainting). */
static tab_status do_dispatch_mouse(tab *t, dom_node_id node_id,
                              const char *event_type,
                              int client_x, int client_y, int button,
                              tab_page *out) {
    if (t == NULL || out == NULL || event_type == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    if (node_id == DOM_NODE_NONE) return TAB_ERR_NULL_ARG;

    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;

    size_t tlen = strlen(event_type);
    if (tlen == 0) return TAB_ERR_NULL_ARG;

    uint8_t op = OP_MOUSE;
    int32_t nid = (int32_t)node_id;
    int32_t cx = client_x, cy = client_y, btn = button;
    if (write_op(t, op) != 0
     || tab_write_full(t->req_fd, &nid, sizeof nid) != 0
     || tab_write_full(t->req_fd, &tlen, sizeof tlen) != 0
     || tab_write_full(t->req_fd, event_type, tlen) != 0
     || tab_write_full(t->req_fd, &cx, sizeof cx) != 0
     || tab_write_full(t->req_fd, &cy, sizeof cy) != 0
     || tab_write_full(t->req_fd, &btn, sizeof btn) != 0) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }
    return tab_read_view_ex(t, out, is_activation_event(event_type));
}

tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const char *event_type,
                              int client_x, int client_y, int button,
                              tab_page *out) {
    tab_async_sync(t);
    return do_dispatch_mouse(t, node_id, event_type, client_x, client_y, button, out);
}

/* Reads the TAG_RESULT + TAG_VIEW response into *out (titles + view + console).
 * Used by tab_mutation_request, tab_subreq, tab_dispatch_event. */
tab_status tab_read_view(tab *t, tab_page *out) {
    tab_async_sync(t);
    return tab_read_view_ex(t, out, 0);
}
static tab_status tab_await_result(tab *t) {
    t->in_op = 1;
    t->batch_bytes = 0;            /* the cap is on what ONE operation is handed, not on a page's life */
    t->op_net_us = 0;
    tab_status rc = tab_await_result_inner(t);
    t->in_op = 0;
    return rc;
}

static tab_status tab_await_result_inner(tab *t) {
    for (;;) {
        uint8_t tag = 0;
        if (tab_read_full(t->resp_fd, &tag, 1) != 0) return io_failure(t);
        if (tag == TAG_RESULT) return TAB_OK;
        if (tab_serve_tag(t, tag, t->last_net_granted, 0) != 1) return io_failure(t);
    }
}

static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture) {
    if (t == NULL || out == NULL) return TAB_ERR_NULL_ARG;
    /* Until this reply is read whole, the caller is not known to hold the current view. */
    int could_be_lazy = t->lazy_asked;
    t->lazy_ok = 0;
    t->lazy_asked = 0;
    tab_status aw = tab_await_result(t);
    if (aw != TAB_OK) return aw;

    int32_t ok = 0;
    if (tab_read_full(t->resp_fd, &ok, sizeof ok) != 0) return io_failure(t);
    if (ok == VIEW_REPLY_FAIL) return TAB_ERR_RENDER;
    /* "Unchanged" only answers an operation that followed OP_LAZY; from anything else it is a desync. */
    int unchanged = (ok == VIEW_REPLY_UNCHANGED);
    if (ok != VIEW_REPLY_FULL && !(unchanged && could_be_lazy)) return io_failure(t);

    char *title = NULL, *text = NULL;
    size_t tl = 0, xl = 0;
    pv_view *view = NULL;
    if (!unchanged) {
        if (read_field(t->resp_fd, &title, &tl) != 0
         || read_field(t->resp_fd, &text, &xl) != 0) {
            free(title); free(text);
            return io_failure(t);
        }
        if (read_view(t->resp_fd, &view) != 0) {
            free(title); free(text);
            return io_failure(t);
        }
    }
    char *navreq = NULL;
    size_t nlen = 0;
    int32_t nav_replace = 0, default_prevented = 0;
    if (read_field(t->resp_fd, &navreq, &nlen) != 0
     || tab_read_full(t->resp_fd, &nav_replace, sizeof nav_replace) != 0
     || tab_read_full(t->resp_fd, &default_prevented, sizeof default_prevented) != 0) {
        free(title); free(text); free(navreq); pv_free(view);
        return io_failure(t);
    }
    int nav_oom = 0;
    char *nav_frag = NULL;
    char *nav_url = gate_js_nav(t->page_url, navreq, nlen, &nav_oom, &nav_frag);
    free(navreq);
    if (nav_oom) { free(title); free(text); pv_free(view); return TAB_ERR_OOM; }
    tab_hist_op *hist = NULL;
    size_t nhist = 0;
    int hist_go = 0;
    tab_status hs = read_history(t, t->page_url, &hist, &nhist, &hist_go);
    if (hs != TAB_OK) { free(title); free(text); pv_free(view); free(nav_url); free(nav_frag); return hs; }
    char **opens = NULL;
    size_t nopen = 0;
    int otok[TAB_MAX_OPENS] = {0}, odrop[TAB_MAX_OPENS] = {0};
    size_t ndrop = 0;
    hs = read_opens(t, t->page_url, gesture, &opens, otok, &nopen, odrop, &ndrop);
    if (hs != TAB_OK) {
        free(title); free(text); pv_free(view); free(nav_url); free(nav_frag);
        hist_ops_free(hist, nhist);
        return hs;
    }
    tab_ws_op *wsops = NULL;
    size_t nws = 0;
    hs = read_ws(t, &wsops, &nws);
    if (hs != TAB_OK) {
        free(title); free(text); pv_free(view); free(nav_url); free(nav_frag);
        hist_ops_free(hist, nhist); open_urls_free(opens, nopen);
        return hs;
    }
    tab_stored stor[WST_AREAS];
    hs = read_storage(t, stor);
    if (hs != TAB_OK) {
        free(title); free(text); pv_free(view); free(nav_url); free(nav_frag);
        hist_ops_free(hist, nhist); open_urls_free(opens, nopen); ws_ops_free(wsops, nws);
        return hs;
    }

    fb_buffer console;
    fb_buffer_init(&console);
    if (read_console(t->resp_fd, &console) != 0) {
        free(title); free(text); pv_free(view); free(nav_url); free(nav_frag);
        hist_ops_free(hist, nhist); open_urls_free(opens, nopen); ws_ops_free(wsops, nws);
        stored_free(stor);
        fb_buffer_free(&console);
        return io_failure(t);
    }
    int32_t next_ms = -1;
    if (tab_read_full(t->resp_fd, &next_ms, sizeof next_ms) != 0) {
        free(title); free(text); pv_free(view); free(nav_url); free(nav_frag);
        hist_ops_free(hist, nhist); open_urls_free(opens, nopen); ws_ops_free(wsops, nws);
        stored_free(stor);
        fb_buffer_free(&console);
        return io_failure(t);
    }
    if (read_scroll(t, out) != TAB_OK) {
        free(title); free(text); pv_free(view); free(nav_url); free(nav_frag);
        hist_ops_free(hist, nhist); open_urls_free(opens, nopen); ws_ops_free(wsops, nws);
        stored_free(stor);
        fb_buffer_free(&console);
        return TAB_ERR_IO;
    }
    out->hist = hist; out->nhist = nhist; out->hist_go = hist_go;
    out->open_urls = opens; out->nopen = nopen;
    memcpy(out->open_tokens, otok, sizeof out->open_tokens);
    memcpy(out->open_dropped, odrop, sizeof out->open_dropped);
    out->ndropped = ndrop;
    out->ws = wsops; out->nws = nws;
    memcpy(out->storage, stor, sizeof stor);

    out->title = title; out->title_len = tl;
    out->text  = text;  out->text_len  = xl;
    out->view  = view;
    out->unchanged = unchanged;
    out->nav_url = nav_url;
    out->nav_fragment = nav_frag;
    out->nav_replace = (nav_url != NULL || nav_frag != NULL) ? (nav_replace & 1) : 0;
    out->nav_quiet = nav_url != NULL && (nav_replace & 2) != 0;
    out->default_prevented = (default_prevented == 1 || default_prevented == 2) ? default_prevented : 0;
    out->console = console;
    out->next_timer_ms = (next_ms >= 0) ? (int)next_ms : -1;
    t->lazy_ok = 1;                    /* the caller now holds (or kept) the current view */
    return TAB_OK;
}

tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out) {
    tab_async_sync(t);
    if (t == NULL || out == NULL || js == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    if (len > TAB_MAX_INPUT) return TAB_ERR_TOO_LARGE;

    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;

    tab_status sr = send_request(t, OP_EVAL, js, len);
    if (sr == TAB_OK) sr = tab_await_result(t);
    if (sr != TAB_OK) return sr;

    int32_t ok = 0;
    if (tab_read_full(t->resp_fd, &ok, sizeof ok) != 0) return io_failure(t);
    if (!ok) return TAB_ERR_SCRIPT; /* no page loaded / worker-level failure */

    int32_t is_exc = 0;
    if (tab_read_full(t->resp_fd, &is_exc, sizeof is_exc) != 0) return io_failure(t);

    char *val = NULL;
    size_t vlen = 0;
    if (read_field(t->resp_fd, &val, &vlen) != 0) return io_failure(t);

    /* Console output produced by this eval (Freebug REPL transcript). */
    fb_buffer console;
    fb_buffer_init(&console);
    if (read_console(t->resp_fd, &console) != 0) {
        free(val); fb_buffer_free(&console);
        return io_failure(t);
    }

    out->value = val;
    out->value_len = vlen;
    out->is_exception = is_exc ? 1 : 0;
    out->console = console; /* ownership moves to the caller (tab_eval_result_free) */
    return TAB_OK;
}

/* Shared by tab_decode_image and tab_decode_image_data_url: sends `bytes` under
 * opcode `op` and parses the [ok][w][h][stride][dlen][pixels] response. *out must
 * already be zeroed by the caller. */
static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,
                                      tab_image *out) {
    if (len > TAB_MAX_INPUT) return TAB_ERR_TOO_LARGE;

    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;

    tab_status sr = send_request(t, op, bytes, len);
    if (sr != TAB_OK) return sr;

    int32_t ok = 0;
    if (tab_read_full(t->resp_fd, &ok, sizeof ok) != 0) return io_failure(t);
    if (!ok) return TAB_OK; /* not decodable: out stays zeroed, caller shows placeholder */

    uint32_t w = 0, h = 0, stride = 0, scale = 0, ratio = 0;
    size_t dlen = 0;
    if (tab_read_full(t->resp_fd, &w, sizeof w) != 0
     || tab_read_full(t->resp_fd, &h, sizeof h) != 0
     || tab_read_full(t->resp_fd, &stride, sizeof stride) != 0
     || tab_read_full(t->resp_fd, &scale, sizeof scale) != 0
     || tab_read_full(t->resp_fd, &ratio, sizeof ratio) != 0
     || tab_read_full(t->resp_fd, &dlen, sizeof dlen) != 0) {
        return io_failure(t);
    }
    /* The density is the worker's claim too: bounded, and it must divide the size. */
    if (scale < 1u || scale > IMG_MAX_SCALE || w % scale != 0u || h % scale != 0u || ratio > 1u)
        return io_failure(t);
    /* Validate the worker's claims against the same anti-DoS bounds the decoder
     * enforces, so a hostile child cannot desync the stream or over-claim memory
     * (dimensions_ok bounds w,h <= IMG_MAX_DIM, so w*4 and stride*h cannot overflow). */
    if (!img_dimensions_ok(w, h) || stride != w * 4u
     || dlen != (size_t)stride * (size_t)h) {
        return io_failure(t);
    }

    uint8_t *data = (uint8_t *)malloc(dlen);
    if (data == NULL) return TAB_ERR_OOM;
    if (tab_read_full(t->resp_fd, data, dlen) != 0) { free(data); return io_failure(t); }

    out->width = w;
    out->height = h;
    out->stride = stride;
    out->data = data;
    out->data_len = dlen;
    out->scale = scale;
    out->ratio_only = ratio;
    return TAB_OK;
}

tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out) {
    tab_async_join(t);   /* decoding does not change the page: the job's result stays collectable */
    if (t == NULL || out == NULL || (bytes == NULL && len != 0)) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    return tab_decode_image_op(t, OP_DECODE_IMAGE, (const char *)bytes, len, out);
}

tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out) {
    tab_async_join(t);
    if (t == NULL || data_url == NULL || out == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);

    /* The parent only checks the URI's SHAPE (a comma, a bounded body); it never
     * interprets the payload. Decoding it -- base64 or percent-encoded -- and the
     * image format decode both happen inside the confined worker. A malformed
     * data: URI is not a transport error: it behaves like "not decodable"
     * (placeholder), matching tab_decode_image's convention. */
    if (du_shape_ok(data_url) != DU_OK) return TAB_OK;
    return tab_decode_image_op(t, OP_DECODE_IMAGE_DATA, data_url, strlen(data_url), out);
}

int tab_alive(const tab *t) {
    if (t == NULL) return 0;
    tab_refresh_alive((tab *)t);
    return t->alive;
}

pid_t tab_child_pid(const tab *t) {
    return (t != NULL) ? t->pid : -1;
}

size_t tab_grant_file(tab *t, const char *path, char *out, size_t cap) {
    if (t == NULL || !t->last_net_granted) return 0;
    if (t->files == NULL) t->files = fg_new();
    return fg_add(t->files, path, out, cap);
}

void tab_close(tab *t) {
    if (t == NULL) return;
    tab_async_sync(t);                      /* a running job must not outlive its pipes */
    if (t->job_efd > 0) close(t->job_efd);
    if (t->req_fd >= 0) close(t->req_fd);   /* EOF => the child quits its loop */
    if (t->resp_fd >= 0) close(t->resp_fd);
    if (t->pid > 0 && !t->reaped) {
        kill(t->pid, SIGKILL); /* defensive: guarantee prompt teardown */
        int st;
        while (waitpid(t->pid, &st, 0) < 0 && errno == EINTR) { /* retry */ }
    }
    tab_retire_batch(t);
    if (t->mse_free != NULL) t->mse_free(t->mse_ctx);
    gpu_client_free(t->gpu);
    free(t->gpu_exe);
    free(t->frame_names);
    free(t->csp);
    free(t->page_csp);
    free(t->cookie_top);
    free(t->page_url);
    stored_free(t->storage_in);
    free(t->ext_in);
    fg_free(t->files);
    free(t);
}

static void *dispose_main(void *arg) { tab_close((tab *)arg); return NULL; }

void tab_dispose(tab *t) {
    if (t == NULL) return;
    if (t->pid > 0 && !t->reaped) kill(t->pid, SIGKILL);   /* a running job now sees the EOF */
    pthread_t th;
    if (pthread_create(&th, NULL, dispose_main, t) == 0) pthread_detach(th);
    else tab_close(t);
}

void tab_page_drop_opens(tab_page *p) {
    if (p == NULL) return;
    open_urls_free(p->open_urls, p->nopen);
    p->open_urls = NULL;
    p->nopen = 0;
}

void tab_page_free(tab_page *p) {
    if (p == NULL) return;
    free(p->title);
    free(p->text);
    pv_free(p->view);
    free(p->nav_url);
    free(p->nav_fragment);
    hist_ops_free(p->hist, p->nhist);
    p->hist = NULL;
    p->nhist = 0;
    tab_page_drop_opens(p);
    ws_ops_free(p->ws, p->nws);
    p->ws = NULL;
    p->nws = 0;
    stored_free(p->storage);
    free(p->scroll_handles);
    p->scroll_handles = NULL;
    memset(&p->scroll, 0, sizeof p->scroll);
    fb_buffer_free(&p->console);
    p->title = NULL;
    p->text = NULL;
    p->view = NULL;
    p->nav_url = NULL;
    p->nav_fragment = NULL;
    p->nav_replace = 0;
    p->nav_replace = 0;
    p->title_len = 0;
    p->text_len = 0;
}

void tab_eval_result_free(tab_eval_result *r) {
    if (r == NULL) return;
    free(r->value);
    fb_buffer_free(&r->console);
    r->value = NULL;
    r->value_len = 0;
    r->is_exception = 0;
}

void tab_image_free(tab_image *img) {
    if (img == NULL) return;
    free(img->data);
    img->data = NULL;
    img->width = 0;
    img->height = 0;
    img->stride = 0;
    img->data_len = 0;
}

/* Writes one encoded geometry table and waits for its acknowledgement (serving any network the
 * observer callbacks it triggers). No job synchronisation: the callers do that. */
static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words) {
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;
    uint8_t op = OP_GEOM;
    int wok = (tab_write_full(t->req_fd, &op, 1) == 0
            && tab_write_full(t->req_fd, &words, sizeof words) == 0
            && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);
    if (!wok) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }
    int32_t accepted = 0;
    tab_status aw = tab_await_result(t);   /* observer callbacks (lazy loaders) may fetch */
    if (aw != TAB_OK) return aw;
    if (tab_read_full(t->resp_fd, &accepted, sizeof accepted) != 0) return io_failure(t);
    return TAB_OK;
}

static int32_t *geometry_encode(const jg_table *g, size_t *words_out) {
    size_t words = jg_wire_len(g);
    if (words == 0 || words > TAB_MAX_GEOM_WORDS) return NULL;
    int32_t *buf = (int32_t *)calloc(words, sizeof *buf);
    if (buf == NULL) return NULL;
    if (jg_encode(g, buf, words) != 0) { free(buf); return NULL; }
    *words_out = words;
    return buf;
}

tab_status tab_set_geometry(tab *t, const jg_table *g) {
    if (t == NULL || g == NULL) return TAB_ERR_NULL_ARG;
    if (!t->last_net_granted) return TAB_OK;   /* untrusted page: never sent */
    tab_async_sync(t);
    size_t words = 0;
    int32_t *buf = geometry_encode(g, &words);
    if (buf == NULL) return TAB_ERR_TOO_LARGE;
    tab_status st = tab_geometry_send(t, buf, words);
    free(buf);
    return st;
}

/* ---- background jobs (tab_tick_async / tab_geometry_async) ---- */

static void job_discard(tab *t) {
    t->lazy_ok = 0;                    /* a fresh view may have died with this result */
    if (t->job_ready) tab_page_free(&t->job_page);
    memset(&t->job_page, 0, sizeof t->job_page);
    free(t->job_words);
    t->job_words = NULL;
    t->job_nwords = 0;
    t->job_ready = 0;
    t->in_async = 0;
}

/* Joins the running job; a script stopped in it goes on first. */
static void job_join(tab *t) {
    atomic_store(&t->dbg_go, 1);
    if (t->dbg_poke != NULL) t->dbg_poke(t->dbg_ctx);
    pthread_join(t->job_th, NULL);
    atomic_store(&t->dbg_go, 0);
}

/* Waits for a running job and DISCARDS its result: any other worker call is about to change
 * the page, so the finished job's view would be stale. */
static void tab_async_sync(tab *t) {
    if (t == NULL) return;
    if (t->job_running) {
        job_join(t);
        t->job_running = 0;
        t->job_ready = 1;
    }
    if (t->job_ready) job_discard(t);
}

/* Waits for a running job and KEEPS its result for tab_async_finish: for a call that leaves the
 * page as it is (decoding an image), so the job's posts, opens and console are not lost. */
static void tab_async_join(tab *t) {
    if (t != NULL && t->job_running) {
        job_join(t);
        t->job_running = 0;
        t->job_ready = 1;
    }
}

/* One queued event, on the job's thread. A submit carries no view: its verdict travels alone, and
 * what its handlers did to the page comes with the next tick. */
static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out) {
    dom_node_id node = (dom_node_id)in->node;
    switch (in->kind) {
        case IQ_MOUSE:
            return do_dispatch_mouse(t, node, in->type, in->x, in->y, in->button, out);
        case IQ_EVENT:
            return do_dispatch_event(t, node, in->type, in->key[0] != '\0' ? in->key : NULL,
                                     in->key_code, in->value, out);
        case IQ_CLICK:
            return do_click_at(t, node, in->x, in->y, out);
        case IQ_MESSAGE:
            return do_ws_event(t, in->msg_id, in->msg_kind, in->msg_code, in->value, in->value_len, out);
        case IQ_SUBMIT:
        default:
            return do_submit(t, node, &out->default_prevented);
    }
}

static void *job_main(void *arg) {
    tab *t = (tab *)arg;
    tab_page pg;
    memset(&pg, 0, sizeof pg);
    tab_status st;
    if (t->job_is_tick == TAB_JOB_INPUT) {
        st = deliver_input(t, &t->job_in, &pg);
        iq_item_free(&t->job_in);
    } else if (t->job_is_tick) st = tab_mutation_request(t, OP_TICK, (int32_t)(t->job_elapsed >= 0 ? t->job_elapsed : 0), &pg);
    else st = tab_geometry_send(t, t->job_words, t->job_nwords);
    t->job_page = pg;
    t->job_st = st;
    free(t->job_words);
    t->job_words = NULL;
    uint64_t one = 1;
    if (t->job_efd >= 0) (void)!write(t->job_efd, &one, sizeof one);
    return NULL;
}

int tab_async_fd(tab *t) {
    if (t == NULL) return -1;
    if (t->job_efd <= 0) {
        int fd = eventfd(0, EFD_CLOEXEC | EFD_NONBLOCK);
        t->job_efd = fd >= 0 ? fd : -1;
    }
    return t->job_efd;
}

int tab_async_busy(const tab *t) {
    return t != NULL && (t->job_running || t->job_ready);
}

int tab_async_done(const tab *t) {
    if (t == NULL || (!t->job_running && !t->job_ready)) return 0;
    if (t->job_ready) return 1;
    struct pollfd p = { t->job_efd, POLLIN, 0 };   /* the job signals its end before returning */
    return t->job_efd >= 0 && poll(&p, 1, 0) > 0;
}

static tab_status job_start(tab *t) {
    if (tab_async_fd(t) < 0) return TAB_ERR_SPAWN;
    t->in_async = 1;
    if (pthread_create(&t->job_th, NULL, job_main, t) != 0) {
        t->in_async = 0;
        free(t->job_words);
        t->job_words = NULL;
        return TAB_ERR_SPAWN;
    }
    t->job_running = 1;
    return TAB_OK;
}

tab_status tab_tick_async(tab *t, int elapsed_ms) {
    if (t == NULL) return TAB_ERR_NULL_ARG;
    if (tab_async_busy(t)) return TAB_ERR_BUSY;
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;
    t->job_is_tick = 1;
    t->job_elapsed = elapsed_ms;
    return job_start(t);
}

tab_status tab_input_async(tab *t, iq_item *in) {
    if (t == NULL || in == NULL) return TAB_ERR_NULL_ARG;
    if (tab_async_busy(t)) return TAB_ERR_BUSY;
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;
    t->job_is_tick = TAB_JOB_INPUT;
    t->job_in = *in;
    t->job_in.href = NULL;              /* the window's own continuation stays with it */
    in->value = NULL;
    in->value_len = 0;
    tab_status st = job_start(t);
    if (st != TAB_OK) iq_item_free(&t->job_in);
    return st;
}

tab_status tab_geometry_async(tab *t, const jg_table *g) {
    if (t == NULL || g == NULL) return TAB_ERR_NULL_ARG;
    if (!t->last_net_granted) return TAB_OK;   /* untrusted page: never sent */
    if (tab_async_busy(t)) return TAB_ERR_BUSY;
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;
    size_t words = 0;
    int32_t *buf = geometry_encode(g, &words);
    if (buf == NULL) return TAB_ERR_TOO_LARGE;
    t->job_is_tick = 0;
    t->job_words = buf;
    t->job_nwords = words;
    return job_start(t);
}

tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick) {
    if (t == NULL || out == NULL || job_status == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    if (t->job_running) {
        job_join(t);
        t->job_running = 0;
        t->job_ready = 1;
    }
    if (t->job_efd >= 0) {                       /* drain the completion counter */
        uint64_t v;
        while (read(t->job_efd, &v, sizeof v) > 0) { /* empty it */ }
    }
    if (!t->job_ready) return TAB_ERR_NULL_ARG;
    *out = t->job_page;
    memset(&t->job_page, 0, sizeof t->job_page);
    *job_status = t->job_st;
    if (was_tick != NULL) *was_tick = t->job_is_tick;
    t->job_ready = 0;
    t->in_async = 0;
    return TAB_OK;
}

tab_status tab_popstate(tab *t, int index, tab_page *out) {
    tab_async_sync(t);
    if (t == NULL || out == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    return tab_mutation_request(t, OP_POPSTATE, (int32_t)index, out);
}

static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
                        tab_page *out) {
    if (t == NULL || out == NULL || (data == NULL && len != 0)) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    if (len > (kind == TAB_WSE_EXT_MSG ? JX_MAX_DELIVER : TAB_MAX_WS_MSG)) return TAB_ERR_TOO_LARGE;
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;
    if (kind == TAB_WSE_EXT_MSG && id >= 0 && id < 64 && len > 2 && data[0] == 'i' && data[1] == '\t')
        t->ext_injected |= (uint64_t)1 << id;   /* the parent's injection is the grant */
    uint8_t op = OP_WS_EVENT;
    int32_t a[3] = { (int32_t)id, (int32_t)kind, (int32_t)code };
    if (write_op(t, op) != 0
     || tab_write_full(t->req_fd, a, sizeof a) != 0
     || tab_write_full(t->req_fd, &len, sizeof len) != 0
     || (len != 0 && tab_write_full(t->req_fd, data, len) != 0)) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }
    return tab_read_view_ex(t, out, 0);   /* a socket event is no user gesture */
}

tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
                        tab_page *out) {
    tab_async_sync(t);
    return do_ws_event(t, id, kind, code, data, len, out);
}

void tab_set_storage(tab *t, wst_area area, const char *blob, size_t len) {
    if (t == NULL || (unsigned)area >= WST_AREAS) return;
    tab_stored *s = &t->storage_in[area];
    free(s->blob);
    s->blob = NULL;
    s->len = 0;
    if (blob == NULL || len == 0 || len > TAB_MAX_STORAGE) return;
    s->blob = (char *)malloc(len);
    if (s->blob == NULL) return;
    memcpy(s->blob, blob, len);
    s->len = len;
}

void tab_anchor_free(tab_anchor *a) {
    if (a == NULL) return;
    free(a->handles);
    memset(a, 0, sizeof *a);
}

tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                            tab_anchor *out, tab_page *page) {
    return tab_anchor_query_ex(t, fragment, push_url, 0u, out, page);
}

tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
                               unsigned flags, tab_anchor *out, tab_page *page) {
    tab_async_sync(t);
    if (out != NULL) memset(out, 0, sizeof *out);
    if (page != NULL) memset(page, 0, sizeof *page);
    if (t == NULL || fragment == NULL || out == NULL || page == NULL) return TAB_ERR_NULL_ARG;
    size_t flen = strlen(fragment);
    if (flen >= ANC_MAX_FRAGMENT) return TAB_OK;          /* ANC_NONE: never a partial id */
    const char *u = (push_url != NULL) ? push_url : "";
    size_t ulen = strlen(u);
    if (ulen >= LN_MAX_TARGET) return TAB_ERR_TOO_LARGE;
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;

    uint8_t op = OP_ANCHOR, rflag = (flags & TAB_ANCHOR_REPLACE) ? 1 : 0;
    if (tab_write_full(t->req_fd, &op, 1) != 0
     || tab_write_full(t->req_fd, &flen, sizeof flen) != 0
     || (flen != 0 && tab_write_full(t->req_fd, fragment, flen) != 0)
     || tab_write_full(t->req_fd, &ulen, sizeof ulen) != 0
     || (ulen != 0 && tab_write_full(t->req_fd, u, ulen) != 0)
     || tab_write_full(t->req_fd, &rflag, 1) != 0) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }
    tab_status aw = tab_await_result(t);
    if (aw != TAB_OK) return aw;
    int32_t hdr[5];
    if (tab_read_full(t->resp_fd, hdr, sizeof hdr) != 0) return io_failure(t);
    if (hdr[0] < ANC_NONE || hdr[0] > ANC_ELEMENT || hdr[1] < 0
     || (uint32_t)hdr[1] > ANC_MAX_HANDLES || hdr[2] < 0 || hdr[2] > hdr[1]
     || (hdr[0] != ANC_ELEMENT && hdr[1] != 0)
     || hdr[3] < -SRQ_MAX_COORD || hdr[3] > SRQ_MAX_COORD
     || hdr[4] < -SRQ_MAX_COORD || hdr[4] > SRQ_MAX_COORD) return io_failure(t);
    size_t n = (size_t)hdr[1];
    dom_node_id *h = NULL;
    if (n != 0) {
        h = (dom_node_id *)calloc(n, sizeof *h);
        if (h == NULL) return io_failure(t);   /* the reply cannot be drained: resync by death */
        for (size_t i = 0; i < n; ++i) {
            int32_t v = 0;
            if (tab_read_full(t->resp_fd, &v, sizeof v) != 0) { free(h); return io_failure(t); }
            h[i] = (dom_node_id)v;
        }
    }
    int32_t has_view = 0;
    if (tab_read_full(t->resp_fd, &has_view, sizeof has_view) != 0 || (has_view != 0 && has_view != 1)) {
        free(h);
        return io_failure(t);
    }
    out->kind = (int)hdr[0];
    out->handles = h;
    out->n = n;
    out->nsub = (size_t)hdr[2];
    out->margin_top = (double)hdr[3];
    out->margin_bottom = (double)hdr[4];
    if (!has_view) return TAB_OK;
    tab_status st = tab_read_view_ex(t, page, 0);
    if (st != TAB_OK) tab_anchor_free(out);
    return st;
}
