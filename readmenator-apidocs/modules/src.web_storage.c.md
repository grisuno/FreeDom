# `src/web_storage.c`

> Source: [src/web_storage.c:1](../../src/web_storage.c#L1) | language `c` | coverage 60.0% | [API index](../index.md)

## Contents

- **Structs:** [`wst_origin`](#wst_origin), [`wst_db`](#wst_db), [`key_ref`](#key_ref)
- **Functions:** [`wst_decode_check`](#wst_decode_check), [`wst_new`](#wst_new), [`wst_free`](#wst_free), [`wst_encode`](#wst_encode), [`wst_replace`](#wst_replace), [`wst_origin_bytes`](#wst_origin_bytes), [`wst_foreach`](#wst_foreach), [`wst_pack`](#wst_pack), [`wst_scoped`](#wst_scoped), [`wst_drop_scope`](#wst_drop_scope), [`wst_copy_scope`](#wst_copy_scope)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class wst_origin
    <<struct>> wst_origin
    class wst_db
    <<struct>> wst_db
    class key_ref
    <<struct>> key_ref
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_web_storage_c__wst_copy_scope(["wst_copy_scope"])
    n_src_web_storage_c__wst_replace(["wst_replace"])
    n_src_web_storage_c__wst_scoped(["wst_scoped"])
    n_src_web_storage_c__wst_encode(["wst_encode"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_web_storage_c__wst_pack(["wst_pack"])
    n_src_web_storage_c__wst_copy_scope --> n_src_web_storage_c__wst_replace
    n_src_web_storage_c__wst_copy_scope --> n_src_web_storage_c__wst_scoped
    n_src_web_storage_c__wst_encode -.-> n_src_wamr_glue_c__memcpy
    n_src_web_storage_c__wst_replace -.-> n_src_wamr_glue_c__memcpy
    n_src_web_storage_c__wst_pack -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="wst_origin"></a>

### `wst_origin`

`struct` | [src/web_storage.c:13](../../src/web_storage.c#L13)

```c
typedef struct wst_origin
```

---

<a id="wst_db"></a>

### `wst_db`

`struct` | [src/web_storage.c:21](../../src/web_storage.c#L21)

```c
struct wst_db
```

---

<a id="key_ref"></a>

### `key_ref`

`struct` `const` | [src/web_storage.c:55](../../src/web_storage.c#L55)

```c
typedef struct key_ref { const unsigned char *p; uint32_t n; } key_ref;
```

---

## Functions

<a id="wst_decode_check"></a>

### `wst_decode_check`

`function` | [src/web_storage.c:102](../../src/web_storage.c#L102)

```c
int wst_decode_check(const char *blob, size_t len)
```

Pure validation of a snapshot: 0 when it is complete and well-formed (counts and lengths fit, total <= WST_QUOTA, keys unique, UTF-8 well-formed), else -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `blob` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wst_decode_check`](#wst_decode_check) (include/web_storage.h:41).

---

<a id="wst_new"></a>

### `wst_new`

`function` | [src/web_storage.c:106](../../src/web_storage.c#L106)

```c
wst_db *wst_new(void)
```

Empty database, or NULL on OOM.

**Returns:** `wst_db *`

> **Inherited:** Documentation from [`wst_new`](#wst_new) (include/web_storage.h:29).

---

<a id="wst_free"></a>

### `wst_free`

`function` | [src/web_storage.c:110](../../src/web_storage.c#L110)

```c
void wst_free(wst_db *db)
```

Frees everything.

NULL is a no-op.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `db` | `wst_db *` |  |  |

> **Inherited:** Documentation from [`wst_free`](#wst_free) (include/web_storage.h:32).

---

<a id="wst_encode"></a>

### `wst_encode`

`function` | [src/web_storage.c:126](../../src/web_storage.c#L126)

```c
int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len)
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

> **Inherited:** Documentation from [`wst_encode`](#wst_encode) (include/web_storage.h:37).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="wst_replace"></a>

### `wst_replace`

`function` | [src/web_storage.c:141](../../src/web_storage.c#L141)

```c
int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len)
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

> **Inherited:** Documentation from [`wst_replace`](#wst_replace) (include/web_storage.h:46).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`wst_copy_scope`](#wst_copy_scope)

---

<a id="wst_origin_bytes"></a>

### `wst_origin_bytes`

`function` | [src/web_storage.c:176](../../src/web_storage.c#L176)

```c
size_t wst_origin_bytes(const wst_db *db, const char *origin)
```

Key + value bytes stored for origin (0 if unknown).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `db` | `wst_db *` |  |  |
| `origin` | `char *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`wst_origin_bytes`](#wst_origin_bytes) (include/web_storage.h:74).

---

<a id="wst_foreach"></a>

### `wst_foreach`

`function` | [src/web_storage.c:182](../../src/web_storage.c#L182)

```c
int wst_foreach(const char *blob, size_t len, void (*fn)(void *ctx, const char *k...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `blob` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `k` | `void (*fn)(void *ctx, const char * ...` |  |  |

**Returns:** `int`

*Called by:* [`jt_seed_storage`](src.js_trusted.c.md#jt_seed_storage)

---

<a id="wst_pack"></a>

### `wst_pack`

`function` | [src/web_storage.c:207](../../src/web_storage.c#L207)

```c
int wst_pack(const char *const *keys, const size_t *klens, const char *const *vals, const size_t *vlens, size_t n, char **out, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `keys` | `char *const *` |  |  |
| `klens` | `size_t *` |  |  |
| `vals` | `char *const *` |  |  |
| `vlens` | `size_t *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `char **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`jt_take_storage`](src.js_trusted.c.md#jt_take_storage)

---

<a id="wst_scoped"></a>

### `wst_scoped`

`function` | [src/web_storage.c:240](../../src/web_storage.c#L240)

```c
int wst_scoped(uint32_t scope, const char *origin, char *out, size_t cap)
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

> **Inherited:** Documentation from [`wst_scoped`](#wst_scoped) (include/web_storage.h:64).

*Called by:* [`wst_copy_scope`](#wst_copy_scope)

---

<a id="wst_drop_scope"></a>

### `wst_drop_scope`

`function` | [src/web_storage.c:254](../../src/web_storage.c#L254)

```c
void wst_drop_scope(wst_db *db, uint32_t scope)
```

Forgets every entry of a scope (its tab was closed).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `db` | `wst_db *` |  |  |
| `scope` | `uint32_t` |  |  |

> **Inherited:** Documentation from [`wst_drop_scope`](#wst_drop_scope) (include/web_storage.h:67).

---

<a id="wst_copy_scope"></a>

### `wst_copy_scope`

`function` | [src/web_storage.c:264](../../src/web_storage.c#L264)

```c
void wst_copy_scope(wst_db *db, uint32_t from, uint32_t to)
```

Copies every entry of scope from into scope to: a window opened by a page starts with its opener's sessionStorage (HTML 7.3.1).

Best effort under OOM or a full table.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `db` | `wst_db *` |  |  |
| `from` | `uint32_t` |  |  |
| `to` | `uint32_t` |  |  |

> **Inherited:** Documentation from [`wst_copy_scope`](#wst_copy_scope) (include/web_storage.h:71).

*Calls:* [`wst_replace`](#wst_replace), [`wst_scoped`](#wst_scoped)

---
