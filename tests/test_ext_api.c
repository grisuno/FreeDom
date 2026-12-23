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
#include "webext.h"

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
    {   /* at most XA_MAX_REGEX_RULES regex rules over dynamic + session (Chrome) */
        size_t cap = 128 * (XA_MAX_REGEX_RULES + 1) + 128, n = 0;
        char *q = (char *)malloc(cap);
        assert_non_null(q);
        n += (size_t)snprintf(q + n, cap - n, "[\"declarativeNetRequest.updateDynamicRules\",[{\"addRules\":[");
        for (unsigned i = 0; i < XA_MAX_REGEX_RULES; ++i)
            n += (size_t)snprintf(q + n, cap - n, "%s{\"id\":%u,\"action\":{\"type\":\"block\"},\"condition\":{\"regexFilter\":\"a\"}}",
                                  i ? "," : "", 1000 + i);
        n += (size_t)snprintf(q + n, cap - n, "]}]]");
        assert_true(n < cap);
        assert_string_equal(call(s, q), "null");
        assert_string_equal(call(s, "[\"declarativeNetRequest.updateSessionRules\",[{\"addRules\":[{\"id\":9,\"action\":{\"type\":\"block\"},\"condition\":{\"regexFilter\":\"b\"}}]}]]"),
                            "E:\"The number of regex rules exceeds the maximum\"");
        assert_string_equal(call(s, "[\"declarativeNetRequest.updateSessionRules\",[{\"addRules\":[{\"id\":9,\"action\":{\"type\":\"block\"},\"condition\":{\"urlFilter\":\"b\"}}]}]]"), "null");
        assert_string_equal(call(s, "[\"declarativeNetRequest.updateSessionRules\",[{\"removeRuleIds\":[9]}]]"), "null");
        n = (size_t)snprintf(q, cap, "[\"declarativeNetRequest.updateDynamicRules\",[{\"removeRuleIds\":[");
        for (unsigned i = 0; i < XA_MAX_REGEX_RULES; ++i) n += (size_t)snprintf(q + n, cap - n, "%s%u", i ? "," : "", 1000 + i);
        snprintf(q + n, cap - n, "]}]]");
        assert_string_equal(call(s, q), "null");
        free(q);
    }
    assert_string_equal(call(s, "[\"declarativeNetRequest.getDynamicRules\",[]]"),
                        "[{\"id\":4,\"action\":{\"type\":\"block\"},\"condition\":{}}]");
    assert_string_equal(call(s, "[\"declarativeNetRequest.getDynamicRules\",[{\"ruleIds\":[9]}]]"), "[]");
    assert_string_equal(call(s, "[\"declarativeNetRequest.getSessionRules\",[]]"), "[]");
    assert_string_equal(call(s, "[\"declarativeNetRequest.isRegexSupported\",[{\"regex\":\"a+\"}]]"),
                        "{\"isSupported\":true}");
    assert_string_equal(call(s, "[\"declarativeNetRequest.isRegexSupported\",[{\"regex\":\"(a)\\\\1\"}]]"),
                        "{\"isSupported\":false,\"reason\":\"syntaxError\"}");
    assert_string_equal(call(s, "[\"declarativeNetRequest.isRegexSupported\",[{\"regex\":\"(a{1000}){1000}\"}]]"),
                        "{\"isSupported\":false,\"reason\":\"memoryLimitExceeded\"}");
    /* the state the store rebuilds from (spec/dnr.md 1b): enabled ids, then dynamic + session rules */
    assert_string_equal(call(s, "[\"declarativeNetRequest.updateSessionRules\",[{\"addRules\":[{\"id\":7,\"action\":{\"type\":\"block\"},\"condition\":{}}]}]]"), "null");
    char *ids = NULL, *rules = NULL;
    size_t il = 0, rl = 0;
    assert_int_equal(xa_net_state(s, 0, &ids, &il, &rules, &rl), 0);
    assert_string_equal(ids, "[\"extra\"]");
    assert_string_equal(rules, "[{\"id\":4,\"action\":{\"type\":\"block\"},\"condition\":{}},"
                               "{\"id\":7,\"action\":{\"type\":\"block\"},\"condition\":{}}]");
    assert_int_equal(il, strlen(ids));
    assert_int_equal(rl, strlen(rules));
    free(ids);
    free(rules);
    assert_int_equal(xa_net_state(s, 9, &ids, &il, &rules, &rl), -1);
    assert_null(ids);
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

