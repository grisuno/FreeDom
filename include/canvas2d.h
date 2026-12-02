#ifndef FREEDOM_CANVAS2D_H
#define FREEDOM_CANVAS2D_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * canvas2d -- the 2D canvas engine over a Cairo ARGB32 surface (spec/canvas2d.md).
 *
 * No I/O, no global state, no fonts. Every entry point accepts hostile numbers: a non-finite
 * argument makes the operation a no-op, and every size is bounded before a surface exists.
 * Pixel buffers handed in or out are Cairo's premultiplied ARGB32 (uint32_t 0xAARRGGBB)
 * unless stated otherwise (getImageData/putImageData speak non-premultiplied RGBA bytes).
 */

#include <stddef.h>
#include <stdint.h>

#include "freedom_config.h"

#define C2D_MAX_PIXELS ((uint64_t)FC_CANVAS_MAX_PIXELS)
#define C2D_MAX_SIDE   32767u
#define C2D_MAX_STATE  64u
#define C2D_MAX_DASH   64u
#define C2D_MAX_STOPS  64u
/* A transform scaling past this (or a line wider) paints nothing: bounded device geometry. */
#define C2D_MAX_SCALE  1.0e5
/* Dashes one stroke may generate; past it the stroke is drawn solid (bounded work). */
#define C2D_MAX_DASH_SEGMENTS 200000.0
/* clip() calls one state may fold in, and their total path size (cairo path data entries); past
 * either the clip is empty until restore (spec/canvas2d.md). */
#define C2D_MAX_CLIPS     16u
#define C2D_MAX_CLIP_DATA 65536u

typedef struct c2d_canvas c2d_canvas;

typedef enum c2d_status {
    C2D_OK = 0,
    C2D_ERR_NULL_ARG,
    C2D_ERR_TOO_BIG,   /* w*h over C2D_MAX_PIXELS or a side over C2D_MAX_SIDE */
    C2D_ERR_NOMEM,
    C2D_ERR_INVALID    /* a value the operation must ignore (HTML: no-op) */
} c2d_status;

typedef enum c2d_cap  { C2D_CAP_BUTT = 0, C2D_CAP_ROUND, C2D_CAP_SQUARE } c2d_cap;
typedef enum c2d_join { C2D_JOIN_MITER = 0, C2D_JOIN_ROUND, C2D_JOIN_BEVEL } c2d_join;

/* Creates a transparent canvas. A zero side is a valid empty canvas. */
c2d_status c2d_new(uint32_t w, uint32_t h, c2d_canvas **out);
void       c2d_free(c2d_canvas *c);
/* Setting width/height: cleared to transparent and the context state reset (also for the
 * same size). On C2D_ERR_TOO_BIG/NOMEM the canvas becomes 0x0. */
c2d_status c2d_resize(c2d_canvas *c, uint32_t w, uint32_t h);
uint32_t   c2d_width(const c2d_canvas *c);
uint32_t   c2d_height(const c2d_canvas *c);

/* --- state --- */
void c2d_save(c2d_canvas *c);
void c2d_restore(c2d_canvas *c);
void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f);
void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f);
void c2d_get_transform(const c2d_canvas *c, double m[6]);
void c2d_set_global_alpha(c2d_canvas *c, double a);
double c2d_global_alpha(const c2d_canvas *c);
/* A Compositing 1 operation name ("source-over", "multiply", ...). Unknown: C2D_ERR_INVALID,
 * state unchanged. */
c2d_status c2d_set_composite(c2d_canvas *c, const char *op);
const char *c2d_composite(const c2d_canvas *c);
void c2d_set_line_width(c2d_canvas *c, double w);
void c2d_set_line_cap(c2d_canvas *c, c2d_cap cap);
void c2d_set_line_join(c2d_canvas *c, c2d_join join);
void c2d_set_miter_limit(c2d_canvas *c, double m);
/* n <= C2D_MAX_DASH, every entry finite and >= 0; an odd list is doubled (HTML). */
c2d_status c2d_set_dash(c2d_canvas *c, const double *seg, size_t n, double offset);
void c2d_set_smoothing(c2d_canvas *c, int on);

/* Fill/stroke style. which: 0 = fill, 1 = stroke. rgba components in [0,1], non-premultiplied. */
void c2d_set_color(c2d_canvas *c, int which, const double rgba[4]);
/* Gradients: stops are (offset, r, g, b, a) quintuples, offsets in [0,1], n <= C2D_MAX_STOPS.
 * kind 0 = linear (x0,y0,x1,y1), 1 = radial (x0,y0,r0,x1,y1,r1). */
