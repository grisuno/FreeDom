#ifndef FREEDOM_EXT_MSG_H
#define FREEDOM_EXT_MSG_H
/*
 * ext_msg (xm_) -- the parent's routing of WebExtension runtime messages between content
 * scripts and an extension's background (spec/ext_background.md). Pure: no I/O (the routing
 * steps allocate the message they produce).
 */
#ifdef __cplusplus
#error "Freedom is C11 only"
#endif

#include <stddef.h>
#include <stdint.h>

#define XM_MAX_MSG      (1u << 20)   /* bytes of one message's JSON */
#define XM_MAX_PENDING  256u         /* live requests, whole window */
#define XM_MAX_ID       9007199254740991ull   /* 2^53 - 1: a JS-safe integer */
#define XM_BG_UID       0u           /* the background is not a window: uid 0 + ext */
#define XM_MAX_PORTS    256u         /* open runtime.connect ports, whole window */
#define XM_MAX_GONE     (XM_MAX_PENDING + XM_MAX_PORTS)   /* what one xm_gone/xm_bg_gone can report */
#define XM_BG_KEY_BASE  4503599627370496ull   /* 2^52: names of ports a background opened (tabs.connect) */

/* One wire message: "<kind>\t<n>\t<json>". */
typedef struct xm_parsed {
    char        kind;     /* one of "mrxtRXopd" */
    uint64_t    n;        /* <= XM_MAX_ID */
    const char *json;     /* points into the input; not NUL-terminated */
    size_t      json_len; /* <= XM_MAX_MSG (a 't' carries "<tabId>\t<json>") */
} xm_parsed;

/* 0 and *out for a well-formed message, -1 otherwise (unknown kind, bad or oversized id,
 * missing separators, empty or oversized json). */
int xm_parse(const char *d, size_t len, xm_parsed *out);

/* Writes "<kind>\t<n>\t" + json[0..jl) into out (cap bytes, NUL added).
 * Returns the length, or 0 when it does not fit or an argument is invalid. */
size_t xm_format(char kind, uint64_t n, const char *json, size_t jl, char *out, size_t cap);

/* XM_PORT marks a port closed by xm_gone/xm_bg_gone: to_uid is the end to tell (XM_BG_UID: the
 * background of ext, which knows the port as id; a window knows it as local). */
typedef enum { XM_TO_BG = 1, XM_TO_TAB = 2, XM_PORT = 3 } xm_dir;

typedef struct xm_req {
    uint64_t id;        /* the parent's id (0 = free slot) */
    uint64_t local;     /* the asker's own id, echoed back with the answer */
    uint32_t from_uid;  /* window that asked (XM_BG_UID: the background of ext) */
    uint32_t to_uid;    /* window that must answer (XM_BG_UID: the background of ext) */
    uint16_t ext;       /* the extension both ends belong to */
    uint8_t  dir;       /* xm_dir */
} xm_req;

/* A port between a content script of window uid and the background of ext: opened by the content
 * script (runtime.connect: bgkey = id) or by the background (tabs.connect: bgkey is the
 * background's own name, >= XM_BG_KEY_BASE, and local = XM_BG_KEY_BASE + id). */
typedef struct xm_port {
    uint64_t id;        /* the parent's id (0 = free slot) */
    uint64_t local;     /* the content script's name for it */
    uint64_t bgkey;     /* the background's name for it */
    uint32_t uid;
    uint16_t ext;
} xm_port;

typedef struct xm_router {
    xm_req   r[XM_MAX_PENDING];
    xm_port  p[XM_MAX_PORTS];
    uint64_t next;      /* last id handed out */
} xm_router;

void xm_init(xm_router *x);

/* Opens a request and returns its parent id (> 0), or 0 when the table is full or an
 * argument is invalid (a to-tab request needs a nonzero to_uid; a to-bg one has to_uid 0). */
uint64_t xm_open(xm_router *x, xm_dir dir, uint32_t from_uid, uint32_t to_uid, uint64_t local,
                 uint16_t ext);

/* Closes request id when `replier_uid` (XM_BG_UID for a background) answering for extension
 * `ext` is exactly the one it waits for. 0 and *out (the closed request), or -1 (unknown,
 * already answered, wrong replier or extension): the answer is dropped. */
int xm_close(xm_router *x, uint64_t id, uint32_t replier_uid, uint16_t ext, xm_req *out);

/* Window uid is gone: every request it asked is closed silently, every request it had to
 * answer is closed and copied to out (up to cap) so the asker can be told, and every port it
 * held is closed and copied (XM_PORT) so the background is told. Returns the count copied. */
size_t xm_gone(xm_router *x, uint32_t uid, xm_req *out, size_t cap);

/* The background of ext is gone (crashed, failed to load): same as xm_gone for it. */
size_t xm_bg_gone(xm_router *x, uint16_t ext, xm_req *out, size_t cap);

size_t xm_live(const xm_router *x);
size_t xm_ports_live(const xm_router *x);

/* --- routing steps: what one message turns into --- */

/* A message to deliver: to the background of ext (to_bg) or to window uid. data is malloc'd
 * "<kind>\t<n>\t<json>" (free it). */
typedef struct xm_delivery {
    int      to_bg;
    uint32_t uid;
    uint16_t ext;
    char    *data;
    size_t   len;
} xm_delivery;

/* Where a window's message came from, as the PARENT knows it (never as the worker says). */
typedef struct xm_sender {
    uint32_t    uid;        /* the window that spoke (tab or frame) */
    uint32_t    tab_uid;    /* its tab (== uid for a top document); 0 = no tab (an action popup) */
    const char *url;        /* the window's current URL */
    const char *tab_url;    /* its tab's current URL */
    int         frame_id;   /* 0 for a top document */
} xm_sender;

/* A content script of extension ext in window s spoke (`d`, `len` = one wire message). Returns 1
 * with *out filled, or 0 when the message is dropped. A request the table cannot hold is
 * answered at once with "x\t<n>\t0" to the window (no receiver). */
int xm_from_window(xm_router *x, const xm_sender *s, uint16_t ext, const char *d, size_t len,
                   xm_delivery *out);

/* The background of extension ext spoke. Same contract. */
int xm_from_bg(xm_router *x, uint16_t ext, const char *d, size_t len, xm_delivery *out);

/* The notice for what xm_gone/xm_bg_gone closed: "x" (no answer) to whoever asked a request,
 * "d" (disconnect) to the other end of a port. */
int xm_notice(const xm_req *q, xm_delivery *out);

void xm_delivery_free(xm_delivery *d);

#endif
