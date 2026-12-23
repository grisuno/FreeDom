# `include/web_store.h`

> Source: [include/web_store.h:1](../../include/web_store.h#L1) | language `h` | coverage 37.5% | [API index](../index.md)

## Contents

- **Enums:** [`cws_status`](#cws_status)
- **Functions:** [`cws_item_id`](#cws_item_id), [`cws_crx_url`](#cws_crx_url), [`cws_crx_id`](#cws_crx_id)
- **Macros:** [`CWS_ID_LEN`](#cws_id_len), [`CWS_URL_MAX`](#cws_url_max), [`CWS_MAX_PROOFS`](#cws_max_proofs)

## Enums

<a id="cws_status"></a>

### `cws_status`

`enum` | [include/web_store.h:21](../../include/web_store.h#L21)

```c
typedef enum cws_status
```

---

## Functions

<a id="cws_item_id"></a>

### `cws_item_id`

`function` | [include/web_store.h:28](../../include/web_store.h#L28)

```c
int cws_item_id(const char *url, char out[CWS_ID_LEN + 1]);
```

The extension a store page is about: 1 and its id (NUL-terminated), else 0 and "".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `CWS_ID_LEN` | `char out[ + 1]` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_store.c.md#llvmfuzzertestoneinput), [`addons_store_click`](gui.bui_addons.c.md#addons_store_click), [`addons_store_state`](gui.bui_addons.c.md#addons_store_state)

---

<a id="cws_crx_url"></a>

### `cws_crx_url`

`function` | [include/web_store.h:31](../../include/web_store.h#L31)

```c
int cws_crx_url(const char *id, char *out, size_t cap);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_store.c.md#llvmfuzzertestoneinput), [`addons_store_click`](gui.bui_addons.c.md#addons_store_click)

---

<a id="cws_crx_id"></a>

### `cws_crx_id`

`function` | [include/web_store.h:34](../../include/web_store.h#L34)

```c
int cws_crx_id(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1]);
```

The id a CRX3 package claims, unverified: 1, or 0 and "".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `CWS_ID_LEN` | `char out[ + 1]` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_store.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="cws_id_len"></a>

### `CWS_ID_LEN`

`macro` | [include/web_store.h:17](../../include/web_store.h#L17)

```c
#define CWS_ID_LEN
```

---

<a id="cws_url_max"></a>

### `CWS_URL_MAX`

`macro` | [include/web_store.h:18](../../include/web_store.h#L18)

```c
#define CWS_URL_MAX
```

---

<a id="cws_max_proofs"></a>

### `CWS_MAX_PROOFS`

`macro` | [include/web_store.h:19](../../include/web_store.h#L19)

```c
#define CWS_MAX_PROOFS
```

---
