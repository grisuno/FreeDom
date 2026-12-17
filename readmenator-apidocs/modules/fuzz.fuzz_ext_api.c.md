# `fuzz/fuzz_ext_api.c`

> Source: [fuzz/fuzz_ext_api.c:1](../../fuzz/fuzz_ext_api.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Structs:** [`kv`](#kv)
- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp"]
    n_include_ext_api_h__xa_add_ext["ext_api.xa_add_ext"]
    n_include_ext_api_h__xa_call["ext_api.xa_call"]
    n_include_ext_api_h__xa_free["ext_api.xa_free"]
    n_include_ext_api_h__xa_new["ext_api.xa_new"]
    n_include_ext_api_h__xa_result_free["ext_api.xa_result_free"]
    n_include_ext_api_h__xa_scripts_manifest["ext_api.xa_scripts_manifest"]
    n_include_ext_api_h__xa_set_tabs["ext_api.xa_set_tabs"]
    n_include_ext_api_h__xa_storage_restore["ext_api.xa_storage_restore"]
    n_include_json_lite_h__jsl_free["json_lite.jsl_free"]
    n_include_json_lite_h__jsl_len["json_lite.jsl_len"]
    n_include_json_lite_h__jsl_parse["json_lite.jsl_parse"]
    n_include_json_lite_h__jsl_root["json_lite.jsl_root"]
    n_src_css_atrule_c__css_defang_origin["css_atrule.css_defang_origin"]
    n_src_ext_api_c__xa_storage_dump["ext_api.xa_storage_dump"]
    n_src_ext_api_c__xa_wire["ext_api.xa_wire"]
    n_src_json_lite_c__jsl_type_of["json_lite.jsl_type_of"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_gui_bui_tabs_c__strcmp
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_include_ext_api_h__xa_add_ext
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_include_ext_api_h__xa_call
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_include_ext_api_h__xa_free
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_include_ext_api_h__xa_new
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_include_ext_api_h__xa_result_free
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_include_ext_api_h__xa_scripts_manifest
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_include_ext_api_h__xa_set_tabs
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_include_ext_api_h__xa_storage_restore
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_include_json_lite_h__jsl_free
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_include_json_lite_h__jsl_len
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_include_json_lite_h__jsl_parse
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_include_json_lite_h__jsl_root
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_src_css_atrule_c__css_defang_origin
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_src_ext_api_c__xa_storage_dump
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_src_ext_api_c__xa_wire
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_src_json_lite_c__jsl_type_of
    n_fuzz_fuzz_ext_api_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="kv"></a>

### `kv`

`struct` | [fuzz/fuzz_ext_api.c:24](../../fuzz/fuzz_ext_api.c#L24)

```c
typedef struct { char k; int v; int on; } kv;
```

---

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_ext_api.c:45](../../fuzz/fuzz_ext_api.c#L45)

```c
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp), [`xa_add_ext`](include.ext_api.h.md#xa_add_ext), [`xa_call`](include.ext_api.h.md#xa_call), [`xa_free`](include.ext_api.h.md#xa_free), [`xa_new`](include.ext_api.h.md#xa_new), [`xa_result_free`](include.ext_api.h.md#xa_result_free), [`xa_scripts_manifest`](include.ext_api.h.md#xa_scripts_manifest), [`xa_set_tabs`](include.ext_api.h.md#xa_set_tabs), [`xa_storage_restore`](include.ext_api.h.md#xa_storage_restore), [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_len`](include.json_lite.h.md#jsl_len), [`jsl_parse`](include.json_lite.h.md#jsl_parse) and 6 more

---
