/* js_crypto -- crypto.subtle over the webcrypto primitives (spec/webcrypto.md).
 *
 * The natives work on ArrayBuffers only and live on a host object the shim takes and then
 * deletes; the shim gives the page SubtleCrypto/CryptoKey with Firefox's shape. Key material
 * lives in a WeakMap of the shim's closure, compiled without source (jn_host_eval): a page can
 * hold a CryptoKey but never reach its bytes unless the key is extractable and it exports it. */
#include "js_crypto.h"
#include "webcrypto.h"
#include "webcrypto_rsa.h"

#include <string.h>

#include "quickjs.h"
#include "js_native_internal.h"

#include <openssl/crypto.h>

#define JCR_MAX_DATA ((size_t)256u * 1024u * 1024u)   /* one operation's input, as the JS heap allows */

/* Bytes of an ArrayBuffer argument; NULL (and *n 0) when it is not one. */
static const uint8_t *ab(JSContext *ctx, JSValueConst v, size_t *n) {
    *n = 0;
    if (!JS_IsObject(v)) return NULL;
    size_t len = 0;
    const uint8_t *p = JS_GetArrayBuffer(ctx, &len, v);
    if (p == NULL) { JS_FreeValue(ctx, JS_GetException(ctx)); return NULL; }
    if (len > JCR_MAX_DATA) return NULL;
    *n = len;
    return (len == 0) ? (const uint8_t *)"" : p;
}

static int to_int(JSContext *ctx, JSValueConst v, int lo, int hi, int *out) {
    int32_t x = 0;
    if (JS_ToInt32(ctx, &x, v) != 0) { JS_FreeValue(ctx, JS_GetException(ctx)); return -1; }
    if (x < lo || x > hi) return -1;
    *out = x;
    return 0;
}

static JSValue buf(JSContext *ctx, const uint8_t *p, size_t n) { return JS_NewArrayBufferCopy(ctx, p, n); }

/* Each native: arguments validated here, bytes in and out; null = the operation failed. */

static JSValue n_random(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int n = 0;
    uint8_t b[1024];
    if (argc < 1 || to_int(ctx, argv[0], 0, (int)sizeof b, &n) != 0 || wcr_random(b, (size_t)n) != 0) return JS_NULL;
    JSValue r = buf(ctx, b, (size_t)n);
    OPENSSL_cleanse(b, sizeof b);
    return r;
}

static JSValue n_ec_gen(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int c = 0;
    uint8_t d[WCR_MAX_SCALAR], q[WCR_MAX_POINT];
    if (argc < 1 || to_int(ctx, argv[0], 0, WCR_CURVE_COUNT - 1, &c) != 0 || wcr_ec_generate((wcr_curve)c, d, q) != 0)
        return JS_NULL;
    JSValue arr = JS_NewArray(ctx);
    JS_SetPropertyUint32(ctx, arr, 0, buf(ctx, d, wcr_scalar_len((wcr_curve)c)));
    JS_SetPropertyUint32(ctx, arr, 1, buf(ctx, q, wcr_point_len((wcr_curve)c)));
    OPENSSL_cleanse(d, sizeof d);
    return arr;
}

/* (curve, q[, d]) -> true when q is a point of curve (and d its private scalar). */
static JSValue n_ec_check(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int c = 0;
    size_t qn = 0, dn = 0;
    if (argc < 2 || to_int(ctx, argv[0], 0, WCR_CURVE_COUNT - 1, &c) != 0) return JS_FALSE;
    const uint8_t *q = ab(ctx, argv[1], &qn);
    const uint8_t *d = (argc > 2) ? ab(ctx, argv[2], &dn) : NULL;
    if (q == NULL || wcr_ec_check((wcr_curve)c, q, qn) != 0) return JS_FALSE;
    if (argc > 2 && !JS_IsUndefined(argv[2]))
        return JS_NewBool(ctx, d != NULL && dn == wcr_scalar_len((wcr_curve)c) && wcr_ec_pair_check((wcr_curve)c, d, q) == 0);
    return JS_TRUE;
}

static JSValue n_ecdh(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int c = 0;
    size_t dn = 0, qn = 0;
    uint8_t z[WCR_MAX_SCALAR];
    if (argc < 3 || to_int(ctx, argv[0], 0, WCR_CURVE_COUNT - 1, &c) != 0) return JS_NULL;
    const uint8_t *d = ab(ctx, argv[1], &dn), *q = ab(ctx, argv[2], &qn);
    if (d == NULL || q == NULL || dn != wcr_scalar_len((wcr_curve)c) || qn != wcr_point_len((wcr_curve)c)
        || wcr_ecdh((wcr_curve)c, d, q, z) != 0)
        return JS_NULL;
    JSValue r = buf(ctx, z, wcr_scalar_len((wcr_curve)c));
    OPENSSL_cleanse(z, sizeof z);
    return r;
}

/* (curve, hash, d, q, msg) -> signature */
static JSValue n_ecdsa_sign(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int c = 0, h = 0;
    size_t dn = 0, qn = 0, mn = 0;
    uint8_t sig[2 * WCR_MAX_SCALAR];
    if (argc < 5 || to_int(ctx, argv[0], 0, WCR_CURVE_COUNT - 1, &c) != 0
        || to_int(ctx, argv[1], 0, WCR_HASH_COUNT - 1, &h) != 0) return JS_NULL;
    const uint8_t *d = ab(ctx, argv[2], &dn), *q = ab(ctx, argv[3], &qn), *m = ab(ctx, argv[4], &mn);
    if (d == NULL || q == NULL || m == NULL || dn != wcr_scalar_len((wcr_curve)c) || qn != wcr_point_len((wcr_curve)c)
        || wcr_ecdsa_sign((wcr_curve)c, (wcr_hash)h, d, q, m, mn, sig) != 0)
        return JS_NULL;
    return buf(ctx, sig, 2 * wcr_scalar_len((wcr_curve)c));
}

/* (curve, hash, q, msg, sig) -> 1 / 0 / -1 */
static JSValue n_ecdsa_verify(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int c = 0, h = 0;
    size_t qn = 0, mn = 0, sn = 0;
    if (argc < 5 || to_int(ctx, argv[0], 0, WCR_CURVE_COUNT - 1, &c) != 0
        || to_int(ctx, argv[1], 0, WCR_HASH_COUNT - 1, &h) != 0) return JS_NewInt32(ctx, -1);
    const uint8_t *q = ab(ctx, argv[2], &qn), *m = ab(ctx, argv[3], &mn), *s = ab(ctx, argv[4], &sn);
    if (q == NULL || m == NULL || s == NULL || qn != wcr_point_len((wcr_curve)c)) return JS_NewInt32(ctx, -1);
    return JS_NewInt32(ctx, wcr_ecdsa_verify((wcr_curve)c, (wcr_hash)h, q, m, mn, s, sn));
}

