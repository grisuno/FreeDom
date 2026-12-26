#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdlib.h>
#include <string.h>

#include "cookie.h"

#define NOW 1800000000LL

static const char *line_of(const char *set, const char *host, const char *path) {
    static char buf[CK_MAX_LINE];
    ck_cookie c;
    if (ck_from_script(set, host, path, NOW, &c) != 0) return "ignored";
    return ck_line(&c, buf, sizeof buf) ? buf : "too long";
}

static void test_script_writes(void **state) {
    (void)state;
    const char *h = "www.shop.example.com";
    assert_string_equal(line_of("a=1", h, "/x/y?q"), "www.shop.example.com\tFALSE\t/x\tFALSE\t0\ta\t1");
    assert_string_equal(line_of(" a = b=c ; Path=/ ; Secure;SameSite=Lax", h, "/x/y"), "www.shop.example.com\tFALSE\t/\tTRUE\t0\ta\tb=c");
    assert_string_equal(line_of("a=1; domain=.example.com; path=/", h, "/"), ".example.com\tTRUE\t/\tFALSE\t0\ta\t1");
    assert_string_equal(line_of("a=1; max-age=60; expires=Thu, 01 Jan 1970 00:00:00 GMT", h, "/"), "www.shop.example.com\tFALSE\t/\tFALSE\t1800000060\ta\t1");
    assert_string_equal(line_of("a=; expires=Thu, 01 Jan 1970 00:00:00 GMT", h, "/"), "www.shop.example.com\tFALSE\t/\tFALSE\t1\ta\t");
    assert_string_equal(line_of("a=1; max-age=0", h, "/"), "www.shop.example.com\tFALSE\t/\tFALSE\t1\ta\t1");
    assert_string_equal(line_of("a=1; max-age=junk; path=rel", h, "/p/q"), "www.shop.example.com\tFALSE\t/p\tFALSE\t0\ta\t1");
}

static void test_script_refusals(void **state) {
    (void)state;
    const char *h = "a.example.co.uk";
    static const char *const no[] = { "nameless", "=x", "a=1; HttpOnly", "a=1; domain=other.com", "a=1; domain=co.uk",
        "a=1; domain=ample.co.uk", "a=\x01", "a=1\tb", "__Secure-a=1", "__Host-a=1; Secure", "__host-a=1; Secure; path=/; domain=example.co.uk",
        "a=1; path=/x\ty", "" };
    for (size_t i = 0; i < sizeof no / sizeof no[0]; ++i) assert_string_equal(line_of(no[i], h, "/"), "ignored");
    assert_string_equal(line_of("__Host-a=1; Secure; path=/", h, "/"), "a.example.co.uk\tFALSE\t/\tTRUE\t0\t__Host-a\t1");
    /* a public suffix that is the host itself: host-only */
    assert_string_equal(line_of("a=1; domain=github.io", "github.io", "/"), "github.io\tFALSE\t/\tFALSE\t0\ta\t1");
    assert_string_equal(line_of("a=1; domain=10.0.0.1", "10.0.0.1", "/"), "10.0.0.1\tFALSE\t/\tFALSE\t0\ta\t1");
    assert_string_equal(line_of("a=1; domain=0.0.1", "10.0.0.1", "/"), "ignored");
}

static void test_long_values(void **state) {
    (void)state;
    char *big = malloc(5000);
    assert_non_null(big);
    memset(big, 'x', 4999);
    memcpy(big, "t=", 2);
    big[3000] = '\0';                               /* a JWT */
    assert_non_null(strstr(line_of(big, "a.test", "/"), "\tt\txxx"));
    big[3000] = 'x';
    big[4999] = '\0';
    assert_string_equal(line_of(big, "a.test", "/"), "ignored");
    free(big);
}

static void test_dates(void **state) {
    (void)state;
#define D(s) ck_date(s, sizeof(s) - 1)
    assert_int_equal(D("Wed, 21 Oct 2015 07:28:00 GMT"), 1445412480);
    assert_int_equal(D("Wednesday, 21-Oct-15 07:28:00 GMT"), 1445412480);
    assert_int_equal(D("Wed Oct 21 07:28:00 2015"), 1445412480);
    assert_int_equal(D("Thu, 01 Jan 1970 00:00:00 GMT"), CK_EXPIRED);
    assert_int_equal(D("29 Feb 2024 00:00:00"), 1709164800);
    assert_int_equal(D("29 Feb 2023 00:00:00"), -1);
    assert_int_equal(D("31 Apr 2023 00:00:00"), -1);
    assert_int_equal(D("1 Jan 1500 00:00:00"), -1);
    assert_int_equal(D("1 Jan 2030"), -1);
    assert_int_equal(D("tomorrow"), -1);
}

