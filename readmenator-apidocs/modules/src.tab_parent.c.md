# `src/tab_parent.c`

> Source: [src/tab_parent.c:1](../../src/tab_parent.c#L1) | language `c` | coverage 23.1% | [API index](../index.md)

## Contents

- **Functions:** [`tab_load`](#tab_load), [`tab_set_preview`](#tab_set_preview), [`tab_set_cancel`](#tab_set_cancel), [`tab_load_ex`](#tab_load_ex), [`tab_load_full`](#tab_load_full), [`tab_click`](#tab_click), [`tab_click_at`](#tab_click_at), [`tab_tick`](#tab_tick), [`tab_submit`](#tab_submit), [`tab_dispatch_event`](#tab_dispatch_event), [`tab_dispatch_mouse`](#tab_dispatch_mouse), [`tab_read_view`](#tab_read_view), [`tab_eval`](#tab_eval), [`tab_decode_image`](#tab_decode_image), [`tab_decode_image_data_url`](#tab_decode_image_data_url), [`tab_alive`](#tab_alive), [`tab_child_pid`](#tab_child_pid), [`tab_close`](#tab_close), [`tab_dispose`](#tab_dispose), [`tab_page_free`](#tab_page_free), [`tab_eval_result_free`](#tab_eval_result_free), [`tab_image_free`](#tab_image_free), [`tab_write_full`](#tab_write_full), [`tab_set_geometry`](#tab_set_geometry), [`tab_async_fd`](#tab_async_fd), [`tab_async_busy`](#tab_async_busy), [`tab_async_done`](#tab_async_done), [`tab_tick_async`](#tab_tick_async), [`tab_input_async`](#tab_input_async), [`tab_geometry_async`](#tab_geometry_async), [`tab_async_finish`](#tab_async_finish), [`tab_popstate`](#tab_popstate), [`tab_ws_event`](#tab_ws_event), [`tab_set_storage`](#tab_set_storage), [`tab_anchor_free`](#tab_anchor_free), [`tab_anchor_query`](#tab_anchor_query), [`tab_anchor_query_ex`](#tab_anchor_query_ex)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_parent_c__tab_load(["tab_load"])
    n_src_tab_parent_c__tab_load_ex(["tab_load_ex"])
    n_src_tab_parent_c__tab_load_full(["tab_load_full"])
    n_src_tab_parent_c__tab_write_full(["tab_write_full"])
    n_src_tab_parent_c__tab_click(["tab_click"])
    n_src_tab_parent_c__tab_click_at(["tab_click_at"])
    n_src_tab_parent_c__tab_dispose(["tab_dispose"])
    n_src_tab_parent_c__tab_close(["tab_close"])
    n_src_tab_parent_c__tab_tick_async(["tab_tick_async"])
    n_src_tab_parent_c__tab_async_busy(["tab_async_busy"])
    n_src_tab_parent_c__tab_input_async(["tab_input_async"])
    n_src_tab_parent_c__tab_geometry_async(["tab_geometry_async"])
    n_src_tab_parent_c__tab_anchor_query(["tab_anchor_query"])
    n_src_tab_parent_c__tab_anchor_query_ex(["tab_anchor_query_ex"])
    n_src_tab_parent_c__tab_anchor_free(["tab_anchor_free"])
    n_include_gpu_proc_h__gpu_client_reset["gpu_proc.gpu_client_reset"]
    n_src_req_meta_c__rqm_rp_from_html["req_meta.rqm_rp_from_html"]
    n_src_tab_c__io_failure["tab.io_failure"]
    n_src_tab_internal_h__read_console["tab_internal.read_console"]
    n_src_tab_internal_h__read_field["tab_internal.read_field"]
    n_src_tab_internal_h__read_view["tab_internal.read_view"]
    n_src_tab_internal_h__tab_read_full["tab_internal.tab_read_full"]
    n_src_tab_internal_h__tab_refresh_alive["tab_internal.tab_refresh_alive"]
    n_src_tab_parent_c__tab_eval(["tab_eval"])
    n_src_tab_c__send_request["tab.send_request"]
    n_src_tab_parent_c__tab_load --> n_src_tab_parent_c__tab_load_ex
    n_src_tab_parent_c__tab_load_ex --> n_src_tab_parent_c__tab_load_full
    n_src_tab_parent_c__tab_load_full --> n_src_tab_parent_c__tab_write_full
    n_src_tab_parent_c__tab_click --> n_src_tab_parent_c__tab_click_at
    n_src_tab_parent_c__tab_dispose --> n_src_tab_parent_c__tab_close
    n_src_tab_parent_c__tab_tick_async --> n_src_tab_parent_c__tab_async_busy
    n_src_tab_parent_c__tab_input_async --> n_src_tab_parent_c__tab_async_busy
    n_src_tab_parent_c__tab_geometry_async --> n_src_tab_parent_c__tab_async_busy
    n_src_tab_parent_c__tab_anchor_query --> n_src_tab_parent_c__tab_anchor_query_ex
    n_src_tab_parent_c__tab_anchor_query_ex --> n_src_tab_parent_c__tab_anchor_free
    n_src_tab_parent_c__tab_anchor_query_ex --> n_src_tab_parent_c__tab_write_full
    n_src_tab_parent_c__tab_load_full -.-> n_include_gpu_proc_h__gpu_client_reset
    n_src_tab_parent_c__tab_load_full -.-> n_src_req_meta_c__rqm_rp_from_html
    n_src_tab_parent_c__tab_load_full -.-> n_src_tab_c__io_failure
    n_src_tab_parent_c__tab_load_full -.-> n_src_tab_internal_h__read_console
    n_src_tab_parent_c__tab_load_full -.-> n_src_tab_internal_h__read_field
    n_src_tab_parent_c__tab_load_full -.-> n_src_tab_internal_h__read_view
    n_src_tab_parent_c__tab_load_full -.-> n_src_tab_internal_h__tab_read_full
    n_src_tab_parent_c__tab_load_full -.-> n_src_tab_internal_h__tab_refresh_alive
    n_src_tab_parent_c__tab_eval -.-> n_src_tab_c__io_failure
    n_src_tab_parent_c__tab_eval -.-> n_src_tab_c__send_request
    n_src_tab_parent_c__tab_eval -.-> n_src_tab_internal_h__read_console
    n_src_tab_parent_c__tab_eval -.-> n_src_tab_internal_h__read_field
    n_src_tab_parent_c__tab_eval -.-> n_src_tab_internal_h__tab_read_full
```

## Functions

<a id="tab_load"></a>

### `tab_load`

`function` | [src/tab_parent.c:483](../../src/tab_parent.c#L483)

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

`function` | [src/tab_parent.c:487](../../src/tab_parent.c#L487)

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

`function` | [src/tab_parent.c:493](../../src/tab_parent.c#L493)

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

> **Inherited:** Documentation from [`tab_set_cancel`](#tab_set_cancel) (include/tab.h:581).

---

<a id="tab_load_ex"></a>

### `tab_load_ex`

`function` | [src/tab_parent.c:510](../../src/tab_parent.c#L510)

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

`function` | [src/tab_parent.c:514](../../src/tab_parent.c#L514)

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

*Calls:* [`gpu_client_reset`](include.gpu_proc.h.md#gpu_client_reset), [`rqm_rp_from_html`](src.req_meta.c.md#rqm_rp_from_html), [`io_failure`](src.tab.c.md#io_failure), [`read_console`](src.tab_internal.h.md#read_console), [`read_field`](src.tab_internal.h.md#read_field), [`read_view`](src.tab_internal.h.md#read_view), [`tab_read_full`](src.tab_internal.h.md#tab_read_full), [`tab_refresh_alive`](src.tab_internal.h.md#tab_refresh_alive), [`tab_write_full`](#tab_write_full)

*Called by:* [`ext_panel_open`](gui.bui_popup.c.md#ext_panel_open), [`pgl_run`](src.page_load.c.md#pgl_run), [`tab_load_ex`](#tab_load_ex)

---

<a id="tab_click"></a>

### `tab_click`

`function` | [src/tab_parent.c:740](../../src/tab_parent.c#L740)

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

`function` | [src/tab_parent.c:759](../../src/tab_parent.c#L759)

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

*Called by:* [`ext_panel_press`](gui.bui_popup.c.md#ext_panel_press), [`fh_window_click_at`](src.frame_host.c.md#fh_window_click_at), [`tab_click`](#tab_click)

---

<a id="tab_tick"></a>

### `tab_tick`

`function` | [src/tab_parent.c:764](../../src/tab_parent.c#L764)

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

*Called by:* [`ext_panel_step`](gui.bui_popup.c.md#ext_panel_step)

---

<a id="tab_submit"></a>

### `tab_submit`

`function` | [src/tab_parent.c:802](../../src/tab_parent.c#L802)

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

`function` | [src/tab_parent.c:850](../../src/tab_parent.c#L850)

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

`function` | [src/tab_parent.c:894](../../src/tab_parent.c#L894)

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

`function` | [src/tab_parent.c:904](../../src/tab_parent.c#L904)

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

`function` | [src/tab_parent.c:1047](../../src/tab_parent.c#L1047)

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

`function` | [src/tab_parent.c:1135](../../src/tab_parent.c#L1135)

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

`function` | [src/tab_parent.c:1142](../../src/tab_parent.c#L1142)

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

`function` | [src/tab_parent.c:1156](../../src/tab_parent.c#L1156)

```c
int tab_alive(const tab *t)
```

Nonzero while the worker process is believed alive.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tab_alive`](#tab_alive) (include/tab.h:574).

*Calls:* [`tab_refresh_alive`](src.tab_internal.h.md#tab_refresh_alive)

---

<a id="tab_child_pid"></a>

### `tab_child_pid`

`function` | [src/tab_parent.c:1162](../../src/tab_parent.c#L1162)

```c
pid_t tab_child_pid(const tab *t)
```

The worker's process id (for monitoring), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `pid_t`

> **Inherited:** Documentation from [`tab_child_pid`](#tab_child_pid) (include/tab.h:577).

---

<a id="tab_close"></a>

### `tab_close`

`function` | [src/tab_parent.c:1166](../../src/tab_parent.c#L1166)

```c
void tab_close(tab *t)
```

Terminates the worker and frees the handle.

Safe on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

> **Inherited:** Documentation from [`tab_close`](#tab_close) (include/tab.h:594).

*Calls:* [`close`](include.chrome_layout.h.md#close), [`gpu_client_free`](include.gpu_proc.h.md#gpu_client_free), [`tab_retire_batch`](src.tab_internal.h.md#tab_retire_batch)

*Called by:* [`tab_dispose`](#tab_dispose)

---

<a id="tab_dispose"></a>

### `tab_dispose`

`function` | [src/tab_parent.c:1191](../../src/tab_parent.c#L1191)

```c
void tab_dispose(tab *t)
```

tab_close without waiting: the worker is killed now, and whatever a background job still holds is joined and freed on another thread. t is gone for the caller.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

> **Inherited:** Documentation from [`tab_dispose`](#tab_dispose) (include/tab.h:590).

*Calls:* [`tab_close`](#tab_close)

---

<a id="tab_page_free"></a>

### `tab_page_free`

`function` | [src/tab_parent.c:1199](../../src/tab_parent.c#L1199)

```c
void tab_page_free(tab_page *p)
```

Idempotent releasers for the result structs.

Safe on NULL / zeroed structs.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `tab_page *` |  |  |

> **Inherited:** Documentation from [`tab_page_free`](#tab_page_free) (include/tab.h:597).

---

<a id="tab_eval_result_free"></a>

### `tab_eval_result_free`

`function` | [src/tab_parent.c:1235](../../src/tab_parent.c#L1235)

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

`function` | [src/tab_parent.c:1244](../../src/tab_parent.c#L1244)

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

`function` | [src/tab_parent.c:1261](../../src/tab_parent.c#L1261)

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

*Called by:* [`tab_anchor_query_ex`](#tab_anchor_query_ex), [`tab_load_full`](#tab_load_full)

---

<a id="tab_set_geometry"></a>

### `tab_set_geometry`

`function` | [src/tab_parent.c:1284](../../src/tab_parent.c#L1284)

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

`function` | [src/tab_parent.c:1370](../../src/tab_parent.c#L1370)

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

`function` | [src/tab_parent.c:1379](../../src/tab_parent.c#L1379)

```c
int tab_async_busy(const tab *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

*Called by:* [`tab_geometry_async`](#tab_geometry_async), [`tab_input_async`](#tab_input_async), [`tab_tick_async`](#tab_tick_async)

---

<a id="tab_async_done"></a>

### `tab_async_done`

`function` | [src/tab_parent.c:1383](../../src/tab_parent.c#L1383)

```c
int tab_async_done(const tab *t)
```

running, or finished and not yet claimed

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tab_async_done`](#tab_async_done) (include/tab.h:345).

---

<a id="tab_tick_async"></a>

### `tab_tick_async`

`function` | [src/tab_parent.c:1403](../../src/tab_parent.c#L1403)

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

`function` | [src/tab_parent.c:1413](../../src/tab_parent.c#L1413)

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

`function` | [src/tab_parent.c:1428](../../src/tab_parent.c#L1428)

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

`function` | [src/tab_parent.c:1443](../../src/tab_parent.c#L1443)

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

*Called by:* [`on_tab_async`](gui.bui_nav.c.md#on_tab_async)

---

<a id="tab_popstate"></a>

### `tab_popstate`

`function` | [src/tab_parent.c:1465](../../src/tab_parent.c#L1465)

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

`function` | [src/tab_parent.c:1491](../../src/tab_parent.c#L1491)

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

*Called by:* [`gui_ws_emit`](gui.bui_nav.c.md#gui_ws_emit), [`ext_panel_event`](gui.bui_popup.c.md#ext_panel_event), [`fh_window_event`](src.frame_host.c.md#fh_window_event)

---

<a id="tab_set_storage"></a>

### `tab_set_storage`

`function` | [src/tab_parent.c:1497](../../src/tab_parent.c#L1497)

```c
void tab_set_storage(tab *t, const char *blob, size_t len)
```

Seeds localStorage for the next load from the parent's in-memory store for the page origin (web_storage snapshot, copied).

Used only when the load is trusted (net granted); NULL/0 clears it. See spec/web_storage.md.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `blob` | `char *` |  |  |
| `len` | `size_t` |  |  |

> **Inherited:** Documentation from [`tab_set_storage`](#tab_set_storage) (include/tab.h:367).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="tab_anchor_free"></a>

### `tab_anchor_free`

`function` | [src/tab_parent.c:1510](../../src/tab_parent.c#L1510)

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

`function` | [src/tab_parent.c:1516](../../src/tab_parent.c#L1516)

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

`function` | [src/tab_parent.c:1521](../../src/tab_parent.c#L1521)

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
