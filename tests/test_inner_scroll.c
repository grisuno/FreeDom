/* inner_scroll (spec/inner_scroll.md). */
#include <math.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <cmocka.h>

#include "inner_scroll.h"

static void test_offsets_by_node(void **state) {
    (void)state;
    isc_table t;
    isc_clear(&t);
    assert_true(isc_get(&t, 7) == 0.0);
    isc_set(&t, 7, 120.0);
    isc_set(&t, 9, 30.0);
    isc_set(&t, 7, 80.0);
    assert_true(isc_get(&t, 7) == 80.0 && isc_get(&t, 9) == 30.0);
    assert_int_equal(t.n, 2);
    isc_set(&t, 9, NAN);
    assert_true(isc_get(&t, 9) == 0.0);
    isc_set(&t, 9, -5.0);
    assert_true(isc_get(&t, 9) == 0.0);
}

static void test_the_oldest_is_forgotten(void **state) {
    (void)state;
    isc_table t;
    isc_clear(&t);
    for (uint32_t i = 0; i < ISC_MAX; ++i) isc_set(&t, i, 1.0 + i);
    isc_set(&t, 0, 500.0);                  /* node 0 is fresh again: 1 is the oldest */
    isc_set(&t, 1000, 9.0);
    assert_int_equal(t.n, ISC_MAX);
    assert_true(isc_get(&t, 0) == 500.0 && isc_get(&t, 1000) == 9.0 && isc_get(&t, 1) == 0.0);
}

static void test_moves_until_the_edge(void **state) {
    (void)state;
    assert_true(isc_clamp(300.0, 200.0) == 200.0 && isc_clamp(-1.0, 200.0) == 0.0);
    assert_true(isc_clamp(10.0, -4.0) == 0.0 && isc_clamp(INFINITY, 200.0) == 0.0);
    assert_int_equal(isc_can_move(0.0, 200.0, 40.0), 1);
    assert_int_equal(isc_can_move(200.0, 200.0, 40.0), 0);
    assert_int_equal(isc_can_move(0.0, 200.0, -40.0), 0);
    assert_int_equal(isc_can_move(200.0, 200.0, -40.0), 1);
    assert_int_equal(isc_can_move(0.0, 0.0, 40.0), 0);
}

static void test_thumb(void **state) {
    (void)state;
    double y = -1.0, h = -1.0;
    assert_int_equal(isc_thumb(100.0, 100.0, 100.0, 50.0, &y, &h), 1);
    assert_true(h == 50.0 && y == 25.0);
    assert_true(isc_from_thumb(100.0, h, 100.0, y) == 50.0);
    assert_int_equal(isc_thumb(100.0, 100.0, 99900.0, 99900.0, &y, &h), 1);
    assert_true(h == ISC_THUMB_MIN && y == 100.0 - ISC_THUMB_MIN);
    assert_int_equal(isc_thumb(100.0, 100.0, 0.0, 0.0, &y, &h), 0);
    assert_true(isc_from_thumb(10.0, 10.0, 50.0, 3.0) == 0.0);
}

static void test_sticky(void **state) {
    (void)state;
    /* top, height, scrollport, insets, containing block */
    assert_true(isc_stick(100, 20, 0, 500, 10, NAN, 0, 1000) == 0.0);       /* in sight: it rests */
    assert_true(isc_stick(100, 20, 300, 800, 10, NAN, 0, 1000) == 210.0);   /* 10 below the edge */
    assert_true(isc_stick(100, 20, 300, 800, 10, NAN, 0, 200) == 80.0);     /* held by its parent */
    assert_true(isc_stick(100, 20, 300, 800, 10, NAN, 0, 110) == 0.0);      /* a parent it overflows */
    assert_true(isc_stick(900, 20, 0, 500, NAN, 0, 0, 1000) == -420.0);     /* bottom: 0 */
    assert_true(isc_stick(900, 20, 0, 500, NAN, 0, 880, 1000) == -20.0);
    assert_true(isc_stick(100, 20, 300, 800, NAN, NAN, 0, 1000) == 0.0);    /* no inset, no stickiness */
    assert_true(isc_stick(100, 20, 300, 800, -60, NAN, 0, 1000) == 140.0);
    assert_true(isc_stick(NAN, 20, 300, 800, 10, NAN, 0, 1000) == 0.0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_offsets_by_node),
        cmocka_unit_test(test_the_oldest_is_forgotten),
        cmocka_unit_test(test_moves_until_the_edge),
        cmocka_unit_test(test_thumb),
        cmocka_unit_test(test_sticky),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
