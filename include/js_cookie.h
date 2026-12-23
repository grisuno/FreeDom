#ifndef FREEDOM_JS_COOKIE_H
#define FREEDOM_JS_COOKIE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * js_cookie -- document.cookie and cookieStore of a trusted page (spec/cookie.md). The jar stays in
 * the trusted parent: every read and write goes through fn. Without this call document.cookie is ''
 * and a write does nothing.
 */
#include "js_dom.h"

/* set NULL: read. Otherwise the assignment is applied first. The page's cookie string, borrowed
 * until the next call; NULL reads as "". */
typedef const char *(*jck_fn)(void *user, const char *set);

/* After jd_install, before jn_seal and any page script. */
jd_status jck_install(js_context *ctx, jck_fn fn, void *user);

#endif
