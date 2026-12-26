# `src/mp4_remux.c`

> Source: [src/mp4_remux.c:1](../../src/mp4_remux.c#L1) | language `c` | coverage 21.4% | [API index](../index.md)

## Contents

- **Structs:** [`span`](#span), [`box`](#box), [`sample`](#sample), [`track`](#track), [`sink`](#sink)
- **Type Aliases:** [`off`](#off), [`trak`](#trak)
- **Functions:** [`mrx_track`](#mrx_track)
- **Macros:** [`KEY_FLAGS`](#key_flags), [`DELTA_FLAGS`](#delta_flags), [`TRUN_FLAGS`](#trun_flags), [`TRUN_REC`](#trun_rec), [`TFHD_BASE_IS_MOOF`](#tfhd_base_is_moof)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class span
    <<struct>> span
    class box
    <<struct>> box
    class off
    <<type_alias>> off
    class sample
    <<struct>> sample
    class trak
    <<type_alias>> trak
    class track
    <<struct>> track
    class sink
    <<struct>> sink
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_mp4_remux_c__mrx_track(["mrx_track"])
    n_src_js_location_internal_h__header["js_location_internal.header"]
    n_src_mp4_remux_c__mrx_track -.-> n_src_js_location_internal_h__header
```

## Structs

<a id="span"></a>

### `span`

`struct` `const` | [src/mp4_remux.c:20](../../src/mp4_remux.c#L20)

```c
typedef struct span { const uint8_t *p; size_t n; } span;
```

---

<a id="box"></a>

### `box`

`struct` `const` | [src/mp4_remux.c:21](../../src/mp4_remux.c#L21)

```c
typedef struct box { const uint8_t *type; span body; size_t len; } box;
```

---

<a id="sample"></a>

### `sample`

`struct` | [src/mp4_remux.c:64](../../src/mp4_remux.c#L64)

```c
typedef struct sample { size_t off; uint32_t size, dur; int64_t dts, cts; int key; } sample;
```

---

<a id="track"></a>

### `track`

`struct` | [src/mp4_remux.c:66](../../src/mp4_remux.c#L66)

```c
typedef struct track
```

---

<a id="sink"></a>

### `sink`

`struct` | [src/mp4_remux.c:175](../../src/mp4_remux.c#L175)

```c
typedef struct sink { uint8_t *b; size_t n, cap; int bad; } sink;
```

---

## Type Aliases

<a id="off"></a>

### `off`

`type_alias` | [src/mp4_remux.c:63](../../src/mp4_remux.c#L63)

```c
typedef struct sample { size_t off;
```

---

<a id="trak"></a>

### `trak`

`type_alias` | [src/mp4_remux.c:65](../../src/mp4_remux.c#L65)

```c
typedef struct track { box trak;
```

---

## Functions

<a id="mrx_track"></a>

### `mrx_track`

`function` | [src/mp4_remux.c:305](../../src/mp4_remux.c#L305)

```c
mrx_status mrx_track(const uint8_t *d, size_t n, mrx_kind kind, uint8_t **out, size_t *out_len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `kind` | `mrx_kind` |  |  |
| `out` | `uint8_t **` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `mrx_status`

*Calls:* [`header`](src.js_location_internal.h.md#header)

---

## Macros

<a id="key_flags"></a>

### `KEY_FLAGS`

`macro` | [src/mp4_remux.c:9](../../src/mp4_remux.c#L9)

```c
#define KEY_FLAGS
```

---

<a id="delta_flags"></a>

### `DELTA_FLAGS`

`macro` | [src/mp4_remux.c:10](../../src/mp4_remux.c#L10)

```c
#define DELTA_FLAGS
```

sample_depends_on = 2

---

<a id="trun_flags"></a>

### `TRUN_FLAGS`

`macro` | [src/mp4_remux.c:11](../../src/mp4_remux.c#L11)

```c
#define TRUN_FLAGS
```

depends on others, not a sync sample

---

<a id="trun_rec"></a>

### `TRUN_REC`

`macro` | [src/mp4_remux.c:12](../../src/mp4_remux.c#L12)

```c
#define TRUN_REC
```

data offset; per sample: duration, size, flags, cts

---

<a id="tfhd_base_is_moof"></a>

### `TFHD_BASE_IS_MOOF`

`macro` | [src/mp4_remux.c:13](../../src/mp4_remux.c#L13)

```c
#define TFHD_BASE_IS_MOOF
```

---
