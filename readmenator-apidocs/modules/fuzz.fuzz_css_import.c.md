# `fuzz/fuzz_css_import.c`

> Source: [fuzz/fuzz_css_import.c:1](../../fuzz/fuzz_css_import.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

fuzz_css_import -- hostile stylesheet text through the @import prelude reader

## Contents

- **Structs:** [`fz_out`](#fz_out)
- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_css_import_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_css_import_h__ci_balanced["css_import.ci_balanced"]
    n_include_css_import_h__ci_scan["css_import.ci_scan"]
    n_include_css_import_h__ci_wrap["css_import.ci_wrap"]
    n_src_css_import_c__ci_repair_braces["css_import.ci_repair_braces"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_css_import_c__LLVMFuzzerTestOneInput -.-> n_include_css_import_h__ci_balanced
    n_fuzz_fuzz_css_import_c__LLVMFuzzerTestOneInput -.-> n_include_css_import_h__ci_scan
    n_fuzz_fuzz_css_import_c__LLVMFuzzerTestOneInput -.-> n_include_css_import_h__ci_wrap
    n_fuzz_fuzz_css_import_c__LLVMFuzzerTestOneInput -.-> n_src_css_import_c__ci_repair_braces
    n_fuzz_fuzz_css_import_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="fz_out"></a>

### `fz_out`

`struct` | [fuzz/fuzz_css_import.c:13](../../fuzz/fuzz_css_import.c#L13)

```c
typedef struct { uint8_t *p; size_t n, cap; } fz_out;
```

---

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_css_import.c:50](../../fuzz/fuzz_css_import.c#L50)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`ci_balanced`](include.css_import.h.md#ci_balanced), [`ci_scan`](include.css_import.h.md#ci_scan), [`ci_wrap`](include.css_import.h.md#ci_wrap), [`ci_repair_braces`](src.css_import.c.md#ci_repair_braces), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
