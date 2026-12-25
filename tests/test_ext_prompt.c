/* Suite for ext_prompt and addon_api (spec/ext_prompt.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdio.h>
#include <string.h>

#include "addon_api.h"
#include "ext_prompt.h"

static double px(void *ctx, const char *s, size_t n, xpr_font f) {
    (void)ctx; (void)s;
    return (double)n * (f == XPR_FONT_TITLE ? 9.0 : 7.0);
}

static xpr_panel P;

static int has(const char *t) {
    for (int i = 0; i < P.n_rows; ++i)
        if (strstr(P.rows[i].text, t) != NULL) return 1;
    return 0;
}

static int bullets(void) {
    int n = 0;
    for (int i = 0; i < P.n_rows; ++i) n += P.rows[i].bullet;
    return n;
}

static void inside(void) {
    for (int i = 0; i < P.n_buttons; ++i) {
        chl_rect r = P.buttons[i].r;
        assert_true(r.y >= P.panel.y && r.y + r.h <= P.panel.y + P.panel.h + 0.01);
        assert_true(r.x >= P.panel.x && r.x + r.w <= P.panel.x + P.panel.w + 0.01);
        assert_int_equal(xpr_hit(&P, r.x + 1.0, r.y + 1.0), i);
        for (int k = 0; k < P.n_rows; ++k) assert_true(P.rows[k].y + P.rows[k].h <= r.y + 0.01);
    }
}

static xpr_in ask(const char *perms) {
    return (xpr_in){ .stage = XPR_ASK, .name = "uBlock Origin", .version = "1.60.0", .perms = perms, .from = "addons.mozilla.org" };
}

static void test_ask_says_what_firefox_says(void **s) {
    (void)s;
    xpr_in in = ask("storage, https://one.example/*, tabs, alarms, <all_urls>, *://*/*, https://*/*");
    assert_int_equal(xpr_build(&in, 1000, 700, 120, 78, px, NULL, &P), 0);
    assert_true(has("Add \"uBlock Origin\"?"));
    assert_true(has("Version 1.60.0, from addons.mozilla.org"));
    assert_true(has("Access your data for all websites"));
    assert_true(has("Access browser tabs"));
    assert_int_equal(bullets(), 2);
    assert_int_equal(P.n_buttons, 2);
    assert_int_equal(P.buttons[0].act, XPR_ACT_CANCEL);
    assert_int_equal(P.buttons[1].act, XPR_ACT_ADD);
    inside();
    assert_int_equal(xpr_hit(&P, P.panel.x + 2, P.panel.y + 2), XPR_HIT_PANEL);
    assert_int_equal(xpr_hit(&P, P.panel.x - 2, P.panel.y + 2), XPR_HIT_OUTSIDE);
    in = ask("storage");
    in.update = 1;
    assert_int_equal(xpr_build(&in, 1000, 700, 120, 78, px, NULL, &P), 0);
    assert_true(has("Update \""));
    assert_true(has("no special permissions"));
}

static void test_hosts(void **s) {
    (void)s;
    static const struct { const char *p, *t; } k[] = {
        { "https://*.example.com/*", "Access your data for sites in the example.com domain" },
        { "*://www.example.com/a", "Access your data for www.example.com" },
        { "http://*/*", "Access your data for all websites" },
        { "https://b\"d<x>/", "Access your data for some websites" },
        { "bookmarks", "Read and modify bookmarks" },
        { "storage", "" }, { "", "" }, { "://", "" },
    };
    char b[XPR_ROW_MAX];
    for (size_t i = 0; i < sizeof k / sizeof k[0]; ++i) {
        assert_int_equal(xpr_permission_text(k[i].p, strlen(k[i].p), b, sizeof b), strlen(k[i].t));
        assert_string_equal(b, k[i].t);
    }
}

static void test_nothing_is_hidden(void **s) {
    (void)s;
    char perms[4096] = "";
    for (int i = 0; i < 40; ++i) {
        char one[64];
        snprintf(one, sizeof one, "%shttps://site%d.example/*", i ? ", " : "", i);
        strcat(perms, one);
    }
    static const double heights[] = { 260, 300, 420, 700, 4000 };
    for (size_t h = 0; h < 5; ++h) {
        xpr_in in = ask(perms);
        assert_int_equal(xpr_build(&in, 900, heights[h], 100, 78, px, NULL, &P), 0);
        inside();
        assert_true(P.panel.y + P.panel.h <= heights[h]);
        int shown = 0, more = -1;
        for (int i = 0; i < P.n_rows; ++i) {
            if (strstr(P.rows[i].text, "Access your data for site") != NULL) ++shown;
            (void)sscanf(P.rows[i].text, "And %d more", &more);
        }
        assert_int_equal(shown + more, 40);
    }
    xpr_in in = ask("tabs, bookmarks");
    in.perms_more = 7;                                 /* xi_check had no room for these */
    assert_int_equal(xpr_build(&in, 900, 700, 100, 78, px, NULL, &P), 0);
    assert_true(has("Read and modify bookmarks"));
    assert_true(has("And 7 more permissions"));
}

static void test_hash_and_warning(void **s) {
    (void)s;
    xpr_in in = ask("tabs");
    in.update = 1;
    in.sha256 = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";
    in.warn = "Warning: it is older than the one you have (2.0).";
    assert_int_equal(xpr_build(&in, 1000, 700, 120, 78, px, NULL, &P), 0);
    assert_true(has("SHA-256"));
    char all[256] = "";
    int warn = 0;
    for (int i = 0; i < P.n_rows; ++i) {
        warn |= P.rows[i].font == XPR_FONT_WARN;
        if (P.rows[i].font == XPR_FONT_DIM) strcat(all, P.rows[i].text);
    }
    assert_true(warn);
    assert_non_null(strstr(all, "cdef0123456789abcdef"));
    assert_int_equal(P.n_buttons, 2);
    inside();
    assert_int_equal(xpr_build(&in, 1000, 240, 120, 78, px, NULL, &P), 0);
    int shown = 0;
    for (int i = 0; i < P.n_rows; ++i) shown |= P.rows[i].font == XPR_FONT_WARN;
    if (!shown) assert_int_equal(P.n_buttons, 1);      /* no Add without having said it */
}

