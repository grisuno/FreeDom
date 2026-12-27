/* Contract: spec/csp.md, "Qué se carga y qué corre". */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "csp_match.h"

#define PAGE "https://a.test/dir/p.html"

static int url(const char *l, cspm_kind k, const char *u) { return cspm_url_ok(l, k, u, PAGE, NULL, 0); }

static void test_no_policy_admits(void **state) {
    (void)state;
    assert_true(url(NULL, CSPM_SCRIPT, "https://b.test/x.js"));
    assert_true(url("", CSPM_SCRIPT, "https://b.test/x.js"));
    assert_true(url("img-src 'none'", CSPM_SCRIPT, "https://b.test/x.js"));
    assert_true(cspm_eval_ok(NULL) && cspm_wasm_ok(NULL));
    assert_true(cspm_inline_ok(NULL, CSPM_SCRIPT, "x", 1, NULL));
}

static void test_fallback_chain(void **state) {
    (void)state;
    assert_false(url("default-src 'none'", CSPM_CONNECT, "https://a.test/x"));
    assert_true(url("default-src 'none'; connect-src 'self'", CSPM_CONNECT, "https://a.test/x"));
    assert_false(url("script-src *; script-src-elem 'none'", CSPM_SCRIPT, "https://a.test/x"));
    assert_false(url("child-src 'none'; default-src *", CSPM_FRAME, "https://a.test/x"));
    assert_true(url("script-src 'self'; default-src 'none'", CSPM_WORKER, "https://a.test/w.js"));
    assert_true(url("default-src 'none'", CSPM_FORM, "https://b.test/post"));      /* never falls back */
    assert_true(url("default-src 'none'", CSPM_BASE, "https://b.test/"));
    assert_false(url("img-src *, img-src 'self'", CSPM_IMG, "https://b.test/i.png"));
    assert_false(url("img-src 'none'; img-src *", CSPM_IMG, "https://b.test/i.png"));
}

static void test_sources(void **state) {
    (void)state;
#define S(src, u) url("img-src " src, CSPM_IMG, u)
    assert_true(S("'self'", "https://A.test:443/i"));
    assert_false(S("'self'", "https://a.test:8443/i"));
    assert_false(S("'self'", "http://a.test/i"));
    assert_true(S("https:", "https://any.test/i"));
    assert_false(S("https:", "http://any.test/i"));
    assert_true(S("http:", "https://any.test/i"));
    assert_true(S("b.test", "https://b.test/i"));
    assert_false(S("b.test", "https://b.test.evil/i"));
    assert_true(S("*.b.test", "https://x.y.b.test/i"));
    assert_false(S("*.b.test", "https://b.test/i"));
    assert_false(S("*.b.test", "https://xb.test/i"));
    assert_false(S("b.test", "https://b.test:8443/i"));
    assert_true(S("b.test:*", "https://b.test:8443/i"));
    assert_true(S("b.test:8443", "https://b.test:8443/i"));
    assert_true(S("https://b.test/img/", "https://b.test/img/a/b.png?q#f"));
    assert_false(S("https://b.test/img", "https://b.test/img/a"));
    assert_true(S("https://b.test/a%62", "https://b.test/ab"));
    assert_true(S("*", "https://any.test/i"));
    assert_false(S("*", "data:image/png;base64,AA=="));
    assert_true(S("data:", "data:image/png;base64,AA=="));
    assert_false(S("* data:", "blob:https://a.test/1"));
    assert_false(S("b.test", "https://b.test@evil.test/i"));
    assert_false(S("b.test", "nonsense"));
    assert_false(S("", "https://a.test/i"));
#undef S
    assert_true(url("connect-src 'self'", CSPM_CONNECT, "wss://a.test/s"));
    assert_true(cspm_url_ok("img-src b.test/x/", CSPM_IMG, "https://b.test/y", PAGE, NULL, 1));
    assert_false(cspm_url_ok("img-src b.test/x/", CSPM_IMG, "https://c.test/x/", PAGE, NULL, 1));
}

static void test_nonce_and_strict_dynamic(void **state) {
    (void)state;
    const cspm_asker n = { "Ab1", 0 }, wrong = { "ab1", 0 }, ins = { NULL, 1 };
    static const char P[] = "script-src 'nonce-Ab1' 'strict-dynamic' https:";
    assert_true(cspm_url_ok(P, CSPM_SCRIPT, "https://b.test/x.js", PAGE, &n, 0));
    assert_false(cspm_url_ok(P, CSPM_SCRIPT, "https://b.test/x.js", PAGE, &wrong, 0));
    assert_false(cspm_url_ok(P, CSPM_SCRIPT, "https://b.test/x.js", PAGE, NULL, 0));   /* https: no longer counts */
    assert_true(cspm_url_ok(P, CSPM_SCRIPT, "https://b.test/x.js", PAGE, &ins, 0));
    assert_false(cspm_url_ok("script-src 'nonce-Ab1'", CSPM_SCRIPT, "https://b.test/x.js", PAGE, &ins, 0));
    assert_false(cspm_url_ok("img-src 'nonce-Ab1'", CSPM_IMG, "https://b.test/x", PAGE, &n, 0));
}

