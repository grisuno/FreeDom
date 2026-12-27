#ifndef FREEDOM_FRAME_HOST_H
#define FREEDOM_FRAME_HOST_H

#include <stddef.h>
#include <stdint.h>

#include "tab.h"
#include "js_geom.h"
#include "page_view.h"

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * frame_host -- trusted-parent side of iframes: one confined worker tab per frame, messages
 * routed with frame_broker. See spec/frame_broker.md section 4.
 */

#define FH_MAX_DEPTH 8     /* nested deliveries handled inside one call; the rest waits for a tick */
#define FH_POLL_MS   50    /* fh_tick's answer while a background frame load is in flight */

typedef struct fh_host fh_host;

/* Delivers a routed message ("senderOrigin\nrelation\nJSON") into the TOP document. */
typedef void (*fh_top_msg_fn)(void *ctx, const char *data, size_t len);

/* top_url: the trusted top document; fetch/fetch_ctx: the page's policy-gated subresource fetcher
 * (used for the frame document and handed to each frame worker for its own XHR/fetch). NULL on OOM
 * or bad args. */
fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx,
                fh_top_msg_fn top_msg, void *top_ctx);

/* on != 0: each FRAME_OPEN loads its frame on a background thread and fh_tick integrates it
 * (spec/frame_broker.md section 4); the window turns it on, the headless export keeps loads
 * synchronous. Set before the first fh_apply_top. */
void fh_set_async(fh_host *h, int on);
/* The page's own policies and Referrer Policy, copied: they rule the frames it embeds. 0, or -1 (no memory: no
 * frame loads). */
int fh_set_policy(fh_host *h, const char *csp, int rpolicy);

/* The jar behind each frame's document.cookie (sf_document_cookie); NULL = none. */
void fh_set_cookie_jar(fh_host *h, tab_cookie_fn fn);

/* Each frame worker's video-frame decoder (tab_set_media_decoder); NULL = none. Set before the
 * first fh_apply_top. */
/* Who shapes each frame's canvas text (tab_set_text); NULL = nobody. */
void fh_set_text(fh_host *h, tab_text_fn fn);

/* Lays out the frame document `view` in the box of the <iframe src> `src` for a script that measures while it loads
 * (spec/js_geom.md 11); view NULL = only the box, in out->view_w/h. 0, or -1 when nobody can tell. Runs on the frame's
 * loading thread. */
typedef int (*fh_layout_fn)(void *ctx, const char *src, const pv_view *view, jg_table *out);
void fh_set_layout(fh_host *h, fh_layout_fn fn, void *ctx);
void fh_set_media_decoder(fh_host *h, tab_media_fn fn, tab_pcm_fn pcm);

/* The user's WebExtensions (spec/webext.md): each frame document gets the content scripts whose
 * entry says all_frames. s must outlive the host; NULL = none. Set before the first fh_apply_top. */
struct wxs_store;
void fh_set_extensions(fh_host *h, const struct wxs_store *s);

/* How the painter names a frame: "3.1:https://…", the tokens its <iframe>s carry (data-fzf) from the
 * tab's page down, so two frames of one address stay two (spec/frame_broker.md section 14). Every
 * `url` below takes such a name; a bare URL is the first frame loaded from it. fh_name_url is the
 * address in a name, borrowed. */
const char *fh_name_url(const char *name);

/* Each frame worker's MediaSource engine (spec/mse.md): `open` wires one to a worker about to load
 * and returns it (NULL = that frame has none; may run on a frame's loading thread); `close` ends it
 * when the frame goes away. The host never looks inside. Set before the first fh_apply_top. */
typedef void *(*fh_engine_open)(tab *t);
typedef void (*fh_engine_close)(void *engine);
void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close);

/* The engine of the frame loaded from url, NULL = none; and the i-th live frame's, i in
 * [0, FBK_MAX_FRAMES). Valid until the frame goes away. */
void *fh_frame_engine(const fh_host *h, const char *url);
void *fh_engine_at(const fh_host *h, int i);

/* Closes every frame worker and frees the host; a frame still loading is abandoned (its thread
 * closes its own worker when it ends), never waited for. Idempotent on NULL. */
void fh_free(fh_host *h);

/* Processes the frame ops (kinds FRAME_OPEN/CLOSE/POST) among page->ws of the TOP document; other
 * kinds are ignored. */
