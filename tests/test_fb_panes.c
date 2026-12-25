#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <limits.h>
#include <string.h>
#include <cmocka.h>

#include "fb_panes.h"

static void test_labels_and_names(void **state) {
    (void)state;
    assert_string_equal(fbp_tab_label(FBP_CONSOLE), "Console");
    assert_string_equal(fbp_tab_label(FBP_HTML), "HTML");
    assert_string_equal(fbp_tab_label(FBP_CSS), "CSS");
    assert_string_equal(fbp_tab_label(FBP_SCRIPT), "Script");
    assert_string_equal(fbp_tab_label(FBP_NET), "Net");
    assert_string_equal(fbp_tab_label(-1), "Console");
    assert_string_equal(fbp_tab_label(99), "Console");
    assert_int_equal(fbp_tab_from_name("html"), FBP_HTML);
    assert_int_equal(fbp_tab_from_name("CsS"), FBP_CSS);
    assert_int_equal(fbp_tab_from_name("NET"), FBP_NET);
    assert_int_equal(fbp_tab_from_name("console"), FBP_CONSOLE);
    assert_int_equal(fbp_tab_from_name("htm"), -1);
    assert_int_equal(fbp_tab_from_name("htmlx"), -1);
    assert_int_equal(fbp_tab_from_name(""), -1);
    assert_int_equal(fbp_tab_from_name(NULL), -1);
}

static void test_source_lines(void **state) {
    (void)state;
    const char *p = "12\thttps://a.example/x.js\n== paused after a step ==\n== source https://a.example/x.js ==\n"
                    "     11  a();\n>    12  b();\n 1234567  c\n== variables ==\n     12  no\n  x = 1";
    size_t at = 0, n = 0;
    assert_int_equal(fbp_src_line(p, 3, &at, &n), 11);
    assert_int_equal(n, strlen("https://a.example/x.js"));
    assert_memory_equal(p + at, "https://a.example/x.js", n);
    assert_int_equal(fbp_src_line(p, 4, &at, &n), 12);
    assert_int_equal(fbp_src_line(p, 5, &at, &n), 1234567);
    for (long l = 0; l < 3; ++l) assert_int_equal(fbp_src_line(p, l, &at, &n), 0);
    for (long l = 6; l < 12; ++l) assert_int_equal(fbp_src_line(p, l, &at, &n), 0);
    const char *c = "== source x ==\n      1  // a|b\n      2  //\n      3| go()\n      4  }\n== variables ==\n      5| no";
    assert_int_equal(fbp_src_code(c, 1), 3);
    assert_int_equal(fbp_src_code(c, 3), 3);
    assert_int_equal(fbp_src_code(c, 4), -1);
    assert_int_equal(fbp_src_code(c, 0), -1);
    assert_int_equal(fbp_src_code(c, 6), -1);
    assert_int_equal(fbp_src_line(c, 3, &at, &n), 3);
    assert_int_equal(fbp_src_line(NULL, 0, &at, &n), 0);
    assert_int_equal(fbp_src_line(p, -1, &at, &n), 0);
    const char *l = "debugger on\n1. https://a/x.js\n12. inline\n999999999. no\n3.no";
    assert_int_equal(fbp_src_pick(l, 0), 0);
    assert_int_equal(fbp_src_pick(l, 1), 1);
    assert_int_equal(fbp_src_pick(l, 2), 12);
    assert_int_equal(fbp_src_pick(l, 3), 0);
    assert_int_equal(fbp_src_pick(l, 4), 0);
    assert_int_equal(fbp_src_pick(l, 9), 0);
}

static void test_wrap_is_cyclic_and_total(void **state) {
    (void)state;
    assert_int_equal(fbp_tab_wrap(FBP_CONSOLE, 1), FBP_HTML);
    assert_int_equal(fbp_tab_wrap(FBP_COUNT - 1, 1), FBP_CONSOLE);
    assert_int_equal(fbp_tab_wrap(FBP_CONSOLE, -1), FBP_COUNT - 1);
    assert_int_equal(fbp_tab_wrap(FBP_CSS, 0), FBP_CSS);
    assert_int_equal(fbp_tab_wrap(77, 1), FBP_HTML);   /* invalid counts as the console */
    assert_int_equal(fbp_tab_wrap(-5, -1), FBP_COUNT - 1);
}

