# `src/svg_paint.c`

> Source: [src/svg_paint.c:1](../../src/svg_paint.c#L1) | language `c` | coverage 75.0% | [API index](../index.md)

svg_paint — Cairo back end for the shapes svg_render extracted.

## Contents

- **Functions:** [`svp_draw`](#svp_draw), [`svp_draw_ex`](#svp_draw_ex), [`svp_draw_images`](#svp_draw_images)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_svg_paint_c__svp_draw(["svp_draw"])
    n_src_svg_paint_c__svp_draw_ex(["svp_draw_ex"])
    n_src_svg_paint_c__svp_draw_images(["svp_draw_images"])
    n_src_svg_render_c__sv_fit["svg_render.sv_fit"]
    n_src_svg_paint_c__svp_draw --> n_src_svg_paint_c__svp_draw_ex
    n_src_svg_paint_c__svp_draw_ex --> n_src_svg_paint_c__svp_draw_images
    n_src_svg_paint_c__svp_draw_images -.-> n_src_svg_render_c__sv_fit
```

## Functions

<a id="svp_draw"></a>

### `svp_draw`

`function` | [src/svg_paint.c:139](../../src/svg_paint.c#L139)

```c
void svp_draw(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb)
```

Paints `img` into the rect [x, y, w, h] of `cr`, scaled uniformly and centred ("xMidYMid meet"). current_rgb is the inherited text colour, substituted wherever a shape asked for `currentColor` (packed 0xRRGGBB).

The Cairo state is saved and restored around the call, and painting is clipped to the rect, so a hostile transform can never draw outside the box the layout gave the image.

No-ops on a NULL argument or a non-positive rect.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `img` | `sv_image *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `current_rgb` | `int` |  |  |

> **Inherited:** Documentation from [`svp_draw`](#svp_draw) (include/svg_paint.h:31).

*Calls:* [`svp_draw_ex`](#svp_draw_ex)

---

<a id="svp_draw_ex"></a>

### `svp_draw_ex`

`function` | [src/svg_paint.c:144](../../src/svg_paint.c#L144)

```c
void svp_draw_ex(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb, int draw_text)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `img` | `sv_image *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `current_rgb` | `int` |  |  |
| `draw_text` | `int` |  |  |

*Calls:* [`svp_draw_images`](#svp_draw_images)

*Called by:* [`svp_draw`](#svp_draw)

---

<a id="svp_draw_images"></a>

### `svp_draw_images`

`function` | [src/svg_paint.c:229](../../src/svg_paint.c#L229)

```c
void svp_draw_images(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb, int draw_text, svp_image_fn image, void *ctx)
```

svp_draw_ex that also paints embedded images, through image.

Only the confined worker passes one: decoding hostile pixels is not the trusted side's work.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `img` | `sv_image *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `current_rgb` | `int` |  |  |
| `draw_text` | `int` |  |  |
| `image` | `svp_image_fn` |  |  |
| `ctx` | `void *` |  |  |

> **Inherited:** Documentation from [`svp_draw_images`](#svp_draw_images) (include/svg_paint.h:45).

*Calls:* [`sv_fit`](src.svg_render.c.md#sv_fit)

*Called by:* [`svp_draw_ex`](#svp_draw_ex)

---
