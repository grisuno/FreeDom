# `src/json_lite.c`

> Source: [src/json_lite.c:1](../../src/json_lite.c#L1) | language `c` | coverage 61.1% | [API index](../index.md)

## Contents

- **Structs:** [`jsl_node`](#jsl_node), [`jsl_doc`](#jsl_doc), [`parser`](#parser), [`wbuf`](#wbuf)
- **Type Aliases:** [`type`](#type)
- **Functions:** [`jsl_parse`](#jsl_parse), [`jsl_root`](#jsl_root), [`jsl_type_of`](#jsl_type_of), [`jsl_str`](#jsl_str), [`jsl_num`](#jsl_num), [`jsl_len`](#jsl_len), [`jsl_at`](#jsl_at), [`jsl_key_at`](#jsl_key_at), [`jsl_get`](#jsl_get), [`jsl_get_str`](#jsl_get_str), [`jsl_write`](#jsl_write), [`jsl_free`](#jsl_free)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class type
    <<type_alias>> type
    class jsl_node
    <<struct>> jsl_node
    class jsl_doc
    <<struct>> jsl_doc
    class parser
    <<struct>> parser
    class wbuf
    <<struct>> wbuf
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_json_lite_c__jsl_parse(["jsl_parse"])
    n_src_json_lite_c__jsl_free(["jsl_free"])
    n_src_json_lite_c__jsl_key_at(["jsl_key_at"])
    n_src_json_lite_c__jsl_at(["jsl_at"])
    n_src_json_lite_c__jsl_type_of(["jsl_type_of"])
    n_src_json_lite_c__jsl_get_str(["jsl_get_str"])
    n_src_json_lite_c__jsl_get(["jsl_get"])
    n_src_json_lite_c__jsl_str(["jsl_str"])
    n_src_json_lite_c__jsl_parse --> n_src_json_lite_c__jsl_free
    n_src_json_lite_c__jsl_key_at --> n_src_json_lite_c__jsl_at
    n_src_json_lite_c__jsl_key_at --> n_src_json_lite_c__jsl_type_of
    n_src_json_lite_c__jsl_get_str --> n_src_json_lite_c__jsl_get
    n_src_json_lite_c__jsl_get_str --> n_src_json_lite_c__jsl_str
```

## Structs

<a id="jsl_node"></a>

### `jsl_node`

`struct` | [src/json_lite.c:9](../../src/json_lite.c#L9)

```c
typedef struct jsl_node
```

---

<a id="jsl_doc"></a>

### `jsl_doc`

`struct` | [src/json_lite.c:20](../../src/json_lite.c#L20)

```c
struct jsl_doc
```

---

<a id="parser"></a>

### `parser`

`struct` | [src/json_lite.c:27](../../src/json_lite.c#L27)

```c
typedef struct parser
```

---

<a id="wbuf"></a>

### `wbuf`

`struct` | [src/json_lite.c:377](../../src/json_lite.c#L377)

```c
typedef struct wbuf { char *p; size_t n, cap; int bad; } wbuf;
```

---

## Type Aliases

<a id="type"></a>

### `type`

`type_alias` | [src/json_lite.c:8](../../src/json_lite.c#L8)

```c
typedef struct jsl_node { jsl_type type;
```

include <math.h> include <stdint.h> include <stdio.h> include <stdlib.h> include <string.h>

---

## Functions

<a id="jsl_parse"></a>

### `jsl_parse`

`function` | [src/json_lite.c:301](../../src/json_lite.c#L301)

```c
jsl_doc *jsl_parse(const char *text, size_t len, unsigned flags)
```

Parses one JSON value (surrounding whitespace allowed, nothing else).

NULL on any syntax error, bound overrun or OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `flags` | `unsigned` |  |  |

**Returns:** `jsl_doc *`

> **Inherited:** Documentation from [`jsl_parse`](#jsl_parse) (include/json_lite.h:33).

*Calls:* [`jsl_free`](#jsl_free)

---

<a id="jsl_root"></a>

### `jsl_root`

`function` | [src/json_lite.c:317](../../src/json_lite.c#L317)

```c
int jsl_root(const jsl_doc *d)
```

The root node (always 0 for a parsed document); -1 for NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jsl_root`](#jsl_root) (include/json_lite.h:36).

---

<a id="jsl_type_of"></a>

### `jsl_type_of`

`function` | [src/json_lite.c:319](../../src/json_lite.c#L319)

```c
jsl_type jsl_type_of(const jsl_doc *d, int node)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |

**Returns:** `jsl_type`

*Called by:* [`jsl_key_at`](#jsl_key_at), [`wx_manifest_parse`](src.webext.c.md#wx_manifest_parse)

---

<a id="jsl_str"></a>

### `jsl_str`

`function` `const` | [src/json_lite.c:324](../../src/json_lite.c#L324)

```c
const char *jsl_str(const jsl_doc *d, int node, size_t *len)
```

String value (decoded, NUL-terminated) and its byte length; NULL when not a string.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`jsl_str`](#jsl_str) (include/json_lite.h:42).

*Called by:* [`jsl_get_str`](#jsl_get_str)

---

<a id="jsl_num"></a>

### `jsl_num`

`function` | [src/json_lite.c:331](../../src/json_lite.c#L331)

```c
double jsl_num(const jsl_doc *d, int node)
```

Number value; 0 when not a number.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`jsl_num`](#jsl_num) (include/json_lite.h:45).

---

<a id="jsl_len"></a>

### `jsl_len`

`function` | [src/json_lite.c:336](../../src/json_lite.c#L336)

```c
size_t jsl_len(const jsl_doc *d, int node)
```

Elements of an array / members of an object; 0 otherwise.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`jsl_len`](#jsl_len) (include/json_lite.h:48).

---

<a id="jsl_at"></a>

### `jsl_at`

`function` | [src/json_lite.c:341](../../src/json_lite.c#L341)

```c
int jsl_at(const jsl_doc *d, int node, size_t i)
```

i-th element of an array, or i-th member VALUE of an object (document order); -1 if none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jsl_at`](#jsl_at) (include/json_lite.h:51).

*Called by:* [`jsl_key_at`](#jsl_key_at)

---

<a id="jsl_key_at"></a>

### `jsl_key_at`

`function` `const` | [src/json_lite.c:349](../../src/json_lite.c#L349)

```c
const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len)
```

i-th member KEY of an object (decoded, NUL-terminated); NULL if none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |
| `i` | `size_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`jsl_key_at`](#jsl_key_at) (include/json_lite.h:54).

*Calls:* [`jsl_at`](#jsl_at), [`jsl_type_of`](#jsl_type_of)

---

<a id="jsl_get"></a>

### `jsl_get`

`function` | [src/json_lite.c:357](../../src/json_lite.c#L357)

```c
int jsl_get(const jsl_doc *d, int node, const char *key)
```

Value of member key in an object (the LAST one wins, as JSON.parse); -1 if absent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |
| `key` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jsl_get`](#jsl_get) (include/json_lite.h:57).

*Called by:* [`jsl_get_str`](#jsl_get_str)

---

<a id="jsl_get_str"></a>

### `jsl_get_str`

`function` `const` | [src/json_lite.c:369](../../src/json_lite.c#L369)

```c
const char *jsl_get_str(const jsl_doc *d, int node, const char *key)
```

Convenience: member key as a C string (no embedded NUL), or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |
| `key` | `char *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`jsl_get_str`](#jsl_get_str) (include/json_lite.h:60).

*Calls:* [`jsl_get`](#jsl_get), [`jsl_str`](#jsl_str)

---

<a id="jsl_write"></a>

### `jsl_write`

`function` | [src/json_lite.c:418](../../src/json_lite.c#L418)

```c
char *jsl_write(const jsl_doc *d, int node, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_json_lite.c.md#llvmfuzzertestoneinput), [`wx_manifest_parse`](src.webext.c.md#wx_manifest_parse)

---

<a id="jsl_free"></a>

### `jsl_free`

`function` | [src/json_lite.c:459](../../src/json_lite.c#L459)

```c
void jsl_free(jsl_doc *d)
```

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |

> **Inherited:** Documentation from [`jsl_free`](#jsl_free) (include/json_lite.h:68).

*Called by:* [`jsl_parse`](#jsl_parse)

---
