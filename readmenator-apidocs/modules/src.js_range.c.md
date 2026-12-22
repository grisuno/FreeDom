# `src/js_range.c`

> Source: [src/js_range.c:1](../../src/js_range.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`jrg_install`](#jrg_install)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_range_c__jrg_install(["jrg_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_range_c__jrg_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_range_c__jrg_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="jrg_install"></a>

### `jrg_install`

`function` | [src/js_range.c:169](../../src/js_range.c#L169)

```c
int jrg_install(js_context *jc)
```

Installs the interfaces, document.createRange/getSelection, and the host-private __ceKey (a key typed in an editable element).

After jdx_install and jrf_install. 0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jrg_install`](#jrg_install) (include/js_range.h:13).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
