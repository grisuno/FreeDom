#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "json_lite.h"
#include "req_meta.h"
#include "web_request.h"

#define MF(perms) "{\"manifest_version\":2,\"name\":\"n\",\"version\":\"1\",\"permissions\":[" perms "]}"
#define ALL MF("\"webRequest\",\"webRequestBlocking\",\"<all_urls>\"")

static void set(wr_state *s, uint16_t ext, const char *m) { assert_int_equal(wr_set_ext(s, ext, m, strlen(m)), 0); }
static int msg(wr_state *s, uint16_t ext, const char *m) { return wr_message(s, ext, m, strlen(m)); }

static wr_request req(const char *url, int dest) {
    wr_request r = { .url = url, .initiator = "https://page.test/a", .dest = dest, .tab = 7, .now_ms = 1000.0, .id = 42 };
    return r;
}

/* 1 blocking question, 0 none, 2 a notice */
static int asks(wr_state *s, uint16_t ext, wr_event ev, wr_request r) {
    int b = -1;
    size_t n = 0;
    char *q = wr_question(s, ext, ev, &r, 9, &b, &n);
    if (q == NULL) return 0;
    assert_int_equal(strlen(q), n);
    assert_int_equal(strncmp(q, b ? "w\t9\t" : "w\t0\t", 4), 0);
    free(q);
    return b ? 1 : 2;
}

static void test_listener_filters(void **state) {
    (void)state;
    wr_state *s = wr_new();
    set(s, 0, ALL);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, req("https://a.ads.test/x.js", RQM_SCRIPT)), 0);
    assert_int_equal(msg(s, 0, "l\t1\t{\"ev\":\"onBeforeRequest\",\"urls\":[\"*://*.ads.test/*\"],\"types\":[\"script\"],\"block\":true}"), 1);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, req("https://a.ads.test/x.js", RQM_SCRIPT)), 1);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, req("https://ok.test/x.js", RQM_SCRIPT)), 0);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, req("https://a.ads.test/x.png", RQM_IMAGE)), 0);
    assert_int_equal(asks(s, 0, WR_COMPLETED, req("https://a.ads.test/x.js", RQM_SCRIPT)), 0);
    assert_int_equal(asks(s, 1, WR_BEFORE_REQUEST, req("https://a.ads.test/x.js", RQM_SCRIPT)), 0);
    /* a second, observing listener never makes a question blocking by itself */
    assert_int_equal(msg(s, 0, "l\t2\t{\"ev\":\"onBeforeRequest\"}"), 1);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, req("https://ok.test/x.png", RQM_IMAGE)), 2);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, req("https://a.ads.test/x.js", RQM_SCRIPT)), 1);
    assert_int_equal(msg(s, 0, "u\t1\t0"), 1);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, req("https://a.ads.test/x.js", RQM_SCRIPT)), 2);
    wr_ext_gone(s, 0);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, req("https://a.ads.test/x.js", RQM_SCRIPT)), 0);
    /* not a listener message: routed elsewhere */
    assert_int_equal(msg(s, 0, "m\t1\t{}"), 0);
    assert_int_equal(msg(s, 0, "l"), 0);
    wr_free(s);
}

