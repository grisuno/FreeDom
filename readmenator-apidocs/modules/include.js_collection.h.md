# `include/js_collection.h`

> Source: [include/js_collection.h:1](../../include/js_collection.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

js_collection -- live HTMLCollection objects (spec/js_collection.md).

## Contents

- **Functions:** [`jcl_install`](#jcl_install)

## Functions

<a id="jcl_install"></a>

### `jcl_install`

`function` | [include/js_collection.h:9](../../include/js_collection.h#L9)

```c
int jcl_install(js_context *ctx);
```

Defines __liveColl(read), a collection over what read() returns now, and the members of HTMLCollection.prototype.

Requires `document` and the interface prototypes. 0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---
