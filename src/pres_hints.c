/* pres_hints (ph_) -- see include/pres_hints.h and spec/pres_hints.md. */
#include "pres_hints.h"

#include <string.h>
#include <strings.h>

#include "css_color.h"

#define PH_PER_MILLE_MAX 10000   /* 1000% */

static int ph_is_space(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f';
}

int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille) {
    if (s == NULL || len == 0 || len > PH_ATTR_MAX) return 0;
    size_t i = 0;
    while (i < len && ph_is_space(s[i])) ++i;
    long whole = 0;
    size_t digits = 0;
    for (; i < len && s[i] >= '0' && s[i] <= '9'; ++i, ++digits) {
        whole = whole * 10 + (s[i] - '0');
        if (whole > PH_DIM_MAX_PX) return 0;
    }
    if (digits == 0) return 0;
    long tenth = 0;
    if (i < len && s[i] == '.') {
        ++i;
        if (i < len && s[i] >= '0' && s[i] <= '9') tenth = s[i] - '0';
        while (i < len && s[i] >= '0' && s[i] <= '9') ++i;
    }
    if (i < len && s[i] == '%') {
        long pm = whole * 10 + tenth;
        if (pm <= 0 || pm > PH_PER_MILLE_MAX) return 0;
        if (per_mille != NULL) *per_mille = (int)pm;
        return 2;
    }
    if (whole <= 0) return 0;
    if (px != NULL) *px = (int)whole;
    return 1;
}

static int ph_ci_eq(const char *s, size_t len, const char *word) {
    size_t wl = strlen(word);
    if (len != wl) return 0;
    for (size_t i = 0; i < len; ++i) {
        char c = s[i];
        if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
        if (c != word[i]) return 0;
    }
    return 1;
}

static css_align ph_align(ph_attr_fn get, void *ctx) {
    size_t len = 0;
    const char *v = get(ctx, "align", &len);
    if (v == NULL || len > PH_ATTR_MAX) return CSS_ALIGN_UNSET;
    if (ph_ci_eq(v, len, "left"))    return CSS_ALIGN_LEFT;
    if (ph_ci_eq(v, len, "center") || ph_ci_eq(v, len, "middle")) return CSS_ALIGN_CENTER;
    if (ph_ci_eq(v, len, "right"))   return CSS_ALIGN_RIGHT;
    if (ph_ci_eq(v, len, "justify")) return CSS_ALIGN_JUSTIFY;
    return CSS_ALIGN_UNSET;
}

static void ph_width(ph_attr_fn get, void *ctx, css_style *cs) {
    if (cs->width != CSS_LEN_UNSET || cs->pct[CSS_PCT_WIDTH] != 0 || cs->width_auto) return;
    size_t len = 0;
    const char *v = get(ctx, "width", &len);
    int px = 0, pm = 0;
    switch (ph_parse_dimension(v, len, &px, &pm)) {
        case 1: cs->width = px; cs->pct[CSS_PCT_WIDTH] = 0;  break;
        case 2: cs->width = 0;  cs->pct[CSS_PCT_WIDTH] = pm; break;
        default: break;
    }
}

static int ph_is_heading(const char *tag) {
    return tag[0] == 'h' && tag[1] >= '1' && tag[1] <= '6' && tag[2] == '\0';
}

/* A colour attribute, or -1 when absent or not a colour. */
static int ph_color(ph_attr_fn get, void *ctx, const char *name) {
    size_t len = 0;
    const char *v = get(ctx, name, &len);
    if (v == NULL || len == 0 || len > PH_ATTR_MAX) return -1;
    char buf[PH_ATTR_MAX + 1];
    memcpy(buf, v, len);
    buf[len] = '\0';
    cc_rgb rgb;
    return (cc_parse(buf, &rgb) == CC_OK) ? cc_pack(rgb) : -1;
}

/* bgcolor on the elements HTML gives it to: the element's background colour. */
static void ph_bgcolor(ph_attr_fn get, void *ctx, css_style *cs) {
    if (cs->background != -1 || cs->bg_grad_n >= 2 || cs->bg_image_url[0] != '\0') return;
    cs->background = ph_color(get, ctx, "bgcolor");
}

/* <hr> (HTML Rendering 15.3.11). Its frame is the UA sheet's `1px inset`: any other border is the
 * author's, and the attributes that shape it are not applied. */
