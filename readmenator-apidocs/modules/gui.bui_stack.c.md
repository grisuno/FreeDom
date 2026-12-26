# `gui/bui_stack.c`

> Source: [gui/bui_stack.c:1](../../gui/bui_stack.c#L1) | language `c` | coverage 37.5% | [API index](../index.md)

## Contents

- **Functions:** [`ov_box_bounds`](#ov_box_bounds), [`rows`](#rows), [`fragment`](#fragment), [`ov_reconcile`](#ov_reconcile), [`ov_reconcile_box`](#ov_reconcile_box), [`box_forms_stacking_context`](#box_forms_stacking_context), [`bui_paint_backdrop_blur`](#bui_paint_backdrop_blur), [`bui_pop_group_composite`](#bui_pop_group_composite), [`corner`](#corner), [`made`](#made), [`the`](#the), [`limits`](#limits), [`fill`](#fill), [`paint_box_and_direct_rows`](#paint_box_and_direct_rows), [`box_transform_matrix`](#box_transform_matrix), [`bui_group_end`](#bui_group_end), [`compositing`](#compositing), [`behind_count`](#behind_count), [`pinned_dy_at`](#pinned_dy_at), [`box_within`](#box_within), [`frag_in_pass`](#frag_in_pass), [`row_in_pass`](#row_in_pass), [`paint_oof_sub`](#paint_oof_sub), [`paint_positioned_one`](#paint_positioned_one), [`box`](#box), [`paint_owned_negz`](#paint_owned_negz), [`paint_nested_children`](#paint_nested_children), [`bui_group_end`](#bui_group_end)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`CLIP_BY_PATH`](#clip_by_path), [`H2R`](#h2r)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_stack_c__bui_pop_group_composite(["bui_pop_group_composite"])
    n_gui_bui_stack_c__H2R(["H2R"])
    n_gui_bui_stack_c__box_transform_matrix(["box_transform_matrix"])
    n_gui_bui_stack_c__ov_box_bounds(["ov_box_bounds"])
    n_gui_bui_stack_c__limits(["limits"])
    n_gui_bui_stack_c__box_forms_stacking_context(["box_forms_stacking_context"])
    n_gui_bui_stack_c__bui_group_end(["bui_group_end"])
    n_gui_bui_stack_c__bui_paint_backdrop_blur(["bui_paint_backdrop_blur"])
    n_gui_bui_stack_c__paint_box_and_direct_rows(["paint_box_and_direct_rows"])
    n_gui_bui_stack_c__ov_reconcile(["ov_reconcile"])
    n_gui_bui_stack_c__paint_owned_negz(["paint_owned_negz"])
    n_gui_bui_stack_c__frag_in_pass(["frag_in_pass"])
    n_gui_bui_stack_c__box_within(["box_within"])
    n_gui_bui_stack_c__row_in_pass(["row_in_pass"])
    n_gui_bui_stack_c__paint_oof_sub(["paint_oof_sub"])
    n_gui_bui_stack_c__ov_reconcile_box(["ov_reconcile_box"])
    n_gui_bui_stack_c__behind_count(["behind_count"])
    n_gui_bui_stack_c__paint_positioned_one(["paint_positioned_one"])
    n_gui_bui_stack_c__paint_nested_children(["paint_nested_children"])
    n_gui_bui_stack_c__bui_pop_group_composite --> n_gui_bui_stack_c__H2R
    n_gui_bui_stack_c__bui_pop_group_composite --> n_gui_bui_stack_c__box_transform_matrix
    n_gui_bui_stack_c__bui_pop_group_composite --> n_gui_bui_stack_c__ov_box_bounds
    n_gui_bui_stack_c__limits --> n_gui_bui_stack_c__box_forms_stacking_context
    n_gui_bui_stack_c__limits --> n_gui_bui_stack_c__box_transform_matrix
    n_gui_bui_stack_c__limits --> n_gui_bui_stack_c__bui_group_end
    n_gui_bui_stack_c__limits --> n_gui_bui_stack_c__bui_paint_backdrop_blur
    n_gui_bui_stack_c__paint_box_and_direct_rows --> n_gui_bui_stack_c__box_forms_stacking_context
    n_gui_bui_stack_c__paint_box_and_direct_rows --> n_gui_bui_stack_c__ov_box_bounds
    n_gui_bui_stack_c__paint_box_and_direct_rows --> n_gui_bui_stack_c__ov_reconcile
    n_gui_bui_stack_c__paint_box_and_direct_rows --> n_gui_bui_stack_c__paint_owned_negz
    n_gui_bui_stack_c__frag_in_pass --> n_gui_bui_stack_c__box_within
    n_gui_bui_stack_c__row_in_pass --> n_gui_bui_stack_c__frag_in_pass
    n_gui_bui_stack_c__paint_oof_sub --> n_gui_bui_stack_c__box_within
    n_gui_bui_stack_c__paint_oof_sub --> n_gui_bui_stack_c__ov_reconcile
    n_gui_bui_stack_c__paint_oof_sub --> n_gui_bui_stack_c__ov_reconcile_box
    n_gui_bui_stack_c__paint_oof_sub --> n_gui_bui_stack_c__paint_box_and_direct_rows
    n_gui_bui_stack_c__paint_oof_sub --> n_gui_bui_stack_c__row_in_pass
    n_gui_bui_stack_c__paint_owned_negz --> n_gui_bui_stack_c__behind_count
    n_gui_bui_stack_c__paint_owned_negz --> n_gui_bui_stack_c__paint_positioned_one
    n_gui_bui_stack_c__paint_nested_children --> n_gui_bui_stack_c__box_forms_stacking_context
    n_gui_bui_stack_c__paint_nested_children --> n_gui_bui_stack_c__bui_paint_backdrop_blur
    n_gui_bui_stack_c__paint_nested_children --> n_gui_bui_stack_c__ov_reconcile_box
    n_gui_bui_stack_c__paint_nested_children --> n_gui_bui_stack_c__paint_box_and_direct_rows
```

## Functions

<a id="ov_box_bounds"></a>

### `ov_box_bounds`

`function` | [gui/bui_stack.c:19](../../gui/bui_stack.c#L19)

```c
int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out)
```

Fills *out (x/top/w/h only) with the UNION of every rc_box fragment carrying block_id bid, returning 1 if any exists.

A box is split into several rc_boxes whenever its content spans more than one layout band -- a float column, or a page-level `body{overflow:hidden}`/`overflow-x:hidden` wrapper whose flow crosses the header into the results. Clipping overflow:hidden to the FIRST fragment alone clamped the clip to that first band and hid everything below it (DuckDuckGo results, any site that puts overflow:hidden on a top-level wrapper). The clip must be the box's FULL border box.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `L` | `rc_layout *` |  |  |
| `bid` | `int` |  |  |
| `out` | `rc_box *` |  |  |

**Returns:** `int`

*Called by:* [`bui_pop_group_composite`](#bui_pop_group_composite), [`paint_box_and_direct_rows`](#paint_box_and_direct_rows)

---

<a id="rows"></a>

### `rows`

`function` | [gui/bui_stack.c:93](../../gui/bui_stack.c#L93)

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

`function` | [gui/bui_stack.c:94](../../gui/bui_stack.c#L94)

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

<a id="ov_reconcile"></a>

### `ov_reconcile`

`function` | [gui/bui_stack.c:230](../../gui/bui_stack.c#L230)

```c
void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int block_id, int stop, const rc_layout *L, double origin, double left)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `clip_stack` | `int *` |  |  |
| `clip_depth` | `int *` |  |  |
| `w` | `browser_window *` |  |  |
| `block_id` | `int` |  |  |
| `stop` | `int` |  |  |
| `L` | `rc_layout *` |  |  |
| `origin` | `double` |  |  |
| `left` | `double` |  |  |

