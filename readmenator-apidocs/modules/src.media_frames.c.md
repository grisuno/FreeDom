# `src/media_frames.c`

> Source: [src/media_frames.c:1](../../src/media_frames.c#L1) | language `c` | coverage 62.5% | [API index](../index.md)

## Contents

- **Functions:** [`mf_init`](#mf_init), [`mf_free`](#mf_free), [`mf_admit`](#mf_admit), [`mf_push`](#mf_push), [`mf_at`](#mf_at), [`mf_write`](#mf_write), [`mf_read`](#mf_read)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_media_frames_c__mf_push(["mf_push"])
    n_src_media_frames_c__mf_admit(["mf_admit"])
    n_src_media_frames_c__mf_read(["mf_read"])
    n_src_media_frames_c__mf_free(["mf_free"])
    n_src_media_frames_c__mf_init(["mf_init"])
    n_src_media_frames_c__mf_write(["mf_write"])
    n_src_css_computed_more_c__wr["css_computed_more.wr"]
    n_fuzz_fuzz_grid_tracks_c__rd["fuzz_grid_tracks.rd"]
    n_src_media_frames_c__mf_push --> n_src_media_frames_c__mf_admit
    n_src_media_frames_c__mf_read --> n_src_media_frames_c__mf_admit
    n_src_media_frames_c__mf_read --> n_src_media_frames_c__mf_free
    n_src_media_frames_c__mf_read --> n_src_media_frames_c__mf_init
    n_src_media_frames_c__mf_read --> n_src_media_frames_c__mf_push
    n_src_media_frames_c__mf_write -.-> n_src_css_computed_more_c__wr
    n_src_media_frames_c__mf_read -.-> n_fuzz_fuzz_grid_tracks_c__rd
```

## Functions

<a id="mf_init"></a>

### `mf_init`

`function` | [src/media_frames.c:10](../../src/media_frames.c#L10)

```c
void mf_init(mf_set *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mf_set *` |  |  |

*Called by:* [`mf_read`](#mf_read)

---

<a id="mf_free"></a>

### `mf_free`

`function` | [src/media_frames.c:14](../../src/media_frames.c#L14)

```c
void mf_free(mf_set *s)
```

Frees every frame; idempotent, NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mf_set *` |  |  |

> **Inherited:** Documentation from [`mf_free`](#mf_free) (include/media_frames.h:40).

*Called by:* [`mf_read`](#mf_read)

---

<a id="mf_admit"></a>

### `mf_admit`

`function` | [src/media_frames.c:22](../../src/media_frames.c#L22)

```c
int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h)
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

> **Inherited:** Documentation from [`mf_admit`](#mf_admit) (include/media_frames.h:45).

*Called by:* [`mf_push`](#mf_push), [`mf_read`](#mf_read)

---

<a id="mf_push"></a>

### `mf_push`

`function` | [src/media_frames.c:32](../../src/media_frames.c#L32)

```c
int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb)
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

> **Inherited:** Documentation from [`mf_push`](#mf_push) (include/media_frames.h:49).

*Calls:* [`mf_admit`](#mf_admit)

*Called by:* [`mf_read`](#mf_read)

---

<a id="mf_at"></a>

### `mf_at`

`function` | [src/media_frames.c:40](../../src/media_frames.c#L40)

```c
int mf_at(const mf_set *s, int64_t t_us)
```

The frame to show at t_us: the last one with pts <= t_us, the first when t_us precedes all; -1 when empty.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mf_set *` |  |  |
| `t_us` | `int64_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`mf_at`](#mf_at) (include/media_frames.h:53).

---

<a id="mf_write"></a>

### `mf_write`

`function` | [src/media_frames.c:48](../../src/media_frames.c#L48)

```c
int mf_write(mf_io_fn wr, void *ctx, const mf_set *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wr` | `mf_io_fn` |  |  |
| `ctx` | `void *` |  |  |
| `s` | `mf_set *` |  |  |

**Returns:** `int`

*Calls:* [`wr`](src.css_computed_more.c.md#wr)

---

<a id="mf_read"></a>

### `mf_read`

`function` | [src/media_frames.c:63](../../src/media_frames.c#L63)

```c
int mf_read(mf_io_fn rd, void *ctx, mf_set *out)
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

> **Inherited:** Documentation from [`mf_read`](#mf_read) (include/media_frames.h:60).

*Calls:* [`rd`](fuzz.fuzz_grid_tracks.c.md#rd), [`mf_admit`](#mf_admit), [`mf_free`](#mf_free), [`mf_init`](#mf_init), [`mf_push`](#mf_push)

---
