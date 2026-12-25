#ifndef FREEDOM_CSP_H
#define FREEDOM_CSP_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * csp -- whether a document's Content-Security-Policy lets its inline event handlers run
 * (spec/csp.md). Pure; hostile input; what it cannot judge is refused.
 */

#include <stddef.h>

/* A serialized policy list (comma separated). 1 when every policy admits inline handlers. */
int csp_inline_attr_ok(const char *list, size_t n);

/* Response header lines ("name: value\n"). NULL = unknown = 0. */
int csp_headers_inline_attr_ok(const char *lines);

#endif /* FREEDOM_CSP_H */
