# `gui/bui_popup.c`

> Source: [gui/bui_popup.c:1](../../gui/bui_popup.c#L1) | language `c` | coverage 21.4% | [API index](../index.md)

## Contents

- **Structs:** [`ext_panel`](#ext_panel)
- **Functions:** [`ext_action_count`](#ext_action_count), [`ext_action_name`](#ext_action_name), [`ext_panel_action`](#ext_panel_action), [`ext_panel_close`](#ext_panel_close), [`ext_panel_open`](#ext_panel_open), [`ext_panel_owns`](#ext_panel_owns), [`ext_panel_event`](#ext_panel_event), [`ext_panel_timeout`](#ext_panel_timeout), [`ext_panel_step`](#ext_panel_step), [`ext_panel_press`](#ext_panel_press), [`ext_panel_paint`](#ext_panel_paint)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_popup_c__ext_panel_open(["ext_panel_open"])
    n_gui_bui_popup_c__ext_panel_close(["ext_panel_close"])
    n_gui_bui_popup_c__ext_panel_press(["ext_panel_press"])
    n_gui_bui_shared_h__ext_window_gone["bui_shared.ext_window_gone"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_shared_h__ext_grant_active["bui_shared.ext_grant_active"]
    n_gui_bui_shared_h__gui_seed_extensions["bui_shared.gui_seed_extensions"]
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_src_tab_c__tab_set_css_allowed["tab.tab_set_css_allowed"]
    n_src_tab_parent_c__tab_load_full["tab_parent.tab_load_full"]
    n_gui_bui_popup_c__ext_panel_event(["ext_panel_event"])
    n_src_tab_parent_c__tab_ws_event["tab_parent.tab_ws_event"]
    n_gui_bui_popup_c__ext_panel_step(["ext_panel_step"])
    n_src_tab_parent_c__tab_tick["tab_parent.tab_tick"]
    n_gui_bui_hit_c__frame_node_at["bui_hit.frame_node_at"]
    n_gui_bui_tabs_c__chrome_of["bui_tabs.chrome_of"]
    n_include_chrome_layout_h__close["chrome_layout.close"]
    n_src_chrome_layout_c__chl_hit["chrome_layout.chl_hit"]
    n_src_tab_parent_c__tab_click_at["tab_parent.tab_click_at"]
    n_gui_bui_popup_c__ext_panel_open --> n_gui_bui_popup_c__ext_panel_close
    n_gui_bui_popup_c__ext_panel_press --> n_gui_bui_popup_c__ext_panel_close
    n_gui_bui_popup_c__ext_panel_close -.-> n_gui_bui_shared_h__ext_window_gone
    n_gui_bui_popup_c__ext_panel_close -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_popup_c__ext_panel_open -.-> n_gui_bui_shared_h__ext_grant_active
    n_gui_bui_popup_c__ext_panel_open -.-> n_gui_bui_shared_h__gui_seed_extensions
    n_gui_bui_popup_c__ext_panel_open -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_popup_c__ext_panel_open -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_popup_c__ext_panel_open -.-> n_src_tab_c__tab_set_css_allowed
    n_gui_bui_popup_c__ext_panel_open -.-> n_src_tab_parent_c__tab_load_full
    n_gui_bui_popup_c__ext_panel_event -.-> n_src_tab_parent_c__tab_ws_event
    n_gui_bui_popup_c__ext_panel_step -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_popup_c__ext_panel_step -.-> n_src_tab_parent_c__tab_tick
    n_gui_bui_popup_c__ext_panel_press -.-> n_gui_bui_hit_c__frame_node_at
    n_gui_bui_popup_c__ext_panel_press -.-> n_gui_bui_tabs_c__chrome_of
    n_gui_bui_popup_c__ext_panel_press -.-> n_include_chrome_layout_h__close
    n_gui_bui_popup_c__ext_panel_press -.-> n_src_chrome_layout_c__chl_hit
    n_gui_bui_popup_c__ext_panel_press -.-> n_src_tab_parent_c__tab_click_at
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

<a id="ext_action_count"></a>

### `ext_action_count`

`function` | [gui/bui_popup.c:41](../../gui/bui_popup.c#L41)

```c
int ext_action_count(const browser_window *w)
```

Extension action buttons and their popup panel (gui/bui_popup.c, spec/ext_pages.md 7).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ext_action_count`](#ext_action_count) (gui/bui_shared.h:640).

---

<a id="ext_action_name"></a>

### `ext_action_name`

`function` `const` | [gui/bui_popup.c:47](../../gui/bui_popup.c#L47)

```c
const char *ext_action_name(const browser_window *w, int k)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `k` | `int` |  |  |

**Returns:** `char *`

---

<a id="ext_panel_action"></a>

### `ext_panel_action`

`function` | [gui/bui_popup.c:52](../../gui/bui_popup.c#L52)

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

`function` | [gui/bui_popup.c:121](../../gui/bui_popup.c#L121)

```c
void ext_panel_close(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`ext_window_gone`](gui.bui_shared.h.md#ext_window_gone), [`redraw`](gui.bui_shared.h.md#redraw)

*Called by:* [`ext_panel_open`](#ext_panel_open), [`ext_panel_press`](#ext_panel_press)

---

<a id="ext_panel_open"></a>

### `ext_panel_open`

`function` | [gui/bui_popup.c:134](../../gui/bui_popup.c#L134)

```c
void ext_panel_open(browser_window *w, int action)
```

slot of the open popup, -1 none

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `action` | `int` |  |  |

> **Inherited:** Documentation from [`ext_panel_open`](#ext_panel_open) (gui/bui_shared.h:645).

*Calls:* [`ext_panel_close`](#ext_panel_close), [`ext_grant_active`](gui.bui_shared.h.md#ext_grant_active), [`gui_seed_extensions`](gui.bui_shared.h.md#gui_seed_extensions), [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw), [`tab_set_css_allowed`](src.tab.c.md#tab_set_css_allowed), [`tab_load_full`](src.tab_parent.c.md#tab_load_full)

---

<a id="ext_panel_owns"></a>

### `ext_panel_owns`

`function` | [gui/bui_popup.c:184](../../gui/bui_popup.c#L184)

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

<a id="ext_panel_event"></a>

### `ext_panel_event`

`function` | [gui/bui_popup.c:188](../../gui/bui_popup.c#L188)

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

*Calls:* [`tab_ws_event`](src.tab_parent.c.md#tab_ws_event)

---

<a id="ext_panel_timeout"></a>

### `ext_panel_timeout`

`function` | [gui/bui_popup.c:197](../../gui/bui_popup.c#L197)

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

`function` | [gui/bui_popup.c:203](../../gui/bui_popup.c#L203)

```c
void ext_panel_step(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`tab_tick`](src.tab_parent.c.md#tab_tick)

---

<a id="ext_panel_press"></a>

### `ext_panel_press`

`function` | [gui/bui_popup.c:216](../../gui/bui_popup.c#L216)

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

*Calls:* [`frame_node_at`](gui.bui_hit.c.md#frame_node_at), [`ext_panel_close`](#ext_panel_close), [`chrome_of`](gui.bui_tabs.c.md#chrome_of), [`close`](include.chrome_layout.h.md#close), [`chl_hit`](src.chrome_layout.c.md#chl_hit), [`tab_click_at`](src.tab_parent.c.md#tab_click_at)

---

<a id="ext_panel_paint"></a>

### `ext_panel_paint`

`function` | [gui/bui_popup.c:239](../../gui/bui_popup.c#L239)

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
