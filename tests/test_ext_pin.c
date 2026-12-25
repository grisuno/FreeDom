/* Suite for ext_pin (spec/ext_install.md, "Pin"). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdio.h>
#include <string.h>

#include "ext_pin.h"

#define A64 "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
#define B64 "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb"

static xpn_list L;
static char T[XPN_TEXT_MAX];

static void test_versions(void **s) {
    (void)s;
    assert_true(xpn_version_cmp("1.10", "1.9") > 0);
    assert_true(xpn_version_cmp("1.2", "1.2.1") < 0);
    assert_int_equal(xpn_version_cmp("1.2", "1.2.0"), 0);
    assert_int_equal(xpn_version_cmp("1.02", "1.2"), 0);
    assert_true(xpn_version_cmp("2", "99999999999999999999999.0") < 0);
    assert_int_equal(xpn_version_cmp(NULL, ""), 0);
}

static void test_judge(void **s) {
    (void)s;
    const xpn_rec had = { "u@x", "1.5", A64, "addons.mozilla.org" };
    char say[XPN_SAY_MAX];
    xpn_rec up = { "u@x", "1.6", B64, "addons.mozilla.org" };
    assert_int_equal(xpn_judge(&had, &up, 0, "tabs, storage", "storage, tabs"), 0);
    assert_int_equal(xpn_say(0, &had, &up, say), 0);
    xpn_rec same = had;
    snprintf(same.from, sizeof same.from, "evil.example");
    assert_int_equal(xpn_judge(&had, &same, 0, "", "tabs"), XPN_SAME);
    xpn_rec evil = { "u@x", "1.5", B64, "evil.example" };
    unsigned f = xpn_judge(&had, &evil, 0, "storage", "storage, <all_urls>");
    assert_int_equal(f, XPN_OTHER_SOURCE | XPN_REWRITTEN | XPN_ASKS_MORE);
    size_t n = xpn_say(f, &had, &evil, say);
    assert_int_equal(n, strlen(say));
    assert_non_null(strstr(say, "came from addons.mozilla.org and this one comes from evil.example"));
    evil.version[2] = '4';
    assert_int_equal(xpn_judge(&had, &evil, 1, "", ""), XPN_OLDER);      /* signed by its own key */
    assert_int_equal(xpn_judge(NULL, &evil, 0, "", ""), 0);
}

static void test_list_round_trip(void **s) {
    (void)s;
    static xpn_list back;
    memset(&L, 0, sizeof L);
    for (unsigned i = 0; i < XPN_MAX + 3; ++i) {
        xpn_rec r = { "", "1", A64, "" };
        snprintf(r.id, sizeof r.id, "ext%u@x", i);
        assert_int_equal(xpn_put(&L, &r), 0);
    }
    assert_int_equal(L.n, XPN_MAX);
    assert_null(xpn_find(&L, "ext2@x"));             /* the oldest ones left */
    xpn_rec r = { "ext9@x", "2", B64, "h" };
    assert_int_equal(xpn_put(&L, &r), 0);
    assert_int_equal(L.n, XPN_MAX);
    size_t n = xpn_write(&L, T, sizeof T);
    assert_int_not_equal(n, (size_t)-1);
    assert_int_equal(xpn_read(T, n, &back), 0);
    assert_int_equal(back.n, L.n);
    assert_string_equal(xpn_find(&back, "ext9@x")->version, "2");
    xpn_drop(&back, "ext9@x");
    assert_null(xpn_find(&back, "ext9@x"));
    assert_int_equal(xpn_write(&L, T, 40), (size_t)-1);
}

static void test_broken_lists(void **s) {
    (void)s;
    static const char *const bad[] = { "", "pins 2\n", "pins 1\na\t1\t" A64 "\th", "pins 1\na\t1\tzz\th\n", "pins 1\n\t1\t" A64 "\th\n",
                                       "pins 1\na\t1\t" A64 "\t\na\t1\t" A64 "\t\n" };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; ++i) {
        assert_int_equal(xpn_read(bad[i], strlen(bad[i]), &L), -1);
        assert_int_equal(L.n, 0);
    }
    assert_int_equal(xpn_read("pins 1\n", 7, &L), 0);
    xpn_rec r = { "a\tb", "1", A64, "" };
    assert_int_equal(xpn_put(&L, &r), -1);
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_versions), cmocka_unit_test(test_judge),
        cmocka_unit_test(test_list_round_trip), cmocka_unit_test(test_broken_lists),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
