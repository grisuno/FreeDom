# `gui/bui_scaled.c`

> Source: [gui/bui_scaled.c:1](../../gui/bui_scaled.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

bui_scaled -- a picture resampled to its place on screen, retained across frames

## Contents

- **Structs:** [`scaled_key`](#scaled_key), [`scaled_copy`](#scaled_copy)
- **Type Aliases:** [`h`](#h), [`built`](#built)
- **Functions:** [`bui_draw_picture`](#bui_draw_picture)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class h
    <<type_alias>> h
    class scaled_key
    <<struct>> scaled_key
    class built
    <<type_alias>> built
    class scaled_copy
    <<struct>> scaled_copy
```

## Structs

<a id="scaled_key"></a>

### `scaled_key`

`struct` | [gui/bui_scaled.c:9](../../gui/bui_scaled.c#L9)

```c
typedef struct scaled_key
```

Everything the resampled pixels are a function of besides the picture itself, whose surface owns the copy: where the box falls inside its first pixel, its size, and the matrix the picture is drawn with.

Compared field by field; a NaN never equals.

---

<a id="scaled_copy"></a>

### `scaled_copy`

`struct` | [gui/bui_scaled.c:15](../../gui/bui_scaled.c#L15)

```c
typedef struct scaled_copy
```

---

## Type Aliases

<a id="h"></a>

### `h`

`type_alias` | [gui/bui_scaled.c:9](../../gui/bui_scaled.c#L9)

```c
typedef struct scaled_key { double x, y, w, h;
```

Everything the resampled pixels are a function of besides the picture itself, whose surface owns the copy: where the box falls inside its first pixel, its size, and the matrix the picture is drawn with.

Compared field by field; a NaN never equals.

---

<a id="built"></a>

### `built`

`type_alias` | [gui/bui_scaled.c:14](../../gui/bui_scaled.c#L14)

```c
typedef struct scaled_copy { scaled_key seen, built;
```

---

## Functions

<a id="bui_draw_picture"></a>

### `bui_draw_picture`

`function` | [gui/bui_scaled.c:75](../../gui/bui_scaled.c#L75)

```c
void bui_draw_picture(cairo_t *cr, cairo_surface_t *img, double nat_w, double nat_h, const cairo_matrix_t *box, double dw, double dh, int nearest)
```

Paints a picture of nat_w x nat_h under the current matrix, inside the clip already set: the box of dw x dh whose matrix was `box`.

On screen the resampled pixels are retained (spec/scaled_picture.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `img` | `cairo_surface_t *` |  |  |
| `nat_w` | `double` |  |  |
| `nat_h` | `double` |  |  |
| `box` | `cairo_matrix_t *` |  |  |
| `dw` | `double` |  |  |
| `dh` | `double` |  |  |
| `nearest` | `int` |  |  |

> **Inherited:** Documentation from [`bui_draw_picture`](#bui_draw_picture) (gui/bui_shared.h:702).

---
