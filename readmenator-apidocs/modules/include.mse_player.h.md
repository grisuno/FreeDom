# `include/mse_player.h`

> Source: [include/mse_player.h:1](../../include/mse_player.h#L1) | language `h` | coverage 80.0% | [API index](../index.md)

## Contents

- **Structs:** [`msp_state`](#msp_state)
- **Type Aliases:** [`msp_hub`](#msp_hub)
- **Functions:** [`msp_new`](#msp_new), [`msp_ref`](#msp_ref), [`msp_stop`](#msp_stop), [`msp_unref`](#msp_unref), [`msp_request`](#msp_request), [`msp_advance`](#msp_advance), [`msp_next_ms`](#msp_next_ms), [`msp_lock_frame`](#msp_lock_frame), [`msp_unlock_frame`](#msp_unlock_frame), [`msp_video_size`](#msp_video_size), [`msp_size_serial`](#msp_size_serial)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class msp_hub
    <<type_alias>> msp_hub
    class msp_state
    <<struct>> msp_state
    class msp_state_volume
    <<type_alias>> msp_state_volume
```

## Structs

<a id="msp_state"></a>

### `msp_state`

`struct` | [include/mse_player.h:49](../../include/mse_player.h#L49)

```c
typedef struct msp_state { int known, playing, volume; /* per mille, 0 when muted */ double pos_s, total_s; } msp_state;
```

What the browser's own controls show of an element; known = the page plays it here, playing = it does so now or waits for data to go on.

Seconds; total 0 = unknown.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`volume`](#msp_state-volume) | type_alias | What the browser's own controls show of an element; known = the page plays it here, playing = it does so now or waits for data to go on. |

<a id="msp_state-volume"></a>

#### `msp_state.volume`

`type_alias` | [include/mse_player.h:49](../../include/mse_player.h#L49)

```c
typedef struct msp_state { int known, playing, volume;
```

What the browser's own controls show of an element; known = the page plays it here, playing = it does so now or waits for data to go on.

Seconds; total 0 = unknown.

---

## Type Aliases

<a id="msp_hub"></a>

### `msp_hub`

`type_alias` | [include/mse_player.h:20](../../include/mse_player.h#L20)

```c
typedef struct msp_hub msp_hub;
```

include "mse_wire.h"

---

## Functions

<a id="msp_new"></a>

### `msp_new`

`function` | [include/mse_player.h:24](../../include/mse_player.h#L24)

```c
msp_hub *msp_new(int audio);
```

audio = 0: no sound is ever produced (headless).

One reference. NULL on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `audio` | `int` |  |  |

**Returns:** `msp_hub *`

---

<a id="msp_ref"></a>

### `msp_ref`

`function` | [include/mse_player.h:25](../../include/mse_player.h#L25)

```c
msp_hub *msp_ref(msp_hub *h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |

**Returns:** `msp_hub *`

---

<a id="msp_stop"></a>

### `msp_stop`

`function` | [include/mse_player.h:29](../../include/mse_player.h#L29)

```c
void msp_stop(msp_hub *h);
```

Ends playback for good: no decoder, sound or thread outlives the call and every later request is refused.

The window calls it when the page goes away, while the page's worker may still be finishing an operation. NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |

---

<a id="msp_unref"></a>

### `msp_unref`

`function` | [include/mse_player.h:31](../../include/mse_player.h#L31)

```c
void msp_unref(msp_hub *h);
```

Drops a reference; the last one stops and frees.

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |

---

<a id="msp_request"></a>

### `msp_request`

`function` | [include/mse_player.h:34](../../include/mse_player.h#L34)

```c
void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep);
```

Answers one worker request.

Always fills rep.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |
| `q` | `mw_req *` |  |  |
| `rep` | `mw_rep *` |  |  |

---

<a id="msp_advance"></a>

### `msp_advance`

`function` | [include/mse_player.h:37](../../include/mse_player.h#L37)

```c
int msp_advance(msp_hub *h);
```

Moves every player to now: 1 when some element has a new picture to paint.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |

**Returns:** `int`

---

<a id="msp_next_ms"></a>

### `msp_next_ms`

`function` | [include/mse_player.h:39](../../include/mse_player.h#L39)

```c
int msp_next_ms(msp_hub *h);
```

Milliseconds until msp_advance is worth calling again; -1 = nothing is playing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |

**Returns:** `int`

---

<a id="msp_lock_frame"></a>

### `msp_lock_frame`

`function` `const` | [include/mse_player.h:43](../../include/mse_player.h#L43)

```c
const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px);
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

---

<a id="msp_unlock_frame"></a>

### `msp_unlock_frame`

`function` | [include/mse_player.h:44](../../include/mse_player.h#L44)

```c
void msp_unlock_frame(msp_hub *h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |

---

<a id="msp_video_size"></a>

### `msp_video_size`

`function` | [include/mse_player.h:46](../../include/mse_player.h#L46)

```c
int msp_video_size(msp_hub *h, int node, int *w, int *h_px);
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

---

<a id="msp_size_serial"></a>

### `msp_size_serial`

`function` | [include/mse_player.h:52](../../include/mse_player.h#L52)

```c
unsigned msp_size_serial(msp_hub *h);
```

Advances whenever an answer of msp_video_size may have changed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `msp_hub *` |  |  |

**Returns:** `unsigned`

---
