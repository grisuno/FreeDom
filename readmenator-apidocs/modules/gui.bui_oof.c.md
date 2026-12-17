# `gui/bui_oof.c`

> Source: [gui/bui_oof.c:1](../../gui/bui_oof.c#L1) | language `c` | coverage 15.4% | [API index](../index.md)

## Contents

- **Functions:** [`oof_static_xy`](#oof_static_xy), [`flex_container_of`](#flex_container_of), [`oof_static_note`](#oof_static_note), [`oof_static_shift`](#oof_static_shift), [`band_common_box`](#band_common_box), [`context`](#context), [`row`](#row), [`beside`](#beside), [`width`](#width), [`x`](#x), [`layout_float_band`](#layout_float_band), [`whole`](#whole), [`flow`](#flow), [`it`](#it), [`yet`](#yet), [`layout_doc`](#layout_doc), [`chain`](#chain), [`first`](#first), [`anchor`](#anchor), [`key`](#key), [`inline`](#inline), [`have`](#have), [`standalone`](#standalone), [`line`](#line)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_oof_c__layout_float_band(["layout_float_band"])
    n_gui_bui_oof_c__oof_static_note(["oof_static_note"])
    n_gui_bui_oof_c__oof_static_shift(["oof_static_shift"])
    n_gui_bui_oof_c__oof_static_xy(["oof_static_xy"])
    n_gui_bui_oof_c__width(["width"])
    n_gui_bui_oof_c__layout_doc(["layout_doc"])
    n_gui_bui_oof_c__band_common_box(["band_common_box"])
    n_gui_bui_oof_c__chain(["chain"])
    n_gui_bui_oof_c__flex_container_of(["flex_container_of"])
    n_gui_bui_shared_h__rc_box_context["bui_shared.rc_box_context"]
    n_gui_bui_shared_h__block_leaves_flow["bui_shared.block_leaves_flow"]
    n_gui_bui_shared_h__block_margins["bui_shared.block_margins"]
    n_gui_bui_shared_h__box_edge_px["bui_shared.box_edge_px"]
    n_gui_bui_shared_h__box_pad_px["bui_shared.box_pad_px"]
    n_gui_bui_shared_h__close_all_boxes["bui_shared.close_all_boxes"]
    n_gui_bui_shared_h__container_box_of["bui_shared.container_box_of"]
    n_gui_bui_shared_h__float_in_pulled_column["bui_shared.float_in_pulled_column"]
    n_gui_bui_shared_h__float_item_stop["bui_shared.float_item_stop"]
    n_gui_bui_shared_h__flow_nested_block["bui_shared.flow_nested_block"]
    n_gui_bui_shared_h__flow_text_block["bui_shared.flow_text_block"]
    n_gui_bui_shared_h__flush_line["bui_shared.flush_line"]
    n_gui_bui_shared_h__layout_container["bui_shared.layout_container"]
    n_gui_bui_oof_c__layout_float_band --> n_gui_bui_oof_c__oof_static_note
    n_gui_bui_oof_c__layout_float_band --> n_gui_bui_oof_c__oof_static_shift
    n_gui_bui_oof_c__layout_float_band --> n_gui_bui_oof_c__oof_static_xy
    n_gui_bui_oof_c__layout_float_band --> n_gui_bui_oof_c__width
    n_gui_bui_oof_c__layout_doc --> n_gui_bui_oof_c__band_common_box
    n_gui_bui_oof_c__layout_doc --> n_gui_bui_oof_c__layout_float_band
    n_gui_bui_oof_c__layout_doc --> n_gui_bui_oof_c__oof_static_note
    n_gui_bui_oof_c__layout_doc --> n_gui_bui_oof_c__oof_static_xy
    n_gui_bui_oof_c__chain --> n_gui_bui_oof_c__flex_container_of
    n_gui_bui_oof_c__chain --> n_gui_bui_oof_c__oof_static_note
    n_gui_bui_oof_c__chain --> n_gui_bui_oof_c__oof_static_xy
    n_gui_bui_oof_c__oof_static_xy -.-> n_gui_bui_shared_h__rc_box_context
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__block_leaves_flow
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__block_margins
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__box_edge_px
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__box_pad_px
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__close_all_boxes
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__container_box_of
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__float_in_pulled_column
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__float_item_stop
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__flow_nested_block
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__flow_text_block
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__flush_line
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__layout_container
```

## Functions

<a id="oof_static_xy"></a>

### `oof_static_xy`

`function` | [gui/bui_oof.c:44](../../gui/bui_oof.c#L44)

```c
void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w, const pv_box_def *root, double *x, double *y)
```

Static position of an out-of-flow run met in the flow (CSS 2.1 10.3.7, 10.6.4): where a `position:static` box would have started.

Met on an OPEN line it sits on that line at the pen (an inline-level `display:inline;position:absolute` byline beside its icon); met between lines it sits below the content so far, at the context's left edge.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `content_w` | `double` |  |  |
| `root` | `pv_box_def *` |  |  |
| `x` | `double *` |  |  |
| `y` | `double *` |  |  |

*Calls:* [`rc_box_context`](gui.bui_shared.h.md#rc_box_context)

*Called by:* [`chain`](#chain), [`layout_doc`](#layout_doc), [`layout_float_band`](#layout_float_band)

---

<a id="flex_container_of"></a>

### `flex_container_of`

`function` `const` | [gui/bui_oof.c:77](../../gui/bui_oof.c#L77)

```c
const pv_cont_def *flex_container_of(const rd_doc *doc, int box)
```

The flex container whose own box is [`box`](src.fmp4.c.md#box), or NULL.

An absolute child of one takes its static position as the container's sole item (Flexbox 4.1), placed by docflow once the box is known.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `box` | `int` |  |  |

**Returns:** `pv_cont_def *`

> **Inherited:** Documentation from [`flex_container_of`](#flex_container_of) (gui/bui_shared.h:329).

*Called by:* [`chain`](#chain)

---

<a id="oof_static_note"></a>

### `oof_static_note`

`function` | [gui/bui_oof.c:85](../../gui/bui_oof.c#L85)

```c
void oof_static_note(rc_layout *L, size_t bid, double x, double y)
```

Records the static position of out-of-flow box `bid` (the first one wins).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `bid` | `size_t` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

> **Inherited:** Documentation from [`oof_static_note`](#oof_static_note) (gui/bui_shared.h:326).

*Called by:* [`chain`](#chain), [`layout_doc`](#layout_doc), [`layout_float_band`](#layout_float_band)

---

<a id="oof_static_shift"></a>

### `oof_static_shift`

`function` | [gui/bui_oof.c:93](../../gui/bui_oof.c#L93)

```c
void oof_static_shift(rc_layout *L, size_t from, double dx, double dy)
```

Moves every static position recorded since the log held [`from`](include.smooth_scroll.h.md#from) entries.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `from` | `size_t` |  |  |
| `dx` | `double` |  |  |
| `dy` | `double` |  |  |

> **Inherited:** Documentation from [`oof_static_shift`](#oof_static_shift) (gui/bui_shared.h:331).

*Called by:* [`layout_float_band`](#layout_float_band)

---

<a id="band_common_box"></a>

### `band_common_box`

`function` | [gui/bui_oof.c:145](../../gui/bui_oof.c#L145)

```c
int band_common_box(const rd_doc *doc, size_t start, size_t end)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`layout_doc`](#layout_doc)

---

<a id="context"></a>

### `context`

`function` | [gui/bui_oof.c:204](../../gui/bui_oof.c#L204)

```c
* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document order);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/float.` |  |  |

**Returns:** `* side by side inside the current box`

---

<a id="row"></a>

### `row`

`function` | [gui/bui_oof.c:208](../../gui/bui_oof.c#L208)

```c
* NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each * item's blocks flow into its column (a fresh sub-state, like the flex per-item * pass);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `spec/float.md §7` |  |  |

**Returns:** `* NEW band`

---

<a id="beside"></a>

### `beside`

`function` | [gui/bui_oof.c:372](../../gui/bui_oof.c#L372)

```c
* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They still lay out as columns -- the inline band path * does not nest -- but at the pen.
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `block` | `CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier` |  |  |

**Returns:** `* margin: nothing to pull up`

---

<a id="width"></a>

### `width`

`function` | [gui/bui_oof.c:611](../../gui/bui_oof.c#L611)

```c
* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t = bx_width_cap(bb->float_w, bb->float_w_pct, ctx_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `float` | `` an inline-block icon `width:12px` inside the `` |  |  |

**Returns:** `* box`

*Called by:* [`layout_float_band`](#layout_float_band)

---

<a id="x"></a>

### `x`

`function` | [gui/bui_oof.c:663](../../gui/bui_oof.c#L663)

```c
* reported x is already the BORDER x (the §7c.2 rule);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rule` | `the §7c.2` |  |  |

**Returns:** `* reported`

---

<a id="layout_float_band"></a>

### `layout_float_band`

`function` | [gui/bui_oof.c:878](../../gui/bui_oof.c#L878)

```c
void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double content_w, const rd_doc *doc, size_t start, size_t end, int band_box, int founder_key, int fml, int fmlpct, int fmr, int fmrpct)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `content_w` | `double` |  |  |
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `band_box` | `int` |  |  |
| `founder_key` | `int` |  |  |
| `fml` | `int` |  |  |
| `fmlpct` | `int` |  |  |
| `fmr` | `int` |  |  |
| `fmrpct` | `int` |  |  |

*Calls:* [`oof_static_note`](#oof_static_note), [`oof_static_shift`](#oof_static_shift), [`oof_static_xy`](#oof_static_xy), [`width`](#width), [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`block_margins`](gui.bui_shared.h.md#block_margins), [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px), [`close_all_boxes`](gui.bui_shared.h.md#close_all_boxes), [`container_box_of`](gui.bui_shared.h.md#container_box_of), [`float_in_pulled_column`](gui.bui_shared.h.md#float_in_pulled_column), [`float_item_stop`](gui.bui_shared.h.md#float_item_stop) and 13 more

*Called by:* [`layout_doc`](#layout_doc)

---

<a id="whole"></a>

### `whole`

`function` | [gui/bui_oof.c:1078](../../gui/bui_oof.c#L1078)

```c
* that no longer fits beside them moves down whole (CSS 2.1 9.5.1). */ double room = ctx_w - fmax(0.0, bx_lp_px(fj->float_ml, fj->float_ml_pct, ctx_w)) - fmax(0.0, bx_lp_px(fj->float_mr, fj->float_mr_
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` |  |  |  |

**Returns:** `* that no longer fits beside them moves down`

---

<a id="flow"></a>

### `flow`

`function` | [gui/bui_oof.c:1264](../../gui/bui_oof.c#L1264)

```c
* collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` |  |  |  |

**Returns:** `* collapse their vertical margins as in the main`

---

<a id="it"></a>

### `it`

`function` | [gui/bui_oof.c:1282](../../gui/bui_oof.c#L1282)

```c
* already sized it (see col_founder_set), so it is not a cap again. */ int fills_column = (si.col_founder_set && bk->block_id == si.col_founder_box);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `col_founder_set` | `see` |  |  |

**Returns:** `* already sized`

---

<a id="yet"></a>

### `yet`

`function` | [gui/bui_oof.c:1370](../../gui/bui_oof.c#L1370)

```c
* does not carry yet (WPT flex-abspos-staticpos-*). */ static int runs_share_float(const rd_doc *...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `staticpos` | `WPT flex-abspos- -*` |  |  |

**Returns:** `* does not carry`

*Calls:* [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`empty_atom_outer_w`](gui.bui_shared.h.md#empty_atom_outer_w)

*Called by:* [`UI_MAX_TABS`](gui.bui_window.h.md#ui_max_tabs)

---

<a id="layout_doc"></a>

### `layout_doc`

`function` | [gui/bui_oof.c:1385](../../gui/bui_oof.c#L1385)

```c
void layout_doc(cairo_t *cr, const browser_window *w, double content_w, rc_layout *L)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `content_w` | `double` |  |  |
| `L` | `rc_layout *` |  |  |

*Calls:* [`band_common_box`](#band_common_box), [`layout_float_band`](#layout_float_band), [`oof_static_note`](#oof_static_note), [`oof_static_xy`](#oof_static_xy), [`align_inline_boxes`](gui.bui_shared.h.md#align_inline_boxes), [`balanced_wrap_width`](gui.bui_shared.h.md#balanced_wrap_width), [`band_shared_box`](gui.bui_shared.h.md#band_shared_box), [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`block_margins`](gui.bui_shared.h.md#block_margins), [`box_path_has`](gui.bui_shared.h.md#box_path_has), [`close_all_boxes`](gui.bui_shared.h.md#close_all_boxes), [`close_top_box`](gui.bui_shared.h.md#close_top_box) and 25 more

---

<a id="chain"></a>

### `chain`

`function` | [gui/bui_oof.c:1441](../../gui/bui_oof.c#L1441)

```c
* chain (the box that left the normal flow at this pen position);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `position` | `the box that left the normal flow at this pen` |  |  |

**Returns:** `*`

*Calls:* [`flex_container_of`](#flex_container_of), [`oof_static_note`](#oof_static_note), [`oof_static_xy`](#oof_static_xy)

---

<a id="first"></a>

### `first`

`function` | [gui/bui_oof.c:1535](../../gui/bui_oof.c#L1535)

```c
* flush first (no-op when nothing is deferred). */ /* The open line beside the float is committed where it is BEFORE the * float context ends -- clearing first moved it to the float bottom. */ flush_l
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `deferred` | `no-op when nothing is` |  |  |

**Returns:** `* flush`

---

<a id="anchor"></a>

### `anchor`

`function` | [gui/bui_oof.c:1568](../../gui/bui_oof.c#L1568)

```c
* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is a no-op * for it. Without this a flex header never anchored and pulled * columns te
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `spec/float.md §7 .3` |  |  |

**Returns:** `*`

---

<a id="key"></a>

### `key`

`function` | [gui/bui_oof.c:1637](../../gui/bui_oof.c#L1637)

```c
* founders splits by key (stories, rail, footer nav each take * their column);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `column` | `footer nav each take * their` |  |  |

**Returns:** `* founders splits by`

---

<a id="inline"></a>

### `inline`

`function` `inline` | [gui/bui_oof.c:1639](../../gui/bui_oof.c#L1639)

```c
* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr, "[band] [%zu,%zu) cur=%.1f\n", i, j, s.cur_top);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `fail-open: today's` |  |  |

**Returns:** `* lays out whole`

---

<a id="have"></a>

### `have`

`function` | [gui/bui_oof.c:1674](../../gui/bui_oof.c#L1674)

```c
* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at its own top. */ flush_line(L, &s, th);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `spec/float.md §6 .3` |  |  |

**Returns:** `* as they always`

---

<a id="standalone"></a>

### `standalone`

`function` | [gui/bui_oof.c:1695](../../gui/bui_oof.c#L1695)

```c
* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */ size_t line_mate = replaced_opens_inline_line(doc, i, rd_count(doc));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `R7` | `which would flush that line and give * the element a row of its own --` |  |  |

**Returns:** `* must not be treated as`

---

<a id="line"></a>

### `line`

`function` | [gui/bui_oof.c:1742](../../gui/bui_oof.c#L1742)

```c
* line (a dash at the top, a stray box after the last word). */ atom_first = (abd != NULL && ((abd->display == CSS_DISP_INLINE_BLOCK && (empty_atom_continues_line(doc, i, b->block_id) || text_atom_con
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `top` | `a dash at the` |  |  |
| `word` | `a stray box after the last` |  |  |

**Returns:** `*`

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_oof.c:6](../../gui/bui_oof.c#L6)

```c
#define _GNU_SOURCE
```

---
