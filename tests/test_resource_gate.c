/* What a server says about its own resource (spec/resource_gate.md). Pure. */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <cmocka.h>

#include "resource_gate.h"

#define PAGE "https://a.test/p"
#define CDN  "https://cdn.b.test/x"
#define NS   "server: x\r\nX-Content-Type-Options: NoSniff\r\n"

static int type(rqm_dest d, const char *ct, const char *h) { return rsg_admits(d, PAGE, CDN, ct, h); }

static void test_nosniff(void **s) {
    (void)s;
    assert_true(type(RQM_SCRIPT, "text/javascript; charset=utf-8", NS));
    assert_true(type(RQM_MODULE, "Application/JavaScript", NS));
    assert_true(type(RQM_STYLE, "text/css", NS));
    assert_false(type(RQM_SCRIPT, "text/html; x=javascript", NS));
    assert_false(type(RQM_WORKER, "text/plain", NS));
    assert_false(type(RQM_SCRIPT, NULL, NS));
    assert_false(type(RQM_STYLE, "", NS));
    assert_false(type(RQM_STYLE, "text/css-not", NS));
    assert_true(type(RQM_IMAGE, "text/plain", NS));
    assert_true(type(RQM_XHR, NULL, NS));
    assert_true(type(RQM_SCRIPT, "text/plain", "x-content-type-options: none\n"));
    assert_true(type(RQM_SCRIPT, "text/plain", "x-content-type-options: a, nosniff\n"));
    assert_false(type(RQM_SCRIPT, "text/plain", "x-content-type-options: nosniff , a"));
    assert_true(type(RQM_SCRIPT, "text/plain", "xx-content-type-options: nosniff\n"));
    assert_true(type(RQM_SCRIPT, NULL, NULL));
}

static int corp(rqm_dest d, const char *from, const char *url, const char *h) { return rsg_admits(d, from, url, "image/png", h); }

static void test_resource_policy(void **s) {
    (void)s;
    static const char O[] = "Cross-Origin-Resource-Policy: same-origin\n", S[] = "cross-origin-resource-policy:same-site\r\n";
    assert_false(corp(RQM_IMAGE, PAGE, CDN, O));
    assert_false(corp(RQM_IMAGE, PAGE, CDN, S));
    assert_false(corp(RQM_SCRIPT, PAGE, CDN, O));
    assert_false(corp(RQM_IMAGE, "https://www.b.test/", CDN, O));
    assert_true(corp(RQM_IMAGE, "https://www.b.test/", CDN, S));
    assert_true(corp(RQM_IMAGE, "https://cdn.b.test/other", CDN, O));
    assert_true(corp(RQM_IMAGE, NULL, CDN, O));
    assert_true(corp(RQM_XHR, PAGE, CDN, O));            /* a cors request answers to CORS */
    assert_true(corp(RQM_IMAGE, PAGE, CDN, "cross-origin-resource-policy: cross-origin\n"));
    assert_true(corp(RQM_IMAGE, PAGE, CDN, "cross-origin-resource-policy: same-origin, same-origin\n"));
    assert_true(corp(RQM_IMAGE, PAGE, CDN, NULL));
}

static void test_opener_policy(void **s) {
    (void)s;
    static const char A[] = "https://a.test", B[] = "https://b.test";
    assert_int_equal(rsg_coop("x: y\r\nCross-Origin-Opener-Policy: same-origin; report-to=\"c\"\r\n"), RSG_COOP_SAME_ORIGIN);
    assert_int_equal(rsg_coop("cross-origin-opener-policy: same-origin-allow-popups"), RSG_COOP_ALLOW_POPUPS);
    assert_int_equal(rsg_coop("cross-origin-opener-policy: noopener-allow-popups\n"), RSG_COOP_NOOPENER);
    assert_int_equal(rsg_coop("cross-origin-opener-policy: unsafe-none\n"), RSG_COOP_NONE);
    assert_int_equal(rsg_coop("cross-origin-opener-policy: same-origin\ncross-origin-opener-policy: same-origin\n"), RSG_COOP_NONE);
    assert_int_equal(rsg_coop("cross-origin-opener-policy-report-only: same-origin\n"), RSG_COOP_NONE);
    assert_int_equal(rsg_coop(NULL), RSG_COOP_NONE);

    assert_true(rsg_coop_keeps(RSG_COOP_NONE, A, 1, RSG_COOP_NONE, B));
    assert_false(rsg_coop_keeps(RSG_COOP_NONE, A, 1, RSG_COOP_SAME_ORIGIN, B));
    assert_false(rsg_coop_keeps(RSG_COOP_NONE, A, 1, RSG_COOP_SAME_ORIGIN, A));
    assert_false(rsg_coop_keeps(RSG_COOP_SAME_ORIGIN, A, 1, RSG_COOP_NONE, B));
    assert_true(rsg_coop_keeps(RSG_COOP_SAME_ORIGIN, A, 1, RSG_COOP_SAME_ORIGIN, A));
    assert_false(rsg_coop_keeps(RSG_COOP_SAME_ORIGIN, A, 1, RSG_COOP_SAME_ORIGIN, B));
    assert_true(rsg_coop_keeps(RSG_COOP_ALLOW_POPUPS, A, 1, RSG_COOP_NONE, B));      /* an OAuth popup */
    assert_false(rsg_coop_keeps(RSG_COOP_ALLOW_POPUPS, A, 0, RSG_COOP_NONE, B));
    assert_false(rsg_coop_keeps(RSG_COOP_ALLOW_POPUPS, A, 1, RSG_COOP_SAME_ORIGIN, A));
    assert_false(rsg_coop_keeps(RSG_COOP_NOOPENER, A, 0, RSG_COOP_NOOPENER, A));
    assert_false(rsg_coop_keeps(RSG_COOP_SAME_ORIGIN, "", 0, RSG_COOP_SAME_ORIGIN, ""));
}

/* A redirect's own policy counts, though its document is never shown. */
static void test_opener_policy_on_redirects(void **s) {
    (void)s;
    static const char A[] = "https://a.test";
    rsg_coop_hops h = { RSG_COOP_NONE, "" };
    rsg_coop_hop(&h, "https://a.test/1", "location: x\n");
    assert_true(rsg_coop_keeps_via(RSG_COOP_NONE, A, 1, &h, RSG_COOP_NONE, "https://b.test"));
    rsg_coop_hop(&h, "https://a.test/2", "cross-origin-opener-policy: same-origin\n");
    rsg_coop_hop(&h, "https://c.test/3", "cross-origin-opener-policy: noopener-allow-popups\n");
    assert_int_equal(h.via, RSG_COOP_SAME_ORIGIN);
    assert_string_equal(h.origin, A);
    assert_false(rsg_coop_keeps_via(RSG_COOP_NONE, A, 1, &h, RSG_COOP_NONE, "https://b.test"));
    assert_false(rsg_coop_keeps_via(RSG_COOP_SAME_ORIGIN, A, 0, &h, RSG_COOP_NONE, A));
    assert_true(rsg_coop_keeps_via(RSG_COOP_SAME_ORIGIN, A, 0, &h, RSG_COOP_SAME_ORIGIN, A));
    assert_true(rsg_coop_keeps_via(RSG_COOP_NONE, A, 1, NULL, RSG_COOP_NONE, A));
}

int main(void) {
    const struct CMUnitTest t[] = { cmocka_unit_test(test_nosniff), cmocka_unit_test(test_resource_policy),
                                  cmocka_unit_test(test_opener_policy),
                                  cmocka_unit_test(test_opener_policy_on_redirects) };
    return cmocka_run_group_tests(t, NULL, NULL);
}
