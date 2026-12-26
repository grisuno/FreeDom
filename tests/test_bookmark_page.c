/* bookmark_page (bkp_): the manager and the star panel. spec/bookmarks.md 4, 5. */

#include <math.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <cmocka.h>

#include "bookmark_page.h"

static double seven(void *ctx, const char *s, size_t n, stp_font f) { (void)ctx; (void)s; (void)f; return 7.0 * (double)n; }

static stp_layout L;

static const stp_item *item(int act, bm_id arg) {
    int i = stp_find(&L, act, (int)arg);
    return i >= 0 ? &L.it[i] : NULL;
}

static bm_tree *sample(bm_id *f, bm_id *a, bm_id *b) {
    bm_tree *t = bm_new();
    assert_int_equal(bm_add(t, BM_ROOT, "News", NULL, 0, f), BM_OK);
    assert_int_equal(bm_add(t, *f, "", "https://a.test/", 0, a), BM_OK);
    assert_int_equal(bm_add(t, BM_ROOT, "B", "https://b.test/", 0, b), BM_OK);
    return t;
}

static void build(const bkp_state *s, double w, double scroll) { bkp_build(s, w, 700.0, scroll, seven, NULL, &L); }

static void test_folder_and_rows(void **s) {
    (void)s;
    bm_id f, a, b;
    bm_tree *t = sample(&f, &a, &b);
    bkp_state st = { .t = t, .folder = BM_ROOT };
    build(&st, 1000.0, 0.0);
    assert_non_null(item(BKP_ACT_OPEN, b));
    assert_string_equal(item(BKP_ACT_OPEN, b)->sub, "https://b.test/");
    assert_non_null(item(BKP_ACT_EDIT, b));
    assert_null(item(BKP_ACT_OPEN, a));
    assert_null(item(BKP_ACT_UNDO, 0));
    st.folder = f;
    build(&st, 1000.0, 0.0);
    assert_string_equal(item(BKP_ACT_OPEN, a)->label, "https://a.test/");      /* no name: its address */
    assert_non_null(item(BKP_ACT_FOLDER, BM_ROOT));
    assert_int_equal(bm_remove(t, f), BM_OK);                                    /* the folder on screen is gone */
    build(&st, 1000.0, 0.0);
    assert_non_null(item(BKP_ACT_OPEN, b));
    bm_free(t);
}

static void test_edit_move_import(void **s) {
    (void)s;
    bm_id f, a, b;
    bm_tree *t = sample(&f, &a, &b);
    bkp_state st = { .t = t, .folder = BM_ROOT, .editing = b };
    build(&st, 1000.0, 0.0);
    assert_non_null(item(BKP_ACT_FIELD, BKP_F_URL));
    assert_non_null(item(BKP_ACT_UP, 0));
    assert_null(item(BKP_ACT_DOWN, 0));
    st.editing = f;
    build(&st, 1000.0, 0.0);
    assert_null(item(BKP_ACT_FIELD, BKP_F_URL));
    st = (bkp_state){ .t = t, .folder = f, .moving = b };
    build(&st, 1000.0, 0.0);
    assert_non_null(item(BKP_ACT_MOVE_HERE, f));
    assert_null(item(BKP_ACT_REMOVE, a));
    const char *from[] = { "Brave", "Firefox" };
    st = (bkp_state){ .t = t, .folder = BM_ROOT, .importing = 1, .sources = from, .n_sources = 2, .can_undo = 1 };
    build(&st, 1000.0, 0.0);
    assert_non_null(item(BKP_ACT_SOURCE, 1));
    assert_non_null(item(BKP_ACT_FILE, 0));
    bm_free(t);
}

static void test_only_visible_rows(void **s) {
    (void)s;
    bm_tree *t = bm_new();
    bm_id last = BM_NONE;
    for (int i = 0; i < 20000; ++i) assert_int_equal(bm_add(t, BM_ROOT, "x", "https://x.test/", 0, &last), BM_OK);
    bkp_state st = { .t = t, .folder = BM_ROOT };
    build(&st, 1000.0, 0.0);
    assert_true(L.n < 120);
    assert_true(L.total_h > 20000 * BKP_ROW_H);
    double end = L.total_h - 700.0;
    build(&st, 1000.0, end);
    assert_non_null(item(BKP_ACT_OPEN, last));
    assert_true(item(BKP_ACT_OPEN, last)->r.y < 700.0);
    bm_free(t);
}

