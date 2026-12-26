# `include/clip_shape.h`

> Source: [include/clip_shape.h:1](../../include/clip_shape.h#L1) | language `h` | coverage 77.8% | [API index](../index.md)

## Contents

- **Structs:** [`csh_len`](#csh_len), [`csh_path`](#csh_path)
- **Functions:** [`csh_parse`](#csh_parse), [`csh_resolve`](#csh_resolve), [`csh_holds`](#csh_holds), [`csh_text_holds`](#csh_text_holds)
- **Macros:** [`CSH_TEXT_MAX`](#csh_text_max), [`CSH_MAX_PTS`](#csh_max_pts)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class csh_len
    <<struct>> csh_len
    class csh_path
    <<struct>> csh_path
```

## Structs

<a id="csh_len"></a>

### `csh_len`

`struct` | [include/clip_shape.h:19](../../include/clip_shape.h#L19)

```c
typedef struct { double px, frac; } csh_len;
```

px from the box's border edge plus a fraction of its size, still unresolved.

---

<a id="csh_path"></a>

### `csh_path`

`struct` | [include/clip_shape.h:37](../../include/clip_shape.h#L37)

```c
typedef struct
```

Used values for one box: an ellipse (cx, cy, rx, ry), n points, or a rectangle from (x[0], y[0]) to (x[1], y[1]) with elliptical corners.

---

## Functions

<a id="csh_parse"></a>

### `csh_parse`

`function` | [include/clip_shape.h:46](../../include/clip_shape.h#L46)

```c
int csh_parse(const char *text, csh_shape *out);
```

1 and the shape, or 0: another function, bad syntax, too many points, text too long.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `out` | `csh_shape *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_clip_shape.c.md#llvmfuzzertestoneinput), [`expand_clip_path`](src.css_expand_fx.c.md#expand_clip_path)

---

<a id="csh_resolve"></a>

### `csh_resolve`

`function` | [include/clip_shape.h:49](../../include/clip_shape.h#L49)

```c
void csh_resolve(const csh_shape *s, double w, double h, csh_path *out);
```

The shape on a box of w x h px, its origin at the border box's top left.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `csh_shape *` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `out` | `csh_path *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_clip_shape.c.md#llvmfuzzertestoneinput)

---

<a id="csh_holds"></a>

### `csh_holds`

`function` | [include/clip_shape.h:52](../../include/clip_shape.h#L52)

```c
int csh_holds(const csh_path *p, double x, double y);
```

Whether (x, y) is inside.

An empty shape holds nothing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `csh_path *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_clip_shape.c.md#llvmfuzzertestoneinput)

---

<a id="csh_text_holds"></a>

### `csh_text_holds`

`function` | [include/clip_shape.h:55](../../include/clip_shape.h#L55)

```c
int csh_text_holds(const char *text, double w, double h, double x, double y);
```

The three in one, for a hit test: 1 when `text` is no shape (nothing is cut) or holds the point.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_clip_shape.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="csh_text_max"></a>

### `CSH_TEXT_MAX`

`macro` | [include/clip_shape.h:13](../../include/clip_shape.h#L13)

```c
#define CSH_TEXT_MAX
```

---

<a id="csh_max_pts"></a>

### `CSH_MAX_PTS`

`macro` | [include/clip_shape.h:14](../../include/clip_shape.h#L14)

```c
#define CSH_MAX_PTS
```

longest text kept, terminator included; past it the shape is not modelled

---
