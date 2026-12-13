# `include/js_inner_text.h`

> Source: [include/js_inner_text.h:1](../../include/js_inner_text.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

js_inner_text -- HTMLElement.innerText as rendered (HTML 3.2.7, spec/js_inner_text.md).

## Contents

- **Functions:** [`jit_install`](#jit_install)

## Functions

<a id="jit_install"></a>

### `jit_install`

`function` | [include/js_inner_text.h:8](../../include/js_inner_text.h#L8)

```c
int jit_install(js_context *ctx);
```

Defines the host-private __innerText(el) and __setInnerText(el, text).

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---
