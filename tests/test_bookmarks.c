/* bookmarks (bm_): the tree, its bounds, merging and the codec. spec/bookmarks.md 1. */

#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>

#include "bookmarks.h"

static bm_id add(bm_tree *t, bm_id in, const char *title, const char *url) {
    bm_id id = BM_NONE;
    assert_int_equal(bm_add(t, in, title, url, 7, &id), BM_OK);
    return id;
}

/* The titles of a folder, joined by commas. */
static const char *list(const bm_tree *t, bm_id folder) {
    static char out[512];
    size_t n = 0;
    out[0] = '\0';
    for (bm_id i = bm_first(t, folder); i != BM_NONE; i = bm_next(t, i)) {
        bm_info x;
        assert_int_equal(bm_get(t, i, &x), 0);
        int r = snprintf(out + n, sizeof out - n, "%s%s", n > 0 ? "," : "", x.title);
        assert_true(r >= 0 && (size_t)r < sizeof out - n);
        n += (size_t)r;
    }
    return out;
}

static void test_only_web_and_file_addresses(void **s) {
    (void)s;
    assert_true(bm_url_ok("https://example.com/"));
    assert_true(bm_url_ok("HTTP://example.com/"));
    assert_true(bm_url_ok("file:///home/a.html"));
    const char *bad[] = { NULL, "", "https://", "javascript:alert(1)", "data:text/html,x", "place:sort=8", "about:config",
                          "https://a\nb/", "file://host/x", " https://a/" };
    bm_tree *t = bm_new();
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; ++i) {
        assert_false(bm_url_ok(bad[i]));
        if (bad[i] != NULL) assert_int_equal(bm_add(t, BM_ROOT, "x", bad[i], 0, NULL), BM_ERR_URL);
    }
    bm_id id = add(t, BM_ROOT, "x", "https://a/");
    assert_int_equal(bm_set(t, id, "y", "javascript:1"), BM_ERR_URL);
    assert_string_equal(list(t, BM_ROOT), "x");
    bm_free(t);
}

static void test_title_is_cleaned(void **s) {
    (void)s;
    bm_tree *t = bm_new();
    (void)add(t, BM_ROOT, "  a\tb\xE2\x80\xAE" "c\xff d\n", "https://a/");
    assert_string_equal(list(t, BM_ROOT), "a bc d");
    char big[2048];
    memset(big, 0, sizeof big);
    for (size_t i = 0; i + 2 < sizeof big; i += 2) memcpy(big + i, "\xC3\xB1", 2);
    bm_info x;
    assert_int_equal(bm_get(t, add(t, BM_ROOT, big, NULL), &x), 0);
    assert_int_equal(strlen(x.title), BM_MAX_TITLE - 2);          /* cut between characters */
    bm_free(t);
}

static void test_move_and_order(void **s) {
    (void)s;
    bm_tree *t = bm_new();
    bm_id f = add(t, BM_ROOT, "F", NULL), a = add(t, BM_ROOT, "a", "https://a/"), b = add(t, BM_ROOT, "b", "https://b/");
    bm_id g = add(t, f, "G", NULL);
    assert_int_equal(bm_move(t, b, BM_ROOT, a), BM_OK);
    assert_string_equal(list(t, BM_ROOT), "F,b,a");
    assert_int_equal(bm_move(t, b, BM_ROOT, b), BM_OK);
    assert_string_equal(list(t, BM_ROOT), "F,b,a");
    assert_int_equal(bm_move(t, a, g, BM_NONE), BM_OK);
    assert_string_equal(list(t, BM_ROOT), "F,b");
    assert_string_equal(list(t, g), "a");
    assert_int_equal(bm_move(t, f, g, BM_NONE), BM_ERR_DEPTH);     /* into itself */
    assert_int_equal(bm_move(t, f, f, BM_NONE), BM_ERR_DEPTH);
    assert_int_equal(bm_move(t, b, a, BM_NONE), BM_ERR_ARG);       /* a link holds nothing */
    assert_int_equal(bm_move(t, b, f, a), BM_ERR_ARG);             /* before a child of another folder */
    assert_int_equal(bm_move(t, BM_ROOT, f, BM_NONE), BM_ERR_ARG);
    assert_int_equal(bm_prev(t, b), f);
    bm_free(t);
}

