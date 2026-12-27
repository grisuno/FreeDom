# `include/frame_host.h`

> Source: [include/frame_host.h:1](../../include/frame_host.h#L1) | language `h` | coverage 73.8% | [API index](../index.md)

## Contents

- **Structs:** [`wxs_store`](#wxs_store), [`fb_buffer`](#fb_buffer)
- **Type Aliases:** [`fh_host`](#fh_host)
- **Functions:** [`fh_new`](#fh_new), [`fh_set_async`](#fh_set_async), [`fh_set_policy`](#fh_set_policy), [`fh_set_cookie_jar`](#fh_set_cookie_jar), [`fh_set_text`](#fh_set_text), [`fh_set_layout`](#fh_set_layout), [`fh_set_media_decoder`](#fh_set_media_decoder), [`fh_set_extensions`](#fh_set_extensions), [`fh_name_url`](#fh_name_url), [`fh_set_media_engine`](#fh_set_media_engine), [`fh_frame_engine`](#fh_frame_engine), [`fh_engine_at`](#fh_engine_at), [`fh_free`](#fh_free), [`fh_apply_top`](#fh_apply_top), [`fh_tick`](#fh_tick), [`fh_set_geometry`](#fh_set_geometry), [`fh_count`](#fh_count), [`fh_window_uids`](#fh_window_uids), [`it`](#it), [`fh_frame_view`](#fh_frame_view), [`fh_frame_video`](#fh_frame_video), [`fh_frame_csp`](#fh_frame_csp), [`fh_set_window_hooks`](#fh_set_window_hooks), [`fh_frame_uid`](#fh_frame_uid), [`fh_window_url`](#fh_window_url), [`fh_window_tab`](#fh_window_tab), [`fh_window_click`](#fh_window_click), [`fh_window_click_at`](#fh_window_click_at), [`fh_window_mouse`](#fh_window_mouse), [`fh_window_key`](#fh_window_key), [`fh_window_event`](#fh_window_event), [`fh_window_busy`](#fh_window_busy), [`written`](#written), [`fh_set_port_hook`](#fh_set_port_hook), [`fh_generation`](#fh_generation), [`fh_console`](#fh_console)
- **Macros:** [`FH_MAX_DEPTH`](#fh_max_depth), [`FH_POLL_MS`](#fh_poll_ms)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class fh_host
    <<type_alias>> fh_host
    class wxs_store
    <<struct>> wxs_store
    class fb_buffer
    <<struct>> fb_buffer
```

## Structs

<a id="wxs_store"></a>

### `wxs_store`

`struct` | [include/frame_host.h:59](../../include/frame_host.h#L59)

```c
struct wxs_store;
```

The user's WebExtensions (spec/webext.md): each frame document gets the content scripts whose entry says all_frames. s must outlive the host; NULL = none.

Set before the first fh_apply_top.

---

<a id="fb_buffer"></a>

### `fb_buffer`

`struct` | [include/frame_host.h:173](../../include/frame_host.h#L173)

```c
struct fb_buffer;
```

Every frame's console.* output and uncaught exceptions, in arrival order, append-only (spec/ frame_broker.md section 7).

An entry without a source location carries the frame URL as file. Lines survive their frame and live until fh_free. NULL when h is NULL.

---

## Type Aliases

<a id="fh_host"></a>

### `fh_host`

`type_alias` | [include/frame_host.h:22](../../include/frame_host.h#L22)

```c
typedef struct fh_host fh_host;
```

fh_tick's answer while a background frame load is in flight

---

## Functions

<a id="fh_new"></a>

### `fh_new`

`function` | [include/frame_host.h:31](../../include/frame_host.h#L31)

```c
fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx, fh_top_msg_fn top_msg, void *top_ctx);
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

---

<a id="fh_set_async"></a>

### `fh_set_async`

`function` | [include/frame_host.h:37](../../include/frame_host.h#L37)

```c
void fh_set_async(fh_host *h, int on);
```

on != 0: each FRAME_OPEN loads its frame on a background thread and fh_tick integrates it (spec/frame_broker.md section 4); the window turns it on, the headless export keeps loads synchronous.

Set before the first fh_apply_top.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `on` | `int` |  |  |

---

<a id="fh_set_policy"></a>

### `fh_set_policy`

`function` | [include/frame_host.h:40](../../include/frame_host.h#L40)

```c
int fh_set_policy(fh_host *h, const char *csp, int rpolicy);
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

---

<a id="fh_set_cookie_jar"></a>

### `fh_set_cookie_jar`

`function` | [include/frame_host.h:43](../../include/frame_host.h#L43)

```c
void fh_set_cookie_jar(fh_host *h, tab_cookie_fn fn);
```

The jar behind each frame's document.cookie (sf_document_cookie); NULL = none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `fn` | `tab_cookie_fn` |  |  |

---

<a id="fh_set_text"></a>

### `fh_set_text`

`function` | [include/frame_host.h:48](../../include/frame_host.h#L48)

```c
void fh_set_text(fh_host *h, tab_text_fn fn);
```

Who shapes each frame's canvas text (tab_set_text); NULL = nobody.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `fn` | `tab_text_fn` |  |  |

---

<a id="fh_set_layout"></a>

### `fh_set_layout`

`function` | [include/frame_host.h:54](../../include/frame_host.h#L54)

```c
void fh_set_layout(fh_host *h, fh_layout_fn fn, void *ctx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `fn` | `fh_layout_fn` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="fh_set_media_decoder"></a>

### `fh_set_media_decoder`

`function` | [include/frame_host.h:55](../../include/frame_host.h#L55)

```c
void fh_set_media_decoder(fh_host *h, tab_media_fn fn, tab_pcm_fn pcm);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `fn` | `tab_media_fn` |  |  |
| `pcm` | `tab_pcm_fn` |  |  |

---

<a id="fh_set_extensions"></a>

### `fh_set_extensions`

`function` | [include/frame_host.h:60](../../include/frame_host.h#L60)

```c
void fh_set_extensions(fh_host *h, const struct wxs_store *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `s` | `struct wxs_store *` |  |  |

---

<a id="fh_name_url"></a>

### `fh_name_url`

`function` `const` | [include/frame_host.h:66](../../include/frame_host.h#L66)

```c
const char *fh_name_url(const char *name);
```

How the painter names a frame: "3.1:https://…", the tokens its <iframe>s carry (data-fzf) from the tab's page down, so two frames of one address stay two (spec/frame_broker.md section 14).

Every [`url`](include.css_import.h.md#url) below takes such a name; a bare URL is the first frame loaded from it. fh_name_url is the address in a name, borrowed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `char *`

---

<a id="fh_set_media_engine"></a>

### `fh_set_media_engine`

`function` | [include/frame_host.h:73](../../include/frame_host.h#L73)

```c
void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `open` | `fh_engine_open` |  |  |
| `close` | `fh_engine_close` |  |  |

---

<a id="fh_frame_engine"></a>

### `fh_frame_engine`

`function` | [include/frame_host.h:77](../../include/frame_host.h#L77)

```c
void *fh_frame_engine(const fh_host *h, const char *url);
```

The engine of the frame loaded from url, NULL = none; and the i-th live frame's, i in [0, FBK_MAX_FRAMES).

Valid until the frame goes away.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `void *`

---

<a id="fh_engine_at"></a>

### `fh_engine_at`

`function` | [include/frame_host.h:78](../../include/frame_host.h#L78)

```c
void *fh_engine_at(const fh_host *h, int i);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `i` | `int` |  |  |

**Returns:** `void *`

---

<a id="fh_free"></a>

### `fh_free`

`function` | [include/frame_host.h:82](../../include/frame_host.h#L82)

```c
void fh_free(fh_host *h);
```

Closes every frame worker and frees the host; a frame still loading is abandoned (its thread closes its own worker when it ends), never waited for.

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |

---

<a id="fh_apply_top"></a>

### `fh_apply_top`

`function` | [include/frame_host.h:86](../../include/frame_host.h#L86)

```c
void fh_apply_top(fh_host *h, const tab_page *page);
```

Processes the frame ops (kinds FRAME_OPEN/CLOSE/POST) among page->ws of the TOP document; other kinds are ignored.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `page` | `tab_page *` |  |  |

---

<a id="fh_tick"></a>

### `fh_tick`

`function` | [include/frame_host.h:90](../../include/frame_host.h#L90)

```c
int fh_tick(fh_host *h, int elapsed_ms);
```

Advances every frame's virtual clock by elapsed_ms and processes what they posted.

Returns the smallest pending frame timer in ms, or -1 when none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `elapsed_ms` | `int` |  |  |

**Returns:** `int`

---

<a id="fh_set_geometry"></a>

### `fh_set_geometry`

`function` | [include/frame_host.h:95](../../include/frame_host.h#L95)

```c
int fh_set_geometry(fh_host *h, const char *url, const jg_table *g);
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

---

<a id="fh_count"></a>

### `fh_count`

`function` | [include/frame_host.h:98](../../include/frame_host.h#L98)

```c
int fh_count(const fh_host *h);
```

Number of live frame workers (excludes the top).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |

**Returns:** `int`

---

<a id="fh_window_uids"></a>

### `fh_window_uids`

`function` | [include/frame_host.h:102](../../include/frame_host.h#L102)

```c
size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap);
```

The window uids of the live frames (the top excluded, frames without one skipped), up to cap; returns how many were written.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `out` | `uint32_t *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="it"></a>

### `it`

`function` | [include/frame_host.h:105](../../include/frame_host.h#L105)

```c
* confined worker last built it (NULL when no live frame has that URL);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `URL` | `NULL when no live frame has that` |  |  |

**Returns:** `* confined worker last built`

---

<a id="fh_frame_view"></a>

### `fh_frame_view`

`function` `const` | [include/frame_host.h:108](../../include/frame_host.h#L108)

```c
const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out);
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

---

<a id="fh_frame_video"></a>

### `fh_frame_video`

`function` `const` | [include/frame_host.h:111](../../include/frame_host.h#L111)

```c
const char *fh_frame_video(const fh_host *h, const char *url);
```

The stream the markup of the frame loaded from [`url`](include.css_import.h.md#url) names (spec/video_pick.md), NULL = none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `char *`

---

<a id="fh_frame_csp"></a>

### `fh_frame_csp`

`function` `const` | [include/frame_host.h:113](../../include/frame_host.h#L113)

```c
const char *fh_frame_csp(const fh_host *h, const char *url);
```

The policies of that frame's document (csp_match.h), NULL = none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `char *`

---

<a id="fh_set_window_hooks"></a>

### `fh_set_window_hooks`

`function` | [include/frame_host.h:124](../../include/frame_host.h#L124)

```c
void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx);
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

`function` | [include/frame_host.h:127](../../include/frame_host.h#L127)

```c
uint32_t fh_frame_uid(const fh_host *h, const char *url);
```

The uid of the live frame loaded from url, or 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `uint32_t`

---

<a id="fh_window_url"></a>

### `fh_window_url`

`function` `const` | [include/frame_host.h:130](../../include/frame_host.h#L130)

```c
const char *fh_window_url(const fh_host *h, uint32_t uid);
```

The URL of live frame uid, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `uid` | `uint32_t` |  |  |

**Returns:** `char *`

---

<a id="fh_window_tab"></a>

### `fh_window_tab`

`function` | [include/frame_host.h:133](../../include/frame_host.h#L133)

```c
tab *fh_window_tab(const fh_host *h, uint32_t uid);
```

The tab of live frame uid (borrowed), or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `uid` | `uint32_t` |  |  |

**Returns:** `tab *`

---

<a id="fh_window_click"></a>

### `fh_window_click`

`function` | [include/frame_host.h:136](../../include/frame_host.h#L136)

```c
int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node);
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

---

<a id="fh_window_click_at"></a>

### `fh_window_click_at`

`function` | [include/frame_host.h:138](../../include/frame_host.h#L138)

```c
int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y);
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

---

<a id="fh_window_mouse"></a>

### `fh_window_mouse`

`function` | [include/frame_host.h:143](../../include/frame_host.h#L143)

```c
int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types, int client_x, int client_y, int button);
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

---

<a id="fh_window_key"></a>

### `fh_window_key`

`function` | [include/frame_host.h:149](../../include/frame_host.h#L149)

```c
int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text);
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

---

<a id="fh_window_event"></a>

### `fh_window_event`

`function` | [include/frame_host.h:153](../../include/frame_host.h#L153)

```c
int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len);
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

---

<a id="fh_window_busy"></a>

### `fh_window_busy`

`function` | [include/frame_host.h:156](../../include/frame_host.h#L156)

```c
int fh_window_busy(fh_host *h, uint32_t uid);
```

1 while frame uid is still running a job: an event delivered now would wait for it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `uid` | `uint32_t` |  |  |

**Returns:** `int`

---

<a id="written"></a>

### `written`

`function` | [include/frame_host.h:160](../../include/frame_host.h#L160)

```c
* Returns the length written (0 = none). Without a hook every transferred port is dropped. */ typedef size_t (*fh_port_fn)(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len, char *o
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `0` |  | `none` |  |

**Returns:** `* Returns the length`

---

<a id="fh_set_port_hook"></a>

### `fh_set_port_hook`

`function` | [include/frame_host.h:165](../../include/frame_host.h#L165)

```c
void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid);
```

top_uid is the window uid of the top document (frames get theirs from the uid hook).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |
| `fn` | `fh_port_fn` |  |  |
| `ctx` | `void *` |  |  |
| `top_uid` | `uint32_t` |  |  |

---

<a id="fh_generation"></a>

### `fh_generation`

`function` | [include/frame_host.h:168](../../include/frame_host.h#L168)

```c
unsigned fh_generation(const fh_host *h);
```

Changes whenever any frame view appears, is replaced or goes away: repaint the frames then.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |

**Returns:** `unsigned`

---

<a id="fh_console"></a>

### `fh_console`

`function` `const` | [include/frame_host.h:174](../../include/frame_host.h#L174)

```c
const struct fb_buffer *fh_console(const fh_host *h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `fh_host *` |  |  |

**Returns:** `fb_buffer *`

---

## Macros

<a id="fh_max_depth"></a>

### `FH_MAX_DEPTH`

`macro` | [include/frame_host.h:20](../../include/frame_host.h#L20)

```c
#define FH_MAX_DEPTH
```

---

<a id="fh_poll_ms"></a>

### `FH_POLL_MS`

`macro` | [include/frame_host.h:21](../../include/frame_host.h#L21)

```c
#define FH_POLL_MS
```

nested deliveries handled inside one call; the rest waits for a tick

---
