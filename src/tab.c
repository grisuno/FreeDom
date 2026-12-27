/*
 * tab — the tab: a confined renderer worker and the parent that drives it
 * (include/tab.h, spec/tab.md). This unit holds the wire helpers both sides share,
 * the worker entry dispatch and the parent's spawn/lifeline/configuration API. The
 * other tab_* units split from it share src/tab_internal.h.
 */

#define _GNU_SOURCE

#include "file_grant.h"
#include "tab_internal.h"
#include "gpu_proc.h"

/* --- worker entry dispatch (the re-exec'd image lands here from main) --- */

/* Parses one strictly-decimal, non-negative, sanely-bounded fd. Fail-closed. */
static int parse_worker_fd(const char *s, int *out) {
    if (s == NULL || *s == '\0') return 0;
    long v = 0;
    for (const char *p = s; *p != '\0'; ++p) {
        if (*p < '0' || *p > '9') return 0;
        v = v * 10 + (*p - '0');
        if (v > 1048576) return 0; /* far above any real fd; reject as garbage */
    }
    *out = (int)v;
    return 1;
}

int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd) {
    if (argc < 4 || argv == NULL || rfd == NULL || wfd == NULL) return 0;
    if (argv[1] == NULL || strcmp(argv[1], "--tab-worker") != 0) return 0;
    int a = -1, b = -1;
    if (!parse_worker_fd(argv[2], &a) || !parse_worker_fd(argv[3], &b)) return 0;
    *rfd = a;
    *wfd = b;
    return 1;
}

void tab_worker_dispatch(int argc, char **argv) {
    int rfd = -1, wfd = -1;
    if (!tab_parse_worker_args(argc, (const char *const *)argv, &rfd, &wfd))
        return; /* not a worker invocation: the caller's main() proceeds normally */
    tab_worker_run(rfd, wfd); /* confines, serves the request loop */
    _exit(0);                 /* never returns to main(): no atexit/LSan under seccomp */
}

/* A write to a dead child must not kill the parent with SIGPIPE. Idempotent;
 * no module-level mutable state of our own (the disposition is process-wide). */
void ignore_sigpipe(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = SIG_IGN;
    sigaction(SIGPIPE, &sa, NULL);
}

void tab_refresh_alive(tab *t) {
    if (t == NULL || t->reaped || t->pid <= 0) return;
    int st;
    pid_t r = waitpid(t->pid, &st, WNOHANG);
    if (r == t->pid) {
        if (getenv("FREEDOM_DEBUG_WORKER") != NULL) {
            if (WIFSIGNALED(st))
                fprintf(stderr, "[worker] killed by signal %d\n", WTERMSIG(st));
            else if (WIFEXITED(st))
                fprintf(stderr, "[worker] exited %d\n", WEXITSTATUS(st));
        }
        t->alive = 0; t->reaped = 1;
    }
    else if (r < 0 && errno == ECHILD) { t->alive = 0; t->reaped = 1; }
    /* r == 0: still running, liveness unchanged. */
}

/* Reads the console section written by write_console into out (a zero-initialised
 * fb_buffer). Bounds the entry count and each length against amplification from a
 * hostile child, mirroring the buffer's own caps. */
