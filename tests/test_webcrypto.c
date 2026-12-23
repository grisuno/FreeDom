/* test_webcrypto -- spec/webcrypto.md. Known-answer vectors where a standard publishes one. */
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "webcrypto.h"
#include "webcrypto_rsa.h"

static size_t unhex(const char *h, uint8_t *out) {
    size_t n = 0;
    for (; h[0] && h[1]; h += 2) {
        unsigned v;
        char b[3] = { h[0], h[1], 0 };
        v = (unsigned)strtoul(b, NULL, 16);
        out[n++] = (uint8_t)v;
    }
    return n;
}

static void test_sizes(void **st) {
    (void)st;
    assert_int_equal(wcr_scalar_len(WCR_P256), 32);
    assert_int_equal(wcr_point_len(WCR_P384), 97);
    assert_int_equal(wcr_point_len(WCR_P521), 133);
    assert_int_equal(wcr_scalar_len(WCR_CURVE_COUNT), 0);
    assert_int_equal(wcr_hash_len(WCR_SHA384), 48);
}

/* RFC 4231 test case 2. */
static void test_hmac(void **st) {
    (void)st;
    uint8_t out[64], want[64];
    assert_int_equal(wcr_hmac(WCR_SHA256, (const uint8_t *)"Jefe", 4,
                              (const uint8_t *)"what do ya want for nothing?", 28, out), 0);
    unhex("5bdcc146bf60754e6a042426089575c75a003f089d2739839dec58b964ec3843", want);
    assert_memory_equal(out, want, 32);
}

/* RFC 5869 test case 1. */
static void test_hkdf(void **st) {
    (void)st;
    uint8_t ikm[22], salt[13], info[10], out[42], want[42];
    memset(ikm, 0x0b, sizeof ikm);
    unhex("000102030405060708090a0b0c", salt);
    unhex("f0f1f2f3f4f5f6f7f8f9", info);
    assert_int_equal(wcr_hkdf(WCR_SHA256, ikm, 22, salt, 13, info, 10, out, 42), 0);
    unhex("3cb25f25faacd57a90434f64d0362f2a2d2d0a90cf1a5a4c5db02d56ecc4c5bf34007208d5b887185865", want);
    assert_memory_equal(out, want, 42);
}

/* RFC 6070 (SHA-1), 2 iterations. */
static void test_pbkdf2(void **st) {
    (void)st;
    uint8_t out[20], want[20];
    assert_int_equal(wcr_pbkdf2(WCR_SHA1, (const uint8_t *)"password", 8, (const uint8_t *)"salt", 4, 2, out, 20), 0);
    unhex("ea6c014dc72d6f8ccd1ed92ace1d41f0d8de8957", want);
    assert_memory_equal(out, want, 20);
    assert_int_equal(wcr_pbkdf2(WCR_SHA1, (const uint8_t *)"p", 1, (const uint8_t *)"s", 1, 0, out, 20), -1);
}

/* NIST GCM test case 3 (AES-128), then a tamper. */
static void test_aes_gcm(void **st) {
    (void)st;
    uint8_t key[16], iv[12], pt[64], want[80], out[96], back[96];
    unhex("feffe9928665731c6d6a8f9467308308", key);
    unhex("cafebabefacedbaddecaf888", iv);
    size_t n = unhex("d9313225f88406e5a55909c5aff5269a86a7a9531534f7da2e4c303d8a318a721c3c0c95956809532fcf0e2449a6b525b16aedf5aa0de657ba637b391aafd255", pt);
    unhex("42831ec2217774244b7221b784d0d49ce3aa212f2c02a4e035c17e2329aca12e21d514b25466931c7d8f6a5aac84aa051ba30b396a0aac973d58e091473f59854d5c2af327cd64a62cf35abd2ba6fab4", want);
    size_t ol = 0;
    assert_int_equal(wcr_aes_gcm(1, key, 16, iv, 12, NULL, 0, 16, pt, n, out, sizeof out, &ol), 0);
    assert_int_equal(ol, n + 16);
    assert_memory_equal(out, want, n + 16);
    size_t bl = 0;
    assert_int_equal(wcr_aes_gcm(0, key, 16, iv, 12, NULL, 0, 16, out, ol, back, sizeof back, &bl), 0);
    assert_int_equal(bl, n);
    assert_memory_equal(back, pt, n);
    out[3] ^= 1;
    assert_int_equal(wcr_aes_gcm(0, key, 16, iv, 12, NULL, 0, 16, out, ol, back, sizeof back, &bl), -1);
    assert_int_equal(wcr_aes_gcm(1, key, 15, iv, 12, NULL, 0, 16, pt, n, out, sizeof out, &ol), -1);
}

