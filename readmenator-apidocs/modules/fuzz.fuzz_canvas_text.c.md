# `fuzz/fuzz_canvas_text.c`

> Source: [fuzz/fuzz_canvas_text.c:1](../../fuzz/fuzz_canvas_text.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`CHECK`](#check)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_canvas_text_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_fuzz_fuzz_canvas_text_c__CHECK(["CHECK"])
    n_include_canvas_text_h__cvt_check["canvas_text.cvt_check"]
    n_include_canvas_text_h__cvt_layout["canvas_text.cvt_layout"]
    n_include_canvas_text_h__cvt_req_ok["canvas_text.cvt_req_ok"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_canvas_text_c__LLVMFuzzerTestOneInput --> n_fuzz_fuzz_canvas_text_c__CHECK
    n_fuzz_fuzz_canvas_text_c__LLVMFuzzerTestOneInput -.-> n_include_canvas_text_h__cvt_check
    n_fuzz_fuzz_canvas_text_c__LLVMFuzzerTestOneInput -.-> n_include_canvas_text_h__cvt_layout
    n_fuzz_fuzz_canvas_text_c__LLVMFuzzerTestOneInput -.-> n_include_canvas_text_h__cvt_req_ok
    n_fuzz_fuzz_canvas_text_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_canvas_text.c:31](../../fuzz/fuzz_canvas_text.c#L31)

```c
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`CHECK`](#check), [`cvt_check`](include.canvas_text.h.md#cvt_check), [`cvt_layout`](include.canvas_text.h.md#cvt_layout), [`cvt_req_ok`](include.canvas_text.h.md#cvt_req_ok), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="check"></a>

### `CHECK`

`macro` | [fuzz/fuzz_canvas_text.c:14](../../fuzz/fuzz_canvas_text.c#L14)

```c
#define CHECK(c)
```

*Called by:* [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

---
