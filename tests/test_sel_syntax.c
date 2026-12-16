/* sel_syntax: selector strings Firefox 153 rejects with SyntaxError (spec/sel_syntax.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <string.h>
#include <cmocka.h>
#include "sel_syntax.h"

static int V(const char *s) { return sx_valid(s, strlen(s)); }

static void test_empty_list_items(void **st) {
    (void)st;
    const char *bad[] = { "", " ", "a,", ",a", "a,,b", "a, ,b" };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; i++) assert_int_equal(V(bad[i]), 0);
    assert_int_equal(V("a, b"), 1);
    assert_int_equal(V(" a ,b "), 1);
}

static void test_combinators(void **st) {
    (void)st;
    const char *bad[] = { ">a", "p >", "p ~ ", "p + + q", "+", "p >> q", "a ,> b" };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; i++) assert_int_equal(V(bad[i]), 0);
    const char *ok[] = { "p > q", "p>q", "p ~ q", "p + q", "p q", "p\tq", "p /* c */ > q" };
    for (size_t i = 0; i < sizeof ok / sizeof ok[0]; i++) assert_int_equal(V(ok[i]), 1);
}

static void test_simple_selectors(void **st) {
    (void)st;
    const char *bad[] = { "#", ".", "p..b", "#1", ".2x", "p!", "@", "p(", "p)", "a$" };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; i++) assert_int_equal(V(bad[i]), 0);
    const char *ok[] = { "*", "*|p", "|p", "ns|*", "#a", ".b-c", "-x", "--y", "_z", "a\\:b", "\xc3\xb1",
                         "#\\31 x", "p.a#b.c" };
    for (size_t i = 0; i < sizeof ok / sizeof ok[0]; i++) assert_int_equal(V(ok[i]), 1);
}

static void test_attributes(void **st) {
    (void)st;
    const char *bad[] = { "[", "p[", "[=a]", "[a=b c]", "[a=]", "[a b]", "[a==b]", "]" };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; i++) assert_int_equal(V(bad[i]), 0);
    const char *ok[] = { "[a]", "[a=b]", "[a=\"b c\"]", "[a='b']", "[a~=b]", "[a|=b]", "[a^=b]", "[a$=b]",
                         "[a*=b]", "[a=b i]", "[a=\"b\" s]", "[ a = b ]", "[id=\"a]", "[ns|a]", "[*|a]", "[a" };
    for (size_t i = 0; i < sizeof ok / sizeof ok[0]; i++) assert_int_equal(V(ok[i]), 1);
}

static void test_pseudos(void **st) {
    (void)st;
    const char *bad[] = { "p:nth-child(", "p:nth-child()", "p:", "p::", "p:(a)", "p:not()" };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; i++) assert_int_equal(V(bad[i]), 0);
    const char *ok[] = { "p:is(", "p:where()", "p:not(.c)", "p:has(> b)", "p::before", ":hover", ":foo",
                         "p:nth-child(2n+1)", "p:lang(en)", "p:is(a, (b))", "a:not(:is(b,c))" };
    for (size_t i = 0; i < sizeof ok / sizeof ok[0]; i++) assert_int_equal(V(ok[i]), 1);
}

static void test_bounds(void **st) {
    (void)st;
    char deep[4 * (SX_MAX_DEPTH + 4) + 8];
    size_t n = 0;
    deep[n++] = 'p';
    for (int i = 0; i < SX_MAX_DEPTH + 4; i++) { memcpy(deep + n, ":is(", 4); n += 4; }
    assert_int_equal(sx_valid(deep, n), 0);
    assert_int_equal(sx_valid("p[a]", 2), 0);      /* reads only s[0,n): "p[" */
    assert_int_equal(sx_valid(NULL, 0), 0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_empty_list_items),
        cmocka_unit_test(test_combinators),
        cmocka_unit_test(test_simple_selectors),
        cmocka_unit_test(test_attributes),
        cmocka_unit_test(test_pseudos),
        cmocka_unit_test(test_bounds),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
