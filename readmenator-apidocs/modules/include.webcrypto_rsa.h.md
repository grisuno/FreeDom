# `include/webcrypto_rsa.h`

> Source: [include/webcrypto_rsa.h:1](../../include/webcrypto_rsa.h#L1) | language `h` | coverage 52.6% | [API index](../index.md)

webcrypto_rsa (wrs_) -- the RSA half of crypto.subtle (spec/webcrypto.md, "RSA"), over bytes.

A key

## Contents

- **Structs:** [`wrs_key`](#wrs_key), [`wrs_part`](#wrs_part)
- **Type Aliases:** [`priv`](#priv), [`n`](#n)
- **Functions:** [`wrs_generate`](#wrs_generate), [`wrs_import`](#wrs_import), [`wrs_parts`](#wrs_parts), [`wrs_from_parts`](#wrs_from_parts), [`wrs_encrypt`](#wrs_encrypt), [`wrs_decrypt`](#wrs_decrypt), [`wrs_sign`](#wrs_sign), [`wrs_verify`](#wrs_verify), [`wrs_prime`](#wrs_prime)
- **Macros:** [`WRS_MIN_BITS`](#wrs_min_bits), [`WRS_MAX_BITS`](#wrs_max_bits), [`WRS_MAX_MOD`](#wrs_max_mod), [`WRS_MAX_DER`](#wrs_max_der), [`WRS_PARTS`](#wrs_parts)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class priv
    <<type_alias>> priv
    class wrs_key
    <<struct>> wrs_key
    class n
    <<type_alias>> n
    class wrs_part
    <<struct>> wrs_part
```

## Structs

<a id="wrs_key"></a>

### `wrs_key`

`struct` | [include/webcrypto_rsa.h:22](../../include/webcrypto_rsa.h#L22)

```c
typedef struct wrs_key
```

---

<a id="wrs_part"></a>

### `wrs_part`

`struct` | [include/webcrypto_rsa.h:28](../../include/webcrypto_rsa.h#L28)

```c
typedef struct wrs_part { size_t n; uint8_t b[WRS_MAX_MOD]; } wrs_part;
```

---

## Type Aliases

<a id="priv"></a>

### `priv`

`type_alias` | [include/webcrypto_rsa.h:21](../../include/webcrypto_rsa.h#L21)

```c
typedef struct wrs_key { int priv;
```

---

<a id="n"></a>

### `n`

`type_alias` | [include/webcrypto_rsa.h:27](../../include/webcrypto_rsa.h#L27)

```c
typedef struct wrs_part { size_t n;
```

---

## Functions

<a id="wrs_generate"></a>

### `wrs_generate`

`function` | [include/webcrypto_rsa.h:31](../../include/webcrypto_rsa.h#L31)

```c
int wrs_generate(unsigned bits, unsigned e, wrs_key *priv, wrs_key *pub);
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

---

<a id="wrs_import"></a>

### `wrs_import`

`function` | [include/webcrypto_rsa.h:33](../../include/webcrypto_rsa.h#L33)

```c
int wrs_import(const uint8_t *der, size_t n, int priv, wrs_key *out);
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

---

<a id="wrs_parts"></a>

### `wrs_parts`

`function` | [include/webcrypto_rsa.h:35](../../include/webcrypto_rsa.h#L35)

```c
int wrs_parts(const wrs_key *k, wrs_part out[WRS_PARTS], size_t *count);
```

Its numbers, big-endian without leading zeros; *count is 2 or WRS_PARTS.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` | `wrs_key *` |  |  |
| `WRS_PARTS` | `wrs_part out[ ]` |  |  |
| `count` | `size_t *` |  |  |

**Returns:** `int`

---

<a id="wrs_from_parts"></a>

### `wrs_from_parts`

`function` | [include/webcrypto_rsa.h:36](../../include/webcrypto_rsa.h#L36)

```c
int wrs_from_parts(const wrs_part *in, size_t count, wrs_key *out);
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

`function` | [include/webcrypto_rsa.h:38](../../include/webcrypto_rsa.h#L38)

```c
int wrs_encrypt(const wrs_key *pub, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *in, size_t n, uint8_t *out, size_t *outlen);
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

---

<a id="wrs_decrypt"></a>

### `wrs_decrypt`

`function` | [include/webcrypto_rsa.h:40](../../include/webcrypto_rsa.h#L40)

```c
int wrs_decrypt(const wrs_key *priv, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *in, size_t n, uint8_t *out, size_t *outlen);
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

---

<a id="wrs_sign"></a>

### `wrs_sign`

`function` | [include/webcrypto_rsa.h:43](../../include/webcrypto_rsa.h#L43)

```c
int wrs_sign(const wrs_key *priv, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t n, uint8_t *sig, size_t *siglen);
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

---

<a id="wrs_verify"></a>

### `wrs_verify`

`function` | [include/webcrypto_rsa.h:46](../../include/webcrypto_rsa.h#L46)

```c
int wrs_verify(const wrs_key *pub, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t n, const uint8_t *sig, size_t siglen);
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

---

<a id="wrs_prime"></a>

### `wrs_prime`

`function` | [include/webcrypto_rsa.h:49](../../include/webcrypto_rsa.h#L49)

```c
void wrs_prime(void);
```

Exercises the RSA code once before seccomp, like wcr_prime (which calls it).

*Called by:* [`wcr_prime`](src.webcrypto.c.md#wcr_prime)

---

## Macros

<a id="wrs_min_bits"></a>

### `WRS_MIN_BITS`

`macro` | [include/webcrypto_rsa.h:14](../../include/webcrypto_rsa.h#L14)

```c
#define WRS_MIN_BITS
```

---

<a id="wrs_max_bits"></a>

### `WRS_MAX_BITS`

`macro` | [include/webcrypto_rsa.h:15](../../include/webcrypto_rsa.h#L15)

```c
#define WRS_MAX_BITS
```

what a page may import; generation starts at 2048

---

<a id="wrs_max_mod"></a>

### `WRS_MAX_MOD`

`macro` | [include/webcrypto_rsa.h:16](../../include/webcrypto_rsa.h#L16)

```c
#define WRS_MAX_MOD
```

---

<a id="wrs_max_der"></a>

### `WRS_MAX_DER`

`macro` | [include/webcrypto_rsa.h:17](../../include/webcrypto_rsa.h#L17)

```c
#define WRS_MAX_DER
```

---

<a id="wrs_parts"></a>

### `WRS_PARTS`

`macro` | [include/webcrypto_rsa.h:18](../../include/webcrypto_rsa.h#L18)

```c
#define WRS_PARTS
```

PKCS#8 of the largest key fits

---
