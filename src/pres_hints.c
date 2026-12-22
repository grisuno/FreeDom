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

void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs) {
    if (tag == NULL || get == NULL || cs == NULL) return;
    int centered = (flags & PH_CENTERED) != 0;
    int is_table = strcmp(tag, "table") == 0;
    int is_cell = strcmp(tag, "td") == 0 || strcmp(tag, "th") == 0;

    if (is_table || is_cell || strcmp(tag, "tr") == 0 || strcmp(tag, "body") == 0 ||
        strcmp(tag, "tbody") == 0 || strcmp(tag, "thead") == 0 || strcmp(tag, "tfoot") == 0)
        ph_bgcolor(get, ctx, cs);

    if (is_table) {
        ph_width(get, ctx, cs);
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
    if (strcmp(tag, "hr") == 0) { ph_hr(get, ctx, cs); return; }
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
