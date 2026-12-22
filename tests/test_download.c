/*
 * test_download — CMocka suite for the pure download helpers.
 *
 * Covers the render-vs-download classification (attachment, renderable text
 * types, binary types, NULL/empty), the media-type -> extension map, the
 * hostile-input -> safe-filename derivation (disposition, URL segment, fallback,
 * traversal/control containment, extension synthesis, overflow), the path
 * builder (join, separator rejection, overflow, NULL), and the size cap.
 */

#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <cmocka.h>

#include "download.h"
#include <stdio.h>
#include <stdlib.h>

/* --- dl_should_download --- */

static void test_should_attachment_disposition(void **state) {
    (void)state;
    assert_int_equal(dl_should_download("text/html", "attachment; filename=\"x.html\""), 1);
    assert_int_equal(dl_should_download(NULL, "ATTACHMENT"), 1);   /* case-insensitive */
    assert_int_equal(dl_should_download("text/html", "inline"), 0);
}

static void test_should_renderable_types(void **state) {
    (void)state;
    assert_int_equal(dl_should_download("text/html", NULL), 0);
    assert_int_equal(dl_should_download("text/html; charset=utf-8", NULL), 0);
    assert_int_equal(dl_should_download("application/xhtml+xml", NULL), 0);
    assert_int_equal(dl_should_download("text/plain", NULL), 0);
    assert_int_equal(dl_should_download("text/css", NULL), 0);   /* any text subtype renders */
    assert_int_equal(dl_should_download(NULL, NULL), 0);          /* missing type renders */
    assert_int_equal(dl_should_download("", NULL), 0);
}

static void test_should_binary_types(void **state) {
    (void)state;
    assert_int_equal(dl_should_download("application/pdf", NULL), 1);
    assert_int_equal(dl_should_download("application/zip", NULL), 1);
    assert_int_equal(dl_should_download("application/octet-stream", NULL), 1);
    assert_int_equal(dl_should_download("image/png", NULL), 1);
    assert_int_equal(dl_should_download("APPLICATION/PDF ; q=1", NULL), 1); /* ci + params */
}

/* Given a document that is text, when it is opened, then it is shown and none of it is markup. */
static void test_text_documents(void **state) {
    (void)state;
    static const char *const TEXT[] = { "text/plain", "application/json; charset=utf-8", "application/ld+json",
        "application/xml", "application/rss+xml", "text/css", "Application/JavaScript" };
    for (size_t i = 0; i < sizeof TEXT / sizeof TEXT[0]; ++i) {
        assert_int_equal(dl_is_text(TEXT[i]), 1);
        assert_int_equal(dl_should_download(TEXT[i], NULL), 0);
        assert_int_equal(dl_should_download(TEXT[i], "attachment"), 1);
    }
    static const char *const NOT[] = { NULL, "", "text/html", "application/xhtml+xml", "application/pdf",
        "image/svg+xml", "application/octet-stream", "+json" };
    for (size_t i = 0; i < sizeof NOT / sizeof NOT[0]; ++i) assert_int_equal(dl_is_text(NOT[i]), 0);
    assert_int_equal(dl_is_text_path("/a/b.JSON"), 1);
    assert_int_equal(dl_is_text_path("/a/b.html"), 0);
    assert_int_equal(dl_is_text_path("/a.txt/b"), 0);
    assert_int_equal(dl_is_text_path(NULL), 0);
    size_t n = 0;
    char *p = dl_text_page("a</pre><script>x&y\0z", 21, "</title><b>", &n);
    assert_non_null(p);
    assert_int_equal(strlen(p), n);
    assert_non_null(strstr(p, "\na&lt;/pre&gt;&lt;script&gt;x&amp;yz</pre></body></html>"));
    assert_non_null(strstr(p, "<title>&lt;/title&gt;&lt;b&gt;</title>"));
    free(p);
}

/* Given the bytes of an image, when it is opened, then the page holds them and nothing else; a page
 * with anything more is not taken for one. */
static void test_image_documents(void **state) {
    (void)state;
    size_t n = 0;
    char *p = dl_image_page("\xff\x00z!", 4, "image/JPEG; q=1", NULL, &n);
    assert_non_null(p);
    assert_int_equal(strlen(p), n);
    assert_non_null(strstr(p, "src=\"data:image/jpeg;base64,/wB6IQ==\"></body></html>"));
    assert_int_equal(dl_is_image_page(p, n), 1);
    assert_int_equal(dl_is_image_page(p, n - 1), 0);
    char bad[512];
    snprintf(bad, sizeof bad, "%.*s\"><img src=\"https://t.test/x\"></body></html>", (int)(n - 16), p);
    assert_int_equal(dl_is_image_page(bad, strlen(bad)), 0);
    free(p);
    p = dl_image_page("x", 1, NULL, "/a/b.PNG", &n);
    assert_non_null(p);
    assert_non_null(strstr(p, "data:image/png;base64,eA=="));
    free(p);
    assert_null(dl_image_page("x", 1, "image/avif", NULL, &n));
    assert_null(dl_image_page("x", 1, "text/html", "/a.png", &n));
    assert_null(dl_image_page("x", 1, NULL, "/a", &n));
    assert_null(dl_image_page("x", 0, "image/png", NULL, &n));
    assert_int_equal(dl_is_image_page(NULL, 0), 0);
}

