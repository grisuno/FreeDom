# `src/audio_sink.c`

> Source: [src/audio_sink.c:1](../../src/audio_sink.c#L1) | language `c` | coverage 42.9% | [API index](../index.md)

## Contents

- **Functions:** [`aus_init`](#aus_init), [`aus_stop`](#aus_stop), [`aus_play`](#aus_play)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`AUS_PLAYERS`](#aus_players), [`AUS_RETRY_MS`](#aus_retry_ms)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_audio_sink_c__aus_play(["aus_play"])
    n_src_audio_sink_c__aus_stop(["aus_stop"])
    n_include_chrome_layout_h__close["chrome_layout.close"]
    n_src_audio_sink_c__aus_play --> n_src_audio_sink_c__aus_stop
    n_src_audio_sink_c__aus_stop -.-> n_include_chrome_layout_h__close
```

## Functions

<a id="aus_init"></a>

### `aus_init`

`function` | [src/audio_sink.c:18](../../src/audio_sink.c#L18)

```c
void aus_init(aus_sink *s, int pipe_bytes)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `aus_sink *` |  |  |
| `pipe_bytes` | `int` |  |  |

---

<a id="aus_stop"></a>

### `aus_stop`

`function` | [src/audio_sink.c:25](../../src/audio_sink.c#L25)

```c
void aus_stop(aus_sink *s)
```

Kills and reaps the player: sound stops now, and the device is free when this returns.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `aus_sink *` |  |  |

> **Inherited:** Documentation from [`aus_stop`](#aus_stop) (include/audio_sink.h:35).

*Calls:* [`close`](include.chrome_layout.h.md#close)

*Called by:* [`aus_play`](#aus_play)

---

<a id="aus_play"></a>

### `aus_play`

`function` | [src/audio_sink.c:82](../../src/audio_sink.c#L82)

```c
void aus_play(aus_sink *s, const uint8_t *pcm, size_t len, int rate, int ch, uint64_t now_ms)
```

Plays len bytes at rate/ch, (re)spawning the player when needed. now_ms is monotonic.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `aus_sink *` |  |  |
| `pcm` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `rate` | `int` |  |  |
| `ch` | `int` |  |  |
| `now_ms` | `uint64_t` |  |  |

> **Inherited:** Documentation from [`aus_play`](#aus_play) (include/audio_sink.h:33).

*Calls:* [`aus_stop`](#aus_stop)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/audio_sink.c:4](../../src/audio_sink.c#L4)

```c
#define _GNU_SOURCE
```

audio_sink -- PCM output through the system's player.

See include/audio_sink.h.

---

<a id="aus_players"></a>

### `AUS_PLAYERS`

`macro` | [src/audio_sink.c:15](../../src/audio_sink.c#L15)

```c
#define AUS_PLAYERS
```

---

<a id="aus_retry_ms"></a>

### `AUS_RETRY_MS`

`macro` | [src/audio_sink.c:16](../../src/audio_sink.c#L16)

```c
#define AUS_RETRY_MS
```

---
