#ifndef FREEDOM_TAB_H
#define FREEDOM_TAB_H

#include "mse_wire.h"
#include "input_queue.h"
#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#include "freebug.h"
#include "js_geom.h"
#include "page_view.h"
#include "scroll_req.h"
#include "web_storage.h"

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * tab — a long-lived, sandboxed per-tab worker process.
 *
 * Tab isolation, evolved from the one-shot renderer: each tab is its own forked
 * child, confined with Landlock (no filesystem) + seccomp-bpf before it touches
 * any remote content. The child parses untrusted HTML, builds the inert DOM, and
 * runs untrusted JavaScript in-process against that DOM (js_sandbox + js_dom +
 * js_env, all inside the confinement). The parent never parses or executes the
 * hostile bytes; it drives the child over a private pipe protocol and survives a
 * child crash/exploit, reporting TAB_ERR_DEAD instead of dying.
 *
 * The QuickJS / Lexbor backends stay fully encapsulated (no backend type here).
 * See spec/tab.md for the full contract.
 */

typedef enum tab_status {
    TAB_OK = 0,
    TAB_ERR_NULL_ARG,
    TAB_ERR_SPAWN,     /* pipe()/fork() failed */
    TAB_ERR_CONFINE,   /* child could not confine itself (fail closed) */
    TAB_ERR_IO,        /* IPC framing failure */
    TAB_ERR_TOO_LARGE, /* request/response exceeded the size cap */
    TAB_ERR_DEAD,      /* child is not alive (crashed, killed, or closed) */
    TAB_ERR_RENDER,    /* HTML parse / DOM build failed in the child */
    TAB_ERR_SCRIPT,    /* internal failure running the script (not a JS exception) */
    TAB_ERR_OOM,
    TAB_ERR_BUSY       /* an asynchronous job is already in flight */
} tab_status;

/* Opaque parent-side handle to a tab worker. */
typedef struct tab tab;

/* Inert result of loading a page: title + extracted text + structured display
 * list (all owned). text is kept for headless/plain output; view carries the
 * inline runs (headings, links, block breaks) the GUI lays out and paints. */
/* One history operation the page's JS performed (spec/js_dom.md 7e): pushState
 * (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL
 * the parent re-validated against the page URL. Owned by the tab_page. */
typedef struct tab_hist_op {
    int   replace;
    char *url;
} tab_hist_op;

/* One WebSocket operation a trusted page's JS recorded (spec/js_dom.md 7f); the
 * trusted parent owns the socket. Kinds mirror jd_ws_kind. Owned by the tab_page. */
typedef enum tab_ws_kind {
    TAB_WS_OPEN = 1, TAB_WS_SEND_TEXT = 2, TAB_WS_SEND_BIN = 3, TAB_WS_CLOSE = 4,
    /* frame traffic on the same parent-mediated queue (spec/frame_broker.md); mirrors jt_ws_kind */
    TAB_WS_FRAME_POST = 5, TAB_WS_FRAME_OPEN = 6, TAB_WS_FRAME_CLOSE = 7,
    /* script-opened windows (spec/popup_link.md); mirrors jt_ws_kind */
    TAB_WS_WIN_POST = 8, TAB_WS_WIN_CLOSE = 9, TAB_WS_WIN_FOCUS = 10, TAB_WS_WIN_NAV = 11,
    /* transferred MessagePort ends (spec/msg_port.md); mirrors jt_ws_kind */
    TAB_WS_PORT_POST = 12, TAB_WS_PORT_CLOSE = 13,
    TAB_WS_FORM_POST = 14,  /* "action\nurlencoded body": the page submitted a POST form (spec/form.md) */
    TAB_WS_EXT_MSG = 15,    /* id = extension index, data one ext_msg wire message (spec/ext_background.md);
                             * kept for any page, but only for an extension this load was given */
    TAB_WS_CLIPBOARD = 16,  /* data: text for the clipboard; the parent checks the gesture (spec/js_clipboard.md) */
    TAB_WS_ADDONS = 17,     /* id: request, data: one addon_api request (spec/ext_prompt.md) */
    TAB_WS_FILES = 18,      /* id: <input type=file>; "?0|1\naccept" or "=label" (spec/js_blob.md) */
    TAB_WS_FORM_MULTIPART = 19, /* "action\n" + a multipart/form-data body */
    TAB_WS_FACES = 20,      /* data: @font-face blocks this response shows first (spec/webfont.md) */
    TAB_WS_FULLSCREEN = 21  /* id: request, data: "1" enter, "0" leave (spec/fullscreen.md) */
} tab_ws_kind;

