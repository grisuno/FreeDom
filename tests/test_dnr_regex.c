/*
 * test_dnr_regex -- linear-time regexFilter (spec/dnr_regex.md, tanda 136).
 */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <cmocka.h>

#include "dnr_regex.h"

static int m(const char *pat, int cs, const char *text) {
    drx *r = NULL;
    drx_status st = drx_compile(pat, strlen(pat), cs, &r);
    if (st != DRX_OK) return -10 - (int)st;
    int a = drx_search(r, text, strlen(text));
    int b = drx_search_slow(r, text, strlen(text));
    if (b >= 0) assert_int_equal(a, b);
    drx_free(r);
    return a;
}

static void test_basics(void **state) {
    (void)state;
    const char *P = "^https?://([a-z]+\\.)?ads\\.example/";
    assert_int_equal(m(P, 0, "https://x.ads.example/a"), 1);
    assert_int_equal(m(P, 0, "http://ads.example/"), 1);
    assert_int_equal(m(P, 0, "https://example.com/?u=https://ads.example/"), 0);
    assert_int_equal(m("/track\\d{2,4}\\.js", 1, "https://a/TRACK123.js"), 0);
    assert_int_equal(m("/track\\d{2,4}\\.js", 0, "https://a/TRACK123.js"), 1);
    assert_int_equal(m("/track\\d{2,4}\\.js", 0, "https://a/track1.js"), 0);
    assert_int_equal(m("/track\\d{2,4}\\.js", 0, "https://a/track12345.js"), 0);
    assert_int_equal(m("(?i)ABC", 1, "xabcx"), 1);
    assert_int_equal(m("a.c", 1, "a\nc"), 0);
    assert_int_equal(m("a.c", 1, "a/c"), 1);
    assert_int_equal(m("[^/]+\\.js$", 1, "https://a/b/c.js"), 1);
    assert_int_equal(m("[^/]+\\.js$", 1, "https://a/b/c.json"), 0);
    assert_int_equal(m("\\bads\\b", 1, "https://a/ads/x"), 1);
    assert_int_equal(m("\\bads\\b", 1, "https://a/loads/x"), 0);
    assert_int_equal(m("\\Bads", 1, "loads"), 1);
    assert_int_equal(m("a|b|cd", 1, "zzcd"), 1);
    assert_int_equal(m("x(?:ab)*?y", 1, "xababy"), 1);
    assert_int_equal(m("(?P<n>q)+r", 1, "qqr"), 1);
    assert_int_equal(m("(?<n>q){3}r", 1, "qqr"), 0);
    assert_int_equal(m("a{2,}", 1, "baab"), 1);
    assert_int_equal(m("a{,2}x", 1, "a{,2}x"), 1);       /* not a repetition: literal */
    assert_int_equal(m("[\\w-]+=\\x41", 1, "k-1=A"), 1);
    assert_int_equal(m("[a\\]]", 1, "]"), 1);
    assert_int_equal(m("\\s", 1, "a\tb"), 1);
    assert_int_equal(m("^$", 1, ""), 1);
    assert_int_equal(m("\\Aab\\z", 1, "ab"), 1);
    assert_int_equal(m("(|a)b", 1, "b"), 1);
}

static void test_rejects(void **state) {
    (void)state;
    static const char *const bad[] = {
        "a{1001}", "(a)\\1", "[[:alpha:]]", "(?s)x", "(a", "a)", "[a", "[]", "*a", "a**", "a*+",
        "\\pL", "\\C", "x(?i)y", "[z-a]", "\\", "a{2,1}", "(?=a)", "\\xZ1", "+", "a|*",
    };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; ++i) {
        drx *r = (drx *)1;
        drx_status st = drx_compile(bad[i], strlen(bad[i]), 1, &r);
        if (st == DRX_OK) fail_msg("accepted: %s", bad[i]);
        assert_null(r);
    }
    drx *r = NULL;
    assert_int_equal(drx_compile("(a{1000}){1000}", 15, 1, &r), DRX_ERR_MEMORY);
    assert_null(r);
    char deep[200];
    memset(deep, '(', 100);
    memset(deep + 100, ')', 100);
    assert_int_equal(drx_compile(deep, 200, 1, &r), DRX_ERR_SYNTAX);   /* past DRX_MAX_DEPTH */
}

/* (a+)+$ against a^n b: catastrophic for a backtracker, linear here. */
static void test_linear(void **state) {
    (void)state;
    drx *r = NULL;
    assert_int_equal(drx_compile("(a+)+$", 6, 1, &r), DRX_OK);
    size_t n = 30000;
    char *t = (char *)malloc(n + 2);
    assert_non_null(t);
    memset(t, 'a', n);
    t[n] = 'b';
    t[n + 1] = '\0';
    clock_t c0 = clock();
    assert_int_equal(drx_search(r, t, n + 1), 0);
    double s = (double)(clock() - c0) / CLOCKS_PER_SEC;
    assert_true(s < 1.0);
    assert_int_equal(drx_search(r, t, n), 1);
    free(t);
    drx_free(r);
    drx_free(NULL);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_basics),
        cmocka_unit_test(test_rejects),
        cmocka_unit_test(test_linear),
    };
    return cmocka_run_group_tests_name("dnr_regex", tests, NULL, NULL);
}
