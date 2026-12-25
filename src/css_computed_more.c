/*
 * css_computed_more -- the computed values that are a keyword, a colour or a list: what a page reads
 * back to run its effects (transform, transitions, shadows, backgrounds). Contract: css_computed.h.
 * What the cascade does not keep exactly is not answered here: the caller falls back to the initial
 * value rather than to a guess.
 */
#include "css_computed.h"

#include <math.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- output: all of it or nothing ---- */
typedef struct wr { char *o; size_t n, cap; int bad; } wr;

__attribute__((format(printf, 2, 3)))
static void add(wr *w, const char *fmt, ...) {
    if (w->bad) return;
    va_list ap;
    va_start(ap, fmt);
    int r = vsnprintf(w->o + w->n, w->cap - w->n, fmt, ap);
    va_end(ap);
    if (r < 0 || (size_t)r >= w->cap - w->n) w->bad = 1;
    else w->n += (size_t)r;
}

static int neg(int v) { return v < 0 && v != -1; }

/* A packed colour: 0xRRGGBB with its transparency in the top 7 bits. */
static void colour(wr *w, int c) {
    int t = c >> 24 & 0x7f, r = c >> 16 & 255, g = c >> 8 & 255, b = c & 255;
    if (t == 0) add(w, "rgb(%d, %d, %d)", r, g, b);
    else add(w, "rgba(%d, %d, %d, %g)", r, g, b, t == 127 ? 0.0 : floor((1.0 - t / 127.0) * 100.0 + .5) / 100.0);
}

static int text_colour(const ccm_input *in) {
    return in->st->color >= 0 ? in->st->color : in->inherited_color >= 0 ? in->inherited_color : 0;
}

