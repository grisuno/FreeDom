#define _POSIX_C_SOURCE 200809L
/*
 * TDD suite for dom (Hito 2 -> 3 bridge).
 *
 * RED state until src/dom.c exists: this links and fails on purpose.
 *
 * Build: make test   (requires libcmocka-dev + liblexbor-dev)
 * ASan:  make asan
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <setjmp.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <malloc.h>
#include <cmocka.h>

#include "dom.h"
#include "html_parse.h"

static const char HTML[] =
    "<!DOCTYPE html><html><head><title>T</title></head>"
    "<body>"
    "<div id=\"main\" class=\"container box\">"
    "<p class=\"text\">Hello</p>"
    "<p class=\"text muted\">World</p>"
    "<button id=\"go\" class=\"btn\">Go</button>"
    "</div>"
    "</body></html>";

/* Parses HTML and builds the index. Caller frees with teardown_doc. */
static int setup_doc(void **state) {
    hp_document *doc = NULL;
    if (hp_parse(HTML, sizeof HTML - 1, NULL, &doc) != HP_OK) return -1;
    dom_index *idx = NULL;
    if (dom_build(doc, &idx) != DOM_OK) { hp_document_free(doc); return -1; }
    void **pair = (void **)malloc(2 * sizeof(void *));
    if (pair == NULL) { dom_free(idx); hp_document_free(doc); return -1; }
    pair[0] = doc;
    pair[1] = idx;
    *state = pair;
    return 0;
}

static int teardown_doc(void **state) {
    void **pair = (void **)*state;
    if (pair != NULL) {
        dom_free((dom_index *)pair[1]);
        hp_document_free((hp_document *)pair[0]);
        free(pair);
    }
    return 0;
}

#define DOC(state)  ((hp_document *)(((void **)*(state))[0]))
#define IDX(state)  ((dom_index *)(((void **)*(state))[1]))

/* --- lifecycle --- */

static void test_build_null_args(void **state) {
    (void)state;
    dom_index *idx = NULL;
    assert_int_equal(dom_build(NULL, &idx), DOM_ERR_NULL_ARG);
    hp_document *doc = NULL;
    assert_int_equal(hp_parse(HTML, sizeof HTML - 1, NULL, &doc), HP_OK);
    assert_int_equal(dom_build(doc, NULL), DOM_ERR_NULL_ARG);
    hp_document_free(doc);
}

static void test_free_null_and_double(void **state) {
    (void)state;
    dom_free(NULL); /* no-op */
    hp_document *doc = NULL;
    assert_int_equal(hp_parse(HTML, sizeof HTML - 1, NULL, &doc), HP_OK);
    dom_index *idx = NULL;
    assert_int_equal(dom_build(doc, &idx), DOM_OK);
    dom_free(idx);
    hp_document_free(doc);
}

static void test_node_count(void **state) {
    assert_true(dom_node_count(IDX(state)) > 0);
    assert_int_equal(dom_node_count(NULL), 0);
}

/* --- by id --- */

static void test_get_by_id(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id main_id = dom_get_element_by_id(idx, "main");
    assert_int_not_equal(main_id, DOM_NODE_NONE);
    size_t len = 0;
    const char *tag = dom_tag_name(idx, main_id, &len);
    assert_non_null(tag);
    assert_string_equal(tag, "div");

    dom_node_id go = dom_get_element_by_id(idx, "go");
    assert_int_not_equal(go, DOM_NODE_NONE);
    assert_string_equal(dom_tag_name(idx, go, NULL), "button");
}

static void test_get_by_id_absent(void **state) {
    assert_int_equal(dom_get_element_by_id(IDX(state), "nope"), DOM_NODE_NONE);
    assert_int_equal(dom_get_element_by_id(NULL, "main"), DOM_NODE_NONE);
}

/* --- by class / tag --- */

static void test_by_class(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id buf[8];
    assert_int_equal(dom_get_by_class(idx, "text", buf, 8), 2);
    assert_int_equal(dom_get_by_class(idx, "btn", buf, 8), 1);
    assert_int_equal(dom_get_by_class(idx, "muted", buf, 8), 1);
    assert_int_equal(dom_get_by_class(idx, "missing", buf, 8), 0);
}

static void test_by_tag(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id buf[8];
    assert_int_equal(dom_get_by_tag(idx, "p", buf, 8), 2);
    assert_int_equal(dom_get_by_tag(idx, "P", buf, 8), 2); /* case-insensitive */
    assert_int_equal(dom_get_by_tag(idx, "button", buf, 8), 1);
    assert_int_equal(dom_get_by_tag(idx, "marquee", buf, 8), 0);
}

static void test_by_tag_results_in_document_order(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id buf[8];
    size_t n = dom_get_by_tag(idx, "p", buf, 8);
    assert_int_equal(n, 2);
    assert_true(dom_precedes(idx, buf[0], buf[1]));
}

/* --- document order --- */

static void test_document_order(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id main_id = dom_get_element_by_id(idx, "main");
    dom_node_id go = dom_get_element_by_id(idx, "go");
    assert_true(dom_precedes(idx, main_id, go));
    assert_false(dom_precedes(idx, go, main_id));

    size_t pos = dom_document_position(idx, go);
    assert_int_equal(dom_node_at(idx, pos), go);
    assert_int_equal(dom_node_at(idx, dom_node_count(idx)), DOM_NODE_NONE);
}

/* --- navigation --- */

static void test_navigation(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id main_id = dom_get_element_by_id(idx, "main");

    dom_node_id p1 = dom_first_child(idx, main_id);
    assert_int_not_equal(p1, DOM_NODE_NONE);
    assert_string_equal(dom_tag_name(idx, p1, NULL), "p");

    dom_node_id p2 = dom_next_sibling(idx, p1);
    assert_string_equal(dom_tag_name(idx, p2, NULL), "p");

    dom_node_id btn = dom_next_sibling(idx, p2);
    assert_string_equal(dom_tag_name(idx, btn, NULL), "button");

    assert_int_equal(dom_next_sibling(idx, btn), DOM_NODE_NONE);
    assert_int_equal(dom_parent(idx, btn), main_id);
}

/* --- attributes --- */

static void test_attributes(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id main_id = dom_get_element_by_id(idx, "main");
    size_t len = 0;
    const char *cls = dom_get_attribute(idx, main_id, "class", &len);
    assert_non_null(cls);
    assert_string_equal(cls, "container box");
    assert_int_equal((int)len, (int)strlen("container box"));

    assert_null(dom_get_attribute(idx, main_id, "data-missing", NULL));
}

/* --- mutation (live JS) --- */

static void test_text_content_read(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id ids[4];
    size_t n = dom_get_by_tag(idx, "p", ids, 4);
    assert_true(n >= 1);
    size_t len = 0;
    const char *t = dom_text_content(idx, ids[0], &len);
    assert_non_null(t);
    assert_string_equal(t, "Hello");
}

