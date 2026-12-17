/*
 * test_ext_api -- the parent-side WebExtension API state (spec/ext_background.md 4b).
 */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>

#include "ext_api.h"

static const char MANIFEST[] =
    "{\"manifest_version\":3,\"name\":\"A\",\"version\":\"1\","
    "\"permissions\":[\"storage\",\"scripting\",\"declarativeNetRequest\"],"
    "\"host_permissions\":[\"<all_urls>\"],"
    "\"declarative_net_request\":{\"rule_resources\":["
    "{\"id\":\"main\",\"enabled\":true,\"path\":\"a.json\"},{\"id\":\"extra\",\"enabled\":false,\"path\":\"b.json\"}]}}";

/* Runs call on ext 0 and returns the answer (static buffer), prefixed "E:" for an error. */
static const char *call(xa_state *s, const char *c) {
    static char buf[4096];
    xa_result r;
    assert_int_equal(xa_call(s, 0, c, strlen(c), &r), 0);
    snprintf(buf, sizeof buf, "%s%.*s", r.error ? "E:" : "", (int)r.len, r.json);
    xa_result_free(&r);
    return buf;
}

static xa_state *fresh(void) {
    xa_state *s = xa_new();
    assert_non_null(s);
    assert_int_equal(xa_add_ext(s, 0, MANIFEST, sizeof MANIFEST - 1), 0);
    assert_int_equal(xa_add_ext(s, 1, MANIFEST, sizeof MANIFEST - 1), 0);
    return s;
}

static void test_storage(void **state) {
    (void)state;
    xa_state *s = fresh();
    assert_string_equal(call(s, "[\"storage.local.set\",[{\"a\":1,\"b\":{\"x\":[1,\"two\"]},\"c\":null}]]"), "null");
    assert_string_equal(call(s, "[\"storage.local.get\",[\"a\"]]"), "{\"a\":1}");
    assert_string_equal(call(s, "[\"storage.local.get\",[[\"b\",\"zz\"]]]"), "{\"b\":{\"x\":[1,\"two\"]}}");
    assert_string_equal(call(s, "[\"storage.local.get\",[{\"a\":9,\"zz\":7}]]"), "{\"a\":1,\"zz\":7}");
    assert_string_equal(call(s, "[\"storage.local.get\",[null]]"), "{\"a\":1,\"b\":{\"x\":[1,\"two\"]},\"c\":null}");
    assert_string_equal(call(s, "[\"storage.local.get\",[]]"), "{\"a\":1,\"b\":{\"x\":[1,\"two\"]},\"c\":null}");
    assert_string_equal(call(s, "[\"storage.local.set\",[{\"a\":2}]]"), "null");     /* overwrite keeps order */
    assert_string_equal(call(s, "[\"storage.local.getKeys\",[]]"), "[\"a\",\"b\",\"c\"]");
    assert_string_equal(call(s, "[\"storage.local.remove\",[[\"a\",\"c\"]]]"), "null");
    assert_string_equal(call(s, "[\"storage.local.get\",[null]]"), "{\"b\":{\"x\":[1,\"two\"]}}");
    assert_string_equal(call(s, "[\"storage.local.remove\",[\"b\"]]"), "null");
    assert_string_equal(call(s, "[\"storage.local.get\",[null]]"), "{}");
    /* areas are separate, and so are extensions */
    assert_string_equal(call(s, "[\"storage.session.set\",[{\"k\":\"v\"}]]"), "null");
    assert_string_equal(call(s, "[\"storage.local.get\",[\"k\"]]"), "{}");
    xa_result r;
    assert_int_equal(xa_call(s, 1, "[\"storage.session.get\",[\"k\"]]", 29, &r), 0);
    assert_memory_equal(r.json, "{}", 2);
    xa_result_free(&r);
    assert_string_equal(call(s, "[\"storage.session.clear\",[]]"), "null");
    assert_string_equal(call(s, "[\"storage.session.get\",[null]]"), "{}");
    /* bad shapes are errors, never crashes */
    assert_true(strncmp(call(s, "[\"storage.local.set\",[5]]"), "E:", 2) == 0);
    assert_true(strncmp(call(s, "[\"storage.nope.get\",[]]"), "E:", 2) == 0);
    assert_true(strncmp(call(s, "{\"x\":1}"), "E:", 2) == 0);
    assert_true(strncmp(call(s, "[\"no.such.method\",[]]"), "E:", 2) == 0);
    xa_result q;
    assert_int_equal(xa_call(s, 7, "[\"storage.local.get\",[]]", 24, &q), -1);   /* undeclared extension */
    xa_free(s);
}

