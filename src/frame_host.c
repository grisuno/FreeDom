#define _POSIX_C_SOURCE 200809L
/*
 * frame_host -- trusted-parent side of iframes (spec/frame_broker.md section 4).
 * Every frame is its own confined worker; this module only routes strings between them, after
 * frame_broker has decided the addressee and the origin match.
 */
#include "frame_host.h"
#include "csp.h"
#include "csp_match.h"
#include "webext_store.h"
#include "url.h"
#include "link_nav.h"
#include "request_policy.h"
#include "req_meta.h"
#include "video_scan.h"

#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "frame_broker.h"
#include "frame_policy.h"
#include "freebug.h"

/* One frame load: fetch + confined worker + its first load. Run inline (headless) or on its own
 * thread (fh_set_async); `done`/`orphan` are guarded by mu. An orphaned job (frame closed or host
 * freed while it ran) is freed by its own thread. */
typedef struct fh_job {
    pthread_mutex_t mu;
    pthread_t    th;
    int          threaded, done, orphan;
    tab_fetch_fn fetch;
    tab_media_fn media;
    tab_pcm_fn   pcm;
    tab_text_fn  text;
    tab_cookie_fn cookie;
    const wxs_store *wx;  /* the user's extensions (spec/webext.md); NULL = none */
    void        *fetch_ctx;
    int          id;
    char        *url;        /* asked for */
    char        *body;       /* urlencoded POST body, NULL = GET (owned) */
    char        *doc;        /* the document itself, an <iframe srcdoc>: nothing is fetched (owned) */
    char        *src;        /* a frame that navigates keeps the <iframe src> it is painted by */
    char        *final;      /* where the document came from; NULL = url */
    char         video[VSC_URL_MAX]; /* stream the document names, "" = none */
    char        *names;      /* frame_names() at open time (owned) */
    tab         *t;
    fh_layout_fn layout;     /* fh_set_layout */
    char        *name;       /* what the window calls this frame */
    void        *layout_ctx;
    fh_engine_open  engine_open;
    fh_engine_close engine_close;
    void        *engine;     /* its MediaSource engine until integrate() hands it to the slot */
    tab_page     pg;
    int          ok;
    unsigned     keeps;      /* FRP_*: what its sandbox leaves it (spec/frame_policy.md) */
    char         up[FBK_MAX_DEPTH + 1][FBK_ORIGIN_MAX]; /* the origins above it, up to the tab */
    size_t       nup;
    rqm_ask      ask;        /* the document that embeds it, and its policies (owned) */
    int          written;    /* it came from srcdoc */
    int          refused;    /* its own headers do not let this page embed it */
} fh_job;

typedef struct fh_slot {
    fh_job *job;         /* a background load in flight (async hosts only) */
    tab *t;
    char name[FBK_NAME_MAX];   /* window.name: the <iframe name> it was opened with */
    int  rp;             /* its element's referrerpolicy (rqm_rpolicy), 0 = none */
    int  names_stale;    /* the named windows it can reach changed since it was told */
    unsigned asked;      /* FRP_*: its <iframe sandbox> crossed with what its parent keeps */
    unsigned keeps;      /* asked crossed with the sandbox of its own document's policy */
    int  token;          /* the token the PARENT document's JS gave this <iframe> */
    int  next_timer_ms;  /* -1 when none */
    pv_view *view;       /* the frame document as its worker last built it (owned) */
    char    *url;        /* where its document came from, redirects followed (owned) */
    char     video[VSC_URL_MAX]; /* stream its markup names (spec/video_pick.md), "" = none */
    char    *src;        /* the URL the <iframe> asked for: the painter names the frame by it (owned) */
    int      is_doc;     /* its document came written in its <iframe srcdoc> (section 16) */
    char    *nav_url;    /* where the frame asked to go next, "url" already gated (owned, section 12) */
    char    *nav_body;   /* that navigation's POST body, NULL = GET */
    int      nav_quiet;  /* it goes without a Referer */
    int      navs;       /* navigations of this frame so far */
    uint32_t uid;        /* window uid from the owner's hook (0 = none), spec section 6 */
    size_t   con_seen;   /* worker transcript entries already copied to the host console (section 7) */
    int      owed_ms;    /* timer ms that passed while an async tick was in flight (section 8) */
    jg_table geom;       /* the painter's layout of this frame, waiting for delivery (section 9) */
    int      geom_pending;
    uint64_t geom_hash;  /* of the last table handed over; 0 = none yet */
    void    *engine;     /* its MediaSource engine, closed with the frame */
} fh_slot;

struct fh_host {
    fbk_table     tbl;
    fh_slot       slot[FBK_MAX_FRAMES];
    tab_fetch_fn  fetch;
    void         *fetch_ctx;
    tab_cookie_fn cookie;  /* the jar behind each frame's document.cookie (spec/cookie.md) */
    tab_text_fn   text;    /* canvas text (spec/canvas_text.md) */
    tab_media_fn  media;   /* video frames for drawImage(video) (spec/media_frames.md) */
    tab_pcm_fn    pcm;     /* decodeAudioData (spec/web_audio.md) */
    fh_layout_fn  layout;  /* what a loading frame's script measures (spec/js_geom.md) */
    void         *layout_ctx;
    const wxs_store *wx;   /* the user's extensions (spec/webext.md) */
    fh_engine_open  engine_open;   /* MediaSource per frame (spec/mse.md) */
    fh_engine_close engine_close;
    fh_top_msg_fn top_msg;
    void         *top_ctx;
    int           depth;
    int           async; /* fh_set_async: FRAME_OPEN loads on a background thread */
    unsigned      gen;   /* bumped whenever a frame's view changes: the painter's refresh cue */
    fh_uid_fn     uid_fn;  /* window hooks (spec/frame_broker.md section 6) */
    fh_win_fn     sink;
    void         *win_ctx;
    fb_buffer     console; /* every frame's console, append-only (spec section 7) */
    fh_port_fn    port_fn; /* transferred MessagePorts (spec/msg_port.md) */
    void         *port_ctx;
    rqm_ask       ask;     /* the page itself, as the asker of its frames (owned) */
    uint32_t      top_uid;
};

#define FH_SERIAL_BASE (-1000)   /* a post to window id -1000-serial: FBK_REL_SERIAL */

#define FH_SRCDOC "about:srcdoc"  /* what the worker asks for an <iframe srcdoc> */

#define FH_MAX_NAVS 64            /* a frame that keeps navigating itself stops here */

static void apply_ops(fh_host *h, int from, const tab_ws_op *ops, size_t n);