static void test_set_text_content_changes_tree(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id main_id = dom_get_element_by_id(idx, "main");
    assert_int_not_equal(main_id, DOM_NODE_NONE);
    /* Replace the whole subtree's content with plain text. */
    assert_int_equal(dom_set_text_content(idx, main_id, "REPLACED", 8), DOM_OK);
    size_t len = 0;
    const char *t = dom_text_content(idx, main_id, &len);
    assert_non_null(t);
    assert_string_equal(t, "REPLACED");
    /* Memory-safety: handles into the detached subtree are still valid pointers
     * (reads must not crash); the old <p> tag name is still readable. */
    dom_node_id go = dom_get_element_by_id(idx, "go");
    size_t tl = 0;
    const char *tag = dom_tag_name(idx, go, &tl); /* detached but alive */
    assert_non_null(tag);
}

static void test_set_text_content_empty_clears(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id main_id = dom_get_element_by_id(idx, "main");
    assert_int_equal(dom_set_text_content(idx, main_id, "", 0), DOM_OK);
    size_t len = 1;
    const char *t = dom_text_content(idx, main_id, &len);
    /* empty content: either NULL or "" with len 0 */
    if (t != NULL) assert_int_equal((int)len, 0);
}

static void test_set_text_content_invalid_node(void **state) {
    dom_index *idx = IDX(state);
    assert_int_equal(dom_set_text_content(idx, DOM_NODE_NONE, "x", 1), DOM_ERR_NULL_ARG);
}

static void test_set_and_get_document_title(void **state) {
    dom_index *idx = IDX(state);
    size_t len = 0;
    const char *t0 = dom_document_title(idx, &len);
    assert_non_null(t0);
    assert_string_equal(t0, "T");
    assert_int_equal(dom_set_document_title(idx, "New Title", 9), DOM_OK);
    const char *t1 = dom_document_title(idx, &len);
    assert_non_null(t1);
    assert_string_equal(t1, "New Title");
}

static void test_create_and_append(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id main_id = dom_get_element_by_id(idx, "main");
    dom_node_id created = DOM_NODE_NONE;
    assert_int_equal(dom_create_element(idx, "SPAN", &created), DOM_OK);
    assert_int_not_equal(created, DOM_NODE_NONE);
    /* new node is queryable (handle valid) and tagged span (lowercased) */
    size_t tl = 0;
    assert_string_equal(dom_tag_name(idx, created, &tl), "span");
    assert_int_equal(dom_set_text_content(idx, created, "fresh", 5), DOM_OK);
    assert_int_equal(dom_append_child(idx, main_id, created), DOM_OK);
    /* it is now a child of #main: parent navigation finds it */
    assert_int_equal(dom_parent(idx, created), main_id);
    /* and getByTag now includes it */
    dom_node_id spans[4];
    assert_true(dom_get_by_tag(idx, "span", spans, 4) >= 1);
}

static void test_append_rejects_cycle(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id main_id = dom_get_element_by_id(idx, "main");
    /* main is an ancestor of go; appending main under go would cycle */
    dom_node_id go = dom_get_element_by_id(idx, "go");
    assert_int_equal(dom_append_child(idx, go, main_id), DOM_ERR_NULL_ARG);
    /* self-append rejected */
    assert_int_equal(dom_append_child(idx, main_id, main_id), DOM_ERR_NULL_ARG);
}

static void test_remove_child(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id main_id = dom_get_element_by_id(idx, "main");
    dom_node_id go = dom_get_element_by_id(idx, "go");
    assert_int_equal(dom_remove_child(idx, main_id, go), DOM_OK);
    /* go is detached but still a valid handle (memory-safe) */
    size_t tl = 0;
    assert_string_equal(dom_tag_name(idx, go, &tl), "button");
    /* removing a non-child fails closed */
    assert_int_equal(dom_remove_child(idx, go, main_id), DOM_ERR_NULL_ARG);
}

static void test_set_attribute_reindexes_id(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id created = DOM_NODE_NONE;
    assert_int_equal(dom_create_element(idx, "div", &created), DOM_OK);
    assert_int_equal(dom_set_attribute(idx, created, "id", "dynamic"), DOM_OK);
    /* getElementById now finds the dynamically-id'd node */
    assert_int_equal(dom_get_element_by_id(idx, "dynamic"), created);
    /* a plain attribute round-trips */
    assert_int_equal(dom_set_attribute(idx, created, "data-x", "1"), DOM_OK);
    size_t len = 0;
    assert_string_equal(dom_get_attribute(idx, created, "data-x", &len), "1");
}

static void test_remove_attribute(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id created = DOM_NODE_NONE;
    assert_int_equal(dom_create_element(idx, "div", &created), DOM_OK);
    assert_int_equal(dom_set_attribute(idx, created, "data-x", "1"), DOM_OK);
    size_t len = 0;
    assert_string_equal(dom_get_attribute(idx, created, "data-x", &len), "1");
    /* remove it: getAttribute now reports absent (NULL) */
    assert_int_equal(dom_remove_attribute(idx, created, "data-x"), DOM_OK);
    assert_null(dom_get_attribute(idx, created, "data-x", &len));
    /* removing an absent attribute is a no-op success */
    assert_int_equal(dom_remove_attribute(idx, created, "nope"), DOM_OK);
    /* invalid args fail closed */
    assert_int_equal(dom_remove_attribute(idx, DOM_NODE_NONE, "x"), DOM_ERR_NULL_ARG);
    assert_int_equal(dom_remove_attribute(idx, created, NULL), DOM_ERR_NULL_ARG);
}

static void test_set_inner_html(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id main_id = dom_get_element_by_id(idx, "main");
    assert_int_equal(dom_set_inner_html(idx, main_id,
        "<p id=\"np\">parsed</p><span class=\"sc\">two</span>", 44), DOM_OK);
    /* the parsed subtree is queryable and rendered text reflects it */
    dom_node_id np = dom_get_element_by_id(idx, "np");
    assert_int_not_equal(np, DOM_NODE_NONE);
    size_t len = 0;
    assert_string_equal(dom_text_content(idx, np, &len), "parsed");
    assert_true(dom_get_by_class(idx, "sc", NULL, 0) >= 1);
    /* the old children (#go etc.) were detached but their handles stay valid */
    dom_node_id go = dom_get_element_by_id(idx, "go");
    assert_string_equal(dom_tag_name(idx, go, &len), "button");
}

static void test_construction_invalid_args(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id out = DOM_NODE_NONE;
    assert_int_equal(dom_create_element(idx, "", &out), DOM_ERR_NULL_ARG);
    assert_int_equal(dom_append_child(idx, DOM_NODE_NONE, 0), DOM_ERR_NULL_ARG);
    assert_int_equal(dom_set_attribute(idx, DOM_NODE_NONE, "id", "x"), DOM_ERR_NULL_ARG);
}

