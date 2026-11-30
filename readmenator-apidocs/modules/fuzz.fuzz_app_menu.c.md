# `fuzz/fuzz_app_menu.c`

> Source: [fuzz/fuzz_app_menu.c:1](../../fuzz/fuzz_app_menu.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_app_menu_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_app_menu_h__am_count["app_menu.am_count"]
    n_include_app_menu_h__am_hit["app_menu.am_hit"]
    n_include_app_menu_h__am_item_at["app_menu.am_item_at"]
    n_include_app_menu_h__am_step["app_menu.am_step"]
    n_src_app_menu_c__am_compute["app_menu.am_compute"]
    n_src_box_style_c__take["box_style.take"]
    n_fuzz_fuzz_app_menu_c__LLVMFuzzerTestOneInput -.-> n_include_app_menu_h__am_count
    n_fuzz_fuzz_app_menu_c__LLVMFuzzerTestOneInput -.-> n_include_app_menu_h__am_hit
    n_fuzz_fuzz_app_menu_c__LLVMFuzzerTestOneInput -.-> n_include_app_menu_h__am_item_at
    n_fuzz_fuzz_app_menu_c__LLVMFuzzerTestOneInput -.-> n_include_app_menu_h__am_step
    n_fuzz_fuzz_app_menu_c__LLVMFuzzerTestOneInput -.-> n_src_app_menu_c__am_compute
    n_fuzz_fuzz_app_menu_c__LLVMFuzzerTestOneInput -.-> n_src_box_style_c__take
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_app_menu.c:23](../../fuzz/fuzz_app_menu.c#L23)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`am_count`](include.app_menu.h.md#am_count), [`am_hit`](include.app_menu.h.md#am_hit), [`am_item_at`](include.app_menu.h.md#am_item_at), [`am_step`](include.app_menu.h.md#am_step), [`am_compute`](src.app_menu.c.md#am_compute), [`take`](src.box_style.c.md#take)

---
