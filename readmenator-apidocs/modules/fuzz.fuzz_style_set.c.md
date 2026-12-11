# `fuzz/fuzz_style_set.c`

> Source: [fuzz/fuzz_style_set.c:1](../../fuzz/fuzz_style_set.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

libFuzzer: sts_keep_mask over hostile texts (spec/style_set.md).

The input is split on 0x00 into up to 64 texts; the mask must equal a naive quadratic oracle and the count must match.

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_style_set_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_style_set_h__sts_keep_mask["style_set.sts_keep_mask"]
    n_fuzz_fuzz_style_set_c__LLVMFuzzerTestOneInput -.-> n_include_style_set_h__sts_keep_mask
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_style_set.c:25](../../fuzz/fuzz_style_set.c#L25)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`sts_keep_mask`](include.style_set.h.md#sts_keep_mask)

---
