# `fuzz/fuzz_url_whatwg.c`

> Source: [fuzz/fuzz_url_whatwg.c:1](../../fuzz/fuzz_url_whatwg.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

Hostile URLs and setter values.

Oracle: a serialized URL parses back to itself, components and all.

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_url_whatwg_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_url_whatwg_h__uw_free["url_whatwg.uw_free"]
    n_src_url_whatwg_c__uw_parse["url_whatwg.uw_parse"]
    n_src_url_whatwg_c__uw_set["url_whatwg.uw_set"]
    n_fuzz_fuzz_url_whatwg_c__LLVMFuzzerTestOneInput -.-> n_include_url_whatwg_h__uw_free
    n_fuzz_fuzz_url_whatwg_c__LLVMFuzzerTestOneInput -.-> n_src_url_whatwg_c__uw_parse
    n_fuzz_fuzz_url_whatwg_c__LLVMFuzzerTestOneInput -.-> n_src_url_whatwg_c__uw_set
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_url_whatwg.c:21](../../fuzz/fuzz_url_whatwg.c#L21)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`uw_free`](include.url_whatwg.h.md#uw_free), [`uw_parse`](src.url_whatwg.c.md#uw_parse), [`uw_set`](src.url_whatwg.c.md#uw_set)

---
