#ifndef FREEDOM_XFER_LOOP_H
#define FREEDOM_XFER_LOOP_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * xfer_loop -- the one thread that touches pooled connections (spec/xfer_loop.md). libcurl does not
 * support sharing a connection pool between concurrent threads, so every transfer runs here. There is
 * one pool per site in the address bar: a connection two sites share tells a third party they share a visitor.
 */

#include <curl/curl.h>

/* site picks the pool (NULL is ""). Runs the configured easy handle h to completion and returns what curl_easy_perform would. Blocks
 * the caller; any number of threads may call it at once. h's callbacks run on the network thread
 * and must not block on the caller nor start another transfer. NULL => CURLE_BAD_FUNCTION_ARGUMENT. */
CURLcode xl_run(CURL *h, const char *site);

/* Closes, soon, every connection no request is using: what they carried last stays in their buffers until then. */
void xl_forget(void);

#endif /* FREEDOM_XFER_LOOP_H */
