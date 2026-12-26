# `gui/bui_debug.c`

> Source: [gui/bui_debug.c:1](../../gui/bui_debug.c#L1) | language `c` | coverage 64.7% | [API index](../index.md)

## Contents

- **Structs:** [`debug_hub`](#debug_hub)
- **Functions:** [`debug_fd`](#debug_fd), [`debug_is_on`](#debug_is_on), [`debug_stopped`](#debug_stopped), [`debug_wake`](#debug_wake), [`debug_reload`](#debug_reload), [`debug_watch`](#debug_watch), [`debug_on_screen`](#debug_on_screen), [`debug_arm`](#debug_arm), [`debug_answer`](#debug_answer), [`debug_has_break`](#debug_has_break), [`debug_toggle_break`](#debug_toggle_break), [`debug_idle`](#debug_idle), [`debug_key`](#debug_key)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`DEBUG_LOOK_MS`](#debug_look_ms)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_debug_c__debug_reload(["debug_reload"])
    n_gui_bui_debug_c__debug_watch(["debug_watch"])
    n_gui_bui_debug_c__debug_arm(["debug_arm"])
    n_gui_bui_debug_c__debug_is_on(["debug_is_on"])
    n_gui_bui_debug_c__debug_on_screen(["debug_on_screen"])
    n_gui_bui_debug_c__debug_toggle_break(["debug_toggle_break"])
    n_gui_bui_debug_c__debug_idle(["debug_idle"])
    n_gui_bui_debug_c__debug_answer(["debug_answer"])
    n_gui_bui_debug_c__debug_key(["debug_key"])
    n_gui_bui_debug_c__debug_stopped(["debug_stopped"])
    n_gui_bui_debug_c__debug_wake(["debug_wake"])
    n_gui_bui_shared_h__freebug_debug_changed["bui_shared.freebug_debug_changed"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_src_shims_dom_more_js__read["dom_more.read"]
    n_gui_bui_shared_h__load_current["bui_shared.load_current"]
    n_src_tab_parent_c__tab_set_breaks["tab_parent.tab_set_breaks"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_gui_bui_debug_c__debug_has_break(["debug_has_break"])
    n_include_dbg_core_h__dbg_breaks_has["dbg_core.dbg_breaks_has"]
    n_include_dbg_core_h__dbg_breaks_toggle["dbg_core.dbg_breaks_toggle"]
    n_gui_bui_debug_c__debug_reload --> n_gui_bui_debug_c__debug_watch
    n_gui_bui_debug_c__debug_arm --> n_gui_bui_debug_c__debug_is_on
    n_gui_bui_debug_c__debug_arm --> n_gui_bui_debug_c__debug_on_screen
    n_gui_bui_debug_c__debug_toggle_break --> n_gui_bui_debug_c__debug_idle
    n_gui_bui_debug_c__debug_idle --> n_gui_bui_debug_c__debug_answer
    n_gui_bui_debug_c__debug_key --> n_gui_bui_debug_c__debug_answer
    n_gui_bui_debug_c__debug_key --> n_gui_bui_debug_c__debug_stopped
    n_gui_bui_debug_c__debug_wake -.-> n_gui_bui_shared_h__freebug_debug_changed
    n_gui_bui_debug_c__debug_wake -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_debug_c__debug_wake -.-> n_src_shims_dom_more_js__read
    n_gui_bui_debug_c__debug_reload -.-> n_gui_bui_shared_h__load_current
    n_gui_bui_debug_c__debug_arm -.-> n_src_tab_parent_c__tab_set_breaks
    n_gui_bui_debug_c__debug_answer -.-> n_src_wamr_glue_c__memcpy
    n_gui_bui_debug_c__debug_has_break -.-> n_include_dbg_core_h__dbg_breaks_has
    n_gui_bui_debug_c__debug_toggle_break -.-> n_include_dbg_core_h__dbg_breaks_toggle
    n_gui_bui_debug_c__debug_idle -.-> n_src_tab_parent_c__tab_set_breaks
```

## Structs

<a id="debug_hub"></a>

### `debug_hub`

`struct` | [gui/bui_debug.c:14](../../gui/bui_debug.c#L14)

```c
struct debug_hub
```

Lives until the process ends: a thread closing a tab may still hold it after the window is gone.

---

## Functions

<a id="debug_fd"></a>

### `debug_fd`

`function` | [gui/bui_debug.c:109](../../gui/bui_debug.c#L109)

```c
int debug_fd(const browser_window *w)
```

The debugger (bui_debug.c, spec/debugger.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`debug_fd`](#debug_fd) (gui/bui_shared.h:1144).

---

<a id="debug_is_on"></a>

### `debug_is_on`

`function` | [gui/bui_debug.c:110](../../gui/bui_debug.c#L110)

```c
int debug_is_on(const browser_window *w)
```

Freebug opened or closed: with it closed nothing stops

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`debug_is_on`](#debug_is_on) (gui/bui_shared.h:1149).

*Called by:* [`debug_arm`](#debug_arm)

---

<a id="debug_stopped"></a>

### `debug_stopped`

`function` `const` | [gui/bui_debug.c:112](../../gui/bui_debug.c#L112)

```c
const char *debug_stopped(const browser_window *w)
```

only this page stops; any other goes on

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`debug_stopped`](#debug_stopped) (gui/bui_shared.h:1152).

*Called by:* [`debug_key`](#debug_key)

---

<a id="debug_wake"></a>

### `debug_wake`

`function` | [gui/bui_debug.c:116](../../gui/bui_debug.c#L116)

```c
void debug_wake(browser_window *w)
```

poll it, then debug_wake; -1 = none

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`debug_wake`](#debug_wake) (gui/bui_shared.h:1145).

*Calls:* [`freebug_debug_changed`](gui.bui_shared.h.md#freebug_debug_changed), [`redraw`](gui.bui_shared.h.md#redraw), [`read`](src.shims.dom_more.js.md#read)

---

<a id="debug_reload"></a>

### `debug_reload`

`function` | [gui/bui_debug.c:135](../../gui/bui_debug.c#L135)

```c
void debug_reload(browser_window *w)
```

once per turn of the loop

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`debug_reload`](#debug_reload) (gui/bui_shared.h:1147).

*Calls:* [`debug_watch`](#debug_watch), [`load_current`](gui.bui_shared.h.md#load_current)

---

<a id="debug_watch"></a>

### `debug_watch`

`function` | [gui/bui_debug.c:143](../../gui/bui_debug.c#L143)

```c
void debug_watch(browser_window *w, int open)
```

the page again, stoppable from its first script

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `open` | `int` |  |  |

> **Inherited:** Documentation from [`debug_watch`](#debug_watch) (gui/bui_shared.h:1148).

*Called by:* [`debug_reload`](#debug_reload)

---

<a id="debug_on_screen"></a>

### `debug_on_screen`

`function` | [gui/bui_debug.c:161](../../gui/bui_debug.c#L161)

```c
void debug_on_screen(browser_window *w, const tab *t)
```

before t loads

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `t` | `tab *` |  |  |

> **Inherited:** Documentation from [`debug_on_screen`](#debug_on_screen) (gui/bui_shared.h:1151).

*Called by:* [`debug_arm`](#debug_arm)

---

<a id="debug_arm"></a>

### `debug_arm`

`function` | [gui/bui_debug.c:171](../../gui/bui_debug.c#L171)

```c
void debug_arm(browser_window *w, tab *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `t` | `tab *` |  |  |

*Calls:* [`debug_is_on`](#debug_is_on), [`debug_on_screen`](#debug_on_screen), [`tab_set_breaks`](src.tab_parent.c.md#tab_set_breaks)

---

<a id="debug_answer"></a>

### `debug_answer`

`function` | [gui/bui_debug.c:181](../../gui/bui_debug.c#L181)

```c
void debug_answer(browser_window *w, int cmd, const char *text, size_t n)
```

what a stopped script shows, NULL = none is

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `cmd` | `int` |  |  |
| `text` | `char *` |  |  |
| `n` | `size_t` |  |  |

> **Inherited:** Documentation from [`debug_answer`](#debug_answer) (gui/bui_shared.h:1153).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`debug_idle`](#debug_idle), [`debug_key`](#debug_key)

---

<a id="debug_has_break"></a>

### `debug_has_break`

`function` | [gui/bui_debug.c:191](../../gui/bui_debug.c#L191)

```c
int debug_has_break(const browser_window *w, const char *file, size_t flen, int line)
```

1 = it was one of its keys

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `file` | `char *` |  |  |
| `flen` | `size_t` |  |  |
| `line` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`debug_has_break`](#debug_has_break) (gui/bui_shared.h:1155).

*Calls:* [`dbg_breaks_has`](include.dbg_core.h.md#dbg_breaks_has)

---

<a id="debug_toggle_break"></a>

### `debug_toggle_break`

`function` | [gui/bui_debug.c:195](../../gui/bui_debug.c#L195)

```c
int debug_toggle_break(browser_window *w, const char *file, size_t flen, int line)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `file` | `char *` |  |  |
| `flen` | `size_t` |  |  |
| `line` | `int` |  |  |

**Returns:** `int`

*Calls:* [`debug_idle`](#debug_idle), [`dbg_breaks_toggle`](include.dbg_core.h.md#dbg_breaks_toggle)

---

<a id="debug_idle"></a>

### `debug_idle`

`function` | [gui/bui_debug.c:203](../../gui/bui_debug.c#L203)

```c
void debug_idle(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`debug_answer`](#debug_answer), [`tab_set_breaks`](src.tab_parent.c.md#tab_set_breaks)

*Called by:* [`debug_toggle_break`](#debug_toggle_break)

---

<a id="debug_key"></a>

### `debug_key`

`function` | [gui/bui_debug.c:218](../../gui/bui_debug.c#L218)

```c
int debug_key(browser_window *w, xkb_keysym_t sym, int shift)
```

DBG_CMD_*

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `shift` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`debug_key`](#debug_key) (gui/bui_shared.h:1154).

*Calls:* [`debug_answer`](#debug_answer), [`debug_stopped`](#debug_stopped)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_debug.c:6](../../gui/bui_debug.c#L6)

```c
#define _GNU_SOURCE
```

---

<a id="debug_look_ms"></a>

### `DEBUG_LOOK_MS`

`macro` | [gui/bui_debug.c:11](../../gui/bui_debug.c#L11)

```c
#define DEBUG_LOOK_MS
```

---
