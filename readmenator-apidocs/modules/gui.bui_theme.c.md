# `gui/bui_theme.c`

> Source: [gui/bui_theme.c:1](../../gui/bui_theme.c#L1) | language `c` | coverage 85.7% | [API index](../index.md)

## Contents

- **Functions:** [`ui_theme_default`](#ui_theme_default), [`ui_theme_dark`](#ui_theme_dark), [`ui_theme_sepia`](#ui_theme_sepia), [`ui_theme_for`](#ui_theme_for), [`rgb_from_packed`](#rgb_from_packed), [`set_rgb`](#set_rgb)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_theme_c__ui_theme_dark(["ui_theme_dark"])
    n_gui_bui_theme_c__ui_theme_default(["ui_theme_default"])
    n_gui_bui_theme_c__ui_theme_sepia(["ui_theme_sepia"])
    n_gui_bui_theme_c__ui_theme_for(["ui_theme_for"])
    n_include_css_h__css_ua_heading_em["css.css_ua_heading_em"]
    n_gui_bui_theme_c__rgb_from_packed(["rgb_from_packed"])
    n_src_css_color_c__cc_unpack["css_color.cc_unpack"]
    n_gui_bui_theme_c__ui_theme_dark --> n_gui_bui_theme_c__ui_theme_default
    n_gui_bui_theme_c__ui_theme_sepia --> n_gui_bui_theme_c__ui_theme_default
    n_gui_bui_theme_c__ui_theme_for --> n_gui_bui_theme_c__ui_theme_dark
    n_gui_bui_theme_c__ui_theme_for --> n_gui_bui_theme_c__ui_theme_default
    n_gui_bui_theme_c__ui_theme_for --> n_gui_bui_theme_c__ui_theme_sepia
    n_gui_bui_theme_c__ui_theme_default -.-> n_include_css_h__css_ua_heading_em
    n_gui_bui_theme_c__rgb_from_packed -.-> n_src_css_color_c__cc_unpack
```

## Functions

<a id="ui_theme_default"></a>

### `ui_theme_default`

`function` | [gui/bui_theme.c:15](../../gui/bui_theme.c#L15)

```c
ui_theme ui_theme_default(void)
```

The single source of truth for the look of the browser.

**Returns:** `ui_theme`

*Calls:* [`css_ua_heading_em`](include.css.h.md#css_ua_heading_em)

*Called by:* [`ui_theme_dark`](#ui_theme_dark), [`ui_theme_for`](#ui_theme_for), [`ui_theme_sepia`](#ui_theme_sepia)

---

<a id="ui_theme_dark"></a>

### `ui_theme_dark`

`function` | [gui/bui_theme.c:92](../../gui/bui_theme.c#L92)

```c
ui_theme ui_theme_dark(void)
```

Dark reading palette.

Shares all the metrics (font sizes, spacing) with the default theme; only the colours change, so the box model stays in one place.

**Returns:** `ui_theme`

*Calls:* [`ui_theme_default`](#ui_theme_default)

*Called by:* [`ui_theme_for`](#ui_theme_for)

---

<a id="ui_theme_sepia"></a>

### `ui_theme_sepia`

`function` | [gui/bui_theme.c:138](../../gui/bui_theme.c#L138)

```c
ui_theme ui_theme_sepia(void)
```

Sepia reading palette: warm paper background and dark-brown ink, easier on the eyes for long-form text.

Shares all the metrics with the default theme; only the colours change.

**Returns:** `ui_theme`

*Calls:* [`ui_theme_default`](#ui_theme_default)

*Called by:* [`ui_theme_for`](#ui_theme_for)

---

<a id="ui_theme_for"></a>

### `ui_theme_for`

`function` | [gui/bui_theme.c:190](../../gui/bui_theme.c#L190)

```c
ui_theme ui_theme_for(int mode)
```

The single place that maps the theme mode to a palette.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mode` | `int` |  |  |

**Returns:** `ui_theme`

*Calls:* [`ui_theme_dark`](#ui_theme_dark), [`ui_theme_default`](#ui_theme_default), [`ui_theme_sepia`](#ui_theme_sepia)

*Called by:* [`apply_theme`](gui.browser_ui.c.md#apply_theme), [`caller`](gui.bui_export.c.md#caller), [`origin`](gui.bui_export.c.md#origin), [`ui_dump_layout`](gui.bui_export.c.md#ui_dump_layout), [`ui_render_png`](gui.bui_export.c.md#ui_render_png), [`frame_node_at`](gui.bui_hit.c.md#frame_node_at), [`pane_new`](gui.bui_pane.c.md#pane_new)

---

<a id="rgb_from_packed"></a>

### `rgb_from_packed`

`function` | [gui/bui_theme.c:199](../../gui/bui_theme.c#L199)

```c
ui_rgb rgb_from_packed(int packed)
```

Converts a packed 0xRRGGBB author color into a theme RGB triple.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `packed` | `int` |  |  |

**Returns:** `ui_rgb`

*Calls:* [`cc_unpack`](src.css_color.c.md#cc_unpack)

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row), [`paint_doc_layout`](gui.bui_export.c.md#paint_doc_layout), [`block_text_style`](gui.bui_flow.c.md#block_text_style), [`set_packed_rgba`](gui.bui_load.c.md#set_packed_rgba), [`paint_box_decoration`](gui.bui_paint.c.md#paint_box_decoration), [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex), [`bui_pop_group_composite`](gui.bui_stack.c.md#bui_pop_group_composite)

---

<a id="set_rgb"></a>

### `set_rgb`

`function` | [gui/bui_theme.c:204](../../gui/bui_theme.c#L204)

```c
void set_rgb(cairo_t *cr, ui_rgb c)
```

0xRRGGBB author colour -> theme RGB

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `c` | `ui_rgb` |  |  |

> **Inherited:** Documentation from [`set_rgb`](#set_rgb) (gui/browser_ui_internal.h:121).

---
