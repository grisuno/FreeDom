/*
 * test_flex_layout — CMocka suite for the pure flexbox/grid solver.
 *
 * Covers grow (equal and weighted), shrink (equal and with min-clamp freezing),
 * gap, every justify-content mode, the negative-field clamping, the equal-column
 * grid solver and row-major cell placement, the fail-closed edges (NULL, range,
 * no-op n/ncols == 0) and the name helper.
 */

#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <cmocka.h>

#include "flex_layout.h"

static int dbl_eq(double a, double b) {
    double d = a - b;
    return d < 1e-6 && d > -1e-6;
}

static void assert_item(fx_result r, double pos, double size) {
    assert_true(dbl_eq(r.pos, pos));
    assert_true(dbl_eq(r.size, size));
}

static void test_grow_equal(void **state) {
    (void)state;
    fx_item it[2] = { { 100, 1, 1, 0, 0 }, { 100, 1, 1, 0, 0 } };
    fx_result out[2];
    assert_int_equal(fx_flex_line(it, 2, 300, 0, FX_JUSTIFY_START, out), FX_OK);
    assert_item(out[0], 0.0, 150.0);
    assert_item(out[1], 150.0, 150.0);
}

static void test_grow_weighted(void **state) {
    (void)state;
    fx_item it[2] = { { 100, 1, 1, 0, 0 }, { 100, 3, 1, 0, 0 } };
    fx_result out[2];
    assert_int_equal(fx_flex_line(it, 2, 300, 0, FX_JUSTIFY_START, out), FX_OK);
    assert_item(out[0], 0.0, 125.0);
    assert_item(out[1], 125.0, 175.0);
}

static void test_shrink_equal(void **state) {
    (void)state;
    fx_item it[2] = { { 200, 1, 1, 0, 0 }, { 200, 1, 1, 0, 0 } };
    fx_result out[2];
    assert_int_equal(fx_flex_line(it, 2, 300, 0, FX_JUSTIFY_START, out), FX_OK);
    assert_item(out[0], 0.0, 150.0);
    assert_item(out[1], 150.0, 150.0);
}

static void test_shrink_with_min_clamp(void **state) {
    (void)state;
    /* item0 cannot shrink below 180; it freezes and item1 absorbs the rest. */
    fx_item it[2] = { { 200, 1, 1, 180, 0 }, { 200, 1, 1, 0, 0 } };
    fx_result out[2];
    assert_int_equal(fx_flex_line(it, 2, 300, 0, FX_JUSTIFY_START, out), FX_OK);
    assert_item(out[0], 0.0, 180.0);
    assert_item(out[1], 180.0, 120.0);
}

static void test_gap_start(void **state) {
    (void)state;
    fx_item it[2] = { { 100, 0, 1, 0, 0 }, { 100, 0, 1, 0, 0 } };
    fx_result out[2];
    assert_int_equal(fx_flex_line(it, 2, 300, 20, FX_JUSTIFY_START, out), FX_OK);
    assert_item(out[0], 0.0, 100.0);
    assert_item(out[1], 120.0, 100.0);
}

static void test_justify_center(void **state) {
    (void)state;
    fx_item it[2] = { { 100, 0, 1, 0, 0 }, { 100, 0, 1, 0, 0 } };
    fx_result out[2];
    assert_int_equal(fx_flex_line(it, 2, 300, 20, FX_JUSTIFY_CENTER, out), FX_OK);
    assert_item(out[0], 40.0, 100.0);
    assert_item(out[1], 160.0, 100.0);
}

static void test_justify_end(void **state) {
    (void)state;
    fx_item it[2] = { { 100, 0, 1, 0, 0 }, { 100, 0, 1, 0, 0 } };
    fx_result out[2];
    assert_int_equal(fx_flex_line(it, 2, 300, 20, FX_JUSTIFY_END, out), FX_OK);
    assert_item(out[0], 80.0, 100.0);
    assert_item(out[1], 200.0, 100.0);
}

static void test_justify_space_between(void **state) {
    (void)state;
    fx_item it[2] = { { 100, 0, 1, 0, 0 }, { 100, 0, 1, 0, 0 } };
    fx_result out[2];
    assert_int_equal(fx_flex_line(it, 2, 300, 0, FX_JUSTIFY_SPACE_BETWEEN, out), FX_OK);
    assert_item(out[0], 0.0, 100.0);
    assert_item(out[1], 200.0, 100.0);
}

static void test_justify_space_around(void **state) {
    (void)state;
    fx_item it[2] = { { 100, 0, 1, 0, 0 }, { 100, 0, 1, 0, 0 } };
    fx_result out[2];
    assert_int_equal(fx_flex_line(it, 2, 300, 0, FX_JUSTIFY_SPACE_AROUND, out), FX_OK);
    assert_item(out[0], 25.0, 100.0);
    assert_item(out[1], 175.0, 100.0);
}

static void test_justify_space_evenly(void **state) {
    (void)state;
    fx_item it[3] = { { 50, 0, 1, 0, 0 }, { 50, 0, 1, 0, 0 }, { 50, 0, 1, 0, 0 } };
    fx_result out[3];
    assert_int_equal(fx_flex_line(it, 3, 300, 0, FX_JUSTIFY_SPACE_EVENLY, out), FX_OK);
    assert_item(out[0], 37.5, 50.0);
    assert_item(out[1], 125.0, 50.0);
    assert_item(out[2], 212.5, 50.0);
}

static void test_space_between_single_item_is_start(void **state) {
    (void)state;
    fx_item it[1] = { { 100, 0, 1, 0, 0 } };
    fx_result out[1];
    assert_int_equal(fx_flex_line(it, 1, 300, 0, FX_JUSTIFY_SPACE_BETWEEN, out), FX_OK);
    assert_item(out[0], 0.0, 100.0);  /* no divide-by-zero, behaves like start */
}

static void test_negative_fields_clamped(void **state) {
    (void)state;
    /* negative grow on item0 -> treated as 0, so only item1 grows. */
    fx_item it[2] = { { 100, -1, 0, 0, 0 }, { 100, 1, 0, 0, 0 } };
    fx_result out[2];
    assert_int_equal(fx_flex_line(it, 2, 300, 0, FX_JUSTIFY_START, out), FX_OK);
    assert_item(out[0], 0.0, 100.0);
    assert_item(out[1], 100.0, 200.0);
}

/* repeat(auto-fill, minmax(min, max)): fit of min-wide tracks (2026-10-09). */
/* Given `grid-auto-flow: column` with no explicit rows, then every item gets its own
 * (implicit) column, never fewer than the template declared; any other flow, or
 * explicit rows, keeps the declared count. A hostile item count is clamped. */
static void test_grid_column_count_for_column_flow(void **state) {
    (void)state;
    assert_int_equal(fx_grid_column_count(2 /* column */, 1, 0, 3), 3);
    assert_int_equal(fx_grid_column_count(2, 0, 0, 5), 5);
    assert_int_equal(fx_grid_column_count(1 /* row */, 1, 0, 3), 1);
    assert_int_equal(fx_grid_column_count(0 /* unset */, 4, 0, 9), 4);
    assert_int_equal(fx_grid_column_count(2, 1, 2, 6), 3);
    assert_int_equal(fx_grid_column_count(2, 3, 0, 2), 3);
    assert_int_equal(fx_grid_column_count(2, 1, 0, 0), 1);
    assert_int_equal(fx_grid_column_count(2, 1, 0, 100000), (int)FX_GRID_COLS_MAX);
    assert_int_equal(fx_grid_column_count(2, -7, 0, 3), 3);
}

static void test_autofill_count(void **state) {
    (void)state;
    assert_int_equal(fx_autofill_count(1000.0, 10.0, 224.0), 4);
    assert_int_equal(fx_autofill_count(1000.0, 10.0, 2000.0), 1);
    assert_int_equal(fx_autofill_count(0.0, 10.0, 224.0), 1);
    assert_int_equal(fx_autofill_count(1000.0, 0.0, 250.0), 4);
    assert_int_equal(fx_autofill_count(1000.0, 10.0, 0.0), 1);
    assert_int_equal(fx_autofill_count(100000.0, 0.0, 1.0), FX_MAX_ITEMS);
}

static void test_flex_zero_items_is_noop(void **state) {
    (void)state;
    assert_int_equal(fx_flex_line(NULL, 0, 300, 0, FX_JUSTIFY_START, NULL), FX_OK);
}

static void test_flex_errors(void **state) {
    (void)state;
    fx_item it[2] = { { 100, 0, 1, 0, 0 }, { 100, 0, 1, 0, 0 } };
    fx_result out[2];
    assert_int_equal(fx_flex_line(NULL, 2, 300, 0, FX_JUSTIFY_START, out), FX_ERR_NULL_ARG);
    assert_int_equal(fx_flex_line(it, 2, 300, 0, FX_JUSTIFY_START, NULL), FX_ERR_NULL_ARG);
    assert_int_equal(fx_flex_line(it, 2, -1, 0, FX_JUSTIFY_START, out), FX_ERR_RANGE);
    assert_int_equal(fx_flex_line(it, 2, 300, -1, FX_JUSTIFY_START, out), FX_ERR_RANGE);
    assert_int_equal(fx_flex_line(it, (size_t)FX_MAX_ITEMS + 1, 300, 0, FX_JUSTIFY_START, out),
                     FX_ERR_RANGE);
}

static void test_grid_columns(void **state) {
    (void)state;
    double x[3], w[3];
    assert_int_equal(fx_grid_columns(320, 3, 10, x, w), FX_OK);
    assert_true(dbl_eq(w[0], 100.0));
    assert_true(dbl_eq(w[1], 100.0));
    assert_true(dbl_eq(w[2], 100.0));
    assert_true(dbl_eq(x[0], 0.0));
    assert_true(dbl_eq(x[1], 110.0));
    assert_true(dbl_eq(x[2], 220.0));
}

static void test_grid_columns_too_narrow_clamps_to_zero(void **state) {
    (void)state;
    double x[4], w[4];
    assert_int_equal(fx_grid_columns(10, 4, 20, x, w), FX_OK);
    for (int i = 0; i < 4; ++i) assert_true(w[i] >= 0.0);  /* never negative */
}

static void test_grid_columns_edges(void **state) {
    (void)state;
    double x[2], w[2];
    assert_int_equal(fx_grid_columns(320, 0, 10, NULL, NULL), FX_OK);  /* no-op */
    assert_int_equal(fx_grid_columns(-1, 2, 10, x, w), FX_ERR_RANGE);
    assert_int_equal(fx_grid_columns(320, 2, -1, x, w), FX_ERR_RANGE);
    assert_int_equal(fx_grid_columns(320, (size_t)FX_MAX_ITEMS + 1, 10, x, w), FX_ERR_RANGE);
    assert_int_equal(fx_grid_columns(320, 2, 10, NULL, w), FX_ERR_NULL_ARG);
}

