# `src/profile.c`

> Source: [src/profile.c:1](../../src/profile.c#L1) | language `c` | coverage 11.1% | [API index](../index.md)

## Contents

- **Functions:** [`profile_open`](#profile_open), [`profile_read`](#profile_read), [`profile_write`](#profile_write), [`profile_load`](#profile_load), [`profile_save`](#profile_save), [`profile_close`](#profile_close)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source), [`PROFILE_KEYFILE_LEN`](#profile_keyfile_len)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_profile_c__profile_load(["profile_load"])
    n_src_profile_c__profile_read(["profile_read"])
    n_src_profile_c__profile_save(["profile_save"])
    n_src_profile_c__profile_write(["profile_write"])
    n_src_profile_c__profile_open(["profile_open"])
    n_src_local_store_c__ls_derive_key["local_store.ls_derive_key"]
    n_src_shims_dom_more_js__read["dom_more.read"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_disk_store_c__ds_read["disk_store.ds_read"]
    n_src_disk_store_c__ds_write["disk_store.ds_write"]
    n_include_disk_store_h__ds_free["disk_store.ds_free"]
    n_src_prefs_c__prefs_parse["prefs.prefs_parse"]
    n_src_prefs_c__prefs_format["prefs.prefs_format"]
    n_src_profile_c__profile_load --> n_src_profile_c__profile_read
    n_src_profile_c__profile_save --> n_src_profile_c__profile_write
    n_src_profile_c__profile_open -.-> n_src_local_store_c__ls_derive_key
    n_src_profile_c__profile_open -.-> n_src_shims_dom_more_js__read
    n_src_profile_c__profile_open -.-> n_src_wamr_glue_c__memcpy
    n_src_profile_c__profile_read -.-> n_src_disk_store_c__ds_read
    n_src_profile_c__profile_write -.-> n_src_disk_store_c__ds_write
    n_src_profile_c__profile_load -.-> n_include_disk_store_h__ds_free
    n_src_profile_c__profile_load -.-> n_src_prefs_c__prefs_parse
    n_src_profile_c__profile_save -.-> n_src_prefs_c__prefs_format
```

## Functions

<a id="profile_open"></a>

### `profile_open`

`function` | [src/profile.c:59](../../src/profile.c#L59)

```c
profile_status profile_open(profile_ctx *ctx, const char *dir)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `profile_ctx *` |  |  |
| `dir` | `char *` |  |  |

**Returns:** `profile_status`

*Calls:* [`ls_derive_key`](src.local_store.c.md#ls_derive_key), [`read`](src.shims.dom_more.js.md#read), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`ui_persisted_prefs`](gui.bui_export.c.md#ui_persisted_prefs)

---

<a id="profile_read"></a>

### `profile_read`

`function` | [src/profile.c:112](../../src/profile.c#L112)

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

`function` | [src/profile.c:123](../../src/profile.c#L123)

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

`function` | [src/profile.c:130](../../src/profile.c#L130)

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

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`ui_persisted_prefs`](gui.bui_export.c.md#ui_persisted_prefs)

---

<a id="profile_save"></a>

### `profile_save`

`function` | [src/profile.c:142](../../src/profile.c#L142)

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

`function` | [src/profile.c:153](../../src/profile.c#L153)

```c
void profile_close(profile_ctx *ctx)
```

Securely wipes the key in ctx.

Idempotent; NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `profile_ctx *` |  |  |

> **Inherited:** Documentation from [`profile_close`](#profile_close) (include/profile.h:72).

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

`macro` | [src/profile.c:27](../../src/profile.c#L27)

```c
#define PROFILE_KEYFILE_LEN
```

---
