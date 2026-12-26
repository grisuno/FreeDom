# `src/svg_paint.c`

> Source: [src/svg_paint.c:1](../../src/svg_paint.c#L1) | language `c` | coverage 80.0% | [API index](../index.md)

svg_paint — Cairo back end for the shapes svg_render extracted.

## Contents

- **Functions:** [`svp_draw`](#svp_draw), [`svp_draw_ex`](#svp_draw_ex), [`svp_draw_images`](#svp_draw_images)
- **Macros:** [`SVP_MAX_DASHES`](#svp_max_dashes)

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

`function` | [src/svg_paint.c:242](../../src/svg_paint.c#L242)

```c
void svp_draw_images(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb, int draw_text, svp_image_fn image, void *ctx)
```

svp_draw_ex that also paints embedded images, through image.

The confined worker decodes them there; the window only hands over surfaces a worker already decoded.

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

## Macros

<a id="svp_max_dashes"></a>

### `SVP_MAX_DASHES`

`macro` | [src/svg_paint.c:151](../../src/svg_paint.c#L151)

```c
#define SVP_MAX_DASHES
```

The dashes of the current path, unless there would be more of them than anyone can see: a hostile pattern of tiny dashes along a huge path is work without a picture.

---
