# src: tab_child_ev

*Community 16 | 9 files | cohesion 0.80*

## Definition

This community groups 9 file(s) rooted at `src` with dominant language c (cohesion 0.80). Central symbols: `EPIPE`, `FREEDOM_JS_CRYPTO_H`, `FREEDOM_WEBCRYPTO_H`, `FREEDOM_WEBCRYPTO_RSA_H`, `JCR_MAX_DATA`, `LLVMFuzzerTestOneInput`, `MAXN`, `WCR_MAX_DER`. Core file: `src/tab_child_ev.c` (35 symbols). Documented purpose: webcrypto (spec/webcrypto.md) over hostile key material and ciphertext -- what a page hands to.

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_webcrypto.c` | c | utility | 5 | yes |
| `include/js_crypto.h` | h | utility | 2 | yes |
| `include/webcrypto.h` | h | utility | 26 | yes |
| `include/webcrypto_rsa.h` | h | utility | 19 | yes |
| `src/js_crypto.c` | c | utility | 31 | yes |
| `src/tab_child_ev.c` | c | utility | 35 | no |
| `src/webcrypto.c` | c | utility | 26 | yes |
| `src/webcrypto_rsa.c` | c | utility | 16 | yes |
| `tests/test_webcrypto.c` | c | testing | 13 | yes |

## Key Symbols

- `MAXN` (macro, `fuzz/fuzz_webcrypto.c:13`) `#define MAXN`
- `check_keys` (function, `fuzz/fuzz_webcrypto.c:15`) `static void check_keys(const uint8_t *data, size_t size)`
- `check_rsa` (function, `fuzz/fuzz_webcrypto.c:43`) `static void check_rsa(const uint8_t *data, size_t size)` - if (wcr_pkcs8_encode(c, d, q, der, sizeof der, &len) != 0) abort(); if (wcr_pkcs8_decode(der, len, &
- `check_ciphers` (function, `fuzz/fuzz_webcrypto.c:55`) `static void check_ciphers(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_webcrypto.c:88`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_JS_CRYPTO_H` (macro, `include/js_crypto.h:3`) `#define FREEDOM_JS_CRYPTO_H`
- `digest` (function, `include/js_crypto.h:10`) `* digest_fn is the native digest(algorithm, data). 0 on success, -1 on failure.`
- `FREEDOM_WEBCRYPTO_H` (macro, `include/webcrypto.h:4`) `#define FREEDOM_WEBCRYPTO_H`
- `WCR_MAX_SCALAR` (macro, `include/webcrypto.h:14`) `#define WCR_MAX_SCALAR`
- `WCR_MAX_POINT` (macro, `include/webcrypto.h:15`) `#define WCR_MAX_POINT`
- `WCR_MAX_DER` (macro, `include/webcrypto.h:16`) `#define WCR_MAX_DER`
- `WCR_MAX_DIGEST` (macro, `include/webcrypto.h:17`) `#define WCR_MAX_DIGEST`
- `wcr_scalar_len` (function, `include/webcrypto.h:19`) `size_t wcr_scalar_len(wcr_curve c);`
- `wcr_point_len` (function, `include/webcrypto.h:20`) `size_t wcr_point_len(wcr_curve c);` - #error "Freedom is C-only" #endif #include <stddef.h> #include <stdint.h> typedef enum { WCR_P256 =
- `wcr_hash_len` (function, `include/webcrypto.h:21`) `size_t wcr_hash_len(wcr_hash h);` - #endif #include <stddef.h> #include <stdint.h> typedef enum { WCR_P256 = 0, WCR_P384, WCR_P521, WCR_
- `wcr_random` (function, `include/webcrypto.h:23`) `int wcr_random(uint8_t *out, size_t n);`
- `wcr_ec_generate` (function, `include/webcrypto.h:25`) `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q);` - typedef enum { WCR_P256 = 0, WCR_P384, WCR_P521, WCR_CURVE_COUNT } wcr_curve; typedef enum { WCR_SHA
- `wcr_ec_check` (function, `include/webcrypto.h:27`) `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen);` - #define WCR_MAX_SCALAR 66u #define WCR_MAX_POINT  133u #define WCR_MAX_DER    512u     /* SPKI / PKC
- `wcr_ec_pair_check` (function, `include/webcrypto.h:29`) `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q);` - #define WCR_MAX_POINT  133u #define WCR_MAX_DER    512u     /* SPKI / PKCS#8 of the largest curve fi
- `wcr_ecdh` (function, `include/webcrypto.h:31`) `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z);` - #define WCR_MAX_DIGEST 64u size_t wcr_scalar_len(wcr_curve c);   /* 32 / 48 / 66; 0 for an unknown c
- `wcr_ecdsa_sign` (function, `include/webcrypto.h:33`) `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q,` - size_t wcr_scalar_len(wcr_curve c);   /* 32 / 48 / 66; 0 for an unknown curve size_t wcr_point_len(w
- `wcr_ecdsa_verify` (function, `include/webcrypto.h:36`) `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *m` - int wcr_random(uint8_t *out, size_t n); /* A fresh key pair: d (scalar_len bytes) and its uncompress
- `wcr_hmac` (function, `include/webcrypto.h:39`) `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, si` - int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q); /* q is a valid point of c (0) or not (-1)
- `wcr_aes_gcm` (function, `include/webcrypto.h:42`) `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, siz` - AES-GCM. enc: out = ciphertext \|\| tag (n + tag_len bytes); dec: in = ciphertext \|\| tag, out = n - ta
- `wcr_aes_cbc` (function, `include/webcrypto.h:46`) `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, con` - AES-GCM. enc: out = ciphertext \|\| tag (n + tag_len bytes); dec: in = ciphertext \|\| tag, out = n - ta
- `wcr_aes_ctr` (function, `include/webcrypto.h:49`) `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigne` - AES-GCM. enc: out = ciphertext \|\| tag (n + tag_len bytes); dec: in = ciphertext \|\| tag, out = n - ta
- `wcr_hkdf` (function, `include/webcrypto.h:51`) `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size`
- `wcr_pbkdf2` (function, `include/webcrypto.h:53`) `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, si`
- `wcr_spki_encode` (function, `include/webcrypto.h:56`) `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, siz` - int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen, const uin
- `wcr_spki_decode` (function, `include/webcrypto.h:57`) `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q);`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 12
- Cross-boundary resolved imports (EXTRACTED): 3

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 1 file(s) lack file-level docs (e.g. `src/tab_child_ev.c`)? What purpose do they serve?
- What would break if the most connected file in src: tab_child_ev changed?
- Should src: tab_child_ev be split, given cohesion 0.80?

## Sources

- `fuzz/fuzz_webcrypto.c`
- `include/js_crypto.h`
- `include/webcrypto.h`
- `include/webcrypto_rsa.h`
- `src/js_crypto.c`
- `src/tab_child_ev.c`
- `src/webcrypto.c`
- `src/webcrypto_rsa.c`
- `tests/test_webcrypto.c`
