/* Suite for settings_page (spec/settings_page.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "settings_page.h"

static const char TOK[] = "0123456789abcdef0123456789abcdef";

static void base_state(stp_state *s, idn_config *id) {
    memset(s, 0, sizeof *s);
    idn_defaults(id);
    s->identity = id;
    memcpy(s->token, TOK, sizeof TOK);
    s->js = STP_JS_ALLOWLIST;
    s->remember_history = 1;
    s->zoom_pct = 100;
    s->n_allow = 101; s->n_js = 89; s->n_block = 98;
}

static char *render(const stp_state *s) {
    char *buf = malloc(STP_PAGE_MAX);
    assert_non_null(buf);
    size_t n = stp_render(s, buf, STP_PAGE_MAX);
    assert_true(n > 0 && n < STP_PAGE_MAX);
    assert_int_equal(strlen(buf), n);
    return buf;
}

/* The <input> whose name/value pair is given, as text up to its '>'. */
static const char *find_input(const char *page, const char *name, const char *value) {
    char needle[128];
    if (value != NULL) snprintf(needle, sizeof needle, "name=\"%s\" value=\"%s\"", name, value);
    else snprintf(needle, sizeof needle, "name=\"%s\"", name);
    return strstr(page, needle);
}

static int input_checked(const char *page, const char *name, const char *value) {
    const char *p = find_input(page, name, value);
    assert_non_null(p);
    const char *end = strchr(p, '>');
    assert_non_null(end);
    const char *c = strstr(p, " checked");
    return c != NULL && c < end;
}

static void test_renders_categories_token_and_state(void **state) {
    (void)state;
    stp_state s; idn_config id;
    base_state(&s, &id);
    s.theme = STP_THEME_DARK;
    s.images = 1;
    s.tor = 1;
    s.cat = STP_CAT_PRIVACY;
    char *p = render(&s);
    assert_non_null(strstr(p, "<!doctype html>"));
    assert_non_null(strstr(p, "<title>Settings</title>"));
    for (int c = 0; c < STP_CAT_COUNT; ++c) {
        char sec[64];
        snprintf(sec, sizeof sec, "id=\"%s\"", stp_cat_name((stp_cat)c));
        assert_non_null(strstr(p, sec));
    }
    /* token travels in every form */
    char tokf[96];
    snprintf(tokf, sizeof tokf, "name=\"tok\" value=\"%s\"", TOK);
    const char *t1 = strstr(p, tokf);
    assert_non_null(t1);
    assert_non_null(strstr(t1 + 1, tokf));
    assert_non_null(find_input(p, "f", "general"));
    assert_non_null(find_input(p, "f", "privacy"));
    assert_non_null(find_input(p, "f", "network"));
    assert_non_null(find_input(p, "cat", "privacy"));
    assert_true(input_checked(p, "theme", "dark"));
    assert_false(input_checked(p, "theme", "light"));
    assert_true(input_checked(p, "js", "allowlist"));
    assert_false(input_checked(p, "js", "on"));
    assert_true(input_checked(p, "img", NULL));
    assert_false(input_checked(p, "css", NULL));
    assert_true(input_checked(p, "tor", NULL));
    assert_false(input_checked(p, "i2p", NULL));
    assert_true(input_checked(p, "hist", NULL));
    /* the active category is the one shown; the others are hidden */
    assert_non_null(strstr(p, "<section id=\"privacy\" class=\"cat on\""));
    assert_non_null(strstr(p, "<section id=\"general\" class=\"cat\" hidden"));
    /* list sizes are shown */
    assert_non_null(strstr(p, "101"));
    /* our own script and style, and no network reference at all */
    assert_non_null(strstr(p, "<script>"));
    assert_non_null(strstr(p, "<style>"));
    assert_null(strstr(p, "http://"));
    assert_null(strstr(p, "src=\"http"));
    free(p);
}

static void test_escapes_user_strings(void **state) {
    (void)state;
    stp_state s; idn_config id;
    base_state(&s, &id);
    assert_int_equal(idn_set_user_agent(&id, "Mozilla/5.0 \"><script>alert(1)</script>"), 0);
    char *p = render(&s);
    assert_null(strstr(p, "<script>alert"));
    assert_non_null(strstr(p, "&lt;script&gt;alert(1)&lt;/script&gt;"));
    assert_non_null(strstr(p, "&quot;&gt;"));
    free(p);
}

static void test_render_fails_closed(void **state) {
    (void)state;
    stp_state s; idn_config id;
    base_state(&s, &id);
    char small[256];
    memset(small, 'x', sizeof small);
    assert_int_equal(stp_render(&s, small, sizeof small), 0);
    assert_int_equal(small[0], '\0');
    assert_int_equal(stp_render(NULL, small, sizeof small), 0);
    assert_int_equal(stp_render(&s, NULL, 0), 0);
    s.identity = NULL;               /* defaults */
    s.cat = (stp_cat)77;             /* out of range => general */
    char *p = render(&s);
    assert_non_null(strstr(p, "<section id=\"general\" class=\"cat on\""));
    free(p);
}

