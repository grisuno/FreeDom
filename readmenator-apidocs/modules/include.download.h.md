# `include/download.h`

> Source: [include/download.h:1](../../include/download.h#L1) | language `h` | coverage 46.7% | [API index](../index.md)

## Contents

- **Enums:** [`dl_status`](#dl_status)
- **Functions:** [`dl_should_download`](#dl_should_download), [`dl_is_text`](#dl_is_text), [`dl_is_text_path`](#dl_is_text_path), [`dl_text_page`](#dl_text_page), [`dl_image_page`](#dl_image_page), [`dl_is_image_page`](#dl_is_image_page), [`dl_original`](#dl_original), [`literal`](#literal), [`DL_ERR_OVERFLOW`](#dl_err_overflow), [`basename`](#basename)
- **Macros:** [`DL_NAME_MAX`](#dl_name_max), [`DL_FALLBACK_NAME`](#dl_fallback_name), [`DL_MAX_BYTES`](#dl_max_bytes)

## Enums

<a id="dl_status"></a>

### `dl_status`

`enum` | [include/download.h:33](../../include/download.h#L33)

```c
typedef enum dl_status
```

---

## Functions

<a id="dl_should_download"></a>

### `dl_should_download`

`function` | [include/download.h:43](../../include/download.h#L43)

```c
int dl_should_download(const char *content_type, const char *content_disposition);
```

1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.

NULL/empty content_type renders (preserves behavior for servers that omit it); an unknown/binary type downloads. See spec.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `content_type` | `char *` |  |  |
| `content_disposition` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_download.c.md#llvmfuzzertestoneinput)

---

<a id="dl_is_text"></a>

### `dl_is_text`

`function` | [include/download.h:47](../../include/download.h#L47)

```c
int dl_is_text(const char *content_type);
```

1 when a document of this type is text to be read, not markup to be parsed: text/plain, JSON, XML, scripts, style sheets, any other text subtype.

NULL/empty and HTML/XHTML are not.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `content_type` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`HL_JS_NAV_MAX`](src.freedom.c.md#hl_js_nav_max)

---

<a id="dl_is_text_path"></a>

### `dl_is_text_path`

`function` | [include/download.h:50](../../include/download.h#L50)

```c
int dl_is_text_path(const char *path);
```

dl_is_text for a local file, by its extension (.txt, .json, .c, ...).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_download.c.md#llvmfuzzertestoneinput)

---

<a id="dl_text_page"></a>

### `dl_text_page`

`function` | [include/download.h:54](../../include/download.h#L54)

```c
char *dl_text_page(const char *body, size_t len, const char *title, size_t *out_len);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_download.c.md#llvmfuzzertestoneinput)

---

<a id="dl_image_page"></a>

### `dl_image_page`

`function` | [include/download.h:59](../../include/download.h#L59)

```c
char *dl_image_page(const char *body, size_t len, const char *content_type, const char *path, size_t *out_len);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_download.c.md#llvmfuzzertestoneinput)

---

<a id="dl_is_image_page"></a>

### `dl_is_image_page`

`function` | [include/download.h:64](../../include/download.h#L64)

```c
int dl_is_image_page(const char *html, size_t len);
```

1 when html is exactly what dl_image_page makes: a page whose whole content is one image already inside it.

That page shows its image whatever the images setting (the user asked for that very image), and whoever writes the same page by hand gains nothing but showing it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `html` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_download.c.md#llvmfuzzertestoneinput)

---

<a id="dl_original"></a>

### `dl_original`

`function` | [include/download.h:68](../../include/download.h#L68)

```c
char *dl_original(const char *html, size_t len, char *type, size_t type_cap, size_t *out_len);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_download.c.md#llvmfuzzertestoneinput)

---

<a id="literal"></a>

### `literal`

`function` `static` | [include/download.h:72](../../include/download.h#L72)

```c
* a static string literal (never freed). */ const char *dl_ext_for_type(const char *content_type);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `freed` | `never` |  |  |

**Returns:** `* a string`

---

<a id="dl_err_overflow"></a>

### `DL_ERR_OVERFLOW`

`function` | [include/download.h:81](../../include/download.h#L81)

```c
* DL_ERR_OVERFLOW (out left empty). url/content_disposition NULL => absent. */ dl_status dl_pick_name(const char *url, const char *content_disposition, const char *content_type, char *out, size_t outs
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `empty` | `left` |  |  |

**Returns:** `*`

---

<a id="basename"></a>

### `basename`

`function` | [include/download.h:86](../../include/download.h#L86)

```c
* sanitized basename (a name still containing '/' is rejected => DL_ERR_OVERFLOW, * so the path can never escape dir). Trailing '/' on dir respected. Fails closed * on overflow. dir/name/out NULL or o
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `DL_ERR_OVERFLOW` | `a name still containing '/' is rejected =>` |  |  |
| `dir` | `* so the path can never escape` |  |  |

**Returns:** `* sanitized`

---

## Macros

<a id="dl_name_max"></a>

### `DL_NAME_MAX`

`macro` | [include/download.h:29](../../include/download.h#L29)

```c
#define DL_NAME_MAX
```

---

<a id="dl_fallback_name"></a>

### `DL_FALLBACK_NAME`

`macro` | [include/download.h:30](../../include/download.h#L30)

```c
#define DL_FALLBACK_NAME
```

---

<a id="dl_max_bytes"></a>

### `DL_MAX_BYTES`

`macro` | [include/download.h:31](../../include/download.h#L31)

```c
#define DL_MAX_BYTES
```

---
