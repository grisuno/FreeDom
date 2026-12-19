# `src/flat_tree.c`

> Source: [src/flat_tree.c:1](../../src/flat_tree.c#L1) | language `c` | coverage 40.0% | [API index](../index.md)

## Contents

- **Structs:** [`ft_move`](#ft_move), [`ft_moves`](#ft_moves)
- **Functions:** [`ft_project`](#ft_project), [`ft_restore`](#ft_restore)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class ft_move
    <<struct>> ft_move
    class ft_moves
    <<struct>> ft_moves
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_flat_tree_c__ft_project(["ft_project"])
    n_src_flat_tree_c__ft_restore(["ft_restore"])
    n_include_flat_tree_h__ft_is_top["flat_tree.ft_is_top"]
    n_src_flat_tree_c__ft_project --> n_src_flat_tree_c__ft_restore
    n_src_flat_tree_c__ft_project -.-> n_include_flat_tree_h__ft_is_top
```

## Structs

<a id="ft_move"></a>

### `ft_move`

`struct` | [src/flat_tree.c:9](../../src/flat_tree.c#L9)

```c
typedef struct ft_move
```

---

<a id="ft_moves"></a>

### `ft_moves`

`struct` | [src/flat_tree.c:13](../../src/flat_tree.c#L13)

```c
struct ft_moves
```

---

## Functions

<a id="ft_project"></a>

### `ft_project`

`function` | [src/flat_tree.c:109](../../src/flat_tree.c#L109)

```c
ft_moves *ft_project(lxb_dom_node_t *root)
```

Projects every host under root.

Returns the undo record, NULL when nothing moved (no shadow root, or out of memory: the tree is then untouched).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` | `lxb_dom_node_t *` |  |  |

**Returns:** `ft_moves *`

> **Inherited:** Documentation from [`ft_project`](#ft_project) (include/flat_tree.h:40).

*Calls:* [`ft_is_top`](include.flat_tree.h.md#ft_is_top), [`ft_restore`](#ft_restore)

---

<a id="ft_restore"></a>

### `ft_restore`

`function` | [src/flat_tree.c:124](../../src/flat_tree.c#L124)

```c
void ft_restore(ft_moves *r)
```

Puts every node back and frees m.

NULL is a no-op.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `ft_moves *` |  |  |

> **Inherited:** Documentation from [`ft_restore`](#ft_restore) (include/flat_tree.h:43).

*Called by:* [`ft_project`](#ft_project)

---