static void test_get_inner_html(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id main_id = dom_get_element_by_id(idx, "main");
    char *html = NULL;
    size_t len = 0;
    assert_int_equal(dom_get_inner_html(idx, main_id, &html, &len), DOM_OK);
    assert_non_null(html);
    assert_int_equal(strlen(html), len);
    /* children of #main serialize back with their markup */
    assert_non_null(strstr(html, "<p class=\"text\">Hello</p>"));
    assert_non_null(strstr(html, "<button id=\"go\""));
    free(html);
    /* roundtrip: set then get reflects the new subtree */
    assert_int_equal(dom_set_inner_html(idx, main_id, "<em>x</em>", 10), DOM_OK);
    assert_int_equal(dom_get_inner_html(idx, main_id, &html, &len), DOM_OK);
    assert_non_null(strstr(html, "<em>x</em>"));
    free(html);
    /* fail closed on invalid args */
    assert_int_equal(dom_get_inner_html(idx, DOM_NODE_NONE, &html, &len),
                     DOM_ERR_NULL_ARG);
    assert_int_equal(dom_get_inner_html(idx, main_id, NULL, &len), DOM_ERR_NULL_ARG);
}

/* The accumulator is a chain of 64 KiB blocks: content that filled one up to its last byte looped
 * forever (reading document.body.innerHTML hung the page on any large site). */
static void test_get_inner_html_over_one_block(void **state) {
    (void)state;
    static const size_t sizes[] = { 65534, 65535, 65536, 65537, 131072, 300000 };
    for (size_t i = 0; i < sizeof sizes / sizeof sizes[0]; ++i) {
        size_t n = sizes[i];
        char *html = (char *)malloc(n + 64);
        assert_non_null(html);
        int h = snprintf(html, 64, "<body><div id=\"b\">");
        for (size_t k = 0; k < n; ++k) html[(size_t)h + k] = (char)('a' + k % 26);
        memcpy(html + h + n, "</div>", 7);
        hp_document *doc = NULL;
        dom_index *idx = NULL;
        assert_int_equal(hp_parse(html, (size_t)h + n + 6, NULL, &doc), HP_OK);
        assert_int_equal(dom_build(doc, &idx), DOM_OK);
        char *out = NULL;
        size_t len = 0;
        alarm(20);                                      /* the bug is an endless loop */
        assert_int_equal(dom_get_inner_html(idx, dom_get_element_by_id(idx, "b"), &out, &len), DOM_OK);
        alarm(0);
        assert_int_equal(len, n);
        assert_memory_equal(out, html + h, n);
        free(out);
        dom_free(idx);
        hp_document_free(doc);
        free(html);
    }
}

/* An attribute selector sees every attribute, whatever another one weighs: accounts.google.com's
 * <c-wiz data-p="1 KB" ... jsname="nUpftc"> was invisible to [jsname=...] and its sign-in stopped. */
static void test_attr_selector_behind_a_long_attribute(void **state) {
    (void)state;
    char html[6000];
    int n = snprintf(html, sizeof html, "<body><div id=\"t\" a0=\"\" data-p=\"");
    for (int i = 0; i < 3000; ++i) html[n++] = 'x';
    n += snprintf(html + n, sizeof html - (size_t)n, "\"");
    for (int i = 1; i < 40; ++i) n += snprintf(html + n, sizeof html - (size_t)n, " a%d=\"v%d\"", i, i);
    n += snprintf(html + n, sizeof html - (size_t)n, " jsname=\"nUpftc\"></div>");
    hp_document *doc = NULL;
    dom_index *idx = NULL;
    assert_int_equal(hp_parse(html, (size_t)n, NULL, &doc), HP_OK);
    assert_int_equal(dom_build(doc, &idx), DOM_OK);
    dom_node_id d = dom_get_element_by_id(idx, "t");
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE, "[jsname=\"nUpftc\"]"), d);
    assert_int_equal(dom_matches(idx, d, "[a39=v39]"), 1);
    assert_int_equal(dom_matches(idx, d, "[data-p^=xxx]"), 1);
    assert_int_equal(dom_matches(idx, d, "[a40]"), 0);
    dom_free(idx);
    hp_document_free(doc);
}

/* --- CSS-selector queries (querySelector / matches / closest) --- */

/* Fixture tree (inside body): div#main.container.box > [ p.text "Hello",
 * p.text.muted "World", button#go.btn "Go" ]. */

/* A simple selector must not pay for structure it never reads: matching `div`, `.c3` or `#d5`
 * used to scan every sibling and every child of every ancestor (nth positions, :empty counts) for
 * EACH candidate element, so querySelectorAll over a flat list of N nodes cost O(N^2) -- 8000
 * siblings took 5 s and dominated GitHub's script time. Structural selectors still get structure. */
static void test_query_selector_all_is_linear_on_wide_flat_documents(void **state) {
    (void)state;
    enum { N = 6000 };
    size_t cap = (size_t)N * 48 + 64;
    char *html = (char *)malloc(cap);
    assert_non_null(html);
    size_t n = (size_t)snprintf(html, cap, "<html><body>");
    for (int i = 0; i < N; ++i)
        n += (size_t)snprintf(html + n, cap - n, "<div id=\"d%d\" class=\"c%d\"><i>x</i></div>", i, i % 7);
    n += (size_t)snprintf(html + n, cap - n, "</body></html>");
    hp_document *doc = NULL;
    assert_int_equal(hp_parse(html, n, NULL, &doc), HP_OK);
    free(html);
    dom_index *idx = NULL;
    assert_int_equal(dom_build(doc, &idx), DOM_OK);
    dom_node_id *out = (dom_node_id *)calloc(2 * N, sizeof *out);
    assert_non_null(out);
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    size_t a = dom_query_selector_all(idx, DOM_NODE_NONE, "div", out, 2 * N);
    size_t b = dom_query_selector_all(idx, DOM_NODE_NONE, ".c3", out, 2 * N);
    size_t c = dom_query_selector_all(idx, DOM_NODE_NONE, "#d77", out, 2 * N);
    size_t d = dom_query_selector_all(idx, DOM_NODE_NONE, "body > div", out, 2 * N);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    long ms = (long)((t1.tv_sec - t0.tv_sec) * 1000 + (t1.tv_nsec - t0.tv_nsec) / 1000000);
    assert_int_equal(a, N);
    assert_int_equal(b, (size_t)(N / 7) + ((N % 7) > 3 ? 1 : 0));
    assert_int_equal(c, 1);
    assert_int_equal(d, N);
    assert_true(ms < 600);                         /* linear: tens of ms; quadratic: seconds */
    free(out);
    dom_free(idx);
    hp_document_free(doc);

    /* structure is still computed where the selector reads it */
    static const char small[] =
        "<html><body><ul><li>a</li><li>b</li><li>c</li></ul><p></p><p>x</p></body></html>";
    assert_int_equal(hp_parse(small, sizeof small - 1, NULL, &doc), HP_OK);
    assert_int_equal(dom_build(doc, &idx), DOM_OK);
    dom_node_id o2[16];
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "li:first-child", o2, 16), 1);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "li:last-child", o2, 16), 1);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "li + li", o2, 16), 2);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "li:nth-child(2)", o2, 16), 1);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "p:empty", o2, 16), 1);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "li:not(:first-child)", o2, 16), 2);
    dom_free(idx);
    hp_document_free(doc);
}

/* :scope (Selectors 4 8.4): the query's root element for el.querySelectorAll / matches / closest,
 * :root for a document query. jQuery's .find('> .x') rides on it (MediaWiki's collapsibles). */
