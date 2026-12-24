# `fuzz/fuzz_ext_inject.c`

> Source: [fuzz/fuzz_ext_inject.c:1](../../fuzz/fuzz_ext_inject.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

ext_inject: random opens, answers and departures against a shadow count; every finished answer must be one well-formed JSON value (a window cannot splice text into it).

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_ext_inject_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_ext_inject_h__xj_answer["ext_inject.xj_answer"]
    n_include_ext_inject_h__xj_bg_gone["ext_inject.xj_bg_gone"]
    n_include_ext_inject_h__xj_free["ext_inject.xj_free"]
    n_include_ext_inject_h__xj_gone["ext_inject.xj_gone"]
    n_include_ext_inject_h__xj_live["ext_inject.xj_live"]
    n_include_ext_inject_h__xj_new["ext_inject.xj_new"]
    n_include_ext_inject_h__xj_parse["ext_inject.xj_parse"]
    n_src_ext_inject_c__xj_open["ext_inject.xj_open"]
    n_src_shims_top_layer_js__check["top_layer.check"]
    n_fuzz_fuzz_ext_inject_c__LLVMFuzzerTestOneInput -.-> n_include_ext_inject_h__xj_answer
    n_fuzz_fuzz_ext_inject_c__LLVMFuzzerTestOneInput -.-> n_include_ext_inject_h__xj_bg_gone
    n_fuzz_fuzz_ext_inject_c__LLVMFuzzerTestOneInput -.-> n_include_ext_inject_h__xj_free
    n_fuzz_fuzz_ext_inject_c__LLVMFuzzerTestOneInput -.-> n_include_ext_inject_h__xj_gone
    n_fuzz_fuzz_ext_inject_c__LLVMFuzzerTestOneInput -.-> n_include_ext_inject_h__xj_live
    n_fuzz_fuzz_ext_inject_c__LLVMFuzzerTestOneInput -.-> n_include_ext_inject_h__xj_new
    n_fuzz_fuzz_ext_inject_c__LLVMFuzzerTestOneInput -.-> n_include_ext_inject_h__xj_parse
    n_fuzz_fuzz_ext_inject_c__LLVMFuzzerTestOneInput -.-> n_src_ext_inject_c__xj_open
    n_fuzz_fuzz_ext_inject_c__LLVMFuzzerTestOneInput -.-> n_src_shims_top_layer_js__check
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_ext_inject.c:26](../../fuzz/fuzz_ext_inject.c#L26)

```c
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`xj_answer`](include.ext_inject.h.md#xj_answer), [`xj_bg_gone`](include.ext_inject.h.md#xj_bg_gone), [`xj_free`](include.ext_inject.h.md#xj_free), [`xj_gone`](include.ext_inject.h.md#xj_gone), [`xj_live`](include.ext_inject.h.md#xj_live), [`xj_new`](include.ext_inject.h.md#xj_new), [`xj_parse`](include.ext_inject.h.md#xj_parse), [`xj_open`](src.ext_inject.c.md#xj_open), [`check`](src.shims.top_layer.js.md#check)

---
