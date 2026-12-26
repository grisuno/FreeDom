# `gui/bui_motion.c`

> Source: [gui/bui_motion.c:1](../../gui/bui_motion.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

## Contents

- **Functions:** [`motion_document`](#motion_document), [`motion_forget`](#motion_forget), [`motion_frame`](#motion_frame), [`motion_background`](#motion_background)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_motion_c__motion_document(["motion_document"])
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_motion_c__motion_frame(["motion_frame"])
    n_gui_bui_motion_c__motion_document -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_motion_c__motion_frame -.-> n_gui_bui_shared_h__now_ms
```

## Functions

<a id="motion_document"></a>

### `motion_document`

`function` | [gui/bui_motion.c:10](../../gui/bui_motion.c#L10)

```c
void motion_document(browser_window *w)
```

gui/bui_motion.c (spec/motion.md 4): the clock of CSS animations and transitions.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`motion_document`](#motion_document) (gui/bui_shared.h:857).

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="motion_forget"></a>

### `motion_forget`

`function` | [gui/bui_motion.c:21](../../gui/bui_motion.c#L21)

```c
void motion_forget(browser_window *w)
```

w->doc has just changed

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`motion_forget`](#motion_forget) (gui/bui_shared.h:858).

---

<a id="motion_frame"></a>

### `motion_frame`

`function` | [gui/bui_motion.c:27](../../gui/bui_motion.c#L27)

```c
int motion_frame(browser_window *w)
```

the next document is another page

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`motion_frame`](#motion_frame) (gui/bui_shared.h:859).

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="motion_background"></a>

### `motion_background`

`function` | [gui/bui_motion.c:34](../../gui/bui_motion.c#L34)

```c
void motion_background(const pv_box_def *def, rc_box *bx)
```

what this frame shows; 1 while something moves

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `def` | `pv_box_def *` |  |  |
| `bx` | `rc_box *` |  |  |

> **Inherited:** Documentation from [`motion_background`](#motion_background) (gui/bui_shared.h:860).

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_motion.c:6](../../gui/bui_motion.c#L6)

```c
#define _GNU_SOURCE
```

---
