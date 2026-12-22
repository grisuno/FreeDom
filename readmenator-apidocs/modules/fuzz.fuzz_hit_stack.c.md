# `fuzz/fuzz_hit_stack.c`

> Source: [fuzz/fuzz_hit_stack.c:1](../../fuzz/fuzz_hit_stack.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`MAXE`](#maxe)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_hit_stack_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_hit_stack_h__hs_pick["hit_stack.hs_pick"]
    n_fuzz_fuzz_hit_stack_c__LLVMFuzzerTestOneInput -.-> n_include_hit_stack_h__hs_pick
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_hit_stack.c:14](../../fuzz/fuzz_hit_stack.c#L14)

```c
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`hs_pick`](include.hit_stack.h.md#hs_pick)

---

## Macros

<a id="maxe"></a>

### `MAXE`

`macro` | [fuzz/fuzz_hit_stack.c:12](../../fuzz/fuzz_hit_stack.c#L12)

```c
#define MAXE
```

---
