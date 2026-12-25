/*
 * TDD suite for js_geom (spec/js_geom.md): the pure geometry table a trusted
 * page's JS measures elements with.
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "js_geom.h"

static void test_empty_table(void **state) {
    (void)state;
    jg_table t;
    jg_init(&t);
    assert_int_equal(t.n, 0);
    assert_int_equal(jg_finish(&t), 0);
    assert_null(jg_find(&t, 3));
    jg_free(&t);
    jg_free(&t);            /* idempotent */
    jg_free(NULL);
}

static void test_add_and_find(void **state) {
    (void)state;
    jg_table t;
    jg_init(&t);
    assert_int_equal(jg_add(&t, 7, 10.4, 20.6, 100.0, 50.0), 0);
    assert_int_equal(jg_add(&t, 2, 0, 0, 5, 5), 0);
    assert_int_equal(jg_finish(&t), 0);
    const jg_rect *r = jg_find(&t, 7);
    assert_non_null(r);
    assert_int_equal(r->x, 10);
    assert_int_equal(r->y, 21);
    assert_int_equal(r->w, 100);
    assert_int_equal(r->h, 50);
    assert_non_null(jg_find(&t, 2));
    assert_null(jg_find(&t, 3));
    jg_free(&t);
}

/* Several fragments of one element merge into their bounding box. */
static void test_same_node_unions(void **state) {
    (void)state;
    jg_table t;
    jg_init(&t);
    jg_add(&t, 4, 10, 10, 20, 10);     /* 10..30 x 10..20 */
    jg_add(&t, 4, 0, 40, 50, 10);      /*  0..50 x 40..50 */
    assert_int_equal(jg_finish(&t), 0);
    assert_int_equal(t.n, 1);
    const jg_rect *r = jg_find(&t, 4);
    assert_non_null(r);
    assert_int_equal(r->x, 0);
    assert_int_equal(r->y, 10);
    assert_int_equal(r->w, 50);
    assert_int_equal(r->h, 40);
    jg_free(&t);
}

static void test_add_rejects_and_clamps(void **state) {
    (void)state;
    jg_table t;
    jg_init(&t);
    assert_int_equal(jg_add(&t, DOM_NODE_NONE, 1, 1, 1, 1), 0);
    assert_int_equal(jg_add(&t, 1, NAN, 1, 1, 1), 0);
    assert_int_equal(jg_add(&t, 1, 1, INFINITY, 1, 1), 0);
    assert_int_equal(t.n, 0);
    assert_int_equal(jg_add(&t, 1, -1e12, 1e12, -5, 1e12), 0);
    jg_finish(&t);
    const jg_rect *r = jg_find(&t, 1);
    assert_non_null(r);
    assert_int_equal(r->x, -JG_COORD_MAX);
    assert_int_equal(r->y, JG_COORD_MAX);
    assert_int_equal(r->w, 0);
    assert_int_equal(r->h, JG_COORD_MAX);
    assert_int_equal(jg_add(NULL, 1, 0, 0, 0, 0), -1);
    jg_free(&t);
}

static void test_capacity_bound(void **state) {
    (void)state;
    jg_table t;
    jg_init(&t);
    for (uint32_t i = 0; i < JG_MAX_RECTS; ++i)
        assert_int_equal(jg_add(&t, (dom_node_id)i, 0, 0, 1, 1), 0);
    assert_int_equal(jg_add(&t, 999999, 0, 0, 1, 1), -1);
    assert_int_equal(t.n, JG_MAX_RECTS);
    jg_free(&t);
}

/* Parent chain: 3 -> 2 -> 1 -> NONE, and 4 -> 2. */
static dom_node_id chain_parent(void *ctx, dom_node_id n) {
    (void)ctx;
    switch (n) {
        case 3: return 2;
        case 4: return 2;
        case 2: return 1;
        default: return DOM_NODE_NONE;
    }
}

