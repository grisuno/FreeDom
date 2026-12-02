# `include/js_canvas.h`

> Source: [include/js_canvas.h:1](../../include/js_canvas.h#L1) | language `h` | coverage 66.7% | [API index](../index.md)

## Contents

- **Functions:** [`jc_take_dirty`](#jc_take_dirty), [`jc_canvas_pixels`](#jc_canvas_pixels)

## Functions

<a id="jc_take_dirty"></a>

### `jc_take_dirty`

`function` | [include/js_canvas.h:23](../../include/js_canvas.h#L23)

```c
int jc_take_dirty(js_context *ctx);
```

Nonzero when any canvas may have changed pixels since the last call.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---

<a id="jc_canvas_pixels"></a>

### `jc_canvas_pixels`

`function` `const` | [include/js_canvas.h:28](../../include/js_canvas.h#L28)

```c
const uint8_t *jc_canvas_pixels(js_context *ctx, int32_t node, uint32_t *w, uint32_t *h);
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

---
