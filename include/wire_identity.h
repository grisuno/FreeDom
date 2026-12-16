#ifndef FREEDOM_WIRE_IDENTITY_H
#define FREEDOM_WIRE_IDENTITY_H
#ifdef __cplusplus
#error "Freedom is pure C11"
#endif

/* The connection says what the User-Agent says (spec/wire_identity.md): Firefox 153's TLS
 * ClientHello and HTTP/2 shape. Pure: constants and functions without I/O. The OpenSSL glue is
 * src/wire_tls.c, the nghttp2 glue src/wire_h2.c. */

#include <stddef.h>
#include <stdint.h>

/* Firefox 153 ClientHello, OpenSSL spelling, wire order. The PQ hybrid stays first and keyed. */
#define WID_TLS13_CIPHERS "TLS_AES_128_GCM_SHA256:TLS_CHACHA20_POLY1305_SHA256:TLS_AES_256_GCM_SHA384"
#define WID_TLS12_CIPHERS \
    "ECDHE-ECDSA-AES128-GCM-SHA256:ECDHE-RSA-AES128-GCM-SHA256:" \
    "ECDHE-ECDSA-CHACHA20-POLY1305:ECDHE-RSA-CHACHA20-POLY1305:" \
    "ECDHE-ECDSA-AES256-GCM-SHA384:ECDHE-RSA-AES256-GCM-SHA384:" \
    "ECDHE-RSA-AES128-SHA:ECDHE-ECDSA-AES256-SHA:ECDHE-RSA-AES256-SHA:" \
    "AES128-GCM-SHA256:AES256-GCM-SHA384:AES128-SHA:AES256-SHA"
#define WID_GROUPS "*X25519MLKEM768:*X25519:*P-256:P-384:P-521:ffdhe2048:ffdhe3072"
#define WID_SIGALGS \
    "ECDSA+SHA256:ECDSA+SHA384:ECDSA+SHA512:rsa_pss_rsae_sha256:rsa_pss_rsae_sha384:" \
    "rsa_pss_rsae_sha512:RSA+SHA256:RSA+SHA384:RSA+SHA512:ECDSA+SHA1:RSA+SHA1"
/* Prepended only under SF_POLICY_STRICT_PQ, which demands a PQ signature. */
#define WID_SIGALGS_PQ "mldsa65:mldsa87:mldsa44:"

#define WID_EXT_RECORD_SIZE_LIMIT  28u
#define WID_EXT_DELEGATED_CRED     34u
#define WID_EXT_ECH                65037u
#define WID_RSL_VALUE              16385u  /* what Firefox announces: 2^14 + 1 */
#define WID_RSL_MIN                513u    /* OpenSSL's smallest send fragment (512) + type byte */

/* ECH GREASE: outer, HKDF-SHA256, AES-128-GCM, random config_id, 32-byte enc, random payload. */
#define WID_ECH_ENC        32u
#define WID_ECH_PAYLOAD    240u
#define WID_ECH_RANDOM     (1u + WID_ECH_ENC + WID_ECH_PAYLOAD)
#define WID_ECH_LEN        (1u + 2u + 2u + 1u + 2u + WID_ECH_ENC + 2u + WID_ECH_PAYLOAD)

/* delegated_credentials ClientHello body: ecdsa_secp256r1_sha256, 384, 521, ecdsa_sha1. */
#define WID_DC_LEN 10u
extern const uint8_t wid_dc_body[WID_DC_LEN];

/* HTTP/2 (layout mirrors nghttp2_settings_entry; the glue asserts it). */
typedef struct { int32_t id; uint32_t value; } wid_h2_setting;
#define WID_H2_SETTINGS     4u
#define WID_H2_CONN_WINDOW  (12517377 + 65535)
#define WID_H2_MAX_HDRS     4096u

typedef struct {
    const uint8_t *name;
    const uint8_t *value;
    size_t         namelen;
    size_t         valuelen;
    uint8_t        flags;
} wid_h2_hdr;

/* Ranks in Firefox's order; anything unknown sits at WID_RANK_OTHER, in its original order. */
enum {
    WID_RANK_METHOD = 0, WID_RANK_PATH, WID_RANK_AUTHORITY, WID_RANK_SCHEME,
    WID_RANK_UA, WID_RANK_ACCEPT, WID_RANK_ACCEPT_LANGUAGE, WID_RANK_ACCEPT_ENCODING,
    WID_RANK_CONTENT_TYPE, WID_RANK_CONTENT_LENGTH, WID_RANK_OTHER, WID_RANK_ORIGIN,
    WID_RANK_REFERER, WID_RANK_COOKIE, WID_RANK_UIR, WID_RANK_SF_DEST, WID_RANK_SF_MODE,
    WID_RANK_SF_SITE, WID_RANK_SF_USER, WID_RANK_PRIORITY, WID_RANK_TE, WID_RANK_COUNT
};

/* Firefox's SETTINGS into out[0..3]; 4, or 0 when out is NULL or cap < 4. */
size_t wid_h2_settings(wid_h2_setting *out, size_t cap);

/* Rank of a lower-case header name (HTTP/2 names are lower case). NULL => WID_RANK_OTHER. */
int wid_h2_rank(const uint8_t *name, size_t len);

/* Stable reorder of in[0..n) into out by rank; every "te" is dropped and "te: trailers" appended.
 * Pointers only, no byte is copied. Returns the count written, or 0 when it does not fit
 * (cap < n + 1), n > WID_H2_MAX_HDRS, or in/out is NULL. */
size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap);

/* Server record_size_limit body: 1 and *fragment = largest plaintext to send when well formed
 * (len 2, WID_RSL_MIN <= value <= WID_RSL_VALUE); 0 otherwise (*fragment untouched). */
int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment);

/* ECH GREASE extension body from rnd (>= WID_ECH_RANDOM bytes). WID_ECH_LEN, or 0 when rnd/out is
 * NULL, rnd_len < WID_ECH_RANDOM or cap < WID_ECH_LEN. */
size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap);

#endif
