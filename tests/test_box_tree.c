/*
 * test_box_tree — CMocka suite for the pure recursive block/flex/grid layout.
 *
 * Builds small trees by hand (leaf content heights, margins, flex factors) and
 * asserts the resolved rectangles: block stacking with margin collapsing and
 * padding, flex row with grow/justify/gap, grid rows/columns, nesting, display:none
 * skipping, the leaf base case, and the fail-closed edges (NULL, depth/children
 * caps, bad grid columns).
 */

#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#include <cmocka.h>

#include "box_tree.h"
#include "page_view.h"   /* pv_box_def for Stage 2 positioning tests */
#include "css.h"         /* CSS_VIS_* for the Stage 2b visibility-gate tests */

static int dbl_eq(double a, double b) {
    double d = a - b;
    return d < 1e-6 && d > -1e-6;
}

static void assert_rect(const bt_node *n, double x, double y, double w, double h) {
    assert_true(dbl_eq(n->x, x));
    assert_true(dbl_eq(n->y, y));
    assert_true(dbl_eq(n->w, w));
    assert_true(dbl_eq(n->h, h));
}

static void test_null_root(void **state) {
    (void)state;
    assert_int_equal(bt_layout(NULL, 200), BT_ERR_NULL_ARG);
}

static void test_leaf(void **state) {
    (void)state;
    bt_node root = { .display = BX_DISPLAY_BLOCK, .content_h = 50 };
    assert_int_equal(bt_layout(&root, 200), BT_OK);
    assert_rect(&root, 0, 0, 200, 50);
}

static void test_leaf_with_padding(void **state) {
    (void)state;
    bt_node leaf = { .display = BX_DISPLAY_BLOCK, .content_h = 30 };
    bt_node root = {
        .display = BX_DISPLAY_BLOCK,
        .padding = { 10, 10, 10, 10 },
        .children = &leaf, .child_count = 1,
    };
    assert_int_equal(bt_layout(&root, 200), BT_OK);
    /* content width = 200 - 20 = 180; child at the padding origin. */
    assert_rect(&leaf, 10, 10, 180, 30);
    assert_true(dbl_eq(root.h, 50)); /* 10 + 30 + 10 */
    assert_true(dbl_eq(root.w, 200));
}

static void test_block_stacking_with_collapse(void **state) {
    (void)state;
    bt_node kids[2] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 20 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 30, .margin = { .top = 10 } },
    };
    bt_node root = { .display = BX_DISPLAY_BLOCK, .children = kids, .child_count = 2 };
    assert_int_equal(bt_layout(&root, 200), BT_OK);
    assert_rect(&kids[0], 0, 0, 200, 20);
    assert_rect(&kids[1], 0, 30, 200, 30); /* 20 + collapsed top margin 10 */
    assert_true(dbl_eq(root.h, 60));
}

static void test_flex_row_grow(void **state) {
    (void)state;
    bt_node kids[2] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 40, .basis = 100, .grow = 1, .shrink = 1 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 60, .basis = 100, .grow = 1, .shrink = 1 },
    };
    bt_node root = {
        .display = BX_DISPLAY_FLEX, .justify = FX_JUSTIFY_START,
        .children = kids, .child_count = 2,
    };
    assert_int_equal(bt_layout(&root, 300), BT_OK);
    /* free 100 split evenly -> 150 each, laid side by side */
    assert_rect(&kids[0], 0, 0, 150, 40);
    assert_rect(&kids[1], 150, 0, 150, 60);
    assert_true(dbl_eq(root.h, 60));   /* tallest child */
    assert_true(dbl_eq(root.w, 300));
}

/* Flexbox 8.1: an item's auto margin takes the free space before justify-content
 * (the `.push-right{margin-left:auto}` nav idiom). */
static void test_flex_auto_margin_pushes_item(void **state) {
    (void)state;
    bt_node kids[3] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .basis = 50, .shrink = 1 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .basis = 50, .shrink = 1 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .basis = 50, .shrink = 1,
          .mauto = BT_MAUTO_LEFT },
    };
    bt_node root = {
        .display = BX_DISPLAY_FLEX, .justify = FX_JUSTIFY_CENTER, .gap = 10,
        .children = kids, .child_count = 3,
    };
    assert_int_equal(bt_layout(&root, 300), BT_OK);
    assert_rect(&kids[0], 0, 0, 50, 20);
    assert_rect(&kids[1], 60, 0, 50, 20);
    assert_rect(&kids[2], 250, 0, 50, 20);
}

/* `grid-template-rows: 0fr` closes an accordion: an item that may give takes no height, one with an
 * automatic minimum keeps its content, and 1fr opens both. */
static void test_grid_zero_fr_row(void **state) {
    (void)state;
    int track[1] = { -1 };
    bt_node kid = { .display = BX_DISPLAY_BLOCK, .content_h = 40, .gives = 1, .align = BT_ALIGN_STRETCH };
    bt_node root = { .display = BX_DISPLAY_GRID, .grid_cols = 1, .grid_rows = 1, .grid_row_track = track,
                     .grid_nrow_track = 1, .children = &kid, .child_count = 1 };
    assert_int_equal(bt_layout(&root, 100), BT_OK);
    assert_true(dbl_eq(root.h, 0));
    assert_true(dbl_eq(kid.h, 0));
    kid.gives = 0;
    assert_int_equal(bt_layout(&root, 100), BT_OK);
    assert_true(dbl_eq(root.h, 40));
    kid.gives = 1;
    track[0] = -100;
    assert_int_equal(bt_layout(&root, 100), BT_OK);
    assert_true(dbl_eq(root.h, 40));
    track[0] = -1;
    root.inner_h = 60;
    assert_int_equal(bt_layout(&root, 100), BT_OK);
    assert_true(dbl_eq(kid.h, 0));
}

static void test_abs_auto_offset(void **state) {
    (void)state;
    assert_true(bt_abs_auto_offset(40, 1, 1, 0) == 20);
    assert_true(bt_abs_auto_offset(40, 1, 0, 0) == 40);
    assert_true(bt_abs_auto_offset(40, 0, 1, 0) == 0);
    assert_true(bt_abs_auto_offset(-40, 1, 1, 1) == 0);     /* 10.3.7: start-aligned when it overflows */
    assert_true(bt_abs_auto_offset(-40, 1, 1, 0) == -20);
}

/* On the cross axis of a row they take the free space whatever the alignment says (Flexbox 8.1). */
static void test_flex_cross_auto_margins(void **state) {
    (void)state;
    static const struct { int mauto, align; double y, h; } want[] = {
        { BT_MAUTO_BOTTOM, BT_ALIGN_CENTER, 0, 20 }, { BT_MAUTO_TOP, BT_ALIGN_START, 80, 20 },
        { BT_MAUTO_TOP | BT_MAUTO_BOTTOM, BT_ALIGN_END, 40, 20 }, { BT_MAUTO_TOP, BT_ALIGN_STRETCH, 80, 20 },
        { 0, BT_ALIGN_STRETCH, 0, 100 },
    };
    for (size_t k = 0; k < sizeof want / sizeof *want; ++k) {
        bt_node kid = { .display = BX_DISPLAY_BLOCK, .content_h = 20, .basis = 50, .shrink = 1,
                        .mauto = want[k].mauto, .align = want[k].align };
        bt_node root = { .display = BX_DISPLAY_FLEX, .inner_h = 100, .children = &kid, .child_count = 1 };
        assert_int_equal(bt_layout(&root, 300), BT_OK);
        assert_rect(&kid, 0, want[k].y, 50, want[k].h);
    }
}

static void test_flex_gap_and_justify_center(void **state) {
    (void)state;
    bt_node kids[2] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .basis = 100, .grow = 0, .shrink = 1 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .basis = 100, .grow = 0, .shrink = 1 },
    };
    bt_node root = {
        .display = BX_DISPLAY_FLEX, .justify = FX_JUSTIFY_CENTER, .gap = 20,
        .children = kids, .child_count = 2,
    };
    assert_int_equal(bt_layout(&root, 300), BT_OK);
    /* used = 200 + gap 20 = 220; leftover 80; center start 40 */
    assert_rect(&kids[0], 40, 0, 100, 20);
    assert_rect(&kids[1], 160, 0, 100, 20);
}

static void test_flex_wrap_two_lines(void **state) {
    (void)state;
    /* 3 items of basis 100 in a 250px line: the 3rd (100+10+100+10+100=320 > 250)
     * overflows and starts a new line. */
    bt_node kids[3] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .basis = 100 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 30, .basis = 100 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 15, .basis = 100 },
    };
    bt_node root = {
        .display = BX_DISPLAY_FLEX, .wrap = 1, .gap = 10,
        .children = kids, .child_count = 3,
    };
    assert_int_equal(bt_layout(&root, 250), BT_OK);
    /* line 1: items 0,1 side by side, height = tallest (30). */
    assert_rect(&kids[0], 0,   0, 100, 20);
    assert_rect(&kids[1], 110, 0, 100, 30);
    /* line 2: item 2 alone, below line 1 + cross gap (falls back to `gap` = 10). */
    assert_rect(&kids[2], 0, 40, 100, 15);
    assert_true(dbl_eq(root.h, 55)); /* 30 + 10 + 15 */
}

static void test_flex_nowrap_default_single_line_unchanged(void **state) {
    (void)state;
    /* wrap == 0 (the zero-init default): identical to the pre-wrap behaviour even
     * when items overflow the line (flex_layout shrinks them instead). */
    bt_node kids[3] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .basis = 100, .shrink = 1 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 30, .basis = 100, .shrink = 1 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 15, .basis = 100, .shrink = 1 },
    };
    bt_node root = {
        .display = BX_DISPLAY_FLEX, .gap = 10,
        .children = kids, .child_count = 3,
    };
    assert_int_equal(bt_layout(&root, 250), BT_OK);
    assert_true(dbl_eq(kids[0].y, 0));
    assert_true(dbl_eq(kids[1].y, 0));
    assert_true(dbl_eq(kids[2].y, 0));           /* all on ONE line */
    assert_true(dbl_eq(root.h, 30));             /* tallest of the three */
}

static void test_flex_wrap_reverse_two_lines(void **state) {
    (void)state;
    /* Same 3 items as test_flex_wrap_two_lines, but wrap_reverse = 1: the first
     * line (items 0,1) goes to the BOTTOM, the second line (item 2) at the TOP. */
    bt_node kids[3] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .basis = 100 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 30, .basis = 100 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 15, .basis = 100 },
    };
    bt_node root = {
        .display = BX_DISPLAY_FLEX, .wrap = 1, .wrap_reverse = 1, .gap = 10,
        .children = kids, .child_count = 3,
    };
    assert_int_equal(bt_layout(&root, 250), BT_OK);
    /* Total = 30 + 10 + 15 = 55. Reverse: line 1 (h=15) at top y=0, line 0 (h=30)
     * at bottom y=25 (15+10). item y relative to line base accounts for align. */
    assert_rect(&kids[2], 0,   0, 100, 15);  /* line 1 at top */
    assert_rect(&kids[0], 0,  25, 100, 20);  /* line 0 at bottom */
    assert_rect(&kids[1], 110, 25, 100, 30);
    assert_true(dbl_eq(root.h, 55));
}

