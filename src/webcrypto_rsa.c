/* webcrypto_rsa -- see include/webcrypto_rsa.h and spec/webcrypto.md ("RSA"). */
#include "webcrypto_rsa.h"

#include <string.h>

#include <openssl/bn.h>
#include <openssl/core_names.h>
#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/param_build.h>
#include <openssl/rsa.h>
#include <openssl/x509.h>

static const char *const HASH_NAME[WCR_HASH_COUNT] = { "SHA1", "SHA256", "SHA384", "SHA512" };
static const char *const PART[WRS_PARTS] = {
    OSSL_PKEY_PARAM_RSA_N, OSSL_PKEY_PARAM_RSA_E, OSSL_PKEY_PARAM_RSA_D, OSSL_PKEY_PARAM_RSA_FACTOR1,
    OSSL_PKEY_PARAM_RSA_FACTOR2, OSSL_PKEY_PARAM_RSA_EXPONENT1, OSSL_PKEY_PARAM_RSA_EXPONENT2,
    OSSL_PKEY_PARAM_RSA_COEFFICIENT1 };

static int encode(EVP_PKEY *k, int priv, wrs_key *out) {
    unsigned char *p = out->der;
    int n = -1;
    out->priv = priv;
    out->len = 0;
    if (priv) {
        PKCS8_PRIV_KEY_INFO *p8 = EVP_PKEY2PKCS8(k);
        n = p8 != NULL ? i2d_PKCS8_PRIV_KEY_INFO(p8, NULL) : -1;
        if (n > 0 && (size_t)n <= sizeof out->der) n = i2d_PKCS8_PRIV_KEY_INFO(p8, &p);
        else n = -1;
        PKCS8_PRIV_KEY_INFO_free(p8);
    } else {
        n = i2d_PUBKEY(k, NULL);
        if (n > 0 && (size_t)n <= sizeof out->der) n = i2d_PUBKEY(k, &p);
        else n = -1;
    }
    if (n <= 0) return -1;
    out->len = (size_t)n;
    return 0;
}

static EVP_PKEY *decode(const uint8_t *der, size_t n, int priv) {
    if (der == NULL || n == 0 || n > WRS_MAX_DER) return NULL;
    const unsigned char *p = der;
    EVP_PKEY *k = NULL;
    if (priv) {
        PKCS8_PRIV_KEY_INFO *p8 = d2i_PKCS8_PRIV_KEY_INFO(NULL, &p, (long)n);
        k = p8 != NULL ? EVP_PKCS82PKEY(p8) : NULL;
        PKCS8_PRIV_KEY_INFO_free(p8);
    } else {
        k = d2i_PUBKEY(NULL, &p, (long)n);
    }
    if (k != NULL && (p != der + n || !EVP_PKEY_is_a(k, "RSA"))) {
        EVP_PKEY_free(k);
        k = NULL;
    }
    return k;
}

static EVP_PKEY *key_of(const wrs_key *k, int priv) {
    return k != NULL && k->priv == priv ? decode(k->der, k->len, priv) : NULL;
}

/* The size a page may use, an odd exponent below the modulus, and private numbers that belong together. */
static int sound(EVP_PKEY *k, int priv) {
    int bits = EVP_PKEY_get_bits(k), ok = 0;
    BIGNUM *n = NULL, *e = NULL;
    if (bits < (int)WRS_MIN_BITS || bits > (int)WRS_MAX_BITS) return 0;
    if (EVP_PKEY_get_bn_param(k, PART[0], &n) == 1 && EVP_PKEY_get_bn_param(k, PART[1], &e) == 1)
        ok = BN_is_odd(n) && BN_is_odd(e) && BN_num_bits(e) > 1 && BN_num_bits(e) <= 64;
    BN_free(n);
    BN_free(e);
    if (!ok) return 0;
    if (priv) {
        EVP_PKEY_CTX *cx = EVP_PKEY_CTX_new_from_pkey(NULL, k, NULL);
        ok = cx != NULL && EVP_PKEY_pairwise_check(cx) == 1;
        EVP_PKEY_CTX_free(cx);
    }
    return ok;
}

static EVP_PKEY *generate(unsigned bits, unsigned e) {
    EVP_PKEY_CTX *cx = EVP_PKEY_CTX_new_from_name(NULL, "RSA", NULL);
    EVP_PKEY *k = NULL;
    size_t nb = bits;
    unsigned ee = e;
    OSSL_PARAM p[3] = { OSSL_PARAM_construct_size_t(OSSL_PKEY_PARAM_RSA_BITS, &nb),
                        OSSL_PARAM_construct_uint(OSSL_PKEY_PARAM_RSA_E, &ee), OSSL_PARAM_construct_end() };
    if (cx == NULL || EVP_PKEY_keygen_init(cx) != 1 || EVP_PKEY_CTX_set_params(cx, p) != 1
        || EVP_PKEY_generate(cx, &k) != 1) k = NULL;
    EVP_PKEY_CTX_free(cx);
    return k;
}

