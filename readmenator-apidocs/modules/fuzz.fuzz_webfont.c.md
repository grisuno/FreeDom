# `fuzz/fuzz_webfont.c`

> Source: [fuzz/fuzz_webfont.c:1](../../fuzz/fuzz_webfont.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

libFuzzer harness for the webfont lookahead scanner (spec/webfont.md).

The

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_webfont_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_webfont_h__wf_list_free["webfont.wf_list_free"]
    n_include_webfont_h__wf_new_faces["webfont.wf_new_faces"]
    n_include_webfont_h__wf_only_faces["webfont.wf_only_faces"]
    n_include_webfont_h__wf_scan["webfont.wf_scan"]
    n_include_webfont_h__wf_weights_used["webfont.wf_weights_used"]
    n_fuzz_fuzz_webfont_c__LLVMFuzzerTestOneInput -.-> n_include_webfont_h__wf_list_free
    n_fuzz_fuzz_webfont_c__LLVMFuzzerTestOneInput -.-> n_include_webfont_h__wf_new_faces
    n_fuzz_fuzz_webfont_c__LLVMFuzzerTestOneInput -.-> n_include_webfont_h__wf_only_faces
    n_fuzz_fuzz_webfont_c__LLVMFuzzerTestOneInput -.-> n_include_webfont_h__wf_scan
    n_fuzz_fuzz_webfont_c__LLVMFuzzerTestOneInput -.-> n_include_webfont_h__wf_weights_used
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_webfont.c:13](../../fuzz/fuzz_webfont.c#L13)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`wf_list_free`](include.webfont.h.md#wf_list_free), [`wf_new_faces`](include.webfont.h.md#wf_new_faces), [`wf_only_faces`](include.webfont.h.md#wf_only_faces), [`wf_scan`](include.webfont.h.md#wf_scan), [`wf_weights_used`](include.webfont.h.md#wf_weights_used)

---