/* flex-direction:row-reverse: main start is the right edge, also for wrapping and auto margins. */
static void test_flex_row_reverse(void **state) {
    (void)state;
    bt_node kids[3] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .basis = 100 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .basis = 80 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .basis = 60 },
    };
    bt_node root = { .display = BX_DISPLAY_FLEX, .wrap = 1, .row_reverse = 1, .gap = 10,
                     .children = kids, .child_count = 3 };
    assert_int_equal(bt_layout(&root, 300), BT_OK);
    assert_rect(&kids[0], 200, 0, 100, 20);
    assert_rect(&kids[1], 110, 0, 80, 20);
    assert_rect(&kids[2], 40, 0, 60, 20);
    assert_int_equal(bt_layout(&root, 200), BT_OK);
    assert_rect(&kids[1], 10, 0, 80, 20);
    assert_rect(&kids[2], 140, 30, 60, 20);       /* the last item wraps, at the right */
    root.wrap = 0;
    kids[1].mauto = BT_MAUTO_LEFT;                 /* free space between 2 and 3 */
    assert_int_equal(bt_layout(&root, 300), BT_OK);
    assert_rect(&kids[1], 110, 0, 80, 20);
    assert_rect(&kids[2], 0, 0, 60, 20);
    assert_int_equal(kids[1].mauto, BT_MAUTO_LEFT);
}

static void test_flex_wrap_row_gap_distinct_from_gap(void **state) {
    (void)state;
    bt_node kids[3] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .basis = 200 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .basis = 200 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .basis = 200 },
    };
    bt_node root = {
        .display = BX_DISPLAY_FLEX, .wrap = 1, .gap = 10,
        .has_row_gap = 1, .row_gap = 50,
        .children = kids, .child_count = 3,
    };
    /* 250px line: each item (basis 200) alone on its own line (200+10+200 > 250). */
    assert_int_equal(bt_layout(&root, 250), BT_OK);
    assert_true(dbl_eq(kids[0].y, 0));
    assert_true(dbl_eq(kids[1].y, 70));   /* 20 + row_gap 50, NOT gap 10 */
    assert_true(dbl_eq(kids[2].y, 140));
    assert_true(dbl_eq(root.h, 160));     /* 3*20 + 2*50 */
}

static void test_flex_cross_axis_align(void **state) {
    (void)state;
    bt_node kids[3] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 40, .basis = 50, .align = BT_ALIGN_START },
        { .display = BX_DISPLAY_BLOCK, .content_h = 10, .basis = 50, .align = BT_ALIGN_CENTER },
        { .display = BX_DISPLAY_BLOCK, .content_h = 10, .basis = 50, .align = BT_ALIGN_END },
    };
    bt_node root = {
        .display = BX_DISPLAY_FLEX, .gap = 0,
        .children = kids, .child_count = 3,
    };
    assert_int_equal(bt_layout(&root, 150), BT_OK);
    /* line height = tallest = 40 (from the START item). */
    assert_true(dbl_eq(kids[0].y, 0));    /* start: no offset */
    assert_true(dbl_eq(kids[1].y, 15));   /* center: (40-10)/2 */
    assert_true(dbl_eq(kids[2].y, 30));   /* end: 40-10 */
}

static void test_grid_row_gap_distinct_from_gap(void **state) {
    (void)state;
    bt_node kids[4] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 10 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 20 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 30 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 40 },
    };
    bt_node root = {
        .display = BX_DISPLAY_GRID, .grid_cols = 2, .gap = 10,
        .has_row_gap = 1, .row_gap = 100,
        .children = kids, .child_count = 4,
    };
    assert_int_equal(bt_layout(&root, 210), BT_OK);
    /* column gap unaffected (still `gap` = 10: col_w = (210-10)/2 = 100). */
    assert_rect(&kids[0], 0,   0,   100, 10);
    assert_rect(&kids[1], 110, 0,   100, 20);
    /* row spacing uses row_gap (100), not gap (10). */
    assert_rect(&kids[2], 0,   120, 100, 30); /* row1 y = 20 + row_gap 100 */
    assert_rect(&kids[3], 110, 120, 100, 40);
    assert_true(dbl_eq(root.h, 160)); /* 20 + 100 + 40 */
}

static void test_grid_without_row_gap_falls_back_to_gap(void **state) {
    (void)state;
    /* has_row_gap == 0 (zero-init default): identical to the pre-row-gap behaviour. */
    bt_node kids[2] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 10 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 20 },
    };
    bt_node root = {
        .display = BX_DISPLAY_GRID, .grid_cols = 1, .gap = 5,
        .children = kids, .child_count = 2,
    };
    assert_int_equal(bt_layout(&root, 100), BT_OK);
    assert_true(dbl_eq(kids[1].y, 15)); /* 10 + gap 5 */
    assert_true(dbl_eq(root.h, 35));
}

static void test_grid(void **state) {
    (void)state;
    bt_node kids[4] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 10 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 20 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 30 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 40 },
    };
    bt_node root = {
        .display = BX_DISPLAY_GRID, .grid_cols = 2, .gap = 10,
        .children = kids, .child_count = 4,
    };
    assert_int_equal(bt_layout(&root, 210), BT_OK);
    /* col_w = (210-10)/2 = 100; col_x = 0,110; rows: maxh 20 then 40 */
    assert_rect(&kids[0], 0,   0,  100, 10);
    assert_rect(&kids[1], 110, 0,  100, 20);
    assert_rect(&kids[2], 0,   30, 100, 30); /* row1 y = 20 + gap 10 */
    assert_rect(&kids[3], 110, 30, 100, 40);
    assert_true(dbl_eq(root.h, 70)); /* 20 + 10 + 40 */
}

static void test_grid_weighted_tracks(void **state) {
    (void)state;
    /* 2fr 1fr over 310px, gap 10: remaining 300 -> 200/100 */
    int track[2] = { -200, -100 };
    bt_node kids[2] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 10 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 10 },
    };
    bt_node root = {
        .display = BX_DISPLAY_GRID, .grid_cols = 2, .gap = 10,
        .grid_track = track, .grid_ntrack = 2,
        .children = kids, .child_count = 2,
    };
    assert_int_equal(bt_layout(&root, 310), BT_OK);
    assert_rect(&kids[0], 0,   0, 200, 10);
    assert_rect(&kids[1], 210, 0, 100, 10);
}

static void test_grid_column_span(void **state) {
    (void)state;
    /* 3 equal columns of 100 (gap 10, avail 320); item0 spans 2 -> width
     * 100+10+100 = 210 at col 0; item1 -> col 2; item2 wraps to row 1 */
    bt_node kids[3] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 10, .grid_span = 2 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 20 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 30 },
    };
    bt_node root = {
        .display = BX_DISPLAY_GRID, .grid_cols = 3, .gap = 10,
        .children = kids, .child_count = 3,
    };
    assert_int_equal(bt_layout(&root, 320), BT_OK);
    assert_rect(&kids[0], 0,   0,  210, 10);
    assert_rect(&kids[1], 220, 0,  100, 20);
    assert_rect(&kids[2], 0,   30, 100, 30);  /* row 1 at maxh 20 + gap 10 */
    assert_true(dbl_eq(root.h, 60));          /* 20 + 10 + 30 */
}

static void test_nested_flex_in_block(void **state) {
    (void)state;
    bt_node fkids[2] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 40, .basis = 100, .grow = 0, .shrink = 1 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 40, .basis = 100, .grow = 0, .shrink = 1 },
    };
    bt_node bkids[2] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 20 },
        { .display = BX_DISPLAY_FLEX, .justify = FX_JUSTIFY_START,
          .children = fkids, .child_count = 2 },
    };
    bt_node root = { .display = BX_DISPLAY_BLOCK, .children = bkids, .child_count = 2 };
    assert_int_equal(bt_layout(&root, 300), BT_OK);

    assert_rect(&bkids[0], 0, 0, 300, 20);     /* first block leaf */
    assert_true(dbl_eq(bkids[1].y, 20));       /* flex container below it */
    assert_true(dbl_eq(bkids[1].h, 40));       /* tallest flex child */
    assert_true(dbl_eq(bkids[1].w, 300));
    /* inner children are relative to the flex container's content origin */
    assert_rect(&fkids[0], 0,   0, 100, 40);
    assert_rect(&fkids[1], 100, 0, 100, 40);
    assert_true(dbl_eq(root.h, 60));
}

static void test_display_none_skipped(void **state) {
    (void)state;
    bt_node kids[3] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 20 },
        { .display = BX_DISPLAY_NONE,  .content_h = 999 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 30, .margin = { .top = 5 } },
    };
    bt_node root = { .display = BX_DISPLAY_BLOCK, .children = kids, .child_count = 3 };
    assert_int_equal(bt_layout(&root, 200), BT_OK);
    assert_rect(&kids[1], 0, 0, 0, 0);    /* none takes no space */
    assert_rect(&kids[0], 0, 0, 200, 20);
    assert_rect(&kids[2], 0, 25, 200, 30); /* placed right after, skipping none */
    assert_true(dbl_eq(root.h, 55));
}

static void test_grid_bad_columns(void **state) {
    (void)state;
    bt_node leaf = { .display = BX_DISPLAY_BLOCK, .content_h = 10 };
    bt_node root = {
        .display = BX_DISPLAY_GRID, .grid_cols = 0,
        .children = &leaf, .child_count = 1,
    };
    assert_int_equal(bt_layout(&root, 200), BT_ERR_RANGE);
}

static void test_flex_negative_gap(void **state) {
    (void)state;
    bt_node leaf = { .display = BX_DISPLAY_BLOCK, .content_h = 10, .basis = 50 };
    bt_node root = {
        .display = BX_DISPLAY_FLEX, .gap = -1,
        .children = &leaf, .child_count = 1,
    };
    assert_int_equal(bt_layout(&root, 200), BT_ERR_RANGE);
}

static void test_children_cap(void **state) {
    (void)state;
    static bt_node many[BT_MAX_CHILDREN + 1];  /* zeroed => block leaves */
    bt_node root = {
        .display = BX_DISPLAY_BLOCK,
        .children = many, .child_count = BT_MAX_CHILDREN + 1,
    };
    assert_int_equal(bt_layout(&root, 200), BT_ERR_RANGE);
}

static void test_depth_cap(void **state) {
    (void)state;
    static bt_node chain[BT_MAX_DEPTH + 5];
    size_t n = sizeof chain / sizeof chain[0];
    for (size_t i = 0; i < n; ++i) {
        chain[i].display = BX_DISPLAY_BLOCK;
        chain[i].content_h = 1;
        if (i + 1 < n) {
            chain[i].children = &chain[i + 1];
            chain[i].child_count = 1;
        }
    }
    assert_int_equal(bt_layout(&chain[0], 200), BT_ERR_RANGE);
}

/* --- Stage 2: position + z-index (red until bt_resolve_positioning exists) --- */

static void test_positioning_null_args(void **state) {
    (void)state;
    bt_positioned out[4];
    size_t cnt = 0;
    /* out_count == NULL */
    assert_int_equal(bt_resolve_positioning(NULL, 0, NULL, NULL, NULL, NULL,
                                            800, 600, out, 4, NULL),
                     BT_ERR_NULL_ARG);
    /* boxes == NULL with nbox > 0 */
    assert_int_equal(bt_resolve_positioning(NULL, 1, NULL, NULL, NULL, NULL,
                                            800, 600, out, 4, &cnt),
                     BT_ERR_NULL_ARG);
}

