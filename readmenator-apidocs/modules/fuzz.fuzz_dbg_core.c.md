# `fuzz/fuzz_dbg_core.c`

> Source: [fuzz/fuzz_dbg_core.c:1](../../fuzz/fuzz_dbg_core.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

The debugger's list of breakpoints crosses a pipe as text (spec/debugger.md): what is read writes back the same, a refused text changes nothing, and the panel's line reader stays inside what it is given.

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`CHECK`](#check)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_dbg_core_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_fuzz_fuzz_dbg_core_c__CHECK(["CHECK"])
    n_include_dbg_core_h__dbg_breaks_free["dbg_core.dbg_breaks_free"]
    n_include_dbg_core_h__dbg_breaks_has["dbg_core.dbg_breaks_has"]
    n_include_dbg_core_h__dbg_breaks_read["dbg_core.dbg_breaks_read"]
    n_include_dbg_core_h__dbg_breaks_toggle["dbg_core.dbg_breaks_toggle"]
    n_include_dbg_core_h__dbg_breaks_write["dbg_core.dbg_breaks_write"]
    n_include_dbg_core_h__dbg_go["dbg_core.dbg_go"]
    n_include_fb_panes_h__fbp_src_code["fb_panes.fbp_src_code"]
    n_include_fb_panes_h__fbp_src_line["fb_panes.fbp_src_line"]
    n_include_fb_panes_h__fbp_src_pick["fb_panes.fbp_src_pick"]
    n_src_dbg_core_c__dbg_stmt["dbg_core.dbg_stmt"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_dbg_core_c__LLVMFuzzerTestOneInput --> n_fuzz_fuzz_dbg_core_c__CHECK
    n_fuzz_fuzz_dbg_core_c__LLVMFuzzerTestOneInput -.-> n_include_dbg_core_h__dbg_breaks_free
    n_fuzz_fuzz_dbg_core_c__LLVMFuzzerTestOneInput -.-> n_include_dbg_core_h__dbg_breaks_has
    n_fuzz_fuzz_dbg_core_c__LLVMFuzzerTestOneInput -.-> n_include_dbg_core_h__dbg_breaks_read
    n_fuzz_fuzz_dbg_core_c__LLVMFuzzerTestOneInput -.-> n_include_dbg_core_h__dbg_breaks_toggle
    n_fuzz_fuzz_dbg_core_c__LLVMFuzzerTestOneInput -.-> n_include_dbg_core_h__dbg_breaks_write
    n_fuzz_fuzz_dbg_core_c__LLVMFuzzerTestOneInput -.-> n_include_dbg_core_h__dbg_go
    n_fuzz_fuzz_dbg_core_c__LLVMFuzzerTestOneInput -.-> n_include_fb_panes_h__fbp_src_code
    n_fuzz_fuzz_dbg_core_c__LLVMFuzzerTestOneInput -.-> n_include_fb_panes_h__fbp_src_line
    n_fuzz_fuzz_dbg_core_c__LLVMFuzzerTestOneInput -.-> n_include_fb_panes_h__fbp_src_pick
    n_fuzz_fuzz_dbg_core_c__LLVMFuzzerTestOneInput -.-> n_src_dbg_core_c__dbg_stmt
    n_fuzz_fuzz_dbg_core_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_dbg_core.c:12](../../fuzz/fuzz_dbg_core.c#L12)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`CHECK`](#check), [`dbg_breaks_free`](include.dbg_core.h.md#dbg_breaks_free), [`dbg_breaks_has`](include.dbg_core.h.md#dbg_breaks_has), [`dbg_breaks_read`](include.dbg_core.h.md#dbg_breaks_read), [`dbg_breaks_toggle`](include.dbg_core.h.md#dbg_breaks_toggle), [`dbg_breaks_write`](include.dbg_core.h.md#dbg_breaks_write), [`dbg_go`](include.dbg_core.h.md#dbg_go), [`fbp_src_code`](include.fb_panes.h.md#fbp_src_code), [`fbp_src_line`](include.fb_panes.h.md#fbp_src_line), [`fbp_src_pick`](include.fb_panes.h.md#fbp_src_pick), [`dbg_stmt`](src.dbg_core.c.md#dbg_stmt), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="check"></a>

### `CHECK`

`macro` | [fuzz/fuzz_dbg_core.c:10](../../fuzz/fuzz_dbg_core.c#L10)

```c
#define CHECK(c)
```

*Called by:* [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

---