/* scripting, contentScripts and userScripts keep separate registries; the last two take source text. */
static void test_script_namespaces_and_worlds(void **state) {
    (void)state;
    xa_state *s = fresh();
    size_t n = 0;
    assert_string_equal(call(s, "[\"scripting.registerContentScripts\",[[{\"id\":\"a\",\"js\":[\"a.js\"],\"matches\":[\"https://*/*\"],\"world\":\"MAIN\"}]]]"), "null");
    assert_true(strncmp(call(s, "[\"scripting.registerContentScripts\",[[{\"id\":\"b\",\"js\":[\"a.js\"],\"matches\":[\"https://*/*\"],\"world\":\"USER_SCRIPT\"}]]]"), "E:", 2) == 0);
    assert_true(strncmp(call(s, "[\"scripting.registerContentScripts\",[[{\"id\":\"b\",\"js\":[{\"code\":\"1\"}],\"matches\":[\"https://*/*\"]}]]]"), "E:", 2) == 0);
    assert_string_equal(call(s, "[\"userScripts.register\",[[{\"id\":\"a\",\"js\":[{\"file\":\"/u.js\"},{\"code\":\"go(1)\"}],"
        "\"matches\":[\"https://a.test/*\"],\"includeGlobs\":[\"*x*\"]}]]]"), "null");
    assert_true(strncmp(call(s, "[\"userScripts.register\",[[{\"id\":\"c\",\"js\":[{\"file\":\"../u.js\"}],\"matches\":[\"https://*/*\"]}]]]"), "E:", 2) == 0);
    char *m = xa_scripts_manifest(s, 0, &n);
    assert_string_equal(m, "[{\"matches\":[\"https://*/*\"],\"js\":[\"a.js\"],\"world\":\"MAIN\"},"
        "{\"matches\":[\"https://a.test/*\"],\"include_globs\":[\"*x*\"],\"js\":[\"u.js\",{\"code\":\"go(1)\"}],\"world\":\"USER_SCRIPT\"}]");
    wx_manifest w;
    assert_int_equal(wx_cscripts_parse(m, n, &w), WX_OK);
    assert_int_equal(w.n_scripts, 2);
    assert_int_equal(w.scripts[0].world, WX_WORLD_MAIN);
    assert_int_equal(w.scripts[1].world, WX_WORLD_USER);
    assert_int_equal(w.scripts[1].js_code, 2);
    assert_string_equal(w.scripts[1].js.v[1], "go(1)");
    wx_manifest_free(&w);
    free(m);
    assert_string_equal(call(s, "[\"userScripts.getScripts\",[]]"),
        "[{\"id\":\"a\",\"js\":[{\"file\":\"u.js\"},{\"code\":\"go(1)\"}],\"matches\":[\"https://a.test/*\"],"
        "\"includeGlobs\":[\"*x*\"],\"world\":\"USER_SCRIPT\"}]");
    assert_string_equal(call(s, "[\"userScripts.unregister\",[]]"), "null");
    assert_string_equal(call(s, "[\"userScripts.getScripts\",[]]"), "[]");
    assert_non_null(strstr(call(s, "[\"scripting.getRegisteredContentScripts\",[]]"), "\"world\":\"MAIN\""));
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
    assert_non_null(f.changes);        /* the result owns the onChanged message */
    free(rep);
    xa_result_free(&f);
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
    xa_state *s = fresh();   /* host_permissions <all_urls> */
    xa_frame fr[2] = { { 12, "https://f.test/" }, { 13, "about:blank" } };
    xa_tab t[2] = { { .id = 7, .active = 1, .url = "https://a.test/x", .title = "A", .frames = fr, .nframes = 2 },
                    { .id = 9, .index = 1, .url = "about:preferences", .title = "S" } };
    assert_int_equal(xa_set_tabs(s, t, 2), 1);
    xa_result r;
    const char *c = "[\"scripting.executeScript\",[{\"target\":{\"tabId\":7,\"frameIds\":[0,12,12]},"
                    "\"files\":[\"/js/a.js\",\"b.js\"],\"injectImmediately\":true}]]";
    assert_int_equal(xa_call(s, 0, c, strlen(c), &r), 0);
    assert_int_equal(r.error, 0);
    assert_int_equal(r.n_targets, 2);
    assert_int_equal(r.targets[0], 7);
    assert_int_equal(r.frames[0], 0);
    assert_int_equal(r.targets[1], 12);
    assert_int_equal(r.frames[1], 12);
    assert_int_equal(r.n_files, 2);
    assert_string_equal(r.files[0], "js/a.js");
    assert_null(r.code);
    assert_int_equal(r.inject_css, 0);
    assert_int_equal(r.inject_main, 0);
    xa_result_free(&r);
    c = "[\"scripting.executeScript\",[{\"target\":{\"tabId\":7,\"allFrames\":true},\"code\":\"1\",\"world\":\"MAIN\"}]]";
    assert_int_equal(xa_call(s, 0, c, strlen(c), &r), 0);
    assert_int_equal(r.n_targets, 3);
    assert_int_equal(r.targets[2], 13);
    assert_int_equal(r.inject_main, 1);
    xa_result_free(&r);
    c = "[\"scripting.insertCSS\",[{\"target\":{\"tabId\":7},\"css\":\"p{color:red}\"}]]";
    assert_int_equal(xa_call(s, 0, c, strlen(c), &r), 0);
    assert_int_equal(r.inject_css, 1);
    assert_int_equal(r.inject_remove, 0);
    assert_int_equal(r.n_targets, 1);
    assert_int_equal(r.targets[0], 7);
    assert_memory_equal(r.code, "p{color:red}", 12);
    xa_result_free(&r);
    c = "[\"scripting.removeCSS\",[{\"target\":{\"tabId\":7},\"css\":\"p{}\",\"origin\":\"USER\"}]]";
    assert_int_equal(xa_call(s, 0, c, strlen(c), &r), 0);
    assert_int_equal(r.inject_css, 2);
    assert_int_equal(r.inject_remove, 1);
    xa_result_free(&r);
    /* refused, and nothing is injected */
    static const char *const no[] = {
        "[\"scripting.executeScript\",[{\"target\":{},\"files\":[\"a.js\"]}]]",
        "[\"scripting.executeScript\",[{\"target\":{\"tabId\":7},\"files\":[\"../a.js\"]}]]",
        "[\"scripting.executeScript\",[{\"target\":{\"tabId\":7}}]]",
        "[\"scripting.executeScript\",[{\"target\":{\"tabId\":8},\"code\":\"1\"}]]",
        "[\"scripting.executeScript\",[{\"target\":{\"tabId\":9},\"code\":\"1\"}]]",
        "[\"scripting.executeScript\",[{\"target\":{\"tabId\":7,\"frameIds\":[99]},\"code\":\"1\"}]]",
        "[\"scripting.executeScript\",[{\"target\":{\"tabId\":7,\"frameIds\":[]},\"code\":\"1\"}]]",
        "[\"scripting.executeScript\",[{\"target\":{\"tabId\":7,\"frameIds\":[0],\"allFrames\":true},\"code\":\"1\"}]]",
    };
    for (size_t i = 0; i < sizeof no / sizeof no[0]; ++i) assert_true(strncmp(call(s, no[i]), "E:", 2) == 0);
    char *rep = NULL;
    size_t rl = 0;
    const char *w = "a\t4\t[\"scripting.executeScript\",[{\"target\":{\"tabId\":7},\"files\":[\"../a.js\"]}]]";
    assert_int_equal(xa_wire(s, 0, w, strlen(w), &rep, &rl, &r), 1);
    assert_int_equal(rep[0], 'B');
    assert_int_equal(r.n_targets, 0);
    assert_int_equal(r.n_files, 0);
    free(rep);
    xa_result_free(&r);
    w = "a\t5\t[\"scripting.executeScript\",[{\"target\":{\"tabId\":7},\"code\":\"(f)()\"}]]";
    assert_int_equal(xa_wire(s, 0, w, strlen(w), &rep, &rl, &r), 1);
    assert_int_equal(r.n_targets, 1);
    assert_true(r.call == 5);
    assert_memory_equal(r.code, "(f)()", 5);
    free(rep);
    xa_result_free(&r);
    size_t ml = 0;
    memset(&r, 0, sizeof r);
    char *m = xa_inject_message(&r, 3, "a(\"<x>\")\n", 9, "{\"id\":\"q\"}", 10, &ml);
    assert_string_equal(m, "i\t3\t{\"css\":0,\"remove\":false,\"main\":false,\"code\":\"a(\\\"\\u003cx>\\\")\\u000a\",\"meta\":\"{\\\"id\\\":\\\"q\\\"}\"}");
    assert_int_equal(ml, strlen(m));
    free(m);
    xa_free(s);
}