static void test_positioning_static_unchanged(void **state) {
    (void)state;
    /* A static (or unset) box is NOT in the output. */
    pv_box_def boxes[1] = {{ .parent_id = -1, .position = BT_POS_STATIC }};
    double gx[1] = {10}, gy[1] = {20}, gw[1] = {100}, gh[1] = {30};
    bt_positioned out[4];
    size_t cnt = 99;
    assert_int_equal(bt_resolve_positioning(boxes, 1, gx, gy, gw, gh,
                                            800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 0);
}

static void test_positioning_relative_offset(void **state) {
    (void)state;
    /* position:relative, top:10, left:20 → offset by (20, 10). */
    pv_box_def boxes[1] = {{
        .parent_id = -1, .position = BT_POS_RELATIVE,
        .inset_top = 10, .inset_left = 20,
    }};
    double gx[1] = {0}, gy[1] = {0}, gw[1] = {100}, gh[1] = {50};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning(boxes, 1, gx, gy, gw, gh,
                                            800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 1);
    assert_int_equal(out[0].box_index, 0);
    assert_int_equal(out[0].z_index, 0);
    assert_true(dbl_eq(out[0].x, 20));
    assert_true(dbl_eq(out[0].y, 10));
    assert_true(dbl_eq(out[0].w, 100));
    assert_true(dbl_eq(out[0].h, 50));
}

static void test_positioning_absolute_against_ancestor(void **state) {
    (void)state;
    /* Parent (box 0): position:relative at (50, 50, 200, 100).
     * Child (box 1): position:absolute, top:5, left:10 → at (60, 55). */
    pv_box_def boxes[2] = {
        { .parent_id = -1, .position = BT_POS_RELATIVE },
        { .parent_id =  0, .position = BT_POS_ABSOLUTE,
          .inset_top = 5, .inset_left = 10 },
    };
    double gx[2] = {50, 60}, gy[2] = {50, 60}, gw[2] = {200, 80}, gh[2] = {100, 40};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning(boxes, 2, gx, gy, gw, gh,
                                            800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 2);
    /* Box 0 (relative, no insets) stays at (50, 50). */
    assert_true(dbl_eq(out[0].x, 50));
    assert_true(dbl_eq(out[0].y, 50));
    /* Box 1 (absolute) is at parent (50,50) + (10,5) = (60, 55). */
    assert_true(dbl_eq(out[1].x, 60));
    assert_true(dbl_eq(out[1].y, 55));
}

static void test_positioning_absolute_against_viewport(void **state) {
    (void)state;
    /* Absolute with no positioned ancestor → viewport. */
    pv_box_def boxes[1] = {{
        .parent_id = -1, .position = BT_POS_ABSOLUTE,
        .inset_top = 10, .inset_left = 20,
    }};
    double gx[1] = {0}, gy[1] = {0}, gw[1] = {100}, gh[1] = {50};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning(boxes, 1, gx, gy, gw, gh,
                                            800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 1);
    assert_true(dbl_eq(out[0].x, 20));
    assert_true(dbl_eq(out[0].y, 10));
}

static void test_positioning_fixed_against_viewport(void **state) {
    (void)state;
    /* position:fixed → viewport regardless of ancestors. */
    pv_box_def boxes[2] = {
        { .parent_id = -1, .position = BT_POS_RELATIVE },
        { .parent_id =  0, .position = BT_POS_FIXED,
          .inset_top = 5, .inset_left = 10 },
    };
    double gx[2] = {50, 60}, gy[2] = {50, 60}, gw[2] = {200, 80}, gh[2] = {100, 40};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning(boxes, 2, gx, gy, gw, gh,
                                            800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 2);
    /* Box 1 (fixed) at viewport (0,0) + (10,5) = (10, 5), NOT at parent's (50,50). */
    assert_true(dbl_eq(out[1].x, 10));
    assert_true(dbl_eq(out[1].y, 5));
}

static void test_positioning_sticky_rests_in_the_flow(void **state) {
    (void)state;
    /* CSS Positioned 3 3.4: its insets are limits for scrolling, not an offset. */
    pv_box_def boxes[1] = {{
        .parent_id = -1, .position = BT_POS_STICKY,
        .inset_top = 10, .inset_left = 20,
    }};
    double gx[1] = {0}, gy[1] = {0}, gw[1] = {100}, gh[1] = {50};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning(boxes, 1, gx, gy, gw, gh,
                                            800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 1);
    assert_true(dbl_eq(out[0].x, 0));
    assert_true(dbl_eq(out[0].y, 0));
}

static void test_positioning_stacking_order(void **state) {
    (void)state;
    /* Three relative boxes with z=1, z=10, z=-1 in document order.
     * Stacking: z=-1 (box 2), z=1 (box 0), z=10 (box 1). */
    pv_box_def boxes[3] = {
        { .parent_id = -1, .position = BT_POS_RELATIVE, .z_index =  1 },
        { .parent_id = -1, .position = BT_POS_RELATIVE, .z_index = 10 },
        { .parent_id = -1, .position = BT_POS_RELATIVE, .z_index = -1 },
    };
    double gx[3] = {0,0,0}, gy[3] = {0,0,0}, gw[3] = {100,100,100}, gh[3] = {50,50,50};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning(boxes, 3, gx, gy, gw, gh,
                                            800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 3);
    assert_int_equal(out[0].box_index, 2); assert_int_equal(out[0].z_index, -1);
    assert_int_equal(out[1].box_index, 0); assert_int_equal(out[1].z_index,  1);
    assert_int_equal(out[2].box_index, 1); assert_int_equal(out[2].z_index, 10);
}

static void test_positioning_doc_order_tiebreak(void **state) {
    (void)state;
    /* Two boxes with the same z-index → document order is the tiebreaker. */
    pv_box_def boxes[2] = {
        { .parent_id = -1, .position = BT_POS_RELATIVE, .z_index = 5 },
        { .parent_id = -1, .position = BT_POS_RELATIVE, .z_index = 5 },
    };
    double gx[2] = {0,0}, gy[2] = {0,0}, gw[2] = {100,100}, gh[2] = {50,50};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning(boxes, 2, gx, gy, gw, gh,
                                            800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 2);
    assert_int_equal(out[0].box_index, 0);
    assert_int_equal(out[1].box_index, 1);
    assert_true(out[0].doc_order < out[1].doc_order);
}

static void test_positioning_no_insets(void **state) {
    (void)state;
    /* Absolute with no insets → at the containing block's origin. */
    pv_box_def boxes[2] = {
        { .parent_id = -1, .position = BT_POS_RELATIVE },
        { .parent_id =  0, .position = BT_POS_ABSOLUTE },
    };
    double gx[2] = {50,50}, gy[2] = {50,50}, gw[2] = {200,80}, gh[2] = {100,40};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning(boxes, 2, gx, gy, gw, gh,
                                            800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 2);
    assert_true(dbl_eq(out[1].x, 50));
    assert_true(dbl_eq(out[1].y, 50));
}

static void test_positioning_null_geometry(void **state) {
    (void)state;
    /* NULL geometry arrays → zero-size at the containing block's origin. */
    pv_box_def boxes[1] = {{
        .parent_id = -1, .position = BT_POS_RELATIVE,
    }};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning(boxes, 1, NULL, NULL, NULL, NULL,
                                            800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 1);
    assert_true(dbl_eq(out[0].x, 0));
    assert_true(dbl_eq(out[0].y, 0));
    assert_true(dbl_eq(out[0].w, 0));
    assert_true(dbl_eq(out[0].h, 0));
}

static void test_positioning_nbox_cap(void **state) {
    (void)state;
    /* nbox > BT_MAX_POSITIONED fails closed (BT_ERR_RANGE). */
    size_t big_n = BT_MAX_POSITIONED + 1;
    pv_box_def *boxes = calloc(big_n, sizeof *boxes);     /* ~30 MiB: never on the stack */
    double *gx = calloc(big_n, sizeof *gx);
    bt_positioned *out = calloc(big_n, sizeof *out);
    assert_non_null(boxes); assert_non_null(gx); assert_non_null(out);
    size_t cnt = 0;
    for (size_t i = 0; i < big_n; ++i) {
        boxes[i].parent_id = -1;
        boxes[i].position = BT_POS_RELATIVE;
    }
    assert_int_equal(bt_resolve_positioning(boxes, big_n, gx, gx, gx, gx,
                                            800, 600, out, big_n, &cnt),
                     BT_ERR_RANGE);
    free(boxes); free(gx); free(out);
}

/* --- Stage 2b: static position + visibility gate (red until they exist) --- */

#define UNSET4 .inset_top = PV_LEN_UNSET, .inset_right = PV_LEN_UNSET, \
               .inset_bottom = PV_LEN_UNSET, .inset_left = PV_LEN_UNSET

static void test_static_position_absolute_auto_insets(void **state) {
    (void)state;
    /* Absolute, every inset unset, static recorded at (30,40) → resolves there
     * (CSS 2.2 §10.3.7: top:auto → the hypothetical in-flow position). */
    pv_box_def boxes[1] = {{ .parent_id = -1, .position = BT_POS_ABSOLUTE, UNSET4 }};
    double gx[1] = {0}, gy[1] = {0}, gw[1] = {50}, gh[1] = {20};
    double sx[1] = {30}, sy[1] = {40};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning_ex(boxes, 1, gx, gy, gw, gh, sx, sy, NULL,
                                               800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 1);
    assert_true(dbl_eq(out[0].x, 30));
    assert_true(dbl_eq(out[0].y, 40));
}

static void test_static_position_fixed_auto_insets(void **state) {
    (void)state;
    /* Fixed with auto insets also uses the static position, not the viewport
     * origin (CSS 2.2 §10.3.7 applies to the fixed containing block too). */
    pv_box_def boxes[1] = {{ .parent_id = -1, .position = BT_POS_FIXED, UNSET4 }};
    double gx[1] = {0}, gy[1] = {0}, gw[1] = {50}, gh[1] = {20};
    double sx[1] = {15}, sy[1] = {120};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning_ex(boxes, 1, gx, gy, gw, gh, sx, sy, NULL,
                                               800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 1);
    assert_true(dbl_eq(out[0].x, 15));
    assert_true(dbl_eq(out[0].y, 120));
}

static void test_static_position_explicit_insets_win(void **state) {
    (void)state;
    /* Explicit top/left beat the recorded static position (Stage-2 behaviour
     * unchanged for boxes that declare insets). */
    pv_box_def boxes[2] = {
        { .parent_id = -1, .position = BT_POS_RELATIVE, UNSET4 },
        { .parent_id =  0, .position = BT_POS_ABSOLUTE,
          .inset_top = 5, .inset_right = PV_LEN_UNSET,
          .inset_bottom = PV_LEN_UNSET, .inset_left = 10 },
    };
    double gx[2] = {50, 60}, gy[2] = {50, 60}, gw[2] = {200, 80}, gh[2] = {100, 40};
    double sx[2] = {0, 300}, sy[2] = {0, 300};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning_ex(boxes, 2, gx, gy, gw, gh, sx, sy, NULL,
                                               800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 2);
    assert_true(dbl_eq(out[1].x, 60));
    assert_true(dbl_eq(out[1].y, 55));
}

static void test_static_position_mixed_axis(void **state) {
    (void)state;
    /* left:10 explicit (→ containing block + inset) but top:auto (→ static y). */
    pv_box_def boxes[2] = {
        { .parent_id = -1, .position = BT_POS_RELATIVE, UNSET4 },
        { .parent_id =  0, .position = BT_POS_ABSOLUTE,
          .inset_top = PV_LEN_UNSET, .inset_right = PV_LEN_UNSET,
          .inset_bottom = PV_LEN_UNSET, .inset_left = 10 },
    };
    double gx[2] = {50, 60}, gy[2] = {50, 60}, gw[2] = {200, 80}, gh[2] = {100, 40};
    double sx[2] = {0, 0}, sy[2] = {0, 75};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning_ex(boxes, 2, gx, gy, gw, gh, sx, sy, NULL,
                                               800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 2);
    assert_true(dbl_eq(out[1].x, 60));
    assert_true(dbl_eq(out[1].y, 75));
}

static void test_static_position_right_inset_keeps_anchor(void **state) {
    (void)state;
    /* right:10 with left:auto keeps the R4 right anchor; only top:auto falls
     * back to the static y. */
    pv_box_def boxes[1] = {{ .parent_id = -1, .position = BT_POS_ABSOLUTE,
                             .inset_top = PV_LEN_UNSET, .inset_right = 10,
                             .inset_bottom = PV_LEN_UNSET,
                             .inset_left = PV_LEN_UNSET }};
    double gx[1] = {0}, gy[1] = {0}, gw[1] = {80}, gh[1] = {40};
    double sx[1] = {30}, sy[1] = {40};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning_ex(boxes, 1, gx, gy, gw, gh, sx, sy, NULL,
                                               800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 1);
    /* x = viewport_w - w - inset_r = 800 - 80 - 10 = 710 */
    assert_true(dbl_eq(out[0].x, 710));
    assert_true(dbl_eq(out[0].y, 40));
}

static void test_static_position_null_arrays_legacy(void **state) {
    (void)state;
    /* NULL static arrays → the legacy containing-block-edge anchoring. */
    pv_box_def boxes[1] = {{ .parent_id = -1, .position = BT_POS_ABSOLUTE, UNSET4 }};
    double gx[1] = {0}, gy[1] = {0}, gw[1] = {50}, gh[1] = {20};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning_ex(boxes, 1, gx, gy, gw, gh, NULL, NULL,
                                               NULL, 800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 1);
    assert_true(dbl_eq(out[0].x, 0));
    assert_true(dbl_eq(out[0].y, 0));
}

/* The `placed` bitmap climbs past an unplaced containing block to the nearest
 * placed ancestor: an undecorated absolute badge inside a card whose only
 * in-flow content is a blocked image has its containing block never opened, so
 * its offsets would resolve against a zero rect and land off-page. */
static void test_abspos_resolves_against_placed_ancestor(void **state) {
    (void)state;
    /* A placed ancestor (0) wraps an unplaced relative card (1) which wraps the
     * absolute badge (2): find_positioned_ancestor stops at the relative card, and
     * because the card is unplaced the lookup climbs to the placed ancestor, so the
     * badge resolves against a real rect instead of a zero one. */
    pv_box_def boxes[3] = {
        { .parent_id = -1, .position = BT_POS_RELATIVE, UNSET4 },         /* 0 placed ancestor */
        { .parent_id = 0,  .position = BT_POS_RELATIVE, UNSET4 },         /* 1 card, unplaced */
        { .parent_id = 1,  .position = BT_POS_ABSOLUTE,
          .inset_top = 10, .inset_right = PV_LEN_UNSET,
          .inset_bottom = PV_LEN_UNSET, .inset_left = PV_LEN_UNSET,
          .inset_top_pct = 0, .inset_right_pct = 0,
          .inset_bottom_pct = 0, .inset_left_pct = 0 },                  /* 2 badge */
    };
    double gx[3] = {100, 0, 0}, gy[3] = {200, 0, 0}, gw[3] = {476, 0, 0}, gh[3] = {300, 0, 0};
    char placed[3] = {1, 0, 0};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning_ex(boxes, 3, gx, gy, gw, gh, NULL, NULL,
                                               placed, 800, 600, out, 4, &cnt), BT_OK);
    /* two relatives + one absolute; out is sorted by (z, doc_order): badge last. */
    assert_int_equal(cnt, 3);
    assert_int_equal(out[2].box_index, 2);
    /* left auto → static NULL → containing-block edge + inset_l(0).
     * containing block climbs the unplaced card(1) → placed ancestor(0, x=100). */
    assert_true(dbl_eq(out[2].x, 100));
    assert_true(dbl_eq(out[2].y, 210));   /* cb_y(200) + inset_top(10) */
}

