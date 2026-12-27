# `gui/bui_settings.c`

> Source: [gui/bui_settings.c:1](../../gui/bui_settings.c#L1) | language `c` | coverage 17.6% | [API index](../index.md)

## Contents

- **Structs:** [`settings_panel`](#settings_panel), [`host_pick`](#host_pick)
- **Functions:** [`settings_page`](#settings_page), [`settings_exts_changed`](#settings_exts_changed), [`logs_note`](#logs_note), [`settings_free`](#settings_free), [`settings_open`](#settings_open), [`settings_field`](#settings_field), [`settings_field_changed`](#settings_field_changed), [`settings_press`](#settings_press), [`settings_hover`](#settings_hover), [`settings_focus_search`](#settings_focus_search), [`settings_key`](#settings_key), [`settings_paint`](#settings_paint)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`SET_NOTE_MAX`](#set_note_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class settings_panel
    <<struct>> settings_panel
    class host_pick
    <<struct>> host_pick
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_settings_c__settings_key(["settings_key"])
    n_gui_bui_settings_c__settings_field(["settings_field"])
    n_gui_bui_settings_c__settings_field_changed(["settings_field_changed"])
    n_gui_bui_settings_c__logs_note(["logs_note"])
    n_include_cert_log_h__clg_days_left["cert_log.clg_days_left"]
    n_include_cert_log_h__clg_known["cert_log.clg_known"]
    n_gui_bui_settings_c__settings_open(["settings_open"])
    n_gui_bui_shared_h__panel_focus["bui_shared.panel_focus"]
    n_src_settings_page_c__stp_cat_from_query["settings_page.stp_cat_from_query"]
    n_gui_bui_settings_c__settings_press(["settings_press"])
    n_gui_bui_shared_h__content_geometry["bui_shared.content_geometry"]
    n_gui_bui_shared_h__panel_caret["bui_shared.panel_caret"]
    n_gui_bui_settings_c__settings_hover(["settings_hover"])
    n_gui_bui_shared_h__panel_point["bui_shared.panel_point"]
    n_gui_bui_settings_c__settings_focus_search(["settings_focus_search"])
    n_gui_bui_shared_h__redraw["bui_shared.redraw"]
    n_gui_bui_shared_h__panel_edit["bui_shared.panel_edit"]
    n_gui_bui_shared_h__panel_reveal["bui_shared.panel_reveal"]
    n_gui_bui_settings_c__settings_paint(["settings_paint"])
    n_gui_bui_shared_h__panel_page["bui_shared.panel_page"]
    n_gui_bui_settings_c__settings_key --> n_gui_bui_settings_c__settings_field
    n_gui_bui_settings_c__settings_key --> n_gui_bui_settings_c__settings_field_changed
    n_gui_bui_settings_c__logs_note -.-> n_include_cert_log_h__clg_days_left
    n_gui_bui_settings_c__logs_note -.-> n_include_cert_log_h__clg_known
    n_gui_bui_settings_c__settings_open -.-> n_gui_bui_shared_h__panel_focus
    n_gui_bui_settings_c__settings_open -.-> n_src_settings_page_c__stp_cat_from_query
    n_gui_bui_settings_c__settings_press -.-> n_gui_bui_shared_h__content_geometry
    n_gui_bui_settings_c__settings_press -.-> n_gui_bui_shared_h__panel_caret
    n_gui_bui_settings_c__settings_press -.-> n_gui_bui_shared_h__panel_focus
    n_gui_bui_settings_c__settings_hover -.-> n_gui_bui_shared_h__content_geometry
    n_gui_bui_settings_c__settings_hover -.-> n_gui_bui_shared_h__panel_point
    n_gui_bui_settings_c__settings_focus_search -.-> n_gui_bui_shared_h__panel_focus
    n_gui_bui_settings_c__settings_focus_search -.-> n_gui_bui_shared_h__redraw
    n_gui_bui_settings_c__settings_key -.-> n_gui_bui_shared_h__panel_edit
    n_gui_bui_settings_c__settings_key -.-> n_gui_bui_shared_h__panel_focus
    n_gui_bui_settings_c__settings_key -.-> n_gui_bui_shared_h__panel_reveal
    n_gui_bui_settings_c__settings_paint -.-> n_gui_bui_shared_h__panel_page
```

## Structs

<a id="settings_panel"></a>

### `settings_panel`

`struct` | [gui/bui_settings.c:16](../../gui/bui_settings.c#L16)

```c
struct settings_panel
```

---

<a id="host_pick"></a>

### `host_pick`

`struct` `const` | [gui/bui_settings.c:61](../../gui/bui_settings.c#L61)

```c
typedef struct host_pick { const char *want; const char **v; size_t n, cap; } host_pick;
```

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

<a id="settings_exts_changed"></a>

### `settings_exts_changed`

`function` | [gui/bui_settings.c:110](../../gui/bui_settings.c#L110)

```c
void settings_exts_changed(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="logs_note"></a>

### `logs_note`

`function` `const` | [gui/bui_settings.c:129](../../gui/bui_settings.c#L129)

```c
const char *logs_note(char *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `char *`

*Calls:* [`clg_days_left`](include.cert_log.h.md#clg_days_left), [`clg_known`](include.cert_log.h.md#clg_known)

---

<a id="settings_free"></a>

### `settings_free`

`function` | [gui/bui_settings.c:508](../../gui/bui_settings.c#L508)

```c
void settings_free(browser_window *w)
```

query names the category; 0 ok

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

> **Inherited:** Documentation from [`settings_free`](#settings_free) (gui/bui_shared.h:78).

---

<a id="settings_open"></a>

### `settings_open`

`function` | [gui/bui_settings.c:516](../../gui/bui_settings.c#L516)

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

> **Inherited:** Documentation from [`settings_open`](#settings_open) (gui/bui_shared.h:77).

*Calls:* [`panel_focus`](gui.bui_shared.h.md#panel_focus), [`stp_cat_from_query`](src.settings_page.c.md#stp_cat_from_query)

---

<a id="settings_field"></a>

### `settings_field`

`function` | [gui/bui_settings.c:536](../../gui/bui_settings.c#L536)

```c
tf_field *settings_field(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `tf_field *`

*Called by:* [`settings_key`](#settings_key)

---

<a id="settings_field_changed"></a>

### `settings_field_changed`

`function` | [gui/bui_settings.c:541](../../gui/bui_settings.c#L541)

```c
void settings_field_changed(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`settings_key`](#settings_key)

---

<a id="settings_press"></a>

### `settings_press`

`function` | [gui/bui_settings.c:548](../../gui/bui_settings.c#L548)

```c
void settings_press(browser_window *w, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

*Calls:* [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`panel_caret`](gui.bui_shared.h.md#panel_caret), [`panel_focus`](gui.bui_shared.h.md#panel_focus)

---

<a id="settings_hover"></a>

### `settings_hover`

`function` | [gui/bui_settings.c:560](../../gui/bui_settings.c#L560)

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

*Calls:* [`content_geometry`](gui.bui_shared.h.md#content_geometry), [`panel_point`](gui.bui_shared.h.md#panel_point)

---

<a id="settings_focus_search"></a>

### `settings_focus_search`

`function` | [gui/bui_settings.c:567](../../gui/bui_settings.c#L567)

```c
void settings_focus_search(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`panel_focus`](gui.bui_shared.h.md#panel_focus), [`redraw`](gui.bui_shared.h.md#redraw)

---

<a id="settings_key"></a>

### `settings_key`

`function` | [gui/bui_settings.c:574](../../gui/bui_settings.c#L574)

```c
int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |
| `ctrl` | `int` |  |  |

**Returns:** `int`

*Calls:* [`settings_field`](#settings_field), [`settings_field_changed`](#settings_field_changed), [`panel_edit`](gui.bui_shared.h.md#panel_edit), [`panel_focus`](gui.bui_shared.h.md#panel_focus), [`panel_reveal`](gui.bui_shared.h.md#panel_reveal)

---

<a id="settings_paint"></a>

### `settings_paint`

`function` | [gui/bui_settings.c:606](../../gui/bui_settings.c#L606)

```c
void settings_paint(cairo_t *cr, browser_window *w, double top, double h)
```

something was installed, removed or switched

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `top` | `double` |  |  |
| `h` | `double` |  |  |

> **Inherited:** Documentation from [`settings_paint`](#settings_paint) (gui/bui_shared.h:80).

*Calls:* [`panel_page`](gui.bui_shared.h.md#panel_page)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_settings.c:8](../../gui/bui_settings.c#L8)

```c
#define _GNU_SOURCE
```

---

<a id="set_note_max"></a>

### `SET_NOTE_MAX`

`macro` | [gui/bui_settings.c:14](../../gui/bui_settings.c#L14)

```c
#define SET_NOTE_MAX
```

---
