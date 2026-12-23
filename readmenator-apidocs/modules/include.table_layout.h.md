# `include/table_layout.h`

> Source: [include/table_layout.h:1](../../include/table_layout.h#L1) | language `h` | coverage 66.7% | [API index](../index.md)

table_layout (tl_) -- used column widths of a table (automatic table layout).

## Contents

- **Structs:** [`tl_cell`](#tl_cell)
- **Type Aliases:** [`col`](#col)
- **Functions:** [`px`](#px), [`percentage`](#percentage), [`tl_columns_fixed`](#tl_columns_fixed), [`tl_intrinsic`](#tl_intrinsic), [`height`](#height), [`tl_fill_rows`](#tl_fill_rows)
- **Macros:** [`TL_MAX_COLS`](#tl_max_cols), [`TL_WIDTH_MAX`](#tl_width_max), [`TL_PER_MILLE`](#tl_per_mille)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class col
    <<type_alias>> col
    class tl_cell
    <<struct>> tl_cell
```

## Structs

<a id="tl_cell"></a>

### `tl_cell`

`struct` | [include/table_layout.h:28](../../include/table_layout.h#L28)

```c
typedef struct tl_cell
```

---

## Type Aliases

<a id="col"></a>

### `col`

`type_alias` | [include/table_layout.h:27](../../include/table_layout.h#L27)

```c
typedef struct tl_cell { int col;
```

#ifdef __cplusplus #error "Freedom is pure C11 by policy; C++ is not supported." #endif #include <stddef.h> /* Columns one table may have.

A table past this is laid out by the caller's fallback. #define TL_MAX_COLS 64u /* Largest width (px) any input may carry; larger values are capped. #define TL_WIDTH_MAX 1.0e9 /* A cell's percentage width is carried in per-mille; this is 100%. define TL_PER_MILLE 1000

---

## Functions

<a id="px"></a>

### `px`

`function` | [include/table_layout.h:41](../../include/table_layout.h#L41)

```c
* px (< 0 = auto: the table is as wide as its content, capped at avail). gap is the space * between adjacent columns. * * Returns 0.0 and writes nothing when out is NULL or ncols is 0 or above TL_MAX_
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `< 0` |  | `auto: the table is as wide as its content, capped at avail` |  |

**Returns:** `*`

---

<a id="percentage"></a>

### `percentage`

`function` | [include/table_layout.h:52](../../include/table_layout.h#L52)

```c
* percentage (a spanning cell shares it evenly);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `evenly` | `a spanning cell shares it` |  |  |

**Returns:** `*`

---

<a id="tl_columns_fixed"></a>

### `tl_columns_fixed`

`function` | [include/table_layout.h:56](../../include/table_layout.h#L56)

```c
double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap, double table_w, double *out);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_table_layout.c.md#llvmfuzzertestoneinput)

---

<a id="tl_intrinsic"></a>

### `tl_intrinsic`

`function` | [include/table_layout.h:62](../../include/table_layout.h#L62)

```c
void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap, double *min_total, double *max_total);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_table_layout.c.md#llvmfuzzertestoneinput)

---

<a id="height"></a>

### `height`

`function` | [include/table_layout.h:68](../../include/table_layout.h#L68)

```c
* in proportion to their height (evenly when they are all empty) and the gaps stay. fixed[k] says * that cell k declares a height (it fixes its row when it does not span);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `empty` | `evenly when they are all` |  |  |

**Returns:** `* in proportion to their`

---

<a id="tl_fill_rows"></a>

### `tl_fill_rows`

`function` | [include/table_layout.h:72](../../include/table_layout.h#L72)

```c
double tl_fill_rows(const double *y, const double *h, const unsigned char *fixed, size_t n, double gap, double used_h, double fill_h, double *out_y, double *out_h);
```

Stretches a laid-out table of height used_h to fill_h (CSS 2.1 17.5.3): cell k covers [y[k], y[k] + h[k]] from the table's top, rows are the distinct tops, gap separates them.

The surplus goes to the rows without a declared height -- to all of them when every row has one -- in proportion to their height (evenly when they are all empty) and the gaps stay. fixed[k] says that cell k declares a height (it fixes its row when it does not span); NULL = none does. Writes the new edges to out_y/out_h (distinct from the inputs) and returns the new height; used_h, with nothing written, when there is no surplus or an input is not finite. O(n^3) worst case without allocating; n is one grid's cells (BT_MAX_CHILDREN).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `y` | `double *` |  |  |
| `h` | `double *` |  |  |
| `fixed` | `unsigned char *` |  |  |
| `n` | `size_t` |  |  |
| `gap` | `double` |  |  |
| `used_h` | `double` |  |  |
| `fill_h` | `double` |  |  |
| `out_y` | `double *` |  |  |
| `out_h` | `double *` |  |  |

**Returns:** `double`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_table_layout.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="tl_max_cols"></a>

### `TL_MAX_COLS`

`macro` | [include/table_layout.h:20](../../include/table_layout.h#L20)

```c
#define TL_MAX_COLS
```

Columns one table may have.

A table past this is laid out by the caller's fallback.

---

<a id="tl_width_max"></a>

### `TL_WIDTH_MAX`

`macro` | [include/table_layout.h:23](../../include/table_layout.h#L23)

```c
#define TL_WIDTH_MAX
```

Largest width (px) any input may carry; larger values are capped.

---

<a id="tl_per_mille"></a>

### `TL_PER_MILLE`

`macro` | [include/table_layout.h:26](../../include/table_layout.h#L26)

```c
#define TL_PER_MILLE
```

A cell's percentage width is carried in per-mille; this is 100%.

---
