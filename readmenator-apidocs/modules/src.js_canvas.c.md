# `src/js_canvas.c`

> Source: [src/js_canvas.c:1](../../src/js_canvas.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Structs:** [`jc_state`](#jc_state), [`jc_canvas`](#jc_canvas), [`jc_image`](#jc_image)
- **Type Aliases:** [`jc_canvas`](#jc_canvas)
- **Functions:** [`jc_install`](#jc_install), [`jc_take_dirty`](#jc_take_dirty), [`jc_canvas_pixels`](#jc_canvas_pixels)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`X`](#x), [`Y`](#y)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class jc_canvas
    <<type_alias>> jc_canvas
    class jc_state
    <<struct>> jc_state
    class jc_state_refs
    <<type_alias>> jc_state_refs
    class jc_canvas
    <<struct>> jc_canvas
    class jc_image
    <<struct>> jc_image
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_canvas_c__Y(["Y"])
    n_src_js_canvas_c__X(["X"])
    n_include_canvas2d_h__c2d_bezier_to["canvas2d.c2d_bezier_to"]
    n_include_canvas2d_h__c2d_close_path["canvas2d.c2d_close_path"]
    n_include_canvas2d_h__c2d_line_to["canvas2d.c2d_line_to"]
    n_include_canvas2d_h__c2d_move_to["canvas2d.c2d_move_to"]
    n_include_canvas2d_h__c2d_quad_to["canvas2d.c2d_quad_to"]
    n_src_js_canvas_c__jc_install(["jc_install"])
    n_src_js_native_c__jn_class_id["js_native.jn_class_id"]
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_js_canvas_c__jc_canvas_pixels(["jc_canvas_pixels"])
    n_include_canvas2d_h__c2d_pixels["canvas2d.c2d_pixels"]
    n_src_js_canvas_c__Y --> n_src_js_canvas_c__X
    n_src_js_canvas_c__Y -.-> n_include_canvas2d_h__c2d_bezier_to
    n_src_js_canvas_c__Y -.-> n_include_canvas2d_h__c2d_close_path
    n_src_js_canvas_c__Y -.-> n_include_canvas2d_h__c2d_line_to
    n_src_js_canvas_c__Y -.-> n_include_canvas2d_h__c2d_move_to
    n_src_js_canvas_c__Y -.-> n_include_canvas2d_h__c2d_quad_to
    n_src_js_canvas_c__jc_install -.-> n_src_js_native_c__jn_class_id
    n_src_js_canvas_c__jc_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_canvas_c__jc_install -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_canvas_c__jc_install -.-> n_src_wamr_glue_c__memcpy
    n_src_js_canvas_c__jc_canvas_pixels -.-> n_include_canvas2d_h__c2d_pixels
```

## Structs

<a id="jc_state"></a>

### `jc_state`

`struct` | [src/js_canvas.c:26](../../src/js_canvas.c#L26)

```c
typedef struct jc_state
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`refs`](#jc_state-refs) | type_alias |  |

<a id="jc_state-refs"></a>

#### `jc_state.refs`

`type_alias` | [src/js_canvas.c:26](../../src/js_canvas.c#L26)

```c
typedef struct jc_state { int refs;
```

---

<a id="jc_canvas"></a>

### `jc_canvas`

`struct` | [src/js_canvas.c:38](../../src/js_canvas.c#L38)

```c
struct jc_canvas
```

---

<a id="jc_image"></a>

### `jc_image`

`struct` | [src/js_canvas.c:45](../../src/js_canvas.c#L45)

```c
typedef struct jc_image
```

---

## Type Aliases

<a id="jc_canvas"></a>

### `jc_canvas`

`type_alias` | [src/js_canvas.c:25](../../src/js_canvas.c#L25)

```c
typedef struct jc_canvas jc_canvas;
```

One registry per worker (per context): budgets, the change flag and which element each canvas paints.

Refcounted by the state object and every canvas/image it made, so a finalizer never runs after the registry is gone.

---

## Functions

<a id="jc_install"></a>

### `jc_install`

`function` | [src/js_canvas.c:951](../../src/js_canvas.c#L951)

```c
jd_status jc_install(js_context *ctx, int load_images, jc_text_fn text, void *user)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `load_images` | `int` |  |  |
| `text` | `jc_text_fn` |  |  |
| `user` | `void *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jn_class_id`](src.js_native.c.md#jn_class_id), [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`does`](src.tab_child_js.c.md#does)

---

<a id="jc_take_dirty"></a>

### `jc_take_dirty`

`function` | [src/js_canvas.c:1005](../../src/js_canvas.c#L1005)

```c
int jc_take_dirty(js_context *ctx)
```

Nonzero when any canvas may have changed pixels since the last call.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jc_take_dirty`](#jc_take_dirty) (include/js_canvas.h:28).

---

<a id="jc_canvas_pixels"></a>

### `jc_canvas_pixels`

`function` `const` | [src/js_canvas.c:1013](../../src/js_canvas.c#L1013)

```c
const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h)
```

The pixels of the canvas whose element is live handle `node`: premultiplied ARGB32 with stride == width*4, valid until the next script runs.

NULL when that element has no 2D context or an empty one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `node` | `int32_t` |  |  |
| `w` | `uint32_t *` |  |  |
| `h` | `uint32_t *` |  |  |

**Returns:** `uint8_t *`

> **Inherited:** Documentation from [`jc_canvas_pixels`](#jc_canvas_pixels) (include/js_canvas.h:33).

*Calls:* [`c2d_pixels`](include.canvas2d.h.md#c2d_pixels)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/js_canvas.c:5](../../src/js_canvas.c#L5)

```c
#define _GNU_SOURCE
```

js_canvas -- CanvasRenderingContext2D over canvas2d and images loaded by script (spec/js_canvas.md).

See include/js_canvas.h.

---

<a id="x"></a>

### `X`

`macro` | [src/js_canvas.c:580](../../src/js_canvas.c#L580)

```c
#define X(k)
```

*Called by:* [`Y`](#y)

---

<a id="y"></a>

### `Y`

`macro` | [src/js_canvas.c:581](../../src/js_canvas.c#L581)

```c
#define Y(k)
```

*Calls:* [`c2d_bezier_to`](include.canvas2d.h.md#c2d_bezier_to), [`c2d_close_path`](include.canvas2d.h.md#c2d_close_path), [`c2d_line_to`](include.canvas2d.h.md#c2d_line_to), [`c2d_move_to`](include.canvas2d.h.md#c2d_move_to), [`c2d_quad_to`](include.canvas2d.h.md#c2d_quad_to), [`X`](#x)

---
