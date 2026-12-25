#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "dbg_core.h"

#define S(x) (x), strlen(x)

static void test_list_and_text(void **state) {
    (void)state;
    dbg_breaks b = { 0 }, c = { 0 };
    char out[512];
    assert_int_equal(dbg_breaks_toggle(&b, S("https://a/x.js"), 3), 1);
    assert_int_equal(dbg_breaks_toggle(&b, S("https://a/x.js"), 9), 1);
    assert_int_equal(dbg_breaks_toggle(&b, S("b.js"), 1), 1);
    assert_int_equal(dbg_breaks_has(&b, S("https://a/x.js"), 9), 1);
    assert_int_equal(dbg_breaks_has(&b, S("https://a/x.j"), 9), 0);
    size_t n = dbg_breaks_write(&b, out, sizeof out);
    assert_string_equal(out, "3\thttps://a/x.js\n9\thttps://a/x.js\n1\tb.js\n");
    assert_int_equal(n, strlen(out));
    assert_true(dbg_breaks_write(&b, out, n) == (size_t)-1);
    (void)dbg_breaks_write(&b, out, sizeof out);
    assert_int_equal(dbg_breaks_read(&c, out, n), 0);
    assert_int_equal(c.n, 3);
    assert_int_equal(dbg_breaks_has(&c, S("b.js"), 1), 1);
    assert_int_equal(dbg_breaks_toggle(&c, S("b.js"), 1), 0);
    assert_int_equal(c.n, 2);
    static const char *const BAD[] = { "3", "3\t\n", "x\tb\n", "0\tb\n", "-1\tb\n", "3\tb", "3 b\n", "03\tb\n",
                                       "999999999999\tb\n", "3\tb\n3\tb\n" };
    for (size_t i = 0; i < sizeof BAD / sizeof *BAD; ++i) assert_int_equal(dbg_breaks_read(&c, S(BAD[i])), -1);
    assert_int_equal(c.n, 2);                       /* untouched */
    assert_int_equal(dbg_breaks_read(&c, "", 0), 0);
    assert_int_equal(c.n, 0);
    assert_int_equal(dbg_breaks_toggle(&c, S("a\nb"), 1), -1);
    assert_int_equal(dbg_breaks_toggle(&c, S("a"), 0), -1);
    assert_int_equal(dbg_breaks_toggle(&c, "", 0, 1), -1);
    for (int i = 1; i <= DBG_MAX_BREAKS; ++i) assert_int_equal(dbg_breaks_toggle(&c, S("f"), i), 1);
    assert_int_equal(dbg_breaks_toggle(&c, S("f"), DBG_MAX_BREAKS + 1), -1);
    assert_int_equal(dbg_breaks_toggle(&c, S("f"), 5), 0);
    dbg_breaks_free(&b);
    dbg_breaks_free(&c);
}

static dbg_why at(dbg_stepper *s, int file, int line, int depth, int task) {
    dbg_place p = { (uint32_t)file, line, depth, (uint32_t)task };
    return dbg_stmt(s, &p, 0);
}

static void go(dbg_stepper *s, int cmd, int file, int line, int depth, int task) {
    dbg_place p = { (uint32_t)file, line, depth, (uint32_t)task };
    dbg_go(s, cmd, &p);
}

static void test_a_line_stops_once(void **state) {
    (void)state;
    dbg_stepper s = { 0 };
    assert_int_equal(dbg_breaks_toggle(&s.breaks, S("f"), 4), 1);
    assert_int_equal(at(&s, 7, 4, 1, 1), DBG_NO);          /* the engine's name is not known yet */
    s.breaks.at[0].id = 7;
    assert_int_equal(at(&s, 7, 3, 1, 1), DBG_NO);
    assert_int_equal(at(&s, 8, 4, 1, 1), DBG_NO);
    assert_int_equal(at(&s, 7, 4, 1, 1), DBG_BREAKPOINT);
    go(&s, DBG_CMD_RUN, 7, 4, 1, 1);
    assert_int_equal(at(&s, 7, 4, 1, 1), DBG_NO);          /* a second statement of the line */
    assert_int_equal(at(&s, 7, 5, 1, 1), DBG_NO);
    assert_int_equal(at(&s, 7, 4, 1, 1), DBG_BREAKPOINT);  /* a loop came back */
    go(&s, DBG_CMD_RUN, 7, 4, 1, 1);
    assert_int_equal(at(&s, 7, 4, 1, 2), DBG_BREAKPOINT);  /* another event */
    dbg_place d = { 7, 50, 1, 2 };
    assert_int_equal(dbg_stmt(&s, &d, 1), DBG_STATEMENT);
    dbg_breaks_free(&s.breaks);
}

static void test_steps(void **state) {
    (void)state;
    dbg_stepper s = { 0 };
    assert_int_equal(dbg_needs_depth(&s), 0);
    go(&s, DBG_CMD_OVER, 1, 10, 2, 1);
    assert_int_not_equal(dbg_needs_depth(&s), 0);
    assert_int_equal(at(&s, 1, 10, 2, 1), DBG_NO);         /* same line */
    assert_int_equal(at(&s, 1, 90, 3, 1), DBG_NO);         /* inside a call */
    assert_int_equal(at(&s, 1, 11, 2, 1), DBG_STEP);
    go(&s, DBG_CMD_OVER, 1, 11, 2, 1);
    assert_int_equal(at(&s, 1, 5, 1, 1), DBG_STEP);        /* it returned */
    go(&s, DBG_CMD_INTO, 1, 5, 1, 1);
    assert_int_equal(at(&s, 1, 90, 2, 1), DBG_STEP);
    go(&s, DBG_CMD_OUT, 1, 90, 2, 1);
    assert_int_equal(at(&s, 1, 91, 2, 1), DBG_NO);
    assert_int_equal(at(&s, 1, 6, 1, 1), DBG_STEP);
    go(&s, DBG_CMD_INTO, 1, 6, 1, 1);
    assert_int_equal(at(&s, 1, 200, 1, 2), DBG_NO);        /* the browser ran something else */
    assert_int_equal(at(&s, 1, 201, 1, 2), DBG_NO);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_list_and_text),
        cmocka_unit_test(test_a_line_stops_once),
        cmocka_unit_test(test_steps),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