static void test_grid_cell(void **state) {
    (void)state;
    size_t r, c;
    fx_grid_cell(0, 3, &r, &c); assert_int_equal(r, 0); assert_int_equal(c, 0);
    fx_grid_cell(7, 3, &r, &c); assert_int_equal(r, 2); assert_int_equal(c, 1);
    fx_grid_cell(5, 5, &r, &c); assert_int_equal(r, 1); assert_int_equal(c, 0);
    fx_grid_cell(3, 0, &r, &c); assert_int_equal(r, 0); assert_int_equal(c, 0); /* no div by zero */
}

/* --- weighted tracks + column spans (2026-07-11) --- */

static void test_grid_weighted_fr(void **state) {
    (void)state;
    /* 2fr 1fr 1fr over 400px, no gap -> 200/100/100 */
    int track[3] = { -200, -100, -100 };
    double x[3], w[3];
    assert_int_equal(fx_grid_columns_weighted(400, 3, 0, track, 3, x, w), FX_OK);
    assert_true(dbl_eq(w[0], 200.0)); assert_true(dbl_eq(w[1], 100.0));
    assert_true(dbl_eq(w[2], 100.0));
    assert_true(dbl_eq(x[0], 0.0)); assert_true(dbl_eq(x[1], 200.0));
    assert_true(dbl_eq(x[2], 300.0));
}

static void test_grid_weighted_fixed_px_reserved_first(void **state) {
    (void)state;
    /* 100px 1fr 1fr over 400px with gap 10: fixed 100 first, gaps 20,
     * remaining 280 split 140/140 */
    int track[3] = { 100, -100, -100 };
    double x[3], w[3];
    assert_int_equal(fx_grid_columns_weighted(400, 3, 10, track, 3, x, w), FX_OK);
    assert_true(dbl_eq(w[0], 100.0)); assert_true(dbl_eq(w[1], 140.0));
    assert_true(dbl_eq(w[2], 140.0));
    assert_true(dbl_eq(x[1], 110.0)); assert_true(dbl_eq(x[2], 260.0));
}

static void test_grid_weighted_all_auto_matches_equal(void **state) {
    (void)state;
    /* auto tracks (0) and a NULL track array must be byte-identical to
     * fx_grid_columns */
    int track[2] = { 0, 0 };
    double x[2], w[2], ex[2], ew[2];
    assert_int_equal(fx_grid_columns(305, 2, 5, ex, ew), FX_OK);
    assert_int_equal(fx_grid_columns_weighted(305, 2, 5, track, 2, x, w), FX_OK);
    assert_true(dbl_eq(w[0], ew[0])); assert_true(dbl_eq(x[1], ex[1]));
    assert_int_equal(fx_grid_columns_weighted(305, 2, 5, NULL, 0, x, w), FX_OK);
    assert_true(dbl_eq(w[1], ew[1])); assert_true(dbl_eq(x[0], ex[0]));
}

static void test_grid_weighted_fixed_overflow_zeroes_fr(void **state) {
    (void)state;
    /* fixed tracks larger than avail: fr tracks get 0, never negative */
    int track[2] = { 500, -100 };
    double x[2], w[2];
    assert_int_equal(fx_grid_columns_weighted(300, 2, 0, track, 2, x, w), FX_OK);
    assert_true(dbl_eq(w[0], 500.0));
    assert_true(dbl_eq(w[1], 0.0));
}

static void test_grid_weighted_errors(void **state) {
    (void)state;
    double x[2], w[2];
    int track[2] = { 0, 0 };
    assert_int_equal(fx_grid_columns_weighted(300, 0, 0, track, 2, x, w), FX_OK); /* no-op */
    assert_int_equal(fx_grid_columns_weighted(-1, 2, 0, track, 2, x, w), FX_ERR_RANGE);
    assert_int_equal(fx_grid_columns_weighted(300, 2, -1, track, 2, x, w), FX_ERR_RANGE);
    assert_int_equal(fx_grid_columns_weighted(300, 2, 0, track, 2, NULL, w), FX_ERR_NULL_ARG);
}

static void test_grid_place_span_basic(void **state) {
    (void)state;
    /* 3 columns; item0 spans 2 -> (0,0); item1 span 1 -> (0,2); item2 span 1 -> (1,0) */
    int span[3] = { 2, 1, 1 };
    size_t row[3], col[3];
    assert_int_equal(fx_grid_place_span(3, 3, span, NULL, NULL, NULL, row, col), FX_OK);
    assert_int_equal(row[0], 0); assert_int_equal(col[0], 0);
    assert_int_equal(row[1], 0); assert_int_equal(col[1], 2);
    assert_int_equal(row[2], 1); assert_int_equal(col[2], 0);
}

static void test_grid_place_span_wraps_when_it_does_not_fit(void **state) {
    (void)state;
    /* 3 columns; item0 span 1 -> (0,0); item1 span 3 does not fit after col 0 ->
     * jumps to (1,0); item2 -> (2,0) */
    int span[3] = { 1, 3, 1 };
    size_t row[3], col[3];
    assert_int_equal(fx_grid_place_span(3, 3, span, NULL, NULL, NULL, row, col), FX_OK);
    assert_int_equal(row[0], 0); assert_int_equal(col[0], 0);
    assert_int_equal(row[1], 1); assert_int_equal(col[1], 0);
    assert_int_equal(row[2], 2); assert_int_equal(col[2], 0);
}

static void test_grid_place_span_clamps_and_defaults(void **state) {
    (void)state;
    /* span > ncols clamps to ncols; span <= 0 and NULL spans mean 1 */
    int span[2] = { 9, 0 };
    size_t row[2], col[2];
    assert_int_equal(fx_grid_place_span(2, 3, span, NULL, NULL, NULL, row, col), FX_OK);
    assert_int_equal(row[0], 0); assert_int_equal(col[0], 0);
    assert_int_equal(row[1], 1); assert_int_equal(col[1], 0);
    assert_int_equal(fx_grid_place_span(2, 3, NULL, NULL, NULL, NULL, row, col), FX_OK);
    assert_int_equal(row[1], 0); assert_int_equal(col[1], 1);
    /* fail-closed edges */
    assert_int_equal(fx_grid_place_span(0, 3, NULL, NULL, NULL, NULL, NULL, NULL), FX_OK);   /* no-op */
    assert_int_equal(fx_grid_place_span(2, 0, span, NULL, NULL, NULL, row, col), FX_ERR_RANGE);
    assert_int_equal(fx_grid_place_span(2, 3, span, NULL, NULL, NULL, NULL, col), FX_ERR_NULL_ARG);
}

static void test_grid_place_below_a_tall_named_item(void **state) {
    (void)state;
    /* `grid-area: 1 / 1 / span 4 / span 4` fills four rows of a four-column grid:
     * the automatic item goes to the fifth, a row index past the item count. */
    int span[2] = { 4, 1 }, rsp[2] = { 4, 1 };
    int frow[2] = { 0, -1 }, fcol[2] = { 0, -1 };
    size_t row[2], col[2];
    assert_int_equal(fx_grid_place_span(2, 4, span, rsp, frow, fcol, row, col), FX_OK);
    assert_int_equal(row[0], 0); assert_int_equal(col[0], 0);
    assert_int_equal(row[1], 4); assert_int_equal(col[1], 0);
    /* No free row at all fails closed instead of reading past the occupancy. */
    rsp[0] = (int)FX_MAX_ITEMS;
    assert_int_equal(fx_grid_place_span(2, 4, span, rsp, frow, fcol, row, col), FX_ERR_RANGE);
}

static void test_grid_place_rowspan(void **state) {
    (void)state;
    /* 3 cols x 4 items:
     * item0: rowspan 2 → (row=0,col=0), blocks col 0 of row 1
     * item1: span 1    → (row=0,col=1)
     * item2: rowspan 2 → (row=0,col=2), blocks col 2 of row 1
     * item3: span 1    → cursor at row 1, col 0 blocked, col 1 free → (row=1,col=1) */
    int span[4]      = { 1, 1, 1, 1 };
    int row_span[4]  = { 2, 1, 2, 1 };
    size_t row[4], col[4];
    assert_int_equal(fx_grid_place_span(4, 3, span, row_span, NULL, NULL, row, col), FX_OK);
    assert_int_equal(row[0], 0); assert_int_equal(col[0], 0);
    assert_int_equal(row[1], 0); assert_int_equal(col[1], 1);
    assert_int_equal(row[2], 0); assert_int_equal(col[2], 2);
    assert_int_equal(row[3], 1); assert_int_equal(col[3], 1);
}

static void test_float_pack_left(void **state) {
    (void)state;
    /* Two left floats pack from the left edge, separated by gap. */
    double w[2] = { 180.0, 400.0 };
    int side[2] = { 0, 0 };
    double x[2];
    assert_int_equal(fx_float_pack(w, side, 2, 712, 10, x), FX_OK);
    assert_true(dbl_eq(x[0], 0.0));
    assert_true(dbl_eq(x[1], 190.0));   /* 180 + 10 gap */
}

static void test_float_pack_left_and_right(void **state) {
    (void)state;
    /* A left main + a right sidebar: main hugs the left, sidebar hugs the right,
     * regardless of document order. */
    double w[2] = { 400.0, 180.0 };
    int side[2] = { 0, 1 };   /* item0 left, item1 right */
    double x[2];
    assert_int_equal(fx_float_pack(w, side, 2, 712, 0, x), FX_OK);
    assert_true(dbl_eq(x[0], 0.0));
    assert_true(dbl_eq(x[1], 532.0));   /* 712 - 180 */
}

static void test_float_pack_two_right(void **state) {
    (void)state;
    /* Two right floats: the first in document order sits furthest right. */
    double w[2] = { 100.0, 100.0 };
    int side[2] = { 1, 1 };
    double x[2];
    assert_int_equal(fx_float_pack(w, side, 2, 500, 10, x), FX_OK);
    assert_true(dbl_eq(x[0], 400.0));   /* 500 - 100 */
    assert_true(dbl_eq(x[1], 290.0));   /* 400 - 10 gap - 100 */
}

/* --- fx_float_pack_m: margin-aware float packing (spec/float.md §7c.2) --------
 *
 * CSS 2.1 §9.5 positions floats by their OUTER (margin) edges. A 320px rail with
 * margin-left:-320px has a ZERO-width outer box, so it still fits on the row
 * after a 100%-wide float, and its border renders one (signed) margin left of
 * its packed slot. Packing border widths instead wrapped the rail below the
 * article (slashdot-cols probe: score 13.41). */

static void test_float_pack_m_holy_grail_pull_up(void **state) {
    (void)state;
    /* .main-wrap{width:100%;float:left} + .rail-right{width:320px;float:left;
     * margin-left:-320px} in a 952 band: ONE row, rail border at 952-320. */
    double w[2] = { 952.0, 320.0 };
    int side[2] = { 0, 0 };
    double ml[2] = { 0.0, -320.0 };
    double mr[2] = { 0.0, 0.0 };
    double x[2] = { -1.0, -1.0 };
    size_t row[2] = { 9, 9 };
    assert_int_equal(fx_float_pack_m(w, side, ml, mr, 2, 952.0, 0.0, x, row), FX_OK);
    assert_int_equal(row[0], 0);
    assert_int_equal(row[1], 0);        /* beside, not below */
    assert_true(dbl_eq(x[0], 0.0));
    assert_true(dbl_eq(x[1], 632.0));   /* packed 952, pulled left 320 */
}