static void test_worker_strict_dynamic(void **state) {
    (void)state;
    static const char P[] = "script-src 'nonce-Ab1' 'strict-dynamic' https:";
    assert_true(url(P, CSPM_WORKER, "https://www.google.com/recaptcha/api2/webworker.js?hl=en"));
    assert_true(url("script-src 'strict-dynamic'", CSPM_WORKER, "https://b.test/w.js"));   /* as Chrome: no nonce needed */
    assert_true(url("script-src 'nonce-Ab1'; worker-src 'strict-dynamic'", CSPM_WORKER, "https://b.test/w.js"));
    assert_false(url("script-src 'nonce-Ab1' 'strict-dynamic'; worker-src 'none'", CSPM_WORKER, "https://b.test/w.js"));
    assert_false(url("script-src 'nonce-Ab1' 'strict-dynamic'; child-src 'none'", CSPM_WORKER, "https://b.test/w.js"));
    assert_false(url("script-src 'nonce-Ab1'", CSPM_WORKER, "https://b.test/w.js"));
    assert_true(url("worker-src 'self'", CSPM_WORKER, "https://a.test/w.js"));
    assert_false(url("worker-src 'self'", CSPM_WORKER, "https://b.test/w.js"));
}

static void test_inline(void **state) {
    (void)state;
    const cspm_asker n = { "k", 0 }, empty = { "", 0 }, ins = { NULL, 1 };
#define I(p, w) cspm_inline_ok(p, CSPM_SCRIPT, "alert(1)", 8, w)
    assert_false(I("script-src 'self'", NULL));
    assert_true(I("script-src 'unsafe-inline'", NULL));
    assert_false(I("script-src 'unsafe-inline' 'nonce-k'", NULL));
    assert_true(I("script-src 'unsafe-inline' 'nonce-k'", &n));
    assert_false(I("script-src 'nonce-'", &empty));
    /* printf 'alert(1)' | openssl dgst -sha256 -binary | base64 */
    assert_true(I("script-src 'sha256-bhHHL3z2vDgxUt0W3dWQOrprscmda2Y5pLsLg4GF+pI='", NULL));
    assert_true(I("script-src 'sha256-bhHHL3z2vDgxUt0W3dWQOrprscmda2Y5pLsLg4GF-pI'", NULL));
    assert_false(I("script-src 'sha256-bhHHL3z2vDgxUt0W3dWQOrprscmda2Y5pLsLg4GF+pA='", NULL));
    assert_false(I("script-src 'sha256-bhHH'", NULL));
    assert_true(I("script-src 'strict-dynamic' 'nonce-z'", &ins));
    assert_true(I("script-src-elem 'unsafe-inline'; script-src 'none'", NULL));
#undef I
    assert_false(cspm_inline_ok("style-src 'self'", CSPM_STYLE, "a{}", 3, NULL));
    assert_true(cspm_inline_ok("script-src 'none'", CSPM_STYLE, "a{}", 3, NULL));
    assert_false(cspm_inline_ok(NULL, CSPM_IMG, "", 0, NULL));
}

static void test_eval(void **state) {
    (void)state;
    assert_false(cspm_eval_ok("script-src 'self'"));
    assert_false(cspm_eval_ok("default-src https:"));
    assert_true(cspm_eval_ok("script-src 'unsafe-eval'; default-src 'none'"));
    assert_false(cspm_eval_ok("script-src 'wasm-unsafe-eval'"));
    assert_true(cspm_wasm_ok("script-src 'wasm-unsafe-eval'"));
    assert_true(cspm_eval_ok("script-src-elem 'none'"));
}

static void test_headers(void **state) {
    (void)state;
    int bad = 7;
    assert_null(cspm_from_headers(NULL, &bad));
    assert_int_equal(bad, 0);
    assert_null(cspm_from_headers("a: b\ncontent-security-policy-report-only: default-src 'none'\n", &bad));
    char *l = cspm_from_headers("Content-Security-Policy: img-src 'self'\r\nx: y\ncontent-security-policy: script-src *\n", &bad);
    assert_non_null(l);
    assert_false(url(l, CSPM_IMG, "https://b.test/i"));
    assert_true(url(l, CSPM_SCRIPT, "https://b.test/i"));
    assert_false(cspm_eval_ok(l));
    free(l);
    const size_t n = CSPM_LIST_MAX + 64;
    char *big = (char *)malloc(n + 1);
    assert_non_null(big);
    memset(big, 'a', n);
    memcpy(big, "content-security-policy: img-src ", 33);
    big[n] = '\0';
    l = cspm_from_headers(big, &bad);
    free(big);
    assert_non_null(l);
    assert_false(url(l, CSPM_SCRIPT, "https://a.test/i"));      /* too long to judge: shut */
    free(l);
}

static void test_style_attribute(void **state) {
    (void)state;
#define A(l) cspm_style_attr_ok(l, "color:red", 9)
    assert_true(A(NULL) && A("img-src 'none'") && A("style-src 'unsafe-inline'"));
    assert_false(A("style-src 'self'"));
    assert_false(A("default-src 'self'"));
    assert_false(A("style-src 'unsafe-inline' 'nonce-x'"));
    assert_true(A("style-src 'none'; style-src-attr 'unsafe-inline'"));
    assert_false(A("style-src 'unsafe-inline', style-src 'self'"));
#undef A
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_no_policy_admits), cmocka_unit_test(test_fallback_chain), cmocka_unit_test(test_sources),
        cmocka_unit_test(test_nonce_and_strict_dynamic), cmocka_unit_test(test_worker_strict_dynamic), cmocka_unit_test(test_inline), cmocka_unit_test(test_eval),
        cmocka_unit_test(test_headers), cmocka_unit_test(test_style_attribute),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
