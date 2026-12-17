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

#include <stddef.h>
#include <stdint.h>

#include "webext_store.h"

#define XH_MAX_INBOX   2048u  /* messages waiting for one background (answers to a burst of API calls) */
#define XH_MAX_OUTBOX  4096u  /* messages waiting for the caller, all backgrounds */

typedef struct xh_group xh_group;

/* A message a background produced; data == NULL means that background is gone (crashed or
 * never loaded): its pending requests can be failed. */
typedef struct xh_out {
    uint16_t ext;
    char    *data;   /* owned, NUL-terminated */
    size_t   len;
} xh_out;

/* Starts a host for every extension of s that has a background. The store must outlive the
 * group. Returns NULL when there is none (or on OOM). */
xh_group *xh_group_start(const wxs_store *s, int verbose);

/* Readable while messages wait (eventfd), or -1. */
int xh_group_fd(const xh_group *g);

/* 1 when extension ext has a live background. */
int xh_group_has(const xh_group *g, uint16_t ext);

/* Queues one wire message for extension ext's background. 0, or -1 when it has none (gone)
 * or its inbox is full. */
int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len);

/* Moves out up to cap messages (release each data with free). Clears the fd. */
size_t xh_group_take(xh_group *g, xh_out *out, size_t cap);

/* Stops every host (joins the threads, kills the workers). Idempotent on NULL. */
void xh_group_free(xh_group *g);

#endif