/* Frame `id` navigates itself (location, a link, a form): the last request wins, fh_tick runs it. */
static void frame_wants(fh_slot *sl, const char *target, const char *body, size_t bl) {
    if (sl->url == NULL || target == NULL || strlen(target) >= FBK_URL_MAX || bl > FBK_MAX_MSG) return;
    ln_result ln;
    if (ln_resolve(sl->url, target, &ln) != LN_OK || ln.action != LN_NAVIGATE || ln.kind != LN_TARGET_HTTPS)
        return;
    char full[LN_MAX_TARGET + LN_MAX_FRAGMENT + 2];
    int n = snprintf(full, sizeof full, "%s%s%s", ln.target, ln.fragment[0] != '\0' ? "#" : "", ln.fragment);
    if (n < 0 || (size_t)n >= FBK_URL_MAX) return;
    const size_t own = strcspn(sl->url, "#");
    if (sl->is_doc && strncmp(sl->url, full, own) == 0 && (full[own] == '\0' || full[own] == '#')) return;  /* its embedder's address, not its own */
    char *u = strdup(full), *b = (body != NULL) ? strndup(body, bl) : NULL;
    if (u == NULL || (body != NULL && b == NULL)) { free(u); free(b); return; }
    free(sl->nav_url);
    free(sl->nav_body);
    sl->nav_url = u;
    sl->nav_body = b;
}

/* The result of ANY operation of frame id (load, tick, message, click, event): timers, the view it
 * carries (the painter's refresh cue), its frame ops, then the owner's window sink. */
/* The worker returns its whole (cumulative) transcript with every response: copy only what is new. A
 * shorter transcript is a fresh document in the same worker. */
static void take_console(fh_host *h, fh_slot *sl, const fb_buffer *log) {
    size_t n = fb_buffer_count(log);
    if (n < sl->con_seen) sl->con_seen = 0;
    for (size_t i = sl->con_seen; i < n; ++i) {
        const fb_entry *e = fb_buffer_at(log, i);
        const char *file = (e->file != NULL && e->file[0] != '\0') ? e->file : sl->url;
        (void)fb_buffer_push_loc(&h->console, e->level, e->text, e->len, file, e->line, e->col);
    }
    sl->con_seen = n;
}

/* What a sandboxed frame asked of windows it may not touch never reaches the owner. */
static void sandbox_page(unsigned keeps, tab_page *pg) {
    if ((keeps & FRP_POPUPS) == 0) tab_page_drop_opens(pg);
    for (size_t i = 0; (keeps & FRP_TOP_NAV) == 0 && i < pg->nws; ++i)
        if (pg->ws[i].kind == TAB_WS_WIN_NAV && pg->ws[i].id < 0) pg->ws[i].kind = 0;     /* no such operation */
}

static void frame_result(fh_host *h, int id, tab_page *pg) {
    fh_slot *sl = &h->slot[id];
    take_console(h, sl, &pg->console);
    sl->next_timer_ms = pg->next_timer_ms;
    if (pg->view != NULL) {
        pv_free(sl->view);
        sl->view = pg->view;
        pg->view = NULL;
        h->gen++;
    }
    if (pg->nav_url != NULL) { frame_wants(sl, pg->nav_url, NULL, 0); sl->nav_quiet = pg->nav_quiet; }
    if (fbk_origin(&h->tbl, id) != NULL) apply_ops(h, id, pg->ws, pg->nws);
    sandbox_page(sl->keeps, pg);
    if (h->sink != NULL && sl->t != NULL && sl->uid != 0 && sl->url != NULL)
        h->sink(h->win_ctx, sl->uid, sl->url, pg);
}

/* Claims a frame's in-flight async tick before another operation uses its worker: the worker pipe
 * is one channel and tab would otherwise DISCARD that tick's result (its posts, opens, console). */
static void settle_frame(fh_host *h, int id) {
    tab *t = h->slot[id].t;
    if (t == NULL || !tab_async_busy(t)) return;
    tab_page pg;
    tab_status st = TAB_ERR_IO;
    int was_tick = 0;
    if (tab_async_finish(t, &pg, &st, &was_tick) == TAB_OK && was_tick && st == TAB_OK)
        frame_result(h, id, &pg);
    tab_page_free(&pg);
}

fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx,
                fh_top_msg_fn top_msg, void *top_ctx) {
    if (top_url == NULL || fetch == NULL || top_msg == NULL) return NULL;
    fh_host *h = (fh_host *)calloc(1, sizeof *h);
    if (h == NULL) return NULL;
    if (fbk_init(&h->tbl, top_url) != 0) { free(h); return NULL; }
    h->fetch = fetch; h->fetch_ctx = fetch_ctx;
    h->top_msg = top_msg; h->top_ctx = top_ctx;
    if (rqm_ask_own(&h->ask, &(rqm_ask){ .dest = RQM_IFRAME, .initiator = top_url }) != 0) { free(h); return NULL; }
    for (int i = 0; i < FBK_MAX_FRAMES; ++i) h->slot[i].next_timer_ms = -1;
    fb_buffer_init(&h->console);
    return h;
}

int fh_set_policy(fh_host *h, const char *csp, int rpolicy) {
    if (h == NULL) return -1;
    rqm_ask now = h->ask, own;
    now.csp = csp;
    now.rpolicy = rpolicy;
    if (rqm_ask_own(&own, &now) != 0) { rqm_ask_free(&h->ask); h->fetch = NULL; return -1; }
    rqm_ask_free(&h->ask);
    h->ask = own;
    return 0;
}

void fh_set_extensions(fh_host *h, const struct wxs_store *s) {
    if (h != NULL) h->wx = s;
}

void fh_set_cookie_jar(fh_host *h, tab_cookie_fn fn) { if (h != NULL) h->cookie = fn; }

void fh_set_layout(fh_host *h, fh_layout_fn fn, void *ctx) {
    if (h == NULL) return;
    h->layout = fn;
    h->layout_ctx = ctx;
}

void fh_set_text(fh_host *h, tab_text_fn fn) {
    if (h != NULL) h->text = fn;
}

void fh_set_media_decoder(fh_host *h, tab_media_fn fn, tab_pcm_fn pcm) {
    if (h == NULL) return;
    h->media = fn;
    h->pcm = pcm;
}

void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close) {
    if (h == NULL || (open == NULL) != (close == NULL)) return;
    h->engine_open = open;
    h->engine_close = close;
}

/* Sound and decoders end before the worker that drives them is waited for. */
static void slot_close_engine(fh_host *h, fh_slot *sl) {
    if (sl->engine != NULL) h->engine_close(sl->engine);
    sl->engine = NULL;
}

static void slot_release_view(fh_slot *sl) {
    jg_free(&sl->geom);
    sl->geom_pending = 0;
    sl->geom_hash = 0;
    pv_free(sl->view);
    sl->view = NULL;
    free(sl->url);
    sl->url = NULL;
    free(sl->src);
    sl->src = NULL;
    free(sl->nav_url);
    free(sl->nav_body);
    sl->nav_url = sl->nav_body = NULL;
    sl->con_seen = 0;
    sl->owed_ms = 0;
}

static void job_destroy(fh_job *j) {
    if (j == NULL) return;
    if (j->engine != NULL) j->engine_close(j->engine);
    if (j->t != NULL) tab_close(j->t);
    tab_page_free(&j->pg);
    free(j->url);
    free(j->body);
    free(j->doc);
    free(j->src);
    free(j->final);
    free(j->names);
    free(j->name);
    rqm_ask_free(&j->ask);
    pthread_mutex_destroy(&j->mu);
    free(j);
}

