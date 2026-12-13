# `src/frame_host.c`

> Source: [src/frame_host.c:1](../../src/frame_host.c#L1) | language `c` | coverage 72.4% | [API index](../index.md)

## Contents

- **Structs:** [`fh_job`](#fh_job), [`fh_slot`](#fh_slot), [`fh_host`](#fh_host)
- **Functions:** [`thread`](#thread), [`fh_new`](#fh_new), [`fh_set_media_decoder`](#fh_set_media_decoder), [`fh_free`](#fh_free), [`fh_count`](#fh_count), [`fh_set_async`](#fh_set_async), [`fh_apply_top`](#fh_apply_top), [`fh_set_geometry`](#fh_set_geometry), [`fh_tick`](#fh_tick), [`fh_generation`](#fh_generation), [`fh_console`](#fh_console), [`fh_frame_view`](#fh_frame_view), [`fh_frame_video`](#fh_frame_video), [`fh_set_window_hooks`](#fh_set_window_hooks), [`fh_frame_uid`](#fh_frame_uid), [`fh_window_url`](#fh_window_url), [`fh_window_click`](#fh_window_click), [`fh_window_click_at`](#fh_window_click_at), [`fh_window_mouse`](#fh_window_mouse), [`fh_window_key`](#fh_window_key), [`fh_set_port_hook`](#fh_set_port_hook), [`fh_window_event`](#fh_window_event)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source), [`FH_SERIAL_BASE`](#fh_serial_base)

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
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_frame_host_c__fh_window_click(["fh_window_click"])
    n_src_frame_host_c__fh_window_click_at(["fh_window_click_at"])
    n_src_frame_host_c__fh_new(["fh_new"])
    n_include_frame_broker_h__fbk_init["frame_broker.fbk_init"]
    n_include_freebug_h__fb_buffer_init["freebug.fb_buffer_init"]
    n_src_frame_host_c__fh_free(["fh_free"])
    n_include_freebug_h__fb_buffer_free["freebug.fb_buffer_free"]
    n_src_frame_host_c__fh_set_geometry(["fh_set_geometry"])
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp"]
    n_src_frame_host_c__fh_frame_view(["fh_frame_view"])
    n_src_frame_host_c__fh_frame_video(["fh_frame_video"])
    n_src_frame_host_c__fh_frame_uid(["fh_frame_uid"])
    n_src_tab_parent_c__tab_click_at["tab_parent.tab_click_at"]
    n_src_frame_host_c__fh_window_mouse(["fh_window_mouse"])
    n_src_tab_parent_c__tab_dispatch_mouse["tab_parent.tab_dispatch_mouse"]
    n_src_frame_host_c__fh_window_key(["fh_window_key"])
    n_src_tab_parent_c__tab_dispatch_event["tab_parent.tab_dispatch_event"]
    n_src_frame_host_c__fh_window_event(["fh_window_event"])
    n_src_tab_parent_c__tab_ws_event["tab_parent.tab_ws_event"]
    n_src_frame_host_c__fh_window_click --> n_src_frame_host_c__fh_window_click_at
    n_src_frame_host_c__fh_new -.-> n_include_frame_broker_h__fbk_init
    n_src_frame_host_c__fh_new -.-> n_include_freebug_h__fb_buffer_init
    n_src_frame_host_c__fh_free -.-> n_include_freebug_h__fb_buffer_free
    n_src_frame_host_c__fh_set_geometry -.-> n_gui_bui_tabs_c__strcmp
    n_src_frame_host_c__fh_frame_view -.-> n_gui_bui_tabs_c__strcmp
    n_src_frame_host_c__fh_frame_video -.-> n_gui_bui_tabs_c__strcmp
    n_src_frame_host_c__fh_frame_uid -.-> n_gui_bui_tabs_c__strcmp
    n_src_frame_host_c__fh_window_click_at -.-> n_src_tab_parent_c__tab_click_at
    n_src_frame_host_c__fh_window_mouse -.-> n_src_tab_parent_c__tab_dispatch_mouse
    n_src_frame_host_c__fh_window_key -.-> n_src_tab_parent_c__tab_dispatch_event
    n_src_frame_host_c__fh_window_event -.-> n_src_tab_parent_c__tab_ws_event
```

## Structs

<a id="fh_job"></a>

### `fh_job`

`struct` | [src/frame_host.c:23](../../src/frame_host.c#L23)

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

`type_alias` | [src/frame_host.c:23](../../src/frame_host.c#L23)

```c
typedef struct fh_job { pthread_mutex_t mu;
```

One frame load: fetch + confined worker + its first load.

Run inline (headless) or on its own thread (fh_set_async); `done`/`orphan` are guarded by mu. An orphaned job (frame closed or host freed while it ran) is freed by its own thread.

---

<a id="fh_slot"></a>

### `fh_slot`

`struct` | [src/frame_host.c:40](../../src/frame_host.c#L40)

```c
typedef struct fh_slot
```

---

<a id="fh_host"></a>

### `fh_host`

`struct` | [src/frame_host.c:59](../../src/frame_host.c#L59)

```c
struct fh_host
```

---

## Functions

<a id="thread"></a>

### `thread`

`function` | [src/frame_host.c:21](../../src/frame_host.c#L21)

```c
* thread (fh_set_async);
```

**Returns:** `*`

---

<a id="fh_new"></a>

### `fh_new`

`function` | [src/frame_host.c:126](../../src/frame_host.c#L126)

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

*Calls:* [`fbk_init`](include.frame_broker.h.md#fbk_init), [`fb_buffer_init`](include.freebug.h.md#fb_buffer_init)

---

<a id="fh_set_media_decoder"></a>

### `fh_set_media_decoder`

`function` | [src/frame_host.c:139](../../src/frame_host.c#L139)

```c
void fh_set_media_decoder(fh_host *h, tab_media_fn fn)
```

Each frame worker's video-frame decoder (tab_set_media_decoder); NULL = none.

Set before the first fh_apply_top.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `fn` | `tab_media_fn` |  |  |

> **Inherited:** Documentation from [`fh_set_media_decoder`](#fh_set_media_decoder) (include/frame_host.h:41).

---

<a id="fh_free"></a>

### `fh_free`

`function` | [src/frame_host.c:244](../../src/frame_host.c#L244)

```c
void fh_free(fh_host *h)
```

Closes every frame worker and frees the host; a frame still loading is abandoned (its thread closes its own worker when it ends), never waited for.

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |

> **Inherited:** Documentation from [`fh_free`](#fh_free) (include/frame_host.h:45).

*Calls:* [`fb_buffer_free`](include.freebug.h.md#fb_buffer_free)

---

<a id="fh_count"></a>

### `fh_count`

`function` | [src/frame_host.c:259](../../src/frame_host.c#L259)

```c
int fh_count(const fh_host *h)
```

Number of live frame workers (excludes the top).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fh_count`](#fh_count) (include/frame_host.h:61).

---

<a id="fh_set_async"></a>

### `fh_set_async`

`function` | [src/frame_host.c:408](../../src/frame_host.c#L408)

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

`function` | [src/frame_host.c:536](../../src/frame_host.c#L536)

```c
void fh_apply_top(fh_host *h, const tab_page *page)
```

Processes the frame ops (kinds FRAME_OPEN/CLOSE/POST) among page->ws of the TOP document; other kinds are ignored.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `page` | `tab_page *` |  |  |

> **Inherited:** Documentation from [`fh_apply_top`](#fh_apply_top) (include/frame_host.h:49).

---

<a id="fh_set_geometry"></a>

### `fh_set_geometry`

`function` | [src/frame_host.c:579](../../src/frame_host.c#L579)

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

> **Inherited:** Documentation from [`fh_set_geometry`](#fh_set_geometry) (include/frame_host.h:58).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp)

---

<a id="fh_tick"></a>

### `fh_tick`

`function` | [src/frame_host.c:602](../../src/frame_host.c#L602)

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

> **Inherited:** Documentation from [`fh_tick`](#fh_tick) (include/frame_host.h:53).

---

<a id="fh_generation"></a>

### `fh_generation`

`function` | [src/frame_host.c:622](../../src/frame_host.c#L622)

```c
unsigned fh_generation(const fh_host *h)
```

Changes whenever any frame view appears, is replaced or goes away: repaint the frames then.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |

**Returns:** `unsigned`

> **Inherited:** Documentation from [`fh_generation`](#fh_generation) (include/frame_host.h:119).

---

<a id="fh_console"></a>

### `fh_console`

`function` `const` | [src/frame_host.c:624](../../src/frame_host.c#L624)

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

`function` `const` | [src/frame_host.c:626](../../src/frame_host.c#L626)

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

> **Inherited:** Documentation from [`fh_frame_view`](#fh_frame_view) (include/frame_host.h:67).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp)

---

<a id="fh_frame_video"></a>

### `fh_frame_video`

`function` `const` | [src/frame_host.c:640](../../src/frame_host.c#L640)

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

> **Inherited:** Documentation from [`fh_frame_video`](#fh_frame_video) (include/frame_host.h:70).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp)

---

<a id="fh_set_window_hooks"></a>

### `fh_set_window_hooks`

`function` | [src/frame_host.c:652](../../src/frame_host.c#L652)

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

`function` | [src/frame_host.c:666](../../src/frame_host.c#L666)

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

> **Inherited:** Documentation from [`fh_frame_uid`](#fh_frame_uid) (include/frame_host.h:84).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp)

---

<a id="fh_window_url"></a>

### `fh_window_url`

`function` `const` | [src/frame_host.c:674](../../src/frame_host.c#L674)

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

> **Inherited:** Documentation from [`fh_window_url`](#fh_window_url) (include/frame_host.h:87).

---

<a id="fh_window_click"></a>

### `fh_window_click`

`function` | [src/frame_host.c:679](../../src/frame_host.c#L679)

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

> **Inherited:** Documentation from [`fh_window_click`](#fh_window_click) (include/frame_host.h:90).

*Calls:* [`fh_window_click_at`](#fh_window_click_at)

---

<a id="fh_window_click_at"></a>

### `fh_window_click_at`

`function` | [src/frame_host.c:683](../../src/frame_host.c#L683)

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

> **Inherited:** Documentation from [`fh_window_click_at`](#fh_window_click_at) (include/frame_host.h:92).

*Calls:* [`tab_click_at`](src.tab_parent.c.md#tab_click_at)

*Called by:* [`fh_window_click`](#fh_window_click)

---

<a id="fh_window_mouse"></a>

### `fh_window_mouse`

`function` | [src/frame_host.c:696](../../src/frame_host.c#L696)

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

> **Inherited:** Documentation from [`fh_window_mouse`](#fh_window_mouse) (include/frame_host.h:97).

*Calls:* [`tab_dispatch_mouse`](src.tab_parent.c.md#tab_dispatch_mouse)

---

<a id="fh_window_key"></a>

### `fh_window_key`

`function` | [src/frame_host.c:710](../../src/frame_host.c#L710)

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

> **Inherited:** Documentation from [`fh_window_key`](#fh_window_key) (include/frame_host.h:103).

*Calls:* [`tab_dispatch_event`](src.tab_parent.c.md#tab_dispatch_event)

---

<a id="fh_set_port_hook"></a>

### `fh_set_port_hook`

`function` | [src/frame_host.c:725](../../src/frame_host.c#L725)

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

> **Inherited:** Documentation from [`fh_set_port_hook`](#fh_set_port_hook) (include/frame_host.h:116).

---

<a id="fh_window_event"></a>

### `fh_window_event`

`function` | [src/frame_host.c:732](../../src/frame_host.c#L732)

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

> **Inherited:** Documentation from [`fh_window_event`](#fh_window_event) (include/frame_host.h:107).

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

`macro` | [src/frame_host.c:79](../../src/frame_host.c#L79)

```c
#define FH_SERIAL_BASE
```

---
