# `gui/bui_textsel.c`

> Source: [gui/bui_textsel.c:1](../../gui/bui_textsel.c#L1) | language `c` | coverage 55.0% | [API index](../index.md)

## Contents

- **Structs:** [`text_sel`](#text_sel), [`pieces`](#pieces)
- **Functions:** [`textsel_free`](#textsel_free), [`textsel_over_text`](#textsel_over_text), [`textsel_text`](#textsel_text), [`textsel_clear`](#textsel_clear), [`textsel_cancel_press`](#textsel_cancel_press), [`textsel_all`](#textsel_all), [`textsel_press`](#textsel_press), [`textsel_motion`](#textsel_motion), [`textsel_release`](#textsel_release), [`textsel_step`](#textsel_step), [`textsel_sync`](#textsel_sync), [`textsel_paint_frag`](#textsel_paint_frag)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`TSEL_SLOP`](#tsel_slop), [`TSEL_SCROLL_MS`](#tsel_scroll_ms), [`TSEL_CONTEXT`](#tsel_context), [`TSEL_PAGE_MAX`](#tsel_page_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class text_sel
    <<struct>> text_sel
    class pieces
    <<struct>> pieces
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_textsel_c__textsel_cancel_press(["textsel_cancel_press"])
    n_gui_bui_textsel_c__textsel_clear(["textsel_clear"])
    n_gui_bui_textsel_c__textsel_press(["textsel_press"])
    n_gui_bui_textsel_c__textsel_step(["textsel_step"])
    n_gui_bui_textsel_c__textsel_motion(["textsel_motion"])
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_textsel_c__textsel_all(["textsel_all"])
    n_include_text_select_h__txs_all["text_select.txs_all"]
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_include_text_select_h__txs_para["text_select.txs_para"]
    n_include_text_select_h__txs_word["text_select.txs_word"]
    n_include_text_select_h__txs_cmp["text_select.txs_cmp"]
    n_gui_bui_shared_h__content_geometry["bui_shared.content_geometry"]
    n_gui_bui_shared_h__scroll_max["bui_shared.scroll_max"]
    n_gui_bui_textsel_c__textsel_paint_frag(["textsel_paint_frag"])
    n_gui_bui_shared_h__styled_advance["bui_shared.styled_advance"]
    n_include_text_select_h__txs_order["text_select.txs_order"]
    n_gui_bui_textsel_c__textsel_cancel_press --> n_gui_bui_textsel_c__textsel_clear
    n_gui_bui_textsel_c__textsel_press --> n_gui_bui_textsel_c__textsel_clear
    n_gui_bui_textsel_c__textsel_step --> n_gui_bui_textsel_c__textsel_motion
    n_gui_bui_textsel_c__textsel_clear -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_textsel_c__textsel_all -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_textsel_c__textsel_all -.-> n_include_text_select_h__txs_all
    n_gui_bui_textsel_c__textsel_press -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_textsel_c__textsel_press -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_textsel_c__textsel_press -.-> n_include_text_select_h__txs_para
    n_gui_bui_textsel_c__textsel_press -.-> n_include_text_select_h__txs_word
    n_gui_bui_textsel_c__textsel_motion -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_textsel_c__textsel_motion -.-> n_include_text_select_h__txs_cmp
    n_gui_bui_textsel_c__textsel_step -.-> n_gui_bui_shared_h__content_geometry
    n_gui_bui_textsel_c__textsel_step -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_textsel_c__textsel_step -.-> n_gui_bui_shared_h__scroll_max
    n_gui_bui_textsel_c__textsel_paint_frag -.-> n_gui_bui_shared_h__styled_advance
    n_gui_bui_textsel_c__textsel_paint_frag -.-> n_include_text_select_h__txs_cmp
    n_gui_bui_textsel_c__textsel_paint_frag -.-> n_include_text_select_h__txs_order
```

## Structs

<a id="text_sel"></a>

### `text_sel`

`struct` | [gui/bui_textsel.c:19](../../gui/bui_textsel.c#L19)

```c
struct text_sel
```

---

<a id="pieces"></a>

### `pieces`

`struct` `const` | [gui/bui_textsel.c:162](../../gui/bui_textsel.c#L162)

```c
typedef struct pieces { txs_piece *p; const rc_frag **f; double *gap; size_t n, cap; } pieces;
```

---

## Functions

<a id="textsel_free"></a>

### `textsel_free`

`function` | [gui/bui_textsel.c:63](../../gui/bui_textsel.c#L63)

```c
void textsel_free(browser_window *w)
```

bui_textsel.c: selecting the page's text (spec/text_select.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`textsel_free`](#textsel_free) (gui/bui_shared.h:33).

---

<a id="textsel_over_text"></a>

### `textsel_over_text`

`function` | [gui/bui_textsel.c:255](../../gui/bui_textsel.c#L255)

```c
int textsel_over_text(browser_window *w, double x, double y)
```

scrolls while dragging outside; ms or -1

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`textsel_over_text`](#textsel_over_text) (gui/bui_shared.h:41).

---

<a id="textsel_text"></a>

### `textsel_text`

`function` `const` | [gui/bui_textsel.c:260](../../gui/bui_textsel.c#L260)

```c
const char *textsel_text(browser_window *w, size_t *len)
```

before painting a frame

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`textsel_text`](#textsel_text) (gui/bui_shared.h:43).

---

<a id="textsel_clear"></a>

### `textsel_clear`

`function` | [gui/bui_textsel.c:293](../../gui/bui_textsel.c#L293)

```c
void textsel_clear(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw)

*Called by:* [`textsel_cancel_press`](#textsel_cancel_press), [`textsel_press`](#textsel_press)

---

<a id="textsel_cancel_press"></a>

### `textsel_cancel_press`

`function` | [gui/bui_textsel.c:303](../../gui/bui_textsel.c#L303)

```c
void textsel_cancel_press(browser_window *w)
```

The page cancelled the press: it is not the start of a selection.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`textsel_clear`](#textsel_clear)

---

<a id="textsel_all"></a>

### `textsel_all`

`function` | [gui/bui_textsel.c:307](../../gui/bui_textsel.c#L307)

```c
void textsel_all(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw), [`txs_all`](include.text_select.h.md#txs_all)

---

<a id="textsel_press"></a>

### `textsel_press`

`function` | [gui/bui_textsel.c:327](../../gui/bui_textsel.c#L327)

```c
void textsel_press(browser_window *w, double x, double y, int shift)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `shift` | `int` |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`redraw`](gui.bui_shared.h.md#redraw), [`textsel_clear`](#textsel_clear), [`txs_para`](include.text_select.h.md#txs_para), [`txs_word`](include.text_select.h.md#txs_word)

---

<a id="textsel_motion"></a>

### `textsel_motion`

`function` | [gui/bui_textsel.c:357](../../gui/bui_textsel.c#L357)

```c
int textsel_motion(browser_window *w, double x, double y)
```

the page prevented its mousedown

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`textsel_motion`](#textsel_motion) (gui/bui_shared.h:38).

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw), [`txs_cmp`](include.text_select.h.md#txs_cmp)

*Called by:* [`textsel_step`](#textsel_step)

---

<a id="textsel_release"></a>

### `textsel_release`

`function` | [gui/bui_textsel.c:372](../../gui/bui_textsel.c#L372)

```c
int textsel_release(browser_window *w)
```

1: a selecting press is down

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`textsel_release`](#textsel_release) (gui/bui_shared.h:39).

---

<a id="textsel_step"></a>

### `textsel_step`

`function` | [gui/bui_textsel.c:381](../../gui/bui_textsel.c#L381)

```c
int textsel_step(browser_window *w)
```

A drag held past the edge keeps scrolling. ms until the next step, -1 none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Calls:* [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`redraw`](gui.bui_shared.h.md#redraw), [`scroll_max`](gui.bui_shared.h.md#scroll_max), [`textsel_motion`](#textsel_motion)

---

<a id="textsel_sync"></a>

### `textsel_sync`

`function` | [gui/bui_textsel.c:395](../../gui/bui_textsel.c#L395)

```c
void textsel_sync(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="textsel_paint_frag"></a>

### `textsel_paint_frag`

`function` | [gui/bui_textsel.c:400](../../gui/bui_textsel.c#L400)

```c
void textsel_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f, double fx, double ry, double rh, double gap)
```

The selected part of fragment f, behind its glyphs.

Its font is already the current one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `f` | `rc_frag *` |  |  |
| `fx` | `double` |  |  |
| `ry` | `double` |  |  |
| `rh` | `double` |  |  |
| `gap` | `double` |  |  |

*Calls:* [`styled_advance`](gui.bui_shared.h.md#styled_advance), [`txs_cmp`](include.text_select.h.md#txs_cmp), [`txs_order`](include.text_select.h.md#txs_order)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_textsel.c:6](../../gui/bui_textsel.c#L6)

```c
#define _GNU_SOURCE
```

bui_textsel -- selecting the text of the page with the pointer and copying it (spec/text_select.md).

The rules live in text_select; here only what the window knows: which fragments are painted where, and which document they belong to.

---

<a id="tsel_slop"></a>

### `TSEL_SLOP`

`macro` | [gui/bui_textsel.c:14](../../gui/bui_textsel.c#L14)

```c
#define TSEL_SLOP
```

---

<a id="tsel_scroll_ms"></a>

### `TSEL_SCROLL_MS`

`macro` | [gui/bui_textsel.c:15](../../gui/bui_textsel.c#L15)

```c
#define TSEL_SCROLL_MS
```

px a press may move and still be a click

---

<a id="tsel_context"></a>

### `TSEL_CONTEXT`

`macro` | [gui/bui_textsel.c:16](../../gui/bui_textsel.c#L16)

```c
#define TSEL_CONTEXT
```

---

<a id="tsel_page_max"></a>

### `TSEL_PAGE_MAX`

`macro` | [gui/bui_textsel.c:17](../../gui/bui_textsel.c#L17)

```c
#define TSEL_PAGE_MAX
```

characters before the selection the page gets to find it

---
