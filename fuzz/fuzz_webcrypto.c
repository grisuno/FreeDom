/* webcrypto (spec/webcrypto.md) over hostile key material and ciphertext -- what a page hands to
 * importKey/decrypt/verify. Oracles: an accepted SPKI/PKCS#8 re-encodes to DER that decodes to the
 * same curve and point; an accepted raw point passes wcr_ec_check again after the round trip;
 * GCM/CBC encrypt-then-decrypt returns the plaintext and a flipped GCM byte never authenticates;
 * CTR is an involution. */
#include "webcrypto.h"
#include "webcrypto_rsa.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 1024u

static void check_keys(const uint8_t *data, size_t size) {
    wcr_curve c;
    uint8_t q[WCR_MAX_POINT], d[WCR_MAX_SCALAR], q2[WCR_MAX_POINT], der[WCR_MAX_DER];
    size_t len = 0;
    if (wcr_spki_decode(data, size, &c, q) == 0) {
        if (wcr_ec_check(c, q, wcr_point_len(c)) != 0) abort();
        if (wcr_spki_encode(c, q, der, sizeof der, &len) != 0) abort();
        wcr_curve c2;
        if (wcr_spki_decode(der, len, &c2, q2) != 0 || c2 != c || memcmp(q, q2, wcr_point_len(c)) != 0) abort();
    }
    if (wcr_pkcs8_decode(data, size, &c, d, q) == 0) {
        if (wcr_ec_pair_check(c, d, q) != 0) abort();
        uint8_t d2[WCR_MAX_SCALAR];
        wcr_curve c2;
        if (wcr_pkcs8_encode(c, d, q, der, sizeof der, &len) != 0) abort();
        if (wcr_pkcs8_decode(der, len, &c2, d2, q2) != 0 || c2 != c ||
            memcmp(d, d2, wcr_scalar_len(c)) != 0 || memcmp(q, q2, wcr_point_len(c)) != 0) abort();
    }
    for (int k = 0; k < WCR_CURVE_COUNT; k++) {
        wcr_curve cc = (wcr_curve)k;
        if (size == wcr_point_len(cc) && wcr_ec_check(cc, data, size) == 0) {
            if (wcr_spki_encode(cc, data, der, sizeof der, &len) != 0) abort();
            if (wcr_spki_decode(der, len, &c, q2) != 0 || c != cc || memcmp(q2, data, size) != 0) abort();
        }
    }
}

/* An accepted RSA key is a fixed point of import, and its numbers rebuild it. */
static void check_rsa(const uint8_t *data, size_t size) {
    static wrs_key k, k2;
    static wrs_part p[WRS_PARTS];
    size_t n = 0;
    for (int priv = 0; priv < 2; ++priv) {
        if (wrs_import(data, size, priv, &k) != 0) continue;
        if (wrs_import(k.der, k.len, priv, &k2) != 0 || k2.len != k.len || memcmp(k.der, k2.der, k.len) != 0) abort();
        if (wrs_parts(&k, p, &n) != 0 || wrs_from_parts(p, n, &k2) != 0 || k2.len != k.len
            || memcmp(k.der, k2.der, k.len) != 0) abort();
    }
}

static void check_ciphers(const uint8_t *data, size_t size) {
    if (size < 34) return;
    size_t klen = (data[0] % 3u == 0) ? 16 : (data[0] % 3u == 1) ? 24 : 32;
    const uint8_t *key = data + 1;              /* 32 bytes always available */
    const uint8_t *iv = data + 1;               /* 16 bytes */
    const uint8_t *msg = data + 33;
    size_t n = size - 33;
    if (n > MAXN) n = MAXN;
    static uint8_t ct[MAXN + 32], pt[MAXN + 32];
    size_t cl = 0, pl = 0;
    size_t tag = 4 + (data[0] % 13u);
    size_t ivlen = 1 + (data[0] % 16u);
    /* hostile ciphertext: must fail or produce at most n - tag bytes, never crash */
    if (n >= tag) (void)wcr_aes_gcm(0, key, klen, iv, ivlen, NULL, 0, tag, msg, n, pt, sizeof pt, &pl);
    if (wcr_aes_gcm(1, key, klen, iv, ivlen, data, 3, tag, msg, n, ct, sizeof ct, &cl) == 0) {
        if (cl != n + tag) abort();
        if (wcr_aes_gcm(0, key, klen, iv, ivlen, data, 3, tag, ct, cl, pt, sizeof pt, &pl) != 0 ||
            pl != n || memcmp(pt, msg, n) != 0) abort();
        ct[data[1] % cl] ^= 1u;
        if (wcr_aes_gcm(0, key, klen, iv, ivlen, data, 3, tag, ct, cl, pt, sizeof pt, &pl) == 0) abort();
    }
    (void)wcr_aes_cbc(0, key, klen, iv, msg, n, pt, sizeof pt, &pl);
    if (wcr_aes_cbc(1, key, klen, iv, msg, n, ct, sizeof ct, &cl) == 0) {
        if (cl != (n / 16 + 1) * 16) abort();
        if (wcr_aes_cbc(0, key, klen, iv, ct, cl, pt, sizeof pt, &pl) != 0 || pl != n || memcmp(pt, msg, n) != 0)
            abort();
    }
    unsigned bits = 1 + (data[2] % 128u);
    if (wcr_aes_ctr(key, klen, iv, bits, msg, n, ct) == 0) {
        if (wcr_aes_ctr(key, klen, iv, bits, ct, n, pt) != 0 || memcmp(pt, msg, n) != 0) abort();
    }
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size == 0 || size > 4096) return 0;
    check_keys(data, size);
    check_rsa(data, size);
    check_ciphers(data, size);
    return 0;
}