int wrs_generate(unsigned bits, unsigned e, wrs_key *priv, wrs_key *pub) {
    if (priv == NULL || pub == NULL || bits < 2048 || bits > WRS_MAX_BITS || bits % 8 != 0
        || (e != 3 && e != 65537)) return -1;
    EVP_PKEY *k = generate(bits, e);
    int rc = k != NULL && encode(k, 1, priv) == 0 && encode(k, 0, pub) == 0 ? 0 : -1;
    EVP_PKEY_free(k);
    return rc;
}

int wrs_import(const uint8_t *der, size_t n, int priv, wrs_key *out) {
    if (out == NULL) return -1;
    EVP_PKEY *k = decode(der, n, priv);
    int rc = k != NULL && sound(k, priv) && encode(k, priv, out) == 0 ? 0 : -1;
    if (rc != 0) memset(out, 0, sizeof *out);
    EVP_PKEY_free(k);
    return rc;
}

int wrs_parts(const wrs_key *k, wrs_part out[WRS_PARTS], size_t *count) {
    if (k == NULL || out == NULL || count == NULL) return -1;
    EVP_PKEY *pk = key_of(k, k->priv);
    size_t want = k->priv ? WRS_PARTS : 2, i = 0;
    for (; pk != NULL && i < want; ++i) {
        BIGNUM *v = NULL;
        int ok = EVP_PKEY_get_bn_param(pk, PART[i], &v) == 1 && BN_num_bytes(v) <= (int)WRS_MAX_MOD;
        out[i].n = ok ? (size_t)BN_bn2bin(v, out[i].b) : 0;
        BN_clear_free(v);
        if (!ok || out[i].n == 0) break;
    }
    EVP_PKEY_free(pk);
    *count = i;
    return pk != NULL && i == want ? 0 : -1;
}

int wrs_from_parts(const wrs_part *in, size_t count, wrs_key *out) {
    if (in == NULL || out == NULL || (count != 2 && count != WRS_PARTS)) return -1;
    OSSL_PARAM_BLD *b = OSSL_PARAM_BLD_new();
    BIGNUM *v[WRS_PARTS] = { NULL };
    int ok = b != NULL, priv = count == WRS_PARTS;
    for (size_t i = 0; ok && i < count; ++i) {
        ok = in[i].n > 0 && in[i].n <= WRS_MAX_MOD && (v[i] = BN_bin2bn(in[i].b, (int)in[i].n, NULL)) != NULL
          && OSSL_PARAM_BLD_push_BN(b, PART[i], v[i]) == 1;
    }
    OSSL_PARAM *p = ok ? OSSL_PARAM_BLD_to_param(b) : NULL;
    EVP_PKEY_CTX *cx = p != NULL ? EVP_PKEY_CTX_new_from_name(NULL, "RSA", NULL) : NULL;
    EVP_PKEY *k = NULL;
    int rc = cx != NULL && EVP_PKEY_fromdata_init(cx) == 1
          && EVP_PKEY_fromdata(cx, &k, priv ? EVP_PKEY_KEYPAIR : EVP_PKEY_PUBLIC_KEY, p) == 1
          && sound(k, priv) && encode(k, priv, out) == 0 ? 0 : -1;
    if (rc != 0) memset(out, 0, sizeof *out);
    EVP_PKEY_free(k);
    EVP_PKEY_CTX_free(cx);
    OSSL_PARAM_free(p);
    OSSL_PARAM_BLD_free(b);
    for (size_t i = 0; i < WRS_PARTS; ++i) BN_clear_free(v[i]);
    return rc;
}

static int oaep(int enc, const wrs_key *key, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *in, size_t n,
                uint8_t *out, size_t *outlen) {
    if ((unsigned)h >= WCR_HASH_COUNT || out == NULL || outlen == NULL || (in == NULL && n != 0)
        || (label == NULL && ln != 0) || ln > 65536 || n > WRS_MAX_MOD) return -1;
    static uint8_t none[1];
    EVP_PKEY *k = key_of(key, !enc);
    EVP_PKEY_CTX *cx = k != NULL ? EVP_PKEY_CTX_new_from_pkey(NULL, k, NULL) : NULL;
    OSSL_PARAM p[5] = {
        OSSL_PARAM_construct_utf8_string(OSSL_ASYM_CIPHER_PARAM_PAD_MODE, (char *)(uintptr_t)OSSL_PKEY_RSA_PAD_MODE_OAEP, 0),
        OSSL_PARAM_construct_utf8_string(OSSL_ASYM_CIPHER_PARAM_OAEP_DIGEST, (char *)(uintptr_t)HASH_NAME[h], 0),
        OSSL_PARAM_construct_utf8_string(OSSL_ASYM_CIPHER_PARAM_MGF1_DIGEST, (char *)(uintptr_t)HASH_NAME[h], 0),
        OSSL_PARAM_construct_end(), OSSL_PARAM_construct_end() };
    if (ln != 0) p[3] = OSSL_PARAM_construct_octet_string(OSSL_ASYM_CIPHER_PARAM_OAEP_LABEL, (void *)(uintptr_t)label, ln);
    size_t cap = WRS_MAX_MOD;
    const uint8_t *src = in != NULL ? in : none;
    int ok = cx != NULL
          && (enc ? EVP_PKEY_encrypt_init_ex(cx, p) : EVP_PKEY_decrypt_init_ex(cx, p)) == 1
          && (enc ? EVP_PKEY_encrypt(cx, out, &cap, src, n) : EVP_PKEY_decrypt(cx, out, &cap, src, n)) == 1;
    *outlen = ok ? cap : 0;
    EVP_PKEY_CTX_free(cx);
    EVP_PKEY_free(k);
    return ok ? 0 : -1;
}

