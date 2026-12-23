# `src/webcrypto.c`

> Source: [src/webcrypto.c:1](../../src/webcrypto.c#L1) | language `c` | coverage 68.2% | [API index](../index.md)

webcrypto -- the primitives behind crypto.subtle (spec/webcrypto.md).

OpenSSL 3 EVP only.

## Contents

- **Functions:** [`wcr_scalar_len`](#wcr_scalar_len), [`wcr_point_len`](#wcr_point_len), [`wcr_hash_len`](#wcr_hash_len), [`wcr_random`](#wcr_random), [`wcr_ec_generate`](#wcr_ec_generate), [`wcr_ec_check`](#wcr_ec_check), [`wcr_ec_pair_check`](#wcr_ec_pair_check), [`wcr_ecdh`](#wcr_ecdh), [`wcr_ecdsa_sign`](#wcr_ecdsa_sign), [`wcr_ecdsa_verify`](#wcr_ecdsa_verify), [`wcr_hmac`](#wcr_hmac), [`wcr_aes_gcm`](#wcr_aes_gcm), [`wcr_aes_cbc`](#wcr_aes_cbc), [`wcr_aes_ctr`](#wcr_aes_ctr), [`wcr_hkdf`](#wcr_hkdf), [`wcr_pbkdf2`](#wcr_pbkdf2), [`wcr_spki_encode`](#wcr_spki_encode), [`wcr_spki_decode`](#wcr_spki_decode), [`wcr_pkcs8_encode`](#wcr_pkcs8_encode), [`wcr_pkcs8_decode`](#wcr_pkcs8_decode), [`wcr_prime`](#wcr_prime)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_webcrypto_c__wcr_spki_decode(["wcr_spki_decode"])
    n_src_webcrypto_c__wcr_ec_check(["wcr_ec_check"])
    n_src_webcrypto_c__wcr_pkcs8_decode(["wcr_pkcs8_decode"])
    n_src_webcrypto_c__wcr_ec_pair_check(["wcr_ec_pair_check"])
    n_src_webcrypto_c__wcr_prime(["wcr_prime"])
    n_src_webcrypto_c__wcr_aes_cbc(["wcr_aes_cbc"])
    n_src_webcrypto_c__wcr_aes_ctr(["wcr_aes_ctr"])
    n_src_webcrypto_c__wcr_aes_gcm(["wcr_aes_gcm"])
    n_src_webcrypto_c__wcr_ec_generate(["wcr_ec_generate"])
    n_src_webcrypto_c__wcr_ecdh(["wcr_ecdh"])
    n_src_webcrypto_c__wcr_ecdsa_sign(["wcr_ecdsa_sign"])
    n_src_webcrypto_c__wcr_ecdsa_verify(["wcr_ecdsa_verify"])
    n_src_webcrypto_c__wcr_hkdf(["wcr_hkdf"])
    n_src_webcrypto_c__wcr_hmac(["wcr_hmac"])
    n_src_webcrypto_c__wcr_pbkdf2(["wcr_pbkdf2"])
    n_src_webcrypto_c__wcr_pkcs8_encode(["wcr_pkcs8_encode"])
    n_src_webcrypto_c__wcr_random(["wcr_random"])
    n_src_webcrypto_c__wcr_spki_encode(["wcr_spki_encode"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_include_webcrypto_rsa_h__wrs_prime["webcrypto_rsa.wrs_prime"]
    n_src_webcrypto_c__wcr_spki_decode --> n_src_webcrypto_c__wcr_ec_check
    n_src_webcrypto_c__wcr_pkcs8_decode --> n_src_webcrypto_c__wcr_ec_pair_check
    n_src_webcrypto_c__wcr_prime --> n_src_webcrypto_c__wcr_aes_cbc
    n_src_webcrypto_c__wcr_prime --> n_src_webcrypto_c__wcr_aes_ctr
    n_src_webcrypto_c__wcr_prime --> n_src_webcrypto_c__wcr_aes_gcm
    n_src_webcrypto_c__wcr_prime --> n_src_webcrypto_c__wcr_ec_generate
    n_src_webcrypto_c__wcr_prime --> n_src_webcrypto_c__wcr_ecdh
    n_src_webcrypto_c__wcr_prime --> n_src_webcrypto_c__wcr_ecdsa_sign
    n_src_webcrypto_c__wcr_prime --> n_src_webcrypto_c__wcr_ecdsa_verify
    n_src_webcrypto_c__wcr_prime --> n_src_webcrypto_c__wcr_hkdf
    n_src_webcrypto_c__wcr_prime --> n_src_webcrypto_c__wcr_hmac
    n_src_webcrypto_c__wcr_prime --> n_src_webcrypto_c__wcr_pbkdf2
    n_src_webcrypto_c__wcr_prime --> n_src_webcrypto_c__wcr_pkcs8_decode
    n_src_webcrypto_c__wcr_prime --> n_src_webcrypto_c__wcr_pkcs8_encode
    n_src_webcrypto_c__wcr_prime --> n_src_webcrypto_c__wcr_random
    n_src_webcrypto_c__wcr_prime --> n_src_webcrypto_c__wcr_spki_decode
    n_src_webcrypto_c__wcr_prime --> n_src_webcrypto_c__wcr_spki_encode
    n_src_webcrypto_c__wcr_aes_gcm -.-> n_src_wamr_glue_c__memcpy
    n_src_webcrypto_c__wcr_prime -.-> n_include_webcrypto_rsa_h__wrs_prime
```

## Functions

<a id="wcr_scalar_len"></a>

### `wcr_scalar_len`

`function` | [src/webcrypto.c:22](../../src/webcrypto.c#L22)

```c
size_t wcr_scalar_len(wcr_curve c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wcr_curve` |  |  |

**Returns:** `size_t`

---

<a id="wcr_point_len"></a>

### `wcr_point_len`

`function` | [src/webcrypto.c:23](../../src/webcrypto.c#L23)

```c
size_t wcr_point_len(wcr_curve c)
```

32 / 48 / 66; 0 for an unknown curve

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wcr_curve` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`wcr_point_len`](#wcr_point_len) (include/webcrypto.h:20).

---

<a id="wcr_hash_len"></a>

### `wcr_hash_len`

`function` | [src/webcrypto.c:24](../../src/webcrypto.c#L24)

```c
size_t wcr_hash_len(wcr_hash h)
```

1 + 2 * scalar

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `wcr_hash` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`wcr_hash_len`](#wcr_hash_len) (include/webcrypto.h:21).

---

<a id="wcr_random"></a>

### `wcr_random`

`function` | [src/webcrypto.c:26](../../src/webcrypto.c#L26)

```c
int wcr_random(uint8_t *out, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`wcr_prime`](#wcr_prime)

---

<a id="wcr_ec_generate"></a>

### `wcr_ec_generate`

`function` | [src/webcrypto.c:89](../../src/webcrypto.c#L89)

```c
int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q)
```

A fresh key pair: d (scalar_len bytes) and its uncompressed point q (point_len bytes).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wcr_curve` |  |  |
| `d` | `uint8_t *` |  |  |
| `q` | `uint8_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wcr_ec_generate`](#wcr_ec_generate) (include/webcrypto.h:25).

*Called by:* [`wcr_prime`](#wcr_prime)

---

<a id="wcr_ec_check"></a>

### `wcr_ec_check`

`function` | [src/webcrypto.c:97](../../src/webcrypto.c#L97)

```c
int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen)
```

q is a valid point of c (0) or not (-1).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wcr_curve` |  |  |
| `q` | `uint8_t *` |  |  |
| `qlen` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wcr_ec_check`](#wcr_ec_check) (include/webcrypto.h:27).

*Called by:* [`wcr_spki_decode`](#wcr_spki_decode)

---

<a id="wcr_ec_pair_check"></a>

### `wcr_ec_pair_check`

`function` | [src/webcrypto.c:104](../../src/webcrypto.c#L104)

```c
int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q)
```

d and q are one valid key pair.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wcr_curve` |  |  |
| `d` | `uint8_t *` |  |  |
| `q` | `uint8_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wcr_ec_pair_check`](#wcr_ec_pair_check) (include/webcrypto.h:29).

*Called by:* [`wcr_pkcs8_decode`](#wcr_pkcs8_decode)

---

<a id="wcr_ecdh"></a>

### `wcr_ecdh`

`function` | [src/webcrypto.c:111](../../src/webcrypto.c#L111)

```c
int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z)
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

> **Inherited:** Documentation from [`wcr_ecdh`](#wcr_ecdh) (include/webcrypto.h:31).

*Called by:* [`wcr_prime`](#wcr_prime)

---

<a id="wcr_ecdsa_sign"></a>

### `wcr_ecdsa_sign`

`function` | [src/webcrypto.c:154](../../src/webcrypto.c#L154)

```c
int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q, const uint8_t *msg, size_t n, uint8_t *sig)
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

> **Inherited:** Documentation from [`wcr_ecdsa_sign`](#wcr_ecdsa_sign) (include/webcrypto.h:33).

*Called by:* [`wcr_prime`](#wcr_prime)

---

<a id="wcr_ecdsa_verify"></a>

### `wcr_ecdsa_verify`

`function` | [src/webcrypto.c:171](../../src/webcrypto.c#L171)

```c
int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n, const uint8_t *sig, size_t siglen)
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

> **Inherited:** Documentation from [`wcr_ecdsa_verify`](#wcr_ecdsa_verify) (include/webcrypto.h:36).

*Called by:* [`wcr_prime`](#wcr_prime)

---

<a id="wcr_hmac"></a>

### `wcr_hmac`

`function` | [src/webcrypto.c:201](../../src/webcrypto.c#L201)

```c
int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *out)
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

> **Inherited:** Documentation from [`wcr_hmac`](#wcr_hmac) (include/webcrypto.h:39).

*Called by:* [`wcr_prime`](#wcr_prime)

---

<a id="wcr_aes_gcm"></a>

### `wcr_aes_gcm`

`function` | [src/webcrypto.c:219](../../src/webcrypto.c#L219)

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

> **Inherited:** Documentation from [`wcr_aes_gcm`](#wcr_aes_gcm) (include/webcrypto.h:42).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`wcr_prime`](#wcr_prime)

---

<a id="wcr_aes_cbc"></a>

### `wcr_aes_cbc`

`function` | [src/webcrypto.c:260](../../src/webcrypto.c#L260)

```c
int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, size_t n, uint8_t *out, size_t cap, size_t *outlen)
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

> **Inherited:** Documentation from [`wcr_aes_cbc`](#wcr_aes_cbc) (include/webcrypto.h:46).

*Called by:* [`wcr_prime`](#wcr_prime)

---

<a id="wcr_aes_ctr"></a>

### `wcr_aes_ctr`

`function` | [src/webcrypto.c:278](../../src/webcrypto.c#L278)

```c
int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits, const uint8_t *in, size_t n, uint8_t *out)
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

> **Inherited:** Documentation from [`wcr_aes_ctr`](#wcr_aes_ctr) (include/webcrypto.h:49).

*Called by:* [`wcr_prime`](#wcr_prime)

---

<a id="wcr_hkdf"></a>

### `wcr_hkdf`

`function` | [src/webcrypto.c:304](../../src/webcrypto.c#L304)

```c
int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn, const uint8_t *info, size_t in, uint8_t *out, size_t outlen)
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

*Called by:* [`wcr_prime`](#wcr_prime)

---

<a id="wcr_pbkdf2"></a>

### `wcr_pbkdf2`

`function` | [src/webcrypto.c:324](../../src/webcrypto.c#L324)

```c
int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn, unsigned iterations, uint8_t *out, size_t outlen)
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

*Called by:* [`wcr_prime`](#wcr_prime)

---

<a id="wcr_spki_encode"></a>

### `wcr_spki_encode`

`function` | [src/webcrypto.c:336](../../src/webcrypto.c#L336)

```c
int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len)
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

> **Inherited:** Documentation from [`wcr_spki_encode`](#wcr_spki_encode) (include/webcrypto.h:56).

*Called by:* [`wcr_prime`](#wcr_prime)

---

<a id="wcr_spki_decode"></a>

### `wcr_spki_decode`

`function` | [src/webcrypto.c:349](../../src/webcrypto.c#L349)

```c
int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `der` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `c` | `wcr_curve *` |  |  |
| `q` | `uint8_t *` |  |  |

**Returns:** `int`

*Calls:* [`wcr_ec_check`](#wcr_ec_check)

*Called by:* [`wcr_prime`](#wcr_prime)

---

<a id="wcr_pkcs8_encode"></a>

### `wcr_pkcs8_encode`

`function` | [src/webcrypto.c:364](../../src/webcrypto.c#L364)

```c
int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, size_t *len)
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

*Called by:* [`wcr_prime`](#wcr_prime)

---

<a id="wcr_pkcs8_decode"></a>

### `wcr_pkcs8_decode`

`function` | [src/webcrypto.c:378](../../src/webcrypto.c#L378)

```c
int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q)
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

*Calls:* [`wcr_ec_pair_check`](#wcr_ec_pair_check)

*Called by:* [`wcr_prime`](#wcr_prime)

---

<a id="wcr_prime"></a>

### `wcr_prime`

`function` | [src/webcrypto.c:396](../../src/webcrypto.c#L396)

```c
void wcr_prime(void)
```

Loads libcrypto and every primitive above while files may still be opened (before seccomp).

> **Inherited:** Documentation from [`wcr_prime`](#wcr_prime) (include/webcrypto.h:61).

*Calls:* [`wrs_prime`](include.webcrypto_rsa.h.md#wrs_prime), [`wcr_aes_cbc`](#wcr_aes_cbc), [`wcr_aes_ctr`](#wcr_aes_ctr), [`wcr_aes_gcm`](#wcr_aes_gcm), [`wcr_ec_generate`](#wcr_ec_generate), [`wcr_ecdh`](#wcr_ecdh), [`wcr_ecdsa_sign`](#wcr_ecdsa_sign), [`wcr_ecdsa_verify`](#wcr_ecdsa_verify), [`wcr_hkdf`](#wcr_hkdf), [`wcr_hmac`](#wcr_hmac), [`wcr_pbkdf2`](#wcr_pbkdf2), [`wcr_pkcs8_decode`](#wcr_pkcs8_decode) and 4 more

---
