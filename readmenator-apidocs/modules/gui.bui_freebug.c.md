# `gui/bui_freebug.c`

> Source: [gui/bui_freebug.c:1](../../gui/bui_freebug.c#L1) | language `c` | coverage 29.2% | [API index](../index.md)

## Contents

- **Functions:** [`con_count`](#con_count), [`con_at`](#con_at), [`con_overflow`](#con_overflow), [`freebug_redraw`](#freebug_redraw), [`freebug_show`](#freebug_show), [`freebug_toggle`](#freebug_toggle), [`freebug_destroy`](#freebug_destroy), [`freebug_owns_surface`](#freebug_owns_surface), [`freebug_is_open`](#freebug_is_open), [`sees`](#sees), [`freebug_touch_page`](#freebug_touch_page), [`freebug_geometry_sent`](#freebug_geometry_sent), [`freebug_idle`](#freebug_idle), [`freebug_panes_invalidate`](#freebug_panes_invalidate), [`freebug_debug_changed`](#freebug_debug_changed), [`freebug_peek`](#freebug_peek), [`freebug_inspect`](#freebug_inspect), [`freebug_handle_key`](#freebug_handle_key), [`freebug_pointer_button`](#freebug_pointer_button), [`freebug_pointer_motion`](#freebug_pointer_motion), [`freebug_pointer_axis`](#freebug_pointer_axis)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`FBW_PICK_W`](#fbw_pick_w)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_freebug_c__freebug_toggle(["freebug_toggle"])
    n_gui_bui_freebug_c__freebug_show(["freebug_show"])
    n_gui_bui_freebug_c__freebug_inspect(["freebug_inspect"])
    n_gui_bui_shared_h__debug_watch["bui_shared.debug_watch"]
    n_gui_bui_freebug_c__freebug_touch_page(["freebug_touch_page"])
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_freebug_c__freebug_panes_invalidate(["freebug_panes_invalidate"])
    n_gui_bui_shared_h__inspect_reset["bui_shared.inspect_reset"]
    n_gui_bui_freebug_c__freebug_debug_changed(["freebug_debug_changed"])
    n_gui_bui_shared_h__debug_stopped["bui_shared.debug_stopped"]
    n_gui_bui_freebug_c__freebug_handle_key(["freebug_handle_key"])
    n_gui_bui_shared_h__debug_key["bui_shared.debug_key"]
    n_gui_bui_shared_h__debug_reload["bui_shared.debug_reload"]
    n_gui_bui_shared_h__freebug_copy_console["bui_shared.freebug_copy_console"]
    n_gui_bui_shared_h__inspect_pick_mode["bui_shared.inspect_pick_mode"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_src_textfield_c__tf_insert["textfield.tf_insert"]
    n_gui_bui_freebug_c__freebug_pointer_button(["freebug_pointer_button"])
    n_gui_bui_freebug_c__freebug_toggle --> n_gui_bui_freebug_c__freebug_show
    n_gui_bui_freebug_c__freebug_inspect --> n_gui_bui_freebug_c__freebug_show
    n_gui_bui_freebug_c__freebug_show -.-> n_gui_bui_shared_h__debug_watch
    n_gui_bui_freebug_c__freebug_touch_page -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_freebug_c__freebug_panes_invalidate -.-> n_gui_bui_shared_h__inspect_reset
    n_gui_bui_freebug_c__freebug_debug_changed -.-> n_gui_bui_shared_h__debug_stopped
    n_gui_bui_freebug_c__freebug_handle_key -.-> n_gui_bui_shared_h__debug_key
    n_gui_bui_freebug_c__freebug_handle_key -.-> n_gui_bui_shared_h__debug_reload
    n_gui_bui_freebug_c__freebug_handle_key -.-> n_gui_bui_shared_h__freebug_copy_console
    n_gui_bui_freebug_c__freebug_handle_key -.-> n_gui_bui_shared_h__inspect_pick_mode
    n_gui_bui_freebug_c__freebug_handle_key -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_freebug_c__freebug_handle_key -.-> n_src_textfield_c__tf_insert
    n_gui_bui_freebug_c__freebug_pointer_button -.-> n_gui_bui_shared_h__freebug_copy_console
    n_gui_bui_freebug_c__freebug_pointer_button -.-> n_gui_bui_shared_h__inspect_pick_mode
```

## Functions

<a id="con_count"></a>

### `con_count`

`function` | [gui/bui_freebug.c:60](../../gui/bui_freebug.c#L60)

```c
size_t con_count(const browser_window *w)
```

The console Freebug shows: the page's transcript, then its frames' (spec/frame_broker.md section 7), one index space.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `size_t`

---

<a id="con_at"></a>

### `con_at`

`function` `const` | [gui/bui_freebug.c:64](../../gui/bui_freebug.c#L64)

```c
const fb_entry *con_at(const browser_window *w, size_t i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `fb_entry *`

---

<a id="con_overflow"></a>

### `con_overflow`

`function` | [gui/bui_freebug.c:69](../../gui/bui_freebug.c#L69)

```c
int con_overflow(const browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="freebug_redraw"></a>

### `freebug_redraw`

`function` | [gui/bui_freebug.c:448](../../gui/bui_freebug.c#L448)

```c
void freebug_redraw(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="freebug_show"></a>

### `freebug_show`

`function` | [gui/bui_freebug.c:497](../../gui/bui_freebug.c#L497)

```c
void freebug_show(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`debug_watch`](gui.bui_shared.h.md#debug_watch)

*Called by:* [`freebug_inspect`](#freebug_inspect), [`freebug_toggle`](#freebug_toggle)

---

<a id="freebug_toggle"></a>

### `freebug_toggle`

`function` | [gui/bui_freebug.c:530](../../gui/bui_freebug.c#L530)

```c
void freebug_toggle(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`freebug_show`](#freebug_show)

---

<a id="freebug_destroy"></a>

### `freebug_destroy`

`function` | [gui/bui_freebug.c:535](../../gui/bui_freebug.c#L535)

```c
void freebug_destroy(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="freebug_owns_surface"></a>

### `freebug_owns_surface`

`function` | [gui/bui_freebug.c:546](../../gui/bui_freebug.c#L546)

```c
int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sf` | `struct wl_surface *` |  |  |

**Returns:** `int`

---

<a id="freebug_is_open"></a>

### `freebug_is_open`

`function` | [gui/bui_freebug.c:550](../../gui/bui_freebug.c#L550)

```c
int freebug_is_open(const browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="sees"></a>

### `sees`

`function` | [gui/bui_freebug.c:565](../../gui/bui_freebug.c#L565)

```c
* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `included` | `present-trust` |  |  |

**Returns:** `* what the user already`

---

<a id="freebug_touch_page"></a>

### `freebug_touch_page`

`function` | [gui/bui_freebug.c:598](../../gui/bui_freebug.c#L598)

```c
void freebug_touch_page(browser_window *w)
```

What the tools ran may have changed the page, set a timer or asked to navigate: tick on the next turn of the loop, with the page's clock moved by the time that really passed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="freebug_geometry_sent"></a>

### `freebug_geometry_sent`

`function` | [gui/bui_freebug.c:744](../../gui/bui_freebug.c#L744)

```c
void freebug_geometry_sent(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="freebug_idle"></a>

### `freebug_idle`

`function` | [gui/bui_freebug.c:748](../../gui/bui_freebug.c#L748)

```c
void freebug_idle(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="freebug_panes_invalidate"></a>

### `freebug_panes_invalidate`

`function` | [gui/bui_freebug.c:814](../../gui/bui_freebug.c#L814)

```c
void freebug_panes_invalidate(browser_window *w)
```

A new page (or a dropped worker) makes every fetched panel stale: forget them and, when the window shows one, fetch it again.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`inspect_reset`](gui.bui_shared.h.md#inspect_reset)

---

<a id="freebug_debug_changed"></a>

### `freebug_debug_changed`

`function` | [gui/bui_freebug.c:826](../../gui/bui_freebug.c#L826)

```c
void freebug_debug_changed(browser_window *w, int was_stopped)
```

A script stopped, shows something else, or went on.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `was_stopped` | `int` |  |  |

*Calls:* [`debug_stopped`](gui.bui_shared.h.md#debug_stopped)

---

<a id="freebug_peek"></a>

### `freebug_peek`

`function` | [gui/bui_freebug.c:840](../../gui/bui_freebug.c#L840)

```c
int freebug_peek(browser_window *w, dom_node_id node, double x, double y)
```

The element at (x, y) without picking it.

0 = done.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node` | `dom_node_id` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`freebug_peek`](#freebug_peek) (gui/bui_shared.h:1161).

---

<a id="freebug_inspect"></a>

### `freebug_inspect`

`function` | [gui/bui_freebug.c:845](../../gui/bui_freebug.c#L845)

```c
void freebug_inspect(browser_window *w, dom_node_id node, double x, double y)
```

Opens the HTML panel on the element of a page handle and outlines it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node` | `dom_node_id` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

> **Inherited:** Documentation from [`freebug_inspect`](#freebug_inspect) (gui/bui_shared.h:1159).

*Calls:* [`freebug_show`](#freebug_show)

---

<a id="freebug_handle_key"></a>

### `freebug_handle_key`

`function` | [gui/bui_freebug.c:961](../../gui/bui_freebug.c#L961)

```c
void freebug_handle_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |
| `ctrl` | `int` |  |  |
| `shift` | `int` |  |  |

*Calls:* [`debug_key`](gui.bui_shared.h.md#debug_key), [`debug_reload`](gui.bui_shared.h.md#debug_reload), [`freebug_copy_console`](gui.bui_shared.h.md#freebug_copy_console), [`inspect_pick_mode`](gui.bui_shared.h.md#inspect_pick_mode), [`redraw`](gui.bui_shared.h.md#redraw), [`tf_insert`](src.textfield.c.md#tf_insert)

---

<a id="freebug_pointer_button"></a>

### `freebug_pointer_button`

`function` | [gui/bui_freebug.c:1018](../../gui/bui_freebug.c#L1018)

```c
void freebug_pointer_button(browser_window *w, uint32_t serial, uint32_t button, uint32_t state)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `serial` | `uint32_t` |  |  |
| `button` | `uint32_t` |  |  |
| `state` | `uint32_t` |  |  |

*Calls:* [`freebug_copy_console`](gui.bui_shared.h.md#freebug_copy_console), [`inspect_pick_mode`](gui.bui_shared.h.md#inspect_pick_mode)

---

<a id="freebug_pointer_motion"></a>

### `freebug_pointer_motion`

`function` | [gui/bui_freebug.c:1053](../../gui/bui_freebug.c#L1053)

```c
void freebug_pointer_motion(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="freebug_pointer_axis"></a>

### `freebug_pointer_axis`

`function` | [gui/bui_freebug.c:1075](../../gui/bui_freebug.c#L1075)

```c
void freebug_pointer_axis(browser_window *w, wl_fixed_t value)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `value` | `wl_fixed_t` |  |  |

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_freebug.c:5](../../gui/bui_freebug.c#L5)

```c
#define _GNU_SOURCE
```

---

<a id="fbw_pick_w"></a>

### `FBW_PICK_W`

`macro` | [gui/bui_freebug.c:144](../../gui/bui_freebug.c#L144)

```c
#define FBW_PICK_W
```

The "pick an element" button, left of the copy one.

---
