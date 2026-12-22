# `gui/bui_xform.c`

> Source: [gui/bui_xform.c:1](../../gui/bui_xform.c#L1) | language `c` | coverage 63.6% | [API index](../index.md)

## Contents

- **Functions:** [`box_is_transformed`](#box_is_transformed), [`box_transform_matrix`](#box_transform_matrix), [`flow_matrix`](#flow_matrix), [`cull_band`](#cull_band), [`flow_span_shown`](#flow_span_shown), [`positioned_matrix`](#positioned_matrix), [`positioned_unproject`](#positioned_unproject), [`frag_matrix`](#frag_matrix), [`flow_unproject`](#flow_unproject)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_xform_c__flow_matrix(["flow_matrix"])
    n_gui_bui_xform_c__box_is_transformed(["box_is_transformed"])
    n_gui_bui_xform_c__box_transform_matrix(["box_transform_matrix"])
    n_gui_bui_xform_c__flow_span_shown(["flow_span_shown"])
    n_gui_bui_xform_c__cull_band(["cull_band"])
    n_gui_bui_xform_c__positioned_matrix(["positioned_matrix"])
    n_gui_bui_xform_c__positioned_unproject(["positioned_unproject"])
    n_gui_bui_xform_c__frag_matrix(["frag_matrix"])
    n_gui_bui_xform_c__flow_unproject(["flow_unproject"])
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_shared_h__ov_box_bounds["bui_shared.ov_box_bounds"]
    n_gui_bui_shared_h__box_within["bui_shared.box_within"]
    n_gui_bui_shared_h__row_owner_block_id["bui_shared.row_owner_block_id"]
    n_gui_bui_xform_c__flow_matrix --> n_gui_bui_xform_c__box_is_transformed
    n_gui_bui_xform_c__flow_matrix --> n_gui_bui_xform_c__box_transform_matrix
    n_gui_bui_xform_c__flow_span_shown --> n_gui_bui_xform_c__cull_band
    n_gui_bui_xform_c__flow_span_shown --> n_gui_bui_xform_c__flow_matrix
    n_gui_bui_xform_c__positioned_matrix --> n_gui_bui_xform_c__box_is_transformed
    n_gui_bui_xform_c__positioned_matrix --> n_gui_bui_xform_c__box_transform_matrix
    n_gui_bui_xform_c__positioned_matrix --> n_gui_bui_xform_c__flow_matrix
    n_gui_bui_xform_c__positioned_unproject --> n_gui_bui_xform_c__positioned_matrix
    n_gui_bui_xform_c__frag_matrix --> n_gui_bui_xform_c__flow_matrix
    n_gui_bui_xform_c__flow_unproject --> n_gui_bui_xform_c__flow_matrix
    n_gui_bui_xform_c__flow_matrix -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_xform_c__flow_matrix -.-> n_gui_bui_shared_h__ov_box_bounds
    n_gui_bui_xform_c__positioned_matrix -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_xform_c__frag_matrix -.-> n_gui_bui_shared_h__box_within
    n_gui_bui_xform_c__frag_matrix -.-> n_gui_bui_shared_h__row_owner_block_id
```

## Functions

<a id="box_is_transformed"></a>

### `box_is_transformed`

`function` | [gui/bui_xform.c:13](../../gui/bui_xform.c#L13)

```c
int box_is_transformed(const pv_box_def *d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |

**Returns:** `int`

*Called by:* [`flow_matrix`](#flow_matrix), [`positioned_matrix`](#positioned_matrix)

---

<a id="box_transform_matrix"></a>

### `box_transform_matrix`

`function` | [gui/bui_xform.c:41](../../gui/bui_xform.c#L41)

```c
int box_transform_matrix(const pv_box_def *def, double box_x, double box_y, double box_w, double box_h, cairo_matrix_t *m, int64_t elapsed_ms)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `def` | `pv_box_def *` |  |  |
| `box_x` | `double` |  |  |
| `box_y` | `double` |  |  |
| `box_w` | `double` |  |  |
| `box_h` | `double` |  |  |
| `m` | `cairo_matrix_t *` |  |  |
| `elapsed_ms` | `int64_t` |  |  |

**Returns:** `int`

*Called by:* [`flow_matrix`](#flow_matrix), [`positioned_matrix`](#positioned_matrix)

---

<a id="flow_matrix"></a>

### `flow_matrix`

`function` | [gui/bui_xform.c:168](../../gui/bui_xform.c#L168)

```c
int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin, cairo_matrix_t *m)
```

The matrix the transforms of box `id` and of the boxes around it (up to `stop`, exclusive; -1 = the page) put on what lies inside `id`, laid out in L at (left, origin): a transform moves the box and everything inside it (section 3).

FLOW_STILL leaves the identity in *m; FLOW_NOT_RENDERED: one of them is singular.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `id` | `int` |  |  |
| `stop` | `int` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `m` | `cairo_matrix_t *` |  |  |

**Returns:** `int`

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`ov_box_bounds`](gui.bui_shared.h.md#ov_box_bounds), [`box_is_transformed`](#box_is_transformed), [`box_transform_matrix`](#box_transform_matrix)

*Called by:* [`flow_span_shown`](#flow_span_shown), [`flow_unproject`](#flow_unproject), [`frag_matrix`](#frag_matrix), [`positioned_matrix`](#positioned_matrix)

---

<a id="cull_band"></a>

### `cull_band`

`function` | [gui/bui_xform.c:195](../../gui/bui_xform.c#L195)

```c
void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h)
```

The visible band [*y, *y + *h) as content painted under m sees it: the bounding box of the viewport taken back through the transform.

Testing rows where they were laid out instead dropped the lower half of every `top:50%; translateY(-50%)` dialog.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `cairo_matrix_t *` |  |  |
| `left` | `double` |  |  |
| `page_w` | `double` |  |  |
| `y` | `double *` |  |  |
| `h` | `double *` |  |  |

*Called by:* [`flow_span_shown`](#flow_span_shown)

---

<a id="flow_span_shown"></a>

### `flow_span_shown`

`function` | [gui/bui_xform.c:211](../../gui/bui_xform.c#L211)

```c
int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin, double page_w, double y, double h, double ink, double top, double band_h, cairo_matrix_t *m)
```

Whether the span [y, y + h) of box `id`, grown by `ink`, shows in the band [top, top + band_h) once the transforms of `id` and those around it moved it. *m gets that matrix (identity when none).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `id` | `int` |  |  |
| `stop` | `int` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `page_w` | `double` |  |  |
| `y` | `double` |  |  |
| `h` | `double` |  |  |
| `ink` | `double` |  |  |
| `top` | `double` |  |  |
| `band_h` | `double` |  |  |
| `m` | `cairo_matrix_t *` |  |  |

**Returns:** `int`

*Calls:* [`cull_band`](#cull_band), [`flow_matrix`](#flow_matrix)

---

<a id="positioned_matrix"></a>

### `positioned_matrix`

`function` | [gui/bui_xform.c:223](../../gui/bui_xform.c#L223)

```c
int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb, double left, double origin, cairo_matrix_t *m, int *any)
```

The transform paint_positioned_one puts on positioned box pb (its ancestors', then its own when it forms a group), as one matrix from its layout space to the window. *any = 0 when there is none (m is the identity).

`origin` already carries the pinned scroll. 0 when the box renders nothing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `pb` | `bt_positioned *` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `m` | `cairo_matrix_t *` |  |  |
| `any` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`box_is_transformed`](#box_is_transformed), [`box_transform_matrix`](#box_transform_matrix), [`flow_matrix`](#flow_matrix)

*Called by:* [`positioned_unproject`](#positioned_unproject)

---

<a id="positioned_unproject"></a>

### `positioned_unproject`

`function` | [gui/bui_xform.c:243](../../gui/bui_xform.c#L243)

```c
int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb, double left, double origin, double *px, double *py)
```

Maps the window point (*px, *py) into positioned box pb's untransformed layout space, so a hit lands on what is painted: a `top:50%; translateY(-50%)` login modal took every click half its height too high.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `pb` | `bt_positioned *` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `px` | `double *` |  |  |
| `py` | `double *` |  |  |

**Returns:** `int`

*Calls:* [`positioned_matrix`](#positioned_matrix)

---

<a id="frag_matrix"></a>

### `frag_matrix`

`function` | [gui/bui_xform.c:256](../../gui/bui_xform.c#L256)

```c
int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f, double left, double origin, cairo_matrix_t *m)
```

The transforms a fragment has beyond its row's: those of the inline-level boxes it sits in, up to the box that owns the row.

FLOW_STILL when it has none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `r` | `rc_row *` |  |  |
| `f` | `rc_frag *` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `m` | `cairo_matrix_t *` |  |  |

**Returns:** `int`

*Calls:* [`box_within`](gui.bui_shared.h.md#box_within), [`row_owner_block_id`](gui.bui_shared.h.md#row_owner_block_id), [`flow_matrix`](#flow_matrix)

---

<a id="flow_unproject"></a>

### `flow_unproject`

`function` | [gui/bui_xform.c:269](../../gui/bui_xform.c#L269)

```c
int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin, double *px, double *py)
```

Maps (*px, *py) into the space box `id`'s content was laid out in, back through its transforms and those around it up to `stop` (exclusive); 0 when it renders nothing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `id` | `int` |  |  |
| `stop` | `int` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `px` | `double *` |  |  |
| `py` | `double *` |  |  |

**Returns:** `int`

*Calls:* [`flow_matrix`](#flow_matrix)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_xform.c:7](../../gui/bui_xform.c#L7)

```c
#define _GNU_SOURCE
```

---
