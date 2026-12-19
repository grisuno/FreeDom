# `src/svg_raster.c`

> Source: [src/svg_raster.c:1](../../src/svg_raster.c#L1) | language `c` | coverage 75.0% | [API index](../index.md)

svg_raster -- SVG served as an image, rasterized inside the confined worker. spec/svg_raster.md.

## Contents

- **Structs:** [`sr_images`](#sr_images)
- **Functions:** [`sr_sniff`](#sr_sniff), [`sr_rasterize`](#sr_rasterize)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_svg_raster_c__sr_rasterize(["sr_rasterize"])
    n_src_svg_raster_c__sr_sniff(["sr_sniff"])
    n_include_svg_paint_h__svp_draw_images["svg_paint.svp_draw_images"]
    n_src_svg_render_c__sv_parse["svg_render.sv_parse"]
    n_src_svg_raster_c__sr_rasterize --> n_src_svg_raster_c__sr_sniff
    n_src_svg_raster_c__sr_rasterize -.-> n_include_svg_paint_h__svp_draw_images
    n_src_svg_raster_c__sr_rasterize -.-> n_src_svg_render_c__sv_parse
```

## Structs

<a id="sr_images"></a>

### `sr_images`

`struct` | [src/svg_raster.c:53](../../src/svg_raster.c#L53)

```c
typedef struct sr_images
```

The embedded images of one SVG.

Decoded here because this runs in the confined worker, like any other image; a nested SVG is not one (img_decode takes bitmaps only), so nothing recurses.

---

## Functions

<a id="sr_sniff"></a>

### `sr_sniff`

`function` | [src/svg_raster.c:26](../../src/svg_raster.c#L26)

```c
int sr_sniff(const uint8_t *bytes, size_t len)
```

1 when the first element of the document (after BOM, whitespace, the XML declaration, comments and a doctype) is <svg; 0 otherwise.

Pure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bytes` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sr_sniff`](#sr_sniff) (include/svg_raster.h:30).

*Called by:* [`sr_rasterize`](#sr_rasterize)

---

<a id="sr_rasterize"></a>

### `sr_rasterize`

`function` | [src/svg_raster.c:93](../../src/svg_raster.c#L93)

```c
img_status sr_rasterize(const uint8_t *bytes, size_t len, img_pixels *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bytes` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `img_pixels *` |  |  |

**Returns:** `img_status`

*Calls:* [`svp_draw_images`](include.svg_paint.h.md#svp_draw_images), [`sr_sniff`](#sr_sniff), [`sv_parse`](src.svg_render.c.md#sv_parse)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_image_decode.c.md#llvmfuzzertestoneinput)

---
