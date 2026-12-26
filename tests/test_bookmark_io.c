/* bookmark_io (bio_): the bookmark files of other browsers. spec/bookmarks.md 3. */

#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>

#include "bookmark_io.h"

/* The tree in its own codec: one string says everything. */
static void expect(const bm_tree *t, const char *want) {
    size_t n = 0;
    char *s = bm_format(t, &n);
    assert_non_null(s);
    assert_string_equal(s, want);
    free(s);
}

static bm_tree *read_ok(const char *text, bio_format f, size_t skipped) {
    bm_tree *t = NULL;
    bio_stats st;
    assert_int_equal(bio_import(text, strlen(text), &t, &st), BIO_OK);
    assert_int_equal(st.format, f);
    assert_int_equal(st.skipped, skipped);
    return t;
}

static const char HTML[] =
    "<!DOCTYPE NETSCAPE-Bookmark-file-1>\n<!-- <A HREF=\"https://no/\">no</A> -->\n"
    "<META HTTP-EQUIV=\"Content-Type\" CONTENT=\"text/html; charset=UTF-8\">\n<TITLE>Bookmarks</TITLE>\n"
    "<H1>Bookmarks Menu</H1>\n<DL><p>\n"
    "    <DT><A HREF=\"https://a.test/?x=1&amp;y=2\" ADD_DATE=\"1700000000\" ICON=\"data:image/png;base64,AA>A=\">A &lt;b&gt; &#39;q&#x27;</A>\n"
    "    <DD>a description\n    <HR>\n"
    "    <DT><H3 ADD_DATE=\"1700000001\" PERSONAL_TOOLBAR_FOLDER=\"true\">Toolbar</H3>\n    <DL><p>\n"
    "        <DT><A HREF=\"javascript:alert(1)\">bookmarklet</A>\n"
    "        <DT><H3>Inner</H3>\n        <DL><p>\n        <DT><A HREF='https://b.test/'>B</A>\n        </DL><p>\n"
    "        <DT><A HREF=https://c.test/>C</A>\n    </DL><p>\n"
    "    <DT><A HREF=\"https://d.test/\">D</A>\n</DL><p>\n";

static void test_netscape(void **s) {
    (void)s;
    bm_tree *t = read_ok(HTML, BIO_NETSCAPE, 1);
    expect(t, "freedom-bookmarks 1\nb1700000000\thttps://a.test/?x=1&y=2\tA <b> 'q'\n+1700000001\tToolbar\n+0\tInner\n"
              "b0\thttps://b.test/\tB\n-\nb0\thttps://c.test/\tC\n-\nb0\thttps://d.test/\tD\n");
    bm_free(t);
}

static void test_export_reads_back(void **s) {
    (void)s;
    bm_tree *t = read_ok(HTML, BIO_NETSCAPE, 1);
    size_t n = 0, a = 0;
    char *html = bio_export_html(t, &n), *want = bm_format(t, &a);
    assert_non_null(html);
    assert_int_equal(strlen(html), n);
    assert_null(strstr(html, "<b>"));
    bm_tree *u = read_ok(html, BIO_NETSCAPE, 0);
    expect(u, want);
    free(html);
    free(want);
    bm_free(t);
    bm_free(u);
}

static const char FIREFOX[] =
    "{\"guid\":\"root________\",\"title\":\"\",\"type\":\"text/x-moz-place-container\",\"root\":\"placesRoot\",\"children\":["
    "{\"title\":\"menu\",\"type\":\"text/x-moz-place-container\",\"root\":\"bookmarksMenuFolder\",\"children\":["
    "{\"title\":\"A\",\"dateAdded\":1700000000000000,\"type\":\"text/x-moz-place\",\"uri\":\"https://a.test/\"},"
    "{\"type\":\"text/x-moz-place-separator\",\"title\":\"\"}]},"
    "{\"title\":\"toolbar\",\"type\":\"text/x-moz-place-container\",\"root\":\"toolbarFolder\",\"children\":["
    "{\"title\":\"Most visited\",\"type\":\"text/x-moz-place\",\"uri\":\"place:sort=8\"},"
    "{\"title\":\"B\",\"type\":\"text/x-moz-place\",\"uri\":\"https://b.test/\"}]},"
    "{\"title\":\"tags\",\"type\":\"text/x-moz-place-container\",\"root\":\"tagsFolder\",\"children\":["
    "{\"title\":\"t\",\"type\":\"text/x-moz-place\",\"uri\":\"https://t.test/\"}]},"
    "{\"title\":\"mobile\",\"type\":\"text/x-moz-place-container\",\"root\":\"mobileFolder\"}]}";
static const char FIREFOX_TREE[] =
    "freedom-bookmarks 1\nb1700000000\thttps://a.test/\tA\n+0\tBookmarks Toolbar\nb0\thttps://b.test/\tB\n";

static void test_firefox_json(void **s) {
    (void)s;
    bm_tree *t = read_ok(FIREFOX, BIO_FIREFOX, 1);
    expect(t, FIREFOX_TREE);
    bm_free(t);
}

/* One literal run, then the block ends: a valid LZ4 block. */
static size_t lz(const char *text, unsigned char *out) {
    size_t n = strlen(text), o = 0;
    memcpy(out, "mozLz40\0", 8);
    for (int i = 0; i < 4; ++i) out[8 + i] = (unsigned char)(n >> (8 * i));
    o = 12;
    out[o++] = 0xF0;
    size_t left = n - 15;
    for (; left >= 255; left -= 255) out[o++] = 255;
    out[o++] = (unsigned char)left;
    memcpy(out + o, text, n);
    return o + n;
}

