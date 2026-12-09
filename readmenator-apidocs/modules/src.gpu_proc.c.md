# `src/gpu_proc.c`

> Source: [src/gpu_proc.c:1](../../src/gpu_proc.c#L1) | language `c` | coverage 44.4% | [API index](../index.md)

## Contents

- **Structs:** [`gpu_client`](#gpu_client)
- **Functions:** [`denylist`](#denylist), [`gpu_proc_main`](#gpu_proc_main), [`gpu_client_new`](#gpu_client_new), [`gpu_client_reset`](#gpu_client_reset), [`gpu_client_free`](#gpu_client_free), [`gpu_client_exec`](#gpu_client_exec)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_gpu_proc_c__gpu_client_free(["gpu_client_free"])
    n_src_gpu_proc_c__gpu_client_reset(["gpu_client_reset"])
    n_src_gpu_proc_c__gpu_client_exec(["gpu_client_exec"])
    n_src_gpu_proc_c__gpu_proc_main(["gpu_proc_main"])
    n_include_gpu_proc_h__gpu_exec_close["gpu_proc.gpu_exec_close"]
    n_include_gpu_proc_h__gpu_exec_open["gpu_proc.gpu_exec_open"]
    n_include_gpu_proc_h__gpu_exec_run["gpu_proc.gpu_exec_run"]
    n_src_gl_wire_c__glw_check["gl_wire.glw_check"]
    n_src_gpu_proc_c__gpu_client_new(["gpu_client_new"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_include_chrome_layout_h__close["chrome_layout.close"]
    n_include_gl_wire_h__glw_reply_next["gl_wire.glw_reply_next"]
    n_src_gpu_proc_c__gpu_client_free --> n_src_gpu_proc_c__gpu_client_reset
    n_src_gpu_proc_c__gpu_client_exec --> n_src_gpu_proc_c__gpu_client_reset
    n_src_gpu_proc_c__gpu_proc_main -.-> n_include_gpu_proc_h__gpu_exec_close
    n_src_gpu_proc_c__gpu_proc_main -.-> n_include_gpu_proc_h__gpu_exec_open
    n_src_gpu_proc_c__gpu_proc_main -.-> n_include_gpu_proc_h__gpu_exec_run
    n_src_gpu_proc_c__gpu_proc_main -.-> n_src_gl_wire_c__glw_check
    n_src_gpu_proc_c__gpu_client_new -.-> n_src_wamr_glue_c__memcpy
    n_src_gpu_proc_c__gpu_client_reset -.-> n_include_chrome_layout_h__close
    n_src_gpu_proc_c__gpu_client_exec -.-> n_include_gl_wire_h__glw_reply_next
    n_src_gpu_proc_c__gpu_client_exec -.-> n_src_gl_wire_c__glw_check
```

## Structs

<a id="gpu_client"></a>

### `gpu_client`

`struct` | [src/gpu_proc.c:108](../../src/gpu_proc.c#L108)

```c
struct gpu_client
```

---

## Functions

<a id="denylist"></a>

### `denylist`

`function` | [src/gpu_proc.c:55](../../src/gpu_proc.c#L55)

```c
* seccomp denylist (no connect, bind, listen, accept, no non-AF_UNIX socket). */ (void)os_no_dump();
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `connect` | `no` |  |  |
| `socket` | `no non-AF_UNIX` |  |  |

**Returns:** `* seccomp`

---

<a id="gpu_proc_main"></a>

### `gpu_proc_main`

`function` | [src/gpu_proc.c:75](../../src/gpu_proc.c#L75)

```c
void gpu_proc_main(int in_fd, int out_fd)
```

Process entry: serves in_fd -> out_fd until EOF.

Never returns.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `in_fd` | `int` |  |  |
| `out_fd` | `int` |  |  |

> **Inherited:** Documentation from [`gpu_proc_main`](#gpu_proc_main) (include/gpu_proc.h:49).

*Calls:* [`gpu_exec_close`](include.gpu_proc.h.md#gpu_exec_close), [`gpu_exec_open`](include.gpu_proc.h.md#gpu_exec_open), [`gpu_exec_run`](include.gpu_proc.h.md#gpu_exec_run), [`glw_check`](src.gl_wire.c.md#glw_check)

---

<a id="gpu_client_new"></a>

### `gpu_client_new`

`function` | [src/gpu_proc.c:115](../../src/gpu_proc.c#L115)

```c
gpu_client *gpu_client_new(const char *exe)
```

exe: the binary to exec with --gpu-process (NULL = fork only and run gpu_proc_main in the child: tests).

Nothing is spawned until the first gpu_client_exec. NULL on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `exe` | `char *` |  |  |

**Returns:** `gpu_client *`

> **Inherited:** Documentation from [`gpu_client_new`](#gpu_client_new) (include/gpu_proc.h:38).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="gpu_client_reset"></a>

### `gpu_client_reset`

`function` | [src/gpu_proc.c:128](../../src/gpu_proc.c#L128)

```c
void gpu_client_reset(gpu_client *g)
```

Kills the process (if any); the next exec starts clean.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `gpu_client *` |  |  |

> **Inherited:** Documentation from [`gpu_client_reset`](#gpu_client_reset) (include/gpu_proc.h:45).

*Calls:* [`close`](include.chrome_layout.h.md#close)

*Called by:* [`gpu_client_exec`](#gpu_client_exec), [`gpu_client_free`](#gpu_client_free)

---

<a id="gpu_client_free"></a>

### `gpu_client_free`

`function` | [src/gpu_proc.c:140](../../src/gpu_proc.c#L140)

```c
void gpu_client_free(gpu_client *g)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `gpu_client *` |  |  |

*Calls:* [`gpu_client_reset`](#gpu_client_reset)

---

<a id="gpu_client_exec"></a>

### `gpu_client_exec`

`function` | [src/gpu_proc.c:198](../../src/gpu_proc.c#L198)

```c
gpu_status gpu_client_exec(gpu_client *g, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `gpu_client *` |  |  |
| `stream` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `reply` | `uint8_t **` |  |  |
| `rlen` | `size_t *` |  |  |

**Returns:** `gpu_status`

*Calls:* [`glw_reply_next`](include.gl_wire.h.md#glw_reply_next), [`glw_check`](src.gl_wire.c.md#glw_check), [`gpu_client_reset`](#gpu_client_reset)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/gpu_proc.c:6](../../src/gpu_proc.c#L6)

```c
#define _GNU_SOURCE
```

gpu_proc -- the GPU process and its parent-side client (spec/webgl.md).

Wire on the pipes: request [u32 len][stream]; response [u32 status][u32 len][reply records].

---
