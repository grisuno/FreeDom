# `gui/bui_boxes.c`

> Source: [gui/bui_boxes.c:1](../../gui/bui_boxes.c#L1) | language `c` | coverage 21.1% | [API index](../index.md)

## Contents

- **Functions:** [`box_line_visible`](#box_line_visible), [`close_top_box`](#close_top_box), [`wins`](#wins), [`rc_box_context`](#rc_box_context), [`children`](#children), [`behind`](#behind), [`column`](#column), [`box_path_has`](#box_path_has), [`columns`](#columns), [`float_item_stop`](#float_item_stop), [`nested_stop`](#nested_stop), [`box_shrink_width`](#box_shrink_width), [`reconcile_boxes_below`](#reconcile_boxes_below), [`picture`](#picture), [`treatment`](#treatment), [`it`](#it), [`reconcile_boxes`](#reconcile_boxes)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_boxes_c__float_item_stop(["float_item_stop"])
    n_gui_bui_boxes_c__box_path_has(["box_path_has"])
    n_gui_bui_boxes_c__nested_stop(["nested_stop"])
    n_gui_bui_boxes_c__box_shrink_width(["box_shrink_width"])
    n_gui_bui_boxes_c__reconcile_boxes_below(["reconcile_boxes_below"])
    n_gui_bui_boxes_c__close_top_box(["close_top_box"])
    n_gui_bui_boxes_c__rc_box_context(["rc_box_context"])
    n_gui_bui_boxes_c__reconcile_boxes(["reconcile_boxes"])
    n_gui_bui_shared_h__clamp_lines["bui_shared.clamp_lines"]
    n_gui_bui_shared_h__flush_line["bui_shared.flush_line"]
    n_src_block_flow_c__bf_collapse["block_flow.bf_collapse"]
    n_gui_bui_boxes_c__children(["children"])
    n_gui_bui_shared_h__box_edge_px["bui_shared.box_edge_px"]
    n_gui_bui_shared_h__box_pad_px["bui_shared.box_pad_px"]
    n_gui_bui_shared_h__def_declared_width["bui_shared.def_declared_width"]
    n_gui_bui_shared_h__def_width_cap["bui_shared.def_width_cap"]
    n_gui_bui_shared_h__rc_add_box["bui_shared.rc_add_box"]
    n_gui_bui_shared_h__rc_box_copy_decoration["bui_shared.rc_box_copy_decoration"]
    n_src_box_style_c__bx_content_clipped["box_style.bx_content_clipped"]
    n_src_box_style_c__bx_place_ex["box_style.bx_place_ex"]
    n_src_flex_layout_c__fx_multicol_used["flex_layout.fx_multicol_used"]
    n_gui_bui_boxes_c__column(["column"])
    n_src_flex_layout_c__fx_multicol_balance["flex_layout.fx_multicol_balance"]
    n_gui_bui_boxes_c__columns(["columns"])
    n_gui_bui_shared_h__deepest_open_on_path["bui_shared.deepest_open_on_path"]
    n_gui_bui_boxes_c__float_item_stop --> n_gui_bui_boxes_c__box_path_has
    n_gui_bui_boxes_c__nested_stop --> n_gui_bui_boxes_c__box_path_has
    n_gui_bui_boxes_c__box_shrink_width --> n_gui_bui_boxes_c__box_path_has
    n_gui_bui_boxes_c__reconcile_boxes_below --> n_gui_bui_boxes_c__box_shrink_width
    n_gui_bui_boxes_c__reconcile_boxes_below --> n_gui_bui_boxes_c__close_top_box
    n_gui_bui_boxes_c__reconcile_boxes_below --> n_gui_bui_boxes_c__rc_box_context
    n_gui_bui_boxes_c__reconcile_boxes --> n_gui_bui_boxes_c__reconcile_boxes_below
    n_gui_bui_boxes_c__close_top_box -.-> n_gui_bui_shared_h__clamp_lines
    n_gui_bui_boxes_c__close_top_box -.-> n_gui_bui_shared_h__flush_line
    n_gui_bui_boxes_c__close_top_box -.-> n_src_block_flow_c__bf_collapse
    n_gui_bui_boxes_c__children -.-> n_gui_bui_shared_h__box_edge_px
    n_gui_bui_boxes_c__children -.-> n_gui_bui_shared_h__box_pad_px
    n_gui_bui_boxes_c__children -.-> n_gui_bui_shared_h__def_declared_width
    n_gui_bui_boxes_c__children -.-> n_gui_bui_shared_h__def_width_cap
    n_gui_bui_boxes_c__children -.-> n_gui_bui_shared_h__flush_line
    n_gui_bui_boxes_c__children -.-> n_gui_bui_shared_h__rc_add_box
    n_gui_bui_boxes_c__children -.-> n_gui_bui_shared_h__rc_box_copy_decoration
    n_gui_bui_boxes_c__children -.-> n_src_block_flow_c__bf_collapse
    n_gui_bui_boxes_c__children -.-> n_src_box_style_c__bx_content_clipped
    n_gui_bui_boxes_c__children -.-> n_src_box_style_c__bx_place_ex
    n_gui_bui_boxes_c__children -.-> n_src_flex_layout_c__fx_multicol_used
    n_gui_bui_boxes_c__column -.-> n_src_flex_layout_c__fx_multicol_balance
    n_gui_bui_boxes_c__columns -.-> n_gui_bui_shared_h__deepest_open_on_path
    n_gui_bui_boxes_c__nested_stop -.-> n_gui_bui_shared_h__deepest_open_on_path
```

## Functions

<a id="box_line_visible"></a>

### `box_line_visible`

`function` | [gui/bui_boxes.c:13](../../gui/bui_boxes.c#L13)

```c
int box_line_visible(int style)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `style` | `int` |  |  |

**Returns:** `int`

---

<a id="close_top_box"></a>

### `close_top_box`

`function` | [gui/bui_boxes.c:69](../../gui/bui_boxes.c#L69)

```c
void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |

*Calls:* [`clamp_lines`](gui.bui_shared.h.md#clamp_lines), [`flush_line`](gui.bui_shared.h.md#flush_line), [`bf_collapse`](src.block_flow.c.md#bf_collapse)

*Called by:* [`reconcile_boxes_below`](#reconcile_boxes_below)

---

<a id="wins"></a>

### `wins`

`function` | [gui/bui_boxes.c:115](../../gui/bui_boxes.c#L115)

```c
* content taller than the ratio still wins (min-height:auto). */ if (bx->aspect_num > 0 &...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `auto` | `min-height:` |  |  |

**Returns:** `* content taller than the ratio still`

---

<a id="rc_box_context"></a>

### `rc_box_context`

`function` | [gui/bui_boxes.c:227](../../gui/bui_boxes.c#L227)

```c
void rc_box_context(const rc_state *s, double content_w, double *ctx_left, double *ctx_w)
```

Content rect (left, width) the current run/box is laid out in: the innermost open box's, or the page content box when no box is open (default flat flow).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `content_w` | `double` |  |  |
| `ctx_left` | `double *` |  |  |
| `ctx_w` | `double *` |  |  |

*Called by:* [`reconcile_boxes_below`](#reconcile_boxes_below)

---

<a id="children"></a>

### `children`

`function` | [gui/bui_boxes.c:271](../../gui/bui_boxes.c#L271)

```c
* own content rect onto the stack so its children (text or nested boxes) place inside * it. At t...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `text or nested` |  |  |

**Returns:** `* own content rect onto the stack so its`

*Calls:* [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px), [`def_declared_width`](gui.bui_shared.h.md#def_declared_width), [`def_width_cap`](gui.bui_shared.h.md#def_width_cap), [`flush_line`](gui.bui_shared.h.md#flush_line), [`rc_add_box`](gui.bui_shared.h.md#rc_add_box), [`rc_box_copy_decoration`](gui.bui_shared.h.md#rc_box_copy_decoration), [`bf_collapse`](src.block_flow.c.md#bf_collapse), [`bx_content_clipped`](src.box_style.c.md#bx_content_clipped), [`bx_place_ex`](src.box_style.c.md#bx_place_ex), [`fx_multicol_used`](src.flex_layout.c.md#fx_multicol_used)

*Called by:* [`BT_MAUTO_RIGHT`](include.box_tree.h.md#bt_mauto_right)

---

<a id="behind"></a>

### `behind`

`function` | [gui/bui_boxes.c:280](../../gui/bui_boxes.c#L280)

```c
* previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade, * never a theme constant. The old code used th->paragraph_gap as a floor here, * which gave a <div> the vertical rhythm
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` |  |  |  |

**Returns:** `* previous block left`

---

<a id="column"></a>

### `column`

`function` | [gui/bui_boxes.c:522](../../gui/bui_boxes.c#L522)

```c
* * Returns the height of the tallest column (0 when there is nothing to fragment). */ static do...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fragment` | `0 when there is nothing to` |  |  |

**Returns:** `* * Returns the height of the tallest`

*Calls:* [`fx_multicol_balance`](src.flex_layout.c.md#fx_multicol_balance)

---

<a id="box_path_has"></a>

### `box_path_has`

`function` | [gui/bui_boxes.c:616](../../gui/bui_boxes.c#L616)

```c
int box_path_has(const rd_doc *doc, int block_id, int want)
```

True iff box `want` is on the box path of block_id (self or ancestor).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `block_id` | `int` |  |  |
| `want` | `int` |  |  |

**Returns:** `int`

*Called by:* [`box_shrink_width`](#box_shrink_width), [`float_item_stop`](#float_item_stop), [`nested_stop`](#nested_stop)

---

<a id="columns"></a>

### `columns`

`function` | [gui/bui_boxes.c:630](../../gui/bui_boxes.c#L630)

```c
* each card made 1080px columns (huggingface, github). */ int deepest_open_on_path(const rc_state...
```

**Returns:** `* each card made 1080px`

*Calls:* [`deepest_open_on_path`](gui.bui_shared.h.md#deepest_open_on_path)

*Called by:* [`BT_MAUTO_RIGHT`](include.box_tree.h.md#bt_mauto_right)

---

<a id="float_item_stop"></a>

### `float_item_stop`

`function` | [gui/bui_boxes.c:647](../../gui/bui_boxes.c#L647)

```c
int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)
```

The cut for a NESTED float's column inside a multi-float band: the outermost founder's box (and everything above it) is the context the band already placed this column in, so it is not reopened inside the column at the column's own width -- `.nav-user{float:right; width:30%}` holding `ul{float:right;width:50%}` opened the 30% box again inside the 50% column and laid the list out 44px wide.

The caller's stop wins when it is deeper.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `bk` | `rd_block *` |  |  |
| `founder_key` | `int` |  |  |
| `base_stop` | `int` |  |  |

**Returns:** `int`

*Calls:* [`box_path_has`](#box_path_has)

---

<a id="nested_stop"></a>

### `nested_stop`

`function` | [gui/bui_boxes.c:666](../../gui/bui_boxes.c#L666)

```c
int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)
```

The cut for a nested flow's reconcile: the caller's stop box, or -- when the enclosing state already holds a DEEPER box of this run's path -- that one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `outer` | `rc_state *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `block_id` | `int` |  |  |
| `stop_at` | `int` |  |  |

**Returns:** `int`

*Calls:* [`box_path_has`](#box_path_has), [`deepest_open_on_path`](gui.bui_shared.h.md#deepest_open_on_path)

---

<a id="box_shrink_width"></a>

### `box_shrink_width`

`function` | [gui/bui_boxes.c:738](../../gui/bui_boxes.c#L738)

```c
double box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t start, int box_id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `box_id` | `int` |  |  |

**Returns:** `double`

*Calls:* [`box_path_has`](#box_path_has), [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px), [`measure_item_content_w`](gui.bui_shared.h.md#measure_item_content_w), [`nested_cont_basis`](gui.bui_shared.h.md#nested_cont_basis)

*Called by:* [`reconcile_boxes_below`](#reconcile_boxes_below)

---

<a id="reconcile_boxes_below"></a>

### `reconcile_boxes_below`

`function` | [gui/bui_boxes.c:847](../../gui/bui_boxes.c#L847)

```c
void reconcile_boxes_below(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, double content_w, int block_id, size_t run_i, int stop_at)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `content_w` | `double` |  |  |
| `block_id` | `int` |  |  |
| `run_i` | `size_t` |  |  |
| `stop_at` | `int` |  |  |

*Calls:* [`box_shrink_width`](#box_shrink_width), [`close_top_box`](#close_top_box), [`rc_box_context`](#rc_box_context), [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px), [`def_declared_width`](gui.bui_shared.h.md#def_declared_width), [`empty_atom_continues_line`](gui.bui_shared.h.md#empty_atom_continues_line), [`open_line`](gui.bui_shared.h.md#open_line), [`text_atom_continues_line`](gui.bui_shared.h.md#text_atom_continues_line)

*Called by:* [`reconcile_boxes`](#reconcile_boxes)

---

<a id="picture"></a>

### `picture`

`function` | [gui/bui_boxes.c:854](../../gui/bui_boxes.c#L854)

```c
* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments of its border, a dot after the previous line and a bar under * the image. */ /* The
```

**Returns:** `opening it here too as an inline box * left two empty fragments of its border, a dot after the previous line and a bar under * the image. */ /* The`

---

<a id="treatment"></a>

### `treatment`

`function` | [gui/bui_boxes.c:918](../../gui/bui_boxes.c#L918)

```c
* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action button needs. A display:inline element * is inline-level wherever it sits: it never ope
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `align` | `shrink-wrapped and placed by text-` |  |  |

**Returns:** `* block`

---

<a id="it"></a>

### `it`

`function` | [gui/bui_boxes.c:993](../../gui/bui_boxes.c#L993)

```c
* sized atom with text reaches it when the flow leaves it (leave_inline_box). */ s->pen_x += ib->pad_l + (ib_empty ? ib->min_w : 0.0);
```

**Returns:** `* sized atom w`

---

<a id="reconcile_boxes"></a>

### `reconcile_boxes`

`function` | [gui/bui_boxes.c:1017](../../gui/bui_boxes.c#L1017)

```c
void reconcile_boxes(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, double content_w, int block_id, size_t run_i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `content_w` | `double` |  |  |
| `block_id` | `int` |  |  |
| `run_i` | `size_t` |  |  |

*Calls:* [`reconcile_boxes_below`](#reconcile_boxes_below), [`deepest_open_on_path`](gui.bui_shared.h.md#deepest_open_on_path)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_boxes.c:6](../../gui/bui_boxes.c#L6)

```c
#define _GNU_SOURCE
```

---
