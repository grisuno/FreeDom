# `src/media_probe_audio.c`

> Source: [src/media_probe_audio.c:1](../../src/media_probe_audio.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Structs:** [`frame`](#frame)
- **Type Aliases:** [`samples`](#samples)
- **Functions:** [`mpra_probe`](#mpra_probe)
- **Macros:** [`OGG_PAGE`](#ogg_page), [`OGG_TAIL`](#ogg_tail)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class samples
    <<type_alias>> samples
    class frame
    <<struct>> frame
```

## Structs

<a id="frame"></a>

### `frame`

`struct` | [src/media_probe_audio.c:68](../../src/media_probe_audio.c#L68)

```c
typedef struct frame { uint32_t rate, kbps, samples; size_t size, side; } frame;
```

---

## Type Aliases

<a id="samples"></a>

### `samples`

`type_alias` | [src/media_probe_audio.c:67](../../src/media_probe_audio.c#L67)

```c
typedef struct frame { uint32_t rate, kbps, samples;
```

--- MPEG audio and ADTS ---

---

## Functions

<a id="mpra_probe"></a>

### `mpra_probe`

`function` | [src/media_probe_audio.c:130](../../src/media_probe_audio.c#L130)

```c
int mpra_probe(const uint8_t *d, size_t n, double *seconds)
```

1 when it is one of them, with *seconds its length (0 = unknown, may be not finite: the caller bounds it); 0 otherwise.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `seconds` | `double *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`mpra_probe`](#mpra_probe) (include/media_probe_audio.h:19).

---

## Macros

<a id="ogg_page"></a>

### `OGG_PAGE`

`macro` | [src/media_probe_audio.c:40](../../src/media_probe_audio.c#L40)

```c
#define OGG_PAGE
```

---

<a id="ogg_tail"></a>

### `OGG_TAIL`

`macro` | [src/media_probe_audio.c:41](../../src/media_probe_audio.c#L41)

```c
#define OGG_TAIL
```

---
