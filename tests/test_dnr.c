/*
 * TDD suite for dnr (spec/dnr.md): urlFilter syntax, domain conditions, types, priorities,
 * allowAllRequests, redirects, multi-extension combination, dropped rules.
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "dnr.h"

static void test_url_filter_syntax(void **state) {
    (void)state;
    assert_true(dnr_url_filter_match("ads", 0, "https://x.test/ADS/a"));      /* substring, any case */
    assert_false(dnr_url_filter_match("ads", 1, "https://x.test/ADS/a"));
    assert_true(dnr_url_filter_match("||ads.example^", 0, "https://x.ads.example/a.js"));
    assert_true(dnr_url_filter_match("||ads.example^", 0, "https://ads.example"));        /* ^ = end */
    assert_false(dnr_url_filter_match("||ads.example^", 0, "https://ads.example.org/"));
    assert_false(dnr_url_filter_match("||ads.example^", 0, "https://badads.example/"));    /* label start only */
    assert_false(dnr_url_filter_match("||ads.example^", 0, "https://x.test/?u=ads.example/")); /* host only */
    assert_true(dnr_url_filter_match("|https://a.test/", 0, "https://a.test/x"));
    assert_false(dnr_url_filter_match("|a.test", 0, "https://a.test/x"));
    assert_true(dnr_url_filter_match(".js|", 0, "https://a.test/x.js"));
    assert_false(dnr_url_filter_match(".js|", 0, "https://a.test/x.js?v=1"));
    assert_true(dnr_url_filter_match("/banner/*/img^", 0, "https://a.test/banner/foo/img?x"));
    assert_false(dnr_url_filter_match("/banner/*/img^", 0, "https://a.test/banner/foo/imgs"));
    assert_true(dnr_url_filter_match("a^b", 0, "https://t/a/b"));
    assert_false(dnr_url_filter_match("a^b", 0, "https://t/a-b"));             /* - is not a separator */
    assert_true(dnr_url_filter_match("*", 0, "https://t/"));
    assert_true(dnr_url_filter_match("||t^*.png|", 0, "https://t/i/x.png"));
    assert_false(dnr_url_filter_match(NULL, 0, "https://t/"));
    /* a | that is not at an end is a literal (EasyList: /addyn|*;adtech;) */
    assert_true(dnr_url_filter_match("/addyn|*;adtech;", 0, "https://a.test/addyn|3.0|5;adtech;x"));
    assert_false(dnr_url_filter_match("/addyn|*;adtech;", 0, "https://a.test/addyn/3.0;adtech;"));
}

static const char RULES[] =
    "[{\"id\":1,\"action\":{\"type\":\"block\"},\"condition\":{\"urlFilter\":\"||ads.example^\"}},"
    " {\"id\":2,\"action\":{\"type\":\"block\"},\"condition\":{\"requestDomains\":[\"t.test\",\"zz.test\"]}},"
    " {\"id\":3,\"priority\":2,\"action\":{\"type\":\"allow\"},\"condition\":{\"requestDomains\":[\"t.test\"],"
    "   \"initiatorDomains\":[\"good.test\"]}},"
    " {\"id\":4,\"action\":{\"type\":\"block\"},\"condition\":{\"requestDomains\":[\"third.test\"],"
    "   \"domainType\":\"thirdParty\"}},"
    " {\"id\":5,\"action\":{\"type\":\"block\"},\"condition\":{\"urlFilter\":\"/track.gif\","
    "   \"resourceTypes\":[\"image\"]}},"
    " {\"id\":6,\"action\":{\"type\":\"block\"},\"condition\":{\"urlFilter\":\"/beacon\","
    "   \"requestMethods\":[\"post\"]}},"
    " {\"id\":7,\"action\":{\"type\":\"block\"},\"condition\":{\"regexFilter\":\"^https://(?=x)\"}},"
    " {\"id\":8,\"action\":{\"type\":\"modifyHeaders\",\"requestHeaders\":[]},\"condition\":{\"urlFilter\":\"x\"}},"
    " {\"id\":9,\"priority\":5,\"action\":{\"type\":\"redirect\",\"redirect\":{\"extensionPath\":\"/war/noop.js\"}},"
    "   \"condition\":{\"urlFilter\":\"||cdn.test/lib.js\",\"resourceTypes\":[\"script\"]}},"
    " {\"id\":10,\"action\":{\"type\":\"redirect\",\"redirect\":{\"url\":\"https://e.test/\"}},\"condition\":{\"urlFilter\":\"y\"}},"
    " {\"id\":11,\"action\":{\"type\":\"block\"},\"condition\":{\"requestDomains\":[\"ex.test\"],"
    "   \"excludedRequestDomains\":[\"ok.ex.test\"]}},"
    " {\"id\":12,\"priority\":3,\"action\":{\"type\":\"allowAllRequests\"},\"condition\":{\"urlFilter\":\"||safe.test^\","
    "   \"resourceTypes\":[\"main_frame\"]}},"
    " {\"id\":13,\"action\":{\"type\":\"block\"},\"condition\":{\"urlFilter\":\"/ad-\",\"excludedInitiatorDomains\":[\"pub.test\"]}},"
    " {\"id\":15,\"action\":{\"type\":\"block\"},\"condition\":{\"urlFilter\":\"/addyn|*;adtech;\"}},"
    " \"junk\", {\"id\":14}]";

