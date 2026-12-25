/*
 * test_url — CMocka suite for the pure url module.
 *
 * Covers validation, scheme detection, dot-segment removal and the full
 * reference-resolution matrix (absolute, scheme-relative, absolute-path,
 * relative-path), the secure rejections (http downgrade, foreign schemes), and
 * the bounded-buffer / fail-closed edges.
 */

#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>

#include "url.h"

/* --- url_is_https / url_validate_https --- */

static void test_is_https(void **state) {
    (void)state;
    assert_int_equal(url_is_https("https://example.com"), 1);
    assert_int_equal(url_is_https("HTTPS://EXAMPLE.COM"), 1);
    assert_int_equal(url_is_https("https://example.com/path?q=1#f"), 1);
    assert_int_equal(url_is_https("http://example.com"), 0);
    assert_int_equal(url_is_https("https://"), 0);
    assert_int_equal(url_is_https("https:///nohostslash"), 0);
    assert_int_equal(url_is_https("ftp://x"), 0);
    assert_int_equal(url_is_https("example.com"), 0);
    assert_int_equal(url_is_https(NULL), 0);
}

static void test_validate_https(void **state) {
    (void)state;
    assert_int_equal(url_validate_https(NULL), URL_ERR_NULL_ARG);
    assert_int_equal(url_validate_https("https://example.com/path"), URL_OK);
    assert_int_equal(url_validate_https("HTTPS://EXAMPLE.COM"), URL_OK);
    assert_int_equal(url_validate_https("http://example.com"), URL_ERR_NOT_HTTPS);
    assert_int_equal(url_validate_https("file:///etc/passwd"), URL_ERR_NOT_HTTPS);
    assert_int_equal(url_validate_https("javascript:alert(1)"), URL_ERR_NOT_HTTPS);
    assert_int_equal(url_validate_https("https://"), URL_ERR_NOT_HTTPS);
}

/* Modern bundle URLs exceed 2048 bytes (google.com's xjs script URL measures 3456):
 * anything within URL_MAX_LEN must validate and resolve; far past it fails closed. */
static void test_validate_long_bundle_url(void **state) {
    (void)state;
    char url[URL_MAX_LEN + 128];
    size_t base = strlen("https://e.example/");
    memcpy(url, "https://e.example/", base);
    memset(url + base, 'a', 4000 - base);
    url[4000] = '\0';
    assert_int_equal(url_validate_https(url), URL_OK);

    char out[URL_MAX_LEN + 1];
    assert_int_equal(url_resolve_https("https://e.example/page", url + base - 1,
                                       out, sizeof out), URL_OK);

    memset(url + base, 'a', (URL_MAX_LEN + 100) - base);
    url[URL_MAX_LEN + 100] = '\0';
    assert_true(url_validate_https(url) != URL_OK);   /* past the cap: fail closed */
}

/* --- url_has_scheme --- */

static void test_has_scheme(void **state) {
    (void)state;
    assert_int_equal(url_has_scheme("https://x"), 1);
    assert_int_equal(url_has_scheme("mailto:a@b"), 1);
    assert_int_equal(url_has_scheme("javascript:void(0)"), 1);
    assert_int_equal(url_has_scheme("a+b-c.d:x"), 1);
    assert_int_equal(url_has_scheme("//host/path"), 0);
    assert_int_equal(url_has_scheme("/abs/path"), 0);
    assert_int_equal(url_has_scheme("relative/path"), 0);
    assert_int_equal(url_has_scheme("#fragment"), 0);
    assert_int_equal(url_has_scheme("?query"), 0);
    assert_int_equal(url_has_scheme("3com:x"), 0); /* scheme must start with ALPHA */
    assert_int_equal(url_has_scheme(NULL), 0);
}

/* --- url_authority_len --- */

static void test_authority_len(void **state) {
    (void)state;
    assert_int_equal((int)url_authority_len("https://h.example"), 17);
    assert_int_equal((int)url_authority_len("https://h.example/a/b"), 17);
    assert_int_equal((int)url_authority_len("https://h.example:8443/x"), 22);
    /* RFC 3986 3.2: a path-less URL's query/fragment is not part of the authority */
    assert_int_equal((int)url_authority_len("https://h.example?q=/x"), 17);
    assert_int_equal((int)url_authority_len("https://h.example#/f"), 17);
}

/* --- url_remove_dot_segments --- */

static void test_remove_dot_segments(void **state) {
    (void)state;
    char out[256];

    assert_int_equal(url_remove_dot_segments("/a/b/c", out, sizeof out), URL_OK);
    assert_string_equal(out, "/a/b/c");

    assert_int_equal(url_remove_dot_segments("/a/./b", out, sizeof out), URL_OK);
    assert_string_equal(out, "/a/b");

    assert_int_equal(url_remove_dot_segments("/a/b/../c", out, sizeof out), URL_OK);
    assert_string_equal(out, "/a/c");

    assert_int_equal(url_remove_dot_segments("/a/b/..", out, sizeof out), URL_OK);
    assert_string_equal(out, "/a/");

    assert_int_equal(url_remove_dot_segments("/../../x", out, sizeof out), URL_OK);
    assert_string_equal(out, "/x"); /* cannot climb above root */

    assert_int_equal(url_remove_dot_segments("/a//b", out, sizeof out), URL_OK);
    assert_string_equal(out, "/a//b"); /* empty segments are preserved, only . and .. collapse */

    assert_int_equal(url_remove_dot_segments("a/b/../c", out, sizeof out), URL_OK);
    assert_string_equal(out, "a/c"); /* relative path keeps relativity */

    assert_int_equal(url_remove_dot_segments("/a/b/", out, sizeof out), URL_OK);
    assert_string_equal(out, "/a/b/"); /* trailing slash preserved */
}

static void test_remove_dot_segments_nulls(void **state) {
    (void)state;
    char out[8];
    assert_int_equal(url_remove_dot_segments(NULL, out, sizeof out), URL_ERR_NULL_ARG);
    assert_int_equal(url_remove_dot_segments("/a", NULL, sizeof out), URL_ERR_NULL_ARG);
    assert_int_equal(url_remove_dot_segments("/a", out, 0), URL_ERR_NULL_ARG);
    assert_int_equal(url_remove_dot_segments("/aaaaaaaaaaaaaa", out, sizeof out), URL_ERR_OVERFLOW);
}

/* --- url_resolve_https --- */