/* What is saved from a shown file is the file. */
static void test_original_round_trips(void **state) {
    (void)state;
    char type[64];
    size_t n = 0, m = 0;
    char in[257];
    for (size_t i = 0; i < sizeof in; ++i) in[i] = (char)(i * 7);
    for (size_t len = 254; len <= 257; ++len) {
        char *p = dl_image_page(in, len, "image/svg+xml", NULL, &n);
        char *o = dl_original(p, n, type, sizeof type, &m);
        assert_int_equal(m, len);
        assert_memory_equal(o, in, len);
        assert_string_equal(type, "image/svg+xml");
        free(o);
        free(p);
    }
    static const char T[] = "\n a <b> &amp; & \"x\"\n";
    char *p = dl_text_page(T, sizeof T - 1, "t<", &n);
    char *o = dl_original(p, n, type, sizeof type, &m);
    assert_int_equal(m, sizeof T - 1);
    assert_memory_equal(o, T, m);
    assert_string_equal(type, "text/plain");
    free(o);
    free(p);
    assert_null(dl_original("<html>x</html>", 14, type, sizeof type, &m));
}

/* --- dl_ext_for_type --- */

static void test_ext_known_types(void **state) {
    (void)state;
    assert_string_equal(dl_ext_for_type("application/pdf"), ".pdf");
    assert_string_equal(dl_ext_for_type("application/zip"), ".zip");
    assert_string_equal(dl_ext_for_type("application/epub+zip"), ".epub");
    assert_string_equal(dl_ext_for_type("text/plain; charset=utf-8"), ".txt");
    assert_string_equal(dl_ext_for_type("IMAGE/JPEG"), ".jpg");
    assert_string_equal(dl_ext_for_type("image/svg+xml"), ".svg");
    assert_string_equal(dl_ext_for_type("text/html; charset=utf-8"), ".html");
}

static void test_ext_unknown_type(void **state) {
    (void)state;
    assert_string_equal(dl_ext_for_type("application/octet-stream"), "");
    assert_string_equal(dl_ext_for_type(NULL), "");
    assert_string_equal(dl_ext_for_type("weird/thing"), "");
}

/* --- dl_pick_name --- */

static void test_pick_from_disposition_quoted(void **state) {
    (void)state;
    char out[DL_NAME_MAX + 8];
    assert_int_equal(dl_pick_name("https://x.com/dl?id=9",
                                  "attachment; filename=\"Report 2024.pdf\"",
                                  "application/pdf", out, sizeof out), DL_OK);
    assert_string_equal(out, "Report_2024.pdf");
}

static void test_pick_from_disposition_ext_form(void **state) {
    (void)state;
    char out[DL_NAME_MAX + 8];
    assert_int_equal(dl_pick_name(NULL,
                                  "attachment; filename*=UTF-8''na%C3%AFve.pdf",
                                  NULL, out, sizeof out), DL_OK);
    /* part after '' is taken, sanitized (percent bytes kept literally, safe). */
    assert_string_equal(out, "na_C3_AFve.pdf");
}

static void test_pick_from_url_segment(void **state) {
    (void)state;
    char out[DL_NAME_MAX + 8];
    assert_int_equal(dl_pick_name("https://host.tld/path/file.zip?v=2#frag",
                                  NULL, "application/zip", out, sizeof out), DL_OK);
    assert_string_equal(out, "file.zip");
}

static void test_pick_appends_extension_when_missing(void **state) {
    (void)state;
    char out[DL_NAME_MAX + 8];
    /* URL segment has no extension; content_type supplies one. */
    assert_int_equal(dl_pick_name("https://host.tld/download",
                                  NULL, "application/pdf", out, sizeof out), DL_OK);
    assert_string_equal(out, "download.pdf");
}

static void test_pick_keeps_existing_extension(void **state) {
    (void)state;
    char out[DL_NAME_MAX + 8];
    /* already has .pdf -> not doubled even though type matches. */
    assert_int_equal(dl_pick_name("https://host.tld/a/report.pdf",
                                  NULL, "application/pdf", out, sizeof out), DL_OK);
    assert_string_equal(out, "report.pdf");
}

static void test_pick_traversal_contained(void **state) {
    (void)state;
    char out[DL_NAME_MAX + 8];
    /* hostile disposition: separators map to '_', never escapes. */
    assert_int_equal(dl_pick_name("https://x.com/y",
                                  "attachment; filename=\"../../.bashrc\"",
                                  NULL, out, sizeof out), DL_OK);
    assert_null(strchr(out, '/'));
    assert_true(out[0] != '.');
    assert_string_equal(out, "bashrc");
}