/* --- fx_float_pack_mq: percentage quantum (spec/float.md §7c.2b) -------------
 * A percentage travels as per-mille: 16.6666667% is 167, so six python.org
 * top-bar items (or Bootstrap 3 col-*-2) measure 6 x 156.98 = 941.9 in a 940
 * band and the sixth wrapped. Each %-sized float may overshoot by its own
 * rounding quantum (half a per-mille of the band), summed along the row. */
static void test_float_pack_mq_percent_quantum(void **state) {
    (void)state;
    double w[6], ml[6] = {0}, mr[6] = {0}, q[6], x[6];
    int side[6] = {0};
    size_t row[6];
    for (int i = 0; i < 6; ++i) { w[i] = 940.0 * 0.167; q[i] = 940.0 * 0.0005; }
    assert_int_equal(fx_float_pack_mq(w, side, ml, mr, q, 6, 940.0, 0.0, x, row), FX_OK);
    for (int i = 0; i < 6; ++i) assert_int_equal(row[i], 0);
    /* Without the quantum (px widths) the same numbers still wrap. */
    assert_int_equal(fx_float_pack_mq(w, side, ml, mr, NULL, 6, 940.0, 0.0, x, row), FX_OK);
    assert_int_equal(row[5], 1);
    /* A real overflow (seven sixths) is not absorbed. */
    double w7[7], ml7[7] = {0}, mr7[7] = {0}, q7[7], x7[7];
    int s7[7] = {0};
    size_t r7[7];
    for (int i = 0; i < 7; ++i) { w7[i] = 940.0 * 0.167; q7[i] = 940.0 * 0.0005; }
    assert_int_equal(fx_float_pack_mq(w7, s7, ml7, mr7, q7, 7, 940.0, 0.0, x7, r7), FX_OK);
    assert_int_equal(r7[5], 0);
    assert_int_equal(r7[6], 1);
}

/* --- fx_grid_columns_minmax (spec/grid_minmax.md) ----------------------------
 * MDN at 1000px: minmax(240px,1fr) 48px minmax(0,832px) minmax(0,1fr) in 968px.
 * Bases 240+48+0+0; the px-limited track grows first (to the 680 left); the fr
 * tracks keep their bases. Firefox: 240 / 48 / 680 / 0. */
static void test_grid_minmax_mdn(void **state) {
    (void)state;
    int tr[4] = { -100, 48, 832, -100 };
    int mn[4] = { 241, 0, 1, 1 };
    double x[4], w[4];
    assert_int_equal(fx_grid_columns_minmax(968.0, 4, 0.0, tr, mn, 4, x, w), FX_OK);
    assert_true(dbl_eq(w[0], 240.0));
    assert_true(dbl_eq(w[1], 48.0));
    assert_true(dbl_eq(w[2], 680.0));
    assert_true(dbl_eq(w[3], 0.0));
    assert_true(dbl_eq(x[2], 288.0));
    /* Wide: the px track stops at 832, the fr tracks split the rest. */
    assert_int_equal(fx_grid_columns_minmax(1400.0, 4, 0.0, tr, mn, 4, x, w), FX_OK);
    assert_true(dbl_eq(w[2], 832.0));
    assert_true(dbl_eq(w[0], 260.0));
    assert_true(dbl_eq(w[3], 260.0));
}

/* An fr track never falls below its minimum; the others share what is left. */
static void test_grid_minmax_fr_floor(void **state) {
    (void)state;
    int tr[3] = { -100, -100, -100 };
    int mn[3] = { 301, 0, 0 };
    double x[3], w[3];
    assert_int_equal(fx_grid_columns_minmax(600.0, 3, 0.0, tr, mn, 3, x, w), FX_OK);
    assert_true(dbl_eq(w[0], 300.0));
    assert_true(dbl_eq(w[1], 150.0));
    assert_true(dbl_eq(w[2], 150.0));
    /* Overflow: bases exceed the space, nothing shrinks below them. */
    int mn2[3] = { 401, 401, 0 };
    assert_int_equal(fx_grid_columns_minmax(600.0, 3, 0.0, tr, mn2, 3, x, w), FX_OK);
    assert_true(dbl_eq(w[0], 400.0) && dbl_eq(w[1], 400.0) && dbl_eq(w[2], 0.0));
}

/* No minmax anywhere (all mins 0, or NULL) answers fx_grid_columns_weighted exactly. */
static void test_grid_minmax_legacy_identical(void **state) {
    (void)state;
    int tr[5] = { 120, -200, 0, -100, 37 };
    int mn[5] = { 0, 0, 0, 0, 0 };
    double xa[5], wa[5], xb[5], wb[5], xc[5], wc[5];
    for (double avail = 0.0; avail < 1200.0; avail += 97.0) {
        assert_int_equal(fx_grid_columns_weighted(avail, 5, 8.0, tr, 5, xa, wa), FX_OK);
        assert_int_equal(fx_grid_columns_minmax(avail, 5, 8.0, tr, mn, 5, xb, wb), FX_OK);
        assert_int_equal(fx_grid_columns_minmax(avail, 5, 8.0, tr, NULL, 5, xc, wc), FX_OK);
        for (int i = 0; i < 5; ++i) {
            assert_true(dbl_eq(xa[i], xb[i]) && dbl_eq(wa[i], wb[i]));
            assert_true(dbl_eq(xa[i], xc[i]) && dbl_eq(wa[i], wc[i]));
        }
    }
}

static void test_float_pack_m_zero_margins_match_wrap(void **state) {
    (void)state;
    /* Zero founder margins answer exactly what fx_float_pack_wrap answers. */
    double w[3] = { 300.0, 300.0, 300.0 };
    int side[3] = { 0, 0, 0 };
    double ml[3] = { 0.0, 0.0, 0.0 };
    double mr[3] = { 0.0, 0.0, 0.0 };
    double x[3], xe[3];
    size_t row[3], rowe[3];
    assert_int_equal(fx_float_pack_m(w, side, ml, mr, 3, 700.0, 0.0, x, row), FX_OK);
    assert_int_equal(fx_float_pack_wrap(w, side, 3, 700.0, 0.0, xe, rowe), FX_OK);
    for (int i = 0; i < 3; ++i) {
        assert_true(dbl_eq(x[i], xe[i]));
        assert_int_equal(row[i], rowe[i]);
    }
    assert_true(dbl_eq(x[0], 0.0));
    assert_true(dbl_eq(x[1], 300.0));
    assert_int_equal(row[2], 1);        /* third wraps, both spellings agree */
}

static void test_float_pack_m_positive_margin_widens(void **state) {
    (void)state;
    /* A positive right margin widens the outer slot: two 500px floats with
     * margin-right:100px on the first no longer share a 1000px row. */
    double w[2] = { 500.0, 500.0 };
    int side[2] = { 0, 0 };
    double ml[2] = { 0.0, 0.0 };
    double mr[2] = { 100.0, 0.0 };
    double x[2];
    size_t row[2];
    assert_int_equal(fx_float_pack_m(w, side, ml, mr, 2, 1000.0, 0.0, x, row), FX_OK);
    assert_int_equal(row[0], 0);
    assert_int_equal(row[1], 1);
    assert_true(dbl_eq(x[1], 0.0));
}

static void test_float_pack_m_right_float_negative_margin(void **state) {
    (void)state;
    /* Right float, margin-right:-50: outer 150 packs at 1000-150, border x is the
     * packed outer edge plus the (zero) left margin; the border legally overhangs
     * the band, exactly as CSS 2.1 §9.5 places it. */
    double w[1] = { 200.0 };
    int side[1] = { 1 };
    double ml[1] = { 0.0 };
    double mr[1] = { -50.0 };
    double x[1];
    size_t row[1];
    assert_int_equal(fx_float_pack_m(w, side, ml, mr, 1, 1000.0, 0.0, x, row), FX_OK);
    assert_int_equal(row[0], 0);
    assert_true(dbl_eq(x[0], 850.0));
}

static void test_float_pack_m_errors(void **state) {
    (void)state;
    double w[1] = { 100.0 };
    int side[1] = { 0 };
    double ml[1] = { 0.0 };
    double mr[1] = { 0.0 };
    double x[1];
    size_t row[1];
    assert_int_equal(fx_float_pack_m(NULL, side, ml, mr, 1, 500.0, 0.0, x, row),
                     FX_ERR_NULL_ARG);
    assert_int_equal(fx_float_pack_m(w, side, NULL, mr, 1, 500.0, 0.0, x, row),
                     FX_ERR_NULL_ARG);
    assert_int_equal(fx_float_pack_m(w, side, ml, mr, 1, -1.0, 0.0, x, row),
                     FX_ERR_RANGE);
    assert_int_equal(fx_float_pack_m(w, side, ml, mr, 0, 500.0, 0.0, NULL, NULL),
                     FX_OK);   /* n == 0 is a no-op */
}

/* --- fx_float_insets: text flows BESIDE a float (v3, spec/float.md §6b.2) ------
 *
 * CSS 2.1 §9.5: a float does not move the following block, it SHORTENS the line
 * boxes it overlaps. Freedom used to push that content below the float instead,
 * which collapsed every sidebar/infobox page into one tall single column -- the
 * largest measured divergence from Firefox in the renderer. */

static void test_float_insets_left_overlapping_line(void **state) {
    (void)state;
    /* A 220px left float occupying y in [0, 60). */
    fx_float_rect r[1] = { { 0.0, 60.0, 220.0, 0 } };
    double l = -1.0, rr = -1.0;
    assert_int_equal(fx_float_insets(r, 1, 10.0, 20.0, 968.0, &l, &rr), FX_OK);
    assert_true(l == 220.0);   /* the line starts past the float */
    assert_true(rr == 0.0);    /* nothing steals from the right */
}

static void test_float_insets_line_past_bottom_is_full_width(void **state) {
    (void)state;
    fx_float_rect r[1] = { { 0.0, 60.0, 220.0, 0 } };
    double l = -1.0, rr = -1.0;
    /* A line that starts at the float's bottom no longer overlaps it (the band is
     * half-open), so the line recovers the full container width -- this is what
     * makes the last lines of a long paragraph run edge to edge, as in Firefox. */
    assert_int_equal(fx_float_insets(r, 1, 60.0, 20.0, 968.0, &l, &rr), FX_OK);
    assert_true(l == 0.0);
    assert_true(rr == 0.0);

    /* A line entirely above the float is unaffected too. */
    fx_float_rect below[1] = { { 100.0, 160.0, 220.0, 0 } };
    assert_int_equal(fx_float_insets(below, 1, 0.0, 20.0, 968.0, &l, &rr), FX_OK);
    assert_true(l == 0.0 && rr == 0.0);
}

