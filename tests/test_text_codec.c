/* text_codec (spec/text_codec.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "text_codec.h"

static void one(tcd_encoding e, int bom, const char *in, size_t n, const char *want) {
    tcd_state st = { .enc = (uint8_t)e, .ignore_bom = (uint8_t)bom };
    char *o = NULL;
    size_t k = 0;
    assert_int_equal(tcd_decode(&st, (const uint8_t *)in, n, 0, &o, &k), TCD_OK);
    assert_string_equal(o, want);
    assert_int_equal(k, strlen(want));
    free(o);
    /* the same text one byte at a time */
    char all[256] = "";
    for (size_t i = 0; i <= n; ++i) {
        assert_int_equal(tcd_decode(&st, (const uint8_t *)in + (i < n ? i : 0), i < n, i < n, &o, &k), TCD_OK);
        strncat(all, o, sizeof all - strlen(all) - 1);
        free(o);
    }
    assert_string_equal(all, want);
    st.fatal = 1;
    tcd_status r = tcd_decode(&st, (const uint8_t *)in, n, 0, &o, &k);
    if (strstr(want, "\xEF\xBF\xBD") != NULL) { assert_int_equal(r, TCD_ERR_INVALID); assert_null(o); }
    else assert_int_equal(r, TCD_OK);
    free(o);
}

#define R "\xEF\xBF\xBD"

static void test_utf8(void **state) {
    (void)state;
    one(TCD_UTF8, 0, "a\xC3\xA9\xE2\x82\xAC\xF0\x9F\x98\x80", 10, "a\xC3\xA9\xE2\x82\xAC\xF0\x9F\x98\x80");
    one(TCD_UTF8, 0, "\xEF\xBB\xBFx\xEF\xBB\xBF", 7, "x\xEF\xBB\xBF");       /* only the first one is a mark */
    one(TCD_UTF8, 1, "\xEF\xBB\xBFx", 4, "\xEF\xBB\xBFx");
    one(TCD_UTF8, 0, "\xC0\x80z", 3, R R "z");                                 /* overlong */
    one(TCD_UTF8, 0, "\xE2\x82z", 3, R "z");                                   /* one per maximal subpart */
    one(TCD_UTF8, 0, "\xED\xA0\x80", 3, R R R);                                /* a surrogate */
    one(TCD_UTF8, 0, "\xF4\x90\x80\x80", 4, R R R R);                          /* past U+10FFFF */
    one(TCD_UTF8, 0, "ab\xF0\x9F\x98", 5, "ab" R);
    one(TCD_UTF8, 0, "", 0, "");
}

static void test_others(void **state) {
    (void)state;
    one(TCD_UTF16LE, 0, "\xFF\xFE" "a\0\x3D\xD8\x00\xDE", 8, "a\xF0\x9F\x98\x80");
    one(TCD_UTF16BE, 0, "\0a\xD8\x3D\0b", 6, "a" R "b");
    one(TCD_UTF16LE, 0, "a\0b", 3, "a" R);
    one(TCD_WINDOWS_1252, 0, "\x80\xE9\x81", 3, "\xE2\x82\xAC\xC3\xA9\xC2\x81");
}

static void test_labels(void **state) {
    (void)state;
    assert_int_equal(tcd_label(" UTF8\n", 6), TCD_UTF8);
    assert_int_equal(tcd_label("Latin1", 6), TCD_WINDOWS_1252);
    assert_int_equal(tcd_label("utf-16", 6), TCD_UTF16LE);
    assert_int_equal(tcd_label("utf-16b", 7), TCD_NONE);
    assert_int_equal(tcd_label("utf-", 4), TCD_NONE);
    assert_int_equal(tcd_label("", 0), TCD_NONE);
    assert_string_equal(tcd_name(TCD_UTF16BE), "utf-16be");
    assert_string_equal(tcd_name((tcd_encoding)99), "");
}

static void test_bounds(void **state) {
    (void)state;
    tcd_state st = { .enc = TCD_UTF8 };
    char *o = NULL, s[] = "a\xED\xA0\x80" "b\xED\x9F\xBF";
    size_t k = 0;
    assert_int_equal(tcd_decode(&st, (const uint8_t *)"a", (size_t)-1, 0, &o, &k), TCD_ERR_NOMEM);
    st.npend = 4;
    assert_int_equal(tcd_decode(&st, (const uint8_t *)"a", 1, 0, &o, &k), TCD_ERR_NULL_ARG);
    st.npend = 0; st.enc = 9;
    assert_int_equal(tcd_decode(&st, (const uint8_t *)"a", 1, 0, &o, &k), TCD_ERR_NULL_ARG);
    tcd_scrub(s, sizeof s - 1);
    assert_string_equal(s, "a" R "b\xED\x9F\xBF");
    tcd_scrub(NULL, 5);
}

int main(void) {
    const struct CMUnitTest t[] = { cmocka_unit_test(test_utf8), cmocka_unit_test(test_others),
                                    cmocka_unit_test(test_labels), cmocka_unit_test(test_bounds) };
    return cmocka_run_group_tests(t, NULL, NULL);
}