static void test_resolve_absolute(void **state) {
    (void)state;
    char out[256];
    assert_int_equal(url_resolve_https("https://a.example/", "https://b.example/y",
                                       out, sizeof out), URL_OK);
    assert_string_equal(out, "https://b.example/y");
}

static void test_resolve_rejects_downgrade_and_schemes(void **state) {
    (void)state;
    char out[256];
    assert_int_equal(url_resolve_https("https://a.example/", "http://a.example/",
                                       out, sizeof out), URL_ERR_NOT_HTTPS);
    assert_int_equal(url_resolve_https("https://a.example/", "javascript:alert(1)",
                                       out, sizeof out), URL_ERR_NOT_HTTPS);
    assert_int_equal(url_resolve_https("https://a.example/", "data:text/html,x",
                                       out, sizeof out), URL_ERR_NOT_HTTPS);
    assert_int_equal(url_resolve_https("https://a.example/", "mailto:a@b",
                                       out, sizeof out), URL_ERR_NOT_HTTPS);
    assert_int_equal(url_resolve_https("https://a.example/", "ftp://a.example/",
                                       out, sizeof out), URL_ERR_NOT_HTTPS);
}

static void test_resolve_scheme_relative(void **state) {
    (void)state;
    char out[256];
    assert_int_equal(url_resolve_https("https://a.example/x", "//b.example/y",
                                       out, sizeof out), URL_OK);
    assert_string_equal(out, "https://b.example/y");
}

static void test_resolve_absolute_path(void **state) {
    (void)state;
    char out[256];
    assert_int_equal(url_resolve_https("https://h.example/a/b", "/search?q=1",
                                       out, sizeof out), URL_OK);
    assert_string_equal(out, "https://h.example/search?q=1");

    assert_int_equal(url_resolve_https("https://h.example", "/foo",
                                       out, sizeof out), URL_OK);
    assert_string_equal(out, "https://h.example/foo");
}

static void test_resolve_relative_path(void **state) {
    (void)state;
    char out[256];
    assert_int_equal(url_resolve_https("https://h.example/a/b", "foo",
                                       out, sizeof out), URL_OK);
    assert_string_equal(out, "https://h.example/a/foo");

    assert_int_equal(url_resolve_https("https://h.example", "foo",
                                       out, sizeof out), URL_OK);
    assert_string_equal(out, "https://h.example/foo");
}

static void test_resolve_dot_segments(void **state) {
    (void)state;
    char out[256];
    /* RFC 3986 canonicalisation of the resolved path. */
    assert_int_equal(url_resolve_https("https://h.example/a/b/", "../c",
                                       out, sizeof out), URL_OK);
    assert_string_equal(out, "https://h.example/a/c");

    assert_int_equal(url_resolve_https("https://h.example/a/b", "./d",
                                       out, sizeof out), URL_OK);
    assert_string_equal(out, "https://h.example/a/d");

    assert_int_equal(url_resolve_https("https://h.example/a/b", "/x/../y",
                                       out, sizeof out), URL_OK);
    assert_string_equal(out, "https://h.example/y");
}

static void test_resolve_fail_closed_on_bad_base(void **state) {
    (void)state;
    char out[256];
    /* A base that is not a valid https URL must not be trusted. */
    assert_int_equal(url_resolve_https("http://h.example/", "/x",
                                       out, sizeof out), URL_ERR_NOT_HTTPS);
    assert_int_equal(url_resolve_https("ftp://h.example/", "x",
                                       out, sizeof out), URL_ERR_NOT_HTTPS);
    assert_int_equal(url_resolve_https("https://", "x",
                                       out, sizeof out), URL_ERR_NOT_HTTPS);
}

static void test_resolve_null_and_overflow(void **state) {
    (void)state;
    char out[256];
    assert_int_equal(url_resolve_https(NULL, "/x", out, sizeof out), URL_ERR_NULL_ARG);
    assert_int_equal(url_resolve_https("https://h/", NULL, out, sizeof out), URL_ERR_NULL_ARG);
    assert_int_equal(url_resolve_https("https://h/", "/x", NULL, sizeof out), URL_ERR_NULL_ARG);
    assert_int_equal(url_resolve_https("https://h/", "/x", out, 0), URL_ERR_NULL_ARG);
    assert_int_equal(url_resolve_https("https://h.example/", "", out, sizeof out), URL_ERR_NOT_HTTPS);

    char tiny[12];
    assert_int_equal(url_resolve_https("https://h.example/", "/averylongpath/that/will/not/fit",
                                       tiny, sizeof tiny), URL_ERR_OVERFLOW);
}

/* --- url_omnibox_engine (spec/url.md) --- */

static void test_omnibox_engine_prefix(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    url_omni_kind k = URL_OMNI_NAVIGATE;
    assert_int_equal(url_omnibox_engine("linux kernel", URL_SE_BRAVE, &k, out, sizeof out), URL_OK);
    assert_int_equal(k, URL_OMNI_SEARCH);
    assert_string_equal(out, "https://search.brave.com/search?q=linux+kernel");
    char typed[URL_MAX_LEN + 1];
    assert_int_equal(url_omnibox_engine("linux kernel", URL_SE_BRAVE, &k, typed, sizeof typed), URL_OK);
    assert_int_equal(url_search_url("linux kernel", URL_SE_BRAVE, out, sizeof out), URL_OK);
    assert_string_equal(out, typed);
    assert_int_equal(url_search_url("example.org", URL_SE_BRAVE, out, sizeof out), URL_OK);
    assert_non_null(strstr(out, "q=example.org"));
    assert_int_equal(url_omnibox_engine("a&b", URL_SE_STARTPAGE, &k, out, sizeof out), URL_OK);
    assert_string_equal(out, "https://www.startpage.com/sp/search?query=a%26b");
    assert_int_equal(url_omnibox_engine("x y", URL_SE_GOOGLE, &k, out, sizeof out), URL_OK);
    assert_string_equal(out, "https://www.google.com/search?q=x+y");
    assert_int_equal(url_omnibox_engine("x y", URL_SE_DUCKDUCKGO, &k, out, sizeof out), URL_OK);
    assert_string_equal(out, URL_SEARCH_ENDPOINT "x+y");
    /* navigation does not depend on the engine */
    assert_int_equal(url_omnibox_engine("example.com", URL_SE_GOOGLE, &k, out, sizeof out), URL_OK);
    assert_int_equal(k, URL_OMNI_NAVIGATE);
    assert_string_equal(out, "https://example.com");
    /* javascript: is still searched, never executed, whatever the engine */
    assert_int_equal(url_omnibox_engine("javascript:alert(1)", URL_SE_BRAVE, &k, out, sizeof out), URL_OK);
    assert_int_equal(k, URL_OMNI_SEARCH);
    assert_int_equal(strncmp(out, "https://search.brave.com/search?q=", 34), 0);
}

