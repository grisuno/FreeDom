# `src/pv_inline.c`

> Source: [src/pv_inline.c:1](../../src/pv_inline.c#L1) | language `c` | coverage 31.8% | [API index](../index.md)

## Contents

- **Functions:** [`mono_generic_size`](#mono_generic_size), [`it`](#it), [`is_layout_container`](#is_layout_container), [`li_is_list_item`](#li_is_list_item), [`pv_element_has_before`](#pv_element_has_before), [`subtree_has_own_text`](#subtree_has_own_text), [`media_has_source`](#media_has_source), [`element_is_content_leaf`](#element_is_content_leaf), [`resolve_context`](#resolve_context), [`outermost`](#outermost), [`opens`](#opens), [`css_inline_boxdeco`](#css_inline_boxdeco), [`margins`](#margins), [`container`](#container), [`walk`](#walk), [`float`](#float), [`serialize_subtree`](#serialize_subtree), [`collapse_ws`](#collapse_ws), [`pv_frame_marked`](#pv_frame_marked), [`parse_dim`](#parse_dim)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_inline_c__resolve_context(["resolve_context"])
    n_src_pv_inline_c__is_layout_container(["is_layout_container"])
    n_src_pv_inline_c__mono_generic_size(["mono_generic_size"])
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp"]
    n_src_pv_inline_c__it(["it"])
    n_src_page_view_internal_h__cached_element_style_ref["page_view_internal.cached_element_style_ref"]
    n_src_page_view_internal_h__text_node_is_blank["page_view_internal.text_node_is_blank"]
    n_src_pv_inline_c__li_is_list_item(["li_is_list_item"])
    n_src_pv_inline_c__pv_element_has_before(["pv_element_has_before"])
    n_src_page_view_internal_h__pseudo_generates_box["page_view_internal.pseudo_generates_box"]
    n_src_pv_style_c__cached_pseudo_style["pv_style.cached_pseudo_style"]
    n_src_pv_inline_c__subtree_has_own_text(["subtree_has_own_text"])
    n_src_page_view_internal_h__in_boilerplate_subtree["page_view_internal.in_boilerplate_subtree"]
    n_src_page_view_internal_h__in_closed_details_subtree["page_view_internal.in_closed_details_subtree"]
    n_src_page_view_internal_h__in_hidden_subtree["page_view_internal.in_hidden_subtree"]
    n_src_page_view_internal_h__in_skipped_subtree["page_view_internal.in_skipped_subtree"]
    n_src_pv_inline_c__media_has_source(["media_has_source"])
    n_src_page_view_internal_h__node_tag["page_view_internal.node_tag"]
    n_include_css_h__CSS_LEN_IS_INTRINSIC["css.CSS_LEN_IS_INTRINSIC"]
    n_src_page_view_c__node_table_role["page_view.node_table_role"]
    n_src_page_view_internal_h__box_reg_id_ex["page_view_internal.box_reg_id_ex"]
    n_src_page_view_internal_h__causes_block_break["page_view_internal.causes_block_break"]
    n_src_page_view_internal_h__cell_is_grid_item["page_view_internal.cell_is_grid_item"]
    n_src_page_view_internal_h__container_id["page_view_internal.container_id"]
    n_src_page_view_internal_h__css_has_boxdeco["page_view_internal.css_has_boxdeco"]
    n_src_page_view_internal_h__font_color_attr["page_view_internal.font_color_attr"]
    n_src_page_view_internal_h__generates_box_style["page_view_internal.generates_box_style"]
    n_src_pv_inline_c__resolve_context --> n_src_pv_inline_c__is_layout_container
    n_src_pv_inline_c__mono_generic_size -.-> n_gui_bui_tabs_c__strcmp
    n_src_pv_inline_c__it -.-> n_src_page_view_internal_h__cached_element_style_ref
    n_src_pv_inline_c__it -.-> n_src_page_view_internal_h__text_node_is_blank
    n_src_pv_inline_c__li_is_list_item -.-> n_src_page_view_internal_h__cached_element_style_ref
    n_src_pv_inline_c__pv_element_has_before -.-> n_src_page_view_internal_h__cached_element_style_ref
    n_src_pv_inline_c__pv_element_has_before -.-> n_src_page_view_internal_h__pseudo_generates_box
    n_src_pv_inline_c__pv_element_has_before -.-> n_src_pv_style_c__cached_pseudo_style
    n_src_pv_inline_c__subtree_has_own_text -.-> n_src_page_view_internal_h__in_boilerplate_subtree
    n_src_pv_inline_c__subtree_has_own_text -.-> n_src_page_view_internal_h__in_closed_details_subtree
    n_src_pv_inline_c__subtree_has_own_text -.-> n_src_page_view_internal_h__in_hidden_subtree
    n_src_pv_inline_c__subtree_has_own_text -.-> n_src_page_view_internal_h__in_skipped_subtree
    n_src_pv_inline_c__subtree_has_own_text -.-> n_src_page_view_internal_h__text_node_is_blank
    n_src_pv_inline_c__media_has_source -.-> n_src_page_view_internal_h__node_tag
    n_src_pv_inline_c__resolve_context -.-> n_include_css_h__CSS_LEN_IS_INTRINSIC
    n_src_pv_inline_c__resolve_context -.-> n_src_page_view_c__node_table_role
    n_src_pv_inline_c__resolve_context -.-> n_src_page_view_internal_h__box_reg_id_ex
    n_src_pv_inline_c__resolve_context -.-> n_src_page_view_internal_h__cached_element_style_ref
    n_src_pv_inline_c__resolve_context -.-> n_src_page_view_internal_h__causes_block_break
    n_src_pv_inline_c__resolve_context -.-> n_src_page_view_internal_h__cell_is_grid_item
    n_src_pv_inline_c__resolve_context -.-> n_src_page_view_internal_h__container_id
    n_src_pv_inline_c__resolve_context -.-> n_src_page_view_internal_h__css_has_boxdeco
    n_src_pv_inline_c__resolve_context -.-> n_src_page_view_internal_h__font_color_attr
    n_src_pv_inline_c__resolve_context -.-> n_src_page_view_internal_h__generates_box_style
```

## Functions

<a id="mono_generic_size"></a>

### `mono_generic_size`

`function` | [src/pv_inline.c:38](../../src/pv_inline.c#L38)

```c
void mono_generic_size(const pv_text_ext *ext, int *font_scale)
```

A bare generic monospace (the UA family of code/kbd/samp/tt/pre, or an author list that is exactly `monospace`) whose size still derives from `medium` is scaled to the generic's own default; the relative product (em, %, the UA heading scale) rides on top of it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ext` | `pv_text_ext *` |  |  |
| `font_scale` | `int *` |  |  |

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp)

---

<a id="it"></a>

### `it`

`function` | [src/pv_inline.c:131](../../src/pv_inline.c#L131)

```c
* without it (minified markup) keeps the row gapless -- the mixed case is a known limit. */ stati...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `markup` | `minified` |  |  |

**Returns:** `* w`

*Calls:* [`cached_element_style_ref`](src.page_view_internal.h.md#cached_element_style_ref), [`text_node_is_blank`](src.page_view_internal.h.md#text_node_is_blank)

---

<a id="is_layout_container"></a>

### `is_layout_container`

`function` | [src/pv_inline.c:273](../../src/pv_inline.c#L273)

```c
int is_layout_container(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache)
```

A flex/grid container that lays its children out itself (see above).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_node_t *` |  |  |
| `cs` | `css_style *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Called by:* [`resolve_context`](#resolve_context)

---

<a id="li_is_list_item"></a>

### `li_is_list_item`

`function` | [src/pv_inline.c:350](../../src/pv_inline.c#L350)

```c
int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet, pv_style_cache *cache)
```

A marker is generated by a `display:list-item` box (CSS Lists 3 3.1), which is what the UA sheet makes an <li>; an author display (inline-block chips, a flex nav) removes it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `li` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Calls:* [`cached_element_style_ref`](src.page_view_internal.h.md#cached_element_style_ref)

---

<a id="pv_element_has_before"></a>

### `pv_element_has_before`

`function` | [src/pv_inline.c:427](../../src/pv_inline.c#L427)

```c
int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)
```

True when the element's resolved style carries ::before generated content (spec/css.md ::before/::after: only `content` crosses over).

BEFORE-only by design: ::before has no pending mechanism, so entry emission (which needs a textless subtree, where the text-node path can never fire) is single-fire by construction. ::after stays on the pre-existing pending path: its content is routinely zero-geometry by its own rule (`content:"."` + `height:0` + `visibility:hidden`, the clearfix idiom), and this engine has no generated-box model to honor that with -- emitting it as a normal run would paint a visible line where every browser paints nothing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Calls:* [`cached_element_style_ref`](src.page_view_internal.h.md#cached_element_style_ref), [`pseudo_generates_box`](src.page_view_internal.h.md#pseudo_generates_box), [`cached_pseudo_style`](src.pv_style.c.md#cached_pseudo_style)

---

<a id="subtree_has_own_text"></a>

### `subtree_has_own_text`

`function` | [src/pv_inline.c:446](../../src/pv_inline.c#L446)

```c
int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache, int js_enabled, int reader, int depth)
```

True when the subtree holds no non-blank text of its own outside skipped / hidden / closed-details subtrees -- exactly the text the walk could ever visit (blank text is skipped at emit, hidden/skipped/closed text never is).

Lets an element whose only content would be generated (::before on an icon wrapper holding one empty span) emit it at entry; with own text the text-node path stays the single emitter, so double emission is impossible by construction.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |
| `js_enabled` | `int` |  |  |
| `reader` | `int` |  |  |
| `depth` | `int` |  |  |

**Returns:** `int`

*Calls:* [`in_boilerplate_subtree`](src.page_view_internal.h.md#in_boilerplate_subtree), [`in_closed_details_subtree`](src.page_view_internal.h.md#in_closed_details_subtree), [`in_hidden_subtree`](src.page_view_internal.h.md#in_hidden_subtree), [`in_skipped_subtree`](src.page_view_internal.h.md#in_skipped_subtree), [`text_node_is_blank`](src.page_view_internal.h.md#text_node_is_blank)

---

<a id="media_has_source"></a>

### `media_has_source`

`function` | [src/pv_inline.c:506](../../src/pv_inline.c#L506)

```c
int media_has_source(const lxb_dom_node_t *n)
```

Whether a <video>/<audio> names anything to play: its own [`src`](fuzz.fuzz_media_frames.c.md#src), or a <source> child with one.

A source-less element has no frame to show but still has its CSS BOX (a `background-color` placeholder, a radius, a declared size), exactly like any empty decorated element -- so it must reach the empty-box path instead of vanishing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Calls:* [`node_tag`](src.page_view_internal.h.md#node_tag)

---

<a id="element_is_content_leaf"></a>

### `element_is_content_leaf`

`function` | [src/pv_inline.c:520](../../src/pv_inline.c#L520)

```c
int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

