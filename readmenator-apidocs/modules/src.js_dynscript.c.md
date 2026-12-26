# `src/js_dynscript.c`

> Source: [src/js_dynscript.c:1](../../src/js_dynscript.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`order`](#order), [`__async`](#__async), [`jds_parser_done`](#jds_parser_done), [`jds_install`](#jds_install)
- **Macros:** [`JDS_MAX_JOBS`](#jds_max_jobs)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_dynscript_c__jds_install(["jds_install"])
    n_src_css_expand_fx_c__function["css_expand_fx.function"]
    n_src_js_dom_internal_h__jd_install_intact["js_dom_internal.jd_install_intact"]
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_dynscript_c__jds_install -.-> n_src_css_expand_fx_c__function
    n_src_js_dynscript_c__jds_install -.-> n_src_js_dom_internal_h__jd_install_intact
    n_src_js_dynscript_c__jds_install -.-> n_src_js_native_c__jn_host_eval
```

## Functions

<a id="order"></a>

### `order`

`function` | [src/js_dynscript.c:21](../../src/js_dynscript.c#L21)

```c
* run in insertion order (HTML's "list of scripts that will execute in order as soon as * possible"). Modules go through import(). A throw is reported like any uncaught * error and never propagates into the inserting script. Bounds: 4096 started scripts. */ static const char JDS_SHIM[] = "(function()
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `possible` | `HTML's "list of scripts that will execute in order as soon as * "` |  |  |

**Returns:** `* run in insertion`

---

<a id="__async"></a>

### `__async`

`function` | [src/js_dynscript.c:86](../../src/js_dynscript.c#L86)

```c
* The written value lives in __async (js_reflect);
```

**Returns:** `* The written value lives in`

---

<a id="jds_parser_done"></a>

### `jds_parser_done`

`function` | [src/js_dynscript.c:173](../../src/js_dynscript.c#L173)

```c
void jds_parser_done(JSContext *ctx, const char *src, int ok)
```

The parser's own <script src> (not async) ran, or could not be fetched: its element gets load or error.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `JSContext *` |  |  |
| `src` | `char *` |  |  |
| `ok` | `int` |  |  |

> **Inherited:** Documentation from [`jds_parser_done`](#jds_parser_done) (include/js_dynscript.h:20).

---

<a id="jds_install"></a>

### `jds_install`

`function` | [src/js_dynscript.c:186](../../src/js_dynscript.c#L186)

```c
int jds_install(JSContext *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `JSContext *` |  |  |

**Returns:** `int`

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`jd_install_intact`](src.js_dom_internal.h.md#jd_install_intact), [`jn_host_eval`](src.js_native.c.md#jn_host_eval)

---

## Macros

<a id="jds_max_jobs"></a>

### `JDS_MAX_JOBS`

`macro` | [src/js_dynscript.c:12](../../src/js_dynscript.c#L12)

```c
#define JDS_MAX_JOBS
```

Promise jobs one checkpoint may run; the rest wait for the host's own pump (js_pump_jobs).

---