static void ph_hr(ph_attr_fn get, void *ctx, css_style *cs) {
    ph_width(get, ctx, cs);
    css_align al = ph_align(get, ctx);
    if (cs->margin_left == CSS_LEN_AUTO && cs->margin_right == CSS_LEN_AUTO) {
        if (al == CSS_ALIGN_LEFT) cs->margin_left = 0;
        else if (al == CSS_ALIGN_RIGHT) cs->margin_right = 0;
    }
    int *bw[4] = { &cs->border_top_width, &cs->border_right_width,
                   &cs->border_bottom_width, &cs->border_left_width };
    int *bs[4] = { &cs->border_top_style, &cs->border_right_style,
                   &cs->border_bottom_style, &cs->border_left_style };
    for (int k = 0; k < 4; ++k)
        if (*bw[k] != 1 || *bs[k] != CSS_BST_INSET) return;
    size_t len = 0;
    int color = ph_color(get, ctx, "color");
    int solid = color >= 0 || get(ctx, "noshade", &len) != NULL;
    if (color >= 0) cs->color = color;
    int size = 0;
    const char *v = get(ctx, "size", &len);
    int sized = ph_parse_nonneg(v, len, &size) && size > 0;
    if (solid) {
        for (int k = 0; k < 4; ++k) {
            *bs[k] = CSS_BST_SOLID;
            if (sized && size > 1) *bw[k] = size / 2;
        }
    }
    if (sized && size == 1) {
        cs->border_bottom_width = 0;
    } else if (!solid && sized && cs->height == CSS_LEN_UNSET) {
        cs->height = size - 2;
    }
}

/* <iframe> (HTML Rendering 15.4.1): width in %, and the UA sheet's 2px inset frame unless the
 * frameborder attribute takes it out. */
static void ph_iframe(ph_attr_fn get, void *ctx, css_style *cs) {
    ph_width(get, ctx, cs);
    size_t len = 0;
    const char *v = get(ctx, "frameborder", &len);
    int fb = 1;
    if (v != NULL && !ph_ci_eq(v, len, "yes") && (!ph_parse_nonneg(v, len, &fb) || fb == 0)) return;
    ph_frame(2, CSS_BST_INSET, PH_FRAME_COLOR, cs);
}

enum { PH_TOP_BORDER = 3, PH_TOP_Z = 2147483000, PH_BACKDROP_REACH = 8192, PH_MODAL_DIM = 10,
       PH_CANVAS_DARK = 0x1c1b22, PH_TEXT_DARK = 0xfbfbfe };

static void ph_default_lp(css_style *cs, int *px, int slot, int v) {
    if (*px == CSS_LEN_UNSET && cs->pct[slot] == 0) *px = v;
}

/* One more outer shadow, under the author's own. */
static void ph_backdrop(css_style *cs, int color) {
    const int layer[6] = { 0, 0, 0, PH_BACKDROP_REACH, color, 0 };
    int n = cs->box_shadow_n > 0 ? cs->box_shadow_n : (cs->box_shadow_color != -1 ? 1 : 0);
    if (n == 0) {
        cs->shadow2_dx = cs->shadow2_dy = cs->shadow2_blur = 0;
        cs->shadow2_spread = PH_BACKDROP_REACH;
        cs->box_shadow_color = color;
        cs->box_shadow_inset = 0;
    } else {
        if (n == CSS_BSHADOW_LAYERS) --n;
        memcpy(cs->box_shadow_x[n - 1], layer, sizeof layer);
    }
    cs->box_shadow_n = n + 1;
}

/* A translucent colour as a shadow layer takes it (cv_parse_color_t7). */
static int ph_t7(int rgb, int percent) {
    if (percent < 0 || percent > 100) percent = 100;
    return (rgb & 0xffffff) | (((100 - percent) * 127 / 100) << 24);
}

