# `gui/bui_stack.c`

> Source: [gui/bui_stack.c:1](../../gui/bui_stack.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`rows`](#rows), [`fragment`](#fragment), [`box_forms_stacking_context`](#box_forms_stacking_context), [`bui_paint_backdrop_blur`](#bui_paint_backdrop_blur), [`bui_pop_group_composite`](#bui_pop_group_composite), [`made`](#made), [`the`](#the), [`limits`](#limits), [`paint_box_decoration_grouped`](#paint_box_decoration_grouped), [`fill`](#fill), [`paint_box_and_direct_rows`](#paint_box_and_direct_rows), [`bui_pop_group_composite`](#bui_pop_group_composite), [`compositing`](#compositing), [`pinned_dy_at`](#pinned_dy_at), [`box_within`](#box_within), [`paint_oof_sub`](#paint_oof_sub), [`paint_positioned_one`](#paint_positioned_one), [`box`](#box), [`paint_owned_negz`](#paint_owned_negz), [`paint_nested_children`](#paint_nested_children), [`bui_pop_group_composite`](#bui_pop_group_composite)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`H2R`](#h2r)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_stack_c__bui_pop_group_composite(["bui_pop_group_composite"])
    n_gui_bui_stack_c__H2R(["H2R"])
    n_gui_bui_stack_c__paint_box_decoration_grouped(["paint_box_decoration_grouped"])
    n_gui_bui_stack_c__box_forms_stacking_context(["box_forms_stacking_context"])
    n_gui_bui_stack_c__bui_paint_backdrop_blur(["bui_paint_backdrop_blur"])
    n_gui_bui_stack_c__paint_box_and_direct_rows(["paint_box_and_direct_rows"])
    n_gui_bui_stack_c__bui_pop_group_composite_1001(["bui_pop_group_composite"])
    n_gui_bui_stack_c__paint_oof_sub(["paint_oof_sub"])
    n_gui_bui_stack_c__box_within(["box_within"])
    n_gui_bui_stack_c__paint_positioned_one(["paint_positioned_one"])
    n_gui_bui_stack_c__paint_owned_negz(["paint_owned_negz"])
    n_gui_bui_stack_c__paint_nested_children(["paint_nested_children"])
    n_gui_bui_stack_c__bui_pop_group_composite_1455(["bui_pop_group_composite"])
    n_gui_bui_stack_c__fragment(["fragment"])
    n_gui_bui_shared_h__row_owner_block_id["bui_shared.row_owner_block_id"]
    n_gui_bui_shared_h__box_path["bui_shared.box_path"]
    n_gui_bui_theme_c__rgb_from_packed["bui_theme.rgb_from_packed"]
    n_gui_bui_stack_c__limits(["limits"])
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_gui_bui_shared_h__find_bg_image["bui_shared.find_bg_image"]
    n_gui_bui_shared_h__paint_box_decoration["bui_shared.paint_box_decoration"]
    n_gui_bui_stack_c__bui_pop_group_composite --> n_gui_bui_stack_c__H2R
    n_gui_bui_stack_c__paint_box_decoration_grouped --> n_gui_bui_stack_c__box_forms_stacking_context
    n_gui_bui_stack_c__paint_box_decoration_grouped --> n_gui_bui_stack_c__bui_paint_backdrop_blur
    n_gui_bui_stack_c__paint_box_decoration_grouped --> n_gui_bui_stack_c__bui_pop_group_composite
    n_gui_bui_stack_c__paint_box_and_direct_rows --> n_gui_bui_stack_c__box_forms_stacking_context
    n_gui_bui_stack_c__bui_pop_group_composite_1001 --> n_gui_bui_stack_c__bui_pop_group_composite
    n_gui_bui_stack_c__paint_oof_sub --> n_gui_bui_stack_c__box_within
    n_gui_bui_stack_c__paint_oof_sub --> n_gui_bui_stack_c__paint_box_and_direct_rows
    n_gui_bui_stack_c__paint_positioned_one --> n_gui_bui_stack_c__box_forms_stacking_context
    n_gui_bui_stack_c__paint_positioned_one --> n_gui_bui_stack_c__bui_paint_backdrop_blur
    n_gui_bui_stack_c__paint_positioned_one --> n_gui_bui_stack_c__bui_pop_group_composite
    n_gui_bui_stack_c__paint_positioned_one --> n_gui_bui_stack_c__paint_oof_sub
    n_gui_bui_stack_c__paint_owned_negz --> n_gui_bui_stack_c__paint_positioned_one
    n_gui_bui_stack_c__paint_nested_children --> n_gui_bui_stack_c__box_forms_stacking_context
    n_gui_bui_stack_c__paint_nested_children --> n_gui_bui_stack_c__bui_paint_backdrop_blur
    n_gui_bui_stack_c__paint_nested_children --> n_gui_bui_stack_c__paint_box_and_direct_rows
    n_gui_bui_stack_c__bui_pop_group_composite_1455 --> n_gui_bui_stack_c__bui_pop_group_composite
    n_gui_bui_stack_c__fragment -.-> n_gui_bui_shared_h__row_owner_block_id
    n_gui_bui_stack_c__bui_paint_backdrop_blur -.-> n_gui_bui_shared_h__box_path
    n_gui_bui_stack_c__bui_pop_group_composite -.-> n_gui_bui_theme_c__rgb_from_packed
    n_gui_bui_stack_c__limits -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_stack_c__paint_box_decoration_grouped -.-> n_gui_bui_shared_h__find_bg_image
    n_gui_bui_stack_c__paint_box_decoration_grouped -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_stack_c__paint_box_decoration_grouped -.-> n_gui_bui_shared_h__paint_box_decoration
```

## Functions

<a id="rows"></a>

### `rows`

`function` | [gui/bui_stack.c:67](../../gui/bui_stack.c#L67)

```c
* RC_IMAGE rows (see its declaration);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `declaration` | `see its` |  |  |

**Returns:** `* RC_IMAGE`

---

<a id="fragment"></a>

### `fragment`

`function` | [gui/bui_stack.c:68](../../gui/bui_stack.c#L68)

```c
* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using * blk->block_id alo...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `block_id` | `rc_frag.` |  |  |
| `time` | `stamped at flow_emit_frag` |  |  |

**Returns:** `* first`

*Calls:* [`row_owner_block_id`](gui.bui_shared.h.md#row_owner_block_id)

---

<a id="box_forms_stacking_context"></a>

### `box_forms_stacking_context`

`function` | [gui/bui_stack.c:123](../../gui/bui_stack.c#L123)

```c
int box_forms_stacking_context(const pv_box_def *def)
```

Does this box need its own offscreen compositing group?

Single source of truth: the compositor's cx_forms_stacking_context (spec/compositor.md), fed straight from the box's resolved style -- the same predicate box_tree.c already uses to decide Stage-2 paint ORDER now also decides the painter's compositing MECHANISM. NULL-safe (cx_forms_stacking_context(NULL) is 0).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `def` | `pv_box_def *` |  |  |

**Returns:** `int`

*Called by:* [`paint_box_and_direct_rows`](#paint_box_and_direct_rows), [`paint_box_decoration_grouped`](#paint_box_decoration_grouped), [`paint_nested_children`](#paint_nested_children), [`paint_positioned_one`](#paint_positioned_one)

---

<a id="bui_paint_backdrop_blur"></a>

### `bui_paint_backdrop_blur`

`function` | [gui/bui_stack.c:371](../../gui/bui_stack.c#L371)

```c
void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def, double bx, double by, double bw, double bh)
```

backdrop-filter: blur (2026-07-19, glassmorphism v1).

Samples the CURRENT paint target under the box rect (device-space bounding box of the possibly transformed user rect, expanded by the blur radius), blurs the sample with the same bui_box_blur_surface filter blur uses, and paints it back clipped to the box rect (border-radius honoured) -- the box's own translucent background then composites on top. MUST be called BEFORE the box's cairo_push_group (a freshly-pushed group is empty; the backdrop lives in the surface below). Degrades to a no-op when the target is not sampleable (a vector PDF surface) or on any surface error -- never a crash, never non-finite coordinates.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `def` | `pv_box_def *` |  |  |
| `bx` | `double` |  |  |
| `by` | `double` |  |  |
| `bw` | `double` |  |  |
| `bh` | `double` |  |  |

*Calls:* [`box_path`](gui.bui_shared.h.md#box_path)

*Called by:* [`paint_box_decoration_grouped`](#paint_box_decoration_grouped), [`paint_nested_children`](#paint_nested_children), [`paint_positioned_one`](#paint_positioned_one)

---

<a id="bui_pop_group_composite"></a>

### `bui_pop_group_composite`

`function` | [gui/bui_stack.c:559](../../gui/bui_stack.c#L559)

```c
void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms, const rc_box *mbx, double mox, double moy, const bui_mask_ctx *mc)
```

Composites the currently-pushed group back onto cr using def's opacity/mix-blend (the group must already be open via cairo_push_group).

Restores CAIRO_OPERATOR_OVER afterwards so callers never leak a non-default operator into later paint calls. elapsed_ms: time since page load in ms; used for animation-blended opacity.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `def` | `pv_box_def *` |  |  |
| `elapsed_ms` | `uint64_t` |  |  |
| `mbx` | `rc_box *` |  |  |
| `mox` | `double` |  |  |
| `moy` | `double` |  |  |
| `mc` | `bui_mask_ctx *` |  |  |

*Calls:* [`H2R`](#h2r), [`rgb_from_packed`](gui.bui_theme.c.md#rgb_from_packed)

*Called by:* [`bui_pop_group_composite`](#bui_pop_group_composite), [`bui_pop_group_composite`](#bui_pop_group_composite), [`paint_box_decoration_grouped`](#paint_box_decoration_grouped), [`paint_positioned_one`](#paint_positioned_one)

---

<a id="made"></a>

### `made`

`function` | [gui/bui_stack.c:624](../../gui/bui_stack.c#L624)

```c
* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE white over * everything behind the group. Filter the straight colour of * the pixels tha
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `255` |  |  |  |
| `255` |  |  |  |
| `255` |  |  |  |
| `alpha` |  |  |  |