int wrs_encrypt(const wrs_key *pub, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *in, size_t n,
                uint8_t *out, size_t *outlen) {
    return oaep(1, pub, h, label, ln, in, n, out, outlen);
}

int wrs_decrypt(const wrs_key *priv, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *in, size_t n,
                uint8_t *out, size_t *outlen) {
    return oaep(0, priv, h, label, ln, in, n, out, outlen);
}

/* sig NULL while signing: *siglen is the room. Returns as wrs_verify; signing 1 = done. */
static int signature(int make, const wrs_key *key, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t n,
                     uint8_t *sig, size_t *siglen) {
    if ((s != WRS_PKCS1 && s != WRS_PSS) || (unsigned)h >= WCR_HASH_COUNT || sig == NULL || siglen == NULL
        || (msg == NULL && n != 0) || salt < 0 || salt > (int)WRS_MAX_MOD) return -1;
    static const uint8_t none[1] = { 0 };
    EVP_PKEY *k = key_of(key, make);
    EVP_MD_CTX *m = k != NULL ? EVP_MD_CTX_new() : NULL;
    OSSL_PARAM p[4] = {
        OSSL_PARAM_construct_utf8_string(OSSL_SIGNATURE_PARAM_PAD_MODE,
            (char *)(uintptr_t)(s == WRS_PSS ? OSSL_PKEY_RSA_PAD_MODE_PSS : OSSL_PKEY_RSA_PAD_MODE_PKCSV15), 0),
        OSSL_PARAM_construct_end(), OSSL_PARAM_construct_end(), OSSL_PARAM_construct_end() };
    if (s == WRS_PSS) {
        p[1] = OSSL_PARAM_construct_utf8_string(OSSL_SIGNATURE_PARAM_MGF1_DIGEST, (char *)(uintptr_t)HASH_NAME[h], 0);
        p[2] = OSSL_PARAM_construct_int(OSSL_SIGNATURE_PARAM_PSS_SALTLEN, &salt);
    }
    int rc = -1;
    if (msg == NULL) msg = none;
    if (m != NULL && make) {
        if (EVP_DigestSignInit_ex(m, NULL, HASH_NAME[h], NULL, NULL, k, p) == 1)
            rc = EVP_DigestSign(m, sig, siglen, msg, n) == 1 ? 1 : -1;
    } else if (m != NULL && EVP_DigestVerifyInit_ex(m, NULL, HASH_NAME[h], NULL, NULL, k, p) == 1) {
        rc = EVP_DigestVerify(m, sig, *siglen, msg, n) == 1;
    }
    EVP_MD_CTX_free(m);
    EVP_PKEY_free(k);
    return rc;
}

int wrs_sign(const wrs_key *priv, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t n,
             uint8_t *sig, size_t *siglen) {
    if (siglen == NULL) return -1;
    *siglen = WRS_MAX_MOD;
    if (signature(1, priv, s, h, salt, msg, n, sig, siglen) == 1) return 0;
    *siglen = 0;
    return -1;
}

int wrs_verify(const wrs_key *pub, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t n,
               const uint8_t *sig, size_t siglen) {
    return signature(0, pub, s, h, salt, msg, n, (uint8_t *)(uintptr_t)sig, &siglen);
}

void wrs_prime(void) {
    wrs_key a, b;
    uint8_t out[WRS_MAX_MOD] = { 0 }, back[WRS_MAX_MOD];
    size_t n = 0, m = 0;
    EVP_PKEY *k = generate(1024, 65537);      /* small: this runs in every worker before its first page */
    if (k != NULL && encode(k, 1, &a) == 0 && encode(k, 0, &b) == 0) {
        for (int h = 0; h < WCR_HASH_COUNT; ++h) {
            if (wrs_encrypt(&b, (wcr_hash)h, NULL, 0, out, 1, out, &n) == 0)
                (void)wrs_decrypt(&a, (wcr_hash)h, NULL, 0, out, n, back, &m);
            for (int s = WRS_PKCS1; s <= WRS_PSS; ++s)
                if (wrs_sign(&a, (wrs_scheme)s, (wcr_hash)h, 20, back, 1, out, &n) == 0)
                    (void)wrs_verify(&b, (wrs_scheme)s, (wcr_hash)h, 20, back, 1, out, n);
        }
        wrs_key c;
        (void)wrs_import(a.der, a.len, 1, &c);
        OPENSSL_cleanse(&c, sizeof c);
    }
    EVP_PKEY_free(k);
    OPENSSL_cleanse(&a, sizeof a);
}