static void test_depth_is_bounded(void **s) {
    (void)s;
    bm_tree *t = bm_new();
    bm_id in = BM_ROOT, second = BM_NONE;
    for (int i = 0; i < BM_MAX_DEPTH; ++i) { in = add(t, in, "d", NULL); if (i == 1) second = in; }
    assert_int_equal(bm_add(t, in, "no", NULL, 0, NULL), BM_ERR_DEPTH);
    (void)add(t, in, "link", "https://deep/");
    bm_id g = add(t, add(t, BM_ROOT, "x", NULL), "y", NULL);
    assert_int_equal(bm_move(t, second, g, BM_NONE), BM_ERR_DEPTH);
    bm_free(t);
}

static void test_remove_subtree_and_reuse(void **s) {
    (void)s;
    bm_tree *t = bm_new();
    bm_id f = add(t, BM_ROOT, "F", NULL), g = add(t, f, "G", NULL);
    bm_id a = add(t, g, "a", "https://a/");
    (void)add(t, BM_ROOT, "z", "https://z/");
    assert_int_equal(bm_find_url(t, "https://a/"), a);
    assert_int_equal(bm_remove(t, f), BM_OK);
    size_t links = 0, folders = 9;
    bm_count(t, &links, &folders);
    assert_int_equal(links, 1);
    assert_int_equal(folders, 0);
    assert_int_equal(bm_find_url(t, "https://a/"), BM_NONE);
    bm_info x;
    assert_int_equal(bm_get(t, a, &x), -1);
    assert_int_equal(bm_remove(t, f), BM_ERR_ARG);
    assert_int_equal(bm_remove(t, BM_ROOT), BM_ERR_ARG);
    for (int i = 0; i < 100; ++i) (void)add(t, BM_ROOT, "n", "https://n/");
    bm_count(t, &links, NULL);
    assert_int_equal(links, 101);
    bm_free(t);
}

static void test_index_follows_edits(void **s) {
    (void)s;
    bm_tree *t = bm_new();
    bm_id a = add(t, BM_ROOT, "a", "https://a/");
    assert_int_equal(bm_set(t, a, NULL, "https://b/"), BM_OK);
    assert_int_equal(bm_find_url(t, "https://a/"), BM_NONE);
    assert_int_equal(bm_find_url(t, "https://b/"), a);
    assert_string_equal(list(t, BM_ROOT), "a");
    bm_id f = add(t, BM_ROOT, "F", NULL);
    assert_int_equal(bm_set(t, f, "G", "https://c/"), BM_ERR_ARG);
    bm_free(t);
}

static void test_sort_and_search(void **s) {
    (void)s;
    bm_tree *t = bm_new();
    (void)add(t, BM_ROOT, "beta", "https://b/");
    (void)add(t, BM_ROOT, "Alpha", "https://a/news");
    bm_id f = add(t, BM_ROOT, "zeta", NULL);
    bm_id in = add(t, f, "Daily News", "https://alpha.test/");
    assert_int_equal(bm_sort(t, BM_ROOT), BM_OK);
    assert_string_equal(list(t, BM_ROOT), "zeta,Alpha,beta");
    bm_id hit[4];
    assert_int_equal(bm_search(t, "  NEWS alpha ", hit, 4), 2);
    assert_int_equal(hit[0], in);
    assert_int_equal(bm_search(t, "news", hit, 1), 1);
    assert_int_equal(bm_search(t, "   ", hit, 4), 0);
    assert_int_equal(bm_search(t, "nothing", hit, 4), 0);
    bm_free(t);
}

static void test_merge_twice_changes_nothing(void **s) {
    (void)s;
    bm_tree *t = bm_new(), *u = bm_new();
    bm_id f = add(t, BM_ROOT, "News", NULL);
    (void)add(t, f, "mine", "https://a/");
    bm_id g = add(u, BM_ROOT, "News", NULL);
    (void)add(u, g, "theirs", "https://a/");
    (void)add(u, g, "new", "https://b/");
    (void)add(u, BM_ROOT, "top", "https://a/");
    bm_merged m;
    assert_int_equal(bm_merge(t, BM_ROOT, u, &m), BM_OK);
    assert_int_equal(m.links, 2);
    assert_int_equal(m.folders, 0);
    assert_int_equal(m.dups, 1);
    assert_string_equal(list(t, f), "mine,new");
    assert_int_equal(bm_merge(t, BM_ROOT, u, &m), BM_OK);
    assert_int_equal(m.links + m.folders, 0);
    assert_int_equal(m.dups, 3);
    bm_free(t);
    bm_free(u);
}

