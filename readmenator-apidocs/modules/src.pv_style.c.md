# `src/pv_style.c`

> Source: [src/pv_style.c:1](../../src/pv_style.c#L1) | language `c` | coverage 59.0% | [API index](../index.md)

## Contents

- **Enums:** [`ua_face`](#ua_face)
- **Functions:** [`pseudo_is_oof`](#pseudo_is_oof), [`pseudo_inline_box`](#pseudo_inline_box), [`pseudo_text_ext`](#pseudo_text_ext), [`pseudo_is_block`](#pseudo_is_block), [`pseudo_key`](#pseudo_key), [`pv_style_cache_init`](#pv_style_cache_init), [`pv_style_cache_free`](#pv_style_cache_free), [`pv_style_cache_reserve`](#pv_style_cache_reserve), [`pv_cached_style`](#pv_cached_style), [`pv_cached_font_px`](#pv_cached_font_px), [`pv_cached_line_scale`](#pv_cached_line_scale), [`pv_parent_element`](#pv_parent_element), [`pv_ua_control_def`](#pv_ua_control_def), [`pv_ua_flow_def`](#pv_ua_flow_def), [`pv_scheme_init`](#pv_scheme_init), [`instead`](#instead), [`cached_element_style_ref`](#cached_element_style_ref), [`cached_element_style`](#cached_element_style), [`inherited_text_color`](#inherited_text_color), [`pv_generates_items`](#pv_generates_items), [`is_inline_container_style`](#is_inline_container_style), [`parent_is_author_container`](#parent_is_author_container), [`clears_floats`](#clears_floats), [`gap_clear_of`](#gap_clear_of), [`box_reg_id_ex`](#box_reg_id_ex), [`cached_pseudo_style`](#cached_pseudo_style), [`subtree_is_oof`](#subtree_is_oof), [`size`](#size), [`frame_zero_size`](#frame_zero_size), [`css_replaced_h_fixed`](#css_replaced_h_fixed), [`builder`](#builder), [`ancestor`](#ancestor), [`nearest_ancestor_definite_height`](#nearest_ancestor_definite_height), [`parse_pct_attr`](#parse_pct_attr), [`css_to_fx_justify`](#css_to_fx_justify), [`pv_cached_vars`](#pv_cached_vars)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_style_c__pseudo_inline_box(["pseudo_inline_box"])
    n_src_pv_style_c__pseudo_is_oof(["pseudo_is_oof"])
    n_src_pv_style_c__cached_element_style_ref(["cached_element_style_ref"])
    n_src_pv_style_c__pv_generates_items(["pv_generates_items"])
    n_src_pv_style_c__pv_parent_element(["pv_parent_element"])
    n_src_pv_style_c__cached_element_style(["cached_element_style"])
    n_src_pv_style_c__inherited_text_color(["inherited_text_color"])
    n_src_pv_style_c__parent_is_author_container(["parent_is_author_container"])
    n_src_pv_style_c__gap_clear_of(["gap_clear_of"])
    n_src_pv_style_c__clears_floats(["clears_floats"])
    n_src_pv_style_c__box_reg_id_ex(["box_reg_id_ex"])
    n_src_pv_style_c__is_inline_container_style(["is_inline_container_style"])
    n_src_pv_style_c__cached_pseudo_style(["cached_pseudo_style"])
    n_src_pv_style_c__pv_cached_line_scale(["pv_cached_line_scale"])
    n_src_pv_style_c__subtree_is_oof(["subtree_is_oof"])
    n_src_pv_style_c__size(["size"])
    n_src_pv_style_c__frame_zero_size(["frame_zero_size"])
    n_src_pv_style_c__css_replaced_h_fixed(["css_replaced_h_fixed"])
    n_src_pv_style_c__builder(["builder"])
    n_src_pv_style_c__ancestor(["ancestor"])
    n_src_page_view_internal_h__css_inline_boxdeco["page_view_internal.css_inline_boxdeco"]
    n_src_pv_style_c__pseudo_text_ext(["pseudo_text_ext"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_pv_style_c__pseudo_inline_box --> n_src_pv_style_c__pseudo_is_oof
    n_src_pv_style_c__cached_element_style_ref --> n_src_pv_style_c__pseudo_is_oof
    n_src_pv_style_c__cached_element_style_ref --> n_src_pv_style_c__pv_generates_items
    n_src_pv_style_c__cached_element_style_ref --> n_src_pv_style_c__pv_parent_element
    n_src_pv_style_c__cached_element_style --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__inherited_text_color --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__inherited_text_color --> n_src_pv_style_c__pv_parent_element
    n_src_pv_style_c__parent_is_author_container --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__gap_clear_of --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__gap_clear_of --> n_src_pv_style_c__clears_floats
    n_src_pv_style_c__box_reg_id_ex --> n_src_pv_style_c__inherited_text_color
    n_src_pv_style_c__box_reg_id_ex --> n_src_pv_style_c__is_inline_container_style
    n_src_pv_style_c__box_reg_id_ex --> n_src_pv_style_c__parent_is_author_container
    n_src_pv_style_c__cached_pseudo_style --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__cached_pseudo_style --> n_src_pv_style_c__inherited_text_color
    n_src_pv_style_c__cached_pseudo_style --> n_src_pv_style_c__pv_cached_line_scale
    n_src_pv_style_c__subtree_is_oof --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__size --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__frame_zero_size --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__css_replaced_h_fixed --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__builder --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__ancestor --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__pseudo_inline_box -.-> n_src_page_view_internal_h__css_inline_boxdeco
    n_src_pv_style_c__pseudo_text_ext -.-> n_src_wamr_glue_c__memcpy
```

## Enums

<a id="ua_face"></a>

### `ua_face`

`enum` | [src/pv_style.c:568](../../src/pv_style.c#L568)

```c
typedef enum ua_face { UA_FACE_NONE = 0, UA_FACE_FIELD, UA_FACE_AREA, UA_FACE_BUTTON, UA_FACE_SELECT,
```

The box the UA sheet gives a form control.

---

## Functions

<a id="pseudo_is_oof"></a>

### `pseudo_is_oof`

`function` | [src/pv_style.c:13](../../src/pv_style.c#L13)

```c
int pseudo_is_oof(const css_style *ps)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ps` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`cached_element_style_ref`](#cached_element_style_ref), [`pseudo_inline_box`](#pseudo_inline_box)

---

<a id="pseudo_inline_box"></a>

### `pseudo_inline_box`

`function` | [src/pv_style.c:22](../../src/pv_style.c#L22)

```c
int pseudo_inline_box(const css_style *ps)
```

A plain inline ::before/::after WITH TEXT that paints a background of its own (the run carries its element's) or whose margin/padding/border moves that text (the `margin-right:1ex` after a MediaWiki section number): an inline box of its own, the one a `display:inline` element with the same style gets.

Without text there is nothing in the line to carry it, so the textless paths keep pseudo_generates_box.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ps` | `css_style *` |  |  |

**Returns:** `int`

*Calls:* [`css_inline_boxdeco`](src.page_view_internal.h.md#css_inline_boxdeco), [`pseudo_is_oof`](#pseudo_is_oof)

---

<a id="pseudo_text_ext"></a>

### `pseudo_text_ext`

`function` | [src/pv_style.c:40](../../src/pv_style.c#L40)

```c
void pseudo_text_ext(pv_text_ext *e, const css_style *ps)
```

The generated text's font: the pseudo's own `font-family` (bucket, @font-face and list together, like pv_text_ext_merge) and weight replace the context's when it declares them (an icon font named on `[class^=icon-]:before`); otherwise e is left as it is.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `pv_text_ext *` |  |  |
| `ps` | `css_style *` |  |  |

> **Inherited:** Documentation from [`pseudo_text_ext`](#pseudo_text_ext) (src/page_view_internal.h:670).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="pseudo_is_block"></a>

### `pseudo_is_block`

`function` | [src/pv_style.c:50](../../src/pv_style.c#L50)

```c
int pseudo_is_block(const css_style *ps)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ps` | `css_style *` |  |  |

**Returns:** `int`

---

<a id="pseudo_key"></a>

### `pseudo_key`

`function` `const` | [src/pv_style.c:56](../../src/pv_style.c#L56)

```c
const void *pseudo_key(const lxb_dom_node_t *el, int which)
```

The tagged registry key of el's generated box (see pseudo_box_reg).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_node_t *` |  |  |
| `which` | `int` |  |  |

**Returns:** `void *`

---

<a id="pv_style_cache_init"></a>

### `pv_style_cache_init`

`function` | [src/pv_style.c:78](../../src/pv_style.c#L78)

```c
int pv_style_cache_init(pv_style_cache *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `pv_style_cache *` |  |  |

**Returns:** `int`

---

<a id="pv_style_cache_free"></a>

### `pv_style_cache_free`

`function` | [src/pv_style.c:100](../../src/pv_style.c#L100)

```c
void pv_style_cache_free(pv_style_cache *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `pv_style_cache *` |  |  |

*Calls:* [`pv_ptrmap_free`](src.page_view_internal.h.md#pv_ptrmap_free)

---

<a id="pv_style_cache_reserve"></a>

### `pv_style_cache_reserve`

`function` | [src/pv_style.c:122](../../src/pv_style.c#L122)

```c
void pv_style_cache_reserve(pv_style_cache *c, size_t n)
```

Sizes an EMPTY cache for n elements up front.

Growing it one doubling at a time copied the whole 7 KB-per-element style array each time and kept every old block alive (the pointers handed out stay valid); the document's element count is known before the first resolution. The arrays are calloc'd, so untouched capacity costs address space, not memory. On any failure the cache is left as it was and simply grows on demand.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `pv_style_cache *` |  |  |
| `n` | `size_t` |  |  |

---

<a id="pv_cached_style"></a>

### `pv_cached_style`

`function` | [src/pv_style.c:158](../../src/pv_style.c#L158)

```c
css_style *pv_cached_style(pv_style_cache *cache, const lxb_dom_node_t *node)
```

The memoized style of node, writable, or NULL when it is not in the cache.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cache` | `pv_style_cache *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |

**Returns:** `css_style *`

> **Inherited:** Documentation from [`pv_cached_style`](#pv_cached_style) (src/page_view_internal.h:892).

---

<a id="pv_cached_font_px"></a>

### `pv_cached_font_px`

`function` | [src/pv_style.c:167](../../src/pv_style.c#L167)

```c
double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node)
```

The COMPUTED font-size memoized for `node`, or 0 when it is not in the cache (no cache, or the element's style was never resolved).

Every caller that needs it has already gone through cached_element_style for the same node, so this is a lookup, never a second cascade.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cache` | `pv_style_cache *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |

**Returns:** `double`

---

<a id="pv_cached_line_scale"></a>

### `pv_cached_line_scale`

`function` | [src/pv_style.c:172](../../src/pv_style.c#L172)

```c
int pv_cached_line_scale(const pv_style_cache *cache, const lxb_dom_node_t *node)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cache` | `pv_style_cache *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Called by:* [`cached_pseudo_style`](#cached_pseudo_style)

---

<a id="pv_parent_element"></a>

### `pv_parent_element`

`function` | [src/pv_style.c:289](../../src/pv_style.c#L289)

```c
lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el)
```

The nearest ancestor that is an element, or NULL at the root.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |

**Returns:** `lxb_dom_element_t *`

*Called by:* [`cached_element_style_ref`](#cached_element_style_ref), [`inherited_text_color`](#inherited_text_color)

---

<a id="pv_ua_control_def"></a>

### `pv_ua_control_def`

`function` | [src/pv_style.c:630](../../src/pv_style.c#L630)

```c
void pv_ua_control_def(pv_input_type type, dom_node_id node, pv_box_def *out)
```

The box the user agent's sheet alone gives a form control of this type: no value of the author's (what a page rendered without author CSS shows).

PV_IN_HIDDEN gives a bare block box.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `type` | `pv_input_type` |  |  |
| `node` | `dom_node_id` |  |  |
| `out` | `pv_box_def *` |  |  |

> **Inherited:** Documentation from [`pv_ua_control_def`](#pv_ua_control_def) (include/page_view.h:1447).

*Calls:* [`css_parse_inline`](src.css_cascade.c.md#css_parse_inline), [`boxdef_from_style`](src.page_view_internal.h.md#boxdef_from_style)

---

<a id="pv_ua_flow_def"></a>

### `pv_ua_flow_def`

`function` | [src/pv_style.c:653](../../src/pv_style.c#L653)

```c
void pv_ua_flow_def(int flow, dom_node_id node, pv_box_def *out)
```

The box of a list, quote or dd as the user agent's sheet alone draws it; flow = PV_UA_FLOW_*.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `flow` | `int` |  |  |
| `node` | `dom_node_id` |  |  |
| `out` | `pv_box_def *` |  |  |

> **Inherited:** Documentation from [`pv_ua_flow_def`](#pv_ua_flow_def) (include/page_view.h:1449).

*Calls:* [`css_parse_inline`](src.css_cascade.c.md#css_parse_inline), [`boxdef_from_style`](src.page_view_internal.h.md#boxdef_from_style)

---

<a id="pv_scheme_init"></a>

### `pv_scheme_init`

`function` | [src/pv_style.c:665](../../src/pv_style.c#L665)

```c
void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark)
```

What PV_UA_CSS writes for ButtonText/FieldText and LinkText: colours no author would, turned into * the used scheme's in cached_element_style_ref. define PV_UA_TEXT_MARK     0x000001 define PV_UA_LINK_MARK     0x0000ef

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cache` | `pv_style_cache *` |  |  |
| `root` | `lxb_dom_node_t *` |  |  |
| `prefers_dark` | `int` |  |  |

> **Inherited:** Documentation from [`pv_scheme_init`](#pv_scheme_init) (src/page_view_internal.h:726).

*Calls:* [`node_next`](src.page_view_internal.h.md#node_next), [`node_tag`](src.page_view_internal.h.md#node_tag)

---

<a id="instead"></a>

### `instead`

`function` | [src/pv_style.c:867](../../src/pv_style.c#L867)

```c
* item that stretches across its container has that width instead (Flexbox 9.8). */ static void p...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Flexbox` |  |  |  |

**Returns:** `* item that stretches across its container has that width`

*Calls:* [`CSS_LEN_IS_INTRINSIC`](include.css.h.md#css_len_is_intrinsic)

---

<a id="cached_element_style_ref"></a>

### `cached_element_style_ref`

`function` `const` | [src/pv_style.c:966](../../src/pv_style.c#L966)

```c
const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache)
```

The same, returning a pointer to the memoized entry instead of a copy: css_style is ~7 KB, and the ancestor/subtree walks below call this ~100 times per element (2.6 M calls on Wikipedia, each one a 7 KB memcpy).

The pointer is valid until the cache is freed (retired blocks, see pv_style_cache); the caller must not write through it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `css_style *`

*Calls:* [`cch_element_style_path`](src.css_chain.c.md#cch_element_style_path), [`cch_pseudo_style`](src.css_chain.c.md#cch_pseudo_style), [`css_computed_font_size_for_tag`](src.css_rebase.c.md#css_computed_font_size_for_tag), [`css_inherit_from`](src.css_rebase.c.md#css_inherit_from), [`is_out_of_flow`](src.page_view_internal.h.md#is_out_of_flow), [`pseudo_is_oof`](#pseudo_is_oof), [`pv_generates_items`](#pv_generates_items), [`pv_parent_element`](#pv_parent_element)

*Called by:* [`ancestor`](#ancestor), [`builder`](#builder), [`cached_element_style`](#cached_element_style), [`cached_pseudo_style`](#cached_pseudo_style), [`css_replaced_h_fixed`](#css_replaced_h_fixed), [`frame_zero_size`](#frame_zero_size), [`gap_clear_of`](#gap_clear_of), [`inherited_text_color`](#inherited_text_color), [`parent_is_author_container`](#parent_is_author_container), [`size`](#size), [`subtree_is_oof`](#subtree_is_oof)

---

<a id="cached_element_style"></a>

### `cached_element_style`

`function` | [src/pv_style.c:1147](../../src/pv_style.c#L1147)

```c
css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `css_style`

*Calls:* [`cached_element_style_ref`](#cached_element_style_ref)

---

<a id="inherited_text_color"></a>

### `inherited_text_color`

`function` | [src/pv_style.c:1212](../../src/pv_style.c#L1212)

```c
int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache)
```

The computed [`color`](include.css.h.md#color) of an element: its own declaration, else its nearest ancestor's ([`color`](include.css.h.md#color) inherits). -1 when no ancestor declares one, which leaves the theme's text colour to the painter.

Bounded by PV_FONT_CHAIN_MAX.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `node` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Calls:* [`cached_element_style_ref`](#cached_element_style_ref), [`pv_parent_element`](#pv_parent_element)

*Called by:* [`box_reg_id_ex`](#box_reg_id_ex), [`cached_pseudo_style`](#cached_pseudo_style)

---

<a id="pv_generates_items"></a>

### `pv_generates_items`

`function` | [src/pv_style.c:1225](../../src/pv_style.c#L1225)

```c
int pv_generates_items(const css_style *cs)
```

An inline-level flex/grid container (`inline-flex`, `inline-grid`; CSS Display 3 section 2): an atom of its line outside, a flex/grid formatting context inside.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`cached_element_style_ref`](#cached_element_style_ref)

---

<a id="is_inline_container_style"></a>

### `is_inline_container_style`

`function` | [src/pv_style.c:1229](../../src/pv_style.c#L1229)

```c
int is_inline_container_style(const css_style *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`box_reg_id_ex`](#box_reg_id_ex)

---

<a id="parent_is_author_container"></a>

### `parent_is_author_container`

`function` | [src/pv_style.c:1240](../../src/pv_style.c#L1240)

```c
int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache)
```

The parent element's own display is flex or grid (an AUTHOR container, as opposed to the anonymous row synthesised around inline-level siblings).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `node` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Calls:* [`cached_element_style_ref`](#cached_element_style_ref)

*Called by:* [`box_reg_id_ex`](#box_reg_id_ex)

---

<a id="clears_floats"></a>

### `clears_floats`

`function` | [src/pv_style.c:1283](../../src/pv_style.c#L1283)

```c
int clears_floats(const css_style *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`gap_clear_of`](#gap_clear_of)

---

<a id="gap_clear_of"></a>

### `gap_clear_of`

`function` | [src/pv_style.c:1287](../../src/pv_style.c#L1287)

```c
int gap_clear_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)
```

The css_clear an element applies between two runs: 0 for a float, an out-of-flow or a hidden one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`gap_clear_of`](#gap_clear_of) (src/page_view_internal.h:604).

*Calls:* [`is_out_of_flow`](src.page_view_internal.h.md#is_out_of_flow), [`cached_element_style_ref`](#cached_element_style_ref), [`clears_floats`](#clears_floats)

---

<a id="box_reg_id_ex"></a>

### `box_reg_id_ex`

`function` | [src/pv_style.c:1320](../../src/pv_style.c#L1320)

```c
int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px, const css_sheet *sheet, pv_style_cache *cache)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `pv_box_reg *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |
| `cs` | `css_style *` |  |  |
| `font_px` | `double` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Calls:* [`box_reg_id`](src.page_view_internal.h.md#box_reg_id), [`col_free_share`](src.page_view_internal.h.md#col_free_share), [`is_block_tag`](src.page_view_internal.h.md#is_block_tag), [`is_out_of_flow`](src.page_view_internal.h.md#is_out_of_flow), [`node_tag`](src.page_view_internal.h.md#node_tag), [`inherited_text_color`](#inherited_text_color), [`is_inline_container_style`](#is_inline_container_style), [`parent_is_author_container`](#parent_is_author_container)

---

<a id="cached_pseudo_style"></a>

### `cached_pseudo_style`

`function` | [src/pv_style.c:1398](../../src/pv_style.c#L1398)

```c
css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int which)
```

The ::before/::after generated box's style of el (spec/page_view.md "Cajas generadas"): resolved against el's computed font-size and custom properties, which the generated box inherits.

Not memoized -- only elements whose cascade already said `content` generates a box ask.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |
| `which` | `int` |  |  |

**Returns:** `css_style`

*Calls:* [`cch_pseudo_style`](src.css_chain.c.md#cch_pseudo_style), [`css_inherit_from`](src.css_rebase.c.md#css_inherit_from), [`cached_element_style_ref`](#cached_element_style_ref), [`inherited_text_color`](#inherited_text_color), [`pv_cached_line_scale`](#pv_cached_line_scale)

*Called by:* [`pv_gen_enter`](src.pv_generated.c.md#pv_gen_enter), [`pv_element_has_before`](src.pv_inline.c.md#pv_element_has_before)

---

<a id="subtree_is_oof"></a>

### `subtree_is_oof`

`function` | [src/pv_style.c:1424](../../src/pv_style.c#L1424)

```c
int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache)
```

True iff the element itself is out of flow (position:absolute/fixed) or descends from one.

Such a subtree is removed from normal flow (CSS 2.1 9.7): its runs carry no block_break and no container membership effects, or every flex item holding one (a corner badge, an overlay title) splits its row band into one line per item. Boxes cannot answer this: an undecorated abspos element registers no box, so a box-chain walk misses the whole subtree -- hence an explicit element-derived flag (pv_run. oof_subtree). Walks to the document root; each level is style-cached, so repeated queries over one page stay linear.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Calls:* [`cached_element_style_ref`](#cached_element_style_ref)

---

<a id="size"></a>

### `size`

`function` | [src/pv_style.c:1446](../../src/pv_style.c#L1446)

```c
* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */ void apply_css_...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `px` |  |  |  |

**Returns:** `* viewBox natural`

*Calls:* [`apply_css_replaced_size`](src.page_view_internal.h.md#apply_css_replaced_size), [`cached_element_style_ref`](#cached_element_style_ref)

---

<a id="frame_zero_size"></a>

### `frame_zero_size`

`function` | [src/pv_style.c:1474](../../src/pv_style.c#L1474)

```c
void frame_zero_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |
| `iw` | `int *` |  |  |
| `ih` | `int *` |  |  |

*Calls:* [`cached_element_style_ref`](#cached_element_style_ref)

---

<a id="css_replaced_h_fixed"></a>

### `css_replaced_h_fixed`

`function` | [src/pv_style.c:1481](../../src/pv_style.c#L1481)

```c
int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache)
```

1 when the element's height is a CSS px length (apply_css_replaced_size took it).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Calls:* [`cached_element_style_ref`](#cached_element_style_ref)

---

<a id="builder"></a>

### `builder`

`function` | [src/pv_style.c:1499](../../src/pv_style.c#L1499)

```c
* unresolvable in this flat builder (no containing width in hand). box-sizing:border-box * (the ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `hand` | `no containing width in` |  |  |

**Returns:** `* unresolvable in this flat`

*Calls:* [`nearest_ancestor_content_width`](src.page_view_internal.h.md#nearest_ancestor_content_width), [`cached_element_style_ref`](#cached_element_style_ref)

---

<a id="ancestor"></a>

### `ancestor`

`function` | [src/pv_style.c:1530](../../src/pv_style.c#L1530)

```c
* box of its nearest positioned ancestor (10.1). Fixed (the viewport) and anything else is indefi...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `10.1` |  |  |  |

**Returns:** `* box of its nearest positioned`

*Calls:* [`cached_element_style_ref`](#cached_element_style_ref)

---

<a id="nearest_ancestor_definite_height"></a>

### `nearest_ancestor_definite_height`

`function` | [src/pv_style.c:1567](../../src/pv_style.c#L1567)

```c
int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache)
```

px a percentage height of n resolves against, 0 when indefinite (CSS 2.1 10.5).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`nearest_ancestor_definite_height`](#nearest_ancestor_definite_height) (src/page_view_internal.h:768).

---

<a id="parse_pct_attr"></a>

### `parse_pct_attr`

`function` | [src/pv_style.c:1574](../../src/pv_style.c#L1574)

```c
int parse_pct_attr(const lxb_char_t *s, size_t len)
```

A percentage attribute value (`100%`, `50.5%`) in per-mille, or 0 when it is not one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `lxb_char_t *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

---

<a id="css_to_fx_justify"></a>

### `css_to_fx_justify`

`function` | [src/pv_style.c:1591](../../src/pv_style.c#L1591)

```c
int css_to_fx_justify(css_justify j)
```

Maps a css_justify (resolved by the css cascade) to a flex_layout fx_justify.

Unset / start / unknown all fall to FX_JUSTIFY_START (the default).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `j` | `css_justify` |  |  |

**Returns:** `int`

---

<a id="pv_cached_vars"></a>

### `pv_cached_vars`

`function` `const` | [src/pv_style.c:1604](../../src/pv_style.c#L1604)

```c
const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n)
```

The custom properties in scope on a cached element.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `pv_style_cache *` |  |  |
| `n` | `lxb_dom_node_t *` |  |  |

**Returns:** `cvr_chain *`

> **Inherited:** Documentation from [`pv_cached_vars`](#pv_cached_vars) (src/page_view_internal.h:879).

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/pv_style.c:6](../../src/pv_style.c#L6)

```c
#define _POSIX_C_SOURCE
```

---