typedef enum tab_ws_event_kind {
    TAB_WSE_OPEN = 1, TAB_WSE_TEXT = 2, TAB_WSE_BINARY = 3, TAB_WSE_CLOSE = 4, TAB_WSE_ERROR = 5,
    TAB_WSE_FRAME_MSG = 6,  /* data "senderOrigin\nrelation\nports\nJSON": a message the parent routed in */
    TAB_WSE_WIN_MSG = 7,    /* same shape, between script-opened windows (relation o|w<token>) */
    TAB_WSE_WIN_CLOSED = 8, /* id: the popup token that closed, or 0: the opener is gone */
    TAB_WSE_PORT_MSG = 9,   /* data "gid:side\nports\nJSON" for the receiving end */
    TAB_WSE_EXT_MSG = 10,   /* id = extension index, data one ext_msg wire message: to that
                             * extension's code in the page (any page), or to its background */
    TAB_WSE_ADDONS = 11,    /* id: request (0 = a change), data: the answer (spec/ext_prompt.md) */
    TAB_WSE_FILES = 12,     /* id: the control, data: tab_grant_file lines ("" = cancelled) */
    TAB_WSE_FULLSCREEN = 13 /* id: request (0 = the window took the screen back), data: "1" or "0" */
} tab_ws_event_kind;

typedef struct tab_ws_op {
    int    kind;
    int    id;
    char  *data;   /* NUL-terminated; binary may contain NULs (use len) */
    size_t len;
    int    injected;   /* TAB_WS_EXT_MSG: the parent injected this extension into the document (spec/ext_inject.md) */
} tab_ws_op;

#define TAB_MAX_OPENS 4u   /* window.open targets kept per operation */

/* A storage snapshot (web_storage wire format); blob NULL = none. */
typedef struct tab_stored { char *blob; size_t len; } tab_stored;

typedef struct tab_page {
    char    *title;     /* NUL-terminated; may be NULL */
    size_t   title_len; /* excludes the trailing NUL */
    char    *text;      /* NUL-terminated; may be NULL */
    size_t   text_len;
    pv_view *view;      /* owned display list; may be NULL */
    /* 1 when a lazy tick (tab_set_lazy_ticks) found the document untouched since the last
     * view the worker sent: title/text/view are then NULL and the caller keeps what it has
     * (tab_page_keep_view). Everything else in the page is filled as usual. */
    int      unchanged;
    /* JS-requested navigation (Hito 20e): a resolved, policy-gated https/file target
     * the page's JS asked to navigate to (location.href= / assign / replace / reload),
     * or NULL when none. nav_replace mirrors location.replace (history semantics). The
     * parent already gated the worker's raw request with ln_resolve; the caller still
     * drives it through the normal load path, re-applying ALL network policy. */
    char    *nav_url;
    int      nav_replace;
    int      nav_quiet;        /* nav_url goes without a Referer (a noreferrer link a script clicked) */
    /* The fragment (without '#', may be "") when the request carried one (spec/anchor.md
     * 3b): location.hash= / href='#x' alone gives nav_fragment with nav_url NULL; a request
     * for another document gives both (nav_url then ends in "#" nav_fragment). The caller
     * decides whether it is THIS document's fragment. Owned; freed by tab_page_free. */
    char    *nav_fragment;
    /* 1 when a click handler called preventDefault() (mutation replies to tab_click only):
     * the caller must not follow the clicked link (HTML 4.6.4 activation behavior). For a
     * "hostkey" event: 1 = a handler cancelled the key, 2 = a focused text control took it; either
     * way the window does not run its own action (scroll, shortcut) for that key. */
    int      default_prevented;
    /* Console output (console.* calls + any uncaught script exception) captured
     * while loading the page, for the Freebug devtools. Owned; drained from the
     * worker. Empty when JS did not run. Release via tab_page_free. */
    fb_buffer console;
    /* Smallest pending JS timer delay in ms (2026-07-11), or -1 when none. The
     * trusted parent schedules the next tab_tick from it (the worker has no push
     * channel and no real clock: the virtual timer clock only advances when the
     * parent says so -- anti-fp, and a compromised worker cannot busy-wake). */
    int      next_timer_ms;
    /* History operations the page's JS performed during this operation, in order,
     * and the net history.back/forward/go delta it requested. Same-origin by
     * construction: the parent drops any op whose URL fails url_history_target
     * against the page URL. Owned; freed by tab_page_free. */
    tab_hist_op *hist;
    size_t       nhist;
    int          hist_go;
    /* window.open targets (trusted host only, noopener): resolved and gated like a
     * navigation, and kept ONLY for a user-gesture operation (click, DOM/mouse event)
     * -- a load or a timer cannot open windows. Owned; freed by tab_page_free. */
    char       **open_urls;   /* "" = about:blank */
    int          open_tokens[TAB_MAX_OPENS]; /* parallel: the WindowProxy token (0 = noopener, -1 = noreferrer too) */
    size_t       nopen;
    /* WindowProxy tokens whose open was refused (no gesture, gate): the caller sends each one
     * TAB_WSE_WIN_CLOSED so `popup.closed` is true, like a blocked popup (spec/popup_link.md). */
    int          open_dropped[TAB_MAX_OPENS];
    size_t       ndropped;
    /* WebSocket operations (trusted load only; empty otherwise), in order. The caller
     * opens/sends/closes the real connection under the full network policy. */
    tab_ws_op   *ws;
    size_t       nws;
    /* The page's whole localStorage / sessionStorage (by wst_area) when it changed during this operation (trusted
     * load only), a web_storage snapshot already validated with wst_decode_check;
     * NULL when unchanged or untrusted. Owned; freed by tab_page_free. */
    tab_stored   storage[WST_AREAS];
    /* The scroll the page's script requested during this operation (spec/scroll_req.md),
     * range-checked by srq_decode; scroll.kind == SRQ_NONE when none. For SRQ_ELEMENT,
     * scroll_handles holds the target's subtree then the elements after it (scroll.n
     * handles, scroll.nsub of them the subtree; anc_collect shape). Owned. */
    srq_req      scroll;
    dom_node_id *scroll_handles;
    /* The document's focused element (DOM_NODE_NONE when the body has it): the window gives the
     * keyboard to the control it paints for it. Page data: a handle to look up, nothing more. */
    dom_node_id  focus_node;
} tab_page;

