#define _GNU_SOURCE
/*
 * TDD suite for webext + webext_store + the worker injection (spec/webext.md).
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cmocka.h>
#include <zlib.h>

#include "webext.h"
#include "req_meta.h"
#include "webext_store.h"
#include "js_ext.h"
#include "tab.h"
#include "ext_msg.h"

/* --- match patterns --- */

static void test_match_patterns(void **state) {
    (void)state;
    assert_true(wx_match_pattern("<all_urls>", "https://a.test/x"));
    assert_true(wx_match_pattern("<all_urls>", "file:///tmp/a.html"));
    assert_false(wx_match_pattern("<all_urls>", "about:blank"));
    assert_true(wx_match_pattern("*://*.example.org/*", "https://www.example.org/a?b"));
    assert_true(wx_match_pattern("*://*.example.org/*", "http://example.org/"));
    assert_false(wx_match_pattern("*://*.example.org/*", "https://badexample.org/"));
    assert_false(wx_match_pattern("*://*.example.org/*", "https://example.org.evil.test/"));
    assert_false(wx_match_pattern("*://*.example.org/*", "file:///example.org/"));
    assert_true(wx_match_pattern("https://a.test/foo*", "https://a.test/foobar"));
    assert_false(wx_match_pattern("https://a.test/foo*", "https://a.test/bar"));
    assert_false(wx_match_pattern("https://a.test/foo*", "http://a.test/foo"));
    assert_true(wx_match_pattern("https://a.test/*", "https://a.test:8443/z"));   /* port ignored */
    assert_true(wx_match_pattern("https://a.test/a", "https://a.test/a#frag"));
    assert_true(wx_match_pattern("*://*/*", "https://anything.test/"));
    assert_true(wx_match_pattern("file:///*", "file:///home/u/x.html"));
    assert_true(wx_match_pattern("https://a.test/*", "https://user:pw@a.test/"));
    /* malformed patterns match nothing */
    const char *bad[] = { "", "https://", "https://a.test", "ftp://a.test/*", "https://a*.test/*",
                          "https://*a.test/*", "*://*.example.org", "https://a.test:80/*" };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; ++i)
        assert_false(wx_match_pattern(bad[i], "https://a.test/x"));
}

static void test_globs(void **state) {
    (void)state;
    assert_true(wx_glob("https://*.test/*", "https://a.test/x"));
    assert_true(wx_glob("*/x?z", "https://a.test/xyz"));
    assert_false(wx_glob("*/x?z", "https://a.test/xz"));
    assert_true(wx_glob("*", ""));
    assert_true(wx_glob("*", "*x"));                        /* a '*' in the URL is not the wildcard (fuzz-wx) */
    assert_true(wx_match_pattern("https://a.test/*", "https://a.test/*x"));
    /* pathological backtracking stays bounded and correct */
    char url[600];
    memset(url, 'a', sizeof url - 1);
    url[sizeof url - 1] = '\0';
    assert_false(wx_glob("*a*a*a*a*a*a*a*a*a*a*b", url));
}

static void test_path_ok(void **state) {
    (void)state;
    assert_true(wx_path_ok("a.css"));
    assert_true(wx_path_ok("./lib/x.js"));
    assert_true(wx_path_ok("dir/sub/y.js"));
    const char *bad[] = { "", "/etc/passwd", "../x", "a/../../x", "a//b", "a\\b", "a/./b", "a/", "." };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; ++i) assert_false(wx_path_ok(bad[i]));
}

/* --- manifest --- */

static const char MANIFEST[] =
    "// Chrome tolerates comments\n"
    "{ \"manifest_version\": 3, \"name\": \"__MSG_extName__\", \"version\": \"1.2\",\n"
    "  \"default_locale\": \"en\",\n"
    "  \"browser_specific_settings\": { \"gecko\": { \"id\": \"demo@freedom.test\" } },\n"
    "  \"content_scripts\": [\n"
    "    { \"matches\": [\"*://*.a.test/*\"], \"css\": [\"s.css\"], \"js\": [\"a.js\", \"b.js\"],\n"
    "      \"run_at\": \"document_start\" },\n"
    "    { \"matches\": [\"<all_urls>\"], \"exclude_matches\": [\"*://b.test/*\"], \"js\": [\"c.js\"],\n"
    "      \"all_frames\": true },\n"
    "    { \"matches\": [\"*://*/*\"], \"js\": [\"../escape.js\"] },\n"
    "    { \"js\": [\"nomatch.js\"] }\n"
    "  ] }";

static void test_manifest_parse(void **state) {
    (void)state;
    wx_manifest m;
    assert_int_equal(wx_manifest_parse(MANIFEST, sizeof MANIFEST - 1, "dir", &m), WX_OK);
    assert_int_equal(m.manifest_version, 3);
    assert_string_equal(m.id, "demo@freedom.test");
    assert_string_equal(m.name, "__MSG_extName__");
    assert_int_equal(m.n_scripts, 2);                 /* unsafe path and no-matches entries dropped */
    assert_int_equal(m.scripts[0].run_at, WX_RUN_START);
    assert_int_equal(m.scripts[0].js.n, 2);
    assert_string_equal(m.scripts[0].css.v[0], "s.css");
    assert_int_equal(m.scripts[1].run_at, WX_RUN_IDLE);
    assert_true(m.scripts[1].all_frames);
    assert_non_null(m.json);
    assert_non_null(strstr(m.json, "\"manifest_version\":3"));
    assert_true(wx_cscript_applies(&m.scripts[0], "https://www.a.test/", 0));
    assert_false(wx_cscript_applies(&m.scripts[0], "https://www.a.test/", 1));   /* not all_frames */
    assert_true(wx_cscript_applies(&m.scripts[1], "https://c.test/", 1));
    assert_false(wx_cscript_applies(&m.scripts[1], "https://b.test/q", 0));     /* excluded */
    wx_manifest_free(&m);
    wx_manifest_free(&m);                            /* idempotent */
}

/* What real add-ons need: ClearURLs names 193 sites in one list, others ship scripts of 5 MiB. */
static void test_manifest_long_lists(void **state) {
    (void)state;
    char js[8192];
    size_t n = (size_t)snprintf(js, sizeof js, "{\"manifest_version\":2,\"name\":\"x\",\"version\":\"1\",\"content_scripts\":[{\"js\":[\"a.js\"],\"matches\":[");
    for (int i = 0; i < 200; ++i) n += (size_t)snprintf(js + n, sizeof js - n, "%s\"*://s%d.example/*\"", i ? "," : "", i);
    n += (size_t)snprintf(js + n, sizeof js - n, "]}]}");
    assert_true(n < sizeof js);
    wx_manifest m;
    assert_int_equal(wx_manifest_parse(js, n, "id@x", &m), WX_OK);
    assert_int_equal(m.n_scripts, 1);
    assert_int_equal(m.scripts[0].matches.n, 200);
    assert_string_equal(m.scripts[0].matches.v[199], "*://s199.example/*");
    wx_manifest_free(&m);
    assert_true(WX_MAX_FILE_BYTES >= ((size_t)8u << 20) && WX_MAX_BUNDLE >= 2u * WX_MAX_FILE_BYTES);
}

static void test_manifest_rejects(void **state) {
    (void)state;
    wx_manifest m;
    assert_int_equal(wx_manifest_parse("{\"manifest_version\":4}", 22, "d", &m), WX_ERR_VERSION);
    assert_int_equal(wx_manifest_parse("[1]", 3, "d", &m), WX_ERR_SHAPE);
    assert_int_equal(wx_manifest_parse("{", 1, "d", &m), WX_ERR_JSON);
    assert_int_equal(wx_manifest_parse(NULL, 0, "d", &m), WX_ERR_NULL);
    /* no gecko id: the sanitized directory name */
    static const char M2[] = "{\"manifest_version\":2,\"name\":\"n\",\"version\":\"1\"}";
    assert_int_equal(wx_manifest_parse(M2, sizeof M2 - 1, "my ext/../x", &m), WX_OK);
    assert_string_equal(m.id, "my_ext_.._x");
    wx_manifest_free(&m);
}

static void test_i18n_expand(void **state) {
    (void)state;
    static const char MSG[] = "{\"extName\":{\"message\":\"Demo Ext\"},\"x\":{\"message\":\"X\"}}";
    char *s = wx_i18n_expand("[__MSG_extname__|__MSG_x__|__MSG_none__|__MSG_]", MSG, sizeof MSG - 1);
    assert_non_null(s);
    assert_string_equal(s, "[Demo Ext|X||__MSG_]");
    free(s);
    s = wx_i18n_expand("plain", NULL, 0);
    assert_string_equal(s, "plain");
    free(s);
}

/* --- bundle codec --- */

static void test_bundle_round_trip_and_corruption(void **state) {
    (void)state;
    wx_buf b;
    wx_buf_init(&b);
    assert_int_equal(wx_buf_add(&b, WX_ITEM_META, WX_RUN_IDLE, 0, "{\"id\":\"e\"}", 10), 0);
    assert_int_equal(wx_buf_add(&b, WX_ITEM_CSS, WX_RUN_START, 0, "p{}", 3), 0);
    assert_int_equal(wx_buf_add(&b, WX_ITEM_JS, WX_RUN_END, 0, "x=1", 3), 0);
    assert_int_equal(wx_buf_add(&b, (wx_item_kind)9, WX_RUN_END, 0, "x", 1), -1);
    size_t n = 0;
    uint8_t *p = wx_buf_take(&b, &n);
    assert_non_null(p);
    wx_item it[8];
    size_t c = 0;
    assert_int_equal(wx_bundle_decode(p, n, it, 8, &c), 0);
    assert_int_equal(c, 3);
    assert_int_equal(it[2].kind, WX_ITEM_JS);
    assert_int_equal(it[2].run_at, WX_RUN_END);
    assert_memory_equal(it[1].data, "p{}", 3);
    /* every truncation is refused whole */
    for (size_t k = 0; k < n; ++k) assert_int_equal(wx_bundle_decode(p, k, it, 8, &c), -1);
    /* trailing garbage, a bad kind, too small an item array */
    uint8_t *q = malloc(n + 1);
    memcpy(q, p, n);
    q[n] = 0;
    assert_int_equal(wx_bundle_decode(q, n + 1, it, 8, &c), -1);
    assert_int_equal(wx_bundle_decode(p, n, it, 2, &c), -1);
    memcpy(q, p, n);
    q[8] = 7;                                   /* first item's kind */
    assert_int_equal(wx_bundle_decode(q, n, it, 8, &c), -1);
    free(q);
    free(p);
    /* a JS item without its META is refused */
    wx_buf_init(&b);
    assert_int_equal(wx_buf_add(&b, WX_ITEM_JS, WX_RUN_END, 3, "x", 1), 0);
    p = wx_buf_take(&b, &n);
    assert_int_equal(wx_bundle_decode(p, n, it, 8, &c), -1);
    free(p);
    wx_buf_free(&b);
}

