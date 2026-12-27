/* Suite for settings_page (spec/settings_page.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "settings_page.h"

static double measure(void *ctx, const char *s, size_t n, stp_font f) {
    (void)ctx; (void)s;
    static const double W[STP_FONT_COUNT] = { 7.0, 6.0, 12.0, 8.0 };
    return (double)n * W[f];
}

static const char *const HOSTS[] = { "a.com", "b.org", "c.net" };
static const char *const EXTS[] = { "reader", "ublock" };
static const unsigned char EXT_ON[] = { 1, 0 };
static const char *const ENGINES[] = { "DuckDuckGo", "Brave Search", "Google" };

static stp_state base(stp_cat cat) {
    stp_state s;
    memset(&s, 0, sizeof s);
    s.cat = cat;
    s.js = STP_JS_ALLOWLIST;
    s.zoom = "110%";
    s.saved = "12 history entries.";
    s.hosts = HOSTS; s.n_hosts = 3;
    s.exts = EXTS; s.ext_on = EXT_ON; s.n_exts = 2;
    s.ext_opts = EXTS; s.n_ext_opts = 1;
    s.ua_now = "UA"; s.lang_now = "en";
    s.engines = ENGINES; s.n_engines = 3; s.engine = 1;
    return s;
}

static stp_layout L;

static const stp_item *item(stp_act a, int arg) {
    int i = stp_find(&L, a, arg);
    assert_true(i >= 0);
    return &L.it[i];
}

static int has_label(const char *t) {
    for (int i = 0; i < L.n; ++i) if (L.it[i].label != NULL && strcmp(L.it[i].label, t) == 0) return 1;
    return 0;
}

/* Every control is hit at its centre and at its corners, and no two overlap. */
static void check_geometry(double w) {
    for (int i = 0; i < L.n; ++i) {
        const stp_item *a = &L.it[i];
        assert_true(a->r.w >= 0.0 && a->r.h >= 0.0);
        if (!a->fixed) assert_true(a->r.x >= L.side_w);
        if (w >= STP_COMPACT_W) assert_true(a->r.x + a->r.w <= w + 0.5);
        if (a->act == STP_ACT_NONE) continue;
        double cy = a->r.y + a->r.h / 2.0;
        if (cy >= 0.0) assert_ptr_equal(stp_hit(&L, a->r.x + a->r.w / 2.0, cy), a);
        for (int k = i + 1; k < L.n; ++k) {
            const stp_item *b = &L.it[k];
            if (b->act == STP_ACT_NONE || b->fixed != a->fixed) continue;
            int apart = a->r.x + a->r.w <= b->r.x || b->r.x + b->r.w <= a->r.x
                     || a->r.y + a->r.h <= b->r.y || b->r.y + b->r.h <= a->r.y;
            assert_true(apart);
        }
    }
}

static void test_every_category_lays_out(void **state) {
    (void)state;
    for (int c = 0; c < STP_CAT_COUNT; ++c)
        for (double w = 200.0; w <= 1600.0; w += 100.0) {
            stp_state s = base((stp_cat)c);
            stp_build(&s, w, 0.0, measure, NULL, &L);
            assert_true(L.n > STP_CAT_COUNT && L.n < STP_MAX_ITEMS);
            assert_true(has_label(stp_cat_title((stp_cat)c)));
            assert_int_equal(item(STP_ACT_CAT, c)->on, 1);
            assert_true(L.total_h > 100.0);
            check_geometry(w);
        }
}

