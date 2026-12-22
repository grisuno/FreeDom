# `src/pv_media.c`

> Source: [src/pv_media.c:1](../../src/pv_media.c#L1) | language `c` | coverage 44.4% | [API index](../index.md)

## Contents

- **Functions:** [`present`](#present), [`srcset_slot_width`](#srcset_slot_width), [`dimensions`](#dimensions), [`find_body`](#find_body), [`find_root_els`](#find_root_els), [`root_style_dup`](#root_style_dup), [`attributes`](#attributes), [`string`](#string), [`acquire_page_sheet`](#acquire_page_sheet), [`forms_free`](#forms_free), [`attr_dup`](#attr_dup), [`forms_add`](#forms_add), [`form_for`](#form_for), [`collect_text`](#collect_text), [`classify_input`](#classify_input), [`control_lock`](#control_lock)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_media_c__acquire_page_sheet(["acquire_page_sheet"])
    n_src_pv_media_c__find_root_els(["find_root_els"])
    n_src_pv_media_c__root_style_dup(["root_style_dup"])
    n_src_pv_media_c__forms_add(["forms_add"])
    n_src_pv_media_c__attr_dup(["attr_dup"])
    n_src_pv_media_c__present(["present"])
    n_src_page_view_internal_h__srcset_best_url["page_view_internal.srcset_best_url"]
    n_src_pv_media_c__dimensions(["dimensions"])
    n_src_page_view_internal_h__srcset_first_url["page_view_internal.srcset_first_url"]
    n_src_pv_media_c__find_body(["find_body"])
    n_src_page_view_internal_h__node_next["page_view_internal.node_next"]
    n_src_page_view_internal_h__node_tag["page_view_internal.node_tag"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_pv_media_c__attributes(["attributes"])
    n_src_page_view_internal_h__root_els_match["page_view_internal.root_els_match"]
    n_src_pv_media_c__string(["string"])
    n_src_page_view_internal_h__collect_root_scope["page_view_internal.collect_root_scope"]
    n_include_page_view_h__PV_VIEWPORT_W["page_view.PV_VIEWPORT_W"]
    n_src_js_dom_c__ms["js_dom.ms"]
    n_src_page_view_internal_h__collect_page_css["page_view_internal.collect_page_css"]
    n_src_page_view_internal_h__dup_n["page_view_internal.dup_n"]
    n_src_pv_media_c__form_for(["form_for"])
    n_src_pv_media_c__collect_text(["collect_text"])
    n_src_pv_media_c__acquire_page_sheet --> n_src_pv_media_c__find_root_els
    n_src_pv_media_c__acquire_page_sheet --> n_src_pv_media_c__root_style_dup
    n_src_pv_media_c__forms_add --> n_src_pv_media_c__attr_dup
    n_src_pv_media_c__present -.-> n_src_page_view_internal_h__srcset_best_url
    n_src_pv_media_c__dimensions -.-> n_src_page_view_internal_h__srcset_first_url
    n_src_pv_media_c__find_body -.-> n_src_page_view_internal_h__node_next
    n_src_pv_media_c__find_body -.-> n_src_page_view_internal_h__node_tag
    n_src_pv_media_c__find_root_els -.-> n_src_page_view_internal_h__node_next
    n_src_pv_media_c__find_root_els -.-> n_src_page_view_internal_h__node_tag
    n_src_pv_media_c__root_style_dup -.-> n_src_wamr_glue_c__memcpy
    n_src_pv_media_c__attributes -.-> n_src_page_view_internal_h__root_els_match
    n_src_pv_media_c__string -.-> n_src_page_view_internal_h__collect_root_scope
    n_src_pv_media_c__string -.-> n_src_page_view_internal_h__node_next
    n_src_pv_media_c__string -.-> n_src_page_view_internal_h__node_tag
    n_src_pv_media_c__string -.-> n_src_wamr_glue_c__memcpy
    n_src_pv_media_c__acquire_page_sheet -.-> n_include_page_view_h__PV_VIEWPORT_W
    n_src_pv_media_c__acquire_page_sheet -.-> n_src_js_dom_c__ms
    n_src_pv_media_c__acquire_page_sheet -.-> n_src_page_view_internal_h__collect_page_css
    n_src_pv_media_c__acquire_page_sheet -.-> n_src_page_view_internal_h__collect_root_scope
    n_src_pv_media_c__attr_dup -.-> n_src_page_view_internal_h__dup_n
    n_src_pv_media_c__form_for -.-> n_src_page_view_internal_h__node_tag
    n_src_pv_media_c__collect_text -.-> n_src_page_view_internal_h__dup_n
    n_src_pv_media_c__collect_text -.-> n_src_page_view_internal_h__node_next
    n_src_pv_media_c__collect_text -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="present"></a>

### `present`

`function` | [src/pv_media.c:16](../../src/pv_media.c#L16)

```c
* when no width descriptors are present (density-only or bare URLs). */ void srcset_best_url(cons...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `URLs` | `density-only or bare` |  |  |

**Returns:** `* when no width descriptors are`

*Calls:* [`srcset_best_url`](src.page_view_internal.h.md#srcset_best_url)

*Called by:* [`gpu_exec_run`](src.gpu_exec.c.md#gpu_exec_run)

---

<a id="srcset_slot_width"></a>

### `srcset_slot_width`

`function` | [src/pv_media.c:111](../../src/pv_media.c#L111)

```c
int srcset_slot_width(const lxb_char_t *sizes, size_t slen, int viewport_w)
```

Parses a sizes attribute ("(max-width: 600px) 100vw, 50vw") and returns the effective slot width in px for the given viewport width.

Falls back to 100vw (full viewport) on parse failure — matching browser behavior.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sizes` | `lxb_char_t *` |  |  |
| `slen` | `size_t` |  |  |
| `viewport_w` | `int` |  |  |

**Returns:** `int`

---

<a id="dimensions"></a>

### `dimensions`

`function` | [src/pv_media.c:157](../../src/pv_media.c#L157)

```c
* viewport dimensions (data: inline detection, <picture> <source> scanning). */ void srcset_first...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `detection` | `data: inline` |  |  |
| `scanning` | `<picture> <source>` |  |  |

**Returns:** `* viewport`

*Calls:* [`srcset_first_url`](src.page_view_internal.h.md#srcset_first_url)

*Called by:* [`BX_TAG_NAME_MAX`](include.box_style.h.md#bx_tag_name_max)

---

<a id="find_body"></a>

### `find_body`

`function` | [src/pv_media.c:189](../../src/pv_media.c#L189)

```c
lxb_dom_node_t *find_body(lxb_dom_node_t *root)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` | `lxb_dom_node_t *` |  |  |

**Returns:** `lxb_dom_node_t *`

*Calls:* [`node_next`](src.page_view_internal.h.md#node_next), [`node_tag`](src.page_view_internal.h.md#node_tag)

---

<a id="find_root_els"></a>

### `find_root_els`

`function` | [src/pv_media.c:196](../../src/pv_media.c#L196)

```c
pv_root_els find_root_els(lxb_dom_node_t *root)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` | `lxb_dom_node_t *` |  |  |

**Returns:** `pv_root_els`

*Calls:* [`node_next`](src.page_view_internal.h.md#node_next), [`node_tag`](src.page_view_internal.h.md#node_tag)

*Called by:* [`pv_css_drops`](src.page_view.c.md#pv_css_drops), [`acquire_page_sheet`](#acquire_page_sheet)

---

<a id="root_style_dup"></a>

### `root_style_dup`

`function` | [src/pv_media.c:209](../../src/pv_media.c#L209)

```c
char *root_style_dup(const pv_root_els *roots)
```

css_media.root_style: <html>'s style attribute as a string.

Heap (caller frees), or NULL when there is none, which only costs the `rem` base it could have set.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `roots` | `pv_root_els *` |  |  |

**Returns:** `char *`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`acquire_page_sheet`](#acquire_page_sheet)

---

<a id="attributes"></a>

### `attributes`

`function` | [src/pv_media.c:225](../../src/pv_media.c#L225)

```c
* carries those attributes (spec/css.md, "Root matcher"). */ int root_els_match(void *ctx, const ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/css.` |  |  |
| `matcher` | `"Root "` |  |  |

**Returns:** `* carries those`

*Calls:* [`root_els_match`](src.page_view_internal.h.md#root_els_match)

*Called by:* [`size`](src.pv_style.c.md#size)

---

<a id="string"></a>

### `string`

`function` | [src/pv_media.c:236](../../src/pv_media.c#L236)

```c
* Returns a heap string (caller frees) or NULL when neither carries a class — * NULL simply mean...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `frees` | `caller` |  |  |

**Returns:** `* Returns a heap`

*Calls:* [`collect_root_scope`](src.page_view_internal.h.md#collect_root_scope), [`node_next`](src.page_view_internal.h.md#node_next), [`node_tag`](src.page_view_internal.h.md#node_tag), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="acquire_page_sheet"></a>

### `acquire_page_sheet`

`function` | [src/pv_media.c:272](../../src/pv_media.c#L272)

```c
shc_sheet *acquire_page_sheet(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, int prefers_dark, int viewport_w, shc_cache *cache)
```

The page's parsed sheet: collects the CSS text and every other parse input and asks the sheet cache for it (cache == NULL parses afresh).

The cache replays root_els_match against the live roots to decide a hit, so a class or attribute a script flips on <html>/<body> (a theme switch) re-parses on its own. NULL on OOM of the handle; the caller treats that as "no author CSS".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `refs` | `dr_table *` |  |  |
| `root` | `lxb_dom_node_t *` |  |  |
| `extern_css` | `char *` |  |  |
| `extern_len` | `size_t` |  |  |
| `prefers_dark` | `int` |  |  |
| `viewport_w` | `int` |  |  |
| `cache` | `shc_cache *` |  |  |

**Returns:** `shc_sheet *`

*Calls:* [`PV_VIEWPORT_W`](include.page_view.h.md#pv_viewport_w), [`ms`](src.js_dom.c.md#ms), [`collect_page_css`](src.page_view_internal.h.md#collect_page_css), [`collect_root_scope`](src.page_view_internal.h.md#collect_root_scope), [`find_root_els`](#find_root_els), [`root_style_dup`](#root_style_dup)

---

<a id="forms_free"></a>

### `forms_free`

`function` | [src/pv_media.c:311](../../src/pv_media.c#L311)

```c
void forms_free(form_table *ft)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ft` | `form_table *` |  |  |

---

<a id="attr_dup"></a>

### `attr_dup`

`function` | [src/pv_media.c:330](../../src/pv_media.c#L330)

```c
char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen)
```

Owned NUL-terminated copy of an attribute value, or NULL when the attribute is absent.

A present-but-empty attribute yields a "" string (distinguishable).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `name` | `char *` |  |  |
| `namelen` | `size_t` |  |  |

**Returns:** `char *`

*Calls:* [`dup_n`](src.page_view_internal.h.md#dup_n)

*Called by:* [`forms_add`](#forms_add)

---

<a id="forms_add"></a>

### `forms_add`

`function` | [src/pv_media.c:339](../../src/pv_media.c#L339)

```c
int forms_add(form_table *ft, const lxb_dom_node_t *node)
```

Records a <form> element.

Returns 0, or -1 on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ft` | `form_table *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Calls:* [`attr_dup`](#attr_dup)

---

<a id="form_for"></a>

### `form_for`

`function` | [src/pv_media.c:359](../../src/pv_media.c#L359)

```c
int form_for(const form_table *ft, const lxb_dom_node_t *n, const lxb_dom_node_t *base)
```

Index of the nearest enclosing recorded form, or -1 when the control has none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ft` | `form_table *` |  |  |
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Calls:* [`node_tag`](src.page_view_internal.h.md#node_tag)

---

<a id="collect_text"></a>

### `collect_text`

`function` | [src/pv_media.c:388](../../src/pv_media.c#L388)

```c
char *collect_text(const lxb_dom_node_t *el)
```

Concatenates the descendant text of el into an owned NUL-terminated string (the value of a <textarea> / the label of a <button> / a flattened table cell), skipping text under non-rendered descendants.

Never NULL on success.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_node_t *` |  |  |

**Returns:** `char *`

*Calls:* [`dup_n`](src.page_view_internal.h.md#dup_n), [`node_next`](src.page_view_internal.h.md#node_next), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="classify_input"></a>

### `classify_input`

`function` | [src/pv_media.c:412](../../src/pv_media.c#L412)

```c
pv_input_type classify_input(const char *type)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `type` | `char *` |  |  |

**Returns:** `pv_input_type`

---

<a id="control_lock"></a>

### `control_lock`

`function` | [src/pv_media.c:446](../../src/pv_media.c#L446)

```c
int control_lock(lxb_dom_element_t *el)
```

pv_run.ctl_lock: its own attributes, or a disabled fieldset around it (HTML 4.10.18.5; the controls of the fieldset's first legend stay enabled).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |

**Returns:** `int`

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/pv_media.c:6](../../src/pv_media.c#L6)

```c
#define _POSIX_C_SOURCE
```

---
