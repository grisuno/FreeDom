# `include/js_cssom.h`

> Source: [include/js_cssom.h:1](../../include/js_cssom.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

js_cssom -- CSSStyleDeclaration objects shaped like Firefox's (spec/js_cssom.md).

## Contents

- **Functions:** [`jcso_install`](#jcso_install)

## Functions

<a id="jcso_install"></a>

### `jcso_install`

`function` | [include/js_cssom.h:14](../../include/js_cssom.h#L14)

```c
int jcso_install(js_context *ctx);
```

Installs getComputedStyle and the factory behind every element's `style` (__cssInline), and rebuilds CSSStyleDeclaration.prototype / CSSStyleProperties.prototype from Firefox's tables.

Requires `__dom` and the interface objects (after the modern shim). 0, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---