static void test_permissions_and_rulesets(void **state) {
    (void)state;
    xa_state *s = fresh();
    assert_string_equal(call(s, "[\"permissions.getAll\",[]]"),
                        "{\"permissions\":[\"storage\",\"scripting\",\"declarativeNetRequest\"],\"origins\":[\"\\u003call_urls>\"]}");
    assert_string_equal(call(s, "[\"permissions.contains\",[{\"origins\":[\"https://x.test/*\"]}]]"), "true");
    assert_string_equal(call(s, "[\"permissions.contains\",[{\"permissions\":[\"tabs\"]}]]"), "false");
    assert_string_equal(call(s, "[\"permissions.request\",[{\"permissions\":[\"tabs\"]}]]"), "false");
    assert_string_equal(call(s, "[\"permissions.remove\",[{\"permissions\":[\"storage\"]}]]"), "false");
    assert_string_equal(call(s, "[\"declarativeNetRequest.getEnabledRulesets\",[]]"), "[\"main\"]");
    xa_result r;
    const char *u = "[\"declarativeNetRequest.updateEnabledRulesets\",[{\"enableRulesetIds\":[\"extra\"],\"disableRulesetIds\":[\"main\"]}]]";
    assert_int_equal(xa_call(s, 0, u, strlen(u), &r), 0);
    assert_int_equal(r.error, 0);
    assert_int_equal(r.rulesets_changed, 1);
    xa_result_free(&r);
    assert_string_equal(call(s, "[\"declarativeNetRequest.getEnabledRulesets\",[]]"), "[\"extra\"]");
    assert_true(strncmp(call(s, "[\"declarativeNetRequest.updateEnabledRulesets\",[{\"enableRulesetIds\":[\"ghost\"]}]]"), "E:", 2) == 0);
    assert_string_equal(call(s, "[\"declarativeNetRequest.getDynamicRules\",[]]"), "[]");
    assert_string_equal(call(s, "[\"declarativeNetRequest.updateDynamicRules\",[{\"addRules\":[{\"id\":3,\"action\":{\"type\":\"block\"},\"condition\":{}},{\"id\":4,\"action\":{\"type\":\"block\"},\"condition\":{}}]}]]"), "null");
    assert_true(strncmp(call(s, "[\"declarativeNetRequest.updateDynamicRules\",[{\"addRules\":[{\"id\":3,\"action\":{\"type\":\"block\"},\"condition\":{}}]}]]"), "E:", 2) == 0);
    assert_string_equal(call(s, "[\"declarativeNetRequest.updateDynamicRules\",[{\"removeRuleIds\":[3]}]]"), "null");
    assert_string_equal(call(s, "[\"declarativeNetRequest.getDynamicRules\",[]]"),
                        "[{\"id\":4,\"action\":{\"type\":\"block\"},\"condition\":{}}]");
    assert_string_equal(call(s, "[\"declarativeNetRequest.getDynamicRules\",[{\"ruleIds\":[9]}]]"), "[]");
    assert_string_equal(call(s, "[\"declarativeNetRequest.getSessionRules\",[]]"), "[]");
    assert_string_equal(call(s, "[\"declarativeNetRequest.isRegexSupported\",[{\"regex\":\"a+\"}]]"),
                        "{\"isSupported\":false,\"reason\":\"syntaxError\"}");
    xa_free(s);
}

