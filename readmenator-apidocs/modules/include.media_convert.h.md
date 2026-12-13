# `include/media_convert.h`

> Source: [include/media_convert.h:1](../../include/media_convert.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`mcv_video_bytes`](#mcv_video_bytes), [`mcv_video`](#mcv_video), [`mcv_pcm_bytes`](#mcv_pcm_bytes), [`mcv_audio`](#mcv_audio)
- **Macros:** [`MCV_MAX_DIM`](#mcv_max_dim), [`MCV_MAX_CHANNELS`](#mcv_max_channels), [`MCV_MAX_SAMPLES`](#mcv_max_samples)

## Functions

<a id="mcv_video_bytes"></a>

### `mcv_video_bytes`

`function` | [include/media_convert.h:22](../../include/media_convert.h#L22)

```c
size_t mcv_video_bytes(int w, int h);
```

Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may scribble on.

0 when a dimension is out of 1..MCV_MAX_DIM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `int` |  |  |
| `h` | `int` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_media_convert.c.md#llvmfuzzertestoneinput)

---

<a id="mcv_video"></a>

### `mcv_video`

`function` | [include/media_convert.h:26](../../include/media_convert.h#L26)

```c
int mcv_video(struct SwsContext **sws, const AVFrame *f, uint8_t *dst, int w, int h);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_media_convert.c.md#llvmfuzzertestoneinput)

---

<a id="mcv_pcm_bytes"></a>

### `mcv_pcm_bytes`

`function` | [include/media_convert.h:29](../../include/media_convert.h#L29)

```c
size_t mcv_pcm_bytes(int samples, int channels);
```

Bytes of interleaved S16LE for [`samples`](include.perf_trace.h.md#samples) x `channels`; 0 when out of range.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `samples` | `int` |  |  |
| `channels` | `int` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_media_convert.c.md#llvmfuzzertestoneinput)

---

<a id="mcv_audio"></a>

### `mcv_audio`

`function` | [include/media_convert.h:33](../../include/media_convert.h#L33)

```c
void mcv_audio(const AVFrame *f, uint8_t *dst, int channels);
```

Fills mcv_pcm_bytes(f->nb_samples, channels) bytes.

Channels the frame lacks, and sample formats this module does not know, are silence.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `AVFrame *` |  |  |
| `dst` | `uint8_t *` |  |  |
| `channels` | `int` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_media_convert.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="mcv_max_dim"></a>

### `MCV_MAX_DIM`

`macro` | [include/media_convert.h:16](../../include/media_convert.h#L16)

```c
#define MCV_MAX_DIM
```

---

<a id="mcv_max_channels"></a>

### `MCV_MAX_CHANNELS`

`macro` | [include/media_convert.h:17](../../include/media_convert.h#L17)

```c
#define MCV_MAX_CHANNELS
```

---

<a id="mcv_max_samples"></a>

### `MCV_MAX_SAMPLES`

`macro` | [include/media_convert.h:18](../../include/media_convert.h#L18)

```c
#define MCV_MAX_SAMPLES
```

---
