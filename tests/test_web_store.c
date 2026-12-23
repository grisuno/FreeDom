#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>
#include <openssl/evp.h>
#include <openssl/x509.h>

#include "web_store.h"

#define ID "ddkjiahejlhfcafbddmgiahcphecmpfh"

static void test_item_id(void **state) {
    (void)state;
    char id[CWS_ID_LEN + 1];
    static const char *const yes[] = {
        "https://chromewebstore.google.com/detail/ublock-origin-lite/" ID,
        "https://chromewebstore.google.com/detail/ublock-origin-lite/" ID "?hl=es#x",
        "https://chromewebstore.google.com/detail/" ID,
        "https://chromewebstore.google.com/detail/x/" ID "/reviews",
        "https://chrome.google.com/webstore/detail/x/" ID };
    for (size_t i = 0; i < sizeof yes / sizeof yes[0]; ++i) {
        assert_int_equal(cws_item_id(yes[i], id), 1);
        assert_string_equal(id, ID);
    }
    static const char *const no[] = {
        "https://chromewebstore.google.com.evil.example/detail/x/" ID,
        "http://chromewebstore.google.com/detail/x/" ID,
        "https://chromewebstore.google.com:8443/detail/x/" ID,
        "https://a@chromewebstore.google.com/detail/x/" ID,
        "https://evil.example/https://chromewebstore.google.com/detail/x/" ID,
        "https://chromewebstore.google.com/detail/x/" ID "a",
        "https://chromewebstore.google.com/detail/x/ddkjiahejlhfcafbddmgiahcphecmpfz",
        "https://chromewebstore.google.com/detail/a/b/" ID,
        "https://chromewebstore.google.com/category/extensions", "", NULL };
    for (size_t i = 0; i < sizeof no / sizeof no[0]; ++i) {
        assert_int_equal(cws_item_id(no[i], id), 0);
        assert_string_equal(id, "");
    }
}

static void test_crx_url(void **state) {
    (void)state;
    char u[CWS_URL_MAX];
    assert_int_equal(cws_crx_url(ID, u, sizeof u), 0);
    assert_non_null(strstr(u, "https://clients2.google.com/"));
    assert_non_null(strstr(u, "x=id%3D" ID "%26"));
    assert_int_equal(cws_crx_url("../../x", u, sizeof u), -1);
    assert_int_equal(cws_crx_url(ID, u, 40), -1);
    assert_string_equal(u, "");
}

/* --- a CRX3 writer --- */
typedef struct buf { uint8_t d[8192]; size_t n; } buf;
static void put(buf *b, const void *p, size_t n) { memcpy(b->d + b->n, p, n); b->n += n; }
static void put_varint(buf *b, uint64_t v) {
    do { uint8_t c = (uint8_t)(v & 127u); v >>= 7; if (v) c |= 128u; put(b, &c, 1); } while (v);
}
static void put_field(buf *b, unsigned no, const void *p, size_t n) {
    put_varint(b, ((uint64_t)no << 3) | 2u);
    put_varint(b, n);
    put(b, p, n);
}
static void put_le(buf *b, size_t v) {
    uint8_t l[4] = { (uint8_t)v, (uint8_t)(v >> 8), (uint8_t)(v >> 16), (uint8_t)(v >> 24) };
    put(b, l, 4);
}

static void make_crx(buf *out, EVP_PKEY *signer, EVP_PKEY *owner, unsigned kind) {
    static const char zip[] = "PK the archive";
    unsigned char *key = NULL, *okey = NULL, dg[EVP_MAX_MD_SIZE], sig[1024];
    unsigned int dl = 0;
    size_t sl = sizeof sig;
    int kl = i2d_PUBKEY(signer, &key), ol = i2d_PUBKEY(owner, &okey);
    assert_int_equal(EVP_Digest(okey, (size_t)ol, dg, &dl, EVP_sha256(), NULL), 1);
    buf sd = { .n = 0 }, proof = { .n = 0 }, head = { .n = 0 }, msg = { .n = 0 };
    put_field(&sd, 1, dg, 16);
    put(&msg, "CRX3 SignedData", 16);
    put_le(&msg, sd.n);
    put(&msg, sd.d, sd.n);
    put(&msg, zip, sizeof zip);
    EVP_MD_CTX *m = EVP_MD_CTX_new();
    assert_int_equal(EVP_DigestSignInit(m, NULL, EVP_sha256(), NULL, signer), 1);
    assert_int_equal(EVP_DigestSign(m, sig, &sl, msg.d, msg.n), 1);
    EVP_MD_CTX_free(m);
    put_field(&proof, 1, key, (size_t)kl);
    put_field(&proof, 2, sig, sl);
    put_field(&head, kind, proof.d, proof.n);
    put_field(&head, 10000, sd.d, sd.n);
    out->n = 0;
    put(out, "Cr24\3\0\0\0", 8);
    put_le(out, head.n);
    put(out, head.d, head.n);
    put(out, zip, sizeof zip);
    OPENSSL_free(key);
    OPENSSL_free(okey);
}

static void test_crx_signature(void **state) {
    (void)state;
    EVP_PKEY *a = EVP_RSA_gen(2048), *e = EVP_EC_gen("P-256");
    char id[CWS_ID_LEN + 1], id2[CWS_ID_LEN + 1];
    buf b;
    make_crx(&b, a, a, 2);
    assert_int_equal(cws_crx_verify(b.d, b.n, id), CWS_OK);
    assert_int_equal(strlen(id), CWS_ID_LEN);
    assert_int_equal(cws_crx_id(b.d, b.n, id2), 1);
    assert_string_equal(id, id2);
    for (size_t i = 0; i < b.n; ++i) {       /* every single byte counts */
        b.d[i] ^= 1u;
        assert_int_not_equal(cws_crx_verify(b.d, b.n, id), CWS_OK);
        assert_string_equal(id, "");
        b.d[i] ^= 1u;
    }
    for (size_t n = 0; n < b.n; ++n) assert_int_not_equal(cws_crx_verify(b.d, n, id), CWS_OK);
    make_crx(&b, e, e, 3);
    assert_int_equal(cws_crx_verify(b.d, b.n, id), CWS_OK);
    make_crx(&b, e, a, 3);                   /* signed by e, claiming a's id */
    assert_int_equal(cws_crx_verify(b.d, b.n, id), CWS_ERR_SIGNATURE);
    assert_int_equal(cws_crx_verify((const uint8_t *)"PK\3\4aaaaaaaaaaaa", 16, id), CWS_ERR_FORMAT);
    assert_int_equal(cws_crx_verify(NULL, 0, id), CWS_ERR_FORMAT);
    EVP_PKEY_free(a);
    EVP_PKEY_free(e);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_item_id),
        cmocka_unit_test(test_crx_url),
        cmocka_unit_test(test_crx_signature),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
