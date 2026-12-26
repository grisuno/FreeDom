# `gui/bui_border.c`

> Source: [gui/bui_border.c:1](../../gui/bui_border.c#L1) | language `c` | coverage 37.5% | [API index](../index.md)

bui_border -- the four borders of a box (CSS Backgrounds 3 section 5).

## Contents

- **Functions:** [`border_default_color`](#border_default_color), [`paint_box_borders`](#paint_box_borders), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash)
- **Macros:** [`BEVEL_BLACK`](#bevel_black)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_border_c__paint_box_borders(["paint_box_borders"])
    n_gui_bui_border_c__border_default_color(["border_default_color"])
    n_gui_bui_border_c__cairo_set_dash(["cairo_set_dash"])
    n_gui_bui_border_c__cairo_set_dash_142(["cairo_set_dash"])
    n_gui_bui_border_c__cairo_set_dash_188(["cairo_set_dash"])
    n_gui_bui_border_c__cairo_set_dash_191(["cairo_set_dash"])
    n_gui_bui_shared_h__box_edge_px["bui_shared.box_edge_px"]
    n_gui_bui_shared_h__box_line_visible["bui_shared.box_line_visible"]
    n_gui_bui_shared_h__box_path["bui_shared.box_path"]
    n_gui_bui_shared_h__box_path4["bui_shared.box_path4"]
    n_gui_bui_shared_h__set_packed_rgba["bui_shared.set_packed_rgba"]
    n_gui_bui_border_c__paint_box_borders --> n_gui_bui_border_c__border_default_color
    n_gui_bui_border_c__paint_box_borders --> n_gui_bui_border_c__cairo_set_dash
    n_gui_bui_border_c__cairo_set_dash_142 --> n_gui_bui_border_c__cairo_set_dash
    n_gui_bui_border_c__cairo_set_dash_188 --> n_gui_bui_border_c__cairo_set_dash
    n_gui_bui_border_c__cairo_set_dash_191 --> n_gui_bui_border_c__cairo_set_dash
    n_gui_bui_border_c__paint_box_borders -.-> n_gui_bui_shared_h__box_edge_px
    n_gui_bui_border_c__paint_box_borders -.-> n_gui_bui_shared_h__box_line_visible
    n_gui_bui_border_c__paint_box_borders -.-> n_gui_bui_shared_h__box_path
    n_gui_bui_border_c__paint_box_borders -.-> n_gui_bui_shared_h__box_path4
    n_gui_bui_border_c__paint_box_borders -.-> n_gui_bui_shared_h__set_packed_rgba
```

## Functions

<a id="border_default_color"></a>

### `border_default_color`

`function` | [gui/bui_border.c:9](../../gui/bui_border.c#L9)

```c
int border_default_color(const ui_theme *th)
```

The colour of a border or outline the author gave none and no ancestor gave a [`color`](include.css.h.md#color).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `th` | `ui_theme *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`border_default_color`](#border_default_color) (gui/bui_shared.h:748).

*Called by:* [`paint_box_borders`](#paint_box_borders)

---

<a id="paint_box_borders"></a>

### `paint_box_borders`

`function` | [gui/bui_border.c:107](../../gui/bui_border.c#L107)

```c
void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h, double rad, const double radius_c[4], const ui_theme *th)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `bx` | `rc_box *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `rad` | `double` |  |  |
| `radius_c` | `double [4]` |  |  |
| `th` | `ui_theme *` |  |  |

*Calls:* [`border_default_color`](#border_default_color), [`cairo_set_dash`](#cairo_set_dash), [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_line_visible`](gui.bui_shared.h.md#box_line_visible), [`box_path`](gui.bui_shared.h.md#box_path), [`box_path4`](gui.bui_shared.h.md#box_path4), [`set_packed_rgba`](gui.bui_shared.h.md#set_packed_rgba)

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/bui_border.c:139](../../gui/bui_border.c#L139)

```c
cairo_set_dash(cr, (double[])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `double` |  |  |  |

*Called by:* [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`paint_box_borders`](#paint_box_borders)

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/bui_border.c:142](../../gui/bui_border.c#L142)

```c
cairo_set_dash(cr, (double[])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `double` |  |  |  |

*Calls:* [`cairo_set_dash`](#cairo_set_dash)

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/bui_border.c:188](../../gui/bui_border.c#L188)

```c
cairo_set_dash(cr, (double[])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `double` |  |  |  |

*Calls:* [`cairo_set_dash`](#cairo_set_dash)

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/bui_border.c:191](../../gui/bui_border.c#L191)

```c
cairo_set_dash(cr, (double[])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `double` |  |  |  |

*Calls:* [`cairo_set_dash`](#cairo_set_dash)

---

## Macros

<a id="bevel_black"></a>

### `BEVEL_BLACK`

`macro` | [gui/bui_border.c:16](../../gui/bui_border.c#L16)

```c
#define BEVEL_BLACK
```

Channel value up to which a colour is black for a bevel: the theme's own text colour included.

---
