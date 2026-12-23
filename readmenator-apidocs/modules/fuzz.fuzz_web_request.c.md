# `fuzz/fuzz_web_request.c`

> Source: [fuzz/fuzz_web_request.c:1](../../fuzz/fuzz_web_request.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`CHECK`](#check)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_fuzz_fuzz_web_request_c__CHECK(["CHECK"])
    n_include_json_lite_h__jsl_free["json_lite.jsl_free"]
    n_include_json_lite_h__jsl_get["json_lite.jsl_get"]
    n_include_json_lite_h__jsl_get_str["json_lite.jsl_get_str"]
    n_include_json_lite_h__jsl_parse["json_lite.jsl_parse"]
    n_include_json_lite_h__jsl_root["json_lite.jsl_root"]
    n_include_web_request_h__wr_answer_headers["web_request.wr_answer_headers"]
    n_include_web_request_h__wr_answer_id["web_request.wr_answer_id"]
    n_include_web_request_h__wr_filter_piece["web_request.wr_filter_piece"]
    n_include_web_request_h__wr_free["web_request.wr_free"]
    n_include_web_request_h__wr_may_block["web_request.wr_may_block"]
    n_include_web_request_h__wr_message["web_request.wr_message"]
    n_include_web_request_h__wr_new["web_request.wr_new"]
    n_include_web_request_h__wr_question["web_request.wr_question"]
    n_include_web_request_h__wr_set_ext["web_request.wr_set_ext"]
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_web_request_c__wr_answer["web_request.wr_answer"]
    n_src_web_request_c__wr_filter_take["web_request.wr_filter_take"]
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput --> n_fuzz_fuzz_web_request_c__CHECK
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_include_json_lite_h__jsl_free
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_include_json_lite_h__jsl_get
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_include_json_lite_h__jsl_get_str
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_include_json_lite_h__jsl_parse
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_include_json_lite_h__jsl_root
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_include_web_request_h__wr_answer_headers
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_include_web_request_h__wr_answer_id
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_include_web_request_h__wr_filter_piece
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_include_web_request_h__wr_free
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_include_web_request_h__wr_may_block
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_include_web_request_h__wr_message
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_include_web_request_h__wr_new
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_include_web_request_h__wr_question
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_include_web_request_h__wr_set_ext
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_src_css_color_c__strncmp
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_src_web_request_c__wr_answer
    n_fuzz_fuzz_web_request_c__LLVMFuzzerTestOneInput -.-> n_src_web_request_c__wr_filter_take
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_web_request.c:30](../../fuzz/fuzz_web_request.c#L30)

```c
int LLVMFuzzerTestOneInput(const uint8_t *p, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`CHECK`](#check), [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_get`](include.json_lite.h.md#jsl_get), [`jsl_get_str`](include.json_lite.h.md#jsl_get_str), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`wr_answer_headers`](include.web_request.h.md#wr_answer_headers), [`wr_answer_id`](include.web_request.h.md#wr_answer_id), [`wr_filter_piece`](include.web_request.h.md#wr_filter_piece), [`wr_free`](include.web_request.h.md#wr_free), [`wr_may_block`](include.web_request.h.md#wr_may_block), [`wr_message`](include.web_request.h.md#wr_message) and 6 more

---

## Macros

<a id="check"></a>

### `CHECK`

`macro` | [fuzz/fuzz_web_request.c:15](../../fuzz/fuzz_web_request.c#L15)

```c
#define CHECK(c)
```

*Called by:* [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

---
