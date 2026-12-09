# `src/gl_wire.c`

> Source: [src/gl_wire.c:1](../../src/gl_wire.c#L1) | language `c` | coverage 40.0% | [API index](../index.md)

## Contents

- **Structs:** [`op_def`](#op_def)
- **Enums:** [`blob_kind`](#blob_kind)
- **Functions:** [`feedback`](#feedback), [`glw_image_bytes`](#glw_image_bytes), [`glw_uniform_comps`](#glw_uniform_comps), [`glw_is_query`](#glw_is_query), [`glw_next`](#glw_next), [`glw_read_hdr`](#glw_read_hdr), [`glw_write_hdr`](#glw_write_hdr), [`glw_check`](#glw_check), [`glw_append`](#glw_append), [`glw_reply_next`](#glw_reply_next), [`glw_reply_append`](#glw_reply_append)
- **Macros:** [`ANY`](#any)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class blob_kind
    <<enum>> blob_kind
    class op_def
    <<struct>> op_def
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_gl_wire_c__glw_check(["glw_check"])
    n_src_gl_wire_c__glw_next(["glw_next"])
    n_src_gl_wire_c__glw_read_hdr(["glw_read_hdr"])
    n_src_gl_wire_c__glw_append(["glw_append"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_gl_wire_c__glw_reply_append(["glw_reply_append"])
    n_src_gl_wire_c__glw_check --> n_src_gl_wire_c__glw_next
    n_src_gl_wire_c__glw_check --> n_src_gl_wire_c__glw_read_hdr
    n_src_gl_wire_c__glw_append -.-> n_src_wamr_glue_c__memcpy
    n_src_gl_wire_c__glw_reply_append -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="op_def"></a>

### `op_def`

`struct` `const` | [src/gl_wire.c:16](../../src/gl_wire.c#L16)

```c
typedef struct op_def { const char *args; uint8_t blob; uint8_t query; } op_def;
```

---

## Enums

<a id="blob_kind"></a>

### `blob_kind`

`enum` | [src/gl_wire.c:14](../../src/gl_wire.c#L14)

```c
typedef enum blob_kind { B_NONE = 0, B_SRC, B_NAME, B_IMG, B_SUBIMG, B_BUF, B_SUB, B_UNI } blob_kind;
```

Argument kinds, one char per argument: i any 32 bits   f float bits   n id 1..MAX   z id 0..MAX   d side 0..MAX_DIM x attrib index  k uniform kind l mip level   s buffer size o 0/1   r stride 0..255 c components 1..4   q count >= 1   e draw-buffer count 0..8 uppercase: an enumeration set (see in_set).

---

## Functions

<a id="feedback"></a>

### `feedback`

`function` | [src/gl_wire.c:115](../../src/gl_wire.c#L115)

```c
* transform feedback (out of scope) */ case 'T': return ANY(v, 0x8892, 0x8893, 0x8F36, 0x8F37, 0x8A11);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `scope` | `of` |  |  |

**Returns:** `* transform`

---

<a id="glw_image_bytes"></a>

### `glw_image_bytes`

`function` | [src/gl_wire.c:181](../../src/gl_wire.c#L181)

```c
size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type)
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

> **Inherited:** Documentation from [`glw_image_bytes`](#glw_image_bytes) (include/gl_wire.h:171).

---

<a id="glw_uniform_comps"></a>

### `glw_uniform_comps`

`function` | [src/gl_wire.c:206](../../src/gl_wire.c#L206)

```c
uint32_t glw_uniform_comps(uint32_t kind)
```

Components of a uniform kind (matrices: 4/9/16), 0 if unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kind` | `uint32_t` |  |  |

**Returns:** `uint32_t`

> **Inherited:** Documentation from [`glw_uniform_comps`](#glw_uniform_comps) (include/gl_wire.h:174).

---

<a id="glw_is_query"></a>

### `glw_is_query`

`function` | [src/gl_wire.c:211](../../src/gl_wire.c#L211)

```c
int glw_is_query(uint16_t op)
```

Nonzero for the ops that produce a reply record.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `op` | `uint16_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`glw_is_query`](#glw_is_query) (include/gl_wire.h:177).

---

<a id="glw_next"></a>

### `glw_next`

`function` | [src/gl_wire.c:245](../../src/gl_wire.c#L245)

```c
int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out)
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

> **Inherited:** Documentation from [`glw_next`](#glw_next) (include/gl_wire.h:158).

*Called by:* [`glw_check`](#glw_check)

---

<a id="glw_read_hdr"></a>

### `glw_read_hdr`

`function` | [src/gl_wire.c:280](../../src/gl_wire.c#L280)

```c
glw_status glw_read_hdr(const uint8_t *buf, size_t len, glw_hdr *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `glw_hdr *` |  |  |

**Returns:** `glw_status`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_gpu_exec.c.md#llvmfuzzertestoneinput), [`glw_check`](#glw_check), [`gpu_exec_run`](src.gpu_exec.c.md#gpu_exec_run)

---

<a id="glw_write_hdr"></a>

### `glw_write_hdr`

`function` | [src/gl_wire.c:291](../../src/gl_wire.c#L291)

```c
void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h)
```

Writes the header into 16 bytes.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `GLW_HDR_BYTES` | `uint8_t out[ ]` |  |  |
| `h` | `glw_hdr *` |  |  |

> **Inherited:** Documentation from [`glw_write_hdr`](#glw_write_hdr) (include/gl_wire.h:154).

---

<a id="glw_check"></a>

### `glw_check`

`function` | [src/gl_wire.c:295](../../src/gl_wire.c#L295)

```c
glw_status glw_check(const uint8_t *buf, size_t len, uint32_t *queries)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `queries` | `uint32_t *` |  |  |

**Returns:** `glw_status`

*Calls:* [`glw_next`](#glw_next), [`glw_read_hdr`](#glw_read_hdr)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_gl_wire.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_gpu_exec.c.md#llvmfuzzertestoneinput), [`gpu_client_exec`](src.gpu_proc.c.md#gpu_client_exec), [`gpu_proc_main`](src.gpu_proc.c.md#gpu_proc_main)

---

<a id="glw_append"></a>

### `glw_append`

`function` | [src/gl_wire.c:322](../../src/gl_wire.c#L322)

```c
glw_status glw_append(uint8_t **buf, size_t *len, size_t *cap, uint16_t op, const uint32_t *args, uint16_t nargs, const void *blob, uint32_t blob_len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `uint8_t **` |  |  |
| `len` | `size_t *` |  |  |
| `cap` | `size_t *` |  |  |
| `op` | `uint16_t` |  |  |
| `args` | `uint32_t *` |  |  |
| `nargs` | `uint16_t` |  |  |
| `blob` | `void *` |  |  |
| `blob_len` | `uint32_t` |  |  |

**Returns:** `glw_status`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_gl_wire.c.md#llvmfuzzertestoneinput)

---

<a id="glw_reply_next"></a>

### `glw_reply_next`

`function` | [src/gl_wire.c:343](../../src/gl_wire.c#L343)

```c
int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `pos` | `size_t *` |  |  |
| `out` | `glw_reply *` |  |  |

**Returns:** `int`

---

<a id="glw_reply_append"></a>

### `glw_reply_append`

`function` | [src/gl_wire.c:359](../../src/gl_wire.c#L359)

```c
glw_status glw_reply_append(uint8_t **buf, size_t *len, size_t *cap, uint32_t seq, int32_t value, const void *blob, uint32_t blob_len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `uint8_t **` |  |  |
| `len` | `size_t *` |  |  |
| `cap` | `size_t *` |  |  |
| `seq` | `uint32_t` |  |  |
| `value` | `int32_t` |  |  |
| `blob` | `void *` |  |  |
| `blob_len` | `uint32_t` |  |  |

**Returns:** `glw_status`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="any"></a>

### `ANY`

`macro` | [src/gl_wire.c:109](../../src/gl_wire.c#L109)

```c
#define ANY(v, ...)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `...` |  |  |  |

---
