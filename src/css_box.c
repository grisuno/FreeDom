#include "css_box.h"
#include "css_decl.h"
#include "css.h"
#include "css_color.h"
#include "css_length.h"
#include "css_select.h"
#include "css_values.h"

#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

static int cb_parse_num(const char *s, double *out, const char **endp)
{
    return cl_number(s, out, endp);
}

static int cb_wide_keyword(const char *v)
{
    return csel_ci_eq(v, "initial") || csel_ci_eq(v, "inherit") ||
           csel_ci_eq(v, "unset") || csel_ci_eq(v, "revert") ||
           csel_ci_eq(v, "revert-layer");
}

static size_t cb_copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)
{
    size_t n;
    if (s == NULL || dst == NULL || cap == 0 || a >= b) {
        return (size_t)-1;
    }
    while (a < b && (s[a] == ' ' || s[a] == '\t')) {
        ++a;
    }
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t')) {
        --b;
    }
    n = b - a;
    if (n + 1 > cap) {
        return (size_t)-1;
    }
    memcpy(dst, s + a, n);
    dst[n] = '\0';
    return n;
}

/* Resolves a NUL-terminated <length> token to px through the canonical
 * resolver. Returns 1 on success. This is the ONLY place in the cascade that
 * turns a unit into pixels -- see spec/css_length.md for why that matters. */
int cb_length_px(const char *v, double *px) {
    cl_ctx ctx = cl_ctx_initial();
    return cl_resolve(v, &ctx, px) == CL_OK;
}

int cb_interp_align(const char *v) {
    if (csel_ci_eq(v, "left") || csel_ci_eq(v, "start")) return CSS_ALIGN_LEFT;
    if (csel_ci_eq(v, "center")) return CSS_ALIGN_CENTER;
    if (csel_ci_eq(v, "right") || csel_ci_eq(v, "end")) return CSS_ALIGN_RIGHT;
    if (csel_ci_eq(v, "justify")) return CSS_ALIGN_JUSTIFY;
    return -1;
}

/* font-size as a share (CSS_FONT_ONE units), plus whether that share is ABSOLUTE (of the 16px root)
 * or RELATIVE (of the inherited size). Absolute: px/pt/rem/viewport units and the
 * absolute keywords. Relative: em, %, and smaller/larger. *abs is written on every
 * path, including the -1 failure, so the caller never reads it uninitialised.
 *
 * The distinction is load-bearing, not cosmetic: without it the painter multiplied
 * an absolute `font-size: 40px` onto the user-agent heading scale and every author-
 * styled <h1> came out at 80px. See spec/css.md "font-size: absolute vs relative". */
static int math_eval_whole(const char *v, double *px, double *em, double *pct);

static int font_units(double ratio) {
    return css_round_clamp(ratio * CSS_FONT_ONE, CSS_FONT_SCALE_MIN, CSS_FONT_SCALE_MAX);
}

int cb_interp_fontsize_ex(const char *v, int *abs_out) {
    *abs_out = 1;
    /* CSS Fonts 4 section 2.5 table, as Gecko rounds it for a 16px medium. */
    static const struct { const char *name; int px; } kw[] = {
        { "xx-small", 9 }, { "x-small", 10 }, { "small", 13 }, { "medium", 16 },
        { "large", 18 }, { "x-large", 24 }, { "xx-large", 32 }, { "xxx-large", 48 },
    };
    for (size_t i = 0; i < sizeof kw / sizeof *kw; ++i)
        if (csel_ci_eq(v, kw[i].name)) return font_units((double)kw[i].px / CL_INITIAL_FONT_SIZE);
    /* smaller/larger step off the INHERITED size, so they stay relative. */
    if (csel_ci_eq(v, "smaller")) { *abs_out = 0; return font_units(1.0 / 1.2); }
    if (csel_ci_eq(v, "larger"))  { *abs_out = 0; return font_units(1.2); }

    /* calc()/min()/max()/clamp() (CSS Values 4 section 10): Bootstrap 5's
     * responsive headings are `calc(1.375rem + 1.5vw)`. A purely absolute result
     * (px/rem/vw...) is an absolute size; a purely font-relative one (em/%) is a
     * multiple of the inherited size. In a mix this is the relative share, and the
     * absolute part travels beside it (cb_fontsize_px_milli). */
    {
        double mpx, mem, mpct;
        int m = math_eval_whole(v, &mpx, &mem, &mpct);
        if (m == 0) { *abs_out = 0; return -1; }
        if (m == 1) {
            /* px carries the em term already evaluated at the initial size (em is
             * its derivative), so the absolute part is what remains. */
            double abs_px = mpx - mem * CL_INITIAL_FONT_SIZE;
            if (abs_px > -1e-9 && abs_px < 1e-9) abs_px = 0.0;
            if (mem == 0.0 && mpct == 0.0) {
                *abs_out = 1;
                return font_units(mpx / CL_INITIAL_FONT_SIZE);
            }
            *abs_out = 0;
            if (abs_px != 0.0 && mem + mpct / 100.0 <= 0.0) return -1;
            return font_units(mem + mpct / 100.0);
        }
    }

    double num;
    const char *end;
    if (!cb_parse_num(v, &num, &end)) { *abs_out = 0; return -1; }
    while (*end == ' ' || *end == '\t') ++end;

    /* A percentage is not a <length>: it is relative to the INHERITED size by
     * definition, so it is handled here and never reaches the resolver. */
    if (end[0] == '%' && end[1] == '\0') {
        *abs_out = 0;
        return font_units(num / 100.0);
    }

    /* Everything else is a real length. Whether it is absolute or relative is
     * derived from the unit family instead of a hand-written whitelist: a
     * font-relative unit (em/ex/ch/cap/ic/lh) steps off the inherited size,
     * while px/pt/cm/rem/vw and friends do not. Adding a unit to css_length
     * classifies it correctly here for free. */
    double px;
    if (!cb_length_px(v, &px)) { *abs_out = 0; return -1; }
    *abs_out = !cl_unit_is_font_relative(end, 0);

    /* One formula for both families. The resolver ran with font_size at the CSS
     * initial value, so px/initial is the absolute size in "initial units" for
     * an absolute unit AND the multiple of the inherited size for a relative
     * one -- `2ex` correctly yields 100% (2 x 0.5em), not 200%. */
    return font_units(px / CL_INITIAL_FONT_SIZE);
}

int cb_fontsize_px_milli(const char *v) {
    double px, em, pct;
    if (math_eval_whole(v, &px, &em, &pct) != 1 || (em == 0.0 && pct == 0.0)) return 0;
    double part = px - em * CL_INITIAL_FONT_SIZE;
    if (part > -1e-9 && part < 1e-9) return 0;
    return css_round_clamp(part * 1000.0, -CSS_FONT_SIZE_MAX * 1000, CSS_FONT_SIZE_MAX * 1000);
}

/* line-height as a percent of the natural line box. A unitless multiplier ("1.5" ->
 * 150) or a percent ("160%" -> 160); "normal" is CSS_LINE_NORMAL. Absolute px/em
 * line-heights need a font size we don't have here, so they are dropped (return -1).
 * Clamped to [CSS_LINE_MIN, CSS_LINE_MAX] (anti-DoS). */
int cb_interp_lineheight(const char *v) {
    if (csel_ci_eq(v, "normal")) return CSS_LINE_NORMAL;
    /* calc()/min()/max()/clamp() (Values 4 section 10; Tailwind 4 writes every
     * leading as `calc(.25rem * 7)`): an absolute result is that many px, a purely
     * font-relative one (em, %) a multiple of the font-size, exactly like the plain
     * forms below. A mix is the length it makes at 16px, refitted to the real
     * font-size by the cascade (cb_lineheight_em_milli). */
    {
        double mpx, mem, mpct;
        int m = math_eval_whole(v, &mpx, &mem, &mpct);
        if (m == 0) return -1;
        if (m == 1) {
            if (mpx < 0.0 || mpct < 0.0) return -1;
            double abs_px = mpx - mem * CL_INITIAL_FONT_SIZE;
            int mixed = abs_px > 1e-9 || abs_px < -1e-9;
            if (mixed || (mem == 0.0 && mpct == 0.0)) {
                double tenths = (mpx + mpct / 100.0 * CL_INITIAL_FONT_SIZE) * 10.0;
                if (tenths > (double)CSS_LINE_ABS_MAX_PX * 10.0) tenths = (double)CSS_LINE_ABS_MAX_PX * 10.0;
                return CSS_LINE_ABS_BASE + (int)lround(tenths);
            }
            return css_round_clamp(mem * 100.0 + mpct, CSS_LINE_MIN, CSS_LINE_MAX);
        }
    }
    double num;
    const char *end;
    if (!cb_parse_num(v, &num, &end)) return -1;
    while (*end == ' ' || *end == '\t') ++end;
    if (num < 0.0) return -1;   /* negative values are invalid (CSS 2.1 10.8.1) */
    double pct;
    if (end[0] == '\0')                       pct = num * 100.0; /* unitless */
    else if (end[0] == '%' && end[1] == '\0') pct = num;
    else {
        double px;
        if (!cb_length_px(v, &px)) return -1;
        /* A font-relative length is a multiple of the element's font-size and is
         * kept as one (layout multiplies it by the font-size). Any other <length>
         * -- px, pt, rem (already rebased to px), viewport units -- is absolute:
         * that many px whatever the font-size, inherited as such. */
        if (csel_ci_eq(end, "em") || csel_ci_eq(end, "ex") || csel_ci_eq(end, "ch") ||
            csel_ci_eq(end, "cap") || csel_ci_eq(end, "ic") || csel_ci_eq(end, "lh")) {
            pct = px / CL_INITIAL_FONT_SIZE * 100.0;
        } else {
            double tenths = px * 10.0;
            if (tenths > (double)CSS_LINE_ABS_MAX_PX * 10.0) tenths = (double)CSS_LINE_ABS_MAX_PX * 10.0;
            return CSS_LINE_ABS_BASE + (int)lround(tenths);
        }
    }
    return css_round_clamp(pct, CSS_LINE_MIN, CSS_LINE_MAX);
}

int cb_lineheight_em_milli(const char *v, int line) {
    double num;
    const char *end;
    if (line <= 0) return 0;
    if (line >= CSS_LINE_ABS_BASE) {
        double px, em, pct;
        if (math_eval_whole(v, &px, &em, &pct) != 1) return 0;
        return css_round_clamp(em * 1000.0 + pct * 10.0, -CSS_LINE_MAX * 10, CSS_LINE_MAX * 10);
    }
    if (!cb_parse_num(v, &num, &end)) return 1;      /* a math function: em or % */
    while (*end == ' ' || *end == '\t') ++end;
    return *end != '\0';
}

int cb_interp_weight(const char *v) {
    if (csel_ci_eq(v, "bold") || csel_ci_eq(v, "bolder")) return CSS_WEIGHT_BOLD;
    if (csel_ci_eq(v, "normal") || csel_ci_eq(v, "lighter")) return CSS_WEIGHT_NORMAL;
    double num;
    const char *end;
    if (cb_parse_num(v, &num, &end) && *end == '\0')
        return (num >= 1.0 && num <= 1000.0) ? (int)num : -1;
    return -1;
}

int cb_interp_style(const char *v) {
    if (csel_ci_eq(v, "italic") || csel_ci_eq(v, "oblique")) return 1;
    if (csel_ci_eq(v, "normal")) return 0;
    return -1;
}

