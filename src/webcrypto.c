/* webcrypto -- the primitives behind crypto.subtle (spec/webcrypto.md). OpenSSL 3 EVP only. */
#include "webcrypto.h"
#include "webcrypto_rsa.h"

#include <string.h>

#include <openssl/bn.h>
#include <openssl/core_names.h>
#include <openssl/crypto.h>
#include <openssl/ec.h>
#include <openssl/evp.h>
#include <openssl/kdf.h>
#include <openssl/param_build.h>
#include <openssl/rand.h>
#include <openssl/x509.h>

static const char *const CURVE_NAME[WCR_CURVE_COUNT] = { "P-256", "P-384", "P-521" };
static const size_t SCALAR[WCR_CURVE_COUNT] = { 32, 48, 66 };
static const char *const HASH_NAME[WCR_HASH_COUNT] = { "SHA1", "SHA256", "SHA384", "SHA512" };
static const size_t HASH_LEN[WCR_HASH_COUNT] = { 20, 32, 48, 64 };

size_t wcr_scalar_len(wcr_curve c) { return ((unsigned)c < WCR_CURVE_COUNT) ? SCALAR[c] : 0; }
size_t wcr_point_len(wcr_curve c)  { return ((unsigned)c < WCR_CURVE_COUNT) ? 1 + 2 * SCALAR[c] : 0; }
size_t wcr_hash_len(wcr_hash h)    { return ((unsigned)h < WCR_HASH_COUNT) ? HASH_LEN[h] : 0; }

int wcr_random(uint8_t *out, size_t n) {
    if (out == NULL || n > (size_t)0x7fffffff) return -1;
    return (n == 0 || RAND_bytes(out, (int)n) == 1) ? 0 : -1;
}

/* An EC key from its parts: q always, d when given (a key pair). NULL on any invalid input. */
static EVP_PKEY *ec_key(wcr_curve c, const uint8_t *d, const uint8_t *q) {
    if ((unsigned)c >= WCR_CURVE_COUNT || q == NULL || q[0] != 4) return NULL;
    EVP_PKEY *pkey = NULL;
    BIGNUM *bn = (d != NULL) ? BN_bin2bn(d, (int)SCALAR[c], NULL) : NULL;
    OSSL_PARAM_BLD *b = OSSL_PARAM_BLD_new();
    OSSL_PARAM *params = NULL;
    EVP_PKEY_CTX *ctx = EVP_PKEY_CTX_new_from_name(NULL, "EC", NULL);
    if (b == NULL || ctx == NULL || (d != NULL && bn == NULL)
        || !OSSL_PARAM_BLD_push_utf8_string(b, OSSL_PKEY_PARAM_GROUP_NAME, CURVE_NAME[c], 0)
        || !OSSL_PARAM_BLD_push_octet_string(b, OSSL_PKEY_PARAM_PUB_KEY, q, 1 + 2 * SCALAR[c])
        || (bn != NULL && !OSSL_PARAM_BLD_push_BN(b, OSSL_PKEY_PARAM_PRIV_KEY, bn))
        || (params = OSSL_PARAM_BLD_to_param(b)) == NULL
        || EVP_PKEY_fromdata_init(ctx) <= 0
        || EVP_PKEY_fromdata(ctx, &pkey, d != NULL ? EVP_PKEY_KEYPAIR : EVP_PKEY_PUBLIC_KEY, params) <= 0)
        pkey = NULL;
    OSSL_PARAM_free(params);
    OSSL_PARAM_BLD_free(b);
    BN_clear_free(bn);
    EVP_PKEY_CTX_free(ctx);
    if (pkey == NULL) return NULL;
    /* The point must be on the curve (and the pair consistent): never trust remote bytes. */
    EVP_PKEY_CTX *chk = EVP_PKEY_CTX_new_from_pkey(NULL, pkey, NULL);
    int ok = chk != NULL && (d != NULL ? EVP_PKEY_pairwise_check(chk) : EVP_PKEY_public_check(chk)) == 1;
    EVP_PKEY_CTX_free(chk);
    if (!ok) { EVP_PKEY_free(pkey); return NULL; }
    return pkey;
}