void fh_apply_top(fh_host *h, const tab_page *page);

/* Advances every frame's virtual clock by elapsed_ms and processes what they posted. Returns the
 * smallest pending frame timer in ms, or -1 when none. */
int fh_tick(fh_host *h, int elapsed_ms);

/* The painter's layout of the frame at url, as geometry for that frame's JS (spec/frame_broker.md
 * section 9): copied and delivered before the frame's next tick, only when it changed. Returns 1
 * when queued, 0 when identical to the last one, -1 when no live frame has that url. */
int fh_set_geometry(fh_host *h, const char *url, const jg_table *g);

/* Number of live frame workers (excludes the top). */
int fh_count(const fh_host *h);

/* The window uids of the live frames (the top excluded, frames without one skipped), up to cap;
 * returns how many were written. */
size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap);

/* Painting (spec/frame_broker.md section 5). The document of the frame loaded from `url`, as its
 * confined worker last built it (NULL when no live frame has that URL); *t_out (optional) is that
 * worker, which decodes the frame's own images. Both stay owned by the host and are valid until the
 * next fh_apply_top/fh_tick/fh_free. */
const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out);

/* The stream the markup of the frame loaded from `url` names (spec/video_pick.md), NULL = none. */
const char *fh_frame_video(const fh_host *h, const char *url);
/* The policies of that frame's document (csp_match.h), NULL = none. */
const char *fh_frame_csp(const fh_host *h, const char *url);

/* --- frames as windows (spec/frame_broker.md section 6) --- */

/* Hands out a window uid for a frame that just loaded (0 = none). */
typedef uint32_t (*fh_uid_fn)(void *ctx);
/* Called after every operation of frame `uid` with its result page (WIN_* ops, window.open targets,
 * refused opens); page == NULL when the frame went away. Must only record: never call back into
 * the host. url is the frame's URL. */
typedef void (*fh_win_fn)(void *ctx, uint32_t uid, const char *url, const tab_page *page);

void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx);

/* The uid of the live frame loaded from url, or 0. */
uint32_t fh_frame_uid(const fh_host *h, const char *url);

/* The URL of live frame uid, or NULL. */
const char *fh_window_url(const fh_host *h, uint32_t uid);

/* The tab of live frame uid (borrowed), or NULL. */
tab *fh_window_tab(const fh_host *h, uint32_t uid);

/* A user click on node inside frame uid (a gesture). 0, or -1 for an unknown frame / dead worker. */
int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node);
/* fh_window_click with the point in the frame's viewport (CSS px). */
int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y);

/* Pointer events on node inside frame uid at frame-local (client_x, client_y): `types` is the
 * comma-separated sequence one user action fires ("pointerdown,mousedown"; spec/js_dom.md 7d).
 * 0, or -1 for an unknown frame / dead worker. */
int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types,
                    int client_x, int client_y, int button);

/* One key typed while frame uid holds the keyboard: to its document.activeElement (keydown,
 * keypress, keyup; a text control edits itself). text is the character typed, "" for a named key.
 * 0, or -1 for an unknown frame / dead worker. */
int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text);

/* Delivers a parent-routed event (TAB_WSE_WIN_MSG / TAB_WSE_WIN_CLOSED / TAB_WSE_PORT_MSG) into
 * frame uid. 0 / -1. */
int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len);

/* 1 while frame uid is still running a job: an event delivered now would wait for it. */
int fh_window_busy(fh_host *h, uint32_t uid);

/* Validates the MessagePort ends a message transfers from window `from` to window `to`
 * ("gid:side,..." of len bytes) and writes the accepted ones (same grammar, NUL-terminated) to out.
 * Returns the length written (0 = none). Without a hook every transferred port is dropped. */
typedef size_t (*fh_port_fn)(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,
                             char *out, size_t cap);

/* top_uid is the window uid of the top document (frames get theirs from the uid hook). */
void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid);

/* Changes whenever any frame view appears, is replaced or goes away: repaint the frames then. */
unsigned fh_generation(const fh_host *h);

/* Every frame's console.* output and uncaught exceptions, in arrival order, append-only (spec/
 * frame_broker.md section 7). An entry without a source location carries the frame URL as file.
 * Lines survive their frame and live until fh_free. NULL when h is NULL. */
struct fb_buffer;
const struct fb_buffer *fh_console(const fh_host *h);

#endif /* FREEDOM_FRAME_HOST_H */
