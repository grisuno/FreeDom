# `gui/bui_bfc.c`

> Source: [gui/bui_bfc.c:1](../../gui/bui_bfc.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`blank_gap_run`](#blank_gap_run), [`float_gap_end`](#float_gap_end), [`float_founder_box`](#float_founder_box), [`window_view`](#window_view), [`window_view_free`](#window_view_free), [`layout_bfc`](#layout_bfc), [`float_beside_line`](#float_beside_line), [`float_place_whole`](#float_place_whole), [`flow_line_atom`](#flow_line_atom), [`place_line_atom`](#place_line_atom)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_bfc_c__float_gap_end(["float_gap_end"])
    n_gui_bui_bfc_c__blank_gap_run(["blank_gap_run"])
    n_gui_bui_bfc_c__layout_bfc(["layout_bfc"])
    n_gui_bui_bfc_c__window_view(["window_view"])
    n_gui_bui_bfc_c__window_view_free(["window_view_free"])
    n_gui_bui_bfc_c__float_place_whole(["float_place_whole"])
    n_gui_bui_bfc_c__float_founder_box(["float_founder_box"])
    n_gui_bui_bfc_c__flow_line_atom(["flow_line_atom"])
    n_gui_bui_shared_h__block_leaves_flow["bui_shared.block_leaves_flow"]
    n_gui_bui_shared_h__box_path_has["bui_shared.box_path_has"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_gui_bui_shared_h__layout_doc["bui_shared.layout_doc"]
    n_gui_bui_shared_h__rc_free["bui_shared.rc_free"]
    n_gui_bui_bfc_c__float_beside_line(["float_beside_line"])
    n_gui_bui_shared_h__layout_float_band["bui_shared.layout_float_band"]
    n_gui_bui_shared_h__oof_static_shift["bui_shared.oof_static_shift"]
    n_gui_bui_shared_h__rc_box_context["bui_shared.rc_box_context"]
    n_gui_bui_shared_h__defer_col_shrink_w["bui_shared.defer_col_shrink_w"]
    n_gui_bui_shared_h__defer_key_block["bui_shared.defer_key_block"]
    n_gui_bui_shared_h__float_declared_w["bui_shared.float_declared_w"]
    n_gui_bui_shared_h__float_founder_edges["bui_shared.float_founder_edges"]
    n_gui_bui_shared_h__flush_line["bui_shared.flush_line"]
    n_gui_bui_bfc_c__float_gap_end --> n_gui_bui_bfc_c__blank_gap_run
    n_gui_bui_bfc_c__layout_bfc --> n_gui_bui_bfc_c__window_view
    n_gui_bui_bfc_c__layout_bfc --> n_gui_bui_bfc_c__window_view_free
    n_gui_bui_bfc_c__float_place_whole --> n_gui_bui_bfc_c__blank_gap_run
    n_gui_bui_bfc_c__float_place_whole --> n_gui_bui_bfc_c__float_founder_box
    n_gui_bui_bfc_c__float_place_whole --> n_gui_bui_bfc_c__layout_bfc
    n_gui_bui_bfc_c__flow_line_atom --> n_gui_bui_bfc_c__layout_bfc
    n_gui_bui_bfc_c__float_gap_end -.-> n_gui_bui_shared_h__block_leaves_flow
    n_gui_bui_bfc_c__float_gap_end -.-> n_gui_bui_shared_h__box_path_has
    n_gui_bui_bfc_c__float_founder_box -.-> n_gui_bui_shared_h__block_leaves_flow
    n_gui_bui_bfc_c__float_founder_box -.-> n_gui_bui_shared_h__box_path_has
    n_gui_bui_bfc_c__window_view -.-> n_src_wamr_glue_c__memcpy
    n_gui_bui_bfc_c__layout_bfc -.-> n_gui_bui_shared_h__layout_doc
    n_gui_bui_bfc_c__layout_bfc -.-> n_gui_bui_shared_h__rc_free
    n_gui_bui_bfc_c__layout_bfc -.-> n_src_wamr_glue_c__memcpy
    n_gui_bui_bfc_c__float_beside_line -.-> n_gui_bui_shared_h__layout_float_band
    n_gui_bui_bfc_c__float_beside_line -.-> n_gui_bui_shared_h__oof_static_shift
    n_gui_bui_bfc_c__float_beside_line -.-> n_gui_bui_shared_h__rc_box_context
    n_gui_bui_bfc_c__float_place_whole -.-> n_gui_bui_shared_h__block_leaves_flow
    n_gui_bui_bfc_c__float_place_whole -.-> n_gui_bui_shared_h__defer_col_shrink_w
    n_gui_bui_bfc_c__float_place_whole -.-> n_gui_bui_shared_h__defer_key_block
    n_gui_bui_bfc_c__float_place_whole -.-> n_gui_bui_shared_h__float_declared_w
    n_gui_bui_bfc_c__float_place_whole -.-> n_gui_bui_shared_h__float_founder_edges
    n_gui_bui_bfc_c__float_place_whole -.-> n_gui_bui_shared_h__flush_line
```

## Functions

<a id="blank_gap_run"></a>

### `blank_gap_run`

`function` | [gui/bui_bfc.c:145](../../gui/bui_bfc.c#L145)

```c
int blank_gap_run(const rd_block *b)
```

A run of collapsible white space outside any float: between two floats, or where a line would start, it makes no box (CSS 2.1 9.2.2.1, 16.6.1).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `rd_block *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`blank_gap_run`](#blank_gap_run) (gui/bui_shared.h:628).

*Called by:* [`float_gap_end`](#float_gap_end), [`float_place_whole`](#float_place_whole)

---

<a id="float_gap_end"></a>

### `float_gap_end`

`function` | [gui/bui_bfc.c:154](../../gui/bui_bfc.c#L154)

```c
size_t float_gap_end(const rd_doc *doc, size_t k)
```

One past the gap runs that start at k when another float of the same block follows them, else k.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `k` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`float_gap_end`](#float_gap_end) (gui/bui_shared.h:630).

*Calls:* [`blank_gap_run`](#blank_gap_run), [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`box_path_has`](gui.bui_shared.h.md#box_path_has)

---

<a id="float_founder_box"></a>

### `float_founder_box`

`function` | [gui/bui_bfc.c:166](../../gui/bui_bfc.c#L166)

```c
int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key)
```

The box of float `key` when [start, end) is its subtree, else -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `key` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`float_founder_box`](#float_founder_box) (gui/bui_shared.h:615).

*Calls:* [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`box_path_has`](gui.bui_shared.h.md#box_path_has)

*Called by:* [`float_place_whole`](#float_place_whole)

---

<a id="window_view"></a>

### `window_view`

`function` | [gui/bui_bfc.c:183](../../gui/bui_bfc.c#L183)

```c
browser_window *window_view(const browser_window *w)
```

A copy of the window for a layout of a part of it.

It holds the profile's key and every address the window does: free it with window_view_free, which wipes it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `browser_window *`

> **Inherited:** Documentation from [`window_view`](#window_view) (gui/bui_shared.h:637).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`layout_bfc`](#layout_bfc)

---

<a id="window_view_free"></a>

### `window_view_free`

`function` | [gui/bui_bfc.c:189](../../gui/bui_bfc.c#L189)

```c
void window_view_free(browser_window *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `browser_window *` |  |  |

*Called by:* [`layout_bfc`](#layout_bfc)

---

<a id="layout_bfc"></a>

### `layout_bfc`

`function` | [gui/bui_bfc.c:194](../../gui/bui_bfc.c#L194)

```c
double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc, size_t start, size_t end, int key, int fbx, double col_w, double top, int valign)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `key` | `int` |  |  |
| `fbx` | `int` |  |  |
| `col_w` | `double` |  |  |
| `top` | `double` |  |  |
| `valign` | `int` |  |  |

**Returns:** `double`

*Calls:* [`window_view`](#window_view), [`window_view_free`](#window_view_free), [`layout_doc`](gui.bui_shared.h.md#layout_doc), [`rc_free`](gui.bui_shared.h.md#rc_free), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`float_place_whole`](#float_place_whole), [`flow_line_atom`](#flow_line_atom)

---

<a id="float_beside_line"></a>

### `float_beside_line`

`function` | [gui/bui_bfc.c:262](../../gui/bui_bfc.c#L262)

```c
int float_beside_line(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double content_w, const rd_doc *doc, size_t start, size_t end, int band_box)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `content_w` | `double` |  |  |
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `band_box` | `int` |  |  |

**Returns:** `int`

*Calls:* [`layout_float_band`](gui.bui_shared.h.md#layout_float_band), [`oof_static_shift`](gui.bui_shared.h.md#oof_static_shift), [`rc_box_context`](gui.bui_shared.h.md#rc_box_context)

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="float_place_whole"></a>

### `float_place_whole`

`function` | [gui/bui_bfc.c:324](../../gui/bui_bfc.c#L324)

```c
size_t float_place_whole(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double content_w, const rd_doc *doc, size_t i, size_t j)
```

Places the float that starts at run i and holds floats of its own (an infobox, a panel of columns) by the float rules of CSS 2.1 9.5.1, its content laid out as one formatting context, and leaves the flow where it was.

One past its runs, or i when this is not such a float or part of it is elsewhere in the page.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `content_w` | `double` |  |  |
| `doc` | `rd_doc *` |  |  |
| `i` | `size_t` |  |  |
| `j` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`float_place_whole`](#float_place_whole) (gui/bui_shared.h:655).

*Calls:* [`blank_gap_run`](#blank_gap_run), [`float_founder_box`](#float_founder_box), [`layout_bfc`](#layout_bfc), [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`defer_col_shrink_w`](gui.bui_shared.h.md#defer_col_shrink_w), [`defer_key_block`](gui.bui_shared.h.md#defer_key_block), [`float_declared_w`](gui.bui_shared.h.md#float_declared_w), [`float_founder_edges`](gui.bui_shared.h.md#float_founder_edges), [`flush_line`](gui.bui_shared.h.md#flush_line), [`oof_static_shift`](gui.bui_shared.h.md#oof_static_shift), [`rc_box_context`](gui.bui_shared.h.md#rc_box_context), [`rc_float_band`](gui.bui_shared.h.md#rc_float_band) and 3 more

---

<a id="flow_line_atom"></a>

### `flow_line_atom`

`function` | [gui/bui_bfc.c:456](../../gui/bui_bfc.c#L456)

```c
size_t flow_line_atom(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double content_w, const rd_doc *doc, size_t i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `content_w` | `double` |  |  |
| `doc` | `rd_doc *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `size_t`

*Calls:* [`layout_bfc`](#layout_bfc), [`atom_edges`](gui.bui_shared.h.md#atom_edges), [`atom_outer_width`](gui.bui_shared.h.md#atom_outer_width), [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px), [`box_path_has`](gui.bui_shared.h.md#box_path_has), [`box_shrink_width`](gui.bui_shared.h.md#box_shrink_width), [`def_declared_width`](gui.bui_shared.h.md#def_declared_width), [`flush_line`](gui.bui_shared.h.md#flush_line), [`line_limit`](gui.bui_shared.h.md#line_limit), [`open_line`](gui.bui_shared.h.md#open_line), [`rc_add_frag`](gui.bui_shared.h.md#rc_add_frag) and 3 more

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="place_line_atom"></a>

### `place_line_atom`

`function` | [gui/bui_bfc.c:559](../../gui/bui_bfc.c#L559)

```c
void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row)
```

Moves such an atom from 0,0 to its place on the line that closes as row host_row (1-based).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `ib` | `rc_ibox *` |  |  |
| `x` | `double` |  |  |
| `baseline_y` | `double` |  |  |
| `host_row` | `int` |  |  |

> **Inherited:** Documentation from [`place_line_atom`](#place_line_atom) (gui/bui_shared.h:647).

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_bfc.c:7](../../gui/bui_bfc.c#L7)

```c
#define _GNU_SOURCE
```

---
