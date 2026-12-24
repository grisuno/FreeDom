# `src/js_mse.c`

> Source: [src/js_mse.c:1](../../src/js_mse.c#L1) | language `c` | coverage 10.0% | [API index](../index.md)

## Contents

- **Structs:** [`parser`](#parser), [`jme_state`](#jme_state), [`window`](#window)
- **Type Aliases:** [`init`](#init), [`to`](#to)
- **Functions:** [`jme_state_new`](#jme_state_new), [`jme_state_free`](#jme_state_free), [`jme_install`](#jme_install)
- **Macros:** [`US`](#us)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class init
    <<type_alias>> init
    class parser
    <<struct>> parser
    class jme_state
    <<struct>> jme_state
    class to
    <<type_alias>> to
    class window
    <<struct>> window
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_mse_c__jme_install(["jme_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_shims_worker_js__def["worker.def"]
    n_src_js_mse_c__jme_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_mse_c__jme_install -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_mse_c__jme_install -.-> n_src_shims_worker_js__def
```

## Structs

<a id="parser"></a>

### `parser`

`struct` | [src/js_mse.c:17](../../src/js_mse.c#L17)

```c
typedef struct parser
```

---

<a id="jme_state"></a>

### `jme_state`

`struct` | [src/js_mse.c:25](../../src/js_mse.c#L25)

```c
struct jme_state
```

---

<a id="window"></a>

### `window`

`struct` | [src/js_mse.c:112](../../src/js_mse.c#L112)

```c
typedef struct window { int64_t offset, from, to; } window;
```

---

## Type Aliases

<a id="init"></a>

### `init`

`type_alias` | [src/js_mse.c:16](../../src/js_mse.c#L16)

```c
typedef struct parser { f4_init init;
```

define US 1e6

---

<a id="to"></a>

### `to`

`type_alias` | [src/js_mse.c:111](../../src/js_mse.c#L111)

```c
typedef struct window { int64_t offset, from, to;
```

---

## Functions

<a id="jme_state_new"></a>

### `jme_state_new`

`function` | [src/js_mse.c:31](../../src/js_mse.c#L31)

```c
jme_state *jme_state_new(jme_request_fn fn, void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fn` | `jme_request_fn` |  |  |
| `ctx` | `void *` |  |  |

**Returns:** `jme_state *`

---

<a id="jme_state_free"></a>

### `jme_state_free`

`function` | [src/js_mse.c:39](../../src/js_mse.c#L39)

```c
void jme_state_free(jme_state *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `jme_state *` |  |  |

---

<a id="jme_install"></a>

### `jme_install`

`function` | [src/js_mse.c:330](../../src/js_mse.c#L330)

```c
jd_status jme_install(js_context *jc, jme_state *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |
| `s` | `jme_state *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw), [`def`](src.shims.worker.js.md#def)

*Called by:* [`does`](src.tab_child_js.c.md#does)

---

## Macros

<a id="us"></a>

### `US`

`macro` | [src/js_mse.c:15](../../src/js_mse.c#L15)

```c
#define US
```

---
