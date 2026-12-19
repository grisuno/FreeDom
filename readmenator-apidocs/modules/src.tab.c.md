# `src/tab.c`

> Source: [src/tab.c:1](../../src/tab.c#L1) | language `c` | coverage 53.4% | [API index](../index.md)

## Contents

- **Functions:** [`tab_wflush`](#tab_wflush), [`tab_write_full`](#tab_write_full), [`tab_read_full`](#tab_read_full), [`tab_parse_worker_args`](#tab_parse_worker_args), [`tab_worker_dispatch`](#tab_worker_dispatch), [`ignore_sigpipe`](#ignore_sigpipe), [`tab_refresh_alive`](#tab_refresh_alive), [`read_field`](#read_field), [`read_view`](#read_view), [`tests`](#tests), [`layout`](#layout), [`column`](#column), [`read_console`](#read_console), [`write_op`](#write_op), [`send_request`](#send_request), [`io_failure`](#io_failure), [`tab_prewarm`](#tab_prewarm), [`tab_prewarmed`](#tab_prewarmed), [`tab_prewarmed_pid`](#tab_prewarmed_pid), [`tab_shutdown_spare`](#tab_shutdown_spare), [`tab_open`](#tab_open), [`tab_set_live_frames`](#tab_set_live_frames), [`tab_set_webgl`](#tab_set_webgl), [`tab_set_media_decoder`](#tab_set_media_decoder), [`tab_set_mse`](#tab_set_mse), [`tab_set_fetcher`](#tab_set_fetcher), [`tab_retire_batch`](#tab_retire_batch), [`tab_set_async_fetcher`](#tab_set_async_fetcher), [`tab_set_css_sink`](#tab_set_css_sink), [`tab_set_op_net_budget_ms`](#tab_set_op_net_budget_ms), [`tab_set_net_allowed`](#tab_set_net_allowed), [`tab_set_lazy_ticks`](#tab_set_lazy_ticks), [`tab_page_keep_view`](#tab_page_keep_view), [`tab_set_css_allowed`](#tab_set_css_allowed), [`tab_last_subreq_stats`](#tab_last_subreq_stats), [`tab_set_identity`](#tab_set_identity), [`tab_set_has_opener`](#tab_set_has_opener), [`tab_set_frame_id`](#tab_set_frame_id), [`tab_set_frame_names`](#tab_set_frame_names), [`tab_set_viewport_w`](#tab_set_viewport_w), [`tab_set_viewport`](#tab_set_viewport), [`tab_set_extensions`](#tab_set_extensions), [`tab_set_cookies`](#tab_set_cookies), [`tab_subreq_permitted`](#tab_subreq_permitted), [`tab_report_response_headers`](#tab_report_response_headers), [`tab_report_final_url`](#tab_report_final_url), [`tab_take_final_url`](#tab_take_final_url), [`tab_inflight_request_headers`](#tab_inflight_request_headers), [`tab_write_reply`](#tab_write_reply), [`fn`](#fn), [`tab_fetch_one`](#tab_fetch_one), [`tab_read_subreq_fields`](#tab_read_subreq_fields), [`tab_op_budget_us`](#tab_op_budget_us), [`tab_serve_subreq`](#tab_serve_subreq), [`tab_net_fn_free`](#tab_net_fn_free), [`tab_batch_fill`](#tab_batch_fill)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_c__tab_write_full(["tab_write_full"])
    n_src_tab_c__tab_wflush(["tab_wflush"])
    n_src_tab_c__tab_worker_dispatch(["tab_worker_dispatch"])
    n_src_tab_c__tab_parse_worker_args(["tab_parse_worker_args"])
    n_src_tab_c__read_field(["read_field"])
    n_src_tab_c__tab_read_full(["tab_read_full"])
    n_src_tab_c__read_console(["read_console"])
    n_src_tab_c__write_op(["write_op"])
    n_src_tab_c__send_request(["send_request"])
    n_src_tab_c__tab_refresh_alive(["tab_refresh_alive"])
    n_src_tab_c__io_failure(["io_failure"])
    n_src_tab_c__tab_set_async_fetcher(["tab_set_async_fetcher"])
    n_src_tab_c__tab_retire_batch(["tab_retire_batch"])
    n_src_tab_c__tab_set_viewport(["tab_set_viewport"])
    n_src_tab_c__tab_set_viewport_w(["tab_set_viewport_w"])
    n_src_tab_c__tab_write_reply(["tab_write_reply"])
    n_src_tab_c__tab_read_subreq_fields(["tab_read_subreq_fields"])
    n_src_tab_c__tab_serve_subreq(["tab_serve_subreq"])
    n_src_tab_c__tab_fetch_one(["tab_fetch_one"])
    n_src_tab_c__tab_op_budget_us(["tab_op_budget_us"])
    n_src_tab_c__tab_subreq_permitted(["tab_subreq_permitted"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_include_util_h__read_full["util.read_full"]
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp"]
    n_src_tab_internal_h__tab_worker_run["tab_internal.tab_worker_run"]
    n_src_tab_c__tab_set_webgl(["tab_set_webgl"])
    n_include_gpu_proc_h__gpu_client_free["gpu_proc.gpu_client_free"]
    n_src_tab_c__tab_write_full --> n_src_tab_c__tab_wflush
    n_src_tab_c__tab_worker_dispatch --> n_src_tab_c__tab_parse_worker_args
    n_src_tab_c__read_field --> n_src_tab_c__tab_read_full
    n_src_tab_c__read_console --> n_src_tab_c__tab_read_full
    n_src_tab_c__write_op --> n_src_tab_c__tab_write_full
    n_src_tab_c__send_request --> n_src_tab_c__tab_refresh_alive
    n_src_tab_c__send_request --> n_src_tab_c__tab_write_full
    n_src_tab_c__io_failure --> n_src_tab_c__tab_refresh_alive
    n_src_tab_c__tab_set_async_fetcher --> n_src_tab_c__tab_retire_batch
    n_src_tab_c__tab_set_viewport --> n_src_tab_c__tab_set_viewport_w
    n_src_tab_c__tab_write_reply --> n_src_tab_c__tab_write_full
    n_src_tab_c__tab_read_subreq_fields --> n_src_tab_c__read_field
    n_src_tab_c__tab_serve_subreq --> n_src_tab_c__tab_fetch_one
    n_src_tab_c__tab_serve_subreq --> n_src_tab_c__tab_op_budget_us
    n_src_tab_c__tab_serve_subreq --> n_src_tab_c__tab_read_subreq_fields
    n_src_tab_c__tab_serve_subreq --> n_src_tab_c__tab_subreq_permitted
    n_src_tab_c__tab_serve_subreq --> n_src_tab_c__tab_write_reply
    n_src_tab_c__tab_write_full -.-> n_src_wamr_glue_c__memcpy
    n_src_tab_c__tab_read_full -.-> n_include_util_h__read_full
    n_src_tab_c__tab_read_full -.-> n_src_wamr_glue_c__memcpy
    n_src_tab_c__tab_parse_worker_args -.-> n_gui_bui_tabs_c__strcmp
    n_src_tab_c__tab_worker_dispatch -.-> n_src_tab_internal_h__tab_worker_run
    n_src_tab_c__tab_set_webgl -.-> n_gui_bui_tabs_c__strcmp
    n_src_tab_c__tab_set_webgl -.-> n_include_gpu_proc_h__gpu_client_free
```

## Functions

<a id="tab_wflush"></a>

### `tab_wflush`

`function` | [src/tab.c:18](../../src/tab.c#L18)

```c
int tab_wflush(void)
```

**Returns:** `int`

*Called by:* [`tab_write_full`](#tab_write_full)

---

<a id="tab_write_full"></a>

### `tab_write_full`

`function` | [src/tab.c:29](../../src/tab.c#L29)

```c
int tab_write_full(int fd, const void *buf, size_t n)
```

The buffered pipe I/O of the tab protocol.

Every tab unit calls tab_read_full / tab_write_full by name; only these wrappers reach util.h's raw read_full/write_full. (A macro that renamed the raw calls further down the file used to do this, and turned these wrappers into self-recursion as soon as it was visible above them.)

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `buf` | `void *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`tab_wflush`](#tab_wflush), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`send_request`](#send_request), [`tab_write_reply`](#tab_write_reply), [`write_op`](#write_op)

---

<a id="tab_read_full"></a>

### `tab_read_full`

`function` | [src/tab.c:41](../../src/tab.c#L41)

```c
int tab_read_full(int fd, void *buf, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `buf` | `void *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`read_full`](include.util.h.md#read_full), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`read_console`](#read_console), [`read_field`](#read_field)

---

<a id="tab_parse_worker_args"></a>

### `tab_parse_worker_args`

`function` | [src/tab.c:97](../../src/tab.c#L97)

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

> **Inherited:** Documentation from [`tab_parse_worker_args`](#tab_parse_worker_args) (include/tab.h:213).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp)

*Called by:* [`tab_worker_dispatch`](#tab_worker_dispatch)

---

<a id="tab_worker_dispatch"></a>

### `tab_worker_dispatch`

`function` | [src/tab.c:107](../../src/tab.c#L107)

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

`function` | [src/tab.c:117](../../src/tab.c#L117)

```c
void ignore_sigpipe(void)
```

A write to a dead child must not kill the parent with SIGPIPE.

Idempotent; no module-level mutable state of our own (the disposition is process-wide).

---

<a id="tab_refresh_alive"></a>

### `tab_refresh_alive`

`function` | [src/tab.c:124](../../src/tab.c#L124)

```c
void tab_refresh_alive(tab *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

*Called by:* [`io_failure`](#io_failure), [`send_request`](#send_request)

---

<a id="read_field"></a>

### `read_field`

`function` | [src/tab.c:162](../../src/tab.c#L162)

```c
int read_field(int fd, char **out, size_t *out_len)
```

Read one length-prefixed owned field from the child, capped against amplification. *out is NUL-terminated.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `out` | `char **` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `int`

*Calls:* [`tab_read_full`](#tab_read_full)

*Called by:* [`tab_read_subreq_fields`](#tab_read_subreq_fields)

---

<a id="read_view"></a>

### `read_view`

`function` | [src/tab.c:175](../../src/tab.c#L175)

```c
int read_view(int fd, pv_view **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `out` | `pv_view **` |  |  |

**Returns:** `int`

---

<a id="tests"></a>

### `tests`

`function` | [src/tab.c:258](../../src/tab.c#L258)

```c
* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed green. */ st = pv_append_image(v, heading, brk, text, (src != NULL) ? src : "", img_w,
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pipe` | `which never cross the` |  |  |

**Returns:** `* here lost the reserved box in the real browser while the page_view *`

---

<a id="layout"></a>

### `layout`

`function` | [src/tab.c:376](../../src/tab.c#L376)

```c
* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property. */ pv_set_box_pct(v, (int)bwpct, (int)b[36], (int)b[37], (int)b[38], (int)b[39]);
```

**Returns:** `setting one without the other would make * the pair disagree about the same property. */ pv_set_box_pct(v, (int)bwpct, (int)b[36], (int)b[37], (int)b[38], (int)b[39])`

---

<a id="column"></a>

### `column`

`function` | [src/tab.c:387](../../src/tab.c#L387)

```c
* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation as text runs. */ pv_set_container(v, (int)cid, (int)cdisp, (int)cgap, (int)cjust, (in
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `player` | `jkanime's` |  |  |

**Returns:** `* a narrow`

---

<a id="read_console"></a>

### `read_console`

`function` | [src/tab.c:775](../../src/tab.c#L775)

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

*Calls:* [`tab_read_full`](#tab_read_full)

---

<a id="write_op"></a>

### `write_op`

`function` | [src/tab.c:813](../../src/tab.c#L813)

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

`function` | [src/tab.c:820](../../src/tab.c#L820)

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

`function` | [src/tab.c:830](../../src/tab.c#L830)

```c
tab_status io_failure(tab *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `tab_status`

*Calls:* [`tab_refresh_alive`](#tab_refresh_alive)

*Called by:* [`tab_anchor_query_ex`](src.tab_parent.c.md#tab_anchor_query_ex), [`tab_eval`](src.tab_parent.c.md#tab_eval), [`tab_load_full`](src.tab_parent.c.md#tab_load_full)

---

<a id="tab_prewarm"></a>

### `tab_prewarm`

`function` | [src/tab.c:962](../../src/tab.c#L962)

```c
void tab_prewarm(void)
```

Starts one idle, confined worker in advance so the next tab_open does not wait for fork + exec + sandbox setup (spec/tab.md "Worker de repuesto").

Idempotent; best-effort (a failed spawn just means tab_open spawns on demand). The spare has received no content.

> **Inherited:** Documentation from [`tab_prewarm`](#tab_prewarm) (include/tab.h:222).

---

<a id="tab_prewarmed"></a>

### `tab_prewarmed`

`function` | [src/tab.c:968](../../src/tab.c#L968)

```c
int tab_prewarmed(void)
```

1 while a spare worker is waiting for the next tab_open.

**Returns:** `int`

> **Inherited:** Documentation from [`tab_prewarmed`](#tab_prewarmed) (include/tab.h:225).

---

<a id="tab_prewarmed_pid"></a>

### `tab_prewarmed_pid`

`function` | [src/tab.c:975](../../src/tab.c#L975)

```c
int tab_prewarmed_pid(void)
```

Process id of that spare, 0 when there is none (diagnostics and tests).

**Returns:** `int`

> **Inherited:** Documentation from [`tab_prewarmed_pid`](#tab_prewarmed_pid) (include/tab.h:228).

---

<a id="tab_shutdown_spare"></a>

### `tab_shutdown_spare`

`function` | [src/tab.c:982](../../src/tab.c#L982)

```c
void tab_shutdown_spare(void)
```

Kills and reaps the spare, if any.

Safe to call when there is none.

> **Inherited:** Documentation from [`tab_shutdown_spare`](#tab_shutdown_spare) (include/tab.h:231).

---

<a id="tab_open"></a>

### `tab_open`

`function` | [src/tab.c:991](../../src/tab.c#L991)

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

`function` | [src/tab.c:1014](../../src/tab.c#L1014)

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

`function` | [src/tab.c:1016](../../src/tab.c#L1016)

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

> **Inherited:** Documentation from [`tab_set_webgl`](#tab_set_webgl) (include/tab.h:266).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp), [`gpu_client_free`](include.gpu_proc.h.md#gpu_client_free), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="tab_set_media_decoder"></a>

### `tab_set_media_decoder`

`function` | [src/tab.c:1035](../../src/tab.c#L1035)

```c
void tab_set_media_decoder(tab *t, tab_media_fn fn)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fn` | `tab_media_fn` |  |  |

---

<a id="tab_set_mse"></a>

### `tab_set_mse`

`function` | [src/tab.c:1039](../../src/tab.c#L1039)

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

`function` | [src/tab.c:1047](../../src/tab.c#L1047)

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

> **Inherited:** Documentation from [`tab_set_fetcher`](#tab_set_fetcher) (include/tab.h:274).

---

<a id="tab_retire_batch"></a>

### `tab_retire_batch`

`function` | [src/tab.c:1053](../../src/tab.c#L1053)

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

`function` | [src/tab.c:1064](../../src/tab.c#L1064)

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

`function` | [src/tab.c:1072](../../src/tab.c#L1072)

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

`function` | [src/tab.c:1078](../../src/tab.c#L1078)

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

> **Inherited:** Documentation from [`tab_set_op_net_budget_ms`](#tab_set_op_net_budget_ms) (include/tab.h:333).

---

<a id="tab_set_net_allowed"></a>

### `tab_set_net_allowed`

`function` | [src/tab.c:1082](../../src/tab.c#L1082)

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

> **Inherited:** Documentation from [`tab_set_net_allowed`](#tab_set_net_allowed) (include/tab.h:318).

---

<a id="tab_set_lazy_ticks"></a>

### `tab_set_lazy_ticks`

`function` | [src/tab.c:1087](../../src/tab.c#L1087)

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

`function` | [src/tab.c:1092](../../src/tab.c#L1092)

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

> **Inherited:** Documentation from [`tab_page_keep_view`](#tab_page_keep_view) (include/tab.h:329).

---

<a id="tab_set_css_allowed"></a>

### `tab_set_css_allowed`

`function` | [src/tab.c:1103](../../src/tab.c#L1103)

```c
void tab_set_css_allowed(tab *t, int allowed)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `allowed` | `int` |  |  |

*Called by:* [`ext_panel_open`](gui.bui_popup.c.md#ext_panel_open)

---

<a id="tab_last_subreq_stats"></a>

### `tab_last_subreq_stats`

`function` | [src/tab.c:1108](../../src/tab.c#L1108)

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

> **Inherited:** Documentation from [`tab_last_subreq_stats`](#tab_last_subreq_stats) (include/tab.h:415).

---

<a id="tab_set_identity"></a>

### `tab_set_identity`

`function` | [src/tab.c:1113](../../src/tab.c#L1113)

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

> **Inherited:** Documentation from [`tab_set_identity`](#tab_set_identity) (include/tab.h:404).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="tab_set_has_opener"></a>

### `tab_set_has_opener`

`function` | [src/tab.c:1121](../../src/tab.c#L1121)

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

> **Inherited:** Documentation from [`tab_set_has_opener`](#tab_set_has_opener) (include/tab.h:399).

---

<a id="tab_set_frame_id"></a>

### `tab_set_frame_id`

`function` | [src/tab.c:1125](../../src/tab.c#L1125)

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

`function` | [src/tab.c:1130](../../src/tab.c#L1130)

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

> **Inherited:** Documentation from [`tab_set_frame_names`](#tab_set_frame_names) (include/tab.h:395).

---

<a id="tab_set_viewport_w"></a>

### `tab_set_viewport_w`

`function` | [src/tab.c:1136](../../src/tab.c#L1136)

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

> **Inherited:** Documentation from [`tab_set_viewport_w`](#tab_set_viewport_w) (include/tab.h:380).

*Called by:* [`tab_set_viewport`](#tab_set_viewport)

---

<a id="tab_set_viewport"></a>

### `tab_set_viewport`

`function` | [src/tab.c:1141](../../src/tab.c#L1141)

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

> **Inherited:** Documentation from [`tab_set_viewport`](#tab_set_viewport) (include/tab.h:384).

*Calls:* [`PV_VIEWPORT`](include.page_view.h.md#pv_viewport), [`tab_set_viewport_w`](#tab_set_viewport_w)

---

<a id="tab_set_extensions"></a>

### `tab_set_extensions`

`function` | [src/tab.c:1145](../../src/tab.c#L1145)

```c
void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len)
```

The WebExtension bundle (webext.h, wxs_bundle_for) for the NEXT load only: copied, sent with that load and then dropped, so a bundle chosen for one URL never reaches another document.

NULL/0 or over WX_MAX_BUNDLE => none. The worker validates it whole (spec/webext.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `bundle` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |

> **Inherited:** Documentation from [`tab_set_extensions`](#tab_set_extensions) (include/tab.h:409).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="tab_set_cookies"></a>

### `tab_set_cookies`

`function` | [src/tab.c:1156](../../src/tab.c#L1156)

```c
void tab_set_cookies(tab *t, const char *cookies)
```

Seeds the page's document.cookie jar for the NEXT load with cookies ("name=value; ...") the trusted parent read from its ephemeral network jar (sf_cookie_header_for).

Only meaningful for a trusted host (allow.conf AND js.conf); pass NULL/"" otherwise so the jar stays disabled (untrusted sites see no cookies -- Zero Knowledge). The bytes are copied. In-memory only; never persisted.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `cookies` | `char *` |  |  |

> **Inherited:** Documentation from [`tab_set_cookies`](#tab_set_cookies) (include/tab.h:362).

---

<a id="tab_subreq_permitted"></a>

### `tab_subreq_permitted`

`function` | [src/tab.c:1162](../../src/tab.c#L1162)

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

> **Inherited:** Documentation from [`tab_subreq_permitted`](#tab_subreq_permitted) (include/tab.h:420).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp)

*Called by:* [`tab_serve_subreq`](#tab_serve_subreq)

---

<a id="tab_report_response_headers"></a>

### `tab_report_response_headers`

`function` | [src/tab.c:1176](../../src/tab.c#L1176)

```c
void tab_report_response_headers(const char *lines)
```

Inside a tab_fetch_fn call: reports the response header lines ("name: value\n", no Set-Cookie) the page's XHR/fetch may read.

Copied (bounded); the fetcher keeps ownership of `lines`. Outside a fetcher call it is a no-op.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` | `char *` |  |  |

> **Inherited:** Documentation from [`tab_report_response_headers`](#tab_report_response_headers) (include/tab.h:290).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="tab_report_final_url"></a>

### `tab_report_final_url`

`function` | [src/tab.c:1190](../../src/tab.c#L1190)

```c
void tab_report_final_url(const char *url)
```

Where the body a tab_fetch_fn just delivered finally came from (redirects followed).

The fetcher reports it on its thread; an iframe load takes it right after the call (owned, NULL = not reported) so the frame's origin is the document's, not the requested one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |

> **Inherited:** Documentation from [`tab_report_final_url`](#tab_report_final_url) (include/tab.h:284).

---

<a id="tab_take_final_url"></a>

### `tab_take_final_url`

`function` | [src/tab.c:1195](../../src/tab.c#L1195)

```c
char *tab_take_final_url(void)
```

**Returns:** `char *`

---

<a id="tab_inflight_request_headers"></a>

### `tab_inflight_request_headers`

`function` `const` | [src/tab.c:1201](../../src/tab.c#L1201)

```c
const char *tab_inflight_request_headers(void)
```

Inside a tab_fetch_fn call: the request headers the page attached to this XHR/fetch, already filtered by rp_sanitize_request_headers ("Name: value\n" lines), or NULL when it set none.

Valid only for the duration of that call, on the calling thread; NULL anywhere else.

**Returns:** `char *`

> **Inherited:** Documentation from [`tab_inflight_request_headers`](#tab_inflight_request_headers) (include/tab.h:279).

---

<a id="tab_write_reply"></a>

### `tab_write_reply`

`function` | [src/tab.c:1207](../../src/tab.c#L1207)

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

<a id="fn"></a>

### `fn`

`function` | [src/tab.c:1244](../../src/tab.c#L1244)

```c
&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);
```

**Returns:** `&&`

---

<a id="tab_fetch_one"></a>

### `tab_fetch_one`

`function` | [src/tab.c:1253](../../src/tab.c#L1253)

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

`function` | [src/tab.c:1261](../../src/tab.c#L1261)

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

*Calls:* [`read_field`](#read_field)

*Called by:* [`tab_serve_subreq`](#tab_serve_subreq)

---

<a id="tab_op_budget_us"></a>

### `tab_op_budget_us`

`function` | [src/tab.c:1272](../../src/tab.c#L1272)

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

`function` | [src/tab.c:1292](../../src/tab.c#L1292)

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

*Calls:* [`tab_fetch_one`](#tab_fetch_one), [`tab_op_budget_us`](#tab_op_budget_us), [`tab_read_subreq_fields`](#tab_read_subreq_fields), [`tab_subreq_permitted`](#tab_subreq_permitted), [`tab_write_reply`](#tab_write_reply)

---

<a id="tab_net_fn_free"></a>

### `tab_net_fn_free`

`function` | [src/tab.c:1321](../../src/tab.c#L1321)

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

`function` | [src/tab.c:1328](../../src/tab.c#L1328)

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
