# `gui/bui_flow.c`

> Source: [gui/bui_flow.c:1](../../gui/bui_flow.c#L1) | language `c` | coverage 43.8% | [API index](../index.md)

## Contents

- **Functions:** [`produced`](#produced), [`line`](#line), [`nothing`](#nothing), [`svg_pct_height`](#svg_pct_height), [`replaced_is_inline_level`](#replaced_is_inline_level), [`line_mate_box`](#line_mate_box), [`inlines`](#inlines), [`place_inline_replaced`](#place_inline_replaced), [`time`](#time), [`box`](#box), [`emit_replaced_row`](#emit_replaced_row), [`block_text_style`](#block_text_style), [`flow_text_block`](#flow_text_block)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`FLOW_WHOLE_MAX`](#flow_whole_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_flow_c__flow_text_block(["flow_text_block"])
    n_gui_bui_flow_c__block_text_style(["block_text_style"])
    n_gui_bui_flow_c__svg_pct_height(["svg_pct_height"])
    n_gui_bui_shared_h__box_edge_px["bui_shared.box_edge_px"]
    n_include_page_view_h__PV_SVG_H_PCT_OF["page_view.PV_SVG_H_PCT_OF"]
    n_gui_bui_flow_c__inlines(["inlines"])
    n_gui_bui_shared_h__block_leaves_flow["bui_shared.block_leaves_flow"]
    n_gui_bui_shared_h__replaced_opens_inline_line["bui_shared.replaced_opens_inline_line"]
    n_gui_bui_flow_c__place_inline_replaced(["place_inline_replaced"])
    n_gui_bui_replaced_c__repl_is_oof_root["bui_replaced.repl_is_oof_root"]
    n_gui_bui_replaced_c__replaced_edges["bui_replaced.replaced_edges"]
    n_gui_bui_shared_h__content_font["bui_shared.content_font"]
    n_gui_bui_shared_h__control_font["bui_shared.control_font"]
    n_gui_bui_shared_h__control_pad["bui_shared.control_pad"]
    n_gui_bui_shared_h__flush_line["bui_shared.flush_line"]
    n_gui_bui_shared_h__measure_slice["bui_shared.measure_slice"]
    n_gui_bui_shared_h__open_line["bui_shared.open_line"]
    n_gui_bui_shared_h__rc_add_frag["bui_shared.rc_add_frag"]
    n_gui_bui_shared_h__rc_box_context["bui_shared.rc_box_context"]
    n_gui_bui_shared_h__repl_ascent["bui_shared.repl_ascent"]
    n_gui_bui_shared_h__repl_avail["bui_shared.repl_avail"]
    n_gui_bui_shared_h__repl_edges_x["bui_shared.repl_edges_x"]
    n_gui_bui_shared_h__repl_edges_y["bui_shared.repl_edges_y"]
    n_src_pv_container_c__pv_content_hidden["pv_container.pv_content_hidden"]
    n_gui_bui_flow_c__emit_replaced_row(["emit_replaced_row"])
    n_gui_bui_shared_h__block_style["bui_shared.block_style"]
    n_gui_bui_theme_c__rgb_from_packed["bui_theme.rgb_from_packed"]
    n_gui_bui_shared_h__content_font_ex["bui_shared.content_font_ex"]
    n_gui_bui_flow_c__flow_text_block --> n_gui_bui_flow_c__block_text_style
    n_gui_bui_flow_c__svg_pct_height -.-> n_gui_bui_shared_h__box_edge_px
    n_gui_bui_flow_c__svg_pct_height -.-> n_include_page_view_h__PV_SVG_H_PCT_OF
    n_gui_bui_flow_c__inlines -.-> n_gui_bui_shared_h__block_leaves_flow
    n_gui_bui_flow_c__inlines -.-> n_gui_bui_shared_h__replaced_opens_inline_line
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_replaced_c__repl_is_oof_root
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_replaced_c__replaced_edges
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__content_font
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__control_font
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__control_pad
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__flush_line
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__measure_slice
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__open_line
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__rc_add_frag
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__rc_box_context
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__repl_ascent
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__repl_avail
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__repl_edges_x
    n_gui_bui_flow_c__place_inline_replaced -.-> n_gui_bui_shared_h__repl_edges_y
    n_gui_bui_flow_c__place_inline_replaced -.-> n_src_pv_container_c__pv_content_hidden
    n_gui_bui_flow_c__emit_replaced_row -.-> n_gui_bui_shared_h__rc_box_context
    n_gui_bui_flow_c__block_text_style -.-> n_gui_bui_shared_h__block_style
    n_gui_bui_flow_c__block_text_style -.-> n_gui_bui_theme_c__rgb_from_packed
    n_gui_bui_flow_c__flow_text_block -.-> n_gui_bui_shared_h__content_font_ex
```

## Functions

<a id="produced"></a>

### `produced`

`function` | [gui/bui_flow.c:19](../../gui/bui_flow.c#L19)

```c
* href tags every fragment produced (NULL for non-link runs) so a later hit-test * can recover the click target without re-walking the document. node_id tags the * originating element for JS click dis
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `runs` | `NULL for non-link` |  |  |

**Returns:** `* href tags every fragment`

---

<a id="line"></a>

### `line`

`function` | [gui/bui_flow.c:245](../../gui/bui_flow.c#L245)

```c
* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the same buffer the loop scans, so a tab-expanded * <pre> agrees with itself. */ int star
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `runs` | `spec/page_view.md "Colapso de espacio en el borde * entre "` |  |  |

**Returns:** `* its neighbours on the`

---

<a id="nothing"></a>

### `nothing`

`function` | [gui/bui_flow.c:487](../../gui/bui_flow.c#L487)

```c
* that emitted nothing (all whitespace) still passes its whitespace along, which * is what makes `<b>a</b> <i>b</i>` separate through the blank text node. */ s->prev_ws_wraps = ends_ws && (!s->nowrap
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `whitespace` | `all` |  |  |

**Returns:** `* that emitted`

---

<a id="svg_pct_height"></a>

### `svg_pct_height`

`function` | [gui/bui_flow.c:543](../../gui/bui_flow.c#L543)

```c
int svg_pct_height(const rd_doc *doc, const rd_block *b)
```

The px height of an <svg> whose `height` is a percentage (PV_SVG_H_IS_PCT), against the content height of the nearest box with a resolved one; a percentage box in between scales it.

An auto-height box first makes it auto (CSS 2.1 10.5; svg_auto_height). The box an absolutely positioned wrapper got in Stage 2f (bui_docflow) is resolved already, which is the case the worker could not size.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |

**Returns:** `int`

*Calls:* [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`PV_SVG_H_PCT_OF`](include.page_view.h.md#pv_svg_h_pct_of)

---

<a id="replaced_is_inline_level"></a>

### `replaced_is_inline_level`

`function` | [gui/bui_flow.c:660](../../gui/bui_flow.c#L660)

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

<a id="line_mate_box"></a>

### `line_mate_box`

`function` | [gui/bui_flow.c:669](../../gui/bui_flow.c#L669)

```c
int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align)
```

The box a line-opening replaced element shares with the run that follows it on the line: the mate's, or the one around the atom the mate is in (`<input><button>Go</button>`: the button opens after the field, not around it). *align gets the line's text-align.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |
| `mate` | `size_t` |  |  |
| `align` | `int *` |  |  |

**Returns:** `int`

---

<a id="inlines"></a>

### `inlines`

`function` | [gui/bui_flow.c:698](../../gui/bui_flow.c#L698)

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

`function` | [gui/bui_flow.c:737](../../gui/bui_flow.c#L737)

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

*Calls:* [`repl_is_oof_root`](gui.bui_replaced.c.md#repl_is_oof_root), [`replaced_edges`](gui.bui_replaced.c.md#replaced_edges), [`content_font`](gui.bui_shared.h.md#content_font), [`control_font`](gui.bui_shared.h.md#control_font), [`control_pad`](gui.bui_shared.h.md#control_pad), [`flush_line`](gui.bui_shared.h.md#flush_line), [`measure_slice`](gui.bui_shared.h.md#measure_slice), [`open_line`](gui.bui_shared.h.md#open_line), [`rc_add_frag`](gui.bui_shared.h.md#rc_add_frag), [`rc_box_context`](gui.bui_shared.h.md#rc_box_context), [`repl_ascent`](gui.bui_shared.h.md#repl_ascent), [`repl_avail`](gui.bui_shared.h.md#repl_avail) and 3 more

---

<a id="time"></a>

### `time`

`function` | [gui/bui_flow.c:927](../../gui/bui_flow.c#L927)

```c
* paint time (an icon button that is a flex item). */ r->x_off = repl_row_shift(doc, b, avail - sw);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `item` | `an icon button that is a flex` |  |  |

**Returns:** `* paint`

*Called by:* [`F4_MAX_SEGMENT`](include.fmp4.h.md#f4_max_segment), [`cf_get`](src.cached_fetch.c.md#cf_get), [`thread`](src.frame_host.c.md#thread), [`SF_COOKIE_HEADER_MAX`](src.secure_fetch.c.md#sf_cookie_header_max)

---

<a id="box"></a>

### `box`

`function` | [gui/bui_flow.c:944](../../gui/bui_flow.c#L944)

```c
* declared intrinsic size reserves that box (broken-image parity);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `parity` | `broken-image` |  |  |

**Returns:** `* declared intrinsic size reserves that`

---

<a id="emit_replaced_row"></a>

### `emit_replaced_row`

`function` | [gui/bui_flow.c:1014](../../gui/bui_flow.c#L1014)

```c
int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const rd_block *b, double content_w, const rd_doc *doc)
```

Lays a replaced element out as a row of its own.

Inside an open box it is sized against that box's content width (an img{width:100%} in a card is the card's width) and placed at its content edge, exactly as text rows are through s->indent_px; with no open box both are the caller's column. Returns 1 when it took the block.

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

*Calls:* [`rc_box_context`](gui.bui_shared.h.md#rc_box_context)

---

<a id="block_text_style"></a>

### `block_text_style`

`function` | [gui/bui_flow.c:1040](../../gui/bui_flow.c#L1040)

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

`function` | [gui/bui_flow.c:1077](../../gui/bui_flow.c#L1077)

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

*Calls:* [`block_text_style`](#block_text_style), [`content_font_ex`](gui.bui_shared.h.md#content_font_ex), [`flow_emit_frag`](gui.bui_shared.h.md#flow_emit_frag), [`flush_line`](gui.bui_shared.h.md#flush_line), [`open_line`](gui.bui_shared.h.md#open_line), [`valign_in_atom`](gui.bui_shared.h.md#valign_in_atom), [`PV_IS_RAISE`](include.page_view.h.md#pv_is_raise), [`PV_RAISE_PX`](include.page_view.h.md#pv_raise_px)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_flow.c:6](../../gui/bui_flow.c#L6)

```c
#define _GNU_SOURCE
```

---

<a id="flow_whole_max"></a>

### `FLOW_WHOLE_MAX`

`macro` | [gui/bui_flow.c:139](../../gui/bui_flow.c#L139)

```c
#define FLOW_WHOLE_MAX
```

Bytes above which a word is measured piece by piece: a Chinese paragraph is one word, and measuring all of it for each of its lines is quadratic.

---