static void test_permissions(void **state) {
    (void)state;
    static const char L[] = "l\t1\t{\"ev\":\"onBeforeRequest\",\"urls\":[\"<all_urls>\"],\"block\":true}";
    static const char O[] = "l\t2\t{\"ev\":\"onBeforeRequest\",\"urls\":[\"<all_urls>\"]}";
    wr_state *s = wr_new();
    wr_request r = req("https://a.test/", RQM_SCRIPT);
    assert_int_equal(msg(s, 0, L), 1);                       /* undeclared extension */
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, r), 0);
    set(s, 0, MF("\"<all_urls>\""));                         /* no webRequest */
    msg(s, 0, L); msg(s, 0, O);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, r), 0);
    assert_int_equal(wr_may_block(s, 0), 0);
    set(s, 0, MF("\"webRequest\",\"<all_urls>\""));          /* observing only */
    msg(s, 0, L);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, r), 0);
    msg(s, 0, O);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, r), 2);
    set(s, 0, MF("\"webRequest\",\"webRequestBlocking\",\"https://a.test/*\""));
    assert_int_equal(wr_may_block(s, 0), 1);
    msg(s, 0, L);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, r), 0);   /* page.test, who asks, is not covered */
    r.initiator = "https://a.test/p";
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, r), 1);
    r.initiator = NULL;
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, r), 1);
    r.url = "https://b.test/";
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, r), 0);
    static const char H[] = "{\"host_permissions\":[\"https://b.test/*\"],\"permissions\":[\"webRequest\",\"webRequestBlocking\"]}";
    set(s, 0, H);
    msg(s, 0, L);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, r), 1);
    assert_int_equal(wr_set_ext(s, 0, "[", 1), -1);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, r), 0);
    assert_int_equal(wr_set_ext(s, WR_MAX_EXTS, H, sizeof H - 1), -1);
    wr_free(s);
}

static void test_details(void **state) {
    (void)state;
    wr_state *s = wr_new();
    set(s, 3, ALL);
    msg(s, 3, "l\t5\t{\"ev\":\"onBeforeRequest\",\"block\":true}");
    msg(s, 3, "l\t6\t{\"ev\":\"onCompleted\"}");
    wr_request r = req("https://x.test/a\"b?<c>", RQM_FETCH);
    r.method = "post";
    int b = 0;
    size_t n = 0;
    char *q = wr_question(s, 3, WR_BEFORE_REQUEST, &r, 77, &b, &n);
    assert_non_null(q);
    assert_int_equal(strncmp(q, "w\t77\t", 5), 0);
    jsl_doc *d = jsl_parse(q + 5, n - 5, 0);
    assert_non_null(d);
    int o = jsl_root(d), det = jsl_get(d, o, "d");
    assert_string_equal(jsl_get_str(d, o, "ev"), "onBeforeRequest");
    assert_true(jsl_num(d, jsl_at(d, jsl_get(d, o, "ids"), 0)) == 5.0);
    assert_string_equal(jsl_get_str(d, det, "url"), "https://x.test/a\"b?<c>");
    assert_string_equal(jsl_get_str(d, det, "method"), "POST");
    assert_string_equal(jsl_get_str(d, det, "type"), "xmlhttprequest");
    assert_string_equal(jsl_get_str(d, det, "requestId"), "42");
    assert_string_equal(jsl_get_str(d, det, "originUrl"), "https://page.test/a");
    assert_string_equal(jsl_get_str(d, det, "documentUrl"), "https://page.test/a");
    assert_string_equal(jsl_get_str(d, det, "initiator"), "https://page.test");
    assert_true(jsl_num(d, jsl_get(d, det, "tabId")) == 7.0);
    assert_true(jsl_num(d, jsl_get(d, det, "parentFrameId")) == -1.0);
    assert_int_equal(jsl_type_of(d, jsl_get(d, det, "thirdParty")), JSL_TRUE);
    assert_int_equal(jsl_get(d, det, "statusCode"), -1);
    jsl_free(d);
    free(q);
    r.status = 404;
    r.initiator = NULL;
    r.url = "https://x.test/";
    q = wr_question(s, 3, WR_COMPLETED, &r, 77, &b, &n);
    assert_non_null(q);
    assert_int_equal(b, 0);
    assert_non_null(strstr(q, "\"statusCode\":404"));
    assert_null(strstr(q, "originUrl"));
    free(q);
    msg(s, 3, "l\t7\t{\"ev\":\"onBeforeRedirect\",\"block\":true}");   /* only watches: refused */
    assert_int_equal(asks(s, 3, WR_BEFORE_REDIRECT, r), 0);
    msg(s, 3, "l\t7\t{\"ev\":\"onBeforeRedirect\",\"headers\":true}");
    r.status = 302;
    r.redirect = "https://y.test/\"";
    r.headers = "Location: /\n";
    q = wr_question(s, 3, WR_BEFORE_REDIRECT, &r, 77, &b, &n);
    assert_non_null(q);
    assert_int_equal(b, 0);
    assert_non_null(strstr(q, "\"statusCode\":302"));
    assert_non_null(strstr(q, "\"redirectUrl\":\"https://y.test/\\\"\""));
    assert_non_null(strstr(q, "\"responseHeaders\":[{\"name\":\"Location\""));
    free(q);
    assert_string_equal(wr_type_name(RQM_DOCUMENT), "main_frame");
    assert_string_equal(wr_type_name(RQM_IFRAME), "sub_frame");
    assert_string_equal(wr_type_name(-3), "other");
    wr_free(s);
}