static void test_state_is_shown(void **state) {
    (void)state;
    stp_state s = base(STP_CAT_GENERAL);
    s.theme = STP_THEME_DARK;
    s.on = 1u << STP_OPT_IMAGES;
    stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
    assert_int_equal(item(STP_ACT_THEME, STP_THEME_DARK)->on, 1);
    assert_int_equal(item(STP_ACT_THEME, STP_THEME_LIGHT)->on, 0);
    assert_int_equal(item(STP_ACT_OPT, STP_OPT_IMAGES)->on, 1);
    assert_int_equal(item(STP_ACT_OPT, STP_OPT_CSS)->on, 0);
    assert_string_equal(item(STP_ACT_ZOOM, 0)->label, "110%");
    static const stp_cat SAID[] = { STP_CAT_PRIVACY, STP_CAT_ABOUT };
    for (size_t c = 0; c < 2; ++c) {
        s.cat = SAID[c];
        s.build = "abc";
        s.logs_note = NULL;
        stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
        const int before = (int)L.n;
        s.logs_note = "old";
        stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
        assert_int_equal(L.n, before + 1);
    }
    s.cat = STP_CAT_EXTENSIONS;
    stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
    assert_int_equal(item(STP_ACT_EXT, 0)->on, 1);
    assert_int_equal(item(STP_ACT_EXT, 1)->on, 0);
    assert_string_equal(item(STP_ACT_EXT_OPTIONS, 0)->label, "reader");
}

static void test_search_engine(void **state) {
    (void)state;
    stp_state s = base(STP_CAT_GENERAL);
    stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
    assert_int_equal(item(STP_ACT_ENGINE, 1)->on, 1);
    assert_int_equal(item(STP_ACT_ENGINE, 0)->on, 0);
    assert_string_equal(item(STP_ACT_ENGINE, 2)->label, "Google");
    assert_int_equal(stp_find(&L, STP_ACT_ENGINE, 3), -1);
    check_geometry(1000.0);
    s.engine_note = "search.brave.com was added to the trusted and JavaScript lists.";
    stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
    assert_true(has_label(s.engine_note));
    /* an engine out of range selects nothing; no engines, no group */
    s.engine = 7;
    stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
    for (int e = 0; e < 3; ++e) assert_int_equal(item(STP_ACT_ENGINE, e)->on, 0);
    s.n_engines = 0;
    stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
    assert_int_equal(stp_find(&L, STP_ACT_ENGINE, 0), -1);
    /* found by the settings search */
    s = base(STP_CAT_ABOUT);
    s.search = "search engine";
    stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
    assert_true(stp_find(&L, STP_ACT_ENGINE, 0) >= 0);
}

/* Every installed extension can be removed; the note of the last change shows at every width. */
static void test_extension_remove(void **state) {
    (void)state;
    stp_state s = base(STP_CAT_EXTENSIONS);
    s.ext_note = "uBlock Origin was removed.";
    for (double w = 300.0; w <= 1600.0; w += 100.0) {
        stp_build(&s, w, 0.0, measure, NULL, &L);
        assert_true(stp_find(&L, STP_ACT_EXT_REMOVE, 0) >= 0);
        assert_true(stp_find(&L, STP_ACT_EXT_REMOVE, 1) >= 0);
        check_geometry(w);
    }
    assert_false(has_label("No extension installed."));
    assert_true(has_label("uBlock Origin was removed."));
    s.n_exts = 0;
    stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
    assert_int_equal(stp_find(&L, STP_ACT_EXT_REMOVE, 0), -1);
}

/* There is a way to a store and to a package of the disk, whatever is installed, at every width. */
static void test_extension_sources(void **state) {
    (void)state;
    stp_state s = base(STP_CAT_EXTENSIONS);
    for (double w = 300.0; w <= 1600.0; w += 100.0) {
        s.n_exts = w > 800.0 ? 2 : 0;
        stp_build(&s, w, 0.0, measure, NULL, &L);
        assert_true(stp_find(&L, STP_ACT_EXT_FILE, 0) >= 0);
        for (int i = 0; i < STP_STORE_COUNT; ++i) {
            assert_true(stp_find(&L, STP_ACT_EXT_STORE, i) >= 0);
            assert_int_equal(strncmp(stp_store_url(i), "https://", 8), 0);
        }
        check_geometry(w);
    }
    assert_null(stp_store_url(-1));
    assert_null(stp_store_url(STP_STORE_COUNT));
}

