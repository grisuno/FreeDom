# `src/mse_store.c`

> Source: [src/mse_store.c:1](../../src/mse_store.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`mst_open`](#mst_open), [`mst_close`](#mst_close), [`mst_set_init`](#mst_set_init), [`mst_add`](#mst_add), [`mst_set_file`](#mst_set_file), [`mst_remove`](#mst_remove), [`mst_find`](#mst_find), [`mst_ranges`](#mst_ranges)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_mse_store_c__mst_set_file(["mst_set_file"])
    n_src_mse_store_c__mst_close(["mst_close"])
    n_src_mse_store_c__mst_open(["mst_open"])
    n_src_mse_store_c__mst_set_init(["mst_set_init"])
    n_src_shims_clone_js__copy["clone.copy"]
    n_src_mse_store_c__mst_add(["mst_add"])
    n_src_csp_internal_h__lower["csp_internal.lower"]
    n_src_shims_storage_js__drop["storage.drop"]
    n_src_mse_store_c__mst_remove(["mst_remove"])
    n_src_mse_store_c__mst_find(["mst_find"])
    n_src_mse_store_c__mst_set_file --> n_src_mse_store_c__mst_close
    n_src_mse_store_c__mst_set_file --> n_src_mse_store_c__mst_open
    n_src_mse_store_c__mst_set_init -.-> n_src_shims_clone_js__copy
    n_src_mse_store_c__mst_add -.-> n_src_csp_internal_h__lower
    n_src_mse_store_c__mst_add -.-> n_src_shims_clone_js__copy
    n_src_mse_store_c__mst_add -.-> n_src_shims_storage_js__drop
    n_src_mse_store_c__mst_set_file -.-> n_src_shims_clone_js__copy
    n_src_mse_store_c__mst_remove -.-> n_src_csp_internal_h__lower
    n_src_mse_store_c__mst_remove -.-> n_src_shims_storage_js__drop
    n_src_mse_store_c__mst_find -.-> n_src_csp_internal_h__lower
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

*Called by:* [`mst_set_file`](#mst_set_file)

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

*Called by:* [`mst_set_file`](#mst_set_file)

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

*Calls:* [`lower`](src.csp_internal.h.md#lower), [`copy`](src.shims.clone.js.md#copy), [`drop`](src.shims.storage.js.md#drop)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_fmp4.c.md#llvmfuzzertestoneinput)

---

<a id="mst_set_file"></a>

### `mst_set_file`

`function` | [src/mse_store.c:98](../../src/mse_store.c#L98)

```c
mst_status mst_set_file(mst_store *s, int64_t end_us, const uint8_t *d, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mst_store *` |  |  |
| `end_us` | `int64_t` |  |  |
| `d` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `mst_status`

*Calls:* [`mst_close`](#mst_close), [`mst_open`](#mst_open), [`copy`](src.shims.clone.js.md#copy)

---

<a id="mst_remove"></a>

### `mst_remove`

`function` | [src/mse_store.c:114](../../src/mse_store.c#L114)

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

> **Inherited:** Documentation from [`mst_remove`](#mst_remove) (include/mse_store.h:63).

*Calls:* [`lower`](src.csp_internal.h.md#lower), [`drop`](src.shims.storage.js.md#drop)

---

<a id="mst_find"></a>

### `mst_find`

`function` | [src/mse_store.c:121](../../src/mse_store.c#L121)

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

> **Inherited:** Documentation from [`mst_find`](#mst_find) (include/mse_store.h:67).

*Calls:* [`lower`](src.csp_internal.h.md#lower)

---

<a id="mst_ranges"></a>

### `mst_ranges`

`function` | [src/mse_store.c:130](../../src/mse_store.c#L130)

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

> **Inherited:** Documentation from [`mst_ranges`](#mst_ranges) (include/mse_store.h:69).

---
