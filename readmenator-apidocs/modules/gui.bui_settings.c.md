# `gui/bui_settings.c`

> Source: [gui/bui_settings.c:1](../../gui/bui_settings.c#L1) | language `c` | coverage 27.6% | [API index](../index.md)

## Contents

- **Structs:** [`ext_entry`](#ext_entry), [`settings_panel`](#settings_panel), [`host_pick`](#host_pick)
- **Type Aliases:** [`dir`](#dir)
- **Functions:** [`settings_page`](#settings_page), [`settings_offer_extension`](#settings_offer_extension), [`settings_shown`](#settings_shown), [`settings_free`](#settings_free), [`settings_open`](#settings_open), [`settings_field`](#settings_field), [`settings_field_changed`](#settings_field_changed), [`settings_press`](#settings_press), [`settings_hover`](#settings_hover), [`settings_focus_search`](#settings_focus_search), [`settings_key`](#settings_key), [`draw_label`](#draw_label), [`draw_label`](#draw_label), [`draw_label`](#draw_label), [`draw_label`](#draw_label), [`settings_paint`](#settings_paint)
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
    n_gui_bui_settings_c__draw_label_933(["draw_label"])
    n_gui_bui_settings_c__draw_label_882(["draw_label"])
    n_gui_bui_settings_c__draw_label_959(["draw_label"])
    n_gui_bui_settings_c__draw_label_961(["draw_label"])
    n_gui_bui_settings_c__settings_offer_extension(["settings_offer_extension"])
    n_src_ext_install_c__xi_check["ext_install.xi_check"]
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
    n_gui_bui_settings_c__draw_label_933 --> n_gui_bui_settings_c__draw_label_882
    n_gui_bui_settings_c__draw_label_959 --> n_gui_bui_settings_c__draw_label_882
    n_gui_bui_settings_c__draw_label_961 --> n_gui_bui_settings_c__draw_label_882
    n_gui_bui_settings_c__settings_offer_extension -.-> n_src_ext_install_c__xi_check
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
typedef struct ext_entry { char dir[PATH_MAX]; char file[256]; char name[256]; char shown[256]; } ext_entry;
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

`struct` `const` | [gui/bui_settings.c:97](../../gui/bui_settings.c#L97)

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

<a id="settings_offer_extension"></a>

### `settings_offer_extension`

`function` | [gui/bui_settings.c:481](../../gui/bui_settings.c#L481)

```c
int settings_offer_extension(browser_window *w, const char *url, char *bytes, size_t len, char *why, size_t why_cap)
```

Takes bytes (malloc'd) as the package offered for install when it validates (spec/ext_install.md) and returns 1; otherwise returns 0, leaves bytes to the caller and writes why into why.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `bytes` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `why` | `char *` |  |  |
| `why_cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`settings_offer_extension`](#settings_offer_extension) (gui/bui_shared.h:52).

*Calls:* [`xi_check`](src.ext_install.c.md#xi_check)

---

<a id="settings_shown"></a>

### `settings_shown`

`function` | [gui/bui_settings.c:572](../../gui/bui_settings.c#L572)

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

`function` | [gui/bui_settings.c:574](../../gui/bui_settings.c#L574)

```c
void settings_free(browser_window *w)
```

query names the category; 0 ok

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`settings_free`](#settings_free) (gui/bui_shared.h:48).

---

<a id="settings_open"></a>

### `settings_open`

`function` | [gui/bui_settings.c:583](../../gui/bui_settings.c#L583)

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

> **Inherited:** Documentation from [`settings_open`](#settings_open) (gui/bui_shared.h:47).

*Calls:* [`stp_cat_from_query`](src.settings_page.c.md#stp_cat_from_query)

---

<a id="settings_field"></a>

### `settings_field`

`function` | [gui/bui_settings.c:600](../../gui/bui_settings.c#L600)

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

`function` | [gui/bui_settings.c:605](../../gui/bui_settings.c#L605)

```c
void settings_field_changed(browser_window *w)
```

the field that has the keyboard, or NULL

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`settings_field_changed`](#settings_field_changed) (gui/bui_shared.h:60).

*Called by:* [`settings_key`](#settings_key)

---

<a id="settings_press"></a>

### `settings_press`

`function` | [gui/bui_settings.c:618](../../gui/bui_settings.c#L618)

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

`function` | [gui/bui_settings.c:647](../../gui/bui_settings.c#L647)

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

`function` | [gui/bui_settings.c:672](../../gui/bui_settings.c#L672)

```c
void settings_focus_search(browser_window *w)
```

1 = used

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`settings_focus_search`](#settings_focus_search) (gui/bui_shared.h:58).

*Calls:* [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="settings_key"></a>

### `settings_key`

`function` | [gui/bui_settings.c:679](../../gui/bui_settings.c#L679)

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

> **Inherited:** Documentation from [`settings_key`](#settings_key) (gui/bui_shared.h:57).

*Calls:* [`settings_field`](#settings_field), [`settings_field_changed`](#settings_field_changed), [`tf_insert`](src.textfield.c.md#tf_insert)

---

<a id="draw_label"></a>

### `draw_label`

`function` | [gui/bui_settings.c:882](../../gui/bui_settings.c#L882)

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

`function` | [gui/bui_settings.c:933](../../gui/bui_settings.c#L933)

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

`function` | [gui/bui_settings.c:959](../../gui/bui_settings.c#L959)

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

`function` | [gui/bui_settings.c:961](../../gui/bui_settings.c#L961)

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

`function` | [gui/bui_settings.c:973](../../gui/bui_settings.c#L973)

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

> **Inherited:** Documentation from [`settings_paint`](#settings_paint) (gui/bui_shared.h:54).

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