/* text-decoration / text-decoration-line: OR of the line keywords underline /
 * overline / line-through found in the (space-separated) value. "none" -> 0
 * (explicit removal). Style/color/thickness tokens (wavy, red, 2px, solid, ...) are
 * ignored. A value carrying no line keyword at all is unsupported -> -1 (dropped). */
int cb_interp_textdeco(const char *v) {
    int bits = 0, saw_keyword = 0;
    const char *p = v;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t') ++p;
        if (*p == '\0') break;
        char tok[CSS_VAL_TOK_MAX];
        size_t k = 0;
        while (*p != '\0' && *p != ' ' && *p != '\t' && k + 1 < sizeof tok) tok[k++] = *p++;
        tok[k] = '\0';
        while (*p != '\0' && *p != ' ' && *p != '\t') ++p;  /* drop an over-long token tail */
        if (csel_ci_eq(tok, "none")) return 0;
        else if (csel_ci_eq(tok, "underline"))    { bits |= CSS_DECO_UNDERLINE;    saw_keyword = 1; }
        else if (csel_ci_eq(tok, "overline"))     { bits |= CSS_DECO_OVERLINE;     saw_keyword = 1; }
        else if (csel_ci_eq(tok, "line-through")) { bits |= CSS_DECO_LINE_THROUGH; saw_keyword = 1; }
        /* anything else (style/color/thickness): ignored */
    }
    return saw_keyword ? bits : -1;
}

int cb_interp_display(const char *v) {
    if (csel_ci_eq(v, "none")) return CSS_DISP_NONE;
    if (csel_ci_eq(v, "block")) return CSS_DISP_BLOCK;
    if (csel_ci_eq(v, "inline")) return CSS_DISP_INLINE;
    if (csel_ci_eq(v, "inline-block")) return CSS_DISP_INLINE_BLOCK;
    if (csel_ci_eq(v, "list-item")) return CSS_DISP_LIST_ITEM;
    if (csel_ci_eq(v, "flex")) return CSS_DISP_FLEX;
    if (csel_ci_eq(v, "grid")) return CSS_DISP_GRID;
    /* The inline-level spellings keep their inner formatting context and carry the
     * outer display as a bit (Display 3 section 2): folding them into the block-level
     * code made every design-system button a full-width block. */
    if (csel_ci_eq(v, "inline-flex") || csel_ci_eq(v, "inline flex") ||
        csel_ci_eq(v, "-webkit-inline-flex") || csel_ci_eq(v, "-moz-inline-flex") ||
        csel_ci_eq(v, "-ms-inline-flexbox") ||
        csel_ci_eq(v, "-webkit-inline-box") || csel_ci_eq(v, "-moz-inline-box"))
        return CSS_DISP_FLEX | CSS_DISP_INLINE_OUTER;
    if (csel_ci_eq(v, "inline-grid") || csel_ci_eq(v, "inline grid") ||
        csel_ci_eq(v, "-ms-inline-grid"))
        return CSS_DISP_GRID | CSS_DISP_INLINE_OUTER;
    /* The table roles (CSS 2.1 17.2). Dropping these collapsed every CSS-built table
     * to one cell per row; see spec/css.md "display de la familia tabla". */
    if (csel_ci_eq(v, "table") || csel_ci_eq(v, "inline-table")) return CSS_DISP_TABLE;
    if (csel_ci_eq(v, "table-row")) return CSS_DISP_TABLE_ROW;
    if (csel_ci_eq(v, "table-cell")) return CSS_DISP_TABLE_CELL;
    if (csel_ci_eq(v, "table-caption")) return CSS_DISP_TABLE_CAPTION;
    if (csel_ci_eq(v, "table-row-group") || csel_ci_eq(v, "table-header-group")
        || csel_ci_eq(v, "table-footer-group")) return CSS_DISP_TABLE_ROW_GROUP;
    if (csel_ci_eq(v, "table-column") || csel_ci_eq(v, "table-column-group"))
        return CSS_DISP_TABLE_COLUMN;
    /* `flow-root` is a block box that establishes a block formatting context
     * (CSS Display 3 2.1) -- the modern clearfix. This engine gives every block
     * box its own formatting context already, so `block` IS its used behaviour
     * here; the distinction it draws is one this layout cannot currently observe.
     * The two-keyword `display: <outer> <inner>` forms of Display 3 2 reduce the
     * same way: the OUTER keyword is what the box model reads. */
    if (csel_ci_eq(v, "flow-root") || csel_ci_eq(v, "block flow") ||
        csel_ci_eq(v, "block flow-root")) return CSS_DISP_BLOCK;
    if (csel_ci_eq(v, "inline flow-root")) return CSS_DISP_INLINE_BLOCK;
    if (csel_ci_eq(v, "block flex")) return CSS_DISP_FLEX;
    if (csel_ci_eq(v, "block grid")) return CSS_DISP_GRID;
    /* The vendor spellings of `flex` ARE `flex`: -webkit-flex and -ms-flexbox name
     * the same formatting context with the same box model, so an autoprefixed sheet
     * that writes both gets one answer either way. */
    if (csel_ci_eq(v, "-webkit-flex") || csel_ci_eq(v, "-moz-flex") ||
        csel_ci_eq(v, "-ms-flexbox")) return CSS_DISP_FLEX;
    if (csel_ci_eq(v, "-ms-grid")) return CSS_DISP_GRID;
    /* `-webkit-box` / `-webkit-flexbox` is the 2009 flexbox draft. It is a
     * DIFFERENT spec, but the difference is in the item properties (box-flex,
     * box-pack, box-orient), not in the container's box: it is a block-level box
     * whose children lay out along one axis, which is what CSS_DISP_FLEX models
     * here. Leaving it unset was not neutral -- it is the container half of the
     * `-webkit-line-clamp` idiom (Overflow 3 "Legacy"), so dropping it dropped
     * every clamped card title with it. The single-axis default of the 2009 draft
     * is horizontal, same as flex-direction's, so the mapping needs no extra rule;
     * `-webkit-box-orient: vertical` supplies the column case and is handled as an
     * alias of flex-direction. */
    if (csel_ci_eq(v, "-webkit-box") || csel_ci_eq(v, "-moz-box"))
        return CSS_DISP_FLEX | CSS_DISP_LEGACY_BOX;
    /* `contents`: no box of its own, children still generate theirs (Display 3
     * 2.5). page_view makes it transparent; never `none` (that would delete the
     * subtree) and never `block` (Apple's nav items stacked vertically). */
    if (csel_ci_eq(v, "contents")) return CSS_DISP_CONTENTS;
    /* `inherit` needs the parent, which the element-free cascade does not see:
     * a marker the element-style memo resolves (Apple's nav chains it under a
     * display:contents item). `initial` IS `inline`
     * (Display 3 2.7), and so is `unset`: display does not inherit. `revert` keeps claiming. */
    if (csel_ci_eq(v, "inherit")) return CSS_DISP_INHERIT;
    if (csel_ci_eq(v, "initial") || csel_ci_eq(v, "unset")) return CSS_DISP_INLINE;
    if (csel_ci_eq(v, "inline-list-item")) return CSS_DISP_LIST_ITEM;
    /* Ruby has no formatting context here; its boxes are inline (Ruby 1 2). */
    if (csel_ci_eq(v, "ruby") || csel_ci_eq(v, "ruby-base") ||
        csel_ci_eq(v, "ruby-text") || csel_ci_eq(v, "ruby-base-container") ||
        csel_ci_eq(v, "ruby-text-container")) return CSS_DISP_INLINE;
    return -1;  /* unknown display: leave unset */
}

/* gap / grid-gap / column-gap: leading length as px (a two-value gap keeps the
 * first), "normal" -> 0; clamped to [0, CSS_GAP_MAX]. -1 when not a length. */
int cb_interp_len(const char *v, int allow_auto, int *out);


/* One gap length. Reuses interp_len (px / em / rem / bare 0 / calc() / math
 * functions), so a `gap: 1em` is 16px instead of the old misparse-as-1px, and a
 * trailing junk token fails closed. Negative fails; clamped to CSS_GAP_MAX. */
int cb_interp_gap(const char *v) {
    if (csel_ci_eq(v, "normal")) return 0;
    int px;
    if (!cb_interp_len(v, 0, &px) || px < 0) return -1;
    return (px > CSS_GAP_MAX) ? CSS_GAP_MAX : px;
}

int cb_interp_justify(const char *v) {
    if (csel_ci_starts(v, "safe ")) v += 5;
    else if (csel_ci_starts(v, "unsafe ")) v += 7;
    while (*v == ' ') ++v;
    /* left/right are start/end in a left-to-right writing mode, and `stretch`
     * packs like flex-start in a flex container (Box Align 3 5.1). */
    if (csel_ci_eq(v, "flex-start") || csel_ci_eq(v, "start") || csel_ci_eq(v, "normal") ||
        csel_ci_eq(v, "left") || csel_ci_eq(v, "stretch"))
        return CSS_JUSTIFY_START;
    if (csel_ci_eq(v, "flex-end") || csel_ci_eq(v, "end") || csel_ci_eq(v, "right"))
        return CSS_JUSTIFY_END;
    if (csel_ci_eq(v, "center")) return CSS_JUSTIFY_CENTER;
    if (csel_ci_eq(v, "space-between")) return CSS_JUSTIFY_SPACE_BETWEEN;
    if (csel_ci_eq(v, "space-around")) return CSS_JUSTIFY_SPACE_AROUND;
    if (csel_ci_eq(v, "space-evenly")) return CSS_JUSTIFY_SPACE_EVENLY;
    return -1;  /* unknown: fail closed */
}

/* grid-template-columns / grid-template-rows: counts the tracks in a track-list,
 * paren-aware (a token may contain balanced parens, e.g. "minmax(100px, 1fr)", and
 * is then ONE track, not split by its internal comma/space) and expanding
 * repeat(<positive-integer>, <track-list>) into (count * tracks-in-pattern).
 * repeat(auto-fill|...) / repeat(auto-fit|...) need an available width this pure
 * parser does not have, so they fail the WHOLE value (return -1), like %/vw
 * elsewhere in this module -- never a wrong guess. A malformed repeat() (no comma,
 * non-integer count) likewise fails the whole value.
 * TRACK SIZES (2026-07-11): the walker optionally resolves the size of each of the
 * first `szcap` tracks into `sizes` (0 auto / >0 px / <0 fr x100 -- see
 * css_style.grid_col_w); *pos is the running track index across the recursion.
 * count_tracks (sizes == NULL) keeps the count-only behaviour. */
static int walk_tracks(const char *s, size_t n, int *sizes, int *mins, int szcap, int *pos);

static int cb_starts_with_ci(const char *s, const char *pre) {
    for (; *pre != '\0'; ++s, ++pre)
        if (csel_lower_ch(*s) != csel_lower_ch(*pre)) return 0;
    return 1;
}

static int count_tracks(const char *s, size_t n) {
    int pos = 0;
    return walk_tracks(s, n, NULL, NULL, 0, &pos);
}

/* The encoded `minmax()` minimum of ONE track token (spec/grid_minmax.md): 0 when
 * the token is not a minmax, a CSS_TMIN_* code when its minimum is not a length
 * (a percentage counts as auto), else min px + 1 (so minmax(0,..) is 1). */
