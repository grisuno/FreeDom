# `include/audio_sink.h`

> Source: [include/audio_sink.h:1](../../include/audio_sink.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Structs:** [`aus_sink`](#aus_sink)
- **Type Aliases:** [`pid`](#pid)
- **Functions:** [`aus_init`](#aus_init), [`aus_play`](#aus_play), [`aus_stop`](#aus_stop)
- **Macros:** [`AUS_PIPE_HLS`](#aus_pipe_hls), [`AUS_PIPE_LIVE`](#aus_pipe_live)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class pid
    <<type_alias>> pid
    class aus_sink
    <<struct>> aus_sink
```

## Structs

<a id="aus_sink"></a>

### `aus_sink`

`struct` | [include/audio_sink.h:22](../../include/audio_sink.h#L22)

```c
typedef struct aus_sink
```

---

## Type Aliases

<a id="pid"></a>

### `pid`

`type_alias` | [include/audio_sink.h:21](../../include/audio_sink.h#L21)

```c
typedef struct aus_sink { pid_t pid;
```

~0.35 s: the caller paces every write itself

---

## Functions

<a id="aus_init"></a>

### `aus_init`

`function` | [include/audio_sink.h:31](../../include/audio_sink.h#L31)

```c
void aus_init(aus_sink *s, int pipe_bytes);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `aus_sink *` |  |  |
| `pipe_bytes` | `int` |  |  |

*Called by:* [`msp_new`](src.mse_player.c.md#msp_new)

---

<a id="aus_play"></a>

### `aus_play`

`function` | [include/audio_sink.h:33](../../include/audio_sink.h#L33)

```c
void aus_play(aus_sink *s, const uint8_t *pcm, size_t len, int rate, int ch, uint64_t now_ms);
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

---

<a id="aus_stop"></a>

### `aus_stop`

`function` | [include/audio_sink.h:35](../../include/audio_sink.h#L35)

```c
void aus_stop(aus_sink *s);
```

Kills and reaps the player: sound stops now, and the device is free when this returns.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `aus_sink *` |  |  |

---

## Macros

<a id="aus_pipe_hls"></a>

### `AUS_PIPE_HLS`

`macro` | [include/audio_sink.h:19](../../include/audio_sink.h#L19)

```c
#define AUS_PIPE_HLS
```

---

<a id="aus_pipe_live"></a>

### `AUS_PIPE_LIVE`

`macro` | [include/audio_sink.h:20](../../include/audio_sink.h#L20)

```c
#define AUS_PIPE_LIVE
```

~6 s of 44.1 kHz stereo: absorbs catch-up bursts

---
