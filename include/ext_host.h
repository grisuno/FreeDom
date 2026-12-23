#ifndef FREEDOM_EXT_HOST_H
#define FREEDOM_EXT_HOST_H
/*
 * ext_host (xh_) -- runs every WebExtension background (spec/ext_background.md): one thread and
 * one confined worker per extension, so a slow or hung background never stalls the caller. The
 * caller posts messages in and takes the backgrounds' messages out (readable fd when any wait).
 */
#ifdef __cplusplus
#error "Freedom is C11 only"
#endif

#include <pthread.h>
#include <stddef.h>
#include <stdint.h>

#include "web_request.h"
#include "webext_store.h"

#define XH_MAX_INBOX   2048u  /* messages waiting for one background (answers to a burst of API calls) */
#define XH_MAX_OUTBOX  4096u  /* messages waiting for the caller, all backgrounds */

#define XH_MAX_FILTER  ((size_t)48u << 20)   /* body handed to, or taken from, filterResponseData */

typedef struct xh_group xh_group;

/* A message a background produced; data == NULL means that background is gone (crashed or
 * never loaded): its pending requests can be failed. */
typedef struct xh_out {
    uint16_t ext;
    char    *data;   /* owned, NUL-terminated */
    size_t   len;
} xh_out;

/* The caller's network for backgrounds (spec/ext_background.md "Red"): runs on the background's own
 * thread, decides everything (page is the background's URL, the host permissions are its to check)
 * and polls stop(stop_ctx) while it waits. Same outputs as tab_fetch_fn; 0, or -1 when refused. */
typedef struct xh_net {
    int (*fetch)(void *ctx, const char *page, int (*stop)(void *), void *stop_ctx, const char *method,
                 const char *url, const char *body, size_t body_len, int *out_status, char **out_body,
                 size_t *out_body_len, char **out_ctype);
    void *ctx;
} xh_net;

/* Starts a host for every extension of s that has a background. The store and what net points to
 * must outlive the group; net == NULL: backgrounds have no network. Returns NULL when there is none
 * (or on OOM). */
xh_group *xh_group_start(const wxs_store *s, const xh_net *net, int verbose);

/* Readable while messages wait (eventfd), or -1. */
int xh_group_fd(const xh_group *g);

/* 1 when extension ext has a live background. */
int xh_group_has(const xh_group *g, uint16_t ext);

/* Queues one wire message for extension ext's background. 0, or -1 when it has none (gone)
 * or its inbox is full. */
int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len);

/* Moves out up to cap messages (release each data with free). Clears the fd. */
size_t xh_group_take(xh_group *g, xh_out *out, size_t cap);

/* webRequest (spec/web_request.md). Asks every background that listens about r, from the calling
 * thread, and waits up to wait_ms for each that may hold it: never call it on the thread that drains the
 * group (its background may be waiting for that thread). WR_REDIRECT writes the target to url
 * (cap bytes) and the extension that asked to *ext; WR_CANCEL its extension. Events other than
 * WR_BEFORE_REQUEST only notify. */
wr_verdict xh_web_request(xh_group *g, wr_event ev, wr_request *r, unsigned wait_ms, uint16_t *ext, char *url, size_t cap);

/* filterResponseData: hands the body of answered request r to every background that asked for it, in
 * install order, and leaves in its place what they wrote (*body malloc'd, NUL-terminated). Waits like
 * xh_web_request. 0, or -1 with *ext set: the request must fail. */
int xh_filter_body(xh_group *g, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **body, size_t *len);

/* A slot network threads read the current group from: they may outlive a group that is being
 * replaced. xh_gate_set returns once no thread is inside the previous group, which the caller may
 * then free. Statically initialised with XH_GATE_INIT. */
typedef struct xh_gate {
    pthread_mutex_t mu;
    pthread_cond_t  cv;
    xh_group       *g;
    unsigned        users;
    uint64_t        seq;      /* requestId */
} xh_gate;
#define XH_GATE_INIT { PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER, NULL, 0, 0 }
void       xh_gate_set(xh_gate *t, xh_group *g);
/* xh_web_request through the gate; assigns r->id when it is 0. No group: WR_PASS. */
wr_verdict xh_gate_request(xh_gate *t, wr_event ev, wr_request *r, unsigned wait_ms, uint16_t *ext, char *url, size_t cap);

int        xh_gate_filter(xh_gate *t, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **body, size_t *len);

/* Stops every host (joins the threads, kills the workers). Idempotent on NULL. */
void xh_group_free(xh_group *g);

#endif
