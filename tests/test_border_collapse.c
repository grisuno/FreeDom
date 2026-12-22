/* test_border_collapse.c - spec/border_collapse.md. */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <string.h>
#include <cmocka.h>

#include "border_collapse.h"
#include "css.h"

static bcl_side line(int w, int style, int color) { return (bcl_side){ w, style, color }; }

static bcl_cell cell(int r, int c, int rs, int cs, bcl_side s) {
    return (bcl_cell){ r, c, rs, cs, { s, s, s, s } };
}

static void test_winner(void **st) {
    (void)st;
    bcl_side solid = line(1, CSS_BST_SOLID, 1), thick = line(3, CSS_BST_DOTTED, 2);
    bcl_side dbl = line(1, CSS_BST_DOUBLE, 3), hid = line(0, CSS_BST_HIDDEN, 4);
    assert_int_equal(bcl_winner(solid, thick).color, 2);
    assert_int_equal(bcl_winner(solid, dbl).color, 3);
    assert_int_equal(bcl_winner(thick, hid).color, 4);
    assert_int_equal(bcl_winner(line(1, CSS_BST_SOLID, 7), line(1, CSS_BST_SOLID, 8)).color, 7);
}

/* Two by two, 1px cells: every shared line is painted once, the outer ones whole. */
static void test_shared_once(void **st) {
    (void)st;
    bcl_side s = line(1, CSS_BST_SOLID, 5), none[4] = { { 0 } }, rows[8] = { { 0 } };
    bcl_cell c[4] = { cell(0, 0, 1, 1, s), cell(0, 1, 1, 1, s), cell(1, 0, 1, 1, s), cell(1, 1, 1, 1, s) };
    assert_int_equal(bcl_resolve(c, 4, rows, 2, 2, none), 1);
    assert_int_equal(c[0].side[BCL_LEFT].width, 1);
    assert_int_equal(c[0].side[BCL_TOP].width, 1);
    assert_int_equal(c[0].side[BCL_RIGHT].width + c[1].side[BCL_LEFT].width, 1);
    assert_int_equal(c[0].side[BCL_BOTTOM].width + c[2].side[BCL_TOP].width, 1);
    assert_int_equal(c[3].side[BCL_RIGHT].width, 1);
    assert_int_equal(c[3].side[BCL_BOTTOM].width, 1);
}

/* The table's frame merges into the outer cells and never into the inner lines. */
static void test_table_frame(void **st) {
    (void)st;
    bcl_side s = line(1, CSS_BST_SOLID, 5), f = line(3, CSS_BST_SOLID, 9), rows[4] = { { 0 } };
    bcl_side frame[4] = { f, f, f, f };
    bcl_cell c[2] = { cell(0, 0, 1, 1, s), cell(0, 1, 1, 1, s) };
    assert_int_equal(bcl_resolve(c, 2, rows, 1, 2, frame), 1);
    assert_int_equal(c[0].side[BCL_LEFT].width, 3);
    assert_int_equal(c[0].side[BCL_LEFT].color, 9);
    assert_int_equal(c[1].side[BCL_TOP].width, 3);
    assert_int_equal(c[0].side[BCL_RIGHT].width + c[1].side[BCL_LEFT].width, 1);
}

static void test_row_border_and_hidden(void **st) {
    (void)st;
    bcl_side z = { 0 }, none[4] = { z, z, z, z }, rows[8] = { z, z, line(2, CSS_BST_SOLID, 6), z, z, z, z, z };
    bcl_cell c[2] = { cell(0, 0, 1, 1, z), cell(1, 0, 1, 1, z) };
    assert_int_equal(bcl_resolve(c, 2, rows, 2, 1, none), 1);
    assert_int_equal(c[0].side[BCL_BOTTOM].width, 1);
    assert_int_equal(c[1].side[BCL_TOP].width, 1);
    assert_int_equal(c[1].side[BCL_TOP].color, 6);
    bcl_cell h[2] = { cell(0, 0, 1, 1, line(0, CSS_BST_HIDDEN, 0)), cell(0, 1, 1, 1, line(4, CSS_BST_SOLID, 1)) };
    assert_int_equal(bcl_resolve(h, 2, rows, 1, 2, none), 1);
    assert_int_equal(h[1].side[BCL_LEFT].width, 0);
}

/* A dashed line is not cut in two. */
static void test_other_styles_stay_whole(void **st) {
    (void)st;
    bcl_side d = line(4, CSS_BST_DASHED, 1), z = { 0 }, none[4] = { z, z, z, z }, rows[4] = { z, z, z, z };
    bcl_cell c[2] = { cell(0, 0, 1, 1, d), cell(0, 1, 1, 1, d) };
    assert_int_equal(bcl_resolve(c, 2, rows, 1, 2, none), 1);
    assert_int_equal(c[0].side[BCL_RIGHT].width, 0);
    assert_int_equal(c[1].side[BCL_LEFT].width, 4);
}

static void test_refuses(void **st) {
    (void)st;
    bcl_side z = { 0 }, none[4] = { z, z, z, z }, rows[4] = { z, z, z, z };
    bcl_cell c = cell(0, 1, 1, 1, line(1, CSS_BST_SOLID, 1));
    assert_int_equal(bcl_resolve(&c, 1, rows, 1, 1, none), 0);
    assert_int_equal(c.side[0].width, 1);
    c.col = 0;
    assert_int_equal(bcl_resolve(&c, 1, rows, 1 << 20, 1 << 20, none), 0);
    assert_int_equal(bcl_resolve(NULL, 1, rows, 1, 1, none), 0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_winner),
        cmocka_unit_test(test_shared_once),
        cmocka_unit_test(test_table_frame),
        cmocka_unit_test(test_row_border_and_hidden),
        cmocka_unit_test(test_other_styles_stay_whole),
        cmocka_unit_test(test_refuses),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
