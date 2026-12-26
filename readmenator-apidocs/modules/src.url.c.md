# `src/url.c`

> Source: [src/url.c:1](../../src/url.c#L1) | language `c` | coverage 20.7% | [API index](../index.md)

## Contents

- **Structs:** [`se_row`](#se_row)
- **Functions:** [`url_has_scheme`](#url_has_scheme), [`url_is_https`](#url_is_https), [`url_validate_https`](#url_validate_https), [`url_authority_len`](#url_authority_len), [`url_remove_dot_segments`](#url_remove_dot_segments), [`url_resolve_https`](#url_resolve_https), [`assumed`](#assumed), [`url_search_endpoint`](#url_search_endpoint), [`url_search_engine_name`](#url_search_engine_name), [`url_search_engine_host`](#url_search_engine_host), [`url_omnibox`](#url_omnibox), [`url_search_url`](#url_search_url), [`url_omnibox_engine`](#url_omnibox_engine), [`url_search_rewrite`](#url_search_rewrite), [`url_extract_userinfo`](#url_extract_userinfo), [`url_is_file`](#url_is_file), [`url_file_path`](#url_file_path), [`url_resolve_file`](#url_resolve_file), [`url_split`](#url_split), [`url_history_target`](#url_history_target), [`url_is_extension`](#url_is_extension), [`url_split_location`](#url_split_location), [`url_resolve_extension`](#url_resolve_extension), [`url_resolve_page`](#url_resolve_page), [`url_serialize`](#url_serialize), [`url_document`](#url_document)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_url_c__url_validate_https(["url_validate_https"])
    n_src_url_c__url_is_https(["url_is_https"])
    n_src_url_c__url_resolve_https(["url_resolve_https"])
    n_src_url_c__url_authority_len(["url_authority_len"])
    n_src_url_c__url_has_scheme(["url_has_scheme"])
    n_src_url_c__url_remove_dot_segments(["url_remove_dot_segments"])
    n_src_url_c__url_omnibox(["url_omnibox"])
    n_src_url_c__url_omnibox_engine(["url_omnibox_engine"])
    n_src_url_c__url_search_rewrite(["url_search_rewrite"])
    n_src_url_c__url_split(["url_split"])
    n_src_url_c__url_extract_userinfo(["url_extract_userinfo"])
    n_src_url_c__url_file_path(["url_file_path"])
    n_src_url_c__url_is_file(["url_is_file"])
    n_src_url_c__url_resolve_file(["url_resolve_file"])
    n_src_url_c__url_history_target(["url_history_target"])
    n_src_url_c__url_is_extension(["url_is_extension"])
    n_src_url_c__url_resolve_extension(["url_resolve_extension"])
    n_src_url_c__url_split_location(["url_split_location"])
    n_src_url_c__url_validate_https --> n_src_url_c__url_is_https
    n_src_url_c__url_resolve_https --> n_src_url_c__url_authority_len
    n_src_url_c__url_resolve_https --> n_src_url_c__url_has_scheme
    n_src_url_c__url_resolve_https --> n_src_url_c__url_remove_dot_segments
    n_src_url_c__url_resolve_https --> n_src_url_c__url_validate_https
    n_src_url_c__url_omnibox --> n_src_url_c__url_omnibox_engine
    n_src_url_c__url_omnibox_engine --> n_src_url_c__url_validate_https
    n_src_url_c__url_search_rewrite --> n_src_url_c__url_split
    n_src_url_c__url_extract_userinfo --> n_src_url_c__url_is_https
    n_src_url_c__url_file_path --> n_src_url_c__url_is_file
    n_src_url_c__url_resolve_file --> n_src_url_c__url_has_scheme
    n_src_url_c__url_resolve_file --> n_src_url_c__url_is_file
    n_src_url_c__url_resolve_file --> n_src_url_c__url_remove_dot_segments
    n_src_url_c__url_split --> n_src_url_c__url_authority_len
    n_src_url_c__url_split --> n_src_url_c__url_is_https
    n_src_url_c__url_history_target --> n_src_url_c__url_is_extension
    n_src_url_c__url_history_target --> n_src_url_c__url_is_file
    n_src_url_c__url_history_target --> n_src_url_c__url_resolve_extension
    n_src_url_c__url_history_target --> n_src_url_c__url_resolve_https
    n_src_url_c__url_history_target --> n_src_url_c__url_split
    n_src_url_c__url_history_target --> n_src_url_c__url_validate_https
    n_src_url_c__url_split_location --> n_src_url_c__url_is_extension
    n_src_url_c__url_split_location --> n_src_url_c__url_split
    n_src_url_c__url_resolve_extension --> n_src_url_c__url_has_scheme
```

## Structs

<a id="se_row"></a>

### `se_row`

`struct` `const` | [src/url.c:303](../../src/url.c#L303)

```c
typedef struct se_row { const char *endpoint, *name, *host; } se_row;
```

---

## Functions

<a id="url_has_scheme"></a>

### `url_has_scheme`

`function` | [src/url.c:59](../../src/url.c#L59)

```c
int url_has_scheme(const char *s)
```

Nonzero iff s begins with "<scheme>:" per RFC 3986 (ALPHA *( ALPHA / DIGIT / "+" / "-" / "." ) ":").

NULL => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`url_has_scheme`](#url_has_scheme) (include/url.h:46).

*Called by:* [`url_resolve_extension`](#url_resolve_extension), [`url_resolve_file`](#url_resolve_file), [`url_resolve_https`](#url_resolve_https)

---

<a id="url_is_https"></a>

### `url_is_https`

`function` | [src/url.c:73](../../src/url.c#L73)

```c
int url_is_https(const char *s)
```

Nonzero iff s begins (case-insensitively) with "https://" and the host is neither empty nor a leading '/'.

NULL => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`url_is_https`](#url_is_https) (include/url.h:42).

*Called by:* [`url_extract_userinfo`](#url_extract_userinfo), [`url_split`](#url_split), [`url_validate_https`](#url_validate_https)

---

<a id="url_validate_https"></a>

### `url_validate_https`

`function` | [src/url.c:80](../../src/url.c#L80)

```c
url_status url_validate_https(const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |

**Returns:** `url_status`

*Calls:* [`url_is_https`](#url_is_https)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_url.c.md#llvmfuzzertestoneinput), [`fm_build`](src.form.c.md#fm_build), [`sf_validate_url`](src.secure_fetch.c.md#sf_validate_url), [`url_history_target`](#url_history_target), [`url_omnibox_engine`](#url_omnibox_engine), [`url_resolve_https`](#url_resolve_https), [`url_resolve_page`](#url_resolve_page)

---

<a id="url_authority_len"></a>

### `url_authority_len`

`function` | [src/url.c:91](../../src/url.c#L91)

```c
size_t url_authority_len(const char *url)
```

Length of "https://host[:port]" within a validated absolute https URL: the index of the first '/', '?' or '#' after the scheme (RFC 3986 3.2), or the whole length if there is none.

Assumes url passed url_validate_https.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`url_authority_len`](#url_authority_len) (include/url.h:51).

*Called by:* [`url_resolve_https`](#url_resolve_https), [`url_split`](#url_split)

---

<a id="url_remove_dot_segments"></a>

### `url_remove_dot_segments`

`function` | [src/url.c:109](../../src/url.c#L109)

```c
url_status url_remove_dot_segments(const char *path, char *out, size_t outsz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `url_status`

*Calls:* [`strncmp`](src.css_color.c.md#strncmp), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`url_resolve_extension`](#url_resolve_extension), [`url_resolve_file`](#url_resolve_file), [`url_resolve_https`](#url_resolve_https)

---

<a id="url_resolve_https"></a>

### `url_resolve_https`

`function` | [src/url.c:170](../../src/url.c#L170)

```c
url_status url_resolve_https(const char *base, const char *ref, char *out, size_t outsz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `base` | `char *` |  |  |
| `ref` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `url_status`

*Calls:* [`url_authority_len`](#url_authority_len), [`url_has_scheme`](#url_has_scheme), [`url_remove_dot_segments`](#url_remove_dot_segments), [`url_validate_https`](#url_validate_https)

*Called by:* [`frame_href_abs`](gui.bui_export.c.md#frame_href_abs), [`ln_resolve`](src.link_nav.c.md#ln_resolve), [`sf_resolve_redirect`](src.secure_fetch.c.md#sf_resolve_redirect), [`tab_url_resolve`](src.tab_child_js.c.md#tab_url_resolve), [`url_history_target`](#url_history_target), [`url_resolve_page`](#url_resolve_page)

---

<a id="assumed"></a>

### `assumed`

`function` | [src/url.c:254](../../src/url.c#L254)

```c
* assumed (the caller already routed whitespace to search). */ static int looks_like_host(const c...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `search` | `the caller already routed whitespace to` |  |  |

**Returns:** `*`

---

<a id="url_search_endpoint"></a>

### `url_search_endpoint`

`function` `const` | [src/url.c:316](../../src/url.c#L316)

```c
const char *url_search_endpoint(url_search_engine e)
```

The query prefix, display name and host to trust of e; out of range => the default.

Never NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `url_search_engine` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`url_search_endpoint`](#url_search_endpoint) (include/url.h:117).

---

<a id="url_search_engine_name"></a>

### `url_search_engine_name`

`function` `const` | [src/url.c:317](../../src/url.c#L317)

```c
const char *url_search_engine_name(url_search_engine e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `url_search_engine` |  |  |

**Returns:** `char *`

---

<a id="url_search_engine_host"></a>

### `url_search_engine_host`

`function` `const` | [src/url.c:318](../../src/url.c#L318)

```c
const char *url_search_engine_host(url_search_engine e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `url_search_engine` |  |  |

**Returns:** `char *`

---

<a id="url_omnibox"></a>

### `url_omnibox`

`function` | [src/url.c:326](../../src/url.c#L326)

```c
url_status url_omnibox(const char *input, url_omni_kind *kind, char *out, size_t outsz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `input` | `char *` |  |  |
| `kind` | `url_omni_kind *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `url_status`

*Calls:* [`url_omnibox_engine`](#url_omnibox_engine)

---

<a id="url_search_url"></a>

### `url_search_url`

`function` | [src/url.c:330](../../src/url.c#L330)

```c
url_status url_search_url(const char *text, url_search_engine e, char *out, size_t outsz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `e` | `url_search_engine` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `url_status`

---

<a id="url_omnibox_engine"></a>

### `url_omnibox_engine`

`function` | [src/url.c:335](../../src/url.c#L335)

```c
url_status url_omnibox_engine(const char *input, url_search_engine e, url_omni_kind *kind, char *out, size_t outsz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `input` | `char *` |  |  |
| `e` | `url_search_engine` |  |  |
| `kind` | `url_omni_kind *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `url_status`

*Calls:* [`url_validate_https`](#url_validate_https), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`go_omnibox`](gui.browser_ui.c.md#go_omnibox), [`url_omnibox`](#url_omnibox)

---

<a id="url_search_rewrite"></a>

### `url_search_rewrite`

`function` | [src/url.c:438](../../src/url.c#L438)

```c
url_status url_search_rewrite(const char *url, char *out, size_t outsz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `url_status`

*Calls:* [`url_split`](#url_split), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`arrives`](gui.bui_tabs.c.md#arrives), [`HL_JS_NAV_MAX`](src.freedom.c.md#hl_js_nav_max)

---

<a id="url_extract_userinfo"></a>

### `url_extract_userinfo`

`function` | [src/url.c:458](../../src/url.c#L458)

```c
url_status url_extract_userinfo(const char *url, char *out, size_t outsz, char **username_out, char **password_out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |
| `username_out` | `char **` |  |  |
| `password_out` | `char **` |  |  |

**Returns:** `url_status`

*Calls:* [`url_is_https`](#url_is_https), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="url_is_file"></a>

### `url_is_file`

`function` | [src/url.c:552](../../src/url.c#L552)

```c
int url_is_file(const char *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_url.c.md#llvmfuzzertestoneinput), [`go_omnibox`](gui.browser_ui.c.md#go_omnibox), [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`load_images`](gui.bui_fetch.c.md#load_images), [`render_current`](gui.bui_fetch.c.md#render_current), [`build_file_origin`](gui.bui_load.c.md#build_file_origin), [`gui_image_fetch_bg`](gui.bui_load.c.md#gui_image_fetch_bg), [`arrives`](gui.bui_tabs.c.md#arrives), [`tab_url_resolve`](src.tab_child_js.c.md#tab_url_resolve), [`url_file_path`](#url_file_path), [`url_history_target`](#url_history_target), [`url_resolve_file`](#url_resolve_file)

---

<a id="url_file_path"></a>

### `url_file_path`

`function` `const` | [src/url.c:558](../../src/url.c#L558)

```c
const char *url_file_path(const char *s)
```

Returns the absolute filesystem path inside a "file:///path" URL (i.e. the "/path" part), or NULL when s is not a valid file:// URL.

The pointer aliases s (not owned).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`url_file_path`](#url_file_path) (include/url.h:143).

*Calls:* [`url_is_file`](#url_is_file)

---

<a id="url_resolve_file"></a>

### `url_resolve_file`

`function` | [src/url.c:562](../../src/url.c#L562)

```c
url_status url_resolve_file(const char *base, const char *ref, char *out, size_t outsz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `base` | `char *` |  |  |
| `ref` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `url_status`

*Calls:* [`strncmp`](src.css_color.c.md#strncmp), [`url_has_scheme`](#url_has_scheme), [`url_is_file`](#url_is_file), [`url_remove_dot_segments`](#url_remove_dot_segments)

*Called by:* [`tab_url_resolve`](src.tab_child_js.c.md#tab_url_resolve)

---

<a id="url_split"></a>

### `url_split`

`function` | [src/url.c:611](../../src/url.c#L611)

```c
url_status url_split(const char *url, url_parts *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `out` | `url_parts *` |  |  |

**Returns:** `url_status`

*Calls:* [`url_authority_len`](#url_authority_len), [`url_is_https`](#url_is_https)

*Called by:* [`url_history_target`](#url_history_target), [`url_search_rewrite`](#url_search_rewrite), [`url_split_location`](#url_split_location)

---

<a id="url_history_target"></a>

### `url_history_target`

`function` | [src/url.c:681](../../src/url.c#L681)

```c
url_status url_history_target(const char *base, const char *ref, char *out, size_t outsz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `base` | `char *` |  |  |
| `ref` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `url_status`

*Calls:* [`strncmp`](src.css_color.c.md#strncmp), [`url_is_extension`](#url_is_extension), [`url_is_file`](#url_is_file), [`url_resolve_extension`](#url_resolve_extension), [`url_resolve_https`](#url_resolve_https), [`url_split`](#url_split), [`url_validate_https`](#url_validate_https)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_url.c.md#llvmfuzzertestoneinput), [`jl_m_hist_target`](src.js_location.c.md#jl_m_hist_target)

---

<a id="url_is_extension"></a>

### `url_is_extension`

`function` | [src/url.c:719](../../src/url.c#L719)

```c
int url_is_extension(const char *s)
```

moz-extension://<id>/path (spec/ext_background.md): an extension page's own package.

1 when s is such a URL with a non-empty authority.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`url_is_extension`](#url_is_extension) (include/url.h:206).

*Calls:* [`strncmp`](src.css_color.c.md#strncmp)

*Called by:* [`url_history_target`](#url_history_target), [`url_resolve_extension`](#url_resolve_extension), [`url_resolve_page`](#url_resolve_page), [`url_split_location`](#url_split_location)

---

<a id="url_split_location"></a>

### `url_split_location`

`function` | [src/url.c:736](../../src/url.c#L736)

```c
url_status url_split_location(const char *url, url_parts *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `out` | `url_parts *` |  |  |

**Returns:** `url_status`

*Calls:* [`strncmp`](src.css_color.c.md#strncmp), [`url_is_extension`](#url_is_extension), [`url_split`](#url_split)

*Called by:* [`jl_m_hist_target`](src.js_location.c.md#jl_m_hist_target), [`child_load`](src.tab_child.c.md#child_load)

---

<a id="url_resolve_extension"></a>

### `url_resolve_extension`

`function` | [src/url.c:767](../../src/url.c#L767)

```c
url_status url_resolve_extension(const char *base, const char *ref, char *out, size_t outsz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `base` | `char *` |  |  |
| `ref` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `url_status`

*Calls:* [`strncmp`](src.css_color.c.md#strncmp), [`url_has_scheme`](#url_has_scheme), [`url_is_extension`](#url_is_extension), [`url_remove_dot_segments`](#url_remove_dot_segments), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`tab_url_resolve`](src.tab_child_js.c.md#tab_url_resolve), [`url_history_target`](#url_history_target), [`url_resolve_page`](#url_resolve_page), [`wxs_page_read`](src.webext_store.c.md#wxs_page_read)

---

<a id="url_resolve_page"></a>

### `url_resolve_page`

`function` | [src/url.c:808](../../src/url.c#L808)

```c
url_status url_resolve_page(const char *base, const char *ref, char *out, size_t outsz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `base` | `char *` |  |  |
| `ref` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `url_status`

*Calls:* [`url_is_extension`](#url_is_extension), [`url_resolve_extension`](#url_resolve_extension), [`url_resolve_https`](#url_resolve_https), [`url_validate_https`](#url_validate_https)

*Called by:* [`rd_build`](src.render_doc.c.md#rd_build)

---

<a id="url_serialize"></a>

### `url_serialize`

`function` | [src/url.c:815](../../src/url.c#L815)

```c
url_status url_serialize(const char *url, char *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `url_status`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`browser_redirect_entry`](src.browser.c.md#browser_redirect_entry), [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="url_document"></a>

### `url_document`

`function` | [src/url.c:832](../../src/url.c#L832)

```c
int url_document(const char *requested, const char *final_url, char *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `requested` | `char *` |  |  |
| `final_url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`sf_document_url`](src.secure_fetch.c.md#sf_document_url)

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/url.c:9](../../src/url.c#L9)

```c
#define _POSIX_C_SOURCE
```

---
