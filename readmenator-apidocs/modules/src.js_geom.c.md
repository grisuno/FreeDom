# `src/js_geom.c`

> Source: [src/js_geom.c:1](../../src/js_geom.c#L1) | language `c` | coverage 73.7% | [API index](../index.md)

## Contents

- **Structs:** [`jg_span`](#jg_span)
- **Type Aliases:** [`y1`](#y1)
- **Functions:** [`jg_init`](#jg_init), [`jg_free`](#jg_free), [`jg_add`](#jg_add), [`jg_add_box`](#jg_add_box), [`jg_scroller`](#jg_scroller), [`jg_move`](#jg_move), [`jg_local`](#jg_local), [`jg_finish`](#jg_finish), [`jg_find`](#jg_find), [`jg_aggregate`](#jg_aggregate), [`jg_wire_len`](#jg_wire_len), [`jg_encode`](#jg_encode), [`jg_decode`](#jg_decode), [`jg_hash`](#jg_hash)
- **Macros:** [`JG_INDEX_SLOTS`](#jg_index_slots), [`JG_SLOT_EMPTY`](#jg_slot_empty)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class y1
    <<type_alias>> y1
    class jg_span
    <<struct>> jg_span
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_geom_c__jg_aggregate(["jg_aggregate"])
    n_src_js_geom_c__jg_finish(["jg_finish"])
    n_src_js_geom_c__jg_encode(["jg_encode"])
    n_src_js_geom_c__jg_wire_len(["jg_wire_len"])
    n_src_js_geom_c__jg_decode(["jg_decode"])
    n_src_js_geom_c__jg_free(["jg_free"])
    n_src_js_geom_c__jg_move(["jg_move"])
    n_src_css_internal_h__through["css_internal.through"]
    n_include_dom_h__dom_node_id["dom.dom_node_id"]
    n_src_shims_perf_js__push["perf.push"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_js_geom_c__jg_aggregate --> n_src_js_geom_c__jg_finish
    n_src_js_geom_c__jg_encode --> n_src_js_geom_c__jg_wire_len
    n_src_js_geom_c__jg_decode --> n_src_js_geom_c__jg_finish
    n_src_js_geom_c__jg_decode --> n_src_js_geom_c__jg_free
    n_src_js_geom_c__jg_move -.-> n_src_css_internal_h__through
    n_src_js_geom_c__jg_aggregate -.-> n_include_dom_h__dom_node_id
    n_src_js_geom_c__jg_decode -.-> n_src_shims_perf_js__push
    n_src_js_geom_c__jg_decode -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="jg_span"></a>

### `jg_span`

`struct` | [src/js_geom.c:79](../../src/js_geom.c#L79)

```c
typedef struct jg_span { double x0, y0, x1, y1; } jg_span;
```

---

## Type Aliases

<a id="y1"></a>

### `y1`

`type_alias` | [src/js_geom.c:78](../../src/js_geom.c#L78)

```c
typedef struct jg_span { double x0, y0, x1, y1;
```

---

## Functions

<a id="jg_init"></a>

### `jg_init`

`function` | [src/js_geom.c:17](../../src/js_geom.c#L17)

```c
void jg_init(jg_table *t)
```

Empty table.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `jg_table *` |  |  |

> **Inherited:** Documentation from [`jg_init`](#jg_init) (include/js_geom.h:58).

---

<a id="jg_free"></a>

### `jg_free`

`function` | [src/js_geom.c:21](../../src/js_geom.c#L21)

```c
void jg_free(jg_table *t)
```

Frees the rect array and resets to empty.

Idempotent; NULL is a no-op.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `jg_table *` |  |  |

> **Inherited:** Documentation from [`jg_free`](#jg_free) (include/js_geom.h:61).

*Called by:* [`jg_decode`](#jg_decode)

---

<a id="jg_add"></a>

### `jg_add`

`function` | [src/js_geom.c:63](../../src/js_geom.c#L63)

```c
int jg_add(jg_table *t, dom_node_id node, double x, double y, double w, double h)
```

Appends one rect.

DOM_NODE_NONE or a non-finite value is ignored (returns 0); coordinates are clamped to +-JG_COORD_MAX and a negative size becomes 0. Returns -1 on NULL or when JG_MAX_RECTS is reached (the table stays valid).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `jg_table *` |  |  |
| `node` | `dom_node_id` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jg_add`](#jg_add) (include/js_geom.h:66).

---

<a id="jg_add_box"></a>

### `jg_add_box`

`function` | [src/js_geom.c:67](../../src/js_geom.c#L67)

```c
int jg_add_box(jg_table *t, dom_node_id node, double x, double y, double w, double h, int oof)
```

The same for the element's own box (border box), out of the flow when oof.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `jg_table *` |  |  |
| `node` | `dom_node_id` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `oof` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jg_add_box`](#jg_add_box) (include/js_geom.h:69).

---

<a id="jg_scroller"></a>

### `jg_scroller`

`function` | [src/js_geom.c:71](../../src/js_geom.c#L71)

```c
void jg_scroller(jg_table *t, size_t i, double top, double max)
```

Makes rect i a scroll container at offset top of max (> 0).

No-op on NULL, a rect that is not there or a value out of range.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `jg_table *` |  |  |
| `i` | `size_t` |  |  |
| `top` | `double` |  |  |
| `max` | `double` |  |  |

> **Inherited:** Documentation from [`jg_scroller`](#jg_scroller) (include/js_geom.h:73).

---

<a id="jg_move"></a>

### `jg_move`

`function` | [src/js_geom.c:103](../../src/js_geom.c#L103)

```c
void jg_move(jg_table *t, size_t i, const double m[6], const double around[6])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `jg_table *` |  |  |
| `i` | `size_t` |  |  |
| `m` | `double [6]` |  |  |
| `around` | `double [6]` |  |  |

*Calls:* [`through`](src.css_internal.h.md#through)

---

<a id="jg_local"></a>

### `jg_local`

`function` | [src/js_geom.c:134](../../src/js_geom.c#L134)

```c
int jg_local(const jg_rect *r, double px, double py, double *lx, double *ly)
```

The point (px, py) in r's own box, (0, 0) its top-left corner and (lw, lh) its bottom-right, whatever transform it is painted through.

0 when r is NULL or painted flat.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `jg_rect *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |
| `lx` | `double *` |  |  |
| `ly` | `double *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jg_local`](#jg_local) (include/js_geom.h:82).

---

<a id="jg_finish"></a>

### `jg_finish`

`function` | [src/js_geom.c:214](../../src/js_geom.c#L214)

```c
int jg_finish(jg_table *t)
```

Sorts by node and merges rects of the same node into their bounding box; a JG_BOX rect stands for the node whatever its text fragments say.

Returns 0, or -1 on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `jg_table *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jg_finish`](#jg_finish) (include/js_geom.h:86).

*Called by:* [`jg_aggregate`](#jg_aggregate), [`jg_decode`](#jg_decode)

---

<a id="jg_find"></a>

### `jg_find`

`function` `const` | [src/js_geom.c:227](../../src/js_geom.c#L227)

```c
const jg_rect *jg_find(const jg_table *t, dom_node_id node)
```

The rect of node in a finished table, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `jg_table *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `jg_rect *`

> **Inherited:** Documentation from [`jg_find`](#jg_find) (include/js_geom.h:89).

---

<a id="jg_aggregate"></a>

### `jg_aggregate`

`function` | [src/js_geom.c:261](../../src/js_geom.c#L261)

```c
int jg_aggregate(jg_table *t, dom_node_id (*parent)(void *ctx, dom_node_id node), void *ctx)
```

Carries every rect to its ancestors (parent(ctx, n) until DOM_NODE_NONE, at most JG_MAX_DEPTH steps, so a cyclic parent function terminates), then finishes the table: the extent (ex..eh) of each grows by it; the rect only grows on an ancestor without a box of its own, and never by an out-of-flow descendant.

A boxless element with nothing in flow measures zero height at its extent's corner. Returns 0, or -1 on NULL / exhaustion of JG_MAX_RECTS (the table then holds every rect it could fit, finished).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `jg_table *` |  |  |
| `node` | `dom_node_id (*parent)(void *ctx, dom_node_id )` |  |  |
| `ctx` | `void *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jg_aggregate`](#jg_aggregate) (include/js_geom.h:97).

*Calls:* [`dom_node_id`](include.dom.h.md#dom_node_id), [`jg_finish`](#jg_finish)

---

<a id="jg_wire_len"></a>

### `jg_wire_len`

`function` | [src/js_geom.c:309](../../src/js_geom.c#L309)

```c
size_t jg_wire_len(const jg_table *t)
```

Number of int32 values jg_encode writes: JG_HEADER_N + 1 + n * JG_RECT_N, and JG_MOVED_N per moved rect.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `jg_table *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`jg_wire_len`](#jg_wire_len) (include/js_geom.h:100).

*Called by:* [`jg_encode`](#jg_encode)

---

<a id="jg_encode"></a>

### `jg_encode`

`function` | [src/js_geom.c:316](../../src/js_geom.c#L316)

```c
int jg_encode(const jg_table *t, int32_t *out, size_t cap)
```

Serializes into out (cap int32 values).

Returns 0, or -1 on NULL / too small.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `jg_table *` |  |  |
| `out` | `int32_t *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jg_encode`](#jg_encode) (include/js_geom.h:103).

*Calls:* [`jg_wire_len`](#jg_wire_len)

---

<a id="jg_decode"></a>

### `jg_decode`

`function` | [src/js_geom.c:341](../../src/js_geom.c#L341)

```c
int jg_decode(const int32_t *in, size_t n, jg_table *out)
```

Parses a wire array into out (which must be jg_init'ed or empty; previous contents are freed).

Validates the header, the count against n and JG_MAX_RECTS and every value's range; on any failure returns -1 and leaves out empty. The result is finished.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `in` | `int32_t *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `jg_table *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jg_decode`](#jg_decode) (include/js_geom.h:109).

*Calls:* [`jg_finish`](#jg_finish), [`jg_free`](#jg_free), [`push`](src.shims.perf.js.md#push), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="jg_hash"></a>

### `jg_hash`

`function` | [src/js_geom.c:394](../../src/js_geom.c#L394)

```c
uint64_t jg_hash(const jg_table *t)
```

FNV-1a over the header and every rect: equal tables hash equal.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `jg_table *` |  |  |

**Returns:** `uint64_t`

> **Inherited:** Documentation from [`jg_hash`](#jg_hash) (include/js_geom.h:112).

---

## Macros

<a id="jg_index_slots"></a>

### `JG_INDEX_SLOTS`

`macro` | [src/js_geom.c:14](../../src/js_geom.c#L14)

```c
#define JG_INDEX_SLOTS
```

Open-addressing slots of the aggregation index: a power of two >= 2x the rect bound, so the load factor never passes 1/2.

---

<a id="jg_slot_empty"></a>

### `JG_SLOT_EMPTY`

`macro` | [src/js_geom.c:15](../../src/js_geom.c#L15)

```c
#define JG_SLOT_EMPTY
```

---