static void test_abspos_unplaced_without_anchor_falls_to_viewport(void **state) {
    (void)state;
    pv_box_def boxes[2] = {
        { .parent_id = -1, .position = BT_POS_RELATIVE, UNSET4 },
        { .parent_id = 0,  .position = BT_POS_ABSOLUTE,
          .inset_left = 10, .inset_right = PV_LEN_UNSET,
          .inset_top = 5,   .inset_bottom = PV_LEN_UNSET,
          .inset_left_pct = 0, .inset_right_pct = 0, .inset_top_pct = 0, .inset_bottom_pct = 0 },
    };
    double gx[2] = {0, 0}, gy[2] = {0, 0}, gw[2] = {0, 0}, gh[2] = {0, 0};
    char placed[2] = {0, 0};
    bt_positioned out[4];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning_ex(boxes, 2, gx, gy, gw, gh, NULL, NULL,
                                               placed, 800, 600, out, 4, &cnt), BT_OK);
    assert_int_equal(cnt, 2);   /* relative root + absolute child */
    assert_true(dbl_eq(out[1].x, 10));   /* viewport edge + left */
    assert_true(dbl_eq(out[1].y, 5));
}

static void test_box_hidden_self(void **state) {
    (void)state;
    pv_box_def boxes[1] = {{ .parent_id = -1, .visibility = CSS_VIS_HIDDEN }};
    assert_int_equal(bt_box_hidden(boxes, 1, 0), 1);
    boxes[0].visibility = CSS_VIS_COLLAPSE;
    assert_int_equal(bt_box_hidden(boxes, 1, 0), 1);
    boxes[0].visibility = CSS_VIS_VISIBLE;
    assert_int_equal(bt_box_hidden(boxes, 1, 0), 0);
    boxes[0].visibility = CSS_VIS_UNSET;
    assert_int_equal(bt_box_hidden(boxes, 1, 0), 0);
}

static void test_box_hidden_ancestor(void **state) {
    (void)state;
    /* Hidden grandfather hides the whole subtree. */
    pv_box_def boxes[3] = {
        { .parent_id = -1, .visibility = CSS_VIS_HIDDEN },
        { .parent_id =  0, .visibility = CSS_VIS_UNSET },
        { .parent_id =  1, .visibility = CSS_VIS_UNSET },
    };
    assert_int_equal(bt_box_hidden(boxes, 3, 2), 1);
    assert_int_equal(bt_box_hidden(boxes, 3, 1), 1);
    assert_int_equal(bt_box_hidden(boxes, 3, 0), 1);
    /* The nearest declaration decides: `visible` shows inside a hidden ancestor. */
    boxes[1].visibility = CSS_VIS_VISIBLE;
    assert_int_equal(bt_box_hidden(boxes, 3, 2), 0);
}

static void test_box_hidden_fail_closed(void **state) {
    (void)state;
    /* NULL / out-of-range / a parent cycle: hidden (fail closed), and the walk
     * terminates (bounded by nbox steps). */
    pv_box_def boxes[2] = {
        { .parent_id =  1, .visibility = CSS_VIS_UNSET },
        { .parent_id =  0, .visibility = CSS_VIS_UNSET },
    };
    assert_int_equal(bt_box_hidden(NULL, 1, 0), 1);
    assert_int_equal(bt_box_hidden(boxes, 2, 5), 1);
    assert_int_equal(bt_box_hidden(boxes, 2, 0), 1);  /* cycle 0↔1, no explicit value */
}

/* Given the box tree, when asking whether a box lies in the subtree of an anchor, then
 * self and descendants answer yes and everything else (ancestors, siblings, cycles,
 * out-of-range ids, NULL) answers no: an out-of-flow sub-layout paints only these. */
static void test_in_subtree(void **state) {
    (void)state;
    pv_box_def boxes[5] = {
        { .parent_id = -1 }, { .parent_id = 0 }, { .parent_id = 1 },
        { .parent_id = 1 }, { .parent_id = 3 },
    };
    assert_int_equal(bt_in_subtree(boxes, 5, 1, 1), 1);
    assert_int_equal(bt_in_subtree(boxes, 5, 1, 4), 1);
    assert_int_equal(bt_in_subtree(boxes, 5, 1, 2), 1);
    assert_int_equal(bt_in_subtree(boxes, 5, 3, 2), 0);   /* sibling */
    assert_int_equal(bt_in_subtree(boxes, 5, 3, 0), 0);   /* ancestor */
    assert_int_equal(bt_in_subtree(boxes, 5, 3, 1), 0);   /* ancestor */
    assert_int_equal(bt_in_subtree(boxes, 5, 3, 9), 0);   /* out of range */
    assert_int_equal(bt_in_subtree(NULL, 5, 3, 4), 0);
    pv_box_def cyc[2] = {{ .parent_id = 1 }, { .parent_id = 0 }};
    assert_int_equal(bt_in_subtree(cyc, 2, 5, 0), 0);     /* terminates */
}

/* A box with no transform: the transform fields are PV_LEN_UNSET, not 0. */
static pv_box_def pin_box(int parent, int position) {
    pv_box_def b;
    memset(&b, 0, sizeof b);
    b.parent_id = parent;
    b.position = position;
    b.transform_tx = b.transform_ty = b.transform_sx = b.transform_sy = PV_LEN_UNSET;
    b.transform_rotate = b.transform_skx = b.transform_sky = PV_LEN_UNSET;
    return b;
}

static void test_fixed_pinned_self_and_subtree(void **state) {
    (void)state;
    /* static body (0) > fixed header (1) > static link box (2); a static sibling (3). */
    pv_box_def boxes[4] = { pin_box(-1, BT_POS_STATIC), pin_box(0, BT_POS_FIXED),
                            pin_box(1, BT_POS_STATIC), pin_box(0, BT_POS_STATIC) };
    assert_int_equal(bt_fixed_pinned(boxes, 4, 1), 1);
    assert_int_equal(bt_fixed_pinned(boxes, 4, 2), 1);
    assert_int_equal(bt_fixed_pinned(boxes, 4, 3), 0);
    assert_int_equal(bt_fixed_pinned(boxes, 4, 0), 0);
}

static void test_fixed_pinned_absolute_is_not(void **state) {
    (void)state;
    pv_box_def boxes[2] = { pin_box(-1, BT_POS_STATIC), pin_box(0, BT_POS_ABSOLUTE) };
    assert_int_equal(bt_fixed_pinned(boxes, 2, 1), 0);
    /* an absolute box inside a fixed one is pinned with it */
    pv_box_def nest[3] = { pin_box(-1, BT_POS_FIXED), pin_box(0, BT_POS_STATIC),
                           pin_box(1, BT_POS_ABSOLUTE) };
    assert_int_equal(bt_fixed_pinned(nest, 3, 2), 1);
}

static void test_fixed_pinned_captured_by_transform_or_filter(void **state) {
    (void)state;
    /* transformed wrapper (0) > fixed (1): the wrapper is its containing block. */
    pv_box_def tf[2] = { pin_box(-1, BT_POS_STATIC), pin_box(0, BT_POS_FIXED) };
    tf[0].transform_tx = 10;
    assert_int_equal(bt_fixed_pinned(tf, 2, 1), 0);
    pv_box_def pct[2] = { pin_box(-1, BT_POS_STATIC), pin_box(0, BT_POS_FIXED) };
    pct[0].transform_ty_pct = -500;
    assert_int_equal(bt_fixed_pinned(pct, 2, 1), 0);
    pv_box_def fl[2] = { pin_box(-1, BT_POS_STATIC), pin_box(0, BT_POS_FIXED) };
    fl[0].filter_blur = 4;
    assert_int_equal(bt_fixed_pinned(fl, 2, 1), 0);
    /* a transform on the fixed box ITSELF or inside it does not capture it */
    pv_box_def own[3] = { pin_box(-1, BT_POS_STATIC), pin_box(0, BT_POS_FIXED),
                          pin_box(1, BT_POS_STATIC) };
    own[1].transform_rotate = 45;
    own[2].filter_blur = 2;
    assert_int_equal(bt_fixed_pinned(own, 3, 2), 1);
    /* outer fixed (0) > transformed (1) > inner fixed (2): the outer one pins it all */
    pv_box_def outer[3] = { pin_box(-1, BT_POS_FIXED), pin_box(0, BT_POS_STATIC),
                            pin_box(1, BT_POS_FIXED) };
    outer[1].transform_sx = 150;
    assert_int_equal(bt_fixed_pinned(outer, 3, 2), 1);
}

