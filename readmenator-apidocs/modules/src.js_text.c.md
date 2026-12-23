# `src/js_text.c`

> Source: [src/js_text.c:1](../../src/js_text.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Classes:** [`TextDecoder`](#textdecoder), [`TextEncoder`](#textencoder)
- **Functions:** [`jtx_install`](#jtx_install)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class TextDecoder
    class TextEncoder
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_text_c__jtx_install(["jtx_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_text_c__jtx_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_text_c__jtx_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Classes

<a id="textdecoder"></a>

### `TextDecoder`

`class` | [src/js_text.c:16](../../src/js_text.c#L16)

```c
" class TextDecoder{\n"
```

---

<a id="textencoder"></a>

### `TextEncoder`

`class` | [src/js_text.c:27](../../src/js_text.c#L27)

```c
" class TextEncoder{ constructor(){ E.set(this,1); }\n"
```

---

## Functions

<a id="jtx_install"></a>

### `jtx_install`

`function` | [src/js_text.c:137](../../src/js_text.c#L137)

```c
int jtx_install(js_context *jc)
```

Defines both on the global.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jtx_install`](#jtx_install) (include/js_text.h:8).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
