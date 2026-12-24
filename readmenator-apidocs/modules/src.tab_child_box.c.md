# `src/tab_child_box.c`

> Source: [src/tab_child_box.c:1](../../src/tab_child_box.c#L1) | language `c` | coverage 57.1% | [API index](../index.md)

## Contents

- **Structs:** [`cb_edges`](#cb_edges)
- **Type Aliases:** [`bt`](#bt)
- **Functions:** [`child_rect`](#child_rect)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`CB_DEPTH`](#cb_depth), [`CB_SIBLINGS`](#cb_siblings)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class bt
    <<type_alias>> bt
    class cb_edges
    <<struct>> cb_edges
```

## Structs

<a id="cb_edges"></a>

### `cb_edges`

`struct` | [src/tab_child_box.c:16](../../src/tab_child_box.c#L16)

```c
typedef struct cb_edges { int ml, mr, pl, pr, pt, bl, br, bt; } cb_edges;
```

---

## Type Aliases

<a id="bt"></a>

### `bt`

`type_alias` | [src/tab_child_box.c:15](../../src/tab_child_box.c#L15)

```c
typedef struct cb_edges { int ml, mr, pl, pr, pt, bl, br, bt;
```

earlier siblings looked at for the top of an empty block

---

## Functions

<a id="child_rect"></a>

### `child_rect`

`function` | [src/tab_child_box.c:137](../../src/tab_child_box.c#L137)

```c
int child_rect(void *ctx, dom_node_id h, jg_rect *out, int client[2])
```

jd_rect_fn: h's rect and, in client[2], its padding box (CSSOM View 7: 0 for an inline box).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `h` | `dom_node_id` |  |  |
| `out` | `jg_rect *` |  |  |
| `client` | `int [2]` |  |  |

**Returns:** `int`

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/tab_child_box.c:9](../../src/tab_child_box.c#L9)

```c
#define _GNU_SOURCE
```

tab_child_box -- the box of an element the layout gave none (spec/js_geom.md «Bloques sin caja»).

The painter registers a box only for what paints or moves something; a plain block reaches the
geometry table as the union of its text, 9 px wide where CSS 2.1 10.3.3 makes it as wide as its
container. A page that measures its container to size a carousel, a canvas or a virtual list read
that 9. The answer is worked out when a script asks, from the nearest laid-out ancestor.

---

<a id="cb_depth"></a>

### `CB_DEPTH`

`macro` | [src/tab_child_box.c:13](../../src/tab_child_box.c#L13)

```c
#define CB_DEPTH
```

---

<a id="cb_siblings"></a>

### `CB_SIBLINGS`

`macro` | [src/tab_child_box.c:14](../../src/tab_child_box.c#L14)

```c
#define CB_SIBLINGS
```

boxless ancestors climbed

---
