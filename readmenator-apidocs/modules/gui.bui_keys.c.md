# `gui/bui_keys.c`

> Source: [gui/bui_keys.c:1](../../gui/bui_keys.c#L1) | language `c` | coverage 53.8% | [API index](../index.md)

## Contents

- **Functions:** [`control`](#control), [`freebug_copy_console`](#freebug_copy_console), [`loop`](#loop), [`dispatch_js_event`](#dispatch_js_event), [`dispatch_mouse_event`](#dispatch_mouse_event), [`fip_open_bar`](#fip_open_bar), [`fip_close_bar`](#fip_close_bar), [`fip_click`](#fip_click), [`fip_hot_at`](#fip_hot_at), [`page_key_default`](#page_key_default), [`key_repeat_fire`](#key_repeat_fire)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_keys_c__fip_click(["fip_click"])
    n_gui_bui_keys_c__fip_close_bar(["fip_close_bar"])
    n_gui_bui_keys_c__page_key_default(["page_key_default"])
    n_gui_bui_keys_c__dispatch_js_event(["dispatch_js_event"])
    n_gui_bui_keys_c__freebug_copy_console(["freebug_copy_console"])
    n_gui_bui_shared_h__con_at["bui_shared.con_at"]
    n_gui_bui_shared_h__con_count["bui_shared.con_count"]
    n_gui_bui_shared_h__con_overflow["bui_shared.con_overflow"]
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_include_freebug_h__truncated["freebug.truncated"]
    n_gui_bui_shared_h__input_post["bui_shared.input_post"]
    n_gui_bui_keys_c__dispatch_mouse_event(["dispatch_mouse_event"])
    n_gui_bui_shared_h__content_geometry["bui_shared.content_geometry"]
    n_gui_bui_keys_c__fip_open_bar(["fip_open_bar"])
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_shared_h__fip_clear_hits["bui_shared.fip_clear_hits"]
    n_src_chrome_layout_c__chl_findbar_compute["chrome_layout.chl_findbar_compute"]
    n_src_chrome_layout_c__chl_findbar_hit["chrome_layout.chl_findbar_hit"]
    n_gui_bui_keys_c__fip_hot_at(["fip_hot_at"])
    n_gui_bui_hit_c__node_at_point["bui_hit.node_at_point"]
    n_gui_bui_shared_h__scroll_animate_to["bui_shared.scroll_animate_to"]
    n_gui_bui_shared_h__scroll_goal["bui_shared.scroll_goal"]
    n_gui_bui_shared_h__scroll_line_px["bui_shared.scroll_line_px"]
    n_gui_bui_shared_h__video_position_s["bui_shared.video_position_s"]
    n_gui_bui_keys_c__fip_click --> n_gui_bui_keys_c__fip_close_bar
    n_gui_bui_keys_c__page_key_default --> n_gui_bui_keys_c__dispatch_js_event
    n_gui_bui_keys_c__freebug_copy_console -.-> n_gui_bui_shared_h__con_at
    n_gui_bui_keys_c__freebug_copy_console -.-> n_gui_bui_shared_h__con_count
    n_gui_bui_keys_c__freebug_copy_console -.-> n_gui_bui_shared_h__con_overflow
    n_gui_bui_keys_c__freebug_copy_console -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_keys_c__freebug_copy_console -.-> n_include_freebug_h__truncated
    n_gui_bui_keys_c__dispatch_js_event -.-> n_gui_bui_shared_h__input_post
    n_gui_bui_keys_c__dispatch_mouse_event -.-> n_gui_bui_shared_h__content_geometry
    n_gui_bui_keys_c__dispatch_mouse_event -.-> n_gui_bui_shared_h__input_post
    n_gui_bui_keys_c__fip_open_bar -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_keys_c__fip_close_bar -.-> n_gui_bui_shared_h__fip_clear_hits
    n_gui_bui_keys_c__fip_close_bar -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_keys_c__fip_click -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_keys_c__fip_click -.-> n_src_chrome_layout_c__chl_findbar_compute
    n_gui_bui_keys_c__fip_click -.-> n_src_chrome_layout_c__chl_findbar_hit
    n_gui_bui_keys_c__fip_hot_at -.-> n_src_chrome_layout_c__chl_findbar_compute
    n_gui_bui_keys_c__fip_hot_at -.-> n_src_chrome_layout_c__chl_findbar_hit
    n_gui_bui_keys_c__page_key_default -.-> n_gui_bui_hit_c__node_at_point
    n_gui_bui_keys_c__page_key_default -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_keys_c__page_key_default -.-> n_gui_bui_shared_h__scroll_animate_to
    n_gui_bui_keys_c__page_key_default -.-> n_gui_bui_shared_h__scroll_goal
    n_gui_bui_keys_c__page_key_default -.-> n_gui_bui_shared_h__scroll_line_px
    n_gui_bui_keys_c__page_key_default -.-> n_gui_bui_shared_h__video_position_s
```

## Functions

<a id="control"></a>

### `control`

`function` | [gui/bui_keys.c:3](../../gui/bui_keys.c#L3)

```c
* bar control (spec/find_text.md). */ #define _GNU_SOURCE #include "bui_shared.h" static void fip_type(browser_window *w, const char *s, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/find_text.` |  |  |

**Returns:** `* bar`

---

<a id="freebug_copy_console"></a>

### `freebug_copy_console`

`function` | [gui/bui_keys.c:130](../../gui/bui_keys.c#L130)

```c
void freebug_copy_console(browser_window *w)
```

Formats the entire Freebug console buffer and places it on the Wayland clipboard, so the user can paste the developer console output elsewhere.

The format matches print_console in freedom.c. Called from the Copy button in the Freebug header.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`con_at`](gui.bui_shared.h.md#con_at), [`con_count`](gui.bui_shared.h.md#con_count), [`con_overflow`](gui.bui_shared.h.md#con_overflow), [`now_ms`](gui.bui_shared.h.md#now_ms), [`truncated`](include.freebug.h.md#truncated)

---

<a id="loop"></a>

### `loop`

`function` | [gui/bui_keys.c:189](../../gui/bui_keys.c#L189)

```c
* we return to the event loop (without this, the clipboard offer stays queued * and a paste that follows immediately might miss it). */ wl_display_roundtrip(w->display);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `this` | `without` |  |  |
| `it` | `the clipboard offer stays queued * and a paste that follows immediately might miss` |  |  |

**Returns:** `* we return to the event`

---

<a id="dispatch_js_event"></a>

### `dispatch_js_event`

`function` | [gui/bui_keys.c:393](../../gui/bui_keys.c#L393)

```c
void dispatch_js_event(browser_window *w, dom_node_id node_id, const char *event_type, const char *key, int key_code, const char *value)
```

Queues a DOM event for node_id (spec/input_queue.md); value is the control's text after it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `event_type` | `char *` |  |  |
| `key` | `char *` |  |  |
| `key_code` | `int` |  |  |
| `value` | `char *` |  |  |

*Calls:* [`input_post`](gui.bui_shared.h.md#input_post)

*Called by:* [`page_key_default`](#page_key_default)

---

<a id="dispatch_mouse_event"></a>

### `dispatch_mouse_event`

`function` | [gui/bui_keys.c:411](../../gui/bui_keys.c#L411)

```c
void dispatch_mouse_event(browser_window *w, dom_node_id node_id, const char *event_type, int client_x, int client_y, int button)
```

Queues a mouse DOM event; the point is in window pixels.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `event_type` | `char *` |  |  |
| `client_x` | `int` |  |  |
| `client_y` | `int` |  |  |
| `button` | `int` |  |  |

*Calls:* [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`input_post`](gui.bui_shared.h.md#input_post)

---

<a id="fip_open_bar"></a>

### `fip_open_bar`

`function` | [gui/bui_keys.c:437](../../gui/bui_keys.c#L437)

```c
void fip_open_bar(browser_window *w)
```

Ctrl+F: opens the bar (or refocuses it) with the last query selected.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="fip_close_bar"></a>

### `fip_close_bar`

`function` | [gui/bui_keys.c:448](../../gui/bui_keys.c#L448)

```c
void fip_close_bar(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`fip_clear_hits`](gui.bui_shared.h.md#fip_clear_hits), [`redraw`](gui.bui_shared.h.md#redraw)

*Called by:* [`fip_click`](#fip_click)

---

<a id="fip_click"></a>

### `fip_click`

`function` | [gui/bui_keys.c:518](../../gui/bui_keys.c#L518)

```c
int fip_click(browser_window *w, double x, double y)
```

A press inside the find bar.

Returns 1 when the bar took it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

*Calls:* [`fip_close_bar`](#fip_close_bar), [`redraw`](gui.bui_shared.h.md#redraw), [`chl_findbar_compute`](src.chrome_layout.c.md#chl_findbar_compute), [`chl_findbar_hit`](src.chrome_layout.c.md#chl_findbar_hit)

---

<a id="fip_hot_at"></a>

### `fip_hot_at`

`function` | [gui/bui_keys.c:533](../../gui/bui_keys.c#L533)

```c
chl_find_part fip_hot_at(const browser_window *w, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `chl_find_part`

*Calls:* [`chl_findbar_compute`](src.chrome_layout.c.md#chl_findbar_compute), [`chl_findbar_hit`](src.chrome_layout.c.md#chl_findbar_hit)

---

<a id="page_key_default"></a>

### `page_key_default`

`function` | [gui/bui_keys.c:541](../../gui/bui_keys.c#L541)

```c
void page_key_default(browser_window *w, xkb_keysym_t sym)
```

What a key does when no control of the window and no handler of the page took it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |

*Calls:* [`node_at_point`](gui.bui_hit.c.md#node_at_point), [`dispatch_js_event`](#dispatch_js_event), [`redraw`](gui.bui_shared.h.md#redraw), [`scroll_animate_to`](gui.bui_shared.h.md#scroll_animate_to), [`scroll_goal`](gui.bui_shared.h.md#scroll_goal), [`scroll_line_px`](gui.bui_shared.h.md#scroll_line_px), [`video_position_s`](gui.bui_shared.h.md#video_position_s), [`video_seek_to`](gui.bui_shared.h.md#video_seek_to), [`video_toggle_pause`](gui.bui_shared.h.md#video_toggle_pause), [`vcl_hit`](src.video_controls.c.md#vcl_hit)

---

<a id="key_repeat_fire"></a>

### `key_repeat_fire`

`function` | [gui/bui_keys.c:1042](../../gui/bui_keys.c#L1042)

```c
void key_repeat_fire(browser_window *w)
```

Re-fires the currently held key.

Called from the event loop when the timer expires. Modifiers/keysym are recomputed from the live xkb_state, so a chord released mid-repeat degrades correctly.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_keys.c:6](../../gui/bui_keys.c#L6)

```c
#define _GNU_SOURCE
```

---
