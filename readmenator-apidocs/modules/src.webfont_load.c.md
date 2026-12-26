# `src/webfont_load.c`

> Source: [src/webfont_load.c:1](../../src/webfont_load.c#L1) | language `c` | coverage 70.0% | [API index](../index.md)

## Contents

- **Structs:** [`wf_key`](#wf_key), [`wf_cursor`](#wf_cursor)
- **Type Aliases:** [`hash`](#hash), [`fetch`](#fetch)
- **Functions:** [`ref`](#ref), [`wf_load_document`](#wf_load_document), [`wf_prefetch_document`](#wf_prefetch_document)
- **Macros:** [`WF_PASS_WEIGHT`](#wf_pass_weight), [`WF_DATA_URL_MAX`](#wf_data_url_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class hash
    <<type_alias>> hash
    class wf_key
    <<struct>> wf_key
    class fetch
    <<type_alias>> fetch
    class wf_cursor
    <<struct>> wf_cursor
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_webfont_load_c__WF_DATA_URL_MAX(["WF_DATA_URL_MAX"])
    n_include_text_shape_h__tsh_webfont_register_weight["text_shape.tsh_webfont_register_weight"]
    n_include_webfont_h__wf_name_hash["webfont.wf_name_hash"]
    n_include_webfont_h__wf_supported_format["webfont.wf_supported_format"]
    n_include_webfont_h__wf_weight_face["webfont.wf_weight_face"]
    n_include_webfont_load_h__free["webfont_load.free"]
    n_src_req_meta_c__rqm_set_ask["req_meta.rqm_set_ask"]
    n_src_webfont_load_c__WF_DATA_URL_MAX -.-> n_include_text_shape_h__tsh_webfont_register_weight
    n_src_webfont_load_c__WF_DATA_URL_MAX -.-> n_include_webfont_h__wf_name_hash
    n_src_webfont_load_c__WF_DATA_URL_MAX -.-> n_include_webfont_h__wf_supported_format
    n_src_webfont_load_c__WF_DATA_URL_MAX -.-> n_include_webfont_h__wf_weight_face
    n_src_webfont_load_c__WF_DATA_URL_MAX -.-> n_include_webfont_load_h__free
    n_src_webfont_load_c__WF_DATA_URL_MAX -.-> n_src_req_meta_c__rqm_set_ask
```

## Structs

<a id="wf_key"></a>

### `wf_key`

`struct` | [src/webfont_load.c:31](../../src/webfont_load.c#L31)

```c
typedef struct wf_key
```

Per-key attempt state for in-src-list fallback.

---

<a id="wf_cursor"></a>

### `wf_cursor`

`struct` | [src/webfont_load.c:41](../../src/webfont_load.c#L41)

```c
typedef struct wf_cursor
```

Loader cursor: keys, budgets and counters shared across sheets so first-wins and caps hold document-wide, not per sheet.

---

## Type Aliases

<a id="hash"></a>

### `hash`

`type_alias` | [src/webfont_load.c:31](../../src/webfont_load.c#L31)

```c
typedef struct wf_key { unsigned hash;
```

Per-key attempt state for in-src-list fallback.

---

<a id="fetch"></a>

### `fetch`

`type_alias` | [src/webfont_load.c:41](../../src/webfont_load.c#L41)

```c
typedef struct wf_cursor { wf_fetch_fn fetch;
```

Loader cursor: keys, budgets and counters shared across sheets so first-wins and caps hold document-wide, not per sheet.

---

## Functions

<a id="ref"></a>

### `ref`

`function` | [src/webfont_load.c:163](../../src/webfont_load.c#L163)

```c
* their ref (the register call copies what it keeps). */ if (!is_data) free(fbytes);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `keeps` | `the register call copies what it` |  |  |

**Returns:** `* their`

---

<a id="wf_load_document"></a>

### `wf_load_document`

`function` | [src/webfont_load.c:274](../../src/webfont_load.c#L274)

```c
int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url, const wf_sheet *extern_sheets, size_t nextern, const char *html, size_t html_len, unsigned weights)
```

Full document pass.

Scans extern sheets in order, then inline <style> bodies in document order (matching the worker sheet order extern-then-inline), picks the first supported format per (family, bold, italic) with in-list fallback (up to WF_LOAD_TRIES_PER_KEY URLs per key), resolves each URL (data: decoded locally, https absolute or https-resolved; anything else skipped), GETs it through fetch, checks status/ctype/size caps and registers the magic-valid bytes. fetch == NULL (untrusted page): no-op, returns -1 without touching anything. page_url == NULL (local file) still runs in data:-only mode: data: faces decode locally, absolute https goes through the fetch gate, relative URLs are skipped (no base). weights: wf_weights_used of the sheets the caller did not keep; a face of a weight other than 400/700 is fetched only when some rule uses it. Returns faces registered.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fetch` | `wf_fetch_fn` |  |  |
| `fctx` | `void *` |  |  |
| `page_url` | `char *` |  |  |
| `extern_sheets` | `wf_sheet *` |  |  |
| `nextern` | `size_t` |  |  |
| `html` | `char *` |  |  |
| `html_len` | `size_t` |  |  |
| `weights` | `unsigned` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wf_load_document`](#wf_load_document) (include/webfont_load.h:49).

---

<a id="wf_prefetch_document"></a>

### `wf_prefetch_document`

`function` | [src/webfont_load.c:280](../../src/webfont_load.c#L280)

```c
int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url, const wf_sheet *extern_sheets, size_t nextern, const char *html, size_t html_len, unsigned weights)
```

The same pass, only calling fetch for each face wf_load_document would register (nothing is registered): the download half, safe on any thread (spec/page_load.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fetch` | `wf_fetch_fn` |  |  |
| `fctx` | `void *` |  |  |
| `page_url` | `char *` |  |  |
| `extern_sheets` | `wf_sheet *` |  |  |
| `nextern` | `size_t` |  |  |
| `html` | `char *` |  |  |
| `html_len` | `size_t` |  |  |
| `weights` | `unsigned` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wf_prefetch_document`](#wf_prefetch_document) (include/webfont_load.h:59).

---

## Macros

<a id="wf_pass_weight"></a>

### `WF_PASS_WEIGHT`

`macro` | [src/webfont_load.c:53](../../src/webfont_load.c#L53)

```c
#define WF_PASS_WEIGHT
```

---

<a id="wf_data_url_max"></a>

### `WF_DATA_URL_MAX`

`macro` | [src/webfont_load.c:81](../../src/webfont_load.c#L81)

```c
#define WF_DATA_URL_MAX
```

Upper bound on a data: font URL string: it must decode within the face cap (base64 inflates 4/3), plus scheme/mime slack.

Longer is rejected before decoding (fail closed, no big allocation).

*Calls:* [`tsh_webfont_register_weight`](include.text_shape.h.md#tsh_webfont_register_weight), [`wf_name_hash`](include.webfont.h.md#wf_name_hash), [`wf_supported_format`](include.webfont.h.md#wf_supported_format), [`wf_weight_face`](include.webfont.h.md#wf_weight_face), [`free`](include.webfont_load.h.md#free), [`rqm_set_ask`](src.req_meta.c.md#rqm_set_ask)

---
