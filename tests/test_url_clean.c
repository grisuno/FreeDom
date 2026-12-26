/* An address without click identifiers (spec/url_clean.md). Pure. */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <cmocka.h>

#include "url_clean.h"

static void gives(const char *url, const char *want) {
    char out[256] = "untouched";
    const int r = ucl_strip(url, out, sizeof out);
    assert_int_equal(r, want != NULL);
    assert_string_equal(out, want != NULL ? want : "untouched");
}

static void test_removed(void **s) {
    (void)s;
    gives("https://a.test/p?fbclid=IwAR1", "https://a.test/p");
    gives("https://a.test/?id=7&gclid=x&lang=es", "https://a.test/?id=7&lang=es");
    gives("https://a.test/?gclid=x&id=7", "https://a.test/?id=7");
    gives("https://a.test/?id=7&fbclid=x&msclkid=y#top", "https://a.test/?id=7#top");
    gives("https://a.test/?fbclid#top", "https://a.test/#top");
    gives("https://a.test?mc_eid=1", "https://a.test");
    gives("https://a.test/?&fbclid=x", "https://a.test/");
}

static void test_kept(void **s) {
    (void)s;
    gives("https://a.test/fbclid=1", NULL);
    gives("https://a.test/?q=fbclid", NULL);
    gives("https://a.test/?xfbclid=1&fbclidx=2&FBCLID=3", NULL);
    gives("https://a.test/#?fbclid=1", NULL);
    gives("https://a.test/?utm_source=news", NULL);
    gives("https://a.test/?", NULL);
    gives("https://a.test/?&", NULL);
    gives("", NULL);
    gives("https://a.test/?a=%26&&b=?x&yclid=1", "https://a.test/?a=%26&&b=?x");
}

static void test_bounds(void **s) {
    (void)s;
    char out[8] = "keep";
    assert_false(ucl_strip(NULL, out, sizeof out));
    assert_false(ucl_strip("https://a.test/?fbclid=1", NULL, 0));
    assert_false(ucl_strip("https://a.test/?fbclid=1", out, sizeof out));
    assert_string_equal(out, "keep");
}

int main(void) {
    const struct CMUnitTest t[] = { cmocka_unit_test(test_removed), cmocka_unit_test(test_kept), cmocka_unit_test(test_bounds) };
    return cmocka_run_group_tests(t, NULL, NULL);
}