static void test_omnibox_engine_out_of_range_is_default(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    url_omni_kind k;
    assert_int_equal(url_omnibox_engine("q", (url_search_engine)-1, &k, out, sizeof out), URL_OK);
    assert_string_equal(out, URL_SEARCH_ENDPOINT "q");
    assert_int_equal(url_omnibox_engine("q", URL_SE_COUNT, &k, out, sizeof out), URL_OK);
    assert_string_equal(out, URL_SEARCH_ENDPOINT "q");
    assert_int_equal(url_omnibox_engine("q", (url_search_engine)9999, &k, out, sizeof out), URL_OK);
    assert_string_equal(out, URL_SEARCH_ENDPOINT "q");
    assert_string_equal(url_search_endpoint((url_search_engine)77), URL_SEARCH_ENDPOINT);
    assert_string_equal(url_search_engine_name((url_search_engine)-3), "DuckDuckGo");
    assert_string_equal(url_search_engine_host(URL_SE_COUNT), "duckduckgo.com");
}

static void test_omnibox_engine_table(void **state) {
    (void)state;
    for (int e = 0; e < URL_SE_COUNT; ++e) {
        const char *ep = url_search_endpoint((url_search_engine)e);
        const char *host = url_search_engine_host((url_search_engine)e);
        assert_non_null(ep);
        assert_non_null(host);
        assert_true(strlen(url_search_engine_name((url_search_engine)e)) > 0);
        assert_int_equal(strncmp(ep, "https://", 8), 0);
        assert_int_equal(url_validate_https(ep), URL_OK);
        /* the endpoint's host is the trusted host or one of its subdomains */
        const char *h = ep + 8;
        size_t hl = strcspn(h, "/?");
        size_t tl = strlen(host);
        assert_true(hl >= tl);
        assert_int_equal(strncmp(h + hl - tl, host, tl), 0);
        assert_true(hl == tl || h[hl - tl - 1] == '.');
    }
    assert_string_equal(url_search_engine_host(URL_SE_BRAVE), "search.brave.com");
    /* the default is what url_omnibox uses */
    char a[URL_MAX_LEN + 1], b[URL_MAX_LEN + 1];
    url_omni_kind k1, k2;
    assert_int_equal(url_omnibox("hello world", &k1, a, sizeof a), URL_OK);
    assert_int_equal(url_omnibox_engine("hello world", URL_SE_DUCKDUCKGO, &k2, b, sizeof b), URL_OK);
    assert_string_equal(a, b);
    /* overflow fails closed */
    char small[40];
    assert_int_equal(url_omnibox_engine("hello", URL_SE_STARTPAGE, &k1, small, sizeof small), URL_ERR_OVERFLOW);
}

/* --- url_omnibox --- */

static void test_omnibox_navigate_https(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    url_omni_kind k = URL_OMNI_SEARCH;
    assert_int_equal(url_omnibox("https://example.com/path?q=1", &k, out, sizeof out), URL_OK);
    assert_int_equal(k, URL_OMNI_NAVIGATE);
    assert_string_equal(out, "https://example.com/path?q=1");
    /* surrounding whitespace is trimmed, not searched */
    assert_int_equal(url_omnibox("  https://example.com  ", &k, out, sizeof out), URL_OK);
    assert_int_equal(k, URL_OMNI_NAVIGATE);
    assert_string_equal(out, "https://example.com");
}

static void test_omnibox_bare_host_gets_https(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    url_omni_kind k = URL_OMNI_SEARCH;
    assert_int_equal(url_omnibox("example.com", &k, out, sizeof out), URL_OK);
    assert_int_equal(k, URL_OMNI_NAVIGATE);
    assert_string_equal(out, "https://example.com");

    assert_int_equal(url_omnibox("news.ycombinator.com/news", &k, out, sizeof out), URL_OK);
    assert_int_equal(k, URL_OMNI_NAVIGATE);
    assert_string_equal(out, "https://news.ycombinator.com/news");

    assert_int_equal(url_omnibox("localhost:8443/admin", &k, out, sizeof out), URL_OK);
    assert_int_equal(k, URL_OMNI_NAVIGATE);
    assert_string_equal(out, "https://localhost:8443/admin");
}

static void test_omnibox_http_upgraded_to_https(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    url_omni_kind k = URL_OMNI_SEARCH;
    /* Secure by Default: an http:// URL is navigated as https, never downgraded. */
    assert_int_equal(url_omnibox("http://example.com/x", &k, out, sizeof out), URL_OK);
    assert_int_equal(k, URL_OMNI_NAVIGATE);
    assert_string_equal(out, "https://example.com/x");
}

static void test_omnibox_search_for_queries(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    url_omni_kind k = URL_OMNI_NAVIGATE;
    /* whitespace => query */
    assert_int_equal(url_omnibox("best linux distro", &k, out, sizeof out), URL_OK);
    assert_int_equal(k, URL_OMNI_SEARCH);
    assert_string_equal(out, URL_SEARCH_ENDPOINT "best+linux+distro");

    /* single word, no dot => query (not a host) */
    assert_int_equal(url_omnibox("freedom", &k, out, sizeof out), URL_OK);
    assert_int_equal(k, URL_OMNI_SEARCH);
    assert_string_equal(out, URL_SEARCH_ENDPOINT "freedom");

    /* reserved characters are percent-encoded */
    assert_int_equal(url_omnibox("a&b=c+d", &k, out, sizeof out), URL_OK);
    assert_int_equal(k, URL_OMNI_SEARCH);
    assert_string_equal(out, URL_SEARCH_ENDPOINT "a%26b%3Dc%2Bd");
}

static void test_omnibox_foreign_scheme_is_searched_not_executed(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    url_omni_kind k = URL_OMNI_NAVIGATE;
    /* fail-closed: a dangerous scheme is treated as text, never run */
    assert_int_equal(url_omnibox("javascript:alert(1)", &k, out, sizeof out), URL_OK);
    assert_int_equal(k, URL_OMNI_SEARCH);
    assert_int_equal(url_omnibox("file:///etc/passwd", &k, out, sizeof out), URL_OK);
    assert_int_equal(k, URL_OMNI_SEARCH);
    assert_int_equal(url_omnibox("ftp://h.example/x", &k, out, sizeof out), URL_OK);
    assert_int_equal(k, URL_OMNI_SEARCH);
}

