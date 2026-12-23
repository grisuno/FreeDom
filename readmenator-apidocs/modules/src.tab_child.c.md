# `src/tab_child.c`

> Source: [src/tab_child.c:1](../../src/tab_child.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`child_cq`](#child_cq), [`child_sheets`](#child_sheets), [`child_state_drawn`](#child_state_drawn), [`child_state_stale`](#child_state_stale), [`child_pointer_state`](#child_pointer_state), [`child_reset_page`](#child_reset_page), [`child_computed_style`](#child_computed_style), [`child_cookie_forget`](#child_cookie_forget), [`child_cookie`](#child_cookie), [`child_fetch`](#child_fetch), [`fd_write_io`](#fd_write_io), [`child_media_frames`](#child_media_frames), [`child_mse`](#child_mse), [`child_net_drain`](#child_net_drain), [`child_start_parser_async`](#child_start_parser_async), [`prof_now_ms`](#prof_now_ms), [`prof_on`](#prof_on), [`prof_lap`](#prof_lap), [`run_js`](#run_js), [`child_load`](#child_load), [`buffer`](#buffer), [`write_view`](#write_view), [`FB_MAX_FILE_BYTES`](#fb_max_file_bytes), [`budget_remaining_ms`](#budget_remaining_ms), [`ctype_is_javascript`](#ctype_is_javascript), [`ctype_is_css`](#ctype_is_css), [`log_external_skip`](#log_external_skip), [`run`](#run)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_child_c__child_reset_page(["child_reset_page"])
    n_src_tab_child_c__child_cookie_forget(["child_cookie_forget"])
    n_src_tab_child_c__child_computed_style(["child_computed_style"])
    n_src_tab_child_c__child_sheets(["child_sheets"])
    n_src_tab_child_c__child_cookie(["child_cookie"])
    n_src_tab_child_c__prof_lap(["prof_lap"])
    n_src_tab_child_c__prof_now_ms(["prof_now_ms"])
    n_src_tab_child_c__prof_on(["prof_on"])
    n_src_tab_child_c__child_load(["child_load"])
    n_src_tab_child_c__child_pointer_state(["child_pointer_state"])
    n_src_dom_c__dom_native_node["dom.dom_native_node"]
    n_src_tab_internal_h__child_links_free["tab_internal.child_links_free"]
    n_src_dom_c__dom_mutation_count["dom.dom_mutation_count"]
    n_src_tab_internal_h__tab_read_full["tab_internal.tab_read_full"]
    n_src_tab_internal_h__tab_write_full["tab_internal.tab_write_full"]
    n_src_tab_child_c__fd_write_io(["fd_write_io"])
    n_src_tab_child_c__child_media_frames(["child_media_frames"])
    n_src_tab_child_c__child_mse(["child_mse"])
    n_src_tab_child_c__child_net_drain(["child_net_drain"])
    n_src_js_fetch_c__jd_net_deliver["js_fetch.jd_net_deliver"]
    n_src_tab_internal_h__child_links_sync["tab_internal.child_links_sync"]
    n_src_tab_child_c__child_start_parser_async(["child_start_parser_async"])
    n_src_js_sandbox_c__js_eval["js_sandbox.js_eval"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_tab_child_c__run_js(["run_js"])
    n_src_dom_c__dom_build["dom.dom_build"]
    n_src_tab_child_c__child_reset_page --> n_src_tab_child_c__child_cookie_forget
    n_src_tab_child_c__child_computed_style --> n_src_tab_child_c__child_sheets
    n_src_tab_child_c__child_cookie --> n_src_tab_child_c__child_cookie_forget
    n_src_tab_child_c__prof_lap --> n_src_tab_child_c__prof_now_ms
    n_src_tab_child_c__prof_lap --> n_src_tab_child_c__prof_on
    n_src_tab_child_c__child_load --> n_src_tab_child_c__child_reset_page
    n_src_tab_child_c__child_load --> n_src_tab_child_c__prof_lap
    n_src_tab_child_c__child_load --> n_src_tab_child_c__prof_now_ms
    n_src_tab_child_c__child_pointer_state -.-> n_src_dom_c__dom_native_node
    n_src_tab_child_c__child_reset_page -.-> n_src_tab_internal_h__child_links_free
    n_src_tab_child_c__child_computed_style -.-> n_src_dom_c__dom_mutation_count
    n_src_tab_child_c__child_computed_style -.-> n_src_dom_c__dom_native_node
    n_src_tab_child_c__child_cookie -.-> n_src_tab_internal_h__tab_read_full
    n_src_tab_child_c__child_cookie -.-> n_src_tab_internal_h__tab_write_full
    n_src_tab_child_c__fd_write_io -.-> n_src_tab_internal_h__tab_write_full
    n_src_tab_child_c__child_media_frames -.-> n_src_tab_internal_h__tab_write_full
    n_src_tab_child_c__child_mse -.-> n_src_tab_internal_h__tab_write_full
    n_src_tab_child_c__child_net_drain -.-> n_src_js_fetch_c__jd_net_deliver
    n_src_tab_child_c__child_net_drain -.-> n_src_tab_internal_h__child_links_sync
    n_src_tab_child_c__child_net_drain -.-> n_src_tab_internal_h__tab_read_full
    n_src_tab_child_c__child_net_drain -.-> n_src_tab_internal_h__tab_write_full
    n_src_tab_child_c__child_start_parser_async -.-> n_src_js_sandbox_c__js_eval
    n_src_tab_child_c__child_start_parser_async -.-> n_src_wamr_glue_c__memcpy
    n_src_tab_child_c__run_js -.-> n_src_dom_c__dom_build
```

## Functions

<a id="child_cq"></a>

### `child_cq`

`function` | [src/tab_child.c:31](../../src/tab_child.c#L31)

```c
pv_cq_src *child_cq(child_state *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `pv_cq_src *`

---

<a id="child_sheets"></a>

### `child_sheets`

`function` | [src/tab_child.c:57](../../src/tab_child.c#L57)

```c
shc_cache *child_sheets(child_state *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `shc_cache *`

*Called by:* [`child_computed_style`](#child_computed_style)

---

<a id="child_state_drawn"></a>

### `child_state_drawn`

`function` | [src/tab_child.c:72](../../src/tab_child.c#L72)

```c
void child_state_drawn(child_state *cs, double ms)
```

A view was just derived with the current dynamic state, taking ms.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `ms` | `double` |  |  |

> **Inherited:** Documentation from [`child_state_drawn`](#child_state_drawn) (src/tab_internal.h:415).

---

<a id="child_state_stale"></a>

### `child_state_stale`

`function` | [src/tab_child.c:78](../../src/tab_child.c#L78)

```c
int child_state_stale(child_state *cs)
```

The dynamic state moved since, in a way the page's rules can show.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`child_state_stale`](#child_state_stale) (src/tab_internal.h:417).

---

<a id="child_pointer_state"></a>

### `child_pointer_state`

`function` | [src/tab_child.c:86](../../src/tab_child.c#L86)

```c
void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last)
```

A mouse operation's effect on :hover/:active. last: the pointer left the page (no over follows).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `events` | `char *` |  |  |
| `node` | `dom_node_id` |  |  |
| `last` | `int` |  |  |

> **Inherited:** Documentation from [`child_pointer_state`](#child_pointer_state) (src/tab_internal.h:419).

*Calls:* [`dom_native_node`](src.dom.c.md#dom_native_node)

---

<a id="child_reset_page"></a>

### `child_reset_page`

`function` | [src/tab_child.c:103](../../src/tab_child.c#L103)

```c
void child_reset_page(child_state *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

*Calls:* [`child_cookie_forget`](#child_cookie_forget), [`child_links_free`](src.tab_internal.h.md#child_links_free)

*Called by:* [`child_load`](#child_load)

---

<a id="child_computed_style"></a>

### `child_computed_style`

`function` | [src/tab_child.c:192](../../src/tab_child.c#L192)

```c
int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited, int *item)
```

Element h's style from the page's CURRENT cascade (spec/js_computed_style.md).

The retained sheet is a snapshot, so it is rebuilt when its inputs changed (a script added a <style>, flipped a root theme class). 0 on success, -1 when any piece is missing.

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

*Calls:* [`dom_mutation_count`](src.dom.c.md#dom_mutation_count), [`dom_native_node`](src.dom.c.md#dom_native_node), [`child_sheets`](#child_sheets)

---

<a id="child_cookie_forget"></a>

### `child_cookie_forget`

`function` | [src/tab_child.c:301](../../src/tab_child.c#L301)

```c
void child_cookie_forget(child_state *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

*Called by:* [`child_cookie`](#child_cookie), [`child_reset_page`](#child_reset_page)

---

<a id="child_cookie"></a>

### `child_cookie`

`function` `const` | [src/tab_child.c:305](../../src/tab_child.c#L305)

```c
const char *child_cookie(void *vctx, const char *set)
```

jck_fn: one answer serves until something may change the jar (a write, a response, the next operation); outside the network window the last one is all there is.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `set` | `char *` |  |  |

**Returns:** `char *`

*Calls:* [`child_cookie_forget`](#child_cookie_forget), [`tab_read_full`](src.tab_internal.h.md#tab_read_full), [`tab_write_full`](src.tab_internal.h.md#tab_write_full)

---

<a id="child_fetch"></a>

### `child_fetch`

`function` | [src/tab_child.c:352](../../src/tab_child.c#L352)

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

---

<a id="fd_write_io"></a>

### `fd_write_io`

`function` | [src/tab_child.c:368](../../src/tab_child.c#L368)

```c
int fd_write_io(void *c, void *buf, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `void *` |  |  |
| `buf` | `void *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`tab_write_full`](src.tab_internal.h.md#tab_write_full)

---

<a id="child_media_frames"></a>

### `child_media_frames`

`function` | [src/tab_child.c:373](../../src/tab_child.c#L373)

```c
int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)
```

jm_frames_fn: the media bytes go to the trusted parent, which decodes them in the isolated decoder process; the reply is validated frame by frame (mf_read).

Same window and quota as a subrequest.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `bytes` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `mf_set *` |  |  |

**Returns:** `int`

*Calls:* [`tab_write_full`](src.tab_internal.h.md#tab_write_full)

---

<a id="child_mse"></a>

### `child_mse`

`function` | [src/tab_child.c:387](../../src/tab_child.c#L387)

```c
int child_mse(void *vctx, const mw_req *q, mw_rep *rep)
```

jme_request_fn: one MediaSource request to the trusted parent (spec/mse.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `q` | `mw_req *` |  |  |
| `rep` | `mw_rep *` |  |  |

**Returns:** `int`

*Calls:* [`tab_write_full`](src.tab_internal.h.md#tab_write_full)

---

<a id="child_net_drain"></a>

### `child_net_drain`

`function` | [src/tab_child.c:437](../../src/tab_child.c#L437)

```c
void child_net_drain(child_state *cs, int settle_ms)
```

Delivers the deferred replies that arrive within settle_ms (all rounds share it; 0 = only what is already finished).

What is still in flight stays pending for a later tick.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `settle_ms` | `int` |  |  |

*Calls:* [`jd_net_deliver`](src.js_fetch.c.md#jd_net_deliver), [`child_links_sync`](src.tab_internal.h.md#child_links_sync), [`tab_read_full`](src.tab_internal.h.md#tab_read_full), [`tab_write_full`](src.tab_internal.h.md#tab_write_full)

---

<a id="child_start_parser_async"></a>

### `child_start_parser_async`

`function` | [src/tab_child.c:483](../../src/tab_child.c#L483)

```c
int child_start_parser_async(child_state *cs, const char *src)
```

Hands a parser-inserted <script async src> to the page's dynamic-script loader (js_dom_ext __startParserAsync).

The src travels as a JS string literal: every byte outside [A-Za-z0-9] is escaped (\xHH below 0x80, %HH above, which is what a URL means by it), so no src can close the literal. 0 = handed over; -1 = not available (the caller fetches it the blocking way).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `src` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`js_eval`](src.js_sandbox.c.md#js_eval), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="prof_now_ms"></a>

### `prof_now_ms`

`function` | [src/tab_child.c:518](../../src/tab_child.c#L518)

```c
double prof_now_ms(void)
```

FREEDOM_JS_PROFILE=1: wall time of each worker load phase, on the worker's stderr.

**Returns:** `double`

*Called by:* [`child_load`](#child_load), [`prof_lap`](#prof_lap)

---

<a id="prof_on"></a>

### `prof_on`

`function` | [src/tab_child.c:523](../../src/tab_child.c#L523)

```c
int prof_on(void)
```

**Returns:** `int`

*Called by:* [`prof_lap`](#prof_lap)

---

<a id="prof_lap"></a>

### `prof_lap`

`function` | [src/tab_child.c:528](../../src/tab_child.c#L528)

```c
void prof_lap(const char *what, double *t0)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `what` | `char *` |  |  |
| `t0` | `double *` |  |  |

*Calls:* [`prof_now_ms`](#prof_now_ms), [`prof_on`](#prof_on)

*Called by:* [`child_load`](#child_load)

---

<a id="run_js"></a>

### `run_js`

`function` | [src/tab_child.c:539](../../src/tab_child.c#L539)

```c
* regardless of run_js (a no-JS load simply never records a request). */ /* Installs the page-ind...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `request` | `a no-JS load simply never records a` |  |  |

**Returns:** `* regardless of`

*Calls:* [`dom_build`](src.dom.c.md#dom_build), [`hp_config_default`](src.html_parse.c.md#hp_config_default), [`hp_parse`](src.html_parse.c.md#hp_parse), [`jd_install`](src.js_dom.c.md#jd_install), [`jn_seal`](src.js_native.c.md#jn_seal), [`js_context_new`](src.js_sandbox.c.md#js_context_new), [`child_prepare_js`](src.tab_internal.h.md#child_prepare_js)

---

<a id="child_load"></a>

### `child_load`

`function` | [src/tab_child.c:566](../../src/tab_child.c#L566)

```c
int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url)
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

*Calls:* [`jwa_install`](include.js_webauthn.h.md#jwa_install), [`dom_build`](src.dom.c.md#dom_build), [`hp_config_default`](src.html_parse.c.md#hp_config_default), [`hp_parse`](src.html_parse.c.md#hp_parse), [`jd_install`](src.js_dom.c.md#jd_install), [`jd_install_console`](src.js_dom.c.md#jd_install_console), [`jd_rebind`](src.js_dom.c.md#jd_rebind), [`jd_install_geolocation`](src.js_dom_ext.c.md#jd_install_geolocation), [`jd_install_indexeddb`](src.js_dom_ext.c.md#jd_install_indexeddb), [`je_install_canvas`](src.js_env.c.md#je_install_canvas), [`je_install_identity_trusted`](src.js_env.c.md#je_install_identity_trusted), [`jd_click_state_new`](src.js_events.c.md#jd_click_state_new) and 11 more

---

<a id="buffer"></a>

### `buffer`

`function` | [src/tab_child.c:635](../../src/tab_child.c#L635)

```c
* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of run_js so the REPL works on any page. */ fb_buffer_reset(&cs->log);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `member` | `stable child_state` |  |  |

**Returns:** `* the`

---

<a id="write_view"></a>

### `write_view`

`function` | [src/tab_child.c:695](../../src/tab_child.c#L695)

```c
int write_view(int wfd, const pv_view *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `v` | `pv_view *` |  |  |

**Returns:** `int`

*Calls:* [`tab_wflush`](src.tab_internal.h.md#tab_wflush)

---

<a id="fb_max_file_bytes"></a>

### `FB_MAX_FILE_BYTES`

`function` | [src/tab_child.c:1183](../../src/tab_child.c#L1183)

```c
* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify * the stream. ...
```

A stored source name is truncated to this many bytes (NUL excluded).

It is not counted against FB_MAX_TOTAL_BYTES: entries are capped, so total file memory is bounded at FB_MAX_ENTRIES * FB_MAX_FILE_BYTES regardless.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `all` | `the buffer enforces` |  |  |

**Returns:** `*`

> **Inherited:** Documentation from [`FB_MAX_FILE_BYTES`](#fb_max_file_bytes) (include/freebug.h:62).

*Calls:* [`tab_write_full`](src.tab_internal.h.md#tab_write_full), [`write_console`](src.tab_internal.h.md#write_console)

---

<a id="budget_remaining_ms"></a>

### `budget_remaining_ms`

`function` | [src/tab_child.c:1213](../../src/tab_child.c#L1213)

```c
uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)
```

Milliseconds of `budget_ms` still left since [`start`](include.video_controls.h.md#start) (CLOCK_MONOTONIC), 0 if spent.

Used to share one page-wide JS budget across the inline scripts run individually.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `start` | `struct timespec *` |  |  |
| `budget_ms` | `uint64_t` |  |  |

**Returns:** `uint64_t`

---

<a id="ctype_is_javascript"></a>

### `ctype_is_javascript`

`function` | [src/tab_child.c:1227](../../src/tab_child.c#L1227)

```c
int ctype_is_javascript(const char *ctype)
```

Content-Type gate for an external script's response (anti type-confusion, fail closed for real content types): accept a missing/empty type -- classic-script behaviour -- or one containing "javascript"/"ecmascript"; refuse anything else, so an HTML error page or a JSON body is never evaluated as script.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctype` | `char *` |  |  |

**Returns:** `int`

---

<a id="ctype_is_css"></a>

### `ctype_is_css`

`function` | [src/tab_child.c:1236](../../src/tab_child.c#L1236)

```c
int ctype_is_css(const char *ctype)
```

Content-Type gate for an external stylesheet (Hito 27), same shape as the script gate: a missing/empty type is accepted, anything else must mention "css" -- an HTML 404 page or a script body is never parsed as a sheet.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctype` | `char *` |  |  |

**Returns:** `int`

---

<a id="log_external_skip"></a>

### `log_external_skip`

`function` | [src/tab_child.c:1244](../../src/tab_child.c#L1244)

```c
void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src)
```

Freebug note about an external subresource (script/stylesheet) that was not used (skipped or refused).

The raw hostile src is bounded by the message buffer; freebug caps the entry.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `log` | `fb_buffer *` |  |  |
| `kind` | `char *` |  |  |
| `why` | `char *` |  |  |
| `src` | `char *` |  |  |

*Calls:* [`fb_buffer_push`](src.freebug.c.md#fb_buffer_push)

---

<a id="run"></a>

### `run`

`function` | [src/tab_child.c:1257](../../src/tab_child.c#L1257)

```c
* already contains a PV_VIDEO run (avoids duplicates on repeated injection). * Call after every ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `injection` | `avoids duplicates on repeated` |  |  |

**Returns:** `* already contains a PV_VIDEO`

*Calls:* [`pv_append_video`](src.page_view.c.md#pv_append_video), [`inject_video_into_view`](src.tab_internal.h.md#inject_video_into_view)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/tab_child.c:6](../../src/tab_child.c#L6)

```c
#define _GNU_SOURCE
```

---