static void test_hit_test_inverts_the_layout(void **state) {
    (void)state;
    const double cw = 8.0, pad = 1.5;
    double edge = 0.0;
    for (int t = 0; t < FBP_COUNT; ++t) {
        double x, w;
        fbp_tab_span(t, cw, pad, &x, &w);
        assert_true(w > 0.0);
        assert_true(x == edge);                 /* contiguous, in order */
        assert_int_equal(fbp_tab_at(x + 0.5, cw, pad), t);
        assert_int_equal(fbp_tab_at(x + w / 2.0, cw, pad), t);
        assert_int_equal(fbp_tab_at(x + w - 0.5, cw, pad), t);
        edge = x + w;
    }
    assert_int_equal(fbp_tab_at(edge + 0.5, cw, pad), -1);
    assert_int_equal(fbp_tab_at(-1.0, cw, pad), -1);
    assert_int_equal(fbp_tab_at(0.0, 0.0, pad), -1);     /* degenerate geometry fails closed */
}

static void test_quote_escapes_and_fails_closed(void **state) {
    (void)state;
    char out[64];
    assert_int_equal(fbp_js_quote("a.b", 3, out, sizeof out), 5);
    assert_string_equal(out, "\"a.b\"");
    size_t n = fbp_js_quote("a\"b\\c\nd", 7, out, sizeof out);
    assert_string_equal(out, "\"a\\\"b\\\\c\\nd\"");
    assert_int_equal(n, strlen(out));
    fbp_js_quote("\x01\x7f", 2, out, sizeof out);
    assert_string_equal(out, "\"\\u0001\\u007f\"");
    /* UTF-8 passes through byte for byte. */
    fbp_js_quote("\xc3\xa9", 2, out, sizeof out);
    assert_string_equal(out, "\"\xc3\xa9\"");
    /* An embedded NUL, a too-small buffer and an oversized argument are refused. */
    assert_int_equal(fbp_js_quote("a\0b", 3, out, sizeof out), 0);
    assert_int_equal(fbp_js_quote("abcdef", 6, out, 6), 0);
    assert_int_equal(fbp_js_quote("", 0, out, 2), 0);          /* needs 3 with the NUL */
    char big[FBP_SELECTOR_MAX + 2];
    memset(big, 'a', sizeof big);
    char huge[2 * FBP_SELECTOR_MAX + 16];
    assert_int_equal(fbp_js_quote(big, FBP_SELECTOR_MAX + 1, huge, sizeof huge), 0);
    assert_true(fbp_js_quote(big, FBP_SELECTOR_MAX, huge, sizeof huge) > 0);
    assert_int_equal(fbp_js_quote(NULL, 3, out, sizeof out), 0);
    assert_int_equal(fbp_js_quote("x", 1, NULL, 8), 0);
}

static void test_expr_per_tab(void **state) {
    (void)state;
    char out[FBP_EXPR_MAX];
    assert_int_equal(fbp_expr(FBP_CONSOLE, "", 0, out, sizeof out), 0);
    for (int t = FBP_HTML; t < FBP_COUNT; ++t) {
        size_t n = fbp_expr(t, "", 0, out, sizeof out);
        assert_true(n > 0);
        assert_int_equal(n, strlen(out));
        assert_true(strncmp(out, "(function(q){", 13) == 0);
        assert_string_equal(out + n - 4, "(\"\")");
        assert_true(fbp_is_pane(t));
    }
    assert_false(fbp_is_pane(FBP_CONSOLE));
    assert_true(strstr(out, "localStorage") != NULL);   /* the last tab built is Storage */
}

/* A line of the CSS panel is a rule, a declaration (its text without the mark) or nothing to edit. */
static void test_css_lines_and_edits(void **state) {
    (void)state;
    static const char P[] = "== matched rules (1) ==\nelement.style  [inline]\n.a  [x.css]\n    color: red\n  ~ margin: 0\n"
                            "  - top: 1px\n== computed ==\n  color: red\n    b: c";
    static const struct { long line; fbp_css_kind kind; const char *text; } T[] = {
        { -1, FBP_CSS_NONE, "" }, { 0, FBP_CSS_NONE, "" }, { 1, FBP_CSS_RULE, "" }, { 2, FBP_CSS_RULE, "" },
        { 3, FBP_CSS_DECL, "color: red" }, { 4, FBP_CSS_DECL, "margin: 0" }, { 5, FBP_CSS_DECL, "top: 1px" },
        { 6, FBP_CSS_NONE, "" }, { 7, FBP_CSS_NONE, "" }, { 8, FBP_CSS_NONE, "" }, { 90, FBP_CSS_NONE, "" },
    };
    for (size_t i = 0; i < sizeof T / sizeof *T; ++i) {
        size_t at = 0, len = 0;
        assert_int_equal(fbp_css_line(P, T[i].line, &at, &len), T[i].kind);
        assert_int_equal(len, strlen(T[i].text));
        assert_memory_equal(P + at, T[i].text, len);
    }
    size_t at, len;
    assert_int_equal(fbp_css_line(NULL, 1, &at, &len), FBP_CSS_NONE);

    static char out[FBP_EDIT_EXPR_MAX], big[FBP_EDIT_MAX + 1];
    assert_true(fbp_css_edit_expr(3, "a:\"b\"", 5, 0, out, sizeof out) > 0);
    assert_string_equal(out, "cssEdit(3,\"a:\\\"b\\\"\",0)");
    assert_true(fbp_css_edit_expr(3, NULL, 0, 1, out, sizeof out) > 0);
    assert_string_equal(out, "cssEdit(3,\"\",1)");
    memset(big, 1, sizeof big);                            /* the longest escape */
    assert_true(fbp_css_edit_expr(LONG_MAX, big, FBP_EDIT_MAX, 0, out, sizeof out) > 0);
    assert_int_equal(fbp_css_edit_expr(3, big, sizeof big, 0, out, sizeof out), 0);
    assert_int_equal(fbp_css_edit_expr(-1, "a", 1, 0, out, sizeof out), 0);
    for (size_t cap = 0; cap < 17; ++cap) assert_int_equal(fbp_css_edit_expr(3, "abc", 3, 0, out, cap), 0);
    assert_int_equal(fbp_css_edit_expr(3, "abc", 3, 0, out, 19), 18);
}

