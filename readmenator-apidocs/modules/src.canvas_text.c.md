# `src/canvas_text.c`

> Source: [src/canvas_text.c:1](../../src/canvas_text.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Structs:** [`face`](#face), [`query`](#query), [`pen`](#pen), [`item`](#item)
- **Type Aliases:** [`fallback`](#fallback)
- **Functions:** [`cvt_layout`](#cvt_layout)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`F26`](#f26), [`SKEW`](#skew)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class face
    <<struct>> face
    class query
    <<struct>> query
    class pen
    <<struct>> pen
    class fallback
    <<type_alias>> fallback
    class item
    <<struct>> item
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_canvas_text_c__cvt_layout(["cvt_layout"])
    n_include_canvas_text_h__cvt_req_ok["canvas_text.cvt_req_ok"]
    n_src_shims_platform_js__ask["platform.ask"]
    n_src_canvas_text_c__cvt_layout -.-> n_include_canvas_text_h__cvt_req_ok
    n_src_canvas_text_c__cvt_layout -.-> n_src_shims_platform_js__ask
```

## Structs

<a id="face"></a>

### `face`

`struct` | [src/canvas_text.c:23](../../src/canvas_text.c#L23)

```c
typedef struct face
```

---

<a id="query"></a>

### `query`

`struct` | [src/canvas_text.c:33](../../src/canvas_text.c#L33)

```c
typedef struct query
```

A resolved question: family list, style and, for a fallback, the character.

---

<a id="pen"></a>

### `pen`

`struct` | [src/canvas_text.c:188](../../src/canvas_text.c#L188)

```c
typedef struct pen
```

---

<a id="item"></a>

### `item`

`struct` | [src/canvas_text.c:310](../../src/canvas_text.c#L310)

```c
typedef struct item
```

One character, then (compacted in place) one run of them: fallback 0 is the author's own font, else the character whose fallback face draws the run.

---

## Type Aliases

<a id="fallback"></a>

### `fallback`

`type_alias` | [src/canvas_text.c:310](../../src/canvas_text.c#L310)

```c
typedef struct item { uint32_t off, len, cp, fallback;
```

One character, then (compacted in place) one run of them: fallback 0 is the author's own font, else the character whose fallback face draws the run.

---

## Functions

<a id="cvt_layout"></a>

### `cvt_layout`

`function` | [src/canvas_text.c:399](../../src/canvas_text.c#L399)

```c
int cvt_layout(const cvt_req *rq, const char *family, const char *text, cvt_metrics *m, float **path)
```

Shapes text in the family list.

0 and *path (malloc'd, NULL when npath is 0), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rq` | `cvt_req *` |  |  |
| `family` | `char *` |  |  |
| `text` | `char *` |  |  |
| `m` | `cvt_metrics *` |  |  |
| `path` | `float **` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cvt_layout`](#cvt_layout) (include/canvas_text.h:47).

*Calls:* [`cvt_req_ok`](include.canvas_text.h.md#cvt_req_ok), [`ask`](src.shims.platform.js.md#ask)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/canvas_text.c:2](../../src/canvas_text.c#L2)

```c
#define _GNU_SOURCE
```

canvas_text (cvt_) -- implementation.

Contract: include/canvas_text.h, spec/canvas_text.md.

---

<a id="f26"></a>

### `F26`

`macro` | [src/canvas_text.c:20](../../src/canvas_text.c#L20)

```c
#define F26
```

---

<a id="skew"></a>

### `SKEW`

`macro` | [src/canvas_text.c:21](../../src/canvas_text.c#L21)

```c
#define SKEW
```

---