static void test_js_world_program(void **state) {
    (void)state;
    wx_item meta = { WX_ITEM_META, WX_RUN_IDLE, 0, "{\"id\":\"e\"}", 10 };
    wx_item js = { WX_ITEM_JS, WX_RUN_IDLE, 0, "a++", 3 };
    size_t n = 0;
    char *src = wx_js_world(&meta, "__fx0123", &n);
    assert_non_null(src);
    assert_int_equal(n, strlen(src));
    assert_true(strncmp(src, "(function(){var P=__page,ch=null;ch=P.__fx0123;delete P.__fx0123;", 65) == 0);
    free(src);
    src = wx_js_world(&meta, NULL, &n);      /* no channel */
    assert_non_null(src);
    assert_null(strstr(src, "ch=P."));
    free(src);
    assert_null(wx_js_world(&meta, "bad name;", &n));   /* only an identifier */
    assert_null(wx_js_world(&js, NULL, &n));
    assert_null(wx_js_world(NULL, NULL, &n));
}

static void test_manifest_background(void **state) {
    (void)state;
    static const char A[] = "{\"manifest_version\":2,\"name\":\"n\",\"version\":\"1\","
        "\"background\":{\"scripts\":[\"/lib.js\",\"./bg.js\"]}}";
    static const char B[] = "{\"manifest_version\":3,\"name\":\"n\",\"version\":\"1\","
        "\"background\":{\"service_worker\":\"sw.js\"}}";
    static const char C[] = "{\"manifest_version\":3,\"name\":\"n\",\"version\":\"1\","
        "\"background\":{\"service_worker\":\"sw.js\",\"type\":\"module\"}}";
    static const char D[] = "{\"manifest_version\":2,\"name\":\"n\",\"version\":\"1\","
        "\"background\":{\"scripts\":[\"ok.js\",\"../x.js\"]}}";
    wx_manifest m;
    assert_int_equal(wx_manifest_parse(A, sizeof A - 1, "d", &m), WX_OK);
    assert_int_equal(m.bg_scripts.n, 2);
    assert_string_equal(m.bg_scripts.v[0], "lib.js");
    assert_string_equal(m.bg_scripts.v[1], "bg.js");
    wx_manifest_free(&m);
    assert_int_equal(wx_manifest_parse(B, sizeof B - 1, "d", &m), WX_OK);
    assert_int_equal(m.bg_scripts.n, 1);
    assert_string_equal(m.bg_scripts.v[0], "sw.js");
    wx_manifest_free(&m);
    assert_int_equal(wx_manifest_parse(C, sizeof C - 1, "d", &m), WX_OK);   /* module: loaded by URL */
    assert_int_equal(m.bg_scripts.n, 1);
    assert_int_equal(m.bg_module, 1);
    wx_manifest_free(&m);
    assert_int_equal(wx_manifest_parse(D, sizeof D - 1, "d", &m), WX_OK);   /* an unsafe path: none */
    assert_int_equal(m.bg_scripts.n, 0);
    wx_manifest_free(&m);
    static const char E[] = "{\"manifest_version\":2,\"name\":\"n\",\"version\":\"1\",\"background\":{\"page\":\"/bg/b.html\"}}";
    static const char F[] = "{\"manifest_version\":2,\"name\":\"n\",\"version\":\"1\",\"background\":{\"page\":\"../b.html\"}}";
    assert_int_equal(wx_manifest_parse(E, sizeof E - 1, "d", &m), WX_OK);
    assert_string_equal(m.bg_page, "bg/b.html");
    assert_int_equal(m.bg_scripts.n, 0);
    wx_manifest_free(&m);
    assert_int_equal(wx_manifest_parse(F, sizeof F - 1, "d", &m), WX_OK);
    assert_null(m.bg_page);
    wx_manifest_free(&m);
}

static void test_program_takes_channel_first(void **state) {
    (void)state;
    wx_item it[3] = {
        { WX_ITEM_META, WX_RUN_IDLE, 0, "{\"id\":\"e\"}", 10 },
        { WX_ITEM_JS, WX_RUN_BG, 0, "self.x=1", 8 },
        { WX_ITEM_JS, WX_RUN_IDLE, 0, "a++", 3 },
    };
    size_t n = 0;
    char *src = wx_js_program_ch(it, 3, 0, WX_RUN_BG, "__fx0123", &n);
    assert_non_null(src);
    assert_true(strncmp(src, "(function(){var __freedomCh=__fx0123;delete __fx0123;", 53) == 0);
    assert_null(strstr(src, "self.x=1"));             /* each item runs after it, on its own */
    assert_non_null(strstr(src, ",__freedomCh,1)"));   /* background mode */
    free(src);
    assert_null(wx_js_program_ch(it, 3, 0, WX_RUN_IDLE, "__fx0123", &n));   /* content: wx_js_world */
    assert_null(wx_js_program_ch(it, 3, 0, WX_RUN_BG, "bad name;", &n));    /* only an identifier */
    assert_null(wx_js_program_ch(it, 3, 0, WX_RUN_PAGE, NULL, &n));         /* nothing at that phase */
    assert_null(wx_js_program_ch(it + 1, 2, 0, WX_RUN_BG, NULL, &n));       /* no META */
    src = wx_js_program_ch(it, 3, 0, WX_RUN_BG, NULL, &n);                  /* no channel */
    assert_true(strncmp(src, "(function(){var __freedomCh=null;var __freedomWx=", 49) == 0);
    free(src);
    uint8_t *b;
    wx_buf bb;
    wx_buf_init(&bb);
    assert_int_equal(wx_buf_add(&bb, WX_ITEM_META, WX_RUN_IDLE, 0, "{}", 2), 0);
    assert_int_equal(wx_buf_add(&bb, WX_ITEM_JS, WX_RUN_BG, 0, "x", 1), 0);
    size_t bl = 0;
    b = wx_buf_take(&bb, &bl);
    wx_item out[4];
    size_t cnt = 0;
    assert_int_equal(wx_bundle_decode(b, bl, out, 4, &cnt), 0);
    assert_int_equal(out[1].run_at, WX_RUN_BG);
    assert_true(wx_bundle_ext_mask(b, bl) == 1u);
    assert_true(wx_bundle_ext_mask(b, bl - 1) == 0u);   /* malformed: speaks for nobody */
    free(b);
    wx_buf_init(&bb);
    assert_int_equal(wx_buf_add(&bb, WX_ITEM_META, WX_RUN_IDLE, 0, "{}", 2), 0);
    assert_int_equal(wx_buf_add(&bb, WX_ITEM_JS, WX_RUN_IDLE, 3, "x", 1), 0);
    b = wx_buf_take(&bb, &bl);
    assert_true(wx_bundle_ext_mask(b, bl) == 1u);       /* code without a META speaks for nobody */
    free(b);
}

/* --- store + worker, end to end --- */

static char g_root[64];

static void put(const char *rel, const char *text) {
    char p[256];
    snprintf(p, sizeof p, "%s/%s", g_root, rel);
    FILE *f = fopen(p, "w");
    assert_non_null(f);
    fputs(text, f);
    fclose(f);
}

static int setup_store(void **state) {
    (void)state;
    strcpy(g_root, "/tmp/freedom-wx-XXXXXX");
    if (mkdtemp(g_root) == NULL) return -1;
    char p[256];
    snprintf(p, sizeof p, "%s/demo", g_root);            mkdir(p, 0700);
    snprintf(p, sizeof p, "%s/demo/_locales", g_root);   mkdir(p, 0700);
    snprintf(p, sizeof p, "%s/demo/_locales/en", g_root); mkdir(p, 0700);
    snprintf(p, sizeof p, "%s/broken", g_root);          mkdir(p, 0700);
    put("demo/manifest.json",
        "{\"manifest_version\":2,\"name\":\"__MSG_n__\",\"version\":\"1\",\"default_locale\":\"en\","
        "\"applications\":{\"gecko\":{\"id\":\"demo@t\"}},"
        "\"content_scripts\":["
        "{\"matches\":[\"https://a.test/*\"],\"js\":[\"early.js\"],\"run_at\":\"document_start\"},"
        "{\"matches\":[\"https://a.test/*\"],\"css\":[\"s.css\"],\"js\":[\"late.js\"]}]}");
    put("demo/_locales/en/messages.json",
        "{\"n\":{\"message\":\"Demo\"},\"hi\":{\"message\":\"hi $NAME$\","
        "\"placeholders\":{\"name\":{\"content\":\"$1\"}}}}");
    put("demo/early.js", "document.documentElement.setAttribute('data-early', (typeof browser) + '/' + (typeof window.chrome));");
    put("demo/s.css", "p.hide { display: none }");
    put("demo/late.js",
        "document.title = [browser.runtime.id, chrome.i18n.getMessage('hi', ['Ana']),"
        " document.getElementById('o').textContent,"
        " getComputedStyle(document.querySelector('p.hide')).display, browser.runtime.getManifest().name,"
        " browser.runtime.getURL('/x.png'), typeof __wx].join('|');");
    put("broken/manifest.json", "{ nope");
    return 0;
}

static int teardown_store(void **state) {
    (void)state;
    char cmd[128];
    snprintf(cmd, sizeof cmd, "rm -rf '%s'", g_root);
    return system(cmd) == 0 ? 0 : -1;
}

/* The bundle for url carries no item: absent, or empty (an extension that may inject later). */
static int no_scripts_for(const wxs_store *s, const char *url) {
    size_t n = 0, c = 9;
    wx_item it[4];
    uint8_t *b = wxs_bundle_for(s, url, 0, &n);
    int none = b == NULL || (wx_bundle_decode(b, n, it, 4, &c) == 0 && c == 0);
    free(b);
    return none;
}

static void test_store_loads_and_selects(void **state) {
    (void)state;
    wxs_store *s = wxs_load_root(g_root);
    assert_non_null(s);
    assert_int_equal(wxs_count(s), 1);                    /* the broken one is skipped */
    assert_string_equal(wxs_id(s, 0), "demo@t");
    assert_string_equal(wxs_name(s, 0), "Demo");
    assert_true(wxs_styles(s, "https://a.test/page", 0));
    assert_false(wxs_styles(s, "https://other.test/", 0));
    assert_false(wxs_styles(s, "https://a.test/page", 1));     /* not all_frames */
    assert_false(wxs_styles(NULL, "https://a.test/page", 0));
    size_t n = 0;
    assert_true(no_scripts_for(s, "https://other.test/"));
    uint8_t *b = NULL;
    b = wxs_bundle_for(s, "https://a.test/page", 0, &n);
    assert_non_null(b);
    wx_item it[16];
    size_t c = 0;
    assert_int_equal(wx_bundle_decode(b, n, it, 16, &c), 0);
    assert_int_equal(c, 4);                               /* META + early.js + s.css + late.js */
    free(b);
    wxs_free(s);
    wxs_free(NULL);
    s = wxs_load_root("/nonexistent/freedom-wx");
    assert_non_null(s);
    assert_int_equal(wxs_count(s), 0);
    wxs_free(s);
}

/* --- packages (.xpi / .crx), spec/webext.md section 8 --- */

typedef struct mz { uint8_t b[8192]; size_t n; uint8_t cd[4096]; size_t cdn; unsigned count; } mz;

