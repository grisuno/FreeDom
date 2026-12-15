/*
 * xfer_loop -- see include/xfer_loop.h and spec/xfer_loop.md.
 */
#define _GNU_SOURCE

#include "xfer_loop.h"

#include <pthread.h>
#include <signal.h>
#include <stddef.h>

#define XL_MAX_IDLE_CONNS 64L    /* pooled connections kept across requests */
#define XL_POLL_MS        1000   /* progress/cancel callbacks run at least this often */
#define XL_IDLE_POLL_MS   60000  /* nothing to do: a new job wakes the poll */

/* A transfer waiting for its result; lives on its caller's stack. */
typedef struct xl_job {
    CURL          *h;
    CURLcode       rc;
    int            done;
    struct xl_job *next;
} xl_job;

static pthread_once_t  xl_once = PTHREAD_ONCE_INIT;
static pthread_mutex_t xl_mu = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  xl_done = PTHREAD_COND_INITIALIZER;
static xl_job         *xl_queue;      /* under xl_mu */
static CURLM          *xl_multi;      /* the network thread's; others only wake it */

static void finish(xl_job *j, CURLcode rc) {
    pthread_mutex_lock(&xl_mu);
    j->rc = rc;
    j->done = 1;
    pthread_cond_broadcast(&xl_done);
    pthread_mutex_unlock(&xl_mu);
}

static void admit_queued(void) {
    pthread_mutex_lock(&xl_mu);
    xl_job *q = xl_queue;
    xl_queue = NULL;
    pthread_mutex_unlock(&xl_mu);
    while (q != NULL) {
        xl_job *next = q->next;       /* read first: a finished job's frame is gone */
        curl_easy_setopt(q->h, CURLOPT_PRIVATE, (void *)q);
        if (curl_multi_add_handle(xl_multi, q->h) != CURLM_OK) finish(q, CURLE_FAILED_INIT);
        q = next;
    }
}

static void collect_finished(void) {
    int left = 0;
    for (CURLMsg *m; (m = curl_multi_info_read(xl_multi, &left)) != NULL;) {
        if (m->msg != CURLMSG_DONE) continue;
        CURL *h = m->easy_handle;
        CURLcode rc = m->data.result;
        char *priv = NULL;
        curl_easy_getinfo(h, CURLINFO_PRIVATE, &priv);
        curl_multi_remove_handle(xl_multi, h);
        if (priv != NULL) finish((xl_job *)(void *)priv, rc);
    }
}

static void *loop_main(void *arg) {
    (void)arg;
    for (;;) {
        int running = 0;
        admit_queued();
        (void)curl_multi_perform(xl_multi, &running);
        collect_finished();
        (void)curl_multi_poll(xl_multi, NULL, 0, running > 0 ? XL_POLL_MS : XL_IDLE_POLL_MS, NULL);
    }
    return NULL;
}

static void start_loop(void) {
    CURLM *m = curl_multi_init();
    if (m == NULL) return;
    curl_multi_setopt(m, CURLMOPT_PIPELINING, (long)CURLPIPE_MULTIPLEX);
    curl_multi_setopt(m, CURLMOPT_MAXCONNECTS, XL_MAX_IDLE_CONNS);
    xl_multi = m;
    /* The window's signals are not this thread's. */
    sigset_t all, old;
    sigfillset(&all);
    pthread_sigmask(SIG_SETMASK, &all, &old);
    pthread_t th;
    if (pthread_create(&th, NULL, loop_main, NULL) == 0) {
        pthread_detach(th);
    } else {
        xl_multi = NULL;
        curl_multi_cleanup(m);
    }
    pthread_sigmask(SIG_SETMASK, &old, NULL);
}

CURLcode xl_run(CURL *h) {
    if (h == NULL) return CURLE_BAD_FUNCTION_ARGUMENT;
    pthread_once(&xl_once, start_loop);
    curl_easy_setopt(h, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(h, CURLOPT_SSL_SESSIONID_CACHE, 0L);
    if (xl_multi == NULL) return curl_easy_perform(h);
    curl_easy_setopt(h, CURLOPT_PIPEWAIT, 1L);
    xl_job j = { .h = h, .rc = CURLE_FAILED_INIT };
    pthread_mutex_lock(&xl_mu);
    xl_job **tail = &xl_queue;
    while (*tail != NULL) tail = &(*tail)->next;
    *tail = &j;
    curl_multi_wakeup(xl_multi);
    while (!j.done) pthread_cond_wait(&xl_done, &xl_mu);
    pthread_mutex_unlock(&xl_mu);
    return j.rc;
}
