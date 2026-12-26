# `fuzz/fuzz_grid_names.c`

> Source: [fuzz/fuzz_grid_names.c:1](../../fuzz/fuzz_grid_names.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

libFuzzer harness for grid line names (spec/grid_areas.md section 7): track list, areas template

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_grid_names_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_flex_layout_h__fx_grid_line_parse["flex_layout.fx_grid_line_parse"]
    n_include_flex_layout_h__fx_grid_line_resolve["flex_layout.fx_grid_line_resolve"]
    n_include_flex_layout_h__fx_grid_names_resolve["flex_layout.fx_grid_names_resolve"]
    n_src_flex_layout_c__fx_grid_area_rect["flex_layout.fx_grid_area_rect"]
    n_src_flex_layout_c__fx_grid_areas_parse["flex_layout.fx_grid_areas_parse"]
    n_src_flex_layout_c__fx_line_names_parse["flex_layout.fx_line_names_parse"]
    n_fuzz_fuzz_grid_names_c__LLVMFuzzerTestOneInput -.-> n_include_flex_layout_h__fx_grid_line_parse
    n_fuzz_fuzz_grid_names_c__LLVMFuzzerTestOneInput -.-> n_include_flex_layout_h__fx_grid_line_resolve
    n_fuzz_fuzz_grid_names_c__LLVMFuzzerTestOneInput -.-> n_include_flex_layout_h__fx_grid_names_resolve
    n_fuzz_fuzz_grid_names_c__LLVMFuzzerTestOneInput -.-> n_src_flex_layout_c__fx_grid_area_rect
    n_fuzz_fuzz_grid_names_c__LLVMFuzzerTestOneInput -.-> n_src_flex_layout_c__fx_grid_areas_parse
    n_fuzz_fuzz_grid_names_c__LLVMFuzzerTestOneInput -.-> n_src_flex_layout_c__fx_line_names_parse
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_grid_names.c:19](../../fuzz/fuzz_grid_names.c#L19)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`fx_grid_line_parse`](include.flex_layout.h.md#fx_grid_line_parse), [`fx_grid_line_resolve`](include.flex_layout.h.md#fx_grid_line_resolve), [`fx_grid_names_resolve`](include.flex_layout.h.md#fx_grid_names_resolve), [`fx_grid_area_rect`](src.flex_layout.c.md#fx_grid_area_rect), [`fx_grid_areas_parse`](src.flex_layout.c.md#fx_grid_areas_parse), [`fx_line_names_parse`](src.flex_layout.c.md#fx_line_names_parse)

---
