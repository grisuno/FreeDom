/*
 * TDD suite for ext_install (spec/ext_install.md). Packages are built here with zlib.
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>
#include <zlib.h>

#include "ext_install.h"

typedef struct zb { uint8_t *p; size_t n; uint8_t cd[8192]; size_t cdn; unsigned count; } zb;

static void put16(uint8_t *p, unsigned v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
static void put32(uint8_t *p, uint32_t v) { put16(p, v & 0xffff); put16(p + 2, v >> 16); }

static void app(zb *z, const void *d, size_t n) {
    z->p = realloc(z->p, z->n + n);
    memcpy(z->p + z->n, d, n);
    z->n += n;
}

static void add(zb *z, const char *name, const char *data) {
    size_t len = strlen(data), nl = strlen(name);
    uint32_t crc = (uint32_t)crc32(0, (const Bytef *)data, (uInt)len);
    uint8_t h[30];
    memset(h, 0, sizeof h);
    put32(h, 0x04034b50); put16(h + 4, 20);
    put32(h + 14, crc); put32(h + 18, (uint32_t)len); put32(h + 22, (uint32_t)len);
    put16(h + 26, (unsigned)nl);
    uint32_t off = (uint32_t)z->n;
    app(z, h, 30); app(z, name, nl); app(z, data, len);
    uint8_t c[46];
    memset(c, 0, sizeof c);
    put32(c, 0x02014b50); put16(c + 4, 20); put16(c + 6, 20);
    put32(c + 16, crc); put32(c + 20, (uint32_t)len); put32(c + 24, (uint32_t)len);
    put16(c + 28, (unsigned)nl); put32(c + 42, off);
    memcpy(z->cd + z->cdn, c, 46); z->cdn += 46;
    memcpy(z->cd + z->cdn, name, nl); z->cdn += nl;
    z->count++;
}

static void finish(zb *z) {
    uint32_t cdo = (uint32_t)z->n;
    app(z, z->cd, z->cdn);
    uint8_t e[22];
    memset(e, 0, sizeof e);
    put32(e, 0x06054b50); put16(e + 8, z->count); put16(e + 10, z->count);
    put32(e + 12, (uint32_t)z->cdn); put32(e + 16, cdo);
    app(z, e, 22);
}

static zb pkg1(const char *manifest) {
    zb z = {0};
    add(&z, "manifest.json", manifest);
    finish(&z);
    return z;
}

static void test_xpi_with_gecko_id(void **state) {
    (void)state;
    zb z = pkg1("{\"manifest_version\":3,\"name\":\"Demo\",\"version\":\"1.2\","
                "\"permissions\":[\"storage\"],\"host_permissions\":[\"<all_urls>\"],"
                "\"browser_specific_settings\":{\"gecko\":{\"id\":\"a@b\"}}}");
    xi_info in;
    assert_int_equal(xi_check(z.p, z.n, &in), XI_OK);
    assert_string_equal(in.id, "a@b");
    assert_string_equal(in.name, "Demo");
    assert_string_equal(in.version, "1.2");
    assert_string_equal(in.file, "a@b.xpi");
    assert_string_equal(in.perms, "storage, <all_urls>");
    assert_int_equal(in.manifest_version, 3);
    assert_int_equal(in.holds_requests, 0);
    free(z.p);
    z = pkg1("{\"manifest_version\":2,\"name\":\"B\",\"version\":\"1\",\"permissions\":[\"webRequest\",\"webRequestBlocking\"]}");
    assert_int_equal(xi_check(z.p, z.n, &in), XI_OK);
    assert_int_equal(in.holds_requests, 1);
    free(z.p);
}

static void test_crx_v3_with_localized_name(void **state) {
    (void)state;
    zb z = {0};
    add(&z, "manifest.json", "{\"manifest_version\":3,\"name\":\"__MSG_appName__\",\"version\":\"2\","
                             "\"default_locale\":\"en\"}");
    add(&z, "_locales/en/messages.json", "{\"appName\":{\"message\":\"My Ext\"}}");
    finish(&z);
    uint8_t hdr[16] = { 'C', 'r', '2', '4', 3, 0, 0, 0, 4, 0, 0, 0, 1, 2, 3, 4 };
    uint8_t *crx = malloc(sizeof hdr + z.n);
    memcpy(crx, hdr, sizeof hdr);
    memcpy(crx + sizeof hdr, z.p, z.n);
    xi_info in;
    assert_int_equal(xi_check(crx, sizeof hdr + z.n, &in), XI_OK);
    assert_string_equal(in.name, "My Ext");
    assert_string_equal(in.file, "My_Ext.crx");
    assert_string_equal(in.id, "My_Ext");
    assert_string_equal(in.perms, "");
    free(crx);
    free(z.p);
}

static void test_zip_without_manifest(void **state) {
    (void)state;
    zb z = {0};
    add(&z, "README", "hi");
    finish(&z);
    xi_info in;
    memset(&in, 'x', sizeof in);
    assert_int_equal(xi_check(z.p, z.n, &in), XI_ERR_MANIFEST);
    assert_int_equal(in.id[0], 0);
    assert_int_equal(in.file[0], 0);
    free(z.p);
}

static void test_truncated_crx_and_garbage(void **state) {
    (void)state;
    static const uint8_t crx[] = { 'C', 'r', '2', '4', 3, 0, 0, 0, 0xff, 0xff, 0, 0 };
    xi_info in;
    assert_int_equal(xi_check(crx, sizeof crx, &in), XI_ERR_PACKAGE);
    static const uint8_t junk[] = "not a zip at all";
    assert_int_equal(xi_check(junk, sizeof junk, &in), XI_ERR_PACKAGE);
    assert_int_equal(xi_check(NULL, 4, &in), XI_ERR_NULL);
    assert_int_equal(xi_check(junk, 0, &in), XI_ERR_SIZE);
}

static void test_hostile_id_cannot_choose_a_path(void **state) {
    (void)state;
    zb z = pkg1("{\"manifest_version\":2,\"name\":\"x\",\"version\":\"1\","
                "\"browser_specific_settings\":{\"gecko\":{\"id\":\"../../etc/passwd\"}}}");
    xi_info in;
    xi_status st = xi_check(z.p, z.n, &in);
    if (st == XI_OK) {
        assert_null(strchr(in.file, '/'));
        assert_true(in.file[0] != '.');
        assert_true(strlen(in.file) > 4);
    }
    free(z.p);
}

static void test_control_characters_stripped_from_name(void **state) {
    (void)state;
    zb z = pkg1("{\"manifest_version\":2,\"name\":\"A\\u0007B\\nC\",\"version\":\"1\"}");
    xi_info in;
    assert_int_equal(xi_check(z.p, z.n, &in), XI_OK);
    assert_string_equal(in.name, "ABC");
    free(z.p);
}

static void test_long_permissions_truncate(void **state) {
    (void)state;
    char m[32768];
    size_t n = (size_t)snprintf(m, sizeof m, "{\"manifest_version\":2,\"name\":\"P\",\"version\":\"1\",\"permissions\":[");
    for (int i = 0; i < 400; ++i)
        n += (size_t)snprintf(m + n, sizeof m - n, "%s\"https://host%02d.example/*\"", i ? "," : "", i);
    snprintf(m + n, sizeof m - n, "]}");
    zb z = pkg1(m);
    xi_info in;
    assert_int_equal(xi_check(z.p, z.n, &in), XI_OK);
    size_t whole = 0;                         /* no entry is ever cut: the rest is counted */
    for (char *t = strtok(in.perms, ", "); t != NULL; t = strtok(NULL, ", "), ++whole) {
        char want[64];
        snprintf(want, sizeof want, "https://host%02zu.example/*", whole);
        assert_string_equal(t, want);
    }
    assert_true(whole > 0 && in.perms_more > 0);
    assert_int_equal(whole + in.perms_more, 400);
    free(z.p);
}