/* ---- keywords ---- */
typedef struct kw { const char *prop; size_t at; const char *names[24]; } kw;
#define AT(f) offsetof(css_style, f)
static const kw KW[] = {
    { "align-self", AT(align_self), { NULL, "auto", "stretch", "flex-start", "flex-end", "center", "baseline" } },
    { "align-content", AT(align_content), { NULL, NULL, "stretch", "flex-start", "flex-end", "center", NULL, "space-between", "space-around", "space-evenly" } },
    { "justify-items", AT(justify_items), { NULL, NULL, "stretch", "start", "end", "center", "baseline" } },
    { "justify-self", AT(justify_self), { NULL, "auto", "stretch", "start", "end", "center", "baseline" } },
    { "direction", AT(direction), { NULL, "ltr", "rtl" } },
    { "border-collapse", AT(border_collapse), { NULL, "collapse", "separate" } },
    { "empty-cells", AT(empty_cells), { NULL, "show", "hide" } },
    { "caption-side", AT(caption_side), { NULL, "top", "bottom" } },
    { "table-layout", AT(table_layout), { NULL, "auto", "fixed" } },
    { "font-variant-caps", AT(font_variant), { NULL, "normal", "small-caps", "all-small-caps" } },
    { "hyphens", AT(hyphens), { NULL, "none", "manual", "auto" } },
    { "user-select", AT(user_select), { NULL, "none", "text", "all", "auto" } },
    { "appearance", AT(appearance), { NULL, "auto", "none" } },
    { "pointer-events", AT(pointer_events), { NULL, "auto", "none" } },
    { "background-repeat", AT(bg_repeat), { NULL, "repeat", "no-repeat", "repeat-x", "repeat-y", "space", "round" } },
    { "background-clip", AT(bg_clip), { NULL, "border-box", "padding-box", "content-box", "text" } },
    { "background-origin", AT(bg_origin), { NULL, "padding-box", "border-box", "content-box" } },
    { "background-attachment", AT(bg_attachment), { NULL, "scroll", "fixed", "local" } },
    { "isolation", AT(isolation), { NULL, "auto", "isolate" } },
    { "content-visibility", AT(content_visibility), { NULL, "visible", "auto", "hidden" } },
    { "image-rendering", AT(image_rendering), { NULL, "auto", "pixelated", "crisp-edges" } },
    { "color-scheme", AT(color_scheme), { NULL, "normal", NULL, "dark", "light dark" } },
    { "print-color-adjust", AT(print_color_adjust), { NULL, "economy", "exact" } },
    { "forced-color-adjust", AT(forced_color_adjust), { NULL, "auto", "none" } },
    { "mix-blend-mode", AT(mix_blend_mode), { NULL, "normal", "multiply", "screen", "overlay", "darken", "lighten", "color-dodge", "color-burn",
        "difference", "exclusion", "hue", "saturation", "color", "luminosity", "plus-lighter" } },
    { "object-fit", AT(object_fit), { NULL, "fill", "contain", "cover", "none", "scale-down" } },
    { "list-style-position", AT(list_style_pos), { NULL, "outside", "inside" } },
    { "list-style-type", AT(list_style), { NULL, "none", "disc", "circle", "square", "decimal", "lower-alpha", "upper-alpha", "lower-roman", "upper-roman" } },
    { "font-kerning", AT(font_kerning), { NULL, "auto", "normal", "none" } },
    { "text-rendering", AT(text_rendering), { NULL, "auto", "optimizespeed", "optimizelegibility", "geometricprecision" } },
    { "resize", AT(resize), { NULL, "none", "both", "horizontal", "vertical" } },
    { "scroll-behavior", AT(scroll_behavior), { NULL, "auto", "smooth" } },
    { "touch-action", AT(touch_action), { NULL, "auto", "none", "manipulation" } },
    { "overscroll-behavior-x", AT(overscroll_behavior), { NULL, "auto", "contain", "none" } },
    { "overscroll-behavior-y", AT(overscroll_behavior), { NULL, "auto", "contain", "none" } },
    { "backface-visibility", AT(backface_visibility), { NULL, "visible", "hidden" } },
    { "column-fill", AT(column_fill), { NULL, "balance", "auto" } },
    { "column-span", AT(column_span), { NULL, "none", "all" } },
    { "column-rule-style", AT(column_rule_style), { NULL, "none", "hidden", "solid", "dashed", "dotted", "double", "groove", "ridge", "inset", "outset" } },
    { "outline-style", AT(outline_style), { NULL, "none", "none", "solid", "dashed", "dotted", "double", "groove", "ridge", "inset", "outset" } },
    { "text-overflow", AT(text_overflow), { NULL, "clip", "ellipsis" } },
    { "word-break", AT(word_break), { NULL, "normal", "break-all", NULL, NULL, "keep-all" } },
    { "overflow-wrap", AT(word_break), { NULL, "normal", NULL, "break-word", "anywhere" } },
    { "text-decoration-style", AT(text_decoration_style), { NULL, "solid", "double", "dotted", "dashed", "wavy" } },
    { "grid-auto-flow", AT(grid_auto_flow), { NULL, "row", "column" } },
};

/* ---- lengths ---- */
static const struct { const char *prop; size_t at; } PX[] = {
    { "outline-offset", AT(outline_offset) }, { "text-indent", AT(text_indent) }, { "border-spacing", AT(border_spacing) },
    { "column-rule-width", AT(column_rule_width) }, { "row-gap", AT(row_gap) }, { "outline-width", AT(outline_width) },
    { "scroll-margin-top", AT(scroll_margin_top) }, { "scroll-margin-bottom", AT(scroll_margin_bottom) },
    { "scroll-padding-top", AT(scroll_pad_top) }, { "scroll-padding-bottom", AT(scroll_pad_bottom) } };

/* A colour of its own, or the text's. */
static const struct { const char *prop; size_t at; } COL[] = {
    { "border-top-color", AT(border_top_color) }, { "border-right-color", AT(border_right_color) },
    { "border-bottom-color", AT(border_bottom_color) }, { "border-left-color", AT(border_left_color) },
    { "outline-color", AT(outline_color) }, { "caret-color", AT(caret_color) }, { "column-rule-color", AT(column_rule_color) },
    { "text-decoration-color", AT(text_decoration_color) }, { "-webkit-text-fill-color", AT(text_fill_color) },
    { "text-emphasis-color", (size_t)-1 }, { "-webkit-text-stroke-color", (size_t)-1 } };

