# `include/web_storage.h`

> Source: [include/web_storage.h:1](../../include/web_storage.h#L1) | language `h` | coverage 64.7% | [API index](../index.md)

## Contents

- **Enums:** [`wst_area`](#wst_area)
- **Type Aliases:** [`wst_db`](#wst_db)
- **Functions:** [`wst_new`](#wst_new), [`wst_free`](#wst_free), [`wst_encode`](#wst_encode), [`wst_decode_check`](#wst_decode_check), [`wst_replace`](#wst_replace), [`full`](#full), [`wst_scoped`](#wst_scoped), [`wst_drop_scope`](#wst_drop_scope), [`wst_copy_scope`](#wst_copy_scope), [`wst_origin_bytes`](#wst_origin_bytes)
- **Macros:** [`WST_MAX_ORIGINS`](#wst_max_origins), [`WST_MAX_KEYS`](#wst_max_keys), [`WST_QUOTA`](#wst_quota), [`WST_ORIGIN_MAX`](#wst_origin_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class wst_area
    <<enum>> wst_area
    class wst_db
    <<type_alias>> wst_db
```

## Enums

<a id="wst_area"></a>

### `wst_area`

`enum` | [include/web_storage.h:24](../../include/web_storage.h#L24)

```c
typedef enum wst_area { WST_LOCAL = 0, WST_SESSION, WST_AREAS } wst_area;
```

The two areas of a page.

---

## Type Aliases

<a id="wst_db"></a>

### `wst_db`

`type_alias` | [include/web_storage.h:25](../../include/web_storage.h#L25)

```c
typedef struct wst_db wst_db;
```

---

## Functions

<a id="wst_new"></a>

### `wst_new`

`function` | [include/web_storage.h:29](../../include/web_storage.h#L29)

```c
wst_db *wst_new(void);
```

Empty database, or NULL on OOM.

**Returns:** `wst_db *`

---

<a id="wst_free"></a>

### `wst_free`

`function` | [include/web_storage.h:32](../../include/web_storage.h#L32)

```c
void wst_free(wst_db *db);
```

Frees everything.

NULL is a no-op.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `db` | `wst_db *` |  |  |

---

<a id="wst_encode"></a>

### `wst_encode`

`function` | [include/web_storage.h:37](../../include/web_storage.h#L37)

```c
int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len);
```

Snapshot of origin's pairs ([n:u32]([klen:u32][key][vlen:u32][val])*, little-endian) into an owned *out of *len bytes.

An unknown origin yields a valid empty snapshot. 0, or -1 on NULL args / OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `db` | `wst_db *` |  |  |
| `origin` | `char *` |  |  |
| `out` | `char **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

---

<a id="wst_decode_check"></a>

### `wst_decode_check`

`function` | [include/web_storage.h:41](../../include/web_storage.h#L41)

```c
int wst_decode_check(const char *blob, size_t len);
```

Pure validation of a snapshot: 0 when it is complete and well-formed (counts and lengths fit, total <= WST_QUOTA, keys unique, UTF-8 well-formed), else -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `blob` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

---

<a id="wst_replace"></a>

### `wst_replace`

`function` | [include/web_storage.h:46](../../include/web_storage.h#L46)

```c
int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len);
```

Replaces origin's contents with the snapshot after wst_decode_check.

On any failure returns -1 and the database is unchanged. A full origin table evicts the least recently used origin.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `db` | `wst_db *` |  |  |
| `origin` | `char *` |  |  |
| `blob` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

---

<a id="full"></a>

### `full`

`function` | [include/web_storage.h:49](../../include/web_storage.h#L49)

```c
* validating it in full (wst_decode_check). Returns 0, or -1 when invalid (fn is then * never called). The one parser of the format, shared by the worker. */ int wst_foreach(const char *blob, size_t l
```

**Returns:** `* validating it in`

---

<a id="wst_scoped"></a>

### `wst_scoped`

`function` | [include/web_storage.h:64](../../include/web_storage.h#L64)

```c
int wst_scoped(uint32_t scope, const char *origin, char *out, size_t cap);
```

sessionStorage belongs to a tab AND an origin: its key in a database is "<scope> <origin>".

0, or -1 when it does not fit WST_ORIGIN_MAX or an argument is NULL/empty/0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `scope` | `uint32_t` |  |  |
| `origin` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="wst_drop_scope"></a>

### `wst_drop_scope`

`function` | [include/web_storage.h:67](../../include/web_storage.h#L67)

```c
void wst_drop_scope(wst_db *db, uint32_t scope);
```

Forgets every entry of a scope (its tab was closed).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `db` | `wst_db *` |  |  |
| `scope` | `uint32_t` |  |  |

---

<a id="wst_copy_scope"></a>

### `wst_copy_scope`

`function` | [include/web_storage.h:71](../../include/web_storage.h#L71)

```c
void wst_copy_scope(wst_db *db, uint32_t from, uint32_t to);
```

Copies every entry of scope from into scope to: a window opened by a page starts with its opener's sessionStorage (HTML 7.3.1).

Best effort under OOM or a full table.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `db` | `wst_db *` |  |  |
| `from` | `uint32_t` |  |  |
| `to` | `uint32_t` |  |  |

---

<a id="wst_origin_bytes"></a>

### `wst_origin_bytes`

`function` | [include/web_storage.h:74](../../include/web_storage.h#L74)

```c
size_t wst_origin_bytes(const wst_db *db, const char *origin);
```

Key + value bytes stored for origin (0 if unknown).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `db` | `wst_db *` |  |  |
| `origin` | `char *` |  |  |

**Returns:** `size_t`

---

## Macros

<a id="wst_max_origins"></a>

### `WST_MAX_ORIGINS`

`macro` | [include/web_storage.h:18](../../include/web_storage.h#L18)

```c
#define WST_MAX_ORIGINS
```

---

<a id="wst_max_keys"></a>

### `WST_MAX_KEYS`

`macro` | [include/web_storage.h:19](../../include/web_storage.h#L19)

```c
#define WST_MAX_KEYS
```

---

<a id="wst_quota"></a>

### `WST_QUOTA`

`macro` | [include/web_storage.h:20](../../include/web_storage.h#L20)

```c
#define WST_QUOTA
```

---

<a id="wst_origin_max"></a>

### `WST_ORIGIN_MAX`

`macro` | [include/web_storage.h:21](../../include/web_storage.h#L21)

```c
#define WST_ORIGIN_MAX
```

key + value bytes per origin

---