/* The picked element: a handle or a line of the tree goes in as a number, never as text. */
static void test_pick_expressions(void **state) {
    (void)state;
    char out[96];
    assert_true(fbp_pick_expr(FBP_PICK_NODE, 41, 10, -2, out, sizeof out) > 0);
    assert_string_equal(out, "pickNode(41,10,-2)");
    assert_true(fbp_pick_expr(FBP_PICK_PEEK, 41, 10, -2, out, sizeof out) > 0);
    assert_string_equal(out, "pickNode(41,10,-2,1)");
    assert_int_equal(fbp_pick_expr(FBP_PICK_LINE, 0, 10, -2, out, sizeof out), 11);
    assert_string_equal(out, "pickLine(0)");
    assert_true(fbp_pick_expr(FBP_PICK_WHERE, 0, 10, -2, out, sizeof out) > 0);
    assert_string_equal(out, "pickedLine()");
    assert_int_equal(fbp_pick_expr(FBP_PICK_NODE, -1, 10, -2, out, sizeof out), 0);
    assert_int_equal(fbp_pick_expr(FBP_PICK_NODE, 41, 10, -2, out, 8), 0);
    assert_int_equal(fbp_pick_expr((fbp_pick)9, 41, 10, -2, out, sizeof out), 0);
    assert_int_equal(fbp_pick_expr(FBP_PICK_NODE, 41, 10, -2, NULL, 8), 0);
}

static void test_pick_reply_is_checked(void **state) {
    (void)state;
    char label[16];
    long n = -5;
    int b[4];
    assert_int_equal(fbp_pick_reply("12\t5 -6 700 80\t<a#b.c>", &n, b, label, sizeof label), 0);
    assert_int_equal(n, 12);
    assert_true(b[0] == 5 && b[1] == -6 && b[2] == 700 && b[3] == 80);
    assert_string_equal(label, "a#b.c");
    assert_int_equal(fbp_pick_reply("7\t0 0 0 0\t<div.averyveryverylongclass>", &n, b, label, sizeof label), 0);
    assert_true(strlen(label) < sizeof label);
    static const char *const BAD[] = { "", "x", "12", "-1\t0 0 0 0\t<a>", "99999999999999999999\t0 0 0 0\t<a>",
                                       "1 \t0 0 0 0\t<a>", "1\t<a>", "1\t0 0 0\t<a>", "1\t0 0 0 99999999\t<a>", "1\t0 0 0 -\t<a>" };
    for (size_t i = 0; i < sizeof BAD / sizeof *BAD; ++i)
        assert_int_equal(fbp_pick_reply(BAD[i], &n, b, label, sizeof label), -1);
    assert_int_equal(fbp_pick_reply(NULL, &n, b, label, sizeof label), -1);
    assert_int_equal(fbp_pick_reply("3\t0 0 0 0\t<a\xC3\xA9\nb\x01>", &n, b, label, sizeof label), 0);
    assert_string_equal(label, "a\xC3\xA9" "b");        /* controls dropped, UTF-8 kept */
    assert_int_equal(fbp_pick_reply("3\t0 0 0 0\t<ab\xC3\xA9\xC3\xA9>", &n, b, label, 4), 0);
    assert_string_equal(label, "ab");                    /* never half a character */
}

/* The Net panel shows the parent's measured time and, for a single match, both header blocks. */
static void test_net_pane_shows_timing_and_headers(void **state) {
    (void)state;
    char out[FBP_EXPR_MAX];
    assert_true(fbp_expr(FBP_NET, "", 0, out, sizeof out) > 0);
    assert_non_null(strstr(out, "e.ms"));
    assert_non_null(strstr(out, "reqHeaders"));
    assert_non_null(strstr(out, "respHeaders"));
    assert_non_null(strstr(out, "total"));
}