/* d and q of a key into fixed-width buffers. */
static int ec_parts(EVP_PKEY *pkey, wcr_curve c, uint8_t *d, uint8_t *q) {
    size_t ql = 0;
    if (q != NULL && (EVP_PKEY_get_octet_string_param(pkey, OSSL_PKEY_PARAM_PUB_KEY, q, 1 + 2 * SCALAR[c], &ql) != 1
                      || ql != 1 + 2 * SCALAR[c] || q[0] != 4))
        return -1;
    if (d != NULL) {
        BIGNUM *bn = NULL;
        if (EVP_PKEY_get_bn_param(pkey, OSSL_PKEY_PARAM_PRIV_KEY, &bn) != 1) return -1;
        int ok = BN_bn2binpad(bn, d, (int)SCALAR[c]) == (int)SCALAR[c];
        BN_clear_free(bn);
        if (!ok) return -1;
    }
    return 0;
}

/* The curve an EC key is on, or WCR_CURVE_COUNT. */
static wcr_curve curve_of(EVP_PKEY *pkey) {
    char name[64];
    size_t n = 0;
    if (pkey == NULL || EVP_PKEY_get_base_id(pkey) != EVP_PKEY_EC
        || EVP_PKEY_get_utf8_string_param(pkey, OSSL_PKEY_PARAM_GROUP_NAME, name, sizeof name, &n) != 1)
        return WCR_CURVE_COUNT;
    static const char *const alias[WCR_CURVE_COUNT] = { "prime256v1", "secp384r1", "secp521r1" };
    for (int c = 0; c < WCR_CURVE_COUNT; ++c)
        if (strcmp(name, CURVE_NAME[c]) == 0 || strcmp(name, alias[c]) == 0) return (wcr_curve)c;
    return WCR_CURVE_COUNT;
}

int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q) {
    if ((unsigned)c >= WCR_CURVE_COUNT || d == NULL || q == NULL) return -1;
    EVP_PKEY *pkey = EVP_PKEY_Q_keygen(NULL, NULL, "EC", CURVE_NAME[c]);
    int rc = (pkey != NULL) ? ec_parts(pkey, c, d, q) : -1;
    EVP_PKEY_free(pkey);
    return rc;
}

int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen) {
    if ((unsigned)c >= WCR_CURVE_COUNT || q == NULL || qlen != 1 + 2 * SCALAR[c]) return -1;
    EVP_PKEY *pkey = ec_key(c, NULL, q);
    EVP_PKEY_free(pkey);
    return pkey != NULL ? 0 : -1;
}

int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q) {
    if (d == NULL) return -1;
    EVP_PKEY *pkey = ec_key(c, d, q);
    EVP_PKEY_free(pkey);
    return pkey != NULL ? 0 : -1;
}

int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z) {
    if (d == NULL || z == NULL || (unsigned)c >= WCR_CURVE_COUNT) return -1;
    /* the own public part is not needed to derive: rebuild it from a fresh check-free key */
    EVP_PKEY *peer = ec_key(c, NULL, peer_q);
    BIGNUM *bn = BN_bin2bn(d, (int)SCALAR[c], NULL);
    OSSL_PARAM_BLD *b = OSSL_PARAM_BLD_new();
    OSSL_PARAM *params = NULL;
    EVP_PKEY *own = NULL;
    EVP_PKEY_CTX *fc = EVP_PKEY_CTX_new_from_name(NULL, "EC", NULL);
    if (peer != NULL && bn != NULL && b != NULL && fc != NULL
        && OSSL_PARAM_BLD_push_utf8_string(b, OSSL_PKEY_PARAM_GROUP_NAME, CURVE_NAME[c], 0)
        && OSSL_PARAM_BLD_push_BN(b, OSSL_PKEY_PARAM_PRIV_KEY, bn)
        && (params = OSSL_PARAM_BLD_to_param(b)) != NULL
        && EVP_PKEY_fromdata_init(fc) > 0)
        (void)EVP_PKEY_fromdata(fc, &own, EVP_PKEY_KEYPAIR, params);
    OSSL_PARAM_free(params);
    OSSL_PARAM_BLD_free(b);
    BN_clear_free(bn);
    EVP_PKEY_CTX_free(fc);
    int rc = -1;
    EVP_PKEY_CTX *ctx = (own != NULL) ? EVP_PKEY_CTX_new_from_pkey(NULL, own, NULL) : NULL;
    size_t zl = SCALAR[c];
    if (ctx != NULL && EVP_PKEY_derive_init(ctx) > 0 && EVP_PKEY_derive_set_peer(ctx, peer) > 0
        && EVP_PKEY_derive(ctx, z, &zl) > 0 && zl == SCALAR[c])
        rc = 0;
    EVP_PKEY_CTX_free(ctx);
    EVP_PKEY_free(own);
    EVP_PKEY_free(peer);
    return rc;
}

