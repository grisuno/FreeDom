# `src/js_wasm.c`

> Source: [src/js_wasm.c:1](../../src/js_wasm.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Structs:** [`jw_mod`](#jw_mod), [`jw_host`](#jw_host), [`jw_inst`](#jw_inst)
- **Type Aliases:** [`refs`](#refs), [`jw_inst`](#jw_inst)
- **Functions:** [`jw_install`](#jw_install)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class refs
    <<type_alias>> refs
    class jw_mod
    <<struct>> jw_mod
    class jw_inst
    <<type_alias>> jw_inst
    class jw_host
    <<struct>> jw_host
    class jw_inst
    <<struct>> jw_inst
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_wasm_c__jw_install(["jw_install"])
    n_src_js_native_c__jn_class_id["js_native.jn_class_id"]
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_wasm_c__jw_install -.-> n_src_js_native_c__jn_class_id
    n_src_js_wasm_c__jw_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_wasm_c__jw_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Structs

<a id="jw_mod"></a>

### `jw_mod`

`struct` | [src/js_wasm.c:30](../../src/js_wasm.c#L30)

```c
typedef struct jw_mod
```

---

<a id="jw_host"></a>

### `jw_host`

`struct` | [src/js_wasm.c:37](../../src/js_wasm.c#L37)

```c
typedef struct jw_host { /* one imported JS function */
```

---

<a id="jw_inst"></a>

### `jw_inst`

`struct` | [src/js_wasm.c:45](../../src/js_wasm.c#L45)

```c
struct jw_inst
```

---

## Type Aliases

<a id="refs"></a>

### `refs`

`type_alias` | [src/js_wasm.c:29](../../src/js_wasm.c#L29)

```c
typedef struct jw_mod { int refs;
```

---

<a id="jw_inst"></a>

### `jw_inst`

`type_alias` | [src/js_wasm.c:34](../../src/js_wasm.c#L34)

```c
typedef struct jw_inst jw_inst;
```

---

## Functions

<a id="jw_install"></a>

### `jw_install`

`function` | [src/js_wasm.c:676](../../src/js_wasm.c#L676)

```c
jd_status jw_install(js_context *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jn_class_id`](src.js_native.c.md#jn_class_id), [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---
