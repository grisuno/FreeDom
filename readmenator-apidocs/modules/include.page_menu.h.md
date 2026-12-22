# `include/page_menu.h`

> Source: [include/page_menu.h:1](../../include/page_menu.h#L1) | language `h` | coverage 38.9% | [API index](../index.md)

## Contents

- **Structs:** [`pm_ctx`](#pm_ctx), [`pm_ext`](#pm_ext), [`pm_row`](#pm_row), [`pm_box`](#pm_box)
- **Enums:** [`pm_action`](#pm_action)
- **Type Aliases:** [`image_fetchable`](#image_fetchable), [`ext`](#ext), [`action`](#action), [`row_h`](#row_h)
- **Functions:** [`pm_build`](#pm_build), [`pm_place`](#pm_place), [`pm_row_y`](#pm_row_y), [`pm_row_at`](#pm_row_at), [`pm_takes`](#pm_takes), [`pm_step`](#pm_step)
- **Macros:** [`PM_MAX_ROWS`](#pm_max_rows), [`PM_PAD`](#pm_pad)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class pm_action
    <<enum>> pm_action
    class image_fetchable
    <<type_alias>> image_fetchable
    class pm_ctx
    <<struct>> pm_ctx
    class ext
    <<type_alias>> ext
    class pm_ext
    <<struct>> pm_ext
    class action
    <<type_alias>> action
    class pm_row
    <<struct>> pm_row
    class row_h
    <<type_alias>> row_h
    class pm_box
    <<struct>> pm_box
```

## Structs

<a id="pm_ctx"></a>

### `pm_ctx`

`struct` | [include/page_menu.h:28](../../include/page_menu.h#L28)

```c
typedef struct pm_ctx
```

What is under the pointer.

Strings may be NULL; every flag 0 = no.

---

<a id="pm_ext"></a>

### `pm_ext`

`struct` `const` | [include/page_menu.h:37](../../include/page_menu.h#L37)

```c
typedef struct pm_ext { int ext; const char *name; const xu_row *rows; size_t n; } pm_ext;
```

One extension's rows (xu_rows).

---

<a id="pm_row"></a>

### `pm_row`

`struct` | [include/page_menu.h:39](../../include/page_menu.h#L39)

```c
typedef struct pm_row
```

---

<a id="pm_box"></a>

### `pm_box`

`struct` | [include/page_menu.h:48](../../include/page_menu.h#L48)

```c
typedef struct pm_box { double x, y, w, h, row_h; } pm_box;
```

---

## Enums

<a id="pm_action"></a>

### `pm_action`

`enum` | [include/page_menu.h:18](../../include/page_menu.h#L18)

```c
typedef enum pm_action
```

---

## Type Aliases

<a id="image_fetchable"></a>

### `image_fetchable`

`type_alias` | [include/page_menu.h:28](../../include/page_menu.h#L28)

```c
typedef struct pm_ctx { int link, link_fetchable, image, image_fetchable;
```

What is under the pointer.

Strings may be NULL; every flag 0 = no.

---

<a id="ext"></a>

### `ext`

`type_alias` `const` | [include/page_menu.h:37](../../include/page_menu.h#L37)

```c
typedef struct pm_ext { int ext;
```

One extension's rows (xu_rows).

---

<a id="action"></a>

### `action`

`type_alias` | [include/page_menu.h:38](../../include/page_menu.h#L38)

```c
typedef struct pm_row { pm_action action;
```

---

<a id="row_h"></a>

### `row_h`

`type_alias` | [include/page_menu.h:47](../../include/page_menu.h#L47)

```c
typedef struct pm_box { double x, y, w, h, row_h;
```

---

## Functions

<a id="pm_build"></a>

### `pm_build`

`function` | [include/page_menu.h:51](../../include/page_menu.h#L51)

```c
size_t pm_build(const pm_ctx *c, const pm_ext *x, size_t nx, double max_h, pm_row *out, size_t cap);
```

The rows, at most cap and at most what fits in max_h.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `pm_ctx *` |  |  |
| `x` | `pm_ext *` |  |  |
| `nx` | `size_t` |  |  |
| `max_h` | `double` |  |  |
| `out` | `pm_row *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="pm_place"></a>

### `pm_place`

`function` | [include/page_menu.h:54](../../include/page_menu.h#L54)

```c
void pm_place(double px, double py, double w, const pm_row *rows, size_t n, double bx, double by, double bw, double bh, pm_box *out);
```

A menu w wide opened at (px, py) inside the bounds.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `px` | `double` |  |  |
| `py` | `double` |  |  |
| `w` | `double` |  |  |
| `rows` | `pm_row *` |  |  |
| `n` | `size_t` |  |  |
| `bx` | `double` |  |  |
| `by` | `double` |  |  |
| `bw` | `double` |  |  |
| `bh` | `double` |  |  |
| `out` | `pm_box *` |  |  |

---

<a id="pm_row_y"></a>

### `pm_row_y`

`function` | [include/page_menu.h:58](../../include/page_menu.h#L58)

```c
double pm_row_y(const pm_box *b, const pm_row *rows, size_t n, size_t i);
```

The top of row i (n: the bottom of the last) and the row under a point (-1: none to take).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `pm_box *` |  |  |
| `rows` | `pm_row *` |  |  |
| `n` | `size_t` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `double`

*Called by:* [`pagemenu_paint`](gui.bui_pagemenu.c.md#pagemenu_paint)

---

<a id="pm_row_at"></a>

### `pm_row_at`

`function` | [include/page_menu.h:59](../../include/page_menu.h#L59)

```c
int pm_row_at(const pm_box *b, const pm_row *rows, size_t n, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `pm_box *` |  |  |
| `rows` | `pm_row *` |  |  |
| `n` | `size_t` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

*Called by:* [`pagemenu_motion`](gui.bui_pagemenu.c.md#pagemenu_motion), [`pagemenu_press`](gui.bui_pagemenu.c.md#pagemenu_press)

---

<a id="pm_takes"></a>

### `pm_takes`

`function` | [include/page_menu.h:60](../../include/page_menu.h#L60)

```c
int pm_takes(const pm_row *r);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `pm_row *` |  |  |

**Returns:** `int`

*Called by:* [`pagemenu_paint`](gui.bui_pagemenu.c.md#pagemenu_paint)

---

<a id="pm_step"></a>

### `pm_step`

`function` | [include/page_menu.h:61](../../include/page_menu.h#L61)

```c
int pm_step(const pm_row *rows, size_t n, int from, int dir);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rows` | `pm_row *` |  |  |
| `n` | `size_t` |  |  |
| `from` | `int` |  |  |
| `dir` | `int` |  |  |

**Returns:** `int`

*Called by:* [`pagemenu_key`](gui.bui_pagemenu.c.md#pagemenu_key)

---

## Macros

<a id="pm_max_rows"></a>

### `PM_MAX_ROWS`

`macro` | [include/page_menu.h:12](../../include/page_menu.h#L12)

```c
#define PM_MAX_ROWS
```

---

<a id="pm_pad"></a>

### `PM_PAD`

`macro` | [include/page_menu.h:16](../../include/page_menu.h#L16)

```c
#define PM_PAD
```

---
