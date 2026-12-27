# `include/profile.h`

> Source: [include/profile.h:1](../../include/profile.h#L1) | language `h` | coverage 38.5% | [API index](../index.md)

## Contents

- **Structs:** [`profile_ctx`](#profile_ctx)
- **Enums:** [`profile_status`](#profile_status)
- **Type Aliases:** [`dir`](#dir)
- **Functions:** [`absent`](#absent), [`closed`](#closed), [`profile_has_password`](#profile_has_password), [`profile_suspend`](#profile_suspend), [`profile_close`](#profile_close)
- **Macros:** [`PROFILE_KEY_FILE`](#profile_key_file), [`PROFILE_PW_MIN`](#profile_pw_min), [`PROFILE_PW_MAX`](#profile_pw_max), [`PROFILE_PREFS_FILE`](#profile_prefs_file)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class profile_status
    <<enum>> profile_status
    class dir
    <<type_alias>> dir
    class profile_ctx
    <<struct>> profile_ctx
```

## Structs

<a id="profile_ctx"></a>

### `profile_ctx`

`struct` | [include/profile.h:50](../../include/profile.h#L50)

```c
typedef struct profile_ctx
```

---

## Enums

<a id="profile_status"></a>

### `profile_status`

`enum` | [include/profile.h:37](../../include/profile.h#L37)

```c
typedef enum profile_status
```

---

## Type Aliases

<a id="dir"></a>

### `dir`

`type_alias` | [include/profile.h:49](../../include/profile.h#L49)

```c
typedef struct profile_ctx { char dir[1024];
```

---

## Functions

<a id="absent"></a>

### `absent`

`function` | [include/profile.h:58](../../include/profile.h#L58)

```c
* the keyfile when absent (0600, atomic write);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `0600` |  |  |  |
| `write` | `atomic` |  |  |

**Returns:** `* the keyfile when`

---

<a id="closed"></a>

### `closed`

`function` | [include/profile.h:59](../../include/profile.h#L59)

```c
* wrong size fails closed (PROFILE_ERR_KEY, never overwritten). Derives the * AEAD key (Argon2id, per-device salt) and marks ctx ready. */ profile_status profile_open(profile_ctx *ctx, const char *dir
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `overwritten` | `never` |  |  |

**Returns:** `* wrong size fails`

---

<a id="profile_has_password"></a>

### `profile_has_password`

`function` | [include/profile.h:65](../../include/profile.h#L65)

```c
int profile_has_password(const char *dir);
```

The master password (spec 6).

1 when the profile in dir has one, 0 when not (or no profile yet), -1 when its keyfile cannot be read.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dir` | `char *` |  |  |

**Returns:** `int`

---

<a id="profile_suspend"></a>

### `profile_suspend`

`function` | [include/profile.h:73](../../include/profile.h#L73)

```c
int profile_suspend(profile_ctx *ctx);
```

A locked window (spec 7). suspend wipes the key: until resume every read and write is refused.

It does nothing (-1) to a profile without a password, which nothing could bring back. resume wants the password and the same key; any error leaves ctx suspended, and no file is ever written.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `profile_ctx *` |  |  |

**Returns:** `int`

---

<a id="profile_close"></a>

### `profile_close`

`function` | [include/profile.h:95](../../include/profile.h#L95)

```c
void profile_close(profile_ctx *ctx);
```

Securely wipes the key in ctx.

Idempotent; NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `profile_ctx *` |  |  |

---

## Macros

<a id="profile_key_file"></a>

### `PROFILE_KEY_FILE`

`macro` | [include/profile.h:32](../../include/profile.h#L32)

```c
#define PROFILE_KEY_FILE
```

---

<a id="profile_pw_min"></a>

### `PROFILE_PW_MIN`

`macro` | [include/profile.h:33](../../include/profile.h#L33)

```c
#define PROFILE_PW_MIN
```

16B salt + 32B secret, 0600

---

<a id="profile_pw_max"></a>

### `PROFILE_PW_MAX`

`macro` | [include/profile.h:34](../../include/profile.h#L34)

```c
#define PROFILE_PW_MAX
```

bytes of a master password

---

<a id="profile_prefs_file"></a>

### `PROFILE_PREFS_FILE`

`macro` `sealed` | [include/profile.h:35](../../include/profile.h#L35)

```c
#define PROFILE_PREFS_FILE
```

---
