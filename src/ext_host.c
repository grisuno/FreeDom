/*
 * ext_host -- one thread + one confined worker per extension background
 * (spec/ext_background.md). The worker is a tab with no network and no page: a blank
 * document whose extension bundle carries only the background scripts.
 */
#define _GNU_SOURCE
#include "ext_host.h"

#include <errno.h>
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
    int             started;
    int             alive;     /* under g->mu */
    int             dead;      /* under g->mu: the thread ended */
    xh_msg          in[XH_MAX_INBOX];
    size_t          nin;       /* under g->mu */
} xh_host;

struct xh_group {
    pthread_mutex_t mu;
    pthread_cond_t  cv;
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

/* The page's extension messages go out; returns its next timer (-1: none), or 0 when the response
 * was full (JX_MAX_QUEUE messages or near JX_MAX_QUEUE_BYTES): the worker holds more, so the host
 * steps again at once instead of leaving them until the next event. */
static int collect(xh_host *h, tab_page *p) {
    size_t nmsg = 0, bytes = 0;
    for (size_t i = 0; i < fb_buffer_count(&p->console); ++i) {
        const fb_entry *e = fb_buffer_at(&p->console, i);
        if (e->level == FB_ERROR || h->g->verbose) fprintf(stderr, "freedom: extension background %s: %s\n", h->base, e->text);
    }
    pthread_mutex_lock(&h->g->mu);
    for (size_t i = 0; i < p->nws; ++i)
        if (p->ws[i].kind == TAB_WS_EXT_MSG && p->ws[i].id == (int)h->ext) {
            emit_locked(h->g, h->ext, p->ws[i].data, p->ws[i].len);
            ++nmsg;
            bytes += p->ws[i].len;
        }
    pthread_mutex_unlock(&h->g->mu);
    int next = p->next_timer_ms;
    if (nmsg >= JX_MAX_QUEUE || (nmsg > 0 && bytes + JX_MAX_MSG > JX_MAX_QUEUE_BYTES)) next = 0;
    tab_page_free(p);
    return next;
}

/* The background's only window on anything outside it: its OWN package, read-only. A relative or
 * root-relative URL, or moz-extension://<its id>/path, is served from the package; every other
 * URL (any network, another extension) is refused, so the worker still has no network. */
static int serve_package(void *ctx, const char *method, const char *url, const char *body, size_t body_len,
                         int *out_status, char **out_body, size_t *out_body_len, char **out_ctype) {
    (void)body;
    (void)body_len;
    xh_host *h = (xh_host *)ctx;
    if (url == NULL || (method != NULL && strcmp(method, "GET") != 0 && strcmp(method, "HEAD") != 0)) return -1;
    size_t bl = strlen(h->base);
    const char *path = NULL;
    if (strncmp(url, h->base, bl) == 0) path = url + bl;
    else if (strstr(url, "://") == NULL && strncmp(url, "//", 2) != 0 && strchr(url, ':') == NULL) path = url;
    if (path == NULL) return -1;
    while (path[0] == '.' && path[1] == '/') path += 2;
    char clean[256];
    size_t k = strcspn(path, "?#");
    if (k == 0 || k >= sizeof clean) return -1;
    memcpy(clean, path, k);
    clean[k] = '\0';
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
        tab_set_fetcher(t, serve_package, h);
        ok = tab_load_full(t, h->doc, h->dlen, h->url, 1, 0, 0, &p) == TAB_OK;
        if (ok) next = collect(h, &p);
    }
    uint64_t due = next >= 0 ? now_ms() + (uint64_t)next : 0, last = now_ms();
    pthread_mutex_lock(&g->mu);
    h->alive = ok;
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
    for (size_t i = 0; i < h->nin; ++i) free(h->in[i].data);
    h->nin = 0;
    if (!g->stop) emit_locked(g, h->ext, NULL, 0);   /* gone: its askers are told */
    pthread_mutex_unlock(&g->mu);
    if (t != NULL) tab_close(t);
    return NULL;
}

xh_group *xh_group_start(const wxs_store *s, int verbose) {
    size_t n = wxs_count(s);
    if (n == 0) return NULL;
    xh_group *g = (xh_group *)calloc(1, sizeof *g);
    if (g == NULL) return NULL;
    g->verbose = verbose;
    g->efd = eventfd(0, EFD_CLOEXEC | EFD_NONBLOCK);
    if (g->efd < 0 || pthread_mutex_init(&g->mu, NULL) != 0) { if (g->efd >= 0) close(g->efd); free(g); return NULL; }
    if (pthread_cond_init(&g->cv, NULL) != 0) { pthread_mutex_destroy(&g->mu); close(g->efd); free(g); return NULL; }
    for (size_t i = 0; i < n && i < WX_MAX_EXTS && i <= 0xffff; ++i) {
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
        int r = snprintf(h->url, sizeof h->url, "moz-extension://%s/_generated_background_page.html", id ? id : "x");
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

int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len) {
    xh_host *h = host_of(g, ext);
    if (h == NULL || data == NULL || len == (size_t)-1 || !h->started) return -1;
    char *c = (char *)malloc(len + 1);
    if (c == NULL) return -1;
    memcpy(c, data, len);
    c[len] = '\0';
    pthread_mutex_lock(&g->mu);
    int ok = h->nin < XH_MAX_INBOX && !h->dead && !g->stop;
    if (ok) { h->in[h->nin++] = (xh_msg){ c, len }; pthread_cond_broadcast(&g->cv); }
    pthread_mutex_unlock(&g->mu);
    if (!ok) free(c);
    return ok ? 0 : -1;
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
    pthread_mutex_unlock(&g->mu);
    for (size_t i = 0; i < g->n; ++i) {
        if (g->h[i]->started) pthread_join(g->h[i]->th, NULL);
        for (size_t k = 0; k < g->h[i]->nin; ++k) free(g->h[i]->in[k].data);
        free(g->h[i]->bundle);
        free(g->h[i]->doc);
        free(g->h[i]);
    }
    for (size_t i = 0; i < g->nout; ++i) free(g->out[i].data);
    pthread_cond_destroy(&g->cv);
    pthread_mutex_destroy(&g->mu);
    close(g->efd);
    free(g);
}
