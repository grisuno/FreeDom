# `include/ext_install.h`

> Source: [include/ext_install.h:1](../../include/ext_install.h#L1) | language `h` | coverage 23.1% | [API index](../index.md)

## Contents

- **Structs:** [`xi_info`](#xi_info)
- **Enums:** [`xi_status`](#xi_status)
- **Type Aliases:** [`id`](#id)
- **Functions:** [`xi_offer`](#xi_offer), [`xi_stem`](#xi_stem), [`xi_status_text`](#xi_status_text)
- **Macros:** [`XI_STEM_MAX`](#xi_stem_max), [`XI_ID_MAX`](#xi_id_max), [`XI_NAME_MAX`](#xi_name_max), [`XI_VER_MAX`](#xi_ver_max), [`XI_FILE_MAX`](#xi_file_max), [`XI_PERMS_MAX`](#xi_perms_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class xi_status
    <<enum>> xi_status
    class id
    <<type_alias>> id
    class xi_info
    <<struct>> xi_info
```

## Structs

<a id="xi_info"></a>

### `xi_info`

`struct` | [include/ext_install.h:33](../../include/ext_install.h#L33)

```c
typedef struct xi_info
```

---

## Enums

<a id="xi_status"></a>

### `xi_status`

`enum` | [include/ext_install.h:24](../../include/ext_install.h#L24)

```c
typedef enum xi_status
```

---

## Type Aliases

<a id="id"></a>

### `id`

`type_alias` | [include/ext_install.h:32](../../include/ext_install.h#L32)

```c
typedef struct xi_info { char id[XI_ID_MAX];
```

---

## Functions

<a id="xi_offer"></a>

### `xi_offer`

`function` | [include/ext_install.h:46](../../include/ext_install.h#L46)

```c
int xi_offer(const char *url, const char *content_type);
```

1 when the response is a package to offer: a package Content-Type, or a URL path ending in .xpi/.crx (query and fragment ignored).

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `content_type` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_install.c.md#llvmfuzzertestoneinput)

---

<a id="xi_stem"></a>

### `xi_stem`

`function` | [include/ext_install.h:53](../../include/ext_install.h#L53)

```c
int xi_stem(const char *id, char *out, size_t cap);
```

id as the stem of the file its package is kept in (the id of the installed extension): 1, or 0 when nothing usable is left. out holds at least XI_STEM_MAX + 1 bytes.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `id` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="xi_status_text"></a>

### `xi_status_text`

`function` `const` | [include/ext_install.h:56](../../include/ext_install.h#L56)

```c
const char *xi_status_text(xi_status st);
```

A fixed English sentence for st (never NULL).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `xi_status` |  |  |

**Returns:** `char *`

---

## Macros

<a id="xi_stem_max"></a>

### `XI_STEM_MAX`

`macro` | [include/ext_install.h:17](../../include/ext_install.h#L17)

```c
#define XI_STEM_MAX
```

---

<a id="xi_id_max"></a>

### `XI_ID_MAX`

`macro` | [include/ext_install.h:18](../../include/ext_install.h#L18)

```c
#define XI_ID_MAX
```

---

<a id="xi_name_max"></a>

### `XI_NAME_MAX`

`macro` | [include/ext_install.h:19](../../include/ext_install.h#L19)

```c
#define XI_NAME_MAX
```

---

<a id="xi_ver_max"></a>

### `XI_VER_MAX`

`macro` | [include/ext_install.h:20](../../include/ext_install.h#L20)

```c
#define XI_VER_MAX
```

---

<a id="xi_file_max"></a>

### `XI_FILE_MAX`

`macro` | [include/ext_install.h:21](../../include/ext_install.h#L21)

```c
#define XI_FILE_MAX
```

---

<a id="xi_perms_max"></a>

### `XI_PERMS_MAX`

`macro` | [include/ext_install.h:22](../../include/ext_install.h#L22)

```c
#define XI_PERMS_MAX
```

---
