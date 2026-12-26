# `fuzz/fuzz_resource_gate.c`

> Source: [fuzz/fuzz_resource_gate.c:1](../../fuzz/fuzz_resource_gate.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_resource_gate_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_cookie_h__ck_clears["cookie.ck_clears"]
    n_src_resource_gate_c__rsg_admits["resource_gate.rsg_admits"]
    n_src_resource_gate_c__rsg_coop["resource_gate.rsg_coop"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_resource_gate_c__LLVMFuzzerTestOneInput -.-> n_include_cookie_h__ck_clears
    n_fuzz_fuzz_resource_gate_c__LLVMFuzzerTestOneInput -.-> n_src_resource_gate_c__rsg_admits
    n_fuzz_fuzz_resource_gate_c__LLVMFuzzerTestOneInput -.-> n_src_resource_gate_c__rsg_coop
    n_fuzz_fuzz_resource_gate_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_resource_gate.c:12](../../fuzz/fuzz_resource_gate.c#L12)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`ck_clears`](include.cookie.h.md#ck_clears), [`rsg_admits`](src.resource_gate.c.md#rsg_admits), [`rsg_coop`](src.resource_gate.c.md#rsg_coop), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [fuzz/fuzz_resource_gate.c:2](../../fuzz/fuzz_resource_gate.c#L2)

```c
#define _GNU_SOURCE
```

resource_gate: no crash; without the two headers everything is admitted; the user is never refused by CORP.

---