/* (hash, key, msg) -> mac */
static JSValue n_hmac(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int h = 0;
    size_t kn = 0, mn = 0;
    uint8_t out[WCR_MAX_DIGEST];
    if (argc < 3 || to_int(ctx, argv[0], 0, WCR_HASH_COUNT - 1, &h) != 0) return JS_NULL;
    const uint8_t *k = ab(ctx, argv[1], &kn), *m = ab(ctx, argv[2], &mn);
    if (k == NULL || m == NULL || wcr_hmac((wcr_hash)h, k, kn, m, mn, out) != 0) return JS_NULL;
    return buf(ctx, out, wcr_hash_len((wcr_hash)h));
}

/* A scratch output the size of in + slack, or NULL. */
static uint8_t *scratch(JSContext *ctx, size_t n, size_t slack) {
    if (n > JCR_MAX_DATA) return NULL;
    return (uint8_t *)js_malloc(ctx, n + slack + 1);
}

/* (enc, key, iv, aad, tagBytes, data) -> bytes */
static JSValue n_gcm(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int enc = 0, tag = 0;
    size_t kn = 0, in = 0, an = 0, dn = 0, ol = 0;
    if (argc < 6 || to_int(ctx, argv[0], 0, 1, &enc) != 0 || to_int(ctx, argv[4], 4, 16, &tag) != 0) return JS_NULL;
    const uint8_t *k = ab(ctx, argv[1], &kn), *iv = ab(ctx, argv[2], &in), *a = ab(ctx, argv[3], &an),
                  *d = ab(ctx, argv[5], &dn);
    if (k == NULL || iv == NULL || a == NULL || d == NULL) return JS_NULL;
    uint8_t *o = scratch(ctx, dn, 16);
    if (o == NULL) return JS_NULL;
    JSValue r = (wcr_aes_gcm(enc, k, kn, iv, in, a, an, (size_t)tag, d, dn, o, dn + 16, &ol) == 0)
                    ? buf(ctx, o, ol) : JS_NULL;
    OPENSSL_cleanse(o, dn + 16);
    js_free(ctx, o);
    return r;
}

/* (enc, key, iv, data) */
static JSValue n_cbc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int enc = 0;
    size_t kn = 0, in = 0, dn = 0, ol = 0;
    if (argc < 4 || to_int(ctx, argv[0], 0, 1, &enc) != 0) return JS_NULL;
    const uint8_t *k = ab(ctx, argv[1], &kn), *iv = ab(ctx, argv[2], &in), *d = ab(ctx, argv[3], &dn);
    if (k == NULL || iv == NULL || d == NULL || in != 16) return JS_NULL;
    uint8_t *o = scratch(ctx, dn, 16);
    if (o == NULL) return JS_NULL;
    JSValue r = (wcr_aes_cbc(enc, k, kn, iv, d, dn, o, dn + 16, &ol) == 0) ? buf(ctx, o, ol) : JS_NULL;
    OPENSSL_cleanse(o, dn + 16);
    js_free(ctx, o);
    return r;
}

/* (key, counter, bits, data) */
static JSValue n_ctr(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int bits = 0;
    size_t kn = 0, cn = 0, dn = 0;
    if (argc < 4 || to_int(ctx, argv[2], 1, 128, &bits) != 0) return JS_NULL;
    const uint8_t *k = ab(ctx, argv[0], &kn), *c = ab(ctx, argv[1], &cn), *d = ab(ctx, argv[3], &dn);
    if (k == NULL || c == NULL || d == NULL || cn != 16) return JS_NULL;
    uint8_t *o = scratch(ctx, dn, 0);
    if (o == NULL) return JS_NULL;
    JSValue r = (wcr_aes_ctr(k, kn, c, (unsigned)bits, d, dn, o) == 0) ? buf(ctx, o, dn) : JS_NULL;
    OPENSSL_cleanse(o, dn);
    js_free(ctx, o);
    return r;
}

/* (hash, ikm, salt, info, bytes) */
static JSValue n_hkdf(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int h = 0, len = 0;
    size_t kn = 0, sn = 0, in = 0;
    uint8_t out[255 * WCR_MAX_DIGEST];
    if (argc < 5 || to_int(ctx, argv[0], 0, WCR_HASH_COUNT - 1, &h) != 0
        || to_int(ctx, argv[4], 1, (int)sizeof out, &len) != 0) return JS_NULL;
    const uint8_t *k = ab(ctx, argv[1], &kn), *s = ab(ctx, argv[2], &sn), *i = ab(ctx, argv[3], &in);
    if (k == NULL || s == NULL || i == NULL || wcr_hkdf((wcr_hash)h, k, kn, s, sn, i, in, out, (size_t)len) != 0)
        return JS_NULL;
    JSValue r = buf(ctx, out, (size_t)len);
    OPENSSL_cleanse(out, (size_t)len);
    return r;
}

/* (hash, password, salt, iterations, bytes) */
static JSValue n_pbkdf2(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int h = 0, it = 0, len = 0;
    size_t pn = 0, sn = 0;
    uint8_t out[1024];
    if (argc < 5 || to_int(ctx, argv[0], 0, WCR_HASH_COUNT - 1, &h) != 0
        || to_int(ctx, argv[3], 1, 0x7fffffff, &it) != 0 || to_int(ctx, argv[4], 1, (int)sizeof out, &len) != 0)
        return JS_NULL;
    const uint8_t *p = ab(ctx, argv[1], &pn), *s = ab(ctx, argv[2], &sn);
    if (p == NULL || s == NULL || wcr_pbkdf2((wcr_hash)h, p, pn, s, sn, (unsigned)it, out, (size_t)len) != 0)
        return JS_NULL;
    JSValue r = buf(ctx, out, (size_t)len);
    OPENSSL_cleanse(out, (size_t)len);
    return r;
}

/* (curve, q) -> SPKI DER */
static JSValue n_spki_enc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int c = 0;
    size_t qn = 0, len = 0;
    uint8_t der[WCR_MAX_DER];
    if (argc < 2 || to_int(ctx, argv[0], 0, WCR_CURVE_COUNT - 1, &c) != 0) return JS_NULL;
    const uint8_t *q = ab(ctx, argv[1], &qn);
    if (q == NULL || qn != wcr_point_len((wcr_curve)c) || wcr_spki_encode((wcr_curve)c, q, der, sizeof der, &len) != 0)
        return JS_NULL;
    return buf(ctx, der, len);
}

