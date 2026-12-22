# `src/table_layout.c`

> Source: [src/table_layout.c:1](../../src/table_layout.c#L1) | language `c` | coverage 80.0% | [API index](../index.md)

table_layout (tl_) -- see include/table_layout.h and spec/table_layout.md.

## Contents

- **Functions:** [`tl_intrinsic`](#tl_intrinsic), [`tl_columns`](#tl_columns), [`tl_columns_fixed`](#tl_columns_fixed), [`tl_fill_rows`](#tl_fill_rows)

## Functions

<a id="tl_intrinsic"></a>

### `tl_intrinsic`

`function` | [src/table_layout.c:78](../../src/table_layout.c#L78)

```c
void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap, double *min_total, double *max_total)
```

The table's min-content and max-content widths (columns plus gaps): what it contributes when it is itself a cell of an outer table.

Either output may be NULL. Both are 0 for an invalid ncols.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cells` | `tl_cell *` |  |  |
| `n` | `size_t` |  |  |
| `ncols` | `size_t` |  |  |
| `gap` | `double` |  |  |
| `min_total` | `double *` |  |  |
| `max_total` | `double *` |  |  |

> **Inherited:** Documentation from [`tl_intrinsic`](#tl_intrinsic) (include/table_layout.h:62).

---

<a id="tl_columns"></a>

### `tl_columns`

`function` | [src/table_layout.c:134](../../src/table_layout.c#L134)

```c
double tl_columns(const tl_cell *cells, size_t n, size_t ncols, double gap, double avail, double table_w, double *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cells` | `tl_cell *` |  |  |
| `n` | `size_t` |  |  |
| `ncols` | `size_t` |  |  |
| `gap` | `double` |  |  |
| `avail` | `double` |  |  |
| `table_w` | `double` |  |  |
| `out` | `double *` |  |  |

**Returns:** `double`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_table_layout.c.md#llvmfuzzertestoneinput), [`table_solve`](gui.bui_container.c.md#table_solve)

---

<a id="tl_columns_fixed"></a>

### `tl_columns_fixed`

`function` | [src/table_layout.c:210](../../src/table_layout.c#L210)

```c
double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap, double table_w, double *out)
```

`table-layout: fixed` (CSS 2.1 17.5.2.1) for a table of declared width table_w: only the cells passed -- the ones of the FIRST row -- say how wide a column is, by their declared width or percentage (a spanning cell shares it evenly); the columns nobody sized split what is left, and when every one is sized the surplus is shared in proportion.

No content is measured. Returns the table's used width: table_w, or more when the declared widths alone pass it. Same failure contract as tl_columns, and 0.0 too when table_w is not a finite width >= 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cells` | `tl_cell *` |  |  |
| `n` | `size_t` |  |  |
| `ncols` | `size_t` |  |  |
| `gap` | `double` |  |  |
| `table_w` | `double` |  |  |
| `out` | `double *` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`tl_columns_fixed`](#tl_columns_fixed) (include/table_layout.h:56).

---

<a id="tl_fill_rows"></a>

### `tl_fill_rows`

`function` | [src/table_layout.c:267](../../src/table_layout.c#L267)

```c
double tl_fill_rows(const double *y, const double *h, size_t n, double gap, double used_h, double fill_h, double *out_y, double *out_h)
```

Stretches a laid-out table of height used_h to fill_h (CSS 2.1 17.5.3): cell k covers [y[k], y[k] + h[k]] from the table's top, rows are the distinct tops, gap separates them.

The surplus goes to the rows in proportion to their height (evenly when all are empty) and the gaps stay. Writes the new edges to out_y/out_h (distinct from the inputs) and returns the new height; used_h, with nothing written, when there is no surplus or an input is not finite. O(n^3) worst case without allocating; n is one grid's cells (BT_MAX_CHILDREN).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `y` | `double *` |  |  |
| `h` | `double *` |  |  |
| `n` | `size_t` |  |  |
| `gap` | `double` |  |  |
| `used_h` | `double` |  |  |
| `fill_h` | `double` |  |  |
| `out_y` | `double *` |  |  |
| `out_h` | `double *` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`tl_fill_rows`](#tl_fill_rows) (include/table_layout.h:71).

---