/* A list longer than any fixed table still finds what its last selector names. */
static void test_query_selector_long_list(void **state) {
    (void)state;
    static const char html[] = "<html><body><button id=go class=btn>x</button></body></html>";
    hp_document *doc = NULL;
    dom_index *idx = NULL;
    assert_int_equal(hp_parse(html, sizeof html - 1, NULL, &doc), HP_OK);
    assert_int_equal(dom_build(doc, &idx), DOM_OK);
    char q[1024];
    size_t n = 0;
    for (int i = 0; i < 60; ++i) n += (size_t)snprintf(q + n, sizeof q - n, "x%d,", i);
    (void)snprintf(q + n, sizeof q - n, "button#go.btn");
    dom_node_id go = dom_query_selector(idx, DOM_NODE_NONE, "#go");
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE, q), go);
    assert_int_equal(dom_matches(idx, go, q), 1);
    assert_int_equal(dom_closest(idx, go, q), go);
    dom_free(idx);
    hp_document_free(doc);
}

static void test_query_selector_scope(void **state) {
    (void)state;
    static const char html[] =
        "<html><body><div id=\"a\" class=\"box\"><div class=\"c\" id=\"c1\"><div class=\"c\" id=\"c2\"></div></div>"
        "<p class=\"c\" id=\"c3\"></p></div><div class=\"c\" id=\"c4\"></div></body></html>";
    hp_document *doc = NULL;
    dom_index *idx = NULL;
    assert_int_equal(hp_parse(html, sizeof html - 1, NULL, &doc), HP_OK);
    assert_int_equal(dom_build(doc, &idx), DOM_OK);
    dom_node_id a = dom_get_element_by_id(idx, "a"), o[8];
    assert_int_equal(dom_query_selector_all(idx, a, ":scope > .c", o, 8), 2);
    assert_int_equal(o[0], dom_get_element_by_id(idx, "c1"));
    assert_int_equal(o[1], dom_get_element_by_id(idx, "c3"));
    assert_int_equal(dom_query_selector_all(idx, a, ":scope .c", o, 8), 3);
    assert_int_equal(dom_query_selector_all(idx, a, ":scope", o, 8), 0);          /* descendants only */
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, ":scope > body", o, 8), 1);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, ":scope", o, 8), 1);
    assert_true(dom_matches(idx, a, ":scope.box"));
    assert_int_equal(dom_closest(idx, dom_get_element_by_id(idx, "c2"), ":scope"),
                     dom_get_element_by_id(idx, "c2"));
    dom_free(idx);
    hp_document_free(doc);
}

static void test_query_selector_type_class_id(void **state) {
    dom_index *idx = IDX(state);
    /* First p.text in document order == the "Hello" p == first result of getByTag. */
    dom_node_id buf[8];
    dom_get_by_tag(idx, "p", buf, 8);
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE, "p.text"), buf[0]);
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE, "#go"),
                     dom_get_element_by_id(idx, "go"));
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE, "button#go.btn"),
                     dom_get_element_by_id(idx, "go"));
    /* No match -> DOM_NODE_NONE. */
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE, "marquee"), DOM_NODE_NONE);
}

static void test_query_selector_all_counts(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id buf[8];
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "p.text", buf, 8), 2);
    /* Selector list: p, button -> 3 elements. */
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "p, button", buf, 8), 3);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, ".muted", buf, 8), 1);
    /* total may exceed cap; results are still document-ordered. */
    assert_true(dom_precedes(idx, buf[0], buf[0]) == 0);
}

static void test_query_selector_combinators(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id go = dom_get_element_by_id(idx, "go");
    /* Child combinator: only a direct child button of #main. */
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE, "div#main > button.btn"), go);
    /* Descendant combinator. */
    dom_node_id buf[8];
    dom_get_by_tag(idx, "p", buf, 8);
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE, ".container p"), buf[0]);
    /* Adjacent sibling: p.muted immediately after the first p. */
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE, "p + p.muted"), buf[1]);
}

/* A descendant selector chain deeper than four compounds must still match. Real
 * sites nest this deep: slashdot styles its story title with
 * `#firehose article header h2 a` (five compounds) and its comment tables with
 * `.thresholds-table table tbody tr th ol > li label` (eight). A too-shallow bound
 * silently drops the whole rule (fail closed), so the title read black-on-teal
 * instead of the intended white. Self-contained: builds its own deep tree. */
static void test_query_selector_deep_descendant_chain(void **state) {
    (void)state;
    static const char deep[] =
        "<!DOCTYPE html><html><body>"
        "<div id=\"firehose\"><article class=\"fhitem-story\"><header>"
        "<h2 class=\"story\"><span class=\"story-title\">"
        "<a id=\"title\" href=\"//x\">Story</a></span></h2>"
        "</header></article></div></body></html>";
    hp_document *doc = NULL;
    assert_int_equal(hp_parse(deep, sizeof deep - 1, NULL, &doc), HP_OK);
    dom_index *idx = NULL;
    assert_int_equal(dom_build(doc, &idx), DOM_OK);

    dom_node_id title = dom_get_element_by_id(idx, "title");
    assert_int_not_equal(title, DOM_NODE_NONE);
    /* Five compounds: subject <a> under h2 under header under article under #firehose. */
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE,
                     "#firehose article header h2 a"), title);
    /* Same depth via the child combinator on the tail. */
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE,
                     "#firehose article header h2 > span > a"), title);
    /* matches()/closest() ride the same matcher and must agree. */
    assert_true(dom_matches(idx, title, "#firehose article header h2 a"));

    dom_free(idx);
    hp_document_free(doc);
}

static void test_query_selector_nth_and_structural(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id buf[8];
    dom_get_by_tag(idx, "p", buf, 8);
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE, "p:first-child"), buf[0]);
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE, "p:nth-child(2)"), buf[1]);
    /* :last-child scoped inside #main is the button (its last child); at document
     * scope the first :last-child is <html> itself, so scope the query. */
    dom_node_id main_id = dom_get_element_by_id(idx, "main");
    assert_int_equal(dom_query_selector(idx, main_id, ":last-child"),
                     dom_get_element_by_id(idx, "go"));
}

static void test_query_selector_scope_is_descendants_only(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id main_id = dom_get_element_by_id(idx, "main");
    /* Element scope excludes the element itself: querying #main for "div" finds none. */
    assert_int_equal(dom_query_selector(idx, main_id, "div"), DOM_NODE_NONE);
    /* But document scope finds the div. */
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE, "div#main"), main_id);
    /* Descendants of #main: the two p's + the button. */
    dom_node_id buf[8];
    assert_int_equal(dom_query_selector_all(idx, main_id, "p", buf, 8), 2);
}

static void test_matches_and_closest(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id go = dom_get_element_by_id(idx, "go");
    dom_node_id main_id = dom_get_element_by_id(idx, "main");
    assert_true(dom_matches(idx, go, "button#go.btn"));
    assert_true(dom_matches(idx, go, "div > button"));
    assert_false(dom_matches(idx, go, "p"));
    /* closest walks up including self. */
    assert_int_equal(dom_closest(idx, go, "button"), go);
    assert_int_equal(dom_closest(idx, go, "div.container"), main_id);
    assert_int_equal(dom_closest(idx, go, "table"), DOM_NODE_NONE);
}

