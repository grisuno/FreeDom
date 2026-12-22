# `fuzz/fuzz_ext_menu.c`

> Source: [fuzz/fuzz_ext_menu.c:1](../../fuzz/fuzz_ext_menu.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`FUZZ_MAX_CALLS`](#fuzz_max_calls), [`FUZZ_ROWS`](#fuzz_rows)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_ext_menu_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_ext_menu_h__xu_dump["ext_menu.xu_dump"]
    n_include_ext_menu_h__xu_free["ext_menu.xu_free"]
    n_include_ext_menu_h__xu_new["ext_menu.xu_new"]
    n_include_ext_menu_h__xu_restore["ext_menu.xu_restore"]
    n_src_ext_inject_c__call["ext_inject.call"]
    n_fuzz_fuzz_ext_menu_c__LLVMFuzzerTestOneInput -.-> n_include_ext_menu_h__xu_dump
    n_fuzz_fuzz_ext_menu_c__LLVMFuzzerTestOneInput -.-> n_include_ext_menu_h__xu_free
    n_fuzz_fuzz_ext_menu_c__LLVMFuzzerTestOneInput -.-> n_include_ext_menu_h__xu_new
    n_fuzz_fuzz_ext_menu_c__LLVMFuzzerTestOneInput -.-> n_include_ext_menu_h__xu_restore
    n_fuzz_fuzz_ext_menu_c__LLVMFuzzerTestOneInput -.-> n_src_ext_inject_c__call
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_ext_menu.c:71](../../fuzz/fuzz_ext_menu.c#L71)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`xu_dump`](include.ext_menu.h.md#xu_dump), [`xu_free`](include.ext_menu.h.md#xu_free), [`xu_new`](include.ext_menu.h.md#xu_new), [`xu_restore`](include.ext_menu.h.md#xu_restore), [`call`](src.ext_inject.c.md#call)

---

## Macros

<a id="fuzz_max_calls"></a>

### `FUZZ_MAX_CALLS`

`macro` | [fuzz/fuzz_ext_menu.c:12](../../fuzz/fuzz_ext_menu.c#L12)

```c
#define FUZZ_MAX_CALLS
```

---

<a id="fuzz_rows"></a>

### `FUZZ_ROWS`

`macro` | [fuzz/fuzz_ext_menu.c:13](../../fuzz/fuzz_ext_menu.c#L13)

```c
#define FUZZ_ROWS
```

---
