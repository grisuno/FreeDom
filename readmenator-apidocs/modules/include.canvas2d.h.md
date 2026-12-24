# `include/canvas2d.h`

> Source: [include/canvas2d.h:1](../../include/canvas2d.h#L1) | language `h` | coverage 25.0% | [API index](../index.md)

## Contents

- **Enums:** [`c2d_status`](#c2d_status), [`c2d_cap`](#c2d_cap), [`c2d_join`](#c2d_join)
- **Type Aliases:** [`c2d_canvas`](#c2d_canvas)
- **Functions:** [`c2d_free`](#c2d_free), [`c2d_width`](#c2d_width), [`c2d_height`](#c2d_height), [`c2d_save`](#c2d_save), [`c2d_restore`](#c2d_restore), [`c2d_set_transform`](#c2d_set_transform), [`c2d_transform`](#c2d_transform), [`c2d_get_transform`](#c2d_get_transform), [`c2d_set_global_alpha`](#c2d_set_global_alpha), [`c2d_global_alpha`](#c2d_global_alpha), [`c2d_composite`](#c2d_composite), [`c2d_set_line_width`](#c2d_set_line_width), [`c2d_set_line_cap`](#c2d_set_line_cap), [`c2d_set_line_join`](#c2d_set_line_join), [`c2d_set_miter_limit`](#c2d_set_miter_limit), [`c2d_set_smoothing`](#c2d_set_smoothing), [`c2d_set_color`](#c2d_set_color), [`c2d_set_none`](#c2d_set_none), [`c2d_begin_path`](#c2d_begin_path), [`c2d_move_to`](#c2d_move_to), [`c2d_line_to`](#c2d_line_to), [`c2d_close_path`](#c2d_close_path), [`c2d_quad_to`](#c2d_quad_to), [`c2d_bezier_to`](#c2d_bezier_to), [`c2d_rect`](#c2d_rect), [`c2d_fill`](#c2d_fill), [`c2d_stroke`](#c2d_stroke), [`c2d_clip`](#c2d_clip), [`c2d_is_point_in_path`](#c2d_is_point_in_path), [`c2d_path_stash`](#c2d_path_stash), [`c2d_path_unstash`](#c2d_path_unstash), [`c2d_fill_rect`](#c2d_fill_rect), [`c2d_stroke_rect`](#c2d_stroke_rect), [`c2d_clear_rect`](#c2d_clear_rect), [`c2d_pixels`](#c2d_pixels), [`c2d_take_dirty`](#c2d_take_dirty), [`c2d_parse_color`](#c2d_parse_color), [`written`](#written)
- **Macros:** [`C2D_MAX_PIXELS`](#c2d_max_pixels), [`C2D_MAX_SIDE`](#c2d_max_side), [`C2D_MAX_STATE`](#c2d_max_state), [`C2D_MAX_DASH`](#c2d_max_dash), [`C2D_MAX_STOPS`](#c2d_max_stops), [`C2D_MAX_SCALE`](#c2d_max_scale), [`C2D_MAX_DASH_SEGMENTS`](#c2d_max_dash_segments), [`C2D_MAX_CLIPS`](#c2d_max_clips), [`C2D_MAX_CLIP_DATA`](#c2d_max_clip_data)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class c2d_canvas
    <<type_alias>> c2d_canvas
    class c2d_status
    <<enum>> c2d_status
    class c2d_cap
    <<enum>> c2d_cap
    class c2d_join
    <<enum>> c2d_join
```

## Enums

<a id="c2d_status"></a>

### `c2d_status`

`enum` | [include/canvas2d.h:38](../../include/canvas2d.h#L38)

```c
typedef enum c2d_status
```

---

<a id="c2d_cap"></a>

### `c2d_cap`

`enum` | [include/canvas2d.h:46](../../include/canvas2d.h#L46)

```c
typedef enum c2d_cap { C2D_CAP_BUTT = 0, C2D_CAP_ROUND, C2D_CAP_SQUARE } c2d_cap;
```

---

<a id="c2d_join"></a>

### `c2d_join`

`enum` | [include/canvas2d.h:47](../../include/canvas2d.h#L47)

```c
typedef enum c2d_join { C2D_JOIN_MITER = 0, C2D_JOIN_ROUND, C2D_JOIN_BEVEL } c2d_join;
```

---

## Type Aliases

<a id="c2d_canvas"></a>

### `c2d_canvas`

`type_alias` | [include/canvas2d.h:35](../../include/canvas2d.h#L35)

```c
typedef struct c2d_canvas c2d_canvas;
```

clip() calls one state may fold in, and their total path size (cairo path data entries); past * either the clip is empty until restore (spec/canvas2d.md). define C2D_MAX_CLIPS     16u define C2D_MAX_CLIP_DATA 65536u

---

## Functions

<a id="c2d_free"></a>

### `c2d_free`

`function` | [include/canvas2d.h:51](../../include/canvas2d.h#L51)

```c
void c2d_free(c2d_canvas *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_width"></a>

### `c2d_width`

`function` | [include/canvas2d.h:55](../../include/canvas2d.h#L55)

```c
uint32_t c2d_width(const c2d_canvas *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

**Returns:** `uint32_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_height"></a>

### `c2d_height`

`function` | [include/canvas2d.h:56](../../include/canvas2d.h#L56)

```c
uint32_t c2d_height(const c2d_canvas *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

**Returns:** `uint32_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_save"></a>

### `c2d_save`

`function` | [include/canvas2d.h:59](../../include/canvas2d.h#L59)

```c
void c2d_save(c2d_canvas *c);
```

--- state ---

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_restore"></a>

### `c2d_restore`

`function` | [include/canvas2d.h:60](../../include/canvas2d.h#L60)

```c
void c2d_restore(c2d_canvas *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_set_transform"></a>

### `c2d_set_transform`

`function` | [include/canvas2d.h:61](../../include/canvas2d.h#L61)

```c
void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `a` | `double` |  |  |
| `b` | `double` |  |  |
| `cc` | `double` |  |  |
| `d` | `double` |  |  |
| `e` | `double` |  |  |
| `f` | `double` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_transform"></a>

### `c2d_transform`

`function` | [include/canvas2d.h:62](../../include/canvas2d.h#L62)

```c
void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `a` | `double` |  |  |
| `b` | `double` |  |  |
| `cc` | `double` |  |  |
| `d` | `double` |  |  |
| `e` | `double` |  |  |
| `f` | `double` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_get_transform"></a>

### `c2d_get_transform`

`function` | [include/canvas2d.h:63](../../include/canvas2d.h#L63)

```c
void c2d_get_transform(const c2d_canvas *c, double m[6]);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `m` | `double [6]` |  |  |

---

<a id="c2d_set_global_alpha"></a>

### `c2d_set_global_alpha`

`function` | [include/canvas2d.h:64](../../include/canvas2d.h#L64)

```c
void c2d_set_global_alpha(c2d_canvas *c, double a);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `a` | `double` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_global_alpha"></a>

### `c2d_global_alpha`

`function` | [include/canvas2d.h:65](../../include/canvas2d.h#L65)

```c
double c2d_global_alpha(const c2d_canvas *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

**Returns:** `double`

---

<a id="c2d_composite"></a>

### `c2d_composite`

`function` `const` | [include/canvas2d.h:69](../../include/canvas2d.h#L69)

```c
const char *c2d_composite(const c2d_canvas *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

**Returns:** `char *`

---

<a id="c2d_set_line_width"></a>

### `c2d_set_line_width`

`function` | [include/canvas2d.h:70](../../include/canvas2d.h#L70)

```c
void c2d_set_line_width(c2d_canvas *c, double w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `w` | `double` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_set_line_cap"></a>

### `c2d_set_line_cap`

`function` | [include/canvas2d.h:71](../../include/canvas2d.h#L71)

```c
void c2d_set_line_cap(c2d_canvas *c, c2d_cap cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `cap` | `c2d_cap` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_set_line_join"></a>

### `c2d_set_line_join`

`function` | [include/canvas2d.h:72](../../include/canvas2d.h#L72)

```c
void c2d_set_line_join(c2d_canvas *c, c2d_join join);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `join` | `c2d_join` |  |  |

---

<a id="c2d_set_miter_limit"></a>

### `c2d_set_miter_limit`

`function` | [include/canvas2d.h:73](../../include/canvas2d.h#L73)

```c
void c2d_set_miter_limit(c2d_canvas *c, double m);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `m` | `double` |  |  |

---

<a id="c2d_set_smoothing"></a>

### `c2d_set_smoothing`

`function` | [include/canvas2d.h:76](../../include/canvas2d.h#L76)

```c
void c2d_set_smoothing(c2d_canvas *c, int on);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `on` | `int` |  |  |

---

<a id="c2d_set_color"></a>

### `c2d_set_color`

`function` | [include/canvas2d.h:79](../../include/canvas2d.h#L79)

```c
void c2d_set_color(c2d_canvas *c, int which, const double rgba[4]);
```

Fill/stroke style. which: 0 = fill, 1 = stroke. rgba components in [0,1], non-premultiplied.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `which` | `int` |  |  |
| `rgba` | `double [4]` |  |  |

---

<a id="c2d_set_none"></a>

### `c2d_set_none`

`function` | [include/canvas2d.h:85](../../include/canvas2d.h#L85)

```c
void c2d_set_none(c2d_canvas *c, int which);
```

A pattern or anything unrepresentable: paints transparent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `which` | `int` |  |  |

---

<a id="c2d_begin_path"></a>

### `c2d_begin_path`

`function` | [include/canvas2d.h:88](../../include/canvas2d.h#L88)

```c
void c2d_begin_path(c2d_canvas *c);
```

--- path ---

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_move_to"></a>

### `c2d_move_to`

`function` | [include/canvas2d.h:89](../../include/canvas2d.h#L89)

```c
void c2d_move_to(c2d_canvas *c, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput), [`Y`](src.js_canvas.c.md#y)

---

<a id="c2d_line_to"></a>

### `c2d_line_to`

`function` | [include/canvas2d.h:90](../../include/canvas2d.h#L90)

```c
void c2d_line_to(c2d_canvas *c, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput), [`Y`](src.js_canvas.c.md#y)

---

<a id="c2d_close_path"></a>

### `c2d_close_path`

`function` | [include/canvas2d.h:91](../../include/canvas2d.h#L91)

```c
void c2d_close_path(c2d_canvas *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

*Called by:* [`Y`](src.js_canvas.c.md#y)

---

<a id="c2d_quad_to"></a>

### `c2d_quad_to`

`function` | [include/canvas2d.h:92](../../include/canvas2d.h#L92)

```c
void c2d_quad_to(c2d_canvas *c, double cx, double cy, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `cx` | `double` |  |  |
| `cy` | `double` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput), [`Y`](src.js_canvas.c.md#y)

---

<a id="c2d_bezier_to"></a>

### `c2d_bezier_to`

`function` | [include/canvas2d.h:93](../../include/canvas2d.h#L93)

```c
void c2d_bezier_to(c2d_canvas *c, double c1x, double c1y, double c2x, double c2y, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `c1x` | `double` |  |  |
| `c1y` | `double` |  |  |
| `c2x` | `double` |  |  |
| `c2y` | `double` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput), [`Y`](src.js_canvas.c.md#y)

---

<a id="c2d_rect"></a>

### `c2d_rect`

`function` | [include/canvas2d.h:99](../../include/canvas2d.h#L99)

```c
void c2d_rect(c2d_canvas *c, double x, double y, double w, double h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_fill"></a>

### `c2d_fill`

`function` | [include/canvas2d.h:100](../../include/canvas2d.h#L100)

```c
void c2d_fill(c2d_canvas *c, int evenodd);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `evenodd` | `int` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_stroke"></a>

### `c2d_stroke`

`function` | [include/canvas2d.h:101](../../include/canvas2d.h#L101)

```c
void c2d_stroke(c2d_canvas *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_clip"></a>

### `c2d_clip`

`function` | [include/canvas2d.h:102](../../include/canvas2d.h#L102)

```c
void c2d_clip(c2d_canvas *c, int evenodd);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `evenodd` | `int` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_is_point_in_path"></a>

### `c2d_is_point_in_path`

`function` | [include/canvas2d.h:103](../../include/canvas2d.h#L103)

```c
int c2d_is_point_in_path(c2d_canvas *c, double x, double y, int evenodd);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `evenodd` | `int` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_path_stash"></a>

### `c2d_path_stash`

`function` | [include/canvas2d.h:107](../../include/canvas2d.h#L107)

```c
void c2d_path_stash(c2d_canvas *c);
```

Path2D support: set the current path aside (one level), replay another, then bring it back.

The stash is in the user space of the moment; the caller does not change the transform in between.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

---

<a id="c2d_path_unstash"></a>

### `c2d_path_unstash`

`function` | [include/canvas2d.h:108](../../include/canvas2d.h#L108)

```c
void c2d_path_unstash(c2d_canvas *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

---

<a id="c2d_fill_rect"></a>

### `c2d_fill_rect`

`function` | [include/canvas2d.h:111](../../include/canvas2d.h#L111)

```c
void c2d_fill_rect(c2d_canvas *c, double x, double y, double w, double h);
```

--- rectangles ---

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_stroke_rect"></a>

### `c2d_stroke_rect`

`function` | [include/canvas2d.h:112](../../include/canvas2d.h#L112)

```c
void c2d_stroke_rect(c2d_canvas *c, double x, double y, double w, double h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |

---

<a id="c2d_clear_rect"></a>

### `c2d_clear_rect`

`function` | [include/canvas2d.h:113](../../include/canvas2d.h#L113)

```c
void c2d_clear_rect(c2d_canvas *c, double x, double y, double w, double h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_pixels"></a>

### `c2d_pixels`

`function` `const` | [include/canvas2d.h:135](../../include/canvas2d.h#L135)

```c
const uint8_t *c2d_pixels(c2d_canvas *c, uint32_t *w, uint32_t *h, uint32_t *stride);
```

The surface as premultiplied ARGB32 (flushed), valid until the next operation.

NULL with zero sides for an empty canvas.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `w` | `uint32_t *` |  |  |
| `h` | `uint32_t *` |  |  |
| `stride` | `uint32_t *` |  |  |

**Returns:** `uint8_t *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput), [`jc_canvas_pixels`](src.js_canvas.c.md#jc_canvas_pixels)

---

<a id="c2d_take_dirty"></a>

### `c2d_take_dirty`

`function` | [include/canvas2d.h:137](../../include/canvas2d.h#L137)

```c
int c2d_take_dirty(c2d_canvas *c);
```

Nonzero once any pixel may have changed since the last c2d_take_dirty.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

**Returns:** `int`

---

<a id="c2d_parse_color"></a>

### `c2d_parse_color`

`function` | [include/canvas2d.h:141](../../include/canvas2d.h#L141)

```c
int c2d_parse_color(const char *s, double rgba[4]);
```

Parses a CSS color into non-premultiplied rgba in [0,1].

0 on success, -1 invalid.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `rgba` | `double [4]` |  |  |

**Returns:** `int`

---

<a id="written"></a>

### `written`

`function` | [include/canvas2d.h:143](../../include/canvas2d.h#L143)

```c
* written (cap >= 32 always suffices) or 0 when it does not fit. */ size_t c2d_serialize_color(const double rgba[4], char *out, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cap` |  | `32 always suffices` |  |

**Returns:** `*`

---

## Macros

<a id="c2d_max_pixels"></a>

### `C2D_MAX_PIXELS`

`macro` | [include/canvas2d.h:22](../../include/canvas2d.h#L22)

```c
#define C2D_MAX_PIXELS
```

---

<a id="c2d_max_side"></a>

### `C2D_MAX_SIDE`

`macro` | [include/canvas2d.h:23](../../include/canvas2d.h#L23)

```c
#define C2D_MAX_SIDE
```

---

<a id="c2d_max_state"></a>

### `C2D_MAX_STATE`

`macro` | [include/canvas2d.h:24](../../include/canvas2d.h#L24)

```c
#define C2D_MAX_STATE
```

---

<a id="c2d_max_dash"></a>

### `C2D_MAX_DASH`

`macro` | [include/canvas2d.h:25](../../include/canvas2d.h#L25)

```c
#define C2D_MAX_DASH
```

---

<a id="c2d_max_stops"></a>

### `C2D_MAX_STOPS`

`macro` | [include/canvas2d.h:26](../../include/canvas2d.h#L26)

```c
#define C2D_MAX_STOPS
```

---

<a id="c2d_max_scale"></a>

### `C2D_MAX_SCALE`

`macro` | [include/canvas2d.h:28](../../include/canvas2d.h#L28)

```c
#define C2D_MAX_SCALE
```

A transform scaling past this (or a line wider) paints nothing: bounded device geometry.

---

<a id="c2d_max_dash_segments"></a>

### `C2D_MAX_DASH_SEGMENTS`

`macro` | [include/canvas2d.h:30](../../include/canvas2d.h#L30)

```c
#define C2D_MAX_DASH_SEGMENTS
```

Dashes one stroke may generate; past it the stroke is drawn solid (bounded work).

---

<a id="c2d_max_clips"></a>

### `C2D_MAX_CLIPS`

`macro` | [include/canvas2d.h:33](../../include/canvas2d.h#L33)

```c
#define C2D_MAX_CLIPS
```

clip() calls one state may fold in, and their total path size (cairo path data entries); past either the clip is empty until restore (spec/canvas2d.md).

---

<a id="c2d_max_clip_data"></a>

### `C2D_MAX_CLIP_DATA`

`macro` | [include/canvas2d.h:34](../../include/canvas2d.h#L34)

```c
#define C2D_MAX_CLIP_DATA
```

---