/* A boxless wrapper measures the union of its descendants. */
static void test_aggregate_unions_into_ancestors(void **state) {
    (void)state;
    jg_table t;
    jg_init(&t);
    jg_add(&t, 3, 10, 100, 200, 20);
    jg_add(&t, 4, 30, 130, 100, 20);
    jg_add(&t, 1, 0, 0, 1000, 10);
    assert_int_equal(jg_aggregate(&t, chain_parent, NULL), 0);
    const jg_rect *w = jg_find(&t, 2);
    assert_non_null(w);
    assert_int_equal(w->x, 10);
    assert_int_equal(w->y, 100);
    assert_int_equal(w->w, 200);
    assert_int_equal(w->h, 50);
    const jg_rect *root = jg_find(&t, 1);
    assert_non_null(root);
    assert_int_equal(root->y, 0);
    assert_int_equal(root->h, 150);
    assert_int_equal(root->w, 1000);
    /* descendants unchanged */
    assert_int_equal(jg_find(&t, 3)->h, 20);
    jg_free(&t);
}

/* 1 > 2 > {3, 4}: an element with a box measures that box whatever overflows it, an absolute
 * descendant never grows a boxless wrapper, and both still count for the scroll extent. A player
 * that sized its <video> from its own rect grew for ever. */
static void test_own_box_wins_over_descendants(void **state) {
    (void)state;
    jg_table t;
    jg_init(&t);
    jg_add_box(&t, 1, 0, 0, 640, 360, 0);
    jg_add(&t, 1, 5, 5, 900, 20);                   /* its own overflowing text */
    jg_add_box(&t, 3, 0, 700, 640, 360, 1);         /* absolute, far below */
    jg_add_box(&t, 4, 10, 10, 100, 30, 0);
    assert_int_equal(jg_aggregate(&t, chain_parent, NULL), 0);
    const jg_rect *r = jg_find(&t, 1);
    assert_int_equal(r->w, 640);
    assert_int_equal(r->h, 360);
    assert_int_equal(r->ew, 905);
    assert_int_equal(r->eh, 1060);
    r = jg_find(&t, 2);                             /* boxless: only its in-flow child */
    assert_int_equal(r->x, 10);
    assert_int_equal(r->h, 30);
    assert_int_equal(r->eh, 1050);
    jg_free(&t);

    jg_add_box(&t, 3, 20, 40, 64, 36, 1);           /* nothing in flow below 2 and 1 */
    assert_int_equal(jg_aggregate(&t, chain_parent, NULL), 0);
    assert_int_equal(jg_find(&t, 2)->h, 0);
    assert_int_equal(jg_find(&t, 2)->w, 64);
    assert_int_equal(jg_find(&t, 1)->h, 0);
    jg_free(&t);
}

static dom_node_id cyclic_parent(void *ctx, dom_node_id n) {
    (void)ctx;
    return (n == 5) ? 6 : 5;
}

static void test_aggregate_cycle_terminates(void **state) {
    (void)state;
    jg_table t;
    jg_init(&t);
    jg_add(&t, 5, 0, 0, 10, 10);
    assert_int_equal(jg_aggregate(&t, cyclic_parent, NULL), 0);
    assert_non_null(jg_find(&t, 6));
    assert_int_equal(jg_aggregate(NULL, cyclic_parent, NULL), -1);
    assert_int_equal(jg_aggregate(&t, NULL, NULL), -1);
    jg_free(&t);
}