static int at(const css_style *s, size_t off) { int v; memcpy(&v, (const char *)s + off, sizeof v); return v; }

/* "5px", "10%" or both. */
static void lp(wr *w, int px, int pm) {
    if (px == CSS_LEN_AUTO) { add(w, "auto"); return; }
    if (px == CSS_LEN_UNSET) px = 0;
    if (pm == 0) add(w, "%dpx", px);
    else if (px == 0) add(w, "%g%%", pm / 10.0);
    else add(w, "calc(%g%% %c %dpx)", pm / 10.0, px < 0 ? '-' : '+', px < 0 ? -px : px);
}

static void transform(const ccm_input *in, wr *w) {
    const css_style *s = in->st;
    cmo_vals v;
    css_motion_vals(s, &v);
    if (s->transform_tx == CSS_LEN_UNSET && s->transform_ty == CSS_LEN_UNSET && s->transform_sx == CSS_LEN_UNSET && s->transform_sy == CSS_LEN_UNSET &&
        s->transform_rotate == CSS_LEN_UNSET && s->transform_skx == CSS_LEN_UNSET && s->transform_sky == CSS_LEN_UNSET &&
        s->pct[CSS_PCT_TRANSLATE_X] == 0 && s->pct[CSS_PCT_TRANSLATE_Y] == 0) { add(w, "none"); return; }
    ccm_matrix(w->o, w->cap, &v, in->box_w, in->box_h);
    w->n = strlen(w->o);
}

size_t ccm_matrix(char *out, size_t cap, const cmo_vals *v, double bw, double bh) {
    const double D = 3.14159265358979323846 / 180.0;
    double r = v->v[CMO_V_ROT] * D, c = cos(r), s = sin(r), sx = v->v[CMO_V_SX], sy = v->v[CMO_V_SY];
    double kx = tan(v->v[CMO_V_SKX] * D), ky = tan(v->v[CMO_V_SKY] * D);
    /* rotate, then scale, then skew: the order box_transform_matrix paints in */
    double a = c * sx, b = s * sx, e = -s * sy, f = c * sy;
    double m[6] = { a + e * ky, b + f * ky, a * kx + e, b * kx + f,
                    v->v[CMO_V_TX] + v->v[CMO_V_TXP] * (bw > 0 ? bw : 0), v->v[CMO_V_TY] + v->v[CMO_V_TYP] * (bh > 0 ? bh : 0) };
    for (int i = 0; i < 6; ++i) if (fabs(m[i]) < 5e-7) m[i] = 0;
    int n = snprintf(out, cap, "matrix(%g, %g, %g, %g, %g, %g)", m[0], m[1], m[2], m[3], m[4], m[5]);
    if (n < 0 || (size_t)n >= cap) { if (cap > 0) out[0] = '\0'; return 0; }
    return (size_t)n;
}

static void shadow_layer(wr *w, int c, const int v[4], int inset) {
    if (w->n > 0) add(w, ", ");
    colour(w, c);
    add(w, " %dpx %dpx %dpx %dpx%s", v[0], v[1], v[2], v[3], inset == 1 ? " inset" : "");
}

static void box_shadow(const css_style *s, wr *w) {
    if (s->box_shadow_color == -1 && s->box_shadow_n < 1) { add(w, "none"); return; }
    const int v[4] = { s->shadow2_dx, s->shadow2_dy, s->shadow2_blur, s->shadow2_spread };
    shadow_layer(w, s->box_shadow_color == -1 ? 0 : s->box_shadow_color, v, s->box_shadow_inset);
    for (int i = 0; i + 1 < s->box_shadow_n && i < CSS_BSHADOW_LAYERS - 1; ++i)
        shadow_layer(w, s->box_shadow_x[i][4], s->box_shadow_x[i], s->box_shadow_x[i][5]);
}

