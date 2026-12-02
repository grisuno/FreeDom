# `include/box_hit.h`

> Source: [include/box_hit.h:1](../../include/box_hit.h#L1) | language `h` | coverage 33.3% | [API index](../index.md)

## Contents

- **Structs:** [`bh_rect`](#bh_rect)
- **Type Aliases:** [`h`](#h)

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
