# `fuzz/fuzz_file_picker.c`

> Source: [fuzz/fuzz_file_picker.c:1](../../fuzz/fuzz_file_picker.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

libFuzzer harness for file_picker (spec/file_picker.md): hostile names, accept lists and windows.

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_file_picker_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_file_picker_h__fpk_accepts["file_picker.fpk_accepts"]
    n_include_file_picker_h__fpk_build["file_picker.fpk_build"]
    n_include_file_picker_h__fpk_cmp["file_picker.fpk_cmp"]
    n_include_file_picker_h__fpk_join["file_picker.fpk_join"]
    n_include_file_picker_h__fpk_label["file_picker.fpk_label"]
    n_include_file_picker_h__fpk_parent["file_picker.fpk_parent"]
    n_include_file_picker_h__fpk_scroll["file_picker.fpk_scroll"]
    n_include_file_picker_h__fpk_type["file_picker.fpk_type"]
    n_src_file_picker_c__fpk_hit["file_picker.fpk_hit"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_file_picker_c__LLVMFuzzerTestOneInput -.-> n_include_file_picker_h__fpk_accepts
    n_fuzz_fuzz_file_picker_c__LLVMFuzzerTestOneInput -.-> n_include_file_picker_h__fpk_build
    n_fuzz_fuzz_file_picker_c__LLVMFuzzerTestOneInput -.-> n_include_file_picker_h__fpk_cmp
    n_fuzz_fuzz_file_picker_c__LLVMFuzzerTestOneInput -.-> n_include_file_picker_h__fpk_join
    n_fuzz_fuzz_file_picker_c__LLVMFuzzerTestOneInput -.-> n_include_file_picker_h__fpk_label
    n_fuzz_fuzz_file_picker_c__LLVMFuzzerTestOneInput -.-> n_include_file_picker_h__fpk_parent
    n_fuzz_fuzz_file_picker_c__LLVMFuzzerTestOneInput -.-> n_include_file_picker_h__fpk_scroll
    n_fuzz_fuzz_file_picker_c__LLVMFuzzerTestOneInput -.-> n_include_file_picker_h__fpk_type
    n_fuzz_fuzz_file_picker_c__LLVMFuzzerTestOneInput -.-> n_src_file_picker_c__fpk_hit
    n_fuzz_fuzz_file_picker_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_file_picker.c:11](../../fuzz/fuzz_file_picker.c#L11)

```c
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`fpk_accepts`](include.file_picker.h.md#fpk_accepts), [`fpk_build`](include.file_picker.h.md#fpk_build), [`fpk_cmp`](include.file_picker.h.md#fpk_cmp), [`fpk_join`](include.file_picker.h.md#fpk_join), [`fpk_label`](include.file_picker.h.md#fpk_label), [`fpk_parent`](include.file_picker.h.md#fpk_parent), [`fpk_scroll`](include.file_picker.h.md#fpk_scroll), [`fpk_type`](include.file_picker.h.md#fpk_type), [`fpk_hit`](src.file_picker.c.md#fpk_hit), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