int read_console(int fd, fb_buffer *out) {
    int32_t n = 0;
    if (tab_read_full(fd, &n, sizeof n) != 0) return -1;
    if (n < 0 || (size_t)n > FB_MAX_ENTRIES) return -1;
    for (int32_t i = 0; i < n; ++i) {
        int32_t level = 0, line = 0, col = 0;
        size_t  flen = 0, elen = 0;
        if (tab_read_full(fd, &level, sizeof level) != 0
         || tab_read_full(fd, &line, sizeof line) != 0
         || tab_read_full(fd, &col, sizeof col) != 0
         || tab_read_full(fd, &flen, sizeof flen) != 0) return -1;
        if (flen > FB_MAX_FILE_BYTES) return -1;
        if (flen == (size_t)-1) return -1;
        char *file = NULL;
        if (flen != 0) {
            file = (char *)malloc(flen + 1);
            if (file == NULL) return -1;
            if (tab_read_full(fd, file, flen) != 0) { free(file); return -1; }
            file[flen] = '\0';
        }
        if (tab_read_full(fd, &elen, sizeof elen) != 0) { free(file); return -1; }
        if (elen > FB_MAX_ENTRY_BYTES) { free(file); return -1; }
        char *txt = NULL;
        if (elen != 0) {
            txt = (char *)malloc(elen);
            if (txt == NULL) { free(file); return -1; }
            if (tab_read_full(fd, txt, elen) != 0) { free(txt); free(file); return -1; }
        }
        (void)fb_buffer_push_loc(out, level, (txt != NULL) ? txt : "", elen,
                                 file, line, col);
        free(txt);
        free(file);
    }
    return 0;
}

/* Writes the opcode of an operation answered with a view, after OP_LAZY while the last
 * view-carrying reply reached its caller: the worker may then omit an unchanged view. */
int write_op(tab *t, uint8_t op) {
    uint8_t b[2] = { OP_LAZY, op };
    t->lazy_asked = (t->lazy_ticks && t->lazy_ok);
    return tab_write_full(t->req_fd, t->lazy_asked ? b : b + 1, t->lazy_asked ? 2 : 1);
}

/* Sends [op][len][payload]; classifies a transport failure as dead vs io. */
tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len) {
    if (tab_write_full(t->req_fd, &op, 1) != 0
     || tab_write_full(t->req_fd, &len, sizeof len) != 0
     || (len != 0 && tab_write_full(t->req_fd, payload, len) != 0)) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }
    return TAB_OK;
}

tab_status io_failure(tab *t) {
    tab_refresh_alive(t);
    return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
}

/* The lifeline (spec/tab.md, tanda 117): a pipe whose only write end is this process's, so the
 * kernel closes it when the process dies, however it dies. */
static pthread_mutex_t g_life_mu = PTHREAD_MUTEX_INITIALIZER;
static int g_life_r = -1, g_life_w = -1, g_life_atfork;
/* A child that forked without exec (the media decoder) must not keep the line alive. */
static void lifeline_forked(void) {
    if (g_life_w >= 0) close(g_life_w);
    g_life_w = -1;
}
static void lifeline_open(void) {
    pthread_mutex_lock(&g_life_mu);
    if (!g_life_atfork) g_life_atfork = (pthread_atfork(NULL, NULL, lifeline_forked) == 0);
    int p[2];
    if (g_life_w < 0 && pipe2(p, O_CLOEXEC) == 0) {
        if (g_life_r >= 0) close(g_life_r);
        g_life_r = p[0];
        g_life_w = p[1];             /* stays open for the process's life */
    }
    pthread_mutex_unlock(&g_life_mu);
}

/* Child, before exec: SIGKILL me when the lifeline's writer is gone. Reopened because O_ASYNC and
 * its owner belong to the open file DESCRIPTION, which every worker would otherwise share. */
static void lifeline_hold(void) {
    char path[32];
    int n = snprintf(path, sizeof path, "/proc/self/fd/%d", g_life_r);
    if (g_life_r < 0 || n < 0 || (size_t)n >= sizeof path) return;
    int fd = open(path, O_RDONLY | O_NONBLOCK);      /* not CLOEXEC: it must survive the exec */
    if (fd < 0) return;
    if (fcntl(fd, F_SETSIG, SIGKILL) != 0 || fcntl(fd, F_SETOWN, getpid()) != 0
        || fcntl(fd, F_SETFL, O_RDONLY | O_NONBLOCK | O_ASYNC) != 0) { close(fd); return; }
    struct pollfd pf = { fd, POLLIN, 0 };            /* the parent died before it was armed */
    if (poll(&pf, 1, 0) > 0 && (pf.revents & POLLHUP)) _exit(0);
}