static int track_minmax_min(const char *tok) {
    size_t len = strlen(tok);
    if (!(len > 7 && cb_starts_with_ci(tok, "minmax(") && tok[len - 1] == ')')) {
        double off, em, pct;
        if (math_eval_whole(tok, &off, &em, &pct) == 1 && pct > 0.0 && off != 0.0)
            return CSS_TMIN_CALC + css_round_clamp(off, -CSS_LEN_MAX, CSS_LEN_MAX);
        return 0;
    }
    size_t comma = 0;
    int depth = 0;
    for (size_t k = 7; k + 1 < len; ++k) {
        if (tok[k] == '(') ++depth;
        else if (tok[k] == ')') --depth;
        else if (tok[k] == ',' && depth == 0) { comma = k; break; }
    }
    if (comma == 0) return 0;
    size_t a = 7, b = comma;
    while (a < b && (tok[a] == ' ' || tok[a] == '\t')) ++a;
    while (b > a && (tok[b - 1] == ' ' || tok[b - 1] == '\t')) --b;
    char mn[CSS_VAL_TOK_MAX];
    if (a >= b || b - a >= sizeof mn) return 0;
    memcpy(mn, tok + a, b - a);
    mn[b - a] = '\0';
    if (csel_ci_eq(mn, "min-content")) return CSS_TMIN_MIN_CONTENT;
    if (csel_ci_eq(mn, "max-content")) return CSS_TMIN_MAX_CONTENT;
    int px;
    if (!cb_interp_len(mn, 0, &px) || px < 0) return CSS_TMIN_AUTO;
    return (px < CSS_LEN_MAX) ? px + 1 : CSS_LEN_MAX;
}

/* A column track size: what a row has (track_size_of), and the content keywords and percentages that
 * only columns resolve (spec/grid_tracks.md). */
static int track_size_of(const char *tok);
static int col_size_of(const char *tok) {
    size_t len = strlen(tok);
    if (len > 7 && cb_starts_with_ci(tok, "minmax(") && tok[len - 1] == ')') {
        const char *comma = strrchr(tok, ',');
        if (comma == NULL || strchr(comma, '(') != NULL) return track_size_of(tok);
        char mx[CSS_VAL_TOK_MAX];
        size_t n = (size_t)(tok + len - 1 - (comma + 1));
        if (n >= sizeof mx) return 0;
        memcpy(mx, comma + 1, n);
        mx[n] = '\0';
        char *p = mx;
        while (*p == ' ' || *p == '\t') ++p;
        for (n = strlen(p); n > 0 && (p[n - 1] == ' ' || p[n - 1] == '\t'); --n) p[n - 1] = '\0';
        return col_size_of(p);
    }
    if (csel_ci_eq(tok, "min-content")) return CSS_TRACK_MIN_CONTENT;
    if (csel_ci_eq(tok, "max-content")) return CSS_TRACK_MAX_CONTENT;
    double num;
    const char *end;
    if (cb_parse_num(tok, &num, &end) && strcmp(end, "%") == 0 && num >= 0.0)
        return CSS_TRACK_PCT + css_round_clamp(num * 10.0, 0, CSS_TRACK_PCT_MAX);
    double px, em, pct;
    if (math_eval_whole(tok, &px, &em, &pct) == 1 && pct > 0.0)
        return CSS_TRACK_PCT + css_round_clamp(pct * 10.0, 0, CSS_TRACK_PCT_MAX);
    int zero;
    if (cb_interp_len(tok, 0, &zero) && zero == 0) return CSS_TRACK_ZERO;
    return track_size_of(tok);
}

/* Size of ONE track token: `<N>fr` -> -(N*100); a px/em/rem length -> px (> 0);
 * minmax(a,b) -> the size of its max component b; auto/%/unknown -> 0 (an equal
 * `auto` share downstream, never a wrong guess). */
static int track_size_of(const char *tok) {
    size_t len = strlen(tok);
    if (len > 7 && cb_starts_with_ci(tok, "minmax(") && tok[len - 1] == ')') {
        /* take the max component: the part after the top-level comma */
        size_t comma = 0;
        int depth = 0;
        for (size_t k = 7; k + 1 < len; ++k) {
            if (tok[k] == '(') ++depth;
            else if (tok[k] == ')') --depth;
            else if (tok[k] == ',' && depth == 0) { comma = k; break; }
        }
        if (comma == 0) return 0;
        char mx[CSS_VAL_TOK_MAX];
        size_t a = comma + 1, b = len - 1;
        while (a < b && (tok[a] == ' ' || tok[a] == '\t')) ++a;
        while (b > a && (tok[b - 1] == ' ' || tok[b - 1] == '\t')) --b;
        if (a >= b || b - a >= sizeof mx) return 0;
        memcpy(mx, tok + a, b - a);
        mx[b - a] = '\0';
        return track_size_of(mx);
    }
    double num;
    const char *end;
    if (cb_parse_num(tok, &num, &end) && csel_ci_eq(end, "fr") && num >= 0.0)
        return -css_round_clamp(num * 100.0, 1, CSS_FLEX_FACTOR_MAX);   /* 0fr is -1: bt reads it as no share */
    int px;
    if (cb_interp_len(tok, 0, &px) && px > 0) return px;
    return 0;
}

static int count_one_repeat(const char *s, size_t tokstart, size_t toklen,
                            int *sizes, int *mins, int szcap, int *pos) {
    size_t inner_a = tokstart + 7;                  /* past "repeat(" */
    size_t inner_b = tokstart + toklen - 1;          /* before the matching ')' */
    size_t comma = inner_b;
    int depth = 0;
    for (size_t k = inner_a; k < inner_b; ++k) {
        if (s[k] == '(') ++depth;
        else if (s[k] == ')') --depth;
        else if (s[k] == ',' && depth == 0) { comma = k; break; }
    }
    if (comma >= inner_b) return -1;                 /* no comma: malformed */
    size_t ca = inner_a, cb = comma;
    while (ca < cb && (s[ca] == ' ' || s[ca] == '\t')) ++ca;
    while (cb > ca && (s[cb - 1] == ' ' || s[cb - 1] == '\t')) --cb;
    char cbuf[CSS_VAL_TOK_MAX];
    size_t clen = cb - ca;
    if (clen == 0 || clen >= sizeof cbuf) return -1;
    memcpy(cbuf, s + ca, clen);
    cbuf[clen] = '\0';
    if (csel_ci_eq(cbuf, "auto-fill") || csel_ci_eq(cbuf, "auto-fit")) return -1;
    double num;
    const char *end;
    if (!cb_parse_num(cbuf, &num, &end) || *end != '\0' || num < 1.0) return -1;
    int reps = css_round_clamp(num, 1, (int)CSS_GRID_COLS_MAX);
    /* Walk the pattern once (its own sizes into a local buffer), then replicate. */
    int inner_sz[CSS_GRID_TRACKS_MAX];
    int inner_mn[CSS_GRID_TRACKS_MAX] = { 0 };
    int inner_pos = 0;
    int inner_tracks = walk_tracks(s + comma + 1, inner_b - (comma + 1),
                                   (sizes != NULL) ? inner_sz : NULL,
                                   (sizes != NULL) ? inner_mn : NULL,
                                   (sizes != NULL) ? CSS_GRID_TRACKS_MAX : 0,
                                   &inner_pos);
    if (inner_tracks < 1) return -1;
    for (int r = 0; r < reps; ++r)
        for (int t = 0; t < inner_tracks; ++t) {
            if (sizes != NULL && *pos < szcap)
                sizes[*pos] = (t < CSS_GRID_TRACKS_MAX) ? inner_sz[t] : 0;
            if (mins != NULL && *pos < szcap)
                mins[*pos] = (t < CSS_GRID_TRACKS_MAX) ? inner_mn[t] : 0;
            if (*pos < (int)CSS_GRID_COLS_MAX) ++(*pos);
        }
    long total = (long)reps * (long)inner_tracks;
    return (total > (long)CSS_GRID_COLS_MAX) ? (int)CSS_GRID_COLS_MAX : (int)total;
}

static int walk_tracks(const char *s, size_t n, int *sizes, int *mins, int szcap, int *pos) {
    int total = 0;
    size_t i = 0;
    while (i < n) {
        while (i < n && (s[i] == ' ' || s[i] == '\t')) ++i;
        if (i >= n) break;
        /* `[name ...]` is a set of LINE NAMES between tracks (CSS Grid 1 7.2), never
         * a track -- and it may hold spaces. Unterminated: the value is malformed. */
        if (s[i] == '[') {
            while (i < n && s[i] != ']') ++i;
            if (i >= n) return -1;
            ++i;
            continue;
        }
        size_t start = i;
        int depth = 0;
        while (i < n) {
            if (s[i] == '(') ++depth;
            else if (s[i] == ')') { if (depth > 0) --depth; }
            else if (depth == 0 && (s[i] == ' ' || s[i] == '\t')) break;
            ++i;
        }
        size_t toklen = i - start;
        int is_repeat = toklen > 7 && s[start + toklen - 1] == ')' &&
            csel_lower_ch(s[start]) == 'r' && csel_lower_ch(s[start + 1]) == 'e' &&
            csel_lower_ch(s[start + 2]) == 'p' && csel_lower_ch(s[start + 3]) == 'e' &&
            csel_lower_ch(s[start + 4]) == 'a' && csel_lower_ch(s[start + 5]) == 't' &&
            s[start + 6] == '(';
        if (is_repeat) {
            int rc = count_one_repeat(s, start, toklen, sizes, mins, szcap, pos);
            if (rc < 0) return -1;
            total += rc;
        } else {
            if (sizes != NULL && *pos < szcap) {
                char tok[CSS_VAL_TOK_MAX];
                if (toklen < sizeof tok) {
                    memcpy(tok, s + start, toklen);
                    tok[toklen] = '\0';
                    sizes[*pos] = (mins != NULL) ? col_size_of(tok) : track_size_of(tok);
                    if (mins != NULL) mins[*pos] = track_minmax_min(tok);
                } else {
                    sizes[*pos] = 0;   /* overlong token: auto */
                    if (mins != NULL) mins[*pos] = 0;
                }
            }
            if (*pos < (int)CSS_GRID_COLS_MAX) ++(*pos);
            total += 1;
        }
        if (total > (int)CSS_GRID_COLS_MAX) total = (int)CSS_GRID_COLS_MAX;
    }
    return total;
}

/* grid-auto-columns: one track, the size of every implicit column. A list of several is not
 * representable and stays a visible drop. */
int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap) {
    int size = 0, min = 0, pos = 0;
    if (cap < 2 || walk_tracks(v, strlen(v), &size, &min, 1, &pos) != 1) return 0;
    if (size == 0 && min == 0 && !csel_ci_eq(v, "auto")) return 0;
    memset(dst, 0, 2 * sizeof dst[0]);
    dst[0].prop = P_GRID_AUTO_COL;     dst[0].ival = size;
    dst[1].prop = P_GRID_AUTO_COL_MIN; dst[1].ival = min;
    return 2;
}

/* grid-template-columns / -rows: track count via count_tracks (repeat()/minmax()
 * aware), clamped to [1, CSS_GRID_COLS_MAX]. "none"/empty -> -1 (unset). url()
 * defensively dropped (never reachable in practice: a track size cannot be a URL,
 * but this mirrors the same guard the other properties carry). */
int cb_interp_gridcols(const char *v) {
    if (csel_substr(v, "url(", 1)) return -1;
    if (csel_ci_eq(v, "none")) return -1;
    int n = count_tracks(v, strlen(v));
    if (n < 1) return -1;
    if (n > CSS_GRID_COLS_MAX) n = CSS_GRID_COLS_MAX;
    return n;
}

/* Minimum width of ONE track token for repeat(auto-fill): minmax(a,b) takes
 * a's length; a plain track takes itself. fr/auto/%/min-content and anything
 * unresolvable yield 0 (the count cannot be derived: fail closed). Only px>0
 * (em/rem folded at the initial context, like every cascade length) counts. */