*Called by:* [`paint_box_and_direct_rows`](#paint_box_and_direct_rows), [`paint_oof_sub`](#paint_oof_sub)

---

<a id="ov_reconcile_box"></a>

### `ov_reconcile_box`

`function` | [gui/bui_stack.c:235](../../gui/bui_stack.c#L235)

```c
void ov_reconcile_box(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int block_id, int stop, const rc_layout *L, double origin, double left)
```

The same for the decoration of box block_id: its own clip-path counts, its overflow does not.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `clip_stack` | `int *` |  |  |
| `clip_depth` | `int *` |  |  |
| `w` | `browser_window *` |  |  |
| `block_id` | `int` |  |  |
| `stop` | `int` |  |  |
| `L` | `rc_layout *` |  |  |
| `origin` | `double` |  |  |
| `left` | `double` |  |  |

> **Inherited:** Documentation from [`ov_reconcile_box`](#ov_reconcile_box) (gui/bui_shared.h:831).

*Called by:* [`paint_nested_children`](#paint_nested_children), [`paint_oof_sub`](#paint_oof_sub)

---

<a id="box_forms_stacking_context"></a>

### `box_forms_stacking_context`

`function` | [gui/bui_stack.c:245](../../gui/bui_stack.c#L245)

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

*Called by:* [`limits`](#limits), [`paint_box_and_direct_rows`](#paint_box_and_direct_rows), [`paint_nested_children`](#paint_nested_children)

---

<a id="bui_paint_backdrop_blur"></a>

### `bui_paint_backdrop_blur`

`function` | [gui/bui_stack.c:339](../../gui/bui_stack.c#L339)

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

*Called by:* [`limits`](#limits), [`paint_nested_children`](#paint_nested_children)

---

<a id="bui_pop_group_composite"></a>

### `bui_pop_group_composite`

`function` | [gui/bui_stack.c:540](../../gui/bui_stack.c#L540)

```c
void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, const rc_box *mbx, double mox, double moy, const bui_mask_ctx *mc)
```

Composites the currently-pushed group back onto cr using def's opacity/mix-blend (the group must already be open via cairo_push_group).

Restores CAIRO_OPERATOR_OVER afterwards so callers never leak a non-default operator into later paint calls.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `def` | `pv_box_def *` |  |  |
| `mbx` | `rc_box *` |  |  |
| `mox` | `double` |  |  |
| `moy` | `double` |  |  |
| `mc` | `bui_mask_ctx *` |  |  |

*Calls:* [`box_alpha_now`](gui.bui_shared.h.md#box_alpha_now), [`flow_matrix`](gui.bui_shared.h.md#flow_matrix), [`H2R`](#h2r), [`box_transform_matrix`](#box_transform_matrix), [`ov_box_bounds`](#ov_box_bounds), [`rgb_from_packed`](gui.bui_theme.c.md#rgb_from_packed)

---

<a id="corner"></a>

### `corner`

`function` | [gui/bui_stack.c:572](../../gui/bui_stack.c#L572)

```c
* the shift a filtered box came out displaced by that corner (the window's toolbar). */ cairo_translate(fcr, -x1, -y1);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `toolbar` | `the window's` |  |  |

**Returns:** `* the shift a filtered box came out displaced by that`

---

<a id="made"></a>

### `made`

`function` | [gui/bui_stack.c:608](../../gui/bui_stack.c#L608)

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

`function` | [gui/bui_stack.c:712](../../gui/bui_stack.c#L712)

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

`function` | [gui/bui_stack.c:772](../../gui/bui_stack.c#L772)

```c
* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box * grouped this w...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `hidden` | `no overflow:` |  |  |
| `index` | `no negative z-` |  |  |

**Returns:** `* documents narrower v1`

*Calls:* [`bui_group_begin`](gui.bui_shared.h.md#bui_group_begin), [`find_bg_image`](gui.bui_shared.h.md#find_bg_image), [`motion_background`](gui.bui_shared.h.md#motion_background), [`paint_box_decoration`](gui.bui_shared.h.md#paint_box_decoration), [`paint_box_decoration_grouped`](gui.bui_shared.h.md#paint_box_decoration_grouped), [`box_forms_stacking_context`](#box_forms_stacking_context), [`box_transform_matrix`](#box_transform_matrix), [`bui_group_end`](#bui_group_end), [`bui_paint_backdrop_blur`](#bui_paint_backdrop_blur)

---

<a id="fill"></a>

### `fill`

`function` | [gui/bui_stack.c:814](../../gui/bui_stack.c#L814)

```c
* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in the caller's separate row pass -- * left ungrouped, it shows as a solid, un-faded re
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `branch` | `paint_content_row's r->bg_rgb` |  |  |

**Returns:** `*`

---

<a id="paint_box_and_direct_rows"></a>

### `paint_box_and_direct_rows`

`function` | [gui/bui_stack.c:825](../../gui/bui_stack.c#L825)

```c
void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_box *bx, double left, double origin, double content_w, double page_w, double content_top, double content_h, int stop, char *row_done)
```

Paints one IN-FLOW box's decoration AND every row that belongs directly to it (blk->block_id match), together, when the box forms a stacking context -- so a translucent/blended box's background and its text row(s) fade or blend as ONE coherent unit.

Grouping decoration alone is not enough: a row's own background fill (paint_content_row's r->bg_rgb branch) cascades the SAME author background-color as the box, but paints in the caller's separate row pass -- left ungrouped, it shows as a solid, un-faded rectangle sitting on top of an otherwise-correctly-translucent box, which looks more broken than doing nothing. Consumed rows are marked in row_done (indexed like L->rows) so the caller's row loop skips them. Glyph color still uses the pre-existing pv_run.opacity/set_rgb_alpha path (untouched, already correct); this only adds the row BACKGROUND and the box's own decoration to the group. A box that opens no group paints its decoration only, and its rows stay in the normal row loop. Does not recurse into nested child boxes/their rows -- a full nested layer tree is out of scope, see spec/compositor.md.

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
| `stop` | `int` |  |  |
| `row_done` | `char *` |  |  |

*Calls:* [`bui_group_begin`](gui.bui_shared.h.md#bui_group_begin), [`cull_band`](gui.bui_shared.h.md#cull_band), [`find_bg_image`](gui.bui_shared.h.md#find_bg_image), [`flow_matrix`](gui.bui_shared.h.md#flow_matrix), [`iscroll_out_of_view`](gui.bui_shared.h.md#iscroll_out_of_view), [`motion_background`](gui.bui_shared.h.md#motion_background), [`ov_box_clips`](gui.bui_shared.h.md#ov_box_clips), [`paint_box_decoration`](gui.bui_shared.h.md#paint_box_decoration), [`paint_content_row`](gui.bui_shared.h.md#paint_content_row), [`row_owner_block_id`](gui.bui_shared.h.md#row_owner_block_id), [`box_forms_stacking_context`](#box_forms_stacking_context), [`ov_box_bounds`](#ov_box_bounds) and 2 more

*Called by:* [`paint_nested_children`](#paint_nested_children), [`paint_oof_sub`](#paint_oof_sub)

---

<a id="box_transform_matrix"></a>

### `box_transform_matrix`

`function` | [gui/bui_stack.c:850](../../gui/bui_stack.c#L850)

```c
&& box_transform_matrix(def, left + bx->x, origin + bx->top, bx->w, bx->h, &m);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `left + bx->` |  |  |
| `top` | `origin + bx->` |  |  |
| `w` | `bx->` |  |  |
| `h` | `bx->` |  |  |
| `m` |  |  |  |

**Returns:** `&&`

*Called by:* [`bui_pop_group_composite`](#bui_pop_group_composite), [`limits`](#limits)

---

<a id="bui_group_end"></a>

### `bui_group_end`

`function` | [gui/bui_stack.c:912](../../gui/bui_stack.c#L912)

```c
bui_group_end(cr, w, group, bx, left, origin, &(bui_mask_ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bui_mask_ctx` |  |  |  |

*Called by:* [`bui_group_end`](#bui_group_end), [`limits`](#limits)

---

<a id="compositing"></a>

### `compositing`

`function` | [gui/bui_stack.c:928](../../gui/bui_stack.c#L928)

```c
* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context: opacity<1, mix-blend != normal, isolation:isolate, * transform != none, or the posit
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `increments` | `M1.1 3-4` |  |  |

**Returns:** `a box that forms a CSS stacking context * (box_forms_stacking_context: opacity<1, mix-blend !`

---

<a id="behind_count"></a>

### `behind_count`

`function` | [gui/bui_stack.c:964](../../gui/bui_stack.c#L964)

```c
size_t behind_count(const browser_window *w, const rc_layout *L)
```

Positioned boxes painted before the flow (bt_behind_count): the first ones of the list.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`behind_count`](#behind_count) (gui/bui_shared.h:882).

*Called by:* [`paint_owned_negz`](#paint_owned_negz)

---

<a id="pinned_dy_at"></a>

### `pinned_dy_at`

`function` | [gui/bui_stack.c:975](../../gui/bui_stack.c#L975)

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

`function` | [gui/bui_stack.c:1000](../../gui/bui_stack.c#L1000)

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

*Called by:* [`frag_in_pass`](#frag_in_pass), [`paint_oof_sub`](#paint_oof_sub)

---

<a id="frag_in_pass"></a>

### `frag_in_pass`

`function` | [gui/bui_stack.c:1017](../../gui/bui_stack.c#L1017)

```c
int frag_in_pass(const browser_window *w, const rc_layout *L, const rc_frag *f)
```

Whether fragment f (any of line r) belongs to the pass that is painting L (browser_window.frag_pass).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `f` | `rc_frag *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`frag_in_pass`](#frag_in_pass) (gui/bui_shared.h:893).

*Calls:* [`defer_wants`](gui.bui_shared.h.md#defer_wants), [`box_within`](#box_within)

*Called by:* [`row_in_pass`](#row_in_pass)

---

<a id="row_in_pass"></a>

### `row_in_pass`

`function` | [gui/bui_stack.c:1024](../../gui/bui_stack.c#L1024)

```c
int row_in_pass(const browser_window *w, const rc_layout *L, const rc_row *r)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `r` | `rc_row *` |  |  |

**Returns:** `int`

*Calls:* [`frag_in_pass`](#frag_in_pass)

*Called by:* [`paint_oof_sub`](#paint_oof_sub)

---

<a id="paint_oof_sub"></a>

### `paint_oof_sub`

`function` | [gui/bui_stack.c:1047](../../gui/bui_stack.c#L1047)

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

*Calls:* [`flow_group_close`](gui.bui_shared.h.md#flow_group_close), [`flow_group_open`](gui.bui_shared.h.md#flow_group_open), [`flow_root_open`](gui.bui_shared.h.md#flow_root_open), [`flow_row_close`](gui.bui_shared.h.md#flow_row_close), [`flow_row_open`](gui.bui_shared.h.md#flow_row_open), [`flow_span_shown`](gui.bui_shared.h.md#flow_span_shown), [`iscroll_out_of_view`](gui.bui_shared.h.md#iscroll_out_of_view), [`paint_content_row_ex`](gui.bui_shared.h.md#paint_content_row_ex), [`row_owner_block_id`](gui.bui_shared.h.md#row_owner_block_id), [`box_within`](#box_within), [`ov_reconcile`](#ov_reconcile), [`ov_reconcile_box`](#ov_reconcile_box) and 2 more

---

<a id="paint_positioned_one"></a>

### `paint_positioned_one`

`function` | [gui/bui_stack.c:1122](../../gui/bui_stack.c#L1122)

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

*Calls:* [`cull_band`](gui.bui_shared.h.md#cull_band), [`flow_group_close`](gui.bui_shared.h.md#flow_group_close), [`flow_group_open`](gui.bui_shared.h.md#flow_group_open), [`flow_matrix`](gui.bui_shared.h.md#flow_matrix), [`negz_owner_box`](gui.bui_shared.h.md#negz_owner_box)

*Called by:* [`paint_owned_negz`](#paint_owned_negz)

---

<a id="box"></a>

### `box`

`function` | [gui/bui_stack.c:1300](../../gui/bui_stack.c#L1300)

```c
* content belongs to that box (painted by its own positioned entry). */ if (sub == NULL)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `entry` | `painted by its own positioned` |  |  |

**Returns:** `* content belongs to that`

*Calls:* [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`content_font`](gui.bui_shared.h.md#content_font), [`control_font`](gui.bui_shared.h.md#control_font), [`control_pad`](gui.bui_shared.h.md#control_pad), [`draw_input_row`](gui.bui_shared.h.md#draw_input_row), [`image_display_size`](gui.bui_shared.h.md#image_display_size), [`paint_content_row`](gui.bui_shared.h.md#paint_content_row), [`paint_image_row`](gui.bui_shared.h.md#paint_image_row), [`paint_video_row`](gui.bui_shared.h.md#paint_video_row), [`video_display_size`](gui.bui_shared.h.md#video_display_size)

---

<a id="paint_owned_negz"></a>

### `paint_owned_negz`

`function` | [gui/bui_stack.c:1417](../../gui/bui_stack.c#L1417)

```c
void paint_owned_negz(cairo_t *cr, browser_window *w, const rc_layout *L, double left, double origin, double content_top, double content_h, double page_w, int owner)
```

Paints the negative-z positioned boxes owned by stacking-context box [`owner`](src.shims.top_layer.js.md#owner), right after that box's own decoration and before its in-flow descendants (see negz_owner_box).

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

*Calls:* [`negz_owner_box`](gui.bui_shared.h.md#negz_owner_box), [`behind_count`](#behind_count), [`paint_positioned_one`](#paint_positioned_one)

*Called by:* [`paint_box_and_direct_rows`](#paint_box_and_direct_rows)

---

<a id="paint_nested_children"></a>

### `paint_nested_children`

`function` | [gui/bui_stack.c:1434](../../gui/bui_stack.c#L1434)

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

*Calls:* [`box_ink_reach`](gui.bui_shared.h.md#box_ink_reach), [`bui_group_begin`](gui.bui_shared.h.md#bui_group_begin), [`flow_span_shown`](gui.bui_shared.h.md#flow_span_shown), [`box_forms_stacking_context`](#box_forms_stacking_context), [`bui_paint_backdrop_blur`](#bui_paint_backdrop_blur), [`ov_reconcile_box`](#ov_reconcile_box), [`paint_box_and_direct_rows`](#paint_box_and_direct_rows)

---

<a id="bui_group_end"></a>

### `bui_group_end`

`function` | [gui/bui_stack.c:1459](../../gui/bui_stack.c#L1459)

```c
bui_group_end(cr, w, group, &L->boxes[j], left, origin, &(bui_mask_ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `j` | `&L->boxes[ ]` |  |  |
| `bui_mask_ctx` |  |  |  |

*Calls:* [`bui_group_end`](#bui_group_end)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_stack.c:6](../../gui/bui_stack.c#L6)

```c
#define _GNU_SOURCE
```

---

<a id="clip_by_path"></a>

### `CLIP_BY_PATH`

`macro` | [gui/bui_stack.c:149](../../gui/bui_stack.c#L149)

```c
#define CLIP_BY_PATH
```

---

<a id="h2r"></a>

### `H2R`

`macro` | [gui/bui_stack.c:664](../../gui/bui_stack.c#L664)

```c
#define H2R(p,q,t)
```

*Called by:* [`bui_pop_group_composite`](#bui_pop_group_composite)

---
