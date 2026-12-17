/*
 * TDD suite for json_lite (spec/webext.md section 3).
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "json_lite.h"

static jsl_doc *P(const char *s, unsigned flags) { return jsl_parse(s, strlen(s), flags); }

static void test_scalars_and_containers(void **state) {
    (void)state;
    jsl_doc *d = P(" {\"a\": [1, -2.5e1, true, false, null], \"b\": \"x\", \"a\": \"last\"} ", 0);
    assert_non_null(d);
    int r = jsl_root(d);
    assert_int_equal(jsl_type_of(d, r), JSL_OBJECT);
    assert_int_equal(jsl_len(d, r), 3);
    assert_string_equal(jsl_get_str(d, r, "a"), "last");          /* the last duplicate wins */
    int arr = jsl_at(d, r, 0);
    assert_int_equal(jsl_type_of(d, arr), JSL_ARRAY);
    assert_int_equal(jsl_len(d, arr), 5);
    assert_true(jsl_num(d, jsl_at(d, arr, 1)) == -25.0);
    assert_int_equal(jsl_type_of(d, jsl_at(d, arr, 2)), JSL_TRUE);
    assert_int_equal(jsl_type_of(d, jsl_at(d, arr, 4)), JSL_NULL);
    assert_int_equal(jsl_at(d, arr, 5), -1);
    size_t kl = 0;
    assert_string_equal(jsl_key_at(d, r, 1, &kl), "b");
    assert_int_equal(jsl_get(d, r, "zz"), -1);
    jsl_free(d);
}

static void test_string_escapes(void **state) {
    (void)state;
    jsl_doc *d = P("\"a\\n\\u00e9\\ud83d\\ude00\\ud800x\\/\"", 0);
    assert_non_null(d);
    size_t n = 0;
    const char *s = jsl_str(d, 0, &n);
    assert_string_equal(s, "a\n\xc3\xa9\xf0\x9f\x98\x80\xef\xbf\xbdx/");
    assert_int_equal(n, strlen(s));
    jsl_free(d);
}

static void test_rejects_malformed(void **state) {
    (void)state;
    const char *bad[] = { "", "{", "[1,]", "{\"a\":1,}", "01", "1.", "\"\x01\"", "tru",
                          "{} x", "{a:1}", "\"\\x\"", "[1 2]", "-", "1e", "\"\\u12\"" };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; ++i) assert_null(P(bad[i], 0));
    assert_null(P("// c\n{}", 0));                    /* comments only with the flag */
}

static void test_comments_flag(void **state) {
    (void)state;
    jsl_doc *d = P("// head\n{ /* x */ \"a\": 1 // tail\n}", JSL_COMMENTS);
    assert_non_null(d);
    assert_true(jsl_num(d, jsl_get(d, 0, "a")) == 1.0);
    jsl_free(d);
    assert_null(P("{ /* open", JSL_COMMENTS));
}

static void test_depth_bound(void **state) {
    (void)state;
    char deep[2 * JSL_MAX_DEPTH + 8];
    size_t k = 0;
    for (unsigned i = 0; i < JSL_MAX_DEPTH + 1; ++i) deep[k++] = '[';
    for (unsigned i = 0; i < JSL_MAX_DEPTH + 1; ++i) deep[k++] = ']';
    assert_null(jsl_parse(deep, k, 0));
    jsl_doc *ok = jsl_parse(deep + 1, k - 2, 0);   /* exactly the bound */
    assert_non_null(ok);
    jsl_free(ok);
}

static void test_write_is_canonical_and_js_safe(void **state) {
    (void)state;
    jsl_doc *d = P("{ \"k\" : [ 1 , 2.5 , \"</script>\\u2028\" , {} , [] ], \"t\": true }", 0);
    assert_non_null(d);
    size_t n = 0;
    char *w = jsl_write(d, 0, &n);
    assert_non_null(w);
    assert_string_equal(w, "{\"k\":[1,2.5,\"\\u003c/script>\\u2028\",{},[]],\"t\":true}");
    assert_int_equal(n, strlen(w));
    jsl_doc *again = jsl_parse(w, n, 0);              /* round trip */
    assert_non_null(again);
    jsl_free(again);
    free(w);
    jsl_free(d);
}

static void test_null_safety(void **state) {
    (void)state;
    assert_null(jsl_parse(NULL, 3, 0));
    assert_int_equal(jsl_root(NULL), -1);
    assert_int_equal(jsl_type_of(NULL, 0), JSL_NULL);
    assert_null(jsl_str(NULL, 0, NULL));
    assert_int_equal(jsl_len(NULL, 0), 0);
    assert_null(jsl_write(NULL, 0, NULL));
    jsl_free(NULL);
}

/* Rule files (spec/dnr.md) need more nodes than a manifest, and O(1) iteration. */
static void test_large_and_iteration(void **state) {
    (void)state;
    size_t n = 70000, cap = n * 2 + 2, k = 0;
    char *t = malloc(cap + 1);
    t[k++] = '[';
    for (size_t i = 0; i < n; ++i) { t[k++] = '1'; t[k++] = (i + 1 < n) ? ',' : ']'; }
    assert_null(jsl_parse(t, k, 0));                       /* over JSL_MAX_NODES */
    jsl_doc *d = jsl_parse(t, k, JSL_LARGE);
    assert_non_null(d);
    size_t cnt = 0;
    for (int c = jsl_first(d, jsl_root(d)); c >= 0; c = jsl_next(d, c)) ++cnt;
    assert_int_equal(cnt, n);
    assert_int_equal(jsl_first(d, jsl_first(d, jsl_root(d))), -1);   /* a number has no children */
    assert_int_equal(jsl_next(d, jsl_root(d)), -1);
    assert_int_equal(jsl_first(NULL, 0), -1);
    jsl_free(d);
    free(t);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_scalars_and_containers),
        cmocka_unit_test(test_string_escapes),
        cmocka_unit_test(test_rejects_malformed),
        cmocka_unit_test(test_comments_flag),
        cmocka_unit_test(test_depth_bound),
        cmocka_unit_test(test_write_is_canonical_and_js_safe),
        cmocka_unit_test(test_null_safety),
        cmocka_unit_test(test_large_and_iteration),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