/* Without a host permission only activeTab opens a page: that tab, that document, and the frames
 * of its own origin. "tabs" is not access. */
static void test_inject_permission(void **state) {
    (void)state;
    xa_state *s = xa_new();
    static const char M[] = "{\"manifest_version\":3,\"name\":\"U\",\"version\":\"1\",\"permissions\":[\"activeTab\",\"tabs\",\"scripting\"]}";
    static const char H[] = "{\"manifest_version\":3,\"name\":\"H\",\"version\":\"1\",\"permissions\":[\"scripting\"],\"host_permissions\":[\"https://f.test/*\"]}";
    assert_int_equal(xa_add_ext(s, 0, M, sizeof M - 1), 0);
    assert_int_equal(xa_add_ext(s, 1, H, sizeof H - 1), 0);
    xa_frame fr[4] = { { 21, "https://a.test/in" }, { 22, "https://f.test/" }, { 23, "about:srcdoc" }, { 24, "https://a.test.evil/" } };
    xa_tab t[1] = { { .id = 7, .active = 1, .url = "https://a.test/x", .title = "A", .frames = fr, .nframes = 4 } };
    assert_int_equal(xa_set_tabs(s, t, 1), 1);
    static const char ALL[] = "[\"scripting.executeScript\",[{\"target\":{\"tabId\":7,\"allFrames\":true},\"code\":\"1\"}]]";
    assert_true(strncmp(call(s, ALL), "E:\"Cannot access contents", 25) == 0);
    assert_int_equal(xa_may_inject(s, 0, 7), 0);
    assert_int_equal(xa_grant_active_tab(s, 0, 7), 0);
    xa_result r;
    assert_int_equal(xa_call(s, 0, ALL, sizeof ALL - 1, &r), 0);
    assert_int_equal(r.n_targets, 3);
    assert_int_equal(r.targets[1], 21);
    assert_int_equal(r.targets[2], 23);
    xa_result_free(&r);
    assert_int_equal(xa_may_inject(s, 0, 7), 1);
    assert_int_equal(xa_may_inject(s, 0, 22), 0);
    assert_int_equal(xa_may_inject(s, 0, 24), 0);   /* a prefix is not an origin */
    /* the frame only, by its own host permission */
    assert_int_equal(xa_call(s, 1, ALL, sizeof ALL - 1, &r), 0);
    assert_int_equal(r.n_targets, 1);
    assert_int_equal(r.targets[0], 22);
    xa_result_free(&r);
    t[0].url = "https://b.test/";   /* it navigated before the delivery */
    assert_int_equal(xa_set_tabs(s, t, 1), 1);
    assert_int_equal(xa_may_inject(s, 0, 7), 0);
    assert_int_equal(xa_may_inject(s, 0, 0), 0);
    assert_int_equal(xa_may_inject(s, 63, 7), 0);
    assert_int_equal(xa_may_inject(NULL, 0, 7), 0);
    xa_free(s);
}

/* storage.onChanged (spec/ext_background.md 4b): the change set of each write, ready to broadcast. */
static const char *changes(xa_state *s, const char *c, int *bg_only) {
    static char buf[4096];
    xa_result r;
    assert_int_equal(xa_call(s, 0, c, strlen(c), &r), 0);
    snprintf(buf, sizeof buf, "%.*s", (int)r.changes_len, r.changes ? r.changes : "");
    if (bg_only) *bg_only = r.changes_bg_only;
    xa_result_free(&r);
    return buf;
}

