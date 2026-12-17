#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "ext_msg.h"

static void test_parse_and_format(void **state) {
    (void)state;
    xm_parsed p;
    assert_int_equal(xm_parse("m\t12\t{\"a\":1}", 12, &p), 0);
    assert_int_equal(p.kind, 'm');
    assert_true(p.n == 12);
    assert_int_equal(p.json_len, 7);
    assert_memory_equal(p.json, "{\"a\":1}", 7);
    assert_int_equal(xm_parse("t\t3\t9\t\"x\"", 9, &p), 0);
    assert_memory_equal(p.json, "9\t\"x\"", 5);
    assert_int_equal(xm_parse("q\t1\t1", 5, &p), -1);            /* unknown kind */
    assert_int_equal(xm_parse("m\t\t1", 4, &p), -1);             /* no id */
    assert_int_equal(xm_parse("m\t01\t1", 6, &p), -1);           /* leading zero */
    assert_int_equal(xm_parse("m\t0\t1", 5, &p), 0);
    assert_int_equal(xm_parse("m\t1x\t1", 6, &p), -1);
    assert_int_equal(xm_parse("m\t1\t", 4, &p), -1);             /* empty json */
    assert_int_equal(xm_parse("m\t9007199254740992\t1", 20, &p), -1);   /* past 2^53-1 */
    assert_int_equal(xm_parse("m\t9007199254740991\t1", 20, &p), 0);
    assert_int_equal(xm_parse(NULL, 5, &p), -1);
    char out[32];
    assert_int_equal(xm_format('r', 7, "[1]", 3, out, sizeof out), 7);
    assert_string_equal(out, "r\t7\t[1]");
    assert_int_equal(xm_format('r', 7, "[1]", 3, out, 7), 0);   /* no room for the NUL */
    assert_int_equal(xm_format('z', 7, "[1]", 3, out, sizeof out), 0);
    assert_int_equal(xm_parse("r\t7\t[1]", 7, &p), 0);
}

static void test_router(void **state) {
    (void)state;
    xm_router x;
    xm_init(&x);
    uint64_t a = xm_open(&x, XM_TO_BG, 5, XM_BG_UID, 41, 2);
    uint64_t b = xm_open(&x, XM_TO_TAB, XM_BG_UID, 5, 9, 2);
    assert_true(a > 0 && b > 0 && a != b);
    assert_int_equal(xm_open(&x, XM_TO_BG, 5, 6, 1, 2), 0);           /* a bg request has no window */
    assert_int_equal(xm_open(&x, XM_TO_TAB, 5, 6, 1, 2), 0);          /* only the bg asks a tab */
    assert_int_equal(xm_open(&x, XM_TO_BG, XM_BG_UID, XM_BG_UID, 1, 2), 0);
    xm_req q;
    assert_int_equal(xm_close(&x, a, XM_BG_UID, 3, &q), -1);         /* another extension's bg */
    assert_int_equal(xm_close(&x, a, 5, 2, &q), -1);                 /* the asker cannot answer itself */
    assert_int_equal(xm_close(&x, a, XM_BG_UID, 2, &q), 0);
    assert_true(q.local == 41 && q.from_uid == 5);
    assert_int_equal(xm_close(&x, a, XM_BG_UID, 2, &q), -1);         /* answered once */
    assert_int_equal(xm_close(&x, b, 6, 2, &q), -1);                 /* another tab */
    assert_int_equal(xm_live(&x), 1);
    /* the tab that owed b goes away: the bg is told */
    xm_req g[4];
    assert_int_equal(xm_gone(&x, 5, g, 4), 1);
    assert_true(g[0].id == b && g[0].from_uid == XM_BG_UID);
    assert_int_equal(xm_live(&x), 0);
    /* a tab that only asked goes away: nothing to tell */
    uint64_t c = xm_open(&x, XM_TO_BG, 8, XM_BG_UID, 1, 0);
    assert_true(c > 0);
    assert_int_equal(xm_gone(&x, 8, g, 4), 0);
    assert_int_equal(xm_live(&x), 0);
    /* the bg goes away: its pending askers are told */
    c = xm_open(&x, XM_TO_BG, 8, XM_BG_UID, 1, 0);
    uint64_t d = xm_open(&x, XM_TO_BG, 9, XM_BG_UID, 2, 1);
    assert_int_equal(xm_bg_gone(&x, 0, g, 4), 1);
    assert_true(g[0].id == c);
    assert_int_equal(xm_live(&x), 1);
    assert_int_equal(xm_close(&x, d, XM_BG_UID, 1, NULL), 0);
}