static void test_matching(void **state) {
    (void)state;
    ck_cookie c, d;
    assert_int_equal(ck_parse_line(".example.com\tTRUE\t/foo\tTRUE\t0\tn\tv\tw", &c), 0);
    assert_int_equal(c.value.n, 3);                 /* the value is the rest of the line */
    assert_true(ck_applies(&c, "example.com", "/foo"));
    assert_true(ck_applies(&c, "a.example.com", "/foo/bar"));
    assert_true(ck_applies(&c, "a.example.com", "/foo?x"));
    assert_false(ck_applies(&c, "a.example.com", "/foobar"));
    assert_false(ck_applies(&c, "badexample.com", "/foo"));
    assert_int_equal(ck_parse_line("#HttpOnly_h.test\tFALSE\t/\tFALSE\t5\tn\t", &d), 0);
    assert_true(d.http_only && d.host_only && d.value.n == 0);
    assert_false(ck_applies(&d, "a.h.test", "/"));
    assert_true(ck_expired(&d, 5));
    assert_false(ck_expired(&d, 4));
    assert_int_equal(ck_parse_line("# comment", &d), -1);
    assert_int_equal(ck_parse_line("h.test\tFALSE\t/\tFALSE\t0\tn", &d), -1);
}

static void test_http_only_is_not_a_scripts(void **state) {
    (void)state;
    ck_cookie old, c;
    assert_int_equal(ck_parse_line("#HttpOnly_h.test\tFALSE\t/\tTRUE\t0\tsid\tsecret", &old), 0);
    assert_int_equal(ck_from_script("sid=mine; path=/", "h.test", "/", NOW, &c), 0);
    assert_true(ck_shadowed(&c, &old));
    assert_int_equal(ck_from_script("sid=mine; path=/x", "h.test", "/", NOW, &c), 0);
    assert_false(ck_shadowed(&c, &old));
}

static void test_document(void **state) {
    (void)state;
    static const char *const l[] = { "h.test\tFALSE\t/\tFALSE\t0\ta\t1", ".h.test\tTRUE\t/in\tFALSE\t0\tb\t2",
        "#HttpOnly_h.test\tFALSE\t/\tTRUE\t0\tsid\ts", "h.test\tFALSE\t/\tFALSE\t10\told\tx", "x.test\tFALSE\t/\tFALSE\t0\tz\t9" };
    char *s = ck_document(l, 5, "h.test", "/in/page", NOW, 0);
    assert_string_equal(s, "b=2; a=1");
    free(s);
    s = ck_document(l, 5, "h.test", "/", NOW, 1);
    assert_string_equal(s, "a=1; sid=s");
    free(s);
    s = ck_document(l, 0, "h.test", "/", NOW, 1);
    assert_string_equal(s, "");
    free(s);
}

static void test_clear_site_data(void **state) {
    (void)state;
    assert_int_equal(ck_clears(NULL), 0);
    assert_int_equal(ck_clears("Clear-Site-Data: \"cookies\"\r\n"), CK_CLEAR_COOKIES);
    assert_int_equal(ck_clears("a: b\nclear-site-data: \"cache\" ,\t\"storage\"\n"), CK_CLEAR_STORAGE);
    assert_int_equal(ck_clears("clear-site-data: \"storage\"\nclear-site-data: \"cookies\""), CK_CLEAR_COOKIES | CK_CLEAR_STORAGE);
    assert_int_equal(ck_clears("clear-site-data: \"*\"\n"), CK_CLEAR_COOKIES | CK_CLEAR_STORAGE);
    assert_int_equal(ck_clears("clear-site-data: cookies, \"Cookies\", *\nx-clear-site-data: \"*\"\nclear-site-data:"), 0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_script_writes), cmocka_unit_test(test_script_refusals),
        cmocka_unit_test(test_long_values),   cmocka_unit_test(test_dates),
        cmocka_unit_test(test_matching),      cmocka_unit_test(test_http_only_is_not_a_scripts),
        cmocka_unit_test(test_document),      cmocka_unit_test(test_clear_site_data),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
