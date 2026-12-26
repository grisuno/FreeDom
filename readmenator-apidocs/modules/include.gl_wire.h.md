# `include/gl_wire.h`

> Source: [include/gl_wire.h:1](../../include/gl_wire.h#L1) | language `h` | coverage 54.8% | [API index](../index.md)

## Contents

- **Structs:** [`glw_cmd`](#glw_cmd), [`glw_hdr`](#glw_hdr), [`glw_reply`](#glw_reply)
- **Enums:** [`glw_status`](#glw_status), [`glw_op`](#glw_op), [`glw_ukind`](#glw_ukind)
- **Type Aliases:** [`op`](#op), [`flags`](#flags)
- **Functions:** [`glw_write_hdr`](#glw_write_hdr), [`glw_next`](#glw_next), [`glw_image_bytes`](#glw_image_bytes), [`glw_volume_bytes`](#glw_volume_bytes), [`glw_sized_format`](#glw_sized_format), [`glw_uniform_comps`](#glw_uniform_comps), [`glw_is_query`](#glw_is_query), [`glw_reply_next`](#glw_reply_next)
- **Macros:** [`GLW_MAX_STREAM`](#glw_max_stream), [`GLW_MAX_ARGS`](#glw_max_args), [`GLW_MAX_OBJECTS`](#glw_max_objects), [`GLW_MAX_DIM`](#glw_max_dim), [`GLW_MAX_SHADER`](#glw_max_shader), [`GLW_MAX_NAME`](#glw_max_name), [`GLW_MAX_BUFFER`](#glw_max_buffer), [`GLW_MAX_ATTRIBS`](#glw_max_attribs), [`GLW_MAX_UNITS`](#glw_max_units), [`GLW_MAX_UNIFORM`](#glw_max_uniform), [`GLW_MAX_DEPTH`](#glw_max_depth), [`GLW_MAX_TEXELS`](#glw_max_texels), [`GLW_MAX_LEVELS`](#glw_max_levels), [`GLW_MAX_SAMPLES`](#glw_max_samples), [`GLW_MAX_BINDINGS`](#glw_max_bindings), [`GLW_MAX_VARYINGS`](#glw_max_varyings), [`GLW_MAX_DRAW`](#glw_max_draw), [`GLW_MAX_REPLY`](#glw_max_reply), [`GLW_HDR_BYTES`](#glw_hdr_bytes), [`GLW_FLAG_WEBGL2`](#glw_flag_webgl2), [`GLW_FLAG_ALPHA`](#glw_flag_alpha), [`GLW_FLAG_DEPTH`](#glw_flag_depth), [`GLW_FLAG_STENCIL`](#glw_flag_stencil), [`GLW_MAX_CONTEXTS`](#glw_max_contexts)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class glw_status
    <<enum>> glw_status
    class glw_op
    <<enum>> glw_op
    class glw_ukind
    <<enum>> glw_ukind
    class op
    <<type_alias>> op
    class glw_cmd
    <<struct>> glw_cmd
    class flags
    <<type_alias>> flags
    class glw_hdr
    <<struct>> glw_hdr
    class glw_reply
    <<struct>> glw_reply
    class glw_reply_seq
    <<type_alias>> glw_reply_seq
```

## Structs

<a id="glw_cmd"></a>

### `glw_cmd`

`struct` | [include/gl_wire.h:184](../../include/gl_wire.h#L184)

```c
typedef struct glw_cmd
```

---

<a id="glw_hdr"></a>

### `glw_hdr`

`struct` | [include/gl_wire.h:200](../../include/gl_wire.h#L200)

```c
typedef struct glw_hdr { uint32_t ctx, w, h, flags; } glw_hdr;
```

---

<a id="glw_reply"></a>

### `glw_reply`

`struct` `const` | [include/gl_wire.h:237](../../include/gl_wire.h#L237)

```c
typedef struct glw_reply { uint32_t seq; int32_t value; const uint8_t *blob; uint32_t blob_len; } glw_reply;
```

--- replies: [u32 seq][i32 value][u32 blob_len][blob] ---

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`seq`](#glw_reply-seq) | type_alias | --- replies: [u32 seq][i32 value][u32 blob_len][blob] --- |

<a id="glw_reply-seq"></a>

#### `glw_reply.seq`

`type_alias` `const` | [include/gl_wire.h:237](../../include/gl_wire.h#L237)

```c
typedef struct glw_reply { uint32_t seq;
```

--- replies: [u32 seq][i32 value][u32 blob_len][blob] ---

---

## Enums

<a id="glw_status"></a>

### `glw_status`

`enum` | [include/gl_wire.h:38](../../include/gl_wire.h#L38)

```c
typedef enum glw_status
```

---

<a id="glw_op"></a>

### `glw_op`

`enum` | [include/gl_wire.h:50](../../include/gl_wire.h#L50)

```c
typedef enum glw_op
```

---

<a id="glw_ukind"></a>

### `glw_ukind`

`enum` | [include/gl_wire.h:175](../../include/gl_wire.h#L175)

```c
typedef enum glw_ukind
```

Uniform kinds (GLW_UNIFORM arg1).

---

## Type Aliases

<a id="op"></a>

### `op`

`type_alias` | [include/gl_wire.h:183](../../include/gl_wire.h#L183)

```c
typedef struct glw_cmd { uint16_t op;
```

---

<a id="flags"></a>

### `flags`

`type_alias` | [include/gl_wire.h:199](../../include/gl_wire.h#L199)

```c
typedef struct glw_hdr { uint32_t ctx, w, h, flags;
```

uint16_t op; uint16_t nargs; uint32_t a[GLW_MAX_ARGS]; const uint8_t *blob;   /* points into the stream; NULL when blob_len == 0 uint32_t blob_len; } glw_cmd; /* Stream header of one flush: [u32 ctx][u32 canvas_w][u32 canvas_h][u32 flags] then records. define GLW_HDR_BYTES 16u define GLW_FLAG_WEBGL2 1u define GLW_FLAG_ALPHA  2u define GLW_FLAG_DEPTH  4u define GLW_FLAG_STENCIL 8u define GLW_MAX_CONTEXTS 16u

---

## Functions

<a id="glw_write_hdr"></a>

### `glw_write_hdr`

`function` | [include/gl_wire.h:205](../../include/gl_wire.h#L205)

```c
void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h);
```

Writes the header into 16 bytes.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `GLW_HDR_BYTES` | `uint8_t out[ ]` |  |  |
| `h` | `glw_hdr *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_gpu_exec.c.md#llvmfuzzertestoneinput)

---

<a id="glw_next"></a>

### `glw_next`

`function` | [include/gl_wire.h:209](../../include/gl_wire.h#L209)

```c
int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out);
```

Decodes the record at *pos into *out and advances *pos.

1 = a record, 0 = end of stream, negative = -(glw_status) (the stream is invalid; stop).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `pos` | `size_t *` |  |  |
| `out` | `glw_cmd *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_gl_wire.c.md#llvmfuzzertestoneinput), [`gpu_exec_run`](src.gpu_exec.c.md#gpu_exec_run)

---

<a id="glw_image_bytes"></a>

### `glw_image_bytes`

`function` | [include/gl_wire.h:222](../../include/gl_wire.h#L222)

```c
size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type);
```

Bytes of a tightly packed w x h image of (format, type); 0 for an unknown pair or overflow.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `uint32_t` |  |  |
| `h` | `uint32_t` |  |  |
| `format` | `uint32_t` |  |  |
| `type` | `uint32_t` |  |  |

**Returns:** `size_t`

*Called by:* [`gpu_exec_run`](src.gpu_exec.c.md#gpu_exec_run)

---

<a id="glw_volume_bytes"></a>

### `glw_volume_bytes`

`function` | [include/gl_wire.h:225](../../include/gl_wire.h#L225)

```c
size_t glw_volume_bytes(uint32_t w, uint32_t h, uint32_t d, uint32_t format, uint32_t type);
```

Bytes of d such images one after another; 0 also past GLW_MAX_DEPTH or GLW_MAX_TEXELS.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `uint32_t` |  |  |
| `h` | `uint32_t` |  |  |
| `d` | `uint32_t` |  |  |
| `format` | `uint32_t` |  |  |
| `type` | `uint32_t` |  |  |

**Returns:** `size_t`

*Called by:* [`gpu_exec_run`](src.gpu_exec.c.md#gpu_exec_run)

---

<a id="glw_sized_format"></a>

### `glw_sized_format`

`function` | [include/gl_wire.h:228](../../include/gl_wire.h#L228)

```c
int glw_sized_format(uint32_t ifmt, uint32_t *format, uint32_t *type);
```

The (format, type) a sized internal format is uploaded with.

0 when it is not one of ES 3.0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ifmt` | `uint32_t` |  |  |
| `format` | `uint32_t *` |  |  |
| `type` | `uint32_t *` |  |  |

**Returns:** `int`

---

<a id="glw_uniform_comps"></a>

### `glw_uniform_comps`

`function` | [include/gl_wire.h:231](../../include/gl_wire.h#L231)

```c
uint32_t glw_uniform_comps(uint32_t kind);
```

Components of a uniform kind (matrices: 4/9/16), 0 if unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kind` | `uint32_t` |  |  |

**Returns:** `uint32_t`

---

<a id="glw_is_query"></a>

### `glw_is_query`

`function` | [include/gl_wire.h:234](../../include/gl_wire.h#L234)

```c
int glw_is_query(uint16_t op);
```

Nonzero for the ops that produce a reply record.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `op` | `uint16_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_gl_wire.c.md#llvmfuzzertestoneinput)

---

<a id="glw_reply_next"></a>

### `glw_reply_next`

`function` | [include/gl_wire.h:238](../../include/gl_wire.h#L238)

```c
int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `pos` | `size_t *` |  |  |
| `out` | `glw_reply *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_gl_wire.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_gpu_exec.c.md#llvmfuzzertestoneinput), [`gpu_client_exec`](src.gpu_proc.c.md#gpu_client_exec)

---

## Macros

<a id="glw_max_stream"></a>

### `GLW_MAX_STREAM`

`macro` | [include/gl_wire.h:19](../../include/gl_wire.h#L19)

```c
#define GLW_MAX_STREAM
```

---

<a id="glw_max_args"></a>

### `GLW_MAX_ARGS`

`macro` | [include/gl_wire.h:20](../../include/gl_wire.h#L20)

```c
#define GLW_MAX_ARGS
```

one flush, all records

---

<a id="glw_max_objects"></a>

### `GLW_MAX_OBJECTS`

`macro` | [include/gl_wire.h:21](../../include/gl_wire.h#L21)

```c
#define GLW_MAX_OBJECTS
```

---

<a id="glw_max_dim"></a>

### `GLW_MAX_DIM`

`macro` | [include/gl_wire.h:22](../../include/gl_wire.h#L22)

```c
#define GLW_MAX_DIM
```

ids per object kind: 1..GLW_MAX_OBJECTS

---

<a id="glw_max_shader"></a>

### `GLW_MAX_SHADER`

`macro` | [include/gl_wire.h:23](../../include/gl_wire.h#L23)

```c
#define GLW_MAX_SHADER
```

texture / renderbuffer / canvas side

---

<a id="glw_max_name"></a>

### `GLW_MAX_NAME`

`macro` | [include/gl_wire.h:24](../../include/gl_wire.h#L24)

```c
#define GLW_MAX_NAME
```

---

<a id="glw_max_buffer"></a>

### `GLW_MAX_BUFFER`

`macro` | [include/gl_wire.h:25](../../include/gl_wire.h#L25)

```c
#define GLW_MAX_BUFFER
```

attribute / uniform name (WebGL 1: 256)

---

<a id="glw_max_attribs"></a>

### `GLW_MAX_ATTRIBS`

`macro` | [include/gl_wire.h:26](../../include/gl_wire.h#L26)

```c
#define GLW_MAX_ATTRIBS
```

---

<a id="glw_max_units"></a>

### `GLW_MAX_UNITS`

`macro` | [include/gl_wire.h:27](../../include/gl_wire.h#L27)

```c
#define GLW_MAX_UNITS
```

---

<a id="glw_max_uniform"></a>

### `GLW_MAX_UNIFORM`

`macro` | [include/gl_wire.h:28](../../include/gl_wire.h#L28)

```c
#define GLW_MAX_UNIFORM
```

---

<a id="glw_max_depth"></a>

### `GLW_MAX_DEPTH`

`macro` | [include/gl_wire.h:29](../../include/gl_wire.h#L29)

```c
#define GLW_MAX_DEPTH
```

bytes of one uniform upload

---

<a id="glw_max_texels"></a>

### `GLW_MAX_TEXELS`

`macro` | [include/gl_wire.h:30](../../include/gl_wire.h#L30)

```c
#define GLW_MAX_TEXELS
```

layers of a 3D or array texture

---

<a id="glw_max_levels"></a>

### `GLW_MAX_LEVELS`

`macro` | [include/gl_wire.h:31](../../include/gl_wire.h#L31)

```c
#define GLW_MAX_LEVELS
```

w x h x d of one 3D image (anti-DoS)

---

<a id="glw_max_samples"></a>

### `GLW_MAX_SAMPLES`

`macro` | [include/gl_wire.h:32](../../include/gl_wire.h#L32)

```c
#define GLW_MAX_SAMPLES
```

mip levels of a GLW_MAX_DIM side

---

<a id="glw_max_bindings"></a>

### `GLW_MAX_BINDINGS`

`macro` | [include/gl_wire.h:33](../../include/gl_wire.h#L33)

```c
#define GLW_MAX_BINDINGS
```

---

<a id="glw_max_varyings"></a>

### `GLW_MAX_VARYINGS`

`macro` | [include/gl_wire.h:34](../../include/gl_wire.h#L34)

```c
#define GLW_MAX_VARYINGS
```

indexed uniform buffers

---

<a id="glw_max_draw"></a>

### `GLW_MAX_DRAW`

`macro` | [include/gl_wire.h:35](../../include/gl_wire.h#L35)

```c
#define GLW_MAX_DRAW
```

names of one GLW_TFB_VARYINGS

---

<a id="glw_max_reply"></a>

### `GLW_MAX_REPLY`

`macro` | [include/gl_wire.h:36](../../include/gl_wire.h#L36)

```c
#define GLW_MAX_REPLY
```

vertices x instances of one draw (anti-DoS)

---

<a id="glw_hdr_bytes"></a>

### `GLW_HDR_BYTES`

`macro` | [include/gl_wire.h:193](../../include/gl_wire.h#L193)

```c
#define GLW_HDR_BYTES
```

Stream header of one flush: [u32 ctx][u32 canvas_w][u32 canvas_h][u32 flags] then records.

---

<a id="glw_flag_webgl2"></a>

### `GLW_FLAG_WEBGL2`

`macro` | [include/gl_wire.h:194](../../include/gl_wire.h#L194)

```c
#define GLW_FLAG_WEBGL2
```

---

<a id="glw_flag_alpha"></a>

### `GLW_FLAG_ALPHA`

`macro` | [include/gl_wire.h:195](../../include/gl_wire.h#L195)

```c
#define GLW_FLAG_ALPHA
```

---

<a id="glw_flag_depth"></a>

### `GLW_FLAG_DEPTH`

`macro` | [include/gl_wire.h:196](../../include/gl_wire.h#L196)

```c
#define GLW_FLAG_DEPTH
```

---

<a id="glw_flag_stencil"></a>

### `GLW_FLAG_STENCIL`

`macro` | [include/gl_wire.h:197](../../include/gl_wire.h#L197)

```c
#define GLW_FLAG_STENCIL
```

---

<a id="glw_max_contexts"></a>

### `GLW_MAX_CONTEXTS`

`macro` | [include/gl_wire.h:198](../../include/gl_wire.h#L198)

```c
#define GLW_MAX_CONTEXTS
```

---
