# `gui/bui_mse.c`

> Source: [gui/bui_mse.c:1](../../gui/bui_mse.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

## Contents

- **Functions:** [`mse_for_tab`](#mse_for_tab), [`mse_for_frame`](#mse_for_frame), [`mse_close_frame`](#mse_close_frame), [`paint_mse_frame`](#paint_mse_frame), [`mse_timeout`](#mse_timeout), [`paint_media_bar`](#paint_media_bar), [`media_bars_stale`](#media_bars_stale), [`media_bar_press`](#media_bar_press), [`mse_step`](#mse_step), [`video_display_size`](#video_display_size), [`video_row_rect`](#video_row_rect)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`MSE_PAINT_SHARE`](#mse_paint_share), [`MSE_MIN_GAP_MS`](#mse_min_gap_ms)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_mse_c__mse_for_frame(["mse_for_frame"])
    n_gui_bui_mse_c__mse_for_tab(["mse_for_tab"])
    n_gui_bui_mse_c__mse_step(["mse_step"])
    n_gui_bui_mse_c__media_bars_stale(["media_bars_stale"])
    n_gui_bui_mse_c__video_row_rect(["video_row_rect"])
    n_gui_bui_mse_c__video_display_size(["video_display_size"])
    n_gui_bui_mse_c__paint_mse_frame(["paint_mse_frame"])
    n_gui_bui_shared_h__place_object["bui_shared.place_object"]
    n_gui_bui_mse_c__paint_media_bar(["paint_media_bar"])
    n_gui_bui_shared_h__page_trusted["bui_shared.page_trusted"]
    n_src_mse_player_c__msp_get_state["mse_player.msp_get_state"]
    n_src_video_controls_c__vcl_hit["video_controls.vcl_hit"]
    n_gui_bui_mse_c__media_bar_press(["media_bar_press"])
    n_gui_bui_hit_c__event_node_at["bui_hit.event_node_at"]
    n_gui_bui_shared_h__input_post["bui_shared.input_post"]
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_shared_h__repaint_frames_of["bui_shared.repaint_frames_of"]
    n_gui_bui_shared_h__find_image["bui_shared.find_image"]
    n_gui_bui_replaced_c__replaced_edges["bui_replaced.replaced_edges"]
    n_gui_bui_shared_h__repl_edges_x["bui_shared.repl_edges_x"]
    n_gui_bui_mse_c__mse_for_frame --> n_gui_bui_mse_c__mse_for_tab
    n_gui_bui_mse_c__mse_step --> n_gui_bui_mse_c__media_bars_stale
    n_gui_bui_mse_c__video_row_rect --> n_gui_bui_mse_c__video_display_size
    n_gui_bui_mse_c__paint_mse_frame -.-> n_gui_bui_shared_h__place_object
    n_gui_bui_mse_c__paint_media_bar -.-> n_gui_bui_shared_h__page_trusted
    n_gui_bui_mse_c__paint_media_bar -.-> n_src_mse_player_c__msp_get_state
    n_gui_bui_mse_c__paint_media_bar -.-> n_src_video_controls_c__vcl_hit
    n_gui_bui_mse_c__media_bars_stale -.-> n_src_mse_player_c__msp_get_state
    n_gui_bui_mse_c__media_bars_stale -.-> n_src_video_controls_c__vcl_hit
    n_gui_bui_mse_c__media_bar_press -.-> n_gui_bui_hit_c__event_node_at
    n_gui_bui_mse_c__media_bar_press -.-> n_gui_bui_shared_h__input_post
    n_gui_bui_mse_c__media_bar_press -.-> n_src_video_controls_c__vcl_hit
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

Paints the current picture of this <video> in its box (object-fit); 0 when it has none.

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

*Calls:* [`place_object`](gui.bui_shared.h.md#place_object)

---

<a id="mse_timeout"></a>

### `mse_timeout`

`function` | [gui/bui_mse.c:67](../../gui/bui_mse.c#L67)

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

<a id="paint_media_bar"></a>

### `paint_media_bar`

`function` | [gui/bui_mse.c:83](../../gui/bui_mse.c#L83)

```c
void paint_media_bar(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double wd, double h)
```

Draws the bar of an element whose page asks for controls: an <audio> is its bar; over a picture it shows while paused or under the pointer.

Remembered in window coordinates for media_bar_press. A page without scripts has no engine to command: its bar is drawn idle and takes no press.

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

*Calls:* [`page_trusted`](gui.bui_shared.h.md#page_trusted), [`msp_get_state`](src.mse_player.c.md#msp_get_state), [`vcl_hit`](src.video_controls.c.md#vcl_hit)

---

<a id="media_bars_stale"></a>

### `media_bars_stale`

`function` | [gui/bui_mse.c:116](../../gui/bui_mse.c#L116)

```c
int media_bars_stale(browser_window *w)
```

1 when what a painted bar shows is no longer so.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Calls:* [`msp_get_state`](src.mse_player.c.md#msp_get_state), [`vcl_hit`](src.video_controls.c.md#vcl_hit)

*Called by:* [`mse_step`](#mse_step)

---

<a id="media_bar_press"></a>

### `media_bar_press`

`function` | [gui/bui_mse.c:129](../../gui/bui_mse.c#L129)

```c
int media_bar_press(browser_window *w, double px, double py)
```

A press on a bar (or on the picture above it) commands the page's element.

1 = taken.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

*Calls:* [`event_node_at`](gui.bui_hit.c.md#event_node_at), [`input_post`](gui.bui_shared.h.md#input_post), [`vcl_hit`](src.video_controls.c.md#vcl_hit)

---

<a id="mse_step"></a>

### `mse_step`

`function` | [gui/bui_mse.c:149](../../gui/bui_mse.c#L149)

```c
void mse_step(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`media_bars_stale`](#media_bars_stale), [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw), [`repaint_frames_of`](gui.bui_shared.h.md#repaint_frames_of)

---

<a id="video_display_size"></a>

### `video_display_size`

`function` | [gui/bui_mse.c:167](../../gui/bui_mse.c#L167)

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

`function` | [gui/bui_mse.c:194](../../gui/bui_mse.c#L194)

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
