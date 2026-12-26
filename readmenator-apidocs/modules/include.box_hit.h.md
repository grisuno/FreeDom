# `include/box_hit.h`

> Source: [include/box_hit.h:1](../../include/box_hit.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Structs:** [`bh_rect`](#bh_rect)
- **Type Aliases:** [`h`](#h)
- **Functions:** [`bh_pick_rect`](#bh_pick_rect)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class h
    <<type_alias>> h
    class bh_rect
    <<struct>> bh_rect
```

## Structs

<a id="bh_rect"></a>

### `bh_rect`

`struct` | [include/box_hit.h:17](../../include/box_hit.h#L17)

```c
typedef struct bh_rect
```

---

## Type Aliases

<a id="h"></a>

### `h`

`type_alias` | [include/box_hit.h:16](../../include/box_hit.h#L16)

```c
typedef struct bh_rect { double x, y, w, h;
```

box_hit -- which element a point targets when no text fragment is under it (spec/box_hit.md).

Pure: rects in, one node out.

---

## Functions

<a id="bh_pick_rect"></a>

### `bh_pick_rect`

`function` `const` | [include/box_hit.h:38](../../include/box_hit.h#L38)

```c
const bh_rect *bh_pick_rect(const bh_rect *r, size_t n, double px, double py, const int *parent, const int *level, size_t nparent);
```

The rect itself (NULL: none).

With [`level`](include.freebug.h.md#fb_entry-level) (one per box: 0 in flow, its z-index otherwise, one up from 0 when it is not negative) the answer is the box painted last, not the smallest: a descendant over its ancestor, then the level the two branches have below their common ancestor, then the later box.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `bh_rect *` |  |  |
| `n` | `size_t` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |
| `parent` | `int *` |  |  |
| `level` | `int *` |  |  |
| `nparent` | `size_t` |  |  |

**Returns:** `bh_rect *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_box_hit.c.md#llvmfuzzertestoneinput)

---