/* Child half of the fork: re-exec a fresh worker image so it inherits NONE of the
 * parent's address space (no other tabs' content from tab_slots[], fresh ASLR) and
 * none of its descriptors except the two pipe ends. Never returns on success. */
static void exec_worker_child(int rfd, int wfd) {
    /* Mark every descriptor >= 3 close-on-exec, then clear it on just the two pipe
     * ends the worker keeps: the re-exec'd image sees no Wayland socket, no fetch
     * pipe, no other parent fd. (stdio 0..2 stay open for diagnostics.) */
    close_range(3, ~0U, CLOSE_RANGE_CLOEXEC);
    int rf = fcntl(rfd, F_GETFD); if (rf >= 0) fcntl(rfd, F_SETFD, rf & ~FD_CLOEXEC);
    int wf = fcntl(wfd, F_GETFD); if (wf >= 0) fcntl(wfd, F_SETFD, wf & ~FD_CLOEXEC);

    lifeline_hold();

    char rbuf[16], wbuf[16];
    int rn = snprintf(rbuf, sizeof rbuf, "%d", rfd);
    int wn = snprintf(wbuf, sizeof wbuf, "%d", wfd);
    if (rn < 0 || (size_t)rn >= sizeof rbuf) rbuf[0] = '\0';
    if (wn < 0 || (size_t)wn >= sizeof wbuf) wbuf[0] = '\0';
    char *const av[] = { (char *)"freedom", (char *)"--tab-worker", rbuf, wbuf, NULL };
    execv("/proc/self/exe", av);
    /* exec failed: the caller _exit()s without a handshake, so the parent's read
     * sees EOF and returns TAB_ERR_CONFINE (fail closed). */
}

static pthread_mutex_t g_spare_mu = PTHREAD_MUTEX_INITIALIZER;
static tab_spawned g_spare;
static int g_have_spare;

/* Forks and execs one confined worker WITHOUT waiting for its handshake. The parent's pipe ends
 * are close-on-exec so no other child inherits a way to talk to (or keep alive) this worker. */
static tab_status spawn_worker(tab_spawned *sp) {
    int req[2], resp[2];
    if (os_is_helper_image()) return TAB_ERR_SPAWN;
    if (pipe2(req, O_CLOEXEC) != 0) return TAB_ERR_SPAWN;
    if (pipe2(resp, O_CLOEXEC) != 0) {
        close(req[0]); close(req[1]);
        return TAB_ERR_SPAWN;
    }

    ignore_sigpipe();
    lifeline_open();

    pid_t pid = fork();
    if (pid < 0) {
        close(req[0]); close(req[1]); close(resp[0]); close(resp[1]);
        return TAB_ERR_SPAWN;
    }
    if (pid == 0) {
        close(req[1]); close(resp[0]);
        exec_worker_child(req[0], resp[1]);
        _exit(127); /* exec failed -> fail closed (no handshake -> TAB_ERR_CONFINE) */
    }

    /* Parent: keep the request-write and response-read ends only. */
    close(req[0]);
    close(resp[1]);
    sp->req_w = req[1];
    sp->resp_r = resp[0];
    sp->pid = pid;
    return TAB_OK;
}

static void reap_spawned(const tab_spawned *sp, int kill_it) {
    close(sp->req_w);
    close(sp->resp_r);
    if (kill_it) kill(sp->pid, SIGKILL);
    int st;
    while (waitpid(sp->pid, &st, 0) < 0 && errno == EINTR) { /* retry */ }
}

