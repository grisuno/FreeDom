# `src/js_doc_write.c`

> Source: [src/js_doc_write.c:1](../../src/js_doc_write.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`jdw_install`](#jdw_install)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_doc_write_c__jdw_install(["jdw_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_doc_write_c__jdw_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_doc_write_c__jdw_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="jdw_install"></a>

### `jdw_install`

`function` | [src/js_doc_write.c:71](../../src/js_doc_write.c#L71)

```c
int jdw_install(js_context *jc)
```

After jdx_install (it uses the dynamic-script loader), before jn_seal.

0, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jdw_install`](#jdw_install) (include/js_doc_write.h:15).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
