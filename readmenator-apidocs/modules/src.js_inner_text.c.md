# `src/js_inner_text.c`

> Source: [src/js_inner_text.c:1](../../src/js_inner_text.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`jit_install`](#jit_install)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_inner_text_c__jit_install(["jit_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_inner_text_c__jit_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_inner_text_c__jit_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="jit_install"></a>

### `jit_install`

`function` | [src/js_inner_text.c:69](../../src/js_inner_text.c#L69)

```c
int jit_install(js_context *jc)
```

Defines the host-private __innerText(el) and __setInnerText(el, text).

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jit_install`](#jit_install) (include/js_inner_text.h:8).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
