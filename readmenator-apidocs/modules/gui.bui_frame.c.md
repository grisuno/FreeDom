# `gui/bui_frame.c`

> Source: [gui/bui_frame.c:1](../../gui/bui_frame.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Structs:** [`positioned_pass`](#positioned_pass)
- **Functions:** [`geom_from_layout`](#geom_from_layout), [`paint_positioned_layer`](#paint_positioned_layer), [`bui_pop_group_composite`](#bui_pop_group_composite), [`once`](#once), [`gui_prof_now_ms`](#gui_prof_now_ms), [`gui_prof_log`](#gui_prof_log), [`layout_for_frame`](#layout_for_frame), [`layout_cache_free`](#layout_cache_free), [`paint_structured`](#paint_structured)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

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
    n_gui_bui_shared_h__positioned_matrix["bui_shared.positioned_matrix"]
    n_gui_bui_shared_h__defer_root_of["bui_shared.defer_root_of"]
    n_gui_bui_frame_c__bui_pop_group_composite(["bui_pop_group_composite"])
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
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
    n_gui_bui_shared_h__content_width["bui_shared.content_width"]
    n_gui_bui_shared_h__fip_reveal["bui_shared.fip_reveal"]
    n_gui_bui_frame_c__layout_for_frame --> n_gui_bui_frame_c__gui_prof_log
    n_gui_bui_frame_c__layout_for_frame --> n_gui_bui_frame_c__gui_prof_now_ms
    n_gui_bui_frame_c__paint_structured --> n_gui_bui_frame_c__gui_prof_log
    n_gui_bui_frame_c__paint_structured --> n_gui_bui_frame_c__gui_prof_now_ms
    n_gui_bui_frame_c__paint_structured --> n_gui_bui_frame_c__layout_for_frame
    n_gui_bui_frame_c__paint_structured --> n_gui_bui_frame_c__paint_positioned_layer
    n_gui_bui_frame_c___GNU_SOURCE -.-> n_gui_bui_replaced_c__replaced_edges
    n_gui_bui_frame_c__geom_from_layout -.-> n_gui_bui_shared_h__positioned_matrix
    n_gui_bui_frame_c__paint_positioned_layer -.-> n_gui_bui_shared_h__defer_root_of
    n_gui_bui_frame_c__bui_pop_group_composite -.-> n_gui_bui_shared_h__now_ms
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
    n_gui_bui_frame_c__paint_structured -.-> n_gui_bui_shared_h__content_left
    n_gui_bui_frame_c__paint_structured -.-> n_gui_bui_shared_h__content_width
    n_gui_bui_frame_c__paint_structured -.-> n_gui_bui_shared_h__fip_reveal
```

## Structs

<a id="positioned_pass"></a>

### `positioned_pass`

`struct` | [gui/bui_frame.c:250](../../gui/bui_frame.c#L250)

```c
typedef struct positioned_pass
```

---

## Functions

<a id="geom_from_layout"></a>

### `geom_from_layout`

`function` | [gui/bui_frame.c:122](../../gui/bui_frame.c#L122)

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

*Calls:* [`positioned_matrix`](gui.bui_shared.h.md#positioned_matrix)

---

<a id="paint_positioned_layer"></a>

### `paint_positioned_layer`

`function` | [gui/bui_frame.c:301](../../gui/bui_frame.c#L301)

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

*Calls:* [`defer_root_of`](gui.bui_shared.h.md#defer_root_of)

*Called by:* [`paint_structured`](#paint_structured)

---

<a id="bui_pop_group_composite"></a>

### `bui_pop_group_composite`

`function` | [gui/bui_frame.c:505](../../gui/bui_frame.c#L505)

```c
bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin, ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `page_load_mono_ms` | `now_ms() - w->` |  |  |
| `...` |  |  |  |

*Calls:* [`now_ms`](gui.bui_shared.h.md#now_ms)

---

<a id="once"></a>

### `once`

`function` | [gui/bui_frame.c:608](../../gui/bui_frame.c#L608)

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

`function` | [gui/bui_frame.c:646](../../gui/bui_frame.c#L646)

```c
double gui_prof_now_ms(void)
```

FREEDOM_JS_PROFILE=1: GUI-side phase timings on stderr (same switch as the worker's).

**Returns:** `double`

*Called by:* [`layout_for_frame`](#layout_for_frame), [`paint_structured`](#paint_structured)

---

<a id="gui_prof_log"></a>

### `gui_prof_log`

`function` | [gui/bui_frame.c:651](../../gui/bui_frame.c#L651)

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

`function` | [gui/bui_frame.c:751](../../gui/bui_frame.c#L751)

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

`function` | [gui/bui_frame.c:797](../../gui/bui_frame.c#L797)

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

`function` | [gui/bui_frame.c:807](../../gui/bui_frame.c#L807)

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

*Calls:* [`gui_prof_log`](#gui_prof_log), [`gui_prof_now_ms`](#gui_prof_now_ms), [`layout_for_frame`](#layout_for_frame), [`paint_positioned_layer`](#paint_positioned_layer), [`content_left`](gui.bui_shared.h.md#content_left), [`content_width`](gui.bui_shared.h.md#content_width), [`fip_reveal`](gui.bui_shared.h.md#fip_reveal), [`fip_sync`](gui.bui_shared.h.md#fip_sync), [`layout_doc`](gui.bui_shared.h.md#layout_doc), [`negz_owner_box`](gui.bui_shared.h.md#negz_owner_box), [`page_gutter`](gui.bui_shared.h.md#page_gutter), [`paint_canvas_background`](gui.bui_shared.h.md#paint_canvas_background) and 4 more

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
