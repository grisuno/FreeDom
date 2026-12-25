/*
 * ext_host -- one thread + one confined worker per extension background
 * (spec/ext_background.md). The worker is a tab with no network and no page: a blank
 * document whose extension bundle carries only the background scripts.
 */
#define _GNU_SOURCE
#include "ext_host.h"
#include "freedom_config.h"

#include <errno.h>
#include <openssl/evp.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/eventfd.h>
#include <time.h>
#include <unistd.h>

#include "js_ext.h"
#include "tab.h"

/* One operation of a background may emit JX_MAX_QUEUE messages, and each API call is answered:
 * both boxes must hold a whole burst or its tail is dropped and its promises never settle. */
_Static_assert(XH_MAX_OUTBOX >= 2u * JX_MAX_QUEUE && XH_MAX_INBOX >= JX_MAX_QUEUE, "ext_host boxes smaller than a burst");
#include "data_url.h"
#include "webext.h"
#include "webext_store.h"

typedef struct xh_msg { char *data; size_t len; } xh_msg;

typedef struct xh_host {
    xh_group       *g;
    uint16_t        ext;
    uint8_t        *bundle;
    size_t          blen;
    char           *doc;       /* the generated background page */
    size_t          dlen;
    char            url[320];
    char            base[300];  /* moz-extension://<id>/ */
    const wxs_store *store;
    pthread_t       th;
    size_t          nlog;      /* console lines already printed (the page's log only grows) */
    int             started;
    int             alive;     /* under g->mu */
    int             dead;      /* under g->mu: the thread ended */
    int             late;      /* under g->mu: it let a question run out of time and has said nothing since */
    int             loaded;    /* under g->mu: its document ran (or never will) */
    xh_msg          in[XH_MAX_INBOX];
    size_t          nin;       /* under g->mu */
} xh_host;

/* A network thread waiting for one answer; lives on its stack, linked under g->mu. */
typedef struct xh_wait {
    uint64_t        id;
    uint16_t        ext;
    int             done;
    wr_verdict      v;
    char           *url;
    size_t          cap;
    wr_event        ev;
    const wr_request *r;
    int             filter;    /* waits for a body, in got: */
    uint8_t        *got;       /* owned until taken; NUL-terminated */
    size_t          ngot;
    char           *ops;       /* HO_BLOCK_MAX: its header changes; NULL when the event takes none */
    struct xh_wait *next;
} xh_wait;

struct xh_group {
    xh_net          net;       /* immutable once started */
    pthread_mutex_t mu;
    pthread_cond_t  cv;
    pthread_cond_t  acv;       /* CLOCK_MONOTONIC: an answer came, a background loaded or died */
    wr_state       *wr;        /* under mu */
    xh_wait        *waits;     /* under mu */
    uint64_t        ask;       /* under mu: last question id */
    int             stop;
    int             verbose;   /* print every console line, not only errors */
    int             efd;
    xh_host        *h[WX_MAX_EXTS];
    size_t          n;
    xh_out          out[XH_MAX_OUTBOX];
    size_t          nout;
};

static uint64_t now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000u + (uint64_t)ts.tv_nsec / 1000000u;
}

/* Queues for the caller (under g->mu). data NULL = the background is gone. */
static void emit_locked(xh_group *g, uint16_t ext, const char *data, size_t len) {
    if (g->nout >= XH_MAX_OUTBOX) return;
    char *c = NULL;
    if (data != NULL) {
        if (len == (size_t)-1 || (c = (char *)malloc(len + 1)) == NULL) return;
        memcpy(c, data, len);
        c[len] = '\0';
    }
    xh_out *o = &g->out[g->nout++];
    o->ext = ext;
    o->data = c;
    o->len = (c != NULL) ? len : 0;
    uint64_t one = 1;
    ssize_t w = write(g->efd, &one, sizeof one);
    (void)w;
}

/* The unanswered question id put to THIS extension, or NULL. */
static xh_wait *wait_of(xh_group *g, uint64_t id, uint16_t ext) {
    for (xh_wait *w = g->waits; w != NULL; w = w->next)
        if (w->id == id && w->ext == ext && !w->done) return w;
    return NULL;
}

