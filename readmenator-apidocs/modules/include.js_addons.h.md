# `include/js_addons.h`

> Source: [include/js_addons.h:1](../../include/js_addons.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

js_addons (jam_) -- navigator.mozAddonManager for addons.mozilla.org (spec/ext_prompt.md).

## Contents

- **Functions:** [`jam_install`](#jam_install)

## Functions

<a id="jam_install"></a>

### `jam_install`

`function` | [include/js_addons.h:14](../../include/js_addons.h#L14)

```c
int jam_install(js_context *ctx, const char *page_url);
```

Installs it in a top-level document of page_url when that is the add-ons site (addon_api); nothing for any other page.

After jt_enable_ws. Each call records one TAB_WS_ADDONS operation, which the parent judges again; answers arrive as TAB_WSE_ADDONS. 0, or -1 on error.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `page_url` | `char *` |  |  |

**Returns:** `int`

---