/* Confirms the child confined itself before trusting it with content, then wraps it. */
static tab_status adopt_worker(const tab_spawned *sp, tab **out) {
    uint8_t hs = 0;
    if (tab_read_full(sp->resp_r, &hs, 1) != 0 || hs != TAB_READY) {
        reap_spawned(sp, 0);
        return TAB_ERR_CONFINE;
    }

    tab *t = (tab *)calloc(1, sizeof *t);
    if (t == NULL) {
        reap_spawned(sp, 1);
        return TAB_ERR_OOM;
    }
    t->pid = sp->pid;
    t->req_fd = sp->req_w;
    t->resp_fd = sp->resp_r;
    t->alive = 1;
    t->reaped = 0;
    t->job_efd = -1;
    *out = t;
    return TAB_OK;
}

void tab_prewarm(void) {
    pthread_mutex_lock(&g_spare_mu);
    if (!g_have_spare && spawn_worker(&g_spare) == TAB_OK) g_have_spare = 1;
    pthread_mutex_unlock(&g_spare_mu);
}

int tab_prewarmed(void) {
    pthread_mutex_lock(&g_spare_mu);
    int r = g_have_spare;
    pthread_mutex_unlock(&g_spare_mu);
    return r;
}

int tab_prewarmed_pid(void) {
    pthread_mutex_lock(&g_spare_mu);
    int r = g_have_spare ? (int)g_spare.pid : 0;
    pthread_mutex_unlock(&g_spare_mu);
    return r;
}

void tab_shutdown_spare(void) {
    pthread_mutex_lock(&g_spare_mu);
    if (g_have_spare) {
        reap_spawned(&g_spare, 1);
        g_have_spare = 0;
    }
    pthread_mutex_unlock(&g_spare_mu);
}

tab_status tab_open(tab **out) {
    if (out == NULL) return TAB_ERR_NULL_ARG;
    *out = NULL;

    tab_spawned sp;
    int have = 0;
    pthread_mutex_lock(&g_spare_mu);
    if (g_have_spare) {
        sp = g_spare;
        g_have_spare = 0;
        have = 1;
    }
    pthread_mutex_unlock(&g_spare_mu);

    if (have) {
        if (adopt_worker(&sp, out) == TAB_OK) return TAB_OK;
        /* The spare died before it was used: fall through to a fresh worker. */
    }
    tab_status st = spawn_worker(&sp);
    if (st != TAB_OK) return st;
    return adopt_worker(&sp, out);
}

void tab_set_live_frames(tab *t, int on) { if (t != NULL) t->live_frames = on != 0; }

int tab_set_webgl(tab *t, int on, const char *exe) {
    if (t == NULL) return -1;
    if ((on != 0) == t->webgl && ((exe == NULL && t->gpu_exe == NULL)
                                  || (exe != NULL && t->gpu_exe != NULL && strcmp(exe, t->gpu_exe) == 0)))
        return 0;   /* unchanged: keep the running GPU process */
    char *e = NULL;
    if (exe != NULL) {
        size_t n = strlen(exe);
        if (n == (size_t)-1 || (e = (char *)malloc(n + 1)) == NULL) return -1;
        memcpy(e, exe, n + 1);
    }
    free(t->gpu_exe);
    t->gpu_exe = e;
    gpu_client_free(t->gpu);
    t->gpu = NULL;
    t->webgl = on != 0;
    return 0;
}

void tab_set_text(tab *t, tab_text_fn fn) {
    if (t != NULL) t->text = fn;
}

void tab_set_layout(tab *t, tab_layout_fn fn, void *ctx) {
    if (t == NULL) return;
    t->layout = fn;
    t->layout_ctx = ctx;
}

void tab_set_media_decoder(tab *t, tab_media_fn fn, tab_pcm_fn pcm) {
    if (t == NULL) return;
    t->media_dec = fn;
    t->pcm_dec = pcm;
}

void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *)) {
    if (t == NULL) { if (free_ctx != NULL) free_ctx(ctx); return; }
    if (t->mse_free != NULL) t->mse_free(t->mse_ctx);
    t->mse = fn;
    t->mse_ctx = ctx;
    t->mse_free = free_ctx;
}

void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx) {
    if (t == NULL) return;
    t->fetcher = fn;
    t->fetcher_ctx = ctx;
}