static const char *edit(ho_side side, const char *lines, const char *j) {
    static char b[256];
    return wr_answer_headers(j, strlen(j), side, lines, b, sizeof b) == 0 ? b : NULL;
}

static void test_header_events(void **state) {
    (void)state;
    wr_state *s = wr_new();
    set(s, 0, ALL);
    msg(s, 0, "l\t1\t{\"ev\":\"onBeforeSendHeaders\",\"block\":true,\"headers\":true}");
    msg(s, 0, "l\t2\t{\"ev\":\"onHeadersReceived\",\"block\":true}");
    msg(s, 0, "l\t3\t{\"ev\":\"onSendHeaders\",\"block\":true}");      /* only watches: refused */
    wr_request r = req("https://a.test/", RQM_IMAGE);
    r.headers = "Accept: a\"b\nnoise\nX: \n";
    r.status = 201;
    int b = 0;
    size_t n = 0;
    char *q = wr_question(s, 0, WR_BEFORE_HEADERS, &r, 9, &b, &n);
    assert_non_null(q);
    assert_int_equal(b, 1);
    assert_non_null(strstr(q, "\"requestHeaders\":[{\"name\":\"Accept\",\"value\":\"a\\\"b\"},{\"name\":\"X\",\"value\":\"\"}]"));
    assert_null(strstr(q, "statusCode"));
    free(q);
    q = wr_question(s, 0, WR_HEADERS_RECEIVED, &r, 9, &b, &n);
    assert_non_null(q);
    assert_non_null(strstr(q, "\"statusCode\":201"));
    assert_null(strstr(q, "responseHeaders"));                        /* it did not ask for them */
    free(q);
    assert_int_equal(asks(s, 0, WR_SEND_HEADERS, r), 0);
    wr_free(s);

    static const char L[] = "Accept: a\nReferer: https://p/\nCookie: s=1\nHost: h\n";
    assert_string_equal(edit(HO_REQUEST, L, "{}"), "");
    assert_string_equal(edit(HO_REQUEST, L, "{\"headers\":[{\"name\":\"accept\",\"value\":\"a\"},{\"name\":\"referer\",\"value\":\"https://p/\"},"
                             "{\"name\":\"Cookie\",\"value\":null},{\"name\":\"DNT\",\"value\":\"1\"}]}"), "=dnt: 1\n");
    assert_string_equal(edit(HO_REQUEST, L, "{\"headers\":[{\"name\":\"Accept\",\"value\":\"b\"},{\"name\":\"Referer\",\"value\":\"\"}]}"),
                        "=accept: b\n-referer\n-cookie\n");
    /* neither a second header hidden in a value nor a cookie of its own */
    assert_string_equal(edit(HO_REQUEST, "Accept: a\nCookie: s=1\n",
                             "{\"headers\":[{\"name\":\"Accept\",\"value\":\"b\\r\\nX: 1\"},{\"name\":\"cookie\",\"value\":\"s=2\"}]}"), "");
    assert_string_equal(edit(HO_RESPONSE, "CSP: a\nSet-Cookie: x\n", "{\"headers\":[{\"name\":\"csp\",\"value\":\"a\"},{\"name\":\"CSP\",\"value\":\"b\"}]}"),
                        "=csp: a\n+csp: b\n");
    char big[600];                                                    /* a change that does not fit is no agreement */
    int w = snprintf(big, sizeof big, "{\"headers\":[{\"name\":\"y\",\"value\":\"%0300d\"}]}", 1);
    assert_true(w > 0 && (size_t)w < sizeof big);
    assert_null(edit(HO_REQUEST, "", big));
}