/* Whether the document that arrived lets the windows above it embed it. */
static int embed_ok(const fh_job *j, const char *hdrs, const char *csp) {
    char self[FBK_ORIGIN_MAX];
    const char *up[FBK_MAX_DEPTH + 1];
    if (fbk_origin_of(j->final != NULL ? j->final : j->url, self, sizeof self) != 0) return 0;
    for (size_t i = 0; i < j->nup; ++i) up[i] = j->up[i];
    return frp_embed_ok(hdrs, csp, self, up, j->nup);
}

/* tab_layout_fn over a job: the painter knows the frame by what its <iframe> asked for. */
static int job_layout(void *ctx, const pv_view *view, jg_table *out) {
    const fh_job *j = (const fh_job *)ctx;
    return j->layout(j->layout_ctx, j->name, view, out);
}

/* The frame's box is its viewport from its first script on. */
static void job_viewport(fh_job *j) {
    jg_table g;
    jg_init(&g);
    if (job_layout(j, NULL, &g) == 0 && g.view_w > 0 && g.view_h > 0) tab_set_viewport(j->t, g.view_w, g.view_h);
    jg_free(&g);
    tab_set_layout(j->t, job_layout, j);
}

/* What a frame's document is loaded with (owned). */
typedef struct fh_doc {
    char *body, *csp;
    size_t blen;
    int handlers;                                     /* its inline handlers may run */
    rqm_rpolicy rpolicy;
} fh_doc;

/* An <iframe srcdoc>: the text of the page that embeds it, under all of that page's policies (section 16). */
static int job_written(fh_job *j, fh_doc *d) {
    d->blen = strlen(j->doc);
    if (d->blen == 0 || d->blen > TAB_MAX_INPUT) return -1;
    if (j->ask.csp != NULL && (d->csp = strdup(j->ask.csp)) == NULL) return -1;
    d->body = j->doc;
    j->doc = NULL;
    j->keeps &= frp_sandbox_csp(d->csp);
    d->handlers = d->csp == NULL || csp_inline_attr_ok(d->csp, strlen(d->csp));
    d->rpolicy = (rqm_rpolicy)j->ask.rpolicy;
    return 0;
}

/* Fetches the frame document. */
static int job_fetch(fh_job *j, fh_doc *d) {
    int status = 0;
    char *body = NULL, *ctype = NULL;
    size_t blen = 0;
    free(tab_take_final_url());      /* a stale report of an earlier fetch on this thread */
    rqm_ask outer = rqm_set_ask(j->ask);
    tab_watch_response_headers();
    int frc = j->fetch(j->fetch_ctx, j->body != NULL ? "POST" : "GET", j->url,
                       j->body, j->body != NULL ? strlen(j->body) : 0, &status, &body, &blen, &ctype);
    (void)rqm_set_ask(outer);
    char *hdrs = tab_take_response_headers();
    int handlers = csp_headers_inline_attr_ok(hdrs);
    int no_mem = 0;
    char *csp = cspm_from_headers(hdrs, &no_mem);
    if (frc != 0 || no_mem
        || status < 200 || status >= 300 || body == NULL || blen == 0 || blen > TAB_MAX_INPUT) {
        free(body); free(ctype); free(csp); free(hdrs);
        return -1;
    }
    free(ctype);
    j->final = tab_take_final_url();
    j->keeps &= frp_sandbox_csp(csp);
    j->refused = !embed_ok(j, hdrs, csp);
    const rqm_rpolicy rpolicy = rqm_rp_from_headers(hdrs);
    free(hdrs);
    if (j->refused) { free(body); free(csp); return -1; }
    char landed[FBK_URL_MAX];
    if (j->final != NULL && url_document(j->url, j->final, landed, sizeof landed) >= 0) {
        char *own = strdup(landed);
        if (own != NULL) { free(j->final); j->final = own; }
    }
    *d = (fh_doc){ body, csp, blen, handlers, rpolicy };
    return 0;
}

/* Loads the frame document into a fresh confined worker (no host state touched). */
static void job_run(fh_job *j) {
    fh_doc d = { 0 };
    const int written = j->written = j->doc != NULL;
    j->ok = 0;
    if ((written ? job_written(j, &d) : job_fetch(j, &d)) != 0) return;
    char *const body = d.body, *const csp = d.csp;
    const char *doc_url = (j->final != NULL) ? j->final : j->url;
    if (tab_open(&j->t) != TAB_OK) { j->t = NULL; free(body); free(csp); return; }
    tab_set_live_frames(j->t, 1);                     /* its own frames are this host's too: nothing asks for them twice */
    int held = tab_set_csp(j->t, csp);
    free(csp);
    if (held != 0) { free(body); return; }
    tab_set_standing(j->t, (j->keeps & FRP_SAME_ORIGIN) == 0, j->ask.apart);
    tab_set_lazy_ticks(j->t, 1);   /* fh_tick keeps the frame's last view when a tick sends none */
    tab_set_net_allowed(j->t, 1);
    const int scripts = (j->keeps & FRP_SCRIPTS) != 0;
    tab_set_referrer_policy(j->t, (int)d.rpolicy);
    tab_set_inline_handlers(j->t, d.handlers && scripts);
    tab_set_css_allowed(j->t, 1);
    tab_set_fetcher(j->t, j->fetch, j->fetch_ctx);
    tab_set_cookie_jar(j->t, (j->keeps & FRP_SAME_ORIGIN) != 0 && !j->ask.apart ? j->cookie : NULL, j->nup > 0 ? j->up[j->nup - 1] : NULL);
    tab_set_text(j->t, j->text);
    tab_set_media_decoder(j->t, j->media, j->pcm);
    if (j->engine_open != NULL) j->engine = j->engine_open(j->t);
    if (j->media != NULL) (void)tab_set_webgl(j->t, 1, "/proc/self/exe");   /* the browser, not a test */
    tab_set_frame_id(j->t, j->id);
    tab_set_frame_names(j->t, j->names);
    if (j->wx != NULL && !written) {                  /* a pattern names an address, and this one has none */
        size_t wl = 0;
        uint8_t *wb = wxs_bundle_for(j->wx, doc_url, 1, &wl);
        tab_set_extensions(j->t, wb, wl);
        free(wb);
    }
    (void)vsc_document(body, d.blen, j->video, sizeof j->video);
    memset(&j->pg, 0, sizeof j->pg);
    if (j->layout != NULL && j->name != NULL) job_viewport(j);
    j->ok = (tab_load_full(j->t, body, d.blen, doc_url, scripts, 0, 0, &j->pg) == TAB_OK);
    tab_set_layout(j->t, NULL, NULL);
    free(body);
}

static void *job_main(void *arg) {
    fh_job *j = (fh_job *)arg;
    job_run(j);
    pthread_mutex_lock(&j->mu);
    j->done = 1;
    int orphan = j->orphan;
    pthread_mutex_unlock(&j->mu);
    if (orphan) job_destroy(j);
    return NULL;
}

