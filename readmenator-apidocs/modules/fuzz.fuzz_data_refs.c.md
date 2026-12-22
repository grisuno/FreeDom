# `fuzz/fuzz_data_refs.c`

> Source: [fuzz/fuzz_data_refs.c:1](../../fuzz/fuzz_data_refs.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

data_refs over hostile sheet text.

Oracle: expanding every reference of the result again and lifting it once more gives the same text and the same table.

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_data_refs_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_data_refs_h__dr_clear["data_refs.dr_clear"]
    n_include_data_refs_h__dr_expand["data_refs.dr_expand"]
    n_include_data_refs_h__dr_find["data_refs.dr_find"]
    n_include_data_refs_h__dr_lift["data_refs.dr_lift"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_data_refs_c__LLVMFuzzerTestOneInput -.-> n_include_data_refs_h__dr_clear
    n_fuzz_fuzz_data_refs_c__LLVMFuzzerTestOneInput -.-> n_include_data_refs_h__dr_expand
    n_fuzz_fuzz_data_refs_c__LLVMFuzzerTestOneInput -.-> n_include_data_refs_h__dr_find
    n_fuzz_fuzz_data_refs_c__LLVMFuzzerTestOneInput -.-> n_include_data_refs_h__dr_lift
    n_fuzz_fuzz_data_refs_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_data_refs.c:11](../../fuzz/fuzz_data_refs.c#L11)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`dr_clear`](include.data_refs.h.md#dr_clear), [`dr_expand`](include.data_refs.h.md#dr_expand), [`dr_find`](include.data_refs.h.md#dr_find), [`dr_lift`](include.data_refs.h.md#dr_lift), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
