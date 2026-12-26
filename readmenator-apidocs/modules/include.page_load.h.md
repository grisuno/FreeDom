# `include/page_load.h`

> Source: [include/page_load.h:1](../../include/page_load.h#L1) | language `h` | coverage 38.5% | [API index](../index.md)

## Contents

- **Structs:** [`pgl_css`](#pgl_css), [`pgl_load`](#pgl_load)
- **Type Aliases:** [`caller`](#caller), [`pgl_fonts`](#pgl_fonts)
- **Functions:** [`pgl_css_free`](#pgl_css_free), [`pgl_run`](#pgl_run), [`scan`](#scan), [`new`](#new), [`pgl_fonts_run`](#pgl_fonts_run), [`pgl_fonts_apply`](#pgl_fonts_apply), [`pgl_fonts_url`](#pgl_fonts_url), [`pgl_fonts_free`](#pgl_fonts_free)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class pgl_css
    <<struct>> pgl_css
    class caller
    <<type_alias>> caller
    class pgl_load
    <<struct>> pgl_load
    class pgl_fonts
    <<type_alias>> pgl_fonts
```

## Structs

<a id="pgl_css"></a>

### `pgl_css`

`struct` | [include/page_load.h:17](../../include/page_load.h#L17)

```c
typedef struct pgl_css
```

The stylesheets a load was served: text plus the absolute URL it came from ("" = no base).

---

<a id="pgl_load"></a>

### `pgl_load`

`struct` | [include/page_load.h:27](../../include/page_load.h#L27)

```c
typedef struct pgl_load
```

---

## Type Aliases

<a id="caller"></a>

### `caller`

`type_alias` | [include/page_load.h:26](../../include/page_load.h#L26)

```c
typedef struct pgl_load { /* In. t is configured (grants, identity, cookies, viewport) by the caller;
```

---

<a id="pgl_fonts"></a>

### `pgl_fonts`

`type_alias` | [include/page_load.h:52](../../include/page_load.h#L52)

```c
typedef struct pgl_fonts pgl_fonts;
```

The @font-face pass of one document in two halves (swap): run downloads, apply registers.

---

## Functions

<a id="pgl_css_free"></a>

### `pgl_css_free`

`function` | [include/page_load.h:25](../../include/page_load.h#L25)

```c
void pgl_css_free(pgl_css *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `pgl_css *` |  |  |

---

<a id="pgl_run"></a>

### `pgl_run`

`function` | [include/page_load.h:49](../../include/page_load.h#L49)

```c
void pgl_run(pgl_load *l);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pgl_load *` |  |  |

---

<a id="scan"></a>

### `scan`

`function` | [include/page_load.h:55](../../include/page_load.h#L55)

```c
* there is nothing to scan (css and fetch_ctx are then released too). */ pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url, tab_fetch_fn fetch, void *fetch_ctx,
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `too` | `css and fetch_ctx are then released` |  |  |

**Returns:** `* there is nothing to`

---

<a id="new"></a>

### `new`

`function` | [include/page_load.h:60](../../include/page_load.h#L60)

```c
* asks for nothing new (or on OOM). prev is untouched. */ pgl_fonts *pgl_fonts_more(const pgl_fonts *prev, const char *css, size_t len, const char *url, tab_fetch_fn fetch, void *fetch_ctx, void (*fre
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `OOM` | `or on` |  |  |

**Returns:** `* asks for nothing`

*Called by:* [`build`](src.shims.clone.js.md#build)

---

<a id="pgl_fonts_run"></a>

### `pgl_fonts_run`

`function` | [include/page_load.h:63](../../include/page_load.h#L63)

```c
void pgl_fonts_run(pgl_fonts *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `pgl_fonts *` |  |  |

---

<a id="pgl_fonts_apply"></a>

### `pgl_fonts_apply`

`function` | [include/page_load.h:64](../../include/page_load.h#L64)

```c
int pgl_fonts_apply(pgl_fonts *f);
```

any thread: network

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `pgl_fonts *` |  |  |

**Returns:** `int`

---

<a id="pgl_fonts_url"></a>

### `pgl_fonts_url`

`function` `const` | [include/page_load.h:65](../../include/page_load.h#L65)

```c
const char *pgl_fonts_url(const pgl_fonts *f);
```

window thread: never network; faces registered

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `pgl_fonts *` |  |  |

**Returns:** `char *`

---

<a id="pgl_fonts_free"></a>

### `pgl_fonts_free`

`function` | [include/page_load.h:66](../../include/page_load.h#L66)

```c
void pgl_fonts_free(pgl_fonts *f);
```

the document they belong to; NULL = none

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `pgl_fonts *` |  |  |

---
