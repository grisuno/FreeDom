# `src/pv_live.c`

> Source: [src/pv_live.c:1](../../src/pv_live.c#L1) | language `c` | coverage 15.0% | [API index](../index.md)

## Contents

- **Structs:** [`oof_line`](#oof_line)
- **Functions:** [`pv_build_live`](#pv_build_live), [`url`](#url), [`inside`](#inside), [`control`](#control), [`px`](#px), [`height`](#height), [`it`](#it), [`downstream`](#downstream), [`block_id`](#block_id), [`URL`](#url), [`content`](#content), [`block`](#block), [`would`](#would), [`flow`](#flow), [`engine`](#engine), [`line`](#line)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class oof_line
    <<struct>> oof_line
    class oof_line_pending
    <<type_alias>> oof_line_pending
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_live_c__pv_build_live(["pv_build_live"])
    n_include_flat_tree_h__ft_project["flat_tree.ft_project"]
    n_include_flat_tree_h__ft_restore["flat_tree.ft_restore"]
    n_src_pv_live_c__px(["px"])
    n_src_page_view_internal_h__nearest_ancestor_content_width["page_view_internal.nearest_ancestor_content_width"]
    n_src_pv_live_c__engine(["engine"])
    n_src_page_view_internal_h__parent_is_table_internal["page_view_internal.parent_is_table_internal"]
    n_src_pv_live_c__pv_build_live -.-> n_include_flat_tree_h__ft_project
    n_src_pv_live_c__pv_build_live -.-> n_include_flat_tree_h__ft_restore
    n_src_pv_live_c__px -.-> n_src_page_view_internal_h__nearest_ancestor_content_width
    n_src_pv_live_c__engine -.-> n_src_page_view_internal_h__parent_is_table_internal
```

## Structs

<a id="oof_line"></a>

### `oof_line`

`struct` `const` | [src/pv_live.c:14](../../src/pv_live.c#L14)

```c
typedef struct oof_line { int in, pending; const lxb_dom_node_t *block; } oof_line;
```

The line state of the flow while an out-of-flow region is walked: the region takes no part in the line it sits in nor in the break that line owes (CSS 2.1 9.7), so both come back after it.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`pending`](#oof_line-pending) | type_alias | The line state of the flow while an out-of-flow region is walked: the region takes no part in the line it sits in nor in the break that line owes (CSS 2.1... |

<a id="oof_line-pending"></a>

#### `oof_line.pending`

`type_alias` `const` | [src/pv_live.c:14](../../src/pv_live.c#L14)

```c
typedef struct oof_line { int in, pending;
```

The line state of the flow while an out-of-flow region is walked: the region takes no part in the line it sits in nor in the break that line owes (CSS 2.1 9.7), so both come back after it.

---

## Functions

<a id="pv_build_live"></a>

### `pv_build_live`

`function` | [src/pv_live.c:31](../../src/pv_live.c#L31)

```c
pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader, int prefers_dark, const char *extern_css, size_t extern_len, int viewport_w, shc_cache *sheets, pv_cq_src *cq, const pv_node_ids *ids, pv_view **out)
```

The view is the flat tree's (spec/flat_tree.md): composed for the walk, taken apart after it.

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

*Calls:* [`ft_project`](include.flat_tree.h.md#ft_project), [`ft_restore`](include.flat_tree.h.md#ft_restore)

*Called by:* [`pv_build_cq`](src.page_view.c.md#pv_build_cq), [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="url"></a>

### `url`

`function` | [src/pv_live.c:67](../../src/pv_live.c#L67)

```c
* fetches and drops url()/@-rules). A NULL sheet is treated as empty by the css * module, so OOM here degrades to "no author CSS", not a failure. */ shc_sheet *sheet_ref = acquire_page_sheet(root, ext
```

**Returns:** `* fetches and drops`

---

<a id="inside"></a>

### `inside`

`function` | [src/pv_live.c:159](../../src/pv_live.c#L159)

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

`function` | [src/pv_live.c:483](../../src/pv_live.c#L483)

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

`function` | [src/pv_live.c:692](../../src/pv_live.c#L692)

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

<a id="height"></a>

### `height`

`function` | [src/pv_live.c:778](../../src/pv_live.c#L778)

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

`function` | [src/pv_live.c:819](../../src/pv_live.c#L819)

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

`function` | [src/pv_live.c:851](../../src/pv_live.c#L851)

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

`function` | [src/pv_live.c:964](../../src/pv_live.c#L964)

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

`function` | [src/pv_live.c:1107](../../src/pv_live.c#L1107)

```c
* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);
```

**Returns:** `* path resolves it against the page`

---

<a id="content"></a>

### `content`

`function` | [src/pv_live.c:1177](../../src/pv_live.c#L1177)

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

`function` | [src/pv_live.c:1410](../../src/pv_live.c#L1410)

```c
* block (Gecko): it never resolves as its own block here. */ if (!br_oof) (void)oof_line_step(&oofl, 0, &pending_break, &prev_block);
```

**Returns:** `it never resolves as its own block here. */ if (!br_oof) (void)oof_line_step(&oofl, 0, &pending_break, &prev_block)`

---

<a id="would"></a>

### `would`

`function` | [src/pv_live.c:1587](../../src/pv_live.c#L1587)

```c
* one its text would (bg), like the element's own text. */ pv_set_bgcolor(v, bg);
```

**Returns:** `* one its text`

---

<a id="flow"></a>

### `flow`

`function` | [src/pv_live.c:1634](../../src/pv_live.c#L1634)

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

`function` | [src/pv_live.c:1767](../../src/pv_live.c#L1767)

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

`function` | [src/pv_live.c:1776](../../src/pv_live.c#L1776)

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