/* Result of evaluating script: the value, or a JS error message. */
typedef struct tab_eval_result {
    char  *value;        /* owned; NUL-terminated; may be NULL */
    size_t value_len;
    int    is_exception; /* nonzero if value holds a JS error message, not a value */
    /* console.* output produced by THIS evaluation (Freebug REPL transcript).
     * Owned; release via tab_eval_result_free. */
    fb_buffer console;
} tab_eval_result;

/* Pixels of a decoded image, produced inside the confined worker. data is owned
 * and holds premultiplied ARGB32 (Cairo's CAIRO_FORMAT_ARGB32 layout: bytes
 * B,G,R,A; stride == width*4). data == NULL means the worker could not decode the
 * bytes (not a PNG, corrupt, or out of bounds): the caller shows the placeholder. */
typedef struct tab_image {
    uint32_t width;
    uint32_t height;
    uint32_t stride;
    uint8_t *data;
    size_t   data_len;  /* stride * height when data != NULL, else 0 */
    uint32_t scale;     /* device px per CSS px, 1..IMG_MAX_SCALE (img_pixels.scale) */
    uint32_t ratio_only;   /* 0 or 1 (img_pixels.ratio_only) */
} tab_image;

#define TAB_MAX_INPUT ((size_t)(32u * 1024u * 1024u))

/* Worker process entry. tab_open forks AND re-execs this same binary so the worker
 * inherits none of the parent's address space (no other tabs' content, fresh ASLR).
 * Call tab_worker_dispatch(argc, argv) as the FIRST thing in main(): if argv is the
 * internal "--tab-worker <rfd> <wfd>" invocation it runs the confined worker loop on
 * those pipe fds and never returns (_exit); otherwise it returns and main() proceeds
 * normally. Because the worker re-execs /proc/self/exe, EVERY binary that links tab
 * and reaches tab_open (the app and the test harness) must call this first. */
void tab_worker_dispatch(int argc, char **argv);

/* Pure validator of the worker handoff arguments (the security-relevant surface of
 * the exec): returns nonzero and writes the two fds iff argv is exactly
 * "<prog> --tab-worker <rfd> <wfd>" with both fds non-negative decimal integers
 * within a sane bound. No side effects; fail-closed (any malformation => 0). */
int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd);

/* Spawns and confines a tab worker. On TAB_OK, *out must be released with
 * tab_close. Returns TAB_ERR_CONFINE if the child could not sandbox itself. */
tab_status tab_open(tab **out);

/* Starts one idle, confined worker in advance so the next tab_open does not wait for fork +
 * exec + sandbox setup (spec/tab.md "Worker de repuesto"). Idempotent; best-effort (a failed
 * spawn just means tab_open spawns on demand). The spare has received no content. */
void tab_prewarm(void);

/* 1 while a spare worker is waiting for the next tab_open. */
int tab_prewarmed(void);

/* Process id of that spare, 0 when there is none (diagnostics and tests). */
int tab_prewarmed_pid(void);

/* Kills and reaps the spare, if any. Safe to call when there is none. */
void tab_shutdown_spare(void);

/* Subresource (XMLHttpRequest/fetch) network bridge. The confined worker has no network;
 * when the page's script issues an XHR/fetch the worker proxies the request to the parent,
 * which calls this callback to perform the policy-checked fetch (host blocklist/tracker
 * filter, realm routing, TLS-PQ) -- the worker never touches a socket.
 *   method/url: the request line; url is the RAW string from the page (the callback must
 *     resolve/validate it and refuse cross-policy targets). body/body_len: request body.
 *   On success return 0 and set *out_status (HTTP status), *out_body / *out_body_len
 *     (malloc'd response bytes, tab frees with free()), *out_ctype (malloc'd Content-Type,
 *     may be NULL). Return non-zero to refuse (the page's XHR gets status 0, empty body).
 * The callback runs on the thread calling tab_load_full, synchronously, once per request. */
typedef int (*tab_fetch_fn)(void *ctx, const char *method, const char *url,
                            const char *body, size_t body_len,
                            int *out_status, char **out_body, size_t *out_body_len,
                            char **out_ctype);