static void test_float_insets_right(void **state) {
    (void)state;
    /* A 176px right float in a 968px content rect: its inner edge is at 792. */
    fx_float_rect r[1] = { { 0.0, 40.0, 792.0, 1 } };
    double l = -1.0, rr = -1.0;
    assert_int_equal(fx_float_insets(r, 1, 0.0, 20.0, 968.0, &l, &rr), FX_OK);
    assert_true(l == 0.0);
    assert_true(rr == 176.0);
}

static void test_float_insets_both_sides_take_the_tightest(void **state) {
    (void)state;
    /* Two left floats and one right float all overlapping the line: the left inset
     * is the FARTHEST right edge, the right inset the FARTHEST left one. */
    fx_float_rect r[3] = {
        { 0.0, 80.0, 120.0, 0 },
        { 0.0, 80.0, 220.0, 0 },
        { 0.0, 80.0, 800.0, 1 },
    };
    double l = -1.0, rr = -1.0;
    assert_int_equal(fx_float_insets(r, 3, 10.0, 20.0, 968.0, &l, &rr), FX_OK);
    assert_true(l == 220.0);
    assert_true(rr == 168.0);
}

static void test_float_insets_never_starve_the_line(void **state) {
    (void)state;
    /* A float wider than its container (hostile or just broken CSS) must leave a
     * usable line, never a zero or negative one: fail-open geometry. */
    fx_float_rect wide[1] = { { 0.0, 80.0, 5000.0, 0 } };
    double l = -1.0, rr = -1.0;
    assert_int_equal(fx_float_insets(wide, 1, 0.0, 20.0, 100.0, &l, &rr), FX_OK);
    assert_true(l >= 0.0 && l <= 100.0 - FX_FLOAT_MIN_LINE);

    /* Left and right floats that together overflow the rect still leave room. */
    fx_float_rect both[2] = { { 0.0, 80.0, 90.0, 0 }, { 0.0, 80.0, 10.0, 1 } };
    assert_int_equal(fx_float_insets(both, 2, 0.0, 20.0, 100.0, &l, &rr), FX_OK);
    assert_true(l >= 0.0 && rr >= 0.0);
    assert_true(100.0 - l - rr >= FX_FLOAT_MIN_LINE);

    /* A negative edge (never produced by the packer, but the contract holds) is
     * clamped rather than shifting the line off the left of the content rect. */
    fx_float_rect neg[1] = { { 0.0, 80.0, -50.0, 0 } };
    assert_int_equal(fx_float_insets(neg, 1, 0.0, 20.0, 968.0, &l, &rr), FX_OK);
    assert_true(l == 0.0);
}

static void test_float_insets_edges(void **state) {
    (void)state;
    fx_float_rect r[1] = { { 0.0, 60.0, 220.0, 0 } };
    double l = -1.0, rr = -1.0;
    /* n == 0 writes zero insets and accepts NULL rects. */
    assert_int_equal(fx_float_insets(NULL, 0, 0.0, 20.0, 968.0, &l, &rr), FX_OK);
    assert_true(l == 0.0 && rr == 0.0);
    assert_int_equal(fx_float_insets(NULL, 1, 0.0, 20.0, 968.0, &l, &rr), FX_ERR_NULL_ARG);
    assert_int_equal(fx_float_insets(r, 1, 0.0, 20.0, 968.0, NULL, &rr), FX_ERR_NULL_ARG);
    assert_int_equal(fx_float_insets(r, 1, 0.0, 20.0, 968.0, &l, NULL), FX_ERR_NULL_ARG);
    assert_int_equal(fx_float_insets(r, 1, 0.0, -1.0, 968.0, &l, &rr), FX_ERR_RANGE);
    assert_int_equal(fx_float_insets(r, 1, 0.0, 20.0, -1.0, &l, &rr), FX_ERR_RANGE);
    assert_int_equal(fx_float_insets(r, (size_t)FX_MAX_ITEMS + 1, 0.0, 20.0, 968.0,
                                    &l, &rr), FX_ERR_RANGE);
    /* A zero-height line still consults the float that starts at its y: a line box
     * is measured before its height is known, so h == 0 must not silently opt out. */
    assert_int_equal(fx_float_insets(r, 1, 0.0, 0.0, 968.0, &l, &rr), FX_OK);
    assert_true(l == 220.0);
}

static void test_float_pack_edges(void **state) {
    (void)state;
    double w[2] = { 10, 10 }; int side[2] = { 0, 0 }; double x[2];
    assert_int_equal(fx_float_pack(NULL, NULL, 0, 100, 0, NULL), FX_OK);  /* no-op */
    assert_int_equal(fx_float_pack(NULL, side, 2, 100, 0, x), FX_ERR_NULL_ARG);
    assert_int_equal(fx_float_pack(w, side, 2, -1, 0, x), FX_ERR_RANGE);
    assert_int_equal(fx_float_pack(w, side, (size_t)FX_MAX_ITEMS + 1, 100, 0, x), FX_ERR_RANGE);
    /* Overflowing right float clamps to >= 0, never negative. */
    double wo[1] = { 999 }; int so[1] = { 1 }; double xo[1];
    assert_int_equal(fx_float_pack(wo, so, 1, 100, 0, xo), FX_OK);
    assert_true(xo[0] >= 0.0);
}

/* Hito 32 (band wrap): two consecutive full-width floats (Slashdot's
 * .grid_24 { width:99.8% }) must STACK -- one per row at x = 0 -- instead of
 * being crammed side by side into one row. */
static void test_float_pack_wrap_full_width_stack(void **state) {
    (void)state;
    double w[3] = { 998.0, 998.0, 998.0 };
    int side[3] = { 0, 0, 0 };
    double x[3];
    size_t row[3];
    assert_int_equal(fx_float_pack_wrap(w, side, 3, 1000.0, 0, x, row), FX_OK);
    for (size_t i = 0; i < 3; ++i) {
        assert_int_equal((int)row[i], (int)i);
        assert_true(dbl_eq(x[i], 0.0));
    }
}

/* When everything fits in one row the wrap variant must agree with v1. */
static void test_float_pack_wrap_fits_matches_v1(void **state) {
    (void)state;
    double w[4] = { 250.0, 250.0, 250.0, 250.0 };
    int side[4] = { 0, 0, 0, 0 };
    double x[4], xv1[4];
    size_t row[4];
    assert_int_equal(fx_float_pack_wrap(w, side, 4, 1000.0, 0, x, row), FX_OK);
    assert_int_equal(fx_float_pack(w, side, 4, 1000.0, 0, xv1), FX_OK);
    for (size_t i = 0; i < 4; ++i) {
        assert_int_equal((int)row[i], 0);
        assert_true(dbl_eq(x[i], xv1[i]));
    }
    /* Left main + right sidebar share row 0 exactly like v1. */
    double w2[2] = { 300.0, 300.0 };
    int side2[2] = { 0, 1 };
    assert_int_equal(fx_float_pack_wrap(w2, side2, 2, 1000.0, 0, x, row), FX_OK);
    assert_int_equal((int)row[0], 0);
    assert_int_equal((int)row[1], 0);
    assert_true(dbl_eq(x[0], 0.0));
    assert_true(dbl_eq(x[1], 700.0));
}

/* Partial fit: the overflowing item opens the next row and packing resumes there. */
static void test_float_pack_wrap_partial(void **state) {
    (void)state;
    double w[3] = { 600.0, 600.0, 300.0 };
    int side[3] = { 0, 0, 0 };
    double x[3];
    size_t row[3];
    assert_int_equal(fx_float_pack_wrap(w, side, 3, 1000.0, 0, x, row), FX_OK);
    assert_int_equal((int)row[0], 0);
    assert_true(dbl_eq(x[0], 0.0));
    assert_int_equal((int)row[1], 1);       /* 600 + 600 > 1000: wraps */
    assert_true(dbl_eq(x[1], 0.0));
    assert_int_equal((int)row[2], 1);       /* 600 + 300 <= 1000: shares row 1 */
    assert_true(dbl_eq(x[2], 600.0));
    /* An item wider than avail alone still lands clamped at x=0 on its own row. */
    double wo[2] = { 1500.0, 100.0 };
    int so[2] = { 0, 0 };
    assert_int_equal(fx_float_pack_wrap(wo, so, 2, 1000.0, 0, x, row), FX_OK);
    assert_int_equal((int)row[0], 0);
    assert_true(dbl_eq(x[0], 0.0));
    assert_int_equal((int)row[1], 1);
    assert_true(dbl_eq(x[1], 0.0));
}

static void test_float_pack_wrap_errors(void **state) {
    (void)state;
    double w[2] = { 10, 10 }; int side[2] = { 0, 0 }; double x[2]; size_t row[2];
    assert_int_equal(fx_float_pack_wrap(NULL, NULL, 0, 100, 0, NULL, NULL), FX_OK);
    assert_int_equal(fx_float_pack_wrap(NULL, side, 2, 100, 0, x, row), FX_ERR_NULL_ARG);
    assert_int_equal(fx_float_pack_wrap(w, side, 2, 100, 0, x, NULL), FX_ERR_NULL_ARG);
    assert_int_equal(fx_float_pack_wrap(w, side, 2, -1, 0, x, row), FX_ERR_RANGE);
}

static void test_justify_name(void **state) {
    (void)state;
    assert_string_equal(fx_justify_name(FX_JUSTIFY_START), "start");
    assert_string_equal(fx_justify_name(FX_JUSTIFY_END), "end");
    assert_string_equal(fx_justify_name(FX_JUSTIFY_CENTER), "center");
    assert_string_equal(fx_justify_name(FX_JUSTIFY_SPACE_BETWEEN), "space-between");
    assert_string_equal(fx_justify_name(FX_JUSTIFY_SPACE_AROUND), "space-around");
    assert_string_equal(fx_justify_name(FX_JUSTIFY_SPACE_EVENLY), "space-evenly");
    assert_string_equal(fx_justify_name((fx_justify)999), "start");
}


/* CSS Flexbox 4.5: the automatic minimum size of a flex item. `min-width:auto` (the
 * initial value) resolves to the item's content-based minimum, NOT to zero -- an
 * overflowing line stops shrinking its items at their min-content width instead of
 * grinding them down to a sliver where every line holds one character. */
