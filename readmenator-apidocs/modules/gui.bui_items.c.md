# `gui/bui_items.c`

> Source: [gui/bui_items.c:1](../../gui/bui_items.c#L1) | language `c` | coverage 42.9% | [API index](../index.md)

## Contents

- **Functions:** [`them`](#them), [`itself`](#itself), [`box_edge_px`](#box_edge_px), [`rc_box_copy_decoration`](#rc_box_copy_decoration), [`nested_wrap_outer`](#nested_wrap_outer), [`alone`](#alone), [`item_sides_at_level`](#item_sides_at_level), [`container_box_of`](#container_box_of), [`table`](#table), [`container`](#container), [`row`](#row), [`empty_atom_outer_w`](#empty_atom_outer_w), [`box_declared_content_w`](#box_declared_content_w), [`inside`](#inside), [`width`](#width), [`measure_item_w_ex`](#measure_item_w_ex), [`measure_cell_w`](#measure_cell_w), [`measure_item_w_at`](#measure_item_w_at), [`balanced_wrap_width`](#balanced_wrap_width), [`item_inner_inset`](#item_inner_inset), [`measure_item_content_w`](#measure_item_content_w), [`run_cap_in_box`](#run_cap_in_box), [`run_width_cap`](#run_width_cap), [`def_width_cap`](#def_width_cap), [`def_declared_width`](#def_declared_width), [`cont_gap_px`](#cont_gap_px), [`item_least_w`](#item_least_w), [`item_declared_basis`](#item_declared_basis), [`nested_cont_basis`](#nested_cont_basis), [`layout`](#layout), [`flex_item_basis`](#flex_item_basis), [`icon_atom_box`](#icon_atom_box), [`text_atom_continues_line`](#text_atom_continues_line), [`item_at_level`](#item_at_level), [`child_cont_at_level`](#child_cont_at_level), [`cont_in_view`](#cont_in_view), [`root_cont_of`](#root_cont_of), [`box_under`](#box_under), [`box_inside_item`](#box_inside_item), [`root_cont_in`](#root_cont_in)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_items_c__rc_box_copy_decoration(["rc_box_copy_decoration"])
    n_gui_bui_items_c__box_edge_px(["box_edge_px"])
    n_gui_bui_items_c__table(["table"])
    n_gui_bui_items_c__item_at_level(["item_at_level"])
    n_gui_bui_items_c__empty_atom_outer_w(["empty_atom_outer_w"])
    n_gui_bui_items_c__box_declared_content_w(["box_declared_content_w"])
    n_gui_bui_items_c__measure_item_w_at(["measure_item_w_at"])
    n_gui_bui_items_c__measure_item_w_ex(["measure_item_w_ex"])
    n_gui_bui_items_c__measure_item_content_w(["measure_item_content_w"])
    n_gui_bui_items_c__run_cap_in_box(["run_cap_in_box"])
    n_gui_bui_items_c__run_width_cap(["run_width_cap"])
    n_gui_bui_items_c__def_declared_width(["def_declared_width"])
    n_gui_bui_items_c__def_width_cap(["def_width_cap"])
    n_gui_bui_items_c__item_declared_basis(["item_declared_basis"])
    n_gui_bui_items_c__nested_cont_basis(["nested_cont_basis"])
    n_gui_bui_items_c__child_cont_at_level(["child_cont_at_level"])
    n_gui_bui_items_c__cont_gap_px(["cont_gap_px"])
    n_gui_bui_items_c__flex_item_basis(["flex_item_basis"])
    n_gui_bui_items_c__item_inner_inset(["item_inner_inset"])
    n_gui_bui_items_c__item_sides_at_level(["item_sides_at_level"])
    n_gui_bui_items_c__item_least_w(["item_least_w"])
    n_gui_bui_items_c__box_inside_item(["box_inside_item"])
    n_gui_bui_items_c__box_under(["box_under"])
    n_gui_bui_items_c__root_cont_in(["root_cont_in"])
    n_gui_bui_items_c__rc_box_copy_decoration --> n_gui_bui_items_c__box_edge_px
    n_gui_bui_items_c__table --> n_gui_bui_items_c__item_at_level
    n_gui_bui_items_c__empty_atom_outer_w --> n_gui_bui_items_c__box_edge_px
    n_gui_bui_items_c__box_declared_content_w --> n_gui_bui_items_c__box_edge_px
    n_gui_bui_items_c__measure_item_w_at --> n_gui_bui_items_c__measure_item_w_ex
    n_gui_bui_items_c__measure_item_content_w --> n_gui_bui_items_c__measure_item_w_at
    n_gui_bui_items_c__run_cap_in_box --> n_gui_bui_items_c__run_width_cap
    n_gui_bui_items_c__def_declared_width --> n_gui_bui_items_c__def_width_cap
    n_gui_bui_items_c__item_declared_basis --> n_gui_bui_items_c__def_declared_width
    n_gui_bui_items_c__nested_cont_basis --> n_gui_bui_items_c__child_cont_at_level
    n_gui_bui_items_c__nested_cont_basis --> n_gui_bui_items_c__cont_gap_px
    n_gui_bui_items_c__nested_cont_basis --> n_gui_bui_items_c__flex_item_basis
    n_gui_bui_items_c__nested_cont_basis --> n_gui_bui_items_c__item_at_level
    n_gui_bui_items_c__nested_cont_basis --> n_gui_bui_items_c__item_declared_basis
    n_gui_bui_items_c__nested_cont_basis --> n_gui_bui_items_c__item_inner_inset
    n_gui_bui_items_c__nested_cont_basis --> n_gui_bui_items_c__item_sides_at_level
    n_gui_bui_items_c__nested_cont_basis --> n_gui_bui_items_c__measure_item_content_w
    n_gui_bui_items_c__flex_item_basis --> n_gui_bui_items_c__item_declared_basis
    n_gui_bui_items_c__flex_item_basis --> n_gui_bui_items_c__item_inner_inset
    n_gui_bui_items_c__flex_item_basis --> n_gui_bui_items_c__item_least_w
    n_gui_bui_items_c__flex_item_basis --> n_gui_bui_items_c__measure_item_content_w
    n_gui_bui_items_c__flex_item_basis --> n_gui_bui_items_c__run_width_cap
    n_gui_bui_items_c__box_inside_item --> n_gui_bui_items_c__box_under
    n_gui_bui_items_c__root_cont_in --> n_gui_bui_items_c__box_under
```

## Functions

<a id="them"></a>

### `them`

`function` | [gui/bui_items.c:100](../../gui/bui_items.c#L100)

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

`function` | [gui/bui_items.c:129](../../gui/bui_items.c#L129)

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

`function` | [gui/bui_items.c:140](../../gui/bui_items.c#L140)

```c
double box_edge_px(int wpx)
```

A border/outline width in px, or 0 when unset/non-positive.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wpx` | `int` |  |  |

**Returns:** `double`

*Called by:* [`box_declared_content_w`](#box_declared_content_w), [`empty_atom_outer_w`](#empty_atom_outer_w), [`rc_box_copy_decoration`](#rc_box_copy_decoration)

---

<a id="rc_box_copy_decoration"></a>

### `rc_box_copy_decoration`

`function` | [gui/bui_items.c:160](../../gui/bui_items.c#L160)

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

`function` | [gui/bui_items.c:266](../../gui/bui_items.c#L266)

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

`function` | [gui/bui_items.c:285](../../gui/bui_items.c#L285)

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

`function` | [gui/bui_items.c:318](../../gui/bui_items.c#L318)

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

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`table_solve`](gui.bui_container.c.md#table_solve), [`nested_cont_basis`](#nested_cont_basis)

---

<a id="container_box_of"></a>

### `container_box_of`

`function` | [gui/bui_items.c:389](../../gui/bui_items.c#L389)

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

`function` | [gui/bui_items.c:411](../../gui/bui_items.c#L411)

```c
* synthesised table (no descriptors to disagree) keeps the stamp. */ if (cd != NULL && !c...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `disagree` | `no descriptors to` |  |  |

**Returns:** `* synthesised`

*Calls:* [`item_at_level`](#item_at_level)

---

<a id="container"></a>

### `container`

`function` | [gui/bui_items.c:421](../../gui/bui_items.c#L421)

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

`function` | [gui/bui_items.c:466](../../gui/bui_items.c#L466)

```c
* label beside them shrank to one word per row (spec/page_view.md, jkanime/slashdot). */ static d...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/page_view.` |  |  |
| `slashdot` | `jkanime/` |  |  |

**Returns:** `* label beside them shrank to one word per`

*Calls:* [`replaced_edges`](gui.bui_replaced.c.md#replaced_edges), [`control_content_width`](gui.bui_shared.h.md#control_content_width), [`image_display_size`](gui.bui_shared.h.md#image_display_size), [`placeholder_display_size`](gui.bui_shared.h.md#placeholder_display_size), [`repl_edges_x`](gui.bui_shared.h.md#repl_edges_x), [`svg_intrinsic_size`](gui.bui_shared.h.md#svg_intrinsic_size), [`video_display_size`](gui.bui_shared.h.md#video_display_size)

---

<a id="empty_atom_outer_w"></a>

### `empty_atom_outer_w`

`function` | [gui/bui_items.c:507](../../gui/bui_items.c#L507)

```c
double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk)
```

Outer width of a run that is an EMPTY inline-block with a declared width (an icon atom), 0 otherwise -- the same edges reconcile_boxes_below spends placing it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `bk` | `rd_block *` |  |  |

**Returns:** `double`

*Calls:* [`box_edge_px`](#box_edge_px), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px)

---

<a id="box_declared_content_w"></a>

### `box_declared_content_w`

`function` | [gui/bui_items.c:533](../../gui/bui_items.c#L533)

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

`function` | [gui/bui_items.c:553](../../gui/bui_items.c#L553)

```c
* whatever its own items do inside (jkanime's fixed nav: one `<a display:flex>` per * entry, measured as one line "Inicio Directorio Comunidad" and three times too wide). */ static int top_block_cont(const rd_doc *doc, const rd_block *bk)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wide` | `` jkanime's fixed nav: one `<a display:flex>` per * entry, measured as one line "Inicio Directorio Comunidad" and three times too `` |  |  |

**Returns:** `* whatever its own items do`

---

<a id="width"></a>

### `width`

`function` | [gui/bui_items.c:640](../../gui/bui_items.c#L640)

```c
* the line: the layout spends its width (reconcile_boxes_below), so the * measure must too, or the label wraps inside a float sized without it. */ open_line(&M, &si);
```

**Returns:** `* the line: the layout spends its`

---

<a id="measure_item_w_ex"></a>

### `measure_item_w_ex`

`function` | [gui/bui_items.c:691](../../gui/bui_items.c#L691)

```c
double measure_item_w_ex(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, double measure_w, int inline_root)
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
| `inline_root` | `int` |  |  |

**Returns:** `double`

*Called by:* [`measure_item_w_at`](#measure_item_w_at)

---

<a id="measure_cell_w"></a>

### `measure_cell_w`

`function` | [gui/bui_items.c:698](../../gui/bui_items.c#L698)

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

<a id="measure_item_w_at"></a>

### `measure_item_w_at`

`function` | [gui/bui_items.c:703](../../gui/bui_items.c#L703)

```c
double measure_item_w_at(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, double measure_w)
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

**Returns:** `double`

*Calls:* [`measure_item_w_ex`](#measure_item_w_ex)

*Called by:* [`measure_item_content_w`](#measure_item_content_w)

---

<a id="balanced_wrap_width"></a>

### `balanced_wrap_width`

`function` | [gui/bui_items.c:724](../../gui/bui_items.c#L724)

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

<a id="item_inner_inset"></a>

### `item_inner_inset`

`function` | [gui/bui_items.c:778](../../gui/bui_items.c#L778)

```c
double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `root` | `int` |  |  |

**Returns:** `double`

*Called by:* [`flex_item_basis`](#flex_item_basis), [`nested_cont_basis`](#nested_cont_basis)

---

<a id="measure_item_content_w"></a>

### `measure_item_content_w`

`function` | [gui/bui_items.c:788](../../gui/bui_items.c#L788)

```c
double measure_item_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1)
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

**Returns:** `double`

*Calls:* [`measure_item_w_at`](#measure_item_w_at)

*Called by:* [`flex_item_basis`](#flex_item_basis), [`nested_cont_basis`](#nested_cont_basis)

---

<a id="run_cap_in_box"></a>

### `run_cap_in_box`

`function` | [gui/bui_items.c:808](../../gui/bui_items.c#L808)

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

`function` | [gui/bui_items.c:818](../../gui/bui_items.c#L818)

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

`function` | [gui/bui_items.c:822](../../gui/bui_items.c#L822)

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

`function` | [gui/bui_items.c:828](../../gui/bui_items.c#L828)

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

`function` | [gui/bui_items.c:837](../../gui/bui_items.c#L837)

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

`function` | [gui/bui_items.c:845](../../gui/bui_items.c#L845)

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

`function` | [gui/bui_items.c:850](../../gui/bui_items.c#L850)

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

*Called by:* [`flex_item_basis`](#flex_item_basis), [`nested_cont_basis`](#nested_cont_basis)

---

<a id="nested_cont_basis"></a>

### `nested_cont_basis`

`function` | [gui/bui_items.c:864](../../gui/bui_items.c#L864)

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

*Calls:* [`child_cont_at_level`](#child_cont_at_level), [`cont_gap_px`](#cont_gap_px), [`flex_item_basis`](#flex_item_basis), [`item_at_level`](#item_at_level), [`item_declared_basis`](#item_declared_basis), [`item_inner_inset`](#item_inner_inset), [`item_sides_at_level`](#item_sides_at_level), [`measure_item_content_w`](#measure_item_content_w), [`band_common_box`](gui.bui_shared.h.md#band_common_box), [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`item_segments_basis`](gui.bui_shared.h.md#item_segments_basis), [`table_solve`](gui.bui_shared.h.md#table_solve)

---

<a id="layout"></a>

### `layout`

`function` | [gui/bui_items.c:932](../../gui/bui_items.c#L932)

```c
* hypothetical size in the real layout (Flexbox 9.2.3). */ if (ibd != NULL && ibd->box_min_w > 0) base = bx_flex_min_clamp(base, (double)ibd->box_min_w, ibd->box_sizing == CSS_BOXS_BORDER, isd.pl + is
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Flexbox` |  |  |  |

**Returns:** `* hypothetical size in the real`

---

<a id="flex_item_basis"></a>

### `flex_item_basis`

`function` | [gui/bui_items.c:946](../../gui/bui_items.c#L946)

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

*Calls:* [`item_declared_basis`](#item_declared_basis), [`item_inner_inset`](#item_inner_inset), [`item_least_w`](#item_least_w), [`measure_item_content_w`](#measure_item_content_w), [`run_width_cap`](#run_width_cap)

*Called by:* [`nested_cont_basis`](#nested_cont_basis)

---

<a id="icon_atom_box"></a>

### `icon_atom_box`

`function` | [gui/bui_items.c:1011](../../gui/bui_items.c#L1011)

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

*Calls:* [`box_path_has`](gui.bui_shared.h.md#box_path_has)

---

<a id="text_atom_continues_line"></a>

### `text_atom_continues_line`

`function` | [gui/bui_items.c:1025](../../gui/bui_items.c#L1025)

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

*Calls:* [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow)

---

<a id="item_at_level"></a>

### `item_at_level`

`function` | [gui/bui_items.c:1050](../../gui/bui_items.c#L1050)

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

<a id="child_cont_at_level"></a>

### `child_cont_at_level`

`function` | [gui/bui_items.c:1065](../../gui/bui_items.c#L1065)

```c
int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid)
```

The container on `bk`'s ancestor chain that is a DIRECT child of cid, or -1 when the run sits directly in cid.

That child is the nested container the item's content must be laid out by.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `bk` | `rd_block *` |  |  |
| `cid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`nested_cont_basis`](#nested_cont_basis)

---

<a id="cont_in_view"></a>

### `cont_in_view`

`function` | [gui/bui_items.c:1084](../../gui/bui_items.c#L1084)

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

---

<a id="root_cont_of"></a>

### `root_cont_of`

`function` | [gui/bui_items.c:1098](../../gui/bui_items.c#L1098)

```c
int root_cont_of(const rd_doc *doc, int cid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `cid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`root_cont_in`](#root_cont_in)

---

<a id="box_under"></a>

### `box_under`

`function` | [gui/bui_items.c:1109](../../gui/bui_items.c#L1109)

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

`function` | [gui/bui_items.c:1120](../../gui/bui_items.c#L1120)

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

> **Inherited:** Documentation from [`box_inside_item`](#box_inside_item) (gui/bui_shared.h:318).

*Calls:* [`box_under`](#box_under)

---

<a id="root_cont_in"></a>

### `root_cont_in`

`function` | [gui/bui_items.c:1130](../../gui/bui_items.c#L1130)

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
