/*
 * js_canvas -- CanvasRenderingContext2D over canvas2d and images loaded by script
 * (spec/js_canvas.md). See include/js_canvas.h.
 */
#define _GNU_SOURCE
#include "js_canvas.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "canvas2d.h"
#include "data_url.h"
#include "freedom_config.h"
#include "image_decode.h"
#include "js_native_internal.h"
#include "js_sandbox.h"
#include "quickjs.h"
#include "svg_raster.h"

/* One registry per worker (per context): budgets, the change flag and which element each
 * canvas paints. Refcounted by the state object and every canvas/image it made, so a
 * finalizer never runs after the registry is gone. */
typedef struct jc_canvas jc_canvas;
typedef struct jc_state {
    int        refs;
    int        dirty;
    jc_text_fn text;          /* who shapes text for this page, or NULL (spec/canvas_text.md) */
    void      *text_user;
    size_t     canvas_bytes;
    size_t     live;
    size_t     image_bytes;
    jc_canvas *reg[FC_CANVAS_MAX_LIVE];   /* canvases bound to an element */
    size_t     nreg;
} jc_state;

struct jc_canvas {
    jc_state   *st;
    c2d_canvas *c;
    size_t      bytes;
    int32_t     node;     /* -1 until bound */
};

typedef struct jc_image {
    jc_state  *st;
    img_pixels px;
} jc_image;

static JSClassID g_state_class, g_canvas_class, g_image_class;

static void state_unref(jc_state *s) {
    if (s != NULL && --s->refs == 0) free(s);
}

static void unbind(jc_canvas *cv) {
    jc_state *s = cv->st;
    for (size_t i = 0; i < s->nreg; ++i)
        if (s->reg[i] == cv) { s->reg[i] = s->reg[--s->nreg]; break; }
    cv->node = -1;
}

static void canvas_release(jc_canvas *cv) {
    if (cv->c != NULL) {
        cv->st->canvas_bytes -= cv->bytes;
        cv->st->live--;
        c2d_free(cv->c);
        cv->c = NULL;
        cv->bytes = 0;
    }
}

static void state_finalizer(JSRuntime *rt, JSValue val) {
    (void)rt;
    state_unref((jc_state *)JS_GetOpaque(val, g_state_class));
}
static void canvas_finalizer(JSRuntime *rt, JSValue val) {
    (void)rt;
    jc_canvas *cv = (jc_canvas *)JS_GetOpaque(val, g_canvas_class);
    if (cv == NULL) return;
    unbind(cv);
    canvas_release(cv);
    state_unref(cv->st);
    free(cv);
}
static void image_finalizer(JSRuntime *rt, JSValue val) {
    (void)rt;
    jc_image *im = (jc_image *)JS_GetOpaque(val, g_image_class);
    if (im == NULL) return;
    im->st->image_bytes -= (size_t)im->px.stride * im->px.height;
    img_pixels_free(&im->px);
    state_unref(im->st);
    free(im);
}

static const JSClassDef STATE_CLASS  = { "CanvasHost", .finalizer = state_finalizer };
static const JSClassDef CANVAS_CLASS = { "CanvasSurface", .finalizer = canvas_finalizer };
static const JSClassDef IMAGE_CLASS  = { "CanvasImage", .finalizer = image_finalizer };

static jc_state *state_of(JSValueConst this_val) {
    return (jc_state *)JS_GetOpaque(this_val, g_state_class);
}
static jc_canvas *canvas_of(JSValueConst v) {
    jc_canvas *cv = (jc_canvas *)JS_GetOpaque(v, g_canvas_class);
    return cv;
}
static double arg_num(JSContext *ctx, int argc, JSValueConst *argv, int i) {
    double d = NAN;
    if (i < argc) (void)JS_ToFloat64(ctx, &d, argv[i]);
    return d;
}
static uint32_t dim_of(double d) {
    if (!isfinite(d) || d < 0) return 0;
    if (d > (double)C2D_MAX_SIDE) return C2D_MAX_SIDE + 1u;
    return (uint32_t)d;
}

/* (Re)allocates a canvas's surface within the worker budget; over budget it becomes 0x0. */
static void canvas_alloc(jc_canvas *cv, uint32_t w, uint32_t h) {
    jc_state *s = cv->st;
    if (cv->c != NULL) { s->canvas_bytes -= cv->bytes; cv->bytes = 0; }
    uint64_t bytes = (uint64_t)w * h * 4u;
    int fits = bytes <= (uint64_t)FC_CANVAS_MAX_PIXELS * 4u
               && s->canvas_bytes + bytes <= (uint64_t)FC_CANVAS_TOTAL_BYTES;
    if (!fits) { w = 0; h = 0; bytes = 0; }
    if (cv->c == NULL) {
        if (c2d_new(w, h, &cv->c) != C2D_OK && c2d_new(0, 0, &cv->c) != C2D_OK) return;
        s->live++;
    } else if (c2d_resize(cv->c, w, h) != C2D_OK) {
        bytes = 0;
    }
    cv->bytes = (size_t)bytes;
    s->canvas_bytes += cv->bytes;
    s->dirty = 1;
}

static JSValue n_create(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    jc_state *s = state_of(this_val);
    if (s == NULL) return JS_NULL;
    if (s->live >= FC_CANVAS_MAX_LIVE) return JS_NULL;
    jc_canvas *cv = (jc_canvas *)calloc(1, sizeof *cv);
    if (cv == NULL) return JS_ThrowOutOfMemory(ctx);
    cv->st = s;
    cv->node = -1;
    s->refs++;
    canvas_alloc(cv, dim_of(arg_num(ctx, argc, argv, 0)), dim_of(arg_num(ctx, argc, argv, 1)));
    if (cv->c == NULL) { state_unref(s); free(cv); return JS_NULL; }
    JSValue o = JS_NewObjectClass(ctx, (int)g_canvas_class);
    if (JS_IsException(o)) { canvas_release(cv); state_unref(s); free(cv); return o; }
    JS_SetOpaque(o, cv);
    return o;
}

static JSValue n_resize(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    jc_canvas *cv = argc > 0 ? canvas_of(argv[0]) : NULL;
    if (cv != NULL && cv->c != NULL)
        canvas_alloc(cv, dim_of(arg_num(ctx, argc, argv, 1)), dim_of(arg_num(ctx, argc, argv, 2)));
    return JS_UNDEFINED;
}

static JSValue n_bind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    jc_canvas *cv = argc > 0 ? canvas_of(argv[0]) : NULL;
    int32_t node = -1;
    if (cv == NULL || argc < 2 || JS_ToInt32(ctx, &node, argv[1]) != 0 || node < 0) return JS_FALSE;
    jc_state *s = cv->st;
    unbind(cv);
    for (size_t i = 0; i < s->nreg; ++i)
        if (s->reg[i]->node == node) { s->reg[i]->node = -1; s->reg[i] = s->reg[--s->nreg]; break; }
    if (s->nreg >= FC_CANVAS_MAX_LIVE) return JS_FALSE;
    cv->node = node;
    s->reg[s->nreg++] = cv;
    return JS_TRUE;
}

/* N.o(canvas, code, a..h): every scalar operation, one dispatch. */
static JSValue n_op(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    jc_state *s = state_of(this_val);
    jc_canvas *cv = argc > 0 ? canvas_of(argv[0]) : NULL;
    int32_t code = -1;
    if (s == NULL || cv == NULL || cv->c == NULL || argc < 2 || JS_ToInt32(ctx, &code, argv[1]) != 0)
        return JS_UNDEFINED;
    double a[8];
    for (int i = 0; i < 8; ++i) a[i] = arg_num(ctx, argc, argv, 2 + i);
    c2d_canvas *c = cv->c;
    c2d_status st = C2D_OK;
    switch (code) {
        case 0:  c2d_save(c); break;
        case 1:  c2d_restore(c); break;
        case 2:  c2d_set_transform(c, a[0], a[1], a[2], a[3], a[4], a[5]); break;
        case 3:  c2d_transform(c, a[0], a[1], a[2], a[3], a[4], a[5]); break;
        case 4:  c2d_set_global_alpha(c, a[0]); break;
        case 5:  c2d_set_line_width(c, a[0]); break;
        case 6:  c2d_set_line_cap(c, (c2d_cap)(int)(isfinite(a[0]) ? a[0] : 0)); break;
        case 7:  c2d_set_line_join(c, (c2d_join)(int)(isfinite(a[0]) ? a[0] : 0)); break;
        case 8:  c2d_set_miter_limit(c, a[0]); break;
        case 9:  c2d_set_smoothing(c, a[0] != 0.0 && !isnan(a[0])); break;
        case 10: c2d_begin_path(c); break;
        case 11: c2d_move_to(c, a[0], a[1]); break;
        case 12: c2d_line_to(c, a[0], a[1]); break;
        case 13: c2d_close_path(c); break;
        case 14: c2d_quad_to(c, a[0], a[1], a[2], a[3]); break;
        case 15: c2d_bezier_to(c, a[0], a[1], a[2], a[3], a[4], a[5]); break;
        case 16: st = c2d_arc(c, a[0], a[1], a[2], a[3], a[4], a[5] != 0.0 && !isnan(a[5])); break;
        case 17: st = c2d_arc_to(c, a[0], a[1], a[2], a[3], a[4]); break;
        case 18: st = c2d_ellipse(c, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7] != 0.0 && !isnan(a[7])); break;
        case 19: c2d_rect(c, a[0], a[1], a[2], a[3]); break;
        case 20: c2d_fill(c, a[0] == 1.0); s->dirty = 1; break;
        case 21: c2d_stroke(c); s->dirty = 1; break;
        case 22: c2d_clip(c, a[0] == 1.0); break;
        case 23: return JS_NewBool(ctx, c2d_is_point_in_path(c, a[0], a[1], a[2] == 1.0));
        case 24: c2d_fill_rect(c, a[0], a[1], a[2], a[3]); s->dirty = 1; break;
        case 25: c2d_stroke_rect(c, a[0], a[1], a[2], a[3]); s->dirty = 1; break;
        case 26: c2d_clear_rect(c, a[0], a[1], a[2], a[3]); s->dirty = 1; break;
        case 27: c2d_path_stash(c); break;
        case 28: c2d_path_unstash(c); break;
        case 29: c2d_set_none(c, a[0] == 1.0); break;
        default: break;
    }
    return JS_NewInt32(ctx, st == C2D_OK ? 0 : -1);
}