static void test_omnibox_nulls_and_empty(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    url_omni_kind k;
    assert_int_equal(url_omnibox(NULL, &k, out, sizeof out), URL_ERR_NULL_ARG);
    assert_int_equal(url_omnibox("x", NULL, out, sizeof out), URL_ERR_NULL_ARG);
    assert_int_equal(url_omnibox("x", &k, NULL, sizeof out), URL_ERR_NULL_ARG);
    assert_int_equal(url_omnibox("x", &k, out, 0), URL_ERR_NULL_ARG);
    /* empty / whitespace-only input is a (degenerate) empty search, never a crash */
    assert_int_equal(url_omnibox("   ", &k, out, sizeof out), URL_OK);
    assert_int_equal(k, URL_OMNI_SEARCH);
    assert_string_equal(out, URL_SEARCH_ENDPOINT);
}

/* --- url_search_rewrite: JS-SPA search page -> no-JS server-rendered endpoint --- */

static void test_search_rewrite_ddg_spa(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    /* the JS SPA results URL is rewritten to the html endpoint, query preserved */
    assert_int_equal(url_search_rewrite("https://duckduckgo.com/?q=grisuno",
                                        out, sizeof out), URL_OK);
    assert_string_equal(out, URL_SEARCH_ENDPOINT "grisuno");
    /* www host too, and extra params are dropped (only q survives) */
    assert_int_equal(url_search_rewrite("https://www.duckduckgo.com/?q=hello&t=h_&ia=web",
                                        out, sizeof out), URL_OK);
    assert_string_equal(out, URL_SEARCH_ENDPOINT "hello");
    /* q anywhere in the query, already percent-encoded value copied verbatim */
    assert_int_equal(url_search_rewrite("https://duckduckgo.com/?ia=web&q=a%20b",
                                        out, sizeof out), URL_OK);
    assert_string_equal(out, URL_SEARCH_ENDPOINT "a%20b");
}

static void test_search_rewrite_leaves_others_alone(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    /* already the no-JS endpoint: no rewrite (would loop) */
    assert_int_equal(url_search_rewrite("https://html.duckduckgo.com/html/?q=x",
                                        out, sizeof out), URL_ERR_NOT_HTTPS);
    /* the DDG homepage / no query is left as-is */
    assert_int_equal(url_search_rewrite("https://duckduckgo.com/", out, sizeof out),
                     URL_ERR_NOT_HTTPS);
    /* unrelated sites are never rewritten */
    assert_int_equal(url_search_rewrite("https://example.com/?q=x", out, sizeof out),
                     URL_ERR_NOT_HTTPS);
    /* a host that merely ends with duckduckgo.com is NOT matched (exact host) */
    assert_int_equal(url_search_rewrite("https://evilduckduckgo.com/?q=x",
                                        out, sizeof out), URL_ERR_NOT_HTTPS);
    /* Google is deliberately left untouched (no reliable no-JS endpoint) */
    assert_int_equal(url_search_rewrite("https://www.google.com/search?q=x",
                                        out, sizeof out), URL_ERR_NOT_HTTPS);
}

static void test_search_rewrite_nulls(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    assert_int_equal(url_search_rewrite(NULL, out, sizeof out), URL_ERR_NULL_ARG);
    assert_int_equal(url_search_rewrite("https://duckduckgo.com/?q=x", NULL,
                                        sizeof out), URL_ERR_NULL_ARG);
    assert_int_equal(url_search_rewrite("https://duckduckgo.com/?q=x", out, 0),
                     URL_ERR_NULL_ARG);
    /* not even a valid absolute https URL: fails closed, not a crash */
    assert_int_equal(url_search_rewrite("not a url", out, sizeof out),
                     URL_ERR_NOT_HTTPS);
}

/* --- url_is_file / url_file_path / url_resolve_file --- */

static void test_is_file_and_path(void **state) {
    (void)state;
    assert_int_equal(url_is_file("file:///home/u/a.html"), 1);
    assert_int_equal(url_is_file("FILE:///x"), 1);
    assert_int_equal(url_is_file("file://host/x"), 0); /* needs absolute path (///), not a host */
    assert_int_equal(url_is_file("file:relative"), 0);
    assert_int_equal(url_is_file("https://example.com"), 0);
    assert_int_equal(url_is_file(NULL), 0);
    assert_string_equal(url_file_path("file:///home/u/a.html"), "/home/u/a.html");
    assert_null(url_file_path("https://example.com"));
}

static void test_resolve_file_relative(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    /* sibling and child resources resolve and stay confined */
    assert_int_equal(url_resolve_file("file:///a/docs/index.html", "logo.png",
                                      out, sizeof out), URL_OK);
    assert_string_equal(out, "file:///a/docs/logo.png");
    assert_int_equal(url_resolve_file("file:///a/docs/index.html", "img/x.png",
                                      out, sizeof out), URL_OK);
    assert_string_equal(out, "file:///a/docs/img/x.png");
    /* a "." / ".." that stays inside is collapsed and allowed */
    assert_int_equal(url_resolve_file("file:///a/docs/index.html", "sub/../logo.png",
                                      out, sizeof out), URL_OK);
    assert_string_equal(out, "file:///a/docs/logo.png");
    /* an absolute path inside the subtree is allowed */
    assert_int_equal(url_resolve_file("file:///a/docs/index.html", "/a/docs/sub/p.png",
                                      out, sizeof out), URL_OK);
    assert_string_equal(out, "file:///a/docs/sub/p.png");
}

static void test_resolve_file_confinement_fail_closed(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    /* "../" escaping the document directory is rejected */
    assert_int_equal(url_resolve_file("file:///a/docs/index.html", "../secret.png",
                                      out, sizeof out), URL_ERR_NOT_LOCAL);
    assert_int_equal(url_resolve_file("file:///a/docs/index.html", "../../etc/passwd",
                                      out, sizeof out), URL_ERR_NOT_LOCAL);
    /* an absolute path outside the subtree is rejected */
    assert_int_equal(url_resolve_file("file:///a/docs/index.html", "/etc/passwd",
                                      out, sizeof out), URL_ERR_NOT_LOCAL);
    /* a sibling directory sharing a name prefix must not pass the prefix check */
    assert_int_equal(url_resolve_file("file:///a/docs/index.html", "/a/docsEVIL/x.png",
                                      out, sizeof out), URL_ERR_NOT_LOCAL);
    /* a remote / foreign-scheme src on a local page never loads (no phone-home) */
    assert_int_equal(url_resolve_file("file:///a/docs/index.html", "https://tracker/x.png",
                                      out, sizeof out), URL_ERR_NOT_LOCAL);
    assert_int_equal(url_resolve_file("file:///a/docs/index.html", "//evil/x.png",
                                      out, sizeof out), URL_ERR_NOT_LOCAL);
    /* an empty ref and a non-file base both fail closed */
    assert_int_equal(url_resolve_file("file:///a/docs/index.html", "",
                                      out, sizeof out), URL_ERR_NOT_LOCAL);
    assert_int_equal(url_resolve_file("https://example.com/p", "logo.png",
                                      out, sizeof out), URL_ERR_NOT_LOCAL);
}