static dnr_result ask(dnr_engine *e, const char *url, const char *init, dnr_type t, const char *m) {
    dnr_request r = { url, init, t, m };
    dnr_result a = dnr_decide(e, &r);
    dnr_result b = dnr_decide_slow(e, &r);       /* the indices never change the answer */
    assert_int_equal(a.verdict, b.verdict);
    assert_int_equal(a.rule_id, b.rule_id);
    return a;
}

static dnr_engine *engine(void) {
    dnr_engine *e = dnr_new();
    assert_non_null(e);
    assert_int_equal(dnr_add_rules(e, 0, RULES, sizeof RULES - 1), 11);   /* 7, 8, 10, junk, 14 dropped */
    assert_int_equal(dnr_finish(e), 0);
    return e;
}

static void test_conditions(void **state) {
    (void)state;
    dnr_engine *e = engine();
    const char *page = "https://news.test/a";
    assert_int_equal(ask(e, "https://x.ads.example/a.js", page, DNR_T_SCRIPT, NULL).verdict, DNR_BLOCK);
    assert_int_equal(ask(e, "https://ads.example.org/", page, DNR_T_SCRIPT, NULL).verdict, DNR_PASS);
    assert_int_equal(ask(e, "https://a.t.test/p.png", page, DNR_T_IMAGE, NULL).verdict, DNR_BLOCK);
    assert_int_equal(ask(e, "https://a.t.test/p.png", "https://www.good.test/", DNR_T_IMAGE, NULL).verdict, DNR_PASS);
    assert_int_equal(ask(e, "https://notzz.test/", page, DNR_T_IMAGE, NULL).verdict, DNR_PASS);
    assert_int_equal(ask(e, "https://cdn.third.test/x", page, DNR_T_SCRIPT, NULL).verdict, DNR_BLOCK);
    assert_int_equal(ask(e, "https://cdn.third.test/x", "https://www.third.test/", DNR_T_SCRIPT, NULL).verdict, DNR_PASS);
    assert_int_equal(ask(e, "https://s.test/track.gif", page, DNR_T_IMAGE, NULL).verdict, DNR_BLOCK);
    assert_int_equal(ask(e, "https://s.test/track.gif", page, DNR_T_SCRIPT, NULL).verdict, DNR_PASS);
    assert_int_equal(ask(e, "https://s.test/beacon", page, DNR_T_PING, "POST").verdict, DNR_BLOCK);
    assert_int_equal(ask(e, "https://s.test/beacon", page, DNR_T_PING, "GET").verdict, DNR_PASS);
    assert_int_equal(ask(e, "https://a.ex.test/", page, DNR_T_OTHER, NULL).verdict, DNR_BLOCK);
    assert_int_equal(ask(e, "https://a.ok.ex.test/", page, DNR_T_OTHER, NULL).verdict, DNR_PASS);
    /* no resourceTypes: never the user's own navigation */
    assert_int_equal(ask(e, "https://x.ads.example/", NULL, DNR_T_MAIN_FRAME, NULL).verdict, DNR_PASS);
    assert_int_equal(ask(e, "https://x.ads.example/", page, DNR_T_SUB_FRAME, NULL).verdict, DNR_BLOCK);
    /* excluded initiator; no initiator still matches */
    assert_int_equal(ask(e, "https://q.test/ad-1.png", "https://pub.test/", DNR_T_IMAGE, NULL).verdict, DNR_PASS);
    assert_int_equal(ask(e, "https://q.test/ad-1.png", NULL, DNR_T_IMAGE, NULL).verdict, DNR_BLOCK);
    dnr_free(e);
}