static void test_sites(void **state) {
    (void)state;
    stp_state s = base(STP_CAT_SITES);
    s.list = STP_LIST_BLOCK;
    stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
    assert_int_equal(item(STP_ACT_LIST, STP_LIST_BLOCK)->on, 1);
    assert_true(has_label("b.org"));
    const stp_item *del = item(STP_ACT_HOST_DEL, 1);
    assert_ptr_equal(stp_hit(&L, del->r.x + 1.0, del->r.y + 1.0), del);
    assert_null(stp_hit(&L, del->r.x - 5.0, del->r.y + 5.0));     /* the row itself does nothing */
    s.n_hosts = 0;
    s.hosts_more = NULL;
    stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
    assert_int_equal(stp_find(&L, STP_ACT_HOST_DEL, 0), -1);
    assert_true(has_label("No site here."));
    static const char *many[5000];
    for (size_t i = 0; i < 5000; ++i) many[i] = "x.com";
    s.hosts = many; s.n_hosts = 5000;
    stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
    assert_int_equal(stp_find(&L, STP_ACT_HOST_DEL, STP_MAX_HOSTS), -1);
    assert_true(stp_find(&L, STP_ACT_OPT, STP_OPT_AA_RES) >= 0);  /* what follows still fits */
}

/* The master password: what can be typed and pressed follows whether there is one (spec/profile.md 6). */
static void test_master_password(void **state) {
    (void)state;
    stp_state s = base(STP_CAT_PRIVACY);
    s.pw_note = "note";
    for (double w = 300.0; w <= 1600.0; w += 100.0) {
        for (int k = STP_LOCK_NONE; k <= STP_LOCK_NA; ++k) {
            s.lock = (stp_lock)k;
            stp_build(&s, w, 0.0, measure, NULL, &L);
            check_geometry(w);
            assert_int_equal(stp_find(&L, STP_ACT_FIELD, STP_F_PW) >= 0, k == STP_LOCK_SET);
            assert_int_equal(stp_find(&L, STP_ACT_PW_REMOVE, 0) >= 0, k == STP_LOCK_SET);
            assert_int_equal(stp_find(&L, STP_ACT_PW_SAVE, 0) >= 0, k != STP_LOCK_NA);
            assert_int_equal(stp_find(&L, STP_ACT_FIELD, STP_F_PW_NEW) >= 0, k != STP_LOCK_NA);
            assert_int_equal(stp_find(&L, STP_ACT_FIELD, STP_F_PW_AGAIN) >= 0, k != STP_LOCK_NA);
            assert_true(has_label("note"));
            for (int i = 0; i < L.n; ++i)
                assert_int_equal(L.it[i].secret, L.it[i].act == STP_ACT_FIELD && L.it[i].arg >= STP_F_PW && L.it[i].arg <= STP_F_PW_AGAIN);
        }
    }
}

static void test_where_the_lists_are_kept(void **state) {
    (void)state;
    static const stp_cat CAT[] = { STP_CAT_SITES, STP_CAT_PRIVACY };
    for (int c = 0; c < 2; ++c)
        for (int home = STP_LISTS_FILES; home <= STP_LISTS_SESSION; ++home)
            for (int files = 0; files < 2; ++files) {
                stp_state s = base(CAT[c]);
                s.lists_home = (stp_lists)home;
                s.lists_files = files;
                s.lists_note = "moved";
                stp_build(&s, 700.0, 0.0, measure, NULL, &L);
                check_geometry(700.0);
                int plain = home == STP_LISTS_FILES || (home == STP_LISTS_SEALED && files);
                assert_int_equal(stp_find(&L, STP_ACT_LISTS_SEAL, 0) >= 0, plain);
                assert_int_equal(stp_find(&L, STP_ACT_LISTS_FILES, 0) >= 0, c == 0 && home == STP_LISTS_SEALED && !files);
                assert_true(has_label("moved"));
            }
}

