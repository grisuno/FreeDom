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

/* Referrer Policy 8.3: the page's policy decides, the doctrine still caps it (a page that is not
 * trusted never tells another origin anything; never https -> http; never from an overlay). */
static void test_referrer_policy(void **st) {
    (void)st;
    char b[RQM_REFERER_MAX];
    const char *page = "https://a.test/p/q?x=1#f";
    /* origin: same-origin too (accounts.google.com: <meta name=referrer content=origin>) */
    assert_int_equal(rqm_referer_policy(page, "https://a.test/api", 0, RQM_RP_ORIGIN, b, sizeof b), 1);
    assert_string_equal(b, "https://a.test/");
    assert_int_equal(rqm_referer_policy(page, "https://b.test/", 1, RQM_RP_ORIGIN, b, sizeof b), 1);
    assert_string_equal(b, "https://a.test/");
    assert_int_equal(rqm_referer_policy(page, "https://b.test/", 0, RQM_RP_ORIGIN, b, sizeof b), 0);
    assert_int_equal(rqm_referer_policy(page, "https://a.test/i", 1, RQM_RP_NO_REFERRER, b, sizeof b), 0);
    assert_int_equal(rqm_referer_policy(page, "https://b.test/", 1, RQM_RP_SAME_ORIGIN, b, sizeof b), 0);
    assert_int_equal(rqm_referer_policy(page, "https://a.test/i", 1, RQM_RP_SAME_ORIGIN, b, sizeof b), 1);
    assert_string_equal(b, "https://a.test/p/q?x=1");
    assert_int_equal(rqm_referer_policy(page, "https://b.test/", 1, RQM_RP_UNSAFE_URL, b, sizeof b), 1);
    assert_string_equal(b, "https://a.test/p/q?x=1");
    assert_int_equal(rqm_referer_policy(page, "http://b.test/", 1, RQM_RP_UNSAFE_URL, b, sizeof b), 0);
    assert_int_equal(rqm_referer_policy(page, "https://b.test/", 1, RQM_RP_ORIGIN_WHEN_CROSS_ORIGIN, b, sizeof b), 1);
    assert_string_equal(b, "https://a.test/");
    assert_int_equal(rqm_referer_policy(page, "https://a.test/z", 1, RQM_RP_STRICT_ORIGIN, b, sizeof b), 1);
    assert_string_equal(b, "https://a.test/");
    assert_int_equal(rqm_referer_policy(page, "https://b.test/", 1, RQM_RP_NO_REFERRER_WHEN_DOWNGRADE, b, sizeof b), 1);
    assert_string_equal(b, "https://a.test/p/q?x=1");
    /* default = what rqm_referer always did */
    assert_int_equal(rqm_referer_policy(page, "https://b.test/", 1, RQM_RP_DEFAULT, b, sizeof b), 1);
    assert_string_equal(b, "https://a.test/");
}

static void test_referrer_policy_parse(void **st) {
    (void)st;
    assert_int_equal(rqm_rp_parse("origin", 6), RQM_RP_ORIGIN);
    assert_int_equal(rqm_rp_parse(" Same-Origin ", 13), RQM_RP_SAME_ORIGIN);
    /* a header list: the last token this browser knows wins */
    assert_int_equal(rqm_rp_parse("no-referrer, bogus, unsafe-url, x", 33), RQM_RP_UNSAFE_URL);
    assert_int_equal(rqm_rp_parse("bogus", 5), RQM_RP_UNSET);
    assert_int_equal(rqm_rp_parse(NULL, 0), RQM_RP_UNSET);
    /* legacy <meta> keywords (HTML 4.2.5.3) */
    assert_int_equal(rqm_rp_meta("never", 5), RQM_RP_NO_REFERRER);
    assert_int_equal(rqm_rp_meta("always", 6), RQM_RP_UNSAFE_URL);
    assert_int_equal(rqm_rp_meta("default", 7), RQM_RP_STRICT_ORIGIN_WHEN_CROSS_ORIGIN);
    assert_int_equal(rqm_rp_meta("origin-when-crossorigin", 23), RQM_RP_ORIGIN_WHEN_CROSS_ORIGIN);
    assert_int_equal(rqm_rp_meta("a, b", 4), RQM_RP_UNSET);         /* <meta> takes one token */
    /* the document's <meta name=referrer>: the last one in the head wins; one in the body counts */
    const char *h = "<html><head><meta charset=utf-8><META content=\"no-referrer\" NAME='Referrer'>"
                    "<meta name=referrer content=origin><title>x</title></head><body>";
    assert_int_equal(rqm_rp_from_html(h, strlen(h)), RQM_RP_ORIGIN);
    const char *n = "<meta name=\"description\" content=\"origin\"><!-- <meta name=referrer content=never> -->";
    assert_int_equal(rqm_rp_from_html(n, strlen(n)), RQM_RP_UNSET);
    const char *bad = "<meta name=referrer content=bogus><meta name=referrer content=same-origin>";
    assert_int_equal(rqm_rp_from_html(bad, strlen(bad)), RQM_RP_SAME_ORIGIN);
    assert_int_equal(rqm_rp_from_html("<meta name=referrer content=", 28), RQM_RP_UNSET);
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_rows), cmocka_unit_test(test_site), cmocka_unit_test(test_referer),
        cmocka_unit_test(test_origin), cmocka_unit_test(test_take_dest),
        cmocka_unit_test(test_referrer_policy), cmocka_unit_test(test_referrer_policy_parse),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
