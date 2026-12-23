/* Suite for load_status (spec/load_status.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdint.h>
#include <string.h>

#include "load_status.h"

static void test_never_goes_back(void **s) {
    (void)s;
    lds_state st = { 0 };
    double a = lds_step(&st, 7, LDS_CONNECT, 0, 0, 1000);
    assert_true(a > 0.0 && a < 0.05);
    double b = lds_step(&st, 7, LDS_RECEIVE, 60, 100, 1100);
    assert_true(b > 0.60 && b < 0.62);
    double c = lds_step(&st, 7, LDS_CONNECT, 0, 0, 1200);   /* a redirect hop */
    assert_true(c == b);
    double d = lds_step(&st, 7, LDS_RENDER, 0, 0, 1300);
    assert_true(d >= 0.75 && d < 0.80);
    double e = lds_step(&st, 7, LDS_RENDER, 0, 0, 900000);
    assert_true(e > 0.96 && e <= 0.97);                    /* never finishes by itself */
    assert_true(lds_step(&st, 7, LDS_RENDER, 0, 0, 5) == e);  /* a clock that goes back */
}

static void test_each_navigation_starts_over(void **s) {
    (void)s;
    lds_state st = { 0 };
    (void)lds_step(&st, 1, LDS_RENDER, 0, 0, 0);
    assert_true(lds_step(&st, 2, LDS_CONNECT, 0, 0, 10) < 0.05);
}

static void test_end_fills_and_fades(void **s) {
    (void)s;
    lds_state st = { 0 };
    assert_true(lds_step(&st, 0, LDS_CONNECT, 0, 0, 5) == 0.0);
    assert_true(lds_alpha(&st, 5) == 0.0);                 /* nothing ever loaded */
    (void)lds_step(&st, 3, LDS_WAIT, 0, 0, 100);
    assert_true(lds_alpha(&st, 100) == 1.0);
    assert_true(lds_step(&st, 0, LDS_CONNECT, 0, 0, 200) == 1.0);
    assert_true(lds_step(&st, 0, LDS_CONNECT, 0, 0, 300) == 1.0);
    assert_true(lds_alpha(&st, 200) == 1.0);
    double mid = lds_alpha(&st, 200 + LDS_FADE_MS / 2);
    assert_true(mid > 0.4 && mid < 0.6);
    assert_true(lds_alpha(&st, 200 + LDS_FADE_MS) == 0.0);
}

static void test_unknown_or_false_totals(void **s) {
    (void)s;
    const int64_t bad[] = { 0, -1, 10, INT64_MIN };
    for (size_t i = 0; i < 4; ++i) {
        lds_state st = { 0 };
        double f = lds_step(&st, 1, LDS_RECEIVE, 5000, bad[i], 0);
        assert_true(f >= 0.40 && f <= 0.75);
    }
}

static void test_text(void **s) {
    (void)s;
    char b[LDS_TEXT_MAX];
    assert_true(lds_text(LDS_CONNECT, "https://a.example/x", 0, b, sizeof b) > 0);
    assert_string_equal(b, "Connecting to a.example...");
    (void)lds_text(LDS_WAIT, "https://user:pw@a.example:8443/x", 0, b, sizeof b);
    assert_string_equal(b, "Waiting for a.example...");
    (void)lds_text(LDS_RECEIVE, "https://a.example?q=@evil", 1258291, b, sizeof b);
    assert_string_equal(b, "Transferring data from a.example... 1.2 MB");
    (void)lds_text(LDS_RECEIVE, "https://a.example/", 2048, b, sizeof b);
    assert_string_equal(b, "Transferring data from a.example... 2 KB");
    (void)lds_text(LDS_RENDER, "https://a\xe2\x80\xae.b\n/", 0, b, sizeof b);
    assert_string_equal(b, "Opening a%E2%80%AE.b%0A...");
    assert_int_equal(lds_text(LDS_WAIT, "about:blank", 0, b, sizeof b), 0);
    assert_string_equal(b, "");
    assert_int_equal(lds_text(LDS_WAIT, NULL, 0, b, sizeof b), 0);
    assert_int_equal(lds_text(LDS_WAIT, "https://a.example/", 0, b, 8), 0);
    char url[900] = "https://";
    memset(url + 8, 'a', 800);
    url[808] = '\0';
    assert_true(lds_text(LDS_RECEIVE, url, 1 << 30, b, sizeof b) < sizeof b);
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_never_goes_back),
        cmocka_unit_test(test_each_navigation_starts_over),
        cmocka_unit_test(test_end_fills_and_fades),
        cmocka_unit_test(test_unknown_or_false_totals),
        cmocka_unit_test(test_text),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