/* Owner thread: forget a job; a running one finishes and frees itself. */
static void job_abandon(fh_job *j) {
    if (j == NULL) return;
    if (!j->threaded) { job_destroy(j); return; }
    pthread_mutex_lock(&j->mu);
    int done = j->done;
    if (!done) j->orphan = 1;
    pthread_mutex_unlock(&j->mu);
    if (done) { pthread_join(j->th, NULL); job_destroy(j); }
    else pthread_detach(j->th);
}

/* Closes the worker of every frame that is no longer in the table. */
static void reap(fh_host *h) {
    for (int i = 1; i < FBK_MAX_FRAMES; ++i) {
        if (h->slot[i].job != NULL && fbk_origin(&h->tbl, i) == NULL) {
            job_abandon(h->slot[i].job);
            h->slot[i].job = NULL;
        }
        if (h->slot[i].t != NULL && fbk_origin(&h->tbl, i) == NULL) {
            if (h->sink != NULL && h->slot[i].uid != 0)
                h->sink(h->win_ctx, h->slot[i].uid, h->slot[i].url != NULL ? h->slot[i].url : "", NULL);
            h->slot[i].uid = 0;
            slot_close_engine(h, &h->slot[i]);
            tab_close(h->slot[i].t);
            h->slot[i].t = NULL;
            h->slot[i].next_timer_ms = -1;
            slot_release_view(&h->slot[i]);
            h->gen++;
        }
    }
}

void fh_free(fh_host *h) {
    if (h == NULL) return;
    for (int i = 1; i < FBK_MAX_FRAMES; ++i) {
        /* the owner forgets the window (its popups' opener, its ports): spec section 6 */
        if (h->sink != NULL && h->slot[i].t != NULL && h->slot[i].uid != 0)
            h->sink(h->win_ctx, h->slot[i].uid, h->slot[i].url != NULL ? h->slot[i].url : "", NULL);
        job_abandon(h->slot[i].job);
        h->slot[i].job = NULL;
        slot_close_engine(h, &h->slot[i]);
        if (h->slot[i].t != NULL) tab_close(h->slot[i].t);
        slot_release_view(&h->slot[i]);
    }
    fb_buffer_free(&h->console);
    rqm_ask_free(&h->ask);
    free(h);
}

int fh_count(const fh_host *h) {
    int n = 0;
    if (h == NULL) return 0;
    for (int i = 1; i < FBK_MAX_FRAMES; ++i) if (h->slot[i].t != NULL) ++n;
    return n;
}

size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap) {
    size_t k = 0;
    if (h == NULL || out == NULL) return 0;
    for (int i = 1; i < FBK_MAX_FRAMES && k < cap; ++i)
        if (h->slot[i].t != NULL && h->slot[i].uid != 0) out[k++] = h->slot[i].uid;
    return k;
}

static void deliver_to(fh_host *h, int dest, const char *msg, size_t ml);

/* HTML 7.3.1: the <iframe> element fires `load` once its document finished loading, also when the
 * load failed (an error page loads too). The owner learns it as a relation `l<token>` message from
 * the frame's origin (spec/frame_broker.md section 9). */
static void notify_loaded(fh_host *h, int id) {
    if (id <= 0 || id >= FBK_MAX_FRAMES || !h->tbl.f[id].used) return;
    const char *origin = fbk_origin(&h->tbl, id);
    char msg[FBK_ORIGIN_MAX + 48];
    int n = snprintf(msg, sizeof msg, "%s\nl%d\n\nnull", origin != NULL ? origin : "null", h->slot[id].token);
    if (n < 0 || (size_t)n >= sizeof msg) return;
    deliver_to(h, h->tbl.f[id].parent, msg, (size_t)n);
}

/* The document of frame `id` is replaced: its own child frames and its window go away first. */
static void frame_leaves(fh_host *h, int id) {
    for (int i = 1; i < FBK_MAX_FRAMES; ++i)
        if (fbk_origin(&h->tbl, i) != NULL && h->tbl.f[i].parent == id) fbk_remove(&h->tbl, i);
    reap(h);
    fh_slot *sl = &h->slot[id];
    if (h->sink != NULL && sl->uid != 0) h->sink(h->win_ctx, sl->uid, sl->url != NULL ? sl->url : "", NULL);
    sl->uid = 0;
    if (sl->t != NULL) { slot_close_engine(h, sl); tab_close(sl->t); }
    sl->t = NULL;
    sl->next_timer_ms = -1;
}

/* The URL whose origin a frame speaks with: an opaque one without allow-same-origin. */
static const char *frame_origin_url(unsigned keeps, const char *url) {
    return (keeps & FRP_SAME_ORIGIN) != 0 ? url : "data:,";
}

/* Installs a finished load into slot `id` and processes the ops of its load. A failed load, or a
 * frame no longer in the table, leaves no frame (fail-closed, no hole in the tree). */
static void integrate(fh_host *h, fh_job *j) {
    int id = j->id;
    if (j->refused) {
        static const char why[] = "The page cannot be displayed in a frame: its X-Frame-Options or frame-ancestors policy forbids it.";
        (void)fb_buffer_push_loc(&h->console, FB_ERROR, why, sizeof why - 1, j->final != NULL ? j->final : j->url, 0, 0);
    }
    if (j->src != NULL && fbk_origin(&h->tbl, id) != NULL) {     /* the frame navigated: section 12 */
        if (!j->ok || j->t == NULL) { job_destroy(j); return; }  /* it keeps the document it had */
        frame_leaves(h, id);
    }
    if (!j->ok || j->t == NULL || fbk_origin(&h->tbl, id) == NULL) {
        if (fbk_origin(&h->tbl, id) != NULL) { notify_loaded(h, id); fbk_remove(&h->tbl, id); }
        job_destroy(j);
        reap(h);
        return;
    }
    h->slot[id].t = j->t;
    j->t = NULL;
    slot_close_engine(h, &h->slot[id]);
    h->slot[id].engine = j->engine;
    j->engine = NULL;
    /* Keep the document the worker built: the painter renders it into the <iframe> box. */
    slot_release_view(&h->slot[id]);
    h->slot[id].src = (j->src != NULL) ? j->src : j->url;
    if (j->src != NULL) { h->slot[id].url = (j->final != NULL) ? j->final : strdup(j->url); free(j->url); }
    else h->slot[id].url = (j->final != NULL) ? j->final : strdup(j->url);
    j->src = NULL;
    memcpy(h->slot[id].video, j->video, sizeof j->video);
    j->url = NULL;
    j->final = NULL;
    /* A redirected frame speaks with the origin of the document it got. */
    if (h->slot[id].url == NULL || fbk_set_url(&h->tbl, id, frame_origin_url(j->keeps, h->slot[id].url)) != 0) {
        fbk_remove(&h->tbl, id);
        job_destroy(j);
        reap(h);
        return;
    }
    h->slot[id].keeps = j->keeps;
    h->slot[id].is_doc = j->written;
    h->slot[id].uid = (h->uid_fn != NULL) ? h->uid_fn(h->win_ctx) : 0;
    h->gen++;
    frame_result(h, id, &j->pg);
    job_destroy(j);
    if (h->slot[id].t != NULL) notify_loaded(h, id);
}

