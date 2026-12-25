/* Suite for about_page (spec/about_page.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <string.h>

#include "about_page.h"

static void test_names_and_aliases(void **state) {
    (void)state;
    assert_int_equal(ab_classify("about:blank", NULL), AB_BLANK);
    assert_int_equal(ab_classify("about:preferences", NULL), AB_PREFERENCES);
    assert_int_equal(ab_classify("about:settings", NULL), AB_PREFERENCES);
    assert_int_equal(ab_classify("about:config", NULL), AB_PREFERENCES);
    assert_int_equal(ab_classify("About:Preferences", NULL), AB_PREFERENCES);
    assert_int_equal(ab_classify("about:addons", NULL), AB_ADDONS);
    assert_string_equal(ab_canonical(AB_ADDONS), "about:addons");
    assert_int_equal(ab_classify("about:bookmarks", NULL), AB_BOOKMARKS);
    assert_int_equal(ab_classify("about:history", NULL), AB_BOOKMARKS);
}

static void test_rejects_loose_names(void **state) {
    (void)state;
    assert_int_equal(ab_classify(NULL, NULL), AB_NONE);
    assert_int_equal(ab_classify("", NULL), AB_NONE);
    assert_int_equal(ab_classify("about:", NULL), AB_NONE);
    assert_int_equal(ab_classify("about:prefs", NULL), AB_NONE);
    assert_int_equal(ab_classify("about:preferencesevil", NULL), AB_NONE);
    assert_int_equal(ab_classify("about:config/x", NULL), AB_NONE);
    assert_int_equal(ab_classify(" about:config", NULL), AB_NONE);
    assert_int_equal(ab_classify("javascript:alert(1)", NULL), AB_NONE);
    assert_int_equal(ab_classify("https://about:config", NULL), AB_NONE);
    assert_int_equal(ab_classify("aboutconfig", NULL), AB_NONE);
}

static void test_query_and_fragment(void **state) {
    (void)state;
    const char *q = (const char *)1;
    assert_int_equal(ab_classify("about:preferences", &q), AB_PREFERENCES);
    assert_null(q);
    assert_int_equal(ab_classify("about:preferences?cat=privacy#x", &q), AB_PREFERENCES);
    assert_non_null(q);
    assert_int_equal(ab_query_len(q), strlen("cat=privacy"));
    assert_memory_equal(q, "cat=privacy", ab_query_len(q));
    assert_int_equal(ab_classify("about:config#top", &q), AB_PREFERENCES);
    assert_null(q);
    assert_int_equal(ab_classify("about:config?", &q), AB_PREFERENCES);
    assert_non_null(q);
    assert_int_equal(ab_query_len(q), 0);
    assert_int_equal(ab_query_len(NULL), 0);
}

static void test_canonical(void **state) {
    (void)state;
    assert_string_equal(ab_canonical(AB_PREFERENCES), "about:preferences");
    assert_string_equal(ab_canonical(AB_BOOKMARKS), "about:bookmarks");
    assert_string_equal(ab_canonical(AB_BLANK), "about:blank");
    assert_null(ab_canonical(AB_NONE));
    assert_null(ab_canonical((ab_page)99));
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_names_and_aliases),
        cmocka_unit_test(test_rejects_loose_names),
        cmocka_unit_test(test_query_and_fragment),
        cmocka_unit_test(test_canonical),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
