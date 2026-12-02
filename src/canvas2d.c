/*
 * canvas2d -- the 2D canvas engine over Cairo (spec/canvas2d.md). See include/canvas2d.h.
 */
#define _GNU_SOURCE
#include "canvas2d.h"

#include <cairo.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "css_color.h"
#include "css_values.h"

/* Inputs beyond this magnitude are clamped: Cairo's 24.8 fixed point (+-8.3M) cannot hold them and an
 * overflow would put the context in a permanent error state (healed below if it happens). */
#define C2D_COORD_LIMIT 4.0e6

typedef struct c2d_style {
    int     kind;              /* 0 color, 1 gradient, 2 none */
    double  rgba[4];
    cairo_pattern_t *grad;     /* owned reference when kind == 1 */
} c2d_style;

typedef struct c2d_state {
    cairo_matrix_t m;
    double   alpha;
    int      op;               /* index into OPS */
    double   line_width;
    c2d_cap  cap;
    c2d_join join;
    double   miter;
    double   dash[C2D_MAX_DASH * 2];
    size_t   ndash;
    double   dash_off;
    int      smooth;
    c2d_style style[2];
    uint32_t clips;            /* non-empty clip() calls folded into this state's clip */
    size_t   clip_data;        /* their path sizes (cairo path data entries) */
} c2d_state;

struct c2d_canvas {
    uint32_t w, h;
    cairo_surface_t *surf;
    cairo_t *cr;
    c2d_state st[C2D_MAX_STATE + 1];
    size_t depth;              /* st[depth] is current */
    size_t overflow;           /* saves past the bound: restores that pop nothing */
    int dirty;
    cairo_path_t *stash;       /* c2d_path_stash */
};

static const struct { const char *name; cairo_operator_t op; } OPS[] = {
    { "source-over", CAIRO_OPERATOR_OVER },         { "source-in", CAIRO_OPERATOR_IN },
    { "source-out", CAIRO_OPERATOR_OUT },           { "source-atop", CAIRO_OPERATOR_ATOP },
    { "destination-over", CAIRO_OPERATOR_DEST_OVER }, { "destination-in", CAIRO_OPERATOR_DEST_IN },
    { "destination-out", CAIRO_OPERATOR_DEST_OUT }, { "destination-atop", CAIRO_OPERATOR_DEST_ATOP },
    { "lighter", CAIRO_OPERATOR_ADD },              { "copy", CAIRO_OPERATOR_SOURCE },
    { "xor", CAIRO_OPERATOR_XOR },                  { "multiply", CAIRO_OPERATOR_MULTIPLY },
    { "screen", CAIRO_OPERATOR_SCREEN },            { "overlay", CAIRO_OPERATOR_OVERLAY },
    { "darken", CAIRO_OPERATOR_DARKEN },            { "lighten", CAIRO_OPERATOR_LIGHTEN },
    { "color-dodge", CAIRO_OPERATOR_COLOR_DODGE },  { "color-burn", CAIRO_OPERATOR_COLOR_BURN },
    { "hard-light", CAIRO_OPERATOR_HARD_LIGHT },    { "soft-light", CAIRO_OPERATOR_SOFT_LIGHT },
    { "difference", CAIRO_OPERATOR_DIFFERENCE },    { "exclusion", CAIRO_OPERATOR_EXCLUSION },
    { "hue", CAIRO_OPERATOR_HSL_HUE },              { "saturation", CAIRO_OPERATOR_HSL_SATURATION },
    { "color", CAIRO_OPERATOR_HSL_COLOR },          { "luminosity", CAIRO_OPERATOR_HSL_LUMINOSITY },
};
#define NOPS (sizeof OPS / sizeof OPS[0])

static int fin(double v) { return isfinite(v); }
static double clampc(double v) {
    return v > C2D_COORD_LIMIT ? C2D_COORD_LIMIT : (v < -C2D_COORD_LIMIT ? -C2D_COORD_LIMIT : v);
}
static c2d_state *cur(c2d_canvas *c) { return &c->st[c->depth]; }
static const c2d_state *ccur(const c2d_canvas *c) { return &c->st[c->depth]; }

static void style_drop(c2d_style *s) {
    if (s->kind == 1 && s->grad != NULL) cairo_pattern_destroy(s->grad);
    s->grad = NULL;
    s->kind = 0;
}
static void style_ref(c2d_style *s) {
    if (s->kind == 1 && s->grad != NULL) cairo_pattern_reference(s->grad);
}

static void state_init(c2d_state *s) {
    memset(s, 0, sizeof *s);
    cairo_matrix_init_identity(&s->m);
    s->alpha = 1.0;
    s->line_width = 1.0;
    s->miter = 10.0;
    s->smooth = 1;
    for (int i = 0; i < 2; ++i) { s->style[i].kind = 0; s->style[i].rgba[3] = 1.0; }
}

/* Degenerate (draws nothing): not invertible, or scaling past C2D_MAX_SCALE, where one CSS
 * pixel becomes geometry no canvas can show and the rasterizer's work is unbounded. */
static int singular(const cairo_matrix_t *m) {
    double det = m->xx * m->yy - m->xy * m->yx;
    if (fabs(m->xx) > C2D_MAX_SCALE || fabs(m->yx) > C2D_MAX_SCALE
        || fabs(m->xy) > C2D_MAX_SCALE || fabs(m->yy) > C2D_MAX_SCALE) return 1;
    return !(fin(det) && fabs(det) > 1e-12);
}

/* Applies the tracked matrix; a singular one leaves Cairo's identity (drawing is skipped). */
static void sync_matrix(c2d_canvas *c) {
    if (c->cr == NULL) return;
    if (singular(&cur(c)->m)) cairo_identity_matrix(c->cr);
    else cairo_set_matrix(c->cr, &cur(c)->m);
}

static void destroy_cr(c2d_canvas *c) {
    if (c->cr != NULL) cairo_destroy(c->cr);
    c->cr = NULL;
    if (c->surf != NULL) cairo_surface_destroy(c->surf);
    c->surf = NULL;
}

/* A Cairo error (overflowing coordinates) is permanent for a cairo_t: start a new one on the
 * same pixels with the tracked state. The clip and the current path are lost. */
