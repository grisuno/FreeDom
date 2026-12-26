/*
 * cookie -- session cookies as a browser reads and writes them (spec/cookie.md): document.cookie
 * assignments, the jar's Netscape lines, matching. Pure: no I/O, no clock (the caller passes now),
 * nothing owned: every ck_str points into the caller's input.
 */
#ifndef FREEDOM_COOKIE_H
#define FREEDOM_COOKIE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include <stddef.h>

#define CK_MAX_PAIR 4096u          /* name + value, as browsers cap it */
#define CK_MAX_LINE 6144u          /* a Netscape line of the longest cookie taken */
#define CK_MAX_ATTR 1024u          /* a longer path or domain is not taken */
#define CK_EXPIRED  1LL            /* an expiry in the past: the jar drops the cookie */

typedef struct ck_str { const char *p; size_t n; } ck_str;

/* Ordered: a request that may carry LAX cookies may carry the NONE ones. No attribute is NONE, as in Firefox. */
typedef enum { CK_SS_NONE = 0, CK_SS_LAX, CK_SS_STRICT } ck_samesite;

typedef struct ck_cookie {
    ck_str    name, value;
    ck_str    domain;              /* without the leading dot */
    ck_str    path;
    int       host_only;
    int       secure;
    int       http_only;
    int       same_site;           /* ck_samesite; the jar's lines do not carry it */
    long long expires;             /* seconds since the epoch; 0 = a session cookie */
} ck_cookie;

/* One document.cookie assignment on the document at host (lowercase) and path. 0 with *out filled
 * (pointing into set, host and path), or -1 when the assignment is ignored. */
int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie *out);

/* The same for a Set-Cookie value, which may be HttpOnly. */
int ck_from_response(const char *set, const char *host, const char *path, long long now, ck_cookie *out);

/* A cookie from its parts (the extensions' cookies.set), under the same rules but for HttpOnly.
 * domain and path may be NULL: host-only, the default path. */
int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int http_only,
            long long expires, const char *host, const char *path, ck_cookie *out);

/* One line of the jar (CURLINFO_COOKIELIST). 0, or -1 when it is not one. */
int ck_parse_line(const char *line, ck_cookie *out);

/* The jar's line for c. Its length, or 0 when it does not fit or cannot be written. */
size_t ck_line(const ck_cookie *c, char *out, size_t cap);

/* 1 when c is sent to host and path. The expiry is ck_expired's. */
int ck_applies(const ck_cookie *c, const char *host, const char *path);
int ck_expired(const ck_cookie *c, long long now);

/* 1 when a script writing c would replace old, an HttpOnly cookie: the write is ignored. */
int ck_shadowed(const ck_cookie *c, const ck_cookie *old);
int ck_same(const ck_cookie *a, const ck_cookie *b);       /* same name, domain and path */

/* What a response's Clear-Site-Data asks to forget. headers: its lines ("name: value\n"), or NULL. */
enum { CK_CLEAR_COOKIES = 1u, CK_CLEAR_STORAGE = 2u };
unsigned ck_clears(const char *headers);

/* RFC 6265 5.1.1 cookie-date. Seconds since the epoch (>= 0), or -1. */
long long ck_date(const char *s, size_t n);

/* "name=value; ..." of the n jar lines for host and path: longest path first, no expired one;
 * http_only 0: what a script may see. malloc'd ("" when none); NULL on OOM. */
char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long long now,
                  int http_only);

#endif
