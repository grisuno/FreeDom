# `src/media_probe.c`

> Source: [src/media_probe.c:1](../../src/media_probe.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Structs:** [`walk`](#walk), [`mkv`](#mkv)
- **Type Aliases:** [`boxes`](#boxes), [`scale`](#scale)
- **Functions:** [`mpr_probe`](#mpr_probe)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class boxes
    <<type_alias>> boxes
    class walk
    <<struct>> walk
    class scale
    <<type_alias>> scale
    class mkv
    <<struct>> mkv
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_media_probe_c__mpr_probe(["mpr_probe"])
    n_include_media_probe_audio_h__mpra_probe["media_probe_audio.mpra_probe"]
    n_src_media_probe_c__mpr_probe -.-> n_include_media_probe_audio_h__mpra_probe
```

## Structs

<a id="walk"></a>

### `walk`

`struct` | [src/media_probe.c:15](../../src/media_probe.c#L15)

```c
typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk;
```

---

<a id="mkv"></a>

### `mkv`

`struct` | [src/media_probe.c:114](../../src/media_probe.c#L114)

```c
typedef struct mkv { uint64_t scale; double dur; int got_info; } mkv;
```

---

## Type Aliases

<a id="boxes"></a>

### `boxes`

`type_alias` | [src/media_probe.c:14](../../src/media_probe.c#L14)

```c
typedef struct walk { int boxes;
```

---

<a id="scale"></a>

### `scale`

`type_alias` | [src/media_probe.c:113](../../src/media_probe.c#L113)

```c
typedef struct mkv { uint64_t scale;
```

---

## Functions

<a id="mpr_probe"></a>

### `mpr_probe`

`function` | [src/media_probe.c:162](../../src/media_probe.c#L162)

```c
mpr_status mpr_probe(const uint8_t *data, size_t len, mpr_info *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `mpr_info *` |  |  |

**Returns:** `mpr_status`

*Calls:* [`mpra_probe`](include.media_probe_audio.h.md#mpra_probe)

---