/* DER -> [curve, q] */
static JSValue n_spki_dec(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    size_t n = 0;
    wcr_curve c = WCR_CURVE_COUNT;
    uint8_t q[WCR_MAX_POINT];
    const uint8_t *der = (argc > 0) ? ab(ctx, argv[0], &n) : NULL;
    if (der == NULL || wcr_spki_decode(der, n, &c, q) != 0) return JS_NULL;
    JSValue arr = JS_NewArray(ctx);
    JS_SetPropertyUint32(ctx, arr, 0, JS_NewInt32(ctx, (int)c));
    JS_SetPropertyUint32(ctx, arr, 1, buf(ctx, q, wcr_point_len(c)));
    return arr;
}

/* (curve, d, q) -> PKCS#8 DER */
static JSValue n_pkcs8_enc(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int c = 0;
    size_t dn = 0, qn = 0, len = 0;
    uint8_t der[WCR_MAX_DER];
    if (argc < 3 || to_int(ctx, argv[0], 0, WCR_CURVE_COUNT - 1, &c) != 0) return JS_NULL;
    const uint8_t *d = ab(ctx, argv[1], &dn), *q = ab(ctx, argv[2], &qn);
    if (d == NULL || q == NULL || dn != wcr_scalar_len((wcr_curve)c) || qn != wcr_point_len((wcr_curve)c)
        || wcr_pkcs8_encode((wcr_curve)c, d, q, der, sizeof der, &len) != 0)
        return JS_NULL;
    JSValue r = buf(ctx, der, len);
    OPENSSL_cleanse(der, sizeof der);
    return r;
}

/* DER -> [curve, d, q] */
static JSValue n_pkcs8_dec(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    size_t n = 0;
    wcr_curve c = WCR_CURVE_COUNT;
    uint8_t d[WCR_MAX_SCALAR], q[WCR_MAX_POINT];
    const uint8_t *der = (argc > 0) ? ab(ctx, argv[0], &n) : NULL;
    if (der == NULL || wcr_pkcs8_decode(der, n, &c, d, q) != 0) return JS_NULL;
    JSValue arr = JS_NewArray(ctx);
    JS_SetPropertyUint32(ctx, arr, 0, JS_NewInt32(ctx, (int)c));
    JS_SetPropertyUint32(ctx, arr, 1, buf(ctx, d, wcr_scalar_len(c)));
    JS_SetPropertyUint32(ctx, arr, 2, buf(ctx, q, wcr_point_len(c)));
    OPENSSL_cleanse(d, sizeof d);
    return arr;
}

/* --- RSA: a key crosses as its DER; the first argument says which half it is --- */

static wrs_key *rsa_key(JSContext *ctx, JSValueConst v, int priv) {
    size_t n = 0;
    const uint8_t *d = ab(ctx, v, &n);
    wrs_key *k = (d != NULL && n > 0 && n <= WRS_MAX_DER) ? (wrs_key *)js_mallocz(ctx, sizeof *k) : NULL;
    if (k == NULL) return NULL;
    k->priv = priv;
    k->len = n;
    memcpy(k->der, d, n);
    return k;
}

static void rsa_free(JSContext *ctx, wrs_key *k) {
    if (k == NULL) return;
    OPENSSL_cleanse(k, sizeof *k);
    js_free(ctx, k);
}

/* (bits, e) -> [private, public] */
static JSValue n_rsa_gen(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int bits = 0, e = 0;
    if (argc < 2 || to_int(ctx, argv[0], 1, (int)WRS_MAX_BITS, &bits) != 0 || to_int(ctx, argv[1], 1, 65537, &e) != 0)
        return JS_NULL;
    wrs_key *k = (wrs_key *)js_mallocz(ctx, 2 * sizeof *k);
    JSValue r = JS_NULL;
    if (k != NULL && wrs_generate((unsigned)bits, (unsigned)e, &k[0], &k[1]) == 0) {
        r = JS_NewArray(ctx);
        for (uint32_t i = 0; i < 2; ++i) JS_SetPropertyUint32(ctx, r, i, buf(ctx, k[i].der, k[i].len));
    }
    if (k != NULL) OPENSSL_cleanse(k, 2 * sizeof *k);
    js_free(ctx, k);
    return r;
}

/* (priv, DER) -> the checked DER */
static JSValue n_rsa_import(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int priv = 0;
    size_t n = 0;
    if (argc < 2 || to_int(ctx, argv[0], 0, 1, &priv) != 0) return JS_NULL;
    const uint8_t *d = ab(ctx, argv[1], &n);
    wrs_key *k = d != NULL ? (wrs_key *)js_mallocz(ctx, sizeof *k) : NULL;
    JSValue r = (k != NULL && wrs_import(d, n, priv, k) == 0) ? buf(ctx, k->der, k->len) : JS_NULL;
    rsa_free(ctx, k);
    return r;
}

/* (priv, DER) -> [n, e] or [n, e, d, p, q, dp, dq, qi] */
static JSValue n_rsa_parts(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int priv = 0;
    size_t count = 0;
    if (argc < 2 || to_int(ctx, argv[0], 0, 1, &priv) != 0) return JS_NULL;
    wrs_key *k = rsa_key(ctx, argv[1], priv);
    wrs_part *p = (wrs_part *)js_mallocz(ctx, WRS_PARTS * sizeof *p);
    JSValue r = JS_NULL;
    if (k != NULL && p != NULL && wrs_parts(k, p, &count) == 0) {
        r = JS_NewArray(ctx);
        for (size_t i = 0; i < count; ++i) JS_SetPropertyUint32(ctx, r, (uint32_t)i, buf(ctx, p[i].b, p[i].n));
    }
    if (p != NULL) OPENSSL_cleanse(p, WRS_PARTS * sizeof *p);
    js_free(ctx, p);
    rsa_free(ctx, k);
    return r;
}

/* (n, e[, d, p, q, dp, dq, qi]) -> DER */
static JSValue n_rsa_from(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    if (argc != 2 && argc != (int)WRS_PARTS) return JS_NULL;
    wrs_part *p = (wrs_part *)js_mallocz(ctx, WRS_PARTS * sizeof *p);
    wrs_key *k = (wrs_key *)js_mallocz(ctx, sizeof *k);
    int ok = p != NULL && k != NULL;
    for (int i = 0; ok && i < argc; ++i) {
        size_t n = 0;
        const uint8_t *b = ab(ctx, argv[i], &n);
        while (b != NULL && n > 0 && *b == 0) { ++b; --n; }
        ok = b != NULL && n > 0 && n <= WRS_MAX_MOD;
        if (ok) { memcpy(p[i].b, b, n); p[i].n = n; }
    }
    JSValue r = ok && wrs_from_parts(p, (size_t)argc, k) == 0 ? buf(ctx, k->der, k->len) : JS_NULL;
    if (p != NULL) OPENSSL_cleanse(p, WRS_PARTS * sizeof *p);
    js_free(ctx, p);
    rsa_free(ctx, k);
    return r;
}