static int track_min_of(const char *tok) {
    size_t len = strlen(tok);
    if (len > 7 && cb_starts_with_ci(tok, "minmax(") && tok[len - 1] == ')') {
        size_t comma = 0;
        int depth = 0;
        for (size_t k = 7; k + 1 < len; ++k) {
            if (tok[k] == '(') ++depth;
            else if (tok[k] == ')') --depth;
            else if (tok[k] == ',' && depth == 0) { comma = k; break; }
        }
        if (comma == 0) return 0;
        size_t a = 7, b = comma;
        while (a < b && (tok[a] == ' ' || tok[a] == '\t')) ++a;
        while (b > a && (tok[b - 1] == ' ' || tok[b - 1] == '\t')) --b;
        if (a >= b || b - a >= CSS_VAL_TOK_MAX) return 0;
        char mn[CSS_VAL_TOK_MAX];
        memcpy(mn, tok + a, b - a);
        mn[b - a] = '\0';
        /* NOTE: mn dies at scope end; resolve before leaving. */
        int px;
        if (!cb_interp_len(mn, 0, &px) || px < 1) return 0;
        if (px > CSS_LEN_MAX) px = CSS_LEN_MAX;
        return px;
    }
    {
        int px;
        if (!cb_interp_len(tok, 0, &px) || px < 1) return 0;
        if (px > CSS_LEN_MAX) px = CSS_LEN_MAX;
        return px;
    }
}

/* repeat(auto-fill|auto-fit, <single-track pattern>) tried as a whole value:
 * returns 1 and emits grid_cols = -min_px (the layout counts tracks itself)
 * with the pattern's max-size in col_w[0]; returns 0 when val is not that form
 * (the caller falls through to the fixed-count walker, which still refuses any
 * auto-fill inside). Multi-track patterns, unresolvable minimums and rows all
 * fail closed by construction here. */
static int expand_auto_fill(const char *val, css_decl *dst, int cap) {
    size_t n = strlen(val);
    size_t i = 0;
    while (i < n && (val[i] == ' ' || val[i] == '\t')) ++i;
    if (!cb_starts_with_ci(val + i, "repeat(")) return 0;
    /* The whole value must be exactly one repeat(...) group. */
    size_t start = i;
    int depth = 0;
    size_t j = start;
    while (j < n) {
        if (val[j] == '(') ++depth;
        else if (val[j] == ')') {
            --depth;
            if (depth == 0) { ++j; break; }
        }
        ++j;
    }
    if (depth != 0) return 0;
    {
        size_t k = j;
        while (k < n && (val[k] == ' ' || val[k] == '\t')) ++k;
        if (k != n) return 0;   /* trailing second track list: out of v1 scope */
    }
    size_t inner_a = start + 7, inner_b = j - 1;
    size_t comma = inner_b;
    {
        int d2 = 0;
        for (size_t k = inner_a; k < inner_b; ++k) {
            if (val[k] == '(') ++d2;
            else if (val[k] == ')') --d2;
            else if (val[k] == ',' && d2 == 0) { comma = k; break; }
        }
    }
    if (comma >= inner_b) return 0;
    size_t ca = inner_a, cb = comma;
    while (ca < cb && (val[ca] == ' ' || val[ca] == '\t')) ++ca;
    while (cb > ca && (val[cb - 1] == ' ' || val[cb - 1] == '\t')) --cb;
    {
        char cbuf[16];
        size_t clen = cb - ca;
        if (clen == 0 || clen >= sizeof cbuf) return 0;
        memcpy(cbuf, val + ca, clen);
        cbuf[clen] = '\0';
        if (!csel_ci_eq(cbuf, "auto-fill") && !csel_ci_eq(cbuf, "auto-fit")) return 0;
    }
    /* The pattern must be exactly ONE track token (top-level blanks split). */
    size_t pa = comma + 1, pb = inner_b;
    while (pa < pb && (val[pa] == ' ' || val[pa] == '\t')) ++pa;
    while (pb > pa && (val[pb - 1] == ' ' || val[pb - 1] == '\t')) --pb;
    {
        int d3 = 0;
        for (size_t k = pa; k < pb; ++k) {
            if (val[k] == '(') ++d3;
            else if (val[k] == ')') --d3;
            else if ((val[k] == ' ' || val[k] == '\t') && d3 == 0) return 0;
        }
    }
    if (pa >= pb || pb - pa >= CSS_VAL_TOK_MAX) return 0;
    char pat[CSS_VAL_TOK_MAX];
    memcpy(pat, val + pa, pb - pa);
    pat[pb - pa] = '\0';
    int minw = track_min_of(pat);
    if (minw < 1) return 0;
    if (cap < 1 + CSS_GRID_TRACKS_MAX) return 0;
    dst[0].prop = P_GRIDCOLS;
    dst[0].ival = -minw;
    for (int k = 0; k < CSS_GRID_TRACKS_MAX; ++k) {
        dst[1 + k].prop = P_GRID_TRACK0 + k;
        dst[1 + k].ival = 0;
    }
    dst[1].ival = track_size_of(pat);
    return 1 + CSS_GRID_TRACKS_MAX;
}

/* grid-template-columns: track count PLUS the first CSS_GRID_TRACKS_MAX track
 * sizes, emitted in lock-step (P_GRIDCOLS + P_GRID_TRACK0..7; unsized slots emit
 * 0 = auto so a higher-tier declaration fully resets a lower-tier one).
 * none/url()/malformed drop the declaration, exactly like interp_gridcols. */
int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap) {
    if (csel_substr(val, "url(", 1)) return 0;
    if (csel_ci_eq(val, "none")) return 0;
    if (csel_substr(val, "auto-fill", 1) || csel_substr(val, "auto-fit", 1)) {
        int r = expand_auto_fill(val, dst, cap);
        if (r > 0) return r;
        return 0;   /* auto-fill present but not v1-shaped: still refused */
    }
    int sizes[CSS_GRID_TRACKS_MAX] = { 0 };
    int mins[CSS_GRID_TRACKS_MAX] = { 0 };
    int pos = 0;
    int n = walk_tracks(val, strlen(val), sizes, mins, CSS_GRID_TRACKS_MAX, &pos);
    if (n < 1) return 0;
    if (n > CSS_GRID_COLS_MAX) n = CSS_GRID_COLS_MAX;
    if (cap < 1 + 2 * CSS_GRID_TRACKS_MAX) return 0;
    dst[0].prop = P_GRIDCOLS;
    dst[0].ival = n;
    for (int k = 0; k < CSS_GRID_TRACKS_MAX; ++k) {
        dst[1 + k].prop = P_GRID_TRACK0 + k;
        dst[1 + k].ival = sizes[k];
        dst[1 + CSS_GRID_TRACKS_MAX + k].prop = P_GRID_TMIN0 + k;
        dst[1 + CSS_GRID_TRACKS_MAX + k].ival = mins[k];
    }
    return 1 + 2 * CSS_GRID_TRACKS_MAX;
}

int cb_expand_grid_template_rows(const char *val, css_decl *dst, int cap) {
    if (csel_substr(val, "url(", 1)) return 0;
    if (csel_ci_eq(val, "none")) return 0;
    if (csel_substr(val, "auto-fill", 1) || csel_substr(val, "auto-fit", 1)) return 0;
    /* The grid-template shorthand interleaves area strings with the row sizes
     * ("a" auto "b" 1fr): blank the strings out so only the tracks remain. A row
     * string with no size after it is an `auto` row. */
    char buf[CSS_GRID_AREAS_MAX];
    size_t n = strlen(val);
    if (n >= sizeof buf) return 0;
    int strings = 0, sized_since = 1;
    size_t o = 0;
    for (size_t i = 0; i < n; ++i) {
        char c = val[i];
        /* Each iteration writes at most " auto " plus one byte, and the strings the loop
         * blanks out can each add an " auto " the source did not have, so `o` can outgrow
         * `n`: bound the WRITE, not the input (fuzz-css found the stack overflow). */
        if (o + 8 >= sizeof buf) return 0;
        if (c == '"' || c == '\'') {
            if (strings > 0 && !sized_since) {
                memcpy(buf + o, " auto ", 6);
                o += 6;
            }
            size_t j = i + 1;
            while (j < n && val[j] != c) ++j;
            if (j >= n) return 0;
            i = j;
            ++strings;
            sized_since = 0;
            buf[o++] = ' ';
            continue;
        }
        if (c != ' ' && c != '\t') sized_since = 1;
        buf[o++] = c;
    }
    if (strings > 0 && !sized_since) {
        if (o + 5 >= sizeof buf) return 0;
        memcpy(buf + o, " auto", 5);
        o += 5;
    }
    buf[o] = '\0';
    int sizes[CSS_GRID_TRACKS_MAX] = { 0 };
    int pos = 0;
    int cnt = walk_tracks(buf, o, sizes, NULL, CSS_GRID_TRACKS_MAX, &pos);
    if (cnt < 1) return 0;
    if (cnt > CSS_GRID_COLS_MAX) cnt = CSS_GRID_COLS_MAX;
    if (cap < 1 + CSS_GRID_TRACKS_MAX) return 0;
    dst[0].prop = P_GRID_ROWS;
    dst[0].ival = cnt;
    for (int k = 0; k < CSS_GRID_TRACKS_MAX; ++k) {
        dst[1 + k].prop = P_GRID_RTRACK0 + k;
        dst[1 + k].ival = sizes[k];
    }
    return 1 + CSS_GRID_TRACKS_MAX;
}

/* --- calc() for length values -------------------------------------------------
 *
 * A small recursive-descent evaluator over +, -, *, / and parens. Operands are
 * plain numbers or px/em/rem/vw/vh/vmin/vmax lengths -- the same units interp_len
 * itself accepts (no %: this engine has no containing block to resolve it
 * against, so calc() cannot reach further than interp_len already can). Bounded:
 * the whole expression already lives inside one CSS_VAL_TOK_MAX token,
 * and CSS_CALC_MAX_DEPTH additionally caps parenthesis nesting -- never unbounded
 * recursion. Dimensionally checked like real calc(): +/- require both sides to be
 * the same "shape" (both lengths, or both bare numbers); * requires at least one
 * bare-number side; / requires a bare-number, non-zero divisor. A bare-number
 * *result* (e.g. calc(2 * 3), no length anywhere) is not a valid length -> fails. */
#define CSS_CALC_MAX_DEPTH 8

/* Max arguments of one min()/max() call (clamp() takes exactly three). More fail
 * the declaration (anti-DoS; the whole value already fits one CSS_VAL_TOK_MAX token). */
#define CSS_MATHFN_MAX_ARGS 8

/* A calc() term: its value at the parse context PLUS its derivative with
 * respect to the element's font-size (spec/css_length.md section 8.4). Carrying
 * `em` through the arithmetic is what makes `calc(2em + 10px)` exact at any
 * font-size instead of frozen at the initial 16px. */
/* `pct` is the percentage component, carried through the arithmetic exactly like
 * `em` and for exactly the same reason: a calc() result is the affine combination
 * a*1px + b*1em + c*1%, and CSS Values 4 section 10 lets an author mix all three.
 * Collapsing the percentage at parse time is impossible -- its basis is the
 * containing block, which the element-free cascade does not know -- so it travels
 * symbolically to bx_lp_px, the one place a percentage becomes pixels.
 *
 * Before this, calc() understood no percentage at all, so `width: calc(100% - 2rem)`
 * -- the single most common responsive idiom on the web -- was dropped whole. */