static void test_fixed_pinned_fails_open(void **state) {
    (void)state;
    pv_box_def boxes[1] = { pin_box(-1, BT_POS_FIXED) };
    assert_int_equal(bt_fixed_pinned(NULL, 1, 0), 0);
    assert_int_equal(bt_fixed_pinned(boxes, 1, -1), 0);
    assert_int_equal(bt_fixed_pinned(boxes, 1, 1), 0);
    pv_box_def dang[1] = { pin_box(7, BT_POS_FIXED) };
    assert_int_equal(bt_fixed_pinned(dang, 1, 0), 0);
    pv_box_def cyc[2] = { pin_box(1, BT_POS_FIXED), pin_box(0, BT_POS_STATIC) };
    assert_int_equal(bt_fixed_pinned(cyc, 2, 1), 0);   /* terminates */
}

static void test_oof_anchor_none_on_static_chain(void **state) {
    (void)state;
    pv_box_def boxes[2] = {
        { .parent_id = -1, .position = BT_POS_STATIC },
        { .parent_id =  0, .position = BT_POS_RELATIVE },
    };
    assert_int_equal(bt_oof_anchor(boxes, 2, 1), -1);
    assert_int_equal(bt_oof_root(boxes, 2, 1), -1);
}

static void test_oof_anchor_self(void **state) {
    (void)state;
    pv_box_def boxes[1] = {{ .parent_id = -1, .position = BT_POS_ABSOLUTE }};
    assert_int_equal(bt_oof_anchor(boxes, 1, 0), 0);
    assert_int_equal(bt_oof_root(boxes, 1, 0), 0);
}

static void test_oof_anchor_via_ancestor(void **state) {
    (void)state;
    /* Wikipedia dropdown shape: absolute content (0) > static list (1) >
     * static item (2). The item's anchor and root are both box 0. */
    pv_box_def boxes[3] = {
        { .parent_id = -1, .position = BT_POS_ABSOLUTE },
        { .parent_id =  0, .position = BT_POS_STATIC },
        { .parent_id =  1, .position = BT_POS_STATIC },
    };
    assert_int_equal(bt_oof_anchor(boxes, 3, 2), 0);
    assert_int_equal(bt_oof_root(boxes, 3, 2), 0);
}

static void test_oof_nested_absolute_anchor_vs_root(void **state) {
    (void)state;
    /* absolute (0) > static (1) > absolute (2) > static (3): the leaf's
     * NEAREST anchor is 2 (it owns the content), the OUTERMOST root is 0
     * (it is the box that left the flow). Fixed counts the same as absolute. */
    pv_box_def boxes[4] = {
        { .parent_id = -1, .position = BT_POS_ABSOLUTE },
        { .parent_id =  0, .position = BT_POS_STATIC },
        { .parent_id =  1, .position = BT_POS_FIXED },
        { .parent_id =  2, .position = BT_POS_STATIC },
    };
    assert_int_equal(bt_oof_anchor(boxes, 4, 3), 2);
    assert_int_equal(bt_oof_root(boxes, 4, 3), 0);
}

static void test_oof_relative_does_not_anchor(void **state) {
    (void)state;
    /* relative (0) > absolute (1) > relative (2): relative never anchors; the
     * subtree under the absolute box is out of flow via box 1. */
    pv_box_def boxes[3] = {
        { .parent_id = -1, .position = BT_POS_RELATIVE },
        { .parent_id =  0, .position = BT_POS_ABSOLUTE },
        { .parent_id =  1, .position = BT_POS_RELATIVE },
    };
    assert_int_equal(bt_oof_anchor(boxes, 3, 2), 1);
    assert_int_equal(bt_oof_root(boxes, 3, 2), 1);
    assert_int_equal(bt_oof_anchor(boxes, 3, 0), -1);
}

static void test_oof_fail_open(void **state) {
    (void)state;
    /* NULL / out-of-range / negative bid / parent cycle: -1 (in flow) so
     * hostile input renders visibly instead of vanishing. */
    pv_box_def boxes[2] = {
        { .parent_id =  1, .position = BT_POS_STATIC },
        { .parent_id =  0, .position = BT_POS_STATIC },
    };
    assert_int_equal(bt_oof_anchor(NULL, 1, 0), -1);
    assert_int_equal(bt_oof_anchor(boxes, 2, 5), -1);
    assert_int_equal(bt_oof_anchor(boxes, 2, -1), -1);
    assert_int_equal(bt_oof_anchor(boxes, 2, 0), -1);  /* cycle 0<->1 */
    assert_int_equal(bt_oof_root(NULL, 1, 0), -1);
    assert_int_equal(bt_oof_root(boxes, 2, 5), -1);
    assert_int_equal(bt_oof_root(boxes, 2, -1), -1);
    assert_int_equal(bt_oof_root(boxes, 2, 0), -1);
}


/* Stage 2f (spec/box_engine.md): the available size of an out-of-flow box's
 * margin box on one axis is cb - a - b, auto insets counting 0, and `both`
 * says whether the box stretches between two declared insets. */
static void test_oof_avail_stretch_and_shrink(void **state) {
    (void)state;
    int both = -1;
    assert_true(bt_oof_avail(10, 0, 10, 0, 400.0, &both) == 380.0);
    assert_int_equal(both, 1);
    assert_true(bt_oof_avail(PV_LEN_UNSET, 0, 0, 0, 1000.0, &both) == 1000.0);
    assert_int_equal(both, 0);
    assert_true(bt_oof_avail(PV_LEN_AUTO, 0, PV_LEN_AUTO, 0, 500.0, &both) == 500.0);
    assert_int_equal(both, 0);
    /* left:10%; right:5% of 1000 */
    assert_true(bt_oof_avail(PV_LEN_UNSET, 100, PV_LEN_UNSET, 50, 1000.0, &both) == 850.0);
    assert_int_equal(both, 1);
    /* never negative */
    assert_true(bt_oof_avail(600, 0, 600, 0, 1000.0, &both) == 0.0);
    /* NULL out is allowed */
    assert_true(bt_oof_avail(0, 0, 0, 0, 20.0, NULL) == 20.0);
}

/* Row tracks against a DEFINITE grid height (CSS Grid 1 11.7): `1fr auto` in a
 * 300px-tall grid gives the auto row its content and the fr row the rest; an
 * item aligned center sits in the middle of its row, a stretched one fills it. */
static void test_grid_row_tracks_definite_height(void **state) {
    (void)state;
    int rtrack[2] = { -100, 0 };
    bt_node kids[2] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 40, .align = BT_ALIGN_CENTER },
        { .display = BX_DISPLAY_BLOCK, .content_h = 20 },
    };
    bt_node root = {
        .display = BX_DISPLAY_GRID, .grid_cols = 1, .gap = 0,
        .grid_rows = 2, .grid_row_track = rtrack, .grid_nrow_track = 2,
        .inner_h = 300,
        .children = kids, .child_count = 2,
    };
    assert_int_equal(bt_layout(&root, 100), BT_OK);
    /* row 0 = 300 - 20 = 280; the centered item: (280 - 40) / 2 = 120. */
    assert_rect(&kids[0], 0, 120, 100, 40);
    assert_rect(&kids[1], 0, 280, 100, 20);
    assert_true(dbl_eq(root.h, 300));
    /* Stretch fills the row area. */
    kids[0].align = BT_ALIGN_STRETCH;
    assert_int_equal(bt_layout(&root, 100), BT_OK);
    assert_rect(&kids[0], 0, 0, 100, 280);
    /* A px row is that size whatever its content. */
    int ptrack[2] = { 50, 0 };
    root.grid_row_track = ptrack;
    root.inner_h = 0;
    kids[0].align = 0;
    assert_int_equal(bt_layout(&root, 100), BT_OK);
    assert_rect(&kids[1], 0, 50, 100, 20);
    /* No definite height: rows are content-sized exactly as before. */
    root.grid_row_track = NULL;
    root.grid_nrow_track = 0;
    assert_int_equal(bt_layout(&root, 100), BT_OK);
    assert_rect(&kids[1], 0, 40, 100, 20);
}

/* An item spanning a flexible row and an auto row (a full-height sidebar beside
 * `1fr auto`) neither inflates the auto row nor pushes the grid past its height
 * when it fits the span. */
/* align-content packs the rows of a grid of definite height; unset, the auto rows stretch. */
static void test_grid_align_content(void **state) {
    (void)state;
    static const struct { int ac; double y, h; } T[] = {
        { CSS_AK_UNSET, 0, 200 }, { CSS_AK_CENTER, 90, 20 }, { CSS_AK_END, 180, 20 }, { CSS_AK_START, 0, 20 },
    };
    for (size_t i = 0; i < sizeof T / sizeof *T; ++i) {
        bt_node kid = { .display = BX_DISPLAY_BLOCK, .content_h = 20, .align = BT_ALIGN_STRETCH };
        bt_node g = { .display = BX_DISPLAY_GRID, .grid_cols = 1, .grid_align = 1, .inner_h = 200,
                      .align_content = T[i].ac, .children = &kid, .child_count = 1 };
        assert_int_equal(bt_layout(&g, 100), BT_OK);
        assert_true(fabs(kid.y - T[i].y) < 0.01 && fabs(kid.h - T[i].h) < 0.01);
    }
}

/* CSS 2.1 10.1: the containing block of an absolute box is the PADDING box of its ancestor. */
static void test_containing_block_is_padding_box(void **state) {
    (void)state;
    pv_box_def b[2];
    memset(b, 0, sizeof b);
    b[0].parent_id = -1; b[0].position = BT_POS_RELATIVE;
    b[0].bord_lw = 3; b[0].bord_rw = 5; b[0].bord_tw = 7; b[0].bord_bw = 11;
    b[1].parent_id = 0; b[1].position = BT_POS_ABSOLUTE;
    double x[2] = { 10, 0 }, y[2] = { 20, 0 }, w[2] = { 100, 0 }, h[2] = { 80, 0 }, cx, cy, cw, ch;
    bt_containing_block(b, 2, 1, x, y, w, h, NULL, 1000, 700, &cx, &cy, &cw, &ch);
    assert_true(cx == 13 && cy == 27 && cw == 92 && ch == 62);
    b[0].bord_lw = 500;                      /* wider than the box: never a negative block */
    bt_containing_block(b, 2, 1, x, y, w, h, NULL, 1000, 700, &cx, &cy, &cw, &ch);
    assert_true(cw >= 0);
}

static void test_grid_spanning_item_fits_tracked_rows(void **state) {
    (void)state;
    int rtrack[2] = { -100, 0 };
    bt_node kids[3] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 40 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 300, .grid_row_span = 2,
          .grid_row_start = 1, .grid_col_start = 2 },
        { .display = BX_DISPLAY_BLOCK, .content_h = 20 },
    };
    bt_node root = {
        .display = BX_DISPLAY_GRID, .grid_cols = 2, .gap = 0,
        .grid_rows = 2, .grid_row_track = rtrack, .grid_nrow_track = 2,
        .inner_h = 300,
        .children = kids, .child_count = 3,
    };
    assert_int_equal(bt_layout(&root, 200), BT_OK);
    assert_rect(&kids[2], 0, 280, 100, 20);
    assert_true(dbl_eq(root.h, 300));
}

/* A single-line flex row with a definite height (Flexbox 9.4 step 15): the
 * line is the container's inner height, so a centered item sits in its middle,
 * a stretched one fills it, and the container is that tall. Wrapping lines and
 * an indefinite height keep content-sized lines. */