/* Shapes the text a trusted page draws on a canvas (cvt_layout, spec/canvas_text.md), on whatever
 * thread serves the operation. NULL (the default): canvas text draws nothing. */
struct cvt_req;
struct cvt_metrics;
typedef int (*tab_text_fn)(const struct cvt_req *q, const char *family, const char *text,
                           struct cvt_metrics *m, float **path);
void tab_set_text(tab *t, tab_text_fn fn);

/* Lays out the page as it stands while its load scripts run, for one that measures
 * (spec/js_geom.md 11). Fills out (finished) and returns 0, or non-zero to refuse. Runs on the thread
 * that serves the load; asked only on a load granted network. NULL (the default) = refused. */
typedef int (*tab_layout_fn)(void *ctx, const pv_view *view, jg_table *out);
void tab_set_layout(tab *t, tab_layout_fn fn, void *ctx);

/* Video frames for drawImage(video) on a trusted page (spec/media_frames.md): decodes the media
 * bytes the worker sends into bounded frames, in the trusted parent (mf_decode_media runs the
 * isolated decoder process). NULL (the default) = the worker gets no frames. */
struct mf_set;
typedef int (*tab_media_fn)(const uint8_t *bytes, size_t len, struct mf_set *out);
/* The sound of a file for decodeAudioData (spec/web_audio.md), the same way (mpc_decode_media). */
struct mpc_set;
typedef int (*tab_pcm_fn)(const uint8_t *bytes, size_t len, struct mpc_set *out);
void tab_set_media_decoder(tab *t, tab_media_fn fn, tab_pcm_fn pcm);

/* MediaSource (spec/mse.md): answers the worker's validated requests; called on whatever thread
 * serves the operation, only for a page the parent granted network to. NULL fn (the default): the
 * page's SourceBuffers cannot be created. The tab owns ctx: free_ctx (may be NULL) runs when the
 * last operation that could use it is over. */
typedef void (*tab_mse_fn)(void *ctx, const mw_req *q, mw_rep *rep);
void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *));

/* WebGL for trusted loads (spec/webgl.md): on = 1 serves the worker's command streams through
 * this tab's own isolated GPU process (spawned on first use, killed at every new load and at
 * close). exe = binary run with --gpu-process (NULL = fork without exec: tests only). Off by
 * default: the worker's getContext('webgl') then answers null. Returns 0, -1 on OOM. */
int tab_set_webgl(tab *t, int on, const char *exe);

/* on = 1: a trusted load may run its on<type>="..." attributes, because the response that delivered
 * the document admits them (csp_headers_inline_attr_ok). Off by default: they are removed. */
void tab_set_inline_handlers(tab *t, int on);

/* The Referrer-Policy header (rqm_rpolicy, 0 = none) the NEXT document came with, set before its load;
 * its <meta> wins (spec/req_meta.md). tab_referrer_policy: what rules the document it holds. */
void tab_set_referrer_policy(tab *t, int header);
int  tab_referrer_policy(const tab *t);

/* The frame this tab holds is sandboxed out of its origin, or a stranger stands between it and the address bar
 * (spec/cookie.md 5): said before it loads. */
void tab_set_standing(tab *t, int opaque, int apart);
int  tab_is_apart(const tab *t);
int  tab_is_opaque(const tab *t);

/* The policies the document came with (cspm_from_headers), copied; NULL = none. Enforced on a trusted load. Returns 0, or
 * -1 (no memory, over CSPM_LIST_MAX): do not load the document. */
int tab_set_csp(tab *t, const char *list);
/* The policies that rule the document loaded: those, and its own <meta> ones. Valid until the next load; NULL = none. */
const char *tab_csp(const tab *t);

/* on = 1: the caller runs the page's iframes itself (frame_host), so the worker must not fetch
 * each one a second time to look for a video (a one-time frame URL would be spent twice). */
void tab_set_live_frames(tab *t, int on);

/* Installs the subresource fetcher used for XHR/fetch (NULL clears it: requests are then
 * refused). fn/ctx must outlive any tab_load_full call that may trigger a subresource. */
void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx);

/* Inside a tab_fetch_fn call: the request headers the page attached to this XHR/fetch, already
 * filtered by rp_sanitize_request_headers ("Name: value\n" lines), or NULL when it set none.
 * Valid only for the duration of that call, on the calling thread; NULL anywhere else. */
const char *tab_inflight_request_headers(void);

/* Where the body a tab_fetch_fn just delivered finally came from (redirects followed). The fetcher
 * reports it on its thread; an iframe load takes it right after the call (owned, NULL = not reported)
 * so the frame's origin is the document's, not the requested one. */
void  tab_report_final_url(const char *url);
char *tab_take_final_url(void);

/* Inside a tab_fetch_fn call: reports the response header lines ("name: value\n", no Set-Cookie)
 * the page's XHR/fetch may read. Copied (bounded); the fetcher keeps ownership of `lines`. Outside
 * a fetcher call it is a no-op. */
void tab_report_response_headers(const char *lines);
/* For a caller that runs a tab_fetch_fn itself: watch before the call, take after it (owned; NULL when
 * the fetcher reported none). Same thread. */
