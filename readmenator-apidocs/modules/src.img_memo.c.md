# `src/img_memo.c`

> Source: [src/img_memo.c:1](../../src/img_memo.c#L1) | language `c` | coverage 36.4% | [API index](../index.md)

## Contents

- **Structs:** [`imc_entry`](#imc_entry), [`imc_cache`](#imc_cache)
- **Functions:** [`imc_new`](#imc_new), [`imc_clear`](#imc_clear), [`imc_free`](#imc_free), [`imc_get`](#imc_get), [`imc_put`](#imc_put), [`imc_count`](#imc_count), [`imc_bytes`](#imc_bytes)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class imc_entry
    <<struct>> imc_entry
    class imc_cache
    <<struct>> imc_cache
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_img_memo_c__imc_free(["imc_free"])
    n_src_img_memo_c__imc_clear(["imc_clear"])
    n_src_shims_storage_js__drop["storage.drop"]
    n_src_img_memo_c__imc_put(["imc_put"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_img_memo_c__imc_free --> n_src_img_memo_c__imc_clear
    n_src_img_memo_c__imc_clear -.-> n_src_shims_storage_js__drop
    n_src_img_memo_c__imc_put -.-> n_src_shims_storage_js__drop
    n_src_img_memo_c__imc_put -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="imc_entry"></a>

### `imc_entry`

`struct` | [src/img_memo.c:11](../../src/img_memo.c#L11)

```c
typedef struct imc_entry
```

---

<a id="imc_cache"></a>

### `imc_cache`

`struct` | [src/img_memo.c:19](../../src/img_memo.c#L19)

```c
struct imc_cache
```

---

## Functions

<a id="imc_new"></a>

### `imc_new`

`function` | [src/img_memo.c:26](../../src/img_memo.c#L26)

```c
imc_cache *imc_new(size_t max_entries, size_t max_bytes, imc_free_fn free_fn)
```

NULL on allocation failure or a zero bound.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `max_entries` | `size_t` |  |  |
| `max_bytes` | `size_t` |  |  |
| `free_fn` | `imc_free_fn` |  |  |

**Returns:** `imc_cache *`

> **Inherited:** Documentation from [`imc_new`](#imc_new) (include/img_memo.h:21).

---

<a id="imc_clear"></a>

### `imc_clear`

`function` | [src/img_memo.c:46](../../src/img_memo.c#L46)

```c
void imc_clear(imc_cache *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `imc_cache *` |  |  |

*Calls:* [`drop`](src.shims.storage.js.md#drop)

*Called by:* [`imc_free`](#imc_free)

---

<a id="imc_free"></a>

### `imc_free`

`function` | [src/img_memo.c:51](../../src/img_memo.c#L51)

```c
void imc_free(imc_cache *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `imc_cache *` |  |  |

*Calls:* [`imc_clear`](#imc_clear)

---

<a id="imc_get"></a>

### `imc_get`

`function` | [src/img_memo.c:64](../../src/img_memo.c#L64)

```c
void *imc_get(imc_cache *c, const char *key, int *w, int *h)
```

The value stored under key (borrowed; refreshed as most recent) with its size, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `imc_cache *` |  |  |
| `key` | `char *` |  |  |
| `w` | `int *` |  |  |
| `h` | `int *` |  |  |

**Returns:** `void *`

> **Inherited:** Documentation from [`imc_get`](#imc_get) (include/img_memo.h:26).

---

<a id="imc_put"></a>

### `imc_put`

`function` | [src/img_memo.c:81](../../src/img_memo.c#L81)

```c
int imc_put(imc_cache *c, const char *key, void *value, int w, int h, size_t bytes)
```

Takes ownership of value.

0 stored; -1 refused (value freed).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `imc_cache *` |  |  |
| `key` | `char *` |  |  |
| `value` | `void *` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |
| `bytes` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`imc_put`](#imc_put) (include/img_memo.h:29).

*Calls:* [`drop`](src.shims.storage.js.md#drop), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="imc_count"></a>

### `imc_count`

`function` | [src/img_memo.c:102](../../src/img_memo.c#L102)

```c
size_t imc_count(const imc_cache *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `imc_cache *` |  |  |

**Returns:** `size_t`

---

<a id="imc_bytes"></a>

### `imc_bytes`

`function` | [src/img_memo.c:103](../../src/img_memo.c#L103)

```c
size_t imc_bytes(const imc_cache *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `imc_cache *` |  |  |

**Returns:** `size_t`

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/img_memo.c:4](../../src/img_memo.c#L4)

```c
#define _POSIX_C_SOURCE
```

img_memo -- bounded LRU of decoded images by URL (spec/img_memo.md).

See include/img_memo.h.

---