static void test_firefox_jsonlz4(void **s) {
    (void)s;
    unsigned char buf[sizeof FIREFOX + 64];
    size_t n = lz(FIREFOX, buf);
    bm_tree *t = NULL;
    bio_stats st;
    assert_int_equal(bio_import(buf, n, &t, &st), BIO_OK);
    assert_int_equal(st.format, BIO_FIREFOX);
    expect(t, FIREFOX_TREE);
    bm_free(t);
    for (size_t cut = 8; cut < n; ++cut) {                       /* every truncation is refused */
        unsigned char *exact = (unsigned char *)malloc(cut);
        memcpy(exact, buf, cut);
        assert_int_equal(bio_import(exact, cut, &t, NULL), BIO_ERR_FORMAT);
        assert_null(t);
        free(exact);
    }
    buf[11] = 0x03;                                              /* says 48 MiB: a bomb it cannot hold */
    assert_int_equal(bio_import(buf, n, &t, NULL), BIO_ERR_FORMAT);
}

static void test_lz4_match_overlaps(void **s) {
    (void)s;
    /* "<a>" then a match 3 back, 10 long, then the literals "zzzzz": text that is no bookmark file,
     * so what is checked is that the block decodes (EMPTY) and a bad offset does not (FORMAT). */
    unsigned char b[] = { 'm','o','z','L','z','4','0',0, 18,0,0,0, 0x36,'<','a','>', 3,0, 0x50,'z','z','z','z','z' };
    bm_tree *t = NULL;
    assert_int_equal(bio_import(b, sizeof b, &t, NULL), BIO_ERR_EMPTY);
    b[16] = 4;
    assert_int_equal(bio_import(b, sizeof b, &t, NULL), BIO_ERR_FORMAT);
    b[16] = 0;
    assert_int_equal(bio_import(b, sizeof b, &t, NULL), BIO_ERR_FORMAT);
}

static void test_chromium(void **s) {
    (void)s;
    bm_tree *t = read_ok(
        "{\"checksum\":\"x\",\"roots\":{\"bookmark_bar\":{\"children\":["
        "{\"date_added\":\"13344473600000000\",\"name\":\"A\",\"type\":\"url\",\"url\":\"https://a.test/\"},"
        "{\"children\":[{\"name\":\"B\",\"type\":\"url\",\"url\":\"https://b.test/\"},"
        "{\"name\":\"S\",\"type\":\"url\",\"url\":\"chrome://settings/\"}],\"name\":\"F\",\"type\":\"folder\"}],"
        "\"name\":\"Bookmarks bar\",\"type\":\"folder\"},"
        "\"other\":{\"children\":[],\"name\":\"Other bookmarks\",\"type\":\"folder\"},"
        "\"custom_root\":{\"speedDial\":{\"children\":[{\"name\":\"O\",\"type\":\"url\",\"url\":\"https://o.test/\"}],"
        "\"name\":\"Speed Dial\",\"type\":\"folder\"}},\"sync_transaction_version\":\"1\"},\"version\":1}",
        BIO_CHROMIUM, 1);
    expect(t, "freedom-bookmarks 1\n+0\tBookmarks bar\nb1700000000\thttps://a.test/\tA\n+0\tF\nb0\thttps://b.test/\tB\n-\n-\n"
              "+0\tSpeed Dial\nb0\thttps://o.test/\tO\n");
    bm_free(t);
}

static void test_refuses_the_rest(void **s) {
    (void)s;
    bm_tree *t = NULL;
    const char *bad[] = { "", "hello", "{\"a\":1}", "{", "bplist00", "SQLite format 3" };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; ++i) {
        assert_int_equal(bio_import(bad[i], strlen(bad[i]), &t, NULL), BIO_ERR_FORMAT);
        assert_null(t);
    }
    assert_int_equal(bio_import("<html><p>hi", 11, &t, NULL), BIO_ERR_EMPTY);
    assert_int_equal(bio_import("x", BIO_MAX_FILE + 1, &t, NULL), BIO_ERR_LARGE);
}

/* Folders past the depth bound keep their links in the last folder that fits. */
static void test_deep_html_keeps_links(void **s) {
    (void)s;
    enum { DEEP = BM_MAX_DEPTH + 20 };
    char *b = (char *)calloc(1, DEEP * 32 + 200);
    strcat(b, "<DL>");
    for (int i = 0; i < DEEP; ++i) strcat(b, "<DT><H3>f</H3><DL>");
    strcat(b, "<DT><A HREF=\"https://deep/\">d</A>");
    for (int i = 0; i < DEEP; ++i) strcat(b, "</DL>");
    strcat(b, "<DT><A HREF=\"https://top/\">t</A></DL>");
    bm_tree *t = NULL;
    assert_int_equal(bio_import(b, strlen(b), &t, NULL), BIO_OK);
    bm_info x;
    assert_int_equal(bm_get(t, bm_find_url(t, "https://top/"), &x), 0);
    assert_int_equal(x.parent, BM_ROOT);
    size_t folders = 0;
    bm_count(t, NULL, &folders);
    assert_int_equal(folders, BM_MAX_DEPTH);
    bm_free(t);
    free(b);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_netscape),        cmocka_unit_test(test_export_reads_back),
        cmocka_unit_test(test_firefox_json),    cmocka_unit_test(test_firefox_jsonlz4),
        cmocka_unit_test(test_lz4_match_overlaps), cmocka_unit_test(test_chromium),
        cmocka_unit_test(test_refuses_the_rest), cmocka_unit_test(test_deep_html_keeps_links),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
