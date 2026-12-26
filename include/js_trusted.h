#ifndef FREEDOM_JS_TRUSTED_H
#define FREEDOM_JS_TRUSTED_H

#include <stddef.h>

#include "js_dom.h"
#include "js_sandbox.h"
#include "web_storage.h"

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * js_trusted — the page-script surfaces that exist ONLY for a trusted host
 * (allow.conf AND js.conf): window.open (noopener), WebSocket and the in-memory
 * localStorage. Kept apart from js_dom so the "trusted only" contract lives in one
 * auditable place: the worker installs these solely when the load was granted net,
 * and the confined worker still never touches a socket or the disk -- every one of
 * them only RECORDS operations for the trusted parent. See spec/js_dom.md 7e-7f and
 * spec/web_storage.md.
 */

/* Installs window.open for a TRUSTED host (allow.conf AND js.conf) only (plan B4c).
 * noopener semantics: it returns null (no cross-window reference, so no same-origin
 * channel) and only records up to 4 raw targets per operation for the parent, which
 * gates each like a navigation and honours it on a user gesture only. Untrusted
 * pages never get it (typeof open === 'undefined'). */
jd_status jt_enable_open(js_context *ctx);

/* Replaces the synthetic IntersectionObserver with a REAL one for a TRUSTED host
 * (spec/js_observers.md): it measures each target's laid-out rect (js_geom) against the
 * real viewport plus rootMargin and notifies on every change of state. Untrusted pages
 * keep the synthetic always-intersecting observer and never see geometry. */
jd_status jt_enable_observers(js_context *ctx);

/* The parent installed a new geometry table (layout or scroll changed): re-evaluates
 * every observed target and fires a window 'scroll' event when the scroll moved. A
 * no-op when jt_enable_observers was never called. Bounded by JT_IO_MAX targets. */
jd_status jt_geometry_changed(js_context *ctx);

/* Marks the <iframe> elements added since the last scan and queues their opens and closes. Before a view is derived,
 * so the view that travels with an open already has the frame's box (spec/frame_broker.md 12). */
void jt_scan_frames(js_context *ctx);

/* The width this document is about to be laid out at, for innerWidth/matchMedia of the load's own
 * scripts (the first geometry table only exists after them). Trusted page only. */
jd_status jt_viewport_hint(js_context *ctx, int width, int height);   /* height 0 = normalized */

/* Drains the recorded window.open targets as "token\turl\n" lines (token 0 = noopener, url
 * "" = about:blank), or NULL when none. */
char *jt_take_opens(js_context *ctx);

/* --- WebSocket (spec/js_dom.md 7f): trusted host only --- */

#define JT_WS_MAX          8                               /* sockets per page */
#define JT_WS_MAX_OPS      64                              /* ops per response */
#define JT_WS_MAX_UPLOAD   ((size_t)(64u * 1024u * 1024u)) /* one JT_WS_FORM_MULTIPART, beside JT_WS_MAX_BYTES */
#define JT_WS_MAX_BYTES    ((size_t)(4u * 1024u * 1024u))  /* op payload per response */

typedef enum jt_ws_kind {
    JT_WS_OPEN = 1,       /* data = absolute wss:// URL */
    JT_WS_SEND_TEXT = 2,  /* data = UTF-8 text */
    JT_WS_SEND_BIN = 3,   /* data = raw bytes */
    JT_WS_CLOSE = 4,      /* data empty */
    /* Frame traffic (spec/frame_broker.md) rides the same parent-mediated queue. */
    JT_WS_FRAME_POST = 5, /* id: -1 parent, -2 top, >0 child token; data "targetOrigin\nports\nJSON" */
    JT_WS_FRAME_OPEN = 6, /* id: child token; data = absolute https URL of the <iframe src> */
    JT_WS_FRAME_CLOSE = 7, /* id: child token; the <iframe> left the document or changed src */
    /* Script-opened windows (spec/popup_link.md): id 0 = my opener / myself, >0 = popup token. */
    JT_WS_WIN_POST = 8,   /* data "targetOrigin\nports\nJSON" */
    JT_WS_WIN_CLOSE = 9,  /* id 0: window.close(); >0: popup.close() */
    JT_WS_WIN_FOCUS = 10, /* id: popup token (0: the opener) */
    JT_WS_WIN_NAV = 11,   /* data: raw URL (popup.location = u / opener.location = u) */
    /* MessagePort ends living in another window (spec/msg_port.md) */
    JT_WS_PORT_POST = 12, /* data "gid:side\nports\nJSON" */
    JT_WS_PORT_CLOSE = 13, /* data "gid:side" */
    JT_WS_FORM_POST = 14,  /* data "action\nurlencoded body" (spec/form.md) */
    JT_WS_CLIPBOARD = 16,  /* data: text for the clipboard (spec/js_clipboard.md); 15 is not a page's */
    JT_WS_ADDONS = 17,     /* data: one addon_api request (spec/ext_prompt.md) */
    JT_WS_FILES = 18,      /* id: an <input type=file>; data "?0|1\naccept": open the panel, "=label": what it shows (spec/js_blob.md) */
    JT_WS_FORM_MULTIPART = 19, /* data "action\n" and a multipart/form-data body, bytes */
    JT_WS_FULLSCREEN = 21, /* "1" or "0" (spec/fullscreen.md) */
    JT_WS_FACES = 20       /* data: the @font-face of a FontFace given as bytes (spec/webfont.md 10) */
} jt_ws_kind;

