# `fuzz/fuzz_gpu_exec.c`

> Source: [fuzz/fuzz_gpu_exec.c:1](../../fuzz/fuzz_gpu_exec.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

fuzz_gpu_exec -- the GPU process's executor against hostile, well-formed WebGL streams

## Contents

- **Functions:** [`LLVMFuzzerInitialize`](#llvmfuzzerinitialize), [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`A`](#a)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_gpu_exec_c__LLVMFuzzerInitialize(["LLVMFuzzerInitialize"])
    n_include_gpu_proc_h__gpu_exec_open["gpu_proc.gpu_exec_open"]
    n_fuzz_fuzz_gpu_exec_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_gl_wire_h__glw_reply_next["gl_wire.glw_reply_next"]
    n_include_gl_wire_h__glw_write_hdr["gl_wire.glw_write_hdr"]
    n_include_gpu_proc_h__gpu_exec_run["gpu_proc.gpu_exec_run"]
    n_src_gl_wire_c__glw_check["gl_wire.glw_check"]
    n_src_gl_wire_c__glw_read_hdr["gl_wire.glw_read_hdr"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_gpu_exec_c__LLVMFuzzerInitialize -.-> n_include_gpu_proc_h__gpu_exec_open
    n_fuzz_fuzz_gpu_exec_c__LLVMFuzzerTestOneInput -.-> n_include_gl_wire_h__glw_reply_next
    n_fuzz_fuzz_gpu_exec_c__LLVMFuzzerTestOneInput -.-> n_include_gl_wire_h__glw_write_hdr
    n_fuzz_fuzz_gpu_exec_c__LLVMFuzzerTestOneInput -.-> n_include_gpu_proc_h__gpu_exec_run
    n_fuzz_fuzz_gpu_exec_c__LLVMFuzzerTestOneInput -.-> n_src_gl_wire_c__glw_check
    n_fuzz_fuzz_gpu_exec_c__LLVMFuzzerTestOneInput -.-> n_src_gl_wire_c__glw_read_hdr
    n_fuzz_fuzz_gpu_exec_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="llvmfuzzerinitialize"></a>

### `LLVMFuzzerInitialize`

`function` | [fuzz/fuzz_gpu_exec.c:66](../../fuzz/fuzz_gpu_exec.c#L66)

```c
int LLVMFuzzerInitialize(int *argc, char ***argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int *` |  |  |
| `argv` | `char ***` |  |  |

**Returns:** `int`

*Calls:* [`gpu_exec_open`](include.gpu_proc.h.md#gpu_exec_open)

---

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_gpu_exec.c:75](../../fuzz/fuzz_gpu_exec.c#L75)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`glw_reply_next`](include.gl_wire.h.md#glw_reply_next), [`glw_write_hdr`](include.gl_wire.h.md#glw_write_hdr), [`gpu_exec_run`](include.gpu_proc.h.md#gpu_exec_run), [`glw_check`](src.gl_wire.c.md#glw_check), [`glw_read_hdr`](src.gl_wire.c.md#glw_read_hdr), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="a"></a>

### `A`

`macro` | [fuzz/fuzz_gpu_exec.c:36](../../fuzz/fuzz_gpu_exec.c#L36)

```c
#define A(...)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `...` |  |  |  |

---
