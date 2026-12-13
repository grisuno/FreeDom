# `include/js_idl.h`

> Source: [include/js_idl.h:1](../../include/js_idl.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

js_idl -- what the platform's interfaces declare, over the host's own objects (spec/js_idl.md).

## Contents

- **Functions:** [`jid_install`](#jid_install), [`jid_finish`](#jid_finish)

## Functions

<a id="jid_install"></a>

### `jid_install`

`function` | [include/js_idl.h:9](../../include/js_idl.h#L9)

```c
int jid_install(js_context *ctx);
```

Host helper for the shims, defined before them: __idlNew(interface, fields) builds an object whose fields the interface's prototype answers.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---

<a id="jid_finish"></a>

### `jid_finish`

`function` | [include/js_idl.h:13](../../include/js_idl.h#L13)

```c
int jid_finish(js_context *ctx);
```

After every other shim: prototype accessors for the members the instances already carry, and the window members that were missing.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

*Called by:* [`jn_seal`](src.js_native.c.md#jn_seal)

---
