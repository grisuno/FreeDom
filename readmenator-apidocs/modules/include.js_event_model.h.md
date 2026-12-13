# `include/js_event_model.h`

> Source: [include/js_event_model.h:1](../../include/js_event_model.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

js_event_model -- the DOM event interfaces (spec/js_event_model.md).

## Contents

- **Functions:** [`jev_install`](#jev_install)

## Functions

<a id="jev_install"></a>

### `jev_install`

`function` | [include/js_event_model.h:10](../../include/js_event_model.h#L10)

```c
int jev_install(js_context *ctx);
```

Defines Event and its subclasses, document-independent, and the host's side of them: __mkEvent, __hostEvent, __evState, __evSet, __mkLegacyEvent.

Runs before every other DOM shim. 0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---
