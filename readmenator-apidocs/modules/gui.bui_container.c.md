# `gui/bui_container.c`

> Source: [gui/bui_container.c:1](../../gui/bui_container.c#L1) | language `c` | coverage 16.7% | [API index](../index.md)

## Contents

- **Functions:** [`TABLE`](#table), [`cont_next_item`](#cont_next_item), [`table_solve`](#table_solve), [`row`](#row), [`table_grown_w`](#table_grown_w), [`layout_container`](#layout_container), [`axis`](#axis), [`struct`](#struct), [`descriptor`](#descriptor), [`builds`](#builds), [`flow`](#flow), [`own`](#own), [`box`](#box), [`items`](#items), [`container_inner_h`](#container_inner_h), [`grow_record`](#grow_record)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_container_c__table_solve(["table_solve"])
    n_gui_bui_container_c__cont_next_item(["cont_next_item"])
    n_gui_bui_container_c__layout_container(["layout_container"])
    n_gui_bui_container_c__container_inner_h_1664(["container_inner_h"])
    n_gui_bui_shared_h__block_leaves_flow["bui_shared.block_leaves_flow"]
    n_gui_bui_shared_h__item_at_level["bui_shared.item_at_level"]
    n_gui_bui_items_c__item_sides_at_level["bui_items.item_sides_at_level"]
    n_gui_bui_shared_h__box_min_content_w["bui_shared.box_min_content_w"]
    n_gui_bui_shared_h__child_cont_at_level["bui_shared.child_cont_at_level"]
    n_gui_bui_shared_h__measure_cell_w["bui_shared.measure_cell_w"]
    n_gui_bui_shared_h__nested_cont_basis["bui_shared.nested_cont_basis"]
    n_src_table_layout_c__tl_columns["table_layout.tl_columns"]
    n_gui_bui_container_c__row(["row"])
    n_gui_bui_shared_h__box_path_has["bui_shared.box_path_has"]
    n_gui_bui_container_c__table_grown_w(["table_grown_w"])
    n_gui_bui_shared_h__box_edge_px["bui_shared.box_edge_px"]
    n_gui_bui_shared_h__box_pad_px["bui_shared.box_pad_px"]
    n_gui_bui_shared_h__def_declared_width["bui_shared.def_declared_width"]
    n_gui_bui_bfc_c__float_beside_line["bui_bfc.float_beside_line"]
    n_gui_bui_layout_h__rc_state_reset["bui_layout.rc_state_reset"]
    n_gui_bui_shared_h__atom_opens_line["bui_shared.atom_opens_line"]
    n_gui_bui_shared_h__band_shared_box["bui_shared.band_shared_box"]
    n_gui_bui_shared_h__block_margins["bui_shared.block_margins"]
    n_gui_bui_shared_h__box_inside_item["bui_shared.box_inside_item"]
    n_gui_bui_container_c__table_solve --> n_gui_bui_container_c__cont_next_item
    n_gui_bui_container_c__layout_container --> n_gui_bui_container_c__container_inner_h_1664
    n_gui_bui_container_c__cont_next_item -.-> n_gui_bui_shared_h__block_leaves_flow
    n_gui_bui_container_c__cont_next_item -.-> n_gui_bui_shared_h__item_at_level
    n_gui_bui_container_c__table_solve -.-> n_gui_bui_items_c__item_sides_at_level
    n_gui_bui_container_c__table_solve -.-> n_gui_bui_shared_h__box_min_content_w
    n_gui_bui_container_c__table_solve -.-> n_gui_bui_shared_h__child_cont_at_level
    n_gui_bui_container_c__table_solve -.-> n_gui_bui_shared_h__item_at_level
    n_gui_bui_container_c__table_solve -.-> n_gui_bui_shared_h__measure_cell_w
    n_gui_bui_container_c__table_solve -.-> n_gui_bui_shared_h__nested_cont_basis
    n_gui_bui_container_c__table_solve -.-> n_src_table_layout_c__tl_columns
    n_gui_bui_container_c__row -.-> n_gui_bui_shared_h__box_path_has
    n_gui_bui_container_c__table_grown_w -.-> n_gui_bui_shared_h__box_edge_px
    n_gui_bui_container_c__table_grown_w -.-> n_gui_bui_shared_h__box_pad_px
    n_gui_bui_container_c__table_grown_w -.-> n_gui_bui_shared_h__def_declared_width
    n_gui_bui_container_c__layout_container -.-> n_gui_bui_bfc_c__float_beside_line
    n_gui_bui_container_c__layout_container -.-> n_gui_bui_items_c__item_sides_at_level
    n_gui_bui_container_c__layout_container -.-> n_gui_bui_layout_h__rc_state_reset
    n_gui_bui_container_c__layout_container -.-> n_gui_bui_shared_h__atom_opens_line
    n_gui_bui_container_c__layout_container -.-> n_gui_bui_shared_h__band_shared_box
    n_gui_bui_container_c__layout_container -.-> n_gui_bui_shared_h__block_leaves_flow
    n_gui_bui_container_c__layout_container -.-> n_gui_bui_shared_h__block_margins
    n_gui_bui_container_c__layout_container -.-> n_gui_bui_shared_h__box_inside_item
    n_gui_bui_container_c__layout_container -.-> n_gui_bui_shared_h__box_path_has
```

## Functions

<a id="table"></a>

### `TABLE`

`function` | [gui/bui_container.c:13](../../gui/bui_container.c#L13)

```c
* container TABLE (rd_cont_at) rather than from the head run, because a container * whose children are all containers has no run of its own to read them from -- that * is the whole reason the table ex
```

**Returns:** `* container`

---

<a id="cont_next_item"></a>

### `cont_next_item`

`function` | [gui/bui_container.c:216](../../gui/bui_container.c#L216)

```c
int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e)
```

The next item of container cid at or after *k in [*k, end): returns 1 with [*k, *e) its runs, 0 when none is left.

Same grouping as layout_container: runs sharing an item ordinal are one item, an out-of-flow run forms none and rides with the item before it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `cid` | `int` |  |  |
| `end` | `size_t` |  |  |
| `k` | `size_t *` |  |  |
| `e` | `size_t *` |  |  |

**Returns:** `int`

*Calls:* [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`item_at_level`](gui.bui_shared.h.md#item_at_level)

*Called by:* [`table_solve`](#table_solve)

---

<a id="table_solve"></a>

### `table_solve`

`function` | [gui/bui_container.c:294](../../gui/bui_container.c#L294)

```c
double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, int cid, int item_cbox, double avail, double table_w, double *out, double *min_out, double *max_out, int depth)
```

Measures every cell of table cid (runs [b0, b1)) and solves its columns (spec/ table_layout.md).

With out != NULL writes the used column widths for a table laid out in `avail` px with declared width table_w (< 0 = auto) and returns the table's width; with out == NULL only the intrinsic widths are wanted (min_out/max_out). item_cbox bounds each cell's box walk. A nested table contributes its own intrinsic widths (bounded depth).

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
| `item_cbox` | `int` |  |  |
| `avail` | `double` |  |  |
| `table_w` | `double` |  |  |
| `out` | `double *` |  |  |
| `min_out` | `double *` |  |  |
| `max_out` | `double *` |  |  |
| `depth` | `int` |  |  |

**Returns:** `double`

*Calls:* [`cont_next_item`](#cont_next_item), [`item_sides_at_level`](gui.bui_items.c.md#item_sides_at_level), [`box_min_content_w`](gui.bui_shared.h.md#box_min_content_w), [`child_cont_at_level`](gui.bui_shared.h.md#child_cont_at_level), [`item_at_level`](gui.bui_shared.h.md#item_at_level), [`measure_cell_w`](gui.bui_shared.h.md#measure_cell_w), [`nested_cont_basis`](gui.bui_shared.h.md#nested_cont_basis), [`tl_columns`](src.table_layout.c.md#tl_columns)

---

<a id="row"></a>

### `row`

`function` | [gui/bui_container.c:392](../../gui/bui_container.c#L392)

```c
* the row (CSS 2.1 17.5.3), only the content moved by dy. boxes are the ones opened in the item. ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` |  |  |  |

**Returns:** `* the`

*Calls:* [`box_path_has`](gui.bui_shared.h.md#box_path_has)

---

<a id="table_grown_w"></a>

### `table_grown_w`

`function` | [gui/bui_container.c:489](../../gui/bui_container.c#L489)

```c
double table_grown_w(cairo_t *cr, const browser_window *w, const ui_theme *th, rc_layout *L, const rd_doc *doc, int box, double ctx_w)
```

The content width of table box [`box`](#box) when its columns need more than the width it declares (CSS 2.1 17.5.2: the declared width is a minimum), 0 when they do not or it is no table.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `L` | `rc_layout *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `box` | `int` |  |  |
| `ctx_w` | `double` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`table_grown_w`](#table_grown_w) (gui/bui_shared.h:580).

*Calls:* [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px), [`def_declared_width`](gui.bui_shared.h.md#def_declared_width)

---

<a id="layout_container"></a>

### `layout_container`

`function` | [gui/bui_container.c:599](../../gui/bui_container.c#L599)

```c
void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double origin_x, double content_w, const rd_doc *doc, size_t start, size_t end, int cid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `origin_x` | `double` |  |  |
| `content_w` | `double` |  |  |
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `cid` | `int` |  |  |

*Calls:* [`float_beside_line`](gui.bui_bfc.c.md#float_beside_line), [`container_inner_h`](#container_inner_h), [`item_sides_at_level`](gui.bui_items.c.md#item_sides_at_level), [`rc_state_reset`](gui.bui_layout.h.md#rc_state_reset), [`atom_opens_line`](gui.bui_shared.h.md#atom_opens_line), [`band_shared_box`](gui.bui_shared.h.md#band_shared_box), [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`block_margins`](gui.bui_shared.h.md#block_margins), [`box_inside_item`](gui.bui_shared.h.md#box_inside_item), [`box_path_has`](gui.bui_shared.h.md#box_path_has), [`box_under`](gui.bui_shared.h.md#box_under), [`child_cont_at_level`](gui.bui_shared.h.md#child_cont_at_level) and 50 more

---

<a id="axis"></a>

### `axis`

`function` | [gui/bui_container.c:755](../../gui/bui_container.c#L755)

```c
* differs: items stack on the vertical main axis (fx_column_place) and align on * the horizontal cross axis (fx_cross_offset). spec/flex_layout.md, tanda 40. */ int is_col = !is_grid && (cdv.direction
```

**Returns:** `* differs: items stack on the vertical main`

---

<a id="struct"></a>

### `struct`

`function` | [gui/bui_container.c:975](../../gui/bui_container.c#L975)

```c
* struct (0 = auto);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `0` |  | `auto` |  |

**Returns:** `*`

---

<a id="descriptor"></a>

### `descriptor`

`function` | [gui/bui_container.c:984](../../gui/bui_container.c#L984)

```c
* placement rides the nested descriptor (spec/grid_areas.md 6). */ int nbc = child_cont_at_level(doc, bk, cid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/grid_areas. 6` |  |  |

**Returns:** `* placement rides the nested`

---

<a id="builds"></a>

### `builds`

`function` | [gui/bui_container.c:1201](../../gui/bui_container.c#L1201)

```c
* wraps beside it: the same band the top level builds (spec/float.md). */ const rd_block *fk = rd_at(doc, k);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/float.` |  |  |

**Returns:** `* wraps beside it: the same band the top level`

---

<a id="flow"></a>

### `flow`

`function` | [gui/bui_container.c:1318](../../gui/bui_container.c#L1318)

```c
* it collapse their vertical margins with each other exactly as in * the main flow (CSS 2.1 8.3.1), and none escapes the item. A run of * the item's own boxed block carries the item's margins, which *
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` |  |  |  |

**Returns:** `* it collapse their vertical margins with each other exactly as in * the main`

---

<a id="own"></a>

### `own`

`function` | [gui/bui_container.c:1361](../../gui/bui_container.c#L1361)

```c
* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and its ancestors) * INSIDE the item -- which is what painted a nested nav's own backdro
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rb` |  |  |  |

**Returns:** `* root box of its`

---

<a id="box"></a>

### `box`

`function` | [gui/bui_container.c:1440](../../gui/bui_container.c#L1440)

```c
* the declared value as the border box (which this path used to do, * despite the comment above claiming the two agreed) made every sized, * padded grid or flex item exactly its own vertical padding t
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `do` | `which this path used to` |  |  |
| `agreed` | `* despite the comment above claiming the two` |  |  |

**Returns:** `* the declared value as the border`

---

<a id="items"></a>

### `items`

`function` | [gui/bui_container.c:1484](../../gui/bui_container.c#L1484)

```c
* items (Flexbox 4.2);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Flexbox` |  |  |  |

**Returns:** `*`

---

<a id="container_inner_h"></a>

### `container_inner_h`

`function` | [gui/bui_container.c:1664](../../gui/bui_container.c#L1664)

```c
container_inner_h(doc, ncd, content_w) <= 0.0)
```

*Called by:* [`layout_container`](#layout_container)

---

<a id="grow_record"></a>

### `grow_record`

`function` | [gui/bui_container.c:1775](../../gui/bui_container.c#L1775)

```c
grow_record(L, &(rc_grow_cont)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rc_grow_cont` |  |  |  |

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_container.c:6](../../gui/bui_container.c#L6)

```c
#define _GNU_SOURCE
```

---