static void test_auto_min_size_is_min_content(void **state) {
    (void)state;
    /* Nothing declared: the content-based minimum wins, clamped by the base size. */
    assert_float_equal(fx_auto_min_size(40.0, 300.0, -1.0, 0), 40.0, 1e-9);
    /* A base size SMALLER than min-content clamps it (CSS: the content size
     * suggestion is clamped by the specified size suggestion), so an item the author
     * sized small does not get inflated by a long word. */
    assert_float_equal(fx_auto_min_size(120.0, 50.0, -1.0, 0), 50.0, 1e-9);
    /* An explicit author min-width is not `auto`: it wins outright, in both
     * directions. */
    assert_float_equal(fx_auto_min_size(40.0, 300.0, 90.0, 0), 90.0, 1e-9);
    assert_float_equal(fx_auto_min_size(400.0, 300.0, 10.0, 0), 10.0, 1e-9);
    /* A scroll container (overflow other than visible) has an automatic minimum
     * size of ZERO -- that is what makes the near-universal `min-width:0`/
     * `overflow:hidden` truncation idiom work. */
    assert_float_equal(fx_auto_min_size(400.0, 300.0, -1.0, 1), 0.0, 1e-9);
    /* An explicit min-width still applies inside a scroll container. */
    assert_float_equal(fx_auto_min_size(400.0, 300.0, 25.0, 1), 25.0, 1e-9);
    /* No specified size (a negative `basis`): `flex:1 1 0%` has a flex-basis of 0 but
     * NO width, so nothing clamps the content-based minimum -- the item keeps its
     * min-content instead of being ground to a 1px sliver beside a wide sibling. */
    assert_float_equal(fx_auto_min_size(120.0, -1.0, -1.0, 0), 120.0, 1e-9);
    /* A specified size of 0 does clamp it (an author `width:0`). */
    assert_float_equal(fx_auto_min_size(120.0, 0.0, -1.0, 0), 0.0, 1e-9);
    /* Degenerate/negative inputs never yield a negative minimum. */
    assert_float_equal(fx_auto_min_size(-5.0, -5.0, -1.0, 0), 0.0, 1e-9);
}

/* --- CSS Multi-column Layout 3.4: used column-count / column-width --------- */

/* The whole point of the algorithm is that `column-width` is a MINIMUM, not a
 * fixed width: the number of columns falls out of how many fit, so the same
 * stylesheet gives one column on a narrow viewport and three on a wide one. */
static void test_multicol_used_counts(void **state) {
    (void)state;
    int n; double cw;

    /* Neither declared: not a multi-column container at all. */
    assert_int_equal(fx_multicol_used(1000.0, 0, 0.0, 20.0, &n, &cw), FX_OK);
    assert_int_equal(n, 1);
    assert_true(dbl_eq(cw, 1000.0));

    /* column-count only: N columns sharing the width minus the gaps. */
    assert_int_equal(fx_multicol_used(1000.0, 3, 0.0, 20.0, &n, &cw), FX_OK);
    assert_int_equal(n, 3);
    assert_true(dbl_eq(cw, (1000.0 - 2.0 * 20.0) / 3.0));

    /* column-width only: as many as fit, floor((W+G)/(cw+G)). */
    assert_int_equal(fx_multicol_used(1000.0, 0, 300.0, 20.0, &n, &cw), FX_OK);
    assert_int_equal(n, 3);                       /* (1000+20)/(300+20) = 3.18 */
    assert_true(dbl_eq(cw, (1000.0 - 2.0 * 20.0) / 3.0));

    /* A column-width wider than the container still yields one column. */
    assert_int_equal(fx_multicol_used(300.0, 0, 1000.0, 20.0, &n, &cw), FX_OK);
    assert_int_equal(n, 1);
    assert_true(dbl_eq(cw, 300.0));

    /* Both: the count is a CAP on how many fit. */
    assert_int_equal(fx_multicol_used(1000.0, 2, 300.0, 20.0, &n, &cw), FX_OK);
    assert_int_equal(n, 2);
    assert_int_equal(fx_multicol_used(1000.0, 8, 300.0, 20.0, &n, &cw), FX_OK);
    assert_int_equal(n, 3);                       /* only three fit */

    /* Zero gap is legal and must not divide by anything odd. */
    assert_int_equal(fx_multicol_used(900.0, 3, 0.0, 0.0, &n, &cw), FX_OK);
    assert_int_equal(n, 3);
    assert_true(dbl_eq(cw, 300.0));
}

/* Degenerate inputs never produce a zero/negative column or a division blow-up. */
static void test_multicol_used_edges(void **state) {
    (void)state;
    int n; double cw;

    assert_int_equal(fx_multicol_used(1000.0, 3, 0.0, 20.0, NULL, &cw), FX_ERR_NULL_ARG);
    assert_int_equal(fx_multicol_used(1000.0, 3, 0.0, 20.0, &n, NULL), FX_ERR_NULL_ARG);

    /* Gaps that eat the whole container: the column never goes below 1px. */
    assert_int_equal(fx_multicol_used(50.0, 10, 0.0, 40.0, &n, &cw), FX_OK);
    assert_int_equal(n, 10);
    assert_true(cw >= 1.0);

    /* A zero or negative available width degrades to one full-width column. */
    assert_int_equal(fx_multicol_used(0.0, 3, 0.0, 20.0, &n, &cw), FX_OK);
    assert_int_equal(n, 1);

    /* Negative/absurd author values fail closed to a single column. */
    assert_int_equal(fx_multicol_used(1000.0, -4, 0.0, 20.0, &n, &cw), FX_OK);
    assert_int_equal(n, 1);
    assert_int_equal(fx_multicol_used(1000.0, 0, -300.0, 20.0, &n, &cw), FX_OK);
    assert_int_equal(n, 1);
    /* A negative gap is not a gap. */
    assert_int_equal(fx_multicol_used(1000.0, 2, 0.0, -20.0, &n, &cw), FX_OK);
    assert_int_equal(n, 2);
    assert_true(dbl_eq(cw, 500.0));
}

/* Balancing: rows are distributed so every column is about the same height, and
 * a row is never split (the line is this engine's smallest fragmentation unit). */
static void test_multicol_balance(void **state) {
    (void)state;
    /* Twelve rows of 10px into 3 columns -> 4 rows each, column height 40. */
    double h[12];
    for (int i = 0; i < 12; ++i) h[i] = 10.0;
    int col[12];
    double colh[8];
    int ncol = 3;
    assert_int_equal(fx_multicol_balance(h, 12, ncol, col, colh), FX_OK);
    for (int i = 0; i < 12; ++i) assert_int_equal(col[i], i / 4);
    assert_true(dbl_eq(colh[0], 40.0));
    assert_true(dbl_eq(colh[1], 40.0));
    assert_true(dbl_eq(colh[2], 40.0));

    /* One row far taller than the target still occupies exactly one column
     * slot: an unsplittable row cannot be balanced away. */
    double h2[4] = { 100.0, 10.0, 10.0, 10.0 };
    int col2[4];
    double colh2[8];
    assert_int_equal(fx_multicol_balance(h2, 4, 2, col2, colh2), FX_OK);
    assert_int_equal(col2[0], 0);
    assert_true(colh2[0] >= 100.0);

    /* Fewer rows than columns: no column gets two, none is negative. */
    double h3[2] = { 10.0, 10.0 };
    int col3[2];
    double colh3[8];
    assert_int_equal(fx_multicol_balance(h3, 2, 4, col3, colh3), FX_OK);
    assert_int_equal(col3[0], 0);
    assert_true(col3[1] >= 0 && col3[1] < 4);

    assert_int_equal(fx_multicol_balance(NULL, 2, 2, col3, colh3), FX_ERR_NULL_ARG);
    assert_int_equal(fx_multicol_balance(h3, 2, 0, col3, colh3), FX_ERR_RANGE);
}


/* ---- grid-template-areas: named placement (spec/grid_areas.md) ------------- */

/* The hash is over the TRIMMED name, is case-sensitive (CSS identifiers are), and
 * never collides with the reserved 0 that means "unnamed". */
static void test_area_hash_basics(void **state) {
    (void)state;
    assert_int_equal(fx_grid_area_hash(NULL), 0u);
    assert_int_equal(fx_grid_area_hash(""), 0u);
    assert_int_equal(fx_grid_area_hash("   "), 0u);
    assert_true(fx_grid_area_hash("content") != 0u);
    assert_int_equal(fx_grid_area_hash("  content  "), fx_grid_area_hash("content"));
    assert_true(fx_grid_area_hash("content") != fx_grid_area_hash("Content"));
    assert_true(fx_grid_area_hash("a") != fx_grid_area_hash("b"));
}

/* The template Wikipedia's Vector 2022 page container actually ships. */
static void test_areas_parse_and_resolve(void **state) {
    (void)state;
    fx_area_map m;
    assert_int_equal(fx_grid_areas_parse(
        "'siteNotice siteNotice' 'columnStart pageContent' 'footer footer'", &m), FX_OK);
    assert_int_equal(m.rows, 3);
    assert_int_equal(m.cols, 2);

    int r, c, rs, cs;
    /* A name spanning both columns of one row. */
    assert_int_equal(fx_grid_area_rect(&m, fx_grid_area_hash("siteNotice"),
                                       &r, &c, &rs, &cs), FX_OK);
    assert_int_equal(r, 0); assert_int_equal(c, 0);
    assert_int_equal(rs, 1); assert_int_equal(cs, 2);

    /* One cell in the narrow column. */
    assert_int_equal(fx_grid_area_rect(&m, fx_grid_area_hash("columnStart"),
                                       &r, &c, &rs, &cs), FX_OK);
    assert_int_equal(r, 1); assert_int_equal(c, 0);
    assert_int_equal(rs, 1); assert_int_equal(cs, 1);

    /* ...and one in the wide column beside it. */
    assert_int_equal(fx_grid_area_rect(&m, fx_grid_area_hash("pageContent"),
                                       &r, &c, &rs, &cs), FX_OK);
    assert_int_equal(r, 1); assert_int_equal(c, 1);

    /* A name that is not in the template auto-places instead. */
    assert_int_equal(fx_grid_area_rect(&m, fx_grid_area_hash("nope"),
                                       &r, &c, &rs, &cs), FX_ERR_RANGE);
    /* 0 is "unnamed", not a name. */
    assert_int_equal(fx_grid_area_rect(&m, 0u, &r, &c, &rs, &cs), FX_ERR_RANGE);
}

/* The null cell token (a dot, or a run of dots) is a hole, not a name. */
static void test_areas_null_cell(void **state) {
    (void)state;
    fx_area_map m;
    assert_int_equal(fx_grid_areas_parse("\"titlebar .\" \"content columnEnd\"", &m), FX_OK);
    assert_int_equal(m.rows, 2);
    assert_int_equal(m.cols, 2);
    assert_int_equal(m.cell[1], 0u);          /* the dot */
    assert_true(m.cell[0] != 0u);

    fx_area_map m2;
    assert_int_equal(fx_grid_areas_parse("'a ...' 'b c'", &m2), FX_OK);
    assert_int_equal(m2.cell[1], 0u);         /* a RUN of dots is also one null cell */
}

/* A multi-row, multi-column area resolves to the full rectangle it covers. */
static void test_areas_rect_spans_rows_and_cols(void **state) {
    (void)state;
    fx_area_map m;
    assert_int_equal(fx_grid_areas_parse(
        "'h h h' 'nav main main' 'nav main main'", &m), FX_OK);
    int r, c, rs, cs;
    assert_int_equal(fx_grid_area_rect(&m, fx_grid_area_hash("main"),
                                       &r, &c, &rs, &cs), FX_OK);
    assert_int_equal(r, 1); assert_int_equal(c, 1);
    assert_int_equal(rs, 2); assert_int_equal(cs, 2);
    assert_int_equal(fx_grid_area_rect(&m, fx_grid_area_hash("nav"),
                                       &r, &c, &rs, &cs), FX_OK);
    assert_int_equal(rs, 2); assert_int_equal(cs, 1);
}