static void test_wire_roundtrip(void **state) {
    (void)state;
    jg_table t, u;
    jg_init(&t);
    jg_init(&u);
    t.scroll_x = 0; t.scroll_y = 40; t.view_w = 1000; t.view_h = 700;
    t.doc_w = 1000; t.doc_h = 3000;
    jg_add(&t, 9, 1, 2, 3, 4);
    jg_add(&t, 1, -5, 6, 7, 8);
    jg_finish(&t);
    size_t n = jg_wire_len(&t);
    assert_int_equal(n, JG_HEADER_N + 1 + 2 * JG_RECT_N);
    int32_t *buf = (int32_t *)calloc(n, sizeof *buf);
    assert_non_null(buf);
    assert_int_equal(jg_encode(&t, buf, n - 1), -1);
    assert_int_equal(jg_encode(&t, buf, n), 0);
    assert_int_equal(jg_decode(buf, n, &u), 0);
    assert_int_equal(u.n, 2);
    assert_int_equal(u.scroll_y, 40);
    assert_int_equal(u.view_h, 700);
    assert_int_equal(u.doc_h, 3000);
    assert_int_equal(jg_find(&u, 1)->x, -5);
    assert_int_equal(jg_hash(&t), jg_hash(&u));
    u.r[0].h += 1;
    assert_true(jg_hash(&t) != jg_hash(&u));
    free(buf);
    jg_free(&t);
    jg_free(&u);
}

static void test_decode_fails_closed(void **state) {
    (void)state;
    jg_table u;
    jg_init(&u);
    int32_t hdr[JG_HEADER_N + 1 + JG_RECT_N] = {0, 0, 1000, 700, 1000, 3000, 1, 4, 0, 0, 5, 5};
    /* too short */
    assert_int_equal(jg_decode(hdr, JG_HEADER_N, &u), -1);
    /* count does not match the length */
    hdr[JG_HEADER_N] = 2;
    assert_int_equal(jg_decode(hdr, sizeof hdr / sizeof hdr[0], &u), -1);
    /* giant count */
    hdr[JG_HEADER_N] = (int32_t)(JG_MAX_RECTS + 1);
    assert_int_equal(jg_decode(hdr, sizeof hdr / sizeof hdr[0], &u), -1);
    /* negative count */
    hdr[JG_HEADER_N] = -1;
    assert_int_equal(jg_decode(hdr, sizeof hdr / sizeof hdr[0], &u), -1);
    /* negative size */
    hdr[JG_HEADER_N] = 1;
    hdr[JG_HEADER_N + 4] = -3;
    assert_int_equal(jg_decode(hdr, sizeof hdr / sizeof hdr[0], &u), -1);
    /* out-of-range viewport */
    hdr[JG_HEADER_N + 4] = 5;
    hdr[2] = -1;
    assert_int_equal(jg_decode(hdr, sizeof hdr / sizeof hdr[0], &u), -1);
    assert_int_equal(u.n, 0);
    /* valid */
    hdr[2] = 1000;
    assert_int_equal(jg_decode(hdr, sizeof hdr / sizeof hdr[0], &u), 0);
    assert_int_equal(u.n, 1);
    assert_int_equal(jg_decode(NULL, 7, &u), -1);
    assert_int_equal(u.n, 0);
    jg_free(&u);
}

static dom_node_id table_parent(void *ctx, dom_node_id n) {
    return n < 8u ? ((const dom_node_id *)ctx)[n] : DOM_NODE_NONE;
}

/* What overflows a scroll container is its own (scrollHeight), not its ancestors'; the offset
 * travels. */
