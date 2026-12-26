# `src/js_trusted.c`

> Source: [src/js_trusted.c:1](../../src/js_trusted.c#L1) | language `c` | coverage 31.6% | [API index](../index.md)

## Contents

- **Structs:** [`jt_seed_ctx`](#jt_seed_ctx)
- **Functions:** [`jt_enable_open`](#jt_enable_open), [`jt_enable_observers`](#jt_enable_observers), [`jt_viewport_hint`](#jt_viewport_hint), [`jt_geometry_changed`](#jt_geometry_changed), [`jt_enable_windows`](#jt_enable_windows), [`jt_take_opens`](#jt_take_opens), [`jt_enable_ws`](#jt_enable_ws), [`jt_ws_ops_free`](#jt_ws_ops_free), [`jt_scan_frames`](#jt_scan_frames), [`jt_take_ws`](#jt_take_ws), [`jt_ws_event`](#jt_ws_event), [`jt_enable_frames`](#jt_enable_frames), [`jt_enable_storage`](#jt_enable_storage), [`jt_seed_storage`](#jt_seed_storage), [`jt_take_storage`](#jt_take_storage), [`jt_enable_worker`](#jt_enable_worker)
- **Macros:** [`JT_IO_MAX_STR`](#jt_io_max_str)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_trusted_c__jt_take_ws(["jt_take_ws"])
    n_src_js_trusted_c__jt_scan_frames(["jt_scan_frames"])
    n_src_js_trusted_c__jt_enable_open(["jt_enable_open"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_trusted_c__jt_enable_observers(["jt_enable_observers"])
    n_src_js_trusted_c__jt_viewport_hint(["jt_viewport_hint"])
    n_src_js_trusted_c__jt_geometry_changed(["jt_geometry_changed"])
    n_src_js_trusted_c__jt_enable_windows(["jt_enable_windows"])
    n_src_css_expand_fx_c__function["css_expand_fx.function"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_js_trusted_c__jt_take_opens(["jt_take_opens"])
    n_src_js_trusted_c__jt_enable_ws(["jt_enable_ws"])
    n_src_js_trusted_c__jt_ws_event(["jt_ws_event"])
    n_src_js_trusted_c__jt_enable_frames(["jt_enable_frames"])
    n_src_js_trusted_c__jt_take_ws --> n_src_js_trusted_c__jt_scan_frames
    n_src_js_trusted_c__jt_enable_open -.-> n_src_js_native_c__jn_host_eval
    n_src_js_trusted_c__jt_enable_open -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_trusted_c__jt_enable_observers -.-> n_src_js_native_c__jn_host_eval
    n_src_js_trusted_c__jt_enable_observers -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_trusted_c__jt_viewport_hint -.-> n_src_js_native_c__jn_host_eval
    n_src_js_trusted_c__jt_viewport_hint -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_trusted_c__jt_geometry_changed -.-> n_src_js_native_c__jn_host_eval
    n_src_js_trusted_c__jt_geometry_changed -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_trusted_c__jt_enable_windows -.-> n_src_css_expand_fx_c__function
    n_src_js_trusted_c__jt_enable_windows -.-> n_src_js_native_c__jn_host_eval
    n_src_js_trusted_c__jt_enable_windows -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_trusted_c__jt_enable_windows -.-> n_src_wamr_glue_c__memcpy
    n_src_js_trusted_c__jt_take_opens -.-> n_src_js_native_c__jn_host_eval
    n_src_js_trusted_c__jt_take_opens -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_trusted_c__jt_take_opens -.-> n_src_wamr_glue_c__memcpy
    n_src_js_trusted_c__jt_enable_ws -.-> n_src_js_native_c__jn_host_eval
    n_src_js_trusted_c__jt_enable_ws -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_trusted_c__jt_scan_frames -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_trusted_c__jt_take_ws -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_trusted_c__jt_take_ws -.-> n_src_wamr_glue_c__memcpy
    n_src_js_trusted_c__jt_ws_event -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_trusted_c__jt_enable_frames -.-> n_src_css_expand_fx_c__function
    n_src_js_trusted_c__jt_enable_frames -.-> n_src_js_native_c__jn_host_eval
```

## Structs

<a id="jt_seed_ctx"></a>

### `jt_seed_ctx`

`struct` | [src/js_trusted.c:700](../../src/js_trusted.c#L700)

```c
typedef struct jt_seed_ctx { JSContext *js; JSValue fn; JSValue global; } jt_seed_ctx;
```

---

## Functions

<a id="jt_enable_open"></a>

### `jt_enable_open`

`function` | [src/js_trusted.c:48](../../src/js_trusted.c#L48)

```c
jd_status jt_enable_open(js_context *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="jt_enable_observers"></a>

### `jt_enable_observers`

`function` | [src/js_trusted.c:157](../../src/js_trusted.c#L157)

```c
jd_status jt_enable_observers(js_context *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="jt_viewport_hint"></a>

### `jt_viewport_hint`

`function` | [src/js_trusted.c:170](../../src/js_trusted.c#L170)

```c
jd_status jt_viewport_hint(js_context *ctx, int width, int height)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `width` | `int` |  |  |
| `height` | `int` |  |  |

**Returns:** `jd_status`

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="jt_geometry_changed"></a>

### `jt_geometry_changed`

`function` | [src/js_trusted.c:184](../../src/js_trusted.c#L184)

```c
jd_status jt_geometry_changed(js_context *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---

<a id="jt_enable_windows"></a>

### `jt_enable_windows`

`function` | [src/js_trusted.c:252](../../src/js_trusted.c#L252)

```c
jd_status jt_enable_windows(js_context *ctx, int has_opener)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `has_opener` | `int` |  |  |

**Returns:** `jd_status`

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="jt_take_opens"></a>

### `jt_take_opens`

`function` | [src/js_trusted.c:276](../../src/js_trusted.c#L276)

```c
char *jt_take_opens(js_context *ctx)
```

Drains the recorded window.open targets as "token\turl\n" lines (token 0 = noopener, url "" = about:blank), or NULL when none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`jt_take_opens`](#jt_take_opens) (include/js_trusted.h:52).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="jt_enable_ws"></a>

### `jt_enable_ws`

`function` | [src/js_trusted.c:354](../../src/js_trusted.c#L354)

```c
jd_status jt_enable_ws(js_context *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="jt_ws_ops_free"></a>

### `jt_ws_ops_free`

`function` | [src/js_trusted.c:365](../../src/js_trusted.c#L365)

```c
void jt_ws_ops_free(jt_ws_op *ops, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ops` | `jt_ws_op *` |  |  |
| `n` | `size_t` |  |  |

---

<a id="jt_scan_frames"></a>

### `jt_scan_frames`

`function` | [src/js_trusted.c:401](../../src/js_trusted.c#L401)

```c
void jt_scan_frames(js_context *ctx)
```

Marks the <iframe> elements added since the last scan and queues their opens and closes.

Before a view is derived, so the view that travels with an open already has the frame's box (spec/frame_broker.md 12).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

> **Inherited:** Documentation from [`jt_scan_frames`](#jt_scan_frames) (include/js_trusted.h:44).

*Calls:* [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`jt_take_ws`](#jt_take_ws)

---

<a id="jt_take_ws"></a>

### `jt_take_ws`

`function` | [src/js_trusted.c:414](../../src/js_trusted.c#L414)

```c
size_t jt_take_ws(js_context *ctx, jt_ws_op *ops, size_t cap)
```

Drains up to cap recorded operations into ops (each data owned; release with jt_ws_ops_free).

Returns the count. Operations past JT_WS_MAX_OPS/JT_WS_MAX_BYTES are dropped and their socket is errored+closed on the page side.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `ops` | `jt_ws_op *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`jt_take_ws`](#jt_take_ws) (include/js_trusted.h:125).

*Calls:* [`js_context_raw`](src.js_sandbox.c.md#js_context_raw), [`jt_scan_frames`](#jt_scan_frames), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="jt_ws_event"></a>

### `jt_ws_event`

`function` | [src/js_trusted.c:469](../../src/js_trusted.c#L469)

```c
int jt_ws_event(js_context *ctx, int id, int kind, int code, const char *data, size_t len)
```

Delivers a socket event from the parent: data enters JS as a VALUE (a string for text, an ArrayBuffer for binary, the reason for close), never as source.

Returns 1 when a live socket with that id received it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `id` | `int` |  |  |
| `kind` | `int` |  |  |
| `code` | `int` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jt_ws_event`](#jt_ws_event) (include/js_trusted.h:131).

*Calls:* [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---

<a id="jt_enable_frames"></a>

### `jt_enable_frames`

`function` | [src/js_trusted.c:671](../../src/js_trusted.c#L671)

```c
jd_status jt_enable_frames(js_context *ctx, int frame_id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `frame_id` | `int` |  |  |

**Returns:** `jd_status`

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw), [`js_install_realms`](src.js_sandbox.c.md#js_install_realms), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="jt_enable_storage"></a>

### `jt_enable_storage`

`function` | [src/js_trusted.c:712](../../src/js_trusted.c#L712)

```c
jd_status jt_enable_storage(js_context *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="jt_seed_storage"></a>

### `jt_seed_storage`

`function` | [src/js_trusted.c:723](../../src/js_trusted.c#L723)

```c
jd_status jt_seed_storage(js_context *ctx, wst_area area, const char *blob, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `area` | `wst_area` |  |  |
| `blob` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `jd_status`

*Calls:* [`js_context_raw`](src.js_sandbox.c.md#js_context_raw), [`wst_foreach`](src.web_storage.c.md#wst_foreach)

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="jt_take_storage"></a>

### `jt_take_storage`

`function` | [src/js_trusted.c:738](../../src/js_trusted.c#L738)

```c
int jt_take_storage(js_context *ctx, wst_area area, char **out, size_t *len)
```

When the store changed since the last call, returns 1 with an owned snapshot of the whole store in *out (length *len) and clears the dirty bit; 0 otherwise.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `area` | `wst_area` |  |  |
| `out` | `char **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jt_take_storage`](#jt_take_storage) (include/js_trusted.h:145).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw), [`wst_pack`](src.web_storage.c.md#wst_pack)

---

<a id="jt_enable_worker"></a>

### `jt_enable_worker`

`function` | [src/js_trusted.c:785](../../src/js_trusted.c#L785)

```c
jd_status jt_enable_worker(js_context *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jwb_install_workers`](include.js_web.h.md#jwb_install_workers), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw), [`js_install_realms`](src.js_sandbox.c.md#js_install_realms)

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

## Macros

<a id="jt_io_max_str"></a>

### `JT_IO_MAX_STR`

`macro` | [src/js_trusted.c:61](../../src/js_trusted.c#L61)

```c
#define JT_IO_MAX_STR
```

Real IntersectionObserver (spec/js_observers.md).

Entry state: -1 never reported, 0 outside, k>0 inside with k-1 = highest satisfied threshold index. Bounded.

---
