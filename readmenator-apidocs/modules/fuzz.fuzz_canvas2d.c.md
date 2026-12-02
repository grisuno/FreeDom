# `fuzz/fuzz_canvas2d.c`

> Source: [fuzz/fuzz_canvas2d.c:1](../../fuzz/fuzz_canvas2d.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_canvas2d_h__c2d_begin_path["canvas2d.c2d_begin_path"]
    n_include_canvas2d_h__c2d_bezier_to["canvas2d.c2d_bezier_to"]
    n_include_canvas2d_h__c2d_clear_rect["canvas2d.c2d_clear_rect"]
    n_include_canvas2d_h__c2d_clip["canvas2d.c2d_clip"]
    n_include_canvas2d_h__c2d_fill["canvas2d.c2d_fill"]
    n_include_canvas2d_h__c2d_fill_rect["canvas2d.c2d_fill_rect"]
    n_include_canvas2d_h__c2d_free["canvas2d.c2d_free"]
    n_include_canvas2d_h__c2d_height["canvas2d.c2d_height"]
    n_include_canvas2d_h__c2d_is_point_in_path["canvas2d.c2d_is_point_in_path"]
    n_include_canvas2d_h__c2d_line_to["canvas2d.c2d_line_to"]
    n_include_canvas2d_h__c2d_move_to["canvas2d.c2d_move_to"]
    n_include_canvas2d_h__c2d_pixels["canvas2d.c2d_pixels"]
    n_include_canvas2d_h__c2d_quad_to["canvas2d.c2d_quad_to"]
    n_include_canvas2d_h__c2d_rect["canvas2d.c2d_rect"]
    n_include_canvas2d_h__c2d_restore["canvas2d.c2d_restore"]
    n_include_canvas2d_h__c2d_save["canvas2d.c2d_save"]
    n_include_canvas2d_h__c2d_set_global_alpha["canvas2d.c2d_set_global_alpha"]
    n_include_canvas2d_h__c2d_set_line_cap["canvas2d.c2d_set_line_cap"]
    n_include_canvas2d_h__c2d_set_line_width["canvas2d.c2d_set_line_width"]
    n_include_canvas2d_h__c2d_set_transform["canvas2d.c2d_set_transform"]
    n_include_canvas2d_h__c2d_stroke["canvas2d.c2d_stroke"]
    n_include_canvas2d_h__c2d_transform["canvas2d.c2d_transform"]
    n_include_canvas2d_h__c2d_width["canvas2d.c2d_width"]
    n_src_canvas2d_c__c2d_arc["canvas2d.c2d_arc"]
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_begin_path
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_bezier_to
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_clear_rect
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_clip
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_fill
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_fill_rect
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_free
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_height
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_is_point_in_path
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_line_to
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_move_to
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_pixels
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_quad_to
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_rect
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_restore
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_save
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_set_global_alpha
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_set_line_cap
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_set_line_width
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_set_transform
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_stroke
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_transform
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_include_canvas2d_h__c2d_width
    n_fuzz_fuzz_canvas2d_c__LLVMFuzzerTestOneInput -.-> n_src_canvas2d_c__c2d_arc
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_canvas2d.c:26](../../fuzz/fuzz_canvas2d.c#L26)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`c2d_begin_path`](include.canvas2d.h.md#c2d_begin_path), [`c2d_bezier_to`](include.canvas2d.h.md#c2d_bezier_to), [`c2d_clear_rect`](include.canvas2d.h.md#c2d_clear_rect), [`c2d_clip`](include.canvas2d.h.md#c2d_clip), [`c2d_fill`](include.canvas2d.h.md#c2d_fill), [`c2d_fill_rect`](include.canvas2d.h.md#c2d_fill_rect), [`c2d_free`](include.canvas2d.h.md#c2d_free), [`c2d_height`](include.canvas2d.h.md#c2d_height), [`c2d_is_point_in_path`](include.canvas2d.h.md#c2d_is_point_in_path), [`c2d_line_to`](include.canvas2d.h.md#c2d_line_to), [`c2d_move_to`](include.canvas2d.h.md#c2d_move_to), [`c2d_pixels`](include.canvas2d.h.md#c2d_pixels) and 22 more

---