static void heal(c2d_canvas *c) {
    if (c->cr == NULL || cairo_status(c->cr) == CAIRO_STATUS_SUCCESS) return;
    cairo_destroy(c->cr);
    c->cr = cairo_create(c->surf);
    for (size_t i = 0; i < c->depth; ++i) cairo_save(c->cr);
    sync_matrix(c);
}

static void reset_state(c2d_canvas *c) {
    for (size_t i = 0; i <= c->depth; ++i) { style_drop(&c->st[i].style[0]); style_drop(&c->st[i].style[1]); }
    c->depth = 0;
    c->overflow = 0;
    state_init(&c->st[0]);
}

static c2d_status alloc_surface(c2d_canvas *c, uint32_t w, uint32_t h) {
    c->w = 0;
    c->h = 0;
    if (w > C2D_MAX_SIDE || h > C2D_MAX_SIDE || (uint64_t)w * (uint64_t)h > C2D_MAX_PIXELS)
        return C2D_ERR_TOO_BIG;
    if (w == 0 || h == 0) return C2D_OK;
    cairo_surface_t *s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, (int)w, (int)h);
    if (cairo_surface_status(s) != CAIRO_STATUS_SUCCESS) { cairo_surface_destroy(s); return C2D_ERR_NOMEM; }
    cairo_t *cr = cairo_create(s);
    if (cairo_status(cr) != CAIRO_STATUS_SUCCESS) { cairo_destroy(cr); cairo_surface_destroy(s); return C2D_ERR_NOMEM; }
    c->surf = s;
    c->cr = cr;
    c->w = w;
    c->h = h;
    return C2D_OK;
}

c2d_status c2d_new(uint32_t w, uint32_t h, c2d_canvas **out) {
    if (out == NULL) return C2D_ERR_NULL_ARG;
    *out = NULL;
    if (w > C2D_MAX_SIDE || h > C2D_MAX_SIDE || (uint64_t)w * (uint64_t)h > C2D_MAX_PIXELS)
        return C2D_ERR_TOO_BIG;
    c2d_canvas *c = (c2d_canvas *)calloc(1, sizeof *c);
    if (c == NULL) return C2D_ERR_NOMEM;
    state_init(&c->st[0]);
    c2d_status s = alloc_surface(c, w, h);
    if (s != C2D_OK) { free(c); return s; }
    *out = c;
    return C2D_OK;
}

void c2d_free(c2d_canvas *c) {
    if (c == NULL) return;
    if (c->stash != NULL) cairo_path_destroy(c->stash);
    reset_state(c);
    destroy_cr(c);
    free(c);
}

c2d_status c2d_resize(c2d_canvas *c, uint32_t w, uint32_t h) {
    if (c == NULL) return C2D_ERR_NULL_ARG;
    if (c->stash != NULL) cairo_path_destroy(c->stash);
    c->stash = NULL;
    reset_state(c);
    destroy_cr(c);
    c->dirty = 1;
    return alloc_surface(c, w, h);
}

uint32_t c2d_width(const c2d_canvas *c)  { return c ? c->w : 0; }
uint32_t c2d_height(const c2d_canvas *c) { return c ? c->h : 0; }

/* --- state --- */

void c2d_save(c2d_canvas *c) {
    if (c == NULL) return;
    if (c->depth >= C2D_MAX_STATE) { c->overflow++; return; }
    c->st[c->depth + 1] = c->st[c->depth];
    style_ref(&c->st[c->depth + 1].style[0]);
    style_ref(&c->st[c->depth + 1].style[1]);
    c->depth++;
    if (c->cr != NULL) cairo_save(c->cr);
}

void c2d_restore(c2d_canvas *c) {
    if (c == NULL) return;
    if (c->overflow > 0) { c->overflow--; return; }
    if (c->depth == 0) return;
    style_drop(&c->st[c->depth].style[0]);
    style_drop(&c->st[c->depth].style[1]);
    c->depth--;
    if (c->cr != NULL) { cairo_restore(c->cr); heal(c); sync_matrix(c); }
}

void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f) {
    if (c == NULL || !fin(a) || !fin(b) || !fin(cc) || !fin(d) || !fin(e) || !fin(f)) return;
    cairo_matrix_init(&cur(c)->m, clampc(a), clampc(b), clampc(cc), clampc(d), clampc(e), clampc(f));
    sync_matrix(c);
}

void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f) {
    if (c == NULL || !fin(a) || !fin(b) || !fin(cc) || !fin(d) || !fin(e) || !fin(f)) return;
    cairo_matrix_t t, r;
    cairo_matrix_init(&t, clampc(a), clampc(b), clampc(cc), clampc(d), clampc(e), clampc(f));
    cairo_matrix_multiply(&r, &t, &cur(c)->m);   /* new = current x t (t applied first) */
    if (!fin(r.xx) || !fin(r.yx) || !fin(r.xy) || !fin(r.yy) || !fin(r.x0) || !fin(r.y0)) return;
    cairo_matrix_init(&cur(c)->m, clampc(r.xx), clampc(r.yx), clampc(r.xy), clampc(r.yy),
                      clampc(r.x0), clampc(r.y0));
    sync_matrix(c);
}

void c2d_get_transform(const c2d_canvas *c, double m[6]) {
    if (m == NULL) return;
    if (c == NULL) { m[0] = 1; m[1] = 0; m[2] = 0; m[3] = 1; m[4] = 0; m[5] = 0; return; }
    const cairo_matrix_t *x = &ccur(c)->m;
    m[0] = x->xx; m[1] = x->yx; m[2] = x->xy; m[3] = x->yy; m[4] = x->x0; m[5] = x->y0;
}

void c2d_set_global_alpha(c2d_canvas *c, double a) {
    if (c == NULL || !fin(a) || a < 0.0 || a > 1.0) return;
    cur(c)->alpha = a;
}
double c2d_global_alpha(const c2d_canvas *c) { return c ? ccur(c)->alpha : 1.0; }

c2d_status c2d_set_composite(c2d_canvas *c, const char *op) {
    if (c == NULL || op == NULL) return C2D_ERR_NULL_ARG;
    for (size_t i = 0; i < NOPS; ++i)
        if (strcmp(op, OPS[i].name) == 0) { cur(c)->op = (int)i; return C2D_OK; }
    return C2D_ERR_INVALID;
}
const char *c2d_composite(const c2d_canvas *c) { return OPS[c ? ccur(c)->op : 0].name; }