/* r||s <-> DER, fixed width. */
static int p1363_from_der(const uint8_t *der, size_t n, size_t sl, uint8_t *sig) {
    const unsigned char *p = der;
    ECDSA_SIG *s = d2i_ECDSA_SIG(NULL, &p, (long)n);
    if (s == NULL) return -1;
    const BIGNUM *r = NULL, *ss = NULL;
    ECDSA_SIG_get0(s, &r, &ss);
    int ok = BN_bn2binpad(r, sig, (int)sl) == (int)sl && BN_bn2binpad(ss, sig + sl, (int)sl) == (int)sl;
    ECDSA_SIG_free(s);
    return ok ? 0 : -1;
}

int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q,
                   const uint8_t *msg, size_t n, uint8_t *sig) {
    if ((unsigned)h >= WCR_HASH_COUNT || sig == NULL || (msg == NULL && n != 0)) return -1;
    EVP_PKEY *pkey = ec_key(c, d, q);
    if (pkey == NULL) return -1;
    EVP_MD_CTX *mc = EVP_MD_CTX_new();
    uint8_t der[2 * WCR_MAX_SCALAR + 16];
    size_t dl = sizeof der;
    int rc = -1;
    if (mc != NULL && EVP_DigestSignInit_ex(mc, NULL, HASH_NAME[h], NULL, NULL, pkey, NULL) == 1
        && EVP_DigestSign(mc, der, &dl, msg != NULL ? msg : (const uint8_t *)"", n) == 1)
        rc = p1363_from_der(der, dl, SCALAR[c], sig);
    EVP_MD_CTX_free(mc);
    EVP_PKEY_free(pkey);
    return rc;
}

int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n,
                     const uint8_t *sig, size_t siglen) {
    if ((unsigned)c >= WCR_CURVE_COUNT || (unsigned)h >= WCR_HASH_COUNT || sig == NULL || (msg == NULL && n != 0))
        return -1;
    size_t sl = SCALAR[c];
    if (siglen != 2 * sl) return 0;                    /* WebCrypto: a wrong length is just "false" */
    EVP_PKEY *pkey = ec_key(c, NULL, q);
    if (pkey == NULL) return -1;
    ECDSA_SIG *s = ECDSA_SIG_new();
    BIGNUM *r = BN_bin2bn(sig, (int)sl, NULL), *ss = BN_bin2bn(sig + sl, (int)sl, NULL);
    unsigned char *der = NULL;
    int dl = -1, rc = -1;
    if (s != NULL && r != NULL && ss != NULL && ECDSA_SIG_set0(s, r, ss) == 1) {
        r = ss = NULL;                                 /* owned by s now */
        dl = i2d_ECDSA_SIG(s, &der);
    }
    EVP_MD_CTX *mc = EVP_MD_CTX_new();
    if (dl > 0 && mc != NULL && EVP_DigestVerifyInit_ex(mc, NULL, HASH_NAME[h], NULL, NULL, pkey, NULL) == 1) {
        int v = EVP_DigestVerify(mc, der, (size_t)dl, msg != NULL ? msg : (const uint8_t *)"", n);
        rc = (v == 1) ? 1 : 0;
    }
    EVP_MD_CTX_free(mc);
    OPENSSL_free(der);
    BN_free(r);
    BN_free(ss);
    ECDSA_SIG_free(s);
    EVP_PKEY_free(pkey);
    return rc;
}

int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *out) {
    if ((unsigned)h >= WCR_HASH_COUNT || out == NULL || (key == NULL && klen != 0) || (msg == NULL && n != 0))
        return -1;
    size_t ol = 0;
    static const uint8_t none[1] = { 0 };
    return (EVP_Q_mac(NULL, "HMAC", NULL, HASH_NAME[h], NULL, key != NULL ? key : none, klen,
                      msg != NULL ? msg : none, n, out, HASH_LEN[h], &ol) != NULL && ol == HASH_LEN[h]) ? 0 : -1;
}

static const EVP_CIPHER *aes(size_t klen, const char *mode) {
    static const char *const k16[3] = { "AES-128-GCM", "AES-128-CBC", "AES-128-CTR" };
    static const char *const k24[3] = { "AES-192-GCM", "AES-192-CBC", "AES-192-CTR" };
    static const char *const k32[3] = { "AES-256-GCM", "AES-256-CBC", "AES-256-CTR" };
    int m = (mode[0] == 'G') ? 0 : (mode[1] == 'B') ? 1 : 2;
    const char *name = (klen == 16) ? k16[m] : (klen == 24) ? k24[m] : (klen == 32) ? k32[m] : NULL;
    return (name != NULL) ? EVP_get_cipherbyname(name) : NULL;
}

