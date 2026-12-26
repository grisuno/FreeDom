# `src/clip_shape.c`

> Source: [src/clip_shape.c:1](../../src/clip_shape.c#L1) | language `c` | coverage 83.3% | [API index](../index.md)

clip_shape -- see include/clip_shape.h and spec/clip_shape.md.

## Contents

- **Functions:** [`csh_parse`](#csh_parse), [`csh_resolve`](#csh_resolve), [`csh_holds`](#csh_holds), [`csh_text_holds`](#csh_text_holds)
- **Macros:** [`COORD_MAX`](#coord_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_clip_shape_c__csh_text_holds(["csh_text_holds"])
    n_src_clip_shape_c__csh_holds(["csh_holds"])
    n_src_clip_shape_c__csh_parse(["csh_parse"])
    n_src_clip_shape_c__csh_resolve(["csh_resolve"])
    n_include_css_box_h__rectangle["css_box.rectangle"]
    n_src_file_grant_c__token["file_grant.token"]
    n_src_clip_shape_c__csh_text_holds --> n_src_clip_shape_c__csh_holds
    n_src_clip_shape_c__csh_text_holds --> n_src_clip_shape_c__csh_parse
    n_src_clip_shape_c__csh_text_holds --> n_src_clip_shape_c__csh_resolve
    n_src_clip_shape_c__csh_parse -.-> n_include_css_box_h__rectangle
    n_src_clip_shape_c__csh_parse -.-> n_src_file_grant_c__token
```

## Functions

<a id="csh_parse"></a>

### `csh_parse`

`function` | [src/clip_shape.c:201](../../src/clip_shape.c#L201)

```c
int csh_parse(const char *text, csh_shape *out)
```

1 and the shape, or 0: another function, bad syntax, too many points, text too long.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `out` | `csh_shape *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`csh_parse`](#csh_parse) (include/clip_shape.h:46).

*Calls:* [`rectangle`](include.css_box.h.md#rectangle), [`token`](src.file_grant.c.md#token)

*Called by:* [`csh_text_holds`](#csh_text_holds)

---

<a id="csh_resolve"></a>

### `csh_resolve`

`function` | [src/clip_shape.c:236](../../src/clip_shape.c#L236)

```c
void csh_resolve(const csh_shape *s, double w, double h, csh_path *out)
```

The shape on a box of w x h px, its origin at the border box's top left.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `csh_shape *` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `out` | `csh_path *` |  |  |

> **Inherited:** Documentation from [`csh_resolve`](#csh_resolve) (include/clip_shape.h:49).

*Called by:* [`csh_text_holds`](#csh_text_holds)

---

<a id="csh_holds"></a>

### `csh_holds`

`function` | [src/clip_shape.c:279](../../src/clip_shape.c#L279)

```c
int csh_holds(const csh_path *p, double x, double y)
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

> **Inherited:** Documentation from [`csh_holds`](#csh_holds) (include/clip_shape.h:52).

*Called by:* [`csh_text_holds`](#csh_text_holds)

---

<a id="csh_text_holds"></a>

### `csh_text_holds`

`function` | [src/clip_shape.c:306](../../src/clip_shape.c#L306)

```c
int csh_text_holds(const char *text, double w, double h, double x, double y)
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

> **Inherited:** Documentation from [`csh_text_holds`](#csh_text_holds) (include/clip_shape.h:55).

*Calls:* [`csh_holds`](#csh_holds), [`csh_parse`](#csh_parse), [`csh_resolve`](#csh_resolve)

---

## Macros

<a id="coord_max"></a>

### `COORD_MAX`

`macro` | [src/clip_shape.c:10](../../src/clip_shape.c#L10)

```c
#define COORD_MAX
```

---
