# `fuzz/fuzz_web_store.c`

> Source: [fuzz/fuzz_web_store.c:1](../../fuzz/fuzz_web_store.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_web_store_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_web_store_h__cws_crx_id["web_store.cws_crx_id"]
    n_include_web_store_h__cws_crx_url["web_store.cws_crx_url"]
    n_include_web_store_h__cws_item_id["web_store.cws_item_id"]
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_shims_top_layer_js__check["top_layer.check"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_web_store_c__cws_crx_verify["web_store.cws_crx_verify"]
    n_fuzz_fuzz_web_store_c__LLVMFuzzerTestOneInput -.-> n_include_web_store_h__cws_crx_id
    n_fuzz_fuzz_web_store_c__LLVMFuzzerTestOneInput -.-> n_include_web_store_h__cws_crx_url
    n_fuzz_fuzz_web_store_c__LLVMFuzzerTestOneInput -.-> n_include_web_store_h__cws_item_id
    n_fuzz_fuzz_web_store_c__LLVMFuzzerTestOneInput -.-> n_src_css_color_c__strncmp
    n_fuzz_fuzz_web_store_c__LLVMFuzzerTestOneInput -.-> n_src_shims_top_layer_js__check
    n_fuzz_fuzz_web_store_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
    n_fuzz_fuzz_web_store_c__LLVMFuzzerTestOneInput -.-> n_src_web_store_c__cws_crx_verify
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_web_store.c:18](../../fuzz/fuzz_web_store.c#L18)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`cws_crx_id`](include.web_store.h.md#cws_crx_id), [`cws_crx_url`](include.web_store.h.md#cws_crx_url), [`cws_item_id`](include.web_store.h.md#cws_item_id), [`strncmp`](src.css_color.c.md#strncmp), [`check`](src.shims.top_layer.js.md#check), [`memcpy`](src.wamr_glue.c.md#memcpy), [`cws_crx_verify`](src.web_store.c.md#cws_crx_verify)

---