/* (encrypt, hash, DER, label, data) */
static JSValue n_rsa_oaep(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int enc = 0, h = 0;
    size_t ln = 0, n = 0, on = 0;
    uint8_t out[WRS_MAX_MOD];
    if (argc < 5 || to_int(ctx, argv[0], 0, 1, &enc) != 0 || to_int(ctx, argv[1], 0, WCR_HASH_COUNT - 1, &h) != 0)
        return JS_NULL;
    const uint8_t *l = ab(ctx, argv[3], &ln), *d = ab(ctx, argv[4], &n);
    wrs_key *k = l != NULL && d != NULL ? rsa_key(ctx, argv[2], !enc) : NULL;
    int ok = k != NULL && (enc ? wrs_encrypt(k, (wcr_hash)h, l, ln, d, n, out, &on)
                               : wrs_decrypt(k, (wcr_hash)h, l, ln, d, n, out, &on)) == 0;
    JSValue r = ok ? buf(ctx, out, on) : JS_NULL;
    OPENSSL_cleanse(out, sizeof out);
    rsa_free(ctx, k);
    return r;
}

/* (scheme, hash, DER, salt, data) -> signature */
static JSValue n_rsa_sign(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int s = 0, h = 0, salt = 0;
    size_t n = 0, sn = 0;
    uint8_t sig[WRS_MAX_MOD];
    if (argc < 5 || to_int(ctx, argv[0], WRS_PKCS1, WRS_PSS, &s) != 0 || to_int(ctx, argv[1], 0, WCR_HASH_COUNT - 1, &h) != 0
        || to_int(ctx, argv[3], 0, (int)WRS_MAX_MOD, &salt) != 0) return JS_NULL;
    const uint8_t *d = ab(ctx, argv[4], &n);
    wrs_key *k = d != NULL ? rsa_key(ctx, argv[2], 1) : NULL;
    JSValue r = k != NULL && wrs_sign(k, (wrs_scheme)s, (wcr_hash)h, salt, d, n, sig, &sn) == 0 ? buf(ctx, sig, sn) : JS_NULL;
    rsa_free(ctx, k);
    return r;
}

/* (scheme, hash, DER, salt, data, signature) -> 1 / 0 / -1 */
static JSValue n_rsa_verify(JSContext *ctx, JSValueConst t, int argc, JSValueConst *argv) {
    (void)t;
    int s = 0, h = 0, salt = 0;
    size_t n = 0, sn = 0;
    if (argc < 6 || to_int(ctx, argv[0], WRS_PKCS1, WRS_PSS, &s) != 0 || to_int(ctx, argv[1], 0, WCR_HASH_COUNT - 1, &h) != 0
        || to_int(ctx, argv[3], 0, (int)WRS_MAX_MOD, &salt) != 0) return JS_NewInt32(ctx, -1);
    const uint8_t *d = ab(ctx, argv[4], &n), *sig = ab(ctx, argv[5], &sn);
    wrs_key *k = d != NULL && sig != NULL ? rsa_key(ctx, argv[2], 0) : NULL;
    int v = k != NULL ? wrs_verify(k, (wrs_scheme)s, (wcr_hash)h, salt, d, n, sig, sn) : -1;
    rsa_free(ctx, k);
    return JS_NewInt32(ctx, v);
}

static const JSCFunctionListEntry JCR_NATIVES[] = {
    JS_CFUNC_DEF("rsaGen", 2, n_rsa_gen),      JS_CFUNC_DEF("rsaImport", 2, n_rsa_import),
    JS_CFUNC_DEF("rsaParts", 2, n_rsa_parts),  JS_CFUNC_DEF("rsaFrom", 8, n_rsa_from),
    JS_CFUNC_DEF("rsaOaep", 5, n_rsa_oaep),    JS_CFUNC_DEF("rsaSign", 5, n_rsa_sign),
    JS_CFUNC_DEF("rsaVerify", 6, n_rsa_verify),
    JS_CFUNC_DEF("random", 1, n_random),       JS_CFUNC_DEF("ecGen", 1, n_ec_gen),
    JS_CFUNC_DEF("ecCheck", 3, n_ec_check),    JS_CFUNC_DEF("ecdh", 3, n_ecdh),
    JS_CFUNC_DEF("ecdsaSign", 5, n_ecdsa_sign), JS_CFUNC_DEF("ecdsaVerify", 5, n_ecdsa_verify),
    JS_CFUNC_DEF("hmac", 3, n_hmac),           JS_CFUNC_DEF("gcm", 6, n_gcm),
    JS_CFUNC_DEF("cbc", 4, n_cbc),             JS_CFUNC_DEF("ctr", 4, n_ctr),
    JS_CFUNC_DEF("hkdf", 5, n_hkdf),           JS_CFUNC_DEF("pbkdf2", 5, n_pbkdf2),
    JS_CFUNC_DEF("spkiEnc", 2, n_spki_enc),    JS_CFUNC_DEF("spkiDec", 1, n_spki_dec),
    JS_CFUNC_DEF("pkcs8Enc", 3, n_pkcs8_enc),  JS_CFUNC_DEF("pkcs8Dec", 1, n_pkcs8_dec),
};