static void test_redirect_and_allow_all(void **state) {
    (void)state;
    dnr_engine *e = engine();
    dnr_result r = ask(e, "https://cdn.test/lib.js", "https://n.test/", DNR_T_SCRIPT, NULL);
    assert_int_equal(r.verdict, DNR_REDIRECT);
    assert_string_equal(r.path, "war/noop.js");
    assert_int_equal(r.ext, 0);
    assert_int_equal(r.rule_id, 9);
    /* allowAllRequests on the document (priority 3) lets its block (priority 1) through */
    assert_int_equal(ask(e, "https://x.ads.example/a.js", "https://safe.test/p", DNR_T_SCRIPT, NULL).verdict, DNR_PASS);
    /* but not the redirect of priority 5 */
    assert_int_equal(ask(e, "https://cdn.test/lib.js", "https://safe.test/p", DNR_T_SCRIPT, NULL).verdict, DNR_REDIRECT);
    dnr_free(e);
}

static void test_priority_ties_and_extensions(void **state) {
    (void)state;
    static const char A[] =
        "[{\"id\":1,\"action\":{\"type\":\"block\"},\"condition\":{\"urlFilter\":\"||p.test^\"}},"
        " {\"id\":2,\"action\":{\"type\":\"allow\"},\"condition\":{\"urlFilter\":\"||p.test^\"}}]";
    static const char B[] =
        "[{\"id\":7,\"action\":{\"type\":\"block\"},\"condition\":{\"urlFilter\":\"||p.test/x\"}}]";
    dnr_engine *e = dnr_new();
    assert_int_equal(dnr_add_rules(e, 0, A, sizeof A - 1), 2);
    assert_int_equal(dnr_finish(e), 0);
    /* same priority: allow beats block within the extension */
    assert_int_equal(ask(e, "https://p.test/x", "https://n.test/", DNR_T_IMAGE, NULL).verdict, DNR_PASS);
    assert_int_equal(dnr_add_rules(e, 1, B, sizeof B - 1), 1);
    assert_int_equal(dnr_finish(e), 0);
    /* another extension's block wins over the first one's allow */
    dnr_result r = ask(e, "https://p.test/x", "https://n.test/", DNR_T_IMAGE, NULL);
    assert_int_equal(r.verdict, DNR_BLOCK);
    assert_int_equal(r.ext, 1);
    assert_int_equal(r.rule_id, 7);
    assert_int_equal(dnr_rule_count(e), 3);
    dnr_free(e);
}

static void test_rejects_and_null(void **state) {
    (void)state;
    dnr_engine *e = dnr_new();
    assert_int_equal(dnr_add_rules(e, 0, "{}", 2), -1);
    assert_int_equal(dnr_add_rules(e, 0, "[1,", 3), -1);
    assert_int_equal(dnr_add_rules(e, -1, "[]", 2), -1);
    assert_int_equal(dnr_add_rules(e, 0, "[]", 2), 0);
    assert_int_equal(dnr_finish(e), 0);
    dnr_request r = { "https://a/", NULL, DNR_T_OTHER, NULL };
    assert_int_equal(dnr_decide(NULL, &r).verdict, DNR_PASS);
    assert_int_equal(dnr_decide(e, NULL).verdict, DNR_PASS);
    assert_int_equal(dnr_type_from_name("xmlhttprequest"), DNR_T_XHR);
    assert_int_equal(dnr_type_from_name("bogus"), -1);
    dnr_free(e);
    dnr_free(NULL);
}

/* A token cut by the end of an unanchored filter (or by a `*`) is not a whole URL token:
 * indexing it would miss `advertisements.js`. */
static void test_partial_tokens_not_indexed(void **state) {
    (void)state;
    static const char R[] =
        "[{\"id\":1,\"action\":{\"type\":\"block\"},\"condition\":{\"urlFilter\":\"/a/advertisement\"}},"
        " {\"id\":2,\"action\":{\"type\":\"block\"},\"condition\":{\"urlFilter\":\"|https://pixel*/x.gif\"}}]";
    dnr_engine *e = dnr_new();
    assert_int_equal(dnr_add_rules(e, 0, R, sizeof R - 1), 2);
    assert_int_equal(dnr_finish(e), 0);
    assert_int_equal(ask(e, "https://s.test/a/advertisements.js", "https://n.test/", DNR_T_SCRIPT, NULL).rule_id, 1);
    assert_int_equal(ask(e, "https://pixels.test/x.gif", "https://n.test/", DNR_T_IMAGE, NULL).rule_id, 2);
    dnr_free(e);
}

