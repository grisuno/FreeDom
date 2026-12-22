# `fuzz/fuzz_dnr.c`

> Source: [fuzz/fuzz_dnr.c:1](../../fuzz/fuzz_dnr.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_dnr_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_dnr_h__dnr_finish["dnr.dnr_finish"]
    n_include_dnr_h__dnr_free["dnr.dnr_free"]
    n_include_dnr_h__dnr_header_ops["dnr.dnr_header_ops"]
    n_include_dnr_h__dnr_header_ops_slow["dnr.dnr_header_ops_slow"]
    n_include_dnr_h__dnr_new["dnr.dnr_new"]
    n_include_dnr_h__dnr_url_filter_match["dnr.dnr_url_filter_match"]
    n_include_header_ops_h__ho_allowed["header_ops.ho_allowed"]
    n_include_header_ops_h__ho_apply["header_ops.ho_apply"]
    n_include_header_ops_h__ho_next["header_ops.ho_next"]
    n_src_dnr_c__dnr_add_rules["dnr.dnr_add_rules"]
    n_src_dnr_c__dnr_decide["dnr.dnr_decide"]
    n_src_dnr_c__dnr_decide_slow["dnr.dnr_decide_slow"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_dnr_c__LLVMFuzzerTestOneInput -.-> n_include_dnr_h__dnr_finish
    n_fuzz_fuzz_dnr_c__LLVMFuzzerTestOneInput -.-> n_include_dnr_h__dnr_free
    n_fuzz_fuzz_dnr_c__LLVMFuzzerTestOneInput -.-> n_include_dnr_h__dnr_header_ops
    n_fuzz_fuzz_dnr_c__LLVMFuzzerTestOneInput -.-> n_include_dnr_h__dnr_header_ops_slow
    n_fuzz_fuzz_dnr_c__LLVMFuzzerTestOneInput -.-> n_include_dnr_h__dnr_new
    n_fuzz_fuzz_dnr_c__LLVMFuzzerTestOneInput -.-> n_include_dnr_h__dnr_url_filter_match
    n_fuzz_fuzz_dnr_c__LLVMFuzzerTestOneInput -.-> n_include_header_ops_h__ho_allowed
    n_fuzz_fuzz_dnr_c__LLVMFuzzerTestOneInput -.-> n_include_header_ops_h__ho_apply
    n_fuzz_fuzz_dnr_c__LLVMFuzzerTestOneInput -.-> n_include_header_ops_h__ho_next
    n_fuzz_fuzz_dnr_c__LLVMFuzzerTestOneInput -.-> n_src_dnr_c__dnr_add_rules
    n_fuzz_fuzz_dnr_c__LLVMFuzzerTestOneInput -.-> n_src_dnr_c__dnr_decide
    n_fuzz_fuzz_dnr_c__LLVMFuzzerTestOneInput -.-> n_src_dnr_c__dnr_decide_slow
    n_fuzz_fuzz_dnr_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_dnr.c:63](../../fuzz/fuzz_dnr.c#L63)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`dnr_finish`](include.dnr.h.md#dnr_finish), [`dnr_free`](include.dnr.h.md#dnr_free), [`dnr_header_ops`](include.dnr.h.md#dnr_header_ops), [`dnr_header_ops_slow`](include.dnr.h.md#dnr_header_ops_slow), [`dnr_new`](include.dnr.h.md#dnr_new), [`dnr_url_filter_match`](include.dnr.h.md#dnr_url_filter_match), [`ho_allowed`](include.header_ops.h.md#ho_allowed), [`ho_apply`](include.header_ops.h.md#ho_apply), [`ho_next`](include.header_ops.h.md#ho_next), [`dnr_add_rules`](src.dnr.c.md#dnr_add_rules), [`dnr_decide`](src.dnr.c.md#dnr_decide), [`dnr_decide_slow`](src.dnr.c.md#dnr_decide_slow) and 1 more

---