static void test_storage_changes(void **state) {
    (void)state;
    xa_state *s = fresh();
    int bg = -1;
    assert_string_equal(changes(s, "[\"storage.local.set\",[{\"a\":1,\"b\":\"x\"}]]", &bg),
        "c\t0\t{\"area\":\"local\",\"changes\":{\"a\":{\"newValue\":1},\"b\":{\"newValue\":\"x\"}}}");
    assert_int_equal(bg, 0);
    /* same value: no change for that key */
    assert_string_equal(changes(s, "[\"storage.local.set\",[{\"a\":1,\"b\":\"y\"}]]", NULL),
        "c\t0\t{\"area\":\"local\",\"changes\":{\"b\":{\"oldValue\":\"x\",\"newValue\":\"y\"}}}");
    assert_string_equal(changes(s, "[\"storage.local.set\",[{\"a\":1}]]", NULL), "");
    assert_string_equal(changes(s, "[\"storage.local.remove\",[[\"a\",\"zz\"]]]", NULL),
        "c\t0\t{\"area\":\"local\",\"changes\":{\"a\":{\"oldValue\":1}}}");
    assert_string_equal(changes(s, "[\"storage.local.clear\",[]]", NULL),
        "c\t0\t{\"area\":\"local\",\"changes\":{\"b\":{\"oldValue\":\"y\"}}}");
    assert_string_equal(changes(s, "[\"storage.local.clear\",[]]", NULL), "");
    assert_string_equal(changes(s, "[\"storage.session.set\",[{\"k\":true}]]", &bg),
        "c\t0\t{\"area\":\"session\",\"changes\":{\"k\":{\"newValue\":true}}}");
    assert_int_equal(bg, 1);
    assert_string_equal(changes(s, "[\"storage.local.get\",[null]]", NULL), "");
    /* a set over quota writes nothing at all, not the keys before the one that overflows */
    size_t chunk = (size_t)7 << 20;   /* under JSL_MAX_TEXT */
    char *big = (char *)malloc(chunk + 128);
    assert_non_null(big);
    xa_result r;
    for (int k = 0; k < 10; ++k) {   /* 9 x 7 MiB fit in 64 MiB; the 10th object must not */
        int n = k < 9 ? snprintf(big, 128, "[\"storage.sync.set\",[{\"f%d\":\"", k)
                      : snprintf(big, 128, "[\"storage.sync.set\",[{\"small\":1,\"huge\":\"");
        memset(big + n, 'q', chunk);
        strcpy(big + n + chunk, "\"}]]");
        assert_int_equal(xa_call(s, 0, big, strlen(big), &r), 0);
        assert_int_equal(r.error, k == 9);
        if (k == 9) assert_null(r.changes);
        xa_result_free(&r);
    }
    free(big);
    assert_string_equal(call(s, "[\"storage.sync.getKeys\",[]]"), "[\"f0\",\"f1\",\"f2\",\"f3\",\"f4\",\"f5\",\"f6\",\"f7\",\"f8\"]");
    static const char CLR[] = "[\"storage.sync.clear\",[]]";
    assert_int_equal(xa_call(s, 0, CLR, sizeof CLR - 1, &r), 0);
    xa_result_free(&r);
    assert_string_equal(call(s, "[\"storage.sync.get\",[null]]"), "{}");
    xa_free(s);
}

/* tabs.query / tabs.get over the window's real tabs; url/title only with the right permission. */
/* activeTab (spec/ext_pages.md 7): the user's click on the action button grants the url of THAT
 * tab, as it is now; navigating away or another tab does not inherit it. */
static void test_active_tab(void **state) {
    (void)state;
    xa_state *s = xa_new();
    static const char M[] = "{\"manifest_version\":3,\"name\":\"U\",\"version\":\"1\",\"permissions\":[\"activeTab\"]}";
    static const char N[] = "{\"manifest_version\":3,\"name\":\"N\",\"version\":\"1\",\"permissions\":[\"storage\"]}";
    assert_int_equal(xa_add_ext(s, 0, M, sizeof M - 1), 0);
    assert_int_equal(xa_add_ext(s, 1, N, sizeof N - 1), 0);
    xa_tab t[2] = { { .id = 11, .index = 0, .active = 0, .url = "https://a.test/x", .title = "A" }, { .id = 12, .index = 1, .active = 1, .url = "https://b.test/y", .title = "B" } };
    assert_int_equal(xa_set_tabs(s, t, 2), 1);
    assert_null(strstr(call(s, "[\"tabs.query\",[{\"active\":true}]]"), "\"url\""));   /* not yet */
    assert_int_equal(xa_grant_active_tab(s, 0, 12), 0);
    assert_non_null(strstr(call(s, "[\"tabs.query\",[{\"active\":true}]]"), "\"url\":\"https://b.test/y\""));
    assert_null(strstr(call(s, "[\"tabs.query\",[{}]]"), "a.test"));   /* only that tab */
    assert_int_equal(xa_grant_active_tab(s, 1, 12), 0);   /* no activeTab permission: nothing */
    xa_result r;
    static const char Q[] = "[\"tabs.query\",[{\"active\":true}]]";
    assert_int_equal(xa_call(s, 1, Q, sizeof Q - 1, &r), 0);
    assert_null(strstr(r.json, "\"url\""));
    xa_result_free(&r);
    t[1].url = "https://c.test/";   /* the tab navigated: the grant is gone */
    assert_int_equal(xa_set_tabs(s, t, 2), 1);
    assert_null(strstr(call(s, "[\"tabs.query\",[{\"active\":true}]]"), "\"url\""));
    assert_int_equal(xa_grant_active_tab(s, 0, 99), -1);   /* no such tab */
    assert_int_equal(xa_grant_active_tab(NULL, 0, 12), -1);
    xa_free(s);
}

/* tabs.reload/update/create/remove + runtime.openOptionsPage: actions for the window, the URL
 * checked here (http(s), an extension URL, or a package path; never javascript:/file:/data:). */
