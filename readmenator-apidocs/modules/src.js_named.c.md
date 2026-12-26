# `src/js_named.c`

> Source: [src/js_named.c:1](../../src/js_named.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`jnm_prepare`](#jnm_prepare), [`jnm_install`](#jnm_install)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_named_c__jnm_prepare(["jnm_prepare"])
    n_src_js_native_c__jn_class_id["js_native.jn_class_id"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_named_c__jnm_install(["jnm_install"])
    n_src_js_named_c__jnm_prepare -.-> n_src_js_native_c__jn_class_id
    n_src_js_named_c__jnm_prepare -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_named_c__jnm_install -.-> n_src_js_native_c__jn_class_id
    n_src_js_named_c__jnm_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="jnm_prepare"></a>

### `jnm_prepare`

`function` | [src/js_named.c:78](../../src/js_named.c#L78)

```c
int jnm_prepare(js_context *jc)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

*Calls:* [`jn_class_id`](src.js_native.c.md#jn_class_id), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---

<a id="jnm_install"></a>

### `jnm_install`

`function` | [src/js_named.c:115](../../src/js_named.c#L115)

```c
int jnm_install(js_context *jc)
```

Call after jn_seal, once the interface chains are final; again is a no-op.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jnm_install`](#jnm_install) (include/js_named.h:14).

*Calls:* [`jn_class_id`](src.js_native.c.md#jn_class_id), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
