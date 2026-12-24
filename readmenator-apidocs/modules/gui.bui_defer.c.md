# `gui/bui_defer.c`

> Source: [gui/bui_defer.c:1](../../gui/bui_defer.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`defer_key_block`](#defer_key_block), [`defer_split`](#defer_split), [`beside`](#beside), [`float_founder_edges`](#float_founder_edges), [`float_content_w`](#float_content_w), [`defer_col_shrink_w`](#defer_col_shrink_w), [`run_width_in_float`](#run_width_in_float), [`defer_flush`](#defer_flush), [`width`](#width), [`x`](#x)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_defer_c__defer_split(["defer_split"])
    n_gui_bui_defer_c__defer_key_block(["defer_key_block"])
    n_gui_bui_defer_c__float_content_w(["float_content_w"])
    n_gui_bui_defer_c__float_founder_edges(["float_founder_edges"])
    n_gui_bui_defer_c__defer_col_shrink_w(["defer_col_shrink_w"])
    n_gui_bui_defer_c__defer_flush(["defer_flush"])
    n_gui_bui_shared_h__block_leaves_flow["bui_shared.block_leaves_flow"]
    n_gui_bui_shared_h__box_edge_px["bui_shared.box_edge_px"]
    n_gui_bui_shared_h__box_pad_px["bui_shared.box_pad_px"]
    n_gui_bui_shared_h__float_declared_w["bui_shared.float_declared_w"]
    n_gui_bui_shared_h__float_group_pref_w["bui_shared.float_group_pref_w"]
    n_gui_bui_layout_h__rc_state_reset["bui_layout.rc_state_reset"]
    n_gui_bui_shared_h__band_common_box["bui_shared.band_common_box"]
    n_gui_bui_shared_h__block_margins["bui_shared.block_margins"]
    n_gui_bui_shared_h__float_founder_box["bui_shared.float_founder_box"]
    n_gui_bui_shared_h__layout_bfc["bui_shared.layout_bfc"]
    n_gui_bui_shared_h__layout_float_band["bui_shared.layout_float_band"]
    n_gui_bui_shared_h__nested_stop["bui_shared.nested_stop"]
    n_gui_bui_shared_h__oof_static_shift["bui_shared.oof_static_shift"]
    n_gui_bui_shared_h__ov_box_clips["bui_shared.ov_box_clips"]
    n_gui_bui_defer_c__defer_split --> n_gui_bui_defer_c__defer_key_block
    n_gui_bui_defer_c__float_content_w --> n_gui_bui_defer_c__float_founder_edges
    n_gui_bui_defer_c__defer_col_shrink_w --> n_gui_bui_defer_c__float_founder_edges
    n_gui_bui_defer_c__defer_flush --> n_gui_bui_defer_c__defer_col_shrink_w
    n_gui_bui_defer_c__defer_flush --> n_gui_bui_defer_c__float_founder_edges
    n_gui_bui_defer_c__defer_split -.-> n_gui_bui_shared_h__block_leaves_flow
    n_gui_bui_defer_c__float_founder_edges -.-> n_gui_bui_shared_h__box_edge_px
    n_gui_bui_defer_c__float_founder_edges -.-> n_gui_bui_shared_h__box_pad_px
    n_gui_bui_defer_c__float_content_w -.-> n_gui_bui_shared_h__float_declared_w
    n_gui_bui_defer_c__defer_col_shrink_w -.-> n_gui_bui_shared_h__block_leaves_flow
    n_gui_bui_defer_c__defer_col_shrink_w -.-> n_gui_bui_shared_h__float_declared_w
    n_gui_bui_defer_c__defer_col_shrink_w -.-> n_gui_bui_shared_h__float_group_pref_w
    n_gui_bui_defer_c__defer_flush -.-> n_gui_bui_layout_h__rc_state_reset
    n_gui_bui_defer_c__defer_flush -.-> n_gui_bui_shared_h__band_common_box
    n_gui_bui_defer_c__defer_flush -.-> n_gui_bui_shared_h__block_leaves_flow
    n_gui_bui_defer_c__defer_flush -.-> n_gui_bui_shared_h__block_margins
    n_gui_bui_defer_c__defer_flush -.-> n_gui_bui_shared_h__float_declared_w
    n_gui_bui_defer_c__defer_flush -.-> n_gui_bui_shared_h__float_founder_box
    n_gui_bui_defer_c__defer_flush -.-> n_gui_bui_shared_h__float_group_pref_w
    n_gui_bui_defer_c__defer_flush -.-> n_gui_bui_shared_h__layout_bfc
    n_gui_bui_defer_c__defer_flush -.-> n_gui_bui_shared_h__layout_float_band
    n_gui_bui_defer_c__defer_flush -.-> n_gui_bui_shared_h__nested_stop
    n_gui_bui_defer_c__defer_flush -.-> n_gui_bui_shared_h__oof_static_shift
    n_gui_bui_defer_c__defer_flush -.-> n_gui_bui_shared_h__ov_box_clips
```

## Functions

<a id="defer_key_block"></a>

### `defer_key_block`

`function` | [gui/bui_defer.c:31](../../gui/bui_defer.c#L31)

```c
int defer_key_block(const rd_block *bk)
```

The defer key of one block: its outermost founder id, else its own id (a single-level float is its own column).

Callers only pass non-OOF blocks of a float band, so float_id >= 0 always holds here.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bk` | `rd_block *` |  |  |

**Returns:** `int`

*Called by:* [`defer_split`](#defer_split)

---

<a id="defer_split"></a>

### `defer_split`

`function` | [gui/bui_defer.c:63](../../gui/bui_defer.c#L63)

```c
int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end, const int *outer, int nouter)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rc_defer *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `outer` | `int *` |  |  |
| `nouter` | `int` |  |  |

**Returns:** `int`

*Calls:* [`defer_key_block`](#defer_key_block), [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow)

---

<a id="beside"></a>

### `beside`

`function` | [gui/bui_defer.c:172](../../gui/bui_defer.c#L172)

```c
* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They still lay out as columns -- the inline band path * does not nest -- but at the pen.
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `block` | `CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier` |  |  |

**Returns:** `* margin: nothing to pull up`

---

<a id="float_founder_edges"></a>

### `float_founder_edges`

`function` | [gui/bui_defer.c:282](../../gui/bui_defer.c#L282)

```c
double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)
```

The border+padding a floated founder's box adds around its content: the shrink-to-fit width is the founder's BORDER box (CSS 2.1 10.3.5), so these sit outside the measured content.

0 when the founder has no box of its own.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `float_box` | `int` |  |  |
| `ctx_w` | `double` |  |  |

**Returns:** `double`

*Calls:* [`box_edge_px`](gui.bui_shared.h.md#box_edge_px), [`box_pad_px`](gui.bui_shared.h.md#box_pad_px)

*Called by:* [`defer_col_shrink_w`](#defer_col_shrink_w), [`defer_flush`](#defer_flush), [`float_content_w`](#float_content_w)

---

<a id="float_content_w"></a>

### `float_content_w`

`function` | [gui/bui_defer.c:303](../../gui/bui_defer.c#L303)

```c
double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w)
```

What a float's own percentages are a share of: its content width, 0 when it declares no width.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `fbox` | `int` |  |  |
| `px` | `int` |  |  |
| `pct` | `int` |  |  |
| `ctx_w` | `double` |  |  |

**Returns:** `double`

*Calls:* [`float_founder_edges`](#float_founder_edges), [`float_declared_w`](gui.bui_shared.h.md#float_declared_w)

---

<a id="defer_col_shrink_w"></a>

### `defer_col_shrink_w`

`function` | [gui/bui_defer.c:324](../../gui/bui_defer.c#L324)

```c
double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const rc_defer_col *dc, double ctx_w)
```

Shrink-to-fit width of an outer float that holds floats (a `ul{float:right}` of `li{float:left}` items, `Login <ul float>`): its edges + its max-content (CSS 2.1 10.3.5), the widest of its lines, where a line is its own content plus the floats beside it.

0 = not known (a `%` width that would resolve against the answer itself, an unknown founder): the caller keeps the full-width column.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `dc` | `rc_defer_col *` |  |  |
| `ctx_w` | `double` |  |  |

**Returns:** `double`

*Calls:* [`float_founder_edges`](#float_founder_edges), [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`float_declared_w`](gui.bui_shared.h.md#float_declared_w), [`float_group_pref_w`](gui.bui_shared.h.md#float_group_pref_w)

*Called by:* [`defer_flush`](#defer_flush)

---

<a id="run_width_in_float"></a>

### `run_width_in_float`

`function` | [gui/bui_defer.c:371](../../gui/bui_defer.c#L371)

```c
int run_width_in_float(const rd_doc *doc, const rd_block *b)
```

Whether the declared width a float's run carries was declared inside the float: the run inherits the nearest one, and the width of a block AROUND the float (`.bar{width:300px}` holding `.x{float:right}`) is its available width, not its own.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |

**Returns:** `int`

---

<a id="defer_flush"></a>

### `defer_flush`

`function` | [gui/bui_defer.c:436](../../gui/bui_defer.c#L436)

```c
void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double content_w, const rd_doc *doc, rc_defer *d)
```

Places every deferred column: each lays its inner bands (reused, not forked) at the column's border width, stacked in document order, then shifts into place beside the earlier content at the anchor.

Sibling columns share ONE synthetic pack row with a full-width proxy standing in for the earlier content: a zero-outer rail fits on the proxy row beside a full-width article, while a column that wraps to a later pack row stacks below the earlier pack row instead of overlapping it. cur_top becomes the max so page flow never rewinds; each column rect registers as a float exclusion so following content wraps below it. Pack failure falls back to sequential placement (fail-open). Clears the pending map, keeps the placed table; the anchor advances to the new bottom so source-later columns stack, never overlap.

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
| `d` | `rc_defer *` |  |  |

*Calls:* [`defer_col_shrink_w`](#defer_col_shrink_w), [`float_founder_edges`](#float_founder_edges), [`rc_state_reset`](gui.bui_layout.h.md#rc_state_reset), [`band_common_box`](gui.bui_shared.h.md#band_common_box), [`block_leaves_flow`](gui.bui_shared.h.md#block_leaves_flow), [`block_margins`](gui.bui_shared.h.md#block_margins), [`float_declared_w`](gui.bui_shared.h.md#float_declared_w), [`float_founder_box`](gui.bui_shared.h.md#float_founder_box), [`float_group_pref_w`](gui.bui_shared.h.md#float_group_pref_w), [`layout_bfc`](gui.bui_shared.h.md#layout_bfc), [`layout_float_band`](gui.bui_shared.h.md#layout_float_band), [`nested_stop`](gui.bui_shared.h.md#nested_stop) and 7 more

---

<a id="width"></a>

### `width`

`function` | [gui/bui_defer.c:466](../../gui/bui_defer.c#L466)

```c
* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t = float_declared_w(doc, bb->float_box, bb->float_w, bb->float_w_pct, ctx_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `float` | `` an inline-block icon `width:12px` inside the `` |  |  |

**Returns:** `* box`

---

<a id="x"></a>

### `x`

`function` | [gui/bui_defer.c:521](../../gui/bui_defer.c#L521)

```c
* reported x is already the BORDER x (the §7c.2 rule);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rule` | `the §7c.2` |  |  |

**Returns:** `* reported`

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_defer.c:6](../../gui/bui_defer.c#L6)

```c
#define _GNU_SOURCE
```

---