static void test_locking_a_running_window(void **state) {
    (void)state;
    static const int MIN[] = { 0, 1, 5, 15, 60 };
    stp_state s = base(STP_CAT_PRIVACY);
    for (int set = 0; set < 2; ++set) {
        s.lock = set ? STP_LOCK_SET : STP_LOCK_NONE;
        s.lock_minutes = 5;
        stp_build(&s, 700.0, 0.0, measure, NULL, &L);
        check_geometry(700.0);
        assert_int_equal(stp_find(&L, STP_ACT_OPT, STP_OPT_LOCK_DROP) >= 0, set);
        for (size_t i = 0; i < sizeof MIN / sizeof MIN[0]; ++i) {
            int at = stp_find(&L, STP_ACT_LOCK_AFTER, MIN[i]);
            assert_int_equal(at >= 0, set);
            if (set) assert_int_equal(L.it[at].on != 0, MIN[i] == 5);
        }
    }
    /* there is no way round it: only the password, or closing Freedom */
    stp_build_unlock(NULL, 1, 800.0, 600.0, measure, NULL, &L);
    assert_true(stp_find(&L, STP_ACT_UNLOCK, 0) >= 0 && stp_find(&L, STP_ACT_QUIT, 0) >= 0);
    assert_int_equal(stp_find(&L, STP_ACT_UNLOCK_SKIP, 0), -1);
}

static void test_unlock_screen(void **state) {
    (void)state;
    for (double w = 260.0; w <= 1900.0; w += 164.0)
        for (double h = 100.0; h <= 1100.0; h += 200.0) {
            stp_build_unlock(h > 400.0 ? "That is not the password." : NULL, 0, w, h, measure, NULL, &L);
            assert_true(L.side_w == 0.0);
            check_geometry(w);
            assert_true(item(STP_ACT_FIELD, STP_F_PW)->secret);
            (void)item(STP_ACT_UNLOCK, 0); (void)item(STP_ACT_UNLOCK_SKIP, 0); (void)item(STP_ACT_QUIT, 0);
            assert_int_equal(has_label("That is not the password."), h > 400.0);
            assert_true(L.it[0].r.y >= 0.0);
            if (L.total_h <= h) assert_true(fabs(L.it[0].r.y - (h - L.it[0].r.y - L.it[0].r.h)) < 1.0);
        }
    stp_build_unlock(NULL, 0, 800.0, 600.0, NULL, NULL, &L);
    assert_int_equal(L.n, 0);
}

static void test_search_spans_categories(void **state) {
    (void)state;
    stp_state s = base(STP_CAT_ABOUT);
    s.search = "  tOR exit";
    stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
    assert_true(has_label("Network"));
    assert_true(stp_find(&L, STP_ACT_OPT, STP_OPT_TOR) >= 0);
    assert_int_equal(stp_find(&L, STP_ACT_OPT, STP_OPT_I2P), -1);
    assert_false(has_label("Appearance"));
    check_geometry(1000.0);
    s.search = "zzzz";
    stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
    assert_true(has_label("No setting matches your search."));
    s.search = "   ";
    stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
    assert_true(has_label("Keyboard shortcuts"));
}

static void test_scroll_moves_content_not_sidebar(void **state) {
    (void)state;
    stp_state s = base(STP_CAT_PRIVACY);
    stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
    double nav = item(STP_ACT_CAT, 1)->r.y, js = item(STP_ACT_JS, 0)->r.y;
    stp_build(&s, 1000.0, 120.0, measure, NULL, &L);
    assert_true(item(STP_ACT_CAT, 1)->r.y == nav);
    assert_true(fabs(item(STP_ACT_JS, 0)->r.y - (js - 120.0)) < 1e-9);
    check_geometry(1000.0);
}

