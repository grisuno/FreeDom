# `src/grid_tracks.c`

> Source: [src/grid_tracks.c:1](../../src/grid_tracks.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Structs:** [`gtk_track`](#gtk_track)
- **Enums:** [`size_kind`](#size_kind)
- **Type Aliases:** [`hi`](#hi)
- **Functions:** [`gtk_needs`](#gtk_needs), [`gtk_columns`](#gtk_columns)
- **Macros:** [`GTK_INF`](#gtk_inf), [`GTK_EPS`](#gtk_eps)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class size_kind
    <<enum>> size_kind
    class hi
    <<type_alias>> hi
    class gtk_track
    <<struct>> gtk_track
```

## Structs

<a id="gtk_track"></a>

### `gtk_track`

`struct` | [src/grid_tracks.c:10](../../src/grid_tracks.c#L10)

```c
typedef struct gtk_track
```

---

## Enums

<a id="size_kind"></a>

### `size_kind`

`enum` | [src/grid_tracks.c:8](../../src/grid_tracks.c#L8)

```c
typedef enum size_kind { SK_PX, SK_AUTO, SK_MIN, SK_MAX, SK_FR } size_kind;
```

---

## Type Aliases

<a id="hi"></a>

### `hi`

`type_alias` | [src/grid_tracks.c:9](../../src/grid_tracks.c#L9)

```c
typedef struct gtk_track { size_kind lo, hi;
```

---

## Functions

<a id="gtk_needs"></a>

### `gtk_needs`

`function` | [src/grid_tracks.c:52](../../src/grid_tracks.c#L52)

```c
unsigned gtk_needs(gtk_mode mode, const int *track, const int *minv, size_t ntrack, size_t ncols, size_t col, size_t span)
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

> **Inherited:** Documentation from [`gtk_needs`](#gtk_needs) (include/grid_tracks.h:33).

---

<a id="gtk_columns"></a>

### `gtk_columns`

`function` | [src/grid_tracks.c:140](../../src/grid_tracks.c#L140)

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

> **Inherited:** Documentation from [`gtk_columns`](#gtk_columns) (include/grid_tracks.h:39).

---

## Macros

<a id="gtk_inf"></a>

### `GTK_INF`

`macro` | [src/grid_tracks.c:5](../../src/grid_tracks.c#L5)

```c
#define GTK_INF
```

---

<a id="gtk_eps"></a>

### `GTK_EPS`

`macro` | [src/grid_tracks.c:6](../../src/grid_tracks.c#L6)

```c
#define GTK_EPS
```

---