static void test_pick_fallback_when_empty(void **state) {
    (void)state;
    char out[DL_NAME_MAX + 8];
    /* no disposition, URL ends in '/', no usable segment -> fallback (+ext). */
    assert_int_equal(dl_pick_name("https://host.tld/dir/", NULL,
                                  "application/zip", out, sizeof out), DL_OK);
    assert_string_equal(out, "download.zip");
    /* everything NULL -> bare fallback. */
    assert_int_equal(dl_pick_name(NULL, NULL, NULL, out, sizeof out), DL_OK);
    assert_string_equal(out, DL_FALLBACK_NAME);
}

static void test_pick_null_out(void **state) {
    (void)state;
    char out[8];
    assert_int_equal(dl_pick_name("https://x/y.pdf", NULL, NULL, NULL, sizeof out), DL_ERR_NULL_ARG);
    assert_int_equal(dl_pick_name("https://x/y.pdf", NULL, NULL, out, 0), DL_ERR_NULL_ARG);
}

static void test_pick_overflow_fails_closed(void **state) {
    (void)state;
    char out[4];
    assert_int_equal(dl_pick_name("https://x/averylongfilename.pdf",
                                  NULL, NULL, out, sizeof out), DL_ERR_OVERFLOW);
    assert_string_equal(out, "");
}

/* --- dl_build_path --- */

static void test_build_path_basic(void **state) {
    (void)state;
    char out[64];
    assert_int_equal(dl_build_path("/home/u/Downloads/freedom", "file.pdf", out, sizeof out), DL_OK);
    assert_string_equal(out, "/home/u/Downloads/freedom/file.pdf");
}

static void test_build_path_trailing_slash(void **state) {
    (void)state;
    char out[64];
    assert_int_equal(dl_build_path("/d/", "x.zip", out, sizeof out), DL_OK);
    assert_string_equal(out, "/d/x.zip");   /* not doubled */
}

static void test_build_path_rejects_separator_in_name(void **state) {
    (void)state;
    char out[64];
    assert_int_equal(dl_build_path("/d", "a/b", out, sizeof out), DL_ERR_OVERFLOW);
    assert_string_equal(out, "");
}

static void test_build_path_overflow(void **state) {
    (void)state;
    char out[8];
    assert_int_equal(dl_build_path("/a/very/long/dir", "name.pdf", out, sizeof out), DL_ERR_OVERFLOW);
    assert_string_equal(out, "");
}

static void test_build_path_null_args(void **state) {
    (void)state;
    char out[64];
    assert_int_equal(dl_build_path(NULL, "x", out, sizeof out), DL_ERR_NULL_ARG);
    assert_int_equal(dl_build_path("/d", NULL, out, sizeof out), DL_ERR_NULL_ARG);
    assert_int_equal(dl_build_path("/d", "x", NULL, sizeof out), DL_ERR_NULL_ARG);
    assert_int_equal(dl_build_path("/d", "x", out, 0), DL_ERR_NULL_ARG);
}

/* --- dl_check_size --- */

static void test_check_size(void **state) {
    (void)state;
    assert_int_equal(dl_check_size(0), DL_OK);
    assert_int_equal(dl_check_size(DL_MAX_BYTES), DL_OK);
    assert_int_equal(dl_check_size((size_t)DL_MAX_BYTES + 1), DL_ERR_TOO_LARGE);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_should_attachment_disposition),
        cmocka_unit_test(test_should_renderable_types),
        cmocka_unit_test(test_should_binary_types),
        cmocka_unit_test(test_ext_known_types),
        cmocka_unit_test(test_ext_unknown_type),
        cmocka_unit_test(test_pick_from_disposition_quoted),
        cmocka_unit_test(test_pick_from_disposition_ext_form),
        cmocka_unit_test(test_pick_from_url_segment),
        cmocka_unit_test(test_pick_appends_extension_when_missing),
        cmocka_unit_test(test_pick_keeps_existing_extension),
        cmocka_unit_test(test_pick_traversal_contained),
        cmocka_unit_test(test_pick_fallback_when_empty),
        cmocka_unit_test(test_pick_null_out),
        cmocka_unit_test(test_pick_overflow_fails_closed),
        cmocka_unit_test(test_build_path_basic),
        cmocka_unit_test(test_build_path_trailing_slash),
        cmocka_unit_test(test_build_path_rejects_separator_in_name),
        cmocka_unit_test(test_text_documents),
        cmocka_unit_test(test_image_documents),
        cmocka_unit_test(test_original_round_trips),
        cmocka_unit_test(test_build_path_overflow),
        cmocka_unit_test(test_build_path_null_args),
        cmocka_unit_test(test_check_size),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
