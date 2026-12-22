# `src/page_menu.c`

> Source: [src/page_menu.c:1](../../src/page_menu.c#L1) | language `c` | coverage 44.4% | [API index](../index.md)

page_menu (pm_) -- the right-click menu. spec/page_menu.md.

## Contents

- **Structs:** [`build`](#build)
- **Functions:** [`pm_build`](#pm_build), [`pm_place`](#pm_place), [`pm_row_y`](#pm_row_y), [`pm_takes`](#pm_takes), [`pm_row_at`](#pm_row_at), [`pm_step`](#pm_step)
- **Macros:** [`PM_QUOTE`](#pm_quote)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_page_menu_c__pm_row_at(["pm_row_at"])
    n_src_page_menu_c__pm_takes(["pm_takes"])
    n_src_page_menu_c__pm_step(["pm_step"])
    n_src_page_menu_c__pm_row_at --> n_src_page_menu_c__pm_takes
    n_src_page_menu_c__pm_step --> n_src_page_menu_c__pm_takes
```

## Structs

<a id="build"></a>

### `build`

`struct` | [src/page_menu.c:10](../../src/page_menu.c#L10)

```c
typedef struct build { pm_row *v; size_t n, cap; double h, max_h; int line; } build;
```

---

## Functions

<a id="pm_build"></a>

### `pm_build`

`function` | [src/page_menu.c:57](../../src/page_menu.c#L57)

```c
size_t pm_build(const pm_ctx *c, const pm_ext *x, size_t nx, double max_h, pm_row *out, size_t cap)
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

> **Inherited:** Documentation from [`pm_build`](#pm_build) (include/page_menu.h:51).

---

<a id="pm_place"></a>

### `pm_place`

`function` | [src/page_menu.c:112](../../src/page_menu.c#L112)

```c
void pm_place(double px, double py, double w, const pm_row *rows, size_t n, double bx, double by, double bw, double bh, pm_box *out)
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

> **Inherited:** Documentation from [`pm_place`](#pm_place) (include/page_menu.h:54).

---

<a id="pm_row_y"></a>

### `pm_row_y`

`function` | [src/page_menu.c:130](../../src/page_menu.c#L130)

```c
double pm_row_y(const pm_box *b, const pm_row *rows, size_t n, size_t i)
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

> **Inherited:** Documentation from [`pm_row_y`](#pm_row_y) (include/page_menu.h:58).

---

<a id="pm_takes"></a>

### `pm_takes`

`function` | [src/page_menu.c:136](../../src/page_menu.c#L136)

```c
int pm_takes(const pm_row *r)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `pm_row *` |  |  |

**Returns:** `int`

*Called by:* [`pm_row_at`](#pm_row_at), [`pm_step`](#pm_step)

---

<a id="pm_row_at"></a>

### `pm_row_at`

`function` | [src/page_menu.c:138](../../src/page_menu.c#L138)

```c
int pm_row_at(const pm_box *b, const pm_row *rows, size_t n, double x, double y)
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

*Calls:* [`pm_takes`](#pm_takes)

---

<a id="pm_step"></a>

### `pm_step`

`function` | [src/page_menu.c:149](../../src/page_menu.c#L149)

```c
int pm_step(const pm_row *rows, size_t n, int from, int dir)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rows` | `pm_row *` |  |  |
| `n` | `size_t` |  |  |
| `from` | `int` |  |  |
| `dir` | `int` |  |  |

**Returns:** `int`

*Calls:* [`pm_takes`](#pm_takes)

---

## Macros

<a id="pm_quote"></a>

### `PM_QUOTE`

`macro` | [src/page_menu.c:8](../../src/page_menu.c#L8)

```c
#define PM_QUOTE
```

---