int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,
                const uint8_t *aad, size_t aadlen, size_t tag_len, const uint8_t *in, size_t n,
                uint8_t *out, size_t cap, size_t *outlen) {
    const EVP_CIPHER *ci = (key != NULL) ? aes(klen, "GCM") : NULL;
    if (ci == NULL || iv == NULL || ivlen == 0 || ivlen > 1024 || tag_len < 4 || tag_len > 16
        || (aad == NULL && aadlen != 0) || (in == NULL && n != 0) || out == NULL || outlen == NULL
        || n > (size_t)0x7fffff00 || aadlen > (size_t)0x7fffffff)
        return -1;
    size_t body = enc ? n : (n >= tag_len ? n - tag_len : (size_t)-1);
    if (body == (size_t)-1 || cap < (enc ? n + tag_len : body)) return -1;
    EVP_CIPHER_CTX *cx = EVP_CIPHER_CTX_new();
    int l = 0, rc = -1;
    uint8_t tag[16];
    if (cx != NULL && EVP_CipherInit_ex(cx, ci, NULL, NULL, NULL, enc) == 1
        && EVP_CIPHER_CTX_ctrl(cx, EVP_CTRL_GCM_SET_IVLEN, (int)ivlen, NULL) == 1
        && EVP_CipherInit_ex(cx, NULL, NULL, key, iv, enc) == 1
        && (aadlen == 0 || EVP_CipherUpdate(cx, NULL, &l, aad, (int)aadlen) == 1)
        && (body == 0 || EVP_CipherUpdate(cx, out, &l, in, (int)body) == 1)) {
        if (enc) {
            int f = 0;
            if (EVP_CipherFinal_ex(cx, out + body, &f) == 1
                && EVP_CIPHER_CTX_ctrl(cx, EVP_CTRL_GCM_GET_TAG, (int)tag_len, tag) == 1) {
                memcpy(out + n, tag, tag_len);
                *outlen = n + tag_len;
                rc = 0;
            }
        } else {
            memcpy(tag, in + body, tag_len);
            int f = 0;
            if (EVP_CIPHER_CTX_ctrl(cx, EVP_CTRL_GCM_SET_TAG, (int)tag_len, tag) == 1
                && EVP_CipherFinal_ex(cx, out + body, &f) == 1) {
                *outlen = body;
                rc = 0;
            }
        }
    }
    if (rc != 0 && out != NULL && cap != 0) OPENSSL_cleanse(out, cap < n ? cap : n);
    EVP_CIPHER_CTX_free(cx);
    return rc;
}

int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, size_t n,
                uint8_t *out, size_t cap, size_t *outlen) {
    const EVP_CIPHER *ci = (key != NULL) ? aes(klen, "CBC") : NULL;
    if (ci == NULL || iv == NULL || (in == NULL && n != 0) || out == NULL || outlen == NULL
        || n > (size_t)0x7fffff00 || cap < n + 16)
        return -1;
    EVP_CIPHER_CTX *cx = EVP_CIPHER_CTX_new();
    int l = 0, f = 0, rc = -1;
    if (cx != NULL && EVP_CipherInit_ex(cx, ci, NULL, key, iv, enc) == 1
        && (n == 0 || EVP_CipherUpdate(cx, out, &l, in, (int)n) == 1)
        && EVP_CipherFinal_ex(cx, out + l, &f) == 1) {
        *outlen = (size_t)l + (size_t)f;
        rc = 0;
    }
    EVP_CIPHER_CTX_free(cx);
    return rc;
}

