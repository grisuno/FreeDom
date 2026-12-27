# `gui/bui_unlock.c`

> Source: [gui/bui_unlock.c:1](../../gui/bui_unlock.c#L1) | language `c` | coverage 41.7% | [API index](../index.md)

## Contents

- **Structs:** [`unlock_ui`](#unlock_ui)
- **Functions:** [`unlock_field`](#unlock_field), [`unlock_key`](#unlock_key), [`unlock_press`](#unlock_press), [`unlock_hover`](#unlock_hover), [`unlock_paint`](#unlock_paint), [`unlock_run`](#unlock_run), [`lock_now`](#lock_now), [`lock_used`](#lock_used), [`lock_step`](#lock_step)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_unlock_c__unlock_key(["unlock_key"])
    n_gui_bui_unlock_c__unlock_field(["unlock_field"])
    n_gui_bui_shared_h__clipboard_paste["bui_shared.clipboard_paste"]
    n_gui_bui_shared_h__panel_edit["bui_shared.panel_edit"]
    n_gui_bui_shared_h__panel_focus["bui_shared.panel_focus"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_unlock_c__unlock_press(["unlock_press"])
    n_gui_bui_shared_h__panel_caret["bui_shared.panel_caret"]
    n_gui_bui_unlock_c__unlock_hover(["unlock_hover"])
    n_gui_bui_shared_h__panel_point["bui_shared.panel_point"]
    n_gui_bui_shared_h__set_cursor["bui_shared.set_cursor"]
    n_gui_bui_unlock_c__unlock_paint(["unlock_paint"])
    n_gui_bui_shared_h__panel_items["bui_shared.panel_items"]
    n_gui_bui_unlock_c__unlock_run(["unlock_run"])
    n_gui_bui_shared_h__key_repeat_fire["bui_shared.key_repeat_fire"]
    n_src_shims_dom_more_js__read["dom_more.read"]
    n_gui_bui_unlock_c__lock_now(["lock_now"])
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_shared_h__open_internal["bui_shared.open_internal"]
    n_src_browser_c__browser_set_status["browser.browser_set_status"]
    n_gui_bui_unlock_c__lock_used(["lock_used"])
    n_include_idle_lock_h__ilk_wait_ms["idle_lock.ilk_wait_ms"]
    n_gui_bui_unlock_c__lock_step(["lock_step"])
    n_gui_bui_shared_h__mse_timeout["bui_shared.mse_timeout"]
    n_gui_bui_shared_h__tab_wake["bui_shared.tab_wake"]
    n_gui_bui_unlock_c__unlock_key --> n_gui_bui_unlock_c__unlock_field
    n_gui_bui_unlock_c__unlock_key -.-> n_gui_bui_shared_h__clipboard_paste
    n_gui_bui_unlock_c__unlock_key -.-> n_gui_bui_shared_h__panel_edit
    n_gui_bui_unlock_c__unlock_key -.-> n_gui_bui_shared_h__panel_focus
    n_gui_bui_unlock_c__unlock_key -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_unlock_c__unlock_press -.-> n_gui_bui_shared_h__panel_caret
    n_gui_bui_unlock_c__unlock_press -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_unlock_c__unlock_hover -.-> n_gui_bui_shared_h__panel_point
    n_gui_bui_unlock_c__unlock_hover -.-> n_gui_bui_shared_h__set_cursor
    n_gui_bui_unlock_c__unlock_paint -.-> n_gui_bui_shared_h__panel_items
    n_gui_bui_unlock_c__unlock_run -.-> n_gui_bui_shared_h__key_repeat_fire
    n_gui_bui_unlock_c__unlock_run -.-> n_src_shims_dom_more_js__read
    n_gui_bui_unlock_c__lock_now -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_unlock_c__lock_now -.-> n_gui_bui_shared_h__open_internal
    n_gui_bui_unlock_c__lock_now -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_unlock_c__lock_now -.-> n_src_browser_c__browser_set_status
    n_gui_bui_unlock_c__lock_used -.-> n_include_idle_lock_h__ilk_wait_ms
    n_gui_bui_unlock_c__lock_step -.-> n_gui_bui_shared_h__mse_timeout
    n_gui_bui_unlock_c__lock_step -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_unlock_c__lock_step -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_unlock_c__lock_step -.-> n_gui_bui_shared_h__tab_wake
    n_gui_bui_unlock_c__lock_step -.-> n_include_idle_lock_h__ilk_wait_ms
```

## Structs

<a id="unlock_ui"></a>

### `unlock_ui`

`struct` | [gui/bui_unlock.c:16](../../gui/bui_unlock.c#L16)

```c
struct unlock_ui
```

---

## Functions

<a id="unlock_field"></a>

### `unlock_field`

`function` | [gui/bui_unlock.c:34](../../gui/bui_unlock.c#L34)

```c
tf_field *unlock_field(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `tf_field *`

*Called by:* [`unlock_key`](#unlock_key)

---

<a id="unlock_key"></a>

### `unlock_key`

`function` | [gui/bui_unlock.c:137](../../gui/bui_unlock.c#L137)

```c
void unlock_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |
| `ctrl` | `int` |  |  |

*Calls:* [`clipboard_paste`](gui.bui_shared.h.md#clipboard_paste), [`panel_edit`](gui.bui_shared.h.md#panel_edit), [`panel_focus`](gui.bui_shared.h.md#panel_focus), [`redraw`](gui.bui_shared.h.md#redraw), [`unlock_field`](#unlock_field)

---

<a id="unlock_press"></a>

### `unlock_press`

`function` | [gui/bui_unlock.c:156](../../gui/bui_unlock.c#L156)

```c
void unlock_press(browser_window *w, uint32_t serial)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `serial` | `uint32_t` |  |  |

*Calls:* [`panel_caret`](gui.bui_shared.h.md#panel_caret), [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="unlock_hover"></a>

### `unlock_hover`

`function` | [gui/bui_unlock.c:168](../../gui/bui_unlock.c#L168)

```c
void unlock_hover(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`panel_point`](gui.bui_shared.h.md#panel_point), [`set_cursor`](gui.bui_shared.h.md#set_cursor)

---

<a id="unlock_paint"></a>

### `unlock_paint`

`function` | [gui/bui_unlock.c:173](../../gui/bui_unlock.c#L173)

```c
void unlock_paint(cairo_t *cr, browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

*Calls:* [`panel_items`](gui.bui_shared.h.md#panel_items)

---

<a id="unlock_run"></a>

### `unlock_run`

`function` | [gui/bui_unlock.c:198](../../gui/bui_unlock.c#L198)

```c
int unlock_run(browser_window *w, const char *dir)
```

bui_unlock.c: the master password, before anything else (spec/profile.md 6). unlock_run returns 1 when w->profile is open, 0 when the user goes on without it or quits (w->running is then 0).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `dir` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`unlock_run`](#unlock_run) (gui/bui_shared.h:116).

*Calls:* [`key_repeat_fire`](gui.bui_shared.h.md#key_repeat_fire), [`read`](src.shims.dom_more.js.md#read)

---

<a id="lock_now"></a>

### `lock_now`

`function` | [gui/bui_unlock.c:260](../../gui/bui_unlock.c#L260)

```c
void lock_now(browser_window *w)
```

bui_keys.c

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`lock_now`](#lock_now) (gui/bui_shared.h:123).

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`open_internal`](gui.bui_shared.h.md#open_internal), [`redraw`](gui.bui_shared.h.md#redraw), [`browser_set_status`](src.browser.c.md#browser_set_status)

---

<a id="lock_used"></a>

### `lock_used`

`function` | [gui/bui_unlock.c:269](../../gui/bui_unlock.c#L269)

```c
int lock_used(browser_window *w)
```

covers the window; without a master password, offers to set one

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`lock_used`](#lock_used) (gui/bui_shared.h:124).

*Calls:* [`ilk_wait_ms`](include.idle_lock.h.md#ilk_wait_ms)

---

<a id="lock_step"></a>

### `lock_step`

`function` | [gui/bui_unlock.c:279](../../gui/bui_unlock.c#L279)

```c
int lock_step(browser_window *w)
```

the user did something: 1 = it came too late, and is not to be handled

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`lock_step`](#lock_step) (gui/bui_shared.h:125).

*Calls:* [`mse_timeout`](gui.bui_shared.h.md#mse_timeout), [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw), [`tab_wake`](gui.bui_shared.h.md#tab_wake), [`ilk_wait_ms`](include.idle_lock.h.md#ilk_wait_ms)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_unlock.c:7](../../gui/bui_unlock.c#L7)

```c
#define _GNU_SOURCE
```

bui_unlock -- the screen that asks for the master password: before the browser starts (spec/profile.md 6), where it has its own small loop and until it ends there is no page, no extension and no network; and over a running window that was locked (7), where the window's loop goes on behind it.

Every key and press of the window is its own. Its geometry is settings_page's.

---
