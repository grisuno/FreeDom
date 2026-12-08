# `gui/bui_paint.c`

> Source: [gui/bui_paint.c:1](../../gui/bui_paint.c#L1) | language `c` | coverage 22.6% | [API index](../index.md)

## Contents

- **Functions:** [`row_align_offset`](#row_align_offset), [`align_inline_boxes`](#align_inline_boxes), [`upstream`](#upstream), [`box_path`](#box_path), [`rect`](#rect), [`text`](#text), [`spaced`](#spaced), [`paint_box_decoration`](#paint_box_decoration), [`layer`](#layer), [`widths`](#widths), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`convention`](#convention), [`set_rgb`](#set_rgb), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`exactly`](#exactly), [`fip_clear_hits`](#fip_clear_hits), [`fip_sync`](#fip_sync), [`fip_reveal`](#fip_reveal), [`paint_content_row`](#paint_content_row), [`paint_content_row_ex`](#paint_content_row_ex), [`bg`](#bg), [`ov_box_clips`](#ov_box_clips), [`ov_collect_chain`](#ov_collect_chain)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_paint_c__align_inline_boxes(["align_inline_boxes"])
    n_gui_bui_paint_c__row_align_offset(["row_align_offset"])
    n_gui_bui_paint_c__spaced(["spaced"])
    n_gui_bui_paint_c__box_path(["box_path"])
    n_gui_bui_paint_c__paint_box_decoration(["paint_box_decoration"])
    n_gui_bui_paint_c__cairo_set_dash(["cairo_set_dash"])
    n_gui_bui_paint_c__set_rgb(["set_rgb"])
    n_gui_bui_paint_c__cairo_set_dash_654(["cairo_set_dash"])
    n_gui_bui_paint_c__cairo_set_dash_700(["cairo_set_dash"])
    n_gui_bui_paint_c__cairo_set_dash_703(["cairo_set_dash"])
    n_gui_bui_paint_c__cairo_set_dash_761(["cairo_set_dash"])
    n_gui_bui_paint_c__cairo_set_dash_764(["cairo_set_dash"])
    n_gui_bui_paint_c__cairo_set_dash_856(["cairo_set_dash"])
    n_gui_bui_paint_c__cairo_set_dash_858(["cairo_set_dash"])
    n_gui_bui_paint_c__fip_sync(["fip_sync"])
    n_gui_bui_paint_c__fip_clear_hits(["fip_clear_hits"])
    n_gui_bui_paint_c__paint_content_row(["paint_content_row"])
    n_gui_bui_paint_c__paint_content_row_ex(["paint_content_row_ex"])
    n_gui_bui_paint_c__ov_collect_chain(["ov_collect_chain"])
    n_gui_bui_paint_c__ov_box_clips(["ov_box_clips"])
    n_gui_bui_shared_h__row_line_slack["bui_shared.row_line_slack"]
    n_gui_bui_paint_c__upstream(["upstream"])
    n_gui_bui_shared_h__box_path4["bui_shared.box_path4"]
    n_gui_bui_paint_c__text(["text"])
    n_gui_bui_shared_h__bui_linear_grad["bui_shared.bui_linear_grad"]
    n_gui_bui_shared_h__box_edge_px["bui_shared.box_edge_px"]
    n_gui_bui_shared_h__box_line_visible["bui_shared.box_line_visible"]
    n_gui_bui_shared_h__box_pad_px["bui_shared.box_pad_px"]
    n_gui_bui_paint_c__align_inline_boxes --> n_gui_bui_paint_c__row_align_offset
    n_gui_bui_paint_c__spaced --> n_gui_bui_paint_c__box_path
    n_gui_bui_paint_c__paint_box_decoration --> n_gui_bui_paint_c__box_path
    n_gui_bui_paint_c__paint_box_decoration --> n_gui_bui_paint_c__cairo_set_dash
    n_gui_bui_paint_c__paint_box_decoration --> n_gui_bui_paint_c__set_rgb
    n_gui_bui_paint_c__cairo_set_dash_654 --> n_gui_bui_paint_c__cairo_set_dash
    n_gui_bui_paint_c__cairo_set_dash_700 --> n_gui_bui_paint_c__cairo_set_dash
    n_gui_bui_paint_c__cairo_set_dash_703 --> n_gui_bui_paint_c__cairo_set_dash
    n_gui_bui_paint_c__cairo_set_dash_761 --> n_gui_bui_paint_c__cairo_set_dash
    n_gui_bui_paint_c__cairo_set_dash_764 --> n_gui_bui_paint_c__cairo_set_dash
    n_gui_bui_paint_c__cairo_set_dash_856 --> n_gui_bui_paint_c__cairo_set_dash
    n_gui_bui_paint_c__cairo_set_dash_858 --> n_gui_bui_paint_c__cairo_set_dash
    n_gui_bui_paint_c__fip_sync --> n_gui_bui_paint_c__fip_clear_hits
    n_gui_bui_paint_c__paint_content_row --> n_gui_bui_paint_c__paint_content_row_ex
    n_gui_bui_paint_c__paint_content_row_ex --> n_gui_bui_paint_c__row_align_offset
    n_gui_bui_paint_c__paint_content_row_ex --> n_gui_bui_paint_c__set_rgb
    n_gui_bui_paint_c__ov_collect_chain --> n_gui_bui_paint_c__ov_box_clips
    n_gui_bui_paint_c__row_align_offset -.-> n_gui_bui_shared_h__row_line_slack
    n_gui_bui_paint_c__upstream -.-> n_gui_bui_shared_h__box_path4
    n_gui_bui_paint_c__box_path -.-> n_gui_bui_shared_h__box_path4
    n_gui_bui_paint_c__text -.-> n_gui_bui_shared_h__bui_linear_grad
    n_gui_bui_paint_c__paint_box_decoration -.-> n_gui_bui_shared_h__box_edge_px
    n_gui_bui_paint_c__paint_box_decoration -.-> n_gui_bui_shared_h__box_line_visible
    n_gui_bui_paint_c__paint_box_decoration -.-> n_gui_bui_shared_h__box_pad_px
```

## Functions

<a id="row_align_offset"></a>

### `row_align_offset`

`function` | [gui/bui_paint.c:17](../../gui/bui_paint.c#L17)

```c
double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)
```

Horizontal shift a row's text gets from author text-align (center/right): the slack between the available width and the line's right edge.

0 for left/justify/ unset, and for non-text rows. Shared by the painter and the link hit-test so the click target matches exactly what is drawn.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `r` | `rc_row *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

*Calls:* [`row_line_slack`](gui.bui_shared.h.md#row_line_slack)

*Called by:* [`align_inline_boxes`](#align_inline_boxes), [`paint_content_row_ex`](#paint_content_row_ex)

---

<a id="align_inline_boxes"></a>

### `align_inline_boxes`

`function` | [gui/bui_paint.c:23](../../gui/bui_paint.c#L23)

```c
void align_inline_boxes(rc_layout *L, double content_w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `content_w` | `double` |  |  |

*Calls:* [`row_align_offset`](#row_align_offset)

---

<a id="upstream"></a>

### `upstream`

`function` | [gui/bui_paint.c:60](../../gui/bui_paint.c#L60)

```c
* upstream (see spec/css.md). */ void box_path4(cairo_t *cr, double x, double y, double w, double...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `see spec/css.` |  |  |

**Returns:** `*`

*Calls:* [`box_path4`](gui.bui_shared.h.md#box_path4)

---

<a id="box_path"></a>

### `box_path`

`function` | [gui/bui_paint.c:88](../../gui/bui_paint.c#L88)

```c
void box_path(cairo_t *cr, double x, double y, double w, double h, double r)
```

One radius for all four corners: the shape every non-border-radius caller (shadow blur, backdrop clip) still wants.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `r` | `double` |  |  |

*Calls:* [`box_path4`](gui.bui_shared.h.md#box_path4)

*Called by:* [`paint_box_decoration`](#paint_box_decoration), [`spaced`](#spaced)

---

<a id="rect"></a>

### `rect`

`function` | [gui/bui_paint.c:267](../../gui/bui_paint.c#L267)

```c
* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops land on the corners. Stops at explicit * 0-1000 positions (pos1000, -1 or NULL = evenly
```

**Returns:** `the gradient line runs through the rect center, long * enough that the first/last stops land on the corners. Stops at explicit * 0-1000 positions (pos1000, -1 or NULL`

*Called by:* [`CHL_WIDTH_MAX`](src.chrome_layout.c.md#chl_width_max), [`chl_compute`](src.chrome_layout.c.md#chl_compute), [`chl_findbar_compute`](src.chrome_layout.c.md#chl_findbar_compute), [`expand_clip_path`](src.css_expand_fx.c.md#expand_clip_path), [`property`](src.css_expand_fx.c.md#property)

---

<a id="text"></a>

### `text`

`function` | [gui/bui_paint.c:271](../../gui/bui_paint.c#L271)

```c
* fill and gradient text (2026-07-19). */ cairo_pattern_t *bui_linear_grad(double x, double y, do...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `2026-07-19` |  |  |  |

**Returns:** `* fill and gradient`

*Calls:* [`bui_linear_grad`](gui.bui_shared.h.md#bui_linear_grad)

---

<a id="spaced"></a>

### `spaced`

`function` | [gui/bui_paint.c:344](../../gui/bui_paint.c#L344)

```c
* or evenly spaced (bui_grad_color_at). */ static void bui_paint_conic(cairo_t *cr, double x, dou...
```

**Returns:** `* or evenly`

*Calls:* [`box_path`](#box_path)

---

<a id="paint_box_decoration"></a>

### `paint_box_decoration`

`function` | [gui/bui_paint.c:497](../../gui/bui_paint.c#L497)

```c
void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy, const ui_bg_image *bgimg, const ui_bg_image *bgimg2, const ui_theme *th)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `bx` | `rc_box *` |  |  |
| `ox` | `double` |  |  |
| `oy` | `double` |  |  |
| `bgimg` | `ui_bg_image *` |  |  |
| `bgimg2` | `ui_bg_image *` |  |  |
| `th` | `ui_theme *` |  |  |

*Calls:* [`box_path`](#box_path), [`cairo_set_dash`](#cairo_set_dash), [`set_rgb`](#set_rgb), [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_line_visible`](gui.bui_shared.h.md#box_line_visible), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px), [`box_path4`](gui.bui_shared.h.md#box_path4), [`content_font`](gui.bui_shared.h.md#content_font), [`set_packed_rgba`](gui.bui_shared.h.md#set_packed_rgba), [`rgb_from_packed`](gui.bui_theme.c.md#rgb_from_packed)

---

<a id="layer"></a>

### `layer`

`function` | [gui/bui_paint.c:567](../../gui/bui_paint.c#L567)

```c
* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the border. Same sizing/repeat/position * as the first layer, using the SAME rc_box fields
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `topmost` | `CSS multi-background: the first declared URL is the` |  |  |

**Returns:** `* first`

---

<a id="widths"></a>

### `widths`

`function` | [gui/bui_paint.c:615](../../gui/bui_paint.c#L615)

```c
* the outer minus the adjacent border widths (CSS Backgrounds 3 5.2). The straight * per-sid...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Backgrounds` | `CSS 3 5.2` |  |  |

**Returns:** `* the outer minus the adjacent border`

*Calls:* [`box_path4`](gui.bui_shared.h.md#box_path4), [`set_packed_rgba`](gui.bui_shared.h.md#set_packed_rgba)

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/bui_paint.c:651](../../gui/bui_paint.c#L651)

```c
cairo_set_dash(cr, (double[])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `double` |  |  |  |

*Called by:* [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`paint_box_decoration`](#paint_box_decoration)

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/bui_paint.c:654](../../gui/bui_paint.c#L654)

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

`function` | [gui/bui_paint.c:700](../../gui/bui_paint.c#L700)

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

`function` | [gui/bui_paint.c:703](../../gui/bui_paint.c#L703)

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

`function` | [gui/bui_paint.c:723](../../gui/bui_paint.c#L723)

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

`function` | [gui/bui_paint.c:737](../../gui/bui_paint.c#L737)

```c
set_rgb(cr, (ui_rgb)
```

0xRRGGBB author colour -> theme RGB

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ui_rgb` |  |  |  |

> **Inherited:** Documentation from [`set_rgb`](#set_rgb) (gui/browser_ui_internal.h:120).

*Called by:* [`paint_box_decoration`](#paint_box_decoration), [`paint_content_row_ex`](#paint_content_row_ex)

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/bui_paint.c:761](../../gui/bui_paint.c#L761)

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

`function` | [gui/bui_paint.c:764](../../gui/bui_paint.c#L764)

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

`function` | [gui/bui_paint.c:856](../../gui/bui_paint.c#L856)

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

`function` | [gui/bui_paint.c:858](../../gui/bui_paint.c#L858)

```c
cairo_set_dash(cr, (double[])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `double` |  |  |  |

*Calls:* [`cairo_set_dash`](#cairo_set_dash)

---

<a id="exactly"></a>

### `exactly`

`function` | [gui/bui_paint.c:911](../../gui/bui_paint.c#L911)

```c
* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width and compound it (tanda 42). */ repl_edges ed = replaced_edges(w->doc, blk, 0.0);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `above` | `like the SVG path` |  |  |

**Returns:** `routing through * paint_image_row would re-resolve a % width and compound it (tanda 42). */ repl_edges ed`

---

<a id="fip_clear_hits"></a>

### `fip_clear_hits`

`function` | [gui/bui_paint.c:970](../../gui/bui_paint.c#L970)

```c
void fip_clear_hits(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`fip_sync`](#fip_sync)

---

<a id="fip_sync"></a>

### `fip_sync`

`function` | [gui/bui_paint.c:1009](../../gui/bui_paint.c#L1009)

```c
void fip_sync(browser_window *w, const rc_layout *L)
```

Recomputes the matches against layout L when the query, the layout or the document changed.

Keeps the current match index when it is still in range.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |

*Calls:* [`fip_clear_hits`](#fip_clear_hits), [`ft_search`](src.find_text.c.md#ft_search)

---

<a id="fip_reveal"></a>

### `fip_reveal`

`function` | [gui/bui_paint.c:1059](../../gui/bui_paint.c#L1059)

```c
void fip_reveal(browser_window *w, double content_h)
```

Scrolls the current match into view (a third of the way down) when it is outside it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `content_h` | `double` |  |  |

*Calls:* [`page_gutter`](gui.bui_shared.h.md#page_gutter)

---

<a id="paint_content_row"></a>

### `paint_content_row`

`function` | [gui/bui_paint.c:1069](../../gui/bui_paint.c#L1069)

```c
void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double ry, double content_w, double band_w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `r` | `rc_row *` |  |  |
| `left` | `double` |  |  |
| `ry` | `double` |  |  |
| `content_w` | `double` |  |  |
| `band_w` | `double` |  |  |

*Calls:* [`paint_content_row_ex`](#paint_content_row_ex)

---

<a id="paint_content_row_ex"></a>

### `paint_content_row_ex`

`function` | [gui/bui_paint.c:1075](../../gui/bui_paint.c#L1075)

```c
void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double ry, double content_w, double band_w, int mode)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `r` | `rc_row *` |  |  |
| `left` | `double` |  |  |
| `ry` | `double` |  |  |
| `content_w` | `double` |  |  |
| `band_w` | `double` |  |  |
| `mode` | `int` |  |  |

*Calls:* [`row_align_offset`](#row_align_offset), [`set_rgb`](#set_rgb), [`bui_linear_grad`](gui.bui_shared.h.md#bui_linear_grad), [`content_font_ex`](gui.bui_shared.h.md#content_font_ex), [`draw_input_row`](gui.bui_shared.h.md#draw_input_row), [`paint_image_row`](gui.bui_shared.h.md#paint_image_row), [`paint_video_row`](gui.bui_shared.h.md#paint_video_row), [`row_justify_gap`](gui.bui_shared.h.md#row_justify_gap), [`row_owner_block_id`](gui.bui_shared.h.md#row_owner_block_id), [`set_rgb_alpha`](gui.bui_shared.h.md#set_rgb_alpha), [`styled_draw`](gui.bui_shared.h.md#styled_draw), [`rgb_from_packed`](gui.bui_theme.c.md#rgb_from_packed)

*Called by:* [`paint_content_row`](#paint_content_row)

---

<a id="bg"></a>

### `bg`

`function` | [gui/bui_paint.c:1132](../../gui/bui_paint.c#L1132)

```c
* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `highlight` | `an inline span` |  |  |

**Returns:** `* its own DISTINCT`

---

<a id="ov_box_clips"></a>

### `ov_box_clips`

`function` | [gui/bui_paint.c:1286](../../gui/bui_paint.c#L1286)

```c
int ov_box_clips(const pv_box_def *d)
```

Returns nonzero if a box clips content on either axis (single predicate with the layout path's close_top_box, which decides the scroll-container cut).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |

**Returns:** `int`

*Calls:* [`bx_content_clipped`](src.box_style.c.md#bx_content_clipped)

*Called by:* [`ov_collect_chain`](#ov_collect_chain)

---

<a id="ov_collect_chain"></a>

### `ov_collect_chain`

`function` | [gui/bui_paint.c:1293](../../gui/bui_paint.c#L1293)

```c
int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap)
```

Walks the ancestor chain of block_id and collects overflow:hidden box IDs into out[] (outermost first).

Returns count, limited to OV_MAX_DEPTH.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `block_id` | `int` |  |  |
| `out` | `int *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`ov_box_clips`](#ov_box_clips)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_paint.c:6](../../gui/bui_paint.c#L6)

```c
#define _GNU_SOURCE
```

---
