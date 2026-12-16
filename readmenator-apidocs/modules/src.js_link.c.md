# `src/js_link.c`

> Source: [src/js_link.c:1](../../src/js_link.c#L1) | language `c` | coverage 71.4% | [API index](../index.md)

## Contents

- **Structs:** [`jl_hook`](#jl_hook)
- **Type Aliases:** [`fn`](#fn)
- **Functions:** [`jl_install`](#jl_install), [`jl_start`](#jl_start), [`jl_fire`](#jl_fire)
- **Macros:** [`JL_SLOT`](#jl_slot)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class fn
    <<type_alias>> fn
    class jl_hook
    <<struct>> jl_hook
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_link_c__jl_install(["jl_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_link_c__jl_start(["jl_start"])
    n_src_js_link_c__jl_fire(["jl_fire"])
    n_src_js_link_c__jl_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_link_c__jl_install -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_link_c__jl_start -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_link_c__jl_fire -.-> n_src_js_sandbox_c__js_context_raw
```

## Structs

<a id="jl_hook"></a>

### `jl_hook`

`struct` | [src/js_link.c:13](../../src/js_link.c#L13)

```c
typedef struct jl_hook { jl_reply_fn fn; void *ctx; } jl_hook;
```

The hook rides as the native function's own data, never reachable from page script.

---

## Type Aliases

<a id="fn"></a>

### `fn`

`type_alias` | [src/js_link.c:13](../../src/js_link.c#L13)

```c
typedef struct jl_hook { jl_reply_fn fn;
```

The hook rides as the native function's own data, never reachable from page script.

---

## Functions

<a id="jl_install"></a>

### `jl_install`

`function` | [src/js_link.c:50](../../src/js_link.c#L50)

```c
jd_status jl_install(js_context *ctx, jl_reply_fn fn, void *fn_ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `fn` | `jl_reply_fn` |  |  |
| `fn_ctx` | `void *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`child_links_install`](src.tab_child_css.c.md#child_links_install)

---

<a id="jl_start"></a>

### `jl_start`

`function` | [src/js_link.c:87](../../src/js_link.c#L87)

```c
int jl_start(js_context *ctx, uint32_t id, dom_node_id h, const char *url, const char *dest)
```

Starts the request of link id on element h. dest is "style" or "script"; a data: url is the caller's to answer, not the network's.

Returns 0, or -1 when it could not be queued.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `id` | `uint32_t` |  |  |
| `h` | `dom_node_id` |  |  |
| `url` | `char *` |  |  |
| `dest` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jl_start`](#jl_start) (include/js_link.h:29).

*Calls:* [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---

<a id="jl_fire"></a>

### `jl_fire`

`function` | [src/js_link.c:94](../../src/js_link.c#L94)

```c
int jl_fire(js_context *ctx, dom_node_id h, int ok)
```

Queues load (ok) or error on element h, as a task of its own.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `h` | `dom_node_id` |  |  |
| `ok` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jl_fire`](#jl_fire) (include/js_link.h:32).

*Calls:* [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---

## Macros

<a id="jl_slot"></a>

### `JL_SLOT`

`macro` | [src/js_link.c:48](../../src/js_link.c#L48)

```c
#define JL_SLOT
```

Holds the [start, fire] pair; a "__" key, so the seal hides it like every other host key.

---