/* The named windows frame `id` can reach (spec/frame_broker.md section 11; tab_set_frame_names). */
static char *frame_names(const fh_host *h, int id) {
    char *out = (char *)malloc(TAB_MAX_FRAME_NAMES + 1);
    if (out == NULL) return NULL;
    int w = snprintf(out, TAB_MAX_FRAME_NAMES + 1, "%d %s", fbk_serial(&h->tbl, id), h->slot[id].name);
    size_t n = (w > 0) ? (size_t)w : 0;
    int parent = h->tbl.f[id].parent;
    /* Document order of a window's children = the order they were opened: ascending serial. */
    for (int last = 0;;) {
        int best = -1;
        for (int i = 1; i < FBK_MAX_FRAMES; ++i) {
            int sr = fbk_serial(&h->tbl, i);
            if (sr > last && (best < 0 || sr < fbk_serial(&h->tbl, best))) best = i;
        }
        if (best < 0) break;
        last = fbk_serial(&h->tbl, best);
        for (int top = 0; top < 2; ++top) {
            if (h->tbl.f[best].parent != (top ? 0 : parent)) continue;
            size_t space = TAB_MAX_FRAME_NAMES + 1 - n;
            w = snprintf(out + n, space, "\n%c %d %s", top ? 't' : 'p', last, h->slot[best].name);
            if (w < 0 || (size_t)w >= space) { out[n] = '\0'; return out; }
            n += (size_t)w;
        }
    }
    return out;
}

/* The set of windows changed: every live frame is told before its next message or tick. */
static void names_changed(fh_host *h) {
    for (int i = 1; i < FBK_MAX_FRAMES; ++i) h->slot[i].names_stale = 1;
}

static void sync_names(fh_host *h, int id) {
    if (!h->slot[id].names_stale || h->slot[id].t == NULL) return;
    h->slot[id].names_stale = 0;
    char *names = frame_names(h, id);
    if (names == NULL) return;
    static const char head[] = "null\nn\n\n";
    size_t nl = strlen(names);
    char *m = (char *)malloc(sizeof head + nl);
    if (m != NULL) {
        memcpy(m, head, sizeof head - 1);
        memcpy(m + sizeof head - 1, names, nl + 1);
        tab_page pg;
        memset(&pg, 0, sizeof pg);
        if (tab_ws_event(h->slot[id].t, 0, TAB_WSE_FRAME_MSG, 0, m, sizeof head - 1 + nl, &pg) == TAB_OK)
            frame_result(h, id, &pg);
        tab_page_free(&pg);
    }
    free(m);
    free(names);
}

static int find_child(const fh_host *h, int parent, int token) {
    for (int i = 1; i < FBK_MAX_FRAMES; ++i)
        if (h->tbl.f[i].used && h->tbl.f[i].parent == parent && h->slot[i].token == token) return i;
    return -1;
}

const char *fh_name_url(const char *name) {
    if (name == NULL) return NULL;
    size_t n = strspn(name, "0123456789.");
    return n > 0 && name[n] == ':' ? name + n + 1 : name;
}

/* The slot a painter's name stands for (include/frame_host.h), 0 = none. */
static int slot_named(const fh_host *h, const char *name) {
    if (h == NULL || name == NULL) return 0;
    if (fh_name_url(name) == name) {
        for (int i = 1; i < FBK_MAX_FRAMES; ++i)
            if (h->slot[i].t != NULL && h->slot[i].src != NULL && strcmp(h->slot[i].src, name) == 0) return i;
        return 0;
    }
    int at = 0;
    for (const char *p = name;;) {
        char *end = NULL;
        errno = 0;
        long token = strtol(p, &end, 10);
        if (end == p || errno != 0 || token <= 0 || token > INT32_MAX) return 0;
        at = find_child(h, at, (int)token);
        if (at <= 0) return 0;
        if (*end == ':') return h->slot[at].t != NULL ? at : 0;
        p = end + 1;
    }
}

/* Frame id's name for the window (owned by the caller). */
static char *frame_name(const fh_host *h, int id, const char *url) {
    int up[FBK_MAX_FRAMES], n = 0;
    for (int a = id; a > 0 && n < FBK_MAX_FRAMES; a = h->tbl.f[a].parent) up[n++] = h->slot[a].token;
    size_t cap = strlen(url) + (size_t)n * 12 + 1, len = 0;
    char *out = (char *)malloc(cap);
    while (out != NULL && n-- > 0) {
        int w = snprintf(out + len, cap - len, "%d%c", up[n], n > 0 ? '.' : ':');
        if (w < 0 || (size_t)w >= cap - len) { free(out); return NULL; }
        len += (size_t)w;
    }
    if (out != NULL) memcpy(out + len, url, strlen(url) + 1);
    return out;
}

/* Does a page of another site, or of none, stand between frame id and the address bar? */
static int frame_apart(const fh_host *h, int id) {
    for (int a = h->tbl.f[id].parent; a > 0; a = h->tbl.f[a].parent)
        if (!rp_same_site(h->tbl.f[a].origin, h->tbl.f[0].origin)) return 1;
    return 0;
}

/* Loads the document of frame `id` (already registered in the table): inline, or on a thread
 * that fh_tick collects (fh_set_async). doc: the document itself, when the <iframe> has it written in srcdoc; url is
 * then its embedder's. */