void c2d_set_line_width(c2d_canvas *c, double w) {
    if (c == NULL || !fin(w) || w <= 0.0) return;
    cur(c)->line_width = w > C2D_MAX_SCALE ? C2D_MAX_SCALE : w;
}
void c2d_set_line_cap(c2d_canvas *c, c2d_cap cap) {
    if (c != NULL && cap >= C2D_CAP_BUTT && cap <= C2D_CAP_SQUARE) cur(c)->cap = cap;
}
void c2d_set_line_join(c2d_canvas *c, c2d_join join) {
    if (c != NULL && join >= C2D_JOIN_MITER && join <= C2D_JOIN_BEVEL) cur(c)->join = join;
}
void c2d_set_miter_limit(c2d_canvas *c, double m) {
    if (c == NULL || !fin(m) || m <= 0.0) return;
    cur(c)->miter = clampc(m);
}

c2d_status c2d_set_dash(c2d_canvas *c, const double *seg, size_t n, double offset) {
    if (c == NULL || (seg == NULL && n > 0)) return C2D_ERR_NULL_ARG;
    if (n > C2D_MAX_DASH || !fin(offset)) return C2D_ERR_INVALID;
    for (size_t i = 0; i < n; ++i) if (!fin(seg[i]) || seg[i] < 0.0) return C2D_ERR_INVALID;
    c2d_state *s = cur(c);
    size_t k = 0;
    for (int rep = 0; rep < ((n % 2) ? 2 : 1); ++rep)
        for (size_t i = 0; i < n; ++i) s->dash[k++] = clampc(seg[i]);
    s->ndash = k;
    s->dash_off = clampc(offset);
    return C2D_OK;
}

void c2d_set_smoothing(c2d_canvas *c, int on) { if (c != NULL) cur(c)->smooth = on ? 1 : 0; }

void c2d_set_color(c2d_canvas *c, int which, const double rgba[4]) {
    if (c == NULL || rgba == NULL || (which != 0 && which != 1)) return;
    for (int i = 0; i < 4; ++i) if (!fin(rgba[i]) || rgba[i] < 0.0 || rgba[i] > 1.0) return;
    c2d_style *s = &cur(c)->style[which];
    style_drop(s);
    memcpy(s->rgba, rgba, sizeof s->rgba);
    s->kind = 0;
}

c2d_status c2d_set_gradient(c2d_canvas *c, int which, int kind, const double geo[6],
                            const double *stops, size_t n) {
    if (c == NULL || geo == NULL || (stops == NULL && n > 0)) return C2D_ERR_NULL_ARG;
    if ((which != 0 && which != 1) || (kind != 0 && kind != 1) || n > C2D_MAX_STOPS)
        return C2D_ERR_INVALID;
    for (int i = 0; i < 6; ++i) if (!fin(geo[i])) return C2D_ERR_INVALID;
    if (kind == 1 && (geo[2] < 0.0 || geo[5] < 0.0)) return C2D_ERR_INVALID;
    for (size_t i = 0; i < n * 5; ++i) if (!fin(stops[i])) return C2D_ERR_INVALID;
    cairo_pattern_t *p = (kind == 0)
        ? cairo_pattern_create_linear(clampc(geo[0]), clampc(geo[1]), clampc(geo[2]), clampc(geo[3]))
        : cairo_pattern_create_radial(clampc(geo[0]), clampc(geo[1]), clampc(geo[2]),
                                      clampc(geo[3]), clampc(geo[4]), clampc(geo[5]));
    if (cairo_pattern_status(p) != CAIRO_STATUS_SUCCESS) { cairo_pattern_destroy(p); return C2D_ERR_NOMEM; }
    for (size_t i = 0; i < n; ++i) {
        const double *q = stops + i * 5;
        double o = q[0] < 0 ? 0 : (q[0] > 1 ? 1 : q[0]);
        cairo_pattern_add_color_stop_rgba(p, o, q[1], q[2], q[3], q[4]);
    }
    c2d_style *s = &cur(c)->style[which];
    style_drop(s);
    s->kind = (n == 0) ? 2 : 1;   /* a gradient without stops paints transparent black */
    if (n == 0) cairo_pattern_destroy(p); else s->grad = p;
    return C2D_OK;
}

void c2d_set_none(c2d_canvas *c, int which) {
    if (c == NULL || (which != 0 && which != 1)) return;
    style_drop(&cur(c)->style[which]);
    cur(c)->style[which].kind = 2;
}

/* --- path --- */

static int path_ok(c2d_canvas *c) { return c != NULL && c->cr != NULL && !singular(&cur(c)->m); }

void c2d_begin_path(c2d_canvas *c) { if (c != NULL && c->cr != NULL) cairo_new_path(c->cr); }

void c2d_move_to(c2d_canvas *c, double x, double y) {
    if (!path_ok(c) || !fin(x) || !fin(y)) return;
    cairo_move_to(c->cr, clampc(x), clampc(y));
    heal(c);
}

/* HTML "ensure there is a subpath": a lineTo/curve on an empty path starts one there. */
static void ensure_sub(c2d_canvas *c, double x, double y) {
    if (!cairo_has_current_point(c->cr)) cairo_move_to(c->cr, x, y);
}

void c2d_line_to(c2d_canvas *c, double x, double y) {
    if (!path_ok(c) || !fin(x) || !fin(y)) return;
    x = clampc(x); y = clampc(y);
    ensure_sub(c, x, y);
    cairo_line_to(c->cr, x, y);
    heal(c);
}

void c2d_close_path(c2d_canvas *c) {
    if (!path_ok(c) || !cairo_has_current_point(c->cr)) return;
    cairo_close_path(c->cr);
}

void c2d_quad_to(c2d_canvas *c, double cx, double cy, double x, double y) {
    if (!path_ok(c) || !fin(cx) || !fin(cy) || !fin(x) || !fin(y)) return;
    cx = clampc(cx); cy = clampc(cy); x = clampc(x); y = clampc(y);
    ensure_sub(c, cx, cy);
    double x0, y0;
    cairo_get_current_point(c->cr, &x0, &y0);
    cairo_curve_to(c->cr, x0 + 2.0 / 3.0 * (cx - x0), y0 + 2.0 / 3.0 * (cy - y0),
                   x + 2.0 / 3.0 * (cx - x), y + 2.0 / 3.0 * (cy - y), x, y);
    heal(c);
}