static JSValue n_dims(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    JSValue r = JS_NewArray(ctx);
    uint32_t w = 0, h = 0, sc = 1;
    jc_canvas *cv = argc > 0 ? canvas_of(argv[0]) : NULL;
    jc_image *im = argc > 0 ? (jc_image *)JS_GetOpaque(argv[0], g_image_class) : NULL;
    if (cv != NULL && cv->c != NULL) { w = c2d_width(cv->c); h = c2d_height(cv->c); }
    if (im != NULL) {
        sc = im->px.scale >= 1u ? im->px.scale : 1u;
        w = im->px.width / sc;
        h = im->px.height / sc;
    }
    JS_SetPropertyUint32(ctx, r, 0, JS_NewUint32(ctx, w));
    JS_SetPropertyUint32(ctx, r, 1, JS_NewUint32(ctx, h));
    JS_SetPropertyUint32(ctx, r, 2, JS_NewUint32(ctx, sc));
    return r;
}

static JSValue n_get_transform(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    double m[6] = { 1, 0, 0, 1, 0, 0 };
    jc_canvas *cv = argc > 0 ? canvas_of(argv[0]) : NULL;
    if (cv != NULL && cv->c != NULL) c2d_get_transform(cv->c, m);
    JSValue r = JS_NewArray(ctx);
    for (uint32_t i = 0; i < 6; ++i) JS_SetPropertyUint32(ctx, r, i, JS_NewFloat64(ctx, m[i]));
    return r;
}

static JSValue n_composite(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    jc_canvas *cv = argc > 0 ? canvas_of(argv[0]) : NULL;
    if (cv == NULL || cv->c == NULL || argc < 2) return JS_FALSE;
    const char *op = JS_ToCString(ctx, argv[1]);
    if (op == NULL) return JS_EXCEPTION;
    c2d_status st = c2d_set_composite(cv->c, op);
    JS_FreeCString(ctx, op);
    return JS_NewBool(ctx, st == C2D_OK);
}

/* N.norm(str): the HTML serialization of a CSS color, or null. */
static JSValue n_norm(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    if (argc < 1) return JS_NULL;
    const char *s = JS_ToCString(ctx, argv[0]);
    if (s == NULL) return JS_EXCEPTION;
    double rgba[4];
    char out[48];
    int ok = c2d_parse_color(s, rgba) == 0 && c2d_serialize_color(rgba, out, sizeof out) > 0;
    JS_FreeCString(ctx, s);
    return ok ? JS_NewString(ctx, out) : JS_NULL;
}

/* N.color(canvas, which, str): sets the style, returns its serialization (null = invalid,
 * style unchanged). */
static JSValue n_color(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    jc_canvas *cv = argc > 0 ? canvas_of(argv[0]) : NULL;
    int32_t which = 0;
    if (cv == NULL || cv->c == NULL || argc < 3 || JS_ToInt32(ctx, &which, argv[1]) != 0) return JS_NULL;
    const char *s = JS_ToCString(ctx, argv[2]);
    if (s == NULL) return JS_EXCEPTION;
    double rgba[4];
    char out[48];
    int ok = c2d_parse_color(s, rgba) == 0 && c2d_serialize_color(rgba, out, sizeof out) > 0;
    JS_FreeCString(ctx, s);
    if (!ok) return JS_NULL;
    c2d_set_color(cv->c, which == 1, rgba);
    return JS_NewString(ctx, out);
}

static int array_len(JSContext *ctx, JSValueConst a, uint32_t *n) {
    JSValue l = JS_GetPropertyStr(ctx, a, "length");
    int r = JS_ToUint32(ctx, n, l);
    JS_FreeValue(ctx, l);
    return r;
}

/* N.grad(canvas, which, kind, [6 geo], [off, color, off, color, ...]). */
static JSValue n_grad(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    jc_canvas *cv = argc > 0 ? canvas_of(argv[0]) : NULL;
    int32_t which = 0, kind = 0;
    if (cv == NULL || cv->c == NULL || argc < 5 || JS_ToInt32(ctx, &which, argv[1]) != 0
        || JS_ToInt32(ctx, &kind, argv[2]) != 0) return JS_FALSE;
    if (kind == 2) { c2d_set_none(cv->c, which == 1); return JS_TRUE; }   /* conic: unsupported */
    double geo[6] = { 0, 0, 0, 0, 0, 0 };
    for (uint32_t i = 0; i < 6; ++i) {
        JSValue v = JS_GetPropertyUint32(ctx, argv[3], i);
        (void)JS_ToFloat64(ctx, &geo[i], v);
        JS_FreeValue(ctx, v);
    }
    uint32_t n = 0;
    if (array_len(ctx, argv[4], &n) != 0) return JS_EXCEPTION;
    n /= 2;
    if (n > C2D_MAX_STOPS) n = C2D_MAX_STOPS;
    double stops[C2D_MAX_STOPS * 5];
    size_t k = 0;
    for (uint32_t i = 0; i < n; ++i) {
        JSValue o = JS_GetPropertyUint32(ctx, argv[4], 2 * i);
        JSValue cs = JS_GetPropertyUint32(ctx, argv[4], 2 * i + 1);
        double off = NAN, rgba[4];
        (void)JS_ToFloat64(ctx, &off, o);
        const char *s = JS_ToCString(ctx, cs);
        int ok = s != NULL && c2d_parse_color(s, rgba) == 0 && isfinite(off);
        if (s != NULL) JS_FreeCString(ctx, s);
        JS_FreeValue(ctx, o);
        JS_FreeValue(ctx, cs);
        if (!ok) continue;
        stops[k * 5] = off;
        memcpy(&stops[k * 5 + 1], rgba, sizeof rgba);
        k++;
    }
    return JS_NewBool(ctx, c2d_set_gradient(cv->c, which == 1, kind == 1, geo, stops, k) == C2D_OK);
}

static JSValue n_dash(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    jc_canvas *cv = argc > 0 ? canvas_of(argv[0]) : NULL;
    if (cv == NULL || cv->c == NULL || argc < 3) return JS_FALSE;
    uint32_t n = 0;
    if (array_len(ctx, argv[1], &n) != 0) return JS_EXCEPTION;
    if (n > C2D_MAX_DASH) return JS_FALSE;
    double seg[C2D_MAX_DASH];
    for (uint32_t i = 0; i < n; ++i) {
        JSValue v = JS_GetPropertyUint32(ctx, argv[1], i);
        seg[i] = NAN;
        (void)JS_ToFloat64(ctx, &seg[i], v);
        JS_FreeValue(ctx, v);
    }
    double off = arg_num(ctx, argc, argv, 2);
    if (!isfinite(off)) off = 0;
    return JS_NewBool(ctx, c2d_set_dash(cv->c, seg, n, off) == C2D_OK);
}

/* N.draw(canvas, src, sx, sy, sw, sh, dx, dy, dw, dh): src is a canvas or an image (device px). */
static JSValue n_draw(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    jc_state *s = state_of(this_val);
    jc_canvas *cv = argc > 0 ? canvas_of(argv[0]) : NULL;
    if (s == NULL || cv == NULL || cv->c == NULL || argc < 10) return JS_UNDEFINED;
    double r[8];
    for (int i = 0; i < 8; ++i) r[i] = arg_num(ctx, argc, argv, 2 + i);
    jc_canvas *scv = canvas_of(argv[1]);
    jc_image *im = (jc_image *)JS_GetOpaque(argv[1], g_image_class);
    if (scv != NULL && scv->c != NULL) {
        uint32_t w = 0, h = 0, st = 0;
        const uint8_t *p = c2d_pixels(scv->c, &w, &h, &st);
        if (p == NULL) return JS_UNDEFINED;
        uint8_t *copy = NULL;
        if (scv == cv) {   /* a canvas drawn onto itself reads a snapshot, never its own target */
            copy = (uint8_t *)malloc((size_t)st * h);
            if (copy == NULL) return JS_ThrowOutOfMemory(ctx);
            memcpy(copy, p, (size_t)st * h);
            p = copy;
        }
        (void)c2d_draw_image(cv->c, p, w, h, st, r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7]);
        free(copy);
    } else if (im != NULL && im->px.data != NULL) {
        (void)c2d_draw_image(cv->c, im->px.data, im->px.width, im->px.height, im->px.stride,
                             r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7]);
    }
    s->dirty = 1;
    return JS_UNDEFINED;
}

static JSValue n_get_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    jc_canvas *cv = argc > 0 ? canvas_of(argv[0]) : NULL;
    double x = arg_num(ctx, argc, argv, 1), y = arg_num(ctx, argc, argv, 2);
    double w = arg_num(ctx, argc, argv, 3), h = arg_num(ctx, argc, argv, 4);
    if (cv == NULL || cv->c == NULL || !isfinite(x) || !isfinite(y) || !isfinite(w) || !isfinite(h)
        || w < 1 || h < 1 || w * h > (double)C2D_MAX_PIXELS || fabs(x) > 1e9 || fabs(y) > 1e9)
        return JS_NULL;
    uint32_t uw = (uint32_t)w, uh = (uint32_t)h;
    size_t n = (size_t)uw * uh * 4u;
    uint8_t *buf = (uint8_t *)malloc(n);
    if (buf == NULL) return JS_ThrowOutOfMemory(ctx);
    JSValue r = JS_NULL;
    if (c2d_get_image_data(cv->c, (int32_t)floor(x), (int32_t)floor(y), uw, uh, buf) == C2D_OK)
        r = JS_NewArrayBufferCopy(ctx, buf, n);
    free(buf);
    return r;
}