static void load_frame(fh_host *h, int id, const char *url, const char *body, const char *doc, const char *src) {
    fh_job *j = (fh_job *)calloc(1, sizeof *j);
    size_t ul = strlen(url);
    if (j == NULL || ul == (size_t)-1 || pthread_mutex_init(&j->mu, NULL) != 0) {
        free(j); fbk_remove(&h->tbl, id); return;
    }
    j->url = (char *)malloc(ul + 1);
    if (j->url == NULL) { pthread_mutex_destroy(&j->mu); free(j); fbk_remove(&h->tbl, id); return; }
    memcpy(j->url, url, ul + 1);
    if ((body != NULL && (j->body = strdup(body)) == NULL) || (doc != NULL && (j->doc = strdup(doc)) == NULL) || (src != NULL && (j->src = strdup(src)) == NULL)) {
        if (src == NULL) fbk_remove(&h->tbl, id);
        job_destroy(j);
        return;
    }
    rqm_ask who = h->ask;                             /* the document that embeds it asks, under its own policies */
    const fh_slot *self = &h->slot[id];
    const int up = h->tbl.f[id].parent;
    if (up > 0 && h->slot[up].t != NULL) {
        const char *u = h->slot[up].url;
        if (u != NULL && strncmp(u, "https://", 8) == 0) who.initiator = u;
        who.csp = tab_csp(h->slot[up].t);
        who.rpolicy = tab_referrer_policy(h->slot[up].t);
        who.opaque = tab_is_opaque(h->slot[up].t);
    }
    who.apart = frame_apart(h, id);
    who.own_rp = self->rp;
    if (src != NULL) {                                /* it navigates itself: never in its embedder's name (spec/cookie.md 5) */
        who.csp_self = who.initiator;
        who.own_rp = self->nav_quiet ? RQM_RP_NO_REFERRER : RQM_RP_UNSET;
        who.opaque = (self->keeps & FRP_SAME_ORIGIN) == 0;
        if (self->url != NULL && strncmp(self->url, "https://", 8) == 0) who.initiator = self->url;
        if (self->t != NULL) who.rpolicy = tab_referrer_policy(self->t);
    }
    h->slot[id].nav_quiet = 0;
    if (h->fetch == NULL || rqm_ask_own(&j->ask, &who) != 0) {
        if (src == NULL) fbk_remove(&h->tbl, id);
        job_destroy(j);
        return;
    }
    j->fetch = h->fetch;
    j->media = h->media;
    j->pcm = h->pcm;
    j->text = h->text;
    j->cookie = h->cookie;
    j->layout = h->layout;
    j->layout_ctx = h->layout_ctx;
    if (j->layout != NULL) j->name = frame_name(h, id, src != NULL ? src : url);
    j->wx = h->wx;
    j->engine_open = h->engine_open;
    j->engine_close = h->engine_close;
    j->fetch_ctx = h->fetch_ctx;
    j->id = id;
    j->keeps = h->slot[id].asked;
    for (int a = h->tbl.f[id].parent; a >= 0 && j->nup < FBK_MAX_DEPTH + 1; a = h->tbl.f[a].parent)
        memcpy(j->up[j->nup++], h->tbl.f[a].origin, FBK_ORIGIN_MAX);
    j->names = frame_names(h, id);
    if (h->async) {
        j->threaded = 1;
        if (pthread_create(&j->th, NULL, job_main, j) == 0) { h->slot[id].job = j; return; }
        j->threaded = 0;                              /* no thread: load inline instead */
    }
    job_run(j);
    integrate(h, j);
}

/* Collects the background loads that finished (owner thread). Returns how many are in flight. */
static int collect_jobs(fh_host *h) {
    int pending = 0;
    for (int i = 1; i < FBK_MAX_FRAMES; ++i) {
        fh_job *j = h->slot[i].job;
        if (j == NULL) continue;
        pthread_mutex_lock(&j->mu);
        int done = j->done;
        pthread_mutex_unlock(&j->mu);
        if (!done) { ++pending; continue; }
        pthread_join(j->th, NULL);
        h->slot[i].job = NULL;
        integrate(h, j);
    }
    return pending;
}

void fh_set_async(fh_host *h, int on) {
    if (h != NULL) h->async = on ? 1 : 0;
}

/* Token a receiving frame knows `from` by: from's own token when it is a direct child, otherwise
 * that of the ancestor of `from` that is a direct child of `dest`. -1 when dest is not an ancestor. */
static int token_seen_by(const fh_host *h, int dest, int from) {
    int cur = from;
    while (cur > 0 && h->tbl.f[cur].parent != dest) cur = h->tbl.f[cur].parent;
    return (cur > 0 && h->tbl.f[cur].used) ? h->slot[cur].token : -1;
}

static uint32_t uid_of(const fh_host *h, int id) {
    return (id == 0) ? h->top_uid : h->slot[id].uid;
}

/* A frame message to window `dest`: the top document through the owner, a frame through its
 * worker (settled first: the pipe is one channel). */
static void deliver_to(fh_host *h, int dest, const char *msg, size_t ml) {
    if (dest == 0) {
        h->top_msg(h->top_ctx, msg, ml);
    } else if (dest > 0 && dest < FBK_MAX_FRAMES && h->slot[dest].t != NULL && h->depth < FH_MAX_DEPTH) {
        tab_page pg;
        memset(&pg, 0, sizeof pg);
        settle_frame(h, dest);
        sync_names(h, dest);
        if (h->slot[dest].t != NULL
            && tab_ws_event(h->slot[dest].t, 0, TAB_WSE_FRAME_MSG, 0, msg, ml, &pg) == TAB_OK)
            frame_result(h, dest, &pg);
        tab_page_free(&pg);
    }
}

static void post_op(fh_host *h, int from, const tab_ws_op *op) {
    /* "targetOrigin\nports\nJSON" (spec/msg_port.md 3) */
    const char *nl = memchr(op->data, '\n', op->len);
    if (nl == NULL) return;
    char target[FBK_ORIGIN_MAX + 8];
    size_t tl = (size_t)(nl - op->data);
    if (tl >= sizeof target) return;
    memcpy(target, op->data, tl);
    target[tl] = '\0';
    const char *pstart = nl + 1;
    const char *nl2 = memchr(pstart, '\n', op->len - tl - 1);
    if (nl2 == NULL) return;
    size_t pl = (size_t)(nl2 - pstart);
    const char *json = nl2 + 1;
    size_t jl = op->len - tl - 1 - pl - 1;

    fbk_rel rel;
    int child = 0;
    if (op->id == -1) rel = FBK_REL_PARENT;
    else if (op->id == -2) rel = FBK_REL_TOP;
    else if (op->id > 0) { rel = FBK_REL_CHILD; child = find_child(h, from, op->id); if (child < 0) return; }
    else if (op->id <= FH_SERIAL_BASE) { rel = FBK_REL_SERIAL; child = FH_SERIAL_BASE - op->id; }
    else return;

    int dest = -1;
    if (fbk_route(&h->tbl, from, rel, child, target, jl, &dest) != FBK_DELIVER) return;

    const char *sender_origin = fbk_origin(&h->tbl, from);
    if (sender_origin == NULL) return;
    char relstr[24];
    if (dest == from) return;
    if (h->tbl.f[dest].parent == from) {
        snprintf(relstr, sizeof relstr, "p");            /* the sender is the receiver's parent */
    } else {
        int tok = token_seen_by(h, dest, from);          /* the sender (or its ancestor) is a child */
        if (tok >= 0) snprintf(relstr, sizeof relstr, "c%d", tok);
        else snprintf(relstr, sizeof relstr, "s%d", fbk_serial(&h->tbl, from));   /* any other window */
    }
    char ports[256];
    size_t pn = 0;
    ports[0] = '\0';
    if (pl > 0 && h->port_fn != NULL && uid_of(h, from) != 0 && uid_of(h, dest) != 0)
        pn = h->port_fn(h->port_ctx, uid_of(h, from), uid_of(h, dest), pstart, pl, ports, sizeof ports);
    if (pn >= sizeof ports) pn = 0;
    size_t sl = strlen(sender_origin), rl = strlen(relstr);
    size_t ml = sl + 1 + rl + 1 + pn + 1 + jl;
    char *msg = (char *)malloc(ml + 1);
    if (msg == NULL) return;
    memcpy(msg, sender_origin, sl); msg[sl] = '\n';
    memcpy(msg + sl + 1, relstr, rl); msg[sl + 1 + rl] = '\n';
    memcpy(msg + sl + rl + 2, ports, pn); msg[sl + rl + 2 + pn] = '\n';
    memcpy(msg + sl + rl + 3 + pn, json, jl);
    msg[ml] = '\0';

    deliver_to(h, dest, msg, ml);
    free(msg);
}