static void test_capacity(void **state) {
    (void)state;
    xm_router x;
    xm_init(&x);
    for (unsigned i = 0; i < XM_MAX_PENDING; ++i) assert_true(xm_open(&x, XM_TO_BG, 1, 0, i, 0) > 0);
    assert_int_equal(xm_open(&x, XM_TO_BG, 1, 0, 7, 0), 0);
    assert_int_equal(xm_live(&x), XM_MAX_PENDING);
    assert_int_equal(xm_close(&x, 3, XM_BG_UID, 0, NULL), 0);
    assert_true(xm_open(&x, XM_TO_BG, 1, 0, 7, 0) == XM_MAX_PENDING + 1);   /* ids are never reused */
    assert_int_equal(xm_close(&x, 3, XM_BG_UID, 0, NULL), -1);
    assert_int_equal(xm_open(NULL, XM_TO_BG, 1, 0, 7, 0), 0);
    assert_int_equal(xm_open(&x, (xm_dir)9, 1, 0, 7, 0), 0);
}

static void test_round_trips(void **state) {
    (void)state;
    xm_router x;
    xm_init(&x);
    xm_sender s = { 7, 7, "https://a.test/p?q=\"1\"", "https://a.test/p?q=\"1\"", 0 };
    xm_delivery d;
    /* content -> bg, with the sender the parent knows */
    const char m1[] = "m\t3\t{\"q\":1}";
    assert_int_equal(xm_from_window(&x, &s, 2, m1, sizeof m1 - 1, &d), 1);
    assert_true(d.to_bg && d.ext == 2);
    assert_string_equal(d.data, "m\t1\t{\"url\":\"https://a.test/p?q=\\\"1\\\"\",\"tab\":{\"id\":7,"
                        "\"url\":\"https://a.test/p?q=\\\"1\\\"\"},\"frameId\":0}\t{\"q\":1}");
    xm_delivery_free(&d);
    /* the bg answers parent id 1: the window gets its own id 3 back */
    assert_int_equal(xm_from_bg(&x, 3, "r\t1\t5", 5, &d), 0);     /* another extension's bg */
    assert_int_equal(xm_from_bg(&x, 2, "r\t1\t5", 5, &d), 1);
    assert_true(!d.to_bg && d.uid == 7);
    assert_string_equal(d.data, "r\t3\t5");
    xm_delivery_free(&d);
    assert_int_equal(xm_from_bg(&x, 2, "r\t1\t5", 5, &d), 0);     /* only once */
    /* a window cannot answer a bg request it was not asked, nor send bg-only kinds */
    assert_int_equal(xm_from_window(&x, &s, 2, "r\t1\t5", 5, &d), 0);
    assert_int_equal(xm_from_window(&x, &s, 2, "R\t1\t5", 5, &d), 0);
    /* bg -> tab 7 and the answer back */
    const char t1[] = "t\t9\t7\t\"hi\"";
    assert_int_equal(xm_from_bg(&x, 2, t1, sizeof t1 - 1, &d), 1);
    assert_true(!d.to_bg && d.uid == 7);
    assert_string_equal(d.data, "t\t2\t\"hi\"");
    xm_delivery_free(&d);
    xm_sender other = { 8, 8, "https://b.test/", "https://b.test/", 0 };
    assert_int_equal(xm_from_window(&x, &other, 2, "R\t2\t1", 5, &d), 0);   /* not the tab asked */
    assert_int_equal(xm_from_window(&x, &s, 2, "R\t2\t1", 5, &d), 1);
    assert_true(d.to_bg);
    assert_string_equal(d.data, "r\t9\t1");
    xm_delivery_free(&d);
    /* a malformed tab id is answered "no receiver" to the bg */
    assert_int_equal(xm_from_bg(&x, 2, "t\t4\tx\t1", 8, &d), 1);
    assert_true(d.to_bg);
    assert_string_equal(d.data, "x\t4\t0");
    xm_delivery_free(&d);
    /* a tab that owes an answer goes away: the bg hears "x" */
    assert_int_equal(xm_from_bg(&x, 2, t1, sizeof t1 - 1, &d), 1);
    xm_delivery_free(&d);
    xm_req g[2];
    assert_int_equal(xm_gone(&x, 7, g, 2), 1);
    assert_int_equal(xm_notice(&g[0], &d), 1);
    assert_true(d.to_bg);
    assert_string_equal(d.data, "x\t9\t0");
    xm_delivery_free(&d);
    assert_int_equal(xm_live(&x), 0);
    assert_int_equal(xm_from_window(&x, NULL, 2, m1, sizeof m1 - 1, &d), 0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_parse_and_format),
        cmocka_unit_test(test_router),
        cmocka_unit_test(test_capacity),
        cmocka_unit_test(test_round_trips),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
