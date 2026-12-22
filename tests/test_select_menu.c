#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <cmocka.h>

#include "select_menu.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

static void add(sm_buf *b, unsigned f, const char *v, const char *l) {
    assert_int_equal(sm_append(b, f, v, strlen(v), l, strlen(l)), 0);
}

static void eq(const char *s, size_t n, const char *want) {
    assert_int_equal(n, strlen(want));
    assert_memory_equal(s, want, n);
}

/* Given options with separators in their text, when they travel, then each is still itself. */
static void test_options_round_trip(void **state) {
    (void)state;
    sm_buf b = { 0 };
    add(&b, 0, "", "a|b||c");
    add(&b, SM_GROUP, "", "Group");
    add(&b, SM_IN_GROUP | SM_HIDDEN, "x\x1fy", "evil\x1e" "0z\x1fw");
    add(&b, SM_SELECTED | SM_IN_GROUP, "v", "");
    sm_opt o[8];
    assert_int_equal(sm_parse(b.s, 0, NULL, 0), 4);
    assert_int_equal(sm_parse(b.s, 0, o, 8), 4);
    eq(o[0].value, o[0].vlen, "");
    eq(o[0].label, o[0].llen, "a|b||c");
    assert_int_equal(o[1].index, -1);
    eq(o[2].value, o[2].vlen, "x y");
    eq(o[2].label, o[2].llen, "evil 0z w");
    assert_int_equal(o[2].index, 1);
    assert_int_equal(o[3].index, 2);
    assert_int_equal(sm_parse(b.s, 1, o, 8), 3);
    assert_int_equal(o[2].index, 2);          /* a hidden option keeps its number */
    free(b.s);
    assert_int_equal(sm_parse(NULL, 0, NULL, 0), 0);
    assert_int_equal(sm_parse("0no end", 0, NULL, 0), 0);
    assert_int_equal(sm_parse("zz\x1f" "a\x1e" "0b\x1f" "c\x1e", 0, o, 8), 1);
    eq(o[0].value, o[0].vlen, "b");
}

static void test_the_current_option(void **state) {
    (void)state;
    sm_buf b = { 0 };
    sm_opt o;
    assert_int_equal(sm_current("", -1, &o), 0);
    add(&b, SM_GROUP, "", "g");
    add(&b, SM_DISABLED, "0", "zero");
    add(&b, 0, "1", "one");
    add(&b, 0, "2", "two");
    assert_int_equal(sm_current(b.s, -1, &o), 1);
    eq(o.value, o.vlen, "1");
    assert_int_equal(sm_current(b.s, 2, &o), 1);
    eq(o.value, o.vlen, "2");
    assert_int_equal(sm_current(b.s, 99, &o), 1);
    eq(o.value, o.vlen, "1");
    add(&b, SM_SELECTED, "3", "three");
    add(&b, SM_SELECTED | SM_DISABLED, "4", "four");
    assert_int_equal(sm_current(b.s, -1, &o), 1);
    eq(o.value, o.vlen, "4");
    free(b.s);
}

static void test_the_keyboard(void **state) {
    (void)state;
    sm_buf b = { 0 };
    add(&b, SM_GROUP, "", "g");
    add(&b, 0, "", "Alpha");
    add(&b, SM_DISABLED, "", "Beta");
    add(&b, 0, "", " beta two");
    add(&b, 0, "", "Alto");
    sm_opt o[8];
    size_t n = sm_parse(b.s, 1, o, 8);
    assert_int_equal(sm_step(o, n, -1, 1, 1), 1);
    assert_int_equal(sm_step(o, n, 1, 1, 1), 3);
    assert_int_equal(sm_step(o, n, 1, -1, 1), 1);
    assert_int_equal(sm_step(o, n, 1, 1, 100), 4);
    assert_int_equal(sm_step(o, n, (int)n, -1, 1), 4);
    assert_int_equal(sm_step(o, 1, -1, 1, 1), -1);
    assert_int_equal(sm_type(o, n, 0, "BE", 2), 3);
    assert_int_equal(sm_type(o, n, 2, "al", 2), 4);
    assert_int_equal(sm_type(o, n, 0, "zz", 2), -1);
    free(b.s);
}

static void test_the_place_of_the_list(void **state) {
    (void)state;
    sm_box b;
    assert_int_equal(sm_place(10, 100, 80, 20, 50, 3, 20, 0, 50, 400, 400, &b), 0);
    assert_true(b.x == 10 && b.y == 120 && b.w == 80 && b.h == 60 && b.rows == 3);
    assert_int_equal(sm_place(350, 400, 40, 20, 120, 5, 20, 0, 50, 400, 400, &b), 0);
    assert_true(b.x == 280 && b.w == 120 && b.y == 300 && b.rows == 5);      /* above */
    assert_int_equal(sm_place(0, 200, 40, 20, 0, 100, 20, 0, 50, 400, 400, &b), 0);
    assert_true(b.y == 220 && b.rows == 11);
    assert_int_equal(sm_row_at(&b, 100, 5, 1, 220), 5);
    assert_int_equal(sm_row_at(&b, 100, 5, 1, 241), 6);
    assert_int_equal(sm_row_at(&b, 100, 5, 1, 219), -1);
    assert_int_equal(sm_scroll(&b, 100, 5, 2), 2);
    assert_int_equal(sm_scroll(&b, 100, 5, 40), 30);
    assert_int_equal(sm_scroll(&b, 100, 99, -1), 89);
    assert_int_equal(sm_place(0, -500, 40, 2000, 0, 4, 20, 0, 50, 400, 400, &b), 0);
    assert_true(b.y == 50 && b.rows == 4);
    assert_int_equal(sm_place(0, 0, 1, 1, 1, 0, 20, 0, 0, 400, 400, &b), -1);
    assert_int_equal(sm_place((double)NAN, 0, 1, 1, 1, 1, 20, 0, 0, 400, 400, &b), -1);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_options_round_trip),
        cmocka_unit_test(test_the_current_option),
        cmocka_unit_test(test_the_keyboard),
        cmocka_unit_test(test_the_place_of_the_list),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
