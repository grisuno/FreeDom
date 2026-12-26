# `src/mse_player.c`

> Source: [src/mse_player.c:1](../../src/mse_player.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Structs:** [`pic`](#pic), [`track`](#track), [`player`](#player), [`msp_hub`](#msp_hub)
- **Type Aliases:** [`pts`](#pts), [`player`](#player)
- **Functions:** [`queue_pic`](#queue_pic), [`msp_request`](#msp_request), [`msp_advance`](#msp_advance), [`msp_next_ms`](#msp_next_ms), [`msp_lock_frame`](#msp_lock_frame), [`msp_video_size`](#msp_video_size), [`msp_get_state`](#msp_get_state), [`msp_size_serial`](#msp_size_serial), [`msp_unlock_frame`](#msp_unlock_frame), [`msp_new`](#msp_new), [`msp_ref`](#msp_ref), [`msp_stop`](#msp_stop), [`msp_unref`](#msp_unref)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`PICS`](#pics), [`AUDIO_LEAD_US`](#audio_lead_us), [`RESUME_US`](#resume_us), [`POLL_MS`](#poll_ms), [`MAX_PCM`](#max_pcm), [`MAX_PIC_BYTES`](#max_pic_bytes), [`GET`](#get)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class pts
    <<type_alias>> pts
    class pic
    <<struct>> pic
    class player
    <<type_alias>> player
    class track
    <<struct>> track
    class player
    <<struct>> player
    class msp_hub
    <<struct>> msp_hub
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_mse_player_c__msp_video_size(["msp_video_size"])
    n_src_mse_player_c__msp_lock_frame(["msp_lock_frame"])
    n_src_mse_player_c__msp_unlock_frame(["msp_unlock_frame"])
    n_src_mse_player_c__GET(["GET"])
    n_include_util_h__read_full["util.read_full"]
    n_src_mse_player_c__msp_new(["msp_new"])
    n_include_audio_sink_h__aus_init["audio_sink.aus_init"]
    n_src_mse_player_c__msp_video_size --> n_src_mse_player_c__msp_lock_frame
    n_src_mse_player_c__msp_video_size --> n_src_mse_player_c__msp_unlock_frame
    n_src_mse_player_c__GET -.-> n_include_util_h__read_full
    n_src_mse_player_c__msp_new -.-> n_include_audio_sink_h__aus_init
```

## Structs

<a id="pic"></a>

### `pic`

`struct` | [src/mse_player.c:31](../../src/mse_player.c#L31)

```c
typedef struct pic { int64_t pts; int w, h; uint8_t *argb; } pic;
```

---

<a id="track"></a>

### `track`

`struct` | [src/mse_player.c:34](../../src/mse_player.c#L34)

```c
typedef struct track
```

---

<a id="player"></a>

### `player`

`struct` | [src/mse_player.c:53](../../src/mse_player.c#L53)

```c
struct player
```

---

<a id="msp_hub"></a>

### `msp_hub`

`struct` | [src/mse_player.c:65](../../src/mse_player.c#L65)

```c
struct msp_hub
```

---

## Type Aliases

<a id="pts"></a>

### `pts`

`type_alias` | [src/mse_player.c:30](../../src/mse_player.c#L30)

```c
typedef struct pic { int64_t pts;
```

#include <sys/wait.h> #include <time.h> #include <unistd.h> #include "audio_sink.h" #include "media_decoder.h" #include "util.h" #define PICS            4              /* decoded pictures waiting per track #define AUDIO_LEAD_US   180000         /* how early a PCM block is handed to the sound server #define RESUME_US       400000         /* data wanted ahead before a stalled clock restarts define POLL_MS         15 define MAX_PCM         ((size_t)(1u << 22)) define MAX_PIC_BYTES   ((size_t)8192 * 8192 * 4)

---

<a id="player"></a>

### `player`

`type_alias` | [src/mse_player.c:32](../../src/mse_player.c#L32)

```c
typedef struct player player;
```

---

## Functions

<a id="queue_pic"></a>

### `queue_pic`

`function` | [src/mse_player.c:316](../../src/mse_player.c#L316)

```c
queue_pic(k, (pic)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pic` |  |  |  |

---

<a id="msp_request"></a>

### `msp_request`

`function` | [src/mse_player.c:504](../../src/mse_player.c#L504)

```c
void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep)
```

Answers one worker request.

Always fills rep.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |
| `q` | `mw_req *` |  |  |
| `rep` | `mw_rep *` |  |  |

> **Inherited:** Documentation from [`msp_request`](#msp_request) (include/mse_player.h:34).

---

<a id="msp_advance"></a>

### `msp_advance`

`function` | [src/mse_player.c:516](../../src/mse_player.c#L516)

```c
int msp_advance(msp_hub *h)
```

Moves every player to now: 1 when some element has a new picture to paint.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`msp_advance`](#msp_advance) (include/mse_player.h:37).

---

<a id="msp_next_ms"></a>

### `msp_next_ms`

`function` | [src/mse_player.c:532](../../src/mse_player.c#L532)

```c
int msp_next_ms(msp_hub *h)
```

Milliseconds until msp_advance is worth calling again; -1 = nothing is playing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`msp_next_ms`](#msp_next_ms) (include/mse_player.h:39).

---

<a id="msp_lock_frame"></a>

### `msp_lock_frame`

`function` `const` | [src/mse_player.c:556](../../src/mse_player.c#L556)

```c
const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px)
```

The picture of the element with this node handle, locked until msp_unlock_frame; NULL (nothing locked) when it has none.

ARGB32, w * 4 bytes per row.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |
| `node` | `int` |  |  |
| `w` | `int *` |  |  |
| `h_px` | `int *` |  |  |

**Returns:** `uint8_t *`

> **Inherited:** Documentation from [`msp_lock_frame`](#msp_lock_frame) (include/mse_player.h:43).

*Called by:* [`msp_video_size`](#msp_video_size)

---

<a id="msp_video_size"></a>

### `msp_video_size`

`function` | [src/mse_player.c:570](../../src/mse_player.c#L570)

```c
int msp_video_size(msp_hub *h, int node, int *w, int *h_px)
```

The size of that picture: 1 and *w, *h_px, or 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |
| `node` | `int` |  |  |
| `w` | `int *` |  |  |
| `h_px` | `int *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`msp_video_size`](#msp_video_size) (include/mse_player.h:46).

*Calls:* [`msp_lock_frame`](#msp_lock_frame), [`msp_unlock_frame`](#msp_unlock_frame)

---

<a id="msp_get_state"></a>

### `msp_get_state`

`function` | [src/mse_player.c:576](../../src/mse_player.c#L576)

```c
msp_state msp_get_state(msp_hub *h, int node)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |
| `node` | `int` |  |  |

**Returns:** `msp_state`

*Called by:* [`media_bars_stale`](gui.bui_mse.c.md#media_bars_stale), [`paint_media_bar`](gui.bui_mse.c.md#paint_media_bar)

---

<a id="msp_size_serial"></a>

### `msp_size_serial`

`function` | [src/mse_player.c:597](../../src/mse_player.c#L597)

```c
unsigned msp_size_serial(msp_hub *h)
```

Advances whenever an answer of msp_video_size may have changed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |

**Returns:** `unsigned`

> **Inherited:** Documentation from [`msp_size_serial`](#msp_size_serial) (include/mse_player.h:52).

---

<a id="msp_unlock_frame"></a>

### `msp_unlock_frame`

`function` | [src/mse_player.c:605](../../src/mse_player.c#L605)

```c
void msp_unlock_frame(msp_hub *h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |

*Called by:* [`msp_video_size`](#msp_video_size)

---

<a id="msp_new"></a>

### `msp_new`

`function` | [src/mse_player.c:607](../../src/mse_player.c#L607)

```c
msp_hub *msp_new(int audio)
```

audio = 0: no sound is ever produced (headless).

One reference. NULL on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `audio` | `int` |  |  |

**Returns:** `msp_hub *`

> **Inherited:** Documentation from [`msp_new`](#msp_new) (include/mse_player.h:24).

*Calls:* [`aus_init`](include.audio_sink.h.md#aus_init)

---

<a id="msp_ref"></a>

### `msp_ref`

`function` | [src/mse_player.c:622](../../src/mse_player.c#L622)

```c
msp_hub *msp_ref(msp_hub *h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |

**Returns:** `msp_hub *`

---

<a id="msp_stop"></a>

### `msp_stop`

`function` | [src/mse_player.c:640](../../src/mse_player.c#L640)

```c
void msp_stop(msp_hub *h)
```

Ends playback for good: no decoder, sound or thread outlives the call and every later request is refused.

The window calls it when the page goes away, while the page's worker may still be finishing an operation. NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |

> **Inherited:** Documentation from [`msp_stop`](#msp_stop) (include/mse_player.h:29).

---

<a id="msp_unref"></a>

### `msp_unref`

`function` | [src/mse_player.c:647](../../src/mse_player.c#L647)

```c
void msp_unref(msp_hub *h)
```

Drops a reference; the last one stops and frees.

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |

> **Inherited:** Documentation from [`msp_unref`](#msp_unref) (include/mse_player.h:31).

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/mse_player.c:9](../../src/mse_player.c#L9)

```c
#define _GNU_SOURCE
```

mse_player -- MediaSource playback on the trusted side (spec/mse.md).

See include/mse_player.h.

Each SourceBuffer of a player has one decoder process and two threads: the feeder copies stored
segments into the decoder, the reader takes pictures and sound out of it. Both stop when the
decoder is killed (its pipes break) and [`stop`](src.shims.scheduler.js.md#stop) is set. One mutex guards the whole hub; nobody
holds it across pipe I/O or a join.

---

<a id="pics"></a>

### `PICS`

`macro` | [src/mse_player.c:24](../../src/mse_player.c#L24)

```c
#define PICS
```

---

<a id="audio_lead_us"></a>

### `AUDIO_LEAD_US`

`macro` | [src/mse_player.c:25](../../src/mse_player.c#L25)

```c
#define AUDIO_LEAD_US
```

decoded pictures waiting per track

---

<a id="resume_us"></a>

### `RESUME_US`

`macro` | [src/mse_player.c:26](../../src/mse_player.c#L26)

```c
#define RESUME_US
```

how early a PCM block is handed to the sound server

---

<a id="poll_ms"></a>

### `POLL_MS`

`macro` | [src/mse_player.c:27](../../src/mse_player.c#L27)

```c
#define POLL_MS
```

data wanted ahead before a stalled clock restarts

---

<a id="max_pcm"></a>

### `MAX_PCM`

`macro` | [src/mse_player.c:28](../../src/mse_player.c#L28)

```c
#define MAX_PCM
```

---

<a id="max_pic_bytes"></a>

### `MAX_PIC_BYTES`

`macro` | [src/mse_player.c:29](../../src/mse_player.c#L29)

```c
#define MAX_PIC_BYTES
```

---

<a id="get"></a>

### `GET`

`macro` | [src/mse_player.c:300](../../src/mse_player.c#L300)

```c
#define GET(v)
```

*Calls:* [`read_full`](include.util.h.md#read_full)

---