typedef struct jt_ws_op {
    int    kind;          /* jt_ws_kind */
    int    id;            /* page-local socket id */
    char  *data;          /* owned, NUL-terminated (binary may contain NULs) */
    size_t len;
} jt_ws_op;

typedef enum jt_ws_event_kind {
    JT_WSE_OPEN = 1, JT_WSE_TEXT = 2, JT_WSE_BINARY = 3, JT_WSE_CLOSE = 4, JT_WSE_ERROR = 5,
    JT_WSE_FRAME_MSG = 6, /* data "senderOrigin\nrelation\nports\nJSON"; relation p|t|c<token> */
    JT_WSE_WIN_MSG = 7,   /* data "senderOrigin\nrelation\nports\nJSON"; relation o|w<token> */
    JT_WSE_WIN_CLOSED = 8, /* id: popup token that closed, or 0 when the opener is gone */
    JT_WSE_PORT_MSG = 9,  /* data "gid:side\nports\nJSON": side is the RECEIVING end */
    JT_WSE_ADDONS = 11,   /* data: an answer to a JT_WS_ADDONS request (spec/ext_prompt.md) */
    JT_WSE_FULLSCREEN = 13, /* id: request, 0 = taken back; data "1" or "0" */
    JT_WSE_FILES = 12     /* id: the control; data: file_grant lines, empty = the panel was cancelled */
} jt_ws_event_kind;

/* Installs the script-opened window surface for a TRUSTED page (spec/popup_link.md): window.open
 * returning a WindowProxy (postMessage/close/closed/focus/location), window.close(), and, when
 * has_opener, window.opener. Must run after jt_enable_frames (it chains the event hook). The
 * worker only records ops; the parent links the windows and routes every message. */
jd_status jt_enable_windows(js_context *ctx, int has_opener);

/* Installs window.parent/window.top, iframe.contentWindow and cross-window postMessage for a
 * trusted page. frame_id is 0 for the top document and >0 for a document the parent loaded into
 * an iframe (then parent/top are proxies; in the top document both are the window itself). The
 * worker only records ops; the parent routes with frame_broker and re-checks every origin. A
 * same-origin frame's window is its own realm (js_install_realms; spec/js_sandbox.md 7c). */
jd_status jt_enable_frames(js_context *ctx, int frame_id);

/* Installs the WebSocket constructor (trusted host only). The worker never opens a
 * socket: the object records operations for the parent (jt_take_ws). */
jd_status jt_enable_ws(js_context *ctx);

/* Drains up to cap recorded operations into ops (each data owned; release with
 * jt_ws_ops_free). Returns the count. Operations past JT_WS_MAX_OPS/JT_WS_MAX_BYTES
 * are dropped and their socket is errored+closed on the page side. */
size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap);
void   jt_ws_ops_free(jt_ws_op *ops, size_t n);

/* Delivers a socket event from the parent: data enters JS as a VALUE (a string for
 * text, an ArrayBuffer for binary, the reason for close), never as source. Returns 1
 * when a live socket with that id received it. */
int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len);

/* --- localStorage and sessionStorage kept by the parent (spec/web_storage.md): trusted host only --- */

/* Replaces both areas with empty stores the parent can seed and poll. Writes mark a store
 * dirty; one past WST_QUOTA throws QuotaExceededError. Only for an allow.conf AND js.conf host. */
jd_status jt_enable_storage(js_context *ctx);

/* Seeds an area from the parent's snapshot (web_storage wire format; pairs enter JS as VALUES).
 * An invalid snapshot seeds nothing. */
jd_status jt_seed_storage(js_context *ctx, wst_area area, const char *blob, size_t len);

/* When the store changed since the last call, returns 1 with an owned snapshot of
 * the whole store in *out (length *len) and clears the dirty bit; 0 otherwise. */
int jt_take_storage(js_context *ctx, wst_area area, char **out, size_t *len);

/* Dedicated Worker for a trusted (allow∩js) page (spec/js_dom.md 7i): each worker
 * runs in its own realm (js_install_realms) of this context's runtime, inside the
 * same confined process and budget. ctx NULL => JD_ERR_NULL_ARG. */
jd_status jt_enable_worker(js_context *ctx);

#endif /* FREEDOM_JS_TRUSTED_H */
