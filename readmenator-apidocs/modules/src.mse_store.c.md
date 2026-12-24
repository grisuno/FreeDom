# `src/mse_store.c`

> Source: [src/mse_store.c:1](../../src/mse_store.c#L1) | language `c` | coverage 37.5% | [API index](../index.md)

## Contents

- **Functions:** [`mst_open`](#mst_open), [`mst_close`](#mst_close), [`mst_set_init`](#mst_set_init), [`mst_add`](#mst_add), [`mst_remove`](#mst_remove), [`mst_find`](#mst_find), [`mst_ranges`](#mst_ranges)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_mse_store_c__mst_set_init(["mst_set_init"])
    n_src_shims_clone_js__copy["clone.copy"]
    n_src_mse_store_c__mst_add(["mst_add"])
    n_src_mse_store_c__mst_set_init -.-> n_src_shims_clone_js__copy
    n_src_mse_store_c__mst_add -.-> n_src_shims_clone_js__copy
```

## Functions

<a id="mst_open"></a>

### `mst_open`

`function` | [src/mse_store.c:9](../../src/mse_store.c#L9)

```c
void mst_open(mst_store *s, size_t max_bytes)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mst_store *` |  |  |
| `max_bytes` | `size_t` |  |  |

---

<a id="mst_close"></a>

### `mst_close`

`function` | [src/mse_store.c:15](../../src/mse_store.c#L15)

```c
void mst_close(mst_store *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mst_store *` |  |  |

---

<a id="mst_set_init"></a>

### `mst_set_init`

`function` | [src/mse_store.c:40](../../src/mse_store.c#L40)

```c
mst_status mst_set_init(mst_store *s, const uint8_t *d, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mst_store *` |  |  |
| `d` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `mst_status`

*Calls:* [`copy`](src.shims.clone.js.md#copy)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_fmp4.c.md#llvmfuzzertestoneinput)

---

<a id="mst_add"></a>

### `mst_add`

`function` | [src/mse_store.c:72](../../src/mse_store.c#L72)

```c
mst_status mst_add(mst_store *s, int64_t start_us, int64_t end_us, int64_t offset_us, const uint8_t *d, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mst_store *` |  |  |
| `start_us` | `int64_t` |  |  |
| `end_us` | `int64_t` |  |  |
| `offset_us` | `int64_t` |  |  |
| `d` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `mst_status`

*Calls:* [`copy`](src.shims.clone.js.md#copy)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_fmp4.c.md#llvmfuzzertestoneinput)

---

<a id="mst_remove"></a>

### `mst_remove`

`function` | [src/mse_store.c:98](../../src/mse_store.c#L98)

```c
void mst_remove(mst_store *s, int64_t a_us, int64_t b_us)
```

Drops every segment wholly inside [a, b).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mst_store *` |  |  |
| `a_us` | `int64_t` |  |  |
| `b_us` | `int64_t` |  |  |

> **Inherited:** Documentation from [`mst_remove`](#mst_remove) (include/mse_store.h:59).

---

<a id="mst_find"></a>

### `mst_find`

`function` | [src/mse_store.c:105](../../src/mse_store.c#L105)

```c
long mst_find(const mst_store *s, int64_t t_us)
```

Index of the segment presenting t, or of the first one starting within MST_GAP_US after it; -1 when nothing does.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mst_store *` |  |  |
| `t_us` | `int64_t` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`mst_find`](#mst_find) (include/mse_store.h:63).

---

<a id="mst_ranges"></a>

### `mst_ranges`

`function` | [src/mse_store.c:114](../../src/mse_store.c#L114)

```c
size_t mst_ranges(const mst_store *s, mst_range *out, size_t max)
```

Buffered ranges, merged over MST_GAP_US; returns how many were written (<= max).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mst_store *` |  |  |
| `out` | `mst_range *` |  |  |
| `max` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`mst_ranges`](#mst_ranges) (include/mse_store.h:65).

---
