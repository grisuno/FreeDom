#ifndef FREEDOM_JS_DYNSCRIPT_H
#define FREEDOM_JS_DYNSCRIPT_H

#include "quickjs.h"

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * js_dynscript -- the <script> elements a script inserts (HTML 4.12.1). Contract: spec/js_dynscript.md.
 * Each one runs as a program of its own (its let/const are global, its errors carry its address), from the
 * parent-gated fetch, and its promises settle while document.currentScript is still that element.
 */

/* Installs the element hooks of the DOM shim. Returns 0, or -1 with no exception pending. */
int jds_install(JSContext *ctx);

#endif /* FREEDOM_JS_DYNSCRIPT_H */
