# `src/tab.c`

> Source: [src/tab.c:1](../../src/tab.c#L1) | language `c` | coverage 48.4% | [API index](../index.md)

## Contents

- **Functions:** [`tab_parse_worker_args`](#tab_parse_worker_args), [`tab_worker_dispatch`](#tab_worker_dispatch), [`ignore_sigpipe`](#ignore_sigpipe), [`tab_refresh_alive`](#tab_refresh_alive), [`read_console`](#read_console), [`write_op`](#write_op), [`send_request`](#send_request), [`io_failure`](#io_failure), [`tab_prewarm`](#tab_prewarm), [`tab_prewarmed`](#tab_prewarmed), [`tab_prewarmed_pid`](#tab_prewarmed_pid), [`tab_shutdown_spare`](#tab_shutdown_spare), [`tab_open`](#tab_open), [`tab_set_live_frames`](#tab_set_live_frames), [`tab_set_webgl`](#tab_set_webgl), [`tab_set_text`](#tab_set_text), [`tab_set_layout`](#tab_set_layout), [`tab_set_media_decoder`](#tab_set_media_decoder), [`tab_set_mse`](#tab_set_mse), [`tab_set_fetcher`](#tab_set_fetcher), [`tab_retire_batch`](#tab_retire_batch), [`tab_set_async_fetcher`](#tab_set_async_fetcher), [`tab_set_css_sink`](#tab_set_css_sink), [`tab_set_op_net_budget_ms`](#tab_set_op_net_budget_ms), [`tab_set_net_allowed`](#tab_set_net_allowed), [`tab_set_inline_handlers`](#tab_set_inline_handlers), [`tab_set_referrer_policy`](#tab_set_referrer_policy), [`tab_set_standing`](#tab_set_standing), [`tab_is_apart`](#tab_is_apart), [`tab_is_opaque`](#tab_is_opaque), [`tab_referrer_policy`](#tab_referrer_policy), [`tab_set_csp`](#tab_set_csp), [`tab_csp`](#tab_csp), [`tab_set_lazy_ticks`](#tab_set_lazy_ticks), [`tab_page_keep_view`](#tab_page_keep_view), [`tab_set_css_allowed`](#tab_set_css_allowed), [`tab_last_subreq_stats`](#tab_last_subreq_stats), [`tab_last_phases`](#tab_last_phases), [`tab_set_identity`](#tab_set_identity), [`tab_set_has_opener`](#tab_set_has_opener), [`tab_set_frame_id`](#tab_set_frame_id), [`tab_set_frame_names`](#tab_set_frame_names), [`tab_set_viewport_w`](#tab_set_viewport_w), [`tab_set_viewport`](#tab_set_viewport), [`tab_set_extensions`](#tab_set_extensions), [`tab_set_cookie_jar`](#tab_set_cookie_jar), [`tab_subreq_permitted`](#tab_subreq_permitted), [`tab_report_response_headers`](#tab_report_response_headers), [`tab_watch_response_headers`](#tab_watch_response_headers), [`tab_take_response_headers`](#tab_take_response_headers), [`tab_report_final_url`](#tab_report_final_url), [`tab_take_final_url`](#tab_take_final_url), [`tab_inflight_request_headers`](#tab_inflight_request_headers), [`tab_write_reply`](#tab_write_reply), [`tab_write_full`](#tab_write_full), [`fn`](#fn), [`tab_fetch_one`](#tab_fetch_one), [`tab_read_subreq_fields`](#tab_read_subreq_fields), [`tab_op_budget_us`](#tab_op_budget_us), [`tab_serve_subreq`](#tab_serve_subreq), [`tab_net_fn_free`](#tab_net_fn_free), [`tab_batch_fill`](#tab_batch_fill)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_c__tab_worker_dispatch(["tab_worker_dispatch"])
    n_src_tab_c__tab_parse_worker_args(["tab_parse_worker_args"])
    n_src_tab_c__write_op(["write_op"])
    n_src_tab_c__tab_write_full(["tab_write_full"])
    n_src_tab_c__send_request(["send_request"])
    n_src_tab_c__tab_refresh_alive(["tab_refresh_alive"])
    n_src_tab_c__io_failure(["io_failure"])
    n_src_tab_c__tab_set_async_fetcher(["tab_set_async_fetcher"])
    n_src_tab_c__tab_retire_batch(["tab_retire_batch"])
    n_src_tab_c__tab_set_viewport(["tab_set_viewport"])
    n_src_tab_c__tab_set_viewport_w(["tab_set_viewport_w"])
    n_src_tab_c__tab_write_reply(["tab_write_reply"])
    n_src_tab_c__tab_serve_subreq(["tab_serve_subreq"])
    n_src_tab_c__tab_csp(["tab_csp"])
    n_src_tab_c__tab_fetch_one(["tab_fetch_one"])
    n_src_tab_c__tab_op_budget_us(["tab_op_budget_us"])
    n_src_tab_c__tab_read_subreq_fields(["tab_read_subreq_fields"])
    n_src_tab_c__tab_subreq_permitted(["tab_subreq_permitted"])
    n_src_tab_internal_h__tab_worker_run["tab_internal.tab_worker_run"]
    n_src_tab_c__read_console(["read_console"])
    n_src_tab_internal_h__tab_read_full["tab_internal.tab_read_full"]
    n_src_tab_c__tab_set_webgl(["tab_set_webgl"])
    n_include_gpu_proc_h__gpu_client_free["gpu_proc.gpu_client_free"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_tab_c__tab_set_mse(["tab_set_mse"])
    n_include_tab_h__free_ctx["tab.free_ctx"]
    n_src_tab_c__tab_set_identity(["tab_set_identity"])
    n_include_page_view_h__PV_VIEWPORT["page_view.PV_VIEWPORT"]
    n_src_tab_c__tab_set_extensions(["tab_set_extensions"])
    n_src_tab_c__tab_report_response_headers(["tab_report_response_headers"])
    n_src_tab_c__tab_worker_dispatch --> n_src_tab_c__tab_parse_worker_args
    n_src_tab_c__write_op --> n_src_tab_c__tab_write_full
    n_src_tab_c__send_request --> n_src_tab_c__tab_refresh_alive
    n_src_tab_c__send_request --> n_src_tab_c__tab_write_full
    n_src_tab_c__io_failure --> n_src_tab_c__tab_refresh_alive
    n_src_tab_c__tab_set_async_fetcher --> n_src_tab_c__tab_retire_batch
    n_src_tab_c__tab_set_viewport --> n_src_tab_c__tab_set_viewport_w
    n_src_tab_c__tab_write_reply --> n_src_tab_c__tab_write_full
    n_src_tab_c__tab_serve_subreq --> n_src_tab_c__tab_csp
    n_src_tab_c__tab_serve_subreq --> n_src_tab_c__tab_fetch_one
    n_src_tab_c__tab_serve_subreq --> n_src_tab_c__tab_op_budget_us
    n_src_tab_c__tab_serve_subreq --> n_src_tab_c__tab_read_subreq_fields
    n_src_tab_c__tab_serve_subreq --> n_src_tab_c__tab_subreq_permitted
    n_src_tab_c__tab_serve_subreq --> n_src_tab_c__tab_write_reply
    n_src_tab_c__tab_worker_dispatch -.-> n_src_tab_internal_h__tab_worker_run
    n_src_tab_c__read_console -.-> n_src_tab_internal_h__tab_read_full
    n_src_tab_c__tab_set_webgl -.-> n_include_gpu_proc_h__gpu_client_free
    n_src_tab_c__tab_set_webgl -.-> n_src_wamr_glue_c__memcpy
    n_src_tab_c__tab_set_mse -.-> n_include_tab_h__free_ctx
    n_src_tab_c__tab_set_async_fetcher -.-> n_include_tab_h__free_ctx
    n_src_tab_c__tab_set_identity -.-> n_src_wamr_glue_c__memcpy
    n_src_tab_c__tab_set_viewport -.-> n_include_page_view_h__PV_VIEWPORT
    n_src_tab_c__tab_set_extensions -.-> n_src_wamr_glue_c__memcpy
    n_src_tab_c__tab_report_response_headers -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="tab_parse_worker_args"></a>

### `tab_parse_worker_args`

`function` | [src/tab.c:29](../../src/tab.c#L29)

```c
int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)
```

Pure validator of the worker handoff arguments (the security-relevant surface of the exec): returns nonzero and writes the two fds iff argv is exactly "<prog> --tab-worker <rfd> <wfd>" with both fds non-negative decimal integers within a sane bound.

No side effects; fail-closed (any malformation => 0).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char *const *` |  |  |
| `rfd` | `int *` |  |  |
| `wfd` | `int *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tab_parse_worker_args`](#tab_parse_worker_args) (include/tab.h:222).

*Called by:* [`tab_worker_dispatch`](#tab_worker_dispatch)

---

<a id="tab_worker_dispatch"></a>

### `tab_worker_dispatch`

`function` | [src/tab.c:39](../../src/tab.c#L39)

```c
void tab_worker_dispatch(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

*Calls:* [`tab_parse_worker_args`](#tab_parse_worker_args), [`tab_worker_run`](src.tab_internal.h.md#tab_worker_run)

---

<a id="ignore_sigpipe"></a>

### `ignore_sigpipe`

`function` | [src/tab.c:49](../../src/tab.c#L49)

```c
void ignore_sigpipe(void)
```

A write to a dead child must not kill the parent with SIGPIPE.

Idempotent; no module-level mutable state of our own (the disposition is process-wide).

---

<a id="tab_refresh_alive"></a>

### `tab_refresh_alive`

`function` | [src/tab.c:56](../../src/tab.c#L56)

```c
void tab_refresh_alive(tab *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

*Called by:* [`io_failure`](#io_failure), [`send_request`](#send_request)

---

<a id="read_console"></a>

### `read_console`

`function` | [src/tab.c:76](../../src/tab.c#L76)

```c
int read_console(int fd, fb_buffer *out)
```

Reads the console section written by write_console into out (a zero-initialised fb_buffer).

Bounds the entry count and each length against amplification from a hostile child, mirroring the buffer's own caps.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `out` | `fb_buffer *` |  |  |

**Returns:** `int`

*Calls:* [`tab_read_full`](src.tab_internal.h.md#tab_read_full)

---

<a id="write_op"></a>

### `write_op`

`function` | [src/tab.c:114](../../src/tab.c#L114)

```c
int write_op(tab *t, uint8_t op)
```

Writes the opcode of an operation answered with a view, after OP_LAZY while the last view-carrying reply reached its caller: the worker may then omit an unchanged view.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `op` | `uint8_t` |  |  |

**Returns:** `int`

*Calls:* [`tab_write_full`](#tab_write_full)

---

<a id="send_request"></a>

### `send_request`

`function` | [src/tab.c:121](../../src/tab.c#L121)

```c
tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)
```

Sends [op][len][payload]; classifies a transport failure as dead vs io.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `op` | `uint8_t` |  |  |
| `payload` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `tab_status`

*Calls:* [`tab_refresh_alive`](#tab_refresh_alive), [`tab_write_full`](#tab_write_full)

*Called by:* [`tab_eval`](src.tab_parent.c.md#tab_eval)

---

<a id="io_failure"></a>

### `io_failure`

`function` | [src/tab.c:131](../../src/tab.c#L131)

```c
tab_status io_failure(tab *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `tab_status`

*Calls:* [`tab_refresh_alive`](#tab_refresh_alive)

*Called by:* [`tab_anchor_query_ex`](src.tab_parent.c.md#tab_anchor_query_ex), [`tab_eval`](src.tab_parent.c.md#tab_eval), [`tab_load_full`](src.tab_parent.c.md#tab_load_full), [`tab_resize`](src.tab_parent.c.md#tab_resize), [`tab_set_breaks`](src.tab_parent.c.md#tab_set_breaks)

---

<a id="tab_prewarm"></a>

### `tab_prewarm`

`function` | [src/tab.c:264](../../src/tab.c#L264)

```c
void tab_prewarm(void)
```

Starts one idle, confined worker in advance so the next tab_open does not wait for fork + exec + sandbox setup (spec/tab.md "Worker de repuesto").

Idempotent; best-effort (a failed spawn just means tab_open spawns on demand). The spare has received no content.

> **Inherited:** Documentation from [`tab_prewarm`](#tab_prewarm) (include/tab.h:231).

---

<a id="tab_prewarmed"></a>

### `tab_prewarmed`

`function` | [src/tab.c:270](../../src/tab.c#L270)

```c
int tab_prewarmed(void)
```

1 while a spare worker is waiting for the next tab_open.

**Returns:** `int`

> **Inherited:** Documentation from [`tab_prewarmed`](#tab_prewarmed) (include/tab.h:234).

---

<a id="tab_prewarmed_pid"></a>

### `tab_prewarmed_pid`

`function` | [src/tab.c:277](../../src/tab.c#L277)

```c
int tab_prewarmed_pid(void)
```

Process id of that spare, 0 when there is none (diagnostics and tests).

**Returns:** `int`

> **Inherited:** Documentation from [`tab_prewarmed_pid`](#tab_prewarmed_pid) (include/tab.h:237).

---

<a id="tab_shutdown_spare"></a>

### `tab_shutdown_spare`

`function` | [src/tab.c:284](../../src/tab.c#L284)

```c
void tab_shutdown_spare(void)
```

Kills and reaps the spare, if any.

Safe to call when there is none.

> **Inherited:** Documentation from [`tab_shutdown_spare`](#tab_shutdown_spare) (include/tab.h:240).

---

<a id="tab_open"></a>

### `tab_open`

`function` | [src/tab.c:293](../../src/tab.c#L293)

```c
tab_status tab_open(tab **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `tab **` |  |  |

**Returns:** `tab_status`

---

<a id="tab_set_live_frames"></a>

### `tab_set_live_frames`

`function` | [src/tab.c:316](../../src/tab.c#L316)

```c
void tab_set_live_frames(tab *t, int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `on` | `int` |  |  |

---

<a id="tab_set_webgl"></a>

### `tab_set_webgl`

`function` | [src/tab.c:318](../../src/tab.c#L318)

```c
int tab_set_webgl(tab *t, int on, const char *exe)
```

WebGL for trusted loads (spec/webgl.md): on = 1 serves the worker's command streams through this tab's own isolated GPU process (spawned on first use, killed at every new load and at close). exe = binary run with --gpu-process (NULL = fork without exec: tests only).

Off by default: the worker's getContext('webgl') then answers null. Returns 0, -1 on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `on` | `int` |  |  |
| `exe` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tab_set_webgl`](#tab_set_webgl) (include/tab.h:292).

*Calls:* [`gpu_client_free`](include.gpu_proc.h.md#gpu_client_free), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="tab_set_text"></a>

### `tab_set_text`

`function` | [src/tab.c:337](../../src/tab.c#L337)

```c
void tab_set_text(tab *t, tab_text_fn fn)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fn` | `tab_text_fn` |  |  |

---

<a id="tab_set_layout"></a>

### `tab_set_layout`

`function` | [src/tab.c:341](../../src/tab.c#L341)

```c
void tab_set_layout(tab *t, tab_layout_fn fn, void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fn` | `tab_layout_fn` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="tab_set_media_decoder"></a>

### `tab_set_media_decoder`

`function` | [src/tab.c:347](../../src/tab.c#L347)

```c
void tab_set_media_decoder(tab *t, tab_media_fn fn, tab_pcm_fn pcm)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fn` | `tab_media_fn` |  |  |
| `pcm` | `tab_pcm_fn` |  |  |

---

<a id="tab_set_mse"></a>

### `tab_set_mse`

`function` | [src/tab.c:353](../../src/tab.c#L353)

```c
void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *))
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fn` | `tab_mse_fn` |  |  |
| `ctx` | `void *` |  |  |
| `void` | `void (*free_ctx)( *)` |  |  |

*Calls:* [`free_ctx`](include.tab.h.md#free_ctx)

---

<a id="tab_set_fetcher"></a>

### `tab_set_fetcher`

`function` | [src/tab.c:361](../../src/tab.c#L361)

```c
void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)
```

Installs the subresource fetcher used for XHR/fetch (NULL clears it: requests are then refused). fn/ctx must outlive any tab_load_full call that may trigger a subresource.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fn` | `tab_fetch_fn` |  |  |
| `ctx` | `void *` |  |  |

> **Inherited:** Documentation from [`tab_set_fetcher`](#tab_set_fetcher) (include/tab.h:321).

---

<a id="tab_retire_batch"></a>

### `tab_retire_batch`

`function` | [src/tab.c:367](../../src/tab.c#L367)

```c
void tab_retire_batch(tab *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

*Called by:* [`tab_set_async_fetcher`](#tab_set_async_fetcher)

---

<a id="tab_set_async_fetcher"></a>

### `tab_set_async_fetcher`

`function` | [src/tab.c:378](../../src/tab.c#L378)

```c
void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fn` | `tab_fetch_fn` |  |  |
| `ctx` | `void *` |  |  |
| `void` | `void (*free_ctx)( *)` |  |  |

*Calls:* [`free_ctx`](include.tab.h.md#free_ctx), [`tab_retire_batch`](#tab_retire_batch)

---

<a id="tab_set_css_sink"></a>

### `tab_set_css_sink`

`function` | [src/tab.c:386](../../src/tab.c#L386)

```c
void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fn` | `tab_css_sink_fn` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="tab_set_op_net_budget_ms"></a>

### `tab_set_op_net_budget_ms`

`function` | [src/tab.c:392](../../src/tab.c#L392)

```c
void tab_set_op_net_budget_ms(tab *t, int ms)
```

Per-operation network time budget in ms for requests the worker issues AFTER the load (default FC_TAB_OP_NET_BUDGET_MS; <= 0 restores it).

Tests lower it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `ms` | `int` |  |  |

> **Inherited:** Documentation from [`tab_set_op_net_budget_ms`](#tab_set_op_net_budget_ms) (include/tab.h:384).

---

<a id="tab_set_net_allowed"></a>

### `tab_set_net_allowed`

`function` | [src/tab.c:396](../../src/tab.c#L396)

```c
void tab_set_net_allowed(tab *t, int allowed)
```

Grants/revokes page-JS network access (XMLHttpRequest/fetch) for the NEXT load.

Set it true ONLY when the page's host is in BOTH allow.conf AND js.conf (the sovereignty boundary); false (default) keeps XHR/fetch undefined (Same-Origin-by-construction).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `allowed` | `int` |  |  |

> **Inherited:** Documentation from [`tab_set_net_allowed`](#tab_set_net_allowed) (include/tab.h:369).

---

<a id="tab_set_inline_handlers"></a>

### `tab_set_inline_handlers`

`function` | [src/tab.c:401](../../src/tab.c#L401)

```c
void tab_set_inline_handlers(tab *t, int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `on` | `int` |  |  |

---

<a id="tab_set_referrer_policy"></a>

### `tab_set_referrer_policy`

`function` | [src/tab.c:405](../../src/tab.c#L405)

```c
void tab_set_referrer_policy(tab *t, int header)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `header` | `int` |  |  |

---

<a id="tab_set_standing"></a>

### `tab_set_standing`

`function` | [src/tab.c:409](../../src/tab.c#L409)

```c
void tab_set_standing(tab *t, int opaque, int apart)
```

The frame this tab holds is sandboxed out of its origin, or a stranger stands between it and the address bar (spec/cookie.md 5): said before it loads.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `opaque` | `int` |  |  |
| `apart` | `int` |  |  |

> **Inherited:** Documentation from [`tab_set_standing`](#tab_set_standing) (include/tab.h:305).

---

<a id="tab_is_apart"></a>

### `tab_is_apart`

`function` | [src/tab.c:410](../../src/tab.c#L410)

```c
int tab_is_apart(const tab *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

---

<a id="tab_is_opaque"></a>

### `tab_is_opaque`

`function` | [src/tab.c:411](../../src/tab.c#L411)

```c
int tab_is_opaque(const tab *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

---

<a id="tab_referrer_policy"></a>

### `tab_referrer_policy`

`function` | [src/tab.c:413](../../src/tab.c#L413)

```c
int tab_referrer_policy(const tab *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

---

<a id="tab_set_csp"></a>

### `tab_set_csp`

`function` | [src/tab.c:417](../../src/tab.c#L417)

```c
int tab_set_csp(tab *t, const char *list)
```

The policies the document came with (cspm_from_headers), copied; NULL = none.

Enforced on a trusted load. Returns 0, or -1 (no memory, over CSPM_LIST_MAX): do not load the document.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `list` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tab_set_csp`](#tab_set_csp) (include/tab.h:311).

---

<a id="tab_csp"></a>

### `tab_csp`

`function` `const` | [src/tab.c:426](../../src/tab.c#L426)

```c
const char *tab_csp(const tab *t)
```

The policies that rule the document loaded: those, and its own <meta> ones.

Valid until the next load; NULL = none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`tab_csp`](#tab_csp) (include/tab.h:313).

*Called by:* [`tab_serve_subreq`](#tab_serve_subreq)

---

<a id="tab_set_lazy_ticks"></a>

### `tab_set_lazy_ticks`

`function` | [src/tab.c:428](../../src/tab.c#L428)

```c
void tab_set_lazy_ticks(tab *t, int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `on` | `int` |  |  |

---

<a id="tab_page_keep_view"></a>

### `tab_page_keep_view`

`function` | [src/tab.c:433](../../src/tab.c#L433)

```c
void tab_page_keep_view(tab_page *prev, tab_page *next)
```

For a caller that replaces its page with each tick's: when [`next`](src.css_nest.c.md#cn_item-next) is unchanged, moves the title, text and view of `prev` into it (prev keeps none).

No-op otherwise or on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prev` | `tab_page *` |  |  |
| `next` | `tab_page *` |  |  |

> **Inherited:** Documentation from [`tab_page_keep_view`](#tab_page_keep_view) (include/tab.h:380).

---

<a id="tab_set_css_allowed"></a>

### `tab_set_css_allowed`

`function` | [src/tab.c:444](../../src/tab.c#L444)

```c
void tab_set_css_allowed(tab *t, int allowed)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `allowed` | `int` |  |  |

---

<a id="tab_last_subreq_stats"></a>

### `tab_last_subreq_stats`

`function` | [src/tab.c:449](../../src/tab.c#L449)

```c
void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)
```

Subresources the parent served for the LAST load (the worker's TAG_SUBREQ: XHR, fetch, external scripts, ES modules): how many, and the total wall time the worker spent blocked on them, in microseconds.

A diagnostic (FREEDOM_PERF): it separates "the page's JS is slow" from "the page waited on the network".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `count` | `size_t *` |  |  |
| `total_us` | `uint64_t *` |  |  |

> **Inherited:** Documentation from [`tab_last_subreq_stats`](#tab_last_subreq_stats) (include/tab.h:474).

---

<a id="tab_last_phases"></a>

### `tab_last_phases`

`function` | [src/tab.c:454](../../src/tab.c#L454)

```c
void tab_last_phases(const tab *t, uint64_t us[TAB_PH_N])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `TAB_PH_N` | `uint64_t us[ ]` |  |  |

---

<a id="tab_set_identity"></a>

### `tab_set_identity`

`function` | [src/tab.c:458](../../src/tab.c#L458)

```c
void tab_set_identity(tab *t, const char *serialized)
```

The user's identity override (idn_serialize text, spec/identity.md) for the NEXT loads: the worker applies it to navigator and, for a trusted host with a fixed place, installs geolocation.

"" / NULL (or a string that does not fit) is the normalized default.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `serialized` | `char *` |  |  |

> **Inherited:** Documentation from [`tab_set_identity`](#tab_set_identity) (include/tab.h:460).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="tab_set_has_opener"></a>

### `tab_set_has_opener`

`function` | [src/tab.c:466](../../src/tab.c#L466)

```c
void tab_set_has_opener(tab *t, int on)
```

on != 0: the NEXT loads of this worker are a script-opened window with a live opener, so a trusted page gets window.opener (spec/popup_link.md).

Survives navigations until turned off.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `on` | `int` |  |  |

> **Inherited:** Documentation from [`tab_set_has_opener`](#tab_set_has_opener) (include/tab.h:455).

---

<a id="tab_set_frame_id"></a>

### `tab_set_frame_id`

`function` | [src/tab.c:470](../../src/tab.c#L470)

```c
void tab_set_frame_id(tab *t, int id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `id` | `int` |  |  |

---

<a id="tab_set_frame_names"></a>

### `tab_set_frame_names`

`function` | [src/tab.c:475](../../src/tab.c#L475)

```c
void tab_set_frame_names(tab *t, const char *names)
```

The named windows an iframe document can reach (spec/frame_broker.md section 11): "<serial> <name>" of the frame itself on the first line, then "p <serial> <name>" / "t <serial> <name>" for the frames of its parent / of the * top document.

Copied; sent with the next trusted load. NULL or over TAB_MAX_FRAME_NAMES => none. define TAB_MAX_FRAME_NAMES 8192

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `names` | `char *` |  |  |

> **Inherited:** Documentation from [`tab_set_frame_names`](#tab_set_frame_names) (include/tab.h:451).

---

<a id="tab_set_viewport_w"></a>

### `tab_set_viewport_w`

`function` | [src/tab.c:481](../../src/tab.c#L481)

```c
void tab_set_viewport_w(tab *t, int px)
```

Sets the render viewport width (px) used to evaluate @media width queries on the NEXT load, so a responsive page selects the same breakpoint the paint width would (the page is painted at this width). <= 0 restores the normalized default.

The width family (@media, vw) sees it; the height stays the normalized one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `px` | `int` |  |  |

> **Inherited:** Documentation from [`tab_set_viewport_w`](#tab_set_viewport_w) (include/tab.h:432).

*Called by:* [`tab_set_viewport`](#tab_set_viewport)

---

<a id="tab_set_viewport"></a>

### `tab_set_viewport`

`function` | [src/tab.c:486](../../src/tab.c#L486)

```c
void tab_set_viewport(tab *t, int w, int h)
```

As tab_set_viewport_w, with the window's real height too (vh, root percentages, height queries, innerHeight while loading).

The worker ignores it on a load without page network (untrusted).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |

> **Inherited:** Documentation from [`tab_set_viewport`](#tab_set_viewport) (include/tab.h:436).

*Calls:* [`PV_VIEWPORT`](include.page_view.h.md#pv_viewport), [`tab_set_viewport_w`](#tab_set_viewport_w)

---

<a id="tab_set_extensions"></a>

### `tab_set_extensions`

`function` | [src/tab.c:490](../../src/tab.c#L490)

```c
void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `bundle` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="tab_set_cookie_jar"></a>

### `tab_set_cookie_jar`

`function` | [src/tab.c:501](../../src/tab.c#L501)

```c
void tab_set_cookie_jar(tab *t, tab_cookie_fn fn, const char *top)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fn` | `tab_cookie_fn` |  |  |
| `top` | `char *` |  |  |

---

<a id="tab_subreq_permitted"></a>

### `tab_subreq_permitted`

`function` | [src/tab.c:508](../../src/tab.c#L508)

```c
int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)
```

Pure parent-side subresource gate (Zero Trust: decided from the PARENT's grants for this load, never the worker's claims): net_allowed permits any well-formed method; css_allowed alone permits exactly "GET"; a NULL/empty method or no grant is refused.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `net_allowed` | `int` |  |  |
| `css_allowed` | `int` |  |  |
| `method` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tab_subreq_permitted`](#tab_subreq_permitted) (include/tab.h:484).

*Called by:* [`tab_serve_subreq`](#tab_serve_subreq)

---

<a id="tab_report_response_headers"></a>

### `tab_report_response_headers`

`function` | [src/tab.c:522](../../src/tab.c#L522)

```c
void tab_report_response_headers(const char *lines)
```

Inside a tab_fetch_fn call: reports the response header lines ("name: value\n", no Set-Cookie) the page's XHR/fetch may read.

Copied (bounded); the fetcher keeps ownership of [`lines`](include.req_meta.h.md#lines). Outside a fetcher call it is a no-op.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` | `char *` |  |  |

> **Inherited:** Documentation from [`tab_report_response_headers`](#tab_report_response_headers) (include/tab.h:337).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="tab_watch_response_headers"></a>

### `tab_watch_response_headers`

`function` | [src/tab.c:534](../../src/tab.c#L534)

```c
void tab_watch_response_headers(void)
```

For a caller that runs a tab_fetch_fn itself: watch before the call, take after it (owned; NULL when the fetcher reported none).

Same thread.

> **Inherited:** Documentation from [`tab_watch_response_headers`](#tab_watch_response_headers) (include/tab.h:340).

---

<a id="tab_take_response_headers"></a>

### `tab_take_response_headers`

`function` | [src/tab.c:540](../../src/tab.c#L540)

```c
char *tab_take_response_headers(void)
```

**Returns:** `char *`

---

<a id="tab_report_final_url"></a>

### `tab_report_final_url`

`function` | [src/tab.c:549](../../src/tab.c#L549)

```c
void tab_report_final_url(const char *url)
```

Where the body a tab_fetch_fn just delivered finally came from (redirects followed).

The fetcher reports it on its thread; an iframe load takes it right after the call (owned, NULL = not reported) so the frame's origin is the document's, not the requested one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |

> **Inherited:** Documentation from [`tab_report_final_url`](#tab_report_final_url) (include/tab.h:331).

---

<a id="tab_take_final_url"></a>

### `tab_take_final_url`

`function` | [src/tab.c:554](../../src/tab.c#L554)

```c
char *tab_take_final_url(void)
```

**Returns:** `char *`

---

<a id="tab_inflight_request_headers"></a>

### `tab_inflight_request_headers`

`function` `const` | [src/tab.c:560](../../src/tab.c#L560)

```c
const char *tab_inflight_request_headers(void)
```

Inside a tab_fetch_fn call: the request headers the page attached to this XHR/fetch, already filtered by rp_sanitize_request_headers ("Name: value\n" lines), or NULL when it set none.

Valid only for the duration of that call, on the calling thread; NULL anywhere else.

**Returns:** `char *`

> **Inherited:** Documentation from [`tab_inflight_request_headers`](#tab_inflight_request_headers) (include/tab.h:326).

---

<a id="tab_write_reply"></a>

### `tab_write_reply`

`function` | [src/tab.c:566](../../src/tab.c#L566)

```c
int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char *rhdrs, int ms)
```

Writes one reply [status:int32][body_len][body][ctype_len][ctype][hdr_len][hdrs][ms:int32] on req_fd (the worker reads it from child_read_reply).

A failed request is the all-zero reply.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `ok` | `int` |  |  |
| `status` | `int` |  |  |
| `rbody` | `char *` |  |  |
| `rlen` | `size_t` |  |  |
| `rctype` | `char *` |  |  |
| `rhdrs` | `char *` |  |  |
| `ms` | `int` |  |  |

**Returns:** `int`

*Calls:* [`tab_write_full`](#tab_write_full)

*Called by:* [`tab_serve_subreq`](#tab_serve_subreq)

---

<a id="tab_write_full"></a>

### `tab_write_full`

`function` | [src/tab.c:574](../../src/tab.c#L574)

```c
&& tab_write_full(t->req_fd, &rlen, sizeof rlen) == 0 && (rlen == 0 || tab_write_full(t->req_fd, rbody, rlen) == 0) && tab_write_full(t->req_fd, &clen, sizeof clen) == 0 && (clen == 0 || tab_write_ful
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `req_fd` | `t->` |  |  |
| `rlen` |  |  |  |
| `rlen` | `sizeof` |  |  |

**Returns:** `&&`

*Called by:* [`send_request`](#send_request), [`tab_write_reply`](#tab_write_reply), [`write_op`](#write_op)

---

<a id="fn"></a>

### `fn`

`function` | [src/tab.c:603](../../src/tab.c#L603)

```c
&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);
```

**Returns:** `&&`

---

<a id="tab_fetch_one"></a>

### `tab_fetch_one`

`function` | [src/tab.c:612](../../src/tab.c#L612)

```c
int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const char *rawh, int *status, char **rbody, size_t *rlen, char **rctype, char **out_hdrs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `ask` | `rqm_ask` |  |  |
| `method` | `char *` |  |  |
| `url` | `char *` |  |  |
| `body` | `char *` |  |  |
| `blen` | `size_t` |  |  |
| `rawh` | `char *` |  |  |
| `status` | `int *` |  |  |
| `rbody` | `char **` |  |  |
| `rlen` | `size_t *` |  |  |
| `rctype` | `char **` |  |  |
| `out_hdrs` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`tab_fetch_with`](src.tab_internal.h.md#tab_fetch_with)

*Called by:* [`tab_serve_subreq`](#tab_serve_subreq)

---

<a id="tab_read_subreq_fields"></a>

### `tab_read_subreq_fields`

`function` | [src/tab.c:620](../../src/tab.c#L620)

```c
int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen)
```

Reads the fields of one subrequest frame.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `method` | `char **` |  |  |
| `url` | `char **` |  |  |
| `body` | `char **` |  |  |
| `blen` | `size_t *` |  |  |
| `rawh` | `char **` |  |  |
| `hlen` | `size_t *` |  |  |

**Returns:** `int`

*Calls:* [`read_field`](src.tab_internal.h.md#read_field), [`read_field_max`](src.tab_internal.h.md#read_field_max)

*Called by:* [`tab_serve_subreq`](#tab_serve_subreq)

---

<a id="tab_op_budget_us"></a>

### `tab_op_budget_us`

`function` | [src/tab.c:631](../../src/tab.c#L631)

```c
int64_t tab_op_budget_us(const tab *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int64_t`

*Called by:* [`tab_serve_subreq`](#tab_serve_subreq)

---

<a id="tab_serve_subreq"></a>

### `tab_serve_subreq`

`function` | [src/tab.c:651](../../src/tab.c#L651)

```c
int tab_serve_subreq(tab *t, int net_granted, int css_granted)
```

Handles one TAG_SUBREQ frame on the response pipe: reads the worker's subresource request, gates it on the grants the PARENT decided for this load (Zero Trust: a compromised worker forging frames gets a refusal, never a fetch -- net grants any method, css-only grants exactly GET), then runs the policy-checked fetcher (or refuses), and writes the reply.

A refused frame is still consumed and answered (status 0), so the protocol never desyncs. Returns 0 on success, -1 on a pipe/protocol error (caller aborts the load). Bytes are capped (anti-amplification).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `net_granted` | `int` |  |  |
| `css_granted` | `int` |  |  |

**Returns:** `int`

*Calls:* [`fg_read`](include.file_grant.h.md#fg_read), [`strncmp`](src.css_color.c.md#strncmp), [`tab_csp`](#tab_csp), [`tab_fetch_one`](#tab_fetch_one), [`tab_op_budget_us`](#tab_op_budget_us), [`tab_read_subreq_fields`](#tab_read_subreq_fields), [`tab_subreq_permitted`](#tab_subreq_permitted), [`tab_write_reply`](#tab_write_reply)

---

<a id="tab_net_fn_free"></a>

### `tab_net_fn_free`

`function` | [src/tab.c:682](../../src/tab.c#L682)

```c
void tab_net_fn_free(void *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `void *` |  |  |

---

<a id="tab_batch_fill"></a>

### `tab_batch_fill`

`function` | [src/tab.c:689](../../src/tab.c#L689)

```c
int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ok` | `int` |  |  |
| `status` | `int` |  |  |
| `rbody` | `char *` |  |  |
| `rlen` | `size_t` |  |  |
| `rctype` | `char *` |  |  |
| `rhdrs` | `char *` |  |  |
| `out` | `sqb_res *` |  |  |

**Returns:** `int`

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/tab.c:8](../../src/tab.c#L8)

```c
#define _GNU_SOURCE
```

---
