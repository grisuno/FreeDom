# `fuzz/fuzz_select_menu.c`

> Source: [fuzz/fuzz_select_menu.c:1](../../fuzz/fuzz_select_menu.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

libFuzzer harness for select_menu (spec/select_menu.md): a hostile options string (as a confined

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_select_menu_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_select_menu_h__sm_append["select_menu.sm_append"]
    n_include_select_menu_h__sm_current["select_menu.sm_current"]
    n_include_select_menu_h__sm_parse["select_menu.sm_parse"]
    n_include_select_menu_h__sm_pickable["select_menu.sm_pickable"]
    n_include_select_menu_h__sm_place["select_menu.sm_place"]
    n_include_select_menu_h__sm_row_at["select_menu.sm_row_at"]
    n_include_select_menu_h__sm_scroll["select_menu.sm_scroll"]
    n_include_select_menu_h__sm_step["select_menu.sm_step"]
    n_include_select_menu_h__sm_type["select_menu.sm_type"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_select_menu_c__LLVMFuzzerTestOneInput -.-> n_include_select_menu_h__sm_append
    n_fuzz_fuzz_select_menu_c__LLVMFuzzerTestOneInput -.-> n_include_select_menu_h__sm_current
    n_fuzz_fuzz_select_menu_c__LLVMFuzzerTestOneInput -.-> n_include_select_menu_h__sm_parse
    n_fuzz_fuzz_select_menu_c__LLVMFuzzerTestOneInput -.-> n_include_select_menu_h__sm_pickable
    n_fuzz_fuzz_select_menu_c__LLVMFuzzerTestOneInput -.-> n_include_select_menu_h__sm_place
    n_fuzz_fuzz_select_menu_c__LLVMFuzzerTestOneInput -.-> n_include_select_menu_h__sm_row_at
    n_fuzz_fuzz_select_menu_c__LLVMFuzzerTestOneInput -.-> n_include_select_menu_h__sm_scroll
    n_fuzz_fuzz_select_menu_c__LLVMFuzzerTestOneInput -.-> n_include_select_menu_h__sm_step
    n_fuzz_fuzz_select_menu_c__LLVMFuzzerTestOneInput -.-> n_include_select_menu_h__sm_type
    n_fuzz_fuzz_select_menu_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_select_menu.c:10](../../fuzz/fuzz_select_menu.c#L10)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`sm_append`](include.select_menu.h.md#sm_append), [`sm_current`](include.select_menu.h.md#sm_current), [`sm_parse`](include.select_menu.h.md#sm_parse), [`sm_pickable`](include.select_menu.h.md#sm_pickable), [`sm_place`](include.select_menu.h.md#sm_place), [`sm_row_at`](include.select_menu.h.md#sm_row_at), [`sm_scroll`](include.select_menu.h.md#sm_scroll), [`sm_step`](include.select_menu.h.md#sm_step), [`sm_type`](include.select_menu.h.md#sm_type), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
