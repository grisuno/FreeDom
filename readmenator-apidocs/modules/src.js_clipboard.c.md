# `src/js_clipboard.c`

> Source: [src/js_clipboard.c:1](../../src/js_clipboard.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`jcb_install`](#jcb_install)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_clipboard_c__jcb_install(["jcb_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_clipboard_c__jcb_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_clipboard_c__jcb_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="jcb_install"></a>

### `jcb_install`

`function` | [src/js_clipboard.c:50](../../src/js_clipboard.c#L50)

```c
int jcb_install(js_context *jc)
```

navigator.clipboard.write/writeText, ClipboardItem and execCommand('copy'|'cut') for a page with the network granted: each records one TAB_WS_CLIPBOARD operation, which the parent judges again.

Reading stays refused. After the window shims, before the seal. 0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jcb_install`](#jcb_install) (include/js_clipboard.h:10).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