static void mz16(uint8_t *p, unsigned v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
static void mz32(uint8_t *p, uint32_t v) { mz16(p, v & 0xffff); mz16(p + 2, v >> 16); }

static void mz_add(mz *z, const char *name, const char *text) {
    size_t nl = strlen(name), tl = strlen(text);
    uint32_t crc = (uint32_t)crc32(0L, (const Bytef *)text, (uInt)tl);
    uint8_t *h = z->b + z->n;
    memset(h, 0, 30);
    mz32(h, 0x04034b50); mz16(h + 4, 10); mz32(h + 14, crc); mz32(h + 18, (uint32_t)tl); mz32(h + 22, (uint32_t)tl);
    mz16(h + 26, (unsigned)nl);
    uint32_t off = (uint32_t)z->n;
    memcpy(h + 30, name, nl);
    memcpy(h + 30 + nl, text, tl);
    z->n += 30 + nl + tl;
    uint8_t *c = z->cd + z->cdn;
    memset(c, 0, 46);
    mz32(c, 0x02014b50); mz16(c + 4, 10); mz16(c + 6, 10); mz32(c + 16, crc);
    mz32(c + 20, (uint32_t)tl); mz32(c + 24, (uint32_t)tl); mz16(c + 28, (unsigned)nl); mz32(c + 42, off);
    memcpy(c + 46, name, nl);
    z->cdn += 46 + nl;
    z->count++;
}

static void mz_finish(mz *z) {
    uint32_t cdo = (uint32_t)z->n;
    memcpy(z->b + z->n, z->cd, z->cdn);
    z->n += z->cdn;
    uint8_t *e = z->b + z->n;
    memset(e, 0, 22);
    mz32(e, 0x06054b50); mz16(e + 8, z->count); mz16(e + 10, z->count);
    mz32(e + 12, (uint32_t)z->cdn); mz32(e + 16, cdo);
    z->n += 22;
}

static void write_bytes(const char *dir, const char *name, const void *pre, size_t pl, const void *d, size_t n) {
    char p[256];
    snprintf(p, sizeof p, "%s/%s", dir, name);
    FILE *f = fopen(p, "wb");
    assert_non_null(f);
    if (pl) fwrite(pre, 1, pl, f);
    fwrite(d, 1, n, f);
    fclose(f);
}

static void test_store_loads_packages(void **state) {
    (void)state;
    char root[64];
    strcpy(root, "/tmp/freedom-wxp-XXXXXX");
    assert_non_null(mkdtemp(root));
    mz x = {0};
    mz_add(&x, "manifest.json",
           "{\"manifest_version\":2,\"name\":\"Packed\",\"version\":\"1\","
           "\"browser_specific_settings\":{\"gecko\":{\"id\":\"pkg@t\"}},"
           "\"content_scripts\":[{\"matches\":[\"https://a.test/*\"],\"css\":[\"css/p.css\"],\"js\":[\"p.js\"]},"
           "{\"matches\":[\"https://a.test/*\"],\"js\":[\"../escape.js\"]}]}");
    mz_add(&x, "css/p.css", "p { color: red }");
    mz_add(&x, "p.js", "document.title = 'packed';");
    mz_add(&x, "META-INF/mozilla.rsa", "signature bytes");
    mz_finish(&x);
    write_bytes(root, "packed.xpi", NULL, 0, x.b, x.n);
    mz c = {0};
    mz_add(&c, "manifest.json",
           "{\"manifest_version\":3,\"name\":\"Chromey\",\"version\":\"2\","
           "\"content_scripts\":[{\"matches\":[\"https://b.test/*\"],\"js\":[\"c.js\"]}]}");
    mz_add(&c, "c.js", "void 0;");
    mz_finish(&c);
    uint8_t crx[16] = { 'C', 'r', '2', '4' };
    mz32(crx + 4, 3); mz32(crx + 8, 4); memcpy(crx + 12, "HDR!", 4);
    write_bytes(root, "chromey.crx", crx, sizeof crx, c.b, c.n);
    write_bytes(root, "junk.xpi", NULL, 0, "PK not a zip", 12);
    wxs_store *s = wxs_load_root(root);
    assert_non_null(s);
    assert_int_equal(wxs_count(s), 2);                    /* junk.xpi is skipped */
    assert_string_equal(wxs_id(s, 0), "chromey");         /* fallback id: the name without suffix */
    assert_string_equal(wxs_id(s, 1), "pkg@t");
    assert_true(wxs_styles(s, "https://a.test/x", 0));
    size_t n = 0;
    uint8_t *b = wxs_bundle_for(s, "https://a.test/x", 0, &n);
    assert_non_null(b);
    wx_item it[16];
    size_t k = 0;
    assert_int_equal(wx_bundle_decode(b, n, it, 16, &k), 0);
    assert_int_equal(k, 3);                               /* META + p.css + p.js; the escaping script is off */
    int saw_css = 0;
    for (size_t i = 0; i < k; ++i)
        if (it[i].kind == WX_ITEM_CSS && it[i].len == 16 && memcmp(it[i].data, "p { color: red }", 16) == 0) saw_css = 1;
    assert_true(saw_css);
    free(b);
    wxs_free(s);
    char cmd[128];
    snprintf(cmd, sizeof cmd, "rm -rf '%s'", root);
    assert_int_equal(system(cmd), 0);
}

/* modifyHeaders needs host access to the request and to its initiator (spec/dnr.md 2b). */
static void test_store_modify_headers(void **state) {
    (void)state;
    char root[64];
    strcpy(root, "/tmp/freedom-wxh-XXXXXX");
    assert_non_null(mkdtemp(root));
    mz x = {0};
    mz_add(&x, "manifest.json",
           "{\"manifest_version\":3,\"name\":\"Hdr\",\"version\":\"1\",\"permissions\":[\"declarativeNetRequest\"],"
           "\"host_permissions\":[\"https://*.mine.test/*\"],"
           "\"declarative_net_request\":{\"rule_resources\":[{\"id\":\"a\",\"enabled\":true,\"path\":\"r.json\"}]}}");
    mz_add(&x, "r.json",
           "[{\"id\":1,\"action\":{\"type\":\"modifyHeaders\",\"requestHeaders\":[{\"header\":\"X-D\",\"operation\":\"set\","
           "\"value\":\"1\"}],\"responseHeaders\":[{\"header\":\"Server\",\"operation\":\"remove\"}]},"
           "\"condition\":{\"resourceTypes\":[\"main_frame\",\"xmlhttprequest\"]}}]");
    mz_finish(&x);
    write_bytes(root, "hdr.zip", NULL, 0, x.b, x.n);
    wxs_store *s = wxs_load_root(root);
    assert_non_null(s);
    char b[256];
    wxs_hdr_ask doc = { s, NULL, RQM_DOCUMENT }, own = { s, "https://a.mine.test/", RQM_FETCH },
                far = { s, "https://other.test/", RQM_FETCH }, none = { NULL, NULL, RQM_DOCUMENT };
    assert_int_equal(wxs_request_headers(&doc, "https://a.mine.test/", "GET", NULL, b, sizeof b), 8);
    assert_string_equal(b, "=x-d: 1\n");
    assert_int_equal(wxs_request_headers(&own, "https://b.mine.test/", "GET", NULL, b, sizeof b), 8);
    assert_int_equal(wxs_request_headers(&far, "https://b.mine.test/", "GET", NULL, b, sizeof b), 0);
    assert_int_equal(wxs_request_headers(&doc, "https://other.test/", "GET", NULL, b, sizeof b), 0);
    assert_int_equal(wxs_request_headers(&none, "https://a.mine.test/", "GET", NULL, b, sizeof b), 0);
    char *r = wxs_response_headers(&own, "https://b.mine.test/", "GET", "server: x\nage: 1\n");
    assert_string_equal(r, "age: 1\n");
    free(r);
    assert_null(wxs_response_headers(&far, "https://b.mine.test/", "GET", "server: x\n"));
    wxs_free(s);
    char cmd[128];
    snprintf(cmd, sizeof cmd, "rm -rf '%s'", root);
    assert_int_equal(system(cmd), 0);
}

/* declarativeNetRequest (spec/dnr.md): enabled rulesets of an extension with the permission. */
static void test_store_network_rules(void **state) {
    (void)state;
    char root[64];
    strcpy(root, "/tmp/freedom-wxn-XXXXXX");
    assert_non_null(mkdtemp(root));
    mz x = {0};
    mz_add(&x, "manifest.json",
           "{\"manifest_version\":3,\"name\":\"Blocker\",\"version\":\"1\",\"permissions\":[\"declarativeNetRequest\"],"
           "\"declarative_net_request\":{\"rule_resources\":["
           "{\"id\":\"a\",\"enabled\":true,\"path\":\"/rules/a.json\"},"
           "{\"id\":\"b\",\"enabled\":false,\"path\":\"/rules/b.json\"}]}}");
    mz_add(&x, "rules/a.json",
           "[{\"id\":1,\"action\":{\"type\":\"block\"},\"condition\":{\"urlFilter\":\"||ads.test^\"}},"
           " {\"id\":2,\"action\":{\"type\":\"redirect\",\"redirect\":{\"extensionPath\":\"/war/noop.js\"}},"
           "  \"condition\":{\"urlFilter\":\"/lib.js\",\"resourceTypes\":[\"script\"]}}]");
    mz_add(&x, "rules/b.json",
           "[{\"id\":9,\"action\":{\"type\":\"block\"},\"condition\":{\"urlFilter\":\"||off.test^\"}}]");
    mz_add(&x, "war/noop.js", "(function(){})();");
    mz_add(&x, "war/dyn.js", "dyn();");
    mz_finish(&x);
    write_bytes(root, "blocker.zip", NULL, 0, x.b, x.n);
    mz y = {0};       /* the same rules without the permission: ignored */
    mz_add(&y, "manifest.json",
           "{\"manifest_version\":3,\"name\":\"NoPerm\",\"version\":\"1\","
           "\"declarative_net_request\":{\"rule_resources\":[{\"id\":\"a\",\"enabled\":true,\"path\":\"r.json\"}]}}");
    mz_add(&y, "r.json", "[{\"id\":1,\"action\":{\"type\":\"block\"},\"condition\":{\"urlFilter\":\"||noperm.test^\"}}]");
    mz_finish(&y);
    write_bytes(root, "noperm.zip", NULL, 0, y.b, y.n);
    wxs_store *s = wxs_load_root(root);
    assert_non_null(s);
    assert_int_equal(wxs_count(s), 2);
    assert_int_equal(wxs_net_rule_count(s), 2);
    const char *page = "https://news.test/";
    assert_int_equal(wxs_net_decide(s, "https://x.ads.test/a.png", page, RQM_IMAGE, NULL).verdict, DNR_BLOCK);
    assert_int_equal(wxs_net_decide(s, "https://x.ads.test/", NULL, RQM_DOCUMENT, NULL).verdict, DNR_PASS);
    assert_int_equal(wxs_net_decide(s, "https://off.test/a.png", page, RQM_IMAGE, NULL).verdict, DNR_PASS);
    assert_int_equal(wxs_net_decide(s, "https://noperm.test/a.png", page, RQM_IMAGE, NULL).verdict, DNR_PASS);
    dnr_result r = wxs_net_decide(s, "https://cdn.test/lib.js", page, RQM_SCRIPT, NULL);
    assert_int_equal(r.verdict, DNR_REDIRECT);
    size_t n = 0;
    const char *body = wxs_redirect_body(s, r.ext, r.path, &n);
    assert_non_null(body);
    assert_int_equal(n, 17);
    assert_memory_equal(body, "(function(){})();", 17);
    assert_null(wxs_redirect_body(s, r.ext, "war/other.js", &n));
    assert_int_equal(wxs_net_decide(NULL, "https://x.ads.test/", page, RQM_IMAGE, NULL).verdict, DNR_PASS);

    /* run time (spec/dnr.md 1b): b on, a off, plus a dynamic block and a dynamic redirect */
    static const char ids[] = "[\"b\"]";
    static const char rules[] =
        "[{\"id\":5,\"action\":{\"type\":\"block\"},\"condition\":{\"urlFilter\":\"||dyn.test^\"}},"
        " {\"id\":6,\"action\":{\"type\":\"redirect\",\"redirect\":{\"extensionPath\":\"/war/dyn.js\"}},"
        "  \"condition\":{\"urlFilter\":\"/w.js\",\"resourceTypes\":[\"script\"]}}]";
    assert_int_equal(wxs_set_net(s, 0, "[\"zz\"]", 6, "[]", 2), -1);   /* undeclared ruleset */
    assert_int_equal(wxs_net_decide(s, "https://x.ads.test/a.png", page, RQM_IMAGE, NULL).verdict, DNR_BLOCK);
    assert_int_equal(wxs_set_net(s, 0, ids, sizeof ids - 1, rules, sizeof rules - 1), 0);
    assert_int_equal(wxs_net_decide(s, "https://x.ads.test/a.png", page, RQM_IMAGE, NULL).verdict, DNR_PASS);
    assert_int_equal(wxs_net_decide(s, "https://off.test/a.png", page, RQM_IMAGE, NULL).verdict, DNR_BLOCK);
    assert_int_equal(wxs_net_decide(s, "https://a.dyn.test/p", page, RQM_IMAGE, NULL).verdict, DNR_BLOCK);
    r = wxs_net_decide(s, "https://cdn.test/w.js", page, RQM_SCRIPT, NULL);
    assert_int_equal(r.verdict, DNR_REDIRECT);
    body = wxs_redirect_body(s, r.ext, r.path, &n);
    assert_non_null(body);
    assert_memory_equal(body, "dyn();", 6);
    assert_non_null(wxs_redirect_body(s, 0, "war/noop.js", &n));       /* never dropped */
    assert_int_equal(wxs_net_rule_count(s), 3);
    /* the extension without the permission gets nothing */
    assert_int_equal(wxs_set_net(s, 1, "[]", 2, rules, sizeof rules - 1), 0);
    assert_int_equal(wxs_net_rule_count(s), 3);
    /* back to nothing at all */
    assert_int_equal(wxs_set_net(s, 0, "[]", 2, "[]", 2), 0);
    assert_int_equal(wxs_net_rule_count(s), 0);
    assert_int_equal(wxs_net_decide(s, "https://off.test/a.png", page, RQM_IMAGE, NULL).verdict, DNR_PASS);
    wxs_free(s);
    char cmd[128];
    snprintf(cmd, sizeof cmd, "rm -rf '%s'", root);
    assert_int_equal(system(cmd), 0);
}

static const char PAGE[] = "<title>T</title><p id=o>none</p><p class=hide>h</p>"
                           "<script>document.getElementById('o').textContent = String(document.documentElement.getAttribute('data-early'));</script>";

static void test_worker_injects_css_and_js(void **state) {
    (void)state;
    wxs_store *s = wxs_load_root(g_root);
    size_t n = 0;
    uint8_t *b = wxs_bundle_for(s, "https://a.test/page", 0, &n);
    assert_non_null(b);
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    tab_set_extensions(t, b, n);
    assert_int_equal(tab_load_full(t, PAGE, sizeof PAGE - 1, "https://a.test/page", 1, 0, 0, &p), TAB_OK);
    assert_non_null(p.title);
    assert_string_equal(p.title,
        "demo@t|hi Ana|object/object|none|Demo|moz-extension://demo@t/x.png|undefined");
    tab_page_free(&p);

    /* Page JS off (as Firefox with javascript.enabled=false): the PAGE's script does not run, the
     * user's extension still does */
    tab_set_extensions(t, b, n);
    assert_int_equal(tab_load_full(t, PAGE, sizeof PAGE - 1, "https://a.test/page", 0, 0, 0, &p), TAB_OK);
    assert_non_null(strstr(p.title, "demo@t|hi Ana|none|"));
    tab_page_free(&p);

    /* a corrupt bundle is ignored whole; the page still loads */
    b[5] ^= 0x7f;
    tab_set_extensions(t, b, n);
    assert_int_equal(tab_load_full(t, PAGE, sizeof PAGE - 1, "https://a.test/page", 1, 0, 0, &p), TAB_OK);
    assert_string_equal(p.title, "T");
    tab_page_free(&p);
    tab_close(t);
    free(b);
    wxs_free(s);
}

/* One injection into t; the "I" answer it gives (static), "" when none. */
static const char *inject_say(tab *t, const char *msg, int *injected) {
    static char buf[512];
    tab_page p;
    memset(&p, 0, sizeof p);
    buf[0] = '\0';
    assert_int_equal(tab_ws_event(t, 3, TAB_WSE_EXT_MSG, 0, msg, strlen(msg), &p), TAB_OK);
    for (size_t i = 0; i < p.nws; ++i)
        if (p.ws[i].kind == TAB_WS_EXT_MSG) {
            assert_int_equal(p.ws[i].id, 3);
            *injected = p.ws[i].injected;
            snprintf(buf + strlen(buf), sizeof buf - strlen(buf), "%s%s", buf[0] ? "|" : "", p.ws[i].data);
        }
    tab_page_free(&p);
    return buf;
}

/* executeScript in a page where the extension has no content script (spec/ext_inject.md). */
static void test_worker_inject_answers(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    int in = 0;
    assert_int_equal(tab_open(&t), TAB_OK);
    static const char DOC[] = "<title>Hello</title><p>x</p><script>var pageVar=41;"
                              "window.setTimeout=1;Array.prototype.map=1;Document.prototype.querySelector=null;</script>";
    size_t bl = 0;
    uint8_t *b = wx_empty_bundle(&bl);   /* what a store with an extension that injects sends */
    assert_int_equal(wx_bundle_ext_mask(b, bl), 0);
    tab_set_extensions(t, b, bl);
    free(b);
    assert_int_equal(tab_load_full(t, DOC, sizeof DOC - 1, "https://a.test/page", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
#define META ",\"meta\":\"{\\\"id\\\":\\\"x@y\\\",\\\"manifest\\\":{\\\"manifest_version\\\":3},\\\"messages\\\":{}}\"}"
#define ISO(id, code) "i\t" id "\t{\"css\":0,\"remove\":false,\"main\":false,\"code\":\"" code "\"" META
#define MAINW(id, code) "i\t" id "\t{\"css\":0,\"remove\":false,\"main\":true,\"code\":\"" code "\"" META
    assert_string_equal(inject_say(t, ISO("7", "document.title+typeof pageVar+chrome.runtime.id"), &in), "I\t7\t1\"Helloundefinedx@y\"");
    assert_int_equal(in, 1);
    /* the page's overrides are not the extension's (js_world_prepare) */
    assert_string_equal(inject_say(t, ISO("7", "[typeof setTimeout,document.querySelector('p').textContent,typeof [].map,wrappedJSObject.pageVar]"), &in),
                        "I\t7\t1[\"function\",\"x\",\"function\",41]");
    assert_string_equal(inject_say(t, ISO("8", "(async function(a){return [a,await 2];}).apply(null,[1]);\\n;\\n"), &in), "I\t8\t1[1,2]");
    assert_true(strncmp(inject_say(t, ISO("9", "throw new Error('boom')"), &in), "I\t9\t0\"boom\"", 10) == 0);
    assert_true(strncmp(inject_say(t, ISO("10", "var a={};a.a=a;a"), &in), "I\t10\t0", 6) == 0);   /* a cycle */
    assert_string_equal(inject_say(t, ISO("11", "undefined"), &in), "I\t11\t1null");
    /* the page's own world: its variables, no extension API, no channel left behind */
    assert_string_equal(inject_say(t, MAINW("12", "[pageVar+1,typeof chrome,Object.getOwnPropertyNames(globalThis).filter(function(k){return k.indexOf('__fx')===0;}).length]"), &in),
                        "I\t12\t1[42,\"undefined\",0]");
    /* and it can speak from here on */
    assert_true(strstr(inject_say(t, ISO("13", "chrome.runtime.sendMessage('hi');1"), &in), "\t\"hi\"") != NULL);
    assert_int_equal(in, 1);
    /* the grant ends with the document */
    assert_int_equal(tab_load_full(t, DOC, sizeof DOC - 1, "https://b.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    assert_string_equal(inject_say(t, "t\t5\t1", &in), "");
    assert_string_equal(inject_say(t, "i\t0\t{broken", &in), "");
    assert_string_equal(inject_say(t, "i\t4\t{broken", &in), "I\t4\t0\"the script could not run in this page\"");
    tab_close(t);
}

/* insertCSS({origin:'USER'}) reaches the worker as "i\t0\t{"css":2,...}" from the parent: its
 * !important beats the page's, and the page can neither spell the origin nor spell it in a
 * message of another kind (spec/js_adopt.md 6, spec/ext_inject.md). */
static void test_worker_user_origin_css(void **state) {
    (void)state;
    wxs_store *s = wxs_load_root(g_root);
    size_t n = 0;
    uint8_t *b = wxs_bundle_for(s, "https://a.test/page", 0, &n);
    assert_non_null(b);
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    tab_set_extensions(t, b, n);
    static const char DOC[] = "<title>U</title><style>#i{display:block !important;color:#00aa00 !important}</style>"
        "<p id=o>o</p><p class=hide>h</p><div id=i>ad</div><div id=k>k</div><script>"
        "var f=new CSSStyleSheet();f.replaceSync('@\\uFFFFuser{#k{display:none !important}}');"
        "document.adoptedStyleSheets=[f];</script>";
    assert_int_equal(tab_load_full(t, DOC, sizeof DOC - 1, "https://a.test/page", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    static const char Q[] = "getComputedStyle(document.getElementById('i')).display+'/'+"
                            "getComputedStyle(document.getElementById('k')).display";
    tab_eval_result r;
    assert_int_equal(tab_eval(t, Q, sizeof Q - 1, &r), TAB_OK);
    assert_string_equal(r.value, "block/block");          /* the forged wrapper is page CSS */
    tab_eval_result_free(&r);
    static const char FOREIGN[] = "c\t0\t{\"css\":2,\"code\":\"#i{display:none !important}\"}";
    static const char ADD[] = "i\t0\t{\"css\":2,\"remove\":false,\"code\":\"#i{display:none !important}\"}";
    static const char DEL[] = "i\t0\t{\"css\":2,\"remove\":true,\"code\":\"#i{display:none !important}\"}";
    memset(&p, 0, sizeof p);
    assert_int_equal(tab_ws_event(t, 0, TAB_WSE_EXT_MSG, 0, FOREIGN, sizeof FOREIGN - 1, &p), TAB_OK);
    tab_page_free(&p);
    assert_int_equal(tab_eval(t, Q, sizeof Q - 1, &r), TAB_OK);
    assert_string_equal(r.value, "block/block");          /* not an injection */
    tab_eval_result_free(&r);
    memset(&p, 0, sizeof p);
    assert_int_equal(tab_ws_event(t, 0, TAB_WSE_EXT_MSG, 0, ADD, sizeof ADD - 1, &p), TAB_OK);
    tab_page_free(&p);
    assert_int_equal(tab_eval(t, Q, sizeof Q - 1, &r), TAB_OK);
    assert_string_equal(r.value, "none/block");
    tab_eval_result_free(&r);
    memset(&p, 0, sizeof p);
    assert_int_equal(tab_ws_event(t, 0, TAB_WSE_EXT_MSG, 0, DEL, sizeof DEL - 1, &p), TAB_OK);
    tab_page_free(&p);
    assert_int_equal(tab_eval(t, Q, sizeof Q - 1, &r), TAB_OK);
    assert_string_equal(r.value, "block/block");
    tab_eval_result_free(&r);
    tab_close(t);
    free(b);
    wxs_free(s);
}

/* --- extension pages: popup and options (spec/ext_pages.md) --- */

static void wfile(const char *dir, const char *rel, const char *text);

static void test_manifest_pages(void **state) {
    (void)state;
    static const char A[] = "{\"manifest_version\":3,\"name\":\"n\",\"version\":\"1\","
        "\"action\":{\"default_popup\":\"/ui/p.html\"},\"options_ui\":{\"page\":\"o.html\"},\"options_page\":\"old.html\"}";
    static const char B[] = "{\"manifest_version\":2,\"name\":\"n\",\"version\":\"1\","
        "\"browser_action\":{\"default_popup\":\"../x.html\"},\"options_page\":\"old.html\"}";
    static const char C[] = "{\"manifest_version\":2,\"name\":\"n\",\"version\":\"1\","
        "\"page_action\":{\"default_popup\":\"pa.html\"}}";
    wx_manifest m;
    assert_int_equal(wx_manifest_parse(A, sizeof A - 1, "d", &m), WX_OK);
    assert_string_equal(m.popup, "ui/p.html");
    assert_string_equal(m.options, "o.html");
    wx_manifest_free(&m);
    assert_int_equal(wx_manifest_parse(B, sizeof B - 1, "d", &m), WX_OK);   /* unsafe popup: dropped */
    assert_null(m.popup);
    assert_string_equal(m.options, "old.html");
    wx_manifest_free(&m);
    assert_int_equal(wx_manifest_parse(C, sizeof C - 1, "d", &m), WX_OK);
    assert_string_equal(m.popup, "pa.html");
    assert_null(m.options);
    wx_manifest_free(&m);
}

static void test_ext_url(void **state) {
    (void)state;
    char id[128], path[300];
    assert_int_equal(wx_ext_url("moz-extension://a@b.c/ui/p.html?x=1#f", id, sizeof id, path, sizeof path), 0);
    assert_string_equal(id, "a@b.c");
    assert_string_equal(path, "ui/p.html");
    assert_int_equal(wx_ext_url("chrome-extension://abc/p.html", id, sizeof id, path, sizeof path), 0);
    assert_string_equal(id, "abc");
    char full[64];
    assert_int_equal(wx_ext_canonical("chrome-extension://abc/p.html?a=1#t/x", full, sizeof full), 0);
    assert_string_equal(full, "moz-extension://abc/p.html?a=1#t/x");
    assert_int_equal(wx_ext_canonical("moz-extension://abc/p.html#a b", full, sizeof full), -1);
    assert_string_equal(full, "");
    assert_int_equal(wx_ext_canonical("https://abc/p.html", full, sizeof full), -1);
    assert_int_equal(wx_ext_canonical("moz-extension://abc/p.html", full, 20), -1);
    assert_int_equal(wx_ext_url("moz-extension://a/../x", id, sizeof id, path, sizeof path), -1);
    assert_int_equal(wx_ext_url("moz-extension://a/", id, sizeof id, path, sizeof path), -1);
    assert_int_equal(wx_ext_url("moz-extension://a b/p", id, sizeof id, path, sizeof path), -1);
    assert_int_equal(wx_ext_url("https://a/p.html", id, sizeof id, path, sizeof path), -1);
    assert_int_equal(wx_ext_url(NULL, id, sizeof id, path, sizeof path), -1);
    assert_int_equal(wx_ext_url("moz-extension://a/p.html", id, 1, path, sizeof path), -1);
}

static wxs_store *g_pstore;
static size_t g_pext;

static int page_fetch(void *ctx, const char *method, const char *url, const char *body, size_t body_len,
                      int *st, char **out, size_t *ol, char **ct) {
    (void)ctx; (void)method; (void)body; (void)body_len;
    const char *mime = NULL;
    char *b = wxs_page_read(g_pstore, "moz-extension://pg@t/p.html", url, ol, &mime);
    if (b == NULL) return -1;
    *st = 200;
    *out = b;
    *ct = strdup(mime);
    return 0;
}

static void test_ext_page_worker(void **state) {
    (void)state;
    char root[64] = "/tmp/freedom-wxp-XXXXXX";
    assert_non_null(mkdtemp(root));
    char d[128];
    snprintf(d, sizeof d, "%s/pg", root);
    mkdir(d, 0700);
    wfile(d, "manifest.json", "{\"manifest_version\":3,\"name\":\"P\",\"version\":\"1\","
          "\"browser_specific_settings\":{\"gecko\":{\"id\":\"pg@t\"}},\"permissions\":[\"storage\"],"
          "\"action\":{\"default_popup\":\"p.html\"}}");
    wfile(d, "p.html", "<!doctype html><title>x</title><p id=o>?</p><script src=\"p.js\"></script>");
    wfile(d, "p.js", "document.getElementById('o').textContent=typeof chrome.tabs.query+'/'+typeof browser.runtime.connect;"
                     "document.title='ran';chrome.runtime.sendMessage({hi:1});");
    snprintf(d, sizeof d, "%s/other", root);
    mkdir(d, 0700);
    wfile(d, "manifest.json", "{\"manifest_version\":3,\"name\":\"O\",\"version\":\"1\","
          "\"browser_specific_settings\":{\"gecko\":{\"id\":\"o@t\"}}}");
    wfile(d, "secret.js", "1");
    wxs_store *s = wxs_load_root(root);
    assert_int_equal(wxs_count(s), 2);
    g_pstore = s;
    g_pext = wxs_ext_index(s, "pg@t");
    assert_true(g_pext < 2);
    assert_int_equal(wxs_ext_index(s, "nope@t"), (size_t)-1);
    assert_string_equal(wxs_popup(s, g_pext), "p.html");
    assert_true(wxs_ext_applies(s, g_pext, "moz-extension://pg@t/p.html", 0));       /* its page speaks for it */
    assert_false(wxs_ext_applies(s, 1 - g_pext, "moz-extension://pg@t/p.html", 0));  /* not for another */
    /* the parent's rule: an extension page reads its OWN package, nothing else */
    const char *mime = NULL;
    size_t n = 0;
    char *b = wxs_page_read(s, "moz-extension://pg@t/p.html", "moz-extension://pg@t/p.js", &n, &mime);
    assert_non_null(b);
    assert_string_equal(mime, "text/javascript");
    free(b);
    assert_null(wxs_page_read(s, "moz-extension://pg@t/p.html", "moz-extension://o@t/secret.js", &n, &mime));
    assert_null(wxs_page_read(s, "moz-extension://pg@t/p.html", "https://x.test/", &n, &mime));
    assert_null(wxs_page_read(s, "https://web.test/", "moz-extension://pg@t/p.js", &n, &mime));
    assert_null(wxs_page_read(s, "moz-extension://pg@t/p.html", "moz-extension://pg@t/missing.js", &n, &mime));

    size_t hl = 0, bl = 0;
    char *html = wxs_read(s, g_pext, "p.html", &hl);
    uint8_t *bun = wxs_page_bundle(s, g_pext, 0, &bl);
    assert_non_null(html);
    assert_non_null(bun);
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_extensions(t, bun, bl);
    tab_set_net_allowed(t, 1);
    tab_set_fetcher(t, page_fetch, NULL);
    tab_page p;
    assert_int_equal(tab_load_full(t, html, hl, "moz-extension://pg@t/p.html", 1, 0, 0, &p), TAB_OK);
    assert_string_equal(p.title, "ran");
    size_t nm = 0;
    for (size_t i = 0; i < p.nws; ++i)
        if (p.ws[i].kind == TAB_WS_EXT_MSG && strncmp(p.ws[i].data, "m\t", 2) == 0) ++nm;
    assert_int_equal(nm, 1);   /* runtime.sendMessage leaves as a window's message to the background */
    tab_page_free(&p);
    static const char Q[] = "document.getElementById('o').textContent";
    tab_eval_result r;
    assert_int_equal(tab_eval(t, Q, sizeof Q - 1, &r), TAB_OK);
    assert_string_equal(r.value, "function/function");
    tab_eval_result_free(&r);
    /* extension.getViews: the same page is the popup in the action's panel, and a tab otherwise */
    static const char V[] = "['popup','tab',''].map(function(t){"
                            "return chrome.extension.getViews(t?{type:t}:undefined).length;}).join()";
    assert_int_equal(tab_eval(t, V, sizeof V - 1, &r), TAB_OK);
    assert_string_equal(r.value, "0,1,1");
    tab_eval_result_free(&r);
    free(bun);
    bun = wxs_page_bundle(s, g_pext, 1, &bl);
    tab_set_extensions(t, bun, bl);
    assert_int_equal(tab_load_full(t, html, hl, "moz-extension://pg@t/p.html", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    assert_int_equal(tab_eval(t, V, sizeof V - 1, &r), TAB_OK);
    assert_string_equal(r.value, "1,0,1");
    tab_eval_result_free(&r);
    tab_close(t);
    free(html);
    free(bun);
    wxs_free(s);
}

/* --- background + runtime messaging, two real workers (spec/ext_background.md) --- */

static void wfile(const char *dir, const char *rel, const char *text) {
    char p[256];
    snprintf(p, sizeof p, "%s/%s", dir, rel);
    FILE *f = fopen(p, "w");
    assert_non_null(f);
    fputs(text, f);
    fclose(f);
}

/* Routes every extension message of `pg` (from window uid 7 when !from_bg) through the router
 * and delivers the results, until nothing moves; the last title of tab t lands in g_title. */
static char g_title[512];

static void pump(xm_router *x, tab *t, tab *bg, tab_page *pg, int from_bg, int depth) {
    if (depth > 8) return;
    xm_sender snd = { 7, 7, "https://m.test/p", "https://m.test/p", 0 };
    for (size_t i = 0; i < pg->nws; ++i) {
        if (pg->ws[i].kind != TAB_WS_EXT_MSG) continue;
        xm_delivery d;
        int ok = from_bg ? xm_from_bg(x, (uint16_t)pg->ws[i].id, pg->ws[i].data, pg->ws[i].len, &d)
                         : xm_from_window(x, &snd, (uint16_t)pg->ws[i].id, pg->ws[i].data, pg->ws[i].len, &d);
        if (!ok) continue;
        tab_page q;
        tab *dst = d.to_bg ? bg : t;
        assert_int_equal(tab_ws_event(dst, d.ext, TAB_WSE_EXT_MSG, 0, d.data, d.len, &q), TAB_OK);
        xm_delivery_free(&d);
        if (dst == t && q.title != NULL) snprintf(g_title, sizeof g_title, "%s", q.title);
        pump(x, t, bg, &q, dst == bg, depth + 1);
        tab_page_free(&q);
    }
}

static void test_background_messaging(void **state) {
    (void)state;
    char root[64] = "/tmp/freedom-wxm-XXXXXX";
    assert_non_null(mkdtemp(root));
    char d[128];
    snprintf(d, sizeof d, "%s/msg", root);
    mkdir(d, 0700);
    wfile(d, "manifest.json", "{\"manifest_version\":2,\"name\":\"M\",\"version\":\"1\","
          "\"applications\":{\"gecko\":{\"id\":\"msg@t\"}},\"background\":{\"scripts\":[\"bg.js\"]},"
          "\"content_scripts\":[{\"matches\":[\"https://m.test/*\"],\"js\":[\"cs.js\"]}]}");
    wfile(d, "bg.js",
          "var n=0;browser.runtime.onMessage.addListener(function(m,s,reply){"
          "if(m.op==='add'){n+=m.v;reply({sum:n,url:s.url,tab:s.tab.id,id:s.id});return;}"
          "if(m.op==='later'){setTimeout(function(){reply('late:'+n);},30);return true;}"
          "if(m.op==='async')return Promise.resolve('p'+n);"
          "if(m.op==='orig'){(self.origs=self.origs||[]).push(String(s.origin)+'/'+(s.tab===undefined));return;}"
          "if(m.op==='ping'){browser.tabs.sendMessage(s.tab.id,'hi').then(reply);return true;}});"
          "self.plog=[];chrome.alarms.onAlarm.addListener(function(){});"
          "chrome.storage.onChanged.addListener(function(c){self.chg=Object.keys(c).join(',');});"
          "chrome.runtime.onConnect.addListener(function(p){plog.push('conn:'+p.name+':'+p.sender.tab.id);"
          "p.onMessage.addListener(function(m,q){plog.push('msg:'+m);q.postMessage('echo:'+m+':'+p.name+':'+p.sender.tab.id);});"
          "p.onDisconnect.addListener(function(q){plog.push('disc:'+q.name);});});");
    wfile(d, "cs.js",
          "var out=[];function show(){document.title=out.join('|');}"
          "browser.runtime.onMessage.addListener(function(m,s,reply){reply('cs:'+m+':'+s.id);});"
          "browser.runtime.onConnect.addListener(function(p){p.onMessage.addListener(function(m){"
          "p.postMessage('cs:'+m+':'+p.name+':'+p.sender.id+':'+(p.sender.tab===undefined));});});"
          "browser.runtime.sendMessage({op:'add',v:5}).then(function(r){out[0]=JSON.stringify(r);show();});"
          "browser.runtime.sendMessage({op:'async'}).then(function(r){out[1]=r;show();});"
          "browser.runtime.sendMessage({op:'none'}).then(function(r){out[2]=String(r);show();});"
          "chrome.runtime.sendMessage({op:'later'},function(r){out[3]=r;show();});"
          "browser.runtime.sendMessage({op:'ping'}).then(function(r){out[4]=r;show();});"
          "if(location.search==='?port'){var p=chrome.runtime.connect({name:'n'});"
          "p.onMessage.addListener(function(m){document.title=m;p.disconnect();"
          "try{p.postMessage(2);}catch(e){document.title+='|threw';}});p.postMessage(1);}"
          "else if(location.search==='?many'){var big='x'.repeat(900000);"
          "for(var i=0;i<1100;i++)chrome.runtime.sendMessage({op:'none',i:i}).catch(function(){});"
          "for(var k=0;k<6;k++)chrome.runtime.sendMessage({op:'none',b:big}).catch(function(){});}"
          "else document.title='sent';");
    snprintf(d, sizeof d, "%s/deaf", root);
    mkdir(d, 0700);
    wfile(d, "manifest.json", "{\"manifest_version\":2,\"name\":\"D\",\"version\":\"1\","
          "\"applications\":{\"gecko\":{\"id\":\"deaf@t\"}},\"background\":{\"scripts\":[\"bg.js\"]},"
          "\"content_scripts\":[{\"matches\":[\"https://d.test/*\"],\"js\":[\"cs.js\"],\"run_at\":\"document_start\"}]}");
    wfile(d, "bg.js", "self.quiet=1;");
    wfile(d, "cs.js", "var q=browser.runtime.connect();q.onDisconnect.addListener(function(){"
                      "document.documentElement.setAttribute('data-dc',String(browser.runtime.lastError&&1));});"
                      "browser.runtime.sendMessage(1).then(function(){document.title='resolved';},"
                      "function(e){document.title='rejected:'+e.message+'|'+document.documentElement.dataset.leak;});");

    wxs_store *s = wxs_load_root(root);
    assert_int_equal(wxs_count(s), 2);
    size_t ext = strcmp(wxs_ext_id(s, 0), "msg@t") == 0 ? 0 : 1, deaf = 1 - ext;
    size_t bl = 0, cl = 0;
    uint8_t *bb = wxs_bg_bundle(s, ext, &bl);
    uint8_t *cb = wxs_bundle_for(s, "https://m.test/p", 0, &cl);
    assert_non_null(bb);
    assert_non_null(cb);
    static const char BGDOC[] = "<!doctype html><title>bg</title>";
    static const char PG[] = "<title>T</title><p>x</p>";
    tab *bg = NULL, *t = NULL;
    tab_page bp, pp;
    assert_int_equal(tab_open(&bg), TAB_OK);
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_extensions(bg, bb, bl);
    assert_int_equal(tab_load_full(bg, BGDOC, sizeof BGDOC - 1, "moz-extension://msg@t/_generated_background_page.html",
                                   1, 0, 0, &bp), TAB_OK);
    tab_page_free(&bp);
    tab_set_extensions(t, cb, cl);   /* page JS off: the extension still talks */
    assert_int_equal(tab_load_full(t, PG, sizeof PG - 1, "https://m.test/p", 0, 0, 0, &pp), TAB_OK);
    assert_string_equal(pp.title, "sent");
    size_t nmsg = 0;
    for (size_t i = 0; i < pp.nws; ++i) nmsg += pp.ws[i].kind == TAB_WS_EXT_MSG;
    assert_int_equal(nmsg, 5);
    xm_router x;
    xm_init(&x);
    pump(&x, t, bg, &pp, 0, 0);
    assert_string_equal(g_title,
        "{\"sum\":5,\"url\":\"https://m.test/p\",\"tab\":7,\"id\":\"msg@t\"}|p5|undefined||cs:hi:msg@t");
    /* the background's timer fires on its own tick and the late answer arrives */
    tab_page tk;
    assert_int_equal(tab_tick(bg, 40, &tk), TAB_OK);
    pump(&x, t, bg, &tk, 1, 0);
    assert_string_equal(g_title,
        "{\"sum\":5,\"url\":\"https://m.test/p\",\"tab\":7,\"id\":\"msg@t\"}|p5|undefined|late:5|cs:hi:msg@t");
    tab_page_free(&tk);
    tab_page_free(&pp);
    assert_int_equal(xm_live(&x), 0);
    /* sender.origin: a web page's is its origin; the extension's own page (its popup, no tab) has
     * the extension's origin, moz-extension://<id> as in Firefox (URL() would say "null") */
    {
        static const char O1[] = "m\t900\t{\"url\":\"https://m.test/p?x\",\"tab\":{\"id\":7,\"url\":\"https://m.test/p?x\"},\"frameId\":0}\t{\"op\":\"orig\"}";
        static const char O2[] = "m\t901\t{\"url\":\"moz-extension://msg@t/popup.html\"}\t{\"op\":\"orig\"}";
        tab_page op;
        assert_int_equal(tab_ws_event(bg, (int)ext, TAB_WSE_EXT_MSG, 0, O1, sizeof O1 - 1, &op), TAB_OK);
        tab_page_free(&op);
        assert_int_equal(tab_ws_event(bg, (int)ext, TAB_WSE_EXT_MSG, 0, O2, sizeof O2 - 1, &op), TAB_OK);
        tab_page_free(&op);
        static const char OL[] = "self.origs.join(';')";
        tab_eval_result orr;
        assert_int_equal(tab_eval(bg, OL, sizeof OL - 1, &orr), TAB_OK);
        assert_string_equal(orr.value, "https://m.test/false;moz-extension://msg@t/true");
        tab_eval_result_free(&orr);
    }

    /* runtime.connect: a long-lived port both ways, then disconnect (tanda 135) */
    {
        static const char PBG[] = "<!doctype html><title>bg</title>";
        uint8_t *pb = NULL, *pc = NULL;
        size_t pbl = 0, pcl = 0;
        pb = wxs_bg_bundle(s, ext, &pbl);
        pc = wxs_bundle_for(s, "https://m.test/p", 0, &pcl);
        tab_set_extensions(bg, pb, pbl);
        assert_int_equal(tab_load_full(bg, PBG, sizeof PBG - 1, "moz-extension://msg@t/_generated_background_page.html",
                                       1, 0, 0, &bp), TAB_OK);
        tab_page_free(&bp);
        static const char PPG[] = "<title>T</title><p>port</p>";
        tab_set_extensions(t, pc, pcl);
        assert_int_equal(tab_load_full(t, PPG, sizeof PPG - 1, "https://m.test/p?port", 0, 0, 0, &pp), TAB_OK);
        pump(&x, t, bg, &pp, 0, 0);
        tab_page_free(&pp);
        assert_string_equal(g_title, "echo:1:n:7|threw");
        static const char LOG[] = "self.plog.join(';')";
        tab_eval_result r;
        assert_int_equal(tab_eval(bg, LOG, sizeof LOG - 1, &r), TAB_OK);
        assert_string_equal(r.value, "conn:n:7;msg:1;disc:n");
        tab_eval_result_free(&r);
        assert_int_equal(xm_ports_live(&x), 0);
        /* tabs.connect: the background opens the port to tab 7 (tanda 137) */
        static const char TC[] = "var tp=chrome.tabs.connect(7,{name:'t'});"
                                 "tp.onMessage.addListener(function(m){self.tlog=m;tp.disconnect();});tp.postMessage('q');1";
        assert_int_equal(tab_eval(bg, TC, sizeof TC - 1, &r), TAB_OK);
        tab_eval_result_free(&r);
        assert_int_equal(tab_tick(bg, 1, &tk), TAB_OK);
        pump(&x, t, bg, &tk, 1, 0);
        tab_page_free(&tk);
        static const char TL[] = "String(self.tlog)";
        assert_int_equal(tab_eval(bg, TL, sizeof TL - 1, &r), TAB_OK);
        assert_string_equal(r.value, "cs:q:t:msg@t:true");
        tab_eval_result_free(&r);
        assert_int_equal(xm_ports_live(&x), 0);
        /* the background's storage.onChanged runs although it also uses alarms */
        static const char CHG[] = "c\t0\t{\"area\":\"local\",\"changes\":{\"k\":{\"newValue\":1}}}";
        assert_int_equal(tab_ws_event(bg, (int)ext, TAB_WSE_EXT_MSG, 0, CHG, sizeof CHG - 1, &bp), TAB_OK);
        tab_page_free(&bp);
        static const char CH[] = "String(self.chg)";
        assert_int_equal(tab_eval(bg, CH, sizeof CH - 1, &r), TAB_OK);
        assert_string_equal(r.value, "k");
        tab_eval_result_free(&r);
        free(pb);
        free(pc);
    }

    /* one operation may post many messages (uBOL validates ~600 regexes at once): none is refused */
    {
        tab_set_extensions(t, cb, cl);
        static const char MANY[] = "<title>T</title><p>many</p>";
        assert_int_equal(tab_load_full(t, MANY, sizeof MANY - 1, "https://m.test/p?many", 0, 0, 0, &pp), TAB_OK);
        size_t nm = 0;
        for (size_t i = 0; i < pp.nws; ++i) nm += pp.ws[i].kind == TAB_WS_EXT_MSG;
        assert_int_equal(nm, JX_MAX_QUEUE);   /* a full response; the rest waits in the worker */
        tab_page_free(&pp);
        memset(&pp, 0, sizeof pp);
        assert_int_equal(tab_tick(t, 1, &pp), TAB_OK);
        size_t more = 0, big = 0;
        int last_i = -1, ordered = 1;
        for (size_t i = 0; i < pp.nws; ++i) {
            if (pp.ws[i].kind != TAB_WS_EXT_MSG) continue;
            ++more;
            big += pp.ws[i].len > 800000;
            const char *q = strstr(pp.ws[i].data, "\"i\":");
            if (q != NULL) { int v = atoi(q + 4); if (v <= last_i) ordered = 0; last_i = v; }
        }
        assert_int_equal(more, 5 + 1100 + 6 - JX_MAX_QUEUE);   /* five other messages, 1100 small, 6 of 900 KB */
        assert_int_equal(big, 6);
        assert_int_equal(last_i, 1099);
        assert_true(ordered);
        tab_page_free(&pp);
    }

    /* a background without listeners: NOCONN */
    size_t dl = 0;
    uint8_t *db = wxs_bg_bundle(s, deaf, &bl);
    uint8_t *dc = wxs_bundle_for(s, "https://d.test/", 0, &dl);
    tab_set_extensions(bg, db, bl);
    assert_int_equal(tab_load_full(bg, BGDOC, sizeof BGDOC - 1, "moz-extension://deaf@t/x.html", 1, 0, 0, &bp), TAB_OK);
    tab_page_free(&bp);
    tab_set_extensions(t, dc, dl);
    /* the page's own script runs right after the document_start content script: it must not
     * find the channel under any global name */
    static const char DPG[] = "<title>T</title><script>document.documentElement.dataset.leak=Object.getOwnPropertyNames(window)"
        ".filter(function(n){return n.indexOf('__fx')===0;}).length+typeof __freedomCh+typeof __freedomWx;</script>";
    assert_int_equal(tab_load_full(t, DPG, sizeof DPG - 1, "https://d.test/", 1, 0, 0, &pp), TAB_OK);
    pump(&x, t, bg, &pp, 0, 0);
    assert_string_equal(g_title, "rejected:Could not establish connection. Receiving end does not exist.|0undefinedundefined");
    {
        static const char DC[] = "document.documentElement.getAttribute('data-dc')";
        tab_eval_result r;
        assert_int_equal(tab_eval(t, DC, sizeof DC - 1, &r), TAB_OK);
        assert_string_equal(r.value, "undefined");   /* the background had no onConnect */
        tab_eval_result_free(&r);
        assert_int_equal(xm_ports_live(&x), 0);
    }
    tab_page_free(&pp);

    /* a worker cannot speak for an extension it was not given */
    tab_set_extensions(t, NULL, 0);
    static const char FORGE[] = "<title>F</title>";
    assert_int_equal(tab_load_full(t, FORGE, sizeof FORGE - 1, "https://m.test/p", 1, 0, 0, &pp), TAB_OK);
    for (size_t i = 0; i < pp.nws; ++i) assert_true(pp.ws[i].kind != TAB_WS_EXT_MSG);
    tab_page_free(&pp);

    tab_close(t);
    tab_close(bg);
    free(bb); free(cb); free(db); free(dc);
    wxs_free(s);
    char cmd[128];
    snprintf(cmd, sizeof cmd, "rm -rf '%s'", root);
    assert_int_equal(system(cmd), 0);
}

/* scripting.registerContentScripts: a run-time layer over the manifest's own scripts */
static void test_store_dynamic_scripts(void **state) {
    (void)state;
    wxs_store *s = wxs_load_root(g_root);
    assert_non_null(s);
    assert_false(wxs_styles(s, "https://b.test/", 0));
    static const char REG[] = "[{\"matches\":[\"https://b.test/*\"],\"css\":[\"s.css\"],\"js\":[\"early.js\"],"
                              "\"all_frames\":true,\"run_at\":\"document_start\"}]";
    assert_false(wxs_ext_applies(s, 0, "https://b.test/", 0));
    assert_true(wxs_ext_applies(s, 0, "https://a.test/page", 0));
    assert_int_equal(wxs_set_dynamic(s, 0, REG, sizeof REG - 1), 0);
    assert_true(wxs_ext_applies(s, 0, "https://b.test/", 1));
    assert_false(wxs_ext_applies(s, 1, "https://b.test/", 0));
    assert_true(wxs_styles(s, "https://b.test/", 0));
    assert_true(wxs_styles(s, "https://b.test/", 1));          /* all_frames */
    size_t n = 0, c = 0;
    wx_item it[16];
    uint8_t *b = wxs_bundle_for(s, "https://b.test/x", 0, &n);
    assert_non_null(b);
    assert_int_equal(wx_bundle_decode(b, n, it, 16, &c), 0);
    assert_int_equal(c, 3);                                    /* META + s.css + early.js */
    free(b);
    b = wxs_bundle_for(s, "https://a.test/page", 0, &n);       /* manifest scripts untouched */
    assert_int_equal(wx_bundle_decode(b, n, it, 16, &c), 0);
    assert_int_equal(c, 4);
    free(b);
    /* replaced whole; an empty list removes them */
    assert_int_equal(wxs_set_dynamic(s, 0, "[]", 2), 0);
    assert_false(wxs_styles(s, "https://b.test/", 0));
    assert_true(no_scripts_for(s, "https://b.test/x"));
    /* a file outside the package loads nothing; a bad list or index is refused */
    assert_int_equal(wxs_set_dynamic(s, 0, "[{\"matches\":[\"<all_urls>\"],\"js\":[\"../x.js\"]}]", 45), 0);
    assert_true(no_scripts_for(s, "https://b.test/x"));   /* the unsafe path never loads */
    assert_int_equal(wxs_set_dynamic(s, 0, "{", 1), -1);
    assert_int_equal(wxs_set_dynamic(s, 5, "[]", 2), -1);
    /* a missing file turns only that script off */
    static const char MISS[] = "[{\"matches\":[\"https://b.test/*\"],\"js\":[\"nope.js\"]}]";
    assert_int_equal(wxs_set_dynamic(s, 0, MISS, sizeof MISS - 1), 0);
    assert_true(no_scripts_for(s, "https://b.test/x"));
    wxs_free(s);
}

/* storage.onChanged reaches the extension's own content script through its channel, as
 * "c\t0\t{...}" from the parent; another extension's index gets nothing (spec/ext_background.md 4b). */
static void test_worker_storage_on_changed(void **state) {
    (void)state;
    char root[64];
    strcpy(root, "/tmp/freedom-wxc-XXXXXX");
    assert_non_null(mkdtemp(root));
    char p[128];
    snprintf(p, sizeof p, "%s/chg", root);
    assert_int_equal(mkdir(p, 0700), 0);
    wfile(p, "manifest.json",
          "{\"manifest_version\":3,\"name\":\"Chg\",\"version\":\"1\",\"permissions\":[\"storage\"],"
          "\"content_scripts\":[{\"matches\":[\"https://c.test/*\"],\"js\":[\"c.js\"],\"run_at\":\"document_start\"}]}");
    wfile(p, "c.js",
          "var seen=[];function show(){document.documentElement.setAttribute('data-chg',seen.join(';'));}"
          "chrome.storage.onChanged.addListener(function(ch,area){seen.push('all:'+area+':'+JSON.stringify(ch));show();});"
          "chrome.storage.local.onChanged.addListener(function(ch){seen.push('local:'+Object.keys(ch).join(','));show();});"
          "chrome.storage.sync.onChanged.addListener(function(ch){seen.push('sync!');show();});");
    wxs_store *s = wxs_load_root(root);
    assert_non_null(s);
    size_t n = 0;
    uint8_t *b = wxs_bundle_for(s, "https://c.test/", 0, &n);
    assert_non_null(b);
    tab *t = NULL;
    tab_page pg;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_extensions(t, b, n);
    static const char DOC[] = "<title>C</title><p>c</p>";
    assert_int_equal(tab_load_full(t, DOC, sizeof DOC - 1, "https://c.test/", 0, 0, 0, &pg), TAB_OK);
    tab_page_free(&pg);
    static const char MSG[] = "c\t0\t{\"area\":\"local\",\"changes\":{\"k\":{\"newValue\":2}}}";
    memset(&pg, 0, sizeof pg);
    assert_int_equal(tab_ws_event(t, 3, TAB_WSE_EXT_MSG, 0, MSG, sizeof MSG - 1, &pg), TAB_OK);   /* not given */
    tab_page_free(&pg);
    memset(&pg, 0, sizeof pg);
    assert_int_equal(tab_ws_event(t, 0, TAB_WSE_EXT_MSG, 0, MSG, sizeof MSG - 1, &pg), TAB_OK);
    tab_page_free(&pg);
    static const char Q[] = "document.documentElement.getAttribute('data-chg')";
    tab_eval_result r;
    assert_int_equal(tab_eval(t, Q, sizeof Q - 1, &r), TAB_OK);
    assert_string_equal(r.value, "all:local:{\"k\":{\"newValue\":2}};local:k");
    tab_eval_result_free(&r);
    tab_close(t);
    free(b);
    wxs_free(s);
    char cmd[128];
    snprintf(cmd, sizeof cmd, "rm -rf '%s'", root);
    assert_int_equal(system(cmd), 0);
}

/* Content scripts live in their own world (spec/webext.md 6): globalThis.browser is there, a file
 * sees the last one's top-level names, the page sees neither and cannot reach them. */
static void test_worker_isolated_world(void **state) {
    (void)state;
    char root[64];
    strcpy(root, "/tmp/freedom-wxi-XXXXXX");
    assert_non_null(mkdtemp(root));
    char p[128];
    snprintf(p, sizeof p, "%s/iso", root);
    assert_int_equal(mkdir(p, 0700), 0);
    wfile(p, "manifest.json",
          "{\"manifest_version\":2,\"name\":\"Iso\",\"version\":\"1\","
          "\"content_scripts\":[{\"matches\":[\"https://i.test/*\"],\"js\":[\"a.js\",\"bad.js\",\"b.js\"],\"run_at\":\"document_start\"},"
          "{\"matches\":[\"https://i.test/*\"],\"js\":[\"c.js\"],\"run_at\":\"document_idle\"}]}");
    wfile(p, "a.js",
          "var top1=1;let let1=2;function fn1(){return 3;}self.vAPI={on:1};"
          "document.addEventListener('DOMContentLoaded',function(){});");
    wfile(p, "bad.js", "throw new Error('one file down');");
    wfile(p, "b.js",
          "var o=[];o.push(typeof globalThis.browser.runtime.sendMessage,typeof chrome,top1+let1+fn1(),typeof vAPI);"
          "o.push(self===window,window===window.top,document instanceof HTMLDocument,document.body===null||document.body instanceof Object);"
          "o.push(typeof setTimeout(function(){},1),typeof getComputedStyle(document.documentElement).display);"
          "window.addEventListener('message',function(e){document.documentElement.setAttribute('data-src',String(e.source===window&&e.data===7));});");
    wfile(p, "c.js",
          "o.push(document.querySelector('p').textContent,typeof wrappedJSObject.pageVar,Object.getOwnPropertyDescriptor(Document.prototype,'title').get.call(document));"
          "Element.prototype.mine=1;o.push(document.body.mine,'mine' in document.body);"
          "o.push(typeof pageVar,[].map===Array.prototype.map,String([1].map(function(x){return x+1;})),typeof vAPI,typeof browser.runtime);"
          "window.postMessage(7,'*');"
          "document.documentElement.setAttribute('data-iso',o.join());");
    wxs_store *s = wxs_load_root(root);
    assert_non_null(s);
    size_t n = 0;
    uint8_t *b = wxs_bundle_for(s, "https://i.test/", 0, &n);
    assert_non_null(b);
    tab *t = NULL;
    tab_page pg;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    tab_set_extensions(t, b, n);
    /* a hostile page: it poisons a built-in and takes the constructor of a callback it is handed */
    static const char DOC[] = "<title>I</title><p>i</p><script>var pageVar=1,got='none';"
        "Array.prototype.map=function(){return 'poisoned';};"
        "Document.prototype.querySelector=function(){return {textContent:'forged'};};"
        "Object.defineProperty(Document.prototype,'title',{get:function(){return 'forged';},configurable:true});"
        "var add=document.addEventListener;window.addEventListener=function(){};"
        "window.leak=[typeof browser,typeof chrome,typeof vAPI,typeof top1,typeof fn1].join();</script>";
    assert_int_equal(tab_load_full(t, DOC, sizeof DOC - 1, "https://i.test/", 1, 0, 0, &pg), TAB_OK);
    tab_page_free(&pg);
    for (int i = 0; i < 3; ++i) {
        assert_int_equal(tab_tick(t, 20, &pg), TAB_OK);
        tab_page_free(&pg);
    }
    static const char Q[] = "document.documentElement.getAttribute('data-iso')";
    tab_eval_result r;
    assert_int_equal(tab_eval(t, Q, sizeof Q - 1, &r), TAB_OK);
    assert_string_equal(r.value, "function,object,6,object,true,true,true,true,number,string,i,number,I,1,true,undefined,true,2,object,object");
    tab_eval_result_free(&r);
    static const char L[] = "leak+document.body.mine+document.querySelector('p').textContent+'|'+document.documentElement.getAttribute('data-src')";
    assert_int_equal(tab_eval(t, L, sizeof L - 1, &r), TAB_OK);
    assert_string_equal(r.value, "undefined,undefined,undefined,undefined,undefinedundefinedforged|true");
    tab_eval_result_free(&r);
    tab_close(t);
    free(b);
    wxs_free(s);
    char cmd[128];
    snprintf(cmd, sizeof cmd, "rm -rf '%s'", root);
    assert_int_equal(system(cmd), 0);
}

/* Firefox's userScripts (MV2): each registered user script runs in a world of its own, prepared by the
 * extension's api script; contentScripts take code; world MAIN is the page's. */
static void test_worker_user_scripts(void **state) {
    (void)state;
    char root[64], p[128];
    strcpy(root, "/tmp/freedom-wxu-XXXXXX");
    assert_non_null(mkdtemp(root));
    snprintf(p, sizeof p, "%s/us", root);
    assert_int_equal(mkdir(p, 0700), 0);
    wfile(p, "manifest.json",
          "{\"manifest_version\":2,\"name\":\"Us\",\"version\":\"1\",\"applications\":{\"gecko\":{\"id\":\"us@t\"}},"
          "\"user_scripts\":{\"api_script\":\"api.js\"}}");
    wfile(p, "api.js",
          "var told=[];browser.userScripts.onBeforeScript.addListener(function(s){told.push(s.metadata.n);"
          "Object.defineProperty(s.global,'hook',{set:s.export(function(v){delete s.global.hook;document.documentElement.setAttribute('data-hook',String(v(2))+told.join());}),configurable:true});"
          "s.defineGlobals({GM_add:function(a){return a+s.metadata.n;}});});");
    wfile(p, "u.js", "this.hook=function(x){return x*21;};var mine='u'+GM_add(1);");
    wxs_store *s = wxs_load_root(root);
    static const char REG[] = "["
        "{\"matches\":[\"https://i.test/*\"],\"js\":[\"u.js\",{\"code\":\"document.documentElement.setAttribute('data-u',[mine,typeof browser,typeof told,typeof pageVar,typeof wrappedJSObject.pageVar,window===self].join())\"}],\"world\":\"USER_SCRIPT\",\"metadata\":{\"n\":5},\"run_at\":\"document_end\"},"
        "{\"matches\":[\"https://i.test/*\"],\"js\":[{\"code\":\"document.documentElement.setAttribute('data-v',typeof mine+GM_add(1))\"}],\"world\":\"USER_SCRIPT\",\"metadata\":{\"n\":6},\"run_at\":\"document_end\"},"
        "{\"matches\":[\"https://i.test/*\"],\"js\":[{\"code\":\"window.fromMain=pageVar+1\"}],\"world\":\"MAIN\",\"run_at\":\"document_end\"},"
        "{\"matches\":[\"https://i.test/*\"],\"include_globs\":[\"*nope*\"],\"js\":[{\"code\":\"window.never=1\"}],\"world\":\"MAIN\"}]";
    assert_int_equal(wxs_set_dynamic(s, 0, REG, sizeof REG - 1), 0);
    size_t n = 0;
    uint8_t *b = wxs_bundle_for(s, "https://i.test/", 0, &n);
    assert_non_null(b);
    tab *t = NULL;
    tab_page pg;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    tab_set_extensions(t, b, n);
    static const char DOC[] = "<title>I</title><p>i</p><script>var pageVar=1;</script>";
    assert_int_equal(tab_load_full(t, DOC, sizeof DOC - 1, "https://i.test/", 1, 0, 0, &pg), TAB_OK);
    tab_page_free(&pg);
    static const char Q[] = "['data-hook','data-u','data-v'].map(function(k){return document.documentElement.getAttribute(k);}).concat(window.fromMain,window.never,typeof hook,typeof GM_add).join('|')";
    tab_eval_result r;
    assert_int_equal(tab_eval(t, Q, sizeof Q - 1, &r), TAB_OK);
    assert_string_equal(r.value, "425|u6,undefined,undefined,undefined,number,true|undefined7|2||undefined|undefined");
    tab_eval_result_free(&r);
    tab_close(t);
    free(b);
    wxs_free(s);
    /* a user script with no world opened before it: the bundle is refused whole */
    wx_buf bb;
    wx_buf_init(&bb);
    assert_int_equal(wx_buf_add(&bb, WX_ITEM_META, WX_RUN_IDLE, 0, "{}", 2), 0);
    assert_int_equal(wx_buf_add(&bb, WX_ITEM_USER_JS, WX_RUN_END, 0, "x", 1), 0);
    wx_item out[4];
    size_t bl = 0, cnt = 0;
    b = wx_buf_take(&bb, &bl);
    assert_int_equal(wx_bundle_decode(b, bl, out, 4, &cnt), -1);
    free(b);
}

/* A META is JSON spliced into a program: a NUL inside it is not a bundle (spec/webext.md 5). */
static void test_bundle_meta_with_nul(void **state) {
    (void)state;
    wx_buf b;
    wx_item it[2];
    size_t n = 0, c = 0;
    wx_buf_init(&b);
    assert_int_equal(wx_buf_add(&b, WX_ITEM_META, WX_RUN_END, 1, "{\0}", 3), 0);
    uint8_t *p = wx_buf_take(&b, &n);
    assert_non_null(p);
    assert_int_equal(wx_bundle_decode(p, n, it, 2, &c), -1);
    free(p);
}

int main(int argc, char **argv) {
    tab_worker_dispatch(argc, argv);
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_match_patterns),
        cmocka_unit_test(test_globs),
        cmocka_unit_test(test_path_ok),
        cmocka_unit_test(test_manifest_parse),
        cmocka_unit_test(test_manifest_long_lists),
        cmocka_unit_test(test_manifest_rejects),
        cmocka_unit_test(test_i18n_expand),
        cmocka_unit_test(test_bundle_round_trip_and_corruption),
        cmocka_unit_test(test_js_world_program),
        cmocka_unit_test(test_manifest_background),
        cmocka_unit_test(test_program_takes_channel_first),
        cmocka_unit_test(test_store_loads_and_selects),
        cmocka_unit_test(test_store_dynamic_scripts),
        cmocka_unit_test(test_worker_injects_css_and_js),
        cmocka_unit_test(test_worker_user_origin_css), cmocka_unit_test(test_worker_inject_answers),
        cmocka_unit_test(test_worker_storage_on_changed),
        cmocka_unit_test(test_worker_isolated_world),
        cmocka_unit_test(test_worker_user_scripts),
        cmocka_unit_test(test_store_loads_packages),
        cmocka_unit_test(test_store_modify_headers),
        cmocka_unit_test(test_store_network_rules),
        cmocka_unit_test(test_background_messaging),
        cmocka_unit_test(test_manifest_pages),
        cmocka_unit_test(test_bundle_meta_with_nul),
        cmocka_unit_test(test_ext_url),
        cmocka_unit_test(test_ext_page_worker),
    };
    return cmocka_run_group_tests(tests, setup_store, teardown_store);
}
