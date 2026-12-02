# `fuzz/fuzz_msg_port.c`

> Source: [fuzz/fuzz_msg_port.c:1](../../fuzz/fuzz_msg_port.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

fuzz_msg_port -- random transfer/route/close/gone against a naive model, plus mp_parse.

## Contents

- **Structs:** [`mch`](#mch)
- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_msg_port_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_msg_port_h__mp_close["msg_port.mp_close"]
    n_include_msg_port_h__mp_gone["msg_port.mp_gone"]
    n_include_msg_port_h__mp_init["msg_port.mp_init"]
    n_include_msg_port_h__mp_parse["msg_port.mp_parse"]
    n_include_msg_port_h__mp_route["msg_port.mp_route"]
    n_include_msg_port_h__mp_transfer["msg_port.mp_transfer"]
    n_fuzz_fuzz_msg_port_c__LLVMFuzzerTestOneInput -.-> n_include_msg_port_h__mp_close
    n_fuzz_fuzz_msg_port_c__LLVMFuzzerTestOneInput -.-> n_include_msg_port_h__mp_gone
    n_fuzz_fuzz_msg_port_c__LLVMFuzzerTestOneInput -.-> n_include_msg_port_h__mp_init
    n_fuzz_fuzz_msg_port_c__LLVMFuzzerTestOneInput -.-> n_include_msg_port_h__mp_parse
    n_fuzz_fuzz_msg_port_c__LLVMFuzzerTestOneInput -.-> n_include_msg_port_h__mp_route
    n_fuzz_fuzz_msg_port_c__LLVMFuzzerTestOneInput -.-> n_include_msg_port_h__mp_transfer
```

## Structs

<a id="mch"></a>

### `mch`

`struct` | [fuzz/fuzz_msg_port.c:9](../../fuzz/fuzz_msg_port.c#L9)

```c
typedef struct { uint64_t g; uint32_t h[2]; } mch;
```

---

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_msg_port.c:11](../../fuzz/fuzz_msg_port.c#L11)

```c
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`mp_close`](include.msg_port.h.md#mp_close), [`mp_gone`](include.msg_port.h.md#mp_gone), [`mp_init`](include.msg_port.h.md#mp_init), [`mp_parse`](include.msg_port.h.md#mp_parse), [`mp_route`](include.msg_port.h.md#mp_route), [`mp_transfer`](include.msg_port.h.md#mp_transfer)

---