static void test_merge_is_all_or_nothing(void **s) {
    (void)s;
    bm_tree *t = bm_new(), *u = bm_new();
    bm_id in = BM_ROOT;
    for (int i = 0; i < BM_MAX_DEPTH; ++i) in = add(t, in, "d", NULL);
    (void)add(u, BM_ROOT, "first", "https://a/");
    (void)add(u, BM_ROOT, "folder", NULL);
    assert_int_equal(bm_merge(t, in, u, NULL), BM_ERR_DEPTH);
    assert_int_equal(bm_first(t, in), BM_NONE);
    assert_int_equal(bm_find_url(t, "https://a/"), BM_NONE);
    bm_free(t);
    bm_free(u);
}

static void test_full(void **s) {
    (void)s;
    bm_tree *t = bm_new();
    for (unsigned i = 0; i < BM_MAX_NODES; ++i) {
        char url[48];
        (void)snprintf(url, sizeof url, "https://h%u.test/", i);
        assert_int_equal(bm_add(t, BM_ROOT, "x", url, 0, NULL), BM_OK);
    }
    assert_int_equal(bm_add(t, BM_ROOT, "x", "https://one/", 0, NULL), BM_ERR_FULL);
    bm_free(t);
}

static void test_codec_round_trip(void **s) {
    (void)s;
    bm_tree *t = bm_new();
    bm_id f = add(t, BM_ROOT, "F", NULL), g = add(t, f, "", NULL);
    (void)add(t, g, "deep", "https://a/?q=\xC3\xB1");
    (void)add(t, BM_ROOT, "last", "https://b/");
    (void)add(t, BM_ROOT, "empty", NULL);
    size_t n = 0, m = 0;
    char *a = bm_format(t, &n);
    bm_status st;
    bm_tree *u = bm_parse(a, n, &st);
    assert_non_null(u);
    assert_int_equal(st, BM_OK);
    char *b = bm_format(u, &m);
    assert_int_equal(n, m);
    assert_memory_equal(a, b, n);
    assert_string_equal(list(u, BM_ROOT), "F,last,empty");
    bm_info x;
    assert_int_equal(bm_get(u, bm_find_url(u, "https://b/"), &x), 0);
    assert_int_equal(x.added, 7);
    free(a);
    free(b);
    bm_free(t);
    bm_free(u);
}

static void test_clone_is_apart(void **s) {
    (void)s;
    bm_tree *t = bm_new();
    bm_id f = add(t, BM_ROOT, "F", NULL), gone = add(t, f, "g", "https://g/"), a = add(t, f, "a", "https://a/");
    assert_int_equal(bm_remove(t, gone), BM_OK);
    bm_tree *c = bm_clone(t);
    assert_int_equal(bm_remove(t, f), BM_OK);
    assert_int_equal(bm_find_url(c, "https://a/"), a);
    assert_string_equal(list(c, f), "a");
    assert_int_equal(add(c, f, "n", "https://n/"), gone);        /* the free slot came along */
    bm_free(t);
    bm_free(c);
    assert_null(bm_clone(NULL));
}

static void test_codec_hostile(void **s) {
    (void)s;
    bm_status st;
    assert_null(bm_parse("freedom-bookmarks 2\n", 20, &st));
    assert_int_equal(st, BM_ERR_FORMAT);
    assert_null(bm_parse("", 0, &st));
    static const char T[] = "freedom-bookmarks 1\n-\n-\n?x\nb1\thttps://a/\tA\nb1\tjavascript:1\tB\nbx\thttps://c/\tC\n"
                            "+bad\tF\nb1\thttps://lost/\tL\n-\n+1\tG\nb1\thttps://d/\tD";
    bm_tree *t = bm_parse(T, sizeof T - 1, &st);
    assert_non_null(t);
    assert_string_equal(list(t, BM_ROOT), "A,G");
    assert_int_not_equal(bm_find_url(t, "https://d/"), BM_NONE);
    bm_free(t);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_only_web_and_file_addresses), cmocka_unit_test(test_title_is_cleaned),
        cmocka_unit_test(test_move_and_order),              cmocka_unit_test(test_depth_is_bounded),
        cmocka_unit_test(test_remove_subtree_and_reuse),    cmocka_unit_test(test_index_follows_edits),
        cmocka_unit_test(test_sort_and_search),             cmocka_unit_test(test_merge_twice_changes_nothing),
        cmocka_unit_test(test_merge_is_all_or_nothing),     cmocka_unit_test(test_full),
        cmocka_unit_test(test_codec_round_trip),            cmocka_unit_test(test_codec_hostile),
        cmocka_unit_test(test_clone_is_apart),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