void c2d_bezier_to(c2d_canvas *c, double c1x, double c1y, double c2x, double c2y, double x, double y) {
    if (!path_ok(c) || !fin(c1x) || !fin(c1y) || !fin(c2x) || !fin(c2y) || !fin(x) || !fin(y)) return;
    ensure_sub(c, clampc(c1x), clampc(c1y));
    cairo_curve_to(c->cr, clampc(c1x), clampc(c1y), clampc(c2x), clampc(c2y), clampc(x), clampc(y));
    heal(c);
}

/* Sweep normalisation of HTML 4.12.5.1.10: a sweep of at least a full turn is exactly one turn
 * (and bounds Cairo's work for a hostile 1e300 angle). */
static void norm_sweep(double *a0, double *a1, int ccw) {
    double two = 2.0 * M_PI;
    double s = *a1 - *a0;
    if (!ccw && s >= two) { *a1 = *a0 + two; return; }
    if (ccw && -s >= two) { *a1 = *a0 - two; return; }
    double base = fmod(*a0, two);
    double d = fmod(s, two);
    *a0 = base;
    *a1 = base + d;
}

c2d_status c2d_arc(c2d_canvas *c, double x, double y, double r, double a0, double a1, int ccw) {
    if (c == NULL) return C2D_ERR_NULL_ARG;
    if (!fin(x) || !fin(y) || !fin(r) || !fin(a0) || !fin(a1)) return C2D_OK;
    if (r < 0.0) return C2D_ERR_INVALID;
    if (!path_ok(c)) return C2D_OK;
    norm_sweep(&a0, &a1, ccw);
    if (ccw) cairo_arc_negative(c->cr, clampc(x), clampc(y), clampc(r), a0, a1);
    else cairo_arc(c->cr, clampc(x), clampc(y), clampc(r), a0, a1);
    heal(c);
    return C2D_OK;
}

c2d_status c2d_arc_to(c2d_canvas *c, double x1, double y1, double x2, double y2, double r) {
    if (c == NULL) return C2D_ERR_NULL_ARG;
    if (!fin(x1) || !fin(y1) || !fin(x2) || !fin(y2) || !fin(r)) return C2D_OK;
    if (r < 0.0) return C2D_ERR_INVALID;
    if (!path_ok(c)) return C2D_OK;
    x1 = clampc(x1); y1 = clampc(y1); x2 = clampc(x2); y2 = clampc(y2); r = clampc(r);
    if (!cairo_has_current_point(c->cr)) { cairo_move_to(c->cr, x1, y1); return C2D_OK; }
    double x0, y0;
    cairo_get_current_point(c->cr, &x0, &y0);
    double ux = x0 - x1, uy = y0 - y1, vx = x2 - x1, vy = y2 - y1;
    double lu = hypot(ux, uy), lv = hypot(vx, vy);
    double cross = ux * vy - uy * vx;
    if (r == 0.0 || lu == 0.0 || lv == 0.0 || fabs(cross) < 1e-12) {
        cairo_line_to(c->cr, x1, y1);
        heal(c);
        return C2D_OK;
    }
    ux /= lu; uy /= lu; vx /= lv; vy /= lv;
    double cosang = ux * vx + uy * vy;
    double ang = acos(cosang < -1 ? -1 : (cosang > 1 ? 1 : cosang));
    double t = r / tan(ang / 2.0);
    double tx0 = x1 + ux * t, ty0 = y1 + uy * t, tx1 = x1 + vx * t, ty1 = y1 + vy * t;
    double bx = ux + vx, by = uy + vy, bl = hypot(bx, by);
    double dc = r / sin(ang / 2.0);
    double cx = x1 + bx / bl * dc, cy = y1 + by / bl * dc;
    double s0 = atan2(ty0 - cy, tx0 - cx), s1 = atan2(ty1 - cy, tx1 - cx);
    cairo_line_to(c->cr, tx0, ty0);
    if (cross > 0) cairo_arc_negative(c->cr, cx, cy, r, s0, s1);
    else cairo_arc(c->cr, cx, cy, r, s0, s1);
    heal(c);
    return C2D_OK;
}

c2d_status c2d_ellipse(c2d_canvas *c, double x, double y, double rx, double ry, double rot,
                       double a0, double a1, int ccw) {
    if (c == NULL) return C2D_ERR_NULL_ARG;
    if (!fin(x) || !fin(y) || !fin(rx) || !fin(ry) || !fin(rot) || !fin(a0) || !fin(a1)) return C2D_OK;
    if (rx < 0.0 || ry < 0.0) return C2D_ERR_INVALID;
    if (!path_ok(c) || rx == 0.0 || ry == 0.0) return C2D_OK;
    norm_sweep(&a0, &a1, ccw);
    cairo_matrix_t saved;
    cairo_get_matrix(c->cr, &saved);
    cairo_translate(c->cr, clampc(x), clampc(y));
    cairo_rotate(c->cr, fmod(rot, 2.0 * M_PI));
    cairo_scale(c->cr, clampc(rx), clampc(ry));
    if (ccw) cairo_arc_negative(c->cr, 0, 0, 1, a0, a1);
    else cairo_arc(c->cr, 0, 0, 1, a0, a1);
    cairo_set_matrix(c->cr, &saved);
    heal(c);
    return C2D_OK;
}

void c2d_rect(c2d_canvas *c, double x, double y, double w, double h) {
    if (!path_ok(c) || !fin(x) || !fin(y) || !fin(w) || !fin(h)) return;
    cairo_rectangle(c->cr, clampc(x), clampc(y), clampc(w), clampc(h));
    heal(c);
}

/* --- painting --- */

