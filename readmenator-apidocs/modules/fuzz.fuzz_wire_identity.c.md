# `fuzz/fuzz_wire_identity.c`

> Source: [fuzz/fuzz_wire_identity.c:1](../../fuzz/fuzz_wire_identity.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

wire_identity (spec/wire_identity.md) over hostile header lists and extension bodies.

Oracle:

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`MAXH`](#maxh)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_wire_identity_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_wire_identity_h__wid_ech_grease["wire_identity.wid_ech_grease"]
    n_include_wire_identity_h__wid_h2_order["wire_identity.wid_h2_order"]
    n_include_wire_identity_h__wid_h2_rank["wire_identity.wid_h2_rank"]
    n_include_wire_identity_h__wid_rsl_parse["wire_identity.wid_rsl_parse"]
    n_fuzz_fuzz_wire_identity_c__LLVMFuzzerTestOneInput -.-> n_include_wire_identity_h__wid_ech_grease
    n_fuzz_fuzz_wire_identity_c__LLVMFuzzerTestOneInput -.-> n_include_wire_identity_h__wid_h2_order
    n_fuzz_fuzz_wire_identity_c__LLVMFuzzerTestOneInput -.-> n_include_wire_identity_h__wid_h2_rank
    n_fuzz_fuzz_wire_identity_c__LLVMFuzzerTestOneInput -.-> n_include_wire_identity_h__wid_rsl_parse
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_wire_identity.c:12](../../fuzz/fuzz_wire_identity.c#L12)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`wid_ech_grease`](include.wire_identity.h.md#wid_ech_grease), [`wid_h2_order`](include.wire_identity.h.md#wid_h2_order), [`wid_h2_rank`](include.wire_identity.h.md#wid_h2_rank), [`wid_rsl_parse`](include.wire_identity.h.md#wid_rsl_parse)

---

## Macros

<a id="maxh"></a>

### `MAXH`

`macro` | [fuzz/fuzz_wire_identity.c:10](../../fuzz/fuzz_wire_identity.c#L10)

```c
#define MAXH
```

---
