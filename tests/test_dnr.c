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
#include "header_ops.h"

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
    dnr_request r = { .url = url, .initiator = init, .type = t, .method = m };
    dnr_result a = dnr_decide(e, &r);
    dnr_result b = dnr_decide_slow(e, &r);       /* the indices never change the answer */
    assert_int_equal(a.verdict, b.verdict);
    assert_int_equal(a.rule_id, b.rule_id);
    return a;
}

static dnr_engine *engine(void) {
    dnr_engine *e = dnr_new();
    assert_non_null(e);
    assert_int_equal(dnr_add_rules(e, 0, RULES, sizeof RULES - 1), 12);   /* 7, 8, junk, 14 dropped */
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
    dnr_request r = { .url = "https://a/", .type = DNR_T_OTHER };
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
    dnr_request q = { .url = "https://x.ads.example/b", .initiator = page, .type = DNR_T_IMAGE };
    assert_int_equal(dnr_decide_slow(e, &q).verdict, DNR_BLOCK);
    dnr_free(e);
}

/* Given modifyHeaders rules of two extensions, when a request leaves, then the higher priority decides
 * each header, an allow rule of at least its priority silences a rule, one extension does not append
 * to another's header, and an extension without host access does nothing. */
static int only_first(void *ctx, int ext) { (void)ctx; return ext == 0; }

static void test_modify_headers(void **state) {
    (void)state;
    static const char A[] =
        "[{\"id\":1,\"priority\":2,\"action\":{\"type\":\"modifyHeaders\",\"requestHeaders\":["
        "{\"header\":\"Referer\",\"operation\":\"remove\"},{\"header\":\"X-A\",\"operation\":\"set\",\"value\":\"1\"},"
        "{\"header\":\"Host\",\"operation\":\"set\",\"value\":\"evil.test\"}],"
        "\"responseHeaders\":[{\"header\":\"X-R\",\"operation\":\"set\",\"value\":\"r\"}]},\"condition\":{\"urlFilter\":\"||h.test^\"}},"
        "{\"id\":2,\"action\":{\"type\":\"modifyHeaders\",\"requestHeaders\":["
        "{\"header\":\"referer\",\"operation\":\"set\",\"value\":\"no\"},{\"header\":\"x-a\",\"operation\":\"remove\"},"
        "{\"header\":\"x-b\",\"operation\":\"set\",\"value\":\"2\"}]},\"condition\":{\"urlFilter\":\"h.test/a/a\"}},"
        "{\"id\":3,\"action\":{\"type\":\"allow\"},\"condition\":{\"urlFilter\":\"/quiet/\"}}]";
    static const char B[] =
        "[{\"id\":1,\"action\":{\"type\":\"modifyHeaders\",\"requestHeaders\":["
        "{\"header\":\"x-a\",\"operation\":\"set\",\"value\":\"b\"},{\"header\":\"via\",\"operation\":\"append\",\"value\":\"v\"}]},"
        "\"condition\":{\"requestDomains\":[\"h.test\"]}}]";
    dnr_engine *e = dnr_new();
    assert_int_equal(dnr_add_rules(e, 0, A, sizeof A - 1), 3);
    assert_int_equal(dnr_add_rules(e, 1, B, sizeof B - 1), 1);
    assert_int_equal(dnr_finish(e), 0);
    char b[512], c[512];
    dnr_request q = { .url = "https://h.test/a/a/a/a", .initiator = "https://p.test/", .type = DNR_T_XHR };
    assert_true(dnr_header_ops(e, &q, 0, NULL, NULL, b, sizeof b) > 0);
    assert_string_equal(b, "-referer\n=x-a: 1\n=x-b: 2\n+via: v\n");
    dnr_header_ops_slow(e, &q, 0, NULL, NULL, c, sizeof c);
    assert_string_equal(b, c);
    dnr_header_ops(e, &q, 0, only_first, NULL, b, sizeof b);
    assert_string_equal(b, "-referer\n=x-a: 1\n=x-b: 2\n");
    dnr_header_ops(e, &q, 1, NULL, NULL, b, sizeof b);
    assert_string_equal(b, "=x-r: r\n");
    assert_int_equal(dnr_decide(e, &q).verdict, DNR_PASS);
    q.url = "https://h.test/quiet/a/a";
    dnr_header_ops(e, &q, 0, only_first, NULL, b, sizeof b);
    assert_string_equal(b, "-referer\n=x-a: 1\n");
    q.url = "https://other.test/";
    assert_int_equal(dnr_header_ops(e, &q, 0, NULL, NULL, b, sizeof b), 0);
    dnr_free(e);
}

