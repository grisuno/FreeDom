# `fuzz/fuzz_gl_wire.c`

> Source: [fuzz/fuzz_gl_wire.c:1](../../fuzz/fuzz_gl_wire.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

fuzz_gl_wire -- hostile WebGL command streams (spec/webgl.md).

Oracle: a stream glw_check

## Contents

- **Functions:** [`byte`](#byte), [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_gl_wire_c__LLVMFuzzerTestOneInput(["LLVMFuzzerTestOneInput"])
    n_include_gl_wire_h__glw_is_query["gl_wire.glw_is_query"]
    n_include_gl_wire_h__glw_next["gl_wire.glw_next"]
    n_include_gl_wire_h__glw_reply_next["gl_wire.glw_reply_next"]
    n_src_gl_wire_c__glw_append["gl_wire.glw_append"]
    n_src_gl_wire_c__glw_check["gl_wire.glw_check"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_fuzz_fuzz_gl_wire_c__LLVMFuzzerTestOneInput -.-> n_include_gl_wire_h__glw_is_query
    n_fuzz_fuzz_gl_wire_c__LLVMFuzzerTestOneInput -.-> n_include_gl_wire_h__glw_next
    n_fuzz_fuzz_gl_wire_c__LLVMFuzzerTestOneInput -.-> n_include_gl_wire_h__glw_reply_next
    n_fuzz_fuzz_gl_wire_c__LLVMFuzzerTestOneInput -.-> n_src_gl_wire_c__glw_append
    n_fuzz_fuzz_gl_wire_c__LLVMFuzzerTestOneInput -.-> n_src_gl_wire_c__glw_check
    n_fuzz_fuzz_gl_wire_c__LLVMFuzzerTestOneInput -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="byte"></a>

### `byte`

`function` | [fuzz/fuzz_gl_wire.c:3](../../fuzz/fuzz_gl_wire.c#L3)

```c
* input byte for byte (nothing the decoder accepted is lost or invented);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `invented` | `nothing the decoder accepted is lost or` |  |  |

**Returns:** `* input`

---

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_gl_wire.c:11](../../fuzz/fuzz_gl_wire.c#L11)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`glw_is_query`](include.gl_wire.h.md#glw_is_query), [`glw_next`](include.gl_wire.h.md#glw_next), [`glw_reply_next`](include.gl_wire.h.md#glw_reply_next), [`glw_append`](src.gl_wire.c.md#glw_append), [`glw_check`](src.gl_wire.c.md#glw_check), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
