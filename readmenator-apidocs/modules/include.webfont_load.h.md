# `include/webfont_load.h`

> Source: [include/webfont_load.h:1](../../include/webfont_load.h#L1) | language `h` | coverage 37.5% | [API index](../index.md)

## Contents

- **Structs:** [`wf_sheet`](#wf_sheet)
- **Functions:** [`free`](#free), [`wf_load_document`](#wf_load_document), [`wf_prefetch_document`](#wf_prefetch_document)
- **Macros:** [`WF_LOAD_TRIES_PER_KEY`](#wf_load_tries_per_key), [`WF_LOAD_MAX_KEYS`](#wf_load_max_keys), [`WF_LOAD_MAX_FETCHES`](#wf_load_max_fetches)

## Structs

<a id="wf_sheet"></a>

### `wf_sheet`

`struct` | [include/webfont_load.h:24](../../include/webfont_load.h#L24)

```c
typedef struct wf_sheet
```

One collected stylesheet: text plus the URL it was fetched from (the resolution base for its relative font URLs; inline <style> uses page_url).

---

## Functions

<a id="free"></a>

### `free`

`function` | [include/webfont_load.h:31](../../include/webfont_load.h#L31)

```c
* free()), *out_status the HTTP status. Nonzero on refusal/error (fail-closed: * the face is skipped, never the page). Implemented by the parent around its * own policy-gated fetcher. */ typedef int (
```

**Returns:** `*`

*Called by:* [`HL_JS_NAV_MAX`](src.freedom.c.md#hl_js_nav_max), [`elsewhere`](src.freedom.c.md#elsewhere), [`gets`](src.freedom.c.md#gets), [`parent`](src.freedom.c.md#parent), [`pgl_css_free`](src.page_load.c.md#pgl_css_free), [`pgl_fonts_free`](src.page_load.c.md#pgl_fonts_free), [`WF_DATA_URL_MAX`](src.webfont_load.c.md#wf_data_url_max)

---

<a id="wf_load_document"></a>

### `wf_load_document`

`function` | [include/webfont_load.h:49](../../include/webfont_load.h#L49)

```c
int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url, const wf_sheet *extern_sheets, size_t nextern, const char *html, size_t html_len, unsigned weights);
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

*Called by:* [`first`](src.freedom.c.md#first), [`pgl_fonts_apply`](src.page_load.c.md#pgl_fonts_apply)

---

<a id="wf_prefetch_document"></a>

### `wf_prefetch_document`

`function` | [include/webfont_load.h:59](../../include/webfont_load.h#L59)

```c
int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url, const wf_sheet *extern_sheets, size_t nextern, const char *html, size_t html_len, unsigned weights);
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

*Called by:* [`pgl_fonts_more`](src.page_load.c.md#pgl_fonts_more), [`pgl_fonts_run`](src.page_load.c.md#pgl_fonts_run)

---

## Macros

<a id="wf_load_tries_per_key"></a>

### `WF_LOAD_TRIES_PER_KEY`

`macro` | [include/webfont_load.h:53](../../include/webfont_load.h#L53)

```c
#define WF_LOAD_TRIES_PER_KEY
```

---

<a id="wf_load_max_keys"></a>

### `WF_LOAD_MAX_KEYS`

`macro` | [include/webfont_load.h:54](../../include/webfont_load.h#L54)

```c
#define WF_LOAD_MAX_KEYS
```

---

<a id="wf_load_max_fetches"></a>

### `WF_LOAD_MAX_FETCHES`

`macro` | [include/webfont_load.h:55](../../include/webfont_load.h#L55)

```c
#define WF_LOAD_MAX_FETCHES
```

---
