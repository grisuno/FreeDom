/* Suite for text_select (spec/text_select.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <stdlib.h>
#include <string.h>

#include "text_select.h"

#define T(s) s, sizeof(s) - 1

static void says(const txs_block *b, size_t n, txs_pos s, txs_pos e, const char *want) {
    char out[256];
    size_t k = txs_text(b, n, s, e, out, sizeof out);
    assert_true(k < sizeof out);
    out[k] = '\0';
    assert_string_equal(out, want);
    assert_int_equal(txs_text(b, n, s, e, NULL, 0), k);
}

static void all_says(const txs_block *b, size_t n, const char *want) {
    txs_pos s, e;
    assert_int_equal(txs_all(b, n, &s, &e), 1);
    says(b, n, s, e, want);
}

static void test_plain_text(void **state) {
    (void)state;
    txs_block line[] = { { T("Hello "), 1, 1, 0, 0 }, { T("big"), 2, 0, 0, 0 }, { T("  world "), 1, 0, 0, 0 } };
    all_says(line, 3, "Hello big world");
    txs_block two[] = { { T("One two"), 1, 1, 0, 0 }, { T(" "), 1, 0, 0, 0 }, { T("Three four"), 2, 1, 0, 0 } };
    all_says(two, 3, "One two\nThree four");
    says(two, 3, (txs_pos){ 0, 4 }, (txs_pos){ 2, 5 }, "two\nThree");
    txs_block skip[] = { { T("a "), 1, 1, 0, 0 }, { T("Copy"), 2, 0, 0, 1 }, { T(" b"), 1, 0, 0, 0 } };
    all_says(skip, 3, "a b");
    txs_block pre[] = { { T("if (x)"), 1, 1, 1, 0 }, { T("    y  = 1;"), 1, 1, 1, 0 }, { T(""), 1, 1, 1, 0 }, { T("z"), 1, 1, 1, 0 } };
    all_says(pre, 4, "if (x)\n    y  = 1;\n\nz");
}

static void test_cut_characters_and_bad_ends(void **state) {
    (void)state;
    txs_block b[] = { { T("a\xc3\xb1o"), 1, 1, 0, 0 } };
    says(b, 1, (txs_pos){ 0, 0 }, (txs_pos){ 0, 2 }, "a");
    says(b, 1, (txs_pos){ 0, 2 }, (txs_pos){ 0, 4 }, "\xc3\xb1o");
    says(b, 1, (txs_pos){ 0, 0 }, (txs_pos){ 9, 99 }, "a\xc3\xb1o");
    says(b, 1, (txs_pos){ 5, 0 }, (txs_pos){ 9, 99 }, "");
    says(b, 1, (txs_pos){ 0, 3 }, (txs_pos){ 0, 1 }, "");
    assert_int_equal(txs_text(NULL, 3, (txs_pos){ 0, 0 }, (txs_pos){ 1, 0 }, NULL, 0), 0);
}

static void word_at(const txs_block *b, size_t n, size_t blk, size_t off, const char *want) {
    txs_pos s, e;
    assert_int_equal(txs_word(b, n, (txs_pos){ blk, off }, &s, &e), 1);
    says(b, n, s, e, want);
}

static void test_word_and_paragraph(void **state) {
    (void)state;
    txs_block b[] = { { T("foo-bar, a\xc3\xb1o"), 1, 1, 0, 0 }, { T("Hel"), 2, 1, 0, 0 }, { T("lo it's"), 3, 0, 0, 0 },
                      { T("end"), 4, 1, 0, 0 } };
    word_at(b, 4, 0, 5, "bar");
    word_at(b, 4, 0, 1, "foo");
    word_at(b, 4, 0, 3, "-");
    word_at(b, 4, 0, 9, "a\xc3\xb1o");
    word_at(b, 4, 0, 13, "a\xc3\xb1o");       /* past the last character: the word before it */
    word_at(b, 4, 1, 1, "Hello");
    word_at(b, 4, 2, 0, "Hello");
    word_at(b, 4, 2, 5, "it's");
    word_at(b, 4, 3, 0, "end");
    txs_pos s, e;
    assert_int_equal(txs_para(b, 4, (txs_pos){ 2, 1 }, &s, &e), 1);
    says(b, 4, s, e, "Hello it's");
    assert_int_equal(txs_word(b, 4, (txs_pos){ 7, 0 }, &s, &e), 0);
}

static void test_order(void **state) {
    (void)state;
    txs_sel sel = { { 3, 1 }, { 1, 2 } };
    txs_pos s, e;
    assert_int_equal(txs_order(&sel, &s, &e), 1);
    assert_int_equal(s.block, 1);
    assert_int_equal(e.block, 3);
    sel.focus = sel.anchor;
    assert_int_equal(txs_order(&sel, &s, &e), 0);
}

static void test_nearest(void **state) {
    (void)state;
    txs_piece p[] = {
        { 10, 100, 50, 20, 0, 400, 0, 0, 0, 5 },      /* a short last line of the paragraph */
        { 10, 140, 390, 20, 0, 400, 0, 1, 0, 5 },     /* the next one */
        { 420, 110, 60, 60, 420, 500, 0, 2, 0, 5 },   /* a side column beside both */
        { 200, 300, 60, 20, 180, 280, 0, 3, 0, 5 },
        { 210, 295, 60, 40, 200, 280, 1, 4, 0, 5 },   /* a layer over the one before */
    };
    assert_int_equal(txs_nearest(p, 5, 300, 110), 0);  /* right of the short line: its end */
    assert_int_equal(txs_nearest(p, 5, 390, 122), 0);  /* the gap: the column beside does not win */
    assert_int_equal(txs_nearest(p, 5, 390, 138), 1);
    assert_int_equal(txs_nearest(p, 5, 440, 150), 2);
    assert_int_equal(txs_nearest(p, 5, 230, 310), 4);
    assert_int_equal(txs_nearest(p, 0, 1, 1), TXS_NONE);
    assert_int_equal(txs_nearest(NULL, 5, 1, 1), TXS_NONE);
}

static void test_rebase(void **state) {
    (void)state;
    txs_block a[] = { { T("One"), 1, 1, 0, 0 }, { T("Two three"), 2, 1, 0, 0 }, { T("Four"), 3, 1, 0, 0 } };
    txs_pos s = { 1, 4 }, e = { 2, 2 };
    says(a, 3, s, e, "three\nFo");
    txs_block more[] = { { T("New"), 9, 1, 0, 0 }, a[0], a[1], a[2] };
    assert_int_equal(txs_rebase(more, 4, T("three\nFo"), 2, &s, &e), 1);
    assert_int_equal(s.block, 2);
    assert_int_equal(e.block, 3);
    says(more, 4, s, e, "three\nFo");
    txs_block gone[] = { a[0], { T("Two thre"), 2, 1, 0, 0 }, a[2] };
    assert_int_equal(txs_rebase(gone, 3, T("three\nFo"), 2, &s, &e), 0);
    assert_int_equal(s.block, 2);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_plain_text),
        cmocka_unit_test(test_cut_characters_and_bad_ends),
        cmocka_unit_test(test_word_and_paragraph),
        cmocka_unit_test(test_order),
        cmocka_unit_test(test_nearest),
        cmocka_unit_test(test_rebase),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