/* A piece of a filtered body. -1: not base64, or too much. */
static int piece_add(xh_wait *w, const char *b64, size_t n) {
    uint8_t *b = NULL;
    size_t l = 0;
    if (n > 0 && du_base64_decode(b64, n, &b, &l) != DU_OK) return -1;
    uint8_t *g = l > XH_MAX_FILTER - w->ngot ? NULL : (uint8_t *)realloc(w->got, w->ngot + l + 1);
    if (g != NULL) {
        w->got = g;
        if (l > 0) memcpy(g + w->ngot, b, l);
        w->ngot += l;
        g[w->ngot] = '\0';
    }
    free(b);
    return g != NULL ? 0 : -1;
}

/* A webRequest message of ext's background (under g->mu): a listener, or the answer to the one
 * question with that id put to THIS extension. 1 when it was one (never routed further). */
static int web_request_locked(xh_group *g, uint16_t ext, const char *d, size_t len) {
    uint64_t id = 0;
    const char *json = NULL;
    size_t jl = 0;
    if (wr_message(g->wr, ext, d, len)) return 1;
    int last = 0;
    if (wr_filter_piece(d, len, &id, &last, &json, &jl)) {
        xh_wait *w = wait_of(g, id, ext);
        if (w != NULL && w->filter) {
            if (piece_add(w, json, jl) != 0) { w->v = WR_CANCEL; last = 1; }
            w->done = last;
            if (last) pthread_cond_broadcast(&g->acv);
        }
        return 1;
    }
    if (!wr_answer_id(d, len, &id, &json, &jl)) return 0;
    xh_wait *w = wait_of(g, id, ext);
    if (w != NULL && !w->filter) {
        w->v = wr_answer(json, jl, w->url, w->cap);
        if (w->v == WR_REDIRECT && w->ev == WR_BEFORE_HEADERS) w->v = WR_PASS;   /* too late for it, as Firefox */
        if (w->ops != NULL && w->v == WR_PASS
            && wr_answer_headers(json, jl, w->ev == WR_HEADERS_RECEIVED ? HO_RESPONSE : HO_REQUEST,
                                 w->r->headers, w->ops, HO_BLOCK_MAX) != 0) w->v = WR_CANCEL;
        w->done = 1;
        pthread_cond_broadcast(&g->acv);
    }
    return 1;
}

/* The page's extension messages go out; returns its next timer (-1: none), or 0 when the response
 * was full (JX_MAX_QUEUE messages or near JX_MAX_QUEUE_BYTES): the worker holds more, so the host
 * steps again at once instead of leaving them until the next event. */
static int collect(xh_host *h, tab_page *p) {
    size_t nmsg = 0, bytes = 0;
    size_t nc = fb_buffer_count(&p->console);
    for (size_t i = h->nlog < nc ? h->nlog : (nc < h->nlog ? 0 : nc); i < nc; ++i) {
        const fb_entry *e = fb_buffer_at(&p->console, i);
        if (e->level == FB_ERROR || h->g->verbose) fprintf(stderr, "freedom: extension background %s: %s\n", h->base, e->text);
    }
    if (nc > 0) h->nlog = nc;
    pthread_mutex_lock(&h->g->mu);
    for (size_t i = 0; i < p->nws; ++i)
        if (p->ws[i].kind == TAB_WS_EXT_MSG && p->ws[i].id == (int)h->ext) {
            if (web_request_locked(h->g, h->ext, p->ws[i].data, p->ws[i].len)) h->late = 0;   /* it runs again */
            else emit_locked(h->g, h->ext, p->ws[i].data, p->ws[i].len);
            ++nmsg;
            bytes += p->ws[i].len;
        }
    pthread_mutex_unlock(&h->g->mu);
    int next = p->next_timer_ms;
    if (nmsg >= JX_MAX_QUEUE || (nmsg > 0 && bytes + JX_MAX_MSG > JX_MAX_QUEUE_BYTES)) next = 0;
    tab_page_free(p);
    return next;
}

/* The package path ref names in the document at doc (both without the origin): dot segments resolved
 * (RFC 3986 5.2.4, never above the root), query and fragment dropped. 0, or -1. */
