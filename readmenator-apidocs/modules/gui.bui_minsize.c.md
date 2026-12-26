# `gui/bui_minsize.c`

> Source: [gui/bui_minsize.c:1](../../gui/bui_minsize.c#L1) | language `c` | coverage 90.0% | [API index](../index.md)

Min-content sizes of flex items and the automatic minimum they give (CSS Sizing 3 section 5, Flexbox 1 section 4.5 and 9.9.1). spec/flex_layout.md.

## Contents

- **Functions:** [`item_max_content_outer`](#item_max_content_outer), [`item_min_contribution`](#item_min_contribution), [`box_min_content_w`](#box_min_content_w), [`flex_item_min_main`](#flex_item_min_main), [`grid_item_cell`](#grid_item_cell), [`grid_flow_columns`](#grid_flow_columns), [`grid_solve_columns`](#grid_solve_columns), [`grid_intrinsic_w`](#grid_intrinsic_w), [`measure_float_lines_w`](#measure_float_lines_w)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_minsize_c__item_min_contribution(["item_min_contribution"])
    n_gui_bui_minsize_c__item_max_content_outer(["item_max_content_outer"])
    n_gui_bui_minsize_c__flex_item_min_main(["flex_item_min_main"])
    n_gui_bui_minsize_c__grid_solve_columns(["grid_solve_columns"])
    n_gui_bui_minsize_c__grid_intrinsic_w(["grid_intrinsic_w"])
    n_gui_bui_minsize_c__grid_flow_columns(["grid_flow_columns"])
    n_gui_bui_minsize_c__grid_item_cell(["grid_item_cell"])
    n_gui_bui_shared_h__item_child_cont["bui_shared.item_child_cont"]
    n_gui_bui_shared_h__item_segments_basis["bui_shared.item_segments_basis"]
    n_gui_bui_shared_h__measure_inner_w["bui_shared.measure_inner_w"]
    n_gui_bui_items_c__item_sides_at_level["bui_items.item_sides_at_level"]
    n_gui_bui_shared_h__cap_outer_w["bui_shared.cap_outer_w"]
    n_gui_bui_shared_h__item_declared_basis["bui_shared.item_declared_basis"]
    n_gui_bui_replaced_c__replaced_edges["bui_replaced.replaced_edges"]
    n_gui_bui_shared_h__box_min_width["bui_shared.box_min_width"]
    n_gui_bui_shared_h__find_image["bui_shared.find_image"]
    n_gui_bui_shared_h__ov_box_clips["bui_shared.ov_box_clips"]
    n_gui_bui_shared_h__repl_edges_x["bui_shared.repl_edges_x"]
    n_gui_bui_shared_h__child_cont_at_level["bui_shared.child_cont_at_level"]
    n_gui_bui_shared_h__item_max_contribution["bui_shared.item_max_contribution"]
    n_gui_bui_minsize_c__item_min_contribution --> n_gui_bui_minsize_c__item_max_content_outer
    n_gui_bui_minsize_c__flex_item_min_main --> n_gui_bui_minsize_c__item_max_content_outer
    n_gui_bui_minsize_c__grid_solve_columns --> n_gui_bui_minsize_c__item_min_contribution
    n_gui_bui_minsize_c__grid_intrinsic_w --> n_gui_bui_minsize_c__grid_flow_columns
    n_gui_bui_minsize_c__grid_intrinsic_w --> n_gui_bui_minsize_c__grid_item_cell
    n_gui_bui_minsize_c__grid_intrinsic_w --> n_gui_bui_minsize_c__grid_solve_columns
    n_gui_bui_minsize_c__item_max_content_outer -.-> n_gui_bui_shared_h__item_child_cont
    n_gui_bui_minsize_c__item_max_content_outer -.-> n_gui_bui_shared_h__item_segments_basis
    n_gui_bui_minsize_c__item_max_content_outer -.-> n_gui_bui_shared_h__measure_inner_w
    n_gui_bui_minsize_c__item_min_contribution -.-> n_gui_bui_items_c__item_sides_at_level
    n_gui_bui_minsize_c__item_min_contribution -.-> n_gui_bui_shared_h__cap_outer_w
    n_gui_bui_minsize_c__item_min_contribution -.-> n_gui_bui_shared_h__item_declared_basis
    n_gui_bui_minsize_c__flex_item_min_main -.-> n_gui_bui_replaced_c__replaced_edges
    n_gui_bui_minsize_c__flex_item_min_main -.-> n_gui_bui_shared_h__box_min_width
    n_gui_bui_minsize_c__flex_item_min_main -.-> n_gui_bui_shared_h__cap_outer_w
    n_gui_bui_minsize_c__flex_item_min_main -.-> n_gui_bui_shared_h__find_image
    n_gui_bui_minsize_c__flex_item_min_main -.-> n_gui_bui_shared_h__item_declared_basis
    n_gui_bui_minsize_c__flex_item_min_main -.-> n_gui_bui_shared_h__ov_box_clips
    n_gui_bui_minsize_c__flex_item_min_main -.-> n_gui_bui_shared_h__repl_edges_x
    n_gui_bui_minsize_c__grid_item_cell -.-> n_gui_bui_shared_h__child_cont_at_level
    n_gui_bui_minsize_c__grid_solve_columns -.-> n_gui_bui_items_c__item_sides_at_level
    n_gui_bui_minsize_c__grid_solve_columns -.-> n_gui_bui_shared_h__item_declared_basis
    n_gui_bui_minsize_c__grid_solve_columns -.-> n_gui_bui_shared_h__item_max_contribution
    n_gui_bui_minsize_c__grid_solve_columns -.-> n_gui_bui_shared_h__ov_box_clips
```

## Functions

<a id="item_max_content_outer"></a>

### `item_max_content_outer`

`function` | [gui/bui_minsize.c:85](../../gui/bui_minsize.c#L85)

```c
double item_max_content_outer(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t k, size_t e, int cid, int bound, const item_sides *sd, double content_w, int depth)
```

Outer max-content size of the CONTENT of item [k, e) of container cid: what `min-width: max-content` floors it at, whatever width it declares.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `k` | `size_t` |  |  |
| `e` | `size_t` |  |  |
| `cid` | `int` |  |  |
| `bound` | `int` |  |  |
| `sd` | `item_sides *` |  |  |
| `content_w` | `double` |  |  |
| `depth` | `int` |  |  |

**Returns:** `double`

*Calls:* [`item_child_cont`](gui.bui_shared.h.md#item_child_cont), [`item_segments_basis`](gui.bui_shared.h.md#item_segments_basis), [`measure_inner_w`](gui.bui_shared.h.md#measure_inner_w)

*Called by:* [`flex_item_min_main`](#flex_item_min_main), [`item_min_contribution`](#item_min_contribution)

---

<a id="item_min_contribution"></a>

### `item_min_contribution`

`function` | [gui/bui_minsize.c:95](../../gui/bui_minsize.c#L95)

```c
double item_min_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t k, size_t e, int cid, int bound, double content_w, int depth)
```

Outer min-content contribution of item [k, e) of container cid.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `k` | `size_t` |  |  |
| `e` | `size_t` |  |  |
| `cid` | `int` |  |  |
| `bound` | `int` |  |  |
| `content_w` | `double` |  |  |
| `depth` | `int` |  |  |

**Returns:** `double`

*Calls:* [`item_sides_at_level`](gui.bui_items.c.md#item_sides_at_level), [`item_max_content_outer`](#item_max_content_outer), [`cap_outer_w`](gui.bui_shared.h.md#cap_outer_w), [`item_declared_basis`](gui.bui_shared.h.md#item_declared_basis)

*Called by:* [`grid_solve_columns`](#grid_solve_columns)

---

<a id="box_min_content_w"></a>

### `box_min_content_w`

`function` | [gui/bui_minsize.c:165](../../gui/bui_minsize.c#L165)

```c
double box_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, int box, double content_w)
```

The preferred minimum width (CSS 2.1 10.3.7) of box `box` holding runs [b0, b1): its content's min-content width, or its columns/items' when the box is itself a flex or grid container.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `box` | `int` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

---

<a id="flex_item_min_main"></a>

### `flex_item_min_main`

`function` | [gui/bui_minsize.c:183](../../gui/bui_minsize.c#L183)

```c
double flex_item_min_main(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, const item_sides *sd, double content_w, int cid, int cont_box)
```

Automatic minimum size of one flex item (CSS Flexbox 4.5), in the same border-box+margin units flex_item_basis returns -- the floor fx_flex_line must not shrink it below.

The RULE lives in fx_auto_min_size (pure, unit-tested); this wrapper only supplies the three measured inputs: the author's own `min-width`, the item's min-content width, and whether the item clips (a scroll container's automatic minimum size is 0, which is what makes `overflow:hidden` truncation work). The min-content pass is skipped whenever it cannot affect the answer, so the common cases cost nothing extra.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `sd` | `item_sides *` |  |  |
| `content_w` | `double` |  |  |
| `cid` | `int` |  |  |
| `cont_box` | `int` |  |  |

**Returns:** `double`

*Calls:* [`item_max_content_outer`](#item_max_content_outer), [`replaced_edges`](gui.bui_replaced.c.md#replaced_edges), [`box_min_width`](gui.bui_shared.h.md#box_min_width), [`cap_outer_w`](gui.bui_shared.h.md#cap_outer_w), [`find_image`](gui.bui_shared.h.md#find_image), [`item_declared_basis`](gui.bui_shared.h.md#item_declared_basis), [`ov_box_clips`](gui.bui_shared.h.md#ov_box_clips), [`repl_edges_x`](gui.bui_shared.h.md#repl_edges_x)

---

<a id="grid_item_cell"></a>

### `grid_item_cell`

`function` | [gui/bui_minsize.c:229](../../gui/bui_minsize.c#L229)

```c
void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `cid` | `int` |  |  |
| `out` | `grid_cell *` |  |  |

