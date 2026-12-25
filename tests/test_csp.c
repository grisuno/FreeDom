/* Contract: spec/csp.md. */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <cmocka.h>

#include "csp.h"

static int ok(const char *s) { return csp_inline_attr_ok(s, strlen(s)); }

static void test_directive_choice(void **state) {
    (void)state;
    assert_true(ok(""));
    assert_true(ok("img-src 'self'; frame-ancestors 'none'"));
    assert_false(ok("default-src 'self'"));
    assert_false(ok("script-src 'self' https://cdn.test"));
    assert_true(ok("default-src 'none'; script-src 'self' 'unsafe-inline'"));
    assert_false(ok("script-src 'unsafe-inline'; script-src-attr 'none'"));
    assert_true(ok("script-src 'self'; script-src-attr 'unsafe-inline'"));
    assert_false(ok("script-src 'self'; script-src 'unsafe-inline'"));      /* the first one counts */
    assert_false(ok("SCRIPT-SRC 'SELF'"));
    assert_true(ok(" ;; Script-Src\t'Unsafe-Inline' ;"));
    assert_false(ok("script-src"));
}

static void test_what_cancels_unsafe_inline(void **state) {
    (void)state;
    assert_false(ok("script-src 'unsafe-inline' 'nonce-abc'"));
    assert_false(ok("script-src 'sha256-AAAA' 'unsafe-inline'"));
    assert_false(ok("script-src 'unsafe-inline' 'strict-dynamic' https:"));
    assert_false(ok("script-src 'unsafe-hashes' 'sha256-AAAA'"));
}

static void test_every_policy_must_admit(void **state) {
    (void)state;
    assert_false(ok("img-src *, script-src 'self'"));
    assert_true(ok("img-src *, script-src 'unsafe-inline'"));
}

static void test_headers(void **state) {
    (void)state;
    assert_false(csp_headers_inline_attr_ok(NULL));
    assert_true(csp_headers_inline_attr_ok(""));
    assert_true(csp_headers_inline_attr_ok("server: x\ncontent-security-policy-report-only: script-src 'none'\n"));
    assert_false(csp_headers_inline_attr_ok("a: b\nContent-Security-Policy: script-src 'self'\r\n"));
    assert_false(csp_headers_inline_attr_ok("content-security-policy: img-src *\ncontent-security-policy: default-src 'self'"));
    assert_true(csp_headers_inline_attr_ok("content-security-policy: script-src 'unsafe-inline'\r\n"));
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_directive_choice), cmocka_unit_test(test_what_cancels_unsafe_inline),
        cmocka_unit_test(test_every_policy_must_admit), cmocka_unit_test(test_headers),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