/* Length of the current path in user space (flattened), stopping once it passes `cap`. */
static double path_length(cairo_t *cr, double cap) {
    cairo_path_t *p = cairo_copy_path_flat(cr);
    double len = 0.0, x = 0.0, y = 0.0, sx = 0.0, sy = 0.0;
    if (p == NULL) return 0.0;
    for (int i = 0; p->status == CAIRO_STATUS_SUCCESS && i < p->num_data && len <= cap;
         i += p->data[i].header.length) {
        const cairo_path_data_t *d = &p->data[i];
        if (d->header.type == CAIRO_PATH_MOVE_TO) {
            x = sx = d[1].point.x; y = sy = d[1].point.y;
        } else if (d->header.type == CAIRO_PATH_LINE_TO) {
            len += hypot(d[1].point.x - x, d[1].point.y - y);
            x = d[1].point.x; y = d[1].point.y;
        } else if (d->header.type == CAIRO_PATH_CLOSE_PATH) {
            len += hypot(sx - x, sy - y);
            x = sx; y = sy;
        }
    }
    cairo_path_destroy(p);
    return len;
}

static void apply_line(c2d_canvas *c) {
    const c2d_state *s = cur(c);
    cairo_set_line_width(c->cr, s->line_width);
    cairo_set_line_cap(c->cr, s->cap == C2D_CAP_ROUND ? CAIRO_LINE_CAP_ROUND
                       : (s->cap == C2D_CAP_SQUARE ? CAIRO_LINE_CAP_SQUARE : CAIRO_LINE_CAP_BUTT));
    cairo_set_line_join(c->cr, s->join == C2D_JOIN_ROUND ? CAIRO_LINE_JOIN_ROUND
                        : (s->join == C2D_JOIN_BEVEL ? CAIRO_LINE_JOIN_BEVEL : CAIRO_LINE_JOIN_MITER));
    cairo_set_miter_limit(c->cr, s->miter);
    double total = 0;
    for (size_t i = 0; i < s->ndash; ++i) total += s->dash[i];
    /* A hostile pattern (0.001 px dashes over a 1e7 px path) would make the stroker emit billions
     * of segments: past C2D_MAX_DASH_SEGMENTS the stroke is drawn solid. */
    int dashed = s->ndash > 0 && total > 0;
    if (dashed) {
        double period = total / (double)s->ndash;
        if (path_length(c->cr, period * C2D_MAX_DASH_SEGMENTS) / period > C2D_MAX_DASH_SEGMENTS) dashed = 0;
    }
    if (dashed) cairo_set_dash(c->cr, s->dash, (int)s->ndash, s->dash_off);
    else cairo_set_dash(c->cr, NULL, 0, 0);
}

/* Sets the source for style `which`; returns the extra alpha the caller must still apply
 * (1 when folded into a solid color), or a negative value when nothing would paint. */
static double set_source(c2d_canvas *c, int which) {
    const c2d_state *s = cur(c);
    const c2d_style *st = &s->style[which];
    if (st->kind == 0) {
        cairo_set_source_rgba(c->cr, st->rgba[0], st->rgba[1], st->rgba[2], st->rgba[3] * s->alpha);
        return 1.0;
    }
    if (st->kind == 1 && st->grad != NULL) { cairo_set_source(c->cr, st->grad); return s->alpha; }
    cairo_set_source_rgba(c->cr, 0, 0, 0, 0);
    return 1.0;
}

/* Paints the current path (fill or stroke) under the state's style, alpha and operator. */
static void paint_path(c2d_canvas *c, int which, int evenodd) {
    cairo_t *cr = c->cr;
    cairo_set_operator(cr, OPS[cur(c)->op].op);
    cairo_set_antialias(cr, CAIRO_ANTIALIAS_DEFAULT);
    double extra = set_source(c, which);
    if (which == 1) apply_line(c);
    else cairo_set_fill_rule(cr, evenodd ? CAIRO_FILL_RULE_EVEN_ODD : CAIRO_FILL_RULE_WINDING);
    if (extra < 1.0) {
        cairo_path_t *p = cairo_copy_path(cr);
        cairo_push_group(cr);
        cairo_new_path(cr);
        cairo_append_path(cr, p);
        cairo_set_operator(cr, CAIRO_OPERATOR_OVER);
        if (which == 1) cairo_stroke(cr); else cairo_fill(cr);
        cairo_pop_group_to_source(cr);
        cairo_set_operator(cr, OPS[cur(c)->op].op);
        cairo_paint_with_alpha(cr, extra);
        cairo_new_path(cr);
        cairo_append_path(cr, p);
        cairo_path_destroy(p);
    } else if (which == 1) {
        cairo_stroke_preserve(cr);
    } else {
        cairo_fill_preserve(cr);
    }
    c->dirty = 1;
    heal(c);
}

void c2d_fill(c2d_canvas *c, int evenodd) {
    if (!path_ok(c)) return;
    paint_path(c, 0, evenodd);
}

void c2d_stroke(c2d_canvas *c) {
    if (!path_ok(c)) return;
    paint_path(c, 1, 0);
}

void c2d_clip(c2d_canvas *c, int evenodd) {
    if (c == NULL || c->cr == NULL) return;
    if (singular(&cur(c)->m)) {   /* nothing can be inside a degenerate clip */
        cairo_new_path(c->cr);
        cairo_rectangle(c->cr, 0, 0, 0, 0);
        cairo_clip(c->cr);
        return;
    }
    /* Cairo keeps every non-rectangular clip and intersects them all on each later paint: dozens
     * of clips of huge curves ran the tessellator for minutes (fuzz-c2d). Past the bound the clip
     * becomes empty (fail closed: nothing more is drawn until restore), and the path is kept. */
    c2d_state *st = cur(c);
    cairo_path_t *p = cairo_copy_path(c->cr);
    size_t n = (p != NULL && p->status == CAIRO_STATUS_SUCCESS) ? (size_t)p->num_data : (size_t)-1;
    if (p != NULL) cairo_path_destroy(p);
    if (st->clips >= C2D_MAX_CLIPS || n > C2D_MAX_CLIP_DATA || st->clip_data > C2D_MAX_CLIP_DATA - n) {
        cairo_path_t *keep = cairo_copy_path(c->cr);
        cairo_new_path(c->cr);
        cairo_rectangle(c->cr, 0, 0, 0, 0);
        cairo_clip(c->cr);
        if (keep != NULL) { if (keep->status == CAIRO_STATUS_SUCCESS) cairo_append_path(c->cr, keep); cairo_path_destroy(keep); }
        st->clips = C2D_MAX_CLIPS;
        st->clip_data = C2D_MAX_CLIP_DATA;
        heal(c);
        return;
    }
    st->clips++;
    st->clip_data += n;
    cairo_set_fill_rule(c->cr, evenodd ? CAIRO_FILL_RULE_EVEN_ODD : CAIRO_FILL_RULE_WINDING);
    cairo_clip_preserve(c->cr);
    heal(c);
}