static void test_tab_actions(void **state) {
    (void)state;
    xa_state *s = fresh();
    xa_tab t[2] = { { .id = 11, .index = 0, .active = 0, .url = "https://a.test/x", .title = "A" }, { .id = 12, .index = 1, .active = 1, .url = "https://b.test/y", .title = "B" } };
    assert_int_equal(xa_set_tabs(s, t, 2), 1);
    xa_result r;
    struct { const char *call; int op; uint32_t id; const char *url; } ok[] = {
        { "[\"tabs.reload\",[11]]", XA_TAB_RELOAD, 11, NULL },
        { "[\"tabs.reload\",[]]", XA_TAB_RELOAD, 12, NULL },                 /* no id: the active tab */
        { "[\"tabs.update\",[11,{\"url\":\"https://c.test/\"}]]", XA_TAB_NAVIGATE, 11, "https://c.test/" },
        { "[\"tabs.update\",[{\"url\":\"/dash.html#x\"}]]", XA_TAB_NAVIGATE, 12, "dash.html#x" },
        { "[\"tabs.update\",[12,{\"active\":true}]]", XA_TAB_NONE, 0, NULL },   /* nothing to load */
        { "[\"tabs.update\",[11,{\"active\":true}]]", XA_TAB_FOCUS, 11, NULL },
        { "[\"tabs.goBack\",[11]]", XA_TAB_BACK, 11, NULL },
        { "[\"tabs.goForward\",[]]", XA_TAB_FORWARD, 12, NULL },
        { "[\"tabs.create\",[{\"url\":\"moz-extension://e/p.html\"}]]", XA_TAB_CREATE, 0, "moz-extension://e/p.html" },
        { "[\"tabs.create\",[{}]]", XA_TAB_CREATE, 0, NULL },                /* an empty new tab */
        { "[\"tabs.remove\",[11]]", XA_TAB_REMOVE, 11, NULL },
        { "[\"runtime.openOptionsPage\",[]]", XA_TAB_OPTIONS, 0, NULL },
    };
    for (size_t i = 0; i < sizeof ok / sizeof ok[0]; ++i) {
        assert_int_equal(xa_call(s, 0, ok[i].call, strlen(ok[i].call), &r), 0);
        assert_int_equal(r.error, 0);
        assert_int_equal(r.tab_op, ok[i].op);
        assert_int_equal(r.tab_id, ok[i].id);
        if (ok[i].url == NULL) assert_null(r.tab_url);
        else assert_string_equal(r.tab_url, ok[i].url);
        xa_result_free(&r);
    }
    /* tabs.create answers the Tab: the id the window will give it, right of the active one */
    xa_set_next_tab(s, 40);
    static const struct { const char *props, *want; int front; } NEW[] = {
        { "{\"url\":\"p.html?a#b\"}", "{\"id\":40,\"index\":2,\"windowId\":1,\"active\":true,", 1 },
        { "{\"url\":\"https://c.test/\",\"active\":false}", "{\"id\":40,\"index\":2,\"windowId\":1,\"active\":false,", 0 },
    };
    for (size_t i = 0; i < 2; ++i) {
        char req[128];
        snprintf(req, sizeof req, "[\"tabs.create\",[%s]]", NEW[i].props);
        assert_int_equal(xa_call(s, 0, req, strlen(req), &r), 0);
        assert_int_equal(r.tab_op, XA_TAB_CREATE);
        assert_int_equal(r.tab_id, 40);
        assert_int_equal(r.tab_front, NEW[i].front);
        assert_true(strncmp(r.json, NEW[i].want, strlen(NEW[i].want)) == 0);
        assert_non_null(strstr(r.json, i == 0 ? "\"url\":\"p.html?a#b\"" : "\"url\":\"https://c.test/\""));
        xa_result_free(&r);
    }
    const char *bad[] = {
        "[\"tabs.update\",[11,{\"url\":\"javascript:alert(1)\"}]]",
        "[\"tabs.create\",[{\"url\":\"file:///etc/passwd\"}]]",
        "[\"tabs.create\",[{\"url\":\"data:text/html,x\"}]]",
        "[\"tabs.create\",[{\"url\":\"../x.html\"}]]",
        "[\"tabs.update\",[99,{\"url\":\"https://c.test/\"}]]",      /* no such tab */
        "[\"tabs.reload\",[99]]",
        "[\"tabs.remove\",[\"x\"]]",
        "[\"tabs.create\",[{\"url\":7}]]",
    };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; ++i) {
        assert_int_equal(xa_call(s, 0, bad[i], strlen(bad[i]), &r), 0);
        assert_int_equal(r.error, 1);
        assert_int_equal(r.tab_op, XA_TAB_NONE);
        xa_result_free(&r);
    }
    xa_free(s);
}

