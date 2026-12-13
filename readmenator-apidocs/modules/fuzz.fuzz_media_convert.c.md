# `fuzz/fuzz_media_convert.c`

> Source: [fuzz/fuzz_media_convert.c:1](../../fuzz/fuzz_media_convert.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

fuzz_media_convert -- one converter across frames of hostile geometry and pixel format

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`FMZ_CANARY`](#fmz_canary), [`FMZ_MAX`](#fmz_max)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_media_convert_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_media_convert_h__mcv_audio["media_convert.mcv_audio"]
    n_include_media_convert_h__mcv_pcm_bytes["media_convert.mcv_pcm_bytes"]
    n_include_media_convert_h__mcv_video["media_convert.mcv_video"]
    n_include_media_convert_h__mcv_video_bytes["media_convert.mcv_video_bytes"]
    n_fuzz_fuzz_media_convert_c__LLVMFuzzerTestOneInput -.-> n_include_media_convert_h__mcv_audio
    n_fuzz_fuzz_media_convert_c__LLVMFuzzerTestOneInput -.-> n_include_media_convert_h__mcv_pcm_bytes
    n_fuzz_fuzz_media_convert_c__LLVMFuzzerTestOneInput -.-> n_include_media_convert_h__mcv_video
    n_fuzz_fuzz_media_convert_c__LLVMFuzzerTestOneInput -.-> n_include_media_convert_h__mcv_video_bytes
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_media_convert.c:16](../../fuzz/fuzz_media_convert.c#L16)

```c
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`mcv_audio`](include.media_convert.h.md#mcv_audio), [`mcv_pcm_bytes`](include.media_convert.h.md#mcv_pcm_bytes), [`mcv_video`](include.media_convert.h.md#mcv_video), [`mcv_video_bytes`](include.media_convert.h.md#mcv_video_bytes)

---

## Macros

<a id="fmz_canary"></a>

### `FMZ_CANARY`

`macro` | [fuzz/fuzz_media_convert.c:10](../../fuzz/fuzz_media_convert.c#L10)

```c
#define FMZ_CANARY
```

---

<a id="fmz_max"></a>

### `FMZ_MAX`

`macro` | [fuzz/fuzz_media_convert.c:11](../../fuzz/fuzz_media_convert.c#L11)

```c
#define FMZ_MAX
```

---
