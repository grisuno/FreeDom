# `src/video_scan.c`

> Source: [src/video_scan.c:1](../../src/video_scan.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`vsc_document`](#vsc_document)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_video_scan_c__vsc_document(["vsc_document"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_video_scan_c__vsc_document -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="vsc_document"></a>

### `vsc_document`

`function` | [src/video_scan.c:11](../../src/video_scan.c#L11)

```c
int vsc_document(const char *body, size_t blen, char *out, size_t outsz)
```

Scans a body buffer for `.m3u8` (HLS) or `.mp4` (progressive) video URLs.

Writes the first found URL into [`out`](src.web_request.c.md#out) (bounded by `outsz`). Prefers .m3u8 over .mp4. Returns 1 if found, 0 otherwise.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `body` | `char *` |  |  |
| `blen` | `size_t` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---
