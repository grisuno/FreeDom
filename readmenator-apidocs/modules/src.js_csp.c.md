# `src/js_csp.c`

> Source: [src/js_csp.c:1](../../src/js_csp.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`jcsp_install`](#jcsp_install)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_csp_c__jcsp_install(["jcsp_install"])
    n_include_csp_match_h__cspm_eval_ok["csp_match.cspm_eval_ok"]
    n_include_csp_match_h__cspm_wasm_ok["csp_match.cspm_wasm_ok"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_csp_c__jcsp_install -.-> n_include_csp_match_h__cspm_eval_ok
    n_src_js_csp_c__jcsp_install -.-> n_include_csp_match_h__cspm_wasm_ok
    n_src_js_csp_c__jcsp_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="jcsp_install"></a>

### `jcsp_install`

`function` | [src/js_csp.c:33](../../src/js_csp.c#L33)

```c
int jcsp_install(js_context *jc, const char *list, const char *self)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |
| `list` | `char *` |  |  |
| `self` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`cspm_eval_ok`](include.csp_match.h.md#cspm_eval_ok), [`cspm_wasm_ok`](include.csp_match.h.md#cspm_wasm_ok), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`child_csp_install`](src.tab_child_csp.c.md#child_csp_install)

---