void tab_retire_batch(tab *t) {
    if (t->batch != NULL) {
        if (!t->batch_stable) sqb_reset(t->batch);   /* runs through t: join before free */
        sqb_free(t->batch);                          /* a stable one is abandoned, never waited */
        t->batch = NULL;
        t->batch_stable = 0;
    }
    if (t->async_fetcher_free != NULL) t->async_fetcher_free(t->async_fetcher_ctx);
    t->async_fetcher_free = NULL;
}

void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *)) {
    if (t == NULL) { if (free_ctx != NULL) free_ctx(ctx); return; }
    tab_retire_batch(t);
    t->async_fetcher = fn;
    t->async_fetcher_ctx = ctx;
    t->async_fetcher_free = free_ctx;
}

void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx) {
    if (t == NULL) return;
    t->css_sink = fn;
    t->css_sink_ctx = ctx;
}

void tab_set_op_net_budget_ms(tab *t, int ms) {
    if (t != NULL) t->op_budget_ms = ms > 0 ? ms : 0;
}

void tab_set_net_allowed(tab *t, int allowed) {
    if (t == NULL) return;
    t->net_allowed = allowed ? 1 : 0;
}

void tab_set_inline_handlers(tab *t, int on) {
    if (t != NULL) t->inline_handlers = on ? 1 : 0;
}

void tab_set_referrer_policy(tab *t, int header) {
    if (t != NULL) t->header_rpolicy = header;
}

void tab_set_standing(tab *t, int opaque, int apart) { if (t != NULL) { t->opaque = opaque; t->apart = apart; } }
int  tab_is_apart(const tab *t) { return t != NULL && t->apart; }
int  tab_is_opaque(const tab *t) { return t != NULL && t->opaque; }

int tab_referrer_policy(const tab *t) {
    return t != NULL ? t->page_rpolicy : RQM_RP_UNSET;
}

int tab_set_csp(tab *t, const char *list) {
    if (t == NULL || (list != NULL && strlen(list) > CSPM_LIST_MAX)) return -1;
    char *own = list != NULL ? strdup(list) : NULL;
    if (list != NULL && own == NULL) return -1;
    free(t->csp);
    t->csp = own;
    return 0;
}

const char *tab_csp(const tab *t) { return t == NULL ? NULL : t->page_csp != NULL ? t->page_csp : t->csp; }

void tab_set_lazy_ticks(tab *t, int on) {
    if (t == NULL) return;
    t->lazy_ticks = on ? 1 : 0;
}

void tab_page_keep_view(tab_page *prev, tab_page *next) {
    if (prev == NULL || next == NULL || !next->unchanged) return;
    free(next->title); free(next->text); pv_free(next->view);
    next->title = prev->title; next->title_len = prev->title_len;
    next->text  = prev->text;  next->text_len  = prev->text_len;
    next->view  = prev->view;
    prev->title = NULL; prev->title_len = 0;
    prev->text  = NULL; prev->text_len  = 0;
    prev->view  = NULL;
}

void tab_set_css_allowed(tab *t, int allowed) {
    if (t == NULL) return;
    t->css_allowed = allowed ? 1 : 0;
}

void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us) {
    if (count != NULL) *count = (t != NULL) ? t->subreq_n : 0;
    if (total_us != NULL) *total_us = (t != NULL) ? t->subreq_us : 0;
}

void tab_last_phases(const tab *t, uint64_t us[TAB_PH_N]) {
    for (int i = 0; us != NULL && i < TAB_PH_N; ++i) us[i] = (t != NULL) ? t->phase_us[i] : 0;
}

void tab_set_identity(tab *t, const char *serialized) {
    if (t == NULL) return;
    size_t n = (serialized != NULL) ? strlen(serialized) : 0;
    if (n >= sizeof t->identity) n = 0;               /* too long: no override, never truncated */
    if (n != 0) memcpy(t->identity, serialized, n);
    t->identity[n] = '\0';
}

