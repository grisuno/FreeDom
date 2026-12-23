# `src/webcrypto_rsa.c`

> Source: [src/webcrypto_rsa.c:1](../../src/webcrypto_rsa.c#L1) | language `c` | coverage 80.0% | [API index](../index.md)

webcrypto_rsa -- see include/webcrypto_rsa.h and spec/webcrypto.md ("RSA").

## Contents

- **Functions:** [`wrs_generate`](#wrs_generate), [`wrs_import`](#wrs_import), [`wrs_parts`](#wrs_parts), [`wrs_from_parts`](#wrs_from_parts), [`wrs_encrypt`](#wrs_encrypt), [`wrs_decrypt`](#wrs_decrypt), [`wrs_sign`](#wrs_sign), [`wrs_verify`](#wrs_verify), [`wrs_prime`](#wrs_prime)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_webcrypto_rsa_c__wrs_prime(["wrs_prime"])
    n_src_webcrypto_rsa_c__wrs_decrypt(["wrs_decrypt"])
    n_src_webcrypto_rsa_c__wrs_encrypt(["wrs_encrypt"])
    n_src_webcrypto_rsa_c__wrs_import(["wrs_import"])
    n_src_webcrypto_rsa_c__wrs_sign(["wrs_sign"])
    n_src_webcrypto_rsa_c__wrs_verify(["wrs_verify"])
    n_src_webcrypto_rsa_c__wrs_prime --> n_src_webcrypto_rsa_c__wrs_decrypt
    n_src_webcrypto_rsa_c__wrs_prime --> n_src_webcrypto_rsa_c__wrs_encrypt
    n_src_webcrypto_rsa_c__wrs_prime --> n_src_webcrypto_rsa_c__wrs_import
    n_src_webcrypto_rsa_c__wrs_prime --> n_src_webcrypto_rsa_c__wrs_sign
    n_src_webcrypto_rsa_c__wrs_prime --> n_src_webcrypto_rsa_c__wrs_verify
```

## Functions

<a id="wrs_generate"></a>

### `wrs_generate`

`function` | [src/webcrypto_rsa.c:94](../../src/webcrypto_rsa.c#L94)

```c
int wrs_generate(unsigned bits, unsigned e, wrs_key *priv, wrs_key *pub)
```

A pair with public exponent e (3 or 65537).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bits` | `unsigned` |  |  |
| `e` | `unsigned` |  |  |
| `priv` | `wrs_key *` |  |  |
| `pub` | `wrs_key *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wrs_generate`](#wrs_generate) (include/webcrypto_rsa.h:31).

---

<a id="wrs_import"></a>

### `wrs_import`

`function` | [src/webcrypto_rsa.c:103](../../src/webcrypto_rsa.c#L103)

```c
int wrs_import(const uint8_t *der, size_t n, int priv, wrs_key *out)
```

A key from DER (SPKI, or PKCS#8 when priv), checked and re-encoded.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `der` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `priv` | `int` |  |  |
| `out` | `wrs_key *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wrs_import`](#wrs_import) (include/webcrypto_rsa.h:33).

*Called by:* [`wrs_prime`](#wrs_prime)

---

<a id="wrs_parts"></a>

### `wrs_parts`

`function` | [src/webcrypto_rsa.c:112](../../src/webcrypto_rsa.c#L112)

```c
int wrs_parts(const wrs_key *k, wrs_part out[WRS_PARTS], size_t *count)
```

Its numbers, big-endian without leading zeros; *count is 2 or WRS_PARTS.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` | `wrs_key *` |  |  |
| `WRS_PARTS` | `wrs_part out[ ]` |  |  |
| `count` | `size_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wrs_parts`](#wrs_parts) (include/webcrypto_rsa.h:35).

---

<a id="wrs_from_parts"></a>

### `wrs_from_parts`

`function` | [src/webcrypto_rsa.c:128](../../src/webcrypto_rsa.c#L128)

```c
int wrs_from_parts(const wrs_part *in, size_t count, wrs_key *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `in` | `wrs_part *` |  |  |
| `count` | `size_t` |  |  |
| `out` | `wrs_key *` |  |  |

**Returns:** `int`

---

<a id="wrs_encrypt"></a>

### `wrs_encrypt`

`function` | [src/webcrypto_rsa.c:176](../../src/webcrypto_rsa.c#L176)

```c
int wrs_encrypt(const wrs_key *pub, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *in, size_t n, uint8_t *out, size_t *outlen)
```

OAEP. out holds WRS_MAX_MOD bytes.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pub` | `wrs_key *` |  |  |
| `h` | `wcr_hash` |  |  |
| `label` | `uint8_t *` |  |  |
| `ln` | `size_t` |  |  |
| `in` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `uint8_t *` |  |  |
| `outlen` | `size_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wrs_encrypt`](#wrs_encrypt) (include/webcrypto_rsa.h:38).

*Called by:* [`wrs_prime`](#wrs_prime)

---

<a id="wrs_decrypt"></a>

### `wrs_decrypt`

`function` | [src/webcrypto_rsa.c:181](../../src/webcrypto_rsa.c#L181)

```c
int wrs_decrypt(const wrs_key *priv, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *in, size_t n, uint8_t *out, size_t *outlen)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `priv` | `wrs_key *` |  |  |
| `h` | `wcr_hash` |  |  |
| `label` | `uint8_t *` |  |  |
| `ln` | `size_t` |  |  |
| `in` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `uint8_t *` |  |  |
| `outlen` | `size_t *` |  |  |

**Returns:** `int`

*Called by:* [`wrs_prime`](#wrs_prime)

---

<a id="wrs_sign"></a>

### `wrs_sign`

`function` | [src/webcrypto_rsa.c:215](../../src/webcrypto_rsa.c#L215)

```c
int wrs_sign(const wrs_key *priv, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t n, uint8_t *sig, size_t *siglen)
```

s = WRS_PKCS1 or WRS_PSS (salt bytes; ignored for PKCS1).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `priv` | `wrs_key *` |  |  |
| `s` | `wrs_scheme` |  |  |
| `h` | `wcr_hash` |  |  |
| `salt` | `int` |  |  |
| `msg` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `sig` | `uint8_t *` |  |  |
| `siglen` | `size_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wrs_sign`](#wrs_sign) (include/webcrypto_rsa.h:43).

*Called by:* [`wrs_prime`](#wrs_prime)

---

<a id="wrs_verify"></a>

### `wrs_verify`

`function` | [src/webcrypto_rsa.c:224](../../src/webcrypto_rsa.c#L224)

```c
int wrs_verify(const wrs_key *pub, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t n, const uint8_t *sig, size_t siglen)
```

1 valid, 0 not valid, -1 error.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pub` | `wrs_key *` |  |  |
| `s` | `wrs_scheme` |  |  |
| `h` | `wcr_hash` |  |  |
| `salt` | `int` |  |  |
| `msg` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `sig` | `uint8_t *` |  |  |
| `siglen` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wrs_verify`](#wrs_verify) (include/webcrypto_rsa.h:46).

*Called by:* [`wrs_prime`](#wrs_prime)

---

<a id="wrs_prime"></a>

### `wrs_prime`

`function` | [src/webcrypto_rsa.c:229](../../src/webcrypto_rsa.c#L229)

```c
void wrs_prime(void)
```

Exercises the RSA code once before seccomp, like wcr_prime (which calls it).

> **Inherited:** Documentation from [`wrs_prime`](#wrs_prime) (include/webcrypto_rsa.h:49).

*Calls:* [`wrs_decrypt`](#wrs_decrypt), [`wrs_encrypt`](#wrs_encrypt), [`wrs_import`](#wrs_import), [`wrs_sign`](#wrs_sign), [`wrs_verify`](#wrs_verify)

---
