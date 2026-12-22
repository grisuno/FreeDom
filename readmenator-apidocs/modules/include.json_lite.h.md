# `include/json_lite.h`

> Source: [include/json_lite.h:1](../../include/json_lite.h#L1) | language `h` | coverage 73.9% | [API index](../index.md)

## Contents

- **Type Aliases:** [`jsl_doc`](#jsl_doc)
- **Functions:** [`jsl_parse`](#jsl_parse), [`jsl_root`](#jsl_root), [`jsl_str`](#jsl_str), [`jsl_num`](#jsl_num), [`jsl_len`](#jsl_len), [`jsl_at`](#jsl_at), [`jsl_first`](#jsl_first), [`jsl_next`](#jsl_next), [`jsl_key_at`](#jsl_key_at), [`jsl_key_of`](#jsl_key_of), [`jsl_get`](#jsl_get), [`jsl_get_str`](#jsl_get_str), [`expression`](#expression), [`jsl_quote`](#jsl_quote), [`jsl_free`](#jsl_free)
- **Macros:** [`JSL_MAX_TEXT`](#jsl_max_text), [`JSL_MAX_NODES`](#jsl_max_nodes), [`JSL_MAX_NODES_LARGE`](#jsl_max_nodes_large), [`JSL_MAX_DEPTH`](#jsl_max_depth), [`JSL_COMMENTS`](#jsl_comments), [`JSL_LARGE`](#jsl_large)

## Type Aliases

<a id="jsl_doc"></a>

### `jsl_doc`

`type_alias` | [include/json_lite.h:30](../../include/json_lite.h#L30)

```c
typedef struct jsl_doc jsl_doc;
```

node cap JSL_MAX_NODES_LARGE instead of JSL_MAX_NODES

---

## Functions

<a id="jsl_parse"></a>

### `jsl_parse`

`function` | [include/json_lite.h:35](../../include/json_lite.h#L35)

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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_json_lite.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_request.c.md#llvmfuzzertestoneinput), [`dnr_add_rules`](src.dnr.c.md#dnr_add_rules), [`xa_add_ext`](src.ext_api.c.md#xa_add_ext), [`xa_call`](src.ext_api.c.md#xa_call), [`xa_storage_restore`](src.ext_api.c.md#xa_storage_restore), [`xi_check`](src.ext_install.c.md#xi_check), [`child_ext_inject`](src.tab_child_js.c.md#child_ext_inject), [`wr_answer`](src.web_request.c.md#wr_answer), [`wr_answer_headers`](src.web_request.c.md#wr_answer_headers), [`wr_set_ext`](src.web_request.c.md#wr_set_ext) and 5 more

---

<a id="jsl_root"></a>

### `jsl_root`

`function` | [include/json_lite.h:38](../../include/json_lite.h#L38)

```c
int jsl_root(const jsl_doc *d);
```

The root node (always 0 for a parsed document); -1 for NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_json_lite.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_request.c.md#llvmfuzzertestoneinput), [`dnr_add_rules`](src.dnr.c.md#dnr_add_rules), [`xa_add_ext`](src.ext_api.c.md#xa_add_ext), [`xa_call`](src.ext_api.c.md#xa_call), [`xi_check`](src.ext_install.c.md#xi_check), [`child_ext_inject`](src.tab_child_js.c.md#child_ext_inject), [`wr_answer`](src.web_request.c.md#wr_answer), [`wr_answer_headers`](src.web_request.c.md#wr_answer_headers), [`wr_set_ext`](src.web_request.c.md#wr_set_ext), [`wx_manifest_parse`](src.webext.c.md#wx_manifest_parse) and 3 more

---

<a id="jsl_str"></a>

### `jsl_str`

`function` `const` | [include/json_lite.h:44](../../include/json_lite.h#L44)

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

*Called by:* [`XA_NO_ACCESS`](src.ext_api.c.md#xa_no_access), [`xa_add_ext`](src.ext_api.c.md#xa_add_ext), [`xa_call`](src.ext_api.c.md#xa_call), [`child_ext_inject`](src.tab_child_js.c.md#child_ext_inject), [`wr_answer`](src.web_request.c.md#wr_answer), [`wr_answer_headers`](src.web_request.c.md#wr_answer_headers), [`wr_set_ext`](src.web_request.c.md#wr_set_ext), [`wxs_host_allowed`](src.webext_store.c.md#wxs_host_allowed), [`wxs_set_net`](src.webext_store.c.md#wxs_set_net)

---

<a id="jsl_num"></a>

### `jsl_num`

`function` | [include/json_lite.h:47](../../include/json_lite.h#L47)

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

*Called by:* [`XA_NO_ACCESS`](src.ext_api.c.md#xa_no_access), [`xa_add_ext`](src.ext_api.c.md#xa_add_ext), [`child_ext_inject`](src.tab_child_js.c.md#child_ext_inject), [`wx_manifest_parse`](src.webext.c.md#wx_manifest_parse)

---

<a id="jsl_len"></a>

### `jsl_len`

`function` | [include/json_lite.h:50](../../include/json_lite.h#L50)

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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput), [`xa_add_ext`](src.ext_api.c.md#xa_add_ext), [`wr_answer_headers`](src.web_request.c.md#wr_answer_headers), [`wx_manifest_parse`](src.webext.c.md#wx_manifest_parse)

---

<a id="jsl_at"></a>

### `jsl_at`

`function` | [include/json_lite.h:53](../../include/json_lite.h#L53)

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

*Called by:* [`xa_call`](src.ext_api.c.md#xa_call), [`wx_manifest_parse`](src.webext.c.md#wx_manifest_parse)

---

<a id="jsl_first"></a>

### `jsl_first`

`function` | [include/json_lite.h:57](../../include/json_lite.h#L57)

```c
int jsl_first(const jsl_doc *d, int node);
```

O(1) iteration over an array's elements / an object's member values: the first child of node and the sibling after child, or -1. jsl_at is O(i).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |

**Returns:** `int`

*Called by:* [`dnr_add_rules`](src.dnr.c.md#dnr_add_rules), [`XA_NO_ACCESS`](src.ext_api.c.md#xa_no_access), [`xa_add_ext`](src.ext_api.c.md#xa_add_ext), [`wr_answer_headers`](src.web_request.c.md#wr_answer_headers), [`wr_set_ext`](src.web_request.c.md#wr_set_ext), [`wxs_host_allowed`](src.webext_store.c.md#wxs_host_allowed), [`wxs_set_net`](src.webext_store.c.md#wxs_set_net)

---

<a id="jsl_next"></a>

### `jsl_next`

`function` | [include/json_lite.h:58](../../include/json_lite.h#L58)

```c
int jsl_next(const jsl_doc *d, int child);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `child` | `int` |  |  |

**Returns:** `int`

*Called by:* [`dnr_add_rules`](src.dnr.c.md#dnr_add_rules), [`XA_NO_ACCESS`](src.ext_api.c.md#xa_no_access), [`xa_add_ext`](src.ext_api.c.md#xa_add_ext), [`wr_answer_headers`](src.web_request.c.md#wr_answer_headers), [`wr_set_ext`](src.web_request.c.md#wr_set_ext), [`wxs_host_allowed`](src.webext_store.c.md#wxs_host_allowed), [`wxs_set_net`](src.webext_store.c.md#wxs_set_net)

---

<a id="jsl_key_at"></a>

### `jsl_key_at`

`function` `const` | [include/json_lite.h:61](../../include/json_lite.h#L61)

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

<a id="jsl_key_of"></a>

### `jsl_key_of`

`function` `const` | [include/json_lite.h:65](../../include/json_lite.h#L65)

```c
const char *jsl_key_of(const jsl_doc *d, int child, size_t *len);
```

The member KEY of child (an object member value from jsl_first/jsl_next), O(1); NULL if child is not an object member.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `child` | `int` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="jsl_get"></a>

### `jsl_get`

`function` | [include/json_lite.h:68](../../include/json_lite.h#L68)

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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_request.c.md#llvmfuzzertestoneinput), [`XA_NO_ACCESS`](src.ext_api.c.md#xa_no_access), [`xa_add_ext`](src.ext_api.c.md#xa_add_ext), [`child_ext_inject`](src.tab_child_js.c.md#child_ext_inject), [`wr_answer`](src.web_request.c.md#wr_answer), [`wr_answer_headers`](src.web_request.c.md#wr_answer_headers), [`wr_set_ext`](src.web_request.c.md#wr_set_ext), [`wx_manifest_parse`](src.webext.c.md#wx_manifest_parse), [`wxs_host_allowed`](src.webext_store.c.md#wxs_host_allowed)

---

<a id="jsl_get_str"></a>

### `jsl_get_str`

`function` `const` | [include/json_lite.h:71](../../include/json_lite.h#L71)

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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_request.c.md#llvmfuzzertestoneinput), [`XA_NO_ACCESS`](src.ext_api.c.md#xa_no_access), [`xi_check`](src.ext_install.c.md#xi_check)

---

<a id="expression"></a>

### `expression`

`function` | [include/json_lite.h:74](../../include/json_lite.h#L74)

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

<a id="jsl_quote"></a>

### `jsl_quote`

`function` | [include/json_lite.h:80](../../include/json_lite.h#L80)

```c
char *jsl_quote(const char *s, size_t n, size_t *len);
```

s[0..n) as one JSON string literal, quotes included, with jsl_write's escaping (malloc'd, NUL-terminated).

NULL on OOM or over JSL_MAX_TEXT.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="jsl_free"></a>

### `jsl_free`

`function` | [include/json_lite.h:83](../../include/json_lite.h#L83)

```c
void jsl_free(jsl_doc *d);
```

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_json_lite.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_request.c.md#llvmfuzzertestoneinput), [`dnr_add_rules`](src.dnr.c.md#dnr_add_rules), [`xa_add_ext`](src.ext_api.c.md#xa_add_ext), [`xa_call`](src.ext_api.c.md#xa_call), [`xa_storage_restore`](src.ext_api.c.md#xa_storage_restore), [`xi_check`](src.ext_install.c.md#xi_check), [`child_ext_inject`](src.tab_child_js.c.md#child_ext_inject), [`wr_answer`](src.web_request.c.md#wr_answer), [`wr_answer_headers`](src.web_request.c.md#wr_answer_headers), [`wr_set_ext`](src.web_request.c.md#wr_set_ext) and 5 more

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

<a id="jsl_max_nodes_large"></a>

### `JSL_MAX_NODES_LARGE`

`macro` | [include/json_lite.h:20](../../include/json_lite.h#L20)

```c
#define JSL_MAX_NODES_LARGE
```

---

<a id="jsl_max_depth"></a>

### `JSL_MAX_DEPTH`

`macro` | [include/json_lite.h:21](../../include/json_lite.h#L21)

```c
#define JSL_MAX_DEPTH
```

with JSL_LARGE: rule files (spec/dnr.md)

---

<a id="jsl_comments"></a>

### `JSL_COMMENTS`

`macro` | [include/json_lite.h:28](../../include/json_lite.h#L28)

```c
#define JSL_COMMENTS
```

Parser flags.

---

<a id="jsl_large"></a>

### `JSL_LARGE`

`macro` | [include/json_lite.h:29](../../include/json_lite.h#L29)

```c
#define JSL_LARGE
```

accept // and block comments as whitespace (Chrome manifests)

---
