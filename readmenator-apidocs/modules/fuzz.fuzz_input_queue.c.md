# `fuzz/fuzz_input_queue.c`

> Source: [fuzz/fuzz_input_queue.c:1](../../fuzz/fuzz_input_queue.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_input_queue_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_input_queue_h__iq_clear["input_queue.iq_clear"]
    n_include_input_queue_h__iq_hold["input_queue.iq_hold"]
    n_include_input_queue_h__iq_item_free["input_queue.iq_item_free"]
    n_include_input_queue_h__iq_item_init["input_queue.iq_item_init"]
    n_include_input_queue_h__iq_pop["input_queue.iq_pop"]
    n_include_input_queue_h__iq_push["input_queue.iq_push"]
    n_include_input_queue_h__iq_release["input_queue.iq_release"]
    n_fuzz_fuzz_input_queue_c__LLVMFuzzerTestOneInput -.-> n_include_input_queue_h__iq_clear
    n_fuzz_fuzz_input_queue_c__LLVMFuzzerTestOneInput -.-> n_include_input_queue_h__iq_hold
    n_fuzz_fuzz_input_queue_c__LLVMFuzzerTestOneInput -.-> n_include_input_queue_h__iq_item_free
    n_fuzz_fuzz_input_queue_c__LLVMFuzzerTestOneInput -.-> n_include_input_queue_h__iq_item_init
    n_fuzz_fuzz_input_queue_c__LLVMFuzzerTestOneInput -.-> n_include_input_queue_h__iq_pop
    n_fuzz_fuzz_input_queue_c__LLVMFuzzerTestOneInput -.-> n_include_input_queue_h__iq_push
    n_fuzz_fuzz_input_queue_c__LLVMFuzzerTestOneInput -.-> n_include_input_queue_h__iq_release
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_input_queue.c:12](../../fuzz/fuzz_input_queue.c#L12)

```c
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`iq_clear`](include.input_queue.h.md#iq_clear), [`iq_hold`](include.input_queue.h.md#iq_hold), [`iq_item_free`](include.input_queue.h.md#iq_item_free), [`iq_item_init`](include.input_queue.h.md#iq_item_init), [`iq_pop`](include.input_queue.h.md#iq_pop), [`iq_push`](include.input_queue.h.md#iq_push), [`iq_release`](include.input_queue.h.md#iq_release)

---