static JSValue n_put_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    jc_state *s = state_of(this_val);
    jc_canvas *cv = argc > 0 ? canvas_of(argv[0]) : NULL;
    if (s == NULL || cv == NULL || cv->c == NULL || argc < 10) return JS_UNDEFINED;
    size_t len = 0;
    uint8_t *d = JS_GetUint8Array(ctx, &len, argv[1]);
    if (d == NULL) { JS_FreeValue(ctx, JS_GetException(ctx)); return JS_UNDEFINED; }
    double v[8];
    for (int i = 0; i < 8; ++i) v[i] = arg_num(ctx, argc, argv, 2 + i);
    for (int i = 0; i < 8; ++i) if (!isfinite(v[i]) || fabs(v[i]) > 1e9) return JS_UNDEFINED;
    if (v[0] < 1 || v[1] < 1 || v[0] * v[1] > (double)C2D_MAX_PIXELS) return JS_UNDEFINED;
    uint32_t w = (uint32_t)v[0], h = (uint32_t)v[1];
    if ((size_t)w * h * 4u > len) return JS_UNDEFINED;
    (void)c2d_put_image_data(cv->c, d, w, h, (int32_t)v[2], (int32_t)v[3], (int32_t)v[4],
                             (int32_t)v[5], (int32_t)v[6], (int32_t)v[7]);
    s->dirty = 1;
    return JS_UNDEFINED;
}

/* Wraps decoded pixels as a script image, within the worker's image budget. */
static JSValue new_image(JSContext *ctx, jc_state *s, img_pixels *px) {
    size_t bytes = (size_t)px->stride * px->height;
    if (px->data == NULL || px->width == 0 || px->height == 0
        || bytes > FC_JS_IMAGE_BYTES - (s->image_bytes < FC_JS_IMAGE_BYTES ? s->image_bytes : FC_JS_IMAGE_BYTES)) {
        img_pixels_free(px);
        return JS_NULL;
    }
    jc_image *im = (jc_image *)calloc(1, sizeof *im);
    if (im == NULL) { img_pixels_free(px); return JS_ThrowOutOfMemory(ctx); }
    JSValue o = JS_NewObjectClass(ctx, (int)g_image_class);
    if (JS_IsException(o)) { img_pixels_free(px); free(im); return o; }
    im->st = s;
    im->px = *px;
    memset(px, 0, sizeof *px);
    s->refs++;
    s->image_bytes += bytes;
    JS_SetOpaque(o, im);
    return o;
}

static JSValue decode_bytes(JSContext *ctx, jc_state *s, const uint8_t *b, size_t n) {
    img_pixels px;
    memset(&px, 0, sizeof px);
    int ok = img_decode(b, n, &px) == IMG_OK;
    if (!ok && sr_sniff(b, n)) ok = sr_rasterize(b, n, &px) == IMG_OK;
    if (!ok) { img_pixels_free(&px); return JS_NULL; }
    return new_image(ctx, s, &px);
}

static JSValue n_decode(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    jc_state *s = state_of(this_val);
    if (s == NULL || argc < 1) return JS_NULL;
    size_t len = 0;
    uint8_t *d = JS_GetUint8Array(ctx, &len, argv[0]);
    if (d == NULL) { JS_FreeValue(ctx, JS_GetException(ctx)); return JS_NULL; }
    return decode_bytes(ctx, s, d, len);
}

static JSValue n_decode_data(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    jc_state *s = state_of(this_val);
    if (s == NULL || argc < 1) return JS_NULL;
    const char *u = JS_ToCString(ctx, argv[0]);
    if (u == NULL) return JS_EXCEPTION;
    uint8_t *raw = NULL;
    size_t raw_len = 0;
    char mime[64];
    JSValue r = JS_NULL;
    if (du_decode(u, mime, sizeof mime, &raw, &raw_len) == DU_OK) r = decode_bytes(ctx, s, raw, raw_len);
    free(raw);
    JS_FreeCString(ctx, u);
    return r;
}

/* N.fromRGBA(u8, w, h): an ImageBitmap from ImageData bytes. N.snap(canvas): from a canvas. */
static JSValue n_from_rgba(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    jc_state *s = state_of(this_val);
    if (s == NULL || argc < 3) return JS_NULL;
    size_t len = 0;
    uint8_t *d = JS_GetUint8Array(ctx, &len, argv[0]);
    if (d == NULL) { JS_FreeValue(ctx, JS_GetException(ctx)); return JS_NULL; }
    double w = arg_num(ctx, argc, argv, 1), h = arg_num(ctx, argc, argv, 2);
    if (!isfinite(w) || !isfinite(h) || w < 1 || h < 1 || w * h > (double)C2D_MAX_PIXELS
        || w > C2D_MAX_SIDE || h > C2D_MAX_SIDE || (size_t)w * (size_t)h * 4u > len) return JS_NULL;
    c2d_canvas *tmp = NULL;
    if (c2d_new((uint32_t)w, (uint32_t)h, &tmp) != C2D_OK) return JS_NULL;
    (void)c2d_put_image_data(tmp, d, (uint32_t)w, (uint32_t)h, 0, 0, 0, 0, (int32_t)w, (int32_t)h);
    uint32_t pw = 0, ph = 0, st = 0;
    const uint8_t *p = c2d_pixels(tmp, &pw, &ph, &st);
    img_pixels px = { pw, ph, st, NULL, 1, 0 };
    px.data = p ? (uint8_t *)malloc((size_t)st * ph) : NULL;
    if (px.data != NULL) memcpy(px.data, p, (size_t)st * ph);
    c2d_free(tmp);
    return new_image(ctx, s, &px);
}

/* N.fromARGB(u8, w, h): an image from decoded video pixels (Cairo ARGB32, stride w*4). */
static JSValue n_from_argb(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    jc_state *s = state_of(this_val);
    if (s == NULL || argc < 3) return JS_NULL;
    size_t len = 0;
    uint8_t *d = JS_GetUint8Array(ctx, &len, argv[0]);
    if (d == NULL) { JS_FreeValue(ctx, JS_GetException(ctx)); return JS_NULL; }
    double w = arg_num(ctx, argc, argv, 1), h = arg_num(ctx, argc, argv, 2);
    if (!isfinite(w) || !isfinite(h) || w < 1 || h < 1 || w > C2D_MAX_SIDE || h > C2D_MAX_SIDE
        || w * h > (double)C2D_MAX_PIXELS || (size_t)w * (size_t)h * 4u != len) return JS_NULL;
    img_pixels px = { (uint32_t)w, (uint32_t)h, (uint32_t)w * 4u, (uint8_t *)malloc(len), 1, 0 };
    if (px.data == NULL) return JS_NULL;
    memcpy(px.data, d, len);
    return new_image(ctx, s, &px);
}

static JSValue n_snap(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    jc_state *s = state_of(this_val);
    jc_canvas *cv = argc > 0 ? canvas_of(argv[0]) : NULL;
    if (s == NULL || cv == NULL || cv->c == NULL) return JS_NULL;
    uint32_t w = 0, h = 0, st = 0;
    const uint8_t *p = c2d_pixels(cv->c, &w, &h, &st);
    if (p == NULL) return JS_NULL;
    img_pixels px = { w, h, st, (uint8_t *)malloc((size_t)st * h), 1, 0 };
    if (px.data != NULL) memcpy(px.data, p, (size_t)st * h);
    return new_image(ctx, s, &px);
}

/* (family, text, px, bold, italic, letterSpacing, outline, rtl) -> [advance, left, right, top, bottom,
 * ascent, descent, Float32Array|null], or null when nobody shapes for this page. */
static JSValue n_layout(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    jc_state *s = (jc_state *)JS_GetOpaque(this_val, g_state_class);
    if (s == NULL || s->text == NULL || argc < 8) return JS_NULL;
    size_t fl = 0, tl = 0;
    const char *fam = JS_ToCStringLen(ctx, &fl, argv[0]);
    const char *txt = fam != NULL ? JS_ToCStringLen(ctx, &tl, argv[1]) : NULL;
    if (txt == NULL) { JS_FreeCString(ctx, fam); return JS_EXCEPTION; }
    cvt_req q = { .bold = JS_ToBool(ctx, argv[3]) > 0, .italic = JS_ToBool(ctx, argv[4]) > 0,
                  .outline = JS_ToBool(ctx, argv[6]) > 0, .rtl = JS_ToBool(ctx, argv[7]) > 0, .family_len = (uint32_t)(fl <= CVT_MAX_FAMILY ? fl : CVT_MAX_FAMILY + 1),
                  .text_len = (uint32_t)(tl <= CVT_MAX_TEXT ? tl : CVT_MAX_TEXT + 1) };
    cvt_metrics m;
    float *path = NULL;
    JSValue out = JS_NULL;
    if (JS_ToFloat64(ctx, &q.px, argv[2]) == 0 && JS_ToFloat64(ctx, &q.letter_spacing, argv[5]) == 0 && cvt_req_ok(&q) &&
        strlen(fam) == fl && s->text(s->text_user, &q, fam, txt, &m, &path) == 0) {
        const double v[7] = { m.advance, m.left, m.right, m.top, m.bottom, m.ascent, m.descent };
        out = JS_NewArray(ctx);
        for (uint32_t i = 0; i < 7; ++i) (void)JS_DefinePropertyValueUint32(ctx, out, i, JS_NewFloat64(ctx, v[i]), JS_PROP_C_W_E);
        JSValue a = JS_NULL;
        if (m.npath != 0) {
            JSValue ab = JS_NewArrayBufferCopy(ctx, (const uint8_t *)path, (size_t)m.npath * sizeof *path);
            JSValueConst arg[3] = { ab, JS_UNDEFINED, JS_UNDEFINED };   /* it reads all three */
            a = JS_IsException(ab) ? JS_NULL : JS_NewTypedArray(ctx, 3, arg, JS_TYPED_ARRAY_FLOAT32);
            JS_FreeValue(ctx, ab);
        }
        (void)JS_DefinePropertyValueUint32(ctx, out, 7, a, JS_PROP_C_W_E);
    }
    free(path);
    JS_FreeCString(ctx, txt);
    JS_FreeCString(ctx, fam);
    return out;
}

