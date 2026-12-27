/*
 * bui_webreq -- webRequest on the window's network paths (spec/web_request.md): the network threads
 * ask the extensions' backgrounds here, after the parent's own policy let the request through.
 * Reads no window state: what a request needs travels in ext_req.
 */
#define _GNU_SOURCE
#include "bui_shared.h"
#include "cookie.h"
#include "freedom_config.h"

#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Like g_net_mu: network threads outlive the window's own structures. */
static xh_gate g_gate = XH_GATE_INIT;
static pthread_t g_window_thread;   /* written before any network thread exists */

void ext_gate_set(xh_group *g) {
    g_window_thread = pthread_self();
    xh_gate_set(&g_gate, g);
}

/* A frame has no number of its own on the network side: its document's address names it, so every
 * request of one document agrees. Never 0, the tab's own document. */
static int frame_of(const char *url) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; url[i] != '\0' && url[i] != '#'; ++i) h = (h ^ (unsigned char)url[i]) * 16777619u;
    return (int)(h & 0x3fffffffu) + 1;
}

/* 1 when a and b are the same document, whatever the fragment. */
static int same_document(const char *a, const char *b) {
    size_t n = strcspn(a, "#");
    return n == strcspn(b, "#") && memcmp(a, b, n) == 0;
}

static wr_request describe(ext_req *q, int status) {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    wr_request r;
    memset(&r, 0, sizeof r);
    r.url = q->url;
    r.initiator = q->from;
    r.method = q->method;
    r.dest = q->dest;
    r.tab = q->tab != 0 ? (long)q->tab : -1;
    if (q->dest == RQM_IFRAME) r.frame = frame_of(q->url);
    else if (q->dest != RQM_DOCUMENT && q->from != NULL && q->from[0] != '\0' && q->top != NULL && !same_document(q->from, q->top))
        r.frame = frame_of(q->from);
    r.status = status;
    r.now_ms = (double)ts.tv_sec * 1000.0 + (double)(ts.tv_nsec / 1000000L);
    r.id = q->id;
    return r;
}

static unsigned ask_wait(void) {
    /* The window's thread serves the backgrounds' API calls: a listener that waits for one could
     * only be answered after this returns. */
    return pthread_equal(pthread_self(), g_window_thread) ? FC_WEBREQUEST_WINDOW_MS : FC_WEBREQUEST_TIMEOUT_MS;
}

wr_verdict ext_request_ask(ext_req *q, uint16_t *ext, char *to, size_t cap) {
    wr_request r = describe(q, 0);
    wr_verdict v = xh_gate_request(&g_gate, WR_BEFORE_REQUEST, &r, ask_wait(), ext, to, cap);
    q->id = r.id;
    return v;
}

void ext_request_done(ext_req *q, int status) {
    char none[1];
    wr_request r = describe(q, status);
    (void)xh_gate_request(&g_gate, status > 0 ? WR_COMPLETED : WR_ERROR, &r, 0, NULL, none, sizeof none);
}

size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap) {
    ext_hdr_ask *h = (ext_hdr_ask *)ctx;
    char none[1];
    (void)wxs_request_headers(h->a, url, method, lines, out, cap);
    char *now = ho_apply(lines, out), *ops = (char *)calloc(1, HO_BLOCK_MAX);
    ext_req q = *h->q;
    q.url = url;                                    /* this hop's */
    wr_request r = describe(&q, 0);
    r.headers = now;
    r.ops = ops;
    r.ops_cap = HO_BLOCK_MAX;
    wr_verdict v = now != NULL && ops != NULL
        ? xh_gate_request(&g_gate, WR_BEFORE_HEADERS, &r, ask_wait(), &h->by, none, sizeof none) : WR_CANCEL;
    if (v == WR_CANCEL) h->cancelled = 1;
    else {
        if (ops[0] != '\0') {
            ho_merge(out, cap, ops, 0);
            free(now);
            now = ho_apply(lines, out);
        }
        r.headers = now;
        r.ops = NULL;
        (void)xh_gate_request(&g_gate, WR_SEND_HEADERS, &r, 0, NULL, none, sizeof none);
    }
    free(now);
    free(ops);
    return v == WR_CANCEL ? SF_HDR_CANCEL : strlen(out);
}

/* The extensions' verdict on a hop, kept for the caller. 1: the chain ends here. */
static int hop_ends(ext_hdr_ask *h, wr_verdict v, const char *method) {
    if (v == WR_CANCEL) h->cancelled = 1;
    if (v == WR_REDIRECT) h->away = 1;
    h->to_get = strcmp(method, "GET") == 0;
    return v != WR_PASS;
}

void storage_forget_note(char **list, const char *url, const char *headers) {
    char origin[WST_ORIGIN_MAX];
    if ((ck_clears(headers) & CK_CLEAR_STORAGE) == 0 || rqm_origin_of(url, origin, sizeof origin) != 0) return;
    const size_t had = *list != NULL ? strlen(*list) : 0, n = strlen(origin);
    char *grown = (char *)realloc(*list, had + n + 2);
    if (grown == NULL) return;
    memcpy(grown + had, origin, n);
    memcpy(grown + had + n, "\n", 2);
    *list = grown;
}