static void test_resolve_file_nulls(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    assert_int_equal(url_resolve_file(NULL, "x", out, sizeof out), URL_ERR_NULL_ARG);
    assert_int_equal(url_resolve_file("file:///a/b", NULL, out, sizeof out), URL_ERR_NULL_ARG);
    assert_int_equal(url_resolve_file("file:///a/b", "x", NULL, sizeof out), URL_ERR_NULL_ARG);
    assert_int_equal(url_resolve_file("file:///a/b", "x", out, 0), URL_ERR_NULL_ARG);
}

/* --- url_split (WHATWG-location decomposition) --- */

/* Asserts a (ptr,len) span equals the expected C string exactly. */
static void assert_span(const char *p, size_t len, const char *expect) {
    assert_int_equal(len, strlen(expect));
    assert_memory_equal(p, expect, len);
}

static void test_split_full_url(void **state) {
    (void)state;
    url_parts u;
    static const char URL[] = "https://example.com:8443/a/b?x=1&y=2#frag";
    assert_int_equal(url_split(URL, &u), URL_OK);
    assert_span(u.href, u.href_len, URL);
    assert_span(u.protocol, u.protocol_len, "https:");
    assert_span(u.origin, u.origin_len, "https://example.com:8443");
    assert_span(u.host, u.host_len, "example.com:8443");
    assert_span(u.hostname, u.hostname_len, "example.com");
    assert_span(u.port, u.port_len, "8443");
    assert_span(u.pathname, u.pathname_len, "/a/b");
    assert_span(u.search, u.search_len, "?x=1&y=2");
    assert_span(u.hash, u.hash_len, "#frag");
    /* every span must alias the input */
    assert_true(u.href == URL);
    assert_true(u.hostname >= URL && u.hostname < URL + sizeof URL);
}

static void test_split_no_port_no_path(void **state) {
    (void)state;
    url_parts u;
    assert_int_equal(url_split("https://example.com", &u), URL_OK);
    assert_span(u.host, u.host_len, "example.com");
    assert_span(u.hostname, u.hostname_len, "example.com");
    assert_int_equal(u.port_len, 0);    /* no explicit port */
    assert_int_equal(u.pathname_len, 0); /* empty path; consumer presents "/" */
    assert_int_equal(u.search_len, 0);
    assert_int_equal(u.hash_len, 0);
    assert_span(u.origin, u.origin_len, "https://example.com");
}

static void test_split_query_without_fragment(void **state) {
    (void)state;
    url_parts u;
    assert_int_equal(url_split("https://h.test/p/q?a=b", &u), URL_OK);
    assert_span(u.pathname, u.pathname_len, "/p/q");
    assert_span(u.search, u.search_len, "?a=b");
    assert_int_equal(u.hash_len, 0);
}

static void test_split_fragment_without_query(void **state) {
    (void)state;
    url_parts u;
    assert_int_equal(url_split("https://h.test/p#sec", &u), URL_OK);
    assert_span(u.pathname, u.pathname_len, "/p");
    assert_int_equal(u.search_len, 0);
    assert_span(u.hash, u.hash_len, "#sec");
}

/* The read side of `location` also decomposes a local file:// page (spec/anchor.md):
 * origin is opaque ("null"), host empty; url_split itself stays https-only. */
static void test_split_location_file(void **state) {
    (void)state;
    url_parts u;
    assert_int_equal(url_split_location("file:///d/p.html?q=1#t1", &u), URL_OK);
    assert_span(u.protocol, u.protocol_len, "file:");
    assert_span(u.origin, u.origin_len, "null");
    assert_int_equal(u.host_len, 0);
    assert_int_equal(u.hostname_len, 0);
    assert_int_equal(u.port_len, 0);
    assert_span(u.pathname, u.pathname_len, "/d/p.html");
    assert_span(u.search, u.search_len, "?q=1");
    assert_span(u.hash, u.hash_len, "#t1");
    /* WHATWG: an empty fragment reads as "" (the href keeps its '#') */
    assert_int_equal(url_split_location("file:///d/p.html#", &u), URL_OK);
    assert_int_equal(u.hash_len, 0);
    assert_int_equal(url_split_location("https://h.test/p?#", &u), URL_OK);
    assert_int_equal(u.hash_len, 0);
    assert_int_equal(u.search_len, 0);
    assert_int_equal(url_split_location("https://h.test/p#sec", &u), URL_OK);
    assert_span(u.hash, u.hash_len, "#sec");
    assert_span(u.origin, u.origin_len, "https://h.test");
    assert_int_not_equal(url_split_location("file://host/p", &u), URL_OK);  /* no remote file */
    assert_int_not_equal(url_split_location("http://h.test/", &u), URL_OK);
    assert_int_not_equal(url_split_location("file:relative", &u), URL_OK);
    assert_int_equal(url_split_location(NULL, &u), URL_ERR_NULL_ARG);
    /* An extension's own page: scripts route on location.pathname/search. */
    assert_int_equal(url_split_location("moz-extension://a@b.net/options/i.html?q=1#nav", &u), URL_OK);
    assert_int_equal(u.protocol_len, 14);
    assert_int_equal(u.host_len, 7);
    assert_memory_equal(u.host, "a@b.net", 7);
    assert_int_equal(u.hostname_len, 7);
    assert_int_equal(u.port_len, 0);
    assert_int_equal(u.origin_len, 23);
    assert_int_equal(u.pathname_len, 15);
    assert_memory_equal(u.pathname, "/options/i.html", 15);
    assert_int_equal(u.search_len, 4);
    assert_int_equal(u.hash_len, 4);
    assert_int_equal(url_split_location("moz-extension://x#", &u), URL_OK);
    assert_int_equal(u.pathname_len, 0);
    assert_int_equal(u.hash_len, 0);
    assert_int_not_equal(url_split_location("moz-extension:///p", &u), URL_OK);
    assert_int_not_equal(url_split("file:///d/p.html", &u), URL_OK);         /* unchanged */
}

