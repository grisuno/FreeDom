# `src/frame_host.c`

> Source: [src/frame_host.c:1](../../src/frame_host.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

## Contents

- **Structs:** [`fh_job`](#fh_job), [`fh_slot`](#fh_slot), [`fh_host`](#fh_host), [`fh_doc`](#fh_doc)
- **Functions:** [`thread`](#thread), [`fh_new`](#fh_new), [`fh_set_policy`](#fh_set_policy), [`fh_set_extensions`](#fh_set_extensions), [`fh_set_cookie_jar`](#fh_set_cookie_jar), [`fh_set_layout`](#fh_set_layout), [`fh_set_text`](#fh_set_text), [`fh_set_media_decoder`](#fh_set_media_decoder), [`fh_set_media_engine`](#fh_set_media_engine), [`fh_free`](#fh_free), [`fh_count`](#fh_count), [`fh_window_uids`](#fh_window_uids), [`fh_name_url`](#fh_name_url), [`fh_set_async`](#fh_set_async), [`fh_apply_top`](#fh_apply_top), [`fh_set_geometry`](#fh_set_geometry), [`fh_tick`](#fh_tick), [`fh_generation`](#fh_generation), [`fh_console`](#fh_console), [`fh_frame_view`](#fh_frame_view), [`fh_engine_at`](#fh_engine_at), [`fh_frame_engine`](#fh_frame_engine), [`fh_frame_csp`](#fh_frame_csp), [`fh_frame_video`](#fh_frame_video), [`fh_set_window_hooks`](#fh_set_window_hooks), [`fh_frame_uid`](#fh_frame_uid), [`fh_window_url`](#fh_window_url), [`fh_window_tab`](#fh_window_tab), [`fh_window_click`](#fh_window_click), [`fh_window_click_at`](#fh_window_click_at), [`fh_window_mouse`](#fh_window_mouse), [`fh_window_key`](#fh_window_key), [`fh_set_port_hook`](#fh_set_port_hook), [`fh_window_busy`](#fh_window_busy), [`fh_window_event`](#fh_window_event)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source), [`FH_SERIAL_BASE`](#fh_serial_base), [`FH_SRCDOC`](#fh_srcdoc), [`FH_MAX_NAVS`](#fh_max_navs)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class fh_job
    <<struct>> fh_job
    class fh_job_mu
    <<type_alias>> fh_job_mu
    class fh_slot
    <<struct>> fh_slot
    class fh_host
    <<struct>> fh_host
    class fh_doc
    <<struct>> fh_doc
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_frame_host_c__fh_window_click(["fh_window_click"])
    n_src_frame_host_c__fh_window_click_at(["fh_window_click_at"])
    n_src_frame_host_c__thread(["thread"])
    n_src_tab_internal_h__fetched["tab_internal.fetched"]
    n_src_frame_host_c__fh_new(["fh_new"])
    n_include_frame_broker_h__fbk_init["frame_broker.fbk_init"]
    n_include_freebug_h__fb_buffer_init["freebug.fb_buffer_init"]
    n_include_req_meta_h__rqm_ask_own["req_meta.rqm_ask_own"]
    n_src_frame_host_c__fh_set_policy(["fh_set_policy"])
    n_include_req_meta_h__rqm_ask_free["req_meta.rqm_ask_free"]
    n_src_frame_host_c__fh_free(["fh_free"])
    n_include_freebug_h__fb_buffer_free["freebug.fb_buffer_free"]
    n_src_tab_parent_c__tab_click_at["tab_parent.tab_click_at"]
    n_src_frame_host_c__fh_window_mouse(["fh_window_mouse"])
    n_src_tab_parent_c__tab_dispatch_mouse["tab_parent.tab_dispatch_mouse"]
    n_src_frame_host_c__fh_window_key(["fh_window_key"])
    n_src_tab_parent_c__tab_dispatch_event["tab_parent.tab_dispatch_event"]
    n_src_frame_host_c__fh_window_event(["fh_window_event"])
    n_src_tab_parent_c__tab_ws_event["tab_parent.tab_ws_event"]
    n_src_frame_host_c__fh_window_click --> n_src_frame_host_c__fh_window_click_at
    n_src_frame_host_c__thread -.-> n_src_tab_internal_h__fetched
    n_src_frame_host_c__fh_new -.-> n_include_frame_broker_h__fbk_init
    n_src_frame_host_c__fh_new -.-> n_include_freebug_h__fb_buffer_init
    n_src_frame_host_c__fh_new -.-> n_include_req_meta_h__rqm_ask_own
    n_src_frame_host_c__fh_set_policy -.-> n_include_req_meta_h__rqm_ask_free
    n_src_frame_host_c__fh_set_policy -.-> n_include_req_meta_h__rqm_ask_own
    n_src_frame_host_c__fh_free -.-> n_include_freebug_h__fb_buffer_free
    n_src_frame_host_c__fh_free -.-> n_include_req_meta_h__rqm_ask_free
    n_src_frame_host_c__fh_window_click_at -.-> n_src_tab_parent_c__tab_click_at
    n_src_frame_host_c__fh_window_mouse -.-> n_src_tab_parent_c__tab_dispatch_mouse
    n_src_frame_host_c__fh_window_key -.-> n_src_tab_parent_c__tab_dispatch_event
    n_src_frame_host_c__fh_window_event -.-> n_src_tab_parent_c__tab_ws_event
```

## Structs

<a id="fh_job"></a>

### `fh_job`

`struct` | [src/frame_host.c:31](../../src/frame_host.c#L31)

```c
typedef struct fh_job
```

One frame load: fetch + confined worker + its first load.

Run inline (headless) or on its own thread (fh_set_async); `done`/`orphan` are guarded by mu. An orphaned job (frame closed or host freed while it ran) is freed by its own thread.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`mu`](#fh_job-mu) | type_alias | One frame load: fetch + confined worker + its first load. |

<a id="fh_job-mu"></a>

#### `fh_job.mu`

`type_alias` | [src/frame_host.c:31](../../src/frame_host.c#L31)

```c
typedef struct fh_job { pthread_mutex_t mu;
```

One frame load: fetch + confined worker + its first load.

Run inline (headless) or on its own thread (fh_set_async); `done`/`orphan` are guarded by mu. An orphaned job (frame closed or host freed while it ran) is freed by its own thread.

---

<a id="fh_slot"></a>

### `fh_slot`

`struct` | [src/frame_host.c:67](../../src/frame_host.c#L67)

```c
typedef struct fh_slot
```

---

<a id="fh_host"></a>

### `fh_host`

`struct` | [src/frame_host.c:95](../../src/frame_host.c#L95)

```c
struct fh_host
```

---

<a id="fh_doc"></a>

### `fh_doc`

`struct` | [src/frame_host.c:321](../../src/frame_host.c#L321)

```c
typedef struct fh_doc
```

What a frame's document is loaded with (owned).

---

## Functions

<a id="thread"></a>

### `thread`

`function` | [src/frame_host.c:29](../../src/frame_host.c#L29)

```c
* thread (fh_set_async);
```

**Returns:** `*`

*Calls:* [`fetched`](src.tab_internal.h.md#fetched)

---

<a id="fh_new"></a>

### `fh_new`

`function` | [src/frame_host.c:203](../../src/frame_host.c#L203)

```c
fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx, fh_top_msg_fn top_msg, void *top_ctx)
```

top_url: the trusted top document; fetch/fetch_ctx: the page's policy-gated subresource fetcher (used for the frame document and handed to each frame worker for its own XHR/fetch).

NULL on OOM or bad args.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `top_url` | `char *` |  |  |
| `fetch` | `tab_fetch_fn` |  |  |
| `fetch_ctx` | `void *` |  |  |
| `top_msg` | `fh_top_msg_fn` |  |  |
| `top_ctx` | `void *` |  |  |

**Returns:** `fh_host *`

> **Inherited:** Documentation from [`fh_new`](#fh_new) (include/frame_host.h:31).

*Calls:* [`fbk_init`](include.frame_broker.h.md#fbk_init), [`fb_buffer_init`](include.freebug.h.md#fb_buffer_init), [`rqm_ask_own`](include.req_meta.h.md#rqm_ask_own)

---

<a id="fh_set_policy"></a>

### `fh_set_policy`

`function` | [src/frame_host.c:217](../../src/frame_host.c#L217)

```c
int fh_set_policy(fh_host *h, const char *csp, int rpolicy)
```

The page's own policies and Referrer Policy, copied: they rule the frames it embeds.

0, or -1 (no memory: no frame loads).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `csp` | `char *` |  |  |
| `rpolicy` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fh_set_policy`](#fh_set_policy) (include/frame_host.h:40).

*Calls:* [`rqm_ask_free`](include.req_meta.h.md#rqm_ask_free), [`rqm_ask_own`](include.req_meta.h.md#rqm_ask_own)

---

<a id="fh_set_extensions"></a>

### `fh_set_extensions`

`function` | [src/frame_host.c:228](../../src/frame_host.c#L228)

```c
void fh_set_extensions(fh_host *h, const struct wxs_store *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `s` | `struct wxs_store *` |  |  |

---

<a id="fh_set_cookie_jar"></a>

### `fh_set_cookie_jar`

`function` | [src/frame_host.c:232](../../src/frame_host.c#L232)

```c
void fh_set_cookie_jar(fh_host *h, tab_cookie_fn fn)
```

The jar behind each frame's document.cookie (sf_document_cookie); NULL = none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `fn` | `tab_cookie_fn` |  |  |

> **Inherited:** Documentation from [`fh_set_cookie_jar`](#fh_set_cookie_jar) (include/frame_host.h:43).

---

<a id="fh_set_layout"></a>

### `fh_set_layout`

`function` | [src/frame_host.c:234](../../src/frame_host.c#L234)

```c
void fh_set_layout(fh_host *h, fh_layout_fn fn, void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `fn` | `fh_layout_fn` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="fh_set_text"></a>

### `fh_set_text`

`function` | [src/frame_host.c:240](../../src/frame_host.c#L240)

```c
void fh_set_text(fh_host *h, tab_text_fn fn)
```

Who shapes each frame's canvas text (tab_set_text); NULL = nobody.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `fn` | `tab_text_fn` |  |  |

> **Inherited:** Documentation from [`fh_set_text`](#fh_set_text) (include/frame_host.h:48).

---

<a id="fh_set_media_decoder"></a>

### `fh_set_media_decoder`

`function` | [src/frame_host.c:244](../../src/frame_host.c#L244)

```c
void fh_set_media_decoder(fh_host *h, tab_media_fn fn, tab_pcm_fn pcm)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `fn` | `tab_media_fn` |  |  |
| `pcm` | `tab_pcm_fn` |  |  |

---

<a id="fh_set_media_engine"></a>

### `fh_set_media_engine`

`function` | [src/frame_host.c:250](../../src/frame_host.c#L250)

```c
void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `open` | `fh_engine_open` |  |  |
| `close` | `fh_engine_close` |  |  |

---

<a id="fh_free"></a>

### `fh_free`

`function` | [src/frame_host.c:463](../../src/frame_host.c#L463)

```c
void fh_free(fh_host *h)
```

Closes every frame worker and frees the host; a frame still loading is abandoned (its thread closes its own worker when it ends), never waited for.

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |

> **Inherited:** Documentation from [`fh_free`](#fh_free) (include/frame_host.h:82).

*Calls:* [`fb_buffer_free`](include.freebug.h.md#fb_buffer_free), [`rqm_ask_free`](include.req_meta.h.md#rqm_ask_free)

---

<a id="fh_count"></a>

### `fh_count`

`function` | [src/frame_host.c:480](../../src/frame_host.c#L480)

```c
int fh_count(const fh_host *h)
```

Number of live frame workers (excludes the top).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fh_count`](#fh_count) (include/frame_host.h:98).

---

<a id="fh_window_uids"></a>

### `fh_window_uids`

`function` | [src/frame_host.c:487](../../src/frame_host.c#L487)

```c
size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap)
```

The window uids of the live frames (the top excluded, frames without one skipped), up to cap; returns how many were written.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `out` | `uint32_t *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`fh_window_uids`](#fh_window_uids) (include/frame_host.h:102).

---

<a id="fh_name_url"></a>

### `fh_name_url`

`function` `const` | [src/frame_host.c:634](../../src/frame_host.c#L634)

```c
const char *fh_name_url(const char *name)
```

How the painter names a frame: "3.1:https://…", the tokens its <iframe>s carry (data-fzf) from the tab's page down, so two frames of one address stay two (spec/frame_broker.md section 14).

Every [`url`](include.css_import.h.md#url) below takes such a name; a bare URL is the first frame loaded from it. fh_name_url is the address in a name, borrowed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`fh_name_url`](#fh_name_url) (include/frame_host.h:66).

---

<a id="fh_set_async"></a>

### `fh_set_async`

`function` | [src/frame_host.c:768](../../src/frame_host.c#L768)

```c
void fh_set_async(fh_host *h, int on)
```

on != 0: each FRAME_OPEN loads its frame on a background thread and fh_tick integrates it (spec/frame_broker.md section 4); the window turns it on, the headless export keeps loads synchronous.

Set before the first fh_apply_top.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `on` | `int` |  |  |

> **Inherited:** Documentation from [`fh_set_async`](#fh_set_async) (include/frame_host.h:37).

---

<a id="fh_apply_top"></a>

### `fh_apply_top`

`function` | [src/frame_host.c:911](../../src/frame_host.c#L911)

```c
void fh_apply_top(fh_host *h, const tab_page *page)
```

Processes the frame ops (kinds FRAME_OPEN/CLOSE/POST) among page->ws of the TOP document; other kinds are ignored.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `page` | `tab_page *` |  |  |

> **Inherited:** Documentation from [`fh_apply_top`](#fh_apply_top) (include/frame_host.h:86).

---

<a id="fh_set_geometry"></a>

### `fh_set_geometry`

`function` | [src/frame_host.c:955](../../src/frame_host.c#L955)

```c
int fh_set_geometry(fh_host *h, const char *url, const jg_table *g)
```

The painter's layout of the frame at url, as geometry for that frame's JS (spec/frame_broker.md section 9): copied and delivered before the frame's next tick, only when it changed.

Returns 1 when queued, 0 when identical to the last one, -1 when no live frame has that url.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `url` | `char *` |  |  |
| `g` | `jg_table *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fh_set_geometry`](#fh_set_geometry) (include/frame_host.h:95).

---

<a id="fh_tick"></a>

### `fh_tick`

`function` | [src/frame_host.c:989](../../src/frame_host.c#L989)

```c
int fh_tick(fh_host *h, int elapsed_ms)
```

Advances every frame's virtual clock by elapsed_ms and processes what they posted.

Returns the smallest pending frame timer in ms, or -1 when none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `elapsed_ms` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fh_tick`](#fh_tick) (include/frame_host.h:90).

---

<a id="fh_generation"></a>

### `fh_generation`

`function` | [src/frame_host.c:1010](../../src/frame_host.c#L1010)

```c
unsigned fh_generation(const fh_host *h)
```

Changes whenever any frame view appears, is replaced or goes away: repaint the frames then.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |

**Returns:** `unsigned`

> **Inherited:** Documentation from [`fh_generation`](#fh_generation) (include/frame_host.h:168).

---

<a id="fh_console"></a>

### `fh_console`

`function` `const` | [src/frame_host.c:1012](../../src/frame_host.c#L1012)

```c
const fb_buffer *fh_console(const fh_host *h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |

**Returns:** `fb_buffer *`

---

<a id="fh_frame_view"></a>

### `fh_frame_view`

`function` `const` | [src/frame_host.c:1014](../../src/frame_host.c#L1014)

```c
const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out)
```

Painting (spec/frame_broker.md section 5).

The document of the frame loaded from [`url`](include.css_import.h.md#url), as its confined worker last built it (NULL when no live frame has that URL); *t_out (optional) is that worker, which decodes the frame's own images. Both stay owned by the host and are valid until the next fh_apply_top/fh_tick/fh_free.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `url` | `char *` |  |  |
| `t_out` | `tab **` |  |  |

**Returns:** `pv_view *`

> **Inherited:** Documentation from [`fh_frame_view`](#fh_frame_view) (include/frame_host.h:108).

---

<a id="fh_engine_at"></a>

### `fh_engine_at`

`function` | [src/frame_host.c:1022](../../src/frame_host.c#L1022)

```c
void *fh_engine_at(const fh_host *h, int i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `i` | `int` |  |  |

**Returns:** `void *`

---

<a id="fh_frame_engine"></a>

### `fh_frame_engine`

`function` | [src/frame_host.c:1026](../../src/frame_host.c#L1026)

```c
void *fh_frame_engine(const fh_host *h, const char *url)
```

The engine of the frame loaded from url, NULL = none; and the i-th live frame's, i in [0, FBK_MAX_FRAMES).

Valid until the frame goes away.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `void *`

> **Inherited:** Documentation from [`fh_frame_engine`](#fh_frame_engine) (include/frame_host.h:77).

---

<a id="fh_frame_csp"></a>

### `fh_frame_csp`

`function` `const` | [src/frame_host.c:1031](../../src/frame_host.c#L1031)

```c
const char *fh_frame_csp(const fh_host *h, const char *url)
```

The policies of that frame's document (csp_match.h), NULL = none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`fh_frame_csp`](#fh_frame_csp) (include/frame_host.h:113).

---

<a id="fh_frame_video"></a>

### `fh_frame_video`

`function` `const` | [src/frame_host.c:1036](../../src/frame_host.c#L1036)

```c
const char *fh_frame_video(const fh_host *h, const char *url)
```

The stream the markup of the frame loaded from [`url`](include.css_import.h.md#url) names (spec/video_pick.md), NULL = none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`fh_frame_video`](#fh_frame_video) (include/frame_host.h:111).

---

<a id="fh_set_window_hooks"></a>

### `fh_set_window_hooks`

`function` | [src/frame_host.c:1043](../../src/frame_host.c#L1043)

```c
void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `uid` | `fh_uid_fn` |  |  |
| `sink` | `fh_win_fn` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="fh_frame_uid"></a>

### `fh_frame_uid`

`function` | [src/frame_host.c:1057](../../src/frame_host.c#L1057)

```c
uint32_t fh_frame_uid(const fh_host *h, const char *url)
```

The uid of the live frame loaded from url, or 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `uint32_t`

> **Inherited:** Documentation from [`fh_frame_uid`](#fh_frame_uid) (include/frame_host.h:127).

---

<a id="fh_window_url"></a>

### `fh_window_url`

`function` `const` | [src/frame_host.c:1062](../../src/frame_host.c#L1062)

```c
const char *fh_window_url(const fh_host *h, uint32_t uid)
```

The URL of live frame uid, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `uid` | `uint32_t` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`fh_window_url`](#fh_window_url) (include/frame_host.h:130).

---

<a id="fh_window_tab"></a>

### `fh_window_tab`

`function` | [src/frame_host.c:1067](../../src/frame_host.c#L1067)

```c
tab *fh_window_tab(const fh_host *h, uint32_t uid)
```

The tab of live frame uid (borrowed), or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `uid` | `uint32_t` |  |  |

**Returns:** `tab *`

> **Inherited:** Documentation from [`fh_window_tab`](#fh_window_tab) (include/frame_host.h:133).

---

<a id="fh_window_click"></a>

### `fh_window_click`

`function` | [src/frame_host.c:1072](../../src/frame_host.c#L1072)

```c
int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node)
```

A user click on node inside frame uid (a gesture).

0, or -1 for an unknown frame / dead worker.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `uid` | `uint32_t` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fh_window_click`](#fh_window_click) (include/frame_host.h:136).

*Calls:* [`fh_window_click_at`](#fh_window_click_at)

---

<a id="fh_window_click_at"></a>

### `fh_window_click_at`

`function` | [src/frame_host.c:1076](../../src/frame_host.c#L1076)

```c
int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y)
```

fh_window_click with the point in the frame's viewport (CSS px).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `uid` | `uint32_t` |  |  |
| `node` | `dom_node_id` |  |  |
| `client_x` | `int` |  |  |
| `client_y` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fh_window_click_at`](#fh_window_click_at) (include/frame_host.h:138).

*Calls:* [`tab_click_at`](src.tab_parent.c.md#tab_click_at)

*Called by:* [`fh_window_click`](#fh_window_click)

---

<a id="fh_window_mouse"></a>

### `fh_window_mouse`

`function` | [src/frame_host.c:1089](../../src/frame_host.c#L1089)

```c
int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types, int client_x, int client_y, int button)
```

Pointer events on node inside frame uid at frame-local (client_x, client_y): `types` is the comma-separated sequence one user action fires ("pointerdown,mousedown"; spec/js_dom.md 7d).

0, or -1 for an unknown frame / dead worker.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `uid` | `uint32_t` |  |  |
| `node` | `dom_node_id` |  |  |
| `types` | `char *` |  |  |
| `client_x` | `int` |  |  |
| `client_y` | `int` |  |  |
| `button` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fh_window_mouse`](#fh_window_mouse) (include/frame_host.h:143).

*Calls:* [`tab_dispatch_mouse`](src.tab_parent.c.md#tab_dispatch_mouse)

---

<a id="fh_window_key"></a>

### `fh_window_key`

`function` | [src/frame_host.c:1103](../../src/frame_host.c#L1103)

```c
int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text)
```

One key typed while frame uid holds the keyboard: to its document.activeElement (keydown, keypress, keyup; a text control edits itself). text is the character typed, "" for a named key.

0, or -1 for an unknown frame / dead worker.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `uid` | `uint32_t` |  |  |
| `key` | `char *` |  |  |
| `key_code` | `int` |  |  |
| `text` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fh_window_key`](#fh_window_key) (include/frame_host.h:149).

*Calls:* [`tab_dispatch_event`](src.tab_parent.c.md#tab_dispatch_event)

---

<a id="fh_set_port_hook"></a>

### `fh_set_port_hook`

`function` | [src/frame_host.c:1118](../../src/frame_host.c#L1118)

```c
void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid)
```

top_uid is the window uid of the top document (frames get theirs from the uid hook).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `fn` | `fh_port_fn` |  |  |
| `ctx` | `void *` |  |  |
| `top_uid` | `uint32_t` |  |  |

> **Inherited:** Documentation from [`fh_set_port_hook`](#fh_set_port_hook) (include/frame_host.h:165).

---

<a id="fh_window_busy"></a>

### `fh_window_busy`

`function` | [src/frame_host.c:1125](../../src/frame_host.c#L1125)

```c
int fh_window_busy(fh_host *h, uint32_t uid)
```

1 while frame uid is still running a job: an event delivered now would wait for it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `uid` | `uint32_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fh_window_busy`](#fh_window_busy) (include/frame_host.h:156).

---

<a id="fh_window_event"></a>

### `fh_window_event`

`function` | [src/frame_host.c:1130](../../src/frame_host.c#L1130)

```c
int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len)
```

Delivers a parent-routed event (TAB_WSE_WIN_MSG / TAB_WSE_WIN_CLOSED / TAB_WSE_PORT_MSG) into frame uid.

0 / -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `uid` | `uint32_t` |  |  |
| `kind` | `int` |  |  |
| `id` | `int` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fh_window_event`](#fh_window_event) (include/frame_host.h:153).

*Calls:* [`tab_ws_event`](src.tab_parent.c.md#tab_ws_event)

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/frame_host.c:1](../../src/frame_host.c#L1)

```c
#define _POSIX_C_SOURCE
```

---

<a id="fh_serial_base"></a>

### `FH_SERIAL_BASE`

`macro` | [src/frame_host.c:124](../../src/frame_host.c#L124)

```c
#define FH_SERIAL_BASE
```

---

<a id="fh_srcdoc"></a>

### `FH_SRCDOC`

`macro` | [src/frame_host.c:126](../../src/frame_host.c#L126)

```c
#define FH_SRCDOC
```

---

<a id="fh_max_navs"></a>

### `FH_MAX_NAVS`

`macro` | [src/frame_host.c:128](../../src/frame_host.c#L128)

```c
#define FH_MAX_NAVS
```

---
