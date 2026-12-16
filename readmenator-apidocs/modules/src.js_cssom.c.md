# `src/js_cssom.c`

> Source: [src/js_cssom.c:1](../../src/js_cssom.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`jcso_install`](#jcso_install)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_cssom_c__jcso_install(["jcso_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_cssom_c__jcso_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_cssom_c__jcso_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="jcso_install"></a>

### `jcso_install`

`function` | [src/js_cssom.c:192](../../src/js_cssom.c#L192)

```c
int jcso_install(js_context *jc)
```

Installs getComputedStyle and the factory behind every element's `style` (__cssInline), and rebuilds CSSStyleDeclaration.prototype / CSSStyleProperties.prototype from Firefox's tables.

Requires `__dom` and the interface objects (after the modern shim). 0, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jcso_install`](#jcso_install) (include/js_cssom.h:14).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
