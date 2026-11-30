# `gui/bui_menu.c`

> Source: [gui/bui_menu.c:1](../../gui/bui_menu.c#L1) | language `c` | coverage 30.0% | [API index](../index.md)

## Contents

- **Functions:** [`bui_paint_menu`](#bui_paint_menu)
- **Macros:** [`BUI_MENU_RADIUS`](#bui_menu_radius), [`BUI_MENU_ROW_RADIUS`](#bui_menu_row_radius), [`BUI_MENU_CHECK_W`](#bui_menu_check_w), [`BUI_MENU_TEXT_PAD`](#bui_menu_text_pad), [`BUI_MENU_SHADOW`](#bui_menu_shadow), [`BUI_MENU_SHADOW_A`](#bui_menu_shadow_a), [`BUI_MENU_DIM`](#bui_menu_dim), [`BUI_MENU_GLYPH`](#bui_menu_glyph)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_menu_c__bui_paint_menu(["bui_paint_menu"])
    n_gui_browser_ui_internal_h__bui_chrome_font["browser_ui_internal.bui_chrome_font"]
    n_gui_browser_ui_internal_h__bui_round_rect["browser_ui_internal.bui_round_rect"]
    n_gui_browser_ui_internal_h__set_rgb["browser_ui_internal.set_rgb"]
    n_gui_bui_menu_c__bui_paint_menu -.-> n_gui_browser_ui_internal_h__bui_chrome_font
    n_gui_bui_menu_c__bui_paint_menu -.-> n_gui_browser_ui_internal_h__bui_round_rect
    n_gui_bui_menu_c__bui_paint_menu -.-> n_gui_browser_ui_internal_h__set_rgb
```

## Functions

<a id="bui_paint_menu"></a>

### `bui_paint_menu`

`function` | [gui/bui_menu.c:79](../../gui/bui_menu.c#L79)

```c
void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `th` | `ui_theme *` |  |  |
| `v` | `bui_menu_view *` |  |  |

*Calls:* [`bui_chrome_font`](gui.browser_ui_internal.h.md#bui_chrome_font), [`bui_round_rect`](gui.browser_ui_internal.h.md#bui_round_rect), [`set_rgb`](gui.browser_ui_internal.h.md#set_rgb)

---

## Macros

<a id="bui_menu_radius"></a>

### `BUI_MENU_RADIUS`

`macro` | [gui/bui_menu.c:12](../../gui/bui_menu.c#L12)

```c
#define BUI_MENU_RADIUS
```

---

<a id="bui_menu_row_radius"></a>

### `BUI_MENU_ROW_RADIUS`

`macro` | [gui/bui_menu.c:13](../../gui/bui_menu.c#L13)

```c
#define BUI_MENU_ROW_RADIUS
```

---

<a id="bui_menu_check_w"></a>

### `BUI_MENU_CHECK_W`

`macro` | [gui/bui_menu.c:14](../../gui/bui_menu.c#L14)

```c
#define BUI_MENU_CHECK_W
```

---

<a id="bui_menu_text_pad"></a>

### `BUI_MENU_TEXT_PAD`

`macro` | [gui/bui_menu.c:15](../../gui/bui_menu.c#L15)

```c
#define BUI_MENU_TEXT_PAD
```

the check-mark column at the left of a row

---

<a id="bui_menu_shadow"></a>

### `BUI_MENU_SHADOW`

`macro` | [gui/bui_menu.c:16](../../gui/bui_menu.c#L16)

```c
#define BUI_MENU_SHADOW
```

---

<a id="bui_menu_shadow_a"></a>

### `BUI_MENU_SHADOW_A`

`macro` | [gui/bui_menu.c:17](../../gui/bui_menu.c#L17)

```c
#define BUI_MENU_SHADOW_A
```

layers of the soft drop shadow

---

<a id="bui_menu_dim"></a>

### `BUI_MENU_DIM`

`macro` | [gui/bui_menu.c:18](../../gui/bui_menu.c#L18)

```c
#define BUI_MENU_DIM
```

---

<a id="bui_menu_glyph"></a>

### `BUI_MENU_GLYPH`

`macro` | [gui/bui_menu.c:19](../../gui/bui_menu.c#L19)

```c
#define BUI_MENU_GLYPH
```

alpha of a shortcut hint

---