static void filter(const css_style *s, wr *w) {
    const struct { const char *f; int v, id; double by; const char *u; } F[] = {
        { "blur", s->filter_blur, 0, 1, "px" }, { "grayscale", s->filter_grayscale, 0, 100, "" }, { "brightness", s->filter_brightness, 0, 100, "" },
        { "contrast", s->filter_contrast, 0, 100, "" }, { "sepia", s->filter_sepia, 0, 100, "" }, { "invert", s->filter_invert, 0, 100, "" },
        { "saturate", s->filter_saturate, 0, 100, "" }, { "hue-rotate", s->filter_hue_rotate, 0, 1, "deg" } };
    for (size_t i = 0; i < sizeof F / sizeof *F; ++i)
        if (F[i].v > 0) add(w, "%s%s(%g%s)", w->n > 0 ? " " : "", F[i].f, F[i].v / F[i].by, F[i].u);
    if (s->filter_drop_color != -1) {
        add(w, "%sdrop-shadow(", w->n > 0 ? " " : "");
        colour(w, s->filter_drop_color);
        add(w, " %dpx %dpx %dpx)", s->filter_drop_dx, s->filter_drop_dy, s->filter_drop_blur);
    }
    if (w->n == 0) add(w, "none");
}

static void background_image(const css_style *s, wr *w) {
    if (s->bg_image_url[0] != '\0') {
        add(w, "url(\"%s\")", s->bg_image_url);
        if (s->bg_image_url2[0] != '\0') add(w, ", url(\"%s\")", s->bg_image_url2);
        return;
    }
    if (s->bg_grad_n < 2) { add(w, "none"); return; }
    if (s->bg_grad_radial != 0) return;              /* its shape is kept resolved, not as written */
    if (s->bg_grad_angle == 180) add(w, "linear-gradient(");
    else add(w, "linear-gradient(%ddeg, ", s->bg_grad_angle);
    int even = 1;
    for (int i = 0; i < s->bg_grad_n && i < CSS_GRAD_STOPS_MAX; ++i)
        even &= s->bg_grad_pos[i] <= 0 ? i == 0 || s->bg_grad_pos[i] < 0 : abs(s->bg_grad_pos[i] - 1000 * i / (s->bg_grad_n - 1)) <= 1;
    for (int i = 0; i < s->bg_grad_n && i < CSS_GRAD_STOPS_MAX; ++i) {
        if (i > 0) add(w, ", ");
        colour(w, s->bg_grad_c[i]);
        if (!even && s->bg_grad_pos[i] >= 0) add(w, " %g%%", s->bg_grad_pos[i] / 10.0);
    }
    add(w, ")");
    if (s->bg_image_url2[0] != '\0') add(w, ", url(\"%s\")", s->bg_image_url2);
}

static void tracks(wr *w, int n, const int *t) {
    if (n <= 0) return;
    for (int i = 0; i < n && i < CSS_GRID_TRACKS_MAX; ++i) {
        if (t[i] < 0 || t[i] > CSS_LEN_MAX) { w->n = 0; w->bad = 1; return; }    /* fr, auto…: the used size is the layout's */
        add(w, "%s%dpx", i > 0 ? " " : "", t[i]);
    }
}

static int flow_relative(const ccm_input *in, const char *prop, char *out, size_t cap, size_t *n) {
    static const char *const PRE[] = { "margin", "padding", "inset", "border", "scroll-margin", "scroll-padding" };
    static const char *const SIDE[2][2][2] = { { { "top", "top" }, { "bottom", "bottom" } }, { { "left", "right" }, { "right", "left" } } };
    static const struct { const char *from, *to; } SIZE[] = { { "block-size", "height" }, { "min-block-size", "min-height" }, { "max-block-size", "max-height" },
        { "min-inline-size", "min-width" }, { "max-inline-size", "max-width" }, { "overflow-block", "overflow-y" }, { "overflow-inline", "overflow-x" } };
    int rtl = in->st->direction == CSS_DIR_RTL;
    for (size_t i = 0; i < sizeof SIZE / sizeof *SIZE; ++i)
        if (strcmp(prop, SIZE[i].from) == 0) { *n = ccm_get(in, SIZE[i].to, out, cap); return 1; }
    for (size_t i = 0; i < sizeof PRE / sizeof *PRE; ++i) {
        size_t l = strlen(PRE[i]);
        if (strncmp(prop, PRE[i], l) != 0 || prop[l] != '-') continue;
        const char *p = prop + l + 1;
        int inl = strncmp(p, "inline-", 7) == 0;
        if (!inl && strncmp(p, "block-", 6) != 0) continue;
        p += inl ? 7 : 6;
        int end = strncmp(p, "end", 3) == 0;
        if (!end && strncmp(p, "start", 5) != 0) continue;
        p += end ? 3 : 5;
        const char *side = SIDE[inl][end][rtl];
        char phys[48];
        int k = strcmp(PRE[i], "inset") == 0 ? snprintf(phys, sizeof phys, "%s%s", side, p) : snprintf(phys, sizeof phys, "%s-%s%s", PRE[i], side, p);
        *n = k > 0 && (size_t)k < sizeof phys ? ccm_get(in, phys, out, cap) : 0;
        return 1;
    }
    return 0;
}

