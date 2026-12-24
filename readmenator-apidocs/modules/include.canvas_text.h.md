# `include/canvas_text.h`

> Source: [include/canvas_text.h:1](../../include/canvas_text.h#L1) | language `h` | coverage 30.8% | [API index](../index.md)

## Contents

- **Structs:** [`cvt_req`](#cvt_req), [`cvt_metrics`](#cvt_metrics)
- **Type Aliases:** [`letter_spacing`](#letter_spacing), [`advance`](#advance)
- **Functions:** [`cvt_req_ok`](#cvt_req_ok), [`cvt_layout`](#cvt_layout), [`cvt_check`](#cvt_check)
- **Macros:** [`CVT_MAX_FAMILY`](#cvt_max_family), [`CVT_MAX_TEXT`](#cvt_max_text), [`CVT_MIN_PX`](#cvt_min_px), [`CVT_MAX_PX`](#cvt_max_px), [`CVT_MAX_PATH`](#cvt_max_path)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class letter_spacing
    <<type_alias>> letter_spacing
    class cvt_req
    <<struct>> cvt_req
    class advance
    <<type_alias>> advance
    class cvt_metrics
    <<struct>> cvt_metrics
```

## Structs

<a id="cvt_req"></a>

### `cvt_req`

`struct` | [include/canvas_text.h:29](../../include/canvas_text.h#L29)

```c
typedef struct cvt_req
```

---

<a id="cvt_metrics"></a>

### `cvt_metrics`

`struct` | [include/canvas_text.h:36](../../include/canvas_text.h#L36)

```c
typedef struct cvt_metrics
```

---

## Type Aliases

<a id="letter_spacing"></a>

### `letter_spacing`

`type_alias` | [include/canvas_text.h:28](../../include/canvas_text.h#L28)

```c
typedef struct cvt_req { double px, letter_spacing;
```

---

<a id="advance"></a>

### `advance`

`type_alias` | [include/canvas_text.h:35](../../include/canvas_text.h#L35)

```c
typedef struct cvt_metrics { double advance;
```

---

## Functions

<a id="cvt_req_ok"></a>

### `cvt_req_ok`

`function` | [include/canvas_text.h:45](../../include/canvas_text.h#L45)

```c
int cvt_req_ok(const cvt_req *q);
```

Nonzero iff *q is within bounds.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `cvt_req *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas_text.c.md#llvmfuzzertestoneinput), [`cvt_layout`](src.canvas_text.c.md#cvt_layout)

---

<a id="cvt_layout"></a>

### `cvt_layout`

`function` | [include/canvas_text.h:47](../../include/canvas_text.h#L47)

```c
int cvt_layout(const cvt_req *q, const char *family, const char *text, cvt_metrics *m, float **path);
```

Shapes text in the family list.

0 and *path (malloc'd, NULL when npath is 0), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `cvt_req *` |  |  |
| `family` | `char *` |  |  |
| `text` | `char *` |  |  |
| `m` | `cvt_metrics *` |  |  |
| `path` | `float **` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas_text.c.md#llvmfuzzertestoneinput)

---

<a id="cvt_check"></a>

### `cvt_check`

`function` | [include/canvas_text.h:49](../../include/canvas_text.h#L49)

```c
int cvt_check(const float *path, size_t n);
```

Nonzero iff path is a well formed list of n floats, every number finite.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `float *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_canvas_text.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="cvt_max_family"></a>

### `CVT_MAX_FAMILY`

`macro` | [include/canvas_text.h:19](../../include/canvas_text.h#L19)

```c
#define CVT_MAX_FAMILY
```

---

<a id="cvt_max_text"></a>

### `CVT_MAX_TEXT`

`macro` | [include/canvas_text.h:20](../../include/canvas_text.h#L20)

```c
#define CVT_MAX_TEXT
```

---

<a id="cvt_min_px"></a>

### `CVT_MIN_PX`

`macro` | [include/canvas_text.h:21](../../include/canvas_text.h#L21)

```c
#define CVT_MIN_PX
```

---

<a id="cvt_max_px"></a>

### `CVT_MAX_PX`

`macro` | [include/canvas_text.h:22](../../include/canvas_text.h#L22)

```c
#define CVT_MAX_PX
```

---

<a id="cvt_max_path"></a>

### `CVT_MAX_PATH`

`macro` | [include/canvas_text.h:24](../../include/canvas_text.h#L24)

```c
#define CVT_MAX_PATH
```

Floats of one outline.

---
