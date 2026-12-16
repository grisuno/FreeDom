/* test_input_queue -- spec/input_queue.md */
#define _GNU_SOURCE
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "input_queue.h"

static int push(iq_queue *q, iq_kind k, int node, const char *type, int x, const char *value) {
    iq_item it;
    iq_item_init(&it, k, node);
    strcpy(it.type, type);
    it.x = x;
    if (value != NULL) { it.value = strdup(value); it.value_len = strlen(value); }
    return iq_push(q, &it);
}

static void expect(iq_queue *q, int node, const char *type, int x) {
    iq_item it;
    assert_int_equal(iq_pop(q, &it), 1);
    assert_int_equal(it.node, node);
    assert_string_equal(it.type, type);
    assert_int_equal(it.x, x);
    iq_item_free(&it);
}

static void test_order_is_kept(void **state) {
    (void)state;
    iq_queue q = { 0 };
    for (int i = 0; i < 1000; ++i) {          /* wraps the ring many times */
        assert_int_equal(push(&q, IQ_MOUSE, i, "mousedown", i, NULL), 0);
        assert_int_equal(push(&q, IQ_MOUSE, i, "mouseup", i, NULL), 0);
        expect(&q, i, "mousedown", i);
        expect(&q, i, "mouseup", i);
    }
    assert_int_equal(q.n, 0);
    iq_clear(&q);
}

static void test_motion_is_merged_and_the_last_wins(void **state) {
    (void)state;
    iq_queue q = { 0 };
    for (int i = 0; i < 50; ++i) {
        push(&q, IQ_MOUSE, 7, "wheel", i, NULL);
        push(&q, IQ_EVENT, 7, "scroll", i, NULL);
    }
    assert_int_equal(q.n, 2);
    expect(&q, 7, "wheel", 49);
    expect(&q, 7, "scroll", 49);
    iq_clear(&q);
}

/* Motion never moves across a press: the page sees the drag in the order it happened. */
static void test_motion_is_not_merged_across_a_press(void **state) {
    (void)state;
    iq_queue q = { 0 };
    push(&q, IQ_MOUSE, 7, "mousemove", 1, NULL);
    push(&q, IQ_MOUSE, 7, "mousedown", 2, NULL);
    push(&q, IQ_MOUSE, 7, "mousemove", 3, NULL);
    expect(&q, 7, "mousemove", 1);
    expect(&q, 7, "mousedown", 2);
    expect(&q, 7, "mousemove", 3);
    iq_clear(&q);
}

static void test_a_pass_over_a_node_cancels_out(void **state) {
    (void)state;
    iq_queue q = { 0 };
    push(&q, IQ_MOUSE, 1, "mouseout", 0, NULL);
    push(&q, IQ_MOUSE, 2, "mouseover", 0, NULL);
    push(&q, IQ_MOUSE, 2, "mouseout", 0, NULL);
    push(&q, IQ_MOUSE, 3, "mouseover", 0, NULL);
    assert_int_equal(q.n, 2);
    expect(&q, 1, "mouseout", 0);
    expect(&q, 3, "mouseover", 0);
    iq_clear(&q);
}

static void test_keys_and_text_are_never_merged(void **state) {
    (void)state;
    iq_queue q = { 0 };
    push(&q, IQ_EVENT, 4, "input", 0, "a");
    push(&q, IQ_EVENT, 4, "input", 0, "ab");
    assert_int_equal(q.n, 2);
    assert_int_equal(iq_has_text(&q, 4), 1);
    assert_int_equal(iq_has_text(&q, 5), 0);
    expect(&q, 4, "input", 0);
    expect(&q, 4, "input", 0);
    assert_int_equal(iq_has_text(&q, 4), 0);
    assert_int_equal(q.bytes, 0);
    iq_clear(&q);
}

