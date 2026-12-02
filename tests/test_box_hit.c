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
        { 0, 0, 302, 76, 1, 0 },
        { 0, 0, 300, 74, 2, 0 },
        { 16, 23, 28, 28, 3, 0 },
    };
    assert_int_equal(bh_pick(r, 3, 30, 30), 3);
    assert_int_equal(bh_pick(r, 3, 100, 30), 2);
    assert_int_equal(bh_pick(r, 3, 301, 75), 1);
    assert_int_equal(bh_pick(r, 3, 400, 30), DOM_NODE_NONE);
}

static void test_half_open_edges(void **state) {
    (void)state;
    const bh_rect r[] = { { 10, 10, 10, 10, 7, 0 } };
    assert_int_equal(bh_pick(r, 1, 10, 10), 7);
    assert_int_equal(bh_pick(r, 1, 19.99, 19.99), 7);
    assert_int_equal(bh_pick(r, 1, 20, 15), DOM_NODE_NONE);
    assert_int_equal(bh_pick(r, 1, 15, 20), DOM_NODE_NONE);
}

static void test_ties_layer_then_order(void **state) {
    (void)state;
    const bh_rect r[] = {
        { 0, 0, 50, 50, 1, 1 },
        { 0, 0, 50, 50, 2, 0 },
        { 0, 0, 50, 50, 3, 1 },
        { 0, 0, 50, 50, 4, -1 },
    };
    assert_int_equal(bh_pick(r, 4, 5, 5), 3);
    assert_int_equal(bh_pick(r, 2, 5, 5), 1);
    assert_int_equal(bh_pick(&r[1], 1, 5, 5), 2);
}

static void test_degenerate_skipped(void **state) {
    (void)state;
    const bh_rect r[] = {
        { 0, 0, 0, 10, 1, 0 },
        { 0, 0, 10, -1, 2, 0 },
        { 0, 0, NAN, 10, 3, 0 },
        { 0, 0, 5, 5, DOM_NODE_NONE, 0 },
        { 0, 0, INFINITY, 10, 5, 0 },
        { 0, 0, 100, 100, 6, 0 },
    };
    assert_int_equal(bh_pick(r, 6, 1, 1), 6);
    assert_int_equal(bh_pick(NULL, 3, 1, 1), DOM_NODE_NONE);
    assert_int_equal(bh_pick(r, 0, 1, 1), DOM_NODE_NONE);
    assert_int_equal(bh_pick(r, 6, NAN, 1), DOM_NODE_NONE);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_innermost_wins),
        cmocka_unit_test(test_half_open_edges),
        cmocka_unit_test(test_ties_layer_then_order),
        cmocka_unit_test(test_degenerate_skipped),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
