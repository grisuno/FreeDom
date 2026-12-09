#ifndef FREEDOM_JS_WEBGL_H
#define FREEDOM_JS_WEBGL_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * js_webgl -- WebGLRenderingContext / WebGL2RenderingContext for a trusted page (spec/webgl.md).
 * Lives in the confined worker and touches no GPU: every call is recorded into a gl_wire stream
 * that `exec` carries to the parent, which runs it in the tab's isolated GPU process. Pixels come
 * back through the same call and are put on the canvas through the 2D path (js_canvas), so
 * painting, toDataURL and drawImage(webglCanvas) need nothing new.
 */

#include <stddef.h>
#include <stdint.h>

#include "js_dom.h"

/* Carries one stream; 0 = *reply holds the reply records (malloc'd, freed by the caller),
 * 1 = no GPU (contexts are then lost), -1 = transport failure. */
typedef int (*jgl_exec_fn)(void *user, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);

/* Installs getContext('webgl' | 'experimental-webgl' | 'webgl2') on canvases (through
 * js_canvas's wiring hook; call after jc_install and before jn_seal). Without this call
 * getContext answers null for those types, as before. */
jd_status jgl_install(js_context *ctx, jgl_exec_fn exec, void *user);

#endif /* FREEDOM_JS_WEBGL_H */
