# `src/fmp4.c`

> Source: [src/fmp4.c:1](../../src/fmp4.c#L1) | language `c` | coverage 11.8% | [API index](../index.md)

## Contents

- **Structs:** [`box`](#box), [`walk`](#walk), [`span`](#span)
- **Type Aliases:** [`boxes`](#boxes), [`hi`](#hi)
- **Functions:** [`f4_next`](#f4_next)
- **Macros:** [`US_PER_S`](#us_per_s), [`TRUN_DATA_OFFSET`](#trun_data_offset), [`TRUN_FIRST_FLAGS`](#trun_first_flags), [`TRUN_DURATION`](#trun_duration), [`TRUN_SIZE`](#trun_size), [`TRUN_FLAGS`](#trun_flags), [`TRUN_CTS`](#trun_cts), [`TFHD_BASE_OFFSET`](#tfhd_base_offset), [`TFHD_DESC_INDEX`](#tfhd_desc_index), [`TFHD_DURATION`](#tfhd_duration)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class box
    <<struct>> box
    class boxes
    <<type_alias>> boxes
    class walk
    <<struct>> walk
    class hi
    <<type_alias>> hi
    class span
    <<struct>> span
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_fmp4_c__f4_next(["f4_next"])
    n_include_hls_h__media["hls.media"]
    n_src_fmp4_c__f4_next -.-> n_include_hls_h__media
```

## Structs

<a id="box"></a>

### `box`

`struct` `const` | [src/fmp4.c:25](../../src/fmp4.c#L25)

```c
typedef struct box { const uint8_t *type, *body; size_t body_len, len; } box;
```

---

<a id="walk"></a>

### `walk`

`struct` | [src/fmp4.c:57](../../src/fmp4.c#L57)

```c
typedef struct walk { int boxes; f4_init *in; uint32_t movie_scale; } walk;
```

---

<a id="span"></a>

### `span`

`struct` | [src/fmp4.c:149](../../src/fmp4.c#L149)

```c
typedef struct span { int64_t dts, lo, hi; int any; } span;
```

Presentation span of one track fragment, in track units.

---

## Type Aliases

<a id="boxes"></a>

### `boxes`

`type_alias` | [src/fmp4.c:56](../../src/fmp4.c#L56)

```c
typedef struct walk { int boxes;
```

---

<a id="hi"></a>

### `hi`

`type_alias` | [src/fmp4.c:149](../../src/fmp4.c#L149)

```c
typedef struct span { int64_t dts, lo, hi;
```

Presentation span of one track fragment, in track units.

---

## Functions

<a id="f4_next"></a>

### `f4_next`

`function` | [src/fmp4.c:244](../../src/fmp4.c#L244)

```c
f4_kind f4_next(const uint8_t *d, size_t n, f4_init *init, f4_seg *seg)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `init` | `f4_init *` |  |  |
| `seg` | `f4_seg *` |  |  |

**Returns:** `f4_kind`

*Calls:* [`media`](include.hls.h.md#media)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_fmp4.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="us_per_s"></a>

### `US_PER_S`

`macro` | [src/fmp4.c:8](../../src/fmp4.c#L8)

```c
#define US_PER_S
```

---

<a id="trun_data_offset"></a>

### `TRUN_DATA_OFFSET`

`macro` | [src/fmp4.c:9](../../src/fmp4.c#L9)

```c
#define TRUN_DATA_OFFSET
```

---

<a id="trun_first_flags"></a>

### `TRUN_FIRST_FLAGS`

`macro` | [src/fmp4.c:10](../../src/fmp4.c#L10)

```c
#define TRUN_FIRST_FLAGS
```

---

<a id="trun_duration"></a>

### `TRUN_DURATION`

`macro` | [src/fmp4.c:11](../../src/fmp4.c#L11)

```c
#define TRUN_DURATION
```

---

<a id="trun_size"></a>

### `TRUN_SIZE`

`macro` | [src/fmp4.c:12](../../src/fmp4.c#L12)

```c
#define TRUN_SIZE
```

---

<a id="trun_flags"></a>

### `TRUN_FLAGS`

`macro` | [src/fmp4.c:13](../../src/fmp4.c#L13)

```c
#define TRUN_FLAGS
```

---

<a id="trun_cts"></a>

### `TRUN_CTS`

`macro` | [src/fmp4.c:14](../../src/fmp4.c#L14)

```c
#define TRUN_CTS
```

---

<a id="tfhd_base_offset"></a>

### `TFHD_BASE_OFFSET`

`macro` | [src/fmp4.c:15](../../src/fmp4.c#L15)

```c
#define TFHD_BASE_OFFSET
```

---

<a id="tfhd_desc_index"></a>

### `TFHD_DESC_INDEX`

`macro` | [src/fmp4.c:16](../../src/fmp4.c#L16)

```c
#define TFHD_DESC_INDEX
```

---

<a id="tfhd_duration"></a>

### `TFHD_DURATION`

`macro` | [src/fmp4.c:17](../../src/fmp4.c#L17)

```c
#define TFHD_DURATION
```

---
