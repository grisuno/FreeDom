# `src/js_reflect.c`

> Source: [src/js_reflect.c:1](../../src/js_reflect.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

## Contents

- **Functions:** [`jrf_install`](#jrf_install), [`jrf_install_navigator`](#jrf_install_navigator)

## Functions

<a id="jrf_install"></a>

### `jrf_install`

`function` | [src/js_reflect.c:403](../../src/js_reflect.c#L403)

```c
int jrf_install(js_context *ctx)
```

Installs the surface.

Runs after jdx_install and before the custom elements. 0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jrf_install`](#jrf_install) (include/js_reflect.h:13).

---

<a id="jrf_install_navigator"></a>

### `jrf_install_navigator`

`function` | [src/js_reflect.c:407](../../src/js_reflect.c#L407)

```c
int jrf_install_navigator(js_context *ctx)
```

navigator's permission-gated APIs, which exist and answer "denied".

Trusted pages only, before jn_seal. 0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jrf_install_navigator`](#jrf_install_navigator) (include/js_reflect.h:17).

---