/* (canvas, 0 fill | 1 stroke, path, x, y, x scale): the outline over the current path set aside. */
static JSValue n_text(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    jc_canvas *cv = argc > 0 ? canvas_of(argv[0]) : NULL;
    int32_t which = 0;
    double x = 0, y = 0, sx = 1;
    if (cv == NULL || cv->c == NULL || argc < 6 || JS_ToInt32(ctx, &which, argv[1]) != 0 || JS_ToFloat64(ctx, &x, argv[3]) != 0 ||
        JS_ToFloat64(ctx, &y, argv[4]) != 0 || JS_ToFloat64(ctx, &sx, argv[5]) != 0) return JS_UNDEFINED;
    size_t off = 0, len = 0, per = 0, total = 0;
    JSValue ab = JS_GetTypedArrayBuffer(ctx, argv[2], &off, &len, &per);
    const uint8_t *b = JS_IsException(ab) ? NULL : JS_GetArrayBuffer(ctx, &total, ab);
    if (b != NULL && per == sizeof(float) && off <= total && len <= total - off && cvt_check((const float *)(const void *)(b + off), len / per)) {
        const float *p = (const float *)(const void *)(b + off);
        size_t n = len / per;
        c2d_path_stash(cv->c);
        #define X(k) (x + (double)p[i + (k)] * sx)
        #define Y(k) (y + (double)p[i + (k)])
        for (size_t i = 0; i < n;) {
            switch ((int)p[i++]) {
                case CVT_MOVE:  c2d_move_to(cv->c, X(0), Y(1)); i += 2; break;
                case CVT_LINE:  c2d_line_to(cv->c, X(0), Y(1)); i += 2; break;
                case CVT_QUAD:  c2d_quad_to(cv->c, X(0), Y(1), X(2), Y(3)); i += 4; break;
                case CVT_CUBIC: c2d_bezier_to(cv->c, X(0), Y(1), X(2), Y(3), X(4), Y(5)); i += 6; break;
                default:        c2d_close_path(cv->c); break;
            }
        }
        #undef X
        #undef Y
        if (which == 1) c2d_stroke(cv->c); else c2d_fill(cv->c, 0);
        c2d_path_unstash(cv->c);
        cv->st->dirty = 1;
    }
    JS_FreeValue(ctx, ab);
    return JS_UNDEFINED;
}

static const JSCFunctionListEntry NATIVES[] = {
    JS_CFUNC_DEF("create", 2, n_create),
    JS_CFUNC_DEF("resize", 3, n_resize),
    JS_CFUNC_DEF("bind", 2, n_bind),
    JS_CFUNC_DEF("o", 10, n_op),
    JS_CFUNC_DEF("dims", 1, n_dims),
    JS_CFUNC_DEF("getTransform", 1, n_get_transform),
    JS_CFUNC_DEF("comp", 2, n_composite),
    JS_CFUNC_DEF("norm", 1, n_norm),
    JS_CFUNC_DEF("color", 3, n_color),
    JS_CFUNC_DEF("grad", 5, n_grad),
    JS_CFUNC_DEF("dash", 3, n_dash),
    JS_CFUNC_DEF("draw", 10, n_draw),
    JS_CFUNC_DEF("getData", 5, n_get_data),
    JS_CFUNC_DEF("putData", 10, n_put_data),
    JS_CFUNC_DEF("decode", 1, n_decode),
    JS_CFUNC_DEF("decodeData", 1, n_decode_data),
    JS_CFUNC_DEF("fromRGBA", 3, n_from_rgba),
    JS_CFUNC_DEF("fromARGB", 3, n_from_argb),
    JS_CFUNC_DEF("snap", 1, n_snap),
    JS_CFUNC_DEF("text", 6, n_text),
};