/* The page-facing API. N = the natives; digest = the existing native digest. */
static const char JCR_SHIM[] =
"(function(g,N,digest){'use strict';\n"
" var K=new WeakMap(), def=Object.defineProperty, P=Promise;\n"
" function dex(m,n){ try{ return new g.DOMException(m,n); }catch(e){ var x=new Error(m); x.name=n; return x; } }\n"
" var CURVES=['P-256','P-384','P-521'], HASHES=['SHA-1','SHA-256','SHA-384','SHA-512'];\n"
" var NAMES=['RSA-OAEP','RSASSA-PKCS1-v1_5','RSA-PSS','ECDH','ECDSA','HMAC','AES-GCM','AES-CBC','AES-CTR','HKDF','PBKDF2','SHA-1','SHA-256','SHA-384','SHA-512'];\n"
" function canon(n){ n=String(n); var u=n.toUpperCase(); for(var i=0;i<NAMES.length;i++) if(NAMES[i].toUpperCase()===u) return NAMES[i];\n"
"   throw dex('Unrecognized name','NotSupportedError'); }\n"
" function norm(a){ if(typeof a==='string') a={name:a}; if(a===null||typeof a!=='object') throw new TypeError('Algorithm: Missing name');\n"
"   if(a.name===undefined) throw new TypeError('Algorithm: Missing name'); var o={}; for(var k in a) o[k]=a[k]; o.name=canon(a.name); return o; }\n"
" function hashOf(h){ if(h===undefined) throw new TypeError('Missing hash'); var n=norm(h).name, i=HASHES.indexOf(n); if(i<0) throw dex('Unrecognized hash','NotSupportedError'); return i; }\n"
" function curveOf(c){ var i=CURVES.indexOf(String(c)); if(i<0) throw dex('Unrecognized curve','NotSupportedError'); return i; }\n"
" function bytes(x){ if(x instanceof ArrayBuffer) return x.slice(0);\n"
"   if(ArrayBuffer.isView(x)) return x.buffer.slice(x.byteOffset,x.byteOffset+x.byteLength);\n"
"   throw new TypeError('Argument is not an ArrayBuffer or ArrayBufferView.'); }\n"
" var B64='ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_';\n"
" function b64u(b){ var u=new Uint8Array(b), s='', i=0; for(;i+2<u.length;i+=3){ var v=(u[i]<<16)|(u[i+1]<<8)|u[i+2];\n"
"     s+=B64[v>>18]+B64[(v>>12)&63]+B64[(v>>6)&63]+B64[v&63]; }\n"
"   if(u.length-i===1){ var w=u[i]<<16; s+=B64[w>>18]+B64[(w>>12)&63]; }\n"
"   else if(u.length-i===2){ var y=(u[i]<<16)|(u[i+1]<<8); s+=B64[y>>18]+B64[(y>>12)&63]+B64[(y>>6)&63]; } return s; }\n"
" function unb64u(s){ if(typeof s!=='string'||/[^A-Za-z0-9_-]/.test(s)||s.length%4===1) throw dex('Invalid base64url','DataError');\n"
"   var o=[], v=0, n=0; for(var i=0;i<s.length;i++){ v=(v<<6)|B64.indexOf(s[i]); n+=6; if(n>=8){ n-=8; o.push((v>>n)&255); } }\n"
"   return new Uint8Array(o).buffer; }\n"
" function cat(a,b){ var u=new Uint8Array(a.byteLength+b.byteLength); u.set(new Uint8Array(a),0); u.set(new Uint8Array(b),a.byteLength); return u.buffer; }\n"
" function eqU(a,b){ return a.length===b.length&&a.every(function(x,i){ return x===b[i]; }); }\n"
/* CryptoKey (WebCrypto 13): slots in K, never on the object. */
" var CK={ CryptoKey:function(){ throw new TypeError('Illegal constructor.'); } }.CryptoKey;\n"
" function slot(k){ var s=(k!==null&&typeof k==='object')?K.get(k):undefined; if(!s) throw new TypeError(\"'get' called on an object that does not implement interface CryptoKey.\"); return s; }\n"
" ['type','extractable','algorithm','usages'].forEach(function(n){ var o={ get [n](){ var s=slot(this);\n"
"     if(n==='algorithm') { if(!s.algCache){ s.algCache=JSON.parse(JSON.stringify(s.alg)); if(s.m.e) s.algCache.publicExponent=new Uint8Array(s.m.e.slice(0)); } return s.algCache; }\n"
"     if(n==='usages') return s.useCache||(s.useCache=s.usages.slice()); return s[n]; } };\n"
"   def(CK.prototype,n,{get:Object.getOwnPropertyDescriptor(o,n).get,enumerable:true,configurable:true}); });\n"
" def(CK.prototype,Symbol.toStringTag,{value:'CryptoKey',configurable:true});\n"
" def(g,'CryptoKey',{value:CK,writable:true,configurable:true});\n"
" var ORDER=['encrypt','decrypt','sign','verify','deriveKey','deriveBits','wrapKey','unwrapKey'];\n"
" function uses(u,allowed){ var l=Array.prototype.slice.call(u||[]).map(String);\n"
"   l.forEach(function(x){ if(allowed.indexOf(x)<0) throw dex('Unsupported key usage','SyntaxError'); });\n"
"   return ORDER.filter(function(x){ return l.indexOf(x)>=0; }); }\n"
" function mk(type,ext,alg,usages,mat){ var k=Object.create(CK.prototype); K.set(k,{type:type,extractable:!!ext,alg:alg,usages:usages,m:mat}); return k; }\n"
" function need(k,u,name){ var s=slot(k); if(s.usages.indexOf(u)<0||(name&&s.alg.name!==name)) throw dex('Key does not allow this operation','InvalidAccessError'); return s; }\n"
" function aesLen(n){ n=Number(n); if(n!==128&&n!==192&&n!==256) throw dex('AES key length must be 128, 192 or 256 bits','OperationError'); return n; }\n"
" function hmacDefault(h){ return h>=2?1024:512; }\n"
" var EC_USE={ECDH:['deriveKey','deriveBits'],ECDSA:['sign','verify']}, AES_USE=['encrypt','decrypt','wrapKey','unwrapKey'];\n"
" function pubUses(name,u){ return name==='ECDSA'?u.filter(function(x){ return x==='verify'; }):[]; }\n"
" function privUses(name,u){ return name==='ECDSA'?u.filter(function(x){ return x==='sign'; }):u.filter(function(x){ return x!=='verify'; }); }\n"
/* RSA (WebCrypto 20-22): m = { der, prv, h (hash index), e (exponent bytes) }. */
" function isRsa(n){ return n.slice(0,3)==='RSA'; }\n"
" var RSA_PUB={'RSA-OAEP':['encrypt','wrapKey'],'RSASSA-PKCS1-v1_5':['verify'],'RSA-PSS':['verify']};\n"
" var RSA_PRV={'RSA-OAEP':['decrypt','unwrapKey'],'RSASSA-PKCS1-v1_5':['sign'],'RSA-PSS':['sign']};\n"
" function only(u,l){ return u.filter(function(x){ return l.indexOf(x)>=0; }); }\n"
" function rsaMk(name,prv,der,h,ext,u){ var p=N.rsaParts(prv?1:0,der); if(!p) throw dex('Invalid RSA key','DataError');\n"
"   var top=new Uint8Array(p[0])[0], bits=p[0].byteLength*8-(top?Math.clz32(top)-24:0);\n"
"   return mk(prv?'private':'public',ext,{name:name,modulusLength:bits,publicExponent:0,hash:{name:HASHES[h]}},u,{der:der,prv:prv,h:h,e:p[1]}); }\n"
" function rsaGen(a,ext,u){ var all=uses(u,RSA_PUB[a.name].concat(RSA_PRV[a.name])), h=hashOf(a.hash), pu=only(all,RSA_PRV[a.name]);\n"
"   if(!(a.publicExponent instanceof Uint8Array)) throw new TypeError('publicExponent must be a Uint8Array');\n"
"   var e=0; a.publicExponent.forEach(function(b){ e=e*256+b; }); if(e!==3&&e!==65537) throw dex('Unsupported public exponent','OperationError');\n"
"   if(!pu.length) throw dex('Usages cannot be empty when creating a key.','SyntaxError');\n"
"   var r=N.rsaGen(Number(a.modulusLength),e); if(!r) throw dex('Key generation failed','OperationError');\n"
"   return {publicKey:rsaMk(a.name,false,r[1],h,true,only(all,RSA_PUB[a.name])),privateKey:rsaMk(a.name,true,r[0],h,ext,pu)}; }\n"
" var RSA_JWK=['n','e','d','p','q','dp','dq','qi'];\n"
" function rsaAlg(n,h){ var s=h?HASHES[h].slice(4):'1'; return n==='RSA-OAEP'?(h?'RSA-OAEP-'+s:'RSA-OAEP'):(n==='RSA-PSS'?'PS':'RS')+s; }\n"
" function rsaImp(fmt,raw,jwk,a,ext,u){ var h=hashOf(a.hash), prv=fmt==='pkcs8'||!!(jwk&&jwk.d!==undefined), der;\n"
"   if(jwk){ if(jwk.kty!=='RSA') throw dex('kty must be RSA','DataError');\n"
"     if(jwk.alg!==undefined&&jwk.alg!==rsaAlg(a.name,h)) throw dex('JWK alg does not match','DataError');\n"
"     der=N.rsaFrom.apply(N,(prv?RSA_JWK:RSA_JWK.slice(0,2)).map(function(k){ return unb64u(jwk[k]); })); }\n"
"   else if(fmt==='raw') throw dex('Unsupported format','NotSupportedError'); else der=N.rsaImport(prv?1:0,raw);\n"
"   if(!der) throw dex('Invalid RSA key','DataError');\n"
"   var l=uses(u,(prv?RSA_PRV:RSA_PUB)[a.name]); if(prv&&!l.length) throw dex('Usages cannot be empty','SyntaxError');\n"
"   return rsaMk(a.name,prv,der,h,ext,l); }\n"
" function rsaExp(fmt,s){ if(fmt===(s.m.prv?'pkcs8':'spki')) return s.m.der.slice(0);\n"
"   if(fmt==='spki'||fmt==='pkcs8') throw dex('Wrong key type for this format','InvalidAccessError');\n"
"   if(fmt!=='jwk') throw dex('Unsupported format','NotSupportedError');\n"
"   var o={alg:rsaAlg(s.alg.name,s.m.h)}, p=N.rsaParts(s.m.prv?1:0,s.m.der); if(!p) throw dex('Export failed','OperationError');\n"
"   p.forEach(function(b,i){ o[RSA_JWK[i]]=b64u(b); }); o.ext=true; o.key_ops=s.usages.slice(); o.kty='RSA';\n"
"   var r={}; Object.keys(o).sort().forEach(function(k){ r[k]=o[k]; }); return r; }\n"
" function rsaPad(a){ if(a.name!=='RSA-PSS') return [1,0]; var n=Number(a.saltLength); if(!(n>=0)) throw new TypeError('Missing saltLength'); return [2,n]; }\n"
" function gen(a,ext,u){ a=norm(a); if(isRsa(a.name)) return rsaGen(a,ext,u);\n"
"   if(a.name==='ECDH'||a.name==='ECDSA'){ var c=curveOf(a.namedCurve), all=uses(u,EC_USE[a.name]), pr=privUses(a.name,all);\n"
"     if(!pr.length) throw dex('Usages cannot be empty when creating a key.','SyntaxError');\n"
"     var r=N.ecGen(c); if(!r) throw dex('Key generation failed','OperationError'); var alg={name:a.name,namedCurve:CURVES[c]};\n"
"     return {publicKey:mk('public',true,alg,pubUses(a.name,all),{c:c,q:r[1]}),privateKey:mk('private',ext,alg,pr,{c:c,q:r[1],d:r[0]})}; }\n"
"   if(a.name==='HMAC'){ var h=hashOf(a.hash), bits=a.length===undefined?hmacDefault(h):Number(a.length); if(!(bits>0)||bits%8) throw dex('Invalid HMAC length','OperationError');\n"
"     var hu=uses(u,['sign','verify']); if(!hu.length) throw dex('Usages cannot be empty when creating a key.','SyntaxError');\n"
"     return mk('secret',ext,{name:'HMAC',length:bits,hash:{name:HASHES[h]}},hu,{k:N.random(bits/8)}); }\n"
"   if(a.name.slice(0,4)==='AES-'){ var l=aesLen(a.length), au=uses(u,AES_USE); if(!au.length) throw dex('Usages cannot be empty when creating a key.','SyntaxError');\n"
"     return mk('secret',ext,{name:a.name,length:l},au,{k:N.random(l/8)}); }\n"
"   throw dex('Operation is not supported','NotSupportedError'); }\n"
" function imp(fmt,data,a,ext,u){ a=norm(a); fmt=String(fmt); var jwk=null, raw=null;\n"
"   if(fmt==='jwk'){ if(data===null||typeof data!=='object') throw new TypeError('jwk must be an object'); jwk=data; }\n"
"   else if(fmt==='raw'||fmt==='spki'||fmt==='pkcs8') raw=bytes(data); else throw dex('Unsupported format','NotSupportedError');\n"
"   if(jwk&&jwk.ext===false&&ext) throw dex('JWK ext is false','DataError');\n"
"   if(isRsa(a.name)) return rsaImp(fmt,raw,jwk,a,ext,u);\n"
"   if(a.name==='ECDH'||a.name==='ECDSA'){ var c, q, d;\n"
"     if(fmt==='raw'){ c=curveOf(a.namedCurve); q=raw; if(!N.ecCheck(c,q)) throw dex('Invalid EC point','DataError'); }\n"
"     else if(fmt==='spki'){ var s=N.spkiDec(raw); if(!s) throw dex('Invalid SPKI','DataError'); c=s[0]; q=s[1]; }\n"
"     else if(fmt==='pkcs8'){ var p8=N.pkcs8Dec(raw); if(!p8) throw dex('Invalid PKCS#8','DataError'); c=p8[0]; d=p8[1]; q=p8[2]; }\n"
"     else { if(jwk.kty!=='EC') throw dex('kty must be EC','DataError'); c=curveOf(jwk.crv); var x=unb64u(jwk.x), y=unb64u(jwk.y);\n"
"       q=cat(cat(new Uint8Array([4]).buffer,x),y); if(jwk.d!==undefined) d=unb64u(jwk.d);\n"
"       if(!N.ecCheck(c,q,d)) throw dex('Invalid EC key','DataError'); }\n"
"     if(a.namedCurve!==undefined&&CURVES.indexOf(String(a.namedCurve))!==c) throw dex('Curve mismatch','DataError');\n"
"     var alg={name:a.name,namedCurve:CURVES[c]}, all=uses(u,EC_USE[a.name]);\n"
"     if(d){ var pu=privUses(a.name,all); if(!pu.length) throw dex('Usages cannot be empty','SyntaxError'); return mk('private',ext,alg,pu,{c:c,q:q,d:d}); }\n"
"     if(pubUses(a.name,all).length!==all.length) throw dex('Invalid usages for a public key','SyntaxError');\n"
"     return mk('public',ext,alg,all,{c:c,q:q}); }\n"
"   var k; if(fmt==='raw') k=raw; else if(fmt==='jwk'){ if(jwk.kty!=='oct') throw dex('kty must be oct','DataError'); k=unb64u(jwk.k); }\n"
"   else throw dex('Unsupported format','NotSupportedError');\n"
"   if(a.name==='HMAC'){ var h=hashOf(a.hash), bits=a.length===undefined?k.byteLength*8:Number(a.length);\n"
"     if(!k.byteLength||bits>k.byteLength*8||bits<=(k.byteLength-1)*8) throw dex('Invalid HMAC key length','DataError');\n"
"     var hu=uses(u,['sign','verify']); if(!hu.length) throw dex('Usages cannot be empty','SyntaxError');\n"
"     return mk('secret',ext,{name:'HMAC',length:bits,hash:{name:HASHES[h]}},hu,{k:k}); }\n"
"   if(a.name.slice(0,4)==='AES-'){ var l=k.byteLength*8; if(l!==128&&l!==192&&l!==256) throw dex('Invalid AES key length','DataError');\n"
"     var au=uses(u,AES_USE); if(!au.length) throw dex('Usages cannot be empty','SyntaxError'); return mk('secret',ext,{name:a.name,length:l},au,{k:k}); }\n"
"   if(a.name==='HKDF'||a.name==='PBKDF2'){ if(fmt!=='raw') throw dex('Unsupported format','NotSupportedError'); if(ext) throw dex('KDF keys are not extractable','SyntaxError');\n"
"     var ku=uses(u,['deriveKey','deriveBits']); if(!ku.length) throw dex('Usages cannot be empty','SyntaxError'); return mk('secret',false,{name:a.name},ku,{k:k}); }\n"
"   throw dex('Operation is not supported','NotSupportedError'); }\n"
" function exp(fmt,key){ var s=slot(key); fmt=String(fmt); if(!s.extractable) throw dex('Key is not extractable','InvalidAccessError'); var m=s.m;\n"
"   if(isRsa(s.alg.name)) return rsaExp(fmt,s);\n"
"   if(s.alg.name==='ECDH'||s.alg.name==='ECDSA'){\n"
"     if(fmt==='raw'){ if(s.type!=='public') throw dex('Only a public key exports raw','InvalidAccessError'); return m.q.slice(0); }\n"
"     if(fmt==='spki'){ if(s.type!=='public') throw dex('Only a public key exports spki','InvalidAccessError'); var sp=N.spkiEnc(m.c,m.q); if(!sp) throw dex('Export failed','OperationError'); return sp; }\n"
"     if(fmt==='pkcs8'){ if(s.type!=='private') throw dex('Only a private key exports pkcs8','InvalidAccessError'); var p8=N.pkcs8Enc(m.c,m.d,m.q); if(!p8) throw dex('Export failed','OperationError'); return p8; }\n"
"     if(fmt==='jwk'){ var n=(m.q.byteLength-1)/2, o={crv:CURVES[m.c]}; if(m.d) o.d=b64u(m.d); o.ext=true; o.key_ops=s.usages.slice(); o.kty='EC';\n"
"       o.x=b64u(m.q.slice(1,1+n)); o.y=b64u(m.q.slice(1+n)); return o; } }\n"
"   else if(s.type==='secret'&&m.k){ if(fmt==='raw') return m.k.slice(0);\n"
"     if(fmt==='jwk'){ var a=s.alg, al; if(a.name==='HMAC') al='HS'+a.hash.name.slice(4); else al='A'+a.length+a.name.slice(4);\n"
"       if(a.name==='HMAC'&&a.hash.name==='SHA-1') al='HS1'; return {alg:al,ext:true,k:b64u(m.k),key_ops:s.usages.slice(),kty:'oct'}; } }\n"
"   throw dex('Unsupported format','NotSupportedError'); }\n"
" function sign(a,key,data){ a=norm(a); var s=need(key,'sign',a.name), d=bytes(data), r;\n"
"   if(a.name==='ECDSA') r=N.ecdsaSign(s.m.c,hashOf(a.hash),s.m.d,s.m.q,d); else if(a.name==='HMAC') r=N.hmac(HASHES.indexOf(s.alg.hash.name),s.m.k,d);\n"
"   else if(isRsa(a.name)){ var pd=rsaPad(a); r=N.rsaSign(pd[0],s.m.h,s.m.der,pd[1],d); }\n"
"   else throw dex('Operation is not supported','NotSupportedError'); if(!r) throw dex('Signing failed','OperationError'); return r; }\n"
" function verify(a,key,sig,data){ a=norm(a); var s=need(key,'verify',a.name), d=bytes(data), g2=bytes(sig);\n"
"   if(a.name==='ECDSA'){ var v=N.ecdsaVerify(s.m.c,hashOf(a.hash),s.m.q,d,g2); if(v<0) throw dex('Verification failed','OperationError'); return v===1; }\n"
"   if(a.name==='HMAC'){ var mac=N.hmac(HASHES.indexOf(s.alg.hash.name),s.m.k,d); return !!mac&&eqU(new Uint8Array(mac),new Uint8Array(g2)); }\n"
"   if(isRsa(a.name)){ var pd=rsaPad(a), rv=N.rsaVerify(pd[0],s.m.h,s.m.der,pd[1],d,g2); if(rv<0) throw dex('Verification failed','OperationError'); return rv===1; }\n"
"   throw dex('Operation is not supported','NotSupportedError'); }\n"
" function crypt(enc,a,key,data,use){ a=norm(a); var s=need(key,use||(enc?'encrypt':'decrypt'),a.name), d=bytes(data), r;\n"
"   if(a.name==='AES-GCM'){ var tl=a.tagLength===undefined?128:Number(a.tagLength); if([32,64,96,104,112,120,128].indexOf(tl)<0) throw dex('Invalid tag length','OperationError');\n"
"     r=N.gcm(enc?1:0,s.m.k,bytes(a.iv),a.additionalData===undefined?new ArrayBuffer(0):bytes(a.additionalData),tl/8,d); }\n"
"   else if(a.name==='AES-CBC'){ var iv=bytes(a.iv); if(iv.byteLength!==16) throw dex('iv must be 16 bytes','OperationError'); r=N.cbc(enc?1:0,s.m.k,iv,d); }\n"
"   else if(a.name==='AES-CTR'){ var c=bytes(a.counter), l=Number(a.length); if(c.byteLength!==16||!(l>=1&&l<=128)) throw dex('Invalid counter','OperationError'); r=N.ctr(s.m.k,c,l,d); }\n"
"   else if(a.name==='RSA-OAEP'){ r=N.rsaOaep(enc?1:0,s.m.h,s.m.der,a.label===undefined?new ArrayBuffer(0):bytes(a.label),d); }\n"
"   else throw dex('Operation is not supported','NotSupportedError'); if(!r) throw dex('The operation failed for an operation-specific reason','OperationError'); return r; }\n"
" function bits(a,key,len,use){ a=norm(a); var s=need(key,use||'deriveBits',a.name), r;\n"
"   if(a.name==='ECDH'){ var pub=slot(a.public); if(pub.type!=='public'||pub.alg.name!=='ECDH'||pub.m.c!==s.m.c) throw dex('Invalid public key','InvalidAccessError');\n"
"     r=N.ecdh(s.m.c,s.m.d,pub.m.q); if(!r) throw dex('Derivation failed','OperationError');\n"
"     if(len===null||len===undefined) return r; len=Number(len); if(len>r.byteLength*8) throw dex('Length too long','OperationError');\n"
"     var o=new Uint8Array(r.slice(0,Math.ceil(len/8))); if(len%8) o[o.length-1]&=(0xff<<(8-len%8))&0xff; return o.buffer; }\n"
"   len=Number(len); if(!(len>0)||len%8) throw dex('Length must be a positive multiple of 8','OperationError');\n"
"   if(a.name==='HKDF') r=N.hkdf(hashOf(a.hash),s.m.k,bytes(a.salt),bytes(a.info),len/8);\n"
"   else if(a.name==='PBKDF2'){ var it=Number(a.iterations); if(!(it>0)) throw dex('Iterations must be positive','OperationError'); r=N.pbkdf2(hashOf(a.hash),s.m.k,bytes(a.salt),it,len/8); }\n"
"   else throw dex('Operation is not supported','NotSupportedError'); if(!r) throw dex('Derivation failed','OperationError'); return r; }\n"
" function keyLen(t){ t=norm(t); if(t.name.slice(0,4)==='AES-') return aesLen(t.length); if(t.name==='HMAC'){ var h=hashOf(t.hash); return t.length===undefined?hmacDefault(h):Number(t.length); }\n"
"   if(t.name==='HKDF'||t.name==='PBKDF2') return null; throw dex('Operation is not supported','NotSupportedError'); }\n"
" function later(f){ return new P(function(res,rej){ try{ res(f()); }catch(e){ rej(e); } }); }\n"
" var S={ SubtleCrypto:function(){ throw new TypeError('Illegal constructor.'); } }.SubtleCrypto, SP=S.prototype;\n"
" var M={\n"
"  encrypt:function encrypt(a,k,d){ return later(function(){ return crypt(true,a,k,d); }); },\n"
"  decrypt:function decrypt(a,k,d){ return later(function(){ return crypt(false,a,k,d); }); },\n"
"  sign:function sign_(a,k,d){ return later(function(){ return sign(a,k,d); }); },\n"
"  verify:function verify_(a,k,s,d){ return later(function(){ return verify(a,k,s,d); }); },\n"
"  digest:function digest_(a,d){ return digest.call(this,a,d); },\n"
"  generateKey:function generateKey(a,e,u){ return later(function(){ return gen(a,e,u); }); },\n"
"  deriveKey:function deriveKey(a,k,t,e,u){ return later(function(){ var l=keyLen(t), b=bits(a,k,l,'deriveKey'); return imp('raw',b,t,e,u); }); },\n"
"  deriveBits:function deriveBits(a,k,l){ return later(function(){ return bits(a,k,l); }); },\n"
"  importKey:function importKey(f,d,a,e,u){ return later(function(){ return imp(f,d,a,e,u); }); },\n"
"  exportKey:function exportKey(f,k){ return later(function(){ return exp(f,k); }); },\n"
"  wrapKey:function wrapKey(f,k,w,a){ return later(function(){ var x=exp(f,k);\n"
"    if(f==='jwk') x=new TextEncoder().encode(JSON.stringify(x)).buffer; return crypt(true,a,w,x,'wrapKey'); }); },\n"
"  unwrapKey:function unwrapKey(f,d,w,a,t,e,u){ return later(function(){ var x=crypt(false,a,w,d,'unwrapKey');\n"
"    if(f==='jwk') x=JSON.parse(new TextDecoder().decode(x)); return imp(f,x,t,e,u); }); } };\n"
" var LEN={encrypt:3,decrypt:3,sign:3,verify:4,digest:2,generateKey:3,deriveKey:5,deriveBits:3,importKey:5,exportKey:2,wrapKey:4,unwrapKey:7};\n"
" Object.keys(M).forEach(function(k){ def(M[k],'name',{value:k,configurable:true}); def(M[k],'length',{value:LEN[k],configurable:true});\n"
"   def(SP,k,{value:M[k],writable:true,enumerable:true,configurable:true}); });\n"
" def(SP,Symbol.toStringTag,{value:'SubtleCrypto',configurable:true});\n"
" def(g,'SubtleCrypto',{value:S,writable:true,configurable:true});\n"
" return Object.create(SP);\n"
"})";

