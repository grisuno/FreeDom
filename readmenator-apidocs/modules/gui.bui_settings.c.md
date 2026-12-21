# `gui/bui_settings.c`

> Source: [gui/bui_settings.c:1](../../gui/bui_settings.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Structs:** [`ext_entry`](#ext_entry), [`settings_panel`](#settings_panel), [`host_pick`](#host_pick)
- **Type Aliases:** [`dir`](#dir)
- **Functions:** [`settings_page`](#settings_page), [`settings_shown`](#settings_shown), [`settings_free`](#settings_free), [`settings_open`](#settings_open), [`settings_field`](#settings_field), [`settings_field_changed`](#settings_field_changed), [`settings_press`](#settings_press), [`settings_hover`](#settings_hover), [`settings_focus_search`](#settings_focus_search), [`settings_key`](#settings_key), [`draw_label`](#draw_label), [`draw_label`](#draw_label), [`draw_label`](#draw_label), [`draw_label`](#draw_label), [`settings_paint`](#settings_paint)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`SET_RADIUS`](#set_radius), [`SET_CTL_R`](#set_ctl_r), [`SET_DIM`](#set_dim), [`SET_CARET_W`](#set_caret_w), [`SET_FIELD_PAD`](#set_field_pad), [`SET_NOTE_MAX`](#set_note_max), [`SET_PI`](#set_pi)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class dir
    <<type_alias>> dir
    class ext_entry
    <<struct>> ext_entry
    class settings_panel
    <<struct>> settings_panel
    class host_pick
    <<struct>> host_pick
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_settings_c__settings_field(["settings_field"])
    n_gui_bui_settings_c__settings_shown(["settings_shown"])
    n_gui_bui_settings_c__settings_key(["settings_key"])
    n_gui_bui_settings_c__settings_field_changed(["settings_field_changed"])
    n_gui_bui_settings_c__draw_label_813(["draw_label"])
    n_gui_bui_settings_c__draw_label_762(["draw_label"])
    n_gui_bui_settings_c__draw_label_839(["draw_label"])
    n_gui_bui_settings_c__draw_label_841(["draw_label"])
    n_gui_bui_settings_c__settings_open(["settings_open"])
    n_src_settings_page_c__stp_cat_from_query["settings_page.stp_cat_from_query"]
    n_gui_bui_settings_c__settings_press(["settings_press"])
    n_gui_bui_shared_h__content_geometry["bui_shared.content_geometry"]
    n_include_utf8_step_h__u8_next["utf8_step.u8_next"]
    n_gui_bui_settings_c__settings_hover(["settings_hover"])
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_settings_c__settings_focus_search(["settings_focus_search"])
    n_src_textfield_c__tf_insert["textfield.tf_insert"]
    n_gui_bui_settings_c__settings_field --> n_gui_bui_settings_c__settings_shown
    n_gui_bui_settings_c__settings_key --> n_gui_bui_settings_c__settings_field
    n_gui_bui_settings_c__settings_key --> n_gui_bui_settings_c__settings_field_changed
    n_gui_bui_settings_c__draw_label_813 --> n_gui_bui_settings_c__draw_label_762
    n_gui_bui_settings_c__draw_label_839 --> n_gui_bui_settings_c__draw_label_762
    n_gui_bui_settings_c__draw_label_841 --> n_gui_bui_settings_c__draw_label_762
    n_gui_bui_settings_c__settings_open -.-> n_src_settings_page_c__stp_cat_from_query
    n_gui_bui_settings_c__settings_press -.-> n_gui_bui_shared_h__content_geometry
    n_gui_bui_settings_c__settings_press -.-> n_include_utf8_step_h__u8_next
    n_gui_bui_settings_c__settings_hover -.-> n_gui_bui_shared_h__content_geometry
    n_gui_bui_settings_c__settings_hover -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_settings_c__settings_focus_search -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_settings_c__settings_key -.-> n_src_textfield_c__tf_insert
```

## Structs

<a id="ext_entry"></a>

### `ext_entry`

`struct` | [gui/bui_settings.c:24](../../gui/bui_settings.c#L24)

```c
typedef struct ext_entry { char dir[PATH_MAX]; char file[256]; char name[256]; } ext_entry;
```

---

<a id="settings_panel"></a>

### `settings_panel`

`struct` | [gui/bui_settings.c:26](../../gui/bui_settings.c#L26)

```c
struct settings_panel
```

---

<a id="host_pick"></a>

### `host_pick`

`struct` `const` | [gui/bui_settings.c:96](../../gui/bui_settings.c#L96)

```c
typedef struct host_pick { const char *want; const char **v; size_t n, cap; } host_pick;
```

---

## Type Aliases

<a id="dir"></a>

### `dir`

`type_alias` | [gui/bui_settings.c:23](../../gui/bui_settings.c#L23)

```c
typedef struct ext_entry { char dir[PATH_MAX];
```

define SET_RADIUS   9.0 define SET_CTL_R    6.0 define SET_DIM      0.62 define SET_CARET_W  1.4 define SET_FIELD_PAD 10.0 define SET_NOTE_MAX 200 define SET_PI       3.14159265358979323846

---

## Functions

<a id="settings_page"></a>

### `settings_page`

`function` | [gui/bui_settings.c:3](../../gui/bui_settings.c#L3)

```c
* rectangle comes from settings_page (pure);
```

**Returns:** `* rectangle comes from`

---

<a id="settings_shown"></a>

### `settings_shown`

`function` | [gui/bui_settings.c:455](../../gui/bui_settings.c#L455)

```c
int settings_shown(const browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`settings_field`](#settings_field)

---

<a id="settings_free"></a>

### `settings_free`

`function` | [gui/bui_settings.c:457](../../gui/bui_settings.c#L457)

```c
void settings_free(browser_window *w)
```

query names the category; 0 ok

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`settings_free`](#settings_free) (gui/bui_shared.h:30).

---

<a id="settings_open"></a>

### `settings_open`

`function` | [gui/bui_settings.c:464](../../gui/bui_settings.c#L464)

```c
int settings_open(browser_window *w, const char *query)
```

bui_settings.c: the native settings panel (spec/settings_page.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `query` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`settings_open`](#settings_open) (gui/bui_shared.h:29).

*Calls:* [`stp_cat_from_query`](src.settings_page.c.md#stp_cat_from_query)

---

<a id="settings_field"></a>

### `settings_field`

`function` | [gui/bui_settings.c:480](../../gui/bui_settings.c#L480)

```c
tf_field *settings_field(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `tf_field *`

*Calls:* [`settings_shown`](#settings_shown)

*Called by:* [`settings_key`](#settings_key)

---

<a id="settings_field_changed"></a>

### `settings_field_changed`

`function` | [gui/bui_settings.c:485](../../gui/bui_settings.c#L485)

```c
void settings_field_changed(browser_window *w)
```

the field that has the keyboard, or NULL

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`settings_field_changed`](#settings_field_changed) (gui/bui_shared.h:38).

*Called by:* [`settings_key`](#settings_key)

---

<a id="settings_press"></a>

### `settings_press`

`function` | [gui/bui_settings.c:498](../../gui/bui_settings.c#L498)

```c
void settings_press(browser_window *w, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

*Calls:* [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`u8_next`](include.utf8_step.h.md#u8_next)

---

<a id="settings_hover"></a>

### `settings_hover`

`function` | [gui/bui_settings.c:527](../../gui/bui_settings.c#L527)

```c
int settings_hover(browser_window *w, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

*Calls:* [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="settings_focus_search"></a>

### `settings_focus_search`

`function` | [gui/bui_settings.c:552](../../gui/bui_settings.c#L552)

```c
void settings_focus_search(browser_window *w)
```

1 = used

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`settings_focus_search`](#settings_focus_search) (gui/bui_shared.h:36).

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="settings_key"></a>

### `settings_key`

`function` | [gui/bui_settings.c:559](../../gui/bui_settings.c#L559)

```c
int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)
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

> **Inherited:** Documentation from [`settings_key`](#settings_key) (gui/bui_shared.h:35).

*Calls:* [`settings_field`](#settings_field), [`settings_field_changed`](#settings_field_changed), [`tf_insert`](src.textfield.c.md#tf_insert)

---

<a id="draw_label"></a>

### `draw_label`

`function` | [gui/bui_settings.c:762](../../gui/bui_settings.c#L762)

```c
draw_label(cr, it->label, (stp_rect)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `label` | `it->` |  |  |
| `stp_rect` |  |  |  |

*Called by:* [`draw_label`](#draw_label), [`draw_label`](#draw_label), [`draw_label`](#draw_label)

---

<a id="draw_label"></a>

### `draw_label`

`function` | [gui/bui_settings.c:813](../../gui/bui_settings.c#L813)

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

`function` | [gui/bui_settings.c:839](../../gui/bui_settings.c#L839)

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

`function` | [gui/bui_settings.c:841](../../gui/bui_settings.c#L841)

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

<a id="settings_paint"></a>

### `settings_paint`

`function` | [gui/bui_settings.c:853](../../gui/bui_settings.c#L853)

```c
void settings_paint(cairo_t *cr, browser_window *w, double top, double h)
```

this tab shows it

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `top` | `double` |  |  |
| `h` | `double` |  |  |

> **Inherited:** Documentation from [`settings_paint`](#settings_paint) (gui/bui_shared.h:32).

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_settings.c:8](../../gui/bui_settings.c#L8)

```c
#define _GNU_SOURCE
```

---

<a id="set_radius"></a>

### `SET_RADIUS`

`macro` | [gui/bui_settings.c:16](../../gui/bui_settings.c#L16)

```c
#define SET_RADIUS
```

---

<a id="set_ctl_r"></a>

### `SET_CTL_R`

`macro` | [gui/bui_settings.c:17](../../gui/bui_settings.c#L17)

```c
#define SET_CTL_R
```

---

<a id="set_dim"></a>

### `SET_DIM`

`macro` | [gui/bui_settings.c:18](../../gui/bui_settings.c#L18)

```c
#define SET_DIM
```

---

<a id="set_caret_w"></a>

### `SET_CARET_W`

`macro` | [gui/bui_settings.c:19](../../gui/bui_settings.c#L19)

```c
#define SET_CARET_W
```

---

<a id="set_field_pad"></a>

### `SET_FIELD_PAD`

`macro` | [gui/bui_settings.c:20](../../gui/bui_settings.c#L20)

```c
#define SET_FIELD_PAD
```

---

<a id="set_note_max"></a>

### `SET_NOTE_MAX`

`macro` | [gui/bui_settings.c:21](../../gui/bui_settings.c#L21)

```c
#define SET_NOTE_MAX
```

---

<a id="set_pi"></a>

### `SET_PI`

`macro` | [gui/bui_settings.c:22](../../gui/bui_settings.c#L22)

```c
#define SET_PI
```

---
