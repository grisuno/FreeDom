# `include/js_reflect.h`

> Source: [include/js_reflect.h:1](../../include/js_reflect.h#L1) | language `h` | coverage 66.7% | [API index](../index.md)

## Contents

- **Functions:** [`jrf_install`](#jrf_install), [`jrf_install_navigator`](#jrf_install_navigator)

## Functions

<a id="jrf_install"></a>

### `jrf_install`

`function` | [include/js_reflect.h:13](../../include/js_reflect.h#L13)

```c
int jrf_install(js_context *ctx);
```

Installs the surface.

Runs after jdx_install and before the custom elements. 0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---

<a id="jrf_install_navigator"></a>

### `jrf_install_navigator`

`function` | [include/js_reflect.h:17](../../include/js_reflect.h#L17)

```c
int jrf_install_navigator(js_context *ctx);
```

navigator's permission-gated APIs, which exist and answer "denied".

Trusted pages only, before jn_seal. 0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---
