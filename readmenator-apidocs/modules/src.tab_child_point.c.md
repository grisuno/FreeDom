# `src/tab_child_point.c`

> Source: [src/tab_child_point.c:1](../../src/tab_child_point.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`child_elements_at`](#child_elements_at)
- **Macros:** [`SETTLE_REACH`](#settle_reach)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_child_point_c__SETTLE_REACH(["SETTLE_REACH"])
    n_src_tab_internal_h__child_rect["tab_internal.child_rect"]
    n_src_tab_child_point_c__child_elements_at(["child_elements_at"])
    n_include_hit_stack_h__hs_pick["hit_stack.hs_pick"]
    n_include_js_geom_h__jg_find["js_geom.jg_find"]
    n_include_js_geom_h__jg_local["js_geom.jg_local"]
    n_include_page_view_h__PV_VIEWPORT_W["page_view.PV_VIEWPORT_W"]
    n_src_dom_c__dom_parent["dom.dom_parent"]
    n_src_shims_font_face_js__FontFaceSet_has["font_face.FontFaceSet.has"]
    n_src_tab_child_point_c__SETTLE_REACH -.-> n_src_tab_internal_h__child_rect
    n_src_tab_child_point_c__child_elements_at -.-> n_include_hit_stack_h__hs_pick
    n_src_tab_child_point_c__child_elements_at -.-> n_include_js_geom_h__jg_find
    n_src_tab_child_point_c__child_elements_at -.-> n_include_js_geom_h__jg_local
    n_src_tab_child_point_c__child_elements_at -.-> n_include_page_view_h__PV_VIEWPORT_W
    n_src_tab_child_point_c__child_elements_at -.-> n_src_dom_c__dom_parent
    n_src_tab_child_point_c__child_elements_at -.-> n_src_shims_font_face_js__FontFaceSet_has
```

## Functions

<a id="child_elements_at"></a>

### `child_elements_at`

`function` | [src/tab_child_point.c:88](../../src/tab_child_point.c#L88)

```c
int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `out` | `dom_node_id *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`hs_pick`](include.hit_stack.h.md#hs_pick), [`jg_find`](include.js_geom.h.md#jg_find), [`jg_local`](include.js_geom.h.md#jg_local), [`PV_VIEWPORT_W`](include.page_view.h.md#pv_viewport_w), [`dom_parent`](src.dom.c.md#dom_parent), [`FontFaceSet.has`](src.shims.font_face.js.md#fontfaceset-has)

---

## Macros

<a id="settle_reach"></a>

### `SETTLE_REACH`

`macro` | [src/tab_child_point.c:73](../../src/tab_child_point.c#L73)

```c
#define SETTLE_REACH
```

*Calls:* [`child_rect`](src.tab_internal.h.md#child_rect)

---