static int package_path(const char *doc, const char *ref, char *out, size_t cap) {
    size_t n = 0;
    const char *slash = strrchr(doc, '/');
    if (ref[0] != '/' && slash != NULL) {
        n = (size_t)(slash - doc) + 1;
        if (n >= cap) return -1;
        memcpy(out, doc, n);
    }
    while (*ref == '/') ++ref;
    size_t end = strcspn(ref, "?#");
    for (size_t i = 0; i < end;) {
        size_t l = strcspn(ref + i, "/?#");
        int more = i + l < end;
        if (l == 2 && memcmp(ref + i, "..", 2) == 0) {
            if (n > 0) --n;
            while (n > 0 && out[n - 1] != '/') --n;
        } else if (l > 0 && !(l == 1 && ref[i] == '.')) {
            if (l + (size_t)more >= cap - n) return -1;
            memcpy(out + n, ref + i, l + (size_t)more);
            n += l + (size_t)more;
        }
        i += l + (size_t)more;
    }
    if (n == 0 || n >= cap) return -1;
    out[n] = '\0';
    return 0;
}

static int group_stopping(void *g) {
    pthread_mutex_lock(&((xh_group *)g)->mu);
    int s = ((xh_group *)g)->stop;
    pthread_mutex_unlock(&((xh_group *)g)->mu);
    return s;
}

/* The background's only window on anything outside it. A relative or root-relative URL, or
 * moz-extension://<its id>/path, is its OWN package, read-only; an https URL goes to the caller's
 * network, which checks the host permissions; anything else (another extension) is refused. The
 * worker itself never has a socket. */
static int serve_background(void *ctx, const char *method, const char *url, const char *body, size_t body_len,
                         int *out_status, char **out_body, size_t *out_body_len, char **out_ctype) {
    xh_host *h = (xh_host *)ctx;
    if (url != NULL && strncmp(url, "https://", 8) == 0 && h->g->net.fetch != NULL)
        return h->g->net.fetch(h->g->net.ctx, h->url, group_stopping, h->g, method, url, body, body_len,
                               out_status, out_body, out_body_len, out_ctype);
    if (url == NULL || (method != NULL && strcmp(method, "GET") != 0 && strcmp(method, "HEAD") != 0)) return -1;
    size_t bl = strlen(h->base);
    const char *path = NULL;
    if (strncmp(url, h->base, bl) == 0) path = url + bl;
    else if (strstr(url, "://") == NULL && strncmp(url, "//", 2) != 0 && strchr(url, ':') == NULL) path = url;
    if (path == NULL) return -1;
    char clean[256];
    if (package_path(path == url ? h->url + bl : "", path, clean, sizeof clean) != 0) return -1;
    size_t n = 0;
    char *b = wxs_read(h->store, h->ext, clean, &n);
    if (b == NULL) return -1;
    const char *mt = wxs_mime_of(clean);
    *out_ctype = strdup(mt);
    if (*out_ctype == NULL) { free(b); return -1; }
    *out_status = 200;
    *out_body = b;
    *out_body_len = n;
    return 0;
}