static void test_split_ipv6_literal_with_port(void **state) {
    (void)state;
    url_parts u;
    assert_int_equal(url_split("https://[2001:db8::1]:443/p", &u), URL_OK);
    assert_span(u.host, u.host_len, "[2001:db8::1]:443");
    assert_span(u.hostname, u.hostname_len, "[2001:db8::1]"); /* brackets kept */
    assert_span(u.port, u.port_len, "443");
    assert_span(u.pathname, u.pathname_len, "/p");
}

/* --- url_extract_userinfo --- */

static void test_extract_userinfo_basic(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    char *user = NULL, *pass = NULL;
    url_status us = url_extract_userinfo("https://test:1234@httpbin.org/basic-auth/test/1234",
                                         out, sizeof out, &user, &pass);
    assert_int_equal(us, URL_OK);
    assert_string_equal(out, "https://httpbin.org/basic-auth/test/1234");
    assert_string_equal(user, "test");
    assert_string_equal(pass, "1234");
    free(user); free(pass);
}

static void test_extract_userinfo_user_only(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    char *user = NULL, *pass = NULL;
    url_status us = url_extract_userinfo("https://alice@example.com/",
                                         out, sizeof out, &user, &pass);
    assert_int_equal(us, URL_OK);
    assert_string_equal(out, "https://example.com/");
    assert_string_equal(user, "alice");
    assert_string_equal(pass, "");
    free(user); free(pass);
}

static void test_extract_userinfo_no_userinfo(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    char *user = (char*)0xdead, *pass = (char*)0xdead; /* must be set to NULL */
    url_status us = url_extract_userinfo("https://example.com/path",
                                         out, sizeof out, &user, &pass);
    assert_int_equal(us, URL_OK);
    assert_string_equal(out, "https://example.com/path");
    assert_ptr_equal(user, NULL);
    assert_ptr_equal(pass, NULL);
}

static void test_extract_userinfo_non_https_passthrough(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    char *user = (char*)0xdead, *pass = (char*)0xdead;
    url_status us = url_extract_userinfo("http://user:pass@example.com/",
                                         out, sizeof out, &user, &pass);
    assert_int_equal(us, URL_OK);
    assert_string_equal(out, "http://user:pass@example.com/");
    assert_ptr_equal(user, NULL);
    assert_ptr_equal(pass, NULL);
}

static void test_extract_userinfo_https_subresource_no_auth(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    char *user = (char*)0xdead, *pass = (char*)0xdead;
    /* For a sub-resource fetch the URL has no userinfo */
    url_status us = url_extract_userinfo("https://httpbin.org/image/png",
                                         out, sizeof out, &user, &pass);
    assert_int_equal(us, URL_OK);
    assert_string_equal(out, "https://httpbin.org/image/png");
    assert_ptr_equal(user, NULL);
    assert_ptr_equal(pass, NULL);
}

static void test_extract_userinfo_nulls(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    char *user = NULL;
    assert_int_equal(url_extract_userinfo(NULL, out, sizeof out, &user, NULL), URL_ERR_NULL_ARG);
    assert_int_equal(url_extract_userinfo("https://x/", NULL, sizeof out, &user, NULL), URL_ERR_NULL_ARG);
    assert_int_equal(url_extract_userinfo("https://x/", out, 0, &user, NULL), URL_ERR_NULL_ARG);
    assert_int_equal(url_extract_userinfo("https://x/", out, sizeof out, NULL, NULL), URL_OK);
}

static void test_extract_userinfo_at_authority_start(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    char *user = (char*)0xdead, *pass = (char*)0xdead;
    /* "@" at start of authority is not valid userinfo — pass through unchanged. */
    url_status us = url_extract_userinfo("https://@example.com/",
                                         out, sizeof out, &user, &pass);
    assert_int_equal(us, URL_OK);
    assert_string_equal(out, "https://@example.com/");
    assert_ptr_equal(user, NULL);
    assert_ptr_equal(pass, NULL);
}

static void test_extract_userinfo_no_at_sign(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    char *user = (char*)0xdead, *pass = (char*)0xdead;
    /* No '@' at all: pass through. */
    url_status us = url_extract_userinfo("https://example.com:8443/admin",
                                         out, sizeof out, &user, &pass);
    assert_int_equal(us, URL_OK);
    assert_string_equal(out, "https://example.com:8443/admin");
    assert_ptr_equal(user, NULL);
    assert_ptr_equal(pass, NULL);
}

static void test_extract_userinfo_empty_password(void **state) {
    (void)state;
    char out[URL_MAX_LEN + 1];
    char *user = NULL, *pass = NULL;
    url_status us = url_extract_userinfo("https://user:@host/",
                                         out, sizeof out, &user, &pass);
    assert_int_equal(us, URL_OK);
    assert_string_equal(out, "https://host/");
    assert_string_equal(user, "user");
    assert_string_equal(pass, "");
    free(user); free(pass);
}

static void test_split_fail_closed_non_https(void **state) {
    (void)state;
    url_parts u;
    assert_int_equal(url_split(NULL, &u), URL_ERR_NULL_ARG);
    assert_int_equal(url_split("https://x", NULL), URL_ERR_NULL_ARG);
    assert_int_equal(url_split("http://example.com", &u), URL_ERR_NOT_HTTPS);
    assert_int_equal(url_split("file:///etc/passwd", &u), URL_ERR_NOT_HTTPS);
    assert_int_equal(url_split("javascript:alert(1)", &u), URL_ERR_NOT_HTTPS);
    assert_int_equal(url_split("https://", &u), URL_ERR_NOT_HTTPS); /* empty host */
}

/* --- url_history_target (spec/url.md 2.x) --- */

