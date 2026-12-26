# `src/js_fetch.c`

> Source: [src/js_fetch.c:1](../../src/js_fetch.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Functions:** [`jd_install_intact`](#jd_install_intact), [`send`](#send), [`task`](#task), [`jd_install_xhr`](#jd_install_xhr), [`jd_net_deliver`](#jd_net_deliver), [`jd_install_xhr_ex`](#jd_install_xhr_ex)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_fetch_c__jd_install_xhr(["jd_install_xhr"])
    n_src_js_fetch_c__jd_install_xhr_ex(["jd_install_xhr_ex"])
    n_src_js_fetch_c__jd_install_intact(["jd_install_intact"])
    n_src_css_expand_fx_c__function["css_expand_fx.function"]
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_fetch_c__jd_net_deliver(["jd_net_deliver"])
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_fetch_c__jd_install_xhr --> n_src_js_fetch_c__jd_install_xhr_ex
    n_src_js_fetch_c__jd_install_xhr_ex --> n_src_js_fetch_c__jd_install_intact
    n_src_js_fetch_c__jd_install_intact -.-> n_src_css_expand_fx_c__function
    n_src_js_fetch_c__jd_install_intact -.-> n_src_js_native_c__jn_host_eval
    n_src_js_fetch_c__jd_net_deliver -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_fetch_c__jd_install_xhr_ex -.-> n_src_js_native_c__jn_host_eval
    n_src_js_fetch_c__jd_install_xhr_ex -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="jd_install_intact"></a>

### `jd_install_intact`

`function` | [src/js_fetch.c:38](../../src/js_fetch.c#L38)

```c
int jd_install_intact(JSContext *ctx)
```

The host key __intact(integrity, bytes or text, url) -> may it be used (spec/sri.md); a refusal is a console error.

Idempotent. 0, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `JSContext *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jd_install_intact`](#jd_install_intact) (src/js_dom_internal.h:19).

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`jn_host_eval`](src.js_native.c.md#jn_host_eval)

*Called by:* [`jd_install_xhr_ex`](#jd_install_xhr_ex)

---

<a id="send"></a>

### `send`

`function` | [src/js_fetch.c:165](../../src/js_fetch.c#L165)

```c
* callbacks fire right after send();
```

**Returns:** `* callbacks fire right after`

---

<a id="task"></a>

### `task`

`function` | [src/js_fetch.c:422](../../src/js_fetch.c#L422)

```c
* current task (the page never waits on it);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `the page never waits on` |  |  |

**Returns:** `* current`

---

<a id="jd_install_xhr"></a>

### `jd_install_xhr`

`function` | [src/js_fetch.c:446](../../src/js_fetch.c#L446)

```c
jd_status jd_install_xhr(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `fn` | `jd_fetch_fn` |  |  |
| `fetch_ctx` | `void *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jd_install_xhr_ex`](#jd_install_xhr_ex)

---

<a id="jd_net_deliver"></a>

### `jd_net_deliver`

`function` | [src/js_fetch.c:450](../../src/js_fetch.c#L450)

```c
jd_status jd_net_deliver(js_context *ctx, int pos, int rc, int status, const char *body, size_t len, const char *ctype, const char *hdrs, int ms)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `pos` | `int` |  |  |
| `rc` | `int` |  |  |
| `status` | `int` |  |  |
| `body` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `ctype` | `char *` |  |  |
| `hdrs` | `char *` |  |  |
| `ms` | `int` |  |  |

**Returns:** `jd_status`

*Calls:* [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`child_net_drain`](src.tab_child.c.md#child_net_drain)

---

<a id="jd_install_xhr_ex"></a>

### `jd_install_xhr_ex`

`function` | [src/js_fetch.c:473](../../src/js_fetch.c#L473)

```c
jd_status jd_install_xhr_ex(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx, jd_fetch_async_fn afn, void *afetch_ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `fn` | `jd_fetch_fn` |  |  |
| `fetch_ctx` | `void *` |  |  |
| `afn` | `jd_fetch_async_fn` |  |  |
| `afetch_ctx` | `void *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jd_install_intact`](#jd_install_intact), [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`jd_install_xhr`](#jd_install_xhr), [`child_load`](src.tab_child.c.md#child_load)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/js_fetch.c:6](../../src/js_fetch.c#L6)

```c
#define _GNU_SOURCE
```

js_fetch.c -- XMLHttpRequest / fetch over the parent-gated host call (allow∩js only).

Split out of js_dom.c (anti-monolith clause, CLAUDE.md 3.4); contract in include/js_dom.h and spec/js_dom.md.

---