int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits,
                const uint8_t *in, size_t n, uint8_t *out) {
    const EVP_CIPHER *ci = (key != NULL) ? aes(klen, "CTR") : NULL;
    if (ci == NULL || counter == NULL || ctr_bits == 0 || ctr_bits > 128 || (in == NULL && n != 0)
        || out == NULL || n > (size_t)0x7fffff00)
        return -1;
    /* Blocks left before the low ctr_bits wrap; OpenSSL carries into the high bits, WebCrypto wraps:
     * the two agree only while no wrap happens, so a wrap is refused (fail closed). */
    if (ctr_bits < 64) {
        uint64_t low = 0;
        for (int i = 8; i < 16; ++i) low = (low << 8) | counter[i];
        uint64_t mask = (ctr_bits == 64) ? ~0ull : ((1ull << ctr_bits) - 1);
        uint64_t left = mask - (low & mask) + 1;      /* blocks usable including the current one */
        uint64_t blocks = ((uint64_t)n + 15) / 16;
        if (blocks > left) return -1;
    }
    EVP_CIPHER_CTX *cx = EVP_CIPHER_CTX_new();
    int l = 0, f = 0, rc = -1;
    if (cx != NULL && EVP_EncryptInit_ex(cx, ci, NULL, key, counter) == 1
        && (n == 0 || EVP_EncryptUpdate(cx, out, &l, in, (int)n) == 1)
        && EVP_EncryptFinal_ex(cx, out + l, &f) == 1)
        rc = 0;
    EVP_CIPHER_CTX_free(cx);
    return rc;
}

int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn,
             const uint8_t *info, size_t in, uint8_t *out, size_t outlen) {
    if ((unsigned)h >= WCR_HASH_COUNT || out == NULL || outlen == 0 || outlen > 255 * HASH_LEN[h]
        || (ikm == NULL && n != 0) || (salt == NULL && sn != 0) || (info == NULL && in != 0))
        return -1;
    EVP_KDF *kdf = EVP_KDF_fetch(NULL, "HKDF", NULL);
    EVP_KDF_CTX *kc = (kdf != NULL) ? EVP_KDF_CTX_new(kdf) : NULL;
    static uint8_t none[1];
    OSSL_PARAM p[5], *q = p;
    *q++ = OSSL_PARAM_construct_utf8_string(OSSL_KDF_PARAM_DIGEST, (char *)HASH_NAME[h], 0);
    *q++ = OSSL_PARAM_construct_octet_string(OSSL_KDF_PARAM_KEY, ikm != NULL ? (void *)ikm : none, n);
    *q++ = OSSL_PARAM_construct_octet_string(OSSL_KDF_PARAM_SALT, salt != NULL ? (void *)salt : none, sn);
    *q++ = OSSL_PARAM_construct_octet_string(OSSL_KDF_PARAM_INFO, info != NULL ? (void *)info : none, in);
    *q = OSSL_PARAM_construct_end();
    int rc = (kc != NULL && EVP_KDF_derive(kc, out, outlen, p) == 1) ? 0 : -1;
    EVP_KDF_CTX_free(kc);
    EVP_KDF_free(kdf);
    return rc;
}

int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn,
               unsigned iterations, uint8_t *out, size_t outlen) {
    if ((unsigned)h >= WCR_HASH_COUNT || iterations == 0 || iterations > 0x7fffffffu || out == NULL
        || outlen == 0 || outlen > 0x7fffffff || pn > 0x7fffffff || sn > 0x7fffffff
        || (pw == NULL && pn != 0) || (salt == NULL && sn != 0))
        return -1;
    const EVP_MD *md = EVP_get_digestbyname(HASH_NAME[h]);
    return (md != NULL && PKCS5_PBKDF2_HMAC((const char *)(pw != NULL ? pw : (const uint8_t *)""), (int)pn,
                                            salt != NULL ? salt : (const uint8_t *)"", (int)sn, (int)iterations,
                                            md, (int)outlen, out) == 1) ? 0 : -1;
}

int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len) {
    if (out == NULL || len == NULL) return -1;
    EVP_PKEY *pkey = ec_key(c, NULL, q);
    if (pkey == NULL) return -1;
    int n = i2d_PUBKEY(pkey, NULL), rc = -1;
    if (n > 0 && (size_t)n <= cap) {
        unsigned char *p = out;
        if (i2d_PUBKEY(pkey, &p) == n) { *len = (size_t)n; rc = 0; }
    }
    EVP_PKEY_free(pkey);
    return rc;
}

int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q) {
    if (der == NULL || c == NULL || q == NULL || n == 0 || n > WCR_MAX_DER) return -1;
    const unsigned char *p = der;
    EVP_PKEY *pkey = d2i_PUBKEY(NULL, &p, (long)n);
    wcr_curve got = curve_of(pkey);
    int rc = -1;
    if (got != WCR_CURVE_COUNT && p == der + n && ec_parts(pkey, got, NULL, q) == 0
        && wcr_ec_check(got, q, 1 + 2 * SCALAR[got]) == 0) {
        *c = got;
        rc = 0;
    }
    EVP_PKEY_free(pkey);
    return rc;
}