/* Profile and Throws read the engine's sampler/tracer through the REPL command-line API, name
 * their tabs for --dump-pane, and fail soft when the API is absent (an untrusted page has none). */
static void test_profile_and_throws_tabs(void **state) {
    (void)state;
    char out[FBP_EXPR_MAX];
    assert_int_equal(fbp_tab_from_name("profile"), FBP_PROFILE);
    assert_int_equal(fbp_tab_from_name("THROWS"), FBP_THROWS);
    assert_string_equal(fbp_tab_label(FBP_PROFILE), "Profile");
    assert_string_equal(fbp_tab_label(FBP_THROWS), "Throws");
    assert_true(fbp_expr(FBP_PROFILE, "", 0, out, sizeof out) > 0);
    assert_non_null(strstr(out, "profile("));
    assert_non_null(strstr(out, "unavailable"));
    assert_true(fbp_expr(FBP_THROWS, "", 0, out, sizeof out) > 0);
    assert_non_null(strstr(out, "throws("));
}

/* DOM and Storage: the element's properties and the page's stores, read without side effects. */
static void test_dom_and_storage_tabs(void **state) {
    (void)state;
    char out[FBP_EXPR_MAX];
    assert_int_equal(fbp_tab_from_name("dom"), FBP_DOM);
    assert_int_equal(fbp_tab_from_name("Storage"), FBP_STORAGE);
    assert_string_equal(fbp_tab_label(FBP_DOM), "DOM");
    assert_string_equal(fbp_tab_label(FBP_STORAGE), "Storage");
    assert_true(fbp_expr(FBP_DOM, "#a", 2, out, sizeof out) > 0);
    assert_non_null(strstr(out, "querySelector"));
    assert_non_null(strstr(out, "getBoundingClientRect"));
    assert_true(fbp_expr(FBP_STORAGE, "", 0, out, sizeof out) > 0);
    assert_non_null(strstr(out, "document.cookie"));
    assert_non_null(strstr(out, "localStorage"));
    assert_null(strstr(out, "setItem"));                /* reading never writes */
    assert_null(strstr(out, "removeItem"));
}

static void test_expr_selector_cannot_escape_the_literal(void **state) {
    (void)state;
    char out[FBP_EXPR_MAX];
    static const char EVIL[] = "\"});alert(1);(\"";
    size_t n = fbp_expr(FBP_HTML, EVIL, sizeof EVIL - 1, out, sizeof out);
    assert_true(n > 0);
    /* The selector appears only inside the escaped literal at the very end. */
    assert_true(strstr(out, "(\"\\\"});alert(1);(\\\"\")") != NULL);
    const char *q = strstr(out, "\"});alert(1)");
    assert_non_null(q);
    assert_true(q > out && q[-1] == '\\');            /* the quote is escaped, never raw */
    assert_true(strstr(q + 1, "\"});alert(1)") == NULL);
    /* Oversized, NUL-bearing and tiny-buffer requests are refused with no expression. */
    char big[FBP_SELECTOR_MAX + 1];
    memset(big, 'a', sizeof big);
    assert_int_equal(fbp_expr(FBP_CSS, big, sizeof big, out, sizeof out), 0);
    assert_int_equal(fbp_expr(FBP_CSS, "a\0b", 3, out, sizeof out), 0);
    assert_int_equal(fbp_expr(FBP_NET, "", 0, out, 40), 0);
    assert_int_equal(fbp_expr(FBP_NET, "", 0, NULL, sizeof out), 0);
    assert_int_equal(fbp_expr(99, "", 0, out, sizeof out), 0);
    assert_int_equal(fbp_expr(FBP_HTML, NULL, 3, out, sizeof out), 0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_labels_and_names),
        cmocka_unit_test(test_source_lines),
        cmocka_unit_test(test_wrap_is_cyclic_and_total),
        cmocka_unit_test(test_profile_and_throws_tabs),
        cmocka_unit_test(test_dom_and_storage_tabs),
        cmocka_unit_test(test_hit_test_inverts_the_layout),
        cmocka_unit_test(test_quote_escapes_and_fails_closed),
        cmocka_unit_test(test_expr_per_tab),
        cmocka_unit_test(test_css_lines_and_edits),
        cmocka_unit_test(test_pick_expressions),
        cmocka_unit_test(test_pick_reply_is_checked),
        cmocka_unit_test(test_net_pane_shows_timing_and_headers),
        cmocka_unit_test(test_expr_selector_cannot_escape_the_literal),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
