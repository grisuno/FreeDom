# `src/html_parse.c`

> Source: [src/html_parse.c:1](../../src/html_parse.c#L1) | language `c` | coverage 42.1% | [API index](../index.md)

## Contents

- **Structs:** [`hp_document`](#hp_document)
- **Functions:** [`hp_extract_script_list`](#hp_extract_script_list), [`lxb_dom_element_has_attribute`](#lxb_dom_element_has_attribute), [`hp_free_scripts`](#hp_free_scripts), [`hp_extract_stylesheets`](#hp_extract_stylesheets), [`hp_free_stylesheets`](#hp_free_stylesheets), [`hp_config_default`](#hp_config_default), [`hp_validate_input`](#hp_validate_input), [`hp_parse`](#hp_parse), [`hp_element_count`](#hp_element_count), [`hp_script_count`](#hp_script_count), [`hp_event_handler_count`](#hp_event_handler_count), [`hp_extract_text`](#hp_extract_text), [`hp_get_title`](#hp_get_title), [`hp_free`](#hp_free), [`hp_document_free`](#hp_document_free), [`hp_document_root`](#hp_document_root)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_html_parse_c__hp_extract_script_list(["hp_extract_script_list"])
    n_src_html_parse_c__hp_free_scripts(["hp_free_scripts"])
    n_src_html_parse_c__lxb_dom_element_has_attribute(["lxb_dom_element_has_attribute"])
    n_src_html_parse_c__hp_extract_stylesheets(["hp_extract_stylesheets"])
    n_src_html_parse_c__hp_free_stylesheets(["hp_free_stylesheets"])
    n_src_html_parse_c__hp_parse(["hp_parse"])
    n_src_html_parse_c__hp_config_default(["hp_config_default"])
    n_src_html_parse_c__hp_validate_input(["hp_validate_input"])
    n_src_html_parse_c__hp_extract_script_list --> n_src_html_parse_c__hp_free_scripts
    n_src_html_parse_c__hp_extract_script_list --> n_src_html_parse_c__lxb_dom_element_has_attribute
    n_src_html_parse_c__hp_extract_stylesheets --> n_src_html_parse_c__hp_free_stylesheets
    n_src_html_parse_c__hp_parse --> n_src_html_parse_c__hp_config_default
    n_src_html_parse_c__hp_parse --> n_src_html_parse_c__hp_validate_input
```

## Structs

<a id="hp_document"></a>

### `hp_document`

`struct` | [src/html_parse.c:21](../../src/html_parse.c#L21)

```c
struct hp_document
```

---

## Functions

<a id="hp_extract_script_list"></a>

### `hp_extract_script_list`

`function` | [src/html_parse.c:164](../../src/html_parse.c#L164)

```c
hp_script *hp_extract_script_list(const hp_document *doc, size_t *out_count)
```

Collects each executable <script> as its own entry, in document order: inline source for classic inline scripts, the raw src attribute for external ones.

Browsers run each <script> as a separate program, so the worker evaluates them one by one: an uncaught exception in one script must not abort the others (concatenating into a single eval would let the first failure kill them all). Bounded by HP_MAX_SCRIPTS (fail-closed anti-DoS). NULL with *out_count == 0 when there are none or on allocation failure; release with hp_free_scripts.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `out_count` | `size_t *` |  |  |

**Returns:** `hp_script *`

*Calls:* [`hp_free_scripts`](#hp_free_scripts), [`lxb_dom_element_has_attribute`](#lxb_dom_element_has_attribute)

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="lxb_dom_element_has_attribute"></a>

### `lxb_dom_element_has_attribute`

`function` | [src/html_parse.c:230](../../src/html_parse.c#L230)

```c
&& lxb_dom_element_has_attribute(sel, (const lxb_char_t *)"nomodule", 8);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `nomodule` | `(const lxb_char_t *)" "` |  |  |
| `8` |  |  |  |

**Returns:** `&&`

*Called by:* [`dom_get_attribute`](src.dom.c.md#dom_get_attribute), [`hp_extract_script_list`](#hp_extract_script_list), [`in_closed_details_subtree`](src.page_view.c.md#in_closed_details_subtree), [`in_hidden_subtree`](src.page_view.c.md#in_hidden_subtree)

---

<a id="hp_free_scripts"></a>

### `hp_free_scripts`

`function` | [src/html_parse.c:238](../../src/html_parse.c#L238)

```c
void hp_free_scripts(hp_script *scripts, size_t count)
```

Releases an array returned by hp_extract_script_list (each text/src and the array).

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `scripts` | `hp_script *` |  |  |
| `count` | `size_t` |  |  |

> **Inherited:** Documentation from [`hp_free_scripts`](#hp_free_scripts) (include/html_parse.h:114).

*Called by:* [`hp_extract_script_list`](#hp_extract_script_list)

---

<a id="hp_extract_stylesheets"></a>

### `hp_extract_stylesheets`

`function` | [src/html_parse.c:291](../../src/html_parse.c#L291)

```c
hp_stylesheet *hp_extract_stylesheets(const hp_document *doc, size_t *out_count)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `out_count` | `size_t *` |  |  |

**Returns:** `hp_stylesheet *`

*Calls:* [`hp_free_stylesheets`](#hp_free_stylesheets)

*Called by:* [`sheets`](src.tab_child_js.c.md#sheets)

---

<a id="hp_free_stylesheets"></a>

### `hp_free_stylesheets`

`function` | [src/html_parse.c:320](../../src/html_parse.c#L320)

```c
void hp_free_stylesheets(hp_stylesheet *sheets, size_t count)
```

Releases an array returned by hp_extract_stylesheets.

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheets` | `hp_stylesheet *` |  |  |
| `count` | `size_t` |  |  |

> **Inherited:** Documentation from [`hp_free_stylesheets`](#hp_free_stylesheets) (include/html_parse.h:137).

*Called by:* [`hp_extract_stylesheets`](#hp_extract_stylesheets)

---

<a id="hp_config_default"></a>

### `hp_config_default`

`function` | [src/html_parse.c:349](../../src/html_parse.c#L349)

```c
hp_config hp_config_default(void)
```

**Returns:** `hp_config`

*Called by:* [`hp_parse`](#hp_parse), [`child_load`](src.tab_child.c.md#child_load), [`run_js`](src.tab_child.c.md#run_js)

---

<a id="hp_validate_input"></a>

### `hp_validate_input`

`function` | [src/html_parse.c:358](../../src/html_parse.c#L358)

```c
hp_status hp_validate_input(const char *html, size_t len, const hp_config *cfg)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `html` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `cfg` | `hp_config *` |  |  |

**Returns:** `hp_status`

*Called by:* [`hp_parse`](#hp_parse)

---

<a id="hp_parse"></a>

### `hp_parse`

`function` | [src/html_parse.c:368](../../src/html_parse.c#L368)

```c
hp_status hp_parse(const char *html, size_t len, const hp_config *cfg, hp_document **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `html` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `cfg` | `hp_config *` |  |  |
| `out` | `hp_document **` |  |  |

**Returns:** `hp_status`

*Calls:* [`hp_config_default`](#hp_config_default), [`hp_validate_input`](#hp_validate_input)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_anchor.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_js_dom.c.md#llvmfuzzertestoneinput), [`main`](gui.freedom_view.c.md#main), [`child_load`](src.tab_child.c.md#child_load), [`run_js`](src.tab_child.c.md#run_js)

---

<a id="hp_element_count"></a>

### `hp_element_count`

`function` | [src/html_parse.c:404](../../src/html_parse.c#L404)

```c
size_t hp_element_count(const hp_document *doc)
```

Read-only queries over the (already sanitised) tree.

NULL doc => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`hp_element_count`](#hp_element_count) (include/html_parse.h:66).

---

<a id="hp_script_count"></a>

### `hp_script_count`

`function` | [src/html_parse.c:414](../../src/html_parse.c#L414)

```c
size_t hp_script_count(const hp_document *doc)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |

**Returns:** `size_t`

---

<a id="hp_event_handler_count"></a>

### `hp_event_handler_count`

`function` | [src/html_parse.c:424](../../src/html_parse.c#L424)

```c
size_t hp_event_handler_count(const hp_document *doc)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |

**Returns:** `size_t`

---

<a id="hp_extract_text"></a>

### `hp_extract_text`

`function` | [src/html_parse.c:440](../../src/html_parse.c#L440)

```c
char *hp_extract_text(const hp_document *doc, size_t *out_len)
```

Owned, NUL-terminated buffers; release with hp_free. *out_len (optional) excludes the trailing NUL.

Returns NULL on allocation failure or NULL doc.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`hp_extract_text`](#hp_extract_text) (include/html_parse.h:72).

---

<a id="hp_get_title"></a>

### `hp_get_title`

`function` | [src/html_parse.c:459](../../src/html_parse.c#L459)

```c
char *hp_get_title(const hp_document *doc, size_t *out_len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="hp_free"></a>

### `hp_free`

`function` | [src/html_parse.c:474](../../src/html_parse.c#L474)

```c
void hp_free(char *buf)
```

Release a buffer returned by hp_extract_text / hp_get_title.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `char *` |  |  |

> **Inherited:** Documentation from [`hp_free`](#hp_free) (include/html_parse.h:140).

---

<a id="hp_document_free"></a>

### `hp_document_free`

`function` | [src/html_parse.c:478](../../src/html_parse.c#L478)

```c
void hp_document_free(hp_document *doc)
```

Idempotent; safe on NULL and safe to call twice.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |

> **Inherited:** Documentation from [`hp_document_free`](#hp_document_free) (include/html_parse.h:143).

---

<a id="hp_document_root"></a>

### `hp_document_root`

`function` `const` | [src/html_parse.c:484](../../src/html_parse.c#L484)

```c
const void *hp_document_root(const hp_document *doc)
```

Internal seam for the dom layer: returns the document's root node as an opaque handle (so html_parse.h stays free of backend types), or NULL.

The returned pointer is owned by doc and valid only while doc is alive. The dom module is the only intended consumer; general code should use the queries.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |

**Returns:** `void *`

> **Inherited:** Documentation from [`hp_document_root`](#hp_document_root) (include/html_parse.h:149).

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/html_parse.c:9](../../src/html_parse.c#L9)

```c
#define _POSIX_C_SOURCE
```

---
