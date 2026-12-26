# `gui/bui_inspect.c`

> Source: [gui/bui_inspect.c:1](../../gui/bui_inspect.c#L1) | language `c` | coverage 10.0% | [API index](../index.md)

## Contents

- **Functions:** [`inspect_node`](#inspect_node), [`inspect_pick_mode`](#inspect_pick_mode), [`inspect_motion`](#inspect_motion), [`inspect_over`](#inspect_over), [`inspect_press`](#inspect_press), [`box_on_window`](#box_on_window), [`inspect_paint`](#inspect_paint)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`INSP_FONT`](#insp_font)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_inspect_c__inspect_over(["inspect_over"])
    n_gui_bui_inspect_c__inspect_node(["inspect_node"])
    n_gui_bui_inspect_c__inspect_press(["inspect_press"])
    n_gui_bui_inspect_c__inspect_pick_mode(["inspect_pick_mode"])
    n_gui_bui_inspect_c__inspect_paint(["inspect_paint"])
    n_gui_bui_inspect_c__box_on_window(["box_on_window"])
    n_gui_bui_inspect_c__INSP_FONT(["INSP_FONT"])
    n_gui_bui_shared_h__inspect_reset["bui_shared.inspect_reset"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_gui_bui_shared_h__freebug_show["bui_shared.freebug_show"]
    n_gui_bui_shared_h__panel_shown["bui_shared.panel_shown"]
    n_gui_bui_shared_h__set_cursor["bui_shared.set_cursor"]
    n_gui_bui_inspect_c__inspect_motion(["inspect_motion"])
    n_gui_bui_hit_c__event_node_at["bui_hit.event_node_at"]
    n_gui_bui_shared_h__freebug_peek["bui_shared.freebug_peek"]
    n_gui_bui_shared_h__toolbar_top["bui_shared.toolbar_top"]
    n_gui_bui_shared_h__freebug_inspect["bui_shared.freebug_inspect"]
    n_gui_bui_shared_h__content_geometry["bui_shared.content_geometry"]
    n_gui_bui_shared_h__content_left["bui_shared.content_left"]
    n_gui_bui_shared_h__content_width["bui_shared.content_width"]
    n_gui_bui_shared_h__geom_from_layout["bui_shared.geom_from_layout"]
    n_gui_bui_shared_h__hit_layout["bui_shared.hit_layout"]
    n_gui_bui_shared_h__hit_layout_done["bui_shared.hit_layout_done"]
    n_gui_bui_inspect_c__inspect_over --> n_gui_bui_inspect_c__inspect_node
    n_gui_bui_inspect_c__inspect_press --> n_gui_bui_inspect_c__inspect_pick_mode
    n_gui_bui_inspect_c__inspect_paint --> n_gui_bui_inspect_c__box_on_window
    n_gui_bui_inspect_c__INSP_FONT -.-> n_gui_bui_shared_h__inspect_reset
    n_gui_bui_inspect_c__inspect_node -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_inspect_c__inspect_node -.-> n_src_wamr_glue_c__memcpy
    n_gui_bui_inspect_c__inspect_pick_mode -.-> n_gui_bui_shared_h__freebug_show
    n_gui_bui_inspect_c__inspect_pick_mode -.-> n_gui_bui_shared_h__panel_shown
    n_gui_bui_inspect_c__inspect_pick_mode -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_inspect_c__inspect_pick_mode -.-> n_gui_bui_shared_h__set_cursor
    n_gui_bui_inspect_c__inspect_motion -.-> n_gui_bui_hit_c__event_node_at
    n_gui_bui_inspect_c__inspect_motion -.-> n_gui_bui_shared_h__freebug_peek
    n_gui_bui_inspect_c__inspect_motion -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_inspect_c__inspect_motion -.-> n_gui_bui_shared_h__set_cursor
    n_gui_bui_inspect_c__inspect_motion -.-> n_gui_bui_shared_h__toolbar_top
    n_gui_bui_inspect_c__inspect_press -.-> n_gui_bui_hit_c__event_node_at
    n_gui_bui_inspect_c__inspect_press -.-> n_gui_bui_shared_h__freebug_inspect
    n_gui_bui_inspect_c__inspect_press -.-> n_gui_bui_shared_h__toolbar_top
    n_gui_bui_inspect_c__box_on_window -.-> n_gui_bui_shared_h__content_geometry
    n_gui_bui_inspect_c__box_on_window -.-> n_gui_bui_shared_h__content_left
    n_gui_bui_inspect_c__box_on_window -.-> n_gui_bui_shared_h__content_width
    n_gui_bui_inspect_c__box_on_window -.-> n_gui_bui_shared_h__geom_from_layout
    n_gui_bui_inspect_c__box_on_window -.-> n_gui_bui_shared_h__hit_layout
    n_gui_bui_inspect_c__box_on_window -.-> n_gui_bui_shared_h__hit_layout_done
```

## Functions

<a id="inspect_node"></a>

### `inspect_node`

`function` | [gui/bui_inspect.c:20](../../gui/bui_inspect.c#L20)

```c
void inspect_node(browser_window *w, dom_node_id node, const int box[4], const char *label)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node` | `dom_node_id` |  |  |
| `box` | `int [4]` |  |  |
| `label` | `char *` |  |  |

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`inspect_over`](#inspect_over)

---

<a id="inspect_pick_mode"></a>

### `inspect_pick_mode`

`function` | [gui/bui_inspect.c:28](../../gui/bui_inspect.c#L28)

```c
void inspect_pick_mode(browser_window *w, int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `on` | `int` |  |  |

*Calls:* [`freebug_show`](gui.bui_shared.h.md#freebug_show), [`panel_shown`](gui.bui_shared.h.md#panel_shown), [`redraw`](gui.bui_shared.h.md#redraw), [`set_cursor`](gui.bui_shared.h.md#set_cursor)

*Called by:* [`inspect_press`](#inspect_press)

---

<a id="inspect_motion"></a>

### `inspect_motion`

`function` | [gui/bui_inspect.c:38](../../gui/bui_inspect.c#L38)

```c
int inspect_motion(browser_window *w, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

*Calls:* [`event_node_at`](gui.bui_hit.c.md#event_node_at), [`freebug_peek`](gui.bui_shared.h.md#freebug_peek), [`redraw`](gui.bui_shared.h.md#redraw), [`set_cursor`](gui.bui_shared.h.md#set_cursor), [`toolbar_top`](gui.bui_shared.h.md#toolbar_top)

---

<a id="inspect_over"></a>

### `inspect_over`

`function` | [gui/bui_inspect.c:50](../../gui/bui_inspect.c#L50)

```c
void inspect_over(browser_window *w, dom_node_id node, const int box[4], const char *label)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node` | `dom_node_id` |  |  |
| `box` | `int [4]` |  |  |
| `label` | `char *` |  |  |

*Calls:* [`inspect_node`](#inspect_node)

---

<a id="inspect_press"></a>

### `inspect_press`

`function` | [gui/bui_inspect.c:56](../../gui/bui_inspect.c#L56)

```c
int inspect_press(browser_window *w, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

*Calls:* [`event_node_at`](gui.bui_hit.c.md#event_node_at), [`inspect_pick_mode`](#inspect_pick_mode), [`freebug_inspect`](gui.bui_shared.h.md#freebug_inspect), [`toolbar_top`](gui.bui_shared.h.md#toolbar_top)

---

<a id="box_on_window"></a>

### `box_on_window`

`function` | [gui/bui_inspect.c:66](../../gui/bui_inspect.c#L66)

```c
int box_on_window(browser_window *w, dom_node_id node, double *x, double *y, double *bw, double *bh)
```

Where node is on the window.

0 when the layout has no box for it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node` | `dom_node_id` |  |  |
| `x` | `double *` |  |  |
| `y` | `double *` |  |  |
| `bw` | `double *` |  |  |
| `bh` | `double *` |  |  |

**Returns:** `int`

*Calls:* [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`content_left`](gui.bui_shared.h.md#content_left), [`content_width`](gui.bui_shared.h.md#content_width), [`geom_from_layout`](gui.bui_shared.h.md#geom_from_layout), [`hit_layout`](gui.bui_shared.h.md#hit_layout), [`hit_layout_done`](gui.bui_shared.h.md#hit_layout_done), [`hit_scroll`](gui.bui_shared.h.md#hit_scroll), [`page_gutter`](gui.bui_shared.h.md#page_gutter)

*Called by:* [`inspect_paint`](#inspect_paint)

---

<a id="inspect_paint"></a>

### `inspect_paint`

`function` | [gui/bui_inspect.c:97](../../gui/bui_inspect.c#L97)

```c
void inspect_paint(cairo_t *cr, browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

*Calls:* [`box_on_window`](#box_on_window), [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`freebug_is_open`](gui.bui_shared.h.md#freebug_is_open)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_inspect.c:6](../../gui/bui_inspect.c#L6)

```c
#define _GNU_SOURCE
```

---

<a id="insp_font"></a>

### `INSP_FONT`

`macro` | [gui/bui_inspect.c:10](../../gui/bui_inspect.c#L10)

```c
#define INSP_FONT
```

*Calls:* [`inspect_reset`](gui.bui_shared.h.md#inspect_reset)

---
