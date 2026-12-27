# `include/js_named.h`

> Source: [include/js_named.h:1](../../include/js_named.h#L1) | language `h` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`jnm_install`](#jnm_install), [`field`](#field)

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

<a id="field"></a>

### `field`

`function` | [include/js_named.h:17](../../include/js_named.h#L17)

```c
* field (HTML 3.1.7, 4.10.3). Names resolve once jnm_install ran. 0, or -1. */ int jnm_prepare(js_context *ctx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `HTML` |  |  |  |
| `4.10.3` |  |  |  |

**Returns:** `*`

*Called by:* [`xpn_read`](src.ext_pin.c.md#xpn_read), [`stp_build_unlock`](src.settings_page.c.md#stp_build_unlock)

---
