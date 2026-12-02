# `fuzz/fuzz_grid_minmax.c`

> Source: [fuzz/fuzz_grid_minmax.c:1](../../fuzz/fuzz_grid_minmax.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

libFuzzer harness for fx_grid_columns_minmax (spec/grid_minmax.md).

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`NMAX`](#nmax)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_grid_minmax_c__NMAX(["NMAX"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_grid_minmax_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_src_flex_layout_c__fx_grid_columns_minmax["flex_layout.fx_grid_columns_minmax"]
    n_src_flex_layout_c__fx_grid_columns_weighted["flex_layout.fx_grid_columns_weighted"]
    n_fuzz_fuzz_grid_minmax_c__NMAX -.-> n_src_wamr_glue_c__memcpy
    n_fuzz_fuzz_grid_minmax_c__LLVMFuzzerTestOneInput -.-> n_src_flex_layout_c__fx_grid_columns_minmax
    n_fuzz_fuzz_grid_minmax_c__LLVMFuzzerTestOneInput -.-> n_src_flex_layout_c__fx_grid_columns_weighted
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_grid_minmax.c:22](../../fuzz/fuzz_grid_minmax.c#L22)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`fx_grid_columns_minmax`](src.flex_layout.c.md#fx_grid_columns_minmax), [`fx_grid_columns_weighted`](src.flex_layout.c.md#fx_grid_columns_weighted)

---

## Macros

<a id="nmax"></a>

### `NMAX`

`macro` | [fuzz/fuzz_grid_minmax.c:12](../../fuzz/fuzz_grid_minmax.c#L12)

```c
#define NMAX
```

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---