static void test_history_target_same_origin(void **state) {
    (void)state;
    char out[URL_MAX_LEN];
    assert_int_equal(url_history_target("https://a.test/x/y?q=1", "/p/2?t=3#h", out, sizeof out), URL_OK);
    assert_string_equal(out, "https://a.test/p/2?t=3#h");
    assert_int_equal(url_history_target("https://a.test/x/y", "z", out, sizeof out), URL_OK);
    assert_string_equal(out, "https://a.test/x/z");
    assert_int_equal(url_history_target("https://a.test/x", "https://a.test/abs", out, sizeof out), URL_OK);
    assert_string_equal(out, "https://a.test/abs");
    assert_int_equal(url_history_target("https://a.test/x", "", out, sizeof out), URL_OK);
    assert_string_equal(out, "https://a.test/x");
    /* RFC 3986 5.2.2: query-only keeps the path, fragment-only keeps path+query */
    assert_int_equal(url_history_target("https://a.test/p?q=1#o", "#f", out, sizeof out), URL_OK);
    assert_string_equal(out, "https://a.test/p?q=1#f");
    assert_int_equal(url_history_target("https://a.test/p?q=1#o", "?z=2", out, sizeof out), URL_OK);
    assert_string_equal(out, "https://a.test/p?z=2");
    /* a path-less base with a slash in its query is still the same origin */
    assert_int_equal(url_history_target("https://a.test?r=/x", "/p", out, sizeof out), URL_OK);
    assert_string_equal(out, "https://a.test/p");
}

static void test_history_target_cross_origin_rejected(void **state) {
    (void)state;
    char out[URL_MAX_LEN];
    assert_int_equal(url_history_target("https://a.test/x", "https://evil.test/", out, sizeof out),
                     URL_ERR_NOT_HTTPS);
    assert_int_equal(url_history_target("https://a.test/x", "https://a.test:8443/", out, sizeof out),
                     URL_ERR_NOT_HTTPS);
    assert_int_equal(url_history_target("https://a.test/x", "//evil.test/p", out, sizeof out),
                     URL_ERR_NOT_HTTPS);
    assert_int_equal(url_history_target("https://a.test/x", "javascript:alert(1)", out, sizeof out),
                     URL_ERR_NOT_HTTPS);
    assert_int_equal(url_history_target("https://a.test/x", "http://a.test/", out, sizeof out),
                     URL_ERR_NOT_HTTPS);
}

/* An extension page routes inside its own package (Bitwarden's popup is an Angular app). */
static void test_history_target_extension(void **state) {
    (void)state;
    char out[URL_MAX_LEN];
    const char *b = "moz-extension://{a-b}/popup/index.html?q=1#/old";
    assert_int_equal(url_history_target(b, "#/login", out, sizeof out), URL_OK);
    assert_string_equal(out, "moz-extension://{a-b}/popup/index.html?q=1#/login");
    assert_int_equal(url_history_target(b, "?z=2", out, sizeof out), URL_OK);
    assert_string_equal(out, "moz-extension://{a-b}/popup/index.html?z=2");
    assert_int_equal(url_history_target(b, "", out, sizeof out), URL_OK);
    assert_string_equal(out, b);
    assert_int_equal(url_history_target(b, "/x/y.html", out, sizeof out), URL_OK);
    assert_string_equal(out, "moz-extension://{a-b}/x/y.html");
    assert_int_equal(url_history_target(b, "moz-extension://{a-b}/z", out, sizeof out), URL_OK);
    assert_string_equal(out, "moz-extension://{a-b}/z");
    assert_int_equal(url_history_target(b, "moz-extension://other/z", out, sizeof out), URL_ERR_NOT_LOCAL);
    assert_int_equal(url_history_target(b, "https://a.test/", out, sizeof out), URL_ERR_NOT_LOCAL);
    assert_int_equal(url_history_target(b, "//a.test/", out, sizeof out), URL_ERR_NOT_LOCAL);
    assert_int_equal(url_history_target("https://a.test/", b, out, sizeof out), URL_ERR_NOT_HTTPS);
}

static void test_history_target_file_query_fragment_only(void **state) {
    (void)state;
    char out[URL_MAX_LEN];
    assert_int_equal(url_history_target("file:///d/p.html?a=1#x", "?b=2", out, sizeof out), URL_OK);
    assert_string_equal(out, "file:///d/p.html?b=2");
    assert_int_equal(url_history_target("file:///d/p.html?a=1#x", "#y", out, sizeof out), URL_OK);
    assert_string_equal(out, "file:///d/p.html?a=1#y");
    assert_int_equal(url_history_target("file:///d/p.html", "other.html", out, sizeof out),
                     URL_ERR_NOT_LOCAL);
    assert_int_equal(url_history_target("file:///d/p.html", "https://a.test/", out, sizeof out),
                     URL_ERR_NOT_LOCAL);
    /* The stored absolute URL of an entry of the SAME document (Back/Forward re-resolves
     * it, spec/anchor.md): accepted as is; another document still is not. */
    assert_int_equal(url_history_target("file:///d/p.html#t1", "file:///d/p.html#", out, sizeof out),
                     URL_OK);
    assert_string_equal(out, "file:///d/p.html#");
    assert_int_equal(url_history_target("file:///d/p.html?a#t1", "file:///d/p.html?b", out, sizeof out),
                     URL_OK);
    assert_string_equal(out, "file:///d/p.html?b");
    assert_int_equal(url_history_target("file:///d/p.html", "file:///d/q.html#x", out, sizeof out),
                     URL_ERR_NOT_LOCAL);
    assert_int_equal(url_history_target("file:///d/p.html", "file:///d/p.htmlx", out, sizeof out),
                     URL_ERR_NOT_LOCAL);
}

static void test_history_target_bad_args(void **state) {
    (void)state;
    char out[16];
    assert_int_equal(url_history_target(NULL, "x", out, sizeof out), URL_ERR_NULL_ARG);
    assert_int_equal(url_history_target("https://a.test/", NULL, out, sizeof out), URL_ERR_NULL_ARG);
    assert_int_equal(url_history_target("https://a.test/", "x", out, 0), URL_ERR_NULL_ARG);
    assert_int_equal(url_history_target("https://a.test/", "/long/path/beyond", out, sizeof out),
                     URL_ERR_OVERFLOW);
    assert_int_equal(url_history_target("about:blank", "x", out, sizeof out), URL_ERR_NOT_HTTPS);
}

