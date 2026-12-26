# `fuzz/fuzz_bookmark_io.c`

> Source: [fuzz/fuzz_bookmark_io.c:1](../../fuzz/fuzz_bookmark_io.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

bookmark files of other browsers and the codec of the sealed file (spec/bookmarks.md).

Oracles:

## Contents

- **Functions:** [`bkp_star_build`](#bkp_star_build), [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_bookmark_io_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_src_bookmark_io_c__bio_import["bookmark_io.bio_import"]
    n_src_shims_top_layer_js__show["top_layer.show"]
    n_fuzz_fuzz_bookmark_io_c__LLVMFuzzerTestOneInput -.-> n_src_bookmark_io_c__bio_import
    n_fuzz_fuzz_bookmark_io_c__LLVMFuzzerTestOneInput -.-> n_src_shims_top_layer_js__show
```

## Functions

<a id="bkp_star_build"></a>

### `bkp_star_build`

`function` | [fuzz/fuzz_bookmark_io.c:79](../../fuzz/fuzz_bookmark_io.c#L79)

```c
bkp_star_build(&st, (stp_rect)
```

Lays the star panel out under anchor (x, y, w, h), inside a win_w x win_h window.

Items are in window coordinates; *box is the panel. id not a link of t: both empty.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` |  |  |  |
| `stp_rect` |  |  |  |

> **Inherited:** Documentation from [`bkp_star_build`](#bkp_star_build) (include/bookmark_page.h:87).

---

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_bookmark_io.c:83](../../fuzz/fuzz_bookmark_io.c#L83)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`bio_import`](src.bookmark_io.c.md#bio_import), [`show`](src.shims.top_layer.js.md#show)

---