static void test_modify_headers_rejects(void **state) {
    (void)state;
    static const char *const BAD[] = {
        "{\"header\":\"a\",\"operation\":\"remove\",\"value\":\"x\"}", "{\"header\":\"a\",\"operation\":\"set\"}",
        "{\"header\":\"a\",\"operation\":\"swap\",\"value\":\"x\"}", "{\"operation\":\"remove\"}",
        "{\"header\":\"a\",\"operation\":\"set\",\"value\":\"x\\r\\nCookie: y\"}", "{\"header\":\"host\",\"operation\":\"remove\"}",
        "{\"header\":\"cookie\",\"operation\":\"set\",\"value\":\"x\"}", "{\"header\":\"a b\",\"operation\":\"remove\"}",
        "{\"header\":\"x-a\",\"operation\":\"append\",\"value\":\"x\"}",
    };
    for (size_t i = 0; i < sizeof BAD / sizeof BAD[0]; ++i) {
        char j[512];
        snprintf(j, sizeof j, "[{\"id\":1,\"action\":{\"type\":\"modifyHeaders\",\"requestHeaders\":[%s]},\"condition\":{}}]", BAD[i]);
        dnr_engine *e = dnr_new();
        assert_int_equal(dnr_add_rules(e, 0, j, strlen(j)), 0);
        dnr_free(e);
    }
    static const char COND[] = "[{\"id\":1,\"action\":{\"type\":\"block\"},\"condition\":{\"responseHeaders\":[{\"header\":\"x\"}]}}]";
    dnr_engine *e = dnr_new();
    assert_int_equal(dnr_add_rules(e, 0, COND, sizeof COND - 1), 0);
    dnr_free(e);
}

/* Who may read an answer an extension has no permission for. */
static void test_cors_admits(void **state) {
    (void)state;
    const char *o = "moz-extension://a@t";
    assert_int_equal(ho_cors_admits("x: 1\nAccess-Control-Allow-Origin: *\n", o), 1);
    assert_int_equal(ho_cors_admits("access-control-allow-origin:moz-extension://a@t \n", o), 1);
    assert_int_equal(ho_cors_admits("access-control-allow-origin: moz-extension://a@tt\n", o), 0);
    assert_int_equal(ho_cors_admits("access-control-allow-origin: null\n", o), 0);
    assert_int_equal(ho_cors_admits("access-control-allow-origin: *, *\n", o), 0);
    assert_int_equal(ho_cors_admits("access-control-allow-origin: *\naccess-control-allow-origin: *\n", o), 0);
    assert_int_equal(ho_cors_admits("access-control-allow-origin:\n", ""), 0);
    assert_int_equal(ho_cors_admits("x: 1\n", o), 0);
    assert_int_equal(ho_cors_admits(NULL, o), 0);
}

/* A block with blank or malformed lines never writes past what ho_apply allocated. */
static void test_header_ops_apply_malformed_block(void **state) {
    (void)state;
    char *r = ho_apply("a: 1\n", "\n\n\n=x\n\n=y: 2\n");
    if (r != NULL) {
        assert_true(strlen(r) <= strlen("a: 1\n") + strlen("\n\n\n=x\n\n=y: 2\n") + 1);
        free(r);
    }
}

