# `fuzz/fuzz_json_lite.c`

> Source: [fuzz/fuzz_json_lite.c:1](../../fuzz/fuzz_json_lite.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_json_lite_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_json_lite_h__jsl_free["json_lite.jsl_free"]
    n_include_json_lite_h__jsl_parse["json_lite.jsl_parse"]
    n_include_json_lite_h__jsl_root["json_lite.jsl_root"]
    n_src_json_lite_c__jsl_write["json_lite.jsl_write"]
    n_fuzz_fuzz_json_lite_c__LLVMFuzzerTestOneInput -.-> n_include_json_lite_h__jsl_free
    n_fuzz_fuzz_json_lite_c__LLVMFuzzerTestOneInput -.-> n_include_json_lite_h__jsl_parse
    n_fuzz_fuzz_json_lite_c__LLVMFuzzerTestOneInput -.-> n_include_json_lite_h__jsl_root
    n_fuzz_fuzz_json_lite_c__LLVMFuzzerTestOneInput -.-> n_src_json_lite_c__jsl_write
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_json_lite.c:28](../../fuzz/fuzz_json_lite.c#L28)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_write`](src.json_lite.c.md#jsl_write)

---
