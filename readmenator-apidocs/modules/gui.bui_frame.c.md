# `gui/bui_frame.c`

> Source: [gui/bui_frame.c:1](../../gui/bui_frame.c#L1) | language `c` | coverage 37.5% | [API index](../index.md)

## Contents

- **Structs:** [`root_at`](#root_at), [`positioned_pass`](#positioned_pass)
- **Functions:** [`geom_from_layout`](#geom_from_layout), [`paint_positioned_layer`](#paint_positioned_layer), [`context`](#context), [`bui_group_end`](#bui_group_end), [`height`](#height), [`once`](#once), [`gui_prof_now_ms`](#gui_prof_now_ms), [`gui_prof_log`](#gui_prof_log), [`layout_for_frame`](#layout_for_frame), [`layout_cache_free`](#layout_cache_free), [`paint_structured`](#paint_structured)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class root_at
    <<struct>> root_at
    class root_at_z
    <<type_alias>> root_at_z
    class positioned_pass
    <<struct>> positioned_pass
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_frame_c__layout_for_frame(["layout_for_frame"])
    n_gui_bui_frame_c__gui_prof_log(["gui_prof_log"])
    n_gui_bui_frame_c__gui_prof_now_ms(["gui_prof_now_ms"])
    n_gui_bui_frame_c__paint_structured(["paint_structured"])
    n_gui_bui_frame_c__paint_positioned_layer(["paint_positioned_layer"])
    n_gui_bui_frame_c___GNU_SOURCE(["_GNU_SOURCE"])
    n_gui_bui_replaced_c__replaced_edges["bui_replaced.replaced_edges"]
    n_gui_bui_frame_c__geom_from_layout(["geom_from_layout"])
    n_gui_bui_shared_h__flow_matrix["bui_shared.flow_matrix"]
    n_gui_bui_shared_h__positioned_matrix["bui_shared.positioned_matrix"]
    n_gui_bui_shared_h__behind_count["bui_shared.behind_count"]
    n_gui_bui_shared_h__defer_root_of["bui_shared.defer_root_of"]
    n_gui_bui_frame_c__once(["once"])
    n_gui_bui_shared_h__image_ask["bui_shared.image_ask"]
    n_gui_bui_shared_h__iscroll_apply["bui_shared.iscroll_apply"]
    n_gui_bui_shared_h__iscroll_page["bui_shared.iscroll_page"]
    n_gui_bui_shared_h__iscroll_settle["bui_shared.iscroll_settle"]
    n_gui_bui_shared_h__layout_doc["bui_shared.layout_doc"]
    n_gui_bui_shared_h__page_gutter["bui_shared.page_gutter"]
    n_gui_bui_shared_h__position_doc["bui_shared.position_doc"]
    n_gui_bui_shared_h__rc_free["bui_shared.rc_free"]
    n_gui_bui_shared_h__sticky_apply["bui_shared.sticky_apply"]
    n_gui_bui_frame_c__layout_cache_free(["layout_cache_free"])
    n_gui_bui_shared_h__fip_clear_hits["bui_shared.fip_clear_hits"]
    n_gui_bui_shared_h__content_left["bui_shared.content_left"]
    n_gui_bui_frame_c__layout_for_frame --> n_gui_bui_frame_c__gui_prof_log
    n_gui_bui_frame_c__layout_for_frame --> n_gui_bui_frame_c__gui_prof_now_ms
    n_gui_bui_frame_c__paint_structured --> n_gui_bui_frame_c__gui_prof_log
    n_gui_bui_frame_c__paint_structured --> n_gui_bui_frame_c__gui_prof_now_ms
    n_gui_bui_frame_c__paint_structured --> n_gui_bui_frame_c__layout_for_frame
    n_gui_bui_frame_c__paint_structured --> n_gui_bui_frame_c__paint_positioned_layer
    n_gui_bui_frame_c___GNU_SOURCE -.-> n_gui_bui_replaced_c__replaced_edges
    n_gui_bui_frame_c__geom_from_layout -.-> n_gui_bui_shared_h__flow_matrix
    n_gui_bui_frame_c__geom_from_layout -.-> n_gui_bui_shared_h__positioned_matrix
    n_gui_bui_frame_c__paint_positioned_layer -.-> n_gui_bui_shared_h__behind_count
    n_gui_bui_frame_c__paint_positioned_layer -.-> n_gui_bui_shared_h__defer_root_of
    n_gui_bui_frame_c__once -.-> n_gui_bui_shared_h__image_ask
    n_gui_bui_frame_c__layout_for_frame -.-> n_gui_bui_shared_h__iscroll_apply
    n_gui_bui_frame_c__layout_for_frame -.-> n_gui_bui_shared_h__iscroll_page
    n_gui_bui_frame_c__layout_for_frame -.-> n_gui_bui_shared_h__iscroll_settle
    n_gui_bui_frame_c__layout_for_frame -.-> n_gui_bui_shared_h__layout_doc
    n_gui_bui_frame_c__layout_for_frame -.-> n_gui_bui_shared_h__page_gutter
    n_gui_bui_frame_c__layout_for_frame -.-> n_gui_bui_shared_h__position_doc
    n_gui_bui_frame_c__layout_for_frame -.-> n_gui_bui_shared_h__rc_free
    n_gui_bui_frame_c__layout_for_frame -.-> n_gui_bui_shared_h__sticky_apply
    n_gui_bui_frame_c__layout_cache_free -.-> n_gui_bui_shared_h__fip_clear_hits
    n_gui_bui_frame_c__layout_cache_free -.-> n_gui_bui_shared_h__rc_free
    n_gui_bui_frame_c__paint_structured -.-> n_gui_bui_shared_h__behind_count
    n_gui_bui_frame_c__paint_structured -.-> n_gui_bui_shared_h__content_left
```

## Structs

<a id="root_at"></a>

### `root_at`

`struct` | [gui/bui_frame.c:218](../../gui/bui_frame.c#L218)

```c
typedef struct root_at { int z; size_t order, root; } root_at;
```

A deferred root and where it goes: lower z first, then tree order.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`z`](#root_at-z) | type_alias | A deferred root and where it goes: lower z first, then tree order. |

<a id="root_at-z"></a>

#### `root_at.z`

`type_alias` | [gui/bui_frame.c:218](../../gui/bui_frame.c#L218)

```c
typedef struct root_at { int z;
```

A deferred root and where it goes: lower z first, then tree order.

---

<a id="positioned_pass"></a>

### `positioned_pass`

`struct` | [gui/bui_frame.c:227](../../gui/bui_frame.c#L227)

```c
typedef struct positioned_pass
```

---

## Functions

<a id="geom_from_layout"></a>

### `geom_from_layout`

`function` | [gui/bui_frame.c:112](../../gui/bui_frame.c#L112)

```c
void geom_from_layout(const browser_window *w, const rc_layout *L, double left, double top0, double content_w, double pin, jg_table *g)
```

One rect per element from a final layout, in document coordinates (spec/js_geom.md): every text fragment under its node and every in-flow/positioned box under its generating element, the content of a positioned box included.

Shared by the window and the headless export so both hand page JS the same geometry for the same layout. `pin` is the scroll a viewport-pinned (position:fixed) box carries in the window, 0 for an export painted at scroll 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `left` | `double` |  |  |
| `top0` | `double` |  |  |
| `content_w` | `double` |  |  |
| `pin` | `double` |  |  |
| `g` | `jg_table *` |  |  |

*Calls:* [`flow_matrix`](gui.bui_shared.h.md#flow_matrix), [`positioned_matrix`](gui.bui_shared.h.md#positioned_matrix)

---

<a id="paint_positioned_layer"></a>

### `paint_positioned_layer`

`function` | [gui/bui_frame.c:344](../../gui/bui_frame.c#L344)

```c
void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th, rc_layout *L, double left, double origin, double content_top, double content_h, double view_w, defer_paint_fn paint_deferred, void *dctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `L` | `rc_layout *` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `content_top` | `double` |  |  |
| `content_h` | `double` |  |  |
| `view_w` | `double` |  |  |
| `paint_deferred` | `defer_paint_fn` |  |  |
| `dctx` | `void *` |  |  |

*Calls:* [`behind_count`](gui.bui_shared.h.md#behind_count), [`defer_root_of`](gui.bui_shared.h.md#defer_root_of)

*Called by:* [`paint_structured`](#paint_structured)

---

<a id="context"></a>

### `context`

`function` | [gui/bui_frame.c:362](../../gui/bui_frame.c#L362)

```c
* positive context sorts after that context (bt_resolve_positioning_ex) and paints * here, inside it. */ size_t neg_prefix = behind_count(w, L);
```

**Returns:** `* positive`

---

<a id="bui_group_end"></a>

### `bui_group_end`

`function` | [gui/bui_frame.c:554](../../gui/bui_frame.c#L554)

```c
bui_group_end(cr, w, group, bx, left, origin, &(bui_mask_ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bui_mask_ctx` |  |  |  |

---

<a id="height"></a>

### `height`

`function` | [gui/bui_frame.c:572](../../gui/bui_frame.c#L572)

```c
* and a declared height (including 0px);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `px` | `including 0` |  |  |

**Returns:** `* and a declared`

---

<a id="once"></a>

### `once`

`function` | [gui/bui_frame.c:662](../../gui/bui_frame.c#L662)

```c
* box the layout never placed loads at once (fail open);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `open` | `fail` |  |  |

**Returns:** `* box the layout never placed loads at`

*Calls:* [`image_ask`](gui.bui_shared.h.md#image_ask)

---

<a id="gui_prof_now_ms"></a>

### `gui_prof_now_ms`

`function` | [gui/bui_frame.c:700](../../gui/bui_frame.c#L700)

```c
double gui_prof_now_ms(void)
```

FREEDOM_JS_PROFILE=1: GUI-side phase timings on stderr (same switch as the worker's).

**Returns:** `double`

*Called by:* [`layout_for_frame`](#layout_for_frame), [`paint_structured`](#paint_structured)

---

<a id="gui_prof_log"></a>

### `gui_prof_log`

`function` | [gui/bui_frame.c:705](../../gui/bui_frame.c#L705)

```c
void gui_prof_log(const char *what, double ms)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `what` | `char *` |  |  |
| `ms` | `double` |  |  |

*Called by:* [`layout_for_frame`](#layout_for_frame), [`paint_structured`](#paint_structured)

---

<a id="layout_for_frame"></a>

### `layout_for_frame`

`function` | [gui/bui_frame.c:805](../../gui/bui_frame.c#L805)

```c
rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w, double content_h)
```

Lays the document out for this frame and returns the layout to paint: the retained one when every observed input is unchanged, else a fresh one, which is then retained.

NULL only when the retained slot cannot be allocated; the caller then lays out into its own.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `content_w` | `double` |  |  |
| `content_h` | `double` |  |  |

**Returns:** `rc_layout *`

*Calls:* [`gui_prof_log`](#gui_prof_log), [`gui_prof_now_ms`](#gui_prof_now_ms), [`iscroll_apply`](gui.bui_shared.h.md#iscroll_apply), [`iscroll_page`](gui.bui_shared.h.md#iscroll_page), [`iscroll_settle`](gui.bui_shared.h.md#iscroll_settle), [`layout_doc`](gui.bui_shared.h.md#layout_doc), [`page_gutter`](gui.bui_shared.h.md#page_gutter), [`position_doc`](gui.bui_shared.h.md#position_doc), [`rc_free`](gui.bui_shared.h.md#rc_free), [`sticky_apply`](gui.bui_shared.h.md#sticky_apply)

*Called by:* [`paint_structured`](#paint_structured)

---

<a id="layout_cache_free"></a>

### `layout_cache_free`

`function` | [gui/bui_frame.c:851](../../gui/bui_frame.c#L851)

```c
void layout_cache_free(browser_window *w)
```

Releases the retained layout (window teardown).

Idempotent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`fip_clear_hits`](gui.bui_shared.h.md#fip_clear_hits), [`rc_free`](gui.bui_shared.h.md#rc_free)

---

<a id="paint_structured"></a>

### `paint_structured`

`function` | [gui/bui_frame.c:862](../../gui/bui_frame.c#L862)

```c
void paint_structured(cairo_t *cr, browser_window *w, double content_top, double content_h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `content_top` | `double` |  |  |
| `content_h` | `double` |  |  |

*Calls:* [`gui_prof_log`](#gui_prof_log), [`gui_prof_now_ms`](#gui_prof_now_ms), [`layout_for_frame`](#layout_for_frame), [`paint_positioned_layer`](#paint_positioned_layer), [`behind_count`](gui.bui_shared.h.md#behind_count), [`content_left`](gui.bui_shared.h.md#content_left), [`content_width`](gui.bui_shared.h.md#content_width), [`fip_reveal`](gui.bui_shared.h.md#fip_reveal), [`fip_sync`](gui.bui_shared.h.md#fip_sync), [`layout_doc`](gui.bui_shared.h.md#layout_doc), [`negz_owner_box`](gui.bui_shared.h.md#negz_owner_box), [`page_gutter`](gui.bui_shared.h.md#page_gutter) and 5 more

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_frame.c:6](../../gui/bui_frame.c#L6)

```c
#define _GNU_SOURCE
```

*Calls:* [`replaced_edges`](gui.bui_replaced.c.md#replaced_edges)

---
