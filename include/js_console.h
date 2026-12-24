#ifndef FREEDOM_JS_CONSOLE_H
#define FREEDOM_JS_CONSOLE_H

#include "quickjs.h"

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * js_console -- the page's `console` (Console Standard) writing into Freebug. Contract: spec/js_console.md.
 *
 * What a page logs is formatted without running its code (no getter, no toString, no proxy trap) and stored with
 * the file, line and column of the call in the fb_buffer the runtime carries as its opaque pointer. Host entry
 * points left for the other shims: __conError(prefix, error) and __conWhere(error).
 */

/* Installs `console` in ctx. Returns 0, or -1 with no exception pending. */
int jcn_install(JSContext *ctx);

/* The first frame of `stack` that is not host code ("<name>"): 1 with its place, 0 when there is none. */
int jcn_page_frame(const char *stack, char *file, size_t cap, int *line, int *col);

#endif /* FREEDOM_JS_CONSOLE_H */
