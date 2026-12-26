# `src/video_controls.c`

> Source: [src/video_controls.c:1](../../src/video_controls.c#L1) | language `c` | coverage 75.0% | [API index](../index.md)

## Contents

- **Functions:** [`vcl_layout`](#vcl_layout), [`vcl_layout_audio`](#vcl_layout_audio), [`vcl_add_buttons`](#vcl_add_buttons), [`vcl_clamp_frac`](#vcl_clamp_frac), [`vcl_hit`](#vcl_hit), [`vcl_seg_duration`](#vcl_seg_duration), [`vcl_total`](#vcl_total), [`vcl_segment_at`](#vcl_segment_at), [`vcl_segment_start`](#vcl_segment_start), [`vcl_position`](#vcl_position), [`vcl_format_time`](#vcl_format_time)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_video_controls_c__vcl_total(["vcl_total"])
    n_src_video_controls_c__vcl_seg_duration(["vcl_seg_duration"])
    n_src_video_controls_c__vcl_segment_at(["vcl_segment_at"])
    n_src_video_controls_c__vcl_segment_start(["vcl_segment_start"])
    n_src_video_controls_c__vcl_total --> n_src_video_controls_c__vcl_seg_duration
    n_src_video_controls_c__vcl_segment_at --> n_src_video_controls_c__vcl_seg_duration
    n_src_video_controls_c__vcl_segment_start --> n_src_video_controls_c__vcl_seg_duration
```

## Functions

<a id="vcl_layout"></a>

### `vcl_layout`

`function` | [src/video_controls.c:33](../../src/video_controls.c#L33)

```c
int vcl_layout(double x, double y, double w, double h, vcl_geom *g)
```

Lays out the bar inside the video rect (x,y,w,h).

Returns 1 and fills *g, or 0 (and zeroes *g) when the rect is too small or not finite: then there is no bar.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `g` | `vcl_geom *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`vcl_layout`](#vcl_layout) (include/video_controls.h:58).

---

<a id="vcl_layout_audio"></a>

### `vcl_layout_audio`

`function` | [src/video_controls.c:41](../../src/video_controls.c#L41)

```c
int vcl_layout_audio(double x, double y, double w, double h, vcl_geom *g)
```

The bar of an <audio>, which is all there is of it: the whole rect.

0 when the rect is under VCL_AUDIO_MIN_H or VCL_MIN_W.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `g` | `vcl_geom *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`vcl_layout_audio`](#vcl_layout_audio) (include/video_controls.h:62).

---

<a id="vcl_add_buttons"></a>

### `vcl_add_buttons`

`function` | [src/video_controls.c:61](../../src/video_controls.c#L61)

```c
void vcl_add_buttons(vcl_geom *g, int sound, int full)
```

Takes room from the track for what is asked, from the right: fullscreen, then the mute button, then its volume line.

What would leave the track under VCL_TRACK_MIN stays out.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `vcl_geom *` |  |  |
| `sound` | `int` |  |  |
| `full` | `int` |  |  |

> **Inherited:** Documentation from [`vcl_add_buttons`](#vcl_add_buttons) (include/video_controls.h:66).

---

<a id="vcl_clamp_frac"></a>

### `vcl_clamp_frac`

`function` | [src/video_controls.c:82](../../src/video_controls.c#L82)

```c
double vcl_clamp_frac(double f)
```

Clamps a seek fraction to [0,1]; NaN => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `double` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`vcl_clamp_frac`](#vcl_clamp_frac) (include/video_controls.h:90).

---

<a id="vcl_hit"></a>

### `vcl_hit`

`function` | [src/video_controls.c:87](../../src/video_controls.c#L87)

```c
vcl_hit_kind vcl_hit(const vcl_geom *g, const vcl_rect *video, double px, double py, double *frac)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `vcl_geom *` |  |  |
| `video` | `vcl_rect *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |
| `frac` | `double *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_video_controls.c.md#llvmfuzzertestoneinput), [`page_key_default`](gui.bui_keys.c.md#page_key_default), [`media_bar_press`](gui.bui_mse.c.md#media_bar_press), [`media_bars_stale`](gui.bui_mse.c.md#media_bars_stale), [`paint_media_bar`](gui.bui_mse.c.md#paint_media_bar)

---

<a id="vcl_seg_duration"></a>

### `vcl_seg_duration`

`function` | [src/video_controls.c:107](../../src/video_controls.c#L107)

```c
double vcl_seg_duration(double d)
```

Sanitised duration of one segment: non-finite or negative => 0, capped.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `double` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`vcl_seg_duration`](#vcl_seg_duration) (include/video_controls.h:74).

*Called by:* [`vcl_segment_at`](#vcl_segment_at), [`vcl_segment_start`](#vcl_segment_start), [`vcl_total`](#vcl_total)

---

<a id="vcl_total"></a>

### `vcl_total`

`function` | [src/video_controls.c:112](../../src/video_controls.c#L112)

```c
double vcl_total(const hls_playlist *pl)
```

Total duration in seconds (0 for NULL/empty).

Always finite.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pl` | `hls_playlist *` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`vcl_total`](#vcl_total) (include/video_controls.h:77).

*Calls:* [`vcl_seg_duration`](#vcl_seg_duration)

---

<a id="vcl_segment_at"></a>

### `vcl_segment_at`

`function` | [src/video_controls.c:119](../../src/video_controls.c#L119)

```c
size_t vcl_segment_at(const hls_playlist *pl, double t, double *start)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pl` | `hls_playlist *` |  |  |
| `t` | `double` |  |  |
| `start` | `double *` |  |  |

**Returns:** `size_t`

*Calls:* [`vcl_seg_duration`](#vcl_seg_duration)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_video_controls.c.md#llvmfuzzertestoneinput), [`video_seek_to`](gui.bui_media.c.md#video_seek_to)

---

<a id="vcl_segment_start"></a>

### `vcl_segment_start`

`function` | [src/video_controls.c:135](../../src/video_controls.c#L135)

```c
double vcl_segment_start(const hls_playlist *pl, size_t idx)
```

Start time (s) of segment idx (clamped).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pl` | `hls_playlist *` |  |  |
| `idx` | `size_t` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`vcl_segment_start`](#vcl_segment_start) (include/video_controls.h:84).

*Calls:* [`vcl_seg_duration`](#vcl_seg_duration)

---

<a id="vcl_position"></a>

### `vcl_position`

`function` | [src/video_controls.c:143](../../src/video_controls.c#L143)

```c
double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total)
```

Playback position: base_s + (pts_us - pts0_us)/1e6, clamped to [0,total].

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `base_s` | `double` |  |  |
| `pts0_us` | `int64_t` |  |  |
| `pts_us` | `int64_t` |  |  |
| `total` | `double` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`vcl_position`](#vcl_position) (include/video_controls.h:87).

---

<a id="vcl_format_time"></a>

### `vcl_format_time`

`function` | [src/video_controls.c:152](../../src/video_controls.c#L152)

```c
size_t vcl_format_time(double seconds, char *buf, size_t cap)
```

Writes "m:ss" (or "h:mm:ss" from one hour) into buf; returns the length, or 0 when buf is NULL/too small (buf then holds "" when cap > 0).

Negative/NaN => 0:00.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `seconds` | `double` |  |  |
| `buf` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`vcl_format_time`](#vcl_format_time) (include/video_controls.h:94).

---