int c2d_is_point_in_path(c2d_canvas *c, double x, double y, int evenodd) {
    if (!path_ok(c) || !fin(x) || !fin(y)) return 0;
    /* (x, y) is in canvas (device) coordinates: map it into the path's user space. */
    cairo_matrix_t inv = cur(c)->m;
    if (cairo_matrix_invert(&inv) != CAIRO_STATUS_SUCCESS) return 0;
    double ux = x, uy = y;
    cairo_matrix_transform_point(&inv, &ux, &uy);
    cairo_set_fill_rule(c->cr, evenodd ? CAIRO_FILL_RULE_EVEN_ODD : CAIRO_FILL_RULE_WINDING);
    return cairo_in_fill(c->cr, ux, uy) ? 1 : 0;
}

void c2d_path_stash(c2d_canvas *c) {
    if (c == NULL || c->cr == NULL) return;
    if (c->stash != NULL) cairo_path_destroy(c->stash);
    c->stash = cairo_copy_path(c->cr);
    cairo_new_path(c->cr);
}

void c2d_path_unstash(c2d_canvas *c) {
    if (c == NULL || c->cr == NULL) return;
    cairo_new_path(c->cr);
    if (c->stash != NULL) {
        if (c->stash->status == CAIRO_STATUS_SUCCESS) cairo_append_path(c->cr, c->stash);
        cairo_path_destroy(c->stash);
        c->stash = NULL;
    }
    heal(c);
}

/* Runs a rectangle operation without disturbing the current path. */
static void rect_op(c2d_canvas *c, double x, double y, double w, double h, int mode) {
    if (!path_ok(c) || !fin(x) || !fin(y) || !fin(w) || !fin(h)) return;
    if (mode != 1 && (w == 0.0 || h == 0.0)) return;
    cairo_path_t *saved = cairo_copy_path(c->cr);
    cairo_new_path(c->cr);
    cairo_rectangle(c->cr, clampc(x), clampc(y), clampc(w), clampc(h));
    if (mode == 2) {
        cairo_save(c->cr);
        cairo_set_operator(c->cr, CAIRO_OPERATOR_CLEAR);
        cairo_fill(c->cr);
        cairo_restore(c->cr);
        c->dirty = 1;
    } else {
        paint_path(c, mode, 0);
    }
    cairo_new_path(c->cr);
    if (saved != NULL) {
        if (saved->status == CAIRO_STATUS_SUCCESS) cairo_append_path(c->cr, saved);
        cairo_path_destroy(saved);
    }
    heal(c);
}

void c2d_fill_rect(c2d_canvas *c, double x, double y, double w, double h)   { rect_op(c, x, y, w, h, 0); }
void c2d_stroke_rect(c2d_canvas *c, double x, double y, double w, double h) { rect_op(c, x, y, w, h, 1); }
void c2d_clear_rect(c2d_canvas *c, double x, double y, double w, double h)  { rect_op(c, x, y, w, h, 2); }

/* --- images --- */

