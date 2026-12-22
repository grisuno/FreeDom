# `include/ext_inject.h`

> Source: [include/ext_inject.h:1](../../include/ext_inject.h#L1) | language `h` | coverage 55.6% | [API index](../index.md)

## Contents

- **Structs:** [`xj_done`](#xj_done)
- **Type Aliases:** [`xj_table`](#xj_table), [`caller`](#caller)
- **Functions:** [`xj_new`](#xj_new), [`xj_free`](#xj_free), [`id`](#id), [`xj_parse`](#xj_parse), [`xj_answer`](#xj_answer), [`xj_gone`](#xj_gone), [`xj_bg_gone`](#xj_bg_gone), [`xj_live`](#xj_live), [`xj_done_free`](#xj_done_free)
- **Macros:** [`XJ_MAX_OPEN`](#xj_max_open), [`XJ_MAX_TARGETS`](#xj_max_targets), [`XJ_MAX_BYTES`](#xj_max_bytes), [`XJ_MAX_ID`](#xj_max_id), [`XJ_BG`](#xj_bg)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class xj_table
    <<type_alias>> xj_table
    class caller
    <<type_alias>> caller
    class xj_done
    <<struct>> xj_done
```

## Structs

<a id="xj_done"></a>

### `xj_done`

`struct` | [include/ext_inject.h:24](../../include/ext_inject.h#L24)

```c
typedef struct xj_done
```

A finished injection: data (malloc'd) is "b\t<call>\t[...]" or "B\t<call>\t\"message\"", for window [`caller`](#caller) (XJ_BG: the background of ext).

---

## Type Aliases

<a id="xj_table"></a>

### `xj_table`

`type_alias` | [include/ext_inject.h:19](../../include/ext_inject.h#L19)

```c
typedef struct xj_table xj_table;
```

the caller is the extension's background

---

<a id="caller"></a>

### `caller`

`type_alias` | [include/ext_inject.h:24](../../include/ext_inject.h#L24)

```c
typedef struct xj_done { uint32_t caller;
```

A finished injection: data (malloc'd) is "b\t<call>\t[...]" or "B\t<call>\t\"message\"", for window [`caller`](#caller) (XJ_BG: the background of ext).

---

## Functions

<a id="xj_new"></a>

### `xj_new`

`function` | [include/ext_inject.h:31](../../include/ext_inject.h#L31)

```c
xj_table *xj_new(void);
```

**Returns:** `xj_table *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_inject.c.md#llvmfuzzertestoneinput)

---

<a id="xj_free"></a>

### `xj_free`

`function` | [include/ext_inject.h:32](../../include/ext_inject.h#L32)

```c
void xj_free(xj_table *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `xj_table *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_inject.c.md#llvmfuzzertestoneinput)

---

<a id="id"></a>

### `id`

`function` | [include/ext_inject.h:35](../../include/ext_inject.h#L35)

```c
* Returns its id (> 0), or 0 when the table is full, OOM or an argument is invalid. */ uint64_t xj_open(xj_table *t, uint32_t caller, uint16_t ext, uint64_t call, const uint32_t *uids, const uint32_t
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `> 0` |  |  |  |

**Returns:** `* Returns its`

---

<a id="xj_parse"></a>

### `xj_parse`

`function` | [include/ext_inject.h:40](../../include/ext_inject.h#L40)

```c
int xj_parse(const char *d, size_t len, uint64_t *id, const char **body, size_t *blen);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_inject.c.md#llvmfuzzertestoneinput)

---

<a id="xj_answer"></a>

### `xj_answer`

`function` | [include/ext_inject.h:44](../../include/ext_inject.h#L44)

```c
int xj_answer(xj_table *t, uint64_t id, uint32_t uid, uint16_t ext, const char *body, size_t blen, xj_done *out);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_inject.c.md#llvmfuzzertestoneinput)

---

<a id="xj_gone"></a>

### `xj_gone`

`function` | [include/ext_inject.h:48](../../include/ext_inject.h#L48)

```c
size_t xj_gone(xj_table *t, uint32_t uid, uint64_t id, xj_done *out, size_t cap);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_inject.c.md#llvmfuzzertestoneinput)

---

<a id="xj_bg_gone"></a>

### `xj_bg_gone`

`function` | [include/ext_inject.h:51](../../include/ext_inject.h#L51)

```c
void xj_bg_gone(xj_table *t, uint16_t ext);
```

The background of ext is gone: what it asked is forgotten.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `xj_table *` |  |  |
| `ext` | `uint16_t` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_inject.c.md#llvmfuzzertestoneinput)

---

<a id="xj_live"></a>

### `xj_live`

`function` | [include/ext_inject.h:53](../../include/ext_inject.h#L53)

```c
size_t xj_live(const xj_table *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `xj_table *` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_inject.c.md#llvmfuzzertestoneinput)

---

<a id="xj_done_free"></a>

### `xj_done_free`

`function` | [include/ext_inject.h:54](../../include/ext_inject.h#L54)

```c
void xj_done_free(xj_done *d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `xj_done *` |  |  |

---

## Macros

<a id="xj_max_open"></a>

### `XJ_MAX_OPEN`

`macro` | [include/ext_inject.h:14](../../include/ext_inject.h#L14)

```c
#define XJ_MAX_OPEN
```

---

<a id="xj_max_targets"></a>

### `XJ_MAX_TARGETS`

`macro` | [include/ext_inject.h:15](../../include/ext_inject.h#L15)

```c
#define XJ_MAX_TARGETS
```

injections waiting, whole window

---

<a id="xj_max_bytes"></a>

### `XJ_MAX_BYTES`

`macro` | [include/ext_inject.h:16](../../include/ext_inject.h#L16)

```c
#define XJ_MAX_BYTES
```

a tab and its frames

---

<a id="xj_max_id"></a>

### `XJ_MAX_ID`

`macro` | [include/ext_inject.h:17](../../include/ext_inject.h#L17)

```c
#define XJ_MAX_ID
```

results held for one injection

---

<a id="xj_bg"></a>

### `XJ_BG`

`macro` | [include/ext_inject.h:18](../../include/ext_inject.h#L18)

```c
#define XJ_BG
```

---