static void test_registered_content_scripts(void **state) {
    (void)state;
    xa_state *s = fresh();
    xa_result r;
    const char *reg = "[\"scripting.registerContentScripts\",[[{\"id\":\"css-specific\",\"js\":[\"/js/a.js\",\"js/b.js\"],"
                      "\"matches\":[\"https://*/*\"],\"excludeMatches\":[\"https://x.test/*\"],\"allFrames\":true,\"runAt\":\"document_start\"}]]]";
    assert_int_equal(xa_call(s, 0, reg, strlen(reg), &r), 0);
    assert_int_equal(r.error, 0);
    assert_int_equal(r.scripts_changed, 1);
    xa_result_free(&r);
    assert_true(strncmp(call(s, reg), "E:", 2) == 0);                       /* duplicate id */
    assert_string_equal(call(s, "[\"scripting.getRegisteredContentScripts\",[]]"),
        "[{\"id\":\"css-specific\",\"js\":[\"js/a.js\",\"js/b.js\"],\"matches\":[\"https://*/*\"],"
        "\"excludeMatches\":[\"https://x.test/*\"],\"allFrames\":true,\"runAt\":\"document_start\"}]");
    size_t n = 0;
    char *m = xa_scripts_manifest(s, 0, &n);
    assert_non_null(m);
    assert_string_equal(m, "[{\"matches\":[\"https://*/*\"],\"exclude_matches\":[\"https://x.test/*\"],"
                           "\"js\":[\"js/a.js\",\"js/b.js\"],\"all_frames\":true,\"run_at\":\"document_start\"}]");
    free(m);
    assert_string_equal(call(s, "[\"scripting.updateContentScripts\",[[{\"id\":\"css-specific\",\"allFrames\":false}]]]"), "null");
    m = xa_scripts_manifest(s, 0, &n);
    assert_non_null(strstr(m, "\"all_frames\":false"));
    free(m);
    assert_string_equal(call(s, "[\"scripting.getRegisteredContentScripts\",[{\"ids\":[\"nope\"]}]]"), "[]");
    assert_string_equal(call(s, "[\"scripting.unregisterContentScripts\",[]]"), "null");
    assert_string_equal(call(s, "[\"scripting.getRegisteredContentScripts\",[]]"), "[]");
    m = xa_scripts_manifest(s, 0, &n);
    assert_string_equal(m, "[]");
    free(m);
    /* an unsafe path is refused at registration, as in the manifest */
    assert_true(strncmp(call(s, "[\"scripting.registerContentScripts\",[[{\"id\":\"x\",\"js\":[\"../../etc/passwd\"],\"matches\":[\"<all_urls>\"]}]]]"), "E:", 2) == 0);
    xa_free(s);
}

static void test_wire(void **state) {
    (void)state;
    xa_state *s = fresh();
    char *rep = NULL;
    size_t rl = 0;
    xa_result f;
    const char *c = "a\t7\t[\"storage.local.set\",[{\"k\":1}]]";
    assert_int_equal(xa_wire(s, 0, c, strlen(c), &rep, &rl, &f), 1);
    assert_string_equal(rep, "b\t7\tnull");
    assert_int_equal(rl, 8);
    free(rep);
    c = "a\t8\t[\"storage.local.get\",[\"k\"]]";
    assert_int_equal(xa_wire(s, 0, c, strlen(c), &rep, &rl, &f), 1);
    assert_string_equal(rep, "b\t8\t{\"k\":1}");
    free(rep);
    c = "a\t9\t[\"nope.x\",[]]";
    assert_int_equal(xa_wire(s, 0, c, strlen(c), &rep, &rl, &f), 1);
    assert_string_equal(rep, "B\t9\t\"nope.x is not supported\"");
    free(rep);
    c = "a\t9\t[\"storage.local.get\",[]]";                 /* an extension never declared */
    assert_int_equal(xa_wire(s, 9, c, strlen(c), &rep, &rl, &f), 1);
    assert_non_null(rep);
    assert_true(rep[0] == 'B');
    free(rep);
    c = "a\t1\t[\"scripting.registerContentScripts\",[[{\"id\":\"q\",\"js\":[\"a.js\"],\"matches\":[\"<all_urls>\"]}]]]";
    assert_int_equal(xa_wire(s, 0, c, strlen(c), &rep, &rl, &f), 1);
    assert_int_equal(f.scripts_changed, 1);
    free(rep);
    /* not calls: routed elsewhere */
    assert_int_equal(xa_wire(s, 0, "m\t1\tnull", 8, &rep, &rl, &f), 0);
    assert_int_equal(xa_wire(s, 0, "r\t1\t1", 5, &rep, &rl, &f), 0);
    /* malformed calls: dropped */
    assert_int_equal(xa_wire(s, 0, "a\tx\t[]", 6, &rep, &rl, &f), 1);
    assert_null(rep);
    assert_int_equal(xa_wire(s, 0, "a\t99999999999999999999\t[]", 26, &rep, &rl, &f), 1);
    assert_null(rep);
    assert_int_equal(xa_wire(s, 0, "a\t1", 3, &rep, &rl, &f), 0);
    xa_free(s);
}