void tab_set_has_opener(tab *t, int on) {
    if (t != NULL) t->has_opener = (on != 0);
}

void tab_set_frame_id(tab *t, int id) {
    if (t == NULL) return;
    t->frame_id = (id > 0 && id <= 15) ? id : 0;
}

void tab_set_frame_names(tab *t, const char *names) {
    if (t == NULL) return;
    free(t->frame_names);
    t->frame_names = (names != NULL && strlen(names) <= TAB_MAX_FRAME_NAMES) ? strdup(names) : NULL;
}

void tab_set_viewport_w(tab *t, int px) {
    if (t == NULL) return;
    t->viewport_w = (px > 0) ? px : 0;   /* 0 => the worker uses the normalized default */
}

void tab_set_viewport(tab *t, int w, int h) {
    tab_set_viewport_w(t, PV_VIEWPORT(w, h));
}

void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len) {
    if (t == NULL) return;
    free(t->ext_in);
    t->ext_in = NULL;
    t->ext_in_len = 0;
    if (bundle == NULL || len == 0 || len > WX_MAX_BUNDLE) return;
    if ((t->ext_in = (uint8_t *)malloc(len)) == NULL) return;
    memcpy(t->ext_in, bundle, len);
    t->ext_in_len = len;
}

void tab_set_cookie_jar(tab *t, tab_cookie_fn fn, const char *top) {
    if (t == NULL) return;
    free(t->cookie_top);
    t->cookie_top = top != NULL ? strdup(top) : NULL;
    t->cookie = top == NULL || t->cookie_top != NULL ? fn : NULL;     /* never another site's jar */
}

int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method) {
    if (method == NULL || method[0] == '\0') return 0; /* malformed: fail closed */
    if (net_allowed) return 1;
    if (css_allowed && strcmp(method, "GET") == 0) return 1;
    return 0;
}

/* The sanitized request headers of the subrequest the fetcher is serving right now. Thread-local
 * and set only around the fetcher call in tab_serve_subreq (the same thread), so it is the
 * in-flight request's context, not shared state. */
static _Thread_local const char *g_inflight_headers = NULL;
static _Thread_local char *g_inflight_resp = NULL;   /* response headers the fetcher reported */
static _Thread_local int g_inflight_active = 0;

void tab_report_response_headers(const char *lines) {
    if (!g_inflight_active || lines == NULL) return;
    size_t n = strlen(lines);
    if (n > SF_RESPONSE_HEADERS_MAX) n = SF_RESPONSE_HEADERS_MAX;
    char *copy = (char *)malloc(n + 1);
    if (copy == NULL) return;
    memcpy(copy, lines, n);
    copy[n] = '\0';
    free(g_inflight_resp);
    g_inflight_resp = copy;
}

void tab_watch_response_headers(void) {
    free(g_inflight_resp);
    g_inflight_resp = NULL;
    g_inflight_active = 1;
}

char *tab_take_response_headers(void) {
    char *h = g_inflight_resp;
    g_inflight_resp = NULL;
    g_inflight_active = 0;
    return h;
}

static _Thread_local char *g_final_url = NULL;

void tab_report_final_url(const char *url) {
    free(g_final_url);
    g_final_url = (url != NULL) ? strdup(url) : NULL;
}

char *tab_take_final_url(void) {
    char *u = g_final_url;
    g_final_url = NULL;
    return u;
}

const char *tab_inflight_request_headers(void) {
    return (g_inflight_headers != NULL && g_inflight_headers[0] != '\0') ? g_inflight_headers : NULL;
}

/* Writes one reply [status:int32][body_len][body][ctype_len][ctype][hdr_len][hdrs][ms:int32] on req_fd
 * (the worker reads it from child_read_reply). A failed request is the all-zero reply. */