c2d_status c2d_set_gradient(c2d_canvas *c, int which, int kind, const double geo[6],
                            const double *stops, size_t n);
/* A pattern or anything unrepresentable: paints transparent. */
void c2d_set_none(c2d_canvas *c, int which);

/* --- path --- */
void c2d_begin_path(c2d_canvas *c);
void c2d_move_to(c2d_canvas *c, double x, double y);
void c2d_line_to(c2d_canvas *c, double x, double y);
void c2d_close_path(c2d_canvas *c);
void c2d_quad_to(c2d_canvas *c, double cx, double cy, double x, double y);
void c2d_bezier_to(c2d_canvas *c, double c1x, double c1y, double c2x, double c2y, double x, double y);
/* Negative radius: C2D_ERR_INVALID (HTML throws IndexSizeError; the bridge does). */
c2d_status c2d_arc(c2d_canvas *c, double x, double y, double r, double a0, double a1, int ccw);
c2d_status c2d_arc_to(c2d_canvas *c, double x1, double y1, double x2, double y2, double r);
c2d_status c2d_ellipse(c2d_canvas *c, double x, double y, double rx, double ry, double rot,
                       double a0, double a1, int ccw);
void c2d_rect(c2d_canvas *c, double x, double y, double w, double h);
void c2d_fill(c2d_canvas *c, int evenodd);
void c2d_stroke(c2d_canvas *c);
void c2d_clip(c2d_canvas *c, int evenodd);
int  c2d_is_point_in_path(c2d_canvas *c, double x, double y, int evenodd);
/* Path2D support: set the current path aside (one level), replay another, then bring it back.
 * The stash is in the user space of the moment; the caller does not change the transform
 * in between. */
void c2d_path_stash(c2d_canvas *c);
void c2d_path_unstash(c2d_canvas *c);

/* --- rectangles --- */
void c2d_fill_rect(c2d_canvas *c, double x, double y, double w, double h);
void c2d_stroke_rect(c2d_canvas *c, double x, double y, double w, double h);
void c2d_clear_rect(c2d_canvas *c, double x, double y, double w, double h);

/* --- images --- */
/* Draws the premultiplied ARGB32 bitmap (w x h, stride bytes per row) source rectangle
 * (sx,sy,sw,sh) into (dx,dy,dw,dh) under the current transform, alpha, clip and composite.
 * A zero-area source or destination draws nothing. */
c2d_status c2d_draw_image(c2d_canvas *c, const uint8_t *argb, uint32_t w, uint32_t h,
                          uint32_t stride, double sx, double sy, double sw, double sh,
                          double dx, double dy, double dw, double dh);
/* Copies the device rectangle (x,y,w,h) as non-premultiplied RGBA into out (w*h*4 bytes);
 * outside the canvas is transparent black. w*h must be <= C2D_MAX_PIXELS. */
c2d_status c2d_get_image_data(const c2d_canvas *c, int32_t x, int32_t y, uint32_t w, uint32_t h,
                              uint8_t *out);
/* Writes non-premultiplied RGBA (w x h) at (dx,dy), restricted to the dirty rectangle
 * (dirty_x, dirty_y, dirty_w, dirty_h in image coordinates; pass 0,0,w,h for all). Ignores
 * transform, alpha, clip and composite (HTML). */
c2d_status c2d_put_image_data(c2d_canvas *c, const uint8_t *rgba, uint32_t w, uint32_t h,
                              int32_t dx, int32_t dy, int32_t dirty_x, int32_t dirty_y,
                              int32_t dirty_w, int32_t dirty_h);

/* The surface as premultiplied ARGB32 (flushed), valid until the next operation. NULL with
 * zero sides for an empty canvas. */
const uint8_t *c2d_pixels(c2d_canvas *c, uint32_t *w, uint32_t *h, uint32_t *stride);
/* Nonzero once any pixel may have changed since the last c2d_take_dirty. */
int c2d_take_dirty(c2d_canvas *c);

/* --- colors (pure) --- */
/* Parses a CSS color into non-premultiplied rgba in [0,1]. 0 on success, -1 invalid. */
int c2d_parse_color(const char *s, double rgba[4]);
/* HTML serialization: "#rrggbb" when opaque, else "rgba(r, g, b, a)". Returns the length
 * written (cap >= 32 always suffices) or 0 when it does not fit. */
size_t c2d_serialize_color(const double rgba[4], char *out, size_t cap);

#endif /* FREEDOM_CANVAS2D_H */
