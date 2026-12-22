/* Suite for ext_action (spec/ext_action.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ext_action.h"

static xc_action *from(const char *manifest) {
    jsl_doc *d = jsl_parse(manifest, strlen(manifest), JSL_COMMENTS);
    assert_non_null(d);
    xc_action *a = xc_new(d, jsl_root(d));
    jsl_free(d);
    assert_non_null(a);
    return a;
}

/* The answer of a call, or its message after "!". */
static const char *run(xc_action *a, const char *what, const char *args) {
    static char out[2048];
    jsl_doc *d = jsl_parse(args, strlen(args), 0);
    assert_non_null(d);
    char *json = NULL;
    const char *why = NULL;
    int changed = 0, rc = xc_call(a, what, d, jsl_root(d), &json, &changed, &why);
    jsl_free(d);
    assert_int_equal(rc == 0, json != NULL);
    if (rc != 0) { assert_non_null(why); assert_int_equal(changed, 0); }
    (void)snprintf(out, sizeof out, "%s%s", rc == 0 ? "" : "!", rc == 0 ? json : why);
    free(json);
    return out;
}
#define SAYS(what, args, answer) assert_string_equal(run(a, what, args), answer)
#define DOES(what, args) assert_string_equal(run(a, what, args), "null")
#define NO(what, args) assert_int_equal(run(a, what, args)[0], '!')

static xc_view look(const xc_action *a, uint32_t tab) { xc_view v; xc_view_of(a, tab, &v); return v; }

#define MANIFEST "{\"name\":\"x\",\"browser_action\":{\"default_title\":\"Dark\",\"default_popup\":\"ui/p.html\"," \
                 "\"default_icon\":{\"19\":\"i/19.png\",\"38\":\"/i/38.png\",\"64\":\"i/64.png\"}}}"

static void test_manifest(void **state) {
    (void)state;
    xc_action *a = from(MANIFEST);
    xc_view v = look(a, 1);
    assert_string_equal(v.title, "Dark");
    assert_string_equal(v.popup, "ui/p.html");
    assert_string_equal(v.icon, "i/38.png");
    assert_string_equal(v.badge, "");
    assert_int_equal(v.enabled, 1);
    assert_true(v.badge_bg == 0xffd90000u && v.badge_fg == 0xffffffffu);
    xc_free(a);
    a = from("{\"action\":{\"default_title\":\"__MSG_t__\"},\"icons\":{\"16\":\"a.png\",\"24\":\"./b.png\",\"x\":\"c.png\"}}");
    v = look(a, 0);
    assert_null(v.title);
    assert_null(v.popup);
    assert_string_equal(v.icon, "b.png");
    xc_free(a);
    a = from("{\"action\":{\"default_icon\":\"../up.png\",\"default_popup\":\"\"}}");
    assert_null(look(a, 0).icon);
    assert_null(look(a, 0).popup);
    xc_free(a);
    xc_view_of(NULL, 3, &v);
    assert_true(v.enabled && v.icon == NULL && v.badge[0] == '\0');
}

static void test_levels(void **state) {
    (void)state;
    xc_action *a = from(MANIFEST);
    DOES("setBadgeText", "[{\"text\":\"5\",\"tabId\":3}]");
    assert_string_equal(look(a, 3).badge, "5");
    assert_string_equal(look(a, 4).badge, "");
    DOES("setBadgeText", "[{\"text\":\"9\"}]");
    assert_string_equal(look(a, 3).badge, "5");
    assert_string_equal(look(a, 4).badge, "9");
    SAYS("getBadgeText", "[{\"tabId\":3}]", "\"5\"");
    SAYS("getBadgeText", "[{}]", "\"9\"");
    DOES("setBadgeText", "[{\"text\":\"\",\"tabId\":4}]");      /* "" is a value: no badge on 4 */
    assert_string_equal(look(a, 4).badge, "");
    DOES("setBadgeText", "[{\"text\":null,\"tabId\":4}]");      /* null gives it back */
    assert_string_equal(look(a, 4).badge, "9");
    assert_int_equal(xc_tab_reset(a, 3, 0), 1);
    assert_int_equal(xc_tab_reset(a, 3, 0), 0);
    assert_string_equal(look(a, 3).badge, "9");
    DOES("setTitle", "[{\"title\":\"T\\n\\u0001x\"}]");
    assert_string_equal(look(a, 1).title, "T  x");
    DOES("setTitle", "[{\"title\":null}]");
    assert_string_equal(look(a, 1).title, "Dark");
    xc_free(a);
}

