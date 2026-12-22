# `gui/bui_minsize.c`

> Source: [gui/bui_minsize.c:1](../../gui/bui_minsize.c#L1) | language `c` | coverage 83.3% | [API index](../index.md)

Min-content sizes of flex items and the automatic minimum they give (CSS Sizing 3 section 5, Flexbox 1 section 4.5 and 9.9.1). spec/flex_layout.md.

## Contents

- **Functions:** [`flex_item_min_main`](#flex_item_min_main), [`grid_item_cell`](#grid_item_cell), [`grid_flow_columns`](#grid_flow_columns), [`grid_solve_columns`](#grid_solve_columns), [`grid_intrinsic_w`](#grid_intrinsic_w)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_minsize_c__grid_intrinsic_w(["grid_intrinsic_w"])
    n_gui_bui_minsize_c__grid_flow_columns(["grid_flow_columns"])
    n_gui_bui_minsize_c__grid_item_cell(["grid_item_cell"])
    n_gui_bui_minsize_c__grid_solve_columns(["grid_solve_columns"])
    n_gui_bui_minsize_c__flex_item_min_main(["flex_item_min_main"])
    n_gui_bui_shared_h__cap_outer_w["bui_shared.cap_outer_w"]
    n_gui_bui_shared_h__item_declared_basis["bui_shared.item_declared_basis"]
    n_gui_bui_shared_h__ov_box_clips["bui_shared.ov_box_clips"]
    n_gui_bui_shared_h__child_cont_at_level["bui_shared.child_cont_at_level"]
    n_gui_bui_items_c__item_sides_at_level["bui_items.item_sides_at_level"]
    n_gui_bui_shared_h__item_max_contribution["bui_shared.item_max_contribution"]
    n_include_grid_tracks_h__gtk_columns["grid_tracks.gtk_columns"]
    n_include_grid_tracks_h__gtk_needs["grid_tracks.gtk_needs"]
    n_src_flex_layout_c__fx_grid_place_span["flex_layout.fx_grid_place_span"]
    n_gui_bui_shared_h__cont_gap_px["bui_shared.cont_gap_px"]
    n_gui_bui_shared_h__cont_next_item["bui_shared.cont_next_item"]
    n_gui_bui_shared_h__item_at_level["bui_shared.item_at_level"]
    n_gui_bui_minsize_c__grid_intrinsic_w --> n_gui_bui_minsize_c__grid_flow_columns
    n_gui_bui_minsize_c__grid_intrinsic_w --> n_gui_bui_minsize_c__grid_item_cell
    n_gui_bui_minsize_c__grid_intrinsic_w --> n_gui_bui_minsize_c__grid_solve_columns
    n_gui_bui_minsize_c__flex_item_min_main -.-> n_gui_bui_shared_h__cap_outer_w
    n_gui_bui_minsize_c__flex_item_min_main -.-> n_gui_bui_shared_h__item_declared_basis
    n_gui_bui_minsize_c__flex_item_min_main -.-> n_gui_bui_shared_h__ov_box_clips
    n_gui_bui_minsize_c__grid_item_cell -.-> n_gui_bui_shared_h__child_cont_at_level
    n_gui_bui_minsize_c__grid_solve_columns -.-> n_gui_bui_items_c__item_sides_at_level
    n_gui_bui_minsize_c__grid_solve_columns -.-> n_gui_bui_shared_h__item_declared_basis
    n_gui_bui_minsize_c__grid_solve_columns -.-> n_gui_bui_shared_h__item_max_contribution
    n_gui_bui_minsize_c__grid_solve_columns -.-> n_gui_bui_shared_h__ov_box_clips
    n_gui_bui_minsize_c__grid_solve_columns -.-> n_include_grid_tracks_h__gtk_columns
    n_gui_bui_minsize_c__grid_solve_columns -.-> n_include_grid_tracks_h__gtk_needs
    n_gui_bui_minsize_c__grid_solve_columns -.-> n_src_flex_layout_c__fx_grid_place_span
    n_gui_bui_minsize_c__grid_intrinsic_w -.-> n_gui_bui_shared_h__cont_gap_px
    n_gui_bui_minsize_c__grid_intrinsic_w -.-> n_gui_bui_shared_h__cont_next_item
    n_gui_bui_minsize_c__grid_intrinsic_w -.-> n_gui_bui_shared_h__item_at_level
```

## Functions

<a id="flex_item_min_main"></a>

### `flex_item_min_main`

`function` | [gui/bui_minsize.c:147](../../gui/bui_minsize.c#L147)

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

*Calls:* [`cap_outer_w`](gui.bui_shared.h.md#cap_outer_w), [`item_declared_basis`](gui.bui_shared.h.md#item_declared_basis), [`ov_box_clips`](gui.bui_shared.h.md#ov_box_clips)

---

<a id="grid_item_cell"></a>

### `grid_item_cell`

`function` | [gui/bui_minsize.c:176](../../gui/bui_minsize.c#L176)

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

`function` | [gui/bui_minsize.c:190](../../gui/bui_minsize.c#L190)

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

> **Inherited:** Documentation from [`grid_flow_columns`](#grid_flow_columns) (gui/bui_shared.h:400).

*Called by:* [`grid_intrinsic_w`](#grid_intrinsic_w)

---

<a id="grid_solve_columns"></a>

### `grid_solve_columns`

`function` | [gui/bui_minsize.c:211](../../gui/bui_minsize.c#L211)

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

> **Inherited:** Documentation from [`grid_solve_columns`](#grid_solve_columns) (gui/bui_shared.h:403).

*Calls:* [`item_sides_at_level`](gui.bui_items.c.md#item_sides_at_level), [`item_declared_basis`](gui.bui_shared.h.md#item_declared_basis), [`item_max_contribution`](gui.bui_shared.h.md#item_max_contribution), [`ov_box_clips`](gui.bui_shared.h.md#ov_box_clips), [`gtk_columns`](include.grid_tracks.h.md#gtk_columns), [`gtk_needs`](include.grid_tracks.h.md#gtk_needs), [`fx_grid_place_span`](src.flex_layout.c.md#fx_grid_place_span)

*Called by:* [`grid_intrinsic_w`](#grid_intrinsic_w)

---

<a id="grid_intrinsic_w"></a>

### `grid_intrinsic_w`

`function` | [gui/bui_minsize.c:248](../../gui/bui_minsize.c#L248)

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

> **Inherited:** Documentation from [`grid_intrinsic_w`](#grid_intrinsic_w) (gui/bui_shared.h:408).

*Calls:* [`grid_flow_columns`](#grid_flow_columns), [`grid_item_cell`](#grid_item_cell), [`grid_solve_columns`](#grid_solve_columns), [`cont_gap_px`](gui.bui_shared.h.md#cont_gap_px), [`cont_next_item`](gui.bui_shared.h.md#cont_next_item), [`item_at_level`](gui.bui_shared.h.md#item_at_level)

---
