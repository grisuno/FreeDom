# `gui/bui_text.c`

> Source: [gui/bui_text.c:1](../../gui/bui_text.c#L1) | language `c` | coverage 51.3% | [API index](../index.md)

## Contents

- **Functions:** [`rc_float_bottom`](#rc_float_bottom), [`rc_float_clear`](#rc_float_clear), [`rc_float_clear_side`](#rc_float_clear_side), [`rc_clear_before`](#rc_clear_before), [`rc_float_band`](#rc_float_band), [`rc_float_next`](#rc_float_next), [`line_limit`](#line_limit), [`rc_free`](#rc_free), [`rc_add_box`](#rc_add_box), [`rc_add_frag`](#rc_add_frag), [`rc_add_row`](#rc_add_row), [`HarfBuzz`](#harfbuzz), [`content_font_ex`](#content_font_ex), [`sites`](#sites), [`content_font`](#content_font), [`set_rgb_alpha`](#set_rgb_alpha), [`utf8_clen`](#utf8_clen), [`draw_slice`](#draw_slice), [`frag_styled`](#frag_styled), [`styled_advance`](#styled_advance), [`styled_draw`](#styled_draw), [`block_style`](#block_style), [`block_margins`](#block_margins), [`area`](#area), [`leave_inline_box`](#leave_inline_box), [`line_note_box`](#line_note_box), [`line_note_strut`](#line_note_strut), [`nothing`](#nothing), [`flush_line`](#flush_line), [`open_line_height`](#open_line_height), [`break_line`](#break_line), [`end_line_before`](#end_line_before), [`open_line`](#open_line), [`it`](#it), [`flow_emit_frag`](#flow_emit_frag), [`flow_smallcaps_word`](#flow_smallcaps_word)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`LINE_FIT_SLACK`](#line_fit_slack)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_text_c__rc_float_clear(["rc_float_clear"])
    n_gui_bui_text_c__rc_float_bottom(["rc_float_bottom"])
    n_gui_bui_text_c__rc_clear_before(["rc_clear_before"])
    n_gui_bui_text_c__flush_line(["flush_line"])
    n_gui_bui_text_c__rc_float_clear_side(["rc_float_clear_side"])
    n_gui_bui_text_c__content_font(["content_font"])
    n_gui_bui_text_c__content_font_ex(["content_font_ex"])
    n_gui_bui_text_c__styled_advance(["styled_advance"])
    n_gui_bui_text_c__frag_styled(["frag_styled"])
    n_gui_bui_text_c__utf8_clen(["utf8_clen"])
    n_gui_bui_text_c__styled_draw(["styled_draw"])
    n_gui_bui_text_c__draw_slice(["draw_slice"])
    n_gui_bui_text_c__block_margins(["block_margins"])
    n_gui_bui_text_c__block_style(["block_style"])
    n_gui_bui_text_c__area(["area"])
    n_gui_bui_text_c__rc_add_box(["rc_add_box"])
    n_gui_bui_text_c__line_note_strut(["line_note_strut"])
    n_gui_bui_text_c__line_note_box(["line_note_box"])
    n_gui_bui_text_c__leave_inline_box(["leave_inline_box"])
    n_gui_bui_text_c__rc_add_row(["rc_add_row"])
    n_gui_bui_text_c__break_line(["break_line"])
    n_gui_bui_text_c__open_line(["open_line"])
    n_gui_bui_text_c__end_line_before(["end_line_before"])
    n_gui_bui_text_c__flow_emit_frag(["flow_emit_frag"])
    n_gui_bui_text_c__rc_add_frag(["rc_add_frag"])
    n_gui_bui_text_c__flow_smallcaps_word(["flow_smallcaps_word"])
    n_gui_bui_text_c__rc_float_clear --> n_gui_bui_text_c__rc_float_bottom
    n_gui_bui_text_c__rc_clear_before --> n_gui_bui_text_c__flush_line
    n_gui_bui_text_c__rc_clear_before --> n_gui_bui_text_c__rc_float_clear_side
    n_gui_bui_text_c__content_font --> n_gui_bui_text_c__content_font_ex
    n_gui_bui_text_c__styled_advance --> n_gui_bui_text_c__frag_styled
    n_gui_bui_text_c__styled_advance --> n_gui_bui_text_c__utf8_clen
    n_gui_bui_text_c__styled_draw --> n_gui_bui_text_c__draw_slice
    n_gui_bui_text_c__styled_draw --> n_gui_bui_text_c__frag_styled
    n_gui_bui_text_c__styled_draw --> n_gui_bui_text_c__utf8_clen
    n_gui_bui_text_c__block_margins --> n_gui_bui_text_c__block_style
    n_gui_bui_text_c__area --> n_gui_bui_text_c__rc_add_box
    n_gui_bui_text_c__line_note_strut --> n_gui_bui_text_c__content_font_ex
    n_gui_bui_text_c__line_note_strut --> n_gui_bui_text_c__line_note_box
    n_gui_bui_text_c__flush_line --> n_gui_bui_text_c__leave_inline_box
    n_gui_bui_text_c__flush_line --> n_gui_bui_text_c__rc_add_row
    n_gui_bui_text_c__break_line --> n_gui_bui_text_c__flush_line
    n_gui_bui_text_c__break_line --> n_gui_bui_text_c__open_line
    n_gui_bui_text_c__end_line_before --> n_gui_bui_text_c__break_line
    n_gui_bui_text_c__end_line_before --> n_gui_bui_text_c__flush_line
    n_gui_bui_text_c__end_line_before --> n_gui_bui_text_c__leave_inline_box
    n_gui_bui_text_c__flow_emit_frag --> n_gui_bui_text_c__line_note_box
    n_gui_bui_text_c__flow_emit_frag --> n_gui_bui_text_c__rc_add_frag
    n_gui_bui_text_c__flow_smallcaps_word --> n_gui_bui_text_c__content_font_ex
    n_gui_bui_text_c__flow_smallcaps_word --> n_gui_bui_text_c__flow_emit_frag
```

## Functions

<a id="rc_float_bottom"></a>

### `rc_float_bottom`

`function` | [gui/bui_text.c:12](../../gui/bui_text.c#L12)

```c
double rc_float_bottom(const rc_state *s)
```

Bottom of the lowest live float exclusion, or 0.0 when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |

**Returns:** `double`

*Called by:* [`rc_float_clear`](#rc_float_clear)

---

<a id="rc_float_clear"></a>

### `rc_float_clear`

`function` | [gui/bui_text.c:21](../../gui/bui_text.c#L21)

```c
void rc_float_clear(rc_state *s)
```

Ends the float context: drops every exclusion and moves cur_top below the tallest one.

This is what puts a `clear:both` footer under the columns, and what keeps the page tall enough when a float outlives the text beside it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |

*Calls:* [`rc_float_bottom`](#rc_float_bottom)

---

<a id="rc_float_clear_side"></a>

### `rc_float_clear_side`

`function` | [gui/bui_text.c:31](../../gui/bui_text.c#L31)

```c
int rc_float_clear_side(rc_state *s, int clear, double margin)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `clear` | `int` |  |  |
| `margin` | `double` |  |  |

**Returns:** `int`

*Called by:* [`rc_clear_before`](#rc_clear_before)

---

<a id="rc_clear_before"></a>

### `rc_clear_before`

`function` | [gui/bui_text.c:57](../../gui/bui_text.c#L57)

```c
void rc_clear_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_block *b, int stop_at)
```

The empty elements before run b (rd_block.clear_before) cleared the floats above it: the boxes b is not in end first, down to stop_at (-1: any).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |
| `stop_at` | `int` |  |  |

*Calls:* [`box_path_has`](gui.bui_shared.h.md#box_path_has), [`close_top_box`](gui.bui_shared.h.md#close_top_box), [`flush_line`](#flush_line), [`rc_float_clear_side`](#rc_float_clear_side)

---

<a id="rc_float_band"></a>

### `rc_float_band`

`function` | [gui/bui_text.c:68](../../gui/bui_text.c#L68)

```c
void rc_float_band(const rc_state *s, double y, double h, double ctx_left, double avail, double *l, double *r)
```

What the live floats take from the sides of [ctx_left, ctx_left + avail) over [y, y + h).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `y` | `double` |  |  |
| `h` | `double` |  |  |
| `ctx_left` | `double` |  |  |
| `avail` | `double` |  |  |
| `l` | `double *` |  |  |
| `r` | `double *` |  |  |

*Calls:* [`fx_float_insets`](src.flex_layout.c.md#fx_float_insets)

---

<a id="rc_float_next"></a>

### `rc_float_next`

`function` | [gui/bui_text.c:81](../../gui/bui_text.c#L81)

```c
double rc_float_next(const rc_state *s, double y)
```

The nearest bottom of a live float below y, or y when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `y` | `double` |  |  |

**Returns:** `double`

---

<a id="line_limit"></a>

### `line_limit`

`function` | [gui/bui_text.c:138](../../gui/bui_text.c#L138)

```c
double line_limit(const rc_state *s, double content_w)
```

The right edge available to the open line: the block's content width minus what a float steals from the right at this line's y.

Never below FX_FLOAT_MIN_LINE, so a * float wider than its container still leaves a line to wrap into. define LINE_FIT_SLACK 0.01

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

---

<a id="rc_free"></a>

### `rc_free`

`function` | [gui/bui_text.c:148](../../gui/bui_text.c#L148)

```c
void rc_free(rc_layout *L)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |

---

<a id="rc_add_box"></a>

### `rc_add_box`

`function` | [gui/bui_text.c:175](../../gui/bui_text.c#L175)

```c
rc_box *rc_add_box(rc_layout *L)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |

**Returns:** `rc_box *`

*Called by:* [`area`](#area)

---

<a id="rc_add_frag"></a>

### `rc_add_frag`

`function` | [gui/bui_text.c:189](../../gui/bui_text.c#L189)

```c
rc_frag *rc_add_frag(rc_layout *L)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |

**Returns:** `rc_frag *`

*Called by:* [`flow_emit_frag`](#flow_emit_frag)

---

<a id="rc_add_row"></a>

### `rc_add_row`

`function` | [gui/bui_text.c:204](../../gui/bui_text.c#L204)

```c
rc_row *rc_add_row(rc_layout *L)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |

**Returns:** `rc_row *`

*Called by:* [`flush_line`](#flush_line)

---

<a id="harfbuzz"></a>

### `HarfBuzz`

`function` | [gui/bui_text.c:231](../../gui/bui_text.c#L231)

```c
* descriptor via HarfBuzz (text_shape);
```

**Returns:** `* descriptor via`

---

<a id="content_font_ex"></a>

### `content_font_ex`

`function` | [gui/bui_text.c:242](../../gui/bui_text.c#L242)

```c
void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh, int local)
```

Selects the slice font: the toy face (for the fallback path and chrome) plus the HarfBuzz descriptor the shapers measure/draw with. wfh names a registered @font-face (spec/webfont.md b3b), 0 = local bucket stack.

Author call sites pass their frag/block hash; every chrome call site passes 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `size` | `double` |  |  |
| `bold` | `int` |  |  |
| `italic` | `int` |  |  |
| `family` | `int` |  |  |
| `wfh` | `unsigned` |  |  |
| `local` | `int` |  |  |

*Called by:* [`content_font`](#content_font), [`flow_smallcaps_word`](#flow_smallcaps_word), [`line_note_strut`](#line_note_strut)

---

<a id="sites"></a>

### `sites`

`function` | [gui/bui_text.c:255](../../gui/bui_text.c#L255)

```c
* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */ if (wfh != 0u ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfh` |  |  |  |
| `local` |  |  |  |

**Returns:** `*`

---

<a id="content_font"></a>

### `content_font`

`function` | [gui/bui_text.c:264](../../gui/bui_text.c#L264)

```c
void content_font(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `size` | `double` |  |  |
| `bold` | `int` |  |  |
| `italic` | `int` |  |  |
| `family` | `int` |  |  |
| `wfh` | `unsigned` |  |  |

*Calls:* [`content_font_ex`](#content_font_ex)

---

<a id="set_rgb_alpha"></a>

### `set_rgb_alpha`

`function` | [gui/bui_text.c:271](../../gui/bui_text.c#L271)

```c
void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)
```

Sets the source color, applying an author opacity (0..100) as an alpha when set (-1 = fully opaque).

Used for author text and its shadow.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `c` | `ui_rgb` |  |  |
| `opacity` | `int` |  |  |

---

<a id="utf8_clen"></a>

### `utf8_clen`

`function` | [gui/bui_text.c:280](../../gui/bui_text.c#L280)

```c
size_t utf8_clen(const char *s, size_t n)
```

Bytes in the UTF-8 cluster starting at s[0] (1 for a stray/continuation byte), clamped to n.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`styled_advance`](#styled_advance), [`styled_draw`](#styled_draw)

---

<a id="draw_slice"></a>

### `draw_slice`

`function` | [gui/bui_text.c:313](../../gui/bui_text.c#L313)

```c
void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)
```

Draws a text slice at (x, baseline) in the current content font/source.

Shapes with HarfBuzz when available; otherwise the Cairo toy API. Mirrors measure_slice so layout and paint stay consistent for the same slice.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `x` | `double` |  |  |
| `baseline` | `double` |  |  |
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

*Calls:* [`tsh_draw`](src.text_shape.c.md#tsh_draw), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`styled_draw`](#styled_draw)

---

<a id="frag_styled"></a>

### `frag_styled`

`function` | [gui/bui_text.c:331](../../gui/bui_text.c#L331)

```c
int frag_styled(const rc_frag *f)
```

True if a fragment needs the per-cluster path (text-transform other than none/unset, or a non-zero letter-spacing).

Otherwise the fast whole-slice path is byte-identical to the pre-Hito-23b-6 renderer.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `rc_frag *` |  |  |

**Returns:** `int`

*Called by:* [`styled_advance`](#styled_advance), [`styled_draw`](#styled_draw)

---

<a id="styled_advance"></a>

### `styled_advance`

`function` | [gui/bui_text.c:338](../../gui/bui_text.c#L338)

```c
double styled_advance(cairo_t *cr, const rc_frag *f)
```

Advance (px) of a fragment's text under its text-transform + letter-spacing.

The current Cairo font must already be selected. Mirrors styled_draw exactly so layout and paint stay consistent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `f` | `rc_frag *` |  |  |

**Returns:** `double`

*Calls:* [`measure_slice`](gui.bui_shared.h.md#measure_slice), [`frag_styled`](#frag_styled), [`utf8_clen`](#utf8_clen)

*Called by:* [`flow_smallcaps_word`](#flow_smallcaps_word)

---

<a id="styled_draw"></a>

### `styled_draw`

`function` | [gui/bui_text.c:377](../../gui/bui_text.c#L377)

```c
void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `x` | `double` |  |  |
| `baseline` | `double` |  |  |
| `f` | `rc_frag *` |  |  |

*Calls:* [`measure_slice`](gui.bui_shared.h.md#measure_slice), [`draw_slice`](#draw_slice), [`frag_styled`](#frag_styled), [`utf8_clen`](#utf8_clen)

---

<a id="block_style"></a>

### `block_style`

`function` | [gui/bui_text.c:401](../../gui/bui_text.c#L401)

```c
void block_style(const ui_theme *th, const rd_block *b, double *size, int *bold, int *italic, int *underline, ui_rgb *color)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `size` | `double *` |  |  |
| `bold` | `int *` |  |  |
| `italic` | `int *` |  |  |
| `underline` | `int *` |  |  |
| `color` | `ui_rgb *` |  |  |

*Called by:* [`block_margins`](#block_margins)

---

<a id="block_margins"></a>

### `block_margins`

`function` | [gui/bui_text.c:429](../../gui/bui_text.c#L429)

```c
void block_margins(const ui_theme *th, const rd_block *b, double cb_w, double *top_px, double *bottom_px)
```

cb_w is the containing block's content width: a PERCENTAGE vertical margin resolves against it, not against any height (CSS 2.1 8.3).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `cb_w` | `double` |  |  |
| `top_px` | `double *` |  |  |
| `bottom_px` | `double *` |  |  |

*Calls:* [`block_style`](#block_style), [`bx_block_ua_box`](src.box_style.c.md#bx_block_ua_box)

---

<a id="area"></a>

### `area`

`function` | [gui/bui_text.c:477](../../gui/bui_text.c#L477)

```c
* box spans its CONTENT area (the font's ascent + descent plus its vertical padding * and border), centred on the baseline, as in CSS 2.1 10.6.1. */ static void close_inline_boxes(rc_layout *L, rc_state *s, double row_top, double row_h, double baseline)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `border` | `the font's ascent + descent plus its vertical padding * and` |  |  |

**Returns:** `* box spans its CONTENT`

*Calls:* [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px), [`place_line_atom`](gui.bui_shared.h.md#place_line_atom), [`rc_box_copy_decoration`](gui.bui_shared.h.md#rc_box_copy_decoration), [`valign_ibox_offset`](gui.bui_shared.h.md#valign_ibox_offset), [`valign_ibox_raise`](gui.bui_shared.h.md#valign_ibox_raise), [`rc_add_box`](#rc_add_box)

---

<a id="leave_inline_box"></a>

### `leave_inline_box`

`function` | [gui/bui_text.c:537](../../gui/bui_text.c#L537)

```c
void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `block_id` | `int` |  |  |

*Calls:* [`box_path_has`](gui.bui_shared.h.md#box_path_has)

*Called by:* [`end_line_before`](#end_line_before), [`flush_line`](#flush_line)

---

<a id="line_note_box"></a>

### `line_note_box`

`function` | [gui/bui_text.c:657](../../gui/bui_text.c#L657)

```c
void line_note_box(rc_state *s, double asc, double desc, double lead)
```

An inline box of the open line on its baseline: `lead` px of line-height, 0 for `normal`.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `asc` | `double` |  |  |
| `desc` | `double` |  |  |
| `lead` | `double` |  |  |

*Called by:* [`flow_emit_frag`](#flow_emit_frag), [`line_note_strut`](#line_note_strut)

---

<a id="line_note_strut"></a>

### `line_note_strut`

`function` | [gui/bui_text.c:670](../../gui/bui_text.c#L670)

```c
void line_note_strut(cairo_t *cr, rc_state *s, const ui_theme *th, const rd_block *b)
```

The strut of the line an EMPTY inline-block (b, its placeholder run) stands on: its block's font.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |

> **Inherited:** Documentation from [`line_note_strut`](#line_note_strut) (gui/bui_shared.h:426).

*Calls:* [`content_font_ex`](#content_font_ex), [`line_note_box`](#line_note_box)

---

<a id="nothing"></a>

### `nothing`

`function` | [gui/bui_text.c:683](../../gui/bui_text.c#L683)

```c
* nothing (an empty block opening one) takes the block's own leading when `fallback`. */ static d...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `one` | `an empty block opening` |  |  |

**Returns:** `*`

---

<a id="flush_line"></a>

### `flush_line`

`function` | [gui/bui_text.c:705](../../gui/bui_text.c#L705)

```c
void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |

*Calls:* [`valign_extend_line`](gui.bui_shared.h.md#valign_extend_line), [`valign_offset_line`](gui.bui_shared.h.md#valign_offset_line), [`valign_place_line`](gui.bui_shared.h.md#valign_place_line), [`leave_inline_box`](#leave_inline_box), [`rc_add_row`](#rc_add_row)

*Called by:* [`break_line`](#break_line), [`end_line_before`](#end_line_before), [`rc_clear_before`](#rc_clear_before)

---

<a id="open_line_height"></a>

### `open_line_height`

`function` | [gui/bui_text.c:769](../../gui/bui_text.c#L769)

```c
double open_line_height(const rc_state *s, const ui_theme *th)
```

Height the currently open line WILL have when it flushes (same formula flush_line uses): an out-of-flow static position recorded mid-line must sit below the whole line, not at its top — otherwise a badge/Posted bar whose block is skipped while its title line is still open lands ON the title instead of below it.

0 when no line is open. Pure reader, no state change.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |

**Returns:** `double`

---

<a id="break_line"></a>

### `break_line`

`function` | [gui/bui_text.c:776](../../gui/bui_text.c#L776)

```c
void break_line(rc_layout *L, rc_state *s, const ui_theme *th)
```

flush_line at a soft wrap: the inline boxes still open go on in the line it opens.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |

> **Inherited:** Documentation from [`break_line`](#break_line) (gui/bui_shared.h:414).

*Calls:* [`flush_line`](#flush_line), [`open_line`](#open_line)

*Called by:* [`end_line_before`](#end_line_before)

---

<a id="end_line_before"></a>

### `end_line_before`

`function` | [gui/bui_text.c:818](../../gui/bui_text.c#L818)

```c
void end_line_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_block *b)
```

Ends the open line where run b, which carries a break, begins: after a <br> an inline box that holds both sides continues on the next line.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |

> **Inherited:** Documentation from [`end_line_before`](#end_line_before) (gui/bui_shared.h:417).

*Calls:* [`break_line`](#break_line), [`flush_line`](#flush_line), [`leave_inline_box`](#leave_inline_box)

---

<a id="open_line"></a>

### `open_line`

`function` | [gui/bui_text.c:824](../../gui/bui_text.c#L824)

```c
void open_line(rc_layout *L, rc_state *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |

*Called by:* [`break_line`](#break_line)

---

<a id="it"></a>

### `it`

`function` | [gui/bui_text.c:834](../../gui/bui_text.c#L834)

```c
* it (a default strut for an atom): a gap lower than the line, between two floats, does not * hold it. */ rc_float_fit_line(s, s->probe_h > 0.0 ? s->probe_h : RC_FLOAT_STRUT);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `atom` | `a default strut for an` |  |  |

**Returns:** `a gap lower than the line, between two floats, does not * hold it. */ rc_float_fit_line(s, s->probe_h > 0.0 ? s->probe_h : RC_FLOAT_STRUT)`

---

<a id="flow_emit_frag"></a>

### `flow_emit_frag`

`function` | [gui/bui_text.c:844](../../gui/bui_text.c#L844)

```c
void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *text, size_t len, double width, double size, int bold, int italic, int underline, int strike, int overline, ui_rgb color, const char *href, dom_node_id node_id, int block_id, const rc_ext *x)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `fe` | `cairo_font_extents_t *` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `width` | `double` |  |  |
| `size` | `double` |  |  |
| `bold` | `int` |  |  |
| `italic` | `int` |  |  |
| `underline` | `int` |  |  |
| `strike` | `int` |  |  |
| `overline` | `int` |  |  |
| `color` | `ui_rgb` |  |  |
| `href` | `char *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `block_id` | `int` |  |  |
| `x` | `rc_ext *` |  |  |

*Calls:* [`valign_note_frag`](gui.bui_shared.h.md#valign_note_frag), [`line_note_box`](#line_note_box), [`rc_add_frag`](#rc_add_frag), [`pv_content_hidden`](src.pv_container.c.md#pv_content_hidden)

*Called by:* [`flow_smallcaps_word`](#flow_smallcaps_word)

---

<a id="flow_smallcaps_word"></a>

### `flow_smallcaps_word`

`function` | [gui/bui_text.c:912](../../gui/bui_text.c#L912)

```c
double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *w, size_t wl, double size, int bold, int italic, int underline, int strike, int overline, ui_rgb color, const char *href, dom_node_id node_id, int block_id, const rc_ext *x)
```

One word under synthesized small caps (spec/text_case.md): its lowercase runs are capitals at TC_SMALLCAPS_SCALE of size, the rest stays at size.

Measures only when L is NULL; otherwise also emits one fragment per run at the pen. Returns the word's advance. The current font is left at size.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `fe` | `cairo_font_extents_t *` |  |  |
| `w` | `char *` |  |  |
| `wl` | `size_t` |  |  |
| `size` | `double` |  |  |
| `bold` | `int` |  |  |
| `italic` | `int` |  |  |
| `underline` | `int` |  |  |
| `strike` | `int` |  |  |
| `overline` | `int` |  |  |
| `color` | `ui_rgb` |  |  |
| `href` | `char *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `block_id` | `int` |  |  |
| `x` | `rc_ext *` |  |  |

**Returns:** `double`

*Calls:* [`content_font_ex`](#content_font_ex), [`flow_emit_frag`](#flow_emit_frag), [`styled_advance`](#styled_advance)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_text.c:6](../../gui/bui_text.c#L6)

```c
#define _GNU_SOURCE
```

---

<a id="line_fit_slack"></a>

### `LINE_FIT_SLACK`

`macro` | [gui/bui_text.c:137](../../gui/bui_text.c#L137)

```c
#define LINE_FIT_SLACK
```

The right edge available to the open line: the block's content width minus what a float steals from the right at this line's y.

Never below FX_FLOAT_MIN_LINE, so a float wider than its container still leaves a line to wrap into.

---