/* The UA sheet's `:fullscreen:not(:root)`, all of it !important: the author styles what is inside. */
static void ph_fullscreen(css_style *cs) {
    int *zero[] = { &cs->inset_left, &cs->inset_top, &cs->inset_right, &cs->inset_bottom,
                    &cs->margin_top, &cs->margin_right, &cs->margin_bottom, &cs->margin_left };
    static const int zpct[] = { CSS_PCT_INSET_LEFT, CSS_PCT_INSET_TOP, CSS_PCT_INSET_RIGHT, CSS_PCT_INSET_BOTTOM,
                                CSS_PCT_MARGIN_TOP, CSS_PCT_MARGIN_RIGHT, CSS_PCT_MARGIN_BOTTOM, CSS_PCT_MARGIN_LEFT };
    for (size_t i = 0; i < sizeof zpct / sizeof *zpct; ++i) { *zero[i] = 0; cs->pct[zpct[i]] = 0; }
    cs->position = CSS_POS_FIXED;
    cs->z_index = PH_TOP_Z;
    cs->float_side = CSS_FLOAT_NONE;
    cs->box_sizing = CSS_BOXS_BORDER;
    cs->width = cs->height = 0;
    cs->pct[CSS_PCT_WIDTH] = cs->pct[CSS_PCT_HEIGHT] = 1000;
    cs->width_auto = cs->height_auto = 0;
    int *none[] = { &cs->max_width, &cs->min_width, &cs->min_height, &cs->max_height };
    static const int npct[] = { CSS_PCT_MAX_WIDTH, CSS_PCT_MIN_WIDTH, CSS_PCT_MIN_HEIGHT, CSS_PCT_MAX_HEIGHT };
    for (size_t i = 0; i < sizeof npct / sizeof *npct; ++i) { *none[i] = CSS_LEN_UNSET; cs->pct[npct[i]] = 0; }
    if (cs->object_fit == 0) cs->object_fit = CSS_OFI_CONTAIN;
    cs->transform_tx = cs->transform_ty = cs->transform_sx = cs->transform_sy = CSS_LEN_UNSET;
    cs->transform_rotate = cs->transform_skx = cs->transform_sky = CSS_LEN_UNSET;
    cs->pct[CSS_PCT_TRANSLATE_X] = cs->pct[CSS_PCT_TRANSLATE_Y] = 0;
    ph_backdrop(cs, 0);
}

void ph_top_layer(css_style *cs, ph_top kind, int em, const css_style *backdrop) {
    if (cs == NULL || kind == PH_TOP_NONE) return;
    if (kind == PH_TOP_FULLSCREEN) { ph_fullscreen(cs); return; }
    int fixed = kind != PH_TOP_DIALOG, dark = cs->color_scheme == CSS_CSH_DARK;
    if (kind == PH_TOP_MODAL || cs->position == CSS_POS_UNSET) {
        /* A modal dialog stays out of flow whatever the author says (CSS Position 4 5.1). */
        if (kind != PH_TOP_MODAL || cs->position != CSS_POS_ABSOLUTE) cs->position = fixed ? CSS_POS_FIXED : CSS_POS_ABSOLUTE;
    }
    ph_default_lp(cs, &cs->inset_left, CSS_PCT_INSET_LEFT, 0);
    ph_default_lp(cs, &cs->inset_right, CSS_PCT_INSET_RIGHT, 0);
    if (fixed) {
        ph_default_lp(cs, &cs->inset_top, CSS_PCT_INSET_TOP, 0);
        ph_default_lp(cs, &cs->inset_bottom, CSS_PCT_INSET_BOTTOM, 0);
        cs->z_index = PH_TOP_Z;
        if (cs->overflow_x == 0) cs->overflow_x = CSS_OF_AUTO;
        if (cs->overflow_y == 0) cs->overflow_y = CSS_OF_AUTO;
    }
    if (!cs->width_auto) ph_default_lp(cs, &cs->width, CSS_PCT_WIDTH, CSS_LEN_FIT_CONTENT);
    if (!cs->height_auto) ph_default_lp(cs, &cs->height, CSS_PCT_HEIGHT, CSS_LEN_FIT_CONTENT);
    ph_default_lp(cs, &cs->margin_top, CSS_PCT_MARGIN_TOP, CSS_LEN_AUTO);
    ph_default_lp(cs, &cs->margin_right, CSS_PCT_MARGIN_RIGHT, CSS_LEN_AUTO);
    ph_default_lp(cs, &cs->margin_bottom, CSS_PCT_MARGIN_BOTTOM, CSS_LEN_AUTO);
    ph_default_lp(cs, &cs->margin_left, CSS_PCT_MARGIN_LEFT, CSS_LEN_AUTO);
    int pad = kind == PH_TOP_POPOVER ? em / 4 : em;
    ph_default_lp(cs, &cs->pad_top, CSS_PCT_PAD_TOP, pad);
    ph_default_lp(cs, &cs->pad_right, CSS_PCT_PAD_RIGHT, pad);
    ph_default_lp(cs, &cs->pad_bottom, CSS_PCT_PAD_BOTTOM, pad);
    ph_default_lp(cs, &cs->pad_left, CSS_PCT_PAD_LEFT, pad);
    int color = cs->color >= 0 ? cs->color : dark ? PH_TEXT_DARK : 0;
    ph_frame(PH_TOP_BORDER, CSS_BST_SOLID, color, cs);
    if (cs->background == -1 && cs->bg_grad_n < 2 && cs->bg_image_url[0] == '\0')
        cs->background = dark ? PH_CANVAS_DARK : 0xffffff;
    if (cs->color == -1) cs->color = color;
    int back = backdrop != NULL ? backdrop->background : -1;
    if (backdrop != NULL && backdrop->display == CSS_DISP_NONE) back = CC_COLOR_TRANSPARENT;
    if (back >= 0) ph_backdrop(cs, ph_t7(back, backdrop->bg_alpha == CSS_LEN_UNSET ? 100 : backdrop->bg_alpha));
    else if (back == -1 && kind == PH_TOP_MODAL) ph_backdrop(cs, ph_t7(0, PH_MODAL_DIM));
}

