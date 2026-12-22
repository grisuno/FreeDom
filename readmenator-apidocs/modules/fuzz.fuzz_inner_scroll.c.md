# `fuzz/fuzz_inner_scroll.c`

> Source: [fuzz/fuzz_inner_scroll.c:1](../../fuzz/fuzz_inner_scroll.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

libFuzzer harness for inner_scroll (spec/inner_scroll.md): arbitrary doubles, contract checked after every step; the table against a plain list that never forgets.

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_inner_scroll_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_inner_scroll_h__isc_can_move["inner_scroll.isc_can_move"]
    n_include_inner_scroll_h__isc_clamp["inner_scroll.isc_clamp"]
    n_include_inner_scroll_h__isc_clear["inner_scroll.isc_clear"]
    n_include_inner_scroll_h__isc_from_thumb["inner_scroll.isc_from_thumb"]
    n_include_inner_scroll_h__isc_get["inner_scroll.isc_get"]
    n_include_inner_scroll_h__isc_set["inner_scroll.isc_set"]
    n_include_inner_scroll_h__isc_stick["inner_scroll.isc_stick"]
    n_include_inner_scroll_h__isc_thumb["inner_scroll.isc_thumb"]
    n_src_box_style_c__take["box_style.take"]
    n_fuzz_fuzz_inner_scroll_c__LLVMFuzzerTestOneInput -.-> n_include_inner_scroll_h__isc_can_move
    n_fuzz_fuzz_inner_scroll_c__LLVMFuzzerTestOneInput -.-> n_include_inner_scroll_h__isc_clamp
    n_fuzz_fuzz_inner_scroll_c__LLVMFuzzerTestOneInput -.-> n_include_inner_scroll_h__isc_clear
    n_fuzz_fuzz_inner_scroll_c__LLVMFuzzerTestOneInput -.-> n_include_inner_scroll_h__isc_from_thumb
    n_fuzz_fuzz_inner_scroll_c__LLVMFuzzerTestOneInput -.-> n_include_inner_scroll_h__isc_get
    n_fuzz_fuzz_inner_scroll_c__LLVMFuzzerTestOneInput -.-> n_include_inner_scroll_h__isc_set
    n_fuzz_fuzz_inner_scroll_c__LLVMFuzzerTestOneInput -.-> n_include_inner_scroll_h__isc_stick
    n_fuzz_fuzz_inner_scroll_c__LLVMFuzzerTestOneInput -.-> n_include_inner_scroll_h__isc_thumb
    n_fuzz_fuzz_inner_scroll_c__LLVMFuzzerTestOneInput -.-> n_src_box_style_c__take
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_inner_scroll.c:17](../../fuzz/fuzz_inner_scroll.c#L17)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`isc_can_move`](include.inner_scroll.h.md#isc_can_move), [`isc_clamp`](include.inner_scroll.h.md#isc_clamp), [`isc_clear`](include.inner_scroll.h.md#isc_clear), [`isc_from_thumb`](include.inner_scroll.h.md#isc_from_thumb), [`isc_get`](include.inner_scroll.h.md#isc_get), [`isc_set`](include.inner_scroll.h.md#isc_set), [`isc_stick`](include.inner_scroll.h.md#isc_stick), [`isc_thumb`](include.inner_scroll.h.md#isc_thumb), [`take`](src.box_style.c.md#take)

---
