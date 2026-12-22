# `include/border_collapse.h`

> Source: [include/border_collapse.h:1](../../include/border_collapse.h#L1) | language `h` | coverage 60.0% | [API index](../index.md)

border_collapse.h - conflict resolution of the collapsing border model (CSS 2.1 17.6.2).

## Contents

- **Structs:** [`bcl_side`](#bcl_side), [`bcl_cell`](#bcl_cell)
- **Functions:** [`bcl_resolve`](#bcl_resolve)
- **Macros:** [`BCL_MAX_SLOTS`](#bcl_max_slots)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class bcl_side
    <<struct>> bcl_side
    class bcl_cell
    <<struct>> bcl_cell
```

## Structs

<a id="bcl_side"></a>

### `bcl_side`

`struct` | [include/border_collapse.h:21](../../include/border_collapse.h#L21)

```c
typedef struct
```

---

<a id="bcl_cell"></a>

### `bcl_cell`

`struct` | [include/border_collapse.h:27](../../include/border_collapse.h#L27)

```c
typedef struct
```

---

## Functions

<a id="bcl_resolve"></a>

### `bcl_resolve`

`function` | [include/border_collapse.h:38](../../include/border_collapse.h#L38)

```c
int bcl_resolve(bcl_cell *cells, size_t n, const bcl_side *rows, int nrows, int ncols, const bcl_side table[4]);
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

---

## Macros

<a id="bcl_max_slots"></a>

### `BCL_MAX_SLOTS`

`macro` | [include/border_collapse.h:19](../../include/border_collapse.h#L19)

```c
#define BCL_MAX_SLOTS
```

Grid slots of the largest table resolved; a larger one keeps its own borders.

---
