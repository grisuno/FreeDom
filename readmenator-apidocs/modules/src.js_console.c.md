# `src/js_console.c`

> Source: [src/js_console.c:1](../../src/js_console.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`jcn_page_frame`](#jcn_page_frame), [`jcn_install`](#jcn_install)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_console_c__jcn_page_frame(["jcn_page_frame"])
    n_include_js_sandbox_h__js_loc_from_stack["js_sandbox.js_loc_from_stack"]
    n_src_js_console_c__jcn_install(["jcn_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_console_c__jcn_page_frame -.-> n_include_js_sandbox_h__js_loc_from_stack
    n_src_js_console_c__jcn_install -.-> n_src_js_native_c__jn_host_eval
```

## Functions

<a id="jcn_page_frame"></a>

### `jcn_page_frame`

`function` | [src/js_console.c:122](../../src/js_console.c#L122)

```c
int jcn_page_frame(const char *stack, char *file, size_t cap, int *line, int *col)
```

The first frame of [`stack`](src.textfield.c.md#stack) that is not host code ("<name>"): 1 with its place, 0 when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `stack` | `char *` |  |  |
| `file` | `char *` |  |  |
| `cap` | `size_t` |  |  |
| `line` | `int *` |  |  |
| `col` | `int *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jcn_page_frame`](#jcn_page_frame) (include/js_console.h:22).

*Calls:* [`js_loc_from_stack`](include.js_sandbox.h.md#js_loc_from_stack)

---

<a id="jcn_install"></a>

### `jcn_install`

`function` | [src/js_console.c:162](../../src/js_console.c#L162)

```c
int jcn_install(JSContext *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `JSContext *` |  |  |

**Returns:** `int`

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval)

---