/* The page surface (spec/js_canvas.md). LOAD is 1 on a trusted page (fetch exists). */
static const char JC_SHIM_HEAD[] = "(function(LOAD){ var g=__G, N=g.__c2dN;";
static const char JC_SHIM[] =
    "  var RB=(g.__fpCanvas&&typeof g.__fpCanvas.readback==='function')?g.__fpCanvas.readback:null;"
    "  function dex(m,n){ try{ return new g.DOMException(m,n); }catch(e){ var x=new Error(m); x.name=n; return x; } }"
    "  function defv(o,k,v){ Object.defineProperty(o,k,{value:v,writable:true,configurable:true,enumerable:false}); }"
    "  function fin(){ for(var i=0;i<arguments.length;i++) if(!isFinite(arguments[i])) return false; return true; }"
    "  var S=new WeakMap(), CV=new WeakMap(), IM=new WeakMap(), MAXS=64;"
    "  function rec(t){ var r=S.get(t); if(!r) throw new TypeError(\"'CanvasRenderingContext2D' method called on an incompatible receiver\"); return r; }"
    "  function C2D(){ throw new TypeError('Illegal constructor'); }"
    "  var P=C2D.prototype;"
    "  function fresh(){ return {fill:'#000000',stroke:'#000000',fo:null,so:null,lw:1,cap:'butt',join:'miter',miter:10,dash:[],doff:0,"
    "    alpha:1,comp:'source-over',smooth:true,smoothQ:'low',font:'10px sans-serif',align:'start',base:'alphabetic',dir:'inherit',"
    "    sb:0,sc:'rgba(0, 0, 0, 0)',sx:0,sy:0,filter:'none',ls:'0px',ws:'0px',fk:'auto',fst:'normal',fvc:'normal',tr:'auto'}; }"
    "  function copyS(s){ var o={}; for(var k in s) o[k]=s[k]; o.dash=s.dash.slice(); return o; }"
    "  function mk(el){ var c=N.create(el.width,el.height); var o=Object.create(P); S.set(o,{c:c,el:el,s:fresh(),stack:[],over:0}); return o; }"
    "  function acc(n,get,set){ Object.defineProperty(P,n,{get:function(){ return get(rec(this)); },"
    "    set:set?function(v){ set(rec(this),v); }:undefined,enumerable:true,configurable:true}); }"
    "  acc('canvas',function(r){ return r.el; });"
    "  acc('globalAlpha',function(r){ return r.s.alpha; },function(r,v){ v=+v; if(isFinite(v)&&v>=0&&v<=1){ r.s.alpha=v; N.o(r.c,4,v); } });"
    "  acc('globalCompositeOperation',function(r){ return r.s.comp; },function(r,v){ v=String(v); if(N.comp(r.c,v)) r.s.comp=v; });"
    "  function style(which){ return function(r,v){ var k=which?'stroke':'fill', ko=which?'so':'fo';"
    "    if(v instanceof CanvasGradient||v instanceof CanvasPattern){ r.s[k]=v; r.s[ko]=v; return; }"
    "    if(typeof v==='object'&&v!==null) return;"
    "    var z=N.color(r.c,which,String(v)); if(z!==null){ r.s[k]=z; r.s[ko]=null; } }; }"
    "  acc('fillStyle',function(r){ return r.s.fill; },style(0));"
    "  acc('strokeStyle',function(r){ return r.s.stroke; },style(1));"
    "  acc('lineWidth',function(r){ return r.s.lw; },function(r,v){ v=+v; if(isFinite(v)&&v>0){ r.s.lw=v; N.o(r.c,5,v); } });"
    "  var CAPS=['butt','round','square'], JOINS=['miter','round','bevel'];"
    "  acc('lineCap',function(r){ return r.s.cap; },function(r,v){ var i=CAPS.indexOf(String(v)); if(i>=0){ r.s.cap=CAPS[i]; N.o(r.c,6,i); } });"
    "  acc('lineJoin',function(r){ return r.s.join; },function(r,v){ var i=JOINS.indexOf(String(v)); if(i>=0){ r.s.join=JOINS[i]; N.o(r.c,7,i); } });"
    "  acc('miterLimit',function(r){ return r.s.miter; },function(r,v){ v=+v; if(isFinite(v)&&v>0){ r.s.miter=v; N.o(r.c,8,v); } });"
    "  acc('lineDashOffset',function(r){ return r.s.doff; },function(r,v){ v=+v; if(isFinite(v)){ r.s.doff=v; N.dash(r.c,r.s.dash,v); } });"
    "  acc('imageSmoothingEnabled',function(r){ return r.s.smooth; },function(r,v){ r.s.smooth=!!v; N.o(r.c,9,v?1:0); });"
    "  acc('imageSmoothingQuality',function(r){ return r.s.smoothQ; },function(r,v){ v=String(v); if(v==='low'||v==='medium'||v==='high') r.s.smoothQ=v; });"
    "  acc('shadowBlur',function(r){ return r.s.sb; },function(r,v){ v=+v; if(isFinite(v)&&v>=0) r.s.sb=v; });"
    "  acc('shadowColor',function(r){ return r.s.sc; },function(r,v){ var z=N.norm(String(v)); if(z!==null) r.s.sc=z; });"
    "  acc('shadowOffsetX',function(r){ return r.s.sx; },function(r,v){ v=+v; if(isFinite(v)) r.s.sx=v; });"
    "  acc('shadowOffsetY',function(r){ return r.s.sy; },function(r,v){ v=+v; if(isFinite(v)) r.s.sy=v; });"
    "  function enumAcc(n,k,vals){ acc(n,function(r){ return r.s[k]; },function(r,v){ v=String(v); if(vals.indexOf(v)>=0) r.s[k]=v; }); }"
    "  enumAcc('textAlign','align',['start','end','left','right','center']);"
    "  enumAcc('textBaseline','base',['top','hanging','middle','alphabetic','ideographic','bottom']);"
    "  enumAcc('direction','dir',['ltr','rtl','inherit']);"
    "  enumAcc('fontKerning','fk',['auto','normal','none']);"
    "  enumAcc('fontStretch','fst',['ultra-condensed','extra-condensed','condensed','semi-condensed','normal','semi-expanded','expanded','extra-expanded','ultra-expanded']);"
    "  enumAcc('fontVariantCaps','fvc',['normal','small-caps','all-small-caps','petite-caps','all-petite-caps','unicase','titling-caps']);"
    "  enumAcc('textRendering','tr',['auto','optimizeSpeed','optimizeLegibility','geometricPrecision']);"
    "  acc('font',function(r){ return r.s.font; },function(r,v){ v=String(v); if(/\\d(px|pt|em|rem|%)/.test(v)||/(small|medium|large)/.test(v)) r.s.font=v; });"
    "  acc('filter',function(r){ return r.s.filter; },function(r,v){ r.s.filter=String(v); });"
    "  acc('letterSpacing',function(r){ return r.s.ls; },function(r,v){ r.s.ls=String(v); });"
    "  acc('wordSpacing',function(r){ return r.s.ws; },function(r,v){ r.s.ws=String(v); });"
    "  function meth(n,f,len){ defv(P,n,f); try{ Object.defineProperty(f,'name',{value:n}); Object.defineProperty(f,'length',{value:len||0}); }catch(e){} }"
    "  meth('save',function(){ var r=rec(this); if(r.stack.length>=MAXS) r.over++; else r.stack.push(copyS(r.s)); N.o(r.c,0); });"
    "  meth('restore',function(){ var r=rec(this); if(r.over>0){ r.over--; } else if(r.stack.length){ r.s=r.stack.pop(); } N.o(r.c,1); });"
    "  meth('reset',function(){ var r=rec(this); N.resize(r.c,r.el.width,r.el.height); r.s=fresh(); r.stack=[]; r.over=0; });"
    "  meth('isContextLost',function(){ rec(this); return false; });"
    "  meth('getContextAttributes',function(){ rec(this); return {alpha:true,colorSpace:'srgb',desynchronized:false,willReadFrequently:false}; });"
    "  meth('transform',function(a,b,c,d,e,f){ N.o(rec(this).c,3,+a,+b,+c,+d,+e,+f); },6);"
    "  meth('setTransform',function(a,b,c,d,e,f){ var r=rec(this);"
    "    if(arguments.length===0||(arguments.length===1&&(a===undefined||a===null))){ N.o(r.c,2,1,0,0,1,0,0); return; }"
    "    if(arguments.length===1&&typeof a==='object'){ var m=a; N.o(r.c,2,+(m.a!==undefined?m.a:m.m11!==undefined?m.m11:1),+(m.b!==undefined?m.b:m.m12||0),"
    "      +(m.c!==undefined?m.c:m.m21||0),+(m.d!==undefined?m.d:m.m22!==undefined?m.m22:1),+(m.e!==undefined?m.e:m.m41||0),+(m.f!==undefined?m.f:m.m42||0)); return; }"
    "    N.o(r.c,2,+a,+b,+c,+d,+e,+f); },0);"
    "  meth('resetTransform',function(){ N.o(rec(this).c,2,1,0,0,1,0,0); });"
    "  meth('getTransform',function(){ var m=N.getTransform(rec(this).c);"
    "    return typeof g.DOMMatrix==='function'?new g.DOMMatrix(m):{a:m[0],b:m[1],c:m[2],d:m[3],e:m[4],f:m[5]}; });"
    "  meth('scale',function(x,y){ N.o(rec(this).c,3,+x,0,0,+y,0,0); },2);"
    "  meth('rotate',function(a){ a=+a; N.o(rec(this).c,3,Math.cos(a),Math.sin(a),-Math.sin(a),Math.cos(a),0,0); },1);"
    "  meth('translate',function(x,y){ N.o(rec(this).c,3,1,0,0,1,+x,+y); },2);"
    "  function CanvasGradient(){ throw new TypeError('Illegal constructor'); }"
    "  defv(CanvasGradient.prototype,'addColorStop',function(o,col){ o=+o;"
    "    if(!isFinite(o)) throw new TypeError(\"CanvasGradient.addColorStop: Argument 1 is not a finite floating-point value.\");"
    "    if(o<0||o>1) throw dex('Offset out of range','IndexSizeError');"
    "    var z=N.norm(String(col)); if(z===null) throw dex('An invalid or illegal string was specified','SyntaxError');"
    "    if(this.__s.length<128) this.__s.push(o,z); });"
    "  function grad(k,geo){ var o=Object.create(CanvasGradient.prototype); defv(o,'__k',k); defv(o,'__g',geo); defv(o,'__s',[]); return o; }"
    "  meth('createLinearGradient',function(x0,y0,x1,y1){ rec(this); if(!fin(x0,y0,x1,y1)) throw new TypeError('Argument is not a finite floating-point value.');"
    "    return grad(0,[+x0,+y0,+x1,+y1,0,0]); },4);"
    "  meth('createRadialGradient',function(x0,y0,r0,x1,y1,r1){ rec(this); if(!fin(x0,y0,r0,x1,y1,r1)) throw new TypeError('Argument is not a finite floating-point value.');"
    "    if(r0<0||r1<0) throw dex('Negative radius','IndexSizeError'); return grad(1,[+x0,+y0,+r0,+x1,+y1,+r1]); },6);"
    "  meth('createConicGradient',function(a,x,y){ rec(this); return grad(2,[+a,+x,+y,0,0,0]); },3);"
    "  function CanvasPattern(){ throw new TypeError('Illegal constructor'); }"
    "  defv(CanvasPattern.prototype,'setTransform',function(){});"
    "  meth('createPattern',function(img,rep){ rec(this); if(img===null||img===undefined||typeof img!=='object') throw new TypeError('createPattern: image required');"
    "    return Object.create(CanvasPattern.prototype); },2);"
    "  function use(r,which){ var o=which?r.s.so:r.s.fo; if(o===null) return;"
    "    if(o instanceof CanvasGradient) N.grad(r.c,which,o.__k,o.__g,o.__s); else N.o(r.c,29,which); }"
    "  meth('clearRect',function(x,y,w,h){ N.o(rec(this).c,26,+x,+y,+w,+h); },4);"
    "  meth('fillRect',function(x,y,w,h){ var r=rec(this); use(r,0); N.o(r.c,24,+x,+y,+w,+h); },4);"
    "  meth('strokeRect',function(x,y,w,h){ var r=rec(this); use(r,1); N.o(r.c,25,+x,+y,+w,+h); },4);"
    "  meth('beginPath',function(){ N.o(rec(this).c,10); });"
    "  meth('closePath',function(){ N.o(rec(this).c,13); });"
    "  meth('moveTo',function(x,y){ N.o(rec(this).c,11,+x,+y); },2);"
    "  meth('lineTo',function(x,y){ N.o(rec(this).c,12,+x,+y); },2);"
    "  meth('quadraticCurveTo',function(a,b,x,y){ N.o(rec(this).c,14,+a,+b,+x,+y); },4);"
    "  meth('bezierCurveTo',function(a,b,c,d,x,y){ N.o(rec(this).c,15,+a,+b,+c,+d,+x,+y); },6);"
    "  function neg(rc){ if(rc<0) throw dex('Negative radius','IndexSizeError'); }"
    "  meth('arc',function(x,y,rr,a0,a1,ccw){ neg(N.o(rec(this).c,16,+x,+y,+rr,+a0,+a1,ccw?1:0)); },5);"
    "  meth('arcTo',function(x1,y1,x2,y2,rr){ neg(N.o(rec(this).c,17,+x1,+y1,+x2,+y2,+rr)); },5);"
    "  meth('ellipse',function(x,y,rx,ry,rot,a0,a1,ccw){ neg(N.o(rec(this).c,18,+x,+y,+rx,+ry,+rot,+a0,+a1,ccw?1:0)); },7);"
    "  meth('rect',function(x,y,w,h){ N.o(rec(this).c,19,+x,+y,+w,+h); },4);"
    "  function rrect(c,x,y,w,h,rad){ var q=rad; if(Array.isArray(q)) q=q.length?q[0]:0; if(typeof q==='object'&&q!==null) q=q.x||0;"
    "    q=+q||0; if(q<0) throw dex('Negative radius','IndexSizeError'); q=Math.min(q,Math.abs(w)/2,Math.abs(h)/2);"
    "    N.o(c,11,x+q,y); N.o(c,17,x+w,y,x+w,y+h,q); N.o(c,17,x+w,y+h,x,y+h,q); N.o(c,17,x,y+h,x,y,q); N.o(c,17,x,y,x+w,y,q); N.o(c,13); }"
    "  meth('roundRect',function(x,y,w,h,rad){ var r=rec(this); if(!fin(x,y,w,h)) return; rrect(r.c,+x,+y,+w,+h,rad===undefined?0:rad); },4);"
    "  var PATH={moveTo:[11,2],lineTo:[12,2],closePath:[13,0],quadraticCurveTo:[14,4],bezierCurveTo:[15,6],arc:[16,6],arcTo:[17,5],ellipse:[18,8],rect:[19,4]};"
    "  function Path2D(p){ if(!(this instanceof Path2D)) throw new TypeError(\"Constructor Path2D requires 'new'\"); defv(this,'__o',[]);"
    "    if(p instanceof Path2D) this.__o=p.__o.slice(); }"
    "  Object.keys(PATH).forEach(function(n){ defv(Path2D.prototype,n,function(){ var a=[PATH[n][0]];"
    "    for(var i=0;i<PATH[n][1];i++) a.push(+arguments[i]); if(n==='arc'||n==='ellipse') a[a.length-1]=arguments[PATH[n][1]-1]?1:0;"
    "    if(this.__o.length<100000) this.__o.push(a); }); });"
    "  defv(Path2D.prototype,'roundRect',function(x,y,w,h,rad){ if(this.__o.length<100000) this.__o.push(['rr',+x,+y,+w,+h,rad]); });"
    "  defv(Path2D.prototype,'addPath',function(p){ if(p instanceof Path2D) this.__o=this.__o.concat(p.__o); });"
    "  function replay(r,p){ N.o(r.c,27); for(var i=0;i<p.__o.length;i++){ var a=p.__o[i];"
    "    if(a[0]==='rr') rrect(r.c,a[1],a[2],a[3],a[4],a[5]); else N.o.apply(null,[r.c].concat(a)); } }"
    "  function rule(v){ return v==='evenodd'?1:0; }"
    "  meth('fill',function(a,b){ var r=rec(this); use(r,0);"
    "    if(a instanceof Path2D){ replay(r,a); N.o(r.c,20,rule(b)); N.o(r.c,28); } else N.o(r.c,20,rule(a)); },0);"
    "  meth('stroke',function(a){ var r=rec(this); use(r,1);"
    "    if(a instanceof Path2D){ replay(r,a); N.o(r.c,21); N.o(r.c,28); } else N.o(r.c,21); },0);"
    "  meth('clip',function(a,b){ var r=rec(this);"
    "    if(a instanceof Path2D){ replay(r,a); N.o(r.c,22,rule(b)); N.o(r.c,28); } else N.o(r.c,22,rule(a)); },0);"
    "  meth('isPointInPath',function(a,b,c,d){ var r=rec(this);"
    "    if(a instanceof Path2D){ replay(r,a); var v=N.o(r.c,23,+b,+c,rule(d)); N.o(r.c,28); return v; } return N.o(r.c,23,+a,+b,rule(c)); },2);"
    "  meth('isPointInStroke',function(){ rec(this); return false; },2);"
    "  meth('drawFocusIfNeeded',function(){ rec(this); },1);"
    "  meth('scrollPathIntoView',function(){ rec(this); },0);"
    /* Text (spec/canvas_text.md): the trusted side answers with outlines, filled or stroked here. */
    "  var FONTS=new Map(), TEXT=new Map();"
    "  function fontOf(f){ var z=FONTS.get(f); if(z) return z; var m=/^(.*?)(\\d*\\.?\\d+)(px|pt|pc|in|cm|mm|em|rem|%|vh|vw)(?:\\s*\\/\\s*\\S+)?\\s+(.+)$/i.exec(f), p=m?m[1].toLowerCase():'';"
    "    if(!m) return null; var U={px:1,pt:4/3,pc:16,in:96,cm:96/2.54,mm:9.6/2.54,em:16,rem:16,'%':0.16,vh:g.innerHeight/100,vw:g.innerWidth/100}, w=/\\b([1-9]\\d{2})\\b/.exec(p);"
    "    z={px:+m[2]*U[m[3].toLowerCase()],bold:w?+w[1]>=600:/\\bbold(er)?\\b/.test(p),ital:/\\b(italic|oblique)\\b/.test(p),fam:m[4]};"
    "    if(FONTS.size>=256) FONTS.clear(); FONTS.set(f,z); return z; }"
    "  function lay(r,t,draw){ var f=fontOf(r.s.font); if(!f||typeof N.layout!=='function') return null; t=String(t).replace(/[\\t\\n\\f\\r\\v]/g,' ').slice(0,4000);"
    "    var ls=parseFloat(r.s.ls)||0, rtl=r.s.dir==='rtl', k=r.s.font+'\\n'+ls+rtl+'\\n'+t, z=TEXT.get(k); if(z&&(!draw||z.drawn)) return z;"
    "    var a=N.layout(f.fam,t,f.px,f.bold,f.ital,ls,draw,rtl); if(!a) return null; z={w:a[0],l:a[1],r:a[2],t:a[3],b:a[4],asc:a[5],desc:a[6],path:a[7],drawn:draw};"
    "    if(TEXT.size>=512) TEXT.delete(TEXT.keys().next().value); TEXT.set(k,z); return z; }"
    "  function shift(r,z){ var a=r.s.align, rtl=r.s.dir==='rtl'; if(a==='center') return z.w/2; return (a==='right'||(a==='end'&&!rtl)||(a==='start'&&rtl))?z.w:0; }"
    "  function rise(r,z){ var f=fontOf(r.s.font), h=z.asc+z.desc||1, up=f.px*z.asc/h, dn=f.px-up;"
    "    switch(r.s.base){ case 'top': case 'hanging': return up; case 'middle': return (up-dn)/2; case 'bottom': case 'ideographic': return -dn; } return 0; }"
    "  function textAt(which){ return function(t,x,y,max){ var r=rec(this); x=+x; y=+y; if(!fin(x,y)||(max!==undefined&&!(+max>0))) return;"
    "    var z=lay(r,t,true); if(!z||!z.path) return; use(r,which); var sx=max!==undefined&&z.w>+max?+max/z.w:1; N.text(r.c,which,z.path,x-shift(r,z)*sx,y+rise(r,z),sx); }; }"
    "  meth('fillText',textAt(0),3);"
    "  meth('strokeText',textAt(1),3);"
    "  function TextMetrics(){ throw new TypeError('Illegal constructor.'); } var TM=new WeakMap();"
    "  ['width','actualBoundingBoxLeft','actualBoundingBoxRight','fontBoundingBoxAscent','fontBoundingBoxDescent','actualBoundingBoxAscent','actualBoundingBoxDescent',"
    "   'emHeightAscent','emHeightDescent','hangingBaseline','alphabeticBaseline','ideographicBaseline'].forEach(function(k){"
    "    Object.defineProperty(TextMetrics.prototype,k,{get:function(){ return TM.get(this)[k]; },enumerable:true,configurable:true}); });"
    "  defv(g,'TextMetrics',TextMetrics);"
    "  meth('measureText',function(t){ var r=rec(this), f=fontOf(r.s.font), z=lay(r,t,false), px=f?f.px:10;"
    /* Without the trusted shaper (a page with no grant) the measure is a fixed one that says nothing of the fonts. */
    "    if(!z) z={w:String(t).length*px/2,l:0,r:String(t).length*px/2,t:-px*.7,b:px*.2,asc:px*.9,desc:px*.25};"
    "    var s=shift(r,z), y=rise(r,z), h=z.asc+z.desc||1, up=px*z.asc/h, m=Object.create(TextMetrics.prototype);"
    "    TM.set(m,{width:z.w,actualBoundingBoxLeft:s-z.l,actualBoundingBoxRight:z.r-s,fontBoundingBoxAscent:z.asc-y,fontBoundingBoxDescent:z.desc+y,"
    "      actualBoundingBoxAscent:-z.t-y,actualBoundingBoxDescent:z.b+y,emHeightAscent:up-y,emHeightDescent:px-up+y,hangingBaseline:up*.8-y,alphabeticBaseline:-y,ideographicBaseline:-(px-up)-y}); return m; },1);"
    "  meth('setLineDash',function(seg){ var r=rec(this); var a=Array.prototype.slice.call(seg||[]).map(Number);"
    "    for(var i=0;i<a.length;i++) if(!isFinite(a[i])||a[i]<0) return;"
    "    if(N.dash(r.c,a,r.s.doff)) r.s.dash=a.length%2?a.concat(a):a; },1);"
    "  meth('getLineDash',function(){ return rec(this).s.dash.slice(); });"
    /* Image sources: a script image or ImageBitmap (IM), a canvas element (its context). */
    "  function surf(cv){ var o=cv&&(cv.ctx||cv.back); return o?S.get(o).c:null; }"
    "  function srcOf(x){ if(x===null||x===undefined||typeof x!=='object') throw new TypeError('drawImage: argument is not an image source');"
    "    var im=IM.get(x); if(im) return im; var cv=CV.get(x); if(cv&&surf(cv)) return surf(cv);"
    "    if(x instanceof C2D) return null; if(x instanceof ImageBitmap) throw dex('closed','InvalidStateError');"
    "    return typeof g.__mediaFrameOf==='function'?g.__mediaFrameOf(x):null; }"
    "  meth('drawImage',function(img,a,b,c,d,e,f,h2,i2){ var r=rec(this), n=arguments.length, s=srcOf(img); if(s===null) return;"
    "    var z=N.dims(s), W=z[0], H=z[1], k=z[2]; if(!W||!H) return;"
    "    var sx=0,sy=0,sw=W,sh=H,dx,dy,dw,dh;"
    "    if(n<=3){ dx=+a; dy=+b; dw=W; dh=H; } else if(n<=5){ dx=+a; dy=+b; dw=+c; dh=+d; }"
    "    else { sx=+a; sy=+b; sw=+c; sh=+d; dx=+e; dy=+f; dw=+h2; dh=+i2; }"
    "    N.draw(r.c,s,sx*k,sy*k,sw*k,sh*k,dx,dy,dw,dh); },3);"
    "  function imageData(u8,w,h){ var cl=new Uint8ClampedArray(u8.buffer,u8.byteOffset,u8.length);"
    "    return typeof g.ImageData==='function'?new g.ImageData(cl,w,h):{data:cl,width:w,height:h,colorSpace:'srgb'}; }"
    "  function readback(u8){ if(RB) return RB(u8); return new Uint8Array(u8.length); }"
    "  meth('createImageData',function(w,h){ rec(this); if(w&&typeof w==='object'&&w.width!==undefined){ h=w.height; w=w.width; }"
    "    w=Math.abs(w|0); h=Math.abs(h|0); if(!w||!h) throw dex('The source width is 0.','IndexSizeError');"
    "    if(w*h>16777216) throw new RangeError('invalid ImageData size');"
    "    return imageData(new Uint8Array(w*h*4),w,h); },1);"
    "  meth('getImageData',function(x,y,w,h){ var r=rec(this); x=+x; y=+y; w=+w; h=+h;"
    "    if(!fin(x,y,w,h)) throw new TypeError('Argument is not a finite floating-point value.');"
    "    if(!(w|0)||!(h|0)) throw dex('The source width is 0.','IndexSizeError');"
    "    if(w<0){ x+=w; w=-w; } if(h<0){ y+=h; h=-h; } w=w|0; h=h|0;"
    "    if(w*h>16777216) throw new RangeError('invalid ImageData size');"
    "    var b=N.getData(r.c,x,y,w,h); var u=b?new Uint8Array(b):new Uint8Array(w*h*4);"
    "    return imageData(readback(u),w,h); },4);"
    "  meth('putImageData',function(d,dx,dy,x0,y0,w0,h0){ var r=rec(this);"
    "    if(!d||typeof d!=='object'||!d.data) throw new TypeError('putImageData: ImageData required');"
    "    var W=d.width|0, H=d.height|0; if(arguments.length<7){ x0=0; y0=0; w0=W; h0=H; }"
    "    if(!fin(dx,dy,x0,y0,w0,h0)) return;"
    "    var u=d.data instanceof Uint8Array?d.data:new Uint8Array(d.data.buffer,d.data.byteOffset,d.data.length);"
    "    N.putData(r.c,u,W,H,Math.floor(dx),Math.floor(dy),Math.floor(x0),Math.floor(y0),Math.floor(w0),Math.floor(h0)); },3);"
    "  defv(g,'CanvasRenderingContext2D',C2D); defv(g,'CanvasGradient',CanvasGradient);"
    "  defv(g,'CanvasPattern',CanvasPattern); defv(g,'Path2D',Path2D);"
    "  try{ Object.defineProperty(P,Symbol.toStringTag,{value:'CanvasRenderingContext2D',configurable:true}); }catch(e){}"
    /* ImageBitmap + createImageBitmap. */
    "  function ImageBitmap(){ throw new TypeError('Illegal constructor'); }"
    "  Object.defineProperty(ImageBitmap.prototype,'width',{get:function(){ var s=IM.get(this); return s?N.dims(s)[0]:0; },configurable:true});"
    "  Object.defineProperty(ImageBitmap.prototype,'height',{get:function(){ var s=IM.get(this); return s?N.dims(s)[1]:0; },configurable:true});"
    "  defv(ImageBitmap.prototype,'close',function(){ IM.delete(this); });"
    "  defv(g,'ImageBitmap',ImageBitmap);"
    "  function bitmap(s){ if(!s) throw dex('The source image could not be decoded.','InvalidStateError');"
    "    var o=Object.create(ImageBitmap.prototype); IM.set(o,s); return o; }"
    "  g.__c2dFromARGB=function(u8,w,h){ return N.fromARGB(u8,w,h); };"
    "  defv(g,'createImageBitmap',function(src){ return new Promise(function(ok,no){ try{"
    "    if(src===null||src===undefined||typeof src!=='object') throw new TypeError('createImageBitmap: argument is not an image source');"
    "    if(IM.has(src)&&!(src instanceof g.HTMLElement)){ ok(bitmap(IM.get(src))); return; }"
    "    var cv=CV.get(src); if(cv){ ok(bitmap(surf(cv)?N.snap(surf(cv)):null)); return; }"
    "    if(typeof g.Blob==='function'&&src instanceof g.Blob){ ok(bitmap(N.decode(src.__b))); return; }"
    "    if(src.data&&src.width!==undefined&&src.height!==undefined&&!(src instanceof g.HTMLElement)){"
    "      ok(bitmap(N.fromRGBA(new Uint8Array(src.data.buffer,src.data.byteOffset,src.data.length),src.width|0,src.height|0))); return; }"
    "    if(typeof src.decode==='function'){ src.decode().then(function(){ ok(bitmap(IM.get(src)||null)); },"
    "      function(){ no(dex('The source image could not be decoded.','InvalidStateError')); }); return; }"
    "    throw dex('The source image could not be decoded.','InvalidStateError');"
    "  }catch(e){ no(e); } }); });"
    /* <canvas> element wiring (called from the element wrapper). */
    "  function pngOf(cv,el){ var w=el.width, h=el.height, u;"
    "    if(!w||!h) return 'data:,';"
    "    if(surf(cv)){ var b=N.getData(surf(cv),0,0,w,h); u=b?new Uint8Array(b):new Uint8Array(w*h*4); } else u=new Uint8Array(w*h*4);"
    "    return typeof g.__png_encode==='function'?g.__png_encode(readback(u),w,h):'data:,'; }"
    /* WebGL presents through a hidden 2D surface of the same canvas (spec/webgl.md): painting,
     * toDataURL and drawImage(webglCanvas) read it like any 2D canvas. */
    "  g.__c2dGLPut=function(el,px,w,h){ var cv=CV.get(el); if(!cv||!cv.back) return; var c=S.get(cv.back).c;"
    "    if(c&&px.length>=w*h*4) N.putData(c,px,w,h,0,0,0,0,w,h); };"
    "  g.__c2dRGBA=function(x){ var c=srcOf(x); if(!c) return null; var d=N.dims(c), b=N.getData(c,0,0,d[0],d[1]);"
    "    return b?{w:d[0],h:d[1],data:new Uint8Array(b)}:null; };"
    "  g.__c2dReadback=readback;"
    "  g.__c2dWire=function(el,h){ var cv={ctx:null,back:null,gl:null,glt:null}; CV.set(el,cv);"
    "    function dim(a,d){ var v=parseInt(el.getAttribute(a),10); return (isFinite(v)&&v>=0)?v:d; }"
    "    function resized(){ var o=cv.ctx||cv.back; if(o){ var r=S.get(o); N.resize(r.c,dim('width',300),dim('height',150)); r.s=fresh(); r.stack=[]; r.over=0; } }"
    "    Object.defineProperty(el,'width',{get:function(){ return dim('width',300); },"
    "      set:function(v){ el.setAttribute('width',String(Math.max(0,v|0))); resized(); },configurable:true});"
    "    Object.defineProperty(el,'height',{get:function(){ return dim('height',150); },"
    "      set:function(v){ el.setAttribute('height',String(Math.max(0,v|0))); resized(); },configurable:true});"
    "    el.getContext=function(t,at){ t=String(t);"
    "      if(t==='webgl'||t==='experimental-webgl'||t==='webgl2'){ if(cv.ctx!==null||typeof g.__glCtx!=='function') return null;"
    "        var k=(t==='webgl2')?'2':'1'; if(cv.gl) return cv.glt===k?cv.gl:null;"
    "        var b=mk(el); if(S.get(b).c===null) return null; var gl=g.__glCtx(el,t,at); if(!gl) return null;"
    "        cv.back=b; N.bind(S.get(b).c,h); cv.gl=gl; cv.glt=k; return gl; }"
    "      if(t==='bitmaprenderer'){ if(cv.ctx!==null||cv.gl) return null; if(cv.br) return cv.br; var bk=mk(el); if(S.get(bk).c===null) return null;"
    "        cv.back=bk; N.bind(S.get(bk).c,h); cv.br=Object.create(ImageBitmapRenderingContext.prototype); OS.set(cv.br,{el:el,back:bk}); return cv.br; }"
    "      if(t!=='2d'||cv.gl||cv.br) return null;"
    "      if(cv.ctx===null){ var o=mk(el); if(S.get(o).c===null) return null; cv.ctx=o; N.bind(S.get(o).c,h); }"
    "      return cv.ctx; };"
    "    el.toDataURL=function(){ return pngOf(cv,el); };"
    "    el.toBlob=function(cb,type){ if(typeof cb!=='function') throw new TypeError('toBlob: callback required');"
    "      var u=pngOf(cv,el); __G.__later(function(){ if(u==='data:,'){ cb(null); return; }"
    "        cb(pngBlob(u)); },0); };"
    "    el.transferControlToOffscreen=function(){ throw dex('Not supported','InvalidStateError'); };"
    "  };"
    /* OffscreenCanvas (HTML 4.12.5.3): a surface with no element, on the same 2D engine. */
    "  function O2D(){ throw new TypeError('Illegal constructor'); }"
    "  Object.getOwnPropertyNames(P).forEach(function(k){ if(k!=='constructor'&&k!=='drawFocusIfNeeded'&&k!=='scrollPathIntoView') Object.defineProperty(O2D.prototype,k,Object.getOwnPropertyDescriptor(P,k)); });"
    "  defv(g,'OffscreenCanvasRenderingContext2D',O2D);"
    "  var OS=new WeakMap();"
    "  function side(v){ v=+v; if(!(v>=0&&v<=32767)) throw new TypeError(\"OffscreenCanvas: Value is out of range for argument\"); return Math.floor(v); }"
    "  function OffscreenCanvas(w,h){ if(!(this instanceof OffscreenCanvas)) throw new TypeError(\"Constructor OffscreenCanvas requires 'new'\"); OS.set(this,{w:side(w),h:side(h)}); CV.set(this,{ctx:null,back:null,gl:null,glt:null}); }"
    "  var OP=OffscreenCanvas.prototype;"
    "  ['width','height'].forEach(function(k){ Object.defineProperty(OP,k,{enumerable:true,configurable:true,get:function(){ return OS.get(this)[k[0]]; },"
    "    set:function(v){ OS.get(this)[k[0]]=side(v); var o=CV.get(this).ctx; if(o){ var r=S.get(o); N.resize(r.c,this.width,this.height); r.s=fresh(); r.stack=[]; r.over=0; } }}); });"
    "  defv(OP,'getContext',function(t){ var cv=CV.get(this); if(String(t)!=='2d') return null; if(!cv.ctx){ var o=mk(this); if(S.get(o).c===null) return null; Object.setPrototypeOf(o,O2D.prototype); cv.ctx=o; } return cv.ctx; });"
    "  defv(OP,'convertToBlob',function(){ var u=pngOf(CV.get(this),this); return new Promise(function(ok,no){ if(u==='data:,') no(dex('The canvas has no pixels.','IndexSizeError')); else ok(pngBlob(u)); }); });"
    "  defv(OP,'transferToImageBitmap',function(){ var cv=CV.get(this); if(!cv.ctx) throw dex('The canvas has no context.','InvalidStateError'); var b=bitmap(N.snap(surf(cv))); N.resize(surf(cv),this.width,this.height); return b; });"
    "  defv(g,'OffscreenCanvas',OffscreenCanvas);"
    "  function pngBlob(u){ var bin=g.atob(u.slice(u.indexOf(',')+1)), a=new Uint8Array(bin.length); for(var i=0;i<bin.length;i++) a[i]=bin.charCodeAt(i); return new g.Blob([a],{type:'image/png'}); }"
    "  function ImageBitmapRenderingContext(){ throw new TypeError('Illegal constructor'); }"
    "  Object.defineProperty(ImageBitmapRenderingContext.prototype,'canvas',{enumerable:true,configurable:true,get:function(){ return OS.get(this).el; }});"
    "  defv(ImageBitmapRenderingContext.prototype,'transferFromImageBitmap',function(b){ var o=OS.get(this), c=S.get(o.back).c, z=[o.el.width,o.el.height]; N.resize(c,z[0],z[1]);"
    "    if(b===null||b===undefined) return; var s=IM.get(b); if(!s) throw dex('The ImageBitmap is detached.','InvalidStateError'); var d=N.dims(s); N.draw(c,s,0,0,d[0]*d[2],d[1]*d[2],0,0,z[0],z[1]); IM.delete(b); });"
    "  defv(g,'ImageBitmapRenderingContext',ImageBitmapRenderingContext);"
    /* HTMLImageElement width/height (HTML 4.8.4.3.2): the rendered size when laid out, else the
     * attribute, else the natural size of an available image, else 0. */
    "  function sizeProps(el,nat){ ['width','height'].forEach(function(k){"
    "    Object.defineProperty(el,k,{configurable:true,get:function(){"
    "      var r=k==='width'?el.offsetWidth:el.offsetHeight; if(r>0) return r;"
    "      var a=parseInt(el.getAttribute(k),10); if(isFinite(a)&&a>=0) return a;"
    "      return nat(k==='width'?'w':'h'); },"
    "      set:function(v){ el.setAttribute(k,String(Math.max(0,v|0))); }}); }); }"
    /* <img> loading (trusted pages: the page's own parent-gated fetch). */
    "  if(LOAD&&typeof g.__netGet==='function'){"
    "    var IS=new WeakMap();"
    "    function ist(el){ var s=IS.get(el); if(!s){ s={gen:0,st:'idle',w:0,h:0,url:'',wait:[]}; IS.set(el,s); } return s; }"
    "    function settle(el,s,img){ if(img){ IM.set(el,img); var z=N.dims(img); s.w=z[0]; s.h=z[1]; s.st='ok'; }"
    "      else { IM.delete(el); s.w=0; s.h=0; s.st='bad'; }"
    "      var w=s.wait; s.wait=[]; w.forEach(function(p){ if(img) p[0](); else p[1](dex('The source image cannot be decoded.','EncodingError')); });"
    "      try{ el.dispatchEvent(new g.Event(img?'load':'error')); }catch(e){ try{ console.error(e); }catch(e2){} } }"
    "    function start(el){ var s=ist(el), u=el.getAttribute('src'); var gen=++s.gen;"
    "      if(u===null||u===''){ IM.delete(el); s.st='idle'; s.url=''; s.w=s.h=0; return; }"
    "      var abs=u; try{ abs=new g.URL(u,g.location.href).href; }catch(e){}"
    "      s.url=abs; s.st='loading';"
    "      function done(img){ if(gen===s.gen) settle(el,s,img||null); }"
    "      if(/^data:/i.test(abs)){ Promise.resolve().then(function(){ done(N.decodeData(abs)); }); return; }"
    "      if(/^blob:/i.test(abs)){ var b=g.__objectUrl&&g.__objectUrl(abs);"
    "        Promise.resolve().then(function(){ done(b&&b.__b?N.decode(b.__b):null); }); return; }"
    "      if(!/^https?:/i.test(abs)){ Promise.resolve().then(function(){ done(null); }); return; }"
    "      g.__netGet('image'+(g.__rpCode?g.__rpCode(el.getAttribute('referrerpolicy')):''),abs,function(r){"
    "        done(r&&r.status>=200&&r.status<300&&r.bodyRaw?N.decode(new Uint8Array(r.bodyRaw)):null); }); }"
    "    function kick(el){ var s=ist(el); if(s.st==='idle'&&s.gen===0){ var u=el.getAttribute('src'); if(u!==null&&u!=='') start(el); } }"
    "    g.__imgWire=function(el,h){ var sa=el.setAttribute;"
    "      g.__evHandlerProps(el,'n'+h,['load','error']);"
    "      ['onload','onerror'].forEach(function(k){ var d=Object.getOwnPropertyDescriptor(el,k);"
    "        Object.defineProperty(el,k,{configurable:true,get:d.get,set:function(f){ d.set.call(this,f); kick(el); }}); });"
    "      Object.defineProperty(el,'src',{configurable:true,get:function(){ var v=el.getAttribute('src'); return v===null?'':v; },"
    "        set:function(v){ sa.call(el,'src',String(v)); start(el); }});"
    "      Object.defineProperty(el,'complete',{configurable:true,get:function(){ kick(el); return ist(el).st!=='loading'; }});"
    "      Object.defineProperty(el,'naturalWidth',{configurable:true,get:function(){ kick(el); return ist(el).st==='ok'?ist(el).w:0; }});"
    "      Object.defineProperty(el,'naturalHeight',{configurable:true,get:function(){ kick(el); return ist(el).st==='ok'?ist(el).h:0; }});"
    "      Object.defineProperty(el,'currentSrc',{configurable:true,get:function(){ return ist(el).url; }});"
    "      sizeProps(el,function(k){ kick(el); var s=ist(el); return s.st==='ok'?s[k]:0; });"
    "      Object.defineProperty(el,'crossOrigin',{configurable:true,get:function(){ var v=el.getAttribute('crossorigin');"
    "        return v===null?null:(String(v).toLowerCase()==='use-credentials'?'use-credentials':'anonymous'); },"
    "        set:function(v){ if(v===null) el.removeAttribute('crossorigin'); else el.setAttribute('crossorigin',String(v)); }});"
    "      el.decode=function(){ var s=ist(el); kick(el); return new Promise(function(ok,no){"
    "        if(s.st==='ok') ok(); else if(s.st==='bad'||(s.st==='idle')) no(dex('The source image cannot be decoded.','EncodingError'));"
    "        else s.wait.push([ok,no]); }); };"
    "      el.setAttribute=function(n,v){ sa.call(this,n,v); if(String(n).toLowerCase()==='src') start(el); };"
    "    };"
    "  } else {"
    /* No loading (untrusted page): the image is 'available' with no pixels, as before. */
    "    g.__imgWire=function(el){ sizeProps(el,function(){ return 0; });"
    "      Object.defineProperty(el,'complete',{configurable:true,get:function(){ return true; }});"
    "      Object.defineProperty(el,'naturalWidth',{configurable:true,get:function(){ return 0; }});"
    "      Object.defineProperty(el,'naturalHeight',{configurable:true,get:function(){ return 0; }});"
    "      el.decode=function(){ return Promise.reject(dex('The source image cannot be decoded.','EncodingError')); };"
    "    };"
    "  }"
    "})";