int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, size_t *len) {
    if (d == NULL || out == NULL || len == NULL) return -1;
    EVP_PKEY *pkey = ec_key(c, d, q);
    PKCS8_PRIV_KEY_INFO *p8 = (pkey != NULL) ? EVP_PKEY2PKCS8(pkey) : NULL;
    int rc = -1, n = (p8 != NULL) ? i2d_PKCS8_PRIV_KEY_INFO(p8, NULL) : -1;
    if (n > 0 && (size_t)n <= cap) {
        unsigned char *p = out;
        if (i2d_PKCS8_PRIV_KEY_INFO(p8, &p) == n) { *len = (size_t)n; rc = 0; }
    }
    PKCS8_PRIV_KEY_INFO_free(p8);
    EVP_PKEY_free(pkey);
    return rc;
}

int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q) {
    if (der == NULL || c == NULL || d == NULL || q == NULL || n == 0 || n > WCR_MAX_DER) return -1;
    const unsigned char *p = der;
    PKCS8_PRIV_KEY_INFO *p8 = d2i_PKCS8_PRIV_KEY_INFO(NULL, &p, (long)n);
    EVP_PKEY *pkey = (p8 != NULL && p == der + n) ? EVP_PKCS82PKEY(p8) : NULL;
    wcr_curve got = curve_of(pkey);
    int rc = -1;
    /* A PKCS#8 EC key may omit its public point; it is required here (WebCrypto exports it). */
    if (got != WCR_CURVE_COUNT && ec_parts(pkey, got, d, q) == 0 && wcr_ec_pair_check(got, d, q) == 0) {
        *c = got;
        rc = 0;
    }
    if (rc != 0) OPENSSL_cleanse(d, WCR_MAX_SCALAR);
    EVP_PKEY_free(pkey);
    PKCS8_PRIV_KEY_INFO_free(p8);
    return rc;
}

void wcr_prime(void) {
    (void)OPENSSL_init_crypto(OPENSSL_INIT_NO_LOAD_CONFIG | OPENSSL_INIT_ADD_ALL_CIPHERS
                              | OPENSSL_INIT_ADD_ALL_DIGESTS, NULL);
    uint8_t d[WCR_MAX_SCALAR], q[WCR_MAX_POINT], d2[WCR_MAX_SCALAR], q2[WCR_MAX_POINT], z[WCR_MAX_SCALAR];
    uint8_t buf[WCR_MAX_DER], sig[2 * WCR_MAX_SCALAR], k[32] = { 0 }, iv[16] = { 0 };
    size_t len = 0;
    wcr_curve c;
    for (int i = 0; i < WCR_CURVE_COUNT; ++i) {
        if (wcr_ec_generate((wcr_curve)i, d, q) != 0 || wcr_ec_generate((wcr_curve)i, d2, q2) != 0) continue;
        (void)wcr_ecdh((wcr_curve)i, d, q2, z);
        for (int h = 0; h < WCR_HASH_COUNT; ++h) {
            (void)wcr_ecdsa_sign((wcr_curve)i, (wcr_hash)h, d, q, k, 1, sig);
            (void)wcr_ecdsa_verify((wcr_curve)i, (wcr_hash)h, q, k, 1, sig, 2 * SCALAR[i]);
        }
        (void)wcr_spki_encode((wcr_curve)i, q, buf, sizeof buf, &len);
        (void)wcr_spki_decode(buf, len, &c, q2);
        (void)wcr_pkcs8_encode((wcr_curve)i, d, q, buf, sizeof buf, &len);
        (void)wcr_pkcs8_decode(buf, len, &c, d2, q2);
    }
    for (int h = 0; h < WCR_HASH_COUNT; ++h) {
        (void)wcr_hmac((wcr_hash)h, k, 32, k, 1, buf);
        (void)wcr_hkdf((wcr_hash)h, k, 32, k, 1, k, 1, buf, 32);
        (void)wcr_pbkdf2((wcr_hash)h, k, 1, k, 1, 1, buf, 32);
    }
    for (size_t kl = 16; kl <= 32; kl += 8) {
        (void)wcr_aes_gcm(1, k, kl, iv, 12, NULL, 0, 16, k, 16, buf, sizeof buf, &len);
        (void)wcr_aes_cbc(1, k, kl, iv, k, 16, buf, sizeof buf, &len);
        (void)wcr_aes_ctr(k, kl, iv, 128, k, 16, buf);
    }
    wrs_prime();
    (void)wcr_random(buf, 16);
    OPENSSL_cleanse(d, sizeof d);
    OPENSSL_cleanse(d2, sizeof d2);
}