/* bare0: the token was a unitless 0. Under +/- it may stand for a length (lenient,
 * like every engine's legacy path); under * and / it is the NUMBER zero, or the
 * Tailwind idiom calc(<length> * var(--reverse)) with --reverse:0 fails as length*length. */
typedef struct calc_val { double px; double em; double lh; double pct; int is_length; int bare0; } calc_val;
/* basis > 0: what a percentage is compared against inside min()/max()/clamp(); 0 = unknown, and
 * then a percentage there fails the function. */
typedef struct calc_parser { const char *s; size_t n, i; double basis; } calc_parser;

static void calc_skip_ws(calc_parser *p) {
    while (p->i < p->n && (p->s[p->i] == ' ' || p->s[p->i] == '\t')) ++p->i;
}

static int calc_expr(calc_parser *p, calc_val *out, int depth);

/* Consumes "name(" (case-insensitive) at the cursor; 0 leaves the cursor put. */
static int calc_match_fn(calc_parser *p, const char *name) {
    size_t len = strlen(name);
    if (p->i + len + 1 > p->n) return 0;
    for (size_t k = 0; k < len; ++k)
        if (csel_lower_ch(p->s[p->i + k]) != name[k]) return 0;
    if (p->s[p->i + len] != '(') return 0;
    p->i += len + 1;
    return 1;
}

/*
 * The font-size derivative of a min()/max()/clamp() result.
 *
 * These are piecewise linear, not affine: WHICH operand wins depends on the
 * font-size, so once two operands disagree about their derivative the result
 * has no single slope and cannot be folded later. That fails closed to 0 --
 * i.e. the value stays frozen at the initial context, which is exactly what the
 * engine did before font-relative folding existed. Inventing a slope would be
 * worse than keeping the old answer.
 *
 * When every operand shares one derivative the result provably has it too,
 * whichever operand wins, so that case IS exact and is kept.
 */
/* Shared by BOTH symbolic components: the percentage is piecewise for exactly the
 * same reason the em derivative is -- which operand min()/max()/clamp() selects
 * depends on the containing block, which is unknown here -- so it obeys the same
 * rule instead of a second copy of it. The `lh` count is the third of them. */
static void calc_piecewise(const calc_val *args, int nargs, calc_val *out) {
    calc_val a = args[0];
    out->em = a.em;
    out->lh = a.lh;
    out->pct = a.pct;
    for (int k = 1; k < nargs; ++k) {
        if (args[k].em != a.em) out->em = 0.0;
        if (args[k].lh != a.lh) out->lh = 0.0;
        if (args[k].pct != a.pct) out->pct = 0.0;
    }
}

/* The operand min (kind 0), max (1) or clamp (2, lo/mid/hi) selects when 100% is `basis` px. */
static int calc_winner(const calc_val *args, int nargs, int kind, double basis) {
    double v[CSS_MATHFN_MAX_ARGS];
    int best = 0;
    for (int k = 0; k < nargs; ++k) v[k] = args[k].px + args[k].pct * basis / 100.0;
    if (kind == 2) {
        int m = (v[1] < v[2]) ? 1 : 2;
        return (v[0] > v[m]) ? 0 : m;
    }
    for (int k = 1; k < nargs; ++k)
        if (kind == 0 ? v[k] < v[best] : v[k] > v[best]) best = k;
    return best;
}

/* min()/max()/clamp() (2026-07-10): comma-separated full expressions, every
 * argument the same shape (all lengths or all bare numbers, like +/-). clamp(lo,
 * mid, hi) is max(lo, min(mid, hi)) per CSS and takes exactly three arguments;
 * min/max take 1..CSS_MATHFN_MAX_ARGS. Depth-bounded with the parens. kind: 0
 * min, 1 max, 2 clamp. */
static int calc_mathfn(calc_parser *p, calc_val *out, int depth, int kind) {
    if (depth >= CSS_CALC_MAX_DEPTH) return 0;
    calc_val args[CSS_MATHFN_MAX_ARGS];
    int nargs = 0;
    for (;;) {
        if (nargs >= CSS_MATHFN_MAX_ARGS) return 0;
        if (!calc_expr(p, &args[nargs], depth + 1)) return 0;
        ++nargs;
        calc_skip_ws(p);
        if (p->i < p->n && p->s[p->i] == ',') { ++p->i; continue; }
        break;
    }
    if (p->i >= p->n || p->s[p->i] != ')') return 0;
    ++p->i;
    for (int k = 1; k < nargs; ++k)
        if (args[k].is_length != args[0].is_length) return 0;
    /* Which operand wins depends on the containing block. With a basis to compare against the
     * winner is kept whole, percentage included; without one the function fails (min(50%, 600px)
     * would compare a px half of 0 and collapse the element). width and height carry the other
     * operand as a bound instead (cb_math_bounds). */
    for (int k = 0; k < nargs; ++k) {
        if (args[k].pct == 0.0) continue;
        if (!(p->basis > 0.0) || (kind == 2 && nargs != 3)) return 0;
        *out = args[calc_winner(args, nargs, kind, p->basis)];
        out->bare0 = 0;
        return 1;
    }
    if (kind == 2) {
        if (nargs != 3) return 0;
        double m = (args[1].px < args[2].px) ? args[1].px : args[2].px;
        out->px = (args[0].px > m) ? args[0].px : m;
        calc_piecewise(args, nargs, out);
        out->is_length = args[0].is_length;
        return 1;
    }
    double best = args[0].px;
    for (int k = 1; k < nargs; ++k) {
        if (kind == 0) { if (args[k].px < best) best = args[k].px; }
        else           { if (args[k].px > best) best = args[k].px; }
    }
    out->px = best;
    calc_piecewise(args, nargs, out);
    out->is_length = args[0].is_length;
    return 1;
}

/* One number or length token, a parenthesized sub-expression, a nested calc(),
 * or a math function call (min/max/clamp). */
static int calc_factor(calc_parser *p, calc_val *out, int depth) {
    out->bare0 = 0;
    out->lh = 0.0;
    calc_skip_ws(p);
    if (calc_match_fn(p, "min"))   return calc_mathfn(p, out, depth, 0);
    if (calc_match_fn(p, "max"))   return calc_mathfn(p, out, depth, 1);
    if (calc_match_fn(p, "clamp")) return calc_mathfn(p, out, depth, 2);
    if (calc_match_fn(p, "calc")) {          /* nested calc(): plain grouping */
        if (depth >= CSS_CALC_MAX_DEPTH) return 0;
        if (!calc_expr(p, out, depth + 1)) return 0;
        calc_skip_ws(p);
        if (p->i >= p->n || p->s[p->i] != ')') return 0;
        ++p->i;
        return 1;
    }
    if (p->i < p->n && p->s[p->i] == '(') {
        if (depth >= CSS_CALC_MAX_DEPTH) return 0;
        ++p->i;
        if (!calc_expr(p, out, depth + 1)) return 0;
        calc_skip_ws(p);
        if (p->i >= p->n || p->s[p->i] != ')') return 0;
        ++p->i;
        return 1;
    }
    int neg = 0;
    if (p->i < p->n && (p->s[p->i] == '+' || p->s[p->i] == '-')) {
        neg = (p->s[p->i] == '-');
        ++p->i;
        calc_skip_ws(p);
    }
    double num;
    const char *end;
    if (!cb_parse_num(p->s + p->i, &num, &end)) return 0;
    p->i += (size_t)(end - (p->s + p->i));
    if (neg) num = -num;
    /* Collect the unit identifier that follows the number and resolve it
     * through the canonical table, so calc() understands exactly the same set
     * of units as a plain declaration -- it used to know only px/em/rem and the
     * viewport units, which made `calc(100% - 12pt)` fail as a whole while
     * `calc(100% - 12px)` worked. A run that is not a length unit falls through
     * to the bare-number path, whose leftover characters then fail the whole
     * expression (fail closed). */
    size_t un = 0;
    while (p->i + un < p->n && un < CL_MAX_TOKEN) {
        char c = csel_lower_ch(p->s[p->i + un]);
        if (c < 'a' || c > 'z') break;
        ++un;
    }
    if (un > 0) {
        cl_ctx ctx = cl_ctx_initial();
        double per;
        if (cl_unit_scale(p->s + p->i, un, &ctx, &per) == CL_OK) {
            out->px = num * per;
            int lines = un == 2 && csel_lower_ch(p->s[p->i]) == 'l' && csel_lower_ch(p->s[p->i + 1]) == 'h';
            out->em = lines ? 0.0 : num * cl_unit_font_ratio(p->s + p->i, un);   /* lines, not ems */
            out->lh = lines ? num : 0.0;
            out->pct = 0.0;
            out->is_length = 1; p->i += un; return 1;
        }
    }
    if (p->i < p->n && p->s[p->i] == '%') {
        out->px = 0.0;
        out->em = 0.0;
        out->pct = num;
        out->is_length = 1;   /* a <percentage> is dimensional, like a length */
        ++p->i;
        return 1;
    }
    out->px = num;                      /* a bare number: length only if exactly 0 */
    out->em = 0.0;
    out->pct = 0.0;
    out->is_length = (num == 0.0);
    out->bare0 = (num == 0.0);
    return 1;
}

/* '*' and '/' bind tighter than '+'/'-'. */
static int calc_term(calc_parser *p, calc_val *out, int depth) {
    if (!calc_factor(p, out, depth)) return 0;
    for (;;) {
        calc_skip_ws(p);
        if (p->i >= p->n || (p->s[p->i] != '*' && p->s[p->i] != '/')) break;
        char op = p->s[p->i++];
        calc_val rhs;
        if (!calc_factor(p, &rhs, depth)) return 0;
        if (rhs.bare0) rhs.is_length = 0;
        if (op == '*' && out->bare0) out->is_length = 0;
        out->bare0 = 0;
        if (op == '*') {
            if (out->is_length && rhs.is_length) return 0;   /* length*length: invalid */
            out->em = out->em * rhs.px + rhs.em * out->px;
            out->lh = out->lh * rhs.px + rhs.lh * out->px;
            out->pct = out->pct * rhs.px + rhs.pct * out->px;
            out->px = out->px * rhs.px;
            out->is_length = out->is_length || rhs.is_length;
        } else {
            if (rhs.is_length || rhs.px == 0.0) return 0;    /* divisor must be a nonzero number */
            out->px = out->px / rhs.px;
            out->em = out->em / rhs.px;
            out->lh = out->lh / rhs.px;
            out->pct = out->pct / rhs.px;
        }
    }
    return 1;
}

static int calc_expr(calc_parser *p, calc_val *out, int depth) {
    if (!calc_term(p, out, depth)) return 0;
    for (;;) {
        calc_skip_ws(p);
        if (p->i >= p->n || (p->s[p->i] != '+' && p->s[p->i] != '-')) break;
        char op = p->s[p->i++];
        calc_val rhs;
        if (!calc_term(p, &rhs, depth)) return 0;
        if (rhs.bare0 && !out->is_length) rhs.is_length = 0;
        if (out->bare0 && !rhs.is_length) out->is_length = 0;
        out->bare0 = 0;
        if (out->is_length != rhs.is_length) return 0;       /* length +/- number: invalid */
        out->px = (op == '+') ? out->px + rhs.px : out->px - rhs.px;
        out->em = (op == '+') ? out->em + rhs.em : out->em - rhs.em;
        out->lh = (op == '+') ? out->lh + rhs.lh : out->lh - rhs.lh;
        out->pct = (op == '+') ? out->pct + rhs.pct : out->pct - rhs.pct;
    }
    return 1;
}