jd_status jc_install(js_context *ctx, int load_images, jc_text_fn text, void *user) {
    if (ctx == NULL) return JD_ERR_NULL_ARG;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return JD_ERR_INTERNAL;
    JSRuntime *rt = JS_GetRuntime(jsctx);
    jn_class_id(rt, &g_state_class);
    jn_class_id(rt, &g_canvas_class);
    jn_class_id(rt, &g_image_class);
    if ((!JS_IsRegisteredClass(rt, g_state_class) && JS_NewClass(rt, g_state_class, &STATE_CLASS) != 0)
        || (!JS_IsRegisteredClass(rt, g_canvas_class) && JS_NewClass(rt, g_canvas_class, &CANVAS_CLASS) != 0)
        || (!JS_IsRegisteredClass(rt, g_image_class) && JS_NewClass(rt, g_image_class, &IMAGE_CLASS) != 0))
        return JD_ERR_INTERNAL;
    jc_state *s = (jc_state *)calloc(1, sizeof *s);
    if (s == NULL) return JD_ERR_INTERNAL;
    s->refs = 1;
    s->text = text;
    s->text_user = user;
    JSValue n = JS_NewObjectClass(jsctx, (int)g_state_class);
    if (JS_IsException(n)) { free(s); return JD_ERR_INTERNAL; }
    JS_SetOpaque(n, s);
    JS_SetPropertyFunctionList(jsctx, n, NATIVES, (int)(sizeof NATIVES / sizeof NATIVES[0]));
    if (text != NULL) (void)JS_DefinePropertyValueStr(jsctx, n, "layout", JS_NewCFunction(jsctx, n_layout, "layout", 8), JS_PROP_CONFIGURABLE);
    JSValue global = JS_GetGlobalObject(jsctx);
    JS_DefinePropertyValueStr(jsctx, global, "__c2dN", n, JS_PROP_CONFIGURABLE);
    JS_FreeValue(jsctx, global);

    size_t hl = sizeof JC_SHIM_HEAD - 1, bl = sizeof JC_SHIM - 1;
    char tail[16];
    int tl = snprintf(tail, sizeof tail, "(%d)", load_images ? 1 : 0);
    if (tl < 0 || (size_t)tl >= sizeof tail) return JD_ERR_INTERNAL;
    char *src = (char *)malloc(hl + bl + (size_t)tl + 1);
    if (src == NULL) return JD_ERR_INTERNAL;
    memcpy(src, JC_SHIM_HEAD, hl);
    memcpy(src + hl, JC_SHIM, bl);
    memcpy(src + hl + bl, tail, (size_t)tl + 1);
    JSValue r = jn_host_eval(jsctx, src, hl + bl + (size_t)tl, "<canvas-shim>");
    free(src);
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(jsctx, JS_GetException(jsctx));
    JS_FreeValue(jsctx, r);
    return ok ? JD_OK : JD_ERR_INTERNAL;
}

