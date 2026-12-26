# `include/media_pcm.h`

> Source: [include/media_pcm.h:1](../../include/media_pcm.h#L1) | language `h` | coverage 28.6% | [API index](../index.md)

## Contents

- **Structs:** [`mpc_set`](#mpc_set)
- **Type Aliases:** [`ch`](#ch)
- **Functions:** [`mpc_init`](#mpc_init), [`mpc_free`](#mpc_free), [`mpc_push`](#mpc_push), [`mpc_write`](#mpc_write), [`mpc_read`](#mpc_read), [`mpc_decode_media`](#mpc_decode_media)
- **Macros:** [`MPC_MAX_BYTES`](#mpc_max_bytes), [`MPC_MAX_CH`](#mpc_max_ch), [`MPC_MIN_RATE`](#mpc_min_rate), [`MPC_MAX_RATE`](#mpc_max_rate), [`MPC_DEADLINE_MS`](#mpc_deadline_ms)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class ch
    <<type_alias>> ch
    class mpc_set
    <<struct>> mpc_set
```

## Structs

<a id="mpc_set"></a>

### `mpc_set`

`struct` | [include/media_pcm.h:25](../../include/media_pcm.h#L25)

```c
typedef struct mpc_set
```

---

## Type Aliases

<a id="ch"></a>

### `ch`

`type_alias` | [include/media_pcm.h:24](../../include/media_pcm.h#L24)

```c
typedef struct mpc_set { uint32_t rate, ch;
```

define MPC_MAX_BYTES   ((size_t)64u << 20) define MPC_MAX_CH      8u define MPC_MIN_RATE    3000u define MPC_MAX_RATE    768000u define MPC_DEADLINE_MS 8000

---

## Functions

<a id="mpc_init"></a>

### `mpc_init`

`function` | [include/media_pcm.h:31](../../include/media_pcm.h#L31)

```c
void mpc_init(mpc_set *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mpc_set *` |  |  |

*Called by:* [`mpc_decode_media`](src.media_frames_run.c.md#mpc_decode_media)

---

<a id="mpc_free"></a>

### `mpc_free`

`function` | [include/media_pcm.h:32](../../include/media_pcm.h#L32)

```c
void mpc_free(mpc_set *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mpc_set *` |  |  |

---

<a id="mpc_push"></a>

### `mpc_push`

`function` | [include/media_pcm.h:35](../../include/media_pcm.h#L35)

```c
int mpc_push(mpc_set *s, uint32_t rate, uint32_t ch, const uint8_t *b, size_t n);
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

---

<a id="mpc_write"></a>

### `mpc_write`

`function` | [include/media_pcm.h:39](../../include/media_pcm.h#L39)

```c
int mpc_write(mf_io_fn wr, void *ctx, const mpc_set *s);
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

---

<a id="mpc_read"></a>

### `mpc_read`

`function` | [include/media_pcm.h:40](../../include/media_pcm.h#L40)

```c
int mpc_read(mf_io_fn rd, void *ctx, mpc_set *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rd` | `mf_io_fn` |  |  |
| `ctx` | `void *` |  |  |
| `out` | `mpc_set *` |  |  |

**Returns:** `int`

---

<a id="mpc_decode_media"></a>

### `mpc_decode_media`

`function` | [include/media_pcm.h:43](../../include/media_pcm.h#L43)

```c
int mpc_decode_media(const uint8_t *bytes, size_t len, mpc_set *out);
```

0 (out may be empty) or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bytes` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `mpc_set *` |  |  |

**Returns:** `int`

---

## Macros

<a id="mpc_max_bytes"></a>

### `MPC_MAX_BYTES`

`macro` | [include/media_pcm.h:19](../../include/media_pcm.h#L19)

```c
#define MPC_MAX_BYTES
```

---

<a id="mpc_max_ch"></a>

### `MPC_MAX_CH`

`macro` | [include/media_pcm.h:20](../../include/media_pcm.h#L20)

```c
#define MPC_MAX_CH
```

---

<a id="mpc_min_rate"></a>

### `MPC_MIN_RATE`

`macro` | [include/media_pcm.h:21](../../include/media_pcm.h#L21)

```c
#define MPC_MIN_RATE
```

---

<a id="mpc_max_rate"></a>

### `MPC_MAX_RATE`

`macro` | [include/media_pcm.h:22](../../include/media_pcm.h#L22)

```c
#define MPC_MAX_RATE
```

---

<a id="mpc_deadline_ms"></a>

### `MPC_DEADLINE_MS`

`macro` | [include/media_pcm.h:23](../../include/media_pcm.h#L23)

```c
#define MPC_DEADLINE_MS
```

---
