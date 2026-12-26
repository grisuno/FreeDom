# `src/pv_generated.c`

> Source: [src/pv_generated.c:1](../../src/pv_generated.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`float_line_flag`](#float_line_flag), [`float_line_step`](#float_line_step), [`pv_gen_enter`](#pv_gen_enter), [`pv_gen_leave`](#pv_gen_leave)
- **Macros:** [`PV_GEN_DEPTH_MAX`](#pv_gen_depth_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_generated_c__float_line_step(["float_line_step"])
    n_src_pv_generated_c__float_line_flag(["float_line_flag"])
    n_src_pv_generated_c__PV_GEN_DEPTH_MAX(["PV_GEN_DEPTH_MAX"])
    n_src_page_view_internal_h__oof_line_step["page_view_internal.oof_line_step"]
    n_src_page_view_internal_h__cached_element_style_ref["page_view_internal.cached_element_style_ref"]
    n_src_page_view_internal_h__causes_block_break["page_view_internal.causes_block_break"]
    n_src_page_view_internal_h__node_tag["page_view_internal.node_tag"]
    n_src_pv_generated_c__pv_gen_enter(["pv_gen_enter"])
    n_src_page_view_internal_h__clears_floats["page_view_internal.clears_floats"]
    n_src_page_view_internal_h__pseudo_is_block["page_view_internal.pseudo_is_block"]
    n_src_page_view_internal_h__pseudo_is_oof["page_view_internal.pseudo_is_oof"]
    n_src_page_view_internal_h__pv_clear_gap_before["page_view_internal.pv_clear_gap_before"]
    n_src_page_view_internal_h__pv_generates_items["page_view_internal.pv_generates_items"]
    n_src_pv_style_c__cached_pseudo_style["pv_style.cached_pseudo_style"]
    n_src_pv_generated_c__float_line_step --> n_src_pv_generated_c__float_line_flag
    n_src_pv_generated_c__PV_GEN_DEPTH_MAX -.-> n_src_page_view_internal_h__oof_line_step
    n_src_pv_generated_c__float_line_step -.-> n_src_page_view_internal_h__cached_element_style_ref
    n_src_pv_generated_c__float_line_step -.-> n_src_page_view_internal_h__causes_block_break
    n_src_pv_generated_c__float_line_step -.-> n_src_page_view_internal_h__node_tag
    n_src_pv_generated_c__pv_gen_enter -.-> n_src_page_view_internal_h__cached_element_style_ref
    n_src_pv_generated_c__pv_gen_enter -.-> n_src_page_view_internal_h__clears_floats
    n_src_pv_generated_c__pv_gen_enter -.-> n_src_page_view_internal_h__pseudo_is_block
    n_src_pv_generated_c__pv_gen_enter -.-> n_src_page_view_internal_h__pseudo_is_oof
    n_src_pv_generated_c__pv_gen_enter -.-> n_src_page_view_internal_h__pv_clear_gap_before
    n_src_pv_generated_c__pv_gen_enter -.-> n_src_page_view_internal_h__pv_generates_items
    n_src_pv_generated_c__pv_gen_enter -.-> n_src_pv_style_c__cached_pseudo_style
```

## Functions

<a id="float_line_flag"></a>

### `float_line_flag`

`function` | [src/pv_generated.c:22](../../src/pv_generated.c#L22)

```c
void float_line_flag(oof_line *o, pv_view *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` | `oof_line *` |  |  |
| `v` | `pv_view *` |  |  |

*Called by:* [`float_line_step`](#float_line_step)

---

<a id="float_line_step"></a>

### `float_line_step`

`function` | [src/pv_generated.c:27](../../src/pv_generated.c#L27)

```c
void float_line_step(oof_line *o, pv_view *v, const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache, int *pending_break, const lxb_dom_node_t **prev_block)
```

A block-level float met after text of its line leaves that line open (CSS 2.1 9.5.1): run n, about to be appended to v, is flagged PV_BR_FLOAT when it is the float's first, and the line comes back after it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` | `oof_line *` |  |  |
| `v` | `pv_view *` |  |  |
| `n` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |
| `pending_break` | `int *` |  |  |
| `prev_block` | `lxb_dom_node_t **` |  |  |

> **Inherited:** Documentation from [`float_line_step`](#float_line_step) (src/page_view_internal.h:679).

*Calls:* [`cached_element_style_ref`](src.page_view_internal.h.md#cached_element_style_ref), [`causes_block_break`](src.page_view_internal.h.md#causes_block_break), [`node_tag`](src.page_view_internal.h.md#node_tag), [`float_line_flag`](#float_line_flag)

---

<a id="pv_gen_enter"></a>

### `pv_gen_enter`

`function` | [src/pv_generated.c:176](../../src/pv_generated.c#L176)

```c
pv_status pv_gen_enter(pv_gen *g, lxb_dom_node_t *host)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `pv_gen *` |  |  |
| `host` | `lxb_dom_node_t *` |  |  |

**Returns:** `pv_status`

*Calls:* [`cached_element_style_ref`](src.page_view_internal.h.md#cached_element_style_ref), [`clears_floats`](src.page_view_internal.h.md#clears_floats), [`pseudo_is_block`](src.page_view_internal.h.md#pseudo_is_block), [`pseudo_is_oof`](src.page_view_internal.h.md#pseudo_is_oof), [`pv_clear_gap_before`](src.page_view_internal.h.md#pv_clear_gap_before), [`pv_generates_items`](src.page_view_internal.h.md#pv_generates_items), [`cached_pseudo_style`](src.pv_style.c.md#cached_pseudo_style)

---

<a id="pv_gen_leave"></a>

### `pv_gen_leave`

`function` | [src/pv_generated.c:202](../../src/pv_generated.c#L202)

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