/* Evaluates the inside of a calc(...) (v[0,vlen), the "calc(" prefix and matching
 * ")" already stripped by the caller). Fails closed on any leftover/unparsed input,
 * mismatched parens, a dimensionless result, or a dimensional error. */
static int calc_eval_val(const char *v, size_t vlen, calc_val *r) {
    calc_parser p = { v, vlen, 0, 0.0 };
    if (!calc_expr(&p, r, 0)) return 0;
    calc_skip_ws(&p);
    return p.i == vlen && r->is_length;
}

static int calc_eval_full(const char *v, size_t vlen, double *out_px, double *out_em,
                          double *out_pct) {
    calc_val r;
    if (!calc_eval_val(v, vlen, &r)) return 0;
    *out_px = r.px;
    if (out_em != NULL) *out_em = r.em;
    if (out_pct != NULL) *out_pct = r.pct;
    return 1;
}

/* The font-size derivative of a calc() body, for value_em_milli. */
static int calc_eval_em(const char *v, size_t vlen, double *out_em) {
    double px;
    return calc_eval_full(v, vlen, &px, out_em, NULL);
}

/* True if s (already trimmed) is a "calc(...)" call spanning the whole string
 * (case-insensitive keyword, balanced trailing paren); on success the argument
 * span is written to *inner_start / *inner_len. */
static int calc_unwrap(const char *s, size_t *inner_start, size_t *inner_len) {
    size_t n = strlen(s);
    if (n < 6) return 0;   /* "calc()" minimum */
    if (csel_lower_ch(s[0]) != 'c' || csel_lower_ch(s[1]) != 'a' || csel_lower_ch(s[2]) != 'l' ||
        csel_lower_ch(s[3]) != 'c' || s[4] != '(' || s[n - 1] != ')')
        return 0;
    *inner_start = 5;
    *inner_len = n - 6;
    return 1;
}

/* Parses one box-model length. Accepts "Npx", a bare "0", "Nem"/"Nrem" (x16 px,
 * the engine's base font), viewport units (vw/vh/vmin/vmax vs the normalized
 * 1920x1080 viewport; see viewport_unit_px), "calc(...)" over the same units
 * (+, -, *, /, parens; see calc_eval), and (when allow_auto) "auto". Rejects %
 * and bare non-zero numbers outside calc() (fail closed: they need a containing
 * block the parser does not have). Returns 1 with *out = CSS_LEN_AUTO or a
 * signed px clamped to [-CSS_LEN_MAX, CSS_LEN_MAX]; 0 if unsupported. */
/* A whole value that is ONE math function -- calc(...), or a bare min()/max()/
 * clamp() -- evaluated to its three components (px, font-size coefficient, %).
 * Returns 1 when v is such a value and evaluates to a length, 0 when it is one but
 * does not (fail closed), -1 when v is not a math function at all. */
static int math_eval_whole(const char *v, double *px, double *em, double *pct) {
    size_t cs, cl;
    *em = 0.0;
    *pct = 0.0;
    if (calc_unwrap(v, &cs, &cl))
        return calc_eval_full(v + cs, cl, px, em, pct) ? 1 : 0;
    /* The m/c prefix check keeps plain lengths off the calc machinery; the whole
     * value must be exactly one function call whose result is a length. */
    if (csel_lower_ch(v[0]) == 'm' || csel_lower_ch(v[0]) == 'c') {
        size_t n = strlen(v);
        calc_parser p = { v, n, 0, 0.0 };
        int kind = -1;
        if (calc_match_fn(&p, "min")) kind = 0;
        else if (calc_match_fn(&p, "max")) kind = 1;
        else if (calc_match_fn(&p, "clamp")) kind = 2;
        if (kind >= 0) {
            calc_val r;
            if (!calc_mathfn(&p, &r, 0, kind)) return 0;
            calc_skip_ws(&p);
            if (p.i != n || !r.is_length) return 0;
            *px = r.px;
            *em = r.em;
            *pct = r.pct;
            return 1;
        }
    }
    return -1;
}

/* The function name at the cursor, consumed with its "(": 0 min, 1 max, 2 clamp, -1 none. */
static int calc_fn_kind(calc_parser *p) {
    if (calc_match_fn(p, "min")) return 0;
    if (calc_match_fn(p, "max")) return 1;
    if (calc_match_fn(p, "clamp")) return 2;
    return -1;
}

static cb_lp3 lp3_of(const calc_val *c) {
    double pm = c->pct * 10.0;
    cb_lp3 r = { css_round_clamp(c->px, -CSS_LEN_MAX, CSS_LEN_MAX),
                 css_round_clamp(pm, -CSS_PCT_MAX, CSS_PCT_MAX),
                 css_round_clamp(c->em * 1000.0, -CSS_EM_MILLI_MAX, CSS_EM_MILLI_MAX),
                 css_round_clamp(c->lh * 1000.0, -CSS_EM_MILLI_MAX, CSS_EM_MILLI_MAX) };
    return r;
}

int cb_math_bounds(const char *v, cb_lp3 *mid, cb_lp3 *lo, cb_lp3 *hi) {
    if (v == NULL) return 0;
    size_t cs = 0, cl = strlen(v);
    if (calc_unwrap(v, &cs, &cl)) { /* calc(min(...)) groups, nothing more */ }
    calc_parser p = { v + cs, cl, 0, 0.0 };
    calc_skip_ws(&p);
    const int kind = calc_fn_kind(&p);
    if (kind < 0) return 0;
    calc_val a[CSS_MATHFN_MAX_ARGS];
    int n = 0;
    for (;;) {
        if (n >= 3 || !calc_expr(&p, &a[n], 1) || !a[n].is_length) return 0;
        ++n;
        calc_skip_ws(&p);
        if (p.i < p.n && p.s[p.i] == ',') { ++p.i; continue; }
        break;
    }
    if (p.i >= p.n || p.s[p.i] != ')') return 0;
    ++p.i;
    calc_skip_ws(&p);
    if (p.i != p.n || n != (kind == 2 ? 3 : 2)) return 0;
    if (kind == 2) {
        *lo = lp3_of(&a[0]);
        *mid = lp3_of(&a[1]);
        *hi = lp3_of(&a[2]);
        return CB_BOUND_LO | CB_BOUND_HI;
    }
    /* The percentage is the value and the length its bound: where the percentage has no basis the
     * box sizes to its content, still bounded. */
    const int m = (a[0].pct != 0.0) ? 0 : 1;
    *mid = lp3_of(&a[m]);
    *(kind == 0 ? hi : lo) = lp3_of(&a[1 - m]);
    return kind == 0 ? CB_BOUND_HI : CB_BOUND_LO;
}

/* What a percentage of prop is compared against when the containing block is not known yet: the
 * viewport, on the axis the percentage measures; 0 for the properties that do not take part. A
 * corner radius measures its own box, which is narrower than the page. */
static double pick_basis(const char *prop, double vw, double vh) {
    static const char *const W_PROPS[] = { "padding", "margin", "inset", "left", "right", "flex",
                                           "min-width", "max-width", "min-inline-size",
                                           "max-inline-size", "text-indent" };
    static const char *const H_PROPS[] = { "top", "bottom", "min-height", "max-height",
                                           "min-block-size", "max-block-size" };
    for (size_t k = 0; k < sizeof H_PROPS / sizeof H_PROPS[0]; ++k)
        if (strcmp(prop, H_PROPS[k]) == 0) return vh;
    for (size_t k = 0; k < sizeof W_PROPS / sizeof W_PROPS[0]; ++k) {
        size_t n = strlen(W_PROPS[k]);
        if (strncmp(prop, W_PROPS[k], n) == 0 && (prop[n] == '\0' || prop[n] == '-')) return vw;
    }
    if (strncmp(prop, "border", 6) == 0 && strstr(prop, "radius") != NULL) return vw / 2.0;
    return 0.0;
}

int cb_math_pick(const char *prop, const char *v, double vw, double vh, char *out, size_t cap) {
    if (prop == NULL || v == NULL || out == NULL || cap == 0) return 0;
    if (strchr(v, '%') == NULL || strchr(v, '(') == NULL) return 0;
    double basis = pick_basis(prop, vw, vh);
    const int is_w = strcmp(prop, "width") == 0 || strcmp(prop, "inline-size") == 0;
    if (is_w || strcmp(prop, "height") == 0 || strcmp(prop, "block-size") == 0) {
        cb_lp3 b[3];
        if (cb_math_bounds(v, &b[0], &b[1], &b[2]) != 0) return 0;   /* exact, no need to pick */
        basis = is_w ? vw : vh;
    }
    if (!(basis > 0.0) || strpbrk(v, "\"'\\") != NULL) return 0;
    calc_parser p = { v, strlen(v), 0, basis };
    size_t o = 0;
    int changed = 0;
    while (p.i < p.n) {
        const size_t at = p.i;
        const char prev = (at > 0) ? v[at - 1] : ' ';
        const int word = csel_ident_ch(prev);
        const int kind = word ? -1 : calc_fn_kind(&p);
        if (kind >= 0) {
            calc_val r;
            if (!calc_mathfn(&p, &r, 0, kind) || !r.is_length) return 0;
            if (memchr(v + at, '%', p.i - at) != NULL) {
                int w = snprintf(out + o, cap - o, "calc(%.4fpx + %.4fem + %.4f%%)",
                                 r.px - r.em * CL_INITIAL_FONT_SIZE, r.em, r.pct);
                if (w < 0 || (size_t)w >= cap - o) return 0;
                o += (size_t)w;
                changed = 1;
                continue;
            }
            p.i = at;   /* no percentage in it: its own text */
        }
        if (o + 1 >= cap) return 0;
        out[o++] = v[p.i++];
    }
    out[o] = '\0';
    return changed;
}

int cb_math_length_px(const char *v, double *px) {
    if (v == NULL || px == NULL) return 0;
    double mpx, mem, mpct;
    if (math_eval_whole(v, &mpx, &mem, &mpct) != 1) return 0;
    if (mpct != 0.0 || mpx != mpx) return 0;
    *px = mpx;
    return 1;
}

int cb_interp_len_px(const char *v, double *px) {
    double em, pct;
    int m = math_eval_whole(v, px, &em, &pct);
    if (m == 0) return 0;
    return (m == 1) ? pct == 0.0 : cb_length_px(v, px);
}

int cb_interp_len(const char *v, int allow_auto, int *out) {
    if (allow_auto && csel_ci_eq(v, "auto")) { *out = CSS_LEN_AUTO; return 1; }

    double mpx, mem, mpct;
    int m = math_eval_whole(v, &mpx, &mem, &mpct);
    if (m == 0) return 0;
    if (m == 1) {
        /* This caller's property is a pure <length>: a percentage term would be
         * silently dropped, so it fails closed instead. */
        if (mpct != 0.0) return 0;
        *out = css_round_clamp(mpx, -CSS_LEN_MAX, CSS_LEN_MAX);
        return 1;
    }

    /* Every unit CSS defines as a <length>, through the one canonical resolver.
     * This used to be a private four-unit table that silently dropped pt (and
     * pc/cm/mm/in/Q/ex/ch/lh), so a page written in points -- Hacker News, for
     * one -- lost every padding, margin and width it declared. */
    double px;
    if (!cb_length_px(v, &px)) return 0;
    *out = css_round_clamp(px, -CSS_LEN_MAX, CSS_LEN_MAX);
    return 1;
}

/* The css_pct_slot mirroring a px length slot, or -1 when the property does not
 * accept the <length-percentage> type. ONE table, so adding a percentage-capable
 * property is one row here and nothing else -- and so a property that must keep
 * rejecting `%` (letter-spacing, border-width, ...) does so by simply not
 * appearing. */
