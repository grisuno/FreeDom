/* Suite for ext_menu (spec/ext_menu.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdlib.h>
#include <string.h>

#include "ext_menu.h"

static const char *run(xu_menu *m, char op, const char *json) {
    jsl_doc *d = jsl_parse(json, strlen(json), 0);
    assert_non_null(d);
    int r = jsl_root(d), a0 = jsl_at(d, r, 0);
    const char *why = NULL;
    int rc = op == 'c' ? xu_create(m, d, a0, &why) : op == 'u' ? xu_update(m, d, a0, jsl_at(d, r, 1), &why)
                                                   : xu_remove(m, d, a0, &why);
    jsl_free(d);
    assert_int_equal(rc == 0, why == NULL);
    return why;
}
#define OK(op, json) assert_null(run(m, op, json))
#define NO(op, json) assert_non_null(run(m, op, json))

/* The labels a click shows, "|" between rows, ">" per level, "-" a separator, "*" checked. */
static const char *seen(const xu_menu *m, xu_ctx c) {
    static char out[1024];
    xu_row r[16];
    size_t n = xu_rows(m, &c, r, 16), k = 0;
    out[0] = '\0';
    for (size_t i = 0; i < n; ++i) {
        if (i) out[k++] = '|';
        for (int d = 0; d < r[i].depth; ++d) out[k++] = '>';
        if (r[i].type == XU_SEPARATOR) out[k++] = '-';
        if (r[i].checked) out[k++] = '*';
        out[k] = '\0';
        strcat(out, r[i].label);
        k = strlen(out);
    }
    return out;
}
#define PAGE "https://example.org/a"

static void test_contexts(void **state) {
    (void)state;
    xu_menu *m = xu_new();
    OK('c', "[{\"id\":\"p\",\"title\":\"Page\"}]");
    OK('c', "[{\"id\":\"l\",\"title\":\"&Link\",\"contexts\":[\"link\"]}]");
    OK('c', "[{\"id\":\"s\",\"title\":\"Find %s && more\",\"contexts\":[\"selection\"]}]");
    OK('c', "[{\"id\":7,\"title\":\"Any\",\"contexts\":[\"all\"]}]");
    OK('c', "[{\"id\":\"b\",\"title\":\"Button\",\"contexts\":[\"browser_action\"]}]");
    assert_string_equal(seen(m, (xu_ctx){ .page_url = PAGE }), "Page|Any");
    OK('u', "[\"p\",{\"checked\":true}]");   /* a normal item has no mark to show */
    assert_string_equal(seen(m, (xu_ctx){ .page_url = PAGE }), "Page|Any");
    assert_string_equal(seen(m, (xu_ctx){ .on = XU_LINK, .page_url = PAGE, .link_url = "https://a.com/" }), "Link|Any");
    assert_string_equal(seen(m, (xu_ctx){ .on = XU_SELECTION, .selection = "a\ncat" }), "Find a cat & more|Any");
    assert_string_equal(seen(m, (xu_ctx){ .on = XU_ACTION }), "Button");
    xu_free(m);
}

/* An item with children on show opens a level: it is not itself chosen. */
static void test_click_on_a_parent(void **state) {
    (void)state;
    xu_menu *m = xu_new();
    OK('c', "[{\"id\":\"q\",\"title\":\"Up\",\"type\":\"checkbox\",\"contexts\":[\"page\",\"link\"]}]");
    OK('c', "[{\"id\":\"r\",\"title\":\"Kid\",\"parentId\":\"q\"}]");
    assert_null(xu_click(m, "\"q\"", &(xu_ctx){ .page_url = PAGE }));
    assert_string_equal(seen(m, (xu_ctx){ .page_url = PAGE }), "Up|>Kid");
    char *info = xu_click(m, "\"q\"", &(xu_ctx){ .on = XU_LINK, .page_url = PAGE });
    assert_non_null(info);     /* on a link the child is not on show */
    free(info);
    xu_free(m);
}

static void test_ids(void **state) {
    (void)state;
    xu_menu *m = xu_new();
    char big[400];
    memset(big, '9', sizeof big);
    memcpy(big, "[{\"title\":\"a\",\"id\":", 19);
    memcpy(big + sizeof big - 3, "}]", 3);
    NO('c', big);
    OK('c', "[{\"id\":\"null\",\"title\":\"b\"}]");
    assert_string_equal(seen(m, (xu_ctx){ .page_url = PAGE }), "b");
    xu_free(m);
}

static void test_patterns_and_flags(void **state) {
    (void)state;
    xu_menu *m = xu_new();
    OK('c', "[{\"id\":\"t\",\"title\":\"T\",\"contexts\":[\"link\",\"image\"],\"targetUrlPatterns\":[\"*://*.example.com/*\"]}]");
    OK('c', "[{\"id\":\"d\",\"title\":\"D\",\"contexts\":[\"all\"],\"documentUrlPatterns\":[\"https://example.org/*\"]}]");
    OK('c', "[{\"id\":\"off\",\"title\":\"Off\",\"contexts\":[\"all\"],\"enabled\":false}]");
    xu_ctx c = { .on = XU_LINK, .page_url = PAGE, .link_url = "https://www.example.com/x" };
    assert_string_equal(seen(m, c), "T|D|Off");
    assert_null(xu_click(m, "\"off\"", &c));
    c.link_url = "https://other.net/";
    assert_string_equal(seen(m, c), "D|Off");
    assert_null(xu_click(m, "\"t\"", &c));
    c.src_url = "https://img.example.com/a.png";
    c.page_url = "https://else.org/";
    assert_string_equal(seen(m, c), "T|Off");
    OK('u', "[\"off\",{\"visible\":false}]");
    OK('u', "[\"t\",{\"title\":\"New\"}]");
    assert_string_equal(seen(m, c), "New");
    xu_free(m);
}