static void *host_main(void *arg) {
    xh_host *h = (xh_host *)arg;
    xh_group *g = h->g;
    tab *t = NULL;
    tab_page p;
    memset(&p, 0, sizeof p);
    int next = -1;
    int ok = tab_open(&t) == TAB_OK;
    if (ok) {
        tab_set_extensions(t, h->bundle, h->blen);
        tab_set_net_allowed(t, 1);
        tab_set_fetcher(t, serve_background, h);
        ok = tab_load_full(t, h->doc, h->dlen, h->url, 1, 0, 0, &p) == TAB_OK;
        if (ok) next = collect(h, &p);
    }
    uint64_t due = next >= 0 ? now_ms() + (uint64_t)next : 0, last = now_ms();
    pthread_mutex_lock(&g->mu);
    h->alive = ok;
    h->loaded = 1;
    pthread_cond_broadcast(&g->acv);
    while (ok && !g->stop) {
        if (h->nin == 0) {
            if (due == 0) pthread_cond_wait(&g->cv, &g->mu);
            else {
                uint64_t n = now_ms();
                if (n < due) {
                    struct timespec ts;
                    clock_gettime(CLOCK_REALTIME, &ts);
                    uint64_t d = due - n;
                    ts.tv_sec += (time_t)(d / 1000u);
                    ts.tv_nsec += (long)(d % 1000u) * 1000000L;
                    if (ts.tv_nsec >= 1000000000L) { ts.tv_sec++; ts.tv_nsec -= 1000000000L; }
                    (void)pthread_cond_timedwait(&g->cv, &g->mu, &ts);
                }
            }
        }
        if (g->stop) break;
        if (g->nout + JX_MAX_QUEUE > XH_MAX_OUTBOX) {   /* the window has not drained: never drop */
            struct timespec ts;
            clock_gettime(CLOCK_REALTIME, &ts);
            ts.tv_nsec += 10000000L;
            if (ts.tv_nsec >= 1000000000L) { ts.tv_sec++; ts.tv_nsec -= 1000000000L; }
            (void)pthread_cond_timedwait(&g->cv, &g->mu, &ts);
            continue;
        }
        xh_msg m = { NULL, 0 };
        if (h->nin > 0) {
            m = h->in[0];
            memmove(&h->in[0], &h->in[1], (h->nin - 1) * sizeof h->in[0]);
            h->nin--;
        }
        int tick = m.data == NULL && due != 0 && now_ms() >= due;
        pthread_mutex_unlock(&g->mu);
        tab_status st = TAB_OK;
        memset(&p, 0, sizeof p);
        if (m.data != NULL) {
            st = tab_ws_event(t, h->ext, TAB_WSE_EXT_MSG, 0, m.data, m.len, &p);
            free(m.data);
        } else if (tick) {
            uint64_t n = now_ms();
            int el = (int)(n - last > 60000u ? 60000u : n - last);
            st = tab_tick(t, el, &p);
        }
        if (m.data != NULL || tick) {
            last = now_ms();
            if (st == TAB_OK) {
                next = collect(h, &p);
                due = next >= 0 ? now_ms() + (uint64_t)next : 0;
            } else {
                tab_page_free(&p);
                if (st == TAB_ERR_DEAD || st == TAB_ERR_IO) ok = 0;
            }
        }
        pthread_mutex_lock(&g->mu);
    }
    h->alive = 0;
    h->dead = 1;
    wr_ext_gone(g->wr, h->ext);
    pthread_cond_broadcast(&g->acv);
    for (size_t i = 0; i < h->nin; ++i) free(h->in[i].data);
    h->nin = 0;
    if (!g->stop) emit_locked(g, h->ext, NULL, 0);   /* gone: its askers are told */
    pthread_mutex_unlock(&g->mu);
    if (t != NULL) tab_close(t);
    return NULL;
}

xh_group *xh_group_start(const wxs_store *s, const xh_net *net, int verbose) {
    size_t n = wxs_count(s);
    if (n == 0) return NULL;
    xh_group *g = (xh_group *)calloc(1, sizeof *g);
    if (g == NULL) return NULL;
    g->verbose = verbose;
    if (net != NULL) g->net = *net;
    g->efd = eventfd(0, EFD_CLOEXEC | EFD_NONBLOCK);
    if (g->efd < 0 || pthread_mutex_init(&g->mu, NULL) != 0) { if (g->efd >= 0) close(g->efd); free(g); return NULL; }
    if (pthread_cond_init(&g->cv, NULL) != 0) { pthread_mutex_destroy(&g->mu); close(g->efd); free(g); return NULL; }
    if (pthread_cond_init(&g->acv, NULL) != 0) {
        pthread_cond_destroy(&g->cv);
        pthread_mutex_destroy(&g->mu);
        close(g->efd);
        free(g);
        return NULL;
    }
    pthread_condattr_t ca;
    if (pthread_condattr_init(&ca) != 0) { xh_group_free(g); return NULL; }
    (void)pthread_condattr_setclock(&ca, CLOCK_MONOTONIC);
    (void)pthread_cond_destroy(&g->acv);
    (void)pthread_cond_init(&g->acv, &ca);
    (void)pthread_condattr_destroy(&ca);
    if ((g->wr = wr_new()) == NULL) { xh_group_free(g); return NULL; }
    for (size_t i = 0; i < n && i < WX_MAX_EXTS && i <= 0xffff; ++i) {
        size_t ml = 0;
        const char *mj = wxs_manifest_json(s, i, &ml);
        if (mj != NULL) (void)wr_set_ext(g->wr, (uint16_t)i, mj, ml);
        size_t bl = 0;
        uint8_t *b = wxs_bg_bundle(s, i, &bl);
        if (b == NULL) continue;
        xh_host *h = (xh_host *)calloc(1, sizeof *h);
        if (h == NULL) { free(b); continue; }
        h->g = g;
        h->ext = (uint16_t)i;
        h->bundle = b;
        h->blen = bl;
        const char *id = wxs_ext_id(s, i);
        int r = snprintf(h->url, sizeof h->url, "moz-extension://%s/%s", id ? id : "x", wxs_bg_path(s, i));
        int rb = snprintf(h->base, sizeof h->base, "moz-extension://%s/", id ? id : "x");
        if (r < 0 || (size_t)r >= sizeof h->url || rb < 0 || (size_t)rb >= sizeof h->base) { free(b); free(h); continue; }
        h->store = s;
        h->doc = wxs_bg_doc(s, i, &h->dlen);
        if (h->doc == NULL) { free(b); free(h); continue; }
        g->h[g->n++] = h;
        h->started = pthread_create(&h->th, NULL, host_main, h) == 0;
        if (h->started) fprintf(stderr, "freedom: extension '%s': background started\n", id ? id : "?");
    }
    if (g->n == 0) { xh_group_free(g); return NULL; }
    return g;
}

