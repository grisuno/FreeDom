# `src/ext_persist.c`

> Source: [src/ext_persist.c:1](../../src/ext_persist.c#L1) | language `c` | coverage 20.0% | [API index](../index.md)

## Contents

- **Functions:** [`xp_file_name`](#xp_file_name), [`xp_load`](#xp_load), [`xp_save`](#xp_save), [`xp_free`](#xp_free)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_ext_persist_c__xp_file_name(["xp_file_name"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_ext_persist_c__xp_load(["xp_load"])
    n_src_disk_store_c__ds_read["disk_store.ds_read"]
    n_src_ext_persist_c__xp_save(["xp_save"])
    n_src_disk_store_c__ds_write["disk_store.ds_write"]
    n_src_ext_persist_c__xp_free(["xp_free"])
    n_include_disk_store_h__ds_free["disk_store.ds_free"]
    n_src_ext_persist_c__xp_file_name -.-> n_src_wamr_glue_c__memcpy
    n_src_ext_persist_c__xp_load -.-> n_src_disk_store_c__ds_read
    n_src_ext_persist_c__xp_save -.-> n_src_disk_store_c__ds_write
    n_src_ext_persist_c__xp_free -.-> n_include_disk_store_h__ds_free
```

## Functions

<a id="xp_file_name"></a>

### `xp_file_name`

`function` | [src/ext_persist.c:16](../../src/ext_persist.c#L16)

```c
int xp_file_name(const uint8_t key[LS_KEY_LEN], const char *ext_id, char out[XP_NAME_LEN + 1])
```

The file name (without ".bin") of ext_id under key into out.

0, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `LS_KEY_LEN` | `uint8_t key[ ]` |  |  |
| `ext_id` | `char *` |  |  |
| `XP_NAME_LEN` | `char out[ + 1]` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xp_file_name`](#xp_file_name) (include/ext_persist.h:33).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="xp_load"></a>

### `xp_load`

`function` | [src/ext_persist.c:43](../../src/ext_persist.c#L43)

```c
xp_status xp_load(const char *profile_dir, const uint8_t key[LS_KEY_LEN], const char *ext_id, uint8_t **out, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `profile_dir` | `char *` |  |  |
| `LS_KEY_LEN` | `uint8_t key[ ]` |  |  |
| `ext_id` | `char *` |  |  |
| `out` | `uint8_t **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `xp_status`

*Calls:* [`ds_read`](src.disk_store.c.md#ds_read)

---

<a id="xp_save"></a>

### `xp_save`

`function` | [src/ext_persist.c:59](../../src/ext_persist.c#L59)

```c
xp_status xp_save(const char *profile_dir, const uint8_t key[LS_KEY_LEN], const char *ext_id, const uint8_t *data, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `profile_dir` | `char *` |  |  |
| `LS_KEY_LEN` | `uint8_t key[ ]` |  |  |
| `ext_id` | `char *` |  |  |
| `data` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `xp_status`

*Calls:* [`ds_write`](src.disk_store.c.md#ds_write)

*Called by:* [`ext_storage_flush`](gui.bui_ext.c.md#ext_storage_flush)

---

<a id="xp_free"></a>

### `xp_free`

`function` | [src/ext_persist.c:66](../../src/ext_persist.c#L66)

```c
void xp_free(uint8_t *buf, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |

*Calls:* [`ds_free`](include.disk_store.h.md#ds_free)

---