static void test_parse_needs_token(void **state) {
    (void)state;
    stp_changes c;
    stp_parse("f=1&theme=dark&js=on&cat=network", TOK, &c);
    assert_false(c.token_ok);
    assert_int_equal(c.set, 0);
    assert_int_equal(c.cat, STP_CAT_NETWORK);
    assert_false(c.identity);
    stp_parse("tok=0123456789abcdef0123456789abcdee&f=1&theme=dark", TOK, &c);
    assert_false(c.token_ok);
    assert_int_equal(c.set, 0);
    stp_parse("tok=0123456789ABCDEF0123456789ABCDEF&f=1&theme=dark", TOK, &c);
    assert_false(c.token_ok);
    stp_parse(NULL, TOK, &c);
    assert_false(c.token_ok);
    assert_int_equal(c.cat, STP_CAT_GENERAL);
    stp_parse("tok=0123456789abcdef0123456789abcdef&f=1", NULL, &c);
    assert_false(c.token_ok);
}

static void test_parse_full_form(void **state) {
    (void)state;
    stp_changes c;
    char q[512];
    snprintf(q, sizeof q, "tok=%s&cat=privacy&f=general&f=privacy&f=network&theme=sepia&img=on&js=on&tor=on&ua=x&lang=", TOK);
    stp_parse(q, TOK, &c);
    assert_true(c.token_ok);
    assert_int_equal(c.cat, STP_CAT_PRIVACY);
    unsigned all = STP_SET_THEME | STP_SET_FORCE | STP_SET_IMAGES | STP_SET_CSS | STP_SET_READER
                 | STP_SET_JS | STP_SET_HISTORY | STP_SET_TOR | STP_SET_I2P;
    assert_int_equal(c.set, all);
    assert_int_equal(c.theme, STP_THEME_SEPIA);
    assert_int_equal(c.js, STP_JS_ON);
    assert_true(c.images);
    assert_true(c.tor);
    assert_false(c.author_css);    /* absent box in a full form = off */
    assert_false(c.remember_history);
    assert_false(c.i2p);
    assert_true(c.identity);
    assert_false(c.clear_history);
}

static void test_parse_rejects_unknown_values(void **state) {
    (void)state;
    stp_changes c;
    char q[512];
    snprintf(q, sizeof q, "tok=%s&f=general&theme=neon&js=maybe", TOK);
    stp_parse(q, TOK, &c);
    assert_true(c.token_ok);
    assert_false(c.set & STP_SET_THEME);
    assert_false(c.set & STP_SET_JS);
    assert_true(c.set & STP_SET_IMAGES);
    assert_false(c.images);
    /* a section's marker implies only ITS boxes off */
    assert_false(c.set & STP_SET_TOR);
    assert_false(c.set & STP_SET_HISTORY);
    snprintf(q, sizeof q, "tok=%s&f=network&i2p=on", TOK);
    stp_parse(q, TOK, &c);
    assert_int_equal(c.set, STP_SET_TOR | STP_SET_I2P);
    assert_true(c.i2p);
    assert_false(c.tor);
    snprintf(q, sizeof q, "tok=%s&f=bogus&img=on", TOK);
    stp_parse(q, TOK, &c);
    assert_int_equal(c.set, STP_SET_IMAGES);
    /* without the full-form marker, boxes are not implied off */
    snprintf(q, sizeof q, "tok=%s&clear=1&cat=privacy", TOK);
    stp_parse(q, TOK, &c);
    assert_true(c.token_ok);
    assert_int_equal(c.set, 0);
    assert_true(c.clear_history);
    assert_false(c.identity);
    /* percent-encoded keys and a hostile cat */
    snprintf(q, sizeof q, "tok=%s&th%%65me=dark&cat=%%3Cx%%3E", TOK);
    stp_parse(q, TOK, &c);
    assert_int_equal(c.theme, STP_THEME_DARK);
    assert_true(c.set & STP_SET_THEME);
    assert_int_equal(c.cat, STP_CAT_GENERAL);
    /* identity reset form */
    snprintf(q, sizeof q, "tok=%s&reset=1", TOK);
    stp_parse(q, TOK, &c);
    assert_true(c.identity);
}

static void test_token_helpers(void **state) {
    (void)state;
    assert_true(stp_token_ok(TOK, TOK));
    assert_false(stp_token_ok(TOK, "0123456789abcdef0123456789abcdeF"));
    assert_false(stp_token_ok("abc", "abc"));
    assert_false(stp_token_ok(NULL, TOK));
    assert_false(stp_token_ok("zz23456789abcdef0123456789abcdef", "zz23456789abcdef0123456789abcdef"));
    unsigned char b[STP_TOKEN_LEN / 2];
    for (size_t i = 0; i < sizeof b; ++i) b[i] = (unsigned char)(i * 17 + 1);
    char t[STP_TOKEN_LEN + 1];
    stp_token_from_bytes(b, t);
    assert_int_equal(strlen(t), STP_TOKEN_LEN);
    assert_true(stp_token_ok(t, t));
    assert_int_equal(strncmp(t, "0112", 4), 0);
    assert_int_equal(stp_cat_from_name("identity", 8), STP_CAT_IDENTITY);
    assert_int_equal(stp_cat_from_name("identityx", 9), STP_CAT_GENERAL);
    assert_int_equal(stp_cat_from_name(NULL, 3), STP_CAT_GENERAL);
    assert_string_equal(stp_cat_name((stp_cat)-3), "general");
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_renders_categories_token_and_state),
        cmocka_unit_test(test_escapes_user_strings),
        cmocka_unit_test(test_render_fails_closed),
        cmocka_unit_test(test_parse_needs_token),
        cmocka_unit_test(test_parse_full_form),
        cmocka_unit_test(test_parse_rejects_unknown_values),
        cmocka_unit_test(test_token_helpers),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
