# `gui/bui_keys.c`

> Source: [gui/bui_keys.c:1](../../gui/bui_keys.c#L1) | language `c` | coverage 64.0% | [API index](../index.md)

## Contents

- **Structs:** [`paste_job`](#paste_job)
- **Type Aliases:** [`fd`](#fd)
- **Functions:** [`control`](#control), [`freebug_copy_console`](#freebug_copy_console), [`loop`](#loop), [`clipboard_copy`](#clipboard_copy), [`clipboard_set`](#clipboard_set), [`clipboard_set_image`](#clipboard_set_image), [`clipboard_from_page`](#clipboard_from_page), [`clipboard_cut`](#clipboard_cut), [`key_sym_to_js_key`](#key_sym_to_js_key), [`key_sym_to_keycode`](#key_sym_to_keycode), [`dispatch_js_event`](#dispatch_js_event), [`dispatch_mouse_release`](#dispatch_mouse_release), [`fip_open_bar`](#fip_open_bar), [`fip_close_bar`](#fip_close_bar), [`fip_click`](#fip_click), [`fip_hot_at`](#fip_hot_at), [`page_key_default`](#page_key_default), [`dispatch_key`](#dispatch_key), [`key_repeat_stop`](#key_repeat_stop), [`key_repeat_fire`](#key_repeat_fire)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`COPY_PNG`](#copy_png)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class fd
    <<type_alias>> fd
    class paste_job
    <<struct>> paste_job
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_keys_c__clipboard_copy(["clipboard_copy"])
    n_gui_bui_keys_c__clipboard_set(["clipboard_set"])
    n_gui_bui_keys_c__clipboard_from_page(["clipboard_from_page"])
    n_gui_bui_keys_c__clipboard_cut(["clipboard_cut"])
    n_gui_bui_keys_c__fip_click(["fip_click"])
    n_gui_bui_keys_c__fip_close_bar(["fip_close_bar"])
    n_gui_bui_keys_c__page_key_default(["page_key_default"])
    n_gui_bui_keys_c__dispatch_js_event(["dispatch_js_event"])
    n_gui_bui_keys_c__key_repeat_fire(["key_repeat_fire"])
    n_gui_bui_keys_c__key_repeat_stop(["key_repeat_stop"])
    n_gui_bui_keys_c__COPY_PNG(["COPY_PNG"])
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_gui_bui_keys_c__freebug_copy_console(["freebug_copy_console"])
    n_gui_bui_shared_h__con_at["bui_shared.con_at"]
    n_gui_bui_shared_h__con_count["bui_shared.con_count"]
    n_gui_bui_shared_h__con_overflow["bui_shared.con_overflow"]
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_include_freebug_h__truncated["freebug.truncated"]
    n_gui_bui_shared_h__field_focused["bui_shared.field_focused"]
    n_gui_bui_shared_h__field_selected["bui_shared.field_selected"]
    n_gui_bui_shared_h__panel_field["bui_shared.panel_field"]
    n_gui_bui_shared_h__textsel_text["bui_shared.textsel_text"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_gui_bui_keys_c__clipboard_set_image(["clipboard_set_image"])
    n_gui_bui_shared_h__png_encode["bui_shared.png_encode"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_src_browser_c__browser_set_status["browser.browser_set_status"]
    n_gui_bui_shared_h__field_cut["bui_shared.field_cut"]
    n_gui_bui_keys_c__clipboard_copy --> n_gui_bui_keys_c__clipboard_set
    n_gui_bui_keys_c__clipboard_from_page --> n_gui_bui_keys_c__clipboard_set
    n_gui_bui_keys_c__clipboard_cut --> n_gui_bui_keys_c__clipboard_copy
    n_gui_bui_keys_c__fip_click --> n_gui_bui_keys_c__fip_close_bar
    n_gui_bui_keys_c__page_key_default --> n_gui_bui_keys_c__dispatch_js_event
    n_gui_bui_keys_c__key_repeat_fire --> n_gui_bui_keys_c__key_repeat_stop
    n_gui_bui_keys_c__COPY_PNG -.-> n_src_css_color_c__strncmp
    n_gui_bui_keys_c__freebug_copy_console -.-> n_gui_bui_shared_h__con_at
    n_gui_bui_keys_c__freebug_copy_console -.-> n_gui_bui_shared_h__con_count
    n_gui_bui_keys_c__freebug_copy_console -.-> n_gui_bui_shared_h__con_overflow
    n_gui_bui_keys_c__freebug_copy_console -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_keys_c__freebug_copy_console -.-> n_include_freebug_h__truncated
    n_gui_bui_keys_c__clipboard_copy -.-> n_gui_bui_shared_h__field_focused
    n_gui_bui_keys_c__clipboard_copy -.-> n_gui_bui_shared_h__field_selected
    n_gui_bui_keys_c__clipboard_copy -.-> n_gui_bui_shared_h__panel_field
    n_gui_bui_keys_c__clipboard_copy -.-> n_gui_bui_shared_h__textsel_text
    n_gui_bui_keys_c__clipboard_copy -.-> n_src_wamr_glue_c__memcpy
    n_gui_bui_keys_c__clipboard_set_image -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_keys_c__clipboard_set_image -.-> n_gui_bui_shared_h__png_encode
    n_gui_bui_keys_c__clipboard_set_image -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_keys_c__clipboard_set_image -.-> n_src_browser_c__browser_set_status
    n_gui_bui_keys_c__clipboard_from_page -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_keys_c__clipboard_cut -.-> n_gui_bui_shared_h__field_cut
    n_gui_bui_keys_c__clipboard_cut -.-> n_gui_bui_shared_h__panel_field
```

## Structs

<a id="paste_job"></a>

### `paste_job`

`struct` | [gui/bui_keys.c:105](../../gui/bui_keys.c#L105)

```c
typedef struct paste_job { int fd; size_t len; char bytes[]; } paste_job;
```

---

## Type Aliases

<a id="fd"></a>

### `fd`

`type_alias` | [gui/bui_keys.c:105](../../gui/bui_keys.c#L105)

```c
typedef struct paste_job { int fd;
```

---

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

`function` | [gui/bui_keys.c:171](../../gui/bui_keys.c#L171)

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

`function` | [gui/bui_keys.c:226](../../gui/bui_keys.c#L226)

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

<a id="clipboard_copy"></a>

### `clipboard_copy`

`function` | [gui/bui_keys.c:341](../../gui/bui_keys.c#L341)

```c
void clipboard_copy(browser_window *w)
```

Ctrl+C: copy the focused field's text (or, with nothing focused, the page address) to the clipboard by owning a wl_data_source that serves it on demand.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`clipboard_set`](#clipboard_set), [`field_focused`](gui.bui_shared.h.md#field_focused), [`field_selected`](gui.bui_shared.h.md#field_selected), [`panel_field`](gui.bui_shared.h.md#panel_field), [`textsel_text`](gui.bui_shared.h.md#textsel_text), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`clipboard_cut`](#clipboard_cut)

---

<a id="clipboard_set"></a>

### `clipboard_set`

`function` | [gui/bui_keys.c:372](../../gui/bui_keys.c#L372)

```c
void clipboard_set(browser_window *w, const char *text)
```

Owns the clipboard with a copy of text.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `text` | `char *` |  |  |

*Called by:* [`clipboard_copy`](#clipboard_copy), [`clipboard_from_page`](#clipboard_from_page)

---

<a id="clipboard_set_image"></a>

### `clipboard_set_image`

`function` | [gui/bui_keys.c:384](../../gui/bui_keys.c#L384)

```c
void clipboard_set_image(browser_window *w, cairo_surface_t *img)
```

Owns the clipboard with the picture, as every program takes one: image/png.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `img` | `cairo_surface_t *` |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`png_encode`](gui.bui_shared.h.md#png_encode), [`redraw`](gui.bui_shared.h.md#redraw), [`browser_set_status`](src.browser.c.md#browser_set_status)

---

<a id="clipboard_from_page"></a>

### `clipboard_from_page`

`function` | [gui/bui_keys.c:403](../../gui/bui_keys.c#L403)

```c
void clipboard_from_page(browser_window *w, const tab_page *page)
```

What a page (or a frame, or an extension popup) on screen asked to copy: only right after the user pressed something in it, whatever its worker says (spec/js_clipboard.md).

The last one wins.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `page` | `tab_page *` |  |  |

*Calls:* [`clipboard_set`](#clipboard_set), [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="clipboard_cut"></a>

### `clipboard_cut`

`function` | [gui/bui_keys.c:413](../../gui/bui_keys.c#L413)

```c
void clipboard_cut(browser_window *w)
```

Copies the selection of the focused field, or of the URL bar, and removes it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`clipboard_copy`](#clipboard_copy), [`field_cut`](gui.bui_shared.h.md#field_cut), [`panel_field`](gui.bui_shared.h.md#panel_field)

---

<a id="key_sym_to_js_key"></a>

### `key_sym_to_js_key`

`function` `const` | [gui/bui_keys.c:458](../../gui/bui_keys.c#L458)

```c
const char *key_sym_to_js_key(xkb_keysym_t sym)
```

Maps an xkb keysym to a JS event.key string.

Returns NULL for printable chars (the utf8 bytes should be used as the key).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sym` | `xkb_keysym_t` |  |  |

**Returns:** `char *`

---

<a id="key_sym_to_keycode"></a>

### `key_sym_to_keycode`

`function` | [gui/bui_keys.c:485](../../gui/bui_keys.c#L485)

```c
int key_sym_to_keycode(xkb_keysym_t sym)
```

Maps an xkb keysym to a JS keyCode number.

For printable ASCII, returns the ASCII value; for special keys, returns the standard JS keyCode.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sym` | `xkb_keysym_t` |  |  |

**Returns:** `int`

---

<a id="dispatch_js_event"></a>

### `dispatch_js_event`

`function` | [gui/bui_keys.c:515](../../gui/bui_keys.c#L515)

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

<a id="dispatch_mouse_release"></a>

### `dispatch_mouse_release`

`function` | [gui/bui_keys.c:556](../../gui/bui_keys.c#L556)

```c
void dispatch_mouse_release(browser_window *w, dom_node_id node_id, int client_x, int client_y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `client_x` | `int` |  |  |
| `client_y` | `int` |  |  |

*Calls:* [`input_pump`](gui.bui_shared.h.md#input_pump)

---

<a id="fip_open_bar"></a>

### `fip_open_bar`

`function` | [gui/bui_keys.c:575](../../gui/bui_keys.c#L575)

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

`function` | [gui/bui_keys.c:586](../../gui/bui_keys.c#L586)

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

`function` | [gui/bui_keys.c:656](../../gui/bui_keys.c#L656)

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

`function` | [gui/bui_keys.c:671](../../gui/bui_keys.c#L671)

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

*Called by:* [`pagemenu_open`](gui.bui_pagemenu.c.md#pagemenu_open)

---

<a id="page_key_default"></a>

### `page_key_default`

`function` | [gui/bui_keys.c:679](../../gui/bui_keys.c#L679)

```c
void page_key_default(browser_window *w, xkb_keysym_t sym)
```

What a key does when no control of the window and no handler of the page took it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |

*Calls:* [`node_at_point`](gui.bui_hit.c.md#node_at_point), [`dispatch_js_event`](#dispatch_js_event), [`redraw`](gui.bui_shared.h.md#redraw), [`scroll_animate_to`](gui.bui_shared.h.md#scroll_animate_to), [`scroll_goal`](gui.bui_shared.h.md#scroll_goal), [`scroll_line_px`](gui.bui_shared.h.md#scroll_line_px), [`select_open_focused`](gui.bui_shared.h.md#select_open_focused), [`video_position_s`](gui.bui_shared.h.md#video_position_s), [`video_seek_to`](gui.bui_shared.h.md#video_seek_to), [`video_toggle_pause`](gui.bui_shared.h.md#video_toggle_pause), [`vcl_hit`](src.video_controls.c.md#vcl_hit)

---

<a id="dispatch_key"></a>

### `dispatch_key`

`function` | [gui/bui_keys.c:752](../../gui/bui_keys.c#L752)

```c
void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code, const char *text)
```

A key in a control the window edits: `text` is the control's value after it (NULL = unchanged).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `nid` | `dom_node_id` |  |  |
| `key` | `char *` |  |  |
| `key_code` | `int` |  |  |
| `text` | `char *` |  |  |

*Calls:* [`input_post`](gui.bui_shared.h.md#input_post)

---

<a id="key_repeat_stop"></a>

### `key_repeat_stop`

`function` | [gui/bui_keys.c:1251](../../gui/bui_keys.c#L1251)

```c
void key_repeat_stop(browser_window *w)
```

Disarms repeat (key released, or a non-repeatable key was pressed).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`key_repeat_fire`](#key_repeat_fire)

---

<a id="key_repeat_fire"></a>

### `key_repeat_fire`

`function` | [gui/bui_keys.c:1262](../../gui/bui_keys.c#L1262)

```c
void key_repeat_fire(browser_window *w)
```

Re-fires the currently held key.

Called from the event loop when the timer expires. Modifiers/keysym are recomputed from the live xkb_state, so a chord released mid-repeat degrades correctly.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`key_repeat_stop`](#key_repeat_stop)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_keys.c:6](../../gui/bui_keys.c#L6)

```c
#define _GNU_SOURCE
```

---

<a id="copy_png"></a>

### `COPY_PNG`

`macro` | [gui/bui_keys.c:14](../../gui/bui_keys.c#L14)

```c
#define COPY_PNG
```

--- clipboard (wl_data_device) ---

*Calls:* [`strncmp`](src.css_color.c.md#strncmp)

---