void tab_watch_response_headers(void);
char *tab_take_response_headers(void);

/* Installs a served-stylesheet sink (NULL clears it): after the parent serves a
 * 2xx subresource whose content type is CSS, tab calls fn(url, body, len, ctype)
 * so the parent can retain the bytes (spec/webfont.md b3b feeds them to the
 * @font-face loader as extern sheets). url is the RAW worker-requested URL
 * (possibly relative: resolve it against the page yourself); only 2xx CSS
 * bodies arrive. Opaque and optional: the worker protocol is unchanged, and a
 * NULL sink changes nothing. fn/ctx must outlive the load. The bytes alias the
 * pipe buffer only for the call: copy what you keep. */
typedef void (*tab_css_sink_fn)(void *ctx, const char *url,
                                const char *body, size_t len,
                                const char *ctype);
void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx);

/* The fetcher the page's DEFERRED XHR/fetch run on (spec/subreq_async.md, "Fetcher estable y
 * abandono"). Contract: fn/ctx outlive every request in flight, the tab included -- a request may
 * be abandoned (never waited for) when the page navigates or the tab closes. Only with it do
 * deferred replies arrive past the load and on later ticks; without it (the default) every drain
 * waits for all of them, exactly as before. Call before the first load. The tab takes ctx:
 * free_ctx(ctx) (may be NULL) runs once the tab is closed AND its last abandoned request ended,
 * so the fetcher may use ctx until then. ctx describes ONE page: a tab reused for another page
 * sets a new one. */
void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *));

/* Grants/revokes page-JS network access (XMLHttpRequest/fetch) for the NEXT load. Set it
 * true ONLY when the page's host is in BOTH allow.conf AND js.conf (the sovereignty
 * boundary); false (default) keeps XHR/fetch undefined (Same-Origin-by-construction). */
void tab_set_net_allowed(tab *t, int allowed);

/* Lazy ticks (spec/tab.md, "Tick sin cambios"). Off by default: every tab_tick carries the
 * whole re-derived view. On: a tick that left the document untouched since the last view the
 * worker sent carries none (tab_page.unchanged) -- on a live page that is almost every tick.
 * The caller must then keep its current view. Safe against lost results: the parent only
 * asks for a lazy tick while the last view-carrying reply reached its caller. */
void tab_set_lazy_ticks(tab *t, int on);

/* For a caller that replaces its page with each tick's: when `next` is unchanged, moves the
 * title, text and view of `prev` into it (prev keeps none). No-op otherwise or on NULL. */
void tab_page_keep_view(tab_page *prev, tab_page *next);

/* Per-operation network time budget in ms for requests the worker issues AFTER the load
 * (default FC_TAB_OP_NET_BUDGET_MS; <= 0 restores it). Tests lower it. */
void tab_set_op_net_budget_ms(tab *t, int ms);

/* --- Asynchronous jobs (spec/tab.md "ticks asíncronos") -----------------------------------
 * A tick or a geometry publish can run on a background thread owned by the tab, so a slow
 * server answering a script's XHR does not freeze the window. At most ONE job is in flight;
 * the completion is signalled on tab_async_fd (readable). The pipe to the worker is a single
 * channel, so EVERY other worker call first waits for the job and DISCARDS its (now stale)
 * result. Everything the fetcher reads must therefore stay unchanged while tab_async_busy. */
int  tab_async_fd(tab *t);                       /* eventfd, -1 on failure */
tab_status tab_tick_async(tab *t, int elapsed_ms);   /* TAB_ERR_BUSY if a job is in flight */
tab_status tab_geometry_async(tab *t, const jg_table *g);
int  tab_async_busy(const tab *t);               /* running, or finished and not yet claimed */
int  tab_async_done(const tab *t);               /* a job is in flight and has finished (claim won't block) */
/* Delivers one input event as a background job (spec/input_queue.md), like tab_tick_async. Takes
 * in->value on success or failure past the argument checks; TAB_ERR_BUSY leaves it. Its result has
 * *was_tick == TAB_JOB_INPUT: a page, or for IQ_SUBMIT only default_prevented. */
#define TAB_JOB_INPUT 2
tab_status tab_input_async(tab *t, iq_item *in);

/* Joins the job and moves its result out. TAB_ERR_NULL_ARG when there is none to claim (it
 * was discarded by another call). *job_status is the operation's own status; `out` holds the
 * refreshed page only for a tick that returned TAB_OK. *was_tick tells the two kinds apart. */
tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick);

/* The session's cookie jar behind document.cookie (spec/cookie.md; sf_document_cookie): asked with
 * the parent's own URL of the page, the page of the tab it is in (NULL = itself) and, for a write, the assignment; malloc'd, NULL = none. Asked
 * only for a load granted network (allow.conf AND js.conf). Called from the thread running the
 * operation. NULL (default): document.cookie is "". */