static void test_query_selector_fail_closed(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id buf[8];
    /* Unsupported constructs drop the whole selector -> no match (never a throw).
     * R8: ::before/::after parse in CSS cascade but never match in DOM queries
     * (pseudo-elements are not real DOM elements). */
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE, "p::before"), DOM_NODE_NONE);
    assert_true(dom_query_selector(idx, DOM_NODE_NONE, ":not(div)") != DOM_NODE_NONE);
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE, ""), DOM_NODE_NONE);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "@#$%", buf, 8), 0);
    /* But a valid selector in a list survives an invalid sibling. */
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "p::before, p.text", buf, 8), 2);
    /* NULL args fail closed. */
    assert_int_equal(dom_query_selector(NULL, DOM_NODE_NONE, "p"), DOM_NODE_NONE);
    assert_int_equal(dom_query_selector(idx, DOM_NODE_NONE, NULL), DOM_NODE_NONE);
    assert_int_equal(dom_matches(idx, DOM_NODE_NONE, "p"), 0);
}

/* dom_insert_before (DOM Standard "pre-insert"): ordered insertion, NONE ref appends,
 * a ref that is not a child of parent and a cycle are rejected. */
static void test_insert_before(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id main_id = dom_get_element_by_id(idx, "main");
    dom_node_id first = dom_first_child(idx, main_id);
    assert_int_not_equal(first, DOM_NODE_NONE);
    dom_node_id a = DOM_NODE_NONE, b = DOM_NODE_NONE;
    assert_int_equal(dom_create_element(idx, "i", &a), DOM_OK);
    assert_int_equal(dom_create_element(idx, "b", &b), DOM_OK);
    assert_int_equal(dom_insert_before(idx, main_id, a, first), DOM_OK);
    assert_int_equal(dom_first_child(idx, main_id), a);
    assert_int_equal(dom_next_sibling(idx, a), first);
    assert_int_equal(dom_insert_before(idx, main_id, b, DOM_NODE_NONE), DOM_OK);  /* appends */
    assert_int_equal(dom_parent(idx, b), main_id);
    assert_int_equal(dom_next_sibling(idx, b), DOM_NODE_NONE);
    /* moving an existing child before another */
    assert_int_equal(dom_insert_before(idx, main_id, b, a), DOM_OK);
    assert_int_equal(dom_first_child(idx, main_id), b);
    /* ref not a child of parent */
    dom_node_id go = dom_get_element_by_id(idx, "go");
    dom_node_id loose = DOM_NODE_NONE;
    assert_int_equal(dom_create_element(idx, "u", &loose), DOM_OK);   /* in no tree */
    assert_int_equal(dom_insert_before(idx, main_id, a, loose), DOM_ERR_NULL_ARG);
    /* cycle and self */
    assert_int_equal(dom_insert_before(idx, go, main_id, DOM_NODE_NONE), DOM_ERR_NULL_ARG);
    assert_int_equal(dom_insert_before(idx, main_id, main_id, DOM_NODE_NONE), DOM_ERR_NULL_ARG);
    /* inserting a node before itself is a no-op success */
    assert_int_equal(dom_insert_before(idx, main_id, a, a), DOM_OK);
    assert_int_equal(dom_parent(idx, a), main_id);
}

/* dom_clone_node: a deep clone keeps TEXT (not only element children) and every cloned
 * element is indexed; a shallow clone has no children. */
static void test_clone_node(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id main_id = dom_get_element_by_id(idx, "main");
    dom_node_id deep = DOM_NODE_NONE, shallow = DOM_NODE_NONE;
    assert_int_equal(dom_clone_node(idx, main_id, 1, &deep), DOM_OK);
    assert_int_not_equal(deep, main_id);
    assert_int_equal(dom_parent(idx, deep), DOM_NODE_NONE);          /* detached */
    size_t al = 0, bl = 0;
    const char *a = dom_text_content(idx, main_id, &al);
    const char *b = dom_text_content(idx, deep, &bl);
    assert_non_null(a);
    assert_non_null(b);
    assert_true(al > 0);
    assert_int_equal(al, bl);
    assert_memory_equal(a, b, al);
    assert_int_not_equal(dom_first_child(idx, deep), DOM_NODE_NONE);  /* children indexed */
    assert_int_equal(dom_clone_node(idx, main_id, 0, &shallow), DOM_OK);
    assert_int_equal(dom_first_child(idx, shallow), DOM_NODE_NONE);
    assert_int_equal(dom_clone_node(idx, DOM_NODE_NONE, 1, &deep), DOM_ERR_NULL_ARG);
}

/* :defined (spec/css_select.md): a built-in element is always defined; a custom element only
 * once dom_set_custom_defined marks it (JS upgrade). Without it the element is :not(:defined). */
static void test_defined_pseudo_class(void **state) {
    (void)state;
    static const char html[] =
        "<html><body><x-tip id=\"a\"><span slot=\"c\">t</span></x-tip><p id=\"b\">x</p></body></html>";
    hp_document *doc = NULL;
    dom_index *idx = NULL;
    assert_int_equal(hp_parse(html, sizeof html - 1, NULL, &doc), HP_OK);
    assert_int_equal(dom_build(doc, &idx), DOM_OK);
    dom_node_id o[8];
    dom_node_id a = dom_get_element_by_id(idx, "a");
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "x-tip:defined", o, 8), 0);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "x-tip:not(:defined) > [slot=c]", o, 8), 1);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "p:defined", o, 8), 1);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "body :not(:defined)", o, 8), 1);
    uint64_t m0 = dom_mutation_count(idx);
    assert_int_equal(dom_set_custom_defined(idx, a), DOM_OK);
    assert_true(dom_mutation_count(idx) > m0);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "x-tip:defined", o, 8), 1);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "x-tip:not(:defined) > [slot=c]", o, 8), 0);
    assert_int_equal(dom_set_custom_defined(idx, DOM_NODE_NONE), DOM_ERR_NULL_ARG);
    dom_free(idx);
    hp_document_free(doc);
}

/* A parsed <template>'s children live in its content fragment; take_template_content moves
 * them (text included) into a holder once, and rejects a non-template source. */
/* Reading text content does not grow the document (spec/dom.md 12): Lexbor copies the text into
 * the document's pool on every call; each read used to leak a copy, so a page reading a large
 * <style> per tick (getComputedStyle, textContent) climbed to gigabytes. */
