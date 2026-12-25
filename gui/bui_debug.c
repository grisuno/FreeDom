/*
 * bui_debug — the debugger's window side (spec/debugger.md): the breakpoints, and the meeting point between
 * the thread that waits for a stopped script and the window, which never waits for either.
 */

#define _GNU_SOURCE

#include "bui_shared.h"
#include "dbg_core.h"

#define DEBUG_LOOK_MS 100       /* how often a stopped script checks that its page is still wanted */

/* Lives until the process ends: a thread closing a tab may still hold it after the window is gone. */
struct debug_hub {
    pthread_t       window;     /* the thread that may not wait */
    pthread_mutex_t mu;
    pthread_cond_t  cv;
    int             efd;        /* something changed: debug_wake */
    /* Under mu. */
    int             on;
    int             stopped;    /* a thread is in, or coming back to, on_stop */
    int             waiting;    /* ...in */
    const tab      *who;        /* the page on screen: no other stops */
    char           *fresh;      /* what it shows, until the window takes it */
    char           *cmd;        /* what the user answered, until the thread takes it */
    /* The window's own. */
    char           *shown;      /* NULL = nothing is stopped */
    dbg_breaks      breaks;
    int             asked;      /* the user debugs: on, while Freebug is open */
    int             resend;     /* the live worker does not have them yet */
};

static void hub_signal(debug_hub *h) {
    uint64_t one = 1;
    if (write(h->efd, &one, sizeof one) < 0) return;      /* already signalled */
}

/* tab_pause_fn. */
static char *on_stop(void *ctx, tab *t, const char *state, size_t n) {
    debug_hub *h = (debug_hub *)ctx;
    if (pthread_equal(pthread_self(), h->window)) return NULL;
    char *copy = strndup(state, n), *cmd = NULL;
    pthread_mutex_lock(&h->mu);
    if (copy == NULL || !h->on || h->who != t) {
        pthread_mutex_unlock(&h->mu);
        free(copy);
        return NULL;
    }
    h->stopped = 1;
    free(h->fresh);
    h->fresh = copy;
    hub_signal(h);
    h->waiting = 1;
    while (h->cmd == NULL && h->on && h->who == t && !tab_debug_must_go(t)) {
        struct timespec until;
        clock_gettime(CLOCK_REALTIME, &until);
        until.tv_nsec += DEBUG_LOOK_MS * 1000000L;
        if (until.tv_nsec >= 1000000000L) { until.tv_nsec -= 1000000000L; ++until.tv_sec; }
        (void)pthread_cond_timedwait(&h->cv, &h->mu, &until);
    }
    h->waiting = 0;
    cmd = h->cmd;
    h->cmd = NULL;
    /* After an answer that leaves it stopped, it is back at once with more to show. */
    if (cmd == NULL || (cmd[0] != DBG_CMD_EVAL && cmd[0] != DBG_CMD_BREAKS)) {
        h->stopped = 0;
        free(h->fresh);
        h->fresh = NULL;
        hub_signal(h);
    }
    pthread_mutex_unlock(&h->mu);
    return cmd;
}

/* tab_poke_fn. */
static void on_poke(void *ctx) {
    debug_hub *h = (debug_hub *)ctx;
    pthread_mutex_lock(&h->mu);
    pthread_cond_broadcast(&h->cv);
    pthread_mutex_unlock(&h->mu);
}

/* Under mu: whoever is stopped looks again; one that had an answer to run may never be back. */
static void hub_recheck(debug_hub *h) {
    if (h->stopped && !h->waiting) { h->stopped = 0; hub_signal(h); }
    pthread_cond_broadcast(&h->cv);
}

static debug_hub *hub_get(browser_window *w) {
    if (w->debug != NULL) return w->debug;
    debug_hub *h = (debug_hub *)calloc(1, sizeof *h);
    if (h == NULL) return NULL;
    h->efd = eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC);
    if (h->efd < 0) { free(h); return NULL; }
    h->window = pthread_self();
    (void)pthread_mutex_init(&h->mu, NULL);
    (void)pthread_cond_init(&h->cv, NULL);
    return w->debug = h;
}

static void answer(debug_hub *h, char *cmd) {
    pthread_mutex_lock(&h->mu);
    if (h->stopped && h->cmd == NULL) { h->cmd = cmd; cmd = NULL; }
    pthread_cond_broadcast(&h->cv);
    pthread_mutex_unlock(&h->mu);
    free(cmd);
}