static void test_scroll_container(void **state) {
    (void)state;
    jg_table t, u;
    jg_init(&t);
    jg_init(&u);
    size_t i = t.n;
    assert_int_equal(jg_add_box(&t, 5, 10, 10, 100, 80, 0), 0);
    jg_scroller(&t, i, 30.0, 120.0);
    jg_scroller(&t, 99, 30.0, 120.0);                         /* no such rect */
    assert_int_equal(jg_add_box(&t, 6, 10, 10, 100, 200, 0), 0);
    assert_int_equal(jg_add_box(&t, 1, 0, 0, 300, 100, 0), 0);
    int32_t wire[64];
    assert_int_equal(jg_encode(&t, wire, 64), 0);
    size_t n = jg_wire_len(&t);
    assert_int_equal(jg_decode(wire, n, &u), 0);
    jg_free(&t);
    dom_node_id up[8] = { DOM_NODE_NONE, DOM_NODE_NONE, DOM_NODE_NONE, DOM_NODE_NONE,
                          DOM_NODE_NONE, 1, 5, DOM_NODE_NONE };
    assert_int_equal(jg_aggregate(&u, table_parent, up), 0);
    const jg_rect *c = jg_find(&u, 5), *p = jg_find(&u, 1);
    assert_int_equal(c->scroll_top, 30);
    assert_int_equal(c->scroll_max, 120);
    assert_int_equal(c->eh, 200);
    assert_int_equal(p->eh, 100);
    jg_free(&u);
    size_t top = JG_HEADER_N + 1u + 6u;
    wire[top] = 121;                                          /* past its end */
    assert_int_equal(jg_decode(wire, n, &u), -1);
    wire[top] = -1;
    assert_int_equal(jg_decode(wire, n, &u), -1);
}

static void test_moved_box(void **state) {
    (void)state;
    /* 5 inside 2 inside 1; 2 is turned a quarter about (100, 100) and 5 with it. 1 has no box. */
    static const double M[6] = { 0, 1, -1, 0, 200, 0 }, STILL[6] = { 1, 0, 0, 1, 0, 0 };
    static const dom_node_id up[] = { DOM_NODE_NONE, DOM_NODE_NONE, 1, 1, 1, 2 };
    jg_table t, u;
    jg_init(&t);
    jg_init(&u);
    assert_int_equal(jg_add_box(&t, 2, 100, 100, 40, 20, 0), 0);
    assert_int_equal(jg_add(&t, 5, 100, 100, 10, 10), 0);
    jg_move(&t, 0, M, STILL);
    jg_move(&t, 1, M, M);
    jg_move(&t, 9, M, M);
    size_t n = jg_wire_len(&t);
    assert_int_equal(n, JG_HEADER_N + 1 + 2 * (JG_RECT_N + JG_MOVED_N));
    int32_t wire[64];
    assert_int_equal(jg_encode(&t, wire, 64), 0);
    assert_int_equal(jg_decode(wire, n, &u), 0);
    assert_true(jg_hash(&t) == jg_hash(&u));
    assert_int_equal(jg_aggregate(&u, table_parent, (void *)(uintptr_t)up), 0);
    const jg_rect *b = jg_find(&u, 2), *root = jg_find(&u, 1);
    assert_int_equal(b->x, 80); assert_int_equal(b->y, 100); assert_int_equal(b->w, 20); assert_int_equal(b->h, 40);
    assert_int_equal(b->lw, 40);
    double x, y;
    assert_true(jg_local(b, 90, 130, &x, &y));
    assert_true(x > 29.9 && x < 30.1 && y > 9.9 && y < 10.1);
    /* the flow never heard of it: the parent is where the box was laid out */
    assert_int_equal(root->x, 100); assert_int_equal(root->y, 100); assert_int_equal(root->w, 40); assert_int_equal(root->h, 20);
    assert_int_equal(jg_decode(wire, n - 1, &u), -1);
    jg_free(&t);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_empty_table),
        cmocka_unit_test(test_add_and_find),
        cmocka_unit_test(test_same_node_unions),
        cmocka_unit_test(test_add_rejects_and_clamps),
        cmocka_unit_test(test_capacity_bound),
        cmocka_unit_test(test_aggregate_unions_into_ancestors),
        cmocka_unit_test(test_own_box_wins_over_descendants),
        cmocka_unit_test(test_aggregate_cycle_terminates),
        cmocka_unit_test(test_wire_roundtrip),
        cmocka_unit_test(test_decode_fails_closed),
        cmocka_unit_test(test_scroll_container), cmocka_unit_test(test_moved_box),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