/* Many rules: the index still answers like brute force, and the generic list stays small. */
static void test_index_scale(void **state) {
    (void)state;
    size_t cap = 4u << 20;
    char *j = malloc(cap);
    size_t n = 0;
    n += (size_t)snprintf(j + n, cap - n, "[");
    for (int i = 0; i < 20000; ++i)
        n += (size_t)snprintf(j + n, cap - n, "%s{\"id\":%d,\"action\":{\"type\":\"block\"},\"condition\":"
                              "{\"urlFilter\":\"||host%d.test/path%d^\"}}", i ? "," : "", i + 1, i, i);
    n += (size_t)snprintf(j + n, cap - n, ",{\"id\":90000,\"action\":{\"type\":\"block\"},\"condition\":{\"requestDomains\":[");
    for (int i = 0; i < 30000; ++i) n += (size_t)snprintf(j + n, cap - n, "%s\"d%d.test\"", i ? "," : "", i);
    n += (size_t)snprintf(j + n, cap - n, "]}}]");
    dnr_engine *e = dnr_new();
    assert_int_equal(dnr_add_rules(e, 0, j, n), 20001);
    assert_int_equal(dnr_finish(e), 0);
    assert_int_equal(ask(e, "https://host777.test/path777?x", "https://n.test/", DNR_T_IMAGE, NULL).rule_id, 778);
    assert_int_equal(ask(e, "https://host777.test/path778", "https://n.test/", DNR_T_IMAGE, NULL).verdict, DNR_PASS);
    assert_int_equal(ask(e, "https://w.d29999.test/", "https://n.test/", DNR_T_IMAGE, NULL).rule_id, 90000);
    dnr_free(e);
    free(j);
}

/* regexFilter (spec/dnr_regex.md, tanda 136) */
static void test_regex_filter(void **state) {
    (void)state;
    dnr_engine *e = dnr_new();
    static const char R[] = "["
        "{\"id\":1,\"action\":{\"type\":\"block\"},\"condition\":{\"regexFilter\":\"^https?://([a-z]+\\\\.)?ads\\\\.example/\"}},"
        "{\"id\":2,\"action\":{\"type\":\"block\"},\"condition\":{\"regexFilter\":\"/track\\\\d{2,4}\\\\.js\",\"isUrlFilterCaseSensitive\":true,"
        "\"requestDomains\":[\"cdn.test\"]}},"
        "{\"id\":3,\"action\":{\"type\":\"block\"},\"condition\":{\"regexFilter\":\"(a\",\"resourceTypes\":[\"image\"]}},"
        "{\"id\":4,\"action\":{\"type\":\"block\"},\"condition\":{\"regexFilter\":\"x\",\"urlFilter\":\"x\"}},"
        "{\"id\":5,\"action\":{\"type\":\"allow\"},\"priority\":2,\"condition\":{\"regexFilter\":\"[?&]ok=1\"}}"
        "]";
    assert_int_equal(dnr_add_rules(e, 0, R, sizeof R - 1), 3);   /* the bad regex and the both-filters rule dropped */
    assert_int_equal(dnr_finish(e), 0);
    const char *page = "https://news.test/";
    assert_int_equal(ask(e, "https://x.ads.example/a.js", page, DNR_T_SCRIPT, NULL).verdict, DNR_BLOCK);
    assert_int_equal(ask(e, "https://example.com/?u=https://ads.example/", page, DNR_T_SCRIPT, NULL).verdict, DNR_PASS);
    assert_int_equal(ask(e, "https://x.ads.example/a.js?ok=1", page, DNR_T_SCRIPT, NULL).verdict, DNR_PASS);
    assert_int_equal(ask(e, "https://cdn.test/track123.js", page, DNR_T_SCRIPT, NULL).verdict, DNR_BLOCK);
    assert_int_equal(ask(e, "https://cdn.test/TRACK123.js", page, DNR_T_SCRIPT, NULL).verdict, DNR_PASS);
    assert_int_equal(ask(e, "https://other.test/track123.js", page, DNR_T_SCRIPT, NULL).verdict, DNR_PASS);
    assert_int_equal(ask(e, "https://a/(a", page, DNR_T_IMAGE, NULL).verdict, DNR_PASS);
    dnr_request q = { "https://x.ads.example/b", page, DNR_T_IMAGE, NULL };
    assert_int_equal(dnr_decide_slow(e, &q).verdict, DNR_BLOCK);
    dnr_free(e);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_url_filter_syntax),
        cmocka_unit_test(test_conditions),
        cmocka_unit_test(test_redirect_and_allow_all),
        cmocka_unit_test(test_priority_ties_and_extensions),
        cmocka_unit_test(test_rejects_and_null),
        cmocka_unit_test(test_partial_tokens_not_indexed),
        cmocka_unit_test(test_index_scale),
        cmocka_unit_test(test_regex_filter),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