---

<a id="resolve_context"></a>

### `resolve_context`

`function` | [src/pv_inline.c:525](../../src/pv_inline.c#L525)

```c
void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, const char **href, size_t *href_len, const lxb_dom_node_t **block, int *heading, int *fg, int *bg, int *bold, int *italic, int *align, int *font_scale, int *font_abs, int *line_scale, int *deco, const lxb_dom_node_t **li, int *list_depth, int *ordered, pv_container_reg *reg, pv_cont_info *cont, pv_box_info *box, pv_text_ext *ext, pv_box_reg *box_reg, pv_container_reg *float_reg, int *block_id_out, pv_style_cache *style_cache, struct pv_flow_reg *flowreg)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `href` | `char **` |  |  |
| `href_len` | `size_t *` |  |  |
| `block` | `lxb_dom_node_t **` |  |  |
| `heading` | `int *` |  |  |
| `fg` | `int *` |  |  |
| `bg` | `int *` |  |  |
| `bold` | `int *` |  |  |
| `italic` | `int *` |  |  |
| `align` | `int *` |  |  |
| `font_scale` | `int *` |  |  |
| `font_abs` | `int *` |  |  |
| `line_scale` | `int *` |  |  |
| `deco` | `int *` |  |  |
| `li` | `lxb_dom_node_t **` |  |  |
| `list_depth` | `int *` |  |  |
| `ordered` | `int *` |  |  |
| `reg` | `pv_container_reg *` |  |  |
| `cont` | `pv_cont_info *` |  |  |
| `box` | `pv_box_info *` |  |  |
| `ext` | `pv_text_ext *` |  |  |
| `box_reg` | `pv_box_reg *` |  |  |
| `float_reg` | `pv_container_reg *` |  |  |
| `block_id_out` | `int *` |  |  |
| `style_cache` | `pv_style_cache *` |  |  |
| `flowreg` | `struct pv_flow_reg *` |  |  |

*Calls:* [`CSS_LEN_IS_INTRINSIC`](include.css.h.md#css_len_is_intrinsic), [`node_table_role`](src.page_view.c.md#node_table_role), [`box_reg_id_ex`](src.page_view_internal.h.md#box_reg_id_ex), [`cached_element_style_ref`](src.page_view_internal.h.md#cached_element_style_ref), [`causes_block_break`](src.page_view_internal.h.md#causes_block_break), [`cell_is_grid_item`](src.page_view_internal.h.md#cell_is_grid_item), [`container_id`](src.page_view_internal.h.md#container_id), [`css_has_boxdeco`](src.page_view_internal.h.md#css_has_boxdeco), [`font_color_attr`](src.page_view_internal.h.md#font_color_attr), [`generates_box_style`](src.page_view_internal.h.md#generates_box_style), [`heading_level`](src.page_view_internal.h.md#heading_level), [`is_block_like_style`](src.page_view_internal.h.md#is_block_like_style) and 8 more

---

<a id="outermost"></a>

### `outermost`

`function` | [src/pv_inline.c:818](../../src/pv_inline.c#L818)

```c
* nearest IS the outermost (single-level float, old path). */ cont->float_oid = container_id(float_reg, p);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `float` | `single-level` |  |  |
| `path` | `old` |  |  |

**Returns:** `* nearest IS the`

---

<a id="opens"></a>

### `opens`

`function` | [src/pv_inline.c:877](../../src/pv_inline.c#L877)

```c
* painter applies it when the box opens (band/shared context) — seeding * it onto ru...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `context` | `band/shared` |  |  |

**Returns:** `* painter applies it when the box`

*Calls:* [`css_has_hbox`](src.page_view_internal.h.md#css_has_hbox), [`css_hbox_resolve`](src.page_view_internal.h.md#css_hbox_resolve), [`is_block_like_style`](src.page_view_internal.h.md#is_block_like_style)

---

<a id="css_inline_boxdeco"></a>

### `css_inline_boxdeco`

`function` | [src/pv_inline.c:934](../../src/pv_inline.c#L934)

```c
css_inline_boxdeco(cs) && !is_layout_item(p, sheet, style_cache))
```

*Calls:* [`col_free_share`](src.page_view_internal.h.md#col_free_share)

---

<a id="margins"></a>

### `margins`

`function` | [src/pv_inline.c:973](../../src/pv_inline.c#L973)

```c
* margins (boxdef_from_style) and the painter applies them when * it ope...
```

**Returns:** `*`

*Called by:* [`RC_DEFER_RANGES`](gui.bui_layout.h.md#rc_defer_ranges)

---

<a id="container"></a>

### `container`

`function` | [src/pv_inline.c:1100](../../src/pv_inline.c#L1100)

```c
* membership in this container (and none in any container further out, * since it is out of flow with respect to those too), while the * container itself is still registered by the in-flow siblings that DO * belong to it. Without this an absolutely positioned sibling ate a * full item share and starved the growing items beside it. */ if (reg != NULL && (is_real || is_anon) && !oof_below)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `and none in any container further` |  |  |
| `too` | `* since it is out of flow with respect to those` |  |  |

**Returns:** `* membership in this`

*Calls:* [`fx_grid_areas_parse`](src.flex_layout.c.md#fx_grid_areas_parse), [`cell_span_attr`](src.page_view_internal.h.md#cell_span_attr), [`container_id`](src.page_view_internal.h.md#container_id), [`css_to_fx_justify`](src.page_view_internal.h.md#css_to_fx_justify), [`pv_table_spacing`](src.page_view_internal.h.md#pv_table_spacing), [`table_cell_pos`](src.page_view_internal.h.md#table_cell_pos), [`table_columns`](src.page_view_internal.h.md#table_columns)

---

<a id="walk"></a>

### `walk`

`function` | [src/pv_inline.c:1223](../../src/pv_inline.c#L1223)

```c
* far on this walk (they are all inside this element). */ /* The innermo...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `element` | `they are all inside this` |  |  |

**Returns:** `* far on this`

*Calls:* [`fx_grid_area_rect`](src.flex_layout.c.md#fx_grid_area_rect), [`fx_grid_areas_parse`](src.flex_layout.c.md#fx_grid_areas_parse), [`cell_span_attr`](src.page_view_internal.h.md#cell_span_attr), [`table_cell_pos`](src.page_view_internal.h.md#table_cell_pos)

---

<a id="float"></a>

### `float`

`function` | [src/pv_inline.c:1369](../../src/pv_inline.c#L1369)

```c
* genuinely nested float (oid != id) takes the deferred-column path. */ if (cont->float_oid =...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `oid` |  | `id` |  |

**Returns:** `* genuinely nested`

---

<a id="serialize_subtree"></a>

### `serialize_subtree`

`function` | [src/pv_inline.c:1432](../../src/pv_inline.c#L1432)

```c
char *serialize_subtree(const lxb_dom_node_t *n, size_t *out_len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="collapse_ws"></a>

### `collapse_ws`

`function` | [src/pv_inline.c:1451](../../src/pv_inline.c#L1451)

```c
char *collapse_ws(const char *s, size_t n)
```

Collapses ASCII whitespace runs to a single space into a fresh buffer.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="pv_frame_marked"></a>

### `pv_frame_marked`

`function` | [src/pv_inline.c:1472](../../src/pv_inline.c#L1472)

```c
int pv_frame_marked(const lxb_dom_node_t *n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

---

<a id="parse_dim"></a>

### `parse_dim`

`function` | [src/pv_inline.c:1481](../../src/pv_inline.c#L1481)

```c
int parse_dim(const lxb_char_t *s, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `lxb_char_t *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/pv_inline.c:6](../../src/pv_inline.c#L6)

```c
#define _POSIX_C_SOURCE
```

---
