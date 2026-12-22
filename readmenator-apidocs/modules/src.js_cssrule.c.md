# `src/js_cssrule.c`

> Source: [src/js_cssrule.c:1](../../src/js_cssrule.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`jcu_install`](#jcu_install)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_cssrule_c__jcu_install(["jcu_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_cssrule_c__jcu_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_cssrule_c__jcu_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="jcu_install"></a>

### `jcu_install`

`function` | [src/js_cssrule.c:157](../../src/js_cssrule.c#L157)

```c
int jcu_install(js_context *jc)
```

Before js_adopt (which builds its sheets on the stores) and after the interface stubs.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jcu_install`](#jcu_install) (include/js_cssrule.h:15).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