static void test_aes_cbc_ctr(void **st) {
    (void)st;
    uint8_t key[32], iv[16], msg[37], ct[64], back[64];
    memset(key, 7, sizeof key); memset(iv, 9, sizeof iv); memset(msg, 'm', sizeof msg);
    size_t cl = 0, bl = 0;
    assert_int_equal(wcr_aes_cbc(1, key, 32, iv, msg, 37, ct, sizeof ct, &cl), 0);
    assert_int_equal(cl, 48);
    assert_int_equal(wcr_aes_cbc(0, key, 32, iv, ct, cl, back, sizeof back, &bl), 0);
    assert_int_equal(bl, 37);
    assert_memory_equal(back, msg, 37);
    uint8_t c2[37], b2[37];
    assert_int_equal(wcr_aes_ctr(key, 16, iv, 64, msg, 37, c2), 0);
    assert_int_equal(wcr_aes_ctr(key, 16, iv, 64, c2, 37, b2), 0);
    assert_memory_equal(b2, msg, 37);
    uint8_t top[16];
    memset(top, 0xff, sizeof top);                  /* 1 counter bit at its max: the 2nd block wraps */
    assert_int_equal(wcr_aes_ctr(key, 16, top, 1, msg, 37, c2), -1);
    assert_int_equal(wcr_aes_ctr(key, 16, top, 1, msg, 16, c2), 0);
}

static void test_ecdh_agree(void **st) {
    (void)st;
    for (int c = 0; c < WCR_CURVE_COUNT; ++c) {
        size_t sl = wcr_scalar_len((wcr_curve)c);
        uint8_t da[WCR_MAX_SCALAR], qa[WCR_MAX_POINT], db[WCR_MAX_SCALAR], qb[WCR_MAX_POINT];
        uint8_t za[WCR_MAX_SCALAR], zb[WCR_MAX_SCALAR];
        assert_int_equal(wcr_ec_generate((wcr_curve)c, da, qa), 0);
        assert_int_equal(wcr_ec_generate((wcr_curve)c, db, qb), 0);
        assert_int_equal(qa[0], 4);
        assert_int_equal(wcr_ec_check((wcr_curve)c, qa, wcr_point_len((wcr_curve)c)), 0);
        assert_int_equal(wcr_ec_pair_check((wcr_curve)c, da, qa), 0);
        assert_int_equal(wcr_ec_pair_check((wcr_curve)c, da, qb), -1);
        assert_int_equal(wcr_ecdh((wcr_curve)c, da, qb, za), 0);
        assert_int_equal(wcr_ecdh((wcr_curve)c, db, qa, zb), 0);
        assert_memory_equal(za, zb, sl);
        qb[5] ^= 1;                                  /* off the curve */
        assert_int_equal(wcr_ec_check((wcr_curve)c, qb, wcr_point_len((wcr_curve)c)), -1);
        assert_int_equal(wcr_ecdh((wcr_curve)c, da, qb, za), -1);
    }
}

static void test_ecdsa(void **st) {
    (void)st;
    uint8_t d[WCR_MAX_SCALAR], q[WCR_MAX_POINT], sig[2 * WCR_MAX_SCALAR];
    assert_int_equal(wcr_ec_generate(WCR_P256, d, q), 0);
    const uint8_t msg[] = "attest";
    assert_int_equal(wcr_ecdsa_sign(WCR_P256, WCR_SHA256, d, q, msg, 6, sig), 0);
    assert_int_equal(wcr_ecdsa_verify(WCR_P256, WCR_SHA256, q, msg, 6, sig, 64), 1);
    assert_int_equal(wcr_ecdsa_verify(WCR_P256, WCR_SHA256, q, (const uint8_t *)"attesT", 6, sig, 64), 0);
    assert_int_equal(wcr_ecdsa_verify(WCR_P256, WCR_SHA256, q, msg, 6, sig, 63), 0);
}

static void test_der(void **st) {
    (void)st;
    uint8_t d[WCR_MAX_SCALAR], q[WCR_MAX_POINT], der[WCR_MAX_DER], d2[WCR_MAX_SCALAR], q2[WCR_MAX_POINT];
    size_t len = 0;
    wcr_curve c = WCR_CURVE_COUNT;
    assert_int_equal(wcr_ec_generate(WCR_P384, d, q), 0);
    assert_int_equal(wcr_spki_encode(WCR_P384, q, der, sizeof der, &len), 0);
    assert_int_equal(wcr_spki_decode(der, len, &c, q2), 0);
    assert_int_equal(c, WCR_P384);
    assert_memory_equal(q, q2, 97);
    assert_int_equal(wcr_pkcs8_encode(WCR_P384, d, q, der, sizeof der, &len), 0);
    c = WCR_CURVE_COUNT;
    assert_int_equal(wcr_pkcs8_decode(der, len, &c, d2, q2), 0);
    assert_int_equal(c, WCR_P384);
    assert_memory_equal(d, d2, 48);
    assert_memory_equal(q, q2, 97);
    assert_int_equal(wcr_spki_decode(der, 5, &c, q2), -1);
}

