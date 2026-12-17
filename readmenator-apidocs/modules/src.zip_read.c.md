# `src/zip_read.c`

> Source: [src/zip_read.c:1](../../src/zip_read.c#L1) | language `c` | coverage 31.6% | [API index](../index.md)

## Contents

- **Structs:** [`zr_entry`](#zr_entry), [`zr_archive`](#zr_archive)
- **Type Aliases:** [`name`](#name)
- **Functions:** [`zr_crx_payload`](#zr_crx_payload), [`zr_open`](#zr_open), [`zr_count`](#zr_count), [`zr_name`](#zr_name), [`zr_find`](#zr_find), [`zr_extract`](#zr_extract), [`zr_free`](#zr_free)
- **Macros:** [`ZR_EOCD_SIG`](#zr_eocd_sig), [`ZR_CEN_SIG`](#zr_cen_sig), [`ZR_LOC_SIG`](#zr_loc_sig), [`ZR_EOCD_LEN`](#zr_eocd_len), [`ZR_CEN_LEN`](#zr_cen_len), [`ZR_LOC_LEN`](#zr_loc_len), [`ZR_MAX_COMMENT`](#zr_max_comment), [`ZR_FLAG_ENCRYPTED`](#zr_flag_encrypted)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class name
    <<type_alias>> name
    class zr_entry
    <<struct>> zr_entry
    class zr_archive
    <<struct>> zr_archive
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_zip_read_c__zr_open(["zr_open"])
    n_src_zip_read_c__zr_free(["zr_free"])
    n_include_webext_h__wx_path_ok["webext.wx_path_ok"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_zip_read_c__zr_find(["zr_find"])
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp"]
    n_src_zip_read_c__zr_extract(["zr_extract"])
    n_src_zip_read_c__zr_open --> n_src_zip_read_c__zr_free
    n_src_zip_read_c__zr_open -.-> n_include_webext_h__wx_path_ok
    n_src_zip_read_c__zr_open -.-> n_src_wamr_glue_c__memcpy
    n_src_zip_read_c__zr_find -.-> n_gui_bui_tabs_c__strcmp
    n_src_zip_read_c__zr_extract -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="zr_entry"></a>

### `zr_entry`

`struct` | [src/zip_read.c:18](../../src/zip_read.c#L18)

```c
typedef struct zr_entry
```

---

<a id="zr_archive"></a>

### `zr_archive`

`struct` | [src/zip_read.c:24](../../src/zip_read.c#L24)

```c
struct zr_archive
```

---

## Type Aliases

<a id="name"></a>

### `name`

`type_alias` | [src/zip_read.c:17](../../src/zip_read.c#L17)

```c
typedef struct zr_entry { char name[ZR_MAX_NAME + 1];
```

define ZR_EOCD_SIG  0x06054b50u define ZR_CEN_SIG   0x02014b50u define ZR_LOC_SIG   0x04034b50u define ZR_EOCD_LEN  22u define ZR_CEN_LEN   46u define ZR_LOC_LEN   30u define ZR_MAX_COMMENT 65535u define ZR_FLAG_ENCRYPTED 0x0001u

---

## Functions

<a id="zr_crx_payload"></a>

### `zr_crx_payload`

`function` `const` | [src/zip_read.c:34](../../src/zip_read.c#L34)

```c
const uint8_t *zr_crx_payload(const uint8_t *data, size_t len, size_t *zip_len)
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

> **Inherited:** Documentation from [`zr_crx_payload`](#zr_crx_payload) (include/zip_read.h:32).

---

<a id="zr_open"></a>

### `zr_open`

`function` | [src/zip_read.c:70](../../src/zip_read.c#L70)

```c
zr_archive *zr_open(const uint8_t *data, size_t len)
```

Parses the central directory of the ZIP in data (borrowed: it must outlive the archive).

NULL when it is not a well-formed ZIP within the bounds, or on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `zr_archive *`

> **Inherited:** Documentation from [`zr_open`](#zr_open) (include/zip_read.h:27).

*Calls:* [`wx_path_ok`](include.webext.h.md#wx_path_ok), [`memcpy`](src.wamr_glue.c.md#memcpy), [`zr_free`](#zr_free)

---

<a id="zr_count"></a>

### `zr_count`

`function` | [src/zip_read.c:111](../../src/zip_read.c#L111)

```c
size_t zr_count(const zr_archive *a)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `zr_archive *` |  |  |

**Returns:** `size_t`

---

<a id="zr_name"></a>

### `zr_name`

`function` `const` | [src/zip_read.c:113](../../src/zip_read.c#L113)

```c
const char *zr_name(const zr_archive *a, size_t i)
```

i-th entry name (NUL-terminated), NULL past the end.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `zr_archive *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`zr_name`](#zr_name) (include/zip_read.h:37).

---

<a id="zr_find"></a>

### `zr_find`

`function` | [src/zip_read.c:115](../../src/zip_read.c#L115)

```c
long zr_find(const zr_archive *a, const char *name)
```

Index of the entry named exactly name, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `zr_archive *` |  |  |
| `name` | `char *` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`zr_find`](#zr_find) (include/zip_read.h:40).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp)

---

<a id="zr_extract"></a>

### `zr_extract`

`function` | [src/zip_read.c:121](../../src/zip_read.c#L121)

```c
uint8_t *zr_extract(const zr_archive *a, size_t i, size_t cap, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `zr_archive *` |  |  |
| `i` | `size_t` |  |  |
| `cap` | `size_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `uint8_t *`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="zr_free"></a>

### `zr_free`

`function` | [src/zip_read.c:156](../../src/zip_read.c#L156)

```c
void zr_free(zr_archive *a)
```

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `zr_archive *` |  |  |

> **Inherited:** Documentation from [`zr_free`](#zr_free) (include/zip_read.h:47).

*Called by:* [`zr_open`](#zr_open)

---

## Macros

<a id="zr_eocd_sig"></a>

### `ZR_EOCD_SIG`

`macro` | [src/zip_read.c:9](../../src/zip_read.c#L9)

```c
#define ZR_EOCD_SIG
```

---

<a id="zr_cen_sig"></a>

### `ZR_CEN_SIG`

`macro` | [src/zip_read.c:10](../../src/zip_read.c#L10)

```c
#define ZR_CEN_SIG
```

---

<a id="zr_loc_sig"></a>

### `ZR_LOC_SIG`

`macro` | [src/zip_read.c:11](../../src/zip_read.c#L11)

```c
#define ZR_LOC_SIG
```

---

<a id="zr_eocd_len"></a>

### `ZR_EOCD_LEN`

`macro` | [src/zip_read.c:12](../../src/zip_read.c#L12)

```c
#define ZR_EOCD_LEN
```

---

<a id="zr_cen_len"></a>

### `ZR_CEN_LEN`

`macro` | [src/zip_read.c:13](../../src/zip_read.c#L13)

```c
#define ZR_CEN_LEN
```

---

<a id="zr_loc_len"></a>

### `ZR_LOC_LEN`

`macro` | [src/zip_read.c:14](../../src/zip_read.c#L14)

```c
#define ZR_LOC_LEN
```

---

<a id="zr_max_comment"></a>

### `ZR_MAX_COMMENT`

`macro` | [src/zip_read.c:15](../../src/zip_read.c#L15)

```c
#define ZR_MAX_COMMENT
```

---

<a id="zr_flag_encrypted"></a>

### `ZR_FLAG_ENCRYPTED`

`macro` | [src/zip_read.c:16](../../src/zip_read.c#L16)

```c
#define ZR_FLAG_ENCRYPTED
```

---
