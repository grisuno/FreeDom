# `include/grid_tracks.h`

> Source: [include/grid_tracks.h:1](../../include/grid_tracks.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

Column track sizing by content (CSS Grid 1 sections 11.3 to 11.8).

Pure. spec/grid_tracks.md.

## Contents

- **Structs:** [`gtk_item`](#gtk_item)
- **Enums:** [`gtk_mode`](#gtk_mode)
- **Type Aliases:** [`span`](#span)
- **Functions:** [`gtk_needs`](#gtk_needs), [`gtk_columns`](#gtk_columns)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class gtk_mode
    <<enum>> gtk_mode
    class span
    <<type_alias>> span
    class gtk_item
    <<struct>> gtk_item
```

## Structs

<a id="gtk_item"></a>

### `gtk_item`

`struct` | [include/grid_tracks.h:24](../../include/grid_tracks.h#L24)

```c
typedef struct gtk_item
```

---

## Enums

<a id="gtk_mode"></a>

### `gtk_mode`

`enum` | [include/grid_tracks.h:18](../../include/grid_tracks.h#L18)

```c
typedef enum gtk_mode
```

---

## Type Aliases

<a id="span"></a>

### `span`

`type_alias` | [include/grid_tracks.h:23](../../include/grid_tracks.h#L23)

```c
typedef struct gtk_item { size_t col, span;
```

---

## Functions

<a id="gtk_needs"></a>

### `gtk_needs`

`function` | [include/grid_tracks.h:33](../../include/grid_tracks.h#L33)

```c
unsigned gtk_needs(gtk_mode mode, const int *track, const int *minv, size_t ntrack, size_t ncols, size_t col, size_t span);
```

Which contributions gtk_columns reads for an item spanning these tracks: bit 0 min, bit 1 max.

Measuring is what costs, so the caller asks first.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mode` | `gtk_mode` |  |  |
| `track` | `int *` |  |  |
| `minv` | `int *` |  |  |
| `ntrack` | `size_t` |  |  |
| `ncols` | `size_t` |  |  |
| `col` | `size_t` |  |  |
| `span` | `size_t` |  |  |

**Returns:** `unsigned`

*Called by:* [`grid_solve_columns`](gui.bui_minsize.c.md#grid_solve_columns)

---

<a id="gtk_columns"></a>

### `gtk_columns`

`function` | [include/grid_tracks.h:39](../../include/grid_tracks.h#L39)

```c
double gtk_columns(gtk_mode mode, double avail, size_t ncols, double gap, const int *track, const int *minv, size_t ntrack, const gtk_item *items, size_t nitems, int stretch, fx_justify justify, double *col_x, double *col_w)
```

Widths of `ncols` tracks into col_w and their left edges into col_x.

`stretch`: justify-content is normal, so what is left over widens the auto tracks; otherwise `justify` places the tracks in it. Returns the sum of tracks and gaps, or a negative number on a bad argument.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mode` | `gtk_mode` |  |  |
| `avail` | `double` |  |  |
| `ncols` | `size_t` |  |  |
| `gap` | `double` |  |  |
| `track` | `int *` |  |  |
| `minv` | `int *` |  |  |
| `ntrack` | `size_t` |  |  |
| `items` | `gtk_item *` |  |  |
| `nitems` | `size_t` |  |  |
| `stretch` | `int` |  |  |
| `justify` | `fx_justify` |  |  |
| `col_x` | `double *` |  |  |
| `col_w` | `double *` |  |  |

**Returns:** `double`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_grid_tracks.c.md#llvmfuzzertestoneinput), [`grid_solve_columns`](gui.bui_minsize.c.md#grid_solve_columns)

---
