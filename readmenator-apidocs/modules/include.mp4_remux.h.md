# `include/mp4_remux.h`

> Source: [include/mp4_remux.h:1](../../include/mp4_remux.h#L1) | language `h` | coverage 0.0% | [API index](../index.md)

## Contents

- **Enums:** [`mrx_kind`](#mrx_kind), [`mrx_status`](#mrx_status)
- **Macros:** [`MRX_MAX_SAMPLES`](#mrx_max_samples), [`MRX_MAX_DEPTH`](#mrx_max_depth), [`MRX_MAX_BOXES`](#mrx_max_boxes), [`MRX_FRAG_MS`](#mrx_frag_ms)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class mrx_kind
    <<enum>> mrx_kind
    class mrx_status
    <<enum>> mrx_status
```

## Enums

<a id="mrx_kind"></a>

### `mrx_kind`

`enum` | [include/mp4_remux.h:21](../../include/mp4_remux.h#L21)

```c
typedef enum mrx_kind { MRX_VIDEO = 0, MRX_AUDIO = 1 } mrx_kind;
```

---

<a id="mrx_status"></a>

### `mrx_status`

`enum` | [include/mp4_remux.h:23](../../include/mp4_remux.h#L23)

```c
typedef enum mrx_status
```

---

## Macros

<a id="mrx_max_samples"></a>

### `MRX_MAX_SAMPLES`

`macro` | [include/mp4_remux.h:16](../../include/mp4_remux.h#L16)

```c
#define MRX_MAX_SAMPLES
```

---

<a id="mrx_max_depth"></a>

### `MRX_MAX_DEPTH`

`macro` | [include/mp4_remux.h:17](../../include/mp4_remux.h#L17)

```c
#define MRX_MAX_DEPTH
```

---

<a id="mrx_max_boxes"></a>

### `MRX_MAX_BOXES`

`macro` | [include/mp4_remux.h:18](../../include/mp4_remux.h#L18)

```c
#define MRX_MAX_BOXES
```

---

<a id="mrx_frag_ms"></a>

### `MRX_FRAG_MS`

`macro` | [include/mp4_remux.h:19](../../include/mp4_remux.h#L19)

```c
#define MRX_FRAG_MS
```

---
