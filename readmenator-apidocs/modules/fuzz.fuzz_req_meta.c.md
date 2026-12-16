# `fuzz/fuzz_req_meta.c`

> Source: [fuzz/fuzz_req_meta.c:1](../../fuzz/fuzz_req_meta.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

Request metadata (spec/req_meta.md) over two hostile URLs.

Oracle: what is written is one header

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_req_meta_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp"]
    n_include_req_meta_h__rqm_origin["req_meta.rqm_origin"]
    n_include_req_meta_h__rqm_origin_of["req_meta.rqm_origin_of"]
    n_include_req_meta_h__rqm_referer_policy["req_meta.rqm_referer_policy"]
    n_include_req_meta_h__rqm_site_token["req_meta.rqm_site_token"]
    n_include_req_meta_h__rqm_take_dest["req_meta.rqm_take_dest"]
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_req_meta_c__rqm_referer["req_meta.rqm_referer"]
    n_src_req_meta_c__rqm_rp_from_html["req_meta.rqm_rp_from_html"]
    n_src_req_meta_c__rqm_rp_meta["req_meta.rqm_rp_meta"]
    n_src_req_meta_c__rqm_rp_parse["req_meta.rqm_rp_parse"]
    n_src_req_meta_c__rqm_site_of["req_meta.rqm_site_of"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_req_meta_c__LLVMFuzzerTestOneInput -.-> n_gui_bui_tabs_c__strcmp
    n_fuzz_fuzz_req_meta_c__LLVMFuzzerTestOneInput -.-> n_include_req_meta_h__rqm_origin
    n_fuzz_fuzz_req_meta_c__LLVMFuzzerTestOneInput -.-> n_include_req_meta_h__rqm_origin_of
    n_fuzz_fuzz_req_meta_c__LLVMFuzzerTestOneInput -.-> n_include_req_meta_h__rqm_referer_policy
    n_fuzz_fuzz_req_meta_c__LLVMFuzzerTestOneInput -.-> n_include_req_meta_h__rqm_site_token
    n_fuzz_fuzz_req_meta_c__LLVMFuzzerTestOneInput -.-> n_include_req_meta_h__rqm_take_dest
    n_fuzz_fuzz_req_meta_c__LLVMFuzzerTestOneInput -.-> n_src_css_color_c__strncmp
    n_fuzz_fuzz_req_meta_c__LLVMFuzzerTestOneInput -.-> n_src_req_meta_c__rqm_referer
    n_fuzz_fuzz_req_meta_c__LLVMFuzzerTestOneInput -.-> n_src_req_meta_c__rqm_rp_from_html
    n_fuzz_fuzz_req_meta_c__LLVMFuzzerTestOneInput -.-> n_src_req_meta_c__rqm_rp_meta
    n_fuzz_fuzz_req_meta_c__LLVMFuzzerTestOneInput -.-> n_src_req_meta_c__rqm_rp_parse
    n_fuzz_fuzz_req_meta_c__LLVMFuzzerTestOneInput -.-> n_src_req_meta_c__rqm_site_of
    n_fuzz_fuzz_req_meta_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_req_meta.c:19](../../fuzz/fuzz_req_meta.c#L19)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp), [`rqm_origin`](include.req_meta.h.md#rqm_origin), [`rqm_origin_of`](include.req_meta.h.md#rqm_origin_of), [`rqm_referer_policy`](include.req_meta.h.md#rqm_referer_policy), [`rqm_site_token`](include.req_meta.h.md#rqm_site_token), [`rqm_take_dest`](include.req_meta.h.md#rqm_take_dest), [`strncmp`](src.css_color.c.md#strncmp), [`rqm_referer`](src.req_meta.c.md#rqm_referer), [`rqm_rp_from_html`](src.req_meta.c.md#rqm_rp_from_html), [`rqm_rp_meta`](src.req_meta.c.md#rqm_rp_meta), [`rqm_rp_parse`](src.req_meta.c.md#rqm_rp_parse), [`rqm_site_of`](src.req_meta.c.md#rqm_site_of) and 1 more

---
