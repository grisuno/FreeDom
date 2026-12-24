# `gui/bui_files.c`

> Source: [gui/bui_files.c:1](../../gui/bui_files.c#L1) | language `c` | coverage 46.7% | [API index](../index.md)

## Contents

- **Functions:** [`files_forget`](#files_forget), [`files_move`](#files_move), [`files_press`](#files_press), [`files_from_page`](#files_from_page), [`files_form_multipart`](#files_form_multipart), [`files_width`](#files_width), [`files_paint`](#files_paint)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`FILES_EMPTY`](#files_empty), [`FILES_EMPTYS`](#files_emptys), [`FILES_BROWSE`](#files_browse), [`FILES_GAP`](#files_gap), [`FILES_LABEL_EM`](#files_label_em), [`FILES_BTN_PX`](#files_btn_px)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_files_c__files_move(["files_move"])
    n_gui_bui_files_c__files_forget(["files_forget"])
    n_gui_bui_files_c__files_from_page(["files_from_page"])
    n_gui_bui_files_c__files_press(["files_press"])
    n_gui_bui_shared_h__page_trusted["bui_shared.page_trusted"]
    n_src_net_guard_c__decides["net_guard.decides"]
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_shared_h__picker_shown["bui_shared.picker_shown"]
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_files_c__files_form_multipart(["files_form_multipart"])
    n_gui_bui_shared_h__form_fields["bui_shared.form_fields"]
    n_gui_bui_shared_h__read_file_bounded["bui_shared.read_file_bounded"]
    n_src_form_c__fm_multipart["form.fm_multipart"]
    n_gui_bui_files_c__files_width(["files_width"])
    n_gui_bui_shared_h__control_font["bui_shared.control_font"]
    n_gui_bui_files_c__files_paint(["files_paint"])
    n_gui_bui_shared_h__draw_slice["bui_shared.draw_slice"]
    n_gui_bui_shared_h__measure_slice["bui_shared.measure_slice"]
    n_gui_bui_shared_h__paint_button_face["bui_shared.paint_button_face"]
    n_gui_bui_shared_h__set_packed_rgba["bui_shared.set_packed_rgba"]
    n_gui_bui_files_c__files_move --> n_gui_bui_files_c__files_forget
    n_gui_bui_files_c__files_from_page --> n_gui_bui_files_c__files_forget
    n_gui_bui_files_c__files_press -.-> n_gui_bui_shared_h__page_trusted
    n_gui_bui_files_c__files_press -.-> n_src_net_guard_c__decides
    n_gui_bui_files_c__files_from_page -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_files_c__files_from_page -.-> n_gui_bui_shared_h__picker_shown
    n_gui_bui_files_c__files_from_page -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_files_c__files_form_multipart -.-> n_gui_bui_shared_h__form_fields
    n_gui_bui_files_c__files_form_multipart -.-> n_gui_bui_shared_h__read_file_bounded
    n_gui_bui_files_c__files_form_multipart -.-> n_src_form_c__fm_multipart
    n_gui_bui_files_c__files_width -.-> n_gui_bui_shared_h__control_font
    n_gui_bui_files_c__files_paint -.-> n_gui_bui_shared_h__control_font
    n_gui_bui_files_c__files_paint -.-> n_gui_bui_shared_h__draw_slice
    n_gui_bui_files_c__files_paint -.-> n_gui_bui_shared_h__measure_slice
    n_gui_bui_files_c__files_paint -.-> n_gui_bui_shared_h__paint_button_face
    n_gui_bui_files_c__files_paint -.-> n_gui_bui_shared_h__set_packed_rgba
```

## Functions

<a id="files_forget"></a>

### `files_forget`

`function` | [gui/bui_files.c:21](../../gui/bui_files.c#L21)

```c
void files_forget(ui_input_state *st)
```

--- <input type=file> (bui_files.c, spec/js_blob.md) ---

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `ui_input_state *` |  |  |

> **Inherited:** Documentation from [`files_forget`](#files_forget) (gui/bui_shared.h:1031).

*Called by:* [`files_from_page`](#files_from_page), [`files_move`](#files_move)

---

<a id="files_move"></a>

### `files_move`

`function` | [gui/bui_files.c:30](../../gui/bui_files.c#L30)

```c
void files_move(ui_input_state *to, ui_input_state *from)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `to` | `ui_input_state *` |  |  |
| `from` | `ui_input_state *` |  |  |

*Calls:* [`files_forget`](#files_forget)

---

<a id="files_press"></a>

### `files_press`

`function` | [gui/bui_files.c:89](../../gui/bui_files.c#L89)

```c
void files_press(browser_window *w, const rd_block *b)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |

*Calls:* [`page_trusted`](gui.bui_shared.h.md#page_trusted), [`decides`](src.net_guard.c.md#decides)

---

<a id="files_from_page"></a>

### `files_from_page`

`function` | [gui/bui_files.c:96](../../gui/bui_files.c#L96)

```c
void files_from_page(browser_window *w, uint32_t uid, const tab_page *page)
```

the user pressed the control

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |
| `page` | `tab_page *` |  |  |

> **Inherited:** Documentation from [`files_from_page`](#files_from_page) (gui/bui_shared.h:1034).

*Calls:* [`files_forget`](#files_forget), [`now_ms`](gui.bui_shared.h.md#now_ms), [`picker_shown`](gui.bui_shared.h.md#picker_shown), [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="files_form_multipart"></a>

### `files_form_multipart`

`function` | [gui/bui_files.c:118](../../gui/bui_files.c#L118)

```c
int files_form_multipart(browser_window *w, const rd_block *rep, char **out, size_t *len)
```

TAB_WS_FILES of a window on screen

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `rep` | `rd_block *` |  |  |
| `out` | `char **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`files_form_multipart`](#files_form_multipart) (gui/bui_shared.h:1035).

*Calls:* [`form_fields`](gui.bui_shared.h.md#form_fields), [`read_file_bounded`](gui.bui_shared.h.md#read_file_bounded), [`fm_multipart`](src.form.c.md#fm_multipart)

---

<a id="files_width"></a>

### `files_width`

`function` | [gui/bui_files.c:162](../../gui/bui_files.c#L162)

```c
double files_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail)
```

owned body; -1 a file did not read or fit

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `avail` | `double` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`files_width`](#files_width) (gui/bui_shared.h:1036).

*Calls:* [`control_font`](gui.bui_shared.h.md#control_font)

---

<a id="files_paint"></a>

### `files_paint`

`function` | [gui/bui_files.c:170](../../gui/bui_files.c#L170)

```c
void files_paint(cairo_t *cr, browser_window *w, const rd_block *b, double x, double y, double width, double baseline, double height)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `width` | `double` |  |  |
| `baseline` | `double` |  |  |
| `height` | `double` |  |  |

*Calls:* [`control_font`](gui.bui_shared.h.md#control_font), [`draw_slice`](gui.bui_shared.h.md#draw_slice), [`measure_slice`](gui.bui_shared.h.md#measure_slice), [`paint_button_face`](gui.bui_shared.h.md#paint_button_face), [`set_packed_rgba`](gui.bui_shared.h.md#set_packed_rgba)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_files.c:6](../../gui/bui_files.c#L6)

```c
#define _GNU_SOURCE
```

bui_files -- <input type=file> in the window (spec/js_blob.md): opens the file panel for a control, keeps what the user picked, gives it to the page that asked, paints it and submits it for a page without script.

Only a press of the user opens the panel, whatever a page's worker says.

---

<a id="files_empty"></a>

### `FILES_EMPTY`

`macro` | [gui/bui_files.c:14](../../gui/bui_files.c#L14)

```c
#define FILES_EMPTY
```

---

<a id="files_emptys"></a>

### `FILES_EMPTYS`

`macro` | [gui/bui_files.c:15](../../gui/bui_files.c#L15)

```c
#define FILES_EMPTYS
```

---

<a id="files_browse"></a>

### `FILES_BROWSE`

`macro` | [gui/bui_files.c:16](../../gui/bui_files.c#L16)

```c
#define FILES_BROWSE
```

---

<a id="files_gap"></a>

### `FILES_GAP`

`macro` | [gui/bui_files.c:17](../../gui/bui_files.c#L17)

```c
#define FILES_GAP
```

---

<a id="files_label_em"></a>

### `FILES_LABEL_EM`

`macro` | [gui/bui_files.c:18](../../gui/bui_files.c#L18)

```c
#define FILES_LABEL_EM
```

between the button and the label

---

<a id="files_btn_px"></a>

### `FILES_BTN_PX`

`macro` `inline` | [gui/bui_files.c:19](../../gui/bui_files.c#L19)

```c
#define FILES_BTN_PX
```

the label's least width

---
