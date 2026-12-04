/* test_popup_link -- CMocka suite for the pure opener/popup registry (spec/popup_link.md). */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <cmocka.h>

#include "popup_link.h"
#include "frame_broker.h"

static void test_route_both_ways(void **state) {
    (void)state;
    pl_table t;
    pl_init(&t);
    assert_int_equal(pl_link(&t, 1, 2, 3), 0);
    uint32_t d = 0;
    char rel[PL_REL_MAX];
    assert_int_equal(pl_route(&t, 2, 0, &d, rel, sizeof rel), 0);
    assert_int_equal(d, 1);
    assert_string_equal(rel, "w3");
    assert_int_equal(pl_route(&t, 1, 3, &d, rel, sizeof rel), 0);
    assert_int_equal(d, 2);
    assert_string_equal(rel, "o");
    uint32_t o = 0; int tok = 0;
    assert_int_equal(pl_opener_of(&t, 2, &o, &tok), 1);
    assert_int_equal(o, 1);
    assert_int_equal(tok, 3);
    assert_int_equal(pl_popup_of(&t, 1, 3), 2);
}

static void test_unlinked_routes_fail(void **state) {
    (void)state;
    pl_table t;
    pl_init(&t);
    assert_int_equal(pl_link(&t, 1, 2, 3), 0);
    uint32_t d = 0;
    char rel[PL_REL_MAX];
    assert_int_equal(pl_route(&t, 1, 0, &d, rel, sizeof rel), -1);   /* the opener has no opener */
    assert_int_equal(pl_route(&t, 1, 4, &d, rel, sizeof rel), -1);   /* foreign token */
    assert_int_equal(pl_route(&t, 2, 3, &d, rel, sizeof rel), -1);   /* the popup opened nothing */
    assert_int_equal(pl_route(&t, 9, 0, &d, rel, sizeof rel), -1);
    assert_int_equal(pl_route(&t, 2, 0, &d, rel, 2), -1);            /* "w3" does not fit */
    assert_int_equal(pl_route(&t, 2, -1, &d, rel, sizeof rel), -1);
    assert_int_equal(pl_opener_of(&t, 1, NULL, NULL), 0);
}

static void test_link_rejects(void **state) {
    (void)state;
    pl_table t;
    pl_init(&t);
    assert_int_equal(pl_link(&t, 0, 2, 1), -1);
    assert_int_equal(pl_link(&t, 1, 0, 1), -1);
    assert_int_equal(pl_link(&t, 1, 1, 1), -1);
    assert_int_equal(pl_link(&t, 1, 2, 0), -1);
    assert_int_equal(pl_link(&t, 1, 2, PL_MAX_TOKEN + 1), -1);
    assert_int_equal(pl_link(&t, 1, 2, 1), 0);
    assert_int_equal(pl_link(&t, 3, 2, 1), -1);   /* a popup has one opener */
    assert_int_equal(pl_link(&t, 1, 4, 1), -1);   /* (opener, token) is unique */
    assert_int_equal(pl_link(&t, 1, 4, 2), 0);
    assert_int_equal(pl_link(&t, 4, 5, 1), 0);    /* a popup may open its own popup */
    for (uint32_t i = 0; i < PL_MAX_LINKS; ++i) (void)pl_link(&t, 100 + i, 200 + i, 1);
    assert_int_equal(pl_link(&t, 900, 901, 1), -1);   /* full */
}

static void test_gone_notifies_both_sides(void **state) {
    (void)state;
    pl_table t;
    pl_init(&t);
    assert_int_equal(pl_link(&t, 1, 2, 3), 0);
    assert_int_equal(pl_link(&t, 2, 5, 1), 0);   /* 2 is popup of 1 and opener of 5 */
    pl_note n[4];
    size_t k = pl_gone(&t, 2, n, 4);
    assert_int_equal(k, 2);
    int saw_opener = 0, saw_popup = 0;
    for (size_t i = 0; i < k; ++i) {
        if (n[i].dest == 1 && n[i].id == 3) saw_opener = 1;
        if (n[i].dest == 5 && n[i].id == 0) saw_popup = 1;
    }
    assert_true(saw_opener && saw_popup);
    uint32_t d;
    char rel[PL_REL_MAX];
    assert_int_equal(pl_route(&t, 1, 3, &d, rel, sizeof rel), -1);
    assert_int_equal(pl_route(&t, 5, 0, &d, rel, sizeof rel), -1);
    assert_int_equal(pl_gone(&t, 2, n, 4), 0);   /* idempotent */
    /* the slot is reusable after gone */
    assert_int_equal(pl_link(&t, 1, 7, 3), 0);
}

static void test_gone_cap_still_removes(void **state) {
    (void)state;
    pl_table t;
    pl_init(&t);
    for (int i = 1; i <= 5; ++i) assert_int_equal(pl_link(&t, 1, 10 + (uint32_t)i, i), 0);
    pl_note n[2];
    assert_int_equal(pl_gone(&t, 1, n, 2), 2);
    for (int i = 1; i <= 5; ++i) assert_int_equal(pl_opener_of(&t, 10 + (uint32_t)i, NULL, NULL), 0);
    assert_int_equal(pl_gone(&t, 1, NULL, 0), 0);
}

static void test_target_admits_shared_rule(void **state) {
    (void)state;
    assert_int_equal(fbk_target_admits("*", "https://a.com", "https://b.com"), 1);
    assert_int_equal(fbk_target_admits("/", "https://a.com", "https://a.com"), 1);
    assert_int_equal(fbk_target_admits("/", "https://a.com", "https://b.com"), 0);
    assert_int_equal(fbk_target_admits("https://B.com", "https://a.com", "https://b.com"), 1);
    assert_int_equal(fbk_target_admits("https://b.com/", "https://a.com", "https://b.com"), 1);
    /* HTML 9.4.3: targetOrigin is PARSED as a URL and its origin compared -- default port, path and
     * query do not matter (reCAPTCHA sends "https://www.google.com:443") */
    assert_int_equal(fbk_target_admits("https://b.com:443", "https://a.com", "https://b.com"), 1);
    assert_int_equal(fbk_target_admits("https://b.com/x?y#z", "https://a.com", "https://b.com"), 1);
    assert_int_equal(fbk_target_admits("https://b.com:8443", "https://a.com", "https://b.com"), 0);
    assert_int_equal(fbk_target_admits("https://b.com\\@c.com", "https://a.com", "https://c.com"), 0);
    assert_int_equal(fbk_target_admits("https://b.com.evil.com", "https://a.com", "https://b.com"), 0);
    assert_int_equal(fbk_target_admits("https://c.com", "https://a.com", "https://b.com"), 0);
    assert_int_equal(fbk_target_admits("https://b.com", "https://a.com", "null"), 0);
    assert_int_equal(fbk_target_admits(NULL, "https://a.com", "https://b.com"), 0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_route_both_ways),
        cmocka_unit_test(test_unlinked_routes_fail),
        cmocka_unit_test(test_link_rejects),
        cmocka_unit_test(test_gone_notifies_both_sides),
        cmocka_unit_test(test_gone_cap_still_removes),
        cmocka_unit_test(test_target_admits_shared_rule),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
