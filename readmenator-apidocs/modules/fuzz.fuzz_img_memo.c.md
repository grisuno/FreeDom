# `fuzz/fuzz_img_memo.c`

> Source: [fuzz/fuzz_img_memo.c:1](../../fuzz/fuzz_img_memo.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_img_memo_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_img_memo_h__imc_bytes["img_memo.imc_bytes"]
    n_include_img_memo_h__imc_clear["img_memo.imc_clear"]
    n_include_img_memo_h__imc_count["img_memo.imc_count"]
    n_include_img_memo_h__imc_free["img_memo.imc_free"]
    n_include_img_memo_h__imc_get["img_memo.imc_get"]
    n_include_img_memo_h__imc_new["img_memo.imc_new"]
    n_include_img_memo_h__imc_put["img_memo.imc_put"]
    n_fuzz_fuzz_img_memo_c__LLVMFuzzerTestOneInput -.-> n_include_img_memo_h__imc_bytes
    n_fuzz_fuzz_img_memo_c__LLVMFuzzerTestOneInput -.-> n_include_img_memo_h__imc_clear
    n_fuzz_fuzz_img_memo_c__LLVMFuzzerTestOneInput -.-> n_include_img_memo_h__imc_count
    n_fuzz_fuzz_img_memo_c__LLVMFuzzerTestOneInput -.-> n_include_img_memo_h__imc_free
    n_fuzz_fuzz_img_memo_c__LLVMFuzzerTestOneInput -.-> n_include_img_memo_h__imc_get
    n_fuzz_fuzz_img_memo_c__LLVMFuzzerTestOneInput -.-> n_include_img_memo_h__imc_new
    n_fuzz_fuzz_img_memo_c__LLVMFuzzerTestOneInput -.-> n_include_img_memo_h__imc_put
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_img_memo.c:14](../../fuzz/fuzz_img_memo.c#L14)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`imc_bytes`](include.img_memo.h.md#imc_bytes), [`imc_clear`](include.img_memo.h.md#imc_clear), [`imc_count`](include.img_memo.h.md#imc_count), [`imc_free`](include.img_memo.h.md#imc_free), [`imc_get`](include.img_memo.h.md#imc_get), [`imc_new`](include.img_memo.h.md#imc_new), [`imc_put`](include.img_memo.h.md#imc_put)

---
