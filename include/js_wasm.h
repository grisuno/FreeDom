#ifndef FREEDOM_JS_WASM_H
#define FREEDOM_JS_WASM_H

#include "js_dom.h"

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * js_wasm -- the WebAssembly JS API over WAMR, inside the confined worker (spec/js_wasm.md).
 * Installed for a trusted page (allow.conf AND js.conf) only, before the page's scripts.
 */

/* Installs `WebAssembly` in ctx. JD_OK, or an error when the runtime cannot start (the page then
 * simply has no WebAssembly). */
jd_status jw_install(js_context *ctx);

#endif /* FREEDOM_JS_WASM_H */
