# `include/video_scan.h`

> Source: [include/video_scan.h:1](../../include/video_scan.h#L1) | language `h` | coverage 66.7% | [API index](../index.md)

First `.m3u8` (else `.mp4`) URL written in a document's bytes, scripts included: a player page

## Contents

- **Functions:** [`vsc_document`](#vsc_document)
- **Macros:** [`VSC_URL_MAX`](#vsc_url_max)

## Functions

<a id="vsc_document"></a>

### `vsc_document`

`function` | [include/video_scan.h:15](../../include/video_scan.h#L15)

```c
int vsc_document(const char *body, size_t blen, char *out, size_t outsz);
```

First `.m3u8` (else `.mp4`) URL written in a document's bytes, scripts included: a player page names its stream long before its script builds a <video>.

1 and out (NUL-terminated), 0 when there is none or it does not fit.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `body` | `char *` |  |  |
| `blen` | `size_t` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`jd_process_iframes`](src.js_embed.c.md#jd_process_iframes)

---

## Macros

<a id="vsc_url_max"></a>

### `VSC_URL_MAX`

`macro` | [include/video_scan.h:10](../../include/video_scan.h#L10)

```c
#define VSC_URL_MAX
```

---
