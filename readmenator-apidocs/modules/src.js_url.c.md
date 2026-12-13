# `src/js_url.c`

> Source: [src/js_url.c:1](../../src/js_url.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Classes:** [`URLSearchParams`](#urlsearchparams), [`URL`](#url)
- **Functions:** [`ju_install`](#ju_install)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class URLSearchParams
    class URL
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_url_c__ju_install(["ju_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_url_c__ju_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_url_c__ju_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Classes

<a id="urlsearchparams"></a>

### `URLSearchParams`

`class` | [src/js_url.c:28](../../src/js_url.c#L28)

```c
" class URLSearchParams{\n"
```

---

<a id="url"></a>

### `URL`

`class` | [src/js_url.c:56](../../src/js_url.c#L56)

```c
" class URL{\n"
```

---

## Functions

<a id="ju_install"></a>

### `ju_install`

`function` | [src/js_url.c:129](../../src/js_url.c#L129)

```c
int ju_install(js_context *jc)
```

Defines both on the global.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ju_install`](#ju_install) (include/js_url.h:8).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
