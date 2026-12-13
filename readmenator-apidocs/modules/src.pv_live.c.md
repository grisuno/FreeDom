# `src/pv_live.c`

> Source: [src/pv_live.c:1](../../src/pv_live.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`pv_build_live`](#pv_build_live), [`url`](#url), [`inside`](#inside), [`control`](#control), [`px`](#px), [`band`](#band), [`height`](#height), [`it`](#it), [`downstream`](#downstream), [`block_id`](#block_id), [`URL`](#url), [`content`](#content), [`block`](#block), [`flow`](#flow), [`engine`](#engine), [`line`](#line)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_live_c__pv_build_live(["pv_build_live"])
    n_include_util_h__mem_contains_ci["util.mem_contains_ci"]
    n_src_css_chain_c__cch_element_style["css_chain.cch_element_style"]
    n_src_css_chain_c__cch_pseudo_style["css_chain.cch_pseudo_style"]
    n_src_page_view_c__node_table_role["page_view.node_table_role"]
    n_src_page_view_c__pv_add_box_def["page_view.pv_add_box_def"]
    n_src_page_view_c__pv_add_cont_def["page_view.pv_add_cont_def"]
    n_src_page_view_c__pv_append["page_view.pv_append"]
    n_src_page_view_c__pv_append_image["page_view.pv_append_image"]
    n_src_page_view_c__pv_append_input["page_view.pv_append_input"]
    n_src_page_view_c__pv_append_svg["page_view.pv_append_svg"]
    n_src_page_view_c__pv_append_video["page_view.pv_append_video"]
    n_src_page_view_internal_h__acquire_page_sheet["page_view_internal.acquire_page_sheet"]
    n_src_page_view_internal_h__annotate_flow_run["page_view_internal.annotate_flow_run"]
    n_src_page_view_internal_h__annotate_replaced_run["page_view_internal.annotate_replaced_run"]
    n_src_page_view_internal_h__append_hidden_controls["page_view_internal.append_hidden_controls"]
    n_src_page_view_internal_h__apply_css_replaced_size["page_view_internal.apply_css_replaced_size"]
    n_src_page_view_internal_h__attr_dup["page_view_internal.attr_dup"]
    n_src_page_view_internal_h__bg_from_inline["page_view_internal.bg_from_inline"]
    n_src_page_view_internal_h__box_reg_free["page_view_internal.box_reg_free"]
    n_src_page_view_internal_h__box_reg_id_ex["page_view_internal.box_reg_id_ex"]
    n_src_page_view_internal_h__cached_element_style_ref["page_view_internal.cached_element_style_ref"]
    n_src_page_view_internal_h__cell_has_nested_table["page_view_internal.cell_has_nested_table"]
    n_src_page_view_internal_h__cell_is_grid_item["page_view_internal.cell_is_grid_item"]
    n_src_page_view_internal_h__collapse_ws["page_view_internal.collapse_ws"]
    n_src_pv_live_c__pv_build_live -.-> n_include_util_h__mem_contains_ci
    n_src_pv_live_c__pv_build_live -.-> n_src_css_chain_c__cch_element_style
    n_src_pv_live_c__pv_build_live -.-> n_src_css_chain_c__cch_pseudo_style
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_c__node_table_role
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_c__pv_add_box_def
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_c__pv_add_cont_def
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_c__pv_append
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_c__pv_append_image
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_c__pv_append_input
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_c__pv_append_svg
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_c__pv_append_video
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_internal_h__acquire_page_sheet
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_internal_h__annotate_flow_run
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_internal_h__annotate_replaced_run
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_internal_h__append_hidden_controls
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_internal_h__apply_css_replaced_size
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_internal_h__attr_dup
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_internal_h__bg_from_inline
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_internal_h__box_reg_free
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_internal_h__box_reg_id_ex
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_internal_h__cached_element_style_ref
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_internal_h__cell_has_nested_table
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_internal_h__cell_is_grid_item
    n_src_pv_live_c__pv_build_live -.-> n_src_page_view_internal_h__collapse_ws
```

## Functions

<a id="pv_build_live"></a>

### `pv_build_live`

`function` | [src/pv_live.c:10](../../src/pv_live.c#L10)

```c
pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader, int prefers_dark, const char *extern_css, size_t extern_len, int viewport_w, shc_cache *sheets, pv_cq_src *cq, const pv_node_ids *ids, pv_view **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `js_enabled` | `int` |  |  |
| `reader` | `int` |  |  |
| `prefers_dark` | `int` |  |  |
| `extern_css` | `char *` |  |  |
| `extern_len` | `size_t` |  |  |
| `viewport_w` | `int` |  |  |
| `sheets` | `shc_cache *` |  |  |
| `cq` | `pv_cq_src *` |  |  |
| `ids` | `pv_node_ids *` |  |  |
| `out` | `pv_view **` |  |  |

**Returns:** `pv_status`

*Calls:* [`mem_contains_ci`](include.util.h.md#mem_contains_ci), [`cch_element_style`](src.css_chain.c.md#cch_element_style), [`cch_pseudo_style`](src.css_chain.c.md#cch_pseudo_style), [`node_table_role`](src.page_view.c.md#node_table_role), [`pv_add_box_def`](src.page_view.c.md#pv_add_box_def), [`pv_add_cont_def`](src.page_view.c.md#pv_add_cont_def), [`pv_append`](src.page_view.c.md#pv_append), [`pv_append_image`](src.page_view.c.md#pv_append_image), [`pv_append_input`](src.page_view.c.md#pv_append_input), [`pv_append_svg`](src.page_view.c.md#pv_append_svg), [`pv_append_video`](src.page_view.c.md#pv_append_video), [`acquire_page_sheet`](src.page_view_internal.h.md#acquire_page_sheet) and 120 more

*Called by:* [`pv_build_cq`](src.page_view.c.md#pv_build_cq), [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="url"></a>

### `url`

`function` | [src/pv_live.c:35](../../src/pv_live.c#L35)

```c
* fetches and drops url()/@-rules). A NULL sheet is treated as empty by the css * module, so OOM here degrades to "no author CSS", not a failure. */ shc_sheet *sheet_ref = acquire_page_sheet(root, ext
```

**Returns:** `* fetches and drops`

---

<a id="inside"></a>

### `inside`

`function` | [src/pv_live.c:126](../../src/pv_live.c#L126)

```c
* page inside (the top one collapses with the first child's margin), so a * margin-only body stays box-less. */ pv_root_insets(body_cs, v->root_m);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `margin` | `the top one collapses with the first child's` |  |  |

**Returns:** `* page`

---

<a id="control"></a>

### `control`

`function` | [src/pv_live.c:449](../../src/pv_live.c#L449)

```c
* caret_color tints the caret of the focused control (2026-07-10). */ pv_set_text_ext(v, &ctl_ext);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `2026-07-10` |  |  |  |

**Returns:** `* caret_color tints the caret of the focused`

---

<a id="px"></a>

### `px`

`function` | [src/pv_live.c:638](../../src/pv_live.c#L638)

```c
* the viewBox extent for intrinsic px (slashdot social-icon balloon). */ if (iw <...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `balloon` | `slashdot social-icon` |  |  |

**Returns:** `* the viewBox extent for intrinsic`

*Calls:* [`nearest_ancestor_content_width`](src.page_view_internal.h.md#nearest_ancestor_content_width)

---

<a id="band"></a>

### `band`

`function` | [src/pv_live.c:699](../../src/pv_live.c#L699)

```c
* run: without its float annotation it cut the band (the icon row of a * `float:right` social list became one float of text plus loose icons). */ pv_set_float(v, svg_cont.float_side, svg_cont.float_id
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `icons` | `` the icon row of a * `float:right` social list became one float of text plus loose `` |  |  |

**Returns:** `* run: without its float annotation it cut the`

---

<a id="height"></a>

### `height`

`function` | [src/pv_live.c:727](../../src/pv_live.c#L727)

```c
* times its height (jkanime's donghuas/ovas panes). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `panes` | `jkanime's donghuas/ovas` |  |  |

**Returns:** `* times its`

---

<a id="it"></a>

### `it`

`function` | [src/pv_live.c:768](../../src/pv_live.c#L768)

```c
* pipeline never fetches it (render_doc/the painter look the frame up). */ int fr = snprintf(frame_src, sizeof frame_src, PV_FRAME_SCHEME "%.*s", (int)(sl < PV_FRAME_URL_MAX ? sl : PV_FRAME_URL_MAX),
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `up` | `render_doc/the painter look the frame` |  |  |

**Returns:** `* pipeline never fetches`

---

<a id="downstream"></a>

### `downstream`

`function` | [src/pv_live.c:800](../../src/pv_live.c#L800)

```c
* downstream (rp_evaluate rejects it). A bare <img> * with nothing to show keeps the old skip. */ const css_style *bcs = cached_element_style_ref(el, sheet, &cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `rp_evaluate rejects` |  |  |

**Returns:** `*`

---

<a id="block_id"></a>

### `block_id`

`function` | [src/pv_live.c:907](../../src/pv_live.c#L907)

```c
* box block_id (spec/float.md §7d, slashdot rail): without an * anchor the layout layer cannot position it and it falls * into flow as a full-width row. Gated on img_oof, so every * in-flow image keep
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `spec/float.md §7` |  |  |
| `rail` | `slashdot` |  |  |

**Returns:** `without an * anchor the layout layer cannot position it and it falls * into flow as a full-width row. Gated on img_oof, so every * in-flow image keep`

---

<a id="url"></a>

### `URL`

`function` | [src/pv_live.c:1048](../../src/pv_live.c#L1048)

```c
* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);
```

**Returns:** `* path resolves it against the page`

---

<a id="content"></a>

### `content`

`function` | [src/pv_live.c:1117](../../src/pv_live.c#L1117)

```c
* gate is the SAME as for elements with content (is_block_like + * css_has_boxdeco): whether a box exists is decided by style, not * by content (CSS semantics). */ const css_style *ecs = cached_elemen
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css_has_boxdeco` | `is_block_like + *` |  |  |

**Returns:** `whether a box exists is decided by style, not * by content (CSS semantics). */ const css_style *ecs`

---

<a id="block"></a>

### `block`

`function` | [src/pv_live.c:1334](../../src/pv_live.c#L1334)

```c
* block (Gecko): it never resolves as its own block here. */ int opens_line = block != n && (pending_break || block != prev_block);
```

**Returns:** `it never resolves as its own block here. */ int opens_line`

---

<a id="flow"></a>

### `flow`

`function` | [src/pv_live.c:1567](../../src/pv_live.c#L1567)

```c
* it is removed from flow (CSS 2.1 9.7), so neither a block change nor * a pending break may flush the band through it. Subtree-wide: the run * may sit deep inside an undecorated abspos wrapper, where
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` |  |  |  |

**Returns:** `* it is removed from`

---

<a id="engine"></a>

### `engine`

`function` | [src/pv_live.c:1698](../../src/pv_live.c#L1698)

```c
* layout engine (contiguous item gather) drops every cell onto its own row and * a 2-col...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `gather` | `contiguous item` |  |  |

**Returns:** `* layout`

*Calls:* [`parent_is_table_internal`](src.page_view_internal.h.md#parent_is_table_internal)

---

<a id="line"></a>

### `line`

`function` | [src/pv_live.c:1707](../../src/pv_live.c#L1707)

```c
* to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `runs` | `Wikipedia: 412 such` | `~11000px of blank page` |  |

**Returns:** `* to paint an empty`

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/pv_live.c:5](../../src/pv_live.c#L5)

```c
#define _POSIX_C_SOURCE
```

---
