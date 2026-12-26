# `gui/bui_action.c`

> Source: [gui/bui_action.c:1](../../gui/bui_action.c#L1) | language `c` | coverage 45.5% | [API index](../index.md)

## Contents

- **Structs:** [`icon`](#icon)
- **Functions:** [`ext_icon_land`](#ext_icon_land), [`ext_icons_free`](#ext_icons_free), [`ext_action_fill`](#ext_action_fill), [`ext_action_tip`](#ext_action_tip)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`ICON_ENTRIES`](#icon_entries), [`ICON_BYTES`](#icon_bytes), [`ICON_FILE_MAX`](#icon_file_max), [`ICON_KEY_MAX`](#icon_key_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_action_c__ext_icon_land(["ext_icon_land"])
    n_tools_idl_lengths_py__keep["idl_lengths.keep"]
    n_gui_bui_action_c__ext_action_fill(["ext_action_fill"])
    n_gui_bui_shared_h__action_ext["bui_shared.action_ext"]
    n_gui_bui_shared_h__ext_action_name["bui_shared.ext_action_name"]
    n_gui_bui_action_c__ext_action_tip(["ext_action_tip"])
    n_gui_bui_window_h__UI_HOT_PART["bui_window.UI_HOT_PART"]
    n_gui_bui_window_h__UI_HOT_TAB["bui_window.UI_HOT_TAB"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_gui_bui_action_c__ext_icon_land -.-> n_tools_idl_lengths_py__keep
    n_gui_bui_action_c__ext_action_fill -.-> n_gui_bui_shared_h__action_ext
    n_gui_bui_action_c__ext_action_fill -.-> n_gui_bui_shared_h__ext_action_name
    n_gui_bui_action_c__ext_action_tip -.-> n_gui_bui_shared_h__action_ext
    n_gui_bui_action_c__ext_action_tip -.-> n_gui_bui_window_h__UI_HOT_PART
    n_gui_bui_action_c__ext_action_tip -.-> n_gui_bui_window_h__UI_HOT_TAB
    n_gui_bui_action_c__ext_action_tip -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="icon"></a>

### `icon`

`struct` | [gui/bui_action.c:18](../../gui/bui_action.c#L18)

```c
typedef struct icon { cairo_surface_t *s; } icon;
```

One icon of the cache: NULL surface = asked for, or it does not decode.

---

## Functions

<a id="ext_icon_land"></a>

### `ext_icon_land`

`function` | [gui/bui_action.c:109](../../gui/bui_action.c#L109)

```c
int ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf)
```

A decoded icon (images_land): 1 when it was one of them.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `r` | `il_result *` |  |  |
| `surf` | `cairo_surface_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ext_icon_land`](#ext_icon_land) (gui/bui_shared.h:1028).

*Calls:* [`keep`](tools.idl_lengths.py.md#keep)

---

<a id="ext_icons_free"></a>

### `ext_icons_free`

`function` | [gui/bui_action.c:115](../../gui/bui_action.c#L115)

```c
void ext_icons_free(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="ext_action_fill"></a>

### `ext_action_fill`

`function` | [gui/bui_action.c:122](../../gui/bui_action.c#L122)

```c
void ext_action_fill(browser_window *w, int k, bui_chrome_view *v)
```

The button of toolbar slot k for the tab in front, into v (gui/bui_action.c, spec/ext_action.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `k` | `int` |  |  |
| `v` | `bui_chrome_view *` |  |  |

> **Inherited:** Documentation from [`ext_action_fill`](#ext_action_fill) (gui/bui_shared.h:1024).

*Calls:* [`action_ext`](gui.bui_shared.h.md#action_ext), [`ext_action_name`](gui.bui_shared.h.md#ext_action_name)

---

<a id="ext_action_tip"></a>

### `ext_action_tip`

`function` | [gui/bui_action.c:135](../../gui/bui_action.c#L135)

```c
int ext_action_tip(browser_window *w, lp_preview *p)
```

The title of the button under the pointer; 0 when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `p` | `lp_preview *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ext_action_tip`](#ext_action_tip) (gui/bui_shared.h:1026).

*Calls:* [`action_ext`](gui.bui_shared.h.md#action_ext), [`UI_HOT_PART`](gui.bui_window.h.md#ui_hot_part), [`UI_HOT_TAB`](gui.bui_window.h.md#ui_hot_tab), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_action.c:5](../../gui/bui_action.c#L5)

```c
#define _GNU_SOURCE
```

bui_action -- what the extensions' toolbar buttons show (spec/ext_action.md 4).

State and rules are ext_action's; this decodes the icons, in a confined worker, and hands everything to the painter.

---

<a id="icon_entries"></a>

### `ICON_ENTRIES`

`macro` | [gui/bui_action.c:12](../../gui/bui_action.c#L12)

```c
#define ICON_ENTRIES
```

---

<a id="icon_bytes"></a>

### `ICON_BYTES`

`macro` | [gui/bui_action.c:13](../../gui/bui_action.c#L13)

```c
#define ICON_BYTES
```

---

<a id="icon_file_max"></a>

### `ICON_FILE_MAX`

`macro` | [gui/bui_action.c:14](../../gui/bui_action.c#L14)

```c
#define ICON_FILE_MAX
```

---

<a id="icon_key_max"></a>

### `ICON_KEY_MAX`

`macro` | [gui/bui_action.c:15](../../gui/bui_action.c#L15)

```c
#define ICON_KEY_MAX
```

---
