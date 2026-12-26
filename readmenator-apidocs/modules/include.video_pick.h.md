# `include/video_pick.h`

> Source: [include/video_pick.h:1](../../include/video_pick.h#L1) | language `h` | coverage 80.0% | [API index](../index.md)

Which video a click plays (spec/video_pick.md).

Pure, no I/O; the returned pointers alias the views and stay valid while they live.

## Contents

- **Functions:** [`vpk_playable`](#vpk_playable), [`vpk_first_video`](#vpk_first_video), [`page`](#page), [`vpk_for_frame`](#vpk_for_frame)

## Functions

<a id="vpk_playable"></a>

### `vpk_playable`

`function` | [include/video_pick.h:15](../../include/video_pick.h#L15)

```c
int vpk_playable(const char *src);
```

1 when src is an absolute http(s) URL with something after the scheme (the only kind the decoder can fetch); 0 for NULL, "[object Object]", blob:, javascript:...

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `src` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`paint_video_row`](gui.bui_media.c.md#paint_video_row), [`vpk_first_video`](src.video_pick.c.md#vpk_first_video), [`vpk_for_frame`](src.video_pick.c.md#vpk_for_frame)

---

<a id="vpk_first_video"></a>

### `vpk_first_video`

`function` `const` | [include/video_pick.h:18](../../include/video_pick.h#L18)

```c
const char *vpk_first_video(const pv_view *v);
```

src of the first playable PV_VIDEO run or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

**Returns:** `char *`

---

<a id="page"></a>

### `page`

`function` | [include/video_pick.h:21](../../include/video_pick.h#L21)

```c
* click belongs to the page (spec/mse.md). */ int vpk_own_player(const pv_view *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/mse.` |  |  |

**Returns:** `* click belongs to the`

---

<a id="vpk_for_frame"></a>

### `vpk_for_frame`

`function` `const` | [include/video_pick.h:27](../../include/video_pick.h#L27)

```c
const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video);
```

Video for a click on a live frame's box: NULL when vpk_own_player(frame_view); else the frame's own first video, else frame_video (what vpk_scan_document found in the frame's markup), else top_video (the top document's first video), else NULL.

Either string may be NULL or "".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `frame_view` | `pv_view *` |  |  |
| `frame_video` | `char *` |  |  |
| `top_video` | `char *` |  |  |

**Returns:** `char *`

---
