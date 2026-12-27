# `fuzz/fuzz_cert_status.c`

> Source: [fuzz/fuzz_cert_status.c:1](../../fuzz/fuzz_cert_status.c#L1) | language `c` | coverage 20.0% | [API index](../index.md)

Stapled OCSP bytes come from the server: no crash, no leak, and without the authority's key no input may read as good or revoked (spec/cert_status.md).

Seeds itself with a signed answer.

## Contents

- **Functions:** [`LLVMFuzzerMutate`](#llvmfuzzermutate), [`LLVMFuzzerInitialize`](#llvmfuzzerinitialize), [`LLVMFuzzerCustomMutator`](#llvmfuzzercustommutator), [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_cert_status_c__LLVMFuzzerCustomMutator(["LLVMFuzzerCustomMutator"])
    n_fuzz_fuzz_cert_status_c__LLVMFuzzerMutate(["LLVMFuzzerMutate"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_cert_status_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_src_cert_status_c__cst_judge["cert_status.cst_judge"]
    n_fuzz_fuzz_cert_status_c__LLVMFuzzerCustomMutator --> n_fuzz_fuzz_cert_status_c__LLVMFuzzerMutate
    n_fuzz_fuzz_cert_status_c__LLVMFuzzerCustomMutator -.-> n_src_wamr_glue_c__memcpy
    n_fuzz_fuzz_cert_status_c__LLVMFuzzerTestOneInput -.-> n_src_cert_status_c__cst_judge
```

## Functions

<a id="llvmfuzzermutate"></a>

### `LLVMFuzzerMutate`

`function` | [fuzz/fuzz_cert_status.c:15](../../fuzz/fuzz_cert_status.c#L15)

```c
size_t LLVMFuzzerMutate(uint8_t *data, size_t size, size_t max);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |
| `max` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerCustomMutator`](#llvmfuzzercustommutator)

---

<a id="llvmfuzzerinitialize"></a>

### `LLVMFuzzerInitialize`

`function` | [fuzz/fuzz_cert_status.c:38](../../fuzz/fuzz_cert_status.c#L38)

```c
int LLVMFuzzerInitialize(int *argc, char ***argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int *` |  |  |
| `argv` | `char ***` |  |  |

**Returns:** `int`

---

<a id="llvmfuzzercustommutator"></a>

### `LLVMFuzzerCustomMutator`

`function` | [fuzz/fuzz_cert_status.c:62](../../fuzz/fuzz_cert_status.c#L62)

```c
size_t LLVMFuzzerCustomMutator(uint8_t *data, size_t size, size_t max, unsigned int seed)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |
| `max` | `size_t` |  |  |
| `seed` | `unsigned int` |  |  |

**Returns:** `size_t`

*Calls:* [`LLVMFuzzerMutate`](#llvmfuzzermutate), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_cert_status.c:67](../../fuzz/fuzz_cert_status.c#L67)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`cst_judge`](src.cert_status.c.md#cst_judge)

---
