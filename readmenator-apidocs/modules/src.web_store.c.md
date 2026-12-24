# `src/web_store.c`

> Source: [src/web_store.c:1](../../src/web_store.c#L1) | language `c` | coverage 23.1% | [API index](../index.md)

## Contents

- **Structs:** [`span`](#span), [`crx3`](#crx3)
- **Type Aliases:** [`signed_data`](#signed_data)
- **Functions:** [`cws_item_id`](#cws_item_id), [`cws_crx_url`](#cws_crx_url), [`cws_crx_id`](#cws_crx_id), [`cws_crx_verify`](#cws_crx_verify)
- **Macros:** [`CRX_HEAD`](#crx_head), [`CRX_ID_BYTES`](#crx_id_bytes), [`PB_RSA`](#pb_rsa), [`PB_ECDSA`](#pb_ecdsa), [`PB_SIGNED`](#pb_signed)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class span
    <<struct>> span
    class signed_data
    <<type_alias>> signed_data
    class crx3
    <<struct>> crx3
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_web_store_c__cws_item_id(["cws_item_id"])
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_web_store_c__cws_crx_id(["cws_crx_id"])
    n_src_shims_tracks_js__parse["tracks.parse"]
    n_src_web_store_c__cws_crx_verify(["cws_crx_verify"])
    n_src_web_store_c__cws_item_id -.-> n_src_css_color_c__strncmp
    n_src_web_store_c__cws_item_id -.-> n_src_wamr_glue_c__memcpy
    n_src_web_store_c__cws_crx_id -.-> n_src_shims_tracks_js__parse
    n_src_web_store_c__cws_crx_verify -.-> n_src_shims_tracks_js__parse
```

## Structs

<a id="span"></a>

### `span`

`struct` `const` | [src/web_store.c:23](../../src/web_store.c#L23)

```c
typedef struct span { const uint8_t *p; size_t n; } span;
```

---

<a id="crx3"></a>

### `crx3`

`struct` | [src/web_store.c:25](../../src/web_store.c#L25)

```c
typedef struct crx3
```

---

## Type Aliases

<a id="signed_data"></a>

### `signed_data`

`type_alias` | [src/web_store.c:24](../../src/web_store.c#L24)

```c
typedef struct crx3 { span signed_data;
```

---

## Functions

<a id="cws_item_id"></a>

### `cws_item_id`

`function` | [src/web_store.c:40](../../src/web_store.c#L40)

```c
int cws_item_id(const char *url, char out[CWS_ID_LEN + 1])
```

The extension a store page is about: 1 and its id (NUL-terminated), else 0 and "".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `CWS_ID_LEN` | `char out[ + 1]` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cws_item_id`](#cws_item_id) (include/web_store.h:28).

*Calls:* [`strncmp`](src.css_color.c.md#strncmp), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="cws_crx_url"></a>

### `cws_crx_url`

`function` | [src/web_store.c:63](../../src/web_store.c#L63)

```c
int cws_crx_url(const char *id, char *out, size_t cap)
```

Where the package of that extension is served.

0, or -1 (not an id, no room).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `id` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cws_crx_url`](#cws_crx_url) (include/web_store.h:31).

---

<a id="cws_crx_id"></a>

### `cws_crx_id`

`function` | [src/web_store.c:146](../../src/web_store.c#L146)

```c
int cws_crx_id(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1])
```

The id a CRX3 package claims, unverified: 1, or 0 and "".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `CWS_ID_LEN` | `char out[ + 1]` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cws_crx_id`](#cws_crx_id) (include/web_store.h:34).

*Calls:* [`parse`](src.shims.tracks.js.md#parse)

---

<a id="cws_crx_verify"></a>

### `cws_crx_verify`

`function` | [src/web_store.c:179](../../src/web_store.c#L179)

```c
cws_status cws_crx_verify(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `CWS_ID_LEN` | `char out[ + 1]` |  |  |

**Returns:** `cws_status`

*Calls:* [`parse`](src.shims.tracks.js.md#parse)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_store.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="crx_head"></a>

### `CRX_HEAD`

`macro` | [src/web_store.c:17](../../src/web_store.c#L17)

```c
#define CRX_HEAD
```

---

<a id="crx_id_bytes"></a>

### `CRX_ID_BYTES`

`macro` | [src/web_store.c:18](../../src/web_store.c#L18)

```c
#define CRX_ID_BYTES
```

---

<a id="pb_rsa"></a>

### `PB_RSA`

`macro` | [src/web_store.c:19](../../src/web_store.c#L19)

```c
#define PB_RSA
```

---

<a id="pb_ecdsa"></a>

### `PB_ECDSA`

`macro` | [src/web_store.c:20](../../src/web_store.c#L20)

```c
#define PB_ECDSA
```

---

<a id="pb_signed"></a>

### `PB_SIGNED`

`macro` | [src/web_store.c:21](../../src/web_store.c#L21)

```c
#define PB_SIGNED
```

---