/* An L-shaped name is not a rectangle: CSS calls that invalid, and the item
 * degrades to auto-placement rather than being given a wrong rect. */
static void test_areas_non_rectangular_is_rejected(void **state) {
    (void)state;
    fx_area_map m;
    assert_int_equal(fx_grid_areas_parse("'a a' 'a b'", &m), FX_OK);
    int r, c, rs, cs;
    assert_int_equal(fx_grid_area_rect(&m, fx_grid_area_hash("a"),
                                       &r, &c, &rs, &cs), FX_ERR_RANGE);
    /* 'b' is a plain single cell and still resolves. */
    assert_int_equal(fx_grid_area_rect(&m, fx_grid_area_hash("b"),
                                       &r, &c, &rs, &cs), FX_OK);
}

/* Every fail-closed edge leaves rows == 0, so a caller that ignores the status
 * still cannot read a half-built map. */
static void test_areas_parse_fails_closed(void **state) {
    (void)state;
    fx_area_map m;
    assert_int_equal(fx_grid_areas_parse(NULL, &m), FX_ERR_NULL_ARG);
    assert_int_equal(fx_grid_areas_parse("'a b'", NULL), FX_ERR_NULL_ARG);
    /* ragged: 2 columns then 3 */
    assert_int_equal(fx_grid_areas_parse("'a b' 'c d e'", &m), FX_ERR_RANGE);
    assert_int_equal(m.rows, 0);
    /* nothing quoted at all */
    assert_int_equal(fx_grid_areas_parse("none", &m), FX_ERR_RANGE);
    assert_int_equal(m.rows, 0);
    /* an empty row */
    assert_int_equal(fx_grid_areas_parse("'' 'a'", &m), FX_ERR_RANGE);
    assert_int_equal(m.rows, 0);
}

/* An over-large template is refused rather than truncated: truncation would place
 * items against a grid the author never wrote. */
static void test_areas_parse_bounds(void **state) {
    (void)state;
    char big[2048];
    size_t n = 0;
    for (int row = 0; row < FX_AREA_MAX_ROWS + 2; ++row) {
        n += (size_t)snprintf(big + n, sizeof big - n, "'a' ");
    }
    fx_area_map m;
    assert_int_equal(fx_grid_areas_parse(big, &m), FX_ERR_RANGE);
    assert_int_equal(m.rows, 0);
}

/* An explicit cell claims its rectangle; the automatic items flow AROUND it
 * instead of overwriting it (CSS Grid 1 section 8.5). */
static void test_grid_place_explicit_cells(void **state) {
    (void)state;
    size_t row[4], col[4];
    /* item 0 is pinned to row 1 col 0; 1..3 auto-place. */
    const int frow[4] = { 1, -1, -1, -1 };
    const int fcol[4] = { 0, -1, -1, -1 };
    assert_int_equal(fx_grid_place_span(4, 2, NULL, NULL, frow, fcol, row, col), FX_OK);
    assert_int_equal(row[0], 1); assert_int_equal(col[0], 0);
    /* the three automatic items take (0,0), (0,1) and then skip the taken (1,0). */
    assert_int_equal(row[1], 0); assert_int_equal(col[1], 0);
    assert_int_equal(row[2], 0); assert_int_equal(col[2], 1);
    assert_int_equal(row[3], 1); assert_int_equal(col[3], 1);
}

/* Line names (spec/grid_areas.md section 7). */
static void name_sides(const char *tracks, const char *areas, int n, const char *place, int *pos, int *span) {
    fx_line_names l;
    fx_area_map m;
    int s = 0, e = 0;
    fx_line_names_parse(tracks, &l);
    int have = areas != NULL && fx_grid_areas_parse(areas, &m) == FX_OK;
    assert_int_equal(fx_grid_line_parse(place, &s, &e), 1);
    fx_grid_names_resolve(&l, have ? &m : NULL, 1, n, &s, &e);
    assert_true(s < FX_GL_NAME_BASE && e < FX_GL_NAME_BASE);
    fx_grid_line_resolve(s, e, n, pos, span);
}

static void test_grid_line_names(void **state) {
    (void)state;
    static const char mdn[] = "[full-start] minmax(1rem, 1fr) [content-start side] minmax(0, 48rem) "
                              "[content-end] 1fr [full-end]";
    static const struct { const char *tracks, *areas; int n; const char *place; int pos, span; } c[] = {
        { mdn, NULL, 3, "content", 1, 1 },
        { mdn, NULL, 3, "full", 0, 3 },
        { mdn, NULL, 3, "full-start / content-end", 0, 2 },
        { mdn, NULL, 3, "content-start / full-end", 1, 2 },
        { mdn, NULL, 3, "side", 1, 1 },
        { mdn, NULL, 3, "content / span 2", 1, 2 },
        { "repeat(3, [c] 1fr [d]) [z] 2fr", NULL, 4, "d / z", 1, 2 },
        { "repeat(2, [x] minmax(0, 1fr))[end] 10px", NULL, 3, "x / end", 0, 2 },
        { "1fr 1fr 1fr", "'h h h' 'n m m'", 3, "m", 1, 2 },
        { "1fr 1fr 1fr", "'h h h' 'n m m'", 3, "n-end / m-end", 1, 2 },
        { mdn, NULL, 3, "nowhere", 4, 1 },             /* the first implicit line */
        { "repeat(auto-fill, [c] 10px)", NULL, -1, "c", -1, 1 },
    };
    for (size_t i = 0; i < sizeof c / sizeof c[0]; ++i) {
        int pos = -9, span = -9;
        name_sides(c[i].tracks, c[i].areas, c[i].n, c[i].place, &pos, &span);
        if (pos != c[i].pos || span != c[i].span) print_message("row %zu: %d %d\n", i, pos, span);
        assert_int_equal(pos, c[i].pos);
        assert_int_equal(span, c[i].span);
    }
    fx_line_names l;
    fx_line_names_parse("[a 1fr", &l);                 assert_int_equal(l.n, 0);
    fx_line_names_parse("[a] 1fr )", &l);              assert_int_equal(l.n, 0);
    fx_line_names_parse("repeat(9, [a b c] 1fr)", &l); assert_int_equal(l.n, 0);   /* too many: none */
    fx_line_names_parse("repeat(9999999, [])", &l);    assert_int_equal(l.n, 0);
    fx_line_names_parse(NULL, &l);                     assert_int_equal(l.n, 0);
    int s = 0, e = 0;
    fx_line_names_parse(mdn, &l);
    fx_grid_area_side(&l, fx_grid_area_hash("nowhere"), &s, &e);
    assert_int_equal(s, 0);
    fx_grid_area_side(&l, fx_grid_area_hash("content"), &s, &e);
    fx_grid_names_resolve(&l, NULL, 1, 3, &s, &e);
    assert_int_equal(s, 2); assert_int_equal(e, 3);
}

/* grid-column / grid-row line placement (spec/grid_areas.md section 6). */
static void test_grid_line_side(void **state) {
    (void)state;
    int v = 77;
    assert_int_equal(fx_grid_line_side("auto", &v), 1);   assert_int_equal(v, FX_GL_AUTO);
    assert_int_equal(fx_grid_line_side(" 3 ", &v), 1);    assert_int_equal(v, 3);
    assert_int_equal(fx_grid_line_side("-1", &v), 1);     assert_int_equal(v, -1);
    assert_int_equal(fx_grid_line_side("span 12", &v), 1);
    assert_int_equal(v, FX_GL_SPAN_BASE + 12);
    assert_int_equal(fx_grid_line_side("SPAN  2", &v), 1);
    assert_int_equal(v, FX_GL_SPAN_BASE + 2);
    v = 77;
    /* fail closed, *out untouched */
    assert_int_equal(fx_grid_line_side("0", &v), 0);
    assert_int_equal(fx_grid_line_side("span 0", &v), 0);
    assert_int_equal(fx_grid_line_side("span", &v), 0);
    assert_int_equal(fx_grid_line_side("inherit", &v), 0);
    assert_int_equal(fx_grid_line_side("a\\62", &v), 0);
    assert_int_equal(fx_grid_line_side("2 main", &v), 0);
    assert_int_equal(fx_grid_line_side("1.5", &v), 0);
    assert_int_equal(fx_grid_line_side("", &v), 0);
    assert_int_equal(fx_grid_line_side(NULL, &v), 0);
    assert_int_equal(v, 77);
    /* anti-DoS: an absurd count clamps (like every other CSS factor), never wraps */
    assert_int_equal(fx_grid_line_side("span 99999999999999999999", &v), 1);
    assert_int_equal(v, FX_GL_SPAN_BASE + FX_GL_SPAN_MAX);
    assert_int_equal(fx_grid_line_side("-99999", &v), 1);
    assert_int_equal(v, -FX_GL_LINE_MAX);
}

static void test_grid_line_parse(void **state) {
    (void)state;
    int s = 9, e = 9;
    assert_int_equal(fx_grid_line_parse("auto/span 12", &s, &e), 1);
    assert_int_equal(s, FX_GL_AUTO); assert_int_equal(e, FX_GL_SPAN_BASE + 12);
    assert_int_equal(fx_grid_line_parse("1 / -1", &s, &e), 1);
    assert_int_equal(s, 1); assert_int_equal(e, -1);
    assert_int_equal(fx_grid_line_parse("2", &s, &e), 1);
    assert_int_equal(s, 2); assert_int_equal(e, FX_GL_AUTO);
    assert_int_equal(fx_grid_line_parse("span 3", &s, &e), 1);
    assert_int_equal(s, FX_GL_SPAN_BASE + 3); assert_int_equal(e, FX_GL_AUTO);
    s = e = 9;
    assert_int_equal(fx_grid_line_parse("1/2/3", &s, &e), 0);
    assert_int_equal(fx_grid_line_parse("1/", &s, &e), 0);
    assert_int_equal(fx_grid_line_parse("/2", &s, &e), 0);
    assert_int_equal(fx_grid_line_parse("a/2 b", &s, &e), 0);
    assert_int_equal(s, 9); assert_int_equal(e, 9);
}

static void test_grid_line_resolve_table(void **state) {
    (void)state;
    const int S = FX_GL_SPAN_BASE;
    static const struct { int s, e, n, pos, span; } t[] = {
        { 0, 0, 12, -1, 1 },        /* auto / auto */
        { S + 6, 0, 12, -1, 6 },    /* span 6 */
        { 0, S + 6, 12, -1, 6 },    /* auto / span 6 */
        { 2, 0, 12, 1, 1 },
        { 1, 3, 12, 0, 2 },
        { 1, -1, 12, 0, 12 },
        { 3, 1, 12, 0, 2 },         /* swapped */
        { 2, 2, 12, 1, 1 },         /* equal => span 1 */
        { 2, S + 3, 12, 1, 3 },
        { S + 2, 5, 12, 2, 2 },     /* span counts TOWARD the line */
        { S + 2, S + 7, 12, -1, 2 },/* two spans: start wins */
        { -1, 0, 4, 4, 1 },         /* -1 is line 5 of a 4-track grid */
        { 1, -1, 0, 0, FX_GL_SPAN_MAX }, /* -1, tracks unknown: to the last line */
        { 1, -2, 0, 0, 1 },         /* other negatives unknown: that side is auto */
        { -1, 0, 0, -1, 1 },
        { S + 9, 2, 12, 0, 1 },     /* span past line 1 clamps at line 1 */
    };
    for (size_t i = 0; i < sizeof t / sizeof t[0]; ++i) {
        int pos = 42, span = 42;
        fx_grid_line_resolve(t[i].s, t[i].e, t[i].n, &pos, &span);
        assert_int_equal(pos, t[i].pos);
        assert_int_equal(span, t[i].span);
    }
}

