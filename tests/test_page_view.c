/*
 * TDD suite for page_view (Hito 5->6: HTML rendering display list).
 *
 * The pure model (pv_new/pv_append/pv_free) is tested directly; the DOM->list
 * builder (pv_build) is exercised by parsing real HTML with html_parse and
 * asserting on the produced runs.
 *
 * Build: make test   ;   ASan: make asan
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <setjmp.h>
#include <stdio.h>
#include <string.h>
#include <cmocka.h>

#include "req_meta.h"
#include "box_style.h"
#include "css.h"
#include "dom.h"
#include "flex_layout.h"
#include "html_parse.h"
#include "page_view.h"
#include "select_menu.h"
#include "svg_render.h"
#include "sheet_cache.h"
#include "css_chain.h"
#include "webfont.h"
#include "../src/page_view_internal.h"

#define CSS_FONT_PCT (CSS_FONT_ONE / 100)   /* one percent of a font-size */

/* Parse helper: aborts the test on parse failure. Caller frees *doc. */
static hp_document *parse(const char *html) {
    hp_document *doc = NULL;
    assert_int_equal(hp_parse(html, strlen(html), NULL, &doc), HP_OK);
    assert_non_null(doc);
    return doc;
}

/* Finds the i-th run whose collapsed text equals `text`; NULL if none. */
static const pv_run *find_text(const pv_view *v, const char *text) {
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text != NULL && strcmp(r->text, text) == 0) return r;
    }
    return NULL;
}

/* Finds the first run whose text contains `sub` (a list marker is prefixed). */
static const pv_run *find_sub(const pv_view *v, const char *sub) {
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text != NULL && strstr(r->text, sub) != NULL) return r;
    }
    return NULL;
}

/* Finds the first image run whose src equals `src`; NULL if none. */
static const pv_run *find_image(const pv_view *v, const char *src) {
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_IMAGE && r->src != NULL && strcmp(r->src, src) == 0) return r;
    }
    return NULL;
}

/* Finds the first video run whose src equals `src`; NULL if none. */
static const pv_run *find_video(const pv_view *v, const char *src) {
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_VIDEO && r->src != NULL && strcmp(r->src, src) == 0) return r;
    }
    return NULL;
}

/* Finds the first link run whose href equals `href`; NULL if none. */
static const pv_run *find_link(const pv_view *v, const char *href) {
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_LINK && r->href != NULL && strcmp(r->href, href) == 0) return r;
    }
    return NULL;
}
/* Finds the first inline-SVG run; NULL if none. */
static const pv_run *find_svg(const pv_view *v) {
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_SVG) return r;
    }
    return NULL;
}

/* --- pure model: pv_new / pv_append / pv_free --- */

static void test_new_is_empty(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_non_null(v);
    assert_int_equal((int)pv_count(v), 0);
    assert_null(pv_at(v, 0));
    pv_free(v);
}

static void test_append_copies_fields(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 2, 1, "hello", NULL), PV_OK);
    assert_int_equal(pv_append(v, PV_LINK, 0, 0, "site", "https://x.example/"), PV_OK);
    assert_int_equal((int)pv_count(v), 2);

    const pv_run *a = pv_at(v, 0);
    assert_int_equal(a->kind, PV_TEXT);
    assert_int_equal(a->heading, 2);
    assert_int_equal(a->block_break, 1);
    assert_string_equal(a->text, "hello");
    assert_null(a->href);

    const pv_run *b = pv_at(v, 1);
    assert_int_equal(b->kind, PV_LINK);
    assert_string_equal(b->text, "site");
    assert_string_equal(b->href, "https://x.example/");

    /* Non-image runs carry no image fields: src NULL, dimensions unknown (-1). */
    assert_null(a->src);
    assert_int_equal(a->img_w, -1);
    assert_int_equal(a->img_h, -1);
    assert_null(b->src);
    pv_free(v);
}

static void test_append_image_copies_fields(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_image(v, 0, 1, "a logo", "https://x.example/l.png", 200, 80), PV_OK);
    const pv_run *r = pv_at(v, 0);
    assert_non_null(r);
    assert_int_equal(r->kind, PV_IMAGE);
    assert_int_equal(r->block_break, 1);
    assert_string_equal(r->text, "a logo");
    assert_string_equal(r->src, "https://x.example/l.png");
    assert_null(r->href);
    assert_int_equal(r->img_w, 200);
    assert_int_equal(r->img_h, 80);
    pv_free(v);
}

static void test_append_image_null_args(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_image(NULL, 0, 0, "alt", "https://x/i.png", 1, 1), PV_ERR_NULL_ARG);
    /* A missing src is not representable: src is required for an image run. */
    assert_int_equal(pv_append_image(v, 0, 0, "alt", NULL, 1, 1), PV_ERR_NULL_ARG);
    /* A NULL alt is allowed and stored as the empty string. */
    assert_int_equal(pv_append_image(v, 0, 0, NULL, "https://x/i.png", -1, -1), PV_OK);
    assert_string_equal(pv_at(v, 0)->text, "");
    pv_free(v);
}

/* A lone high byte that is invalid UTF-8 is reinterpreted as Windows-1252 (a
 * superset of Latin-1) and re-emitted as UTF-8, recovering accents from a legacy
 * page rather than dropping them to '?'. 0xE1 -> U+00E1 (a-acute) -> 0xC3 0xA1. */
static void test_append_transcodes_latin1(void **state) {
    (void)state;
    pv_view *v = pv_new();
    const char latin1[] = { 'I', 'm', (char)0xE1, 'g', '\0' }; /* lone 0xE1 = a-acute */
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, latin1, NULL), PV_OK);
    assert_string_equal(pv_at(v, 0)->text, "Im\xC3\xA1g"); /* "Imág" */
    pv_free(v);
}

/* 0xE9 -> U+00E9 (e-acute); a full word of Latin-1 accents round-trips to UTF-8. */
static void test_append_transcodes_word(void **state) {
    (void)state;
    pv_view *v = pv_new();
    const char latin1[] = { 'c', 'a', 'f', (char)0xE9, '\0' }; /* "café" in Latin-1 */
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, latin1, NULL), PV_OK);
    assert_string_equal(pv_at(v, 0)->text, "caf\xC3\xA9");
    pv_free(v);
}

/* Windows-1252 0x80-0x9F carry printable glyphs (unlike Latin-1 C1 controls):
 * 0x93/0x94 are curly double quotes -> U+201C/U+201D (3-byte UTF-8 each). */
static void test_append_transcodes_cp1252_quotes(void **state) {
    (void)state;
    pv_view *v = pv_new();
    const char cp1252[] = { (char)0x93, 'h', 'i', (char)0x94, '\0' };
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, cp1252, NULL), PV_OK);
    assert_string_equal(pv_at(v, 0)->text, "\xE2\x80\x9C" "hi" "\xE2\x80\x9D");
    pv_free(v);
}

/* Undefined Windows-1252 positions (0x81 here) have no glyph and still fail to '?'. */
static void test_append_undefined_cp1252_is_qmark(void **state) {
    (void)state;
    pv_view *v = pv_new();
    const char bad[] = { 'a', (char)0x81, 'b', '\0' };
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, bad, NULL), PV_OK);
    assert_string_equal(pv_at(v, 0)->text, "a?b");
    pv_free(v);
}

/* Valid multi-byte UTF-8 input passes through untouched (no double-encoding). */
static void test_append_valid_utf8_passthrough(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, "caf\xC3\xA9", NULL), PV_OK);
    assert_string_equal(pv_at(v, 0)->text, "caf\xC3\xA9");
    pv_free(v);
}

static void test_append_null_args(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(NULL, PV_TEXT, 0, 0, "x", NULL), PV_ERR_NULL_ARG);
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, NULL, NULL), PV_ERR_NULL_ARG);
    pv_free(v);
}

static void test_free_null_and_double(void **state) {
    (void)state;
    pv_free(NULL);
    pv_view *v = pv_new();
    pv_free(v);
}

/* --- builder: pv_build --- */

static void test_build_null_args(void **state) {
    (void)state;
    pv_view *v = NULL;
    assert_int_equal(pv_build(NULL, &v), PV_ERR_NULL_ARG);
    hp_document *doc = parse("<p>x</p>");
    assert_int_equal(pv_build(doc, NULL), PV_ERR_NULL_ARG);
    hp_document_free(doc);
}

static void test_build_plain_text(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>Hello world</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *r = find_text(v, "Hello world");
    assert_non_null(r);
    assert_int_equal(r->kind, PV_TEXT);
    assert_int_equal(r->heading, 0);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_heading_level(void **state) {
    (void)state;
    hp_document *doc = parse("<body><h2>Title</h2><p>body</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *h = find_text(v, "Title");
    assert_non_null(h);
    assert_int_equal(h->heading, 2);
    const pv_run *p = find_text(v, "body");
    assert_non_null(p);
    assert_int_equal(p->heading, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* Inline emphasis: <b>/<strong> set bold, <i>/<em> set italic, on the wrapped run
 * only; surrounding text stays plain. Nested b>i is both. */
static void test_build_inline_emphasis(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>plain<b>bb</b><strong>ss</strong><i>ii</i>"
                             "<em>ee</em><b><i>both</i></b></p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *plain = find_text(v, "plain");
    assert_non_null(plain);
    assert_int_equal(plain->bold, 0);
    assert_int_equal(plain->italic, 0);

    const pv_run *bb = find_text(v, "bb");
    assert_non_null(bb);
    assert_int_equal(bb->bold, 1);
    assert_int_equal(bb->italic, 0);

    const pv_run *ss = find_text(v, "ss");
    assert_non_null(ss);
    assert_int_equal(ss->bold, 1);

    const pv_run *ii = find_text(v, "ii");
    assert_non_null(ii);
    assert_int_equal(ii->bold, 0);
    assert_int_equal(ii->italic, 1);

    const pv_run *ee = find_text(v, "ee");
    assert_non_null(ee);
    assert_int_equal(ee->italic, 1);

    const pv_run *both = find_text(v, "both");
    assert_non_null(both);
    assert_int_equal(both->bold, 1);
    assert_int_equal(both->italic, 1);

    pv_free(v);
    hp_document_free(doc);
}

/* Unordered list: each <li>'s first run is prefixed with a bullet marker and
 * hangs in the padding of the list's own box. */
static void test_build_unordered_list(void **state) {
    (void)state;
    hp_document *doc = parse("<body><ul><li>apple</li><li>pear</li></ul></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *a = find_text(v, "\xE2\x80\xA2 apple"); /* "* apple" */
    assert_non_null(a);
    assert_int_equal(a->indent, 0);
    assert_int_equal(a->marker_len, 4);
    const pv_run *p = find_text(v, "\xE2\x80\xA2 pear");
    assert_non_null(p);
    assert_int_equal(p->indent, 0);

    pv_free(v);
    hp_document_free(doc);
}

/* Ordered list: markers are 1-based ordinals. */
static void test_build_ordered_and_nested_list(void **state) {
    (void)state;
    hp_document *doc = parse("<body><ol><li>one</li><li>two<ul><li>sub</li></ul></li></ol></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *one = find_text(v, "1. one");
    assert_non_null(one);
    assert_int_equal(one->indent, 0);
    const pv_run *two = find_text(v, "2. two");
    assert_non_null(two);
    assert_int_equal(two->indent, 0);
    assert_int_equal(two->marker_len, 3);
    /* The nested <ul> item is a ring: the bullet of depth 2. */
    const pv_run *sub = find_text(v, "\xE2\x97\xA6 sub");
    assert_non_null(sub);
    assert_int_equal(sub->indent, 0);

    pv_free(v);
    hp_document_free(doc);
}

/* A table becomes a grid: each cell is one collected text run sharing the table's
 * cont_id, with the column count = widest row. <th> cells are bold. */
static void test_build_table_grid(void **state) {
    (void)state;
    hp_document *doc = parse("<body><table>"
                             "<tr><th>Name</th><th>Age</th></tr>"
                             "<tr><td>Ana</td><td>30</td></tr>"
                             "</table></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *name = find_text(v, "Name");
    assert_non_null(name);
    assert_int_equal(name->cont_display, BX_DISPLAY_GRID);
    assert_int_equal(name->cont_cols, 2);
    assert_int_equal(name->bold, 1); /* th */

    const pv_run *ana = find_text(v, "Ana");
    assert_non_null(ana);
    assert_int_equal(ana->bold, 0); /* td */
    /* All four cells share the one table container id. */
    assert_int_equal(ana->cont_id, name->cont_id);
    assert_true(name->cont_id >= 0);

    const pv_run *age = find_text(v, "Age");
    assert_non_null(age);
    const pv_run *thirty = find_text(v, "30");
    assert_non_null(thirty);
    assert_int_equal(thirty->cont_id, name->cont_id);

    pv_free(v);
    hp_document_free(doc);
}

/* CSS 2.1 §17.2.1 (anonymous table objects): white space directly inside table
 * structure -- a text node whose parent is <table>/<tbody>/<tr>/... (between cells
 * or rows, NOT inside a cell) -- generates no boxes. HTML sources routinely put a
 * newline/space between </td> and <td>. Such a stray whitespace run splits the
 * data table's grid-container item sequence, and because the layout engine gathers
 * only CONTIGUOUS container items, every cell lands on its own row (a 2-column table
 * collapses to a 1-column vertical list -- the slashdot / market-share bug). This
 * asserts the whitespace is dropped: the two cells of a row are ADJACENT runs. */
static void test_build_table_intercell_whitespace_dropped(void **state) {
    (void)state;
    hp_document *doc = parse("<body><table>\n"
                             "<tr> <td>India</td> <td>14.73%</td> </tr>\n"
                             "<tr> <td>United States</td> <td>11.87%</td> </tr>\n"
                             "</table></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    /* No whitespace-only run survives anywhere in the built view. */
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_TEXT && r->text != NULL)
            assert_string_not_equal(r->text, " ");
    }

    /* The two cells of the first row are ADJACENT (nothing emitted between them),
     * so the grid engine can pack them onto one row. */
    long ia = -1, ib = -1;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text == NULL) continue;
        if (strcmp(r->text, "India") == 0) ia = (long)i;
        else if (strcmp(r->text, "14.73%") == 0) ib = (long)i;
    }
    assert_true(ia >= 0 && ib >= 0);
    assert_int_equal(ib, ia + 1);

    const pv_run *india = pv_at(v, (size_t)ia);
    const pv_run *pct = pv_at(v, (size_t)ib);
    assert_int_equal(india->cont_display, BX_DISPLAY_GRID);
    assert_int_equal(india->cont_cols, 2);
    assert_int_equal(pct->cont_id, india->cont_id);
    assert_true(india->cont_id >= 0);

    pv_free(v);
    hp_document_free(doc);
}

/* WPT css-tables/anonymous-table-ws-001: whitespace between two INLINE
 * siblings inside display:table is anonymous-cell content ("a b"), not
 * inter-cell structure. Only whitespace with no anonymous-cell material on
 * either flank is dropped (the inter-cell rule above stays). */
static void test_build_table_inline_whitespace_kept(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div style=\"display:table\">"
                             "<span>a</span> <span>b</span></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    /* The "a", " " and "b" runs exist in order: the separator space survived. */
    long ia = -1, ib = -1, is = -1;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text == NULL) continue;
        if (strcmp(r->text, "a") == 0) ia = (long)i;
        else if (strcmp(r->text, "b") == 0) ib = (long)i;
        else if (strcmp(r->text, " ") == 0) is = (long)i;
    }
    assert_true(ia >= 0 && ib >= 0);
    assert_true(is == ia + 1 && ib == ia + 2);

    pv_free(v);
    hp_document_free(doc);
}

/* A cell with markup inside keeps each run, all of one grid item; the column count comes from the widest row. */
static void test_build_table_cell_keeps_its_runs(void **state) {
    (void)state;
    hp_document *doc = parse("<body><table><tr><td>a <b>bold</b> c</td>"
                             "<td>x</td><td>y</td></tr></table></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *bold = find_text(v, "bold"), *x = find_text(v, "x");
    assert_non_null(bold);
    assert_int_equal(bold->cont_cols, 3);
    assert_int_equal(bold->bold, 1);
    assert_int_equal(bold[-1].cont_item, bold->cont_item);
    assert_int_equal(bold[1].cont_item, bold->cont_item);
    assert_int_not_equal(x->cont_item, bold->cont_item);

    pv_free(v);
    hp_document_free(doc);
}

/* A cell that wraps a nested <table> is a structural CONTAINER, not a collected leaf
 * cell: the inner table's cells are each emitted as their own grid run (against the
 * INNER table), instead of the outer cell flattening the whole subtree into one giant
 * run. This is the Hacker News case (the story list is a <table> nested inside a <td>
 * of the outer page table). */
/* A collected subtree (button label / flattened table cell) must NOT paint the
 * source of a nested <style> or <script> as content. With run_js the parser keeps
 * <script> nodes in the tree (strip_scripts=0), so google.com's markup -- style
 * elements inside buttons, scripts inside table cells -- leaked raw CSS/JS text
 * into labels and cells before this guard. */
static void test_build_collected_text_skips_style_and_script(void **state) {
    (void)state;
    static const char H[] =
        "<body>"
        "<button><style>.x{color:red}</style>Press<span> me</span></button>"
        "<table><tr><td><script>var leak=1;</script>Cell text</td></tr></table>"
        "</body>";
    hp_config c = hp_config_default();
    c.strip_scripts = 0; /* live-JS parse mode: scripts stay in the tree */
    hp_document *doc = NULL;
    assert_int_equal(hp_parse(H, sizeof H - 1, &c, &doc), HP_OK);
    pv_view *v = NULL;
    assert_int_equal(pv_build_ex(doc, 1, &v), PV_OK);

    /* A <button>'s content flows as content (spec/page_view.md, tanda 40). */
    assert_non_null(find_text(v, "Press"));
    assert_null(find_sub(v, ".x{color"));           /* no .x{color:red} as content */
    assert_non_null(find_text(v, "Cell text"));     /* no var leak=1; in the cell */
    assert_null(find_text(v, "var leak=1; Cell text"));

    pv_free(v);
    hp_document_free(doc);
}

/* cellspacing / cellpadding / the UA table defaults (spec/pres_hints.md): the spacing
 * is the table grid's gap on both axes, the padding reaches every cell, and a table's
 * background alone gives it a box (it shows through the spacing). */
static void test_build_table_cellspacing_cellpadding(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><table cellspacing='4' cellpadding='7'><tr><td>alpha</td><td>beta</td></tr></table>"
        "<table><tr><td>gamma</td><td>delta</td></tr></table>"
        "<table bgcolor='#ffcc99' cellspacing='0' cellpadding='0'><tr><td>eps</td><td>zeta</td></tr>"
        "</table><table style='border-collapse:collapse' cellspacing='9'><tr><td>iota</td>"
        "<td>kappa</td></tr></table></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *a = find_text(v, "alpha");
    const pv_run *g = find_text(v, "gamma");
    const pv_run *e = find_text(v, "eps");
    assert_non_null(a);
    assert_non_null(g);
    assert_non_null(e);
    const pv_cont_def *ca = pv_cont_at(v, (size_t)a->cont_id);
    const pv_cont_def *cg = pv_cont_at(v, (size_t)g->cont_id);
    assert_non_null(ca);
    assert_non_null(cg);
    assert_int_equal(ca->gap, 4);
    assert_int_equal(ca->row_gap, 4);
    assert_int_equal(cg->gap, 2);                     /* UA border-spacing: 2px */
    const pv_run *io = find_text(v, "iota");
    assert_non_null(io);
    assert_int_equal(pv_cont_at(v, (size_t)io->cont_id)->gap, 0);   /* collapse: none */
    assert_true(a->block_id >= 0);
    assert_int_equal(pv_box_at(v, (size_t)a->block_id)->pad_l, 7);
    assert_int_equal(pv_box_at(v, (size_t)a->block_id)->pad_t, 7);
    assert_true(g->block_id >= 0);
    assert_int_equal(pv_box_at(v, (size_t)g->block_id)->pad_l, 1);   /* UA td padding */
    int table_bg = 0;
    for (size_t i = 0; i < pv_box_count(v); ++i)
        if (pv_box_at(v, i)->bg_rgb == 0xffcc99) table_bg = 1;
    assert_true(table_bg);
    pv_free(v);
    hp_document_free(doc);
}

/* A table with a multi-link leaf cell is navigation/layout, not data: its cells
 * are WALKED (links survive as PV_LINK runs, one block per <tr>), not flattened
 * into grid runs. This is the Hacker News case: every story title and subtext
 * link lives inside a <td>, and collection was destroying all of them. */
/* rel=noreferrer (a token of rel) and referrerpolicy=no-referrer survive the wire's table and its copy. */
static void test_links_that_hide_their_source(void **state) {
    (void)state;
    hp_document *doc = parse("<body><a href='https://s.example/r' rel='nofollow NoReferrer'>r</a><a href='https://s.example/p' referrerpolicy=no-referrer target=_blank>p</a>"
                             "<a href='https://s.example/o' rel=noopener>o</a><a href='https://s.example/x' rel=noreferrerx referrerpolicy=origin>x</a><a href='https://s.example/n'>n</a>"
                             "<img src='https://s.example/i' referrerpolicy=no-referrer width=9 height=9><img srcset='https://s.example/s 1x' referrerpolicy=Origin width=9 height=9>"
                             "<img src='https://s.example/r' width=9 height=9><img src='https://s.example/b' referrerpolicy=bogus width=9 height=9></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    pv_links two;
    memset(&two, 0, sizeof two);
    assert_int_equal(pv_links_copy(&two, &v->links), 0);
    const pv_links *all[] = { &v->links, &two };
    for (size_t i = 0; i < 2; ++i) {
        assert_int_equal(pv_links_policy(all[i], 0, "https://s.example/r"), RQM_RP_NO_REFERRER);
        assert_int_equal(pv_links_policy(all[i], 1, "https://s.example/r"), 0);        /* a picture is not its link */
        assert_int_equal(pv_links_policy(all[i], 1, "https://s.example/i"), RQM_RP_NO_REFERRER);
        assert_int_equal(pv_links_policy(all[i], 1, "https://s.example/s"), RQM_RP_ORIGIN);
        assert_int_equal(pv_links_policy(all[i], 1, "https://s.example/b"), 0);
        assert_int_equal(pv_links_policy(all[i], 0, "https://s.example/p"), RQM_RP_NO_REFERRER);
        assert_int_equal(pv_links_is_blank(all[i], "https://s.example/p"), 1);
        assert_int_equal(pv_links_is_blank(all[i], "https://s.example/r"), 0);
        assert_int_equal(pv_links_policy(all[i], 0, "https://s.example/o"), 0);
        assert_int_equal(pv_links_policy(all[i], 0, "https://s.example/x"), RQM_RP_ORIGIN);
        assert_int_equal(pv_links_policy(all[i], 0, "https://s.example/n"), 0);
    }
    assert_int_equal(pv_links_policy_add(&two, PV_LINK_POLICY((int)two.nhref, 0, 1)), -1);
    assert_int_equal(pv_links_policy_add(&two, PV_LINK_POLICY(0, 0, 0)), -1);
    assert_int_equal(pv_links_policy_add(&two, PV_LINK_POLICY(0, 0, RQM_RP_COUNT)), -1);
    assert_int_equal(pv_links_policy_add(&two, -1), -1);
    pv_links_clear(&two);
    pv_free(v);
    hp_document_free(doc);
}

/* Which links ask for a new window: their target is _blank or a name of no frame here. */
static void test_links_to_a_new_window(void **state) {
    (void)state;
    hp_document *doc = parse("<body><a href='https://s.example/b' target=_BLANK>b</a><a href='https://s.example/s' target=_self>s</a>"
                             "<a href='https://s.example/n'>n</a><a href='https://s.example/t' target=_top>t</a></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_int_equal(pv_links_is_blank(&v->links, "https://s.example/b"), 1);
    assert_int_equal(pv_links_is_blank(&v->links, "https://s.example/s"), 0);
    assert_int_equal(pv_links_is_blank(&v->links, "https://s.example/n"), 0);
    assert_int_equal(pv_links_is_blank(&v->links, "https://s.example/t"), 0);
    assert_int_equal(pv_links_is_blank(&v->links, "https://other.example/"), 0);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_multilink_table_flows_links(void **state) {
    (void)state;
    /* A cell with several links (the Hacker News title cell) is a REAL item of its
     * table's grid: the links survive as links, and every cell carries the row and
     * column it occupies so a colspan or a short row cannot shift its neighbours. */
    hp_document *doc = parse(
        "<body><table>"
        "<tr><td>1.</td>"
        "<td><a href='https://s.example/story'>Story title</a>"
        " (<a href='https://s.example/from'>site</a>)</td></tr>"
        "<tr><td colspan='2'></td></tr>"
        "<tr><td>2.</td><td><a href='https://s.example/two'>Second</a></td></tr>"
        "</table></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *story = find_text(v, "Story title");
    const pv_run *site  = find_text(v, "site");
    const pv_run *second = find_text(v, "Second");
    assert_non_null(story);
    assert_non_null(site);
    assert_non_null(second);
    assert_int_equal(story->kind, PV_LINK);
    assert_string_equal(story->href, "https://s.example/story");
    assert_int_equal(site->kind, PV_LINK);
    assert_string_equal(site->href, "https://s.example/from");
    /* One link of a cell is still its own link run, not the whole cell. */
    assert_int_equal(second->kind, PV_LINK);
    assert_string_equal(second->href, "https://s.example/two");

    /* Both links of the cell are the same item of the table's grid. */
    const pv_run *rank = find_text(v, "1.");
    const pv_run *rank2 = find_text(v, "2.");
    assert_non_null(rank);
    assert_non_null(rank2);
    assert_true(story->cont_id >= 0);
    assert_int_equal(story->cont_id, rank->cont_id);
    assert_int_equal(story->cont_item, site->cont_item);
    assert_int_not_equal(story->cont_item, rank->cont_item);
    const pv_cont_def *cd = pv_cont_at(v, (size_t)story->cont_id);
    assert_non_null(cd);
    assert_int_equal(cd->is_table, 1);
    assert_int_equal(cd->cols, 2);

    /* Explicit slots: (row, column), the empty colspan row counted. */
    assert_int_equal(rank->grid_row_start, 0);
    assert_int_equal(rank->grid_col_start, 0);
    assert_int_equal(story->grid_row_start, 0);
    assert_int_equal(story->grid_col_start, 1);
    assert_int_equal(rank2->grid_row_start, 2);
    assert_int_equal(rank2->grid_col_start, 0);
    assert_int_equal(second->grid_row_start, 2);
    assert_int_equal(second->grid_col_start, 1);

    pv_free(v);
    hp_document_free(doc);
}

/* A DATA table (no multi-link cell) keeps the grid, and a cell whose subtree has
 * exactly one <a href> is collected as a LINK run: clickable without breaking
 * column alignment (one run per cell is what the grid engine counts). */
static void test_build_single_link_cell_collected_as_link(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><table>"
        "<tr><td><a href='https://a.example/'>Alpha</a></td><td>plain</td></tr>"
        "<tr><td><a href='https://b.example/'>Beta</a></td><td>text</td></tr>"
        "</table></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *alpha = find_text(v, "Alpha");
    const pv_run *plain = find_text(v, "plain");
    assert_non_null(alpha);
    assert_non_null(plain);
    assert_int_equal(alpha->kind, PV_LINK);
    assert_string_equal(alpha->href, "https://a.example/");
    assert_int_equal(plain->kind, PV_TEXT);
    /* Still grid items of the same table (alignment preserved). */
    assert_true(alpha->cont_id >= 0);
    assert_int_equal(alpha->cont_id, plain->cont_id);
    assert_int_equal(alpha->cont_display, BX_DISPLAY_GRID);

    pv_free(v);
    hp_document_free(doc);
}

/* Legacy bgcolor attribute is the background fallback when no CSS background won
 * (like <font color> for the foreground). Hacker News' orange bar and beige page
 * are bgcolor attributes, not CSS. */
static void test_build_bgcolor_attr_fallback(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><table bgcolor='#ff6600'>"
        "<tr><td><a href='https://x.example/a'>one</a>"
        "<a href='https://x.example/b'>two</a></td></tr>"
        "</table></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *one = find_text(v, "one");
    assert_non_null(one);
    /* A table's background is its own box (it shows through the border-spacing); a
     * run inherits it only when no box carries it. */
    int boxed = 0;
    for (size_t i = 0; i < pv_box_count(v); ++i)
        if (pv_box_at(v, i)->bg_rgb == 0xff6600) boxed = 1;
    assert_true(one->bg_rgb == 0xff6600 || boxed);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_nested_table_not_flattened(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><table><tr><td>"
        "<table>"
        "<tr><td>1.</td><td>up</td><td>First Story</td></tr>"
        "<tr><td>2.</td><td>up</td><td>Second Story</td></tr>"
        "</table>"
        "</td></tr></table></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    /* Each inner cell is its own run... */
    const pv_run *first = find_text(v, "First Story");
    const pv_run *second = find_text(v, "Second Story");
    assert_non_null(first);
    assert_non_null(second);
    const pv_run *rank1 = find_text(v, "1.");
    assert_non_null(rank1);
    /* ...annotated as a 3-column grid item (the INNER table's column count)... */
    assert_int_equal(first->cont_display, BX_DISPLAY_GRID);
    assert_int_equal(first->cont_cols, 3);
    /* ...all sharing the one inner-table container id. */
    assert_int_equal(first->cont_id, second->cont_id);
    assert_int_equal(rank1->cont_id, first->cont_id);
    assert_true(first->cont_id >= 0);

    /* The two stories were NOT flattened into one run. */
    assert_null(find_text(v, "1. up First Story 2. up Second Story"));

    /* Each table ROW is its own block: the first cell of a row breaks to a new line,
     * the rest of the row share it (so an overflowing table degrades to one row per
     * line, not one blob). */
    assert_int_equal(rank1->block_break, 1);          /* first cell of row 1 breaks */
    const pv_run *up1 = NULL;                          /* 2nd cell of row 1: no break */
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text != NULL && strcmp(r->text, "up") == 0) { up1 = r; break; }
    }
    assert_non_null(up1);
    assert_int_equal(up1->block_break, 0);
    const pv_run *rank2 = find_text(v, "2.");          /* first cell of row 2 breaks */
    assert_non_null(rank2);
    assert_int_equal(rank2->block_break, 1);

    pv_free(v);
    hp_document_free(doc);
}

static void test_build_link_with_href(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>see <a href=\"https://e.example/x\">here</a> now</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *link = find_text(v, "here");
    assert_non_null(link);
    assert_int_equal(link->kind, PV_LINK);
    assert_string_equal(link->href, "https://e.example/x");

    const pv_run *before = find_text(v, "see ");
    assert_non_null(before);
    assert_int_equal(before->kind, PV_TEXT);
    assert_null(before->href);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_block_break_between_paragraphs(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>one</p><p>two</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *two = find_text(v, "two");
    assert_non_null(two);
    assert_int_equal(two->block_break, 1);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_skips_script_and_style(void **state) {
    (void)state;
    /* script is stripped by html_parse; style text must not leak into runs. */
    hp_document *doc = parse("<body><style>p{color:red}</style><p>visible</p>"
                             "<script>var x=1;</script></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_non_null(find_text(v, "visible"));
    assert_null(find_text(v, "p{color:red}"));
    assert_null(find_text(v, "var x=1;"));
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_inline_link_no_break_within_paragraph(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>a<a href=\"/b\">b</a>c</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    /* "a", link "b", "c" are all in the same block: only the first carries the
     * block break (from entering <p>); the inline link and trailing text do not. */
    const pv_run *b = find_text(v, "b");
    assert_non_null(b);
    assert_int_equal(b->kind, PV_LINK);
    assert_int_equal(b->block_break, 0);
    const pv_run *c = find_text(v, "c");
    assert_non_null(c);
    assert_int_equal(c->block_break, 0);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_image_with_dims(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>before</p>"
                            "<img src=\"https://e.example/logo.png\" alt=\"Logo\" width=\"200\" height=\"80\">"
                            "<p>after</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *img = find_image(v, "https://e.example/logo.png");
    assert_non_null(img);
    assert_int_equal(img->kind, PV_IMAGE);
    assert_string_equal(img->text, "Logo");
    assert_int_equal(img->img_w, 200);
    assert_int_equal(img->img_h, 80);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_image_unknown_dims(void **state) {
    (void)state;
    /* No width/height attributes => unknown (-1); a non-empty alt is kept. */
    hp_document *doc = parse("<body><img src=\"https://e.example/p.jpg\" alt=\"Photo\"></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *img = find_image(v, "https://e.example/p.jpg");
    assert_non_null(img);
    assert_int_equal(img->img_w, -1);
    assert_int_equal(img->img_h, -1);
    assert_string_equal(img->text, "Photo");
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_image_px_and_tracking_dims(void **state) {
    (void)state;
    /* Leading integer is parsed even with a unit suffix; a 1x1 beacon keeps its
     * declared dimensions so render_policy can classify it as a tracker. */
    hp_document *doc = parse("<body>"
                            "<img src=\"https://e.example/wide.png\" width=\"640px\" height=\"480px\">"
                            "<img src=\"https://t.example/beacon.gif\" width=\"1\" height=\"1\">"
                            "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *wide = find_image(v, "https://e.example/wide.png");
    assert_non_null(wide);
    assert_int_equal(wide->img_w, 640);
    assert_int_equal(wide->img_h, 480);
    const pv_run *beacon = find_image(v, "https://t.example/beacon.gif");
    assert_non_null(beacon);
    assert_int_equal(beacon->img_w, 1);
    assert_int_equal(beacon->img_h, 1);
    pv_free(v);
    hp_document_free(doc);
}

/* CSS width/height on a replaced element (inline <svg>) sizes its box even with no
 * width/height presentation attribute. This is layout, not author colour, so it
 * applies unconditionally. Regression: icons rendered at their viewBox natural
 * size (~100px) instead of the CSS 40px, blowing up flex rows (slashdot socials). */
static void test_build_svg_css_size(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>.s{width:40px;height:24px}</style></head>"
        "<body><svg class='s' viewBox='0 0 100 100'><rect width='100' height='100'/></svg></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *s = find_svg(v);
    assert_non_null(s);
    assert_int_equal(s->img_w, 40);
    assert_int_equal(s->img_h, 24);
    pv_free(v);
    hp_document_free(doc);
}

static pv_view *styled(hp_document *doc, const char *css) {
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, css, strlen(css), 0, &v), PV_OK);
    return v;
}

/* An <svg> in the flow keeps its box to itself (own_box_id: padding, margin, effects are drawn around
 * the picture) and sits in its parent's; an absolute one hangs from its own. Inside an absolute
 * parent it is still in that parent's flow. */
static void test_build_svg_own_box(void **state) {
    (void)state;
    static const struct { const char *css; int own, in_own; } t[] = {
        { "svg{padding:8px 12px}", 1, 0 },
        { "div{position:absolute;top:5px}svg{padding:8px 12px}", 1, 0 },
        { "svg{padding:8px 12px;position:absolute;top:0}", 0, 1 },
        { "i{color:red}", 0, 0 },
    };
    for (size_t k = 0; k < sizeof t / sizeof t[0]; ++k) {
        hp_document *doc = parse("<body><div><svg viewBox='0 0 9 9'><rect width='9' height='9'/></svg></div></body>");
        pv_view *v = styled(doc, t[k].css);
        const pv_run *s = find_svg(v);
        assert_non_null(s);
        assert_int_equal(s->own_box_id >= 0, t[k].own);
        int id = t[k].own ? s->own_box_id : t[k].in_own ? s->block_id : -1;
        if (id >= 0) {
            assert_int_equal(pv_box_at(v, (size_t)id)->pad_l, 12);
            if (t[k].own) assert_int_not_equal(s->block_id, id);
        }
        pv_free(v);
        hp_document_free(doc);
    }
}

/* vertical-align of a replaced element is its own: a keyword, or a length as PV_VALIGN_LEN. */
static void test_build_replaced_vertical_align(void **state) {
    (void)state;
    static const struct { const char *css; int va; } t[] = {
        { "svg{vertical-align:middle}", CSS_VA_MIDDLE },
        { "svg{vertical-align:-4px}", PV_VALIGN_LEN(-4) },
        { "svg{vertical-align:6px}", PV_VALIGN_LEN(6) },
        { "span{vertical-align:middle}", 0 },
    };
    for (size_t k = 0; k < sizeof t / sizeof t[0]; ++k) {
        hp_document *doc = parse("<body><span><svg viewBox='0 0 9 9'><rect width='9' height='9'/></svg> a</span></body>");
        pv_view *v = styled(doc, t[k].css);
        assert_int_equal(find_svg(v)->valign, t[k].va);
        pv_free(v);
        hp_document_free(doc);
    }
}

/* CSS 2.1 10.8.1: vertical-align on a blockified flex item (or a block) is not its text's. */
static void test_build_valign_stays_off_layout_items(void **state) {
    (void)state;
    static const struct { const char *css; int va; } t[] = {
        { "div{display:flex}span{vertical-align:top}", 0 },
        { "span{display:block;vertical-align:top}", 0 },
        { "span{vertical-align:top}", PV_VALIGN_LINE_TOP },
        { "div{display:inline-flex;vertical-align:top}span{display:inline}", 0 },
    };
    for (size_t k = 0; k < sizeof t / sizeof t[0]; ++k) {
        hp_document *doc = parse("<body><div><span>clock</span></div></body>");
        pv_view *v = styled(doc, t[k].css);
        const pv_run *r = find_text(v, "clock");
        assert_non_null(r);
        assert_int_equal(r->valign, t[k].va);
        pv_free(v);
        hp_document_free(doc);
    }
}

/* CSS 2.1 10.8.1 and 9.4.3: the inline elements around a text add up their baseline shifts (tenths
 * of a px) and their relative offsets; an atom keeps its own alignment and stops the sum. */
static void test_build_inline_text_shifts(void **state) {
    (void)state;
    static const struct { const char *html; int va, dx, dy; } t[] = {
        { "<p>a<sup>clock</sup></p>",                                           PV_RAISE(54), 0, 0 },
        { "<p>a<sub>clock</sub></p>",                                           PV_RAISE(-32), 0, 0 },
        { "<p>a<sup><a href=x>clock</a></sup></p>",                             PV_RAISE(54), 0, 0 },
        { "<p>a<span style='vertical-align:5px'><b style='vertical-align:-2px'>clock</b></span></p>",
                                                                                PV_RAISE(30), 0, 0 },
        { "<p>a<sup style='vertical-align:baseline;position:relative;top:-7px;left:3px'>clock</sup></p>",
                                                                                0, 30, -70 },
        { "<p>a<sup><span style='display:inline-block'>clock</span></sup></p>", 0, 0, 0 },
    };
    for (size_t k = 0; k < sizeof t / sizeof t[0]; ++k) {
        hp_document *doc = parse(t[k].html);
        pv_view *v = styled(doc, "p{font-size:16px}");
        const pv_run *r = find_text(v, "clock");
        assert_non_null(r);
        assert_int_equal(r->valign, t[k].va);
        assert_int_equal(r->rel_dx, t[k].dx);
        assert_int_equal(r->rel_dy, t[k].dy);
        pv_free(v);
        hp_document_free(doc);
    }
}

/* CSS 2.1 10.8.1, Fonts 4 2.9: `normal` and the font shorthand stop an inherited line-height. */
static void test_build_line_height_normal_stops_inheritance(void **state) {
    (void)state;
    static const struct { const char *css; int ls; } t[] = {
        { "body{line-height:2}", 200 },
        { "body{line-height:2}p{line-height:normal}", 0 },
        { "body{line-height:2}p{font:16px Arial}", 0 },
        { "body{line-height:2}p{font:16px/1.5 Arial}", 150 },
    };
    for (size_t k = 0; k < sizeof t / sizeof t[0]; ++k) {
        hp_document *doc = parse("<body><p>clock</p></body>");
        pv_view *v = styled(doc, t[k].css);
        assert_int_equal(find_text(v, "clock")->line_scale, t[k].ls);
        pv_free(v);
        hp_document_free(doc);
    }
}

/* CSS Backgrounds 3 4.3: the used width of a border whose style is none is 0, the UA's included. */
static void test_build_border_none_has_no_width(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div><b>x</b></div></body>");
    pv_view *v = styled(doc, "div{border:3px solid red;border-style:none solid;background:#468}");
    const pv_box_def *d = NULL;
    for (size_t i = 0; i < pv_box_count(v); ++i)
        if (pv_box_at(v, i)->bg_rgb == 0x446688) d = pv_box_at(v, i);
    assert_non_null(d);
    assert_int_equal(d->bord_tw, 0);
    assert_int_equal(d->bord_bw, 0);
    assert_int_equal(d->bord_lw, 3);
    assert_int_equal(d->bord_rw, 3);
    pv_free(v);
    hp_document_free(doc);
}

/* A declared zero width is a width, not `auto` (box_w 0 means none): a collapsed slider panel. */
static void test_build_zero_width_is_a_width(void **state) {
    (void)state;
    static const struct { const char *css; int w; } t[] = {
        { "div{width:0;overflow:hidden;background:#468}", 1 },
        { "div{width:auto;background:#468}", 0 },
    };
    for (size_t k = 0; k < sizeof t / sizeof t[0]; ++k) {
        hp_document *doc = parse("<body><div>x</div></body>");
        pv_view *v = styled(doc, t[k].css);
        int w = -1;
        for (size_t i = 0; i < pv_box_count(v); ++i)
            if (pv_box_at(v, i)->bg_rgb == 0x446688) w = pv_box_at(v, i)->box_w;
        assert_int_equal(w, t[k].w);
        pv_free(v);
        hp_document_free(doc);
    }
}

/* A percentage width travels symbolic, exactly like an <img>'s: only the layout knows the
 * containing block. */
static void test_build_svg_percent_width(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>div{width:14px;height:14px}svg{width:100%;height:100%}</style></head>"
        "<body><div><svg width='24' height='24' viewBox='0 0 24 24'>"
        "<rect width='24' height='24'/></svg></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *s = find_svg(v);
    assert_non_null(s);
    assert_int_equal(s->box_w_pct, 1000);
    assert_int_equal(s->img_h, 14);
    pv_free(v);
    hp_document_free(doc);
}

/* HTML 15.3.4 UA sheet: code/kbd/samp/tt are monospace and var/cite/dfn italic, and an
 * ancestor's family (or @font-face) does not reach inside them -- only one declared on the
 * element itself or nearer the text wins. */
static void test_build_ua_mono_and_italic_tags(void **state) {
    (void)state;
    static const char CSS[] = "body{font-family:Georgia,serif} .own{font-family:sans-serif}";
    hp_document *doc = parse(
        "<body><p>t <code>c1</code> <kbd>k1</kbd> <samp>s1</samp> <tt>t1</tt>"
        " <var>v1</var> <cite>ci1</cite> <dfn>d1</dfn> <code class='own'>o1</code>"
        " <code><span class='own'>n1</span></code></p>"
        "<pre style='white-space:pre-wrap'>p1</pre></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const char *mono[] = { "c1", "k1", "s1", "t1", "p1" };
    for (size_t i = 0; i < 5; ++i) {
        const pv_run *r = find_text(v, mono[i]);
        assert_non_null(r);
        assert_int_equal(r->font_family, CSS_FF_MONO);
    }
    const char *ital[] = { "v1", "ci1", "d1" };
    for (size_t i = 0; i < 3; ++i) {
        const pv_run *r = find_text(v, ital[i]);
        assert_non_null(r);
        assert_int_equal(r->italic, 1);
    }
    assert_int_equal(find_text(v, "o1")->font_family, CSS_FF_SANS);
    assert_int_equal(find_text(v, "n1")->font_family, CSS_FF_SANS);
    assert_int_equal(find_text(v, "t ")->font_family, CSS_FF_SERIF);
    pv_free(v);
    hp_document_free(doc);
}

/* A newline that ENDS a text node is still a forced break: in
 * `<pre>A1\n<span>B2</span>` the span starts the next line (python.org's
 * highlighted code: every `...` prompt is a span right after a newline). */
static void test_build_pre_trailing_newline_breaks(void **state) {
    (void)state;
    hp_document *doc = parse("<body><pre>A1\n<span>B2</span> b\nC3 <b>D4</b>\n</pre><p>after</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, "", 0, 0, &v), PV_OK);
    const pv_run *b2 = find_text(v, "B2"), *d4 = find_text(v, "D4"), *after = find_text(v, "after");
    assert_non_null(b2); assert_non_null(d4); assert_non_null(after);
    assert_true(b2->block_break);
    assert_int_equal(b2->br_line & PV_BR_CONT, PV_BR_CONT);
    assert_false(d4->block_break);                      /* mid-line inline stays */
    assert_true(after->block_break);
    assert_int_equal(after->br_line & PV_BR_CONT, 0);   /* a new block, not a pre line */
    pv_free(v);
    hp_document_free(doc);
}

/* white-space is INHERITED: a block inside a <pre> (one `<div class=line>` per source line,
 * the shape of every editor-rendered code sample: React, CodeMirror, Shiki) keeps its
 * indentation. The leading spaces that open the line are content, not a collapsible gap
 * (CSS Text 3 4.1.1 applies to `normal`/`nowrap`/`pre-line` only). Measured on react.dev:
 * every line of the hero sample started at column 0. An author `white-space:normal` on the
 * line still collapses. */
static void test_build_pre_inherited_by_child_blocks(void **state) {
    (void)state;
    static const char CSS[] = ".n{white-space:normal}";
    hp_document *doc = parse("<body><pre><code><div>f() {</div><div>  <span>ret</span>  1;</div>"
                             "<div class=n>  <span>coll</span></div></code></pre></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *ind = find_text(v, "  ");
    assert_non_null(ind);
    assert_true(ind->block_break);                       /* the indent OPENS the line */
    assert_int_equal(ind->white_space, CSS_WS_PRE);
    assert_non_null(find_text(v, "  1;"));               /* inner run spaces preserved */
    const pv_run *ret = find_text(v, "ret");
    assert_non_null(ret);
    assert_false(ret->block_break);                      /* same line as its indent */
    assert_int_equal(ret->white_space, CSS_WS_PRE);
    const pv_run *coll = find_text(v, "coll");
    assert_non_null(coll);
    assert_true(coll->block_break);                      /* author normal: gap dropped */
    pv_free(v);
    hp_document_free(doc);
}

/* A floated replaced element does not begin its line (CSS 2.1 9.5: it is out of flow), so
 * the source newline after `<img style=float:left>` is white space at the START of the line
 * and is removed (CSS Text 3 4.1.2). Emitted, it made an empty line box beside the float and
 * the next float (`.tagline{float:right}`) was placed below the logo instead of beside it:
 * sqlite.org's header. A float after real text still leaves the gap between words. */
static void test_build_space_after_leading_float_img_dropped(void **state) {
    (void)state;
    static const char CSS[] = ".l{float:left;width:200px;height:100px}.r{float:right}";
    hp_document *doc = parse("<body><img class=l alt=L src=a.png>\n<div class=r>T</div>"
                             "<p>w1 <img class=l alt=M src=b.png> w2</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    for (size_t i = 0; i < v->count; ++i) {
        const pv_run *r = &v->runs[i];
        if (r->text != NULL && strcmp(r->text, " ") == 0) fail_msg("blank line box at run %zu", i);
    }
    const pv_run *w2 = find_text(v, " w2");
    assert_non_null(w2);                                 /* the mid-line space survives */
    assert_false(w2->block_break);
    pv_free(v);
    hp_document_free(doc);
}

/* An inline element's background is its OWN glyphs' fill, not a band across its block's
 * line (CSS 2.1 10.6.1): `<p style=text-align:center><a style=background:orange>` painted a
 * 1000px orange bar (gnu.org). The run says where its background came from. */
static void test_build_bg_inline_flag(void **state) {
    (void)state;
    static const char CSS[] = ".o{background:#ffa500} .blk{background:#eeeeee}";
    hp_document *doc = parse("<body><p><a class=o href=x>Donate</a></p>"
                             "<div class=blk>band</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *a = find_text(v, "Donate"), *b = find_text(v, "band");
    assert_non_null(a); assert_non_null(b);
    assert_int_equal(a->bg_rgb, 0xffa500);
    assert_int_equal(a->bg_inline, 1);
    assert_int_equal(b->bg_inline, 0);                  /* the block's box paints it */
    pv_free(v);
    hp_document_free(doc);
}

/* An auto width is the definite height through aspect-ratio (CSS Sizing 4 5.1), unless a column stretches it. */
static void test_build_width_from_aspect_ratio(void **state) {
    (void)state;
    static const struct { const char *css; int w; } k[] = {
        { "#c{height:60px;aspect-ratio:2/1;background:#eee}", 120 },
        { "#c{height:60px;aspect-ratio:1;box-sizing:border-box;padding:5px;background:#eee}", 60 },
        { "#c{height:60px;aspect-ratio:1;padding:5px;background:#eee}", 60 },
        { "#c{height:60px;aspect-ratio:1;width:fit-content;background:#eee}", 60 },
        { "#c{height:60px;aspect-ratio:1;width:90px;background:#eee}", 90 },
        { "#p{display:flex;height:50px}#c{aspect-ratio:1;background:#eee}", 50 },
        { "#p{display:flex;flex-direction:column}#c{height:60px;aspect-ratio:1;background:#eee}", 0 },
        { "#p{display:flex;flex-direction:column;align-items:center}#c{height:60px;aspect-ratio:1;background:#eee}", 60 },
        { "#c{min-height:60px;aspect-ratio:1;background:#eee}", 0 },
    };
    for (size_t i = 0; i < sizeof k / sizeof *k; ++i) {
        hp_document *doc = parse("<body><div id=p><div id=c>word</div></div></body>");
        pv_view *v = NULL;
        assert_int_equal(pv_build_styled(doc, 0, 0, 0, k[i].css, strlen(k[i].css), 0, &v), PV_OK);
        const pv_run *r = find_text(v, "word");
        assert_non_null(r);
        assert_true(r->block_id >= 0);
        assert_int_equal(pv_box_at(v, (size_t)r->block_id)->box_w, k[i].w);
        pv_free(v);
        hp_document_free(doc);
    }
}

/* `width:0` is a width; a min-width beats it, percentages included. */
static void test_build_zero_width_takes_min_width(void **state) {
    (void)state;
    static const struct { const char *css; int w, pct; } k[] = {
        { "#c{width:0;background:#eee}", 1, 0 },
        { "#c{width:0;min-width:100%;background:#eee}", 0, 1000 },
        { "#c{width:0;min-width:174px;background:#eee}", 174, 0 },
        { "#c{width:90px;min-width:100%;background:#eee}", 90, 0 },
    };
    for (size_t i = 0; i < sizeof k / sizeof *k; ++i) {
        hp_document *doc = parse("<body><div id=c>word</div></body>");
        pv_view *v = NULL;
        assert_int_equal(pv_build_styled(doc, 0, 0, 0, k[i].css, strlen(k[i].css), 0, &v), PV_OK);
        const pv_run *r = find_text(v, "word");
        assert_non_null(r);
        assert_true(r->block_id >= 0);
        assert_int_equal(pv_box_at(v, (size_t)r->block_id)->box_w, k[i].w);
        assert_int_equal(pv_box_at(v, (size_t)r->block_id)->box_w_pct, k[i].pct);
        pv_free(v);
        hp_document_free(doc);
    }
}

/* A box is as tall as the floats inside it when it is a block formatting context or its last
 * in-flow child clears them (CSS 2.1 10.6.7, 9.5.2). */
/* <style media> is a media query list (HTML 4.2.6), and equal texts under different media are
 * different sheets. */
static void test_style_media_gates(void **state) {
    (void)state;
    static const struct { const char *styles; int bg; } k[] = {
        { "<style media=print>p{background:#f00}</style>", -1 },
        { "<style media='screen, print'>p{background:#f00}</style>", 0xff0000 },
        { "<style media='(max-width:5px)'>p{background:#f00}</style>", -1 },
        { "<style media=all>p{background:#f00}</style>", 0xff0000 },
        { "<style>p{background:#f00}</style><style media=print>p{background:#f00}</style>", 0xff0000 },
        { "<style media=print>}p{background:#f00}</style>", -1 },          /* never closes the wrapper */
        { "<style media=print>p{background:#f00</style><style>p{background:#0f0}</style>", 0x00ff00 },
    };
    for (size_t i = 0; i < sizeof k / sizeof *k; ++i) {
        char h[256];
        (void)snprintf(h, sizeof h, "%s<body><p>word</p></body>", k[i].styles);
        hp_document *doc = parse(h);
        pv_view *v = NULL;
        assert_int_equal(pv_build_styled(doc, 0, 0, 0, NULL, 0, 0, &v), PV_OK);
        const pv_run *r = find_text(v, "word");
        assert_non_null(r);
        int bg = (r->block_id >= 0) ? pv_box_at(v, (size_t)r->block_id)->bg_rgb : r->bg_rgb;
        if (bg != k[i].bg) fail_msg("case %zu: %x", i, (unsigned)bg);
        pv_free(v);
        hp_document_free(doc);
    }
}

/* Two blocks of an out-of-flow region are two lines of it; its first run still breaks nothing. */
static void test_oof_region_blocks_break(void **state) {
    (void)state;
    static const char css[] = ".a{position:absolute}";
    hp_document *doc = parse("<body>one <div class=a><p>first</p><p>second</p><div>third</div></div> tail</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, css, sizeof css - 1, 0, &v), PV_OK);
    assert_int_equal(find_text(v, "first")->block_break, 0);
    assert_int_equal(find_text(v, "second")->block_break, 1);
    assert_int_equal(find_text(v, "third")->block_break, 1);
    assert_int_equal(find_text(v, " tail")->block_break, 0);   /* still the line of "one" */
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_holds_floats_flag(void **state) {
    (void)state;
    static const struct { const char *css, *tail; int want; } k[] = {
        { "", "", 0 },
        { "#c{overflow:hidden}", "", 2 },   /* a formatting context of its own */
        { "#c:after{content:'';display:block;clear:both}", "", 1 },
        { "#c::after{content:' ';display:table;clear:both}", "", 1 },
        { "#c:after{content:'';display:block}", "", 0 },
        { "#c:after{content:'';clear:both}", "", 0 },
        { "hr{clear:both}", "<hr>", 1 },
        { ".x{clear:both}", "<div class=x></div> \n", 1 },
        { ".x{clear:both}", "<div class=x></div>tail", 0 },
    };
    for (size_t i = 0; i < sizeof k / sizeof *k; ++i) {
        char h[256], css[256];
        int cn = snprintf(css, sizeof css, ".f{float:right}#c{background:#eee}%s", k[i].css);
        (void)snprintf(h, sizeof h, "<body><div id=c><div class=f>word</div>%s</div></body>", k[i].tail);
        hp_document *doc = parse(h);
        pv_view *v = NULL;
        assert_int_equal(pv_build_styled(doc, 0, 0, 0, css, (size_t)cn, 0, &v), PV_OK);
        const pv_run *r = find_text(v, "word");
        assert_non_null(r);
        int b = r->block_id;
        while (b >= 0 && pv_box_at(v, (size_t)b)->bg_rgb != 0xeeeeee) b = pv_box_at(v, (size_t)b)->parent_id;
        assert_true(b >= 0);
        if (pv_box_at(v, (size_t)b)->holds_floats != k[i].want) fail_msg("case %zu", i);
        pv_free(v);
        hp_document_free(doc);
    }
}


/* The static position of an absolutely positioned box comes from its hypothetical box with
 * its OWN display (CSS 2.1 10.3.7): an inline `<span>` stays on the line, a `<p>` starts a
 * new one. The box says which. */
static void test_build_oof_inline_static_flag(void **state) {
    (void)state;
    static const char CSS[] = ".ab{position:absolute;top:0}";
    hp_document *doc = parse("<body><p>text <span class=ab>s1</span></p><p class=ab>p1</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *sp = find_text(v, "s1"), *pp = find_text(v, "p1");
    assert_non_null(sp); assert_non_null(pp);
    assert_true(sp->block_id >= 0 && pp->block_id >= 0);
    assert_int_equal(pv_box_at(v, (size_t)sp->block_id)->oof_inline, 1);
    assert_int_equal(pv_box_at(v, (size_t)pp->block_id)->oof_inline, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* An author `width:auto; height:auto` beats the <img width height> attributes (HTML 15.4.3
 * maps them to zero-specificity hints), and a percentage attribute is never a px size:
 * go.dev's `<img width="30%" height="48">` logos with `width:auto;height:auto` painted 30x48. */
static void test_build_img_css_auto_beats_attributes(void **state) {
    (void)state;
    static const char CSS[] = ".a{width:auto;height:auto}";
    hp_document *doc = parse("<body><img class=a width=40 height=48 src=a.png alt=A>"
                             "<img width=30% height=20 src=b.png alt=B>"
                             "<img width=40 height=48 src=c.png alt=C></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *a = find_text(v, "A"), *b = find_text(v, "B"), *c = find_text(v, "C");
    assert_non_null(a); assert_non_null(b); assert_non_null(c);
    assert_true(a->img_w <= 0 && a->img_h <= 0);        /* intrinsic size decides */
    assert_true(b->img_w <= 0);                         /* 30% is not 30px */
    assert_int_equal(b->img_h, 20);
    assert_int_equal(c->img_w, 40);                     /* no CSS: the attributes */
    assert_int_equal(c->img_h, 48);
    pv_free(v);
    hp_document_free(doc);
}

/* The source newlines of a <pre> are forced line breaks INSIDE one block: the first line
 * opens the block (its margins), the rest only start a new line (PV_BR_CONT), or the
 * <pre>'s 1em margins were laid out again between every two lines. */
static void test_build_pre_lines_are_one_block(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>a</p><pre>aaa\nbbb\nccc</pre></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, "", 0, 0, &v), PV_OK);
    const pv_run *l1 = find_text(v, "aaa"), *l2 = find_text(v, "bbb"), *l3 = find_text(v, "ccc");
    assert_true(l1->block_break && l2->block_break && l3->block_break);
    assert_int_equal(l1->br_line & PV_BR_CONT, 0);
    assert_int_equal(l2->br_line & PV_BR_CONT, PV_BR_CONT);
    assert_int_equal(l3->br_line & PV_BR_CONT, PV_BR_CONT);
    pv_free(v);
    hp_document_free(doc);

    doc = parse("<body><pre>aaa\n\nccc</pre></body>");
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, "", 0, 0, &v), PV_OK);
    const pv_run *blank = find_text(v, "");
    assert_non_null(blank);
    assert_int_equal(blank->br_line & (PV_BR_EMPTY | PV_BR_CONT), PV_BR_EMPTY | PV_BR_CONT);
    pv_free(v);
    hp_document_free(doc);
}

/* Generic monospace has its own default size (12 px, FC_MONO_DEFAULT_PX): only when the
 * size still derives from the initial `medium` and the family is the bare generic. */
static void test_build_generic_mono_default_size(void **state) {
    (void)state;
    static const char CSS[] = ".m{font-family:Menlo,monospace} .g{font-family:monospace}";
    hp_document *doc = parse(
        "<body><p>t <code>c1</code> <code class='m'>m1</code> <span class='g'>g1</span></p>"
        "<pre>p1</pre><h1>h <code>h1c</code></h1></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_int_equal(find_text(v, "t ")->font_scale, 0);
    assert_int_equal(find_text(v, "c1")->font_scale, 75 * CSS_FONT_PCT);
    assert_int_equal(find_text(v, "g1")->font_scale, 75 * CSS_FONT_PCT);
    assert_int_equal(find_text(v, "p1")->font_scale, 75 * CSS_FONT_PCT);
    assert_int_equal(find_text(v, "m1")->font_scale, 0);
    const pv_run *hc = find_text(v, "h1c");
    assert_int_equal(hc->font_scale, 75 * CSS_FONT_PCT);
    assert_int_equal(hc->font_abs, 0);
    pv_free(v);
    hp_document_free(doc);

    static const char ABS[] = "body{font-size:16px}";
    doc = parse("<body><p>t <code>c2</code></p></body>");
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, ABS, sizeof ABS - 1, 0, &v), PV_OK);
    assert_int_equal(find_text(v, "c2")->font_scale, 100 * CSS_FONT_PCT);
    pv_free(v);
    hp_document_free(doc);
}

/* `svg{fill:currentColor}` (the octicon idiom) must ride the run as the element's
 * own text colour, not as the CC_COLOR_CURRENT sentinel: the painter would seed both
 * fill and currentColor from it and draw the default black (github's header mark). */
static void test_build_svg_fill_current_color_takes_text_color(void **state) {
    (void)state;
    static const char CSS[] = "svg{fill:currentColor}";
    hp_document *doc = parse(
        "<body style='color:#ffffff'><svg viewBox='0 0 10 10' width='10' height='10'>"
        "<rect width='10' height='10'/></svg></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *s = find_svg(v);
    assert_non_null(s);
    assert_int_equal(s->fg_rgb, 0xffffff);
    pv_free(v);
    hp_document_free(doc);
}

/* `.icon{height:1rem;width:1rem}` over `<svg><use href=#a>` (Violentmonkey's toolbar): the used size
 * is the viewport the symbol fills, over whatever the attributes say. */
static void test_svg_without_viewbox_knows_its_used_size(void **state) {
    (void)state;
    static const char CSS[] = "svg{height:1rem;width:20px}";
    static const char *const ATTR[] = { "", " width='300' height='100%'" };
    for (int i = 0; i < 2; ++i) {
        char h[512];
        snprintf(h, sizeof h, "<body><p><svg%s><symbol id=a viewBox='0 0 10 10'><path d='M0 0h10v10z'/></symbol>"
                              "<use href='#a'></use></svg></p></body>", ATTR[i]);
        hp_document *doc = parse(h);
        pv_view *v = NULL;
        assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
        const pv_run *s = find_svg(v);
        assert_non_null(s);
        sv_image *im = (sv_image *)malloc(sizeof *im);
        assert_non_null(im);
        assert_int_equal(sv_parse_ex(s->text, strlen(s->text), im, 0), SV_OK);
        assert_true(im->width == 20.0 && im->height == 16.0);
        assert_true(im->shapes[0].m[0] == 1.6 && im->shapes[0].m[4] == 2.0);
        free(im);
        pv_free(v);
        hp_document_free(doc);
    }
}

/* A viewBox-only inline <svg> (no width/height attribute AND no CSS width/height of
 * its own) has NO intrinsic pixel size: per CSS 2.1 its used width is 100% of its
 * containing block, height by the viewBox ratio -- exactly what a browser does. So it
 * fills the CONTENT width of its nearest definite-width ancestor, NOT its raw viewBox
 * extent. Regression: slashdot's social icons (viewBox `0 260 1792 1260` inside
 * `a{width:1.25rem}`) ballooned to hundreds of px instead of 20; the height is left
 * unset (-1) so the render step derives it from the viewBox aspect. */
static void test_build_svg_fills_narrow_ancestor(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>a.ico{display:block;width:20px}</style></head>"
        "<body><a class='ico'><svg viewBox='0 260 1792 1260'>"
        "<path d='M711 1128l484-250-484-253z'/></svg></a></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *s = find_svg(v);
    assert_non_null(s);
    assert_int_equal(s->img_w, 20);   /* fills the 20px containing block */
    assert_int_equal(s->img_h, -1);   /* height derived from the viewBox at render */
    pv_free(v);
    hp_document_free(doc);
}

/* The containing block is the CONTENT box: with box-sizing:border-box (the ubiquitous
 * `*{box-sizing:border-box}` reset) the ancestor's declared width includes its padding,
 * so the viewBox-only child fills width minus horizontal padding (30 -> 30-2*5 = 20). */
static void test_build_svg_fills_border_box_ancestor(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>div.box{box-sizing:border-box;width:30px;padding:5px}</style></head>"
        "<body><div class='box'><svg viewBox='0 0 100 50'>"
        "<rect width='100' height='50'/></svg></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *s = find_svg(v);
    assert_non_null(s);
    assert_int_equal(s->img_w, 20);
    assert_int_equal(s->img_h, -1);
    pv_free(v);
    hp_document_free(doc);
}

/* No ancestor sets a definite px width -> the viewBox-only SVG keeps its size unset
 * (-1), so the render step fills the available content width (behavior unchanged). A
 * percentage-width ancestor is not resolvable in this flat builder and must NOT be
 * mistaken for a definite constraint. */
static void test_build_svg_no_ancestor_width_unset(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>div.pct{width:50%}</style></head>"
        "<body><div class='pct'><svg viewBox='0 0 100 50'>"
        "<rect width='100' height='50'/></svg></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *s = find_svg(v);
    assert_non_null(s);
    assert_int_equal(s->img_w, -1);
    assert_int_equal(s->img_h, -1);
    pv_free(v);
    hp_document_free(doc);
}

/* A floated element's width must define its float column even when the text it wraps
 * sits under width-less inner wrappers (a padding-only <div>/<header>). The nearest-hbox
 * resolution stops at the inner wrapper (no width), so the float element's own width is
 * captured at the float boundary and rides every descendant run as float_w. Regression: each
 * slashdot `.grid_24` story (width:99.8% on the <article>, body nested under wrappers)
 * was treated as width-less, so the float band split the row evenly and N full-width
 * stories collapsed into N thin side-by-side columns. */
static void test_build_float_width_from_float_element(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>.col{float:left;width:99.8%}.inner{padding:10px}</style></head>"
        "<body><div class='col'><div class='inner'>"
        "<h2>Head</h2><p>Body text of the story.</p></div></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *p = find_text(v, "Body text of the story.");
    assert_non_null(p);
    assert_true(p->float_id >= 0);       /* inside the float */
    /* the float element's 99.8% rides every descendant run as the COLUMN width
     * (float_w_pct, resolved once by the band packer), never as the runs' own box
     * width, which the painter would resolve a second time against the column */
    assert_int_equal(p->float_w_pct, 998);
    assert_int_equal(p->box_w_pct, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* A width-less float stays width-less (box_w_pct 0): the float band still splits the
 * leftover evenly, so shrink-to-fit floats are unchanged by the capture above. */
static void test_build_float_widthless_stays_unset(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>.col{float:left}.inner{padding:10px}</style></head>"
        "<body><div class='col'><div class='inner'>"
        "<p>Shrink to fit float.</p></div></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *p = find_text(v, "Shrink to fit float.");
    assert_non_null(p);
    assert_true(p->float_id >= 0);
    assert_int_equal(p->box_w_pct, 0);
    assert_int_equal(p->box_w, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* An author CSS width/height wins over the width/height presentation attribute
 * (presentation attrs sit at ~zero specificity below the author sheet). */
static void test_build_image_css_size_overrides_attr(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>.icon{width:32px;height:32px}</style></head>"
        "<body><img class='icon' src='https://e.example/i.png' width='200' height='80'></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *img = find_image(v, "https://e.example/i.png");
    assert_non_null(img);
    assert_int_equal(img->img_w, 32);
    assert_int_equal(img->img_h, 32);
    pv_free(v);
    hp_document_free(doc);
}

/* A responsive-image rule (max-width:100%;height:auto) leaves the intrinsic/attr
 * size intact: width stays auto, height:auto is not a px override. */
static void test_build_image_auto_size_keeps_attr(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>img{max-width:100%;height:auto}</style></head>"
        "<body><img src='https://e.example/p.png' width='640' height='480'></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *img = find_image(v, "https://e.example/p.png");
    assert_non_null(img);
    assert_int_equal(img->img_w, 640);
    assert_int_equal(img->img_h, 480);
    pv_free(v);
    hp_document_free(doc);
}

/* An empty flex item with flex-grow (a nav spacer: <span class="grow"></span> with
 * flex:1) must be emitted as a placeholder run so it participates in the flex line
 * and consumes the free space. Otherwise it is dropped and the grow distribution
 * collapses: the trailing "Sign in" button stays packed left instead of pushed to
 * the far right. Only decorated empty leaves used to get a placeholder. */
static void test_build_empty_flex_grow_spacer(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>.nav{display:flex}.grow{flex:1}</style>"
        "<div class='nav'><span>L</span><span class='grow'></span><span>R</span></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *spacer = NULL;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->cont_id >= 0 && r->flex_grow > 0
            && r->text != NULL && r->text[0] == '\0') { spacer = r; break; }
    }
    assert_non_null(spacer);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_image_in_skipped_subtree_ignored(void **state) {
    (void)state;
    /* An <img> inside an always-skipped container (media fallback) emits no run;
     * inside a <button> it is the button's face and does (HTML Rendering 15.5.3). */
    hp_document *doc = parse("<body><video><img src=\"https://e.example/x.png\"></video>"
                            "<button type=button><img src=\"https://e.example/y.png\">"
                            "</button><p>visible</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_null(find_image(v, "https://e.example/x.png"));
    assert_non_null(find_image(v, "https://e.example/y.png"));
    assert_non_null(find_text(v, "visible"));
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_noscript_shown_when_js_off(void **state) {
    (void)state;
    /* JS off (the default): a no-JS browser renders the <noscript> fallback. */
    hp_document *doc = parse("<body><noscript><p>enable-js-fallback</p></noscript>"
                            "<p>visible</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_non_null(find_text(v, "enable-js-fallback"));
    assert_non_null(find_text(v, "visible"));
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_noscript_hidden_when_js_on(void **state) {
    (void)state;
    /* JS on: the <noscript> fallback is suppressed (the script would run instead). */
    hp_document *doc = parse("<body><noscript><p>enable-js-fallback</p></noscript>"
                            "<p>visible</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_ex(doc, 1, &v), PV_OK);
    assert_null(find_text(v, "enable-js-fallback"));
    assert_non_null(find_text(v, "visible"));
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_image_without_src_ignored(void **state) {
    (void)state;
    /* A bare <img> with no src, no alt and no dimensions paints nothing. */
    hp_document *doc = parse("<body><img><p>kept</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    for (size_t i = 0; i < pv_count(v); ++i) {
        assert_int_not_equal(pv_at(v, i)->kind, PV_IMAGE);
    }
    assert_non_null(find_text(v, "kept"));
    pv_free(v);
    hp_document_free(doc);
}

/* HTML §4.8.3: an <img> with no resolvable source is broken, not absent --
 * its alt text still renders (Firefox shows "orphan" inline). */
static void test_build_image_without_src_alt_emits_broken(void **state) {
    (void)state;
    hp_document *doc = parse("<body><img alt=\"orphan\"><p>kept</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *img = find_image(v, "");
    assert_non_null(img);
    assert_string_equal(img->text, "orphan");
    assert_non_null(find_text(v, "kept"));
    pv_free(v);
    hp_document_free(doc);
}

/* Declared width+height reserve the box even with no source (the blocked-
 * thumbnail probe: <img width="200" height="280"> with no src). */
static void test_build_image_without_src_dims_emit_broken(void **state) {
    (void)state;
    hp_document *doc = parse("<body><img width=\"200\" height=\"280\"><p>kept</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *img = find_image(v, "");
    assert_non_null(img);
    assert_int_equal(img->img_w, 200);
    assert_int_equal(img->img_h, 280);
    pv_free(v);
    hp_document_free(doc);
}

/* An <img> with no plain src but a srcset falls back to the first srcset
 * candidate -- the common shape of responsive-image markup (<picture><source
 * srcset=...> siblings are invisible to this loop; a bare <img srcset=...> with
 * no src is also common in lazy-loading libraries). */
static void test_build_image_srcset_fallback_when_no_src(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><img srcset=\"https://e.example/a.jpg 1x, https://e.example/b.jpg 2x\" "
        "alt=\"responsive\"></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *img = find_image(v, "https://e.example/a.jpg");
    assert_non_null(img);
    assert_string_equal(img->text, "responsive");
    assert_null(find_image(v, "https://e.example/b.jpg"));
    pv_free(v);
    hp_document_free(doc);
}

/* A plain src, when present, always wins over srcset -- no fallback needed. */
static void test_build_image_plain_src_wins_over_srcset(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><img src=\"https://e.example/plain.jpg\" "
        "srcset=\"https://e.example/other.jpg 1x\"></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_non_null(find_image(v, "https://e.example/plain.jpg"));
    assert_null(find_image(v, "https://e.example/other.jpg"));
    pv_free(v);
    hp_document_free(doc);
}

/* A single srcset candidate with no descriptor at all (just a bare URL) is still
 * picked up. */
static void test_build_image_srcset_single_no_descriptor(void **state) {
    (void)state;
    hp_document *doc =
        parse("<body><img srcset=\"https://e.example/solo.jpg\"></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_non_null(find_image(v, "https://e.example/solo.jpg"));
    pv_free(v);
    hp_document_free(doc);
}

/* A data: URI candidate in srcset must not be truncated at its internal
 * ";base64," comma -- that comma is part of the URL, not a candidate separator. */
static void test_build_image_srcset_data_url_not_truncated_at_comma(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><img srcset=\"data:image/png;base64,QUFBQQ== 1x, "
        "https://e.example/fallback.jpg 2x\"></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_non_null(find_image(v, "data:image/png;base64,QUFBQQ=="));
    assert_null(find_image(v, "https://e.example/fallback.jpg"));
    pv_free(v);
    hp_document_free(doc);
}

/* Neither src nor srcset (or an empty/whitespace-only srcset): nothing to show,
 * same as the existing no-src case. */
static void test_build_image_no_src_and_no_srcset_ignored(void **state) {
    (void)state;
    /* Whitespace-only srcset is unusable, but the alt still shows: broken. */
    hp_document *doc = parse("<body><img alt=\"orphan\" srcset=\"   \">"
                            "<p>kept</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *img = find_image(v, "");
    assert_non_null(img);
    assert_string_equal(img->text, "orphan");
    assert_non_null(find_text(v, "kept"));
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_empty_document(void **state) {
    (void)state;
    hp_document *doc = parse("<html><head><title>t</title></head><body></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_non_null(v);
    /* No visible body text => no runs (title lives outside the body view). */
    assert_int_equal((int)pv_count(v), 0);
    pv_free(v);
    hp_document_free(doc);
}

/* The pure model defaults a run's author color to -1 (none); pv_set_color sets it
 * on the most recent run and is a safe no-op on an empty view. */
static void test_set_color_model(void **state) {
    (void)state;
    pv_view *v = pv_new();
    pv_set_color(v, 0x102030); /* no-op: empty view */
    assert_int_equal((int)pv_count(v), 0);

    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, "x", NULL), PV_OK);
    assert_int_equal(pv_at(v, 0)->fg_rgb, -1); /* default */
    assert_int_equal(pv_at(v, 0)->bg_rgb, -1); /* default */
    pv_set_color(v, 0x123456);
    assert_int_equal(pv_at(v, 0)->fg_rgb, 0x123456);
    pv_set_bgcolor(v, 0x654321);
    assert_int_equal(pv_at(v, 0)->bg_rgb, 0x654321);

    pv_set_color(NULL, 0);    /* NULL-safe */
    pv_set_bgcolor(NULL, 0);  /* NULL-safe */
    pv_free(v);
}

/* pv_build extracts the author foreground color: inline style "color:" and the
 * legacy <font color>; the nearest ancestor that sets a color wins (inheritance);
 * background-color is never mistaken for color; an unparseable value yields -1. */
static void test_build_author_color(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body>"
        "<p style='color:#ff0000'>red text</p>"
        "<p style='background-color:#00ff00'>plain text</p>"
        "<font color='blue'>blue text</font>"
        "<p style='color:bogusvalue'>fallback text</p>"
        "<div style='color:#112233'><span>inherited text</span></div>"
        "<div style='background-color:#abcdef'><span>bg inherited</span></div>"
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *red = find_text(v, "red text");
    assert_non_null(red);
    assert_int_equal(red->fg_rgb, 0xff0000);
    assert_int_equal(red->bg_rgb, -1); /* no background-color set */

    const pv_run *plain = find_text(v, "plain text");
    assert_non_null(plain);
    assert_int_equal(plain->fg_rgb, -1); /* background-color is not color */
    /* A block paints its own border box (CSS 2.1 14.2.1): the author background-color lives
     * on the BOX, and the run carries no band of its own over it. */
    assert_true(plain->block_id >= 0);
    assert_int_equal(pv_box_at(v, (size_t)plain->block_id)->bg_rgb, 0x00ff00);
    assert_int_equal(plain->bg_rgb, -1);

    const pv_run *bg_inh = find_text(v, "bg inherited");
    assert_non_null(bg_inh);
    assert_true(bg_inh->block_id >= 0);   /* the nearest ancestor's box paints it */
    assert_int_equal(pv_box_at(v, (size_t)bg_inh->block_id)->bg_rgb, 0xabcdef);
    assert_int_equal(bg_inh->bg_rgb, -1);
    assert_int_equal(bg_inh->fg_rgb, -1);

    const pv_run *blue = find_text(v, "blue text");
    assert_non_null(blue);
    assert_int_equal(blue->fg_rgb, 0x0000ff);

    const pv_run *fallback = find_text(v, "fallback text");
    assert_non_null(fallback);
    assert_int_equal(fallback->fg_rgb, -1); /* unparseable value */

    const pv_run *inherited = find_text(v, "inherited text");
    assert_non_null(inherited);
    assert_int_equal(inherited->fg_rgb, 0x112233); /* nearest ancestor with color */

    pv_free(v);
    hp_document_free(doc);
}

/* Gradient text (2026-07-19): an element with background gradient +
 * background-clip:text hands its gradient to the text runs inside it
 * (nearest-ancestor resolution, like color). */
static void test_gradient_text_runs(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>"
        "h1 { background: linear-gradient(90deg, #ff0000, #0000ff);"
        "     -webkit-background-clip: text;"
        "     -webkit-text-fill-color: transparent; }"
        "</style></head><body>"
        "<h1>Gradient headline</h1>"
        "<p>plain</p>"
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *g = find_text(v, "Gradient headline");
    assert_non_null(g);
    assert_int_equal(g->grad_text_n, 2);
    assert_int_equal(g->grad_text_angle, 90);
    assert_int_equal(g->grad_text_c[0], 0xff0000);
    assert_int_equal(g->grad_text_c[1], 0x0000ff);

    const pv_run *p = find_text(v, "plain");
    assert_non_null(p);
    assert_int_equal(p->grad_text_n, 0);

    pv_free(v);
    hp_document_free(doc);
}

/* -webkit-text-fill-color: a real color overrides the glyph color; transparent
 * WITHOUT a bg-clip:text source keeps the author color (fail-visible: a half
 * pattern must never hide text). */
static void test_text_fill_color_runs(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body>"
        "<p style='color:#ff0000; -webkit-text-fill-color:#00ff00'>green glyphs</p>"
        "<p style='color:#123456; -webkit-text-fill-color:transparent'>still visible</p>"
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *g = find_text(v, "green glyphs");
    assert_non_null(g);
    assert_int_equal(g->fg_rgb, 0x00ff00);

    const pv_run *t = find_text(v, "still visible");
    assert_non_null(t);
    assert_int_equal(t->fg_rgb, 0x123456);
    assert_int_equal(t->grad_text_n, 0);

    pv_free(v);
    hp_document_free(doc);
}

/* bg-clip:text with a SOLID background color: the text takes the bg color as
 * its fill (the background lives only inside the glyphs). */
static void test_bgclip_text_solid_color_runs(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><h2 style='background-color:#aa5500;"
        " -webkit-background-clip:text; -webkit-text-fill-color:transparent'>"
        "solid clip</h2></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *s = find_text(v, "solid clip");
    assert_non_null(s);
    assert_int_equal(s->fg_rgb, 0xaa5500);
    /* the band behind the text must NOT paint that bg (it lives in the glyphs) */
    assert_int_equal(s->bg_rgb, -1);

    pv_free(v);
    hp_document_free(doc);
}

/* Descendant (`div p`) and child (`nav > a`) combinators from a <style> sheet
 * resolve through the real DOM ancestor chain. */
static void test_build_combinator_selectors(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>"
        "div p { color:#990000 }"     /* descendant: any p under a div */
        "nav > a { color:#003399 }"   /* child: a whose parent is nav */
        "</style></head><body>"
        "<div><section><p>inside div</p></section></div>" /* p under div (via section) */
        "<p>outside</p>"                                  /* no div ancestor */
        "<nav><a>direct link</a></nav>"                   /* a is a child of nav */
        "<nav><p><a>nested link</a></p></nav>"            /* a is a grandchild of nav */
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *inside = find_text(v, "inside div");
    assert_non_null(inside);
    assert_int_equal(inside->fg_rgb, 0x990000);  /* descendant matched */

    const pv_run *outside = find_text(v, "outside");
    assert_non_null(outside);
    assert_int_equal(outside->fg_rgb, -1);        /* no div ancestor: no match */

    const pv_run *direct = find_text(v, "direct link");
    assert_non_null(direct);
    assert_int_equal(direct->fg_rgb, 0x003399);  /* child combinator matched */

    const pv_run *nested = find_text(v, "nested link");
    assert_non_null(nested);
    assert_int_equal(nested->fg_rgb, -1);         /* grandchild: child combinator fails */

    pv_free(v);
    hp_document_free(doc);
}

/* pv_build records the nearest author flex/grid container per run: its id, display,
 * and parsed gap/justify/columns. Runs of one container share the id; a second
 * container gets a new id; content outside any container has cont_id == -1. */
static void test_build_flex_container(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body>"
        "<div style='display:flex;gap:10px;justify-content:center'>"
        "<p>one</p><p>two</p></div>"
        "<div style='display:flex'><p>second</p></div>"
        "<p>outside</p>"
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *one = find_text(v, "one");
    const pv_run *two = find_text(v, "two");
    assert_non_null(one);
    assert_non_null(two);
    assert_int_equal(one->cont_display, BX_DISPLAY_FLEX);
    assert_int_equal(one->cont_gap, 10);
    assert_int_equal(one->cont_justify, FX_JUSTIFY_CENTER);
    assert_int_equal(one->cont_id, two->cont_id);   /* same container */
    assert_true(one->cont_id >= 0);

    const pv_run *second = find_text(v, "second");
    assert_non_null(second);
    assert_int_equal(second->cont_display, BX_DISPLAY_FLEX);
    assert_int_not_equal(second->cont_id, one->cont_id); /* a different container */
    assert_int_equal(second->cont_justify, FX_JUSTIFY_START); /* default */

    const pv_run *outside = find_text(v, "outside");
    assert_non_null(outside);
    assert_int_equal(outside->cont_id, -1);  /* no container */

    pv_free(v);
    hp_document_free(doc);
}

/* The anonymous row synthesised for an all-inline-block parent models an INLINE
 * FORMATTING CONTEXT, and CSS 2.1 9.4.2 starts a new line box when a box does not fit
 * the current one. Registered without wrap it was a nowrap flex row, which puts every
 * item on ONE line by definition -- a nav bar or tag cloud overflowed the page
 * sideways instead of wrapping (spec/page_view.md, 2026-08-11 correction). */
/* spec/page_view.md "El espacio entre atomos": white space between inline-block siblings is
 * one collapsed word space of their line; it travels as a marker the trusted side resolves. */
/* spec/page_view.md "Los ids de la vista son handles del DOM vivo": with a resolver the
 * view carries the id the resolver gives each element, not its document ordinal. */
typedef struct { const void *seen[64]; int n; } ids_probe;
static dom_node_id ids_probe_fn(void *ctx, const void *native) {
    ids_probe *p = (ids_probe *)ctx;
    for (int i = 0; i < p->n; ++i)
        if (p->seen[i] == native) return (dom_node_id)(1000 - i);
    if (p->n >= 64) return DOM_NODE_NONE;
    p->seen[p->n] = native;
    return (dom_node_id)(1000 - p->n++);
}

static void test_build_live_uses_resolver_ids(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>one</p><div><b>two</b></div><p>three</p></body>");
    pv_view *plain = NULL, *live = NULL;
    assert_int_equal(pv_build(doc, &plain), PV_OK);
    ids_probe pr;
    memset(&pr, 0, sizeof pr);
    pv_node_ids ids = { ids_probe_fn, &pr };
    assert_int_equal(pv_build_live(doc, 0, 0, 0, NULL, 0, 0, NULL, NULL, &ids, &live), PV_OK);
    const char *texts[] = { "one", "two", "three" };
    for (size_t k = 0; k < 3; ++k) {
        const pv_run *a = find_text(plain, texts[k]), *b = find_text(live, texts[k]);
        assert_non_null(a);
        assert_non_null(b);
        assert_true(a->node_id != DOM_NODE_NONE);
        /* The resolver was asked in document order, so element ordinal i got 1000 - i. */
        assert_int_equal((int)b->node_id, 1000 - (int)a->node_id);
    }
    pv_free(plain);
    pv_free(live);
    hp_document_free(doc);
}

static void test_build_anon_row_word_space_gap(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body>"
        "<div><span style='display:inline-block'>a</span> \n"
        "<span style='display:inline-block'>b</span> <span style='display:inline-block'>c</span></div>"
        "<div><span style='display:inline-block'>x</span>"
        "<span style='display:inline-block'>y</span></div>"
        "<div><span style='display:inline-block'>m</span> "
        "<span style='display:inline-block'>n</span><span style='display:inline-block'>o</span></div>"
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *a = find_text(v, "a");
    assert_non_null(a);
    assert_true(a->cont_id >= 0);
    assert_int_equal(pv_cont_at(v, (size_t)a->cont_id)->gap, PV_GAP_WORD_SPACE);
    assert_int_equal(a->cont_gap, PV_GAP_WORD_SPACE);
    const pv_run *x = find_text(v, "x");
    assert_non_null(x);
    assert_int_equal(pv_cont_at(v, (size_t)x->cont_id)->gap, 0);
    const pv_run *m = find_text(v, "m");
    assert_non_null(m);
    assert_int_equal(pv_cont_at(v, (size_t)m->cont_id)->gap, 0);
    /* Mixed: the space travels per atom, on the first run of the atom it precedes. */
    const pv_run *n2 = find_text(v, "n"), *o2 = find_text(v, "o");
    assert_non_null(n2);
    assert_non_null(o2);
    assert_int_equal(m->br_line & PV_BR_ATOM_SPACE, 0);
    assert_int_equal(n2->br_line & PV_BR_ATOM_SPACE, PV_BR_ATOM_SPACE);
    assert_int_equal(o2->br_line & PV_BR_ATOM_SPACE, 0);
    /* All spaced (container marker) or none spaced: no per-atom mark. */
    assert_int_equal(find_text(v, "b")->br_line & PV_BR_ATOM_SPACE, 0);
    assert_int_equal(find_text(v, "y")->br_line & PV_BR_ATOM_SPACE, 0);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_anon_inline_block_row_wraps(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body>"
        "<div><span style='display:inline-block'>a</span>"
        "<span style='display:inline-block'>b</span></div>"
        "<div style='display:flex'><div>nowrap</div></div>"
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *a = find_text(v, "a");
    assert_non_null(a);
    assert_int_equal(a->cont_wrap, CSS_FW_WRAP);
    const pv_run *b = find_text(v, "b");
    assert_non_null(b);
    assert_int_equal(b->cont_id, a->cont_id);      /* one anonymous row */
    assert_int_equal(b->cont_wrap, CSS_FW_WRAP);

    /* An AUTHOR flex container is untouched: there the author declared flex-wrap,
     * and its absence really does mean nowrap. */
    const pv_run *n = find_text(v, "nowrap");
    assert_non_null(n);
    assert_int_equal(n->cont_wrap, CSS_FW_UNSET);

    pv_free(v);
    hp_document_free(doc);
}

/* flex-wrap / row-gap / align-items (CONTAINER) + align-self (ITEM) resolve through
 * the same cascade and thread through the same run fields as the rest of Stage 3. */
static void test_build_flex_wrap_align_row_gap(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body>"
        "<div style='display:flex;flex-wrap:wrap;row-gap:20px;align-items:center'>"
        "<div style='align-self:flex-end'>a</div>"
        "<div>b</div>"
        "</div>"
        "<div style='display:flex'>nowrap</div>"
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *a = find_text(v, "a");
    assert_non_null(a);
    assert_int_equal(a->cont_wrap, CSS_FW_WRAP);
    assert_int_equal(a->cont_row_gap, 20);
    assert_int_equal(a->cont_align_items, CSS_AK_CENTER);
    assert_int_equal(a->flex_align_self, CSS_AK_END);

    const pv_run *b = find_text(v, "b");
    assert_non_null(b);
    assert_int_equal(b->cont_wrap, CSS_FW_WRAP);       /* same container */
    assert_int_equal(b->cont_align_items, CSS_AK_CENTER);
    assert_int_equal(b->flex_align_self, CSS_AK_UNSET); /* no align-self of its own */

    const pv_run *n = find_text(v, "nowrap");
    assert_non_null(n);
    assert_int_equal(n->cont_wrap, CSS_FW_UNSET);
    assert_int_equal(n->cont_row_gap, 0);
    assert_int_equal(n->cont_align_items, CSS_AK_UNSET);

    pv_free(v);
    hp_document_free(doc);
}

/* Stage 3: each run carries the flex ITEM's own resolved values (the direct child
 * of the container on the run's ancestor chain: grow/shrink/basis x100/px, order)
 * plus the CONTAINER's flex-direction. flex:1 -> 1 1 0. An item without flex
 * properties, an anonymous item (text directly in the container) and content
 * outside any container keep the unset sentinels. */
static void test_build_flex_item_values(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body>"
        "<div style='display:flex'>"
        "<div style='flex:1'>main</div>"
        "<div style='flex:0 0 200px;order:-1'>side</div>"
        "<div>plain</div>"
        "</div>"
        /* align-items:center: a DEFAULT column flows as block (no container). */
        "<div style='display:flex;flex-direction:column;align-items:center'><p>stacked</p></div>"
        "<div style='display:flex'>anon</div>"
        "<p>outside</p>"
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *m = find_text(v, "main");
    assert_non_null(m);
    assert_int_equal(m->cont_display, BX_DISPLAY_FLEX);
    assert_int_equal(m->flex_grow, 100);
    assert_int_equal(m->flex_shrink, 100);
    assert_int_equal(m->flex_basis, 0);
    assert_int_equal(m->flex_order, CSS_LEN_UNSET);
    assert_int_equal(m->flex_direction, CSS_FD_UNSET);

    const pv_run *s = find_text(v, "side");
    assert_non_null(s);
    assert_int_equal(s->flex_grow, 0);
    assert_int_equal(s->flex_shrink, 0);
    assert_int_equal(s->flex_basis, 200);
    assert_int_equal(s->flex_order, -1);

    const pv_run *pl = find_text(v, "plain");
    assert_non_null(pl);
    assert_int_equal(pl->flex_grow, -1);
    assert_int_equal(pl->flex_shrink, -1);
    assert_int_equal(pl->flex_basis, CSS_LEN_UNSET);
    assert_int_equal(pl->flex_order, CSS_LEN_UNSET);

    const pv_run *st = find_text(v, "stacked");
    assert_non_null(st);
    assert_int_equal(st->flex_direction, CSS_FD_COLUMN);
    assert_int_equal(st->flex_grow, -1);

    const pv_run *an = find_text(v, "anon");
    assert_non_null(an);
    assert_true(an->cont_id >= 0);
    assert_int_equal(an->flex_grow, -1);
    assert_int_equal(an->flex_basis, CSS_LEN_UNSET);

    const pv_run *o = find_text(v, "outside");
    assert_non_null(o);
    assert_int_equal(o->cont_id, -1);
    assert_int_equal(o->flex_grow, -1);
    assert_int_equal(o->flex_direction, CSS_FD_UNSET);

    pv_free(v);
    hp_document_free(doc);
}

/* CSS 2.1 9.5.2: an empty element that clears prints no run; the next run of its parent carries it. */
static void test_build_clear_of_empty_elements(void **state) {
    (void)state;
    static const struct { const char *html; int want; } CASES[] = {
        { "<p style='float:left'>a</p><div style='clear:both'></div><p style='float:left'>b</p>", CSS_CLEAR_BOTH },
        { "<p style='float:left'>a</p><br style='clear:left'><p>b</p>", CSS_CLEAR_LEFT },
        { "<p>a</p><i style='display:block;clear:left'></i><i style='display:block;clear:right'></i><p>b</p>", CSS_CLEAR_BOTH },
        { "<p>a</p><div style='clear:both;display:none'></div><p>b</p>", 0 },
        { "<p>a</p><div style='clear:both;position:absolute'></div><p>b</p>", 0 },
        { "<p>a</p><div style='clear:both;float:left'></div><p>b</p>", 0 },
        { "<div><p>a</p><div style='clear:both'></div></div><p>b</p>", 0 },   /* its parent's height */
        { "<p>a</p><p>b</p>", 0 },
    };
    for (size_t i = 0; i < sizeof CASES / sizeof CASES[0]; ++i) {
        hp_document *doc = parse(CASES[i].html);
        pv_view *v = NULL;
        assert_int_equal(pv_build(doc, &v), PV_OK);
        const pv_run *b = find_text(v, "b"), *a = find_text(v, "a");
        assert_non_null(a);
        assert_non_null(b);
        assert_int_equal(a->clear_before, 0);
        assert_int_equal(b->clear_before, CASES[i].want);
        pv_free(v);
        hp_document_free(doc);
    }
}

/* A ::before that clears and shows nothing does the same, in front of its element's content. */
/* A replaced element holds no items whatever its display says, and an <svg> is sized in CSS lengths. */
static void test_build_replaced_display(void **state) {
    (void)state;
    static const char H[] = "<!DOCTYPE html><body><svg width='2em' height='1.5em' viewBox='0 0 4 3'><rect width='4' height='3'/></svg>"
                            "<div><img src='a.png' width='9' height='9'></div>";
    static const char C[] = "svg{display:flex;font-size:20px}img{display:block;margin:5px 0}";
    hp_document *doc = NULL;
    assert_int_equal(hp_parse(H, sizeof H - 1, NULL, &doc), HP_OK);
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, C, sizeof C - 1, 0, &v), PV_OK);
    int svg = 0, img = 0;
    for (size_t i = 0; i < v->count; ++i) {
        if (v->runs[i].kind == PV_SVG) {
            svg = 1;
            assert_int_equal(v->runs[i].cont_id, -1);
            assert_int_equal(v->runs[i].img_w, 40);
            assert_int_equal(v->runs[i].img_h, 30);
        }
        if (v->runs[i].kind == PV_IMAGE) { img = 1; assert_int_equal(v->runs[i].img_strut, PV_STRUT_BLOCK); }
    }
    assert_true(svg && img);
    pv_free(v);
    hp_document_free(doc);
}

/* A class list too long for the inline buffer keeps its last class, white space after it or not. */
static void test_build_long_class_list_trailing_space(void **state) {
    (void)state;
    static const char C[] = ".last{color:#010203}";
    char h[512];
    for (int sp = 0; sp < 2; ++sp) {
        int n = snprintf(h, sizeof h, "<!DOCTYPE html><body><p class='%0300d last%s'>x</p>", 7, sp ? " " : "");
        hp_document *doc = NULL;
        assert_int_equal(hp_parse(h, (size_t)n, NULL, &doc), HP_OK);
        pv_view *v = NULL;
        assert_int_equal(pv_build_styled(doc, 0, 0, 0, C, sizeof C - 1, 0, &v), PV_OK);
        assert_true(v->count > 0);
        assert_int_equal(v->runs[0].fg_rgb, 0x010203);
        pv_free(v);
        hp_document_free(doc);
    }
}

static void test_build_clear_of_before(void **state) {
    (void)state;
    static const struct { const char *css, *html; int want; } CASES[] = {
        { ".m::before{content:'';clear:both;display:block}", "<p>a</p><div class=m><p>b</p></div>", CSS_CLEAR_BOTH },
        { ".m::before{content:'';clear:left;display:table}", "<p>a</p><div class=m>b</div>", CSS_CLEAR_LEFT },
        { ".m::before{content:'';clear:both}", "<p>a</p><div class=m>b</div>", 0 },             /* inline */
        { ".m::before{content:'';clear:both;display:block;position:absolute}", "<p>a</p><div class=m>b</div>", 0 },
        { ".m{display:flex}.m::before{content:'';clear:both;display:block}", "<p>a</p><div class=m><p>b</p></div>", 0 },
    };
    for (size_t i = 0; i < sizeof CASES / sizeof CASES[0]; ++i) {
        hp_document *doc = parse(CASES[i].html);
        pv_view *v = NULL;
        assert_int_equal(pv_build_styled(doc, 0, 0, 0, CASES[i].css, strlen(CASES[i].css), 0, &v), PV_OK);
        const pv_run *b = find_text(v, "b");
        assert_non_null(b);
        assert_int_equal(b->clear_before, CASES[i].want);
        pv_free(v);
        hp_document_free(doc);
    }
}

/* float.md: a run inside a floated block carries that block's side + a stable float_id
 * grouping all its runs; two floated siblings get distinct ids; a run outside a float
 * has float_id == -1; a clear:both block carries its clear. */
static void test_build_float_threading(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body>"
        "<div style='float:left'><p>navA</p><p>navB</p></div>"
        "<div style='float:right'>side</div>"
        "<div style='clear:both'>footer</div>"
        "<p>plain</p>"
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *a = find_text(v, "navA");
    const pv_run *b = find_text(v, "navB");
    assert_non_null(a); assert_non_null(b);
    assert_int_equal(a->float_side, CSS_FLOAT_LEFT);
    assert_int_equal(b->float_side, CSS_FLOAT_LEFT);
    assert_true(a->float_id >= 0);
    assert_int_equal(a->float_id, b->float_id);   /* one column, one id */

    const pv_run *s = find_text(v, "side");
    assert_non_null(s);
    assert_int_equal(s->float_side, CSS_FLOAT_RIGHT);
    assert_true(s->float_id >= 0);
    assert_int_not_equal(s->float_id, a->float_id); /* distinct floated element */

    const pv_run *f = find_text(v, "footer");
    assert_non_null(f);
    assert_int_equal(f->float_id, -1);              /* not floated */
    assert_int_equal(f->float_clear, CSS_CLEAR_BOTH);

    const pv_run *p = find_text(v, "plain");
    assert_non_null(p);
    assert_int_equal(p->float_side, 0);
    assert_int_equal(p->float_id, -1);
    assert_int_equal(p->float_clear, 0);

    pv_free(v);
    hp_document_free(doc);
}

/* float.md §7d: runs carry the OUTERMOST float founder alongside the nearest.
 * A run inside a float nested in another float reports the inner element as
 * float_id (unchanged) plus the outer element as float_oid (group id, side and
 * founder margins); a single-level float has float_oid == -1, i.e. the nearest
 * IS the outermost and the painter behaves exactly as before. */
static void test_build_float_outermost_founder(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body>"
        "<div style='float:left;width:100%'><div style='float:left'><p>deep</p></div></div>"
        "<div style='float:left'><p>shallow</p></div>"
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *d = find_text(v, "deep");
    assert_non_null(d);
    assert_true(d->float_id >= 0);
    assert_true(d->float_oid >= 0);              /* nested: outer founder visible */
    assert_int_not_equal(d->float_oid, d->float_id);
    assert_int_equal(d->float_oside, CSS_FLOAT_LEFT);

    const pv_run *s = find_text(v, "shallow");
    assert_non_null(s);
    assert_true(s->float_id >= 0);
    assert_int_equal(s->float_oid, -1);          /* nearest IS outermost: old path */

    pv_free(v);
    hp_document_free(doc);
}

/* float.md §7d (slashdot rail): an image inside an out-of-flow (absolute)
 * subtree must carry its nearest box block_id, or the layout layer has no
 * anchor for it and it falls into flow as a full-width row — pushing floated
 * stories apart and pinning the pull-up anchor below the rail's container
 * top. A non-OOF image keeps block_id == -1 (byte-identical by construction:
 * the fix is gated on the OOF flag). */
static void test_build_oof_image_carries_block_id(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body>"
        "<div style='float:left;width:100%'>"
        "<div style='float:left'>"
        "<span style='position:absolute;top:12px;overflow:hidden'>"
        "<img src='http://example.com/x.png' alt='EU'>"
        "</span><p>deep</p></div></div>"
        "<div><img src='http://example.com/y.png' alt='plain'></div>"
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *oof_img = NULL, *plain_img = NULL;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r != NULL && r->kind == PV_IMAGE) {
            if (r->text != NULL && strcmp(r->text, "EU") == 0) oof_img = r;
            if (r->text != NULL && strcmp(r->text, "plain") == 0) plain_img = r;
        }
    }
    assert_non_null(oof_img);
    assert_non_null(plain_img);
    assert_true(oof_img->block_id >= 0);   /* anchored: leaves the flow */
    assert_int_equal(plain_img->block_id, -1);  /* untouched path */

    pv_free(v);
    hp_document_free(doc);
}

/* A <video> is a replaced element like an <img>: one that is position:absolute
 * leaves the flow (CSS 2.1 9.7) instead of taking a full-width in-flow row. An
 * in-flow video keeps its break and no oof flag. */
static void test_build_oof_video_leaves_flow(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>.box{position:relative;width:400px;height:300px}"
        ".abs{position:absolute;top:0;left:0;width:400px;height:300px}</style></head>"
        "<body><div class='box'><video class='abs' src='https://example.com/a.mp4'></video>"
        "<p>text</p></div>"
        "<div><video src='https://example.com/b.mp4'></video></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *abs_v = NULL, *flow_v = NULL;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r == NULL || r->kind != PV_VIDEO) continue;
        if (strstr(r->src, "a.mp4") != NULL) abs_v = r;
        if (strstr(r->src, "b.mp4") != NULL) flow_v = r;
    }
    assert_non_null(abs_v);
    assert_non_null(flow_v);
    assert_true(abs_v->oof_subtree);
    assert_false(abs_v->block_break);
    assert_false(flow_v->oof_subtree);
    pv_free(v);
    hp_document_free(doc);
}

/* float.md §7d (slashdot main column): a margin-only wrapper's reservation
 * lives on its OWN box def (painter applies it when the box opens — band /
 * shared context), never on descendant runs: seeding it onto runs too counts
 * it twice (~540px column instead of ~654). `.outer{margin-right:320px}`
 * over a flex row must leave the paragraph's box_r at 0. */
static void test_build_hbox_margin_above_container_merges(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>.outer{margin-right:320px}.row{display:flex}</style></head>"
        "<body><div class='outer'><div class='row'><p>Wide story text.</p></div></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *p = find_text(v, "Wide story text.");
    assert_non_null(p);
    assert_int_equal(p->box_r, 0);   /* single application: the box owns it */

    pv_free(v);
    hp_document_free(doc);
}

/* The `.ua{width:50%}` guard (tanda 8): the container's OWN width never seeds
 * its items — a flex bar of inline-block links keeps shrink-wrapped items
 * instead of one 50%-of-the-page block per link. Locks the merge above to
 * outer levels only. */
static void test_build_hbox_container_width_never_seeds_items(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>.ua{width:50%}.ua li{display:inline-block}</style></head>"
        "<body><ul class='ua'><li><span>Login</span></li></ul></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *p = NULL;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text != NULL && strstr(r->text, "Login") != NULL) { p = r; break; }
    }
    assert_non_null(p);
    assert_int_equal(p->box_w, 0);      /* not the bar's 50% */
    assert_int_equal(p->box_w_pct, 0);

    pv_free(v);
    hp_document_free(doc);
}

/* CSS 2.2 section 9.7: an absolutely (or fixed) positioned element computes `float`
 * to none and is taken out of flow -- it does NOT participate in an ancestor float's
 * column. Regression: slashdot's `.comment-bubble{position:absolute;right:12px}` sits
 * inside a floated `article.fhitem-story`; Freedom tagged its run with the ancestor
 * float, so the comment count flowed as a second line and inflated the teal story
 * header to ~3x its height instead of being pinned to the header's top-right corner.
 * The absolutely-positioned run must carry float_id == -1 while its floated siblings
 * keep the column. */
static void test_build_absolute_inside_float_escapes(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body>"
        "<div style='float:left;width:99%;position:relative'>"
        "  <span>Story Title</span>"
        "  <span style='position:absolute;right:12px' id='cb'>7</span>"
        "</div>"
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    /* The plain title stays in the float column. */
    const pv_run *title = find_text(v, "Story Title");
    assert_non_null(title);
    assert_true(title->float_id >= 0);

    /* The absolutely-positioned comment count escapes the float (float:none). */
    const pv_run *cb = find_text(v, "7");
    assert_non_null(cb);
    assert_int_equal(cb->float_id, -1);
    assert_int_equal(cb->float_side, 0);

    pv_free(v);
    hp_document_free(doc);
}

/* CSS: whitespace directly inside a flex/grid container creates NO anonymous item
 * (the source newlines between <p> items must not become layout columns). The
 * flowed-table inter-cell separator is unaffected (it carries cont_id == -1). */
/* A flex container is block-level whatever its tag (CSS Display 3 section 2): the
 * text inside `<a style=display:flex>` belongs to the <a>, not to the block around
 * it, so the grid's margin-top must not ride on the run as well as on the grid's own
 * box (the card's text sat one margin too low, its box one margin too tall). */
/* A heading without an author font-size is 1.5em (h2) of its parent: an `em` length on it
 * resolves against THAT size, not the parent's. `padding:1em` on an <h2> is 24px; the style
 * chain used to hand the heading its parent's 16px, so every em-sized padding/margin on a
 * heading came out two thirds short (and its UA margin with it, once it had a box). */
static void test_build_heading_em_uses_ua_heading_size(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><h2 style='padding:1em;background:#eee'>Head</h2>"
        "<h2 style='font-size:20px;padding:1em;background:#eee'>Own</h2></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *r = find_text(v, "Head");
    assert_non_null(r);
    assert_true(r->block_id >= 0);
    const pv_box_def *bd = pv_box_at(v, (size_t)r->block_id);
    assert_non_null(bd);
    assert_int_equal(bd->pad_t, 24);
    /* An author font-size REPLACES the UA size: 1em is 20px there. */
    const pv_run *o = find_text(v, "Own");
    assert_non_null(o);
    const pv_box_def *od = pv_box_at(v, (size_t)o->block_id);
    assert_non_null(od);
    assert_int_equal(od->pad_t, 20);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_flex_anchor_is_its_own_block(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='display:grid;margin-top:24px'>"
        "<a href='/x' style='display:flex;padding:24px'><span>card</span></a>"
        "</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *r = find_text(v, "card");
    assert_non_null(r);
    assert_true(r->box_mt != 24);
    assert_true(r->box_mt == PV_LEN_UNSET || r->box_mt == 0);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_flex_whitespace_not_item(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='display:flex'>\n  <p>wa</p>\n  <p>wb</p>\n</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    assert_non_null(find_text(v, "wa"));
    assert_non_null(find_text(v, "wb"));
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->cont_id < 0 || r->text == NULL) continue;
        int blank = 1;
        for (const char *c = r->text; *c != '\0'; ++c)
            if (*c != ' ') { blank = 0; break; }
        assert_false(blank);   /* no whitespace-only run inside the container */
    }

    pv_free(v);
    hp_document_free(doc);
}

/* CSS anonymous-box rule: whitespace-only text between BLOCK siblings generates no
 * box at all. Each source newline between <div>s/<p>s used to paint an empty ~26px
 * line (the Wikipedia blank-page bug: 412 such runs = ~11000px of nothing). The
 * pending break moves to the block's first real content instead. */
static void test_build_interblock_whitespace_not_emitted(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div>\n  <p>alpha</p>\n  <p>beta</p>\n</div>\n<p>gamma</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *a = find_text(v, "alpha");
    const pv_run *b = find_text(v, "beta");
    const pv_run *g = find_text(v, "gamma");
    assert_non_null(a);
    assert_non_null(b);
    assert_non_null(g);
    /* The dropped whitespace left its break pending: each block still opens fresh. */
    assert_true(b->block_break);
    assert_true(g->block_break);
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text == NULL) continue;
        int blank = 1;
        for (const char *c = r->text; *c != '\0'; ++c)
            if (*c != ' ') { blank = 0; break; }
        assert_false(blank);   /* no whitespace-only run survives in this document */
    }
    pv_free(v);
    hp_document_free(doc);
}

/* The separator space BETWEEN two inline elements is content, not an anonymous box:
 * it flows mid-block (no break) and must keep being emitted. */
static void test_build_inline_whitespace_kept(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p><b>one</b> <i>two</i></p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    int saw_sep = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text != NULL && strcmp(r->text, " ") == 0) {
            assert_false(r->block_break);
            saw_sep = 1;
        }
    }
    assert_true(saw_sep);
    pv_free(v);
    hp_document_free(doc);
}

/* Container-item identity: inline fragments of the SAME direct child share one
 * cont_item ordinal (they are one flex/grid item and must flow together in one
 * cell); the next child gets a different ordinal; runs outside carry -1. */
static void test_build_cont_item_identity(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='display:grid;grid-template-columns:1fr'>"
        "<p>lead <a href='https://e.example/f'>free</a> tail</p>"
        "<p>second</p>"
        "</div><p>plain</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *l = find_text(v, "lead ");
    const pv_run *f = find_text(v, "free");
    const pv_run *t = find_text(v, " tail");
    const pv_run *s = find_text(v, "second");
    const pv_run *p = find_text(v, "plain");
    assert_non_null(l);
    assert_non_null(f);
    assert_non_null(t);
    assert_non_null(s);
    assert_non_null(p);

    assert_true(l->cont_id >= 0);
    assert_int_equal(l->cont_id, f->cont_id);
    assert_int_equal(l->cont_id, t->cont_id);
    assert_int_equal(l->cont_id, s->cont_id);
    assert_true(l->cont_item >= 0);
    assert_int_equal(l->cont_item, f->cont_item);   /* same <p> = same item */
    assert_int_equal(l->cont_item, t->cont_item);
    assert_true(s->cont_item >= 0);
    assert_int_not_equal(s->cont_item, l->cont_item); /* next child = next item */
    assert_int_equal(p->cont_item, -1);              /* outside any container */

    pv_free(v);
    hp_document_free(doc);
}

/* display:contents (Display 3 2.5): the element generates NO box; its children are
 * items of the grandparent flex container (Apple's .globalnav-menu, MDN). It is
 * still in the inheritance chain, so its color reaches its descendants. */
static void test_build_display_contents(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='display:flex'><a href='https://e.example/s'>Store</a>"
        "<div style='display:contents;color:#ff0000;background:#00ff00;padding:9px'>"
        "<a href='https://e.example/m'>Mac</a><a href='https://e.example/i'>iPad</a>"
        "</div></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *st = find_text(v, "Store");
    const pv_run *mac = find_text(v, "Mac");
    const pv_run *ipad = find_text(v, "iPad");
    assert_non_null(st); assert_non_null(mac); assert_non_null(ipad);
    assert_true(st->cont_id >= 0);
    assert_int_equal(mac->cont_id, st->cont_id);
    assert_int_equal(ipad->cont_id, st->cont_id);
    assert_int_not_equal(mac->cont_item, st->cont_item);
    assert_int_not_equal(ipad->cont_item, mac->cont_item);
    for (size_t i = 0; i < pv_box_count(v); ++i)
        assert_int_not_equal(pv_box_at(v, i)->bg_rgb, 0x00ff00);
    pv_free(v);
    hp_document_free(doc);
}

/* display:inherit takes the parent's computed display (Cascade 5 7.3.2). Apple's
 * global nav: ul{flex} > li.menu{contents} > div{display:inherit} >
 * div{display:inherit} > items -- all transparent, so the items are flex items. */
static void test_build_display_inherit_contents(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><ul style='display:flex'><li><a href='https://e.example/'>Apple</a></li>"
        "<li style='display:contents'><div style='display:inherit'><div style='display:inherit'>"
        "<div><a href='https://e.example/s'>Store</a></div>"
        "<div><a href='https://e.example/m'>Mac</a></div>"
        "</div></div></li></ul></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *ap = find_sub(v, "Apple");
    const pv_run *st = find_sub(v, "Store");
    const pv_run *mac = find_sub(v, "Mac");
    assert_non_null(ap); assert_non_null(st); assert_non_null(mac);
    assert_true(ap->cont_id >= 0);
    assert_int_equal(st->cont_id, ap->cont_id);
    assert_int_equal(mac->cont_id, ap->cont_id);
    assert_int_not_equal(st->cont_item, mac->cont_item);
    assert_int_not_equal(st->cont_item, ap->cont_item);
    pv_free(v);
    hp_document_free(doc);
}

/* font-family is ONE property: the nearest element that declares it decides the
 * generic bucket, the @font-face and the name list together. python.org:
 * body{font-family:WebFace} pre{font-family:Consolas,monospace} -- the pre has
 * no face of its own, and taking body's face for the hole painted the code in
 * the body's sans webfont. */
static void test_build_font_family_one_property(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>"
        "@font-face{font-family:'W';src:url(w.woff);}"
        "body{font-family:'W',sans-serif;} pre{font-family:Consolas,monospace;}"
        "</style></head><body><p>prose</p><pre>code</pre></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *p = find_text(v, "prose");
    const pv_run *c = find_text(v, "code");
    assert_non_null(p); assert_non_null(c);
    assert_int_equal(p->fontface, wf_name_hash("W", 1));
    assert_int_equal(c->fontface, 0);
    assert_int_equal(c->font_family, CSS_FF_MONO);
    assert_non_null(c->font_list);
    assert_true(strncmp(c->font_list, "consolas", 8) == 0);
    pv_free(v);
    hp_document_free(doc);
}

/* HTML Rendering 15.3.1: `dialog:not([open]){display:none}` is a UA rule (MDN's
 * search modal painted "Exit search" over its header). An author display wins. */
static void test_build_closed_dialog_hidden(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>before</p><dialog><p>closed</p></dialog>"
                             "<dialog open><p>opened</p></dialog>"
                             "<dialog style='display:block'><p>forced</p></dialog></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, "", 0, 0, &v), PV_OK);
    assert_non_null(find_text(v, "before"));
    assert_null(find_text(v, "closed"));
    assert_non_null(find_text(v, "opened"));
    pv_free(v);
    hp_document_free(doc);
}

/* Data-table regression lock: each collected cell keeps its OWN item ordinal, so
 * the grid still lays one cell per column (grouping by item must not merge cells). */
static void test_build_table_cells_distinct_items(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><table><tr><td>ca</td><td>cb</td></tr>"
        "<tr><td>cc</td><td>cd</td></tr></table></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *ca = find_text(v, "ca");
    const pv_run *cb = find_text(v, "cb");
    const pv_run *cc = find_text(v, "cc");
    const pv_run *cd = find_text(v, "cd");
    assert_non_null(ca);
    assert_non_null(cb);
    assert_non_null(cc);
    assert_non_null(cd);
    assert_true(ca->cont_id >= 0);
    assert_int_equal(ca->cont_id, cb->cont_id);
    assert_int_equal(ca->cont_id, cd->cont_id);
    assert_true(ca->cont_item >= 0);
    assert_int_not_equal(ca->cont_item, cb->cont_item);
    assert_int_not_equal(cb->cont_item, cc->cont_item);
    assert_int_not_equal(cc->cont_item, cd->cont_item);

    pv_free(v);
    hp_document_free(doc);
}

/* A RICH cell (a <br>, an image, a block, or text beside its one link) is a real grid
 * item: its subtree is walked and every run carries the table's container and the cell
 * as its item. Flattening such a cell lost the <br>, turned the whole text into the
 * link, and left the <img> with NO membership -- a stray run that split the grid's
 * contiguous item run and dropped every cell onto its own line (Wikipedia's sister
 * projects table rendered 2000px taller than in Firefox). */
static void test_build_table_rich_cell_is_grid_item(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><table><tr>"
        "<td><figure><a href='https://c.example/'><img src='https://c.example/i.png'"
        " width='35' height='35' alt=''></a><figcaption>Capt</figcaption></figure></td>"
        "<td><a href='https://t.example/'><b>Title</b></a><br>desc text</td>"
        "<td>plain</td>"
        "</tr></table></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *plain = find_text(v, "plain");
    const pv_run *capt = find_text(v, "Capt");
    const pv_run *title = find_text(v, "Title");
    const pv_run *desc = find_text(v, "desc text");
    assert_non_null(plain);
    assert_non_null(capt);
    assert_non_null(title);
    assert_non_null(desc);
    const pv_run *img = NULL;
    for (size_t i = 0; i < pv_count(v); ++i)
        if (pv_at(v, i)->kind == PV_IMAGE) img = pv_at(v, i);
    assert_non_null(img);

    /* One table, one grid of three columns, every run a member. */
    assert_true(plain->cont_id >= 0);
    assert_int_equal(plain->cont_cols, 3);
    assert_int_equal(img->cont_id, plain->cont_id);
    assert_int_equal(capt->cont_id, plain->cont_id);
    assert_int_equal(title->cont_id, plain->cont_id);
    assert_int_equal(desc->cont_id, plain->cont_id);
    assert_int_equal(desc->cont_cols, 3);

    /* The cell is the item: runs of one cell share it, cells differ. */
    assert_true(img->cont_item >= 0);
    assert_int_equal(img->cont_item, capt->cont_item);
    assert_int_equal(title->cont_item, desc->cont_item);
    assert_int_not_equal(img->cont_item, title->cont_item);
    assert_int_not_equal(title->cont_item, plain->cont_item);
    assert_int_not_equal(img->cont_item, plain->cont_item);

    /* The cell's own structure survives: the link is only the link, <br> breaks. */
    assert_int_equal(title->kind, PV_LINK);
    assert_int_equal(desc->kind, PV_TEXT);
    assert_true(desc->block_break);

    pv_free(v);
    hp_document_free(doc);
}

/* `display:table` on an element with no table-internal descendants (MediaWiki's
 * `figure.mw-halign-center`) is a shrink-wrapped block, not a nested table: the cell
 * that holds it is still a leaf of ITS table. Counting it as a nested table made the
 * cell a "container cell", walked with no grid membership -- every such cell fell
 * out of the grid onto its own line. */
static void test_build_table_cellless_display_table_is_not_nested(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><body><table><tr>"
        "<td><figure><img src='https://c.example/i.png' width='35' height='35' alt=''>"
        "</figure></td>"
        "<td>plain</td>"
        "</tr></table></body></html>");
    pv_view *v = NULL;
    static const char CSS[] = "figure{display:table;margin:0 auto}";
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *plain = find_text(v, "plain");
    assert_non_null(plain);
    const pv_run *img = NULL;
    for (size_t i = 0; i < pv_count(v); ++i)
        if (pv_at(v, i)->kind == PV_IMAGE) img = pv_at(v, i);
    assert_non_null(img);
    assert_true(plain->cont_id >= 0);
    assert_int_equal(plain->cont_cols, 2);
    assert_int_equal(img->cont_id, plain->cont_id);
    assert_true(img->cont_item >= 0);
    assert_int_not_equal(img->cont_item, plain->cont_item);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_table_colspan_rowspan(void **state) {
    (void)state;
    /* 3 columns: Name(1) | Contact(2). John Doe spans 2 rows.
     * Footer spans all 3 columns. */
    hp_document *doc = parse(
        "<body><table>"
        "<tr><th>Name</th><th colspan='2'>Contact</th></tr>"
        "<tr><td rowspan='2'>John Doe</td><td>Email</td><td>e@x.com</td></tr>"
        "<tr><td>Phone</td><td>555</td></tr>"
        "<tr><td colspan='3'>Footer</td></tr>"
        "</table></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    /* Container has 3 logical columns (sum of colspans). */
    const pv_run *name = find_text(v, "Name");
    assert_non_null(name);
    assert_int_equal(name->cont_display, BX_DISPLAY_GRID);
    assert_int_equal(name->cont_cols, 3);

    /* Contact spans 2 columns via colspan=2. */
    const pv_run *contact = find_text(v, "Contact");
    assert_non_null(contact);
    assert_int_equal(contact->grid_span, 2);

    /* John Doe spans 2 rows via rowspan=2. */
    const pv_run *john = find_text(v, "John Doe");
    assert_non_null(john);
    assert_int_equal(john->row_span, 2);
    assert_int_equal(john->grid_span, 0); /* no colspan */

    /* Regular cells have no span. */
    const pv_run *email = find_text(v, "Email");
    assert_non_null(email);
    assert_int_equal(email->grid_span, 0);
    assert_int_equal(email->row_span, 0);

    /* Footer spans all 3 columns. */
    const pv_run *footer = find_text(v, "Footer");
    assert_non_null(footer);
    assert_int_equal(footer->grid_span, 3);

    pv_free(v);
    hp_document_free(doc);
}

/* HTML 4.9.12: a cell takes the first column free in its row; what a rowspan above holds is not. */
static void test_build_rowspan_moves_later_rows(void **state) {
    (void)state;
    static const struct { const char *cell; int row, col, rows, cols; } want[] = {
        { "all", 0, 0, 3, 0 }, { "one", 0, 1, 0, 0 }, { "block", 0, 2, 2, 2 }, { "two", 1, 1, 0, 0 },
        { "three", 2, 1, 0, 0 }, { "four", 2, 2, 0, 0 }, { "five", 2, 3, 0, 0 },
        { "next", 3, 0, 0, 0 }, { "wide", 4, 0, 0, 4 },
    };
    hp_document *doc = parse(
        "<body><table><tbody>"
        "<tr><td rowspan=0>all</td><td>one</td><td rowspan=2 colspan=2><i>block</i></td></tr>"
        "<tr><td>two</td></tr>"
        "<tr><td>three</td><td><b>four</b></td><td>five</td></tr></tbody>"
        "<tbody><tr><td rowspan=1>next</td></tr>"
        "<tr><td colspan=99 rowspan=9>wide</td></tr></tbody></table></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    for (size_t i = 0; i < sizeof want / sizeof *want; ++i) {
        const pv_run *r = find_text(v, want[i].cell);
        if (r == NULL || r->grid_row_start != want[i].row || r->grid_col_start != want[i].col ||
            r->row_span != want[i].rows || r->grid_span != want[i].cols)
            fail_msg("%s: row %d col %d rows %d cols %d", want[i].cell, r ? r->grid_row_start : -9,
                     r ? r->grid_col_start : -9, r ? r->row_span : -9, r ? r->grid_span : -9);
        assert_int_equal(r->cont_cols, 4);
    }
    pv_free(v);
    hp_document_free(doc);
}

/* CSS 2.1 17.5.1: row and row group are painted under each cell, an empty one included. */
static void test_build_row_background_shows_in_its_cells(void **state) {
    (void)state;
    static const struct { const char *text; int rgb, alpha; } want[] = {
        { "row", 0xffaaaa, CSS_LEN_UNSET }, { "own", 0x00ff00, CSS_LEN_UNSET }, { "group", 0xffffbb, CSS_LEN_UNSET },
        { "mix", 0x800080, CSS_LEN_UNSET }, { "glass", 0x0000ff, 50 },
    };
    hp_document *doc = parse(
        "<head><style>.r{background:#faa}.g{background:#ffb}.b{background:#00f}.h{background:rgba(0,0,255,.5)}"
        ".o{background:#0f0}.m{background:rgba(255,0,0,.5)}td{border-radius:4px}</style></head><body><table>"
        "<tbody><tr class=r><td>row</td><td class=o>own</td><td></td></tr></tbody>"
        "<tbody class=g><tr><td>group</td></tr><tr class=b><td class=m>mix</td></tr></tbody>"
        "<tbody><tr class=h><td>glass</td></tr><tr><td>none</td></tr></tbody></table></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    for (size_t i = 0; i < sizeof want / sizeof *want; ++i) {
        const pv_run *r = find_text(v, want[i].text);
        assert_non_null(r);
        assert_true(r->block_id >= 0);
        const pv_box_def *b = &v->boxes[r->block_id];
        if (b->bg_rgb != want[i].rgb || b->bg_alpha != want[i].alpha)
            fail_msg("%s: %06x %d", want[i].text, (unsigned)b->bg_rgb, b->bg_alpha);
    }
    assert_int_equal(v->boxes[find_text(v, "row")->block_id].border_radius, CSS_LEN_UNSET);   /* the row is square */
    assert_int_equal(v->boxes[find_text(v, "own")->block_id].border_radius, 4);
    int empty = 0;
    for (size_t i = 0; i < pv_box_count(v); ++i) empty += v->boxes[i].bg_rgb == 0xffaaaa;
    assert_int_equal(empty, 2);
    const pv_run *none = find_text(v, "none");
    assert_true(none->block_id < 0 || v->boxes[none->block_id].bg_rgb < 0);
    pv_free(v);
    hp_document_free(doc);
}

/* `+` and `~` anywhere in the chain, not only next to the subject (Selectors 4 14). */
static void test_build_sibling_combinator_on_an_ancestor(void **state) {
    (void)state;
    static const struct { const char *text; int rgb; } want[] = {
        { "a1", 0x010101 }, { "b1", 0x020202 }, { "c1", 0x030303 }, { "d1", 0x040404 }, { "no", -1 }, { "e1", 0x050505 },
    };
    hp_document *doc = parse(
        "<head><style>.x + div > p{color:#010101}.x ~ section b i{color:#020202}tr.k + tr td{color:#030303}"
        "b.y + u > s{color:#040404}.x:first-child + div + section:nth-child(3) > em{color:#050505}</style></head><body>"
        "<main><h1 class=x>h</h1><div><p>a1</p></div><section><b><i>b1</i></b><em>e1</em></section></main>"
        "<table><tr class=k><td>no</td></tr><tr><td>c1</td></tr></table>"
        "<p><b class=y>q</b><u><s>d1</s></u></p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    for (size_t i = 0; i < sizeof want / sizeof *want; ++i) {
        const pv_run *r = find_text(v, want[i].text);
        assert_non_null(r);
        if (r->fg_rgb != want[i].rgb) fail_msg("%s: %06x", want[i].text, (unsigned)r->fg_rgb);
    }
    pv_free(v);
    hp_document_free(doc);
}

/* A cell keeps the styles of what it holds, and a <th> is centred until something says otherwise. */
static void test_build_cell_inline_styles_and_th_align(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><table><tr><th>mid</th><td>a <b>bold</b> <span style='color:#cc0000'>red</span></td></tr></table>"
        "<table style='text-align:left'><tr><th>left</th></tr></table></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_int_equal(find_text(v, "bold")->bold, 1);
    assert_int_equal(find_text(v, "red")->fg_rgb, 0xcc0000);
    assert_int_equal(find_text(v, "mid")->text_align, CSS_ALIGN_CENTER);
    assert_int_equal(find_text(v, "left")->text_align, CSS_ALIGN_LEFT);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_grid_container(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='display:grid;grid-template-columns:1fr 1fr 1fr'>"
        "<span>a</span><span>b</span></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *a = find_text(v, "a");
    assert_non_null(a);
    assert_int_equal(a->cont_display, BX_DISPLAY_GRID);
    assert_int_equal(a->cont_cols, 3);
    assert_true(a->cont_id >= 0);

    pv_free(v);
    hp_document_free(doc);
}

/* repeat(auto-fill) marker (2026-10-09): the negative cols survive the whole
 * worker pipeline to the runs, so layout_container counts tracks itself. */
static void test_build_grid_autofill_marker(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='display:grid;grid-template-columns:repeat(auto-fill, minmax(14rem, 1fr))'>"
        "<span>a</span><span>b</span></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *a = find_text(v, "a");
    assert_non_null(a);
    assert_int_equal(a->cont_display, BX_DISPLAY_GRID);
    assert_int_equal(a->cont_cols, -224);

    pv_free(v);
    hp_document_free(doc);
}

/* @font-face match rides the run (spec/webfont.md): the sheet's face family
 * against the winning first family name resolves to its hash; a non-face
 * family and a face-less sheet both read 0. */
static void test_build_fontface_hash(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>"
        "@font-face{font-family:'X';src:url(x.woff);}"
        ".a{font-family:'X',serif;}.b{font-family:serif;}"
        "</style></head><body>"
        "<p class=\"a\">faced</p><p class=\"b\">plain</p></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *a = find_text(v, "faced");
    assert_non_null(a);
    assert_int_equal(a->fontface, wf_name_hash("X", 1));
    const pv_run *b = find_text(v, "plain");
    assert_non_null(b);
    assert_int_equal(b->fontface, 0);
    pv_free(v);
    hp_document_free(doc);
}



/* A long class attribute (CSS Modules, Tailwind) keeps every class: the selector
 * view used to drop ALL classes of an attribute >= 256 bytes and every class past
 * the 16th, so github's hero <h1> (5 classes, 275 bytes) lost all its rules. */
static void test_build_long_class_attribute_keeps_classes(void **state) {
    (void)state;
    char html[4096];
    char cls[2048];
    size_t w = 0;
    for (int k = 0; k < 30 && w + 64 < sizeof cls; ++k)
        w += (size_t)snprintf(cls + w, sizeof cls - w,
                              "Primer_Brand__Module__Long_class_name_%02d ", k);
    snprintf(cls + w, sizeof cls - w, "target");
    snprintf(html, sizeof html,
             "<html><head><style>.target{color:#ff0000}"
             ".Primer_Brand__Module__Long_class_name_25{font-weight:bold}</style>"
             "</head><body><p class=\"%s\">long</p></body></html>", cls);
    hp_document *doc = parse(html);
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *r = find_text(v, "long");
    assert_non_null(r);
    assert_int_equal(r->fg_rgb, 0xff0000);
    assert_int_equal(r->bold, 1);
    pv_free(v);
    hp_document_free(doc);
}


/* The UA body margin (HTML Rendering 15.3.1) per side: undeclared sides are root
 * insets, declared ones (incl. 0) belong to the author. */
static void test_root_insets(void **state) {
    (void)state;
    css_style cs;
    memset(&cs, 0, sizeof cs);
    cs.margin_top = cs.margin_right = cs.margin_bottom = cs.margin_left = CSS_LEN_UNSET;
    int m[4];
    pv_root_insets(&cs, m);
    for (int k = 0; k < 4; ++k) assert_int_equal(m[k], PV_UA_BODY_MARGIN);
    cs.margin_top = 0;
    cs.pct[CSS_PCT_MARGIN_LEFT] = 50;
    pv_root_insets(&cs, m);
    assert_int_equal(m[0], 0);
    assert_int_equal(m[1], PV_UA_BODY_MARGIN);
    assert_int_equal(m[2], PV_UA_BODY_MARGIN);
    assert_int_equal(m[3], 0);
}

/* An anonymous inline-block row is aligned by the text-align its OWN element
 * inherits, never by the UA text-align:center inside a <button>; the button's box
 * records its line's alignment for the same reason. */
static void test_build_inline_block_row_alignment(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><body><div><button>A</button><button>B</button></div>"
        "<section style=\"text-align:right\"><div><button>C</button></div></section>"
        "</body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *a = find_text(v, "A");
    const pv_run *c = find_text(v, "C");
    assert_non_null(a);
    assert_non_null(c);
    assert_true(a->cont_id >= 0 && c->cont_id >= 0);
    assert_int_equal(pv_cont_at(v, (size_t)a->cont_id)->justify, FX_JUSTIFY_START);
    assert_int_equal(pv_cont_at(v, (size_t)c->cont_id)->justify, FX_JUSTIFY_END);
    assert_true(a->block_id >= 0 && c->block_id >= 0);
    assert_int_equal(pv_box_at(v, (size_t)a->block_id)->line_align, 0);
    assert_int_equal(pv_box_at(v, (size_t)c->block_id)->line_align, CSS_ALIGN_RIGHT);
    pv_free(v);
    hp_document_free(doc);
}

/* loading="lazy" (HTML 4.8.4.4.2) is recorded on the image run so the front end can defer the
 * fetch until the image nears the viewport; the default and "eager" stay eager. */
static void test_build_img_loading_lazy_is_recorded(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><body><p><img src=\"https://x.test/a.png\" loading=\"lazy\" alt=\"a\"></p>"
        "<p><img src=\"https://x.test/b.png\" loading=\"LAZY\" alt=\"b\"></p>"
        "<p><img src=\"https://x.test/c.png\" loading=\"eager\" alt=\"c\"></p>"
        "<p><img src=\"https://x.test/d.png\" alt=\"d\"></p></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    int lazy = 0, eager = 0;
    for (size_t i = 0; i < v->count; ++i) {
        const pv_run *r = &v->runs[i];
        if (r->kind != PV_IMAGE || r->src == NULL) continue;
        if (strstr(r->src, "/a.png") || strstr(r->src, "/b.png")) { assert_int_equal(r->img_lazy, 1); lazy++; }
        else { assert_int_equal(r->img_lazy, 0); eager++; }
    }
    assert_int_equal(lazy, 2);
    assert_int_equal(eager, 2);
    pv_free(v);
    hp_document_free(doc);
}

/* An author border:0 / border:none on a text field drops the native frame (Firefox does not
 * paint one): the run says so. A field with no author border, or with only some sides cleared,
 * keeps it. */
static void test_build_input_bare_chrome(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>.a{border:0}.b{border:none}.c{border-top:0}.d{padding:4px}</style></head><body>"
        "<p><input class=\"a\" placeholder=\"za\"></p>"
        "<p><input class=\"b\" placeholder=\"zb\"></p>"
        "<p><input class=\"c\" placeholder=\"zc\"></p>"
        "<p><input class=\"d\" placeholder=\"zd\"></p>"
        "<p><input placeholder=\"ze\"></p></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_int_equal(find_text(v, "za")->ctl_bare, 1);
    assert_int_equal(find_text(v, "zb")->ctl_bare, 1);
    assert_int_equal(find_text(v, "zc")->ctl_bare, 0);
    assert_int_equal(find_text(v, "zd")->ctl_bare, 0);
    assert_int_equal(find_text(v, "ze")->ctl_bare, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* `float` does not apply to a flex item (Flexbox 1 section 4): jkanime's floated switch
 * inside a `.row` stays on the row's line instead of founding a float band. */
static void test_build_float_ignored_in_flex_item(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>.r{display:flex}.f{float:left;width:63px}</style></head><body>"
        "<div class=\"r\"><div class=\"f\">sw</div><div>field</div></div>"
        "<div><div class=\"f\">real</div></div></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *sw = find_text(v, "sw");
    const pv_run *re = find_text(v, "real");
    assert_non_null(sw); assert_non_null(re);
    assert_int_equal(sw->float_side, 0);
    assert_int_equal(sw->float_id, -1);
    assert_int_equal(re->float_side, CSS_FLOAT_LEFT);
    pv_free(v);
    hp_document_free(doc);
}

/* A text field whose author frame replaces the native one keeps the UA Field background
 * unless the author set one; an author background and a button are left alone. */
static void test_build_input_keeps_ua_field_background(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>.a{border:0;border-radius:25px}.b{border-radius:4px;"
        "background:#123456}.c{border:0;background:transparent}</style></head><body>"
        "<p><input class=\"a\" placeholder=\"ra\"></p>"
        "<p><input class=\"b\" placeholder=\"rb\"></p>"
        "<p><input class=\"c\" placeholder=\"rc\"></p></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *a = find_text(v, "ra");
    const pv_run *b = find_text(v, "rb");
    const pv_run *c = find_text(v, "rc");
    assert_non_null(a); assert_non_null(b); assert_non_null(c);
    assert_true(a->own_box_id >= 0);
    assert_int_equal(pv_box_at(v, (size_t)a->own_box_id)->bg_rgb, PV_UA_FIELD_BG);
    assert_true(b->own_box_id >= 0);
    assert_int_equal(pv_box_at(v, (size_t)b->own_box_id)->bg_rgb, 0x123456);
    if (c->own_box_id >= 0)
        assert_int_not_equal(pv_box_at(v, (size_t)c->own_box_id)->bg_rgb, PV_UA_FIELD_BG);
    pv_free(v);
    hp_document_free(doc);
}

/* A styled text field records its own box and its ::placeholder style. */
static void test_build_input_own_box_and_placeholder(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>.i{border:1px solid #888;width:260px}"
        ".i::placeholder{opacity:0}.j::placeholder{color:#ff0000}</style></head><body>"
        "<p><input class=\"i\" placeholder=\"hid\"></p>"
        "<p><input class=\"j\" placeholder=\"red\"></p>"
        "<p><input placeholder=\"plain\"></p></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *h = find_text(v, "hid");
    const pv_run *r = find_text(v, "red");
    const pv_run *p = find_text(v, "plain");
    assert_non_null(h); assert_non_null(r); assert_non_null(p);
    assert_true(h->own_box_id >= 0);
    assert_int_equal(h->ph_color, PV_PH_HIDDEN);
    assert_int_equal(r->ph_color, 0xff0000);
    assert_int_equal(p->ph_color, PV_PH_THEME);
    /* An unstyled field has the UA sheet's box: Firefox's 2px frame drawn as a 1px ring. */
    assert_true(p->own_box_id >= 0);
    assert_int_equal(pv_box_at(v, (size_t)p->own_box_id)->bord_tw, 1);
    assert_int_equal(pv_box_at(v, (size_t)p->own_box_id)->pad_l, 3);
    pv_free(v);
    hp_document_free(doc);
}


/* An out-of-flow child (github's absolute <svg> tab-selection overlay) or a
 * display:none one is not part of the line: the inline-block row of its siblings
 * still forms. It used to disqualify the row and stack every tab vertically. */
static void test_build_inline_block_row_ignores_oof_child(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>.s{position:absolute;top:0;left:0}.h{display:none}"
        ".b{display:inline-block}</style></head><body><div>"
        "<svg class=\"s\" width=\"10\" height=\"10\"><rect width=\"1\" height=\"1\"/></svg>"
        "<span class=\"h\">x</span>"
        "<span class=\"b\">A</span><span class=\"b\">B</span></div></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *a = find_text(v, "A");
    const pv_run *b = find_text(v, "B");
    assert_non_null(a); assert_non_null(b);
    assert_true(a->cont_id >= 0);
    assert_int_equal(a->cont_id, b->cont_id);
    assert_int_equal(pv_cont_at(v, (size_t)a->cont_id)->anon_row, 1);
    pv_free(v);
    hp_document_free(doc);
}


/* `background-color: currentColor` where nobody declared a colour is the initial one, black: every icon
 * drawn as a mask over it was invisible. */
static void test_build_current_color_background_has_initial(void **state) {
    (void)state;
    static const char *const H[] = {
        "<html><body><i style='display:inline-block;width:9px;height:9px;background-color:currentColor'></i></body></html>",
        "<html><body style='color:#123456'><i style='display:inline-block;width:9px;height:9px;background-color:currentColor'></i></body></html>" };
    static const int want[] = { 0x000000, 0x123456 };
    for (size_t k = 0; k < 2; ++k) {
        hp_document *doc = parse(H[k]);
        pv_view *v = NULL;
        assert_int_equal(pv_build(doc, &v), PV_OK);
        int seen = 0;
        for (size_t i = 0; pv_box_at(v, i) != NULL; ++i)
            if (pv_box_at(v, i)->display == CSS_DISP_INLINE_BLOCK) { ++seen; assert_int_equal(pv_box_at(v, i)->bg_rgb, want[k]); }
        assert_int_equal(seen, 1);
        pv_free(v);
        hp_document_free(doc);
    }
}

/* `width: auto` on a block-level control is the control's own size (HTML 15.5), not the line's; and
 * what the user may not edit is marked, through a disabled fieldset too (not its first legend). */
/* A grid item that is itself a container sits in its named area like any other; `span` keeps the start. */
static void test_named_area_of_a_nested_container(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><style>.g{display:grid;grid-template-areas:'a a a' 'b b b' '. c c'}"
        ".a{grid-area:a;display:grid}.b{grid-area:b;display:flex}.c{grid-area:c;display:flex;grid-row-end:span 2}"
        "</style></head><body><div class=g><div class=c><i>c</i></div><div class=b><i>b</i></div>"
        "<div class=a><i>a</i></div></div></body></html>";
    static const int want[3][4] = { { 2, 1, 2, 2 }, { 1, 0, 0, 3 }, { 0, 0, 0, 3 } };
    hp_document *doc = parse(H);
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    int seen = 0;
    for (size_t i = 0; i < pv_cont_count(v); ++i) {
        const pv_cont_def *d = pv_cont_at(v, i);
        if (d->parent_id < 0) continue;
        assert_true(seen < 3);
        assert_int_equal(d->item_row_start, want[seen][0]);
        assert_int_equal(d->item_col_start, want[seen][1]);
        assert_int_equal(d->item_row_span, want[seen][2]);
        assert_int_equal(d->item_col_span, want[seen][3]);
        ++seen;
    }
    assert_int_equal(seen, 3);
    pv_free(v);
    hp_document_free(doc);
}

/* Cells with no table around them share an anonymous row (CSS 2.1 17.2.1). */
static void test_bare_table_cells_share_a_row(void **state) {
    (void)state;
    hp_document *doc = parse("<html><head><style>.c{display:table-cell;padding:4px}</style></head><body><div id=o>"
                             "<span class=c><svg width=24 height=24></svg></span> <p class=c>text <a href=x>l</a></p></div>"
                             "<div><p class=c>alone</p></div></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_int_equal(pv_cont_count(v), 1);
    const pv_cont_def *d = pv_cont_at(v, 0);
    assert_int_equal(d->display, BX_DISPLAY_FLEX);
    assert_int_equal(d->wrap, CSS_FW_NOWRAP);
    assert_int_equal(d->anon_row, 0);
    int item[2] = { 0, 0 };
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_SVG) item[0] = r->cont_item;
        if (r->text != NULL && strstr(r->text, "text") != NULL) item[1] = r->cont_item;
        if (r->text != NULL && strstr(r->text, "alone") != NULL) assert_int_equal(r->cont_id, -1);
    }
    assert_true(item[0] > 0 && item[1] > 0 && item[0] != item[1]);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_block_control_keeps_its_size(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><body><input style='display:block' value=v0><textarea style='display:block'>v1</textarea>"
        "<input style='display:block;width:50%' value=v2 readonly><input value=v3 disabled>"
        "<fieldset disabled><legend><input value=v4></legend><p><input value=v5></p></fieldset></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    static const int fit[] = { 1, 1, 0 }, lock[] = { 0, 0, 1, 2, 0, 2 };
    size_t k = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind != PV_INPUT) continue;
        assert_true(k < 6);
        assert_int_equal(r->value[1], '0' + (int)k);
        assert_int_equal(r->ctl_lock, lock[k]);
        if (k < 3) assert_int_equal(pv_box_at(v, (size_t)r->own_box_id)->box_w_intrinsic, fit[k]);
        ++k;
    }
    assert_int_equal(k, 6);
    pv_free(v);
    hp_document_free(doc);
}

/* display:inline-flex|inline-grid is an INLINE-level flex/grid container (CSS Display 3
 * section 2): it shrinks to fit like an inline-block and shares a row with its inline-level
 * siblings. As a flex ITEM it is blockified and its container sizes it. */
static void test_build_inline_flex_is_inline_level(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><body>"
        "<div><a style='display:inline-flex;border:1px solid #000'><b>one</b></a> "
        "<a style='display:inline-grid;border:1px solid #000'><b>two</b></a></div>"
        "<div><span style='display:flex;border:1px solid #000'>blk</span></div>"
        "<div><a style='display:inline-flex;width:200px;border:1px solid #000'>wide</a></div>"
        "<div style='display:flex'><a style='display:inline-flex;border:1px solid #000'>item</a></div>"
        "</body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *one = find_text(v, "one"), *two = find_text(v, "two");
    const pv_run *blk = find_text(v, "blk"), *wide = find_text(v, "wide");
    const pv_run *item = find_text(v, "item");
    assert_non_null(one); assert_non_null(two); assert_non_null(blk);
    assert_non_null(wide); assert_non_null(item);
    assert_int_equal(pv_box_at(v, (size_t)pv_box_at(v, (size_t)one->block_id)->parent_id)->box_w_intrinsic, 1);
    assert_int_equal(pv_box_at(v, (size_t)pv_box_at(v, (size_t)two->block_id)->parent_id)->box_w_intrinsic, 1);
    assert_int_equal(pv_box_at(v, (size_t)blk->block_id)->box_w_intrinsic, 0);
    assert_int_equal(pv_box_at(v, (size_t)wide->block_id)->box_w_intrinsic, 0);
    assert_int_equal(pv_box_at(v, (size_t)item->block_id)->box_w_intrinsic, 0);
    /* The two inline-level containers share ONE anonymous wrapping row. */
    const pv_cont_def *c1 = pv_cont_at(v, (size_t)one->cont_id);
    assert_non_null(c1);
    int row = c1->parent_id;
    assert_true(row >= 0);
    assert_int_equal(pv_cont_at(v, (size_t)two->cont_id)->parent_id, row);
    assert_int_equal(pv_cont_at(v, (size_t)row)->anon_row, 1);
    pv_free(v);
    hp_document_free(doc);
}

/* A real page registers more than 256 flex/grid containers (GitHub's front page: every
 * link is an inline-flex, every list a flex). Past the old cap a container silently
 * lost its layout -- the footer grid fell back to flow. */
static void test_build_container_registry_holds_a_real_page(void **state) {
    (void)state;
    enum { N = 600 };
    size_t cap = 64 + (size_t)N * 64;
    char *html = malloc(cap);
    assert_non_null(html);
    size_t n = (size_t)snprintf(html, cap, "<html><body>");
    for (int i = 0; i < N; ++i)
        n += (size_t)snprintf(html + n, cap - n, "<div style='display:flex'><b>k%d</b></div>", i);
    snprintf(html + n, cap - n, "</body></html>");
    hp_document *doc = parse(html);
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *last = find_text(v, "k599");
    assert_non_null(last);
    assert_true(last->cont_id >= 0);
    assert_int_equal(pv_cont_at(v, (size_t)last->cont_id)->display, BX_DISPLAY_FLEX);
    pv_free(v);
    hp_document_free(doc);
    free(html);
}

/* A FLOATED flex container that is the lone child of its parent is the single item of
 * the parent's anonymous row, packed to its float side (shrink-to-fit at the edge,
 * contained by the parent). It does not found a float band. Beside text it stays a
 * float. */
static void test_build_lone_float_container_is_row_item(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><body>"
        "<div><a style='display:flex;float:right;border:1px solid #000'>solo</a></div>"
        "<div><a style='display:flex;float:left;border:1px solid #000'>izq</a></div>"
        "<div>texto <a style='display:flex;float:right;border:1px solid #000'>mixto</a></div>"
        "</body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *solo = find_text(v, "solo"), *izq = find_text(v, "izq");
    const pv_run *mixto = find_text(v, "mixto");
    assert_non_null(solo); assert_non_null(izq); assert_non_null(mixto);
    assert_true(solo->float_id < 0);
    assert_true(solo->cont_id >= 0);
    int row = pv_cont_at(v, (size_t)solo->cont_id)->parent_id;
    assert_true(row >= 0);
    assert_int_equal(pv_cont_at(v, (size_t)row)->anon_row, 1);
    assert_int_equal(pv_cont_at(v, (size_t)row)->justify, FX_JUSTIFY_END);
    int lrow = pv_cont_at(v, (size_t)izq->cont_id)->parent_id;
    assert_true(lrow >= 0);
    assert_int_equal(pv_cont_at(v, (size_t)lrow)->justify, FX_JUSTIFY_START);
    assert_true(mixto->float_id >= 0);     /* beside text: still a float */
    pv_free(v);
    hp_document_free(doc);
}

/* React writes the space between a word and a link as its own text node: in a heading too it separates
 * them, while the one that would open the heading's line, or its next block, generates nothing. */
static void test_build_blank_nodes_of_a_heading(void **state) {
    (void)state;
    hp_document *doc = parse("<html><body><h1> <b>uBlock</b><span style='display:block'> <i>by</i> <a href='https://e.example/'>"
                             "Raymond</a></span> </h1><p>after</p></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    char seen[128] = "";
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        strncat(seen, r->block_break ? "|" : "+", sizeof seen - strlen(seen) - 1);
        strncat(seen, r->text != NULL ? r->text : "", sizeof seen - strlen(seen) - 1);
    }
    assert_string_equal(seen, "|uBlock|by+ +Raymond|after");
    pv_free(v);
    hp_document_free(doc);
}

/* width:max-content|fit-content reaches the box as a shrink-to-fit request. */
static void test_build_intrinsic_width_flag(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><body><div style=\"width:max-content;border:1px solid #000\">m</div>"
        "<div style=\"width:fit-content;border:1px solid #000\">f</div>"
        "<div style=\"width:200px;border:1px solid #000\">p</div>"
        "<div style=\"width:min-content;border:1px solid #000\">n</div></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_int_equal(pv_box_at(v, (size_t)find_text(v, "n")->block_id)->box_w_intrinsic, PV_W_MIN_CONTENT);
    const pv_run *m = find_text(v, "m"), *f = find_text(v, "f"), *p = find_text(v, "p");
    assert_non_null(m); assert_non_null(f); assert_non_null(p);
    assert_int_equal(pv_box_at(v, (size_t)m->block_id)->box_w_intrinsic, 1);
    assert_int_equal(pv_box_at(v, (size_t)f->block_id)->box_w_intrinsic, 1);
    assert_int_equal(pv_box_at(v, (size_t)p->block_id)->box_w_intrinsic, 0);
    pv_free(v);
    hp_document_free(doc);
}


/* CSS stroke / stroke-width / fill:none reach an inline icon as root attributes
 * appended AFTER the author's, so the cascade wins (SVG 2 6.7 presentation
 * attributes lose to author CSS). */
static void test_svg_append_root_attrs(void **state) {
    (void)state;
    size_t n = 0;
    const char *m1 = "<svg viewBox=\"0 0 1 1\" stroke=\"#000\"><path d=\"\"/></svg>";
    char *a = pv_svg_append_root_attrs(m1, strlen(m1), " stroke=\"#ff0000\"", &n);
    assert_non_null(a);
    assert_string_equal(a, "<svg viewBox=\"0 0 1 1\" stroke=\"#000\" stroke=\"#ff0000\"><path d=\"\"/></svg>");
    assert_int_equal(n, strlen(a));
    free(a);
    const char *m2 = "<svg a=\">\"/>";
    char *b = pv_svg_append_root_attrs(m2, strlen(m2), " x=\"1\"", &n);
    assert_non_null(b);
    assert_string_equal(b, "<svg a=\">\" x=\"1\"/>");
    free(b);
    assert_null(pv_svg_append_root_attrs("no tag", 6, " x=\"1\"", &n));
}

/* Author CSS reaches every SVG descendant, not only the root: GitHub's open grid
 * edge path `.GridLine{fill:none}` was filled black as a 2600 px triangle. The
 * element's own declarations ride as attributes after its own (CSS beats a
 * presentation attribute; style="" still wins in svg_render). */
static void test_build_svg_descendant_css_paint(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>.gl{fill:none;stroke:#0000ff}.dot{fill:#ff0000}"
        ".gone{display:none}</style></head>"
        "<body><svg width=\"10\" height=\"10\"><path class=\"gl\" fill=\"#000\" d=\"M9 0V9H0\"/>"
        "<g><rect class=\"dot\" width=\"1\" height=\"1\"/></g>"
        "<rect class=\"gone\" width=\"5\" height=\"5\"/><text>a&lt;b</text></svg></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *svg = NULL;
    for (size_t i = 0; i < pv_count(v); ++i)
        if (pv_at(v, i)->kind == PV_SVG) svg = pv_at(v, i);
    assert_non_null(svg);
    const char *p = strstr(svg->text, "<path");
    assert_non_null(p);
    const char *e = strchr(p, '>');
    const char *fn = strstr(p, "fill=\"none\"");
    assert_true(fn != NULL && fn < e);
    assert_true(fn > strstr(p, "fill=\"#000\""));        /* after: it wins */
    const char *sb = strstr(p, "stroke=\"#0000ff\"");
    assert_true(sb != NULL && sb < e);
    const char *r = strstr(svg->text, "<rect class=\"dot\"");
    assert_non_null(r);
    const char *rf = strstr(r, "fill=\"#ff0000\"");
    assert_true(rf != NULL && rf < strchr(r, '>'));
    assert_null(strstr(svg->text, "gone"));                /* display:none: not drawn */
    assert_non_null(strstr(svg->text, "a&lt;b"));          /* text stays escaped */
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_svg_css_stroke_inherited(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>.ic{stroke:#00ff00;stroke-width:2;fill:none}</style></head>"
        "<body><span class=\"ic\"><svg width=\"10\" height=\"10\"><path d=\"M0 0L9 9\"/></svg>"
        "</span></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *svg = NULL;
    for (size_t i = 0; i < pv_count(v); ++i)
        if (pv_at(v, i)->kind == PV_SVG) svg = pv_at(v, i);
    assert_non_null(svg);
    assert_non_null(strstr(svg->text, "stroke=\"#00ff00\""));
    assert_non_null(strstr(svg->text, "stroke-width=\"2\""));
    assert_non_null(strstr(svg->text, "fill=\"none\""));
    pv_free(v);
    hp_document_free(doc);
}


/* An outer <svg>'s width/height attributes are presentation hints (SVG 2 §8.2): `height="100%"` is a
 * percentage of a DEFINITE containing-block height, through an absolutely positioned `height:100%`
 * wrapper to its positioned ancestor (Reddit's Apple sign-in overlay). Read as the width (315 px) it
 * stood over the login field and took its clicks. Against an auto height it stays auto (CSS 2.1 10.5). */
static void test_build_svg_percent_height_definite(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>.b{position:relative;width:375px;height:44px}"
        ".o{position:absolute;width:100%;height:100%;padding:0 8%;box-sizing:border-box}</style></head>"
        "<body><div class=\"b\"><div class=\"o\"><svg width=\"100%\" height=\"100%\">"
        "<rect width=\"100%\" height=\"100%\"/></svg></div></div></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *svg = find_svg(v);
    assert_non_null(svg);
    assert_int_equal(svg->img_h, 44);
    assert_int_equal(svg->box_w_pct, 1000);
    pv_free(v);
    hp_document_free(doc);

    doc = parse("<html><body><div><svg width=\"100%\" height=\"50%\"><rect width=\"9\" height=\"9\"/>"
                "</svg></div></body></html>");
    v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    svg = find_svg(v);
    assert_non_null(svg);
    assert_true(svg->img_h <= 0);              /* indefinite: auto, never a guess */
    pv_free(v);
    hp_document_free(doc);
}

/* A lone `display: table-cell` (no table around it: CSS 2.1 17.2.1 wraps it in an anonymous table)
 * holding text and a link is a rich cell: walked, never ALSO collected. GitHub's cookie banner
 * (`p{display:table-cell}`) painted its paragraph twice. */
static void test_build_lone_rich_table_cell_once(void **state) {
    (void)state;
    hp_document *doc = parse("<html><head><style>p{display:table-cell}</style></head><body><div>"
                             "<p>Alpha beta <a href=\"/x\">link</a></p></div></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    int alpha = 0, links = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text != NULL && strstr(r->text, "Alpha") != NULL) ++alpha;
        if (r->kind == PV_LINK) ++links;
    }
    assert_int_equal(alpha, 1);
    assert_int_equal(links, 1);            /* the link keeps its own run */
    pv_free(v);
    hp_document_free(doc);
}

/* text-wrap-style inherits; an explicit other style resets it. */
static void test_build_text_balance_inherits(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>body{text-wrap:balance}.n{text-wrap:wrap}</style></head>"
        "<body><h1>bal</h1><p class=\"n\">plain</p></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_int_equal(find_text(v, "bal")->text_balance, 1);
    assert_int_equal(find_text(v, "plain")->text_balance, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* user-select: none reaches the text below it until something allows it again. */
static void test_build_user_select(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>nav{user-select:none}.a{user-select:auto}.t{-webkit-user-select:text}</style></head>"
        "<body><p>free</p><nav><p>bar</p><p class=\"a\">still</p><p class=\"t\">again</p></nav></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_int_equal(find_text(v, "free")->unselectable, 0);
    assert_int_equal(find_text(v, "bar")->unselectable, 1);
    assert_int_equal(find_text(v, "still")->unselectable, 1);
    assert_int_equal(find_text(v, "again")->unselectable, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* Named local families (spec/text_shape.md section 7): the normalized list rides
 * the run, inherited from the nearest ancestor that declares one. */
static void test_build_font_list_inherits(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>"
        "body{font-family:Helvetica,Arial,sans-serif}.m{font-family:monospace}"
        "</style></head><body>"
        "<p>plain <b>bold</b></p><p class=\"m\">mono</p></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *a = find_text(v, "plain ");
    assert_non_null(a);
    assert_non_null(a->font_list);
    assert_string_equal(a->font_list, "helvetica,arial,sans-serif");
    const pv_run *b = find_text(v, "bold");
    assert_non_null(b);
    assert_non_null(b->font_list);
    assert_string_equal(b->font_list, "helvetica,arial,sans-serif");
    const pv_run *m = find_text(v, "mono");
    assert_non_null(m);
    assert_non_null(m->font_list);
    assert_string_equal(m->font_list, "monospace");
    pv_free(v);
    hp_document_free(doc);
}

/* Hito 23b-2: the flex/grid container params now come from the cascade, so a
 * <style> rule (not only inline style=) feeds gap/justify/columns. */
/* CSS inheritance starts at the ROOT element. The context walk used to stop at the
 * rendering root (<body>), so every `html { ... }` declaration was dropped: with
 * `html{font-size:90%}` -- DuckDuckGo's, and an ordinary idiom next to 62.5% -- all
 * text stayed at 16px while the author asked for 14.4, making every line on the page
 * ~11% too tall. Inherited properties must reach a run from <html> too. */
static void test_build_root_element_style_inherits(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>html{font-size:200%;color:#ff0000}</style></head>"
        "<body><p>root sized</p></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *r = find_text(v, "root sized");
    assert_non_null(r);
    assert_int_equal(r->font_scale, 200 * CSS_FONT_PCT);
    assert_int_equal(r->fg_rgb, 0xff0000);
    pv_free(v);
    hp_document_free(doc);
}

/* A percentage on the root is relative to the UA default, and a nearer ancestor
 * still wins over it -- the root is the START of the inheritance chain, not an
 * override of it. */
static void test_build_root_font_size_is_overridable(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>html{font-size:200%}body{font-size:50%}</style></head>"
        "<body><p>nearer wins</p></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *r = find_text(v, "nearer wins");
    assert_non_null(r);
    /* 200% at the root, halved again at body: the relative factors compose. */
    assert_int_equal(r->font_scale, 100 * CSS_FONT_PCT);
    pv_free(v);
    hp_document_free(doc);
}

/* CSS Flexbox 4.1: "An absolutely-positioned child of a flex container does not
 * participate in flex layout" -- it is not a flex item, so it neither takes a share
 * of the line nor contributes to sizing it. It used to be grouped as an ordinary
 * item, which is what squeezed a `flex-grow:1` heading down to a sliver whenever it
 * had an absolutely-positioned sibling (the measured Wikipedia title bug). */
static void test_build_abs_child_is_not_a_flex_item(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='display:flex;position:relative'>"
        "<h1 style='flex-grow:1'>title</h1>"
        "<div style='position:absolute'>menu</div>"
        "</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *title = find_text(v, "title");
    const pv_run *menu = find_text(v, "menu");
    assert_non_null(title);
    assert_non_null(menu);
    /* The in-flow child is a real item of the container. */
    assert_true(title->cont_id >= 0);
    assert_int_equal(title->cont_display, BX_DISPLAY_FLEX);
    /* The absolutely positioned one is not: it must not claim an item slot in
     * that container, or the line is sized as if it were there. */
    assert_int_not_equal(menu->cont_id, title->cont_id);
    pv_free(v);
    hp_document_free(doc);
}

/* An out-of-flow run carries no block_break (spec/page_view.md): it is removed
 * from flow (CSS 2.1 9.7), so its boundary must not flush the line. Regression:
 * a flex item holding an absolutely-positioned badge split the row band at every
 * item and a 4-column grid rendered 1 per row (measured on jkanime). */
static void test_build_abs_run_carries_no_block_break(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='display:flex;flex-wrap:wrap;position:relative'>"
        "<div style='flex:0 0 25%'>A<div style='position:absolute'>1</div></div>"
        "<div style='flex:0 0 25%'>B<span><span style='position:absolute'>"
        "<span>2</span></span></span></div>"
        "</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *badge = find_text(v, "1");
    assert_non_null(badge);
    assert_int_equal(badge->block_break, 0);
    assert_int_equal(badge->oof_subtree, 1);
    /* Nested inside an undecorated abspos wrapper: the flag is subtree-wide,
     * not just the element's own position (no box marks the region). */
    const pv_run *nested = find_text(v, "2");
    assert_non_null(nested);
    assert_int_equal(nested->block_break, 0);
    assert_int_equal(nested->oof_subtree, 1);
    /* In-flow neighbours are untouched on both axes. */
    const pv_run *a = find_text(v, "A");
    assert_non_null(a);
    assert_int_equal(a->oof_subtree, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* Same rule through the stylesheet cascade (class selectors, not inline
 * style): the subtree walk must see the abspos ancestor's resolved style. */
static void test_build_oof_flag_via_cascade(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>"
        ".badges{position:absolute;top:7px;left:6px;}"
        ".badge{display:inline-block;}"
        "</style></head><body>"
        "<div class=\"badges\"><span class=\"badge\">Ep 2</span></div>"
        "<p>after</p></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *ep = find_text(v, "Ep 2");
    assert_non_null(ep);
    assert_int_equal(ep->block_break, 0);
    assert_int_equal(ep->oof_subtree, 1);
    const pv_run *after = find_text(v, "after");
    assert_non_null(after);
    assert_int_equal(after->oof_subtree, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* jkanime badges idiom: inline-block pills inside an undecorated absolute
 * wrapper. The pill text is OOF by ancestry even though no box marks it. */
static void test_build_oof_flag_badges_idiom(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<html><head><style>"
        ".badges{position:absolute;top:7px;left:6px;}"
        ".badges-top{position:absolute;right:5px;top:10px;}"
        ".badge{display:inline-block;padding:.25em .4em;}"
        "</style></head><body>"
        "<div class=\"badges badges-top\"><span class=\"badge\">Ep 2</span></div>"
        "<p>after</p></body></html>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *ep = find_text(v, "Ep 2");
    assert_non_null(ep);
    assert_int_equal(ep->block_break, 0);
    assert_int_equal(ep->oof_subtree, 1);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_flex_container_from_sheet(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>.row{display:flex;gap:16px;justify-content:space-between}</style>"
        "<div class='row'><p>one</p><p>two</p></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *one = find_text(v, "one");
    const pv_run *two = find_text(v, "two");
    assert_non_null(one);
    assert_non_null(two);
    assert_int_equal(one->cont_display, BX_DISPLAY_FLEX);
    assert_int_equal(one->cont_gap, 16);
    assert_int_equal(one->cont_justify, FX_JUSTIFY_SPACE_BETWEEN);
    assert_int_equal(one->cont_id, two->cont_id);
    assert_true(one->cont_id >= 0);

    pv_free(v);
    hp_document_free(doc);
}

static void test_build_grid_columns_from_sheet(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>#g{display:grid;grid-template-columns:1fr 1fr 1fr 1fr}</style>"
        "<div id='g'><span>a</span><span>b</span></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *a = find_text(v, "a");
    assert_non_null(a);
    assert_int_equal(a->cont_display, BX_DISPLAY_GRID);
    assert_int_equal(a->cont_cols, 4);
    assert_true(a->cont_id >= 0);

    pv_free(v);
    hp_document_free(doc);
}

/* The sheet sets the container; an inline style= on the same element overrides one
 * param (cascade: inline wins) while the sheet still supplies the rest. */
static void test_build_container_sheet_inline_cascade(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>.row{display:flex;gap:5px;justify-content:center}</style>"
        "<div class='row' style='gap:25px'><p>x</p></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *x = find_text(v, "x");
    assert_non_null(x);
    assert_int_equal(x->cont_display, BX_DISPLAY_FLEX);  /* sheet */
    assert_int_equal(x->cont_gap, 25);                   /* inline wins */
    assert_int_equal(x->cont_justify, FX_JUSTIFY_CENTER);/* sheet */

    pv_free(v);
    hp_document_free(doc);
}

/* A run with no flex/grid ancestor carries the no-container defaults. */
static void test_container_defaults(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, "x", NULL), PV_OK);
    assert_int_equal(pv_at(v, 0)->cont_id, -1);
    assert_int_equal(pv_at(v, 0)->cont_display, 0);
    pv_set_container(v, 2, BX_DISPLAY_GRID, 8, FX_JUSTIFY_END, 4, 0, -1, 0);
    assert_int_equal(pv_at(v, 0)->cont_id, 2);
    assert_int_equal(pv_at(v, 0)->cont_display, BX_DISPLAY_GRID);
    assert_int_equal(pv_at(v, 0)->cont_cols, 4);
    pv_set_container(NULL, 0, 0, 0, 0, 0, 0, -1, 0); /* NULL-safe */
    pv_free(v);
}

/* --- author box model (Hito 23b-3) --- */

/* A wrapper with max-width + margin:0 auto + horizontal padding centers a readable
 * column: its descendant runs all carry the same horizontal box, even from a
 * <style> rule (not just inline style=). */
static void test_build_box_wrapper_centering_from_sheet(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>.page{max-width:600px;margin:0 auto;"
        "padding-left:20px;padding-right:20px}</style>"
        "<div class='page'><p>alpha</p><p>beta</p></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *alpha = find_text(v, "alpha");
    const pv_run *beta = find_text(v, "beta");
    assert_non_null(alpha);
    assert_non_null(beta);
    /* max-width rides its own channel (tanda 40): width and max-width are two
     * <length-percentage> values, never one folded cap. */
    assert_int_equal(alpha->box_w, 0);
    assert_int_equal(alpha->box_mw, 600);
    assert_int_equal(alpha->box_center, 1);
    assert_int_equal(alpha->box_l, 20);
    assert_int_equal(alpha->box_r, 20);
    /* the wrapper is not the leaf block of these paragraphs, so its vertical
     * margins do not override the leaf's UA margin. */
    assert_int_equal(alpha->box_mt, PV_LEN_UNSET);
    assert_int_equal(beta->box_mw, 600);
    assert_int_equal(beta->box_center, 1);

    pv_free(v);
    hp_document_free(doc);
}

/* A leaf block's own box: vertical margins override the UA, horizontal padding +
 * a fixed width inset and cap the content. No centering without margin:auto. */
static void test_build_box_leaf_inline(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><p style='margin-top:50px;margin-bottom:5px;"
        "padding-left:30px;width:400px'>solo</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *solo = find_text(v, "solo");
    assert_non_null(solo);
    /* A margin belongs to an ELEMENT and is applied exactly once, OUTSIDE its
     * border box. This <p> declares padding and a width, so it generates a box --
     * and the box is therefore the owner of its vertical margins. The run inside
     * carries 0, or the painter would apply the same 50px a second time INSIDE the
     * box, making the block taller instead of moving it down. */
    assert_int_equal(solo->box_mt, 0);
    assert_int_equal(solo->box_mb, 0);
    assert_true(solo->block_id >= 0);
    const pv_box_def *bd = pv_box_at(v, (size_t)solo->block_id);
    assert_non_null(bd);
    assert_int_equal(bd->box_mt, 50);
    assert_int_equal(bd->box_mb, 5);
    /* The horizontal half stays on the run: a horizontal margin never collapses,
     * so page_view folds it into the box inset the way it always has. */
    assert_int_equal(solo->box_l, 30);
    assert_int_equal(solo->box_r, 0);
    assert_int_equal(solo->box_w, 400);
    assert_int_equal(solo->box_center, 0);

    pv_free(v);
    hp_document_free(doc);
}

/* Quirks mode (HTML 15.3.10): the default margin that opens <body> or a cell, or closes a cell, is
 * not there; one the author wrote stays, and so does everything in a standards page. */
static void test_quirk_margins(void **state) {
    (void)state;
    static const char B[] = "<body><p>one</p><p>two</p><table><tr><td><p>cell</p></td></tr></table></body>";
    for (int std = 0; std < 2; ++std) {
        char h[256];
        (void)snprintf(h, sizeof h, "%s%s", std ? "<!doctype html>" : "", B);
        hp_document *doc = parse(h);
        pv_view *v = NULL;
        assert_int_equal(pv_build(doc, &v), PV_OK);
        const int none = std ? PV_LEN_UNSET : 0;
        assert_int_equal(find_text(v, "one")->box_mt, none);
        assert_int_equal(find_text(v, "one")->box_mb, PV_LEN_UNSET);
        assert_int_equal(find_text(v, "two")->box_mt, PV_LEN_UNSET);
        assert_int_equal(find_text(v, "cell")->box_mb, none);
        pv_free(v);
        hp_document_free(doc);
    }
}

/* A run with no author box carries the neutral defaults; pv_set_box fixes the
 * last run and is NULL-safe. */
static void test_box_defaults_and_setter(void **state) {
    (void)state;
    hp_document *doc = parse("<!doctype html><body><p>plain</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *p = find_text(v, "plain");
    assert_non_null(p);
    assert_int_equal(p->box_l, 0);
    assert_int_equal(p->box_r, 0);
    assert_int_equal(p->box_w, 0);
    assert_int_equal(p->box_center, 0);
    assert_int_equal(p->box_mt, PV_LEN_UNSET);
    assert_int_equal(p->box_mb, PV_LEN_UNSET);
    pv_free(v);
    hp_document_free(doc);

    pv_view *w = pv_new();
    assert_int_equal(pv_append(w, PV_TEXT, 0, 0, "x", NULL), PV_OK);
    pv_set_box(w, 12, 8, 500, 1, 40, 4);
    assert_int_equal(pv_at(w, 0)->box_l, 12);
    assert_int_equal(pv_at(w, 0)->box_r, 8);
    assert_int_equal(pv_at(w, 0)->box_w, 500);
    assert_int_equal(pv_at(w, 0)->box_center, 1);
    assert_int_equal(pv_at(w, 0)->box_mt, 40);
    assert_int_equal(pv_at(w, 0)->box_mb, 4);
    pv_set_box(NULL, 0, 0, 0, 0, 0, 0); /* NULL-safe */
    pv_free(w);
}

/* --- box engine (Hito 23b-8 Step A): identity + box decoration on a run --- */

static void test_build_boxdeco_h_margin_alone_creates_box(void **state) {
    (void)state;
    /* A block with ONLY a horizontal margin (no padding/border/width/height) must
     * still generate a box, or the painter has nowhere to apply `margin-right: 320px`
     * and the two-column float+margin layout falls back to full page width. `auto`
     * and `0` are excluded (centring idiom / universal reset). */
    hp_document *doc = parse(
        "<body><div style='margin-right:320px'>col</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *col = find_text(v, "col");
    assert_non_null(col);
    assert_true(col->block_id >= 0);
    const pv_box_def *bx = pv_box_at(v, (size_t)col->block_id);
    assert_non_null(bx);
    assert_int_equal(bx->box_r, 320);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_boxdeco_h_margin_zero_auto_no_box(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='margin-right:0;margin-left:0'>m</div>"
        "<div style='margin:0 auto'>c</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *m = find_text(v, "m");
    const pv_run *c = find_text(v, "c");
    assert_non_null(m);
    assert_non_null(c);
    assert_int_equal(m->block_id, -1);
    assert_int_equal(c->block_id, -1);
    pv_free(v);
    hp_document_free(doc);
}

/* `height: fit-content` on the block axis behaves as `auto` (CSS Sizing 3 5.1):
 * with indefinite available space a block sizes by its content. It must NOT set
 * box_h/box_h_set (that collapsed the box to 0 and buried max-height with it --
 * jkanime's `.trending_div{height:fit-content;max-height:1200px;overflow:scroll}`
 * sidebar grew to ~7000px instead of clipping at 1200). */
/* A box knows the element that generated it (spec/js_geom.md): the painter
 * attributes the box's laid-out rect to that node so page JS can measure it. */
static void test_build_boxdef_carries_node_id(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='border:1px solid red;height:40px'>inside</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *r = find_text(v, "inside");
    assert_non_null(r);
    assert_true(r->block_id >= 0);
    const pv_box_def *bx = pv_box_at(v, (size_t)r->block_id);
    assert_non_null(bx);
    assert_int_not_equal(bx->node_id, DOM_NODE_NONE);
    assert_int_equal(bx->node_id, r->node_id);
    pv_free(v);
    hp_document_free(doc);
}

/* CSS 2.1 10.5: an absolutely positioned box's percentage height resolves
 * against the PADDING box of its containing block (the nearest positioned
 * ancestor), not against that ancestor's content height. */
static void test_build_abs_height_pct_uses_padding_box(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='position:relative;height:60px;padding:10px 0'>"
        "<div style='position:absolute;top:0;height:100%;background:#f00'>X</div>"
        "</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *r = find_text(v, "X");
    assert_non_null(r);
    const pv_box_def *bx = pv_box_at(v, (size_t)r->block_id);
    assert_non_null(bx);
    assert_int_equal(bx->box_h, 80);   /* 60 content + 2 x 10 padding */
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_boxdeco_fit_content_height_is_auto(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='height:fit-content;max-height:100px;overflow-y:scroll'>"
        "<div>one</div><div>two</div><div>three</div><div>four</div><div>five</div>"
        "</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *r = find_text(v, "one");
    assert_non_null(r);
    assert_true(r->block_id >= 0);
    const pv_box_def *bx = pv_box_at(v, (size_t)r->block_id);
    assert_non_null(bx);
    assert_int_equal(bx->box_h, 0);
    assert_int_equal(bx->box_h_set, 0);
    assert_int_equal(bx->box_max_h, 100);
    pv_free(v);
    hp_document_free(doc);
}

/* Same for `min-content`: an intrinsic keyword on the block axis is content
 * height, never a declared 0 that arms box_h_set. */
static void test_build_boxdeco_min_content_height_is_auto(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='height:min-content;max-height:100px'>txt</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *r = find_text(v, "txt");
    assert_non_null(r);
    assert_true(r->block_id >= 0);
    const pv_box_def *bx = pv_box_at(v, (size_t)r->block_id);
    assert_non_null(bx);
    assert_int_equal(bx->box_h, 0);
    assert_int_equal(bx->box_h_set, 0);
    assert_int_equal(bx->box_max_h, 100);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_boxdeco_border_padding(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='border:2px solid #ff0000;padding:10px;"
        "box-sizing:border-box'>solo</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *solo = find_text(v, "solo");
    assert_non_null(solo);
    assert_true(solo->block_id >= 0);
    const pv_box_def *bx = pv_box_at(v, (size_t)solo->block_id);
    assert_non_null(bx);
    assert_int_equal(bx->bord_tw, 2);
    assert_int_equal(bx->bord_rw, 2);
    assert_int_equal(bx->bord_bw, 2);
    assert_int_equal(bx->bord_lw, 2);
    assert_int_equal(bx->bord_ts, CSS_BST_SOLID);
    assert_int_equal(bx->bord_tc, 0xff0000);
    assert_int_equal(bx->pad_t, 10);
    assert_int_equal(bx->pad_r, 10);
    assert_int_equal(bx->pad_b, 10);
    assert_int_equal(bx->pad_l, 10);
    assert_int_equal(bx->box_sizing, CSS_BOXS_BORDER);
    pv_free(v);
    hp_document_free(doc);
}

/* An empty <div> with a background + explicit height paints an 8px bar in a real
 * browser. It has no text, so the text-node walk never reaches it; page_view must
 * still emit a placeholder run carrying its box so the layout reserves the height
 * and the painter draws the background. Nested empty boxes resolve via parent links. */
/* display:none keeps a control out of the page, not out of its form (HTML 4.10.21.4): a Rails CSRF token
 * lives in a hidden <div>. And an empty <button> (an icon button) is a box like any other. */
static void test_hidden_controls_and_empty_button(void **state) {
    (void)state;
    static const char H[] = "<form action=\"https://a.test/x\" method=post><div style=\"display:none\">"
        "<input name=token value=abc><textarea name=ans>r</textarea><input type=checkbox name=off>"
        "<input type=checkbox name=on checked><input type=submit name=s><button name=b>x</button></div>"
        "<button type=button style=\"width:48px;height:48px;background:#0a0;border:0\"></button></form>";
    hp_document *doc = parse(H);
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    char got[128] = "";
    size_t boxes = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_INPUT && r->input_type == PV_IN_HIDDEN) {
            size_t n = strlen(got);
            snprintf(got + n, sizeof got - n, "%s=%s;", r->name, r->value ? r->value : "");
        } else if (r->kind == PV_TEXT && r->block_id >= 0 && r->text[0] == '\0') {
            ++boxes;
        } else {
            assert_true(r->kind != PV_INPUT);
        }
    }
    assert_string_equal(got, "token=abc;ans=r;on=on;");
    assert_int_equal(boxes, 1);
    pv_free(v);
    hp_document_free(doc);
}

/* An empty out-of-flow element between two blocks leaves the source newlines around it collapsed. */
static void test_empty_oof_button_keeps_blanks_collapsed(void **state) {
    (void)state;
    hp_document *doc = parse("<div style=\"position:relative\"><div>a</div>\n"
        "<button style=\"position:absolute;width:9px;height:9px;background:#0a0\"></button>\n</div>\n<div>b</div>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    for (size_t i = 0; i < pv_count(v); ++i) assert_string_not_equal(pv_at(v, i)->text, " ");
    assert_int_equal(pv_at(v, pv_count(v) - 1)->block_break, 1);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_empty_box_gets_run_and_box(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><p>before</p>"
        "<div style='background:#ff0000;height:8px'></div>"
        "<p>after</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    /* The bar's box exists with the right background + height. */
    int box_ok = 0, box_idx = -1;
    for (size_t i = 0; i < pv_box_count(v); ++i) {
        const pv_box_def *b = pv_box_at(v, i);
        if (b != NULL && b->bg_rgb == 0xff0000 && b->box_h == 8) { box_ok = 1; box_idx = (int)i; }
    }
    assert_true(box_ok);
    /* Some run anchors that box as its block_id (the placeholder). */
    int anchored = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        if (pv_at(v, i)->block_id == box_idx) anchored = 1;
    }
    assert_true(anchored);
    pv_free(v);
    hp_document_free(doc);
}

/* A page past 1024 boxes is ordinary: GitHub's home page with its JS running mounts more, and
 * every box after the cap collapsed onto one, so its testimonial avatars measured against the
 * whole section (900 px photos). The 2000th decorated element keeps its own box. */
static void test_build_box_registry_holds_2000_boxes(void **state) {
    (void)state;
    size_t cap = 2000 * 64 + 64;
    char *html = malloc(cap);
    assert_non_null(html);
    size_t n = (size_t)snprintf(html, cap, "<body>");
    for (int i = 0; i < 2000; ++i) {
        int r = snprintf(html + n, cap - n,
                         "<div style='background:#%06x;padding:1px'>x</div>", i + 1);
        assert_true(r > 0 && (size_t)r < cap - n);
        n += (size_t)r;
    }
    hp_document *doc = parse(html);
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    int last = -1;
    for (size_t i = 0; i < pv_box_count(v); ++i)
        if (pv_box_at(v, i)->bg_rgb == 2000) last = (int)i;
    assert_true(last >= 0);
    int anchored = 0;
    for (size_t i = 0; i < pv_count(v); ++i)
        if (pv_at(v, i)->block_id == last && pv_at(v, i)->text != NULL
            && strcmp(pv_at(v, i)->text, "x") == 0) anchored = 1;
    assert_true(anchored);
    pv_free(v);
    hp_document_free(doc);
    free(html);
}

static void test_build_zero_padding_is_not_a_box(void **state) {
    (void)state;
    /* `padding: 0` / `border: 0` (the universal reset) paints nothing and insets
     * nothing: no box may be registered for it (a box per reset element made the
     * painter flush lines at every element). */
    hp_document *doc = parse(
        "<body><div style='padding:0;border:0'>plain</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *r = find_text(v, "plain");
    assert_non_null(r);
    assert_int_equal(r->block_id, -1);
    assert_int_equal((int)pv_box_count(v), 0);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_flow_table_row_is_one_block(void **state) {
    (void)state;
    /* The Hacker News row: rank, a decorated empty leaf (the votearrow icon) inside a
     * link, and a multi-link title. Each cell is its own item of the table's grid in
     * the SAME row, and the icon keeps its box (it is what paints the arrow). */
    hp_document *doc = parse(
        "<body><table><tr>"
        "<td style='padding-right:5px'>1.</td>"
        "<td><a href='v'><div style='background:#cccccc;height:10px;width:10px'></div></a></td>"
        "<td><a href='https://a.com/x'>Title</a> (<a href='https://a.com'>a.com</a>)</td>"
        "</tr></table></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *rank = find_text(v, "1.");
    const pv_run *title = find_text(v, "Title");
    assert_non_null(rank);
    assert_non_null(title);
    size_t from = 0, to = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        if (pv_at(v, i) == rank) from = i;
        if (pv_at(v, i) == title) to = i;
    }
    assert_true(from < to);
    int icon_cols = 0;
    for (size_t i = from; i <= to; ++i) {
        const pv_run *r = pv_at(v, i);
        assert_int_equal(r->cont_id, rank->cont_id);
        assert_int_equal(r->grid_row_start, 0);
        if (r->grid_col_start == 1) {
            ++icon_cols;
            assert_true(r->block_id >= 0);      /* the icon's own box survives */
        }
    }
    assert_int_equal(icon_cols, 1);
    assert_int_equal(rank->grid_col_start, 0);
    assert_int_equal(title->grid_col_start, 2);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_boxdeco_shadow_outline(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='box-shadow:2px 4px 6px #00ff00;"
        "outline:1px dashed #0000ff'>fx</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *fx = find_text(v, "fx");
    assert_non_null(fx);
    assert_true(fx->block_id >= 0);
    const pv_box_def *bx = pv_box_at(v, (size_t)fx->block_id);
    assert_non_null(bx);
    assert_int_equal(bx->bsh_dx, 2);
    assert_int_equal(bx->bsh_dy, 4);
    assert_int_equal(bx->bsh_blur, 6);
    assert_int_equal(bx->bsh_color, 0x00ff00);
    assert_int_equal(bx->outline_w, 1);
    assert_int_equal(bx->outline_style, CSS_BST_DASHED);
    assert_int_equal(bx->outline_color, 0x0000ff);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_boxdeco_visibility_overflow_cursor(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='visibility:hidden;overflow-x:hidden;overflow-y:scroll;"
        "cursor:pointer'>solo</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *solo = find_text(v, "solo");
    assert_non_null(solo);
    assert_true(solo->block_id >= 0);
    const pv_box_def *bx = pv_box_at(v, (size_t)solo->block_id);
    assert_non_null(bx);
    assert_int_equal(bx->visibility, CSS_VIS_HIDDEN);
    assert_int_equal(bx->overflow_x, CSS_OF_HIDDEN);
    assert_int_equal(bx->overflow_y, CSS_OF_SCROLL);
    assert_int_equal(bx->cursor, CSS_CUR_POINTER);
    pv_free(v);
    hp_document_free(doc);
}

/* A block that sets ONLY cursor (no other box property) still registers a box: the
 * trigger for a box-def entry must include visibility/overflow/cursor, not just the
 * older border/padding/position set. Box registration is scoped to block-level tags
 * (like the rest of the box model), so this uses a <div>, not an inline <a>. */
static void test_build_cursor_alone_triggers_box(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div style='cursor:help'>lnk</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *lnk = find_text(v, "lnk");
    assert_non_null(lnk);
    assert_true(lnk->block_id >= 0);
    const pv_box_def *bx = pv_box_at(v, (size_t)lnk->block_id);
    assert_non_null(bx);
    assert_int_equal(bx->cursor, CSS_CUR_HELP);
    pv_free(v);
    hp_document_free(doc);
}

/* 2026-07-10: tab_size / direction / font-variant / list-style-position travel
 * the same inheritance path as the other text extensions (nearest ancestor
 * wins, all set 0 when unset, all gated by caps.css downstream). */
static void test_build_text_ext_2026_07_10_batch(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>"
        "p { tab-size: 4; direction: rtl; font-variant: small-caps;"
        "    list-style-position: inside }"
        "</style>"
        "<p>hi <span>inherits</span></p>"
        "<h3>plain</h3></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *hi = find_text(v, "hi ");
    assert_non_null(hi);
    assert_int_equal(hi->tab_size, 4);
    assert_int_equal(hi->direction, CSS_DIR_RTL);
    assert_int_equal(hi->font_variant, CSS_FV_SMALL_CAPS);
    assert_int_equal(hi->list_style_pos, CSS_LP_INSIDE);
    const pv_run *in = find_text(v, "inherits");
    assert_non_null(in);
    assert_int_equal(in->tab_size, 4);
    assert_int_equal(in->direction, CSS_DIR_RTL);
    assert_int_equal(in->font_variant, CSS_FV_SMALL_CAPS);
    assert_int_equal(in->list_style_pos, CSS_LP_INSIDE);
    const pv_run *pl = find_text(v, "plain");
    assert_non_null(pl);
    assert_int_equal(pl->tab_size, 0);
    assert_int_equal(pl->direction, 0);
    assert_int_equal(pl->font_variant, 0);
    assert_int_equal(pl->list_style_pos, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* 2026-07-10: a block that sets ONLY min-width / min-height / max-height / height /
 * aspect-ratio (no other box property) still registers a box: those new box fields
 * extend the box trigger. Box registration is scoped to block-level tags, so the
 * div is the box-carrying element. */
static void test_build_boxdeco_dims_alone_trigger_box(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body>"
        "<div style='min-width:120px'>A</div>"
        "<div style='min-height:60px'>B</div>"
        "<div style='max-height:200px'>C</div>"
        "<div style='height:80px'>D</div>"
        "<div style='aspect-ratio:16/9'>E</div>"
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *a = find_text(v, "A"); assert_non_null(a);
    const pv_box_def *ba = pv_box_at(v, (size_t)a->block_id);
    assert_non_null(ba);
    assert_int_equal(ba->box_min_w, 120);

    const pv_run *b = find_text(v, "B"); assert_non_null(b);
    const pv_box_def *bb = pv_box_at(v, (size_t)b->block_id);
    assert_non_null(bb);
    assert_int_equal(bb->box_min_h, 60);

    const pv_run *c = find_text(v, "C"); assert_non_null(c);
    const pv_box_def *bc = pv_box_at(v, (size_t)c->block_id);
    assert_non_null(bc);
    assert_int_equal(bc->box_max_h, 200);

    const pv_run *d = find_text(v, "D"); assert_non_null(d);
    const pv_box_def *bd = pv_box_at(v, (size_t)d->block_id);
    assert_non_null(bd);
    assert_int_equal(bd->box_h, 80);

    const pv_run *e = find_text(v, "E"); assert_non_null(e);
    const pv_box_def *be = pv_box_at(v, (size_t)e->block_id);
    assert_non_null(be);
    /* aspect-ratio: 16/9 -> num=16000, den=9000 (x1000). */
    assert_int_equal(be->aspect_num, 16000);
    assert_int_equal(be->aspect_den, 9000);

    pv_free(v);
    hp_document_free(doc);
}

/* text-overflow/word-break inherit like white-space (nearest ancestor wins). */
static void test_build_text_overflow_and_word_break(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>p{word-break:break-all}</style>"
        "<p style='text-overflow:ellipsis;white-space:nowrap'>clip me "
        "<span>inherited</span></p>"
        "<h3>plain</h3></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *r = find_text(v, "clip me ");
    assert_non_null(r);
    assert_int_equal(r->text_overflow, CSS_TO_ELLIPSIS);
    assert_int_equal(r->word_break, CSS_WB_BREAK);
    const pv_run *ih = find_text(v, "inherited");
    assert_non_null(ih);
    assert_int_equal(ih->text_overflow, CSS_TO_ELLIPSIS);
    assert_int_equal(ih->word_break, CSS_WB_BREAK);
    const pv_run *plain = find_text(v, "plain");
    assert_non_null(plain);
    assert_int_equal(plain->text_overflow, 0);
    assert_int_equal(plain->word_break, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* CSS 2.1 11.2: visibility INHERITS, and a descendant can turn itself back on.
 * It used to be read only off an element's own decorated box, so hidden text with
 * no box of its own (a bare <span>, the near-universal screen-reader label) painted
 * in full, and a visibility:visible child of a hidden parent stayed hidden. */
static void test_build_visibility_inherits_and_overrides(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='visibility:hidden'>gone "
        "<span>also gone</span> <span style='visibility:visible'>back on</span></div>"
        "<p>A <span style='visibility:hidden'>inline gone</span> B</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *g = find_text(v, "gone ");
    assert_non_null(g);
    assert_int_equal(g->visibility, CSS_VIS_HIDDEN);
    /* Inherited by a child that says nothing. */
    const pv_run *ag = find_text(v, "also gone");
    assert_non_null(ag);
    assert_int_equal(ag->visibility, CSS_VIS_HIDDEN);
    /* The nearest ancestor wins, so the child turns itself back on. */
    const pv_run *on = find_text(v, "back on");
    assert_non_null(on);
    assert_int_equal(on->visibility, CSS_VIS_VISIBLE);
    /* An inline span with no box of its own is still hidden. */
    const pv_run *ig = find_text(v, "inline gone");
    assert_non_null(ig);
    assert_int_equal(ig->visibility, CSS_VIS_HIDDEN);
    /* Its visible siblings are untouched. */
    const pv_run *a = find_text(v, "A ");
    assert_non_null(a);
    assert_int_equal(a->visibility, 0);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_boxdeco_defaults_no_box(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>plain</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *p = find_text(v, "plain");
    assert_non_null(p);
    assert_int_equal(p->block_id, -1);
    /* No box-carrying block -> the box tree is empty (default render byte-identical). */
    assert_int_equal((int)pv_box_count(v), 0);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_boxdeco_sibling_blocks_distinct_ids(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='border:1px solid #111'>aaa</div>"
        "<div style='border:1px solid #222'>bbb</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *a = find_text(v, "aaa");
    const pv_run *b = find_text(v, "bbb");
    assert_non_null(a);
    assert_non_null(b);
    assert_true(a->block_id >= 0);
    assert_true(b->block_id >= 0);
    assert_int_not_equal(a->block_id, b->block_id);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_boxdeco_shared_id_within_block(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='border:3px solid #abc;padding:5px'>"
        "<span>one</span> <span>two</span></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *one = find_text(v, "one");
    const pv_run *two = find_text(v, "two");
    assert_non_null(one);
    assert_non_null(two);
    assert_true(one->block_id >= 0);
    assert_int_equal(one->block_id, two->block_id);
    const pv_box_def *bx = pv_box_at(v, (size_t)one->block_id);
    assert_non_null(bx);
    assert_int_equal(bx->bord_tw, 3);
    pv_free(v);
    hp_document_free(doc);
}

/* --- box engine (Hito 23b-8 Step D): the box tree (parent_id + box-def list) --- */

/* A child box nests inside its parent box (a run interrupting the parent must not
 * split it): both share the box tree, the child's parent_id points at the outer box,
 * and the outer box is a root (parent_id -1). Decoration lives on the box defs. */
static void test_build_box_tree_nested(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='border:2px solid #1133ff;padding:8px'>"
        "<p>before</p>"
        "<div style='border:1px solid #ff1111'><p>inner</p></div>"
        "<p>after</p>"
        "</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *before = find_text(v, "before");
    const pv_run *inner = find_text(v, "inner");
    const pv_run *after = find_text(v, "after");
    assert_non_null(before);
    assert_non_null(inner);
    assert_non_null(after);
    /* before/after belong to the SAME (outer) box; inner is a different box. */
    assert_true(before->block_id >= 0);
    assert_int_equal(before->block_id, after->block_id);
    assert_int_not_equal(before->block_id, inner->block_id);
    /* the box tree carries both, with the parent link. */
    assert_true(pv_box_count(v) >= 2);
    const pv_box_def *outer = pv_box_at(v, (size_t)before->block_id);
    const pv_box_def *inb = pv_box_at(v, (size_t)inner->block_id);
    assert_non_null(outer);
    assert_non_null(inb);
    assert_int_equal(outer->parent_id, -1);
    assert_int_equal(inb->parent_id, before->block_id);
    assert_int_equal(outer->bord_tw, 2);
    assert_int_equal(inb->bord_tw, 1);
    pv_free(v);
    hp_document_free(doc);
}

/* A text-less wrapper (a card whose only child is a body div with the text) owns no
 * run, yet its box def must still exist and be the body box's parent — Step A's
 * per-run decoration could not represent this. */
static void test_build_box_tree_textless_wrapper(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='border:3px solid #00aa00'>"        /* card: no direct text */
        "<div style='padding:9px'><p>body</p></div>"          /* body: has the text */
        "</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *body = find_text(v, "body");
    assert_non_null(body);
    assert_true(body->block_id >= 0);
    const pv_box_def *bd = pv_box_at(v, (size_t)body->block_id);
    assert_non_null(bd);
    assert_int_equal(bd->pad_t, 9);
    int card_id = bd->parent_id;
    assert_true(card_id >= 0);
    const pv_box_def *card = pv_box_at(v, (size_t)card_id);
    assert_non_null(card);
    assert_int_equal(card->bord_tw, 3);
    assert_int_equal(card->parent_id, -1);
    pv_free(v);
    hp_document_free(doc);
}

/* A box whose ONLY content is out-of-flow (a media frame holding an absolute <video>
 * under an undecorated wrapper) still generates its box: the frame and its aspect-ratio
 * are geometry, not content. The wrapper div used to make the frame look non-empty, so
 * it was never opened and the whole hero carousel of github.com collapsed to nothing. */
static void test_build_frame_with_only_oof_content_keeps_box(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div class=\"frame\"><div class=\"v\"><div><video class=\"vid\"></video></div></div></div>"
        "<p>after</p></body>");
    static const char CSS[] =
        ".frame{border:1px solid #888;padding:12px}"
        ".v{aspect-ratio:1206/684;position:relative}"
        ".vid{position:absolute;top:0;left:0;width:100%;height:100%}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    int found = 0;
    for (size_t i = 0; i < pv_box_count(v); ++i) {
        const pv_box_def *d = pv_box_at(v, i);
        if (d != NULL && d->bord_tw == 1 && d->pad_t == 12) found = 1;
    }
    assert_int_equal(found, 1);
    pv_free(v);
    hp_document_free(doc);
}

/* A <video> with no source has nothing to play but still has its CSS box: the dark
 * `background-color` frame github.com paints before its player loads. It used to emit
 * nothing at all, so the frame vanished. */
static void test_build_sourceless_video_keeps_its_box(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class=\"f\"><video class=\"vid\"></video></div><p>after</p></body>");
    static const char CSS[] =
        ".f{position:relative;height:100px}"
        ".vid{position:absolute;top:0;left:0;width:100%;height:100%;background-color:#151a22;border-radius:12px}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    int found = 0;
    for (size_t i = 0; i < pv_box_count(v); ++i) {
        const pv_box_def *d = pv_box_at(v, i);
        if (d != NULL && d->bg_rgb == 0x151a22 && d->border_radius == 12) found = 1;
    }
    assert_int_equal(found, 1);
    pv_free(v);
    hp_document_free(doc);
}

/* A child's `height:100%` inside an auto-height aspect-ratio box has no definite
 * height in the style pass (it follows the width), so the percentage must reach
 * the layout instead of collapsing the child to 0 (CSS Sizing 4 5.1). */
static void test_build_pct_height_under_aspect_parent_reaches_layout(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class=\"f\"><div class=\"c\">x</div></div></body>");
    static const char CSS[] =
        ".f{aspect-ratio:3/2;background:#222}"
        ".c{height:100%;background:#468}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    int found = 0;
    for (size_t i = 0; i < pv_box_count(v); ++i) {
        const pv_box_def *d = pv_box_at(v, i);
        if (d != NULL && d->bg_rgb == 0x446688 && d->box_h_pct == 1000) found = 1;
    }
    assert_int_equal(found, 1);
    pv_free(v);
    hp_document_free(doc);
}

/* `height:%` against a block whose height is auto but DEFINITE (spec/box_style.md 4z):
 * a stretched item of a single-line flex row and an absolute box between two insets. */
static void test_build_pct_height_under_definite_auto_parent(void **state) {
    (void)state;
    static const struct { const char *css; int h; } t[] = {
        { ".a{display:flex;height:40px}", 20 },
        { ".a{display:flex;height:40px;box-sizing:border-box;padding:4px 0;border:1px solid #111}", 15 },
        { ".a{display:flex;height:40px}.b{margin:5px 0;padding:5px 0}", 10 },
        { ".a{display:flex;height:40px;align-items:center}", 0 },
        { ".a{display:flex;height:40px;align-items:center}.b{align-self:stretch}", 20 },
        { ".a{display:flex;height:40px}.b{margin-top:auto}", 0 },
        { ".a{display:flex;height:40px;flex-wrap:wrap}", 0 },
        { ".a{display:flex;height:40px;flex-direction:column}", 0 },
        { ".a{height:40px}", 0 },
        { ".a{height:40px}.b{display:contents}", 20 },
        { ".a{position:relative;height:40px}.b{position:absolute;top:0;bottom:10px}", 15 },
        { ".a{position:relative;height:40px}.b{position:absolute;top:0}", 0 },
        /* a share of a width only the layout knows is in the padding box: left to it */
        { ".a{position:relative;height:0;padding-top:50%}.b{position:absolute;top:0;height:100%}", 0 },
    };
    for (size_t k = 0; k < sizeof t / sizeof t[0]; ++k) {
        hp_document *doc = parse("<body><div class=a><div class=b><div class=c>x</div></div></div></body>");
        char css[256];
        int n = snprintf(css, sizeof css, "%s.c{height:50%%;background:#468}", t[k].css);
        assert_true(n > 0 && (size_t)n < sizeof css);
        pv_view *v = NULL;
        assert_int_equal(pv_build_styled(doc, 0, 0, 0, css, (size_t)n, 0, &v), PV_OK);
        int h = -1;
        for (size_t i = 0; i < pv_box_count(v); ++i) {
            const pv_box_def *d = pv_box_at(v, i);
            if (d != NULL && d->bg_rgb == 0x446688) h = (d->box_h > 0) ? d->box_h : 0;
        }
        if (h != t[k].h) print_message("case %zu: %s\n", k, t[k].css);
        assert_int_equal(h, t[k].h);
        pv_free(v);
        hp_document_free(doc);
    }
}

/* A page with no author box has an empty box tree (default render byte-identical). */
static void test_build_box_tree_empty_no_box(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>plain</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_int_equal((int)pv_box_count(v), 0);
    assert_null(pv_box_at(v, 0));
    pv_free(v);
    hp_document_free(doc);
}

/* Finds the first PV_INPUT run whose name equals `name`; NULL if none. */
static const pv_run *find_input(const pv_view *v, const char *name) {
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_INPUT && r->name != NULL && strcmp(r->name, name) == 0) return r;
    }
    return NULL;
}

/* --- form / input extraction --- */

static void test_build_search_form_get(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><form action=\"/search\" method=\"get\">"
        "<input type=\"search\" name=\"q\" placeholder=\"Search...\">"
        "<input type=\"submit\" value=\"Go\">"
        "</form></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *q = find_input(v, "q");
    assert_non_null(q);
    assert_int_equal(q->input_type, PV_IN_TEXT);
    assert_string_equal(q->text, "Search...");      /* placeholder is the display text */
    assert_string_equal(q->href, "/search");          /* form action carried on href */
    assert_int_equal(q->form_method, PV_METHOD_GET);
    assert_true(q->form_id >= 0);

    /* The submit button shares the same form group and carries its label. */
    int found_submit = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_INPUT && r->input_type == PV_IN_SUBMIT) {
            assert_string_equal(r->text, "Go");
            assert_int_equal(r->form_id, q->form_id);
            found_submit = 1;
        }
    }
    assert_true(found_submit);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_form_post_and_hidden(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<form action=\"https://site.example/login\" method=\"POST\">"
        "<input type=\"text\" name=\"user\" value=\"bob\">"
        "<input type=\"hidden\" name=\"csrf\" value=\"tok123\">"
        "<button>Log in</button>"
        "</form>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *user = find_input(v, "user");
    assert_non_null(user);
    assert_int_equal(user->form_method, PV_METHOD_POST);
    assert_string_equal(user->value, "bob");
    assert_string_equal(user->href, "https://site.example/login");

    const pv_run *csrf = find_input(v, "csrf");
    assert_non_null(csrf);
    assert_int_equal(csrf->input_type, PV_IN_HIDDEN);
    assert_string_equal(csrf->value, "tok123");

    /* A <button> with no type defaults to submit: its text is CONTENT and an
     * invisible PV_IN_SUBMIT_BOX proxy carries the form (spec/page_view.md). */
    assert_non_null(find_text(v, "Log in"));
    int found = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_INPUT && r->input_type == PV_IN_SUBMIT_BOX
            && r->form_id == user->form_id) found = 1;
    }
    assert_true(found);
    pv_free(v);
    hp_document_free(doc);
}

/* A hidden control generates no box (HTML 15.5.x: input[type=hidden] is display:none):
 * its run exists only for submission, so it must not swallow the block break the next
 * visible content needs -- a second <form> opening with a hidden field put its button on
 * the previous form's line. */
static void test_hidden_input_keeps_block_break(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<form><p>Group</p><button>Save</button></form>"
        "<form><input type=\"hidden\" name=\"reset\" value=\"1\"><button>Restore</button></form>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *h = find_input(v, "reset");
    assert_non_null(h);
    assert_int_equal(h->block_break, 0);
    int seen_hidden = 0, restore_break = -1;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r == h) seen_hidden = 1;
        if (seen_hidden && r->kind == PV_TEXT && r->text != NULL && strstr(r->text, "Restore") != NULL) {
            restore_break = r->block_break;
            break;
        }
    }
    assert_int_equal(restore_break, 1);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_textarea_value(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<form><textarea name=\"msg\">hello world</textarea></form>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *msg = find_input(v, "msg");
    assert_non_null(msg);
    assert_int_equal(msg->input_type, PV_IN_TEXTAREA);
    assert_string_equal(msg->value, "hello world");
    /* The textarea content must NOT also appear as a plain text run. */
    assert_null(find_text(v, "hello world"));
    pv_free(v);
    hp_document_free(doc);
}


/* --- <button> is a box with content (spec/page_view.md, tanda 40) --- */

static size_t count_inputs(const pv_view *v, int type) {
    size_t n = 0;
    for (size_t i = 0; i < pv_count(v); ++i)
        if (pv_at(v, i)->kind == PV_INPUT && (type < 0 || pv_at(v, i)->input_type == type)) ++n;
    return n;
}

static void test_button_icon_invents_no_label(void **state) {
    (void)state;
    hp_document *doc = parse("<body><button><svg width='16' height='16'>"
                             "<rect width='16' height='16'/></svg></button></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_null(find_text(v, "Button"));
    assert_null(find_text(v, "Submit"));
    int svg = 0;
    for (size_t i = 0; i < pv_count(v); ++i) if (pv_at(v, i)->kind == PV_SVG) svg = 1;
    assert_true(svg);
    pv_free(v);
    hp_document_free(doc);
}

/* HTML 4.10.5.1.18-21: the value attribute IS the label even when empty; only an
 * absent attribute gets the default (Submit/Reset; a plain button has none). */
static const char *input_label_of(const pv_view *v, size_t nth) {
    size_t k = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_INPUT && (r->input_type == PV_IN_SUBMIT || r->input_type == PV_IN_BUTTON)) {
            if (k == nth) return r->text != NULL ? r->text : "";
            ++k;
        }
    }
    return NULL;
}

static void test_input_button_label_from_value_attribute(void **state) {
    (void)state;
    hp_document *doc = parse("<form action='/s'>"
                             "<input type=submit value=''>"
                             "<input type=submit>"
                             "<input type=reset>"
                             "<input type=button>"
                             "<input type=button value=Go>"
                             "</form>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_string_equal(input_label_of(v, 0), "");
    assert_string_equal(input_label_of(v, 1), "Submit");
    assert_string_equal(input_label_of(v, 2), "Reset");
    assert_string_equal(input_label_of(v, 3), "");
    assert_string_equal(input_label_of(v, 4), "Go");
    pv_free(v);
    hp_document_free(doc);
}

/* The nearest element settles weight and style: an inherited `font-weight:400` never
 * unbolds the <b> or the heading inside it, and the author still can. */
static void test_tag_emphasis_beats_inherited_weight(void **state) {
    (void)state;
    static const char CSS[] = "body{font-weight:400;font-style:normal}.n{font-weight:400}";
    hp_document *doc = parse("<p>pp <b>bb</b> <em>ee</em> <b class=n>nn</b></p><h2>hh</h2>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_false(find_sub(v, "pp")->bold);
    assert_true(find_text(v, "bb")->bold);
    assert_true(find_text(v, "ee")->italic);
    assert_false(find_text(v, "nn")->bold);
    assert_true(find_text(v, "hh")->bold);
    pv_free(v);
    hp_document_free(doc);
}

/* A lazy loader's <img> has no src until it is seen: a percentage width is a declared box, so it
 * must be laid out (and observable) like a px one. */
static void test_srcless_image_keeps_percent_box(void **state) {
    (void)state;
    static const char CSS[] = ".i{width:100%;min-height:1px}";
    hp_document *doc = parse("<div><img class=i alt=''></div><div><img alt=''></div>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    size_t imgs = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind != PV_IMAGE) continue;
        imgs++;
        assert_int_equal(r->box_w_pct, 1000);
        assert_true(r->own_box_id >= 0);
        assert_int_equal(pv_box_at(v, (size_t)r->own_box_id)->box_min_h, 1);
    }
    assert_int_equal(imgs, 1);
    pv_free(v);
    hp_document_free(doc);
}

/* CSS Text Decoration 3 2: decorations are not propagated to floating and absolutely
 * positioned descendants, nor to the contents of atomic inline-level ones. */
static void test_decoration_stops_at_atoms(void **state) {
    (void)state;
    static const char CSS[] =
        ".ib{display:inline-block}.if{display:inline-flex}.ab{position:absolute}"
        ".fl{float:right}.x{display:flex}.no{display:inline-block;text-decoration:none}";
    hp_document *doc = parse(
        "<div><a href='/a'>link <span class=ib>ib</span> <span class=if>if</span>"
        "<span class=ab>ab</span><span class=fl>fl</span> <b>in</b></a></div>"
        "<div><u>und <span class=ib>ub</span></u></div>"
        "<a class=x href='/b'><span class=ib>item</span></a>"
        "<div><a class=ib href='/c'>own</a> <a class=no href='/d'>none</a></div>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    static const char *const CLEAR[] = { "ib", "if", "ab", "fl", "ub", "none" };
    for (size_t i = 0; i < sizeof CLEAR / sizeof CLEAR[0]; ++i)
        assert_int_equal(find_text(v, CLEAR[i])->text_decoration, 0);
    static const char *const KEPT[] = { "in", "item", "own" };
    for (size_t i = 0; i < sizeof KEPT / sizeof KEPT[0]; ++i)
        assert_int_not_equal(find_text(v, KEPT[i])->text_decoration, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* CSS Overflow 3 3.3: the overflow of <body> is the viewport's, unless <html> has its own. */
static void test_body_overflow_goes_to_viewport(void **state) {
    (void)state;
    static const struct { const char *css; int clips; } CASES[] = {
        {"body{overflow-y:scroll;background:#eee}", 0},
        {"body{overflow:hidden;background:#eee}", 0},
        {"html{overflow:hidden}body{overflow:hidden;background:#eee}", 1},
    };
    for (size_t k = 0; k < sizeof CASES / sizeof CASES[0]; ++k) {
        hp_document *doc = parse("<p>pp</p>");
        pv_view *v = NULL;
        assert_int_equal(pv_build_styled(doc, 0, 0, 0, CASES[k].css, strlen(CASES[k].css), 0, &v),
                         PV_OK);
        int clips = 0;
        assert_true(pv_box_count(v) > 0);
        for (size_t i = 0; i < pv_box_count(v); ++i)
            clips |= pv_box_at(v, i)->overflow_x > CSS_OF_VISIBLE || pv_box_at(v, i)->overflow_y > CSS_OF_VISIBLE;
        assert_int_equal(clips, CASES[k].clips);
        pv_free(v);
        hp_document_free(doc);
    }
}

/* A control starts from the UA control font, not the page's, and takes the author's. */
static void test_control_text_style(void **state) {
    (void)state;
    static const char CSS[] =
        "body{font:bold 30px serif;color:#070}"
        ".a{font:24px monospace;color:#00f;text-align:center;border:1px solid red;height:40px}"
        ".i{font:inherit;color:inherit}";
    hp_document *doc = parse(
        "<input placeholder=plain><input class=a placeholder=auth><input class=i placeholder=inh>"
        "<button>face</button><button style='border:1px solid red'>flat</button>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *p = find_text(v, "plain"), *a = find_text(v, "auth"), *i = find_text(v, "inh");
    assert_non_null(p); assert_non_null(a); assert_non_null(i);
    assert_int_equal(p->font_scale, 8333);
    assert_false(p->bold);
    assert_int_equal(p->fg_rgb, 0);
    assert_int_equal(a->font_scale, 150 * CSS_FONT_PCT);
    assert_int_equal(a->font_family, CSS_FF_MONO);
    assert_int_equal(a->fg_rgb, 0x0000ff);
    assert_int_equal(a->text_align, CSS_ALIGN_CENTER);
    assert_true(a->block_id >= 0);
    assert_int_equal(pv_box_at(v, (size_t)a->block_id)->vcenter, 1);
    assert_int_equal(i->fg_rgb, 0x007700);
    assert_true(i->bold);
    /* Rounded corners belong to the native face only. */
    const pv_box_def *face = pv_box_at(v, (size_t)find_text(v, "face")->block_id);
    const pv_box_def *flat = pv_box_at(v, (size_t)find_text(v, "flat")->block_id);
    assert_int_equal(face->border_radius, 4);
    assert_int_equal(face->border_radius_br, 4);
    assert_true(flat->border_radius <= 0);
    pv_free(v);
    hp_document_free(doc);
}

static void test_button_content_flows(void **state) {
    (void)state;
    hp_document *doc = parse("<body><button type='button'>Go <b>now</b></button></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_non_null(find_sub(v, "Go"));
    const pv_run *now = find_text(v, "now");
    assert_non_null(now);
    assert_true(now->bold);
    assert_int_equal(count_inputs(v, -1), 0);   /* type=button: no proxy */
    pv_free(v);
    hp_document_free(doc);
}

static void test_button_submit_proxy(void **state) {
    (void)state;
    hp_document *doc = parse("<body><form action='https://s.example/x'>"
                             "<button name='a' value='1'>Send</button></form></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_int_equal(count_inputs(v, -1), 1);
    const pv_run *p = find_input(v, "a");
    assert_non_null(p);
    assert_int_equal(p->input_type, PV_IN_SUBMIT_BOX);
    assert_string_equal(p->value, "1");
    assert_string_equal(p->href, "https://s.example/x");
    assert_true(p->form_id >= 0);
    const pv_run *t = find_text(v, "Send");
    assert_non_null(t);
    /* The proxy names the button's element, and the content sits in its box. */
    assert_true(p->node_id != DOM_NODE_NONE);
    assert_true(t->block_id >= 0);
    const pv_box_def *bd = pv_box_at(v, (size_t)t->block_id);
    assert_non_null(bd);
    assert_int_equal(bd->node_id, p->node_id);
    pv_free(v);
    hp_document_free(doc);
}

static void test_button_ua_face_loses_to_author(void **state) {
    (void)state;
    hp_document *doc = parse("<body><button type='button'>A</button>"
                             "<button type='button' class='r'>B</button></body>");
    static const char CSS[] = ".r{background:#ff0000;border:0}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *a = find_text(v, "A");
    const pv_run *b = find_text(v, "B");
    assert_non_null(a);
    assert_non_null(b);
    assert_true(a->block_id >= 0 && b->block_id >= 0);
    assert_int_equal(pv_box_at(v, (size_t)a->block_id)->bg_rgb, 0xe9e9ed);
    assert_int_equal(pv_box_at(v, (size_t)b->block_id)->bg_rgb, 0xff0000);
    pv_free(v);
    hp_document_free(doc);
}


/* HTML Rendering 15.3.4 phrasing-content faces through the same UA layer as the
 * button: <u>/<ins> underline, <s>/<strike>/<del> strike through, <mark> paints
 * its background -- each one still overridable by any author rule. */
static void test_phrasing_ua_faces(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>a <u>U</u> <ins>I</ins> <s>S</s> <del>D</del> "
                             "<mark>M</mark> <u class='n'>N</u></p></body>");
    static const char CSS[] = ".n{text-decoration:none}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_int_equal(find_text(v, "U")->text_decoration, CSS_DECO_UNDERLINE);
    assert_int_equal(find_text(v, "I")->text_decoration, CSS_DECO_UNDERLINE);
    assert_int_equal(find_text(v, "S")->text_decoration, CSS_DECO_LINE_THROUGH);
    assert_int_equal(find_text(v, "D")->text_decoration, CSS_DECO_LINE_THROUGH);
    assert_int_equal(find_text(v, "M")->bg_rgb, 0xffff00);
    assert_true(find_text(v, "N")->text_decoration <= 0);
    pv_free(v);
    hp_document_free(doc);
}

/* A <br> that begins a line (after a block, after another <br>, or as the
 * block's first content) leaves an EMPTY line box of its own (CSS 2.1 9.4.2,
 * HTML Rendering 15.3.6); one that ends a line with content does not. */
static int count_empty_lines(const pv_view *v) {
    int n = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_TEXT && r->text != NULL && r->text[0] == '\0') {
            assert_int_equal(r->block_break, 1);
            ++n;
        }
    }
    return n;
}

static void test_br_opening_line_is_empty_line(void **state) {
    (void)state;
    static const struct { const char *html; int lines; } CASES[] = {
        { "<body><div>a<br><br>b</div></body>", 1 },
        { "<body><div><div>blk</div><br>c</div></body>", 1 },
        { "<body><div><div>blk</div>\n<br>\n</div></body>", 1 },
        { "<body><div><br></div><p>end</p></body>", 1 },
        { "<body><div>x<br></div><p>end</p></body>", 0 },
        { "<body><div>x<br>y</div></body>", 0 },
        { "<body><p>a <br style=\"display:block\"> b</p></body>", 0 },
        { "<body><p>a <br style=\"display:none\"><br style=\"display:none\"> b</p></body>", 0 },
    };
    for (size_t k = 0; k < sizeof CASES / sizeof CASES[0]; ++k) {
        hp_document *doc = parse(CASES[k].html);
        pv_view *v = NULL;
        assert_int_equal(pv_build_styled(doc, 0, 0, 0, "", 0, 0, &v), PV_OK);
        assert_int_equal(count_empty_lines(v), CASES[k].lines);
        pv_free(v);
        hp_document_free(doc);
    }
    hp_document *doc = parse("<body><div>a<br><br>b</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, "", 0, 0, &v), PV_OK);
    assert_int_equal(find_text(v, "b")->block_break, 1);
    pv_free(v);
    hp_document_free(doc);
}

/* The run after a <br> continues the SAME block: PV_BR_CONT, so the painter
 * opens a line without collapsing the block's margins again. A run that starts
 * a new block never carries it. */
static void test_br_continuation_flag(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>a<br>b</p><p>c</p><div><div>d</div><br>e</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, "", 0, 0, &v), PV_OK);
    assert_int_equal(find_text(v, "a")->br_line, 0);
    assert_int_equal(find_text(v, "b")->br_line, PV_BR_CONT);
    assert_int_equal(find_text(v, "b")->block_break, 1);
    assert_int_equal(find_text(v, "c")->br_line, 0);
    assert_int_equal(find_text(v, "e")->br_line, PV_BR_CONT);
    int empty = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text != NULL && r->text[0] == '\0') {
            assert_int_equal(r->br_line, PV_BR_EMPTY);   /* opened by the block change */
            ++empty;
        }
    }
    assert_int_equal(empty, 1);
    pv_free(v);
    hp_document_free(doc);
}

/* Every run names its BLOCK element (pv_run.block_node) and every container
 * its element (pv_cont_def.node_id): a run inside a block inside a flex item is
 * not the container's block, a run of the container's own block is. */
static void test_block_node_identity(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='f'><div><p>a</p></div></div>"
                             "<p class='g'>b</p></body>");
    static const char CSS[] = ".f{display:flex}.g{display:flex}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *a = find_text(v, "a");
    const pv_run *b = find_text(v, "b");
    assert_non_null(a);
    assert_non_null(b);
    assert_int_not_equal(a->block_node, DOM_NODE_NONE);
    assert_int_not_equal(b->block_node, DOM_NODE_NONE);
    assert_int_not_equal(a->block_node, b->block_node);
    const pv_cont_def *fa = pv_cont_at(v, (size_t)a->cont_id);
    const pv_cont_def *fb = pv_cont_at(v, (size_t)b->cont_id);
    assert_non_null(fa);
    assert_non_null(fb);
    assert_int_not_equal(fa->node_id, a->block_node);   /* a's block is the <p> */
    assert_int_equal(fb->node_id, b->block_node);       /* b's block IS the container */
    pv_free(v);
    hp_document_free(doc);
}

/* The blocks inside ONE float keep their breaks: a floated column of
 * paragraphs is paragraphs, not one line (Firefox: aaa/bbb/ccc stacked). */
static void test_float_inner_blocks_keep_breaks(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='f'><p>aaa</p><p>bbb</p><div>ccc</div></div></body>");
    static const char CSS[] = ".f{float:left;width:300px}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_int_equal(find_text(v, "aaa")->block_break, 1);
    assert_int_equal(find_text(v, "bbb")->block_break, 1);
    assert_int_equal(find_text(v, "ccc")->block_break, 1);
    assert_true(find_text(v, "bbb")->float_id >= 0);
    pv_free(v);
    hp_document_free(doc);
}

/* The `hidden` attribute is display:none in the UA sheet (HTML Rendering
 * 15.3.1) -- structure, so it holds with author CSS off -- and an author
 * `display` on the element overrides it like any UA rule. */
static void test_hidden_attribute_is_display_none(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>a</p><p hidden>secret</p><div hidden><p>also</p></div>"
                             "<p hidden class='s'>shown</p><img hidden src='x.png' alt='px'></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_non_null(find_text(v, "a"));
    assert_null(find_text(v, "secret"));
    assert_null(find_text(v, "also"));
    assert_null(find_text(v, "shown"));
    for (size_t i = 0; i < pv_count(v); ++i) assert_int_not_equal(pv_at(v, i)->kind, PV_IMAGE);
    pv_free(v);
    static const char CSS[] = ".s{display:block}";
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_null(find_text(v, "secret"));
    assert_non_null(find_text(v, "shown"));
    pv_free(v);
    hp_document_free(doc);
}

/* --- grid line placement (spec/grid_areas.md section 6) --- */

/* A plain item: its sides resolve against THIS container's 12 tracks. */
static void test_grid_line_placement_plain_item(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='g'><div class='w'>W</div>"
                             "<div class='a'>A</div></div></body>");
    static const char CSS[] =
        ".g{display:grid;grid-template-columns:repeat(12,minmax(0,1fr))}"
        ".w{grid-column:1/-1}.a{grid-column:auto/span 6}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *w = find_text(v, "W");
    const pv_run *a = find_text(v, "A");
    assert_non_null(w);
    assert_non_null(a);
    assert_int_equal(w->grid_col_start, 0);
    assert_int_equal(w->grid_span, 12);
    assert_int_equal(a->grid_col_start, -1);
    assert_int_equal(a->grid_span, 6);
    pv_free(v);
    hp_document_free(doc);
}

/* Named lines: the item's sides are resolved in the worker, so only numbers leave it. */
static void test_grid_line_names_reach_the_run(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='g'><p class='a'>A</p><p class='b'>B</p><p class='c'>C</p>"
                             "<div class='d'><b>D</b></div></div></body>");
    static const char CSS[] =
        ".g{display:grid;grid-template-columns:[full-start] 1rem [body-start] minmax(0,48rem) [body-end] 1fr [full-end];"
        "grid-template-rows:[top] auto [mid] auto [end]}"
        ".a{grid-column:body}.b{grid-column:full;grid-row:mid}.c{grid-area:body}"
        ".d{display:flex;grid-column:body-start / full-end}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *a = find_text(v, "A"), *b = find_text(v, "B"), *c = find_text(v, "C"), *d = find_text(v, "D");
    assert_true(a != NULL && b != NULL && c != NULL && d != NULL);
    assert_int_equal(a->grid_col_start, 1); assert_true(a->grid_span <= 1);
    assert_int_equal(b->grid_col_start, 0); assert_int_equal(b->grid_span, 3);
    assert_int_equal(b->grid_row_start, 1);
    assert_int_equal(c->grid_col_start, 1);
    const pv_cont_def *cd = pv_cont_at(v, (size_t)d->cont_id);
    assert_non_null(cd);
    assert_int_equal(cd->item_col_start, 1);
    assert_int_equal(cd->item_col_span, 2);
    pv_free(v);
    hp_document_free(doc);
}

/* An item that is ITSELF a container (Primer's grid column holding a grid): its
 * placement in the PARENT rides the nested container's descriptor, like its flex
 * props do -- runs inside it carry the inner level's values. Measured on github.com:
 * every such card fell into one 1/12 track. */
static void test_grid_line_placement_nested_container_item(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='g'>"
                             "<div class='c'><p>A</p></div>"
                             "<div class='d'><p>B</p></div></div></body>");
    static const char CSS[] =
        ".g{display:grid;grid-template-columns:repeat(12,minmax(0,1fr))}"
        ".c{display:grid;grid-column:auto/span 6}"
        ".d{display:flex;grid-column:2 / 4;grid-row:3}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *a = find_text(v, "A");
    const pv_run *b = find_text(v, "B");
    assert_non_null(a);
    assert_non_null(b);
    const pv_cont_def *ca = pv_cont_at(v, (size_t)a->cont_id);
    const pv_cont_def *cb = pv_cont_at(v, (size_t)b->cont_id);
    assert_non_null(ca);
    assert_non_null(cb);
    assert_true(ca->parent_id >= 0);
    assert_int_equal(ca->item_col_start, -1);
    assert_int_equal(ca->item_col_span, 6);
    assert_int_equal(cb->item_col_start, 1);
    assert_int_equal(cb->item_col_span, 2);
    assert_int_equal(cb->item_row_start, 2);
    pv_free(v);
    hp_document_free(doc);
}

/* A data table inside a grid item is an item OF that grid: its synthesised container
 * must link to the enclosing container, or the outer grid splits its band at every
 * table and the sibling column lands under the last band (animate.style's sidebar). */
static void test_table_container_links_to_enclosing_grid(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='g'><div class='c'><p>Before</p>"
                             "<table><tr><td>X</td><td>Y</td></tr></table>"
                             "<p>After</p></div><aside>Side</aside></div></body>");
    static const char CSS[] =
        ".g{display:grid;grid-template-columns:70% 30%}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *x = find_text(v, "X");
    const pv_run *before = find_text(v, "Before");
    assert_non_null(x);
    assert_non_null(before);
    assert_true(x->cont_id != before->cont_id);
    const pv_cont_def *tbl = pv_cont_at(v, (size_t)x->cont_id);
    assert_non_null(tbl);
    assert_int_equal(tbl->parent_id, before->cont_id);
    assert_true(tbl->parent_item >= 0);
    pv_free(v);
    hp_document_free(doc);
}

/* `table{display:block}` (every markdown stylesheet: `pre,table{display:block;
 * max-width:100%;overflow-x:auto}`) makes the TABLE element a block, but its rows and
 * cells still form an anonymous table (CSS 2.1 17.2.1). The cells must keep their
 * synthesised grid, and that grid must still be an item of the enclosing container. */
static void test_block_table_keeps_grid_and_links_to_container(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='g'><div class='c'><p>Before</p>"
                             "<table><tr><td>X</td><td>Y</td></tr></table></div>"
                             "<aside>Side</aside></div></body>");
    static const char CSS[] =
        ".g{display:grid;grid-template-columns:70% 30%}"
        "table{display:block;max-width:100%;overflow-x:auto}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *x = find_text(v, "X");
    const pv_run *y = find_text(v, "Y");
    const pv_run *before = find_text(v, "Before");
    assert_non_null(x);
    assert_non_null(y);
    assert_non_null(before);
    assert_true(x->cont_id >= 0);
    assert_int_equal(x->cont_id, y->cont_id);
    assert_true(x->cont_id != before->cont_id);
    const pv_cont_def *tbl = pv_cont_at(v, (size_t)x->cont_id);
    assert_non_null(tbl);
    assert_int_equal(tbl->cols, 2);
    assert_int_equal(tbl->parent_id, before->cont_id);
    pv_free(v);
    hp_document_free(doc);
}

/* `min-width:0` is a DECLARED minimum (Flexbox 4.5: it switches off the automatic
 * minimum), not the "unset" 0 of box_min_w. Hugo Stack's `main.main{min-width:0}`
 * is what lets the post column shrink beside the sidebar. */
static void test_box_min_width_zero_is_declared(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='m'>M</div><div class='n'>N</div></body>");
    static const char CSS[] = ".m{min-width:0;padding:1px}.n{padding:1px}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *m = find_text(v, "M");
    const pv_run *n = find_text(v, "N");
    assert_non_null(m);
    assert_non_null(n);
    assert_true(m->block_id >= 0 && n->block_id >= 0);
    assert_int_equal(pv_box_at(v, (size_t)m->block_id)->box_min_w_set, 1);
    assert_int_equal(pv_box_at(v, (size_t)n->block_id)->box_min_w_set, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* A flex/grid item is BLOCKIFIED (CSS Display 3 2.7): `li{display:inline}` inside a
 * `display:flex` nav still gets a box, and its horizontal margin lives there.
 * Measured on justpaste.it's Bootstrap footer: "AccountTermsPrivacy" ran together. */
static void test_flex_item_inline_is_blockified(void **state) {
    (void)state;
    hp_document *doc = parse("<body><ul class='n'><li>Account</li><li>Terms</li></ul>"
                             "<p><span class='s'>Inline</span></p></body>");
    static const char CSS[] = ".n{display:flex}.n li{display:inline;margin-right:10px}"
                              ".s{margin-right:10px}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *a = find_text(v, "Account");
    assert_non_null(a);
    assert_true(a->block_id >= 0);
    const pv_box_def *d = pv_box_at(v, (size_t)a->block_id);
    assert_non_null(d);
    assert_int_equal(d->box_r, 10);
    assert_true(d->display != CSS_DISP_INLINE_BOX);   /* the item is a block-level box */
    /* a plain inline that is NOT an item carries its margin on an INLINE-level box:
     * it flows in its line (no break around it) and the text clears the margin */
    const pv_run *in = find_text(v, "Inline");
    assert_non_null(in);
    const pv_box_def *di = (in->block_id >= 0) ? pv_box_at(v, (size_t)in->block_id) : NULL;
    assert_non_null(di);
    assert_int_equal(di->display, CSS_DISP_INLINE_BOX);
    assert_int_equal(di->box_r, 10);
    pv_free(v);
    hp_document_free(doc);
}

/* --- ::before / ::after generated BOXES (spec/page_view.md "Cajas generadas") --- */

static const pv_box_def *box_of_run_with_bg(const pv_view *v, int bg) {
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->block_id < 0) continue;
        const pv_box_def *d = pv_box_at(v, (size_t)r->block_id);
        if (d != NULL && d->bg_rgb == bg) return d;
    }
    return NULL;
}


/* A percentage padding is padding: `padding-top:56.25%` is the aspect-ratio box of
 * every video/thumbnail grid on the web, and only its px half used to count, so the
 * box never existed and the tile collapsed to nothing. */

/* `a{color:inherit}` takes the parent's colour, and with none set, the initial
 * black -- never the UA link blue (Tailwind preflight, every reset). */
static void test_link_color_inherit(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>x <a href='/a'>plain</a></p>"
                             "<div class='r'><a href='/b'>red</a></div></body>");
    static const char CSS[] = "a{color:inherit}.r{color:#ff0000}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_int_equal(find_text(v, "plain")->fg_rgb, 0x000000);
    assert_int_equal(find_text(v, "red")->fg_rgb, 0xff0000);
    pv_free(v);
    hp_document_free(doc);
}


static void test_pct_padding_generates_box(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='ph'></div><p>x</p></body>");
    static const char CSS[] = ".ph{padding-top:20%;background:#cccccc}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_box_def *d = box_of_run_with_bg(v, 0xcccccc);
    assert_non_null(d);
    assert_int_equal(d->pad_t_pct, 200);
    pv_free(v);
    hp_document_free(doc);
}

/* Given boolean `checked` attributes (no value), then a checkbox/radio carries checked=1 and
 * an unmarked one 0: lxb_dom_element_get_attribute returns NULL for a valueless attribute, so
 * presence has to be asked with has_attribute. */
static void test_checked_boolean_attribute_is_detected(void **state) {
    (void)state;
    hp_document *doc = parse("<body><form><input type='checkbox' name='a' checked>"
                             "<input type='checkbox' name='b'>"
                             "<input type='radio' name='r' value='x' checked=''>"
                             "<input type='checkbox' name='c' CHECKED></form></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, NULL, 0, 0, &v), PV_OK);
    int seen = 0, vals[4] = { -9, -9, -9, -9 };
    for (size_t i = 0; i < pv_count(v) && seen < 4; ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_INPUT) vals[seen++] = r->checked;
    }
    assert_int_equal(seen, 4);
    assert_int_equal(vals[0], 1);
    assert_int_equal(vals[1], 0);
    assert_int_equal(vals[2], 1);
    assert_int_equal(vals[3], 1);
    pv_free(v);
    hp_document_free(doc);
}

/* Finds the first run whose text is exactly `text`, or NULL. */
static const pv_run *run_with_text(const pv_view *v, const char *text) {
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text != NULL && strcmp(r->text, text) == 0) return r;
    }
    return NULL;
}

/* Given numbered headings built with counter-reset / counter-increment and a ::before that
 * prints counter(), when the view is built, then each generated run carries its section
 * number, the display:none sibling does not count, and the marker never reaches the text. */
static void test_counters_number_sections_in_document_order(void **state) {
    (void)state;
    hp_document *doc = parse("<body><h2>A</h2><div class='x'>z</div><h2>B</h2><h2>C</h2></body>");
    static const char CSS[] = "body{counter-reset:s}h2{counter-increment:s}"
        ".x{display:none;counter-increment:s}h2::before{content:counter(s) \". \"}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_non_null(run_with_text(v, "1. "));
    assert_non_null(run_with_text(v, "2. "));
    assert_non_null(run_with_text(v, "3. "));
    assert_null(run_with_text(v, "4. "));
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        assert_true(r->text == NULL || r->text[0] != '\x01');
    }
    pv_free(v);
    hp_document_free(doc);
}

/* Given MediaWiki's numbered headings (ArchWiki): five names reset on body, each level
 * incremented under .mw-heading and the deeper levels zeroed with counter-set, then the
 * sections read 1, 1.1, 1.2, 2, 2.1 like Firefox (was 1, 0.1, 0.1: the five-name reset
 * was dropped and the increments lived inside each heading's wrapper). */
static void test_counters_mediawiki_counter_set_sections(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='mw-heading'><h2>P</h2></div>"
        "<div class='mw-heading'><h3>S</h3></div><div class='mw-heading'><h3>M</h3></div>"
        "<div class='mw-heading'><h2>Q</h2></div><div class='mw-heading'><h3>T</h3></div></body>");
    static const char CSS[] =
        "body{counter-reset:h2-section h3-section h4-section h5-section h6-section}"
        ".mw-heading > h2{counter-increment:h2-section;counter-set:h3-section h4-section h5-section h6-section}"
        ".mw-heading > h3{counter-increment:h3-section;counter-set:h4-section h5-section h6-section}"
        ".mw-heading > h2::before{content:counter(h2-section) \"|\"}"
        ".mw-heading > h3::before{content:counter(h2-section) \".\" counter(h3-section) \"|\"}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_non_null(run_with_text(v, "1|"));
    assert_non_null(run_with_text(v, "1.1|"));
    assert_non_null(run_with_text(v, "1.2|"));
    assert_non_null(run_with_text(v, "2|"));
    assert_non_null(run_with_text(v, "2.1|"));
    assert_null(run_with_text(v, "0.1|"));
    pv_free(v);
    hp_document_free(doc);
}

/* Given a heading ::before with its own colour, italic and margin-right (MediaWiki's
 * section numbers), when the view is built, then the generated run carries the pseudo's
 * colour and italic, inherits the heading's level like the text it marks, and sits in an
 * inline box of its own that carries the margin (CSS 2.1 12.1: the pseudo is a box whose
 * style cascades like an element's). Before, the run took the PARENT's declared style and
 * the margin was lost: "1Principles" with no gap, upright and black. */
static void test_before_takes_its_own_style_and_inline_box(void **state) {
    (void)state;
    hp_document *doc = parse("<body><h2>Principles</h2><p>x</p></body>");
    static const char CSS[] = "h2{width:600px}"
        "h2::before{content:\"1\";color:#ff0000;font-style:italic;margin-right:10px}"
        "p::before{content:\"q\";font-weight:bold}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *g = run_with_text(v, "1");
    const pv_run *t = run_with_text(v, "Principles");
    assert_non_null(g);
    assert_non_null(t);
    assert_int_equal(g->italic, 1);
    assert_int_equal(g->fg_rgb, 0xff0000);
    assert_int_equal(g->heading, t->heading);
    assert_true(g->block_id >= 0);
    const pv_box_def *b = pv_box_at(v, (size_t)g->block_id);
    assert_non_null(b);
    assert_int_equal(b->display, CSS_DISP_INLINE_BOX);
    assert_int_equal(b->box_r, 10);
    assert_string_equal(b->content_str, "");
    assert_string_equal(b->content_before_str, "");
    assert_int_not_equal(t->block_id, g->block_id);
    /* the element's own box (h2{width}) must not paint the generated text again */
    const pv_box_def *eb = pv_box_at(v, (size_t)t->block_id);
    assert_non_null(eb);
    assert_string_equal(eb->content_str, "");
    assert_string_equal(eb->content_before_str, "");
    const pv_run *q = run_with_text(v, "q");
    assert_non_null(q);
    assert_int_equal(q->bold, 1);
    assert_int_equal(q->italic, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* Given a float with `width:25%` (ArchWiki's "Related articles"), when the view is built,
 * then the founder's percentage travels as the float's width (float_w_pct, resolved ONCE by
 * the band packer against the band) and NOT as the box width of every run inside it: there
 * the painter resolved it again against the 225px column and the list wrapped at 56px. */
static void test_float_pct_width_resolves_once(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='r'><p>Related</p><ul><li>Arch compared</li>"
                             "</ul></div><p>Body text</p></body>");
    static const char CSS[] = ".r{float:right;width:25%}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *h = run_with_text(v, "Related");
    const pv_run *li = find_sub(v, "Arch compared");
    assert_non_null(h);
    assert_non_null(li);
    assert_true(h->float_w_pct > 0);
    assert_int_equal(li->float_w_pct, h->float_w_pct);
    assert_int_equal(h->box_w_pct, 0);
    assert_int_equal(li->box_w_pct, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* Given nested lists with counters(item, "."), then the inner items read 2.1, 2.2 and the
 * outer scope resumes at 3 afterwards (the nested reset ends with its parent). */
static void test_counters_nested_scope_joins_and_unwinds(void **state) {
    (void)state;
    hp_document *doc = parse("<body><ol><li>a</li><li>b<ol><li>c</li><li>d</li></ol></li>"
                             "<li>e</li></ol></body>");
    static const char CSS[] = "ol{counter-reset:i}li{counter-increment:i}"
        "li::before{content:counters(i,\".\") \" \"}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_non_null(run_with_text(v, "1 "));
    assert_non_null(run_with_text(v, "2 "));
    assert_non_null(run_with_text(v, "2.1 "));
    assert_non_null(run_with_text(v, "2.2 "));
    assert_non_null(run_with_text(v, "3 "));
    pv_free(v);
    hp_document_free(doc);
}

/* Given a heading with a generated ::before and inline children, then every run of the
 * heading rides the heading's text style and only the first one opens a block: the marker
 * and the text share the line (CSS 2.1 12.1). */
static void test_before_in_heading_shares_the_line(void **state) {
    (void)state;
    hp_document *doc = parse("<body><h2>Intro</h2></body>");
    static const char CSS[] = "h2::before{content:\"1. \"}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *m = run_with_text(v, "1. ");
    const pv_run *t = run_with_text(v, "Intro");
    assert_non_null(m);
    assert_non_null(t);
    assert_int_equal(m->heading, t->heading);
    assert_true(m->heading > 0);
    assert_int_equal(m->block_break, 1);
    assert_int_equal(t->block_break, 0);
    pv_free(v);
    hp_document_free(doc);
}

static void test_before_box_on_empty_element(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='t'></div></body>");
    static const char CSS[] = ".t{position:relative;border-radius:8px}"
        ".t::before{content:\"\";display:block;padding-top:56.25%;background:#112233}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_box_def *d = box_of_run_with_bg(v, 0x112233);
    assert_non_null(d);                         /* the generated box exists */
    assert_int_equal(d->pad_t_pct, 563);        /* and carries the pseudo's padding */
    assert_true(d->parent_id >= 0);             /* inside the element's box */
    assert_int_equal(pv_box_at(v, (size_t)d->parent_id)->position, CSS_POS_RELATIVE);
    pv_free(v);
    hp_document_free(doc);
}

/* A ::before box on an element whose only content is another (textless) element: the glow
 * behind a framed screenshot. The element owns no text, so the text-node path can never
 * emit the pseudo, and `content:""` leaves the string-based test false. */
static void test_before_box_on_host_with_only_element_children(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='t'><div class='c'></div></div></body>");
    static const char CSS[] = ".t{position:relative;padding:10px}.c{height:40px;background:#445566}"
        ".t::before{content:\"\";position:absolute;top:0;left:0;width:100%;height:100%;"
        "background:#112233}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_box_def *d = box_of_run_with_bg(v, 0x112233);
    assert_non_null(d);                          /* the generated box exists */
    assert_int_equal(d->position, CSS_POS_ABSOLUTE);
    assert_non_null(box_of_run_with_bg(v, 0x445566));   /* and the real child still does */
    pv_free(v);
    hp_document_free(doc);
}

/* The <body> background is the CANVAS background unless <html> declares one (Backgrounds 3
 * 2.11.2): the box is marked so the painter puts it behind everything, negative z-index
 * boxes included. */
static void test_body_background_propagates_to_canvas(void **state) {
    (void)state;
    hp_document *doc = parse("<body style='background:#0b0a3a;padding:8px'><p>x</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_box_def *d = box_of_run_with_bg(v, 0x0b0a3a);
    assert_non_null(d);
    assert_int_equal(d->canvas_bg, 1);
    pv_free(v);
    hp_document_free(doc);
    /* html owns a background: the body's stays an ordinary box. */
    doc = parse("<html style='background:#ffffff'><body style='background:#0b0a3a;padding:8px'>"
                "<p>x</p></body></html>");
    v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    d = box_of_run_with_bg(v, 0x0b0a3a);
    assert_non_null(d);
    assert_int_equal(d->canvas_bg, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* scroll-behavior: smooth on the ROOT reaches the view; on <body> it does not propagate to
 * the viewport (CSSOM View 12.1, spec/anchor.md). */
static void test_root_scroll_behavior(void **state) {
    (void)state;
    const char *cases[][2] = {
        { "<html><head><style>html{scroll-behavior:smooth}</style></head><body><p>x</p></body></html>", "1" },
        { "<html style='scroll-behavior:smooth'><body><p>x</p></body></html>", "1" },
        { "<html><head><style>body{scroll-behavior:smooth}</style></head><body><p>x</p></body></html>", "0" },
        { "<html><head><style>html{scroll-behavior:smooth}html{scroll-behavior:auto}</style></head><body><p>x</p></body></html>", "0" },
        { "<p>x</p>", "0" },
    };
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
        hp_document *doc = parse(cases[i][0]);
        pv_view *v = NULL;
        assert_int_equal(pv_build(doc, &v), PV_OK);
        assert_int_equal(v->scroll_smooth, cases[i][1][0] - '0');
        pv_free(v);
        hp_document_free(doc);
    }
}

/* `mask` reaches the box: a masked element registers a box (it is composed through a group)
 * carrying its layer count, composite and clip. */
static void test_mask_reaches_the_box(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='m'>masked</div></body>");
    static const char CSS[] = ".m{background:#336699;mask-image:linear-gradient(#fff0,#fff 40%)}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_box_def *d = box_of_run_with_bg(v, 0x336699);
    assert_non_null(d);
    assert_int_equal(d->mask_n, 1);
    assert_true(d->mask_w[0] != 0);
    pv_free(v);
    hp_document_free(doc);
}

/* A host whose only child is a display:none subtree (Slashdot's Firehose <li>) gets its
 * generated ::before once at entry; the blank text node between its tags must not fire the
 * pseudo a second time (a duplicate run splits the anchor's block range in two and the
 * out-of-flow sub-layout drags foreign blocks in). */
static void test_before_box_of_hidden_only_host_emitted_once(void **state) {
    (void)state;
    hp_document *doc = parse("<body><ul><li class='h'>\n  <ul class='x'><li>gone</li></ul>\n</li>"
                             "<li>b</li></ul></body>");
    static const char CSS[] = ".h{position:relative}.x{display:none}"
        ".h::before{content:\"\";position:absolute;top:0;left:0;height:100%;background:#112233}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_box_def *d = box_of_run_with_bg(v, 0x112233);
    assert_non_null(d);
    int n = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->block_id >= 0 && pv_box_at(v, (size_t)r->block_id) == d) ++n;
    }
    assert_int_equal(n, 1);
    pv_free(v);
    hp_document_free(doc);
}

/* An absolute ::before marker (custom list bullets) is painted once, by its own box:
 * the host <li>'s box must not keep the generated text too, or the painter draws a
 * second copy inside the li. */
static void test_oof_before_text_not_left_on_host_box(void **state) {
    (void)state;
    hp_document *doc = parse("<body><ul><li class='m'>First</li></ul></body>");
    static const char CSS[] = ".m{position:relative;padding-left:22px}"
        ".m::before{content:\"*\";position:absolute;left:2px;color:#00aa00}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    int marker_runs = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_TEXT && r->text != NULL && strcmp(r->text, "*") == 0) ++marker_runs;
    }
    assert_int_equal(marker_runs, 1);
    for (size_t b = 0; b < pv_box_count(v); ++b) {
        const pv_box_def *d = pv_box_at(v, b);
        assert_int_equal(d->content_str[0], '\0');
        assert_int_equal(d->content_before_str[0], '\0');
    }
    pv_free(v);
    hp_document_free(doc);
}

/* An in-flow inline-block ::before with text (an icon font's glyph: slashdot's
 * `.icon-angle-right:before{display:inline-block;width:1em}`) is painted once, by its
 * run: neither its own box nor the host's may keep the text, or the box painter drew a
 * second, theme-coloured copy at the top of the box. */
static void test_inline_block_before_text_rides_run_only(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>Fire <i class='ic'></i> end</p></body>");
    static const char CSS[] = ".ic::before{content:\">\";display:inline-block;width:1em;"
        "margin:0 .2em;color:#ffaa00}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    int glyph_runs = 0, boxed = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_TEXT && r->text != NULL && strcmp(r->text, ">") == 0) {
            ++glyph_runs;
            boxed = r->block_id >= 0;
        }
    }
    assert_int_equal(glyph_runs, 1);
    assert_true(boxed);
    for (size_t b = 0; b < pv_box_count(v); ++b) {
        const pv_box_def *d = pv_box_at(v, b);
        assert_int_equal(d->content_str[0], '\0');
        assert_int_equal(d->content_before_str[0], '\0');
    }
    pv_free(v);
    hp_document_free(doc);
}

/* A px-sized inline-block element is an atom of its line (CSS 2.1 10.3.9): it gets a box
 * of its own, so its width is the box's and not a line width given to its run. */
static void test_sized_inline_block_gets_box(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div>Fire <b>&gt;</b> end</div></body>");
    static const char CSS[] = "b{display:inline-block;width:14px}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_box_def *own = NULL;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_TEXT && r->text != NULL && strcmp(r->text, ">") == 0 && r->block_id >= 0)
            own = pv_box_at(v, (size_t)r->block_id);
    }
    assert_non_null(own);
    assert_int_equal(own->display, CSS_DISP_INLINE_BLOCK);
    assert_int_equal(own->box_w, 14);
    pv_free(v);
    hp_document_free(doc);
}

/* An absolute ::after separator on an element whose first child is a blank before a
 * nested list (slashdot's `<li>\n<ul class=filter-firehose>`): its generated box gets
 * ONE run. A second one, armed by the blank at the element's end, made the box's
 * out-of-flow layout span the whole item and paint "Firehose" again beside it. */
static void test_abs_after_box_emitted_once(void **state) {
    (void)state;
    hp_document *doc = parse("<body><ul class='n'><li><a href='#'>Stories</a></li>\n"
                             "<li>\n <ul class='f'>\n <li>Firehose <i></i></li>\n"
                             " <li><a href='#'>All</a></li>\n </ul>\n</li></ul></body>");
    static const char CSS[] = ".n>li{position:relative;display:inline-block}"
        ".n>li:before,.n>li:after{content:\"\";position:absolute;height:100%;top:0}"
        ".n>li:before{left:0;border-left:1px solid #000}"
        ".n>li:after{right:0;border-right:1px solid #000}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    int nafter = 0;
    for (size_t b = 0; b < pv_box_count(v); ++b) {
        if (pv_box_at(v, b)->bord_rw <= 0) continue;
        ++nafter;
        int runs = 0;
        for (size_t i = 0; i < pv_count(v); ++i)
            if (pv_at(v, i)->block_id == (int)b) ++runs;
        assert_int_equal(runs, 1);
    }
    assert_int_equal(nafter, 2);
    pv_free(v);
    hp_document_free(doc);
}

/* A pseudo-element's text is set in the pseudo's OWN font-family (CSS 2.1 12.1: it is
 * styled by its own rules): an icon font named only on `[class^=icon-]:before` (slashdot's
 * sdicon) drew its private-use glyphs in the host's font, i.e. as nothing. */
static void test_pseudo_text_uses_its_own_font_family(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p class='h'>Fire <i class='a'></i> <i class='b'></i>"
                             " <i class='c'></i></p></body>");
    static const char CSS[] = ".h{font-family:sans-serif}"
        ".a::before{content:\"A\";display:inline-block;width:1em;font-family:monospace}"
        ".b::before{content:\"B\";font-family:monospace}"
        ".c::after{content:\"C\";font-family:monospace}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    int seen = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind != PV_TEXT || r->text == NULL) continue;
        if (strcmp(r->text, "A") == 0 || strcmp(r->text, "B") == 0 || strcmp(r->text, "C") == 0) {
            assert_int_equal(r->font_family, CSS_FF_MONO);
            ++seen;
        } else if (strstr(r->text, "Fire") != NULL) {
            assert_int_not_equal(r->font_family, CSS_FF_MONO);
        }
    }
    assert_int_equal(seen, 3);
    pv_free(v);
    hp_document_free(doc);
}

static void test_before_box_before_text(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p class='i'>Hi</p></body>");
    static const char CSS[] = ".i::before{content:\"\";display:inline-block;"
        "width:16px;height:16px;background:#ff0000}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_box_def *d = box_of_run_with_bg(v, 0xff0000);
    assert_non_null(d);
    assert_int_equal(d->box_w, 16);
    assert_int_equal(d->box_h, 16);
    assert_non_null(find_text(v, "Hi"));
    pv_free(v);
    hp_document_free(doc);
}

static void test_pseudo_display_none_generates_nothing(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p class='n'>Body</p><div class='e'></div></body>");
    static const char CSS[] = ".n::before{content:\"XX\";display:none}"
        ".e::before{content:\"YY\";display:none}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_null(find_sub(v, "XX"));
    assert_null(find_sub(v, "YY"));
    assert_non_null(find_text(v, "Body"));
    pv_free(v);
    hp_document_free(doc);
}

/* A host whose only children are elements has no text node to carry its ::before/::after: they go
 * out where the walk enters and leaves it, once, in order, inside nested hosts too. */
static void test_pseudo_of_an_element_only_host(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p><a href='https://x.example/'><b><i>one</i></b></a><b>two</b></p>"
                             "<div class='f'><i>three</i></div><div class='c'><i>four</i></div>"
                             "<p class='o'><b>five</b></p><p hidden class='h'><b>six</b></p></body>");
    static const char CSS[] = "a::before{content:'<'}a::after{content:'>'}a b::after{content:'!'}"
        ".f{display:flex}.f::before{content:'S'}.f::after{content:'E';flex-grow:3}"
        ".c::after{content:'.';clear:both;visibility:hidden;display:block;width:1px;height:0}.c::before{content:' ';visibility:hidden;display:block;height:0}"
        ".o{position:relative}.o::after{content:'';position:absolute;width:9px;height:2px;background:red}"
        ".h::before{content:'H'}.h::after{content:'H'}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    char all[256];
    size_t n = 0;
    const pv_run *bar = NULL;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text != NULL && r->text[0] != '\0')
            n += (size_t)snprintf(all + n, sizeof all - n, "%s%s", r->block_break ? "/" : "", r->text);
        else if (r->oof_subtree) bar = r;
    }
    assert_string_equal(all, "/<one!>two/S/three/E/four/five");
    const pv_run *s0 = run_with_text(v, "S"), *t = run_with_text(v, "three"), *e = run_with_text(v, "E");
    assert_int_equal(s0->cont_id, t->cont_id);
    assert_int_equal(t->cont_id, e->cont_id);
    assert_true(s0->cont_item < t->cont_item && t->cont_item < e->cont_item);
    assert_int_equal(e->flex_grow, 300);
    assert_int_equal(run_with_text(v, ">")->kind, PV_LINK);
    assert_non_null(bar);
    assert_int_equal(pv_box_at(v, (size_t)bar->block_id)->box_w, 9);
    pv_free(v);
    hp_document_free(doc);
}

/* An INLINE generated box (no display) is part of its line. Undecorated it registers no box
 * (Wikipedia's `[`/`]` round every reference); with a background, margin or padding of its own
 * it gets the INLINE box a `display:inline` element with that style gets, which flows in the
 * line: the run after it takes no block break. */
static void test_inline_pseudo_flows_in_its_line(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>See <a class='r'>1</a> and <a class='m'>2</a> here</p></body>");
    static const char CSS[] = ".r::before{content:\"[\"}.r::after{content:\"]\";background:#abcdef}"
        ".m::before{content:\"{\";background:#fedcba;margin-left:2px}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *o = run_with_text(v, "["), *c = run_with_text(v, "]");
    assert_non_null(o);
    assert_non_null(c);
    assert_int_equal(c->block_break, 0);
    assert_int_not_equal(o->block_id, c->block_id);
    assert_int_equal(pv_box_at(v, (size_t)c->block_id)->display, CSS_DISP_INLINE_BOX);
    assert_int_equal(pv_box_at(v, (size_t)c->block_id)->bg_rgb, 0xabcdef);
    const pv_run *g = run_with_text(v, "{");
    assert_non_null(g);
    assert_int_equal(g->block_break, 0);
    const pv_box_def *b = pv_box_at(v, (size_t)g->block_id);
    assert_non_null(b);
    assert_int_equal(b->display, CSS_DISP_INLINE_BOX);
    const pv_run *t = run_with_text(v, "2");
    assert_non_null(t);
    assert_int_equal(t->block_break, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* A ::after with no box of its own still belongs to its element's flex item: the run was
 * left unannotated, so the item's band ended before the closing "]" and the next item
 * started on a fresh band (GitLab's "[ LABEL ]" card headers split from their bodies). */
/* Generated content inherits the element's computed colour (CSS 2.1 12.1): the "[ " of a
 * label inside a white-on-dark card painted in the UA default black. */
/* Every child of a flex column is blockified (CSS Display 3 2.7) even when the column flows
 * as plain block: the two <span>s of GitLab's `p.stat{display:flex;flex-direction:column}`
 * ran together on one line ("1Mdeveloper hours saved"). */
static void test_flex_column_blockifies_inline_items(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p class='s'><span>1M</span><span>hours saved</span></p></body>");
    static const char CSS[] = ".s{display:flex;flex-direction:column;gap:8px}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *a = find_sub(v, "1M");
    const pv_run *b = find_sub(v, "hours");
    assert_non_null(a);
    assert_non_null(b);
    assert_true(b->block_break);
    /* Control: a plain inline pair in an ordinary paragraph keeps flowing. */
    pv_free(v);
    hp_document_free(doc);
    doc = parse("<body><p><span>1M</span><span>hours saved</span></p></body>");
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, "", 0, 0, &v), PV_OK);
    b = find_sub(v, "hours");
    assert_non_null(b);
    assert_false(b->block_break);
    pv_free(v);
    hp_document_free(doc);
}

static void test_pseudo_content_inherits_color(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='w'><h3 class='l'>Fin</h3></div></body>");
    static const char CSS[] = ".w{color:#123456}"
        ".l::before{content:\"[ \"}.l::after{content:\" ]\"}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *open = find_sub(v, "[");
    const pv_run *close = find_sub(v, "]");
    const pv_run *fin = find_sub(v, "Fin");
    assert_non_null(open);
    assert_non_null(close);
    assert_non_null(fin);
    assert_int_equal(fin->fg_rgb, 0x123456);
    assert_int_equal(open->fg_rgb, 0x123456);
    assert_int_equal(close->fg_rgb, 0x123456);
    pv_free(v);
    hp_document_free(doc);
}

static void test_after_content_stays_in_flex_item(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='c'><div class='it'><h3 class='l'>Fin</h3></div>"
                             "<div class='it'>Second</div></div></body>");
    static const char CSS[] = ".c{display:flex}.it{flex:0 0 100px}"
        ".l::before{content:\"[ \"}.l::after{content:\" ]\"}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *fin = find_sub(v, "Fin");
    const pv_run *close = find_sub(v, "]");
    const pv_run *second = find_sub(v, "Second");
    assert_non_null(fin);
    assert_non_null(close);
    assert_non_null(second);
    assert_true(fin->cont_id >= 0);
    assert_int_equal(close->cont_id, fin->cont_id);
    assert_int_equal(close->cont_item, fin->cont_item);
    assert_int_equal(close->block_id, fin->block_id);
    assert_true(second->cont_item != fin->cont_item);
    pv_free(v);
    hp_document_free(doc);
}

static void test_after_box_on_empty_element(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class='a'></div></body>");
    static const char CSS[] = ".a::after{content:\"\";display:block;height:3px;"
        "background:#0000ff}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_box_def *d = box_of_run_with_bg(v, 0x0000ff);
    assert_non_null(d);
    assert_int_equal(d->box_h, 3);
    pv_free(v);
    hp_document_free(doc);
}

/* A closed <select> displays ONLY its selected option's label, not every
 * option's text concatenated. The selected option is the last <option> carrying
 * a `selected` attribute (HTML "the selectedness": last in tree order wins). */
static void test_build_select_shows_selected_option(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<form><select name=\"kl\">"
        "<option value=\"\">All Regions</option>"
        "<option value=\"ar-es\" selected>Argentina</option>"
        "<option value=\"au-en\">Australia</option>"
        "</select></form>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *sel = find_input(v, "kl");
    assert_non_null(sel);
    assert_int_equal(sel->input_type, PV_IN_SELECT);
    assert_string_equal(sel->value, "Argentina");
    pv_free(v);
    hp_document_free(doc);
}

/* When several options are marked `selected`, a single select shows the LAST one
 * in tree order (HTML "the selectedness"), not the first. */
static void test_build_select_last_selected_wins(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<form><select name=\"k\">"
        "<option selected>one</option>"
        "<option selected>two</option>"
        "<option>three</option>"
        "</select></form>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *sel = find_input(v, "k");
    assert_non_null(sel);
    assert_string_equal(sel->value, "two");
    pv_free(v);
    hp_document_free(doc);
}

/* With no option marked `selected`, a single (non-multiple) select defaults to
 * displaying its FIRST option -- never the whole option list joined together. */
static void test_build_select_defaults_to_first_option(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<form><select name=\"when\">"
        "<option>Any Time</option>"
        "<option>Past Day</option>"
        "<option>Past Week</option>"
        "</select></form>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *sel = find_input(v, "when");
    assert_non_null(sel);
    assert_string_equal(sel->value, "Any Time");
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_control_without_form(void **state) {
    (void)state;
    hp_document *doc = parse("<input type=\"text\" name=\"loose\">");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *r = find_input(v, "loose");
    assert_non_null(r);
    assert_int_equal(r->form_id, -1);   /* no owning form */
    assert_null(r->href);               /* no action */
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_two_forms_distinct_groups(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<form action=\"/a\"><input name=\"x\"></form>"
        "<form action=\"/b\"><input name=\"y\"></form>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *x = find_input(v, "x");
    const pv_run *y = find_input(v, "y");
    assert_non_null(x);
    assert_non_null(y);
    assert_int_not_equal(x->form_id, y->form_id);
    assert_string_equal(x->href, "/a");
    assert_string_equal(y->href, "/b");
    pv_free(v);
    hp_document_free(doc);
}

/* color-scheme (Color Adjust 1): the page's own switch to the dark system colours. It was parsed and
 * did nothing: a dark page's undeclared button text stayed black on its dark panel (SponsorBlock). */
static void test_color_scheme_dark(void **state) {
    (void)state;
    static const char *const ON[] = {
        "<html><head><style>html{color-scheme:dark}</style></head><body>",
        "<html><head><meta name=color-scheme content='only dark'></head><body>",
        "<html><head><style>:root{color-scheme:light dark}</style></head><body>", NULL };
    static const char BODY[] = "<p>text</p><a href=x>link</a><button>btn</button><input type=checkbox>"
        "<button style='color:#000'>own</button><div style='color-scheme:light'><button>lit</button></div>";
    for (int k = 0; ON[k] != NULL; ++k) {
        for (int dark = 0; dark < 2; ++dark) {
            char html[1024];
            assert_true(snprintf(html, sizeof html, "%s%s", ON[k], BODY) < (int)sizeof html);
            hp_document *doc = parse(html);
            pv_view *v = NULL;
            assert_int_equal(pv_build_full(doc, 0, 0, dark, &v), PV_OK);
            int on = k < 2 || dark;
            assert_int_equal(v->canvas_bg, on ? 0x1c1b22 : -1);
            assert_int_equal(find_text(v, "text")->fg_rgb, on ? 0xfbfbfe : -1);
            assert_int_equal(find_text(v, "link")->fg_rgb, on ? 0x00ddff : 0x0000ee);
            assert_int_equal(find_text(v, "btn")->fg_rgb, on ? 0xfbfbfe : 0);
            assert_int_equal(find_text(v, "own")->fg_rgb, 0);
            assert_int_equal(find_text(v, "lit")->fg_rgb, 0);
            int ticks = 0;
            for (size_t i = 0; i < v->count; ++i)
                if (v->runs[i].kind == PV_INPUT) { ++ticks; assert_int_equal(v->runs[i].ctl_dark, on); }
            assert_int_equal(ticks, 1);
            pv_free(v);
            hp_document_free(doc);
        }
    }
}

/* --- author CSS from <style> blocks + the new text_align/font_scale fields --- */

/* Attribute selectors and !important resolve through the real html_parse->page_view
 * pipeline (Hito 23b-4). The chain carries each element's attributes, so an attribute
 * selector matches, and an important sheet rule beats a more-specific non-important one. */
static void test_build_attr_selectors_and_important(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>"
        "a[href^=\"https://\"] { color:#003399 }"   /* prefix attribute selector */
        "input[type=text] { color:#990000 }"         /* exact attribute selector */
        "#x { color:#0a0a0a }"                        /* id (specificity 100) */
        "p { color:#00ff00 !important }"              /* important beats the id rule */
        "</style></head><body>"
        "<a href=\"https://example.test/\">secure</a>"
        "<a href=\"http://example.test/\">plain</a>"
        "<input type=\"text\" value=\"field\">"
        "<p id=\"x\">important wins</p>"
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *secure = find_text(v, "secure");
    assert_non_null(secure);
    assert_int_equal(secure->fg_rgb, 0x003399);  /* https prefix matched */
    const pv_run *plain = find_text(v, "plain");
    assert_non_null(plain);
    assert_int_equal(plain->fg_rgb, 0x0000EE);    /* http: author rule no match; UA link blue */

    const pv_run *imp = find_text(v, "important wins");
    assert_non_null(imp);
    assert_int_equal(imp->fg_rgb, 0x00ff00);      /* important type beats non-important id */

    pv_free(v);
    hp_document_free(doc);
}

/* Pseudo-classes + sibling combinators (Hito 23b-9) resolve through the real
 * pipeline: page_view must feed the css engine each element's sibling context
 * (nth/nsib/prev). Covers the Hacker News idiom a:link{text-decoration:none},
 * zebra rows via :nth-child, and the adjacent-sibling combinator. */
static void test_build_pseudo_classes_and_siblings(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>"
        "a:link { text-decoration:none; color:#123123 }"
        "li:nth-child(even) { color:#0e0e0e }"
        "li:first-child { color:#f10000 }"
        "h2 + p { color:#00ad00 }"
        "a:visited, a:hover { color:#bad000 }"
        "</style></head><body>"
        "<a href=\"https://example.test/\">homelink</a>"
        "<ul><li>uno</li><li>dos</li><li>tres</li><li>cuatro</li></ul>"
        "<h2>head</h2><p>right after</p><p>further down</p>"
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    /* a:link matches the anchor (Zero Knowledge: every link is unvisited). The later,
     * equal-specificity `a:visited, a:hover` matches NEITHER half on a freshly loaded
     * page -- :visited never (no history to match) and :hover only when the pointer
     * is over the element, i.e. when css_element.state carries CSEL_STATE_HOVER
     * (spec/css_select.md). So a:link's colour survives.
     *
     * This assertion used to expect #bad000, from the old PSEUDO_ALWAYS doctrine where
     * :hover matched unconditionally -- reverted 2026-08-11 because it painted every
     * page as though the mouse were on every element at once. The test was left
     * asserting the doctrine that had just been removed. */
    const pv_run *link = find_text(v, "homelink");
    assert_non_null(link);
    assert_int_equal(link->fg_rgb, 0x123123);
    assert_int_equal(link->text_decoration, 0);   /* explicit none drops underline */

    /* Zebra: li #1 first-child, #2 and #4 even, #3 unstyled. */
    const pv_run *uno = find_text(v, "\xE2\x80\xA2 uno");
    assert_non_null(uno);
    assert_int_equal(uno->fg_rgb, 0xf10000);
    const pv_run *dos = find_text(v, "\xE2\x80\xA2 dos");
    assert_non_null(dos);
    assert_int_equal(dos->fg_rgb, 0x0e0e0e);
    const pv_run *tres = find_text(v, "\xE2\x80\xA2 tres");
    assert_non_null(tres);
    assert_int_equal(tres->fg_rgb, -1);
    const pv_run *cuatro = find_text(v, "\xE2\x80\xA2 cuatro");
    assert_non_null(cuatro);
    assert_int_equal(cuatro->fg_rgb, 0x0e0e0e);

    /* h2 + p styles only the immediately following paragraph. */
    const pv_run *after = find_text(v, "right after");
    assert_non_null(after);
    assert_int_equal(after->fg_rgb, 0x00ad00);
    const pv_run *further = find_text(v, "further down");
    assert_non_null(further);
    assert_int_equal(further->fg_rgb, -1);

    pv_free(v);
    hp_document_free(doc);
}

/* Collected DATA-table cells resolve author styles too (found via --dump-dom:
 * the cell path never called resolve_context, so td{color} / zebra
 * tr:nth-child(even){background} / tr:first-child{font-weight} were silently
 * lost while every non-table run got them). The cell's own style and its
 * row/table ancestors' inherited style must land on the collected run. */
/* A structural pseudo-class on a PREVIOUS sibling (`X:nth-of-type(2) ~ Y`): the sibling's
 * own of-type position, not only the subject's (uBlock Origin Lite's filtering slider greys
 * the segments after the current level this way). */
static void test_build_of_type_on_sibling(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>"
        "span:nth-of-type(2) ~ span { color:#0a0a0a }"
        "b:last-of-type ~ i { color:#0b0b0b }"
        "</style></head><body><p>"
        "<i>i0</i><span>s1</span><b>b1</b><span>s2</span><span>s3</span><b>b2</b><i>i1</i><span>s4</span>"
        "</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const char *grey[] = { "s3", "s4" }, *plain[] = { "s1", "s2", "i0" };
    for (size_t i = 0; i < 2; ++i) {
        const pv_run *r = find_text(v, grey[i]);
        assert_non_null(r);
        assert_int_equal(r->fg_rgb, 0x0a0a0a);
    }
    for (size_t i = 0; i < 3; ++i) {
        const pv_run *r = find_text(v, plain[i]);
        assert_non_null(r);
        assert_int_equal(r->fg_rgb, -1);
    }
    const pv_run *i1 = find_text(v, "i1");   /* b2 is the last <b>, and comes before i1 */
    assert_non_null(i1);
    assert_int_equal(i1->fg_rgb, 0x0b0b0b);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_table_cell_author_styles(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<head><style>"
        "td { color:#cc0011 }"
        "tr:nth-child(even) { background:#e8e8e8 }"
        "tr:first-child { font-weight:bold }"
        "</style></head><body>"
        "<table>"
        "<tr><td>alpha</td></tr>"
        "<tr><td>beta</td></tr>"
        "<tr><td>gamma</td></tr>"
        "</table></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *a = find_text(v, "alpha");
    assert_non_null(a);
    assert_int_equal(a->fg_rgb, 0xcc0011);   /* td's own rule */
    assert_int_equal(a->bold, 1);            /* inherited from tr:first-child */
    assert_int_equal(a->bg_rgb, -1);         /* row 1 is odd: no zebra */

    const pv_run *b = find_text(v, "beta");
    assert_non_null(b);
    assert_int_equal(b->fg_rgb, 0xcc0011);
    assert_true(b->block_id >= 0);           /* the row shows in the cell's own rect */
    assert_int_equal(v->boxes[b->block_id].bg_rgb, 0xe8e8e8);   /* zebra via tr:nth-child(even) */
    assert_int_equal(b->bold, 0);

    const pv_run *g = find_text(v, "gamma");
    assert_non_null(g);
    assert_int_equal(g->bg_rgb, -1);

    pv_free(v);
    hp_document_free(doc);
}

/* A <style> sheet colors matching elements: a type rule and a class rule. The
 * <style> text itself never leaks as a run (already covered elsewhere). */
static void test_build_style_sheet_color(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>p{color:#0a0b0c} .hi{color:#112233}</style>"
        "<p>styled</p><span class='hi'>classed</span></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *p = find_text(v, "styled");
    assert_non_null(p);
    assert_int_equal(p->fg_rgb, 0x0a0b0c);
    const pv_run *c = find_text(v, "classed");
    assert_non_null(c);
    assert_int_equal(c->fg_rgb, 0x112233);
    pv_free(v);
    hp_document_free(doc);
}

/* Regression for pv_style_cache (page_view.c): resolve_context()/in_hidden_subtree()
 * now memoize cch_element_style() per element pointer so a shared ancestor (here
 * .wrap, walked once per sibling) is resolved once instead of once per descendant.
 * A cache keyed or indexed wrong would leak one sibling's resolved style onto
 * another; each must keep resolving its OWN class's color. */
static void test_build_style_cache_distinct_siblings(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>"
        ".wrap{color:#000000}"
        ".a{color:#111111} .b{color:#222222} .c{color:#333333}"
        "</style>"
        "<div class='wrap'>"
        "<p class='a'>alpha</p><p class='b'>bravo</p><p class='c'>charlie</p>"
        "</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_int_equal(find_text(v, "alpha")->fg_rgb, 0x111111);
    assert_int_equal(find_text(v, "bravo")->fg_rgb, 0x222222);
    assert_int_equal(find_text(v, "charlie")->fg_rgb, 0x333333);
    pv_free(v);
    hp_document_free(doc);
}

/* The selector path reused between resolutions (cch_path) is an optimisation, not a behaviour:
 * every element must resolve to exactly what the uncached chain gives, whatever order the
 * elements are visited in (tree order reuses the shared ancestors; the reverse order throws the
 * path away at every step). Rules cover the inputs a stale path would corrupt: descendant and
 * child combinators, :nth-child (sibling position), `+` (preceding sibling) and a class. */
/* collect_page_css drops an earlier <style> byte-identical to a later one (spec/style_set.md):
 * component instances stamp the same scoped sheet into every shadow root. */
static void test_collect_css_drops_identical_earlier_style(void **state) {
    (void)state;
    static const char html[] =
        "<html><head><style>.a{color:red}</style><style>.b{color:blue}</style>"
        "<style>.a{color:red}</style></head><body><p class=a>x</p></body></html>";
    hp_document *doc = NULL;
    assert_int_equal(hp_parse(html, sizeof html - 1, NULL, &doc), HP_OK);
    size_t n = 0;
    char *css = collect_page_css(NULL, (lxb_dom_node_t *)(uintptr_t)hp_document_root(doc), NULL, 0, &n);
    assert_non_null(css);
    const char *first = strstr(css, ".a{color:red}");
    assert_non_null(first);
    assert_null(strstr(first + 1, ".a{color:red}"));
    assert_true(strstr(css, ".b{color:blue}") < first);
    free(css);
    hp_document_free(doc);
}

static void collect_elements(lxb_dom_node_t *n, lxb_dom_element_t **out, size_t *cnt, size_t cap) {
    for (lxb_dom_node_t *c = n->first_child; c != NULL; c = c->next) {
        if (c->type == LXB_DOM_NODE_TYPE_ELEMENT && *cnt < cap)
            out[(*cnt)++] = lxb_dom_interface_element(c);
        collect_elements(c, out, cnt, cap);
    }
}

static void test_style_path_matches_uncached_chain(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>"
        ".a .b > span{background:#0000ff} li:nth-child(2){color:#00ff00} h1+p{margin-top:7px}"
        "div p{color:#ff0000} .b{color:#123456} section > p:first-child{background:#abcdef}"
        "</style>"
        "<div class='a'><section><p>one</p><p>two</p></section>"
        "<div class='b'><span>deep</span><ul><li>x</li><li>y</li><li>z</li></ul></div></div>"
        "<h1>t</h1><p>after</p><p>again</p></body>");
    lxb_dom_element_t *els[64];
    size_t n = 0;
    collect_elements((lxb_dom_node_t *)hp_document_root(doc), els, &n, 64);
    assert_true(n > 10);
    css_sheet *sheet = NULL;
    static const char css[] =
        ".a .b > span{background:#0000ff} li:nth-child(2){color:#00ff00} h1+p{margin-top:7px}"
        "div p{color:#ff0000} .b{color:#123456} section > p:first-child{background:#abcdef}";
    assert_int_equal(css_parse(css, sizeof css - 1, &sheet), CSS_OK);
    cch_path *path = cch_path_new();
    assert_non_null(path);
    for (int pass = 0; pass < 2; ++pass) {
        for (size_t k = 0; k < n; ++k) {
            lxb_dom_element_t *el = els[pass == 0 ? k : n - 1 - k];
            css_style want = cch_element_style_vars(el, sheet, 16.0, NULL, NULL);
            css_style got = cch_element_style_path(path, el, sheet, 16.0, NULL, NULL, NULL, 0);
            assert_int_equal(got.color, want.color);
            assert_int_equal(got.background, want.background);
            assert_int_equal(got.margin_top, want.margin_top);
            assert_int_equal(got.display, want.display);
        }
    }
    cch_path_free(path);
    css_free(sheet);
    hp_document_free(doc);
}

/* @media(prefers-color-scheme: dark) in a <style> applies only when pv_build_full is
 * told the user prefers dark (auto dark mode threaded through to the css module). */
static void test_build_prefers_color_scheme(void **state) {
    (void)state;
    const char *html =
        "<body><style>@media (prefers-color-scheme: dark){ p { color:#ffffff } }</style>"
        "<p>auto</p></body>";
    hp_document *doc = parse(html);

    pv_view *light = NULL;
    assert_int_equal(pv_build_full(doc, 0, 0, 0, &light), PV_OK); /* prefers_dark = 0 */
    assert_int_equal(find_text(light, "auto")->fg_rgb, -1);
    pv_free(light);

    pv_view *dark = NULL;
    assert_int_equal(pv_build_full(doc, 0, 0, 1, &dark), PV_OK); /* prefers_dark = 1 */
    assert_int_equal(find_text(dark, "auto")->fg_rgb, 0xffffff);
    pv_free(dark);
    hp_document_free(doc);
}

/* text-align and font-size resolve into the new run fields, from both a <style>
 * sheet and inline style=. */
static void test_build_text_align_and_font_size(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>h1{text-align:center;font-size:200%}</style>"
        "<h1>big</h1><p style='text-align:right'>right</p>"
        "<p style='font-size:32px'>large</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *big = find_text(v, "big");
    assert_non_null(big);
    assert_int_equal(big->text_align, CSS_ALIGN_CENTER);
    assert_int_equal(big->font_scale, 200 * CSS_FONT_PCT);
    const pv_run *right = find_text(v, "right");
    assert_non_null(right);
    assert_int_equal(right->text_align, CSS_ALIGN_RIGHT);
    const pv_run *large = find_text(v, "large");
    assert_non_null(large);
    assert_int_equal(large->font_scale, 200 * CSS_FONT_PCT); /* 32/16 */
    /* Default (no author CSS): both fields unset. */
    const pv_run *plain = find_text(v, "right");
    assert_int_equal(plain->font_scale, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* line-height resolves into line_scale from a <style> sheet and inline style=, and
 * inherits to descendant text (like font-size). */
static void test_build_line_height(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>p{line-height:1.8}</style>"
        "<p>sheet <span>inherited</span></p>"
        "<div style='line-height:160%'>inlined</div>"
        "<h2 style='font-size:120%'>nolh</h2></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_int_equal(find_text(v, "sheet ")->line_scale, 180);
    assert_int_equal(find_text(v, "inherited")->line_scale, 180); /* inherited from <p> */
    assert_int_equal(find_text(v, "inlined")->line_scale, CSS_LINE_ABS_BASE + 256); /* a length */
    /* An <h2> is not matched by the p{} rule and sets no line-height: unset. */
    assert_int_equal(find_text(v, "nolh")->line_scale, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* text-decoration resolves into text_decoration from a <style> sheet and inline
 * style=, inherits to descendant text, and an inline `none` drops a link underline. */
static void test_build_text_decoration(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>p{text-decoration:line-through} a{text-decoration:underline}</style>"
        "<p>struck <span>inherited</span></p>"
        "<a href='https://e.x/'>linky</a>"
        "<a href='https://e.x/' style='text-decoration:none'>plain</a>"
        "<div style='text-decoration:overline'>over</div>"
        "<h3>plainh</h3></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_int_equal(find_text(v, "struck ")->text_decoration, CSS_DECO_LINE_THROUGH);
    assert_int_equal(find_text(v, "inherited")->text_decoration, CSS_DECO_LINE_THROUGH);
    assert_int_equal(find_text(v, "linky")->text_decoration, CSS_DECO_UNDERLINE);
    assert_int_equal(find_text(v, "plain")->text_decoration, 0); /* none: explicit removal */
    assert_int_equal(find_text(v, "over")->text_decoration, CSS_DECO_OVERLINE);
    /* An <h3> matched by no rule sets none: unset (-1). */
    assert_int_equal(find_text(v, "plainh")->text_decoration, -1);
    pv_free(v);
    hp_document_free(doc);
}

/* font-weight via CSS sets bold; an inline declaration wins over an id rule. */
static void test_build_css_bold_and_inline_wins(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>#x{color:#111111} .b{font-weight:bold}</style>"
        "<p id='x' style='color:#abcabc'>t</p>"
        "<p class='b'>strongish</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *t = find_text(v, "t");
    assert_non_null(t);
    assert_int_equal(t->fg_rgb, 0xabcabc); /* inline beats the #x sheet rule */
    const pv_run *s = find_text(v, "strongish");
    assert_non_null(s);
    assert_int_equal(s->bold, 1); /* font-weight:bold from the .b rule */
    pv_free(v);
    hp_document_free(doc);
}

/* An author font-size declared ON a heading replaces the UA `h1{font-size:2em}`
 * rule whatever its unit -- the cascade has one font-size per element. A relative
 * one used to leave font_abs clear, so the painter multiplied it by the UA heading
 * scale again: Wikipedia's `h1{font-size:1.8em}` painted at 3.6em (the article
 * title broke across three lines). Declared on an ANCESTOR it stays the inherited
 * value the UA rule scales (tanda 19). */
static void test_build_heading_own_relative_size_replaces_ua(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>body{font-size:0.875rem} h1{font-size:1.8em} .r{font-size:150%}</style>"
        "<h1>title</h1><h2>plain</h2><h3 class='r'>pct</h3>"
        "<div style='font-size:2em'><h1 style='font-size:1em'>nested</h1></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *t = find_text(v, "title");
    assert_non_null(t);
    assert_int_equal(t->font_scale, 15750);   /* 1.8 x 87.5 */
    assert_int_equal(t->font_abs, 1);       /* final: no UA x2.0 on top */
    const pv_run *p = find_text(v, "plain");
    assert_non_null(p);
    assert_int_equal(p->font_scale, 8750);
    assert_int_equal(p->font_abs, 0);       /* no own size: UA x1.5 still applies */
    const pv_run *r = find_text(v, "pct");
    assert_non_null(r);
    assert_int_in_range(r->font_scale, 13120, 13130);   /* 1.5 x 87.5, root rounded first */
    assert_int_equal(r->font_abs, 1);
    const pv_run *n = find_text(v, "nested");
    assert_non_null(n);
    assert_int_in_range(n->font_scale, 17490, 17510);   /* 1em x 2em x 87.5 */
    assert_int_equal(n->font_abs, 1);
    pv_free(v);
    hp_document_free(doc);
}

/* Custom properties cascade per element and inherit (spec/css_vars.md, "Alcance por
 * elemento"): a component token declared on .card reaches a <p> inside it, a
 * token declared and used on the same element applies, and outside the card the
 * :root value stands. Before, only root-scoped declarations fed var(). */
static void test_build_component_custom_props(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>:root{--fg:#111111} .card{--fg:#abcdef} p{color:var(--fg)}"
        ".btn{--bg:#123456;color:var(--bg)}</style>"
        "<div class='card'><p>inside</p></div><p>outside</p>"
        "<div class='btn'>button</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *in = find_text(v, "inside");
    const pv_run *out = find_text(v, "outside");
    const pv_run *b = find_text(v, "button");
    assert_non_null(in); assert_non_null(out); assert_non_null(b);
    assert_int_equal(in->fg_rgb, 0xabcdef);
    assert_int_equal(out->fg_rgb, 0x111111);
    assert_int_equal(b->fg_rgb, 0x123456);
    pv_free(v);
    hp_document_free(doc);
}

/* A flex or grid container is a block-level (or inline-level) BOX whatever its
 * tag (CSS Display 3 section 2): `<a class="card" style="display:flex">` -- how
 * every card grid on the web is written -- must register its box, or its height,
 * background and radius are lost. Only the tag decided before, so a <div> worked
 * and the same CSS on an <a> or <span> painted nothing. */
static void test_build_flex_anchor_generates_box(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>.c{display:flex;height:62px;background:#ff0000}"
        ".g{display:grid;height:20px;border:1px solid #000}</style>"
        "<a class='c' href='#'>card</a><span class='g'>grid</span></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_int_equal((int)pv_box_count(v), 2);
    pv_free(v);
    hp_document_free(doc);
}

/* display:none (inline or from a sheet) hides the element and its whole subtree. */
static void test_build_display_none_hidden(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>.gone{display:none}</style>"
        "<p style='display:none'>secret</p>"
        "<div style='display:none'><span>nested</span></div>"
        "<p class='gone'>classed-hidden</p>"
        "<p>shown</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    /* display:none is always honored regardless of source. The earlier
     * behavior of treating inline display:none as visible when JS is off
     * was reverted (commit 897f414 regression) because it broke many sites:
     * elements with stylesheet display:none AND any inline style attribute
     * leaked as empty 1px-wide rows. */
    assert_null(find_text(v, "secret"));         /* inline, always hidden */
    assert_null(find_text(v, "nested"));         /* inline on parent, always hidden */
    assert_null(find_text(v, "classed-hidden")); /* stylesheet, always hidden */
    assert_non_null(find_text(v, "shown"));      /* no display:none at all */
    pv_free(v);
    hp_document_free(doc);
}

/* display:none is STRUCTURAL and applies to the image path too (spec/page_view.md):
 * a hidden tab-pane's thumbnails must not be emitted. Without this they reserved
 * their broken-image box as alt text and inflated a card grid to several times its
 * real height (jkanime's donghuas/ovas panes are display:none, yet all their
 * thumbnails flowed and each took a tile's worth of height). */
static void test_build_display_none_hides_images(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>"
        ".tab-content>.tab-pane{display:none}"
        ".tab-content>.active{display:block}"
        "</style>"
        "<div class='tab-content'>"
        "<div class='tab-pane active'>"
        "<img src='https://e.example/visible.jpg' alt='shown'>"
        "</div>"
        "<div class='tab-pane'>"
        "<img src='https://e.example/hidden.jpg' alt='secret'>"
        "</div>"
        "</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_non_null(find_image(v, "https://e.example/visible.jpg"));
    assert_null(find_image(v, "https://e.example/hidden.jpg"));
    pv_free(v);
    hp_document_free(doc);
}

/* External pre-fetched CSS (Hito 27) feeds the same cascade as the document's
 * <style>: an extern rule applies (presentation and display:none alike); at equal
 * specificity the document's own sheet, concatenated after, wins; and a NULL
 * extern is byte-identical to pv_build_full (no-regression lock). page_view stays
 * pure -- the bytes were fetched by the trusted parent, never here. */
static void test_build_styled_external_css(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><style>p.own{text-align:right}</style>"
        "<p>centered</p>"
        "<p class='own'>docwins</p>"
        "<p class='gone'>hidden</p></body>");
    static const char EXT[] =
        "p{text-align:center} p.own{text-align:center} .gone{display:none}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, EXT, sizeof EXT - 1, 0, &v), PV_OK);
    assert_int_equal(find_text(v, "centered")->text_align, CSS_ALIGN_CENTER);
    assert_int_equal(find_text(v, "docwins")->text_align, CSS_ALIGN_RIGHT);
    assert_null(find_text(v, "hidden"));
    pv_free(v);

    pv_view *w = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, NULL, 0, 0, &w), PV_OK);
    assert_int_equal(find_text(w, "centered")->text_align, CSS_ALIGN_UNSET);
    assert_non_null(find_text(w, "hidden"));
    pv_free(w);
    hp_document_free(doc);
}

/* A list's indentation is its UA `padding-inline-start` (HTML rendering 15.3.7),
 * so an author padding-left on the <ul>/<ol> REPLACES it: the level then no longer
 * counts toward the run's UA indent (the author padding is applied by the box
 * model instead). `ol{padding:0;list-style:none}` is how every nav and story list
 * is written, and it kept a hardcoded indent per level (lobste.rs +24px). */
static void test_author_list_padding_replaces_ua_indent(void **state) {
    (void)state;
    hp_document *doc = parse("<body><ol class=z><li>zero</li></ol>"
                             "<ul><li>ua<ul class=z><li>inner</li></ul></li></ul></body>");
    static const char CSS[] = ".z{padding:0;list-style:none}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *zero = find_sub(v, "zero");
    assert_non_null(zero);
    assert_int_equal(zero->indent, 0);
    const pv_run *ua = find_sub(v, "ua");
    assert_non_null(ua);
    assert_int_equal(ua->indent, 0);
    const pv_run *inner = find_sub(v, "inner");
    assert_non_null(inner);
    assert_int_equal(inner->indent, 0);
    assert_int_equal(pv_box_at(v, (size_t)ua->block_id)->pad_l, 40);
    assert_int_equal(inner->block_id, ua->block_id);   /* the inner list adds nothing */
    pv_free(v);
    hp_document_free(doc);
}

/* ::before content is the first inline content of its element (CSS 2.1 12.1), so
 * it rides the element's whole layout annotation -- float, container, item --
 * not only its block/indent. lobste.rs' upvote triangle (`.upvoter:before`) sits
 * inside `div.voters{float:left}`; without the float fields the marker became an
 * in-flow full-width row above every story. */
static void test_before_rides_float_and_container(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class=v><a href=/l>57</a></div>"
                             "<div class=f><span class=i>item</span></div></body>");
    static const char CSS[] = ".v{float:left;width:40px} a::before{content:\"^\"}"
                              ".f{display:flex} .i::before{content:\">\"}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *mk = find_text(v, "^");
    const pv_run *txt = find_text(v, "57");
    assert_non_null(mk);
    assert_non_null(txt);
    assert_int_not_equal(txt->float_side, 0);
    assert_int_equal(mk->float_side, txt->float_side);
    assert_int_equal(mk->float_id, txt->float_id);
    const pv_run *mk2 = find_text(v, ">");
    const pv_run *it = find_text(v, "item");
    assert_non_null(mk2);
    assert_non_null(it);
    assert_true(it->cont_id >= 0);
    assert_int_equal(mk2->cont_id, it->cont_id);
    assert_int_equal(mk2->cont_item, it->cont_item);
    pv_free(v);
    hp_document_free(doc);
}

/* An inline-block whose children are all inline-block is still an INLINE-LEVEL box
 * of its parent's line (CSS 2.1 9.2.2). Only a block-level parent may become the
 * anonymous flex row: lobste.rs' `ul.tags{display:inline-block}` between a story
 * title and its domain was turned into a block-level row that split the title
 * line in three. A block-level parent of inline-blocks keeps the row. */
static void test_inline_level_tag_list_stays_in_line(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div>Title <ul class=t><li>aa</li><li>bb</li></ul>"
                             " dom</div><div class=n><span>x1</span><span>x2</span></div>"
                             "<div>lead <span class=u><i>y1</i><i>y2</i></span> tail</div>"
                             "</body>");
    static const char CSS[] = ".t{display:inline-block} .t li{display:inline-block}"
                              ".n span{display:inline-block} .u i{display:inline-block}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *aa = find_sub(v, "aa");
    const pv_run *bb = find_sub(v, "bb");
    assert_non_null(aa);
    assert_non_null(bb);
    assert_int_equal(aa->cont_id, -1);
    assert_int_equal(bb->cont_id, -1);
    const pv_run *x1 = find_sub(v, "x1");
    assert_non_null(x1);
    assert_true(x1->cont_id >= 0);
    const pv_run *y1 = find_sub(v, "y1");
    assert_non_null(y1);
    assert_int_equal(y1->cont_id, -1);   /* a UA-inline <span> is inline-level too */
    pv_free(v);
    hp_document_free(doc);
}

/* A marker belongs to a `display:list-item` box (CSS Lists 3 3.1), not to the <li>
 * tag: `li{display:inline-block}` (every tag strip and horizontal nav) paints none. */
static void test_marker_only_for_list_item_display(void **state) {
    (void)state;
    hp_document *doc = parse("<body><ul><li class=i>chip</li><li>plain</li></ul></body>");
    static const char CSS[] = ".i{display:inline-block}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_non_null(find_text(v, "chip"));
    const pv_run *plain = find_sub(v, "plain");
    assert_non_null(plain);
    assert_true(strcmp(plain->text, "plain") != 0);   /* list-item keeps its marker */
    pv_free(v);
    hp_document_free(doc);
}

/* A flex COLUMN with the initial alignment stacks full-width items: that IS block
 * flow, so it is not registered as a container and its items reach the full block
 * engine (floats, boxes, margins). Any non-default geometry keeps the container. */
static void test_default_flex_column_flows_as_block(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class=c><p>c1</p><p>c2</p></div>"
                             "<div class=m><p>m1</p><p>m2</p></div>"
                             "<div class=r><p>r1</p><p>r2</p></div></body>");
    static const char CSS[] = ".c,.m{display:flex;flex-direction:column}"
                              ".m{align-items:center} .r{display:flex}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_int_equal(find_text(v, "c1")->cont_id, -1);
    assert_int_equal(find_text(v, "c2")->cont_id, -1);
    assert_true(find_text(v, "m1")->cont_id >= 0);
    assert_true(find_text(v, "r1")->cont_id >= 0);
    pv_free(v);
    hp_document_free(doc);
}

/* An inline-block sitting in a MIXED line is an atom of that line (CSS 2.1 9.2.2):
 * a block inside it (lobste.rs' `details.caches{display:inline-block}` holding its
 * <summary>) must not break the outer line -- neither the summary text nor the
 * text after the inline-block may carry a block break. An inline-block alone in
 * its block keeps its inner blocks. */
static void test_block_inside_inline_block_in_line(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div>by <a href=/u>me</a> | "
                             "<span class=c><b class=s>caches</b></span> | tail</div>"
                             "<div><span class=c><b class=s>p1</b><b class=s>p2</b></span></div>"
                             "</body>");
    static const char CSS[] = ".c{display:inline-block} .s{display:block}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *c = find_text(v, "caches");
    assert_non_null(c);
    assert_int_equal(c->block_break, 0);
    const pv_run *t = find_sub(v, "tail");
    assert_non_null(t);
    assert_int_equal(t->block_break, 0);
    const pv_run *p2 = find_text(v, "p2");
    assert_non_null(p2);
    assert_int_equal(p2->block_break, 1);
    pv_free(v);
    hp_document_free(doc);
}

/* The gap of a column that flows as block becomes space ABOVE every item but the
 * first (Flexbox 8.1 gaps sit between items). */
static void test_block_column_gap_becomes_item_margin(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class=s><div>one</div><div>two</div></div></body>");
    static const char CSS[] = ".s{display:flex;flex-direction:column;gap:16px}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *one = find_text(v, "one");
    const pv_run *two = find_text(v, "two");
    assert_non_null(one);
    assert_non_null(two);
    assert_int_equal(one->cont_id, -1);
    /* The margin rides the item's BOX (applied once, where the box starts). */
    assert_true(two->block_id >= 0);
    const pv_box_def *b2 = pv_box_at(v, (size_t)two->block_id);
    assert_non_null(b2);
    assert_int_equal(b2->box_mt, 16);
    if (one->block_id >= 0) {
        const pv_box_def *b1 = pv_box_at(v, (size_t)one->block_id);
        assert_true(b1->box_mt == PV_LEN_UNSET || b1->box_mt == 0);
    }
    pv_free(v);
    hp_document_free(doc);
}

static void test_pseudo_before_on_empty(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div></div></body>");
    static const char CSS[] = "div::before{content:\"BEFORE\"}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *r = find_text(v, "BEFORE");
    assert_non_null(r);
    assert_int_equal(r->kind, PV_TEXT);
    pv_free(v);
    hp_document_free(doc);
}

static void test_pseudo_before_on_element_with_children(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>World</p></body>");
    static const char CSS[] = "p::before{content:\"Hello \"}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_non_null(find_text(v, "Hello "));
    assert_non_null(find_text(v, "World"));
    const pv_run *before_run = find_text(v, "Hello ");
    const pv_run *world_run = find_text(v, "World");
    assert_true(before_run < world_run);
    pv_free(v);
    hp_document_free(doc);
}

static void test_pseudo_after_on_element_with_children(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>Start</p></body>");
    static const char CSS[] = "p::after{content:\" End\"}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_non_null(find_text(v, "Start"));
    assert_non_null(find_text(v, " End"));
    const pv_run *start_run = find_text(v, "Start");
    const pv_run *end_run = find_text(v, " End");
    assert_true(start_run < end_run);
    pv_free(v);
    hp_document_free(doc);
}

static void test_pseudo_both_before_and_after(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p>IN</p></body>");
    static const char CSS[] = "p::before{content:\"<<\"}p::after{content:\">>\"}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *b = find_text(v, "<<");
    const pv_run *in = find_text(v, "IN");
    const pv_run *a = find_text(v, ">>");
    assert_non_null(b);
    assert_non_null(in);
    assert_non_null(a);
    assert_true(b < in);
    assert_true(in < a);
    pv_free(v);
    hp_document_free(doc);
}

/* ::before on an undecorated inline with no own text still generates its box
 * content (CSS 2.1 12.1): the icon-font idiom. */
static void test_pseudo_before_on_textless_inline(void **state) {
    (void)state;
    hp_document *doc = parse("<body><span class=\"i\"></span><p>after</p></body>");
    static const char CSS[] = ".i::before{content:\"I\"}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_non_null(find_text(v, "I"));
    assert_non_null(find_text(v, "after"));
    pv_free(v);
    hp_document_free(doc);
}

/* Nested shape from the wild (.icon-beaker:before on a span holding an empty
 * span): the outer element owns generated content but no text of its own. */
static void test_pseudo_before_on_textless_subtree(void **state) {
    (void)state;
    hp_document *doc = parse("<body><span class=\"icon\"><span></span></span><p>after</p></body>");
    static const char CSS[] = ".icon::before{content:\"B\"}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *b = find_text(v, "B");
    assert_non_null(b);
    assert_true(b < find_text(v, "after"));
    assert_int_equal((int)pv_count(v), 2);
    pv_free(v);
    hp_document_free(doc);
}

/* End to end with a hex escape: the emitted run carries the decoded codepoint
 * (U+E8F0), not the backslash literal. */
static void test_pseudo_before_escape_end_to_end(void **state) {
    (void)state;
    hp_document *doc = parse("<body><span class=\"icon\"><span></span></span></body>");
    static const char CSS[] = ".icon::before{content:\"\\e8f0\"}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_non_null(find_text(v, "\xee\xa3\xb0"));
    pv_free(v);
    hp_document_free(doc);
}

/* Whitespace gaps between block children must not arm generated content: a
 * clearfix `content:"."` firing once per gap shattered float bands. The text itself is painted
 * once, as Firefox does, unless the clearfix hides it. */
static void test_pseudo_after_on_whitespace_only_fires_once(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class=\"cf\">\n<div>\n<span></span>\n</div>\n</div><p>after</p></body>");
    static const char CSS[] = ".cf:after{content:\".\"}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    size_t dots = 0;
    for (size_t i = 0; i < pv_count(v); ++i)
        if (pv_at(v, i)->text != NULL && strcmp(pv_at(v, i)->text, ".") == 0) ++dots;
    assert_int_equal(dots, 1);
    pv_free(v);
    static const char HID[] = ".cf:after{content:\".\";display:block;height:0;visibility:hidden}";
    v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, HID, sizeof HID - 1, 0, &v), PV_OK);
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text == NULL || strcmp(r->text, ".") != 0) continue;
        const pv_box_def *d = pv_box_at(v, (size_t)r->block_id);   /* a hidden, zero-height box's */
        assert_non_null(d);
        assert_int_equal(d->visibility, CSS_VIS_HIDDEN);
        assert_int_equal(d->box_h_set, 1);
    }
    assert_non_null(find_text(v, "after"));
    pv_free(v);
    hp_document_free(doc);
}

/* With real text anywhere under the parent the first text node (even a leading
 * gap) still triggers, so marker position is preserved. */
static void test_pseudo_before_fires_with_nested_text(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class=\"x\"> <span>hi</span></div></body>");
    static const char CSS[] = ".x::before{content:\"*\"}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    const pv_run *m = find_text(v, "*");
    assert_non_null(m);
    assert_true(m < find_text(v, "hi"));
    pv_free(v);
    hp_document_free(doc);
}

/* `background-color: currentColor` with a mask is how icon buttons are drawn: with no `color` declared
 * anywhere it is still the initial colour, never "no background". */
static void test_pseudo_background_current_color(void **state) {
    (void)state;
    static const char *const color[] = { "", "p{color:#112233}", "p::before{color:#445566}" };
    static const int want[] = { 0x000000, 0x112233, 0x445566 };
    for (size_t k = 0; k < sizeof want / sizeof *want; ++k) {
        char css[300];
        int n = snprintf(css, sizeof css, "p::before{content:'';display:block;width:20px;height:20px;"
                         "background-color:currentcolor}%s", color[k]);
        hp_document *doc = parse("<body><p>x</p></body>");
        pv_view *v = NULL;
        assert_int_equal(pv_build_styled(doc, 0, 0, 0, css, (size_t)n, 0, &v), PV_OK);
        int found = 0;
        for (size_t i = 0; i < pv_box_count(v); ++i)
            if (v->boxes[i].box_w == 20) { found = 1; assert_int_equal(v->boxes[i].bg_rgb, want[k]); }
        assert_int_equal(found, 1);
        pv_free(v);
        hp_document_free(doc);
    }
}

static void test_pseudo_no_content_no_run(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div>real</div></body>");
    static const char CSS[] = "div::before{color:red}";
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, 0, &v), PV_OK);
    assert_non_null(find_text(v, "real"));
    assert_int_equal(pv_count(v), 1);
    pv_free(v);
    hp_document_free(doc);
}

/* Reader (distraction-free) mode skips nav/header/footer/aside boilerplate but
 * keeps the main article content; with reader off, the boilerplate is kept. */
static void test_build_reader_skips_boilerplate(void **state) {
    (void)state;
    const char *html =
        "<body><nav>navlink</nav><header>site header</header>"
        "<article><p>main content</p></article>"
        "<aside>related</aside><footer>copyright</footer></body>";
    hp_document *doc = parse(html);

    pv_view *r = NULL;
    assert_int_equal(pv_build_full(doc, 0, 1, 0, &r), PV_OK); /* reader on */
    assert_non_null(find_text(r, "main content"));
    assert_null(find_text(r, "navlink"));
    assert_null(find_text(r, "site header"));
    assert_null(find_text(r, "related"));
    assert_null(find_text(r, "copyright"));
    pv_free(r);

    pv_view *n = NULL;
    assert_int_equal(pv_build_full(doc, 0, 0, 0, &n), PV_OK); /* reader off */
    assert_non_null(find_text(n, "navlink"));
    assert_non_null(find_text(n, "main content"));
    pv_free(n);
    hp_document_free(doc);
}

/* pv_set_text_style sets the fields on the most recent run; NULL/empty safe. */
/* The setter is a no-op when the view is empty or NULL, and it writes to the
 * most recently appended run otherwise. */
static void test_set_node_id_model(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, "hello", NULL), PV_OK);
    pv_set_node_id(v, 42);
    assert_int_equal(pv_at(v, 0)->node_id, 42);
    pv_set_node_id(v, DOM_NODE_NONE);
    assert_int_equal(pv_at(v, 0)->node_id, DOM_NODE_NONE);
    pv_set_node_id(NULL, 7); /* NULL-safe */
    pv_free(v);
}

/* Stage 0 keystone: every emitted run carries the document-order element id of
 * its source element, matching the id that dom_build assigns to the same
 * element. This is what lets the GUI dispatch a click on a painted block back
 * to the worker's live DOM. */
static void test_build_node_id_matches_dom_index(void **state) {
    (void)state;
    hp_document *doc = parse("<html><head></head><body>"
                             "<p id='a'>alpha</p>"
                             "<img src='https://x.example/i.png' alt='pic'>"
                             "<p id='b'><a href='/x'>beta</a></p>"
                             "</body></html>");
    dom_index *idx = NULL;
    assert_int_equal(dom_build(doc, &idx), DOM_OK);
    dom_node_id id_a = dom_get_element_by_id(idx, "a");
    dom_node_id id_b = dom_get_element_by_id(idx, "b");
    assert_int_not_equal(id_a, DOM_NODE_NONE);
    assert_int_not_equal(id_b, DOM_NODE_NONE);

    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);

    const pv_run *alpha = find_text(v, "alpha");
    const pv_run *pic = find_image(v, "https://x.example/i.png");
    const pv_run *beta = find_text(v, "beta");
    dom_node_id id_img = DOM_NODE_NONE;
    size_t nimg = dom_get_by_tag(idx, "img", &id_img, 1);
    assert_int_equal(nimg, 1);
    dom_node_id id_a_anchor = DOM_NODE_NONE;
    size_t na = dom_get_by_tag(idx, "a", &id_a_anchor, 1);
    assert_int_equal(na, 1);

    assert_non_null(alpha);
    assert_non_null(pic);
    assert_non_null(beta);
    assert_int_equal(alpha->node_id, id_a);
    assert_int_equal(pic->node_id, id_img);
    assert_int_equal(beta->node_id, id_a_anchor);

    pv_free(v);
    dom_free(idx);
    hp_document_free(doc);
}

static void test_set_text_style_model(void **state) {
    (void)state;
    pv_view *v = pv_new();
    pv_set_text_style(v, CSS_ALIGN_CENTER, 150 * CSS_FONT_PCT, 1, 140, CSS_DECO_UNDERLINE); /* no-op: empty view */
    assert_int_equal((int)pv_count(v), 0);
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, "x", NULL), PV_OK);
    assert_int_equal(pv_at(v, 0)->text_align, 0); /* default */
    assert_int_equal(pv_at(v, 0)->font_scale, 0);
    assert_int_equal(pv_at(v, 0)->font_abs, 0);
    assert_int_equal(pv_at(v, 0)->line_scale, 0);
    assert_int_equal(pv_at(v, 0)->text_decoration, -1); /* default unset */
    pv_set_text_style(v, CSS_ALIGN_RIGHT, 175 * CSS_FONT_PCT, 1, 160, CSS_DECO_LINE_THROUGH);
    assert_int_equal(pv_at(v, 0)->text_align, CSS_ALIGN_RIGHT);
    assert_int_equal(pv_at(v, 0)->font_scale, 175 * CSS_FONT_PCT);
    assert_int_equal(pv_at(v, 0)->font_abs, 1);
    assert_int_equal(pv_at(v, 0)->line_scale, 160);
    assert_int_equal(pv_at(v, 0)->text_decoration, CSS_DECO_LINE_THROUGH);
    /* A relative size lands with the flag clear. */
    pv_set_text_style(v, CSS_ALIGN_RIGHT, 50 * CSS_FONT_PCT, 0, 160, CSS_DECO_LINE_THROUGH);
    assert_int_equal(pv_at(v, 0)->font_scale, 50 * CSS_FONT_PCT);
    assert_int_equal(pv_at(v, 0)->font_abs, 0);
    pv_set_text_style(NULL, 0, 0, 0, 0, 0); /* NULL-safe */
    pv_free(v);
}

/* --- 2026-07-10 wiring batch: pointer-events / content-visibility on the box
 * tree, image-rendering / caret-color on runs. --- */

/* pointer-events rides the box-def tree like cursor: a block whose style sets it
 * becomes box-carrying and the def records the value, so the GUI hit-test can
 * resolve it up the parent chain. */
static void test_build_pointer_events_on_box(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='pointer-events:none'><p>inert</p></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *p = find_text(v, "inert");
    assert_non_null(p);
    assert_true(p->block_id >= 0);
    const pv_box_def *b = pv_box_at(v, (size_t)p->block_id);
    assert_non_null(b);
    assert_int_equal(b->pointer_events, CSS_PE_NONE);
    pv_free(v);
    hp_document_free(doc);
}

/* content-visibility: hidden folds into the box's visibility (skip paint, keep
 * space) -- the documented visibility:collapse simplification. An explicit
 * visibility on the same element wins over the fold. */
static void test_build_content_visibility_hidden_folds(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='content-visibility:hidden'><p>ghost</p></div>"
        "<div style='content-visibility:hidden;visibility:visible'><p>seen</p></div>"
        "</body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *p = find_text(v, "ghost");
    assert_non_null(p);
    assert_true(p->block_id >= 0);
    const pv_box_def *b = pv_box_at(v, (size_t)p->block_id);
    assert_non_null(b);
    assert_int_equal(b->visibility, CSS_VIS_HIDDEN);
    const pv_run *q = find_text(v, "seen");
    assert_non_null(q);
    assert_true(q->block_id >= 0);
    const pv_box_def *b2 = pv_box_at(v, (size_t)q->block_id);
    assert_non_null(b2);
    assert_int_equal(b2->visibility, CSS_VIS_VISIBLE);
    pv_free(v);
    hp_document_free(doc);
}

/* image-rendering inherits (nearest ancestor) and is stamped on IMAGE runs so the
 * painter can pick the nearest-neighbour filter. */
static void test_build_image_rendering_inherited(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='image-rendering:pixelated'>"
        "<img src='https://site.example/a.png' alt='px' width='10' height='10'>"
        "</div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *img = NULL;
    for (size_t i = 0; i < pv_count(v); ++i)
        if (pv_at(v, i)->kind == PV_IMAGE) { img = pv_at(v, i); break; }
    assert_non_null(img);
    assert_int_equal(img->image_rendering, CSS_IR_PIXELATED);
    pv_free(v);
    hp_document_free(doc);
}

/* caret-color inherits and is stamped on INPUT runs so the painter can tint the
 * caret of a focused control. auto/unset stays -1. */
static void test_build_caret_color_inherited(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><div style='caret-color:#ff0000'>"
        "<form action='https://x.example/s'><input type='text' name='q'></form>"
        "</div><input type='text' name='plain'></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *in1 = NULL, *in2 = NULL;
    for (size_t i = 0; i < pv_count(v); ++i) {
        if (pv_at(v, i)->kind != PV_INPUT) continue;
        if (in1 == NULL) in1 = pv_at(v, i);
        else if (in2 == NULL) in2 = pv_at(v, i);
    }
    assert_non_null(in1);
    assert_non_null(in2);
    assert_int_equal(in1->caret_color, 0xff0000);
    assert_int_equal(in2->caret_color, -1);
    pv_free(v);
    hp_document_free(doc);
}

/* --- video model tests --- */

/* What the page asks of the browser's media controls crosses with the run; an <audio> without them has
 * no box at all (HTML 15.4.1). */
static void test_build_media_controls(void **state) {
    (void)state;
    hp_document *doc = parse("<!doctype html><body><p>a <audio controls src=x.mp3></audio> <audio src=y.mp3></audio>"
                             "<video controls src=z.mp4></video> <video src=w.mp4></video></p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    int seen[3] = { 0 }, n = 0;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind != PV_VIDEO) continue;
        assert_int_equal(r->block_break, 0);
        assert_int_equal(r->img_strut, 1);
        assert_true(n < 3);
        seen[n++] = r->media;
    }
    assert_int_equal(n, 3);
    assert_int_equal(seen[0], PV_MEDIA_CONTROLS | PV_MEDIA_AUDIO);
    assert_int_equal(seen[1], PV_MEDIA_CONTROLS);
    assert_int_equal(seen[2], 0);
    pv_free(v);
    hp_document_free(doc);
}

static void test_append_video_copies_fields(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_video(v, 0, 1, "My Video",
        "https://e.example/video.mp4", "https://e.example/poster.jpg",
        640, 480), PV_OK);
    const pv_run *r = pv_at(v, 0);
    assert_non_null(r);
    assert_int_equal(r->kind, PV_VIDEO);
    assert_int_equal(r->block_break, 1);
    assert_string_equal(r->text, "My Video");
    assert_string_equal(r->src, "https://e.example/video.mp4");
    assert_string_equal(r->poster_src, "https://e.example/poster.jpg");
    assert_null(r->href);
    assert_int_equal(r->img_w, 640);
    assert_int_equal(r->img_h, 480);
    pv_free(v);
}

static void test_append_video_no_poster(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_video(v, 0, 0, "audio only",
        "https://e.example/audio.mp3", NULL, -1, -1), PV_OK);
    const pv_run *r = pv_at(v, 0);
    assert_non_null(r);
    assert_int_equal(r->kind, PV_VIDEO);
    assert_string_equal(r->text, "audio only");
    assert_string_equal(r->src, "https://e.example/audio.mp3");
    assert_null(r->poster_src);
    assert_int_equal(r->img_w, -1);
    assert_int_equal(r->img_h, -1);
    pv_free(v);
}

static void test_append_video_null_args(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_video(NULL, 0, 0, "alt", "src", NULL, 1, 1), PV_ERR_NULL_ARG);
    assert_int_equal(pv_append_video(v, 0, 0, "alt", NULL, NULL, 1, 1), PV_ERR_NULL_ARG);
    assert_int_equal(pv_append_video(v, 0, 0, NULL, "src", NULL, -1, -1), PV_OK);
    assert_string_equal(pv_at(v, 0)->text, "");
    pv_free(v);
}

static void test_build_video_with_source(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><video src='https://e.example/vid.mp4' width=640 height=360 "
        "poster='https://e.example/poster.png'>fallback text</video></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *vid = find_video(v, "https://e.example/vid.mp4");
    assert_non_null(vid);
    assert_int_equal(vid->kind, PV_VIDEO);
    assert_int_equal(vid->img_w, 640);
    assert_int_equal(vid->img_h, 360);
    assert_string_equal(vid->poster_src, "https://e.example/poster.png");
    /* Fallback content inside <video> is for engines WITHOUT media support;
     * this engine renders the element itself, so the text never appears. */
    assert_string_equal(vid->text, "");
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_video_uses_source_child(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><video width=320 height=240>"
        "<source src='https://e.example/clip.webm' type='video/webm'>"
        "</video></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *vid = find_video(v, "https://e.example/clip.webm");
    assert_non_null(vid);
    assert_int_equal(vid->kind, PV_VIDEO);
    assert_int_equal(vid->img_w, 320);
    assert_int_equal(vid->img_h, 240);
    pv_free(v);
    hp_document_free(doc);
}

/* Given several <source> children, When one carries a natively-playable type
 * (HLS playlist / MPEG-TS / MP4), Then it wins over an earlier source of a
 * type the pipeline would have to transcode around. */
static void test_build_video_source_type_preference(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><video>"
        "<source src='https://e.example/clip.webm' type='video/webm'>"
        "<source src='https://e.example/clip.m3u8' type='application/vnd.apple.mpegurl'>"
        "</video></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_non_null(find_video(v, "https://e.example/clip.m3u8"));
    assert_null(find_video(v, "https://e.example/clip.webm"));
    pv_free(v);
    hp_document_free(doc);
}

/* Given a <video> with fallback markup, When the view is built, Then the
 * fallback text is suppressed regardless of the JS flag (the media element
 * itself renders; the fallback is only for engines without media support). */
static void test_build_video_fallback_suppressed(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><video src='https://e.example/vid.mp4'>"
        "<p>Your browser cannot play video.</p></video>"
        "<p>after</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    assert_null(find_text(v, "Your browser cannot play video."));
    assert_non_null(find_text(v, "after"));
    assert_non_null(find_video(v, "https://e.example/vid.mp4"));
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_video_without_src_ignored(void **state) {
    (void)state;
    hp_document *doc = parse("<body><video>no source</video></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    for (size_t i = 0; i < pv_count(v); ++i)
        assert_int_not_equal(pv_at(v, i)->kind, PV_VIDEO);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_audio_as_video_kind(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><audio controls src='https://e.example/sound.mp3'></audio></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *a = find_video(v, "https://e.example/sound.mp3");
    assert_non_null(a);
    assert_int_equal(a->kind, PV_VIDEO);
    assert_null(a->poster_src); /* audio has no poster */
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_iframe_emits_navigable_link(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><p>before</p>"
        "<iframe src='https://google.example/recaptcha/anchor'></iframe>"
        "<p>after</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *f = find_link(v, "https://google.example/recaptcha/anchor");
    assert_non_null(f);
    assert_non_null(f->text);
    assert_non_null(strstr(f->text, "Embedded frame:"));
    assert_non_null(find_text(v, "before"));
    assert_non_null(find_text(v, "after"));
    pv_free(v);
    hp_document_free(doc);
}

/* A live frame (data-fzf, set only by the trusted-host worker shim) is a replaced element painted
 * from the frame's own document: an image run behind the internal scheme, 300x150 by default. */
static void test_build_live_iframe_is_a_sized_replaced_run(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><iframe data-fzf='1' src='https://e.example/a'></iframe>"
        "<iframe data-fzf='2' width='400' height='90' src='https://e.example/b'></iframe></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *a = find_image(v, "freedom-frame:1:https://e.example/a");
    const pv_run *b = find_image(v, "freedom-frame:2:https://e.example/b");
    assert_non_null(a);
    assert_non_null(b);
    assert_int_equal(a->img_w, 300);
    assert_int_equal(a->img_h, 150);
    assert_int_equal(b->img_w, 400);
    assert_int_equal(b->img_h, 90);
    assert_null(find_link(v, "https://e.example/a"));
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_iframe_without_src_ignored(void **state) {
    (void)state;
    hp_document *doc = parse("<body><iframe></iframe><p>after</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    for (size_t i = 0; i < pv_count(v); ++i)
        assert_int_not_equal(pv_at(v, i)->kind, PV_VIDEO);
    assert_null(find_text(v, "Embedded frame:"));
    assert_non_null(find_text(v, "after"));
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_iframe_display_none_hidden(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<body><iframe src='https://e.example/fr' style='display:none'></iframe>"
        "<p>after</p></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build_styled(doc, 0, 0, 0, NULL, 0, 0, &v), PV_OK);
    assert_null(find_link(v, "https://e.example/fr"));
    assert_non_null(find_text(v, "after"));
    pv_free(v);
    hp_document_free(doc);
}

/* spec/sheet_cache.md: a derivation with unchanged CSS reuses the parsed sheet and
 * yields the same view; the SAME stylesheet text over a document whose root no longer
 * matches an attribute-scoped palette must not inherit the retained sheet's var()
 * table (the cache replays the root matcher), and must equal the uncached build. */
static void test_build_cached_reuses_sheet_and_tracks_root_attributes(void **state) {
    (void)state;
    static const char CSS[] =
        "html[data-t=dark]{--fg:#abcdef} html:has(.flag){--bg:#123456}"
        "p{color:var(--fg,#111111)} b{color:var(--bg,#222222)}";
    hp_document *dark = parse("<html data-t='dark'><body><i class='flag'></i>"
                              "<p>para</p><b>bold</b></body></html>");
    hp_document *lite = parse("<html data-t='lite'><body>"
                              "<p>para</p><b>bold</b></body></html>");
    shc_cache *sheets = shc_new(0);
    assert_non_null(sheets);
    shc_stats st;
    pv_view *v1 = NULL, *v2 = NULL, *v3 = NULL, *v4 = NULL, *ref = NULL;
    assert_int_equal(pv_build_cached(dark, 0, 0, 0, CSS, sizeof CSS - 1, 0, sheets, &v1), PV_OK);
    assert_int_equal(pv_build_cached(dark, 0, 0, 0, CSS, sizeof CSS - 1, 0, sheets, &v2), PV_OK);
    shc_stats_get(sheets, &st);
    assert_int_equal((int)st.hits, 1);
    assert_int_equal((int)pv_count(v1), (int)pv_count(v2));
    assert_int_equal(find_text(v1, "para")->fg_rgb, 0xabcdef);
    assert_int_equal(find_text(v2, "para")->fg_rgb, 0xabcdef);
    assert_int_equal(find_text(v2, "bold")->fg_rgb, 0x123456);

    assert_int_equal(pv_build_cached(lite, 0, 0, 0, CSS, sizeof CSS - 1, 0, sheets, &v3), PV_OK);
    assert_int_equal(pv_build_styled(lite, 0, 0, 0, CSS, sizeof CSS - 1, 0, &ref), PV_OK);
    shc_stats_get(sheets, &st);
    assert_int_equal((int)st.hits, 1);
    assert_int_equal(find_text(v3, "para")->fg_rgb, find_text(ref, "para")->fg_rgb);
    assert_int_equal(find_text(v3, "bold")->fg_rgb, find_text(ref, "bold")->fg_rgb);
    assert_int_equal(find_text(v3, "para")->fg_rgb, 0x111111);
    assert_int_equal(find_text(v3, "bold")->fg_rgb, 0x222222);

    /* A different viewport width is a different @media gate: no reuse. */
    assert_int_equal(pv_build_cached(lite, 0, 0, 0, CSS, sizeof CSS - 1, 640, sheets, &v4), PV_OK);
    shc_stats_get(sheets, &st);
    assert_int_equal((int)st.hits, 1);

    pv_free(v1); pv_free(v2); pv_free(v3); pv_free(v4); pv_free(ref);
    shc_free(sheets);
    hp_document_free(dark);
    hp_document_free(lite);
}

/* The height of a PV_VIEWPORT is what vh, a percentage chain from the root, a fixed box and a height
 * query see; a plain width keeps the normalized 1080 (Google's sign-in card, min-height:100vh,
 * was centred in 1080 px inside a 700 px window). */
static void test_viewport_height_reaches_the_cascade(void **state) {
    (void)state;
    static const char CSS[] = "html,body{height:100%} .a{min-height:50vh;height:10px} .b{height:50%}"
                              ".c{position:fixed;height:25%} .d{height:1px} .e{min-height:calc(100vh - 10px)}"
                              "@media (max-height:700px){.d{height:7px}}";
    hp_document *doc = parse("<body><div class=a>a</div><div class=b>b</div><div class=c>c</div>"
                             "<div class=d>d</div><div class=e>e</div><div class=f style='height:10vh'>f</div></body>");
    static const struct { int vp, a, b, c, d, e, f; } want[] = {
        { 1000, 540, 540, 270, 1, 1070, 108 },
        { PV_VIEWPORT(1000, 600), 300, 300, 150, 7, 590, 60 },
        { PV_VIEWPORT(1920, 600), 300, 300, 150, 7, 590, 60 },
    };
    for (size_t i = 0; i < 3; ++i) {
        pv_view *v = NULL;
        assert_int_equal(pv_build_styled(doc, 0, 0, 0, CSS, sizeof CSS - 1, want[i].vp, &v), PV_OK);
        #define BOX(t) pv_box_at(v, (size_t)find_text(v, t)->block_id)
        assert_int_equal(BOX("a")->box_min_h, want[i].a);
        assert_int_equal(BOX("b")->box_h, want[i].b);
        assert_int_equal(BOX("c")->box_h, want[i].c);
        assert_int_equal(BOX("d")->box_h, want[i].d);
        assert_int_equal(BOX("e")->box_min_h, want[i].e);
        assert_int_equal(BOX("f")->box_h, want[i].f);
        #undef BOX
        pv_free(v);
    }
    hp_document_free(doc);
    assert_int_equal(PV_VIEWPORT_W(PV_VIEWPORT(1012, 640)), 1012);
    assert_int_equal(PV_VIEWPORT_H(PV_VIEWPORT(1012, 640)), 640);
    assert_int_equal(PV_VIEWPORT(1012, 0), 1012);
    assert_int_equal(PV_VIEWPORT_H(1012), 0);
}

/* A `display: table-cell` with no table around it is a block of its flex item: collected as a grid
 * cell its text left the item, which came apart in two (SponsorBlock's options page). */
static void test_lone_table_cell_stays_in_its_flex_item(void **state) {
    (void)state;
    hp_document *doc = parse("<body><div class=o><div><p>one</p><div><label class=l>Force</label></div>"
                             "<p>two</p></div></div></body>");
    pv_view *v = styled(doc, ".o{display:flex}.l{display:table-cell}");
    const pv_run *a = run_with_text(v, "one"), *b = run_with_text(v, "Force"), *c = run_with_text(v, "two");
    assert_non_null(a); assert_non_null(b); assert_non_null(c);
    assert_true(a->cont_id >= 0);
    assert_int_equal(b->cont_id, a->cont_id);
    assert_int_equal(b->cont_item, a->cont_item);
    assert_int_equal(c->cont_id, a->cont_id);
    pv_free(v);
    hp_document_free(doc);
}

/* A `display: table-cell` inside a <td> is not a cell of that <td>'s table (CSS 2.1 17.2.1): its text
 * stays in the slot of the <td>, printed once. */
static void test_table_cell_inside_a_td_is_not_of_the_outer_table(void **state) {
    (void)state;
    hp_document *doc = parse("<body><table><tr><td>a</td><td>b</td></tr>"
                             "<tr><td><label class=l>inner</label></td></tr><tr><td>c</td></tr></table></body>");
    pv_view *v = styled(doc, ".l{display:table-cell}");
    int seen = 0;
    for (size_t i = 0; i < pv_count(v); ++i) seen += strcmp(pv_at(v, i)->text, "inner") == 0;
    assert_int_equal(seen, 1);
    const pv_run *r = run_with_text(v, "inner"), *a = run_with_text(v, "a");
    assert_int_equal(r->cont_id, a->cont_id);
    assert_int_equal(r->grid_row_start, 1);
    assert_int_equal(r->grid_col_start, 0);
    pv_free(v);
    hp_document_free(doc);
}

/* CSS 2.1 8.4: padding does not apply to a table row; a row's is not added to its cells'. */
static void test_row_padding_does_not_apply(void **state) {
    (void)state;
    hp_document *doc = parse("<body><table><tr class=r><td>a <a href=x>l</a></td></tr></table></body>");
    pv_view *v = styled(doc, ".r{padding:5px 0 0 20px;margin-left:9px}td{padding:0 0 0 20px}");
    pv_view *u = styled(doc, "td{padding:0 0 0 20px}");
    const pv_run *r = run_with_text(v, "a "), *q = run_with_text(u, "a ");
    assert_non_null(r); assert_non_null(q);
    assert_int_equal(r->box_l, q->box_l);
    pv_free(v); pv_free(u);
    hp_document_free(doc);
}

/* Given nested <q> and an author ::before whose element has an inline child, when the view is built,
 * then each mark follows its depth and its language, and is written once. */
static void test_build_quotation_marks(void **state) {
    (void)state;
    static const struct { const char *html, *want; } T[] = {
        { "<p>a <q>b <q>c</q> d</q></p>", "a \xE2\x80\x9C" "b \xE2\x80\x98" "c\xE2\x80\x99 d\xE2\x80\x9D" },
        { "<p lang=de><q lang=fr>x</q></p>", "\xE2\x80\x9E" "x\xE2\x80\x9C" },
        { "<style>q{quotes:none}</style><p><q>x</q></p>", "x" },
        { "<style>b::before{content:'['}</style><p><b>x <i>y</i> z</b></p>", "[x y z" },
    };
    for (size_t t = 0; t < sizeof T / sizeof T[0]; ++t) {
        hp_document *d = NULL;
        assert_int_equal(hp_parse(T[t].html, strlen(T[t].html), NULL, &d), HP_OK);
        pv_view *v = NULL;
        assert_int_equal(pv_build(d, &v), PV_OK);
        char all[128] = "";
        for (size_t i = 0; i < v->count; ++i)
            if (v->runs[i].text != NULL) strncat(all, v->runs[i].text, sizeof all - strlen(all) - 1);
        assert_string_equal(all, T[t].want);
        pv_free(v);
        hp_document_free(d);
    }
}

static int opt_is(const sm_opt *o, const char *value, const char *label, unsigned flags, int index) {
    return o->vlen == strlen(value) && memcmp(o->value, value, o->vlen) == 0 && o->llen == strlen(label)
        && memcmp(o->label, label, o->llen) == 0 && o->flags == flags && o->index == index;
}

/* Groups, disabled options, an empty value and the label attribute (HTML 4.10.10). */
static void test_select_options_with_groups(void **state) {
    (void)state;
    hp_document *doc = parse(
        "<form><select name=a><option value=''>Any</option>"
        "<optgroup label='Old' disabled><option value=x>X</option></optgroup>"
        "<optgroup label='New'><option>  Two  words </option><option value=z label='Zed' selected>zz</option></optgroup>"
        "</select><select name=b disabled><option value=q>Q</option></select></form>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *a = find_input(v, "a"), *b = find_input(v, "b");
    assert_non_null(a);
    assert_non_null(b);
    sm_opt o[8];
    assert_int_equal(sm_parse(a->select_opts, 0, o, 8), 6);
    assert_true(opt_is(&o[0], "", "Any", 0, 0));
    assert_true(opt_is(&o[1], "", "Old", SM_GROUP | SM_DISABLED, -1));
    assert_true(opt_is(&o[2], "x", "X", SM_IN_GROUP | SM_DISABLED, 1));
    assert_true(opt_is(&o[3], "", "New", SM_GROUP, -1));
    assert_true(opt_is(&o[4], "Two words", "Two words", SM_IN_GROUP, 2));
    assert_true(opt_is(&o[5], "z", "Zed", SM_IN_GROUP | SM_SELECTED, 3));
    assert_string_equal(a->value, "Zed");
    assert_int_equal(sm_parse(b->select_opts, 0, o, 8), 1);
    assert_true(opt_is(&o[0], "q", "Q", SM_DISABLED, 0));
    pv_free(v);
    hp_document_free(doc);
}

/* `height:100%` of an auto-height block is `auto` (CSS 2.1 10.5), never the height attribute. */
static void test_build_percent_height_beats_the_attribute(void **state) {
    (void)state;
    hp_document *doc = parse("<style>img{width:100%;height:100%}.h{height:70px}</style><body>"
                             "<div><img src=\"https://e.example/a.png\" width=100 height=100></div>"
                             "<div class=h><img src=\"https://e.example/b.png\" width=100 height=100></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    const pv_run *a = find_image(v, "https://e.example/a.png"), *b = find_image(v, "https://e.example/b.png");
    assert_non_null(a);
    assert_non_null(b);
    assert_int_equal(a->img_h_css, 0);
    assert_int_equal(b->img_h_css, 1);
    assert_int_equal(b->img_h, 70);
    pv_free(v);
    hp_document_free(doc);
}

static void test_build_clear_of_a_flex_container_has_a_box(void **state) {
    (void)state;
    hp_document *doc = parse("<body><p style=\"float:left\">f</p>"
                             "<div style=\"clear:both;display:flex\"><p>one</p><p>two</p></div></body>");
    pv_view *v = NULL;
    assert_int_equal(pv_build(doc, &v), PV_OK);
    int found = 0;
    for (size_t i = 0; i < pv_box_count(v); ++i) found |= pv_box_at(v, i)->clear == CSS_CLEAR_BOTH;
    assert_true(found);
    pv_free(v);
    hp_document_free(doc);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_select_options_with_groups),
        cmocka_unit_test(test_color_scheme_dark),
        cmocka_unit_test(test_row_padding_does_not_apply),
        cmocka_unit_test(test_table_cell_inside_a_td_is_not_of_the_outer_table),
        cmocka_unit_test(test_lone_table_cell_stays_in_its_flex_item),
        cmocka_unit_test(test_viewport_height_reaches_the_cascade),
        cmocka_unit_test(test_collect_css_drops_identical_earlier_style),
        cmocka_unit_test(test_new_is_empty),
        cmocka_unit_test(test_append_copies_fields),
        cmocka_unit_test(test_append_image_copies_fields),
        cmocka_unit_test(test_append_image_null_args),
        cmocka_unit_test(test_build_media_controls),
        cmocka_unit_test(test_append_video_copies_fields),
        cmocka_unit_test(test_append_video_no_poster),
        cmocka_unit_test(test_append_video_null_args),
        cmocka_unit_test(test_build_video_with_source),
        cmocka_unit_test(test_build_video_uses_source_child),
        cmocka_unit_test(test_build_video_source_type_preference),
        cmocka_unit_test(test_build_video_fallback_suppressed),
        cmocka_unit_test(test_build_video_without_src_ignored),
        cmocka_unit_test(test_build_audio_as_video_kind),
        cmocka_unit_test(test_build_iframe_emits_navigable_link),
        cmocka_unit_test(test_build_iframe_without_src_ignored),
        cmocka_unit_test(test_build_iframe_display_none_hidden),
        cmocka_unit_test(test_hidden_input_keeps_block_break),
        cmocka_unit_test(test_oof_before_text_not_left_on_host_box),
        cmocka_unit_test(test_inline_block_before_text_rides_run_only),
        cmocka_unit_test(test_sized_inline_block_gets_box),
        cmocka_unit_test(test_abs_after_box_emitted_once),
        cmocka_unit_test(test_pseudo_text_uses_its_own_font_family),
        cmocka_unit_test(test_build_live_iframe_is_a_sized_replaced_run),
        cmocka_unit_test(test_append_transcodes_latin1),
        cmocka_unit_test(test_append_transcodes_word),
        cmocka_unit_test(test_append_transcodes_cp1252_quotes),
        cmocka_unit_test(test_append_undefined_cp1252_is_qmark),
        cmocka_unit_test(test_append_valid_utf8_passthrough),
        cmocka_unit_test(test_append_null_args),
        cmocka_unit_test(test_free_null_and_double),
        cmocka_unit_test(test_build_null_args),
        cmocka_unit_test(test_build_plain_text),
        cmocka_unit_test(test_build_heading_level),
        cmocka_unit_test(test_build_inline_emphasis),
        cmocka_unit_test(test_build_unordered_list),
        cmocka_unit_test(test_build_ordered_and_nested_list),
        cmocka_unit_test(test_build_table_grid),
        cmocka_unit_test(test_build_table_intercell_whitespace_dropped),
        cmocka_unit_test(test_build_table_inline_whitespace_kept),
        cmocka_unit_test(test_build_table_cell_keeps_its_runs),
        cmocka_unit_test(test_build_collected_text_skips_style_and_script),
        cmocka_unit_test(test_links_to_a_new_window),
        cmocka_unit_test(test_links_that_hide_their_source),
        cmocka_unit_test(test_build_multilink_table_flows_links),
        cmocka_unit_test(test_build_table_cellspacing_cellpadding),
        cmocka_unit_test(test_build_single_link_cell_collected_as_link),
        cmocka_unit_test(test_build_bgcolor_attr_fallback),
        cmocka_unit_test(test_build_nested_table_not_flattened),
        cmocka_unit_test(test_build_link_with_href),
        cmocka_unit_test(test_build_block_break_between_paragraphs),
        cmocka_unit_test(test_build_skips_script_and_style),
        cmocka_unit_test(test_build_inline_link_no_break_within_paragraph),
        cmocka_unit_test(test_build_image_with_dims),
        cmocka_unit_test(test_build_image_unknown_dims),
        cmocka_unit_test(test_build_image_px_and_tracking_dims),
        cmocka_unit_test(test_build_svg_css_size),
        cmocka_unit_test(test_build_svg_own_box),
        cmocka_unit_test(test_build_replaced_vertical_align),
        cmocka_unit_test(test_build_valign_stays_off_layout_items),
        cmocka_unit_test(test_build_inline_text_shifts),
        cmocka_unit_test(test_build_line_height_normal_stops_inheritance),
        cmocka_unit_test(test_build_border_none_has_no_width),
        cmocka_unit_test(test_build_zero_width_is_a_width),
        cmocka_unit_test(test_build_svg_percent_width),
        cmocka_unit_test(test_build_ua_mono_and_italic_tags),
        cmocka_unit_test(test_build_generic_mono_default_size),
        cmocka_unit_test(test_build_pre_lines_are_one_block),
        cmocka_unit_test(test_build_pre_inherited_by_child_blocks),
        cmocka_unit_test(test_build_space_after_leading_float_img_dropped),
        cmocka_unit_test(test_build_bg_inline_flag),
        cmocka_unit_test(test_build_oof_inline_static_flag),
        cmocka_unit_test(test_build_holds_floats_flag),
        cmocka_unit_test(test_build_clear_of_empty_elements),
        cmocka_unit_test(test_build_long_class_list_trailing_space),
        cmocka_unit_test(test_build_replaced_display),
        cmocka_unit_test(test_build_clear_of_before),
        cmocka_unit_test(test_oof_region_blocks_break),
        cmocka_unit_test(test_style_media_gates),
        cmocka_unit_test(test_build_width_from_aspect_ratio),
        cmocka_unit_test(test_build_zero_width_takes_min_width),
        cmocka_unit_test(test_build_img_css_auto_beats_attributes),
        cmocka_unit_test(test_build_pre_trailing_newline_breaks),
        cmocka_unit_test(test_build_svg_fill_current_color_takes_text_color),
        cmocka_unit_test(test_svg_without_viewbox_knows_its_used_size),
        cmocka_unit_test(test_build_svg_fills_narrow_ancestor),
        cmocka_unit_test(test_build_svg_fills_border_box_ancestor),
        cmocka_unit_test(test_build_svg_no_ancestor_width_unset),
        cmocka_unit_test(test_build_float_width_from_float_element),
        cmocka_unit_test(test_build_float_widthless_stays_unset),
        cmocka_unit_test(test_build_image_css_size_overrides_attr),
        cmocka_unit_test(test_build_image_auto_size_keeps_attr),
        cmocka_unit_test(test_build_empty_flex_grow_spacer),
        cmocka_unit_test(test_build_image_in_skipped_subtree_ignored),
        cmocka_unit_test(test_build_noscript_shown_when_js_off),
        cmocka_unit_test(test_build_noscript_hidden_when_js_on),
        cmocka_unit_test(test_build_image_without_src_ignored),
        cmocka_unit_test(test_build_image_without_src_alt_emits_broken),
        cmocka_unit_test(test_build_image_without_src_dims_emit_broken),
        cmocka_unit_test(test_build_image_srcset_fallback_when_no_src),
        cmocka_unit_test(test_build_image_plain_src_wins_over_srcset),
        cmocka_unit_test(test_build_image_srcset_single_no_descriptor),
        cmocka_unit_test(test_build_image_srcset_data_url_not_truncated_at_comma),
        cmocka_unit_test(test_build_image_no_src_and_no_srcset_ignored),
        cmocka_unit_test(test_build_empty_document),
        cmocka_unit_test(test_set_color_model),
        cmocka_unit_test(test_build_author_color),
        cmocka_unit_test(test_build_combinator_selectors),
        cmocka_unit_test(test_gradient_text_runs),
        cmocka_unit_test(test_text_fill_color_runs),
        cmocka_unit_test(test_bgclip_text_solid_color_runs),
        cmocka_unit_test(test_build_flex_container),
        cmocka_unit_test(test_build_flex_item_values),
        cmocka_unit_test(test_build_anon_row_word_space_gap),
        cmocka_unit_test(test_build_live_uses_resolver_ids),
        cmocka_unit_test(test_build_anon_inline_block_row_wraps),
        cmocka_unit_test(test_build_current_color_background_has_initial),
        cmocka_unit_test(test_named_area_of_a_nested_container),
        cmocka_unit_test(test_bare_table_cells_share_a_row),
        cmocka_unit_test(test_build_block_control_keeps_its_size),
        cmocka_unit_test(test_build_inline_flex_is_inline_level),
        cmocka_unit_test(test_build_container_registry_holds_a_real_page),
        cmocka_unit_test(test_build_box_registry_holds_2000_boxes),
        cmocka_unit_test(test_build_lone_float_container_is_row_item),
        cmocka_unit_test(test_build_flex_wrap_align_row_gap),
        cmocka_unit_test(test_build_float_threading),
        cmocka_unit_test(test_build_float_outermost_founder),
        cmocka_unit_test(test_build_oof_image_carries_block_id),
        cmocka_unit_test(test_build_oof_video_leaves_flow),
        cmocka_unit_test(test_build_hbox_margin_above_container_merges),
        cmocka_unit_test(test_build_hbox_container_width_never_seeds_items),
        cmocka_unit_test(test_build_absolute_inside_float_escapes),
        cmocka_unit_test(test_build_flex_anchor_is_its_own_block),
        cmocka_unit_test(test_build_heading_em_uses_ua_heading_size),
        cmocka_unit_test(test_build_flex_whitespace_not_item),
        cmocka_unit_test(test_build_interblock_whitespace_not_emitted),
        cmocka_unit_test(test_build_inline_whitespace_kept),
        cmocka_unit_test(test_build_cont_item_identity),
        cmocka_unit_test(test_build_display_contents),
        cmocka_unit_test(test_build_closed_dialog_hidden),
        cmocka_unit_test(test_build_display_inherit_contents),
        cmocka_unit_test(test_build_table_cells_distinct_items),
        cmocka_unit_test(test_build_table_colspan_rowspan),
        cmocka_unit_test(test_build_rowspan_moves_later_rows),
        cmocka_unit_test(test_build_row_background_shows_in_its_cells),
        cmocka_unit_test(test_build_sibling_combinator_on_an_ancestor),
        cmocka_unit_test(test_build_cell_inline_styles_and_th_align),
        cmocka_unit_test(test_build_table_rich_cell_is_grid_item),
        cmocka_unit_test(test_build_table_cellless_display_table_is_not_nested),
        cmocka_unit_test(test_build_grid_container),
        cmocka_unit_test(test_build_grid_autofill_marker),
        cmocka_unit_test(test_build_fontface_hash),
        cmocka_unit_test(test_build_font_family_one_property),
        cmocka_unit_test(test_build_font_list_inherits),
        cmocka_unit_test(test_build_long_class_attribute_keeps_classes),
        cmocka_unit_test(test_root_insets),
        cmocka_unit_test(test_build_inline_block_row_alignment),
        cmocka_unit_test(test_build_input_own_box_and_placeholder),
        cmocka_unit_test(test_build_float_ignored_in_flex_item),
        cmocka_unit_test(test_build_input_keeps_ua_field_background),
        cmocka_unit_test(test_build_input_bare_chrome),
        cmocka_unit_test(test_build_img_loading_lazy_is_recorded),
        cmocka_unit_test(test_build_inline_block_row_ignores_oof_child),
        cmocka_unit_test(test_build_intrinsic_width_flag),
        cmocka_unit_test(test_svg_append_root_attrs),
        cmocka_unit_test(test_build_svg_css_stroke_inherited),
        cmocka_unit_test(test_build_svg_percent_height_definite),
        cmocka_unit_test(test_build_lone_rich_table_cell_once),
        cmocka_unit_test(test_build_svg_descendant_css_paint),
        cmocka_unit_test(test_build_text_balance_inherits),
        cmocka_unit_test(test_build_user_select),
        cmocka_unit_test(test_build_root_element_style_inherits),
        cmocka_unit_test(test_build_root_font_size_is_overridable),
        cmocka_unit_test(test_build_abs_child_is_not_a_flex_item),
        cmocka_unit_test(test_build_abs_run_carries_no_block_break),
        cmocka_unit_test(test_build_oof_flag_via_cascade),
        cmocka_unit_test(test_build_oof_flag_badges_idiom),
        cmocka_unit_test(test_build_flex_container_from_sheet),
        cmocka_unit_test(test_build_grid_columns_from_sheet),
        cmocka_unit_test(test_build_container_sheet_inline_cascade),
        cmocka_unit_test(test_container_defaults),
        cmocka_unit_test(test_build_box_wrapper_centering_from_sheet),
        cmocka_unit_test(test_build_box_leaf_inline),
        cmocka_unit_test(test_quirk_margins),
        cmocka_unit_test(test_box_defaults_and_setter),
        cmocka_unit_test(test_build_boxdeco_border_padding),
        cmocka_unit_test(test_build_boxdeco_h_margin_alone_creates_box),
        cmocka_unit_test(test_build_boxdeco_h_margin_zero_auto_no_box),
        cmocka_unit_test(test_build_boxdeco_fit_content_height_is_auto),
        cmocka_unit_test(test_build_abs_height_pct_uses_padding_box),
        cmocka_unit_test(test_build_boxdef_carries_node_id),
        cmocka_unit_test(test_build_boxdeco_min_content_height_is_auto),
        cmocka_unit_test(test_build_empty_box_gets_run_and_box),
        cmocka_unit_test(test_empty_oof_button_keeps_blanks_collapsed),
        cmocka_unit_test(test_hidden_controls_and_empty_button),
        cmocka_unit_test(test_build_zero_padding_is_not_a_box),
        cmocka_unit_test(test_build_flow_table_row_is_one_block),
        cmocka_unit_test(test_build_boxdeco_shadow_outline),
        cmocka_unit_test(test_build_boxdeco_visibility_overflow_cursor),
        cmocka_unit_test(test_build_cursor_alone_triggers_box),
        cmocka_unit_test(test_build_text_ext_2026_07_10_batch),
        cmocka_unit_test(test_build_boxdeco_dims_alone_trigger_box),
        cmocka_unit_test(test_build_text_overflow_and_word_break),
        cmocka_unit_test(test_build_visibility_inherits_and_overrides),
        cmocka_unit_test(test_build_boxdeco_defaults_no_box),
        cmocka_unit_test(test_build_boxdeco_sibling_blocks_distinct_ids),
        cmocka_unit_test(test_build_boxdeco_shared_id_within_block),
        cmocka_unit_test(test_build_box_tree_nested),
        cmocka_unit_test(test_build_box_tree_textless_wrapper),
        cmocka_unit_test(test_build_frame_with_only_oof_content_keeps_box),
        cmocka_unit_test(test_build_sourceless_video_keeps_its_box),
        cmocka_unit_test(test_build_box_tree_empty_no_box),
        cmocka_unit_test(test_build_search_form_get),
        cmocka_unit_test(test_build_form_post_and_hidden),
        cmocka_unit_test(test_build_textarea_value),
        cmocka_unit_test(test_button_icon_invents_no_label),
        cmocka_unit_test(test_input_button_label_from_value_attribute),
        cmocka_unit_test(test_tag_emphasis_beats_inherited_weight),
        cmocka_unit_test(test_body_overflow_goes_to_viewport),
        cmocka_unit_test(test_decoration_stops_at_atoms),
        cmocka_unit_test(test_srcless_image_keeps_percent_box),
        cmocka_unit_test(test_control_text_style),
        cmocka_unit_test(test_button_content_flows),
        cmocka_unit_test(test_button_submit_proxy),
        cmocka_unit_test(test_button_ua_face_loses_to_author),
        cmocka_unit_test(test_phrasing_ua_faces),
        cmocka_unit_test(test_link_color_inherit),
        cmocka_unit_test(test_pct_padding_generates_box),
        cmocka_unit_test(test_before_box_on_empty_element),
        cmocka_unit_test(test_counters_number_sections_in_document_order),
        cmocka_unit_test(test_counters_mediawiki_counter_set_sections),
        cmocka_unit_test(test_float_pct_width_resolves_once),
        cmocka_unit_test(test_before_takes_its_own_style_and_inline_box),
        cmocka_unit_test(test_counters_nested_scope_joins_and_unwinds),
        cmocka_unit_test(test_before_in_heading_shares_the_line),
        cmocka_unit_test(test_checked_boolean_attribute_is_detected),
        cmocka_unit_test(test_before_box_before_text),
        cmocka_unit_test(test_before_box_of_hidden_only_host_emitted_once),
        cmocka_unit_test(test_mask_reaches_the_box),
        cmocka_unit_test(test_body_background_propagates_to_canvas),
        cmocka_unit_test(test_root_scroll_behavior),
        cmocka_unit_test(test_before_box_on_host_with_only_element_children),
        cmocka_unit_test(test_pseudo_display_none_generates_nothing),
        cmocka_unit_test(test_pseudo_of_an_element_only_host),
        cmocka_unit_test(test_inline_pseudo_flows_in_its_line),
        cmocka_unit_test(test_flex_column_blockifies_inline_items),
        cmocka_unit_test(test_pseudo_content_inherits_color),
        cmocka_unit_test(test_after_content_stays_in_flex_item),
        cmocka_unit_test(test_after_box_on_empty_element),
        cmocka_unit_test(test_build_select_shows_selected_option),
        cmocka_unit_test(test_build_select_last_selected_wins),
        cmocka_unit_test(test_build_select_defaults_to_first_option),
        cmocka_unit_test(test_build_control_without_form),
        cmocka_unit_test(test_build_two_forms_distinct_groups),
        cmocka_unit_test(test_build_style_sheet_color),
        cmocka_unit_test(test_build_style_cache_distinct_siblings),
        cmocka_unit_test(test_build_attr_selectors_and_important),
        cmocka_unit_test(test_style_path_matches_uncached_chain),
        cmocka_unit_test(test_build_pseudo_classes_and_siblings),
        cmocka_unit_test(test_build_of_type_on_sibling),
        cmocka_unit_test(test_build_table_cell_author_styles),
        cmocka_unit_test(test_build_prefers_color_scheme),
        cmocka_unit_test(test_build_text_align_and_font_size),
        cmocka_unit_test(test_build_line_height),
        cmocka_unit_test(test_build_text_decoration),
        cmocka_unit_test(test_build_css_bold_and_inline_wins),
        cmocka_unit_test(test_build_heading_own_relative_size_replaces_ua),
        cmocka_unit_test(test_build_component_custom_props),
        cmocka_unit_test(test_build_flex_anchor_generates_box),
        cmocka_unit_test(test_build_display_none_hidden),
        cmocka_unit_test(test_build_display_none_hides_images),
        cmocka_unit_test(test_build_styled_external_css),
        cmocka_unit_test(test_author_list_padding_replaces_ua_indent),
        cmocka_unit_test(test_before_rides_float_and_container),
        cmocka_unit_test(test_inline_level_tag_list_stays_in_line),
        cmocka_unit_test(test_marker_only_for_list_item_display),
        cmocka_unit_test(test_default_flex_column_flows_as_block),
        cmocka_unit_test(test_block_inside_inline_block_in_line),
        cmocka_unit_test(test_block_column_gap_becomes_item_margin),
        cmocka_unit_test(test_pseudo_before_on_empty),
        cmocka_unit_test(test_pseudo_before_on_element_with_children),
        cmocka_unit_test(test_pseudo_after_on_element_with_children),
        cmocka_unit_test(test_pseudo_both_before_and_after),
        cmocka_unit_test(test_pseudo_before_on_textless_inline),
        cmocka_unit_test(test_pseudo_before_on_textless_subtree),
        cmocka_unit_test(test_pseudo_before_escape_end_to_end),
        cmocka_unit_test(test_pseudo_after_on_whitespace_only_fires_once),
        cmocka_unit_test(test_pseudo_before_fires_with_nested_text),
        cmocka_unit_test(test_pseudo_background_current_color),
        cmocka_unit_test(test_pseudo_no_content_no_run),
        cmocka_unit_test(test_build_reader_skips_boilerplate),
        cmocka_unit_test(test_set_node_id_model),
        cmocka_unit_test(test_build_node_id_matches_dom_index),
        cmocka_unit_test(test_set_text_style_model),
        cmocka_unit_test(test_build_pointer_events_on_box),
        cmocka_unit_test(test_build_content_visibility_hidden_folds),
        cmocka_unit_test(test_build_image_rendering_inherited),
        cmocka_unit_test(test_build_caret_color_inherited),
        cmocka_unit_test(test_grid_line_placement_plain_item),
        cmocka_unit_test(test_grid_line_names_reach_the_run),
        cmocka_unit_test(test_grid_line_placement_nested_container_item),
        cmocka_unit_test(test_table_container_links_to_enclosing_grid),
        cmocka_unit_test(test_block_table_keeps_grid_and_links_to_container),
        cmocka_unit_test(test_box_min_width_zero_is_declared),
        cmocka_unit_test(test_flex_item_inline_is_blockified),
        cmocka_unit_test(test_br_opening_line_is_empty_line),
        cmocka_unit_test(test_br_continuation_flag),
        cmocka_unit_test(test_block_node_identity),
        cmocka_unit_test(test_float_inner_blocks_keep_breaks),
        cmocka_unit_test(test_hidden_attribute_is_display_none),
        cmocka_unit_test(test_build_pct_height_under_aspect_parent_reaches_layout),
        cmocka_unit_test(test_build_pct_height_under_definite_auto_parent),
        cmocka_unit_test(test_build_cached_reuses_sheet_and_tracks_root_attributes),
        cmocka_unit_test(test_build_quotation_marks),
        cmocka_unit_test(test_build_blank_nodes_of_a_heading),
        cmocka_unit_test(test_build_percent_height_beats_the_attribute),
        cmocka_unit_test(test_build_clear_of_a_flex_container_has_a_box),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
