# `include/mse_wire.h`

> Source: [include/mse_wire.h:1](../../include/mse_wire.h#L1) | language `h` | coverage 41.7% | [API index](../index.md)

## Contents

- **Structs:** [`mw_req`](#mw_req), [`mw_rep`](#mw_rep)
- **Enums:** [`mw_op`](#mw_op)
- **Type Aliases:** [`sb`](#sb), [`status`](#status)
- **Functions:** [`mw_req_ok`](#mw_req_ok), [`mw_write_req`](#mw_write_req), [`mw_read_req`](#mw_read_req), [`mw_write_rep`](#mw_write_rep), [`mw_read_rep`](#mw_read_rep)
- **Macros:** [`MW_MAX_PLAYERS`](#mw_max_players), [`MW_MAX_SB`](#mw_max_sb), [`MW_MAX_RANGES`](#mw_max_ranges), [`MW_MAX_PAYLOAD`](#mw_max_payload), [`MW_MAX_FILE`](#mw_max_file), [`MW_MAX_PCM`](#mw_max_pcm), [`MW_MAX_TIME_US`](#mw_max_time_us), [`MW_RATE_ONE`](#mw_rate_one), [`MW_MAX_RATE`](#mw_max_rate), [`MW_F_PLAYING`](#mw_f_playing), [`MW_F_WAITING`](#mw_f_waiting), [`MW_F_ENDED`](#mw_f_ended), [`MW_F_SEEKING`](#mw_f_seeking)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class mw_op
    <<enum>> mw_op
    class sb
    <<type_alias>> sb
    class mw_req
    <<struct>> mw_req
    class status
    <<type_alias>> status
    class mw_rep
    <<struct>> mw_rep
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_include_mse_wire_h__MW_MAX_RATE(["MW_MAX_RATE"])
    n_include_mse_wire_h__sb(["sb"])
    n_include_mse_wire_h__MW_MAX_RATE --> n_include_mse_wire_h__sb
```

## Structs

<a id="mw_req"></a>

### `mw_req`

`struct` | [include/mse_wire.h:47](../../include/mse_wire.h#L47)

```c
typedef struct mw_req
```

---

<a id="mw_rep"></a>

### `mw_rep`

`struct` | [include/mse_wire.h:60](../../include/mse_wire.h#L60)

```c
typedef struct mw_rep
```

---

## Enums

<a id="mw_op"></a>

### `mw_op`

`enum` | [include/mse_wire.h:28](../../include/mse_wire.h#L28)

```c
typedef enum mw_op
```

---

## Type Aliases

<a id="sb"></a>

### `sb`

`type_alias` | [include/mse_wire.h:46](../../include/mse_wire.h#L46)

```c
typedef struct mw_req { uint32_t op, player, sb;
```

---

<a id="status"></a>

### `status`

`type_alias` | [include/mse_wire.h:59](../../include/mse_wire.h#L59)

```c
typedef struct mw_rep { int32_t status;
```

} mw_op; typedef struct mw_req { uint32_t op, player, sb; int64_t  a, b, c; uint32_t len; uint8_t *bytes;               /* owned by the reader's caller } mw_req; /* Reply flags. #define MW_F_PLAYING 1u            /* the clock is running #define MW_F_WAITING 2u            /* play was asked and there is no data at the position define MW_F_ENDED   4u define MW_F_SEEKING 8u

---

## Functions

<a id="mw_req_ok"></a>

### `mw_req_ok`

`function` | [include/mse_wire.h:72](../../include/mse_wire.h#L72)

```c
int mw_req_ok(const mw_req *q);
```

Pure: whether a request obeys every bound.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `mw_req *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_mse_wire.c.md#llvmfuzzertestoneinput)

---

<a id="mw_write_req"></a>

### `mw_write_req`

`function` | [include/mse_wire.h:74](../../include/mse_wire.h#L74)

```c
int mw_write_req(mw_io w, void *ctx, const mw_req *q);
```

0 or -1. mw_read_req allocates q->bytes when len > 0 and leaves nothing allocated on failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `mw_io` |  |  |
| `ctx` | `void *` |  |  |
| `q` | `mw_req *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_mse_wire.c.md#llvmfuzzertestoneinput)

---

<a id="mw_read_req"></a>

### `mw_read_req`

`function` | [include/mse_wire.h:75](../../include/mse_wire.h#L75)

```c
int mw_read_req(mw_io r, void *ctx, mw_req *q);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `mw_io` |  |  |
| `ctx` | `void *` |  |  |
| `q` | `mw_req *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_mse_wire.c.md#llvmfuzzertestoneinput)

---

<a id="mw_write_rep"></a>

### `mw_write_rep`

`function` | [include/mse_wire.h:76](../../include/mse_wire.h#L76)

```c
int mw_write_rep(mw_io w, void *ctx, const mw_rep *p);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `mw_io` |  |  |
| `ctx` | `void *` |  |  |
| `p` | `mw_rep *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_mse_wire.c.md#llvmfuzzertestoneinput)

---

<a id="mw_read_rep"></a>

### `mw_read_rep`

`function` | [include/mse_wire.h:77](../../include/mse_wire.h#L77)

```c
int mw_read_rep(mw_io r, void *ctx, mw_rep *p);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `mw_io` |  |  |
| `ctx` | `void *` |  |  |
| `p` | `mw_rep *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_mse_wire.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="mw_max_players"></a>

### `MW_MAX_PLAYERS`

`macro` | [include/mse_wire.h:18](../../include/mse_wire.h#L18)

```c
#define MW_MAX_PLAYERS
```

---

<a id="mw_max_sb"></a>

### `MW_MAX_SB`

`macro` | [include/mse_wire.h:19](../../include/mse_wire.h#L19)

```c
#define MW_MAX_SB
```

media elements with a MediaSource per page

---

<a id="mw_max_ranges"></a>

### `MW_MAX_RANGES`

`macro` | [include/mse_wire.h:20](../../include/mse_wire.h#L20)

```c
#define MW_MAX_RANGES
```

SourceBuffers of one MediaSource

---

<a id="mw_max_payload"></a>

### `MW_MAX_PAYLOAD`

`macro` | [include/mse_wire.h:21](../../include/mse_wire.h#L21)

```c
#define MW_MAX_PAYLOAD
```

---

<a id="mw_max_file"></a>

### `MW_MAX_FILE`

`macro` | [include/mse_wire.h:22](../../include/mse_wire.h#L22)

```c
#define MW_MAX_FILE
```

---

<a id="mw_max_pcm"></a>

### `MW_MAX_PCM`

`macro` | [include/mse_wire.h:23](../../include/mse_wire.h#L23)

```c
#define MW_MAX_PCM
```

MD_MAX_SEGMENT_BYTES

---

<a id="mw_max_time_us"></a>

### `MW_MAX_TIME_US`

`macro` | [include/mse_wire.h:24](../../include/mse_wire.h#L24)

```c
#define MW_MAX_TIME_US
```

---

<a id="mw_rate_one"></a>

### `MW_RATE_ONE`

`macro` | [include/mse_wire.h:25](../../include/mse_wire.h#L25)

```c
#define MW_RATE_ONE
```

---

<a id="mw_max_rate"></a>

### `MW_MAX_RATE`

`macro` | [include/mse_wire.h:26](../../include/mse_wire.h#L26)

```c
#define MW_MAX_RATE
```

volume and rate travel per mille

*Calls:* [`sb`](#sb)

---

<a id="mw_f_playing"></a>

### `MW_F_PLAYING`

`macro` | [include/mse_wire.h:55](../../include/mse_wire.h#L55)

```c
#define MW_F_PLAYING
```

Reply flags.

---

<a id="mw_f_waiting"></a>

### `MW_F_WAITING`

`macro` | [include/mse_wire.h:56](../../include/mse_wire.h#L56)

```c
#define MW_F_WAITING
```

the clock is running

---

<a id="mw_f_ended"></a>

### `MW_F_ENDED`

`macro` | [include/mse_wire.h:57](../../include/mse_wire.h#L57)

```c
#define MW_F_ENDED
```

play was asked and there is no data at the position

---

<a id="mw_f_seeking"></a>

### `MW_F_SEEKING`

`macro` | [include/mse_wire.h:58](../../include/mse_wire.h#L58)

```c
#define MW_F_SEEKING
```

---
