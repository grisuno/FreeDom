# `include/webcrypto.h`

> Source: [include/webcrypto.h:1](../../include/webcrypto.h#L1) | language `h` | coverage 61.5% | [API index](../index.md)

webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes.

OpenSSL 3.5+ native; no global state, no I/O but the CSPRNG. 0 = done, -1 = error.

## Contents

- **Functions:** [`wcr_scalar_len`](#wcr_scalar_len), [`wcr_point_len`](#wcr_point_len), [`wcr_hash_len`](#wcr_hash_len), [`wcr_random`](#wcr_random), [`wcr_ec_generate`](#wcr_ec_generate), [`wcr_ec_check`](#wcr_ec_check), [`wcr_ec_pair_check`](#wcr_ec_pair_check), [`wcr_ecdh`](#wcr_ecdh), [`wcr_ecdsa_sign`](#wcr_ecdsa_sign), [`wcr_ecdsa_verify`](#wcr_ecdsa_verify), [`wcr_hmac`](#wcr_hmac), [`wcr_aes_gcm`](#wcr_aes_gcm), [`wcr_aes_cbc`](#wcr_aes_cbc), [`wcr_aes_ctr`](#wcr_aes_ctr), [`wcr_hkdf`](#wcr_hkdf), [`wcr_pbkdf2`](#wcr_pbkdf2), [`wcr_spki_encode`](#wcr_spki_encode), [`wcr_spki_decode`](#wcr_spki_decode), [`wcr_pkcs8_encode`](#wcr_pkcs8_encode), [`wcr_pkcs8_decode`](#wcr_pkcs8_decode), [`wcr_prime`](#wcr_prime)
- **Macros:** [`WCR_MAX_SCALAR`](#wcr_max_scalar), [`WCR_MAX_POINT`](#wcr_max_point), [`WCR_MAX_DER`](#wcr_max_der), [`WCR_MAX_DIGEST`](#wcr_max_digest)

## Functions

<a id="wcr_scalar_len"></a>

### `wcr_scalar_len`

`function` | [include/webcrypto.h:19](../../include/webcrypto.h#L19)

```c
size_t wcr_scalar_len(wcr_curve c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wcr_curve` |  |  |

**Returns:** `size_t`

*Called by:* [`MAXN`](fuzz.fuzz_webcrypto.c.md#maxn)

---

<a id="wcr_point_len"></a>

### `wcr_point_len`

`function` | [include/webcrypto.h:20](../../include/webcrypto.h#L20)

```c
size_t wcr_point_len(wcr_curve c);
```

32 / 48 / 66; 0 for an unknown curve

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wcr_curve` |  |  |

**Returns:** `size_t`

*Called by:* [`MAXN`](fuzz.fuzz_webcrypto.c.md#maxn)

---

<a id="wcr_hash_len"></a>

### `wcr_hash_len`

`function` | [include/webcrypto.h:21](../../include/webcrypto.h#L21)

```c
size_t wcr_hash_len(wcr_hash h);
```

1 + 2 * scalar

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `wcr_hash` |  |  |

**Returns:** `size_t`

---

<a id="wcr_random"></a>

### `wcr_random`

`function` | [include/webcrypto.h:23](../../include/webcrypto.h#L23)

```c
int wcr_random(uint8_t *out, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

---

<a id="wcr_ec_generate"></a>

### `wcr_ec_generate`

`function` | [include/webcrypto.h:25](../../include/webcrypto.h#L25)

```c
int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q);
```

A fresh key pair: d (scalar_len bytes) and its uncompressed point q (point_len bytes).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wcr_curve` |  |  |
| `d` | `uint8_t *` |  |  |
| `q` | `uint8_t *` |  |  |

**Returns:** `int`

---

<a id="wcr_ec_check"></a>

### `wcr_ec_check`

`function` | [include/webcrypto.h:27](../../include/webcrypto.h#L27)

```c
int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen);
```

q is a valid point of c (0) or not (-1).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wcr_curve` |  |  |
| `q` | `uint8_t *` |  |  |
| `qlen` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`MAXN`](fuzz.fuzz_webcrypto.c.md#maxn)

---

<a id="wcr_ec_pair_check"></a>

### `wcr_ec_pair_check`

`function` | [include/webcrypto.h:29](../../include/webcrypto.h#L29)

```c
int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q);
```

d and q are one valid key pair.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wcr_curve` |  |  |
| `d` | `uint8_t *` |  |  |
| `q` | `uint8_t *` |  |  |

**Returns:** `int`

*Called by:* [`MAXN`](fuzz.fuzz_webcrypto.c.md#maxn)

---

<a id="wcr_ecdh"></a>

### `wcr_ecdh`

`function` | [include/webcrypto.h:31](../../include/webcrypto.h#L31)

```c
int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z);
```

The shared x-coordinate (scalar_len bytes) of d and the peer's point.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wcr_curve` |  |  |
| `d` | `uint8_t *` |  |  |
| `peer_q` | `uint8_t *` |  |  |
| `z` | `uint8_t *` |  |  |

**Returns:** `int`

---

<a id="wcr_ecdsa_sign"></a>

### `wcr_ecdsa_sign`

`function` | [include/webcrypto.h:33](../../include/webcrypto.h#L33)

```c
int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q, const uint8_t *msg, size_t n, uint8_t *sig);
```

P1363 signature r||s (2 * scalar_len bytes) of msg hashed with h.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wcr_curve` |  |  |
| `h` | `wcr_hash` |  |  |
| `d` | `uint8_t *` |  |  |
| `q` | `uint8_t *` |  |  |
| `msg` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `sig` | `uint8_t *` |  |  |

**Returns:** `int`

---

<a id="wcr_ecdsa_verify"></a>

### `wcr_ecdsa_verify`

`function` | [include/webcrypto.h:36](../../include/webcrypto.h#L36)

```c
int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n, const uint8_t *sig, size_t siglen);
```

1 valid, 0 not valid, -1 error.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wcr_curve` |  |  |
| `h` | `wcr_hash` |  |  |
| `q` | `uint8_t *` |  |  |
| `msg` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `sig` | `uint8_t *` |  |  |
| `siglen` | `size_t` |  |  |

**Returns:** `int`

---

<a id="wcr_hmac"></a>

### `wcr_hmac`

`function` | [include/webcrypto.h:39](../../include/webcrypto.h#L39)

```c
int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *out);
```

HMAC(h) into out (wcr_hash_len bytes).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `wcr_hash` |  |  |
| `key` | `uint8_t *` |  |  |
| `klen` | `size_t` |  |  |
| `msg` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `uint8_t *` |  |  |

**Returns:** `int`

---

<a id="wcr_aes_gcm"></a>

### `wcr_aes_gcm`

`function` | [include/webcrypto.h:42](../../include/webcrypto.h#L42)

```c
int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen, const uint8_t *aad, size_t aadlen, size_t tag_len, const uint8_t *in, size_t n, uint8_t *out, size_t cap, size_t *outlen)
```

AES-GCM. enc: out = ciphertext || tag (n + tag_len bytes); dec: in = ciphertext || tag, out = n - tag_len bytes, -1 when the tag does not authenticate. key 16/24/32, tag_len 4..16, iv 1..1024 bytes.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `enc` | `int` |  |  |
| `key` | `uint8_t *` |  |  |
| `klen` | `size_t` |  |  |
| `iv` | `uint8_t *` |  |  |
| `ivlen` | `size_t` |  |  |
| `aad` | `uint8_t *` |  |  |
| `aadlen` | `size_t` |  |  |
| `tag_len` | `size_t` |  |  |
| `in` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `uint8_t *` |  |  |
| `cap` | `size_t` |  |  |
| `outlen` | `size_t *` |  |  |

**Returns:** `int`

---

<a id="wcr_aes_cbc"></a>

### `wcr_aes_cbc`

`function` | [include/webcrypto.h:46](../../include/webcrypto.h#L46)

```c
int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, size_t n, uint8_t *out, size_t cap, size_t *outlen);
```

AES-CBC with PKCS#7 padding; iv 16 bytes.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `enc` | `int` |  |  |
| `key` | `uint8_t *` |  |  |
| `klen` | `size_t` |  |  |
| `iv` | `uint8_t *` |  |  |
| `in` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `uint8_t *` |  |  |
| `cap` | `size_t` |  |  |
| `outlen` | `size_t *` |  |  |

**Returns:** `int`

---

<a id="wcr_aes_ctr"></a>

### `wcr_aes_ctr`

`function` | [include/webcrypto.h:49](../../include/webcrypto.h#L49)

```c
int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits, const uint8_t *in, size_t n, uint8_t *out);
```

AES-CTR; the low ctr_bits (1..128) of the 16-byte counter count blocks. -1 if they would wrap.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `key` | `uint8_t *` |  |  |
| `klen` | `size_t` |  |  |
| `counter` | `uint8_t *` |  |  |
| `ctr_bits` | `unsigned` |  |  |
| `in` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `uint8_t *` |  |  |

**Returns:** `int`

---

<a id="wcr_hkdf"></a>

### `wcr_hkdf`

`function` | [include/webcrypto.h:51](../../include/webcrypto.h#L51)

```c
int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn, const uint8_t *info, size_t in, uint8_t *out, size_t outlen);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `wcr_hash` |  |  |
| `ikm` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `salt` | `uint8_t *` |  |  |
| `sn` | `size_t` |  |  |
| `info` | `uint8_t *` |  |  |
| `in` | `size_t` |  |  |
| `out` | `uint8_t *` |  |  |
| `outlen` | `size_t` |  |  |

**Returns:** `int`

---

<a id="wcr_pbkdf2"></a>

### `wcr_pbkdf2`

`function` | [include/webcrypto.h:53](../../include/webcrypto.h#L53)

```c
int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn, unsigned iterations, uint8_t *out, size_t outlen);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `wcr_hash` |  |  |
| `pw` | `uint8_t *` |  |  |
| `pn` | `size_t` |  |  |
| `salt` | `uint8_t *` |  |  |
| `sn` | `size_t` |  |  |
| `iterations` | `unsigned` |  |  |
| `out` | `uint8_t *` |  |  |
| `outlen` | `size_t` |  |  |

**Returns:** `int`

---

<a id="wcr_spki_encode"></a>

### `wcr_spki_encode`

`function` | [include/webcrypto.h:56](../../include/webcrypto.h#L56)

```c
int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len);
```

DER SubjectPublicKeyInfo / PKCS#8 PrivateKeyInfo of an EC key.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wcr_curve` |  |  |
| `q` | `uint8_t *` |  |  |
| `out` | `uint8_t *` |  |  |
| `cap` | `size_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

*Called by:* [`MAXN`](fuzz.fuzz_webcrypto.c.md#maxn)

---

<a id="wcr_spki_decode"></a>

### `wcr_spki_decode`

`function` | [include/webcrypto.h:57](../../include/webcrypto.h#L57)

```c
int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `der` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `c` | `wcr_curve *` |  |  |
| `q` | `uint8_t *` |  |  |

**Returns:** `int`

*Called by:* [`MAXN`](fuzz.fuzz_webcrypto.c.md#maxn)

---

<a id="wcr_pkcs8_encode"></a>

### `wcr_pkcs8_encode`

`function` | [include/webcrypto.h:58](../../include/webcrypto.h#L58)

```c
int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, size_t *len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wcr_curve` |  |  |
| `d` | `uint8_t *` |  |  |
| `q` | `uint8_t *` |  |  |
| `out` | `uint8_t *` |  |  |
| `cap` | `size_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

*Called by:* [`MAXN`](fuzz.fuzz_webcrypto.c.md#maxn)

---

<a id="wcr_pkcs8_decode"></a>

### `wcr_pkcs8_decode`

`function` | [include/webcrypto.h:59](../../include/webcrypto.h#L59)

```c
int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `der` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `c` | `wcr_curve *` |  |  |
| `d` | `uint8_t *` |  |  |
| `q` | `uint8_t *` |  |  |

**Returns:** `int`

*Called by:* [`MAXN`](fuzz.fuzz_webcrypto.c.md#maxn)

---

<a id="wcr_prime"></a>

### `wcr_prime`

`function` | [include/webcrypto.h:61](../../include/webcrypto.h#L61)

```c
void wcr_prime(void);
```

Loads libcrypto and every primitive above while files may still be opened (before seccomp).

*Called by:* [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run)

---

## Macros

<a id="wcr_max_scalar"></a>

### `WCR_MAX_SCALAR`

`macro` | [include/webcrypto.h:14](../../include/webcrypto.h#L14)

```c
#define WCR_MAX_SCALAR
```

---

<a id="wcr_max_point"></a>

### `WCR_MAX_POINT`

`macro` | [include/webcrypto.h:15](../../include/webcrypto.h#L15)

```c
#define WCR_MAX_POINT
```

---

<a id="wcr_max_der"></a>

### `WCR_MAX_DER`

`macro` | [include/webcrypto.h:16](../../include/webcrypto.h#L16)

```c
#define WCR_MAX_DER
```

---

<a id="wcr_max_digest"></a>

### `WCR_MAX_DIGEST`

`macro` | [include/webcrypto.h:17](../../include/webcrypto.h#L17)

```c
#define WCR_MAX_DIGEST
```

SPKI / PKCS#8 of the largest curve fits

---
