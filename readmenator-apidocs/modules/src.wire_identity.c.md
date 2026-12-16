# `src/wire_identity.c`

> Source: [src/wire_identity.c:1](../../src/wire_identity.c#L1) | language `c` | coverage 100.0% | [API index](../index.md)

The connection says what the User-Agent says (spec/wire_identity.md).

Pure.

## Contents

- **Functions:** [`wid_h2_settings`](#wid_h2_settings), [`wid_h2_rank`](#wid_h2_rank), [`wid_h2_order`](#wid_h2_order), [`wid_rsl_parse`](#wid_rsl_parse), [`wid_ech_grease`](#wid_ech_grease)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_wire_identity_c__wid_h2_order(["wid_h2_order"])
    n_src_wire_identity_c__wid_h2_rank(["wid_h2_rank"])
    n_src_wire_identity_c__wid_h2_settings(["wid_h2_settings"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_wire_identity_c__wid_ech_grease(["wid_ech_grease"])
    n_src_wire_identity_c__wid_h2_order --> n_src_wire_identity_c__wid_h2_rank
    n_src_wire_identity_c__wid_h2_settings -.-> n_src_wamr_glue_c__memcpy
    n_src_wire_identity_c__wid_ech_grease -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="wid_h2_settings"></a>

### `wid_h2_settings`

`function` | [src/wire_identity.c:8](../../src/wire_identity.c#L8)

```c
size_t wid_h2_settings(wid_h2_setting *out, size_t cap)
```

Firefox's SETTINGS into out[0..3]; 4, or 0 when out is NULL or cap < 4.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `wid_h2_setting *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`wid_h2_settings`](#wid_h2_settings) (include/wire_identity.h:69).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="wid_h2_rank"></a>

### `wid_h2_rank`

`function` | [src/wire_identity.c:20](../../src/wire_identity.c#L20)

```c
int wid_h2_rank(const uint8_t *name, size_t len)
```

Rank of a lower-case header name (HTTP/2 names are lower case).

NULL => WID_RANK_OTHER.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wid_h2_rank`](#wid_h2_rank) (include/wire_identity.h:72).

*Called by:* [`wid_h2_order`](#wid_h2_order)

---

<a id="wid_h2_order"></a>

### `wid_h2_order`

`function` | [src/wire_identity.c:40](../../src/wire_identity.c#L40)

```c
size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap)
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

> **Inherited:** Documentation from [`wid_h2_order`](#wid_h2_order) (include/wire_identity.h:77).

*Calls:* [`wid_h2_rank`](#wid_h2_rank)

---

<a id="wid_rsl_parse"></a>

### `wid_rsl_parse`

`function` | [src/wire_identity.c:57](../../src/wire_identity.c#L57)

```c
int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment)
```

Server record_size_limit body: 1 and *fragment = largest plaintext to send when well formed (len 2, WID_RSL_MIN <= value <= WID_RSL_VALUE); 0 otherwise (*fragment untouched).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `in` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `fragment` | `unsigned *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wid_rsl_parse`](#wid_rsl_parse) (include/wire_identity.h:81).

---

<a id="wid_ech_grease"></a>

### `wid_ech_grease`

`function` | [src/wire_identity.c:65](../../src/wire_identity.c#L65)

```c
size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap)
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

> **Inherited:** Documentation from [`wid_ech_grease`](#wid_ech_grease) (include/wire_identity.h:85).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---
