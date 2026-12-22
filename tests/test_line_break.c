/* test_line_break.c - soft wrap opportunities against what Firefox does (spec/line_break.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "line_break.h"

static size_t put_utf8(char *o, unsigned c) {
    if (c < 0x80) { o[0] = (char)c; return 1; }
    if (c < 0x800) { o[0] = (char)(0xC0 | c >> 6); o[1] = (char)(0x80 | (c & 63)); return 2; }
    if (c < 0x10000) {
        o[0] = (char)(0xE0 | c >> 12); o[1] = (char)(0x80 | (c >> 6 & 63)); o[2] = (char)(0x80 | (c & 63));
        return 3;
    }
    o[0] = (char)(0xF0 | c >> 18); o[1] = (char)(0x80 | (c >> 12 & 63));
    o[2] = (char)(0x80 | (c >> 6 & 63)); o[3] = (char)(0x80 | (c & 63));
    return 4;
}

/* The breaks of s written into it as '^'. */
static void mark(const char *s, size_t n, int keep_all, char *out) {
    lbk_iter it;
    size_t p, from = 0, o = 0;
    lbk_init(&it, s, n, keep_all);
    do {
        p = lbk_next(&it);
        memcpy(out + o, s + from, p - from);
        o += p - from;
        if (p < n) out[o++] = '^';
        from = p;
    } while (p < n);
    out[o] = '\0';
}

/* tests/data/line_breaks.txt is Firefox's own answer (make line-breaks). */
static void test_agrees_with_firefox(void **st) {
    (void)st;
    FILE *f = fopen("tests/data/line_breaks.txt", "r");
    assert_non_null(f);
    char line[4096], got[2048];
    size_t total = 0, bad = 0;
    while (fgets(line, sizeof line, f) != NULL) {
        char text[1024], want[2048];
        size_t n = 0, w = 0;
        for (char *t = strtok(line, " \n"); t != NULL && n < sizeof text - 4; t = strtok(NULL, " \n")) {
            if (t[0] == '|') { want[w++] = '^'; continue; }
            size_t k = put_utf8(text + n, (unsigned)strtoul(t, NULL, 16));
            memcpy(want + w, text + n, k);
            w += k; n += k;
        }
        want[w] = '\0';
        mark(text, n, 0, got);
        ++total;
        if (strcmp(got, want) != 0) {
            if (++bad <= 60) print_message("firefox %s  freedom %s\n", want, got);
        }
    }
    fclose(f);
    if (bad > 0) print_message("%zu of %zu differ\n", bad, total);
    assert_true(total > 1000);
    assert_int_equal(bad, 0);
}

static void check(const char *s, int keep_all, const char *want) {
    char got[512];
    mark(s, strlen(s), keep_all, got);
    assert_string_equal(got, want);
}

static void test_words(void **st) {
    (void)st;
    check("", 0, "");
    check("state-of-the-art", 0, "state-^of-^the-^art");
    check("日本語", 0, "日^本^語");
    check("日本語", 1, "日本語");
    check("日本。語", 1, "日本。^語");
}

static void test_between_runs(void **st) {
    (void)st;
    assert_int_equal(lbk_between("維", 3, "基", 3, 0), 1);
    assert_int_equal(lbk_between("維", 3, "。", 3, 0), 0);
    assert_int_equal(lbk_between("Submissions", 11, ":", 1, 0), 0);
    assert_int_equal(lbk_between("long-", 5, "word", 4, 0), 1);
    assert_int_equal(lbk_between("", 0, "word", 4, 0), 0);
    assert_int_equal(lbk_between("維", 3, "基", 3, 1), 0);
}

static void test_last_and_soft_hyphen(void **st) {
    (void)st;
    assert_int_equal(lbk_last("a-b-c", 5, 0), 4);
    assert_int_equal(lbk_last("abc", 3, 0), 0);
    assert_int_equal(lbk_soft_hyphen("a\xC2\xAD" "b", 3), 1);
    assert_int_equal(lbk_soft_hyphen("a-b", 2), 0);
}

static void test_malformed_utf8_ends(void **st) {
    (void)st;
    const char bad[] = "\xE4\xB8\xFF\x80-\xF0\x9F" "a\xC2";
    lbk_iter it;
    lbk_init(&it, bad, sizeof bad - 1, 0);
    size_t p = 0, prev = 0, steps = 0;
    while ((p = lbk_next(&it)) < sizeof bad - 1) {
        assert_true(p > prev);
        prev = p;
        assert_true(++steps < sizeof bad);
    }
    lbk_init(&it, NULL, 10, 0);
    assert_int_equal(lbk_next(&it), 0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_agrees_with_firefox),
        cmocka_unit_test(test_words),
        cmocka_unit_test(test_between_runs),
        cmocka_unit_test(test_last_and_soft_hyphen),
        cmocka_unit_test(test_malformed_utf8_ends),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
