# `fuzz/fuzz_ext_action.c`

> Source: [fuzz/fuzz_ext_action.c:1](../../fuzz/fuzz_ext_action.c#L1) | language `c` | coverage 20.0% | [API index](../index.md)

## Contents

- **Structs:** [`snap`](#snap)
- **Type Aliases:** [`h`](#h)
- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`FUZZ_TABS`](#fuzz_tabs)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class h
    <<type_alias>> h
    class snap
    <<struct>> snap
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_ext_action_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_ext_action_h__xc_call["ext_action.xc_call"]
    n_include_ext_action_h__xc_call_tab["ext_action.xc_call_tab"]
    n_include_ext_action_h__xc_free["ext_action.xc_free"]
    n_include_ext_action_h__xc_new["ext_action.xc_new"]
    n_include_ext_action_h__xc_tab_load["ext_action.xc_tab_load"]
    n_include_ext_action_h__xc_tab_reset["ext_action.xc_tab_reset"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_ext_action_c__LLVMFuzzerTestOneInput -.-> n_include_ext_action_h__xc_call
    n_fuzz_fuzz_ext_action_c__LLVMFuzzerTestOneInput -.-> n_include_ext_action_h__xc_call_tab
    n_fuzz_fuzz_ext_action_c__LLVMFuzzerTestOneInput -.-> n_include_ext_action_h__xc_free
    n_fuzz_fuzz_ext_action_c__LLVMFuzzerTestOneInput -.-> n_include_ext_action_h__xc_new
    n_fuzz_fuzz_ext_action_c__LLVMFuzzerTestOneInput -.-> n_include_ext_action_h__xc_tab_load
    n_fuzz_fuzz_ext_action_c__LLVMFuzzerTestOneInput -.-> n_include_ext_action_h__xc_tab_reset
    n_fuzz_fuzz_ext_action_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="snap"></a>

### `snap`

`struct` | [fuzz/fuzz_ext_action.c:15](../../fuzz/fuzz_ext_action.c#L15)

```c
typedef struct snap { uint64_t h[FUZZ_TABS + 1]; } snap;
```

---

## Type Aliases

<a id="h"></a>

### `h`

`type_alias` | [fuzz/fuzz_ext_action.c:14](../../fuzz/fuzz_ext_action.c#L14)

```c
typedef struct snap { uint64_t h[FUZZ_TABS + 1];
```

define FUZZ_TABS 4u

---

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_ext_action.c:62](../../fuzz/fuzz_ext_action.c#L62)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`xc_call`](include.ext_action.h.md#xc_call), [`xc_call_tab`](include.ext_action.h.md#xc_call_tab), [`xc_free`](include.ext_action.h.md#xc_free), [`xc_new`](include.ext_action.h.md#xc_new), [`xc_tab_load`](include.ext_action.h.md#xc_tab_load), [`xc_tab_reset`](include.ext_action.h.md#xc_tab_reset), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="fuzz_tabs"></a>

### `FUZZ_TABS`

`macro` | [fuzz/fuzz_ext_action.c:13](../../fuzz/fuzz_ext_action.c#L13)

```c
#define FUZZ_TABS
```

---
