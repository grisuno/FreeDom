/*
 * test_img_memo -- CMocka suite for the decoded-image memo (spec/img_memo.md).
 */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>

#include "img_memo.h"

static int g_freed;
static void count_free(void *v) { g_freed++; free(v); }
static void *val(void) { return malloc(1); }

static void test_put_get(void **state) {
    (void)state;
    g_freed = 0;
    imc_cache *c = imc_new(4, 1000, count_free);
    assert_non_null(c);
    void *a = val();
    assert_int_equal(imc_put(c, "https://x/a.png", a, 3, 2, 24), 0);
    int w = 0, h = 0;
    assert_ptr_equal(imc_get(c, "https://x/a.png", &w, &h), a);
    assert_int_equal(w, 3);
    assert_int_equal(h, 2);
    assert_null(imc_get(c, "https://x/b.png", &w, &h));
    assert_int_equal(imc_count(c), 1);
    assert_int_equal(imc_bytes(c), 24);
    void *a2 = val();
    assert_int_equal(imc_put(c, "https://x/a.png", a2, 1, 1, 10), 0);   /* replaces, frees the old */
    assert_int_equal(g_freed, 1);
    assert_ptr_equal(imc_get(c, "https://x/a.png", NULL, NULL), a2);
    assert_int_equal(imc_bytes(c), 10);
    imc_free(c);
    assert_int_equal(g_freed, 2);
}

static void test_lru_entries(void **state) {
    (void)state;
    g_freed = 0;
    imc_cache *c = imc_new(2, 1000, count_free);
    assert_int_equal(imc_put(c, "a", val(), 1, 1, 1), 0);
    assert_int_equal(imc_put(c, "b", val(), 1, 1, 1), 0);
    assert_non_null(imc_get(c, "a", NULL, NULL));        /* a is now the most recent */
    assert_int_equal(imc_put(c, "c", val(), 1, 1, 1), 0); /* evicts b */
    assert_int_equal(g_freed, 1);
    assert_non_null(imc_get(c, "a", NULL, NULL));
    assert_null(imc_get(c, "b", NULL, NULL));
    assert_non_null(imc_get(c, "c", NULL, NULL));
    imc_free(c);
    assert_int_equal(g_freed, 3);
}

static void test_byte_bound(void **state) {
    (void)state;
    g_freed = 0;
    imc_cache *c = imc_new(8, 100, count_free);
    assert_int_equal(imc_put(c, "a", val(), 1, 1, 60), 0);
    assert_int_equal(imc_put(c, "b", val(), 1, 1, 60), 0);   /* evicts a to fit */
    assert_null(imc_get(c, "a", NULL, NULL));
    assert_int_equal(imc_bytes(c), 60);
    assert_int_equal(imc_put(c, "huge", val(), 1, 1, 101), -1);   /* never fits: refused, freed */
    assert_int_equal(g_freed, 2);
    assert_non_null(imc_get(c, "b", NULL, NULL));
    char longkey[IMC_KEY_MAX + 2];
    memset(longkey, 'k', sizeof longkey - 1);
    longkey[sizeof longkey - 1] = '\0';
    assert_int_equal(imc_put(c, longkey, val(), 1, 1, 1), -1);
    assert_int_equal(imc_put(c, "", val(), 1, 1, 1), -1);
    assert_int_equal(g_freed, 4);
    imc_clear(c);
    assert_int_equal(imc_count(c), 0);
    assert_int_equal(g_freed, 5);
    imc_free(c);
    assert_null(imc_new(0, 10, count_free));
    imc_free(NULL);
    assert_null(imc_get(NULL, "a", NULL, NULL));
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_put_get),
        cmocka_unit_test(test_lru_entries),
        cmocka_unit_test(test_byte_bound),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
