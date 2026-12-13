# `src/js_idl.c`

> Source: [src/js_idl.c:1](../../src/js_idl.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

## Contents

- **Functions:** [`jid_install`](#jid_install), [`jid_finish`](#jid_finish)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_idl_c__jid_install(["jid_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_idl_c__jid_finish(["jid_finish"])
    n_src_js_idl_c__jid_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_idl_c__jid_install -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_idl_c__jid_finish -.-> n_src_js_native_c__jn_host_eval
    n_src_js_idl_c__jid_finish -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="jid_install"></a>

### `jid_install`

`function` | [src/js_idl.c:158](../../src/js_idl.c#L158)

```c
int jid_install(js_context *jc)
```

Host helper for the shims, defined before them: __idlNew(interface, fields) builds an object whose fields the interface's prototype answers.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jid_install`](#jid_install) (include/js_idl.h:9).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---

<a id="jid_finish"></a>

### `jid_finish`

`function` | [src/js_idl.c:168](../../src/js_idl.c#L168)

```c
int jid_finish(js_context *jc)
```

After every other shim: prototype accessors for the members the instances already carry, and the window members that were missing.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jid_finish`](#jid_finish) (include/js_idl.h:13).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
