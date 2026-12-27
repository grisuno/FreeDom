/*
 * image_loader -- see include/image_loader.h and spec/page_load.md.
 */
#define _GNU_SOURCE

#include "image_loader.h"

#include "data_url.h"
#include "freedom_config.h"
#include "req_meta.h"

#include <pthread.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct il_req {
    struct il_req *next;
    char          *href;
    char          *data;                /* the data: URL behind href, NULL for itself */
    rqm_ask        ask;                 /* who asks; no initiator = the loader's page */
} il_req;

static void req_free(il_req *q) {
    if (q == NULL) return;
    free(q->href);
    free(q->data);
    rqm_ask_free(&q->ask);
    free(q);
}

struct il_loader {
    pthread_mutex_t mu;                 /* queue, counters, closing */
    pthread_mutex_t dec_mu;             /* the decoding worker speaks one request at a time */
    il_req         *head, *tail;
    size_t          pending;
    int             threads, closing;
    tab            *dec;                /* opened by the first decode */
    tab_fetch_fn    fetch;
    void           *fetch_ctx;
    void          (*free_ctx)(void *);
    int             write_fd;
    uint64_t        uid;
};

static atomic_uint_fast64_t g_uid = 1;

void il_result_free(il_result *r) {
    if (r == NULL) return;
    tab_image_free(&r->pixels);
    free(r->href);
    free(r);
}

uint64_t il_uid(const il_loader *l) { return (l != NULL) ? l->uid : 0; }

il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd) {
    il_loader *l = (il_loader *)calloc(1, sizeof *l);
    if (l == NULL) {
        if (free_ctx != NULL) free_ctx(fetch_ctx);
        return NULL;
    }
    (void)pthread_mutex_init(&l->mu, NULL);
    (void)pthread_mutex_init(&l->dec_mu, NULL);
    l->fetch = fetch;
    l->fetch_ctx = fetch_ctx;
    l->free_ctx = free_ctx;
    l->write_fd = write_fd;
    l->uid = atomic_fetch_add(&g_uid, 1);
    return l;
}

/* Called once nobody else holds l: no thread left and closed. */
static void destroy(il_loader *l) {
    if (l->dec != NULL) tab_close(l->dec);
    if (l->free_ctx != NULL) l->free_ctx(l->fetch_ctx);
    pthread_mutex_destroy(&l->mu);
    pthread_mutex_destroy(&l->dec_mu);
    free(l);
}

static void decode(il_loader *l, const char *href, const char *body, size_t len, tab_image *out) {
    pthread_mutex_lock(&l->dec_mu);
    if (l->dec != NULL && !tab_alive(l->dec)) {   /* a hostile image killed it: the next gets a new one */
        tab_close(l->dec);
        l->dec = NULL;
    }
    if (l->dec == NULL && tab_open(&l->dec) != TAB_OK) l->dec = NULL;
    if (l->dec != NULL) {
        tab_status s = (body != NULL) ? tab_decode_image(l->dec, (const uint8_t *)body, len, out)
                                      : tab_decode_image_data_url(l->dec, href, out);
        if (s != TAB_OK) tab_image_free(out);
    }
    pthread_mutex_unlock(&l->dec_mu);
}

static void serve(il_loader *l, char *href, char *data) {
    il_result *r = (il_result *)calloc(1, sizeof *r);
    if (r == NULL) { free(href); free(data); return; }
    r->uid = l->uid;
    r->href = href;
    if (data != NULL || du_is_data_url(href)) {
        decode(l, data != NULL ? data : href, NULL, 0, &r->pixels);
        free(data);
    } else {
        int st = 0;
        char *body = NULL, *ctype = NULL;
        size_t len = 0;
        if (l->fetch(l->fetch_ctx, "GET", href, NULL, 0, &st, &body, &len, &ctype) == 0 && body != NULL)
            decode(l, href, body, len, &r->pixels);
        free(body);
        free(ctype);
    }
    if (write(l->write_fd, &r, sizeof r) != (ssize_t)sizeof r) il_result_free(r);   /* window gone */
}

static void *thread_main(void *arg) {
    il_loader *l = (il_loader *)arg;
    pthread_mutex_lock(&l->mu);
    while (!l->closing && l->head != NULL) {
        il_req *q = l->head;
        l->head = q->next;
        if (l->head == NULL) l->tail = NULL;
        pthread_mutex_unlock(&l->mu);
        char *href = q->href, *data = q->data;
        q->href = q->data = NULL;
        rqm_ask outer = rqm_set_ask(q->ask);
        serve(l, href, data);
        (void)rqm_set_ask(outer);
        req_free(q);
        pthread_mutex_lock(&l->mu);
        l->pending--;
    }
    int last = (--l->threads == 0 && l->closing);
    pthread_mutex_unlock(&l->mu);
    if (last) destroy(l);
    return NULL;
}

int il_request(il_loader *l, const char *href, const char *data) {
    if (l == NULL || href == NULL) return -1;
    il_req *q = (il_req *)calloc(1, sizeof *q);
    if (q == NULL) return -1;
    rqm_ask who = rqm_get_ask();
    who.dest = RQM_IMAGE;
    if ((q->href = strdup(href)) == NULL || (data != NULL && (q->data = strdup(data)) == NULL)
        || rqm_ask_own(&q->ask, &who) != 0) {
        req_free(q);
        return -1;
    }
    pthread_mutex_lock(&l->mu);
    int ok = (l->pending < IL_MAX_PENDING);
    if (ok && l->threads < FC_IMG_THREADS) {      /* threads live while there is work */
        pthread_t th;
        pthread_attr_t at;
        int have = (pthread_attr_init(&at) == 0);
        if (have) (void)pthread_attr_setdetachstate(&at, PTHREAD_CREATE_DETACHED);
        if (pthread_create(&th, have ? &at : NULL, thread_main, l) == 0) l->threads++;
        if (have) pthread_attr_destroy(&at);
    }
    ok = ok && l->threads > 0;
    if (ok) {
        if (l->tail != NULL) l->tail->next = q; else l->head = q;
        l->tail = q;
        l->pending++;
    }
    pthread_mutex_unlock(&l->mu);
    if (!ok) { req_free(q); return -1; }
    return 0;
}

void il_close(il_loader *l) {
    if (l == NULL) return;
    pthread_mutex_lock(&l->mu);
    l->closing = 1;
    while (l->head != NULL) {
        il_req *q = l->head;
        l->head = q->next;
        req_free(q);
    }
    l->tail = NULL;
    int idle = (l->threads == 0);
    pthread_mutex_unlock(&l->mu);
    if (idle) destroy(l);
}