/* 1 when prop is answered, written or left empty on purpose. */
static int special(const ccm_input *in, const char *p, wr *w) {
    const css_style *s = in->st;
#define IS(x) (strcmp(p, x) == 0)
    if (IS("transform")) transform(in, w);
    else if (IS("transform-origin")) {
        if (in->box_w < 0) return 1;
        double x = s->transform_ox == CSS_LEN_UNSET ? 50 : s->transform_ox, y = s->transform_oy == CSS_LEN_UNSET ? 50 : s->transform_oy;
        add(w, "%gpx %gpx", floor(in->box_w * x * 10 + .5) / 1000, floor(in->box_h * y * 10 + .5) / 1000);
    } else if (IS("perspective-origin")) {
        if (in->box_w >= 0) add(w, "%gpx %gpx", in->box_w / 2, in->box_h / 2);
    } else if (IS("box-shadow")) box_shadow(s, w);
    else if (IS("text-shadow")) {
        if (s->shadow_color == -1) add(w, "none");         /* its blur is not kept: only "none" is exact */
    } else if (IS("filter")) filter(s, w);
    else if (IS("backdrop-filter")) { if (s->backdrop_blur > 0) add(w, "blur(%dpx)", s->backdrop_blur); else add(w, "none"); }
    else if (IS("background-image")) background_image(s, w);
    else if (IS("background-position-x")) { if (s->bg_pos_x == CSS_LEN_UNSET && s->pct[CSS_PCT_BG_POS_X] == 0) add(w, "0%%"); else lp(w, s->bg_pos_x, s->pct[CSS_PCT_BG_POS_X]); }
    else if (IS("background-position-y")) { if (s->bg_pos_y == CSS_LEN_UNSET && s->pct[CSS_PCT_BG_POS_Y] == 0) add(w, "0%%"); else lp(w, s->bg_pos_y, s->pct[CSS_PCT_BG_POS_Y]); }
    else if (IS("background-size")) {
        if (s->bg_size == CSS_BGS_COVER || s->bg_size == CSS_BGS_CONTAIN) add(w, s->bg_size == CSS_BGS_COVER ? "cover" : "contain");
        else if (s->bg_size_w == CSS_LEN_UNSET && s->bg_size_h == CSS_LEN_UNSET && s->pct[CSS_PCT_BG_SIZE_W] == 0) add(w, "auto");
        else {
            lp(w, s->bg_size_w == CSS_LEN_UNSET && s->pct[CSS_PCT_BG_SIZE_W] == 0 ? CSS_LEN_AUTO : s->bg_size_w, s->pct[CSS_PCT_BG_SIZE_W]);
            if (s->bg_size_h != CSS_LEN_AUTO && (s->bg_size_h != CSS_LEN_UNSET || s->pct[CSS_PCT_BG_SIZE_H] != 0)) { add(w, " "); lp(w, s->bg_size_h, s->pct[CSS_PCT_BG_SIZE_H]); }
        }
    } else if (IS("letter-spacing") || IS("word-spacing")) {
        int v = p[0] == 'l' ? s->letter_spacing : s->word_spacing;
        if (v == CSS_LEN_UNSET || v == 0) add(w, p[0] == 'l' ? "normal" : "0px"); else add(w, "%gpx", (double)v / CSS_SPACING_ONE);
    } else if (IS("tab-size")) add(w, "%d", s->tab_size > 0 ? s->tab_size : 8);
    else if (IS("order")) add(w, "%d", s->order == CSS_LEN_UNSET ? 0 : s->order);
    else if (IS("aspect-ratio")) {
        int a = s->aspect_num, b = s->aspect_den;
        while (a > 0 && b > 0) { int t = a % b; a = b; b = t; }     /* a: their divisor */
        if (s->aspect_num > 0 && s->aspect_den > 0) add(w, "%d / %d", s->aspect_num / a, s->aspect_den / a); else add(w, "auto");
    }
    else if (IS("column-count")) { if (s->column_count > 0) add(w, "%d", s->column_count); else add(w, "auto"); }
    else if (IS("column-width")) { if (s->column_width > 0) add(w, "%dpx", s->column_width); else add(w, "auto"); }
    else if (IS("column-gap")) { if (s->gap >= 0) add(w, "%dpx", s->gap); else add(w, "normal"); }
    else if (IS("-webkit-line-clamp")) { if (s->line_clamp > 0) add(w, "%d", s->line_clamp); else add(w, "none"); }
    else if (IS("accent-color")) { if (s->accent_color >= 0) colour(w, s->accent_color); else add(w, "auto"); }
    else if (IS("text-decoration-line")) {
        int d = s->text_decoration > 0 ? s->text_decoration : 0;
        if (d & CSS_DECO_UNDERLINE) add(w, "underline");
        if (d & CSS_DECO_OVERLINE) add(w, "%soverline", w->n ? " " : "");
        if (d & CSS_DECO_LINE_THROUGH) add(w, "%sline-through", w->n ? " " : "");
        if (w->n == 0) add(w, "none");
    } else if (IS("object-position")) {
        if (s->object_pos == 0) add(w, "50%% 50%%"); else add(w, "%g%% %g%%", CSS_OBJPOS_X(s->object_pos) / 10.0, CSS_OBJPOS_Y(s->object_pos) / 10.0);
    } else if (IS("vertical-align")) {
        static const char *const V[] = { "baseline", "baseline", "sub", "super", "middle", "top", "bottom" };
        if (s->valign >= 0 && s->valign < 7) add(w, "%s", V[s->valign]);
    } else if (IS("grid-template-columns")) tracks(w, s->grid_cols, s->grid_col_w);
    else if (IS("grid-template-rows")) tracks(w, s->grid_rows, s->grid_row_h);
    else return 0;
#undef IS
    return 1;
}

