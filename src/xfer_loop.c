/*
 * xfer_loop -- see include/xfer_loop.h and spec/xfer_loop.md.
 */
#define _GNU_SOURCE

#include "xfer_loop.h"

#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/eventfd.h>
#include <time.h>
#include <unistd.h>

#define XL_MAX_IDLE_CONNS 32L    /* connections one site keeps across requests */
#define XL_IDLE_SITES     12u    /* sites with no request running that keep their connections */
#define XL_IDLE_MS        120000 /* and for how long */
#define XL_POLL_MS        1000   /* progress/cancel callbacks run at least this often */
#define XL_IDLE_POLL_MS   60000  /* nothing to do: a new job wakes the poll */

/* A transfer waiting for its result; lives on its caller's stack. */
typedef struct xl_job {
    CURL          *h;
    const char    *site;
    CURLcode       rc;
    int            done;
    struct xl_job *next;
} xl_job;

static pthread_once_t  xl_once = PTHREAD_ONCE_INIT;
static pthread_mutex_t xl_mu = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  xl_done = PTHREAD_COND_INITIALIZER;
static xl_job         *xl_queue;      /* under xl_mu */
static int             xl_wake = -1;  /* eventfd; -1: there is no network thread */

static atomic_int      xl_drop;       /* xl_forget was called */

/* The connections of one site. The list is the network thread's. */
typedef struct xl_site {
    char           *name;
    CURLM          *m;
    size_t          jobs;
    int64_t         used_ms;
    struct xl_site *next;
} xl_site;
static xl_site *xl_sites;             /* the one used last goes first */

static int64_t now_ms(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (int64_t)t.tv_sec * 1000 + t.tv_nsec / 1000000;
}

/* The pool of a site, moved to the front; made when there is none. NULL on OOM. */
static xl_site *site_of(const char *name) {
    xl_site **p = &xl_sites, *s;
    while (*p != NULL && strcmp((*p)->name, name) != 0) p = &(*p)->next;
    if ((s = *p) != NULL) *p = s->next;
    else {
        s = (xl_site *)calloc(1, sizeof *s);
        if (s == NULL) return NULL;
        s->name = strdup(name);
        s->m = curl_multi_init();
        if (s->name == NULL || s->m == NULL) {
            if (s->m != NULL) curl_multi_cleanup(s->m);
            free(s->name);
            free(s);
            return NULL;
        }
        curl_multi_setopt(s->m, CURLMOPT_PIPELINING, (long)CURLPIPE_MULTIPLEX);
        curl_multi_setopt(s->m, CURLMOPT_MAXCONNECTS, XL_MAX_IDLE_CONNS);
    }
    s->used_ms = now_ms();
    s->next = xl_sites;
    xl_sites = s;
    return s;
}

/* Closes the connections of the sites left behind. */
static void drop_idle(void) {
    const int64_t now = now_ms();
    size_t idle = atomic_exchange(&xl_drop, 0) != 0 ? XL_IDLE_SITES : 0;
    for (xl_site **p = &xl_sites; *p != NULL;) {
        xl_site *s = *p;
        if (s->jobs != 0 || (++idle <= XL_IDLE_SITES && now - s->used_ms < XL_IDLE_MS)) { p = &s->next; continue; }
        *p = s->next;
        curl_multi_cleanup(s->m);
        free(s->name);
        free(s);
    }
}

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
        xl_site *s = site_of(q->site);
        if (s == NULL || curl_multi_add_handle(s->m, q->h) != CURLM_OK) finish(q, CURLE_FAILED_INIT);
        else ++s->jobs;
        q = next;
    }
}

static void collect_finished(xl_site *s) {
    int left = 0;
    for (CURLMsg *m; (m = curl_multi_info_read(s->m, &left)) != NULL;) {
        if (m->msg != CURLMSG_DONE) continue;
        CURL *h = m->easy_handle;
        CURLcode rc = m->data.result;
        char *priv = NULL;
        curl_easy_getinfo(h, CURLINFO_PRIVATE, &priv);
        curl_multi_remove_handle(s->m, h);
        --s->jobs;
        s->used_ms = now_ms();
        if (priv != NULL) finish((xl_job *)(void *)priv, rc);
    }
}

static struct pollfd *xl_fds;         /* the network thread's: [0] is xl_wake */
static size_t         xl_fds_cap;

