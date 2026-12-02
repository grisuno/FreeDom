# `src/media_frames_run.c`

> Source: [src/media_frames_run.c:1](../../src/media_frames_run.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

## Contents

- **Functions:** [`mf_decode_media`](#mf_decode_media)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_media_frames_run_c__mf_decode_media(["mf_decode_media"])
    n_include_chrome_layout_h__close["chrome_layout.close"]
    n_include_media_decoder_h__media_decoder_spawn["media_decoder.media_decoder_spawn"]
    n_include_media_frames_h__mf_init["media_frames.mf_init"]
    n_src_media_frames_run_c__mf_decode_media -.-> n_include_chrome_layout_h__close
    n_src_media_frames_run_c__mf_decode_media -.-> n_include_media_decoder_h__media_decoder_spawn
    n_src_media_frames_run_c__mf_decode_media -.-> n_include_media_frames_h__mf_init
```

## Functions

<a id="mf_decode_media"></a>

### `mf_decode_media`

`function` | [src/media_frames_run.c:93](../../src/media_frames_run.c#L93)

```c
int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out)
```

Decodes the media bytes in a fresh isolated decoder process (media_decoder_spawn), keeping frames by mf_admit, within MF_DEADLINE_MS.

0 (out may still be empty) or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bytes` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `mf_set *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`mf_decode_media`](#mf_decode_media) (include/media_frames.h:64).

*Calls:* [`close`](include.chrome_layout.h.md#close), [`media_decoder_spawn`](include.media_decoder.h.md#media_decoder_spawn), [`mf_init`](include.media_frames.h.md#mf_init)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/media_frames_run.c:6](../../src/media_frames_run.c#L6)

```c
#define _GNU_SOURCE
```

media_frames_run -- mf_decode_media: the media bytes go to a fresh isolated decoder process (media_decoder_spawn: no network, no filesystem writes) and come back as bounded frames (spec/media_frames.md).

Trusted side only; never in the confined worker.

---