void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs) {
    if (tag == NULL || get == NULL || cs == NULL) return;
    int centered = (flags & PH_CENTERED) != 0;
    int is_table = strcmp(tag, "table") == 0;
    int is_cell = strcmp(tag, "td") == 0 || strcmp(tag, "th") == 0;

    if (is_table || is_cell || strcmp(tag, "tr") == 0 || strcmp(tag, "body") == 0 ||
        strcmp(tag, "tbody") == 0 || strcmp(tag, "thead") == 0 || strcmp(tag, "tfoot") == 0)
        ph_bgcolor(get, ctx, cs);

    if (is_table) {
        cs->table_box = 1;
        ph_width(get, ctx, cs);
        css_align side = ph_align(get, ctx);     /* HTML 15.3.10: align=left|right floats it */
        if (cs->float_side == CSS_FLOAT_UNSET && (side == CSS_ALIGN_LEFT || side == CSS_ALIGN_RIGHT))
            cs->float_side = side == CSS_ALIGN_LEFT ? CSS_FLOAT_LEFT : CSS_FLOAT_RIGHT;
        int frame_color = PH_FRAME_COLOR;
        int frame = ph_table_border(get, ctx, &frame_color);
        ph_frame(frame, CSS_BST_OUTSET, frame_color, cs);
        if (cs->border_spacing == CSS_LEN_UNSET) {
            size_t len = 0;
            const char *v = get(ctx, "cellspacing", &len);
            int px = 0;
            cs->border_spacing = ph_parse_nonneg(v, len, &px) ? px : 2;   /* UA: 2px */
        }
        /* A table's width is its border box (the UA sheet's box-sizing: border-box). */
        if (cs->box_sizing == CSS_BOXS_UNSET) cs->box_sizing = CSS_BOXS_BORDER;
        /* Quirks mode: a table does not inherit text-align (the UA sheet resets it), so a
         * table inside <center> is centred but its cells still start at the left. */
        if ((flags & PH_QUIRKS) != 0 && cs->text_align == CSS_ALIGN_UNSET)
            cs->text_align = CSS_ALIGN_LEFT;
        if ((centered || ph_align(get, ctx) == CSS_ALIGN_CENTER) &&
            cs->margin_left == CSS_LEN_UNSET && cs->margin_right == CSS_LEN_UNSET) {
            cs->margin_left = CSS_LEN_AUTO;
            cs->margin_right = CSS_LEN_AUTO;
        }
        return;
    }
    if (is_cell) {
        ph_width(get, ctx, cs);
        size_t len = 0;
        if (cs->white_space == CSS_WS_UNSET && get(ctx, "nowrap", &len) != NULL)
            cs->white_space = CSS_WS_NOWRAP;
    }
    if (strcmp(tag, "iframe") == 0) { ph_iframe(get, ctx, cs); return; }
    if (strcmp(tag, "hr") == 0) { ph_hr(get, ctx, cs); return; }
    if (strcmp(tag, "br") == 0) {                /* <br clear=...> (HTML 15.3.4) */
        size_t len = 0;
        const char *v = cs->clear == CSS_CLEAR_UNSET ? get(ctx, "clear", &len) : NULL;
        if (v == NULL) return;
        if (ph_ci_eq(v, len, "left")) cs->clear = CSS_CLEAR_LEFT;
        else if (ph_ci_eq(v, len, "right")) cs->clear = CSS_CLEAR_RIGHT;
        else if (ph_ci_eq(v, len, "all") || ph_ci_eq(v, len, "both")) cs->clear = CSS_CLEAR_BOTH;
        return;
    }
    if (strcmp(tag, "center") == 0) {
        if (cs->text_align == CSS_ALIGN_UNSET) cs->text_align = CSS_ALIGN_CENTER;
        return;
    }
    if (is_cell || strcmp(tag, "tr") == 0 || strcmp(tag, "div") == 0 ||
        strcmp(tag, "p") == 0 || ph_is_heading(tag)) {
        if (cs->text_align == CSS_ALIGN_UNSET) cs->text_align = ph_align(get, ctx);
    }
}

