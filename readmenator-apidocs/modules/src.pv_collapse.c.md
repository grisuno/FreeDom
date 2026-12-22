# `src/pv_collapse.c`

> Source: [src/pv_collapse.c:1](../../src/pv_collapse.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

pv_collapse.c - the collapsing border model over the parsed tables (spec/border_collapse.md).

## Contents

- **Structs:** [`table_grid`](#table_grid)
- **Functions:** [`pv_collapse_pass`](#pv_collapse_pass)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_collapse_c__pv_collapse_pass(["pv_collapse_pass"])
    n_src_page_view_internal_h__node_next["page_view_internal.node_next"]
    n_src_page_view_internal_h__node_tag["page_view_internal.node_tag"]
    n_src_page_view_internal_h__pv_col_widths["page_view_internal.pv_col_widths"]
    n_src_pv_collapse_c__pv_collapse_pass -.-> n_src_page_view_internal_h__node_next
    n_src_pv_collapse_c__pv_collapse_pass -.-> n_src_page_view_internal_h__node_tag
    n_src_pv_collapse_c__pv_collapse_pass -.-> n_src_page_view_internal_h__pv_col_widths
```

## Structs

<a id="table_grid"></a>

### `table_grid`

`struct` | [src/pv_collapse.c:12](../../src/pv_collapse.c#L12)

```c
typedef struct
```

---

## Functions

<a id="pv_collapse_pass"></a>

### `pv_collapse_pass`

`function` | [src/pv_collapse.c:169](../../src/pv_collapse.c#L169)

```c
void pv_collapse_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache)
```

Resolves the borders of every border-collapse table into its cells' styles (pv_collapse.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

> **Inherited:** Documentation from [`pv_collapse_pass`](#pv_collapse_pass) (src/page_view_internal.h:851).

*Calls:* [`node_next`](src.page_view_internal.h.md#node_next), [`node_tag`](src.page_view_internal.h.md#node_tag), [`pv_col_widths`](src.page_view_internal.h.md#pv_col_widths)

---
