# `src/canvas2d.c`

> Source: [src/canvas2d.c:1](../../src/canvas2d.c#L1) | language `c` | coverage 20.3% | [API index](../index.md)

## Contents

- **Structs:** [`c2d_style`](#c2d_style), [`c2d_state`](#c2d_state), [`c2d_canvas`](#c2d_canvas)
- **Type Aliases:** [`kind`](#kind), [`m`](#m)
- **Functions:** [`c2d_new`](#c2d_new), [`c2d_free`](#c2d_free), [`c2d_resize`](#c2d_resize), [`c2d_width`](#c2d_width), [`c2d_height`](#c2d_height), [`c2d_save`](#c2d_save), [`c2d_restore`](#c2d_restore), [`c2d_set_transform`](#c2d_set_transform), [`c2d_transform`](#c2d_transform), [`c2d_get_transform`](#c2d_get_transform), [`c2d_set_global_alpha`](#c2d_set_global_alpha), [`c2d_global_alpha`](#c2d_global_alpha), [`c2d_set_composite`](#c2d_set_composite), [`c2d_composite`](#c2d_composite), [`c2d_set_line_width`](#c2d_set_line_width), [`c2d_set_line_cap`](#c2d_set_line_cap), [`c2d_set_line_join`](#c2d_set_line_join), [`c2d_set_miter_limit`](#c2d_set_miter_limit), [`c2d_set_dash`](#c2d_set_dash), [`c2d_set_smoothing`](#c2d_set_smoothing), [`c2d_set_color`](#c2d_set_color), [`c2d_set_gradient`](#c2d_set_gradient), [`c2d_set_none`](#c2d_set_none), [`c2d_begin_path`](#c2d_begin_path), [`c2d_move_to`](#c2d_move_to), [`c2d_line_to`](#c2d_line_to), [`c2d_close_path`](#c2d_close_path), [`c2d_quad_to`](#c2d_quad_to), [`c2d_bezier_to`](#c2d_bezier_to), [`c2d_arc`](#c2d_arc), [`c2d_arc_to`](#c2d_arc_to), [`c2d_ellipse`](#c2d_ellipse), [`c2d_rect`](#c2d_rect), [`c2d_fill`](#c2d_fill), [`c2d_stroke`](#c2d_stroke), [`c2d_clip`](#c2d_clip), [`minutes`](#minutes), [`c2d_is_point_in_path`](#c2d_is_point_in_path), [`c2d_path_stash`](#c2d_path_stash), [`c2d_path_unstash`](#c2d_path_unstash), [`c2d_fill_rect`](#c2d_fill_rect), [`c2d_stroke_rect`](#c2d_stroke_rect), [`c2d_clear_rect`](#c2d_clear_rect), [`c2d_draw_image`](#c2d_draw_image), [`c2d_get_image_data`](#c2d_get_image_data), [`c2d_put_image_data`](#c2d_put_image_data), [`c2d_pixels`](#c2d_pixels), [`c2d_take_dirty`](#c2d_take_dirty), [`c2d_parse_color`](#c2d_parse_color), [`c2d_serialize_color`](#c2d_serialize_color)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`C2D_COORD_LIMIT`](#c2d_coord_limit), [`NOPS`](#nops)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class kind
    <<type_alias>> kind
    class c2d_style
    <<struct>> c2d_style
    class m
    <<type_alias>> m
    class c2d_state
    <<struct>> c2d_state
    class c2d_canvas
    <<struct>> c2d_canvas
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_canvas2d_c__c2d_transform(["c2d_transform"])
    n_include_fmp4_h__t["fmp4.t"]
    n_src_canvas2d_c__c2d_set_composite(["c2d_set_composite"])
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp"]
    n_src_canvas2d_c__c2d_set_color(["c2d_set_color"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_canvas2d_c__c2d_draw_image(["c2d_draw_image"])
    n_src_canvas2d_c__c2d_get_image_data(["c2d_get_image_data"])
    n_src_canvas2d_c__c2d_put_image_data(["c2d_put_image_data"])
    n_src_canvas2d_c__c2d_parse_color(["c2d_parse_color"])
    n_include_css_values_h__cv_parse_color_t7["css_values.cv_parse_color_t7"]
    n_src_canvas2d_c__c2d_transform -.-> n_include_fmp4_h__t
    n_src_canvas2d_c__c2d_set_composite -.-> n_gui_bui_tabs_c__strcmp
    n_src_canvas2d_c__c2d_set_color -.-> n_src_wamr_glue_c__memcpy
    n_src_canvas2d_c__c2d_draw_image -.-> n_src_wamr_glue_c__memcpy
    n_src_canvas2d_c__c2d_get_image_data -.-> n_src_wamr_glue_c__memcpy
    n_src_canvas2d_c__c2d_put_image_data -.-> n_src_wamr_glue_c__memcpy
    n_src_canvas2d_c__c2d_parse_color -.-> n_gui_bui_tabs_c__strcmp
    n_src_canvas2d_c__c2d_parse_color -.-> n_include_css_values_h__cv_parse_color_t7
```

## Structs

<a id="c2d_style"></a>

### `c2d_style`

`struct` | [src/canvas2d.c:21](../../src/canvas2d.c#L21)

```c
typedef struct c2d_style
```

---

<a id="c2d_state"></a>

### `c2d_state`

`struct` | [src/canvas2d.c:27](../../src/canvas2d.c#L27)

```c
typedef struct c2d_state
```

---

<a id="c2d_canvas"></a>

### `c2d_canvas`

`struct` | [src/canvas2d.c:44](../../src/canvas2d.c#L44)

```c
struct c2d_canvas
```

---

## Type Aliases

<a id="kind"></a>

### `kind`

`type_alias` | [src/canvas2d.c:20](../../src/canvas2d.c#L20)

```c
typedef struct c2d_style { int kind;
```

Inputs beyond this magnitude are clamped: Cairo's 24.8 fixed point (+-8.3M) cannot hold them and an * overflow would put the context in a permanent error state (healed below if it happens). define C2D_COORD_LIMIT 4.0e6

---

<a id="m"></a>

### `m`

`type_alias` | [src/canvas2d.c:26](../../src/canvas2d.c#L26)

```c
typedef struct c2d_state { cairo_matrix_t m;
```

---

## Functions

<a id="c2d_new"></a>

### `c2d_new`

`function` | [src/canvas2d.c:155](../../src/canvas2d.c#L155)

```c
c2d_status c2d_new(uint32_t w, uint32_t h, c2d_canvas **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `uint32_t` |  |  |
| `h` | `uint32_t` |  |  |
| `out` | `c2d_canvas **` |  |  |

**Returns:** `c2d_status`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_free"></a>

### `c2d_free`

`function` | [src/canvas2d.c:169](../../src/canvas2d.c#L169)

```c
void c2d_free(c2d_canvas *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

---

<a id="c2d_resize"></a>

### `c2d_resize`

`function` | [src/canvas2d.c:177](../../src/canvas2d.c#L177)

```c
c2d_status c2d_resize(c2d_canvas *c, uint32_t w, uint32_t h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `w` | `uint32_t` |  |  |
| `h` | `uint32_t` |  |  |

**Returns:** `c2d_status`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_width"></a>

### `c2d_width`

`function` | [src/canvas2d.c:187](../../src/canvas2d.c#L187)

```c
uint32_t c2d_width(const c2d_canvas *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

**Returns:** `uint32_t`

---

<a id="c2d_height"></a>

### `c2d_height`

`function` | [src/canvas2d.c:188](../../src/canvas2d.c#L188)

```c
uint32_t c2d_height(const c2d_canvas *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

**Returns:** `uint32_t`

---

<a id="c2d_save"></a>

### `c2d_save`

`function` | [src/canvas2d.c:192](../../src/canvas2d.c#L192)

```c
void c2d_save(c2d_canvas *c)
```

--- state ---

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

> **Inherited:** Documentation from [`c2d_save`](#c2d_save) (include/canvas2d.h:59).

---

<a id="c2d_restore"></a>

### `c2d_restore`

`function` | [src/canvas2d.c:202](../../src/canvas2d.c#L202)

```c
void c2d_restore(c2d_canvas *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

---

<a id="c2d_set_transform"></a>

### `c2d_set_transform`

`function` | [src/canvas2d.c:212](../../src/canvas2d.c#L212)

```c
void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f)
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

---

<a id="c2d_transform"></a>

### `c2d_transform`

`function` | [src/canvas2d.c:218](../../src/canvas2d.c#L218)

```c
void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f)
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

*Calls:* [`t`](include.fmp4.h.md#t)

---

<a id="c2d_get_transform"></a>

### `c2d_get_transform`

`function` | [src/canvas2d.c:229](../../src/canvas2d.c#L229)

```c
void c2d_get_transform(const c2d_canvas *c, double m[6])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `m` | `double [6]` |  |  |

---

<a id="c2d_set_global_alpha"></a>

### `c2d_set_global_alpha`

`function` | [src/canvas2d.c:236](../../src/canvas2d.c#L236)

```c
void c2d_set_global_alpha(c2d_canvas *c, double a)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `a` | `double` |  |  |

---

<a id="c2d_global_alpha"></a>

### `c2d_global_alpha`

`function` | [src/canvas2d.c:240](../../src/canvas2d.c#L240)

```c
double c2d_global_alpha(const c2d_canvas *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

**Returns:** `double`

---

<a id="c2d_set_composite"></a>

### `c2d_set_composite`

`function` | [src/canvas2d.c:242](../../src/canvas2d.c#L242)

```c
c2d_status c2d_set_composite(c2d_canvas *c, const char *op)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `op` | `char *` |  |  |

**Returns:** `c2d_status`

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_composite"></a>

### `c2d_composite`

`function` `const` | [src/canvas2d.c:248](../../src/canvas2d.c#L248)

```c
const char *c2d_composite(const c2d_canvas *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

**Returns:** `char *`

---

<a id="c2d_set_line_width"></a>

### `c2d_set_line_width`

`function` | [src/canvas2d.c:250](../../src/canvas2d.c#L250)

```c
void c2d_set_line_width(c2d_canvas *c, double w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `w` | `double` |  |  |

---

<a id="c2d_set_line_cap"></a>

### `c2d_set_line_cap`

`function` | [src/canvas2d.c:254](../../src/canvas2d.c#L254)

```c
void c2d_set_line_cap(c2d_canvas *c, c2d_cap cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `cap` | `c2d_cap` |  |  |

---

<a id="c2d_set_line_join"></a>

### `c2d_set_line_join`

`function` | [src/canvas2d.c:257](../../src/canvas2d.c#L257)

```c
void c2d_set_line_join(c2d_canvas *c, c2d_join join)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `join` | `c2d_join` |  |  |

---

<a id="c2d_set_miter_limit"></a>

### `c2d_set_miter_limit`

`function` | [src/canvas2d.c:260](../../src/canvas2d.c#L260)

```c
void c2d_set_miter_limit(c2d_canvas *c, double m)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `m` | `double` |  |  |

---

<a id="c2d_set_dash"></a>

### `c2d_set_dash`

`function` | [src/canvas2d.c:265](../../src/canvas2d.c#L265)

```c
c2d_status c2d_set_dash(c2d_canvas *c, const double *seg, size_t n, double offset)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `seg` | `double *` |  |  |
| `n` | `size_t` |  |  |
| `offset` | `double` |  |  |

**Returns:** `c2d_status`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_set_smoothing"></a>

### `c2d_set_smoothing`

`function` | [src/canvas2d.c:278](../../src/canvas2d.c#L278)

```c
void c2d_set_smoothing(c2d_canvas *c, int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `on` | `int` |  |  |

---

<a id="c2d_set_color"></a>

### `c2d_set_color`

`function` | [src/canvas2d.c:280](../../src/canvas2d.c#L280)

```c
void c2d_set_color(c2d_canvas *c, int which, const double rgba[4])
```

Fill/stroke style. which: 0 = fill, 1 = stroke. rgba components in [0,1], non-premultiplied.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `which` | `int` |  |  |
| `rgba` | `double [4]` |  |  |

> **Inherited:** Documentation from [`c2d_set_color`](#c2d_set_color) (include/canvas2d.h:79).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="c2d_set_gradient"></a>

### `c2d_set_gradient`

`function` | [src/canvas2d.c:289](../../src/canvas2d.c#L289)

```c
c2d_status c2d_set_gradient(c2d_canvas *c, int which, int kind, const double geo[6], const double *stops, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `which` | `int` |  |  |
| `kind` | `int` |  |  |
| `geo` | `double [6]` |  |  |
| `stops` | `double *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `c2d_status`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_set_none"></a>

### `c2d_set_none`

`function` | [src/canvas2d.c:314](../../src/canvas2d.c#L314)

```c
void c2d_set_none(c2d_canvas *c, int which)
```

A pattern or anything unrepresentable: paints transparent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `which` | `int` |  |  |

> **Inherited:** Documentation from [`c2d_set_none`](#c2d_set_none) (include/canvas2d.h:85).

---

<a id="c2d_begin_path"></a>

### `c2d_begin_path`

`function` | [src/canvas2d.c:324](../../src/canvas2d.c#L324)

```c
void c2d_begin_path(c2d_canvas *c)
```

--- path ---

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

> **Inherited:** Documentation from [`c2d_begin_path`](#c2d_begin_path) (include/canvas2d.h:88).

---

<a id="c2d_move_to"></a>

### `c2d_move_to`

`function` | [src/canvas2d.c:326](../../src/canvas2d.c#L326)

```c
void c2d_move_to(c2d_canvas *c, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

---

<a id="c2d_line_to"></a>

### `c2d_line_to`

`function` | [src/canvas2d.c:337](../../src/canvas2d.c#L337)

```c
void c2d_line_to(c2d_canvas *c, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

---

<a id="c2d_close_path"></a>

### `c2d_close_path`

`function` | [src/canvas2d.c:345](../../src/canvas2d.c#L345)

```c
void c2d_close_path(c2d_canvas *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

---

<a id="c2d_quad_to"></a>

### `c2d_quad_to`

`function` | [src/canvas2d.c:350](../../src/canvas2d.c#L350)

```c
void c2d_quad_to(c2d_canvas *c, double cx, double cy, double x, double y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `cx` | `double` |  |  |
| `cy` | `double` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

---

<a id="c2d_bezier_to"></a>

### `c2d_bezier_to`

`function` | [src/canvas2d.c:361](../../src/canvas2d.c#L361)

```c
void c2d_bezier_to(c2d_canvas *c, double c1x, double c1y, double c2x, double c2y, double x, double y)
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

---

<a id="c2d_arc"></a>

### `c2d_arc`

`function` | [src/canvas2d.c:381](../../src/canvas2d.c#L381)

```c
c2d_status c2d_arc(c2d_canvas *c, double x, double y, double r, double a0, double a1, int ccw)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `r` | `double` |  |  |
| `a0` | `double` |  |  |
| `a1` | `double` |  |  |
| `ccw` | `int` |  |  |

**Returns:** `c2d_status`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_arc_to"></a>

### `c2d_arc_to`

`function` | [src/canvas2d.c:393](../../src/canvas2d.c#L393)

```c
c2d_status c2d_arc_to(c2d_canvas *c, double x1, double y1, double x2, double y2, double r)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `x1` | `double` |  |  |
| `y1` | `double` |  |  |
| `x2` | `double` |  |  |
| `y2` | `double` |  |  |
| `r` | `double` |  |  |

**Returns:** `c2d_status`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_ellipse"></a>

### `c2d_ellipse`

`function` | [src/canvas2d.c:426](../../src/canvas2d.c#L426)

```c
c2d_status c2d_ellipse(c2d_canvas *c, double x, double y, double rx, double ry, double rot, double a0, double a1, int ccw)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `rx` | `double` |  |  |
| `ry` | `double` |  |  |
| `rot` | `double` |  |  |
| `a0` | `double` |  |  |
| `a1` | `double` |  |  |
| `ccw` | `int` |  |  |

**Returns:** `c2d_status`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_rect"></a>

### `c2d_rect`

`function` | [src/canvas2d.c:445](../../src/canvas2d.c#L445)

```c
void c2d_rect(c2d_canvas *c, double x, double y, double w, double h)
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

<a id="c2d_fill"></a>

### `c2d_fill`

`function` | [src/canvas2d.c:540](../../src/canvas2d.c#L540)

```c
void c2d_fill(c2d_canvas *c, int evenodd)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `evenodd` | `int` |  |  |

---

<a id="c2d_stroke"></a>

### `c2d_stroke`

`function` | [src/canvas2d.c:545](../../src/canvas2d.c#L545)

```c
void c2d_stroke(c2d_canvas *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

---

<a id="c2d_clip"></a>

### `c2d_clip`

`function` | [src/canvas2d.c:550](../../src/canvas2d.c#L550)

```c
void c2d_clip(c2d_canvas *c, int evenodd)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `evenodd` | `int` |  |  |

---

<a id="minutes"></a>

### `minutes`

`function` | [src/canvas2d.c:559](../../src/canvas2d.c#L559)

```c
* of clips of huge curves ran the tessellator for minutes (fuzz-c2d). Past the bound the clip * becomes empty (fail closed: nothing more is drawn until restore), and the path is kept. */ c2d_state *st
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c2d` | `fuzz-` |  |  |

**Returns:** `* of clips of huge curves ran the tessellator for`

---

<a id="c2d_is_point_in_path"></a>

### `c2d_is_point_in_path`

`function` | [src/canvas2d.c:583](../../src/canvas2d.c#L583)

```c
int c2d_is_point_in_path(c2d_canvas *c, double x, double y, int evenodd)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `evenodd` | `int` |  |  |

**Returns:** `int`

---

<a id="c2d_path_stash"></a>

### `c2d_path_stash`

`function` | [src/canvas2d.c:594](../../src/canvas2d.c#L594)

```c
void c2d_path_stash(c2d_canvas *c)
```

Path2D support: set the current path aside (one level), replay another, then bring it back.

The stash is in the user space of the moment; the caller does not change the transform in between.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

> **Inherited:** Documentation from [`c2d_path_stash`](#c2d_path_stash) (include/canvas2d.h:107).

---

<a id="c2d_path_unstash"></a>

### `c2d_path_unstash`

`function` | [src/canvas2d.c:601](../../src/canvas2d.c#L601)

```c
void c2d_path_unstash(c2d_canvas *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

---

<a id="c2d_fill_rect"></a>

### `c2d_fill_rect`

`function` | [src/canvas2d.c:636](../../src/canvas2d.c#L636)

```c
void c2d_fill_rect(c2d_canvas *c, double x, double y, double w, double h)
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

> **Inherited:** Documentation from [`c2d_fill_rect`](#c2d_fill_rect) (include/canvas2d.h:111).

---

<a id="c2d_stroke_rect"></a>

### `c2d_stroke_rect`

`function` | [src/canvas2d.c:637](../../src/canvas2d.c#L637)

```c
void c2d_stroke_rect(c2d_canvas *c, double x, double y, double w, double h)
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

`function` | [src/canvas2d.c:638](../../src/canvas2d.c#L638)

```c
void c2d_clear_rect(c2d_canvas *c, double x, double y, double w, double h)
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

<a id="c2d_draw_image"></a>

### `c2d_draw_image`

`function` | [src/canvas2d.c:642](../../src/canvas2d.c#L642)

```c
c2d_status c2d_draw_image(c2d_canvas *c, const uint8_t *argb, uint32_t w, uint32_t h, uint32_t stride, double sx, double sy, double sw, double sh, double dx, double dy, double dw, double dh)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `argb` | `uint8_t *` |  |  |
| `w` | `uint32_t` |  |  |
| `h` | `uint32_t` |  |  |
| `stride` | `uint32_t` |  |  |
| `sx` | `double` |  |  |
| `sy` | `double` |  |  |
| `sw` | `double` |  |  |
| `sh` | `double` |  |  |
| `dx` | `double` |  |  |
| `dy` | `double` |  |  |
| `dw` | `double` |  |  |
| `dh` | `double` |  |  |

**Returns:** `c2d_status`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_get_image_data"></a>

### `c2d_get_image_data`

`function` | [src/canvas2d.c:735](../../src/canvas2d.c#L735)

```c
c2d_status c2d_get_image_data(const c2d_canvas *c, int32_t x, int32_t y, uint32_t w, uint32_t h, uint8_t *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `x` | `int32_t` |  |  |
| `y` | `int32_t` |  |  |
| `w` | `uint32_t` |  |  |
| `h` | `uint32_t` |  |  |
| `out` | `uint8_t *` |  |  |

**Returns:** `c2d_status`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_put_image_data"></a>

### `c2d_put_image_data`

`function` | [src/canvas2d.c:765](../../src/canvas2d.c#L765)

```c
c2d_status c2d_put_image_data(c2d_canvas *c, const uint8_t *rgba, uint32_t w, uint32_t h, int32_t dx, int32_t dy, int32_t dirty_x, int32_t dirty_y, int32_t dirty_w, int32_t dirty_h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |
| `rgba` | `uint8_t *` |  |  |
| `w` | `uint32_t` |  |  |
| `h` | `uint32_t` |  |  |
| `dx` | `int32_t` |  |  |
| `dy` | `int32_t` |  |  |
| `dirty_x` | `int32_t` |  |  |
| `dirty_y` | `int32_t` |  |  |
| `dirty_w` | `int32_t` |  |  |
| `dirty_h` | `int32_t` |  |  |

**Returns:** `c2d_status`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas2d.c.md#llvmfuzzertestoneinput)

---

<a id="c2d_pixels"></a>

### `c2d_pixels`

`function` `const` | [src/canvas2d.c:802](../../src/canvas2d.c#L802)

```c
const uint8_t *c2d_pixels(c2d_canvas *c, uint32_t *w, uint32_t *h, uint32_t *stride)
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

> **Inherited:** Documentation from [`c2d_pixels`](#c2d_pixels) (include/canvas2d.h:135).

---

<a id="c2d_take_dirty"></a>

### `c2d_take_dirty`

`function` | [src/canvas2d.c:814](../../src/canvas2d.c#L814)

```c
int c2d_take_dirty(c2d_canvas *c)
```

Nonzero once any pixel may have changed since the last c2d_take_dirty.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `c2d_canvas *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`c2d_take_dirty`](#c2d_take_dirty) (include/canvas2d.h:137).

---

<a id="c2d_parse_color"></a>

### `c2d_parse_color`

`function` | [src/canvas2d.c:863](../../src/canvas2d.c#L863)

```c
int c2d_parse_color(const char *s, double rgba[4])
```

Parses a CSS color into non-premultiplied rgba in [0,1].

0 on success, -1 invalid.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `rgba` | `double [4]` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`c2d_parse_color`](#c2d_parse_color) (include/canvas2d.h:141).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp), [`cv_parse_color_t7`](include.css_values.h.md#cv_parse_color_t7)

---

<a id="c2d_serialize_color"></a>

### `c2d_serialize_color`

`function` | [src/canvas2d.c:885](../../src/canvas2d.c#L885)

```c
size_t c2d_serialize_color(const double rgba[4], char *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rgba` | `double [4]` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/canvas2d.c:4](../../src/canvas2d.c#L4)

```c
#define _GNU_SOURCE
```

canvas2d -- the 2D canvas engine over Cairo (spec/canvas2d.md).

See include/canvas2d.h.

---

<a id="c2d_coord_limit"></a>

### `C2D_COORD_LIMIT`

`macro` | [src/canvas2d.c:19](../../src/canvas2d.c#L19)

```c
#define C2D_COORD_LIMIT
```

Inputs beyond this magnitude are clamped: Cairo's 24.8 fixed point (+-8.3M) cannot hold them and an overflow would put the context in a permanent error state (healed below if it happens).

---

<a id="nops"></a>

### `NOPS`

`macro` | [src/canvas2d.c:70](../../src/canvas2d.c#L70)

```c
#define NOPS
```

---
