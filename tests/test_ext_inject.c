#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "ext_inject.h"

static const uint32_t U[3] = { 7, 21, 22 }, F[3] = { 0, 21, 22 };

static int ans(xj_table *t, uint64_t id, uint32_t uid, uint16_t ext, const char *b, xj_done *o) {
    return xj_answer(t, id, uid, ext, b, strlen(b), o);
}

static void test_gathers_in_order(void **state) {
    (void)state;
    xj_table *t = xj_new();
    xj_done d;
    uint64_t id = xj_open(t, 5, 2, 41, U, F, 3);
    assert_true(id > 0);
    assert_int_equal(ans(t, id, 22, 2, "1{\"a\":[1]}", &d), 0);
    assert_int_equal(ans(t, id, 22, 2, "1null", &d), -1);   /* answered once */
    assert_int_equal(ans(t, id, 9, 2, "1null", &d), -1);    /* not a target */
    assert_int_equal(ans(t, id, 7, 3, "1null", &d), -1);    /* another extension */
    assert_int_equal(ans(t, id + 1, 7, 2, "1null", &d), -1);
    assert_int_equal(ans(t, id, 21, 2, "0\"boom\"", &d), 0);
    assert_int_equal(ans(t, id, 7, 2, "1\"T\"", &d), 1);
    assert_string_equal(d.data, "b\t41\t[{\"frameId\":0,\"result\":\"T\"},{\"frameId\":21,\"error\":\"boom\"},{\"frameId\":22,\"result\":{\"a\":[1]}}]");
    assert_int_equal(d.len, strlen(d.data));
    assert_int_equal(d.caller, 5);
    assert_int_equal(d.ext, 2);
    assert_int_equal(xj_live(t), 0);
    xj_done_free(&d);
    xj_free(t);
}

/* A hostile window cannot splice text into the answer. */
static void test_invalid_json_is_an_error(void **state) {
    (void)state;
    static const char *const bad[] = { "1null},{\"frameId\":9", "1", "1[1", "0{}", "0" };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; ++i) {
        xj_table *t = xj_new();
        xj_done d;
        uint64_t id = xj_open(t, XJ_BG, 0, 1, U, F, 1);
        int r = ans(t, id, 7, 0, bad[i], &d);
        if (strlen(bad[i]) < 2) assert_int_equal(r, -1);
        else {
            assert_int_equal(r, 1);
            assert_string_equal(d.data, "b\t1\t[{\"frameId\":0,\"error\":\"the result is not serializable or too large\"}]");
            xj_done_free(&d);
        }
        xj_free(t);
    }
}

static void test_gone(void **state) {
    (void)state;
    xj_table *t = xj_new();
    xj_done d[XJ_MAX_OPEN], o;
    uint64_t a = xj_open(t, 5, 1, 1, U, F, 2), b = xj_open(t, XJ_BG, 1, 2, U, F, 1), c = xj_open(t, 7, 1, 3, &U[1], &F[1], 1);
    assert_true(a && b && c);
    assert_int_equal(ans(t, a, 21, 1, "15", &o), 0);
    assert_int_equal(xj_gone(t, 7, 0, d, XJ_MAX_OPEN), 2);   /* c was asked by 7: forgotten */
    assert_string_equal(d[0].data, "b\t1\t[{\"frameId\":21,\"result\":5}]");
    assert_string_equal(d[1].data, "B\t2\t\"The tab was closed.\"");
    assert_int_equal(d[1].caller, XJ_BG);
    assert_int_equal(xj_live(t), 0);
    xj_done_free(&d[0]);
    xj_done_free(&d[1]);
    a = xj_open(t, 5, 1, 1, U, F, 1);
    b = xj_open(t, 5, 1, 2, U, F, 1);
    assert_int_equal(xj_gone(t, 7, b, d, XJ_MAX_OPEN), 1);   /* only that injection */
    xj_done_free(&d[0]);
    assert_int_equal(xj_live(t), 1);
    (void)xj_open(t, XJ_BG, 1, 9, U, F, 1);
    xj_bg_gone(t, 2);
    assert_int_equal(xj_live(t), 2);
    xj_bg_gone(t, 1);
    assert_int_equal(xj_live(t), 1);
    xj_free(t);
}

static void test_bounds_and_parse(void **state) {
    (void)state;
    xj_table *t = xj_new();
    uint32_t zero = 0;
    assert_int_equal(xj_open(t, 1, 0, 1, &zero, F, 1), 0);
    assert_int_equal(xj_open(t, 1, 0, 1, U, F, 0), 0);
    assert_int_equal(xj_open(t, 1, 0, 1, U, F, XJ_MAX_TARGETS + 1), 0);
    for (size_t i = 0; i < XJ_MAX_OPEN; ++i) assert_true(xj_open(t, 1, 0, 1, U, F, 1) > 0);
    assert_int_equal(xj_open(t, 1, 0, 1, U, F, 1), 0);
    xj_free(t);
    uint64_t id;
    const char *b;
    size_t bl;
    assert_int_equal(xj_parse("I\t12\t1null", 10, &id, &b, &bl), 1);
    assert_true(id == 12 && bl == 5 && b[0] == '1');
    static const char *const no[] = { "I\t0\t1null", "I\t012\t1null", "I\t\t1null", "I\t12\t2null", "I\t12\t1", "i\t12\t1null", "I\t99999999999999999999\t1null" };
    for (size_t i = 0; i < sizeof no / sizeof no[0]; ++i) assert_int_equal(xj_parse(no[i], strlen(no[i]), &id, &b, &bl), 0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_gathers_in_order), cmocka_unit_test(test_invalid_json_is_an_error),
        cmocka_unit_test(test_gone), cmocka_unit_test(test_bounds_and_parse),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
