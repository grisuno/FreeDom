# `src/js_repl.c`

> Source: [src/js_repl.c:1](../../src/js_repl.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`engine`](#engine), [`jd_install_repl_api`](#jd_install_repl_api), [`jd_set_repl_css`](#jd_set_repl_css)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_repl_c__jd_install_repl_api(["jd_install_repl_api"])
    n_include_js_dom_h__run["js_dom.run"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_repl_c__jd_set_repl_css(["jd_set_repl_css"])
    n_src_js_repl_c__jd_install_repl_api -.-> n_include_js_dom_h__run
    n_src_js_repl_c__jd_install_repl_api -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_repl_c__jd_set_repl_css -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="engine"></a>

### `engine`

`function` | [src/js_repl.c:88](../../src/js_repl.c#L88)

```c
* engine (el.matches) says which rules apply. A comment is blanked, not removed, so an offset int...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `matches` | `el.` |  |  |

**Returns:** `*`

---

<a id="jd_install_repl_api"></a>

### `jd_install_repl_api`

`function` | [src/js_repl.c:259](../../src/js_repl.c#L259)

```c
jd_status jd_install_repl_api(js_context *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `jd_status`

*Calls:* [`run`](include.js_dom.h.md#run), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---

<a id="jd_set_repl_css"></a>

### `jd_set_repl_css`

`function` | [src/js_repl.c:271](../../src/js_repl.c#L271)

```c
jd_status jd_set_repl_css(js_context *ctx, const char *css, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `jd_status`

*Calls:* [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