static void test_full_refuses(void **state) {
    (void)state;
    iq_queue q = { 0 };
    for (unsigned i = 0; i < IQ_MAX; ++i) assert_int_equal(push(&q, IQ_CLICK, (int)i, "", 0, NULL), 0);
    assert_int_equal(push(&q, IQ_CLICK, 1, "", 0, "x"), -1);
    iq_clear(&q);
    iq_item big;
    iq_item_init(&big, IQ_MESSAGE, 0);
    big.value = strdup("x");
    big.value_len = IQ_MAX_BYTES + 1;       /* only the claim is checked */
    assert_int_equal(iq_push(&q, &big), -1);
    assert_null(big.value);
    iq_clear(&q);
    assert_int_equal(iq_push(NULL, &big), -1);
}

/* The window may act on a key before the page answers: once per key, oldest first. */
static void test_key_action_is_taken_once(void **state) {
    (void)state;
    iq_queue q = { 0 };
    for (unsigned k = 1; k <= 3; ++k) {
        iq_item it;
        iq_item_init(&it, IQ_EVENT, -1);
        it.sym = (k == 2) ? 0 : k;
        iq_push(&q, &it);
    }
    assert_int_equal(iq_take_key(&q), 1);
    assert_int_equal(iq_take_key(&q), 3);
    assert_int_equal(iq_take_key(&q), 0);
    assert_int_equal(q.n, 3);                    /* the page still gets them */
    iq_clear(&q);
}

/* A press holds the click (UI Events 3.5): the page sees pointerup/mouseup before click, as in
 * Firefox; what is not a click keeps its place. */
static void test_press_holds_the_click_until_release(void **state) {
    (void)state;
    iq_queue q = { 0 };
    push(&q, IQ_MOUSE, 1, IQ_T_DOWN, 5, NULL);
    iq_hold(&q);
    push(&q, IQ_EVENT, 1, "focus", 0, NULL);
    push(&q, IQ_CLICK, 1, "", 5, NULL);
    expect(&q, 1, IQ_T_DOWN, 5);
    expect(&q, 1, "focus", 0);
    iq_item it;
    assert_int_equal(iq_pop(&q, &it), 0);       /* the click waits for the release */
    iq_item up;
    iq_item_init(&up, IQ_MOUSE, 1);
    strcpy(up.type, IQ_T_UP);
    up.x = 6;
    assert_int_equal(iq_release(&q, &up), 0);
    expect(&q, 1, IQ_T_UP, 6);
    assert_int_equal(iq_pop(&q, &it), 1);
    assert_int_equal(it.kind, IQ_CLICK);
    iq_item_free(&it);
    assert_int_equal(q.n, 0);
    /* No hold: a release only queues itself; a lost release still frees the click. */
    iq_hold(&q);
    push(&q, IQ_CLICK, 2, "", 0, NULL);
    assert_int_equal(iq_release(&q, NULL), 0);
    assert_int_equal(iq_pop(&q, &it), 1);
    assert_int_equal(it.node, 2);
    iq_item_free(&it);
    iq_hold(&q);
    push(&q, IQ_CLICK, 3, "", 0, NULL);
    iq_clear(&q);                                /* frees the held click (ASan) */
}

/* The motion pair merges like a single motion; a pass over a node with the pointer pairs
 * cancels out. */
static void test_pointer_pairs_merge(void **state) {
    (void)state;
    iq_queue q = { 0 };
    push(&q, IQ_MOUSE, 1, IQ_T_MOVE, 1, NULL);
    push(&q, IQ_MOUSE, 1, IQ_T_MOVE, 2, NULL);
    push(&q, IQ_MOUSE, 4, IQ_T_OVER, 0, NULL);
    push(&q, IQ_MOUSE, 4, IQ_T_OUT, 0, NULL);
    assert_int_equal(q.n, 1);
    expect(&q, 1, IQ_T_MOVE, 2);
    iq_clear(&q);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_order_is_kept),
        cmocka_unit_test(test_motion_is_merged_and_the_last_wins),
        cmocka_unit_test(test_motion_is_not_merged_across_a_press),
        cmocka_unit_test(test_a_pass_over_a_node_cancels_out),
        cmocka_unit_test(test_keys_and_text_are_never_merged),
        cmocka_unit_test(test_full_refuses),
        cmocka_unit_test(test_key_action_is_taken_once),
        cmocka_unit_test(test_press_holds_the_click_until_release),
        cmocka_unit_test(test_pointer_pairs_merge),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
