# `src/canvas_text_wire.c`

> Source: [src/canvas_text_wire.c:1](../../src/canvas_text_wire.c#L1) | language `c` | coverage 100.0% | [API index](../index.md)

The bounds of canvas_text's wire, checked on both sides: no font library here.

## Contents

- **Functions:** [`cvt_req_ok`](#cvt_req_ok), [`cvt_check`](#cvt_check)

## Functions

<a id="cvt_req_ok"></a>

### `cvt_req_ok`

`function` | [src/canvas_text_wire.c:6](../../src/canvas_text_wire.c#L6)

```c
int cvt_req_ok(const cvt_req *q)
```

Nonzero iff *q is within bounds.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `cvt_req *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cvt_req_ok`](#cvt_req_ok) (include/canvas_text.h:45).

---

<a id="cvt_check"></a>

### `cvt_check`

`function` | [src/canvas_text_wire.c:11](../../src/canvas_text_wire.c#L11)

```c
int cvt_check(const float *p, size_t n)
```

Nonzero iff path is a well formed list of n floats, every number finite.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `float *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cvt_check`](#cvt_check) (include/canvas_text.h:49).

---
