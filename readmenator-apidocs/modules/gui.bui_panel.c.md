# `gui/bui_panel.c`

> Source: [gui/bui_panel.c:1](../../gui/bui_panel.c#L1) | language `c` | coverage 32.3% | [API index](../index.md)

## Contents

- **Functions:** [`panel_measure`](#panel_measure), [`panel_focus`](#panel_focus), [`panel_caret`](#panel_caret), [`panel_point`](#panel_point), [`panel_edit`](#panel_edit), [`panel_reveal`](#panel_reveal), [`draw_label`](#draw_label), [`set_rgb`](#set_rgb), [`draw_label`](#draw_label), [`draw_label`](#draw_label), [`draw_label`](#draw_label), [`draw_label`](#draw_label), [`draw_label`](#draw_label), [`panel_items`](#panel_items), [`panel_page`](#panel_page), [`panel_shown`](#panel_shown), [`panel_paint`](#panel_paint), [`panel_press`](#panel_press), [`panel_hover`](#panel_hover), [`panel_key`](#panel_key), [`panel_focus_search`](#panel_focus_search), [`panel_field`](#panel_field), [`panel_field_changed`](#panel_field_changed)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`SET_RADIUS`](#set_radius), [`SET_CTL_R`](#set_ctl_r), [`SET_DIM`](#set_dim), [`SET_CARET_W`](#set_caret_w), [`SET_FIELD_PAD`](#set_field_pad), [`SET_PI`](#set_pi)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_panel_c__panel_caret(["panel_caret"])
    n_gui_bui_panel_c__panel_focus(["panel_focus"])
    n_gui_bui_panel_c__draw_label_359(["draw_label"])
    n_gui_bui_panel_c__draw_label_308(["draw_label"])
    n_gui_bui_panel_c__draw_label_375(["draw_label"])
    n_gui_bui_panel_c__draw_label_378(["draw_label"])
    n_gui_bui_panel_c__draw_label_414(["draw_label"])
    n_gui_bui_panel_c__draw_label_416(["draw_label"])
    n_gui_bui_panel_c__panel_field(["panel_field"])
    n_gui_bui_panel_c__panel_shown(["panel_shown"])
    n_gui_bui_panel_c__panel_measure(["panel_measure"])
    n_include_canvas_text_h__advance["canvas_text.advance"]
    n_include_utf8_step_h__u8_next["utf8_step.u8_next"]
    n_gui_bui_panel_c__panel_point(["panel_point"])
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_panel_c__panel_edit(["panel_edit"])
    n_src_textfield_c__tf_insert["textfield.tf_insert"]
    n_gui_bui_panel_c__panel_reveal(["panel_reveal"])
    n_gui_bui_shared_h__content_geometry["bui_shared.content_geometry"]
    n_gui_bui_panel_c__panel_paint(["panel_paint"])
    n_gui_bui_shared_h__bookmarks_paint["bui_shared.bookmarks_paint"]
    n_gui_bui_shared_h__settings_paint["bui_shared.settings_paint"]
    n_gui_bui_panel_c__panel_press(["panel_press"])
    n_gui_bui_shared_h__bookmarks_press["bui_shared.bookmarks_press"]
    n_gui_bui_shared_h__settings_press["bui_shared.settings_press"]
    n_gui_bui_panel_c__panel_hover(["panel_hover"])
    n_gui_bui_shared_h__bookmarks_hover["bui_shared.bookmarks_hover"]
    n_gui_bui_shared_h__settings_hover["bui_shared.settings_hover"]
    n_gui_bui_panel_c__panel_key(["panel_key"])
    n_gui_bui_shared_h__bookmarks_key["bui_shared.bookmarks_key"]
    n_gui_bui_shared_h__settings_key["bui_shared.settings_key"]
    n_gui_bui_panel_c__panel_focus_search(["panel_focus_search"])
    n_gui_bui_shared_h__bookmarks_focus_search["bui_shared.bookmarks_focus_search"]
    n_gui_bui_shared_h__settings_focus_search["bui_shared.settings_focus_search"]
    n_gui_bui_shared_h__bookmarks_field["bui_shared.bookmarks_field"]
    n_gui_bui_panel_c__panel_caret --> n_gui_bui_panel_c__panel_focus
    n_gui_bui_panel_c__draw_label_359 --> n_gui_bui_panel_c__draw_label_308
    n_gui_bui_panel_c__draw_label_375 --> n_gui_bui_panel_c__draw_label_308
    n_gui_bui_panel_c__draw_label_378 --> n_gui_bui_panel_c__draw_label_308
    n_gui_bui_panel_c__draw_label_414 --> n_gui_bui_panel_c__draw_label_308
    n_gui_bui_panel_c__draw_label_416 --> n_gui_bui_panel_c__draw_label_308
    n_gui_bui_panel_c__panel_field --> n_gui_bui_panel_c__panel_shown
    n_gui_bui_panel_c__panel_measure -.-> n_include_canvas_text_h__advance
    n_gui_bui_panel_c__panel_caret -.-> n_include_canvas_text_h__advance
    n_gui_bui_panel_c__panel_caret -.-> n_include_utf8_step_h__u8_next
    n_gui_bui_panel_c__panel_point -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_panel_c__panel_edit -.-> n_src_textfield_c__tf_insert
    n_gui_bui_panel_c__panel_reveal -.-> n_gui_bui_shared_h__content_geometry
    n_gui_bui_panel_c__panel_paint -.-> n_gui_bui_shared_h__bookmarks_paint
    n_gui_bui_panel_c__panel_paint -.-> n_gui_bui_shared_h__settings_paint
    n_gui_bui_panel_c__panel_press -.-> n_gui_bui_shared_h__bookmarks_press
    n_gui_bui_panel_c__panel_press -.-> n_gui_bui_shared_h__settings_press
    n_gui_bui_panel_c__panel_hover -.-> n_gui_bui_shared_h__bookmarks_hover
    n_gui_bui_panel_c__panel_hover -.-> n_gui_bui_shared_h__settings_hover
    n_gui_bui_panel_c__panel_key -.-> n_gui_bui_shared_h__bookmarks_key
    n_gui_bui_panel_c__panel_key -.-> n_gui_bui_shared_h__settings_key
    n_gui_bui_panel_c__panel_focus_search -.-> n_gui_bui_shared_h__bookmarks_focus_search
    n_gui_bui_panel_c__panel_focus_search -.-> n_gui_bui_shared_h__settings_focus_search
    n_gui_bui_panel_c__panel_field -.-> n_gui_bui_shared_h__bookmarks_field
```

## Functions

<a id="panel_measure"></a>

### `panel_measure`

`function` | [gui/bui_panel.c:43](../../gui/bui_panel.c#L43)

```c
double panel_measure(void *ctx, const char *s, size_t n, stp_font f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `f` | `stp_font` |  |  |

**Returns:** `double`

*Calls:* [`advance`](include.canvas_text.h.md#advance)

---

<a id="panel_focus"></a>

### `panel_focus`

`function` | [gui/bui_panel.c:57](../../gui/bui_panel.c#L57)

```c
void panel_focus(panel_ui *p, int act, int arg, int ring)
```

stp_measure; ctx is the cairo_t

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `panel_ui *` |  |  |
| `act` | `int` |  |  |
| `arg` | `int` |  |  |
| `ring` | `int` |  |  |

> **Inherited:** Documentation from [`panel_focus`](#panel_focus) (gui/bui_shared.h:119).

*Called by:* [`panel_caret`](#panel_caret)

---

<a id="panel_caret"></a>

### `panel_caret`

`function` | [gui/bui_panel.c:63](../../gui/bui_panel.c#L63)

```c
void panel_caret(browser_window *w, panel_ui *p, const stp_item *it, double x)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `p` | `panel_ui *` |  |  |
| `it` | `stp_item *` |  |  |
| `x` | `double` |  |  |

*Calls:* [`panel_focus`](#panel_focus), [`advance`](include.canvas_text.h.md#advance), [`u8_next`](include.utf8_step.h.md#u8_next)

---

<a id="panel_point"></a>

### `panel_point`

`function` | [gui/bui_panel.c:81](../../gui/bui_panel.c#L81)

```c
int panel_point(browser_window *w, panel_ui *p, const stp_item *it)
```

a press on a field

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `p` | `panel_ui *` |  |  |
| `it` | `stp_item *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`panel_point`](#panel_point) (gui/bui_shared.h:121).

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="panel_edit"></a>

### `panel_edit`

`function` | [gui/bui_panel.c:87](../../gui/bui_panel.c#L87)

```c
int panel_edit(tf_field *f, xkb_keysym_t sym, const char *utf8, int n)
```

it may be NULL; returns the css_cursor

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`panel_edit`](#panel_edit) (gui/bui_shared.h:122).

*Calls:* [`tf_insert`](src.textfield.c.md#tf_insert)

---

<a id="panel_reveal"></a>

### `panel_reveal`

`function` | [gui/bui_panel.c:102](../../gui/bui_panel.c#L102)

```c
void panel_reveal(browser_window *w, const panel_ui *p, const stp_layout *l)
```

0 not a key of a field, 1 caret, 2 text

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `p` | `panel_ui *` |  |  |
| `l` | `stp_layout *` |  |  |

> **Inherited:** Documentation from [`panel_reveal`](#panel_reveal) (gui/bui_shared.h:123).

*Calls:* [`content_geometry`](gui.bui_shared.h.md#content_geometry)

---

<a id="draw_label"></a>

### `draw_label`

`function` | [gui/bui_panel.c:308](../../gui/bui_panel.c#L308)

```c
draw_label(cr, it->label, (stp_rect)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `label` | `it->` |  |  |
| `stp_rect` |  |  |  |

*Called by:* [`draw_label`](#draw_label), [`draw_label`](#draw_label), [`draw_label`](#draw_label), [`draw_label`](#draw_label), [`draw_label`](#draw_label)

---

<a id="set_rgb"></a>

### `set_rgb`

`function` | [gui/bui_panel.c:349](../../gui/bui_panel.c#L349)

```c
set_rgb(cr, strong ? (ui_rgb)
```

0xRRGGBB author colour -> theme RGB

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ui_rgb` | `strong ? ( )` |  |  |

> **Inherited:** Documentation from [`set_rgb`](#set_rgb) (gui/browser_ui_internal.h:121).

---

<a id="draw_label"></a>

### `draw_label`

`function` | [gui/bui_panel.c:359](../../gui/bui_panel.c#L359)

```c
draw_label(cr, it->label, (stp_rect)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `label` | `it->` |  |  |
| `stp_rect` |  |  |  |

*Calls:* [`draw_label`](#draw_label)

---

<a id="draw_label"></a>

### `draw_label`

`function` | [gui/bui_panel.c:375](../../gui/bui_panel.c#L375)

```c
draw_label(cr, it->sub, (stp_rect)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sub` | `it->` |  |  |
| `stp_rect` |  |  |  |

*Calls:* [`draw_label`](#draw_label)

---

<a id="draw_label"></a>

### `draw_label`

`function` | [gui/bui_panel.c:378](../../gui/bui_panel.c#L378)

```c
draw_label(cr, it->label, (stp_rect)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `label` | `it->` |  |  |
| `stp_rect` |  |  |  |

*Calls:* [`draw_label`](#draw_label)

---

<a id="draw_label"></a>

### `draw_label`

`function` | [gui/bui_panel.c:414](../../gui/bui_panel.c#L414)

```c
draw_label(cr, it->label, (stp_rect)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `label` | `it->` |  |  |
| `stp_rect` |  |  |  |

*Calls:* [`draw_label`](#draw_label)

---

<a id="draw_label"></a>

### `draw_label`

`function` | [gui/bui_panel.c:416](../../gui/bui_panel.c#L416)

```c
draw_label(cr, it->sub, (stp_rect)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sub` | `it->` |  |  |
| `stp_rect` |  |  |  |

*Calls:* [`draw_label`](#draw_label)

---

<a id="panel_items"></a>

### `panel_items`

`function` | [gui/bui_panel.c:428](../../gui/bui_panel.c#L428)

```c
void panel_items(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_layout *l)
```

scrolls to the focus

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `p` | `panel_ui *` |  |  |
| `l` | `stp_layout *` |  |  |

> **Inherited:** Documentation from [`panel_items`](#panel_items) (gui/bui_shared.h:124).

---

<a id="panel_page"></a>

### `panel_page`

`function` | [gui/bui_panel.c:432](../../gui/bui_panel.c#L432)

```c
void panel_page(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_layout *l, double top, double h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `p` | `panel_ui *` |  |  |
| `l` | `stp_layout *` |  |  |
| `top` | `double` |  |  |
| `h` | `double` |  |  |

---

<a id="panel_shown"></a>

### `panel_shown`

`function` | [gui/bui_panel.c:454](../../gui/bui_panel.c#L454)

```c
int panel_shown(const browser_window *w)
```

The panel of the tab on screen; panel_field also answers for the star panel.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`panel_shown`](#panel_shown) (gui/bui_shared.h:127).

*Called by:* [`panel_field`](#panel_field)

---

<a id="panel_paint"></a>

### `panel_paint`

`function` | [gui/bui_panel.c:458](../../gui/bui_panel.c#L458)

```c
void panel_paint(cairo_t *cr, browser_window *w, double top, double h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `top` | `double` |  |  |
| `h` | `double` |  |  |

*Calls:* [`bookmarks_paint`](gui.bui_shared.h.md#bookmarks_paint), [`settings_paint`](gui.bui_shared.h.md#settings_paint)

---

<a id="panel_press"></a>

### `panel_press`

`function` | [gui/bui_panel.c:462](../../gui/bui_panel.c#L462)

```c
void panel_press(browser_window *w, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

*Calls:* [`bookmarks_press`](gui.bui_shared.h.md#bookmarks_press), [`settings_press`](gui.bui_shared.h.md#settings_press)

---

<a id="panel_hover"></a>

### `panel_hover`

`function` | [gui/bui_panel.c:466](../../gui/bui_panel.c#L466)

```c
int panel_hover(browser_window *w, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

*Calls:* [`bookmarks_hover`](gui.bui_shared.h.md#bookmarks_hover), [`settings_hover`](gui.bui_shared.h.md#settings_hover)

---

<a id="panel_key"></a>

### `panel_key`

`function` | [gui/bui_panel.c:470](../../gui/bui_panel.c#L470)

```c
int panel_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)
```

returns the css_cursor

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |
| `ctrl` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`panel_key`](#panel_key) (gui/bui_shared.h:131).

*Calls:* [`bookmarks_key`](gui.bui_shared.h.md#bookmarks_key), [`settings_key`](gui.bui_shared.h.md#settings_key)

---

<a id="panel_focus_search"></a>

### `panel_focus_search`

`function` | [gui/bui_panel.c:474](../../gui/bui_panel.c#L474)

```c
void panel_focus_search(browser_window *w)
```

1 = used

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`panel_focus_search`](#panel_focus_search) (gui/bui_shared.h:132).

*Calls:* [`bookmarks_focus_search`](gui.bui_shared.h.md#bookmarks_focus_search), [`settings_focus_search`](gui.bui_shared.h.md#settings_focus_search)

---

<a id="panel_field"></a>

### `panel_field`

`function` | [gui/bui_panel.c:478](../../gui/bui_panel.c#L478)

```c
tf_field *panel_field(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `tf_field *`

*Calls:* [`panel_shown`](#panel_shown), [`bookmarks_field`](gui.bui_shared.h.md#bookmarks_field), [`settings_field`](gui.bui_shared.h.md#settings_field), [`star_field`](gui.bui_shared.h.md#star_field), [`star_shown`](gui.bui_shared.h.md#star_shown)

---

<a id="panel_field_changed"></a>

### `panel_field_changed`

`function` | [gui/bui_panel.c:485](../../gui/bui_panel.c#L485)

```c
void panel_field_changed(browser_window *w)
```

the field that has the keyboard, or NULL

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`panel_field_changed`](#panel_field_changed) (gui/bui_shared.h:134).

*Calls:* [`bookmarks_field_changed`](gui.bui_shared.h.md#bookmarks_field_changed), [`settings_field_changed`](gui.bui_shared.h.md#settings_field_changed), [`star_field_changed`](gui.bui_shared.h.md#star_field_changed), [`star_shown`](gui.bui_shared.h.md#star_shown)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_panel.c:7](../../gui/bui_panel.c#L7)

```c
#define _GNU_SOURCE
```

---

<a id="set_radius"></a>

### `SET_RADIUS`

`macro` | [gui/bui_panel.c:15](../../gui/bui_panel.c#L15)

```c
#define SET_RADIUS
```

---

<a id="set_ctl_r"></a>

### `SET_CTL_R`

`macro` | [gui/bui_panel.c:16](../../gui/bui_panel.c#L16)

```c
#define SET_CTL_R
```

---

<a id="set_dim"></a>

### `SET_DIM`

`macro` | [gui/bui_panel.c:17](../../gui/bui_panel.c#L17)

```c
#define SET_DIM
```

---

<a id="set_caret_w"></a>

### `SET_CARET_W`

`macro` | [gui/bui_panel.c:18](../../gui/bui_panel.c#L18)

```c
#define SET_CARET_W
```

---

<a id="set_field_pad"></a>

### `SET_FIELD_PAD`

`macro` | [gui/bui_panel.c:19](../../gui/bui_panel.c#L19)

```c
#define SET_FIELD_PAD
```

---

<a id="set_pi"></a>

### `SET_PI`

`macro` | [gui/bui_panel.c:20](../../gui/bui_panel.c#L20)

```c
#define SET_PI
```

---
