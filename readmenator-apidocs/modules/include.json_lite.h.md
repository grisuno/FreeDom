# `include/json_lite.h`

> Source: [include/json_lite.h:1](../../include/json_lite.h#L1) | language `h` | coverage 70.6% | [API index](../index.md)

## Contents

- **Type Aliases:** [`jsl_doc`](#jsl_doc)
- **Functions:** [`jsl_parse`](#jsl_parse), [`jsl_root`](#jsl_root), [`jsl_str`](#jsl_str), [`jsl_num`](#jsl_num), [`jsl_len`](#jsl_len), [`jsl_at`](#jsl_at), [`jsl_key_at`](#jsl_key_at), [`jsl_get`](#jsl_get), [`jsl_get_str`](#jsl_get_str), [`expression`](#expression), [`jsl_free`](#jsl_free)
- **Macros:** [`JSL_MAX_TEXT`](#jsl_max_text), [`JSL_MAX_NODES`](#jsl_max_nodes), [`JSL_MAX_DEPTH`](#jsl_max_depth), [`JSL_COMMENTS`](#jsl_comments)

## Type Aliases

<a id="jsl_doc"></a>

### `jsl_doc`

`type_alias` | [include/json_lite.h:28](../../include/json_lite.h#L28)

```c
typedef struct jsl_doc jsl_doc;
```

accept // and block comments as whitespace (Chrome manifests)

---

## Functions

<a id="jsl_parse"></a>

### `jsl_parse`

`function` | [include/json_lite.h:33](../../include/json_lite.h#L33)

```c
jsl_doc *jsl_parse(const char *text, size_t len, unsigned flags);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_json_lite.c.md#llvmfuzzertestoneinput), [`wx_i18n_expand`](src.webext.c.md#wx_i18n_expand), [`wx_manifest_parse`](src.webext.c.md#wx_manifest_parse)

---

<a id="jsl_root"></a>

### `jsl_root`

`function` | [include/json_lite.h:36](../../include/json_lite.h#L36)

```c
int jsl_root(const jsl_doc *d);
```

The root node (always 0 for a parsed document); -1 for NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_json_lite.c.md#llvmfuzzertestoneinput), [`wx_manifest_parse`](src.webext.c.md#wx_manifest_parse)

---

<a id="jsl_str"></a>

### `jsl_str`

`function` `const` | [include/json_lite.h:42](../../include/json_lite.h#L42)

```c
const char *jsl_str(const jsl_doc *d, int node, size_t *len);
```

String value (decoded, NUL-terminated) and its byte length; NULL when not a string.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="jsl_num"></a>

### `jsl_num`

`function` | [include/json_lite.h:45](../../include/json_lite.h#L45)

```c
double jsl_num(const jsl_doc *d, int node);
```

Number value; 0 when not a number.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |

**Returns:** `double`

*Called by:* [`wx_manifest_parse`](src.webext.c.md#wx_manifest_parse)

---

<a id="jsl_len"></a>

### `jsl_len`

`function` | [include/json_lite.h:48](../../include/json_lite.h#L48)

```c
size_t jsl_len(const jsl_doc *d, int node);
```

Elements of an array / members of an object; 0 otherwise.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |

**Returns:** `size_t`

*Called by:* [`wx_manifest_parse`](src.webext.c.md#wx_manifest_parse)

---

<a id="jsl_at"></a>

### `jsl_at`

`function` | [include/json_lite.h:51](../../include/json_lite.h#L51)

```c
int jsl_at(const jsl_doc *d, int node, size_t i);
```

i-th element of an array, or i-th member VALUE of an object (document order); -1 if none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`wx_manifest_parse`](src.webext.c.md#wx_manifest_parse)

---

<a id="jsl_key_at"></a>

### `jsl_key_at`

`function` `const` | [include/json_lite.h:54](../../include/json_lite.h#L54)

```c
const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len);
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

---

<a id="jsl_get"></a>

### `jsl_get`

`function` | [include/json_lite.h:57](../../include/json_lite.h#L57)

```c
int jsl_get(const jsl_doc *d, int node, const char *key);
```

Value of member key in an object (the LAST one wins, as JSON.parse); -1 if absent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |
| `key` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`wx_manifest_parse`](src.webext.c.md#wx_manifest_parse)

---

<a id="jsl_get_str"></a>

### `jsl_get_str`

`function` `const` | [include/json_lite.h:60](../../include/json_lite.h#L60)

```c
const char *jsl_get_str(const jsl_doc *d, int node, const char *key);
```

Convenience: member key as a C string (no embedded NUL), or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |
| `key` | `char *` |  |  |

**Returns:** `char *`

---

<a id="expression"></a>

### `expression`

`function` | [include/json_lite.h:63](../../include/json_lite.h#L63)

```c
* escaped so the text is also a valid JavaScript expression (U+2028/2029 escaped, '<' * escaped as <). NULL on OOM or over JSL_MAX_TEXT. */ char *jsl_write(const jsl_doc *d, int node, size_t *len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `escaped` | `U+2028/2029` |  |  |
| `as` | `'<' * escaped <` |  |  |

**Returns:** `* escaped so the text is also a valid JavaScript`

---

<a id="jsl_free"></a>

### `jsl_free`

`function` | [include/json_lite.h:68](../../include/json_lite.h#L68)

```c
void jsl_free(jsl_doc *d);
```

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_json_lite.c.md#llvmfuzzertestoneinput), [`wx_i18n_expand`](src.webext.c.md#wx_i18n_expand), [`wx_manifest_parse`](src.webext.c.md#wx_manifest_parse)

---

## Macros

<a id="jsl_max_text"></a>

### `JSL_MAX_TEXT`

`macro` | [include/json_lite.h:18](../../include/json_lite.h#L18)

```c
#define JSL_MAX_TEXT
```

---

<a id="jsl_max_nodes"></a>

### `JSL_MAX_NODES`

`macro` | [include/json_lite.h:19](../../include/json_lite.h#L19)

```c
#define JSL_MAX_NODES
```

---

<a id="jsl_max_depth"></a>

### `JSL_MAX_DEPTH`

`macro` | [include/json_lite.h:20](../../include/json_lite.h#L20)

```c
#define JSL_MAX_DEPTH
```

---

<a id="jsl_comments"></a>

### `JSL_COMMENTS`

`macro` | [include/json_lite.h:27](../../include/json_lite.h#L27)

```c
#define JSL_COMMENTS
```

Parser flags.

---
