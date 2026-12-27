/*
 * cookie_jar -- the session's cookies in memory, one jar per site in the address bar, and which of them a
 * request may carry (spec/cookie.md 4 and 5). secure_fetch's own: everyone else uses its sf_cookie_*.
 */
#ifndef FREEDOM_COOKIE_JAR_H
#define FREEDOM_COOKIE_JAR_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include <stddef.h>
#include <curl/curl.h>

#include "cookie.h"

#define CJ_SITE_MAX 256u

/* The site whose jar a request for url uses: that of top, the page in the address bar; NULL = url is it. */
void cj_site(const char *url, const char *top, char out[CJ_SITE_MAX]);

/* Host and path ("/" when empty) of an absolute url. 0, or -1. */
int cj_url_parts(const char *url, char *host, size_t hostsz, char *path, size_t pathsz);

/* The strictest cookies a request may carry. top as above; asker: the document that asks for a
 * subresource (NULL = a top-level navigation); nav_from: the document a navigation leaves (NULL = the user). Pure. */
ck_samesite cj_may_send(const char *url, const char *top, const char *asker, const char *nav_from, const char *method);

/* Nonzero: asker, inside the page top, is not of its site (or alone: opaque, or framed by a stranger) and wants something of that site.
 * It gets no cookie at all, for it can read the answer. Pure. */
int cj_foreign(const char *url, const char *top, const char *asker, int alone);

/* Gives h the cookies of a jar for url. CJ_SHARED: the jar itself. CJ_COPY: some may not be sent, so h has
 * the others only and cj_take must bring back what the answer sets. CJ_NONE: no cookies. */
enum { CJ_NONE = 0, CJ_SHARED, CJ_COPY };
int cj_attach(CURL *h, const char *jar, const char *url, ck_samesite may);

/* After the answer: its Set-Cookie values, one per line. */
void cj_take(const char *jar, const char *url, const char *set_cookies, int how);

/* Every cookie of url's site in one jar goes. */
void cj_forget(const char *jar, const char *url);

/* The Cookie header (http_only) or document.cookie of url in a jar; malloc'd, NULL when url has none. */
char *cj_cookies(const char *jar, const char *url, int http_only, ck_samesite may);

#endif
