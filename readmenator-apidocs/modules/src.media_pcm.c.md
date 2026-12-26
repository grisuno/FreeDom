# `src/media_pcm.c`

> Source: [src/media_pcm.c:1](../../src/media_pcm.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`mpc_init`](#mpc_init), [`mpc_free`](#mpc_free), [`mpc_push`](#mpc_push), [`mpc_write`](#mpc_write), [`mpc_read`](#mpc_read)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_media_pcm_c__mpc_read(["mpc_read"])
    n_src_media_pcm_c__mpc_free(["mpc_free"])
    n_src_media_pcm_c__mpc_init(["mpc_init"])
    n_src_media_pcm_c__mpc_push(["mpc_push"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_media_pcm_c__mpc_write(["mpc_write"])
    n_src_css_computed_more_c__wr["css_computed_more.wr"]
    n_fuzz_fuzz_grid_tracks_c__rd["fuzz_grid_tracks.rd"]
    n_src_media_pcm_c__mpc_read --> n_src_media_pcm_c__mpc_free
    n_src_media_pcm_c__mpc_read --> n_src_media_pcm_c__mpc_init
    n_src_media_pcm_c__mpc_push -.-> n_src_wamr_glue_c__memcpy
    n_src_media_pcm_c__mpc_write -.-> n_src_css_computed_more_c__wr
    n_src_media_pcm_c__mpc_read -.-> n_fuzz_fuzz_grid_tracks_c__rd
```

## Functions

<a id="mpc_init"></a>

### `mpc_init`

`function` | [src/media_pcm.c:9](../../src/media_pcm.c#L9)

```c
void mpc_init(mpc_set *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mpc_set *` |  |  |

*Called by:* [`mpc_read`](#mpc_read)

---

<a id="mpc_free"></a>

### `mpc_free`

`function` | [src/media_pcm.c:11](../../src/media_pcm.c#L11)

```c
void mpc_free(mpc_set *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mpc_set *` |  |  |

*Called by:* [`mpc_read`](#mpc_read)

---

<a id="mpc_push"></a>

### `mpc_push`

`function` | [src/media_pcm.c:22](../../src/media_pcm.c#L22)

```c
int mpc_push(mpc_set *s, uint32_t rate, uint32_t ch, const uint8_t *b, size_t n)
```

Appends n bytes at rate/ch; the first call fixes the format.

0, or -1 (another format, out of bounds, a partial frame, OOM): the set stays as it was.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mpc_set *` |  |  |
| `rate` | `uint32_t` |  |  |
| `ch` | `uint32_t` |  |  |
| `b` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`mpc_push`](#mpc_push) (include/media_pcm.h:35).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="mpc_write"></a>

### `mpc_write`

`function` | [src/media_pcm.c:40](../../src/media_pcm.c#L40)

```c
int mpc_write(mf_io_fn wr, void *ctx, const mpc_set *s)
```

Wire: [u32 rate][u32 ch][u64 bytes][bytes]; an empty set is all zero.

0 or -1; on -1 nothing stays allocated in out.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wr` | `mf_io_fn` |  |  |
| `ctx` | `void *` |  |  |
| `s` | `mpc_set *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`mpc_write`](#mpc_write) (include/media_pcm.h:39).

*Calls:* [`wr`](src.css_computed_more.c.md#wr)

---

<a id="mpc_read"></a>

### `mpc_read`

`function` | [src/media_pcm.c:49](../../src/media_pcm.c#L49)

```c
int mpc_read(mf_io_fn rd, void *ctx, mpc_set *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rd` | `mf_io_fn` |  |  |
| `ctx` | `void *` |  |  |
| `out` | `mpc_set *` |  |  |

**Returns:** `int`

*Calls:* [`rd`](fuzz.fuzz_grid_tracks.c.md#rd), [`mpc_free`](#mpc_free), [`mpc_init`](#mpc_init)

---
