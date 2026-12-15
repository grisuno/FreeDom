#ifndef FREEDOM_JS_LINK_H
#define FREEDOM_JS_LINK_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * js_link -- requests a <link>'s resource for a trusted page and fires load/error on the element
 * (spec/link_sheets.md). The request is the host's own parent-gated GET; the sheet is applied by
 * the host before the event fires.
 */

#include <stddef.h>
#include <stdint.h>

#include "js_dom.h"

/* The reply of link id: HTTP status (0 = no reply), Content-Type and body. Returns 1 when the
 * resource was accepted (load), 0 when refused (error), -1 when the link is gone (no event). */
typedef int (*jl_reply_fn)(void *ctx, uint32_t id, int status, const char *ctype,
                           const char *body, size_t len);

/* After the fetch shims, before jn_seal. fn_ctx must outlive ctx. */
jd_status jl_install(js_context *ctx, jl_reply_fn fn, void *fn_ctx);

/* Starts the request of link id on element h. dest is "style" or "script"; a data: url is the
 * caller's to answer, not the network's. Returns 0, or -1 when it could not be queued. */
int jl_start(js_context *ctx, uint32_t id, dom_node_id h, const char *url, const char *dest);

/* Queues load (ok) or error on element h, as a task of its own. */
int jl_fire(js_context *ctx, dom_node_id h, int ok);

#endif /* FREEDOM_JS_LINK_H */