int ph_parse_nonneg(const char *s, size_t len, int *out) {
    if (s == NULL || len == 0 || len > PH_ATTR_MAX) return 0;
    size_t i = 0;
    while (i < len && ph_is_space(s[i])) ++i;
    if (i < len && s[i] == '+') ++i;
    long v = 0;
    size_t digits = 0;
    for (; i < len && s[i] >= '0' && s[i] <= '9'; ++i, ++digits) {
        v = v * 10 + (s[i] - '0');
        if (v > PH_DIM_MAX_PX) return 0;
    }
    if (digits == 0) return 0;
    if (out != NULL) *out = (int)v;
    return 1;
}

int ph_parse_valign(const char *s, size_t len) {
    static const struct { const char *kw; int align; } map[] = {
        { "top", CSS_AK_START }, { "baseline", CSS_AK_START },
        { "middle", CSS_AK_CENTER }, { "center", CSS_AK_CENTER }, { "bottom", CSS_AK_END } };
    if (s == NULL) return CSS_AK_UNSET;
    for (size_t k = 0; k < sizeof map / sizeof map[0]; ++k)
        if (strlen(map[k].kw) == len && strncasecmp(s, map[k].kw, len) == 0) return map[k].align;
    return CSS_AK_UNSET;
}

int ph_table_cellpadding(ph_attr_fn get, void *ctx) {
    if (get == NULL) return -1;
    size_t len = 0;
    const char *v = get(ctx, "cellpadding", &len);
    int px = 0;
    return ph_parse_nonneg(v, len, &px) ? px : -1;
}

void ph_cell_padding(int cellpad, css_style *cs) {
    if (cs == NULL) return;
    int px = (cellpad >= 0) ? cellpad : 1;
    int *side[4] = { &cs->pad_top, &cs->pad_right, &cs->pad_bottom, &cs->pad_left };
    static const int slot[4] = { CSS_PCT_PAD_TOP, CSS_PCT_PAD_RIGHT, CSS_PCT_PAD_BOTTOM,
                                 CSS_PCT_PAD_LEFT };
    for (int k = 0; k < 4; ++k)
        if (*side[k] == CSS_LEN_UNSET && cs->pct[slot[k]] == 0) *side[k] = px;
}

int ph_table_border(ph_attr_fn get, void *ctx, int *color) {
    if (get == NULL) return 0;
    size_t len = 0;
    const char *v = get(ctx, "border", &len);
    if (v == NULL) return 0;
    if (color != NULL) {
        int c = ph_color(get, ctx, "bordercolor");
        *color = (c >= 0) ? c : PH_FRAME_COLOR;
    }
    int px = 0;
    return ph_parse_nonneg(v, len, &px) ? px : 1;
}

void ph_frame(int width, int style, int color, css_style *cs) {
    if (cs == NULL || width <= 0) return;
    int *bw[4] = { &cs->border_top_width, &cs->border_right_width,
                   &cs->border_bottom_width, &cs->border_left_width };
    int *bs[4] = { &cs->border_top_style, &cs->border_right_style,
                   &cs->border_bottom_style, &cs->border_left_style };
    int *bc[4] = { &cs->border_top_color, &cs->border_right_color,
                   &cs->border_bottom_color, &cs->border_left_color };
    for (int k = 0; k < 4; ++k) {
        if (*bw[k] == CSS_LEN_UNSET) *bw[k] = width;
        if (*bs[k] == CSS_BST_UNSET) *bs[k] = style;
        if (*bc[k] == -1) *bc[k] = color;
    }
}

void ph_row_box(css_style *cs) {
    if (cs == NULL) return;
    int *side[8] = { &cs->pad_top, &cs->pad_right, &cs->pad_bottom, &cs->pad_left,
                     &cs->margin_top, &cs->margin_right, &cs->margin_bottom, &cs->margin_left };
    static const int slot[8] = { CSS_PCT_PAD_TOP, CSS_PCT_PAD_RIGHT, CSS_PCT_PAD_BOTTOM, CSS_PCT_PAD_LEFT,
                                 CSS_PCT_MARGIN_TOP, CSS_PCT_MARGIN_RIGHT, CSS_PCT_MARGIN_BOTTOM,
                                 CSS_PCT_MARGIN_LEFT };
    for (int k = 0; k < 8; ++k) { *side[k] = CSS_LEN_UNSET; cs->pct[slot[k]] = 0; }
}
