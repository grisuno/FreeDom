# `include/zip_read.h`

> Source: [include/zip_read.h:1](../../include/zip_read.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Type Aliases:** [`zr_archive`](#zr_archive)
- **Functions:** [`zr_open`](#zr_open), [`zr_crx_payload`](#zr_crx_payload), [`zr_count`](#zr_count), [`zr_name`](#zr_name), [`zr_find`](#zr_find), [`out`](#out), [`zr_free`](#zr_free)
- **Macros:** [`ZR_MAX_ARCHIVE`](#zr_max_archive), [`ZR_MAX_ENTRIES`](#zr_max_entries), [`ZR_MAX_NAME`](#zr_max_name)

## Type Aliases

<a id="zr_archive"></a>

### `zr_archive`

`type_alias` | [include/zip_read.h:22](../../include/zip_read.h#L22)

```c
typedef struct zr_archive zr_archive;
```

define ZR_MAX_ARCHIVE ((size_t)(64u * 1024u * 1024u)) define ZR_MAX_ENTRIES 4096u define ZR_MAX_NAME    255u

---

## Functions

<a id="zr_open"></a>

### `zr_open`

`function` | [include/zip_read.h:27](../../include/zip_read.h#L27)

```c
zr_archive *zr_open(const uint8_t *data, size_t len);
```

Parses the central directory of the ZIP in data (borrowed: it must outlive the archive).

NULL when it is not a well-formed ZIP within the bounds, or on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `zr_archive *`

*Called by:* [`xi_check`](src.ext_install.c.md#xi_check)

---

<a id="zr_crx_payload"></a>

### `zr_crx_payload`

`function` `const` | [include/zip_read.h:32](../../include/zip_read.h#L32)

```c
const uint8_t *zr_crx_payload(const uint8_t *data, size_t len, size_t *zip_len);
```

The ZIP inside a Chrome package: skips a "Cr24" v2 or v3 header and returns the payload (pointing into data) with its length, or NULL when the header is malformed.

Data that does not start with "Cr24" is returned as is.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `zip_len` | `size_t *` |  |  |

**Returns:** `uint8_t *`

*Called by:* [`xi_check`](src.ext_install.c.md#xi_check)

---

<a id="zr_count"></a>

### `zr_count`

`function` | [include/zip_read.h:34](../../include/zip_read.h#L34)

```c
size_t zr_count(const zr_archive *a);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `zr_archive *` |  |  |

**Returns:** `size_t`

---

<a id="zr_name"></a>

### `zr_name`

`function` `const` | [include/zip_read.h:37](../../include/zip_read.h#L37)

```c
const char *zr_name(const zr_archive *a, size_t i);
```

i-th entry name (NUL-terminated), NULL past the end.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `zr_archive *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="zr_find"></a>

### `zr_find`

`function` | [include/zip_read.h:40](../../include/zip_read.h#L40)

```c
long zr_find(const zr_archive *a, const char *name);
```

Index of the entry named exactly name, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `zr_archive *` |  |  |
| `name` | `char *` |  |  |

**Returns:** `long`

*Called by:* [`xi_check`](src.ext_install.c.md#xi_check)

---

<a id="out"></a>

### `out`

`function` | [include/zip_read.h:43](../../include/zip_read.h#L43)

```c
* most cap and everything checks out (method, sizes, CRC-32, local header). NULL otherwise. */ uint8_t *zr_extract(const zr_archive *a, size_t i, size_t cap, size_t *len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CRC` |  |  |  |
| `header` | `local` |  |  |

**Returns:** `* most cap and everything checks`

---

<a id="zr_free"></a>

### `zr_free`

`function` | [include/zip_read.h:47](../../include/zip_read.h#L47)

```c
void zr_free(zr_archive *a);
```

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `zr_archive *` |  |  |

*Called by:* [`xi_check`](src.ext_install.c.md#xi_check)

---

## Macros

<a id="zr_max_archive"></a>

### `ZR_MAX_ARCHIVE`

`macro` | [include/zip_read.h:19](../../include/zip_read.h#L19)

```c
#define ZR_MAX_ARCHIVE
```

---

<a id="zr_max_entries"></a>

### `ZR_MAX_ENTRIES`

`macro` | [include/zip_read.h:20](../../include/zip_read.h#L20)

```c
#define ZR_MAX_ENTRIES
```

---

<a id="zr_max_name"></a>

### `ZR_MAX_NAME`

`macro` | [include/zip_read.h:21](../../include/zip_read.h#L21)

```c
#define ZR_MAX_NAME
```

---