static int pct_slot_of(int slot) {
    switch (slot) {
        case P_MARGIN_TOP:    return CSS_PCT_MARGIN_TOP;
        case P_MARGIN_RIGHT:  return CSS_PCT_MARGIN_RIGHT;
        case P_MARGIN_BOTTOM: return CSS_PCT_MARGIN_BOTTOM;
        case P_MARGIN_LEFT:   return CSS_PCT_MARGIN_LEFT;
        case P_PAD_TOP:       return CSS_PCT_PAD_TOP;
        case P_PAD_RIGHT:     return CSS_PCT_PAD_RIGHT;
        case P_PAD_BOTTOM:    return CSS_PCT_PAD_BOTTOM;
        case P_PAD_LEFT:      return CSS_PCT_PAD_LEFT;
        case P_WIDTH:         return CSS_PCT_WIDTH;
        case P_MAXWIDTH:      return CSS_PCT_MAX_WIDTH;
        case P_MINWIDTH:      return CSS_PCT_MIN_WIDTH;
        case P_HEIGHT:        return CSS_PCT_HEIGHT;
        case P_MINHEIGHT:     return CSS_PCT_MIN_HEIGHT;
        case P_MAXHEIGHT:     return CSS_PCT_MAX_HEIGHT;
        case P_INSET_TOP:     return CSS_PCT_INSET_TOP;
        case P_INSET_RIGHT:   return CSS_PCT_INSET_RIGHT;
        case P_INSET_BOTTOM:  return CSS_PCT_INSET_BOTTOM;
        case P_INSET_LEFT:    return CSS_PCT_INSET_LEFT;
        case P_TEXTINDENT:    return CSS_PCT_TEXT_INDENT;
        case P_BORDER_RADIUS: return CSS_PCT_RADIUS_TL;
        case P_RADIUS_TR:     return CSS_PCT_RADIUS_TR;
        case P_RADIUS_BR:     return CSS_PCT_RADIUS_BR;
        case P_RADIUS_BL:     return CSS_PCT_RADIUS_BL;
        case P_TRANSFORM_TX:  return CSS_PCT_TRANSLATE_X;
        case P_TRANSFORM_TY:  return CSS_PCT_TRANSLATE_Y;
        case P_FLEX_BASIS:    return CSS_PCT_FLEX_BASIS;
        default:              return -1;
    }
}

/* Parses one <length-percentage> into its two components: *out_px (a px value,
 * CSS_LEN_AUTO, or 0 when the value is a pure percentage) and *out_pm (the
 * percentage in per-mille, 0 when there is none). Percentages are accepted only
 * when the caller asks (allow_pct), which is how properties whose grammar is a
 * bare <length> keep failing closed.
 *
 * calc() is resolved by the existing evaluator, which works in px and has no
 * containing block, so a calc() MIXING a percentage with a length still fails
 * closed rather than silently dropping the percentage half. */
/* The font-relative derivative of `v`, in thousandths of an em, saturating at
 * CSS_EM_MILLI_MAX. Zero for anything that does not move with the font-size --
 * which includes a plain px value, a percentage, `auto`, and any value this
 * module could not parse as a length at all.
 *
 * Deliberately re-resolves rather than being plumbed through interp_len's 17
 * call sites: the derivative is a property of the VALUE TEXT, so asking the one
 * canonical resolver for it keeps a single source of truth. calc() answers for
 * its own sum via calc_eval; a bare token answers through cl_resolve_lp. */
int cb_value_em_milli(const char *v) {
    double em = 0.0;

    size_t cs, cl;
    if (calc_unwrap(v, &cs, &cl)) {
        if (!calc_eval_em(v + cs, cl, &em)) return 0;
    } else {
        cl_ctx ctx = cl_ctx_initial();
        cl_lp lp;
        if (cl_resolve_lp(v, &ctx, &lp) != CL_OK) return 0;
        em = lp.em;
    }
    if (!isfinite(em) || em == 0.0) return 0;

    double milli = em * 1000.0;
    if (milli >  (double)CSS_EM_MILLI_MAX) milli =  (double)CSS_EM_MILLI_MAX;
    if (milli < -(double)CSS_EM_MILLI_MAX) milli = -(double)CSS_EM_MILLI_MAX;
    return (int)(milli < 0.0 ? milli - 0.5 : milli + 0.5);
}

/* The `lh` count of `v` in thousandths, for the cascade to re-resolve against the
 * element's computed line-height (spec/css_length.md section 8.6). */
int cb_value_lh_milli(const char *v) {
    if (v == NULL) return 0;
    size_t cs, cl;
    double lh;
    if (calc_unwrap(v, &cs, &cl)) {
        calc_val r;
        if (!calc_eval_val(v + cs, cl, &r)) return 0;
        lh = r.lh;
    } else {
        cl_ctx ctx = cl_ctx_initial();
        cl_lp lp;
        if (cl_resolve_lp(v, &ctx, &lp) != CL_OK) return 0;
        lh = lp.lh;
    }
    if (!isfinite(lh)) return 0;
    return css_round_clamp(lh * 1000.0, -CSS_EM_MILLI_MAX, CSS_EM_MILLI_MAX);
}

int cb_clip_inset(const char *val, int px[4], int pm[4]) {
    if (val == NULL || px == NULL || pm == NULL) return 0;
    while (*val == ' ' || *val == '\t') ++val;
    if (strncmp(val, "inset(", 6) != 0) return 0;
    const char *p = val + 6;
    const char *close = strchr(p, ')');
    if (close == NULL) return 0;
    const char *round_kw = NULL;
    for (const char *q = p; q + 5 <= close; ++q)
        if (strncmp(q, "round", 5) == 0 && (q == p || q[-1] == ' ')) { round_kw = q; break; }
    size_t len = (size_t)((round_kw != NULL ? round_kw : close) - p);
    char body[CSS_VAL_TOK_MAX * 4];
    if (len >= sizeof body) return 0;
    memcpy(body, p, len);
    body[len] = '\0';
    int ipx[4], ipm[4], n = 0;
    const char *cur = body;
    char tok[CSS_VAL_TOK_MAX];
    while (cb_next_ws_token(&cur, tok, sizeof tok)) {
        if (n == 4) return 0;
        if (!cb_interp_lp(tok, 0, 1, &ipx[n], &ipm[n])) return 0;
        ++n;
    }
    if (n == 0) return 0;
    /* 1..4 values expand like margin: t | t,r=l... */
    static const int pick[5][4] = { {0,0,0,0}, {0,0,0,0}, {0,1,0,1}, {0,1,2,1}, {0,1,2,3} };
    int t = pick[n][0], r = pick[n][1], b = pick[n][2], l = pick[n][3];
    px[0] = ipx[t];  pm[0] = ipm[t];
    px[1] = -ipx[r]; pm[1] = 1000 - ipm[r];
    px[2] = -ipx[b]; pm[2] = 1000 - ipm[b];
    px[3] = ipx[l];  pm[3] = ipm[l];
    return 1;
}

int cb_interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, int *out_pm) {
    *out_pm = 0;
    if (cb_interp_len(v, allow_auto, out_px)) return 1;
    if (!allow_pct) return 0;

    /* calc() that MIXES a percentage with a length. interp_len above already ran
     * the same expression and failed closed on the percentage term (its property
     * may not accept one); here the property does, so both halves are kept and
     * travel symbolically to bx_lp_px. `width: calc(100% - 2rem)` is the most
     * common responsive idiom on the web and used to be dropped whole. */
    size_t cs, cl;
    if (calc_unwrap(v, &cs, &cl)) {
        double px = 0.0, pct = 0.0;
        if (!calc_eval_full(v + cs, cl, &px, NULL, &pct)) return 0;
        double pm = pct * 10.0;
        if (pm >  (double)CSS_PCT_MAX) pm =  (double)CSS_PCT_MAX;
        if (pm < -(double)CSS_PCT_MAX) pm = -(double)CSS_PCT_MAX;
        *out_pm = (int)(pm < 0.0 ? pm - 0.5 : pm + 0.5);
        *out_px = css_round_clamp(px, -CSS_LEN_MAX, CSS_LEN_MAX);
        return 1;
    }

    cl_ctx ctx = cl_ctx_initial();
    cl_lp lp;
    if (cl_resolve_lp(v, &ctx, &lp) != CL_OK || !lp.has_pct) return 0;

    double pm = lp.pct * 10.0;
    if (pm >  (double)CSS_PCT_MAX) pm =  (double)CSS_PCT_MAX;
    if (pm < -(double)CSS_PCT_MAX) pm = -(double)CSS_PCT_MAX;
    *out_pm = (int)(pm < 0.0 ? pm - 0.5 : pm + 0.5);
    *out_px = css_round_clamp(lp.px, -CSS_LEN_MAX, CSS_LEN_MAX);
    return 1;
}

/* Whether a <length-percentage> whose two halves are (px_val, pct_pm) can be
 * non-negative once its basis is known.
 *
 * A property that forbids negative values (width, padding, ...) cannot decide that
 * by looking at one half: `calc(100% - 6px)` has a NEGATIVE px half and a positive
 * percentage half, and its used value is positive for any containing block wider
 * than 6px. Rejecting on the px half alone dropped the single most common
 * responsive idiom on the web. CSS Values 4 section 10.1 is explicit that a
 * calc() result out of range is CLAMPED at used-value time, not invalid at parse
 * time -- so the only thing rejected here is a value that can never be positive.
 * The clamp itself belongs to the consumer of the used value, not to the cascade. */
int cb_lp_can_be_nonneg(int px_val, int pct_pm) {
    if (px_val == CSS_LEN_AUTO || px_val == CSS_LEN_UNSET) return 1;
    if (px_val >= 0 && pct_pm >= 0) return 1;
    /* Mixed signs: the basis decides, so it is representable. */
    return (px_val < 0 && pct_pm > 0) || (pct_pm < 0 && px_val > 0);
}

/* Emits one box length declaration for slot into dst (cap permitting). A negative
 * value is rejected unless allow_neg (margins allow it; padding/width do not).
 *
 * When the property accepts <length-percentage> (pct_slot_of(slot) >= 0) this
 * writes BOTH halves, always -- including a 0 percentage for a plain length.
 * Emitting only the half that changed would leave a lower-specificity `width:50%`
 * combining with a winning `width:200px`, which is exactly the cascade bug the
 * old separate P_WIDTH_PCT slot had.
 *
 * Returns the number of decls written (0 = unsupported value or no room). */
/* How `auto` is treated for a given <length-percentage> slot.
 *
 * The distinction is not cosmetic. On a margin, `auto` is a real value with real
 * behaviour (it absorbs free space, which is how `margin:0 auto` centres). On
 * width/height/min/max it means "size to content" -- and content sizing IS this
 * engine's behaviour for an undeclared box dimension, so the correct
 * representation of `width:auto` is an unset dimension whose CASCADE SLOT is
 * claimed. Claiming matters: `.a{width:200px} .a.b{width:auto}` must come out
 * content-sized, and dropping the second declaration (which is what happened
 * before) left the 200px in place. 90 declarations in the measured corpus. */
#define AUTO_REJECT 0   /* `auto` is not in this property's value grammar */
#define AUTO_VALUE  1   /* `auto` is a distinct value -> CSS_LEN_AUTO */
#define AUTO_RESET  2   /* `auto` is this engine's unset behaviour -> claim, write nothing */
/* max-width/max-height take `none`, not `auto`, as their "no constraint" initial
 * value (CSS 2.1 section 10.4). Same reset semantics, different spelling -- kept a
 * distinct mode so `width:none`, which is not valid CSS, still fails closed. */
