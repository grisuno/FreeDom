# `gui/bui_control.c`

> Source: [gui/bui_control.c:1](../../gui/bui_control.c#L1) | language `c` | coverage 94.1% | [API index](../index.md)

bui_control -- native form controls: their font, sizes and painting.

## Contents

- **Functions:** [`input_box_width`](#input_box_width), [`input_field_width`](#input_field_width), [`field_chars_width`](#field_chars_width), [`field_text_height`](#field_text_height), [`control_pad`](#control_pad), [`select_box_width`](#select_box_width), [`control_font`](#control_font), [`button_box_width`](#button_box_width), [`control_atom_box`](#control_atom_box), [`control_content_width`](#control_content_width), [`control_atom_width`](#control_atom_width), [`paint_button_face`](#paint_button_face), [`set_rgb`](#set_rgb), [`set_rgb`](#set_rgb), [`field_paint`](#field_paint)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_control_c__input_field_width(["input_field_width"])
    n_gui_bui_control_c__field_chars_width(["field_chars_width"])
    n_gui_bui_control_c__control_font(["control_font"])
    n_gui_bui_control_c__select_box_width(["select_box_width"])
    n_gui_bui_control_c__button_box_width(["button_box_width"])
    n_gui_bui_control_c__control_content_width(["control_content_width"])
    n_gui_bui_control_c__input_box_width(["input_box_width"])
    n_gui_bui_control_c__control_atom_width(["control_atom_width"])
    n_gui_bui_control_c__paint_button_face(["paint_button_face"])
    n_gui_bui_control_c__set_rgb(["set_rgb"])
    n_gui_bui_control_c__set_rgb_306(["set_rgb"])
    n_gui_bui_shared_h__files_width["bui_shared.files_width"]
    n_gui_bui_shared_h__measure_slice["bui_shared.measure_slice"]
    n_gui_bui_shared_h__select_rows["bui_shared.select_rows"]
    n_gui_bui_shared_h__content_font_ex["bui_shared.content_font_ex"]
    n_gui_bui_shared_h__box_edge_px["bui_shared.box_edge_px"]
    n_gui_bui_shared_h__box_pad_px["bui_shared.box_pad_px"]
    n_gui_bui_shared_h__box_path4["bui_shared.box_path4"]
    n_gui_bui_control_c__input_field_width --> n_gui_bui_control_c__field_chars_width
    n_gui_bui_control_c__field_chars_width --> n_gui_bui_control_c__control_font
    n_gui_bui_control_c__select_box_width --> n_gui_bui_control_c__control_font
    n_gui_bui_control_c__button_box_width --> n_gui_bui_control_c__control_font
    n_gui_bui_control_c__control_content_width --> n_gui_bui_control_c__button_box_width
    n_gui_bui_control_c__control_content_width --> n_gui_bui_control_c__control_font
    n_gui_bui_control_c__control_content_width --> n_gui_bui_control_c__field_chars_width
    n_gui_bui_control_c__control_content_width --> n_gui_bui_control_c__input_box_width
    n_gui_bui_control_c__control_content_width --> n_gui_bui_control_c__select_box_width
    n_gui_bui_control_c__control_atom_width --> n_gui_bui_control_c__control_content_width
    n_gui_bui_control_c__paint_button_face --> n_gui_bui_control_c__set_rgb
    n_gui_bui_control_c__set_rgb_306 --> n_gui_bui_control_c__set_rgb
    n_gui_bui_control_c__input_field_width -.-> n_gui_bui_shared_h__files_width
    n_gui_bui_control_c__field_chars_width -.-> n_gui_bui_shared_h__measure_slice
    n_gui_bui_control_c__select_box_width -.-> n_gui_bui_shared_h__measure_slice
    n_gui_bui_control_c__select_box_width -.-> n_gui_bui_shared_h__select_rows
    n_gui_bui_control_c__control_font -.-> n_gui_bui_shared_h__content_font_ex
    n_gui_bui_control_c__button_box_width -.-> n_gui_bui_shared_h__measure_slice
    n_gui_bui_control_c__control_content_width -.-> n_gui_bui_shared_h__files_width
    n_gui_bui_control_c__control_content_width -.-> n_gui_bui_shared_h__measure_slice
    n_gui_bui_control_c__control_atom_width -.-> n_gui_bui_shared_h__box_edge_px
    n_gui_bui_control_c__control_atom_width -.-> n_gui_bui_shared_h__box_pad_px
    n_gui_bui_control_c__paint_button_face -.-> n_gui_bui_shared_h__box_path4
```

## Functions

<a id="input_box_width"></a>

### `input_box_width`

`function` | [gui/bui_control.c:11](../../gui/bui_control.c#L11)

```c
double input_box_width(double content_w)
```

Width of a painted text-input box: the preferred width clamped to the content.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `content_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`control_content_width`](#control_content_width)

---

<a id="input_field_width"></a>

### `input_field_width`

`function` | [gui/bui_control.c:32](../../gui/bui_control.c#L32)

```c
double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b, double content_w)
```

The painted width of a text-like control row (draw_input_row): the hit-test reads the same number, or a styled field only takes clicks on its first 180 px.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

*Calls:* [`field_chars_width`](#field_chars_width), [`files_width`](gui.bui_shared.h.md#files_width)

---

<a id="field_chars_width"></a>

### `field_chars_width`

`function` | [gui/bui_control.c:42](../../gui/bui_control.c#L42)

```c
double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b)
```

The content width of a text field: its characters (20 unless size/cols says otherwise) at the font's average advance, plus the slack Firefox keeps for a font of uneven glyphs.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |

**Returns:** `double`

*Calls:* [`control_font`](#control_font), [`measure_slice`](gui.bui_shared.h.md#measure_slice)

*Called by:* [`control_content_width`](#control_content_width), [`input_field_width`](#input_field_width)

---

<a id="field_text_height"></a>

### `field_text_height`

`function` | [gui/bui_control.c:57](../../gui/bui_control.c#L57)

```c
double field_text_height(const rd_block *b, double line_h)
```

The height of a field's text: one line, or the rows of a textarea. line_h is its font's.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `rd_block *` |  |  |
| `line_h` | `double` |  |  |

**Returns:** `double`

---

<a id="control_pad"></a>

### `control_pad`

`function` | [gui/bui_control.c:63](../../gui/bui_control.c#L63)

```c
void control_pad(const browser_window *w, const rd_block *b, double *px, double *py)
```

The native inset of a text field's content.

One with a box of its own has its padding there.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `px` | `double *` |  |  |
| `py` | `double *` |  |  |

---

<a id="select_box_width"></a>

### `select_box_width`

`function` | [gui/bui_control.c:70](../../gui/bui_control.c#L70)

```c
double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w)
```

A closed <select> is as wide as its widest option plus the arrow.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

*Calls:* [`control_font`](#control_font), [`measure_slice`](gui.bui_shared.h.md#measure_slice), [`select_rows`](gui.bui_shared.h.md#select_rows)

*Called by:* [`control_content_width`](#control_content_width)

---

<a id="control_font"></a>

### `control_font`

`function` | [gui/bui_control.c:87](../../gui/bui_control.c#L87)

```c
void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b)
```

Selects the font a native control's text is drawn in: the UA control font unless the author's cascade reached the control (render_doc carries it only under caps.css).

Layout, painter and hit-test all measure through here.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |

*Calls:* [`content_font_ex`](gui.bui_shared.h.md#content_font_ex)

*Called by:* [`button_box_width`](#button_box_width), [`control_content_width`](#control_content_width), [`field_chars_width`](#field_chars_width), [`select_box_width`](#select_box_width)

---

<a id="button_box_width"></a>

### `button_box_width`

`function` | [gui/bui_control.c:103](../../gui/bui_control.c#L103)

```c
double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w)
```

Width of a painted button: its label plus horizontal padding, clamped.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

*Calls:* [`control_font`](#control_font), [`measure_slice`](gui.bui_shared.h.md#measure_slice)

*Called by:* [`control_content_width`](#control_content_width)

---

<a id="control_atom_box"></a>

### `control_atom_box`

`function` | [gui/bui_control.c:114](../../gui/bui_control.c#L114)

```c
int control_atom_box(const rd_doc *doc, const rd_block *b)
```

The box of an author-styled control: an inline-block atom of its line, like the native one (HTML Rendering 15.5), or -1 when the control has no such box.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |

**Returns:** `int`

---

<a id="control_content_width"></a>

### `control_content_width`

`function` | [gui/bui_control.c:124](../../gui/bui_control.c#L124)

```c
double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w)
```

The max-content width of a control's content: what a line, a shrink-to-fit box and a flex item reserve for it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `avail_w` | `double` |  |  |

**Returns:** `double`

*Calls:* [`button_box_width`](#button_box_width), [`control_font`](#control_font), [`field_chars_width`](#field_chars_width), [`input_box_width`](#input_box_width), [`select_box_width`](#select_box_width), [`files_width`](gui.bui_shared.h.md#files_width), [`measure_slice`](gui.bui_shared.h.md#measure_slice)

*Called by:* [`control_atom_width`](#control_atom_width)

---

<a id="control_atom_width"></a>

### `control_atom_width`

`function` | [gui/bui_control.c:150](../../gui/bui_control.c#L150)

```c
double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w)
```

The outer width a styled control takes in its line.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `avail_w` | `double` |  |  |

**Returns:** `double`

*Calls:* [`control_content_width`](#control_content_width), [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px)

---

<a id="paint_button_face"></a>

### `paint_button_face`

`function` | [gui/bui_control.c:201](../../gui/bui_control.c#L201)

```c
void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y, double bw, double bh)
```

Firefox's UA face for a non-native button -- the same values PV_UA_CSS gives <button> -- unless the user forced the theme.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `bw` | `double` |  |  |
| `bh` | `double` |  |  |

*Calls:* [`set_rgb`](#set_rgb), [`box_path4`](gui.bui_shared.h.md#box_path4)

---

<a id="set_rgb"></a>

### `set_rgb`

`function` | [gui/bui_control.c:246](../../gui/bui_control.c#L246)

```c
else set_rgb(cr, (ui_rgb)
```

0xRRGGBB author colour -> theme RGB

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ui_rgb` |  |  |  |

**Returns:** `else`

> **Inherited:** Documentation from [`set_rgb`](#set_rgb) (gui/browser_ui_internal.h:121).

*Called by:* [`paint_button_face`](#paint_button_face), [`set_rgb`](#set_rgb)

---

<a id="set_rgb"></a>

### `set_rgb`

`function` | [gui/bui_control.c:306](../../gui/bui_control.c#L306)

```c
else set_rgb(cr, (ui_rgb)
```

0xRRGGBB author colour -> theme RGB

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ui_rgb` |  |  |  |

**Returns:** `else`

> **Inherited:** Documentation from [`set_rgb`](#set_rgb) (gui/browser_ui_internal.h:121).

*Calls:* [`set_rgb`](#set_rgb)

---

<a id="field_paint"></a>

### `field_paint`

`function` | [gui/bui_control.c:544](../../gui/bui_control.c#L544)

```c
field_paint(cr, w, b, focused, author_face, (field_box)
```

the text field that has the keyboard, or NULL

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `field_box` |  |  |  |

> **Inherited:** Documentation from [`field_paint`](#field_paint) (gui/bui_shared.h:125).

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_control.c:6](../../gui/bui_control.c#L6)

```c
#define _GNU_SOURCE
```

---
