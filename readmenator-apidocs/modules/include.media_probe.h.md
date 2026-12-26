# `include/media_probe.h`

> Source: [include/media_probe.h:1](../../include/media_probe.h#L1) | language `h` | coverage 0.0% | [API index](../index.md)

## Contents

- **Structs:** [`mpr_info`](#mpr_info)
- **Enums:** [`mpr_container`](#mpr_container), [`mpr_status`](#mpr_status)
- **Type Aliases:** [`container`](#container)
- **Macros:** [`MPR_MAX_DEPTH`](#mpr_max_depth), [`MPR_MAX_BOXES`](#mpr_max_boxes), [`MPR_MAX_DIM`](#mpr_max_dim), [`MPR_MAX_DURATION_S`](#mpr_max_duration_s)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class mpr_container
    <<enum>> mpr_container
    class container
    <<type_alias>> container
    class mpr_info
    <<struct>> mpr_info
    class mpr_status
    <<enum>> mpr_status
```

## Structs

<a id="mpr_info"></a>

### `mpr_info`

`struct` | [include/media_probe.h:23](../../include/media_probe.h#L23)

```c
typedef struct mpr_info
```

---

## Enums

<a id="mpr_container"></a>

### `mpr_container`

`enum` | [include/media_probe.h:21](../../include/media_probe.h#L21)

```c
typedef enum mpr_container { MPR_NONE = 0, MPR_MP4, MPR_WEBM, MPR_AUDIO } mpr_container;
```

---

<a id="mpr_status"></a>

### `mpr_status`

`enum` | [include/media_probe.h:30](../../include/media_probe.h#L30)

```c
typedef enum mpr_status
```

---

## Type Aliases

<a id="container"></a>

### `container`

`type_alias` | [include/media_probe.h:22](../../include/media_probe.h#L22)

```c
typedef struct mpr_info { mpr_container container;
```

---

## Macros

<a id="mpr_max_depth"></a>

### `MPR_MAX_DEPTH`

`macro` | [include/media_probe.h:16](../../include/media_probe.h#L16)

```c
#define MPR_MAX_DEPTH
```

---

<a id="mpr_max_boxes"></a>

### `MPR_MAX_BOXES`

`macro` | [include/media_probe.h:17](../../include/media_probe.h#L17)

```c
#define MPR_MAX_BOXES
```

---

<a id="mpr_max_dim"></a>

### `MPR_MAX_DIM`

`macro` | [include/media_probe.h:18](../../include/media_probe.h#L18)

```c
#define MPR_MAX_DIM
```

---

<a id="mpr_max_duration_s"></a>

### `MPR_MAX_DURATION_S`

`macro` | [include/media_probe.h:19](../../include/media_probe.h#L19)

```c
#define MPR_MAX_DURATION_S
```

---