static jc_state *state_from(js_context *ctx) {
    JSContext *jsctx = ctx ? (JSContext *)js_context_raw(ctx) : NULL;
    if (jsctx == NULL || g_state_class == 0) return NULL;
    JSValue global = JS_GetGlobalObject(jsctx);
    JSValue n = JS_GetPropertyStr(jsctx, global, "__c2dN");
    jc_state *s = (jc_state *)JS_GetOpaque(n, g_state_class);
    JS_FreeValue(jsctx, n);
    JS_FreeValue(jsctx, global);
    return s;
}

int jc_take_dirty(js_context *ctx) {
    jc_state *s = state_from(ctx);
    if (s == NULL) return 0;
    int d = s->dirty;
    s->dirty = 0;
    return d;
}

const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h) {
    if (w) *w = 0;
    if (h) *h = 0;
    jc_state *s = state_from(ctx);
    if (s == NULL || node < 0) return NULL;
    for (size_t i = 0; i < s->nreg; ++i) {
        jc_canvas *cv = s->reg[i];
        if (cv->node != node || cv->c == NULL) continue;
        uint32_t st = 0;
        const uint8_t *p = c2d_pixels(cv->c, w, h, &st);
        if (p == NULL || st != *w * 4u) { if (w) *w = 0; if (h) *h = 0; return NULL; }
        return p;
    }
    return NULL;
}
