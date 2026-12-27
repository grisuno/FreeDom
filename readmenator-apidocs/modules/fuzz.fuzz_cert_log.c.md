# `fuzz/fuzz_cert_log.c`

> Source: [fuzz/fuzz_cert_log.c:1](../../fuzz/fuzz_cert_log.c#L1) | language `c` | coverage 40.0% | [API index](../index.md)

Receipts are the server's bytes: no crash, no leak, and without a log's key none may count (spec/cert_log.md).

The input is an SCT list, judged both inside and outside the certificate.

## Contents

- **Functions:** [`LLVMFuzzerMutate`](#llvmfuzzermutate), [`LLVMFuzzerInitialize`](#llvmfuzzerinitialize), [`LLVMFuzzerCustomMutator`](#llvmfuzzercustommutator), [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_cert_log_c__LLVMFuzzerCustomMutator(["LLVMFuzzerCustomMutator"])
    n_fuzz_fuzz_cert_log_c__LLVMFuzzerMutate(["LLVMFuzzerMutate"])
    n_include_cert_log_h__clg_known["cert_log.clg_known"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_cert_log_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_cert_log_h__clg_check["cert_log.clg_check"]
    n_src_cert_log_c__clg_judge["cert_log.clg_judge"]
    n_fuzz_fuzz_cert_log_c__LLVMFuzzerCustomMutator --> n_fuzz_fuzz_cert_log_c__LLVMFuzzerMutate
    n_fuzz_fuzz_cert_log_c__LLVMFuzzerCustomMutator -.-> n_include_cert_log_h__clg_known
    n_fuzz_fuzz_cert_log_c__LLVMFuzzerCustomMutator -.-> n_src_wamr_glue_c__memcpy
    n_fuzz_fuzz_cert_log_c__LLVMFuzzerTestOneInput -.-> n_include_cert_log_h__clg_check
    n_fuzz_fuzz_cert_log_c__LLVMFuzzerTestOneInput -.-> n_include_cert_log_h__clg_known
    n_fuzz_fuzz_cert_log_c__LLVMFuzzerTestOneInput -.-> n_src_cert_log_c__clg_judge
```

## Functions

<a id="llvmfuzzermutate"></a>

### `LLVMFuzzerMutate`

`function` | [fuzz/fuzz_cert_log.c:12](../../fuzz/fuzz_cert_log.c#L12)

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

`function` | [fuzz/fuzz_cert_log.c:25](../../fuzz/fuzz_cert_log.c#L25)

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

`function` | [fuzz/fuzz_cert_log.c:33](../../fuzz/fuzz_cert_log.c#L33)

```c
size_t LLVMFuzzerCustomMutator(uint8_t *data, size_t size, size_t max, unsigned int seed)
```

A well-formed list naming a real log, so mutation starts past the parser.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |
| `max` | `size_t` |  |  |
| `seed` | `unsigned int` |  |  |

**Returns:** `size_t`

*Calls:* [`LLVMFuzzerMutate`](#llvmfuzzermutate), [`clg_known`](include.cert_log.h.md#clg_known), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_cert_log.c:51](../../fuzz/fuzz_cert_log.c#L51)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`clg_check`](include.cert_log.h.md#clg_check), [`clg_known`](include.cert_log.h.md#clg_known), [`clg_judge`](src.cert_log.c.md#clg_judge)

---
