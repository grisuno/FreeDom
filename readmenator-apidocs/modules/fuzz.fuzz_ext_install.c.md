# `fuzz/fuzz_ext_install.c`

> Source: [fuzz/fuzz_ext_install.c:1](../../fuzz/fuzz_ext_install.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_ext_install_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_ext_install_h__xi_offer["ext_install.xi_offer"]
    n_include_utf8_step_h__u8_decode["utf8_step.u8_decode"]
    n_include_utf8_step_h__u8_is_hidden["utf8_step.u8_is_hidden"]
    n_src_ext_install_c__xi_check["ext_install.xi_check"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_ext_install_c__LLVMFuzzerTestOneInput -.-> n_include_ext_install_h__xi_offer
    n_fuzz_fuzz_ext_install_c__LLVMFuzzerTestOneInput -.-> n_include_utf8_step_h__u8_decode
    n_fuzz_fuzz_ext_install_c__LLVMFuzzerTestOneInput -.-> n_include_utf8_step_h__u8_is_hidden
    n_fuzz_fuzz_ext_install_c__LLVMFuzzerTestOneInput -.-> n_src_ext_install_c__xi_check
    n_fuzz_fuzz_ext_install_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_ext_install.c:28](../../fuzz/fuzz_ext_install.c#L28)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`xi_offer`](include.ext_install.h.md#xi_offer), [`u8_decode`](include.utf8_step.h.md#u8_decode), [`u8_is_hidden`](include.utf8_step.h.md#u8_is_hidden), [`xi_check`](src.ext_install.c.md#xi_check), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [fuzz/fuzz_ext_install.c:8](../../fuzz/fuzz_ext_install.c#L8)

```c
#define _POSIX_C_SOURCE
```

---
