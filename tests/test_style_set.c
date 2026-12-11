#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "style_set.h"

static size_t run(const char *const *t, size_t n, unsigned char *keep) {
    size_t len[16];
    for (size_t i = 0; i < n; ++i) len[i] = (t[i] != NULL) ? strlen(t[i]) : 0;
    return sts_keep_mask(t, len, n, keep);
}

/* A, B, A: the first A is dominated by the last one; B stays. */
static void test_earlier_duplicate_dropped(void **state) {
    (void)state;
    const char *t[3] = { ".a{color:red}", ".b{color:blue}", ".a{color:red}" };
    unsigned char k[3];
    assert_int_equal(run(t, 3, k), 2);
    assert_int_equal(k[0], 0);
    assert_int_equal(k[1], 1);
    assert_int_equal(k[2], 1);
}

/* @layer fixes layer order at its FIRST declaration: never dropped (any case). */
static void test_layer_text_kept(void **state) {
    (void)state;
    const char *t[2] = { "@LAYER x{.a{color:red}}", "@LAYER x{.a{color:red}}" };
    unsigned char k[2];
    assert_int_equal(run(t, 2, k), 2);
    assert_int_equal(k[0], 1);
    assert_int_equal(k[1], 1);
}

/* One differing byte keeps both; NULL and empty are kept; bad arguments write nothing. */
static void test_near_duplicates_and_edges(void **state) {
    (void)state;
    const char *t[4] = { ".a{color:red}", ".a{color:reD}", NULL, "" };
    unsigned char k[4];
    assert_int_equal(run(t, 4, k), 4);
    unsigned char z = 7;
    size_t l = 1;
    const char *one[1] = { "x" };
    assert_int_equal(sts_keep_mask(NULL, &l, 1, &z), 0);
    assert_int_equal(sts_keep_mask(one, NULL, 1, &z), 0);
    assert_int_equal(sts_keep_mask(one, &l, 1, NULL), 0);
    assert_int_equal(sts_keep_mask(one, &l, 0, &z), 0);
    assert_int_equal(z, 7);
}

/* Many copies of one sheet: only the last survives. */
static void test_many_copies(void **state) {
    (void)state;
    enum { N = 10000 };
    const char **t = calloc(N, sizeof *t);
    size_t *len = calloc(N, sizeof *len);
    unsigned char *k = calloc(N, 1);
    assert_non_null(t); assert_non_null(len); assert_non_null(k);
    for (size_t i = 0; i < N; ++i) { t[i] = (i % 2) ? ".x{a:b}" : ".y{a:b}"; len[i] = 7; }
    assert_int_equal(sts_keep_mask(t, len, N, k), 2);
    assert_int_equal(k[N - 1], 1);
    assert_int_equal(k[N - 2], 1);
    assert_int_equal(k[0], 0);
    free(t); free(len); free(k);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_earlier_duplicate_dropped),
        cmocka_unit_test(test_layer_text_kept),
        cmocka_unit_test(test_near_duplicates_and_edges),
        cmocka_unit_test(test_many_copies),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
