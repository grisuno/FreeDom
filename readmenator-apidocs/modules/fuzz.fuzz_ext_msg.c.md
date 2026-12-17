# `fuzz/fuzz_ext_msg.c`

> Source: [fuzz/fuzz_ext_msg.c:1](../../fuzz/fuzz_ext_msg.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Structs:** [`shadow`](#shadow), [`pshadow`](#pshadow)
- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class shadow
    <<struct>> shadow
    class pshadow
    <<struct>> pshadow
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_ext_msg_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_ext_msg_h__xm_bg_gone["ext_msg.xm_bg_gone"]
    n_include_ext_msg_h__xm_delivery_free["ext_msg.xm_delivery_free"]
    n_include_ext_msg_h__xm_from_bg["ext_msg.xm_from_bg"]
    n_include_ext_msg_h__xm_from_window["ext_msg.xm_from_window"]
    n_include_ext_msg_h__xm_init["ext_msg.xm_init"]
    n_include_ext_msg_h__xm_live["ext_msg.xm_live"]
    n_include_ext_msg_h__xm_notice["ext_msg.xm_notice"]
    n_include_ext_msg_h__xm_parse["ext_msg.xm_parse"]
    n_include_ext_msg_h__xm_ports_live["ext_msg.xm_ports_live"]
    n_src_ext_msg_c__xm_gone["ext_msg.xm_gone"]
    n_src_gpu_exec_c__live["gpu_exec.live"]
    n_fuzz_fuzz_ext_msg_c__LLVMFuzzerTestOneInput -.-> n_include_ext_msg_h__xm_bg_gone
    n_fuzz_fuzz_ext_msg_c__LLVMFuzzerTestOneInput -.-> n_include_ext_msg_h__xm_delivery_free
    n_fuzz_fuzz_ext_msg_c__LLVMFuzzerTestOneInput -.-> n_include_ext_msg_h__xm_from_bg
    n_fuzz_fuzz_ext_msg_c__LLVMFuzzerTestOneInput -.-> n_include_ext_msg_h__xm_from_window
    n_fuzz_fuzz_ext_msg_c__LLVMFuzzerTestOneInput -.-> n_include_ext_msg_h__xm_init
    n_fuzz_fuzz_ext_msg_c__LLVMFuzzerTestOneInput -.-> n_include_ext_msg_h__xm_live
    n_fuzz_fuzz_ext_msg_c__LLVMFuzzerTestOneInput -.-> n_include_ext_msg_h__xm_notice
    n_fuzz_fuzz_ext_msg_c__LLVMFuzzerTestOneInput -.-> n_include_ext_msg_h__xm_parse
    n_fuzz_fuzz_ext_msg_c__LLVMFuzzerTestOneInput -.-> n_include_ext_msg_h__xm_ports_live
    n_fuzz_fuzz_ext_msg_c__LLVMFuzzerTestOneInput -.-> n_src_ext_msg_c__xm_gone
    n_fuzz_fuzz_ext_msg_c__LLVMFuzzerTestOneInput -.-> n_src_gpu_exec_c__live
```

## Structs

<a id="shadow"></a>

### `shadow`

`struct` | [fuzz/fuzz_ext_msg.c:14](../../fuzz/fuzz_ext_msg.c#L14)

```c
typedef struct { uint64_t id, local; uint32_t from, to; uint16_t ext; int open; } shadow;
```

---

<a id="pshadow"></a>

### `pshadow`

`struct` | [fuzz/fuzz_ext_msg.c:26](../../fuzz/fuzz_ext_msg.c#L26)

```c
typedef struct { uint64_t id, local; uint32_t uid; uint16_t ext; int open; } pshadow;
```

runtime.connect ports

---

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_ext_msg.c:42](../../fuzz/fuzz_ext_msg.c#L42)

```c
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`xm_bg_gone`](include.ext_msg.h.md#xm_bg_gone), [`xm_delivery_free`](include.ext_msg.h.md#xm_delivery_free), [`xm_from_bg`](include.ext_msg.h.md#xm_from_bg), [`xm_from_window`](include.ext_msg.h.md#xm_from_window), [`xm_init`](include.ext_msg.h.md#xm_init), [`xm_live`](include.ext_msg.h.md#xm_live), [`xm_notice`](include.ext_msg.h.md#xm_notice), [`xm_parse`](include.ext_msg.h.md#xm_parse), [`xm_ports_live`](include.ext_msg.h.md#xm_ports_live), [`xm_gone`](src.ext_msg.c.md#xm_gone), [`live`](src.gpu_exec.c.md#live)

---
