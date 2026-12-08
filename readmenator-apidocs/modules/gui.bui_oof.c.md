# `gui/bui_oof.c`

> Source: [gui/bui_oof.c:1](../../gui/bui_oof.c#L1) | language `c` | coverage 4.3% | [API index](../index.md)

## Contents

- **Functions:** [`subtrees`](#subtrees), [`oof_static_xy`](#oof_static_xy), [`band_common_box`](#band_common_box), [`context`](#context), [`row`](#row), [`beside`](#beside), [`width`](#width), [`x`](#x), [`layout_float_band`](#layout_float_band), [`flow`](#flow), [`it`](#it), [`yet`](#yet), [`layout_doc`](#layout_doc), [`chain`](#chain), [`first`](#first), [`anchor`](#anchor), [`key`](#key), [`inline`](#inline), [`have`](#have), [`standalone`](#standalone), [`line`](#line)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_oof_c__layout_float_band(["layout_float_band"])
    n_gui_bui_oof_c__oof_static_xy(["oof_static_xy"])
    n_gui_bui_oof_c__width(["width"])
    n_gui_bui_oof_c__layout_doc(["layout_doc"])
    n_gui_bui_oof_c__band_common_box(["band_common_box"])
    n_gui_bui_oof_c__chain(["chain"])
    n_gui_bui_shared_h__rc_box_context["bui_shared.rc_box_context"]
    n_gui_bui_shared_h__block_leaves_flow["bui_shared.block_leaves_flow"]
    n_gui_bui_shared_h__block_margins["bui_shared.block_margins"]
    n_gui_bui_shared_h__box_edge_px["bui_shared.box_edge_px"]
    n_gui_bui_shared_h__box_pad_px["bui_shared.box_pad_px"]
    n_gui_bui_shared_h__close_all_boxes["bui_shared.close_all_boxes"]
    n_gui_bui_shared_h__container_box_of["bui_shared.container_box_of"]
    n_gui_bui_shared_h__float_item_stop["bui_shared.float_item_stop"]
    n_gui_bui_shared_h__flow_nested_block["bui_shared.flow_nested_block"]
    n_gui_bui_shared_h__flow_text_block["bui_shared.flow_text_block"]
    n_gui_bui_shared_h__flush_line["bui_shared.flush_line"]
    n_gui_bui_shared_h__layout_container["bui_shared.layout_container"]
    n_gui_bui_shared_h__leave_inline_box["bui_shared.leave_inline_box"]
    n_gui_bui_shared_h__nested_stop["bui_shared.nested_stop"]
    n_gui_bui_shared_h__reconcile_boxes_below["bui_shared.reconcile_boxes_below"]
    n_gui_bui_shared_h__root_cont_in["bui_shared.root_cont_in"]
    n_gui_bui_shared_h__run_width_cap["bui_shared.run_width_cap"]
    n_gui_bui_oof_c__layout_float_band --> n_gui_bui_oof_c__oof_static_xy
    n_gui_bui_oof_c__layout_float_band --> n_gui_bui_oof_c__width
    n_gui_bui_oof_c__layout_doc --> n_gui_bui_oof_c__band_common_box
    n_gui_bui_oof_c__layout_doc --> n_gui_bui_oof_c__layout_float_band
    n_gui_bui_oof_c__layout_doc --> n_gui_bui_oof_c__oof_static_xy
    n_gui_bui_oof_c__chain --> n_gui_bui_oof_c__oof_static_xy
    n_gui_bui_oof_c__oof_static_xy -.-> n_gui_bui_shared_h__rc_box_context
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__block_leaves_flow
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__block_margins
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__box_edge_px
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__box_pad_px
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__close_all_boxes
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__container_box_of
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__float_item_stop
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__flow_nested_block
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__flow_text_block
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__flush_line
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__layout_container
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__leave_inline_box
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__nested_stop
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__rc_box_context
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__reconcile_boxes_below
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__root_cont_in
    n_gui_bui_oof_c__layout_float_band -.-> n_gui_bui_shared_h__run_width_cap
```

## Functions

<a id="subtrees"></a>

### `subtrees`

`function` | [gui/bui_oof.c:3](../../gui/bui_oof.c#L3)

```c
* float bands and deferred subtrees (spec/float.md, spec/box_engine.md). */ #define _GNU_SOURCE #include "bui_shared.h" static int defer_append(rc_defer *d, int key, int side, int ml, int mlpct, int m
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/float.` |  |  |
| `md` | `spec/box_engine.` |  |  |

**Returns:** `* float bands and deferred`

---

<a id="oof_static_xy"></a>

### `oof_static_xy`

`function` | [gui/bui_oof.c:37](../../gui/bui_oof.c#L37)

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

<a id="band_common_box"></a>

### `band_common_box`

`function` | [gui/bui_oof.c:104](../../gui/bui_oof.c#L104)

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

`function` | [gui/bui_oof.c:163](../../gui/bui_oof.c#L163)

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

`function` | [gui/bui_oof.c:167](../../gui/bui_oof.c#L167)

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

`function` | [gui/bui_oof.c:331](../../gui/bui_oof.c#L331)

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

`function` | [gui/bui_oof.c:542](../../gui/bui_oof.c#L542)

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

`function` | [gui/bui_oof.c:594](../../gui/bui_oof.c#L594)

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

`function` | [gui/bui_oof.c:815](../../gui/bui_oof.c#L815)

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

*Calls:* [`oof_static_xy`](#oof_static_xy), [`width`](#width), [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`block_margins`](gui.bui_shared.h.md#block_margins), [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px), [`close_all_boxes`](gui.bui_shared.h.md#close_all_boxes), [`container_box_of`](gui.bui_shared.h.md#container_box_of), [`float_item_stop`](gui.bui_shared.h.md#float_item_stop), [`flow_nested_block`](gui.bui_shared.h.md#flow_nested_block), [`flow_text_block`](gui.bui_shared.h.md#flow_text_block), [`flush_line`](gui.bui_shared.h.md#flush_line) and 11 more

*Called by:* [`layout_doc`](#layout_doc)

---

<a id="flow"></a>

### `flow`

`function` | [gui/bui_oof.c:1190](../../gui/bui_oof.c#L1190)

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

`function` | [gui/bui_oof.c:1208](../../gui/bui_oof.c#L1208)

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

`function` | [gui/bui_oof.c:1301](../../gui/bui_oof.c#L1301)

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

`function` | [gui/bui_oof.c:1316](../../gui/bui_oof.c#L1316)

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

*Calls:* [`band_common_box`](#band_common_box), [`layout_float_band`](#layout_float_band), [`oof_static_xy`](#oof_static_xy), [`align_inline_boxes`](gui.bui_shared.h.md#align_inline_boxes), [`balanced_wrap_width`](gui.bui_shared.h.md#balanced_wrap_width), [`band_shared_box`](gui.bui_shared.h.md#band_shared_box), [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`block_margins`](gui.bui_shared.h.md#block_margins), [`close_all_boxes`](gui.bui_shared.h.md#close_all_boxes), [`cont_in_view`](gui.bui_shared.h.md#cont_in_view), [`container_box_of`](gui.bui_shared.h.md#container_box_of), [`emit_replaced_row`](gui.bui_shared.h.md#emit_replaced_row) and 18 more

---

<a id="chain"></a>

### `chain`

`function` | [gui/bui_oof.c:1372](../../gui/bui_oof.c#L1372)

```c
* chain (the box that left the normal flow at this pen position);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `position` | `the box that left the normal flow at this pen` |  |  |

**Returns:** `*`

*Calls:* [`oof_static_xy`](#oof_static_xy)

---

<a id="first"></a>

### `first`

`function` | [gui/bui_oof.c:1458](../../gui/bui_oof.c#L1458)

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

`function` | [gui/bui_oof.c:1491](../../gui/bui_oof.c#L1491)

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

`function` | [gui/bui_oof.c:1560](../../gui/bui_oof.c#L1560)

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

`function` `inline` | [gui/bui_oof.c:1562](../../gui/bui_oof.c#L1562)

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

`function` | [gui/bui_oof.c:1597](../../gui/bui_oof.c#L1597)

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

`function` | [gui/bui_oof.c:1618](../../gui/bui_oof.c#L1618)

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

`function` | [gui/bui_oof.c:1647](../../gui/bui_oof.c#L1647)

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