static void apply_ops(fh_host *h, int from, const tab_ws_op *ops, size_t n) {
    if (h->depth >= FH_MAX_DEPTH) return;
    h->depth++;
    for (size_t i = 0; i < n; ++i) {
        const tab_ws_op *op = &ops[i];
        if (op->kind == TAB_WS_FRAME_OPEN) {
            int id = -1;
            if (op->data == NULL || op->id <= 0) continue;
            char *name = strchr(op->data, '\n');       /* "url" or "url\nname" (section 11) */
            if (name != NULL) *name++ = '\0';
            char *body = (name != NULL) ? strchr(name, '\n') : NULL;   /* a targeted form's POST */
            if (body != NULL) *body++ = '\0';
            char *box = strchr(op->data, '\t');         /* "url\tSANDBOX" (spec/frame_policy.md) */
            if (box != NULL) *box++ = '\0';
            const unsigned asked = frp_sandbox(box, box != NULL ? strlen(box) : 0) & (from != 0 ? h->slot[from].keeps : FRP_ALL);
            char *rp = strchr(op->data, '\r');          /* "url\rN": the element's referrerpolicy (spec/req_meta.md) */
            if (rp != NULL) *rp++ = '\0';
            if (strlen(op->data) >= FBK_URL_MAX) continue;
            if (from != 0 && h->slot[from].t == NULL) continue;
            if (find_child(h, from, op->id) >= 0) continue;
            const char *doc = NULL, *url = op->data;
            if (strcmp(url, FH_SRCDOC) == 0) {        /* the document came along: its address is its embedder's (section 16) */
                doc = body != NULL ? body : "";
                body = NULL;
                url = from != 0 ? h->slot[from].url : h->ask.initiator;
                if (url == NULL || strncmp(url, "https://", 8) != 0) continue;
            }
            if (fbk_add(&h->tbl, from, frame_origin_url(asked, url), &id) != 0) continue;
            h->slot[id].asked = h->slot[id].keeps = asked;
            h->slot[id].token = op->id;
            h->slot[id].rp = (rp != NULL && rp[0] > '0' && rp[0] < '0' + RQM_RP_COUNT) ? rp[0] - '0' : 0;
            h->slot[id].name[0] = '\0';
            if (name != NULL && strlen(name) < FBK_NAME_MAX && strpbrk(name, "\r\n") == NULL)
                memcpy(h->slot[id].name, name, strlen(name) + 1);
            names_changed(h);
            h->slot[id].names_stale = 0;             /* its own load carries the current set */
            load_frame(h, id, url, body, doc, NULL);
        } else if (op->kind == TAB_WS_FRAME_CLOSE) {
            int c = find_child(h, from, op->id);
            if (c > 0) { fbk_remove(&h->tbl, c); reap(h); names_changed(h); }
        } else if (op->kind == TAB_WS_FRAME_POST && op->data != NULL) {
            post_op(h, from, op);
        } else if (op->kind == TAB_WS_FORM_POST && from != 0 && op->data != NULL && (h->slot[from].keeps & FRP_FORMS) != 0) {
            char *b = strchr(op->data, '\n');
            if (b == NULL) continue;
            *b++ = '\0';
            frame_wants(&h->slot[from], op->data, b, op->len - (size_t)(b - op->data));
        }
    }
    h->depth--;
}

void fh_apply_top(fh_host *h, const tab_page *page) {
    if (h == NULL || page == NULL) return;
    apply_ops(h, 0, page->ws, page->nws);
}

/* One frame's timers. Async host (spec section 8): start the tick on the tab's job thread, or claim
 * a finished one; the elapsed time of a call that finds the frame busy is carried to its next tick.
 * Sync host: tick inline. Returns the frame's own wake-up (-1 none). */
static int tick_frame(fh_host *h, int i, int elapsed_ms) {
    fh_slot *sl = &h->slot[i];
    tab_page pg;
    memset(&pg, 0, sizeof pg);
    if (!tab_async_busy(sl->t)) {
        sync_names(h, i);
        if (sl->t == NULL) return -1;
    }
    if (!h->async) {
        if (sl->geom_pending) { sl->geom_pending = 0; (void)tab_set_geometry(sl->t, &sl->geom); }
        if (tab_tick(sl->t, elapsed_ms, &pg) == TAB_OK) frame_result(h, i, &pg);
        tab_page_free(&pg);
        return sl->t != NULL ? sl->next_timer_ms : -1;
    }
    sl->owed_ms = (elapsed_ms > INT32_MAX - sl->owed_ms) ? INT32_MAX : sl->owed_ms + elapsed_ms;
    if (tab_async_busy(sl->t)) {
        if (!tab_async_done(sl->t)) return FH_POLL_MS;
        tab_status st = TAB_ERR_IO;
        int was_tick = 0;
        if (tab_async_finish(sl->t, &pg, &st, &was_tick) == TAB_OK && was_tick && st == TAB_OK)
            frame_result(h, i, &pg);
        tab_page_free(&pg);
        if (sl->t == NULL) return -1;
        if (!was_tick) return FH_POLL_MS;     /* a new geometry may change the view: the tick brings it */
        return sl->next_timer_ms;
    }
    /* New geometry first (a background job like a tick; its result carries nothing to apply). */
    if (sl->geom_pending && tab_geometry_async(sl->t, &sl->geom) == TAB_OK) {
        sl->geom_pending = 0;
        return FH_POLL_MS;
    }
    if (tab_tick_async(sl->t, sl->owed_ms) != TAB_OK) return sl->next_timer_ms;
    sl->owed_ms = 0;
    return FH_POLL_MS;
}

int fh_set_geometry(fh_host *h, const char *url, const jg_table *g) {
    int i = g != NULL ? slot_named(h, url) : 0;
    if (i <= 0) return -1;
    fh_slot *sl = &h->slot[i];
    uint64_t hh = jg_hash(g);
    if (sl->geom_hash != 0 && hh == sl->geom_hash) return 0;
    size_t n = jg_wire_len(g);
    int32_t *buf = (n > 0) ? (int32_t *)calloc(n, sizeof *buf) : NULL;
    jg_table copy;
    jg_init(&copy);
    int ok = buf != NULL && jg_encode(g, buf, n) == 0 && jg_decode(buf, n, &copy) == 0;
    free(buf);
    if (!ok) { jg_free(&copy); return -1; }
    jg_free(&sl->geom);
    sl->geom = copy;
    sl->geom_hash = hh;
    sl->geom_pending = 1;
    return 1;
}

