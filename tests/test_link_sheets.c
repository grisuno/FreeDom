/* test_link_sheets -- spec/link_sheets.md. */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <string.h>
#include <cmocka.h>

#include "link_sheets.h"

static void test_classify(void **state) {
    (void)state;
    assert_int_equal(lks_classify("stylesheet", "a.css", NULL), LKS_SHEET);
    assert_int_equal(lks_classify(" Preload\tSTYLESHEET ", "a.css", NULL), LKS_SHEET);
    assert_int_equal(lks_classify("alternate stylesheet", "a.css", NULL), LKS_NONE);
    assert_int_equal(lks_classify("notstylesheet", "a.css", NULL), LKS_NONE);
    assert_int_equal(lks_classify("stylesheet", "", NULL), LKS_NONE);
    assert_int_equal(lks_classify("stylesheet", NULL, NULL), LKS_NONE);
    assert_int_equal(lks_classify(NULL, "a.css", NULL), LKS_NONE);
    assert_int_equal(lks_classify("preload", "a.css", "style"), LKS_PRELOAD_STYLE);
    assert_int_equal(lks_classify("preload", "a.js", "Script"), LKS_PRELOAD_SCRIPT);
    assert_int_equal(lks_classify("preload", "a.woff", "font"), LKS_NONE);
    assert_int_equal(lks_classify("icon", "a.ico", NULL), LKS_NONE);
}

/* Arrival order must not matter: the tree order is the cascade order. */
static void test_tree_order_and_stale_reply(void **state) {
    (void)state;
    lks_set *s = lks_new();
    lks_item it[2] = { { 7, LKS_SHEET, "https://h/a.css", NULL, 0 },
                       { 9, LKS_SHEET, "https://h/b.css", "print", 0 } };
    assert_int_equal(lks_sync(s, it, 2), 0);          /* nothing loaded: same (empty) text */
    uint32_t a = lks_take_new(s)->id, b = lks_take_new(s)->id;
    assert_null(lks_take_new(s));
    assert_int_equal(lks_deliver(s, b, "B", 1), 0);
    assert_int_equal(lks_deliver(s, a, "A", 1), 0);
    assert_int_equal(lks_deliver(s, a, "A2", 2), -1); /* answered already */
    assert_string_equal(lks_at(s, 0)->text, "A");
    assert_string_equal(lks_at(s, 1)->text, "B");
    assert_int_equal(lks_sync(s, it, 2), 0);          /* unchanged */

    /* b moves first: text kept, order changed */
    lks_item sw[2] = { it[1], it[0] };
    assert_int_equal(lks_sync(s, sw, 2), 1);
    assert_string_equal(lks_at(s, 0)->text, "B");
    assert_null(lks_take_new(s));

    sw[0].media = "all";
    assert_int_equal(lks_sync(s, sw, 2), 1);
    assert_string_equal(lks_at(s, 0)->media, "all");
    sw[1].disabled = 1;
    assert_int_equal(lks_sync(s, sw, 2), 1);
    assert_false(lks_applies(lks_at(s, 1)));
    sw[1].disabled = 0;
    assert_int_equal(lks_sync(s, sw, 2), 1);
    assert_true(lks_applies(lks_at(s, 1)));

    /* href changes while the old one is gone: a new request, the old id is dead */
    sw[1].url = "https://h/a2.css";
    assert_int_equal(lks_sync(s, sw, 2), 1);
    const lks_entry *n = lks_take_new(s);
    assert_non_null(n);
    assert_int_not_equal(n->id, a);
    uint32_t pend = n->id;
    assert_int_equal(lks_sync(s, sw, 1), 0);          /* removed while pending: no text lost */
    assert_int_equal(lks_deliver(s, pend, "late", 4), -1);
    assert_int_equal(lks_sync(s, NULL, 0), 1);
    assert_int_equal(lks_count(s), 0);
    lks_free(s);
}

static void test_kinds_failures_bounds(void **state) {
    (void)state;
    lks_set *s = lks_new();
    lks_item p = { 3, LKS_PRELOAD_STYLE, "https://h/a.css", NULL, 0 };
    assert_int_equal(lks_sync(s, &p, 1), 0);
    uint32_t id = lks_take_new(s)->id;
    assert_int_equal(lks_deliver(s, id, "A", 1), 0);
    assert_false(lks_applies(lks_at(s, 0)));          /* a preload styles nothing */
    p.kind = LKS_SHEET;                               /* rel flipped: loadCSS */
    assert_int_equal(lks_sync(s, &p, 1), 0);
    id = lks_take_new(s)->id;
    assert_int_equal(lks_deliver(s, id, NULL, 0), 0);
    assert_int_equal(lks_at(s, 0)->state, LKS_FAILED);
    assert_false(lks_applies(lks_at(s, 0)));

    lks_item many[LKS_MAX + 8];
    for (uint32_t i = 0; i < LKS_MAX + 8; ++i)
        many[i] = (lks_item){ i + 10, LKS_SHEET, "https://h/x.css", NULL, 0 };
    assert_int_equal(lks_sync(s, many, LKS_MAX + 8), 0);
    assert_int_equal(lks_count(s), LKS_MAX);

    assert_int_equal(lks_sync(NULL, many, 1), -1);
    assert_int_equal(lks_sync(s, NULL, 1), -1);
    assert_int_equal(lks_deliver(NULL, 1, "", 0), -1);
    assert_null(lks_take_new(NULL));
    assert_null(lks_at(s, LKS_MAX));
    assert_false(lks_applies(NULL));
    lks_free(s);
    lks_free(NULL);
}

static void test_source_and_replace(void **state) {
    (void)state;
    lks_set *s = lks_new();
    lks_item p = { 3, LKS_SHEET, "https://h/a.css", NULL, 0 };
    assert_int_equal(lks_sync(s, &p, 1), 0);
    uint32_t id = lks_take_new(s)->id;
    assert_int_equal(lks_keep_source(s, id, "a", 1), -1);     /* not loaded yet */
    assert_int_equal(lks_replace(s, id, "a", 1), -1);
    assert_int_equal(lks_deliver(s, id, "expanded", 8), 0);
    assert_int_equal(lks_keep_source(s, id, "own", 3), 0);
    assert_string_equal(lks_at(s, 0)->src, "own");
    assert_string_equal(lks_at(s, 0)->text, "expanded");
    assert_int_equal(lks_replace(s, id, "", 0), 0);
    assert_false(lks_applies(lks_at(s, 0)));
    assert_int_equal(lks_sync(s, &p, 1), 0);                  /* the same link keeps its source */
    assert_string_equal(lks_at(s, 0)->src, "own");
    assert_int_equal(lks_keep_source(s, id, NULL, 0), 0);
    assert_null(lks_at(s, 0)->src);
    assert_int_equal(lks_replace(s, id + 9, "x", 1), -1);
    lks_free(s);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_classify),
        cmocka_unit_test(test_tree_order_and_stale_reply),
        cmocka_unit_test(test_kinds_failures_bounds),
        cmocka_unit_test(test_source_and_replace),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
