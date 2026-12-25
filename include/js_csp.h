#ifndef FREEDOM_JS_CSP_H
#define FREEDOM_JS_CSP_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include "js_sandbox.h"

/*
 * js_csp (jcsp_) -- a page's Content-Security-Policy where its own script asks (spec/csp.md): eval and Function,
 * WebAssembly, the scripts it inserts, the sockets it opens.
 */

/* Before the page's first script. list NULL installs nothing. 0, or -1: the page must not run. */
int jcsp_install(js_context *jc, const char *list, const char *self);

#endif /* FREEDOM_JS_CSP_H */
