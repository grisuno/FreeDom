# `src/ext_inject.c`

> Source: [src/ext_inject.c:1](../../src/ext_inject.c#L1) | language `c` | coverage 26.7% | [API index](../index.md)

## Contents

- **Structs:** [`xj_target`](#xj_target), [`xj_slot`](#xj_slot), [`xj_table`](#xj_table)
- **Type Aliases:** [`frame`](#frame), [`call`](#call)
- **Functions:** [`xj_new`](#xj_new), [`xj_free`](#xj_free), [`xj_done_free`](#xj_done_free), [`xj_live`](#xj_live), [`xj_open`](#xj_open), [`xj_parse`](#xj_parse), [`xj_answer`](#xj_answer), [`xj_gone`](#xj_gone), [`xj_bg_gone`](#xj_bg_gone)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class frame
    <<type_alias>> frame
    class xj_target
    <<struct>> xj_target
    class call
    <<type_alias>> call
    class xj_slot
    <<struct>> xj_slot
    class xj_table
    <<struct>> xj_table
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_ext_inject_c__xj_answer(["xj_answer"])
    n_src_shims_waapi_js__Animation_finish["waapi.Animation.finish"]
    n_src_ext_inject_c__xj_gone(["xj_gone"])
    n_src_ext_inject_c__xj_answer -.-> n_src_shims_waapi_js__Animation_finish
    n_src_ext_inject_c__xj_gone -.-> n_src_shims_waapi_js__Animation_finish
```

## Structs

<a id="xj_target"></a>

### `xj_target`

`struct` | [src/ext_inject.c:14](../../src/ext_inject.c#L14)

```c
typedef struct xj_target
```

---

<a id="xj_slot"></a>

### `xj_slot`

`struct` | [src/ext_inject.c:21](../../src/ext_inject.c#L21)

```c
typedef struct xj_slot
```

---

<a id="xj_table"></a>

### `xj_table`

`struct` | [src/ext_inject.c:29](../../src/ext_inject.c#L29)

```c
struct xj_table
```

---

## Type Aliases

<a id="frame"></a>

### `frame`

`type_alias` | [src/ext_inject.c:13](../../src/ext_inject.c#L13)

```c
typedef struct xj_target { uint32_t uid, frame;
```

---

<a id="call"></a>

### `call`

`type_alias` | [src/ext_inject.c:20](../../src/ext_inject.c#L20)

```c
typedef struct xj_slot { uint64_t id, call;
```

---

## Functions

<a id="xj_new"></a>

### `xj_new`

`function` | [src/ext_inject.c:34](../../src/ext_inject.c#L34)

```c
xj_table *xj_new(void)
```

**Returns:** `xj_table *`

---

<a id="xj_free"></a>

### `xj_free`

`function` | [src/ext_inject.c:41](../../src/ext_inject.c#L41)

```c
void xj_free(xj_table *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `xj_table *` |  |  |

---

<a id="xj_done_free"></a>

### `xj_done_free`

`function` | [src/ext_inject.c:47](../../src/ext_inject.c#L47)

```c
void xj_done_free(xj_done *d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `xj_done *` |  |  |

---

<a id="xj_live"></a>

### `xj_live`

`function` | [src/ext_inject.c:53](../../src/ext_inject.c#L53)

```c
size_t xj_live(const xj_table *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `xj_table *` |  |  |

**Returns:** `size_t`

---

<a id="xj_open"></a>

### `xj_open`

`function` | [src/ext_inject.c:59](../../src/ext_inject.c#L59)

```c
uint64_t xj_open(xj_table *t, uint32_t caller, uint16_t ext, uint64_t call, const uint32_t *uids, const uint32_t *frames, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `xj_table *` |  |  |
| `caller` | `uint32_t` |  |  |
| `ext` | `uint16_t` |  |  |
| `call` | `uint64_t` |  |  |
| `uids` | `uint32_t *` |  |  |
| `frames` | `uint32_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `uint64_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_inject.c.md#llvmfuzzertestoneinput)

---

<a id="xj_parse"></a>

### `xj_parse`

`function` | [src/ext_inject.c:79](../../src/ext_inject.c#L79)

```c
int xj_parse(const char *d, size_t len, uint64_t *id, const char **body, size_t *blen)
```

1 when d is a well-formed answer "I\t<id>\t<0|1><json>": *id and *body (the flag included).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `id` | `uint64_t *` |  |  |
| `body` | `char **` |  |  |
| `blen` | `size_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xj_parse`](#xj_parse) (include/ext_inject.h:40).

---

<a id="xj_answer"></a>

### `xj_answer`

`function` | [src/ext_inject.c:149](../../src/ext_inject.c#L149)

```c
int xj_answer(xj_table *t, uint64_t id, uint32_t uid, uint16_t ext, const char *body, size_t blen, xj_done *out)
```

Window uid answers for ext.

1: that was the last one, *out is filled. 0: others are awaited. -1: dropped (unknown id, not a target, another extension, already answered).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `xj_table *` |  |  |
| `id` | `uint64_t` |  |  |
| `uid` | `uint32_t` |  |  |
| `ext` | `uint16_t` |  |  |
| `body` | `char *` |  |  |
| `blen` | `size_t` |  |  |
| `out` | `xj_done *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xj_answer`](#xj_answer) (include/ext_inject.h:44).

*Calls:* [`Animation.finish`](src.shims.waapi.js.md#animation-finish)

---

<a id="xj_gone"></a>

### `xj_gone`

`function` | [src/ext_inject.c:172](../../src/ext_inject.c#L172)

```c
size_t xj_gone(xj_table *t, uint32_t uid, uint64_t id, xj_done *out, size_t cap)
```

Window uid cannot answer injection id (id 0: any, the window is gone; what it asked is forgotten too).

Fills up to cap finished injections; returns how many. cap >= XJ_MAX_OPEN.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `xj_table *` |  |  |
| `uid` | `uint32_t` |  |  |
| `id` | `uint64_t` |  |  |
| `out` | `xj_done *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`xj_gone`](#xj_gone) (include/ext_inject.h:48).

*Calls:* [`Animation.finish`](src.shims.waapi.js.md#animation-finish)

---

<a id="xj_bg_gone"></a>

### `xj_bg_gone`

`function` | [src/ext_inject.c:187](../../src/ext_inject.c#L187)

```c
void xj_bg_gone(xj_table *t, uint16_t ext)
```

The background of ext is gone: what it asked is forgotten.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `xj_table *` |  |  |
| `ext` | `uint16_t` |  |  |

> **Inherited:** Documentation from [`xj_bg_gone`](#xj_bg_gone) (include/ext_inject.h:51).

---
