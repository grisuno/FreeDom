# `include/blur_cache.h`

> Source: [include/blur_cache.h:1](../../include/blur_cache.h#L1) | language `h` | coverage 42.9% | [API index](../index.md)

## Contents

- **Type Aliases:** [`bbc_cache`](#bbc_cache)
- **Functions:** [`bbc_new`](#bbc_new), [`bbc_free`](#bbc_free), [`bbc_blur`](#bbc_blur), [`bbc_bytes`](#bbc_bytes), [`bbc_hits`](#bbc_hits)

## Type Aliases

<a id="bbc_cache"></a>

### `bbc_cache`

`type_alias` | [include/blur_cache.h:12](../../include/blur_cache.h#L12)

```c
typedef struct bbc_cache bbc_cache;
```

blur_cache (bbc_) -- blurred ARGB rectangles retained across frames (spec/blur_cache.md).

Pure: no I/O, no Cairo, no global state. One owner, one idempotent destructor.

---

## Functions

<a id="bbc_new"></a>

### `bbc_new`

`function` | [include/blur_cache.h:17](../../include/blur_cache.h#L17)

```c
bbc_cache *bbc_new(size_t byte_budget, size_t max_entries);
```

Holds at most byte_budget bytes (each entry keeps its input and its output) in max_entries.

NULL when either bound is 0 or on allocation failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `byte_budget` | `size_t` |  |  |
| `max_entries` | `size_t` |  |  |

**Returns:** `bbc_cache *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_blur_cache.c.md#llvmfuzzertestoneinput)

---

<a id="bbc_free"></a>

### `bbc_free`

`function` | [include/blur_cache.h:18](../../include/blur_cache.h#L18)

```c
void bbc_free(bbc_cache *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `bbc_cache *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_blur_cache.c.md#llvmfuzzertestoneinput)

---

<a id="bbc_blur"></a>

### `bbc_blur`

`function` | [include/blur_cache.h:23](../../include/blur_cache.h#L23)

```c
int bbc_blur(bbc_cache *c, unsigned char *px, int w, int h, int stride, double sigma);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_blur_cache.c.md#llvmfuzzertestoneinput)

---

<a id="bbc_bytes"></a>

### `bbc_bytes`

`function` | [include/blur_cache.h:25](../../include/blur_cache.h#L25)

```c
size_t bbc_bytes(const bbc_cache *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `bbc_cache *` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_blur_cache.c.md#llvmfuzzertestoneinput)

---

<a id="bbc_hits"></a>

### `bbc_hits`

`function` | [include/blur_cache.h:26](../../include/blur_cache.h#L26)

```c
size_t bbc_hits(const bbc_cache *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `bbc_cache *` |  |  |

**Returns:** `size_t`

---