static void test_hostile_name(void **s) {
    (void)s;
    xpr_in in = ask("");
    in.name = "a\xe2\x80\xae" "b\n\x01\xe2\x81\xa6\xd8\x9c\xc3\xb1";
    assert_int_equal(xpr_build(&in, 900, 700, 100, 78, px, NULL, &P), 0);
    assert_string_equal(P.rows[0].text, "Add \"ab\xc3\xb1\"?");
    char big[4000];
    memset(big, 'W', sizeof big - 1);
    big[sizeof big - 1] = '\0';
    in.name = in.version = in.from = big;
    assert_int_equal(xpr_build(&in, 900, 700, 100, 78, px, NULL, &P), 0);
    assert_true(P.n_rows > 1);
    inside();
    in.name = NULL;
    assert_int_equal(xpr_build(&in, 900, 700, 100, 78, px, NULL, &P), 0);
    assert_true(has("Add \"extension\"?"));
}

static void test_other_stages(void **s) {
    (void)s;
    xpr_in in = { .stage = XPR_DOWNLOADING, .now = 50, .total = 200 };
    assert_int_equal(xpr_build(&in, 900, 700, 5000, 78, px, NULL, &P), 0);
    assert_true(P.frac == 0.25);
    assert_true(P.bar.w > 0 && P.bar.x + P.bar.w <= P.panel.x + P.panel.w);
    assert_true(P.panel.x + P.panel.w <= 900);
    assert_int_equal(P.buttons[0].act, XPR_ACT_CANCEL);
    in.total = 0;
    assert_int_equal(xpr_build(&in, 900, 700, 0, 78, px, NULL, &P), 0);
    assert_true(P.frac == -1.0);
    in = (xpr_in){ .stage = XPR_FAILED, .why = "The file is damaged." };
    assert_int_equal(xpr_build(&in, 900, 700, 0, 78, px, NULL, &P), 0);
    assert_true(has("The file is damaged."));
    assert_int_equal(P.buttons[0].act, XPR_ACT_OK);
    in.stage = XPR_NONE;
    assert_int_equal(xpr_build(&in, 900, 700, 0, 78, px, NULL, &P), -1);
    assert_int_equal(xpr_hit(&P, 0, 0), XPR_HIT_OUTSIDE);
    assert_int_equal(xpr_armed(1000, 1100), 0);
    assert_int_equal(xpr_armed(1000, 1000 + XPR_ARM_MS), 1);
    assert_int_equal(xpr_armed(1000, 900), 0);
}

static void test_api_origin(void **s) {
    (void)s;
    assert_true(aap_origin_ok("https://addons.mozilla.org"));
    assert_true(aap_origin_ok("https://addons.mozilla.org/en-US/firefox/"));
    static const char *const no[] = { NULL, "", "http://addons.mozilla.org/", "https://addons.mozilla.org.evil.example/",
        "https://addons.mozilla.org:444/", "https://addons.mozilla.org@evil.example/", "https://x.addons.mozilla.org/" };
    for (size_t i = 0; i < sizeof no / sizeof no[0]; ++i) assert_false(aap_origin_ok(no[i]));
}

static int parse(const char *t, aap_req *r) { return aap_parse(t, strlen(t), r); }

static void test_api_requests(void **s) {
    (void)s;
#define HEX32 "0123456789abcdef0123456789ABCDEF"
#define U "https://addons.mozilla.org/firefox/downloads/file/1/a.xpi"
    aap_req r;
    assert_int_equal(parse("get\nuBlock0@raymondhill.net", &r), 0);
    assert_int_equal(r.verb, AAP_GET);
    assert_string_equal(r.id, "uBlock0@raymondhill.net");
    assert_int_equal(parse("install\n" U "\nsha256:" HEX32 HEX32, &r), 0);
    assert_string_equal(r.url, U);
    assert_string_equal(r.sha256, "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef");
    assert_int_equal(parse("install\n" U "\n", &r), 0);
    assert_string_equal(r.sha256, "");
    assert_int_equal(parse("enable\nx@y\n0", &r), 0);
    assert_int_equal(r.on, 0);
    assert_int_equal(parse("uninstall\nx@y", &r), 0);
    static const char *const no[] = { "", "get", "get\n", "get\na\nb", "frob\na", "enable\nx", "enable\nx\n2",
        "install\nhttps://evil.example/a.xpi\n", "install\nhttps://addons.mozilla.org\n", "install\n" U, "install\n" U "\nsha256:12",
        "install\n" U "\nmd5:" HEX32, "get\na\x01" "b", "get\na\nb\nc\nd" };
    for (size_t i = 0; i < sizeof no / sizeof no[0]; ++i) {
        assert_int_equal(parse(no[i], &r), -1);
        assert_int_equal(r.verb, AAP_NONE);
    }
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_ask_says_what_firefox_says), cmocka_unit_test(test_hosts),
        cmocka_unit_test(test_nothing_is_hidden), cmocka_unit_test(test_hash_and_warning), cmocka_unit_test(test_hostile_name),
        cmocka_unit_test(test_other_stages), cmocka_unit_test(test_api_origin), cmocka_unit_test(test_api_requests),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
