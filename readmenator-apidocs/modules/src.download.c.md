# `src/download.c`

> Source: [src/download.c:1](../../src/download.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`dl_is_text`](#dl_is_text), [`dl_is_text_path`](#dl_is_text_path), [`dl_text_page`](#dl_text_page), [`dl_image_page`](#dl_image_page), [`dl_is_image_page`](#dl_is_image_page), [`dl_original`](#dl_original), [`dl_should_download`](#dl_should_download), [`dl_ext_for_type`](#dl_ext_for_type), [`dl_pick_name`](#dl_pick_name), [`dl_build_path`](#dl_build_path), [`dl_check_size`](#dl_check_size)
- **Macros:** [`DL_ESC_MAX`](#dl_esc_max), [`DL_IMAGE_MAX_BYTES`](#dl_image_max_bytes)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_download_c__dl_original(["dl_original"])
    n_src_download_c__dl_is_image_page(["dl_is_image_page"])
    n_src_download_c__dl_should_download(["dl_should_download"])
    n_src_download_c__dl_is_text(["dl_is_text"])
    n_src_download_c__dl_pick_name(["dl_pick_name"])
    n_src_download_c__dl_ext_for_type(["dl_ext_for_type"])
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_download_c__dl_is_text_path(["dl_is_text_path"])
    n_src_shims_kit_js__lc["kit.lc"]
    n_src_download_c__DL_ESC_MAX(["DL_ESC_MAX"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_download_c__dl_text_page(["dl_text_page"])
    n_src_download_c__dl_image_page(["dl_image_page"])
    n_src_pdf_export_c__pe_safe_basename["pdf_export.pe_safe_basename"]
    n_src_download_c__dl_build_path(["dl_build_path"])
    n_src_download_c__dl_original --> n_src_download_c__dl_is_image_page
    n_src_download_c__dl_should_download --> n_src_download_c__dl_is_text
    n_src_download_c__dl_pick_name --> n_src_download_c__dl_ext_for_type
    n_src_download_c__dl_is_text -.-> n_src_css_color_c__strncmp
    n_src_download_c__dl_is_text_path -.-> n_src_shims_kit_js__lc
    n_src_download_c__DL_ESC_MAX -.-> n_src_wamr_glue_c__memcpy
    n_src_download_c__dl_text_page -.-> n_src_wamr_glue_c__memcpy
    n_src_download_c__dl_image_page -.-> n_src_css_color_c__strncmp
    n_src_download_c__dl_image_page -.-> n_src_wamr_glue_c__memcpy
    n_src_download_c__dl_original -.-> n_src_wamr_glue_c__memcpy
    n_src_download_c__dl_should_download -.-> n_src_css_color_c__strncmp
    n_src_download_c__dl_pick_name -.-> n_src_pdf_export_c__pe_safe_basename
    n_src_download_c__dl_pick_name -.-> n_src_wamr_glue_c__memcpy
    n_src_download_c__dl_build_path -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="dl_is_text"></a>

### `dl_is_text`

`function` | [src/download.c:54](../../src/download.c#L54)

```c
int dl_is_text(const char *content_type)
```

1 when a document of this type is text to be read, not markup to be parsed: text/plain, JSON, XML, scripts, style sheets, any other text subtype.

NULL/empty and HTML/XHTML are not.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `content_type` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dl_is_text`](#dl_is_text) (include/download.h:47).

*Calls:* [`strncmp`](src.css_color.c.md#strncmp)

*Called by:* [`dl_should_download`](#dl_should_download)

---

<a id="dl_is_text_path"></a>

### `dl_is_text_path`

`function` | [src/download.c:65](../../src/download.c#L65)

```c
int dl_is_text_path(const char *path)
```

dl_is_text for a local file, by its extension (.txt, .json, .c, ...).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dl_is_text_path`](#dl_is_text_path) (include/download.h:50).

*Calls:* [`lc`](src.shims.kit.js.md#lc)

---

<a id="dl_text_page"></a>

### `dl_text_page`

`function` | [src/download.c:97](../../src/download.c#L97)

```c
char *dl_text_page(const char *body, size_t len, const char *title, size_t *out_len)
```

The page that shows such a document: body escaped inside a <pre>, titled title (NULL = none), so nothing in it is ever markup or script.

NUL-terminated, caller frees; NULL when out of memory.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `body` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `title` | `char *` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`dl_text_page`](#dl_text_page) (include/download.h:54).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="dl_image_page"></a>

### `dl_image_page`

`function` | [src/download.c:124](../../src/download.c#L124)

```c
char *dl_image_page(const char *body, size_t len, const char *content_type, const char *path, size_t *out_len)
```

The page that shows one image: content_type (or, when it is NULL, the extension of path) names an image Freedom decodes, and its bytes go inside the page, so showing it asks the network nothing.

Caller frees; NULL when it is not such an image, is too large, or out of memory.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `body` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `content_type` | `char *` |  |  |
| `path` | `char *` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`dl_image_page`](#dl_image_page) (include/download.h:59).

*Calls:* [`strncmp`](src.css_color.c.md#strncmp), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="dl_is_image_page"></a>

### `dl_is_image_page`

`function` | [src/download.c:164](../../src/download.c#L164)

```c
int dl_is_image_page(const char *html, size_t len)
```

1 when html is exactly what dl_image_page makes: a page whose whole content is one image already inside it.

That page shows its image whatever the images setting (the user asked for that very image), and whoever writes the same page by hand gains nothing but showing it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `html` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dl_is_image_page`](#dl_is_image_page) (include/download.h:64).

*Called by:* [`dl_original`](#dl_original)

---

<a id="dl_original"></a>

### `dl_original`

`function` | [src/download.c:177](../../src/download.c#L177)

```c
char *dl_original(const char *html, size_t len, char *type, size_t type_cap, size_t *out_len)
```

The bytes a page made by dl_text_page or dl_image_page was made from, for saving, with their type in type.

NULL when html is not such a page (or out of memory). Caller frees.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `html` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `type` | `char *` |  |  |
| `type_cap` | `size_t` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`dl_original`](#dl_original) (include/download.h:68).

*Calls:* [`dl_is_image_page`](#dl_is_image_page), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="dl_should_download"></a>

### `dl_should_download`

`function` | [src/download.c:226](../../src/download.c#L226)

```c
int dl_should_download(const char *content_type, const char *content_disposition)
```

1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.

NULL/empty content_type renders (preserves behavior for servers that omit it); an unknown/binary type downloads. See spec.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `content_type` | `char *` |  |  |
| `content_disposition` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dl_should_download`](#dl_should_download) (include/download.h:43).

*Calls:* [`strncmp`](src.css_color.c.md#strncmp), [`dl_is_text`](#dl_is_text)

---

<a id="dl_ext_for_type"></a>

### `dl_ext_for_type`

`function` `const` | [src/download.c:237](../../src/download.c#L237)

```c
const char *dl_ext_for_type(const char *content_type)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `content_type` | `char *` |  |  |

**Returns:** `char *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_download.c.md#llvmfuzzertestoneinput), [`dl_pick_name`](#dl_pick_name)

---

<a id="dl_pick_name"></a>

### `dl_pick_name`

`function` | [src/download.c:332](../../src/download.c#L332)

```c
dl_status dl_pick_name(const char *url, const char *content_disposition, const char *content_type, char *out, size_t outsz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `content_disposition` | `char *` |  |  |
| `content_type` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `dl_status`

*Calls:* [`dl_ext_for_type`](#dl_ext_for_type), [`pe_safe_basename`](src.pdf_export.c.md#pe_safe_basename), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_download.c.md#llvmfuzzertestoneinput), [`save_download`](gui.bui_events.c.md#save_download)

---

<a id="dl_build_path"></a>

### `dl_build_path`

`function` | [src/download.c:374](../../src/download.c#L374)

```c
dl_status dl_build_path(const char *dir, const char *name, char *out, size_t outsz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dir` | `char *` |  |  |
| `name` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `dl_status`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_download.c.md#llvmfuzzertestoneinput), [`save_download`](gui.bui_events.c.md#save_download)

---

<a id="dl_check_size"></a>

### `dl_check_size`

`function` | [src/download.c:392](../../src/download.c#L392)

```c
dl_status dl_check_size(size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `len` | `size_t` |  |  |

**Returns:** `dl_status`

*Called by:* [`save_download`](gui.bui_events.c.md#save_download)

---

## Macros

<a id="dl_esc_max"></a>

### `DL_ESC_MAX`

`macro` | [src/download.c:81](../../src/download.c#L81)

```c
#define DL_ESC_MAX
```

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="dl_image_max_bytes"></a>

### `DL_IMAGE_MAX_BYTES`

`macro` | [src/download.c:122](../../src/download.c#L122)

```c
#define DL_IMAGE_MAX_BYTES
```

---
