/* js_range -- Range, StaticRange and Selection (DOM Standard 5, spec/js_range.md). */
#ifndef FREEDOM_JS_RANGE_H
#define FREEDOM_JS_RANGE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include "js_sandbox.h"

/* Installs the interfaces, document.createRange/getSelection, and the host-private __ceKey (a key
 * typed in an editable element). After jdx_install and jrf_install. 0 or -1. */
int jrg_install(js_context *ctx);

#endif
