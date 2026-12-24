/* test_canvas_text -- outlines for canvas text (spec/canvas_text.md). */
#include <math.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>

#include "canvas_text.h"

static int lay(const char *fam, const char *s, double px, int bold, double ls, cvt_metrics *m, float **p) {
    cvt_req q = { .px = px, .letter_spacing = ls, .bold = (uint32_t)bold, .outline = 1,
                  .family_len = (uint32_t)strlen(fam), .text_len = (uint32_t)strlen(s) };
    return cvt_layout(&q, fam, s, m, p);
}

static void test_metrics(void **state) {
    (void)state;
    cvt_metrics a, b;
    float *p = NULL, *r = NULL;
    assert_int_equal(lay("sans-serif", "hello", 20, 0, 0, &a, &p), 0);
    assert_true(a.advance > 30 && a.advance < 60 && a.top < 0 && a.ascent > 10 && a.descent > 0);
    assert_true(a.right <= a.advance + 2 && a.npath > 40);
    assert_true(cvt_check(p, a.npath));
    assert_int_equal(lay("sans-serif", "hello", 40, 0, 0, &b, &r), 0);
    assert_true(fabs(b.advance - 2 * a.advance) < 1);
    free(r);
    assert_int_equal(lay("sans-serif", "hello", 20, 0, 3, &b, &r), 0);
    assert_true(fabs(b.advance - a.advance - 15) < .01);
    free(r);
    assert_int_equal(lay("sans-serif", "hello", 20, 1, 0, &b, &r), 0);
    assert_true(b.advance > a.advance);
    free(r);
    free(p);
}

static void test_edges(void **state) {
    (void)state;
    cvt_metrics m;
    float *p = NULL;
    assert_int_equal(lay("", "", 12, 0, 0, &m, &p), 0);
    assert_true(m.advance == 0 && m.ascent > 0 && p == NULL);
    assert_int_equal(lay("No Such Font, monospace", " ", 12, 0, 0, &m, &p), 0);
    assert_true(m.advance > 0 && p == NULL);
    assert_int_equal(lay("sans-serif", "\xff\xc3(\xe6\x97\xa5 \xd7\xa9\xd7\x9c\xf0\x9f\x98\x80", 12, 0, 0, &m, &p), 0);
    assert_true(cvt_check(p, m.npath));
    free(p);
    assert_int_equal(lay("sans-serif", "x", 0, 0, 0, &m, &p), -1);
    assert_int_equal(lay("sans-serif", "x", 1e9, 0, 0, &m, &p), -1);
    assert_int_equal(lay("sans-serif", "x", (double)NAN, 0, 0, &m, &p), -1);
}

/* Many scripts at once: a fallback never outlives the slot it was read from. */
static void test_many_fallbacks(void **state) {
    (void)state;
    char s[1200];
    size_t n = 0;
    for (uint32_t c = 0x900; c < 0x1700 && n + 4 < sizeof s; c += 17) {
        s[n++] = (char)(0xe0 | c >> 12); s[n++] = (char)(0x80 | (c >> 6 & 63)); s[n++] = (char)(0x80 | (c & 63));
    }
    s[n] = '\0';
    cvt_metrics m;
    float *p = NULL;
    assert_int_equal(lay("serif", s, 16, 0, 0, &m, &p), 0);
    assert_true(cvt_check(p, m.npath));
    free(p);
}

/* hebrew then arabic: the arabic, last in the text, is leftmost, and joined whatever comes first. */
static void test_bidi(void **state) {
    (void)state;
    const char *he = "\xd7\xa9\xd7\x9c\xd7\x95\xd7\x9d", *ar = "\xd9\x85\xd8\xb1\xd8\xad\xd8\xa8\xd8\xa7";
    char both[64];
    cvt_metrics h, a, m;
    float *p = NULL, *q = NULL;
    assert_int_equal(lay("sans-serif", he, 20, 0, 0, &h, &p), 0); free(p);
    assert_int_equal(lay("sans-serif", ar, 20, 0, 0, &a, &p), 0);
    strcpy(both, he); strcat(both, ar);
    assert_int_equal(lay("sans-serif", both, 20, 0, 0, &m, &q), 0);
    assert_true(fabs(m.advance - h.advance - a.advance) < .1);
    assert_true(m.npath > a.npath && memcmp(p, q, a.npath * sizeof *p) == 0);
    free(p); free(q);
}

static void test_check(void **state) {
    (void)state;
    const float ok[] = { 0, 1, 1, 1, 5, 5, 2, 1, 2, 3, 4, 4 }, nomove[] = { 1, 2, 2 }, cut[] = { 0, 1 }, code[] = { 9, 1, 1 };
    const float inf[] = { 0, INFINITY, 1 }, after[] = { 0, 1, 1, 4, 1, 2, 2 };
    assert_true(cvt_check(ok, 12));
    assert_true(cvt_check(NULL, 0));
    assert_false(cvt_check(nomove, 3));
    assert_false(cvt_check(cut, 2));
    assert_false(cvt_check(code, 3));
    assert_false(cvt_check(inf, 3));
    assert_false(cvt_check(after, 7));
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_metrics), cmocka_unit_test(test_edges),
        cmocka_unit_test(test_many_fallbacks), cmocka_unit_test(test_check), cmocka_unit_test(test_bidi),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
