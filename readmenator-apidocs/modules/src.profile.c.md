# `src/profile.c`

> Source: [src/profile.c:1](../../src/profile.c#L1) | language `c` | coverage 29.4% | [API index](../index.md)

## Contents

- **Structs:** [`keyfile`](#keyfile)
- **Type Aliases:** [`b`](#b)
- **Functions:** [`profile_open`](#profile_open), [`profile_unlock`](#profile_unlock), [`profile_has_password`](#profile_has_password), [`profile_suspend`](#profile_suspend), [`profile_resume`](#profile_resume), [`profile_set_password`](#profile_set_password), [`profile_read`](#profile_read), [`profile_write`](#profile_write), [`profile_load`](#profile_load), [`profile_save`](#profile_save), [`profile_close`](#profile_close)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source), [`PROFILE_KEYFILE_LEN`](#profile_keyfile_len), [`PROFILE_SEALED_LEN`](#profile_sealed_len)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class b
    <<type_alias>> b
    class keyfile
    <<struct>> keyfile
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_profile_c__profile_suspend(["profile_suspend"])
    n_src_profile_c__profile_close(["profile_close"])
    n_src_profile_c__profile_has_password(["profile_has_password"])
    n_src_profile_c__profile_resume(["profile_resume"])
    n_src_profile_c__profile_unlock(["profile_unlock"])
    n_src_profile_c__profile_load(["profile_load"])
    n_src_profile_c__profile_read(["profile_read"])
    n_src_profile_c__profile_save(["profile_save"])
    n_src_profile_c__profile_write(["profile_write"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_profile_c__profile_set_password(["profile_set_password"])
    n_src_local_store_c__ls_seal_passphrase["local_store.ls_seal_passphrase"]
    n_src_disk_store_c__ds_read["disk_store.ds_read"]
    n_src_disk_store_c__ds_write["disk_store.ds_write"]
    n_include_disk_store_h__ds_free["disk_store.ds_free"]
    n_src_prefs_c__prefs_parse["prefs.prefs_parse"]
    n_src_prefs_c__prefs_format["prefs.prefs_format"]
    n_src_profile_c__profile_suspend --> n_src_profile_c__profile_close
    n_src_profile_c__profile_suspend --> n_src_profile_c__profile_has_password
    n_src_profile_c__profile_resume --> n_src_profile_c__profile_close
    n_src_profile_c__profile_resume --> n_src_profile_c__profile_has_password
    n_src_profile_c__profile_resume --> n_src_profile_c__profile_unlock
    n_src_profile_c__profile_load --> n_src_profile_c__profile_read
    n_src_profile_c__profile_save --> n_src_profile_c__profile_write
    n_src_profile_c__profile_resume -.-> n_src_wamr_glue_c__memcpy
    n_src_profile_c__profile_set_password -.-> n_src_local_store_c__ls_seal_passphrase
    n_src_profile_c__profile_set_password -.-> n_src_wamr_glue_c__memcpy
    n_src_profile_c__profile_read -.-> n_src_disk_store_c__ds_read
    n_src_profile_c__profile_write -.-> n_src_disk_store_c__ds_write
    n_src_profile_c__profile_load -.-> n_include_disk_store_h__ds_free
    n_src_profile_c__profile_load -.-> n_src_prefs_c__prefs_parse
    n_src_profile_c__profile_save -.-> n_src_prefs_c__prefs_format
```

## Structs

<a id="keyfile"></a>

### `keyfile`

`struct` | [src/profile.c:39](../../src/profile.c#L39)

```c
typedef struct keyfile { uint8_t b[PROFILE_SEALED_LEN]; size_t n; } keyfile; /* n 0: there is none */
```

---

## Type Aliases

<a id="b"></a>

### `b`

`type_alias` | [src/profile.c:38](../../src/profile.c#L38)

```c
typedef struct keyfile { uint8_t b[PROFILE_SEALED_LEN];
```

#include <openssl/crypto.h> #include <openssl/evp.h> #include <openssl/rand.h> #define PROFILE_KEYFILE_LEN (LS_SALT_LEN + LS_KEY_LEN)  /* 16 + 32 static int join_path(const profile_ctx *ctx, const char *name, char *out, size_t cap) { int n = snprintf(out, cap, "%s/%s", ctx->dir, name); return (n > 0 && (size_t)n < cap) ?

0 : -1; } /* A keyfile is the salt and secret as they are, or sealed under the master password. define PROFILE_SEALED_LEN (LS_OVERHEAD + PROFILE_KEYFILE_LEN)

---

## Functions

<a id="profile_open"></a>

### `profile_open`

`function` | [src/profile.c:129](../../src/profile.c#L129)

```c
profile_status profile_open(profile_ctx *ctx, const char *dir)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `profile_ctx *` |  |  |
| `dir` | `char *` |  |  |

**Returns:** `profile_status`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`ui_persisted_prefs`](gui.bui_export.c.md#ui_persisted_prefs), [`ui_persisted_sites`](gui.bui_export.c.md#ui_persisted_sites)

---

<a id="profile_unlock"></a>

### `profile_unlock`

`function` | [src/profile.c:135](../../src/profile.c#L135)

```c
profile_status profile_unlock(profile_ctx *ctx, const char *dir, const char *pw, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `profile_ctx *` |  |  |
| `dir` | `char *` |  |  |
| `pw` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `profile_status`

*Called by:* [`profile_resume`](#profile_resume)

---

<a id="profile_has_password"></a>

### `profile_has_password`

`function` | [src/profile.c:141](../../src/profile.c#L141)

```c
int profile_has_password(const char *dir)
```

The master password (spec 6).

1 when the profile in dir has one, 0 when not (or no profile yet), -1 when its keyfile cannot be read.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dir` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`profile_has_password`](#profile_has_password) (include/profile.h:65).

*Called by:* [`profile_resume`](#profile_resume), [`profile_suspend`](#profile_suspend)

---

<a id="profile_suspend"></a>

### `profile_suspend`

`function` | [src/profile.c:155](../../src/profile.c#L155)

```c
int profile_suspend(profile_ctx *ctx)
```

A locked window (spec 7). suspend wipes the key: until resume every read and write is refused.

It does nothing (-1) to a profile without a password, which nothing could bring back. resume wants the password and the same key; any error leaves ctx suspended, and no file is ever written.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `profile_ctx *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`profile_suspend`](#profile_suspend) (include/profile.h:73).

*Calls:* [`profile_close`](#profile_close), [`profile_has_password`](#profile_has_password)

---

<a id="profile_resume"></a>

### `profile_resume`

`function` | [src/profile.c:161](../../src/profile.c#L161)

```c
profile_status profile_resume(profile_ctx *ctx, const char *pw, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `profile_ctx *` |  |  |
| `pw` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `profile_status`

*Calls:* [`profile_close`](#profile_close), [`profile_has_password`](#profile_has_password), [`profile_unlock`](#profile_unlock), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="profile_set_password"></a>

### `profile_set_password`

`function` | [src/profile.c:175](../../src/profile.c#L175)

```c
profile_status profile_set_password(const char *dir, const char *old, size_t nold, const char *pw, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dir` | `char *` |  |  |
| `old` | `char *` |  |  |
| `nold` | `size_t` |  |  |
| `pw` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `profile_status`

*Calls:* [`ls_seal_passphrase`](src.local_store.c.md#ls_seal_passphrase), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="profile_read"></a>

### `profile_read`

`function` | [src/profile.c:216](../../src/profile.c#L216)

```c
profile_status profile_read(const profile_ctx *ctx, const char *name, uint8_t **out, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `profile_ctx *` |  |  |
| `name` | `char *` |  |  |
| `out` | `uint8_t **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `profile_status`

*Calls:* [`ds_read`](src.disk_store.c.md#ds_read)

*Called by:* [`bookmarks_load`](gui.bui_bookmarks.c.md#bookmarks_load), [`profile_load`](#profile_load)

---

<a id="profile_write"></a>

### `profile_write`

`function` | [src/profile.c:227](../../src/profile.c#L227)

```c
profile_status profile_write(const profile_ctx *ctx, const char *name, const void *data, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `profile_ctx *` |  |  |
| `name` | `char *` |  |  |
| `data` | `void *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `profile_status`

*Calls:* [`ds_write`](src.disk_store.c.md#ds_write)

*Called by:* [`profile_save`](#profile_save)

---

<a id="profile_load"></a>

### `profile_load`

`function` | [src/profile.c:234](../../src/profile.c#L234)

```c
profile_status profile_load(const profile_ctx *ctx, prefs_state *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `profile_ctx *` |  |  |
| `out` | `prefs_state *` |  |  |

**Returns:** `profile_status`

*Calls:* [`ds_free`](include.disk_store.h.md#ds_free), [`prefs_parse`](src.prefs.c.md#prefs_parse), [`profile_read`](#profile_read)

*Called by:* [`saving`](gui.browser_ui.c.md#saving), [`ui_persisted_prefs`](gui.bui_export.c.md#ui_persisted_prefs)

---

<a id="profile_save"></a>

### `profile_save`

`function` | [src/profile.c:246](../../src/profile.c#L246)

```c
profile_status profile_save(const profile_ctx *ctx, const prefs_state *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `profile_ctx *` |  |  |
| `p` | `prefs_state *` |  |  |

**Returns:** `profile_status`

*Calls:* [`prefs_format`](src.prefs.c.md#prefs_format), [`profile_write`](#profile_write)

*Called by:* [`bookmarks_load`](gui.bui_bookmarks.c.md#bookmarks_load), [`profile_sync`](gui.bui_load.c.md#profile_sync), [`remember_visit`](gui.bui_load.c.md#remember_visit)

---

<a id="profile_close"></a>

### `profile_close`

`function` | [src/profile.c:257](../../src/profile.c#L257)

```c
void profile_close(profile_ctx *ctx)
```

Securely wipes the key in ctx.

Idempotent; NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `profile_ctx *` |  |  |

> **Inherited:** Documentation from [`profile_close`](#profile_close) (include/profile.h:95).

*Called by:* [`profile_resume`](#profile_resume), [`profile_suspend`](#profile_suspend)

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/profile.c:11](../../src/profile.c#L11)

```c
#define _POSIX_C_SOURCE
```

---

<a id="profile_keyfile_len"></a>

### `PROFILE_KEYFILE_LEN`

`macro` | [src/profile.c:28](../../src/profile.c#L28)

```c
#define PROFILE_KEYFILE_LEN
```

---

<a id="profile_sealed_len"></a>

### `PROFILE_SEALED_LEN`

`macro` | [src/profile.c:37](../../src/profile.c#L37)

```c
#define PROFILE_SEALED_LEN
```

A keyfile is the salt and secret as they are, or sealed under the master password.

---
