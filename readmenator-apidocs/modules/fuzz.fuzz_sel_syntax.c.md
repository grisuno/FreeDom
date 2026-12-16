# `fuzz/fuzz_sel_syntax.c`

> Source: [fuzz/fuzz_sel_syntax.c:1](../../fuzz/fuzz_sel_syntax.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

sel_syntax (spec/sel_syntax.md) over hostile selector strings.

Oracles: reads stay in s[0,n)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_sel_syntax_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_sel_syntax_h__sx_valid["sel_syntax.sx_valid"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_sel_syntax_c__LLVMFuzzerTestOneInput -.-> n_include_sel_syntax_h__sx_valid
    n_fuzz_fuzz_sel_syntax_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_sel_syntax.c:10](../../fuzz/fuzz_sel_syntax.c#L10)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`sx_valid`](include.sel_syntax.h.md#sx_valid), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
