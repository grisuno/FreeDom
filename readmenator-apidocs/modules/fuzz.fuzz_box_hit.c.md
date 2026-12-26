# `fuzz/fuzz_box_hit.c`

> Source: [fuzz/fuzz_box_hit.c:1](../../fuzz/fuzz_box_hit.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`MAXR`](#maxr)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_box_hit_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_box_hit_h__bh_pick_rect["box_hit.bh_pick_rect"]
    n_src_box_hit_c__bh_pick["box_hit.bh_pick"]
    n_src_box_hit_c__bh_pick_tree["box_hit.bh_pick_tree"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_box_hit_c__LLVMFuzzerTestOneInput -.-> n_include_box_hit_h__bh_pick_rect
    n_fuzz_fuzz_box_hit_c__LLVMFuzzerTestOneInput -.-> n_src_box_hit_c__bh_pick
    n_fuzz_fuzz_box_hit_c__LLVMFuzzerTestOneInput -.-> n_src_box_hit_c__bh_pick_tree
    n_fuzz_fuzz_box_hit_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_box_hit.c:22](../../fuzz/fuzz_box_hit.c#L22)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`bh_pick_rect`](include.box_hit.h.md#bh_pick_rect), [`bh_pick`](src.box_hit.c.md#bh_pick), [`bh_pick_tree`](src.box_hit.c.md#bh_pick_tree), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="maxr"></a>

### `MAXR`

`macro` | [fuzz/fuzz_box_hit.c:13](../../fuzz/fuzz_box_hit.c#L13)

```c
#define MAXR
```

---
