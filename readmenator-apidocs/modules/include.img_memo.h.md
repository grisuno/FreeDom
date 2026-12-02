# `include/img_memo.h`

> Source: [include/img_memo.h:1](../../include/img_memo.h#L1) | language `h` | coverage 30.0% | [API index](../index.md)

## Contents

- **Type Aliases:** [`imc_cache`](#imc_cache)
- **Functions:** [`imc_new`](#imc_new), [`imc_free`](#imc_free), [`imc_clear`](#imc_clear), [`imc_get`](#imc_get), [`imc_put`](#imc_put), [`imc_count`](#imc_count), [`imc_bytes`](#imc_bytes)
- **Macros:** [`IMC_KEY_MAX`](#imc_key_max)

## Type Aliases

<a id="imc_cache"></a>

### `imc_cache`

`type_alias` | [include/img_memo.h:18](../../include/img_memo.h#L18)

```c
typedef struct imc_cache imc_cache;
```

---

## Functions

<a id="imc_new"></a>

### `imc_new`

`function` | [include/img_memo.h:21](../../include/img_memo.h#L21)

```c
imc_cache *imc_new(size_t max_entries, size_t max_bytes, imc_free_fn free_fn);
```

NULL on allocation failure or a zero bound.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `max_entries` | `size_t` |  |  |
| `max_bytes` | `size_t` |  |  |
| `free_fn` | `imc_free_fn` |  |  |

**Returns:** `imc_cache *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_img_memo.c.md#llvmfuzzertestoneinput)

---

<a id="imc_free"></a>

### `imc_free`

`function` | [include/img_memo.h:22](../../include/img_memo.h#L22)

```c
void imc_free(imc_cache *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `imc_cache *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_img_memo.c.md#llvmfuzzertestoneinput)

---

<a id="imc_clear"></a>

### `imc_clear`

`function` | [include/img_memo.h:23](../../include/img_memo.h#L23)

```c
void imc_clear(imc_cache *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `imc_cache *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_img_memo.c.md#llvmfuzzertestoneinput)

---

<a id="imc_get"></a>

### `imc_get`

`function` | [include/img_memo.h:26](../../include/img_memo.h#L26)

```c
void *imc_get(imc_cache *c, const char *key, int *w, int *h);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_img_memo.c.md#llvmfuzzertestoneinput)

---

<a id="imc_put"></a>

### `imc_put`

`function` | [include/img_memo.h:29](../../include/img_memo.h#L29)

```c
int imc_put(imc_cache *c, const char *key, void *value, int w, int h, size_t bytes);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_img_memo.c.md#llvmfuzzertestoneinput)

---

<a id="imc_count"></a>

### `imc_count`

`function` | [include/img_memo.h:31](../../include/img_memo.h#L31)

```c
size_t imc_count(const imc_cache *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `imc_cache *` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_img_memo.c.md#llvmfuzzertestoneinput)

---

<a id="imc_bytes"></a>

### `imc_bytes`

`function` | [include/img_memo.h:32](../../include/img_memo.h#L32)

```c
size_t imc_bytes(const imc_cache *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `imc_cache *` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_img_memo.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="imc_key_max"></a>

### `IMC_KEY_MAX`

`macro` | [include/img_memo.h:15](../../include/img_memo.h#L15)

```c
#define IMC_KEY_MAX
```

---