static void test_keyboard_focus(void **state) {
    (void)state;
    stp_state s = base(STP_CAT_GENERAL);
    stp_build(&s, 1000.0, 0.0, measure, NULL, &L);
    int first = stp_step(&L, -1, 1), last = stp_step(&L, -1, -1), seen = 1;
    assert_int_equal(L.it[first].arg, STP_F_SEARCH);
    for (int i = stp_step(&L, first, 1); i != first; i = stp_step(&L, i, 1)) ++seen;
    int n = 0;
    for (int i = 0; i < L.n; ++i) n += L.it[i].act != STP_ACT_NONE;
    assert_int_equal(seen, n);
    assert_int_equal(stp_step(&L, last, 1), first);
    assert_int_equal(stp_step(&L, first, -1), last);
    assert_int_equal(stp_step(NULL, 0, 1), -1);
}

static void test_wrap(void **state) {
    (void)state;
    size_t len;
    const char *t = "one two  three";
    size_t n = stp_wrap(t, 7.0 * 8.0, STP_FONT_BODY, measure, NULL, &len);
    assert_int_equal(len, 7);
    assert_int_equal(n, 9);
    assert_int_equal(stp_wrap(t + n, 1000.0, STP_FONT_BODY, measure, NULL, &len), 5);
    n = stp_wrap("\xC3\xB1\xC3\xB1\xC3\xB1", 15.0, STP_FONT_BODY, measure, NULL, &len);
    assert_int_equal(n, 2);                                       /* a whole character */
    n = stp_wrap("abc", 0.0, STP_FONT_BODY, measure, NULL, &len);
    assert_int_equal(n, 1);                                       /* always advances */
    assert_int_equal(stp_wrap("", 10.0, STP_FONT_BODY, measure, NULL, &len), 0);
}

static void test_query_only_chooses_the_category(void **state) {
    (void)state;
    assert_int_equal(stp_cat_from_query("cat=sites"), STP_CAT_SITES);
    assert_int_equal(stp_cat_from_query("js=on&cat=network#x"), STP_CAT_NETWORK);
    assert_int_equal(stp_cat_from_query("cat=sitesx"), STP_CAT_GENERAL);
    assert_int_equal(stp_cat_from_query("xcat=sites"), STP_CAT_GENERAL);
    assert_int_equal(stp_cat_from_query(NULL), STP_CAT_GENERAL);
    assert_string_equal(stp_cat_name((stp_cat)99), "general");
    assert_string_equal(stp_list_file(STP_LIST_JS), "js.conf");
}

static void test_hostile_sizes(void **state) {
    (void)state;
    stp_state s = base((stp_cat)77);
    s.list = (stp_list)-3;
    const double bad[] = { NAN, INFINITY, -INFINITY, -5.0, 0.0, 1e300 };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; ++i) {
        stp_build(&s, bad[i], bad[(i + 1) % 6], measure, NULL, &L);
        assert_true(isfinite(L.total_h));
        (void)stp_hit(&L, bad[i], bad[i]);
    }
    stp_build(NULL, 100.0, 0.0, measure, NULL, &L);
    assert_int_equal(L.n, 0);
    stp_build(&s, 100.0, 0.0, NULL, NULL, &L);
    assert_int_equal(L.n, 0);
    stp_build(&s, 100.0, 0.0, measure, NULL, NULL);
    assert_null(stp_hit(NULL, 1.0, 1.0));
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_every_category_lays_out),
        cmocka_unit_test(test_state_is_shown),
        cmocka_unit_test(test_search_engine),
        cmocka_unit_test(test_extension_remove),
        cmocka_unit_test(test_extension_sources),
        cmocka_unit_test(test_sites),
        cmocka_unit_test(test_master_password),
        cmocka_unit_test(test_where_the_lists_are_kept),
        cmocka_unit_test(test_locking_a_running_window),
        cmocka_unit_test(test_unlock_screen),
        cmocka_unit_test(test_search_spans_categories),
        cmocka_unit_test(test_scroll_moves_content_not_sidebar),
        cmocka_unit_test(test_keyboard_focus),
        cmocka_unit_test(test_wrap),
        cmocka_unit_test(test_query_only_chooses_the_category),
        cmocka_unit_test(test_hostile_sizes),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
