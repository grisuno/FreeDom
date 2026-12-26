# `src/bookmark_io.c`

> Source: [src/bookmark_io.c:1](../../src/bookmark_io.c#L1) | language `c` | coverage 46.2% | [API index](../index.md)

## Contents

- **Structs:** [`reader`](#reader), [`slice`](#slice), [`tag`](#tag), [`entry`](#entry), [`sink`](#sink)
- **Type Aliases:** [`date`](#date)
- **Functions:** [`bio_format_name`](#bio_format_name), [`bio_import`](#bio_import), [`bio_export_html`](#bio_export_html)
- **Macros:** [`RAW_TITLE`](#raw_title), [`EPOCH_1601`](#epoch_1601)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class reader
    <<struct>> reader
    class slice
    <<struct>> slice
    class date
    <<type_alias>> date
    class tag
    <<struct>> tag
    class entry
    <<struct>> entry
    class entry_kind
    <<type_alias>> entry_kind
    class sink
    <<struct>> sink
```

## Structs

<a id="reader"></a>

### `reader`

`struct` | [src/bookmark_io.c:17](../../src/bookmark_io.c#L17)

```c
typedef struct reader
```

---

<a id="slice"></a>

### `slice`

`struct` `const` | [src/bookmark_io.c:111](../../src/bookmark_io.c#L111)

```c
typedef struct slice { const char *p; size_t n; } slice;
```

---

<a id="tag"></a>

### `tag`

`struct` | [src/bookmark_io.c:112](../../src/bookmark_io.c#L112)

```c
typedef struct tag { slice name, href, date; int close; } tag;
```

---

<a id="entry"></a>

### `entry`

`struct` | [src/bookmark_io.c:156](../../src/bookmark_io.c#L156)

```c
typedef struct entry { int kind; slice href; int64_t added; char raw[RAW_TITLE]; size_t n; } entry;
```

The entry whose text is being read.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`kind`](#entry-kind) | type_alias | The entry whose text is being read. |

<a id="entry-kind"></a>

#### `entry.kind`

`type_alias` | [src/bookmark_io.c:156](../../src/bookmark_io.c#L156)

```c
typedef struct entry { int kind;
```

The entry whose text is being read.

---

<a id="sink"></a>

### `sink`

`struct` | [src/bookmark_io.c:388](../../src/bookmark_io.c#L388)

```c
typedef struct sink { char *buf; size_t n; } sink;
```

Writes into buf, or only measures when buf is NULL.

---

## Type Aliases

<a id="date"></a>

### `date`

`type_alias` | [src/bookmark_io.c:112](../../src/bookmark_io.c#L112)

```c
typedef struct tag { slice name, href, date;
```

---

## Functions

<a id="bio_format_name"></a>

### `bio_format_name`

`function` `const` | [src/bookmark_io.c:23](../../src/bookmark_io.c#L23)

```c
const char *bio_format_name(bio_format f)
```

"Firefox", "Chromium"..., for a message; never NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `bio_format` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`bio_format_name`](#bio_format_name) (include/bookmark_io.h:48).

---

<a id="bio_import"></a>

### `bio_import`

`function` | [src/bookmark_io.c:355](../../src/bookmark_io.c#L355)

```c
bio_status bio_import(const void *data, size_t len, bm_tree **out, bio_stats *st)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `void *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `bm_tree **` |  |  |
| `st` | `bio_stats *` |  |  |

**Returns:** `bio_status`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_bookmark_io.c.md#llvmfuzzertestoneinput)

---

<a id="bio_export_html"></a>

### `bio_export_html`

`function` | [src/bookmark_io.c:436](../../src/bookmark_io.c#L436)

```c
char *bio_export_html(const bm_tree *t, size_t *len)
```

The tree as a Netscape bookmark file: owned, NUL-terminated; NULL on failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `bm_tree *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`bio_export_html`](#bio_export_html) (include/bookmark_io.h:45).

---

## Macros

<a id="raw_title"></a>

### `RAW_TITLE`

`macro` | [src/bookmark_io.c:14](../../src/bookmark_io.c#L14)

```c
#define RAW_TITLE
```

---

<a id="epoch_1601"></a>

### `EPOCH_1601`

`macro` | [src/bookmark_io.c:15](../../src/bookmark_io.c#L15)

```c
#define EPOCH_1601
```

title bytes read before entities are decoded

---
