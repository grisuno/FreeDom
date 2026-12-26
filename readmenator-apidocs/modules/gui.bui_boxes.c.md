# `gui/bui_boxes.c`

> Source: [gui/bui_boxes.c:1](../../gui/bui_boxes.c#L1) | language `c` | coverage 32.0% | [API index](../index.md)

## Contents

- **Functions:** [`box_line_visible`](#box_line_visible), [`spend_last_margin`](#spend_last_margin), [`close_top_box`](#close_top_box), [`two`](#two), [`wins`](#wins), [`rc_box_context`](#rc_box_context), [`collapse_into_parent`](#collapse_into_parent), [`children`](#children), [`behind`](#behind), [`column`](#column), [`box_path_has`](#box_path_has), [`columns`](#columns), [`float_item_stop`](#float_item_stop), [`nested_stop`](#nested_stop), [`box_shrink_width`](#box_shrink_width), [`atom_edges`](#atom_edges), [`atom_outer_width`](#atom_outer_width), [`reconcile_boxes_below`](#reconcile_boxes_below), [`picture`](#picture), [`treatment`](#treatment), [`it`](#it), [`reconcile_nested_run`](#reconcile_nested_run), [`reconcile_boxes`](#reconcile_boxes)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_boxes_c__close_top_box(["close_top_box"])
    n_gui_bui_boxes_c__collapse_into_parent(["collapse_into_parent"])
    n_gui_bui_boxes_c__spend_last_margin(["spend_last_margin"])
    n_gui_bui_boxes_c__children(["children"])
    n_gui_bui_boxes_c__float_item_stop(["float_item_stop"])
    n_gui_bui_boxes_c__box_path_has(["box_path_has"])
    n_gui_bui_boxes_c__nested_stop(["nested_stop"])
    n_gui_bui_boxes_c__box_shrink_width(["box_shrink_width"])
    n_gui_bui_boxes_c__atom_outer_width(["atom_outer_width"])
    n_gui_bui_boxes_c__atom_edges(["atom_edges"])
    n_gui_bui_boxes_c__reconcile_boxes_below(["reconcile_boxes_below"])
    n_gui_bui_boxes_c__rc_box_context(["rc_box_context"])
    n_gui_bui_boxes_c__reconcile_nested_run(["reconcile_nested_run"])
    n_gui_bui_boxes_c__reconcile_boxes(["reconcile_boxes"])
    n_gui_bui_shared_h__caption_note["bui_shared.caption_note"]
    n_gui_bui_shared_h__caption_place["bui_shared.caption_place"]
    n_gui_bui_shared_h__clamp_lines["bui_shared.clamp_lines"]
    n_gui_bui_shared_h__drop_rows_past["bui_shared.drop_rows_past"]
    n_gui_bui_shared_h__flush_line["bui_shared.flush_line"]
    n_gui_bui_shared_h__rc_float_clear["bui_shared.rc_float_clear"]
    n_src_block_flow_c__bf_collapse["block_flow.bf_collapse"]
    n_gui_bui_shared_h__box_edge_px["bui_shared.box_edge_px"]
    n_gui_bui_boxes_c__close_top_box --> n_gui_bui_boxes_c__collapse_into_parent
    n_gui_bui_boxes_c__close_top_box --> n_gui_bui_boxes_c__spend_last_margin
    n_gui_bui_boxes_c__children --> n_gui_bui_boxes_c__collapse_into_parent
    n_gui_bui_boxes_c__float_item_stop --> n_gui_bui_boxes_c__box_path_has
    n_gui_bui_boxes_c__nested_stop --> n_gui_bui_boxes_c__box_path_has
    n_gui_bui_boxes_c__box_shrink_width --> n_gui_bui_boxes_c__box_path_has
    n_gui_bui_boxes_c__atom_outer_width --> n_gui_bui_boxes_c__atom_edges
    n_gui_bui_boxes_c__atom_outer_width --> n_gui_bui_boxes_c__box_shrink_width
    n_gui_bui_boxes_c__reconcile_boxes_below --> n_gui_bui_boxes_c__atom_edges
    n_gui_bui_boxes_c__reconcile_boxes_below --> n_gui_bui_boxes_c__atom_outer_width
    n_gui_bui_boxes_c__reconcile_boxes_below --> n_gui_bui_boxes_c__box_shrink_width
    n_gui_bui_boxes_c__reconcile_boxes_below --> n_gui_bui_boxes_c__close_top_box
    n_gui_bui_boxes_c__reconcile_boxes_below --> n_gui_bui_boxes_c__rc_box_context
    n_gui_bui_boxes_c__reconcile_nested_run --> n_gui_bui_boxes_c__rc_box_context
    n_gui_bui_boxes_c__reconcile_nested_run --> n_gui_bui_boxes_c__reconcile_boxes_below
    n_gui_bui_boxes_c__reconcile_boxes --> n_gui_bui_boxes_c__reconcile_boxes_below
    n_gui_bui_boxes_c__close_top_box -.-> n_gui_bui_shared_h__caption_note
    n_gui_bui_boxes_c__close_top_box -.-> n_gui_bui_shared_h__caption_place
    n_gui_bui_boxes_c__close_top_box -.-> n_gui_bui_shared_h__clamp_lines
    n_gui_bui_boxes_c__close_top_box -.-> n_gui_bui_shared_h__drop_rows_past
    n_gui_bui_boxes_c__close_top_box -.-> n_gui_bui_shared_h__flush_line
    n_gui_bui_boxes_c__close_top_box -.-> n_gui_bui_shared_h__rc_float_clear
    n_gui_bui_boxes_c__close_top_box -.-> n_src_block_flow_c__bf_collapse
    n_gui_bui_boxes_c__children -.-> n_gui_bui_shared_h__box_edge_px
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

<a id="spend_last_margin"></a>

### `spend_last_margin`

`function` | [gui/bui_boxes.c:71](../../gui/bui_boxes.c#L71)

```c
void spend_last_margin(rc_state *s, double top)
```

The bottom margin of the last child, kept inside by a formatting context, border or padding: room under it, or, when negative, a content that ends above it (CSS 2.1 10.6.3, 10.6.7), never above top.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `top` | `double` |  |  |

*Called by:* [`close_top_box`](#close_top_box)

---

<a id="close_top_box"></a>

### `close_top_box`

`function` | [gui/bui_boxes.c:77](../../gui/bui_boxes.c#L77)

```c
void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |

*Calls:* [`collapse_into_parent`](#collapse_into_parent), [`spend_last_margin`](#spend_last_margin), [`caption_note`](gui.bui_shared.h.md#caption_note), [`caption_place`](gui.bui_shared.h.md#caption_place), [`clamp_lines`](gui.bui_shared.h.md#clamp_lines), [`drop_rows_past`](gui.bui_shared.h.md#drop_rows_past), [`flush_line`](gui.bui_shared.h.md#flush_line), [`rc_float_clear`](gui.bui_shared.h.md#rc_float_clear), [`bf_collapse`](src.block_flow.c.md#bf_collapse)

*Called by:* [`reconcile_boxes_below`](#reconcile_boxes_below)

---

<a id="two"></a>

### `two`

`function` | [gui/bui_boxes.c:91](../../gui/bui_boxes.c#L91)

```c
* two (CSS 2.1 8.3.1). With a bottom border or padding it CANNOT escape, so it * is real space inside the content box and the box is that much taller. It was * never added to cur_top -- a margin-botto
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` |  |  |  |

**Returns:** `*`

---

<a id="wins"></a>

### `wins`

`function` | [gui/bui_boxes.c:125](../../gui/bui_boxes.c#L125)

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

`function` | [gui/bui_boxes.c:261](../../gui/bui_boxes.c#L261)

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

*Called by:* [`reconcile_boxes_below`](#reconcile_boxes_below), [`reconcile_nested_run`](#reconcile_nested_run)

---

<a id="collapse_into_parent"></a>

### `collapse_into_parent`

`function` | [gui/bui_boxes.c:319](../../gui/bui_boxes.c#L319)

```c
int collapse_into_parent(rc_layout *L, rc_state *s, double mt)
```

The top margin `mt` of a block meets the box it is the first thing in (CSS 2.1 8.3.1): with no border or padding between them, and no formatting context of the box's own, the two are one margin ABOVE the box, so the box and the ancestors it collapsed through slide down by what the new one adds.

Returns 1 when it did, and the child then starts at the box's content edge.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `mt` | `double` |  |  |

**Returns:** `int`

*Called by:* [`children`](#children), [`close_top_box`](#close_top_box)

---

<a id="children"></a>

### `children`

`function` | [gui/bui_boxes.c:341](../../gui/bui_boxes.c#L341)

```c
* own content rect onto the stack so its children (text or nested boxes) place inside * it. At t...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `text or nested` |  |  |

**Returns:** `* own content rect onto the stack so its`

*Calls:* [`collapse_into_parent`](#collapse_into_parent), [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_min_width`](gui.bui_shared.h.md#box_min_width), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px), [`def_declared_width`](gui.bui_shared.h.md#def_declared_width), [`def_width_cap`](gui.bui_shared.h.md#def_width_cap), [`flush_line`](gui.bui_shared.h.md#flush_line), [`iscroll_container`](gui.bui_shared.h.md#iscroll_container), [`rc_add_box`](gui.bui_shared.h.md#rc_add_box), [`rc_box_copy_decoration`](gui.bui_shared.h.md#rc_box_copy_decoration), [`rc_float_band`](gui.bui_shared.h.md#rc_float_band), [`rc_float_clear_side`](gui.bui_shared.h.md#rc_float_clear_side) and 5 more

*Called by:* [`DRX_LITS`](src.dnr_regex.c.md#drx_lits)

---

<a id="behind"></a>

### `behind`

`function` | [gui/bui_boxes.c:350](../../gui/bui_boxes.c#L350)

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

`function` | [gui/bui_boxes.c:634](../../gui/bui_boxes.c#L634)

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

`function` | [gui/bui_boxes.c:728](../../gui/bui_boxes.c#L728)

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

`function` | [gui/bui_boxes.c:742](../../gui/bui_boxes.c#L742)

```c
* each card made 1080px columns (huggingface, github). */ int deepest_open_on_path(const rc_state...
```

**Returns:** `* each card made 1080px`

*Calls:* [`deepest_open_on_path`](gui.bui_shared.h.md#deepest_open_on_path)

---

<a id="float_item_stop"></a>

### `float_item_stop`

`function` | [gui/bui_boxes.c:767](../../gui/bui_boxes.c#L767)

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

*Calls:* [`box_path_has`](#box_path_has), [`float_in_pulled_column`](gui.bui_shared.h.md#float_in_pulled_column)

---

<a id="nested_stop"></a>

### `nested_stop`

`function` | [gui/bui_boxes.c:794](../../gui/bui_boxes.c#L794)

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

`function` | [gui/bui_boxes.c:908](../../gui/bui_boxes.c#L908)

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

*Calls:* [`box_path_has`](#box_path_has), [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px), [`nested_cont_basis`](gui.bui_shared.h.md#nested_cont_basis), [`nested_wrap_outer`](gui.bui_shared.h.md#nested_wrap_outer)

*Called by:* [`atom_outer_width`](#atom_outer_width), [`reconcile_boxes_below`](#reconcile_boxes_below)

---

<a id="atom_edges"></a>

### `atom_edges`

`function` | [gui/bui_boxes.c:973](../../gui/bui_boxes.c#L973)

```c
double atom_edges(const pv_box_def *d, double cb_w)
```

Horizontal padding + border of a box in a line cb_w wide, and its whole border-box width.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |
| `cb_w` | `double` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`atom_edges`](#atom_edges) (gui/bui_shared.h:626).

*Calls:* [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px)

*Called by:* [`atom_outer_width`](#atom_outer_width), [`reconcile_boxes_below`](#reconcile_boxes_below)

---

<a id="atom_outer_width"></a>

### `atom_outer_width`

`function` | [gui/bui_boxes.c:978](../../gui/bui_boxes.c#L978)

```c
double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t run_i, int box_id, double cb_w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `run_i` | `size_t` |  |  |
| `box_id` | `int` |  |  |
| `cb_w` | `double` |  |  |

**Returns:** `double`

*Calls:* [`atom_edges`](#atom_edges), [`box_shrink_width`](#box_shrink_width), [`box_min_width`](gui.bui_shared.h.md#box_min_width), [`def_declared_width`](gui.bui_shared.h.md#def_declared_width)

*Called by:* [`reconcile_boxes_below`](#reconcile_boxes_below)

---

<a id="reconcile_boxes_below"></a>

### `reconcile_boxes_below`

`function` | [gui/bui_boxes.c:1000](../../gui/bui_boxes.c#L1000)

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

*Calls:* [`atom_edges`](#atom_edges), [`atom_outer_width`](#atom_outer_width), [`box_shrink_width`](#box_shrink_width), [`close_top_box`](#close_top_box), [`rc_box_context`](#rc_box_context), [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_min_width`](gui.bui_shared.h.md#box_min_width), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px), [`box_path_of`](gui.bui_shared.h.md#box_path_of), [`break_line`](gui.bui_shared.h.md#break_line), [`def_declared_width`](gui.bui_shared.h.md#def_declared_width), [`empty_atom_continues_line`](gui.bui_shared.h.md#empty_atom_continues_line) and 6 more

*Called by:* [`reconcile_boxes`](#reconcile_boxes), [`reconcile_nested_run`](#reconcile_nested_run)

---

<a id="picture"></a>

### `picture`

`function` | [gui/bui_boxes.c:1006](../../gui/bui_boxes.c#L1006)

```c
* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments of its border, a dot after the previous line and a bar under * the image. */ /* The
```

**Returns:** `opening it here too as an inline box * left two empty fragments of its border, a dot after the previous line and a bar under * the image. */ /* The`

---

<a id="treatment"></a>

### `treatment`

`function` | [gui/bui_boxes.c:1070](../../gui/bui_boxes.c#L1070)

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

`function` | [gui/bui_boxes.c:1164](../../gui/bui_boxes.c#L1164)

```c
* sized atom with text reaches it when the flow leaves it (leave_inline_box). */ s->pen_x += ib->pad_l + (ib_empty ? ib->min_w : 0.0);
```

**Returns:** `* sized atom w`

---

<a id="reconcile_nested_run"></a>

### `reconcile_nested_run`

`function` | [gui/bui_boxes.c:1200](../../gui/bui_boxes.c#L1200)

```c
void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, double content_w, size_t k, size_t end, int stop_at)
```

reconcile_boxes_below for run k of a nested flow ending at `end`: an icon that opens the line inside an inline-block (`<span class=ico><img></span> label`) opens that atom on the line.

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
| `k` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `stop_at` | `int` |  |  |

*Calls:* [`rc_box_context`](#rc_box_context), [`reconcile_boxes_below`](#reconcile_boxes_below), [`control_atom_width`](gui.bui_shared.h.md#control_atom_width), [`control_on_line`](gui.bui_shared.h.md#control_on_line), [`flush_line`](gui.bui_shared.h.md#flush_line), [`icon_atom_box`](gui.bui_shared.h.md#icon_atom_box), [`replaced_opens_inline_line`](gui.bui_shared.h.md#replaced_opens_inline_line)

---

<a id="reconcile_boxes"></a>

### `reconcile_boxes`

`function` | [gui/bui_boxes.c:1221](../../gui/bui_boxes.c#L1221)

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
