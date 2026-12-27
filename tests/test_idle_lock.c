/* idle_lock: when an unused window locks itself (spec/profile.md 7). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <cmocka.h>
#include "idle_lock.h"

static void test_minutes(void **st) {
    (void)st;
    static const int OK[] = { 0, 1, 5, 15, 60 };
    for (size_t i = 0; i < sizeof OK / sizeof OK[0]; ++i) assert_int_equal(ilk_minutes(OK[i]), OK[i]);
    static const long BAD[] = { -1, 2, 14, 61, 4294967296L, -9223372036854775807L };
    for (size_t i = 0; i < sizeof BAD / sizeof BAD[0]; ++i) assert_int_equal(ilk_minutes(BAD[i]), ILK_DEFAULT_MIN);
}

static void test_wait(void **st) {
    (void)st;
    assert_int_equal(ilk_wait_ms(1000, 1000, 1), 60000);
    assert_int_equal(ilk_wait_ms(60999, 1000, 1), 1);
    assert_int_equal(ilk_wait_ms(61000, 1000, 1), 0);
    assert_int_equal(ilk_wait_ms(UINT64_MAX, 0, 60), 0);      /* a laptop that slept for long */
    assert_int_equal(ilk_wait_ms(1000, 5000, 5), 300000);     /* never locks because a clock went back */
    assert_int_equal(ilk_wait_ms(UINT64_MAX, 0, 0), -1);
    assert_int_equal(ilk_wait_ms(900000, 0, -7), 0);          /* a value nobody offered is the default */
}

int main(void) {
    const struct CMUnitTest t[] = { cmocka_unit_test(test_minutes), cmocka_unit_test(test_wait) };
    return cmocka_run_group_tests(t, NULL, NULL);
}
