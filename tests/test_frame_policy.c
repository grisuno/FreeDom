/* Who may embed a document, and what a sandboxed frame keeps (spec/frame_policy.md). Pure. */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <cmocka.h>

#include "frame_policy.h"

#define BANK "https://bank.test"
#define EVIL "https://evil.test"

static int by(const char *hdrs, const char *csp, const char *a, const char *b) {
    const char *up[2] = { a, b };
    return frp_embed_ok(hdrs, csp, BANK, up, b != NULL ? 2 : 1);
}

static void test_x_frame_options(void **s) {
    (void)s;
    assert_true(by(NULL, NULL, EVIL, NULL));
    assert_true(by("server: x\n", NULL, EVIL, NULL));
    assert_false(by("X-Frame-Options: DENY\n", NULL, BANK, NULL));
    assert_false(by("a: b\nx-frame-options:  sameorigin \r\n", NULL, EVIL, NULL));
    assert_true(by("x-frame-options: SAMEORIGIN\n", NULL, BANK, NULL));
    assert_false(by("x-frame-options: SAMEORIGIN\n", NULL, BANK, EVIL));       /* every ancestor counts */
    assert_true(by("x-frame-options: SAMEORIGIN, sameorigin\n", NULL, BANK, NULL));
    assert_false(by("x-frame-options: SAMEORIGIN\nx-frame-options: ALLOWALL\n", NULL, BANK, NULL));
    assert_false(by("x-frame-options: nonsense, deny\n", NULL, EVIL, NULL));
    assert_true(by("x-frame-options: ALLOW-FROM https://a.test\n", NULL, EVIL, NULL));
    assert_true(by("x-frame-options: ALLOWALL\n", NULL, EVIL, NULL));
    assert_true(by("x-frame-options:\n", NULL, EVIL, NULL));
    assert_true(by("x-frame-options-not: deny\n", NULL, EVIL, NULL));
}

static void test_opaque_is_nobody(void **s) {
    (void)s;
    const char *up[1] = { "null" };
    assert_false(frp_embed_ok("x-frame-options: sameorigin\n", NULL, "null", up, 1));
    assert_false(frp_embed_ok(NULL, "frame-ancestors *", BANK, up, 1));
    assert_true(frp_embed_ok(NULL, NULL, BANK, up, 1));
}

static void test_frame_ancestors(void **s) {
    (void)s;
    assert_false(by(NULL, "frame-ancestors 'none'", BANK, NULL));
    assert_false(by(NULL, "frame-ancestors", BANK, NULL));
    assert_true(by(NULL, "frame-ancestors 'self'", BANK, NULL));
    assert_false(by(NULL, "frame-ancestors 'self'", EVIL, NULL));
    assert_false(by(NULL, "frame-ancestors 'self'", BANK, EVIL));
    assert_true(by(NULL, "frame-ancestors 'self' https://*.test/ignored/path", BANK, EVIL));
    assert_false(by(NULL, "frame-ancestors https://evil.test,frame-ancestors 'self'", EVIL, NULL));
    assert_true(by(NULL, "default-src 'none'", EVIL, NULL));                    /* no fallback */
    assert_true(by("x-frame-options: DENY\n", "frame-ancestors https:", EVIL, NULL));   /* CSP rules alone */
    assert_false(by("x-frame-options: DENY\n", "img-src *", EVIL, NULL));
}

static unsigned keeps(const char *t) { return frp_sandbox(t, t != NULL ? strlen(t) : 0); }

static void test_sandbox(void **s) {
    (void)s;
    assert_int_equal(keeps(NULL), FRP_ALL);
    assert_int_equal(keeps(""), 0);
    assert_int_equal(keeps(" allow-scripts\tALLOW-FORMS "), FRP_SCRIPTS | FRP_FORMS);
    assert_int_equal(keeps("allow-same-origin allow-popups"), FRP_SAME_ORIGIN | FRP_POPUPS);
    assert_int_equal(keeps("allow-top-navigation-by-user-activation"), FRP_TOP_NAV);
    assert_int_equal(keeps("allow-everything scripts allow-script"), 0);
    assert_int_equal(frp_sandbox_csp(NULL), FRP_ALL);
    assert_int_equal(frp_sandbox_csp("img-src *"), FRP_ALL);
    assert_int_equal(frp_sandbox_csp("img-src *; sandbox"), 0);
    assert_int_equal(frp_sandbox_csp("sandbox allow-scripts allow-forms,sandbox allow-scripts"), FRP_SCRIPTS);
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_x_frame_options), cmocka_unit_test(test_opaque_is_nobody), cmocka_unit_test(test_frame_ancestors),
        cmocka_unit_test(test_sandbox),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
