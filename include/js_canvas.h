#ifndef FREEDOM_JS_CANVAS_H
#define FREEDOM_JS_CANVAS_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * js_canvas -- CanvasRenderingContext2D over canvas2d, and images loaded by script
 * (spec/js_canvas.md). Lives in the confined worker; touches no socket (images come through
 * the page's own parent-gated fetch).
 */

#include <stdint.h>

#include "canvas_text.h"
#include "js_dom.h"

/* Shapes text for fillText/strokeText/measureText, as cvt_layout. */
typedef int (*jc_text_fn)(void *user, const cvt_req *q, const char *family, const char *text, cvt_metrics *m, float **path);

/* Installs the 2D context for every scripted page; with load_images != 0 (a trusted page,
 * where fetch exists) <img> elements also load and fire load/error. text NULL: nothing draws text and
 * its measure is a fixed one. Call before jn_seal. */
jd_status jc_install(js_context *ctx, int load_images, jc_text_fn text, void *user);

/* Nonzero when any canvas may have changed pixels since the last call. */
int jc_take_dirty(js_context *ctx);

/* The pixels of the canvas whose element is live handle `node`: premultiplied ARGB32 with
 * stride == width*4, valid until the next script runs. NULL when that element has no 2D
 * context or an empty one. */
const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h);

#endif /* FREEDOM_JS_CANVAS_H */
