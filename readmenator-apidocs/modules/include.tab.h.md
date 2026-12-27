# `include/tab.h`

> Source: [include/tab.h:1](../../include/tab.h#L1) | language `h` | coverage 50.5% | [API index](../index.md)

## Contents

- **Structs:** [`tab_hist_op`](#tab_hist_op), [`tab_ws_op`](#tab_ws_op), [`tab_stored`](#tab_stored), [`tab_page`](#tab_page), [`tab_eval_result`](#tab_eval_result), [`tab_image`](#tab_image), [`cvt_req`](#cvt_req), [`cvt_metrics`](#cvt_metrics), [`mf_set`](#mf_set), [`mpc_set`](#mpc_set), [`tab_anchor`](#tab_anchor)
- **Enums:** [`tab_status`](#tab_status), [`tab_ws_kind`](#tab_ws_kind), [`tab_ws_event_kind`](#tab_ws_event_kind)
- **Type Aliases:** [`tab`](#tab), [`replace`](#replace), [`kind`](#kind), [`kind`](#kind)
- **Functions:** [`tab_worker_dispatch`](#tab_worker_dispatch), [`tab_open`](#tab_open), [`tab_parse_worker_args`](#tab_parse_worker_args), [`tab_prewarm`](#tab_prewarm), [`tab_prewarmed`](#tab_prewarmed), [`tab_prewarmed_pid`](#tab_prewarmed_pid), [`tab_shutdown_spare`](#tab_shutdown_spare), [`out_status`](#out_status), [`tab_set_text`](#tab_set_text), [`tab_set_layout`](#tab_set_layout), [`tab_set_media_decoder`](#tab_set_media_decoder), [`tab_set_mse`](#tab_set_mse), [`tab_set_webgl`](#tab_set_webgl), [`them`](#them), [`wins`](#wins), [`tab_referrer_policy`](#tab_referrer_policy), [`tab_set_standing`](#tab_set_standing), [`tab_is_apart`](#tab_is_apart), [`tab_is_opaque`](#tab_is_opaque), [`tab_set_csp`](#tab_set_csp), [`tab_csp`](#tab_csp), [`video`](#video), [`tab_set_fetcher`](#tab_set_fetcher), [`tab_inflight_request_headers`](#tab_inflight_request_headers), [`tab_report_final_url`](#tab_report_final_url), [`tab_take_final_url`](#tab_take_final_url), [`tab_report_response_headers`](#tab_report_response_headers), [`tab_watch_response_headers`](#tab_watch_response_headers), [`tab_take_response_headers`](#tab_take_response_headers), [`bytes`](#bytes), [`tab_set_css_sink`](#tab_set_css_sink), [`free_ctx`](#free_ctx), [`tab_set_net_allowed`](#tab_set_net_allowed), [`none`](#none), [`tab_page_keep_view`](#tab_page_keep_view), [`tab_set_op_net_budget_ms`](#tab_set_op_net_budget_ms), [`tab_async_fd`](#tab_async_fd), [`tab_async_busy`](#tab_async_busy), [`tab_async_done`](#tab_async_done), [`network`](#network), [`tab_set_cookie_jar`](#tab_set_cookie_jar), [`origin`](#origin), [`tab_set_storage`](#tab_set_storage), [`exclusively`](#exclusively), [`tab_set_viewport_w`](#tab_set_viewport_w), [`tab_set_viewport`](#tab_set_viewport), [`load`](#load), [`tab_set_frame_names`](#tab_set_frame_names), [`tab_set_has_opener`](#tab_set_has_opener), [`tab_set_identity`](#tab_set_identity), [`tab_grant_file`](#tab_grant_file), [`tab_set_extensions`](#tab_set_extensions), [`tab_last_subreq_stats`](#tab_last_subreq_stats), [`tab_last_phases`](#tab_last_phases), [`tab_subreq_permitted`](#tab_subreq_permitted), [`view`](#view), [`string`](#string), [`granted`](#granted), [`returned`](#returned), [`popstate`](#popstate), [`preorder`](#preorder), [`one`](#one), [`tab_anchor_free`](#tab_anchor_free), [`decode`](#decode), [`tab_alive`](#tab_alive), [`tab_child_pid`](#tab_child_pid), [`tab_set_cancel`](#tab_set_cancel), [`tab_set_preview`](#tab_set_preview), [`tab_dispose`](#tab_dispose), [`tab_close`](#tab_close), [`tab_page_free`](#tab_page_free), [`tab_page_drop_opens`](#tab_page_drop_opens), [`tab_eval_result_free`](#tab_eval_result_free), [`tab_set_debugger`](#tab_set_debugger), [`tab_debug_must_go`](#tab_debug_must_go), [`tab_image_free`](#tab_image_free)
- **Macros:** [`TAB_MAX_OPENS`](#tab_max_opens), [`TAB_MAX_INPUT`](#tab_max_input), [`TAB_JOB_INPUT`](#tab_job_input), [`TAB_MAX_COOKIES`](#tab_max_cookies), [`TAB_MAX_FRAME_NAMES`](#tab_max_frame_names), [`TAB_POINTER_LEFT_PAGE`](#tab_pointer_left_page), [`TAB_ANCHOR_REPLACE`](#tab_anchor_replace)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class tab_status
    <<enum>> tab_status
    class tab
    <<type_alias>> tab
    class replace
    <<type_alias>> replace
    class tab_hist_op
    <<struct>> tab_hist_op
    class tab_ws_kind
    <<enum>> tab_ws_kind
    class tab_ws_event_kind
    <<enum>> tab_ws_event_kind
    class kind
    <<type_alias>> kind
    class tab_ws_op
    <<struct>> tab_ws_op
    class tab_stored
    <<struct>> tab_stored
    class tab_page
    <<struct>> tab_page
    class tab_eval_result
    <<struct>> tab_eval_result
    class tab_image
    <<struct>> tab_image
    class tab_image_width
    <<type_alias>> tab_image_width
    class cvt_req
    <<struct>> cvt_req
    class cvt_metrics
    <<struct>> cvt_metrics
    class mf_set
    <<struct>> mf_set
    class mpc_set
    <<struct>> mpc_set
    class kind
    <<type_alias>> kind
    class tab_anchor
    <<struct>> tab_anchor
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_include_tab_h__tab_async_done(["tab_async_done"])
    n_src_shims_waapi_js__Animation_finished["waapi.Animation.finished"]
    n_include_tab_h__tab_async_done -.-> n_src_shims_waapi_js__Animation_finished
```

## Structs

<a id="tab_hist_op"></a>

### `tab_hist_op`

`struct` | [include/tab.h:58](../../include/tab.h#L58)

```c
typedef struct tab_hist_op
```

One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL the parent re-validated against the page URL.

Owned by the tab_page.

---

<a id="tab_ws_op"></a>

### `tab_ws_op`

`struct` | [include/tab.h:97](../../include/tab.h#L97)

```c
typedef struct tab_ws_op
```

---

<a id="tab_stored"></a>

### `tab_stored`

`struct` | [include/tab.h:108](../../include/tab.h#L108)

```c
typedef struct tab_stored { char *blob; size_t len; } tab_stored;
```

A storage snapshot (web_storage wire format); blob NULL = none.

---

<a id="tab_page"></a>

### `tab_page`

`struct` | [include/tab.h:110](../../include/tab.h#L110)

```c
typedef struct tab_page
```

---

<a id="tab_eval_result"></a>

### `tab_eval_result`

`struct` | [include/tab.h:184](../../include/tab.h#L184)

```c
typedef struct tab_eval_result
```

Result of evaluating script: the value, or a JS error message.

---

<a id="tab_image"></a>

### `tab_image`

`struct` | [include/tab.h:197](../../include/tab.h#L197)

```c
typedef struct tab_image
```

Pixels of a decoded image, produced inside the confined worker. data is owned and holds premultiplied ARGB32 (Cairo's CAIRO_FORMAT_ARGB32 layout: bytes B,G,R,A; stride == width*4). data == NULL means the worker could not decode the bytes (not a PNG, corrupt, or out of bounds): the caller shows the placeholder.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`width`](#tab_image-width) | type_alias | Pixels of a decoded image, produced inside the confined worker. data is owned and holds premultiplied ARGB32 (Cairo's CAIRO_FORMAT_ARGB32 layout: bytes... |

<a id="tab_image-width"></a>

#### `tab_image.width`

`type_alias` | [include/tab.h:197](../../include/tab.h#L197)

```c
typedef struct tab_image { uint32_t width;
```

Pixels of a decoded image, produced inside the confined worker. data is owned and holds premultiplied ARGB32 (Cairo's CAIRO_FORMAT_ARGB32 layout: bytes B,G,R,A; stride == width*4). data == NULL means the worker could not decode the bytes (not a PNG, corrupt, or out of bounds): the caller shows the placeholder.

---

<a id="cvt_req"></a>

### `cvt_req`

`struct` | [include/tab.h:259](../../include/tab.h#L259)

```c
struct cvt_req;
```

Shapes the text a trusted page draws on a canvas (cvt_layout, spec/canvas_text.md), on whatever thread serves the operation.

NULL (the default): canvas text draws nothing.

---

<a id="cvt_metrics"></a>

### `cvt_metrics`

`struct` | [include/tab.h:260](../../include/tab.h#L260)

```c
struct cvt_metrics;
```

---

<a id="mf_set"></a>

### `mf_set`

`struct` | [include/tab.h:274](../../include/tab.h#L274)

```c
struct mf_set;
```

Video frames for drawImage(video) on a trusted page (spec/media_frames.md): decodes the media bytes the worker sends into bounded frames, in the trusted parent (mf_decode_media runs the isolated decoder process).

NULL (the default) = the worker gets no frames.

---

<a id="mpc_set"></a>

### `mpc_set`

`struct` | [include/tab.h:277](../../include/tab.h#L277)

```c
struct mpc_set;
```

The sound of a file for decodeAudioData (spec/web_audio.md), the same way (mpc_decode_media).

---

<a id="tab_anchor"></a>

### `tab_anchor`

`struct` | [include/tab.h:592](../../include/tab.h#L592)

```c
typedef struct tab_anchor
```

The indicated part of the loaded document for fragment (spec/anchor.md, OP_ANCHOR). out->kind is an anc_kind; for ANC_ELEMENT out->handles holds the target's subtree in preorder (out->nsub handles) followed by the elements after it, at most ANC_MAX_HANDLES -- live DOM handles, the same ids the view carries. push_url (NULL or "" for none) is the same-document URL the parent just pushed: a page with JS records it in its own history, moves location and dispatches hashchange, and *page then receives the re-derived view (release with tab_page_free); otherwise *page is empty.

A fragment of ANC_MAX_FRAGMENT bytes or more resolves to ANC_NONE without asking. out must be released with tab_anchor_free (idempotent).

---

## Enums

<a id="tab_status"></a>

### `tab_status`

`enum` | [include/tab.h:35](../../include/tab.h#L35)

```c
typedef enum tab_status
```

---

<a id="tab_ws_kind"></a>

### `tab_ws_kind`

`enum` | [include/tab.h:65](../../include/tab.h#L65)

```c
typedef enum tab_ws_kind
```

One WebSocket operation a trusted page's JS recorded (spec/js_dom.md 7f); the trusted parent owns the socket.

Kinds mirror jd_ws_kind. Owned by the tab_page.

---

<a id="tab_ws_event_kind"></a>

### `tab_ws_event_kind`

`enum` | [include/tab.h:84](../../include/tab.h#L84)

```c
typedef enum tab_ws_event_kind
```

---

## Type Aliases

<a id="tab"></a>

### `tab`

`type_alias` | [include/tab.h:50](../../include/tab.h#L50)

```c
typedef struct tab tab;
```

Opaque parent-side handle to a tab worker.

---

<a id="replace"></a>

### `replace`

`type_alias` | [include/tab.h:58](../../include/tab.h#L58)

```c
typedef struct tab_hist_op { int replace;
```

One history operation the page's JS performed (spec/js_dom.md 7e): pushState (replace == 0) or replaceState (replace == 1) to url, an absolute same-origin URL the parent re-validated against the page URL.

Owned by the tab_page.

---

<a id="kind"></a>

### `kind`

`type_alias` | [include/tab.h:96](../../include/tab.h#L96)

```c
typedef struct tab_ws_op { int kind;
```

---

<a id="kind"></a>

### `kind`

`type_alias` | [include/tab.h:592](../../include/tab.h#L592)

```c
typedef struct tab_anchor { int kind;
```

The indicated part of the loaded document for fragment (spec/anchor.md, OP_ANCHOR). out->kind is an anc_kind; for ANC_ELEMENT out->handles holds the target's subtree in preorder (out->nsub handles) followed by the elements after it, at most ANC_MAX_HANDLES -- live DOM handles, the same ids the view carries. push_url (NULL or "" for none) is the same-document URL the parent just pushed: a page with JS records it in its own history, moves location and dispatches hashchange, and *page then receives the re-derived view (release with tab_page_free); otherwise *page is empty.

A fragment of ANC_MAX_FRAGMENT bytes or more resolves to ANC_NONE without asking. out must be released with tab_anchor_free (idempotent).

---

## Functions

<a id="tab_worker_dispatch"></a>

### `tab_worker_dispatch`

`function` | [include/tab.h:211](../../include/tab.h#L211)

```c
* Call tab_worker_dispatch(argc, argv) as the FIRST thing in main(): if argv is the * internal "--tab-worker <rfd> <wfd>" invocation it runs the confined worker loop on * those pipe fds and never retu
```

**Returns:** `* Call`

*Called by:* [`main`](src.freedom.c.md#main)

---

<a id="tab_open"></a>

### `tab_open`

`function` | [include/tab.h:215](../../include/tab.h#L215)

```c
* and reaches tab_open (the app and the test harness) must call this first. */ void tab_worker_dispatch(int argc, char **argv);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `harness` | `the app and the test` |  |  |

**Returns:** `* and reaches`

---

<a id="tab_parse_worker_args"></a>

### `tab_parse_worker_args`

`function` | [include/tab.h:222](../../include/tab.h#L222)

```c
int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd);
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

---

<a id="tab_prewarm"></a>

### `tab_prewarm`

`function` | [include/tab.h:231](../../include/tab.h#L231)

```c
void tab_prewarm(void);
```

Starts one idle, confined worker in advance so the next tab_open does not wait for fork + exec + sandbox setup (spec/tab.md "Worker de repuesto").

Idempotent; best-effort (a failed spawn just means tab_open spawns on demand). The spare has received no content.

---

<a id="tab_prewarmed"></a>

### `tab_prewarmed`

`function` | [include/tab.h:234](../../include/tab.h#L234)

```c
int tab_prewarmed(void);
```

1 while a spare worker is waiting for the next tab_open.

**Returns:** `int`

---

<a id="tab_prewarmed_pid"></a>

### `tab_prewarmed_pid`

`function` | [include/tab.h:237](../../include/tab.h#L237)

```c
int tab_prewarmed_pid(void);
```

Process id of that spare, 0 when there is none (diagnostics and tests).

**Returns:** `int`

---

<a id="tab_shutdown_spare"></a>

### `tab_shutdown_spare`

`function` | [include/tab.h:240](../../include/tab.h#L240)

```c
void tab_shutdown_spare(void);
```

Kills and reaps the spare, if any.

Safe to call when there is none.

---

<a id="out_status"></a>

### `out_status`

`function` | [include/tab.h:248](../../include/tab.h#L248)

```c
* On success return 0 and set *out_status (HTTP status), *out_body / *out_body_len * (malloc'd response bytes, tab frees with free()), *out_ctype (malloc'd Content-Type, * may be NULL). Return non-zer
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `status` | `HTTP` |  |  |

**Returns:** `* On success return 0 and set *`

---

<a id="tab_set_text"></a>

### `tab_set_text`

`function` | [include/tab.h:263](../../include/tab.h#L263)

```c
void tab_set_text(tab *t, tab_text_fn fn);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fn` | `tab_text_fn` |  |  |

---

<a id="tab_set_layout"></a>

### `tab_set_layout`

`function` | [include/tab.h:269](../../include/tab.h#L269)

```c
void tab_set_layout(tab *t, tab_layout_fn fn, void *ctx);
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

`function` | [include/tab.h:279](../../include/tab.h#L279)

```c
void tab_set_media_decoder(tab *t, tab_media_fn fn, tab_pcm_fn pcm);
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

`function` | [include/tab.h:286](../../include/tab.h#L286)

```c
void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fn` | `tab_mse_fn` |  |  |
| `ctx` | `void *` |  |  |
| `void` | `void (*free_ctx)( *)` |  |  |

---

<a id="tab_set_webgl"></a>

### `tab_set_webgl`

`function` | [include/tab.h:292](../../include/tab.h#L292)

```c
int tab_set_webgl(tab *t, int on, const char *exe);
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

---

<a id="them"></a>

### `them`

`function` | [include/tab.h:295](../../include/tab.h#L295)

```c
* the document admits them (csp_headers_inline_attr_ok). Off by default: they are removed. */ void tab_set_inline_handlers(tab *t, int on);
```

**Returns:** `* the document admits`

---

<a id="wins"></a>

### `wins`

`function` | [include/tab.h:299](../../include/tab.h#L299)

```c
* its <meta> wins (spec/req_meta.md). tab_referrer_policy: what rules the document it holds. */ void tab_set_referrer_policy(tab *t, int header);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/req_meta.` |  |  |

**Returns:** `* its <meta>`

---

<a id="tab_referrer_policy"></a>

### `tab_referrer_policy`

`function` | [include/tab.h:301](../../include/tab.h#L301)

```c
int tab_referrer_policy(const tab *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

---

<a id="tab_set_standing"></a>

### `tab_set_standing`

`function` | [include/tab.h:305](../../include/tab.h#L305)

```c
void tab_set_standing(tab *t, int opaque, int apart);
```

The frame this tab holds is sandboxed out of its origin, or a stranger stands between it and the address bar (spec/cookie.md 5): said before it loads.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `opaque` | `int` |  |  |
| `apart` | `int` |  |  |

---

<a id="tab_is_apart"></a>

### `tab_is_apart`

`function` | [include/tab.h:306](../../include/tab.h#L306)

```c
int tab_is_apart(const tab *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

---

<a id="tab_is_opaque"></a>

### `tab_is_opaque`

`function` | [include/tab.h:307](../../include/tab.h#L307)

```c
int tab_is_opaque(const tab *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

---

<a id="tab_set_csp"></a>

### `tab_set_csp`

`function` | [include/tab.h:311](../../include/tab.h#L311)

```c
int tab_set_csp(tab *t, const char *list);
```

The policies the document came with (cspm_from_headers), copied; NULL = none.

Enforced on a trusted load. Returns 0, or -1 (no memory, over CSPM_LIST_MAX): do not load the document.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `list` | `char *` |  |  |

**Returns:** `int`

---

<a id="tab_csp"></a>

### `tab_csp`

`function` `const` | [include/tab.h:313](../../include/tab.h#L313)

```c
const char *tab_csp(const tab *t);
```

The policies that rule the document loaded: those, and its own <meta> ones.

Valid until the next load; NULL = none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `char *`

---

<a id="video"></a>

### `video`

`function` | [include/tab.h:316](../../include/tab.h#L316)

```c
* each one a second time to look for a video (a one-time frame URL would be spent twice). */ void tab_set_live_frames(tab *t, int on);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `twice` | `a one-time frame URL would be spent` |  |  |

**Returns:** `* each one a second time to look for a`

---

<a id="tab_set_fetcher"></a>

### `tab_set_fetcher`

`function` | [include/tab.h:321](../../include/tab.h#L321)

```c
void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx);
```

Installs the subresource fetcher used for XHR/fetch (NULL clears it: requests are then refused). fn/ctx must outlive any tab_load_full call that may trigger a subresource.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fn` | `tab_fetch_fn` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="tab_inflight_request_headers"></a>

### `tab_inflight_request_headers`

`function` `const` | [include/tab.h:326](../../include/tab.h#L326)

```c
const char *tab_inflight_request_headers(void);
```

Inside a tab_fetch_fn call: the request headers the page attached to this XHR/fetch, already filtered by rp_sanitize_request_headers ("Name: value\n" lines), or NULL when it set none.

Valid only for the duration of that call, on the calling thread; NULL anywhere else.

**Returns:** `char *`

*Called by:* [`gets`](src.freedom.c.md#gets)

---

<a id="tab_report_final_url"></a>

### `tab_report_final_url`

`function` | [include/tab.h:331](../../include/tab.h#L331)

```c
void tab_report_final_url(const char *url);
```

Where the body a tab_fetch_fn just delivered finally came from (redirects followed).

The fetcher reports it on its thread; an iframe load takes it right after the call (owned, NULL = not reported) so the frame's origin is the document's, not the requested one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |

*Called by:* [`gets`](src.freedom.c.md#gets)

---

<a id="tab_take_final_url"></a>

### `tab_take_final_url`

`function` | [include/tab.h:332](../../include/tab.h#L332)

```c
char *tab_take_final_url(void);
```

**Returns:** `char *`

---

<a id="tab_report_response_headers"></a>

### `tab_report_response_headers`

`function` | [include/tab.h:337](../../include/tab.h#L337)

```c
void tab_report_response_headers(const char *lines);
```

Inside a tab_fetch_fn call: reports the response header lines ("name: value\n", no Set-Cookie) the page's XHR/fetch may read.

Copied (bounded); the fetcher keeps ownership of [`lines`](include.req_meta.h.md#lines). Outside a fetcher call it is a no-op.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` | `char *` |  |  |

*Called by:* [`gets`](src.freedom.c.md#gets)

---

<a id="tab_watch_response_headers"></a>

### `tab_watch_response_headers`

`function` | [include/tab.h:340](../../include/tab.h#L340)

```c
void tab_watch_response_headers(void);
```

For a caller that runs a tab_fetch_fn itself: watch before the call, take after it (owned; NULL when the fetcher reported none).

Same thread.

---

<a id="tab_take_response_headers"></a>

### `tab_take_response_headers`

`function` | [include/tab.h:341](../../include/tab.h#L341)

```c
char *tab_take_response_headers(void);
```

**Returns:** `char *`

---

<a id="bytes"></a>

### `bytes`

`function` | [include/tab.h:345](../../include/tab.h#L345)

```c
* so the parent can retain the bytes (spec/webfont.md b3b feeds them to the * @font-face loader as extern sheets). url is the RAW worker-requested URL * (possibly relative: resolve it against the page
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheets` | `spec/webfont.md b3b feeds them to the * @font-face loader as extern` |  |  |

**Returns:** `* so the parent can retain the`

*Called by:* [`JT_WS_MAX_BYTES`](include.js_trusted.h.md#jt_ws_max_bytes), [`build`](src.shims.clone.js.md#build)

---

<a id="tab_set_css_sink"></a>

### `tab_set_css_sink`

`function` | [include/tab.h:354](../../include/tab.h#L354)

```c
void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fn` | `tab_css_sink_fn` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="free_ctx"></a>

### `free_ctx`

`function` | [include/tab.h:361](../../include/tab.h#L361)

```c
* free_ctx(ctx) (may be NULL) runs once the tab is closed AND its last abandoned request ended, * so the fetcher may use ctx until then. ctx describes ONE page: a tab reused for another page * sets a
```

**Returns:** `*`

*Called by:* [`il_new`](src.image_loader.c.md#il_new), [`pgl_fonts_new`](src.page_load.c.md#pgl_fonts_new), [`tab_set_async_fetcher`](src.tab.c.md#tab_set_async_fetcher), [`tab_set_mse`](src.tab.c.md#tab_set_mse)

---

<a id="tab_set_net_allowed"></a>

### `tab_set_net_allowed`

`function` | [include/tab.h:369](../../include/tab.h#L369)

```c
void tab_set_net_allowed(tab *t, int allowed);
```

Grants/revokes page-JS network access (XMLHttpRequest/fetch) for the NEXT load.

Set it true ONLY when the page's host is in BOTH allow.conf AND js.conf (the sovereignty boundary); false (default) keeps XHR/fetch undefined (Same-Origin-by-construction).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `allowed` | `int` |  |  |

---

<a id="none"></a>

### `none`

`function` | [include/tab.h:373](../../include/tab.h#L373)

```c
* worker sent carries none (tab_page.unchanged) -- on a live page that is almost every tick. * The caller must then keep its current view. Safe against lost results: the parent only * asks for a lazy
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `unchanged` | `tab_page.` |  |  |

**Returns:** `* worker sent carries`

---

<a id="tab_page_keep_view"></a>

### `tab_page_keep_view`

`function` | [include/tab.h:380](../../include/tab.h#L380)

```c
void tab_page_keep_view(tab_page *prev, tab_page *next);
```

For a caller that replaces its page with each tick's: when [`next`](src.css_nest.c.md#cn_item-next) is unchanged, moves the title, text and view of `prev` into it (prev keeps none).

No-op otherwise or on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prev` | `tab_page *` |  |  |
| `next` | `tab_page *` |  |  |

---

<a id="tab_set_op_net_budget_ms"></a>

### `tab_set_op_net_budget_ms`

`function` | [include/tab.h:384](../../include/tab.h#L384)

```c
void tab_set_op_net_budget_ms(tab *t, int ms);
```

Per-operation network time budget in ms for requests the worker issues AFTER the load (default FC_TAB_OP_NET_BUDGET_MS; <= 0 restores it).

Tests lower it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `ms` | `int` |  |  |

---

<a id="tab_async_fd"></a>

### `tab_async_fd`

`function` | [include/tab.h:389](../../include/tab.h#L389)

```c
* the completion is signalled on tab_async_fd (readable). The pipe to the worker is a single * channel, so EVERY other worker call first waits for the job and DISCARDS its (now stale) * result. Everyt
```

**Returns:** `* the completion is signalled on`

---

<a id="tab_async_busy"></a>

### `tab_async_busy`

`function` | [include/tab.h:395](../../include/tab.h#L395)

```c
int tab_async_busy(const tab *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

---

<a id="tab_async_done"></a>

### `tab_async_done`

`function` | [include/tab.h:396](../../include/tab.h#L396)

```c
int tab_async_done(const tab *t);
```

running, or finished and not yet claimed

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

*Calls:* [`Animation.finished`](src.shims.waapi.js.md#animation-finished)

---

<a id="network"></a>

### `network`

`function` | [include/tab.h:410](../../include/tab.h#L410)

```c
* only for a load granted network (allow.conf AND js.conf). Called from the thread running the * operation. NULL (default): document.cookie is "". */ #define TAB_MAX_COOKIES 65536u typedef char *(*tab
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `conf` | `allow.conf AND js.` |  |  |

**Returns:** `* only for a load granted`

---

<a id="tab_set_cookie_jar"></a>

### `tab_set_cookie_jar`

`function` | [include/tab.h:414](../../include/tab.h#L414)

```c
void tab_set_cookie_jar(tab *t, tab_cookie_fn fn, const char *top);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fn` | `tab_cookie_fn` |  |  |
| `top` | `char *` |  |  |

---

<a id="origin"></a>

### `origin`

`function` | [include/tab.h:417](../../include/tab.h#L417)

```c
* the page origin (and the tab) (web_storage snapshot, copied). Used only when the load is trusted * (net granted);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tab` | `and the` |  |  |

**Returns:** `* the page`

---

<a id="tab_set_storage"></a>

### `tab_set_storage`

`function` | [include/tab.h:419](../../include/tab.h#L419)

```c
void tab_set_storage(tab *t, wst_area area, const char *blob, size_t len);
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

---

<a id="exclusively"></a>

### `exclusively`

`function` | [include/tab.h:425](../../include/tab.h#L425)

```c
* exclusively (tab_subreq_permitted). Default 0: zero fetches, Privacy by Default. */ void tab_set_css_allowed(tab *t, int allowed);
```

**Returns:** `*`

---

<a id="tab_set_viewport_w"></a>

### `tab_set_viewport_w`

`function` | [include/tab.h:432](../../include/tab.h#L432)

```c
void tab_set_viewport_w(tab *t, int px);
```

Sets the render viewport width (px) used to evaluate @media width queries on the NEXT load, so a responsive page selects the same breakpoint the paint width would (the page is painted at this width). <= 0 restores the normalized default.

The width family (@media, vw) sees it; the height stays the normalized one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `px` | `int` |  |  |

---

<a id="tab_set_viewport"></a>

### `tab_set_viewport`

`function` | [include/tab.h:436](../../include/tab.h#L436)

```c
void tab_set_viewport(tab *t, int w, int h);
```

As tab_set_viewport_w, with the window's real height too (vh, root percentages, height queries, innerHeight while loading).

The worker ignores it on a load without page network (untrusted).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |

---

<a id="load"></a>

### `load`

`function` | [include/tab.h:444](../../include/tab.h#L444)

```c
* trusted load (net granted). */ void tab_set_frame_id(tab *t, int id);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `granted` | `net` |  |  |

**Returns:** `* trusted`

---

<a id="tab_set_frame_names"></a>

### `tab_set_frame_names`

`function` | [include/tab.h:451](../../include/tab.h#L451)

```c
void tab_set_frame_names(tab *t, const char *names);
```

The named windows an iframe document can reach (spec/frame_broker.md section 11): "<serial> <name>" of the frame itself on the first line, then "p <serial> <name>" / "t <serial> <name>" for the frames of its parent / of the * top document.

Copied; sent with the next trusted load. NULL or over TAB_MAX_FRAME_NAMES => none. define TAB_MAX_FRAME_NAMES 8192

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `names` | `char *` |  |  |

---

<a id="tab_set_has_opener"></a>

### `tab_set_has_opener`

`function` | [include/tab.h:455](../../include/tab.h#L455)

```c
void tab_set_has_opener(tab *t, int on);
```

on != 0: the NEXT loads of this worker are a script-opened window with a live opener, so a trusted page gets window.opener (spec/popup_link.md).

Survives navigations until turned off.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `on` | `int` |  |  |

---

<a id="tab_set_identity"></a>

### `tab_set_identity`

`function` | [include/tab.h:460](../../include/tab.h#L460)

```c
void tab_set_identity(tab *t, const char *serialized);
```

The user's identity override (idn_serialize text, spec/identity.md) for the NEXT loads: the worker applies it to navigator and, for a trusted host with a fixed place, installs geolocation.

"" / NULL (or a string that does not fit) is the normalized default.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `serialized` | `char *` |  |  |

---

<a id="tab_grant_file"></a>

### `tab_grant_file`

`function` | [include/tab.h:467](../../include/tab.h#L467)

```c
size_t tab_grant_file(tab *t, const char *path, char *out, size_t cap);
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

---

<a id="tab_set_extensions"></a>

### `tab_set_extensions`

`function` | [include/tab.h:468](../../include/tab.h#L468)

```c
void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `bundle` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |

---

<a id="tab_last_subreq_stats"></a>

### `tab_last_subreq_stats`

`function` | [include/tab.h:474](../../include/tab.h#L474)

```c
void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us);
```

Subresources the parent served for the LAST load (the worker's TAG_SUBREQ: XHR, fetch, external scripts, ES modules): how many, and the total wall time the worker spent blocked on them, in microseconds.

A diagnostic (FREEDOM_PERF): it separates "the page's JS is slow" from "the page waited on the network".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `count` | `size_t *` |  |  |
| `total_us` | `uint64_t *` |  |  |

---

<a id="tab_last_phases"></a>

### `tab_last_phases`

`function` | [include/tab.h:479](../../include/tab.h#L479)

```c
void tab_last_phases(const tab *t, uint64_t us[TAB_PH_N]);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `TAB_PH_N` | `uint64_t us[ ]` |  |  |

---

<a id="tab_subreq_permitted"></a>

### `tab_subreq_permitted`

`function` | [include/tab.h:484](../../include/tab.h#L484)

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

---

<a id="view"></a>

### `view`

`function` | [include/tab.h:492](../../include/tab.h#L492)

```c
* <noscript> handling in the built view (off => fallback shown, on => suppressed) * and is where allowlisted page-script execution will hook in (live-DOM milestone). * tab_load is tab_load_ex with run
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `shown` | `off => fallback` |  |  |
| `suppressed` | `on =>` |  |  |

**Returns:** `* <noscript> handling in the built`

*Called by:* [`SRQ_WIRE_N`](include.scroll_req.h.md#srq_wire_n), [`constructor`](src.shims.streams.js.md#constructor), [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run), [`TAB_MAX_URL`](src.tab_internal.h.md#tab_max_url)

---

<a id="string"></a>

### `string`

`function` | [include/tab.h:531](../../include/tab.h#L531)

```c
* event_type is a JS event type string (e.g. "mouseover", "mouseout", "mousemove", * "mouseenter", "mouseleave", "wheel"). * client_x and client_y are viewport-relative coordinates. * button is the mo
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mouseover` | `e.g. " "` |  |  |
| `mouseout` |  |  |  |
| `mousemove` |  |  |  |
| `mouseenter` |  |  |  |
| `mouseleave` |  |  |  |
| `wheel` |  |  |  |

**Returns:** `* event_type is a JS event`

---

<a id="granted"></a>

### `granted`

`function` | [include/tab.h:573](../../include/tab.h#L573)

```c
* granted (allow.conf AND js.conf);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `conf` | `allow.conf AND js.` |  |  |

**Returns:** `*`

---

<a id="returned"></a>

### `returned`

`function` | [include/tab.h:574](../../include/tab.h#L574)

```c
* returned (the page keeps its zeros). The worker re-checks the same condition. * g must be finished (jg_finish). */ tab_status tab_set_geometry(tab *t, const jg_table *g);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `zeros` | `the page keeps its` |  |  |

**Returns:** `*`

---

<a id="popstate"></a>

### `popstate`

`function` | [include/tab.h:580](../../include/tab.h#L580)

```c
* popstate (+ hashchange) and re-derives the view like a click. */ tab_status tab_popstate(tab *t, int index, tab_page *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `hashchange` |  |  |  |

**Returns:** `*`

---

<a id="preorder"></a>

### `preorder`

`function` | [include/tab.h:585](../../include/tab.h#L585)

```c
* preorder (out->nsub handles) followed by the elements after it, at most * ANC_MAX_HANDLES -- live DOM handles, the same ids the view carries. push_url (NULL or * "" for none) is the same-document UR
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `handles` | `out->nsub` |  |  |

**Returns:** `*`

---

<a id="one"></a>

### `one`

`function` | [include/tab.h:602](../../include/tab.h#L602)

```c
* history entry with push_url instead of adding one (location.replace('#x'), a fragment * set while the document loads: spec/anchor.md 3b). */ #define TAB_ANCHOR_REPLACE 1u tab_status tab_anchor_query
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `location.replace('# ')` |  |  |
| `b` | `a fragment * set while the document loads: spec/anchor.md 3` |  |  |

**Returns:** `* history entry with push_url instead of adding`

---

<a id="tab_anchor_free"></a>

### `tab_anchor_free`

`function` | [include/tab.h:607](../../include/tab.h#L607)

```c
void tab_anchor_free(tab_anchor *a);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `tab_anchor *` |  |  |

---

<a id="decode"></a>

### `decode`

`function` | [include/tab.h:625](../../include/tab.h#L625)

```c
* could not decode (caller shows the placeholder), which is not a transport error. * TAB_ERR_* is reserved for transport/worker failures. */ tab_status tab_decode_image(tab *t, const uint8_t *bytes, s
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `placeholder` | `caller shows the` |  |  |

**Returns:** `* could not`

---

<a id="tab_alive"></a>

### `tab_alive`

`function` | [include/tab.h:638](../../include/tab.h#L638)

```c
int tab_alive(const tab *t);
```

Nonzero while the worker process is believed alive.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

---

<a id="tab_child_pid"></a>

### `tab_child_pid`

`function` | [include/tab.h:641](../../include/tab.h#L641)

```c
pid_t tab_child_pid(const tab *t);
```

The worker's process id (for monitoring), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `pid_t`

---

<a id="tab_set_cancel"></a>

### `tab_set_cancel`

`function` | [include/tab.h:645](../../include/tab.h#L645)

```c
void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx);
```

While a load waits for the worker, cancelled(ctx) is polled (~10 Hz, on the loading thread): nonzero kills the worker and the load fails.

NULL disarms.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `ctx` | `int (*cancelled)(void * )` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="tab_set_preview"></a>

### `tab_set_preview`

`function` | [include/tab.h:650](../../include/tab.h#L650)

```c
void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `fn` | `tab_preview_fn` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="tab_dispose"></a>

### `tab_dispose`

`function` | [include/tab.h:654](../../include/tab.h#L654)

```c
void tab_dispose(tab *t);
```

tab_close without waiting: the worker is killed now, and whatever a background job still holds is joined and freed on another thread. t is gone for the caller.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

---

<a id="tab_close"></a>

### `tab_close`

`function` | [include/tab.h:658](../../include/tab.h#L658)

```c
void tab_close(tab *t);
```

Terminates the worker and frees the handle.

Safe on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

---

<a id="tab_page_free"></a>

### `tab_page_free`

`function` | [include/tab.h:661](../../include/tab.h#L661)

```c
void tab_page_free(tab_page *p);
```

Idempotent releasers for the result structs.

Safe on NULL / zeroed structs.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `tab_page *` |  |  |

---

<a id="tab_page_drop_opens"></a>

### `tab_page_drop_opens`

`function` | [include/tab.h:663](../../include/tab.h#L663)

```c
void tab_page_drop_opens(tab_page *p);
```

Forgets the windows p asked to open (a sandboxed frame, spec/frame_policy.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `tab_page *` |  |  |

---

<a id="tab_eval_result_free"></a>

### `tab_eval_result_free`

`function` | [include/tab.h:664](../../include/tab.h#L664)

```c
void tab_eval_result_free(tab_eval_result *r);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `tab_eval_result *` |  |  |

---

<a id="tab_set_debugger"></a>

### `tab_set_debugger`

`function` | [include/tab.h:672](../../include/tab.h#L672)

```c
void tab_set_debugger(tab *t, tab_pause_fn pause, tab_poke_fn poke, void *ctx);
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

`function` | [include/tab.h:673](../../include/tab.h#L673)

```c
int tab_debug_must_go(tab *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `int`

---

<a id="tab_image_free"></a>

### `tab_image_free`

`function` | [include/tab.h:676](../../include/tab.h#L676)

```c
void tab_image_free(tab_image *img);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `tab_image *` |  |  |

---

## Macros

<a id="tab_max_opens"></a>

### `TAB_MAX_OPENS`

`macro` | [include/tab.h:105](../../include/tab.h#L105)

```c
#define TAB_MAX_OPENS
```

---

<a id="tab_max_input"></a>

### `TAB_MAX_INPUT`

`macro` | [include/tab.h:207](../../include/tab.h#L207)

```c
#define TAB_MAX_INPUT
```

---

<a id="tab_job_input"></a>

### `TAB_JOB_INPUT`

`macro` | [include/tab.h:400](../../include/tab.h#L400)

```c
#define TAB_JOB_INPUT
```

Delivers one input event as a background job (spec/input_queue.md), like tab_tick_async.

Takes in->value on success or failure past the argument checks; TAB_ERR_BUSY leaves it. Its result has *was_tick == TAB_JOB_INPUT: a page, or for IQ_SUBMIT only default_prevented.

---

<a id="tab_max_cookies"></a>

### `TAB_MAX_COOKIES`

`macro` | [include/tab.h:412](../../include/tab.h#L412)

```c
#define TAB_MAX_COOKIES
```

The session's cookie jar behind document.cookie (spec/cookie.md; sf_document_cookie): asked with the parent's own URL of the page, the page of the tab it is in (NULL = itself) and, for a write, the assignment; malloc'd, NULL = none.

Asked only for a load granted network (allow.conf AND js.conf). Called from the thread running the operation. NULL (default): document.cookie is "".

---

<a id="tab_max_frame_names"></a>

### `TAB_MAX_FRAME_NAMES`

`macro` | [include/tab.h:450](../../include/tab.h#L450)

```c
#define TAB_MAX_FRAME_NAMES
```

The named windows an iframe document can reach (spec/frame_broker.md section 11): "<serial> <name>" of the frame itself on the first line, then "p <serial> <name>" / "t <serial> <name>" for the frames of its parent / of the top document.

Copied; sent with the next trusted load. NULL or over TAB_MAX_FRAME_NAMES => none.

---

<a id="tab_pointer_left_page"></a>

### `TAB_POINTER_LEFT_PAGE`

`macro` | [include/tab.h:527](../../include/tab.h#L527)

```c
#define TAB_POINTER_LEFT_PAGE
```

button of the last mouse event before the pointer leaves the page: the page's script sees -1, and :hover ends without waiting for the next element's event.

---

<a id="tab_anchor_replace"></a>

### `TAB_ANCHOR_REPLACE`

`macro` | [include/tab.h:604](../../include/tab.h#L604)

```c
#define TAB_ANCHOR_REPLACE
```

As tab_anchor_query; flags TAB_ANCHOR_REPLACE makes the page REPLACE its current history entry with push_url instead of adding one (location.replace('#x'), a fragment set while the document loads: spec/anchor.md 3b).

---
