# `gui/bui_pane.c`

> Source: [gui/bui_pane.c:1](../../gui/bui_pane.c#L1) | language `c` | coverage 29.4% | [API index](../index.md)

## Contents

- **Structs:** [`doc_pane`](#doc_pane)
- **Functions:** [`pane_new`](#pane_new), [`pane_free`](#pane_free), [`pane_set_fonts`](#pane_set_fonts), [`pane_ready`](#pane_ready), [`pane_set`](#pane_set), [`pane_focus`](#pane_focus), [`pane_focused`](#pane_focused), [`pane_caret`](#pane_caret), [`pane_height`](#pane_height), [`pane_paint`](#pane_paint), [`pane_hit`](#pane_hit), [`pane_select`](#pane_select), [`pane_wheel`](#pane_wheel), [`pane_geometry`](#pane_geometry)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_pane_c__pane_new(["pane_new"])
    n_gui_bui_pane_c__pane_free(["pane_free"])
    n_gui_bui_pane_c__pane_height(["pane_height"])
    n_gui_bui_pane_c__pane_ready(["pane_ready"])
    n_gui_bui_pane_c__pane_paint(["pane_paint"])
    n_gui_bui_pane_c__pane_hit(["pane_hit"])
    n_gui_bui_pane_c__pane_select(["pane_select"])
    n_gui_bui_pane_c__pane_geometry(["pane_geometry"])
    n_gui_bui_pane_c__pane_wheel(["pane_wheel"])
    n_gui_bui_theme_c__ui_theme_for["bui_theme.ui_theme_for"]
    n_gui_bui_shared_h__clear_doc["bui_shared.clear_doc"]
    n_gui_bui_pane_c__pane_set(["pane_set"])
    n_gui_bui_shared_h__load_bg_images["bui_shared.load_bg_images"]
    n_gui_bui_shared_h__load_images["bui_shared.load_images"]
    n_gui_bui_shared_h__rebuild_inputs["bui_shared.rebuild_inputs"]
    n_gui_bui_shared_h__set_doc["bui_shared.set_doc"]
    n_src_render_doc_c__rd_build["render_doc.rd_build"]
    n_src_render_policy_c__rdp_caps_safe["render_policy.rdp_caps_safe"]
    n_gui_bui_shared_h__paint_doc_layout["bui_shared.paint_doc_layout"]
    n_gui_bui_shared_h__doc_hit_at["bui_shared.doc_hit_at"]
    n_gui_bui_shared_h__hit_scroll["bui_shared.hit_scroll"]
    n_gui_bui_shared_h__iscroll_apply["bui_shared.iscroll_apply"]
    n_gui_bui_shared_h__iscroll_move["bui_shared.iscroll_move"]
    n_gui_bui_shared_h__sticky_apply["bui_shared.sticky_apply"]
    n_gui_bui_pane_c__pane_new --> n_gui_bui_pane_c__pane_free
    n_gui_bui_pane_c__pane_height --> n_gui_bui_pane_c__pane_ready
    n_gui_bui_pane_c__pane_paint --> n_gui_bui_pane_c__pane_height
    n_gui_bui_pane_c__pane_hit --> n_gui_bui_pane_c__pane_ready
    n_gui_bui_pane_c__pane_select --> n_gui_bui_pane_c__pane_geometry
    n_gui_bui_pane_c__pane_select --> n_gui_bui_pane_c__pane_ready
    n_gui_bui_pane_c__pane_wheel --> n_gui_bui_pane_c__pane_hit
    n_gui_bui_pane_c__pane_wheel --> n_gui_bui_pane_c__pane_ready
    n_gui_bui_pane_c__pane_geometry --> n_gui_bui_pane_c__pane_ready
    n_gui_bui_pane_c__pane_new -.-> n_gui_bui_theme_c__ui_theme_for
    n_gui_bui_pane_c__pane_free -.-> n_gui_bui_shared_h__clear_doc
    n_gui_bui_pane_c__pane_set -.-> n_gui_bui_shared_h__clear_doc
    n_gui_bui_pane_c__pane_set -.-> n_gui_bui_shared_h__load_bg_images
    n_gui_bui_pane_c__pane_set -.-> n_gui_bui_shared_h__load_images
    n_gui_bui_pane_c__pane_set -.-> n_gui_bui_shared_h__rebuild_inputs
    n_gui_bui_pane_c__pane_set -.-> n_gui_bui_shared_h__set_doc
    n_gui_bui_pane_c__pane_set -.-> n_src_render_doc_c__rd_build
    n_gui_bui_pane_c__pane_set -.-> n_src_render_policy_c__rdp_caps_safe
    n_gui_bui_pane_c__pane_paint -.-> n_gui_bui_shared_h__paint_doc_layout
    n_gui_bui_pane_c__pane_hit -.-> n_gui_bui_shared_h__doc_hit_at
    n_gui_bui_pane_c__pane_wheel -.-> n_gui_bui_shared_h__hit_scroll
    n_gui_bui_pane_c__pane_wheel -.-> n_gui_bui_shared_h__iscroll_apply
    n_gui_bui_pane_c__pane_wheel -.-> n_gui_bui_shared_h__iscroll_move
    n_gui_bui_pane_c__pane_wheel -.-> n_gui_bui_shared_h__sticky_apply
```

## Structs

<a id="doc_pane"></a>

### `doc_pane`

`struct` | [gui/bui_pane.c:12](../../gui/bui_pane.c#L12)

```c
struct doc_pane
```

---

## Functions

<a id="pane_new"></a>

### `pane_new`

`function` | [gui/bui_pane.c:22](../../gui/bui_pane.c#L22)

```c
doc_pane *pane_new(int view_w, int view_h)
```

href borrowed

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `view_w` | `int` |  |  |
| `view_h` | `int` |  |  |

**Returns:** `doc_pane *`

> **Inherited:** Documentation from [`pane_new`](#pane_new) (gui/bui_shared.h:1056).

*Calls:* [`pane_free`](#pane_free), [`ui_theme_for`](gui.bui_theme.c.md#ui_theme_for)

---

<a id="pane_free"></a>

### `pane_free`

`function` | [gui/bui_pane.c:44](../../gui/bui_pane.c#L44)

```c
void pane_free(doc_pane *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |

*Calls:* [`clear_doc`](gui.bui_shared.h.md#clear_doc)

*Called by:* [`pane_new`](#pane_new)

---

<a id="pane_set_fonts"></a>

### `pane_set_fonts`

`function` | [gui/bui_pane.c:55](../../gui/bui_pane.c#L55)

```c
void pane_set_fonts(doc_pane *p, pgl_fonts *f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |
| `f` | `pgl_fonts *` |  |  |

---

<a id="pane_ready"></a>

### `pane_ready`

`function` | [gui/bui_pane.c:64](../../gui/bui_pane.c#L64)

```c
int pane_ready(const doc_pane *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |

**Returns:** `int`

*Called by:* [`pane_geometry`](#pane_geometry), [`pane_height`](#pane_height), [`pane_hit`](#pane_hit), [`pane_select`](#pane_select), [`pane_wheel`](#pane_wheel)

---

<a id="pane_set"></a>

### `pane_set`

`function` | [gui/bui_pane.c:105](../../gui/bui_pane.c#L105)

```c
int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void *ctx, dom_node_id focus)
```

takes f (NULL ok)

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |
| `view` | `pv_view *` |  |  |
| `url` | `char *` |  |  |
| `t` | `tab *` |  |  |
| `fetch` | `tab_fetch_fn` |  |  |
| `ctx` | `void *` |  |  |
| `focus` | `dom_node_id` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pane_set`](#pane_set) (gui/bui_shared.h:1059).

*Calls:* [`clear_doc`](gui.bui_shared.h.md#clear_doc), [`load_bg_images`](gui.bui_shared.h.md#load_bg_images), [`load_images`](gui.bui_shared.h.md#load_images), [`rebuild_inputs`](gui.bui_shared.h.md#rebuild_inputs), [`set_doc`](gui.bui_shared.h.md#set_doc), [`rd_build`](src.render_doc.c.md#rd_build), [`rdp_caps_safe`](src.render_policy.c.md#rdp_caps_safe)

---

<a id="pane_focus"></a>

### `pane_focus`

`function` | [gui/bui_pane.c:126](../../gui/bui_pane.c#L126)

```c
void pane_focus(doc_pane *p, dom_node_id focus)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |
| `focus` | `dom_node_id` |  |  |

---

<a id="pane_focused"></a>

### `pane_focused`

`function` | [gui/bui_pane.c:127](../../gui/bui_pane.c#L127)

```c
dom_node_id pane_focused(const doc_pane *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |

**Returns:** `dom_node_id`

*Called by:* [`ext_panel_editing`](gui.bui_popup.c.md#ext_panel_editing)

---

<a id="pane_caret"></a>

### `pane_caret`

`function` | [gui/bui_pane.c:129](../../gui/bui_pane.c#L129)

```c
void pane_caret(doc_pane *p, int delta, int edge)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |
| `delta` | `int` |  |  |
| `edge` | `int` |  |  |

---

<a id="pane_height"></a>

### `pane_height`

`function` | [gui/bui_pane.c:137](../../gui/bui_pane.c#L137)

```c
int pane_height(const doc_pane *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |

**Returns:** `int`

*Calls:* [`pane_ready`](#pane_ready)

*Called by:* [`pane_paint`](#pane_paint)

---

<a id="pane_paint"></a>

### `pane_paint`

`function` | [gui/bui_pane.c:151](../../gui/bui_pane.c#L151)

```c
cairo_surface_t *pane_paint(doc_pane *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |

**Returns:** `cairo_surface_t *`

*Calls:* [`pane_height`](#pane_height), [`paint_doc_layout`](gui.bui_shared.h.md#paint_doc_layout)

---

<a id="pane_hit"></a>

### `pane_hit`

`function` | [gui/bui_pane.c:168](../../gui/bui_pane.c#L168)

```c
void pane_hit(doc_pane *p, double x, double y, doc_hit *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `out` | `doc_hit *` |  |  |

*Calls:* [`pane_ready`](#pane_ready), [`doc_hit_at`](gui.bui_shared.h.md#doc_hit_at)

*Called by:* [`pane_wheel`](#pane_wheel)

---

<a id="pane_select"></a>

### `pane_select`

`function` `const` | [gui/bui_pane.c:180](../../gui/bui_pane.c#L180)

```c
const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw, double *bh)
```

The select node of a pane, or NULL, and its rectangle in the pane.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |
| `node` | `dom_node_id` |  |  |
| `x` | `double *` |  |  |
| `y` | `double *` |  |  |
| `bw` | `double *` |  |  |
| `bh` | `double *` |  |  |

**Returns:** `rd_block *`

> **Inherited:** Documentation from [`pane_select`](#pane_select) (gui/bui_shared.h:1253).

*Calls:* [`pane_geometry`](#pane_geometry), [`pane_ready`](#pane_ready)

---

<a id="pane_wheel"></a>

### `pane_wheel`

`function` | [gui/bui_pane.c:195](../../gui/bui_pane.c#L195)

```c
int pane_wheel(doc_pane *p, double x, double y, double delta)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `delta` | `double` |  |  |

**Returns:** `int`

*Calls:* [`pane_hit`](#pane_hit), [`pane_ready`](#pane_ready), [`hit_scroll`](gui.bui_shared.h.md#hit_scroll), [`iscroll_apply`](gui.bui_shared.h.md#iscroll_apply), [`iscroll_move`](gui.bui_shared.h.md#iscroll_move), [`sticky_apply`](gui.bui_shared.h.md#sticky_apply)

---

<a id="pane_geometry"></a>

### `pane_geometry`

`function` | [gui/bui_pane.c:212](../../gui/bui_pane.c#L212)

```c
void pane_geometry(const doc_pane *p, jg_table *g)
```

1 = something moved

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |
| `g` | `jg_table *` |  |  |

> **Inherited:** Documentation from [`pane_geometry`](#pane_geometry) (gui/bui_shared.h:1069).

*Calls:* [`pane_ready`](#pane_ready), [`geom_from_layout`](gui.bui_shared.h.md#geom_from_layout)

*Called by:* [`pane_select`](#pane_select)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_pane.c:5](../../gui/bui_pane.c#L5)

```c
#define _GNU_SOURCE
```

bui_pane -- a document shown beside the page (an extension's popup, spec/ext_pages.md 7): its layout is kept, so painting, hit-testing, scrolling and geometry all read the same one.

---
