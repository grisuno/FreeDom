# `include/dnr.h`

> Source: [include/dnr.h:1](../../include/dnr.h#L1) | language `h` | coverage 26.3% | [API index](../index.md)

## Contents

- **Structs:** [`dnr_request`](#dnr_request), [`dnr_result`](#dnr_result)
- **Type Aliases:** [`dnr_engine`](#dnr_engine), [`verdict`](#verdict)
- **Functions:** [`dnr_new`](#dnr_new), [`exceeded`](#exceeded), [`dnr_finish`](#dnr_finish), [`dnr_rule_count`](#dnr_rule_count), [`dnr_header_ops`](#dnr_header_ops), [`dnr_header_ops_slow`](#dnr_header_ops_slow), [`dnr_redirect_paths`](#dnr_redirect_paths), [`dnr_url_filter_match`](#dnr_url_filter_match), [`dnr_type_from_name`](#dnr_type_from_name), [`dnr_free`](#dnr_free)
- **Macros:** [`DNR_MAX_RULES`](#dnr_max_rules), [`DNR_MAX_FILTER`](#dnr_max_filter), [`DNR_MAX_DOMAIN_ENTRIES`](#dnr_max_domain_entries), [`DNR_MAX_EXT_PATH`](#dnr_max_ext_path)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class dnr_engine
    <<type_alias>> dnr_engine
    class dnr_request
    <<struct>> dnr_request
    class verdict
    <<type_alias>> verdict
    class dnr_result
    <<struct>> dnr_result
```

## Structs

<a id="dnr_request"></a>

### `dnr_request`

`struct` | [include/dnr.h:37](../../include/dnr.h#L37)

```c
typedef struct dnr_request
```

---

<a id="dnr_result"></a>

### `dnr_result`

`struct` | [include/dnr.h:48](../../include/dnr.h#L48)

```c
typedef struct dnr_result
```

---

## Type Aliases

<a id="dnr_engine"></a>

### `dnr_engine`

`type_alias` | [include/dnr.h:31](../../include/dnr.h#L31)

```c
typedef struct dnr_engine dnr_engine;
```

---

<a id="verdict"></a>

### `verdict`

`type_alias` | [include/dnr.h:47](../../include/dnr.h#L47)

```c
typedef struct dnr_result { dnr_verdict verdict;
```

---

## Functions

<a id="dnr_new"></a>

### `dnr_new`

`function` | [include/dnr.h:55](../../include/dnr.h#L55)

```c
dnr_engine *dnr_new(void);
```

**Returns:** `dnr_engine *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dnr.c.md#llvmfuzzertestoneinput)

---

<a id="exceeded"></a>

### `exceeded`

`function` | [include/dnr.h:60](../../include/dnr.h#L60)

```c
* file is not a JSON array or a bound would be exceeded (nothing of it is kept then). */ long dnr_add_rules(dnr_engine *e, int ext, const char *json, size_t len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `then` | `nothing of it is kept` |  |  |

**Returns:** `* file is not a JSON array or a bound would be`

---

<a id="dnr_finish"></a>

### `dnr_finish`

`function` | [include/dnr.h:64](../../include/dnr.h#L64)

```c
int dnr_finish(dnr_engine *e);
```

Builds the indices; call once after the last dnr_add_rules.

Idempotent. 0 or -1 (OOM).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `dnr_engine *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dnr.c.md#llvmfuzzertestoneinput)

---

<a id="dnr_rule_count"></a>

### `dnr_rule_count`

`function` | [include/dnr.h:66](../../include/dnr.h#L66)

```c
size_t dnr_rule_count(const dnr_engine *e);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `dnr_engine *` |  |  |

**Returns:** `size_t`

---

<a id="dnr_header_ops"></a>

### `dnr_header_ops`

`function` | [include/dnr.h:75](../../include/dnr.h#L75)

```c
size_t dnr_header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx, char *out, size_t cap);
```

What the matching modifyHeaders rules do to the request (response 0) or its response (1), as a header_ops block in out.

Returns its length, 0 when nothing changes. Does not say whether the request passes: that is dnr_decide. ok NULL = every extension may.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `dnr_engine *` |  |  |
| `req` | `dnr_request *` |  |  |
| `response` | `int` |  |  |
| `ok` | `dnr_ext_ok` |  |  |
| `ok_ctx` | `void *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dnr.c.md#llvmfuzzertestoneinput)

---

<a id="dnr_header_ops_slow"></a>

### `dnr_header_ops_slow`

`function` | [include/dnr.h:77](../../include/dnr.h#L77)

```c
size_t dnr_header_ops_slow(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx, char *out, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `dnr_engine *` |  |  |
| `req` | `dnr_request *` |  |  |
| `response` | `int` |  |  |
| `ok` | `dnr_ext_ok` |  |  |
| `ok_ctx` | `void *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dnr.c.md#llvmfuzzertestoneinput)

---

<a id="dnr_redirect_paths"></a>

### `dnr_redirect_paths`

`function` | [include/dnr.h:82](../../include/dnr.h#L82)

```c
size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap);
```

The distinct redirect paths of extension ext, at most cap of them, into out (pointers into the engine, valid until the next dnr_add_rules).

Returns how many were written.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `dnr_engine *` |  |  |
| `ext` | `int` |  |  |
| `out` | `char **` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="dnr_url_filter_match"></a>

### `dnr_url_filter_match`

`function` | [include/dnr.h:88](../../include/dnr.h#L88)

```c
int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url);
```

Chrome's urlFilter match of filter against url (exposed for tests and the fuzz oracle).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `filter` | `char *` |  |  |
| `case_sensitive` | `int` |  |  |
| `url` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dnr.c.md#llvmfuzzertestoneinput)

---

<a id="dnr_type_from_name"></a>

### `dnr_type_from_name`

`function` | [include/dnr.h:91](../../include/dnr.h#L91)

```c
int dnr_type_from_name(const char *name);
```

Maps a resource type name ("script", "xmlhttprequest", ...) to dnr_type, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `int`

---

<a id="dnr_free"></a>

### `dnr_free`

`function` | [include/dnr.h:93](../../include/dnr.h#L93)

```c
void dnr_free(dnr_engine *e);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `dnr_engine *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dnr.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="dnr_max_rules"></a>

### `DNR_MAX_RULES`

`macro` | [include/dnr.h:18](../../include/dnr.h#L18)

```c
#define DNR_MAX_RULES
```

---

<a id="dnr_max_filter"></a>

### `DNR_MAX_FILTER`

`macro` | [include/dnr.h:19](../../include/dnr.h#L19)

```c
#define DNR_MAX_FILTER
```

---

<a id="dnr_max_domain_entries"></a>

### `DNR_MAX_DOMAIN_ENTRIES`

`macro` | [include/dnr.h:20](../../include/dnr.h#L20)

```c
#define DNR_MAX_DOMAIN_ENTRIES
```

---

<a id="dnr_max_ext_path"></a>

### `DNR_MAX_EXT_PATH`

`macro` | [include/dnr.h:21](../../include/dnr.h#L21)

```c
#define DNR_MAX_EXT_PATH
```

---
