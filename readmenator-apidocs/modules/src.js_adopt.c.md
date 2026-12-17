# `src/js_adopt.c`

> Source: [src/js_adopt.c:1](../../src/js_adopt.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`jad_install`](#jad_install), [`jad_take`](#jad_take)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_adopt_c__jad_install(["jad_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_adopt_c__jad_take(["jad_take"])
    n_src_js_sandbox_c__js_eval["js_sandbox.js_eval"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_js_adopt_c__jad_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_adopt_c__jad_install -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_adopt_c__jad_take -.-> n_src_js_sandbox_c__js_eval
    n_src_js_adopt_c__jad_take -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="jad_install"></a>

### `jad_install`

`function` | [src/js_adopt.c:92](../../src/js_adopt.c#L92)

```c
int jad_install(js_context *jc)
```

Installs CSSStyleSheet's constructor and the adoptedStyleSheets accessors.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jad_install`](#jad_install) (include/js_adopt.h:19).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---

<a id="jad_take"></a>

### `jad_take`

`function` | [src/js_adopt.c:102](../../src/js_adopt.c#L102)

```c
int jad_take(js_context *jc, char **out, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |
| `out` | `char **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

*Calls:* [`js_eval`](src.js_sandbox.c.md#js_eval), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`child_js_flush`](src.tab_child_css.c.md#child_js_flush)

---
