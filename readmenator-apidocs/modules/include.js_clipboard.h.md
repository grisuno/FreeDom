# `include/js_clipboard.h`

> Source: [include/js_clipboard.h:1](../../include/js_clipboard.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

js_clipboard (jcb_) -- a page puts text on the clipboard (spec/js_clipboard.md).

## Contents

- **Functions:** [`jcb_install`](#jcb_install)

## Functions

<a id="jcb_install"></a>

### `jcb_install`

`function` | [include/js_clipboard.h:10](../../include/js_clipboard.h#L10)

```c
int jcb_install(js_context *ctx);
```

navigator.clipboard.write/writeText, ClipboardItem and execCommand('copy'|'cut') for a page with the network granted: each records one TAB_WS_CLIPBOARD operation, which the parent judges again.

Reading stays refused. After the window shims, before the seal. 0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---
