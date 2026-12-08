# `src/pv_style.c`

> Source: [src/pv_style.c:1](../../src/pv_style.c#L1) | language `c` | coverage 54.2% | [API index](../index.md)

## Contents

- **Functions:** [`pseudo_is_oof`](#pseudo_is_oof), [`pseudo_inline_box`](#pseudo_inline_box), [`pseudo_is_block`](#pseudo_is_block), [`pseudo_key`](#pseudo_key), [`pv_style_cache_init`](#pv_style_cache_init), [`pv_style_cache_free`](#pv_style_cache_free), [`pv_style_cache_reserve`](#pv_style_cache_reserve), [`pv_cached_font_px`](#pv_cached_font_px), [`pv_parent_element`](#pv_parent_element), [`cached_element_style_ref`](#cached_element_style_ref), [`cached_element_style`](#cached_element_style), [`inherited_text_color`](#inherited_text_color), [`is_inline_container_style`](#is_inline_container_style), [`parent_is_author_container`](#parent_is_author_container), [`box_reg_id_ex`](#box_reg_id_ex), [`none`](#none), [`cached_pseudo_style`](#cached_pseudo_style), [`subtree_is_oof`](#subtree_is_oof), [`size`](#size), [`css_replaced_h_fixed`](#css_replaced_h_fixed), [`builder`](#builder), [`css_to_fx_justify`](#css_to_fx_justify)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_style_c__pseudo_inline_box(["pseudo_inline_box"])
    n_src_pv_style_c__pseudo_is_oof(["pseudo_is_oof"])
    n_src_pv_style_c__cached_element_style_ref(["cached_element_style_ref"])
    n_src_pv_style_c__pv_parent_element(["pv_parent_element"])
    n_src_pv_style_c__cached_element_style(["cached_element_style"])
    n_src_pv_style_c__inherited_text_color(["inherited_text_color"])
    n_src_pv_style_c__parent_is_author_container(["parent_is_author_container"])
    n_src_pv_style_c__box_reg_id_ex(["box_reg_id_ex"])
    n_src_pv_style_c__is_inline_container_style(["is_inline_container_style"])
    n_src_pv_style_c__cached_pseudo_style(["cached_pseudo_style"])
    n_src_pv_style_c__subtree_is_oof(["subtree_is_oof"])
    n_src_pv_style_c__size(["size"])
    n_src_pv_style_c__css_replaced_h_fixed(["css_replaced_h_fixed"])
    n_src_pv_style_c__builder(["builder"])
    n_src_page_view_internal_h__css_inline_boxdeco["page_view_internal.css_inline_boxdeco"]
    n_src_pv_style_c__pv_style_cache_free(["pv_style_cache_free"])
    n_src_page_view_internal_h__pv_ptrmap_free["page_view_internal.pv_ptrmap_free"]
    n_src_css_chain_c__cch_element_style_path["css_chain.cch_element_style_path"]
    n_src_css_rebase_c__css_computed_font_size_for_tag["css_rebase.css_computed_font_size_for_tag"]
    n_src_page_view_internal_h__box_reg_id["page_view_internal.box_reg_id"]
    n_src_page_view_internal_h__col_free_share["page_view_internal.col_free_share"]
    n_src_page_view_internal_h__is_block_tag["page_view_internal.is_block_tag"]
    n_src_page_view_internal_h__is_out_of_flow["page_view_internal.is_out_of_flow"]
    n_src_page_view_internal_h__node_tag["page_view_internal.node_tag"]
    n_src_pv_style_c__pseudo_inline_box --> n_src_pv_style_c__pseudo_is_oof
    n_src_pv_style_c__cached_element_style_ref --> n_src_pv_style_c__pv_parent_element
    n_src_pv_style_c__cached_element_style --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__inherited_text_color --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__inherited_text_color --> n_src_pv_style_c__pv_parent_element
    n_src_pv_style_c__parent_is_author_container --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__box_reg_id_ex --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__box_reg_id_ex --> n_src_pv_style_c__inherited_text_color
    n_src_pv_style_c__box_reg_id_ex --> n_src_pv_style_c__is_inline_container_style
    n_src_pv_style_c__box_reg_id_ex --> n_src_pv_style_c__parent_is_author_container
    n_src_pv_style_c__cached_pseudo_style --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__subtree_is_oof --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__size --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__css_replaced_h_fixed --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__builder --> n_src_pv_style_c__cached_element_style_ref
    n_src_pv_style_c__pseudo_inline_box -.-> n_src_page_view_internal_h__css_inline_boxdeco
    n_src_pv_style_c__pv_style_cache_free -.-> n_src_page_view_internal_h__pv_ptrmap_free
    n_src_pv_style_c__cached_element_style_ref -.-> n_src_css_chain_c__cch_element_style_path
    n_src_pv_style_c__cached_element_style_ref -.-> n_src_css_rebase_c__css_computed_font_size_for_tag
    n_src_pv_style_c__box_reg_id_ex -.-> n_src_page_view_internal_h__box_reg_id
    n_src_pv_style_c__box_reg_id_ex -.-> n_src_page_view_internal_h__col_free_share
    n_src_pv_style_c__box_reg_id_ex -.-> n_src_page_view_internal_h__is_block_tag
    n_src_pv_style_c__box_reg_id_ex -.-> n_src_page_view_internal_h__is_out_of_flow
    n_src_pv_style_c__box_reg_id_ex -.-> n_src_page_view_internal_h__node_tag
```

## Functions

<a id="pseudo_is_oof"></a>

### `pseudo_is_oof`

`function` | [src/pv_style.c:11](../../src/pv_style.c#L11)

```c
int pseudo_is_oof(const css_style *ps)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ps` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`pseudo_inline_box`](#pseudo_inline_box)

---

<a id="pseudo_inline_box"></a>

### `pseudo_inline_box`

`function` | [src/pv_style.c:19](../../src/pv_style.c#L19)

```c
int pseudo_inline_box(const css_style *ps)
```

A plain inline ::before WITH TEXT whose margin/padding/border moves that text (the `margin-right:1ex` after a MediaWiki section number): an inline box of its own, the one a `display:inline` element with the same style gets.

Without text there is nothing in the line to carry it, so the textless paths keep pseudo_generates_box.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ps` | `css_style *` |  |  |

**Returns:** `int`

*Calls:* [`css_inline_boxdeco`](src.page_view_internal.h.md#css_inline_boxdeco), [`pseudo_is_oof`](#pseudo_is_oof)

---

<a id="pseudo_is_block"></a>

### `pseudo_is_block`

`function` | [src/pv_style.c:36](../../src/pv_style.c#L36)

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

`function` `const` | [src/pv_style.c:42](../../src/pv_style.c#L42)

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

`function` | [src/pv_style.c:64](../../src/pv_style.c#L64)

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

`function` | [src/pv_style.c:86](../../src/pv_style.c#L86)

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

`function` | [src/pv_style.c:107](../../src/pv_style.c#L107)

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

<a id="pv_cached_font_px"></a>

### `pv_cached_font_px`

`function` | [src/pv_style.c:147](../../src/pv_style.c#L147)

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

<a id="pv_parent_element"></a>

### `pv_parent_element`

`function` | [src/pv_style.c:264](../../src/pv_style.c#L264)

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

<a id="cached_element_style_ref"></a>

### `cached_element_style_ref`

`function` `const` | [src/pv_style.c:408](../../src/pv_style.c#L408)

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

*Calls:* [`cch_element_style_path`](src.css_chain.c.md#cch_element_style_path), [`css_computed_font_size_for_tag`](src.css_rebase.c.md#css_computed_font_size_for_tag), [`pv_parent_element`](#pv_parent_element)

*Called by:* [`box_reg_id_ex`](#box_reg_id_ex), [`builder`](#builder), [`cached_element_style`](#cached_element_style), [`cached_pseudo_style`](#cached_pseudo_style), [`css_replaced_h_fixed`](#css_replaced_h_fixed), [`inherited_text_color`](#inherited_text_color), [`parent_is_author_container`](#parent_is_author_container), [`size`](#size), [`subtree_is_oof`](#subtree_is_oof)

---

<a id="cached_element_style"></a>

### `cached_element_style`

`function` | [src/pv_style.c:509](../../src/pv_style.c#L509)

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

`function` | [src/pv_style.c:571](../../src/pv_style.c#L571)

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

*Called by:* [`box_reg_id_ex`](#box_reg_id_ex)

---

<a id="is_inline_container_style"></a>

### `is_inline_container_style`

`function` | [src/pv_style.c:584](../../src/pv_style.c#L584)

```c
int is_inline_container_style(const css_style *cs)
```

An inline-level flex/grid container (`inline-flex`, `inline-grid`; CSS Display 3 section 2): an atom of its line outside, a flex/grid formatting context inside.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`box_reg_id_ex`](#box_reg_id_ex)

---

<a id="parent_is_author_container"></a>

### `parent_is_author_container`

`function` | [src/pv_style.c:599](../../src/pv_style.c#L599)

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

<a id="box_reg_id_ex"></a>

### `box_reg_id_ex`

`function` | [src/pv_style.c:608](../../src/pv_style.c#L608)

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

*Calls:* [`box_reg_id`](src.page_view_internal.h.md#box_reg_id), [`col_free_share`](src.page_view_internal.h.md#col_free_share), [`is_block_tag`](src.page_view_internal.h.md#is_block_tag), [`is_out_of_flow`](src.page_view_internal.h.md#is_out_of_flow), [`node_tag`](src.page_view_internal.h.md#node_tag), [`cached_element_style_ref`](#cached_element_style_ref), [`inherited_text_color`](#inherited_text_color), [`is_inline_container_style`](#is_inline_container_style), [`parent_is_author_container`](#parent_is_author_container)

---

<a id="none"></a>

### `none`

`function` | [src/pv_style.c:613](../../src/pv_style.c#L613)

```c
* inherited when it declares none (every hamburger bar and divider drawn as * a coloured empty box). A box cannot know it from its style alone. */ if (id >= 0 && r->count > before && cs->background ==
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `box` | `every hamburger bar and divider drawn as * a coloured empty` |  |  |

**Returns:** `* inherited when it declares`

---

<a id="cached_pseudo_style"></a>

### `cached_pseudo_style`

`function` | [src/pv_style.c:675](../../src/pv_style.c#L675)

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

*Calls:* [`cch_pseudo_style`](src.css_chain.c.md#cch_pseudo_style), [`cached_element_style_ref`](#cached_element_style_ref)

*Called by:* [`pv_element_has_before`](src.pv_inline.c.md#pv_element_has_before), [`pv_build_live`](src.pv_live.c.md#pv_build_live)

---

<a id="subtree_is_oof"></a>

### `subtree_is_oof`

`function` | [src/pv_style.c:693](../../src/pv_style.c#L693)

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

`function` | [src/pv_style.c:713](../../src/pv_style.c#L713)

```c
* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */ void apply_css_...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `px` |  |  |  |

**Returns:** `* viewBox natural`

*Calls:* [`apply_css_replaced_size`](src.page_view_internal.h.md#apply_css_replaced_size), [`attributes`](src.pv_media.c.md#attributes), [`cached_element_style_ref`](#cached_element_style_ref)

---

<a id="css_replaced_h_fixed"></a>

### `css_replaced_h_fixed`

`function` | [src/pv_style.c:735](../../src/pv_style.c#L735)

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

`function` | [src/pv_style.c:753](../../src/pv_style.c#L753)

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

<a id="css_to_fx_justify"></a>

### `css_to_fx_justify`

`function` | [src/pv_style.c:782](../../src/pv_style.c#L782)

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

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/pv_style.c:6](../../src/pv_style.c#L6)

```c
#define _POSIX_C_SOURCE
```

---
