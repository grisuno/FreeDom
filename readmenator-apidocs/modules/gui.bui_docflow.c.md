# `gui/bui_docflow.c`

> Source: [gui/bui_docflow.c:1](../../gui/bui_docflow.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`count`](#count), [`approximation`](#approximation), [`it`](#it), [`margin`](#margin), [`page`](#page), [`position_doc`](#position_doc), [`one`](#one), [`defer_root_of`](#defer_root_of), [`defer_wants`](#defer_wants), [`input_box_width`](#input_box_width), [`input_field_width`](#input_field_width), [`select_box_width`](#select_box_width), [`button_box_width`](#button_box_width), [`rd_build`](#rd_build), [`blit_image_box`](#blit_image_box), [`paint_image_row`](#paint_image_row)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_docflow_c__defer_wants(["defer_wants"])
    n_gui_bui_docflow_c__defer_root_of(["defer_root_of"])
    n_gui_bui_docflow_c__input_field_width(["input_field_width"])
    n_gui_bui_docflow_c__input_box_width(["input_box_width"])
    n_gui_bui_docflow_c__select_box_width(["select_box_width"])
    n_gui_bui_docflow_c__paint_image_row(["paint_image_row"])
    n_gui_bui_docflow_c__blit_image_box(["blit_image_box"])
    n_gui_bui_docflow_c__approximation(["approximation"])
    n_gui_bui_shared_h__box_edge_px["bui_shared.box_edge_px"]
    n_gui_bui_shared_h__box_pad_px["bui_shared.box_pad_px"]
    n_gui_bui_shared_h__layout_doc["bui_shared.layout_doc"]
    n_src_box_tree_c__bt_oof_avail["box_tree.bt_oof_avail"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_gui_bui_docflow_c__button_box_width(["button_box_width"])
    n_gui_bui_shared_h__content_font["bui_shared.content_font"]
    n_gui_bui_shared_h__measure_slice["bui_shared.measure_slice"]
    n_gui_bui_shared_h__find_image["bui_shared.find_image"]
    n_include_css_h__CSS_OBJPOS_X["css.CSS_OBJPOS_X"]
    n_include_css_h__CSS_OBJPOS_Y["css.CSS_OBJPOS_Y"]
    n_gui_bui_load_c__replaced_edges["bui_load.replaced_edges"]
    n_gui_bui_shared_h__blit_video_frame["bui_shared.blit_video_frame"]
    n_gui_bui_shared_h__block_text_style["bui_shared.block_text_style"]
    n_gui_bui_shared_h__draw_slice["bui_shared.draw_slice"]
    n_gui_bui_shared_h__image_row_rect["bui_shared.image_row_rect"]
    n_gui_bui_shared_h__paint_replaced_frame["bui_shared.paint_replaced_frame"]
    n_gui_bui_shared_h__placeholder_display_size["bui_shared.placeholder_display_size"]
    n_gui_bui_shared_h__repl_edges_x["bui_shared.repl_edges_x"]
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp"]
    n_gui_bui_docflow_c__defer_wants --> n_gui_bui_docflow_c__defer_root_of
    n_gui_bui_docflow_c__input_field_width --> n_gui_bui_docflow_c__input_box_width
    n_gui_bui_docflow_c__select_box_width --> n_gui_bui_docflow_c__input_box_width
    n_gui_bui_docflow_c__paint_image_row --> n_gui_bui_docflow_c__blit_image_box
    n_gui_bui_docflow_c__approximation -.-> n_gui_bui_shared_h__box_edge_px
    n_gui_bui_docflow_c__approximation -.-> n_gui_bui_shared_h__box_pad_px
    n_gui_bui_docflow_c__approximation -.-> n_gui_bui_shared_h__layout_doc
    n_gui_bui_docflow_c__approximation -.-> n_src_box_tree_c__bt_oof_avail
    n_gui_bui_docflow_c__approximation -.-> n_src_wamr_glue_c__memcpy
    n_gui_bui_docflow_c__button_box_width -.-> n_gui_bui_shared_h__content_font
    n_gui_bui_docflow_c__button_box_width -.-> n_gui_bui_shared_h__measure_slice
    n_gui_bui_docflow_c__blit_image_box -.-> n_gui_bui_shared_h__find_image
    n_gui_bui_docflow_c__blit_image_box -.-> n_include_css_h__CSS_OBJPOS_X
    n_gui_bui_docflow_c__blit_image_box -.-> n_include_css_h__CSS_OBJPOS_Y
    n_gui_bui_docflow_c__paint_image_row -.-> n_gui_bui_load_c__replaced_edges
    n_gui_bui_docflow_c__paint_image_row -.-> n_gui_bui_shared_h__blit_video_frame
    n_gui_bui_docflow_c__paint_image_row -.-> n_gui_bui_shared_h__block_text_style
    n_gui_bui_docflow_c__paint_image_row -.-> n_gui_bui_shared_h__content_font
    n_gui_bui_docflow_c__paint_image_row -.-> n_gui_bui_shared_h__draw_slice
    n_gui_bui_docflow_c__paint_image_row -.-> n_gui_bui_shared_h__image_row_rect
    n_gui_bui_docflow_c__paint_image_row -.-> n_gui_bui_shared_h__paint_replaced_frame
    n_gui_bui_docflow_c__paint_image_row -.-> n_gui_bui_shared_h__placeholder_display_size
    n_gui_bui_docflow_c__paint_image_row -.-> n_gui_bui_shared_h__repl_edges_x
    n_gui_bui_docflow_c__paint_image_row -.-> n_gui_bui_tabs_c__strcmp
```

## Functions

<a id="count"></a>

### `count`

`function` | [gui/bui_docflow.c:17](../../gui/bui_docflow.c#L17)

```c
* the box count (a hostile parent cycle terminates). */ static int oof_depth(const rd_doc *doc, s...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `terminates` | `a hostile parent cycle` |  |  |

**Returns:** `* the box`

---

<a id="approximation"></a>

### `approximation`

`function` | [gui/bui_docflow.c:36](../../gui/bui_docflow.c#L36)

```c
* anchors on the Stage 2d approximation (fail-open: content never vanishes). */ static void oof_s...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vanishes` | `fail-open: content never` |  |  |

**Returns:** `* anchors on the Stage 2d`

*Calls:* [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px), [`layout_doc`](gui.bui_shared.h.md#layout_doc), [`bt_oof_avail`](src.box_tree.c.md#bt_oof_avail), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="it"></a>

### `it`

`function` | [gui/bui_docflow.c:174](../../gui/bui_docflow.c#L174)

```c
* can make layout_doc open boxes above it (the page's <body>, a nav wrapper);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wrapper` | `the page's <body>, a nav` |  |  |

**Returns:** `* can make layout_doc boxes above`

---

<a id="margin"></a>

### `margin`

`function` | [gui/bui_docflow.c:204](../../gui/bui_docflow.c#L204)

```c
* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the vertical axis. */ int right_anchored = (bd->inset_left == PV_LEN_UNSET || bd->inset_left
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `point` | `the margin box starts at the anchor` |  |  |

**Returns:** `* own left`

*Called by:* [`RC_FLOAT_FIT_MIN`](gui.bui_layout.h.md#rc_float_fit_min)

---

<a id="page"></a>

### `page`

`function` | [gui/bui_docflow.c:254](../../gui/bui_docflow.c#L254)

```c
* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no * in-flo...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `skin` | `Wikipedia's Vector` |  |  |

**Returns:** `* such a`

---

<a id="position_doc"></a>

### `position_doc`

`function` | [gui/bui_docflow.c:270](../../gui/bui_docflow.c#L270)

```c
void position_doc(cairo_t *cr, const browser_window *w, double content_w, double vp_h, rc_layout *L)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `content_w` | `double` |  |  |
| `vp_h` | `double` |  |  |
| `L` | `rc_layout *` |  |  |

---

<a id="one"></a>

### `one`

`function` | [gui/bui_docflow.c:368](../../gui/bui_docflow.c#L368)

```c
* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its label PLUS its padding). */ double sw = box_shrink_width(cr, w, th, doc, i, anchor);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `padding` | `` a padded * `<a display:flex>` entry is as wide as its label PLUS its `` |  |  |

**Returns:** `* the padding of the boxes between the text and this`

---

<a id="defer_root_of"></a>

### `defer_root_of`

`function` | [gui/bui_docflow.c:458](../../gui/bui_docflow.c#L458)

```c
int defer_root_of(const rc_layout *L, int bid)
```

The deferred root (see rc_layout.defer_root) of box `bid`, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `bid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`defer_wants`](#defer_wants)

---

<a id="defer_wants"></a>

### `defer_wants`

`function` | [gui/bui_docflow.c:466](../../gui/bui_docflow.c#L466)

```c
int defer_wants(const rc_layout *L, int bid, int only_root)
```

Whether an in-flow item owned by box `bid` is painted in the pass that serves `only_root`: -1 is the normal in-flow pass (everything not deferred), a root is the deferred pass for exactly that subtree.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `bid` | `int` |  |  |
| `only_root` | `int` |  |  |

**Returns:** `int`

*Calls:* [`defer_root_of`](#defer_root_of)

---

<a id="input_box_width"></a>

### `input_box_width`

`function` | [gui/bui_docflow.c:472](../../gui/bui_docflow.c#L472)

```c
double input_box_width(double content_w)
```

Width of a painted text-input box: the preferred width clamped to the content.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `content_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`input_field_width`](#input_field_width), [`select_box_width`](#select_box_width)

---

<a id="input_field_width"></a>

### `input_field_width`

`function` | [gui/bui_docflow.c:493](../../gui/bui_docflow.c#L493)

```c
double input_field_width(const browser_window *w, const rd_block *b, double content_w)
```

The painted width of a text-like control row (draw_input_row): the hit-test reads the same number, or a styled field only takes clicks on its first 180 px.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

*Calls:* [`input_box_width`](#input_box_width)

---

<a id="select_box_width"></a>

### `select_box_width`

`function` | [gui/bui_docflow.c:497](../../gui/bui_docflow.c#L497)

```c
double select_box_width(double content_w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `content_w` | `double` |  |  |

**Returns:** `double`

*Calls:* [`input_box_width`](#input_box_width)

---

<a id="button_box_width"></a>

### `button_box_width`

`function` | [gui/bui_docflow.c:502](../../gui/bui_docflow.c#L502)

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

*Calls:* [`content_font`](gui.bui_shared.h.md#content_font), [`measure_slice`](gui.bui_shared.h.md#measure_slice)

---

<a id="rd_build"></a>

### `rd_build`

`function` | [gui/bui_docflow.c:928](../../gui/bui_docflow.c#L928)

```c
* rd_build (-1 = auto/off -> theme caret). */ if (b->caret_color >= 0 && !w->force_theme) set_rgb(cr, rgb_from_packed(b->caret_color));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `-1` |  | `auto/off -> theme caret` |  |

**Returns:** `*`

---

<a id="blit_image_box"></a>

### `blit_image_box`

`function` | [gui/bui_docflow.c:943](../../gui/bui_docflow.c#L943)

```c
void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double dw, double dh)
```

Blits a decoded image into the (x, y, dw, dh) rect with the block's object-fit, scaling filter and clipping.

The size is the CALLER's (layout-resolved for rows, frag-recorded for atomic inlines): this function never re-resolves a % width, which would compound it against an already-resolved basis (tanda 42).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `dw` | `double` |  |  |
| `dh` | `double` |  |  |

*Calls:* [`find_image`](gui.bui_shared.h.md#find_image), [`CSS_OBJPOS_X`](include.css.h.md#css_objpos_x), [`CSS_OBJPOS_Y`](include.css.h.md#css_objpos_y)

*Called by:* [`paint_image_row`](#paint_image_row)

---

<a id="paint_image_row"></a>

### `paint_image_row`

`function` | [gui/bui_docflow.c:1035](../../gui/bui_docflow.c#L1035)

```c
void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w, double row_h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `left` | `double` |  |  |
| `ry` | `double` |  |  |
| `content_w` | `double` |  |  |
| `row_h` | `double` |  |  |

*Calls:* [`blit_image_box`](#blit_image_box), [`replaced_edges`](gui.bui_load.c.md#replaced_edges), [`blit_video_frame`](gui.bui_shared.h.md#blit_video_frame), [`block_text_style`](gui.bui_shared.h.md#block_text_style), [`content_font`](gui.bui_shared.h.md#content_font), [`draw_slice`](gui.bui_shared.h.md#draw_slice), [`image_row_rect`](gui.bui_shared.h.md#image_row_rect), [`paint_replaced_frame`](gui.bui_shared.h.md#paint_replaced_frame), [`placeholder_display_size`](gui.bui_shared.h.md#placeholder_display_size), [`repl_edges_x`](gui.bui_shared.h.md#repl_edges_x), [`strcmp`](gui.bui_tabs.c.md#strcmp), [`rgb_from_packed`](gui.bui_theme.c.md#rgb_from_packed) and 1 more

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_docflow.c:6](../../gui/bui_docflow.c#L6)

```c
#define _GNU_SOURCE
```

---