int debug_fd(const browser_window *w) { return w->debug != NULL ? w->debug->efd : -1; }
int debug_is_on(const browser_window *w) { return w->debug != NULL && w->debug->on; }

const char *debug_stopped(const browser_window *w) {
    return w->debug != NULL ? w->debug->shown : NULL;
}

void debug_wake(browser_window *w) {
    debug_hub *h = w->debug;
    uint64_t v;
    while (read(h->efd, &v, sizeof v) > 0) { /* empty it */ }
    pthread_mutex_lock(&h->mu);
    char *fresh = h->fresh;
    int stopped = h->stopped;
    h->fresh = NULL;
    pthread_mutex_unlock(&h->mu);
    int was = h->shown != NULL;
    if (fresh != NULL || !stopped) {
        free(h->shown);
        h->shown = fresh;
    }
    if (!was && h->shown == NULL) return;
    freebug_debug_changed(w, was);
    redraw(w);
}

void debug_reload(browser_window *w) {
    debug_hub *h = hub_get(w);
    if (h == NULL) return;
    h->asked = 1;
    debug_watch(w, 1);
    load_current(w);
}

void debug_watch(browser_window *w, int open) {
    debug_hub *h = w->debug;
    if (h == NULL) return;
    pthread_mutex_lock(&h->mu);
    h->on = open && h->asked;
    hub_recheck(h);
    pthread_mutex_unlock(&h->mu);
}

/* The list as text, NULL on OOM. */
static char *breaks_text(const debug_hub *h, size_t *n) {
    char *text = (char *)malloc(DBG_TEXT_MAX + 1);
    *n = text != NULL ? dbg_breaks_write(&h->breaks, text, DBG_TEXT_MAX + 1) : (size_t)-1;
    if (*n != (size_t)-1) return text;
    free(text);
    return NULL;
}

void debug_on_screen(browser_window *w, const tab *t) {
    if (w->debug == NULL) return;
    pthread_mutex_lock(&w->debug->mu);
    if (w->debug->who != t) {
        w->debug->who = t;
        hub_recheck(w->debug);
    }
    pthread_mutex_unlock(&w->debug->mu);
}

void debug_arm(browser_window *w, tab *t) {
    if (!debug_is_on(w)) return;
    debug_on_screen(w, t);
    tab_set_debugger(t, on_stop, on_poke, w->debug);
    size_t n = 0;
    char *text = breaks_text(w->debug, &n);
    if (text != NULL) (void)tab_set_breaks(t, text, n);
    free(text);
}

void debug_answer(browser_window *w, int cmd, const char *text, size_t n) {
    if (w->debug == NULL || n > DBG_CMD_MAX - 1) return;
    char *c = (char *)malloc(n + 2);
    if (c == NULL) return;
    c[0] = (char)cmd;
    if (n > 0) memcpy(c + 1, text, n);
    c[n + 1] = '\0';
    answer(w->debug, c);
}

int debug_has_break(const browser_window *w, const char *file, size_t flen, int line) {
    return w->debug != NULL && dbg_breaks_has(&w->debug->breaks, file, flen, line);
}

int debug_toggle_break(browser_window *w, const char *file, size_t flen, int line) {
    debug_hub *h = w->debug;
    if (h == NULL || dbg_breaks_toggle(&h->breaks, file, flen, line) < 0) return -1;
    h->resend = 1;
    debug_idle(w);
    return 0;
}

void debug_idle(browser_window *w) {
    debug_hub *h = w->debug;
    if (h == NULL || !h->resend) return;
    size_t n = 0;
    char *text = breaks_text(h, &n);
    if (text == NULL) return;
    if (h->shown != NULL) {
        debug_answer(w, DBG_CMD_BREAKS, text, n);
        h->resend = 0;
    } else if (!w->loading && w->live.tab_worker != NULL) {
        h->resend = tab_set_breaks(w->live.tab_worker, text, n) == TAB_ERR_BUSY;
    }
    free(text);
}

int debug_key(browser_window *w, xkb_keysym_t sym, int shift) {
    if (debug_stopped(w) == NULL) return 0;
    int cmd = sym == XKB_KEY_F8 ? DBG_CMD_RUN : sym == XKB_KEY_F10 ? DBG_CMD_OVER
            : sym == XKB_KEY_F11 ? (shift ? DBG_CMD_OUT : DBG_CMD_INTO) : 0;
    if (cmd == 0) return 0;
    debug_answer(w, cmd, NULL, 0);
    return 1;
}
