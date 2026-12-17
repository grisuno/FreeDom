# `src/webext_store.c`

> Source: [src/webext_store.c:1](../../src/webext_store.c#L1) | language `c` | coverage 41.2% | [API index](../index.md)

## Contents

- **Structs:** [`wxs_file`](#wxs_file), [`wxs_entry`](#wxs_entry), [`wxs_ext`](#wxs_ext), [`wxs_store`](#wxs_store), [`wxs_src`](#wxs_src)
- **Type Aliases:** [`m`](#m), [`dfd`](#dfd)
- **Functions:** [`wxs_load_root`](#wxs_load_root), [`wxs_load_dirs`](#wxs_load_dirs), [`wxs_count`](#wxs_count), [`wxs_id`](#wxs_id), [`wxs_name`](#wxs_name), [`wxs_bundle_for`](#wxs_bundle_for), [`wxs_styles`](#wxs_styles), [`wxs_free`](#wxs_free)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class wxs_file
    <<struct>> wxs_file
    class wxs_entry
    <<struct>> wxs_entry
    class m
    <<type_alias>> m
    class wxs_ext
    <<struct>> wxs_ext
    class wxs_store
    <<struct>> wxs_store
    class dfd
    <<type_alias>> dfd
    class wxs_src
    <<struct>> wxs_src
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_webext_store_c__wxs_bundle_for(["wxs_bundle_for"])
    n_include_webext_h__wx_buf_add["webext.wx_buf_add"]
    n_include_webext_h__wx_buf_init["webext.wx_buf_init"]
    n_include_webext_h__wx_buf_mark["webext.wx_buf_mark"]
    n_include_webext_h__wx_buf_rollback["webext.wx_buf_rollback"]
    n_include_webext_h__wx_buf_take["webext.wx_buf_take"]
    n_include_webext_h__wx_cscript_applies["webext.wx_cscript_applies"]
    n_src_webext_store_c__wxs_styles(["wxs_styles"])
    n_src_webext_store_c__wxs_bundle_for -.-> n_include_webext_h__wx_buf_add
    n_src_webext_store_c__wxs_bundle_for -.-> n_include_webext_h__wx_buf_init
    n_src_webext_store_c__wxs_bundle_for -.-> n_include_webext_h__wx_buf_mark
    n_src_webext_store_c__wxs_bundle_for -.-> n_include_webext_h__wx_buf_rollback
    n_src_webext_store_c__wxs_bundle_for -.-> n_include_webext_h__wx_buf_take
    n_src_webext_store_c__wxs_bundle_for -.-> n_include_webext_h__wx_cscript_applies
    n_src_webext_store_c__wxs_styles -.-> n_include_webext_h__wx_cscript_applies
```

## Structs

<a id="wxs_file"></a>

### `wxs_file`

`struct` | [src/webext_store.c:17](../../src/webext_store.c#L17)

```c
typedef struct wxs_file
```

---

<a id="wxs_entry"></a>

### `wxs_entry`

`struct` | [src/webext_store.c:22](../../src/webext_store.c#L22)

```c
typedef struct wxs_entry
```

---

<a id="wxs_ext"></a>

### `wxs_ext`

`struct` | [src/webext_store.c:26](../../src/webext_store.c#L26)

```c
typedef struct wxs_ext
```

---

<a id="wxs_store"></a>

### `wxs_store`

`struct` | [src/webext_store.c:34](../../src/webext_store.c#L34)

```c
struct wxs_store
```

---

<a id="wxs_src"></a>

### `wxs_src`

`struct` | [src/webext_store.c:88](../../src/webext_store.c#L88)

```c
typedef struct wxs_src
```

Where an extension's files come from: its directory, or the ZIP of a .xpi/.crx/.zip package (spec/webext.md section 8).

Every read goes through src_read.

---

## Type Aliases

<a id="m"></a>

### `m`

`type_alias` | [src/webext_store.c:25](../../src/webext_store.c#L25)

```c
typedef struct wxs_ext { wx_manifest m;
```

---

<a id="dfd"></a>

### `dfd`

`type_alias` | [src/webext_store.c:88](../../src/webext_store.c#L88)

```c
typedef struct wxs_src { int dfd;
```

Where an extension's files come from: its directory, or the ZIP of a .xpi/.crx/.zip package (spec/webext.md section 8).

Every read goes through src_read.

---

## Functions

<a id="wxs_load_root"></a>

### `wxs_load_root`

`function` | [src/webext_store.c:279](../../src/webext_store.c#L279)

```c
wxs_store *wxs_load_root(const char *root)
```

Loads every extension under root (a directory whose subdirectories are extensions), in name order.

A broken extension is skipped (a line on stderr), never fatal. NULL only on OOM or root == NULL; a missing root gives an empty store.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` | `char *` |  |  |

**Returns:** `wxs_store *`

> **Inherited:** Documentation from [`wxs_load_root`](#wxs_load_root) (include/webext_store.h:25).

---

<a id="wxs_load_dirs"></a>

### `wxs_load_dirs`

`function` | [src/webext_store.c:286](../../src/webext_store.c#L286)

```c
wxs_store *wxs_load_dirs(const hcf_dirs *dirs)
```

Loads <d>/extensions for every directory of dirs (first wins on a repeated id).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dirs` | `hcf_dirs *` |  |  |

**Returns:** `wxs_store *`

> **Inherited:** Documentation from [`wxs_load_dirs`](#wxs_load_dirs) (include/webext_store.h:28).

---

<a id="wxs_count"></a>

### `wxs_count`

`function` | [src/webext_store.c:298](../../src/webext_store.c#L298)

```c
size_t wxs_count(const wxs_store *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |

**Returns:** `size_t`

---

<a id="wxs_id"></a>

### `wxs_id`

`function` `const` | [src/webext_store.c:299](../../src/webext_store.c#L299)

```c
const char *wxs_id(const wxs_store *s, size_t i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="wxs_name"></a>

### `wxs_name`

`function` `const` | [src/webext_store.c:300](../../src/webext_store.c#L300)

```c
const char *wxs_name(const wxs_store *s, size_t i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="wxs_bundle_for"></a>

### `wxs_bundle_for`

`function` | [src/webext_store.c:302](../../src/webext_store.c#L302)

```c
uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len)
```

The bundle for a load of url (is_frame: an iframe document).

NULL (*len 0) when no extension applies. malloc'd.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `url` | `char *` |  |  |
| `is_frame` | `int` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `uint8_t *`

> **Inherited:** Documentation from [`wxs_bundle_for`](#wxs_bundle_for) (include/webext_store.h:36).

*Calls:* [`wx_buf_add`](include.webext.h.md#wx_buf_add), [`wx_buf_init`](include.webext.h.md#wx_buf_init), [`wx_buf_mark`](include.webext.h.md#wx_buf_mark), [`wx_buf_rollback`](include.webext.h.md#wx_buf_rollback), [`wx_buf_take`](include.webext.h.md#wx_buf_take), [`wx_cscript_applies`](include.webext.h.md#wx_cscript_applies)

---

<a id="wxs_styles"></a>

### `wxs_styles`

`function` | [src/webext_store.c:328](../../src/webext_store.c#L328)

```c
int wxs_styles(const wxs_store *s, const char *url, int is_frame)
```

1 when some extension has CSS for a load of url (wc_input.ext_styles): the user's own styles open the page's presentation, never its network (spec/webext.md section 6).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `url` | `char *` |  |  |
| `is_frame` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wxs_styles`](#wxs_styles) (include/webext_store.h:40).

*Calls:* [`wx_cscript_applies`](include.webext.h.md#wx_cscript_applies)

---

<a id="wxs_free"></a>

### `wxs_free`

`function` | [src/webext_store.c:338](../../src/webext_store.c#L338)

```c
void wxs_free(wxs_store *s)
```

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |

> **Inherited:** Documentation from [`wxs_free`](#wxs_free) (include/webext_store.h:43).

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/webext_store.c:1](../../src/webext_store.c#L1)

```c
#define _GNU_SOURCE
```

---
