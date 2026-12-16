# `fuzz/fuzz_fmp4.c`

> Source: [fuzz/fuzz_fmp4.c:1](../../fuzz/fuzz_fmp4.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`QUOTA`](#quota)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_fmp4_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_mse_store_h__mst_close["mse_store.mst_close"]
    n_include_mse_store_h__mst_find["mse_store.mst_find"]
    n_include_mse_store_h__mst_open["mse_store.mst_open"]
    n_include_mse_store_h__mst_ranges["mse_store.mst_ranges"]
    n_include_mse_store_h__mst_remove["mse_store.mst_remove"]
    n_src_fmp4_c__f4_next["fmp4.f4_next"]
    n_src_mse_store_c__mst_add["mse_store.mst_add"]
    n_src_mse_store_c__mst_set_init["mse_store.mst_set_init"]
    n_fuzz_fuzz_fmp4_c__LLVMFuzzerTestOneInput -.-> n_include_mse_store_h__mst_close
    n_fuzz_fuzz_fmp4_c__LLVMFuzzerTestOneInput -.-> n_include_mse_store_h__mst_find
    n_fuzz_fuzz_fmp4_c__LLVMFuzzerTestOneInput -.-> n_include_mse_store_h__mst_open
    n_fuzz_fuzz_fmp4_c__LLVMFuzzerTestOneInput -.-> n_include_mse_store_h__mst_ranges
    n_fuzz_fuzz_fmp4_c__LLVMFuzzerTestOneInput -.-> n_include_mse_store_h__mst_remove
    n_fuzz_fuzz_fmp4_c__LLVMFuzzerTestOneInput -.-> n_src_fmp4_c__f4_next
    n_fuzz_fuzz_fmp4_c__LLVMFuzzerTestOneInput -.-> n_src_mse_store_c__mst_add
    n_fuzz_fuzz_fmp4_c__LLVMFuzzerTestOneInput -.-> n_src_mse_store_c__mst_set_init
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_fmp4.c:18](../../fuzz/fuzz_fmp4.c#L18)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`mst_close`](include.mse_store.h.md#mst_close), [`mst_find`](include.mse_store.h.md#mst_find), [`mst_open`](include.mse_store.h.md#mst_open), [`mst_ranges`](include.mse_store.h.md#mst_ranges), [`mst_remove`](include.mse_store.h.md#mst_remove), [`f4_next`](src.fmp4.c.md#f4_next), [`mst_add`](src.mse_store.c.md#mst_add), [`mst_set_init`](src.mse_store.c.md#mst_set_init)

---

## Macros

<a id="quota"></a>

### `QUOTA`

`macro` | [fuzz/fuzz_fmp4.c:16](../../fuzz/fuzz_fmp4.c#L16)

```c
#define QUOTA
```

---
