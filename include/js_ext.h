#ifndef FREEDOM_JS_EXT_H
#define FREEDOM_JS_EXT_H
/*
 * js_ext (jx_) -- the worker side of WebExtension runtime messaging (spec/ext_background.md 2):
 * a capability channel between an extension's code and C. The page never reaches it: each
 * program receives a native function under a fresh 128-bit random global name, captures it and
 * deletes the name before anything else runs; the extension a message comes from is fixed by C.
 */
#ifdef __cplusplus
#error "Freedom is C11 only"
#endif

#include <stddef.h>
#include <stdint.h>

#include "js_sandbox.h"

#define JX_NAME_LEN    36u   /* "__fx" + 32 hex digits */
#define JX_MAX_QUEUE   1024u   /* messages one response carries; the rest waits for the next */
#define JX_MAX_QUEUE_BYTES ((size_t)32u << 20)   /* and their bytes */
#define JX_MAX_PENDING 8192u   /* messages waiting in the worker (uBOL validates ~600 regexes at once) */
#define JX_MAX_DELIVER ((size_t)72u << 20)   /* one message INTO a worker: storage.get(null) of a full area */
#define JX_MAX_PENDING_BYTES ((size_t)128u << 20)
#define JX_MAX_LISTEN  64u   /* listeners per port (one per program) */
#define JX_MAX_MSG     ((16u << 20) + 64u)   /* one storage.set holds a compiled filter list */

typedef struct jx_port jx_port;

typedef struct jx_msg {
    uint16_t ext;
    char    *data;   /* NUL-terminated, owned */
    size_t   len;
} jx_msg;

/* A port bound to ctx; NULL on OOM. Free it before the context. */
jx_port *jx_port_new(js_context *ctx);

/* The last id ch() handed out, and seeding it: a worker carries it from one document's port to
 * the next so a late answer meant for the old document never resolves a new one's request. */
int32_t jx_port_seq(const jx_port *p);
void    jx_port_set_seq(jx_port *p, int32_t seq);
void     jx_port_free(jx_port *p);

/* Defines a global with a fresh random name (written to name, JX_NAME_LEN + 1 bytes) holding
 * the channel of extension ext. 0, or -1 (no randomness, the page owns that name, OOM). The
 * program must capture and delete it before running anything else. In the channel:
 *   ch(string)   queues one message (false past the bounds);
 *   ch(function) registers the program's receiver: called with each delivered string, it
 *                returns true when it took the message;
 *   ch()         returns a fresh id, unique in this port. */
int jx_port_offer(jx_port *p, uint16_t ext, char *name);

/* Queues a message for ext from C (a "nobody listens" answer). 0, or -1 past the bounds. */
int jx_port_push(jx_port *p, uint16_t ext, const char *data, size_t len);

/* Moves out up to cap queued messages and at most JX_MAX_QUEUE_BYTES of them (release with
 * jx_msgs_free); the rest stays queued, in order, for the next response. */
size_t jx_port_take(jx_port *p, jx_msg *out, size_t cap);
void   jx_msgs_free(jx_msg *m, size_t n);

/* Calls every receiver of ext with data (a JS string VALUE, never source) and runs the
 * microtasks. Returns how many took it (0: nobody listens). */
int jx_port_deliver(jx_port *p, uint16_t ext, const char *data, size_t len);

#endif
