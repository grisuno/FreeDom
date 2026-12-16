# `include/fmp4.h`

> Source: [include/fmp4.h:1](../../include/fmp4.h#L1) | language `h` | coverage 14.3% | [API index](../index.md)

## Contents

- **Structs:** [`f4_track`](#f4_track), [`f4_init`](#f4_init), [`f4_seg`](#f4_seg)
- **Enums:** [`f4_kind`](#f4_kind)
- **Type Aliases:** [`default_dur`](#default_dur), [`t`](#t), [`len`](#len)
- **Macros:** [`F4_MAX_TRACKS`](#f4_max_tracks), [`F4_MAX_DEPTH`](#f4_max_depth), [`F4_MAX_BOXES`](#f4_max_boxes), [`F4_MAX_DIM`](#f4_max_dim), [`F4_MAX_TIME_US`](#f4_max_time_us), [`F4_MAX_SEGMENT`](#f4_max_segment)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class default_dur
    <<type_alias>> default_dur
    class f4_track
    <<struct>> f4_track
    class t
    <<type_alias>> t
    class f4_init
    <<struct>> f4_init
    class f4_kind
    <<enum>> f4_kind
    class len
    <<type_alias>> len
    class f4_seg
    <<struct>> f4_seg
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_include_fmp4_h__F4_MAX_SEGMENT(["F4_MAX_SEGMENT"])
    n_gui_bui_flow_c__time["bui_flow.time"]
    n_include_fmp4_h__F4_MAX_SEGMENT -.-> n_gui_bui_flow_c__time
```

## Structs

<a id="f4_track"></a>

### `f4_track`

`struct` | [include/fmp4.h:24](../../include/fmp4.h#L24)

```c
typedef struct f4_track
```

---

<a id="f4_init"></a>

### `f4_init`

`struct` | [include/fmp4.h:30](../../include/fmp4.h#L30)

```c
typedef struct f4_init
```

---

<a id="f4_seg"></a>

### `f4_seg`

`struct` | [include/fmp4.h:45](../../include/fmp4.h#L45)

```c
typedef struct f4_seg
```

---

## Enums

<a id="f4_kind"></a>

### `f4_kind`

`enum` | [include/fmp4.h:37](../../include/fmp4.h#L37)

```c
typedef enum f4_kind
```

---

## Type Aliases

<a id="default_dur"></a>

### `default_dur`

`type_alias` | [include/fmp4.h:23](../../include/fmp4.h#L23)

```c
typedef struct f4_track { uint32_t id, timescale, default_dur;
```

fmp4 -- cuts an ISO BMFF byte stream (Media Source Extensions) into initialization and media segments and reads their times (spec/mse.md).

Pure, bounded, no allocation: it never decodes.  #include <stddef.h> #include <stdint.h> #define F4_MAX_TRACKS   8 #define F4_MAX_DEPTH    6 #define F4_MAX_BOXES    4096 #define F4_MAX_DIM      16384u #define F4_MAX_TIME_US  ((int64_t)1000000 * 86400 * 365 * 10) /* A box or segment larger than this is an error: nobody streams it, and it would never complete. define F4_MAX_SEGMENT  ((size_t)(32u << 20))

---

<a id="t"></a>

### `t`

`type_alias` | [include/fmp4.h:29](../../include/fmp4.h#L29)

```c
typedef struct f4_init { f4_track t[F4_MAX_TRACKS];
```

---

<a id="len"></a>

### `len`

`type_alias` | [include/fmp4.h:44](../../include/fmp4.h#L44)

```c
typedef struct f4_seg { size_t len;
```

---

## Macros

<a id="f4_max_tracks"></a>

### `F4_MAX_TRACKS`

`macro` | [include/fmp4.h:16](../../include/fmp4.h#L16)

```c
#define F4_MAX_TRACKS
```

---

<a id="f4_max_depth"></a>

### `F4_MAX_DEPTH`

`macro` | [include/fmp4.h:17](../../include/fmp4.h#L17)

```c
#define F4_MAX_DEPTH
```

---

<a id="f4_max_boxes"></a>

### `F4_MAX_BOXES`

`macro` | [include/fmp4.h:18](../../include/fmp4.h#L18)

```c
#define F4_MAX_BOXES
```

---

<a id="f4_max_dim"></a>

### `F4_MAX_DIM`

`macro` | [include/fmp4.h:19](../../include/fmp4.h#L19)

```c
#define F4_MAX_DIM
```

---

<a id="f4_max_time_us"></a>

### `F4_MAX_TIME_US`

`macro` | [include/fmp4.h:20](../../include/fmp4.h#L20)

```c
#define F4_MAX_TIME_US
```

---

<a id="f4_max_segment"></a>

### `F4_MAX_SEGMENT`

`macro` | [include/fmp4.h:22](../../include/fmp4.h#L22)

```c
#define F4_MAX_SEGMENT
```

A box or segment larger than this is an error: nobody streams it, and it would never complete.

*Calls:* [`time`](gui.bui_flow.c.md#time)

---
