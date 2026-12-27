# `src/tab_internal.h`

> Source: [src/tab_internal.h:1](../../src/tab_internal.h#L1) | language `h` | coverage 36.4% | [API index](../index.md)

## Contents

- **Structs:** [`tab_iobuf`](#tab_iobuf), [`css_text`](#css_text), [`child_state`](#child_state), [`net_reply`](#net_reply), [`tab`](#tab), [`tab_spawned`](#tab_spawned), [`tab_net_fn`](#tab_net_fn)
- **Type Aliases:** [`fd`](#fd), [`fn`](#fn)
- **Functions:** [`tab_wflush`](#tab_wflush), [`tab_write_full`](#tab_write_full), [`tab_read_full`](#tab_read_full), [`child_cq`](#child_cq), [`child_cq_geometry_changed`](#child_cq_geometry_changed), [`child_sheets`](#child_sheets), [`child_state_drawn`](#child_state_drawn), [`child_state_stale`](#child_state_stale), [`child_pointer_state`](#child_pointer_state), [`child_reset_page`](#child_reset_page), [`child_computed_style`](#child_computed_style), [`child_elements_at`](#child_elements_at), [`child_computed`](#child_computed), [`child_rect`](#child_rect), [`one`](#one), [`child_layout`](#child_layout), [`child_base`](#child_base), [`child_base_forget`](#child_base_forget), [`child_csp_metas`](#child_csp_metas), [`child_csp_install`](#child_csp_install), [`child_csp_styles`](#child_csp_styles), [`child_csp_style_attrs`](#child_csp_style_attrs), [`child_csp_script_ok`](#child_csp_script_ok), [`child_csp_request_ok`](#child_csp_request_ok), [`child_abs`](#child_abs), [`child_write_view`](#child_write_view), [`child_fetch`](#child_fetch), [`child_cookie`](#child_cookie), [`child_cookie_forget`](#child_cookie_forget), [`fd_write_io`](#fd_write_io), [`child_text`](#child_text), [`child_media_frames`](#child_media_frames), [`child_mse`](#child_mse), [`child_media_pcm`](#child_media_pcm), [`child_gl_exec`](#child_gl_exec), [`child_net_drain`](#child_net_drain), [`child_start_parser_async`](#child_start_parser_async), [`child_sri_ok`](#child_sri_ok), [`prof_now_ms`](#prof_now_ms), [`child_now_us`](#child_now_us), [`child_motion`](#child_motion), [`child_motion_free`](#child_motion_free), [`prof_on`](#prof_on), [`prof_lap`](#prof_lap), [`child_prepare_js`](#child_prepare_js), [`child_load`](#child_load), [`write_view`](#write_view), [`write_console`](#write_console), [`budget_remaining_ms`](#budget_remaining_ms), [`ctype_is_javascript`](#ctype_is_javascript), [`ctype_is_css`](#ctype_is_css), [`tab_url_resolve`](#tab_url_resolve), [`child_fetch_stylesheets`](#child_fetch_stylesheets), [`child_links_install`](#child_links_install), [`child_links_sync`](#child_links_sync), [`child_links_free`](#child_links_free), [`fetched`](#fetched), [`child_js_flush`](#child_js_flush), [`child_user_css`](#child_user_css), [`child_ext_decode`](#child_ext_decode), [`child_debug_attach`](#child_debug_attach), [`child_ext_run`](#child_ext_run), [`child_ext_inject`](#child_ext_inject), [`log_external_skip`](#log_external_skip), [`inject_video_into_view`](#inject_video_into_view), [`data_script`](#data_script), [`write_history`](#write_history), [`child_scroll_margins`](#child_scroll_margins), [`write_scroll`](#write_scroll), [`child_handle_load`](#child_handle_load), [`write_ws`](#write_ws), [`write_storage`](#write_storage), [`write_opens`](#write_opens), [`child_next_timer_ms`](#child_next_timer_ms), [`child_attach_canvases`](#child_attach_canvases), [`tab_worker_run`](#tab_worker_run), [`ignore_sigpipe`](#ignore_sigpipe), [`tab_refresh_alive`](#tab_refresh_alive), [`read_field`](#read_field), [`read_field_max`](#read_field_max), [`write_field`](#write_field), [`read_view`](#read_view), [`read_console`](#read_console), [`write_op`](#write_op), [`tab_retire_batch`](#tab_retire_batch), [`tab_subreq_permitted`](#tab_subreq_permitted), [`tab_write_reply`](#tab_write_reply), [`tab_fetch_with`](#tab_fetch_with), [`tab_fetch_one`](#tab_fetch_one), [`tab_read_subreq_fields`](#tab_read_subreq_fields), [`tab_op_budget_us`](#tab_op_budget_us), [`tab_serve_subreq`](#tab_serve_subreq), [`tab_net_fn_free`](#tab_net_fn_free), [`tab_batch_fill`](#tab_batch_fill)
- **Macros:** [`TAB_IOBUF_BYTES`](#tab_iobuf_bytes), [`TAB_SCREEN_W`](#tab_screen_w), [`TAB_WIRE_HEAD_N`](#tab_wire_head_n), [`TAB_WIRE_A_N`](#tab_wire_a_n), [`TAB_WIRE_B_N`](#tab_wire_b_n), [`TAB_WIRE_BOX_F_N`](#tab_wire_box_f_n), [`TAB_WIRE_GRID_N`](#tab_wire_grid_n), [`TAB_MAX_RUNS`](#tab_max_runs), [`PV_MAX_CONTAINERS_WIRE`](#pv_max_containers_wire), [`TAB_MAX_URL`](#tab_max_url), [`TAB_MAX_WS_MSG`](#tab_max_ws_msg), [`TAB_MAX_STORAGE`](#tab_max_storage), [`TAB_MAX_HIST_OPS`](#tab_max_hist_ops), [`TAB_MAX_HIST_BYTES`](#tab_max_hist_bytes), [`TAB_FRAME_OPENER_BIT`](#tab_frame_opener_bit), [`TAB_NET_FRAMES_BIT`](#tab_net_frames_bit), [`TAB_NET_INLINE_BIT`](#tab_net_inline_bit), [`TAB_NET_WEBGL_BIT`](#tab_net_webgl_bit), [`TAB_MAX_OPEN_BYTES`](#tab_max_open_bytes), [`TAB_MAX_GEOM_WORDS`](#tab_max_geom_words), [`TAB_MAX_ASYNC_PENDING`](#tab_max_async_pending), [`TAB_MAX_NET_ROUNDS`](#tab_max_net_rounds), [`TAB_ASYNC_THREADS`](#tab_async_threads), [`TAB_MAX_BATCH_BYTES`](#tab_max_batch_bytes), [`TAB_MAX_SUBREQ`](#tab_max_subreq), [`TAB_MAX_UPLOAD`](#tab_max_upload), [`TAB_MAX_SUBRESOURCE`](#tab_max_subresource), [`TAB_MAX_JS_JOBS`](#tab_max_js_jobs), [`TAB_MAX_EXTERN_CSS`](#tab_max_extern_css), [`TAB_MAX_USER_CSS`](#tab_max_user_css), [`TAB_CQ_REDERIVE_MAX`](#tab_cq_rederive_max), [`TAB_CANCEL_POLL_MS`](#tab_cancel_poll_ms), [`BASE_SCAN_MAX`](#base_scan_max)
- **Variables:** [`tl_rbuf`](#tl_rbuf), [`tl_wbuf`](#tl_wbuf)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class fd
    <<type_alias>> fd
    class tab_iobuf
    <<struct>> tab_iobuf
    class css_text
    <<struct>> css_text
    class child_state
    <<struct>> child_state
    child_state : unchanged()
    class net_reply
    <<struct>> net_reply
    class net_reply_status
    <<type_alias>> net_reply_status
    class tab
    <<struct>> tab
    tab : load()
    class tab_spawned
    <<struct>> tab_spawned
    class fn
    <<type_alias>> fn
    class tab_net_fn
    <<struct>> tab_net_fn
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_internal_h__TAB_MAX_URL(["TAB_MAX_URL"])
    n_include_tab_h__view["tab.view"]
    n_src_tab_internal_h__TAB_MAX_GEOM_WORDS(["TAB_MAX_GEOM_WORDS"])
    n_src_net_guard_c__decides["net_guard.decides"]
    n_src_tab_internal_h__child_state_unchanged(["child_state.unchanged"])
    n_include_js_dom_h__getComputedStyle["js_dom.getComputedStyle"]
    n_src_tab_internal_h__TAB_MAX_URL -.-> n_include_tab_h__view
    n_src_tab_internal_h__TAB_MAX_GEOM_WORDS -.-> n_src_net_guard_c__decides
    n_src_tab_internal_h__child_state_unchanged -.-> n_include_js_dom_h__getComputedStyle
```

## Structs

<a id="tab_iobuf"></a>

### `tab_iobuf`

`struct` | [src/tab_internal.h:82](../../src/tab_internal.h#L82)

```c
typedef struct tab_iobuf
```

Batched pipe I/O for the view codec. write_view/read_view move one int32 block and one length-prefixed string at a time: ~46 000 read(2) and as many write(2) calls for a single Wikipedia page, each a context switch for 4-64 bytes.

Inside those two functions the traffic goes through a per-THREAD 64 KiB buffer instead (no state is shared: the async tick thread and the caller each have their own). The byte stream is unchanged. Writes are flushed before write_view returns. A read buffer may hold the bytes that follow the view in the same reply: they stay in it and the next read on that fd consumes them first, so no byte is ever lost; the protocol is request/response lockstep, so nothing beyond the reply can be in the pipe.  define TAB_IOBUF_BYTES (64u * 1024u)

---

<a id="css_text"></a>

### `css_text`

`struct` | [src/tab_internal.h:211](../../src/tab_internal.h#L211)

```c
typedef struct css_text
```

A growable CSS text bounded by TAB_MAX_EXTERN_CSS (a protocol-level cap, so a realloc'd buffer is enough). put fails WHOLE when the text would not fit.

---

<a id="child_state"></a>

### `child_state`

`struct` | [src/tab_internal.h:217](../../src/tab_internal.h#L217)

```c
typedef struct child_state
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`unchanged`](#child_state-unchanged) | method |  |

<a id="child_state-unchanged"></a>

#### `child_state.unchanged`

`method` | [src/tab_internal.h:291](../../src/tab_internal.h#L291)

```c
* is unchanged (spec/sheet_cache.md);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/sheet_cache.` |  |  |

**Returns:** `* is`

*Calls:* [`getComputedStyle`](include.js_dom.h.md#getcomputedstyle)

---

<a id="net_reply"></a>

### `net_reply`

`struct` | [src/tab_internal.h:341](../../src/tab_internal.h#L341)

```c
typedef struct net_reply
```

jd_fetch_fn: the confined worker has NO network (CLONE_NEWNET + seccomp).

An XHR/fetch from page script is proxied to the TRUSTED parent over the existing pipes: write a TAG_SUBREQ frame, block for the parent's reply. The parent re-applies the FULL network policy (host blocklist/tracker filter, realm routing, TLS-PQ) before fetching, so a compromised worker still cannot reach a blocked host. Refused/over-budget/IO-error => non-zero (XHR completes with status 0). Only callable inside a page-load script window (net_active) so it never desyncs the OP_EVAL/OP_DECODE_IMAGE response paths.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`status`](#net_reply-status) | type_alias | jd_fetch_fn: the confined worker has NO network (CLONE_NEWNET + seccomp). |

<a id="net_reply-status"></a>

#### `net_reply.status`

`type_alias` | [src/tab_internal.h:341](../../src/tab_internal.h#L341)

```c
typedef struct net_reply { int32_t status;
```

jd_fetch_fn: the confined worker has NO network (CLONE_NEWNET + seccomp).

An XHR/fetch from page script is proxied to the TRUSTED parent over the existing pipes: write a TAG_SUBREQ frame, block for the parent's reply. The parent re-applies the FULL network policy (host blocklist/tracker filter, realm routing, TLS-PQ) before fetching, so a compromised worker still cannot reach a blocked host. Refused/over-budget/IO-error => non-zero (XHR completes with status 0). Only callable inside a page-load script window (net_active) so it never desyncs the OP_EVAL/OP_DECODE_IMAGE response paths.

---

<a id="tab"></a>

### `tab`

`struct` | [src/tab_internal.h:353](../../src/tab_internal.h#L353)

```c
struct tab
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`load`](#tab-load) | method |  |

<a id="tab-load"></a>

#### `tab.load`

`method` | [src/tab_internal.h:361](../../src/tab_internal.h#L361)

```c
* subresource requests this load (set per page: host in allow.conf AND js.conf);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `conf` | `set per page: host in allow.conf AND js.` |  |  |

**Returns:** `* subresource requests this`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="tab_spawned"></a>

### `tab_spawned`

`struct` | [src/tab_internal.h:445](../../src/tab_internal.h#L445)

```c
typedef struct
```

An idle worker waiting for the next tab_open (spec/tab.md "Worker de repuesto").

---

<a id="tab_net_fn"></a>

### `tab_net_fn`

`struct` | [src/tab_internal.h:454](../../src/tab_internal.h#L454)

```c
typedef struct tab_net_fn { tab_fetch_fn fn; void *ctx; void (*free_ctx)(void *); } tab_net_fn;
```

The stable fetcher a batch owns (tab_set_async_fetcher): its requests may outlive the tab.

---

## Type Aliases

<a id="fd"></a>

### `fd`

`type_alias` | [src/tab_internal.h:82](../../src/tab_internal.h#L82)

```c
typedef struct tab_iobuf { int fd;
```

Batched pipe I/O for the view codec. write_view/read_view move one int32 block and one length-prefixed string at a time: ~46 000 read(2) and as many write(2) calls for a single Wikipedia page, each a context switch for 4-64 bytes.

Inside those two functions the traffic goes through a per-THREAD 64 KiB buffer instead (no state is shared: the async tick thread and the caller each have their own). The byte stream is unchanged. Writes are flushed before write_view returns. A read buffer may hold the bytes that follow the view in the same reply: they stay in it and the next read on that fd consumes them first, so no byte is ever lost; the protocol is request/response lockstep, so nothing beyond the reply can be in the pipe.  define TAB_IOBUF_BYTES (64u * 1024u)

---

<a id="fn"></a>

### `fn`

`type_alias` | [src/tab_internal.h:454](../../src/tab_internal.h#L454)

```c
typedef struct tab_net_fn { tab_fetch_fn fn;
```

The stable fetcher a batch owns (tab_set_async_fetcher): its requests may outlive the tab.

---

## Functions

<a id="tab_wflush"></a>

### `tab_wflush`

`function` | [src/tab_internal.h:463](../../src/tab_internal.h#L463)

```c
int tab_wflush(void);
```

**Returns:** `int`

*Called by:* [`write_view`](src.tab_view_out.c.md#write_view)

---

<a id="tab_write_full"></a>

### `tab_write_full`

`function` | [src/tab_internal.h:464](../../src/tab_internal.h#L464)

```c
int tab_write_full(int fd, const void *buf, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `buf` | `void *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`FB_MAX_FILE_BYTES`](src.tab_child.c.md#fb_max_file_bytes), [`child_cookie`](src.tab_child.c.md#child_cookie), [`child_mse`](src.tab_child.c.md#child_mse), [`child_net_drain`](src.tab_child.c.md#child_net_drain), [`child_text`](src.tab_child.c.md#child_text), [`fd_write_io`](src.tab_child.c.md#fd_write_io), [`child_csp_metas`](src.tab_child_csp.c.md#child_csp_metas), [`_GNU_SOURCE`](src.tab_view_out.c.md#_gnu_source)

---

<a id="tab_read_full"></a>

### `tab_read_full`

`function` | [src/tab_internal.h:465](../../src/tab_internal.h#L465)

```c
int tab_read_full(int fd, void *buf, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `buf` | `void *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`read_console`](src.tab.c.md#read_console), [`child_cookie`](src.tab_child.c.md#child_cookie), [`child_net_drain`](src.tab_child.c.md#child_net_drain), [`child_text`](src.tab_child.c.md#child_text), [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run), [`tab_anchor_query_ex`](src.tab_parent.c.md#tab_anchor_query_ex), [`tab_eval`](src.tab_parent.c.md#tab_eval), [`tab_load_full`](src.tab_parent.c.md#tab_load_full)

---

<a id="child_cq"></a>

### `child_cq`

`function` | [src/tab_internal.h:467](../../src/tab_internal.h#L467)

```c
pv_cq_src *child_cq(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `pv_cq_src *`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load), [`child_layout`](src.tab_child_layout.c.md#child_layout)

---

<a id="child_cq_geometry_changed"></a>

### `child_cq_geometry_changed`

`function` | [src/tab_internal.h:468](../../src/tab_internal.h#L468)

```c
void child_cq_geometry_changed(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

---

<a id="child_sheets"></a>

### `child_sheets`

`function` | [src/tab_internal.h:469](../../src/tab_internal.h#L469)

```c
shc_cache *child_sheets(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `shc_cache *`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load), [`child_layout`](src.tab_child_layout.c.md#child_layout)

---

<a id="child_state_drawn"></a>

### `child_state_drawn`

`function` | [src/tab_internal.h:471](../../src/tab_internal.h#L471)

```c
void child_state_drawn(child_state *cs, double ms);
```

A view was just derived with the current dynamic state, taking ms.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `ms` | `double` |  |  |

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_state_stale"></a>

### `child_state_stale`

`function` | [src/tab_internal.h:473](../../src/tab_internal.h#L473)

```c
int child_state_stale(child_state *cs);
```

The dynamic state moved since, in a way the page's rules can show.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `int`

---

<a id="child_pointer_state"></a>

### `child_pointer_state`

`function` | [src/tab_internal.h:475](../../src/tab_internal.h#L475)

```c
void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last);
```

A mouse operation's effect on :hover/:active. last: the pointer left the page (no over follows).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `events` | `char *` |  |  |
| `node` | `dom_node_id` |  |  |
| `last` | `int` |  |  |

---

<a id="child_reset_page"></a>

### `child_reset_page`

`function` | [src/tab_internal.h:476](../../src/tab_internal.h#L476)

```c
void child_reset_page(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

*Called by:* [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run), [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_computed_style"></a>

### `child_computed_style`

`function` | [src/tab_internal.h:477](../../src/tab_internal.h#L477)

```c
int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited, int *item);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `h` | `dom_node_id` |  |  |
| `st` | `css_style *` |  |  |
| `font_px` | `double *` |  |  |
| `inherited` | `int *` |  |  |
| `item` | `int *` |  |  |

**Returns:** `int`

---

<a id="child_elements_at"></a>

### `child_elements_at`

`function` | [src/tab_internal.h:479](../../src/tab_internal.h#L479)

```c
int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `out` | `dom_node_id *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="child_computed"></a>

### `child_computed`

`function` | [src/tab_internal.h:480](../../src/tab_internal.h#L480)

```c
int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);
```

jd_point_fn

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `h` | `dom_node_id` |  |  |
| `prop` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="child_rect"></a>

### `child_rect`

`function` | [src/tab_internal.h:481](../../src/tab_internal.h#L481)

```c
int child_rect(void *ctx, dom_node_id h, jg_rect *out, int client[2]);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `h` | `dom_node_id` |  |  |
| `out` | `jg_rect *` |  |  |
| `client` | `int [2]` |  |  |

**Returns:** `int`

*Called by:* [`SETTLE_REACH`](src.tab_child_point.c.md#settle_reach)

---

<a id="one"></a>

### `one`

`function` | [src/tab_internal.h:483](../../src/tab_internal.h#L483)

```c
* script about to measure gets one (jd_layout_fn). */ int child_install_geometry(child_state *cs, const int32_t *words, size_t n);
```

**Returns:** `* script about to measure gets`

---

<a id="child_layout"></a>

### `child_layout`

`function` | [src/tab_internal.h:485](../../src/tab_internal.h#L485)

```c
void child_layout(void *ctx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |

---

<a id="child_base"></a>

### `child_base`

`function` `const` | [src/tab_internal.h:489](../../src/tab_internal.h#L489)

```c
const char *child_base(child_state *cs);
```

tab_child_base.c: the document base URL (HTML 2.4.3), and what leaves the worker made absolute with it. * child_abs returns url itself when it has a scheme or does not resolve. define BASE_SCAN_MAX 8

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `char *`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_base_forget"></a>

### `child_base_forget`

`function` | [src/tab_internal.h:490](../../src/tab_internal.h#L490)

```c
void child_base_forget(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

*Called by:* [`child_reset_page`](src.tab_child.c.md#child_reset_page), [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_csp_metas"></a>

### `child_csp_metas`

`function` | [src/tab_internal.h:493](../../src/tab_internal.h#L493)

```c
int child_csp_metas(child_state *cs);
```

tab_child_csp.c: adds the document's <meta> policies to cs->csp (-1: no memory), gives the page's script its own share, and judges a script of the source and a subrequest.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_csp_install"></a>

### `child_csp_install`

`function` | [src/tab_internal.h:494](../../src/tab_internal.h#L494)

```c
int child_csp_install(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_csp_styles"></a>

### `child_csp_styles`

`function` | [src/tab_internal.h:497](../../src/tab_internal.h#L497)

```c
int child_csp_styles(child_state *cs);
```

What the policies refuse of the document's own style: a <style> stops counting, now or when a script writes it; a style="" of the source goes away.

Without memory the page keeps none of it (-1).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Called by:* [`child_links_sync`](src.tab_child_css.c.md#child_links_sync), [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_csp_style_attrs"></a>

### `child_csp_style_attrs`

`function` | [src/tab_internal.h:498](../../src/tab_internal.h#L498)

```c
int child_csp_style_attrs(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_csp_script_ok"></a>

### `child_csp_script_ok`

`function` | [src/tab_internal.h:499](../../src/tab_internal.h#L499)

```c
int child_csp_script_ok(child_state *cs, const hp_script *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `s` | `hp_script *` |  |  |

**Returns:** `int`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_csp_request_ok"></a>

### `child_csp_request_ok`

`function` | [src/tab_internal.h:500](../../src/tab_internal.h#L500)

```c
int child_csp_request_ok(child_state *cs, const char *url, const rqm_ask *ask);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `url` | `char *` |  |  |
| `ask` | `rqm_ask *` |  |  |

**Returns:** `int`

---

<a id="child_abs"></a>

### `child_abs`

`function` `const` | [src/tab_internal.h:501](../../src/tab_internal.h#L501)

```c
const char *child_abs(child_state *cs, const char *url, char *out, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `char *`

*Called by:* [`child_csp_script_ok`](src.tab_child_csp.c.md#child_csp_script_ok)

---

<a id="child_write_view"></a>

### `child_write_view`

`function` | [src/tab_internal.h:502](../../src/tab_internal.h#L502)

```c
int child_write_view(int wfd, child_state *cs, pv_view *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `cs` | `child_state *` |  |  |
| `v` | `pv_view *` |  |  |

**Returns:** `int`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_fetch"></a>

### `child_fetch`

`function` | [src/tab_internal.h:503](../../src/tab_internal.h#L503)

```c
int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char *req_headers, int *out_status, char **out_body, size_t *out_body_len, char **out_ctype, char **out_headers)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `method` | `char *` |  |  |
| `url` | `char *` |  |  |
| `body` | `char *` |  |  |
| `body_len` | `size_t` |  |  |
| `req_headers` | `char *` |  |  |
| `out_status` | `int *` |  |  |
| `out_body` | `char **` |  |  |
| `out_body_len` | `size_t *` |  |  |
| `out_ctype` | `char **` |  |  |
| `out_headers` | `char **` |  |  |

**Returns:** `int`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_cookie"></a>

### `child_cookie`

`function` `const` | [src/tab_internal.h:507](../../src/tab_internal.h#L507)

```c
const char *child_cookie(void *vctx, const char *set);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `set` | `char *` |  |  |

**Returns:** `char *`

---

<a id="child_cookie_forget"></a>

### `child_cookie_forget`

`function` | [src/tab_internal.h:508](../../src/tab_internal.h#L508)

```c
void child_cookie_forget(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

*Called by:* [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run)

---

<a id="fd_write_io"></a>

### `fd_write_io`

`function` | [src/tab_internal.h:509](../../src/tab_internal.h#L509)

```c
int fd_write_io(void *c, void *buf, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `void *` |  |  |
| `buf` | `void *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

---

<a id="child_text"></a>

### `child_text`

`function` | [src/tab_internal.h:510](../../src/tab_internal.h#L510)

```c
int child_text(void *vctx, const cvt_req *q, const char *family, const char *text, cvt_metrics *m, float **path);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `q` | `cvt_req *` |  |  |
| `family` | `char *` |  |  |
| `text` | `char *` |  |  |
| `m` | `cvt_metrics *` |  |  |
| `path` | `float **` |  |  |

**Returns:** `int`

---

<a id="child_media_frames"></a>

### `child_media_frames`

`function` | [src/tab_internal.h:511](../../src/tab_internal.h#L511)

```c
int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `bytes` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `mf_set *` |  |  |

**Returns:** `int`

---

<a id="child_mse"></a>

### `child_mse`

`function` | [src/tab_internal.h:512](../../src/tab_internal.h#L512)

```c
int child_mse(void *vctx, const mw_req *q, mw_rep *rep);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `q` | `mw_req *` |  |  |
| `rep` | `mw_rep *` |  |  |

**Returns:** `int`

---

<a id="child_media_pcm"></a>

### `child_media_pcm`

`function` | [src/tab_internal.h:513](../../src/tab_internal.h#L513)

```c
int child_media_pcm(void *vctx, const uint8_t *bytes, size_t len, mpc_set *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `bytes` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `mpc_set *` |  |  |

**Returns:** `int`

---

<a id="child_gl_exec"></a>

### `child_gl_exec`

`function` | [src/tab_internal.h:514](../../src/tab_internal.h#L514)

```c
int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `stream` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `reply` | `uint8_t **` |  |  |
| `rlen` | `size_t *` |  |  |

**Returns:** `int`

---

<a id="child_net_drain"></a>

### `child_net_drain`

`function` | [src/tab_internal.h:515](../../src/tab_internal.h#L515)

```c
void child_net_drain(child_state *cs, int settle_ms);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `settle_ms` | `int` |  |  |

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_start_parser_async"></a>

### `child_start_parser_async`

`function` | [src/tab_internal.h:516](../../src/tab_internal.h#L516)

```c
int child_start_parser_async(child_state *cs, const char *src, const char *integrity);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `src` | `char *` |  |  |
| `integrity` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_sri_ok"></a>

### `child_sri_ok`

`function` | [src/tab_internal.h:518](../../src/tab_internal.h#L518)

```c
int child_sri_ok(child_state *cs, const char *integrity, const char *body, size_t len, const char *url);
```

Whether bytes that arrived are the ones integrity names (spec/sri.md); a refusal is logged.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `integrity` | `char *` |  |  |
| `body` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `url` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="prof_now_ms"></a>

### `prof_now_ms`

`function` | [src/tab_internal.h:519](../../src/tab_internal.h#L519)

```c
double prof_now_ms(void);
```

**Returns:** `double`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load), [`child_layout`](src.tab_child_layout.c.md#child_layout), [`child_motion`](src.tab_child_motion.c.md#child_motion)

---

<a id="child_now_us"></a>

### `child_now_us`

`function` | [src/tab_internal.h:520](../../src/tab_internal.h#L520)

```c
uint64_t child_now_us(void);
```

**Returns:** `uint64_t`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_motion"></a>

### `child_motion`

`function` | [src/tab_internal.h:522](../../src/tab_internal.h#L522)

```c
void child_motion(child_state *cs, const pv_view *v);
```

The view just derived starts or stops animations: their events (spec/motion.md 5).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `v` | `pv_view *` |  |  |

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_motion_free"></a>

### `child_motion_free`

`function` | [src/tab_internal.h:523](../../src/tab_internal.h#L523)

```c
void child_motion_free(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

*Called by:* [`child_reset_page`](src.tab_child.c.md#child_reset_page)

---

<a id="prof_on"></a>

### `prof_on`

`function` | [src/tab_internal.h:524](../../src/tab_internal.h#L524)

```c
int prof_on(void);
```

**Returns:** `int`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="prof_lap"></a>

### `prof_lap`

`function` | [src/tab_internal.h:525](../../src/tab_internal.h#L525)

```c
void prof_lap(const char *what, double *t0);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `what` | `char *` |  |  |
| `t0` | `double *` |  |  |

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_prepare_js"></a>

### `child_prepare_js`

`function` | [src/tab_internal.h:526](../../src/tab_internal.h#L526)

```c
void child_prepare_js(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

*Called by:* [`run_js`](src.tab_child.c.md#run_js), [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run)

---

<a id="child_load"></a>

### `child_load`

`function` | [src/tab_internal.h:527](../../src/tab_internal.h#L527)

```c
int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `html` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `run_js` | `int` |  |  |
| `net_allowed` | `int` |  |  |
| `page_url` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="write_view"></a>

### `write_view`

`function` | [src/tab_internal.h:529](../../src/tab_internal.h#L529)

```c
int write_view(int wfd, const pv_view *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `v` | `pv_view *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_view_wire.c.md#llvmfuzzertestoneinput), [`child_write_view`](src.tab_child_base.c.md#child_write_view)

---

<a id="write_console"></a>

### `write_console`

`function` | [src/tab_internal.h:530](../../src/tab_internal.h#L530)

```c
int write_console(int wfd, const fb_buffer *log);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `log` | `fb_buffer *` |  |  |

**Returns:** `int`

*Called by:* [`FB_MAX_FILE_BYTES`](src.tab_child.c.md#fb_max_file_bytes), [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="budget_remaining_ms"></a>

### `budget_remaining_ms`

`function` | [src/tab_internal.h:531](../../src/tab_internal.h#L531)

```c
uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `start` | `struct timespec *` |  |  |
| `budget_ms` | `uint64_t` |  |  |

**Returns:** `uint64_t`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="ctype_is_javascript"></a>

### `ctype_is_javascript`

`function` | [src/tab_internal.h:532](../../src/tab_internal.h#L532)

```c
int ctype_is_javascript(const char *ctype);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctype` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="ctype_is_css"></a>

### `ctype_is_css`

`function` | [src/tab_internal.h:533](../../src/tab_internal.h#L533)

```c
int ctype_is_css(const char *ctype);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctype` | `char *` |  |  |

**Returns:** `int`

---

<a id="tab_url_resolve"></a>

### `tab_url_resolve`

`function` | [src/tab_internal.h:536](../../src/tab_internal.h#L536)

```c
int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);
```

Plain URL resolution of ref against base (https, or a local file confined to its document's directory). ctx is unused: the signature is the module loader's and the import map's.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `base` | `char *` |  |  |
| `ref` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`child_abs`](src.tab_child_base.c.md#child_abs), [`child_base`](src.tab_child_base.c.md#child_base)

---

<a id="child_fetch_stylesheets"></a>

### `child_fetch_stylesheets`

`function` | [src/tab_internal.h:537](../../src/tab_internal.h#L537)

```c
void child_fetch_stylesheets(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

*Called by:* [`window`](src.tab_child_css.c.md#window), [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_links_install"></a>

### `child_links_install`

`function` | [src/tab_internal.h:538](../../src/tab_internal.h#L538)

```c
int child_links_install(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_links_sync"></a>

### `child_links_sync`

`function` | [src/tab_internal.h:539](../../src/tab_internal.h#L539)

```c
void child_links_sync(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

*Called by:* [`child_net_drain`](src.tab_child.c.md#child_net_drain)

---

<a id="child_links_free"></a>

### `child_links_free`

`function` | [src/tab_internal.h:540](../../src/tab_internal.h#L540)

```c
void child_links_free(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

*Called by:* [`child_reset_page`](src.tab_child.c.md#child_reset_page)

---

<a id="fetched"></a>

### `fetched`

`function` | [src/tab_internal.h:543](../../src/tab_internal.h#L543)

```c
* load whose author sheets are not fetched (with them, every links compose includes it). */ void child_ext_css_compose(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `them` | `with` |  |  |
| `it` | `every links compose includes` |  |  |

**Returns:** `* load whose author sheets are not`

*Called by:* [`thread`](src.frame_host.c.md#thread)

---

<a id="child_js_flush"></a>

### `child_js_flush`

`function` | [src/tab_internal.h:547](../../src/tab_internal.h#L547)

```c
void child_js_flush(child_state *cs);
```

Flushes custom elements and shadow scoping, then takes the page's adopted sheets: a change recomposes the sheet text and marks the page for repaint.

Call before deriving a view.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_user_css"></a>

### `child_user_css`

`function` | [src/tab_internal.h:550](../../src/tab_internal.h#L550)

```c
void child_user_css(child_state *cs, const char *code, size_t n, int remove);
```

An extension's user-origin CSS from the parent ("e\t0\t{"css":2,...}"): kept for this page and composed.

Returns 1 when data was such a message (taken or refused), 0 otherwise.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `code` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `remove` | `int` |  |  |

*Called by:* [`child_ext_inject`](src.tab_child_js.c.md#child_ext_inject)

---

<a id="child_ext_decode"></a>

### `child_ext_decode`

`function` | [src/tab_internal.h:554](../../src/tab_internal.h#L554)

```c
wx_item *child_ext_decode(child_state *cs, size_t *n);
```

Decodes this load's bundle and keeps its sheets in cs->ext_css.

Returns the items (pointing into cs->ext; caller frees the array) or NULL, with *n their count.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `n` | `size_t *` |  |  |

**Returns:** `wx_item *`

---

<a id="child_debug_attach"></a>

### `child_debug_attach`

`function` | [src/tab_internal.h:555](../../src/tab_internal.h#L555)

```c
void child_debug_attach(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_ext_run"></a>

### `child_ext_run`

`function` | [src/tab_internal.h:558](../../src/tab_internal.h#L558)

```c
void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);
```

Runs the extensions' content scripts of phase at (spec/webext.md section 6).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `it` | `wx_item *` |  |  |
| `n` | `size_t` |  |  |
| `at` | `wx_run_at` |  |  |

---

<a id="child_ext_inject"></a>

### `child_ext_inject`

`function` | [src/tab_internal.h:560](../../src/tab_internal.h#L560)

```c
void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len);
```

One "i" message of the parent (spec/ext_inject.md): the grant to run ext here, and the injection.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

*Called by:* [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run)

---

<a id="log_external_skip"></a>

### `log_external_skip`

`function` | [src/tab_internal.h:561](../../src/tab_internal.h#L561)

```c
void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `log` | `fb_buffer *` |  |  |
| `kind` | `char *` |  |  |
| `why` | `char *` |  |  |
| `src` | `char *` |  |  |

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="inject_video_into_view"></a>

### `inject_video_into_view`

`function` | [src/tab_internal.h:563](../../src/tab_internal.h#L563)

```c
void inject_video_into_view(child_state *cs, pv_view **vp);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `vp` | `pv_view **` |  |  |

*Called by:* [`run`](src.tab_child.c.md#run), [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="data_script"></a>

### `data_script`

`function` | [src/tab_internal.h:564](../../src/tab_internal.h#L564)

```c
char *data_script(const char *url, size_t *len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="write_history"></a>

### `write_history`

`function` | [src/tab_internal.h:565](../../src/tab_internal.h#L565)

```c
int write_history(int wfd, child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `cs` | `child_state *` |  |  |

**Returns:** `int`

---

<a id="child_scroll_margins"></a>

### `child_scroll_margins`

`function` | [src/tab_internal.h:566](../../src/tab_internal.h#L566)

```c
void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `h` | `dom_node_id` |  |  |
| `top` | `double *` |  |  |
| `bottom` | `double *` |  |  |

*Called by:* [`navigation`](src.tab_child_ev.c.md#navigation), [`write_scroll`](src.tab_child_js.c.md#write_scroll)

---

<a id="write_scroll"></a>

### `write_scroll`

`function` | [src/tab_internal.h:567](../../src/tab_internal.h#L567)

```c
int write_scroll(int wfd, child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `cs` | `child_state *` |  |  |

**Returns:** `int`

---

<a id="child_handle_load"></a>

### `child_handle_load`

`function` | [src/tab_internal.h:568](../../src/tab_internal.h#L568)

```c
void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int prefers_dark, int css, int viewport_w, const char *page_url, const tab_stored *storage)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `cs` | `child_state *` |  |  |
| `html` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `run_js` | `int` |  |  |
| `net` | `int` |  |  |
| `reader` | `int` |  |  |
| `prefers_dark` | `int` |  |  |
| `css` | `int` |  |  |
| `viewport_w` | `int` |  |  |
| `page_url` | `char *` |  |  |
| `storage` | `tab_stored *` |  |  |

*Called by:* [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run)

---

<a id="write_ws"></a>

### `write_ws`

`function` | [src/tab_internal.h:572](../../src/tab_internal.h#L572)

```c
int write_ws(int wfd, child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="write_storage"></a>

### `write_storage`

`function` | [src/tab_internal.h:573](../../src/tab_internal.h#L573)

```c
int write_storage(int wfd, child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="write_opens"></a>

### `write_opens`

`function` | [src/tab_internal.h:574](../../src/tab_internal.h#L574)

```c
int write_opens(int wfd, child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_next_timer_ms"></a>

### `child_next_timer_ms`

`function` | [src/tab_internal.h:575](../../src/tab_internal.h#L575)

```c
int32_t child_next_timer_ms(child_state *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `int32_t`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="child_attach_canvases"></a>

### `child_attach_canvases`

`function` | [src/tab_internal.h:576](../../src/tab_internal.h#L576)

```c
void child_attach_canvases(js_context *js, pv_view *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `js` | `js_context *` |  |  |
| `v` | `pv_view *` |  |  |

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="tab_worker_run"></a>

### `tab_worker_run`

`function` | [src/tab_internal.h:577](../../src/tab_internal.h#L577)

```c
void tab_worker_run(int rfd, int wfd);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rfd` | `int` |  |  |
| `wfd` | `int` |  |  |

*Called by:* [`tab_worker_dispatch`](src.tab.c.md#tab_worker_dispatch)

---

<a id="ignore_sigpipe"></a>

### `ignore_sigpipe`

`function` | [src/tab_internal.h:578](../../src/tab_internal.h#L578)

```c
void ignore_sigpipe(void);
```

*Called by:* [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run)

---

<a id="tab_refresh_alive"></a>

### `tab_refresh_alive`

`function` | [src/tab_internal.h:579](../../src/tab_internal.h#L579)

```c
void tab_refresh_alive(tab *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

*Called by:* [`tab_alive`](src.tab_parent.c.md#tab_alive), [`tab_anchor_query_ex`](src.tab_parent.c.md#tab_anchor_query_ex), [`tab_eval`](src.tab_parent.c.md#tab_eval), [`tab_geometry_async`](src.tab_parent.c.md#tab_geometry_async), [`tab_input_async`](src.tab_parent.c.md#tab_input_async), [`tab_load_full`](src.tab_parent.c.md#tab_load_full), [`tab_resize`](src.tab_parent.c.md#tab_resize), [`tab_set_breaks`](src.tab_parent.c.md#tab_set_breaks), [`tab_tick_async`](src.tab_parent.c.md#tab_tick_async)

---

<a id="read_field"></a>

### `read_field`

`function` | [src/tab_internal.h:580](../../src/tab_internal.h#L580)

```c
int read_field(int fd, char **out, size_t *out_len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `out` | `char **` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `int`

*Called by:* [`tab_read_subreq_fields`](src.tab.c.md#tab_read_subreq_fields), [`tab_eval`](src.tab_parent.c.md#tab_eval), [`tab_load_full`](src.tab_parent.c.md#tab_load_full)

---

<a id="read_field_max"></a>

### `read_field_max`

`function` | [src/tab_internal.h:581](../../src/tab_internal.h#L581)

```c
int read_field_max(int fd, char **out, size_t *out_len, size_t max);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `out` | `char **` |  |  |
| `out_len` | `size_t *` |  |  |
| `max` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`tab_read_subreq_fields`](src.tab.c.md#tab_read_subreq_fields)

---

<a id="write_field"></a>

### `write_field`

`function` | [src/tab_internal.h:582](../../src/tab_internal.h#L582)

```c
int write_field(int fd, const char *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `s` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`_GNU_SOURCE`](src.tab_view_out.c.md#_gnu_source)

---

<a id="read_view"></a>

### `read_view`

`function` | [src/tab_internal.h:583](../../src/tab_internal.h#L583)

```c
int read_view(int fd, pv_view **out);
```

its mirror; NULL travels as ""

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `out` | `pv_view **` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_view_wire.c.md#llvmfuzzertestoneinput), [`tab_load_full`](src.tab_parent.c.md#tab_load_full)

---

<a id="read_console"></a>

### `read_console`

`function` | [src/tab_internal.h:584](../../src/tab_internal.h#L584)

```c
int read_console(int fd, fb_buffer *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `out` | `fb_buffer *` |  |  |

**Returns:** `int`

*Called by:* [`tab_eval`](src.tab_parent.c.md#tab_eval), [`tab_load_full`](src.tab_parent.c.md#tab_load_full)

---

<a id="write_op"></a>

### `write_op`

`function` | [src/tab_internal.h:585](../../src/tab_internal.h#L585)

```c
int write_op(tab *t, uint8_t op);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `op` | `uint8_t` |  |  |

**Returns:** `int`

---

<a id="tab_retire_batch"></a>

### `tab_retire_batch`

`function` | [src/tab_internal.h:588](../../src/tab_internal.h#L588)

```c
void tab_retire_batch(tab *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

*Called by:* [`tab_close`](src.tab_parent.c.md#tab_close)

---

<a id="tab_subreq_permitted"></a>

### `tab_subreq_permitted`

`function` | [src/tab_internal.h:589](../../src/tab_internal.h#L589)

```c
int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);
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

---

<a id="tab_write_reply"></a>

### `tab_write_reply`

`function` | [src/tab_internal.h:590](../../src/tab_internal.h#L590)

```c
int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char *rhdrs, int ms);
```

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

---

<a id="tab_fetch_with"></a>

### `tab_fetch_with`

`function` | [src/tab_internal.h:592](../../src/tab_internal.h#L592)

```c
int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const char *rawh, int *status, char **rbody, size_t *rlen, char **rctype, char **out_hdrs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fn` | `tab_fetch_fn` |  |  |
| `fctx` | `void *` |  |  |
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

*Called by:* [`tab_fetch_one`](src.tab.c.md#tab_fetch_one)

---

<a id="tab_fetch_one"></a>

### `tab_fetch_one`

`function` | [src/tab_internal.h:595](../../src/tab_internal.h#L595)

```c
int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const char *rawh, int *status, char **rbody, size_t *rlen, char **rctype, char **out_hdrs);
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

---

<a id="tab_read_subreq_fields"></a>

### `tab_read_subreq_fields`

`function` | [src/tab_internal.h:598](../../src/tab_internal.h#L598)

```c
int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);
```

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

---

<a id="tab_op_budget_us"></a>

### `tab_op_budget_us`

`function` | [src/tab_internal.h:600](../../src/tab_internal.h#L600)

```c
int64_t tab_op_budget_us(const tab *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int64_t`

---

<a id="tab_serve_subreq"></a>

### `tab_serve_subreq`

`function` | [src/tab_internal.h:601](../../src/tab_internal.h#L601)

```c
int tab_serve_subreq(tab *t, int net_granted, int css_granted);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `net_granted` | `int` |  |  |
| `css_granted` | `int` |  |  |

**Returns:** `int`

---

<a id="tab_net_fn_free"></a>

### `tab_net_fn_free`

`function` | [src/tab_internal.h:602](../../src/tab_internal.h#L602)

```c
void tab_net_fn_free(void *p);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `void *` |  |  |

---

<a id="tab_batch_fill"></a>

### `tab_batch_fill`

`function` | [src/tab_internal.h:603](../../src/tab_internal.h#L603)

```c
int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);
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

<a id="tab_iobuf_bytes"></a>

### `TAB_IOBUF_BYTES`

`macro` | [src/tab_internal.h:81](../../src/tab_internal.h#L81)

```c
#define TAB_IOBUF_BYTES
```

Batched pipe I/O for the view codec. write_view/read_view move one int32 block and one length-prefixed string at a time: ~46 000 read(2) and as many write(2) calls for a single Wikipedia page, each a context switch for 4-64 bytes.

Inside those two functions the traffic goes through a per-THREAD 64 KiB buffer instead (no state is shared: the async tick thread and the caller each have their own). The byte stream is unchanged. Writes are flushed before write_view returns. A read buffer may hold the bytes that follow the view in the same reply: they stay in it and the next read on that fd consumes them first, so no byte is ever lost; the protocol is request/response lockstep, so nothing beyond the reply can be in the pipe.

---

<a id="tab_screen_w"></a>

### `TAB_SCREEN_W`

`macro` | [src/tab_internal.h:107](../../src/tab_internal.h#L107)

```c
#define TAB_SCREEN_W
```

Fixed, normalized output size; fp_bucket_screen snaps it the same for all.

---

<a id="tab_wire_head_n"></a>

### `TAB_WIRE_HEAD_N`

`macro` | [src/tab_internal.h:112](../../src/tab_internal.h#L112)

```c
#define TAB_WIRE_HEAD_N
```

IPC wire block widths.

Single source of truth for write_view/read_view. Change requires same-diff in both functions; _Static_assert below enforces.

---

<a id="tab_wire_a_n"></a>

### `TAB_WIRE_A_N`

`macro` | [src/tab_internal.h:113](../../src/tab_internal.h#L113)

```c
#define TAB_WIRE_A_N
```

---

<a id="tab_wire_b_n"></a>

### `TAB_WIRE_B_N`

`macro` | [src/tab_internal.h:114](../../src/tab_internal.h#L114)

```c
#define TAB_WIRE_B_N
```

---

<a id="tab_wire_box_f_n"></a>

### `TAB_WIRE_BOX_F_N`

`macro` | [src/tab_internal.h:115](../../src/tab_internal.h#L115)

```c
#define TAB_WIRE_BOX_F_N
```

---

<a id="tab_wire_grid_n"></a>

### `TAB_WIRE_GRID_N`

`macro` | [src/tab_internal.h:116](../../src/tab_internal.h#L116)

```c
#define TAB_WIRE_GRID_N
```

---

<a id="tab_max_runs"></a>

### `TAB_MAX_RUNS`

`macro` | [src/tab_internal.h:120](../../src/tab_internal.h#L120)

```c
#define TAB_MAX_RUNS
```

Anti-amplification cap on the number of display-list runs the parent will accept from the (possibly exploited) child.

Plenty for any real page.

---

<a id="pv_max_containers_wire"></a>

### `PV_MAX_CONTAINERS_WIRE`

`macro` | [src/tab_internal.h:124](../../src/tab_internal.h#L124)

```c
#define PV_MAX_CONTAINERS_WIRE
```

Upper bound on the container table coming off the wire.

Mirrors page_view's own PV_MAX_CONTAINERS: the worker can never register more than that, so a larger count is a corrupt or hostile stream and the whole view is rejected.

---

<a id="tab_max_url"></a>

### `TAB_MAX_URL`

`macro` | [src/tab_internal.h:127](../../src/tab_internal.h#L127)

```c
#define TAB_MAX_URL
```

Cap on the page URL carried by OP_LOAD (URLs are small; defensive vs a desync).

*Calls:* [`view`](include.tab.h.md#view)

---

<a id="tab_max_ws_msg"></a>

### `TAB_MAX_WS_MSG`

`macro` | [src/tab_internal.h:143](../../src/tab_internal.h#L143)

```c
#define TAB_MAX_WS_MSG
```

A WebSocket message pushed to the page (OP_WS_EVENT) is bounded like the connection's own per-message cap.

---

<a id="tab_max_storage"></a>

### `TAB_MAX_STORAGE`

`macro` | [src/tab_internal.h:147](../../src/tab_internal.h#L147)

```c
#define TAB_MAX_STORAGE
```

A localStorage snapshot on the wire: the quota plus the per-pair framing of a store of WST_MAX_KEYS pairs (spec/web_storage.md).

---

<a id="tab_max_hist_ops"></a>

### `TAB_MAX_HIST_OPS`

`macro` | [src/tab_internal.h:151](../../src/tab_internal.h#L151)

```c
#define TAB_MAX_HIST_OPS
```

History ops one response may carry (2 x JD_HIST_MAX: every push can be followed by a coalesced replace) and the bytes of their serialised form.

---

<a id="tab_max_hist_bytes"></a>

### `TAB_MAX_HIST_BYTES`

`macro` | [src/tab_internal.h:152](../../src/tab_internal.h#L152)

```c
#define TAB_MAX_HIST_BYTES
```

---

<a id="tab_frame_opener_bit"></a>

### `TAB_FRAME_OPENER_BIT`

`macro` | [src/tab_internal.h:154](../../src/tab_internal.h#L154)

```c
#define TAB_FRAME_OPENER_BIT
```

window.open targets one response may carry (the shim records at most 4).

---

<a id="tab_net_frames_bit"></a>

### `TAB_NET_FRAMES_BIT`

`macro` | [src/tab_internal.h:155](../../src/tab_internal.h#L155)

```c
#define TAB_NET_FRAMES_BIT
```

OP_LOAD frame byte: the load has a live opener

---

<a id="tab_net_inline_bit"></a>

### `TAB_NET_INLINE_BIT`

`macro` `inline` | [src/tab_internal.h:156](../../src/tab_internal.h#L156)

```c
#define TAB_NET_INLINE_BIT
```

OP_LOAD net byte: the parent runs the iframes

---

<a id="tab_net_webgl_bit"></a>

### `TAB_NET_WEBGL_BIT`

`macro` | [src/tab_internal.h:157](../../src/tab_internal.h#L157)

```c
#define TAB_NET_WEBGL_BIT
```

OP_LOAD net byte: inline event handlers may run (spec/csp.md)

---

<a id="tab_max_open_bytes"></a>

### `TAB_MAX_OPEN_BYTES`

`macro` | [src/tab_internal.h:158](../../src/tab_internal.h#L158)

```c
#define TAB_MAX_OPEN_BYTES
```

OP_LOAD net byte: WebGL is served (spec/webgl.md)

---

<a id="tab_max_geom_words"></a>

### `TAB_MAX_GEOM_WORDS`

`macro` | [src/tab_internal.h:161](../../src/tab_internal.h#L161)

```c
#define TAB_MAX_GEOM_WORDS
```

OP_GEOM payload bound in int32 words: a full js_geom table.

*Calls:* [`decides`](src.net_guard.c.md#decides)

---

<a id="tab_max_async_pending"></a>

### `TAB_MAX_ASYNC_PENDING`

`macro` | [src/tab_internal.h:182](../../src/tab_internal.h#L182)

```c
#define TAB_MAX_ASYNC_PENDING
```

---

<a id="tab_max_net_rounds"></a>

### `TAB_MAX_NET_ROUNDS`

`macro` | [src/tab_internal.h:183](../../src/tab_internal.h#L183)

```c
#define TAB_MAX_NET_ROUNDS
```

deferred requests outstanding

---

<a id="tab_async_threads"></a>

### `TAB_ASYNC_THREADS`

`macro` | [src/tab_internal.h:184](../../src/tab_internal.h#L184)

```c
#define TAB_ASYNC_THREADS
```

drain rounds per operation

---

<a id="tab_max_batch_bytes"></a>

### `TAB_MAX_BATCH_BYTES`

`macro` | [src/tab_internal.h:185](../../src/tab_internal.h#L185)

```c
#define TAB_MAX_BATCH_BYTES
```

overlapping fetches (Firefox per-host limit)

---

<a id="tab_max_subreq"></a>

### `TAB_MAX_SUBREQ`

`macro` | [src/tab_internal.h:189](../../src/tab_internal.h#L189)

```c
#define TAB_MAX_SUBREQ
```

Per-page subresource caps (anti-DoS): a hostile script cannot drive unbounded fetches or amplification through the parent.

---

<a id="tab_max_upload"></a>

### `TAB_MAX_UPLOAD`

`macro` | [src/tab_internal.h:190](../../src/tab_internal.h#L190)

```c
#define TAB_MAX_UPLOAD
```

an application ships its bundle in hundreds of files (discord.com: 311 scripts)

---

<a id="tab_max_subresource"></a>

### `TAB_MAX_SUBRESOURCE`

`macro` | [src/tab_internal.h:191](../../src/tab_internal.h#L191)

```c
#define TAB_MAX_SUBRESOURCE
```

a request body: FM_MULTIPART_MAX and its action

---

<a id="tab_max_js_jobs"></a>

### `TAB_MAX_JS_JOBS`

`macro` | [src/tab_internal.h:192](../../src/tab_internal.h#L192)

```c
#define TAB_MAX_JS_JOBS
```

matches SF_DEFAULT_MAX_BODY; modern app bundles (e.g. youtube main) exceed 8 MiB

---

<a id="tab_max_extern_css"></a>

### `TAB_MAX_EXTERN_CSS`

`macro` | [src/tab_internal.h:206](../../src/tab_internal.h#L206)

```c
#define TAB_MAX_EXTERN_CSS
```

Cap on the accumulated external stylesheet text (same order as page_view's PV_MAX_STYLE_BYTES): a sheet that would overflow it is dropped WHOLE (fail closed, never truncated mid-rule).

---

<a id="tab_max_user_css"></a>

### `TAB_MAX_USER_CSS`

`macro` | [src/tab_internal.h:207](../../src/tab_internal.h#L207)

```c
#define TAB_MAX_USER_CSS
```

---

<a id="tab_cq_rederive_max"></a>

### `TAB_CQ_REDERIVE_MAX`

`macro` | [src/tab_internal.h:332](../../src/tab_internal.h#L332)

```c
#define TAB_CQ_REDERIVE_MAX
```

Re-derivations one DOM generation may spend on container widths that moved.

---

<a id="tab_cancel_poll_ms"></a>

### `TAB_CANCEL_POLL_MS`

`macro` | [src/tab_internal.h:457](../../src/tab_internal.h#L457)

```c
#define TAB_CANCEL_POLL_MS
```

Waits for the worker's next frame while the load may still be wanted; -1 = cancelled.

---

<a id="base_scan_max"></a>

### `BASE_SCAN_MAX`

`macro` | [src/tab_internal.h:488](../../src/tab_internal.h#L488)

```c
#define BASE_SCAN_MAX
```

tab_child_base.c: the document base URL (HTML 2.4.3), and what leaves the worker made absolute with it. child_abs returns url itself when it has a scheme or does not resolve.

---

## Variables

<a id="tl_rbuf"></a>

### `tl_rbuf`

`variable` `extern` | [src/tab_internal.h:461](../../src/tab_internal.h#L461)

```c
extern _Thread_local tab_iobuf tl_rbuf;
```

---

<a id="tl_wbuf"></a>

### `tl_wbuf`

`variable` `extern` | [src/tab_internal.h:462](../../src/tab_internal.h#L462)

```c
extern _Thread_local tab_iobuf tl_wbuf;
```

---
