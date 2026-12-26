# `src/box_tree.c`

> Source: [src/box_tree.c:1](../../src/box_tree.c#L1) | language `c` | coverage 57.7% | [API index](../index.md)

## Contents

- **Structs:** [`sc_chain`](#sc_chain)
- **Type Aliases:** [`len`](#len)
- **Functions:** [`height`](#height), [`bt_layout`](#bt_layout), [`bt_containing_block`](#bt_containing_block), [`block`](#block), [`bt_resolve_positioning`](#bt_resolve_positioning), [`bt_abs_auto_shift`](#bt_abs_auto_shift), [`bt_abs_auto_offset`](#bt_abs_auto_offset), [`bt_position_of`](#bt_position_of), [`bt_resolve_positioning_ex`](#bt_resolve_positioning_ex), [`bt_oof_anchor`](#bt_oof_anchor), [`bt_oof_root`](#bt_oof_root), [`bt_fixed_pinned`](#bt_fixed_pinned), [`bt_box_hidden`](#bt_box_hidden), [`bt_in_subtree`](#bt_in_subtree), [`bt_oof_avail`](#bt_oof_avail), [`bt_fades`](#bt_fades), [`bt_behind_root`](#bt_behind_root), [`bt_behind_count`](#bt_behind_count), [`bt_defer_z`](#bt_defer_z), [`bt_defer_roots`](#bt_defer_roots)
- **Macros:** [`BT_LEN_AUTO`](#bt_len_auto), [`BT_WRAP_EPS`](#bt_wrap_eps), [`BT_SC_DEPTH`](#bt_sc_depth)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class len
    <<type_alias>> len
    class sc_chain
    <<struct>> sc_chain
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_box_tree_c__bt_resolve_positioning(["bt_resolve_positioning"])
    n_src_box_tree_c__bt_resolve_positioning_ex(["bt_resolve_positioning_ex"])
    n_src_box_tree_c__bt_abs_auto_offset(["bt_abs_auto_offset"])
    n_src_box_tree_c__bt_abs_auto_shift(["bt_abs_auto_shift"])
    n_src_box_tree_c__bt_position_of(["bt_position_of"])
    n_src_box_tree_c__bt_containing_block(["bt_containing_block"])
    n_src_box_tree_c__bt_behind_count(["bt_behind_count"])
    n_src_box_tree_c__bt_behind_root(["bt_behind_root"])
    n_src_box_tree_c__bt_defer_roots(["bt_defer_roots"])
    n_src_box_tree_c__bt_fades(["bt_fades"])
    n_src_box_tree_c__bt_oof_root(["bt_oof_root"])
    n_src_box_tree_c__height(["height"])
    n_src_flex_layout_c__fx_auto_margins["flex_layout.fx_auto_margins"]
    n_include_compositor_h__cx_sort["compositor.cx_sort"]
    n_src_compositor_c__cx_box_layer["compositor.cx_box_layer"]
    n_src_box_tree_c__bt_resolve_positioning --> n_src_box_tree_c__bt_resolve_positioning_ex
    n_src_box_tree_c__bt_abs_auto_offset --> n_src_box_tree_c__bt_abs_auto_shift
    n_src_box_tree_c__bt_position_of --> n_src_box_tree_c__bt_containing_block
    n_src_box_tree_c__bt_resolve_positioning_ex --> n_src_box_tree_c__bt_position_of
    n_src_box_tree_c__bt_behind_count --> n_src_box_tree_c__bt_behind_root
    n_src_box_tree_c__bt_defer_roots --> n_src_box_tree_c__bt_fades
    n_src_box_tree_c__bt_defer_roots --> n_src_box_tree_c__bt_oof_root
    n_src_box_tree_c__height -.-> n_src_flex_layout_c__fx_auto_margins
    n_src_box_tree_c__bt_resolve_positioning_ex -.-> n_include_compositor_h__cx_sort
    n_src_box_tree_c__bt_resolve_positioning_ex -.-> n_src_compositor_c__cx_box_layer
```

## Structs

<a id="sc_chain"></a>

### `sc_chain`

`struct` | [src/box_tree.c:731](../../src/box_tree.c#L731)

```c
typedef struct sc_chain
```

---

## Type Aliases

<a id="len"></a>

### `len`

`type_alias` | [src/box_tree.c:730](../../src/box_tree.c#L730)

```c
typedef struct sc_chain { uint16_t len;
```

Stacking-context nesting (CSS 2.1 App E): a positioned box paints inside the context of its nearest positioned ancestor that forms one, so its paint key is the chain of those ancestors' keys (outermost first) followed by its own.

Comparing chains level by level keeps every context's descendants together, right after the context itself and in their own (layer, z, tree order) inside it. A flat (z, tree order) sort painted a z-index:auto pill BELOW the z-index:101 header that contains it.  [`order`](include.perf_trace.h.md#order) arrives flat-sorted; it is re-sorted in place. Ancestors deeper than BT_SC_DEPTH keep their outermost levels. On allocation failure the flat order stays * (fail-open: the old behaviour). define BT_SC_DEPTH 16

---

## Functions

<a id="height"></a>

### `height`

`function` | [src/box_tree.c:77](../../src/box_tree.c#L77)

```c
* exactly that height (Flexbox 9.4 step 15). * * wrap_reverse (node->wrap_reverse): when node->...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `step` | `Flexbox 9.4 15` |  |  |

**Returns:** `* exactly that`

*Calls:* [`fx_auto_margins`](src.flex_layout.c.md#fx_auto_margins)

---

<a id="bt_layout"></a>

### `bt_layout`

`function` | [src/box_tree.c:566](../../src/box_tree.c#L566)

```c
bt_status bt_layout(bt_node *root, double avail_w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` | `bt_node *` |  |  |
| `avail_w` | `double` |  |  |

**Returns:** `bt_status`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="bt_containing_block"></a>

### `bt_containing_block`

`function` | [src/box_tree.c:673](../../src/box_tree.c#L673)

```c
void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y, const double *box_w, const double *box_h, const char *placed, double viewport_w, double viewport_h, double *cb_x, double *cb_y, double *cb_w, double *cb_h)
```

The containing block of box i as the positioning solver resolves it: the viewport for FIXED (and for ABSOLUTE with no positioned ancestor), else the PADDING box of the nearest positioned ancestor (CSS 2.1 10.1) -- climbing to the nearest PLACED ancestor when [`placed`](include.box_tree.h.md#placed) (may be NULL) says it never got a rect.

Any non-absolute box answers the viewport. Pure; out pointers must be non-NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `pv_box_def *` |  |  |
| `nbox` | `size_t` |  |  |
| `i` | `size_t` |  |  |
| `box_x` | `double *` |  |  |
| `box_y` | `double *` |  |  |
| `box_w` | `double *` |  |  |
| `box_h` | `double *` |  |  |
| `placed` | `char *` |  |  |
| `viewport_w` | `double` |  |  |
| `viewport_h` | `double` |  |  |
| `cb_x` | `double *` |  |  |
| `cb_y` | `double *` |  |  |
| `cb_w` | `double *` |  |  |
| `cb_h` | `double *` |  |  |

> **Inherited:** Documentation from [`bt_containing_block`](#bt_containing_block) (include/box_tree.h:320).

*Called by:* [`bt_position_of`](#bt_position_of)

---

<a id="block"></a>

### `block`

`function` | [src/box_tree.c:684](../../src/box_tree.c#L684)

```c
* true block (same flow neighbourhood), strictly better than zeros. NULL * placed keeps lega...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `neighbourhood` | `same flow` |  |  |

**Returns:** `* true`

---

<a id="bt_resolve_positioning"></a>

### `bt_resolve_positioning`

`function` | [src/box_tree.c:708](../../src/box_tree.c#L708)

```c
bt_status bt_resolve_positioning(const pv_box_def *boxes, size_t nbox, const double *box_x, const double *box_y, const double *box_w, const double *box_h, double viewport_w, double viewport_h, bt_positioned *out, size_t out_cap, size_t *out_count)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `pv_box_def *` |  |  |
| `nbox` | `size_t` |  |  |
| `box_x` | `double *` |  |  |
| `box_y` | `double *` |  |  |
| `box_w` | `double *` |  |  |
| `box_h` | `double *` |  |  |
| `viewport_w` | `double` |  |  |
| `viewport_h` | `double` |  |  |
| `out` | `bt_positioned *` |  |  |
| `out_cap` | `size_t` |  |  |
| `out_count` | `size_t *` |  |  |

**Returns:** `bt_status`

*Calls:* [`bt_resolve_positioning_ex`](#bt_resolve_positioning_ex)

---

<a id="bt_abs_auto_shift"></a>

### `bt_abs_auto_shift`

`function` | [src/box_tree.c:831](../../src/box_tree.c#L831)

```c
double bt_abs_auto_shift(double avail, double size, int horizontal)
```

Offset of an absolutely positioned box between two declared insets when BOTH its margins on that axis are auto (CSS 2.1 10.3.7, 10.6.4): half the room left.

Along the inline axis (horizontal) an overflowing box keeps its start edge; along the block axis it overflows both ways.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `avail` | `double` |  |  |
| `size` | `double` |  |  |
| `horizontal` | `int` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`bt_abs_auto_shift`](#bt_abs_auto_shift) (include/box_tree.h:226).

*Called by:* [`bt_abs_auto_offset`](#bt_abs_auto_offset)

---

<a id="bt_abs_auto_offset"></a>

### `bt_abs_auto_offset`

`function` | [src/box_tree.c:836](../../src/box_tree.c#L836)

```c
double bt_abs_auto_offset(double room, int before, int after, int horizontal)
```

The same for the BT_MAUTO_* bits of one axis: the free room goes to the margins that are auto, all of it to a single one. room is what the box and its other margin leave.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `room` | `double` |  |  |
| `before` | `int` |  |  |
| `after` | `int` |  |  |
| `horizontal` | `int` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`bt_abs_auto_offset`](#bt_abs_auto_offset) (include/box_tree.h:229).

*Calls:* [`bt_abs_auto_shift`](#bt_abs_auto_shift)

---

<a id="bt_position_of"></a>

### `bt_position_of`

`function` | [src/box_tree.c:843](../../src/box_tree.c#L843)

```c
int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y, const double *box_w, const double *box_h, const double *static_x, const double *static_y, const char *placed, double viewport_w, double viewport_h, double *out_x, double *out_y)
```

Where box i goes once it is out of (or offset in) the flow: its border-box origin.

0 when it is not positioned. Reads only i's own insets and its containing block.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `pv_box_def *` |  |  |
| `nbox` | `size_t` |  |  |
| `i` | `size_t` |  |  |
| `box_x` | `double *` |  |  |
| `box_y` | `double *` |  |  |
| `box_w` | `double *` |  |  |
| `box_h` | `double *` |  |  |
| `static_x` | `double *` |  |  |
| `static_y` | `double *` |  |  |
| `placed` | `char *` |  |  |
| `viewport_w` | `double` |  |  |
| `viewport_h` | `double` |  |  |
| `out_x` | `double *` |  |  |
| `out_y` | `double *` |  |  |

**Returns:** `int`

*Calls:* [`bt_containing_block`](#bt_containing_block)

*Called by:* [`bt_resolve_positioning_ex`](#bt_resolve_positioning_ex)

---

<a id="bt_resolve_positioning_ex"></a>

### `bt_resolve_positioning_ex`

`function` | [src/box_tree.c:913](../../src/box_tree.c#L913)

```c
bt_status bt_resolve_positioning_ex(const pv_box_def *boxes, size_t nbox, const double *box_x, const double *box_y, const double *box_w, const double *box_h, const double *static_x, const double *static_y, const char *placed, double viewport_w, double viewport_h, bt_positioned *out, size_t out_cap, size_t *out_count)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `pv_box_def *` |  |  |
| `nbox` | `size_t` |  |  |
| `box_x` | `double *` |  |  |
| `box_y` | `double *` |  |  |
| `box_w` | `double *` |  |  |
| `box_h` | `double *` |  |  |
| `static_x` | `double *` |  |  |
| `static_y` | `double *` |  |  |
| `placed` | `char *` |  |  |
| `viewport_w` | `double` |  |  |
| `viewport_h` | `double` |  |  |
| `out` | `bt_positioned *` |  |  |
| `out_cap` | `size_t` |  |  |
| `out_count` | `size_t *` |  |  |

**Returns:** `bt_status`

*Calls:* [`cx_sort`](include.compositor.h.md#cx_sort), [`bt_position_of`](#bt_position_of), [`cx_box_layer`](src.compositor.c.md#cx_box_layer)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_box_tree.c.md#llvmfuzzertestoneinput), [`bt_resolve_positioning`](#bt_resolve_positioning)

---

<a id="bt_oof_anchor"></a>

### `bt_oof_anchor`

`function` | [src/box_tree.c:1012](../../src/box_tree.c#L1012)

```c
int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid)
```

Stage 2d out-of-flow subtree classification (spec/box_engine.md).

Both walk the parent_id chain from `bid` (self first) looking for a box whose position is ABSOLUTE or FIXED: - bt_oof_anchor returns the NEAREST such box: the box a block's content belongs to for out-of-flow measurement and painting (a nested absolute box owns its own content). - bt_oof_root returns the OUTERMOST such box: the box whose static position the flow records when it skips the subtree. Both return -1 (in flow) when the chain has none, and FAIL OPEN to -1 on NULL boxes, out-of-range/negative bid, a dangling link or a parent cycle -- a misclassified hostile chain renders in flow (visible) rather than vanishing. Pure; bounded by nbox links; no allocation.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `pv_box_def *` |  |  |
| `nbox` | `size_t` |  |  |
| `bid` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`bt_oof_anchor`](#bt_oof_anchor) (include/box_tree.h:293).

---

<a id="bt_oof_root"></a>

### `bt_oof_root`

`function` | [src/box_tree.c:1016](../../src/box_tree.c#L1016)

```c
int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `pv_box_def *` |  |  |
| `nbox` | `size_t` |  |  |
| `bid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`bt_defer_roots`](#bt_defer_roots)

---

<a id="bt_fixed_pinned"></a>

### `bt_fixed_pinned`

`function` | [src/box_tree.c:1030](../../src/box_tree.c#L1030)

```c
int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid)
```

Viewport pinning (spec/box_engine.md "Fixed pinned to the viewport"): 1 when box `bid` is position:fixed or lies inside a position:fixed box, AND no box strictly above that fixed box has a transform or a filter (CSS Transforms 1 §2 / Filter Effects 1 §5: such an ancestor becomes the fixed box's containing block, so it scrolls with it -- unless an outer fixed box above the capturing one pins the whole chain).

A pinned box keeps its place in the viewport while the page scrolls, and no overflow clip of an ancestor above its fixed box applies to it. 0 for everything else, and FAILS OPEN to 0 (scrolls with the page: the pre-pinning behaviour, never content that hides) on NULL boxes, an out-of-range bid, a dangling link or a parent cycle. Pure; bounded by nbox links; no allocation.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `pv_box_def *` |  |  |
| `nbox` | `size_t` |  |  |
| `bid` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`bt_fixed_pinned`](#bt_fixed_pinned) (include/box_tree.h:306).

---

<a id="bt_box_hidden"></a>

### `bt_box_hidden`

`function` | [src/box_tree.c:1047](../../src/box_tree.c#L1047)

```c
int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid)
```

Stage 2b visibility gate: 1 when the nearest box from `bid` up the parent_id chain that declares a visibility declares HIDDEN/COLLAPSE.

The property inherits (CSS 2.1 section 11.2): a box declaring `visible` shows inside a hidden one. The walk is bounded by nbox links and fails closed (returns 1, hidden) on NULL boxes, an out-of-range bid, a dangling parent link or a parent cycle -- a hostile box tree can never make it loop or read out of bounds. Pure; no allocation.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `pv_box_def *` |  |  |
| `nbox` | `size_t` |  |  |
| `bid` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`bt_box_hidden`](#bt_box_hidden) (include/box_tree.h:273).

---

<a id="bt_in_subtree"></a>

### `bt_in_subtree`

`function` | [src/box_tree.c:1061](../../src/box_tree.c#L1061)

```c
int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid)
```

1 when box `bid` is `root` or a descendant of it on the parent_id chain, else 0 (ancestors, siblings, out-of-range ids, NULL, a parent cycle).

The walk is bounded by nbox links. An out-of-flow sub-layout owns its anchor's subtree only: any other box a run's container membership dragged in is not the subtree's to paint.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `pv_box_def *` |  |  |
| `nbox` | `size_t` |  |  |
| `root` | `size_t` |  |  |
| `bid` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`bt_in_subtree`](#bt_in_subtree) (include/box_tree.h:279).

---

<a id="bt_oof_avail"></a>

### `bt_oof_avail`

`function` | [src/box_tree.c:1072](../../src/box_tree.c#L1072)

```c
double bt_oof_avail(int a, int a_pct, int b, int b_pct, double cb, int *both)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `int` |  |  |
| `a_pct` | `int` |  |  |
| `b` | `int` |  |  |
| `b_pct` | `int` |  |  |
| `cb` | `double` |  |  |
| `both` | `int *` |  |  |

**Returns:** `double`

*Called by:* [`approximation`](gui.bui_docflow.c.md#approximation)

---

<a id="bt_fades"></a>

### `bt_fades`

`function` | [src/box_tree.c:1080](../../src/box_tree.c#L1080)

```c
int bt_fades(const pv_box_def *boxes, size_t nbox, size_t i)
```

1 when box i holds other boxes and shows them through a declared opacity (0 < opacity < 1), which places it like a positioned box of z-index 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `pv_box_def *` |  |  |
| `nbox` | `size_t` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`bt_fades`](#bt_fades) (include/box_tree.h:364).

*Called by:* [`bt_defer_roots`](#bt_defer_roots)

---

<a id="bt_behind_root"></a>

### `bt_behind_root`

`function` | [src/box_tree.c:1089](../../src/box_tree.c#L1089)

```c
int bt_behind_root(const pv_box_def *boxes, size_t nbox, size_t i)
```

The out-of-flow box of negative z-index that box i paints with: i itself, or the nearest ancestor whose stacking context holds it. -1 = none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `pv_box_def *` |  |  |
| `nbox` | `size_t` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`bt_behind_root`](#bt_behind_root) (include/box_tree.h:356).

*Called by:* [`bt_behind_count`](#bt_behind_count)

---

<a id="bt_behind_count"></a>

### `bt_behind_count`

`function` | [src/box_tree.c:1102](../../src/box_tree.c#L1102)

```c
size_t bt_behind_count(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos)
```

How many of the first boxes of a resolved positioned list paint behind the flow: the negative contexts and, right after each, what they hold (whatever its own z-index).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `pv_box_def *` |  |  |
| `nbox` | `size_t` |  |  |
| `pos` | `bt_positioned *` |  |  |
| `npos` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`bt_behind_count`](#bt_behind_count) (include/box_tree.h:360).

*Calls:* [`bt_behind_root`](#bt_behind_root)

---

<a id="bt_defer_z"></a>

### `bt_defer_z`

`function` | [src/box_tree.c:1108](../../src/box_tree.c#L1108)

```c
int bt_defer_z(const pv_box_def *boxes, size_t nbox, const int *root_of, size_t root)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `pv_box_def *` |  |  |
| `nbox` | `size_t` |  |  |
| `root_of` | `int *` |  |  |
| `root` | `size_t` |  |  |

**Returns:** `int`

---

<a id="bt_defer_roots"></a>

### `bt_defer_roots`

`function` | [src/box_tree.c:1139](../../src/box_tree.c#L1139)

```c
size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos, const char *in_flow, int *root_of, size_t *order_of)
```

CSS 2.1 Appendix E steps 8-9 (spec/box_engine.md, tanda 47): an in-flow position:relative|sticky box S paints its whole subtree in the POSITIONED layer, in tree order with the absolute/fixed boxes of z-index auto/0.

When one of those (an absolute backdrop, say) comes EARLIER in the tree than S, S must paint above it -- but the painter draws all in-flow content first. This names the subtrees the painter has to defer.

[`pos`](fuzz.fuzz_browser.c.md#pos) is the positioned list (out-of-flow boxes), `in_flow[i]` nonzero when box i
was laid out in flow. S is deferred iff it is RELATIVE/STICKY, in flow, and some
non-negative-z out-of-flow P with no out-of-flow ancestor has box_index < S and
z(P) <= z(S) (an unset z counts 0), "earlier" meaning TREE order (a depth-first
walk of the parent links: a child box can hold a lower id than its parent).
order_of (nbox entries, may be NULL) receives that tree order so the painter can
merge roots with the positioned list. root_of[i] (nbox entries, always written) gets
the nearest deferred root that contains box i (self included) or -1: a root nested in another
one stays its own when an out-of-flow box INSIDE the outer root has to paint between them (it is
painted right after that root), and rides with the outer root otherwise. Returns
the number of distinct roots. A box that bt_fades with boxes inside is a root too: its
opacity groups the whole subtree (Color 4 section 3.2), and none of it leaves. Pure; bounded by nbox links per box; NULL or
malformed input fails OPEN: every entry -1, nothing deferred (normal paint).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `boxes` | `pv_box_def *` |  |  |
| `nbox` | `size_t` |  |  |
| `pos` | `bt_positioned *` |  |  |
| `npos` | `size_t` |  |  |
| `in_flow` | `char *` |  |  |
| `root_of` | `int *` |  |  |
| `order_of` | `size_t *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`bt_defer_roots`](#bt_defer_roots) (include/box_tree.h:346).

*Calls:* [`bt_fades`](#bt_fades), [`bt_oof_root`](#bt_oof_root)

---

## Macros

<a id="bt_len_auto"></a>

### `BT_LEN_AUTO`

`macro` | [src/box_tree.c:34](../../src/box_tree.c#L34)

```c
#define BT_LEN_AUTO
```

Inset sentinels.

PV_LEN_UNSET comes from page_view.h (= INT_MIN). CSS_LEN_AUTO is INT_MIN + 1 in css.h; we define it locally to keep box_tree.c free of the css.h dependency (the layout cares about the values, not their name).

---

<a id="bt_wrap_eps"></a>

### `BT_WRAP_EPS`

`macro` | [src/box_tree.c:61](../../src/box_tree.c#L61)

```c
#define BT_WRAP_EPS
```

---

<a id="bt_sc_depth"></a>

### `BT_SC_DEPTH`

`macro` | [src/box_tree.c:729](../../src/box_tree.c#L729)

```c
#define BT_SC_DEPTH
```

Stacking-context nesting (CSS 2.1 App E): a positioned box paints inside the context of its nearest positioned ancestor that forms one, so its paint key is the chain of those ancestors' keys (outermost first) followed by its own.

Comparing chains level by level keeps every context's descendants together, right after the context itself and in their own (layer, z, tree order) inside it. A flat (z, tree order) sort painted a z-index:auto pill BELOW the z-index:101 header that contains it.

[`order`](include.perf_trace.h.md#order) arrives flat-sorted; it is re-sorted in place. Ancestors deeper than
BT_SC_DEPTH keep their outermost levels. On allocation failure the flat order stays
(fail-open: the old behaviour).

---