c2d_status c2d_draw_image(c2d_canvas *c, const uint8_t *argb, uint32_t w, uint32_t h,
                          uint32_t stride, double sx, double sy, double sw, double sh,
                          double dx, double dy, double dw, double dh) {
    if (c == NULL || argb == NULL) return C2D_ERR_NULL_ARG;
    if (!fin(sx) || !fin(sy) || !fin(sw) || !fin(sh) || !fin(dx) || !fin(dy) || !fin(dw) || !fin(dh))
        return C2D_OK;
    if (w == 0 || h == 0 || w > C2D_MAX_SIDE || h > C2D_MAX_SIDE || stride < w * 4u) return C2D_ERR_INVALID;
    if (!path_ok(c)) return C2D_OK;
    /* Negative widths flip the rectangle (HTML normalises both rectangles). */
    if (sw < 0) { sx += sw; sw = -sw; }
    if (sh < 0) { sy += sh; sh = -sh; }
    if (dw < 0) { dx += dw; dw = -dw; }
    if (dh < 0) { dy += dh; dh = -dh; }
    /* Clip the source rectangle to the bitmap, shrinking the destination in proportion. */
    double sx1 = sx + sw, sy1 = sy + sh;
    double cx0 = sx < 0 ? 0 : sx, cy0 = sy < 0 ? 0 : sy;
    double cx1 = sx1 > w ? w : sx1, cy1 = sy1 > h ? h : sy1;
    if (sw <= 0 || sh <= 0 || dw <= 0 || dh <= 0 || cx1 <= cx0 || cy1 <= cy0) return C2D_OK;
    double kx = dw / sw, ky = dh / sh;
    double ndx = dx + (cx0 - sx) * kx, ndy = dy + (cy0 - sy) * ky;
    double ndw = (cx1 - cx0) * kx, ndh = (cy1 - cy0) * ky;
    /* An image stretched past C2D_MAX_SCALE (or squeezed below its inverse) is unbounded or
     * degenerate device work: nothing is drawn (fuzz-c2d: Cairo crashed on such a matrix). */
    if (!fin(kx) || !fin(ky) || !fin(ndx) || !fin(ndy) || !fin(ndw) || !fin(ndh)
        || kx > C2D_MAX_SCALE || ky > C2D_MAX_SCALE || kx < 1.0 / C2D_MAX_SCALE || ky < 1.0 / C2D_MAX_SCALE)
        return C2D_OK;
    /* The pattern matrix (device -> image) is 16.16 fixed point inside pixman: with the canvas
     * transform folded in, every entry of it and of its inverse must fit, or Cairo crashes
     * (fuzz-c2d: a 78129 scale times a 41531 stretch). */
    {
        cairo_matrix_t d, step;
        d = cur(c)->m;
        cairo_matrix_init_translate(&step, ndx, ndy);
        cairo_matrix_multiply(&d, &step, &d);
        cairo_matrix_init_scale(&step, kx, ky);
        cairo_matrix_multiply(&d, &step, &d);
        cairo_matrix_init_translate(&step, -cx0, -cy0);
        cairo_matrix_multiply(&d, &step, &d);
        cairo_matrix_t inv = d;
        if (cairo_matrix_invert(&inv) != CAIRO_STATUS_SUCCESS) return C2D_OK;
        const double lim = 30000.0;
        const double e[12] = { d.xx, d.yx, d.xy, d.yy, d.x0, d.y0, inv.xx, inv.yx, inv.xy, inv.yy, inv.x0, inv.y0 };
        for (int i = 0; i < 12; ++i) if (!fin(e[i]) || fabs(e[i]) > lim) return C2D_OK;
    }

    int cst = cairo_format_stride_for_width(CAIRO_FORMAT_ARGB32, (int)w);
    if (cst < 0 || (uint32_t)cst != stride) {
        /* Cairo wants its own stride: the bridge always hands tight ARGB32, so any other
         * stride is refused rather than copied. */
        if ((uint32_t)cst > stride) return C2D_ERR_INVALID;
    }
    /* Drawing a canvas onto itself reads a snapshot, never the target being written (Cairo
     * crashes on a source aliasing its destination; fuzz-c2d). */
    uint8_t *copy = NULL;
    const uint8_t *own = (c->surf != NULL) ? cairo_image_surface_get_data(c->surf) : NULL;
    size_t own_len = (c->surf != NULL) ? (size_t)cairo_image_surface_get_stride(c->surf) * c->h : 0;
    size_t src_len = (size_t)stride * h;
    if (own != NULL && argb < own + own_len && own < argb + src_len) {
        copy = (uint8_t *)malloc(src_len);
        if (copy == NULL) return C2D_ERR_NOMEM;
        memcpy(copy, argb, src_len);
        argb = copy;
    }
    cairo_surface_t *src = cairo_image_surface_create_for_data((unsigned char *)(uintptr_t)argb,
                                                               CAIRO_FORMAT_ARGB32, (int)w, (int)h,
                                                               (int)stride);
    if (cairo_surface_status(src) != CAIRO_STATUS_SUCCESS) { cairo_surface_destroy(src); free(copy); return C2D_ERR_NOMEM; }
    cairo_t *cr = c->cr;
    cairo_path_t *saved = cairo_copy_path(cr);
    cairo_save(cr);
    cairo_new_path(cr);
    cairo_rectangle(cr, clampc(ndx), clampc(ndy), clampc(ndw), clampc(ndh));
    cairo_clip(cr);
    cairo_translate(cr, clampc(ndx), clampc(ndy));
    cairo_scale(cr, kx, ky);
    cairo_set_source_surface(cr, src, -cx0, -cy0);
    cairo_pattern_set_filter(cairo_get_source(cr), cur(c)->smooth ? CAIRO_FILTER_GOOD : CAIRO_FILTER_NEAREST);
    cairo_pattern_set_extend(cairo_get_source(cr), CAIRO_EXTEND_PAD);
    cairo_set_operator(cr, OPS[cur(c)->op].op);
    if (cairo_status(cr) == CAIRO_STATUS_SUCCESS) cairo_paint_with_alpha(cr, cur(c)->alpha);
    cairo_restore(cr);
    cairo_new_path(cr);
    if (saved != NULL) {
        if (saved->status == CAIRO_STATUS_SUCCESS) cairo_append_path(cr, saved);
        cairo_path_destroy(saved);
    }
    cairo_surface_destroy(src);
    free(copy);
    c->dirty = 1;
    heal(c);
    return C2D_OK;
}

c2d_status c2d_get_image_data(const c2d_canvas *c, int32_t x, int32_t y, uint32_t w, uint32_t h,
                              uint8_t *out) {
    if (c == NULL || out == NULL) return C2D_ERR_NULL_ARG;
    if ((uint64_t)w * (uint64_t)h > C2D_MAX_PIXELS) return C2D_ERR_TOO_BIG;
    memset(out, 0, (size_t)w * (size_t)h * 4u);
    if (c->surf == NULL) return C2D_OK;
    cairo_surface_flush(c->surf);
    const uint8_t *d = cairo_image_surface_get_data(c->surf);
    int st = cairo_image_surface_get_stride(c->surf);
    if (d == NULL) return C2D_OK;
    for (uint32_t j = 0; j < h; ++j) {
        int64_t yy = (int64_t)y + j;
        if (yy < 0 || yy >= (int64_t)c->h) continue;
        for (uint32_t i = 0; i < w; ++i) {
            int64_t xx = (int64_t)x + i;
            if (xx < 0 || xx >= (int64_t)c->w) continue;
            uint32_t p;
            memcpy(&p, d + (size_t)yy * (size_t)st + (size_t)xx * 4u, 4);
            uint32_t a = p >> 24, r = (p >> 16) & 0xFFu, g = (p >> 8) & 0xFFu, b = p & 0xFFu;
            uint8_t *o = out + ((size_t)j * w + i) * 4u;
            if (a == 0) continue;
            o[0] = (uint8_t)((r * 255u + a / 2u) / a);
            o[1] = (uint8_t)((g * 255u + a / 2u) / a);
            o[2] = (uint8_t)((b * 255u + a / 2u) / a);
            o[3] = (uint8_t)a;
        }
    }
    return C2D_OK;
}

