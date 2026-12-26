# `fuzz/fuzz_url_clean.c`

> Source: [fuzz/fuzz_url_clean.c:1](../../fuzz/fuzz_url_clean.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

url_clean: no crash; the result is shorter, stable, and has the same path and fragment.

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_url_clean_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_url_clean_h__ucl_strip["url_clean.ucl_strip"]
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_url_clean_c__LLVMFuzzerTestOneInput -.-> n_include_url_clean_h__ucl_strip
    n_fuzz_fuzz_url_clean_c__LLVMFuzzerTestOneInput -.-> n_src_css_color_c__strncmp
    n_fuzz_fuzz_url_clean_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_url_clean.c:9](../../fuzz/fuzz_url_clean.c#L9)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`ucl_strip`](include.url_clean.h.md#ucl_strip), [`strncmp`](src.css_color.c.md#strncmp), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
