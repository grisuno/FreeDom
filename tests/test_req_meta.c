/* req_meta: what each request says about itself (spec/req_meta.md), against Firefox 153. */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <string.h>
#include <cmocka.h>
#include "req_meta.h"

static void test_rows(void **st) {
    (void)st;
    assert_string_equal(rqm_dest_token(RQM_IMAGE), "image");
    assert_string_equal(rqm_mode(RQM_IMAGE), "no-cors");
    assert_true(strncmp(rqm_accept(RQM_IMAGE), "image/avif,", 11) == 0);
    assert_string_equal(rqm_mode(RQM_MODULE), "cors");
    assert_string_equal(rqm_dest_token(RQM_XHR), "empty");
    assert_null(rqm_priority(RQM_XHR));
    assert_string_equal(rqm_priority(RQM_DOCUMENT), "u=0, i");
    assert_true(rqm_is_navigation(RQM_IFRAME));
    assert_false(rqm_is_navigation(RQM_FETCH));
    assert_string_equal(rqm_dest_token((rqm_dest)99), "empty");
    for (int i = 0; i < RQM_DEST_COUNT; ++i) assert_non_null(rqm_accept((rqm_dest)i));
}

static void test_site(void **st) {
    (void)st;
    assert_int_equal(rqm_site_of(NULL, "https://a.test/"), RQM_SITE_NONE);
    assert_int_equal(rqm_site_of("https://A.test:443/x", "https://a.test/y"), RQM_SITE_ORIGIN);
    assert_int_equal(rqm_site_of("https://a.test/", "wss://a.test/ws"), RQM_SITE_ORIGIN);
    assert_int_equal(rqm_site_of("https://www.reddit.com/", "https://api.reddit.com/"), RQM_SITE_SITE);
    assert_int_equal(rqm_site_of("https://a.test:1/", "https://a.test:2/"), RQM_SITE_SITE);
    assert_int_equal(rqm_site_of("http://a.reddit.com/", "https://b.reddit.com/"), RQM_SITE_CROSS);
    assert_int_equal(rqm_site_of("https://a.co.uk/", "https://b.co.uk/"), RQM_SITE_CROSS);
    assert_int_equal(rqm_site_of("file:///tmp/x", "https://a.test/"), RQM_SITE_CROSS);
    assert_int_equal(rqm_site_of("https://a.test@evil.test/", "https://a.test/"), RQM_SITE_CROSS);
    assert_int_equal(rqm_site_of("https://a.test/", "garbage"), RQM_SITE_CROSS);
    assert_string_equal(rqm_site_token(RQM_SITE_SITE), "same-site");
}

static void test_referer(void **st) {
    (void)st;
    char b[RQM_REFERER_MAX];
    assert_int_equal(rqm_referer("https://u:p@a.test/p?q=1#frag", "https://a.test/i.png", 0, b, sizeof b), 1);
    assert_string_equal(b, "https://a.test/p?q=1");
    assert_int_equal(rqm_referer("https://a.test", "https://a.test/i", 0, b, sizeof b), 1);
    assert_string_equal(b, "https://a.test/");
    assert_int_equal(rqm_referer("https://a.test?x", "https://a.test/i", 0, b, sizeof b), 1);
    assert_string_equal(b, "https://a.test/?x");
    assert_int_equal(rqm_referer("https://a.test/secret", "https://b.test/", 1, b, sizeof b), 1);
    assert_string_equal(b, "https://a.test/");
    assert_int_equal(rqm_referer("https://a.test/secret", "https://b.test/", 0, b, sizeof b), 0);
    assert_string_equal(b, "");
    assert_int_equal(rqm_referer("https://a.test/", "http://b.test/", 1, b, sizeof b), 0);
    assert_int_equal(rqm_referer("https://x.onion/", "https://b.test/", 1, b, sizeof b), 0);
    assert_int_equal(rqm_referer("file:///home/u/a.html", "https://b.test/", 1, b, sizeof b), 0);
    assert_int_equal(rqm_referer(NULL, "https://b.test/", 1, b, sizeof b), 0);
    /* a path that cannot travel in a header falls back to the origin */
    assert_int_equal(rqm_referer("https://a.test/a\r\nX: 1", "https://a.test/", 1, b, sizeof b), 1);
    assert_string_equal(b, "https://a.test/");
    char small[18];
    assert_int_equal(rqm_referer("https://a.test/long/path", "https://a.test/", 1, small, sizeof small), 1);
    assert_string_equal(small, "https://a.test/");
    assert_int_equal(rqm_referer("https://a.test/", "https://a.test/", 1, small, 10), 0);
}

