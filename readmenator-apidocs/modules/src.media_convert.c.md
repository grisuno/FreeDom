# `src/media_convert.c`

> Source: [src/media_convert.c:1](../../src/media_convert.c#L1) | language `c` | coverage 75.0% | [API index](../index.md)

media_convert -- decoded AVFrame to wire bytes.

Contract: spec/media_convert.md.

## Contents

- **Functions:** [`mcv_video_bytes`](#mcv_video_bytes), [`mcv_video`](#mcv_video), [`mcv_pcm_bytes`](#mcv_pcm_bytes), [`mcv_audio`](#mcv_audio)
- **Macros:** [`MCV_ALIGN`](#mcv_align), [`MCV_BGRA_BYTES`](#mcv_bgra_bytes), [`MCV_S16_MAX`](#mcv_s16_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_media_convert_c__mcv_audio(["mcv_audio"])
    n_src_media_convert_c__mcv_pcm_bytes(["mcv_pcm_bytes"])
    n_src_media_convert_c__mcv_audio --> n_src_media_convert_c__mcv_pcm_bytes
```

## Functions

<a id="mcv_video_bytes"></a>

### `mcv_video_bytes`

`function` | [src/media_convert.c:21](../../src/media_convert.c#L21)

```c
size_t mcv_video_bytes(int w, int h)
```

Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may scribble on.

0 when a dimension is out of 1..MCV_MAX_DIM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `int` |  |  |
| `h` | `int` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`mcv_video_bytes`](#mcv_video_bytes) (include/media_convert.h:22).

---

<a id="mcv_video"></a>

### `mcv_video`

`function` | [src/media_convert.c:26](../../src/media_convert.c#L26)

```c
int mcv_video(struct SwsContext **sws, const AVFrame *f, uint8_t *dst, int w, int h)
```

Writes `f` scaled to w x h as tightly packed BGRA at the start of `dst` (mcv_video_bytes(w,h) bytes). *sws is the cached converter, owned by the caller (sws_freeContext).

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sws` | `struct SwsContext **` |  |  |
| `f` | `AVFrame *` |  |  |
| `dst` | `uint8_t *` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`mcv_video`](#mcv_video) (include/media_convert.h:26).

---

<a id="mcv_pcm_bytes"></a>

### `mcv_pcm_bytes`

`function` | [src/media_convert.c:43](../../src/media_convert.c#L43)

```c
size_t mcv_pcm_bytes(int samples, int channels)
```

Bytes of interleaved S16LE for [`samples`](include.perf_trace.h.md#samples) x `channels`; 0 when out of range.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `samples` | `int` |  |  |
| `channels` | `int` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`mcv_pcm_bytes`](#mcv_pcm_bytes) (include/media_convert.h:29).

*Called by:* [`mcv_audio`](#mcv_audio)

---

<a id="mcv_audio"></a>

### `mcv_audio`

`function` | [src/media_convert.c:55](../../src/media_convert.c#L55)

```c
void mcv_audio(const AVFrame *f, uint8_t *dst, int channels)
```

Fills mcv_pcm_bytes(f->nb_samples, channels) bytes.

Channels the frame lacks, and sample formats this module does not know, are silence.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `AVFrame *` |  |  |
| `dst` | `uint8_t *` |  |  |
| `channels` | `int` |  |  |

> **Inherited:** Documentation from [`mcv_audio`](#mcv_audio) (include/media_convert.h:33).

*Calls:* [`mcv_pcm_bytes`](#mcv_pcm_bytes)

---

## Macros

<a id="mcv_align"></a>

### `MCV_ALIGN`

`macro` | [src/media_convert.c:11](../../src/media_convert.c#L11)

```c
#define MCV_ALIGN
```

libswscale's SIMD writers store whole blocks: rows are aligned to the widest one and the last row is followed by a block they may scribble on.

---

<a id="mcv_bgra_bytes"></a>

### `MCV_BGRA_BYTES`

`macro` | [src/media_convert.c:12](../../src/media_convert.c#L12)

```c
#define MCV_BGRA_BYTES
```

---

<a id="mcv_s16_max"></a>

### `MCV_S16_MAX`

`macro` | [src/media_convert.c:13](../../src/media_convert.c#L13)

```c
#define MCV_S16_MAX
```

---
