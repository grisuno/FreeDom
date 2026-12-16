# `fuzz/fuzz_mse_wire.c`

> Source: [fuzz/fuzz_mse_wire.c:1](../../fuzz/fuzz_mse_wire.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Structs:** [`io`](#io)
- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_mse_wire_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_mse_wire_h__mw_read_rep["mse_wire.mw_read_rep"]
    n_include_mse_wire_h__mw_read_req["mse_wire.mw_read_req"]
    n_include_mse_wire_h__mw_req_ok["mse_wire.mw_req_ok"]
    n_include_mse_wire_h__mw_write_rep["mse_wire.mw_write_rep"]
    n_include_mse_wire_h__mw_write_req["mse_wire.mw_write_req"]
    n_fuzz_fuzz_mse_wire_c__LLVMFuzzerTestOneInput -.-> n_include_mse_wire_h__mw_read_rep
    n_fuzz_fuzz_mse_wire_c__LLVMFuzzerTestOneInput -.-> n_include_mse_wire_h__mw_read_req
    n_fuzz_fuzz_mse_wire_c__LLVMFuzzerTestOneInput -.-> n_include_mse_wire_h__mw_req_ok
    n_fuzz_fuzz_mse_wire_c__LLVMFuzzerTestOneInput -.-> n_include_mse_wire_h__mw_write_rep
    n_fuzz_fuzz_mse_wire_c__LLVMFuzzerTestOneInput -.-> n_include_mse_wire_h__mw_write_req
```

## Structs

<a id="io"></a>

### `io`

`struct` `const` | [fuzz/fuzz_mse_wire.c:14](../../fuzz/fuzz_mse_wire.c#L14)

```c
typedef struct io { const uint8_t *in; size_t n, at; uint8_t *out; size_t on, ocap; } io;
```

---

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_mse_wire.c:31](../../fuzz/fuzz_mse_wire.c#L31)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`mw_read_rep`](include.mse_wire.h.md#mw_read_rep), [`mw_read_req`](include.mse_wire.h.md#mw_read_req), [`mw_req_ok`](include.mse_wire.h.md#mw_req_ok), [`mw_write_rep`](include.mse_wire.h.md#mw_write_rep), [`mw_write_req`](include.mse_wire.h.md#mw_write_req)

---