static void test_inject(void **state) {
    (void)state;
    xa_state *s = fresh();
    xa_result r;
    const char *c = "[\"scripting.executeScript\",[{\"target\":{\"tabId\":7,\"frameIds\":[0,12]},"
                    "\"files\":[\"/js/a.js\",\"b.js\"],\"injectImmediately\":true}]]";
    assert_int_equal(xa_call(s, 0, c, strlen(c), &r), 0);
    assert_int_equal(r.error, 0);
    assert_string_equal(r.json, "[{\"frameId\":0,\"result\":null},{\"frameId\":12,\"result\":null}]");
    assert_int_equal(r.n_targets, 2);
    assert_int_equal(r.targets[0], 7);
    assert_int_equal(r.targets[1], 12);
    assert_int_equal(r.n_files, 2);
    assert_string_equal(r.files[0], "js/a.js");
    assert_null(r.code);
    assert_int_equal(r.inject_css, 0);
    xa_result_free(&r);
    c = "[\"scripting.insertCSS\",[{\"target\":{\"tabId\":3},\"css\":\"p{color:red}\"}]]";
    assert_int_equal(xa_call(s, 0, c, strlen(c), &r), 0);
    assert_int_equal(r.inject_css, 1);
    assert_int_equal(r.n_targets, 1);
    assert_int_equal(r.targets[0], 3);
    assert_memory_equal(r.code, "p{color:red}", 12);
    xa_result_free(&r);
    c = "[\"scripting.insertCSS\",[{\"target\":{\"tabId\":3},\"css\":\"p{}\",\"origin\":\"USER\"}]]";
    assert_int_equal(xa_call(s, 0, c, strlen(c), &r), 0);
    assert_int_equal(r.inject_css, 2);
    xa_result_free(&r);
    /* refused: no tab, an unsafe path, nothing to inject -- and nothing is injected */
    assert_true(strncmp(call(s, "[\"scripting.executeScript\",[{\"target\":{},\"files\":[\"a.js\"]}]]"), "E:", 2) == 0);
    assert_true(strncmp(call(s, "[\"scripting.executeScript\",[{\"target\":{\"tabId\":1},\"files\":[\"../a.js\"]}]]"), "E:", 2) == 0);
    assert_true(strncmp(call(s, "[\"scripting.executeScript\",[{\"target\":{\"tabId\":1}}]]"), "E:", 2) == 0);
    char *rep = NULL;
    size_t rl = 0;
    const char *w = "a\t4\t[\"scripting.executeScript\",[{\"target\":{\"tabId\":1},\"files\":[\"../a.js\"]}]]";
    assert_int_equal(xa_wire(s, 0, w, strlen(w), &rep, &rl, &r), 1);
    assert_int_equal(rep[0], 'B');
    assert_int_equal(r.n_targets, 0);
    assert_int_equal(r.n_files, 0);
    free(rep);
    xa_result_free(&r);
    w = "a\t5\t[\"scripting.executeScript\",[{\"target\":{\"tabId\":9},\"code\":\"(f)()\"}]]";
    assert_int_equal(xa_wire(s, 0, w, strlen(w), &rep, &rl, &r), 1);
    assert_int_equal(r.n_targets, 1);
    assert_memory_equal(r.code, "(f)()", 5);
    free(rep);
    xa_result_free(&r);
    size_t ml = 0;
    char *m = xa_inject_message(0, "a(\"<x>\")\n", 9, &ml);
    assert_string_equal(m, "e\t0\t{\"css\":0,\"code\":\"a(\\\"\\u003cx>\\\")\\u000a\"}");
    assert_int_equal(ml, strlen(m));
    free(m);
    m = xa_inject_message(2, "p{}", 3, &ml);
    assert_string_equal(m, "e\t0\t{\"css\":2,\"code\":\"p{}\"}");
    free(m);
    xa_free(s);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_storage),
        cmocka_unit_test(test_permissions_and_rulesets),
        cmocka_unit_test(test_registered_content_scripts),
        cmocka_unit_test(test_wire),
        cmocka_unit_test(test_inject),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
