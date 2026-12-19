# `include/svg_render.h`

> Source: [include/svg_render.h:1](../../include/svg_render.h#L1) | language `h` | coverage 45.2% | [API index](../index.md)

## Contents

- **Structs:** [`sv_seg`](#sv_seg), [`sv_shape`](#sv_shape), [`sv_stop`](#sv_stop), [`sv_grad`](#sv_grad), [`sv_clip`](#sv_clip), [`sv_image`](#sv_image)
- **Enums:** [`sv_status`](#sv_status), [`sv_shape_kind`](#sv_shape_kind), [`sv_verb`](#sv_verb)
- **Type Aliases:** [`verb`](#verb), [`kind`](#kind), [`opacity`](#opacity), [`count`](#count), [`height`](#height)
- **Functions:** [`sv_fit`](#sv_fit)
- **Macros:** [`SV_MAX_SHAPES`](#sv_max_shapes), [`SV_MAX_POINTS`](#sv_max_points), [`SV_MAX_SEGS`](#sv_max_segs), [`SV_MAX_DEPTH`](#sv_max_depth), [`SV_TEXT_MAX`](#sv_text_max), [`SV_MAX_IDS`](#sv_max_ids), [`SV_MAX_GRADS`](#sv_max_grads), [`SV_MAX_STOPS`](#sv_max_stops), [`SV_MAX_CLIPS`](#sv_max_clips), [`SV_MAX_HREF`](#sv_max_href), [`SV_MAX_USE`](#sv_max_use), [`SV_MAX_VISITS`](#sv_max_visits), [`SV_MAX_INPUT`](#sv_max_input), [`SV_DEFAULT_W`](#sv_default_w)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class sv_status
    <<enum>> sv_status
    class sv_shape_kind
    <<enum>> sv_shape_kind
    class sv_verb
    <<enum>> sv_verb
    class verb
    <<type_alias>> verb
    class sv_seg
    <<struct>> sv_seg
    class kind
    <<type_alias>> kind
    class sv_shape
    <<struct>> sv_shape
    class opacity
    <<type_alias>> opacity
    class sv_stop
    <<struct>> sv_stop
    class sv_grad
    <<struct>> sv_grad
    class sv_grad_user_space
    <<type_alias>> sv_grad_user_space
    class count
    <<type_alias>> count
    class sv_clip
    <<struct>> sv_clip
    class height
    <<type_alias>> height
    class sv_image
    <<struct>> sv_image
```

## Structs

<a id="sv_seg"></a>

### `sv_seg`

`struct` | [include/svg_render.h:74](../../include/svg_render.h#L74)

```c
typedef struct sv_seg
```

---

<a id="sv_shape"></a>

### `sv_shape`

`struct` | [include/svg_render.h:84](../../include/svg_render.h#L84)

```c
typedef struct sv_shape
```

One paintable shape, already resolved: presentation attributes inherited from the <g> chain, and `m` the flattened affine transform of that chain (a,b,c,d,e,f in Cairo order).

Colours are packed 0xRRGGBB, -1 = none, CC_COLOR_CURRENT (-2) = currentColor (the painter substitutes the inherited text colour).

---

<a id="sv_stop"></a>

### `sv_stop`

`struct` | [include/svg_render.h:114](../../include/svg_render.h#L114)

```c
typedef struct sv_stop { double offset, opacity; int color; } sv_stop;
```

---

<a id="sv_grad"></a>

### `sv_grad`

`struct` | [include/svg_render.h:118](../../include/svg_render.h#L118)

```c
typedef struct sv_grad
```

Linear: c = x1 y1 x2 y2.

Radial: c = cx cy r fx fy. In the shape's user space, or in fractions of its bounding box.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`user_space`](#sv_grad-user_space) | type_alias | Linear: c = x1 y1 x2 y2. |

<a id="sv_grad-user_space"></a>

#### `sv_grad.user_space`

`type_alias` | [include/svg_render.h:118](../../include/svg_render.h#L118)

```c
typedef struct sv_grad { int radial, user_space;
```

Linear: c = x1 y1 x2 y2.

Radial: c = cx cy r fx fy. In the shape's user space, or in fractions of its bounding box.

---

<a id="sv_clip"></a>

### `sv_clip`

`struct` | [include/svg_render.h:128](../../include/svg_render.h#L128)

```c
typedef struct sv_clip { size_t first, count; int parent; } sv_clip;
```

The union of shapes[first, first+count), intersected with the parent clip (-1 none).

---

<a id="sv_image"></a>

### `sv_image`

`struct` | [include/svg_render.h:133](../../include/svg_render.h#L133)

```c
typedef struct sv_image
```

A parsed SVG.

LARGE (fixed pools): allocate on the HEAP, never on the stack. width/height are the intrinsic pixel dimensions; the viewBox (when present) is the user-space rect those dimensions map to.

---

## Enums

<a id="sv_status"></a>

### `sv_status`

`enum` | [include/svg_render.h:26](../../include/svg_render.h#L26)

```c
typedef enum sv_status
```

---

<a id="sv_shape_kind"></a>

### `sv_shape_kind`

`enum` | [include/svg_render.h:52](../../include/svg_render.h#L52)

```c
typedef enum sv_shape_kind
```

---

<a id="sv_verb"></a>

### `sv_verb`

`enum` | [include/svg_render.h:67](../../include/svg_render.h#L67)

```c
typedef enum sv_verb
```

A flattened path verb.

CUBIC carries two control points plus the end point; MOVE/LINE carry one point; CLOSE carries none. Quadratics and arcs are converted to cubics at parse time, so the painter only ever sees these four.

---

## Type Aliases

<a id="verb"></a>

### `verb`

`type_alias` | [include/svg_render.h:73](../../include/svg_render.h#L73)

```c
typedef struct sv_seg { int verb;
```

---

<a id="kind"></a>

### `kind`

`type_alias` | [include/svg_render.h:84](../../include/svg_render.h#L84)

```c
typedef struct sv_shape { int kind;
```

One paintable shape, already resolved: presentation attributes inherited from the <g> chain, and `m` the flattened affine transform of that chain (a,b,c,d,e,f in Cairo order).

Colours are packed 0xRRGGBB, -1 = none, CC_COLOR_CURRENT (-2) = currentColor (the painter substitutes the inherited text colour).

---

<a id="opacity"></a>

### `opacity`

`type_alias` | [include/svg_render.h:113](../../include/svg_render.h#L113)

```c
typedef struct sv_stop { double offset, opacity;
```

---

<a id="count"></a>

### `count`

`type_alias` | [include/svg_render.h:128](../../include/svg_render.h#L128)

```c
typedef struct sv_clip { size_t first, count;
```

The union of shapes[first, first+count), intersected with the parent clip (-1 none).

---

<a id="height"></a>

### `height`

`type_alias` | [include/svg_render.h:133](../../include/svg_render.h#L133)

```c
typedef struct sv_image { double width, height;
```

A parsed SVG.

LARGE (fixed pools): allocate on the HEAP, never on the stack. width/height are the intrinsic pixel dimensions; the viewBox (when present) is the user-space rect those dimensions map to.

---

## Functions

<a id="sv_fit"></a>

### `sv_fit`

`function` | [include/svg_render.h:164](../../include/svg_render.h#L164)

```c
void sv_fit(const sv_image *img, double dw, double dh, double *scale, double *off_x, double *off_y);
```

Maps the image's user space onto the destination rect [dx, dy, dw, dh] the way a `preserveAspectRatio="xMidYMid meet"` SVG does: uniform scale, centred.

Writes the scale and the translation the painter must apply. Never divides by zero (a degenerate viewBox yields scale 1 and no offset).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `sv_image *` |  |  |
| `dw` | `double` |  |  |
| `dh` | `double` |  |  |
| `scale` | `double *` |  |  |
| `off_x` | `double *` |  |  |
| `off_y` | `double *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_svg_render.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="sv_max_shapes"></a>

### `SV_MAX_SHAPES`

`macro` | [include/svg_render.h:33](../../include/svg_render.h#L33)

```c
#define SV_MAX_SHAPES
```

---

<a id="sv_max_points"></a>

### `SV_MAX_POINTS`

`macro` | [include/svg_render.h:34](../../include/svg_render.h#L34)

```c
#define SV_MAX_POINTS
```

---

<a id="sv_max_segs"></a>

### `SV_MAX_SEGS`

`macro` | [include/svg_render.h:35](../../include/svg_render.h#L35)

```c
#define SV_MAX_SEGS
```

---

<a id="sv_max_depth"></a>

### `SV_MAX_DEPTH`

`macro` | [include/svg_render.h:36](../../include/svg_render.h#L36)

```c
#define SV_MAX_DEPTH
```

---

<a id="sv_text_max"></a>

### `SV_TEXT_MAX`

`macro` | [include/svg_render.h:37](../../include/svg_render.h#L37)

```c
#define SV_TEXT_MAX
```

---

<a id="sv_max_ids"></a>

### `SV_MAX_IDS`

`macro` | [include/svg_render.h:38](../../include/svg_render.h#L38)

```c
#define SV_MAX_IDS
```

---

<a id="sv_max_grads"></a>

### `SV_MAX_GRADS`

`macro` | [include/svg_render.h:39](../../include/svg_render.h#L39)

```c
#define SV_MAX_GRADS
```

---

<a id="sv_max_stops"></a>

### `SV_MAX_STOPS`

`macro` | [include/svg_render.h:40](../../include/svg_render.h#L40)

```c
#define SV_MAX_STOPS
```

---

<a id="sv_max_clips"></a>

### `SV_MAX_CLIPS`

`macro` | [include/svg_render.h:41](../../include/svg_render.h#L41)

```c
#define SV_MAX_CLIPS
```

---

<a id="sv_max_href"></a>

### `SV_MAX_HREF`

`macro` | [include/svg_render.h:42](../../include/svg_render.h#L42)

```c
#define SV_MAX_HREF
```

---

<a id="sv_max_use"></a>

### `SV_MAX_USE`

`macro` | [include/svg_render.h:43](../../include/svg_render.h#L43)

```c
#define SV_MAX_USE
```

gradient href chain

---

<a id="sv_max_visits"></a>

### `SV_MAX_VISITS`

`macro` | [include/svg_render.h:44](../../include/svg_render.h#L44)

```c
#define SV_MAX_VISITS
```

nested <use>/clip references

---

<a id="sv_max_input"></a>

### `SV_MAX_INPUT`

`macro` | [include/svg_render.h:45](../../include/svg_render.h#L45)

```c
#define SV_MAX_INPUT
```

elements visited, <use> expansions included

---

<a id="sv_default_w"></a>

### `SV_DEFAULT_W`

`macro` | [include/svg_render.h:49](../../include/svg_render.h#L49)

```c
#define SV_DEFAULT_W
```

CSS default replaced-element size, used when the markup declares neither width/height nor a viewBox (CSS 2.1 §10.3.2).

---
