# `gui/bui_freebug.c`

> Source: [gui/bui_freebug.c:1](../../gui/bui_freebug.c#L1) | language `c` | coverage 11.8% | [API index](../index.md)

## Contents

- **Functions:** [`con_count`](#con_count), [`con_at`](#con_at), [`con_overflow`](#con_overflow), [`freebug_redraw`](#freebug_redraw), [`freebug_show`](#freebug_show), [`freebug_toggle`](#freebug_toggle), [`freebug_destroy`](#freebug_destroy), [`freebug_owns_surface`](#freebug_owns_surface), [`freebug_is_open`](#freebug_is_open), [`sees`](#sees), [`freebug_panes_invalidate`](#freebug_panes_invalidate), [`freebug_handle_key`](#freebug_handle_key), [`freebug_pointer_button`](#freebug_pointer_button), [`freebug_pointer_motion`](#freebug_pointer_motion), [`freebug_pointer_axis`](#freebug_pointer_axis)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_freebug_c__freebug_toggle(["freebug_toggle"])
    n_gui_bui_freebug_c__freebug_show(["freebug_show"])
    n_include_textfield_h__tf_init["textfield.tf_init"]
    n_gui_bui_freebug_c__freebug_handle_key(["freebug_handle_key"])
    n_gui_bui_shared_h__freebug_copy_console["bui_shared.freebug_copy_console"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_src_textfield_c__tf_insert["textfield.tf_insert"]
    n_gui_bui_freebug_c__freebug_pointer_button(["freebug_pointer_button"])
    n_gui_bui_freebug_c__freebug_toggle --> n_gui_bui_freebug_c__freebug_show
    n_gui_bui_freebug_c__freebug_show -.-> n_include_textfield_h__tf_init
    n_gui_bui_freebug_c__freebug_handle_key -.-> n_gui_bui_shared_h__freebug_copy_console
    n_gui_bui_freebug_c__freebug_handle_key -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_freebug_c__freebug_handle_key -.-> n_src_textfield_c__tf_insert
    n_gui_bui_freebug_c__freebug_pointer_button -.-> n_gui_bui_shared_h__freebug_copy_console
```

## Functions

<a id="con_count"></a>

### `con_count`

`function` | [gui/bui_freebug.c:59](../../gui/bui_freebug.c#L59)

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

`function` `const` | [gui/bui_freebug.c:63](../../gui/bui_freebug.c#L63)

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

`function` | [gui/bui_freebug.c:68](../../gui/bui_freebug.c#L68)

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

`function` | [gui/bui_freebug.c:395](../../gui/bui_freebug.c#L395)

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

`function` | [gui/bui_freebug.c:442](../../gui/bui_freebug.c#L442)

```c
void freebug_show(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`tf_init`](include.textfield.h.md#tf_init)

*Called by:* [`freebug_toggle`](#freebug_toggle)

---

<a id="freebug_toggle"></a>

### `freebug_toggle`

`function` | [gui/bui_freebug.c:472](../../gui/bui_freebug.c#L472)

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

`function` | [gui/bui_freebug.c:477](../../gui/bui_freebug.c#L477)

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

`function` | [gui/bui_freebug.c:486](../../gui/bui_freebug.c#L486)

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

`function` | [gui/bui_freebug.c:490](../../gui/bui_freebug.c#L490)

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

`function` | [gui/bui_freebug.c:504](../../gui/bui_freebug.c#L504)

```c
* what the user already sees (present-trust included). */ wc_caps wc = page_wc(w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `included` | `present-trust` |  |  |

**Returns:** `* what the user already`

---

<a id="freebug_panes_invalidate"></a>

### `freebug_panes_invalidate`

`function` | [gui/bui_freebug.c:589](../../gui/bui_freebug.c#L589)

```c
void freebug_panes_invalidate(browser_window *w)
```

A new page (or a dropped worker) makes every fetched panel stale: forget them and, when the window shows one, fetch it again.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="freebug_handle_key"></a>

### `freebug_handle_key`

`function` | [gui/bui_freebug.c:677](../../gui/bui_freebug.c#L677)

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

*Calls:* [`freebug_copy_console`](gui.bui_shared.h.md#freebug_copy_console), [`redraw`](gui.bui_shared.h.md#redraw), [`tf_insert`](src.textfield.c.md#tf_insert)

---

<a id="freebug_pointer_button"></a>

### `freebug_pointer_button`

`function` | [gui/bui_freebug.c:730](../../gui/bui_freebug.c#L730)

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

*Calls:* [`freebug_copy_console`](gui.bui_shared.h.md#freebug_copy_console)

---

<a id="freebug_pointer_motion"></a>

### `freebug_pointer_motion`

`function` | [gui/bui_freebug.c:759](../../gui/bui_freebug.c#L759)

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

`function` | [gui/bui_freebug.c:781](../../gui/bui_freebug.c#L781)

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