/* U+202E and the isolates reorder the dialog, zero-width characters forge a known name. */
static void test_deceptive_characters_leave_the_name(void **state) {
    (void)state;
    zb z = pkg1("{\"manifest_version\":2,\"name\":\"u\\u202eB\\u2066l\\u2069o\\u200b\\u00adc\\ufeffk \\u00f1\",\"version\":\"1\\u202e2\"}");
    xi_info in;
    assert_int_equal(xi_check(z.p, z.n, &in), XI_OK);
    assert_string_equal(in.name, "uBlock \xc3\xb1");
    assert_string_equal(in.version, "12");
    free(z.p);
}

static void test_locale_is_a_name_not_a_path(void **state) {
    (void)state;
    static const char *const bad[] = { "..", ".", "a\\\\b", "a/b", "e\\u0001n" };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; ++i) {
        char m[256], path[64];
        snprintf(m, sizeof m, "{\"manifest_version\":2,\"name\":\"__MSG_n__\",\"version\":\"1\",\"default_locale\":\"%s\"}", bad[i]);
        snprintf(path, sizeof path, "_locales/%s/messages.json", i == 2 ? "a\\b" : i == 4 ? "e\1n" : bad[i]);
        zb z = {0};
        add(&z, "manifest.json", m);
        add(&z, path, "{\"n\":{\"message\":\"Forged\"}}");
        finish(&z);
        xi_info in;
        if (xi_check(z.p, z.n, &in) == XI_OK) assert_string_not_equal(in.name, "Forged");
        free(z.p);
    }
}

