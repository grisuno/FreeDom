# `gui/bui_paint.c`

> Source: [gui/bui_paint.c:1](../../gui/bui_paint.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Functions:** [`row_align_offset`](#row_align_offset), [`align_inline_boxes`](#align_inline_boxes), [`upstream`](#upstream), [`box_path`](#box_path), [`rect`](#rect), [`text`](#text), [`spaced`](#spaced), [`snap_to_device`](#snap_to_device), [`paint_box_decoration`](#paint_box_decoration), [`layer`](#layer), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`exactly`](#exactly), [`fip_clear_hits`](#fip_clear_hits), [`fip_sync`](#fip_sync), [`fip_reveal`](#fip_reveal), [`paint_content_row`](#paint_content_row), [`paint_content_row_ex`](#paint_content_row_ex), [`bg`](#bg), [`ov_box_clips`](#ov_box_clips)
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
    n_gui_bui_paint_c__snap_to_device(["snap_to_device"])
    n_gui_bui_paint_c__cairo_set_dash_636(["cairo_set_dash"])
    n_gui_bui_paint_c__cairo_set_dash_706(["cairo_set_dash"])
    n_gui_bui_paint_c__cairo_set_dash_708(["cairo_set_dash"])
    n_gui_bui_paint_c__fip_sync(["fip_sync"])
    n_gui_bui_paint_c__fip_clear_hits(["fip_clear_hits"])
    n_gui_bui_paint_c__paint_content_row(["paint_content_row"])
    n_gui_bui_paint_c__paint_content_row_ex(["paint_content_row_ex"])
    n_gui_bui_shared_h__row_line_slack["bui_shared.row_line_slack"]
    n_gui_bui_paint_c__upstream(["upstream"])
    n_gui_bui_shared_h__box_path4["bui_shared.box_path4"]
    n_gui_bui_paint_c__text(["text"])
    n_gui_bui_shared_h__bui_linear_grad["bui_shared.bui_linear_grad"]
    n_gui_bui_shared_h__border_default_color["bui_shared.border_default_color"]
    n_gui_bui_shared_h__box_edge_px["bui_shared.box_edge_px"]
    n_gui_bui_shared_h__box_line_visible["bui_shared.box_line_visible"]
    n_gui_bui_shared_h__box_pad_px["bui_shared.box_pad_px"]
    n_gui_bui_shared_h__paint_box_borders["bui_shared.paint_box_borders"]
    n_gui_bui_theme_c__rgb_from_packed["bui_theme.rgb_from_packed"]
    n_src_find_text_c__ft_search["find_text.ft_search"]
    n_gui_bui_paint_c__fip_reveal(["fip_reveal"])
    n_gui_bui_shared_h__page_gutter["bui_shared.page_gutter"]
    n_gui_bui_paint_c__align_inline_boxes --> n_gui_bui_paint_c__row_align_offset
    n_gui_bui_paint_c__spaced --> n_gui_bui_paint_c__box_path
    n_gui_bui_paint_c__paint_box_decoration --> n_gui_bui_paint_c__box_path
    n_gui_bui_paint_c__paint_box_decoration --> n_gui_bui_paint_c__cairo_set_dash
    n_gui_bui_paint_c__paint_box_decoration --> n_gui_bui_paint_c__snap_to_device
    n_gui_bui_paint_c__cairo_set_dash_636 --> n_gui_bui_paint_c__cairo_set_dash
    n_gui_bui_paint_c__cairo_set_dash_706 --> n_gui_bui_paint_c__cairo_set_dash
    n_gui_bui_paint_c__cairo_set_dash_708 --> n_gui_bui_paint_c__cairo_set_dash
    n_gui_bui_paint_c__fip_sync --> n_gui_bui_paint_c__fip_clear_hits
    n_gui_bui_paint_c__paint_content_row --> n_gui_bui_paint_c__paint_content_row_ex
    n_gui_bui_paint_c__paint_content_row_ex --> n_gui_bui_paint_c__row_align_offset
    n_gui_bui_paint_c__row_align_offset -.-> n_gui_bui_shared_h__row_line_slack
    n_gui_bui_paint_c__upstream -.-> n_gui_bui_shared_h__box_path4
    n_gui_bui_paint_c__box_path -.-> n_gui_bui_shared_h__box_path4
    n_gui_bui_paint_c__text -.-> n_gui_bui_shared_h__bui_linear_grad
    n_gui_bui_paint_c__paint_box_decoration -.-> n_gui_bui_shared_h__border_default_color
    n_gui_bui_paint_c__paint_box_decoration -.-> n_gui_bui_shared_h__box_edge_px
    n_gui_bui_paint_c__paint_box_decoration -.-> n_gui_bui_shared_h__box_line_visible
    n_gui_bui_paint_c__paint_box_decoration -.-> n_gui_bui_shared_h__box_pad_px
    n_gui_bui_paint_c__paint_box_decoration -.-> n_gui_bui_shared_h__box_path4
    n_gui_bui_paint_c__paint_box_decoration -.-> n_gui_bui_shared_h__paint_box_borders
    n_gui_bui_paint_c__paint_box_decoration -.-> n_gui_bui_theme_c__rgb_from_packed
    n_gui_bui_paint_c__fip_sync -.-> n_src_find_text_c__ft_search
    n_gui_bui_paint_c__fip_reveal -.-> n_gui_bui_shared_h__page_gutter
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

`function` | [gui/bui_paint.c:36](../../gui/bui_paint.c#L36)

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

`function` | [gui/bui_paint.c:78](../../gui/bui_paint.c#L78)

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

`function` | [gui/bui_paint.c:106](../../gui/bui_paint.c#L106)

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

`function` | [gui/bui_paint.c:285](../../gui/bui_paint.c#L285)

```c
* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops land on the corners. Stops at explicit * 0-1000 positions (pos1000, -1 or NULL = evenly
```

**Returns:** `the gradient line runs through the rect center, long * enough that the first/last stops land on the corners. Stops at explicit * 0-1000 positions (pos1000, -1 or NULL`

*Called by:* [`CHL_WIDTH_MAX`](src.chrome_layout.c.md#chl_width_max), [`chl_compute`](src.chrome_layout.c.md#chl_compute), [`chl_findbar_compute`](src.chrome_layout.c.md#chl_findbar_compute), [`chl_set_actions`](src.chrome_layout.c.md#chl_set_actions), [`chl_set_offer`](src.chrome_layout.c.md#chl_set_offer), [`expand_clip_path`](src.css_expand_fx.c.md#expand_clip_path), [`property`](src.css_expand_fx.c.md#property)

---

<a id="text"></a>

### `text`

`function` | [gui/bui_paint.c:289](../../gui/bui_paint.c#L289)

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

`function` | [gui/bui_paint.c:362](../../gui/bui_paint.c#L362)

```c
* or evenly spaced (bui_grad_color_at). */ static void bui_paint_conic(cairo_t *cr, double x, dou...
```

**Returns:** `* or evenly`

*Calls:* [`box_path`](#box_path)

---

<a id="snap_to_device"></a>

### `snap_to_device`

`function` | [gui/bui_paint.c:517](../../gui/bui_paint.c#L517)

```c
void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h)
```

Moves a rectangle's edges to whole device pixels, as Firefox does at paint time: a 1px border on a fractional edge was a 2px grey smear.

A rotated or skewed space has no pixel edges to move to.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `x` | `double *` |  |  |
| `y` | `double *` |  |  |
| `w` | `double *` |  |  |
| `h` | `double *` |  |  |

*Called by:* [`paint_box_decoration`](#paint_box_decoration)

---

<a id="paint_box_decoration"></a>

### `paint_box_decoration`

`function` | [gui/bui_paint.c:529](../../gui/bui_paint.c#L529)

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

*Calls:* [`box_path`](#box_path), [`cairo_set_dash`](#cairo_set_dash), [`snap_to_device`](#snap_to_device), [`border_default_color`](gui.bui_shared.h.md#border_default_color), [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_line_visible`](gui.bui_shared.h.md#box_line_visible), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px), [`box_path4`](gui.bui_shared.h.md#box_path4), [`paint_box_borders`](gui.bui_shared.h.md#paint_box_borders), [`rgb_from_packed`](gui.bui_theme.c.md#rgb_from_packed)

---

<a id="layer"></a>

### `layer`

`function` | [gui/bui_paint.c:597](../../gui/bui_paint.c#L597)

```c
* first layer (CSS multi-background: the first declared URL is the topmost) * and OVER bg_rgb/gradient, UNDER the border. Same sizing/repeat/position * as the first layer, using the SAME rc_box fields
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `topmost` | `CSS multi-background: the first declared URL is the` |  |  |

**Returns:** `* first`

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/bui_paint.c:633](../../gui/bui_paint.c#L633)

```c
cairo_set_dash(cr, (double[])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `double` |  |  |  |

*Called by:* [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`cairo_set_dash`](#cairo_set_dash), [`paint_box_decoration`](#paint_box_decoration)

---

<a id="cairo_set_dash"></a>

### `cairo_set_dash`

`function` | [gui/bui_paint.c:636](../../gui/bui_paint.c#L636)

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

`function` | [gui/bui_paint.c:706](../../gui/bui_paint.c#L706)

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

`function` | [gui/bui_paint.c:708](../../gui/bui_paint.c#L708)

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

`function` | [gui/bui_paint.c:729](../../gui/bui_paint.c#L729)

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

`function` | [gui/bui_paint.c:791](../../gui/bui_paint.c#L791)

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

`function` | [gui/bui_paint.c:830](../../gui/bui_paint.c#L830)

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

`function` | [gui/bui_paint.c:880](../../gui/bui_paint.c#L880)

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

`function` | [gui/bui_paint.c:890](../../gui/bui_paint.c#L890)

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

`function` | [gui/bui_paint.c:896](../../gui/bui_paint.c#L896)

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

*Calls:* [`row_align_offset`](#row_align_offset), [`replaced_edges`](gui.bui_replaced.c.md#replaced_edges), [`bui_linear_grad`](gui.bui_shared.h.md#bui_linear_grad), [`content_font_ex`](gui.bui_shared.h.md#content_font_ex), [`draw_input_row`](gui.bui_shared.h.md#draw_input_row), [`frag_matrix`](gui.bui_shared.h.md#frag_matrix), [`paint_image_row`](gui.bui_shared.h.md#paint_image_row), [`paint_replaced_frame`](gui.bui_shared.h.md#paint_replaced_frame), [`paint_svg_box`](gui.bui_shared.h.md#paint_svg_box), [`paint_video_row`](gui.bui_shared.h.md#paint_video_row), [`row_justify_gap`](gui.bui_shared.h.md#row_justify_gap), [`row_owner_block_id`](gui.bui_shared.h.md#row_owner_block_id) and 5 more

*Called by:* [`paint_content_row`](#paint_content_row)

---

<a id="bg"></a>

### `bg`

`function` | [gui/bui_paint.c:951](../../gui/bui_paint.c#L951)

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

`function` | [gui/bui_paint.c:1118](../../gui/bui_paint.c#L1118)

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

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_paint.c:6](../../gui/bui_paint.c#L6)

```c
#define _GNU_SOURCE
```

---