#define TAB_MAX_COOKIES 65536u
typedef char *(*tab_cookie_fn)(const char *page_url, const char *top, const char *set);
void tab_set_cookie_jar(tab *t, tab_cookie_fn fn, const char *top);   /* top is copied */

/* Seeds localStorage or sessionStorage for the next load from the parent's in-memory store for
 * the page origin (and the tab) (web_storage snapshot, copied). Used only when the load is trusted
 * (net granted); NULL/0 clears it. See spec/web_storage.md. */
void tab_set_storage(tab *t, wst_area area, const char *blob, size_t len);

/* Grants/revokes external stylesheet fetches (<link rel=stylesheet>, Hito 27) for the
 * NEXT load. Independent of JS: derive it from the author-styles opt-in (caps.css in the
 * GUI, --author-css headless). With the grant, the worker requests each sheet through the
 * parent's fetcher under full network policy; the parent serves css-only loads as GET
 * exclusively (tab_subreq_permitted). Default 0: zero fetches, Privacy by Default. */
void tab_set_css_allowed(tab *t, int allowed);

/* Sets the render viewport width (px) used to evaluate @media width queries on the
 * NEXT load, so a responsive page selects the same breakpoint the paint width would
 * (the page is painted at this width). <= 0 restores the normalized default. The width
 * family (@media, vw) sees it; the height stays the normalized one. */
void tab_set_viewport_w(tab *t, int px);

/* As tab_set_viewport_w, with the window's real height too (vh, root percentages, height queries,
 * innerHeight while loading). The worker ignores it on a load without page network (untrusted). */
void tab_set_viewport(tab *t, int w, int h);

/* The window changed size: the loaded page's @media, vw and root percentages follow it from the next tick
 * on, whose reply carries the new view. TAB_ERR_BUSY while a job runs; a size it already has sends nothing. */
tab_status tab_resize(tab *t, int w, int h);

/* Marks the next load as an iframe document (id 1..15, the frame_broker id) so the worker installs
 * window.parent/top as message proxies; 0 (default) is a top document. Meaningful only for a
 * trusted load (net granted). */
void tab_set_frame_id(tab *t, int id);

/* The named windows an iframe document can reach (spec/frame_broker.md section 11): "<serial> <name>"
 * of the frame itself on the first line, then "p <serial> <name>" / "t <serial> <name>" for the frames of its parent / of the
 * top document. Copied; sent with the next trusted load. NULL or over TAB_MAX_FRAME_NAMES => none. */
#define TAB_MAX_FRAME_NAMES 8192
void tab_set_frame_names(tab *t, const char *names);

/* on != 0: the NEXT loads of this worker are a script-opened window with a live opener, so a
 * trusted page gets window.opener (spec/popup_link.md). Survives navigations until turned off. */
void tab_set_has_opener(tab *t, int on);

/* The user's identity override (idn_serialize text, spec/identity.md) for the NEXT loads: the
 * worker applies it to navigator and, for a trusted host with a fixed place, installs
 * geolocation. "" / NULL (or a string that does not fit) is the normalized default. */
void tab_set_identity(tab *t, const char *serialized);

/* The WebExtension bundle (webext.h, wxs_bundle_for) for the NEXT load only: copied, sent with
 * that load and then dropped, so a bundle chosen for one URL never reaches another document.
 * NULL/0 or over WX_MAX_BUNDLE => none. The worker validates it whole (spec/webext.md). */
/* Lets the CURRENT document of the tab read one file the user picked (spec/js_blob.md): writes its line
 * for TAB_WSE_FILES at out and returns its length, 0 when refused. The next load forgets it. */
size_t tab_grant_file(tab *t, const char *path, char *out, size_t cap);
void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len);

/* Subresources the parent served for the LAST load (the worker's TAG_SUBREQ: XHR,
 * fetch, external scripts, ES modules): how many, and the total wall time the
 * worker spent blocked on them, in microseconds. A diagnostic (FREEDOM_PERF): it
 * separates "the page's JS is slow" from "the page waited on the network". */
void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us);

/* Where the worker spent the last load, in microseconds, by its own account: a diagnostic
 * (--dump-timings, spec/perf_trace.md), never an input to anything. */
typedef enum { TAB_PH_PARSE = 0, TAB_PH_STYLE, TAB_PH_SCRIPT, TAB_PH_VIEW, TAB_PH_N } tab_phase;
void tab_last_phases(const tab *t, uint64_t us[TAB_PH_N]);

/* Pure parent-side subresource gate (Zero Trust: decided from the PARENT's grants for
 * this load, never the worker's claims): net_allowed permits any well-formed method;
 * css_allowed alone permits exactly "GET"; a NULL/empty method or no grant is refused. */
int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);

/* Loads untrusted HTML into the tab: the child parses it, builds the inert DOM,
 * and arms a fresh JS context bound to that DOM. Replaces any previously loaded
 * page. On TAB_OK, *out is populated and must be released with tab_page_free. */
tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out);

/* As tab_load, but run_js carries the page's JS policy (rdp_caps.js): it selects
 * <noscript> handling in the built view (off => fallback shown, on => suppressed)
 * and is where allowlisted page-script execution will hook in (live-DOM milestone).
 * tab_load is tab_load_ex with run_js == 0. */
tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out);

/* As tab_load_ex, plus the page's URL, a distraction-free (reader) flag and the user's
 * color-scheme preference (prefers_dark). page_url (NULL allowed) backs the page JS's
 * real `location.*` AND is the trusted base that gates any JS-requested navigation
 * (ln_resolve): out->nav_url is set only to a resolved, policy-allowed target. reader
 * and prefers_dark are forwarded to pv_build_full: reader drops boilerplate
 * (<nav>/<header>/<footer>/<aside>); prefers_dark gates the author's
 * @media(prefers-color-scheme) rules (auto dark mode). tab_load_ex is tab_load_full
 * with page_url == NULL, reader == 0 and prefers_dark == 0. */
tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
                         int run_js, int reader, int prefers_dark, tab_page *out);

/* Dispatches an event on the loaded page's node_id. The worker fires any JS
 * handlers registered for that node and returns the re-derived view, so the
 * caller can repaint DOM mutations caused by the handler. On TAB_OK, *out is
 * populated and must be released with tab_page_free.
 * event_type is a JS event type string (e.g. "keydown", "input", "change").
 * key is the keyboard key value (may be NULL).
 * key_code is the numeric keyCode/key value.
 * value is the element's current value for input/change events (may be NULL).
 * event_type "hostkey" is one key from the user to document.activeElement (node_id may be
 * DOM_NODE_NONE): keydown/keypress/keyup, and the text control's edit with `input` as the default
 * action; value is the character typed ("" for a named key). */
tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const char *event_type,
                              const char *key, int key_code,
                              const char *value,
                              tab_page *out);

/* button of the last mouse event before the pointer leaves the page: the page's script sees -1, and
 * :hover ends without waiting for the next element's event. */
#define TAB_POINTER_LEFT_PAGE (-2)

/* Dispatches a mouse DOM event on the loaded page's node_id. The worker fires any JS
 * handlers registered for that node and returns the re-derived view.
 * event_type is a JS event type string (e.g. "mouseover", "mouseout", "mousemove",
 * "mouseenter", "mouseleave", "wheel").
 * client_x and client_y are viewport-relative coordinates.
 * button is the mouse button: -1 = none/move, 0 = left, 1 = middle, 2 = right.
 * On TAB_OK, *out must be released with tab_page_free. */
tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const char *event_type,
                              int client_x, int client_y, int button,
                              tab_page *out);

/* Reads a TAG_RESULT + TAG_VIEW response and populates *out. Returns TAB_OK on
 * success. Used internally by tab_mutation_request, tab_subreq, tab_dispatch_event. */
tab_status tab_read_view(tab *t, tab_page *out);

/* Dispatches a click event on the loaded page's node_id. The worker fires any JS
 * click handlers registered for that node and returns the re-derived view, so the
 * caller can repaint DOM mutations caused by the handler. On TAB_OK, *out is
 * populated and must be released with tab_page_free. */
tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out);

/* tab_click with the pointer's position in the page viewport (CSS px): the event is a MouseEvent
 * whose clientX/clientY/pageX/... carry it for a trusted page (allow.conf AND js.conf); any other
 * page sees 0, like the rest of its geometry (spec/js_geom.md). tab_click == tab_click_at(.., 0, 0). */
tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out);

/* Dispatches a submit event on the form that contains the element with node_id.
 * The worker walks up the DOM to find the enclosing <form>, fires any JS submit
 * handlers registered there, and returns 1 if the default action (form submission)
 * should proceed, 0 if preventDefault() was called. *prevented must be non-NULL.
 * Returns TAB_OK on success, TAB_ERR_* on transport/worker failure. */
tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented);

/* Advances the page's virtual timer clock by elapsed_ms (OP_TICK): the worker
 * fires every due setTimeout/setInterval callback (bounded rounds), re-derives
 * the view, and *out carries the refreshed page + the new next_timer_ms. The
 * caller schedules ticks from tab_page.next_timer_ms; the worker cannot wake
 * itself. Same ownership/error contract as tab_click. */
tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out);

/* Hands the page's laid-out geometry to its JS (spec/js_geom.md): the worker
 * aggregates it into ancestors and getBoundingClientRect/offset/client/scroll and
 * the viewport become real. Sent ONLY when the current page was loaded with net
 * granted (allow.conf AND js.conf); otherwise nothing is sent and TAB_OK is
 * returned (the page keeps its zeros). The worker re-checks the same condition.
 * g must be finished (jg_finish). */
tab_status tab_set_geometry(tab *t, const jg_table *g);

/* The parent went Back/Forward to entry index of the SAME document (a pushState
 * entry): the worker moves its history there, updates location, dispatches
 * popstate (+ hashchange) and re-derives the view like a click. */
tab_status tab_popstate(tab *t, int index, tab_page *out);

