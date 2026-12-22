# `fuzz/fuzz_table_layout.c`

> Source: [fuzz/fuzz_table_layout.c:1](../../fuzz/fuzz_table_layout.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

libFuzzer harness for table_layout and pres_hints (spec/table_layout.md, spec/pres_hints.md).

## Contents

- **Structs:** [`attr_src`](#attr_src)
- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_table_layout_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_pres_hints_h__ph_apply["pres_hints.ph_apply"]
    n_include_pres_hints_h__ph_parse_dimension["pres_hints.ph_parse_dimension"]
    n_include_pres_hints_h__ph_parse_valign["pres_hints.ph_parse_valign"]
    n_include_table_layout_h__tl_columns_fixed["table_layout.tl_columns_fixed"]
    n_include_table_layout_h__tl_fill_rows["table_layout.tl_fill_rows"]
    n_include_table_layout_h__tl_intrinsic["table_layout.tl_intrinsic"]
    n_src_table_layout_c__tl_columns["table_layout.tl_columns"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_table_layout_c__LLVMFuzzerTestOneInput -.-> n_include_pres_hints_h__ph_apply
    n_fuzz_fuzz_table_layout_c__LLVMFuzzerTestOneInput -.-> n_include_pres_hints_h__ph_parse_dimension
    n_fuzz_fuzz_table_layout_c__LLVMFuzzerTestOneInput -.-> n_include_pres_hints_h__ph_parse_valign
    n_fuzz_fuzz_table_layout_c__LLVMFuzzerTestOneInput -.-> n_include_table_layout_h__tl_columns_fixed
    n_fuzz_fuzz_table_layout_c__LLVMFuzzerTestOneInput -.-> n_include_table_layout_h__tl_fill_rows
    n_fuzz_fuzz_table_layout_c__LLVMFuzzerTestOneInput -.-> n_include_table_layout_h__tl_intrinsic
    n_fuzz_fuzz_table_layout_c__LLVMFuzzerTestOneInput -.-> n_src_table_layout_c__tl_columns
    n_fuzz_fuzz_table_layout_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="attr_src"></a>

### `attr_src`

`struct` `const` | [fuzz/fuzz_table_layout.c:15](../../fuzz/fuzz_table_layout.c#L15)

```c
typedef struct { const uint8_t *p; size_t n; } attr_src;
```

---

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_table_layout.c:24](../../fuzz/fuzz_table_layout.c#L24)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`ph_apply`](include.pres_hints.h.md#ph_apply), [`ph_parse_dimension`](include.pres_hints.h.md#ph_parse_dimension), [`ph_parse_valign`](include.pres_hints.h.md#ph_parse_valign), [`tl_columns_fixed`](include.table_layout.h.md#tl_columns_fixed), [`tl_fill_rows`](include.table_layout.h.md#tl_fill_rows), [`tl_intrinsic`](include.table_layout.h.md#tl_intrinsic), [`tl_columns`](src.table_layout.c.md#tl_columns), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
