# `fuzz/fuzz_text_codec.c`

> Source: [fuzz/fuzz_text_codec.c:1](../../fuzz/fuzz_text_codec.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_text_codec_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_text_codec_h__tcd_scrub["text_codec.tcd_scrub"]
    n_src_text_codec_c__tcd_decode["text_codec.tcd_decode"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_text_codec_c__LLVMFuzzerTestOneInput -.-> n_include_text_codec_h__tcd_scrub
    n_fuzz_fuzz_text_codec_c__LLVMFuzzerTestOneInput -.-> n_src_text_codec_c__tcd_decode
    n_fuzz_fuzz_text_codec_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_text_codec.c:28](../../fuzz/fuzz_text_codec.c#L28)

```c
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`tcd_scrub`](include.text_codec.h.md#tcd_scrub), [`tcd_decode`](src.text_codec.c.md#tcd_decode), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