static void test_header_ops_apply(void **state) {
    (void)state;
    char b[256] = "";
    assert_int_equal(ho_add(b, sizeof b, HO_RESPONSE, '-', "X-Old", 5, NULL, 0), 0);
    assert_int_equal(ho_add(b, sizeof b, HO_RESPONSE, '=', "Content-Type", 12, "text/plain", 10), 0);
    assert_int_equal(ho_add(b, sizeof b, HO_RESPONSE, '+', "vary", 4, "b", 1), 0);
    assert_int_equal(ho_add(b, sizeof b, HO_RESPONSE, '-', "set-cookie", 10, NULL, 0), -1);
    char *r = ho_apply("x-old: 1\nX-OLD: 2\ncontent-type: text/html\nvary: a\n", b);
    assert_string_equal(r, "vary: a\ncontent-type: text/plain\nvary: b\n");
    char v[16];
    assert_int_equal(ho_value(r, "Content-Type", v, sizeof v), 10);
    assert_string_equal(v, "text/plain");
    assert_int_equal(ho_value(r, "content-type", v, 4), -1);
    free(r);
    char tiny[8] = "";
    assert_int_equal(ho_add(tiny, sizeof tiny, HO_REQUEST, '-', "referer", 7, NULL, 0), -1);
    assert_string_equal(tiny, "");
}

static int no_ext(void *ctx, int ext) { (void)ctx; (void)ext; return 0; }

/* Where a lone redirect rule sends url: "" when it does not. NULL: the rule was dropped. */
static const char *sends(const char *redirect, const char *cond, const char *url) {
    static char to[DRD_MAX_URL];
    char js[1024];
    int n = snprintf(js, sizeof js, "[{\"id\":1,\"action\":{\"type\":\"redirect\",\"redirect\":%s},"
                     "\"condition\":{\"resourceTypes\":[\"main_frame\",\"image\"]%s}}]", redirect, cond);
    assert_true(n > 0 && (size_t)n < sizeof js);
    dnr_engine *e = dnr_new();
    if (dnr_add_rules(e, 0, js, (size_t)n) != 1) { dnr_free(e); return NULL; }
    assert_int_equal(dnr_finish(e), 0);
    dnr_request q = { .url = url, .type = DNR_T_IMAGE, .to = to, .to_cap = sizeof to };
    dnr_result r = dnr_decide(e, &q);
    assert_int_equal(r.verdict, to[0] ? DNR_REDIRECT_URL : DNR_PASS);
    char small[8];                                /* no room, no caller, no permission: it does not redirect */
    dnr_request t = q;
    t.to = small; t.to_cap = sizeof small;
    assert_int_equal(dnr_decide(e, &t).verdict, DNR_PASS);
    t.to = NULL; t.to_cap = 0;
    assert_int_equal(dnr_decide(e, &t).verdict, DNR_PASS);
    char stale[DRD_MAX_URL] = "x";                /* no decision leaves an old address behind */
    t = q;
    t.url = "nowhere"; t.to = stale;
    assert_int_equal(dnr_decide(e, &t).verdict, DNR_PASS);
    assert_string_equal(stale, "");
    const char *paths[2];
    assert_int_equal(dnr_redirect_paths(e, 0, paths, 2), 0);
    char keep[256];
    snprintf(keep, sizeof keep, "%.255s", to);
    q.may_send = no_ext;
    assert_int_equal(dnr_decide(e, &q).verdict, DNR_PASS);
    snprintf(to, sizeof to, "%s", keep);
    dnr_free(e);
    return to;
}

#define RM "{\"transform\":{\"queryTransform\":{\"removeParams\":[\"utm_source\",\"a b\"]}}}"
#define ADD(x) "{\"transform\":{\"queryTransform\":{\"addOrReplaceParams\":[{\"key\":\"q\",\"value\":\"a b&\"" x "}]}}}"