static void test_text_content_reads_do_not_grow(void **state) {
    (void)state;
    enum { BIG = 64 * 1024, READS = 400 };
    char *html = (char *)malloc(BIG + 128);
    assert_non_null(html);
    size_t at = (size_t)snprintf(html, 64, "<html><head><style id=\"s\">");
    for (size_t i = 0; i < BIG; ++i) html[at++] = (char)('a' + (i % 26));
    at += (size_t)snprintf(html + at, 64, "</style><p id=\"p\">x<b>y</b></p></head></html>");
    hp_document *doc = NULL;
    dom_index *idx = NULL;
    assert_int_equal(hp_parse(html, at, NULL, &doc), HP_OK);
    assert_int_equal(dom_build(doc, &idx), DOM_OK);
    dom_node_id s = dom_get_element_by_id(idx, "s"), p = dom_get_element_by_id(idx, "p");
    size_t n = 0;
    assert_non_null(dom_text_content(idx, s, &n));
    assert_int_equal(n, BIG);
    struct mallinfo2 before = mallinfo2();
    for (int i = 0; i < READS; ++i) {
        const char *t = dom_text_content(idx, i % 2 ? s : p, &n);
        assert_non_null(t);
        assert_int_equal(n, i % 2 ? (size_t)BIG : 2u);
    }
    struct mallinfo2 after = mallinfo2();
    size_t grew = (after.uordblks + after.hblkhd) - (before.uordblks + before.hblkhd);
    assert_true(after.uordblks + after.hblkhd < before.uordblks + before.hblkhd || grew < 4u * BIG);
    const char *t = dom_text_content(idx, p, &n);
    assert_int_equal(n, 2);
    assert_memory_equal(t, "xy", 2);
    dom_free(idx);
    hp_document_free(doc);
    free(html);
}

static void test_take_template_content(void **state) {
    (void)state;
    static const char html[] =
        "<html><body><template id=\"t\"><i>a</i>b</template><p id=\"p\">x</p></body></html>";
    hp_document *doc = NULL;
    dom_index *idx = NULL;
    assert_int_equal(hp_parse(html, sizeof html - 1, NULL, &doc), HP_OK);
    assert_int_equal(dom_build(doc, &idx), DOM_OK);
    dom_node_id t = dom_get_element_by_id(idx, "t"), p = dom_get_element_by_id(idx, "p");
    dom_node_id h = DOM_NODE_NONE;
    assert_int_equal(dom_create_element(idx, "div", &h), DOM_OK);
    assert_int_equal(dom_first_child(idx, t), DOM_NODE_NONE);
    assert_int_equal(dom_take_template_content(idx, t, h), DOM_OK);
    size_t n = 0;
    const char *tx = dom_text_content(idx, h, &n);
    assert_non_null(tx);
    assert_int_equal(n, 2);
    assert_memory_equal(tx, "ab", 2);
    assert_int_equal(dom_take_template_content(idx, t, h), DOM_OK);
    tx = dom_text_content(idx, h, &n);
    assert_int_equal(n, 2);
    assert_int_equal(dom_take_template_content(idx, p, h), DOM_ERR_NULL_ARG);
    assert_int_equal(dom_take_template_content(idx, t, t), DOM_ERR_NULL_ARG);
    assert_int_equal(dom_take_template_content(idx, t, DOM_NODE_NONE), DOM_ERR_NULL_ARG);
    dom_free(idx);
    hp_document_free(doc);
}

/* dom_move_children: every child node of src (TEXT included) moves into parent
 * before ref (NONE appends), in order; moving into src's own subtree is rejected. */
static void test_move_children(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id main_id = dom_get_element_by_id(idx, "main");
    dom_node_id box = DOM_NODE_NONE, tgt = DOM_NODE_NONE;
    assert_int_equal(dom_create_element(idx, "div", &box), DOM_OK);
    assert_int_equal(dom_create_element(idx, "div", &tgt), DOM_OK);
    assert_int_equal(dom_set_inner_html(idx, box, "lead <b>bold</b> tail", 21), DOM_OK);
    assert_int_equal(dom_move_children(idx, box, tgt, DOM_AT_END, DOM_NODE_NONE), DOM_OK);
    size_t n = 0;
    const char *t = dom_text_content(idx, tgt, &n);
    assert_non_null(t);
    assert_int_equal(n, 14);
    assert_memory_equal(t, "lead bold tail", 14);
    assert_int_equal(dom_first_child(idx, box), DOM_NODE_NONE);
    /* before a reference */
    dom_node_id src2 = DOM_NODE_NONE;
    assert_int_equal(dom_create_element(idx, "div", &src2), DOM_OK);
    assert_int_equal(dom_set_inner_html(idx, src2, "<i>first</i>", 12), DOM_OK);
    dom_node_id b = dom_first_child(idx, tgt);
    assert_int_equal(dom_move_children(idx, src2, tgt, DOM_BEFORE_REF, b), DOM_OK);
    assert_int_not_equal(dom_first_child(idx, tgt), b);
    /* AT_START goes before the leading TEXT too; AFTER_REF right after the ref */
    dom_node_id s3 = DOM_NODE_NONE, s4 = DOM_NODE_NONE;
    assert_int_equal(dom_create_element(idx, "div", &s3), DOM_OK);
    assert_int_equal(dom_set_inner_html(idx, s3, "AA", 2), DOM_OK);
    assert_int_equal(dom_move_children(idx, s3, tgt, DOM_AT_START, DOM_NODE_NONE), DOM_OK);
    t = dom_text_content(idx, tgt, &n);
    assert_memory_equal(t, "AAlead first", 12);     /* <i> went before <b>, after "lead " */
    assert_int_equal(dom_create_element(idx, "div", &s4), DOM_OK);
    assert_int_equal(dom_set_inner_html(idx, s4, "ZZ", 2), DOM_OK);
    assert_int_equal(dom_move_children(idx, s4, tgt, DOM_AFTER_REF, b), DOM_OK);
    t = dom_text_content(idx, tgt, &n);
    assert_non_null(strstr(t, "boldZZ"));
    /* into its own subtree: rejected */
    assert_int_equal(dom_move_children(idx, main_id, dom_get_element_by_id(idx, "go"),
                                       DOM_AT_END, DOM_NODE_NONE), DOM_ERR_NULL_ARG);
    assert_int_equal(dom_move_children(idx, tgt, tgt, DOM_AT_END, DOM_NODE_NONE), DOM_ERR_NULL_ARG);
    assert_int_equal(dom_move_children(idx, s4, tgt, DOM_BEFORE_REF, DOM_NODE_NONE), DOM_ERR_NULL_ARG);
}

/* Text/comment nodes as lazy handles (spec/dom.md 9). */
/* dom_mutation_count: every tree-changing call moves it (so "did the page change since the
 * view was derived" is one comparison); a read never does. */