static wr_verdict ans(const char *j, char *u, size_t cap) { return wr_answer(j, strlen(j), u, cap); }

static void test_answers(void **state) {
    (void)state;
    char u[32];
    uint64_t id = 0;
    const char *j = NULL;
    size_t jl = 0;
    assert_int_equal(wr_answer_id("W\t12\t{}", 7, &id, &j, &jl), 1);
    assert_true(id == 12 && jl == 2 && j[0] == '{');
    assert_int_equal(wr_answer_id("W\t\t{}", 5, &id, &j, &jl), 0);
    assert_int_equal(wr_answer_id("W\t99999999999999999999999\t{}", 28, &id, &j, &jl), 0);
    assert_int_equal(wr_answer_id("m\t1\t{}", 6, &id, &j, &jl), 0);
    assert_int_equal(wr_answer_id("W\t1", 3, &id, &j, &jl), 0);
    assert_int_equal(ans("{}", u, sizeof u), WR_PASS);
    assert_int_equal(ans("null", u, sizeof u), WR_PASS);
    assert_int_equal(ans("{\"cancel\":false}", u, sizeof u), WR_PASS);
    assert_int_equal(ans("{\"cancel\":true}", u, sizeof u), WR_CANCEL);
    assert_int_equal(ans("{\"cancel\":true,\"redirectUrl\":\"https://a.test/\"}", u, sizeof u), WR_CANCEL);
    assert_int_equal(ans("{\"redirectUrl\":\"https://a.test/\"}", u, sizeof u), WR_REDIRECT);
    assert_string_equal(u, "https://a.test/");
    assert_int_equal(ans("{\"redirectUrl\":\"https://a.test/aaaaaaaaaaaaaaaaaaaaaaaaaa\"}", u, sizeof u), WR_CANCEL);
    assert_int_equal(ans("{\"redirectUrl\":\"https://a.test/\\u0000x\"}", u, sizeof u), WR_CANCEL);
    assert_int_equal(ans("{\"redirectUrl\":\"\"}", u, sizeof u), WR_CANCEL);
    assert_int_equal(ans("{\"redirectUrl\":5}", u, sizeof u), WR_PASS);
    assert_int_equal(ans("{bad", u, sizeof u), WR_PASS);
}

static void test_bounds(void **state) {
    (void)state;
    wr_state *s = wr_new();
    set(s, 0, ALL);
    char m[128];
    for (unsigned i = 1; i <= WR_MAX_LISTENERS + 5; ++i) {
        snprintf(m, sizeof m, "l\t%u\t{\"ev\":\"onBeforeRequest\",\"urls\":[\"https://h%u.test/*\"],\"block\":true}", i, i);
        assert_int_equal(msg(s, 0, m), 1);
    }
    snprintf(m, sizeof m, "https://h%u.test/", WR_MAX_LISTENERS);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, req(m, RQM_IMAGE)), 1);
    snprintf(m, sizeof m, "https://h%u.test/", WR_MAX_LISTENERS + 1);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, req(m, RQM_IMAGE)), 0);
    /* the same id replaces, it does not add */
    msg(s, 0, "l\t1\t{\"ev\":\"onBeforeRequest\",\"urls\":[\"https://new.test/*\"],\"block\":true}");
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, req("https://new.test/", RQM_IMAGE)), 1);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, req("https://h1.test/", RQM_IMAGE)), 0);
    /* malformed: refused whole */
    msg(s, 0, "u\t1\t0");
    msg(s, 0, "l\t1\t{\"ev\":\"onBeforeRequest\",\"urls\":[\"https://q.test/*\",3],\"block\":true}");
    msg(s, 0, "l\t1\t{\"ev\":\"onNothing\",\"block\":true}");
    msg(s, 0, "l\t1\t[]");
    msg(s, 0, "l\tx\t{\"ev\":\"onBeforeRequest\",\"block\":true}");
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, req("https://q.test/", RQM_IMAGE)), 0);
    char *big = (char *)malloc(WR_MAX_URL + 64);
    assert_non_null(big);
    memset(big, 'a', WR_MAX_URL + 63);
    memcpy(big, "https://q.test/", 15);
    big[WR_MAX_URL + 63] = '\0';
    msg(s, 0, "l\t1\t{\"ev\":\"onBeforeRequest\",\"block\":true}");
    /* a URL too long to describe is still asked about: its extension must not be blind to it */
    wr_request r = req(big, RQM_IMAGE);
    assert_int_equal(asks(s, 0, WR_BEFORE_REQUEST, r), 1);
    free(big);
    wr_free(s);
    wr_free(NULL);
}

