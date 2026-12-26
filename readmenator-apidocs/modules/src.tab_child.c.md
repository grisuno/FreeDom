# `src/tab_child.c`

> Source: [src/tab_child.c:1](../../src/tab_child.c#L1) | language `c` | coverage 51.5% | [API index](../index.md)

## Contents

- **Functions:** [`child_cq`](#child_cq), [`child_now_us`](#child_now_us), [`child_sheets`](#child_sheets), [`child_state_drawn`](#child_state_drawn), [`child_state_stale`](#child_state_stale), [`child_pointer_state`](#child_pointer_state), [`child_reset_page`](#child_reset_page), [`child_computed_style`](#child_computed_style), [`child_cookie_forget`](#child_cookie_forget), [`child_cookie`](#child_cookie), [`child_fetch`](#child_fetch), [`fd_write_io`](#fd_write_io), [`child_text`](#child_text), [`child_media_frames`](#child_media_frames), [`child_media_pcm`](#child_media_pcm), [`child_mse`](#child_mse), [`child_net_drain`](#child_net_drain), [`child_start_parser_async`](#child_start_parser_async), [`child_sri_ok`](#child_sri_ok), [`prof_now_ms`](#prof_now_ms), [`prof_on`](#prof_on), [`prof_lap`](#prof_lap), [`run_js`](#run_js), [`child_load`](#child_load), [`buffer`](#buffer), [`FB_MAX_FILE_BYTES`](#fb_max_file_bytes), [`budget_remaining_ms`](#budget_remaining_ms), [`ctype_is_javascript`](#ctype_is_javascript), [`ctype_is_css`](#ctype_is_css), [`log_external_skip`](#log_external_skip), [`run`](#run)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_child_c__child_now_us(["child_now_us"])
    n_src_tab_child_c__prof_now_ms(["prof_now_ms"])
    n_src_tab_child_c__child_reset_page(["child_reset_page"])
    n_src_tab_child_c__child_cookie_forget(["child_cookie_forget"])
    n_src_tab_child_c__child_computed_style(["child_computed_style"])
    n_src_tab_child_c__child_sheets(["child_sheets"])
    n_src_tab_child_c__child_cookie(["child_cookie"])
    n_src_tab_child_c__prof_lap(["prof_lap"])
    n_src_tab_child_c__prof_on(["prof_on"])
    n_src_tab_child_c__child_load(["child_load"])
    n_src_tab_child_c__child_pointer_state(["child_pointer_state"])
    n_src_dom_c__dom_native_node["dom.dom_native_node"]
    n_src_tab_internal_h__child_base_forget["tab_internal.child_base_forget"]
    n_src_tab_internal_h__child_links_free["tab_internal.child_links_free"]
    n_src_tab_internal_h__child_motion_free["tab_internal.child_motion_free"]
    n_src_dom_c__dom_mutation_count["dom.dom_mutation_count"]
    n_src_tab_internal_h__tab_read_full["tab_internal.tab_read_full"]
    n_src_tab_internal_h__tab_write_full["tab_internal.tab_write_full"]
    n_src_tab_child_c__fd_write_io(["fd_write_io"])
    n_src_tab_child_c__child_text(["child_text"])
    n_src_tab_child_c__child_mse(["child_mse"])
    n_src_tab_child_c__child_net_drain(["child_net_drain"])
    n_src_js_fetch_c__jd_net_deliver["js_fetch.jd_net_deliver"]
    n_src_tab_internal_h__child_links_sync["tab_internal.child_links_sync"]
    n_src_tab_child_c__child_now_us --> n_src_tab_child_c__prof_now_ms
    n_src_tab_child_c__child_reset_page --> n_src_tab_child_c__child_cookie_forget
    n_src_tab_child_c__child_computed_style --> n_src_tab_child_c__child_sheets
    n_src_tab_child_c__child_cookie --> n_src_tab_child_c__child_cookie_forget
    n_src_tab_child_c__prof_lap --> n_src_tab_child_c__prof_now_ms
    n_src_tab_child_c__prof_lap --> n_src_tab_child_c__prof_on
    n_src_tab_child_c__child_load --> n_src_tab_child_c__child_now_us
    n_src_tab_child_c__child_load --> n_src_tab_child_c__child_reset_page
    n_src_tab_child_c__child_load --> n_src_tab_child_c__prof_lap
    n_src_tab_child_c__child_load --> n_src_tab_child_c__prof_now_ms
    n_src_tab_child_c__child_pointer_state -.-> n_src_dom_c__dom_native_node
    n_src_tab_child_c__child_reset_page -.-> n_src_tab_internal_h__child_base_forget
    n_src_tab_child_c__child_reset_page -.-> n_src_tab_internal_h__child_links_free
    n_src_tab_child_c__child_reset_page -.-> n_src_tab_internal_h__child_motion_free
    n_src_tab_child_c__child_computed_style -.-> n_src_dom_c__dom_mutation_count
    n_src_tab_child_c__child_computed_style -.-> n_src_dom_c__dom_native_node
    n_src_tab_child_c__child_cookie -.-> n_src_tab_internal_h__tab_read_full
    n_src_tab_child_c__child_cookie -.-> n_src_tab_internal_h__tab_write_full
    n_src_tab_child_c__fd_write_io -.-> n_src_tab_internal_h__tab_write_full
    n_src_tab_child_c__child_text -.-> n_src_tab_internal_h__tab_read_full
    n_src_tab_child_c__child_text -.-> n_src_tab_internal_h__tab_write_full
    n_src_tab_child_c__child_mse -.-> n_src_tab_internal_h__tab_write_full
    n_src_tab_child_c__child_net_drain -.-> n_src_js_fetch_c__jd_net_deliver
    n_src_tab_child_c__child_net_drain -.-> n_src_tab_internal_h__child_links_sync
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

<a id="child_now_us"></a>

### `child_now_us`

`function` | [src/tab_child.c:57](../../src/tab_child.c#L57)

```c
uint64_t child_now_us(void)
```

**Returns:** `uint64_t`

*Calls:* [`prof_now_ms`](#prof_now_ms)

*Called by:* [`child_load`](#child_load)

---

<a id="child_sheets"></a>

### `child_sheets`

`function` | [src/tab_child.c:61](../../src/tab_child.c#L61)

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

`function` | [src/tab_child.c:79](../../src/tab_child.c#L79)

```c
void child_state_drawn(child_state *cs, double ms)
```

A view was just derived with the current dynamic state, taking ms.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `ms` | `double` |  |  |

> **Inherited:** Documentation from [`child_state_drawn`](#child_state_drawn) (src/tab_internal.h:460).

---

<a id="child_state_stale"></a>

### `child_state_stale`

`function` | [src/tab_child.c:85](../../src/tab_child.c#L85)

```c
int child_state_stale(child_state *cs)
```

The dynamic state moved since, in a way the page's rules can show.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`child_state_stale`](#child_state_stale) (src/tab_internal.h:462).

---

<a id="child_pointer_state"></a>

### `child_pointer_state`

`function` | [src/tab_child.c:93](../../src/tab_child.c#L93)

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

> **Inherited:** Documentation from [`child_pointer_state`](#child_pointer_state) (src/tab_internal.h:464).

*Calls:* [`dom_native_node`](src.dom.c.md#dom_native_node)

---

<a id="child_reset_page"></a>

### `child_reset_page`

`function` | [src/tab_child.c:110](../../src/tab_child.c#L110)

```c
void child_reset_page(child_state *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

*Calls:* [`child_cookie_forget`](#child_cookie_forget), [`child_base_forget`](src.tab_internal.h.md#child_base_forget), [`child_links_free`](src.tab_internal.h.md#child_links_free), [`child_motion_free`](src.tab_internal.h.md#child_motion_free)

*Called by:* [`child_load`](#child_load)

---

<a id="child_computed_style"></a>

### `child_computed_style`

`function` | [src/tab_child.c:208](../../src/tab_child.c#L208)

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

`function` | [src/tab_child.c:342](../../src/tab_child.c#L342)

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

`function` `const` | [src/tab_child.c:346](../../src/tab_child.c#L346)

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

`function` | [src/tab_child.c:393](../../src/tab_child.c#L393)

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

`function` | [src/tab_child.c:409](../../src/tab_child.c#L409)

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

<a id="child_text"></a>

### `child_text`

`function` | [src/tab_child.c:412](../../src/tab_child.c#L412)

```c
int child_text(void *vctx, const cvt_req *q, const char *family, const char *text, cvt_metrics *m, float **path)
```

jc_text_fn: the trusted parent shapes; what comes back is checked before it is drawn.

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

*Calls:* [`tab_read_full`](src.tab_internal.h.md#tab_read_full), [`tab_write_full`](src.tab_internal.h.md#tab_write_full)

---

<a id="child_media_frames"></a>

### `child_media_frames`

`function` | [src/tab_child.c:441](../../src/tab_child.c#L441)

```c
int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)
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

<a id="child_media_pcm"></a>

### `child_media_pcm`

`function` | [src/tab_child.c:448](../../src/tab_child.c#L448)

```c
int child_media_pcm(void *vctx, const uint8_t *bytes, size_t len, mpc_set *out)
```

jau_decode_fn

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `bytes` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `mpc_set *` |  |  |

**Returns:** `int`

---

<a id="child_mse"></a>

### `child_mse`

`function` | [src/tab_child.c:455](../../src/tab_child.c#L455)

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

`function` | [src/tab_child.c:505](../../src/tab_child.c#L505)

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

`function` | [src/tab_child.c:564](../../src/tab_child.c#L564)

```c
int child_start_parser_async(child_state *cs, const char *src, const char *integrity)
```

Hands a parser-inserted <script async src> to the page's dynamic-script loader (js_dynscript __startParserAsync), with its integrity.

0 = handed over; -1 = not available (the caller fetches it the blocking way).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `src` | `char *` |  |  |
| `integrity` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`js_eval`](src.js_sandbox.c.md#js_eval), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="child_sri_ok"></a>

### `child_sri_ok`

`function` | [src/tab_child.c:588](../../src/tab_child.c#L588)

```c
int child_sri_ok(child_state *cs, const char *integrity, const char *body, size_t len, const char *url)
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

> **Inherited:** Documentation from [`child_sri_ok`](#child_sri_ok) (src/tab_internal.h:503).

*Calls:* [`sri_ok`](include.sri.h.md#sri_ok), [`fb_buffer_push`](src.freebug.c.md#fb_buffer_push)

---

<a id="prof_now_ms"></a>

### `prof_now_ms`

`function` | [src/tab_child.c:597](../../src/tab_child.c#L597)

```c
double prof_now_ms(void)
```

FREEDOM_JS_PROFILE=1: wall time of each worker load phase, on the worker's stderr.

**Returns:** `double`

*Called by:* [`child_load`](#child_load), [`child_now_us`](#child_now_us), [`prof_lap`](#prof_lap)

---

<a id="prof_on"></a>

### `prof_on`

`function` | [src/tab_child.c:602](../../src/tab_child.c#L602)

```c
int prof_on(void)
```

**Returns:** `int`

*Called by:* [`prof_lap`](#prof_lap)

---

<a id="prof_lap"></a>

### `prof_lap`

`function` | [src/tab_child.c:607](../../src/tab_child.c#L607)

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

`function` | [src/tab_child.c:618](../../src/tab_child.c#L618)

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

`function` | [src/tab_child.c:645](../../src/tab_child.c#L645)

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

*Calls:* [`jwa_install`](include.js_webauthn.h.md#jwa_install), [`dom_build`](src.dom.c.md#dom_build), [`hp_config_default`](src.html_parse.c.md#hp_config_default), [`hp_parse`](src.html_parse.c.md#hp_parse), [`jd_install`](src.js_dom.c.md#jd_install), [`jd_install_console`](src.js_dom.c.md#jd_install_console), [`jd_rebind`](src.js_dom.c.md#jd_rebind), [`jd_install_geolocation`](src.js_dom_ext.c.md#jd_install_geolocation), [`jd_install_indexeddb`](src.js_dom_ext.c.md#jd_install_indexeddb), [`je_install_canvas`](src.js_env.c.md#je_install_canvas), [`je_install_identity_trusted`](src.js_env.c.md#je_install_identity_trusted), [`jd_click_state_new`](src.js_events.c.md#jd_click_state_new) and 12 more

---

<a id="buffer"></a>

### `buffer`

`function` | [src/tab_child.c:719](../../src/tab_child.c#L719)

```c
* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of run_js so the REPL works on any page. */ fb_buffer_reset(&cs->log);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `member` | `stable child_state` |  |  |

**Returns:** `* the`

---

<a id="fb_max_file_bytes"></a>

### `FB_MAX_FILE_BYTES`

`function` | [src/tab_child.c:760](../../src/tab_child.c#L760)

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

`function` | [src/tab_child.c:790](../../src/tab_child.c#L790)

```c
uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)
```

Milliseconds of `budget_ms` still left since `start` (CLOCK_MONOTONIC), 0 if spent.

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

`function` | [src/tab_child.c:804](../../src/tab_child.c#L804)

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

`function` | [src/tab_child.c:813](../../src/tab_child.c#L813)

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

`function` | [src/tab_child.c:821](../../src/tab_child.c#L821)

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

`function` | [src/tab_child.c:834](../../src/tab_child.c#L834)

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
