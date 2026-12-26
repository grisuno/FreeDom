# `fuzz/fuzz_csp.c`

> Source: [fuzz/fuzz_csp.c:1](../../fuzz/fuzz_csp.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

csp: no crash; a policy added to a list never turns a refusal into a grant, and one that forbids scripts always refuses.

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_csp_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_csp_h__csp_headers_inline_attr_ok["csp.csp_headers_inline_attr_ok"]
    n_include_csp_h__csp_inline_attr_ok["csp.csp_inline_attr_ok"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_csp_c__LLVMFuzzerTestOneInput -.-> n_include_csp_h__csp_headers_inline_attr_ok
    n_fuzz_fuzz_csp_c__LLVMFuzzerTestOneInput -.-> n_include_csp_h__csp_inline_attr_ok
    n_fuzz_fuzz_csp_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_csp.c:10](../../fuzz/fuzz_csp.c#L10)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`csp_headers_inline_attr_ok`](include.csp.h.md#csp_headers_inline_attr_ok), [`csp_inline_attr_ok`](include.csp.h.md#csp_inline_attr_ok), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
