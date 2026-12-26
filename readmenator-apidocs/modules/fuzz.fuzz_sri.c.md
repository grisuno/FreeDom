# `fuzz/fuzz_sri.c`

> Source: [fuzz/fuzz_sri.c:1](../../fuzz/fuzz_sri.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

sri: no crash; a matching sha512 beside anything weaker admits, and a broken sha512 beside anything weaker refuses.

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_sri_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_sri_h__sri_hash_ok["sri.sri_hash_ok"]
    n_include_sri_h__sri_ok["sri.sri_ok"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_sri_c__LLVMFuzzerTestOneInput -.-> n_include_sri_h__sri_hash_ok
    n_fuzz_fuzz_sri_c__LLVMFuzzerTestOneInput -.-> n_include_sri_h__sri_ok
    n_fuzz_fuzz_sri_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_sri.c:9](../../fuzz/fuzz_sri.c#L9)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`sri_hash_ok`](include.sri.h.md#sri_hash_ok), [`sri_ok`](include.sri.h.md#sri_ok), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
