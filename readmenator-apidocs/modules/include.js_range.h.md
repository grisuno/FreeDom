# `include/js_range.h`

> Source: [include/js_range.h:1](../../include/js_range.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

js_range -- Range, StaticRange and Selection (DOM Standard 5, spec/js_range.md).

## Contents

- **Functions:** [`jrg_install`](#jrg_install)

## Functions

<a id="jrg_install"></a>

### `jrg_install`

`function` | [include/js_range.h:13](../../include/js_range.h#L13)

```c
int jrg_install(js_context *ctx);
```

Installs the interfaces, document.createRange/getSelection, and the host-private __ceKey (a key typed in an editable element).

After jdx_install and jrf_install. 0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---