static void test_history_and_search(void **s) {
    (void)s;
    bm_id f, a, b;
    bm_tree *t = sample(&f, &a, &b);
    const char *h[] = { "https://one.test/", "https://two.test/" };
    bkp_state st = { .t = t, .view = BKP_VIEW_HISTORY, .hist = h, .n_hist = 2 };
    build(&st, 1000.0, 0.0);
    assert_non_null(item(BKP_ACT_VISIT, 1));
    assert_non_null(item(BKP_ACT_FORGET, 0));
    assert_non_null(item(BKP_ACT_FORGET_ALL, 0));
    st = (bkp_state){ .t = t, .search = " a.test", .hits = &a, .n_hits = 1 };
    build(&st, 1000.0, 0.0);
    assert_non_null(item(BKP_ACT_OPEN, a));
    assert_null(item(BKP_ACT_OPEN, b));
    assert_null(item(BKP_ACT_NEW_FOLDER, BM_ROOT));
    bm_free(t);
}

static void test_star_panel(void **s) {
    (void)s;
    bm_id f, a, b;
    bm_tree *t = sample(&f, &a, &b);
    stp_rect box, at = { 900.0, 40.0, 30.0, 30.0 };
    bkp_star st = { .t = t, .id = b, .host = "b.test" };
    bkp_star_build(&st, at, 1000.0, 700.0, seven, NULL, &box, &L);
    assert_true(box.x >= 0.0 && box.x + box.w <= 1000.0 && box.y >= 70.0);
    const stp_item *sw = item(BKP_ACT_TRUST, 0);
    assert_non_null(sw);
    assert_false(sw->on);                                       /* saving a page does not trust its site */
    assert_null(item(BKP_ACT_PUT, f));
    st.picking = 1;
    bkp_star_build(&st, at, 1000.0, 700.0, seven, NULL, &box, &L);
    assert_non_null(item(BKP_ACT_PUT, f));
    st.id = a;
    st.host = NULL;
    bkp_star_build(&st, at, 1000.0, 700.0, seven, NULL, &box, &L);
    assert_non_null(item(BKP_ACT_PUT, BM_ROOT));
    assert_null(item(BKP_ACT_TRUST, 0));
    for (int i = 0; i < L.n; ++i) {
        assert_true(L.it[i].r.x >= box.x && L.it[i].r.x + L.it[i].r.w <= box.x + box.w + 0.01);
        assert_true(L.it[i].r.y + L.it[i].r.h <= box.y + box.h + 0.6);
    }
    st.id = f;                                                   /* not a link */
    bkp_star_build(&st, at, 1000.0, 700.0, seven, NULL, &box, &L);
    assert_int_equal(L.n, 0);
    bm_free(t);
}

static void test_hostile_sizes(void **s) {
    (void)s;
    bm_id f, a, b;
    bm_tree *t = sample(&f, &a, &b);
    const double bad[] = { NAN, INFINITY, -INFINITY, -1.0, 0.0, 1.0, 1e300 };
    bkp_state st = { .t = t, .folder = 12345, .editing = 777, .moving = 888 };
    bkp_star ss = { .t = t, .id = b, .host = "b.test" };
    for (size_t i = 0; i < 7; ++i)
        for (size_t j = 0; j < 7; ++j) {
            stp_rect box;
            bkp_build(&st, bad[i], bad[j], bad[(i + j) % 7], seven, NULL, &L);
            for (int k = 0; k < L.n; ++k) assert_true(isfinite(L.it[k].r.x + L.it[k].r.y + L.it[k].r.w + L.it[k].r.h));
            bkp_star_build(&ss, (stp_rect){ bad[i], bad[j], bad[i], bad[j] }, bad[j], bad[i], seven, NULL, &box, &L);
            assert_true(isfinite(box.x + box.y + box.w + box.h));
        }
    bkp_build(NULL, 1.0, 1.0, 0.0, seven, NULL, &L);
    assert_int_equal(L.n, 0);
    bm_free(t);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_folder_and_rows),   cmocka_unit_test(test_edit_move_import),
        cmocka_unit_test(test_only_visible_rows), cmocka_unit_test(test_history_and_search),
        cmocka_unit_test(test_star_panel),        cmocka_unit_test(test_hostile_sizes),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
