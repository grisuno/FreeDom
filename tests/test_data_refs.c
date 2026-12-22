/* data_refs: spec/data_refs.md. */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "data_refs.h"

/* before + "data:image/svg+xml," + n times c + after */
static char *text(const char *before, int c, size_t n, const char *after) {
    size_t b = strlen(before), a = strlen(after);
    char *s = (char *)malloc(b + 19 + n + a + 1);
    assert_non_null(s);
    memcpy(s, before, b);
    memcpy(s + b, "data:image/svg+xml,", 19);
    memset(s + b + 19, c, n);
    memcpy(s + b + 19 + n, after, a + 1);
    return s;
}

static void check(const char *before, const char *after, const char *want_before, const char *want_after) {
    dr_table t = { 0 };
    size_t n = 0;
    char *css = text(before, 'x', 3000, after), *out = dr_lift(&t, css, strlen(css), &n);
    if (want_before == NULL) {
        assert_null(out);
        assert_int_equal(t.n, 0);
    } else {
        assert_non_null(out);
        assert_int_equal(n, strlen(out));
        assert_int_equal(t.n, 1);
        size_t wb = strlen(want_before), kn = strlen(t.v[0].key);
        assert_memory_equal(out, want_before, wb);
        assert_memory_equal(out + wb, "url(\"", 5);
        assert_memory_equal(out + wb + 5, t.v[0].key, kn);
        assert_memory_equal(out + wb + 5 + kn, "\")", 2);
        assert_string_equal(out + wb + 7 + kn, want_after);
        assert_int_equal(strlen(dr_find(&t, t.v[0].key)), 3019);
    }
    free(out);
    free(css);
    dr_clear(&t);
}

static void test_lifts(void **state) {
    (void)state;
    check("a{b:url(\"", "\") x}", "a{b:", " x}");
    check("a{b:url( '", "' )}", "a{b:", "}");
    check("a{b:URL(", ")}c{}", "a{b:", "}c{}");
    check("/*url(*/a{--i:url(\"", "\")}", "/*url(*/a{--i:", "}");
}

static void test_left_alone(void **state) {
    (void)state;
    check("a{b:url(\"", "}", NULL, NULL);
    check("a{b:url(", "\")}", NULL, NULL);
    check("a{b:\"url(", ")\"}", NULL, NULL);
    check("/*url(\"", "\")*/", NULL, NULL);
    check("a{b:curl(\"", "\")}", NULL, NULL);
    check("a{b:url(\"x", "\")}", NULL, NULL);
    dr_table t = { 0 };
    size_t n = 0;
    char *css = text("a{b:url(", 'x', 100, ")}");
    assert_null(dr_lift(&t, css, strlen(css), &n));
    free(css);
}

static void test_escapes_and_sharing(void **state) {
    (void)state;
    dr_table t = { 0 };
    char *tail = text("", 'y', 2000, "\\\"\\27 \\\n(z)\")} ");
    size_t cap = 2 * strlen(tail) + 64, n = 0;
    char *css = (char *)malloc(cap);
    (void)snprintf(css, cap, "a{b:url(\"%s c{b:url(\"%s", tail, tail);
    char *out = dr_lift(&t, css, strlen(css), &n);
    assert_non_null(out);
    assert_int_equal(t.n, 1);
    assert_string_equal(t.v[0].url + 2019, "\"'(z)");
    char want[256];
    (void)snprintf(want, sizeof want, "a{b:url(\"%s\")}  c{b:url(\"%s\")} ", t.v[0].key, t.v[0].key);
    assert_string_equal(out, want);
    assert_null(dr_lift(&t, out, n, &n));      /* a second pass finds nothing */
    char *back = (char *)malloc(cap);
    int m = dr_expand(&t, out, back, cap);
    assert_true(m > 4000);
    assert_int_equal(strlen(back), m);
    assert_non_null(strstr(back, "yyy\\\"'(z)\")} "));
    assert_int_equal(dr_expand(&t, out, back, (size_t)m - 1), -1);
    assert_string_equal(back, "");
    free(back);
    free(out); free(css); free(tail);
    dr_clear(&t);
}

static void test_table_bounds(void **state) {
    (void)state;
    dr_table t = { 0 };
    char u[64];
    for (unsigned i = 0; i < DR_MAX_ENTRIES; ++i) {
        int r = snprintf(u, sizeof u, "data:image/png,%u", i);
        assert_non_null(dr_add(&t, u, (size_t)r));
    }
    assert_null(dr_add(&t, "data:image/png,no", 17));
    assert_non_null(dr_add(&t, "data:image/png,7", 16));
    assert_null(dr_find(&t, "freedom-data:7"));
    assert_null(dr_find(&t, "https://h/"));
    dr_clear(&t);
    assert_null(dr_add(&t, "data:text/html,x", 16));
    assert_null(dr_add(&t, "data:image/a\0b", 14));
    char *big = (char *)calloc(1, DR_MAX_BYTES + 2);
    memset(big, 'z', DR_MAX_BYTES + 1);
    memcpy(big, "data:image/png,", 15);
    assert_null(dr_add(&t, big, DR_MAX_BYTES + 1));
    assert_non_null(dr_add(&t, big, DR_MAX_BYTES));
    free(big);
    dr_clear(&t);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_lifts),
        cmocka_unit_test(test_left_alone),
        cmocka_unit_test(test_escapes_and_sharing),
        cmocka_unit_test(test_table_bounds),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
