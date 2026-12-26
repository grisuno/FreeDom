# `fuzz/fuzz_clip_shape.c`

> Source: [fuzz/fuzz_clip_shape.c:1](../../fuzz/fuzz_clip_shape.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

clip_shape (spec/clip_shape.md): hostile text.

Oracle: a held point lies inside the bounds of the resolved shape, and the one-call form agrees with the three steps.

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_clip_shape_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_clip_shape_h__csh_holds["clip_shape.csh_holds"]
    n_include_clip_shape_h__csh_parse["clip_shape.csh_parse"]
    n_include_clip_shape_h__csh_resolve["clip_shape.csh_resolve"]
    n_include_clip_shape_h__csh_text_holds["clip_shape.csh_text_holds"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_clip_shape_c__LLVMFuzzerTestOneInput -.-> n_include_clip_shape_h__csh_holds
    n_fuzz_fuzz_clip_shape_c__LLVMFuzzerTestOneInput -.-> n_include_clip_shape_h__csh_parse
    n_fuzz_fuzz_clip_shape_c__LLVMFuzzerTestOneInput -.-> n_include_clip_shape_h__csh_resolve
    n_fuzz_fuzz_clip_shape_c__LLVMFuzzerTestOneInput -.-> n_include_clip_shape_h__csh_text_holds
    n_fuzz_fuzz_clip_shape_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_clip_shape.c:10](../../fuzz/fuzz_clip_shape.c#L10)

```c
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`csh_holds`](include.clip_shape.h.md#csh_holds), [`csh_parse`](include.clip_shape.h.md#csh_parse), [`csh_resolve`](include.clip_shape.h.md#csh_resolve), [`csh_text_holds`](include.clip_shape.h.md#csh_text_holds), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
