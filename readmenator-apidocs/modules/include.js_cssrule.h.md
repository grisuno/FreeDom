# `include/js_cssrule.h`

> Source: [include/js_cssrule.h:1](../../include/js_cssrule.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`jcu_install`](#jcu_install)

## Functions

<a id="jcu_install"></a>

### `jcu_install`

`function` | [include/js_cssrule.h:15](../../include/js_cssrule.h#L15)

```c
int jcu_install(js_context *ctx);
```

Before js_adopt (which builds its sheets on the stores) and after the interface stubs.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---
