# `src/pv_generated.c`

> Source: [src/pv_generated.c:1](../../src/pv_generated.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Functions:** [`pv_gen_enter`](#pv_gen_enter), [`pv_gen_leave`](#pv_gen_leave)
- **Macros:** [`PV_GEN_DEPTH_MAX`](#pv_gen_depth_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_generated_c__PV_GEN_DEPTH_MAX(["PV_GEN_DEPTH_MAX"])
    n_src_page_view_internal_h__oof_line_step["page_view_internal.oof_line_step"]
    n_src_pv_generated_c__pv_gen_enter(["pv_gen_enter"])
    n_src_css_internal_h__emit["css_internal.emit"]
    n_src_page_view_internal_h__cached_element_style_ref["page_view_internal.cached_element_style_ref"]
    n_src_page_view_internal_h__pv_generates_items["page_view_internal.pv_generates_items"]
    n_src_pv_generated_c__pv_gen_leave(["pv_gen_leave"])
    n_src_pv_generated_c__PV_GEN_DEPTH_MAX -.-> n_src_page_view_internal_h__oof_line_step
    n_src_pv_generated_c__pv_gen_enter -.-> n_src_css_internal_h__emit
    n_src_pv_generated_c__pv_gen_enter -.-> n_src_page_view_internal_h__cached_element_style_ref
    n_src_pv_generated_c__pv_gen_enter -.-> n_src_page_view_internal_h__pv_generates_items
    n_src_pv_generated_c__pv_gen_leave -.-> n_src_css_internal_h__emit
```

## Functions

<a id="pv_gen_enter"></a>

### `pv_gen_enter`

`function` | [src/pv_generated.c:141](../../src/pv_generated.c#L141)

```c
pv_status pv_gen_enter(pv_gen *g, lxb_dom_node_t *host)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `pv_gen *` |  |  |
| `host` | `lxb_dom_node_t *` |  |  |

**Returns:** `pv_status`

*Calls:* [`emit`](src.css_internal.h.md#emit), [`cached_element_style_ref`](src.page_view_internal.h.md#cached_element_style_ref), [`pv_generates_items`](src.page_view_internal.h.md#pv_generates_items)

---

<a id="pv_gen_leave"></a>

### `pv_gen_leave`

`function` | [src/pv_generated.c:161](../../src/pv_generated.c#L161)

```c
pv_status pv_gen_leave(pv_gen *g, const lxb_dom_node_t *next, const lxb_dom_node_t *within)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `pv_gen *` |  |  |
| `next` | `lxb_dom_node_t *` |  |  |
| `within` | `lxb_dom_node_t *` |  |  |

**Returns:** `pv_status`

*Calls:* [`emit`](src.css_internal.h.md#emit)

---

## Macros

<a id="pv_gen_depth_max"></a>

### `PV_GEN_DEPTH_MAX`

`macro` | [src/pv_generated.c:12](../../src/pv_generated.c#L12)

```c
#define PV_GEN_DEPTH_MAX
```

Elements waiting for their ::after at once: the depth of the tree, bounded.

*Calls:* [`oof_line_step`](src.page_view_internal.h.md#oof_line_step)

---