int xh_group_fd(const xh_group *g) { return g != NULL ? g->efd : -1; }

static xh_host *host_of(const xh_group *g, uint16_t ext) {
    for (size_t i = 0; g != NULL && i < g->n; ++i)
        if (g->h[i]->ext == ext) return g->h[i];
    return NULL;
}

int xh_group_has(const xh_group *g, uint16_t ext) {
    xh_host *h = host_of(g, ext);
    if (h == NULL) return 0;
    pthread_mutex_lock(&((xh_group *)g)->mu);
    int a = h->alive;
    pthread_mutex_unlock(&((xh_group *)g)->mu);
    return a;
}

static int post_locked(xh_host *h, const char *data, size_t len) {
    if (!h->started || h->dead || h->g->stop || h->nin >= XH_MAX_INBOX || len == (size_t)-1) return -1;
    char *c = (char *)malloc(len + 1);
    if (c == NULL) return -1;
    memcpy(c, data, len);
    c[len] = '\0';
    h->in[h->nin++] = (xh_msg){ c, len };
    pthread_cond_broadcast(&h->g->cv);
    return 0;
}

int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len) {
    xh_host *h = host_of(g, ext);
    if (h == NULL || data == NULL) return -1;
    pthread_mutex_lock(&g->mu);
    int rc = post_locked(h, data, len);
    pthread_mutex_unlock(&g->mu);
    return rc;
}

/* Waits on g->acv until dl (monotonic ms). 0 when the deadline passed. */
static int wait_answer(xh_group *g, uint64_t dl) {
    if (now_ms() >= dl) return 0;
    struct timespec ts = { (time_t)(dl / 1000u), (long)(dl % 1000u) * 1000000L };
    (void)pthread_cond_timedwait(&g->acv, &g->mu, &ts);
    return 1;
}

/* Links w, waits until dl for its answer, unlinks it (under g->mu). */
static wr_verdict answered_locked(xh_host *h, xh_wait *w, uint64_t dl) {
    xh_group *g = h->g;
    w->next = g->waits;
    g->waits = w;
    int late = 0;
    if (h->late && dl > now_ms() + FC_WEBREQUEST_LATE_MS) dl = now_ms() + FC_WEBREQUEST_LATE_MS;
    while (!w->done && !h->dead && !g->stop && !late) late = !wait_answer(g, dl);
    for (xh_wait **p = &g->waits; *p != NULL; p = &(*p)->next)
        if (*p == w) { *p = w->next; break; }
    if (w->done) return w->v;
    if (h->dead || g->stop) return WR_PASS;
    h->late = 1;
    fprintf(stderr, "freedom: extension background %s did not answer a request: cancelled\n", h->base);
    return WR_CANCEL;
}

/* The body a filter waits for will not come. */
static void filter_none(xh_host *h, uint64_t id) {
    char m[64];
    int n = snprintf(m, sizeof m, "f\t0\t%llu\t!", (unsigned long long)id);
    if (n > 0 && (size_t)n < sizeof m) (void)post_locked(h, m, (size_t)n);
}

