# `gui/bui_fullscreen.c`

> Source: [gui/bui_fullscreen.c:1](../../gui/bui_fullscreen.c#L1) | language `c` | coverage 55.6% | [API index](../index.md)

Fullscreen: the user's own (F11), the playing video's (Alt+Enter) and a page's request (spec/fullscreen.md).

## Contents

- **Functions:** [`chrome_hidden`](#chrome_hidden), [`toggle_fullscreen`](#toggle_fullscreen), [`fullscreen_escape`](#fullscreen_escape), [`fullscreen_from_page`](#fullscreen_from_page), [`fullscreen_configured`](#fullscreen_configured), [`fullscreen_step`](#fullscreen_step), [`viewport_step`](#viewport_step), [`fullscreen_pointer`](#fullscreen_pointer)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_fullscreen_c__fullscreen_escape(["fullscreen_escape"])
    n_gui_bui_fullscreen_c__toggle_fullscreen(["toggle_fullscreen"])
    n_gui_bui_fullscreen_c__chrome_hidden(["chrome_hidden"])
    n_gui_bui_shared_h__star_shown["bui_shared.star_shown"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_fullscreen_c__fullscreen_from_page(["fullscreen_from_page"])
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_shared_h__win_enqueue["bui_shared.win_enqueue"]
    n_src_browser_c__browser_set_status["browser.browser_set_status"]
    n_gui_bui_fullscreen_c__fullscreen_step(["fullscreen_step"])
    n_gui_bui_shared_h__gui_viewport_h["bui_shared.gui_viewport_h"]
    n_gui_bui_shared_h__gui_viewport_w["bui_shared.gui_viewport_w"]
    n_gui_bui_fullscreen_c__viewport_step(["viewport_step"])
    n_gui_bui_shared_h__schedule_js_tick["bui_shared.schedule_js_tick"]
    n_src_tab_parent_c__tab_resize["tab_parent.tab_resize"]
    n_gui_bui_fullscreen_c__fullscreen_pointer(["fullscreen_pointer"])
    n_gui_bui_fullscreen_c__fullscreen_escape --> n_gui_bui_fullscreen_c__toggle_fullscreen
    n_gui_bui_fullscreen_c__chrome_hidden -.-> n_gui_bui_shared_h__star_shown
    n_gui_bui_fullscreen_c__toggle_fullscreen -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_fullscreen_c__fullscreen_from_page -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_fullscreen_c__fullscreen_from_page -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_fullscreen_c__fullscreen_from_page -.-> n_gui_bui_shared_h__win_enqueue
    n_gui_bui_fullscreen_c__fullscreen_from_page -.-> n_src_browser_c__browser_set_status
    n_gui_bui_fullscreen_c__fullscreen_step -.-> n_gui_bui_shared_h__gui_viewport_h
    n_gui_bui_fullscreen_c__fullscreen_step -.-> n_gui_bui_shared_h__gui_viewport_w
    n_gui_bui_fullscreen_c__fullscreen_step -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_fullscreen_c__viewport_step -.-> n_gui_bui_shared_h__gui_viewport_h
    n_gui_bui_fullscreen_c__viewport_step -.-> n_gui_bui_shared_h__gui_viewport_w
    n_gui_bui_fullscreen_c__viewport_step -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_fullscreen_c__viewport_step -.-> n_gui_bui_shared_h__schedule_js_tick
    n_gui_bui_fullscreen_c__viewport_step -.-> n_src_tab_parent_c__tab_resize
    n_gui_bui_fullscreen_c__fullscreen_pointer -.-> n_gui_bui_shared_h__redraw
```

## Functions

<a id="chrome_hidden"></a>

### `chrome_hidden`

`function` | [gui/bui_fullscreen.c:13](../../gui/bui_fullscreen.c#L13)

```c
int chrome_hidden(const browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Calls:* [`star_shown`](gui.bui_shared.h.md#star_shown)

---

<a id="toggle_fullscreen"></a>

### `toggle_fullscreen`

`function` | [gui/bui_fullscreen.c:50](../../gui/bui_fullscreen.c#L50)

```c
void toggle_fullscreen(browser_window *w, int video)
```

bui_fullscreen.c (spec/fullscreen.md)

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `video` | `int` |  |  |

> **Inherited:** Documentation from [`toggle_fullscreen`](#toggle_fullscreen) (gui/bui_shared.h:153).

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw)

*Called by:* [`fullscreen_escape`](#fullscreen_escape)

---

<a id="fullscreen_escape"></a>

### `fullscreen_escape`

`function` | [gui/bui_fullscreen.c:59](../../gui/bui_fullscreen.c#L59)

```c
int fullscreen_escape(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Calls:* [`toggle_fullscreen`](#toggle_fullscreen)

---

<a id="fullscreen_from_page"></a>

### `fullscreen_from_page`

`function` | [gui/bui_fullscreen.c:65](../../gui/bui_fullscreen.c#L65)

```c
void fullscreen_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page)
```

1: Esc was for the window

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |
| `url` | `char *` |  |  |
| `page` | `tab_page *` |  |  |

> **Inherited:** Documentation from [`fullscreen_from_page`](#fullscreen_from_page) (gui/bui_shared.h:155).

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw), [`win_enqueue`](gui.bui_shared.h.md#win_enqueue), [`browser_set_status`](src.browser.c.md#browser_set_status)

---

<a id="fullscreen_configured"></a>

### `fullscreen_configured`

`function` | [gui/bui_fullscreen.c:93](../../gui/bui_fullscreen.c#L93)

```c
void fullscreen_configured(browser_window *w, int width, int height, int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `width` | `int` |  |  |
| `height` | `int` |  |  |
| `on` | `int` |  |  |

---

<a id="fullscreen_step"></a>

### `fullscreen_step`

`function` | [gui/bui_fullscreen.c:103](../../gui/bui_fullscreen.c#L103)

```c
int fullscreen_step(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Calls:* [`gui_viewport_h`](gui.bui_shared.h.md#gui_viewport_h), [`gui_viewport_w`](gui.bui_shared.h.md#gui_viewport_w), [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="viewport_step"></a>

### `viewport_step`

`function` | [gui/bui_fullscreen.c:113](../../gui/bui_fullscreen.c#L113)

```c
int viewport_step(browser_window *w)
```

ms until it wants to run again, -1 = no

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`viewport_step`](#viewport_step) (gui/bui_shared.h:158).

*Calls:* [`gui_viewport_h`](gui.bui_shared.h.md#gui_viewport_h), [`gui_viewport_w`](gui.bui_shared.h.md#gui_viewport_w), [`now_ms`](gui.bui_shared.h.md#now_ms), [`schedule_js_tick`](gui.bui_shared.h.md#schedule_js_tick), [`tab_resize`](src.tab_parent.c.md#tab_resize)

---

<a id="fullscreen_pointer"></a>

### `fullscreen_pointer`

`function` | [gui/bui_fullscreen.c:127](../../gui/bui_fullscreen.c#L127)

```c
void fullscreen_pointer(browser_window *w)
```

tells the page its window's size; same answer

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`fullscreen_pointer`](#fullscreen_pointer) (gui/bui_shared.h:159).

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw)

---