int jcr_install(JSContext *ctx, JSValueConst crypto, JSValueConst digest_fn) {
    if (ctx == NULL) return -1;
    JSValue natives = JS_NewObject(ctx);
    if (JS_IsException(natives)) return -1;
    JS_SetPropertyFunctionList(ctx, natives, JCR_NATIVES, (int)(sizeof JCR_NATIVES / sizeof JCR_NATIVES[0]));
    JSValue f = jn_host_eval(ctx, JCR_SHIM, sizeof JCR_SHIM - 1, "<webcrypto>");
    JSValue global = JS_GetGlobalObject(ctx);
    JSValue args[3] = { global, natives, JS_DupValue(ctx, digest_fn) };
    JSValue subtle = JS_IsException(f) ? JS_EXCEPTION : JS_Call(ctx, f, JS_UNDEFINED, 3, args);
    int ok = !JS_IsException(subtle)
          && JS_DefinePropertyValueStr(ctx, crypto, "subtle", JS_DupValue(ctx, subtle), JS_PROP_ENUMERABLE) >= 0;
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, subtle);
    JS_FreeValue(ctx, f);
    JS_FreeValue(ctx, args[0]);
    JS_FreeValue(ctx, args[1]);
    JS_FreeValue(ctx, args[2]);
    return ok ? 0 : -1;
}
