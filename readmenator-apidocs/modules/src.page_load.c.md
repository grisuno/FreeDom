# `src/page_load.c`

> Source: [src/page_load.c:1](../../src/page_load.c#L1) | language `c` | coverage 38.5% | [API index](../index.md)

## Contents

- **Structs:** [`pgl_fonts`](#pgl_fonts)
- **Functions:** [`pgl_css_free`](#pgl_css_free), [`pgl_run`](#pgl_run), [`pgl_fonts_new`](#pgl_fonts_new), [`pgl_fonts_run`](#pgl_fonts_run), [`pgl_fonts_apply`](#pgl_fonts_apply), [`pgl_fonts_url`](#pgl_fonts_url), [`pgl_fonts_free`](#pgl_fonts_free)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`PGL_CSS_MAX_SHEETS`](#pgl_css_max_sheets), [`PGL_CSS_MAX_BYTES`](#pgl_css_max_bytes), [`PGL_FONTS_MAX`](#pgl_fonts_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_page_load_c__pgl_fonts_new(["pgl_fonts_new"])
    n_src_page_load_c__pgl_css_free(["pgl_css_free"])
    n_src_page_load_c__pgl_fonts_free(["pgl_fonts_free"])
    n_src_page_load_c__PGL_FONTS_MAX(["PGL_FONTS_MAX"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_include_webfont_load_h__free["webfont_load.free"]
    n_src_page_load_c__pgl_run(["pgl_run"])
    n_include_prefetch_h__pf_pool_finish["prefetch.pf_pool_finish"]
    n_src_prefetch_c__pf_pool_start_page["prefetch.pf_pool_start_page"]
    n_src_tab_parent_c__tab_load_full["tab_parent.tab_load_full"]
    n_include_tab_h__free_ctx["tab.free_ctx"]
    n_src_page_load_c__pgl_fonts_run(["pgl_fonts_run"])
    n_include_webfont_load_h__wf_prefetch_document["webfont_load.wf_prefetch_document"]
    n_src_page_load_c__pgl_fonts_apply(["pgl_fonts_apply"])
    n_src_webfont_load_c__wf_load_document["webfont_load.wf_load_document"]
    n_src_page_load_c__pgl_fonts_new --> n_src_page_load_c__pgl_css_free
    n_src_page_load_c__pgl_fonts_new --> n_src_page_load_c__pgl_fonts_free
    n_src_page_load_c__pgl_fonts_free --> n_src_page_load_c__pgl_css_free
    n_src_page_load_c__PGL_FONTS_MAX -.-> n_src_wamr_glue_c__memcpy
    n_src_page_load_c__pgl_css_free -.-> n_include_webfont_load_h__free
    n_src_page_load_c__pgl_run -.-> n_include_prefetch_h__pf_pool_finish
    n_src_page_load_c__pgl_run -.-> n_src_prefetch_c__pf_pool_start_page
    n_src_page_load_c__pgl_run -.-> n_src_tab_parent_c__tab_load_full
    n_src_page_load_c__pgl_fonts_new -.-> n_include_tab_h__free_ctx
    n_src_page_load_c__pgl_fonts_run -.-> n_include_webfont_load_h__wf_prefetch_document
    n_src_page_load_c__pgl_fonts_apply -.-> n_src_webfont_load_c__wf_load_document
    n_src_page_load_c__pgl_fonts_free -.-> n_include_webfont_load_h__free
```

## Structs

<a id="pgl_fonts"></a>

### `pgl_fonts`

`struct` | [src/page_load.c:102](../../src/page_load.c#L102)

```c
struct pgl_fonts
```

---

## Functions

<a id="pgl_css_free"></a>

### `pgl_css_free`

`function` | [src/page_load.c:31](../../src/page_load.c#L31)

```c
void pgl_css_free(pgl_css *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `pgl_css *` |  |  |

*Calls:* [`free`](include.webfont_load.h.md#free)

*Called by:* [`pgl_fonts_free`](#pgl_fonts_free), [`pgl_fonts_new`](#pgl_fonts_new)

---

<a id="pgl_run"></a>

### `pgl_run`

`function` | [src/page_load.c:76](../../src/page_load.c#L76)

```c
void pgl_run(pgl_load *l)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pgl_load *` |  |  |

*Calls:* [`pf_pool_finish`](include.prefetch.h.md#pf_pool_finish), [`pf_pool_start_page`](src.prefetch.c.md#pf_pool_start_page), [`tab_load_full`](src.tab_parent.c.md#tab_load_full)

---

<a id="pgl_fonts_new"></a>

### `pgl_fonts_new`

`function` | [src/page_load.c:114](../../src/page_load.c#L114)

```c
pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url, tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *))
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `pgl_css *` |  |  |
| `html` | `char *` |  |  |
| `html_len` | `size_t` |  |  |
| `url` | `char *` |  |  |
| `fetch` | `tab_fetch_fn` |  |  |
| `fetch_ctx` | `void *` |  |  |
| `void` | `void (*free_ctx)( *)` |  |  |

**Returns:** `pgl_fonts *`

*Calls:* [`free_ctx`](include.tab.h.md#free_ctx), [`pgl_css_free`](#pgl_css_free), [`pgl_fonts_free`](#pgl_fonts_free)

---

<a id="pgl_fonts_run"></a>

### `pgl_fonts_run`

`function` | [src/page_load.c:163](../../src/page_load.c#L163)

```c
void pgl_fonts_run(pgl_fonts *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `pgl_fonts *` |  |  |

*Calls:* [`wf_prefetch_document`](include.webfont_load.h.md#wf_prefetch_document)

---

<a id="pgl_fonts_apply"></a>

### `pgl_fonts_apply`

`function` | [src/page_load.c:168](../../src/page_load.c#L168)

```c
int pgl_fonts_apply(pgl_fonts *f)
```

any thread: network

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `pgl_fonts *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pgl_fonts_apply`](#pgl_fonts_apply) (include/page_load.h:58).

*Calls:* [`wf_load_document`](src.webfont_load.c.md#wf_load_document)

---

<a id="pgl_fonts_url"></a>

### `pgl_fonts_url`

`function` `const` | [src/page_load.c:173](../../src/page_load.c#L173)

```c
const char *pgl_fonts_url(const pgl_fonts *f)
```

window thread: never network; faces registered

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `pgl_fonts *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`pgl_fonts_url`](#pgl_fonts_url) (include/page_load.h:59).

---

<a id="pgl_fonts_free"></a>

### `pgl_fonts_free`

`function` | [src/page_load.c:175](../../src/page_load.c#L175)

```c
void pgl_fonts_free(pgl_fonts *f)
```

the document they belong to; NULL = none

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `pgl_fonts *` |  |  |

> **Inherited:** Documentation from [`pgl_fonts_free`](#pgl_fonts_free) (include/page_load.h:60).

*Calls:* [`free`](include.webfont_load.h.md#free), [`pgl_css_free`](#pgl_css_free)

*Called by:* [`pgl_fonts_new`](#pgl_fonts_new)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/page_load.c:4](../../src/page_load.c#L4)

```c
#define _GNU_SOURCE
```

page_load -- see include/page_load.h and spec/page_load.md.

---

<a id="pgl_css_max_sheets"></a>

### `PGL_CSS_MAX_SHEETS`

`macro` | [src/page_load.c:18](../../src/page_load.c#L18)

```c
#define PGL_CSS_MAX_SHEETS
```

@font-face stash bounds (spec/webfont.md b3b, anti-DoS).

Beyond them the pass runs on what fit.

---

<a id="pgl_css_max_bytes"></a>

### `PGL_CSS_MAX_BYTES`

`macro` | [src/page_load.c:19](../../src/page_load.c#L19)

```c
#define PGL_CSS_MAX_BYTES
```

---

<a id="pgl_fonts_max"></a>

### `PGL_FONTS_MAX`

`macro` | [src/page_load.c:20](../../src/page_load.c#L20)

```c
#define PGL_FONTS_MAX
```

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---