int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,
                           const char *rctype, const char *rhdrs, int ms) {
    if (!ok) { status = 0; rlen = 0; }                       /* refused/failed: fail-closed */
    if (rlen > TAB_MAX_SUBRESOURCE) { rlen = 0; status = 0; } /* defensive cap */
    size_t clen = (ok && rctype != NULL) ? strlen(rctype) : 0;
    if (clen > 256) clen = 256;
    int32_t st32 = (int32_t)status;
    int wok = (tab_write_full(t->req_fd, &st32, sizeof st32) == 0
            && tab_write_full(t->req_fd, &rlen, sizeof rlen) == 0
            && (rlen == 0 || tab_write_full(t->req_fd, rbody, rlen) == 0)
            && tab_write_full(t->req_fd, &clen, sizeof clen) == 0
            && (clen == 0 || tab_write_full(t->req_fd, rctype, clen) == 0));
    size_t xlen = (ok && rhdrs != NULL) ? strlen(rhdrs) : 0;
    if (xlen > SF_RESPONSE_HEADERS_MAX) xlen = 0;
    int32_t ms32 = (int32_t)(ms < 0 ? 0 : ms);
    return (wok && tab_write_full(t->req_fd, &xlen, sizeof xlen) == 0
               && (xlen == 0 || tab_write_full(t->req_fd, rhdrs, xlen) == 0)
               && tab_write_full(t->req_fd, &ms32, sizeof ms32) == 0) ? 0 : -1;
}

/* The one place a subrequest reaches the fetcher, on the calling thread: the sanitized request
 * headers are published (thread-local) for the call and the response headers the fetcher reports
 * are captured into *out_hdrs (malloc'd). The worker is untrusted: its header block is re-filtered
 * here. Returns 1 when the fetch succeeded. */
int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url,
                          const char *body, size_t blen, const char *rawh, int *status,
                          char **rbody, size_t *rlen, char **rctype, char **out_hdrs) {
    char hdrs[RP_HDR_MAX_BYTES + 1];
    hdrs[0] = '\0';
    if (rawh != NULL && strlen(rawh) <= RP_HDR_MAX_BYTES)
        (void)rp_sanitize_request_headers(rawh, hdrs, sizeof hdrs);
    g_inflight_headers = hdrs;
    free(g_inflight_resp);
    g_inflight_resp = NULL;
    g_inflight_active = 1;
    rqm_ask outer = rqm_set_ask(ask);
    int ok = (fn != NULL && url != NULL && url[0] != '\0'
              && fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);
    (void)rqm_set_ask(outer);
    g_inflight_headers = NULL;
    g_inflight_active = 0;
    *out_hdrs = g_inflight_resp;      /* ownership moves to the caller */
    g_inflight_resp = NULL;
    return ok;
}

int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen,
                         const char *rawh, int *status, char **rbody, size_t *rlen,
                         char **rctype, char **out_hdrs) {
    return tab_fetch_with(t->fetcher, t->fetcher_ctx, ask, method, url, body, blen, rawh,
                          status, rbody, rlen, rctype, out_hdrs);
}

/* Reads the fields of one subrequest frame. */
int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,
                                  char **rawh, size_t *hlen) {
    size_t mlen = 0, ulen = 0;
    *method = *url = *body = *rawh = NULL;
    if (read_field(t->resp_fd, method, &mlen) != 0) return -1;
    if (read_field(t->resp_fd, url, &ulen) != 0) { free(*method); return -1; }
    if (read_field_max(t->resp_fd, body, blen, TAB_MAX_UPLOAD) != 0) { free(*method); free(*url); return -1; }
    if (read_field(t->resp_fd, rawh, hlen) != 0) { free(*method); free(*url); free(*body); return -1; }
    return 0;
}

int64_t tab_op_budget_us(const tab *t) {
    return (int64_t)(t->op_budget_ms > 0 ? t->op_budget_ms : FC_TAB_OP_NET_BUDGET_MS) * 1000;
}