c2d_status c2d_put_image_data(c2d_canvas *c, const uint8_t *rgba, uint32_t w, uint32_t h,
                              int32_t dx, int32_t dy, int32_t dirty_x, int32_t dirty_y,
                              int32_t dirty_w, int32_t dirty_h) {
    if (c == NULL || rgba == NULL) return C2D_ERR_NULL_ARG;
    if ((uint64_t)w * (uint64_t)h > C2D_MAX_PIXELS) return C2D_ERR_TOO_BIG;
    if (c->surf == NULL) return C2D_OK;
    /* HTML: negative dirty sizes flip; then clamp the dirty rectangle to the image. */
    int64_t rx = dirty_x, ry = dirty_y, rw = dirty_w, rh = dirty_h;
    if (rw < 0) { rx += rw; rw = -rw; }
    if (rh < 0) { ry += rh; rh = -rh; }
    if (rx < 0) { rw += rx; rx = 0; }
    if (ry < 0) { rh += ry; ry = 0; }
    if (rx + rw > (int64_t)w) rw = (int64_t)w - rx;
    if (ry + rh > (int64_t)h) rh = (int64_t)h - ry;
    if (rw <= 0 || rh <= 0) return C2D_OK;
    cairo_surface_flush(c->surf);
    uint8_t *d = cairo_image_surface_get_data(c->surf);
    int st = cairo_image_surface_get_stride(c->surf);
    if (d == NULL) return C2D_OK;
    for (int64_t j = ry; j < ry + rh; ++j) {
        int64_t yy = (int64_t)dy + j;
        if (yy < 0 || yy >= (int64_t)c->h) continue;
        for (int64_t i = rx; i < rx + rw; ++i) {
            int64_t xx = (int64_t)dx + i;
            if (xx < 0 || xx >= (int64_t)c->w) continue;
            const uint8_t *s = rgba + ((size_t)j * w + (size_t)i) * 4u;
            uint32_t a = s[3];
            uint32_t r = (s[0] * a + 127u) / 255u, g = (s[1] * a + 127u) / 255u, b = (s[2] * a + 127u) / 255u;
            uint32_t p = (a << 24) | (r << 16) | (g << 8) | b;
            memcpy(d + (size_t)yy * (size_t)st + (size_t)xx * 4u, &p, 4);
        }
    }
    cairo_surface_mark_dirty(c->surf);
    c->dirty = 1;
    return C2D_OK;
}

const uint8_t *c2d_pixels(c2d_canvas *c, uint32_t *w, uint32_t *h, uint32_t *stride) {
    if (w) *w = 0;
    if (h) *h = 0;
    if (stride) *stride = 0;
    if (c == NULL || c->surf == NULL) return NULL;
    cairo_surface_flush(c->surf);
    if (w) *w = c->w;
    if (h) *h = c->h;
    if (stride) *stride = (uint32_t)cairo_image_surface_get_stride(c->surf);
    return cairo_image_surface_get_data(c->surf);
}

int c2d_take_dirty(c2d_canvas *c) {
    if (c == NULL) return 0;
    int d = c->dirty;
    c->dirty = 0;
    return d;
}

/* --- colors --- */

/* Alpha of a color token, exactly: the 4th component of a function (comma or slash form) or
 * the hex digits; 1 when there is none. -1 when the component is malformed. */
static double token_alpha(const char *s) {
    size_t n = strlen(s);
    if (s[0] == '#') {
        if (n == 5) { int v = isdigit((unsigned char)s[4]) ? s[4] - '0' : (tolower((unsigned char)s[4]) - 'a' + 10); return (v * 17) / 255.0; }
        if (n == 9) {
            unsigned v = 0;
            if (sscanf(s + 7, "%2x", &v) != 1) return -1;
            return v / 255.0;
        }
        return 1.0;
    }
    const char *lp = strchr(s, '(');
    const char *rp = strrchr(s, ')');
    if (lp == NULL || rp == NULL || rp < lp) return 1.0;
    const char *slash = memchr(lp, '/', (size_t)(rp - lp));
    const char *start = NULL;
    if (slash != NULL) {
        start = slash + 1;
    } else {
        int commas = 0;
        for (const char *p = lp; p < rp; ++p) if (*p == ',') { commas++; if (commas == 3) start = p + 1; }
        if (start == NULL) return 1.0;
    }
    char buf[32];
    size_t len = (size_t)(rp - start);
    if (len >= sizeof buf) return -1;
    memcpy(buf, start, len);
    buf[len] = '\0';
    char *end = NULL;
    double v = strtod(buf, &end);
    if (end == buf || !fin(v)) return -1;
    while (*end == ' ' || *end == '\t') end++;
    if (*end == '%') { v /= 100.0; end++; }
    while (*end == ' ' || *end == '\t') end++;
    if (*end != '\0') return -1;
    return v < 0 ? 0 : (v > 1 ? 1 : v);
}

int c2d_parse_color(const char *s, double rgba[4]) {
    if (s == NULL || rgba == NULL) return -1;
    char buf[256];
    size_t n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n - 1])) n--;
    while (n > 0 && isspace((unsigned char)*s)) { s++; n--; }
    if (n == 0 || n >= sizeof buf) return -1;
    for (size_t i = 0; i < n; ++i) buf[i] = (char)tolower((unsigned char)s[i]);
    buf[n] = '\0';
    if (strcmp(buf, "transparent") == 0) { rgba[0] = rgba[1] = rgba[2] = rgba[3] = 0; return 0; }
    if (strcmp(buf, "currentcolor") == 0) { rgba[0] = rgba[1] = rgba[2] = 0; rgba[3] = 1; return 0; }
    int c = cv_parse_color_t7(buf);
    if (c < 0) return -1;
    double a = token_alpha(buf);
    if (a < 0) return -1;
    rgba[0] = ((c >> 16) & 0xFF) / 255.0;
    rgba[1] = ((c >> 8) & 0xFF) / 255.0;
    rgba[2] = (c & 0xFF) / 255.0;
    rgba[3] = a;
    return 0;
}

size_t c2d_serialize_color(const double rgba[4], char *out, size_t cap) {
    if (rgba == NULL || out == NULL || cap == 0) return 0;
    int r = (int)lround(rgba[0] * 255.0), g = (int)lround(rgba[1] * 255.0), b = (int)lround(rgba[2] * 255.0);
    int k;
    if (rgba[3] >= 1.0) {
        k = snprintf(out, cap, "#%02x%02x%02x", r & 0xFF, g & 0xFF, b & 0xFF);
    } else {
        char a[24];
        int ak = snprintf(a, sizeof a, "%.6g", rgba[3]);
        if (ak < 0 || (size_t)ak >= sizeof a) return 0;
        k = snprintf(out, cap, "rgba(%d, %d, %d, %s)", r, g, b, a);
    }
    if (k < 0 || (size_t)k >= cap) { out[0] = '\0'; return 0; }
    return (size_t)k;
}
