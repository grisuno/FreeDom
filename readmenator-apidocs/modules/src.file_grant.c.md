# `src/file_grant.c`

> Source: [src/file_grant.c:1](../../src/file_grant.c#L1) | language `c` | coverage 40.0% | [API index](../index.md)

## Contents

- **Structs:** [`fg_file`](#fg_file), [`fg_set`](#fg_set)
- **Type Aliases:** [`token`](#token)
- **Functions:** [`fg_new`](#fg_new), [`fg_clear`](#fg_clear), [`fg_free`](#fg_free), [`fg_add`](#fg_add), [`fg_read`](#fg_read)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class token
    <<type_alias>> token
    class fg_file
    <<struct>> fg_file
    class fg_set
    <<struct>> fg_set
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_file_grant_c__fg_add(["fg_add"])
    n_include_file_picker_h__fpk_label["file_picker.fpk_label"]
    n_include_file_picker_h__fpk_mime["file_picker.fpk_mime"]
    n_src_shims_perf_js__push["perf.push"]
    n_src_file_grant_c__fg_read(["fg_read"])
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_file_grant_c__fg_add -.-> n_include_file_picker_h__fpk_label
    n_src_file_grant_c__fg_add -.-> n_include_file_picker_h__fpk_mime
    n_src_file_grant_c__fg_add -.-> n_src_shims_perf_js__push
    n_src_file_grant_c__fg_read -.-> n_src_css_color_c__strncmp
```

## Structs

<a id="fg_file"></a>

### `fg_file`

`struct` | [src/file_grant.c:19](../../src/file_grant.c#L19)

```c
typedef struct fg_file
```

---

<a id="fg_set"></a>

### `fg_set`

`struct` | [src/file_grant.c:28](../../src/file_grant.c#L28)

```c
struct fg_set
```

---

## Type Aliases

<a id="token"></a>

### `token`

`type_alias` | [src/file_grant.c:18](../../src/file_grant.c#L18)

```c
typedef struct fg_file { char token[FG_TOKEN_HEX + 1];
```

include "file_picker.h"

---

## Functions

<a id="fg_new"></a>

### `fg_new`

`function` | [src/file_grant.c:34](../../src/file_grant.c#L34)

```c
fg_set *fg_new(void)
```

**Returns:** `fg_set *`

---

<a id="fg_clear"></a>

### `fg_clear`

`function` | [src/file_grant.c:47](../../src/file_grant.c#L47)

```c
void fg_clear(fg_set *s)
```

Forgets every grant: the page is gone.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `fg_set *` |  |  |

> **Inherited:** Documentation from [`fg_clear`](#fg_clear) (include/file_grant.h:26).

---

<a id="fg_free"></a>

### `fg_free`

`function` | [src/file_grant.c:54](../../src/file_grant.c#L54)

```c
void fg_free(fg_set *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `fg_set *` |  |  |

---

<a id="fg_add"></a>

### `fg_add`

`function` | [src/file_grant.c:89](../../src/file_grant.c#L89)

```c
size_t fg_add(fg_set *s, const char *path, char *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `fg_set *` |  |  |
| `path` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Calls:* [`fpk_label`](include.file_picker.h.md#fpk_label), [`fpk_mime`](include.file_picker.h.md#fpk_mime), [`push`](src.shims.perf.js.md#push)

*Called by:* [`tab_grant_file`](src.tab_parent.c.md#tab_grant_file)

---

<a id="fg_read"></a>

### `fg_read`

`function` | [src/file_grant.c:124](../../src/file_grant.c#L124)

```c
int fg_read(fg_set *s, const char *url, char **out, size_t *len)
```

"freedom-file:TOKEN/OFFSET/LENGTH" -> exactly LENGTH bytes in *out (owned).

0, or -1: not a request, not granted, changed since, or out of its range.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `fg_set *` |  |  |
| `url` | `char *` |  |  |
| `out` | `char **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fg_read`](#fg_read) (include/file_grant.h:34).

*Calls:* [`strncmp`](src.css_color.c.md#strncmp)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/file_grant.c:2](../../src/file_grant.c#L2)

```c
#define _GNU_SOURCE
```

file_grant -- see include/file_grant.h and spec/js_blob.md.

---