#define AUTO_RESET_NONE 3

/* width/height whose value is a min()/max()/clamp() over a percentage: the value, then the bounds the
 * cascade folds into min-/max- once it closes (spec/css_length.md section 8.8). */
static int emit_bounded(css_decl *dst, int cap, int slot, int ps, const char *val) {
    if ((slot != P_WIDTH && slot != P_HEIGHT) || cap < 6) return 0;
    cb_lp3 mid, lo, hi;
    const int have = cb_math_bounds(val, &mid, &lo, &hi);
    if (have == 0 || !cb_lp_can_be_nonneg(mid.px, mid.pm)) return 0;
    const int base = (slot == P_WIDTH) ? P_WIDTH_LO : P_HEIGHT_LO;
    int n = 0;
    dst[n++] = (css_decl){ .prop = slot, .emil = mid.em, .lhil = mid.lh,
                           .ival = (mid.pm != 0 && mid.px == 0) ? CSS_LEN_UNSET : mid.px };
    dst[n++] = (css_decl){ .prop = P_PCT_FIRST + ps, .ival = mid.pm };
    if (have & CB_BOUND_LO) {
        dst[n++] = (css_decl){ .prop = base, .ival = lo.px, .emil = lo.em, .lhil = lo.lh };
        dst[n++] = (css_decl){ .prop = base + 1, .ival = lo.pm };
    }
    if (have & CB_BOUND_HI) {
        dst[n++] = (css_decl){ .prop = base + 2, .ival = hi.px, .emil = hi.em, .lhil = hi.lh };
        dst[n++] = (css_decl){ .prop = base + 3, .ival = hi.pm };
    }
    return n;
}

int cb_emit_len(css_decl *dst, int cap, int slot, const char *val,
                    int allow_auto, int allow_neg) {
    int ps = pct_slot_of(slot);
    int need = (ps >= 0) ? 2 : 1;
    if (cap < need) return 0;

    /* A CSS-wide keyword -- and `auto` where auto IS the unset behaviour -- claims
     * the slot(s) and writes nothing. BOTH halves are claimed, for the same reason
     * every other emitter writes both: leaving the % half unclaimed would let a
     * lower-specificity `width:50%` survive underneath a `width:auto` that won. */
    if (cb_wide_keyword(val) ||
        (allow_auto == AUTO_RESET && csel_ci_eq(val, "auto")) ||
        (allow_auto == AUTO_RESET_NONE &&
         (csel_ci_eq(val, "none") || csel_ci_eq(val, "auto")))) {
        dst[0].prop = slot;
        dst[0].ival = CSS_LEN_UNSET;
        dst[0].emil = 0;
        dst[0].lhil = 0;
        dst[0].wide = 2;
        if (ps < 0) return 1;
        dst[1].prop = P_PCT_FIRST + ps;
        dst[1].ival = 0;
        dst[1].emil = 0;
        dst[1].lhil = 0;
        dst[1].wide = 2;
        return 2;
    }

    /* The intrinsic sizing keywords (CSS Sizing 3 section 5.1). They are values of
     * the <width> type, not lengths, so like `auto` they ride the out-of-band
     * sentinel channel; the two AUTO_RESET modes are exactly the sizing properties
     * (width, height, min-width, min-height, max-width, max-height) and so
     * exactly where the grammar allows them. `stretch` and its prefixed spellings fill the containing block, which
     * IS a block box's `auto` behaviour, so they claim without a sentinel. */
    if (allow_auto == AUTO_RESET || allow_auto == AUTO_RESET_NONE) {
        int kw = 0;
        if (csel_ci_eq(val, "min-content"))      kw = CSS_LEN_MIN_CONTENT;
        else if (csel_ci_eq(val, "max-content")) kw = CSS_LEN_MAX_CONTENT;
        else if (csel_ci_eq(val, "fit-content")) kw = CSS_LEN_FIT_CONTENT;
        else if (csel_ci_eq(val, "stretch") || csel_ci_eq(val, "available") ||
                 csel_ci_eq(val, "fill") || csel_ci_eq(val, "fill-available"))
            kw = CSS_LEN_UNSET;
        else if (csel_span_eq(val, "fit-content(", 12, 1)) {
            /* fit-content(L) is min(max-content, max(min-content, L)) (Sizing 3
             * section 5.1). Its upper bound is L, and a box that cannot measure its
             * own content uses that bound -- so the length inside is the used value
             * this engine can honour, and it is read with the same resolver as any
             * other length rather than a second parser. */
            size_t vn = strlen(val);
            if (vn > 13u && val[vn - 1] == ')') {
                char inner[CSS_VAL_TOK_MAX];
                if (cb_copy_trim(val, 12, vn - 1, inner, sizeof inner) != (size_t)-1 &&
                    inner[0] != '\0')
                    return cb_emit_len(dst, cap, slot, inner, AUTO_REJECT, allow_neg);
            }
            return 0;
        }
        if (kw != 0) {
            dst[0].prop = slot;
            dst[0].ival = kw;
            dst[0].emil = 0;
            dst[0].lhil = 0;
            dst[0].wide = 2;
            if (ps < 0) return 1;
            dst[1].prop = P_PCT_FIRST + ps;
            dst[1].ival = 0;
            dst[1].emil = 0;
            dst[1].lhil = 0;
            dst[1].wide = 2;
            return 2;
        }
    }

    int o, pm;
    if (!cb_interp_lp(val, allow_auto, ps >= 0, &o, &pm))
        return emit_bounded(dst, cap, slot, ps, val);
    if (!allow_neg && !cb_lp_can_be_nonneg(o, pm)) return 0;

    dst[0].prop = slot;
    dst[0].ival = o;
    /* The font-relative half of the value, alongside the px and % halves. A
     * length emitter is the ONLY thing that writes it, which is what guarantees
     * a non-length slot can never carry one. */
    dst[0].emil = (o == CSS_LEN_AUTO) ? 0 : cb_value_em_milli(val);
    dst[0].lhil = (o == CSS_LEN_AUTO) ? 0 : cb_value_lh_milli(val);
    if (ps < 0) return 1;
    /* A pure percentage leaves the px half UNSET, not 0: `width: 50%` states
     * nothing about an absolute width, and zeroing it would read as `width: 0`
     * everywhere the percentage cannot be resolved. */
    if (pm != 0 && o == 0) dst[0].ival = CSS_LEN_UNSET;
    dst[1].prop = P_PCT_FIRST + ps;
    dst[1].ival = pm;
    return 2;
}

/* Extracts the next whitespace-separated token starting at *p into tok (bounded to
 * cap, NUL-terminated), advancing *p past it and any leading whitespace. A token
 * may itself contain balanced parens -- so "calc(1px + 2px)" (which has spaces
 * INSIDE it) is ONE token, not split apart at the space after "1px" -- tracked via
 * a paren-depth counter, so every multi-value shorthand below can carry a calc()
 * value exactly like a single-value property can. Every shorthand tokenizer in
 * this file that might hand a token to interp_len (transitively: margin/padding/
 * inset, flex-basis, border/outline width, text-shadow/box-shadow offsets) uses
 * this helper, so calc() works uniformly instead of only in single-value
 * properties. Returns 0 (tok untouched) when there is nothing left to read. */
int cb_next_ws_token(const char **p, char *tok, size_t cap) {
    while (**p == ' ' || **p == '\t') ++*p;
    if (**p == '\0') return 0;
    size_t k = 0;
    int depth = 0;
    while (**p != '\0') {
        if (**p == '(') ++depth;
        else if (**p == ')') { if (depth > 0) --depth; }
        else if (depth == 0 && (**p == ' ' || **p == '\t')) break;
        if (k + 1 < cap) tok[k++] = **p;
        ++*p;
    }
    tok[k] = '\0';
    return 1;
}

/* Expands a margin/padding shorthand (1..4 whitespace-separated lengths, CSS order
 * all / "v h" / "t h b" / "t r b l") into the four contiguous slots starting at
 * slot_top (top,right,bottom,left). Any unsupported token drops the WHOLE shorthand
 * (fail closed, never a partial box). Returns the number of decls written (<= cap). */
int cb_expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg,
                       css_decl *dst, int cap) {
    int px[4], pm[4], em[4], lh[4], nv = 0;
    const char *p = val;
    char tok[CSS_VAL_TOK_MAX];
    int accepts_pct = pct_slot_of(slot_top) >= 0;
    while (nv < 4 && cb_next_ws_token(&p, tok, sizeof tok)) {
        int o, q;
        if (!cb_interp_lp(tok, allow_auto, accepts_pct, &o, &q)) return 0;
        if (!allow_neg && !cb_lp_can_be_nonneg(o, q)) return 0;
        px[nv] = o; pm[nv] = q;
        em[nv] = (o == CSS_LEN_AUTO) ? 0 : cb_value_em_milli(tok);
        lh[nv] = (o == CSS_LEN_AUTO) ? 0 : cb_value_lh_milli(tok);
        ++nv;
    }
    if (nv == 0) return 0;
    {
        char extra[CSS_VAL_TOK_MAX];
        if (cb_next_ws_token(&p, extra, sizeof extra)) return 0;
    }
    /* CSS shorthand order: all / "v h" / "t h b" / "t r b l". */
    static const int PICK[4][4] = {
        { 0, 0, 0, 0 }, { 0, 1, 0, 1 }, { 0, 1, 2, 1 }, { 0, 1, 2, 3 }
    };
    const int *pick = PICK[nv - 1];
    int n = 0;
    for (int s = 0; s < 4; ++s) {
        int src = pick[s];
        int slot = slot_top + s;
        int ps = pct_slot_of(slot);
        if (n + ((ps >= 0) ? 2 : 1) > cap) break;
        dst[n].prop = slot;
        /* Same rule as emit_len: a pure percentage leaves the px half unset. */
        dst[n].ival = (pm[src] != 0 && px[src] == 0) ? CSS_LEN_UNSET : px[src];
        dst[n].emil = em[src];
        dst[n].lhil = lh[src];
        ++n;
        if (ps >= 0) {
            dst[n].prop = P_PCT_FIRST + ps;
            dst[n].ival = pm[src];
            ++n;
        }
    }
    return n;
}

/* Expands a two-slot logical shorthand (margin-inline / padding-block /
 * inset-inline: one value sets both sides, two set start then end; 2026-07-10).
 * Fail closed on zero, more than two, or any uninterpretable token. */
int cb_expand_box2(const char *val, int slot_start, int slot_end,
                       int allow_auto, int allow_neg, css_decl *dst, int cap) {
    char toks[2][CSS_VAL_TOK_MAX];
    int nv = 0;
    const char *p = val;
    char tok[CSS_VAL_TOK_MAX];
    while (nv < 2 && cb_next_ws_token(&p, tok, sizeof tok)) {
        memcpy(toks[nv], tok, sizeof tok);
        ++nv;
    }
    if (nv == 0 || cb_next_ws_token(&p, tok, sizeof tok)) return 0;

    /* Both sides go through emit_len, so the <length-percentage> handling (and
     * the both-halves cascade rule) lives in exactly one place. */
    int slots[2] = { slot_start, slot_end };
    const char *src[2] = { toks[0], (nv == 2) ? toks[1] : toks[0] };
    int n = 0;
    for (int s = 0; s < 2; ++s) {
        int w = cb_emit_len(dst + n, cap - n, slots[s], src[s], allow_auto, allow_neg);
        if (w == 0) return 0;   /* fail closed: never a partial logical pair */
        n += w;
    }
    return n;
}

