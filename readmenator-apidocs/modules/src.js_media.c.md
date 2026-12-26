# `src/js_media.c`

> Source: [src/js_media.c:1](../../src/js_media.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Classes:** [`TimeRanges`](#timeranges)
- **Structs:** [`jm_hook`](#jm_hook)
- **Type Aliases:** [`fn`](#fn)
- **Functions:** [`jm_touch`](#jm_touch), [`jm_install`](#jm_install)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class fn
    <<type_alias>> fn
    class jm_hook
    <<struct>> jm_hook
    class TimeRanges
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_media_c__jm_touch(["jm_touch"])
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_media_c__jm_install(["jm_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_media_c__jm_touch -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_media_c__jm_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_media_c__jm_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Classes

<a id="timeranges"></a>

### `TimeRanges`

`class` | [src/js_media.c:82](../../src/js_media.c#L82)

```c
" var KEY={}; class TimeRanges{ #r; constructor(k,r){ if(k!==KEY) throw new TypeError('Illegal constructor.'); this.#r=r; }"
```

---

## Structs

<a id="jm_hook"></a>

### `jm_hook`

`struct` | [src/js_media.c:38](../../src/js_media.c#L38)

```c
typedef struct jm_hook { jm_frames_fn fn; void *ctx; } jm_hook;
```

The hook rides as the native function's own data (never reachable from page script): a custom class would need a class id per runtime, and a stale static id names another class in the next.

---

## Type Aliases

<a id="fn"></a>

### `fn`

`type_alias` | [src/js_media.c:38](../../src/js_media.c#L38)

```c
typedef struct jm_hook { jm_frames_fn fn;
```

The hook rides as the native function's own data (never reachable from page script): a custom class would need a class id per runtime, and a stale static id names another class in the next.

---

## Functions

<a id="jm_touch"></a>

### `jm_touch`

`function` | [src/js_media.c:166](../../src/js_media.c#L166)

```c
void jm_touch(js_context *ctx, dom_node_id node)
```

The page shows this <video>: it loads as its attributes say, even when no script ever touched it.

DOM_NODE_NONE: the page's <audio> elements, which no view shows. Idempotent per element; nothing on a page without jm_install.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `node` | `dom_node_id` |  |  |

> **Inherited:** Documentation from [`jm_touch`](#jm_touch) (include/js_media.h:30).

*Calls:* [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---

<a id="jm_install"></a>

### `jm_install`

`function` | [src/js_media.c:179](../../src/js_media.c#L179)

```c
jd_status jm_install(js_context *ctx, jm_frames_fn frames, void *frames_ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `frames` | `jm_frames_fn` |  |  |
| `frames_ctx` | `void *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---
