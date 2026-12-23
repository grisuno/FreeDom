# `gui/bui_popup.c`

> Source: [gui/bui_popup.c:1](../../gui/bui_popup.c#L1) | language `c` | coverage 42.3% | [API index](../index.md)

## Contents

- **Structs:** [`ext_panel`](#ext_panel)
- **Functions:** [`action_ext`](#action_ext), [`ext_action_count`](#ext_action_count), [`ext_action_name`](#ext_action_name), [`ext_panel_action`](#ext_panel_action), [`ext_panel_close`](#ext_panel_close), [`ext_panel_open`](#ext_panel_open), [`ext_panel_deliver`](#ext_panel_deliver), [`ext_panel_uid`](#ext_panel_uid), [`ext_panel_owns`](#ext_panel_owns), [`ext_panel_select`](#ext_panel_select), [`ext_panel_event`](#ext_panel_event), [`ext_panel_fd`](#ext_panel_fd), [`ext_panel_async`](#ext_panel_async), [`ext_panel_timeout`](#ext_panel_timeout), [`ext_panel_step`](#ext_panel_step), [`ext_panel_press`](#ext_panel_press), [`ext_panel_release`](#ext_panel_release), [`ext_panel_motion`](#ext_panel_motion), [`ext_panel_cursor`](#ext_panel_cursor), [`ext_panel_wheel`](#ext_panel_wheel), [`ext_panel_key`](#ext_panel_key), [`ext_panel_editing`](#ext_panel_editing), [`ext_panel_paint`](#ext_panel_paint)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_popup_c__ext_action_count(["ext_action_count"])
    n_gui_bui_popup_c__action_ext(["action_ext"])
    n_gui_bui_popup_c__ext_action_name(["ext_action_name"])
    n_gui_bui_popup_c__ext_panel_open(["ext_panel_open"])
    n_gui_bui_popup_c__ext_panel_close(["ext_panel_close"])
    n_gui_bui_popup_c__ext_panel_deliver(["ext_panel_deliver"])
    n_gui_bui_popup_c__ext_panel_async(["ext_panel_async"])
    n_gui_bui_popup_c__ext_panel_press(["ext_panel_press"])
    n_gui_bui_shared_h__ext_window_gone["bui_shared.ext_window_gone"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_shared_h__select_close["bui_shared.select_close"]
    n_gui_bui_shared_h__ext_action_clicked["bui_shared.ext_action_clicked"]
    n_gui_bui_shared_h__ext_grant_active["bui_shared.ext_grant_active"]
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_shared_h__pane_set_fonts["bui_shared.pane_set_fonts"]
    n_gui_bui_popup_c__ext_panel_event(["ext_panel_event"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_tab_parent_c__tab_async_finish["tab_parent.tab_async_finish"]
    n_gui_bui_shared_h__pane_hit["bui_shared.pane_hit"]
    n_gui_bui_shared_h__pane_ready["bui_shared.pane_ready"]
    n_gui_bui_shared_h__pane_select["bui_shared.pane_select"]
    n_gui_bui_shared_h__select_open_panel["bui_shared.select_open_panel"]
    n_gui_bui_tabs_c__chrome_of["bui_tabs.chrome_of"]
    n_gui_bui_popup_c__ext_action_count --> n_gui_bui_popup_c__action_ext
    n_gui_bui_popup_c__ext_action_name --> n_gui_bui_popup_c__action_ext
    n_gui_bui_popup_c__ext_panel_open --> n_gui_bui_popup_c__action_ext
    n_gui_bui_popup_c__ext_panel_open --> n_gui_bui_popup_c__ext_panel_close
    n_gui_bui_popup_c__ext_panel_deliver --> n_gui_bui_popup_c__ext_panel_close
    n_gui_bui_popup_c__ext_panel_async --> n_gui_bui_popup_c__ext_panel_close
    n_gui_bui_popup_c__ext_panel_press --> n_gui_bui_popup_c__ext_panel_close
    n_gui_bui_popup_c__ext_panel_close -.-> n_gui_bui_shared_h__ext_window_gone
    n_gui_bui_popup_c__ext_panel_close -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_popup_c__ext_panel_close -.-> n_gui_bui_shared_h__select_close
    n_gui_bui_popup_c__ext_panel_open -.-> n_gui_bui_shared_h__ext_action_clicked
    n_gui_bui_popup_c__ext_panel_open -.-> n_gui_bui_shared_h__ext_grant_active
    n_gui_bui_popup_c__ext_panel_open -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_popup_c__ext_panel_deliver -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_popup_c__ext_panel_deliver -.-> n_gui_bui_shared_h__pane_set_fonts
    n_gui_bui_popup_c__ext_panel_event -.-> n_src_wamr_glue_c__memcpy
    n_gui_bui_popup_c__ext_panel_async -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_popup_c__ext_panel_async -.-> n_src_tab_parent_c__tab_async_finish
    n_gui_bui_popup_c__ext_panel_press -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_popup_c__ext_panel_press -.-> n_gui_bui_shared_h__pane_hit
    n_gui_bui_popup_c__ext_panel_press -.-> n_gui_bui_shared_h__pane_ready
    n_gui_bui_popup_c__ext_panel_press -.-> n_gui_bui_shared_h__pane_select
    n_gui_bui_popup_c__ext_panel_press -.-> n_gui_bui_shared_h__select_open_panel
    n_gui_bui_popup_c__ext_panel_press -.-> n_gui_bui_tabs_c__chrome_of
```

## Structs

<a id="ext_panel"></a>

### `ext_panel`

`struct` | [gui/bui_popup.c:15](../../gui/bui_popup.c#L15)

```c
struct ext_panel
```

---

## Functions

<a id="action_ext"></a>

### `action_ext`

`function` | [gui/bui_popup.c:39](../../gui/bui_popup.c#L39)

```c
size_t action_ext(const browser_window *w, int k)
```

Extension i of the store for toolbar slot k (the extensions with a toolbar button, in order).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `k` | `int` |  |  |

**Returns:** `size_t`

*Called by:* [`ext_action_count`](#ext_action_count), [`ext_action_name`](#ext_action_name), [`ext_panel_open`](#ext_panel_open)

---

<a id="ext_action_count"></a>

### `ext_action_count`

`function` | [gui/bui_popup.c:49](../../gui/bui_popup.c#L49)

```c
int ext_action_count(const browser_window *w)
```

Extension action buttons and their popup panel (gui/bui_popup.c, spec/ext_pages.md 7).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ext_action_count`](#ext_action_count) (gui/bui_shared.h:865).

*Calls:* [`action_ext`](#action_ext)

---

<a id="ext_action_name"></a>

### `ext_action_name`

`function` `const` | [gui/bui_popup.c:55](../../gui/bui_popup.c#L55)

```c
const char *ext_action_name(const browser_window *w, int k)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `k` | `int` |  |  |

**Returns:** `char *`

*Calls:* [`action_ext`](#action_ext)

---

<a id="ext_panel_action"></a>

### `ext_panel_action`

`function` | [gui/bui_popup.c:60](../../gui/bui_popup.c#L60)

```c
int ext_panel_action(const browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="ext_panel_close"></a>

### `ext_panel_close`

`function` | [gui/bui_popup.c:195](../../gui/bui_popup.c#L195)

```c
void ext_panel_close(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`ext_window_gone`](gui.bui_shared.h.md#ext_window_gone), [`redraw`](gui.bui_shared.h.md#redraw), [`select_close`](gui.bui_shared.h.md#select_close)

*Called by:* [`ext_panel_async`](#ext_panel_async), [`ext_panel_deliver`](#ext_panel_deliver), [`ext_panel_open`](#ext_panel_open), [`ext_panel_press`](#ext_panel_press)

---

<a id="ext_panel_open"></a>

### `ext_panel_open`

`function` | [gui/bui_popup.c:217](../../gui/bui_popup.c#L217)

```c
void ext_panel_open(browser_window *w, int action)
```

slot of the open popup, -1 none

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `action` | `int` |  |  |

> **Inherited:** Documentation from [`ext_panel_open`](#ext_panel_open) (gui/bui_shared.h:878).

*Calls:* [`action_ext`](#action_ext), [`ext_panel_close`](#ext_panel_close), [`ext_action_clicked`](gui.bui_shared.h.md#ext_action_clicked), [`ext_grant_active`](gui.bui_shared.h.md#ext_grant_active), [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="ext_panel_deliver"></a>

### `ext_panel_deliver`

`function` | [gui/bui_popup.c:250](../../gui/bui_popup.c#L250)

```c
int ext_panel_deliver(browser_window *w, fetch_job *j)
```

The load of the open popup landed.

1 when j was the panel's (current or not).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `j` | `fetch_job *` |  |  |

**Returns:** `int`

*Calls:* [`ext_panel_close`](#ext_panel_close), [`now_ms`](gui.bui_shared.h.md#now_ms), [`pane_set_fonts`](gui.bui_shared.h.md#pane_set_fonts)

---

<a id="ext_panel_uid"></a>

### `ext_panel_uid`

`function` | [gui/bui_popup.c:272](../../gui/bui_popup.c#L272)

```c
uint32_t ext_panel_uid(const browser_window *w, size_t ext)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `ext` | `size_t` |  |  |

**Returns:** `uint32_t`

---

<a id="ext_panel_owns"></a>

### `ext_panel_owns`

`function` | [gui/bui_popup.c:276](../../gui/bui_popup.c#L276)

```c
int ext_panel_owns(const browser_window *w, uint32_t uid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |

**Returns:** `int`

---

<a id="ext_panel_select"></a>

### `ext_panel_select`

`function` | [gui/bui_popup.c:313](../../gui/bui_popup.c#L313)

```c
void ext_panel_select(browser_window *w, dom_node_id node, int option)
```

The popup's page hears that option of its select node was picked.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node` | `dom_node_id` |  |  |
| `option` | `int` |  |  |

> **Inherited:** Documentation from [`ext_panel_select`](#ext_panel_select) (gui/bui_shared.h:1025).

---

<a id="ext_panel_event"></a>

### `ext_panel_event`

`function` | [gui/bui_popup.c:322](../../gui/bui_popup.c#L322)

```c
void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `kind` | `int` |  |  |
| `id` | `int` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="ext_panel_fd"></a>

### `ext_panel_fd`

`function` | [gui/bui_popup.c:336](../../gui/bui_popup.c#L336)

```c
int ext_panel_fd(const browser_window *w)
```

1: j was a popup's load

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ext_panel_fd`](#ext_panel_fd) (gui/bui_shared.h:887).

---

<a id="ext_panel_async"></a>

### `ext_panel_async`

`function` | [gui/bui_popup.c:348](../../gui/bui_popup.c#L348)

```c
void ext_panel_async(browser_window *w)
```

its worker's completion fd, -1 none

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`ext_panel_async`](#ext_panel_async) (gui/bui_shared.h:888).

*Calls:* [`ext_panel_close`](#ext_panel_close), [`now_ms`](gui.bui_shared.h.md#now_ms), [`tab_async_finish`](src.tab_parent.c.md#tab_async_finish)

---

<a id="ext_panel_timeout"></a>

### `ext_panel_timeout`

`function` | [gui/bui_popup.c:377](../../gui/bui_popup.c#L377)

```c
int ext_panel_timeout(const browser_window *w, uint64_t now)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

---

<a id="ext_panel_step"></a>

### `ext_panel_step`

`function` | [gui/bui_popup.c:383](../../gui/bui_popup.c#L383)

```c
void ext_panel_step(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="ext_panel_press"></a>

### `ext_panel_press`

`function` | [gui/bui_popup.c:407](../../gui/bui_popup.c#L407)

```c
int ext_panel_press(browser_window *w, double px, double py)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

*Calls:* [`ext_panel_close`](#ext_panel_close), [`now_ms`](gui.bui_shared.h.md#now_ms), [`pane_hit`](gui.bui_shared.h.md#pane_hit), [`pane_ready`](gui.bui_shared.h.md#pane_ready), [`pane_select`](gui.bui_shared.h.md#pane_select), [`select_open_panel`](gui.bui_shared.h.md#select_open_panel), [`chrome_of`](gui.bui_tabs.c.md#chrome_of), [`close`](include.chrome_layout.h.md#close), [`chl_hit`](src.chrome_layout.c.md#chl_hit)

---

<a id="ext_panel_release"></a>

### `ext_panel_release`

`function` | [gui/bui_popup.c:434](../../gui/bui_popup.c#L434)

```c
int ext_panel_release(browser_window *w, double px, double py)
```

Input over the open popup; 1 when it was the popup's.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ext_panel_release`](#ext_panel_release) (gui/bui_shared.h:890).

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`pane_hit`](gui.bui_shared.h.md#pane_hit), [`pane_ready`](gui.bui_shared.h.md#pane_ready)

---

<a id="ext_panel_motion"></a>

### `ext_panel_motion`

`function` | [gui/bui_popup.c:455](../../gui/bui_popup.c#L455)

```c
int ext_panel_motion(browser_window *w, double px, double py)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

*Calls:* [`pane_hit`](gui.bui_shared.h.md#pane_hit), [`pane_ready`](gui.bui_shared.h.md#pane_ready)

---

<a id="ext_panel_cursor"></a>

### `ext_panel_cursor`

`function` | [gui/bui_popup.c:476](../../gui/bui_popup.c#L476)

```c
int ext_panel_cursor(const browser_window *w)
```

an element of it holds the focus

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ext_panel_cursor`](#ext_panel_cursor) (gui/bui_shared.h:895).

---

<a id="ext_panel_wheel"></a>

### `ext_panel_wheel`

`function` | [gui/bui_popup.c:480](../../gui/bui_popup.c#L480)

```c
int ext_panel_wheel(browser_window *w, double px, double py, double delta)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |
| `delta` | `double` |  |  |

**Returns:** `int`

*Calls:* [`pane_ready`](gui.bui_shared.h.md#pane_ready), [`pane_wheel`](gui.bui_shared.h.md#pane_wheel)

---

<a id="ext_panel_key"></a>

### `ext_panel_key`

`function` | [gui/bui_popup.c:494](../../gui/bui_popup.c#L494)

```c
int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `key` | `char *` |  |  |
| `key_code` | `int` |  |  |
| `text` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`pane_caret`](gui.bui_shared.h.md#pane_caret), [`pane_ready`](gui.bui_shared.h.md#pane_ready)

---

<a id="ext_panel_editing"></a>

### `ext_panel_editing`

`function` | [gui/bui_popup.c:519](../../gui/bui_popup.c#L519)

```c
int ext_panel_editing(const browser_window *w)
```

text NULL: released

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ext_panel_editing`](#ext_panel_editing) (gui/bui_shared.h:894).

*Calls:* [`pane_focused`](gui.bui_pane.c.md#pane_focused)

---

<a id="ext_panel_paint"></a>

### `ext_panel_paint`

`function` | [gui/bui_popup.c:523](../../gui/bui_popup.c#L523)

```c
void ext_panel_paint(cairo_t *cr, browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_popup.c:7](../../gui/bui_popup.c#L7)

```c
#define _GNU_SOURCE
```

bui_popup -- an extension's action popup as a panel anchored under its toolbar button (spec/ext_pages.md 7).

The popup is its own confined worker with the extension-page bundle, served only from its own package; it is a window with a uid of its own (messages, ports) but never a tab, so tabs.query({active:true}) keeps answering the page the user is looking at.

---
