# `fuzz/fuzz_box_tree.c`

> Source: [fuzz/fuzz_box_tree.c:1](../../fuzz/fuzz_box_tree.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

Hostile box trees (any parent graph, cycles included) through the positioned paint

## Contents

- **Functions:** [`order`](#order), [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`FB_MAX`](#fb_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_box_tree_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_box_tree_h__bt_abs_auto_offset["box_tree.bt_abs_auto_offset"]
    n_include_box_tree_h__bt_behind_count["box_tree.bt_behind_count"]
    n_include_box_tree_h__bt_behind_root["box_tree.bt_behind_root"]
    n_include_box_tree_h__bt_fixed_pinned["box_tree.bt_fixed_pinned"]
    n_src_box_tree_c__bt_resolve_positioning_ex["box_tree.bt_resolve_positioning_ex"]
    n_fuzz_fuzz_box_tree_c__LLVMFuzzerTestOneInput -.-> n_include_box_tree_h__bt_abs_auto_offset
    n_fuzz_fuzz_box_tree_c__LLVMFuzzerTestOneInput -.-> n_include_box_tree_h__bt_behind_count
    n_fuzz_fuzz_box_tree_c__LLVMFuzzerTestOneInput -.-> n_include_box_tree_h__bt_behind_root
    n_fuzz_fuzz_box_tree_c__LLVMFuzzerTestOneInput -.-> n_include_box_tree_h__bt_fixed_pinned
    n_fuzz_fuzz_box_tree_c__LLVMFuzzerTestOneInput -.-> n_src_box_tree_c__bt_resolve_positioning_ex
```

## Functions

<a id="order"></a>

### `order`

`function` | [fuzz/fuzz_box_tree.c:12](../../fuzz/fuzz_box_tree.c#L12)

```c
* order (spec/compositor.md "Anidado"): the output is a permutation of the positioned * boxes, and a non-negative box always follows its out-of-flow stacking-context ancestors * when no cycle hides th
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Anidado` | `spec/compositor.md " "` |  |  |

**Returns:** `the output is a permutation of the positioned * boxes, and a non-negative box always follows its out-of-flow stacking-context ancestors * when no cycle hides th`

---

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_box_tree.c:17](../../fuzz/fuzz_box_tree.c#L17)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

Hostile box trees (any parent graph, cycles included) through the positioned paint order (spec/compositor.md "Anidado"): the output is a permutation of the positioned boxes, and a non-negative box always follows its out-of-flow stacking-context ancestors when no cycle hides them. bt_fixed_pinned is checked against a reference: on an acyclic chain a box is pinned iff some fixed box on its chain has no capturing ancestor (a transform or a filter); a cycle or a dangling link is never pinned.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`bt_abs_auto_offset`](include.box_tree.h.md#bt_abs_auto_offset), [`bt_behind_count`](include.box_tree.h.md#bt_behind_count), [`bt_behind_root`](include.box_tree.h.md#bt_behind_root), [`bt_fixed_pinned`](include.box_tree.h.md#bt_fixed_pinned), [`bt_resolve_positioning_ex`](src.box_tree.c.md#bt_resolve_positioning_ex)

---

## Macros

<a id="fb_max"></a>

### `FB_MAX`

`macro` | [fuzz/fuzz_box_tree.c:9](../../fuzz/fuzz_box_tree.c#L9)

```c
#define FB_MAX
```

---