/* uBlock Origin counts while the page loads: the new document keeps that, not the old page's. */
static void test_load_keeps_what_is_new(void **state) {
    (void)state;
    xc_action *a = from(MANIFEST);
    DOES("setBadgeText", "[{\"text\":\"old\",\"tabId\":3}]");
    DOES("setTitle", "[{\"title\":\"old\",\"tabId\":3}]");
    xc_tab_load(a, 3);
    assert_string_equal(look(a, 3).badge, "old");
    DOES("setBadgeText", "[{\"text\":\"new\",\"tabId\":3}]");
    assert_int_equal(xc_tab_reset(a, 3, 0), 1);
    assert_string_equal(look(a, 3).badge, "new");
    assert_string_equal(look(a, 3).title, "Dark");
    assert_int_equal(xc_tab_reset(a, 3, 0), 1);                 /* no load announced: everything */
    assert_string_equal(look(a, 3).badge, "");
    DOES("setBadgeText", "[{\"text\":\"x\",\"tabId\":3}]");
    xc_tab_load(a, 3);
    DOES("setBadgeText", "[{\"text\":\"y\",\"tabId\":3}]");
    assert_int_equal(xc_tab_reset(a, 3, 1), 1);                 /* closed */
    assert_string_equal(look(a, 3).badge, "");
    xc_free(a);
}

static void test_popup_and_enabled(void **state) {
    (void)state;
    xc_action *a = from(MANIFEST);
    DOES("setPopup", "[{\"popup\":\"\"}]");
    assert_null(look(a, 1).popup);
    SAYS("getPopup", "[{}]", "\"\"");
    DOES("setPopup", "[{\"popup\":\"moz-extension://some-id/q.html?tab=2#x\",\"tabId\":2}]");
    assert_string_equal(look(a, 2).popup, "q.html?tab=2#x");
    NO("setPopup", "[{\"popup\":\"https://evil.example/\"}]");
    NO("setPopup", "[{\"popup\":\"../../etc/passwd\",\"tabId\":2}]");
    NO("setPopup", "[{\"popup\":\"q.html?a b\"}]");
    assert_string_equal(look(a, 2).popup, "q.html?tab=2#x");
    DOES("disable", "[2]");
    SAYS("isEnabled", "[{\"tabId\":2}]", "false");
    SAYS("isEnabled", "[{}]", "true");
    DOES("enable", "[2]");
    assert_int_equal(look(a, 2).enabled, 1);
    DOES("hide", "[]");
    assert_int_equal(look(a, 7).enabled, 0);
    assert_int_equal(look(a, 2).enabled, 1);
    xc_free(a);
}

static void test_colors(void **state) {
    (void)state;
    xc_action *a = from(MANIFEST);
    DOES("setBadgeBackgroundColor", "[{\"color\":\"#ffee00\"}]");
    SAYS("getBadgeBackgroundColor", "[{}]", "[255,238,0,255]");
    SAYS("getBadgeTextColor", "[{}]", "[0,0,0,255]");           /* reads on yellow */
    DOES("setBadgeTextColor", "[{\"color\":[1,2,3,4],\"tabId\":5}]");
    SAYS("getBadgeTextColor", "[{\"tabId\":5}]", "[1,2,3,4]");
    DOES("setBadgeBackgroundColor", "[{\"color\":null}]");
    SAYS("getBadgeBackgroundColor", "[{}]", "[217,0,0,255]");
    NO("setBadgeBackgroundColor", "[{\"color\":\"nope\"}]");
    NO("setBadgeBackgroundColor", "[{\"color\":[1,2]}]");
    NO("setBadgeBackgroundColor", "[{\"color\":[1,2,3,256]}]");
    NO("setBadgeBackgroundColor", "[{\"color\":[1,2,\"3\"]}]");
    xc_free(a);
}

