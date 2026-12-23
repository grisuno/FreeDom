# `include/js_doc_write.h`

> Source: [include/js_doc_write.h:1](../../include/js_doc_write.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`jdw_install`](#jdw_install)

## Functions

<a id="jdw_install"></a>

### `jdw_install`

`function` | [include/js_doc_write.h:15](../../include/js_doc_write.h#L15)

```c
int jdw_install(js_context *jc);
```

After jdx_install (it uses the dynamic-script loader), before jn_seal.

0, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

---
