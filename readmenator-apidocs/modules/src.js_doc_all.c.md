# `src/js_doc_all.c`

> Source: [src/js_doc_all.c:1](../../src/js_doc_all.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`jda_install`](#jda_install)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_doc_all_c__jda_install(["jda_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_doc_all_c__jda_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_doc_all_c__jda_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="jda_install"></a>

### `jda_install`

`function` | [src/js_doc_all.c:53](../../src/js_doc_all.c#L53)

```c
int jda_install(js_context *jc)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
