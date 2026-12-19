# `include/js_named.h`

> Source: [include/js_named.h:1](../../include/js_named.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`jnm_install`](#jnm_install)

## Functions

<a id="jnm_install"></a>

### `jnm_install`

`function` | [include/js_named.h:14](../../include/js_named.h#L14)

```c
int jnm_install(js_context *ctx);
```

Call after jn_seal, once the interface chains are final; again is a no-op.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---
