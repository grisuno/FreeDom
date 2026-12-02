# `fuzz/fuzz_media_frames.c`

> Source: [fuzz/fuzz_media_frames.c:1](../../fuzz/fuzz_media_frames.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Structs:** [`src`](#src), [`sink`](#sink)
- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class src
    <<struct>> src
    class sink
    <<struct>> sink
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_media_frames_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_media_frames_h__mf_at["media_frames.mf_at"]
    n_include_media_frames_h__mf_free["media_frames.mf_free"]
    n_include_media_frames_h__mf_read["media_frames.mf_read"]
    n_include_media_frames_h__mf_write["media_frames.mf_write"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_media_frames_c__LLVMFuzzerTestOneInput -.-> n_include_media_frames_h__mf_at
    n_fuzz_fuzz_media_frames_c__LLVMFuzzerTestOneInput -.-> n_include_media_frames_h__mf_free
    n_fuzz_fuzz_media_frames_c__LLVMFuzzerTestOneInput -.-> n_include_media_frames_h__mf_read
    n_fuzz_fuzz_media_frames_c__LLVMFuzzerTestOneInput -.-> n_include_media_frames_h__mf_write
    n_fuzz_fuzz_media_frames_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="src"></a>

### `src`

`struct` `const` | [fuzz/fuzz_media_frames.c:12](../../fuzz/fuzz_media_frames.c#L12)

```c
typedef struct src { const uint8_t *d; size_t len, pos; } src;
```

---

<a id="sink"></a>

### `sink`

`struct` | [fuzz/fuzz_media_frames.c:20](../../fuzz/fuzz_media_frames.c#L20)

```c
typedef struct sink { uint8_t *b; size_t len, cap; } sink;
```

---

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_media_frames.c:34](../../fuzz/fuzz_media_frames.c#L34)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`mf_at`](include.media_frames.h.md#mf_at), [`mf_free`](include.media_frames.h.md#mf_free), [`mf_read`](include.media_frames.h.md#mf_read), [`mf_write`](include.media_frames.h.md#mf_write), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