int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const char *headers) {
    ext_hdr_ask *h = (ext_hdr_ask *)ctx;
    ++h->hops;
    if (h->forget != NULL) storage_forget_note(h->forget, from, headers);
    if (h->coop != NULL) rsg_coop_hop(h->coop, from, headers);
    if (h->a != NULL && headers != NULL) {
        ext_req q = *h->q;
        q.url = from;
        wr_request r = describe(&q, (int)code);
        r.headers = headers;
        if (hop_ends(h, xh_gate_request(&g_gate, WR_HEADERS_RECEIVED, &r, ask_wait(), &h->by, h->to, h->cap), method)) return 1;
        char none[1];
        r.redirect = to;
        (void)xh_gate_request(&g_gate, WR_BEFORE_REDIRECT, &r, 0, NULL, none, sizeof none);
    }
    if (h->ask != NULL && !cspr_admits(h->ask, to, 1)) {
        if (getenv("FREEDOM_TRACE_FETCH") != NULL) fprintf(stderr, "fetch[gui] %s -> redirect the page's policy refuses: %s\n", from, to);
        return 1;
    }
    if (net_host_refused(h->w, h->alive, to, h->page_trusted)) {
        if (getenv("FREEDOM_TRACE_FETCH") != NULL) fprintf(stderr, "fetch[gui] %s -> redirect to a blocked host: %s\n", from, to);
        /* A document goes there as a navigation of its own: refused, with the reason on the page. */
        size_t n = strlen(to);
        if (h->page_trusted < 0 && n < h->cap) { memcpy(h->to, to, n + 1); h->away = 1; }
        return 1;
    }
    if (h->a == NULL || h->a->s == NULL) return 0;
    dnr_result d = wxs_net_route(h->a->s, to, h->a->initiator, h->a->dest, method, h->to, h->cap);
    wr_verdict v = d.verdict == DNR_PASS ? WR_PASS : d.verdict == DNR_REDIRECT_URL ? WR_REDIRECT : WR_CANCEL;
    if (d.verdict == DNR_REDIRECT) {
        const char *id = wxs_ext_id(h->a->s, (size_t)d.ext), *path = d.path + (d.path[0] == '/');
        int n = id != NULL ? snprintf(h->to, h->cap, "moz-extension://%s/%s", id, path) : -1;
        if (n > 0 && (size_t)n < h->cap) v = WR_REDIRECT;
    }
    if (v != WR_PASS) h->by = (uint16_t)d.ext;
    if (v == WR_PASS) {
        ext_req q = *h->q;
        q.url = to;
        q.method = method;
        v = ext_request_ask(&q, &h->by, h->to, h->cap);
    }
    if (v != WR_PASS && getenv("FREEDOM_TRACE_FETCH") != NULL)
        fprintf(stderr, "fetch[gui] %s -> redirect to %s %s by extension %u\n", from, to,
                v == WR_CANCEL ? "blocked" : "sent elsewhere", (unsigned)h->by);
    return hop_ends(h, v, method);
}

/* The response fields the rest of the browser reads, from its changed header lines. */
static void refresh(char **field, const char *lines, const char *name) {
    char v[2048];
    char *n = ho_value(lines, name, v, sizeof v) >= 0 ? strdup(v) : NULL;
    free(*field);
    *field = n;
}

wr_verdict ext_response_judge(ext_hdr_ask *h, sf_response *resp, char *to, size_t cap) {
    if (cap > 0) to[0] = '\0';
    ext_req q = *h->q;
    if (resp->final_url != NULL) q.url = resp->final_url;
    char *rules = wxs_response_headers(h->a, q.url, q.method, resp->headers), *ops = (char *)calloc(1, HO_BLOCK_MAX);
    wr_request r = describe(&q, (int)resp->http_code);
    r.headers = resp->headers;                      /* what the server said; the rules come after, as in Chrome */
    r.ops = ops;
    r.ops_cap = HO_BLOCK_MAX;
    wr_verdict v = ops != NULL ? xh_gate_request(&g_gate, WR_HEADERS_RECEIVED, &r, ask_wait(), &h->by, to, cap) : WR_CANCEL;
    char *now = v == WR_PASS && (rules != NULL || ops[0] != '\0') ? ho_apply(rules != NULL ? rules : resp->headers, ops) : NULL;
    if (v == WR_PASS && now == NULL && (rules != NULL || ops[0] != '\0')) v = WR_CANCEL;
    if (now != NULL) {
        free(resp->headers);
        resp->headers = now;
        refresh(&resp->content_type, now, "content-type");
        refresh(&resp->content_disposition, now, "content-disposition");
    }
    if (v == WR_PASS) {
        char none[1];
        r.headers = resp->headers;
        r.ops = NULL;
        (void)xh_gate_request(&g_gate, WR_RESPONSE_STARTED, &r, 0, NULL, none, sizeof none);
        if (xh_gate_filter(&g_gate, &r, ask_wait(), &h->by, &resp->body, &resp->body_len) != 0) v = WR_CANCEL;
    }
    if (v == WR_CANCEL) h->cancelled = 1;
    free(rules);
    free(ops);
    return v;
}

char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const char **mime) {
    char id[160], path[300];
    const char *own = wxs_ext_id(wx, ext);
    if (own == NULL || wx_ext_url(url, id, sizeof id, path, sizeof path) != 0 || strcmp(id, own) != 0) return NULL;
    *mime = wxs_mime_of(path);
    return wxs_read(wx, ext, path, len);
}
