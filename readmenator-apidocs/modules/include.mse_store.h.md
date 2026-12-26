# `include/mse_store.h`

> Source: [include/mse_store.h:1](../../include/mse_store.h#L1) | language `h` | coverage 23.8% | [API index](../index.md)

## Contents

- **Structs:** [`mst_init`](#mst_init), [`mst_seg`](#mst_seg), [`mst_store`](#mst_store), [`mst_range`](#mst_range)
- **Enums:** [`mst_status`](#mst_status)
- **Type Aliases:** [`end_us`](#end_us), [`init`](#init), [`end_us`](#end_us)
- **Functions:** [`mst_open`](#mst_open), [`mst_close`](#mst_close), [`mst_remove`](#mst_remove), [`mst_find`](#mst_find), [`mst_ranges`](#mst_ranges)
- **Macros:** [`MST_MAX_SEGS`](#mst_max_segs), [`MST_MAX_INITS`](#mst_max_inits), [`MST_MAX_INIT_BYTES`](#mst_max_init_bytes), [`MST_MAX_BYTES_VIDEO`](#mst_max_bytes_video), [`MST_MAX_BYTES_AUDIO`](#mst_max_bytes_audio), [`MST_GAP_US`](#mst_gap_us), [`MST_NO_INIT`](#mst_no_init)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class mst_init
    <<struct>> mst_init
    class end_us
    <<type_alias>> end_us
    class mst_seg
    <<struct>> mst_seg
    class init
    <<type_alias>> init
    class mst_store
    <<struct>> mst_store
    class mst_status
    <<enum>> mst_status
    class end_us
    <<type_alias>> end_us
    class mst_range
    <<struct>> mst_range
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_include_mse_store_h__MST_NO_INIT(["MST_NO_INIT"])
    n_src_shims_waapi_js__Animation_timeline["waapi.Animation.timeline"]
    n_include_mse_store_h__MST_NO_INIT -.-> n_src_shims_waapi_js__Animation_timeline
```

## Structs

<a id="mst_init"></a>

### `mst_init`

`struct` | [include/mse_store.h:25](../../include/mse_store.h#L25)

```c
typedef struct mst_init { uint8_t *d; size_t len; } mst_init;
```

---

<a id="mst_seg"></a>

### `mst_seg`

`struct` | [include/mse_store.h:29](../../include/mse_store.h#L29)

```c
typedef struct mst_seg
```

---

<a id="mst_store"></a>

### `mst_store`

`struct` | [include/mse_store.h:37](../../include/mse_store.h#L37)

```c
typedef struct mst_store
```

---

<a id="mst_range"></a>

### `mst_range`

`struct` | [include/mse_store.h:49](../../include/mse_store.h#L49)

```c
typedef struct mst_range { int64_t start_us, end_us; } mst_range;
```

---

## Enums

<a id="mst_status"></a>

### `mst_status`

`enum` | [include/mse_store.h:45](../../include/mse_store.h#L45)

```c
typedef enum mst_status
```

---

## Type Aliases

<a id="end_us"></a>

### `end_us`

`type_alias` | [include/mse_store.h:28](../../include/mse_store.h#L28)

```c
typedef struct mst_seg { int64_t start_us, end_us;
```

the segment opens by itself

---

<a id="init"></a>

### `init`

`type_alias` | [include/mse_store.h:36](../../include/mse_store.h#L36)

```c
typedef struct mst_store { mst_init init[MST_MAX_INITS];
```

---

<a id="end_us"></a>

### `end_us`

`type_alias` | [include/mse_store.h:48](../../include/mse_store.h#L48)

```c
typedef struct mst_range { int64_t start_us, end_us;
```

---

## Functions

<a id="mst_open"></a>

### `mst_open`

`function` | [include/mse_store.h:51](../../include/mse_store.h#L51)

```c
void mst_open(mst_store *s, size_t max_bytes);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mst_store *` |  |  |
| `max_bytes` | `size_t` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_fmp4.c.md#llvmfuzzertestoneinput)

---

<a id="mst_close"></a>

### `mst_close`

`function` | [include/mse_store.h:52](../../include/mse_store.h#L52)

```c
void mst_close(mst_store *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mst_store *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_fmp4.c.md#llvmfuzzertestoneinput)

---

<a id="mst_remove"></a>

### `mst_remove`

`function` | [include/mse_store.h:63](../../include/mse_store.h#L63)

```c
void mst_remove(mst_store *s, int64_t a_us, int64_t b_us);
```

Drops every segment wholly inside [a, b).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mst_store *` |  |  |
| `a_us` | `int64_t` |  |  |
| `b_us` | `int64_t` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_fmp4.c.md#llvmfuzzertestoneinput)

---

<a id="mst_find"></a>

### `mst_find`

`function` | [include/mse_store.h:67](../../include/mse_store.h#L67)

```c
long mst_find(const mst_store *s, int64_t t_us);
```

Index of the segment presenting t, or of the first one starting within MST_GAP_US after it; -1 when nothing does.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mst_store *` |  |  |
| `t_us` | `int64_t` |  |  |

**Returns:** `long`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_fmp4.c.md#llvmfuzzertestoneinput)

---

<a id="mst_ranges"></a>

### `mst_ranges`

`function` | [include/mse_store.h:69](../../include/mse_store.h#L69)

```c
size_t mst_ranges(const mst_store *s, mst_range *out, size_t max);
```

Buffered ranges, merged over MST_GAP_US; returns how many were written (<= max).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mst_store *` |  |  |
| `out` | `mst_range *` |  |  |
| `max` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_fmp4.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="mst_max_segs"></a>

### `MST_MAX_SEGS`

`macro` | [include/mse_store.h:17](../../include/mse_store.h#L17)

```c
#define MST_MAX_SEGS
```

---

<a id="mst_max_inits"></a>

### `MST_MAX_INITS`

`macro` | [include/mse_store.h:18](../../include/mse_store.h#L18)

```c
#define MST_MAX_INITS
```

---

<a id="mst_max_init_bytes"></a>

### `MST_MAX_INIT_BYTES`

`macro` | [include/mse_store.h:19](../../include/mse_store.h#L19)

```c
#define MST_MAX_INIT_BYTES
```

---

<a id="mst_max_bytes_video"></a>

### `MST_MAX_BYTES_VIDEO`

`macro` | [include/mse_store.h:20](../../include/mse_store.h#L20)

```c
#define MST_MAX_BYTES_VIDEO
```

---

<a id="mst_max_bytes_audio"></a>

### `MST_MAX_BYTES_AUDIO`

`macro` | [include/mse_store.h:21](../../include/mse_store.h#L21)

```c
#define MST_MAX_BYTES_AUDIO
```

---

<a id="mst_gap_us"></a>

### `MST_GAP_US`

`macro` | [include/mse_store.h:23](../../include/mse_store.h#L23)

```c
#define MST_GAP_US
```

Two segments this close play without a stall: one buffered range.

---

<a id="mst_no_init"></a>

### `MST_NO_INIT`

`macro` | [include/mse_store.h:27](../../include/mse_store.h#L27)

```c
#define MST_NO_INIT
```

*Calls:* [`Animation.timeline`](src.shims.waapi.js.md#animation-timeline)

---
