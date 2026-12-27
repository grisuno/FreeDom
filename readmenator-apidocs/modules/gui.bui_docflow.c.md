# `gui/bui_docflow.c`

> Source: [gui/bui_docflow.c:1](../../gui/bui_docflow.c#L1) | language `c` | coverage 28.6% | [API index](../index.md)

## Contents

- **Functions:** [`count`](#count), [`approximation`](#approximation), [`it`](#it), [`margin`](#margin), [`page`](#page), [`position_doc`](#position_doc), [`one`](#one), [`defer_root_of`](#defer_root_of), [`defer_wants`](#defer_wants), [`place_object`](#place_object), [`blit_image_box`](#blit_image_box), [`paint_image_row`](#paint_image_row)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_docflow_c__defer_wants(["defer_wants"])
    n_gui_bui_docflow_c__defer_root_of(["defer_root_of"])
    n_gui_bui_docflow_c__blit_image_box(["blit_image_box"])
    n_gui_bui_docflow_c__place_object(["place_object"])
    n_gui_bui_docflow_c__paint_image_row(["paint_image_row"])
    n_gui_bui_docflow_c__approximation(["approximation"])
    n_gui_bui_shared_h__box_edge_px["bui_shared.box_edge_px"]
    n_gui_bui_shared_h__box_min_content_w["bui_shared.box_min_content_w"]
    n_gui_bui_shared_h__box_min_width["bui_shared.box_min_width"]
    n_gui_bui_shared_h__box_pad_px["bui_shared.box_pad_px"]
    n_gui_bui_shared_h__flex_container_of["bui_shared.flex_container_of"]
    n_gui_bui_shared_h__layout_doc["bui_shared.layout_doc"]
    n_gui_bui_shared_h__oof_static_note["bui_shared.oof_static_note"]
    n_gui_bui_shared_h__window_view["bui_shared.window_view"]
    n_gui_bui_shared_h__window_view_free["bui_shared.window_view_free"]
    n_src_box_tree_c__bt_oof_avail["box_tree.bt_oof_avail"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_gui_bui_docflow_c__page(["page"])
    n_gui_bui_shared_h__box_is_transformed["bui_shared.box_is_transformed"]
    n_gui_bui_shared_h__box_transform_matrix["bui_shared.box_transform_matrix"]
    n_gui_bui_shared_h__flow_matrix["bui_shared.flow_matrix"]
    n_gui_bui_docflow_c__position_doc(["position_doc"])
    n_gui_bui_shared_h__iscroll_apply["bui_shared.iscroll_apply"]
    n_gui_bui_shared_h__page_gutter["bui_shared.page_gutter"]
    n_gui_bui_shared_h__sticky_apply["bui_shared.sticky_apply"]
    n_include_css_h__CSS_OBJPOS_X["css.CSS_OBJPOS_X"]
    n_include_css_h__CSS_OBJPOS_Y["css.CSS_OBJPOS_Y"]
    n_gui_bui_shared_h__blit_frame_box["bui_shared.blit_frame_box"]
    n_gui_bui_shared_h__bui_draw_picture["bui_shared.bui_draw_picture"]
    n_gui_bui_docflow_c__defer_wants --> n_gui_bui_docflow_c__defer_root_of
    n_gui_bui_docflow_c__blit_image_box --> n_gui_bui_docflow_c__place_object
    n_gui_bui_docflow_c__paint_image_row --> n_gui_bui_docflow_c__blit_image_box
    n_gui_bui_docflow_c__approximation -.-> n_gui_bui_shared_h__box_edge_px
    n_gui_bui_docflow_c__approximation -.-> n_gui_bui_shared_h__box_min_content_w
    n_gui_bui_docflow_c__approximation -.-> n_gui_bui_shared_h__box_min_width
    n_gui_bui_docflow_c__approximation -.-> n_gui_bui_shared_h__box_pad_px
    n_gui_bui_docflow_c__approximation -.-> n_gui_bui_shared_h__flex_container_of
    n_gui_bui_docflow_c__approximation -.-> n_gui_bui_shared_h__layout_doc
    n_gui_bui_docflow_c__approximation -.-> n_gui_bui_shared_h__oof_static_note
    n_gui_bui_docflow_c__approximation -.-> n_gui_bui_shared_h__window_view
    n_gui_bui_docflow_c__approximation -.-> n_gui_bui_shared_h__window_view_free
    n_gui_bui_docflow_c__approximation -.-> n_src_box_tree_c__bt_oof_avail
    n_gui_bui_docflow_c__approximation -.-> n_src_wamr_glue_c__memcpy
    n_gui_bui_docflow_c__page -.-> n_gui_bui_shared_h__box_is_transformed
    n_gui_bui_docflow_c__page -.-> n_gui_bui_shared_h__box_transform_matrix
    n_gui_bui_docflow_c__page -.-> n_gui_bui_shared_h__flow_matrix
    n_gui_bui_docflow_c__position_doc -.-> n_gui_bui_shared_h__iscroll_apply
    n_gui_bui_docflow_c__position_doc -.-> n_gui_bui_shared_h__page_gutter
    n_gui_bui_docflow_c__position_doc -.-> n_gui_bui_shared_h__sticky_apply
    n_gui_bui_docflow_c__place_object -.-> n_include_css_h__CSS_OBJPOS_X
    n_gui_bui_docflow_c__place_object -.-> n_include_css_h__CSS_OBJPOS_Y
    n_gui_bui_docflow_c__blit_image_box -.-> n_gui_bui_shared_h__blit_frame_box
    n_gui_bui_docflow_c__blit_image_box -.-> n_gui_bui_shared_h__bui_draw_picture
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

`function` | [gui/bui_docflow.c:45](../../gui/bui_docflow.c#L45)

```c
* anchors on the Stage 2d approximation (fail-open: content never vanishes). */ static void oof_s...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vanishes` | `fail-open: content never` |  |  |

**Returns:** `* anchors on the Stage 2d`

*Calls:* [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_min_content_w`](gui.bui_shared.h.md#box_min_content_w), [`box_min_width`](gui.bui_shared.h.md#box_min_width), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px), [`flex_container_of`](gui.bui_shared.h.md#flex_container_of), [`layout_doc`](gui.bui_shared.h.md#layout_doc), [`oof_static_note`](gui.bui_shared.h.md#oof_static_note), [`window_view`](gui.bui_shared.h.md#window_view), [`window_view_free`](gui.bui_shared.h.md#window_view_free), [`bt_oof_avail`](src.box_tree.c.md#bt_oof_avail), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="it"></a>

### `it`

`function` | [gui/bui_docflow.c:242](../../gui/bui_docflow.c#L242)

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

`function` | [gui/bui_docflow.c:290](../../gui/bui_docflow.c#L290)

```c
* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the vertical axis. */ int right_anchored = (bd->inset_left == PV_LEN_UNSET || bd->inset_left
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `point` | `the margin box starts at the anchor` |  |  |

**Returns:** `* own left`

*Called by:* [`RC_FLOAT_STRUT`](gui.bui_layout.h.md#rc_float_strut)

---

<a id="page"></a>

### `page`

`function` | [gui/bui_docflow.c:372](../../gui/bui_docflow.c#L372)

```c
* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no * in-flo...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `skin` | `Wikipedia's Vector` |  |  |

**Returns:** `* such a`

*Calls:* [`box_is_transformed`](gui.bui_shared.h.md#box_is_transformed), [`box_transform_matrix`](gui.bui_shared.h.md#box_transform_matrix), [`flow_matrix`](gui.bui_shared.h.md#flow_matrix)

---

<a id="position_doc"></a>

### `position_doc`

`function` | [gui/bui_docflow.c:422](../../gui/bui_docflow.c#L422)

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

*Calls:* [`iscroll_apply`](gui.bui_shared.h.md#iscroll_apply), [`page_gutter`](gui.bui_shared.h.md#page_gutter), [`sticky_apply`](gui.bui_shared.h.md#sticky_apply)

---

<a id="one"></a>

### `one`

`function` | [gui/bui_docflow.c:535](../../gui/bui_docflow.c#L535)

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

`function` | [gui/bui_docflow.c:637](../../gui/bui_docflow.c#L637)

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

`function` | [gui/bui_docflow.c:645](../../gui/bui_docflow.c#L645)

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

<a id="place_object"></a>

### `place_object`

`function` | [gui/bui_docflow.c:653](../../gui/bui_docflow.c#L653)

```c
void place_object(cairo_t *cr, const rd_block *blk, int unset, double nw, double nh, double dw, double dh)
```

Maps a replaced element's natural picture (nw x nh) into its box at the origin: object-fit and object-position (CSS Images 3 5.4-5.5).

[`unset`](src.render_doc.c.md#unset) is what the element's UA rule says: fill for an image, contain for a video (HTML 15.4.1). The caller has clipped to the box.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `blk` | `rd_block *` |  |  |
| `unset` | `int` |  |  |
| `nw` | `double` |  |  |
| `nh` | `double` |  |  |
| `dw` | `double` |  |  |
| `dh` | `double` |  |  |

*Calls:* [`CSS_OBJPOS_X`](include.css.h.md#css_objpos_x), [`CSS_OBJPOS_Y`](include.css.h.md#css_objpos_y)

*Called by:* [`blit_image_box`](#blit_image_box)

---

<a id="blit_image_box"></a>

### `blit_image_box`

`function` | [gui/bui_docflow.c:707](../../gui/bui_docflow.c#L707)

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

*Calls:* [`place_object`](#place_object), [`blit_frame_box`](gui.bui_shared.h.md#blit_frame_box), [`bui_draw_picture`](gui.bui_shared.h.md#bui_draw_picture), [`find_image`](gui.bui_shared.h.md#find_image), [`is_frame_href`](gui.bui_shared.h.md#is_frame_href)

*Called by:* [`paint_image_row`](#paint_image_row)

---

<a id="paint_image_row"></a>

### `paint_image_row`

`function` | [gui/bui_docflow.c:754](../../gui/bui_docflow.c#L754)

```c
void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w, double row_h, int flexed)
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
| `flexed` | `int` |  |  |

*Calls:* [`blit_image_box`](#blit_image_box), [`replaced_edges`](gui.bui_replaced.c.md#replaced_edges), [`blit_video_frame`](gui.bui_shared.h.md#blit_video_frame), [`block_text_style`](gui.bui_shared.h.md#block_text_style), [`content_font`](gui.bui_shared.h.md#content_font), [`draw_slice`](gui.bui_shared.h.md#draw_slice), [`image_row_rect`](gui.bui_shared.h.md#image_row_rect), [`paint_replaced_frame`](gui.bui_shared.h.md#paint_replaced_frame), [`placeholder_display_size`](gui.bui_shared.h.md#placeholder_display_size), [`repl_avail`](gui.bui_shared.h.md#repl_avail), [`repl_edges_x`](gui.bui_shared.h.md#repl_edges_x), [`repl_fx_begin`](gui.bui_shared.h.md#repl_fx_begin) and 5 more

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_docflow.c:6](../../gui/bui_docflow.c#L6)

```c
#define _GNU_SOURCE
```

---
