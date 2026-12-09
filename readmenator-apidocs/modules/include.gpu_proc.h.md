# `include/gpu_proc.h`

> Source: [include/gpu_proc.h:1](../../include/gpu_proc.h#L1) | language `h` | coverage 66.7% | [API index](../index.md)

## Contents

- **Enums:** [`gpu_status`](#gpu_status)
- **Type Aliases:** [`gpu_client`](#gpu_client), [`gpu_exec`](#gpu_exec)
- **Functions:** [`gpu_client_new`](#gpu_client_new), [`gpu_client_reset`](#gpu_client_reset), [`gpu_client_free`](#gpu_client_free), [`gpu_proc_main`](#gpu_proc_main), [`gpu_exec_open`](#gpu_exec_open), [`gpu_exec_run`](#gpu_exec_run), [`gpu_exec_close`](#gpu_exec_close)
- **Macros:** [`GPU_DEADLINE_MS`](#gpu_deadline_ms)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class gpu_status
    <<enum>> gpu_status
    class gpu_client
    <<type_alias>> gpu_client
    class gpu_exec
    <<type_alias>> gpu_exec
```

## Enums

<a id="gpu_status"></a>

### `gpu_status`

`enum` | [include/gpu_proc.h:25](../../include/gpu_proc.h#L25)

```c
typedef enum gpu_status
```

Reply status of one exec.

---

## Type Aliases

<a id="gpu_client"></a>

### `gpu_client`

`type_alias` | [include/gpu_proc.h:33](../../include/gpu_proc.h#L33)

```c
typedef struct gpu_client gpu_client;
```

define GPU_DEADLINE_MS 5000u

---

<a id="gpu_exec"></a>

### `gpu_exec`

`type_alias` | [include/gpu_proc.h:52](../../include/gpu_proc.h#L52)

```c
typedef struct gpu_exec gpu_exec;
```

--- executor (gpu_exec.c), the part that calls GL; usable in-process by tests ---

---

## Functions

<a id="gpu_client_new"></a>

### `gpu_client_new`

`function` | [include/gpu_proc.h:38](../../include/gpu_proc.h#L38)

```c
gpu_client *gpu_client_new(const char *exe);
```

exe: the binary to exec with --gpu-process (NULL = fork only and run gpu_proc_main in the child: tests).

Nothing is spawned until the first gpu_client_exec. NULL on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `exe` | `char *` |  |  |

**Returns:** `gpu_client *`

---

<a id="gpu_client_reset"></a>

### `gpu_client_reset`

`function` | [include/gpu_proc.h:45](../../include/gpu_proc.h#L45)

```c
void gpu_client_reset(gpu_client *g);
```

Kills the process (if any); the next exec starts clean.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `gpu_client *` |  |  |

*Called by:* [`tab_load_full`](src.tab_parent.c.md#tab_load_full)

---

<a id="gpu_client_free"></a>

### `gpu_client_free`

`function` | [include/gpu_proc.h:46](../../include/gpu_proc.h#L46)

```c
void gpu_client_free(gpu_client *g);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `gpu_client *` |  |  |

*Called by:* [`tab_set_webgl`](src.tab.c.md#tab_set_webgl), [`tab_close`](src.tab_parent.c.md#tab_close)

---

<a id="gpu_proc_main"></a>

### `gpu_proc_main`

`function` | [include/gpu_proc.h:49](../../include/gpu_proc.h#L49)

```c
void gpu_proc_main(int in_fd, int out_fd);
```

Process entry: serves in_fd -> out_fd until EOF.

Never returns.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `in_fd` | `int` |  |  |
| `out_fd` | `int` |  |  |

*Called by:* [`main`](src.freedom.c.md#main)

---

<a id="gpu_exec_open"></a>

### `gpu_exec_open`

`function` | [include/gpu_proc.h:54](../../include/gpu_proc.h#L54)

```c
gpu_exec *gpu_exec_open(void);
```

Opens the driver (surfaceless EGL, GLES 3.0, robust access).

NULL when unavailable.

**Returns:** `gpu_exec *`

*Called by:* [`LLVMFuzzerInitialize`](fuzz.fuzz_gpu_exec.c.md#llvmfuzzerinitialize), [`gpu_proc_main`](src.gpu_proc.c.md#gpu_proc_main)

---

<a id="gpu_exec_run"></a>

### `gpu_exec_run`

`function` | [include/gpu_proc.h:56](../../include/gpu_proc.h#L56)

```c
int gpu_exec_run(gpu_exec *x, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen, size_t *rcap);
```

Executes a stream that passed glw_check; appends reply records.

0 ok, -1 internal error.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `gpu_exec *` |  |  |
| `stream` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `reply` | `uint8_t **` |  |  |
| `rlen` | `size_t *` |  |  |
| `rcap` | `size_t *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_gpu_exec.c.md#llvmfuzzertestoneinput), [`gpu_proc_main`](src.gpu_proc.c.md#gpu_proc_main)

---

<a id="gpu_exec_close"></a>

### `gpu_exec_close`

`function` | [include/gpu_proc.h:58](../../include/gpu_proc.h#L58)

```c
void gpu_exec_close(gpu_exec *x);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `gpu_exec *` |  |  |

*Called by:* [`gpu_proc_main`](src.gpu_proc.c.md#gpu_proc_main)

---

## Macros

<a id="gpu_deadline_ms"></a>

### `GPU_DEADLINE_MS`

`macro` | [include/gpu_proc.h:32](../../include/gpu_proc.h#L32)

```c
#define GPU_DEADLINE_MS
```

---
