# `src/tab_child_layout.c`

> Source: [src/tab_child_layout.c:1](../../src/tab_child_layout.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Functions:** [`child_install_geometry`](#child_install_geometry), [`child_layout`](#child_layout)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_child_layout_c__child_layout(["child_layout"])
    n_src_tab_child_layout_c__child_install_geometry(["child_install_geometry"])
    n_src_tab_child_layout_c___GNU_SOURCE(["_GNU_SOURCE"])
    n_src_dom_c__dom_parent["dom.dom_parent"]
    n_src_js_dom_c__jd_set_geometry["js_dom.jd_set_geometry"]
    n_src_dom_c__dom_mutation_count["dom.dom_mutation_count"]
    n_src_pv_live_c__pv_build_live["pv_live.pv_build_live"]
    n_src_tab_internal_h__child_cq["tab_internal.child_cq"]
    n_src_tab_internal_h__child_sheets["tab_internal.child_sheets"]
    n_src_tab_internal_h__prof_now_ms["tab_internal.prof_now_ms"]
    n_src_tab_child_layout_c__child_layout --> n_src_tab_child_layout_c__child_install_geometry
    n_src_tab_child_layout_c___GNU_SOURCE -.-> n_src_dom_c__dom_parent
    n_src_tab_child_layout_c__child_install_geometry -.-> n_src_js_dom_c__jd_set_geometry
    n_src_tab_child_layout_c__child_layout -.-> n_src_dom_c__dom_mutation_count
    n_src_tab_child_layout_c__child_layout -.-> n_src_pv_live_c__pv_build_live
    n_src_tab_child_layout_c__child_layout -.-> n_src_tab_internal_h__child_cq
    n_src_tab_child_layout_c__child_layout -.-> n_src_tab_internal_h__child_sheets
    n_src_tab_child_layout_c__child_layout -.-> n_src_tab_internal_h__prof_now_ms
```

## Functions

<a id="child_install_geometry"></a>

### `child_install_geometry`

`function` | [src/tab_child_layout.c:15](../../src/tab_child_layout.c#L15)

```c
int child_install_geometry(child_state *cs, const int32_t *words, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `words` | `int32_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`jd_set_geometry`](src.js_dom.c.md#jd_set_geometry)

*Called by:* [`child_layout`](#child_layout)

---

<a id="child_layout"></a>

### `child_layout`

`function` | [src/tab_child_layout.c:39](../../src/tab_child_layout.c#L39)

```c
void child_layout(void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |

*Calls:* [`dom_mutation_count`](src.dom.c.md#dom_mutation_count), [`pv_build_live`](src.pv_live.c.md#pv_build_live), [`child_install_geometry`](#child_install_geometry), [`child_cq`](src.tab_internal.h.md#child_cq), [`child_sheets`](src.tab_internal.h.md#child_sheets), [`prof_now_ms`](src.tab_internal.h.md#prof_now_ms)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/tab_child_layout.c:7](../../src/tab_child_layout.c#L7)

```c
#define _GNU_SOURCE
```

tab_child_layout -- the page's geometry inside the worker (spec/js_geom.md).

A table arrives after each paint (OP_GEOM), or because a load script measured before there was any
paint: then the page as it stands goes to the parent, which lays it out and answers with a table.

*Calls:* [`dom_parent`](src.dom.c.md#dom_parent)

---