static void test_icon(void **state) {
    (void)state;
    xc_action *a = from(MANIFEST);
    DOES("setIcon", "[{\"path\":{\"16\":\"off/16.png\",\"32\":\"off/32.png\"},\"tabId\":2}]");
    assert_string_equal(look(a, 2).icon, "off/32.png");
    assert_string_equal(look(a, 1).icon, "i/38.png");
    NO("setIcon", "[{\"path\":\"../x.png\",\"tabId\":2}]");
    NO("setIcon", "[{\"path\":7}]");
    assert_string_equal(look(a, 2).icon, "off/32.png");
    DOES("setIcon", "[{\"rgba\":{\"w\":2,\"h\":1,\"data\":\"AQIDBAUGBwg=\"}}]");
    xc_view v = look(a, 1);
    assert_null(v.icon);
    assert_int_equal(v.icon_w, 2);
    assert_int_equal(v.icon_h, 1);
    assert_int_equal(v.rgba[7], 8);
    uint64_t was = v.icon_serial;
    NO("setIcon", "[{\"rgba\":{\"w\":2,\"h\":2,\"data\":\"AQIDBAUGBwg=\"}}]");
    NO("setIcon", "[{\"rgba\":{\"w\":4000,\"h\":4000,\"data\":\"\"}}]");
    assert_true(look(a, 1).icon_serial == was);
    DOES("setIcon", "[{\"rgba\":{\"w\":1,\"h\":2,\"data\":\"AQIDBAUGBwg=\"}}]");
    assert_true(look(a, 1).icon_serial != was);
    DOES("setIcon", "[{}]");                                    /* nothing named: back to the manifest's */
    assert_string_equal(look(a, 1).icon, "i/38.png");
    xc_free(a);
}

static void test_refusals_and_bounds(void **state) {
    (void)state;
    xc_action *a = from(MANIFEST);
    NO("setBadgeText", "[]");
    NO("setBadgeText", "[\"5\"]");
    NO("setBadgeText", "[{\"text\":5}]");
    NO("setBadgeText", "[{\"text\":\"5\",\"tabId\":\"3\"}]");
    NO("setBadgeText", "[{\"text\":\"5\",\"tabId\":-1}]");
    NO("setBadgeText", "[{\"text\":\"5\",\"tabId\":1.5}]");
    NO("disable", "[\"x\"]");
    NO("fly", "[{}]");
    NO("getNothing", "[{}]");
    char call[256];
    /* 31 bytes, then a 2-byte character across the bound: it is left out whole */
    DOES("setBadgeText", "[{\"text\":\"aaaaaaaaaabbbbbbbbbbccccccccccd\\u00e9\"}]");
    assert_string_equal(look(a, 1).badge, "aaaaaaaaaabbbbbbbbbbccccccccccd");
    for (unsigned t = 1; t <= XC_MAX_TABS; ++t) {
        (void)snprintf(call, sizeof call, "[{\"text\":\"%u\",\"tabId\":%u}]", t, t);
        DOES("setBadgeText", call);
    }
    jsl_doc *d = jsl_parse("[{\"text\":\"z\",\"tabId\":9999}]", 28, 0);
    char *json = NULL;
    const char *why = NULL;
    int ch = 0;
    assert_int_equal(xc_call(a, "setBadgeText", d, jsl_root(d), &json, &ch, &why), -1);
    jsl_free(d);
    assert_string_equal(look(a, 256).badge, "256");
    assert_int_equal(xc_tab_reset(a, 1, 0), 1);
    assert_string_equal(look(a, 256).badge, "256");
    xc_free(a);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_manifest),
        cmocka_unit_test(test_levels),
        cmocka_unit_test(test_load_keeps_what_is_new),
        cmocka_unit_test(test_popup_and_enabled),
        cmocka_unit_test(test_colors),
        cmocka_unit_test(test_icon),
        cmocka_unit_test(test_refusals_and_bounds),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
