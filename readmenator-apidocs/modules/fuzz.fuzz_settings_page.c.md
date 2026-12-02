# `fuzz/fuzz_settings_page.c`

> Source: [fuzz/fuzz_settings_page.c:1](../../fuzz/fuzz_settings_page.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

libFuzzer harness for settings_page + about_page (spec/settings_page.md,

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_about_page_h__ab_canonical["about_page.ab_canonical"]
    n_include_about_page_h__ab_query_len["about_page.ab_query_len"]
    n_include_settings_page_h__stp_parse["settings_page.stp_parse"]
    n_include_settings_page_h__stp_render["settings_page.stp_render"]
    n_src_about_page_c__ab_classify["about_page.ab_classify"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput -.-> n_include_about_page_h__ab_canonical
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput -.-> n_include_about_page_h__ab_query_len
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput -.-> n_include_settings_page_h__stp_parse
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput -.-> n_include_settings_page_h__stp_render
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput -.-> n_src_about_page_c__ab_classify
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_settings_page.c:18](../../fuzz/fuzz_settings_page.c#L18)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`ab_canonical`](include.about_page.h.md#ab_canonical), [`ab_query_len`](include.about_page.h.md#ab_query_len), [`stp_parse`](include.settings_page.h.md#stp_parse), [`stp_render`](include.settings_page.h.md#stp_render), [`ab_classify`](src.about_page.c.md#ab_classify), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