static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,
                                size_t rlen, const char *rctype) {
    /* Served-stylesheet observer (spec/webfont.md b3b): only 2xx CSS bodies, only while a sink is
     * installed; the sink copies what it keeps. The worker protocol is untouched. */
    if (ok && status >= 200 && status < 300 && rlen > 0 && rbody != NULL
        && t->css_sink != NULL && !t->in_async && ctype_is_css(rctype))
        t->css_sink(t->css_sink_ctx, url, rbody, rlen, rctype);
}

/* Handles one TAG_SUBREQ frame on the response pipe: reads the worker's subresource
 * request, gates it on the grants the PARENT decided for this load (Zero Trust: a
 * compromised worker forging frames gets a refusal, never a fetch -- net grants any
 * method, css-only grants exactly GET), then runs the policy-checked fetcher (or
 * refuses), and writes the reply. A refused frame is still consumed and answered (status 0),
 * so the protocol never desyncs. Returns 0 on success, -1 on a pipe/protocol error (caller
 * aborts the load). Bytes are capped (anti-amplification). */
int tab_serve_subreq(tab *t, int net_granted, int css_granted) {
    size_t blen = 0, hlen = 0;
    char *method, *url, *body, *rawh;
    if (tab_read_subreq_fields(t, &method, &url, &body, &blen, &rawh, &hlen) != 0) return -1;

    int status = 0; char *rbody = NULL; size_t rlen = 0; char *rctype = NULL, *rhdrs = NULL;
    int ok = 0;
    /* After the load the fetch blocks the GUI thread: once an operation has spent its network
     * budget, its remaining requests are refused (answered, so the protocol stays in step). */
    int over = t->in_op && t->op_net_us >= tab_op_budget_us(t);
    struct timespec f0, f1;
    clock_gettime(CLOCK_MONOTONIC, &f0);
    if (strncmp(url, FG_SCHEME, sizeof FG_SCHEME - 1) == 0) {      /* a file the user picked: no request */
        ok = net_granted && fg_read(t->files, url, &rbody, &rlen) == 0;
        status = ok ? 200 : 0;
    } else if (!over && tab_subreq_permitted(net_granted, css_granted, method)) {
        rqm_ask ask = { .initiator = t->page_url, .rpolicy = t->page_rpolicy, .csp = tab_csp(t), .opaque = t->opaque, .apart = t->apart };
        const char *lines = rqm_take_ask(hlen <= RP_HDR_MAX_BYTES ? rawh : NULL, &ask);
        ok = tab_fetch_one(t, ask, method, url, body, blen, lines,
                           &status, &rbody, &rlen, &rctype, &rhdrs);
    }
    clock_gettime(CLOCK_MONOTONIC, &f1);
    if (t->in_op) t->op_net_us += (int64_t)(f1.tv_sec - f0.tv_sec) * 1000000
                                + (f1.tv_nsec - f0.tv_nsec) / 1000;
    tab_note_css_served(t, ok, status, url, rbody, rlen, rctype);
    int wr = tab_write_reply(t, ok, status, rbody, rlen, rctype, rhdrs,
                             (int)((f1.tv_sec - f0.tv_sec) * 1000L + (f1.tv_nsec - f0.tv_nsec) / 1000000L));
    free(method); free(url); free(body); free(rawh); free(rbody); free(rctype); free(rhdrs);
    return wr;
}

void tab_net_fn_free(void *p) {
    tab_net_fn *nf = (tab_net_fn *)p;
    if (nf == NULL) return;
    if (nf->free_ctx != NULL) nf->free_ctx(nf->ctx);
    free(nf);
}

int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,
                          sqb_res *out) {
    out->ok = ok; out->status = status;
    out->body = rbody; out->body_len = rlen; out->ctype = rctype; out->resp_headers = rhdrs;
    if (!ok) { free(rbody); free(rctype); free(rhdrs); memset(out, 0, sizeof *out); }
    return ok ? 0 : -1;
}