/* A content script reads the sites it runs on: they are asked for, each once. */
static void test_content_script_sites_are_asked_for(void **state) {
    (void)state;
    zb z = pkg1("{\"manifest_version\":3,\"name\":\"P\",\"version\":\"1\",\"permissions\":[\"storage\"],"
                "\"host_permissions\":[\"https://a.example/*\"],\"content_scripts\":[{\"matches\":[\"<all_urls>\","
                "\"https://a.example/*\"],\"js\":[\"a.js\"]}]}");
    xi_info in;
    assert_int_equal(xi_check(z.p, z.n, &in), XI_OK);
    assert_string_equal(in.perms, "storage, https://a.example/*, <all_urls>");
    free(z.p);
}

static void test_offer(void **state) {
    (void)state;
    assert_int_equal(xi_offer("https://x/a.xpi?x=.html", "application/octet-stream"), 1);
    assert_int_equal(xi_offer("https://x/a.html?f=b.xpi", "text/html"), 0);
    assert_int_equal(xi_offer("https://x/dl", "application/x-xpinstall"), 1);
    assert_int_equal(xi_offer("https://x/dl", "Application/X-Chrome-Extension; charset=binary"), 1);
    assert_int_equal(xi_offer("https://x/ext.CRX#frag", NULL), 1);
    assert_int_equal(xi_offer("https://x/ext.zip", "application/zip"), 0);
    assert_int_equal(xi_offer(NULL, NULL), 0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_xpi_with_gecko_id),
        cmocka_unit_test(test_crx_v3_with_localized_name),
        cmocka_unit_test(test_zip_without_manifest),
        cmocka_unit_test(test_truncated_crx_and_garbage),
        cmocka_unit_test(test_hostile_id_cannot_choose_a_path),
        cmocka_unit_test(test_control_characters_stripped_from_name),
        cmocka_unit_test(test_deceptive_characters_leave_the_name),
        cmocka_unit_test(test_locale_is_a_name_not_a_path),
        cmocka_unit_test(test_long_permissions_truncate),
        cmocka_unit_test(test_content_script_sites_are_asked_for),
        cmocka_unit_test(test_offer),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
