/* js_cssom -- CSSStyleDeclaration objects shaped like Firefox's (spec/js_cssom.md). */
#ifndef FREEDOM_JS_CSSOM_H
#define FREEDOM_JS_CSSOM_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include "js_sandbox.h"

/* Installs getComputedStyle and the factory behind every element's `style` (__cssInline), and
 * rebuilds CSSStyleDeclaration.prototype / CSSStyleProperties.prototype from Firefox's tables.
 * Requires `__dom` and the interface objects (after the modern shim). 0, or -1. */
int jcso_install(js_context *ctx);

#endif
