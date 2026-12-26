#ifndef FREEDOM_URL_CLEAN_H
#define FREEDOM_URL_CLEAN_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/* url_clean (ucl_) -- an address without the per-person click identifiers of ad networks (spec/url_clean.md). Pure. */

#include <stddef.h>

/* 1: out holds url without them. 0: nothing to remove, NULL, or cap too small; out untouched. */
int ucl_strip(const char *url, char *out, size_t cap);

#endif /* FREEDOM_URL_CLEAN_H */
