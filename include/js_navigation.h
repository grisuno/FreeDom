#ifndef FREEDOM_JS_NAVIGATION_H
#define FREEDOM_JS_NAVIGATION_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include "js_sandbox.h"

/*
 * js_navigation -- window.navigation (HTML 7.2.6, spec/js_navigation.md) over the page's own history
 * (js_location). It adds no way to leave the page: a navigation is still only recorded for the parent.
 */

/* After jd_set_location and the event interfaces, before the page's scripts. 0, or -1. */
int jnv_install(js_context *js);

#endif /* FREEDOM_JS_NAVIGATION_H */