static void test_flex_single_line_definite_height(void **state) {
    (void)state;
    bt_node kids[2] = {
        { .display = BX_DISPLAY_BLOCK, .basis = 50, .content_h = 40, .align = BT_ALIGN_CENTER },
        { .display = BX_DISPLAY_BLOCK, .basis = 50, .content_h = 20, .align = BT_ALIGN_STRETCH },
    };
    bt_node root = {
        .display = BX_DISPLAY_FLEX, .gap = 0, .inner_h = 300,
        .children = kids, .child_count = 2,
    };
    assert_int_equal(bt_layout(&root, 200), BT_OK);
    assert_rect(&kids[0], 0, 130, 50, 40);
    assert_rect(&kids[1], 50, 0, 50, 300);
    assert_true(dbl_eq(root.h, 300));
    root.inner_h = 0;
    assert_int_equal(bt_layout(&root, 200), BT_OK);
    assert_rect(&kids[0], 0, 0, 50, 40);
    assert_rect(&kids[1], 50, 0, 50, 40);
    root.inner_h = 300;
    root.wrap = 1;
    root.align_content = CSS_AK_START;
    assert_int_equal(bt_layout(&root, 200), BT_OK);
    assert_rect(&kids[0], 0, 0, 50, 40);
}

/* The lines of a wrapping row share a definite height by align-content (Box Alignment 5.3). */
static void test_flex_align_content(void **state) {
    (void)state;
    static const struct { int ak; double y0, y1, h; } c[] = {
        { CSS_AK_UNSET, 0, 60, 60 }, { CSS_AK_STRETCH, 0, 60, 60 }, { CSS_AK_START, 0, 20, 20 },
        { CSS_AK_CENTER, 40, 60, 20 }, { CSS_AK_END, 80, 100, 20 }, { CSS_AK_SPACE_BETWEEN, 0, 100, 20 },
        { CSS_AK_SPACE_AROUND, 20, 80, 20 }, { CSS_AK_SPACE_EVENLY, 80.0 / 3, 20 + 160.0 / 3, 20 },
    };
    for (size_t i = 0; i < sizeof c / sizeof c[0]; ++i) {
        for (int rev = 0; rev < 2; ++rev) {
            bt_node kids[2] = {
                { .display = BX_DISPLAY_BLOCK, .basis = 80, .content_h = 20, .align = BT_ALIGN_STRETCH },
                { .display = BX_DISPLAY_BLOCK, .basis = 80, .content_h = 20, .align = BT_ALIGN_STRETCH },
            };
            bt_node root = { .display = BX_DISPLAY_FLEX, .inner_h = 120, .wrap = 1, .wrap_reverse = rev,
                             .align_content = c[i].ak, .children = kids, .child_count = 2 };
            assert_int_equal(bt_layout(&root, 100), BT_OK);
            assert_true(dbl_eq(root.h, 120));
            for (int k = 0; k < 2; ++k) {
                double y = (k == 0) ? c[i].y0 : c[i].y1;
                assert_true(dbl_eq(kids[k].h, c[i].h));
                assert_true(dbl_eq(kids[k].y, rev ? 120 - y - c[i].h : y));
            }
        }
    }
}

/* justify-self in a grid area (Box Alignment 6.1): an item with a fit width
 * narrower than its column sits at the start, centre or end of it; without a
 * fit width it stretches across the column as before. */
static void test_grid_justify_self(void **state) {
    (void)state;
    bt_node kids[4] = {
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .fit_w = 50, .justify_self = BT_ALIGN_CENTER },
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .fit_w = 30, .justify_self = BT_ALIGN_END },
        { .display = BX_DISPLAY_BLOCK, .content_h = 20, .fit_w = 40, .justify_self = BT_ALIGN_START },
        { .display = BX_DISPLAY_BLOCK, .content_h = 20 },
    };
    int track[2] = { 200, 200 };
    bt_node root = {
        .display = BX_DISPLAY_GRID, .grid_cols = 2, .gap = 0,
        .grid_track = track, .grid_ntrack = 2,
        .children = kids, .child_count = 4,
    };
    assert_int_equal(bt_layout(&root, 400), BT_OK);
    assert_rect(&kids[0], 75, 0, 50, 20);
    assert_rect(&kids[1], 370, 0, 30, 20);
    assert_rect(&kids[2], 0, 20, 40, 20);
    assert_rect(&kids[3], 200, 20, 200, 20);
    /* A fit width wider than the column is clamped to it. */
    kids[0].fit_w = 500;
    assert_int_equal(bt_layout(&root, 400), BT_OK);
    assert_rect(&kids[0], 0, 0, 200, 20);
}

/* What a spanning item adds to its rows: a grid shares it between the content rows, a table by their
 * heights; fr rows of a grid with no height are all as tall as the most demanding asks. Rects measured
 * in Firefox. */
static void test_grid_row_span_shares(void **state) {
    (void)state;
    static const int none[3] = { 0, 0, 0 }, px[3] = { 30, 0, 0 }, fr[3] = { -100, -200, 0 };
    static const struct { const int *track; int table; double a, b, span, y2, h; } T[] = {
        { none, 0, 20, 20, 90, 45, 90 },
        { none, 0, 20, 60, 180, 70, 180 },
        { px,   0, 20, 20, 90, 30, 90 },
        { fr,   0, 20, 20, 90, 30, 90 },
        { none, 1, 20, 60, 180, 45, 180 },
        { none, 1, 0, 0, 90, 0, 90 },
        { none, 0, 50, 60, 20, 50, 110 },
    };
    for (size_t i = 0; i < sizeof T / sizeof T[0]; ++i) {
        bt_node kids[3] = {
            { .display = BX_DISPLAY_BLOCK, .content_h = T[i].a, .align = BT_ALIGN_START },
            { .display = BX_DISPLAY_BLOCK, .content_h = T[i].span, .align = BT_ALIGN_STRETCH, .grid_row_span = 2 },
            { .display = BX_DISPLAY_BLOCK, .content_h = T[i].b, .align = BT_ALIGN_START },
        };
        bt_node root = { .display = BX_DISPLAY_GRID, .grid_cols = 2, .grid_align = 1, .grid_table = T[i].table,
                         .grid_rows = 2, .grid_row_track = T[i].track, .grid_nrow_track = 3,
                         .children = kids, .child_count = 3 };
        assert_int_equal(bt_layout(&root, 200), BT_OK);
        assert_true(dbl_eq(kids[2].y, T[i].y2));
        assert_true(dbl_eq(kids[1].h, T[i].h));
        assert_true(dbl_eq(root.h, T[i].h));
    }
}

/* An item that spans rows fills them only when it stretches. */
static void test_grid_row_span_alignment(void **state) {
    (void)state;
    for (int a = BT_ALIGN_START; a <= BT_ALIGN_STRETCH; ++a) {
        bt_node kids[2] = {
            { .display = BX_DISPLAY_BLOCK, .content_h = 20, .align = a, .grid_row_span = 2 },
            { .display = BX_DISPLAY_BLOCK, .content_h = 80, .align = BT_ALIGN_START, .grid_row_span = 2 },
        };
        bt_node root = { .display = BX_DISPLAY_GRID, .grid_cols = 2, .grid_align = 1, .children = kids, .child_count = 2 };
        assert_int_equal(bt_layout(&root, 200), BT_OK);
        assert_rect(&kids[0], 0, a == BT_ALIGN_CENTER ? 30 : a == BT_ALIGN_END ? 60 : 0, 100, a == BT_ALIGN_STRETCH ? 80 : 20);
    }
}

/* The item's own width, limits and auto margins in its area (CSS Grid 1 6.2, 10.2): a percentage is of
 * the area, a declared width may overflow it, max-width stops the stretch. */
static void test_grid_item_own_size(void **state) {
    (void)state;
    enum { L = BT_MAUTO_LEFT, R = BT_MAUTO_RIGHT };
    static const struct { bt_node in; double x, w; } T[] = {
        { { .size = { 1, 50, 0 } }, 0, 50 },
        { { .size = { 1, 0, 500 } }, 0, 100 },
        { { .size = { 1, -30, 1000 } }, 0, 170 },
        { { .size = { 1, 250, 0 } }, 0, 250 },
        { { .size = { 1, 60, 0 }, .mauto = L | R }, 70, 60 },
        { { .size = { 1, 60, 0 }, .mauto = L }, 140, 60 },
        { { .size = { 1, 50, 0 }, .mauto = R, .justify_self = BT_ALIGN_CENTER }, 0, 50 },
        { { .size = { 1, 50, 0 }, .justify_self = BT_ALIGN_END }, 150, 50 },
        { { .size_max = { 1, 60, 0 } }, 0, 60 },
        { { .size_max = { 1, 0, 500 } }, 0, 100 },
        { { .size_max = { 1, 400, 0 } }, 0, 200 },
        { { .fit_w = 30, .size_min = { 1, 90, 0 }, .justify_self = BT_ALIGN_START }, 0, 90 },
        { { .fit_w = 30, .mauto = L | R }, 85, 30 },
        { { .size = { 1, 250, 0 }, .mauto = L | R }, 0, 250 },
    };
    int track[1] = { 200 };
    for (size_t i = 0; i < sizeof T / sizeof *T; ++i) {
        bt_node kid = T[i].in;
        kid.display = BX_DISPLAY_BLOCK;
        kid.content_h = 20;
        bt_node root = { .display = BX_DISPLAY_GRID, .grid_cols = 1, .grid_track = track, .grid_ntrack = 1,
                         .children = &kid, .child_count = 1 };
        assert_int_equal(bt_layout(&root, 400), BT_OK);
        assert_rect(&kid, T[i].x, 0, T[i].w, 20);
    }
}

/* Tanda 47: in-flow positioned subtrees paint in the positioned layer. */
static pv_box_def dbox(int parent, int position, int z) {
    pv_box_def b;
    memset(&b, 0, sizeof b);
    b.parent_id = parent;
    b.position = position;
    b.z_index = z;
    return b;
}

/* CSS 2.1 App E: a positioned descendant paints INSIDE its ancestor's stacking context.
 * jkanime: the dark-mode pill (absolute, z auto) inside a z-index:101 fixed header was
 * sorted by its own z (0) and painted BELOW the header, which covered it. */
static void test_positioned_nests_in_ancestor_context(void **state) {
    (void)state;
    pv_box_def bx[6] = {
        dbox(-1, BT_POS_FIXED, 101),           /* 0 header */
        dbox(0, 0, PV_LEN_UNSET),              /* 1 static wrapper */
        dbox(1, BT_POS_RELATIVE, 5),           /* 2 switch label, own context */
        dbox(2, BT_POS_ABSOLUTE, PV_LEN_UNSET),/* 3 pill inside the label */
        dbox(-1, BT_POS_ABSOLUTE, 0),          /* 4 later root, z 0 */
        dbox(-1, BT_POS_ABSOLUTE, 200),        /* 5 later root, z 200 */
    };
    for (size_t i = 0; i < 6; ++i) bx[i].opacity = -1;
    double gx[6] = {0}, gy[6] = {0}, gw[6] = {10, 10, 10, 10, 10, 10}, gh[6] = {10, 10, 10, 10, 10, 10};
    char placed[6] = {1, 1, 1, 1, 1, 1};
    bt_positioned out[8];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning_ex(bx, 6, gx, gy, gw, gh, NULL, NULL, placed,
                                               800, 600, out, 8, &cnt), BT_OK);
    assert_int_equal(cnt, 5);
    /* Both nest in the fixed header; the relative label does not capture (in flow). */
    const size_t want[5] = { 4, 0, 3, 2, 5 };
    for (size_t i = 0; i < 5; ++i) assert_int_equal(out[i].box_index, want[i]);
}

/* Inside an out-of-flow context its children keep their own z order; a negative-z box
 * stays in the flat prefix painted behind the flow (owned-negz, tanda 47). */
