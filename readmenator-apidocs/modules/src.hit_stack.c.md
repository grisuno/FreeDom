# `src/hit_stack.c`

> Source: [src/hit_stack.c:1](../../src/hit_stack.c#L1) | language `c` | coverage 42.9% | [API index](../index.md)

## Contents

- **Structs:** [`hs_key`](#hs_key), [`hs_chain`](#hs_chain)
- **Type Aliases:** [`k`](#k)
- **Functions:** [`hs_holds`](#hs_holds), [`hs_pick`](#hs_pick)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class hs_key
    <<struct>> hs_key
    class hs_key_rank
    <<type_alias>> hs_key_rank
    class k
    <<type_alias>> k
    class hs_chain
    <<struct>> hs_chain
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_hit_stack_c__hs_pick(["hs_pick"])
    n_gui_bui_events_c__over["bui_events.over"]
    n_src_hit_stack_c__hs_pick -.-> n_gui_bui_events_c__over
```

## Structs

<a id="hs_key"></a>

### `hs_key`

`struct` | [src/hit_stack.c:9](../../src/hit_stack.c#L9)

```c
typedef struct hs_key { int rank; int z; size_t order; } hs_key;
```

One step of an element's paint position inside its enclosing stacking context.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`rank`](#hs_key-rank) | type_alias | One step of an element's paint position inside its enclosing stacking context. |

<a id="hs_key-rank"></a>

#### `hs_key.rank`

`type_alias` | [src/hit_stack.c:9](../../src/hit_stack.c#L9)

```c
typedef struct hs_key { int rank;
```

One step of an element's paint position inside its enclosing stacking context.

---

<a id="hs_chain"></a>

### `hs_chain`

`struct` | [src/hit_stack.c:12](../../src/hit_stack.c#L12)

```c
typedef struct hs_chain { hs_key k[HS_MAX_CHAIN + 1]; size_t n; } hs_chain;
```

---

## Type Aliases

<a id="k"></a>

### `k`

`type_alias` | [src/hit_stack.c:11](../../src/hit_stack.c#L11)

```c
typedef struct hs_chain { hs_key k[HS_MAX_CHAIN + 1];
```

---

## Functions

<a id="hs_holds"></a>

### `hs_holds`

`function` | [src/hit_stack.c:57](../../src/hit_stack.c#L57)

```c
int hs_holds(double w, double h, const double radius[4], double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `radius` | `double [4]` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="hs_pick"></a>

### `hs_pick`

`function` | [src/hit_stack.c:88](../../src/hit_stack.c#L88)

```c
size_t hs_pick(const hs_elem *e, size_t n, dom_node_id *out, size_t cap)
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

> **Inherited:** Documentation from [`hs_pick`](#hs_pick) (include/hit_stack.h:45).

*Calls:* [`over`](gui.bui_events.c.md#over)

---
