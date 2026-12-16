# `include/wire_identity.h`

> Source: [include/wire_identity.h:1](../../include/wire_identity.h#L1) | language `h` | coverage 46.2% | [API index](../index.md)

The connection says what the User-Agent says (spec/wire_identity.md): Firefox 153's TLS

## Contents

- **Structs:** [`wid_h2_setting`](#wid_h2_setting), [`wid_h2_hdr`](#wid_h2_hdr)
- **Functions:** [`wid_h2_settings`](#wid_h2_settings), [`wid_h2_rank`](#wid_h2_rank), [`wid_h2_order`](#wid_h2_order), [`wid_rsl_parse`](#wid_rsl_parse), [`wid_ech_grease`](#wid_ech_grease)
- **Macros:** [`WID_TLS13_CIPHERS`](#wid_tls13_ciphers), [`WID_TLS12_CIPHERS`](#wid_tls12_ciphers), [`WID_GROUPS`](#wid_groups), [`WID_SIGALGS`](#wid_sigalgs), [`WID_SIGALGS_PQ`](#wid_sigalgs_pq), [`WID_EXT_RECORD_SIZE_LIMIT`](#wid_ext_record_size_limit), [`WID_EXT_DELEGATED_CRED`](#wid_ext_delegated_cred), [`WID_EXT_ECH`](#wid_ext_ech), [`WID_RSL_VALUE`](#wid_rsl_value), [`WID_RSL_MIN`](#wid_rsl_min), [`WID_ECH_ENC`](#wid_ech_enc), [`WID_ECH_PAYLOAD`](#wid_ech_payload), [`WID_ECH_RANDOM`](#wid_ech_random), [`WID_ECH_LEN`](#wid_ech_len), [`WID_DC_LEN`](#wid_dc_len), [`WID_H2_SETTINGS`](#wid_h2_settings), [`WID_H2_CONN_WINDOW`](#wid_h2_conn_window), [`WID_H2_MAX_HDRS`](#wid_h2_max_hdrs)
- **Variables:** [`wid_dc_body`](#wid_dc_body)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class wid_h2_setting
    <<struct>> wid_h2_setting
    class wid_h2_hdr
    <<struct>> wid_h2_hdr
```

## Structs

<a id="wid_h2_setting"></a>

### `wid_h2_setting`

`struct` | [include/wire_identity.h:46](../../include/wire_identity.h#L46)

```c
typedef struct { int32_t id; uint32_t value; } wid_h2_setting;
```

HTTP/2 (layout mirrors nghttp2_settings_entry; the glue asserts it).

---

<a id="wid_h2_hdr"></a>

### `wid_h2_hdr`

`struct` | [include/wire_identity.h:51](../../include/wire_identity.h#L51)

```c
typedef struct
```

---

## Functions

<a id="wid_h2_settings"></a>

### `wid_h2_settings`

`function` | [include/wire_identity.h:69](../../include/wire_identity.h#L69)

```c
size_t wid_h2_settings(wid_h2_setting *out, size_t cap);
```

Firefox's SETTINGS into out[0..3]; 4, or 0 when out is NULL or cap < 4.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `wid_h2_setting *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`nghttp2_submit_settings`](src.wire_h2.c.md#nghttp2_submit_settings)

---

<a id="wid_h2_rank"></a>

### `wid_h2_rank`

`function` | [include/wire_identity.h:72](../../include/wire_identity.h#L72)

```c
int wid_h2_rank(const uint8_t *name, size_t len);
```

Rank of a lower-case header name (HTTP/2 names are lower case).

NULL => WID_RANK_OTHER.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_wire_identity.c.md#llvmfuzzertestoneinput)

---

<a id="wid_h2_order"></a>

### `wid_h2_order`

`function` | [include/wire_identity.h:77](../../include/wire_identity.h#L77)

```c
size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap);
```

Stable reorder of in[0..n) into out by rank; every "te" is dropped and "te: trailers" appended.

Pointers only, no byte is copied. Returns the count written, or 0 when it does not fit (cap < n + 1), n > WID_H2_MAX_HDRS, or in/out is NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `in` | `wid_h2_hdr *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `wid_h2_hdr *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_wire_identity.c.md#llvmfuzzertestoneinput), [`nghttp2_submit_request`](src.wire_h2.c.md#nghttp2_submit_request)

---

<a id="wid_rsl_parse"></a>

### `wid_rsl_parse`

`function` | [include/wire_identity.h:81](../../include/wire_identity.h#L81)

```c
int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment);
```

Server record_size_limit body: 1 and *fragment = largest plaintext to send when well formed (len 2, WID_RSL_MIN <= value <= WID_RSL_VALUE); 0 otherwise (*fragment untouched).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `in` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `fragment` | `unsigned *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_wire_identity.c.md#llvmfuzzertestoneinput)

---

<a id="wid_ech_grease"></a>

### `wid_ech_grease`

`function` | [include/wire_identity.h:85](../../include/wire_identity.h#L85)

```c
size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap);
```

ECH GREASE extension body from rnd (>= WID_ECH_RANDOM bytes).

WID_ECH_LEN, or 0 when rnd/out is NULL, rnd_len < WID_ECH_RANDOM or cap < WID_ECH_LEN.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rnd` | `uint8_t *` |  |  |
| `rnd_len` | `size_t` |  |  |
| `out` | `uint8_t *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_wire_identity.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="wid_tls13_ciphers"></a>

### `WID_TLS13_CIPHERS`

`macro` | [include/wire_identity.h:15](../../include/wire_identity.h#L15)

```c
#define WID_TLS13_CIPHERS
```

Firefox 153 ClientHello, OpenSSL spelling, wire order.

The PQ hybrid stays first and keyed.

---

<a id="wid_tls12_ciphers"></a>

### `WID_TLS12_CIPHERS`

`macro` | [include/wire_identity.h:16](../../include/wire_identity.h#L16)

```c
#define WID_TLS12_CIPHERS
```

---

<a id="wid_groups"></a>

### `WID_GROUPS`

`macro` | [include/wire_identity.h:22](../../include/wire_identity.h#L22)

```c
#define WID_GROUPS
```

---

<a id="wid_sigalgs"></a>

### `WID_SIGALGS`

`macro` | [include/wire_identity.h:23](../../include/wire_identity.h#L23)

```c
#define WID_SIGALGS
```

---

<a id="wid_sigalgs_pq"></a>

### `WID_SIGALGS_PQ`

`macro` | [include/wire_identity.h:27](../../include/wire_identity.h#L27)

```c
#define WID_SIGALGS_PQ
```

Prepended only under SF_POLICY_STRICT_PQ, which demands a PQ signature.

---

<a id="wid_ext_record_size_limit"></a>

### `WID_EXT_RECORD_SIZE_LIMIT`

`macro` | [include/wire_identity.h:29](../../include/wire_identity.h#L29)

```c
#define WID_EXT_RECORD_SIZE_LIMIT
```

---

<a id="wid_ext_delegated_cred"></a>

### `WID_EXT_DELEGATED_CRED`

`macro` | [include/wire_identity.h:30](../../include/wire_identity.h#L30)

```c
#define WID_EXT_DELEGATED_CRED
```

---

<a id="wid_ext_ech"></a>

### `WID_EXT_ECH`

`macro` | [include/wire_identity.h:31](../../include/wire_identity.h#L31)

```c
#define WID_EXT_ECH
```

---

<a id="wid_rsl_value"></a>

### `WID_RSL_VALUE`

`macro` | [include/wire_identity.h:32](../../include/wire_identity.h#L32)

```c
#define WID_RSL_VALUE
```

---

<a id="wid_rsl_min"></a>

### `WID_RSL_MIN`

`macro` | [include/wire_identity.h:33](../../include/wire_identity.h#L33)

```c
#define WID_RSL_MIN
```

what Firefox announces: 2^14 + 1

---

<a id="wid_ech_enc"></a>

### `WID_ECH_ENC`

`macro` | [include/wire_identity.h:36](../../include/wire_identity.h#L36)

```c
#define WID_ECH_ENC
```

ECH GREASE: outer, HKDF-SHA256, AES-128-GCM, random config_id, 32-byte enc, random payload.

---

<a id="wid_ech_payload"></a>

### `WID_ECH_PAYLOAD`

`macro` | [include/wire_identity.h:37](../../include/wire_identity.h#L37)

```c
#define WID_ECH_PAYLOAD
```

---

<a id="wid_ech_random"></a>

### `WID_ECH_RANDOM`

`macro` | [include/wire_identity.h:38](../../include/wire_identity.h#L38)

```c
#define WID_ECH_RANDOM
```

---

<a id="wid_ech_len"></a>

### `WID_ECH_LEN`

`macro` | [include/wire_identity.h:39](../../include/wire_identity.h#L39)

```c
#define WID_ECH_LEN
```

---

<a id="wid_dc_len"></a>

### `WID_DC_LEN`

`macro` | [include/wire_identity.h:42](../../include/wire_identity.h#L42)

```c
#define WID_DC_LEN
```

delegated_credentials ClientHello body: ecdsa_secp256r1_sha256, 384, 521, ecdsa_sha1.

---

<a id="wid_h2_settings"></a>

### `WID_H2_SETTINGS`

`macro` | [include/wire_identity.h:47](../../include/wire_identity.h#L47)

```c
#define WID_H2_SETTINGS
```

---

<a id="wid_h2_conn_window"></a>

### `WID_H2_CONN_WINDOW`

`macro` | [include/wire_identity.h:48](../../include/wire_identity.h#L48)

```c
#define WID_H2_CONN_WINDOW
```

---

<a id="wid_h2_max_hdrs"></a>

### `WID_H2_MAX_HDRS`

`macro` | [include/wire_identity.h:49](../../include/wire_identity.h#L49)

```c
#define WID_H2_MAX_HDRS
```

---

## Variables

<a id="wid_dc_body"></a>

### `wid_dc_body`

`variable` `const` `extern` | [include/wire_identity.h:43](../../include/wire_identity.h#L43)

```c
extern const uint8_t wid_dc_body[WID_DC_LEN];
```

#define WID_EXT_RECORD_SIZE_LIMIT  28u #define WID_EXT_DELEGATED_CRED     34u #define WID_EXT_ECH                65037u #define WID_RSL_VALUE              16385u  /* what Firefox announces: 2^14 + 1 #define WID_RSL_MIN                513u    /* OpenSSL's smallest send fragment (512) + type byte /* ECH GREASE: outer, HKDF-SHA256, AES-128-GCM, random config_id, 32-byte enc, random payload. #define WID_ECH_ENC        32u #define WID_ECH_PAYLOAD    240u #define WID_ECH_RANDOM     (1u + WID_ECH_ENC + WID_ECH_PAYLOAD) #define WID_ECH_LEN        (1u + 2u + 2u + 1u + 2u + WID_ECH_ENC + 2u + WID_ECH_PAYLOAD) /* delegated_credentials ClientHello body: ecdsa_secp256r1_sha256, 384, 521, ecdsa_sha1. define WID_DC_LEN 10u

---
