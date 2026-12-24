# `fuzz/fuzz_media_probe.c`

> Source: [fuzz/fuzz_media_probe.c:1](../../fuzz/fuzz_media_probe.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_media_probe_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_src_shims_top_layer_js__check["top_layer.check"]
    n_fuzz_fuzz_media_probe_c__LLVMFuzzerTestOneInput -.-> n_src_shims_top_layer_js__check
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_media_probe.c:28](../../fuzz/fuzz_media_probe.c#L28)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`check`](src.shims.top_layer.js.md#check)

---
