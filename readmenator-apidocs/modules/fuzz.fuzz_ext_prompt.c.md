# `fuzz/fuzz_ext_prompt.c`

> Source: [fuzz/fuzz_ext_prompt.c:1](../../fuzz/fuzz_ext_prompt.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

libFuzzer: ext_prompt, addon_api and load_status over hostile text and geometry.

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_ext_prompt_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_addon_api_h__aap_origin_ok["addon_api.aap_origin_ok"]
    n_include_addon_api_h__aap_parse["addon_api.aap_parse"]
    n_include_ext_prompt_h__xpr_build["ext_prompt.xpr_build"]
    n_include_ext_prompt_h__xpr_hit["ext_prompt.xpr_hit"]
    n_include_load_status_h__lds_step["load_status.lds_step"]
    n_include_load_status_h__lds_text["load_status.lds_text"]
    n_src_box_style_c__take["box_style.take"]
    n_src_shims_clone_js__of_plain["clone.of.plain"]
    n_src_shims_streams_js__readable["streams.readable"]
    n_fuzz_fuzz_ext_prompt_c__LLVMFuzzerTestOneInput -.-> n_include_addon_api_h__aap_origin_ok
    n_fuzz_fuzz_ext_prompt_c__LLVMFuzzerTestOneInput -.-> n_include_addon_api_h__aap_parse
    n_fuzz_fuzz_ext_prompt_c__LLVMFuzzerTestOneInput -.-> n_include_ext_prompt_h__xpr_build
    n_fuzz_fuzz_ext_prompt_c__LLVMFuzzerTestOneInput -.-> n_include_ext_prompt_h__xpr_hit
    n_fuzz_fuzz_ext_prompt_c__LLVMFuzzerTestOneInput -.-> n_include_load_status_h__lds_step
    n_fuzz_fuzz_ext_prompt_c__LLVMFuzzerTestOneInput -.-> n_include_load_status_h__lds_text
    n_fuzz_fuzz_ext_prompt_c__LLVMFuzzerTestOneInput -.-> n_src_box_style_c__take
    n_fuzz_fuzz_ext_prompt_c__LLVMFuzzerTestOneInput -.-> n_src_shims_clone_js__of_plain
    n_fuzz_fuzz_ext_prompt_c__LLVMFuzzerTestOneInput -.-> n_src_shims_streams_js__readable
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_ext_prompt.c:42](../../fuzz/fuzz_ext_prompt.c#L42)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`aap_origin_ok`](include.addon_api.h.md#aap_origin_ok), [`aap_parse`](include.addon_api.h.md#aap_parse), [`xpr_build`](include.ext_prompt.h.md#xpr_build), [`xpr_hit`](include.ext_prompt.h.md#xpr_hit), [`lds_step`](include.load_status.h.md#lds_step), [`lds_text`](include.load_status.h.md#lds_text), [`take`](src.box_style.c.md#take), [`of.plain`](src.shims.clone.js.md#of-plain), [`readable`](src.shims.streams.js.md#readable)

---
