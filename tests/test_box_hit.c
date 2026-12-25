/*
 * test_box_hit -- CMocka suite for the box hit-test fallback (spec/box_hit.md).
 */
#include <math.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include <cmocka.h>

#include "box_hit.h"

static void test_innermost_wins(void **state) {
    (void)state;
    /* body > anchor > checkbox (the hCaptcha widget shape) */
    const bh_rect r[] = {
        { 0, 0, 302, 76, 1, 0, 0 },
        { 0, 0, 300, 74, 2, 0, 0 },
        { 16, 23, 28, 28, 3, 0, 0 },
    };
    assert_int_equal(bh_pick(r, 3, 30, 30), 3);
    assert_int_equal(bh_pick(r, 3, 100, 30), 2);
    assert_int_equal(bh_pick(r, 3, 301, 75), 1);
    assert_int_equal(bh_pick(r, 3, 400, 30), DOM_NODE_NONE);
}

static void test_half_open_edges(void **state) {
    (void)state;
    const bh_rect r[] = { { 10, 10, 10, 10, 7, 0, 0 } };
    assert_int_equal(bh_pick(r, 1, 10, 10), 7);
    assert_int_equal(bh_pick(r, 1, 19.99, 19.99), 7);
    assert_int_equal(bh_pick(r, 1, 20, 15), DOM_NODE_NONE);
    assert_int_equal(bh_pick(r, 1, 15, 20), DOM_NODE_NONE);
}

static void test_ties_layer_then_order(void **state) {
    (void)state;
    const bh_rect r[] = {
        { 0, 0, 50, 50, 1, 1, 0 },
        { 0, 0, 50, 50, 2, 0, 0 },
        { 0, 0, 50, 50, 3, 1, 0 },
        { 0, 0, 50, 50, 4, -1, 0 },
    };
    assert_int_equal(bh_pick(r, 4, 5, 5), 3);
    assert_int_equal(bh_pick(r, 2, 5, 5), 1);
    assert_int_equal(bh_pick(&r[1], 1, 5, 5), 2);
}

static void test_degenerate_skipped(void **state) {
    (void)state;
    const bh_rect r[] = {
        { 0, 0, 0, 10, 1, 0, 0 },
        { 0, 0, 10, -1, 2, 0, 0 },
        { 0, 0, NAN, 10, 3, 0, 0 },
        { 0, 0, 5, 5, DOM_NODE_NONE, 0, 0 },
        { 0, 0, INFINITY, 10, 5, 0, 0 },
        { 0, 0, 100, 100, 6, 0, 0 },
    };
    assert_int_equal(bh_pick(r, 6, 1, 1), 6);
    assert_int_equal(bh_pick(NULL, 3, 1, 1), DOM_NODE_NONE);
    assert_int_equal(bh_pick(r, 0, 1, 1), DOM_NODE_NONE);
    assert_int_equal(bh_pick(r, 6, NAN, 1), DOM_NODE_NONE);
}

/* A child that overflows a narrower parent is still the innermost element: area alone picked the
 * parent, and a click on Facebook's login field hit the <div> around it. */
static void test_descendant_beats_smaller_ancestor(void **state) {
    (void)state;
    static const int parent[] = { -1, 0, 1, 0 };
    bh_rect r[] = {
        { 0, 0, 200, 100, 10, 0, 0 },
        { 4, 0, 92, 38, 11, 0, 1 },       /* parent, 4 px narrower */
        { 2, 0, 96, 38, 12, 0, 2 },       /* its child */
        { 0, 0, 98, 38, 13, 0, 3 },       /* an unrelated, larger sibling */
    };
    assert_int_equal(bh_pick_tree(r, 4, 50, 10, parent, 4), 12);
    assert_int_equal(bh_pick_tree(r, 4, 50, 10, NULL, 0), 11);
    assert_int_equal(bh_pick_tree(r, 4, 150, 10, parent, 4), 10);
    static const int loop[] = { 1, 0, 1, 0 };          /* a malformed tree still ends */
    (void)bh_pick_tree(r, 4, 50, 10, loop, 4);
}

/* make hitparity, stacking.html: a grid item pulled over its narrower neighbour is on top of it. */
static void test_painted_last_wins(void **state) {
    (void)state;
    static const int parent[] = { -1, 0, 0, 0, 3 }, flat[5] = { 0 }, raised[] = { 0, 1, 0, 0, 0 }, sunk[] = { 0, 0, 0, -1, 7 };
    const bh_rect r[] = {
        { 0, 0, 400, 100, 10, 0, 0 },
        { 0, 0, 200, 60, 11, 0, 1 },
        { 0, 0, 50, 60, 12, 0, 2 },
        { 0, 0, 260, 60, 13, 0, 3 },
        { 0, 0, 260, 30, 14, 0, 4 },
    };
#define PICK(level, x, y) bh_pick_rect(r, 5, x, y, parent, level, 5)->node
    assert_int_equal(PICK(flat, 10, 50), 13);        /* later than both, though wider */
    assert_int_equal(PICK(flat, 10, 10), 14);        /* its child */
    assert_int_equal(PICK(raised, 10, 10), 11);      /* positioned: over the later branch, child included */
    assert_int_equal(PICK(sunk, 10, 10), 12);        /* z 7 inside a branch at -1 stays under */
    assert_int_equal(PICK(flat, 300, 10), 10);
#undef PICK
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_innermost_wins),
        cmocka_unit_test(test_half_open_edges),
        cmocka_unit_test(test_ties_layer_then_order),
        cmocka_unit_test(test_degenerate_skipped),
        cmocka_unit_test(test_descendant_beats_smaller_ancestor),
        cmocka_unit_test(test_painted_last_wins),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
