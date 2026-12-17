# `include/ext_persist.h`

> Source: [include/ext_persist.h:1](../../include/ext_persist.h#L1) | language `h` | coverage 28.6% | [API index](../index.md)

## Contents

- **Enums:** [`xp_status`](#xp_status)
- **Functions:** [`xp_file_name`](#xp_file_name), [`xp_free`](#xp_free)
- **Macros:** [`XP_DIR`](#xp_dir), [`XP_NAME_LEN`](#xp_name_len), [`XP_MAX_BYTES`](#xp_max_bytes)

## Enums

<a id="xp_status"></a>

### `xp_status`

`enum` | [include/ext_persist.h:24](../../include/ext_persist.h#L24)

```c
typedef enum xp_status
```

---

## Functions

<a id="xp_file_name"></a>

### `xp_file_name`

`function` | [include/ext_persist.h:33](../../include/ext_persist.h#L33)

```c
int xp_file_name(const uint8_t key[LS_KEY_LEN], const char *ext_id, char out[XP_NAME_LEN + 1]);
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

---

<a id="xp_free"></a>

### `xp_free`

`function` | [include/ext_persist.h:43](../../include/ext_persist.h#L43)

```c
void xp_free(uint8_t *buf, size_t len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |

---

## Macros

<a id="xp_dir"></a>

### `XP_DIR`

`macro` | [include/ext_persist.h:20](../../include/ext_persist.h#L20)

```c
#define XP_DIR
```

---

<a id="xp_name_len"></a>

### `XP_NAME_LEN`

`macro` | [include/ext_persist.h:21](../../include/ext_persist.h#L21)

```c
#define XP_NAME_LEN
```

---

<a id="xp_max_bytes"></a>

### `XP_MAX_BYTES`

`macro` | [include/ext_persist.h:22](../../include/ext_persist.h#L22)

```c
#define XP_MAX_BYTES
```

hex of a SHA-256 MAC

---
