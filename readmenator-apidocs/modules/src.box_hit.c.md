# `src/box_hit.c`

> Source: [src/box_hit.c:1](../../src/box_hit.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Functions:** [`bh_pick_rect`](#bh_pick_rect), [`bh_pick_tree`](#bh_pick_tree), [`bh_pick`](#bh_pick)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_box_hit_c__bh_pick_tree(["bh_pick_tree"])
    n_src_box_hit_c__bh_pick_rect(["bh_pick_rect"])
    n_src_box_hit_c__bh_pick(["bh_pick"])
    n_src_box_hit_c__bh_pick_tree --> n_src_box_hit_c__bh_pick_rect
    n_src_box_hit_c__bh_pick --> n_src_box_hit_c__bh_pick_tree
```

## Functions

<a id="bh_pick_rect"></a>

### `bh_pick_rect`

`function` `const` | [src/box_hit.c:40](../../src/box_hit.c#L40)

```c
const bh_rect *bh_pick_rect(const bh_rect *r, size_t n, double px, double py, const int *parent, size_t nparent)
```

The rect itself (NULL: none).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `bh_rect *` |  |  |
| `n` | `size_t` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |
| `parent` | `int *` |  |  |
| `nparent` | `size_t` |  |  |

**Returns:** `bh_rect *`

> **Inherited:** Documentation from [`bh_pick_rect`](#bh_pick_rect) (include/box_hit.h:36).

*Called by:* [`bh_pick_tree`](#bh_pick_tree)

---

<a id="bh_pick_tree"></a>

### `bh_pick_tree`

`function` | [src/box_hit.c:52](../../src/box_hit.c#L52)

```c
dom_node_id bh_pick_tree(const bh_rect *r, size_t n, double px, double py, const int *parent, size_t nparent)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `bh_rect *` |  |  |
| `n` | `size_t` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |
| `parent` | `int *` |  |  |
| `nparent` | `size_t` |  |  |

**Returns:** `dom_node_id`

*Calls:* [`bh_pick_rect`](#bh_pick_rect)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_box_hit.c.md#llvmfuzzertestoneinput), [`bh_pick`](#bh_pick)

---

<a id="bh_pick"></a>

### `bh_pick`

`function` | [src/box_hit.c:58](../../src/box_hit.c#L58)

```c
dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `bh_rect *` |  |  |
| `n` | `size_t` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `dom_node_id`

*Calls:* [`bh_pick_tree`](#bh_pick_tree)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_box_hit.c.md#llvmfuzzertestoneinput)

---