/* A fixed column with an AUTO row is placed with the cursor (CSS Grid 1 8.5 step
 * 4), not pinned to row 0 -- three `grid-column: 1 / -1` banners stack. */
static void test_grid_place_fixed_col_auto_row(void **state) {
    (void)state;
    size_t row[4], col[4];
    const int span[4] = { 3, 1, 1, 3 };
    const int frow[4] = { -1, -1, -1, -1 };
    const int fcol[4] = { 0, -1, -1, 0 };
    assert_int_equal(fx_grid_place_span(4, 3, span, NULL, frow, fcol, row, col), FX_OK);
    assert_int_equal(row[0], 0); assert_int_equal(col[0], 0);
    assert_int_equal(row[1], 1); assert_int_equal(col[1], 0);
    assert_int_equal(row[2], 1); assert_int_equal(col[2], 1);
    assert_int_equal(row[3], 2); assert_int_equal(col[3], 0);
}

/* Fixed row + auto column takes the first free column of that row; the tab-stack
 * idiom (every panel at 1/1) puts all of them in the same cell. */
static void test_grid_place_fixed_row_auto_col_and_stack(void **state) {
    (void)state;
    size_t row[3], col[3];
    const int frow[3] = { 0, 0, -1 };
    const int fcol[3] = { -1, -1, -1 };
    assert_int_equal(fx_grid_place_span(3, 3, NULL, NULL, frow, fcol, row, col), FX_OK);
    assert_int_equal(row[0], 0); assert_int_equal(col[0], 0);
    assert_int_equal(row[1], 0); assert_int_equal(col[1], 1);
    const int srow[3] = { 0, 0, 0 };
    const int scol[3] = { 0, 0, 0 };
    assert_int_equal(fx_grid_place_span(3, 4, NULL, NULL, srow, scol, row, col), FX_OK);
    for (int i = 0; i < 3; ++i) { assert_int_equal(row[i], 0); assert_int_equal(col[i], 0); }
}

/* Both arrays NULL must reproduce the old contract exactly, so no grid without
 * named areas changes. */
static void test_grid_place_null_fixed_is_unchanged(void **state) {
    (void)state;
    size_t row[5], col[5];
    assert_int_equal(fx_grid_place_span(5, 3, NULL, NULL, NULL, NULL, row, col), FX_OK);
    for (size_t i = 0; i < 5; ++i) {
        assert_int_equal(row[i], i / 3);
        assert_int_equal(col[i], i % 3);
    }
}

/* An explicit cell outside the grid is clamped into range rather than dropped: a
 * visible item at the edge beats a vanished one. */
static void test_grid_place_explicit_out_of_range_clamps(void **state) {
    (void)state;
    size_t row[1], col[1];
    const int frow[1] = { 3 };
    const int fcol[1] = { 99 };
    assert_int_equal(fx_grid_place_span(1, 2, NULL, NULL, frow, fcol, row, col), FX_OK);
    assert_int_equal(row[0], 3);
    assert_int_equal(col[0], 1);   /* clamped to the last column */
}

/* Flexbox 8.1: auto margins take the positive free space before justify-content. */
static void test_auto_margins_push_right_and_center(void **state) {
    (void)state;
    fx_item it[3] = { { 40, 0, 1, 0, 0 }, { 40, 0, 1, 0, 0 }, { 40, 0, 1, 0, 0 } };
    fx_result r[3];
    assert_int_equal(fx_flex_line(it, 3, 300.0, 10.0, FX_JUSTIFY_CENTER, r), FX_OK);
    unsigned char al[3] = { 0, 0, 1 }, ar[3] = { 0, 0, 0 };
    assert_int_equal(fx_auto_margins(r, 3, al, ar, 300.0, 10.0), FX_OK);
    assert_item(r[0], 0.0, 40.0);
    assert_item(r[1], 50.0, 40.0);
    assert_item(r[2], 260.0, 40.0);

    fx_item one[1] = { { 100, 0, 1, 0, 0 } };
    fx_result c[1];
    assert_int_equal(fx_flex_line(one, 1, 300.0, 0.0, FX_JUSTIFY_START, c), FX_OK);
    unsigned char bl[1] = { 1 }, br[1] = { 1 };
    assert_int_equal(fx_auto_margins(c, 1, bl, br, 300.0, 0.0), FX_OK);
    assert_item(c[0], 100.0, 100.0);

    /* No auto margin, or no free space: positions untouched. */
    unsigned char z[3] = { 0, 0, 0 };
    fx_result keep[3] = { {5, 40}, {60, 40}, {110, 40} };
    assert_int_equal(fx_auto_margins(keep, 3, z, z, 300.0, 10.0), FX_OK);
    assert_item(keep[1], 60.0, 40.0);
    fx_result full[1] = { {0, 300} };
    assert_int_equal(fx_auto_margins(full, 1, bl, br, 300.0, 0.0), FX_OK);
    assert_item(full[0], 0.0, 300.0);
    /* Fail closed. */
    assert_int_equal(fx_auto_margins(NULL, 1, bl, br, 300.0, 0.0), FX_ERR_NULL_ARG);
    assert_int_equal(fx_auto_margins(c, 1, bl, br, -1.0, 0.0), FX_ERR_RANGE);
}


/* --- flex column placement (spec/flex_layout.md, tanda 40) --- */
static void test_column_place_stack_and_justify(void **state) {
    (void)state;
    double y[3], h[3], ext = -1.0;
    const double h2[2] = { 20.0, 30.0 };
    assert_int_equal(fx_column_place(h2, NULL, 2, 10.0, 0.0, FX_JUSTIFY_CENTER, 0,
                                     y, h, &ext), FX_OK);
    assert_true(y[0] == 0.0 && y[1] == 30.0 && ext == 60.0);
    const double h1[1] = { 20.0 };
    assert_int_equal(fx_column_place(h1, NULL, 1, 0.0, 100.0, FX_JUSTIFY_CENTER, 0,
                                     y, h, &ext), FX_OK);
    assert_true(y[0] == 40.0 && ext == 60.0);
    fx_column_place(h1, NULL, 1, 0.0, 100.0, FX_JUSTIFY_END, 0, y, h, &ext);
    assert_true(y[0] == 80.0);
    const double hh[2] = { 20.0, 20.0 }, gr[2] = { 0.0, 1.0 };
    fx_column_place(hh, gr, 2, 0.0, 100.0, FX_JUSTIFY_START, 0, y, h, &ext);
    assert_true(h[0] == 20.0 && h[1] == 80.0 && y[0] == 0.0 && y[1] == 20.0 && ext == 100.0);
    const double h10[2] = { 10.0, 10.0 };
    fx_column_place(h10, NULL, 2, 0.0, 50.0, FX_JUSTIFY_SPACE_BETWEEN, 0, y, h, &ext);
    assert_true(y[0] == 0.0 && y[1] == 40.0);
    const double hr[2] = { 10.0, 20.0 };
    fx_column_place(hr, NULL, 2, 0.0, 0.0, FX_JUSTIFY_START, 1, y, h, &ext);
    assert_true(y[0] == 20.0 && y[1] == 0.0 && ext == 30.0);
    /* overfull: free < 0 is treated as 0 */
    fx_column_place(h2, NULL, 2, 0.0, 10.0, FX_JUSTIFY_CENTER, 0, y, h, &ext);
    assert_true(y[0] == 0.0);
    assert_int_equal(fx_column_place(h2, NULL, 2, 0.0, 0.0, 0, 0, NULL, h, &ext),
                     FX_ERR_NULL_ARG);
}

static void test_cross_offset(void **state) {
    (void)state;
    assert_true(fx_cross_offset(1000.0, 280.0, 1, 0, 0) == 360.0);
    assert_true(fx_cross_offset(1000.0, 280.0, 2, 0, 0) == 720.0);
    assert_true(fx_cross_offset(1000.0, 280.0, 0, 0, 0) == 0.0);
    assert_true(fx_cross_offset(1000.0, 280.0, 3, 0, 0) == 0.0);
    assert_true(fx_cross_offset(1000.0, 280.0, 0, 1, 1) == 360.0);
    assert_true(fx_cross_offset(1000.0, 280.0, 0, 1, 0) == 720.0);
    assert_true(fx_cross_offset(100.0, 280.0, 1, 0, 0) == 0.0);
}


/* Auto margins on the main axis of a column absorb the free space before
 * justify-content (Flexbox 8.1): `footer{margin-top:auto}` sits at the bottom. */
static void test_column_place_auto_margins(void **state) {
    (void)state;
    double y[3], h[3], ext = 0.0;
    const double hh[2] = { 20.0, 20.0 };
    const int ma[2] = { 0, FX_MAUTO_TOP };
    assert_int_equal(fx_column_place_m(hh, NULL, ma, 2, 0.0, 100.0, FX_JUSTIFY_CENTER, 0,
                                       y, h, &ext), FX_OK);
    assert_true(y[0] == 0.0 && y[1] == 80.0 && ext == 100.0);
    const int mb[2] = { FX_MAUTO_TOP | FX_MAUTO_BOTTOM, 0 };
    fx_column_place_m(hh, NULL, mb, 2, 0.0, 100.0, FX_JUSTIFY_START, 0, y, h, &ext);
    assert_true(y[0] == 30.0 && y[1] == 80.0);
    /* grow takes the space first: nothing left for the auto margin */
    const double gr[2] = { 1.0, 0.0 };
    fx_column_place_m(hh, gr, ma, 2, 0.0, 100.0, FX_JUSTIFY_START, 0, y, h, &ext);
    assert_true(h[0] == 80.0 && y[1] == 80.0);
}

/* fx_col_free_split: grow first, proportionally; auto margins only when nothing
 * grows (Flexbox 9.7 then 8.1). */
