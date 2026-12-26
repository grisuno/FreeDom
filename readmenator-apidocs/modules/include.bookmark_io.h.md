# `include/bookmark_io.h`

> Source: [include/bookmark_io.h:1](../../include/bookmark_io.h#L1) | language `h` | coverage 25.0% | [API index](../index.md)

## Contents

- **Structs:** [`bio_stats`](#bio_stats)
- **Enums:** [`bio_format`](#bio_format), [`bio_status`](#bio_status)
- **Type Aliases:** [`format`](#format)
- **Functions:** [`bio_export_html`](#bio_export_html), [`bio_format_name`](#bio_format_name)
- **Macros:** [`BIO_MAX_FILE`](#bio_max_file)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class bio_format
    <<enum>> bio_format
    class bio_status
    <<enum>> bio_status
    class format
    <<type_alias>> format
    class bio_stats
    <<struct>> bio_stats
```

## Structs

<a id="bio_stats"></a>

### `bio_stats`

`struct` | [include/bookmark_io.h:36](../../include/bookmark_io.h#L36)

```c
typedef struct bio_stats
```

---

## Enums

<a id="bio_format"></a>

### `bio_format`

`enum` | [include/bookmark_io.h:20](../../include/bookmark_io.h#L20)

```c
typedef enum bio_format
```

---

<a id="bio_status"></a>

### `bio_status`

`enum` | [include/bookmark_io.h:27](../../include/bookmark_io.h#L27)

```c
typedef enum bio_status
```

---

## Type Aliases

<a id="format"></a>

### `format`

`type_alias` | [include/bookmark_io.h:35](../../include/bookmark_io.h#L35)

```c
typedef struct bio_stats { bio_format format;
```

---

## Functions

<a id="bio_export_html"></a>

### `bio_export_html`

`function` | [include/bookmark_io.h:45](../../include/bookmark_io.h#L45)

```c
char *bio_export_html(const bm_tree *t, size_t *len);
```

The tree as a Netscape bookmark file: owned, NUL-terminated; NULL on failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="bio_format_name"></a>

### `bio_format_name`

`function` `const` | [include/bookmark_io.h:48](../../include/bookmark_io.h#L48)

```c
const char *bio_format_name(bio_format f);
```

"Firefox", "Chromium"..., for a message; never NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `bio_format` |  |  |

**Returns:** `char *`

---

## Macros

<a id="bio_max_file"></a>

### `BIO_MAX_FILE`

`macro` | [include/bookmark_io.h:18](../../include/bookmark_io.h#L18)

```c
#define BIO_MAX_FILE
```

---
