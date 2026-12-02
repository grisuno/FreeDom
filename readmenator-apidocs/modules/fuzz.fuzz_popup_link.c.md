# `fuzz/fuzz_popup_link.c`

> Source: [fuzz/fuzz_popup_link.c:1](../../fuzz/fuzz_popup_link.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

fuzz_popup_link -- random link/route/gone sequences against a naive model (spec/popup_link.md).

## Contents

- **Structs:** [`mlink`](#mlink)
- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_popup_link_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_frame_broker_h__fbk_target_admits["frame_broker.fbk_target_admits"]
    n_include_popup_link_h__pl_gone["popup_link.pl_gone"]
    n_include_popup_link_h__pl_init["popup_link.pl_init"]
    n_include_popup_link_h__pl_link["popup_link.pl_link"]
    n_include_popup_link_h__pl_route["popup_link.pl_route"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_popup_link_c__LLVMFuzzerTestOneInput -.-> n_include_frame_broker_h__fbk_target_admits
    n_fuzz_fuzz_popup_link_c__LLVMFuzzerTestOneInput -.-> n_include_popup_link_h__pl_gone
    n_fuzz_fuzz_popup_link_c__LLVMFuzzerTestOneInput -.-> n_include_popup_link_h__pl_init
    n_fuzz_fuzz_popup_link_c__LLVMFuzzerTestOneInput -.-> n_include_popup_link_h__pl_link
    n_fuzz_fuzz_popup_link_c__LLVMFuzzerTestOneInput -.-> n_include_popup_link_h__pl_route
    n_fuzz_fuzz_popup_link_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="mlink"></a>

### `mlink`

`struct` | [fuzz/fuzz_popup_link.c:10](../../fuzz/fuzz_popup_link.c#L10)

```c
typedef struct { uint32_t o, p; int k; } mlink;
```

---

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_popup_link.c:12](../../fuzz/fuzz_popup_link.c#L12)

```c
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`fbk_target_admits`](include.frame_broker.h.md#fbk_target_admits), [`pl_gone`](include.popup_link.h.md#pl_gone), [`pl_init`](include.popup_link.h.md#pl_init), [`pl_link`](include.popup_link.h.md#pl_link), [`pl_route`](include.popup_link.h.md#pl_route), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