static void test_col_free_split(void **state) {
    (void)state;
    double b[2], g[2], a[2];
    int grow1[2] = { 100, 300 }, m0[2] = { 0, 0 };
    assert_int_equal(fx_col_free_split(100.0, grow1, m0, 2, b, g, a), FX_OK);
    assert_true(g[0] > 24.99 && g[0] < 25.01 && g[1] > 74.99 && g[1] < 75.01);
    assert_true(b[0] == 0.0 && b[1] == 0.0 && a[0] == 0.0 && a[1] == 0.0);
    int grow0[2] = { 0, 0 }, mt[2] = { FX_MAUTO_TOP, 0 };
    assert_int_equal(fx_col_free_split(100.0, grow0, mt, 2, b, g, a), FX_OK);
    assert_true(b[0] > 99.99 && b[1] == 0.0 && g[0] == 0.0 && a[0] == 0.0);
    int mtb[2] = { FX_MAUTO_TOP, FX_MAUTO_BOTTOM };
    assert_int_equal(fx_col_free_split(100.0, grow0, mtb, 2, b, g, a), FX_OK);
    assert_true(b[0] > 49.99 && b[0] < 50.01 && a[1] > 49.99 && a[1] < 50.01);
    /* A grower takes everything: the auto margins get nothing. */
    int grow2[2] = { 0, 100 };
    assert_int_equal(fx_col_free_split(100.0, grow2, mt, 2, b, g, a), FX_OK);
    assert_true(b[0] == 0.0 && g[1] > 99.99);
    assert_int_equal(fx_col_free_split(-5.0, grow1, mt, 2, b, g, a), FX_OK);
    assert_true(g[0] == 0.0 && g[1] == 0.0 && b[0] == 0.0);
    assert_int_equal(fx_col_free_split(10.0, grow1, mt, 2, NULL, g, a), FX_ERR_NULL_ARG);
}

/* Flexbox 9.7: a minimum or a maximum bounds the result, it is never the base that grows. */
static void test_flex_bounds_do_not_shift_the_share(void **state) {
    (void)state;
    fx_result r[3];
    fx_item a[2] = { { 0, 1, 1, 240, 600 }, { 0, 1, 1, 0, 0 } };
    assert_int_equal(fx_flex_line(a, 2, 864, 0, FX_JUSTIFY_START, r), FX_OK);
    assert_double_equal(r[0].size, 432, 1e-6);
    assert_double_equal(r[1].size, 432, 1e-6);
    /* The minimum binds: frozen there, the other takes the rest. */
    assert_int_equal(fx_flex_line(a, 2, 300, 0, FX_JUSTIFY_START, r), FX_OK);
    assert_double_equal(r[0].size, 240, 1e-6);
    assert_double_equal(r[1].size, 60, 1e-6);
    /* The maximum binds while growing. */
    fx_item b[3] = { { 0, 1, 1, 0, 100 }, { 0, 1, 1, 0, 0 }, { 0, 2, 1, 0, 0 } };
    assert_int_equal(fx_flex_line(b, 3, 700, 0, FX_JUSTIFY_START, r), FX_OK);
    assert_double_equal(r[0].size, 100, 1e-6);
    assert_double_equal(r[1].size, 200, 1e-6);
    assert_double_equal(r[2].size, 400, 1e-6);
    /* Grow factors that add up to less than one take that fraction of the free space. */
    fx_item c[1] = { { 100, 0.5, 1, 0, 0 } };
    assert_int_equal(fx_flex_line(c, 1, 300, 0, FX_JUSTIFY_START, r), FX_OK);
    assert_double_equal(r[0].size, 200, 1e-6);
    /* An item whose base is over its maximum does not shrink further than its line needs. */
    fx_item d[2] = { { 500, 0, 1, 0, 200 }, { 100, 0, 1, 0, 0 } };
    assert_int_equal(fx_flex_line(d, 2, 400, 0, FX_JUSTIFY_START, r), FX_OK);
    assert_double_equal(r[0].size, 200, 1e-6);
    assert_double_equal(r[1].size, 100, 1e-6);
}

/* Flexbox 4.1: an absolutely positioned child of a flex container is placed, for its static
 * position, as if it were the sole flex item: justify-content on the main axis, align-items
 * on the cross axis (uBlock Origin Lite's slider knob: align-items:center, no top). */
static void test_abspos_static_in_flex(void **state) {
    (void)state;
    double dx = -1, dy = -1;
    fx_abspos_static(FX_JUSTIFY_START, 0, 0, 243, 60, 60, 30, &dx, &dy);
    assert_true(dx == 0 && dy == 0);                    /* unset align-items = stretch = start */
    fx_abspos_static(FX_JUSTIFY_START, 5 /* CSS_AK_CENTER */, 1 /* row */, 243, 60, 60, 30, &dx, &dy);
    assert_true(dx == 0 && dy == 15);
    fx_abspos_static(FX_JUSTIFY_CENTER, 5, 0, 243, 60, 60, 30, &dx, &dy);
    assert_true(dx == 91.5 && dy == 15);
    fx_abspos_static(FX_JUSTIFY_END, 4 /* CSS_AK_END */, 0, 243, 60, 60, 30, &dx, &dy);
    assert_true(dx == 183 && dy == 30);
    fx_abspos_static(FX_JUSTIFY_SPACE_BETWEEN, 0, 0, 243, 60, 60, 30, &dx, &dy);
    assert_true(dx == 0 && dy == 0);                    /* sole item: space-between = start */
    fx_abspos_static(FX_JUSTIFY_SPACE_AROUND, 0, 0, 243, 60, 60, 30, &dx, &dy);
    assert_true(dx == 91.5);                            /* ...space-around/evenly = center */
    /* column: justify runs down, align-items across */
    fx_abspos_static(FX_JUSTIFY_CENTER, 5, 3 /* column */, 243, 60, 60, 30, &dx, &dy);
    assert_true(dx == 91.5 && dy == 15);
    fx_abspos_static(FX_JUSTIFY_END, 0, 3, 243, 60, 60, 30, &dx, &dy);
    assert_true(dx == 0 && dy == 30);
    /* an item bigger than the container overflows on the end side, never negative from start */
    fx_abspos_static(FX_JUSTIFY_START, 5, 0, 100, 20, 60, 30, &dx, &dy);
    assert_true(dy == -5);                               /* centred overflow, as Firefox */
    fx_abspos_static(FX_JUSTIFY_START, 5, 0, 100, 20, 60, 30, NULL, NULL);   /* no crash */
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_flex_bounds_do_not_shift_the_share),
        cmocka_unit_test(test_column_place_stack_and_justify),
        cmocka_unit_test(test_cross_offset),
        cmocka_unit_test(test_column_place_auto_margins),
        cmocka_unit_test(test_col_free_split),
        cmocka_unit_test(test_grow_equal),
        cmocka_unit_test(test_grow_weighted),
        cmocka_unit_test(test_shrink_equal),
        cmocka_unit_test(test_shrink_with_min_clamp),
        cmocka_unit_test(test_gap_start),
        cmocka_unit_test(test_justify_center),
        cmocka_unit_test(test_justify_end),
        cmocka_unit_test(test_justify_space_between),
        cmocka_unit_test(test_justify_space_around),
        cmocka_unit_test(test_justify_space_evenly),
        cmocka_unit_test(test_space_between_single_item_is_start),
        cmocka_unit_test(test_negative_fields_clamped),
        cmocka_unit_test(test_flex_zero_items_is_noop),
        cmocka_unit_test(test_flex_errors),
        cmocka_unit_test(test_grid_columns),
        cmocka_unit_test(test_grid_columns_too_narrow_clamps_to_zero),
        cmocka_unit_test(test_grid_columns_edges),
        cmocka_unit_test(test_grid_cell),
        cmocka_unit_test(test_grid_weighted_fr),
        cmocka_unit_test(test_grid_weighted_fixed_px_reserved_first),
        cmocka_unit_test(test_grid_weighted_all_auto_matches_equal),
        cmocka_unit_test(test_grid_weighted_fixed_overflow_zeroes_fr),
        cmocka_unit_test(test_grid_weighted_errors),
        cmocka_unit_test(test_grid_place_span_basic),
        cmocka_unit_test(test_grid_place_span_wraps_when_it_does_not_fit),
        cmocka_unit_test(test_grid_place_span_clamps_and_defaults),
        cmocka_unit_test(test_grid_place_below_a_tall_named_item),
        cmocka_unit_test(test_grid_place_rowspan),
        cmocka_unit_test(test_float_pack_left),
        cmocka_unit_test(test_float_pack_wrap_full_width_stack),
        cmocka_unit_test(test_float_pack_wrap_fits_matches_v1),
        cmocka_unit_test(test_float_pack_wrap_partial),
        cmocka_unit_test(test_float_pack_wrap_errors),
        cmocka_unit_test(test_float_pack_left_and_right),
        cmocka_unit_test(test_float_pack_two_right),
        cmocka_unit_test(test_float_pack_m_holy_grail_pull_up),
        cmocka_unit_test(test_float_pack_m_zero_margins_match_wrap),
        cmocka_unit_test(test_float_pack_m_positive_margin_widens),
        cmocka_unit_test(test_float_pack_m_right_float_negative_margin),
        cmocka_unit_test(test_float_pack_m_errors),
        cmocka_unit_test(test_float_pack_mq_percent_quantum),
        cmocka_unit_test(test_grid_minmax_mdn),
        cmocka_unit_test(test_grid_minmax_fr_floor),
        cmocka_unit_test(test_grid_minmax_legacy_identical),
        cmocka_unit_test(test_float_pack_edges),
        cmocka_unit_test(test_justify_name),
        cmocka_unit_test(test_float_insets_left_overlapping_line),
        cmocka_unit_test(test_float_insets_line_past_bottom_is_full_width),
        cmocka_unit_test(test_float_insets_right),
        cmocka_unit_test(test_float_insets_both_sides_take_the_tightest),
        cmocka_unit_test(test_float_insets_never_starve_the_line),
        cmocka_unit_test(test_float_insets_edges),
        cmocka_unit_test(test_auto_min_size_is_min_content),
        cmocka_unit_test(test_multicol_used_counts),
        cmocka_unit_test(test_multicol_used_edges),
        cmocka_unit_test(test_area_hash_basics),
        cmocka_unit_test(test_areas_parse_and_resolve),
        cmocka_unit_test(test_areas_null_cell),
        cmocka_unit_test(test_areas_rect_spans_rows_and_cols),
        cmocka_unit_test(test_areas_non_rectangular_is_rejected),
        cmocka_unit_test(test_areas_parse_fails_closed),
        cmocka_unit_test(test_areas_parse_bounds),
        cmocka_unit_test(test_grid_place_explicit_cells),
        cmocka_unit_test(test_grid_place_null_fixed_is_unchanged),
        cmocka_unit_test(test_grid_place_explicit_out_of_range_clamps),
        cmocka_unit_test(test_multicol_balance),
        cmocka_unit_test(test_auto_margins_push_right_and_center),
        cmocka_unit_test(test_autofill_count),
        cmocka_unit_test(test_grid_column_count_for_column_flow),
        cmocka_unit_test(test_grid_line_side),
        cmocka_unit_test(test_grid_line_names),
        cmocka_unit_test(test_grid_line_parse),
        cmocka_unit_test(test_grid_line_resolve_table),
        cmocka_unit_test(test_grid_place_fixed_col_auto_row),
        cmocka_unit_test(test_grid_place_fixed_row_auto_col_and_stack),
        cmocka_unit_test(test_abspos_static_in_flex),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
