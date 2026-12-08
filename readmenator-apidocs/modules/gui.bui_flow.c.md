# `gui/bui_flow.c`

> Source: [gui/bui_flow.c:1](../../gui/bui_flow.c#L1) | language `c` | coverage 27.3% | [API index](../index.md)

## Contents

- **Functions:** [`block`](#block), [`line`](#line), [`replaced_is_inline_level`](#replaced_is_inline_level), [`inlines`](#inlines), [`place_inline_replaced`](#place_inline_replaced), [`emit_replaced_row`](#emit_replaced_row), [`box`](#box), [`block_text_style`](#block_text_style), [`flow_text_block`](#flow_text_block)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_flow_c__flow_text_block(["flow_text_block"])
    n_gui_bui_flow_c__block_text_style(["block_text_style"])
    n_gui_bui_flow_c__inlines(["inlines"])
    n_gui_bui_shared_h__block_leaves_flow["bui_shared.block_leaves_flow"]
    n_gui_bui_shared_h__replaced_opens_inline_line["bui_shared.replaced_opens_inline_line"]
    n_gui_bui_flow_c__place_inline_replaced(["place_inline_replaced"])
    n_gui_bui_load_c__replaced_edges["bui_load.replaced_edges"]
    n_gui_bui_shared_h__content_font["bui_shared.content_font"]
    n_gui_bui_shared_h__flush_line["bui_shared.flush_line"]
    n_gui_bui_shared_h__measure_slice["bui_shared.measure_slice"]
    n_gui_bui_shared_h__open_line["bui_shared.open_line"]
    n_gui_bui_shared_h__rc_add_frag["bui_shared.rc_add_frag"]
    n_gui_bui_shared_h__repl_edges_x["bui_shared.repl_edges_x"]
    n_gui_bui_shared_h__repl_edges_y["bui_shared.repl_edges_y"]
    n_src_pv_container_c__pv_content_hidden["pv_container.pv_content_hidden"]
    n_gui_bui_flow_c__emit_replaced_row(["emit_replaced_row"])
    n_gui_bui_shared_h__image_display_size["bui_shared.image_display_size"]
    n_gui_bui_shared_h__placeholder_display_size["bui_shared.placeholder_display_size"]
    n_gui_bui_shared_h__rc_add_row["bui_shared.rc_add_row"]
    n_gui_bui_shared_h__svg_intrinsic_size["bui_shared.svg_intrinsic_size"]
    n_gui_bui_shared_h__block_style["bui_shared.block_style"]
    n_gui_bui_theme_c__rgb_from_packed["bui_theme.rgb_from_packed"]
    n_gui_bui_shared_h__content_font_ex["bui_shared.content_font_ex"]
    n_gui_bui_flow_c__flow_text_block --> n_gui_bui_flow_c__block_text_style
    n_gui_bui_flow_c__inlines -.-> n_gui_bui_shared_h__block_leaves_flow
    n_gui_bui_flow_c__inlines -.-> n_gui_bui_shared_h__replaced_opens_inline_line
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_load_c__replaced_edges
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__content_font
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__flush_line
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__measure_slice
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__open_line
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__rc_add_frag
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__repl_edges_x
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__repl_edges_y
    n_gui_bui_flow_c__place_inline_replaced -.-> n_src_pv_container_c__pv_content_hidden
    n_gui_bui_flow_c__emit_replaced_row -.-> n_gui_bui_load_c__replaced_edges
    n_gui_bui_flow_c__emit_replaced_row -.-> n_gui_bui_shared_h__content_font
    n_gui_bui_flow_c__emit_replaced_row -.-> n_gui_bui_shared_h__image_display_size
    n_gui_bui_flow_c__emit_replaced_row -.-> n_gui_bui_shared_h__placeholder_display_size
    n_gui_bui_flow_c__emit_replaced_row -.-> n_gui_bui_shared_h__rc_add_row
    n_gui_bui_flow_c__emit_replaced_row -.-> n_gui_bui_shared_h__repl_edges_x
    n_gui_bui_flow_c__emit_replaced_row -.-> n_gui_bui_shared_h__repl_edges_y
    n_gui_bui_flow_c__emit_replaced_row -.-> n_gui_bui_shared_h__svg_intrinsic_size
    n_gui_bui_flow_c__emit_replaced_row -.-> n_src_pv_container_c__pv_content_hidden
    n_gui_bui_flow_c__block_text_style -.-> n_gui_bui_shared_h__block_style
    n_gui_bui_flow_c__block_text_style -.-> n_gui_bui_theme_c__rgb_from_packed
    n_gui_bui_flow_c__flow_text_block -.-> n_gui_bui_shared_h__content_font_ex
```

## Functions

<a id="block"></a>

### `block`

`function` | [gui/bui_flow.c:3](../../gui/bui_flow.c#L3)

```c
* style of a block (CSS 2.1 9.4.2, 10.8). */ #define _GNU_SOURCE #include "bui_shared.h" /* Places the words of text into the current inline line, wrapping at content_w. * href tags every fragment pro
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` |  |  |  |
| `10.8` |  |  |  |

**Returns:** `* style of a`

---

<a id="line"></a>

### `line`

`function` | [gui/bui_flow.c:112](../../gui/bui_flow.c#L112)

```c
* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the same buffer the loop scans, so a tab-expanded * <pre> agrees with itself. */ int star
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `runs` | `spec/page_view.md "Colapso de espacio en el borde * entre "` |  |  |

**Returns:** `* its neighbours on the`

---

<a id="replaced_is_inline_level"></a>

### `replaced_is_inline_level`

`function` | [gui/bui_flow.c:416](../../gui/bui_flow.c#L416)

```c
int replaced_is_inline_level(const rc_state *s, const rd_block *b)
```

True when a replaced block is INLINE-LEVEL content of the line already being built, rather than a block of its own.

The signal is structural, not a size threshold: `block_break` is exactly the
marker page_view sets when a block-level box starts. A replaced element that
arrives WITHOUT it appeared between two text runs of the same block -- which
is the definition of an atomic inline in an inline formatting context (CSS
2.1 9.2.2). `<p>text <img> text</p>` flows; `<div><img></div>` still gets its
own row, because there the image opens the block.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `b` | `rd_block *` |  |  |

**Returns:** `int`

---

<a id="inlines"></a>

### `inlines`

`function` | [gui/bui_flow.c:427](../../gui/bui_flow.c#L427)

```c
* atomic inlines (`<img><img><img>`, collapsing blanks skipped) share one line * and wrap like words (CSS 2.1 9.2.2) instead of stacking one row each. Returns * that next run's index, or 0 when the element is not followed by inline flow. */ size_t replaced_opens_inline_line(const rd_doc *doc, size_t i, size_t end)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `` `<img><img>< >` `` |  |  |
| `skipped` | `collapsing blanks` |  |  |

**Returns:** `* atomic`

*Calls:* [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`replaced_opens_inline_line`](gui.bui_shared.h.md#replaced_opens_inline_line)

---

<a id="place_inline_replaced"></a>

### `place_inline_replaced`

`function` | [gui/bui_flow.c:464](../../gui/bui_flow.c#L464)

```c
int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const browser_window *w, const rd_block *b, double content_w)
```

Places an inline-level replaced element inside the open line as an atomic inline: it advances the pen like a word, and raises the line's ascent so the line box grows to hold it (CSS 2.1 10.8 -- the line box is as tall as its tallest inline box).

An element that does not fit wraps to the next line, the same way a word does; it never silently overflows.

Returns 1 when it took the block.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `int`

*Calls:* [`replaced_edges`](gui.bui_load.c.md#replaced_edges), [`content_font`](gui.bui_shared.h.md#content_font), [`flush_line`](gui.bui_shared.h.md#flush_line), [`measure_slice`](gui.bui_shared.h.md#measure_slice), [`open_line`](gui.bui_shared.h.md#open_line), [`rc_add_frag`](gui.bui_shared.h.md#rc_add_frag), [`repl_edges_x`](gui.bui_shared.h.md#repl_edges_x), [`repl_edges_y`](gui.bui_shared.h.md#repl_edges_y), [`pv_content_hidden`](src.pv_container.c.md#pv_content_hidden)

---

<a id="emit_replaced_row"></a>

### `emit_replaced_row`

`function` | [gui/bui_flow.c:594](../../gui/bui_flow.c#L594)

```c
int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const rd_block *b, double content_w, const rd_doc *doc)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `content_w` | `double` |  |  |
| `doc` | `rd_doc *` |  |  |

**Returns:** `int`

*Calls:* [`replaced_edges`](gui.bui_load.c.md#replaced_edges), [`content_font`](gui.bui_shared.h.md#content_font), [`image_display_size`](gui.bui_shared.h.md#image_display_size), [`placeholder_display_size`](gui.bui_shared.h.md#placeholder_display_size), [`rc_add_row`](gui.bui_shared.h.md#rc_add_row), [`repl_edges_x`](gui.bui_shared.h.md#repl_edges_x), [`repl_edges_y`](gui.bui_shared.h.md#repl_edges_y), [`svg_intrinsic_size`](gui.bui_shared.h.md#svg_intrinsic_size), [`pv_content_hidden`](src.pv_container.c.md#pv_content_hidden)

---

<a id="box"></a>

### `box`

`function` | [gui/bui_flow.c:640](../../gui/bui_flow.c#L640)

```c
* declared intrinsic size reserves that box (broken-image parity);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `parity` | `broken-image` |  |  |

**Returns:** `* declared intrinsic size reserves that`

---

<a id="block_text_style"></a>

### `block_text_style`

`function` | [gui/bui_flow.c:707](../../gui/bui_flow.c#L707)

```c
void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b, double *size, int *bold, int *italic, int *underline, ui_rgb *color)
```

The text style a block's text is drawn in: the UA style of its kind, the author colour (unless the theme is forced) and the author font-size.

An ABSOLUTE size (px/pt/rem/viewport/keyword) REPLACES the block's base size -- the user-agent heading scale is discarded, exactly as a real cascade discards it when the author sets the property; multiplying it instead rendered every author-styled <h1> at double size. A RELATIVE size (em/%) still scales the base, which is what an inline inside a heading needs. render_doc already gated both behind caps.css (0 when off). spec/css.md "font-size: absolute vs relative".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `size` | `double *` |  |  |
| `bold` | `int *` |  |  |
| `italic` | `int *` |  |  |
| `underline` | `int *` |  |  |
| `color` | `ui_rgb *` |  |  |

*Calls:* [`block_style`](gui.bui_shared.h.md#block_style), [`rgb_from_packed`](gui.bui_theme.c.md#rgb_from_packed)

*Called by:* [`flow_text_block`](#flow_text_block)

---

<a id="flow_text_block"></a>

### `flow_text_block`

`function` | [gui/bui_flow.c:718](../../gui/bui_flow.c#L718)

```c
void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const rd_block *b, double content_w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `content_w` | `double` |  |  |

*Calls:* [`block_text_style`](#block_text_style), [`content_font_ex`](gui.bui_shared.h.md#content_font_ex), [`flow_emit_frag`](gui.bui_shared.h.md#flow_emit_frag), [`flush_line`](gui.bui_shared.h.md#flush_line), [`open_line`](gui.bui_shared.h.md#open_line)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_flow.c:6](../../gui/bui_flow.c#L6)

```c
#define _GNU_SOURCE
```

---
