# `src/border_collapse.c`

> Source: [src/border_collapse.c:1](../../src/border_collapse.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

border_collapse.c - see border_collapse.h and spec/border_collapse.md.

## Contents

- **Functions:** [`bcl_winner`](#bcl_winner), [`bcl_resolve`](#bcl_resolve)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_border_collapse_c__bcl_resolve(["bcl_resolve"])
    n_src_border_collapse_c__bcl_winner(["bcl_winner"])
    n_include_border_collapse_h__bcl_side["border_collapse.bcl_side"]
    n_src_border_collapse_c__bcl_resolve --> n_src_border_collapse_c__bcl_winner
    n_src_border_collapse_c__bcl_resolve -.-> n_include_border_collapse_h__bcl_side
```

## Functions

<a id="bcl_winner"></a>

### `bcl_winner`

`function` | [src/border_collapse.c:16](../../src/border_collapse.c#L16)

```c
bcl_side bcl_winner(bcl_side a, bcl_side b)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `bcl_side` |  |  |
| `b` | `bcl_side` |  |  |

**Returns:** `bcl_side`

*Called by:* [`bcl_resolve`](#bcl_resolve)

---

<a id="bcl_resolve"></a>

### `bcl_resolve`

`function` | [src/border_collapse.c:36](../../src/border_collapse.c#L36)

```c
int bcl_resolve(bcl_cell *cells, size_t n, const bcl_side *rows, int nrows, int ncols, const bcl_side table[4])
```

Rewrites the sides of cells[0, n): the shared borders halved, the outer ones whole. rows holds the borders of nrows rows, four each.

Returns 1, or 0 with the cells untouched (too large, no memory, a cell out of the grid).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cells` | `bcl_cell *` |  |  |
| `n` | `size_t` |  |  |
| `rows` | `bcl_side *` |  |  |
| `nrows` | `int` |  |  |
| `ncols` | `int` |  |  |
| `table` | `bcl_side [4]` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`bcl_resolve`](#bcl_resolve) (include/border_collapse.h:38).

*Calls:* [`bcl_side`](include.border_collapse.h.md#bcl_side), [`bcl_winner`](#bcl_winner)

---
