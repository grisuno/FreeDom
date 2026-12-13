# `gui/bui_media.c`

> Source: [gui/bui_media.c:1](../../gui/bui_media.c#L1) | language `c` | coverage 35.3% | [API index](../index.md)

## Contents

- **Functions:** [`bar`](#bar), [`dies`](#dies), [`descriptors`](#descriptors), [`again`](#again), [`video_stop`](#video_stop), [`hb_is_allowlisted`](#hb_is_allowlisted), [`video_play`](#video_play), [`blocking`](#blocking), [`video_seek_to`](#video_seek_to), [`video_position_s`](#video_position_s), [`video_toggle_pause`](#video_toggle_pause), [`video_stop`](#video_stop), [`blit_video_frame`](#blit_video_frame), [`paint_video_row`](#paint_video_row), [`row_line_slack`](#row_line_slack)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_media_c__video_play(["video_play"])
    n_gui_bui_media_c__video_stop(["video_stop"])
    n_gui_bui_media_c__video_seek_to(["video_seek_to"])
    n_gui_bui_media_c__paint_video_row(["paint_video_row"])
    n_gui_bui_media_c__blit_video_frame(["blit_video_frame"])
    n_gui_bui_shared_h__page_trusted["bui_shared.page_trusted"]
    n_src_hls_c__hls_parse["hls.hls_parse"]
    n_src_hls_c__hls_resolve_url["hls.hls_resolve_url"]
    n_src_video_controls_c__vcl_segment_at["video_controls.vcl_segment_at"]
    n_gui_bui_media_c__video_stop_549(["video_stop"])
    n_src_hls_c__hls_mirror_url["hls.hls_mirror_url"]
    n_src_hls_c__hls_segment_payload["hls.hls_segment_payload"]
    n_gui_bui_shared_h__find_image["bui_shared.find_image"]
    n_gui_bui_media_c__video_play --> n_gui_bui_media_c__video_stop
    n_gui_bui_media_c__video_seek_to --> n_gui_bui_media_c__video_stop
    n_gui_bui_media_c__paint_video_row --> n_gui_bui_media_c__blit_video_frame
    n_gui_bui_media_c__video_play -.-> n_gui_bui_shared_h__page_trusted
    n_gui_bui_media_c__video_play -.-> n_src_hls_c__hls_parse
    n_gui_bui_media_c__video_play -.-> n_src_hls_c__hls_resolve_url
    n_gui_bui_media_c__video_seek_to -.-> n_src_video_controls_c__vcl_segment_at
    n_gui_bui_media_c__video_stop_549 -.-> n_src_hls_c__hls_mirror_url
    n_gui_bui_media_c__video_stop_549 -.-> n_src_hls_c__hls_resolve_url
    n_gui_bui_media_c__video_stop_549 -.-> n_src_hls_c__hls_segment_payload
    n_gui_bui_media_c__paint_video_row -.-> n_gui_bui_shared_h__find_image
```

## Functions

<a id="bar"></a>

### `bar`

`function` | [gui/bui_media.c:3](../../gui/bui_media.c#L3)

```c
* and the player bar (spec/video_controls.md). */ #define _GNU_SOURCE #include "bui_shared.h" static void audio_stop(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/video_controls.` |  |  |

**Returns:** `* and the player`

---

<a id="dies"></a>

### `dies`

`function` | [gui/bui_media.c:63](../../gui/bui_media.c#L63)

```c
* child dies (exec failed, device busy, daemon absent) is detected on the * next PCM write (EPIP...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `failed` | `exec` |  |  |
| `busy` | `device` |  |  |
| `absent` | `daemon` |  |  |

**Returns:** `* child`

---

<a id="descriptors"></a>

### `descriptors`

`function` | [gui/bui_media.c:86](../../gui/bui_media.c#L86)

```c
* descriptors (especially the Wayland display fd) so the sink does * not corrupt the Wayland protocol connection — the most common * cause of the "page flashes white and render loops" bug. */ close(p[
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `especially the Wayland display` |  |  |

**Returns:** `*`

---

<a id="again"></a>

### `again`

`function` | [gui/bui_media.c:167](../../gui/bui_media.c#L167)

```c
* before a respawn opens it again (the WNOHANG reap left the old * process alive long enough to make the new one fail with "Device * or resource busy"). Death is immediate, so the wait is too. */ kill
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `busy` | `the WNOHANG reap left the old * process alive long enough to make the new one fail with "Device * or resource "` |  |  |

**Returns:** `* before a respawn opens it`

---

<a id="video_stop"></a>

### `video_stop`

`function` | [gui/bui_media.c:214](../../gui/bui_media.c#L214)

```c
void video_stop(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`video_play`](#video_play), [`video_seek_to`](#video_seek_to)

---

<a id="hb_is_allowlisted"></a>

### `hb_is_allowlisted`

`function` | [gui/bui_media.c:365](../../gui/bui_media.c#L365)

```c
have_host && hb_is_allowlisted(w->js_hosts, host), w != NULL && w->impersonate_optin);
```

1 iff a domain suffix of host is explicitly on the allowlist (covers subdomains), else 0.

Distinct from hb_check: this reports an EXPLICIT allowlist entry, not the "allowed because nothing blocks it" default. The orchestrator uses it as the user's sovereign per-host override -- e.g. to navigate a site below Freedom's TLS standard. s/host NULL, empty, or longer than 253 chars => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `js_hosts` | `w->` |  |  |

**Returns:** `have_host &&`

> **Inherited:** Documentation from [`hb_is_allowlisted`](#hb_is_allowlisted) (include/hostblock.h:75).

---

<a id="video_play"></a>

### `video_play`

`function` | [gui/bui_media.c:404](../../gui/bui_media.c#L404)

```c
int video_play(browser_window *w, const char *m3u8_url)
```

Starts video playback from an m3u8 playlist URL.

Fetches the playlist, parses it, handles multi-variant master playlists, spawns the decoder process AND a feeder thread that downloads TS segments and writes them to the decoder pipe. The main (Wayland) thread never blocks on HTTP for video: the event loop drains decoder frames and paints. Returns 0 on success, -1 on failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `m3u8_url` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`video_stop`](#video_stop), [`page_trusted`](gui.bui_shared.h.md#page_trusted), [`hls_parse`](src.hls.c.md#hls_parse), [`hls_resolve_url`](src.hls.c.md#hls_resolve_url)

---

<a id="blocking"></a>

### `blocking`

`function` | [gui/bui_media.c:503](../../gui/bui_media.c#L503)

```c
* are blocking (POLLIN guaranteed data is available). */ int flags = fcntl(out_fd, F_GETFL, 0);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `available` | `POLLIN guaranteed data is` |  |  |

**Returns:** `* are`

---

<a id="video_seek_to"></a>

### `video_seek_to`

`function` | [gui/bui_media.c:519](../../gui/bui_media.c#L519)

```c
void video_seek_to(browser_window *w, double t)
```

Seeks to t seconds: the segment containing t is where the feeder restarts (segment granularity, spec/video_controls.md).

The last frame stays on screen meanwhile.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `t` | `double` |  |  |

*Calls:* [`video_stop`](#video_stop), [`vcl_segment_at`](src.video_controls.c.md#vcl_segment_at)

---

<a id="video_position_s"></a>

### `video_position_s`

`function` | [gui/bui_media.c:527](../../gui/bui_media.c#L527)

```c
double video_position_s(const browser_window *w)
```

Current playback position, seconds.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

---

<a id="video_toggle_pause"></a>

### `video_toggle_pause`

`function` | [gui/bui_media.c:534](../../gui/bui_media.c#L534)

```c
void video_toggle_pause(browser_window *w)
```

Pause stops reading the decoder (backpressure stalls decoder and feeder) and drops the audio sink; resume re-anchors the pacer so the next frame is due now, not "late".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="video_stop"></a>

### `video_stop`

`function` | [gui/bui_media.c:549](../../gui/bui_media.c#L549)

```c
* each segment loop so a video_stop() in the main thread (which sets it to 0 * then calls pthrea...
```

**Returns:** `* each segment loop so a`

*Calls:* [`hls_mirror_url`](src.hls.c.md#hls_mirror_url), [`hls_resolve_url`](src.hls.c.md#hls_resolve_url), [`hls_segment_payload`](src.hls.c.md#hls_segment_payload)

---

<a id="blit_video_frame"></a>

### `blit_video_frame`

`function` | [gui/bui_media.c:665](../../gui/bui_media.c#L665)

```c
int blit_video_frame(cairo_t *cr, browser_window *w, double x, double y, double wd, double h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `wd` | `double` |  |  |
| `h` | `double` |  |  |

**Returns:** `int`

*Called by:* [`paint_video_row`](#paint_video_row)

---

<a id="paint_video_row"></a>

### `paint_video_row`

`function` | [gui/bui_media.c:693](../../gui/bui_media.c#L693)

```c
void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w, double row_h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `left` | `double` |  |  |
| `ry` | `double` |  |  |
| `content_w` | `double` |  |  |
| `row_h` | `double` |  |  |

*Calls:* [`blit_video_frame`](#blit_video_frame), [`find_image`](gui.bui_shared.h.md#find_image)

---

<a id="row_line_slack"></a>

### `row_line_slack`

`function` | [gui/bui_media.c:764](../../gui/bui_media.c#L764)

```c
double row_line_slack(const rc_layout *L, const rc_row *r, double content_w)
```

Free space left on a row's LINE BOX after its last fragment, or a negative/zero value when the line is full.

The line box of a flex/grid cell or float band is the item's own column (bg_w) -- NOT the page's content width: centering "g2" in a grid cell must center it in the cell, not in the remaining page width. bg_w is set only by layout_container/the float band path, so a plain flow row (bg_w == 0) keeps the full-width behaviour. Shared by the align and justify helpers.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `r` | `rc_row *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_media.c:6](../../gui/bui_media.c#L6)

```c
#define _GNU_SOURCE
```

---
