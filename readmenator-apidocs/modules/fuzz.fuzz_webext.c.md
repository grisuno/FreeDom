# `fuzz/fuzz_webext.c`

> Source: [fuzz/fuzz_webext.c:1](../../fuzz/fuzz_webext.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_webext_h__wx_buf_add["webext.wx_buf_add"]
    n_include_webext_h__wx_buf_free["webext.wx_buf_free"]
    n_include_webext_h__wx_buf_init["webext.wx_buf_init"]
    n_include_webext_h__wx_buf_take["webext.wx_buf_take"]
    n_include_webext_h__wx_cscript_applies["webext.wx_cscript_applies"]
    n_include_webext_h__wx_empty_bundle["webext.wx_empty_bundle"]
    n_include_webext_h__wx_ext_url["webext.wx_ext_url"]
    n_include_webext_h__wx_glob["webext.wx_glob"]
    n_include_webext_h__wx_i18n_expand["webext.wx_i18n_expand"]
    n_include_webext_h__wx_js_program_ch["webext.wx_js_program_ch"]
    n_include_webext_h__wx_js_world["webext.wx_js_world"]
    n_include_webext_h__wx_manifest_free["webext.wx_manifest_free"]
    n_include_webext_h__wx_match_pattern["webext.wx_match_pattern"]
    n_include_webext_h__wx_path_ok["webext.wx_path_ok"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_webext_c__wx_bundle_decode["webext.wx_bundle_decode"]
    n_src_webext_c__wx_cscripts_parse["webext.wx_cscripts_parse"]
    n_src_webext_c__wx_manifest_parse["webext.wx_manifest_parse"]
    n_tools_css_props_py__cstr["css_props.cstr"]
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_include_webext_h__wx_buf_add
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_include_webext_h__wx_buf_free
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_include_webext_h__wx_buf_init
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_include_webext_h__wx_buf_take
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_include_webext_h__wx_cscript_applies
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_include_webext_h__wx_empty_bundle
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_include_webext_h__wx_ext_url
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_include_webext_h__wx_glob
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_include_webext_h__wx_i18n_expand
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_include_webext_h__wx_js_program_ch
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_include_webext_h__wx_js_world
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_include_webext_h__wx_manifest_free
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_include_webext_h__wx_match_pattern
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_include_webext_h__wx_path_ok
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_src_webext_c__wx_bundle_decode
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_src_webext_c__wx_cscripts_parse
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_src_webext_c__wx_manifest_parse
    n_fuzz_fuzz_webext_c__LLVMFuzzerTestOneInput -.-> n_tools_css_props_py__cstr
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_webext.c:41](../../fuzz/fuzz_webext.c#L41)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`wx_buf_add`](include.webext.h.md#wx_buf_add), [`wx_buf_free`](include.webext.h.md#wx_buf_free), [`wx_buf_init`](include.webext.h.md#wx_buf_init), [`wx_buf_take`](include.webext.h.md#wx_buf_take), [`wx_cscript_applies`](include.webext.h.md#wx_cscript_applies), [`wx_empty_bundle`](include.webext.h.md#wx_empty_bundle), [`wx_ext_url`](include.webext.h.md#wx_ext_url), [`wx_glob`](include.webext.h.md#wx_glob), [`wx_i18n_expand`](include.webext.h.md#wx_i18n_expand), [`wx_js_program_ch`](include.webext.h.md#wx_js_program_ch), [`wx_js_world`](include.webext.h.md#wx_js_world), [`wx_manifest_free`](include.webext.h.md#wx_manifest_free) and 7 more

---