size_t ccm_more(const ccm_input *in, const char *prop, char *out, size_t cap) {
    const css_style *s = in->st;
    wr w = { out, 0, cap, 0 };
    size_t n = 0;
    int list = cmo_longhand(prop);
    if (list >= 0) return cmo_text(&s->motion, list, out, cap);
    if (flow_relative(in, prop, out, cap, &n)) return n;
    for (size_t i = 0; i < sizeof KW / sizeof *KW; ++i) {
        if (strcmp(prop, KW[i].prop) != 0) continue;
        int v = at(s, KW[i].at);
        if (v > 0 && v < 24 && KW[i].names[v] != NULL) add(&w, "%s", KW[i].names[v]);
        return w.bad ? 0 : w.n;
    }
    for (size_t i = 0; i < sizeof COL / sizeof *COL; ++i) {
        if (strcmp(prop, COL[i].prop) != 0) continue;
        int c = COL[i].at == (size_t)-1 ? -1 : at(s, COL[i].at);
        colour(&w, c == -1 || neg(c) ? text_colour(in) : c);
        return w.bad ? 0 : w.n;
    }
    for (size_t i = 0; i < sizeof PX / sizeof *PX; ++i) {
        if (strcmp(prop, PX[i].prop) != 0) continue;
        int v = at(s, PX[i].at);
        if (v >= -CSS_LEN_MAX && v <= CSS_LEN_MAX && !(v == -1 && strcmp(prop, "row-gap") == 0)) add(&w, "%dpx", v);
        return w.bad ? 0 : w.n;
    }
    return special(in, prop, &w) && !w.bad ? w.n : 0;
}