static void test_nested_context_orders_its_children(void **state) {
    (void)state;
    pv_box_def bx[5] = {
        dbox(-1, BT_POS_ABSOLUTE, 3),          /* 0 context */
        dbox(0, BT_POS_ABSOLUTE, 2),           /* 1 */
        dbox(0, BT_POS_ABSOLUTE, PV_LEN_UNSET),/* 2 */
        dbox(-1, BT_POS_ABSOLUTE, 2),          /* 3 root, z 2: below the z 3 context */
        dbox(0, BT_POS_ABSOLUTE, -1),          /* 4 negative: flat prefix */
    };
    for (size_t i = 0; i < 5; ++i) bx[i].opacity = -1;
    double g0[5] = {0}, g1[5] = {10, 10, 10, 10, 10};
    char placed[5] = {1, 1, 1, 1, 1};
    bt_positioned out[5];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning_ex(bx, 5, g0, g0, g1, g1, NULL, NULL, placed,
                                               800, 600, out, 5, &cnt), BT_OK);
    assert_int_equal(cnt, 5);
    const size_t want[5] = { 4, 3, 0, 2, 1 };
    for (size_t i = 0; i < 5; ++i) assert_int_equal(out[i].box_index, want[i]);
}

/* fuzz-bt: a box inside a negative-z context is rooted at that context (which stays in
 * the root-level negative prefix), never before it. */
static void test_child_of_negative_context_follows_it(void **state) {
    (void)state;
    pv_box_def bx[3] = {
        dbox(2, BT_POS_ABSOLUTE, -10),         /* 0: negative, inside 2 */
        dbox(0, BT_POS_ABSOLUTE, 0),           /* 1: child of 0 */
        dbox(-1, BT_POS_ABSOLUTE, -46),        /* 2: root negative */
    };
    for (size_t i = 0; i < 3; ++i) bx[i].opacity = -1;
    double g0[3] = {0}, g1[3] = {10, 10, 10};
    char placed[3] = {1, 1, 1};
    bt_positioned out[3];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning_ex(bx, 3, g0, g0, g1, g1, NULL, NULL, placed,
                                               800, 600, out, 3, &cnt), BT_OK);
    const size_t want[3] = { 2, 0, 1 };
    for (size_t i = 0; i < 3; ++i) assert_int_equal(out[i].box_index, want[i]);
    /* ...and paints behind the flow with it, whatever its own z-index (anime.js's canvas). */
    assert_int_equal(bt_behind_count(bx, 3, out, cnt), 3);
    assert_int_equal(bt_behind_root(bx, 3, 1), 0);
    bx[2] = dbox(-1, BT_POS_ABSOLUTE, 3);      /* a negative context inside a positive one stays in it */
    bx[2].opacity = bx[0].opacity;
    assert_int_equal(bt_behind_root(bx, 3, 2), -1);
}

/* CSS 2.1 App E: a header of z-index 10 covers a LATER box of z-index 1, out of flow or painted in a
 * later context of z-index 1; at its own z only an earlier one is under it. */
static void test_defers_above_a_later_lower_box(void **state) {
    (void)state;
    pv_box_def bx[3] = { dbox(-1, BT_POS_RELATIVE, 10), dbox(-1, BT_POS_ABSOLUTE, 1), dbox(1, BT_POS_ABSOLUTE, -1) };
    for (size_t i = 0; i < 3; ++i) bx[i].opacity = -1;
    char flow[3] = { 1, 0, 0 };
    int root[3];
    bt_positioned pos[1] = { { .box_index = 1, .z_index = 1 } };
    assert_int_equal(bt_defer_roots(bx, 3, pos, 1, flow, root, NULL), 1);
    bx[1].z_index = 10;
    assert_int_equal(bt_defer_roots(bx, 3, pos, 1, flow, root, NULL), 0);
    bx[1] = dbox(-1, BT_POS_RELATIVE, 1);      /* the negative box 2 paints inside in-flow context 1 */
    bx[1].opacity = -1;
    flow[1] = 1;
    pos[0] = (bt_positioned){ .box_index = 2, .z_index = -1 };
    assert_int_equal(bt_defer_roots(bx, 3, pos, 1, flow, root, NULL), 1);
    assert_int_equal(root[0], 0);
    assert_int_equal(root[1], -1);
}

/* A relative (in-flow) context does not capture: its subtree is deferred by the painter. */
static void test_relative_context_does_not_capture(void **state) {
    (void)state;
    pv_box_def bx[3] = {
        dbox(-1, BT_POS_RELATIVE, 5),          /* 0 */
        dbox(0, BT_POS_ABSOLUTE, PV_LEN_UNSET),/* 1 */
        dbox(-1, BT_POS_ABSOLUTE, 1),          /* 2 */
    };
    for (size_t i = 0; i < 3; ++i) bx[i].opacity = -1;
    double g0[3] = {0}, g1[3] = {10, 10, 10};
    char placed[3] = {1, 1, 1};
    bt_positioned out[3];
    size_t cnt = 0;
    assert_int_equal(bt_resolve_positioning_ex(bx, 3, g0, g0, g1, g1, NULL, NULL, placed,
                                               800, 600, out, 3, &cnt), BT_OK);
    const size_t want[3] = { 1, 2, 0 };
    for (size_t i = 0; i < 3; ++i) assert_int_equal(out[i].box_index, want[i]);
}

static void test_defer_relative_after_abs(void **state) {
    (void)state;
    /* 0: abs backdrop, 1: wrapper (static), 2: relative section, 3: card inside it. */
    pv_box_def bx[4] = {
        dbox(-1, BT_POS_ABSOLUTE, PV_LEN_UNSET), dbox(-1, 0, PV_LEN_UNSET),
        dbox(1, BT_POS_RELATIVE, PV_LEN_UNSET), dbox(2, 0, PV_LEN_UNSET),
    };
    bt_positioned pos[1] = { { .box_index = 0, .z_index = 0 } };
    char in_flow[4] = { 0, 1, 1, 1 };
    int root[4];
    assert_int_equal(bt_defer_roots(bx, 4, pos, 1, in_flow, root, NULL), 1);
    assert_int_equal(root[0], -1);
    assert_int_equal(root[1], -1);
    assert_int_equal(root[2], 2);
    assert_int_equal(root[3], 2);   /* the descendant rides with its root */
}

/* A box shown through its opacity groups its whole subtree: a root always, and nothing inside leaves it. */
static void test_defer_faded(void **state) {
    (void)state;
    pv_box_def bx[4] = { dbox(-1, 0, PV_LEN_UNSET), dbox(0, 0, PV_LEN_UNSET), dbox(1, BT_POS_RELATIVE, 3),
                         dbox(-1, 0, PV_LEN_UNSET) };
    for (int i = 0; i < 4; ++i) bx[i].opacity = -1;
    bt_positioned pos[1] = { { .box_index = 3, .z_index = 0 } };
    char in_flow[4] = { 1, 1, 1, 0 };
    int root[4];
    assert_int_equal(bt_defer_roots(bx, 4, pos, 1, in_flow, root, NULL), 0);
    bx[0].opacity = 50;
    assert_int_equal(bt_defer_roots(bx, 4, pos, 1, in_flow, root, NULL), 1);
    assert_true(root[0] == 0 && root[1] == 0 && root[2] == 0 && root[3] == -1);
    bx[0].opacity = 100;
    assert_int_equal(bt_defer_roots(bx, 4, pos, 1, in_flow, root, NULL), 0);
    bx[0].opacity = -1; bx[2].opacity = 50;   /* a leaf composes itself */
    assert_int_equal(bt_defer_roots(bx, 4, pos, 1, in_flow, root, NULL), 0);
}

/* What comes after a sticky box scrolls under it, so its turn is the positioned layer's. */
static void test_defer_sticky_alone(void **state) {
    (void)state;
    pv_box_def bx[2] = { { .parent_id = -1, .position = BT_POS_STICKY, .z_index = PV_LEN_UNSET },
                         { .parent_id = 0, .z_index = PV_LEN_UNSET } };
    char in_flow[2] = { 1, 1 };
    int root[2];
    assert_int_equal(bt_defer_roots(bx, 2, NULL, 0, in_flow, root, NULL), 1);
    assert_true(root[0] == 0 && root[1] == 0);
    bx[0].z_index = -1;
    assert_int_equal(bt_defer_roots(bx, 2, NULL, 0, in_flow, root, NULL), 0);
}

static void test_defer_relative_before_abs_is_not_deferred(void **state) {
    (void)state;
    pv_box_def bx[2] = {
        dbox(-1, BT_POS_RELATIVE, PV_LEN_UNSET), dbox(-1, BT_POS_ABSOLUTE, PV_LEN_UNSET),
    };
    bt_positioned pos[1] = { { .box_index = 1, .z_index = 0 } };
    char in_flow[2] = { 1, 0 };
    int root[2];
    assert_int_equal(bt_defer_roots(bx, 2, pos, 1, in_flow, root, NULL), 0);
    assert_int_equal(root[0], -1);
}

static void test_defer_respects_z_order(void **state) {
    (void)state;
    pv_box_def bx[2] = {
        dbox(-1, BT_POS_ABSOLUTE, 5), dbox(-1, BT_POS_RELATIVE, PV_LEN_UNSET),
    };
    bt_positioned pos[1] = { { .box_index = 0, .z_index = 5 } };
    char in_flow[2] = { 0, 1 };
    int root[2];
    /* z 5 paints above a z-auto relative whatever the tree order. */
    assert_int_equal(bt_defer_roots(bx, 2, pos, 1, in_flow, root, NULL), 0);
    bx[1].z_index = 7;               /* above P: now deferred */
    assert_int_equal(bt_defer_roots(bx, 2, pos, 1, in_flow, root, NULL), 1);
    assert_int_equal(root[1], 1);
}

static void test_defer_outermost_root_and_negative_z(void **state) {
    (void)state;
    pv_box_def bx[4] = {
        dbox(-1, BT_POS_ABSOLUTE, PV_LEN_UNSET),
        dbox(-1, BT_POS_RELATIVE, PV_LEN_UNSET),
        dbox(1, BT_POS_RELATIVE, PV_LEN_UNSET),
        dbox(-1, BT_POS_ABSOLUTE, -1),
    };
    bt_positioned pos[2] = { { .box_index = 0, .z_index = 0 },
                             { .box_index = 3, .z_index = -1 } };
    char in_flow[4] = { 0, 1, 1, 0 };
    int root[4];
    assert_int_equal(bt_defer_roots(bx, 4, pos, 2, in_flow, root, NULL), 1);
    assert_int_equal(root[1], 1);
    assert_int_equal(root[2], 1);    /* the inner relative rides with the outer */
    /* Only a negative-z box earlier in the tree: nothing to defer behind. */
    bt_positioned neg[1] = { { .box_index = 3, .z_index = -1 } };
    pv_box_def b2[2] = { dbox(-1, BT_POS_ABSOLUTE, -1), dbox(-1, BT_POS_RELATIVE, PV_LEN_UNSET) };
    char f2[2] = { 0, 1 };
    int r2[2];
    neg[0].box_index = 0;
    assert_int_equal(bt_defer_roots(b2, 2, neg, 1, f2, r2, NULL), 0);
}