/* Starts the navigation frame i asked for, once its worker is free. The old document stays until the
 * new one is ready. Returns 1 when a load began. */
static int start_nav(fh_host *h, int i) {
    fh_slot *sl = &h->slot[i];
    if (sl->nav_url == NULL || sl->job != NULL || tab_async_busy(sl->t)) return 0;
    char *u = sl->nav_url, *b = sl->nav_body;
    sl->nav_url = sl->nav_body = NULL;
    int go = sl->navs < FH_MAX_NAVS && sl->src != NULL;
    if (go) { ++sl->navs; load_frame(h, i, u, b, NULL, sl->src); }
    free(u);
    free(b);
    return go;
}

int fh_tick(fh_host *h, int elapsed_ms) {
    if (h == NULL) return -1;
    int pending = collect_jobs(h);
    int next = pending > 0 ? FH_POLL_MS : -1;
    for (int i = 1; i < FBK_MAX_FRAMES; ++i) {
        if (h->slot[i].t == NULL) continue;
        if (start_nav(h, i)) { if (next < 0 || next > FH_POLL_MS) next = FH_POLL_MS; continue; }
        int t = tick_frame(h, i, elapsed_ms);
        if (t >= 0 && (next < 0 || t < next)) next = t;
    }
    /* A frame's result can wake one already visited above (a message, a click): the wake-up is the
     * earliest of what every frame wants NOW, or that one sleeps forever. */
    for (int i = 1; i < FBK_MAX_FRAMES; ++i) {
        const fh_slot *sl = &h->slot[i];
        if (sl->t == NULL && sl->job == NULL) continue;           /* one that is loading is collected by the next call */
        int t = sl->job != NULL || tab_async_busy(sl->t) || sl->nav_url != NULL ? FH_POLL_MS : sl->next_timer_ms;
        if (t >= 0 && (next < 0 || t < next)) next = t;
    }
    return next;
}

unsigned fh_generation(const fh_host *h) { return h != NULL ? h->gen : 0; }

const fb_buffer *fh_console(const fh_host *h) { return h != NULL ? &h->console : NULL; }

const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out) {
    int i = slot_named(h, url);
    if (i > 0 && h->slot[i].view == NULL) i = 0;
    if (t_out != NULL) *t_out = i > 0 ? h->slot[i].t : NULL;
    return i > 0 ? h->slot[i].view : NULL;
}


void *fh_engine_at(const fh_host *h, int i) {
    return (h != NULL && i > 0 && i < FBK_MAX_FRAMES) ? h->slot[i].engine : NULL;
}

void *fh_frame_engine(const fh_host *h, const char *url) {
    int i = slot_named(h, url);
    return i > 0 ? h->slot[i].engine : NULL;
}

const char *fh_frame_csp(const fh_host *h, const char *url) {
    int i = slot_named(h, url);
    return i > 0 && h->slot[i].t != NULL ? tab_csp(h->slot[i].t) : NULL;
}

const char *fh_frame_video(const fh_host *h, const char *url) {
    int i = slot_named(h, url);
    return i > 0 && h->slot[i].video[0] != '\0' ? h->slot[i].video : NULL;
}

/* --- frames as windows (spec/frame_broker.md section 6) --- */

void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx) {
    if (h == NULL) return;
    h->uid_fn = uid;
    h->sink = sink;
    h->win_ctx = ctx;
}

static int slot_of_uid(const fh_host *h, uint32_t uid) {
    if (h == NULL || uid == 0) return -1;
    for (int i = 1; i < FBK_MAX_FRAMES; ++i)
        if (h->slot[i].t != NULL && h->slot[i].uid == uid) return i;
    return -1;
}

uint32_t fh_frame_uid(const fh_host *h, const char *url) {
    int i = slot_named(h, url);
    return i > 0 ? h->slot[i].uid : 0;
}

const char *fh_window_url(const fh_host *h, uint32_t uid) {
    int i = slot_of_uid(h, uid);
    return (i > 0) ? h->slot[i].url : NULL;
}

tab *fh_window_tab(const fh_host *h, uint32_t uid) {
    int i = slot_of_uid(h, uid);
    return (i > 0) ? h->slot[i].t : NULL;
}

int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node) {
    return fh_window_click_at(h, uid, node, 0, 0);
}

int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y) {
    int i = slot_of_uid(h, uid);
    if (i < 0) return -1;
    tab_page pg;
    memset(&pg, 0, sizeof pg);
    settle_frame(h, i);
    if (h->slot[i].t == NULL) return -1;
    int ok = (tab_click_at(h->slot[i].t, node, client_x, client_y, &pg) == TAB_OK);
    if (ok) frame_result(h, i, &pg);
    tab_page_free(&pg);
    return ok ? 0 : -1;
}

int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types,
                    int client_x, int client_y, int button) {
    int i = slot_of_uid(h, uid);
    if (i < 0 || types == NULL) return -1;
    tab_page pg;
    memset(&pg, 0, sizeof pg);
    settle_frame(h, i);
    if (h->slot[i].t == NULL) return -1;
    int ok = (tab_dispatch_mouse(h->slot[i].t, node, types, client_x, client_y, button, &pg) == TAB_OK);
    if (ok) frame_result(h, i, &pg);
    tab_page_free(&pg);
    return ok ? 0 : -1;
}

int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text) {
    int i = slot_of_uid(h, uid);
    if (i < 0 || key == NULL) return -1;
    tab_page pg;
    memset(&pg, 0, sizeof pg);
    settle_frame(h, i);
    if (h->slot[i].t == NULL) return -1;
    int ok = (tab_dispatch_event(h->slot[i].t, DOM_NODE_NONE,
                                 text != NULL ? "hostkey" : "hostkeyup", key, key_code,
                                 text != NULL ? text : "", &pg) == TAB_OK);
    if (ok) frame_result(h, i, &pg);
    tab_page_free(&pg);
    return ok ? 0 : -1;
}

void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid) {
    if (h == NULL) return;
    h->port_fn = fn;
    h->port_ctx = ctx;
    h->top_uid = top_uid;
}

int fh_window_busy(fh_host *h, uint32_t uid) {
    int i = slot_of_uid(h, uid);
    return i >= 0 && h->slot[i].t != NULL && tab_async_busy(h->slot[i].t) && !tab_async_done(h->slot[i].t);
}

int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len) {
    int i = slot_of_uid(h, uid);
    if (i < 0 || (kind != TAB_WSE_WIN_MSG && kind != TAB_WSE_WIN_CLOSED && kind != TAB_WSE_PORT_MSG
                  && kind != TAB_WSE_EXT_MSG))
        return -1;
    tab_page pg;
    memset(&pg, 0, sizeof pg);
    settle_frame(h, i);
    if (h->slot[i].t == NULL) return -1;
    int ok = (tab_ws_event(h->slot[i].t, id, kind, 0, data, len, &pg) == TAB_OK);
    if (ok) frame_result(h, i, &pg);
    tab_page_free(&pg);
    return ok ? 0 : -1;
}
