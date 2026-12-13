/*
 * url_whatwg -- URL Standard parsing and setters for what a PAGE sees (spec/url_whatwg.md).
 * Pure. Never used to decide where the browser connects: that is url.h, on the trusted side.
 */
#ifndef FREEDOM_URL_WHATWG_H
#define FREEDOM_URL_WHATWG_H

#ifdef __cplusplus
#error "Freedom is pure C."
#endif

#include <stddef.h>

#define UW_MAX_LEN ((size_t)32 * 1024 * 1024)

typedef enum uw_status { UW_OK = 0, UW_ERR_NULL_ARG, UW_ERR_INVALID, UW_ERR_NOMEM } uw_status;

typedef enum uw_part {
    UW_HREF = 0, UW_PROTOCOL, UW_USERNAME, UW_PASSWORD, UW_HOST, UW_HOSTNAME, UW_PORT,
    UW_PATHNAME, UW_SEARCH, UW_HASH, UW_ORIGIN, UW_N
} uw_part;

typedef struct uw_span { char *s; size_t n; } uw_span;

/* Serialized components; each string is NUL-terminated and owned by the struct. */
typedef struct uw_url { uw_span part[UW_N]; } uw_url;

/* `base` may be NULL. On success the caller releases `out` with uw_free. */
uw_status uw_parse(const char *in, size_t in_len, const char *base, size_t base_len, uw_url *out);

/* Applies one setter to the URL in `u`, replacing its components. On failure `u` is untouched.
 * UW_ORIGIN has no setter (UW_ERR_INVALID). */
uw_status uw_set(uw_url *u, uw_part part, const char *value, size_t value_len);

/* Idempotent. */
void uw_free(uw_url *u);

#endif
