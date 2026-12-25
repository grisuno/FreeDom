/*
 * test_css — CMocka suite for the author-CSS parser + simple cascade.
 *
 * Covers inline declaration parsing (every supported property), <style> block
 * parsing with type/class/id/universal/compound/group selectors, the cascade
 * (specificity, document order, inline-wins), inheritance being the caller's job
 * (resolve returns unset for non-matching), and the security rules (url() dropped,
 * @-rules skipped, unknown ignored, malformed never crashes).
 */

#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>

#include "css.h"
#include "css_gradient.h"
#include "flex_layout.h"
#include "css_select.h"
#include "css_vars.h"
#include "webfont.h"

#define CSS_FONT_PCT (CSS_FONT_ONE / 100)   /* one percent of a font-size */

/* --- inline declarations --- */

static void test_inline_color_and_bg(void **state) {
    (void)state;
    css_style s = css_parse_inline("color:#ff0000; background-color: #00ff00", 0);
    assert_int_equal(s.color, 0xff0000);
    assert_int_equal(s.background, 0x00ff00);
}

static void test_inline_text_align(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("text-align:center", 0).text_align, CSS_ALIGN_CENTER);
    assert_int_equal(css_parse_inline("text-align: RIGHT", 0).text_align, CSS_ALIGN_RIGHT);
    assert_int_equal(css_parse_inline("text-align:justify", 0).text_align, CSS_ALIGN_JUSTIFY);
    assert_int_equal(css_parse_inline("color:red", 0).text_align, CSS_ALIGN_UNSET);
}

static void test_inline_font_size(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("font-size:32px", 0).font_scale, 200 * CSS_FONT_PCT);   /* 32/16 */
    assert_int_equal(css_parse_inline("font-size:2em", 0).font_scale, 200 * CSS_FONT_PCT);
    assert_int_equal(css_parse_inline("font-size:150%", 0).font_scale, 150 * CSS_FONT_PCT);
    assert_int_equal(css_parse_inline("font-size:large", 0).font_scale, 11250);
    assert_int_equal(css_parse_inline("font-size:x-large", 0).font_scale, 150 * CSS_FONT_PCT);
    assert_int_equal(css_parse_inline("color:red", 0).font_scale, 0);          /* unset */
}

/* 2026-07-31: a font-size carries whether its percent is OF THE 16px ROOT (absolute
 * units and the absolute keywords) or of the inherited size (em/%/smaller/larger).
 * Without the flag the painter multiplied an absolute px onto the UA heading scale
 * and every author-styled <h1> rendered at double size. spec/css.md "font-size:
 * absolute vs relative". */
static void test_inline_font_size_absolute_flag(void **state) {
    (void)state;
    /* Absolute units: percent is of the 16px root, font_abs set. */
    assert_int_equal(css_parse_inline("font-size:40px", 0).font_abs, 1);
    assert_int_equal(css_parse_inline("font-size:40px", 0).font_scale, 250 * CSS_FONT_PCT);
    assert_int_equal(css_parse_inline("font-size:12pt", 0).font_abs, 1);
    assert_int_equal(css_parse_inline("font-size:1.5rem", 0).font_abs, 1);
    assert_int_equal(css_parse_inline("font-size:1.5rem", 0).font_scale, 150 * CSS_FONT_PCT);
    assert_int_equal(css_parse_inline("font-size:4vw", 0).font_abs, 1);

    /* Absolute keywords. */
    assert_int_equal(css_parse_inline("font-size:medium", 0).font_abs, 1);
    assert_int_equal(css_parse_inline("font-size:large", 0).font_abs, 1);
    assert_int_equal(css_parse_inline("font-size:xx-small", 0).font_abs, 1);

    /* Relative: em/% and the relative keywords keep multiplying the inherited size. */
    assert_int_equal(css_parse_inline("font-size:2em", 0).font_abs, 0);
    assert_int_equal(css_parse_inline("font-size:2em", 0).font_scale, 200 * CSS_FONT_PCT);
    assert_int_equal(css_parse_inline("font-size:150%", 0).font_abs, 0);
    assert_int_equal(css_parse_inline("font-size:smaller", 0).font_abs, 0);
    assert_int_equal(css_parse_inline("font-size:larger", 0).font_abs, 0);

    /* Unset stays unset on both fields. */
    assert_int_equal(css_parse_inline("color:red", 0).font_abs, 0);
    assert_int_equal(css_parse_inline("color:red", 0).font_scale, 0);
}

static void test_inline_line_height(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("line-height:1.5", 0).line_scale, 150);  /* unitless */
    assert_int_equal(css_parse_inline("line-height:2", 0).line_scale, 200);
    assert_int_equal(css_parse_inline("line-height:160%", 0).line_scale, CSS_LINE_ABS_BASE + 256); /* a length once computed */
    assert_int_equal(css_parse_inline("line-height:normal", 0).line_scale, CSS_LINE_NORMAL);
    /* An absolute <length> is that many px, not a multiple of the font-size
     * (CSS 2.1 10.8.1): it travels as CSS_LINE_ABS_BASE + tenths of px. */
    assert_int_equal(css_parse_inline("line-height:24px", 0).line_scale, CSS_LINE_ABS_BASE + 240);
    assert_int_equal(css_parse_inline("line-height:1.5em", 0).line_scale, CSS_LINE_ABS_BASE + 240);
    assert_int_equal(css_parse_inline("line-height:2rem", 0).line_scale, CSS_LINE_ABS_BASE + 320);
    assert_int_equal(css_parse_inline("color:red", 0).line_scale, 0);          /* unset */
    /* Clamped to the anti-DoS range [CSS_LINE_MIN, CSS_LINE_MAX]. */
    assert_int_equal(css_parse_inline("line-height:99", 0).line_scale, CSS_LINE_MAX);
    assert_int_equal(css_parse_inline("line-height:0.001", 0).line_scale, CSS_LINE_MIN);
}

static void test_inline_font_weight_style(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("font-weight:bold", 0).bold, 1);
    assert_int_equal(css_parse_inline("font-weight:700", 0).bold, 1);
    assert_int_equal(css_parse_inline("font-weight:400", 0).bold, 0);
    assert_int_equal(css_parse_inline("font-weight:normal", 0).bold, 0);
    assert_int_equal(css_parse_inline("color:red", 0).bold, -1);               /* unset */
    assert_int_equal(css_parse_inline("font-style:italic", 0).italic, 1);
    assert_int_equal(css_parse_inline("font-style:normal", 0).italic, 0);
    assert_int_equal(css_parse_inline("color:red", 0).italic, -1);
}

static void test_inline_text_decoration(void **state) {
    (void)state;
    /* Single line keywords. */
    assert_int_equal(css_parse_inline("text-decoration:underline", 0).text_decoration,
                     CSS_DECO_UNDERLINE);
    assert_int_equal(css_parse_inline("text-decoration: line-through", 0).text_decoration,
                     CSS_DECO_LINE_THROUGH);
    assert_int_equal(css_parse_inline("text-decoration:OVERLINE", 0).text_decoration,
                     CSS_DECO_OVERLINE);
    /* The -line longhand is an alias. */
    assert_int_equal(css_parse_inline("text-decoration-line:underline", 0).text_decoration,
                     CSS_DECO_UNDERLINE);
    /* none is an explicit value (0), distinct from unset (-1). */
    assert_int_equal(css_parse_inline("text-decoration:none", 0).text_decoration, 0);
    /* Combined keywords OR together; CSS3 style/color/thickness tokens are ignored. */
    assert_int_equal(css_parse_inline("text-decoration:underline overline", 0).text_decoration,
                     CSS_DECO_UNDERLINE | CSS_DECO_OVERLINE);
    assert_int_equal(css_parse_inline("text-decoration:underline wavy red 2px", 0).text_decoration,
                     CSS_DECO_UNDERLINE);
    /* A value with no line keyword at all (only a color) is dropped -> unset. */
    assert_int_equal(css_parse_inline("text-decoration:red", 0).text_decoration, -1);
    /* An unrelated property leaves it unset. */
    assert_int_equal(css_parse_inline("color:red", 0).text_decoration, -1);
}

/* --- text-presentation extensions (Hito 23b-6) --- */

static void test_font_family(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("font-family:serif", 0).font_family, CSS_FF_SERIF);
    assert_int_equal(css_parse_inline("font-family:monospace", 0).font_family, CSS_FF_MONO);
    /* A concrete name maps to its generic bucket; the first recognised entry wins. */
    assert_int_equal(css_parse_inline("font-family:Arial, Helvetica, sans-serif", 0).font_family,
                     CSS_FF_SANS);
    assert_int_equal(css_parse_inline("font-family:'Courier New', monospace", 0).font_family,
                     CSS_FF_MONO);
    /* Multi-word names compare whole; quotes optional. */
    assert_int_equal(css_parse_inline("font-family:\"Times New Roman\"", 0).font_family,
                     CSS_FF_SERIF);
    /* Unknown families fall through to the next entry, then to unset. */
    assert_int_equal(css_parse_inline("font-family:Frobnozz, cursive", 0).font_family,
                     CSS_FF_CURSIVE);
    assert_int_equal(css_parse_inline("font-family:Frobnozz", 0).font_family, CSS_FF_UNSET);
    /* Never phones home. */
    assert_int_equal(css_parse_inline("font-family:url(evil.woff)", 0).font_family, CSS_FF_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).font_family, CSS_FF_UNSET);
}

static void test_text_transform(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("text-transform:uppercase", 0).text_transform,
                     CSS_TT_UPPERCASE);
    assert_int_equal(css_parse_inline("text-transform:LOWERCASE", 0).text_transform,
                     CSS_TT_LOWERCASE);
    assert_int_equal(css_parse_inline("text-transform:capitalize", 0).text_transform,
                     CSS_TT_CAPITALIZE);
    assert_int_equal(css_parse_inline("text-transform:none", 0).text_transform, CSS_TT_NONE);
    assert_int_equal(css_parse_inline("text-transform:full-width", 0).text_transform,
                     CSS_TT_UNSET);  /* out of scope: fail closed */
    assert_int_equal(css_parse_inline("color:red", 0).text_transform, CSS_TT_UNSET);
}

static void test_letter_word_spacing(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("letter-spacing:2px", 0).letter_spacing, 2 * CSS_SPACING_ONE);
    assert_int_equal(css_parse_inline("letter-spacing:-1px", 0).letter_spacing, -CSS_SPACING_ONE);
    assert_int_equal(css_parse_inline("letter-spacing:normal", 0).letter_spacing, 0);
    assert_int_equal(css_parse_inline("word-spacing:4px", 0).word_spacing, 4 * CSS_SPACING_ONE);
    assert_int_equal(css_parse_inline("word-spacing:1em", 0).word_spacing, 16 * CSS_SPACING_ONE);
    /* %/calc/bare numbers are dropped (fail closed) -> unset sentinel. */
    assert_int_equal(css_parse_inline("letter-spacing:5%", 0).letter_spacing, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).letter_spacing, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).word_spacing, CSS_LEN_UNSET);
    /* Anti-DoS clamp. */
    assert_int_equal(css_parse_inline("letter-spacing:9999px", 0).letter_spacing, CSS_SPACING_MAX * CSS_SPACING_ONE);
    /* a fraction survives, and an em is the element's own */
    assert_int_equal(css_parse_inline("letter-spacing:.28px", 0).letter_spacing, 28);
    assert_int_equal(css_parse_inline("font-size:48px;letter-spacing:-.02em", 0).letter_spacing, -96);
}

static void test_text_shadow(void **state) {
    (void)state;
    css_style a = css_parse_inline("text-shadow:2px 3px #ff0000", 0);
    assert_int_equal(a.shadow_dx, 2);
    assert_int_equal(a.shadow_dy, 3);
    assert_int_equal(a.shadow_color, 0xff0000);
    /* Blur radius is accepted then ignored; color may come first. */
    css_style b = css_parse_inline("text-shadow:#00ff00 1px 1px 4px", 0);
    assert_int_equal(b.shadow_dx, 1);
    assert_int_equal(b.shadow_dy, 1);
    assert_int_equal(b.shadow_color, 0x00ff00);
    /* No color -> currentColor default (per CSS spec); still a shadow. */
    css_style c = css_parse_inline("text-shadow:2px 2px", 0);
    assert_int_equal(c.shadow_color, CC_COLOR_CURRENT);
    /* none is explicit (color -1). */
    assert_int_equal(css_parse_inline("text-shadow:none", 0).shadow_color, -1);
    /* Too few offsets / url() -> dropped (unset, color -1). */
    assert_int_equal(css_parse_inline("text-shadow:2px", 0).shadow_color, -1);
    assert_int_equal(css_parse_inline("text-shadow:2px 2px url(x)", 0).shadow_color, -1);
    assert_int_equal(css_parse_inline("color:red", 0).shadow_color, -1);
}

static void test_opacity(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("opacity:0.5", 0).opacity, 50);
    assert_int_equal(css_parse_inline("opacity:1", 0).opacity, 100);
    assert_int_equal(css_parse_inline("opacity:0", 0).opacity, 0);
    assert_int_equal(css_parse_inline("opacity:50%", 0).opacity, 50);
    assert_int_equal(css_parse_inline("opacity:2", 0).opacity, 100);   /* clamp */
    assert_int_equal(css_parse_inline("color:red", 0).opacity, -1);    /* unset */
}

static void test_vertical_align(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("vertical-align:super", 0).valign, CSS_VA_SUPER);
    assert_int_equal(css_parse_inline("vertical-align:sub", 0).valign, CSS_VA_SUB);
    assert_int_equal(css_parse_inline("vertical-align:baseline", 0).valign, CSS_VA_BASELINE);
    assert_int_equal(css_parse_inline("vertical-align:middle", 0).valign, CSS_VA_MIDDLE);
    assert_int_equal(css_parse_inline("vertical-align:top", 0).valign, CSS_VA_TOP);
    assert_int_equal(css_parse_inline("vertical-align:bottom", 0).valign, CSS_VA_BOTTOM);
    /* text-top/text-bottom align with the parent's CONTENT box rather than the line
     * box (CSS 2.1 section 10.8.1). With one line box per line and no separate
     * parent content edge, they land on the same edge as top/bottom -- which is a
     * closer answer than dropping them, since a dropped declaration leaves the
     * element on the BASELINE, a different place entirely. */
    assert_int_equal(css_parse_inline("vertical-align:text-top", 0).valign, CSS_VA_TOP);
    assert_int_equal(css_parse_inline("vertical-align:text-bottom", 0).valign, CSS_VA_BOTTOM);
    /* A <length>/<percentage> offset still fails closed: there is no sub-line
     * placement to apply it to, and inventing one would move text nowhere real. */
    assert_int_equal(css_parse_inline("vertical-align:4px", 0).valign, CSS_VA_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).valign, CSS_VA_UNSET);
}

static void test_text_indent(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("text-indent:32px", 0).text_indent, 32);
    assert_int_equal(css_parse_inline("text-indent:2em", 0).text_indent, 32);
    assert_int_equal(css_parse_inline("text-indent:-10px", 0).text_indent, -10);
    assert_int_equal(css_parse_inline("text-indent:5%", 0).text_indent, CSS_LEN_UNSET); /* dropped */
    assert_int_equal(css_parse_inline("color:red", 0).text_indent, CSS_LEN_UNSET);
}

static void test_white_space(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("white-space:nowrap", 0).white_space, CSS_WS_NOWRAP);
    assert_int_equal(css_parse_inline("white-space:pre", 0).white_space, CSS_WS_PRE);
    assert_int_equal(css_parse_inline("white-space:normal", 0).white_space, CSS_WS_NORMAL);
    assert_int_equal(css_parse_inline("white-space:pre-wrap", 0).white_space, CSS_WS_PRE_WRAP);
    /* break-spaces collapses to pre-wrap since 2026-07-10 (wrap distinction only) */
    assert_int_equal(css_parse_inline("white-space:break-spaces", 0).white_space, CSS_WS_PRE_WRAP);
    assert_int_equal(css_parse_inline("color:red", 0).white_space, CSS_WS_UNSET);
}

static void test_list_style_type(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("list-style-type:square", 0).list_style, CSS_LS_SQUARE);
    assert_int_equal(css_parse_inline("list-style-type:decimal", 0).list_style, CSS_LS_DECIMAL);
    assert_int_equal(css_parse_inline("list-style-type:lower-alpha", 0).list_style,
                     CSS_LS_LOWER_ALPHA);
    assert_int_equal(css_parse_inline("list-style-type:none", 0).list_style, CSS_LS_NONE);
    /* The shorthand: the recognised type token wins, image url() is ignored. */
    assert_int_equal(css_parse_inline("list-style:square inside", 0).list_style, CSS_LS_SQUARE);
    assert_int_equal(css_parse_inline("list-style:circle url(dot.png)", 0).list_style,
                     CSS_LS_UNSET);  /* url() drops the whole declaration */
    assert_int_equal(css_parse_inline("color:red", 0).list_style, CSS_LS_UNSET);
}

static void test_text_ext_cascade_and_important(void **state) {
    (void)state;
    /* The new props ride the normal cascade: specificity then inline-wins, and
     * !important raises the tier. */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "p { text-transform: uppercase; font-family: serif; }"
        "p.lead { text-transform: lowercase !important; }", 0, &sh), CSS_OK);
    const char *cls[] = { "lead" };
    css_style s = css_resolve(sh, "p", NULL, cls, 1, "font-family: monospace", 0);
    assert_int_equal(s.text_transform, CSS_TT_LOWERCASE);  /* !important wins */
    assert_int_equal(s.font_family, CSS_FF_MONO);          /* inline wins */
    css_free(sh);
}

static void test_inline_display(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("display:none", 0).display, CSS_DISP_NONE);
    assert_int_equal(css_parse_inline("display:flex", 0).display, CSS_DISP_FLEX);
    assert_int_equal(css_parse_inline("display:grid", 0).display, CSS_DISP_GRID);
    assert_int_equal(css_parse_inline("display:block", 0).display, CSS_DISP_BLOCK);
    assert_int_equal(css_parse_inline("color:red", 0).display, CSS_DISP_UNSET);
    /* The initial value is `inline` (CSS Display 3 2), for `unset` too: it is not inherited. */
    assert_int_equal(css_parse_inline("display:initial", 0).display, CSS_DISP_INLINE);
    assert_int_equal(css_parse_inline("display:unset", 0).display, CSS_DISP_INLINE);
}

/* The table roles of CSS 2.1 17.2. They used to fail closed to CSS_DISP_UNSET, which
 * collapsed every CSS-built table to one cell per row (spec/css.md "display de la
 * familia tabla"). inline-table shares the table code and the three row-group
 * spellings share one: the engine draws no distinction between them. */
static void test_inline_display_table_family(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("display:table", 0).display, CSS_DISP_TABLE);
    assert_int_equal(css_parse_inline("display:inline-table", 0).display, CSS_DISP_TABLE);
    assert_int_equal(css_parse_inline("display:table-row", 0).display, CSS_DISP_TABLE_ROW);
    assert_int_equal(css_parse_inline("display:table-cell", 0).display, CSS_DISP_TABLE_CELL);
    assert_int_equal(css_parse_inline("display:table-caption", 0).display,
                     CSS_DISP_TABLE_CAPTION);
    assert_int_equal(css_parse_inline("display:table-row-group", 0).display,
                     CSS_DISP_TABLE_ROW_GROUP);
    assert_int_equal(css_parse_inline("display:table-header-group", 0).display,
                     CSS_DISP_TABLE_ROW_GROUP);
    assert_int_equal(css_parse_inline("display:table-footer-group", 0).display,
                     CSS_DISP_TABLE_ROW_GROUP);
    assert_int_equal(css_parse_inline("display:table-column", 0).display,
                     CSS_DISP_TABLE_COLUMN);
    assert_int_equal(css_parse_inline("display:table-column-group", 0).display,
                     CSS_DISP_TABLE_COLUMN);
    /* Case-insensitive like every other keyword, and still fails closed on junk. */
    assert_int_equal(css_parse_inline("display:TABLE-CELL", 0).display, CSS_DISP_TABLE_CELL);
    assert_int_equal(css_parse_inline("display:table-zorp", 0).display, CSS_DISP_UNSET);
}

/* --- flex/grid container props (Hito 23b-2) --- */

static void test_inline_container_props(void **state) {
    (void)state;
    css_style f = css_parse_inline("display:flex; gap:12px; justify-content:center", 0);
    assert_int_equal(f.display, CSS_DISP_FLEX);
    assert_int_equal(f.gap, 12);
    assert_int_equal(f.justify, CSS_JUSTIFY_CENTER);
    assert_int_equal(f.grid_cols, 0);  /* not a grid */

    css_style g = css_parse_inline("display:grid; grid-template-columns:1fr 1fr 1fr", 0);
    assert_int_equal(g.display, CSS_DISP_GRID);
    assert_int_equal(g.grid_cols, 3);

    /* every justify-content keyword maps to its css_justify. */
    assert_int_equal(css_parse_inline("justify-content:flex-start", 0).justify, CSS_JUSTIFY_START);
    assert_int_equal(css_parse_inline("justify-content:start", 0).justify, CSS_JUSTIFY_START);
    assert_int_equal(css_parse_inline("justify-content:flex-end", 0).justify, CSS_JUSTIFY_END);
    assert_int_equal(css_parse_inline("justify-content:space-between", 0).justify, CSS_JUSTIFY_SPACE_BETWEEN);
    assert_int_equal(css_parse_inline("justify-content:space-around", 0).justify, CSS_JUSTIFY_SPACE_AROUND);
    assert_int_equal(css_parse_inline("justify-content:space-evenly", 0).justify, CSS_JUSTIFY_SPACE_EVENLY);

    /* gap aliases; a two-value gap is row then column (2026-07-10). */
    assert_int_equal(css_parse_inline("grid-gap:8px", 0).gap, 8);
    assert_int_equal(css_parse_inline("column-gap:6px", 0).gap, 6);
    assert_int_equal(css_parse_inline("gap:10px 4px", 0).gap, 4);
    assert_int_equal(css_parse_inline("gap:10px 4px", 0).row_gap, 10);
    assert_int_equal(css_parse_inline("gap:normal", 0).gap, 0);
    /* a one-value gap sets BOTH axes: it must replace the row half an earlier two-value
     * rule left (the gitlab hero: `gap:48px 32px`, then `@media{gap:24px}`). */
    css_style g1 = css_parse_inline("gap:48px 32px;gap:24px", 0);
    assert_int_equal(g1.gap, 24);
    assert_int_equal(g1.row_gap, 24);
    assert_int_equal(css_parse_inline("gap:8px", 0).row_gap, 8);
}

static void test_sheet_container_props(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        ".row { display:flex; gap:16px; justify-content:space-between }\n"
        "#g { display:grid; grid-template-columns:1fr 1fr 1fr 1fr }", 0, &sh), CSS_OK);

    const char *row[] = { "row" };
    css_style f = css_resolve(sh, "div", NULL, row, 1, NULL, 0);
    assert_int_equal(f.display, CSS_DISP_FLEX);
    assert_int_equal(f.gap, 16);
    assert_int_equal(f.justify, CSS_JUSTIFY_SPACE_BETWEEN);

    css_style g = css_resolve(sh, "section", "g", NULL, 0, NULL, 0);
    assert_int_equal(g.display, CSS_DISP_GRID);
    assert_int_equal(g.grid_cols, 4);
    css_free(sh);
}

/* The container props go through the full cascade: inline beats the sheet. */
static void test_container_cascade_inline_wins(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".row{display:flex;gap:4px;justify-content:center}", 0, &sh), CSS_OK);
    const char *row[] = { "row" };
    css_style s = css_resolve(sh, "div", NULL, row, 1,
                              "gap:20px; justify-content:flex-end", 0);
    assert_int_equal(s.display, CSS_DISP_FLEX);   /* from the sheet */
    assert_int_equal(s.gap, 20);                  /* inline wins */
    assert_int_equal(s.justify, CSS_JUSTIFY_END); /* inline wins */
    css_free(sh);
}

/* Fail closed: a bad justify keyword is dropped (unset); grid-template-columns:none
 * is unset; gap and column count are clamped to their anti-DoS bounds. */
static void test_container_fail_closed_and_bounds(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("justify-content:bogus", 0).justify, CSS_JUSTIFY_UNSET);
    assert_int_equal(css_parse_inline("gap:abc", 0).gap, -1);          /* not a number */
    assert_int_equal(css_parse_inline("grid-template-columns:none", 0).grid_cols, 0);
    assert_int_equal(css_parse_inline("gap:999999px", 0).gap, CSS_GAP_MAX); /* clamped */

    /* A declaration value longer than the per-declaration value cap (CSS_URL_MAX,
     * widened 2026-07-16 so a background-image url() with a realistic CDN query
     * string is not itself dropped) is still dropped entirely (fail closed,
     * anti-DoS) — never silently truncated. The short display:grid declaration
     * in the same block still parses. */
    char buf[CSS_URL_MAX + 512];
    int r0 = snprintf(buf, sizeof buf, "display:grid;grid-template-columns:");
    assert_true(r0 > 0 && (size_t)r0 < sizeof buf);
    size_t k = (size_t)r0;
    for (int i = 0; i < CSS_URL_MAX; ++i) {
        size_t space = sizeof buf - k;
        if (space == 0) break;
        int r = snprintf(buf + k, space, "1fr ");
        if (r < 0 || (size_t)r >= space) break;
        k += (size_t)r;
    }
    css_style s = css_parse_inline(buf, 0);
    assert_int_equal(s.display, CSS_DISP_GRID);
    assert_int_equal(s.grid_cols, 0);
}

/* repeat()/minmax() track-count correctness (Hito: CSS layout expansion). Track
 * SIZES still are not resolved (every track lays out equal-width downstream), but
 * the COUNT is now correct instead of naive whitespace tokenization. */
static void test_grid_track_sizes_resolved(void **state) {
    (void)state;
    /* fr weights encode as -(N*100); px as positive px; auto as 0 */
    css_style s = css_parse_inline("grid-template-columns: 2fr 1fr", 0);
    assert_int_equal(s.grid_cols, 2);
    assert_int_equal(s.grid_col_w[0], -200);
    assert_int_equal(s.grid_col_w[1], -100);
    s = css_parse_inline("grid-template-columns: 200px 1fr auto", 0);
    assert_int_equal(s.grid_cols, 3);
    assert_int_equal(s.grid_col_w[0], 200);
    assert_int_equal(s.grid_col_w[1], -100);
    assert_int_equal(s.grid_col_w[2], 0);
    /* minmax takes its max component; repeat replicates the pattern's sizes */
    s = css_parse_inline("grid-template-columns: repeat(2, minmax(100px, 1fr))", 0);
    assert_int_equal(s.grid_cols, 2);
    assert_int_equal(s.grid_col_w[0], -100);
    assert_int_equal(s.grid_col_w[1], -100);
    /* tracks past CSS_GRID_TRACKS_MAX still count but stay auto */
    s = css_parse_inline("grid-template-columns: repeat(12, 2fr)", 0);
    assert_int_equal(s.grid_cols, 12);
    assert_int_equal(s.grid_col_w[0], -200);
    assert_int_equal(s.grid_col_w[CSS_GRID_TRACKS_MAX - 1], -200);
    /* fractional fr, content keywords and unknown tokens */
    s = css_parse_inline("grid-template-columns: 1.5fr min-content", 0);
    assert_int_equal(s.grid_cols, 2);
    assert_int_equal(s.grid_col_w[0], -150);
    assert_int_equal(s.grid_col_w[1], CSS_TRACK_MIN_CONTENT);   /* content keyword */
    s = css_parse_inline("grid-template-columns: 1fr bogus", 0);
    assert_int_equal(s.grid_col_w[1], 0);   /* unknown -> auto share */
}

static void test_grid_repeat_expands_count(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("grid-template-columns: repeat(3, 1fr)", 0).grid_cols, 3);
    assert_int_equal(
        css_parse_inline("grid-template-columns: repeat(2, 100px 1fr)", 0).grid_cols, 4);
    assert_int_equal(
        css_parse_inline("grid-template-columns: 200px repeat(3, 1fr) 100px", 0).grid_cols, 5);
    assert_int_equal(
        css_parse_inline("grid-template-rows: repeat(4, auto)", 0).grid_rows, 4);
}

static void test_grid_minmax_counts_as_one_track(void **state) {
    (void)state;
    assert_int_equal(
        css_parse_inline("grid-template-columns: minmax(100px, 1fr) 1fr", 0).grid_cols, 2);
    assert_int_equal(
        css_parse_inline("grid-template-columns: repeat(2, minmax(50px, 1fr))", 0).grid_cols, 2);
}

static void test_grid_repeat_malformed_fails_closed(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("grid-template-columns: repeat(3 1fr)", 0).grid_cols, 0);
    assert_int_equal(css_parse_inline("grid-template-columns: repeat(0, 1fr)", 0).grid_cols, 0);
    assert_int_equal(css_parse_inline("grid-template-columns: repeat(abc, 1fr)", 0).grid_cols, 0);
}

static void test_grid_repeat_clamped_anti_dos(void **state) {
    (void)state;
    assert_int_equal(
        css_parse_inline("grid-template-columns: repeat(999, 1fr)", 0).grid_cols,
        (int)CSS_GRID_COLS_MAX);
}

static void test_container_unset(void **state) {
    (void)state;
    css_style s = css_parse_inline("color:red", 0);
    assert_int_equal(s.gap, -1);
    assert_int_equal(s.justify, CSS_JUSTIFY_UNSET);
    assert_int_equal(s.grid_cols, 0);
}

/* --- security: never phone home, ignore junk --- */

static void test_url_value_dropped(void **state) {
    (void)state;
    /* A background with url() must NOT fetch, but the colour part IS honoured. */
    assert_int_equal(css_parse_inline("background: url(http://evil/x.png) #112233", 0).background, 0x112233);
    /* A bare url() with no colour still yields -1. */
    assert_int_equal(css_parse_inline("background: url(http://evil/x.png)", 0).background, -1);
    /* A plain color background is fine. */
    assert_int_equal(css_parse_inline("background:#112233", 0).background, 0x112233);
}

/* CSS Backgrounds 3 section 3.10: the shorthand resets every longhand it omits,
 * so ANY valid value without a colour -- `0 0` (a minified `none`), a position,
 * a repeat keyword -- leaves background-color transparent instead of being
 * dropped (which kept a lower rule's, or the UA button face's, colour). */
static void test_background_shorthand_resets_color(void **state) {
    (void)state;
    const char *vals[] = { "0 0", "no-repeat center", "left top / cover",
                           "none 0 0 no-repeat", "50% 50%" };
    for (size_t i = 0; i < sizeof vals / sizeof vals[0]; ++i) {
        char decl[96];
        snprintf(decl, sizeof decl, "background:#123456; background:%s", vals[i]);
        css_style s = css_parse_inline(decl, 0);
        assert_true(s.background == CC_COLOR_TRANSPARENT || s.background == -1);
    }
    /* still rejected: junk */
    assert_int_equal(css_parse_inline("background:#123456; background:wobble", 0).background,
                     0x123456);
}

static void test_unknown_props_ignored(void **state) {
    (void)state;
    css_style s = css_parse_inline("position:absolute; z-index:9; color:#abcdef; --x:1", 0);
    assert_int_equal(s.color, 0xabcdef);
    assert_int_equal(s.text_align, CSS_ALIGN_UNSET);
}

/* --- linear-gradient backgrounds (2026-07-11) --- */

static void test_linear_gradient_basic(void **state) {
    (void)state;
    css_style s = css_parse_inline("background: linear-gradient(to right, #ff0000, #0000ff)", 0);
    assert_int_equal(s.bg_grad_n, 2);
    assert_int_equal(s.bg_grad_angle, 90);
    assert_int_equal(s.bg_grad_c[0], 0xff0000);
    assert_int_equal(s.bg_grad_c[1], 0x0000ff);
    /* the background shorthand with a gradient resets the color part */
    assert_int_equal(s.background, -1);
}

static void test_linear_gradient_directions(void **state) {
    (void)state;
    /* no direction -> default 180 (to bottom) */
    assert_int_equal(css_parse_inline(
        "background-image: linear-gradient(red, blue)", 0).bg_grad_angle, 180);
    /* angle form, and a negative angle normalizes mod 360 */
    assert_int_equal(css_parse_inline(
        "background-image: linear-gradient(45deg, red, blue)", 0).bg_grad_angle, 45);
    assert_int_equal(css_parse_inline(
        "background-image: linear-gradient(-90deg, red, blue)", 0).bg_grad_angle, 270);
    /* corner keywords, either order */
    assert_int_equal(css_parse_inline(
        "background-image: linear-gradient(to top right, red, blue)", 0).bg_grad_angle, 45);
    assert_int_equal(css_parse_inline(
        "background-image: linear-gradient(to right top, red, blue)", 0).bg_grad_angle, 45);
    assert_int_equal(css_parse_inline(
        "background-image: linear-gradient(to left, red, blue)", 0).bg_grad_angle, 270);
}

static void test_linear_gradient_stops(void **state) {
    (void)state;
    /* stop positions are accepted but ignored (evenly spaced) */
    css_style s = css_parse_inline(
        "background: linear-gradient(to bottom, #111111 0%, #222222 100%)", 0);
    assert_int_equal(s.bg_grad_n, 2);
    assert_int_equal(s.bg_grad_c[0], 0x111111);
    assert_int_equal(s.bg_grad_c[1], 0x222222);
    /* three stops resolve; more than CSS_GRAD_STOPS_MAX keep the first ones */
    s = css_parse_inline(
        "background-image: linear-gradient(red, #00ff00, blue)", 0);
    assert_int_equal(s.bg_grad_n, 3);
    assert_int_equal(s.bg_grad_c[1], 0x00ff00);
    s = css_parse_inline(
        "background: linear-gradient(red, blue, green, yellow, white)", 0);
    assert_int_equal(s.bg_grad_n, 5);
    assert_int_equal(s.bg_grad_c[4], 0xffffff);
    s = css_parse_inline("background: linear-gradient(red,red,red,red,red,red,red,red,red)", 0);
    assert_int_equal(s.bg_grad_n, CSS_GRAD_STOPS_MAX);
    /* A position left out is halfway between its neighbours, and none goes back (CSS Images 3 3.4.3). */
    s = css_parse_inline("background: linear-gradient(red, blue 40%, lime, white 20%, black)", 0);
    static const int want[5] = { 0, 400, 400, 400, 1000 };
    for (int k = 0; k < 5; ++k) assert_int_equal(s.bg_grad_pos[k], want[k]);
    s = css_parse_inline("background: conic-gradient(from .25turn at -10% 100%, red 0deg 90deg, blue 1turn)", 0);
    assert_int_equal(s.bg_grad_angle, 90);
    cg_radial at = { CG_RAD_ELLIPSE, CG_RS_FARTHEST_CORNER, CG_LEN_UNSET, CG_LEN_UNSET, s.bg_rad_cx, s.bg_rad_cy };
    double cx, cy, rx, ry;
    cg_radial_geometry(&at, 200, 100, &cx, &cy, &rx, &ry);
    assert_true(cx == -20 && cy == 100);
    assert_int_equal(s.bg_grad_pos[1], 250);
    assert_int_equal(s.bg_grad_pos[2], 1000);
}

static void test_linear_gradient_fail_closed(void **state) {
    (void)state;
    /* fewer than 2 stops, junk color, or a repeating-* gradient: all unset */
    assert_int_equal(css_parse_inline("background: linear-gradient(red)", 0).bg_grad_n, 0);
    assert_int_equal(css_parse_inline(
        "background: linear-gradient(red, bogusnothing)", 0).bg_grad_n, 0);
    /* radial via the background shorthand works since 2026-07-19 (kind 1) */
    {
        css_style rs = css_parse_inline("background: radial-gradient(red, blue)", 0);
        assert_int_equal(rs.bg_grad_n, 2);
        assert_int_equal(rs.bg_grad_radial, 1);
    }
    assert_int_equal(css_parse_inline(
        "background-image: repeating-linear-gradient(red, blue)", 0).bg_grad_n, 0);
    /* conic via background-image works since 2026-07-19 (kind 2) */
    {
        css_style cs2 = css_parse_inline(
            "background-image: conic-gradient(red, blue)", 0);
        assert_int_equal(cs2.bg_grad_n, 2);
        assert_int_equal(cs2.bg_grad_radial, 2);
    }
    /* url() in background-image never fetches and never becomes a gradient */
    assert_int_equal(css_parse_inline(
        "background-image: url(http://evil/x.png)", 0).bg_grad_n, 0);
    /* the color-extraction path of the background shorthand is unchanged */
    css_style s = css_parse_inline("background: url(http://evil/x.png) #112233", 0);
    assert_int_equal(s.bg_grad_n, 0);
    assert_int_equal(s.background, 0x112233);
}

static void test_background_shorthand_resets_gradient(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "div { background: linear-gradient(red, blue) }\n"
        ".flat { background: #333333 }\n"
        "#grad { background: linear-gradient(to right, #aaaaaa, #bbbbbb) }", 0, &sh), CSS_OK);
    /* higher-specificity plain color CLEARS a lower-tier gradient (shorthand reset) */
    const char *flat[] = { "flat" };
    css_style a = css_resolve(sh, "div", NULL, flat, 1, NULL, 0);
    assert_int_equal(a.background, 0x333333);
    assert_int_equal(a.bg_grad_n, 0);
    /* and a higher-specificity gradient CLEARS a lower-tier color */
    css_style b = css_resolve(sh, "div", "grad", NULL, 0, NULL, 0);
    assert_int_equal(b.bg_grad_n, 2);
    assert_int_equal(b.background, -1);
    css_free(sh);
}

/* --- background-image: url(...) (2026-07-16) --- */

static void test_bg_image_url_basic(void **state) {
    (void)state;
    css_style s = css_parse_inline("background-image: url(hero.jpg)", 0);
    assert_string_equal(s.bg_image_url, "hero.jpg");
    assert_int_equal(s.bg_grad_n, 0);  /* mutually exclusive with the gradient slot */
}

static void test_bg_image_url_quoted(void **state) {
    (void)state;
    assert_string_equal(css_parse_inline(
        "background-image: url('a/b.png')", 0).bg_image_url, "a/b.png");
    assert_string_equal(css_parse_inline(
        "background-image: url(\"a/b.png\")", 0).bg_image_url, "a/b.png");
    /* bare, with internal whitespace trimmed */
    assert_string_equal(css_parse_inline(
        "background-image: url(  hero.jpg  )", 0).bg_image_url, "hero.jpg");
}

static void test_bg_image_url_absolute(void **state) {
    (void)state;
    /* an absolute https URL is captured raw -- css.c never fetches it, resolving
     * and deciding whether to fetch happens downstream (render_doc.c) */
    assert_string_equal(css_parse_inline(
        "background-image: url(https://cdn.example.com/hero.jpg?w=1200)", 0).bg_image_url,
        "https://cdn.example.com/hero.jpg?w=1200");
}

static void test_bg_image_url_none_and_junk_reset(void **state) {
    (void)state;
    assert_string_equal(css_parse_inline("background-image: none", 0).bg_image_url, "");
    assert_string_equal(css_parse_inline(
        "background-image: radial-gradient(red, blue)", 0).bg_image_url, "");
    /* malformed url(...) (unbalanced paren) resets rather than half-capturing */
    assert_string_equal(css_parse_inline(
        "background-image: url(hero.jpg", 0).bg_image_url, "");
}

static void test_bg_image_url_overlong_fails_closed(void **state) {
    (void)state;
    char big[CSS_URL_MAX + 64];
    memset(big, 'a', sizeof big - 1);
    big[sizeof big - 1] = '\0';
    char val[sizeof big + 32];
    snprintf(val, sizeof val, "background-image: url(%s.png)", big);
    /* an overlong url() text is dropped, fail closed -- never truncated-and-kept
     * (a truncated URL could resolve to a completely different, attacker-chosen
     * resource) */
    assert_string_equal(css_parse_inline(val, 0).bg_image_url, "");
}

static void test_bg_image_url_gradient_mutually_exclusive(void **state) {
    (void)state;
    /* a valid gradient wins and explicitly clears any image */
    css_style s = css_parse_inline("background-image: linear-gradient(red, blue)", 0);
    assert_int_equal(s.bg_grad_n, 2);
    assert_string_equal(s.bg_image_url, "");
}

static void test_bg_shorthand_captures_url_and_resets_color(void **state) {
    (void)state;
    css_style s = css_parse_inline("background: url(hero.jpg)", 0);
    assert_string_equal(s.bg_image_url, "hero.jpg");
    assert_int_equal(s.background, -1);
    assert_int_equal(s.bg_grad_n, 0);
    /* a plain color shorthand resets a previously-set image the same way it
     * already resets a gradient (cascade winner tracking) */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "div { background: url(hero.jpg) }\n"
        ".flat { background: #333333 }", 0, &sh), CSS_OK);
    const char *flat[] = { "flat" };
    css_style a = css_resolve(sh, "div", NULL, flat, 1, NULL, 0);
    assert_int_equal(a.background, 0x333333);
    assert_string_equal(a.bg_image_url, "");
    css_free(sh);
}

static void test_bg_size_and_repeat(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline(
        "background-size: cover", 0).bg_size, CSS_BGS_COVER);
    assert_int_equal(css_parse_inline(
        "background-size: contain", 0).bg_size, CSS_BGS_CONTAIN);
    assert_int_equal(css_parse_inline(
        "background-size: auto", 0).bg_size, CSS_BGS_AUTO);
    assert_int_equal(css_parse_inline(
        "background-repeat: repeat-x", 0).bg_repeat, CSS_BGR_REPEAT_X);
    assert_int_equal(css_parse_inline(
        "background-repeat: no-repeat", 0).bg_repeat, CSS_BGR_NO_REPEAT);
}

static void test_malformed_inline_no_crash(void **state) {
    (void)state;
    css_style s = css_parse_inline(";;: ; color ; :red; color::; color:#777;;", 0);
    assert_int_equal(s.color, 0x777777);
}

/* --- custom properties (--name) + var() --- */

static void test_custom_prop_var_basic(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(":root{--brand:#ff6600;} .btn{color:var(--brand);}", 0, &sh),
                     CSS_OK);
    const char *cl[] = { "btn" };
    css_style s = css_resolve(sh, "div", NULL, cl, 1, NULL, 0);
    assert_int_equal(s.color, 0xff6600);
    css_free(sh);
}

static void test_custom_prop_var_fallback_used_when_missing(void **state) {
    (void)state;
    css_style s = css_parse_inline("color: var(--missing, #123456)", 0);
    assert_int_equal(s.color, 0x123456);
}

static void test_custom_prop_var_no_fallback_drops_decl(void **state) {
    (void)state;
    /* No matching custom property and no fallback: the declaration is `unset`
     * (CSS Variables 1 section 3), which for `color` is the inherited one. */
    css_style s = css_parse_inline("color: var(--missing); background: #00ff00", 0);
    assert_int_equal(s.color, CC_COLOR_CURRENT);
    assert_int_equal(s.background, 0x00ff00);
}

static void test_custom_prop_var_chain(void **state) {
    (void)state;
    /* --b references --a: chained lookups resolve within CSS_VAR_MAX_DEPTH. */
    css_style s = css_parse_inline(
        "--a: #abcdef; --b: var(--a); color: var(--b)", 0);
    assert_int_equal(s.color, 0xabcdef);
}

static void test_custom_prop_var_self_reference_fails_closed(void **state) {
    (void)state;
    /* A cyclic reference never infinite-loops or crashes: it just fails to
     * resolve past CSS_VAR_MAX_DEPTH, which makes the declaration `unset`. */
    css_style s = css_parse_inline("--a: var(--a); color: var(--a); background: #010101", 0);
    assert_int_equal(s.color, CC_COLOR_CURRENT);
    assert_int_equal(s.background, 0x010101);
}

static void test_custom_prop_var_in_shorthand(void **state) {
    (void)state;
    /* var() can resolve just a fragment of a multi-value shorthand. */
    css_style s = css_parse_inline("--gap: 12px; margin: var(--gap) auto", 0);
    assert_int_equal(s.margin_top, 12);
    assert_int_equal(s.margin_bottom, 12);
    assert_int_equal(s.margin_left, CSS_LEN_AUTO);
    assert_int_equal(s.margin_right, CSS_LEN_AUTO);
}

static void test_custom_prop_var_later_declaration_wins(void **state) {
    (void)state;
    /* Among APPLICABLE rules, the last --name declaration wins (document order
     * approximates the cascade for the common multi-:root case). */
    css_sheet *sh = NULL;
    assert_int_equal(
        css_parse(":root{--c:#111111;} html{--c:#222222;} p{color:var(--c);}", 0, &sh),
        CSS_OK);
    css_style s = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(s.color, 0x222222);
    css_free(sh);
}

static void test_custom_prop_dark_media_not_collected_in_light(void **state) {
    (void)state;
    /* The dark-palette override lives inside @media (prefers-color-scheme: dark);
     * a light render must keep the light value (Wikipedia's night palette used to
     * clobber the day one and paint white-on-white). */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        ":root{--c:#111111;}"
        "@media (prefers-color-scheme: dark){:root{--c:#eeeeee;}}"
        "p{color:var(--c);}", 0, &sh), CSS_OK);
    css_style s = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(s.color, 0x111111);
    css_free(sh);
}

static void test_custom_prop_dark_media_collected_in_dark(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    css_media m = { 1, 0, CSS_MEDIA_DEFAULT_WIDTH, NULL, NULL, NULL, 0 };
    assert_int_equal(css_parse_media(
        ":root{--c:#111111;}"
        "@media (prefers-color-scheme: dark){:root{--c:#eeeeee;}}"
        "p{color:var(--c);}", 0, &m, &sh), CSS_OK);
    css_style s = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(s.color, 0xeeeeee);
    css_free(sh);
}

static void test_custom_prop_class_scoped_skipped_without_scope(void **state) {
    (void)state;
    /* A theme class the document root does not carry must not feed the table. */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        ":root{--c:#111111;} html.theme-dark{--c:#eeeeee;} p{color:var(--c);}",
        0, &sh), CSS_OK);
    css_style s = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(s.color, 0x111111);
    css_free(sh);
}

static void test_custom_prop_class_scoped_applies_with_root_scope(void **state) {
    (void)state;
    /* The same rule DOES apply when the class is present on <html>/<body>
     * (css_parse_scoped receives the live class list). */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse_scoped(
        ":root{--c:#111111;} html.theme-dark{--c:#eeeeee;} p{color:var(--c);}",
        0, NULL, "client-js theme-dark ltr", &sh), CSS_OK);
    css_style s = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(s.color, 0xeeeeee);
    css_free(sh);
}

static void test_custom_prop_descendant_scoped_skipped(void **state) {
    (void)state;
    /* A descendant-scoped declaration is not document-wide: skipped. */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse_scoped(
        ":root{--c:#111111;} .card .x{--c:#eeeeee;} p{color:var(--c);}",
        0, NULL, "card x", &sh), CSS_OK);
    css_style s = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(s.color, 0x111111);
    css_free(sh);
}

static void test_custom_prop_table_holds_hundreds(void **state) {
    (void)state;
    /* Real pages (Wikipedia: 201 distinct --names) exceed the old 64-entry cap;
     * the table must hold at least a few hundred without dropping the tail. */
    char sheet_text[16384];
    size_t o = 0;
    o += (size_t)snprintf(sheet_text + o, sizeof sheet_text - o, ":root{");
    for (int i = 0; i < 300; ++i)
        o += (size_t)snprintf(sheet_text + o, sizeof sheet_text - o, "--v%d:#101010;", i);
    o += (size_t)snprintf(sheet_text + o, sizeof sheet_text - o,
                          "--last:#445566;} p{color:var(--last);}");
    assert_true(o < sizeof sheet_text);
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(sheet_text, 0, &sh), CSS_OK);
    css_style s = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(s.color, 0x445566);
    css_free(sh);
}

/* --- custom-property table sized for real design systems (2026-09-29) ---
 * Measured on github.com: Primer declares 2443 distinct names, values longer than
 * 64 bytes and chains four hops deep, and scopes its palettes by attributes on
 * <html>. Each of these was a silent drop. */

static void test_custom_prop_long_value_survives(void **state) {
    (void)state;
    /* A value past the old 64-byte token bound (a real border/font stack is). */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        ":root{--p:1px                                                            "
        "2px 3px 4px;} p{padding:var(--p);}", 0, &sh), CSS_OK);
    css_style s = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(s.pad_top, 1);
    assert_int_equal(s.pad_right, 2);
    assert_int_equal(s.pad_bottom, 3);
    assert_int_equal(s.pad_left, 4);
    css_free(sh);
}

static void test_custom_prop_long_name_survives(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        ":root{--prettylights-syntax-brackethighlighter-unmatched-with-a-long-tail:#123abc;}"
        "p{color:var(--prettylights-syntax-brackethighlighter-unmatched-with-a-long-tail);}",
        0, &sh), CSS_OK);
    css_style s = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(s.color, 0x123abc);
    css_free(sh);
}

static void test_custom_prop_table_holds_thousands(void **state) {
    (void)state;
    enum { N = 3000, CAP = 64 * 1024 };
    char *text = (char *)malloc(CAP);
    assert_non_null(text);
    size_t o = 0;
    o += (size_t)snprintf(text + o, CAP - o, ":root{");
    for (int i = 0; i < N; ++i)
        o += (size_t)snprintf(text + o, CAP - o, "--v%d:#%06x;", i, i);
    o += (size_t)snprintf(text + o, CAP - o, "} p{color:var(--v2999);} a{color:var(--v7);}");
    assert_true(o < CAP);
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(text, 0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, 2999);
    assert_int_equal(css_resolve(sh, "a", NULL, NULL, 0, NULL, 0).color, 7);
    css_free(sh);
    free(text);
}

static void test_custom_prop_chain_eight_deep(void **state) {
    (void)state;
    css_style s = css_parse_inline(
        "--a:#0a0b0c; --b:var(--a); --c:var(--b); --d:var(--c); --e:var(--d);"
        "--f:var(--e); --g:var(--f); --h:var(--g); color:var(--h)", 0);
    assert_int_equal(s.color, 0x0a0b0c);
}

static void test_custom_prop_fanout_bounded(void **state) {
    (void)state;
    /* Exponential fan-out overflows the bounded output and fails the declaration
     * instead of burning CPU or memory. */
    css_style s = css_parse_inline(
        "--a:xxxxxxxxxxxxxxxx; --b:var(--a) var(--a); --c:var(--b) var(--b);"
        "--d:var(--c) var(--c); --e:var(--d) var(--d); --f:var(--e) var(--e);"
        "--g:var(--f) var(--f); --h:var(--g) var(--g); --i:var(--h) var(--h);"
        "--j:var(--i) var(--i); --k:var(--j) var(--j); font-family:var(--k);"
        "background:#020304", 0);
    assert_int_equal(s.background, 0x020304);
}

/* Root matcher for the attribute-scoped palette tests: the document root is
 * <html data-color-mode="dark" data-dark-theme="dark">. */
static int root_is_dark_html(void *ctx, const css_sel *sel) {
    (void)ctx;
    static const css_attr attrs[] = {
        { "data-color-mode", "dark" }, { "data-dark-theme", "dark" } };
    css_element html = { 0 };
    html.tag = "html";
    html.attrs = attrs;
    html.nattrs = 2;
    html.child_count = -1;
    return csel_matches(sel, &html, NULL, 0, NULL);
}

static void test_custom_prop_attr_scoped_via_root_matcher(void **state) {
    (void)state;
    css_media m = { 0, 0, CSS_MEDIA_DEFAULT_WIDTH, root_is_dark_html, NULL, NULL, 0 };
    css_sheet *sh = NULL;
    assert_int_equal(css_parse_media(
        "[data-color-mode=light][data-light-theme=light]{--fg:#111111;}"
        "[data-color-mode=dark][data-dark-theme=dark]{--fg:#f0f6fc;}"
        "p{color:var(--fg);}", 0, &m, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, 0xf0f6fc);
    css_free(sh);
}

static void test_custom_prop_attr_scoped_skipped_without_matcher(void **state) {
    (void)state;
    /* No matcher: attribute scopes stay fail-safe (skipped). */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        ":root{--fg:#111111;} [data-color-mode=dark]{--fg:#f0f6fc;} p{color:var(--fg);}",
        0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, 0x111111);
    css_free(sh);
}

/* `rem` is the root's computed size wherever it was declared: the style attribute wins over
 * a normal rule, and a size written in rem there means the initial 16px, once. */
static void test_rem_follows_the_root_style_attribute(void **state) {
    (void)state;
    static const struct { const char *css, *style; int w; } t[] = {
        { "p{width:10rem}", "font-size: 62.5%;font-family: Roboto", 100 },
        { "html{font-size:20px} p{width:10rem}", "font-size:10px", 100 },
        { "html{font-size:20px} p{width:10rem}", "color:red", 200 },
        { "p{width:10rem}", "font-size:2rem", 160 },
        { "p{width:10rem}", NULL, 160 },
    };
    for (size_t i = 0; i < sizeof t / sizeof t[0]; ++i) {
        css_media m = { 0, 0, CSS_MEDIA_DEFAULT_WIDTH, NULL, NULL, t[i].style, 0 };
        css_sheet *sh = NULL;
        assert_int_equal(css_parse_media(t[i].css, 0, &m, &sh), CSS_OK);
        assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).width, t[i].w);
        css_free(sh);
    }
}

static void test_custom_prop_root_matcher_rejects_descendant(void **state) {
    (void)state;
    /* The matcher is asked about the ROOT: a rule for a descendant of a matching
     * root is not document-wide and must not feed the table. */
    css_media m = { 0, 0, CSS_MEDIA_DEFAULT_WIDTH, root_is_dark_html, NULL, NULL, 0 };
    css_sheet *sh = NULL;
    assert_int_equal(css_parse_media(
        ":root{--fg:#111111;} [data-color-mode=dark] .card{--fg:#f0f6fc;}"
        "p{color:var(--fg);}", 0, &m, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, 0x111111);
    css_free(sh);
}


/* Media Queries 4 range syntax and not/or reach the cascade (spec/css_mq.md):
 * Tailwind v4's `.container` breakpoints and github's `(width<=767px)`. */
static void test_media_range_syntax_applies(void **state) {
    (void)state;
    css_media m = { 0, 0, 1000, NULL, NULL, NULL, 0 };
    css_sheet *sh = NULL;
    assert_int_equal(css_parse_media(
        ".c{width:100%}"
        "@media (width>=40rem){.c{max-width:40rem}}"
        "@media (width>=48rem){.c{max-width:48rem}}"
        "@media (width>=64rem){.c{max-width:64rem}}"
        "@media (width<=767px){p{color:#ff0000}}"
        "@media not all and (max-width:600px){p{background:#00ff00}}"
        "@media (prefers-reduced-motion:reduce){p{padding-top:9px}}", 0, &m, &sh), CSS_OK);
    const char *c[] = { "c" };
    assert_int_equal(css_resolve(sh, "div", NULL, c, 1, NULL, 0).max_width, 768);
    css_style ps = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(ps.color, -1);
    assert_int_equal(ps.background, 0x00ff00);
    assert_true(ps.pad_top != 9);
    css_free(sh);
}

/* --- @supports / @layer (spec/css_atrule.md, 2026-09-29) --- */

static void test_supports_true_block_applies(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "@supports (display:grid){p{color:#010203;}}"
        "@supports (display:no-such-value){p{background:#0a0a0a;}}"
        "@supports not (display:no-such-value){p{padding-top:5px;}}", 0, &sh), CSS_OK);
    css_style s = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(s.color, 0x010203);
    assert_int_equal(s.background, -1);
    assert_int_equal(s.pad_top, 5);
    css_free(sh);
}

/* A var() whose value the property does not take is invalid at computed-value time: the weaker rule does
 * not come back (CSS Variables 1 3). */
static void test_var_of_the_wrong_type_unsets(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(":root{--n:none}p{background-color:#010203}p{background-color:var(--n)}", 0, &sh), CSS_OK);
    css_style cs = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(cs.background, CC_COLOR_TRANSPARENT);
    css_free(sh);
}

/* A prefixed name Firefox does not take is another browser's fingerprint, not a feature. */
static void test_supports_is_not_another_browser(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "@supports (-webkit-overflow-scrolling:touch){p{color:#010203}}"
        "@supports (-webkit-touch-callout:none){p{color:#010204}}"
        "@supports (-ms-overflow-style:none){p{color:#010205}}"
        "@supports (-webkit-appearance:none){p{padding-top:5px}}", 0, &sh), CSS_OK);
    css_style cs = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(cs.color, -1);
    assert_int_equal(cs.pad_top, 5);
    css_free(sh);
}

static void test_supports_collects_custom_props(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "@supports (display:flex){:root{--c:#445566;}} p{color:var(--c);}", 0, &sh),
        CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, 0x445566);
    css_free(sh);
}

static void test_layer_block_applies(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "@layer brand{.x{color:#112233;} :root{--g:7px;}} p{padding-top:var(--g);}",
        0, &sh), CSS_OK);
    const char *cl[] = { "x" };
    assert_int_equal(css_resolve(sh, "div", NULL, cl, 1, NULL, 0).color, 0x112233);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).pad_top, 7);
    css_free(sh);
}

static void test_unlayered_beats_layer_despite_specificity(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "@layer base{div.x{color:#aa0000;}} div{color:#00bb00;}", 0, &sh), CSS_OK);
    const char *cl[] = { "x" };
    assert_int_equal(css_resolve(sh, "div", NULL, cl, 1, NULL, 0).color, 0x00bb00);
    css_free(sh);
}

static void test_layer_order_statement(void **state) {
    (void)state;
    /* `@layer a, b;` fixes the order: b beats a even though a's block comes later
     * and is more specific. */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "@layer a, b; @layer b{div{color:#0000cc;}} @layer a{div.x{color:#cc0000;}}",
        0, &sh), CSS_OK);
    const char *cl[] = { "x" };
    assert_int_equal(css_resolve(sh, "div", NULL, cl, 1, NULL, 0).color, 0x0000cc);
    css_free(sh);
}

static void test_layer_important_reverses(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "@layer a{div{color:#0000aa !important;}} div{color:#00aa00 !important;}",
        0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "div", NULL, NULL, 0, NULL, 0).color, 0x0000aa);
    css_free(sh);
}

/* An extension's insertCSS({origin:'USER'}) (spec/js_adopt.md 6): a user-origin !important beats
 * every author !important, inline included; a user-origin normal declaration loses to every
 * author one. Only the composer can spell the wrapper: css_defang_origin breaks it in page text. */
static void test_user_origin(void **state) {
    (void)state;
    static const char T[] =
        "#i{color:#00aa00 !important;display:block !important} @layer z{div{color:#0000aa !important}}"
        " p{color:#654321}"
        " @" CSS_USER_ORIGIN_AT "{div{color:#aa0000 !important;display:none !important} p{color:#123456} span{color:#333333}}";
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(T, sizeof T - 1, &sh), CSS_OK);
    static const char INL[] = "color:#777777 !important";
    css_style st = css_resolve(sh, "div", "i", NULL, 0, INL, sizeof INL - 1);
    assert_int_equal(st.color, 0xaa0000);
    assert_int_equal(st.display, CSS_DISP_NONE);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, 0x654321);
    assert_int_equal(css_resolve(sh, "span", NULL, NULL, 0, NULL, 0).color, 0x333333);
    css_free(sh);

    /* the page's own text cannot claim the origin once defanged */
    char forged[] = "#i{color:#00aa00 !important} @" CSS_USER_ORIGIN_AT "{div{color:#aa0000 !important}}";
    assert_true(css_defang_origin(forged, sizeof forged - 1) > 0);
    assert_null(strstr(forged, CSS_USER_ORIGIN_AT));
    assert_int_equal(css_parse(forged, sizeof forged - 1, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "div", "i", NULL, 0, NULL, 0).color, 0x00aa00);
    css_free(sh);
    /* nested inside another block it is not an origin either */
    static const char N[] = "#i{color:#00aa00 !important} @media screen{@" CSS_USER_ORIGIN_AT "{div{color:#aa0000 !important}}}";
    assert_int_equal(css_parse(N, sizeof N - 1, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "div", "i", NULL, 0, NULL, 0).color, 0x00aa00);
    css_free(sh);
}

static void test_layer_inline_still_wins(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("#i.x.y div{color:#111111;}", 0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "div", NULL, NULL, 0, "color:#222222", 0).color,
                     0x222222);
    css_free(sh);
}

static void test_container_block_still_skipped(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("@container (width>=10px){p{color:#123456;}}", 0, &sh),
                     CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, -1);
    css_free(sh);
}

static void test_keyframes_content_does_not_crash(void **state) {
    (void)state;
    /* A keyframe block has no content-string pool; `content` inside one used to
     * dereference its NULL counter (SIGSEGV on hostile CSS). */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "@keyframes a{from{content:'x';opacity:0}to{content:'y';opacity:1}}"
        "p{animation-name:a}", 0, &sh), CSS_OK);
    css_free(sh);
}

/* --- selector identifiers: escapes + long names (2026-09-29) ---
 * Tailwind writes `.md\:flex`; CSS Modules write 70-byte hashed class names. Both
 * were silently lost: the escape ended the selector, the long name was truncated. */

static int color_for_class(const char *css, const char *cls) {
    css_sheet *sh = NULL;
    if (css_parse(css, 0, &sh) != CSS_OK) return -2;
    const char *cl[] = { cls };
    int c = css_resolve(sh, "div", NULL, cl, 1, NULL, 0).color;
    css_free(sh);
    return c;
}

static void test_selector_escaped_colon_and_slash(void **state) {
    (void)state;
    assert_int_equal(color_for_class(".md\\:flex{color:#010101;}", "md:flex"), 0x010101);
    assert_int_equal(color_for_class(".w-1\\/2{color:#020202;}", "w-1/2"), 0x020202);
    assert_int_equal(color_for_class(".hover\\:x:hover{color:#030303;}", "hover:x"), -1);
    assert_int_equal(color_for_class(".\\!p-0{color:#040404;}", "!p-0"), 0x040404);
}

static void test_selector_hex_escape(void **state) {
    (void)state;
    /* `\31 ` is U+0031 '1'; the single blank after a hex escape belongs to it. */
    assert_int_equal(color_for_class(".\\31 0{color:#050505;}", "10"), 0x050505);
    assert_int_equal(color_for_class(".\\32xl\\:p-4{color:#060606;}", "2xl:p-4"), 0x060606);
}

static void test_selector_escaped_comma_and_parens(void **state) {
    (void)state;
    const char *css = ".a\\,b,.c{color:#070707;} .\\[mask\\:f\\(x\\)\\]{color:#080808;}";
    assert_int_equal(color_for_class(css, "a,b"), 0x070707);
    assert_int_equal(color_for_class(css, "c"), 0x070707);
    assert_int_equal(color_for_class(css, "b"), -1);
    assert_int_equal(color_for_class(css, "[mask:f(x)]"), 0x080808);
}

static void test_selector_escape_inside_not(void **state) {
    (void)state;
    const char *css = "div:not(.md\\:hidden){color:#090909;}";
    assert_int_equal(color_for_class(css, "md:hidden"), -1);
    assert_int_equal(color_for_class(css, "other"), 0x090909);
}

static void test_selector_long_class_exact(void **state) {
    (void)state;
    const char *css =
        ".Primer_Brand__LogoSuite-module__LogoSuite__logobar-marqueeGroup___bUhyS"
        "{color:#0a0a0a;}";
    assert_int_equal(color_for_class(css,
        "Primer_Brand__LogoSuite-module__LogoSuite__logobar-marqueeGroup___bUhyS"),
        0x0a0a0a);
    /* Same 63-byte prefix, different tail: must NOT match (the old truncation
     * would have compared only the prefix). */
    assert_int_equal(color_for_class(css,
        "Primer_Brand__LogoSuite-module__LogoSuite__logobar-marqueeGroup___XXXXX"), -1);
    assert_int_equal(color_for_class(css, "Primer_Brand__LogoSuite-module__LogoSuite__logobar-marqueeGr"), -1);
}

static void test_decl_split_ignores_semicolon_in_url_and_string(void **state) {
    (void)state;
    /* `;` inside url(...) or a quoted string is not a declaration separator
     * (CSS Syntax 5 consumes both as one token). Splitting there turned
     * `url(data:image/svg+xml;utf8,...)` into a bogus property and lost every
     * declaration after it. */
    css_style s = css_parse_inline(
        "background:url(data:image/svg+xml;utf8,<svg></svg>) #0a0b0c;color:#0b0c0d;"
        "content:'a;b';padding-top:3px", 0);
    assert_int_equal(s.background, 0x0a0b0c);
    assert_int_equal(s.color, 0x0b0c0d);
    assert_int_equal(s.pad_top, 3);
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        ":root{--i:url(data:image/svg+xml;charset=utf-8,x);--c:#0e0f10;} p{color:var(--c);}",
        0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, 0x0e0f10);
    css_free(sh);
}

/* --- per-element custom properties (spec/css_vars.md, tanda 34) --- */

static css_element cls_el(const char *tag, const char *const *cl, size_t n,
                          const css_element *parent, const cvr_chain *vars) {
    css_element e = { 0 };
    e.tag = tag;
    e.classes = cl;
    e.nclasses = n;
    e.parent = parent;
    e.child_count = -1;
    e.vars = vars;
    return e;
}


/* `lh` is the element's COMPUTED line-height (CSS Values 4 6.1.1), not its
 * font-size: Brave Search clamps every snippet with `max-height: 2lh` and the
 * last line was cut in half. Own declaration, inherited one, and `normal`. */
static void test_lh_unit_is_the_computed_line_height(void **state) {
    (void)state;
    const char *css = ".a{font-size:20px;line-height:30px;max-height:2lh}"
                      ".b{font-size:14px;line-height:1.5;max-height:3lh}"
                      ".c{max-height:2lh}";
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(css, strlen(css), &sh), CSS_OK);
    const char *a[] = { "a" }, *b[] = { "b" }, *c[] = { "c" };
    css_element ea = cls_el("div", a, 1, NULL, NULL);
    css_element eb = cls_el("div", b, 1, NULL, NULL);
    css_element ec = cls_el("div", c, 1, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &ea, NULL, 0).max_height, 60);
    assert_int_equal(css_resolve_el(sh, &eb, NULL, 0).max_height, 63);   /* 3 x 14 x 1.5 */
    assert_int_equal(css_resolve_el(sh, &ec, NULL, 0).max_height, 44);   /* 2 x normal(16) */
    ec.line_scale = CSS_LINE_ABS_BASE + 250;                          /* inherits 25px */
    assert_int_equal(css_resolve_el(sh, &ec, NULL, 0).max_height, 50);
    css_free(sh);
}

/* CSS Overflow 4: -webkit-box + vertical orient + a line clamp is a BLOCK
 * container, so its inline children share lines; without the clamp it stays the
 * 2009 flexbox (laid out as flex), and `display:flex` never changes. */
static void test_webkit_box_line_clamp_is_block(void **state) {
    (void)state;
    const char *css = ".k{display:-webkit-box;-webkit-box-orient:vertical;-webkit-line-clamp:2;overflow:hidden}"
                      ".n{display:-webkit-box;-webkit-box-orient:vertical}"
                      ".f{display:flex;flex-direction:column;-webkit-line-clamp:2}";
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(css, strlen(css), &sh), CSS_OK);
    const char *k[] = { "k" }, *n[] = { "n" }, *f[] = { "f" };
    css_element ek = cls_el("div", k, 1, NULL, NULL);
    css_element en = cls_el("div", n, 1, NULL, NULL);
    css_element ef = cls_el("div", f, 1, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &ek, NULL, 0).display, CSS_DISP_BLOCK);
    assert_int_equal(css_resolve_el(sh, &en, NULL, 0).display, CSS_DISP_FLEX);
    assert_int_equal(css_resolve_el(sh, &ef, NULL, 0).display, CSS_DISP_FLEX);
    css_free(sh);
}

/* The ::before / ::after GENERATED BOX has a style of its own (CSS 2.1 12.1):
 * resolving the pseudo applies every declaration of the rules whose subject
 * carries it -- and only those. The element itself still sees only `content`
 * cross over (the leak guard stays). YouTube's thumbnail skeleton is
 * `.rich-thumbnail:before{content:"";display:block;padding-top:56.25%}`. */

/* `font: inherit` on a heading is the parent's size, not the user-agent 2em; `initial` is medium
 * and stops an inherited value; `revert` leaves the user-agent rule. */
static void test_font_wide_keywords_have_a_value(void **state) {
    (void)state;
    css_style a = css_parse_inline("font:inherit", 0);
    assert_int_equal(a.font_scale, 100 * CSS_FONT_PCT);
    assert_int_equal(a.font_abs, 0);
    assert_int_equal(a.bold, -1);
    a = css_parse_inline("font-size:initial;line-height:initial;font-weight:initial", 0);
    assert_int_equal(a.font_scale, 100 * CSS_FONT_PCT);
    assert_int_equal(a.font_abs, 1);
    assert_int_equal(a.line_scale, CSS_LINE_NORMAL);
    assert_int_equal(a.bold, 0);
    assert_int_equal(css_parse_inline("font-size:revert", 0).font_scale, 0);
    assert_int_equal(css_parse_inline("font-size:unset", 0).font_scale, 100 * CSS_FONT_PCT);
}

/* `a{text-decoration:inherit}` (every CSS reset, Tailwind preflight) takes the
 * parent's decoration -- `none` on any page that does not underline the parent --
 * and `initial`/`unset` are `none`. Leaving the slot unset let the link's default
 * underline back in under every link on huggingface.co. */
static void test_text_decoration_wide_keyword_is_none(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("text-decoration:inherit", 0).text_decoration, 0);
    assert_int_equal(css_parse_inline("text-decoration:initial", 0).text_decoration, 0);
    assert_int_equal(css_parse_inline("text-decoration:unset", 0).text_decoration, 0);
    assert_int_equal(css_parse_inline("color:red", 0).text_decoration, -1);
}


/* A gradient stop keeps its alpha (CSS Images 3 3.4): the transparency rides the
 * stop colour's bits 24..30 (0 = opaque, 127 = transparent), so every opaque stop
 * is byte-for-byte what it was. A veil like github's
 * `linear-gradient(#fff0,#ffffff1a 62%)` painted as opaque white before. */
static void test_gradient_stop_alpha(void **state) {
    (void)state;
    css_style s = css_parse_inline("background:linear-gradient(#fff0,#ffffff1a)", 0);
    assert_int_equal(s.bg_grad_n, 2);
    assert_int_equal((s.bg_grad_c[0] >> 24) & 0x7f, 127);
    assert_int_equal((s.bg_grad_c[1] >> 24) & 0x7f, 114);
    assert_int_equal(s.bg_grad_c[1] & 0xffffff, 0xffffff);
    css_style o = css_parse_inline("background:linear-gradient(red,rgba(0,0,255,.5))", 0);
    assert_int_equal(o.bg_grad_c[0], 0xff0000);
    assert_int_equal((o.bg_grad_c[1] >> 24) & 0x7f, 64);
    assert_int_equal(o.bg_grad_c[1] & 0xffffff, 0x0000ff);
    css_style t2 = css_parse_inline("background:linear-gradient(transparent,#000)", 0);
    assert_int_equal((t2.bg_grad_c[0] >> 24) & 0x7f, 127);
}

static void test_pseudo_element_style(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        ".t{color:#010101}"
        ".t::before{content:\"\";display:block;padding-top:56.25%;"
        "background:#123456;width:50px}"
        ".t:after{content:\"x\";position:absolute;top:0}", 0, &sh), CSS_OK);
    const char *cl[] = { "t" };
    css_element e = cls_el("div", cl, 1, NULL, NULL);
    css_style b = css_resolve_pseudo(sh, &e, CSS_PSEUDO_BEFORE);
    assert_int_equal(b.display, CSS_DISP_BLOCK);
    assert_int_equal(b.pct[CSS_PCT_PAD_TOP], 563);   /* 562.5 per-mille, rounded */
    assert_int_equal(b.background, 0x123456);
    assert_int_equal(b.width, 50);
    assert_int_equal(b.color, -1);            /* the element's rule is not the pseudo's */
    css_style a = css_resolve_pseudo(sh, &e, CSS_PSEUDO_AFTER);
    assert_int_equal(a.position, CSS_POS_ABSOLUTE);
    assert_int_equal(a.background, -1);
    /* content:"" GENERATES a box (empty string), content:none does not. */
    assert_int_equal(b.content_on, 1);
    assert_int_equal(a.content_on, 1);
    css_style el = css_resolve_el(sh, &e, NULL, 0);
    assert_int_equal(el.content_before_on, 1);
    assert_int_equal(el.content_after_on, 1);
    assert_int_equal(el.background, -1);      /* no leak into the element */
    assert_int_equal(el.display, CSS_DISP_UNSET);
    assert_int_equal(el.color, 0x010101);
    css_free(sh);
    assert_int_equal(css_parse(".n::before{content:\"\"}.n::before{content:none}", 0, &sh),
                     CSS_OK);
    const char *cn[] = { "n" };
    css_element en = cls_el("div", cn, 1, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &en, NULL, 0).content_before_on, 0);
    css_free(sh);
}

static void test_component_var_same_element(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        ".btn{--bg:#112233;background:var(--bg);color:var(--fg,#445566)}", 0, &sh), CSS_OK);
    const char *cl[] = { "btn" };
    css_element e = cls_el("button", cl, 1, NULL, NULL);
    css_style s = css_resolve_el(sh, &e, NULL, 0);
    assert_int_equal(s.background, 0x112233);
    assert_int_equal(s.color, 0x445566);
    css_free(sh);
}

static void test_component_var_inherited_by_child(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        ":root{--c:#111111;} .card{--c:#abcdef;} p{color:var(--c);}", 0, &sh), CSS_OK);
    const char *cl[] = { "card" };
    css_element card = cls_el("div", cl, 1, NULL, NULL);
    cvr_table own = { 0 };
    (void)css_resolve_el_ex(sh, &card, NULL, 0, &own);
    assert_string_equal(cvr_get(&own, "--c", 3), "#abcdef");
    cvr_chain node = { &own, NULL };
    css_element p = cls_el("p", NULL, 0, &card, &node);
    assert_int_equal(css_resolve_el(sh, &p, NULL, 0).color, 0xabcdef);
    /* Outside the card: the :root value. */
    css_element q = cls_el("p", NULL, 0, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &q, NULL, 0).color, 0x111111);
    cvr_free(&own);
    css_free(sh);
}

static void test_component_var_cascade_order(void **state) {
    (void)state;
    /* Custom properties cascade like any property: specificity beats order, and
     * !important beats specificity. */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "div.a{--c:#000002;} .a{--c:#000001;} .a{color:var(--c);}"
        ".b{--d:#000004 !important;} div.b{--d:#000003;} .b{background:var(--d);}",
        0, &sh), CSS_OK);
    const char *cl[] = { "a", "b" };
    css_element e = cls_el("div", cl, 2, NULL, NULL);
    css_style s = css_resolve_el(sh, &e, NULL, 0);
    assert_int_equal(s.color, 0x000002);
    assert_int_equal(s.background, 0x000004);
    css_free(sh);
}

static void test_component_var_inline_overrides(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".x{--c:#010101;color:var(--c);}", 0, &sh), CSS_OK);
    const char *cl[] = { "x" };
    css_element e = cls_el("div", cl, 1, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &e, "--c:#020202", 0).color, 0x020202);
    css_free(sh);
}

static void test_property_initial_value(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "@property --tw-c{syntax:'<color>';inherits:false;initial-value:#0a0b0c}"
        "p{color:var(--tw-c);} .o{--tw-c:#0d0e0f;}", 0, &sh), CSS_OK);
    css_element p = cls_el("p", NULL, 0, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &p, NULL, 0).color, 0x0a0b0c);
    const char *cl[] = { "o" };
    css_element o = cls_el("p", cl, 1, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &o, NULL, 0).color, 0x0d0e0f);
    css_free(sh);
}

static void test_custom_prop_var_unbalanced_paren_drops(void **state) {
    (void)state;
    /* An unclosed function consumes to the end of the block (CSS Syntax 3
     * section 5.4.4): the ';' inside it is not a separator, so the would-be
     * `background` is part of the invalid `color` value -- Firefox drops both. */
    css_style s = css_parse_inline("color: var(--a; background:#00ff00", 0);
    assert_int_equal(s.color, CC_COLOR_CURRENT);
    assert_int_equal(s.background, -1);
    s = css_parse_inline("background:#00ff00; color: var(--a", 0);
    assert_int_equal(s.color, CC_COLOR_CURRENT);
    assert_int_equal(s.background, 0x00ff00);
}

static void test_custom_prop_var_never_phones_home(void **state) {
    (void)state;
    /* A custom property whose value contains url() — colour IS honoured,
     * the URL is never fetched. */
    css_style s = css_parse_inline(
        "--evil: url(http://evil/x.png) #112233; background: var(--evil)", 0);
    assert_int_equal(s.background, 0x112233);
    /* A var() resolved to bare url() with no colour still yields -1. */
    s = css_parse_inline("--bg: url(http://evil/x.png); background: var(--bg)", 0);
    assert_int_equal(s.background, -1);
}

/* --- <style> block parsing + selectors --- */

static void test_sheet_type_selector(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("p { color: #010203; }", 0, &sh), CSS_OK);
    css_style s = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(s.color, 0x010203);
    /* a different tag does not match. */
    assert_int_equal(css_resolve(sh, "div", NULL, NULL, 0, NULL, 0).color, -1);
    css_free(sh);
}

static void test_sheet_class_and_id(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".note{color:#111111} #main{color:#222222}", 0, &sh), CSS_OK);
    const char *cl[] = { "note" };
    assert_int_equal(css_resolve(sh, "div", NULL, cl, 1, NULL, 0).color, 0x111111);
    assert_int_equal(css_resolve(sh, "div", "main", NULL, 0, NULL, 0).color, 0x222222);
    css_free(sh);
}

static void test_sheet_universal_and_group(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("* { text-align:center }\n h1, h2 { color:#0000ff }", 0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "span", NULL, NULL, 0, NULL, 0).text_align, CSS_ALIGN_CENTER);
    assert_int_equal(css_resolve(sh, "h2", NULL, NULL, 0, NULL, 0).color, 0x0000ff);
    assert_int_equal(css_resolve(sh, "h3", NULL, NULL, 0, NULL, 0).color, -1);
    css_free(sh);
}

static void test_sheet_compound_selector(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("a.button { color:#0a0b0c }", 0, &sh), CSS_OK);
    const char *btn[] = { "button" };
    const char *other[] = { "link" };
    assert_int_equal(css_resolve(sh, "a", NULL, btn, 1, NULL, 0).color, 0x0a0b0c);
    assert_int_equal(css_resolve(sh, "a", NULL, other, 1, NULL, 0).color, -1);  /* class mismatch */
    assert_int_equal(css_resolve(sh, "p", NULL, btn, 1, NULL, 0).color, -1);    /* tag mismatch */
    css_free(sh);
}

/* Builds one css_element node aliasing the given fields (test-local helper). */
static css_element el_node(const char *tag, const char *id,
                           const char *const *classes, size_t nc,
                           const css_element *parent) {
    /* Zero-init first: a field this helper forgets would otherwise be read as stack
     * garbage by the matcher, making the test's verdict depend on the build. That
     * really happened to `state` and `dom_node` (:has() dereferences the latter). */
    css_element e = { 0 };
    e.tag = tag; e.id = id; e.classes = classes; e.nclasses = nc;
    e.attrs = NULL; e.nattrs = 0; e.parent = parent;
    e.nth = 0; e.nsib = 0; e.prev = NULL;   /* sibling context unknown by default */
    e.nth_of_type = 0; e.nsib_of_type = 0; e.child_count = -1;
    return e;
}

/* Like el_node but with the sibling context (nth/nsib/prev) populated. */
static css_element el_sib_node(const char *tag, int nth, int nsib,
                               const css_element *prev, const css_element *parent) {
    css_element e = el_node(tag, NULL, NULL, 0, parent);
    e.nth = nth; e.nsib = nsib; e.prev = prev;
    e.nth_of_type = 0; e.nsib_of_type = 0; e.child_count = -1;
    return e;
}

/* R2: like el_sib_node but also sets the of-type sibling context. */
static css_element el_type_node(const char *tag, int nth, int nsib,
                                int nth_of_type, int nsib_of_type,
                                int child_count,
                                const css_element *prev, const css_element *parent) {
    css_element e = el_sib_node(tag, nth, nsib, prev, parent);
    e.nth_of_type = nth_of_type; e.nsib_of_type = nsib_of_type;
    e.child_count = child_count;
    return e;
}

/* Like el_node but also carries an attribute list (for [attr] selectors). */
static css_element el_attr_node(const char *tag, const char *id,
                                const char *const *classes, size_t nc,
                                const css_attr *attrs, size_t na,
                                const css_element *parent) {
    css_element e = el_node(tag, id, classes, nc, parent);
    e.attrs = attrs; e.nattrs = na;
    return e;
}

static void test_text_decoration_cascade(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* A sheet rule sets it; the nearest ancestor that declares it wins (like color),
     * and an inline `none` overrides the sheet underline (explicit removal). */
    assert_int_equal(css_parse("a{text-decoration:underline} .q{text-decoration:line-through}",
                               0, &sh), CSS_OK);
    css_element a = el_node("a", NULL, NULL, 0, NULL);
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).text_decoration, CSS_DECO_UNDERLINE);
    assert_int_equal(css_resolve_el(sh, &a, "text-decoration:none", 0).text_decoration, 0);
    const char *q[] = { "q" };
    css_element span = el_node("span", NULL, q, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &span, NULL, 0).text_decoration, CSS_DECO_LINE_THROUGH);
    /* No declaration anywhere -> unset. */
    css_element p = el_node("p", NULL, NULL, 0, NULL);
    assert_int_equal(css_resolve_el(sh, &p, NULL, 0).text_decoration, -1);
    css_free(sh);
}

static void test_descendant_combinator(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* "div p" now MATCHES a p with a div ancestor (through any depth). */
    assert_int_equal(css_parse("div p { color:#999999 }", 0, &sh), CSS_OK);
    css_element div = el_node("div", NULL, NULL, 0, NULL);
    css_element span = el_node("span", NULL, NULL, 0, &div);
    css_element p = el_node("p", NULL, NULL, 0, &span);   /* p > span > div */
    assert_int_equal(css_resolve_el(sh, &p, NULL, 0).color, 0x999999);
    css_element lone = el_node("p", NULL, NULL, 0, NULL); /* no div ancestor */
    assert_int_equal(css_resolve_el(sh, &lone, NULL, 0).color, -1);
    /* css_resolve (no ancestor context) never matches through a combinator. */
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, -1);
    css_free(sh);
}

static void test_child_combinator(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("div > p { color:#111111 }", 0, &sh), CSS_OK);
    css_element div = el_node("div", NULL, NULL, 0, NULL);
    css_element pc = el_node("p", NULL, NULL, 0, &div);   /* direct child: matches */
    assert_int_equal(css_resolve_el(sh, &pc, NULL, 0).color, 0x111111);
    css_element span = el_node("span", NULL, NULL, 0, &div);
    css_element pg = el_node("p", NULL, NULL, 0, &span);  /* grandchild: child combinator fails */
    assert_int_equal(css_resolve_el(sh, &pg, NULL, 0).color, -1);
    css_free(sh);
}

static void test_combinator_specificity_sum(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* div p (spec 2) beats p (spec 1); #m p (spec 101) beats div p (spec 2). */
    assert_int_equal(css_parse("p{color:#ff0000} div p{color:#00ff00} #m p{color:#0000ff}",
                               0, &sh), CSS_OK);
    css_element div_plain = el_node("div", NULL, NULL, 0, NULL);
    css_element p1 = el_node("p", NULL, NULL, 0, &div_plain);
    assert_int_equal(css_resolve_el(sh, &p1, NULL, 0).color, 0x00ff00); /* div p > p */
    css_element div_m = el_node("div", "m", NULL, 0, NULL);
    css_element p2 = el_node("p", NULL, NULL, 0, &div_m);
    assert_int_equal(css_resolve_el(sh, &p2, NULL, 0).color, 0x0000ff); /* #m p wins */
    css_free(sh);
}

static void test_combinator_class_chain(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".nav .item a { color:#0a0a0a }", 0, &sh), CSS_OK);
    const char *nav[] = { "nav" };
    const char *item[] = { "item" };
    css_element navdiv = el_node("div", NULL, nav, 1, NULL);
    css_element li     = el_node("li", NULL, item, 1, &navdiv);
    css_element a      = el_node("a", NULL, NULL, 0, &li);
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, 0x0a0a0a);
    /* Missing the .nav ancestor -> no match (fail closed). */
    css_element li2 = el_node("li", NULL, item, 1, NULL);
    css_element a2  = el_node("a", NULL, NULL, 0, &li2);
    assert_int_equal(css_resolve_el(sh, &a2, NULL, 0).color, -1);
    css_free(sh);
}

/* --- sibling combinators + pseudo-classes (Hito 23b-9) --- */

static void test_adjacent_sibling_combinator(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("h1 + p { color:#111111 }", 0, &sh), CSS_OK);
    css_element h1 = el_sib_node("h1", 1, 3, NULL, NULL);
    css_element p1 = el_sib_node("p", 2, 3, &h1, NULL);   /* right after the h1 */
    assert_int_equal(css_resolve_el(sh, &p1, NULL, 0).color, 0x111111);
    css_element p2 = el_sib_node("p", 3, 3, &p1, NULL);   /* one further: no match */
    assert_int_equal(css_resolve_el(sh, &p2, NULL, 0).color, -1);
    /* No prev link (unknown sibling context) -> fail closed. */
    css_element lone = el_sib_node("p", 0, 0, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &lone, NULL, 0).color, -1);
    css_free(sh);
}

static void test_general_sibling_combinator(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("h1 ~ p { color:#222222 }", 0, &sh), CSS_OK);
    css_element h1 = el_sib_node("h1", 1, 4, NULL, NULL);
    css_element d  = el_sib_node("div", 2, 4, &h1, NULL);
    css_element p1 = el_sib_node("p", 3, 4, &d, NULL);    /* h1 earlier, not adjacent */
    assert_int_equal(css_resolve_el(sh, &p1, NULL, 0).color, 0x222222);
    /* No h1 anywhere before -> no match. */
    css_element d0 = el_sib_node("div", 1, 2, NULL, NULL);
    css_element p0 = el_sib_node("p", 2, 2, &d0, NULL);
    assert_int_equal(css_resolve_el(sh, &p0, NULL, 0).color, -1);
    css_free(sh);
}

static void test_sibling_mixed_with_child(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* Mixed chain: subject p, adjacent p before it, div parent required. */
    assert_int_equal(css_parse("div > p + p { color:#333333 }", 0, &sh), CSS_OK);
    css_element div = el_node("div", NULL, NULL, 0, NULL);
    css_element pa = el_sib_node("p", 1, 2, NULL, &div);
    css_element pb = el_sib_node("p", 2, 2, &pa, &div);
    assert_int_equal(css_resolve_el(sh, &pb, NULL, 0).color, 0x333333);
    /* Same siblings under a section parent: the child combinator fails. */
    css_element sec = el_node("section", NULL, NULL, 0, NULL);
    css_element qa = el_sib_node("p", 1, 2, NULL, &sec);
    css_element qb = el_sib_node("p", 2, 2, &qa, &sec);
    assert_int_equal(css_resolve_el(sh, &qb, NULL, 0).color, -1);
    css_free(sh);
}

static void test_pseudo_link(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("a:link{text-decoration:none} :any-link{color:#010203}",
                               0, &sh), CSS_OK);
    /* Zero Knowledge: no history, every link is unvisited -> :link matches a[href]. */
    css_attr href[] = { { "href", "https://example.com/" } };
    css_element a = el_attr_node("a", NULL, NULL, 0, href, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).text_decoration, 0);
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, 0x010203);
    /* An <a> without href is not a link; a <span> with href is not either. */
    css_element bare = el_node("a", NULL, NULL, 0, NULL);
    assert_int_equal(css_resolve_el(sh, &bare, NULL, 0).text_decoration, -1);
    css_element span = el_attr_node("span", NULL, NULL, 0, href, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &span, NULL, 0).color, -1);
    css_free(sh);
}

static void test_pseudo_never_match_keeps_group(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* :visited never matches (no history by design). The dynamic pseudos match
     * only when the corresponding CSEL_STATE_* bit is set on the element, so a
     * freshly loaded page -- pointer nowhere, nothing focused -- matches none
     * of them and paints the way the author wrote the resting state. The
     * selectors still PARSE either way, so the comma group and the rest of the
     * sheet survive. */
    assert_int_equal(css_parse("a:visited, b{color:#040404} a:hover{color:#050505} "
                                "a:focus{color:#060606} a:active{color:#070707}",
                                0, &sh), CSS_OK);
    css_attr href[] = { { "href", "/x" } };
    css_element a = el_attr_node("a", NULL, NULL, 0, href, 1, NULL);

    /* state == 0: none of the three dynamic rules applies. */
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, -1);

    /* Each bit selects exactly its own pseudo -- they are not interchangeable. */
    a.state = CSEL_STATE_HOVER;
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, 0x050505);
    a.state = CSEL_STATE_FOCUS;
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, 0x060606);
    a.state = CSEL_STATE_ACTIVE;
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, 0x070707);

    /* With several states at once the last matching rule wins (all are
     * specificity 0,0,1,0), which is ordinary cascade order, not a tiebreak
     * invented for dynamic pseudos. */
    a.state = CSEL_STATE_HOVER | CSEL_STATE_FOCUS | CSEL_STATE_ACTIVE;
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, 0x070707);

    /* The :visited half of the comma group is dead, but `b` still applies. */
    css_element b = el_node("b", NULL, NULL, 0, NULL);
    assert_int_equal(css_resolve_el(sh, &b, NULL, 0).color, 0x040404);
    css_free(sh);
}

static void test_pseudo_structural(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("li:first-child{color:#0a0000} li:last-child{color:#000a00} "
                               "li:only-child{background:#00000a}", 0, &sh), CSS_OK);
    css_element first = el_sib_node("li", 1, 3, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &first, NULL, 0).color, 0x0a0000);
    css_element last = el_sib_node("li", 3, 3, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &last, NULL, 0).color, 0x000a00);
    css_element only = el_sib_node("li", 1, 1, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &only, NULL, 0).background, 0x00000a);
    /* An only child is first AND last; equal specificity, so the later rule
     * (last-child) wins by document order. */
    assert_int_equal(css_resolve_el(sh, &only, NULL, 0).color, 0x000a00);
    /* Unknown sibling context (nth/nsib = 0) -> fail closed, no match. */
    css_element unk = el_sib_node("li", 0, 0, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &unk, NULL, 0).color, -1);
    css_free(sh);
}

static void test_pseudo_nth_child(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("tr:nth-child(even){background:#0e0e0e} "
                               "tr:nth-child(odd){background:#0d0d0d} "
                               "li:nth-child(3){color:#030303} "
                               "li:nth-child(3n+1){background:#310031} "
                               "li:nth-child(-n+2){color:#0000f2}", 0, &sh), CSS_OK);
    css_element tr2 = el_sib_node("tr", 2, 9, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &tr2, NULL, 0).background, 0x0e0e0e);
    css_element tr7 = el_sib_node("tr", 7, 9, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &tr7, NULL, 0).background, 0x0d0d0d);
    css_element li3 = el_sib_node("li", 3, 9, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &li3, NULL, 0).color, 0x030303);
    css_element li4 = el_sib_node("li", 4, 9, NULL, NULL);   /* 3n+1: 1,4,7 */
    assert_int_equal(css_resolve_el(sh, &li4, NULL, 0).background, 0x310031);
    css_element li1 = el_sib_node("li", 1, 9, NULL, NULL);   /* -n+2: 1,2 */
    assert_int_equal(css_resolve_el(sh, &li1, NULL, 0).color, 0x0000f2);
    css_element li5 = el_sib_node("li", 5, 9, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &li5, NULL, 0).color, -1);
    css_free(sh);
}

static void test_pseudo_nth_last_child(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("li:nth-last-child(2){color:#0c0c0c}", 0, &sh), CSS_OK);
    css_element li = el_sib_node("li", 4, 5, NULL, NULL);   /* 2nd from the end */
    assert_int_equal(css_resolve_el(sh, &li, NULL, 0).color, 0x0c0c0c);
    css_element last = el_sib_node("li", 5, 5, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &last, NULL, 0).color, -1);
    css_free(sh);
}

static void test_pseudo_root_and_form_state(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(":root{background:#0b0b0b} input:checked{color:#0f0f0f} "
                               "input:disabled{color:#1f1f1f} input:enabled{background:#2f2f2f}",
                               0, &sh), CSS_OK);
    css_element html = el_node("html", NULL, NULL, 0, NULL);
    assert_int_equal(css_resolve_el(sh, &html, NULL, 0).background, 0x0b0b0b);
    css_element div = el_node("div", NULL, NULL, 0, NULL);
    assert_int_equal(css_resolve_el(sh, &div, NULL, 0).background, -1);
    css_attr chk[] = { { "checked", "" } };
    css_element in_chk = el_attr_node("input", NULL, NULL, 0, chk, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &in_chk, NULL, 0).color, 0x0f0f0f);
    assert_int_equal(css_resolve_el(sh, &in_chk, NULL, 0).background, 0x2f2f2f); /* enabled */
    css_attr dis[] = { { "disabled", "" } };
    css_element in_dis = el_attr_node("input", NULL, NULL, 0, dis, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &in_dis, NULL, 0).color, 0x1f1f1f);
    assert_int_equal(css_resolve_el(sh, &in_dis, NULL, 0).background, -1); /* not enabled */
    /* :enabled only applies to form controls. */
    css_element span = el_node("span", NULL, NULL, 0, NULL);
    assert_int_equal(css_resolve_el(sh, &span, NULL, 0).background, -1);
    css_free(sh);
}

static void test_pseudo_unknown_drops_selector(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* Unknown pseudo-classes and pseudo-elements drop the selector.
     * R8: ::before/::after are now parsed and match in CSS cascade. */
    assert_int_equal(css_parse("a:foo, i{color:#080808} p::before{color:#090909} "
                                "p:before{color:#0a0a0a} q:not(.x){color:#0b0b0b} "
                                "s:first-of-type{color:#0c0c0c} p{background:#101010}",
                                0, &sh), CSS_OK);
    css_element i = el_node("i", NULL, NULL, 0, NULL);
    assert_int_equal(css_resolve_el(sh, &i, NULL, 0).color, 0x080808);
    css_element p = el_sib_node("p", 1, 1, NULL, NULL);
    /* ::before is PARSED and MATCHED (the selector is not dropped, which is what this
     * case guards) -- but what it declares styles the generated box, so the <p> keeps
     * its own colour. This assertion used to read `.color == 0x090909`, i.e. it
     * pinned the leak that made Wikipedia's captions 15px wide; see
     * test_pseudo_geometry_does_not_leak_to_element. */
    assert_int_equal(css_resolve_el(sh, &p, NULL, 0).color, -1);
    assert_int_equal(css_resolve_el(sh, &p, NULL, 0).background, 0x101010);
    css_element q = el_node("q", NULL, NULL, 0, NULL);
    assert_int_not_equal(css_resolve_el(sh, &q, NULL, 0).color, -1); /* :not() supported */
    /* :first-of-type needs type-info (the single-colon remark that used to live
     * here is gone: :before/:after are the CSS 2.1 legacy pseudo-elements). */
    css_element s = el_sib_node("s", 1, 1, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &s, NULL, 0).color, -1); /* :first-of-type needs type-info */
    css_free(sh);
}

/* A selector list splits on TOP-LEVEL commas only (Selectors 4 4.1): the commas
 * inside :not(...) belong to its argument. Splitting on every comma turned
 * lobste.rs' `.negative_1 *:not(div, .link, img)` into bare `.link` and `img`
 * rules and dimmed every link on the page. */
static void test_selector_list_splits_top_level_commas_only(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".n *:not(div, .link, img), .n .score{color:#111111} "
                               "[data-x=\"a,b\"]{background:#222222}", 0, &sh), CSS_OK);
    const char *lk[] = { "link" };
    css_element a = el_node("a", NULL, lk, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, -1);
    css_element img = el_node("img", NULL, NULL, 0, NULL);
    assert_int_equal(css_resolve_el(sh, &img, NULL, 0).color, -1);
    const char *nc[] = { "n" };
    css_element li = el_node("li", NULL, nc, 1, NULL);
    css_element span = el_node("span", NULL, NULL, 0, &li);
    assert_int_equal(css_resolve_el(sh, &span, NULL, 0).color, 0x111111);
    css_element a_in = el_node("a", NULL, lk, 1, &li);
    assert_int_equal(css_resolve_el(sh, &a_in, NULL, 0).color, -1);
    const char *sc[] = { "score" };
    css_element score = el_node("div", NULL, sc, 1, &li);
    assert_int_equal(css_resolve_el(sh, &score, NULL, 0).color, 0x111111);
    css_attr at = { "data-x", "a,b" };
    css_element d = el_attr_node("div", NULL, NULL, 0, &at, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &d, NULL, 0).background, 0x222222);
    css_free(sh);
}


/* Simple pseudo-classes inside :not()/:is() (Selectors 4 4.3): the visually-hidden
 * skip link `.show-on-focus:not(:focus){width:1px!important;...}` and every
 * `li:not(:last-child)` separator dropped the whole rule before. */
static void test_not_with_pseudo_class(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".s:not(:focus){color:#111111} "
                               "li:not(:last-child){background:#222222} "
                               "b:is(:hover, .k){color:#333333}", 0, &sh), CSS_OK);
    const char *sc[] = { "s" };
    css_element a = el_node("a", NULL, sc, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, 0x111111);
    a.state = CSEL_STATE_FOCUS;
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, -1);
    css_element li1 = el_node("li", NULL, NULL, 0, NULL);
    li1.nth = 1; li1.nsib = 2;
    assert_int_equal(css_resolve_el(sh, &li1, NULL, 0).background, 0x222222);
    css_element li2 = el_node("li", NULL, NULL, 0, NULL);
    li2.nth = 2; li2.nsib = 2;
    assert_int_equal(css_resolve_el(sh, &li2, NULL, 0).background, -1);
    css_element b = el_node("b", NULL, NULL, 0, NULL);
    assert_int_equal(css_resolve_el(sh, &b, NULL, 0).color, -1);
    b.state = CSEL_STATE_HOVER;
    assert_int_equal(css_resolve_el(sh, &b, NULL, 0).color, 0x333333);
    css_free(sh);
}

/* :not() is not forgiving (Selectors 4 4.3): an argument this engine cannot read
 * invalidates the WHOLE selector, because dropping just that argument would
 * exclude less than the author asked for. :is() is forgiving (4.2): the unreadable
 * argument is skipped and the rest still matches. */
static void test_not_unreadable_argument_fails_closed(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("p:not(.x + y){color:#111111} "
                               "q:not(.a.b){color:#333333} r:not(.a + b){color:#333333} "
                               "s:is(.x > y, .ok){color:#222222}", 0, &sh), CSS_OK);
    css_element p = el_node("p", NULL, NULL, 0, NULL);
    assert_int_equal(css_resolve_el(sh, &p, NULL, 0).color, -1);
    const char *b[] = { "b" };
    css_element q = el_node("q", NULL, b, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &q, NULL, 0).color, 0x333333);   /* .b alone is not .a.b */
    css_element r = el_node("r", NULL, b, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &r, NULL, 0).color, -1);
    const char *ok[] = { "ok" };
    css_element s = el_node("s", NULL, ok, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &s, NULL, 0).color, 0x222222);
    css_free(sh);
}

/* A complex argument of :not() (Selectors 4 4.3), and of :is() past the first compound, read
 * against the ancestors. YouTube's player styles its clock and its play button with
 * `.x:not(.ytp-miniplayer-ui *)`: the whole rule was dropped. */
static void test_not_complex_argument(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".t:not(.mini *){color:#111111}"
                               ".c:not(.box > *){color:#222222}"
                               ".s .d:is(.a .b .d){color:#333333}"
                               ".t.v{color:#444444} .t:not(#no *){color:#555555}", 0, &sh), CSS_OK);
    const char *t[] = { "t" }, *c[] = { "c" }, *mini[] = { "mini" }, *box[] = { "box" };
    const char *sa[] = { "s", "a" }, *b[] = { "b" }, *d[] = { "d" }, *tv[] = { "t", "v" };
    css_element mi = el_node("div", NULL, mini, 1, NULL), p = el_node("p", NULL, NULL, 0, &mi);
    css_element out = el_node("b", NULL, t, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &out, NULL, 0).color, 0x555555);
    css_element root = el_node("div", "no", NULL, 0, NULL);
    css_element plain = el_node("b", NULL, t, 1, &root);
    assert_int_equal(css_resolve_el(sh, &plain, NULL, 0).color, 0x111111);
    css_element mini2 = el_node("div", NULL, mini, 1, &root);
    css_element in = el_node("b", NULL, t, 1, &mini2);
    assert_int_equal(css_resolve_el(sh, &in, NULL, 0).color, -1);
    css_element heavy = el_node("b", NULL, tv, 2, NULL);      /* 110 beats 20 */
    assert_int_equal(css_resolve_el(sh, &heavy, NULL, 0).color, 0x555555);
    css_element bx = el_node("div", NULL, box, 1, &p);
    css_element kid = el_node("b", NULL, c, 1, &bx);
    assert_int_equal(css_resolve_el(sh, &kid, NULL, 0).color, -1);
    css_element mid = el_node("i", NULL, NULL, 0, &bx), grand = el_node("b", NULL, c, 1, &mid);
    assert_int_equal(css_resolve_el(sh, &grand, NULL, 0).color, 0x222222);
    css_element esa = el_node("div", NULL, sa, 2, NULL), eb = el_node("p", NULL, b, 1, &esa);
    css_element ed = el_node("i", NULL, d, 1, &eb), ed2 = el_node("i", NULL, d, 1, &esa);
    assert_int_equal(css_resolve_el(sh, &ed, NULL, 0).color, 0x333333);
    assert_int_equal(css_resolve_el(sh, &ed2, NULL, 0).color, -1);
    css_free(sh);
}

/* :is()/:where() whose argument is a COMPLEX selector (Selectors 4 4.2/4.4), in the first
 * compound: Tailwind v4 emits every `*:`, `**:`, `group-*`, `peer-*` and `dark:` variant in
 * this shape (`:is(.\*\*\:x *).line`, `.y:where(.dark *)`). The argument was skipped, so
 * none of them ever matched: tailwindcss.com's code sample lost its line blocks. The
 * rewrite keeps the specificity of the original: :is() adds its most specific argument,
 * :where() adds nothing. spec/css_select.md "Argumentos complejos". */
static void test_is_where_complex_argument(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(":is(.w *).line{color:#111111}"
                               ":is(.w > *).k{color:#222222}"
                               ".t:where(.dark *){color:#333333} .t{color:#444444}"
                               ".u:where(.dark, .dark *){color:#555555}"
                               ".gh:is(:where(.group):hover *){color:#666666}"
                               ":is(:is(.a *).ln *):not(.z){color:#777777}"
                               ":is(#i *).m{color:#888888} .m.n{color:#999999}"
                               "b:is(.w i){color:#121212}", 0, &sh), CSS_OK);
    const char *w[] = { "w" }, *line[] = { "line" }, *k[] = { "k" }, *dark[] = { "dark" };
    const char *t[] = { "t" }, *u[] = { "u" }, *grp[] = { "group" }, *gh[] = { "gh" };
    const char *a[] = { "a" }, *ln[] = { "ln" }, *mn[] = { "m", "n" };
    css_element root = el_node("div", NULL, w, 1, NULL);
    css_element mid = el_node("p", NULL, NULL, 0, &root);
    css_element l1 = el_node("span", NULL, line, 1, &mid);
    assert_int_equal(css_resolve_el(sh, &l1, NULL, 0).color, 0x111111);
    css_element lone = el_node("span", NULL, line, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &lone, NULL, 0).color, -1);
    css_element kc = el_node("span", NULL, k, 1, &root);          /* child of .w */
    assert_int_equal(css_resolve_el(sh, &kc, NULL, 0).color, 0x222222);
    css_element kg = el_node("span", NULL, k, 1, &mid);           /* grandchild: no */
    assert_int_equal(css_resolve_el(sh, &kg, NULL, 0).color, -1);
    css_element dk = el_node("html", NULL, dark, 1, NULL);
    css_element te = el_node("p", NULL, t, 1, &dk);
    assert_int_equal(css_resolve_el(sh, &te, NULL, 0).color, 0x444444);  /* :where adds 0 */
    css_element ue = el_node("p", NULL, u, 1, &dk);
    assert_int_equal(css_resolve_el(sh, &ue, NULL, 0).color, 0x555555);
    css_element g = el_node("a", NULL, grp, 1, NULL);
    css_element ge = el_node("span", NULL, gh, 1, &g);
    assert_int_equal(css_resolve_el(sh, &ge, NULL, 0).color, -1);
    g.state = CSEL_STATE_HOVER;
    assert_int_equal(css_resolve_el(sh, &ge, NULL, 0).color, 0x666666);
    css_element ea = el_node("div", NULL, a, 1, NULL);
    css_element eln = el_node("span", NULL, ln, 1, &ea);
    css_element inner = el_node("i", NULL, NULL, 0, &eln);
    assert_int_equal(css_resolve_el(sh, &inner, NULL, 0).color, 0x777777);
    css_element idr = el_node("div", "i", NULL, 0, NULL);
    css_element m = el_node("p", NULL, mn, 2, &idr);
    assert_int_equal(css_resolve_el(sh, &m, NULL, 0).color, 0x888888);   /* 110 > 20 */
    css_element bw = el_node("b", NULL, NULL, 0, &root);
    assert_int_equal(css_resolve_el(sh, &bw, NULL, 0).color, -1);         /* b is not i */
    css_free(sh);
}

/* A functional pseudo-class inside an argument: Tailwind's reset hides with
 * `[hidden]:where(:not([hidden="until-found"]))`, and the argument was dropped in silence, so the
 * rule matched nothing (Bitwarden's popup showed its empty, hidden field prefix). */
static void test_nested_functional_argument(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("p:where(:not(.x)){color:#111111}"
                               "b:is(:not(.x, .y .z)){color:#222222}"
                               "i:not(:is(.x, .y)){color:#333333}"
                               "u:is(:not(#q)){color:#444444} u.x{color:#555555}"
                               "s:where(:not(#q)){color:#444444} s{color:#555555}"
                               "q:is(:not(:is(:not(.x)))){color:#666666}", 0, &sh), CSS_OK);
    const char *x[] = { "x" }, *y[] = { "y" }, *z[] = { "z" };
    css_element yy = el_node("div", NULL, y, 1, NULL);
#define COL(tag, cls, par) (e = el_node(tag, NULL, cls, (cls) != NULL, par), css_resolve_el(sh, &e, NULL, 0).color)
    css_element e;
    const char **none = NULL;
    assert_int_equal(COL("p", none, NULL), 0x111111);
    assert_int_equal(COL("p", x, NULL), -1);
    assert_int_equal(COL("b", none, NULL), 0x222222);
    assert_int_equal(COL("b", x, NULL), -1);
    assert_int_equal(COL("b", z, NULL), 0x222222);
    assert_int_equal(COL("b", z, &yy), -1);
    assert_int_equal(COL("i", z, NULL), 0x333333);
    assert_int_equal(COL("i", y, NULL), -1);
    assert_int_equal(COL("u", x, NULL), 0x444444);      /* 101 > 11 */
    assert_int_equal(COL("s", none, NULL), 0x555555);   /* :where() adds nothing */
    assert_int_equal(COL("q", x, NULL), -1);            /* two levels: never a wrong match */
    assert_int_equal(COL("q", none, NULL), -1);
#undef COL
    css_free(sh);
}

static void test_pseudo_content_before_after_separate(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("div::before{content:\"BEFORE\"}"
                                "div::after{content:\"AFTER\"}", 0, &sh), CSS_OK);
    css_element el = el_node("div", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_string_equal(out.content_before_str, "BEFORE");
    assert_string_equal(out.content_after_str, "AFTER");
    css_free(sh);
}

/* CSS Syntax 4.3.7: a hex escape is 1-6 digits plus one optional terminator
 * space. U+E8F0 in UTF-8 is EE A3 B0. */
static void test_pseudo_content_decodes_hex_escape(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("div::before{content:\"\\e8f0\"}", 0, &sh), CSS_OK);
    css_element el = el_node("div", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_memory_equal(out.content_before_str, "\xee\xa3\xb0", 3);
    assert_int_equal(out.content_before_str[3], 0);
    css_free(sh);
}

/* Six digits eat exactly one following space as the terminator. */
static void test_pseudo_content_escape_eats_terminator_space(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("div::before{content:\"A\\000026B\"}", 0, &sh), CSS_OK);
    css_element el = el_node("div", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_string_equal(out.content_before_str, "A&B");
    css_free(sh);
}

/* A backslash before an ordinary char yields that char. */
static void test_pseudo_content_decodes_escaped_char(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("div::before{content:\"a\\\"b\"}", 0, &sh), CSS_OK);
    css_element el = el_node("div", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_string_equal(out.content_before_str, "a\"b");
    css_free(sh);
}

/* CSS Content 3 1.2: a list of strings is one string, and what follows `/` is the alternative
 * text -- never painted. A value broken over lines is the same value (CSS Syntax 3 4.2). */
static void test_content_list_alt_and_line_breaks(void **state) {
    (void)state;
    static const struct { const char *css, *want; } k[] = {
        { "div::before{content:\" >>\"/\"next\"}", " >>" },
        { "div::before{content:'a' \"b\" / 'c'}", "ab" },
        { "div::before{content:'a/b'}", "a/b" },
        { "div::before{content:'/* x */'}", "/* x */" },
        { "div::before{content:'a\\'/b'}", "a'/b" },
        { "div::before{content:'a' / }", "a" },
        { "div::before{content:'a' b}", "" },
        { "div::before{content:'a}", "" },
    };
    for (size_t i = 0; i < sizeof k / sizeof k[0]; ++i) {
        css_sheet *sh = NULL;
        assert_int_equal(css_parse(k[i].css, 0, &sh), CSS_OK);
        css_element el = el_node("div", NULL, NULL, 0, NULL);
        css_style out = css_resolve_el(sh, &el, NULL, 0);
        assert_string_equal(out.content_before_str, k[i].want);
        css_free(sh);
    }
    css_style m = css_parse_inline("margin-left:calc(\n\t\t10px +  /* a */\n\t\t18px\n)", 0);
    assert_int_equal(m.margin_left, 28);
}

/* CSS 2.1 section 5.12.3: single-colon :before/:after are the legacy spelling
 * of the pseudo-elements and cascade exactly like the double-colon form. */
static void test_pseudo_single_colon_before_matches(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("div:before{content:\"LEGACY\"}", 0, &sh), CSS_OK);
    css_element el = el_node("div", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_string_equal(out.content_before_str, "LEGACY");
    css_free(sh);
}

/* The content string pool must survive an icon font: hundreds of one-glyph
 * rules precede the one that matches, and past the cap every later rule lost
 * its string in silence (a real page carried 400+). */
static void test_pseudo_content_pool_survives_icon_font(void **state) {
    (void)state;
    char css[8192];
    size_t o = 0;
    for (int i = 0; i < 70; ++i) {
        o += (size_t)snprintf(css + o, sizeof css - o,
                              ".i%d::before{content:\"g%d\"}", i, i);
        assert_true(o + 64 < sizeof css);
    }
    o += (size_t)snprintf(css + o, sizeof css - o,
                          ".tgt::before{content:\"T\"}");
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(css, 0, &sh), CSS_OK);
    static const char *cls[] = { "tgt" };
    css_element el = el_node("span", NULL, cls, 1, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_string_equal(out.content_before_str, "T");
    css_free(sh);
}

/* The string pools grow with the sheet: slashdot's icon font ships ~350
 * `content` rules and the matching one sits past the old fixed 256 slots, so
 * its glyph was dropped in silence (spec/css.md "pools de cadenas"). Same for
 * background url()s. */
static void test_string_pools_grow_past_256(void **state) {
    (void)state;
    size_t cap = 64 * 1024;
    char *css = (char *)malloc(cap);
    assert_non_null(css);
    size_t o = 0;
    for (int i = 0; i < 600; ++i) {
        o += (size_t)snprintf(css + o, cap - o, ".i%d::before{content:\"g%d\"}", i, i);
        assert_true(o + 128 < cap);
    }
    for (int i = 0; i < 300; ++i) {
        o += (size_t)snprintf(css + o, cap - o, ".b%d{background-image:url(b%d.png)}", i, i);
        assert_true(o + 128 < cap);
    }
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(css, o, &sh), CSS_OK);
    static const char *c1[] = { "i599" };
    css_element e1 = el_node("span", NULL, c1, 1, NULL);
    css_style s1 = css_resolve_el(sh, &e1, NULL, 0);
    assert_string_equal(s1.content_before_str, "g599");
    static const char *c2[] = { "b299" };
    css_element e2 = el_node("div", NULL, c2, 1, NULL);
    css_style s2 = css_resolve_el(sh, &e2, NULL, 0);
    assert_non_null(strstr(s2.bg_image_url, "b299.png"));
    css_free(sh);
    free(css);
}

/* `color` keeps its alpha (CSS Color 4 5.1): as transparency in bits 24..30,
 * the encoding backgrounds and gradients already use; opaque stays 0xRRGGBB and
 * `transparent` is fully transparent black. */
static void test_color_keeps_alpha(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("color:red", 0).color, 0xff0000);
    assert_int_equal(css_parse_inline("color:rgba(255,0,0,.4)", 0).color,
                     0xff0000 | (76 << 24));
    assert_int_equal(css_parse_inline("color:rgb(0 0 255 / 59%)", 0).color,
                     0x0000ff | (52 << 24));
    assert_int_equal(css_parse_inline("color:transparent", 0).color, 127 << 24);
    assert_int_equal(css_parse_inline("color:currentColor", 0).color, CC_COLOR_CURRENT);
}

/* justify-self (CSS Box Alignment 6.1) and the justify half of place-self. */
static void test_justify_self_parsed(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("justify-self:center", 0).justify_self, CSS_AK_CENTER);
    assert_int_equal(css_parse_inline("justify-self:end", 0).justify_self, CSS_AK_END);
    assert_int_equal(css_parse_inline("color:red", 0).justify_self, CSS_AK_UNSET);
    css_style ps = css_parse_inline("place-self:start center", 0);
    assert_int_equal(ps.align_self, CSS_AK_START);
    assert_int_equal(ps.justify_self, CSS_AK_CENTER);
    assert_int_equal(css_parse_inline("place-self:end", 0).justify_self, CSS_AK_END);
}

/* Invalid codepoints fail closed to U+FFFD (never NUL, never a bare
 * surrogate, never past U+10FFFF); the 2-byte UTF-8 path is pinned too. */
static void test_pseudo_content_escapes_fail_closed(void **state) {
    (void)state;
    struct { const char *css; const unsigned char *want; size_t n; } cases[] = {
        /* \e9 = U+00E9, 2-byte path (C3 A9). The first space is the hex
         * terminator (consumed, not painted); the second one paints. */
        { "div::before{content:'\\e9  x'}", (const unsigned char *)"\xC3\xA9 x", 4 },
        /* Lone surrogate -> FFFD (EF BF BD). */
        { "div::before{content:'\\d800'}", (const unsigned char *)"\xEF\xBF\xBD", 3 },
        /* Past U+10FFFF -> FFFD. */
        { "div::before{content:'\\110000'}", (const unsigned char *)"\xEF\xBF\xBD", 3 },
        /* NUL -> FFFD, not a truncated string. */
        { "div::before{content:'\\0 '}", (const unsigned char *)"\xEF\xBF\xBD", 3 },
        /* Escapes denote the codepoint itself (CSS Syntax 4.3.7): \85 is
         * U+0085 (C2 85). No byte-encoding remap applies here -- the
         * windows-1252 reinterpretation belongs to byte-stream decoding
         * (browser.c/page_view.c), not to escape consumption. */
        { "div::before{content:'\\85 '}", (const unsigned char *)"\xC2\x85", 2 },
    };
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        css_sheet *sh = NULL;
        assert_int_equal(css_parse(cases[i].css, 0, &sh), CSS_OK);
        css_element el = el_node("div", NULL, NULL, 0, NULL);
        css_style out = css_resolve_el(sh, &el, NULL, 0);
        assert_int_equal(strlen(out.content_before_str), cases[i].n);
        assert_memory_equal(out.content_before_str, cases[i].want, cases[i].n);
        css_free(sh);
    }
}

/* `content: none` is a conforming "no box" value, not a discard: it parses to
 * an explicit empty and beats a lower-priority string. */
static void test_pseudo_content_none_parses_empty(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("div::before{content:\"X\"}"
                               "div::before{content:none}", 0, &sh), CSS_OK);
    css_element el = el_node("div", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_int_equal(out.content_before_str[0], 0);
    assert_int_equal(out.content_str[0], 0);
    css_free(sh);
}

static void test_pseudo_single_colon_before_class_tmp(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".icon:before{content:\"B\"}", 0, &sh), CSS_OK);
    static const char *cls[] = { "icon" };
    css_element el = el_node("span", NULL, cls, 1, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_string_equal(out.content_before_str, "B");
    css_free(sh);
}

/* content: attr(name) resolves the originating element's attribute (CSS 2.1 §12.2).
 * RED until expand_content + apply_decl implement it. */
static void test_pseudo_content_attr_resolves(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("span::before{content:attr(data-browse)}", 0, &sh), CSS_OK);
    static const css_attr at[] = { { "data-browse", "Next" } };
    css_element el = el_attr_node("span", NULL, NULL, 0, at, 1, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_string_equal(out.content_before_str, "Next");
    css_free(sh);
}

static void test_pseudo_content_attr_missing_is_empty(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("span::before{content:attr(data-missing)}", 0, &sh), CSS_OK);
    css_element el = el_node("span", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_int_equal(out.content_before_on, 1);
    assert_int_equal(out.content_before_str[0], 0);
    css_free(sh);
}

static void test_pseudo_content_attr_fallback(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("span::before{content:attr(data-missing, \"FB\")}", 0, &sh), CSS_OK);
    css_element el = el_node("span", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_string_equal(out.content_before_str, "FB");
    css_free(sh);
}

/* add_rule retry rewinds the drop log COMPLETELY (spec/css_drops.md): a rule
 * that parses, fails the headroom slack and reparses must not double-count.
 * The rewind used to restore n/total but not pre-existing bucket counts, so a
 * retried rule over-counted exactly those buckets (wikipedia's
 * transition-property 5->6 with the report total unchanged -- the total IS
 * restored, the rows are not). Layout: 980 filler decls leave room=44; the
 * 40-decl retry rule leaves 4 < 32 and reparses. */
static void test_drops_retry_rewinds_buckets(void **state) {
    (void)state;
    static char css[65536];
    size_t o = 0;
    o += (size_t)snprintf(css + o, sizeof css - o,
                          ".pre{z-index:banana;}");
    /* One decl per filler rule (color:red is always exactly one): 980 decls
     * leave room=44 of the initial 1024 cap, so the 40-decl retry rule below
     * finishes with 4 < 32 slack and deterministically reparses. A multi-decl
     * filler (background:...) would regrow early and defuse the trap. */
    for (int i = 0; i < 980; ++i)
        o += (size_t)snprintf(css + o, sizeof css - o,
                              ".f%d{color:red;}", i);
    assert_true(o + 1024 < sizeof css);
    /* The drop goes FIRST: attempt 1 (room=44) records it before filling the
     * room with margin decls, fails slack and retries; without a full rewind
     * the failed attempt's bump survives and the reparse bumps again. A drop
     * placed last would never be reached by attempt 1 (truncated at room) and
     * the test would pass vacantly. */
    o += (size_t)snprintf(css + o, sizeof css - o,
                          ".retry{z-index:banana;"
                          "margin:1px 2px 3px 4px;margin:1px 2px 3px 4px;"
                          "margin:1px 2px 3px 4px;margin:1px 2px 3px 4px;"
                          "margin:1px 2px 3px 4px;margin:1px 2px 3px 4px;"
                          "margin:1px 2px 3px 4px;margin:1px 2px 3px 4px;"
                          "margin:1px 2px 3px 4px;margin:1px 2px 3px 4px;}");
    assert_true(o < sizeof css);
    css_sheet *sh = NULL;
    css_drop items[8];
    css_drop_log log = { items, 8, 0, 0 };
    assert_int_equal(css_parse_logged(css, 0, NULL, NULL, &sh, &log), CSS_OK);
    /* Exactly two drop events (pre + retry), one bucket, count two -- no stale
     * bump from the failed first attempt. */
    assert_int_equal(log.total, 2);
    assert_int_equal(log.n, 1);
    assert_string_equal(log.items[0].prop, "z-index");
    assert_int_equal(log.items[0].count, 2);
    css_free(sh);
}

static void test_pseudo_content_empty_without_pseudo(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("div{content:\"DIRECT\"}", 0, &sh), CSS_OK);
    css_element el = el_node("div", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_string_equal(out.content_str, "DIRECT");
    assert_int_equal(out.content_before_str[0], 0);
    assert_int_equal(out.content_after_str[0], 0);
    css_free(sh);
}

/* CSS 2.1 §12.1: a ::before/::after rule styles the GENERATED box, never the element
 * it originates from. Only `content` crosses over (it is how the generated text
 * reaches the render pipeline). Wikipedia's
 *   figure[typeof~='mw:File/Thumb'] > figcaption::before{content:'';width:15px;float:right}
 * squeezed the whole caption into a 15px column, 131 one-character lines tall,
 * because every declaration of that rule landed on the <figcaption> itself. */
static void test_pseudo_geometry_does_not_leak_to_element(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("figcaption::before{content:'';width:15px;height:11px;"
                                "float:right;margin-left:3px;background:#ff0000;"
                                "position:absolute;display:block}", 0, &sh), CSS_OK);
    css_element el = el_node("figcaption", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    /* The generated content still reaches the element's style... */
    assert_int_equal(out.content_before_str[0], 0); /* content:'' is empty, not absent */
    /* ...but NOTHING geometric or visual does. */
    assert_int_equal(out.width, CSS_LEN_UNSET);
    assert_int_equal(out.height, CSS_LEN_UNSET);
    assert_int_equal(out.float_side, CSS_FLOAT_UNSET);
    assert_int_equal(out.margin_left, CSS_LEN_UNSET);
    assert_int_equal(out.background, -1);
    assert_int_equal(out.position, CSS_POS_UNSET);
    css_free(sh);
}

/* The same guarantee through a MULTI-COMPOUND selector. The pseudo-element marker is
 * produced by the SUBJECT compound (the rightmost), and the walk up the ancestor
 * chain must not overwrite it -- a compound that carries no pseudo-element reports
 * "none", and letting an ancestor report win erased the marker for every selector
 * longer than one compound. That is the shape real sheets use: Wikipedia's rule is
 * `figure[typeof~='mw:File/Thumb'] > figcaption::before`, two compounds. */
static void test_pseudo_kind_survives_combinators(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "figure[typeof~='mw:File/Thumb'] > figcaption::before{content:'';width:15px;float:right}"
        "section p::after{content:'';width:22px}"
        "main section p span::before{content:'';height:33px}", 0, &sh), CSS_OK);

    static const css_attr fig_attr[] = { { "typeof", "mw:File/Thumb" } };
    css_element fig = el_attr_node("figure", NULL, NULL, 0, fig_attr, 1, NULL);
    css_element cap = el_node("figcaption", NULL, NULL, 0, &fig);
    assert_int_equal(css_resolve_el(sh, &cap, NULL, 0).width, CSS_LEN_UNSET);
    assert_int_equal(css_resolve_el(sh, &cap, NULL, 0).float_side, CSS_FLOAT_UNSET);

    /* Descendant combinator, and a three-deep chain. */
    css_element sect = el_node("section", NULL, NULL, 0, NULL);
    css_element par  = el_node("p", NULL, NULL, 0, &sect);
    assert_int_equal(css_resolve_el(sh, &par, NULL, 0).width, CSS_LEN_UNSET);

    css_element main_el = el_node("main", NULL, NULL, 0, NULL);
    css_element sect2   = el_node("section", NULL, NULL, 0, &main_el);
    css_element par2    = el_node("p", NULL, NULL, 0, &sect2);
    css_element span    = el_node("span", NULL, NULL, 0, &par2);
    assert_int_equal(css_resolve_el(sh, &span, NULL, 0).height, CSS_LEN_UNSET);
    css_free(sh);
}

/* The pseudo rule must not even CLAIM the cascade slot: a later, real rule for the
 * same property still has to win it. Skipping after the slot was taken would have
 * turned a leak into a silent drop. */
static void test_pseudo_does_not_claim_cascade_slot(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("#cap::before{width:15px;color:#ff0000}"
                                "figcaption{width:250px;color:#0000ff}", 0, &sh), CSS_OK);
    css_element el = el_node("figcaption", "cap", NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    /* The id selector outranks the type selector, so a leak would have won here. */
    assert_int_equal(out.width, 250);
    assert_int_equal(out.color, 0x0000ff);
    css_free(sh);
}

static void test_pseudo_specificity(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* a:link (1+10) beats a (1) regardless of document order; li:first-child
     * (1+10) ties with li.big (1+10) so document order decides. */
    assert_int_equal(css_parse("a:link{color:#111111} a{color:#222222} "
                               "li:first-child{color:#333333} li.big{color:#444444}",
                               0, &sh), CSS_OK);
    css_attr href[] = { { "href", "/x" } };
    css_element a = el_attr_node("a", NULL, NULL, 0, href, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, 0x111111);
    const char *big[] = { "big" };
    css_element li = el_node("li", NULL, big, 1, NULL);
    li.nth = 1; li.nsib = 2;
    assert_int_equal(css_resolve_el(sh, &li, NULL, 0).color, 0x444444);
    css_free(sh);
}

static void test_pseudo_with_sibling_combinator(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* The checked+label idiom: input:checked + label. */
    assert_int_equal(css_parse("input:checked + label{color:#123456}", 0, &sh), CSS_OK);
    css_attr chk[] = { { "checked", "" } };
    css_element in_chk = el_attr_node("input", NULL, NULL, 0, chk, 1, NULL);
    in_chk.nth = 1; in_chk.nsib = 2;
    css_element lab = el_sib_node("label", 2, 2, &in_chk, NULL);
    assert_int_equal(css_resolve_el(sh, &lab, NULL, 0).color, 0x123456);
    css_element in_un = el_attr_node("input", NULL, NULL, 0, NULL, 0, NULL);
    in_un.nth = 1; in_un.nsib = 2;
    css_element lab2 = el_sib_node("label", 2, 2, &in_un, NULL);
    assert_int_equal(css_resolve_el(sh, &lab2, NULL, 0).color, -1);
    css_free(sh);
}

static void test_pseudo_nth_malformed_drops(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* Malformed or oversized An+B drops the selector (fail closed); partner rules
     * survive. */
    assert_int_equal(css_parse("li:nth-child(){color:#111111} "
                               "li:nth-child(2x+1){color:#222222} "
                               "li:nth-child(999999999n+1){color:#333333} "
                               "li:nth-child({color:#444444} "
                               "li{background:#101010}", 0, &sh), CSS_OK);
    css_element li = el_sib_node("li", 1, 1, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &li, NULL, 0).color, -1);
    assert_int_equal(css_resolve_el(sh, &li, NULL, 0).background, 0x101010);
    css_free(sh);
}

/* R2: of-type pseudo-classes */

static void test_pseudo_of_type(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("p:first-of-type{color:#f00000} "
                                "p:last-of-type{color:#0f0000} "
                                "p:only-of-type{color:#00f000}", 0, &sh), CSS_OK);
    /* 3 siblings, all <p> — p1 is first but not last */
    css_element pa = el_type_node("p", 1, 3, 1, 3, -1, NULL, NULL);
    css_element pb = el_type_node("p", 2, 3, 2, 3, -1, &pa, NULL);
    css_element pc = el_type_node("p", 3, 3, 3, 3, -1, &pb, NULL);
    assert_int_equal(css_resolve_el(sh, &pa, NULL, 0).color, 0xf00000); /* first-of-type */
    assert_int_equal(css_resolve_el(sh, &pb, NULL, 0).color, -1);        /* neither */
    assert_int_equal(css_resolve_el(sh, &pc, NULL, 0).color, 0x0f0000); /* last-of-type */
    /* Only one <p> */
    css_element lone = el_type_node("p", 1, 1, 1, 1, -1, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &lone, NULL, 0).color, 0x00f000); /* only-of-type */
    css_free(sh);
}

static void test_pseudo_nth_of_type(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("li:nth-of-type(2n){color:#100000} "
                                "span:nth-of-type(2){color:#200000}", 0, &sh), CSS_OK);
    /* 5 <li> siblings, elem is 4th */
    css_element e = el_type_node("li", 4, 5, 4, 5, -1, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &e, NULL, 0).color, 0x100000);  /* 2n → even → 4 matches */
    /* <span>, 2nd of its type */
    css_element s = el_type_node("span", 2, 5, 2, 2, -1, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &s, NULL, 0).color, 0x200000);  /* nth-of-type(2) matches 2 */
    css_element s3 = el_type_node("span", 2, 5, 3, 3, -1, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &s3, NULL, 0).color, -1);        /* 3 != 2 */
    css_free(sh);
}

static void test_pseudo_empty(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("div:empty{color:#111111}", 0, &sh), CSS_OK);
    css_element empty = el_type_node("div", 1, 1, 0, 0, 0, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &empty, NULL, 0).color, 0x111111);
    css_element haskids = el_type_node("div", 1, 1, 0, 0, 3, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &haskids, NULL, 0).color, -1);
    css_element unknown = el_type_node("div", 1, 1, 0, 0, -1, NULL, NULL);
    assert_int_equal(css_resolve_el(sh, &unknown, NULL, 0).color, -1);  /* unknown → fail closed */
    css_free(sh);
}

static void test_has_parses_and_fails_closed(void **state) {
    (void)state;
    /* :has() with a sub-selector: the rule should parse without error.
     * Since this element has no dom_node (NULL), :has() always fails
     * closed (never matches), so the color does NOT apply. */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("div:has(.x){color:#050505}"
                                "span:has(img){color:#060606}", 0, &sh), CSS_OK);
    css_element d1 = el_node("div", NULL, (const char *[]){"class","x"}, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &d1, NULL, 0).color, -1);
    css_free(sh);
}

static void test_pseudo_target(void **state) {
    (void)state;
    /* :target is parsed but only matches when target_id is set by caller.
     * The standard CSS cascade path passes NULL, so it never matches. */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("div:target{color:#999999}", 0, &sh), CSS_OK);
    css_element e = el_node("div", "foo", NULL, 0, NULL);
    assert_int_equal(css_resolve_el(sh, &e, NULL, 0).color, -1);  /* NULL target → no match */
    css_free(sh);
}

static void test_pseudo_lang(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("html:lang(en){color:#333333} "
                                "p:lang(es-mx){color:#444444}", 0, &sh), CSS_OK);
    css_attr lang_en[] = { { "lang", "en" } };
    css_element en = el_attr_node("html", NULL, NULL, 0, lang_en, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &en, NULL, 0).color, 0x333333);
    css_attr lang_en_us[] = { { "lang", "en-US" } };
    css_element en_us = el_attr_node("html", NULL, NULL, 0, lang_en_us, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &en_us, NULL, 0).color, 0x333333); /* en prefix matches */
    css_attr lang_es_mx[] = { { "lang", "es-MX" } };
    css_element es_mx = el_attr_node("p", NULL, NULL, 0, lang_es_mx, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &es_mx, NULL, 0).color, 0x444444);
    /* "fr" does NOT match :lang(en) */
    css_attr lang_fr[] = { { "lang", "fr" } };
    css_element fr = el_attr_node("html", NULL, NULL, 0, lang_fr, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &fr, NULL, 0).color, -1);
    css_free(sh);
}

static void test_resolve_el_inline_only(void **state) {
    (void)state;
    assert_int_equal(css_resolve_el(NULL, NULL, "color:#abcdef", 0).color, 0xabcdef);
}

/* --- attribute selectors (Hito 23b-4) --- */

static void test_attr_presence(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("input[disabled]{color:#101010}", 0, &sh), CSS_OK);
    css_attr with[] = { { "disabled", "" } };
    css_element a = el_attr_node("input", NULL, NULL, 0, with, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, 0x101010);
    /* No such attribute -> no match (fail closed). */
    css_element b = el_attr_node("input", NULL, NULL, 0, NULL, 0, NULL);
    assert_int_equal(css_resolve_el(sh, &b, NULL, 0).color, -1);
    css_free(sh);
}

static void test_attr_equals(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("input[type=text]{color:#202020}"
                               "input[type=\"submit\"]{color:#303030}", 0, &sh), CSS_OK);
    css_attr txt[] = { { "type", "text" } };
    css_element a = el_attr_node("input", NULL, NULL, 0, txt, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, 0x202020);
    css_attr sub[] = { { "type", "submit" } };
    css_element b = el_attr_node("input", NULL, NULL, 0, sub, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &b, NULL, 0).color, 0x303030);
    /* Different value -> no match; default value match is case-sensitive. */
    css_attr up[] = { { "type", "TEXT" } };
    css_element c = el_attr_node("input", NULL, NULL, 0, up, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &c, NULL, 0).color, -1);
    css_free(sh);
}

static void test_attr_operators(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "[class~=btn]{color:#010101}"            /* word in a space list */
        "[lang|=en]{background:#020202}"          /* exact or dash-prefix */
        "a[href^=\"https://\"]{color:#030303}"    /* prefix */
        "a[href$=\".pdf\"]{background:#040404}"    /* suffix */
        "a[href*=\"track\"]{color:#050505}", 0, &sh), CSS_OK);

    css_attr w[] = { { "class", "big btn round" } };
    css_element word = el_attr_node("span", NULL, NULL, 0, w, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &word, NULL, 0).color, 0x010101);
    css_attr w2[] = { { "class", "button" } };  /* "btn" is not a whole word here */
    css_element noword = el_attr_node("span", NULL, NULL, 0, w2, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &noword, NULL, 0).color, -1);

    css_attr l[] = { { "lang", "en-US" } };
    css_element dash = el_attr_node("p", NULL, NULL, 0, l, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &dash, NULL, 0).background, 0x020202);
    css_attr l2[] = { { "lang", "ending" } };   /* "en" prefix but no '-' boundary */
    css_element nope = el_attr_node("p", NULL, NULL, 0, l2, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &nope, NULL, 0).background, -1);

    css_attr h[] = { { "href", "https://x.test/track/a.pdf" } };
    css_element link = el_attr_node("a", NULL, NULL, 0, h, 1, NULL);
    css_style ls = css_resolve_el(sh, &link, NULL, 0);
    assert_int_equal(ls.color, 0x050505);       /* *=track wins last among colors */
    assert_int_equal(ls.background, 0x040404);  /* $=.pdf */
    css_free(sh);
}

static void test_attr_case_insensitive_flag(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* The trailing " i" makes the value match case-insensitively. */
    assert_int_equal(css_parse("input[type=\"text\" i]{color:#0b0b0b}"
                               "input[type=email s]{color:#0c0c0c}", 0, &sh), CSS_OK);
    css_attr up[] = { { "type", "TeXt" } };
    css_element a = el_attr_node("input", NULL, NULL, 0, up, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, 0x0b0b0b);
    css_attr up2[] = { { "type", "EMAIL" } };   /* explicit s: stays case-sensitive */
    css_element b = el_attr_node("input", NULL, NULL, 0, up2, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &b, NULL, 0).color, -1);
    css_free(sh);
}

static void test_attr_name_case_insensitive(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* Attribute names are matched case-insensitively (HTML). */
    assert_int_equal(css_parse("[DATA-X=on]{color:#0d0d0d}", 0, &sh), CSS_OK);
    css_attr at[] = { { "data-x", "on" } };
    css_element a = el_attr_node("div", NULL, NULL, 0, at, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, 0x0d0d0d);
    css_free(sh);
}

static void test_attr_quoted_value_with_space(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* A quoted value may contain whitespace without splitting the compound. */
    assert_int_equal(css_parse("[title=\"a b\"]{color:#0e0e0e}", 0, &sh), CSS_OK);
    css_attr ok[] = { { "title", "a b" } };
    css_element a = el_attr_node("div", NULL, NULL, 0, ok, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, 0x0e0e0e);
    css_attr no[] = { { "title", "a" } };
    css_element b = el_attr_node("div", NULL, NULL, 0, no, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &b, NULL, 0).color, -1);
    css_free(sh);
}

static void test_attr_specificity_and_compound(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* input[type=text] (1 type + 1 attr = 11) beats input (1). A second attribute
     * and a tag must ALL hold (compound = AND). */
    assert_int_equal(css_parse("input{color:#ff0000}"
                               "input[type=text]{color:#00ff00}"
                               "input[type=text][required]{color:#0000ff}", 0, &sh), CSS_OK);
    css_attr one[] = { { "type", "text" } };
    css_element a = el_attr_node("input", NULL, NULL, 0, one, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, 0x00ff00);
    css_attr two[] = { { "type", "text" }, { "required", "" } };
    css_element b = el_attr_node("input", NULL, NULL, 0, two, 2, NULL);
    assert_int_equal(css_resolve_el(sh, &b, NULL, 0).color, 0x0000ff);
    css_free(sh);
}

static void test_attr_in_combinator(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* An attribute constraint on an ANCESTOR compound resolves up the chain. */
    assert_int_equal(css_parse("nav[role=banner] a{color:#abcdef}", 0, &sh), CSS_OK);
    css_attr role[] = { { "role", "banner" } };
    css_element nav = el_attr_node("nav", NULL, NULL, 0, role, 1, NULL);
    css_element a   = el_node("a", NULL, NULL, 0, &nav);
    assert_int_equal(css_resolve_el(sh, &a, NULL, 0).color, 0xabcdef);
    /* Ancestor lacks the attribute -> no match (fail closed). */
    css_element nav2 = el_node("nav", NULL, NULL, 0, NULL);
    css_element a2   = el_node("a", NULL, NULL, 0, &nav2);
    assert_int_equal(css_resolve_el(sh, &a2, NULL, 0).color, -1);
    css_free(sh);
}

static void test_attr_malformed_fail_closed(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* Unbalanced/empty/unknown-operator brackets drop only that selector; the plain
     * rule in the group survives. */
    assert_int_equal(css_parse("input[ {color:#111111}"     /* unbalanced */
                               "input[]{color:#222222}"      /* empty */
                               "p{color:#333333}", 0, &sh), CSS_OK);
    css_element p = el_node("p", NULL, NULL, 0, NULL);
    assert_int_equal(css_resolve_el(sh, &p, NULL, 0).color, 0x333333);
    css_attr none[] = { { "type", "x" } };
    css_element in = el_attr_node("input", NULL, NULL, 0, none, 1, NULL);
    assert_int_equal(css_resolve_el(sh, &in, NULL, 0).color, -1);
    css_free(sh);
}

/* --- !important (Hito 23b-4) --- */

static void test_important_inline_not_dropped(void **state) {
    (void)state;
    /* Previously a value with !important failed to interpret and was dropped. */
    css_style s = css_parse_inline("color:#ff0000 !important", 0);
    assert_int_equal(s.color, 0xff0000);
    /* Whitespace variants and case are accepted; a bare !important is dropped. */
    assert_int_equal(css_parse_inline("color:#00ff00!IMPORTANT", 0).color, 0x00ff00);
    assert_int_equal(css_parse_inline("color: !important", 0).color, -1);
}

static void test_important_beats_specificity(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* An important type rule beats a non-important id rule (tier > specificity). */
    assert_int_equal(css_parse("#x{color:#00ff00} p{color:#ff0000 !important}", 0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", "x", NULL, 0, NULL, 0).color, 0xff0000);
    css_free(sh);
}

static void test_important_tier_then_normal_order(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* Among important declarations, the normal cascade (specificity, then order) holds. */
    assert_int_equal(css_parse("p{color:#111111 !important} #x{color:#222222 !important}",
                               0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", "x", NULL, 0, NULL, 0).color, 0x222222);
    css_free(sh);
}

static void test_important_inline_beats_sheet_important(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("p{color:#111111 !important}", 0, &sh), CSS_OK);
    /* Inline important wins (inline carries the highest specificity). */
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, "color:#abcabc !important", 0).color,
                     0xabcabc);
    /* But a sheet important beats a NON-important inline. */
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, "color:#abcabc", 0).color, 0x111111);
    css_free(sh);
}

static void test_important_in_shorthand(void **state) {
    (void)state;
    /* !important stamps every side a shorthand expands to. */
    css_style s = css_parse_inline("margin:10px !important", 0);
    assert_int_equal(s.margin_top, 10);
    assert_int_equal(s.margin_left, 10);
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("p{margin:4px} p{margin:9px !important}", 0, &sh), CSS_OK);
    /* The important shorthand wins over a later non-important one too. */
    css_style r = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(r.margin_top, 9);
    assert_int_equal(r.margin_right, 9);
    css_free(sh);
}

/* --- cascade --- */

static void test_cascade_specificity(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* id (100) beats class (10) beats type (1) regardless of source order. */
    assert_int_equal(css_parse("#x{color:#0000ff} .c{color:#00ff00} p{color:#ff0000}", 0, &sh), CSS_OK);
    const char *cl[] = { "c" };
    assert_int_equal(css_resolve(sh, "p", "x", cl, 1, NULL, 0).color, 0x0000ff); /* id wins */
    assert_int_equal(css_resolve(sh, "p", NULL, cl, 1, NULL, 0).color, 0x00ff00); /* class wins */
    css_free(sh);
}

/* Regression: CSS_MAX_RULES/CSS_MAX_SELS/CSS_MAX_DECLS used to be 384/512/2048.
 * A real, vendored, minified Bootstrap 4.5.2 stylesheet has ~2100 rules; every
 * rule past #384 (in practice: essentially all of its utility classes, which are
 * generated last) was silently dropped, so ".bg-dark"/".text-success" and friends
 * never matched anything -- with no error anywhere, since the drop is deliberately
 * silent (anti-DoS truncation, not a parse failure). 500 filler rules is well past
 * the OLD cap and well under the current one. */
static void test_large_stylesheet_rules_beyond_old_cap(void **state) {
    (void)state;
    size_t bufsz = 64 * 1024;
    char *buf = (char *)malloc(bufsz);
    assert_non_null(buf);
    size_t off = 0;
    for (int i = 0; i < 500; ++i) {
        size_t space = bufsz - off;
        if (space == 0) break;
        int n = snprintf(buf + off, space, ".f%d{color:#%06x}", i, (unsigned)i);
        assert_true(n > 0 && (size_t)n < space);
        off += (size_t)n;
    }
    {
        size_t space = bufsz - off;
        int n = snprintf(buf + off, space, ".target{color:#123456}");
        assert_true(n > 0 && (size_t)n < space);
        if (n > 0 && (size_t)n < space) off += (size_t)n;
    }

    css_sheet *sh = NULL;
    assert_int_equal(css_parse(buf, off, &sh), CSS_OK);
    const char *cl[] = { "target" };
    assert_int_equal(css_resolve(sh, "div", NULL, cl, 1, NULL, 0).color, 0x123456);
    css_free(sh);
    free(buf);
}

static void test_cascade_document_order(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* equal specificity -> the later rule wins. */
    assert_int_equal(css_parse("p{color:#111111} p{color:#222222}", 0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, 0x222222);
    css_free(sh);
}

static void test_cascade_inline_wins(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("#x{color:#111111}", 0, &sh), CSS_OK);
    /* inline beats even an id rule. */
    assert_int_equal(css_resolve(sh, "p", "x", NULL, 0, "color:#abcabc", 0).color, 0xabcabc);
    css_free(sh);
}

static void test_at_rules_skipped(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "@import url(evil.css);\n"
        "@media screen { p { color:#ffffff } }\n"
        "p { color:#123456 }", 0, &sh), CSS_OK);
    /* @import is skipped entirely (no network). @media screen matches the default
     * context, so its rule applies, then the later same-specificity plain rule wins
     * by document order. */
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, 0x123456);
    css_free(sh);
}

/* --- @media (Hito 23b) --- */

/* @media screen matches the default context; its rules apply. @media print does not. */
static void test_media_screen_and_print(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "@media screen { p { color:#abcdef } }\n"
        "@media print { p { color:#010101 } }", 0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, 0xabcdef);
    css_free(sh);

    /* With a print context, the print block applies and the screen block does not. */
    css_media print_ctx = { 0, 1, CSS_MEDIA_DEFAULT_WIDTH, NULL, NULL, NULL, 0 };
    assert_int_equal(css_parse_media(
        "@media screen { p { color:#abcdef } }\n"
        "@media print { p { color:#010101 } }", 0, &print_ctx, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, 0x010101);
    css_free(sh);
}

/* prefers-color-scheme: dark applies only when the context prefers dark. */
static void test_media_prefers_color_scheme(void **state) {
    (void)state;
    const char *css = "@media (prefers-color-scheme: dark) { body { color:#ffffff } }";
    css_sheet *sh = NULL;

    assert_int_equal(css_parse(css, 0, &sh), CSS_OK); /* default = light */
    assert_int_equal(css_resolve(sh, "body", NULL, NULL, 0, NULL, 0).color, -1);
    css_free(sh);

    css_media dark = { 1, 0, CSS_MEDIA_DEFAULT_WIDTH, NULL, NULL, NULL, 0 };
    assert_int_equal(css_parse_media(css, 0, &dark, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "body", NULL, NULL, 0, NULL, 0).color, 0xffffff);
    css_free(sh);
}

/* min-width / max-width compare against the normalized 1920px width. */
static void test_media_width_queries(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "@media (min-width: 600px) { p { color:#111111 } }\n"
        "@media (min-width: 3000px) { p { color:#222222 } }\n"
        "@media (max-width: 1000px) { div { color:#333333 } }", 0, &sh), CSS_OK);
    /* 1920 >= 600 applies; 1920 >= 3000 does not; so p stays #111111. */
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, 0x111111);
    /* 1920 <= 1000 is false, so the div rule never applies. */
    assert_int_equal(css_resolve(sh, "div", NULL, NULL, 0, NULL, 0).color, -1);
    css_free(sh);
}

/* "and" requires every part; a comma is OR across the query list. */
static void test_media_and_or(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "@media screen and (min-width: 600px) { p { color:#0a0a0a } }\n"
        "@media screen and (min-width: 5000px) { div { color:#0b0b0b } }\n"
        "@media print, screen { span { color:#0c0c0c } }", 0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, 0x0a0a0a);
    assert_int_equal(css_resolve(sh, "div", NULL, NULL, 0, NULL, 0).color, -1); /* and fails */
    assert_int_equal(css_resolve(sh, "span", NULL, NULL, 0, NULL, 0).color, 0x0c0c0c); /* or: screen */
    css_free(sh);
}

/* Fail closed: an unknown media type/feature never applies its rules, and `not`
 * negates (`not screen` is false on a screen). `(hover:hover)` is NOT unknown:
 * the desktop identity answers it (spec/css_mq.md). */
static void test_media_unknown_fails_closed(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "@media (frobnicate: 1) { p { color:#cccccc } }\n"
        "@media tv { a { color:#dddddd } }\n"
        "@media not screen { b { color:#eeeeee } }\n"
        "h1 { color:#0f0f0f }", 0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, -1);
    assert_int_equal(css_resolve(sh, "a", NULL, NULL, 0, NULL, 0).color, -1);
    assert_int_equal(css_resolve(sh, "b", NULL, NULL, 0, NULL, 0).color, -1);
    /* a normal rule after the dropped @media blocks still parses. */
    assert_int_equal(css_resolve(sh, "h1", NULL, NULL, 0, NULL, 0).color, 0x0f0f0f);
    css_free(sh);
}

/* --- arg handling --- */

static void test_parse_null_args(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(NULL, 0, &sh), CSS_OK);  /* NULL text = empty sheet */
    assert_non_null(sh);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, -1);
    css_free(sh);
    assert_int_equal(css_parse("p{}", 0, NULL), CSS_ERR_NULL_ARG);
}

static void test_resolve_null_safe(void **state) {
    (void)state;
    /* NULL sheet and NULL tag are safe; everything unset. */
    css_style s = css_resolve(NULL, NULL, NULL, NULL, 0, NULL, 0);
    assert_int_equal(s.color, -1);
    assert_int_equal(s.text_align, CSS_ALIGN_UNSET);
    assert_int_equal(s.display, CSS_DISP_UNSET);
    assert_int_equal(s.gap, -1);
    assert_int_equal(s.justify, CSS_JUSTIFY_UNSET);
    assert_int_equal(s.grid_cols, 0);
}

/* --- author box model (Hito 23b-3) --- */

static void test_inline_box_longhands(void **state) {
    (void)state;
    css_style s = css_parse_inline(
        "margin-top:10px; margin-right:20px; margin-bottom:30px; margin-left:40px;"
        "padding-top:1px; padding-right:2px; padding-bottom:3px; padding-left:4px;"
        "width:600px; max-width:800px", 0);
    assert_int_equal(s.margin_top, 10);
    assert_int_equal(s.margin_right, 20);
    assert_int_equal(s.margin_bottom, 30);
    assert_int_equal(s.margin_left, 40);
    assert_int_equal(s.pad_top, 1);
    assert_int_equal(s.pad_right, 2);
    assert_int_equal(s.pad_bottom, 3);
    assert_int_equal(s.pad_left, 4);
    assert_int_equal(s.width, 600);
    assert_int_equal(s.max_width, 800);
}

static void test_box_shorthand_expansion(void **state) {
    (void)state;
    /* one value: all four sides. */
    css_style a = css_parse_inline("margin:5px", 0);
    assert_int_equal(a.margin_top, 5);
    assert_int_equal(a.margin_right, 5);
    assert_int_equal(a.margin_bottom, 5);
    assert_int_equal(a.margin_left, 5);
    /* two values: vertical | horizontal. */
    css_style b = css_parse_inline("margin:5px 10px", 0);
    assert_int_equal(b.margin_top, 5);
    assert_int_equal(b.margin_bottom, 5);
    assert_int_equal(b.margin_right, 10);
    assert_int_equal(b.margin_left, 10);
    /* three values: top | horizontal | bottom. */
    css_style c = css_parse_inline("margin:1px 2px 3px", 0);
    assert_int_equal(c.margin_top, 1);
    assert_int_equal(c.margin_right, 2);
    assert_int_equal(c.margin_left, 2);
    assert_int_equal(c.margin_bottom, 3);
    /* four values: top right bottom left (clockwise). */
    css_style d = css_parse_inline("padding:1px 2px 3px 4px", 0);
    assert_int_equal(d.pad_top, 1);
    assert_int_equal(d.pad_right, 2);
    assert_int_equal(d.pad_bottom, 3);
    assert_int_equal(d.pad_left, 4);
}

static void test_box_auto_and_centering(void **state) {
    (void)state;
    css_style s = css_parse_inline("margin:0 auto; max-width:700px", 0);
    assert_int_equal(s.margin_top, 0);
    assert_int_equal(s.margin_bottom, 0);
    assert_int_equal(s.margin_left, CSS_LEN_AUTO);
    assert_int_equal(s.margin_right, CSS_LEN_AUTO);
    assert_int_equal(s.max_width, 700);
    /* margin: 10px auto -> vertical 10, horizontal auto. */
    css_style m = css_parse_inline("margin:10px auto", 0);
    assert_int_equal(m.margin_top, 10);
    assert_int_equal(m.margin_left, CSS_LEN_AUTO);
    /* width:auto -> unset; max-width:none -> unset. */
    assert_int_equal(css_parse_inline("width:auto", 0).width, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("max-width:none", 0).max_width, CSS_LEN_UNSET);
}

static void test_box_units_and_failclosed(void **state) {
    (void)state;
    /* em/rem -> x16 px. */
    assert_int_equal(css_parse_inline("margin-left:2em", 0).margin_left, 32);
    assert_int_equal(css_parse_inline("padding:1rem", 0).pad_top, 16);
    /* bare 0 (no unit) accepted. */
    assert_int_equal(css_parse_inline("margin-top:0", 0).margin_top, 0);
    /* negative margins allowed; negative/auto padding & width dropped (unset). */
    assert_int_equal(css_parse_inline("margin-top:-8px", 0).margin_top, -8);
    assert_int_equal(css_parse_inline("padding-top:-8px", 0).pad_top, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("padding:auto", 0).pad_top, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("width:-8px", 0).width, CSS_LEN_UNSET);
    /* percent dropped (no containing block) -> unset. Viewport units resolve
     * against the normalized 1920x1080 viewport since 2026-07-19. */
    assert_int_equal(css_parse_inline("width:50%", 0).width, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("margin-left:5vw", 0).margin_left, 96);
    /* unset by default (a declaration that touches only color). */
    css_style def = css_parse_inline("color:#000", 0);
    assert_int_equal(def.margin_top, CSS_LEN_UNSET);
    assert_int_equal(def.pad_left, CSS_LEN_UNSET);
    assert_int_equal(def.width, CSS_LEN_UNSET);
    assert_int_equal(def.max_width, CSS_LEN_UNSET);
}

/* <length-percentage>: the percentage half of EVERY box-model length is carried
 * symbolically (per-mille in css_style.pct[], the px half left UNSET) and
 * resolved at layout against the containing block. This used to be a private
 * channel for width/max-width only, so `padding: 2% 5%` dropped the whole
 * shorthand and `margin-left: 10%` dropped the declaration.
 * spec/css_length.md section 7. */
static void test_length_percentage_carried_symbolically(void **state) {
    (void)state;
    css_style s = css_parse_inline("width:99.8%", 0);
    assert_int_equal(s.width, CSS_LEN_UNSET);          /* px half untouched */
    assert_int_equal(s.pct[CSS_PCT_WIDTH], 998);
    assert_int_equal(css_parse_inline("max-width:50%", 0).pct[CSS_PCT_MAX_WIDTH], 500);
    assert_int_equal(css_parse_inline("width:100%", 0).pct[CSS_PCT_WIDTH], 1000);
    /* logical aliases ride the same slots. */
    assert_int_equal(css_parse_inline("inline-size:25%", 0).pct[CSS_PCT_WIDTH], 250);
    assert_int_equal(css_parse_inline("max-inline-size:75%", 0).pct[CSS_PCT_MAX_WIDTH], 750);
    /* junk fails closed (unset = 0). */
    assert_int_equal(css_parse_inline("width:-5%", 0).pct[CSS_PCT_WIDTH], 0);
    assert_int_equal(css_parse_inline("width:%", 0).pct[CSS_PCT_WIDTH], 0);
    assert_int_equal(css_parse_inline("width:abc%", 0).pct[CSS_PCT_WIDTH], 0);
    /* `width: 0%` is a VALID zero width, not junk: it resolves on the px half. */
    assert_int_equal(css_parse_inline("width:0%", 0).width, 0);
    assert_int_equal(css_parse_inline("width:0%", 0).pct[CSS_PCT_WIDTH], 0);
    /* clamp: anything past 1000% saturates instead of overflowing. */
    assert_int_equal(css_parse_inline("width:5000%", 0).pct[CSS_PCT_WIDTH], CSS_PCT_MAX);
    /* px and pct coexist across properties (each keeps its own slot). */
    css_style t = css_parse_inline("width:600px; max-width:50%", 0);
    assert_int_equal(t.width, 600);
    assert_int_equal(t.pct[CSS_PCT_WIDTH], 0);
    assert_int_equal(t.pct[CSS_PCT_MAX_WIDTH], 500);
    assert_int_equal(t.max_width, CSS_LEN_UNSET);

    /* Margins and padding now carry percentages too -- on ALL FOUR sides, since
     * CSS 2.1 8.3/8.4 resolve even the vertical ones against the containing
     * WIDTH. A negative percentage is legal for margin and not for padding,
     * exactly like a negative px length. */
    css_style m = css_parse_inline("margin-left:10%", 0);
    assert_int_equal(m.margin_left, CSS_LEN_UNSET);
    assert_int_equal(m.pct[CSS_PCT_MARGIN_LEFT], 100);
    assert_int_equal(css_parse_inline("margin-left:-25%", 0).pct[CSS_PCT_MARGIN_LEFT], -250);
    assert_int_equal(css_parse_inline("padding-left:-5%", 0).pct[CSS_PCT_PAD_LEFT], 0);
    assert_int_equal(css_parse_inline("min-width:10%", 0).pct[CSS_PCT_MIN_WIDTH], 100);
    assert_int_equal(css_parse_inline("height:100%", 0).pct[CSS_PCT_HEIGHT], 1000);
    assert_int_equal(css_parse_inline("left:50%", 0).pct[CSS_PCT_INSET_LEFT], 500);
    assert_int_equal(css_parse_inline("top:-50%", 0).pct[CSS_PCT_INSET_TOP], -500);

    /* The shorthand no longer dies on a percentage token: `padding: 2% 5%` is
     * the CSS "v h" form and must reach all four sides. */
    css_style p4 = css_parse_inline("padding:2% 5%", 0);
    assert_int_equal(p4.pct[CSS_PCT_PAD_TOP], 20);
    assert_int_equal(p4.pct[CSS_PCT_PAD_RIGHT], 50);
    assert_int_equal(p4.pct[CSS_PCT_PAD_BOTTOM], 20);
    assert_int_equal(p4.pct[CSS_PCT_PAD_LEFT], 50);
    /* Mixed px and % in one shorthand: each side keeps its own two halves. */
    css_style mix = css_parse_inline("margin:1% 0", 0);
    assert_int_equal(mix.pct[CSS_PCT_MARGIN_TOP], 10);
    assert_int_equal(mix.pct[CSS_PCT_MARGIN_RIGHT], 0);
    assert_int_equal(mix.margin_right, 0);

    /* Cascade: a later plain-length declaration must CLEAR the earlier
     * percentage half, or the two would combine into one bogus value. That is
     * why every emitter writes both halves unconditionally. */
    css_style clr = css_parse_inline("width:50%; width:200px", 0);
    assert_int_equal(clr.width, 200);
    assert_int_equal(clr.pct[CSS_PCT_WIDTH], 0);

    /* A property whose grammar is a bare <length> still rejects a percentage. */
    assert_int_equal(css_parse_inline("letter-spacing:5%", 0).letter_spacing, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("border-left-width:5%", 0).border_left_width,
                     CSS_LEN_UNSET);
}

static void test_calc_basic_arithmetic(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("width: calc(100px + 50px)", 0).width, 150);
    assert_int_equal(css_parse_inline("width: calc(100px - 30px)", 0).width, 70);
    assert_int_equal(css_parse_inline("width: calc(10px * 3)", 0).width, 30);
    assert_int_equal(css_parse_inline("width: calc(3 * 10px)", 0).width, 30);
    assert_int_equal(css_parse_inline("width: calc(100px / 4)", 0).width, 25);
}

static void test_calc_precedence_and_parens(void **state) {
    (void)state;
    /* * binds tighter than +: 10 + 2*20 = 50, not (10+2)*20 = 240. */
    assert_int_equal(css_parse_inline("width: calc(10px + 2 * 20px)", 0).width, 50);
    assert_int_equal(css_parse_inline("width: calc((10px + 2px) * 3)", 0).width, 36);
}

static void test_calc_units_and_signs(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("margin-left: calc(1em + 8px)", 0).margin_left, 24);
    assert_int_equal(css_parse_inline("margin-left: calc(-1em - 8px)", 0).margin_left, -24);
    /* auto is orthogonal to calc(): margin allows negative results. */
    assert_int_equal(css_parse_inline("padding-left: calc(20px - 30px)", 0).pad_left, CSS_LEN_UNSET);
}

static void test_calc_dimension_errors_fail_closed(void **state) {
    (void)state;
    /* length * length and a dimensionless result are both invalid. */
    assert_int_equal(css_parse_inline("width: calc(10px * 5px)", 0).width, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("width: calc(2 * 3)", 0).width, CSS_LEN_UNSET);
    /* length +/- dimensionless number is invalid. */
    assert_int_equal(css_parse_inline("width: calc(10px + 5)", 0).width, CSS_LEN_UNSET);
    /* division by zero, by a length, unbalanced parens. */
    assert_int_equal(css_parse_inline("width: calc(10px / 0)", 0).width, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("width: calc(10px / 2px)", 0).width, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("width: calc(10px + (5px)", 0).width, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("width: calc()", 0).width, CSS_LEN_UNSET);
    /* A percentage inside calc() is no longer a dimension error: `calc(100% - 20px)`
     * is a <length-percentage>, and the two halves travel separately to layout (the
     * px half here is the -20px, and the % half rides css_style.pct). It stays
     * rejected on a property that does NOT accept a percentage, which is what keeps
     * the dimensional check meaningful. */
    assert_int_equal(css_parse_inline("width: calc(100% - 20px)", 0).width, -20);
    assert_int_equal(css_parse_inline("letter-spacing: calc(100% - 20px)", 0).letter_spacing,
                     CSS_LEN_UNSET);
}

static void test_calc_clamped_anti_dos(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("width: calc(99999999999px + 1px)", 0).width, CSS_LEN_MAX);
}

/* Viewport units (2026-07-19): vw/vh/vmin/vmax resolve at parse time against the
 * NORMALIZED viewport CSS_MEDIA_DEFAULT_WIDTH x CSS_MEDIA_DEFAULT_HEIGHT
 * (1920x1080) -- the same fixed desktop the @media width queries assume -- so a
 * hostile sheet never sees real window geometry (anti-fingerprinting) yet 100vh
 * heroes and calc(100vh - Npx) stickies lay out. */
static void test_viewport_units_resolve_normalized(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("width: 100vw", 0).width, 1920);
    assert_int_equal(css_parse_inline("height: 100vh", 0).height, 1080);
    assert_int_equal(css_parse_inline("min-height: 100vh", 0).min_height, 1080);
    assert_int_equal(css_parse_inline("width: 50vw", 0).width, 960);
    assert_int_equal(css_parse_inline("height: 10vmin", 0).height, 108);
    assert_int_equal(css_parse_inline("height: 10vmax", 0).height, 192);
    assert_int_equal(css_parse_inline("width: 2.5vw", 0).width, 48);
    assert_int_equal(css_parse_inline("margin-top: -10vh", 0).margin_top, -108);
    /* Case-insensitive like every other unit. */
    assert_int_equal(css_parse_inline("width: 100VW", 0).width, 1920);
}

static void test_viewport_units_in_calc_and_mathfn(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("height: calc(100vh - 80px)", 0).height, 1000);
    assert_int_equal(css_parse_inline("width: calc(50vw + 40px)", 0).width, 1000);
    assert_int_equal(css_parse_inline("min-height: min(100vh, 500px)", 0).min_height, 500);
    assert_int_equal(css_parse_inline("width: clamp(100px, 10vw, 150px)", 0).width, 150);
}

static void test_viewport_units_font_size(void **state) {
    (void)state;
    /* Responsive typography: 4vw = 76.8px over the 16px base = 480%. */
    assert_int_equal(css_parse_inline("font-size: 4vw", 0).font_scale, 480 * CSS_FONT_PCT);
    /* 2vmin = 21.6px -> 135%. */
    assert_int_equal(css_parse_inline("font-size: 2vmin", 0).font_scale, 135 * CSS_FONT_PCT);
}

static void test_viewport_units_junk_fail_closed(void **state) {
    (void)state;
    /* Unknown v-units and bare "v" stay dropped. */
    assert_int_equal(css_parse_inline("width: 10vq", 0).width, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("width: 10v", 0).width, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("width: vw", 0).width, CSS_LEN_UNSET);
}

/* calc() must survive being ONE token inside a multi-value shorthand: a naive
 * whitespace splitter would break "calc(10px + 5px)" apart at the internal spaces
 * (into "calc(10px", "+", "5px)") before it ever reached interp_len. Exercises
 * every shorthand tokenizer that can hand a token to something calc-aware
 * (margin/padding, flex, border/outline width, text-shadow, box-shadow). */
static void test_calc_inside_shorthands(void **state) {
    (void)state;
    css_style m = css_parse_inline("margin: calc(10px + 5px) auto", 0);
    assert_int_equal(m.margin_top, 15);
    assert_int_equal(m.margin_bottom, 15);
    assert_int_equal(m.margin_left, CSS_LEN_AUTO);

    css_style p4 = css_parse_inline("padding: calc(2px * 3) calc(20px / 4)", 0);
    assert_int_equal(p4.pad_top, 6);
    assert_int_equal(p4.pad_bottom, 6);
    assert_int_equal(p4.pad_right, 5);
    assert_int_equal(p4.pad_left, 5);

    css_style f = css_parse_inline("flex: 0 0 calc(100px + 120px)", 0);
    assert_int_equal(f.flex_grow, 0);
    assert_int_equal(f.flex_shrink, 0);
    assert_int_equal(f.flex_basis, 220);

    css_style b = css_parse_inline("border-width: calc(1px + 1px) 3px", 0);
    assert_int_equal(b.border_top_width, 2);
    assert_int_equal(b.border_bottom_width, 2);
    assert_int_equal(b.border_right_width, 3);

    css_style bo = css_parse_inline("border: calc(1px + 2px) solid #ff0000", 0);
    assert_int_equal(bo.border_top_width, 3);
    assert_int_equal(bo.border_top_style, CSS_BST_SOLID);
    assert_int_equal(bo.border_top_color, 0xff0000);

    css_style ts = css_parse_inline("text-shadow: calc(1px + 1px) calc(2px + 2px) red", 0);
    assert_int_equal(ts.shadow_dx, 2);
    assert_int_equal(ts.shadow_dy, 4);

    css_style bs = css_parse_inline("box-shadow: calc(1px + 1px) calc(2px + 2px) 3px", 0);
    assert_int_equal(bs.shadow2_dx, 2);
    assert_int_equal(bs.shadow2_dy, 4);
    assert_int_equal(bs.shadow2_blur, 3);
}

static void test_calc_with_custom_property(void **state) {
    (void)state;
    /* calc() and var() compose: var() substitutes text before calc() is parsed. */
    css_style s = css_parse_inline("--base: 20px; width: calc(var(--base) * 2)", 0);
    assert_int_equal(s.width, 40);
}

static void test_box_clamp_anti_dos(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("width:99999999px", 0).width, CSS_LEN_MAX);
    assert_int_equal(css_parse_inline("margin-top:99999999px", 0).margin_top, CSS_LEN_MAX);
    assert_int_equal(css_parse_inline("margin-top:-99999999px", 0).margin_top, -CSS_LEN_MAX);
}

/* --- box model extensions (min-width, height, min-height, max-height) --- */

static void test_inline_min_width_height(void **state) {
    (void)state;
    css_style s = css_parse_inline("min-width:100px; height:200px", 0);
    assert_int_equal(s.min_width, 100);
    assert_int_equal(s.height, 200);
    /* em/rem -> x16 px. */
    assert_int_equal(css_parse_inline("min-width:5em", 0).min_width, 80);
    assert_int_equal(css_parse_inline("height:2rem", 0).height, 32);
    /* auto/none -> unset. */
    assert_int_equal(css_parse_inline("min-width:auto", 0).min_width, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("height:auto", 0).height, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("min-height:none", 0).min_height, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("max-height:none", 0).max_height, CSS_LEN_UNSET);
    /* Percent dropped -> unset. */
    assert_int_equal(css_parse_inline("min-width:50%", 0).min_width, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("height:50%", 0).height, CSS_LEN_UNSET);
    /* Negative -> unset (non-negative only). */
    assert_int_equal(css_parse_inline("min-width:-8px", 0).min_width, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("height:-8px", 0).height, CSS_LEN_UNSET);
    /* Unset by default. */
    css_style def = css_parse_inline("color:#000", 0);
    assert_int_equal(def.min_width, CSS_LEN_UNSET);
    assert_int_equal(def.height, CSS_LEN_UNSET);
    assert_int_equal(def.min_height, CSS_LEN_UNSET);
    assert_int_equal(def.max_height, CSS_LEN_UNSET);
}

static void test_inline_min_max_height(void **state) {
    (void)state;
    css_style s = css_parse_inline("min-height:50px; max-height:400px", 0);
    assert_int_equal(s.min_height, 50);
    assert_int_equal(s.max_height, 400);
    /* calc() works. */
    assert_int_equal(css_parse_inline("min-height: calc(100px + 50px)", 0).min_height, 150);
    assert_int_equal(css_parse_inline("max-height: calc(200px - 50px)", 0).max_height, 150);
    /* em/rem. */
    assert_int_equal(css_parse_inline("min-height:3em", 0).min_height, 48);
    /* Clamp anti-DoS. */
    assert_int_equal(css_parse_inline("min-height:99999999px", 0).min_height, CSS_LEN_MAX);
}

static void test_box_extension_sheet_cascade(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        ".card { min-width:300px; height:200px; min-height:100px; max-height:500px }"
        "#s { height:400px }", 0, &sh), CSS_OK);
    const char *cls[] = { "card" };
    css_style s = css_resolve(sh, "div", NULL, cls, 1, NULL, 0);
    assert_int_equal(s.min_width, 300);
    assert_int_equal(s.height, 200);
    assert_int_equal(s.min_height, 100);
    assert_int_equal(s.max_height, 500);
    /* Inline wins. */
    css_style t = css_resolve(sh, "div", NULL, cls, 1, "height:250px", 0);
    assert_int_equal(t.height, 250);
    css_free(sh);
}

/* --- text-decoration-color / text-decoration-style --- */

static void test_inline_text_decoration_color_style(void **state) {
    (void)state;
    css_style s = css_parse_inline("text-decoration-color:#ff0000", 0);
    assert_int_equal(s.text_decoration_color, 0xff0000);
    assert_int_equal(s.text_decoration_style, CSS_TDS_UNSET);

    css_style t = css_parse_inline("text-decoration-style:wavy", 0);
    assert_int_equal(t.text_decoration_style, CSS_TDS_WAVY);
    assert_int_equal(t.text_decoration_color, -1);

    css_style u = css_parse_inline("text-decoration-color:#00ff00; text-decoration-style:double", 0);
    assert_int_equal(u.text_decoration_color, 0x00ff00);
    assert_int_equal(u.text_decoration_style, CSS_TDS_DOUBLE);

    /* All style keywords. */
    assert_int_equal(css_parse_inline("text-decoration-style:solid", 0).text_decoration_style, CSS_TDS_SOLID);
    assert_int_equal(css_parse_inline("text-decoration-style:dotted", 0).text_decoration_style, CSS_TDS_DOTTED);
    assert_int_equal(css_parse_inline("text-decoration-style:dashed", 0).text_decoration_style, CSS_TDS_DASHED);

    /* Unknown style -> unset. */
    assert_int_equal(css_parse_inline("text-decoration-style:inherit", 0).text_decoration_style, CSS_TDS_UNSET);
    /* Default: color -1, style unset. */
    css_style def = css_parse_inline("color:#000", 0);
    assert_int_equal(def.text_decoration_color, -1);
    assert_int_equal(def.text_decoration_style, CSS_TDS_UNSET);
}

/* --- text-decoration-thickness --- */

static void test_inline_text_decoration_thickness(void **state) {
    (void)state;
    /* from-font -> 0 (the painter treats 0 as "default thickness" via cairo). */
    assert_int_equal(css_parse_inline("text-decoration-thickness:from-font", 0).text_decoration_thickness, 0);
    /* px values. */
    assert_int_equal(css_parse_inline("text-decoration-thickness:1px", 0).text_decoration_thickness, 1);
    assert_int_equal(css_parse_inline("text-decoration-thickness:3px", 0).text_decoration_thickness, 3);
    assert_int_equal(css_parse_inline("text-decoration-thickness:0.5em", 0).text_decoration_thickness, 8);
    /* Negative and percentage dropped (CSS does not allow them). */
    assert_int_equal(css_parse_inline("text-decoration-thickness:-1px", 0).text_decoration_thickness, -1);
    assert_int_equal(css_parse_inline("text-decoration-thickness:50%", 0).text_decoration_thickness, -1);
    /* Default. */
    assert_int_equal(css_parse_inline("color:#000", 0).text_decoration_thickness, -1);
}

/* --- aspect-ratio --- */

static void test_inline_aspect_ratio(void **state) {
    (void)state;
    /* 16/9 -> 16000/9000. */
    css_style a = css_parse_inline("aspect-ratio:16/9", 0);
    assert_int_equal(a.aspect_num, 16000);
    assert_int_equal(a.aspect_den, 9000);
    /* 1.5 -> 1500/1000. */
    css_style b = css_parse_inline("aspect-ratio:1.5", 0);
    assert_int_equal(b.aspect_num, 1500);
    assert_int_equal(b.aspect_den, 1000);
    /* 1 (bare) -> 1000/1000. */
    css_style c = css_parse_inline("aspect-ratio:1", 0);
    assert_int_equal(c.aspect_num, 1000);
    assert_int_equal(c.aspect_den, 1000);
    /* auto -> 0/0 (unset/natural). */
    css_style d = css_parse_inline("aspect-ratio:auto", 0);
    assert_int_equal(d.aspect_num, 0);
    assert_int_equal(d.aspect_den, 0);
    /* Bad value -> 0/0 (dropped). */
    css_style e = css_parse_inline("aspect-ratio:abc", 0);
    assert_int_equal(e.aspect_num, 0);
    assert_int_equal(e.aspect_den, 0);
    /* default. */
    css_style def = css_parse_inline("color:#000", 0);
    assert_int_equal(def.aspect_num, 0);
    assert_int_equal(def.aspect_den, 0);
}

/* --- direction --- */

static void test_inline_direction(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("direction:ltr", 0).direction, CSS_DIR_LTR);
    assert_int_equal(css_parse_inline("direction:rtl", 0).direction, CSS_DIR_RTL);
    assert_int_equal(css_parse_inline("color:red", 0).direction, CSS_DIR_UNSET);
}

/* --- outline-offset --- */

static void test_inline_outline_offset(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("outline-offset:2px", 0).outline_offset, 2);
    assert_int_equal(css_parse_inline("outline-offset:-1px", 0).outline_offset, -1);
    assert_int_equal(css_parse_inline("outline-offset:0", 0).outline_offset, 0);
    assert_int_equal(css_parse_inline("outline-offset:2em", 0).outline_offset, 32);
    assert_int_equal(css_parse_inline("outline-offset:2%", 0).outline_offset, CSS_LEN_UNSET); /* dropped */
    assert_int_equal(css_parse_inline("color:red", 0).outline_offset, CSS_LEN_UNSET);
}

/* --- tab-size --- */

static void test_inline_tab_size(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("tab-size:4", 0).tab_size, 4);
    assert_int_equal(css_parse_inline("tab-size:8", 0).tab_size, 8);
    assert_int_equal(css_parse_inline("tab-size:0", 0).tab_size, 0);  /* 0 -> unset */
    assert_int_equal(css_parse_inline("tab-size:100", 0).tab_size, 64); /* clamp */
    assert_int_equal(css_parse_inline("tab-size:2px", 0).tab_size, 0);  /* units dropped */
    assert_int_equal(css_parse_inline("color:red", 0).tab_size, 0);
}

static void test_box_sheet_cascade_inline_wins(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".card{max-width:600px;margin:0 auto;padding:24px}", 0, &sh), CSS_OK);
    const char *cls[] = { "card" };
    css_style s = css_resolve(sh, "div", NULL, cls, 1, "padding:40px", 0);
    assert_int_equal(s.max_width, 600);
    assert_int_equal(s.margin_left, CSS_LEN_AUTO);
    assert_int_equal(s.pad_top, 40);   /* inline overrides the sheet */
    assert_int_equal(s.pad_left, 40);
    css_free(sh);
}

/* --- Layout / box decoration (Hito 23b-7) --- */

static void test_position_and_insets(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("position:relative", 0).position, CSS_POS_RELATIVE);
    assert_int_equal(css_parse_inline("position:ABSOLUTE", 0).position, CSS_POS_ABSOLUTE);
    assert_int_equal(css_parse_inline("position:fixed", 0).position, CSS_POS_FIXED);
    assert_int_equal(css_parse_inline("position:sticky", 0).position, CSS_POS_STICKY);
    assert_int_equal(css_parse_inline("position:static", 0).position, CSS_POS_STATIC);
    assert_int_equal(css_parse_inline("position:running", 0).position, CSS_POS_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).position, CSS_POS_UNSET);

    css_style s = css_parse_inline("top:10px; left:-4px; right:auto; bottom:2em", 0);
    assert_int_equal(s.inset_top, 10);
    assert_int_equal(s.inset_left, -4);
    assert_int_equal(s.inset_right, CSS_LEN_AUTO);
    assert_int_equal(s.inset_bottom, 32);             /* 2em x16 */
    assert_int_equal(css_parse_inline("top:50%", 0).inset_top, CSS_LEN_UNSET); /* % dropped */
    assert_int_equal(css_parse_inline("color:red", 0).inset_top, CSS_LEN_UNSET);

    /* inset shorthand (CSS order top right bottom left). */
    css_style i = css_parse_inline("inset:1px 2px 3px 4px", 0);
    assert_int_equal(i.inset_top, 1);  assert_int_equal(i.inset_right, 2);
    assert_int_equal(i.inset_bottom, 3); assert_int_equal(i.inset_left, 4);
    assert_int_equal(css_parse_inline("inset:5px", 0).inset_left, 5);

    assert_int_equal(css_parse_inline("z-index:7", 0).z_index, 7);
    assert_int_equal(css_parse_inline("z-index:-3", 0).z_index, -3);
    assert_int_equal(css_parse_inline("z-index:auto", 0).z_index, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("z-index:1.5", 0).z_index, CSS_LEN_UNSET); /* non-integer */
    assert_int_equal(css_parse_inline("color:red", 0).z_index, CSS_LEN_UNSET);
}

static void test_float_and_clear(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("float:left", 0).float_side, CSS_FLOAT_LEFT);
    assert_int_equal(css_parse_inline("float:RIGHT", 0).float_side, CSS_FLOAT_RIGHT);
    assert_int_equal(css_parse_inline("float:none", 0).float_side, CSS_FLOAT_NONE);
    assert_int_equal(css_parse_inline("float:inline-start", 0).float_side, CSS_FLOAT_UNSET); /* unknown */
    assert_int_equal(css_parse_inline("color:red", 0).float_side, CSS_FLOAT_UNSET);

    assert_int_equal(css_parse_inline("clear:both", 0).clear, CSS_CLEAR_BOTH);
    assert_int_equal(css_parse_inline("clear:left", 0).clear, CSS_CLEAR_LEFT);
    assert_int_equal(css_parse_inline("clear:right", 0).clear, CSS_CLEAR_RIGHT);
    assert_int_equal(css_parse_inline("clear:none", 0).clear, CSS_CLEAR_NONE);
    assert_int_equal(css_parse_inline("clear:all", 0).clear, CSS_CLEAR_UNSET); /* unknown */
    assert_int_equal(css_parse_inline("color:red", 0).clear, CSS_CLEAR_UNSET);

    /* Cascade + inline-wins, like every other box property. */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".a{float:left}", 14, &sh), CSS_OK);
    const char *cls[] = { "a" };
    assert_int_equal(css_resolve(sh, "div", NULL, cls, 1, NULL, 0).float_side, CSS_FLOAT_LEFT);
    assert_int_equal(css_resolve(sh, "div", NULL, cls, 1, "float:right", 0).float_side, CSS_FLOAT_RIGHT);
    css_free(sh);
}

static void test_visibility(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("visibility:visible", 0).visibility, CSS_VIS_VISIBLE);
    assert_int_equal(css_parse_inline("visibility:hidden", 0).visibility, CSS_VIS_HIDDEN);
    assert_int_equal(css_parse_inline("visibility:collapse", 0).visibility, CSS_VIS_COLLAPSE);
    assert_int_equal(css_parse_inline("visibility:bogus", 0).visibility, CSS_VIS_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).visibility, CSS_VIS_UNSET);

    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".a{visibility:hidden}", 21, &sh), CSS_OK);
    const char *cls[] = { "a" };
    assert_int_equal(css_resolve(sh, "div", NULL, cls, 1, NULL, 0).visibility, CSS_VIS_HIDDEN);
    assert_int_equal(css_resolve(sh, "div", NULL, cls, 1, "visibility:visible", 0).visibility,
                      CSS_VIS_VISIBLE);
    css_free(sh);
}

static void test_overflow(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("overflow-x:hidden", 0).overflow_x, CSS_OF_HIDDEN);
    assert_int_equal(css_parse_inline("overflow-y:scroll", 0).overflow_y, CSS_OF_SCROLL);
    assert_int_equal(css_parse_inline("overflow-x:auto", 0).overflow_x, CSS_OF_AUTO);
    assert_int_equal(css_parse_inline("overflow-x:visible", 0).overflow_x, CSS_OF_VISIBLE);
    assert_int_equal(css_parse_inline("overflow-x:clip", 0).overflow_x, CSS_OF_HIDDEN);
    assert_int_equal(css_parse_inline("overflow-x:bogus", 0).overflow_x, CSS_OF_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).overflow_x, CSS_OF_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).overflow_y, CSS_OF_UNSET);

    /* Shorthand sets both axes. */
    css_style s = css_parse_inline("overflow:hidden", 0);
    assert_int_equal(s.overflow_x, CSS_OF_HIDDEN);
    assert_int_equal(s.overflow_y, CSS_OF_HIDDEN);
    assert_int_equal(css_parse_inline("overflow:bogus", 0).overflow_x, CSS_OF_UNSET);

    /* Longhand after shorthand in the same declaration block wins that axis. */
    s = css_parse_inline("overflow:hidden;overflow-y:visible", 0);
    assert_int_equal(s.overflow_x, CSS_OF_HIDDEN);
    assert_int_equal(s.overflow_y, CSS_OF_VISIBLE);
}

static void test_cursor(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("cursor:pointer", 0).cursor, CSS_CUR_POINTER);
    assert_int_equal(css_parse_inline("cursor:default", 0).cursor, CSS_CUR_DEFAULT);
    assert_int_equal(css_parse_inline("cursor:not-allowed", 0).cursor, CSS_CUR_NOT_ALLOWED);
    assert_int_equal(css_parse_inline("cursor:zoom-in", 0).cursor, CSS_CUR_ZOOM_IN);
    assert_int_equal(css_parse_inline("cursor:ew-resize", 0).cursor, CSS_CUR_EW_RESIZE);
    assert_int_equal(css_parse_inline("cursor:ns-resize", 0).cursor, CSS_CUR_NS_RESIZE);
    assert_int_equal(css_parse_inline("cursor:nesw-resize", 0).cursor, CSS_CUR_NESW_RESIZE);
    assert_int_equal(css_parse_inline("cursor:nwse-resize", 0).cursor, CSS_CUR_NWSE_RESIZE);
    assert_int_equal(css_parse_inline("cursor:col-resize", 0).cursor, CSS_CUR_COL_RESIZE);
    assert_int_equal(css_parse_inline("cursor:row-resize", 0).cursor, CSS_CUR_ROW_RESIZE);
    assert_int_equal(css_parse_inline("cursor:all-scroll", 0).cursor, CSS_CUR_ALL_SCROLL);
    assert_int_equal(css_parse_inline("cursor:cell", 0).cursor, CSS_CUR_CELL);
    assert_int_equal(css_parse_inline("cursor:copy", 0).cursor, CSS_CUR_COPY);
    assert_int_equal(css_parse_inline("cursor:alias", 0).cursor, CSS_CUR_ALIAS);
    assert_int_equal(css_parse_inline("cursor:context-menu", 0).cursor, CSS_CUR_CONTEXT_MENU);
    assert_int_equal(css_parse_inline("cursor:progress", 0).cursor, CSS_CUR_PROGRESS);
    assert_int_equal(css_parse_inline("cursor:no-drop", 0).cursor, CSS_CUR_NO_DROP);
    assert_int_equal(css_parse_inline("cursor:vertical-text", 0).cursor, CSS_CUR_VERTICAL_TEXT);
    assert_int_equal(css_parse_inline("cursor:zoom-out", 0).cursor, CSS_CUR_ZOOM_OUT);
    assert_int_equal(css_parse_inline("cursor:grabbing", 0).cursor, CSS_CUR_GRABBING);
    assert_int_equal(css_parse_inline("cursor:bogus", 0).cursor, CSS_CUR_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).cursor, CSS_CUR_UNSET);

    css_sheet *sh = NULL;
    assert_int_equal(css_parse("a.btn{cursor:pointer}", 21, &sh), CSS_OK);
    const char *cls[] = { "btn" };
    assert_int_equal(css_resolve(sh, "a", NULL, cls, 1, NULL, 0).cursor, CSS_CUR_POINTER);
    css_free(sh);
}

/* animation shorthand (2026-10-09): name/duration/iters/timing from one decl. */
static void test_animation_shorthand_basic(void **state) {
    (void)state;
    cmo_css m = css_parse_inline("animation: spin 2s infinite linear", 0).motion;
    assert_int_equal(m.dur[0], 2000);
    assert_true(m.iters[0] < 0);
    assert_int_equal(m.ease[0].kind, CMO_E_LINEAR);
    assert_int_equal(m.name[0], cmo_hash("spin", 4));
}

static void test_animation_shorthand_order_free(void **state) {
    (void)state;
    cmo_css m = css_parse_inline("animation: 1s progress-bar-stripes linear infinite", 0).motion;
    assert_int_equal(m.dur[0], 1000);
    assert_true(m.iters[0] < 0);
    assert_int_equal(m.ease[0].kind, CMO_E_LINEAR);
    assert_string_equal(m.name_txt[0], "progress-bar-stripes");
}

static void test_animation_shorthand_keeps_bezier(void **state) {
    (void)state;
    cmo_css m = css_parse_inline("animation: x 1s cubic-bezier(0, 1, 1, 0)", 0).motion;
    assert_int_equal(m.dur[0], 1000);
    assert_int_equal(m.ease[0].kind, CMO_E_BEZIER);
    assert_float_equal(m.ease[0].y1, 1.0, 1e-6);
}

static void test_animation_none_resets(void **state) {
    (void)state;
    assert_false(cmo_has_anim(&(cmo_css){ 0 }));
    cmo_css m = css_parse_inline("animation: x 1s; animation: none", 0).motion;
    assert_false(cmo_has_anim(&m));
}

/* Every item of a longhand's list is kept. */
static void test_transition_lists_keep_every_item(void **state) {
    (void)state;
    cmo_css m = css_parse_inline("transition-duration: 0.125s, 0.5s; transition-delay: 0s, 0s; transition-timing-function: ease-out, ease-in", 0).motion;
    assert_int_equal(m.n[CMO_TDUR], 2);
    assert_int_equal(m.tdur[0], 125);
    assert_int_equal(m.tdur[1], 500);
    assert_int_equal(m.tdelay[1], 0);
    assert_float_equal(m.tease[0].x2, .58, 1e-6);
    assert_float_equal(m.tease[1].x1, .42, 1e-6);
}

/* 2012 tweener flexbox (2026-10-09): stripped -ms- names reuse modern slots. */
static void test_tweener_flex_order(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("-ms-flex-order: -1", 0).order, -1);
    assert_int_equal(css_parse_inline("-ms-flex-order: 2", 0).order, 2);
}

static void test_tweener_flex_factors(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("-ms-flex-positive: 1", 0).flex_grow, 100);
    assert_int_equal(css_parse_inline("-ms-flex-negative: 0", 0).flex_shrink, 0);
    assert_int_equal(css_parse_inline("-ms-flex-preferred-size: 0", 0).flex_basis, 0);
    assert_int_equal(css_parse_inline("-ms-flex-preferred-size: auto", 0).flex_basis, CSS_LEN_AUTO);
}

static void test_tweener_pack_vocab(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("-ms-flex-pack: center", 0).justify, CSS_JUSTIFY_CENTER);
    assert_int_equal(css_parse_inline("-ms-flex-pack: justify", 0).justify, CSS_JUSTIFY_SPACE_BETWEEN);
    assert_int_equal(css_parse_inline("-ms-flex-pack: distribute", 0).justify, CSS_JUSTIFY_SPACE_AROUND);
    assert_int_equal(css_parse_inline("-ms-flex-pack: start", 0).justify, CSS_JUSTIFY_START);
    assert_int_equal(css_parse_inline("-webkit-box-pack: center", 0).justify, CSS_JUSTIFY_CENTER);
    assert_int_equal(css_parse_inline("-ms-flex-pack: baseline", 0).justify, CSS_JUSTIFY_UNSET);
}

static void test_tweener_align(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("-ms-flex-align: center", 0).align_items, CSS_AK_CENTER);
    assert_int_equal(css_parse_inline("-webkit-box-align: center", 0).align_items, CSS_AK_CENTER);
    assert_int_equal(css_parse_inline("-ms-flex-item-align: auto", 0).align_self, CSS_AK_AUTO);
    assert_int_equal(css_parse_inline("-ms-flex-line-pack: justify", 0).align_content, CSS_AK_SPACE_BETWEEN);
    assert_int_equal(css_parse_inline("-ms-flex-line-pack: stretch", 0).align_content, CSS_AK_STRETCH);
}

/* background-position with an edge offset (2026-10-09, Backgrounds 3 3.6). */
static void test_bg_position_edge_offset(void **state) {
    (void)state;
    css_style s = css_parse_inline("background-position: right 10px center", 0);
    assert_int_equal(s.bg_pos_x, -10);
    assert_int_equal(s.pct[CSS_PCT_BG_POS_X], 1000);
    assert_int_equal(s.pct[CSS_PCT_BG_POS_Y], 500);
    /* Trailing: positional reading preserved (`left` then y = 10px). */
    css_style l = css_parse_inline("background-position: left 10px", 0);
    assert_int_equal(l.pct[CSS_PCT_BG_POS_X], 0);
    assert_int_equal(l.bg_pos_y, 10);
}

static void test_bg_position_center_by_identity(void **state) {
    (void)state;
    css_style s = css_parse_inline("background-position: center right", 0);
    assert_int_equal(s.pct[CSS_PCT_BG_POS_X], 1000);
    assert_int_equal(s.pct[CSS_PCT_BG_POS_Y], 500);
    /* No regression: center-first still claims x (Backgrounds 4 ordering). */
    css_style c = css_parse_inline("background-position: center 10px", 0);
    assert_int_equal(c.pct[CSS_PCT_BG_POS_X], 500);
    assert_int_equal(c.bg_pos_y, 10);
}

static void test_bg_position_four_value(void **state) {
    (void)state;
    /* `top X right Y`: each offset belongs to its own edge. */
    css_style s = css_parse_inline("background-position: top 5px right 10px", 0);
    assert_int_equal(s.bg_pos_x, -10);
    assert_int_equal(s.pct[CSS_PCT_BG_POS_X], 1000);
    assert_int_equal(s.bg_pos_y, 5);
    assert_int_equal(s.pct[CSS_PCT_BG_POS_Y], 0);
}

static void test_bg_position_collision_drops(void **state) {
    (void)state;
    /* `left right` fight over one axis: the whole declaration drops, so even the
     * y-defaults-to-center tail never runs (Y stays 0, not 500). */
    css_style s = css_parse_inline("background-position: left right", 0);
    assert_int_equal(s.pct[CSS_PCT_BG_POS_X], 0);
    assert_int_equal(s.pct[CSS_PCT_BG_POS_Y], 0);
}

/* repeat(auto-fill, single px-min pattern) -> negative-cols marker (2026-10-09). */
static void test_grid_autofill_marker(void **state) {
    (void)state;
    css_style s = css_parse_inline("grid-template-columns: repeat(auto-fill, minmax(14rem, 1fr))", 0);
    assert_int_equal(s.grid_cols, -224);
    assert_int_equal(s.grid_col_w[0], -100);
    /* Multi-track patterns, fr-min and rows stay dropped (v1 scope). */
    assert_int_equal(css_parse_inline("grid-template-columns: repeat(auto-fill, 100px 1fr)", 0).grid_cols, 0);
    assert_int_equal(css_parse_inline("grid-template-columns: repeat(auto-fill, 1fr)", 0).grid_cols, 0);
    assert_int_equal(css_parse_inline("grid-template-rows: repeat(auto-fill, 100px)", 0).grid_rows, 0);
}

/* @font-face first-name match (spec/webfont.md): the winning font-family's
 * first name against the sheet's @font-face families resolves to its hash. */
static void test_fontface_matches_sheet_face(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("@font-face{font-family:'X';src:url(x.woff);}"
                               "span{font-family:'X',serif;}", 0, &sh), CSS_OK);
    css_element el = el_node("span", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_int_equal(out.fontface, wf_name_hash("X", 1));
    assert_int_equal(out.font_family, CSS_FF_SERIF);
    css_free(sh);
}

static void test_fontface_no_match_is_zero(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("@font-face{font-family:'X';src:url(x.woff);}"
                               "span{font-family:'Y',serif;}", 0, &sh), CSS_OK);
    css_element el = el_node("span", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_int_equal(out.fontface, 0);
    css_free(sh);
}

static void test_fontface_case_insensitive(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("@font-face{font-family:'Oswald';src:url(o.woff);}"
                               "p{font-family:OSWALD;}", 0, &sh), CSS_OK);
    css_element el = el_node("p", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_int_equal(out.fontface, wf_name_hash("Oswald", 6));
    css_free(sh);
}

static void test_fontface_icon_only_family(void **state) {
    (void)state;
    /* An icon font the generic table never heard of still matches by name. */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("@font-face{font-family:'tabler-icons';src:url(t.woff);}"
                               "i{font-family:'tabler-icons';}", 0, &sh), CSS_OK);
    css_element el = el_node("i", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_int_equal(out.fontface, wf_name_hash("tabler-icons", 12));
    css_free(sh);
}

/* The family names share the pool of `content` strings: after the 6000 glyphs of Tabler's sheet
 * every later rule lost its font (jkanime). */
static void test_font_family_after_a_whole_icon_font(void **state) {
    (void)state;
    size_t cap = 512 * 1024, o = 0;
    char *css = (char *)malloc(cap);
    assert_non_null(css);
    o += (size_t)snprintf(css, cap, "@font-face{font-family:'Os';src:url(o.woff2)}");
    for (int i = 0; i < 6000; ++i) {
        o += (size_t)snprintf(css + o, cap - o, ".i%d:before{content:\"g%d\"}", i, i);
        assert_true(o + 128 < cap);
    }
    o += (size_t)snprintf(css + o, cap - o, "h4{font-family:'Os',sans-serif}");
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(css, o, &sh), CSS_OK);
    css_element el = el_node("h4", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_int_equal(out.fontface, wf_name_hash("Os", 2));
    css_free(sh);
    free(css);
}

static void test_fontface_data_url_family_matches(void **state) {
    (void)state;
    /* A data: src exceeds the captured-URL cap, so no src bytes are kept --
     * but the FAMILY still registers: the parent rescans the same bytes and
     * the painter matches by family hash (spec/webfont.md b3b). */
    /* A real embedded font is ~1 MB of base64: far past the captured-URL cap. */
    static char pad[2048];
    memset(pad, 'A', sizeof pad - 1);
    pad[sizeof pad - 1] = '\0';
    char css[4096];
    assert_true((size_t)snprintf(css, sizeof css,
                 "@font-face{font-family:'X';"
                 "src:url(data:font/woff;base64,%s);}"
                 "span{font-family:'X',serif;}", pad) < sizeof css);
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(css, 0, &sh), CSS_OK);
    css_element el = el_node("span", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_int_equal(out.fontface, wf_name_hash("X", 1));
    css_free(sh);
}

static void test_fontface_inline_has_no_sheet(void **state) {
    (void)state;
    /* Inline-only resolve (no sheet): the bucket applies, the hash stays 0. */
    assert_int_equal(css_parse_inline("font-family:'X',serif", 0).font_family,
                     CSS_FF_SERIF);
    assert_int_equal(css_parse_inline("font-family:'X',serif", 0).fontface, 0);
}

static void test_fontface_later_rule_clears(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("@font-face{font-family:'X';src:url(x.woff);}"
                               "span{font-family:'X';}span{font-family:serif;}",
                               0, &sh), CSS_OK);
    css_element el = el_node("span", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_int_equal(out.fontface, 0);
    css_free(sh);
}


/* Named local families (spec/text_shape.md section 7): the cascade keeps the
 * whole normalized font-family list so the painter can resolve it locally. */
static void test_font_list_normalized(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("span{font-family:\"Helvetica  Neue\",  Arial ,sans-serif}"
                               "p{font:14px/1.2 Verdana, 'Geneva'}"
                               "b{font-family:monospace}", 0, &sh), CSS_OK);
    css_element sp = el_node("span", NULL, NULL, 0, NULL);
    assert_string_equal(css_resolve_el(sh, &sp, NULL, 0).font_list,
                        "helvetica neue,arial,sans-serif");
    css_element pp = el_node("p", NULL, NULL, 0, NULL);
    assert_string_equal(css_resolve_el(sh, &pp, NULL, 0).font_list, "verdana,geneva");
    css_element bb = el_node("b", NULL, NULL, 0, NULL);
    assert_string_equal(css_resolve_el(sh, &bb, NULL, 0).font_list, "monospace");
    css_element ii = el_node("i", NULL, NULL, 0, NULL);
    assert_string_equal(css_resolve_el(sh, &ii, NULL, 0).font_list, "");
    css_free(sh);
}

static void test_font_list_inline_and_fontface_first_name(void **state) {
    (void)state;
    assert_string_equal(css_parse_inline("font-family:Arial", 0).font_list, "arial");
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("@font-face{font-family:'X';src:url(x.woff);}"
                               "span{font-family:'X',Arial,serif;}", 0, &sh), CSS_OK);
    css_element el = el_node("span", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_int_equal(out.fontface, wf_name_hash("X", 1));
    assert_string_equal(out.font_list, "x,arial,serif");
    css_free(sh);
}


/* ::placeholder (CSS Pseudo 4 section 4.5) styles the placeholder text, never the
 * input: a floating-label form hides it with opacity:0 (github's sign-up box). */
static void test_placeholder_pseudo_element(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("input::placeholder{opacity:0;color:#ff0000}"
                               "input{color:#00ff00}"
                               "textarea::-webkit-input-placeholder{color:#0000ff}", 0, &sh),
                     CSS_OK);
    css_element in = el_node("input", NULL, NULL, 0, NULL);
    css_style el = css_resolve_el(sh, &in, NULL, 0);
    assert_int_equal(el.color, 0x00ff00);
    assert_int_equal(el.opacity, -1);
    css_style ph = css_resolve_pseudo(sh, &in, CSS_PSEUDO_PLACEHOLDER);
    assert_int_equal(ph.opacity, 0);
    assert_int_equal(ph.color, 0xff0000);
    css_element ta = el_node("textarea", NULL, NULL, 0, NULL);
    assert_int_equal(css_resolve_pseudo(sh, &ta, CSS_PSEUDO_PLACEHOLDER).color, 0x0000ff);
    /* ::before rules do not leak into the placeholder. */
    css_free(sh);
}


/* font-size through calc()/min(): Bootstrap 5's responsive headings are
 * `calc(1.375rem + 1.5vw)`, which the vw rewrite turns into rem + px. A purely
 * absolute result is an absolute size, a purely font-relative one a multiple of the
 * inherited size; a mix is resolved to a length by the cascade. */
static void test_font_size_math_functions(void **state) {
    (void)state;
    css_style a = css_parse_inline("font-size:calc(1.375rem + 15px)", 0);
    assert_int_equal(a.font_scale, 23125);   /* (22 + 15) / 16 */
    assert_int_equal(a.font_abs, 1);
    css_style b = css_parse_inline("font-size:min(140px, 72px)", 0);
    assert_int_equal(b.font_scale, 450 * CSS_FONT_PCT);
    assert_int_equal(b.font_abs, 1);
    css_style c = css_parse_inline("font-size:calc(1.5em)", 0);
    assert_int_equal(c.font_scale, 150 * CSS_FONT_PCT);
    assert_int_equal(c.font_abs, 0);
    css_style d = css_parse_inline("font-size:calc(1em + 2px)", 0);
    assert_int_equal(d.font_scale, 11250);   /* 18px over the initial 16 */
    assert_int_equal(d.font_abs, 1);
}

/* filter: none / unset / grayscale() are valid (Filter Effects 1 section 5: a
 * filter function with no argument takes its default, 1 for grayscale). */
static void test_filter_none_and_default_argument(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("filter:grayscale()", 0).filter_grayscale, 100);
    css_sheet *sh = NULL;
    css_drop_log log = { 0 };
    const char *src = ".a{filter:none}.b{filter:unset}.c{transform:rotate(0)}";
    assert_int_equal(css_parse_logged(src, strlen(src), NULL, NULL, &sh, &log), CSS_OK);
    assert_int_equal((int)log.total, 0);
    css_free(sh);
}


/* Logical borders map to the physical sides (CSS Logical 1 section 6, horizontal-tb
 * LTR, like the logical margins). */
static void test_logical_borders(void **state) {
    (void)state;
    css_style a = css_parse_inline("border-block-end:2px solid #ff0000", 0);
    assert_int_equal(a.border_bottom_width, 2);
    assert_int_equal(a.border_bottom_color, 0xff0000);
    css_style b = css_parse_inline("border-inline-start-width:3px", 0);
    assert_int_equal(b.border_left_width, 3);
    css_style c = css_parse_inline("border-block:1px solid #00ff00", 0);
    assert_int_equal(c.border_top_width, 1);
    assert_int_equal(c.border_bottom_width, 1);
    css_style d = css_parse_inline("border-inline-width:4px 5px", 0);
    assert_int_equal(d.border_left_width, 4);
    assert_int_equal(d.border_right_width, 5);
    assert_int_equal(css_parse_inline("border-block-bogus:1px", 0).border_top_width, CSS_LEN_UNSET);
}


/* SVG paint properties: stroke, stroke-width, fill:none (SVG 2 13.2). */
static void test_svg_stroke_and_fill_none(void **state) {
    (void)state;
    css_style a = css_parse_inline("stroke:#ff0000;stroke-width:2", 0);
    assert_int_equal(a.svg_stroke, 0xff0000);
    assert_int_equal(a.svg_stroke_w, 200);
    css_style b = css_parse_inline("stroke:currentColor;stroke-width:1.5px;fill:none", 0);
    assert_int_equal(b.svg_stroke, CC_COLOR_CURRENT);
    assert_int_equal(b.svg_stroke_w, 150);
    assert_int_equal(b.svg_fill, CSS_SVG_PAINT_NONE);
    assert_int_equal(css_parse_inline("stroke:none", 0).svg_stroke, CSS_SVG_PAINT_NONE);
    assert_int_equal(css_parse_inline("color:red", 0).svg_stroke, -1);
    assert_int_equal(css_parse_inline("stroke-width:-1px", 0).svg_stroke_w, -1);
}


static void test_text_wrap_balance(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("text-wrap:balance", 0).text_balance, 1);
    assert_int_equal(css_parse_inline("text-wrap-style:balance", 0).text_balance, 1);
    assert_int_equal(css_parse_inline("text-wrap:pretty", 0).text_balance, 0);
    assert_int_equal(css_parse_inline("color:red", 0).text_balance, -1);
}


/* Tanda 83: values every engine accepts that the parser used to drop. */
static void test_calc_bare_zero_is_number_under_mul(void **state) {
    (void)state;
    /* Tailwind v4 space-x: calc(calc(<len> * -1) * var(--reverse)), --reverse:0. */
    assert_int_equal(css_parse_inline("margin-left: calc(calc(.25rem * -1) * 0)", 0).margin_left, 0);
    assert_int_equal(css_parse_inline("margin-left: calc(calc(4px * -1) * (1 - 0))", 0).margin_left, -4);
    assert_int_equal(css_parse_inline("margin-left: calc(0 * 5px)", 0).margin_left, 0);
}

static void test_z_index_auto_claims_slot(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("div{z-index:5} .a{z-index:auto}", 0, &sh), CSS_OK);
    const char *cl[] = { "a" };
    assert_int_equal(css_resolve(sh, "div", NULL, cl, 1, NULL, 0).z_index, CSS_LEN_UNSET);
    css_free(sh);
}

static void test_alignment_keywords(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("align-items:normal", 0).align_items, CSS_AK_STRETCH);
    assert_int_equal(css_parse_inline("align-items:safe center", 0).align_items, CSS_AK_CENTER);
    assert_int_equal(css_parse_inline("align-self:self-end", 0).align_self, CSS_AK_END);
    assert_int_equal(css_parse_inline("align-items:first baseline", 0).align_items, CSS_AK_BASELINE);
    assert_int_equal(css_parse_inline("justify-content:left", 0).justify, CSS_JUSTIFY_START);
    assert_int_equal(css_parse_inline("justify-content:right", 0).justify, CSS_JUSTIFY_END);
    assert_int_equal(css_parse_inline("justify-content:unsafe center", 0).justify, CSS_JUSTIFY_CENTER);
}

static void test_layer_lists_take_first(void **state) {
    (void)state;
    css_style s = css_parse_inline("background-repeat:no-repeat,repeat", 0);
    assert_int_equal(s.bg_repeat, CSS_BGR_NO_REPEAT);
    assert_int_equal(css_parse_inline("background-repeat:repeat no-repeat", 0).bg_repeat, CSS_BGR_REPEAT_X);
    assert_int_equal(css_parse_inline("background-size:10px 20px,auto", 0).bg_size_w, 10);
    assert_int_equal(css_parse_inline("transition-property:color,opacity", 0).motion.tprop[1], CMO_G_OPACITY);
}

static void test_easing_functions_map_to_kinds(void **state) {
    (void)state;
    cmo_ease e = css_parse_inline("transition-timing-function:cubic-bezier(.4,0,.2,1)", 0).motion.tease[0];
    assert_int_equal(e.kind, CMO_E_BEZIER);
    assert_float_equal(e.x2, .2, 1e-6);
    e = css_parse_inline("animation-timing-function:steps(1, start)", 0).motion.ease[0];
    assert_int_equal(e.kind, CMO_E_STEPS);
    assert_int_equal(e.jump, CMO_S_START);
    /* x outside [0,1] is no curve: the declaration drops, as if nothing had been declared. */
    assert_int_equal(css_parse_inline("animation-timing-function:cubic-bezier(2,0,1,1)", 0).motion.n[CMO_EASE], 0);
}

static void test_env_resolves_insets(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".a{top:env(safe-area-inset-top);left:env(nope, 7px);"
                               "padding-left:calc(10px + env(safe-area-inset-left))}", 0, &sh), CSS_OK);
    const char *cl[] = { "a" };
    css_style s = css_resolve(sh, "div", NULL, cl, 1, NULL, 0);
    assert_int_equal(s.inset_top, 0);
    assert_int_equal(s.inset_left, 7);
    assert_int_equal(s.pad_left, 10);
    css_free(sh);
}

static void test_flat_3d_transforms(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("transform:scale3d(.75,.5,1)", 0).transform_sx, 75);
    assert_int_equal(css_parse_inline("transform:scale3d(.75,.5,1)", 0).transform_sy, 50);
    assert_int_equal(css_parse_inline("transform:rotate3d(0,0,1,90deg)", 0).transform_rotate, 90);
    assert_int_equal(css_parse_inline("transform:matrix3d(1,0,0,0,0,1,0,0,0,0,1,0,12,0,0,1)", 0).transform_tx, 12);
    assert_int_equal(css_parse_inline("transform:rotate3d(1,0,0,45deg)", 0).transform_tx, CSS_LEN_UNSET);
}

static void test_color_calc_and_angle_hue(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("color:hsl(0deg, 0%, calc(0 * 100%))", 0).color, 0x000000);
    assert_int_equal(css_parse_inline("color:hsl(0, 0%, calc(1 * 100%))", 0).color, 0xffffff);
    assert_int_equal(css_parse_inline("color:rgb(calc(255 / 1) 0 0)", 0).color, 0xff0000);
    assert_int_equal(css_parse_inline("color:hsl(.5turn 100% 50%)", 0).color, 0x00ffff);
    /* The hue triangle has a 120-degree period: 30 is orange, not yellow. */
    assert_int_equal(css_parse_inline("color:hsl(30, 100%, 50%)", 0).color, 0xff8000);
    assert_int_equal(css_parse_inline("color:hsl(210, 100%, 50%)", 0).color, 0x0080ff);
    assert_int_equal(css_parse_inline("color:hsl(0, calc(1px * 2), 50%)", 0).color, -1);
}


static void test_background_shorthand_sets_layer_longhands(void **state) {
    (void)state;
    css_style a = css_parse_inline("background: url(x.svg) no-repeat", 0);
    assert_int_equal(a.bg_repeat, CSS_BGR_NO_REPEAT);
    css_style b = css_parse_inline("background: #fff url(x.png) repeat-x 10px 4px / 20px 8px", 0);
    assert_int_equal(b.bg_repeat, CSS_BGR_REPEAT_X);
    assert_int_equal(b.bg_pos_x, 10);
    assert_int_equal(b.bg_size_w, 20);
    assert_int_equal(b.bg_size_h, 8);
    css_style c = css_parse_inline("background: url(a.png) center/cover no-repeat", 0);
    assert_int_equal(c.bg_repeat, CSS_BGR_NO_REPEAT);
    assert_int_equal(c.bg_size_w, css_parse_inline("background-size:cover", 0).bg_size_w);
    /* An omitted longhand is RESET: a later shorthand undoes an earlier size. */
    css_style d = css_parse_inline("background-size: 5px 5px; background: red", 0);
    assert_int_equal(d.bg_repeat, CSS_BGR_REPEAT);
    assert_int_not_equal(d.bg_size_w, 5);
}


/* A multi-layer `background` paints its FIRST layer (the one background-image keeps):
 * Hacker News' vote arrow is `url("triangle.svg"), linear-gradient(...) no-repeat`. A comma
 * inside a function or a string is not a layer separator. */
static void test_background_shorthand_multi_layer_takes_first(void **state) {
    (void)state;
    css_style a = css_parse_inline(
        "background: url(\"triangle.svg\"), linear-gradient(transparent, transparent) no-repeat", 0);
    assert_string_equal(a.bg_image_url, "triangle.svg");
    css_style b = css_parse_inline("background: url(a.png) no-repeat 3px 4px, url(b.png) repeat-x", 0);
    assert_string_equal(b.bg_image_url, "a.png");
    assert_int_equal(b.bg_repeat, CSS_BGR_NO_REPEAT);
    assert_int_equal(b.bg_pos_x, 3);
    css_style c = css_parse_inline("background: linear-gradient(red, blue), url(b.png)", 0);
    assert_true(c.bg_grad_n >= 2);
    assert_string_equal(c.bg_image_url, "");
    /* Single layer with commas only inside the function: unchanged. */
    css_style d = css_parse_inline("background: rgba(1, 2, 3, 0.5)", 0);
    assert_int_equal(d.background, 0x010203);
}

/* spec/css_bg_layers.md: two layers are painted, each with its own geometry. */
static void test_background_second_layer(void **state) {
    (void)state;
    int g[CSS_MASK_GEO_N];
    css_style a = css_parse_inline("background-image:url(a\\(1\\).png),url(b.png);background-size:67px,contain;"
                                   "background-position:91.5% 90%,0 3px;background-repeat:no-repeat", 0);
    assert_string_equal(a.bg_image_url, "a(1).png");
    assert_string_equal(a.bg_image_url2, "b.png");
    assert_int_equal(a.bg_size_w, 67);
    cbl_resolve(&a, g);
    assert_int_equal(g[CSS_MG_SIZE], CSS_BGS_CONTAIN);
    assert_int_equal(g[CSS_MG_SIZE_W], CSS_LEN_UNSET);
    assert_int_equal(g[CSS_MG_POS_Y], 3);
    assert_int_equal(g[CSS_MG_REPEAT], CSS_BGR_NO_REPEAT);            /* one item: it is for every layer */
    css_style b = css_parse_inline("background:linear-gradient(red,blue),url(b.png) 5px 6px/20px no-repeat #0f0", 0);
    assert_int_equal(b.bg_grad_n, 2);
    assert_string_equal(b.bg_image_url, "");
    assert_string_equal(b.bg_image_url2, "b.png");
    assert_int_equal(b.background, 0x00ff00);
    cbl_resolve(&b, g);
    assert_int_equal(g[CSS_MG_POS_X], 5);
    assert_int_equal(g[CSS_MG_SIZE_W], 20);
    assert_int_equal(b.bg_size_w, CSS_LEN_AUTO == b.bg_size_w ? CSS_LEN_AUTO : CSS_LEN_UNSET);
    css_style c = css_parse_inline("background-image:url(a.png),linear-gradient(red,blue)", 0);
    assert_string_equal(c.bg_image_url, "a.png");
    assert_int_equal(c.bg_grad_n, 2);
    css_style d = css_parse_inline("background-image:none,url(b.png)", 0);
    assert_string_equal(d.bg_image_url, "");
    assert_string_equal(d.bg_image_url2, "b.png");
    /* A later single layer leaves nothing of the second one. */
    css_style e = css_parse_inline("background-image:url(a.png),url(b.png);background-size:1px,2px;"
                                   "background-image:url(c.png);background-size:3px", 0);
    assert_string_equal(e.bg_image_url2, "");
    cbl_resolve(&e, g);
    assert_int_equal(g[CSS_MG_SIZE_W], 3);
}

static void test_mask_image_url_and_geometry(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".i{mask-image:url(data:image/svg+xml;base64,PHN2Zz4=);"
                               "mask-size:75%;mask-position:center;mask-repeat:no-repeat}"
                               ".j{-webkit-mask:url(\"i.svg\") center/contain no-repeat}", 0, &sh), CSS_OK);
    const char *ci[] = { "i" }, *cj[] = { "j" };
    css_style a = css_resolve(sh, "span", NULL, ci, 1, NULL, 0);
    assert_string_equal(a.mask_url, "data:image/svg+xml;base64,PHN2Zz4=");
    assert_true(a.mask_n > 0);
    assert_int_equal(a.mask_geo[CSS_MG_REPEAT], CSS_BGR_NO_REPEAT);
    assert_int_equal(a.mask_geo[CSS_MG_SIZE_WP], 750);
    assert_int_equal(a.mask_geo[CSS_MG_POS_XP], 500);
    assert_int_equal(a.mask_geo[CSS_MG_POS_YP], 500);
    css_style b = css_resolve(sh, "span", NULL, cj, 1, NULL, 0);
    assert_string_equal(b.mask_url, "i.svg");
    assert_int_equal(b.mask_geo[CSS_MG_REPEAT], CSS_BGR_NO_REPEAT);
    assert_int_equal(b.mask_geo[CSS_MG_SIZE], CSS_BGS_CONTAIN);
    css_free(sh);
    /* A quoted inline SVG with parens inside the quotes is ONE url token. */
    css_style c = css_parse_inline("mask-image:url(\"data:image/svg+xml,<svg transform='rotate(4)'/>\")", 0);
    assert_string_equal(c.mask_url, "data:image/svg+xml,<svg transform='rotate(4)'/>");
    /* No mask, no url, default geometry. */
    css_style d = css_parse_inline("color:red", 0);
    assert_string_equal(d.mask_url, "");
    assert_int_equal(d.mask_geo[CSS_MG_SIZE_W], CSS_LEN_UNSET);
}


static void test_container_query_surely_true_applies(void **state) {
    (void)state;
    static const char CSS[] =
        ".a{color:#000}"
        "@container (width<63rem){.a{color:#f00}}"
        "@container card (width>=1280px){.a{color:#00f}}"
        "@container (width<480px){.a{background:#0f0}}"
        "@container (max-width:900px) or (min-width:2px){.a{border-top:1px solid}}"
        "@container (width<70rem){:root{--k:7px}}"
        ".a{padding-left:var(--k);container-type:inline-size;anchor-name:--x}";
    css_media m = { 0, 0, 1000, NULL, NULL, NULL, 0 };
    css_sheet *sh = NULL;
    assert_int_equal(css_parse_media(CSS, sizeof CSS - 1, &m, &sh), CSS_OK);
    const char *cl[] = { "a" };
    css_style st = css_resolve(sh, "div", NULL, cl, 1, NULL, 0);
    assert_int_equal(st.color, 0xff0000);       /* surely true at every width <= 1000 */
    assert_int_not_equal(st.color, 0x0000ff);
    assert_int_equal(st.pad_left, 7);            /* custom properties follow the same gate */
    css_free(sh);
    css_drop items[4];
    css_drop_log log = { items, 4, 0, 0 };
    sh = NULL;
    assert_int_equal(css_parse_logged(".a{container-type:inline-size;container:x/size;"
                                      "anchor-name:--y}", 0, NULL, NULL, &sh, &log), CSS_OK);
    assert_int_equal(log.total, 0);              /* valid, inert: not drops */
    css_free(sh);
}

/* Harmless 3D = identity + stacking context (2026-10-09). */
static void test_transform_z_identity(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("transform: translateZ(0)", 0).transform_tx, 0);
    assert_int_equal(css_parse_inline("-webkit-transform: translateZ(0)", 0).transform_tx, 0);
    assert_int_equal(css_parse_inline("transform: rotateX(0deg)", 0).transform_tx, 0);
    assert_int_equal(css_parse_inline("transform: rotateY(0deg)", 0).transform_tx, 0);
    /* A unitless ZERO is a valid angle in transform functions (CSS Transforms 1
     * `[ <angle> | <zero> ]`; Firefox accepts it): identity, like rotateX(0deg). */
    assert_int_equal(css_parse_inline("transform: rotateX(0)", 0).transform_tx, 0);
    /* Non-zero 3D still drops the whole declaration (fail closed). */
    assert_int_equal(css_parse_inline("transform: rotateX(90deg)", 0).transform_tx, CSS_LEN_UNSET);
    /* perspective() alone projects a flat box onto itself (Transforms 2 12):
     * identity + stacking context, like translateZ(0) -- Firefox keeps it. */
    assert_int_equal(css_parse_inline("transform: perspective(5px)", 0).transform_tx, 0);
}

/* Correct fail-closed locks (2026-10-09): invalid per spec, Firefox drops too. */
static void test_calc_shape_mismatch_drops(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("margin-right: calc((calc(10px * .7) - 2) * -1)", 0).margin_right,
                     CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("height: min(50px,7)", 0).height, CSS_LEN_UNSET);
}

/* ms-box-sizing without the leading dash is not a property (Firefox drops it too). */
static void test_bare_ms_box_sizing_drops(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("ms-box-sizing: border-box", 0).box_sizing, CSS_BOXS_UNSET);
}

/* font without family is invalid (CSS Fonts 3 3.2; Firefox drops it too): lock it. */
static void test_font_without_family_drops(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("font: normal 24px/1.5", 0).font_scale, 0);
    assert_int_equal(css_parse_inline("font: 16px sans-serif", 0).font_scale, 100 * CSS_FONT_PCT);
}

static void test_text_overflow_and_word_break(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("text-overflow:ellipsis", 0).text_overflow, CSS_TO_ELLIPSIS);
    assert_int_equal(css_parse_inline("text-overflow:clip", 0).text_overflow, CSS_TO_CLIP);
    assert_int_equal(css_parse_inline("text-overflow:bogus", 0).text_overflow, CSS_TO_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).text_overflow, CSS_TO_UNSET);

    /* word-break: break-all is the GREEDY mid-line break (fills each line). */
    assert_int_equal(css_parse_inline("word-break:break-all", 0).word_break, CSS_WB_BREAK);
    assert_int_equal(css_parse_inline("word-break:normal", 0).word_break, CSS_WB_NORMAL);
    assert_int_equal(css_parse_inline("word-break:keep-all", 0).word_break, CSS_WB_KEEP_ALL);
    assert_int_equal(css_parse_inline("word-break:bogus", 0).word_break, CSS_WB_UNSET);

    /* overflow-wrap / word-wrap: break-word|anywhere are the LAST-RESORT break: they
     * must resolve to a DISTINCT value from break-all so flow_text only splits a word
     * that cannot fit on a line by itself. word-break:break-word is a deprecated alias
     * for overflow-wrap:break-word (same last-resort semantics). */
    assert_int_equal(css_parse_inline("overflow-wrap:break-word", 0).word_break, CSS_WB_BREAK_WORD);
    assert_int_equal(css_parse_inline("overflow-wrap:anywhere", 0).word_break, CSS_WB_ANYWHERE);
    assert_int_equal(css_parse_inline("overflow-wrap:normal", 0).word_break, CSS_WB_NORMAL);
    assert_int_equal(css_parse_inline("word-wrap:break-word", 0).word_break, CSS_WB_BREAK_WORD);
    assert_int_equal(css_parse_inline("word-break:break-word", 0).word_break, CSS_WB_ANYWHERE);
    assert_int_not_equal(CSS_WB_BREAK, CSS_WB_BREAK_WORD);
    assert_int_equal(css_parse_inline("color:red", 0).word_break, CSS_WB_UNSET);

    /* Inherits like white-space: nearest ancestor wins. */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("p{word-break:break-all}", 24, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).word_break, CSS_WB_BREAK);
    css_free(sh);
}

static void test_box_sizing(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("box-sizing:border-box", 0).box_sizing, CSS_BOXS_BORDER);
    assert_int_equal(css_parse_inline("box-sizing:content-box", 0).box_sizing, CSS_BOXS_CONTENT);
    assert_int_equal(css_parse_inline("box-sizing:padding-box", 0).box_sizing, CSS_BOXS_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).box_sizing, CSS_BOXS_UNSET);
}

static void test_border_shorthand(void **state) {
    (void)state;
    /* border: <width> <style> <color> in any order -> all four sides. */
    css_style s = css_parse_inline("border:2px solid #ff0000", 0);
    assert_int_equal(s.border_top_width, 2);
    assert_int_equal(s.border_right_width, 2);
    assert_int_equal(s.border_bottom_width, 2);
    assert_int_equal(s.border_left_width, 2);
    assert_int_equal(s.border_top_style, CSS_BST_SOLID);
    assert_int_equal(s.border_left_style, CSS_BST_SOLID);
    assert_int_equal(s.border_top_color, 0xff0000);
    assert_int_equal(s.border_bottom_color, 0xff0000);
    /* width keywords + reordered tokens. */
    css_style k = css_parse_inline("border:dashed thick blue", 0);
    assert_int_equal(k.border_top_width, 5);          /* thick */
    assert_int_equal(k.border_top_style, CSS_BST_DASHED);
    assert_int_equal(k.border_top_color, 0x0000ff);
    /* per-side shorthand sets only that side. */
    css_style b = css_parse_inline("border-bottom:1px dotted green", 0);
    assert_int_equal(b.border_bottom_width, 1);
    assert_int_equal(b.border_bottom_style, CSS_BST_DOTTED);
    assert_int_equal(b.border_top_width, CSS_LEN_UNSET);   /* untouched */
    assert_int_equal(b.border_top_style, CSS_BST_UNSET);
    /* omitted longhand stays unset (no initial reset). */
    css_style p = css_parse_inline("border:3px solid", 0);
    assert_int_equal(p.border_top_width, 3);
    assert_int_equal(p.border_top_style, CSS_BST_SOLID);
    assert_int_equal(p.border_top_color, -1);             /* color absent */
}

static void test_border_longhands(void **state) {
    (void)state;
    /* border-width / -style / -color expand 1-4 values (CSS side order). */
    css_style w = css_parse_inline("border-width:1px 2px 3px 4px", 0);
    assert_int_equal(w.border_top_width, 1);  assert_int_equal(w.border_right_width, 2);
    assert_int_equal(w.border_bottom_width, 3); assert_int_equal(w.border_left_width, 4);
    css_style st = css_parse_inline("border-style:solid dashed", 0);
    assert_int_equal(st.border_top_style, CSS_BST_SOLID);
    assert_int_equal(st.border_bottom_style, CSS_BST_SOLID);
    assert_int_equal(st.border_right_style, CSS_BST_DASHED);
    assert_int_equal(st.border_left_style, CSS_BST_DASHED);
    css_style c = css_parse_inline("border-color:red", 0);
    assert_int_equal(c.border_top_color, 0xff0000);
    assert_int_equal(c.border_left_color, 0xff0000);
    /* single per-side longhand. */
    assert_int_equal(css_parse_inline("border-left-width:6px", 0).border_left_width, 6);
    assert_int_equal(css_parse_inline("border-top-style:double", 0).border_top_style, CSS_BST_DOUBLE);
    assert_int_equal(css_parse_inline("border-right-color:#00ff00", 0).border_right_color, 0x00ff00);
    /* radius + fail-closed. */
    assert_int_equal(css_parse_inline("border-radius:8px", 0).border_radius, 8);
    assert_int_equal(css_parse_inline("border-radius:50%", 0).border_radius, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).border_radius, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).border_top_width, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).border_top_color, -1);
}

static void test_box_shadow_and_outline(void **state) {
    (void)state;
    css_style s = css_parse_inline("box-shadow:2px 4px 6px 1px #000000", 0);
    assert_int_equal(s.shadow2_dx, 2);
    assert_int_equal(s.shadow2_dy, 4);
    assert_int_equal(s.shadow2_blur, 6);
    assert_int_equal(s.shadow2_spread, 1);
    assert_int_equal(s.box_shadow_color, 0x000000);
    assert_int_equal(s.box_shadow_inset, 0);
    css_style in = css_parse_inline("box-shadow:inset 1px 2px red", 0);
    assert_int_equal(in.box_shadow_inset, 1);
    assert_int_equal(in.shadow2_dx, 1);
    assert_int_equal(in.box_shadow_color, 0xff0000);
    assert_int_equal(css_parse_inline("box-shadow:none", 0).box_shadow_color, -1);
    assert_int_equal(css_parse_inline("box-shadow:red", 0).box_shadow_inset, -1); /* <2 lengths dropped */
    assert_int_equal(css_parse_inline("box-shadow:url(x)", 0).box_shadow_inset, -1);
    assert_int_equal(css_parse_inline("color:red", 0).box_shadow_inset, -1);
    /* outline (uniform like border). */
    css_style o = css_parse_inline("outline:2px solid blue", 0);
    assert_int_equal(o.outline_width, 2);
    assert_int_equal(o.outline_style, CSS_BST_SOLID);
    assert_int_equal(o.outline_color, 0x0000ff);
    assert_int_equal(css_parse_inline("color:red", 0).outline_width, CSS_LEN_UNSET);
}

/* The UA sheet's heading sizes (HTML Rendering 15.3.6) live in ONE table, and a heading with
 * no author font-size computes to that multiple of its parent. */
static void test_ua_heading_font_size(void **state) {
    (void)state;
    assert_true(fabs(css_ua_heading_em(1) - 2.0) < 1e-9);
    assert_true(fabs(css_ua_heading_em(2) - 1.5) < 1e-9);
    assert_true(fabs(css_ua_heading_em(3) - 1.17) < 1e-9);
    assert_true(fabs(css_ua_heading_em(4) - 1.0) < 1e-9);
    assert_true(fabs(css_ua_heading_em(5) - 0.83) < 1e-9);
    assert_true(fabs(css_ua_heading_em(6) - 0.67) < 1e-9);
    assert_true(fabs(css_ua_heading_em(0) - 1.0) < 1e-9);
    assert_true(fabs(css_ua_heading_em(7) - 1.0) < 1e-9);
    css_style none = { 0 };
    assert_true(fabs(css_computed_font_size_for_tag(&none, 16.0, "h2") - 24.0) < 1e-9);
    assert_true(fabs(css_computed_font_size_for_tag(&none, 16.0, "p") - 16.0) < 1e-9);
    assert_true(fabs(css_computed_font_size_for_tag(&none, 16.0, NULL) - 16.0) < 1e-9);
    assert_true(fabs(css_computed_font_size_for_tag(&none, 16.0, "h7") - 16.0) < 1e-9);
    css_style own = { 0 };
    own.font_scale = 125 * CSS_FONT_PCT;   /* the author declared a size: it replaces the UA's */
    assert_true(fabs(css_computed_font_size_for_tag(&own, 16.0, "h2") - 20.0) < 1e-9);
}

static void test_flex_item(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("flex-grow:2", 0).flex_grow, 200);     /* x100 */
    assert_int_equal(css_parse_inline("flex-grow:0.5", 0).flex_grow, 50);
    assert_int_equal(css_parse_inline("flex-shrink:0", 0).flex_shrink, 0);
    assert_int_equal(css_parse_inline("flex-grow:-1", 0).flex_grow, -1);     /* negative dropped -> unset */
    assert_int_equal(css_parse_inline("flex-basis:120px", 0).flex_basis, 120);
    assert_int_equal(css_parse_inline("flex-basis:auto", 0).flex_basis, CSS_LEN_AUTO);
    assert_int_equal(css_parse_inline("flex-basis:content", 0).flex_basis, CSS_LEN_AUTO);
    assert_int_not_equal(css_parse_inline("flex-basis:10%", 0).flex_basis, CSS_LEN_UNSET);
    /* 10% → -(1000000 + 100) = -1000100 */
    assert_int_equal(css_parse_inline("flex-basis:10%", 0).flex_basis, -1000100);
    /* shorthand. */
    css_style f1 = css_parse_inline("flex:1", 0);
    assert_int_equal(f1.flex_grow, 100); assert_int_equal(f1.flex_shrink, 100);
    assert_int_equal(f1.flex_basis, 0);
    css_style fn = css_parse_inline("flex:none", 0);
    assert_int_equal(fn.flex_grow, 0); assert_int_equal(fn.flex_shrink, 0);
    assert_int_equal(fn.flex_basis, CSS_LEN_AUTO);
    css_style fa = css_parse_inline("flex:auto", 0);
    assert_int_equal(fa.flex_grow, 100); assert_int_equal(fa.flex_basis, CSS_LEN_AUTO);
    css_style fe = css_parse_inline("flex:2 3 10px", 0);
    assert_int_equal(fe.flex_grow, 200); assert_int_equal(fe.flex_shrink, 300);
    assert_int_equal(fe.flex_basis, 10);
    /* CSS Flexbox 7.1.1: the third component is a <'flex-basis'>, and a unitless
     * zero is a valid <length>. `flex:1 1 0` is one of the most common idioms on
     * the web; parsing it as a third flex FACTOR (and dropping the declaration)
     * left the item at its content width instead of growing. */
    css_style fz = css_parse_inline("flex:1 1 0", 0);
    assert_int_equal(fz.flex_grow, 100); assert_int_equal(fz.flex_shrink, 100);
    assert_int_equal(fz.flex_basis, 0);
    css_style fz2 = css_parse_inline("flex:2 0 0", 0);
    assert_int_equal(fz2.flex_grow, 200); assert_int_equal(fz2.flex_shrink, 0);
    assert_int_equal(fz2.flex_basis, 0);
    /* Only zero is unitless-valid: a non-zero third number is not a length, so the
     * declaration stays invalid (fail closed, no invented unit). */
    assert_int_equal(css_parse_inline("flex:1 1 10", 0).flex_basis, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("order:-2", 0).order, -2);
    assert_int_equal(css_parse_inline("order:5", 0).order, 5);
    assert_int_equal(css_parse_inline("color:red", 0).order, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).flex_grow, -1);
    assert_int_equal(css_parse_inline("color:red", 0).flex_basis, CSS_LEN_UNSET);
}

static void test_flex_align(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("align-items:center", 0).align_items, CSS_AK_CENTER);
    assert_int_equal(css_parse_inline("align-items:flex-start", 0).align_items, CSS_AK_START);
    assert_int_equal(css_parse_inline("align-items:stretch", 0).align_items, CSS_AK_STRETCH);
    assert_int_equal(css_parse_inline("align-self:auto", 0).align_self, CSS_AK_AUTO);
    assert_int_equal(css_parse_inline("align-content:space-between", 0).align_content,
                     CSS_AK_SPACE_BETWEEN);
    assert_int_equal(css_parse_inline("justify-items:end", 0).justify_items, CSS_AK_END);
    assert_int_equal(css_parse_inline("flex-direction:column", 0).flex_direction, CSS_FD_COLUMN);
    assert_int_equal(css_parse_inline("flex-direction:column-reverse", 0).flex_direction,
                     CSS_FD_COLUMN_REVERSE);
    assert_int_equal(css_parse_inline("flex-direction:row-reverse", 0).flex_direction,
                     CSS_FD_ROW_REVERSE);
    assert_int_equal(css_parse_inline("flex-wrap:wrap", 0).flex_wrap, CSS_FW_WRAP);
    assert_int_equal(css_parse_inline("flex-wrap:wrap-reverse", 0).flex_wrap, CSS_FW_WRAP_REVERSE);
    assert_int_equal(css_parse_inline("flex-wrap:nowrap", 0).flex_wrap, CSS_FW_NOWRAP);
    assert_int_equal(css_parse_inline("align-items:bogus", 0).align_items, CSS_AK_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).align_items, CSS_AK_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).flex_direction, CSS_FD_UNSET);
}

/**
 * 2009 flexbox `box-orient` drafts as `flex-direction`.
 *
 * Contract: `box-orient` is the 2009 name of the main axis
 * (`horizontal`/`inline-axis` map to row, `vertical`/`block-axis` to column).
 * Vendor spellings reach it through the strip-prefix-and-ask-again rule, so
 * `-webkit-box-orient:vertical` (the `-webkit-line-clamp` idiom axis) stacks
 * vertically. Anything else fails closed.
 */
static void test_box_orient_maps_to_flex_direction(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("box-orient:horizontal", 0).flex_direction,
                     CSS_FD_ROW);
    assert_int_equal(css_parse_inline("box-orient:vertical", 0).flex_direction,
                     CSS_FD_COLUMN);
    assert_int_equal(css_parse_inline("box-orient:inline-axis", 0).flex_direction,
                     CSS_FD_ROW);
    assert_int_equal(css_parse_inline("box-orient:block-axis", 0).flex_direction,
                     CSS_FD_COLUMN);
    assert_int_equal(css_parse_inline("-webkit-box-orient:vertical", 0).flex_direction,
                     CSS_FD_COLUMN);
    assert_int_equal(css_parse_inline("-moz-box-orient:horizontal", 0).flex_direction,
                     CSS_FD_ROW);
    assert_int_equal(css_parse_inline("box-orient:diagonal", 0).flex_direction,
                     CSS_FD_UNSET);
    assert_int_equal(css_parse_inline("box-orient:row", 0).flex_direction,
                     CSS_FD_UNSET);
    assert_int_equal(css_parse_inline("flex-direction:horizontal", 0).flex_direction,
                     CSS_FD_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).flex_direction, CSS_FD_UNSET);
}

/* A CSS-wide keyword that WINS a slot must leave it at its initial value even when
 * a LOSING declaration was applied first (Cascade 5 7.3). Measured on Hugo Stack
 * (andreagrandi.it): `@media(min-width:768px){.flex.on-phone--column{flex-direction:
 * unset}}` kept the earlier `column`, so the sidebar stacked over the posts. */
static void test_wide_keyword_resets_earlier_loser(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".f{flex-direction:column;text-align:right;margin-top:7px}"
                               ".f.g{flex-direction:unset;text-align:inherit}"
                               ".h{margin-top:initial}", 0, &sh), CSS_OK);
    const char *two[] = { "f", "g" };
    css_style r = css_resolve(sh, "div", NULL, two, 2, NULL, 0);
    assert_int_equal(r.flex_direction, CSS_FD_UNSET);
    assert_int_equal(r.text_align, CSS_ALIGN_UNSET);
    assert_int_equal(r.margin_top, 7);            /* untouched slots keep their winner */
    const char *three[] = { "f", "g", "h" };
    r = css_resolve(sh, "div", NULL, three, 3, NULL, 0);
    assert_int_equal(r.margin_top, CSS_LEN_UNSET);  /* later equal-spec `initial` */
    /* An inline wide keyword beats the sheet the same way. */
    const char *one[] = { "f" };
    r = css_resolve(sh, "div", NULL, one, 1, "flex-direction:revert", 0);
    assert_int_equal(r.flex_direction, CSS_FD_UNSET);
    /* A wide keyword that LOSES changes nothing. */
    css_sheet *sh2 = NULL;
    assert_int_equal(css_parse(".f{flex-direction:unset} .f.g{flex-direction:column}", 0, &sh2),
                     CSS_OK);
    r = css_resolve(sh2, "div", NULL, two, 2, NULL, 0);
    assert_int_equal(r.flex_direction, CSS_FD_COLUMN);
    css_free(sh2);
    css_free(sh);
}

/* `[name]` in a track list is a LINE NAME, not a track (CSS Grid 1 7.2). Counting
 * it doubled the column count of every named-line template: animate.style's
 * `[callout] 1fr [sidebar] 250px` laid out as four columns and its 250px sidebar
 * landed in the middle of the page. */
static void test_grid_line_names_are_not_tracks(void **state) {
    (void)state;
    css_style g = css_parse_inline("grid-template-columns:[callout] 1fr [sidebar] 250px", 0);
    assert_int_equal(g.grid_cols, 2);
    assert_int_equal(g.grid_col_w[0], -100);
    assert_int_equal(g.grid_col_w[1], 250);
    g = css_parse_inline("grid-template-columns:[full-start] minmax(1rem,1fr) [main-start] "
                         "600px [main-end] minmax(1rem,1fr) [full-end]", 0);
    assert_int_equal(g.grid_cols, 3);
    assert_int_equal(g.grid_col_w[1], 600);
    g = css_parse_inline("grid-template-columns:[a b] 1fr [c]", 0);
    assert_int_equal(g.grid_cols, 1);
    g = css_parse_inline("grid-template-columns:repeat(2, [x] 1fr [y])", 0);
    assert_int_equal(g.grid_cols, 2);
    assert_int_equal(css_parse_inline("grid-template-rows:[top] auto [mid] 1fr [end]", 0).grid_rows, 2);
    /* names alone are no track list */
    assert_int_equal(css_parse_inline("grid-template-columns:[a]", 0).grid_cols, 0);
    assert_int_equal(css_parse_inline("grid-template-columns:[a 1fr", 0).grid_cols, 0);
}

static void test_grid_extras(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("grid-template-rows:1fr 1fr 1fr", 0).grid_rows, 3);
    assert_int_equal(css_parse_inline("grid-template-rows:none", 0).grid_rows, 0);
    assert_int_equal(css_parse_inline("row-gap:14px", 0).row_gap, 14);
    assert_int_equal(css_parse_inline("color:red", 0).row_gap, -1);
    assert_int_equal(css_parse_inline("grid-auto-flow:column", 0).grid_auto_flow, CSS_GF_COLUMN);
    assert_int_equal(css_parse_inline("grid-auto-flow:row dense", 0).grid_auto_flow, CSS_GF_ROW);
    /* Line placement (spec/grid_areas.md section 6): each side one encoded int. */
    css_style gs = css_parse_inline("grid-column:span 2", 0);
    assert_int_equal(gs.grid_col_start, FX_GL_SPAN_BASE + 2);
    assert_int_equal(gs.grid_col_end, FX_GL_AUTO);
    assert_int_equal(css_parse_inline("grid-row:span 3", 0).grid_row_start, FX_GL_SPAN_BASE + 3);
    gs = css_parse_inline("grid-column:1 / 3", 0);
    assert_int_equal(gs.grid_col_start, 1);
    assert_int_equal(gs.grid_col_end, 3);
    gs = css_parse_inline("grid-column:auto/span 12", 0);
    assert_int_equal(gs.grid_col_start, FX_GL_AUTO);
    assert_int_equal(gs.grid_col_end, FX_GL_SPAN_BASE + 12);
    gs = css_parse_inline("grid-row:1; grid-column-start:2; grid-column-end:-1", 0);
    assert_int_equal(gs.grid_row_start, 1);
    assert_int_equal(gs.grid_row_end, FX_GL_AUTO);
    assert_int_equal(gs.grid_col_start, 2);
    assert_int_equal(gs.grid_col_end, -1);
    gs = css_parse_inline("grid-area:1/2", 0);          /* row-start / column-start */
    assert_int_equal(gs.grid_row_start, 1);
    assert_int_equal(gs.grid_col_start, 2);
    assert_int_equal(gs.grid_row_end, FX_GL_AUTO);
    assert_int_equal(gs.grid_col_end, FX_GL_AUTO);
    gs = css_parse_inline("grid-area:1 / 2 / 3 / span 2", 0);
    assert_int_equal(gs.grid_row_start, 1);
    assert_int_equal(gs.grid_col_start, 2);
    assert_int_equal(gs.grid_row_end, 3);
    assert_int_equal(gs.grid_col_end, FX_GL_SPAN_BASE + 2);
    /* A named line travels as its hash until its grid resolves it (spec/grid_areas.md section 7). */
    assert_true(css_parse_inline("grid-column:main-start/2", 0).grid_col_start >= FX_GL_NAME_BASE);
    assert_int_equal(css_parse_inline("grid-column:main-start/2", 0).grid_col_end, 2);
    assert_int_equal(css_parse_inline("color:red", 0).grid_col_start, FX_GL_AUTO);
    /* The shorthand writes BOTH longhands: a later `span 2` clears an earlier end. */
    {
        css_sheet *gsh = NULL;
        assert_int_equal(css_parse(".a{grid-column:1/3} .a.b{grid-column:span 2}", 0, &gsh),
                         CSS_OK);
        const char *gcls[] = { "a", "b" };
        css_style r = css_resolve(gsh, "div", NULL, gcls, 2, NULL, 0);
        assert_int_equal(r.grid_col_start, FX_GL_SPAN_BASE + 2);
        assert_int_equal(r.grid_col_end, FX_GL_AUTO);
        css_free(gsh);
    }
    /* column-gap still feeds `gap` (unchanged); row-gap is separate. */
    css_style g = css_parse_inline("gap:10px; row-gap:20px", 0);
    assert_int_equal(g.gap, 10);
    assert_int_equal(g.row_gap, 20);
}

static void test_layout_sheet_cascade_and_unset(void **state) {
    (void)state;
    /* A bare element resolves every new layout field to its unset sentinel. */
    css_style u = css_parse_inline("color:red", 0);
    assert_int_equal(u.position, CSS_POS_UNSET);
    assert_int_equal(u.inset_top, CSS_LEN_UNSET);
    assert_int_equal(u.z_index, CSS_LEN_UNSET);
    assert_int_equal(u.box_sizing, CSS_BOXS_UNSET);
    assert_int_equal(u.border_bottom_width, CSS_LEN_UNSET);
    assert_int_equal(u.border_radius, CSS_LEN_UNSET);
    assert_int_equal(u.box_shadow_color, -1);
    assert_int_equal(u.outline_color, -1);
    assert_int_equal(u.flex_grow, -1);
    assert_int_equal(u.flex_basis, CSS_LEN_UNSET);
    assert_int_equal(u.order, CSS_LEN_UNSET);
    assert_int_equal(u.align_items, CSS_AK_UNSET);
    assert_int_equal(u.grid_rows, 0);
    assert_int_equal(u.grid_auto_flow, CSS_GF_UNSET);
    /* Sheet cascade + inline override on a layout property. */
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".card{position:absolute; border:1px solid red; z-index:2}",
                               0, &sh), CSS_OK);
    const char *cls[] = { "card" };
    css_style s = css_resolve(sh, "div", NULL, cls, 1, "z-index:9", 0);
    assert_int_equal(s.position, CSS_POS_ABSOLUTE);     /* from sheet */
    assert_int_equal(s.border_top_width, 1);
    assert_int_equal(s.border_top_style, CSS_BST_SOLID);
    assert_int_equal(s.z_index, 9);                     /* inline wins */
    css_free(sh);
    /* Anti-DoS clamp on a flex factor and span. */
    assert_int_equal(css_parse_inline("flex-grow:99999", 0).flex_grow, CSS_FLEX_FACTOR_MAX);
    assert_int_equal(css_parse_inline("grid-column:span 99999", 0).grid_col_start,
                     FX_GL_SPAN_BASE + CSS_GRID_SPAN_MAX);
}

/* --- Outline longhands (outline-width/outline-style/outline-color) --- */
static void test_inline_outline_longhands(void **state) {
    (void)state;
    /* outline-width */
    assert_int_equal(css_parse_inline("outline-width:2px", 0).outline_width, 2);
    assert_int_equal(css_parse_inline("outline-width:thin", 0).outline_width, 1);
    assert_int_equal(css_parse_inline("outline-width:medium", 0).outline_width, 3);
    assert_int_equal(css_parse_inline("outline-width:thick", 0).outline_width, 5);
    assert_int_equal(css_parse_inline("outline-width:0", 0).outline_width, 0);
    assert_int_equal(css_parse_inline("outline-width:2em", 0).outline_width, 32);
    assert_int_equal(css_parse_inline("outline-width:auto", 0).outline_width, CSS_LEN_UNSET); /* dropped */
    assert_int_equal(css_parse_inline("outline-width:-1px", 0).outline_width, CSS_LEN_UNSET); /* negative dropped */
    /* outline-style */
    assert_int_equal(css_parse_inline("outline-style:solid", 0).outline_style, CSS_BST_SOLID);
    assert_int_equal(css_parse_inline("outline-style:dashed", 0).outline_style, CSS_BST_DASHED);
    assert_int_equal(css_parse_inline("outline-style:dotted", 0).outline_style, CSS_BST_DOTTED);
    assert_int_equal(css_parse_inline("outline-style:double", 0).outline_style, CSS_BST_DOUBLE);
    assert_int_equal(css_parse_inline("outline-style:groove", 0).outline_style, CSS_BST_GROOVE);
    assert_int_equal(css_parse_inline("outline-style:none", 0).outline_style, CSS_BST_NONE);
    assert_int_equal(css_parse_inline("outline-style:ridge", 0).outline_style, CSS_BST_RIDGE);
    assert_int_equal(css_parse_inline("outline-style:inset", 0).outline_style, CSS_BST_INSET);
    assert_int_equal(css_parse_inline("outline-style:outset", 0).outline_style, CSS_BST_OUTSET);
    assert_int_equal(css_parse_inline("outline-style:auto", 0).outline_style, CSS_BST_SOLID); /* CSS UI 4 3.3: the focus ring */
    /* outline-color */
    assert_int_equal(css_parse_inline("outline-color:red", 0).outline_color, 0xFF0000);
    assert_int_equal(css_parse_inline("outline-color:#00FF00", 0).outline_color, 0x00FF00);
    assert_int_equal(css_parse_inline("outline-color:rgba(0,0,255,0.5)", 0).outline_color, 0x0000FF);
    assert_int_equal(css_parse_inline("outline-color:auto", 0).outline_color, -1); /* dropped */
    assert_int_equal(css_parse_inline("color:red", 0).outline_color, -1); /* unset */
}

/* --- border-collapse --- */
static void test_inline_border_collapse(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("border-collapse:collapse", 0).border_collapse, CSS_BCOL_COLLAPSE);
    assert_int_equal(css_parse_inline("border-collapse:separate", 0).border_collapse, CSS_BCOL_SEPARATE);
    assert_int_equal(css_parse_inline("border-collapse:auto", 0).border_collapse, CSS_BCOL_UNSET); /* unknown */
    assert_int_equal(css_parse_inline("color:red", 0).border_collapse, CSS_BCOL_UNSET);
}

/* --- border-spacing --- */
static void test_inline_border_spacing(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("border-spacing:2px", 0).border_spacing, 2);
    assert_int_equal(css_parse_inline("border-spacing:0", 0).border_spacing, 0);
    assert_int_equal(css_parse_inline("border-spacing:1em", 0).border_spacing, 16);
    assert_int_equal(css_parse_inline("border-spacing:10 20", 0).border_spacing, 10); /* first value */
    assert_int_equal(css_parse_inline("border-spacing:auto", 0).border_spacing, CSS_LEN_UNSET); /* dropped */
    assert_int_equal(css_parse_inline("color:red", 0).border_spacing, CSS_LEN_UNSET);
}

/* --- empty-cells --- */
static void test_inline_empty_cells(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("empty-cells:show", 0).empty_cells, CSS_EC_SHOW);
    assert_int_equal(css_parse_inline("empty-cells:hide", 0).empty_cells, CSS_EC_HIDE);
    assert_int_equal(css_parse_inline("empty-cells:auto", 0).empty_cells, CSS_EC_UNSET); /* unknown */
    assert_int_equal(css_parse_inline("color:red", 0).empty_cells, CSS_EC_UNSET);
}

/* --- caption-side --- */
static void test_inline_caption_side(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("caption-side:top", 0).caption_side, CSS_CS_TOP);
    assert_int_equal(css_parse_inline("caption-side:bottom", 0).caption_side, CSS_CS_BOTTOM);
    assert_int_equal(css_parse_inline("caption-side:left", 0).caption_side, CSS_CS_UNSET); /* unknown */
    assert_int_equal(css_parse_inline("color:red", 0).caption_side, CSS_CS_UNSET);
}

/* --- table-layout --- */
static void test_inline_table_layout(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("table-layout:auto", 0).table_layout, CSS_TL_AUTO);
    assert_int_equal(css_parse_inline("table-layout:fixed", 0).table_layout, CSS_TL_FIXED);
    assert_int_equal(css_parse_inline("table-layout:collapse", 0).table_layout, CSS_TL_UNSET); /* unknown */
    assert_int_equal(css_parse_inline("color:red", 0).table_layout, CSS_TL_UNSET);
}

/* --- font-variant --- */
static void test_inline_font_variant(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("font-variant:small-caps", 0).font_variant, CSS_FV_SMALL_CAPS);
    assert_int_equal(css_parse_inline("font-variant:normal", 0).font_variant, CSS_FV_NORMAL);
    assert_int_equal(css_parse_inline("font-variant:all-small-caps", 0).font_variant, CSS_FV_ALL_SMALL_CAPS);
    assert_int_equal(css_parse_inline("font-variant-caps:petite-caps", 0).font_variant, CSS_FV_SMALL_CAPS);
    assert_int_equal(css_parse_inline("font-variant:tabular-nums small-caps", 0).font_variant, CSS_FV_SMALL_CAPS);
    assert_int_equal(css_parse_inline("font-variant:tabular-nums", 0).font_variant, CSS_FV_NORMAL);
    assert_int_equal(css_parse_inline("font-variant:bogus", 0).font_variant, CSS_FV_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).font_variant, CSS_FV_UNSET);
}

/* --- hyphens --- */
static void test_inline_hyphens(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("hyphens:none", 0).hyphens, CSS_HY_NONE);
    assert_int_equal(css_parse_inline("hyphens:manual", 0).hyphens, CSS_HY_MANUAL);
    assert_int_equal(css_parse_inline("hyphens:auto", 0).hyphens, CSS_HY_AUTO);
    assert_int_equal(css_parse_inline("hyphens:all", 0).hyphens, CSS_HY_UNSET); /* unknown */
    assert_int_equal(css_parse_inline("color:red", 0).hyphens, CSS_HY_UNSET);
}

/* --- user-select --- */
static void test_inline_user_select(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("user-select:none", 0).user_select, CSS_US_NONE);
    assert_int_equal(css_parse_inline("user-select:text", 0).user_select, CSS_US_TEXT);
    assert_int_equal(css_parse_inline("user-select:all", 0).user_select, CSS_US_ALL);
    assert_int_equal(css_parse_inline("user-select:auto", 0).user_select, CSS_US_AUTO);
    assert_int_equal(css_parse_inline("user-select:element", 0).user_select, CSS_US_UNSET); /* unknown */
    assert_int_equal(css_parse_inline("color:red", 0).user_select, CSS_US_UNSET);
}

/* --- caret-color --- */
static void test_inline_caret_color(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("caret-color:red", 0).caret_color, 0xFF0000);
    assert_int_equal(css_parse_inline("caret-color:#00FF00", 0).caret_color, 0x00FF00);
    assert_int_equal(css_parse_inline("caret-color:auto", 0).caret_color, CSS_LEN_AUTO);
    assert_int_equal(css_parse_inline("caret-color:blargh", 0).caret_color, -1); /* unknown -> unset */
    assert_int_equal(css_parse_inline("color:red", 0).caret_color, -1);
}

/* --- appearance --- */
static void test_inline_appearance(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("appearance:auto", 0).appearance, CSS_AP_AUTO);
    assert_int_equal(css_parse_inline("appearance:none", 0).appearance, CSS_AP_NONE);
    /* <compat-auto> keywords compute to auto (CSS UI 4 7.2); junk stays unset. */
    assert_int_equal(css_parse_inline("appearance:button", 0).appearance, CSS_AP_AUTO);
    assert_int_equal(css_parse_inline("appearance:bogus", 0).appearance, CSS_AP_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).appearance, CSS_AP_UNSET);
}

/* --- pointer-events --- */
static void test_inline_pointer_events(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("pointer-events:auto", 0).pointer_events, CSS_PE_AUTO);
    assert_int_equal(css_parse_inline("pointer-events:none", 0).pointer_events, CSS_PE_NONE);
    /* The SVG targeting values hit-test like auto on an HTML box; junk is unset. */
    assert_int_equal(css_parse_inline("pointer-events:all", 0).pointer_events, CSS_PE_AUTO);
    assert_int_equal(css_parse_inline("pointer-events:bogus", 0).pointer_events, CSS_PE_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).pointer_events, CSS_PE_UNSET);
}

/* --- Table properties cascade from sheet + inline --- */
static void test_table_sheet_cascade(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("table{border-collapse:collapse;empty-cells:hide;caption-side:bottom;table-layout:fixed}", 0, &sh), CSS_OK);
    css_element el = { .tag = "table", .child_count = -1 };
    css_style s = css_resolve_el(sh, &el, "border-spacing:4px", 0);
    assert_int_equal(s.border_collapse, CSS_BCOL_COLLAPSE);
    assert_int_equal(s.empty_cells, CSS_EC_HIDE);
    assert_int_equal(s.caption_side, CSS_CS_BOTTOM);
    assert_int_equal(s.table_layout, CSS_TL_FIXED);
    assert_int_equal(s.border_spacing, 4);
    css_free(sh);
}

/* --- background longhands + background shorthand fix --- */
static void test_inline_bg_repeat(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("background-repeat:repeat", 0).bg_repeat, CSS_BGR_REPEAT);
    assert_int_equal(css_parse_inline("background-repeat:no-repeat", 0).bg_repeat, CSS_BGR_NO_REPEAT);
    assert_int_equal(css_parse_inline("background-repeat:repeat-x", 0).bg_repeat, CSS_BGR_REPEAT_X);
    assert_int_equal(css_parse_inline("background-repeat:repeat-y", 0).bg_repeat, CSS_BGR_REPEAT_Y);
    assert_int_equal(css_parse_inline("background-repeat:space", 0).bg_repeat, CSS_BGR_SPACE);
    assert_int_equal(css_parse_inline("background-repeat:round", 0).bg_repeat, CSS_BGR_ROUND);
    assert_int_equal(css_parse_inline("background-repeat:stretch", 0).bg_repeat, CSS_BGR_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).bg_repeat, CSS_BGR_UNSET);
}

static void test_inline_bg_size(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("background-size:auto", 0).bg_size, CSS_BGS_AUTO);
    assert_int_equal(css_parse_inline("background-size:cover", 0).bg_size, CSS_BGS_COVER);
    assert_int_equal(css_parse_inline("background-size:contain", 0).bg_size, CSS_BGS_CONTAIN);
    assert_int_equal(css_parse_inline("background-size:100px", 0).bg_size, CSS_BGS_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).bg_size, CSS_BGS_UNSET);
}

static void test_inline_bg_clip_origin_attachment(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("background-clip:border-box", 0).bg_clip, CSS_BGC_BORDER_BOX);
    assert_int_equal(css_parse_inline("background-clip:padding-box", 0).bg_clip, CSS_BGC_PADDING_BOX);
    assert_int_equal(css_parse_inline("background-clip:content-box", 0).bg_clip, CSS_BGC_CONTENT_BOX);
    assert_int_equal(css_parse_inline("background-clip:text", 0).bg_clip, CSS_BGC_TEXT);
    assert_int_equal(css_parse_inline("background-clip:margin-box", 0).bg_clip, CSS_BGC_UNSET);
    assert_int_equal(css_parse_inline("background-origin:padding-box", 0).bg_origin, CSS_BGO_PADDING_BOX);
    assert_int_equal(css_parse_inline("background-origin:border-box", 0).bg_origin, CSS_BGO_BORDER_BOX);
    assert_int_equal(css_parse_inline("background-origin:content-box", 0).bg_origin, CSS_BGO_CONTENT_BOX);
    assert_int_equal(css_parse_inline("background-origin:margin-box", 0).bg_origin, CSS_BGO_UNSET);
    assert_int_equal(css_parse_inline("background-attachment:scroll", 0).bg_attachment, CSS_BGA_SCROLL);
    assert_int_equal(css_parse_inline("background-attachment:fixed", 0).bg_attachment, CSS_BGA_FIXED);
    assert_int_equal(css_parse_inline("background-attachment:local", 0).bg_attachment, CSS_BGA_LOCAL);
    assert_int_equal(css_parse_inline("background-attachment:auto", 0).bg_attachment, CSS_BGA_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).bg_clip, CSS_BGC_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).bg_origin, CSS_BGO_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).bg_attachment, CSS_BGA_UNSET);
}

/* A basic-shape clip-path makes the element a stacking context (CSS Masking 1 3); the engine
 * carries that through the isolation channel. `none` and the legacy visually-hidden rect()
 * clip nothing and leave the channel unset. */
/* What clip_shape.h models travels as its text; `none` and a later shape replace it. */
static void test_inline_clip_path_travels_as_text(void **state) {
    (void)state;
    css_style st = css_parse_inline("clip-path:inset(135% 0 -100%)", 0);
    assert_int_equal(st.isolation, CSS_ISO_ISOLATE);
    assert_string_equal(st.clip_shape, "inset(135% 0 -100%)");
    assert_int_equal(st.clip_top, CSS_LEN_UNSET);
    st = css_parse_inline("clip-path:inset(0);clip-path:none", 0);
    assert_string_equal(st.clip_shape, "");
    st = css_parse_inline("clip-path:inset(0);clip-path:circle(50%)", 0);
    assert_string_equal(st.clip_shape, "circle(50%)");
    st = css_parse_inline("clip-path:polygon(0 0, 1px)", 0);
    assert_string_equal(st.clip_shape, "");
}

static void test_inline_clip_path_forms_stacking_context(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("clip-path:inset(0)", 0).isolation, CSS_ISO_ISOLATE);
    assert_int_equal(css_parse_inline("clip-path: circle(50%)", 0).isolation, CSS_ISO_ISOLATE);
    assert_int_equal(css_parse_inline("clip-path:none", 0).isolation, CSS_ISO_UNSET);
    assert_int_equal(css_parse_inline("clip-path:rect(0 0 0 0)", 0).isolation, CSS_ISO_ISOLATE);
}

static void test_inline_isolation(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("isolation:auto", 0).isolation, CSS_ISO_AUTO);
    assert_int_equal(css_parse_inline("isolation:isolate", 0).isolation, CSS_ISO_ISOLATE);
    assert_int_equal(css_parse_inline("isolation:unset", 0).isolation, CSS_ISO_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).isolation, CSS_ISO_UNSET);
}

static void test_inline_contain(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("contain:none", 0).contain, 0);
    assert_int_equal(css_parse_inline("contain:strict", 0).contain,
        CSS_CONTAIN_SIZE|CSS_CONTAIN_LAYOUT|CSS_CONTAIN_STYLE|CSS_CONTAIN_PAINT);
    assert_int_equal(css_parse_inline("contain:content", 0).contain,
        CSS_CONTAIN_LAYOUT|CSS_CONTAIN_STYLE|CSS_CONTAIN_PAINT);
    assert_int_equal(css_parse_inline("contain:size", 0).contain, CSS_CONTAIN_SIZE);
    assert_int_equal(css_parse_inline("contain:layout style paint", 0).contain,
        CSS_CONTAIN_LAYOUT|CSS_CONTAIN_STYLE|CSS_CONTAIN_PAINT);
    assert_int_equal(css_parse_inline("contain:paint size", 0).contain, CSS_CONTAIN_PAINT|CSS_CONTAIN_SIZE);
    assert_int_equal(css_parse_inline("contain:unknown", 0).contain, 0);
    assert_int_equal(css_parse_inline("color:red", 0).contain, 0);
}

static void test_inline_content_visibility(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("content-visibility:visible", 0).content_visibility, CSS_CV_VISIBLE);
    assert_int_equal(css_parse_inline("content-visibility:auto", 0).content_visibility, CSS_CV_AUTO);
    assert_int_equal(css_parse_inline("content-visibility:hidden", 0).content_visibility, CSS_CV_HIDDEN);
    assert_int_equal(css_parse_inline("content-visibility:show", 0).content_visibility, CSS_CV_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).content_visibility, CSS_CV_UNSET);
}

static void test_inline_image_rendering(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("image-rendering:auto", 0).image_rendering, CSS_IR_AUTO);
    assert_int_equal(css_parse_inline("image-rendering:pixelated", 0).image_rendering, CSS_IR_PIXELATED);
    assert_int_equal(css_parse_inline("image-rendering:crisp-edges", 0).image_rendering, CSS_IR_CRISP_EDGES);
    assert_int_equal(css_parse_inline("image-rendering:optimizeSpeed", 0).image_rendering, CSS_IR_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).image_rendering, CSS_IR_UNSET);
}

static void test_inline_color_scheme(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("color-scheme:normal", 0).color_scheme, CSS_CSH_NORMAL);
    assert_int_equal(css_parse_inline("color-scheme:light", 0).color_scheme, CSS_CSH_LIGHT);
    assert_int_equal(css_parse_inline("color-scheme:dark", 0).color_scheme, CSS_CSH_DARK);
    assert_int_equal(css_parse_inline("color-scheme:light dark", 0).color_scheme, CSS_CSH_BOTH);
    assert_int_equal(css_parse_inline("color-scheme:auto", 0).color_scheme, CSS_CSH_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).color_scheme, CSS_CSH_UNSET);
}

static void test_inline_accent_color(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("accent-color:red", 0).accent_color, 0xFF0000);
    assert_int_equal(css_parse_inline("accent-color:#00FF00", 0).accent_color, 0x00FF00);
    assert_int_equal(css_parse_inline("accent-color:auto", 0).accent_color, CSS_LEN_AUTO);
    assert_int_equal(css_parse_inline("accent-color:blargh", 0).accent_color, -1);
    assert_int_equal(css_parse_inline("color:red", 0).accent_color, -1);
}

static void test_inline_print_forced_adjust(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("print-color-adjust:economy", 0).print_color_adjust, CSS_PCA_ECONOMY);
    assert_int_equal(css_parse_inline("print-color-adjust:exact", 0).print_color_adjust, CSS_PCA_EXACT);
    assert_int_equal(css_parse_inline("print-color-adjust:auto", 0).print_color_adjust, CSS_PCA_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).print_color_adjust, CSS_PCA_UNSET);
    assert_int_equal(css_parse_inline("forced-color-adjust:auto", 0).forced_color_adjust, CSS_FCA_AUTO);
    assert_int_equal(css_parse_inline("forced-color-adjust:none", 0).forced_color_adjust, CSS_FCA_NONE);
    assert_int_equal(css_parse_inline("forced-color-adjust:preserve", 0).forced_color_adjust, CSS_FCA_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).forced_color_adjust, CSS_FCA_UNSET);
}

/* --- Batch C: mix-blend-mode, object-fit, list-style-position, font-*, etc --- */

static void test_inline_mix_blend_mode(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("mix-blend-mode:normal", 0).mix_blend_mode, CSS_MB_NORMAL);
    assert_int_equal(css_parse_inline("mix-blend-mode:multiply", 0).mix_blend_mode, CSS_MB_MULTIPLY);
    assert_int_equal(css_parse_inline("mix-blend-mode:screen", 0).mix_blend_mode, CSS_MB_SCREEN);
    /* Compositing 1 adds `plus-lighter`: the additive blend every glow uses. */
    assert_int_equal(css_parse_inline("mix-blend-mode:plus-lighter", 0).mix_blend_mode, CSS_MB_PLUS_LIGHTER);
    assert_int_equal(css_parse_inline("mix-blend-mode:overlay", 0).mix_blend_mode, CSS_MB_OVERLAY);
    assert_int_equal(css_parse_inline("mix-blend-mode:darken", 0).mix_blend_mode, CSS_MB_DARKEN);
    assert_int_equal(css_parse_inline("mix-blend-mode:lighten", 0).mix_blend_mode, CSS_MB_LIGHTEN);
    assert_int_equal(css_parse_inline("mix-blend-mode:color-dodge", 0).mix_blend_mode, CSS_MB_COLOR_DODGE);
    assert_int_equal(css_parse_inline("mix-blend-mode:color-burn", 0).mix_blend_mode, CSS_MB_COLOR_BURN);
    assert_int_equal(css_parse_inline("mix-blend-mode:difference", 0).mix_blend_mode, CSS_MB_DIFFERENCE);
    assert_int_equal(css_parse_inline("mix-blend-mode:exclusion", 0).mix_blend_mode, CSS_MB_EXCLUSION);
    assert_int_equal(css_parse_inline("mix-blend-mode:hue", 0).mix_blend_mode, CSS_MB_HUE);
    assert_int_equal(css_parse_inline("mix-blend-mode:saturation", 0).mix_blend_mode, CSS_MB_SATURATION);
    assert_int_equal(css_parse_inline("mix-blend-mode:color", 0).mix_blend_mode, CSS_MB_COLOR);
    assert_int_equal(css_parse_inline("mix-blend-mode:luminosity", 0).mix_blend_mode, CSS_MB_LUMINOSITY);
    assert_int_equal(css_parse_inline("mix-blend-mode:hard-light", 0).mix_blend_mode, CSS_MB_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).mix_blend_mode, CSS_MB_UNSET);
}

/* `transform` is one property (CSS Transforms 1 section 6): a later value replaces the whole
 * transform. A surviving rotate(180deg) under `transform: translateX(4px)` drew text upside down. */
static void test_transform_replaces_whole_transform(void **state) {
    (void)state;
    static const char *const later[] = { "translateX(4px)", "translate(4px,0)", "scale(1)", "scaleX(1)",
                                         "skewX(1deg)", "translateZ(0)", "none" };
    for (size_t i = 0; i < sizeof later / sizeof later[0]; ++i) {
        char css[128];
        assert_true((size_t)snprintf(css, sizeof css, ".a{transform:rotate(180deg) translate(10%%,20%%)}#b{transform:%s}",
                                     later[i]) < sizeof css);
        css_sheet *sh = NULL;
        assert_int_equal(css_parse(css, strlen(css), &sh), CSS_OK);
        const char *cls[] = { "a" };
        css_style s = css_resolve(sh, "div", "b", cls, 1, NULL, 0);
        if (s.transform_rotate != CSS_LEN_UNSET && s.transform_rotate != 0) fail_msg("%s kept the turn", later[i]);
        assert_int_equal(s.pct[CSS_PCT_TRANSLATE_Y], 0);
        css_free(sh);
    }
}

/* The individual properties multiply with `transform` (CSS Transforms 2 section 3), whichever rule
 * or order they come in, and `none` clears only its own. */
static void test_individual_transforms_compose(void **state) {
    (void)state;
    css_style s = css_parse_inline("rotate:180deg;transform:rotate(180deg)", 0);
    assert_int_equal(((s.transform_rotate % 360) + 360) % 360, 0);
    s = css_parse_inline("rotate:180deg;transform:translate(10px,10%)", 0);
    assert_int_equal(abs(s.transform_rotate), 180);
    assert_int_equal(s.transform_tx, -10);
    assert_int_equal(s.pct[CSS_PCT_TRANSLATE_Y], -100);
    s = css_parse_inline("transform:scale(2);translate:5px 6px;scale:.5", 0);
    assert_int_equal(s.transform_sx, 100);
    assert_int_equal(s.transform_sy, 100);
    assert_int_equal(s.transform_tx, 5);
    assert_int_equal(s.transform_ty, 6);
    s = css_parse_inline("transform:rotate(30deg);rotate:9deg;rotate:none", 0);
    assert_int_equal(s.transform_rotate, 30);
    s = css_parse_inline("translate:-50% 0;rotate:45deg", 0);
    assert_int_equal(s.pct[CSS_PCT_TRANSLATE_X], -500);
    assert_int_equal(s.transform_rotate, 45);
    s = css_parse_inline("scale:0;transform:rotate(5deg)", 0);
    assert_int_equal(s.transform_sx, 0);
}

/* transform (M1.2, 2D translate only). */
static void test_inline_transform_translate(void **state) {
    (void)state;
    css_style s;

    s = css_parse_inline("transform:translate(10px,20px)", 0);
    assert_int_equal(s.transform_tx, 10);
    assert_int_equal(s.transform_ty, 20);

    s = css_parse_inline("transform:translate(10px)", 0); /* y defaults to 0 */
    assert_int_equal(s.transform_tx, 10);
    assert_int_equal(s.transform_ty, 0);

    s = css_parse_inline("transform:translateX(-15px)", 0);
    assert_int_equal(s.transform_tx, -15);
    assert_int_equal(s.transform_ty, CSS_LEN_UNSET);

    s = css_parse_inline("transform:translateY(7px)", 0);
    assert_int_equal(s.transform_tx, CSS_LEN_UNSET);
    assert_int_equal(s.transform_ty, 7);

    s = css_parse_inline("transform:translate(0,0)", 0); /* explicit zero still "set" */
    assert_int_equal(s.transform_tx, 0);
    assert_int_equal(s.transform_ty, 0);

    /* `none` is the INITIAL value, not a malformed one: it is how a rule cancels a
     * transform an earlier rule applied, so it must claim its cascade slots and
     * write the identity. Dropping it left the earlier transform in place. */
    s = css_parse_inline("transform:rotate(9deg) translate(-50%,4px);transform:none", 0);
    assert_int_equal(s.transform_tx, CSS_LEN_UNSET);
    assert_int_equal(s.transform_ty, CSS_LEN_UNSET);
    assert_int_equal(s.pct[CSS_PCT_TRANSLATE_X], 0);
    assert_int_equal(s.transform_sx, CSS_LEN_UNSET);
    assert_int_equal(s.transform_rotate, CSS_LEN_UNSET);
    assert_int_equal(s.transform_skx, CSS_LEN_UNSET);

    /* Unsupported/malformed still fails closed, never a half-applied transform. */
    s = css_parse_inline("transform:translate(10%,10%)", 0); /* % rides the pct half */
    assert_int_equal(s.transform_tx, CSS_LEN_UNSET);
    /* Function lists compose in order (CSS Transforms 1 3). */
    s = css_parse_inline("transform:translateX(1px) translateY(2px)", 0);
    assert_int_equal(s.transform_tx, 1);
    assert_int_equal(s.transform_ty, 2);
    s = css_parse_inline("transform:translate(10px,20px,30px)", 0); /* too many args */
    assert_int_equal(s.transform_tx, CSS_LEN_UNSET);
    s = css_parse_inline("color:red", 0);
    assert_int_equal(s.transform_tx, CSS_LEN_UNSET);
    assert_int_equal(s.transform_ty, CSS_LEN_UNSET);
}

/* transform: scale()/scaleX()/scaleY() (M1.2b), percent-of-identity ints. */
static void test_inline_transform_scale(void **state) {
    (void)state;
    css_style s;

    s = css_parse_inline("transform:scale(2)", 0); /* scale(sx) means scale(sx,sx) */
    assert_int_equal(s.transform_sx, 200);
    assert_int_equal(s.transform_sy, 200);

    s = css_parse_inline("transform:scale(1.5,0.5)", 0);
    assert_int_equal(s.transform_sx, 150);
    assert_int_equal(s.transform_sy, 50);

    s = css_parse_inline("transform:scaleX(0.8)", 0);
    assert_int_equal(s.transform_sx, 80);
    assert_int_equal(s.transform_sy, CSS_LEN_UNSET);

    s = css_parse_inline("transform:scaleY(1.25)", 0);
    assert_int_equal(s.transform_sx, CSS_LEN_UNSET);
    assert_int_equal(s.transform_sy, 125);

    s = css_parse_inline("transform:scale(-1)", 0); /* mirror: negative is valid */
    assert_int_equal(s.transform_sx, -100);
    assert_int_equal(s.transform_sy, -100);

    s = css_parse_inline("transform:scale(1)", 0); /* explicit identity still "set" */
    assert_int_equal(s.transform_sx, 100);
    assert_int_equal(s.transform_sy, 100);

    /* Unsupported/malformed: fails closed. */
    s = css_parse_inline("transform:scale(50%)", 0);   /* % unsupported for scale */
    assert_int_equal(s.transform_sx, CSS_LEN_UNSET);
    s = css_parse_inline("transform:scale()", 0);
    assert_int_equal(s.transform_sx, CSS_LEN_UNSET);
    s = css_parse_inline("transform:scaleX(1) scaleY(2)", 0); /* list composes */
    assert_int_equal(s.transform_sx, 100);
    assert_int_equal(s.transform_sy, 200);
}

/* transform: rotate() (M1.2b), <angle> in any unit (CSS Values 4 6.1),
 * fractional allowed, rounded to whole degrees for the int slot. */
static void test_inline_transform_rotate(void **state) {
    (void)state;
    css_style s;

    s = css_parse_inline("transform:rotate(45deg)", 0);
    assert_int_equal(s.transform_rotate, 45);

    s = css_parse_inline("transform:rotate(-90deg)", 0);
    assert_int_equal(s.transform_rotate, -90);

    s = css_parse_inline("transform:rotate(0deg)", 0); /* explicit zero still "set" */
    assert_int_equal(s.transform_rotate, 0);

    s = css_parse_inline("transform:rotate(720deg)", 0); /* not normalized mod 360 */
    assert_int_equal(s.transform_rotate, 720);

    /* Unsupported/malformed: fails closed (unitless is not an angle). */
    s = css_parse_inline("transform:rotate(1.5deg)", 0);
    assert_int_equal(s.transform_rotate, 2);
    s = css_parse_inline("transform:rotate(0.5turn)", 0);
    assert_int_equal(s.transform_rotate, 180);
    s = css_parse_inline("transform:rotate(1rad)", 0);
    assert_int_equal(s.transform_rotate, 57);
    s = css_parse_inline("transform:rotate(45)", 0); /* unitless: invalid */
    assert_int_equal(s.transform_rotate, CSS_LEN_UNSET);
}

/* transform: skew()/skewX()/skewY() (M1.2c), <angle> like rotate().
 * skew(a) means skew(a, 0) -- like translate(x), both slots emitted;
 * skewX/skewY emit only their axis. */
static void test_inline_transform_skew(void **state) {
    (void)state;
    css_style s;

    s = css_parse_inline("transform:skew(20deg)", 0);
    assert_int_equal(s.transform_skx, 20);
    assert_int_equal(s.transform_sky, 0);

    s = css_parse_inline("transform:skew(-10deg, 5deg)", 0);
    assert_int_equal(s.transform_skx, -10);
    assert_int_equal(s.transform_sky, 5);

    s = css_parse_inline("transform:skewX(15deg)", 0);
    assert_int_equal(s.transform_skx, 15);
    assert_int_equal(s.transform_sky, CSS_LEN_UNSET);

    s = css_parse_inline("transform:skewY(-8deg)", 0);
    assert_int_equal(s.transform_skx, CSS_LEN_UNSET);
    assert_int_equal(s.transform_sky, -8);

    /* Unsupported/malformed: fails closed, never half-applied. */
    s = css_parse_inline("transform:skew(0.5turn)", 0);
    assert_int_equal(s.transform_skx, 180);
    s = css_parse_inline("transform:skew(10)", 0);
    assert_int_equal(s.transform_skx, CSS_LEN_UNSET);
    s = css_parse_inline("transform:skewX(10deg) skewY(2deg)", 0); /* list composes */
    assert_int_equal(s.transform_skx, 10);
    assert_int_equal(s.transform_sky, 2);
    s = css_parse_inline("color:red", 0);
    assert_int_equal(s.transform_skx, CSS_LEN_UNSET);
    assert_int_equal(s.transform_sky, CSS_LEN_UNSET);
}

/* transform: matrix(a,b,c,d,e,f) (M1.2c): QR-decomposed at parse time into the
 * existing independent slots (translate/rotate/scale/skewX), rounded to each
 * slot's integer resolution. Singular matrices fail closed. */
static void test_inline_transform_matrix_decomposes(void **state) {
    (void)state;
    css_style s;

    s = css_parse_inline("transform:matrix(1,0,0,1,50,20)", 0); /* pure translate */
    assert_int_equal(s.transform_tx, 50);
    assert_int_equal(s.transform_ty, 20);
    assert_int_equal(s.transform_sx, 100);
    assert_int_equal(s.transform_sy, 100);
    assert_int_equal(s.transform_rotate, 0);
    assert_int_equal(s.transform_skx, 0);
    assert_int_equal(s.transform_sky, 0);

    s = css_parse_inline("transform:matrix(0,1,-1,0,0,0)", 0); /* rotate(90deg) */
    assert_int_equal(s.transform_rotate, 90);
    assert_int_equal(s.transform_sx, 100);
    assert_int_equal(s.transform_sy, 100);
    assert_int_equal(s.transform_skx, 0);

    s = css_parse_inline("transform:matrix(2,0,0,3,0,0)", 0); /* scale(2,3) */
    assert_int_equal(s.transform_sx, 200);
    assert_int_equal(s.transform_sy, 300);
    assert_int_equal(s.transform_rotate, 0);

    s = css_parse_inline("transform:matrix(1,0,1,1,0,0)", 0); /* shear: skewX(45deg) */
    assert_int_equal(s.transform_skx, 45);
    assert_int_equal(s.transform_sx, 100);
    assert_int_equal(s.transform_sy, 100);

    /* Singular / malformed: fails closed, nothing emitted. */
    s = css_parse_inline("transform:matrix(0,0,0,0,0,0)", 0);
    assert_int_equal(s.transform_tx, CSS_LEN_UNSET);
    assert_int_equal(s.transform_sx, CSS_LEN_UNSET);
    s = css_parse_inline("transform:matrix(1,0,0,1,0)", 0); /* 5 args */
    assert_int_equal(s.transform_tx, CSS_LEN_UNSET);
    s = css_parse_inline("transform:matrix(1,0,0,1,0,0,0)", 0); /* 7 args */
    assert_int_equal(s.transform_tx, CSS_LEN_UNSET);
    s = css_parse_inline("transform:matrix(1,0,junk,1,0,0)", 0);
    assert_int_equal(s.transform_tx, CSS_LEN_UNSET);
}

/* transform-origin (M1.2c): keywords + percentages into percent slots; unset
 * means the CSS default 50% 50% (box center). px lengths fail closed (v1). */
static void test_transform_origin(void **state) {
    (void)state;
    css_style s;

    s = css_parse_inline("transform-origin: top left", 0);
    assert_int_equal(s.transform_ox, 0);
    assert_int_equal(s.transform_oy, 0);

    s = css_parse_inline("transform-origin: 25% 75%", 0);
    assert_int_equal(s.transform_ox, 25);
    assert_int_equal(s.transform_oy, 75);

    s = css_parse_inline("transform-origin: left", 0); /* one value: y = center */
    assert_int_equal(s.transform_ox, 0);
    assert_int_equal(s.transform_oy, 50);

    s = css_parse_inline("transform-origin: bottom", 0); /* y-keyword alone */
    assert_int_equal(s.transform_ox, 50);
    assert_int_equal(s.transform_oy, 100);

    s = css_parse_inline("transform-origin: right bottom", 0);
    assert_int_equal(s.transform_ox, 100);
    assert_int_equal(s.transform_oy, 100);

    s = css_parse_inline("transform-origin: center", 0);
    assert_int_equal(s.transform_ox, 50);
    assert_int_equal(s.transform_oy, 50);

    /* px lengths and junk fail closed (both slots stay unset). */
    s = css_parse_inline("transform-origin: 10px 20px", 0);
    assert_int_equal(s.transform_ox, CSS_LEN_UNSET);
    assert_int_equal(s.transform_oy, CSS_LEN_UNSET);
    s = css_parse_inline("transform-origin: junk", 0);
    assert_int_equal(s.transform_ox, CSS_LEN_UNSET);
    s = css_parse_inline("color:red", 0);
    assert_int_equal(s.transform_ox, CSS_LEN_UNSET);
    assert_int_equal(s.transform_oy, CSS_LEN_UNSET);
}

/* A tilt without perspective is a scale of the other axis; edge-on it renders nothing; past it the
 * identity, which still replaces a weaker transform. An invalid var() is `unset`, not a dropped
 * declaration (CSS Variables 1 section 3). */
static void test_transform_tilt_and_invalid_var(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("transform:rotateX(60deg)", 0).transform_sy, 50);
    assert_int_equal(css_parse_inline("transform:rotateY(60deg)", 0).transform_sx, 50);
    assert_int_equal(css_parse_inline("transform:rotateX(90deg)", 0).transform_sy, 0);
    css_style s = css_parse_inline("transform:rotate(180deg);transform:rotateX(180deg)", 0);
    assert_int_equal(s.transform_rotate, CSS_LEN_UNSET);
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".a{transform:rotate(180deg)}#b{transform:var(--nope)}", 0, &sh), CSS_OK);
    const char *cls[] = { "a" };
    s = css_resolve(sh, "div", "b", cls, 1, NULL, 0);
    assert_int_equal(s.transform_rotate, CSS_LEN_UNSET);
    s = css_resolve(sh, "div", "c", cls, 1, "--x:1;transform:var(--nope)", 0);
    assert_int_equal(s.transform_rotate, CSS_LEN_UNSET);
    css_free(sh);
}

/* text-underline-offset (Text Decoration 4 section 3): `auto` or a length, negative allowed; it
 * is inherited like the rest of the decoration set (page_view merges it), so the style only
 * records what was declared. */
static void test_inline_text_underline_offset(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("color:red", 0).text_underline_offset, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("text-underline-offset:3px", 0).text_underline_offset, 3);
    assert_int_equal(css_parse_inline("text-underline-offset:-2px", 0).text_underline_offset, -2);
    assert_int_equal(css_parse_inline("text-underline-offset:0", 0).text_underline_offset, 0);
    assert_int_equal(css_parse_inline("text-underline-offset:auto", 0).text_underline_offset,
                     CSS_LEN_AUTO);
    assert_int_equal(css_parse_inline("text-underline-offset:0.5em", 0).text_underline_offset, 8);
    assert_int_equal(css_parse_inline("text-underline-offset:bogus", 0).text_underline_offset,
                     CSS_LEN_UNSET);
}

/* scroll-margin / scroll-padding (Scroll Snap 1 4.1, spec/scroll_req.md 3): only the block
 * sides travel; the shorthands expand like margin/padding; padding is non-negative, `auto`
 * is its initial value, a percentage is a drop (no scrollport in the cascade). */
static void test_inline_scroll_margin_padding(void **state) {
    (void)state;
    css_style s = css_parse_inline("color:red", 0);
    assert_int_equal(s.scroll_margin_top, CSS_LEN_UNSET);
    assert_int_equal(s.scroll_pad_top, CSS_LEN_UNSET);
    s = css_parse_inline("scroll-margin-top:16px;scroll-margin-bottom:-4px", 0);
    assert_int_equal(s.scroll_margin_top, 16);
    assert_int_equal(s.scroll_margin_bottom, -4);
    s = css_parse_inline("scroll-margin:10px 3px 20px", 0);
    assert_int_equal(s.scroll_margin_top, 10);
    assert_int_equal(s.scroll_margin_bottom, 20);
    s = css_parse_inline("scroll-margin:7px", 0);
    assert_int_equal(s.scroll_margin_top, 7);
    assert_int_equal(s.scroll_margin_bottom, 7);
    s = css_parse_inline("scroll-margin-block:1px 2px", 0);
    assert_int_equal(s.scroll_margin_top, 1);
    assert_int_equal(s.scroll_margin_bottom, 2);
    s = css_parse_inline("scroll-margin-top:1em", 0);
    assert_int_equal(s.scroll_margin_top, 16);
    s = css_parse_inline("scroll-padding-top:80px;scroll-padding-bottom:auto", 0);
    assert_int_equal(s.scroll_pad_top, 80);
    assert_int_equal(s.scroll_pad_bottom, CSS_LEN_UNSET);
    s = css_parse_inline("scroll-padding:5px 0", 0);
    assert_int_equal(s.scroll_pad_top, 5);
    assert_int_equal(s.scroll_pad_bottom, 5);
    s = css_parse_inline("scroll-padding-block-start:calc(60px + 1rem)", 0);
    assert_int_equal(s.scroll_pad_top, 76);
    s = css_parse_inline("scroll-padding-top:-5px", 0);
    assert_int_equal(s.scroll_pad_top, CSS_LEN_UNSET);
    s = css_parse_inline("scroll-padding-top:10%", 0);
    assert_int_equal(s.scroll_pad_top, CSS_LEN_UNSET);
}

/* object-position (CSS Images 3 5.4): keywords and percentages, one or two values,
 * either axis order; packed as ((x_pm+1)<<16)|(y_pm+1), 0 = not declared. */
static void test_inline_object_position(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("color:red", 0).object_pos, 0);
    assert_int_equal(css_parse_inline("object-position:center", 0).object_pos,
                     CSS_OBJPOS_PACK(500, 500));
    assert_int_equal(css_parse_inline("object-position:left top", 0).object_pos,
                     CSS_OBJPOS_PACK(0, 0));
    assert_int_equal(css_parse_inline("object-position:top", 0).object_pos,
                     CSS_OBJPOS_PACK(500, 0));
    assert_int_equal(css_parse_inline("object-position:bottom right", 0).object_pos,
                     CSS_OBJPOS_PACK(1000, 1000));
    assert_int_equal(css_parse_inline("object-position:50% 20%", 0).object_pos,
                     CSS_OBJPOS_PACK(500, 200));
    assert_int_equal(css_parse_inline("object-position:25%", 0).object_pos,
                     CSS_OBJPOS_PACK(250, 500));
    assert_int_equal(css_parse_inline("object-position:left 10px", 0).object_pos, 0);
    assert_int_equal(css_parse_inline("object-position:top left", 0).object_pos,
                     CSS_OBJPOS_PACK(0, 0));
    assert_int_equal(css_parse_inline("object-position:left right", 0).object_pos, 0);
}

static void test_inline_object_fit(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("object-fit:fill", 0).object_fit, CSS_OFI_FILL);
    assert_int_equal(css_parse_inline("object-fit:contain", 0).object_fit, CSS_OFI_CONTAIN);
    assert_int_equal(css_parse_inline("object-fit:cover", 0).object_fit, CSS_OFI_COVER);
    assert_int_equal(css_parse_inline("object-fit:none", 0).object_fit, CSS_OFI_NONE);
    assert_int_equal(css_parse_inline("object-fit:scale-down", 0).object_fit, CSS_OFI_SCALE_DOWN);
    assert_int_equal(css_parse_inline("object-fit:auto", 0).object_fit, CSS_OFI_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).object_fit, CSS_OFI_UNSET);
}

static void test_inline_list_style_pos(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("list-style-position:inside", 0).list_style_pos, CSS_LP_INSIDE);
    assert_int_equal(css_parse_inline("list-style-position:outside", 0).list_style_pos, CSS_LP_OUTSIDE);
    assert_int_equal(css_parse_inline("list-style-position:auto", 0).list_style_pos, CSS_LP_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).list_style_pos, CSS_LP_UNSET);
}

static void test_inline_font_kerning(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("font-kerning:auto", 0).font_kerning, CSS_FK_AUTO);
    assert_int_equal(css_parse_inline("font-kerning:normal", 0).font_kerning, CSS_FK_NORMAL);
    assert_int_equal(css_parse_inline("font-kerning:none", 0).font_kerning, CSS_FK_NONE);
    assert_int_equal(css_parse_inline("font-kerning:initial", 0).font_kerning, CSS_FK_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).font_kerning, CSS_FK_UNSET);
}

static void test_inline_text_rendering(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("text-rendering:auto", 0).text_rendering, CSS_TR_AUTO);
    assert_int_equal(css_parse_inline("text-rendering:optimizeSpeed", 0).text_rendering, CSS_TR_OPTIMIZE_SPEED);
    assert_int_equal(css_parse_inline("text-rendering:optimizeLegibility", 0).text_rendering, CSS_TR_OPTIMIZE_LEGIBILITY);
    assert_int_equal(css_parse_inline("text-rendering:geometricPrecision", 0).text_rendering, CSS_TR_GEOMETRIC_PRECISION);
    assert_int_equal(css_parse_inline("text-rendering:optimizeQuality", 0).text_rendering, CSS_TR_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).text_rendering, CSS_TR_UNSET);
}

static void test_inline_font_stretch(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("font-stretch:normal", 0).font_stretch, CSS_FS_NORMAL);
    assert_int_equal(css_parse_inline("font-stretch:condensed", 0).font_stretch, CSS_FS_CONDENSED);
    assert_int_equal(css_parse_inline("font-stretch:expanded", 0).font_stretch, CSS_FS_EXPANDED);
    assert_int_equal(css_parse_inline("font-stretch:ultra-condensed", 0).font_stretch, CSS_FS_ULTRA_CONDENSED);
    assert_int_equal(css_parse_inline("font-stretch:extra-condensed", 0).font_stretch, CSS_FS_EXTRA_CONDENSED);
    assert_int_equal(css_parse_inline("font-stretch:semi-condensed", 0).font_stretch, CSS_FS_SEMI_CONDENSED);
    assert_int_equal(css_parse_inline("font-stretch:semi-expanded", 0).font_stretch, CSS_FS_SEMI_EXPANDED);
    assert_int_equal(css_parse_inline("font-stretch:extra-expanded", 0).font_stretch, CSS_FS_EXTRA_EXPANDED);
    assert_int_equal(css_parse_inline("font-stretch:ultra-expanded", 0).font_stretch, CSS_FS_ULTRA_EXPANDED);
    assert_int_equal(css_parse_inline("font-stretch:oblique", 0).font_stretch, CSS_FS_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).font_stretch, CSS_FS_UNSET);
}

static void test_inline_resize(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("resize:none", 0).resize, CSS_RS_NONE);
    assert_int_equal(css_parse_inline("resize:both", 0).resize, CSS_RS_BOTH);
    assert_int_equal(css_parse_inline("resize:horizontal", 0).resize, CSS_RS_HORIZONTAL);
    assert_int_equal(css_parse_inline("resize:vertical", 0).resize, CSS_RS_VERTICAL);
    assert_int_equal(css_parse_inline("resize:auto", 0).resize, CSS_RS_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).resize, CSS_RS_UNSET);
}

static void test_inline_scroll_behavior(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("scroll-behavior:auto", 0).scroll_behavior, CSS_SB_AUTO);
    assert_int_equal(css_parse_inline("scroll-behavior:smooth", 0).scroll_behavior, CSS_SB_SMOOTH);
    assert_int_equal(css_parse_inline("scroll-behavior:instant", 0).scroll_behavior, CSS_SB_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).scroll_behavior, CSS_SB_UNSET);
}

static void test_inline_touch_action(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("touch-action:auto", 0).touch_action, CSS_TA_AUTO);
    assert_int_equal(css_parse_inline("touch-action:none", 0).touch_action, CSS_TA_NONE);
    assert_int_equal(css_parse_inline("touch-action:manipulation", 0).touch_action, CSS_TA_MANIPULATION);
    assert_int_equal(css_parse_inline("touch-action:pan-x", 0).touch_action, CSS_TA_AUTO);
    assert_int_equal(css_parse_inline("touch-action:pan-y", 0).touch_action, CSS_TA_AUTO);
    assert_int_equal(css_parse_inline("touch-action:pan-left", 0).touch_action, CSS_TA_AUTO);
    assert_int_equal(css_parse_inline("touch-action:pinch-zoom", 0).touch_action, CSS_TA_AUTO);
    assert_int_equal(css_parse_inline("color:red", 0).touch_action, CSS_TA_UNSET);
}

static void test_inline_overscroll_behavior(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("overscroll-behavior:auto", 0).overscroll_behavior, CSS_OS_AUTO);
    assert_int_equal(css_parse_inline("overscroll-behavior:contain", 0).overscroll_behavior, CSS_OS_CONTAIN);
    assert_int_equal(css_parse_inline("overscroll-behavior:none", 0).overscroll_behavior, CSS_OS_NONE);
    assert_int_equal(css_parse_inline("overscroll-behavior:scroll", 0).overscroll_behavior, CSS_OS_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).overscroll_behavior, CSS_OS_UNSET);
}

static void test_inline_backface_visibility(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("backface-visibility:visible", 0).backface_visibility, CSS_BF_VISIBLE);
    assert_int_equal(css_parse_inline("backface-visibility:hidden", 0).backface_visibility, CSS_BF_HIDDEN);
    assert_int_equal(css_parse_inline("backface-visibility:auto", 0).backface_visibility, CSS_BF_UNSET);
    assert_int_equal(css_parse_inline("color:red", 0).backface_visibility, CSS_BF_UNSET);
}

/* --- Math functions min()/max()/clamp() (2026-07-10) --- */
static void test_math_min_max_top_level(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("width:min(600px, 40em)", 0).width, 600);
    assert_int_equal(css_parse_inline("width:max(600px, 40em)", 0).width, 640);
    assert_int_equal(css_parse_inline("margin-left:min(10px)", 0).margin_left, 10);
    /* mixing a length with a bare number fails the declaration (dimensional check) */
    assert_int_equal(css_parse_inline("width:min(600px, 5)", 0).width, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("width:min()", 0).width, CSS_LEN_UNSET);
}

/* min()/max()/clamp() over a percentage (spec/css_length.md section 8.8): on width and height the
 * percentage is the value and the length bounds it; elsewhere the operand that wins at the
 * viewport is the value. */
static void test_math_over_percentages(void **state) {
    (void)state;
    css_style s = css_parse_inline("width:min(100% - 32px, 1120px)", 0);
    assert_int_equal(s.width, -32);
    assert_int_equal(s.pct[CSS_PCT_WIDTH], 1000);
    assert_int_equal(s.max_width, 1120);
    s = css_parse_inline("width:min(600px, 50%)", 0);
    assert_int_equal(s.pct[CSS_PCT_WIDTH], 500);
    assert_int_equal(s.max_width, 600);
    s = css_parse_inline("width:calc(max(381px, 50% - 12px))", 0);
    assert_int_equal(s.width, -12);
    assert_int_equal(s.min_width, 381);
    assert_int_equal(s.max_width, CSS_LEN_UNSET);
    s = css_parse_inline("width:clamp(128px, 50%, 256px)", 0);
    assert_int_equal(s.pct[CSS_PCT_WIDTH], 500);
    assert_int_equal(s.min_width, 128);
    assert_int_equal(s.max_width, 256);
    s = css_parse_inline("height:min(50px, 70%)", 0);
    assert_int_equal(s.pct[CSS_PCT_HEIGHT], 700);
    assert_int_equal(s.max_height, 50);
    /* The author's own max-width stays when it is the tighter one. */
    assert_int_equal(css_parse_inline("max-width:300px;width:min(100%, 420px)", 0).max_width, 300);
    assert_int_equal(css_parse_inline("width:min(100%, 420px);max-width:900px", 0).max_width, 420);
    /* Font-relative operands follow the element's own font-size. */
    s = css_parse_inline("font-size:32px;width:min(100%, 10em)", 0);
    assert_int_equal(s.max_width, 320);
    /* Bounds go with the declaration that carried them. */
    s = css_parse_inline("width:min(100%, 420px);width:200px", 0);
    assert_int_equal(s.width, 200);
    assert_int_equal(s.max_width, CSS_LEN_UNSET);
    const char css[] = "#a{width:200px}.a{width:min(100%,420px)}"
                       ".p{padding-left:max(24px,(100% - 900px)/2);margin:0 max(12%,42px)}"
                       ".v{--g:16px;width:min(100% - 2*var(--g),500px);padding:min(5%,30px)}";
    css_media m = { 0 };
    m.width_px = 1000;
    m.height_px = 800;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse_media(css, sizeof css - 1, &m, &sh), CSS_OK);
    const char *a[] = { "a" }, *p[] = { "p" }, *v[] = { "v" };
    s = css_resolve(sh, "div", "a", a, 1, NULL, 0);
    assert_int_equal(s.width, 200);
    assert_int_equal(s.max_width, CSS_LEN_UNSET);
    s = css_resolve(sh, "div", NULL, p, 1, NULL, 0);   /* (1000 - 900)/2 = 50 > 24 */
    assert_int_equal(s.pad_left, -450);
    assert_int_equal(s.pct[CSS_PCT_PAD_LEFT], 500);
    assert_int_equal(s.pct[CSS_PCT_MARGIN_RIGHT], 120);
    s = css_resolve(sh, "div", NULL, v, 1, NULL, 0);
    assert_int_equal(s.width, -32);
    assert_int_equal(s.max_width, 500);
    assert_int_equal(s.pad_top, 30);
    css_free(sh);
    /* Nested deeper than a value and its bounds: the operand the viewport selects. */
    assert_int_equal(css_parse_inline("width:min(900px, max(30%, 200px))", 0).pct[CSS_PCT_WIDTH], 300);
    /* What a colour or a bare number does with a percentage is not this. */
    assert_int_equal(css_parse_inline("width:min(50%, 6)", 0).width, CSS_LEN_UNSET);
}

/* The colour of a multi-layer background is its final layer's; the image, its first one's. */
static void test_background_final_layer_color(void **state) {
    (void)state;
    css_style s = css_parse_inline("background:radial-gradient(red, blue 60%), "
                                   "linear-gradient(red, blue), #0f0f0f", 0);
    assert_int_equal(s.background, 0x0f0f0f);
    assert_int_equal(s.bg_grad_radial, 1);
    s = css_parse_inline("background:linear-gradient(red, blue), rgba(1,2,3,.5) url(a,b.png)", 0);
    assert_int_equal(s.background, 0x010203);
    assert_int_equal(s.bg_alpha, 50);
    assert_int_equal(css_parse_inline("background:red", 0).background, 0xff0000);
}

static void test_math_clamp(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("width:clamp(100px, 50px, 300px)", 0).width, 100);
    assert_int_equal(css_parse_inline("width:clamp(100px, 200px, 300px)", 0).width, 200);
    assert_int_equal(css_parse_inline("width:clamp(100px, 500px, 300px)", 0).width, 300);
    /* clamp takes exactly three arguments */
    assert_int_equal(css_parse_inline("width:clamp(1px, 2px)", 0).width, CSS_LEN_UNSET);
    assert_int_equal(css_parse_inline("width:clamp(1px, 2px, 3px, 4px)", 0).width, CSS_LEN_UNSET);
}

static void test_math_nested_in_calc(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("width:calc(min(10px, 2em) * 2)", 0).width, 20);
    assert_int_equal(css_parse_inline("width:clamp(1em, calc(2px + 3px), 10px)", 0).width, 16);
    assert_int_equal(css_parse_inline("width:calc(100px * min(2, 3))", 0).width, 200);
    /* math functions inside a shorthand token (paren-aware splitter) */
    css_style s = css_parse_inline("margin:min(4px, 1em) max(2px, 8px)", 0);
    assert_int_equal(s.margin_top, 4);
    assert_int_equal(s.margin_right, 8);
    assert_int_equal(s.margin_bottom, 4);
    assert_int_equal(s.margin_left, 8);
}

/* --- Logical properties (physical LTR mapping, 2026-07-10) --- */
static void test_logical_margin_padding(void **state) {
    (void)state;
    css_style s = css_parse_inline("margin-inline-start:10px; margin-inline-end:20px", 0);
    assert_int_equal(s.margin_left, 10);
    assert_int_equal(s.margin_right, 20);
    s = css_parse_inline("margin-inline:30px", 0);
    assert_int_equal(s.margin_left, 30);
    assert_int_equal(s.margin_right, 30);
    s = css_parse_inline("margin-inline:1px 2px", 0);
    assert_int_equal(s.margin_left, 1);
    assert_int_equal(s.margin_right, 2);
    s = css_parse_inline("margin-block:5px 6px", 0);
    assert_int_equal(s.margin_top, 5);
    assert_int_equal(s.margin_bottom, 6);
    s = css_parse_inline("padding-inline:7px; padding-block-start:8px", 0);
    assert_int_equal(s.pad_left, 7);
    assert_int_equal(s.pad_right, 7);
    assert_int_equal(s.pad_top, 8);
    s = css_parse_inline("margin-inline:auto", 0);
    assert_int_equal(s.margin_left, CSS_LEN_AUTO);
    assert_int_equal(s.margin_right, CSS_LEN_AUTO);
    /* padding rejects negatives through the logical alias too (fail closed) */
    s = css_parse_inline("padding-inline:-4px", 0);
    assert_int_equal(s.pad_left, CSS_LEN_UNSET);
}

static void test_logical_inset_and_sizes(void **state) {
    (void)state;
    css_style s = css_parse_inline("inset-inline:4px 5px; inset-block:6px 7px", 0);
    assert_int_equal(s.inset_left, 4);
    assert_int_equal(s.inset_right, 5);
    assert_int_equal(s.inset_top, 6);
    assert_int_equal(s.inset_bottom, 7);
    s = css_parse_inline("inset-inline-start:1px; inset-block-end:2px", 0);
    assert_int_equal(s.inset_left, 1);
    assert_int_equal(s.inset_bottom, 2);
    s = css_parse_inline("inline-size:200px; block-size:100px", 0);
    assert_int_equal(s.width, 200);
    assert_int_equal(s.height, 100);
    s = css_parse_inline("min-inline-size:10px; max-inline-size:20px;"
                         "min-block-size:30px; max-block-size:40px", 0);
    assert_int_equal(s.min_width, 10);
    assert_int_equal(s.max_width, 20);
    assert_int_equal(s.min_height, 30);
    assert_int_equal(s.max_height, 40);
}

/* --- place-* shorthands + two-value gap (2026-07-10) --- */
static void test_place_shorthands(void **state) {
    (void)state;
    css_style s = css_parse_inline("place-items:center", 0);
    assert_int_equal(s.align_items, CSS_AK_CENTER);
    assert_int_equal(s.justify_items, CSS_AK_CENTER);
    s = css_parse_inline("place-items:start end", 0);
    assert_int_equal(s.align_items, CSS_AK_START);
    assert_int_equal(s.justify_items, CSS_AK_END);
    s = css_parse_inline("place-content:center space-between", 0);
    assert_int_equal(s.align_content, CSS_AK_CENTER);
    assert_int_equal(s.justify, CSS_JUSTIFY_SPACE_BETWEEN);
    s = css_parse_inline("place-content:center", 0);
    assert_int_equal(s.align_content, CSS_AK_CENTER);
    assert_int_equal(s.justify, CSS_JUSTIFY_CENTER);
    /* the justify-self half has no engine slot: align half still applies */
    s = css_parse_inline("place-self:center stretch", 0);
    assert_int_equal(s.align_self, CSS_AK_CENTER);
    /* an invalid keyword drops the whole shorthand (fail closed) */
    s = css_parse_inline("place-items:blargh", 0);
    assert_int_equal(s.align_items, CSS_AK_UNSET);
    assert_int_equal(s.justify_items, CSS_AK_UNSET);
}

static void test_gap_two_value(void **state) {
    (void)state;
    css_style s = css_parse_inline("gap:10px 20px", 0);
    assert_int_equal(s.row_gap, 10);
    assert_int_equal(s.gap, 20);
    s = css_parse_inline("gap:12px", 0);
    assert_int_equal(s.gap, 12);
    assert_int_equal(s.row_gap, 12);   /* one value sets both axes, replacing an earlier row half */
    s = css_parse_inline("grid-gap:1px 2px", 0);
    assert_int_equal(s.row_gap, 1);
    assert_int_equal(s.gap, 2);
    /* column-gap is a longhand: never takes two values */
    s = css_parse_inline("column-gap:3px 4px", 0);
    assert_int_equal(s.gap, -1);
}

/* --- font shorthand (2026-07-10) --- */
static void test_font_shorthand(void **state) {
    (void)state;
    css_style s = css_parse_inline("font:italic bold 32px/1.5 monospace", 0);
    assert_int_equal(s.italic, 1);
    assert_int_equal(s.bold, 1);
    assert_int_equal(s.font_scale, 200 * CSS_FONT_PCT);   /* 32px on the 16px base */
    assert_int_equal(s.line_scale, 150);
    assert_int_equal(s.font_family, CSS_FF_MONO);
    s = css_parse_inline("font:16px sans-serif", 0);
    assert_int_equal(s.font_scale, 100 * CSS_FONT_PCT);
    assert_int_equal(s.font_family, CSS_FF_SANS);
    assert_int_equal(s.bold, 0);           /* an unmentioned weight/style resets to normal */
    assert_int_equal(s.italic, 0);
    s = css_parse_inline("font:inherit", 0);   /* the parent's size, not the UA's */
    assert_int_equal(s.bold, -1);
    assert_int_equal(s.font_scale, 100 * CSS_FONT_PCT);
    s = css_parse_inline("font:small-caps 16px serif", 0);
    assert_int_equal(s.font_variant, CSS_FV_SMALL_CAPS);
    assert_int_equal(s.font_family, CSS_FF_SERIF);
    /* size + family are both required; system keywords drop the shorthand */
    assert_int_equal(css_parse_inline("font:caption", 0).font_scale, 0);
    assert_int_equal(css_parse_inline("font:16px", 0).font_scale, 0);
    assert_int_equal(css_parse_inline("font:sans-serif", 0).font_family, CSS_FF_UNSET);
}

/* --- white-space: break-spaces (2026-07-10) --- */
static void test_white_space_break_spaces(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("white-space:break-spaces", 0).white_space, CSS_WS_PRE_WRAP);
}

/* background alpha (2026-07-19): rgba()/hsla() keep their 4th component in
 * bg_alpha (percent 0..100; CSS_LEN_UNSET = opaque). The color channel resolves
 * exactly as before. Hex #RRGGBBAA stays out of scope (alpha unset). */
static void test_background_rgba_alpha(void **state) {
    (void)state;
    css_style s = css_parse_inline("background: rgba(255,255,255,0.25)", 0);
    assert_int_equal(s.background, 0xffffff);
    assert_int_equal(s.bg_alpha, 25);
    s = css_parse_inline("background-color: rgba(0,0,0,0.5)", 0);
    assert_int_equal(s.background, 0x000000);
    assert_int_equal(s.bg_alpha, 50);
    s = css_parse_inline("background: rgba(10,20,30,1)", 0);
    assert_int_equal(s.bg_alpha, 100);
    s = css_parse_inline("background: hsla(0,100%,50%,0.4)", 0);
    assert_int_equal(s.bg_alpha, 40);
    /* Percent alpha form. */
    s = css_parse_inline("background: rgba(1,2,3,40%)", 0);
    assert_int_equal(s.bg_alpha, 40);
    /* No alpha anywhere: unset (opaque). */
    s = css_parse_inline("background: rgb(1,2,3)", 0);
    assert_int_equal(s.bg_alpha, CSS_LEN_UNSET);
    s = css_parse_inline("background: red", 0);
    assert_int_equal(s.bg_alpha, CSS_LEN_UNSET);
    s = css_parse_inline("color:red", 0);
    assert_int_equal(s.bg_alpha, CSS_LEN_UNSET);
}

/* backdrop-filter (2026-07-19, glassmorphism v1): blur(Npx) into backdrop_blur;
 * the -webkit- alias works; other functions in the list are ignored (same lax
 * list grammar as filter); none/url()/junk leave it 0. */
/* --- gradient text / conic-gradient / drop-shadow (2026-07-19) --- */

static void test_background_clip_text(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("background-clip: text", 0).bg_clip, CSS_BGC_TEXT);
    /* the ubiquitous vendor alias (the Tailwind/landing pattern ships it) */
    assert_int_equal(css_parse_inline("-webkit-background-clip: text", 0).bg_clip,
                     CSS_BGC_TEXT);
    assert_int_equal(css_parse_inline("color:red", 0).bg_clip, CSS_BGC_UNSET);
}

static void test_text_fill_color(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("-webkit-text-fill-color: transparent", 0)
                         .text_fill_color, CC_COLOR_TRANSPARENT);
    assert_int_equal(css_parse_inline("-webkit-text-fill-color: #ff0000", 0)
                         .text_fill_color, 0xff0000);
    assert_int_equal(css_parse_inline("-webkit-text-fill-color: junk", 0)
                         .text_fill_color, -1);
    assert_int_equal(css_parse_inline("color:red", 0).text_fill_color, -1);
}

static void test_conic_gradient_basic(void **state) {
    (void)state;
    css_style s = css_parse_inline(
        "background: conic-gradient(#ff0000, #ffff00, #0000ff)", 0);
    assert_int_equal(s.bg_grad_n, 3);
    assert_int_equal(s.bg_grad_radial, 2);   /* kind: 0=linear 1=radial 2=conic */
    assert_int_equal(s.bg_grad_angle, 0);    /* default `from 0deg` */
    assert_int_equal(s.bg_grad_c[0], 0xff0000);
    assert_int_equal(s.bg_grad_c[2], 0x0000ff);
    assert_int_equal(s.background, -1);      /* shorthand resets the color part */
}

static void test_conic_gradient_from_angle(void **state) {
    (void)state;
    css_style s = css_parse_inline(
        "background-image: conic-gradient(from 45deg, red, blue)", 0);
    assert_int_equal(s.bg_grad_n, 2);
    assert_int_equal(s.bg_grad_radial, 2);
    assert_int_equal(s.bg_grad_angle, 45);
    /* `at <pos>` accepted and ignored (always center, v1) */
    css_style c = css_parse_inline(
        "background-image: conic-gradient(from 90deg at center, red, blue)", 0);
    assert_int_equal(c.bg_grad_n, 2);
    assert_int_equal(c.bg_grad_angle, 90);
}

static void test_conic_gradient_pie_hard_stop(void **state) {
    (void)state;
    /* a two-position stop duplicates its color -> hard edge (2-color pie) */
    css_style s = css_parse_inline(
        "background: conic-gradient(#ff0000 0% 25%, #eeeeee 25%)", 0);
    assert_int_equal(s.bg_grad_radial, 2);
    assert_int_equal(s.bg_grad_n, 3);
    assert_int_equal(s.bg_grad_c[0], 0xff0000);
    assert_int_equal(s.bg_grad_c[1], 0xff0000);
    assert_int_equal(s.bg_grad_c[2], 0xeeeeee);
    assert_int_equal(s.bg_grad_pos[0], 0);
    assert_int_equal(s.bg_grad_pos[1], 250);
    assert_int_equal(s.bg_grad_pos[2], 250);
}

static void test_conic_gradient_deg_positions(void **state) {
    (void)state;
    /* deg stop positions normalize to the same 0-1000 turn fraction as % */
    css_style s = css_parse_inline(
        "background: conic-gradient(red 90deg, blue 270deg)", 0);
    assert_int_equal(s.bg_grad_n, 2);
    assert_int_equal(s.bg_grad_pos[0], 250);
    assert_int_equal(s.bg_grad_pos[1], 750);
}

static void test_conic_gradient_fails_closed(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("background: conic-gradient(red)", 0).bg_grad_n, 0);
    assert_int_equal(css_parse_inline("background: conic-gradient(bogus, blue)", 0)
                         .bg_grad_n, 0);
    /* repeating-* still fail closed to unset */
    assert_int_equal(css_parse_inline(
        "background: repeating-conic-gradient(red, blue)", 0).bg_grad_n, 0);
}

static void test_linear_gradient_positions_emitted(void **state) {
    (void)state;
    /* R5d completed: stop positions now reach css_style (they used to be
     * parsed and dropped -- every emit_gradient caller passed NULL) */
    css_style s = css_parse_inline(
        "background: linear-gradient(90deg, #000000 20%, #ffffff 80%)", 0);
    assert_int_equal(s.bg_grad_n, 2);
    assert_int_equal(s.bg_grad_pos[0], 200);
    assert_int_equal(s.bg_grad_pos[1], 800);
    /* two-position duplication gives linear hard stripes too */
    css_style h = css_parse_inline(
        "background: linear-gradient(90deg, #000000 0% 50%, #ffffff 50%)", 0);
    assert_int_equal(h.bg_grad_n, 3);
    assert_int_equal(h.bg_grad_c[1], 0x000000);
    assert_int_equal(h.bg_grad_pos[1], 500);
}

static void test_filter_drop_shadow(void **state) {
    (void)state;
    css_style s = css_parse_inline("filter: drop-shadow(4px 6px 8px #112233)", 0);
    assert_int_equal(s.filter_drop_dx, 4);
    assert_int_equal(s.filter_drop_dy, 6);
    assert_int_equal(s.filter_drop_blur, 8);
    assert_int_equal(s.filter_drop_color, 0x112233);
    /* negative offsets are valid (shadow up-left) */
    css_style n = css_parse_inline("filter: drop-shadow(-2px -3px 1px red)", 0);
    assert_int_equal(n.filter_drop_dx, -2);
    assert_int_equal(n.filter_drop_dy, -3);
}

static void test_filter_drop_shadow_defaults_and_failclosed(void **state) {
    (void)state;
    css_style s = css_parse_inline("filter: drop-shadow(2px 3px)", 0);
    assert_int_equal(s.filter_drop_dx, 2);
    assert_int_equal(s.filter_drop_dy, 3);
    assert_int_equal(s.filter_drop_blur, 0);
    assert_int_equal(s.filter_drop_color, 0x000000); /* default black (v1) */
    /* malformed drop-shadow drops only that function; the rest of the list lives */
    css_style m = css_parse_inline("filter: drop-shadow(red) blur(5px)", 0);
    assert_int_equal(m.filter_drop_color, -1);
    assert_int_equal(m.filter_blur, 5);
    assert_int_equal(css_parse_inline("color:red", 0).filter_drop_color, -1);
}

/* A border color keeps its alpha in bits 24..30 like box-shadow's (Tailwind `border-white/5`
 * is #ffffff0d: painted opaque it drew a white frame Firefox shows as a faint line). */
static void test_border_color_alpha(void **state) {
    (void)state;
    css_style a = css_parse_inline("border:1px solid #ffffff0d", 0);
    assert_int_equal(a.border_top_color & 0xffffff, 0xffffff);
    assert_true(((a.border_top_color >> 24) & 0x7f) > 115);
    css_style b = css_parse_inline("border-color:rgba(0,0,0,.5)", 0);
    assert_true(((b.border_left_color >> 24) & 0x7f) > 60);
    css_style c = css_parse_inline("border-top-color:oklch(50% .1 200 / 50%)", 0);
    assert_true(((c.border_top_color >> 24) & 0x7f) > 60);
    css_style d = css_parse_inline("border:2px solid red", 0);
    assert_int_equal(d.border_top_color, 0xff0000);
}

/* The shadow color keeps its alpha (bits 24..30 = transparency, as box-shadow): Tailwind's
 * drop-shadow-lg is #00000026, 15 % black, and painted opaque it was a black halo. */
static void test_filter_drop_shadow_alpha(void **state) {
    (void)state;
    css_style h = css_parse_inline("filter: drop-shadow(0 4px 4px #00000026)", 0);
    int t7 = (h.filter_drop_color >> 24) & 0x7f;
    assert_true(h.filter_drop_color >= 0);
    assert_int_equal(h.filter_drop_color & 0xffffff, 0x000000);
    assert_true(t7 > 100 && t7 < 115);   /* 0x26/255 = 15 % opaque => ~85 % transparent */
    css_style r = css_parse_inline("filter: drop-shadow(1px 1px rgba(255,0,0,.5))", 0);
    assert_int_equal(r.filter_drop_color & 0xffffff, 0xff0000);
    assert_true(((r.filter_drop_color >> 24) & 0x7f) > 60 && ((r.filter_drop_color >> 24) & 0x7f) < 66);
}

static void test_backdrop_filter_blur(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("backdrop-filter: blur(8px)", 0).backdrop_blur, 8);
    assert_int_equal(css_parse_inline("-webkit-backdrop-filter: blur(12px)", 0).backdrop_blur, 12);
    /* The common glass combo: blur consumed, saturate ignored (v1). */
    assert_int_equal(css_parse_inline("backdrop-filter: blur(10px) saturate(1.8)", 0).backdrop_blur, 10);
    assert_int_equal(css_parse_inline("backdrop-filter: none", 0).backdrop_blur, 0);
    assert_int_equal(css_parse_inline("backdrop-filter: url(evil)", 0).backdrop_blur, 0);
    assert_int_equal(css_parse_inline("backdrop-filter: junk", 0).backdrop_blur, 0);
    assert_int_equal(css_parse_inline("color:red", 0).backdrop_blur, 0);
}

/* One backdrop-filter value owns its slot (spec/compositor.md, enmienda 2026-12-08): a
 * later `none`, or a list without blur(), cancels an earlier rule's blur; junk is still
 * invalid and leaves the earlier value; a CSS-wide keyword claims the slot. */
static void test_backdrop_filter_owns_slot(void **state) {
    (void)state;
    static const struct { const char *css; int blur; } cases[] = {
        { "p{backdrop-filter:blur(8px)} p{backdrop-filter:none}", 0 },
        { "p{backdrop-filter:blur(8px)} p{-webkit-backdrop-filter:saturate(1.8)}", 0 },
        { "p{backdrop-filter:blur(8px)} p{backdrop-filter:junk}", 8 },
        { "p{backdrop-filter:blur(8px)} p{backdrop-filter:blur(3px) junk}", 8 },
        { "p{backdrop-filter:blur(8px)} p{backdrop-filter:initial}", 0 },
        { "p{backdrop-filter:blur(8px)} p{backdrop-filter:blur(2px) contrast(1.2)}", 2 },
    };
    for (size_t i = 0; i < sizeof cases / sizeof *cases; ++i) {
        css_sheet *sh = NULL;
        assert_int_equal(css_parse(cases[i].css, 0, &sh), CSS_OK);
        assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).backdrop_blur, cases[i].blur);
        css_free(sh);
    }
}

static void test_filter_blur_and_grayscale(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(".a{filter:blur(5px)}.b{filter:grayscale(0.8)}"
                                ".c{filter:grayscale(1)}", 0, &sh), CSS_OK);
    const char *ca[] = { "a" };
    css_element ea = el_node("div", NULL, ca, 1, NULL);
    css_style sa = css_resolve_el(sh, &ea, NULL, 0);
    assert_int_equal(sa.filter_blur, 5);
    assert_int_equal(sa.filter_grayscale, 0);

    const char *cb[] = { "b" };
    css_element eb = el_node("div", NULL, cb, 1, NULL);
    css_style sb = css_resolve_el(sh, &eb, NULL, 0);
    assert_int_equal(sb.filter_blur, 0);
    assert_int_equal(sb.filter_grayscale, 80);

    const char *cc[] = { "c" };
    css_element ec = el_node("div", NULL, cc, 1, NULL);
    css_style sc = css_resolve_el(sh, &ec, NULL, 0);
    assert_int_equal(sc.filter_grayscale, 100);

    /* filter:none clears both */
    css_style sn = css_resolve_el(NULL, NULL, "filter:none", 0);
    assert_int_equal(sn.filter_blur, 0);
    css_free(sh);
}

static void test_anim_keyframes_resolved_from_sheet(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    size_t n = 0;
    assert_int_equal(css_parse(
        "@keyframes fadeOut { 0% { opacity: 1; } 100% { opacity: 0; } }\n"
        "div { animation-name: fadeOut; animation-duration: 2000ms; "
        "animation-iteration-count: infinite; }",
        0, &sh), CSS_OK);
    cmo_css m = css_resolve(sh, "div", NULL, NULL, 0, NULL, 0).motion;
    assert_int_equal(m.dur[0], 2000);
    assert_true(m.iters[0] < 0);
    const cmo_kf *k = css_keyframes(sh, &n);
    assert_int_equal(n, 1);
    assert_int_equal(k[0].name, m.name[0]);
    assert_int_equal(k[0].n, 2);
    assert_int_equal(k[0].stop[0].vals.mask, CMO_G_OPACITY);
    assert_float_equal(k[0].stop[0].vals.v[CMO_V_OPACITY], 1, 1e-6);
    assert_float_equal(k[0].stop[1].at, 1, 1e-6);
    assert_float_equal(k[0].stop[1].vals.v[CMO_V_OPACITY], 0, 1e-6);
    m = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).motion;
    assert_false(cmo_has_anim(&m));
    css_free(sh);
    assert_null(css_keyframes(NULL, &n));
    assert_int_equal(n, 0);
}

static void test_anim_transform_keyframes_from_sheet(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    size_t n = 0;
    assert_int_equal(css_parse(
        "@keyframes slideIn { from { transform: translateX(-100px); opacity: 0; } to { transform: translateX(0); opacity: 1; } }"
        "@keyframes pulse { 0% { transform: scale(1); } 50% { transform: scale(1.2); } 100% { transform: scale(1); } }"
        "@keyframes spin { from { transform: rotate(0deg); } to { transform: rotate(360deg); } }",
        0, &sh), CSS_OK);
    const cmo_kf *k = css_keyframes(sh, &n);
    assert_int_equal(n, 3);
    assert_int_equal(k[0].stop[0].vals.mask, CMO_G_OPACITY | CMO_G_TRANSFORM);
    assert_float_equal(k[0].stop[0].vals.v[CMO_V_TX], -100, 1e-4);
    assert_float_equal(k[0].stop[1].vals.v[CMO_V_TX], 0, 1e-4);
    assert_int_equal(k[1].n, 3);
    assert_float_equal(k[1].stop[1].at, .5, 1e-6);
    assert_float_equal(k[1].stop[1].vals.v[CMO_V_SX], 1.2, 1e-4);
    assert_float_equal(k[1].stop[1].vals.v[CMO_V_SY], 1.2, 1e-4);
    assert_float_equal(k[2].stop[1].vals.v[CMO_V_ROT], 360, 1e-3);
    css_free(sh);
}

/* --- @keyframes overflow skips the block, never aborts the sheet -------------
 *
 * The @keyframes table is bounded (CSS_MAX_KEYFRAMES 4). A 5th block must be
 * skipped in place: aborting the parse there silently drops every later rule
 * of the page. Measured on jkanime (25 @keyframes blocks): all
 * position:absolute overlay rules died and the page rendered 4x too tall. */
static void test_keyframes_overflow_skips_block_not_sheet(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(
        "@keyframes a1 { from { opacity: 0; } to { opacity: 1; } }\n"
        "@keyframes a2 { from { opacity: 0; } to { opacity: 1; } }\n"
        "@keyframes a3 { from { opacity: 0; } to { opacity: 1; } }\n"
        "@keyframes a4 { from { opacity: 0; } to { opacity: 1; } }\n"
        "@keyframes a5 { from { opacity: 0; } to { opacity: 1; } }\n"
        "@keyframes a6 { from { opacity: 0; } to { opacity: 1; } }\n"
        ".badge { position: absolute; right: 14px; top: 14px; }\n",
        0, &sh), CSS_OK);
    const char *cls[] = { "badge" };
    css_style s = css_resolve(sh, "div", NULL, cls, 1, NULL, 0);
    assert_int_equal(s.position, CSS_POS_ABSOLUTE);  /* rule after overflow survives */
    css_free(sh);
}

/* --- rem rebased on the root font-size (2026-08-10) ---------------------------
 *
 * The root element's font-size defines what `rem` means. `html{font-size:62.5%}`
 * so that 1rem == 10px is a near-universal idiom, and resolving rem against a
 * fixed 16px root rendered every such page 1.6x too large (measured against
 * Firefox on tests/parity/pages/rem-62.html). See spec/css.md "rem is rebased on
 * the root font-size". A 50% root is used wherever the assertion must be exact:
 * it round-trips through the integer font_scale percent without quantization. */

/* Viewport WIDTH units resolve against the render width @media already sees
 * (owner decision 2026-10-15, spec/css.md "Viewport units"); vh/vb stay on the
 * normalized 1080. Measured on ipinfo.io: a `calc(100vw * 4)` slider came out
 * 7680px wide on a page painted at 1000. */
static void test_vw_resolves_against_render_width(void **state) {
    (void)state;
    css_media m = { 0, 0, 1000, NULL, NULL, NULL, 0 };
    css_sheet *sh = NULL;
    assert_int_equal(css_parse_media(
        ".a{width:100vw;height:10vh;margin-left:calc(50% - 50vw)}"
        ".b{width:50vmin;max-width:50vmax;padding-left:10dvw}"
        ".c{width:calc(100vw * 4)}"
        ".w-100vw{content:\"100vw\";width:20vi}", 0, &m, &sh), CSS_OK);
    css_style a = css_resolve(sh, "div", NULL, (const char *[]){ "a" }, 1, NULL, 0);
    assert_int_equal(a.width, 1000);
    assert_int_equal(a.height, 108);                 /* vh: normalized 1080 */
    assert_int_equal(a.margin_left, -500);           /* px half of calc() */
    css_style b = css_resolve(sh, "div", NULL, (const char *[]){ "b" }, 1, NULL, 0);
    assert_int_equal(b.width, 500);                  /* vmin = min(1000, 1080) */
    assert_int_equal(b.max_width, 540);              /* vmax = max(1000, 1080) */
    assert_int_equal(b.pad_left, 100);
    css_style c = css_resolve(sh, "div", NULL, (const char *[]){ "c" }, 1, NULL, 0);
    assert_int_equal(c.width, 4000);
    /* a selector that spells a unit is untouched; so is quoted text */
    css_style w = css_resolve(sh, "div", NULL, (const char *[]){ "w-100vw" }, 1, NULL, 0);
    assert_int_equal(w.width, 200);
    /* inline style goes through the same rewrite as the sheet */
    css_style in = css_resolve(sh, "div", NULL, NULL, 0, "width:30vw", 0);
    assert_int_equal(in.width, 300);
    css_free(sh);
    /* ...including when a CSS-wide keyword makes the cascade run twice: the
     * rewritten inline text must outlive both passes (ASan pins this). */
    assert_int_equal(css_parse_media(".f{flex-direction:column}.f.g{flex-direction:unset}",
                                     0, &m, &sh), CSS_OK);
    in = css_resolve(sh, "div", NULL, (const char *[]){ "f", "g" }, 2, "width:30vw", 0);
    assert_int_equal(in.width, 300);
    assert_int_equal(in.flex_direction, CSS_FD_UNSET);
    css_free(sh);
    /* default context (no render width given): the normalized desktop, unchanged */
    assert_int_equal(css_parse(".a{width:100vw}", 0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "div", NULL, (const char *[]){ "a" }, 1, NULL, 0).width,
                     1920);
    css_free(sh);
}

static void test_rem_rebased_on_root_font_size(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("html { font-size: 50% } p { font-size: 2rem }",
                              0, &sh), CSS_OK);
    /* root = 8px, so 2rem = 16px = 100% of the 16px base, not 200%. */
    css_style s = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(s.font_scale, 100 * CSS_FONT_PCT);
    assert_int_equal(s.font_abs, 1);       /* rem stays ABSOLUTE after rebasing */
    css_free(sh);
}

static void test_rem_rebase_applies_to_box_lengths(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("html { font-size: 50% } "
                              "p { padding: 2rem; margin-left: -2rem; "
                              "    width: calc(2rem + 4px) }", 0, &sh), CSS_OK);
    css_style s = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(s.pad_top, 16);       /* 2 x 8px, not 2 x 16px */
    assert_int_equal(s.pad_left, 16);
    assert_int_equal(s.margin_left, -16);  /* the leading '-' survives */
    assert_int_equal(s.width, 20);         /* inside calc() too */
    css_free(sh);
}

static void test_rem_rebase_absent_root_declaration_is_byte_identical(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* No root font-size anywhere: rem must stay exactly px x 16 and the rebase
     * must not run at all, so the default path is unchanged. */
    assert_int_equal(css_parse("p { font-size: 1.5rem; padding: 1rem }", 0, &sh), CSS_OK);
    css_style s = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(s.font_scale, 150 * CSS_FONT_PCT);
    assert_int_equal(s.pad_top, 16);
    css_free(sh);
}

static void test_rem_rebase_honours_root_pseudo_class(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* :root is the same element as html, and PSEUDO_ROOT matches on tag. */
    assert_int_equal(css_parse(":root { font-size: 50% } p { padding: 3rem }",
                              0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).pad_top, 24);
    css_free(sh);
}

static void test_rem_rebase_skips_at_rule_prelude(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* Inside a media query `rem` means the INITIAL font-size (16px), never the
     * author's root: 200rem = 3200px, which the 1920px normalized desktop does
     * not reach, so the block must NOT apply. Rebasing the prelude would make it
     * 200 x 8 = 1600px and silently switch the block on. */
    assert_int_equal(css_parse("html { font-size: 50% } "
                              "@media (min-width: 200rem) { p { color: #ff0000 } }",
                              0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, -1);
    css_free(sh);

    /* Same query below the threshold still applies, so the assertion above is
     * about the unit and not about media queries being broken outright. */
    sh = NULL;
    assert_int_equal(css_parse("html { font-size: 50% } "
                              "@media (min-width: 60rem) { p { color: #ff0000 } }",
                              0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, 0xff0000);
    css_free(sh);
}

static void test_rem_rebase_leaves_quoted_text_alone(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* content is text, not a length: "5rem" must survive verbatim. */
    assert_int_equal(css_parse("html { font-size: 50% } "
                              "p::before { content: \"5rem\" }", 0, &sh), CSS_OK);
    css_style s = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_string_equal(s.content_before_str, "5rem");
    css_free(sh);
}

static void test_rem_rebase_ignores_identifier_lookalikes(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* `rem` is a unit only when it follows a number and is not itself followed by
     * an identifier character. A trailing letter makes the whole value invalid,
     * and it must stay invalid (dropped) rather than being rewritten into a
     * length that the author never wrote. */
    assert_int_equal(css_parse("html { font-size: 50% } "
                              "p { padding: 1.5remx; margin-top: 2rem }", 0, &sh), CSS_OK);
    css_style s = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(s.pad_top, CSS_LEN_UNSET);
    assert_int_equal(s.margin_top, 16);
    css_free(sh);
}

static void test_rem_rebase_62_5_percent_idiom(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* The real-world idiom. 62.5% is exact in CSS_FONT_ONE units, so 1.6rem is the
     * initial 16px again. */
    assert_int_equal(css_parse("html { font-size: 62.5% } body { font-size: 1.6rem } "
                              "h1 { font-size: 3.2rem }", 0, &sh), CSS_OK);
    int body = css_resolve(sh, "body", NULL, NULL, 0, NULL, 0).font_scale;
    int h1   = css_resolve(sh, "h1", NULL, NULL, 0, NULL, 0).font_scale;
    assert_true(body >= 9990 && body <= 10010);
    assert_true(h1 >= 19980 && h1 <= 20020);
    css_free(sh);
}

static void test_media_query_length_honours_its_unit(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    /* A media-query length used to be read as a bare number with the unit
     * discarded, so `min-width: 200em` compared 200 against the 1920px viewport
     * and every em/rem query was effectively always true. 200em is 3200px, which
     * the viewport does not reach, so the block must not apply. */
    assert_int_equal(css_parse("@media (min-width: 200em) { p { color: #ff0000 } }",
                              0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, -1);
    css_free(sh);

    sh = NULL;
    assert_int_equal(css_parse("@media (min-width: 40em) { p { color: #ff0000 } }",
                              0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "p", NULL, NULL, 0, NULL, 0).color, 0xff0000);
    css_free(sh);
}

/* --- clip:rect() property (2026-07-30) --- */

static void test_clip_rect(void **state) {
    (void)state;
    css_style s = css_parse_inline("clip:rect(1px,2px,3px,4px);position:absolute", 0);
    assert_int_equal(s.clip_top, 1);
    assert_int_equal(s.clip_right, 2);
    assert_int_equal(s.clip_bottom, 3);
    assert_int_equal(s.clip_left, 4);
    assert_int_equal(s.position, CSS_POS_ABSOLUTE);
}

static void test_clip_auto(void **state) {
    (void)state;
    css_style s = css_parse_inline("clip:auto", 0);
    assert_int_equal(s.clip_top, CSS_LEN_UNSET);
    assert_int_equal(s.clip_right, CSS_LEN_UNSET);
    assert_int_equal(s.clip_bottom, CSS_LEN_UNSET);
    assert_int_equal(s.clip_left, CSS_LEN_UNSET);
}


/* --- Vendor-prefixed properties are aliases (spec/css.md) -----------------
 *
 * ~900 declarations in the parity corpus carry a -webkit-/-moz-/-o-/-ms-
 * prefix, and all of them were dropped whole. A prefixed property IS the
 * standard property; stripping the prefix and re-dispatching is the entire
 * rule. Since 2026-10-09 the stripped 2012 tweener names (`flex-pack`,
 * `flex-align`, ...) dispatch to the modern slots with their exact historical
 * grammar (spec/css.md), so they parse instead of dropping. */
static void test_vendor_prefixes(void **state) {
    (void)state;
    /* Layout-affecting: these change geometry, not just paint. */
    assert_int_equal(css_parse_inline("-webkit-box-sizing:border-box", 0).box_sizing,
                     CSS_BOXS_BORDER);
    assert_int_equal(css_parse_inline("-moz-box-sizing:border-box", 0).box_sizing,
                     CSS_BOXS_BORDER);

    /* Paint: the corpus' single most common prefixed property families. */
    assert_int_equal(css_parse_inline("-moz-border-radius:8px", 0).border_radius, 8);
    assert_int_equal(css_parse_inline("-webkit-border-radius:8px", 0).border_radius, 8);
    assert_int_equal(css_parse_inline("-o-border-radius:8px", 0).border_radius, 8);
    assert_int_equal(css_parse_inline("-ms-transform:scale(2)", 0).transform_sx,
                     css_parse_inline("transform:scale(2)", 0).transform_sx);
    assert_int_equal(css_parse_inline("-webkit-column-width:300px", 0).column_width, 300);

    /* The prefixed spelling must agree with the standard one exactly. */
    assert_int_equal(css_parse_inline("-webkit-opacity:0.5", 0).opacity,
                     css_parse_inline("opacity:0.5", 0).opacity);

    /* The stripped 2012 tweener names map to the modern slots with their exact
     * historical grammar (spec/css.md 2026-10-09): justify IS space-between. */
    assert_int_equal(css_parse_inline("-ms-flex-pack:justify", 0).justify,
                     CSS_JUSTIFY_SPACE_BETWEEN);
    assert_int_equal(css_parse_inline("-ms-flex-align:center", 0).align_items,
                     CSS_AK_CENTER);

    /* A custom property is not a vendor prefix: `--x` must not be mistaken for
     * one and stripped down to `x`. */
    assert_int_equal(css_parse_inline("--webkit-color:red", 0).color, -1);

    /* Prefix stripping happens once: a doubly-prefixed name is not a property. */
    assert_int_equal(css_parse_inline("-webkit--moz-color:red", 0).color, -1);
}

/* @font-face whose only source is local(NAME) (the metric-matched fallback every
 * next/font page ships: `src:local("Arial")`) is an ALIAS of that local family:
 * its name in a font-family list stands for NAME, resolved by the same
 * installed-or-strong-alias rule as any named family (spec/webfont.md 2c). */
static void test_fontface_local_only_is_alias(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("@font-face{font-family:pnf;src:local(\"Arial\");"
                               "size-adjust:99.88%}"
                               "p{font-family:proxima-nova,pnf,sans-serif}", 0, &sh), CSS_OK);
    css_element el = el_node("p", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_string_equal(out.font_list, "proxima-nova,=arial,sans-serif");
    /* local() is never a URL: nothing to fetch. */
    char fam[64], url[256];
    assert_int_equal(css_font_face_at(sh, 0, fam, sizeof fam, url, sizeof url), 0);
    assert_string_equal(url, "");
    css_free(sh);
}

/* With a url() source the face is a real webfont: the list is untouched and the
 * captured src is the url, never the local() argument. */
static void test_fontface_local_then_url_keeps_url(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    assert_int_equal(css_parse("@font-face{font-family:W;src:local(\"W Regular\"),"
                               "url(w.woff2) format(\"woff2\")}"
                               "p{font-family:W,serif}", 0, &sh), CSS_OK);
    css_element el = el_node("p", NULL, NULL, 0, NULL);
    css_style out = css_resolve_el(sh, &el, NULL, 0);
    assert_string_equal(out.font_list, "w,serif");
    char fam[64], url[256];
    assert_int_equal(css_font_face_at(sh, 0, fam, sizeof fam, url, sizeof url), 0);
    assert_string_equal(url, "w.woff2");
    css_free(sh);
}

/* box-shadow is a LIST (CSS Backgrounds 3 7.1): every layer survives, each color
 * keeps its alpha as transparency in bits 24..30 (opaque = the plain 0xRRGGBB),
 * and a later single-layer value clears the extra layers. */
static void test_box_shadow_layers_and_alpha(void **state) {
    (void)state;
    css_style s = css_parse_inline("box-shadow:0px 4px 8px rgba(0, 0, 0, 0.04), "
                                   "0px 0px 2px rgba(0,0,0,.06), 0 0 1px #000", 0);
    assert_int_equal(s.box_shadow_n, 3);
    assert_int_equal(s.shadow2_dy, 4);
    assert_int_equal(s.shadow2_blur, 8);
    /* 4% opacity -> transparency 96% of 127 = 122, black. */
    assert_int_equal(s.box_shadow_color & 0xffffff, 0);
    assert_int_equal((s.box_shadow_color >> 24) & 0x7f, 122);
    assert_int_equal(s.box_shadow_x[0][2], 2);              /* layer 2 blur */
    assert_int_equal((s.box_shadow_x[0][4] >> 24) & 0x7f, 119);
    assert_int_equal(s.box_shadow_x[1][2], 1);              /* layer 3 blur */
    assert_int_equal(s.box_shadow_x[1][4], 0x000000);       /* opaque black */
    css_style one = css_parse_inline("box-shadow:0 0 1px red,0 0 2px blue;"
                                     "box-shadow:0 0 3px green", 0);
    assert_int_equal(one.box_shadow_n, 1);
    assert_int_equal(one.shadow2_blur, 3);
    /* An unparseable layer drops the whole declaration (fail closed). */
    assert_int_equal(css_parse_inline("box-shadow:0 0 1px red, nonsense", 0).box_shadow_n, 0);
    assert_int_equal(css_parse_inline("box-shadow:none", 0).box_shadow_n, 0);
}

/* grid-template-rows carries its track SIZES (same encoding as the columns: 0 auto,
 * >0 px, <0 fr x100), not only their count; the grid-template shorthand too. */
static void test_grid_template_rows_tracks(void **state) {
    (void)state;
    css_style s = css_parse_inline("grid-template-rows:auto 1fr 40px", 0);
    assert_int_equal(s.grid_rows, 3);
    assert_int_equal(s.grid_row_h[0], 0);
    assert_int_equal(s.grid_row_h[1], -100);
    assert_int_equal(s.grid_row_h[2], 40);
    css_style t = css_parse_inline("grid-template:\"a\" auto \"b\" 2fr / 1fr", 0);
    assert_int_equal(t.grid_rows, 2);
    assert_int_equal(t.grid_row_h[1], -200);
    /* A later declaration resets every row slot. */
    css_style u = css_parse_inline("grid-template-rows:1fr 1fr;grid-template-rows:auto", 0);
    assert_int_equal(u.grid_rows, 1);
    assert_int_equal(u.grid_row_h[1], 0);
}

/* Tanda 84: line-height takes the math functions (Values 4 section 10) like every
 * other <length-percentage>; Tailwind 4 writes all its leading as calc(). Mixed
 * absolute + font-relative stays unrepresentable and fails closed. */
static void test_inline_line_height_calc(void **state) {
    (void)state;
    assert_int_equal(css_parse_inline("line-height:calc(.25rem * 7)", 0).line_scale,
                     CSS_LINE_ABS_BASE + 280);
    assert_int_equal(css_parse_inline("line-height:calc(1.25rem - .0625rem*2)", 0).line_scale,
                     CSS_LINE_ABS_BASE + 180);
    assert_int_equal(css_parse_inline("line-height:calc(1.5em)", 0).line_scale, CSS_LINE_ABS_BASE + 240);
    assert_int_equal(css_parse_inline("line-height:max(20px, 1rem)", 0).line_scale,
                     CSS_LINE_ABS_BASE + 200);
    assert_int_equal(css_parse_inline("line-height:calc(1em + 4px)", 0).line_scale, CSS_LINE_ABS_BASE + 200);
    assert_int_equal(css_parse_inline("font-size:32px;line-height:calc(1em + 4px)", 0).line_scale,
                     CSS_LINE_ABS_BASE + 360);
    assert_int_equal(css_parse_inline("line-height:calc(-2px)", 0).line_scale, 0);
}

/* Tanda 84: `outline-style: auto` is the focus-ring style; drawn solid. Borders do not
 * take it. */
static void test_inline_outline_auto(void **state) {
    (void)state;
    css_style o = css_parse_inline("outline:2px auto red", 0);
    assert_int_equal(o.outline_width, 2);
    assert_int_equal(o.outline_style, CSS_BST_SOLID);
    assert_int_equal(o.outline_color, 0xff0000);
    assert_int_equal(css_parse_inline("outline-style:auto", 0).outline_style, CSS_BST_SOLID);
    assert_int_equal(css_parse_inline("outline:1px solid ButtonText", 0).outline_color, 0x000000);
    assert_int_not_equal(css_parse_inline("border-top-style:auto", 0).border_top_style, CSS_BST_SOLID);
}

/* Tanda 84 (fuzz-css): an iteration count beyond int range was converted to int (UB);
 * a count that large outlasts any session, so it is `infinite`. Both the longhand and
 * the shorthand share the conversion. */
static void test_anim_iterations_huge_is_infinite(void **state) {
    (void)state;
    assert_true(css_parse_inline("animation-iteration-count:3e36", 0).motion.iters[0] < 0);
    assert_true(css_parse_inline("animation:spin 2s 3e36", 0).motion.iters[0] < 0);
    assert_float_equal(css_parse_inline("animation-iteration-count:2.4", 0).motion.iters[0], 2.4, 1e-5);
}

/* @container with a known container (spec/css_mq.md, tanda 90): the rule is kept in the
 * sheet and gated per element against the nearest eligible ancestor container. */
static void test_container_query_real_width(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    static const char src[] =
        ".c{container:card/inline-size}"
        ".n{container-name:a b;container-type:size}"
        ".f{flex-direction:column}"
        "@media (min-width:1px){@container card (width>=456px){.f{flex-direction:row}}}"
        "@container (width<300px){.f{gap:7px}}"
        "@container (width<5000px){@container card (width>=2000px){.f{order:3}}}";
    assert_int_equal(css_parse(src, sizeof src - 1, &sh), CSS_OK);
    const char *cc[] = { "c" }, *cn[] = { "n" }, *cf[] = { "f" };
    css_element c = { 0 }, n = { 0 }, f = { 0 };
    c.tag = "div"; c.classes = cc; c.nclasses = 1; c.child_count = -1;
    n.tag = "div"; n.classes = cn; n.nclasses = 1; n.child_count = -1;
    f.tag = "form"; f.classes = cf; f.nclasses = 1; f.child_count = -1; f.parent = &c;
    css_style sc = css_resolve_el(sh, &c, NULL, 0);
    assert_int_equal(sc.container_type, CMQ_CT_INLINE);
    assert_int_equal(sc.container_names[0], cmq_name_hash("card", 4));
    assert_int_equal(sc.container_names[1], 0);
    css_style sn = css_resolve_el(sh, &n, NULL, 0);
    assert_int_equal(sn.container_type, CMQ_CT_SIZE);
    assert_int_equal(sn.container_names[0], cmq_name_hash("a", 1));
    assert_int_equal(sn.container_names[1], cmq_name_hash("b", 1));
    /* No scope: the layout-free bound, as before (the >= branch does not apply). */
    css_style s0 = css_resolve_el(sh, &f, NULL, 0);
    assert_int_equal(s0.flex_direction, CSS_FD_COLUMN);
    assert_int_equal(s0.gap, -1);
    /* A 480 px container named card: the row rule applies, the <300px one does not. */
    cmq_container k = { { cmq_name_hash("card", 4), 0 }, CMQ_CT_INLINE, 480, NULL };
    f.containers = &k;
    css_style s1 = css_resolve_el(sh, &f, NULL, 0);
    assert_int_equal(s1.flex_direction, CSS_FD_ROW);
    assert_int_equal(s1.gap, -1);
    assert_int_equal(s1.order, CSS_LEN_UNSET);       /* nested: inner condition false */
    k.width_px = 200;
    css_style s2 = css_resolve_el(sh, &f, NULL, 0);
    assert_int_equal(s2.flex_direction, CSS_FD_COLUMN);
    assert_int_equal(s2.gap, 7);
    k.width_px = 2500;
    css_style s3 = css_resolve_el(sh, &f, NULL, 0);
    assert_int_equal(s3.order, 3);                   /* both nested conditions hold */
    assert_int_equal(css_sheet_uses_containers(sh), 1);
    css_free(sh);
    sh = NULL;
    assert_int_equal(css_parse(".a{color:red}", 13, &sh), CSS_OK);
    assert_int_equal(css_sheet_uses_containers(sh), 0);
    css_free(sh);
}

/* spec/css_length.md section 12: cqw resolves against the element's nearest query
 * container (GitHub's product cards: inline-size: calc(100cqw - 64px) collapsed to 1 px). */
static void test_container_query_units(void **state) {
    (void)state;
    css_sheet *sh = NULL;
    static const char src[] =
        ".v{width:calc(100cqw - 64px);min-width:var(--m);max-width:10cqh}"
        ":root{--m:50cqi}";
    assert_int_equal(css_parse(src, sizeof src - 1, &sh), CSS_OK);
    assert_int_equal(css_sheet_uses_containers(sh), 1);
    const char *cv[] = { "v" };
    css_element v = { 0 };
    v.tag = "div"; v.classes = cv; v.nclasses = 1; v.child_count = -1;
    /* no container: the (small) viewport */
    css_style s0 = css_resolve_el(sh, &v, NULL, 0);
    assert_int_equal(s0.width, CSS_MEDIA_DEFAULT_WIDTH - 64);
    cmq_container k = { { 0, 0 }, CMQ_CT_INLINE, 500, NULL };
    v.containers = &k;
    css_style s1 = css_resolve_el(sh, &v, NULL, 0);
    assert_int_equal(s1.width, 436);
    assert_int_equal(s1.min_width, 250);                 /* through var() */
    assert_int_equal(s1.max_width, CSS_MEDIA_DEFAULT_HEIGHT / 10);  /* inline-size: no cqh */
    /* the nearest container wins; NORMAL ones are skipped */
    cmq_container outer = { { 0, 0 }, CMQ_CT_SIZE, 900, NULL };
    cmq_container plain = { { 0, 0 }, CMQ_CT_NORMAL, 300, &outer };
    v.containers = &plain;
    css_style s2 = css_resolve_el(sh, &v, NULL, 0);
    assert_int_equal(s2.width, 836);
    /* the style attribute too */
    css_style s3 = css_resolve_el(sh, &v, "width:10cqw", 0);
    assert_int_equal(s3.width, 90);
    css_free(sh);
}

/* A quoted url() ends at its closing quote, not at the first ')' inside the string: an SVG
 * rotate(45) in a data: URL desynchronised the unit rebase and the rest of Google's 900 KB sheet
 * kept the normalized viewport. */
static void test_rebase_survives_quoted_url_with_parens(void **state) {
    (void)state;
    static const char T[] = "a{background:url(\"data:image/svg+xml,<g t='rotate(45)'/>\")}"
                            "b{content:'\\'';background:url( 'x)y' ) } p{width:50vw;min-height:50vh}";
    css_media m = { 0, 0, 1000, NULL, NULL, NULL, 600 };
    css_sheet *sh = NULL;
    assert_int_equal(css_parse_media(T, sizeof T - 1, &m, &sh), CSS_OK);
    css_style st = css_resolve(sh, "p", NULL, NULL, 0, NULL, 0);
    assert_int_equal(st.width, 500);
    assert_int_equal(st.min_height, 300);
    css_free(sh);
}

/* An argument of :is()/:where()/:not() with several classes, and a list longer than a selector's slots:
 * what lightningcss and Svelte write for a nested rule. Both dropped the whole rule. */
static void test_is_with_compound_and_long_lists(void **state) {
    (void)state;
    static const char CSS[] =
        ":is(.d.s,.e.s) .k{margin-right:9px}"
        ":is(.a1.s,.a2.s,.a3.s,.a4.s,.a5.s,.a6.s,.a7.s,.d.s.w) .k{margin-left:7px}"
        ".k:not(.k.z){margin-top:5px}.k:not(.q.z){margin-bottom:4px}";
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(CSS, sizeof CSS - 1, &sh), CSS_OK);
    const char *up3[] = { "w", "s", "d" }, *up2[] = { "d" }, *kc[] = { "k", "z" };
    css_element par = { .tag = "div", .classes = up3, .nclasses = 3 };
    css_element el = { .tag = "i", .classes = kc, .nclasses = 2, .parent = &par };
    css_style st = css_resolve_el(sh, &el, NULL, 0);
    assert_int_equal(st.margin_right, 9);
    assert_int_equal(st.margin_left, 7);
    assert_int_equal(st.margin_top, CSS_LEN_UNSET);
    assert_int_equal(st.margin_bottom, 4);
    par.classes = up2; par.nclasses = 1;             /* one of the two classes is not enough */
    st = css_resolve_el(sh, &el, NULL, 0);
    assert_int_equal(st.margin_right, CSS_LEN_UNSET);
    assert_int_equal(st.margin_left, CSS_LEN_UNSET);
    css_free(sh);
}

/* A component of a value longer than a selector's name: what a fluid spacing scale resolves to. It was
 * cut at 64 bytes and the whole padding lost. */
static void test_long_value_components(void **state) {
    (void)state;
#define FL "clamp(.25rem, calc(.23rem + .1rem), .31rem)"
    static const char V[] = "padding:8px calc(calc(" FL " + 1.5em + " FL ") + " FL ") 8px 3px;margin-top:calc(" FL " + " FL ")";
#undef FL
    css_style s = css_parse_inline(V, sizeof V - 1);
    assert_int_equal(s.pad_left, 3);
    assert_int_equal(s.pad_top, 8);
    assert_int_equal(s.pad_right, 39);
    assert_int_equal(s.margin_top, 10);
}

/* Every selector of a rule's list counts: the usual reset names some seventy types. */
static void test_long_selector_list(void **state) {
    (void)state;
    char css[2048];
    size_t n = 0;
    for (int i = 0; i < 90; ++i) n += (size_t)snprintf(css + n, sizeof css - n, "x%d,", i);
    (void)snprintf(css + n, sizeof css - n, "ul{color:#010203}");
    css_sheet *sh = NULL;
    assert_int_equal(css_parse(css, 0, &sh), CSS_OK);
    assert_int_equal(css_resolve(sh, "ul", NULL, NULL, 0, NULL, 0).color, 0x010203);
    css_free(sh);
}

/* White space is optional between tokens that cannot run together (CSS Syntax 3 9.2). */
static void test_glued_tokens_are_separate(void **state) {
    (void)state;
    css_style s = css_parse_inline("grid-template-columns:min-content minmax(140px,2fr)0 minmax(100px,350px)", 0);
    assert_int_equal(s.grid_cols, 4);
    assert_int_equal(s.grid_col_w[1], -200);
    assert_int_equal(s.grid_col_w[2], CSS_TRACK_ZERO);
    s = css_parse_inline("margin:calc(10px + 5px)0", 0);
    assert_int_equal(s.margin_top, 15);
    assert_int_equal(s.margin_left, 0);
    s = css_parse_inline("border:solid 3px#d33", 0);
    assert_int_equal(s.border_top_width, 3);
    assert_int_equal(s.border_top_color, 0xdd3333);
    s = css_parse_inline("background-image:url(https://a.test/x)y#z)", 0);   /* junk after a url() */
    assert_true(strstr(s.bg_image_url, " ") == NULL);
    s = css_parse_inline("background-image:url(https://a.test/a#b)", 0);     /* its own '#' stays */
    assert_string_equal(s.bg_image_url, "https://a.test/a#b");
    char list[CSS_FONT_LIST_MAX];
    s = css_parse_inline("font-family:\"a)b#c\"", 0);
    memcpy(list, s.font_list, sizeof list);
    s = css_parse_inline("font-family:'a)b#c'", 0);
    assert_string_equal(s.font_list, list);
    assert_null(strchr(list, ' '));
}

static void test_zero_track_is_a_length(void **state) {
    (void)state;
    css_style s = css_parse_inline("grid-template-columns:0 0px auto 1fr", 0);
    assert_int_equal(s.grid_cols, 4);
    assert_int_equal(s.grid_col_w[0], CSS_TRACK_ZERO);
    assert_int_equal(s.grid_col_w[1], CSS_TRACK_ZERO);
    assert_int_equal(s.grid_col_w[2], 0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_long_value_components),
        cmocka_unit_test(test_is_with_compound_and_long_lists),
        cmocka_unit_test(test_rebase_survives_quoted_url_with_parens),
        cmocka_unit_test(test_position_and_insets),
        cmocka_unit_test(test_float_and_clear),
        cmocka_unit_test(test_visibility),
        cmocka_unit_test(test_container_query_units),
        cmocka_unit_test(test_overflow),
        cmocka_unit_test(test_cursor),
        cmocka_unit_test(test_animation_shorthand_basic),
        cmocka_unit_test(test_animation_shorthand_order_free),
        cmocka_unit_test(test_animation_shorthand_keeps_bezier),
        cmocka_unit_test(test_animation_none_resets),
        cmocka_unit_test(test_transition_lists_keep_every_item),
        cmocka_unit_test(test_tweener_flex_order),
        cmocka_unit_test(test_tweener_flex_factors),
        cmocka_unit_test(test_tweener_pack_vocab),
        cmocka_unit_test(test_tweener_align),
        cmocka_unit_test(test_bare_ms_box_sizing_drops),
        cmocka_unit_test(test_fontface_matches_sheet_face),
        cmocka_unit_test(test_fontface_no_match_is_zero),
        cmocka_unit_test(test_fontface_case_insensitive),
        cmocka_unit_test(test_fontface_icon_only_family),
        cmocka_unit_test(test_font_family_after_a_whole_icon_font),
        cmocka_unit_test(test_fontface_data_url_family_matches),
        cmocka_unit_test(test_fontface_inline_has_no_sheet),
        cmocka_unit_test(test_fontface_later_rule_clears),
        cmocka_unit_test(test_fontface_local_only_is_alias),
        cmocka_unit_test(test_box_shadow_layers_and_alpha),
        cmocka_unit_test(test_grid_template_rows_tracks),
        cmocka_unit_test(test_fontface_local_then_url_keeps_url),
        cmocka_unit_test(test_font_list_normalized),
        cmocka_unit_test(test_font_list_inline_and_fontface_first_name),
        cmocka_unit_test(test_placeholder_pseudo_element),
        cmocka_unit_test(test_font_size_math_functions),
        cmocka_unit_test(test_filter_none_and_default_argument),
        cmocka_unit_test(test_logical_borders),
        cmocka_unit_test(test_svg_stroke_and_fill_none),
        cmocka_unit_test(test_text_wrap_balance),
        cmocka_unit_test(test_bg_position_edge_offset),
        cmocka_unit_test(test_bg_position_four_value),
        cmocka_unit_test(test_bg_position_center_by_identity),
        cmocka_unit_test(test_bg_position_collision_drops),
        cmocka_unit_test(test_grid_autofill_marker),
        cmocka_unit_test(test_transform_z_identity),
        cmocka_unit_test(test_calc_bare_zero_is_number_under_mul),
        cmocka_unit_test(test_z_index_auto_claims_slot),
        cmocka_unit_test(test_alignment_keywords),
        cmocka_unit_test(test_layer_lists_take_first),
        cmocka_unit_test(test_easing_functions_map_to_kinds),
        cmocka_unit_test(test_env_resolves_insets),
        cmocka_unit_test(test_flat_3d_transforms),
        cmocka_unit_test(test_color_calc_and_angle_hue),
        cmocka_unit_test(test_background_shorthand_sets_layer_longhands),
        cmocka_unit_test(test_background_shorthand_multi_layer_takes_first),
        cmocka_unit_test(test_background_second_layer),
        cmocka_unit_test(test_mask_image_url_and_geometry),
        cmocka_unit_test(test_container_query_surely_true_applies),
        cmocka_unit_test(test_calc_shape_mismatch_drops),
        cmocka_unit_test(test_font_without_family_drops),
        cmocka_unit_test(test_text_overflow_and_word_break),
        cmocka_unit_test(test_box_sizing),
        cmocka_unit_test(test_vendor_prefixes),
        cmocka_unit_test(test_border_shorthand),
        cmocka_unit_test(test_border_longhands),
        cmocka_unit_test(test_box_shadow_and_outline),
        cmocka_unit_test(test_ua_heading_font_size),
        cmocka_unit_test(test_flex_item),
        cmocka_unit_test(test_flex_align),
        cmocka_unit_test(test_box_orient_maps_to_flex_direction),
        cmocka_unit_test(test_grid_extras),
        cmocka_unit_test(test_grid_line_names_are_not_tracks),
        cmocka_unit_test(test_wide_keyword_resets_earlier_loser),
        cmocka_unit_test(test_layout_sheet_cascade_and_unset),
        cmocka_unit_test(test_inline_box_longhands),
        cmocka_unit_test(test_box_shorthand_expansion),
        cmocka_unit_test(test_box_auto_and_centering),
        cmocka_unit_test(test_box_units_and_failclosed),
        cmocka_unit_test(test_calc_basic_arithmetic),
        cmocka_unit_test(test_calc_precedence_and_parens),
        cmocka_unit_test(test_calc_units_and_signs),
        cmocka_unit_test(test_calc_dimension_errors_fail_closed),
        cmocka_unit_test(test_length_percentage_carried_symbolically),
        cmocka_unit_test(test_calc_clamped_anti_dos),
        cmocka_unit_test(test_viewport_units_resolve_normalized),
        cmocka_unit_test(test_viewport_units_in_calc_and_mathfn),
        cmocka_unit_test(test_viewport_units_font_size),
        cmocka_unit_test(test_viewport_units_junk_fail_closed),
        cmocka_unit_test(test_calc_inside_shorthands),
        cmocka_unit_test(test_calc_with_custom_property),
        cmocka_unit_test(test_box_clamp_anti_dos),
        cmocka_unit_test(test_inline_min_width_height),
        cmocka_unit_test(test_inline_min_max_height),
        cmocka_unit_test(test_box_extension_sheet_cascade),
        cmocka_unit_test(test_inline_text_decoration_color_style),
        cmocka_unit_test(test_inline_text_decoration_thickness),
        cmocka_unit_test(test_inline_aspect_ratio),
        cmocka_unit_test(test_inline_direction),
        cmocka_unit_test(test_inline_outline_offset),
        cmocka_unit_test(test_inline_tab_size),
        cmocka_unit_test(test_box_sheet_cascade_inline_wins),
        cmocka_unit_test(test_inline_color_and_bg),
        cmocka_unit_test(test_inline_text_align),
        cmocka_unit_test(test_inline_font_size),
        cmocka_unit_test(test_inline_font_size_absolute_flag),
        cmocka_unit_test(test_inline_line_height),
        cmocka_unit_test(test_inline_line_height_calc),
        cmocka_unit_test(test_inline_outline_auto),
        cmocka_unit_test(test_anim_iterations_huge_is_infinite),
        cmocka_unit_test(test_inline_font_weight_style),
        cmocka_unit_test(test_inline_text_decoration),
        cmocka_unit_test(test_text_decoration_cascade),
        cmocka_unit_test(test_font_family),
        cmocka_unit_test(test_text_transform),
        cmocka_unit_test(test_letter_word_spacing),
        cmocka_unit_test(test_text_shadow),
        cmocka_unit_test(test_opacity),
        cmocka_unit_test(test_vertical_align),
        cmocka_unit_test(test_text_indent),
        cmocka_unit_test(test_white_space),
        cmocka_unit_test(test_list_style_type),
        cmocka_unit_test(test_text_ext_cascade_and_important),
        cmocka_unit_test(test_inline_display),
        cmocka_unit_test(test_inline_display_table_family),
        cmocka_unit_test(test_inline_container_props),
        cmocka_unit_test(test_sheet_container_props),
        cmocka_unit_test(test_container_cascade_inline_wins),
        cmocka_unit_test(test_container_fail_closed_and_bounds),
        cmocka_unit_test(test_grid_track_sizes_resolved),
        cmocka_unit_test(test_grid_repeat_expands_count),
        cmocka_unit_test(test_grid_minmax_counts_as_one_track),
        cmocka_unit_test(test_grid_repeat_malformed_fails_closed),
        cmocka_unit_test(test_grid_repeat_clamped_anti_dos),
        cmocka_unit_test(test_container_unset),
        cmocka_unit_test(test_url_value_dropped),
        cmocka_unit_test(test_background_shorthand_resets_color),
        cmocka_unit_test(test_unknown_props_ignored),
        cmocka_unit_test(test_linear_gradient_basic),
        cmocka_unit_test(test_linear_gradient_directions),
        cmocka_unit_test(test_linear_gradient_stops),
        cmocka_unit_test(test_linear_gradient_fail_closed),
        cmocka_unit_test(test_background_shorthand_resets_gradient),
        cmocka_unit_test(test_bg_image_url_basic),
        cmocka_unit_test(test_bg_image_url_quoted),
        cmocka_unit_test(test_bg_image_url_absolute),
        cmocka_unit_test(test_bg_image_url_none_and_junk_reset),
        cmocka_unit_test(test_bg_image_url_overlong_fails_closed),
        cmocka_unit_test(test_bg_image_url_gradient_mutually_exclusive),
        cmocka_unit_test(test_bg_shorthand_captures_url_and_resets_color),
        cmocka_unit_test(test_bg_size_and_repeat),
        cmocka_unit_test(test_malformed_inline_no_crash),
        cmocka_unit_test(test_custom_prop_var_basic),
        cmocka_unit_test(test_custom_prop_var_fallback_used_when_missing),
        cmocka_unit_test(test_custom_prop_var_no_fallback_drops_decl),
        cmocka_unit_test(test_custom_prop_var_chain),
        cmocka_unit_test(test_custom_prop_var_self_reference_fails_closed),
        cmocka_unit_test(test_custom_prop_var_in_shorthand),
        cmocka_unit_test(test_custom_prop_var_later_declaration_wins),
        cmocka_unit_test(test_custom_prop_dark_media_not_collected_in_light),
        cmocka_unit_test(test_custom_prop_dark_media_collected_in_dark),
        cmocka_unit_test(test_custom_prop_class_scoped_skipped_without_scope),
        cmocka_unit_test(test_custom_prop_class_scoped_applies_with_root_scope),
        cmocka_unit_test(test_keyframes_content_does_not_crash),
        cmocka_unit_test(test_component_var_same_element),
        cmocka_unit_test(test_pseudo_element_style),
        cmocka_unit_test(test_gradient_stop_alpha),
        cmocka_unit_test(test_text_decoration_wide_keyword_is_none),
        cmocka_unit_test(test_font_wide_keywords_have_a_value),
        cmocka_unit_test(test_component_var_inherited_by_child),
        cmocka_unit_test(test_component_var_cascade_order),
        cmocka_unit_test(test_component_var_inline_overrides),
        cmocka_unit_test(test_property_initial_value),
        cmocka_unit_test(test_decl_split_ignores_semicolon_in_url_and_string),
        cmocka_unit_test(test_selector_escaped_colon_and_slash),
        cmocka_unit_test(test_selector_hex_escape),
        cmocka_unit_test(test_selector_escaped_comma_and_parens),
        cmocka_unit_test(test_selector_escape_inside_not),
        cmocka_unit_test(test_selector_long_class_exact),
        cmocka_unit_test(test_media_range_syntax_applies),
        cmocka_unit_test(test_supports_true_block_applies),
        cmocka_unit_test(test_supports_collects_custom_props),
        cmocka_unit_test(test_supports_is_not_another_browser),
        cmocka_unit_test(test_var_of_the_wrong_type_unsets),
        cmocka_unit_test(test_layer_block_applies),
        cmocka_unit_test(test_unlayered_beats_layer_despite_specificity),
        cmocka_unit_test(test_layer_order_statement),
        cmocka_unit_test(test_layer_important_reverses),
        cmocka_unit_test(test_user_origin),
        cmocka_unit_test(test_layer_inline_still_wins),
        cmocka_unit_test(test_container_block_still_skipped),
        cmocka_unit_test(test_custom_prop_long_value_survives),
        cmocka_unit_test(test_custom_prop_long_name_survives),
        cmocka_unit_test(test_custom_prop_table_holds_thousands),
        cmocka_unit_test(test_custom_prop_chain_eight_deep),
        cmocka_unit_test(test_custom_prop_fanout_bounded),
        cmocka_unit_test(test_custom_prop_attr_scoped_via_root_matcher),
        cmocka_unit_test(test_custom_prop_attr_scoped_skipped_without_matcher),
        cmocka_unit_test(test_rem_follows_the_root_style_attribute),
        cmocka_unit_test(test_custom_prop_root_matcher_rejects_descendant),
        cmocka_unit_test(test_custom_prop_descendant_scoped_skipped),
        cmocka_unit_test(test_custom_prop_table_holds_hundreds),
        cmocka_unit_test(test_custom_prop_var_unbalanced_paren_drops),
        cmocka_unit_test(test_custom_prop_var_never_phones_home),
        cmocka_unit_test(test_sheet_type_selector),
        cmocka_unit_test(test_sheet_class_and_id),
        cmocka_unit_test(test_sheet_universal_and_group),
        cmocka_unit_test(test_sheet_compound_selector),
        cmocka_unit_test(test_descendant_combinator),
        cmocka_unit_test(test_child_combinator),
        cmocka_unit_test(test_combinator_specificity_sum),
        cmocka_unit_test(test_combinator_class_chain),
        cmocka_unit_test(test_adjacent_sibling_combinator),
        cmocka_unit_test(test_general_sibling_combinator),
        cmocka_unit_test(test_sibling_mixed_with_child),
        cmocka_unit_test(test_pseudo_link),
        cmocka_unit_test(test_pseudo_never_match_keeps_group),
        cmocka_unit_test(test_pseudo_structural),
        cmocka_unit_test(test_pseudo_nth_child),
        cmocka_unit_test(test_pseudo_nth_last_child),
        cmocka_unit_test(test_pseudo_root_and_form_state),
        cmocka_unit_test(test_pseudo_unknown_drops_selector),
        cmocka_unit_test(test_pseudo_content_before_after_separate),
        cmocka_unit_test(test_content_list_alt_and_line_breaks),
        cmocka_unit_test(test_pseudo_content_decodes_hex_escape),
        cmocka_unit_test(test_pseudo_content_escape_eats_terminator_space),
        cmocka_unit_test(test_pseudo_content_decodes_escaped_char),
        cmocka_unit_test(test_pseudo_single_colon_before_matches),
        cmocka_unit_test(test_pseudo_single_colon_before_class_tmp),
        cmocka_unit_test(test_pseudo_content_escapes_fail_closed),
        cmocka_unit_test(test_pseudo_content_none_parses_empty),
        cmocka_unit_test(test_pseudo_content_pool_survives_icon_font),
        cmocka_unit_test(test_string_pools_grow_past_256),
        cmocka_unit_test(test_color_keeps_alpha),
        cmocka_unit_test(test_justify_self_parsed),
        cmocka_unit_test(test_drops_retry_rewinds_buckets),
        cmocka_unit_test(test_pseudo_content_empty_without_pseudo),
        cmocka_unit_test(test_pseudo_content_attr_resolves),
        cmocka_unit_test(test_pseudo_content_attr_missing_is_empty),
        cmocka_unit_test(test_pseudo_content_attr_fallback),
        cmocka_unit_test(test_pseudo_geometry_does_not_leak_to_element),
        cmocka_unit_test(test_pseudo_kind_survives_combinators),
        cmocka_unit_test(test_pseudo_does_not_claim_cascade_slot),
        cmocka_unit_test(test_pseudo_specificity),
        cmocka_unit_test(test_pseudo_with_sibling_combinator),
        cmocka_unit_test(test_pseudo_nth_malformed_drops),
        cmocka_unit_test(test_pseudo_of_type),
        cmocka_unit_test(test_pseudo_nth_of_type),
        cmocka_unit_test(test_pseudo_empty),
        cmocka_unit_test(test_pseudo_target),
        cmocka_unit_test(test_pseudo_lang),
        cmocka_unit_test(test_has_parses_and_fails_closed),
        cmocka_unit_test(test_resolve_el_inline_only),
        cmocka_unit_test(test_attr_presence),
        cmocka_unit_test(test_attr_equals),
        cmocka_unit_test(test_attr_operators),
        cmocka_unit_test(test_attr_case_insensitive_flag),
        cmocka_unit_test(test_attr_name_case_insensitive),
        cmocka_unit_test(test_attr_quoted_value_with_space),
        cmocka_unit_test(test_attr_specificity_and_compound),
        cmocka_unit_test(test_attr_in_combinator),
        cmocka_unit_test(test_attr_malformed_fail_closed),
        cmocka_unit_test(test_important_inline_not_dropped),
        cmocka_unit_test(test_important_beats_specificity),
        cmocka_unit_test(test_important_tier_then_normal_order),
        cmocka_unit_test(test_important_inline_beats_sheet_important),
        cmocka_unit_test(test_important_in_shorthand),
        cmocka_unit_test(test_cascade_specificity),
        cmocka_unit_test(test_large_stylesheet_rules_beyond_old_cap),
        cmocka_unit_test(test_cascade_document_order),
        cmocka_unit_test(test_cascade_inline_wins),
        cmocka_unit_test(test_at_rules_skipped),
        cmocka_unit_test(test_media_screen_and_print),
        cmocka_unit_test(test_media_prefers_color_scheme),
        cmocka_unit_test(test_media_width_queries),
        cmocka_unit_test(test_media_and_or),
        cmocka_unit_test(test_media_unknown_fails_closed),
        cmocka_unit_test(test_parse_null_args),
        cmocka_unit_test(test_resolve_null_safe),
        cmocka_unit_test(test_inline_outline_longhands),
        cmocka_unit_test(test_inline_border_collapse),
        cmocka_unit_test(test_inline_border_spacing),
        cmocka_unit_test(test_inline_empty_cells),
        cmocka_unit_test(test_inline_caption_side),
        cmocka_unit_test(test_inline_table_layout),
        cmocka_unit_test(test_inline_font_variant),
        cmocka_unit_test(test_inline_hyphens),
        cmocka_unit_test(test_inline_user_select),
        cmocka_unit_test(test_inline_caret_color),
        cmocka_unit_test(test_inline_appearance),
        cmocka_unit_test(test_inline_pointer_events),
        cmocka_unit_test(test_table_sheet_cascade),
        cmocka_unit_test(test_inline_bg_repeat),
        cmocka_unit_test(test_inline_bg_size),
        cmocka_unit_test(test_inline_bg_clip_origin_attachment),
        cmocka_unit_test(test_inline_isolation),
        cmocka_unit_test(test_inline_clip_path_forms_stacking_context),
        cmocka_unit_test(test_inline_clip_path_travels_as_text),
        cmocka_unit_test(test_inline_contain),
        cmocka_unit_test(test_inline_content_visibility),
        cmocka_unit_test(test_inline_image_rendering),
        cmocka_unit_test(test_inline_color_scheme),
        cmocka_unit_test(test_inline_accent_color),
        cmocka_unit_test(test_inline_print_forced_adjust),
        cmocka_unit_test(test_inline_mix_blend_mode),
        cmocka_unit_test(test_inline_transform_translate),
        cmocka_unit_test(test_transform_replaces_whole_transform),
        cmocka_unit_test(test_individual_transforms_compose),
        cmocka_unit_test(test_inline_transform_scale),
        cmocka_unit_test(test_inline_transform_rotate),
        cmocka_unit_test(test_inline_transform_skew),
        cmocka_unit_test(test_inline_transform_matrix_decomposes),
        cmocka_unit_test(test_transform_origin),
        cmocka_unit_test(test_transform_tilt_and_invalid_var),
        cmocka_unit_test(test_inline_object_fit),
        cmocka_unit_test(test_inline_object_position),
        cmocka_unit_test(test_inline_text_underline_offset),
        cmocka_unit_test(test_inline_scroll_margin_padding),
        cmocka_unit_test(test_inline_list_style_pos),
        cmocka_unit_test(test_inline_font_kerning),
        cmocka_unit_test(test_inline_text_rendering),
        cmocka_unit_test(test_inline_font_stretch),
        cmocka_unit_test(test_inline_resize),
        cmocka_unit_test(test_inline_scroll_behavior),
        cmocka_unit_test(test_inline_touch_action),
        cmocka_unit_test(test_inline_overscroll_behavior),
        cmocka_unit_test(test_inline_backface_visibility),
        cmocka_unit_test(test_math_min_max_top_level),
        cmocka_unit_test(test_math_over_percentages),
        cmocka_unit_test(test_background_final_layer_color),
        cmocka_unit_test(test_math_clamp),
        cmocka_unit_test(test_math_nested_in_calc),
        cmocka_unit_test(test_logical_margin_padding),
        cmocka_unit_test(test_logical_inset_and_sizes),
        cmocka_unit_test(test_place_shorthands),
        cmocka_unit_test(test_gap_two_value),
        cmocka_unit_test(test_font_shorthand),
        cmocka_unit_test(test_white_space_break_spaces),
        cmocka_unit_test(test_filter_blur_and_grayscale),
        cmocka_unit_test(test_backdrop_filter_blur),
        cmocka_unit_test(test_backdrop_filter_owns_slot),
        cmocka_unit_test(test_background_clip_text),
        cmocka_unit_test(test_text_fill_color),
        cmocka_unit_test(test_conic_gradient_basic),
        cmocka_unit_test(test_conic_gradient_from_angle),
        cmocka_unit_test(test_conic_gradient_pie_hard_stop),
        cmocka_unit_test(test_conic_gradient_deg_positions),
        cmocka_unit_test(test_conic_gradient_fails_closed),
        cmocka_unit_test(test_linear_gradient_positions_emitted),
        cmocka_unit_test(test_filter_drop_shadow),
        cmocka_unit_test(test_filter_drop_shadow_defaults_and_failclosed),
        cmocka_unit_test(test_filter_drop_shadow_alpha),
        cmocka_unit_test(test_border_color_alpha),
        cmocka_unit_test(test_background_rgba_alpha),
        cmocka_unit_test(test_anim_keyframes_resolved_from_sheet),
        cmocka_unit_test(test_keyframes_overflow_skips_block_not_sheet),
        cmocka_unit_test(test_anim_transform_keyframes_from_sheet),
        cmocka_unit_test(test_clip_rect),
        cmocka_unit_test(test_clip_auto),
        cmocka_unit_test(test_vw_resolves_against_render_width),
        cmocka_unit_test(test_rem_rebased_on_root_font_size),
        cmocka_unit_test(test_rem_rebase_applies_to_box_lengths),
        cmocka_unit_test(test_rem_rebase_absent_root_declaration_is_byte_identical),
        cmocka_unit_test(test_rem_rebase_honours_root_pseudo_class),
        cmocka_unit_test(test_rem_rebase_skips_at_rule_prelude),
        cmocka_unit_test(test_rem_rebase_leaves_quoted_text_alone),
        cmocka_unit_test(test_rem_rebase_ignores_identifier_lookalikes),
        cmocka_unit_test(test_rem_rebase_62_5_percent_idiom),
        cmocka_unit_test(test_media_query_length_honours_its_unit),
        cmocka_unit_test(test_selector_list_splits_top_level_commas_only),
        cmocka_unit_test(test_not_unreadable_argument_fails_closed),
        cmocka_unit_test(test_is_where_complex_argument),
        cmocka_unit_test(test_nested_functional_argument),
        cmocka_unit_test(test_not_complex_argument),
        cmocka_unit_test(test_not_with_pseudo_class),
        cmocka_unit_test(test_container_query_real_width),
        cmocka_unit_test(test_lh_unit_is_the_computed_line_height),
        cmocka_unit_test(test_webkit_box_line_clamp_is_block),
        cmocka_unit_test(test_long_selector_list),
        cmocka_unit_test(test_glued_tokens_are_separate),
        cmocka_unit_test(test_zero_track_is_a_length),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