static int fds_reserve(size_t n) {
    if (n <= xl_fds_cap) return 0;
    if (n > SIZE_MAX / 2 / sizeof *xl_fds) return -1;
    struct pollfd *g = (struct pollfd *)realloc(xl_fds, n * 2 * sizeof *g);
    if (g == NULL) return -1;
    xl_fds = g;
    xl_fds_cap = n * 2;
    return 0;
}

/* Sleeps until a connection of any site, a timer of libcurl's or a new job asks for work. */
static void wait_for_work(void) {
    size_t n = 1;
    long wait = XL_IDLE_POLL_MS;
    for (xl_site *s = xl_sites; s != NULL; s = s->next) {
        long t = -1;
        unsigned int want = 0, got = 0;
        curl_multi_timeout(s->m, &t);
        if (t < 0 || (s->jobs != 0 && t > XL_POLL_MS)) t = s->jobs != 0 ? XL_POLL_MS : XL_IDLE_POLL_MS;
        if (t < wait) wait = t;
        (void)curl_multi_waitfds(s->m, NULL, 0, &want);
        if (want == 0) continue;
        struct curl_waitfd *w = (struct curl_waitfd *)calloc(want, sizeof *w);
        if (w == NULL || fds_reserve(n + want) != 0
            || curl_multi_waitfds(s->m, w, want, &got) != CURLM_OK) { got = 0; if (wait > 10) wait = 10; }
        for (unsigned int i = 0; i < got && i < want; ++i) {
            short ev = 0;
            if (w[i].events & CURL_WAIT_POLLIN) ev |= POLLIN;
            if (w[i].events & CURL_WAIT_POLLPRI) ev |= POLLPRI;
            if (w[i].events & CURL_WAIT_POLLOUT) ev |= POLLOUT;
            xl_fds[n++] = (struct pollfd){ .fd = w[i].fd, .events = ev };
        }
        free(w);
    }
    xl_fds[0] = (struct pollfd){ .fd = xl_wake, .events = POLLIN };
    if (poll(xl_fds, (nfds_t)n, (int)wait) > 0 && (xl_fds[0].revents & POLLIN)) {
        uint64_t v;
        (void)!read(xl_wake, &v, sizeof v);
    }
}

static void *loop_main(void *arg) {
    (void)arg;
    for (;;) {
        admit_queued();
        for (xl_site *s = xl_sites; s != NULL; s = s->next) {
            int running = 0;
            (void)curl_multi_perform(s->m, &running);
            collect_finished(s);
        }
        drop_idle();
        wait_for_work();
    }
    return NULL;
}

static void start_loop(void) {
    if (fds_reserve(32) != 0 || (xl_wake = eventfd(0, EFD_CLOEXEC | EFD_NONBLOCK)) < 0) return;
    /* The window's signals are not this thread's. */
    sigset_t all, old;
    sigfillset(&all);
    pthread_sigmask(SIG_SETMASK, &all, &old);
    pthread_t th;
    if (pthread_create(&th, NULL, loop_main, NULL) == 0) {
        pthread_detach(th);
    } else {
        close(xl_wake);
        xl_wake = -1;
    }
    pthread_sigmask(SIG_SETMASK, &old, NULL);
}

CURLcode xl_run(CURL *h, const char *site) {
    if (h == NULL) return CURLE_BAD_FUNCTION_ARGUMENT;
    pthread_once(&xl_once, start_loop);
    curl_easy_setopt(h, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(h, CURLOPT_SSL_SESSIONID_CACHE, 0L);
    if (xl_wake < 0) return curl_easy_perform(h);
    curl_easy_setopt(h, CURLOPT_PIPEWAIT, 1L);
    xl_job j = { .h = h, .site = site != NULL ? site : "", .rc = CURLE_FAILED_INIT };
    const uint64_t one = 1;
    pthread_mutex_lock(&xl_mu);
    xl_job **tail = &xl_queue;
    while (*tail != NULL) tail = &(*tail)->next;
    *tail = &j;
    (void)!write(xl_wake, &one, sizeof one);
    while (!j.done) pthread_cond_wait(&xl_done, &xl_mu);
    pthread_mutex_unlock(&xl_mu);
    return j.rc;
}

void xl_forget(void) {
    const uint64_t one = 1;
    pthread_once(&xl_once, start_loop);
    atomic_store(&xl_drop, 1);
    if (xl_wake >= 0) (void)!write(xl_wake, &one, sizeof one);
}
