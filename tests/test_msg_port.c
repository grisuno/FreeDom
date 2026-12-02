/* test_msg_port -- CMocka suite for the pure cross-window MessagePort registry (spec/msg_port.md). */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <cmocka.h>

#include "msg_port.h"

static void test_transfer_then_route_both_ways(void **state) {
    (void)state;
    mp_table t;
    mp_init(&t);
    /* frame 7 keeps port1 (side 1) and sends port2 (side 0) to its parent 3 */
    assert_int_equal(mp_transfer(&t, 7, 3, 42, 0), 0);
    uint32_t d = 0;
    assert_int_equal(mp_route(&t, 3, 42, 0, &d), 0);
    assert_int_equal(d, 7);
    assert_int_equal(mp_route(&t, 7, 42, 1, &d), 0);
    assert_int_equal(d, 3);
    /* nobody else may use either end */
    assert_int_equal(mp_route(&t, 9, 42, 0, &d), -1);
    assert_int_equal(mp_route(&t, 3, 42, 1, &d), -1);
    assert_int_equal(mp_route(&t, 3, 43, 0, &d), -1);
}

static void test_retransfer_only_by_holder(void **state) {
    (void)state;
    mp_table t;
    mp_init(&t);
    assert_int_equal(mp_transfer(&t, 7, 3, 42, 0), 0);
    assert_int_equal(mp_transfer(&t, 9, 5, 42, 0), -1);   /* 9 does not hold it: no theft */
    assert_int_equal(mp_transfer(&t, 3, 5, 42, 0), 0);    /* the holder passes it on */
    uint32_t d = 0;
    assert_int_equal(mp_route(&t, 7, 42, 1, &d), 0);
    assert_int_equal(d, 5);
    /* both ends in one message: the second end moves too */
    assert_int_equal(mp_transfer(&t, 7, 5, 42, 1), 0);
    assert_int_equal(mp_route(&t, 5, 42, 1, &d), 0);
    assert_int_equal(d, 5);
}

static void test_rejects(void **state) {
    (void)state;
    mp_table t;
    mp_init(&t);
    assert_int_equal(mp_transfer(&t, 1, 2, 0, 0), -1);
    assert_int_equal(mp_transfer(&t, 1, 2, MP_GID_MAX + 1, 0), -1);
    assert_int_equal(mp_transfer(&t, 1, 2, 5, 2), -1);
    assert_int_equal(mp_transfer(&t, 1, 1, 5, 0), -1);
    assert_int_equal(mp_transfer(&t, 0, 2, 5, 0), -1);
    assert_int_equal(mp_transfer(&t, 1, 0, 5, 0), -1);
    for (uint64_t g = 1; g <= MP_MAX_CHANNELS; ++g) assert_int_equal(mp_transfer(&t, 1, 2, g, 0), 0);
    assert_int_equal(mp_transfer(&t, 1, 2, 100000, 0), -1);   /* full */
}

static void test_close_and_gone(void **state) {
    (void)state;
    mp_table t;
    mp_init(&t);
    assert_int_equal(mp_transfer(&t, 7, 3, 42, 0), 0);
    assert_int_equal(mp_transfer(&t, 7, 3, 43, 0), 0);
    mp_close(&t, 9, 42, 0);                    /* not the holder: nothing */
    uint32_t d;
    assert_int_equal(mp_route(&t, 3, 42, 0, &d), 0);
    mp_close(&t, 3, 42, 0);
    assert_int_equal(mp_route(&t, 7, 42, 1, &d), -1);
    mp_gone(&t, 7);
    assert_int_equal(mp_route(&t, 3, 43, 0, &d), -1);
    assert_int_equal(mp_transfer(&t, 7, 3, 42, 0), 0);   /* slots reusable */
}

static void test_parse(void **state) {
    (void)state;
    mp_ref r[MP_MAX_PER_MSG];
    assert_int_equal(mp_parse("", 0, r, MP_MAX_PER_MSG), 0);
    assert_int_equal(mp_parse("42:0,9007199254740991:1", 23, r, MP_MAX_PER_MSG), 2);
    assert_true(r[0].gid == 42 && r[0].side == 0);
    assert_true(r[1].gid == MP_GID_MAX && r[1].side == 1);
    assert_int_equal(mp_parse("9007199254740992:1", 18, r, MP_MAX_PER_MSG), -1);
    assert_int_equal(mp_parse("0:1", 3, r, MP_MAX_PER_MSG), -1);
    assert_int_equal(mp_parse("4:2", 3, r, MP_MAX_PER_MSG), -1);
    assert_int_equal(mp_parse("4:1,", 4, r, MP_MAX_PER_MSG), -1);
    assert_int_equal(mp_parse("4:", 2, r, MP_MAX_PER_MSG), -1);
    assert_int_equal(mp_parse(":1", 2, r, MP_MAX_PER_MSG), -1);
    assert_int_equal(mp_parse("4 :1", 4, r, MP_MAX_PER_MSG), -1);
    assert_int_equal(mp_parse("99999999999999999999999:1", 25, r, MP_MAX_PER_MSG), -1);
    assert_int_equal(mp_parse("1:0,2:0,3:0", 11, r, 2), -1);
    assert_int_equal(mp_parse(NULL, 0, r, 2), 0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_transfer_then_route_both_ways),
        cmocka_unit_test(test_retransfer_only_by_holder),
        cmocka_unit_test(test_rejects),
        cmocka_unit_test(test_close_and_gone),
        cmocka_unit_test(test_parse),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