/* moz-extension: an extension's own package, nothing else (spec/ext_background.md). */
static void test_resolve_extension(void **state) {
    (void)state;
    char o[256];
    const char *b = "moz-extension://ext@x/js/background.js";
    assert_int_equal(url_is_extension(b), 1);
    assert_int_equal(url_is_extension("https://a.test/"), 0);
    assert_int_equal(url_resolve_extension(b, "./ext.js", o, sizeof o), URL_OK);
    assert_string_equal(o, "moz-extension://ext@x/js/ext.js");
    assert_int_equal(url_resolve_extension(b, "../rulesets/a.json?x=1", o, sizeof o), URL_OK);
    assert_string_equal(o, "moz-extension://ext@x/rulesets/a.json?x=1");
    assert_int_equal(url_resolve_extension(b, "/lib/x.js", o, sizeof o), URL_OK);
    assert_string_equal(o, "moz-extension://ext@x/lib/x.js");
    assert_int_equal(url_resolve_extension(b, "../../../../etc/passwd", o, sizeof o), URL_OK);
    assert_string_equal(o, "moz-extension://ext@x/etc/passwd");          /* clamped at the root */
    assert_int_equal(url_resolve_extension(b, "moz-extension://ext@x/a.js", o, sizeof o), URL_OK);
    assert_string_equal(o, "moz-extension://ext@x/a.js");
    /* another extension, the network, or no authority: refused */
    assert_int_not_equal(url_resolve_extension(b, "moz-extension://other@x/a.js", o, sizeof o), URL_OK);
    assert_int_not_equal(url_resolve_extension(b, "https://evil.test/a.js", o, sizeof o), URL_OK);
    assert_int_not_equal(url_resolve_extension(b, "//evil.test/a.js", o, sizeof o), URL_OK);
    assert_int_not_equal(url_resolve_extension("https://a.test/", "x.js", o, sizeof o), URL_OK);
    assert_int_not_equal(url_resolve_extension("moz-extension:///x", "x.js", o, sizeof o), URL_OK);
    assert_int_not_equal(url_resolve_extension(b, "a.js", o, 20), URL_OK);   /* overflow */
}

static void test_serialize_gives_an_empty_path_its_slash(void **state) {
    (void)state;
    static const char *const T[][2] = {
        { "https://react.dev", "https://react.dev/" },     { "https://a.org?q=1/2", "https://a.org/?q=1/2" },
        { "https://a.org#x", "https://a.org/#x" },         { "https://a.org/", "https://a.org/" },
        { "https://a.org/b?c", "https://a.org/b?c" },      { "http://x.i2p", "http://x.i2p/" },
        { "https://a.org:8443", "https://a.org:8443/" },   { "about:preferences", "about:preferences" },
        { "file:///tmp/a.html", "file:///tmp/a.html" },    { "https://", "https://" },
    };
    char out[64];
    for (size_t i = 0; i < sizeof T / sizeof *T; ++i) {
        assert_int_equal(url_serialize(T[i][0], out, sizeof out), URL_OK);
        assert_string_equal(out, T[i][1]);
    }
    char tight[14];                                   /* "https://a.org" fits, its slash does not */
    assert_int_equal(url_serialize("https://a.org", tight, sizeof tight), URL_ERR_OVERFLOW);
    assert_int_equal(url_serialize(NULL, out, sizeof out), URL_ERR_NULL_ARG);
    assert_int_equal(url_serialize("x", out, 0), URL_ERR_NULL_ARG);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_serialize_gives_an_empty_path_its_slash),
        cmocka_unit_test(test_is_https),
        cmocka_unit_test(test_validate_https),
        cmocka_unit_test(test_validate_long_bundle_url),
        cmocka_unit_test(test_has_scheme),
        cmocka_unit_test(test_authority_len),
        cmocka_unit_test(test_remove_dot_segments),
        cmocka_unit_test(test_remove_dot_segments_nulls),
        cmocka_unit_test(test_resolve_absolute),
        cmocka_unit_test(test_resolve_rejects_downgrade_and_schemes),
        cmocka_unit_test(test_resolve_scheme_relative),
        cmocka_unit_test(test_resolve_absolute_path),
        cmocka_unit_test(test_resolve_relative_path),
        cmocka_unit_test(test_resolve_dot_segments),
        cmocka_unit_test(test_resolve_fail_closed_on_bad_base),
        cmocka_unit_test(test_resolve_null_and_overflow),
        cmocka_unit_test(test_omnibox_engine_prefix),
        cmocka_unit_test(test_omnibox_engine_out_of_range_is_default),
        cmocka_unit_test(test_omnibox_engine_table),
        cmocka_unit_test(test_omnibox_navigate_https),
        cmocka_unit_test(test_omnibox_bare_host_gets_https),
        cmocka_unit_test(test_omnibox_http_upgraded_to_https),
        cmocka_unit_test(test_omnibox_search_for_queries),
        cmocka_unit_test(test_omnibox_foreign_scheme_is_searched_not_executed),
        cmocka_unit_test(test_omnibox_nulls_and_empty),
        cmocka_unit_test(test_search_rewrite_ddg_spa),
        cmocka_unit_test(test_search_rewrite_leaves_others_alone),
        cmocka_unit_test(test_search_rewrite_nulls),
        cmocka_unit_test(test_is_file_and_path),
        cmocka_unit_test(test_resolve_file_relative),
        cmocka_unit_test(test_resolve_file_confinement_fail_closed),
        cmocka_unit_test(test_resolve_file_nulls),
        cmocka_unit_test(test_split_full_url),
        cmocka_unit_test(test_split_no_port_no_path),
        cmocka_unit_test(test_split_query_without_fragment),
        cmocka_unit_test(test_split_fragment_without_query),
        cmocka_unit_test(test_split_ipv6_literal_with_port),
        cmocka_unit_test(test_split_location_file),
        cmocka_unit_test(test_split_fail_closed_non_https),
    };
    const struct CMUnitTest extract_tests[] = {
        cmocka_unit_test(test_extract_userinfo_basic),
        cmocka_unit_test(test_extract_userinfo_user_only),
        cmocka_unit_test(test_extract_userinfo_no_userinfo),
        cmocka_unit_test(test_extract_userinfo_non_https_passthrough),
        cmocka_unit_test(test_extract_userinfo_https_subresource_no_auth),
        cmocka_unit_test(test_extract_userinfo_nulls),
        cmocka_unit_test(test_extract_userinfo_at_authority_start),
        cmocka_unit_test(test_extract_userinfo_no_at_sign),
        cmocka_unit_test(test_extract_userinfo_empty_password),
        cmocka_unit_test(test_history_target_same_origin),
        cmocka_unit_test(test_history_target_cross_origin_rejected),
        cmocka_unit_test(test_history_target_file_query_fragment_only),
        cmocka_unit_test(test_history_target_extension),
        cmocka_unit_test(test_history_target_bad_args),
        cmocka_unit_test(test_resolve_extension),
    };
    int r1 = cmocka_run_group_tests(tests, NULL, NULL);
    int r2 = cmocka_run_group_tests(extract_tests, NULL, NULL);
    return r1 || r2;
}