/* One background's say on r (under g->mu, released while waiting). */
static wr_verdict ask_locked(xh_host *h, wr_event ev, const wr_request *r, unsigned wait_ms, char *url, size_t cap, char *ops) {
    xh_group *g = h->g;
    uint64_t dl = now_ms() + wait_ms;
    if (ev == WR_BEFORE_REQUEST && wr_may_block(g->wr, h->ext))
        while (h->started && !h->loaded && !g->stop)
            if (!wait_answer(g, dl)) return WR_PASS;
    int block = 0;
    size_t n = 0;
    xh_wait w = { .id = ++g->ask, .ext = h->ext, .v = WR_PASS, .url = url, .cap = cap, .ev = ev, .r = r, .ops = ops };
    char *q = wr_question(g->wr, h->ext, ev, r, w.id, &block, &n);
    if (q == NULL) return WR_PASS;
    int rc = post_locked(h, q, n);
    free(q);
    if (!block) return WR_PASS;
    if (rc != 0) return h->dead || g->stop ? WR_PASS : WR_CANCEL;   /* alive but flooded: fail closed */
    return answered_locked(h, &w, dl);
}

/* The body of r through one background (under g->mu). -1: the request must fail. */
static int filter_locked(xh_host *h, const wr_request *r, unsigned wait_ms, uint8_t **body, size_t *len) {
    xh_group *g = h->g;
    if (!wr_filter_take(g->wr, h->ext, r)) return 0;
    if (*len > XH_MAX_FILTER) { filter_none(h, r->id); return 0; }
    xh_wait w = { .id = ++g->ask, .ext = h->ext, .v = WR_PASS, .r = r, .filter = 1 };
    size_t el = 4u * ((*len + 2u) / 3u), hl = 0;
    char *m = (char *)malloc(64u + el);
    if (m == NULL) return -1;
    hl = (size_t)snprintf(m, 64, "f\t%llu\t%llu\t", (unsigned long long)w.id, (unsigned long long)r->id);
    int en = *len > 0 ? EVP_EncodeBlock((unsigned char *)m + hl, *body, (int)*len) : 0;
    int rc = post_locked(h, m, hl + (size_t)en);
    free(m);
    if (rc != 0) return h->dead || g->stop ? 0 : -1;
    wr_verdict v = answered_locked(h, &w, now_ms() + wait_ms);
    if (v != WR_PASS || !w.done || w.got == NULL) { free(w.got); return v == WR_PASS ? 0 : -1; }
    free(*body);
    *body = w.got;
    *len = w.ngot;
    return 0;
}

int xh_filter_body(xh_group *g, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **body, size_t *len) {
    if (g == NULL || r == NULL || body == NULL || len == NULL) return 0;
    int rc = 0;
    pthread_mutex_lock(&g->mu);
    for (size_t i = 0; i < g->n && rc == 0; ++i) {
        rc = filter_locked(g->h[i], r, wait_ms, body, len);
        if (rc != 0 && ext != NULL) *ext = g->h[i]->ext;
    }
    pthread_mutex_unlock(&g->mu);
    return rc;
}

wr_verdict xh_web_request(xh_group *g, wr_event ev, wr_request *r, unsigned wait_ms, uint16_t *ext, char *url, size_t cap) {
    if (url != NULL && cap > 0) url[0] = '\0';
    if (r != NULL && r->ops != NULL && r->ops_cap > 0) r->ops[0] = '\0';   /* an answer of no edits, whatever returns early */
    if (g == NULL || r == NULL || url == NULL || cap == 0) return WR_PASS;
    wr_verdict out = WR_PASS;
    int holds = ev == WR_BEFORE_REQUEST || ev == WR_BEFORE_HEADERS || ev == WR_HEADERS_RECEIVED;
    int edits = r->ops != NULL && r->ops_cap > 0 && (ev == WR_BEFORE_HEADERS || ev == WR_HEADERS_RECEIVED);
    char *u = (char *)malloc(cap), *ops = edits ? (char *)malloc(HO_BLOCK_MAX) : NULL;
    if (edits) r->ops[0] = '\0';
    if (u == NULL || (edits && ops == NULL)) { free(u); free(ops); return holds ? WR_CANCEL : WR_PASS; }
    pthread_mutex_lock(&g->mu);
    for (size_t i = 0; i < g->n && out != WR_CANCEL; ++i) {
        u[0] = '\0';
        if (ops != NULL) ops[0] = '\0';
        if ((ev == WR_ERROR || ev == WR_COMPLETED) && wr_filter_take(g->wr, g->h[i]->ext, r)) filter_none(g->h[i], r->id);
        wr_verdict v = ask_locked(g->h[i], ev, r, wait_ms, u, cap, ops);
        if (v == WR_PASS && ops != NULL && ops[0] != '\0') ho_merge(r->ops, r->ops_cap, ops, 0);
        if (v == WR_PASS || (v == WR_REDIRECT && out == WR_REDIRECT)) continue;
        out = v;
        if (ext != NULL) *ext = g->h[i]->ext;
        if (v == WR_REDIRECT) memcpy(url, u, strlen(u) + 1);
        else url[0] = '\0';
    }
    pthread_mutex_unlock(&g->mu);
    free(u);
    free(ops);
    return out;
}

