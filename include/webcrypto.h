/* webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes.
 * OpenSSL 3.5+ native; no global state, no I/O but the CSPRNG. 0 = done, -1 = error. */
#ifndef FREEDOM_WEBCRYPTO_H
#define FREEDOM_WEBCRYPTO_H
#ifdef __cplusplus
#error "Freedom is C-only"
#endif
#include <stddef.h>
#include <stdint.h>

typedef enum { WCR_P256 = 0, WCR_P384, WCR_P521, WCR_CURVE_COUNT } wcr_curve;
typedef enum { WCR_SHA1 = 0, WCR_SHA256, WCR_SHA384, WCR_SHA512, WCR_HASH_COUNT } wcr_hash;

#define WCR_MAX_SCALAR 66u
#define WCR_MAX_POINT  133u
#define WCR_MAX_DER    512u     /* SPKI / PKCS#8 of the largest curve fits */
#define WCR_MAX_DIGEST 64u

size_t wcr_scalar_len(wcr_curve c);   /* 32 / 48 / 66; 0 for an unknown curve */
size_t wcr_point_len(wcr_curve c);    /* 1 + 2 * scalar */
size_t wcr_hash_len(wcr_hash h);      /* 20 / 32 / 48 / 64; 0 unknown */

int wcr_random(uint8_t *out, size_t n);
/* A fresh key pair: d (scalar_len bytes) and its uncompressed point q (point_len bytes). */
int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q);
/* q is a valid point of c (0) or not (-1). */
int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen);
/* d and q are one valid key pair. */
int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q);
/* The shared x-coordinate (scalar_len bytes) of d and the peer's point. */
int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z);
/* P1363 signature r||s (2 * scalar_len bytes) of msg hashed with h. */
int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q,
                   const uint8_t *msg, size_t n, uint8_t *sig);
/* 1 valid, 0 not valid, -1 error. */
int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n,
                     const uint8_t *sig, size_t siglen);
/* HMAC(h) into out (wcr_hash_len bytes). */
int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *out);
/* AES-GCM. enc: out = ciphertext || tag (n + tag_len bytes); dec: in = ciphertext || tag, out = n - tag_len
 * bytes, -1 when the tag does not authenticate. key 16/24/32, tag_len 4..16, iv 1..1024 bytes. */
int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,
                const uint8_t *aad, size_t aadlen, size_t tag_len, const uint8_t *in, size_t n,
                uint8_t *out, size_t cap, size_t *outlen);
/* AES-CBC with PKCS#7 padding; iv 16 bytes. */
int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, size_t n,
                uint8_t *out, size_t cap, size_t *outlen);
/* AES-CTR; the low ctr_bits (1..128) of the 16-byte counter count blocks. -1 if they would wrap. */
int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits,
                const uint8_t *in, size_t n, uint8_t *out);
int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn,
             const uint8_t *info, size_t in, uint8_t *out, size_t outlen);
int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn,
               unsigned iterations, uint8_t *out, size_t outlen);
/* DER SubjectPublicKeyInfo / PKCS#8 PrivateKeyInfo of an EC key. */
int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len);
int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q);
int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, size_t *len);
int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q);
/* Loads libcrypto and every primitive above while files may still be opened (before seccomp). */
void wcr_prime(void);

#endif
