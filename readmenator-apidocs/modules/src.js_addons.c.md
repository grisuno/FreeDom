# `src/js_addons.c`

> Source: [src/js_addons.c:1](../../src/js_addons.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`jam_install`](#jam_install)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_addons_c__jam_install(["jam_install"])
    n_include_addon_api_h__aap_origin_ok["addon_api.aap_origin_ok"]
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_addons_c__jam_install -.-> n_include_addon_api_h__aap_origin_ok
    n_src_js_addons_c__jam_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_addons_c__jam_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="jam_install"></a>

### `jam_install`

`function` | [src/js_addons.c:61](../../src/js_addons.c#L61)

```c
int jam_install(js_context *jc, const char *page_url)
```

Installs it in a top-level document of page_url when that is the add-ons site (addon_api); nothing for any other page.

After jt_enable_ws. Each call records one TAB_WS_ADDONS operation, which the parent judges again; answers arrive as TAB_WSE_ADDONS. 0, or -1 on error.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |
| `page_url` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jam_install`](#jam_install) (include/js_addons.h:14).

*Calls:* [`aap_origin_ok`](include.addon_api.h.md#aap_origin_ok), [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
