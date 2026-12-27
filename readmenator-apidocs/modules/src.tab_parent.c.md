# `src/tab_parent.c`

> Source: [src/tab_parent.c:1](../../src/tab_parent.c#L1) | language `c` | coverage 24.4% | [API index](../index.md)

## Contents

- **Functions:** [`tab_set_debugger`](#tab_set_debugger), [`tab_debug_must_go`](#tab_debug_must_go), [`tab_set_breaks`](#tab_set_breaks), [`tab_resize`](#tab_resize), [`tab_load`](#tab_load), [`tab_set_preview`](#tab_set_preview), [`tab_set_cancel`](#tab_set_cancel), [`tab_load_ex`](#tab_load_ex), [`tab_load_full`](#tab_load_full), [`tab_click`](#tab_click), [`tab_click_at`](#tab_click_at), [`tab_tick`](#tab_tick), [`tab_submit`](#tab_submit), [`tab_dispatch_event`](#tab_dispatch_event), [`tab_dispatch_mouse`](#tab_dispatch_mouse), [`tab_read_view`](#tab_read_view), [`tab_eval`](#tab_eval), [`tab_decode_image`](#tab_decode_image), [`tab_decode_image_data_url`](#tab_decode_image_data_url), [`tab_alive`](#tab_alive), [`tab_child_pid`](#tab_child_pid), [`tab_grant_file`](#tab_grant_file), [`tab_close`](#tab_close), [`tab_dispose`](#tab_dispose), [`tab_page_drop_opens`](#tab_page_drop_opens), [`tab_page_free`](#tab_page_free), [`tab_eval_result_free`](#tab_eval_result_free), [`tab_image_free`](#tab_image_free), [`tab_write_full`](#tab_write_full), [`tab_set_geometry`](#tab_set_geometry), [`tab_async_fd`](#tab_async_fd), [`tab_async_busy`](#tab_async_busy), [`tab_async_done`](#tab_async_done), [`tab_tick_async`](#tab_tick_async), [`tab_input_async`](#tab_input_async), [`tab_geometry_async`](#tab_geometry_async), [`tab_async_finish`](#tab_async_finish), [`tab_popstate`](#tab_popstate), [`tab_ws_event`](#tab_ws_event), [`tab_set_storage`](#tab_set_storage), [`tab_anchor_free`](#tab_anchor_free), [`tab_anchor_query`](#tab_anchor_query), [`tab_anchor_query_ex`](#tab_anchor_query_ex)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_parent_c__tab_set_breaks(["tab_set_breaks"])
    n_src_tab_parent_c__tab_async_busy(["tab_async_busy"])
    n_src_tab_parent_c__tab_resize(["tab_resize"])
    n_src_tab_parent_c__tab_write_full(["tab_write_full"])
    n_src_tab_parent_c__tab_load(["tab_load"])
    n_src_tab_parent_c__tab_load_ex(["tab_load_ex"])
    n_src_tab_parent_c__tab_load_full(["tab_load_full"])
    n_src_tab_parent_c__tab_click(["tab_click"])
    n_src_tab_parent_c__tab_click_at(["tab_click_at"])
    n_src_tab_parent_c__tab_dispose(["tab_dispose"])
    n_src_tab_parent_c__tab_close(["tab_close"])
    n_src_tab_parent_c__tab_page_free(["tab_page_free"])
    n_src_tab_parent_c__tab_page_drop_opens(["tab_page_drop_opens"])
    n_src_tab_parent_c__tab_tick_async(["tab_tick_async"])
    n_src_tab_parent_c__tab_input_async(["tab_input_async"])
    n_src_tab_parent_c__tab_geometry_async(["tab_geometry_async"])
    n_src_tab_parent_c__tab_anchor_query(["tab_anchor_query"])
    n_src_tab_parent_c__tab_anchor_query_ex(["tab_anchor_query_ex"])
    n_src_tab_parent_c__tab_anchor_free(["tab_anchor_free"])
    n_src_tab_c__io_failure["tab.io_failure"]
    n_src_tab_internal_h__tab_refresh_alive["tab_internal.tab_refresh_alive"]
    n_include_page_view_h__PV_VIEWPORT["page_view.PV_VIEWPORT"]
    n_include_file_grant_h__fg_clear["file_grant.fg_clear"]
    n_include_gpu_proc_h__gpu_client_reset["gpu_proc.gpu_client_reset"]
    n_src_req_meta_c__rqm_rp_document["req_meta.rqm_rp_document"]
    n_src_tab_parent_c__tab_set_breaks --> n_src_tab_parent_c__tab_async_busy
    n_src_tab_parent_c__tab_resize --> n_src_tab_parent_c__tab_async_busy
    n_src_tab_parent_c__tab_resize --> n_src_tab_parent_c__tab_write_full
    n_src_tab_parent_c__tab_load --> n_src_tab_parent_c__tab_load_ex
    n_src_tab_parent_c__tab_load_ex --> n_src_tab_parent_c__tab_load_full
    n_src_tab_parent_c__tab_load_full --> n_src_tab_parent_c__tab_write_full
    n_src_tab_parent_c__tab_click --> n_src_tab_parent_c__tab_click_at
    n_src_tab_parent_c__tab_dispose --> n_src_tab_parent_c__tab_close
    n_src_tab_parent_c__tab_page_free --> n_src_tab_parent_c__tab_page_drop_opens
    n_src_tab_parent_c__tab_tick_async --> n_src_tab_parent_c__tab_async_busy
    n_src_tab_parent_c__tab_input_async --> n_src_tab_parent_c__tab_async_busy
    n_src_tab_parent_c__tab_geometry_async --> n_src_tab_parent_c__tab_async_busy
    n_src_tab_parent_c__tab_anchor_query --> n_src_tab_parent_c__tab_anchor_query_ex
    n_src_tab_parent_c__tab_anchor_query_ex --> n_src_tab_parent_c__tab_anchor_free
    n_src_tab_parent_c__tab_anchor_query_ex --> n_src_tab_parent_c__tab_write_full
    n_src_tab_parent_c__tab_set_breaks -.-> n_src_tab_c__io_failure
    n_src_tab_parent_c__tab_set_breaks -.-> n_src_tab_internal_h__tab_refresh_alive
    n_src_tab_parent_c__tab_resize -.-> n_include_page_view_h__PV_VIEWPORT
    n_src_tab_parent_c__tab_resize -.-> n_src_tab_c__io_failure
    n_src_tab_parent_c__tab_resize -.-> n_src_tab_internal_h__tab_refresh_alive
    n_src_tab_parent_c__tab_load_full -.-> n_include_file_grant_h__fg_clear
    n_src_tab_parent_c__tab_load_full -.-> n_include_gpu_proc_h__gpu_client_reset
    n_src_tab_parent_c__tab_load_full -.-> n_src_req_meta_c__rqm_rp_document
    n_src_tab_parent_c__tab_load_full -.-> n_src_tab_c__io_failure
```

## Functions

<a id="tab_set_debugger"></a>

### `tab_set_debugger`

`function` | [src/tab_parent.c:268](../../src/tab_parent.c#L268)

```c
void tab_set_debugger(tab *t, tab_pause_fn pause, tab_poke_fn poke, void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `pause` | `tab_pause_fn` |  |  |
| `poke` | `tab_poke_fn` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="tab_debug_must_go"></a>

### `tab_debug_must_go`

`function` | [src/tab_parent.c:275](../../src/tab_parent.c#L275)

```c
int tab_debug_must_go(tab *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

---

<a id="tab_set_breaks"></a>

### `tab_set_breaks`

`function` | [src/tab_parent.c:285](../../src/tab_parent.c#L285)

```c
tab_status tab_set_breaks(tab *t, const char *text, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `text` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `tab_status`

*Calls:* [`io_failure`](src.tab.c.md#io_failure), [`tab_refresh_alive`](src.tab_internal.h.md#tab_refresh_alive), [`tab_async_busy`](#tab_async_busy)

*Called by:* [`debug_arm`](gui.bui_debug.c.md#debug_arm), [`debug_idle`](gui.bui_debug.c.md#debug_idle)

---

<a id="tab_resize"></a>

### `tab_resize`

`function` | [src/tab_parent.c:294](../../src/tab_parent.c#L294)

```c
tab_status tab_resize(tab *t, int w, int h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |

**Returns:** `tab_status`

*Calls:* [`PV_VIEWPORT`](include.page_view.h.md#pv_viewport), [`io_failure`](src.tab.c.md#io_failure), [`tab_refresh_alive`](src.tab_internal.h.md#tab_refresh_alive), [`tab_async_busy`](#tab_async_busy), [`tab_write_full`](#tab_write_full)

*Called by:* [`viewport_step`](gui.bui_fullscreen.c.md#viewport_step)

---

<a id="tab_load"></a>

### `tab_load`

`function` | [src/tab_parent.c:634](../../src/tab_parent.c#L634)

```c
tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `html` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `tab_page *` |  |  |

**Returns:** `tab_status`

*Calls:* [`tab_load_ex`](#tab_load_ex)

---

<a id="tab_set_preview"></a>

### `tab_set_preview`

`function` | [src/tab_parent.c:638](../../src/tab_parent.c#L638)

```c
void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fn` | `tab_preview_fn` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="tab_set_cancel"></a>

### `tab_set_cancel`

`function` | [src/tab_parent.c:644](../../src/tab_parent.c#L644)

```c
void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)
```

While a load waits for the worker, cancelled(ctx) is polled (~10 Hz, on the loading thread): nonzero kills the worker and the load fails.

NULL disarms.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `ctx` | `int (*cancelled)(void * )` |  |  |
| `ctx` | `void *` |  |  |

> **Inherited:** Documentation from [`tab_set_cancel`](#tab_set_cancel) (include/tab.h:645).

---

<a id="tab_load_ex"></a>

### `tab_load_ex`

`function` | [src/tab_parent.c:661](../../src/tab_parent.c#L661)

```c
tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `html` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `run_js` | `int` |  |  |
| `out` | `tab_page *` |  |  |

**Returns:** `tab_status`

*Calls:* [`tab_load_full`](#tab_load_full)

*Called by:* [`tab_load`](#tab_load)

---

<a id="tab_load_full"></a>

### `tab_load_full`

`function` | [src/tab_parent.c:677](../../src/tab_parent.c#L677)

```c
tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url, int run_js, int reader, int prefers_dark, tab_page *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `html` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `page_url` | `char *` |  |  |
| `run_js` | `int` |  |  |
| `reader` | `int` |  |  |
| `prefers_dark` | `int` |  |  |
| `out` | `tab_page *` |  |  |

**Returns:** `tab_status`

*Calls:* [`fg_clear`](include.file_grant.h.md#fg_clear), [`gpu_client_reset`](include.gpu_proc.h.md#gpu_client_reset), [`rqm_rp_document`](src.req_meta.c.md#rqm_rp_document), [`io_failure`](src.tab.c.md#io_failure), [`read_console`](src.tab_internal.h.md#read_console), [`read_field`](src.tab_internal.h.md#read_field), [`read_view`](src.tab_internal.h.md#read_view), [`tab_read_full`](src.tab_internal.h.md#tab_read_full), [`tab_refresh_alive`](src.tab_internal.h.md#tab_refresh_alive), [`tab_write_full`](#tab_write_full), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`pgl_run`](src.page_load.c.md#pgl_run), [`tab_load_ex`](#tab_load_ex)

---

<a id="tab_click"></a>

### `tab_click`

`function` | [src/tab_parent.c:892](../../src/tab_parent.c#L892)

```c
tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `out` | `tab_page *` |  |  |

**Returns:** `tab_status`

*Calls:* [`tab_click_at`](#tab_click_at)

---

<a id="tab_click_at"></a>

### `tab_click_at`

`function` | [src/tab_parent.c:911](../../src/tab_parent.c#L911)

```c
tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `client_x` | `int` |  |  |
| `client_y` | `int` |  |  |
| `out` | `tab_page *` |  |  |

**Returns:** `tab_status`

*Called by:* [`fh_window_click_at`](src.frame_host.c.md#fh_window_click_at), [`tab_click`](#tab_click)

---

<a id="tab_tick"></a>

### `tab_tick`

`function` | [src/tab_parent.c:916](../../src/tab_parent.c#L916)

```c
tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `elapsed_ms` | `int` |  |  |
| `out` | `tab_page *` |  |  |

**Returns:** `tab_status`

---

<a id="tab_submit"></a>

### `tab_submit`

`function` | [src/tab_parent.c:954](../../src/tab_parent.c#L954)

```c
tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `prevented` | `int *` |  |  |

**Returns:** `tab_status`

---

<a id="tab_dispatch_event"></a>

### `tab_dispatch_event`

`function` | [src/tab_parent.c:1002](../../src/tab_parent.c#L1002)

```c
tab_status tab_dispatch_event(tab *t, dom_node_id node_id, const char *event_type, const char *key, int key_code, const char *value, tab_page *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `event_type` | `char *` |  |  |
| `key` | `char *` |  |  |
| `key_code` | `int` |  |  |
| `value` | `char *` |  |  |
| `out` | `tab_page *` |  |  |

**Returns:** `tab_status`

*Called by:* [`fh_window_key`](src.frame_host.c.md#fh_window_key)

---

<a id="tab_dispatch_mouse"></a>

### `tab_dispatch_mouse`

`function` | [src/tab_parent.c:1046](../../src/tab_parent.c#L1046)

```c
tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id, const char *event_type, int client_x, int client_y, int button, tab_page *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `event_type` | `char *` |  |  |
| `client_x` | `int` |  |  |
| `client_y` | `int` |  |  |
| `button` | `int` |  |  |
| `out` | `tab_page *` |  |  |

**Returns:** `tab_status`

*Called by:* [`fh_window_mouse`](src.frame_host.c.md#fh_window_mouse)

---

<a id="tab_read_view"></a>

### `tab_read_view`

`function` | [src/tab_parent.c:1056](../../src/tab_parent.c#L1056)

```c
tab_status tab_read_view(tab *t, tab_page *out)
```

Reads the TAG_RESULT + TAG_VIEW response into *out (titles + view + console).

Used by tab_mutation_request, tab_subreq, tab_dispatch_event.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `out` | `tab_page *` |  |  |

**Returns:** `tab_status`

---

<a id="tab_eval"></a>

### `tab_eval`

`function` | [src/tab_parent.c:1200](../../src/tab_parent.c#L1200)

```c
tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `js` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `tab_eval_result *` |  |  |

**Returns:** `tab_status`

*Calls:* [`io_failure`](src.tab.c.md#io_failure), [`send_request`](src.tab.c.md#send_request), [`read_console`](src.tab_internal.h.md#read_console), [`read_field`](src.tab_internal.h.md#read_field), [`tab_read_full`](src.tab_internal.h.md#tab_read_full), [`tab_refresh_alive`](src.tab_internal.h.md#tab_refresh_alive)

---

<a id="tab_decode_image"></a>

### `tab_decode_image`

`function` | [src/tab_parent.c:1291](../../src/tab_parent.c#L1291)

```c
tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `bytes` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `tab_image *` |  |  |

**Returns:** `tab_status`

---

<a id="tab_decode_image_data_url"></a>

### `tab_decode_image_data_url`

`function` | [src/tab_parent.c:1298](../../src/tab_parent.c#L1298)

```c
tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `data_url` | `char *` |  |  |
| `out` | `tab_image *` |  |  |

**Returns:** `tab_status`

*Calls:* [`du_shape_ok`](src.data_url.c.md#du_shape_ok)

---

<a id="tab_alive"></a>

### `tab_alive`

`function` | [src/tab_parent.c:1312](../../src/tab_parent.c#L1312)

```c
int tab_alive(const tab *t)
```

Nonzero while the worker process is believed alive.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tab_alive`](#tab_alive) (include/tab.h:638).

*Calls:* [`tab_refresh_alive`](src.tab_internal.h.md#tab_refresh_alive)

---

<a id="tab_child_pid"></a>

### `tab_child_pid`

`function` | [src/tab_parent.c:1318](../../src/tab_parent.c#L1318)

```c
pid_t tab_child_pid(const tab *t)
```

The worker's process id (for monitoring), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `pid_t`

> **Inherited:** Documentation from [`tab_child_pid`](#tab_child_pid) (include/tab.h:641).

---

<a id="tab_grant_file"></a>

### `tab_grant_file`

`function` | [src/tab_parent.c:1322](../../src/tab_parent.c#L1322)

```c
size_t tab_grant_file(tab *t, const char *path, char *out, size_t cap)
```

Lets the CURRENT document of the tab read one file the user picked (spec/js_blob.md): writes its line for TAB_WSE_FILES at out and returns its length, 0 when refused.

The next load forgets it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `path` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`tab_grant_file`](#tab_grant_file) (include/tab.h:467).

*Calls:* [`fg_new`](include.file_grant.h.md#fg_new), [`fg_add`](src.file_grant.c.md#fg_add)

---

<a id="tab_close"></a>

### `tab_close`

`function` | [src/tab_parent.c:1328](../../src/tab_parent.c#L1328)

```c
void tab_close(tab *t)
```

Terminates the worker and frees the handle.

Safe on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

> **Inherited:** Documentation from [`tab_close`](#tab_close) (include/tab.h:658).

*Calls:* [`fg_free`](include.file_grant.h.md#fg_free), [`gpu_client_free`](include.gpu_proc.h.md#gpu_client_free), [`tab_retire_batch`](src.tab_internal.h.md#tab_retire_batch)

*Called by:* [`tab_dispose`](#tab_dispose)

---

<a id="tab_dispose"></a>

### `tab_dispose`

`function` | [src/tab_parent.c:1356](../../src/tab_parent.c#L1356)

```c
void tab_dispose(tab *t)
```

tab_close without waiting: the worker is killed now, and whatever a background job still holds is joined and freed on another thread. t is gone for the caller.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

> **Inherited:** Documentation from [`tab_dispose`](#tab_dispose) (include/tab.h:654).

*Calls:* [`tab_close`](#tab_close)

---

<a id="tab_page_drop_opens"></a>

### `tab_page_drop_opens`

`function` | [src/tab_parent.c:1364](../../src/tab_parent.c#L1364)

```c
void tab_page_drop_opens(tab_page *p)
```

Forgets the windows p asked to open (a sandboxed frame, spec/frame_policy.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `tab_page *` |  |  |

> **Inherited:** Documentation from [`tab_page_drop_opens`](#tab_page_drop_opens) (include/tab.h:663).

*Called by:* [`tab_page_free`](#tab_page_free)

---

<a id="tab_page_free"></a>

### `tab_page_free`

`function` | [src/tab_parent.c:1371](../../src/tab_parent.c#L1371)

```c
void tab_page_free(tab_page *p)
```

Idempotent releasers for the result structs.

Safe on NULL / zeroed structs.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `tab_page *` |  |  |

> **Inherited:** Documentation from [`tab_page_free`](#tab_page_free) (include/tab.h:661).

*Calls:* [`tab_page_drop_opens`](#tab_page_drop_opens)

---

<a id="tab_eval_result_free"></a>

### `tab_eval_result_free`

`function` | [src/tab_parent.c:1401](../../src/tab_parent.c#L1401)

```c
void tab_eval_result_free(tab_eval_result *r)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `tab_eval_result *` |  |  |

---

<a id="tab_image_free"></a>

### `tab_image_free`

`function` | [src/tab_parent.c:1410](../../src/tab_parent.c#L1410)

```c
void tab_image_free(tab_image *img)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `tab_image *` |  |  |

---

<a id="tab_write_full"></a>

### `tab_write_full`

`function` | [src/tab_parent.c:1427](../../src/tab_parent.c#L1427)

```c
&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `req_fd` | `t->` |  |  |
| `words` |  |  |  |
| `words` | `sizeof` |  |  |

**Returns:** `&&`

*Called by:* [`tab_anchor_query_ex`](#tab_anchor_query_ex), [`tab_load_full`](#tab_load_full), [`tab_resize`](#tab_resize)

---

<a id="tab_set_geometry"></a>

### `tab_set_geometry`

`function` | [src/tab_parent.c:1450](../../src/tab_parent.c#L1450)

```c
tab_status tab_set_geometry(tab *t, const jg_table *g)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `g` | `jg_table *` |  |  |

**Returns:** `tab_status`

---

<a id="tab_async_fd"></a>

### `tab_async_fd`

`function` | [src/tab_parent.c:1544](../../src/tab_parent.c#L1544)

```c
int tab_async_fd(tab *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

---

<a id="tab_async_busy"></a>

### `tab_async_busy`

`function` | [src/tab_parent.c:1553](../../src/tab_parent.c#L1553)

```c
int tab_async_busy(const tab *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

*Called by:* [`tab_geometry_async`](#tab_geometry_async), [`tab_input_async`](#tab_input_async), [`tab_resize`](#tab_resize), [`tab_set_breaks`](#tab_set_breaks), [`tab_tick_async`](#tab_tick_async)

---

<a id="tab_async_done"></a>

### `tab_async_done`

`function` | [src/tab_parent.c:1557](../../src/tab_parent.c#L1557)

```c
int tab_async_done(const tab *t)
```

running, or finished and not yet claimed

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tab_async_done`](#tab_async_done) (include/tab.h:396).

---

<a id="tab_tick_async"></a>

### `tab_tick_async`

`function` | [src/tab_parent.c:1577](../../src/tab_parent.c#L1577)

```c
tab_status tab_tick_async(tab *t, int elapsed_ms)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `elapsed_ms` | `int` |  |  |

**Returns:** `tab_status`

*Calls:* [`tab_refresh_alive`](src.tab_internal.h.md#tab_refresh_alive), [`tab_async_busy`](#tab_async_busy)

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="tab_input_async"></a>

### `tab_input_async`

`function` | [src/tab_parent.c:1587](../../src/tab_parent.c#L1587)

```c
tab_status tab_input_async(tab *t, iq_item *in)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `in` | `iq_item *` |  |  |

**Returns:** `tab_status`

*Calls:* [`tab_refresh_alive`](src.tab_internal.h.md#tab_refresh_alive), [`tab_async_busy`](#tab_async_busy)

*Called by:* [`input_pump`](gui.bui_nav.c.md#input_pump)

---

<a id="tab_geometry_async"></a>

### `tab_geometry_async`

`function` | [src/tab_parent.c:1602](../../src/tab_parent.c#L1602)

```c
tab_status tab_geometry_async(tab *t, const jg_table *g)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `g` | `jg_table *` |  |  |

**Returns:** `tab_status`

*Calls:* [`tab_refresh_alive`](src.tab_internal.h.md#tab_refresh_alive), [`tab_async_busy`](#tab_async_busy)

---

<a id="tab_async_finish"></a>

### `tab_async_finish`

`function` | [src/tab_parent.c:1617](../../src/tab_parent.c#L1617)

```c
tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `out` | `tab_page *` |  |  |
| `job_status` | `tab_status *` |  |  |
| `was_tick` | `int *` |  |  |

**Returns:** `tab_status`

*Calls:* [`read`](src.shims.dom_more.js.md#read)

*Called by:* [`on_tab_async`](gui.bui_nav.c.md#on_tab_async), [`ext_panel_async`](gui.bui_popup.c.md#ext_panel_async)

---

<a id="tab_popstate"></a>

### `tab_popstate`

`function` | [src/tab_parent.c:1639](../../src/tab_parent.c#L1639)

```c
tab_status tab_popstate(tab *t, int index, tab_page *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `index` | `int` |  |  |
| `out` | `tab_page *` |  |  |

**Returns:** `tab_status`

*Called by:* [`history_step`](gui.bui_nav.c.md#history_step)

---

<a id="tab_ws_event"></a>

### `tab_ws_event`

`function` | [src/tab_parent.c:1667](../../src/tab_parent.c#L1667)

```c
tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len, tab_page *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `id` | `int` |  |  |
| `kind` | `int` |  |  |
| `code` | `int` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `tab_page *` |  |  |

**Returns:** `tab_status`

*Called by:* [`gui_ws_emit`](gui.bui_nav.c.md#gui_ws_emit), [`fh_window_event`](src.frame_host.c.md#fh_window_event)

---

<a id="tab_set_storage"></a>

### `tab_set_storage`

`function` | [src/tab_parent.c:1673](../../src/tab_parent.c#L1673)

```c
void tab_set_storage(tab *t, wst_area area, const char *blob, size_t len)
```

Seeds localStorage or sessionStorage for the next load from the parent's in-memory store for the page origin (and the tab) (web_storage snapshot, copied).

Used only when the load is trusted (net granted); NULL/0 clears it. See spec/web_storage.md.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `area` | `wst_area` |  |  |
| `blob` | `char *` |  |  |
| `len` | `size_t` |  |  |

> **Inherited:** Documentation from [`tab_set_storage`](#tab_set_storage) (include/tab.h:419).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="tab_anchor_free"></a>

### `tab_anchor_free`

`function` | [src/tab_parent.c:1686](../../src/tab_parent.c#L1686)

```c
void tab_anchor_free(tab_anchor *a)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `tab_anchor *` |  |  |

*Called by:* [`tab_anchor_query_ex`](#tab_anchor_query_ex)

---

<a id="tab_anchor_query"></a>

### `tab_anchor_query`

`function` | [src/tab_parent.c:1692](../../src/tab_parent.c#L1692)

```c
tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url, tab_anchor *out, tab_page *page)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fragment` | `char *` |  |  |
| `push_url` | `char *` |  |  |
| `out` | `tab_anchor *` |  |  |
| `page` | `tab_page *` |  |  |

**Returns:** `tab_status`

*Calls:* [`tab_anchor_query_ex`](#tab_anchor_query_ex)

---

<a id="tab_anchor_query_ex"></a>

### `tab_anchor_query_ex`

`function` | [src/tab_parent.c:1697](../../src/tab_parent.c#L1697)

```c
tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url, unsigned flags, tab_anchor *out, tab_page *page)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fragment` | `char *` |  |  |
| `push_url` | `char *` |  |  |
| `flags` | `unsigned` |  |  |
| `out` | `tab_anchor *` |  |  |
| `page` | `tab_page *` |  |  |

**Returns:** `tab_status`

*Calls:* [`io_failure`](src.tab.c.md#io_failure), [`tab_read_full`](src.tab_internal.h.md#tab_read_full), [`tab_refresh_alive`](src.tab_internal.h.md#tab_refresh_alive), [`tab_anchor_free`](#tab_anchor_free), [`tab_write_full`](#tab_write_full)

*Called by:* [`started`](gui.bui_hit.c.md#started), [`tab_anchor_query`](#tab_anchor_query)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/tab_parent.c:6](../../src/tab_parent.c#L6)

```c
#define _GNU_SOURCE
```

---
