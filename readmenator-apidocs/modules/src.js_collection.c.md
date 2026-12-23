# `src/js_collection.c`

> Source: [src/js_collection.c:1](../../src/js_collection.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`jcl_install`](#jcl_install)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_collection_c__jcl_install(["jcl_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_collection_c__jcl_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_collection_c__jcl_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="jcl_install"></a>

### `jcl_install`

`function` | [src/js_collection.c:58](../../src/js_collection.c#L58)

```c
int jcl_install(js_context *jc)
```

Defines __liveColl(read), a collection over what read() returns now, and the members of HTMLCollection.prototype.

Requires `document` and the interface prototypes. 0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jcl_install`](#jcl_install) (include/js_collection.h:9).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