static void test_origin(void **st) {
    (void)st;
    char b[RQM_ORIGIN_MAX];
    const char *A = "https://a.test/p", *B = "https://b.test/";
    assert_int_equal(rqm_origin(A, "https://a.test/api", RQM_FETCH, "POST", 0, b, sizeof b), 1);
    assert_string_equal(b, "https://a.test");
    assert_int_equal(rqm_origin(A, "https://a.test/api", RQM_FETCH, "GET", 0, b, sizeof b), 0);
    assert_int_equal(rqm_origin(A, B, RQM_FETCH, "GET", 1, b, sizeof b), 1);
    assert_string_equal(b, "https://a.test");
    assert_int_equal(rqm_origin(A, B, RQM_IMAGE, "GET", 1, b, sizeof b), 0);
    assert_int_equal(rqm_origin(A, B, RQM_DOCUMENT, "POST", 0, b, sizeof b), 1);
    assert_string_equal(b, "null");
    assert_int_equal(rqm_origin("https://x.i2p/", B, RQM_DOCUMENT, "POST", 1, b, sizeof b), 1);
    assert_string_equal(b, "null");
    assert_int_equal(rqm_origin(A, "wss://a.test/", RQM_WEBSOCKET, "GET", 1, b, sizeof b), 1);
    assert_string_equal(b, "https://a.test");
    assert_int_equal(rqm_origin(NULL, B, RQM_DOCUMENT, "POST", 1, b, sizeof b), 0);
    assert_int_equal(rqm_origin_of("https://a\x01/", b, sizeof b), -1);
    assert_int_equal(rqm_origin_of("https://:443/", b, sizeof b), -1);
    assert_int_equal(rqm_origin_of("https://u:://a.test/", b, sizeof b), -1);   /* found by fuzz-rqm */
    assert_int_equal(rqm_origin_of("https://a.test:8x/", b, sizeof b), -1);
    assert_int_equal(rqm_origin_of("https://[::1]:8443/", b, sizeof b), 0);
    assert_string_equal(b, "https://[::1]:8443");
}

static void test_take_dest(void **st) {
    (void)st;
    rqm_dest d;
    assert_string_equal(rqm_take_dest(":image\nAccept: x\n", &d), "Accept: x\n");
    assert_int_equal(d, RQM_IMAGE);
    assert_string_equal(rqm_take_dest("Accept: x\n", &d), "Accept: x\n");
    assert_int_equal(d, RQM_FETCH);
    assert_string_equal(rqm_take_dest(":document\n", &d), "");
    assert_int_equal(d, RQM_FETCH);                      /* not the worker's to claim */
    assert_string_equal(rqm_take_dest(":nonsense", &d), "");
    assert_int_equal(d, RQM_FETCH);
    assert_null(rqm_take_dest(NULL, &d));
    for (int i = RQM_STYLE; i < RQM_WEBSOCKET; ++i) {
        (void)rqm_take_dest(rqm_dest_line((rqm_dest)i), &d);
        assert_int_equal(d, i);
    }
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_rows), cmocka_unit_test(test_site), cmocka_unit_test(test_referer),
        cmocka_unit_test(test_origin), cmocka_unit_test(test_take_dest),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
