# `src/blur_cache.c`

> Source: [src/blur_cache.c:1](../../src/blur_cache.c#L1) | language `c` | coverage 37.5% | [API index](../index.md)

## Contents

- **Structs:** [`bbc_entry`](#bbc_entry), [`bbc_cache`](#bbc_cache)
- **Functions:** [`bbc_new`](#bbc_new), [`bbc_free`](#bbc_free), [`bbc_blur`](#bbc_blur), [`bbc_bytes`](#bbc_bytes), [`bbc_hits`](#bbc_hits)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class bbc_entry
    <<struct>> bbc_entry
    class bbc_cache
    <<struct>> bbc_cache
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_blur_cache_c__bbc_free(["bbc_free"])
    n_src_shims_storage_js__drop["storage.drop"]
    n_src_blur_cache_c__bbc_free -.-> n_src_shims_storage_js__drop
```

## Structs

<a id="bbc_entry"></a>

### `bbc_entry`

`struct` | [src/blur_cache.c:10](../../src/blur_cache.c#L10)

```c
typedef struct bbc_entry
```

One retained blur: buf holds the input pixels, then the output, both without padding.

---

<a id="bbc_cache"></a>

### `bbc_cache`

`struct` | [src/blur_cache.c:18](../../src/blur_cache.c#L18)

```c
struct bbc_cache
```

---

## Functions

<a id="bbc_new"></a>

### `bbc_new`

`function` | [src/blur_cache.c:24](../../src/blur_cache.c#L24)

```c
bbc_cache *bbc_new(size_t byte_budget, size_t max_entries)
```

Holds at most byte_budget bytes (each entry keeps its input and its output) in max_entries.

NULL when either bound is 0 or on allocation failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `byte_budget` | `size_t` |  |  |
| `max_entries` | `size_t` |  |  |

**Returns:** `bbc_cache *`

> **Inherited:** Documentation from [`bbc_new`](#bbc_new) (include/blur_cache.h:17).

---

<a id="bbc_free"></a>

### `bbc_free`

`function` | [src/blur_cache.c:42](../../src/blur_cache.c#L42)

```c
void bbc_free(bbc_cache *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `bbc_cache *` |  |  |

*Calls:* [`drop`](src.shims.storage.js.md#drop)

---

<a id="bbc_blur"></a>

### `bbc_blur`

`function` | [src/blur_cache.c:96](../../src/blur_cache.c#L96)

```c
int bbc_blur(bbc_cache *c, unsigned char *px, int w, int h, int stride, double sigma)
```

Blurs the w x h premultiplied ARGB32 rectangle px in place, or writes what the same pixels gave before: a hit compares every input pixel. c NULL blurs without retaining.

Returns 1 when blurred, 0 when sigma <= 0, -1 (px untouched) on invalid arguments, out of memory or over BB_MAX_PIXELS.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `bbc_cache *` |  |  |
| `px` | `unsigned char *` |  |  |
| `w` | `int` |  |  |
| `h` | `int` |  |  |
| `stride` | `int` |  |  |
| `sigma` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`bbc_blur`](#bbc_blur) (include/blur_cache.h:23).

---

<a id="bbc_bytes"></a>

### `bbc_bytes`

`function` | [src/blur_cache.c:121](../../src/blur_cache.c#L121)

```c
size_t bbc_bytes(const bbc_cache *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `bbc_cache *` |  |  |

**Returns:** `size_t`

---

<a id="bbc_hits"></a>

### `bbc_hits`

`function` | [src/blur_cache.c:122](../../src/blur_cache.c#L122)

```c
size_t bbc_hits(const bbc_cache *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `bbc_cache *` |  |  |

**Returns:** `size_t`

---