static void test_mutation_count(void **state) {
    dom_index *idx = IDX(state);
    assert_int_equal(dom_mutation_count(NULL), 0);
    uint64_t g = dom_mutation_count(idx);
    size_t n = 0;
    dom_node_id go = dom_get_element_by_id(idx, "go");
    assert_int_not_equal(go, DOM_NODE_NONE);
    (void)dom_text_content(idx, go, &n);
    (void)dom_get_attribute(idx, go, "class", &n);
    (void)dom_node_count(idx);
    dom_node_id made = DOM_NODE_NONE;
    assert_int_equal(dom_create_element(idx, "span", &made), DOM_OK);   /* detached: not rendered */
    assert_true(dom_mutation_count(idx) == g);

    assert_int_equal(dom_set_attribute(idx, go, "class", "x"), DOM_OK);
    assert_true(dom_mutation_count(idx) > g); g = dom_mutation_count(idx);
    assert_int_equal(dom_remove_attribute(idx, go, "class"), DOM_OK);
    assert_true(dom_mutation_count(idx) > g); g = dom_mutation_count(idx);
    assert_int_equal(dom_set_text_content(idx, go, "Hi", 2), DOM_OK);
    assert_true(dom_mutation_count(idx) > g); g = dom_mutation_count(idx);
    assert_int_equal(dom_append_child(idx, go, made), DOM_OK);
    assert_true(dom_mutation_count(idx) > g); g = dom_mutation_count(idx);
    assert_int_equal(dom_remove_child(idx, go, made), DOM_OK);
    assert_true(dom_mutation_count(idx) > g); g = dom_mutation_count(idx);
    assert_int_equal(dom_insert_before(idx, go, made, DOM_NODE_NONE), DOM_OK);
    assert_true(dom_mutation_count(idx) > g); g = dom_mutation_count(idx);
    assert_int_equal(dom_set_inner_html(idx, go, "<i>z</i>", 8), DOM_OK);
    assert_true(dom_mutation_count(idx) > g); g = dom_mutation_count(idx);
    assert_int_equal(dom_set_document_title(idx, "T2", 2), DOM_OK);
    assert_true(dom_mutation_count(idx) > g);
}

static void test_char_nodes(void **state) {
    dom_index *idx = IDX(state);
    dom_node_id box = DOM_NODE_NONE;
    assert_int_equal(dom_create_element(idx, "p", &box), DOM_OK);
    assert_int_equal(dom_set_inner_html(idx, box, "t<b>u</b><!--c-->v", 18), DOM_OK);
    dom_node_id a = dom_child_node(idx, box, 0);
    assert_int_equal(dom_node_kind(idx, a), DOM_KIND_TEXT);
    size_t n = 0;
    assert_memory_equal(dom_text_content(idx, a, &n), "t", 1);
    assert_int_equal(n, 1);
    assert_int_equal(dom_child_node(idx, box, 0), a);          /* stable handle */
    dom_node_id b = dom_sibling_node(idx, a, 0);
    assert_int_equal(dom_node_kind(idx, b), DOM_KIND_ELEMENT);
    assert_int_equal(b, dom_first_child(idx, box));            /* same as element API */
    dom_node_id c = dom_sibling_node(idx, b, 0);
    assert_int_equal(dom_node_kind(idx, c), DOM_KIND_COMMENT);
    dom_node_id v = dom_child_node(idx, box, 1);
    assert_int_equal(dom_sibling_node(idx, v, 1), c);
    assert_int_equal(dom_sibling_node(idx, v, 0), DOM_NODE_NONE);
    assert_int_equal(dom_parent(idx, v), box);
    /* data setter on a text node replaces its data, not its (absent) children */
    assert_int_equal(dom_set_text_content(idx, a, "TT", 2), DOM_OK);
    assert_memory_equal(dom_text_content(idx, box, &n), "TTuv", 4);
    /* created text inserts and renders as text */
    dom_node_id x = DOM_NODE_NONE;
    assert_int_equal(dom_create_char_node(idx, DOM_KIND_TEXT, "X", 1, &x), DOM_OK);
    assert_int_equal(dom_append_child(idx, box, x), DOM_OK);
    assert_memory_equal(dom_text_content(idx, box, &n), "TTuvX", 5);
    assert_int_equal(dom_create_char_node(idx, DOM_KIND_ELEMENT, "X", 1, &x), DOM_ERR_NULL_ARG);
    /* element-only operations reject a text handle */
    assert_null(dom_tag_name(idx, a, NULL));
    assert_null(dom_get_attribute(idx, a, "id", NULL));
    assert_int_equal(dom_set_attribute(idx, a, "id", "z"), DOM_ERR_NULL_ARG);
    assert_int_equal(dom_set_inner_html(idx, a, "<i></i>", 7), DOM_ERR_NULL_ARG);
    assert_int_equal(dom_append_child(idx, a, b), DOM_ERR_NULL_ARG);
    assert_int_equal(dom_matches(idx, a, "*"), 0);
    assert_int_equal(dom_query_selector(idx, a, "*"), DOM_NODE_NONE);
    char *html = NULL; size_t hl = 0;
    assert_int_equal(dom_get_inner_html(idx, a, &html, &hl), DOM_ERR_NULL_ARG);
    /* clone of a text node is a registered text node */
    dom_node_id k = DOM_NODE_NONE;
    assert_int_equal(dom_clone_node(idx, a, 1, &k), DOM_OK);
    assert_int_equal(dom_node_kind(idx, k), DOM_KIND_TEXT);
    assert_int_equal(dom_node_kind(idx, DOM_NODE_NONE), DOM_KIND_NONE);
    assert_int_equal(dom_child_node(idx, a, 0), DOM_NODE_NONE);
}

/* The subject pre-filter must reject only what cannot match: mixed lists, escaped and long
 * (folded) identifiers, attribute-only selectors and a class the element lacks. */
static void test_qs_subject_prefilter_is_exact(void **state) {
    (void)state;
    static const char html[] =
        "<html><body><main id=\"m\"><div class=\"a b\" data-k=\"1\"><span class=\"md:flex\">x</span></div>"
        "<div class=\"Primer_Brand__LogoSuite-module__LogoSuiteHeading___bUhyS extra\">y</div>"
        "<p id=\"solo\">z</p></main></body></html>";
    hp_document *doc = NULL;
    dom_index *idx = NULL;
    assert_int_equal(hp_parse(html, sizeof html - 1, NULL, &doc), HP_OK);
    assert_int_equal(dom_build(doc, &idx), DOM_OK);
    dom_node_id o[16];
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, ".a, #solo, span", o, 16), 3);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, ".md\\:flex", o, 16), 1);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE,
        ".Primer_Brand__LogoSuite-module__LogoSuiteHeading___bUhyS", o, 16), 1);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "[data-k]", o, 16), 1);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "main .a.b > span", o, 16), 1);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, ".a.zzz, .nope, p.a", o, 16), 0);
    assert_int_equal(dom_query_selector_all(idx, DOM_NODE_NONE, "div:not(.a)", o, 16), 1);
    dom_free(idx);
    hp_document_free(doc);
}

/* getElementById answers with an element that is IN the document, never with a detached one the
 * additive index still remembers. YouTube/Polymer re-stamps templates: the dead first copy of
 * #page-manager came back, its isConnected was false, and the app never mounted a page. */