/* The indicated part of the loaded document for fragment (spec/anchor.md, OP_ANCHOR).
 * out->kind is an anc_kind; for ANC_ELEMENT out->handles holds the target's subtree in
 * preorder (out->nsub handles) followed by the elements after it, at most
 * ANC_MAX_HANDLES -- live DOM handles, the same ids the view carries. push_url (NULL or
 * "" for none) is the same-document URL the parent just pushed: a page with JS records
 * it in its own history, moves location and dispatches hashchange, and *page then
 * receives the re-derived view (release with tab_page_free); otherwise *page is empty.
 * A fragment of ANC_MAX_FRAGMENT bytes or more resolves to ANC_NONE without asking.
 * out must be released with tab_anchor_free (idempotent). */
typedef struct tab_anchor {
    int          kind;
    dom_node_id *handles;
    size_t       n, nsub;
    /* ANC_ELEMENT: the target's computed scroll-margin-top/bottom, px (spec/scroll_req.md). */
    double       margin_top, margin_bottom;
} tab_anchor;
tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                            tab_anchor *out, tab_page *page);
/* As tab_anchor_query; flags TAB_ANCHOR_REPLACE makes the page REPLACE its current
 * history entry with push_url instead of adding one (location.replace('#x'), a fragment
 * set while the document loads: spec/anchor.md 3b). */
#define TAB_ANCHOR_REPLACE 1u
tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
                               unsigned flags, tab_anchor *out, tab_page *page);
void tab_anchor_free(tab_anchor *a);

/* Delivers a WebSocket event the parent's connection produced (open, a text/binary
 * message of len bytes, close with code/reason, error) to the page and re-derives the
 * view like a click. Ignored by the worker unless the page was loaded trusted. */
tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
                        tab_page *out);

/* Evaluates untrusted JS in the tab's current context (sees the loaded DOM,
 * navigator/screen/performance, canvas/audio). A JS-level error is reported via
 * out->is_exception with TAB_OK; TAB_ERR_* is reserved for transport/worker
 * failures. On TAB_OK, *out must be released with tab_eval_result_free. */
tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out);

/* Decodes image bytes (PNG) inside the confined worker and returns the pixels to
 * the parent, which never decodes hostile image bytes itself. Independent of any
 * loaded page. bytes may be NULL only when len == 0. On TAB_OK, *out is populated
 * and must be released with tab_image_free; out->data == NULL means the worker
 * could not decode (caller shows the placeholder), which is not a transport error.
 * TAB_ERR_* is reserved for transport/worker failures. */
tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out);

/* Same contract as tab_decode_image, for an inline data: URI image (RFC 2397 base64
 * variant): data_url slices the base64 payload out of `data_url` (no allocation, no
 * network -- the bytes are already in the document); the confined worker base64-
 * decodes and format-decodes them, exactly like a fetched image. An unsupported or
 * malformed data: URI is not a transport error: *out stays zeroed, same as an
 * undecodable format, and the caller shows the placeholder. */
tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out);

/* Nonzero while the worker process is believed alive. */
int tab_alive(const tab *t);

/* The worker's process id (for monitoring), or -1. */
pid_t tab_child_pid(const tab *t);

/* While a load waits for the worker, cancelled(ctx) is polled (~10 Hz, on the loading thread):
 * nonzero kills the worker and the load fails. NULL disarms. */
void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx);

/* The page as its HTML and CSS make it, sent once before the first script runs when the scripts may
 * take long (spec/page_load.md). Called on the loading thread; takes title (may be NULL) and view. */
typedef void (*tab_preview_fn)(void *ctx, char *title, pv_view *view);
void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx);

/* tab_close without waiting: the worker is killed now, and whatever a background job still holds
 * is joined and freed on another thread. t is gone for the caller. */
void tab_dispose(tab *t);


/* Terminates the worker and frees the handle. Safe on NULL. */
void tab_close(tab *t);

/* Idempotent releasers for the result structs. Safe on NULL / zeroed structs. */
void tab_page_free(tab_page *p);
/* Forgets the windows p asked to open (a sandboxed frame, spec/frame_policy.md). */
void tab_page_drop_opens(tab_page *p);
void tab_eval_result_free(tab_eval_result *r);

/* The debugger (spec/debugger.md). With pause set and tab_set_breaks sent, the next load can be stopped: when
 * one of its scripts stops, pause runs on the thread that waits for the worker and returns the user's command
 * (dbg_core.h, malloc'd) or NULL to go on. It must return NULL at once on a thread that may not wait, and soon
 * after tab_debug_must_go(t) says so; poke is called when that starts. NULL pause = off. */
typedef char *(*tab_pause_fn)(void *ctx, struct tab *t, const char *state, size_t n);
typedef void (*tab_poke_fn)(void *ctx);
void tab_set_debugger(tab *t, tab_pause_fn pause, tab_poke_fn poke, void *ctx);
int  tab_debug_must_go(tab *t);
/* The breakpoints from now on (dbg_breaks_write). TAB_ERR_BUSY while a job runs: retry. */
tab_status tab_set_breaks(tab *t, const char *text, size_t n);
void tab_image_free(tab_image *img);

#endif /* FREEDOM_TAB_H */