static void test_tabs(void **state) {
    (void)state;
    xa_state *s = fresh();   /* host_permissions <all_urls> */
    xa_tab t[3] = { { .id = 11, .index = 0, .active = 0, .url = "https://a.test/x", .title = "A" }, { .id = 12, .index = 1, .active = 1, .url = "https://b.test/y", .title = "B\"q" },
                    { .id = 13, .index = 2, .active = 0, .url = "about:preferences", .title = "Settings" } };
    assert_int_equal(xa_set_tabs(s, t, 3), 1);
    assert_string_equal(call(s, "[\"tabs.query\",[{\"active\":true,\"currentWindow\":true}]]"),
        "[{\"id\":12,\"index\":1,\"windowId\":1,\"active\":true,\"highlighted\":true,\"pinned\":false,"
        "\"incognito\":false,\"discarded\":false,\"audible\":false,\"status\":\"complete\","
        "\"url\":\"https://b.test/y\",\"title\":\"B\\\"q\"}]");
    const char *all = call(s, "[\"tabs.query\",[{}]]");
    assert_non_null(strstr(all, "\"id\":11"));
    assert_non_null(strstr(all, "\"id\":13"));
    assert_null(strstr(all, "about:preferences"));     /* <all_urls> does not cover about: */
    assert_string_equal(call(s, "[\"tabs.query\",[{\"url\":\"*://a.test/*\"}]]"),
        "[{\"id\":11,\"index\":0,\"windowId\":1,\"active\":false,\"highlighted\":false,\"pinned\":false,"
        "\"incognito\":false,\"discarded\":false,\"audible\":false,\"status\":\"complete\","
        "\"url\":\"https://a.test/x\",\"title\":\"A\"}]");
    assert_string_equal(call(s, "[\"tabs.query\",[{\"url\":[\"*://none.test/*\",\"*://b.test/*\"],\"index\":1}]]") + 0,
        call(s, "[\"tabs.query\",[{\"active\":true}]]"));
    assert_string_equal(call(s, "[\"tabs.query\",[{\"windowId\":7}]]"), "[]");
    assert_true(strncmp(call(s, "[\"tabs.get\",[12]]"), "{\"id\":12,", 9) == 0);
    assert_string_equal(call(s, "[\"tabs.get\",[99]]"), "E:\"No tab with id: 99.\"");
    /* tabs.getCurrent: the tab the parent says is speaking, never one the call names */
    assert_string_equal(call(s, "[\"tabs.getCurrent\",[]]"), "null");
    xa_set_caller(s, 12);
    assert_true(strncmp(call(s, "[\"tabs.getCurrent\",[11]]"), "{\"id\":12,", 9) == 0);
    xa_set_caller(s, 99);
    assert_string_equal(call(s, "[\"tabs.getCurrent\",[]]"), "null");
    xa_set_caller(s, 0);
    xa_free(s);
    /* no tabs permission and no host permission: ids, but neither url nor title */
    s = xa_new();
    static const char M2[] = "{\"manifest_version\":3,\"name\":\"B\",\"version\":\"1\",\"permissions\":[\"storage\"]}";
    assert_int_equal(xa_add_ext(s, 0, M2, sizeof M2 - 1), 0);
    assert_int_equal(xa_set_tabs(s, t, 3), 1);
    all = call(s, "[\"tabs.query\",[{}]]");
    assert_non_null(strstr(all, "\"id\":12"));
    assert_null(strstr(all, "\"url\""));
    assert_null(strstr(all, "\"title\""));
    assert_string_equal(call(s, "[\"tabs.query\",[{\"url\":\"*://a.test/*\"}]]"), "[]");
    xa_free(s);
    /* the tabs permission shows them all */
    s = xa_new();
    static const char M3[] = "{\"manifest_version\":3,\"name\":\"C\",\"version\":\"1\",\"permissions\":[\"tabs\"]}";
    assert_int_equal(xa_add_ext(s, 0, M3, sizeof M3 - 1), 0);
    assert_int_equal(xa_set_tabs(s, t, 3), 1);
    assert_non_null(strstr(call(s, "[\"tabs.query\",[{}]]"), "about:preferences"));
    xa_free(s);
}

/* spec/ext_background.md 4c: the events are the difference between two tab lists. */
static const char *events(xa_state *s, uint16_t ext) {
    static char buf[4096];
    size_t n = 0;
    char *m = xa_tab_events(s, ext, &n);
    buf[0] = '\0';
    if (m == NULL) return buf;
    assert_int_equal(strlen(m), n);
    assert_true(n > 4 && n < sizeof buf && memcmp(m, "n\t0\t", 4) == 0);
    /* names only, then the whole text after '|' */
    size_t k = 0;
    for (const char *p = m; (p = strstr(p, "[\"")) != NULL; ++p) {
        const char *e = strchr(p + 2, '"');
        const char *dot = memchr(p + 2, '.', (size_t)(e - p - 2));
        if (dot != NULL && e[1] == ',') k += (size_t)snprintf(buf + k, sizeof buf - k, "%.*s ", (int)(e - dot - 1), dot + 1);
    }
    snprintf(buf + k, sizeof buf - k, "|%s", m + 4);
    free(m);
    return buf;
}
#define STARTS(got, want) assert_memory_equal((got), (want), sizeof(want) - 1)

