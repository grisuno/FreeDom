/* webcrypto_rsa (wrs_) -- the RSA half of crypto.subtle (spec/webcrypto.md, "RSA"), over bytes. A key
 * is its DER: SPKI for a public one, PKCS#8 for a private one, always as this module writes it.
 * Same rules as webcrypto.h: no global state, 0 = done, -1 = error. */
#ifndef FREEDOM_WEBCRYPTO_RSA_H
#define FREEDOM_WEBCRYPTO_RSA_H
#ifdef __cplusplus
#error "Freedom is C-only"
#endif
#include <stddef.h>
#include <stdint.h>

#include "webcrypto.h"

#define WRS_MIN_BITS  1024u     /* what a page may import; generation starts at 2048 */
#define WRS_MAX_BITS  8192u
#define WRS_MAX_MOD   (WRS_MAX_BITS / 8u)
#define WRS_MAX_DER   (6u * WRS_MAX_MOD)    /* PKCS#8 of the largest key fits */
#define WRS_PARTS     8u        /* n e d p q dp dq qi (RFC 7518 6.3); a public key has the first two */

typedef enum { WRS_OAEP = 0, WRS_PKCS1, WRS_PSS, WRS_SCHEME_COUNT } wrs_scheme;

typedef struct wrs_key {
    int     priv;
    size_t  len;
    uint8_t der[WRS_MAX_DER];
} wrs_key;

typedef struct wrs_part { size_t n; uint8_t b[WRS_MAX_MOD]; } wrs_part;

/* A pair with public exponent e (3 or 65537). */
int wrs_generate(unsigned bits, unsigned e, wrs_key *priv, wrs_key *pub);
/* A key from DER (SPKI, or PKCS#8 when priv), checked and re-encoded. */
int wrs_import(const uint8_t *der, size_t n, int priv, wrs_key *out);
/* Its numbers, big-endian without leading zeros; *count is 2 or WRS_PARTS. */
int wrs_parts(const wrs_key *k, wrs_part out[WRS_PARTS], size_t *count);
int wrs_from_parts(const wrs_part *in, size_t count, wrs_key *out);
/* OAEP. out holds WRS_MAX_MOD bytes. */
int wrs_encrypt(const wrs_key *pub, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *in, size_t n,
                uint8_t *out, size_t *outlen);
int wrs_decrypt(const wrs_key *priv, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *in, size_t n,
                uint8_t *out, size_t *outlen);
/* s = WRS_PKCS1 or WRS_PSS (salt bytes; ignored for PKCS1). */
int wrs_sign(const wrs_key *priv, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t n,
             uint8_t *sig, size_t *siglen);
/* 1 valid, 0 not valid, -1 error. */
int wrs_verify(const wrs_key *pub, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t n,
               const uint8_t *sig, size_t siglen);
/* Exercises the RSA code once before seccomp, like wcr_prime (which calls it). */
void wrs_prime(void);

#endif
