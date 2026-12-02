# `fuzz/fuzz_wasm.c`

> Source: [fuzz/fuzz_wasm.c:1](../../fuzz/fuzz_wasm.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

fuzz_wasm -- hostile bytes into WAMR's loader, then instantiate and run every nullary export under the same metering and memory cap the worker uses (spec/js_wasm.md).

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_wasm_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_wamr_glue_h__wg_engine_new["wamr_glue.wg_engine_new"]
    n_include_wamr_glue_h__wg_memory["wamr_glue.wg_memory"]
    n_include_wamr_glue_h__wg_quiet["wamr_glue.wg_quiet"]
    n_include_wamr_glue_h__wg_set_budget["wamr_glue.wg_set_budget"]
    n_fuzz_fuzz_wasm_c__LLVMFuzzerTestOneInput -.-> n_include_wamr_glue_h__wg_engine_new
    n_fuzz_fuzz_wasm_c__LLVMFuzzerTestOneInput -.-> n_include_wamr_glue_h__wg_memory
    n_fuzz_fuzz_wasm_c__LLVMFuzzerTestOneInput -.-> n_include_wamr_glue_h__wg_quiet
    n_fuzz_fuzz_wasm_c__LLVMFuzzerTestOneInput -.-> n_include_wamr_glue_h__wg_set_budget
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_wasm.c:14](../../fuzz/fuzz_wasm.c#L14)

```c
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`wg_engine_new`](include.wamr_glue.h.md#wg_engine_new), [`wg_memory`](include.wamr_glue.h.md#wg_memory), [`wg_quiet`](include.wamr_glue.h.md#wg_quiet), [`wg_set_budget`](include.wamr_glue.h.md#wg_set_budget)

---
