# `src/pv_cols.c`

> Source: [src/pv_cols.c:1](../../src/pv_cols.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

pv_cols.c - `<col>`/`<colgroup>` widths (CSS 2.1 17.3, spec/table_layout.md).

## Contents

- **Structs:** [`col_width`](#col_width)
- **Functions:** [`pv_col_widths`](#pv_col_widths)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_cols_c__pv_col_widths(["pv_col_widths"])
    n_src_page_view_internal_h__cell_span_attr["page_view_internal.cell_span_attr"]
    n_src_page_view_internal_h__node_tag["page_view_internal.node_tag"]
    n_src_pv_cols_c__pv_col_widths -.-> n_src_page_view_internal_h__cell_span_attr
    n_src_pv_cols_c__pv_col_widths -.-> n_src_page_view_internal_h__node_tag
```

## Structs

<a id="col_width"></a>

### `col_width`

`struct` | [src/pv_cols.c:10](../../src/pv_cols.c#L10)

```c
typedef struct { int px, pct; } col_width; /* px of the column (its cells' border box), or per-mille */
```

---

## Functions

<a id="pv_col_widths"></a>

### `pv_col_widths`

`function` | [src/pv_cols.c:76](../../src/pv_cols.c#L76)

```c
void pv_col_widths(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache)
```

Hands the widths of table's <col>s to the cells of its first row (pv_cols.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `table` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

> **Inherited:** Documentation from [`pv_col_widths`](#pv_col_widths) (src/page_view_internal.h:866).

*Calls:* [`cell_span_attr`](src.page_view_internal.h.md#cell_span_attr), [`node_tag`](src.page_view_internal.h.md#node_tag)

---
