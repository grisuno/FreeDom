# `gui/bui_replaced.c`

> Source: [gui/bui_replaced.c:1](../../gui/bui_replaced.c#L1) | language `c` | coverage 38.5% | [API index](../index.md)

## Contents

- **Structs:** [`svg_pics`](#svg_pics)
- **Functions:** [`replaced_edges`](#replaced_edges), [`repl_is_oof_root`](#repl_is_oof_root), [`repl_avail`](#repl_avail), [`repl_edges_x`](#repl_edges_x), [`repl_edges_y`](#repl_edges_y), [`repl_ascent`](#repl_ascent), [`repl_fx_begin`](#repl_fx_begin), [`repl_fx_end`](#repl_fx_end), [`svg_embedded`](#svg_embedded), [`paint_svg_box`](#paint_svg_box)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_replaced_c__repl_avail(["repl_avail"])
    n_gui_bui_replaced_c__repl_edges_x(["repl_edges_x"])
    n_gui_bui_replaced_c__paint_svg_box(["paint_svg_box"])
    n_gui_bui_replaced_c__repl_edges_y(["repl_edges_y"])
    n_gui_bui_replaced_c__repl_fx_begin(["repl_fx_begin"])
    n_gui_bui_replaced_c__repl_fx_end(["repl_fx_end"])
    n_gui_bui_replaced_c__replaced_edges(["replaced_edges"])
    n_gui_bui_shared_h__box_edge_px["bui_shared.box_edge_px"]
    n_gui_bui_shared_h__box_pad_px["bui_shared.box_pad_px"]
    n_gui_bui_replaced_c__repl_ascent(["repl_ascent"])
    n_include_page_view_h__PV_VALIGN_IS_LEN["page_view.PV_VALIGN_IS_LEN"]
    n_include_page_view_h__PV_VALIGN_PX["page_view.PV_VALIGN_PX"]
    n_gui_bui_shared_h__box_forms_stacking_context["bui_shared.box_forms_stacking_context"]
    n_gui_bui_shared_h__box_transform_matrix["bui_shared.box_transform_matrix"]
    n_gui_bui_shared_h__bui_group_begin["bui_shared.bui_group_begin"]
    n_gui_bui_shared_h__bui_paint_backdrop_blur["bui_shared.bui_paint_backdrop_blur"]
    n_gui_bui_shared_h__bui_group_end["bui_shared.bui_group_end"]
    n_gui_bui_replaced_c__svg_embedded(["svg_embedded"])
    n_src_svg_render_c__sv_parse["svg_render.sv_parse"]
    n_gui_bui_shared_h__paint_replaced_frame["bui_shared.paint_replaced_frame"]
    n_gui_bui_shared_h__repl_picture_clip["bui_shared.repl_picture_clip"]
    n_gui_bui_replaced_c__repl_avail --> n_gui_bui_replaced_c__repl_edges_x
    n_gui_bui_replaced_c__paint_svg_box --> n_gui_bui_replaced_c__repl_edges_x
    n_gui_bui_replaced_c__paint_svg_box --> n_gui_bui_replaced_c__repl_edges_y
    n_gui_bui_replaced_c__paint_svg_box --> n_gui_bui_replaced_c__repl_fx_begin
    n_gui_bui_replaced_c__paint_svg_box --> n_gui_bui_replaced_c__repl_fx_end
    n_gui_bui_replaced_c__paint_svg_box --> n_gui_bui_replaced_c__replaced_edges
    n_gui_bui_replaced_c__replaced_edges -.-> n_gui_bui_shared_h__box_edge_px
    n_gui_bui_replaced_c__replaced_edges -.-> n_gui_bui_shared_h__box_pad_px
    n_gui_bui_replaced_c__repl_ascent -.-> n_include_page_view_h__PV_VALIGN_IS_LEN
    n_gui_bui_replaced_c__repl_ascent -.-> n_include_page_view_h__PV_VALIGN_PX
    n_gui_bui_replaced_c__repl_fx_begin -.-> n_gui_bui_shared_h__box_forms_stacking_context
    n_gui_bui_replaced_c__repl_fx_begin -.-> n_gui_bui_shared_h__box_transform_matrix
    n_gui_bui_replaced_c__repl_fx_begin -.-> n_gui_bui_shared_h__bui_group_begin
    n_gui_bui_replaced_c__repl_fx_begin -.-> n_gui_bui_shared_h__bui_paint_backdrop_blur
    n_gui_bui_replaced_c__repl_fx_end -.-> n_gui_bui_shared_h__bui_group_end
    n_gui_bui_replaced_c__svg_embedded -.-> n_src_svg_render_c__sv_parse
    n_gui_bui_replaced_c__paint_svg_box -.-> n_gui_bui_shared_h__paint_replaced_frame
    n_gui_bui_replaced_c__paint_svg_box -.-> n_gui_bui_shared_h__repl_picture_clip
```

## Structs

<a id="svg_pics"></a>

### `svg_pics`

`struct` `const` | [gui/bui_replaced.c:178](../../gui/bui_replaced.c#L178)

```c
typedef struct svg_pics { const browser_window *w; const rd_block *b; } svg_pics;
```

---

## Functions

<a id="replaced_edges"></a>

### `replaced_edges`

`function` | [gui/bui_replaced.c:20](../../gui/bui_replaced.c#L20)

```c
repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |
| `cb_w` | `double` |  |  |

**Returns:** `repl_edges`

*Calls:* [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px)

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row), [`emit_replaced_row`](gui.bui_flow.c.md#emit_replaced_row), [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced), [`_GNU_SOURCE`](gui.bui_frame.c.md#_gnu_source), [`row`](gui.bui_items.c.md#row), [`flex_item_min_main`](gui.bui_minsize.c.md#flex_item_min_main), [`video_row_rect`](gui.bui_mse.c.md#video_row_rect), [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex), [`paint_svg_box`](#paint_svg_box)

---

<a id="repl_is_oof_root"></a>

### `repl_is_oof_root`

`function` | [gui/bui_replaced.c:47](../../gui/bui_replaced.c#L47)

```c
int repl_is_oof_root(const rd_doc *doc, const rd_block *b)
```

Whether b is the root of the out-of-flow subtree doc lays out: the column it is given already is its percentage of the containing block, as a flex item's is.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |

**Returns:** `int`

*Called by:* [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced)

---

<a id="repl_avail"></a>

### `repl_avail`

`function` | [gui/bui_replaced.c:53](../../gui/bui_replaced.c#L53)

```c
double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, int flexed)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |
| `e` | `repl_edges *` |  |  |
| `content_w` | `double` |  |  |
| `flexed` | `int` |  |  |

**Returns:** `double`

*Calls:* [`repl_edges_x`](#repl_edges_x)

---

<a id="repl_edges_x"></a>

### `repl_edges_x`

`function` | [gui/bui_replaced.c:65](../../gui/bui_replaced.c#L65)

```c
double repl_edges_x(const repl_edges *e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `repl_edges *` |  |  |

**Returns:** `double`

*Called by:* [`paint_svg_box`](#paint_svg_box), [`repl_avail`](#repl_avail)

---

<a id="repl_edges_y"></a>

### `repl_edges_y`

`function` | [gui/bui_replaced.c:69](../../gui/bui_replaced.c#L69)

```c
double repl_edges_y(const repl_edges *e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `repl_edges *` |  |  |

**Returns:** `double`

*Called by:* [`paint_svg_box`](#paint_svg_box)

---

<a id="repl_ascent"></a>

### `repl_ascent`

`function` | [gui/bui_replaced.c:128](../../gui/bui_replaced.c#L128)

```c
double repl_ascent(const rd_block *b, double h, double font_px)
```

The part of an inline picture h px tall (margin box) above the baseline: all of it, unless its vertical-align says otherwise (CSS 2.1 10.8.1).

`middle` is half the parent's x-height above the baseline; a length raises the bottom edge by that much.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `rd_block *` |  |  |
| `h` | `double` |  |  |
| `font_px` | `double` |  |  |

**Returns:** `double`

*Calls:* [`PV_VALIGN_IS_LEN`](include.page_view.h.md#pv_valign_is_len), [`PV_VALIGN_PX`](include.page_view.h.md#pv_valign_px)

---

<a id="repl_fx_begin"></a>

### `repl_fx_begin`

`function` | [gui/bui_replaced.c:139](../../gui/bui_replaced.c#L139)

```c
int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e, double x, double y, double cw, double ch, repl_fx *fx)
```

Opens the group a replaced element composes in; repl_fx_end closes it.

(x, y, cw, ch) is the picture. Returns 0 when the element renders nothing (a singular transform).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `e` | `repl_edges *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `cw` | `double` |  |  |
| `ch` | `double` |  |  |
| `fx` | `repl_fx *` |  |  |

**Returns:** `int`

*Calls:* [`box_forms_stacking_context`](gui.bui_shared.h.md#box_forms_stacking_context), [`box_transform_matrix`](gui.bui_shared.h.md#box_transform_matrix), [`bui_group_begin`](gui.bui_shared.h.md#bui_group_begin), [`bui_paint_backdrop_blur`](gui.bui_shared.h.md#bui_paint_backdrop_blur)

*Called by:* [`paint_svg_box`](#paint_svg_box)

---

<a id="repl_fx_end"></a>

### `repl_fx_end`

`function` | [gui/bui_replaced.c:161](../../gui/bui_replaced.c#L161)

```c
void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `fx` | `repl_fx *` |  |  |

*Calls:* [`bui_group_end`](gui.bui_shared.h.md#bui_group_end)

*Called by:* [`paint_svg_box`](#paint_svg_box)

---

<a id="svg_embedded"></a>

### `svg_embedded`

`function` | [gui/bui_replaced.c:167](../../gui/bui_replaced.c#L167)

```c
int svg_embedded(const rd_block *b, char *url[SVG_EMBEDDED_MAX])
```

fw = the private window of the frame `name` of outer's page, able to reach the frames inside it. * The caller frees fw->cur_top. void frame_window_in(browser_window *fw, const browser_window *outer, rd_doc *doc, const char *name); /* The token in a freedom-frame: href, 0 = none. int frame_href_token(const char *href); /* The name (fh_name_url) of the frame a freedom-frame: block shows.

0 when href is not one or this page has no frames. int frame_href_abs(const browser_window *w, const char *href, char abs[URL_MAX_LEN + 1]); /* bui_replaced.c: the data: pictures an inline <svg> embeds, when images are allowed; the caller frees each. define SVG_EMBEDDED_MAX 16

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `rd_block *` |  |  |
| `SVG_EMBEDDED_MAX` | `char *url[ ]` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`svg_embedded`](#svg_embedded) (gui/bui_shared.h:948).

*Calls:* [`sv_parse`](src.svg_render.c.md#sv_parse)

---

<a id="paint_svg_box"></a>

### `paint_svg_box`

`function` | [gui/bui_replaced.c:220](../../gui/bui_replaced.c#L220)

```c
void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double ow, double oh, double cb_w)
```

Paints an <svg> in its MARGIN box: the picture inside its own edges, framed by them.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `ow` | `double` |  |  |
| `oh` | `double` |  |  |
| `cb_w` | `double` |  |  |

*Calls:* [`repl_edges_x`](#repl_edges_x), [`repl_edges_y`](#repl_edges_y), [`repl_fx_begin`](#repl_fx_begin), [`repl_fx_end`](#repl_fx_end), [`replaced_edges`](#replaced_edges), [`paint_replaced_frame`](gui.bui_shared.h.md#paint_replaced_frame), [`repl_picture_clip`](gui.bui_shared.h.md#repl_picture_clip)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_replaced.c:8](../../gui/bui_replaced.c#L8)

```c
#define _GNU_SOURCE
```

---
