/* test_hit_stack -- spec/hit_stack.md. */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include <cmocka.h>

#include "hit_stack.h"

#define BOX(N, P, X, Y, W, H) .node = (N), .parent = (P), .boxed = 1, .lx = -(X), .ly = -(Y), .w = (W), .h = (H)
#define COUNT(A) (sizeof(A) / sizeof((A)[0]))

/* The boxes are written where they are; the point then moves over them. */
static size_t pick(const hs_elem *e, size_t n, double x, double y, dom_node_id *o, size_t cap) {
    hs_elem at[16];
    if (e == NULL) return hs_pick(NULL, n, o, cap);
    assert_true(n <= COUNT(at));
    for (size_t i = 0; i < n; ++i) { at[i] = e[i]; at[i].lx += x; at[i].ly += y; }
    return hs_pick(at, n, o, cap);
}

static dom_node_id top(const hs_elem *e, size_t n, double x, double y) {
    dom_node_id o[8];
    return pick(e, n, x, y, o, 8) > 0 ? o[0] : DOM_NODE_NONE;
}

static void test_flow_order(void **state) {
    (void)state;
    const hs_elem e[] = { { BOX(1, -1, 0, 0, 100, 100) }, { BOX(2, 0, 0, 0, 50, 50) }, { BOX(3, 0, 25, 0, 50, 50) } };
    assert_int_equal(top(e, 3, 10, 10), 2);
    assert_int_equal(top(e, 3, 30, 10), 3);
    assert_int_equal(top(e, 3, 90, 90), 1);
    assert_int_equal(top(e, 3, 100, 10), DOM_NODE_NONE);      /* half open */
    dom_node_id o[8];
    assert_int_equal(pick(e, 3, 30, 10, o, 8), 3);
    assert_int_equal(o[1], 2);
    assert_int_equal(o[2], 1);
    assert_int_equal(pick(e, 3, 30, 10, o, 1), 1);         /* the topmost survives a small cap */
    assert_int_equal(o[0], 3);
}

static void test_stacking(void **state) {
    (void)state;
    hs_elem e[] = { { BOX(1, -1, 0, 0, 100, 100) }, { BOX(2, 0, 0, 0, 50, 50), .positioned = 1 }, { BOX(3, 0, 0, 0, 50, 50) } };
    assert_int_equal(top(e, 3, 10, 10), 2);
    e[1].has_z = 1;
    e[1].z = -1;
    dom_node_id o[8];
    assert_int_equal(pick(e, 3, 10, 10, o, 8), 3);
    assert_int_equal(o[0], 3);                                 /* flow over negative z */
    assert_int_equal(o[1], 1);                                 /* the root is no context here: flow too */
    e[0].context = 1;
    assert_int_equal(pick(e, 3, 10, 10, o, 8), 3);
    assert_int_equal(o[1], 2);                                 /* negative z over its context's own box */
}

static void test_contexts(void **state) {
    (void)state;
    hs_elem e[] = { { BOX(1, -1, 0, 0, 100, 100) },
                    { BOX(2, 0, 0, 0, 50, 50), .positioned = 1, .has_z = 1, .z = 1 },
                    { BOX(3, 1, 0, 0, 50, 50), .positioned = 1, .has_z = 1, .z = 9 },
                    { BOX(4, 0, 0, 0, 50, 50), .positioned = 1, .has_z = 1, .z = 2 } };
    assert_int_equal(top(e, 4, 10, 10), 4);                    /* 9 stays inside its z:1 context */
    e[1].has_z = 0;
    assert_int_equal(top(e, 4, 10, 10), 3);                    /* z:auto lets it out */
}

static void test_pointer_visibility_clip(void **state) {
    (void)state;
    hs_elem e[] = { { BOX(1, -1, 0, 0, 100, 100) },
                    { BOX(2, 0, 0, 0, 40, 40), .pointer = -1, .clips = 1 },
                    { BOX(3, 1, 0, 0, 80, 80) } };
    assert_int_equal(top(e, 3, 10, 10), 1);                    /* inherited none */
    e[2].pointer = 1;
    assert_int_equal(top(e, 3, 10, 10), 3);
    assert_int_equal(top(e, 3, 60, 60), 1);                    /* clipped */
    e[2].fixed = 1;
    assert_int_equal(top(e, 3, 60, 60), 3);
    e[1].visible = -1;
    assert_int_equal(top(e, 3, 10, 10), 1);
    e[2].visible = 1;
    assert_int_equal(top(e, 3, 10, 10), 3);
}

static void test_bad_input(void **state) {
    (void)state;
    dom_node_id o[2];
    hs_elem e[] = { { BOX(1, 0, 0, 0, 9, 9) } };               /* its own parent */
    assert_int_equal(pick(e, 1, 1, 1, o, 2), 0);
    e[0].parent = -1;
    assert_int_equal(pick(e, 1, 1, 1, o, 2), 1);
    assert_int_equal(pick(e, 1, 0.0 / 0.0, 1, o, 2), 0);
    assert_int_equal(pick(NULL, 1, 1, 1, o, 2), 0);
    assert_int_equal(pick(e, 1, 1, 1, o, 0), 0);
}

static void test_rounded_corners(void **state) {
    (void)state;
    const double none[4] = { 0 }, disc[4] = { 70, 70, 70, 70 }, one[4] = { 0, 0, 40, 0 }, huge[4] = { 900, 900, 900, 900 };
    assert_true(hs_holds(140, 140, NULL, 0, 0));
    assert_true(hs_holds(140, 140, none, 139.9, 139.9));
    assert_false(hs_holds(140, 140, none, 140, 10));
    assert_false(hs_holds(140, 140, disc, 10, 10));
    assert_true(hs_holds(140, 140, disc, 70, 2));
    assert_true(hs_holds(140, 140, one, 1, 1));
    assert_false(hs_holds(140, 140, one, 138, 138));
    assert_false(hs_holds(140, 140, huge, 10, 10));            /* radii shrink to the box: a disc again */
    assert_true(hs_holds(140, 140, huge, 25, 25));
    hs_elem e[] = { { BOX(1, -1, 0, 0, 200, 200) }, { BOX(2, 0, 20, 20, 140, 140), .radius = { 70, 70, 70, 70 }, .clips = 1 },
                    { BOX(3, 1, 20, 20, 140, 140) } };
    assert_int_equal(top(e, 3, 25, 25), 1);                    /* the round box cuts its content too */
    assert_int_equal(top(e, 3, 90, 90), 3);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_flow_order), cmocka_unit_test(test_rounded_corners), cmocka_unit_test(test_stacking), cmocka_unit_test(test_contexts),
        cmocka_unit_test(test_pointer_visibility_clip), cmocka_unit_test(test_bad_input),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
