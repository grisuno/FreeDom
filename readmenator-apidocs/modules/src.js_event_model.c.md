# `src/js_event_model.c`

> Source: [src/js_event_model.c:1](../../src/js_event_model.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`jev_install`](#jev_install)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_event_model_c__jev_install(["jev_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_event_model_c__jev_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_event_model_c__jev_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="jev_install"></a>

### `jev_install`

`function` | [src/js_event_model.c:168](../../src/js_event_model.c#L168)

```c
int jev_install(js_context *jc)
```

Defines Event and its subclasses, document-independent, and the host's side of them: __mkEvent, __hostEvent, __evState, __evSet, __mkLegacyEvent.

Runs before every other DOM shim. 0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jev_install`](#jev_install) (include/js_event_model.h:10).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
