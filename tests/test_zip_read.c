/*
 * TDD suite for zip_read (spec/webext.md section 8). The archives are built here with zlib.
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>
#include <zlib.h>

#include "zip_read.h"

typedef struct zb { uint8_t *p; size_t n; uint8_t cd[8192]; size_t cdn; unsigned count; } zb;

static void put16(uint8_t *p, unsigned v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
static void put32(uint8_t *p, uint32_t v) { put16(p, v & 0xffff); put16(p + 2, v >> 16); }

static void app(zb *z, const void *d, size_t n) {
    z->p = realloc(z->p, z->n + n);
    memcpy(z->p + z->n, d, n);
    z->n += n;
}

/* method 0 stores, 8 deflates; usize_lie != 0 declares that uncompressed size instead. */
static void add(zb *z, const char *name, const void *data, size_t len, int method, uint32_t usize_lie) {
    uint8_t *comp = (uint8_t *)data;
    size_t clen = len;
    uint8_t *buf = NULL;
    if (method == 8) {
        z_stream s;
        memset(&s, 0, sizeof s);
        deflateInit2(&s, 9, Z_DEFLATED, -15, 8, Z_DEFAULT_STRATEGY);
        buf = malloc(deflateBound(&s, len) + 16);
        s.next_in = (Bytef *)data; s.avail_in = (uInt)len;
        s.next_out = buf; s.avail_out = (uInt)(deflateBound(&s, len) + 16);
        deflate(&s, Z_FINISH);
        clen = s.total_out;
        deflateEnd(&s);
        comp = buf;
    }
    uint32_t crc = (uint32_t)crc32(0, data, (uInt)len);
    size_t nl = strlen(name);
    uint8_t h[30];
    memset(h, 0, sizeof h);
    put32(h, 0x04034b50); put16(h + 4, 20); put16(h + 8, (unsigned)method);
    put32(h + 14, crc); put32(h + 18, (uint32_t)clen); put32(h + 22, usize_lie ? usize_lie : (uint32_t)len);
    put16(h + 26, (unsigned)nl);
    uint32_t off = (uint32_t)z->n;
    app(z, h, 30); app(z, name, nl); app(z, comp, clen);
    uint8_t c[46];
    memset(c, 0, sizeof c);
    put32(c, 0x02014b50); put16(c + 4, 20); put16(c + 6, 20); put16(c + 10, (unsigned)method);
    put32(c + 16, crc); put32(c + 20, (uint32_t)clen); put32(c + 24, usize_lie ? usize_lie : (uint32_t)len);
    put16(c + 28, (unsigned)nl); put32(c + 42, off);
    memcpy(z->cd + z->cdn, c, 46); z->cdn += 46;
    memcpy(z->cd + z->cdn, name, nl); z->cdn += nl;
    z->count++;
    free(buf);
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

static const char TEXT[] = "body { color: red } /* repeated */ body { color: red } body { color: red }";

static void test_reads_stored_and_deflated(void **state) {
    (void)state;
    zb z = {0};
    add(&z, "manifest.json", "{}", 2, 0, 0);
    add(&z, "css/a.css", TEXT, sizeof TEXT - 1, 8, 0);
    add(&z, "css/", "", 0, 0, 0);
    finish(&z);
    zr_archive *a = zr_open(z.p, z.n);
    assert_non_null(a);
    assert_int_equal(zr_count(a), 2);                   /* the directory entry is not a file */
    long i = zr_find(a, "css/a.css");
    assert_true(i >= 0);
    size_t n = 0;
    uint8_t *d = zr_extract(a, (size_t)i, 1024, &n);
    assert_non_null(d);
    assert_int_equal(n, sizeof TEXT - 1);
    assert_memory_equal(d, TEXT, n);
    assert_int_equal(d[n], 0);
    free(d);
    d = zr_extract(a, (size_t)zr_find(a, "manifest.json"), 1024, &n);
    assert_string_equal((char *)d, "{}");
    free(d);
    assert_null(zr_extract(a, (size_t)i, 10, &n));      /* over the caller's cap */
    assert_int_equal(zr_find(a, "nope"), -1);
    assert_null(zr_name(a, 9));
    zr_free(a);
    free(z.p);
}

static void test_unsafe_names_are_not_listed(void **state) {
    (void)state;
    zb z = {0};
    add(&z, "../evil.js", "x", 1, 0, 0);
    add(&z, "/abs.js", "x", 1, 0, 0);
    add(&z, "a\\b.js", "x", 1, 0, 0);
    add(&z, "ok.js", "x", 1, 0, 0);
    finish(&z);
    zr_archive *a = zr_open(z.p, z.n);
    assert_non_null(a);
    assert_int_equal(zr_count(a), 1);
    assert_string_equal(zr_name(a, 0), "ok.js");
    zr_free(a);
    free(z.p);
}

static void test_corruption_is_refused(void **state) {
    (void)state;
    zb z = {0};
    add(&z, "a.css", TEXT, sizeof TEXT - 1, 8, 0);
    finish(&z);
    size_t n = 0;
    /* a flipped data byte breaks the CRC (or the deflate stream) */
    uint8_t *bad = malloc(z.n);
    memcpy(bad, z.p, z.n);
    bad[30 + 5 + 3] ^= 0x55;
    zr_archive *a = zr_open(bad, z.n);
    assert_non_null(a);
    assert_null(zr_extract(a, 0, 4096, &n));
    zr_free(a);
    free(bad);
    /* a stored entry has no stream to break: only the CRC-32 notices */
    zb st = {0};
    add(&st, "s.txt", "hello", 5, 0, 0);
    finish(&st);
    st.p[30 + 5] ^= 0x20;
    a = zr_open(st.p, st.n);
    assert_non_null(a);
    assert_null(zr_extract(a, 0, 4096, &n));
    zr_free(a);
    free(st.p);
    /* every truncation: no crash, and no archive once the end record is cut */
    for (size_t k = 0; k < z.n; ++k) {
        zr_archive *t = zr_open(z.p, k);
        if (t != NULL) { free(zr_extract(t, 0, 4096, &n)); zr_free(t); }
    }
    assert_null(zr_open(z.p, z.n - 1));
    free(z.p);
}

static void test_size_lie_and_bomb(void **state) {
    (void)state;
    zb z = {0};
    add(&z, "lie.txt", TEXT, sizeof TEXT - 1, 8, 5);       /* declares 5 bytes, inflates to more */
    size_t big = 8u * 1024u * 1024u;
    uint8_t *zeros = calloc(1, big);
    add(&z, "bomb.txt", zeros, big, 8, 100);               /* 8 MiB of zeros declared as 100 */
    free(zeros);
    finish(&z);
    zr_archive *a = zr_open(z.p, z.n);
    assert_non_null(a);
    size_t n = 0;
    assert_null(zr_extract(a, (size_t)zr_find(a, "lie.txt"), 4096, &n));
    assert_null(zr_extract(a, (size_t)zr_find(a, "bomb.txt"), 4096, &n));
    zr_free(a);
    free(z.p);
}

static void test_crx_headers(void **state) {
    (void)state;
    zb z = {0};
    add(&z, "manifest.json", "{}", 2, 0, 0);
    finish(&z);
    size_t zl = 0;
    /* plain zip passes through */
    assert_ptr_equal(zr_crx_payload(z.p, z.n, &zl), z.p);
    assert_int_equal(zl, z.n);
    /* CRX3: magic, version 3, header size, header */
    uint8_t *c3 = malloc(z.n + 16);
    memcpy(c3, "Cr24", 4); put32(c3 + 4, 3); put32(c3 + 8, 4); memcpy(c3 + 12, "HDR!", 4);
    memcpy(c3 + 16, z.p, z.n);
    const uint8_t *pl = zr_crx_payload(c3, z.n + 16, &zl);
    assert_ptr_equal(pl, c3 + 16);
    assert_int_equal(zl, z.n);
    zr_archive *a = zr_open(pl, zl);
    assert_non_null(a);
    zr_free(a);
    put32(c3 + 8, 0xfffffff0u);                             /* header past the end */
    assert_null(zr_crx_payload(c3, z.n + 16, &zl));
    put32(c3 + 4, 9);                                       /* unknown version */
    assert_null(zr_crx_payload(c3, z.n + 16, &zl));
    free(c3);
    /* CRX2: magic, version 2, key length, signature length, key, signature */
    uint8_t *c2 = malloc(z.n + 16 + 3 + 2);
    memcpy(c2, "Cr24", 4); put32(c2 + 4, 2); put32(c2 + 8, 3); put32(c2 + 12, 2);
    memcpy(c2 + 16, "KEYSG", 5);
    memcpy(c2 + 21, z.p, z.n);
    assert_ptr_equal(zr_crx_payload(c2, z.n + 21, &zl), c2 + 21);
    free(c2);
    free(z.p);
}

static void test_null_and_garbage(void **state) {
    (void)state;
    assert_null(zr_open(NULL, 10));
    assert_null(zr_open((const uint8_t *)"PK\x05\x06", 4));
    static const uint8_t junk[64] = { 'x' };
    assert_null(zr_open(junk, sizeof junk));
    assert_int_equal(zr_count(NULL), 0);
    assert_null(zr_extract(NULL, 0, 10, NULL));
    zr_free(NULL);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_reads_stored_and_deflated),
        cmocka_unit_test(test_unsafe_names_are_not_listed),
        cmocka_unit_test(test_corruption_is_refused),
        cmocka_unit_test(test_size_lie_and_bomb),
        cmocka_unit_test(test_crx_headers),
        cmocka_unit_test(test_null_and_garbage),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
