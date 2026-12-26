# `gui/bui_select.c`

> Source: [gui/bui_select.c:1](../../gui/bui_select.c#L1) | language `c` | coverage 31.6% | [API index](../index.md)

## Contents

- **Structs:** [`sel_menu`](#sel_menu)
- **Functions:** [`select_rows`](#select_rows), [`select_close`](#select_close), [`select_open`](#select_open), [`select_open_panel`](#select_open_panel), [`select_open_focused`](#select_open_focused), [`select_press`](#select_press), [`select_release`](#select_release), [`select_motion`](#select_motion), [`select_wheel`](#select_wheel), [`select_key`](#select_key), [`select_paint`](#select_paint)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`SEL_FONT`](#sel_font), [`SEL_PAD`](#sel_pad), [`SEL_INDENT`](#sel_indent), [`SEL_MARGIN`](#sel_margin), [`SEL_TYPE_MS`](#sel_type_ms)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_select_c__select_open_focused(["select_open_focused"])
    n_gui_bui_select_c__select_open(["select_open"])
    n_gui_bui_select_c__select_press(["select_press"])
    n_gui_bui_select_c__select_close(["select_close"])
    n_gui_bui_select_c__select_key(["select_key"])
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_select_c__select_motion(["select_motion"])
    n_gui_bui_select_c__select_wheel(["select_wheel"])
    n_gui_bui_select_c__select_paint(["select_paint"])
    n_gui_bui_shared_h__content_font["bui_shared.content_font"]
    n_gui_bui_shared_h__draw_slice["bui_shared.draw_slice"]
    n_gui_bui_select_c__select_open_focused --> n_gui_bui_select_c__select_open
    n_gui_bui_select_c__select_press --> n_gui_bui_select_c__select_close
    n_gui_bui_select_c__select_key --> n_gui_bui_select_c__select_close
    n_gui_bui_select_c__select_press -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_select_c__select_motion -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_select_c__select_wheel -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_select_c__select_key -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_select_c__select_paint -.-> n_gui_bui_shared_h__content_font
    n_gui_bui_select_c__select_paint -.-> n_gui_bui_shared_h__draw_slice
```

## Structs

<a id="sel_menu"></a>

### `sel_menu`

`struct` | [gui/bui_select.c:20](../../gui/bui_select.c#L20)

```c
struct sel_menu
```

---

## Functions

<a id="select_rows"></a>

### `select_rows`

`function` | [gui/bui_select.c:35](../../gui/bui_select.c#L35)

```c
size_t select_rows(const char *opts, sm_opt **out)
```

The visible rows of an options string; *out is the caller's to free.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `opts` | `char *` |  |  |
| `out` | `sm_opt **` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`select_rows`](#select_rows) (gui/bui_shared.h:1237).

---

<a id="select_close"></a>

### `select_close`

`function` | [gui/bui_select.c:41](../../gui/bui_select.c#L41)

```c
void select_close(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`select_key`](#select_key), [`select_press`](#select_press)

---

<a id="select_open"></a>

### `select_open`

`function` | [gui/bui_select.c:107](../../gui/bui_select.c#L107)

```c
void select_open(browser_window *w, const rd_block *b)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |

*Called by:* [`select_open_focused`](#select_open_focused)

---

<a id="select_open_panel"></a>

### `select_open_panel`

`function` | [gui/bui_select.c:116](../../gui/bui_select.c#L116)

```c
void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, double bh)
```

a control of the page

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `bw` | `double` |  |  |
| `bh` | `double` |  |  |

> **Inherited:** Documentation from [`select_open_panel`](#select_open_panel) (gui/bui_shared.h:1239).

---

<a id="select_open_focused"></a>

### `select_open_focused`

`function` | [gui/bui_select.c:120](../../gui/bui_select.c#L120)

```c
int select_open_focused(browser_window *w, xkb_keysym_t sym)
```

Space, Enter or a vertical arrow on the page's focused select opens it: 1 when it did.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`select_open_focused`](#select_open_focused) (gui/bui_shared.h:1242).

*Calls:* [`select_open`](#select_open)

---

<a id="select_press"></a>

### `select_press`

`function` | [gui/bui_select.c:153](../../gui/bui_select.c#L153)

```c
int select_press(browser_window *w, double x, double y)
```

Each returns 1 when the open list took the event.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`select_press`](#select_press) (gui/bui_shared.h:1244).

*Calls:* [`select_close`](#select_close), [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="select_release"></a>

### `select_release`

`function` | [gui/bui_select.c:166](../../gui/bui_select.c#L166)

```c
int select_release(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="select_motion"></a>

### `select_motion`

`function` | [gui/bui_select.c:172](../../gui/bui_select.c#L172)

```c
int select_motion(browser_window *w, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="select_wheel"></a>

### `select_wheel`

`function` | [gui/bui_select.c:184](../../gui/bui_select.c#L184)

```c
int select_wheel(browser_window *w, double delta)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `delta` | `double` |  |  |

**Returns:** `int`

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="select_key"></a>

### `select_key`

`function` | [gui/bui_select.c:209](../../gui/bui_select.c#L209)

```c
int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |

**Returns:** `int`

*Calls:* [`select_close`](#select_close), [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="select_paint"></a>

### `select_paint`

`function` | [gui/bui_select.c:234](../../gui/bui_select.c#L234)

```c
void select_paint(cairo_t *cr, browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

*Calls:* [`content_font`](gui.bui_shared.h.md#content_font), [`draw_slice`](gui.bui_shared.h.md#draw_slice)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_select.c:6](../../gui/bui_select.c#L6)

```c
#define _GNU_SOURCE
```

bui_select -- the open list of a <select>, of the page or of an extension's popup: its place, its paint, the pointer and the keyboard (spec/select_menu.md).

The rules live in select_menu; here only the window's side of them.

---

<a id="sel_font"></a>

### `SEL_FONT`

`macro` | [gui/bui_select.c:14](../../gui/bui_select.c#L14)

```c
#define SEL_FONT
```

---

<a id="sel_pad"></a>

### `SEL_PAD`

`macro` | [gui/bui_select.c:15](../../gui/bui_select.c#L15)

```c
#define SEL_PAD
```

---

<a id="sel_indent"></a>

### `SEL_INDENT`

`macro` | [gui/bui_select.c:16](../../gui/bui_select.c#L16)

```c
#define SEL_INDENT
```

---

<a id="sel_margin"></a>

### `SEL_MARGIN`

`macro` | [gui/bui_select.c:17](../../gui/bui_select.c#L17)

```c
#define SEL_MARGIN
```

---

<a id="sel_type_ms"></a>

### `SEL_TYPE_MS`

`macro` | [gui/bui_select.c:18](../../gui/bui_select.c#L18)

```c
#define SEL_TYPE_MS
```

kept free under the list

---