/* filterResponseData: who may read a body, and once. */
static void test_filters(void **state) {
    (void)state;
    wr_state *s = wr_new();
    set(s, 0, ALL);
    set(s, 1, "{\"permissions\":[\"webRequest\",\"<all_urls>\"]}");
    set(s, 2, "{\"permissions\":[\"webRequest\",\"webRequestBlocking\",\"https://a.test/*\"]}");
    wr_request r = req("https://a.test/x", RQM_SCRIPT);
    r.id = 7;
    r.initiator = NULL;
    for (uint16_t e = 0; e < 3; ++e) assert_int_equal(msg(s, e, "F\t7\t0"), 1);
    assert_int_equal(wr_filter_take(s, 0, &r), 1);
    assert_int_equal(wr_filter_take(s, 0, &r), 0);
    assert_int_equal(wr_filter_take(s, 1, &r), 0);          /* it may only watch */
    assert_int_equal(wr_filter_take(s, 2, &r), 1);
    msg(s, 2, "F\t7\t0");
    r.url = "https://b.test/x";                              /* redirected where it has no permission */
    assert_int_equal(wr_filter_take(s, 2, &r), 0);
    r.url = "https://a.test/x";
    assert_int_equal(wr_filter_take(s, 2, &r), 0);          /* and it is forgotten */
    msg(s, 2, "F\t7\t0");
    r.initiator = "https://b.test/";
    assert_int_equal(wr_filter_take(s, 2, &r), 0);
    r.initiator = NULL;
    msg(s, 0, "F\t7\t0");
    wr_ext_gone(s, 0);
    assert_int_equal(wr_filter_take(s, 0, &r), 0);
    char m[64];
    for (unsigned i = 0; i <= WR_MAX_FILTERS; ++i) { snprintf(m, sizeof m, "F\t%u\t0", 100 + i); msg(s, 0, m); }
    r.id = 100;
    assert_int_equal(wr_filter_take(s, 0, &r), 0);
    r.id = 100 + WR_MAX_FILTERS;
    assert_int_equal(wr_filter_take(s, 0, &r), 1);
    uint64_t id = 0;
    int last = -1;
    const char *b = NULL;
    size_t n = 9;
    assert_int_equal(wr_filter_piece("G\t5\t1", 5, &id, &last, &b, &n), 1);
    assert_int_equal((int)id * 100 + last * 10 + (int)n, 510);
    assert_int_equal(wr_filter_piece("G\t5\t0QQ==", 9, &id, &last, &b, &n), 1);
    assert_memory_equal(b, "QQ==", n);
    assert_int_equal(last, 0);
    assert_int_equal(wr_filter_piece("G\t5\t2QQ==", 9, &id, &last, &b, &n), 0);
    assert_int_equal(wr_filter_piece("W\t5\t{}", 6, &id, &last, &b, &n), 0);
    wr_free(s);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_listener_filters),
        cmocka_unit_test(test_permissions),
        cmocka_unit_test(test_details),
        cmocka_unit_test(test_header_events),
        cmocka_unit_test(test_answers),
        cmocka_unit_test(test_bounds),
        cmocka_unit_test(test_filters),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