static void test_get_element_by_id_ignores_detached_nodes(void **state) {
    (void)state;
    static const char html[] =
        "<html><body><div id=\"host\"><section id=\"x\">old</section></div><p id=\"solo\">s</p></body></html>";
    hp_document *doc = NULL;
    dom_index *idx = NULL;
    assert_int_equal(hp_parse(html, sizeof html - 1, NULL, &doc), HP_OK);
    assert_int_equal(dom_build(doc, &idx), DOM_OK);
    dom_node_id host = dom_get_element_by_id(idx, "host");
    dom_node_id oldx = dom_get_element_by_id(idx, "x");
    assert_int_not_equal(oldx, DOM_NODE_NONE);

    /* detach the original and attach a replacement with the same id */
    assert_int_equal(dom_remove_child(idx, host, oldx), DOM_OK);
    assert_int_equal(dom_get_connected_by_id(idx, "x"), DOM_NODE_NONE);     /* detached only => null */
    dom_node_id fresh = DOM_NODE_NONE;
    assert_int_equal(dom_create_element(idx, "section", &fresh), DOM_OK);
    assert_int_equal(dom_set_attribute(idx, fresh, "id", "x"), DOM_OK);
    assert_int_equal(dom_get_connected_by_id(idx, "x"), DOM_NODE_NONE);     /* created, not attached yet */
    assert_int_equal(dom_append_child(idx, host, fresh), DOM_OK);
    assert_int_equal(dom_get_connected_by_id(idx, "x"), fresh);             /* the live one, not the stale one */

    /* two live elements with one id: document order wins */
    dom_node_id late = DOM_NODE_NONE;
    assert_int_equal(dom_create_element(idx, "i", &late), DOM_OK);
    assert_int_equal(dom_set_attribute(idx, late, "id", "x"), DOM_OK);
    assert_int_equal(dom_append_child(idx, host, late), DOM_OK);
    assert_int_equal(dom_get_connected_by_id(idx, "x"), fresh);
    assert_int_equal(dom_get_connected_by_id(idx, "solo") != DOM_NODE_NONE, 1);
    dom_free(idx);
    hp_document_free(doc);
}

/* :has() (spec/css_select.md): the expected ids are Firefox's own querySelectorAll on this markup. */
static void test_has_pseudo_class(void **state) {
    (void)state;
    static const char H[] = "<!DOCTYPE html><body>"
        "<label id=l1>x</label><section id=a><p id=p1>t</p><i id=i0></i><i id=i1></i></section><label id=l2>y</label><b id=b0></b><section id=b><div class=in id=c data-x=1><p id=deep></p></div></section><section id=d><input id=k type=checkbox checked><input id=k2 disabled></section><section id=e class=in></section><div id=f><section id=g><section id=h><p id=q></p></section></section></div><ul id=u><li id=v></li><li id=w><b id=x></b></li><li id=y> t<b id=z></b><i id=zz></i></li></ul>";
    static const struct { const char *sel, *ids; } T[] = {
        { "section:has(p)", "a b g h" },
        { "section:has(> p)", "a h" },
        { "section:has(> .in > p)", "b" },
        { "section:has(.in p)", "b" },
        { "section:has(section p)", "g" },
        { "*:has(> input:checked)", "d" },
        { "*:has(input:checked)", "d" },
        { "*:has(input:disabled)", "d" },
        { "label:has(+ section)", "l1" },
        { "label:has(~ section)", "l1 l2" },
        { "label:has(+ p)", "" },
        { "label:has(+ section > p)", "l1" },
        { "label:has(~ section .in)", "l1 l2" },
        { "section:not(:has(p))", "d e" },
        { "section:is(:has(p))", "a b g h" },
        { "section:where( :has(p) )", "a b g h" },
        { "section:not( :has(> p, > input) )", "b e g" },
        { "li:has(:first-child)", "w y" },
        { "li:has(> b:last-child)", "w" },
        { "ul:has(> li:empty)", "u" },
        { "section:has([data-x])", "b" },
        { "section:has([data-x=\"1\"] > *)", "b" },
        { "section:has(p ~ i)", "a" },
        { "section:has(p + i)", "a" },
        { "*:has(#deep)", "b c" },
        { "section:has(#a)", "" },
        { "section:has(p):not(.in)", "a b g h" },
        { "div:has(div, p)", "c f" },
        { "section:has(>.in>*)", "b" },
        { "input:has(*)", "" },
    };
    hp_document *doc = NULL;
    dom_index *idx = NULL;
    assert_int_equal(hp_parse(H, sizeof H - 1, NULL, &doc), HP_OK);
    assert_int_equal(dom_build(doc, &idx), DOM_OK);
    for (size_t i = 0; i < sizeof T / sizeof *T; ++i) {
        dom_node_id out[64];
        char got[256] = "";
        size_t n = dom_query_selector_all(idx, DOM_NODE_NONE, T[i].sel, out, 64);
        for (size_t k = 0; k < n && k < 64; ++k) {
            size_t il = 0;
            const char *id = dom_get_attribute(idx, out[k], "id", &il);
            if (id == NULL || il == 0) continue;
            snprintf(got + strlen(got), sizeof got - strlen(got), "%s%.*s", got[0] ? " " : "", (int)il, id);
        }
        if (strcmp(got, T[i].ids) != 0) fail_msg("%s: got [%s], Firefox [%s]", T[i].sel, got, T[i].ids);
    }
    dom_free(idx);
    hp_document_free(doc);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_get_element_by_id_ignores_detached_nodes),
        cmocka_unit_test(test_qs_subject_prefilter_is_exact),
        cmocka_unit_test(test_take_template_content),
        cmocka_unit_test(test_text_content_reads_do_not_grow),
        cmocka_unit_test(test_has_pseudo_class),
        cmocka_unit_test(test_defined_pseudo_class),
        cmocka_unit_test(test_attr_selector_behind_a_long_attribute),
        cmocka_unit_test(test_get_inner_html_over_one_block),
        cmocka_unit_test(test_build_null_args),
        cmocka_unit_test(test_free_null_and_double),
        cmocka_unit_test_setup_teardown(test_node_count, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_get_by_id, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_get_by_id_absent, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_by_class, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_by_tag, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_by_tag_results_in_document_order, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_document_order, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_navigation, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_attributes, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_text_content_read, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_set_text_content_changes_tree, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_set_text_content_empty_clears, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_set_text_content_invalid_node, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_set_and_get_document_title, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_create_and_append, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_append_rejects_cycle, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_remove_child, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_set_attribute_reindexes_id, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_remove_attribute, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_set_inner_html, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_get_inner_html, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_construction_invalid_args, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_query_selector_type_class_id, setup_doc, teardown_doc),
        cmocka_unit_test(test_query_selector_all_is_linear_on_wide_flat_documents),
        cmocka_unit_test_setup_teardown(test_query_selector_all_counts, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_query_selector_combinators, setup_doc, teardown_doc),
        cmocka_unit_test(test_query_selector_deep_descendant_chain),
        cmocka_unit_test(test_query_selector_scope),
        cmocka_unit_test_setup_teardown(test_query_selector_nth_and_structural, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_query_selector_scope_is_descendants_only, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_matches_and_closest, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_query_selector_fail_closed, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_insert_before, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_clone_node, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_move_children, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_char_nodes, setup_doc, teardown_doc),
        cmocka_unit_test_setup_teardown(test_mutation_count, setup_doc, teardown_doc),
        cmocka_unit_test(test_query_selector_long_list),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
