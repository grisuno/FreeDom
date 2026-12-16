# `gui/bui_mse.c`

> Source: [gui/bui_mse.c:1](../../gui/bui_mse.c#L1) | language `c` | coverage 58.3% | [API index](../index.md)

## Contents

- **Functions:** [`mse_for_tab`](#mse_for_tab), [`mse_for_frame`](#mse_for_frame), [`mse_close_frame`](#mse_close_frame), [`paint_mse_frame`](#paint_mse_frame), [`mse_timeout`](#mse_timeout), [`mse_step`](#mse_step), [`video_display_size`](#video_display_size), [`video_row_rect`](#video_row_rect)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`MSE_PAINT_SHARE`](#mse_paint_share), [`MSE_MIN_GAP_MS`](#mse_min_gap_ms)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_mse_c__mse_for_frame(["mse_for_frame"])
    n_gui_bui_mse_c__mse_for_tab(["mse_for_tab"])
    n_gui_bui_mse_c__video_row_rect(["video_row_rect"])
    n_gui_bui_mse_c__video_display_size(["video_display_size"])
    n_gui_bui_mse_c__mse_step(["mse_step"])
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_shared_h__repaint_frames_of["bui_shared.repaint_frames_of"]
    n_gui_bui_shared_h__find_image["bui_shared.find_image"]
    n_gui_bui_replaced_c__replaced_edges["bui_replaced.replaced_edges"]
    n_gui_bui_shared_h__repl_edges_x["bui_shared.repl_edges_x"]
    n_gui_bui_mse_c__mse_for_frame --> n_gui_bui_mse_c__mse_for_tab
    n_gui_bui_mse_c__video_row_rect --> n_gui_bui_mse_c__video_display_size
    n_gui_bui_mse_c__mse_step -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_mse_c__mse_step -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_mse_c__mse_step -.-> n_gui_bui_shared_h__repaint_frames_of
    n_gui_bui_mse_c__video_display_size -.-> n_gui_bui_shared_h__find_image
    n_gui_bui_mse_c__video_row_rect -.-> n_gui_bui_replaced_c__replaced_edges
    n_gui_bui_mse_c__video_row_rect -.-> n_gui_bui_shared_h__repl_edges_x
```

## Functions

<a id="mse_for_tab"></a>

### `mse_for_tab`

`function` | [gui/bui_mse.c:19](../../gui/bui_mse.c#L19)

```c
msp_hub *mse_for_tab(tab *t)
```

The player hub of a document about to load; the tab holds its own reference.

NULL: the page finds no media engine.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `msp_hub *`

*Called by:* [`mse_for_frame`](#mse_for_frame)

---

<a id="mse_for_frame"></a>

### `mse_for_frame`

`function` | [gui/bui_mse.c:26](../../gui/bui_mse.c#L26)

```c
void *mse_for_frame(tab *t)
```

fh_engine_open / fh_engine_close: each frame's document plays on a hub of its own.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `void *`

*Calls:* [`mse_for_tab`](#mse_for_tab)

---

<a id="mse_close_frame"></a>

### `mse_close_frame`

`function` | [gui/bui_mse.c:27](../../gui/bui_mse.c#L27)

```c
void mse_close_frame(void *engine)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `engine` | `void *` |  |  |

---

<a id="paint_mse_frame"></a>

### `paint_mse_frame`

`function` | [gui/bui_mse.c:33](../../gui/bui_mse.c#L33)

```c
int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double wd, double h)
```

Paints the current picture of this <video> fitted and centred in its box; 0 when it has none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `wd` | `double` |  |  |
| `h` | `double` |  |  |

**Returns:** `int`

---

<a id="mse_timeout"></a>

### `mse_timeout`

`function` | [gui/bui_mse.c:68](../../gui/bui_mse.c#L68)

```c
int mse_timeout(browser_window *w, uint64_t now)
```

How long the event loop may sleep before mse_step has something to do; -1 = nothing plays.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

---

<a id="mse_step"></a>

### `mse_step`

`function` | [gui/bui_mse.c:79](../../gui/bui_mse.c#L79)

```c
void mse_step(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw), [`repaint_frames_of`](gui.bui_shared.h.md#repaint_frames_of)

---

<a id="video_display_size"></a>

### `video_display_size`

`function` | [gui/bui_mse.c:97](../../gui/bui_mse.c#L97)

```c
void video_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh)
```

The used size of a <video>'s content box (CSS 2.1 10.3.2, 10.6.2): the declared axes, the other one by the aspect ratio of its media -- 300x150 until that is known (HTML 4.8.8).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `box_w` | `double` |  |  |
| `dw` | `double *` |  |  |
| `dh` | `double *` |  |  |

*Calls:* [`find_image`](gui.bui_shared.h.md#find_image)

*Called by:* [`video_row_rect`](#video_row_rect)

---

<a id="video_row_rect"></a>

### `video_row_rect`

`function` | [gui/bui_mse.c:119](../../gui/bui_mse.c#L119)

```c
void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry, double content_w, double *x, double *y, double *dw, double *dh)
```

Where a video row's content box lands: inside its own margin, border and padding.

One answer for the painter, the pointer and the page's geometry.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `left` | `double` |  |  |
| `ry` | `double` |  |  |
| `content_w` | `double` |  |  |
| `x` | `double *` |  |  |
| `y` | `double *` |  |  |
| `dw` | `double *` |  |  |
| `dh` | `double *` |  |  |

*Calls:* [`video_display_size`](#video_display_size), [`replaced_edges`](gui.bui_replaced.c.md#replaced_edges), [`repl_edges_x`](gui.bui_shared.h.md#repl_edges_x)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_mse.c:5](../../gui/bui_mse.c#L5)

```c
#define _GNU_SOURCE
```

---

<a id="mse_paint_share"></a>

### `MSE_PAINT_SHARE`

`macro` | [gui/bui_mse.c:11](../../gui/bui_mse.c#L11)

```c
#define MSE_PAINT_SHARE
```

Repaints of the whole window cost more than a frame interval on heavy pages: at most one per this many times its own measured cost, so scripts and sound keep their share of the time.

---

<a id="mse_min_gap_ms"></a>

### `MSE_MIN_GAP_MS`

`macro` | [gui/bui_mse.c:12](../../gui/bui_mse.c#L12)

```c
#define MSE_MIN_GAP_MS
```

---
