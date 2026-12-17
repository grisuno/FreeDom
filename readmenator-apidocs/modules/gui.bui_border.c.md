# `gui/bui_border.c`

> Source: [gui/bui_border.c:1](../../gui/bui_border.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

bui_border -- the four borders of a box (CSS Backgrounds 3 section 5).

## Contents

- **Functions:** [`border_default_color`](#border_default_color), [`paint_box_borders`](#paint_box_borders), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`convention`](#convention), [`set_rgb`](#set_rgb)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_border_c__paint_box_borders(["paint_box_borders"])
    n_gui_bui_border_c__border_default_color(["border_default_color"])
    n_gui_bui_border_c__cairo_set_dash(["cairo_set_dash"])
    n_gui_bui_border_c__cairo_set_dash_119(["cairo_set_dash"])
    n_gui_bui_border_c__cairo_set_dash_165(["cairo_set_dash"])
    n_gui_bui_border_c__cairo_set_dash_168(["cairo_set_dash"])
    n_gui_bui_shared_h__box_edge_px["bui_shared.box_edge_px"]
    n_gui_bui_shared_h__box_line_visible["bui_shared.box_line_visible"]
    n_gui_bui_shared_h__box_path["bui_shared.box_path"]
    n_gui_bui_shared_h__box_path4["bui_shared.box_path4"]
    n_gui_bui_shared_h__set_packed_rgba["bui_shared.set_packed_rgba"]
    n_gui_bui_theme_c__rgb_from_packed["bui_theme.rgb_from_packed"]
    n_gui_bui_border_c__paint_box_borders --> n_gui_bui_border_c__border_default_color
    n_gui_bui_border_c__paint_box_borders --> n_gui_bui_border_c__cairo_set_dash
    n_gui_bui_border_c__cairo_set_dash_119 --> n_gui_bui_border_c__cairo_set_dash
    n_gui_bui_border_c__cairo_set_dash_165 --> n_gui_bui_border_c__cairo_set_dash
    n_gui_bui_border_c__cairo_set_dash_168 --> n_gui_bui_border_c__cairo_set_dash
    n_gui_bui_border_c__paint_box_borders -.-> n_gui_bui_shared_h__box_edge_px
    n_gui_bui_border_c__paint_box_borders -.-> n_gui_bui_shared_h__box_line_visible
    n_gui_bui_border_c__paint_box_borders -.-> n_gui_bui_shared_h__box_path
    n_gui_bui_border_c__paint_box_borders -.-> n_gui_bui_shared_h__box_path4
    n_gui_bui_border_c__paint_box_borders -.-> n_gui_bui_shared_h__set_packed_rgba
    n_gui_bui_border_c__paint_box_borders -.-> n_gui_bui_theme_c__rgb_from_packed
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

> **Inherited:** Documentation from [`border_default_color`](#border_default_color) (gui/bui_shared.h:403).

*Called by:* [`paint_box_borders`](#paint_box_borders)

---

<a id="paint_box_borders"></a>

### `paint_box_borders`

`function` | [gui/bui_border.c:82](../../gui/bui_border.c#L82)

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

*Calls:* [`border_default_color`](#border_default_color), [`cairo_set_dash`](#cairo_set_dash), [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_line_visible`](gui.bui_shared.h.md#box_line_visible), [`box_path`](gui.bui_shared.h.md#box_path), [`box_path4`](gui.bui_shared.h.md#box_path4), [`set_packed_rgba`](gui.bui_shared.h.md#set_packed_rgba), [`rgb_from_packed`](gui.bui_theme.c.md#rgb_from_packed)

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/bui_border.c:116](../../gui/bui_border.c#L116)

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

`function` | [gui/bui_border.c:119](../../gui/bui_border.c#L119)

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

`function` | [gui/bui_border.c:165](../../gui/bui_border.c#L165)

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

`function` | [gui/bui_border.c:168](../../gui/bui_border.c#L168)

```c
cairo_set_dash(cr, (double[])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `double` |  |  |  |

*Calls:* [`cairo_set_dash`](#cairo_set_dash)

---

<a id="convention"></a>

### `convention`

`function` | [gui/bui_border.c:188](../../gui/bui_border.c#L188)

```c
* on the 3D bevel convention (light top/left, dark right/bottom). */ int is_3d = (style == CSS_BST_GROOVE || style == CSS_BST_RIDGE || style == CSS_BST_INSET || style == CSS_BST_OUTSET);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `left` | `light top/` |  |  |
| `bottom` | `dark right/` |  |  |

**Returns:** `* on the 3D bevel`

---

<a id="set_rgb"></a>

### `set_rgb`

`function` | [gui/bui_border.c:202](../../gui/bui_border.c#L202)

```c
set_rgb(cr, (ui_rgb)
```

0xRRGGBB author colour -> theme RGB

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ui_rgb` |  |  |  |

> **Inherited:** Documentation from [`set_rgb`](#set_rgb) (gui/browser_ui_internal.h:120).

---