**Returns:** `* its zero channels`

---

<a id="the"></a>

### `the`

`function` | [gui/bui_stack.c:728](../../gui/bui_stack.c#L728)

```c
* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset -- the shadow * follows the real content shape (PNG transparency, glyphs), not * th
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `filtered` | `already` |  |  |

**Returns:** `*`

---

<a id="limits"></a>

### `limits`

`function` | [gui/bui_stack.c:814](../../gui/bui_stack.c#L814)

```c
* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box * grouped this w...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `hidden` | `no overflow:` |  |  |
| `index` | `no negative z-` |  |  |

**Returns:** `* documents narrower v1`

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="paint_box_decoration_grouped"></a>

### `paint_box_decoration_grouped`

`function` | [gui/bui_stack.c:883](../../gui/bui_stack.c#L883)

```c
void paint_box_decoration_grouped(cairo_t *cr, browser_window *w, const rc_box *bx, double ox, double oy)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `bx` | `rc_box *` |  |  |
| `ox` | `double` |  |  |
| `oy` | `double` |  |  |

*Calls:* [`find_bg_image`](gui.bui_shared.h.md#find_bg_image), [`now_ms`](gui.bui_shared.h.md#now_ms), [`paint_box_decoration`](gui.bui_shared.h.md#paint_box_decoration), [`box_forms_stacking_context`](#box_forms_stacking_context), [`bui_paint_backdrop_blur`](#bui_paint_backdrop_blur), [`bui_pop_group_composite`](#bui_pop_group_composite)

---

<a id="fill"></a>

### `fill`

`function` | [gui/bui_stack.c:913](../../gui/bui_stack.c#L913)

```c
* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in the caller's separate row pass -- * left ungrouped, it shows as a solid, un-faded re
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `branch` | `paint_content_row's r->bg_rgb` |  |  |

**Returns:** `*`

*Called by:* [`uw_parse`](src.url_whatwg.c.md#uw_parse), [`uw_set`](src.url_whatwg.c.md#uw_set)

---

<a id="paint_box_and_direct_rows"></a>

### `paint_box_and_direct_rows`

`function` | [gui/bui_stack.c:924](../../gui/bui_stack.c#L924)

```c
void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_box *bx, double left, double origin, double content_w, double page_w, double content_top, double content_h, char *row_done)
```

Paints one IN-FLOW box's decoration AND every row that belongs directly to it (blk->block_id match), together, when the box forms a stacking context -- so a translucent/blended box's background and its text row(s) fade or blend as ONE coherent unit.

Grouping decoration alone is not enough: a row's own background fill (paint_content_row's r->bg_rgb branch) cascades the SAME author background-color as the box, but paints in the caller's separate row pass -- left ungrouped, it shows as a solid, un-faded rectangle sitting on top of an otherwise-correctly-translucent box, which looks more broken than doing nothing. Consumed rows are marked in row_done (indexed like L->rows) so the caller's row loop skips them. Glyph color still uses the pre-existing pv_run.opacity/set_rgb_alpha path (untouched, already correct); this only adds the row BACKGROUND and the box's own decoration to the group. Ungrouped boxes are unchanged: paint_box_decoration only, rows stay in the normal row loop. Does not recurse into nested child boxes/their rows -- a full nested layer tree is out of scope, see spec/compositor.md.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `bx` | `rc_box *` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `content_w` | `double` |  |  |
| `page_w` | `double` |  |  |
| `content_top` | `double` |  |  |
| `content_h` | `double` |  |  |
| `row_done` | `char *` |  |  |

*Calls:* [`find_bg_image`](gui.bui_shared.h.md#find_bg_image), [`now_ms`](gui.bui_shared.h.md#now_ms), [`ov_box_clips`](gui.bui_shared.h.md#ov_box_clips), [`ov_reconcile`](gui.bui_shared.h.md#ov_reconcile), [`paint_box_decoration`](gui.bui_shared.h.md#paint_box_decoration), [`paint_content_row`](gui.bui_shared.h.md#paint_content_row), [`row_owner_block_id`](gui.bui_shared.h.md#row_owner_block_id), [`box_forms_stacking_context`](#box_forms_stacking_context)

*Called by:* [`paint_nested_children`](#paint_nested_children), [`paint_oof_sub`](#paint_oof_sub)

---

<a id="bui_pop_group_composite"></a>

### `bui_pop_group_composite`

`function` | [gui/bui_stack.c:1001](../../gui/bui_stack.c#L1001)

```c
bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin, ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `page_load_mono_ms` | `now_ms() - w->` |  |  |
| `...` |  |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`bui_pop_group_composite`](#bui_pop_group_composite)

---

<a id="compositing"></a>

### `compositing`

`function` | [gui/bui_stack.c:1017](../../gui/bui_stack.c#L1017)

```c
* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context: opacity<1, mix-blend != normal, isolation:isolate, * transform != none, or the posit
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `increments` | `M1.1 3-4` |  |  |

**Returns:** `a box that forms a CSS stacking context * (box_forms_stacking_context: opacity<1, mix-blend !`

---

<a id="pinned_dy_at"></a>

### `pinned_dy_at`

`function` | [gui/bui_stack.c:1058](../../gui/bui_stack.c#L1058)

```c
double pinned_dy_at(const browser_window *w, int box_index, double pin)
```

The scroll a viewport-pinned box adds back to the page origin in this frame: the window's pin_dy for a box bt_fixed_pinned accepts, 0 otherwise (and always 0 in PNG/PDF, which paint the whole page at scroll 0).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `box_index` | `int` |  |  |
| `pin` | `double` |  |  |

**Returns:** `double`

---

<a id="box_within"></a>

### `box_within`

`function` | [gui/bui_stack.c:1082](../../gui/bui_stack.c#L1082)

```c
int box_within(const rd_doc *doc, int box, int root)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `box` | `int` |  |  |
| `root` | `int` |  |  |

**Returns:** `int`

*Called by:* [`paint_oof_sub`](#paint_oof_sub)

---

<a id="paint_oof_sub"></a>

### `paint_oof_sub`

`function` | [gui/bui_stack.c:1093](../../gui/bui_stack.c#L1093)

```c
void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub, int anchor, double left, double origin, double page_w, double content_top, double content_h, int only_root)
```

only_root < 0: the whole sub-layout, except (when the layer is collecting, sub_defer_on) the positive-z subtrees, which are queued in w->sub_defer. only_root >= 0: that subtree only.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `sub` | `rc_oof_sub *` |  |  |
| `anchor` | `int` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `page_w` | `double` |  |  |
| `content_top` | `double` |  |  |
| `content_h` | `double` |  |  |
| `only_root` | `int` |  |  |

*Calls:* [`find_bg_image`](gui.bui_shared.h.md#find_bg_image), [`ov_reconcile`](gui.bui_shared.h.md#ov_reconcile), [`paint_box_decoration`](gui.bui_shared.h.md#paint_box_decoration), [`paint_content_row`](gui.bui_shared.h.md#paint_content_row), [`row_owner_block_id`](gui.bui_shared.h.md#row_owner_block_id), [`box_within`](#box_within), [`paint_box_and_direct_rows`](#paint_box_and_direct_rows)

*Called by:* [`paint_positioned_one`](#paint_positioned_one)

---

<a id="paint_positioned_one"></a>

### `paint_positioned_one`

`function` | [gui/bui_stack.c:1160](../../gui/bui_stack.c#L1160)

```c
void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th, const bt_positioned *pb, double left, double origin, double content_top, double content_h, double page_w, int *clip_stack, int *clip_depth, const rc_layout *L)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `pb` | `bt_positioned *` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `content_top` | `double` |  |  |
| `content_h` | `double` |  |  |
| `page_w` | `double` |  |  |
| `clip_stack` | `int *` |  |  |
| `clip_depth` | `int *` |  |  |
| `L` | `rc_layout *` |  |  |

*Calls:* [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`find_bg_image`](gui.bui_shared.h.md#find_bg_image), [`now_ms`](gui.bui_shared.h.md#now_ms), [`ov_box_clips`](gui.bui_shared.h.md#ov_box_clips), [`ov_reconcile`](gui.bui_shared.h.md#ov_reconcile), [`paint_box_decoration`](gui.bui_shared.h.md#paint_box_decoration), [`box_forms_stacking_context`](#box_forms_stacking_context), [`bui_paint_backdrop_blur`](#bui_paint_backdrop_blur), [`bui_pop_group_composite`](#bui_pop_group_composite), [`paint_oof_sub`](#paint_oof_sub), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`paint_owned_negz`](#paint_owned_negz)

---

<a id="box"></a>

### `box`

`function` | [gui/bui_stack.c:1309](../../gui/bui_stack.c#L1309)

```c
* content belongs to that box (painted by its own positioned entry). */ if (sub == NULL)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `entry` | `painted by its own positioned` |  |  |

**Returns:** `* content belongs to that`

*Calls:* [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`content_font`](gui.bui_shared.h.md#content_font), [`control_font`](gui.bui_shared.h.md#control_font), [`control_pad`](gui.bui_shared.h.md#control_pad), [`draw_input_row`](gui.bui_shared.h.md#draw_input_row), [`image_display_size`](gui.bui_shared.h.md#image_display_size), [`paint_content_row`](gui.bui_shared.h.md#paint_content_row), [`paint_image_row`](gui.bui_shared.h.md#paint_image_row)

---

<a id="paint_owned_negz"></a>

### `paint_owned_negz`

`function` | [gui/bui_stack.c:1416](../../gui/bui_stack.c#L1416)

```c
void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin, double content_top, double content_h, double page_w, int owner)
```

Paints the negative-z positioned boxes owned by stacking-context box `owner`, right after that box's own decoration and before its in-flow descendants (see negz_owner_box).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `content_top` | `double` |  |  |
| `content_h` | `double` |  |  |
| `page_w` | `double` |  |  |
| `owner` | `int` |  |  |

*Calls:* [`negz_owner_box`](gui.bui_shared.h.md#negz_owner_box), [`paint_positioned_one`](#paint_positioned_one)

---

<a id="paint_nested_children"></a>

### `paint_nested_children`

`function` | [gui/bui_stack.c:1432](../../gui/bui_stack.c#L1432)

```c
void paint_nested_children(cairo_t *cr, browser_window *w, const rc_layout *L, int parent_id, double left, double origin, double content_w, double content_top, double content_h, char *box_done, char *row_done)
```

R6: recursively paints child boxes of `parent_id` that form stacking contexts, inside the parent's already-open cairo group.

Non-SC children are painted flat. Marks children in box_done.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `parent_id` | `int` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `content_w` | `double` |  |  |
| `content_top` | `double` |  |  |
| `content_h` | `double` |  |  |
| `box_done` | `char *` |  |  |
| `row_done` | `char *` |  |  |

*Calls:* [`box_ink_reach`](gui.bui_shared.h.md#box_ink_reach), [`box_forms_stacking_context`](#box_forms_stacking_context), [`bui_paint_backdrop_blur`](#bui_paint_backdrop_blur), [`paint_box_and_direct_rows`](#paint_box_and_direct_rows)

---

<a id="bui_pop_group_composite"></a>

### `bui_pop_group_composite`

`function` | [gui/bui_stack.c:1455](../../gui/bui_stack.c#L1455)

```c
bui_pop_group_composite(cr, cdef, now_ms() - w->page_load_mono_ms, &L->boxes[j], left, origin, ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `page_load_mono_ms` | `now_ms() - w->` |  |  |
| `j` | `&L->boxes[ ]` |  |  |
| `...` |  |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms), [`bui_pop_group_composite`](#bui_pop_group_composite)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_stack.c:6](../../gui/bui_stack.c#L6)

```c
#define _GNU_SOURCE
```

---

<a id="h2r"></a>

### `H2R`

`macro` | [gui/bui_stack.c:680](../../gui/bui_stack.c#L680)

```c
#define H2R(p,q,t)
```

*Called by:* [`bui_pop_group_composite`](#bui_pop_group_composite)

---