/* RSA: what a key gives back is itself; a mixed-up, damaged or too small key is refused. */
static void test_rsa_keys(void **st) {
    (void)st;
    static wrs_key a, b, c, d;
    static wrs_part p[WRS_PARTS], q[WRS_PARTS];
    size_t n = 0, m = 0;
    assert_int_equal(wrs_generate(2048, 65537, &a, &b), 0);
    assert_int_equal(wrs_import(a.der, a.len, 1, &c), 0);
    assert_int_equal(c.len, a.len);
    assert_memory_equal(c.der, a.der, a.len);
    assert_int_equal(wrs_import(a.der, a.len, 0, &c), -1);
    assert_int_equal(wrs_import(b.der, b.len, 1, &c), -1);
    assert_int_equal(wrs_import(b.der, b.len - 1, 0, &c), -1);
    assert_int_equal(wrs_parts(&a, p, &n), 0);
    assert_int_equal(n, WRS_PARTS);
    assert_int_equal(wrs_from_parts(p, n, &c), 0);
    assert_memory_equal(c.der, a.der, a.len);
    assert_int_equal(wrs_from_parts(p, 2, &c), 0);
    assert_int_equal(c.len, b.len);
    assert_memory_equal(c.der, b.der, b.len);
    p[2].b[p[2].n - 1] ^= 2u;                       /* d does not belong to n */
    assert_int_equal(wrs_from_parts(p, n, &c), -1);
    p[2].b[p[2].n - 1] ^= 2u;
    assert_int_equal(wrs_generate(2048, 3, &c, &d), 0);
    assert_int_equal(wrs_parts(&d, q, &m), 0);
    assert_int_equal(m, 2);
    assert_int_equal(q[1].n, 1);
    p[0] = q[0];                                     /* another key's modulus */
    assert_int_equal(wrs_from_parts(p, n, &c), -1);
    assert_int_equal(wrs_generate(1024, 65537, &c, &d), -1);
    assert_int_equal(wrs_generate(2048, 17, &c, &d), -1);
    p[0].n = 64;                                     /* 512 bits */
    assert_int_equal(wrs_from_parts(p, 2, &c), -1);
}

static void test_rsa_ops(void **st) {
    (void)st;
    static wrs_key a, b;
    uint8_t ct[WRS_MAX_MOD], pt[WRS_MAX_MOD], msg[300];
    size_t n = 0, m = 0;
    for (size_t i = 0; i < sizeof msg; ++i) msg[i] = (uint8_t)i;
    assert_int_equal(wrs_generate(2048, 65537, &a, &b), 0);
    for (int h = 0; h < WCR_HASH_COUNT; ++h) {
        size_t max = 256 - 2 * wcr_hash_len((wcr_hash)h) - 2;
        assert_int_equal(wrs_encrypt(&b, (wcr_hash)h, msg, 5, msg, max, ct, &n), 0);
        assert_int_equal(n, 256);
        assert_int_equal(wrs_decrypt(&a, (wcr_hash)h, msg, 5, ct, n, pt, &m), 0);
        assert_int_equal(m, max);
        assert_memory_equal(pt, msg, max);
        assert_int_equal(wrs_decrypt(&a, (wcr_hash)h, msg, 4, ct, n, pt, &m), -1);
        assert_int_equal(wrs_encrypt(&b, (wcr_hash)h, NULL, 0, msg, max + 1, ct, &n), -1);
        for (int s = WRS_PKCS1; s <= WRS_PSS; ++s) {
            assert_int_equal(wrs_sign(&a, (wrs_scheme)s, (wcr_hash)h, 0, msg, sizeof msg, ct, &n), 0);
            assert_int_equal(wrs_verify(&b, (wrs_scheme)s, (wcr_hash)h, 0, msg, sizeof msg, ct, n), 1);
            assert_int_equal(wrs_verify(&b, (wrs_scheme)s, (wcr_hash)h, 0, msg, sizeof msg - 1, ct, n), 0);
            assert_int_equal(wrs_verify(&b, (wrs_scheme)(3 - s), (wcr_hash)h, 0, msg, sizeof msg, ct, n), 0);
            assert_int_equal(wrs_verify(&b, (wrs_scheme)s, (wcr_hash)h, 0, msg, sizeof msg, ct, n - 1), 0);
        }
    }
    assert_int_equal(wrs_sign(&b, WRS_PSS, WCR_SHA256, 32, msg, 1, ct, &n), -1);   /* a public key signs nothing */
    assert_int_equal(wrs_encrypt(&a, WCR_SHA256, NULL, 0, msg, 1, ct, &n), -1);
}

int main(void) {
    wcr_prime();
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_sizes), cmocka_unit_test(test_hmac), cmocka_unit_test(test_hkdf),
        cmocka_unit_test(test_pbkdf2), cmocka_unit_test(test_aes_gcm), cmocka_unit_test(test_aes_cbc_ctr),
        cmocka_unit_test(test_ecdh_agree), cmocka_unit_test(test_ecdsa), cmocka_unit_test(test_der),
        cmocka_unit_test(test_rsa_keys),
        cmocka_unit_test(test_rsa_ops),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