static void test_tree_and_separators(void **state) {
    (void)state;
    xu_menu *m = xu_new();
    OK('c', "[{\"id\":\"s0\",\"type\":\"separator\"}]");
    OK('c', "[{\"id\":\"a\",\"title\":\"A\"}]");
    OK('c', "[{\"id\":\"s1\",\"type\":\"separator\"}]");
    OK('c', "[{\"id\":\"s2\",\"type\":\"separator\"}]");
    OK('c', "[{\"id\":\"b\",\"title\":\"B\"}]");
    OK('c', "[{\"id\":\"a1\",\"title\":\"A1\",\"parentId\":\"a\"}]");
    OK('c', "[{\"id\":\"a2\",\"title\":\"A2\",\"parentId\":\"a1\"}]");
    OK('c', "[{\"id\":\"s3\",\"type\":\"separator\"}]");
    xu_ctx c = { .page_url = PAGE };
    assert_string_equal(seen(m, c), "A|>A1|>>A2|-|B");
    xu_row r[16];
    assert_int_equal(xu_rows(m, &c, r, 16), 5);
    assert_int_equal(r[0].group, 1);
    assert_int_equal(r[2].group, 0);
    assert_int_equal(xu_rows(m, &c, r, 3), 3);
    NO('u', "[\"a\",{\"parentId\":\"a2\"}]");                 /* its own descendant */
    NO('c', "[{\"id\":\"x\",\"title\":\"X\",\"parentId\":\"s1\"}]");
    NO('c', "[{\"id\":\"x\",\"title\":\"X\",\"parentId\":\"none\"}]");
    OK('u', "[\"a\",{\"parentId\":\"b\"}]");                  /* now after its child in the list */
    assert_string_equal(seen(m, c), "B|>A|>>A1|>>>A2");
    char *img = xu_dump(m);
    xu_menu *n = xu_restore(img, strlen(img));
    assert_non_null(n);
    assert_string_equal(seen(n, c), "B|>A|>>A1|>>>A2");
    xu_free(n);
    free(img);
    OK('r', "[\"a\"]");
    assert_string_equal(seen(m, c), "B");
    NO('r', "[\"a1\"]");
    xu_free(m);
}

static void test_choices_and_info(void **state) {
    (void)state;
    xu_menu *m = xu_new();
    OK('c', "[{\"id\":1,\"title\":\"One\",\"type\":\"radio\",\"checked\":true}]");
    OK('c', "[{\"id\":2,\"title\":\"Two\",\"type\":\"radio\"}]");
    OK('c', "[{\"id\":3,\"title\":\"Three\",\"type\":\"checkbox\"}]");
    OK('c', "[{\"id\":4,\"title\":\"Four\",\"type\":\"radio\",\"checked\":true}]");
    xu_ctx c = { .page_url = PAGE, .selection = "a\"b" };
    char *i = xu_click(m, "2", &c);
    assert_string_equal(i, "{\"menuItemId\":2,\"editable\":false,\"frameId\":0,\"pageUrl\":\"" PAGE "\",\"selectionText\":\"a\\\"b\",\"checked\":true,\"wasChecked\":false}");
    free(i);
    free(xu_click(m, "3", &c));
    assert_string_equal(seen(m, c), "One|*Two|*Three|*Four");
    free(xu_click(m, "3", &c));
    assert_string_equal(seen(m, c), "One|*Two|Three|*Four");
    assert_null(xu_click(m, "\"2\"", &c));                    /* text is another id than the number */
    xu_free(m);
}

static void test_errors_change_nothing(void **state) {
    (void)state;
    xu_menu *m = xu_new();
    OK('c', "[{\"id\":\"a\",\"title\":\"A\"}]");
    NO('c', "[{\"id\":\"a\",\"title\":\"Again\"}]");
    NO('c', "[{\"id\":\"b\"}]");
    NO('c', "[{\"title\":\"no id\"}]");
    NO('c', "[{\"id\":\"b\",\"title\":\"B\",\"contexts\":[\"nowhere\"]}]");
    NO('c', "[{\"id\":\"b\",\"title\":\"B\",\"type\":\"button\"}]");
    NO('c', "[{\"id\":\"b\",\"title\":\"B\",\"enabled\":1}]");
    NO('c', "[3]");
    NO('u', "[\"a\",{\"title\":\"Z\",\"contexts\":[]}]");
    NO('u', "[\"b\",{\"title\":\"Z\"}]");
    assert_string_equal(seen(m, (xu_ctx){ .page_url = PAGE }), "A");
    assert_null(xu_restore("[{\"id\":\"a\"}]", 12));
    xu_clear(m);
    assert_null(xu_dump(m));
    assert_int_equal(xu_rows(NULL, &(xu_ctx){ 0 }, NULL, 0), 0);
    xu_free(m);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_contexts),
        cmocka_unit_test(test_click_on_a_parent),
        cmocka_unit_test(test_ids),
        cmocka_unit_test(test_patterns_and_flags),
        cmocka_unit_test(test_tree_and_separators),
        cmocka_unit_test(test_choices_and_info),
        cmocka_unit_test(test_errors_change_nothing),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