void xh_gate_set(xh_gate *t, xh_group *g) {
    pthread_mutex_lock(&t->mu);
    xh_group *old = t->g;
    t->g = NULL;
    if (old != NULL && t->users > 0) {   /* its askers pass; its hosts end when it is freed */
        pthread_mutex_lock(&old->mu);
        old->stop = 1;
        pthread_cond_broadcast(&old->acv);
        pthread_cond_broadcast(&old->cv);
        pthread_mutex_unlock(&old->mu);
    }
    while (t->users > 0) pthread_cond_wait(&t->cv, &t->mu);
    t->g = g;
    pthread_mutex_unlock(&t->mu);
}

/* The group, held until gate_out; NULL none. */
static xh_group *gate_in(xh_gate *t) {
    pthread_mutex_lock(&t->mu);
    xh_group *g = t->g;
    if (g != NULL) t->users++;
    pthread_mutex_unlock(&t->mu);
    return g;
}

static void gate_out(xh_gate *t) {
    pthread_mutex_lock(&t->mu);
    if (--t->users == 0) pthread_cond_broadcast(&t->cv);
    pthread_mutex_unlock(&t->mu);
}

wr_verdict xh_gate_request(xh_gate *t, wr_event ev, wr_request *r, unsigned wait_ms, uint16_t *ext, char *url, size_t cap) {
    pthread_mutex_lock(&t->mu);
    if (r->id == 0) r->id = ++t->seq;
    pthread_mutex_unlock(&t->mu);
    xh_group *g = gate_in(t);
    if (g == NULL) return WR_PASS;
    wr_verdict v = xh_web_request(g, ev, r, wait_ms, ext, url, cap);
    gate_out(t);
    return v;
}

int xh_gate_filter(xh_gate *t, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **body, size_t *len) {
    xh_group *g = gate_in(t);
    if (g == NULL) return 0;
    int rc = xh_filter_body(g, r, wait_ms, ext, body, len);
    gate_out(t);
    return rc;
}

size_t xh_group_take(xh_group *g, xh_out *out, size_t cap) {
    if (g == NULL || out == NULL) return 0;
    uint64_t v;
    ssize_t r = read(g->efd, &v, sizeof v);
    (void)r;
    pthread_mutex_lock(&g->mu);
    size_t k = g->nout < cap ? g->nout : cap;
    memcpy(out, g->out, k * sizeof *out);
    memmove(&g->out[0], &g->out[k], (g->nout - k) * sizeof g->out[0]);
    g->nout -= k;
    if (g->nout > 0) { uint64_t one = 1; ssize_t w = write(g->efd, &one, sizeof one); (void)w; }
    pthread_mutex_unlock(&g->mu);
    return k;
}

void xh_group_free(xh_group *g) {
    if (g == NULL) return;
    pthread_mutex_lock(&g->mu);
    g->stop = 1;
    pthread_cond_broadcast(&g->cv);
    pthread_cond_broadcast(&g->acv);
    pthread_mutex_unlock(&g->mu);
    for (size_t i = 0; i < g->n; ++i) {
        if (g->h[i]->started) pthread_join(g->h[i]->th, NULL);
        for (size_t k = 0; k < g->h[i]->nin; ++k) free(g->h[i]->in[k].data);
        free(g->h[i]->bundle);
        free(g->h[i]->doc);
        free(g->h[i]);
    }
    for (size_t i = 0; i < g->nout; ++i) free(g->out[i].data);
    wr_free(g->wr);
    pthread_cond_destroy(&g->acv);
    pthread_cond_destroy(&g->cv);
    pthread_mutex_destroy(&g->mu);
    close(g->efd);
    free(g);
}
