# `src/gpu_exec.c`

> Source: [src/gpu_exec.c:1](../../src/gpu_exec.c#L1) | language `c` | coverage 23.1% | [API index](../index.md)

## Contents

- **Structs:** [`ulocation`](#ulocation), [`gctx`](#gctx), [`gpu_exec`](#gpu_exec)
- **Type Aliases:** [`loc`](#loc), [`live`](#live)
- **Functions:** [`process`](#process), [`gpu_exec_open`](#gpu_exec_open), [`gpu_exec_close`](#gpu_exec_close), [`gpu_exec_run`](#gpu_exec_run)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source), [`CREATE`](#create), [`DELETE`](#delete)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class loc
    <<type_alias>> loc
    class ulocation
    <<struct>> ulocation
    class live
    <<type_alias>> live
    class gctx
    <<struct>> gctx
    class gpu_exec
    <<struct>> gpu_exec
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_gpu_exec_c__gpu_exec_run(["gpu_exec_run"])
    n_src_gpu_exec_c__CREATE(["CREATE"])
    n_src_gpu_exec_c__DELETE(["DELETE"])
    n_include_gl_wire_h__glw_next["gl_wire.glw_next"]
    n_src_gl_wire_c__glw_read_hdr["gl_wire.glw_read_hdr"]
    n_src_pv_media_c__present["pv_media.present"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_gpu_exec_c__gpu_exec_run --> n_src_gpu_exec_c__CREATE
    n_src_gpu_exec_c__gpu_exec_run --> n_src_gpu_exec_c__DELETE
    n_src_gpu_exec_c__gpu_exec_run -.-> n_include_gl_wire_h__glw_next
    n_src_gpu_exec_c__gpu_exec_run -.-> n_src_gl_wire_c__glw_read_hdr
    n_src_gpu_exec_c__gpu_exec_run -.-> n_src_pv_media_c__present
    n_src_gpu_exec_c__gpu_exec_run -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="ulocation"></a>

### `ulocation`

`struct` | [src/gpu_exec.c:29](../../src/gpu_exec.c#L29)

```c
typedef struct ulocation { GLint loc; uint32_t prog; } ulocation;
```

---

<a id="gctx"></a>

### `gctx`

`struct` | [src/gpu_exec.c:31](../../src/gpu_exec.c#L31)

```c
typedef struct gctx
```

---

<a id="gpu_exec"></a>

### `gpu_exec`

`struct` | [src/gpu_exec.c:44](../../src/gpu_exec.c#L44)

```c
struct gpu_exec
```

---

## Type Aliases

<a id="loc"></a>

### `loc`

`type_alias` | [src/gpu_exec.c:28](../../src/gpu_exec.c#L28)

```c
typedef struct ulocation { GLint loc;
```

---

<a id="live"></a>

### `live`

`type_alias` | [src/gpu_exec.c:30](../../src/gpu_exec.c#L30)

```c
typedef struct gctx { int live;
```

---

## Functions

<a id="process"></a>

### `process`

`function` | [src/gpu_exec.c:3](../../src/gpu_exec.c#L3)

```c
* the GPU process (or in-process in its test). Page ids are never GL names: each context maps * them through its own tables, so a page can only reach objects it created in that context. * * WebGL rule
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `test` | `or in-process in its` |  |  |

**Returns:** `* the GPU`

---

<a id="gpu_exec_open"></a>

### `gpu_exec_open`

`function` | [src/gpu_exec.c:57](../../src/gpu_exec.c#L57)

```c
gpu_exec *gpu_exec_open(void)
```

Opens the driver (surfaceless EGL, GLES 3.0, robust access).

NULL when unavailable.

**Returns:** `gpu_exec *`

> **Inherited:** Documentation from [`gpu_exec_open`](#gpu_exec_open) (include/gpu_proc.h:54).

---

<a id="gpu_exec_close"></a>

### `gpu_exec_close`

`function` | [src/gpu_exec.c:88](../../src/gpu_exec.c#L88)

```c
void gpu_exec_close(gpu_exec *x)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `gpu_exec *` |  |  |

---

<a id="gpu_exec_run"></a>

### `gpu_exec_run`

`function` | [src/gpu_exec.c:293](../../src/gpu_exec.c#L293)

```c
int gpu_exec_run(gpu_exec *x, const uint8_t *s, size_t len, uint8_t **r, size_t *rn, size_t *rcap)
```

Executes a stream that passed glw_check; appends reply records.

0 ok, -1 internal error.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `gpu_exec *` |  |  |
| `s` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `r` | `uint8_t **` |  |  |
| `rn` | `size_t *` |  |  |
| `rcap` | `size_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`gpu_exec_run`](#gpu_exec_run) (include/gpu_proc.h:56).

*Calls:* [`glw_next`](include.gl_wire.h.md#glw_next), [`glw_read_hdr`](src.gl_wire.c.md#glw_read_hdr), [`CREATE`](#create), [`DELETE`](#delete), [`present`](src.pv_media.c.md#present), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/gpu_exec.c:15](../../src/gpu_exec.c#L15)

```c
#define _POSIX_C_SOURCE
```

gpu_exec -- runs validated WebGL command streams on the driver (spec/webgl.md).

Lives only in the GPU process (or in-process in its test). Page ids are never GL names: each context maps them through its own tables, so a page can only reach objects it created in that context.

WebGL rules enforced here because GLES would otherwise read client memory:
  - vertexAttribPointer with no ARRAY_BUFFER bound is INVALID_OPERATION (GLES: client pointer);
  - a draw with an enabled attribute that has no buffer is INVALID_OPERATION;
  - drawElements with no ELEMENT_ARRAY_BUFFER bound is INVALID_OPERATION;
  - unpack/pack alignment are pinned to 1 and the stream has no pixelStore: every pixel blob is
    exactly the tight size gl_wire checked.
Out-of-range reads inside buffers are left to robust buffer access (required at context
creation; without it there is no executor).

---

<a id="create"></a>

### `CREATE`

`macro` | [src/gpu_exec.c:308](../../src/gpu_exec.c#L308)

```c
#define CREATE(KIND, GEN)
```

*Called by:* [`gpu_exec_run`](#gpu_exec_run)

---

<a id="delete"></a>

### `DELETE`

`macro` | [src/gpu_exec.c:310](../../src/gpu_exec.c#L310)

```c
#define DELETE(KIND, DEL)
```

*Called by:* [`gpu_exec_run`](#gpu_exec_run)

---