static void test_tab_events(void **state) {
    (void)state;
    xa_state *s = xa_new();
    static const char A[] = "{\"manifest_version\":2,\"name\":\"A\",\"version\":\"1\",\"permissions\":[\"tabs\",\"webNavigation\"]}";
    static const char B[] = "{\"manifest_version\":2,\"name\":\"B\",\"version\":\"1\",\"permissions\":[\"storage\"]}";
    assert_int_equal(xa_add_ext(s, 0, A, sizeof A - 1), 0);
    assert_int_equal(xa_add_ext(s, 1, B, sizeof B - 1), 0);
    xa_tab t[2] = { { .id = 11, .active = 1, .url = "about:blank", .title = "" }, { .id = 12, .index = 1, .url = "https://b.test/", .title = "B" } };
    assert_int_equal(xa_set_tabs(s, t, 1), 1);
    STARTS(events(s, 0), "onCreated onActivated |");
    assert_int_equal(xa_set_tabs(s, t, 1), 0);
    /* a navigation: asked, committed, loaded */
    t[0].loading = 1; t[0].pending = "https://a.test/p";
    assert_int_equal(xa_set_tabs(s, t, 1), 1);
    const char *e = events(s, 0);
    STARTS(e, "onBeforeNavigate onUpdated |");
    assert_non_null(strstr(e, "\"url\":\"https://a.test/p\""));
    assert_non_null(strstr(e, "{\"status\":\"loading\"}"));
    t[0].doc = 1; t[0].url = "https://a.test/p"; t[0].title = "P";
    assert_int_equal(xa_set_tabs(s, t, 1), 1);
    e = events(s, 0);
    STARTS(e, "onCommitted onUpdated onUpdated |");
    assert_non_null(strstr(e, "{\"status\":\"loading\",\"url\":\"https://a.test/p\"}"));
    assert_non_null(strstr(e, "{\"title\":\"P\"}"));
    t[0].loading = 0; t[0].pending = NULL;
    assert_int_equal(xa_set_tabs(s, t, 1), 1);
    e = events(s, 0);
    STARTS(e, "onDOMContentLoaded onUpdated onCompleted |");
    assert_non_null(strstr(e, "{\"status\":\"complete\"}"));
    /* without the permissions: no address, no webNavigation */
    e = events(s, 1);
    STARTS(e, "onUpdated |");
    assert_null(strstr(e, "a.test"));
    /* a whole load between two looks */
    t[0].doc = 2; t[0].url = "https://c.test/";
    assert_int_equal(xa_set_tabs(s, t, 1), 1);
    STARTS(events(s, 0), "onBeforeNavigate onCommitted onUpdated onDOMContentLoaded onUpdated onCompleted |");
    /* stopped before any document came */
    t[0].loading = 1; t[0].pending = "https://d.test/";
    assert_int_equal(xa_set_tabs(s, t, 1), 1);
    t[0].loading = 0; t[0].pending = NULL;
    assert_int_equal(xa_set_tabs(s, t, 1), 1);
    STARTS(events(s, 0), "onErrorOccurred onUpdated |");
    /* same document */
    t[0].url = "https://c.test/#x";
    assert_int_equal(xa_set_tabs(s, t, 1), 1);
    STARTS(events(s, 0), "onReferenceFragmentUpdated onUpdated |");
    t[0].url = "https://c.test/q";
    assert_int_equal(xa_set_tabs(s, t, 1), 1);
    STARTS(events(s, 0), "onHistoryStateUpdated onUpdated |");
    /* a frame, and the calls that list them */
    xa_frame f[1] = { { 40, "https://f.test/" } };
    t[0].frames = f; t[0].nframes = 1;
    assert_int_equal(xa_set_tabs(s, t, 1), 1);
    e = events(s, 0);
    STARTS(e, "onBeforeNavigate onCommitted onDOMContentLoaded onCompleted |");
    assert_non_null(strstr(e, "\"frameId\":40,\"parentFrameId\":0"));
    assert_string_equal(call(s, "[\"webNavigation.getAllFrames\",[{\"tabId\":11}]]"),
        "[{\"tabId\":11,\"frameId\":0,\"parentFrameId\":-1,\"url\":\"https://c.test/q\",\"errorOccurred\":false},"
        "{\"tabId\":11,\"frameId\":40,\"parentFrameId\":0,\"url\":\"https://f.test/\",\"errorOccurred\":false}]");
    assert_non_null(strstr(call(s, "[\"webNavigation.getFrame\",[{\"tabId\":11,\"frameId\":40}]]"), "f.test"));
    assert_string_equal(call(s, "[\"webNavigation.getFrame\",[{\"tabId\":11,\"frameId\":41}]]"), "null");
    /* another tab opens and takes the front; then the first closes */
    t[0].active = 0; t[1].active = 1;
    assert_int_equal(xa_set_tabs(s, t, 2), 1);
    e = events(s, 0);
    STARTS(e, "onCreated onActivated |");
    assert_non_null(strstr(e, "{\"tabId\":12,\"windowId\":1,\"previousTabId\":11}"));
    t[1].index = 0;
    assert_int_equal(xa_set_tabs(s, &t[1], 1), 1);
    STARTS(events(s, 0), "onRemoved |");
    assert_int_equal(xa_set_tabs(s, t, XA_MAX_TABS + 1), -1);
    assert_null(xa_tab_events(NULL, 0, NULL));
    xa_free(s);
}

/* Persistence codec (spec/ext_background.md 4b, tanda 134): local and sync round-trip, session never;
 * a bad image changes nothing. */
static void test_storage_persist(void **state) {
    (void)state;
    xa_state *s = fresh();
    assert_string_equal(call(s, "[\"storage.local.set\",[{\"a\":1,\"b\":{\"x\":[1,2]}}]]"), "null");
    assert_string_equal(call(s, "[\"storage.sync.set\",[{\"s\":\"q\"}]]"), "null");
    assert_string_equal(call(s, "[\"storage.session.set\",[{\"tmp\":true}]]"), "null");
    size_t n = 0;
    uint8_t *img = xa_storage_dump(s, 0, &n);
    assert_non_null(img);
    assert_true(n > 4 && memcmp(img, "FXS1", 4) == 0);
    xa_state *t = fresh();
    assert_int_equal(xa_storage_restore(t, 0, img, n), 0);
    assert_string_equal(call(t, "[\"storage.local.get\",[null]]"), "{\"a\":1,\"b\":{\"x\":[1,2]}}");
    assert_string_equal(call(t, "[\"storage.sync.get\",[null]]"), "{\"s\":\"q\"}");
    assert_string_equal(call(t, "[\"storage.session.get\",[null]]"), "{}");
    assert_string_equal(call(t, "[\"storage.local.getBytesInUse\",[null]]"), call(s, "[\"storage.local.getBytesInUse\",[null]]"));
    /* every truncation and a corrupted value are refused whole */
    unsigned char edge[4096] = { 0 };                  /* record boundaries: valid shorter images */
    for (size_t q = 4; q < n && q < sizeof edge; ) {
        edge[q] = 1;
        q += 9 + (size_t)(img[q + 1] | img[q + 2] << 8) + (size_t)(img[q + 5] | img[q + 6] << 8);
    }
    for (size_t k = 0; k < n && k < sizeof edge; ++k)
        assert_int_equal(xa_storage_restore(t, 0, img, k), edge[k] ? 0 : -1);
    assert_int_equal(xa_storage_restore(t, 0, img, n), 0);
    xa_state *u = fresh();
    assert_string_equal(call(u, "[\"storage.local.set\",[{\"keep\":1}]]"), "null");
    uint8_t *bad = (uint8_t *)malloc(n);
    assert_non_null(bad);
    memcpy(bad, img, n);
    bad[n - 1] = '{';                                  /* last value no longer JSON */
    assert_int_equal(xa_storage_restore(u, 0, bad, n), -1);
    memcpy(bad, img, n);
    bad[4] = 1;                                        /* the session area is not storable */
    assert_int_equal(xa_storage_restore(u, 0, bad, n), -1);
    assert_string_equal(call(u, "[\"storage.local.get\",[null]]"), "{\"keep\":1}");
    free(bad);
    free(img);
    assert_null(xa_storage_dump(s, 9, &n));
    xa_free(u);
    xa_free(t);
    xa_free(s);
}

