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
    n_include_settings_page_h__stp_build["settings_page.stp_build"]
    n_include_settings_page_h__stp_build_unlock["settings_page.stp_build_unlock"]
    n_include_settings_page_h__stp_find["settings_page.stp_find"]
    n_include_settings_page_h__stp_hit["settings_page.stp_hit"]
    n_include_settings_page_h__stp_step["settings_page.stp_step"]
    n_src_about_page_c__ab_classify["about_page.ab_classify"]
    n_src_settings_page_c__stp_cat_from_query["settings_page.stp_cat_from_query"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput -.-> n_include_about_page_h__ab_canonical
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput -.-> n_include_about_page_h__ab_query_len
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput -.-> n_include_settings_page_h__stp_build
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput -.-> n_include_settings_page_h__stp_build_unlock
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput -.-> n_include_settings_page_h__stp_find
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput -.-> n_include_settings_page_h__stp_hit
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput -.-> n_include_settings_page_h__stp_step
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput -.-> n_src_about_page_c__ab_classify
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput -.-> n_src_settings_page_c__stp_cat_from_query
    n_fuzz_fuzz_settings_page_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_settings_page.c:31](../../fuzz/fuzz_settings_page.c#L31)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`ab_canonical`](include.about_page.h.md#ab_canonical), [`ab_query_len`](include.about_page.h.md#ab_query_len), [`stp_build`](include.settings_page.h.md#stp_build), [`stp_build_unlock`](include.settings_page.h.md#stp_build_unlock), [`stp_find`](include.settings_page.h.md#stp_find), [`stp_hit`](include.settings_page.h.md#stp_hit), [`stp_step`](include.settings_page.h.md#stp_step), [`ab_classify`](src.about_page.c.md#ab_classify), [`stp_cat_from_query`](src.settings_page.c.md#stp_cat_from_query), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
