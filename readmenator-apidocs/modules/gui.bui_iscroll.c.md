# `gui/bui_iscroll.c`

> Source: [gui/bui_iscroll.c:1](../../gui/bui_iscroll.c#L1) | language `c` | coverage 65.2% | [API index](../index.md)

## Contents

- **Structs:** [`scroller`](#scroller), [`apply_ctx`](#apply_ctx), [`held_thumb`](#held_thumb)
- **Type Aliases:** [`bottom`](#bottom)
- **Functions:** [`iscroll_container`](#iscroll_container), [`iscroll_out_of_view`](#iscroll_out_of_view), [`iscroll_misses`](#iscroll_misses), [`page_layout_at`](#page_layout_at), [`page_layout_count`](#page_layout_count), [`iscroll_apply`](#iscroll_apply), [`iscroll_views`](#iscroll_views), [`iscroll_by`](#iscroll_by), [`iscroll_move`](#iscroll_move), [`iscroll_step`](#iscroll_step), [`iscroll_page`](#iscroll_page), [`iscroll_settle`](#iscroll_settle), [`iscroll_request`](#iscroll_request), [`iscroll_reveal`](#iscroll_reveal), [`iscroll_press`](#iscroll_press), [`iscroll_drag_to`](#iscroll_drag_to), [`iscroll_paint_thumb`](#iscroll_paint_thumb)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class bottom
    <<type_alias>> bottom
    class scroller
    <<struct>> scroller
    class apply_ctx
    <<struct>> apply_ctx
    class held_thumb
    <<struct>> held_thumb
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_iscroll_c__iscroll_by(["iscroll_by"])
    n_gui_bui_iscroll_c__iscroll_step(["iscroll_step"])
    n_gui_bui_iscroll_c__iscroll_settle(["iscroll_settle"])
    n_gui_bui_iscroll_c__page_layout_count(["page_layout_count"])
    n_gui_bui_iscroll_c__iscroll_request(["iscroll_request"])
    n_gui_bui_iscroll_c__iscroll_page(["iscroll_page"])
    n_gui_bui_iscroll_c__iscroll_drag_to(["iscroll_drag_to"])
    n_gui_bui_shared_h__box_at_point["bui_shared.box_at_point"]
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_iscroll_c__iscroll_reveal(["iscroll_reveal"])
    n_gui_bui_shared_h__box_edge_px["bui_shared.box_edge_px"]
    n_gui_bui_shared_h__ov_collect_chain["bui_shared.ov_collect_chain"]
    n_gui_bui_shared_h__page_gutter["bui_shared.page_gutter"]
    n_gui_bui_iscroll_c__iscroll_by --> n_gui_bui_iscroll_c__iscroll_step
    n_gui_bui_iscroll_c__iscroll_settle --> n_gui_bui_iscroll_c__page_layout_count
    n_gui_bui_iscroll_c__iscroll_request --> n_gui_bui_iscroll_c__iscroll_page
    n_gui_bui_iscroll_c__iscroll_drag_to --> n_gui_bui_iscroll_c__iscroll_step
    n_gui_bui_iscroll_c__iscroll_by -.-> n_gui_bui_shared_h__box_at_point
    n_gui_bui_iscroll_c__iscroll_by -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_iscroll_c__iscroll_step -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_iscroll_c__iscroll_step -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_iscroll_c__iscroll_request -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_iscroll_c__iscroll_reveal -.-> n_gui_bui_shared_h__box_edge_px
    n_gui_bui_iscroll_c__iscroll_reveal -.-> n_gui_bui_shared_h__ov_collect_chain
    n_gui_bui_iscroll_c__iscroll_reveal -.-> n_gui_bui_shared_h__page_gutter
    n_gui_bui_iscroll_c__iscroll_drag_to -.-> n_gui_bui_shared_h__box_edge_px
```

## Structs

<a id="scroller"></a>

### `scroller`

`struct` | [gui/bui_iscroll.c:29](../../gui/bui_iscroll.c#L29)

```c
typedef struct scroller { double move, top, bottom; int on; } scroller;
```

What one box of the document contributes while offsets are applied.

---

<a id="apply_ctx"></a>

### `apply_ctx`

`struct` | [gui/bui_iscroll.c:31](../../gui/bui_iscroll.c#L31)

```c
typedef struct apply_ctx
```

---

<a id="held_thumb"></a>

### `held_thumb`

`struct` `const` | [gui/bui_iscroll.c:350](../../gui/bui_iscroll.c#L350)

```c
typedef struct held_thumb { const rc_box *bx; double x, y, h; } held_thumb;
```

---

## Type Aliases

<a id="bottom"></a>

### `bottom`

`type_alias` | [gui/bui_iscroll.c:29](../../gui/bui_iscroll.c#L29)

```c
typedef struct scroller { double move, top, bottom;
```

What one box of the document contributes while offsets are applied.

---

## Functions

<a id="iscroll_container"></a>

### `iscroll_container`

`function` | [gui/bui_iscroll.c:14](../../gui/bui_iscroll.c#L14)

```c
int iscroll_container(const pv_box_def *d)
```

A visible axis next to one that is not computes to auto (CSS Overflow 3 section 3.1).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |

**Returns:** `int`

---

<a id="iscroll_out_of_view"></a>

### `iscroll_out_of_view`

`function` | [gui/bui_iscroll.c:20](../../gui/bui_iscroll.c#L20)

```c
int iscroll_out_of_view(const rc_view *v, double top, double h)
```

Nothing of [top, top + h) is in sight / y is out of sight.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `rc_view *` |  |  |
| `top` | `double` |  |  |
| `h` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`iscroll_out_of_view`](#iscroll_out_of_view) (gui/bui_shared.h:795).

---

<a id="iscroll_misses"></a>

### `iscroll_misses`

`function` | [gui/bui_iscroll.c:24](../../gui/bui_iscroll.c#L24)

```c
int iscroll_misses(const rc_view *v, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `rc_view *` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="page_layout_at"></a>

### `page_layout_at`

`function` | [gui/bui_iscroll.c:57](../../gui/bui_iscroll.c#L57)

```c
rc_layout *page_layout_at(rc_layout *L, size_t i, int *anchor, double *dy)
```

Every layout of the page: its own (i = 0) and the ones of its out-of-flow boxes.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `i` | `size_t` |  |  |
| `anchor` | `int *` |  |  |
| `dy` | `double *` |  |  |

**Returns:** `rc_layout *`

---

<a id="page_layout_count"></a>

### `page_layout_count`

`function` | [gui/bui_iscroll.c:67](../../gui/bui_iscroll.c#L67)

```c
size_t page_layout_count(const rc_layout *L)
```

Every layout of a page: its own (i = 0, *anchor = -1) and those of its out-of-flow boxes, *dy down.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`page_layout_count`](#page_layout_count) (gui/bui_shared.h:803).

*Called by:* [`iscroll_settle`](#iscroll_settle)

---

<a id="iscroll_apply"></a>

### `iscroll_apply`

`function` | [gui/bui_iscroll.c:143](../../gui/bui_iscroll.c#L143)

```c
int iscroll_apply(const browser_window *w, rc_layout *L, int fresh)
```

In place and by difference, so a turn of the wheel costs no layout.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `fresh` | `int` |  |  |

**Returns:** `int`

---

<a id="iscroll_views"></a>

### `iscroll_views`

`function` | [gui/bui_iscroll.c:154](../../gui/bui_iscroll.c#L154)

```c
void iscroll_views(const browser_window *w, rc_layout *L)
```

What each container leaves in sight, again: something else moved the finished layout.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |

> **Inherited:** Documentation from [`iscroll_views`](#iscroll_views) (gui/bui_shared.h:801).

---

<a id="iscroll_by"></a>

### `iscroll_by`

`function` | [gui/bui_iscroll.c:189](../../gui/bui_iscroll.c#L189)

```c
int iscroll_by(browser_window *w, double px, double py, double delta, int animate)
```

Scrolls the innermost container under the point that can still move by delta: 0 = none, the page's.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |
| `delta` | `double` |  |  |
| `animate` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`iscroll_by`](#iscroll_by) (gui/bui_shared.h:809).

*Calls:* [`iscroll_step`](#iscroll_step), [`box_at_point`](gui.bui_shared.h.md#box_at_point), [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="iscroll_move"></a>

### `iscroll_move`

`function` | [gui/bui_iscroll.c:206](../../gui/bui_iscroll.c#L206)

```c
int iscroll_move(browser_window *w, rc_layout *L, int bid, double delta)
```

The same at once, for box bid of a layout that is not the window's: only the offset is set.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `bid` | `int` |  |  |
| `delta` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`iscroll_move`](#iscroll_move) (gui/bui_shared.h:811).

---

<a id="iscroll_step"></a>

### `iscroll_step`

`function` | [gui/bui_iscroll.c:214](../../gui/bui_iscroll.c#L214)

```c
void iscroll_step(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw)

*Called by:* [`iscroll_by`](#iscroll_by), [`iscroll_drag_to`](#iscroll_drag_to)

---

<a id="iscroll_page"></a>

### `iscroll_page`

`function` | [gui/bui_iscroll.c:219](../../gui/bui_iscroll.c#L219)

```c
void iscroll_page(browser_window *w)
```

Forgets the offsets of the previous document.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`iscroll_page`](#iscroll_page) (gui/bui_shared.h:814).

*Called by:* [`iscroll_request`](#iscroll_request)

---

<a id="iscroll_settle"></a>

### `iscroll_settle`

`function` | [gui/bui_iscroll.c:226](../../gui/bui_iscroll.c#L226)

```c
void iscroll_settle(browser_window *w, const rc_layout *L)
```

What the content left of an offset asked for: the page never keeps one past its end.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |

> **Inherited:** Documentation from [`iscroll_settle`](#iscroll_settle) (gui/bui_shared.h:816).

*Calls:* [`page_layout_count`](#page_layout_count)

---

<a id="iscroll_request"></a>

### `iscroll_request`

`function` | [gui/bui_iscroll.c:244](../../gui/bui_iscroll.c#L244)

```c
void iscroll_request(browser_window *w, const dom_node_id *pairs, size_t n)
```

n (node, offset) pairs a script asked for.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `pairs` | `dom_node_id *` |  |  |
| `n` | `size_t` |  |  |

> **Inherited:** Documentation from [`iscroll_request`](#iscroll_request) (gui/bui_shared.h:818).

*Calls:* [`iscroll_page`](#iscroll_page), [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="iscroll_reveal"></a>

### `iscroll_reveal`

`function` | [gui/bui_iscroll.c:274](../../gui/bui_iscroll.c#L274)

```c
int iscroll_reveal(browser_window *w, rc_layout *L, const srq_req *r, const dom_node_id *h, double *top, double *bottom)
```

Brings [*top, *bottom] of the element the request names into view inside every container around it, and moves both to where that leaves it.

1 when a container moved.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `r` | `srq_req *` |  |  |
| `h` | `dom_node_id *` |  |  |
| `top` | `double *` |  |  |
| `bottom` | `double *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`iscroll_reveal`](#iscroll_reveal) (gui/bui_shared.h:821).

*Calls:* [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`ov_collect_chain`](gui.bui_shared.h.md#ov_collect_chain), [`page_gutter`](gui.bui_shared.h.md#page_gutter)

---

<a id="iscroll_press"></a>

### `iscroll_press`

`function` | [gui/bui_iscroll.c:371](../../gui/bui_iscroll.c#L371)

```c
int iscroll_press(browser_window *w)
```

A press on that thumb takes hold of it (1); the pointer then carries it until released.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`iscroll_press`](#iscroll_press) (gui/bui_shared.h:824).

---

<a id="iscroll_drag_to"></a>

### `iscroll_drag_to`

`function` | [gui/bui_iscroll.c:381](../../gui/bui_iscroll.c#L381)

```c
void iscroll_drag_to(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`iscroll_step`](#iscroll_step), [`box_edge_px`](gui.bui_shared.h.md#box_edge_px)

---

<a id="iscroll_paint_thumb"></a>

### `iscroll_paint_thumb`

`function` | [gui/bui_iscroll.c:391](../../gui/bui_iscroll.c#L391)

```c
void iscroll_paint_thumb(cairo_t *cr, browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_iscroll.c:6](../../gui/bui_iscroll.c#L6)

```c
#define _GNU_SOURCE
```

---