*Calls:* [`child_cont_at_level`](gui.bui_shared.h.md#child_cont_at_level)

*Called by:* [`grid_intrinsic_w`](#grid_intrinsic_w)

---

<a id="grid_flow_columns"></a>

### `grid_flow_columns`

`function` | [gui/bui_minsize.c:243](../../gui/bui_minsize.c#L243)

```c
void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n)
```

grid-auto-flow: column over explicit rows: auto-placed items of one cell fill each column top to bottom.

Any placed or spanning item leaves the cells as they are.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cd` | `pv_cont_def *` |  |  |
| `cell` | `grid_cell *` |  |  |
| `n` | `size_t` |  |  |

> **Inherited:** Documentation from [`grid_flow_columns`](#grid_flow_columns) (gui/bui_shared.h:520).

*Called by:* [`grid_intrinsic_w`](#grid_intrinsic_w)

---

<a id="grid_solve_columns"></a>

### `grid_solve_columns`

`function` | [gui/bui_minsize.c:264](../../gui/bui_minsize.c#L264)

```c
double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const pv_cont_def *cd, int cid, int bound, const size_t *b0, const size_t *b1, const grid_cell *cell, size_t n, size_t ncols, double gap, double avail, int mode, int depth, double *col_x, double *col_w)
```

Column widths and left edges of grid cd over its items [b0[i], b1[i]), sized by content (spec/grid_tracks.md); `mode` is a gtk_mode.

Returns their sum with gaps, < 0 = unsolved.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `cd` | `pv_cont_def *` |  |  |
| `cid` | `int` |  |  |
| `bound` | `int` |  |  |
| `b0` | `size_t *` |  |  |
| `b1` | `size_t *` |  |  |
| `cell` | `grid_cell *` |  |  |
| `n` | `size_t` |  |  |
| `ncols` | `size_t` |  |  |
| `gap` | `double` |  |  |
| `avail` | `double` |  |  |
| `mode` | `int` |  |  |
| `depth` | `int` |  |  |
| `col_x` | `double *` |  |  |
| `col_w` | `double *` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`grid_solve_columns`](#grid_solve_columns) (gui/bui_shared.h:523).

*Calls:* [`item_sides_at_level`](gui.bui_items.c.md#item_sides_at_level), [`item_min_contribution`](#item_min_contribution), [`item_declared_basis`](gui.bui_shared.h.md#item_declared_basis), [`item_max_contribution`](gui.bui_shared.h.md#item_max_contribution), [`ov_box_clips`](gui.bui_shared.h.md#ov_box_clips), [`gtk_columns`](include.grid_tracks.h.md#gtk_columns), [`gtk_needs`](include.grid_tracks.h.md#gtk_needs), [`fx_grid_place_span`](src.flex_layout.c.md#fx_grid_place_span)

*Called by:* [`grid_intrinsic_w`](#grid_intrinsic_w)

---

<a id="grid_intrinsic_w"></a>

### `grid_intrinsic_w`

`function` | [gui/bui_minsize.c:301](../../gui/bui_minsize.c#L301)

```c
double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, int cid, int bound, double content_w, int mode, int depth)
```

The grid's own min-content or max-content width, or < 0 when it cannot be solved.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `cid` | `int` |  |  |
| `bound` | `int` |  |  |
| `content_w` | `double` |  |  |
| `mode` | `int` |  |  |
| `depth` | `int` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`grid_intrinsic_w`](#grid_intrinsic_w) (gui/bui_shared.h:528).

*Calls:* [`grid_flow_columns`](#grid_flow_columns), [`grid_item_cell`](#grid_item_cell), [`grid_solve_columns`](#grid_solve_columns), [`cont_gap_px`](gui.bui_shared.h.md#cont_gap_px), [`cont_next_item`](gui.bui_shared.h.md#cont_next_item), [`item_at_level`](gui.bui_shared.h.md#item_at_level)

---

<a id="measure_float_lines_w"></a>

### `measure_float_lines_w`

`function` | [gui/bui_minsize.c:336](../../gui/bui_minsize.c#L336)

```c
double measure_float_lines_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, int root)
```

Max-content width of runs [b0, b1) when box root holds floats: those between two clears stand side by side, with the text of root itself beside them; a block of its own counts alone (CSS Sizing 3 5.1). -1: root holds no float, the runs are plain lines.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `root` | `int` |  |  |

**Returns:** `double`

*Calls:* [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`float_declared_w`](gui.bui_shared.h.md#float_declared_w), [`float_founder_edges`](gui.bui_shared.h.md#float_founder_edges), [`measure_inner_w`](gui.bui_shared.h.md#measure_inner_w)

---
