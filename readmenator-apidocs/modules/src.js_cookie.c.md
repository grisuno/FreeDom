# `src/js_cookie.c`

> Source: [src/js_cookie.c:1](../../src/js_cookie.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Structs:** [`jck_state`](#jck_state)
- **Type Aliases:** [`fn`](#fn)
- **Functions:** [`jck_install`](#jck_install)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class fn
    <<type_alias>> fn
    class jck_state
    <<struct>> jck_state
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_cookie_c__jck_install(["jck_install"])
    n_src_js_native_c__jn_class_id["js_native.jn_class_id"]
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_cookie_c__jck_install -.-> n_src_js_native_c__jn_class_id
    n_src_js_cookie_c__jck_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_cookie_c__jck_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Structs

<a id="jck_state"></a>

### `jck_state`

`struct` | [src/js_cookie.c:12](../../src/js_cookie.c#L12)

```c
typedef struct jck_state { jck_fn fn; void *user; } jck_state;
```

---

## Type Aliases

<a id="fn"></a>

### `fn`

`type_alias` | [src/js_cookie.c:11](../../src/js_cookie.c#L11)

```c
typedef struct jck_state { jck_fn fn;
```

include "cookie.h" include "js_native_internal.h"

---

## Functions

<a id="jck_install"></a>

### `jck_install`

`function` | [src/js_cookie.c:55](../../src/js_cookie.c#L55)

```c
jd_status jck_install(js_context *jc, jck_fn fn, void *user)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |
| `fn` | `jck_fn` |  |  |
| `user` | `void *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jn_class_id`](src.js_native.c.md#jn_class_id), [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---
