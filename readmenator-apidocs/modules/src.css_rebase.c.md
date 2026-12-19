# `src/css_rebase.c`

> Source: [src/css_rebase.c:1](../../src/css_rebase.c#L1) | language `c` | coverage 27.8% | [API index](../index.md)

## Contents

- **Functions:** [`css_media_height`](#css_media_height), [`css_sheet_viewport_h`](#css_sheet_viewport_h), [`len_rebase`](#len_rebase), [`strip_comments`](#strip_comments), [`var`](#var), [`css_parse`](#css_parse), [`css_parse_media`](#css_parse_media), [`css_parse_scoped`](#css_parse_scoped), [`css_parse_logged`](#css_parse_logged), [`css_free`](#css_free), [`css_inherit_from`](#css_inherit_from), [`INH_LEN`](#inh_len), [`page_view`](#page_view), [`css_ua_heading_em`](#css_ua_heading_em), [`css_computed_font_size_for_tag`](#css_computed_font_size_for_tag), [`computed_font_size`](#computed_font_size)
- **Macros:** [`INH_LEN`](#inh_len)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_rebase_c__css_parse(["css_parse"])
    n_src_css_rebase_c__css_parse_media(["css_parse_media"])
    n_src_css_rebase_c__css_parse_scoped(["css_parse_scoped"])
    n_src_css_rebase_c__css_parse_logged(["css_parse_logged"])
    n_src_css_rebase_c__css_free(["css_free"])
    n_src_css_rebase_c__css_media_height(["css_media_height"])
    n_src_css_rebase_c__len_rebase(["len_rebase"])
    n_src_css_rebase_c__strip_comments(["strip_comments"])
    n_src_css_rebase_c__css_inherit_from(["css_inherit_from"])
    n_src_css_rebase_c__INH_LEN(["INH_LEN"])
    n_src_css_rebase_c__INH_LEN_477(["INH_LEN"])
    n_src_css_rebase_c__css_computed_font_size_for_tag(["css_computed_font_size_for_tag"])
    n_src_css_rebase_c__css_ua_heading_em(["css_ua_heading_em"])
    n_src_css_rebase_c__computed_font_size(["computed_font_size"])
    n_include_css_select_h__csel_lower_ch["css_select.csel_lower_ch"]
    n_src_css_internal_h__parse_num["css_internal.parse_num"]
    n_src_css_internal_h__collect_custom_props_scoped["css_internal.collect_custom_props_scoped"]
    n_src_css_internal_h__parse_block["css_internal.parse_block"]
    n_src_css_nest_c__cn_flatten["css_nest.cn_flatten"]
    n_src_css_rebase_c__css_parse --> n_src_css_rebase_c__css_parse_media
    n_src_css_rebase_c__css_parse_media --> n_src_css_rebase_c__css_parse_scoped
    n_src_css_rebase_c__css_parse_scoped --> n_src_css_rebase_c__css_parse_logged
    n_src_css_rebase_c__css_parse_logged --> n_src_css_rebase_c__css_free
    n_src_css_rebase_c__css_parse_logged --> n_src_css_rebase_c__css_media_height
    n_src_css_rebase_c__css_parse_logged --> n_src_css_rebase_c__len_rebase
    n_src_css_rebase_c__css_parse_logged --> n_src_css_rebase_c__strip_comments
    n_src_css_rebase_c__css_inherit_from --> n_src_css_rebase_c__INH_LEN
    n_src_css_rebase_c__INH_LEN_477 --> n_src_css_rebase_c__INH_LEN
    n_src_css_rebase_c__css_computed_font_size_for_tag --> n_src_css_rebase_c__css_ua_heading_em
    n_src_css_rebase_c__computed_font_size --> n_src_css_rebase_c__css_computed_font_size_for_tag
    n_src_css_rebase_c__len_rebase -.-> n_include_css_select_h__csel_lower_ch
    n_src_css_rebase_c__len_rebase -.-> n_src_css_internal_h__parse_num
    n_src_css_rebase_c__css_parse_logged -.-> n_src_css_internal_h__collect_custom_props_scoped
    n_src_css_rebase_c__css_parse_logged -.-> n_src_css_internal_h__parse_block
    n_src_css_rebase_c__css_parse_logged -.-> n_src_css_nest_c__cn_flatten
```

## Functions

<a id="css_media_height"></a>

### `css_media_height`

`function` | [src/css_rebase.c:30](../../src/css_rebase.c#L30)

```c
int css_media_height(const css_media *m)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `css_media *` |  |  |

**Returns:** `int`

*Called by:* [`css_parse_logged`](#css_parse_logged)

---

<a id="css_sheet_viewport_h"></a>

### `css_sheet_viewport_h`

`function` | [src/css_rebase.c:34](../../src/css_rebase.c#L34)

```c
double css_sheet_viewport_h(const css_sheet *sheet)
```

Viewport height (px) the sheet was parsed for: the initial containing block's.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`css_sheet_viewport_h`](#css_sheet_viewport_h) (include/css.h:1126).

---

<a id="len_rebase"></a>

### `len_rebase`

`function` | [src/css_rebase.c:113](../../src/css_rebase.c#L113)

```c
char *len_rebase(const char *s, size_t n, const len_rebase_ctx *c, size_t *outlen)
```

Rewrites every `<number><unit>` length whose unit c scales (rem, and the viewport width family) in s[0,n) into `<number x scale>px`.

Pure: text in, freshly malloc'd NUL-terminated text out (*outlen excludes the NUL). Returns NULL on OOM or an unrepresentable size; the caller then keeps the original text, so a failure costs correctness on those units and nothing else.

Only DECLARATION VALUES are touched -- the scan tracks brace depth and rewrites
solely between a ':' inside a block and the next ';'/'{'/'}'. That single rule is
what keeps three classes of text safe at once:
  - at-rule preludes (`@media (min-width: 48rem)`), which sit at depth 0 and where
    rem means the INITIAL 16px, never the author's root (spec/css_mq.md);
  - selectors, including a class that merely spells a unit (`.mt-1rem`, `.w-100vw`);
  - quoted strings and url(...), skipped explicitly since `content: "5rem"` is
    text and a data: URI is opaque.
An inline style is a bare declaration list, so c->in_block starts it at depth 1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `c` | `len_rebase_ctx *` |  |  |
| `outlen` | `size_t *` |  |  |

**Returns:** `char *`

*Calls:* [`csel_lower_ch`](include.css_select.h.md#csel_lower_ch), [`parse_num`](src.css_internal.h.md#parse_num)

*Called by:* [`css_parse_logged`](#css_parse_logged)

---

<a id="strip_comments"></a>

### `strip_comments`

`function` | [src/css_rebase.c:245](../../src/css_rebase.c#L245)

```c
char *strip_comments(const char *text, size_t len, size_t *outlen)
```

Removes C-style block comments (never inside a string) and a leading BOM into a fresh NUL-terminated buffer; each comment becomes one space.

NULL on OOM. Caller frees.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `outlen` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`strip_comments`](#strip_comments) (src/css_internal.h:474).

*Called by:* [`css_parse_logged`](#css_parse_logged)

---

<a id="var"></a>

### `var`

`function` | [src/css_rebase.c:255](../../src/css_rebase.c#L255)

```c
* collected and forty var() declarations -- font sizes, widths, radii, the * whole theme -- ...
```

**Returns:** `* collected and forty`

---

<a id="css_parse"></a>

### `css_parse`

`function` | [src/css_rebase.c:286](../../src/css_rebase.c#L286)

```c
css_status css_parse(const char *text, size_t len, css_sheet **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `css_sheet **` |  |  |

**Returns:** `css_status`

*Calls:* [`css_parse_media`](#css_parse_media)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css.c.md#llvmfuzzertestoneinput)

---

<a id="css_parse_media"></a>

### `css_parse_media`

`function` | [src/css_rebase.c:290](../../src/css_rebase.c#L290)

```c
css_status css_parse_media(const char *text, size_t len, const css_media *media, css_sheet **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `media` | `css_media *` |  |  |
| `out` | `css_sheet **` |  |  |

**Returns:** `css_status`

*Calls:* [`css_parse_scoped`](#css_parse_scoped)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css.c.md#llvmfuzzertestoneinput), [`css_parse`](#css_parse)

---

<a id="css_parse_scoped"></a>

### `css_parse_scoped`

`function` | [src/css_rebase.c:295](../../src/css_rebase.c#L295)

```c
css_status css_parse_scoped(const char *text, size_t len, const css_media *media, const char *root_scope, css_sheet **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `media` | `css_media *` |  |  |
| `root_scope` | `char *` |  |  |
| `out` | `css_sheet **` |  |  |

**Returns:** `css_status`

*Calls:* [`css_parse_logged`](#css_parse_logged)

*Called by:* [`css_parse_media`](#css_parse_media), [`shc_acquire`](src.sheet_cache.c.md#shc_acquire)

---

<a id="css_parse_logged"></a>

### `css_parse_logged`

`function` | [src/css_rebase.c:300](../../src/css_rebase.c#L300)

```c
css_status css_parse_logged(const char *text, size_t len, const css_media *media, const char *root_scope, css_sheet **out, css_drop_log *log)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `media` | `css_media *` |  |  |
| `root_scope` | `char *` |  |  |
| `out` | `css_sheet **` |  |  |
| `log` | `css_drop_log *` |  |  |

**Returns:** `css_status`

*Calls:* [`collect_custom_props_scoped`](src.css_internal.h.md#collect_custom_props_scoped), [`parse_block`](src.css_internal.h.md#parse_block), [`cn_flatten`](src.css_nest.c.md#cn_flatten), [`css_free`](#css_free), [`css_media_height`](#css_media_height), [`len_rebase`](#len_rebase), [`strip_comments`](#strip_comments)

*Called by:* [`css_parse_scoped`](#css_parse_scoped), [`pv_css_drops`](src.page_view.c.md#pv_css_drops)

---

<a id="css_free"></a>

### `css_free`

`function` | [src/css_rebase.c:407](../../src/css_rebase.c#L407)

```c
void css_free(css_sheet *s)
```

Idempotent; NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `css_sheet *` |  |  |

> **Inherited:** Documentation from [`css_free`](#css_free) (include/css.h:1210).

*Called by:* [`css_parse_logged`](#css_parse_logged)

---

<a id="css_inherit_from"></a>

### `css_inherit_from`

`function` | [src/css_rebase.c:468](../../src/css_rebase.c#L468)

```c
void css_inherit_from(css_style *st, const css_style *parent)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `css_style *` |  |  |
| `parent` | `css_style *` |  |  |

*Calls:* [`INH_LEN`](#inh_len)

*Called by:* [`cached_element_style_ref`](src.pv_style.c.md#cached_element_style_ref), [`cached_pseudo_style`](src.pv_style.c.md#cached_pseudo_style)

---

<a id="inh_len"></a>

### `INH_LEN`

`function` | [src/css_rebase.c:477](../../src/css_rebase.c#L477)

```c
INH_LEN(CSS_INH_WIDTH, width, CSS_PCT_WIDTH) INH_LEN(CSS_INH_HEIGHT, height, CSS_PCT_HEIGHT) ...
```

*Calls:* [`INH_LEN`](#inh_len)

---

<a id="page_view"></a>

### `page_view`

`function` | [src/css_rebase.c:504](../../src/css_rebase.c#L504)

```c
* the generated text reaches page_view (which materialises it as a synthetic * run);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `run` | `which materialises it as a synthetic *` |  |  |

**Returns:** `* the generated text reaches`

---

<a id="css_ua_heading_em"></a>

### `css_ua_heading_em`

`function` | [src/css_rebase.c:1006](../../src/css_rebase.c#L1006)

```c
double css_ua_heading_em(int level)
```

The user-agent sheet's font-size of <h1>..<h6> as a multiple of the parent's (HTML Rendering 15.3.6: 2em, 1.5em, 1.17em, 1em, .83em, .67em).

1.0 for any other level. The ONE table: the painter's theme reads it too.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `level` | `int` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`css_ua_heading_em`](#css_ua_heading_em) (include/css.h:1342).

*Called by:* [`css_computed_font_size_for_tag`](#css_computed_font_size_for_tag)

---

<a id="css_computed_font_size_for_tag"></a>

### `css_computed_font_size_for_tag`

`function` | [src/css_rebase.c:1011](../../src/css_rebase.c#L1011)

```c
double css_computed_font_size_for_tag(const css_style *o, double inherited_px, const char *tag)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` | `css_style *` |  |  |
| `inherited_px` | `double` |  |  |
| `tag` | `char *` |  |  |

**Returns:** `double`

*Calls:* [`css_ua_heading_em`](#css_ua_heading_em)

*Called by:* [`computed_font_size`](#computed_font_size), [`cached_element_style_ref`](src.pv_style.c.md#cached_element_style_ref)

---

<a id="computed_font_size"></a>

### `computed_font_size`

`function` | [src/css_rebase.c:1019](../../src/css_rebase.c#L1019)

```c
double computed_font_size(const css_style *o, const css_element *el)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` | `css_style *` |  |  |
| `el` | `css_element *` |  |  |

**Returns:** `double`

*Calls:* [`css_computed_font_size_for_tag`](#css_computed_font_size_for_tag)

---

## Macros

<a id="inh_len"></a>

### `INH_LEN`

`macro` | [src/css_rebase.c:472](../../src/css_rebase.c#L472)

```c
#define INH_LEN(bit, field, slot)
```

*Called by:* [`INH_LEN`](#inh_len), [`css_inherit_from`](#css_inherit_from)

---