static void test_redirect_elsewhere(void **state) {
    (void)state;
    assert_string_equal(sends(RM, "", "https://h.test/p?a=1&utm_source=x&b=2#f"), "https://h.test/p?a=1&b=2#f");
    assert_string_equal(sends(RM, "", "https://h.test/p?utm_source&a+b=3"), "https://h.test/p");
    assert_string_equal(sends(RM, "", "https://h.test/p?xutm_source=1&utm_sourcex=2"), "");
    assert_string_equal(sends(RM, "", "https://h.test/p?"), "");
    assert_string_equal(sends(ADD(""), "", "https://h.test/?q=1&q=2"), "https://h.test/?q=a+b%26&q=2");
    assert_string_equal(sends(ADD(""), "", "https://h.test/"), "https://h.test/?q=a+b%26");
    assert_string_equal(sends(ADD(",\"replaceOnly\":true"), "", "https://h.test/?z"), "");
    assert_string_equal(sends("{\"transform\":{\"host\":\"b.test\",\"port\":\"\"}}", "", "https://u:p@a.test:8443/x?y"),
                        "https://u:p@b.test/x?y");
    assert_string_equal(sends("{\"transform\":{\"path\":\"a ?b\",\"query\":\"\",\"fragment\":\"#z\"}}", "", "https://a.test/x?y"),
                        "https://a.test/a%20%3Fb#z");
    assert_string_equal(sends("{\"url\":\"https://e.test/\"}", "", "https://a.test/"), "https://e.test/");
    assert_string_equal(sends("{\"url\":\"https://e.test/\"}", "", "https://e.test/"), "");   /* never itself */
    assert_string_equal(sends("{\"regexSubstitution\":\"https://b.test/\\\\1\\\\\\\\\"}", ",\"regexFilter\":\"^https://a\\\\.test/(\\\\w+)\"",
                              "https://a.test/x/y"), "https://b.test/x\\/y");
    assert_string_equal(sends("{\"regexSubstitution\":\"nowhere\"}", ",\"regexFilter\":\"^.*$\"", "https://a.test/"), "");
    static const char *const bad[] = {
        "{\"url\":\"javascript:alert(1)\"}", "{\"url\":\"https:///x\"}", "{\"url\":\"https://e.test/\",\"extensionPath\":\"/a\"}", "{}",
        "{\"extensionPath\":\"/../a\"}", "{\"transform\":{}}", "{\"transform\":{\"scheme\":\"ftp\"}}",
        "{\"transform\":{\"query\":\"x\"}}", "{\"transform\":{\"port\":\"8a\"}}", "{\"transform\":{\"host\":\"a/b\"}}",
        "{\"transform\":{\"query\":\"?x\",\"queryTransform\":{}}}", "{\"regexSubstitution\":\"https://b.test/\"}" };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; ++i) assert_null(sends(bad[i], "", "https://a.test/"));
    assert_null(sends("{\"regexSubstitution\":\"https://b.test/\\\\2\"}", ",\"regexFilter\":\"(a)\"", "https://a.test/"));
    assert_null(sends("{\"regexSubstitution\":\"https://b.test/\\\\q\"}", ",\"regexFilter\":\"(a)\"", "https://a.test/"));
    assert_null(sends("{\"regexSubstitution\":\"https://b.test/\\\\\"}", ",\"regexFilter\":\"(a)\"", "https://a.test/"));
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_cors_admits),
        cmocka_unit_test(test_url_filter_syntax),
        cmocka_unit_test(test_conditions),
        cmocka_unit_test(test_redirect_and_allow_all),
        cmocka_unit_test(test_priority_ties_and_extensions),
        cmocka_unit_test(test_rejects_and_null),
        cmocka_unit_test(test_partial_tokens_not_indexed),
        cmocka_unit_test(test_index_scale),
        cmocka_unit_test(test_regex_filter),
        cmocka_unit_test(test_redirect_elsewhere),
        cmocka_unit_test(test_modify_headers),
        cmocka_unit_test(test_modify_headers_rejects),
        cmocka_unit_test(test_header_ops_apply),
        cmocka_unit_test(test_header_ops_apply_malformed_block),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