/* A background learns once that its version is new to the profile, and the image remembers it. */
static void test_started_once_per_version(void **state) {
    (void)state;
    static const char V1[] = "{\"version\":\"1.2\"}", V2[] = "{\"version\":\"1.3-b\"}";
    xa_state *s = xa_new();
    assert_int_equal(xa_add_ext(s, 0, V1, sizeof V1 - 1), 0);
    assert_non_null(strstr(call(s, "[\"runtime.started\",[]]"), "only a background"));
    xa_set_caller(s, XA_CALLER_BG);
    assert_string_equal(call(s, "[\"runtime.started\",[]]"), "{\"reason\":\"install\",\"temporary\":false}");
    assert_string_equal(call(s, "[\"runtime.started\",[]]"), "null");
    size_t n = 0;
    uint8_t *img = xa_storage_dump(s, 0, &n);
    assert_non_null(img);
    xa_state *t = xa_new();
    xa_set_caller(t, XA_CALLER_BG);
    assert_int_equal(xa_add_ext(t, 0, V1, sizeof V1 - 1), 0);
    assert_int_equal(xa_storage_restore(t, 0, img, n), 0);
    assert_string_equal(call(t, "[\"runtime.started\",[]]"), "null");
    assert_int_equal(xa_add_ext(t, 0, V2, sizeof V2 - 1), 0);
    assert_int_equal(xa_storage_restore(t, 0, img, n), 0);
    assert_string_equal(call(t, "[\"runtime.started\",[]]"),
                        "{\"reason\":\"update\",\"previousVersion\":\"1.2\",\"temporary\":false}");
    img[n - 1] = '"';                                  /* would break out of the answer */
    assert_int_equal(xa_storage_restore(t, 0, img, n), -1);
    free(img);
    xa_free(t);
    xa_free(s);
}

static const char *badge(const xa_state *s, uint32_t tab) {
    xc_view v;
    xa_action_view(s, 0, tab, &v);
    return v.badge;
}

/* spec/ext_action.md: the button of a tab follows its documents. */
static void test_action(void **state) {
    (void)state;
    static const char m[] = "{\"name\":\"a\",\"version\":\"1\",\"action\":{\"default_title\":\"T\",\"default_icon\":\"i.png\"}}";
    xa_state *s = xa_new();
    assert_int_equal(xa_add_ext(s, 0, m, sizeof m - 1), 0);
    xa_tab t[2] = { { .id = 7, .url = "https://a.com/", .title = "", .active = 1, .doc = 1 },
                    { .id = 8, .index = 1, .url = "https://b.com/", .title = "", .doc = 1 } };
    assert_int_equal(xa_set_tabs(s, t, 2), 1);
    assert_string_equal(call(s, "[\"action.setBadgeText\",[{\"text\":\"4\",\"tabId\":7}]]"), "null");
    assert_string_equal(call(s, "[\"action.getBadgeText\",[{\"tabId\":7}]]"), "\"4\"");
    assert_non_null(strstr(call(s, "[\"action.setBadgeText\",[{\"text\":\"4\",\"tabId\":99}]]"), "no tab"));
    assert_non_null(strstr(call(s, "[\"action.setIcon\",[{\"path\":\"https://x/i.png\"}]]"), "file of the extension"));
    assert_string_equal(badge(s, 7), "4");
    assert_string_equal(badge(s, 8), "");
    t[0].loading = 1;
    t[0].pending = "https://a.com/2";
    assert_int_equal(xa_set_tabs(s, t, 2), 1);
    assert_string_equal(badge(s, 7), "4");
    (void)call(s, "[\"action.setBadgeText\",[{\"text\":\"1\",\"tabId\":7}]]");
    t[0].loading = 0;
    t[0].pending = NULL;
    t[0].doc = 2;
    assert_int_equal(xa_set_tabs(s, t, 2), 1);
    assert_string_equal(badge(s, 7), "1");          /* counted for the new document */
    t[0].doc = 3;
    assert_int_equal(xa_set_tabs(s, t, 2), 1);
    assert_string_equal(badge(s, 7), "");
    (void)call(s, "[\"action.setBadgeText\",[{\"text\":\"2\",\"tabId\":8}]]");
    assert_int_equal(xa_set_tabs(s, t, 1), 1);      /* 8 closed */
    assert_string_equal(badge(s, 8), "");
    xa_free(s);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_storage),
        cmocka_unit_test(test_permissions_and_rulesets),
        cmocka_unit_test(test_registered_content_scripts),
        cmocka_unit_test(test_script_namespaces_and_worlds),
        cmocka_unit_test(test_wire),
        cmocka_unit_test(test_started_once_per_version),
        cmocka_unit_test(test_inject), cmocka_unit_test(test_inject_permission),
        cmocka_unit_test(test_storage_changes),
        cmocka_unit_test(test_tabs),
        cmocka_unit_test(test_action),
        cmocka_unit_test(test_active_tab),
        cmocka_unit_test(test_tab_actions),
        cmocka_unit_test(test_tab_events),
        cmocka_unit_test(test_storage_persist),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
