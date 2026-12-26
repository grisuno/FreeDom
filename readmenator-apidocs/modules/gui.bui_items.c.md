# `gui/bui_items.c`

> Source: [gui/bui_items.c:1](../../gui/bui_items.c#L1) | language `c` | coverage 46.8% | [API index](../index.md)

## Contents

- **Functions:** [`them`](#them), [`itself`](#itself), [`box_edge_px`](#box_edge_px), [`box_min_width`](#box_min_width), [`rc_box_copy_decoration`](#rc_box_copy_decoration), [`nested_wrap_outer`](#nested_wrap_outer), [`alone`](#alone), [`item_sides_at_level`](#item_sides_at_level), [`container_box_of`](#container_box_of), [`table`](#table), [`container`](#container), [`row`](#row), [`empty_atom_outer_w`](#empty_atom_outer_w), [`box_declared_content_w`](#box_declared_content_w), [`inside`](#inside), [`measure_flow`](#measure_flow), [`width`](#width), [`measure_inner_w`](#measure_inner_w), [`measure_cell_w`](#measure_cell_w), [`balanced_wrap_width`](#balanced_wrap_width), [`run_cap_in_box`](#run_cap_in_box), [`run_width_cap`](#run_width_cap), [`def_width_cap`](#def_width_cap), [`def_declared_width`](#def_declared_width), [`cont_gap_px`](#cont_gap_px), [`item_least_w`](#item_least_w), [`item_declared_basis`](#item_declared_basis), [`item_row_base`](#item_row_base), [`cont_bound_box`](#cont_bound_box), [`text`](#text), [`layout`](#layout), [`item_max_contribution`](#item_max_contribution), [`nested_cont_basis`](#nested_cont_basis), [`flex_item_basis`](#flex_item_basis), [`icon_atom_box`](#icon_atom_box), [`text_atom_continues_line`](#text_atom_continues_line), [`atom_opens_line`](#atom_opens_line), [`item_at_level`](#item_at_level), [`item_child_cont`](#item_child_cont), [`child_cont_at_level`](#child_cont_at_level), [`cont_in_view`](#cont_in_view), [`root_cont_of`](#root_cont_of), [`box_under`](#box_under), [`box_inside_item`](#box_inside_item), [`root_cont_in`](#root_cont_in)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_items_c__rc_box_copy_decoration(["rc_box_copy_decoration"])
    n_gui_bui_items_c__box_edge_px(["box_edge_px"])
    n_gui_bui_items_c__table(["table"])
    n_gui_bui_items_c__item_at_level(["item_at_level"])
    n_gui_bui_items_c__box_declared_content_w(["box_declared_content_w"])
    n_gui_bui_items_c__run_cap_in_box(["run_cap_in_box"])
    n_gui_bui_items_c__run_width_cap(["run_width_cap"])
    n_gui_bui_items_c__def_declared_width(["def_declared_width"])
    n_gui_bui_items_c__def_width_cap(["def_width_cap"])
    n_gui_bui_items_c__item_declared_basis(["item_declared_basis"])
    n_gui_bui_items_c__item_row_base(["item_row_base"])
    n_gui_bui_items_c__nested_cont_basis(["nested_cont_basis"])
    n_gui_bui_items_c__cont_bound_box(["cont_bound_box"])
    n_gui_bui_items_c__cont_gap_px(["cont_gap_px"])
    n_gui_bui_items_c__flex_item_basis(["flex_item_basis"])
    n_gui_bui_items_c__item_least_w(["item_least_w"])
    n_gui_bui_items_c__measure_inner_w(["measure_inner_w"])
    n_gui_bui_items_c__atom_opens_line(["atom_opens_line"])
    n_gui_bui_items_c__text_atom_continues_line(["text_atom_continues_line"])
    n_gui_bui_items_c__item_child_cont(["item_child_cont"])
    n_gui_bui_items_c__child_cont_at_level(["child_cont_at_level"])
    n_gui_bui_items_c__root_cont_of(["root_cont_of"])
    n_gui_bui_items_c__cont_in_view(["cont_in_view"])
    n_gui_bui_items_c__box_inside_item(["box_inside_item"])
    n_gui_bui_items_c__box_under(["box_under"])
    n_gui_bui_items_c__root_cont_in(["root_cont_in"])
    n_gui_bui_items_c__them(["them"])
    n_gui_bui_shared_h__block_leaves_flow["bui_shared.block_leaves_flow"]
    n_gui_bui_items_c__itself(["itself"])
    n_gui_bui_shared_h__css_align_to_bt["bui_shared.css_align_to_bt"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_gui_bui_items_c__rc_box_copy_decoration --> n_gui_bui_items_c__box_edge_px
    n_gui_bui_items_c__table --> n_gui_bui_items_c__item_at_level
    n_gui_bui_items_c__box_declared_content_w --> n_gui_bui_items_c__box_edge_px
    n_gui_bui_items_c__run_cap_in_box --> n_gui_bui_items_c__run_width_cap
    n_gui_bui_items_c__def_declared_width --> n_gui_bui_items_c__def_width_cap
    n_gui_bui_items_c__item_declared_basis --> n_gui_bui_items_c__def_declared_width
    n_gui_bui_items_c__item_row_base --> n_gui_bui_items_c__item_declared_basis
    n_gui_bui_items_c__nested_cont_basis --> n_gui_bui_items_c__cont_bound_box
    n_gui_bui_items_c__nested_cont_basis --> n_gui_bui_items_c__cont_gap_px
    n_gui_bui_items_c__nested_cont_basis --> n_gui_bui_items_c__item_at_level
    n_gui_bui_items_c__flex_item_basis --> n_gui_bui_items_c__item_declared_basis
    n_gui_bui_items_c__flex_item_basis --> n_gui_bui_items_c__item_least_w
    n_gui_bui_items_c__flex_item_basis --> n_gui_bui_items_c__item_row_base
    n_gui_bui_items_c__flex_item_basis --> n_gui_bui_items_c__measure_inner_w
    n_gui_bui_items_c__flex_item_basis --> n_gui_bui_items_c__run_width_cap
    n_gui_bui_items_c__atom_opens_line --> n_gui_bui_items_c__text_atom_continues_line
    n_gui_bui_items_c__item_child_cont --> n_gui_bui_items_c__child_cont_at_level
    n_gui_bui_items_c__root_cont_of --> n_gui_bui_items_c__cont_in_view
    n_gui_bui_items_c__box_inside_item --> n_gui_bui_items_c__box_under
    n_gui_bui_items_c__root_cont_in --> n_gui_bui_items_c__box_under
    n_gui_bui_items_c__root_cont_in --> n_gui_bui_items_c__root_cont_of
    n_gui_bui_items_c__them -.-> n_gui_bui_shared_h__block_leaves_flow
    n_gui_bui_items_c__itself -.-> n_gui_bui_shared_h__css_align_to_bt
    n_gui_bui_items_c__rc_box_copy_decoration -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="them"></a>

### `them`

`function` | [gui/bui_items.c:103](../../gui/bui_items.c#L103)

```c
* to them (jkanime's badge-only tiles keep their box). */ static int item_root_box_in(const rd_do...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `box` | `jkanime's badge-only tiles keep their` |  |  |

**Returns:** `* to`

*Calls:* [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow)

---

<a id="itself"></a>

### `itself`

`function` | [gui/bui_items.c:132](../../gui/bui_items.c#L132)

```c
* STRETCH itself (box_tree fills the line with it). */ int css_align_to_bt(int align_kw)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `box_tree fills the line with` |  |  |

**Returns:** `* STRETCH`

*Calls:* [`css_align_to_bt`](gui.bui_shared.h.md#css_align_to_bt)

---

<a id="box_edge_px"></a>

### `box_edge_px`

`function` | [gui/bui_items.c:143](../../gui/bui_items.c#L143)

```c
double box_edge_px(int wpx)
```

A border/outline width in px, or 0 when unset/non-positive.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wpx` | `int` |  |  |

**Returns:** `double`

*Called by:* [`box_declared_content_w`](#box_declared_content_w), [`rc_box_copy_decoration`](#rc_box_copy_decoration)

---

<a id="box_min_width"></a>

### `box_min_width`

`function` | [gui/bui_items.c:159](../../gui/bui_items.c#L159)

```c
double box_min_width(const pv_box_def *d, double cb_w)
```

The declared min-width against a containing block cb_w wide (0: unknown, a percentage is then cyclic and counts as none), in the box's own box-sizing units.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |
| `cb_w` | `double` |  |  |

**Returns:** `double`

---

<a id="rc_box_copy_decoration"></a>

### `rc_box_copy_decoration`

`function` | [gui/bui_items.c:170](../../gui/bui_items.c#L170)

```c
void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def)
```

Copies a box def's paint-time decoration (borders, radius, shadow, outline, background, gradient, background-image params, generated content, and author vertical dimensions) into an rc_box.

Geometry (x/top/w/h), block_id, hidden state and the position:relative inset offset are the caller's to set -- this is only the appearance, shared by open_box (flat flow) and layout_container (flex/grid items) so the two paths cannot drift into painting boxes differently.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bx` | `rc_box *` |  |  |
| `def` | `pv_box_def *` |  |  |

*Calls:* [`box_edge_px`](#box_edge_px), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="nested_wrap_outer"></a>

### `nested_wrap_outer`

`function` | [gui/bui_items.c:277](../../gui/bui_items.c#L277)

```c
double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box, int outer_box, double inner)
```

The horizontal edges (padding + border + margin) of the boxes that sit BETWEEN a flex item's own box and the nested container it holds: the nested container's box and every wrapper up to, not including, the item box. item_sides_at_level_raw climbs from the container's box to the item box and reports only the item box's sides, and nested_cont_basis measures only the container's items, so the padding of a container wrapped in an undecorated item was counted by nobody: Vue's `div.vt-flyout > button{display:flex;padding:0 12px} > span{display:flex}` measured 24px short and its nowrap label broke one letter per line.

0 when the item box IS the container's box or the chain does not reach it. Each wrapper also applies its own used width (nested_wrap_outer): [`inner`](include.prefetch.h.md#inner) in, the contribution through every wrapper out.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `child_cid` | `int` |  |  |
| `item_box` | `int` |  |  |
| `outer_box` | `int` |  |  |
| `inner` | `double` |  |  |

**Returns:** `double`

---

<a id="alone"></a>

### `alone`

`function` | [gui/bui_items.c:296](../../gui/bui_items.c#L296)

```c
* centred column item and its fields measured as the fields alone (180px). */ int bb = (d->box_sizing == CSS_BOXS_BORDER);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `px` |  |  |  |

**Returns:** `* centred column item and its fields measured as the fields`

---

<a id="item_sides_at_level"></a>

### `item_sides_at_level`

`function` | [gui/bui_items.c:329](../../gui/bui_items.c#L329)

```c
item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, int cid, int cont_box, double cb_w)
```

item_sides for one item of container [`cid`](gui.bui_layout.h.md#cid), plus the word space that precedes an atom of a MIXED anonymous inline-block row (PV_BR_ATOM_SPACE, spec/page_view.md "El espacio entre atomos"): it is space outside the atom, so it joins the item's left margin.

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
| `cont_box` | `int` |  |  |
| `cb_w` | `double` |  |  |

**Returns:** `item_sides`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`table_solve`](gui.bui_container.c.md#table_solve), [`grid_solve_columns`](gui.bui_minsize.c.md#grid_solve_columns), [`item_min_contribution`](gui.bui_minsize.c.md#item_min_contribution)

---

<a id="container_box_of"></a>

### `container_box_of`

`function` | [gui/bui_items.c:400](../../gui/bui_items.c#L400)

```c
int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `cid` | `int` |  |  |

**Returns:** `int`

---

<a id="table"></a>

### `table`

`function` | [gui/bui_items.c:422](../../gui/bui_items.c#L422)

```c
* synthesised table (no descriptors to disagree) keeps the stamp. */ if (cd != NULL && !c...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `disagree` | `no descriptors to` |  |  |

**Returns:** `* synthesised`

*Calls:* [`item_at_level`](#item_at_level), [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow)

---

<a id="container"></a>

### `container`

`function` | [gui/bui_items.c:432](../../gui/bui_items.c#L432)

```c
* were the container (github's tab pill). */ int item = item_at_level(doc, rd_at(doc, k), cid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pill` | `github's tab` |  |  |

**Returns:** `* were the`

---

<a id="row"></a>

### `row`

`function` | [gui/bui_items.c:479](../../gui/bui_items.c#L479)

```c
* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */ static d...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/page_view.` |  |  |
| `slashdot` | `jkanime/` |  |  |

**Returns:** `* label beside them shrank to one word per`

*Calls:* [`replaced_edges`](gui.bui_replaced.c.md#replaced_edges), [`control_content_width`](gui.bui_shared.h.md#control_content_width), [`image_display_size`](gui.bui_shared.h.md#image_display_size), [`image_min_width`](gui.bui_shared.h.md#image_min_width), [`placeholder_display_size`](gui.bui_shared.h.md#placeholder_display_size), [`repl_edges_x`](gui.bui_shared.h.md#repl_edges_x), [`svg_intrinsic_size`](gui.bui_shared.h.md#svg_intrinsic_size), [`video_display_size`](gui.bui_shared.h.md#video_display_size)

---

<a id="empty_atom_outer_w"></a>

### `empty_atom_outer_w`

`function` | [gui/bui_items.c:544](../../gui/bui_items.c#L544)

```c
double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `bk` | `rd_block *` |  |  |

**Returns:** `double`

---

<a id="box_declared_content_w"></a>

### `box_declared_content_w`

`function` | [gui/bui_items.c:578](../../gui/bui_items.c#L578)

```c
double box_declared_content_w(const pv_box_def *d)
```

The content width a block-level box declares in px, 0 when it declares none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |

**Returns:** `double`

*Calls:* [`box_edge_px`](#box_edge_px), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px)

---

<a id="inside"></a>

### `inside`

`function` | [gui/bui_items.c:598](../../gui/bui_items.c#L598)

```c
* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per * entry, measured as one line "Inicio Directorio Comunidad" and three times too wide). */ static int top_block_cont(const rd_doc *doc, const rd_block *bk)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wide` | `` jkanime's fixed nav: one `<a display:flex>` per * entry, measured as one line "Inicio Directorio Comunidad" and three times too `` |  |  |

**Returns:** `* whatever its own items do`

---

<a id="measure_flow"></a>

### `measure_flow`

`function` | [gui/bui_items.c:690](../../gui/bui_items.c#L690)

```c
int measure_flow(const rd_doc *doc, size_t b0, size_t b1, int root)
```

The out-of-flow box whose content [b0, b1) is: the root's, or the first run's (-1: normal flow).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `root` | `int` |  |  |

**Returns:** `int`

---

<a id="width"></a>

### `width`

`function` | [gui/bui_items.c:816](../../gui/bui_items.c#L816)

```c
* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps inside a float sized without it. */ open_line(&M, &si);
```

**Returns:** `* the line: the layout spends its`

---

<a id="measure_inner_w"></a>

### `measure_inner_w`

`function` | [gui/bui_items.c:881](../../gui/bui_items.c#L881)

```c
double measure_inner_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, double measure_w, int root)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `measure_w` | `double` |  |  |
| `root` | `int` |  |  |

**Returns:** `double`

*Calls:* [`measure_float_lines_w`](gui.bui_shared.h.md#measure_float_lines_w)

*Called by:* [`flex_item_basis`](#flex_item_basis)

---

<a id="measure_cell_w"></a>

### `measure_cell_w`

`function` | [gui/bui_items.c:893](../../gui/bui_items.c#L893)

```c
double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, double measure_w, int cell)
```

What a table cell holds, its own declared width left out: the column algorithm weighs that one apart, against this content as its floor (CSS 2.1 17.5.2.2).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `measure_w` | `double` |  |  |
| `cell` | `int` |  |  |

**Returns:** `double`

---

<a id="balanced_wrap_width"></a>

### `balanced_wrap_width`

`function` | [gui/bui_items.c:914](../../gui/bui_items.c#L914)

```c
double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_block *b, double W)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `W` | `double` |  |  |

**Returns:** `double`

---

<a id="run_cap_in_box"></a>

### `run_cap_in_box`

`function` | [gui/bui_items.c:942](../../gui/bui_items.c#L942)

```c
double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w)
```

The used width cap of a run / a box: the tighter of its [`width`](#width) and its `max-width`, each its own <length-percentage> (bx_width_cap2).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |
| `avail_w` | `double` |  |  |

**Returns:** `double`

*Calls:* [`run_width_cap`](#run_width_cap)

---

<a id="run_width_cap"></a>

### `run_width_cap`

`function` | [gui/bui_items.c:952](../../gui/bui_items.c#L952)

```c
double run_width_cap(const rd_block *b, double avail_w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `rd_block *` |  |  |
| `avail_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`flex_item_basis`](#flex_item_basis), [`run_cap_in_box`](#run_cap_in_box)

---

<a id="def_width_cap"></a>

### `def_width_cap`

`function` | [gui/bui_items.c:956](../../gui/bui_items.c#L956)

```c
double def_width_cap(const pv_box_def *d, double avail_w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |
| `avail_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`def_declared_width`](#def_declared_width)

---

<a id="def_declared_width"></a>

### `def_declared_width`

`function` | [gui/bui_items.c:962](../../gui/bui_items.c#L962)

```c
double def_declared_width(const pv_box_def *d, double avail_w)
```

A DECLARED width (not a max-width alone), clamped by max-width: what an item's flex base size is when the author sized it.

0 = no declared width.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |
| `avail_w` | `double` |  |  |

**Returns:** `double`

*Calls:* [`def_width_cap`](#def_width_cap)

*Called by:* [`item_declared_basis`](#item_declared_basis)

---

<a id="cont_gap_px"></a>

### `cont_gap_px`

`function` | [gui/bui_items.c:971](../../gui/bui_items.c#L971)

```c
double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const pv_cont_def *cd, size_t first_run)
```

The column gap of a container in px.

An anonymous inline-block row whose atoms are separated by white space carries PV_GAP_WORD_SPACE instead of a length: the gap is the collapsed word space of its line, measured here in the font of the row's first run (the worker has no fonts). spec/page_view.md "El espacio entre atomos".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `cd` | `pv_cont_def *` |  |  |
| `first_run` | `size_t` |  |  |

**Returns:** `double`

*Called by:* [`nested_cont_basis`](#nested_cont_basis)

---

<a id="item_least_w"></a>

### `item_least_w`

`function` | [gui/bui_items.c:979](../../gui/bui_items.c#L979)

```c
double item_least_w(const item_sides *sd)
```

The least outer width of an item: an empty one with a negative margin pulls the next over it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sd` | `item_sides *` |  |  |

**Returns:** `double`

*Called by:* [`flex_item_basis`](#flex_item_basis)

---

<a id="item_declared_basis"></a>

### `item_declared_basis`

`function` | [gui/bui_items.c:984](../../gui/bui_items.c#L984)

```c
double item_declared_basis(const rd_doc *doc, const item_sides *sd, double content_w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `sd` | `item_sides *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

*Calls:* [`def_declared_width`](#def_declared_width)

*Called by:* [`flex_item_basis`](#flex_item_basis), [`item_row_base`](#item_row_base)

---

<a id="item_row_base"></a>

### `item_row_base`

`function` | [gui/bui_items.c:1001](../../gui/bui_items.c#L1001)

```c
double item_row_base(const rd_doc *doc, const item_sides *sd, double content_w)
```

The flex base size of an item in a row that declares its width: its max-width bounds the resolution, never the base (Flexbox 9.2, 9.7), or `width:100%; max-width:276px` beside a `width:100%` sibling shrank below the 276px it keeps.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `sd` | `item_sides *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

*Calls:* [`item_declared_basis`](#item_declared_basis)

*Called by:* [`flex_item_basis`](#flex_item_basis)

---

<a id="cont_bound_box"></a>

### `cont_bound_box`

`function` | [gui/bui_items.c:1013](../../gui/bui_items.c#L1013)

```c
int cont_bound_box(const rd_doc *doc, const pv_cont_def *cd, size_t b0, size_t b1)
```

The box that bounds the items of container cd over runs [b0, b1): its own, or for a table (whose synthesised grid may carry none) the one its cells share.

Unbounded, the item-box walk climbs to the page and an item answers with some ancestor's width.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `cd` | `pv_cont_def *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`table_outer_box`](gui.bui_shared.h.md#table_outer_box)

*Called by:* [`nested_cont_basis`](#nested_cont_basis)

---

<a id="text"></a>

### `text`

`function` | [gui/bui_items.c:1035](../../gui/bui_items.c#L1035)

```c
* inside as flat text (one link's padding instead of three), so the float was * 16px short and its last link wrapped out of the bar. */ int child = item_child_cont(doc, k, e, cid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `three` | `one link's padding instead of` |  |  |

**Returns:** `* inside as flat`

---

<a id="layout"></a>

### `layout`

`function` | [gui/bui_items.c:1070](../../gui/bui_items.c#L1070)

```c
* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && box_min_width(ibd, content_w) > 0.0) base = bx_flex_min_clamp(base, box_min_width(ibd, content_w), ibd->box_sizing == CSS_
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Flexbox` |  |  |  |

**Returns:** `* hypothetical size in the real`

---

<a id="item_max_contribution"></a>

### `item_max_contribution`

`function` | [gui/bui_items.c:1082](../../gui/bui_items.c#L1082)

```c
double item_max_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t k, size_t e, int cid, int bound, double content_w, int depth)
```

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

---

<a id="nested_cont_basis"></a>

### `nested_cont_basis`

`function` | [gui/bui_items.c:1107](../../gui/bui_items.c#L1107)

```c
double nested_cont_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, int cid, double content_w, int depth, int cyclic)
```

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
| `content_w` | `double` |  |  |
| `depth` | `int` |  |  |
| `cyclic` | `int` |  |  |

**Returns:** `double`

*Calls:* [`cont_bound_box`](#cont_bound_box), [`cont_gap_px`](#cont_gap_px), [`item_at_level`](#item_at_level), [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`grid_intrinsic_w`](gui.bui_shared.h.md#grid_intrinsic_w), [`table_solve`](gui.bui_shared.h.md#table_solve)

---

<a id="flex_item_basis"></a>

### `flex_item_basis`

`function` | [gui/bui_items.c:1160](../../gui/bui_items.c#L1160)

```c
double flex_item_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, const item_sides *sd, double content_w, int row_axis)
```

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
| `row_axis` | `int` |  |  |

**Returns:** `double`

*Calls:* [`item_declared_basis`](#item_declared_basis), [`item_least_w`](#item_least_w), [`item_row_base`](#item_row_base), [`measure_inner_w`](#measure_inner_w), [`run_width_cap`](#run_width_cap)

---

<a id="icon_atom_box"></a>

### `icon_atom_box`

`function` | [gui/bui_items.c:1223](../../gui/bui_items.c#L1223)

```c
int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate)
```

The innermost inline-block that holds a line-opening icon (`<button><svg></button> label`) and not the run sharing its line, or -1: the icon is that atom's content, so the atom is what opens the line.

Taking the mate's box instead lost the button altogether.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `run_i` | `size_t` |  |  |
| `mate` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`box_path_has`](gui.bui_shared.h.md#box_path_has), [`is_picture`](gui.bui_shared.h.md#is_picture)

---

<a id="text_atom_continues_line"></a>

### `text_atom_continues_line`

`function` | [gui/bui_items.c:1242](../../gui/bui_items.c#L1242)

```c
int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `run_i` | `size_t` |  |  |
| `box_id` | `int` |  |  |

**Returns:** `int`

*Calls:* [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`is_picture`](gui.bui_shared.h.md#is_picture)

*Called by:* [`atom_opens_line`](#atom_opens_line)

---

<a id="atom_opens_line"></a>

### `atom_opens_line`

`function` | [gui/bui_items.c:1268](../../gui/bui_items.c#L1268)

```c
int atom_opens_line(const rd_doc *doc, size_t i)
```

Whether run i starts a block whose own box is an inline atom that opens the line: an inline-block with more of the line after it, or a display:inline box (`<p><kbd>Esc</kbd> closes`, a heading's `::before` section number).

Its line opens inside the reconcile, so the caller settles the previous line and the gap first; settled after, its border box materialised on the PREVIOUS line.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`text_atom_continues_line`](#text_atom_continues_line), [`empty_atom_continues_line`](gui.bui_shared.h.md#empty_atom_continues_line)

---

<a id="item_at_level"></a>

### `item_at_level`

`function` | [gui/bui_items.c:1285](../../gui/bui_items.c#L1285)

```c
int item_at_level(const rd_doc *doc, const rd_block *bk, int cid)
```

Item index of run `bk` at container level [`cid`](gui.bui_layout.h.md#cid): the run's own cont_item when it sits directly in cid, otherwise the parent_item of whichever container on its ancestor chain is a direct child of cid. -1 when the run does not belong to cid's subtree at all.

Bounded by the chain depth, so a hostile parent cycle that survived read_view's range check still terminates.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `bk` | `rd_block *` |  |  |
| `cid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`nested_cont_basis`](#nested_cont_basis), [`table`](#table)

---

<a id="item_child_cont"></a>

### `item_child_cont`

`function` | [gui/bui_items.c:1300](../../gui/bui_items.c#L1300)

```c
int item_child_cont(const rd_doc *doc, size_t b0, size_t b1, int cid)
```

The container on `bk`'s ancestor chain that is a DIRECT child of cid, or -1 when the run sits directly in cid.

That child is the nested container the item's content must be laid out by.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `cid` | `int` |  |  |

**Returns:** `int`

*Calls:* [`child_cont_at_level`](#child_cont_at_level), [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow)

---

<a id="child_cont_at_level"></a>

### `child_cont_at_level`

`function` | [gui/bui_items.c:1309](../../gui/bui_items.c#L1309)

```c
int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `bk` | `rd_block *` |  |  |
| `cid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`item_child_cont`](#item_child_cont)

---

<a id="cont_in_view"></a>

### `cont_in_view`

`function` | [gui/bui_items.c:1328](../../gui/bui_items.c#L1328)

```c
int cont_in_view(const rd_doc *doc, int cid)
```

Whether container cid belongs to the layout being built: always on the page; in a Stage-2f sub-view only when its box is inside the out-of-flow subtree (the view cuts the anchor's parent link, so the walk reaches the anchor or runs out).

A box-less container is kept (fail-open: its items still lay out).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `cid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`root_cont_of`](#root_cont_of)

---

<a id="root_cont_of"></a>

### `root_cont_of`

`function` | [gui/bui_items.c:1342](../../gui/bui_items.c#L1342)

```c
int root_cont_of(const rd_doc *doc, int cid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `cid` | `int` |  |  |

**Returns:** `int`

*Calls:* [`cont_in_view`](#cont_in_view)

*Called by:* [`root_cont_in`](#root_cont_in)

---

<a id="box_under"></a>

### `box_under`

`function` | [gui/bui_items.c:1355](../../gui/bui_items.c#L1355)

```c
int box_under(const rd_doc *doc, int child, int anc)
```

Whether box [`child`](src.page_view_internal.h.md#child) is `anc` or lies under it (parent chain, bounded).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `child` | `int` |  |  |
| `anc` | `int` |  |  |

**Returns:** `int`

*Called by:* [`box_inside_item`](#box_inside_item), [`root_cont_in`](#root_cont_in)

---

<a id="box_inside_item"></a>

### `box_inside_item`

`function` | [gui/bui_items.c:1366](../../gui/bui_items.c#L1366)

```c
int box_inside_item(const rd_doc *doc, int bid, int cbox)
```

Box `bid` lies strictly below the box `cbox` a container lays its items out in.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `bid` | `int` |  |  |
| `cbox` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`box_inside_item`](#box_inside_item) (gui/bui_shared.h:563).

*Calls:* [`box_under`](#box_under)

---

<a id="root_cont_in"></a>

### `root_cont_in`

`function` | [gui/bui_items.c:1385](../../gui/bui_items.c#L1385)

```c
int root_cont_in(const rd_doc *doc, int cid, int float_box)
```

root_cont_of, but never climbing OUT of the float founder whose box is float_box: a container laid out inside a float column has its root at the outermost container still inside that float.

Climbing past it handed the column the page's own flex shell, which re-banded the float without end. float_box < 0 (no founder box) answers exactly root_cont_of; -1 when even the run's own container is outside the float.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `cid` | `int` |  |  |
| `float_box` | `int` |  |  |

**Returns:** `int`

*Calls:* [`box_under`](#box_under), [`root_cont_of`](#root_cont_of)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_items.c:6](../../gui/bui_items.c#L6)

```c
#define _GNU_SOURCE
```

---
