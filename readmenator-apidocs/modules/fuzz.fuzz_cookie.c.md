# `fuzz/fuzz_cookie.c`

> Source: [fuzz/fuzz_cookie.c:1](../../fuzz/fuzz_cookie.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_cookie_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_cookie_h__ck_clears["cookie.ck_clears"]
    n_include_cookie_h__ck_parse_line["cookie.ck_parse_line"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_cookie_c__LLVMFuzzerTestOneInput -.-> n_include_cookie_h__ck_clears
    n_fuzz_fuzz_cookie_c__LLVMFuzzerTestOneInput -.-> n_include_cookie_h__ck_parse_line
    n_fuzz_fuzz_cookie_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_cookie.c:28](../../fuzz/fuzz_cookie.c#L28)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`ck_clears`](include.cookie.h.md#ck_clears), [`ck_parse_line`](include.cookie.h.md#ck_parse_line), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
