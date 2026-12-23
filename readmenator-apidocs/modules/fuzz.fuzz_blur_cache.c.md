# `fuzz/fuzz_blur_cache.c`

> Source: [fuzz/fuzz_blur_cache.c:1](../../fuzz/fuzz_blur_cache.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

fuzz_blur_cache -- every answer of the cache equals a blur made from scratch (spec/blur_cache.md).

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_blur_cache_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_blur_cache_h__bbc_blur["blur_cache.bbc_blur"]
    n_include_blur_cache_h__bbc_bytes["blur_cache.bbc_bytes"]
    n_include_blur_cache_h__bbc_free["blur_cache.bbc_free"]
    n_include_blur_cache_h__bbc_new["blur_cache.bbc_new"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_blur_cache_c__LLVMFuzzerTestOneInput -.-> n_include_blur_cache_h__bbc_blur
    n_fuzz_fuzz_blur_cache_c__LLVMFuzzerTestOneInput -.-> n_include_blur_cache_h__bbc_bytes
    n_fuzz_fuzz_blur_cache_c__LLVMFuzzerTestOneInput -.-> n_include_blur_cache_h__bbc_free
    n_fuzz_fuzz_blur_cache_c__LLVMFuzzerTestOneInput -.-> n_include_blur_cache_h__bbc_new
    n_fuzz_fuzz_blur_cache_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_blur_cache.c:8](../../fuzz/fuzz_blur_cache.c#L8)

```c
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`bbc_blur`](include.blur_cache.h.md#bbc_blur), [`bbc_bytes`](include.blur_cache.h.md#bbc_bytes), [`bbc_free`](include.blur_cache.h.md#bbc_free), [`bbc_new`](include.blur_cache.h.md#bbc_new), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
