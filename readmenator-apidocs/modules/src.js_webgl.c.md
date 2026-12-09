# `src/js_webgl.c`

> Source: [src/js_webgl.c:1](../../src/js_webgl.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Structs:** [`jgl_stream`](#jgl_stream), [`jgl_state`](#jgl_state)
- **Type Aliases:** [`exec`](#exec)
- **Functions:** [`jgl_install`](#jgl_install)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class jgl_stream
    <<struct>> jgl_stream
    class exec
    <<type_alias>> exec
    class jgl_state
    <<struct>> jgl_state
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_webgl_c__jgl_install(["jgl_install"])
    n_src_js_native_c__jn_class_id["js_native.jn_class_id"]
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_js_webgl_c__jgl_install -.-> n_src_js_native_c__jn_class_id
    n_src_js_webgl_c__jgl_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_webgl_c__jgl_install -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_webgl_c__jgl_install -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="jgl_stream"></a>

### `jgl_stream`

`struct` | [src/js_webgl.c:16](../../src/js_webgl.c#L16)

```c
typedef struct jgl_stream { uint8_t *b; size_t n, cap; uint32_t flags; int used; } jgl_stream;
```

---

<a id="jgl_state"></a>

### `jgl_state`

`struct` | [src/js_webgl.c:18](../../src/js_webgl.c#L18)

```c
typedef struct jgl_state
```

---

## Type Aliases

<a id="exec"></a>

### `exec`

`type_alias` | [src/js_webgl.c:17](../../src/js_webgl.c#L17)

```c
typedef struct jgl_state { jgl_exec_fn exec;
```

---

## Functions

<a id="jgl_install"></a>

### `jgl_install`

`function` | [src/js_webgl.c:479](../../src/js_webgl.c#L479)

```c
jd_status jgl_install(js_context *ctx, jgl_exec_fn exec, void *user)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `exec` | `jgl_exec_fn` |  |  |
| `user` | `void *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jn_class_id`](src.js_native.c.md#jn_class_id), [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---