static void test_defer_nested_higher_z_keeps_own_turn(void **state) {
    (void)state;
    /* 0: abs z0 backdrop, 1: relative section (z auto), 2: abs ::before inside it,
     * 3: relative layout z:1 inside it, 4: a card under the layout. */
    pv_box_def bx[5] = {
        dbox(-1, BT_POS_ABSOLUTE, 0), dbox(-1, BT_POS_RELATIVE, PV_LEN_UNSET),
        dbox(1, BT_POS_ABSOLUTE, PV_LEN_UNSET), dbox(1, BT_POS_RELATIVE, 1),
        dbox(3, 0, PV_LEN_UNSET),
    };
    bt_positioned pos[2] = { { .box_index = 0, .z_index = 0 }, { .box_index = 2, .z_index = 0 } };
    char in_flow[5] = { 0, 1, 0, 1, 1 };
    int root[5];
    assert_int_equal(bt_defer_roots(bx, 5, pos, 2, in_flow, root, NULL), 2);
    assert_int_equal(root[1], 1);
    assert_int_equal(root[3], 3);   /* z 1 > section z 0: its own turn, after ::before */
    assert_int_equal(root[4], 3);   /* its content rides with it, not with the section */
    /* Same z: the ::before inside the section still comes earlier in the tree, so the layout keeps
     * its turn behind it; with nothing out of flow inside, it rides with the section. */
    bx[3].z_index = PV_LEN_UNSET;
    assert_int_equal(bt_defer_roots(bx, 5, pos, 2, in_flow, root, NULL), 2);
    assert_int_equal(root[3], 3);
    assert_int_equal(bt_defer_roots(bx, 5, pos, 1, in_flow, root, NULL), 1);
    assert_int_equal(root[3], 1);
}

static void test_defer_inside_a_context(void **state) {
    (void)state;
    /* 0: abs elsewhere, 1: relative z:1 wrapper, 2: section, 3: its abs ::before, 4: text z:1.
     * The banner of the Chrome Web Store: the text went under the ::before. */
    pv_box_def bx[5] = {
        dbox(-1, BT_POS_ABSOLUTE, PV_LEN_UNSET), dbox(-1, BT_POS_RELATIVE, 1),
        dbox(1, BT_POS_RELATIVE, PV_LEN_UNSET), dbox(2, BT_POS_ABSOLUTE, PV_LEN_UNSET),
        dbox(2, BT_POS_RELATIVE, 1),
    };
    bt_positioned pos[2] = { { .box_index = 0, .z_index = 0 }, { .box_index = 3, .z_index = 0 } };
    char in_flow[5] = { 0, 1, 1, 0, 1 };
    int root[5];
    bt_defer_roots(bx, 5, pos, 2, in_flow, root, NULL);
    assert_int_equal(root[1], 1);
    assert_int_equal(root[4], 4);
    assert_int_equal(bt_defer_z(bx, 5, root, 4), 1);
    /* Inside z:5 the text's own z is local: it takes the turn of its context. */
    bx[1].z_index = 5;
    bt_defer_roots(bx, 5, pos, 2, in_flow, root, NULL);
    assert_int_equal(root[4], 4);
    assert_int_equal(bt_defer_z(bx, 5, root, 4), 5);
    /* A ::before stacked above it stays above: the text rides with the wrapper. */
    bx[3].z_index = 2;
    pos[1].z_index = 2;
    bt_defer_roots(bx, 5, pos, 2, in_flow, root, NULL);
    assert_int_equal(root[4], 1);
}

static void test_defer_uses_tree_order_not_index(void **state) {
    (void)state;
    /* The absolute box (id 0) is NESTED in the relative one (id 1): it holds the
     * lower id but comes after its parent in the tree, so the parent is not
     * "above an earlier absolute" and nothing is deferred. */
    pv_box_def bx[2] = {
        dbox(1, BT_POS_ABSOLUTE, PV_LEN_UNSET), dbox(-1, BT_POS_RELATIVE, PV_LEN_UNSET),
    };
    bt_positioned pos[1] = { { .box_index = 0, .z_index = 0 } };
    char in_flow[2] = { 0, 1 };
    int root[2];
    size_t order[2];
    assert_int_equal(bt_defer_roots(bx, 2, pos, 1, in_flow, root, order), 0);
    assert_true(order[1] < order[0]);
}

static void test_defer_fails_open(void **state) {
    (void)state;
    int root[2] = { 7, 7 };
    assert_int_equal(bt_defer_roots(NULL, 2, NULL, 0, NULL, root, NULL), 0);
    assert_int_equal(root[0], -1);
    assert_int_equal(root[1], -1);
    assert_int_equal(bt_defer_roots(NULL, 0, NULL, 0, NULL, NULL, NULL), 0);
    /* a parent cycle never loops */
    pv_box_def bx[2] = { dbox(1, BT_POS_RELATIVE, PV_LEN_UNSET), dbox(0, BT_POS_ABSOLUTE, PV_LEN_UNSET) };
    bt_positioned pos[1] = { { .box_index = 1, .z_index = 0 } };
    char in_flow[2] = { 1, 0 };
    (void)bt_defer_roots(bx, 2, pos, 1, in_flow, root, NULL);
}

/* The walk tree_order replaced: the oracle for its ranks. */
static void naive_order(const pv_box_def *b, size_t n, size_t i, char *seen, size_t *rank, size_t *out) {
    if (seen[i]) return;
    seen[i] = 1;
    out[i] = (*rank)++;
    for (size_t k = 0; k < n; ++k) if (b[k].parent_id == (int)i) naive_order(b, n, k, seen, rank, out);
}

static void test_tree_order_matches_recursive_walk(void **state) {
    (void)state;
    enum { N = 300 };
    unsigned seed = 11;
    static pv_box_def b[N];
    static bt_positioned out[N];
    for (int round = 0; round < 40; ++round) {
        for (size_t i = 0; i < N; ++i) {
            seed = seed * 1103515245u + 12345u;
            memset(&b[i], 0, sizeof b[i]);
            b[i].parent_id = ((seed >> 16) % 9 == 0) ? -1 : (int)((seed >> 12) % (N + 3)) - 1;  /* cycles, dangling */
            if (round % 2 == 0 && b[i].parent_id >= (int)i) b[i].parent_id = (int)i - 1;         /* a proper tree */
            b[i].position = BT_POS_RELATIVE;
            b[i].z_index = PV_LEN_UNSET;
        }
        char seen[N] = {0};
        size_t want[N], rank = 0, n = 0;
        for (size_t i = 0; i < N; ++i) if (b[i].parent_id == -1) naive_order(b, N, i, seen, &rank, want);
        for (size_t i = 0; i < N; ++i) if (!seen[i]) want[i] = rank++;
        assert_int_equal(bt_resolve_positioning(b, N, NULL, NULL, NULL, NULL, 800, 600, out, N, &n), BT_OK);
        assert_int_equal(n, N);
        for (size_t i = 0; i < n; ++i) assert_int_equal(out[i].doc_order, want[out[i].box_index]);
    }
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_grid_justify_self),
        cmocka_unit_test(test_grid_item_own_size),
        cmocka_unit_test(test_grid_row_span_alignment),
        cmocka_unit_test(test_grid_row_span_shares),
        cmocka_unit_test(test_flex_single_line_definite_height),
        cmocka_unit_test(test_flex_align_content),
        cmocka_unit_test(test_null_root),
        cmocka_unit_test(test_leaf),
        cmocka_unit_test(test_leaf_with_padding),
        cmocka_unit_test(test_block_stacking_with_collapse),
        cmocka_unit_test(test_flex_row_grow),
        cmocka_unit_test(test_grid_zero_fr_row),
        cmocka_unit_test(test_abs_auto_offset),
        cmocka_unit_test(test_flex_cross_auto_margins),
        cmocka_unit_test(test_flex_gap_and_justify_center),
        cmocka_unit_test(test_flex_wrap_two_lines),
        cmocka_unit_test(test_flex_wrap_reverse_two_lines),
        cmocka_unit_test(test_flex_row_reverse),
        cmocka_unit_test(test_flex_nowrap_default_single_line_unchanged),
        cmocka_unit_test(test_flex_wrap_row_gap_distinct_from_gap),
        cmocka_unit_test(test_flex_cross_axis_align),
        cmocka_unit_test(test_grid_row_gap_distinct_from_gap),
        cmocka_unit_test(test_grid_without_row_gap_falls_back_to_gap),
        cmocka_unit_test(test_grid),
        cmocka_unit_test(test_grid_weighted_tracks),
        cmocka_unit_test(test_grid_column_span),
        cmocka_unit_test(test_grid_row_tracks_definite_height),
        cmocka_unit_test(test_grid_spanning_item_fits_tracked_rows),
        cmocka_unit_test(test_nested_flex_in_block),
        cmocka_unit_test(test_display_none_skipped),
        cmocka_unit_test(test_grid_bad_columns),
        cmocka_unit_test(test_flex_negative_gap),
        cmocka_unit_test(test_children_cap),
        cmocka_unit_test(test_depth_cap),
        cmocka_unit_test(test_positioning_null_args),
        cmocka_unit_test(test_positioning_static_unchanged),
        cmocka_unit_test(test_positioning_relative_offset),
        cmocka_unit_test(test_positioning_absolute_against_ancestor),
        cmocka_unit_test(test_positioning_absolute_against_viewport),
        cmocka_unit_test(test_positioning_fixed_against_viewport),
        cmocka_unit_test(test_positioning_sticky_rests_in_the_flow),
        cmocka_unit_test(test_positioning_stacking_order),
        cmocka_unit_test(test_positioning_doc_order_tiebreak),
        cmocka_unit_test(test_positioning_no_insets),
        cmocka_unit_test(test_positioning_null_geometry),
        cmocka_unit_test(test_positioning_nbox_cap),
        cmocka_unit_test(test_static_position_absolute_auto_insets),
        cmocka_unit_test(test_static_position_fixed_auto_insets),
        cmocka_unit_test(test_static_position_explicit_insets_win),
        cmocka_unit_test(test_static_position_mixed_axis),
        cmocka_unit_test(test_static_position_right_inset_keeps_anchor),
        cmocka_unit_test(test_static_position_null_arrays_legacy),
        cmocka_unit_test(test_abspos_resolves_against_placed_ancestor),
        cmocka_unit_test(test_abspos_unplaced_without_anchor_falls_to_viewport),
        cmocka_unit_test(test_box_hidden_self),
        cmocka_unit_test(test_in_subtree),
        cmocka_unit_test(test_box_hidden_ancestor),
        cmocka_unit_test(test_box_hidden_fail_closed),
        cmocka_unit_test(test_oof_anchor_none_on_static_chain),
        cmocka_unit_test(test_oof_anchor_self),
        cmocka_unit_test(test_oof_anchor_via_ancestor),
        cmocka_unit_test(test_oof_nested_absolute_anchor_vs_root),
        cmocka_unit_test(test_oof_relative_does_not_anchor),
        cmocka_unit_test(test_oof_fail_open),
        cmocka_unit_test(test_flex_auto_margin_pushes_item),
        cmocka_unit_test(test_oof_avail_stretch_and_shrink),
        cmocka_unit_test(test_defer_relative_after_abs),
        cmocka_unit_test(test_defer_sticky_alone),
        cmocka_unit_test(test_defer_faded),
        cmocka_unit_test(test_defer_relative_before_abs_is_not_deferred),
        cmocka_unit_test(test_defer_respects_z_order),
        cmocka_unit_test(test_defer_outermost_root_and_negative_z),
        cmocka_unit_test(test_defer_nested_higher_z_keeps_own_turn),
        cmocka_unit_test(test_defer_inside_a_context),
        cmocka_unit_test(test_defer_uses_tree_order_not_index),
        cmocka_unit_test(test_defer_fails_open),
        cmocka_unit_test(test_positioned_nests_in_ancestor_context),
        cmocka_unit_test(test_nested_context_orders_its_children),
        cmocka_unit_test(test_relative_context_does_not_capture),
        cmocka_unit_test(test_child_of_negative_context_follows_it),
        cmocka_unit_test(test_defers_above_a_later_lower_box),
        cmocka_unit_test(test_fixed_pinned_self_and_subtree),
        cmocka_unit_test(test_fixed_pinned_absolute_is_not),
        cmocka_unit_test(test_fixed_pinned_captured_by_transform_or_filter),
        cmocka_unit_test(test_grid_align_content),
        cmocka_unit_test(test_containing_block_is_padding_box),
        cmocka_unit_test(test_fixed_pinned_fails_open),
        cmocka_unit_test(test_tree_order_matches_recursive_walk),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
