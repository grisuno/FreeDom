# `gui/bui_measure.c`

> Source: [gui/bui_measure.c:1](../../gui/bui_measure.c#L1) | language `c` | coverage 36.4% | [API index](../index.md)

## Contents

- **Structs:** [`layout_ask`](#layout_ask)
- **Type Aliases:** [`refs`](#refs)
- **Functions:** [`measure_drop`](#measure_drop), [`measure_wanted`](#measure_wanted), [`measure_answer`](#measure_answer), [`measure_here`](#measure_here), [`measure_page`](#measure_page), [`measure_frame`](#measure_frame)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`MEASURE_POLL_MS`](#measure_poll_ms)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class refs
    <<type_alias>> refs
    class layout_ask
    <<struct>> layout_ask
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_measure_c__measure_here(["measure_here"])
    n_src_render_doc_c__rd_build["render_doc.rd_build"]
    n_src_webcaps_c__wc_render_caps["webcaps.wc_render_caps"]
    n_gui_bui_measure_c__measure_page(["measure_page"])
    n_gui_bui_measure_c__measure_frame(["measure_frame"])
    n_src_render_policy_c__rdp_caps_safe["render_policy.rdp_caps_safe"]
    n_gui_bui_measure_c__measure_here -.-> n_src_render_doc_c__rd_build
    n_gui_bui_measure_c__measure_here -.-> n_src_webcaps_c__wc_render_caps
    n_gui_bui_measure_c__measure_page -.-> n_src_render_doc_c__rd_build
    n_gui_bui_measure_c__measure_page -.-> n_src_webcaps_c__wc_render_caps
    n_gui_bui_measure_c__measure_frame -.-> n_src_render_doc_c__rd_build
    n_gui_bui_measure_c__measure_frame -.-> n_src_render_policy_c__rdp_caps_safe
```

## Structs

<a id="layout_ask"></a>

### `layout_ask`

`struct` | [gui/bui_measure.c:18](../../gui/bui_measure.c#L18)

```c
typedef struct layout_ask
```

---

## Type Aliases

<a id="refs"></a>

### `refs`

`type_alias` | [gui/bui_measure.c:17](../../gui/bui_measure.c#L17)

```c
typedef struct layout_ask { atomic_int refs;
```

how often the waiting thread looks whether the navigation is over

---

## Functions

<a id="measure_drop"></a>

### `measure_drop`

`function` | [gui/bui_measure.c:45](../../gui/bui_measure.c#L45)

```c
void measure_drop(layout_ask *a)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `layout_ask *` |  |  |

---

<a id="measure_wanted"></a>

### `measure_wanted`

`function` | [gui/bui_measure.c:137](../../gui/bui_measure.c#L137)

```c
int measure_wanted(const fetch_job *j)
```

0 when the navigation j measures for is over.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `j` | `fetch_job *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`measure_wanted`](#measure_wanted) (gui/bui_shared.h:1109).

---

<a id="measure_answer"></a>

### `measure_answer`

`function` | [gui/bui_measure.c:139](../../gui/bui_measure.c#L139)

```c
void measure_answer(browser_window *w, layout_ask *a)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `a` | `layout_ask *` |  |  |

---

<a id="measure_here"></a>

### `measure_here`

`function` | [gui/bui_measure.c:143](../../gui/bui_measure.c#L143)

```c
int measure_here(void *ctx, const pv_view *view, jg_table *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `view` | `pv_view *` |  |  |
| `out` | `jg_table *` |  |  |

**Returns:** `int`

*Calls:* [`rd_build`](src.render_doc.c.md#rd_build), [`wc_render_caps`](src.webcaps.c.md#wc_render_caps)

---

<a id="measure_page"></a>

### `measure_page`

`function` | [gui/bui_measure.c:191](../../gui/bui_measure.c#L191)

```c
int measure_page(void *ctx, const pv_view *view, jg_table *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `view` | `pv_view *` |  |  |
| `out` | `jg_table *` |  |  |

**Returns:** `int`

*Calls:* [`rd_build`](src.render_doc.c.md#rd_build), [`wc_render_caps`](src.webcaps.c.md#wc_render_caps)

---

<a id="measure_frame"></a>

### `measure_frame`

`function` | [gui/bui_measure.c:202](../../gui/bui_measure.c#L202)

```c
int measure_frame(void *ctx, const char *src, const pv_view *view, jg_table *out)
```

fh_layout_fn: a frame's document in the box the page gives it. ctx is the write end of the window's fetch pipe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `src` | `char *` |  |  |
| `view` | `pv_view *` |  |  |
| `out` | `jg_table *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`measure_frame`](#measure_frame) (gui/bui_shared.h:1106).

*Calls:* [`rd_build`](src.render_doc.c.md#rd_build), [`rdp_caps_safe`](src.render_policy.c.md#rdp_caps_safe)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_measure.c:8](../../gui/bui_measure.c#L8)

```c
#define _GNU_SOURCE
```

bui_measure -- lays a page out for a load script that measures it (spec/js_geom.md 11).

The script waits in the confined worker; its load thread posts the page as it stands to the window,
whose font caches belong to it alone, and waits for the table. The window lays out once per
question and never waits for anybody.

---

<a id="measure_poll_ms"></a>

### `MEASURE_POLL_MS`

`macro` | [gui/bui_measure.c:16](../../gui/bui_measure.c#L16)

```c
#define MEASURE_POLL_MS
```

---
