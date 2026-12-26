# `include/hit_stack.h`

> Source: [include/hit_stack.h:1](../../include/hit_stack.h#L1) | language `h` | coverage 42.9% | [API index](../index.md)

## Contents

- **Structs:** [`hs_elem`](#hs_elem)
- **Type Aliases:** [`node`](#node)
- **Functions:** [`together`](#together), [`hs_pick`](#hs_pick)
- **Macros:** [`HS_MAX_ELEMS`](#hs_max_elems), [`HS_MAX_CHAIN`](#hs_max_chain)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class node
    <<type_alias>> node
    class hs_elem
    <<struct>> hs_elem
```

## Structs

<a id="hs_elem"></a>

### `hs_elem`

`struct` | [include/hit_stack.h:21](../../include/hit_stack.h#L21)

```c
typedef struct hs_elem
```

---

## Type Aliases

<a id="node"></a>

### `node`

`type_alias` | [include/hit_stack.h:20](../../include/hit_stack.h#L20)

```c
typedef struct hs_elem { dom_node_id node;
```

stacking ancestors compared per element; deeper ones tie by order

---

## Functions

<a id="together"></a>

### `together`

`function` | [include/hit_stack.h:40](../../include/hit_stack.h#L40)

```c
* do not fit shrink together (5.5). */ int hs_holds(double w, double h, const double radius[4], double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `5.5` |  |  |  |

**Returns:** `* do not fit shrink`

---

<a id="hs_pick"></a>

### `hs_pick`

`function` | [include/hit_stack.h:45](../../include/hit_stack.h#L45)

```c
size_t hs_pick(const hs_elem *e, size_t n, dom_node_id *out, size_t cap);
```

e[0,n) in tree order (a parent before its children, siblings in order).

Writes the nodes whose box holds the point, topmost first; returns how many (<= cap).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `hs_elem *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `dom_node_id *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_hit_stack.c.md#llvmfuzzertestoneinput), [`child_elements_at`](src.tab_child_point.c.md#child_elements_at)

---

## Macros

<a id="hs_max_elems"></a>

### `HS_MAX_ELEMS`

`macro` | [include/hit_stack.h:18](../../include/hit_stack.h#L18)

```c
#define HS_MAX_ELEMS
```

---

<a id="hs_max_chain"></a>

### `HS_MAX_CHAIN`

`macro` | [include/hit_stack.h:19](../../include/hit_stack.h#L19)

```c
#define HS_MAX_CHAIN
```

elements per query; later ones are ignored

---
