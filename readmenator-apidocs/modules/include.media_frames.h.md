# `include/media_frames.h`

> Source: [include/media_frames.h:1](../../include/media_frames.h#L1) | language `h` | coverage 40.0% | [API index](../index.md)

## Contents

- **Structs:** [`mf_frame`](#mf_frame), [`mf_set`](#mf_set)
- **Type Aliases:** [`f`](#f)
- **Functions:** [`mf_init`](#mf_init), [`mf_free`](#mf_free), [`mf_admit`](#mf_admit), [`mf_push`](#mf_push), [`mf_at`](#mf_at), [`mf_write`](#mf_write), [`mf_read`](#mf_read), [`mf_decode_media`](#mf_decode_media)
- **Macros:** [`MF_MAX_INPUT`](#mf_max_input), [`MF_MAX_FRAMES`](#mf_max_frames), [`MF_STEP_US`](#mf_step_us), [`MF_MAX_SIDE`](#mf_max_side), [`MF_MAX_TOTAL_BYTES`](#mf_max_total_bytes), [`MF_DEADLINE_MS`](#mf_deadline_ms), [`MF_MAX_PTS_US`](#mf_max_pts_us)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class mf_frame
    <<struct>> mf_frame
    class mf_frame_pts_us
    <<type_alias>> mf_frame_pts_us
    class f
    <<type_alias>> f
    class mf_set
    <<struct>> mf_set
```

## Structs

<a id="mf_frame"></a>

### `mf_frame`

`struct` | [include/media_frames.h:26](../../include/media_frames.h#L26)

```c
typedef struct mf_frame
```

One frame: Cairo ARGB32 (native endian, stride w*4), opaque.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`pts_us`](#mf_frame-pts_us) | type_alias | One frame: Cairo ARGB32 (native endian, stride w*4), opaque. |

<a id="mf_frame-pts_us"></a>

#### `mf_frame.pts_us`

`type_alias` | [include/media_frames.h:26](../../include/media_frames.h#L26)

```c
typedef struct mf_frame { int64_t pts_us;
```

One frame: Cairo ARGB32 (native endian, stride w*4), opaque.

---

<a id="mf_set"></a>

### `mf_set`

`struct` | [include/media_frames.h:32](../../include/media_frames.h#L32)

```c
typedef struct mf_set
```

---

## Type Aliases

<a id="f"></a>

### `f`

`type_alias` | [include/media_frames.h:31](../../include/media_frames.h#L31)

```c
typedef struct mf_set { mf_frame f[MF_MAX_FRAMES];
```

---

## Functions

<a id="mf_init"></a>

### `mf_init`

`function` | [include/media_frames.h:38](../../include/media_frames.h#L38)

```c
void mf_init(mf_set *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mf_set *` |  |  |

*Called by:* [`mf_decode_media`](src.media_frames_run.c.md#mf_decode_media)

---

<a id="mf_free"></a>

### `mf_free`

`function` | [include/media_frames.h:40](../../include/media_frames.h#L40)

```c
void mf_free(mf_set *s);
```

Frees every frame; idempotent, NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mf_set *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_media_frames.c.md#llvmfuzzertestoneinput)

---

<a id="mf_admit"></a>

### `mf_admit`

`function` | [include/media_frames.h:45](../../include/media_frames.h#L45)

```c
int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h);
```

1 = keep a w x h frame at pts_us, 0 = skip it (too soon after the last kept frame, or the set is full), -1 = invalid (size 0 or over MF_MAX_SIDE, pts outside [0, MF_MAX_PTS_US], over the byte budget).

Pure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mf_set *` |  |  |
| `pts_us` | `int64_t` |  |  |
| `w` | `uint32_t` |  |  |
| `h` | `uint32_t` |  |  |

**Returns:** `int`

---

<a id="mf_push"></a>

### `mf_push`

`function` | [include/media_frames.h:49](../../include/media_frames.h#L49)

```c
int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb);
```

Appends a frame mf_admit returned 1 for, taking ownership of argb (w*h*4 bytes).

0, or -1 (not admitted: argb stays the caller's).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mf_set *` |  |  |
| `pts_us` | `int64_t` |  |  |
| `w` | `uint32_t` |  |  |
| `h` | `uint32_t` |  |  |
| `argb` | `uint8_t *` |  |  |

**Returns:** `int`

---

<a id="mf_at"></a>

### `mf_at`

`function` | [include/media_frames.h:53](../../include/media_frames.h#L53)

```c
int mf_at(const mf_set *s, int64_t t_us);
```

The frame to show at t_us: the last one with pts <= t_us, the first when t_us precedes all; -1 when empty.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mf_set *` |  |  |
| `t_us` | `int64_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_media_frames.c.md#llvmfuzzertestoneinput)

---

<a id="mf_write"></a>

### `mf_write`

`function` | [include/media_frames.h:57](../../include/media_frames.h#L57)

```c
int mf_write(mf_io_fn wr, void *ctx, const mf_set *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wr` | `mf_io_fn` |  |  |
| `ctx` | `void *` |  |  |
| `s` | `mf_set *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_media_frames.c.md#llvmfuzzertestoneinput)

---

<a id="mf_read"></a>

### `mf_read`

`function` | [include/media_frames.h:60](../../include/media_frames.h#L60)

```c
int mf_read(mf_io_fn rd, void *ctx, mf_set *out);
```

Reads and validates (every frame must pass mf_admit against the frames before it).

On -1 nothing stays allocated in out.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rd` | `mf_io_fn` |  |  |
| `ctx` | `void *` |  |  |
| `out` | `mf_set *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_media_frames.c.md#llvmfuzzertestoneinput)

---

<a id="mf_decode_media"></a>

### `mf_decode_media`

`function` | [include/media_frames.h:64](../../include/media_frames.h#L64)

```c
int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out);
```

Decodes the media bytes in a fresh isolated decoder process (media_decoder_spawn), keeping frames by mf_admit, within MF_DEADLINE_MS.

0 (out may still be empty) or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bytes` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `mf_set *` |  |  |

**Returns:** `int`

---

## Macros

<a id="mf_max_input"></a>

### `MF_MAX_INPUT`

`macro` | [include/media_frames.h:17](../../include/media_frames.h#L17)

```c
#define MF_MAX_INPUT
```

---

<a id="mf_max_frames"></a>

### `MF_MAX_FRAMES`

`macro` | [include/media_frames.h:18](../../include/media_frames.h#L18)

```c
#define MF_MAX_FRAMES
```

---

<a id="mf_step_us"></a>

### `MF_STEP_US`

`macro` | [include/media_frames.h:19](../../include/media_frames.h#L19)

```c
#define MF_STEP_US
```

---

<a id="mf_max_side"></a>

### `MF_MAX_SIDE`

`macro` | [include/media_frames.h:20](../../include/media_frames.h#L20)

```c
#define MF_MAX_SIDE
```

---

<a id="mf_max_total_bytes"></a>

### `MF_MAX_TOTAL_BYTES`

`macro` | [include/media_frames.h:21](../../include/media_frames.h#L21)

```c
#define MF_MAX_TOTAL_BYTES
```

---

<a id="mf_deadline_ms"></a>

### `MF_DEADLINE_MS`

`macro` | [include/media_frames.h:22](../../include/media_frames.h#L22)

```c
#define MF_DEADLINE_MS
```

---

<a id="mf_max_pts_us"></a>

### `MF_MAX_PTS_US`

`macro` | [include/media_frames.h:23](../../include/media_frames.h#L23)

```c
#define MF_MAX_PTS_US
```

---
