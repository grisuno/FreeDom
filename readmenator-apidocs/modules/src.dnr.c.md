# `src/dnr.c`

> Source: [src/dnr.c:1](../../src/dnr.c#L1) | language `c` | coverage 29.0% | [API index](../index.md)

Within one priority: allow = allowAllRequests > block > upgradeScheme > redirect.

## Contents

- **Structs:** [`dlist`](#dlist), [`rule`](#rule), [`hkey`](#hkey), [`hindex`](#hindex), [`dnr_engine`](#dnr_engine), [`modhits`](#modhits), [`ctx`](#ctx), [`best`](#best)
- **Type Aliases:** [`n`](#n), [`priority`](#priority), [`h`](#h), [`n`](#n), [`rank`](#rank)
- **Functions:** [`dnr_type_from_name`](#dnr_type_from_name), [`dnr_new`](#dnr_new), [`dnr_rule_count`](#dnr_rule_count), [`dnr_free`](#dnr_free), [`dnr_add_rules`](#dnr_add_rules), [`dnr_finish`](#dnr_finish), [`dnr_url_filter_match`](#dnr_url_filter_match), [`dnr_decide`](#dnr_decide), [`dnr_decide_slow`](#dnr_decide_slow), [`dnr_redirect_paths`](#dnr_redirect_paths), [`dnr_header_ops`](#dnr_header_ops), [`dnr_header_ops_slow`](#dnr_header_ops_slow)
- **Macros:** [`DNR_MAX_EXTS`](#dnr_max_exts), [`DNR_MAX_REGEX_RULES`](#dnr_max_regex_rules), [`DNR_HOST_MAX`](#dnr_host_max), [`DNR_RULES_FILE`](#dnr_rules_file), [`DNR_MAX_HEADER_RULES`](#dnr_max_header_rules)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class n
    <<type_alias>> n
    class dlist
    <<struct>> dlist
    class priority
    <<type_alias>> priority
    class rule
    <<struct>> rule
    class h
    <<type_alias>> h
    class hkey
    <<struct>> hkey
    class hindex
    <<struct>> hindex
    class dnr_engine
    <<struct>> dnr_engine
    class n
    <<type_alias>> n
    class modhits
    <<struct>> modhits
    class ctx
    <<struct>> ctx
    class rank
    <<type_alias>> rank
    class best
    <<struct>> best
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_dnr_c__dnr_free(["dnr_free"])
    n_include_dnr_regex_h__drx_free["dnr_regex.drx_free"]
    n_src_dnr_c__dnr_add_rules(["dnr_add_rules"])
    n_include_json_lite_h__jsl_first["json_lite.jsl_first"]
    n_include_json_lite_h__jsl_free["json_lite.jsl_free"]
    n_include_json_lite_h__jsl_next["json_lite.jsl_next"]
    n_include_json_lite_h__jsl_parse["json_lite.jsl_parse"]
    n_include_json_lite_h__jsl_root["json_lite.jsl_root"]
    n_src_json_lite_c__jsl_type_of["json_lite.jsl_type_of"]
    n_src_dnr_c__dnr_free -.-> n_include_dnr_regex_h__drx_free
    n_src_dnr_c__dnr_add_rules -.-> n_include_dnr_regex_h__drx_free
    n_src_dnr_c__dnr_add_rules -.-> n_include_json_lite_h__jsl_first
    n_src_dnr_c__dnr_add_rules -.-> n_include_json_lite_h__jsl_free
    n_src_dnr_c__dnr_add_rules -.-> n_include_json_lite_h__jsl_next
    n_src_dnr_c__dnr_add_rules -.-> n_include_json_lite_h__jsl_parse
    n_src_dnr_c__dnr_add_rules -.-> n_include_json_lite_h__jsl_root
    n_src_dnr_c__dnr_add_rules -.-> n_src_json_lite_c__jsl_type_of
```

## Structs

<a id="dlist"></a>

### `dlist`

`struct` | [src/dnr.c:26](../../src/dnr.c#L26)

```c
typedef struct dlist { size_t off, n; } dlist; /* range in e->dom, sorted by string */
```

---

<a id="rule"></a>

### `rule`

`struct` | [src/dnr.c:28](../../src/dnr.c#L28)

```c
typedef struct rule
```

---

<a id="hkey"></a>

### `hkey`

`struct` | [src/dnr.c:41](../../src/dnr.c#L41)

```c
typedef struct hkey { uint64_t h; uint32_t rule; } hkey;
```

---

<a id="hindex"></a>

### `hindex`

`struct` | [src/dnr.c:43](../../src/dnr.c#L43)

```c
typedef struct hindex { hkey *k; size_t n, cap; } hindex;
```

---

<a id="dnr_engine"></a>

### `dnr_engine`

`struct` | [src/dnr.c:45](../../src/dnr.c#L45)

```c
struct dnr_engine
```

---

<a id="modhits"></a>

### `modhits`

`struct` `const` | [src/dnr.c:539](../../src/dnr.c#L539)

```c
typedef struct modhits { size_t n; const rule *r[DNR_MAX_HEADER_RULES]; } modhits;
```

---

<a id="ctx"></a>

### `ctx`

`struct` | [src/dnr.c:541](../../src/dnr.c#L541)

```c
typedef struct ctx
```

---

<a id="best"></a>

### `best`

`struct` `const` | [src/dnr.c:585](../../src/dnr.c#L585)

```c
typedef struct best { int set, prio, rank; const rule *r; } best;
```

---

## Type Aliases

<a id="n"></a>

### `n`

`type_alias` | [src/dnr.c:25](../../src/dnr.c#L25)

```c
typedef struct dlist { size_t off, n;
```

---

<a id="priority"></a>

### `priority`

`type_alias` | [src/dnr.c:27](../../src/dnr.c#L27)

```c
typedef struct rule { int id, ext, priority;
```

range in e->dom, sorted by string

---

<a id="h"></a>

### `h`

`type_alias` | [src/dnr.c:40](../../src/dnr.c#L40)

```c
typedef struct hkey { uint64_t h;
```

---

<a id="n"></a>

### `n`

`type_alias` | [src/dnr.c:538](../../src/dnr.c#L538)

```c
typedef struct modhits { size_t n;
```

modifyHeaders rules that can touch one request

---

<a id="rank"></a>

### `rank`

`type_alias` | [src/dnr.c:584](../../src/dnr.c#L584)

```c
typedef struct best { int set, prio, rank;
```

---

## Functions

<a id="dnr_type_from_name"></a>

### `dnr_type_from_name`

`function` | [src/dnr.c:67](../../src/dnr.c#L67)

```c
int dnr_type_from_name(const char *name)
```

Maps a resource type name ("script", "xmlhttprequest", ...) to dnr_type, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dnr_type_from_name`](#dnr_type_from_name) (include/dnr.h:91).

---

<a id="dnr_new"></a>

### `dnr_new`

`function` | [src/dnr.c:110](../../src/dnr.c#L110)

```c
dnr_engine *dnr_new(void)
```

**Returns:** `dnr_engine *`

---

<a id="dnr_rule_count"></a>

### `dnr_rule_count`

`function` | [src/dnr.c:112](../../src/dnr.c#L112)

```c
size_t dnr_rule_count(const dnr_engine *e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `dnr_engine *` |  |  |

**Returns:** `size_t`

---

<a id="dnr_free"></a>

### `dnr_free`

`function` | [src/dnr.c:116](../../src/dnr.c#L116)

```c
void dnr_free(dnr_engine *e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `dnr_engine *` |  |  |

*Calls:* [`drx_free`](include.dnr_regex.h.md#drx_free)

---

<a id="dnr_add_rules"></a>

### `dnr_add_rules`

`function` | [src/dnr.c:347](../../src/dnr.c#L347)

```c
long dnr_add_rules(dnr_engine *e, int ext, const char *json, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `dnr_engine *` |  |  |
| `ext` | `int` |  |  |
| `json` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `long`

*Calls:* [`drx_free`](include.dnr_regex.h.md#drx_free), [`jsl_first`](include.json_lite.h.md#jsl_first), [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_next`](include.json_lite.h.md#jsl_next), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dnr.c.md#llvmfuzzertestoneinput)

---

<a id="dnr_finish"></a>

### `dnr_finish`

`function` | [src/dnr.c:421](../../src/dnr.c#L421)

```c
int dnr_finish(dnr_engine *e)
```

Builds the indices; call once after the last dnr_add_rules.

Idempotent. 0 or -1 (OOM).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `dnr_engine *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dnr_finish`](#dnr_finish) (include/dnr.h:64).

---

<a id="dnr_url_filter_match"></a>

### `dnr_url_filter_match`

`function` | [src/dnr.c:521](../../src/dnr.c#L521)

```c
int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url)
```

Chrome's urlFilter match of filter against url (exposed for tests and the fuzz oracle).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `filter` | `char *` |  |  |
| `case_sensitive` | `int` |  |  |
| `url` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dnr_url_filter_match`](#dnr_url_filter_match) (include/dnr.h:88).

---

<a id="dnr_decide"></a>

### `dnr_decide`

`function` | [src/dnr.c:724](../../src/dnr.c#L724)

```c
dnr_result dnr_decide(const dnr_engine *e, const dnr_request *req)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `dnr_engine *` |  |  |
| `req` | `dnr_request *` |  |  |

**Returns:** `dnr_result`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dnr.c.md#llvmfuzzertestoneinput), [`wxs_net_route`](src.webext_store.c.md#wxs_net_route)

---

<a id="dnr_decide_slow"></a>

### `dnr_decide_slow`

`function` | [src/dnr.c:726](../../src/dnr.c#L726)

```c
dnr_result dnr_decide_slow(const dnr_engine *e, const dnr_request *req)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `dnr_engine *` |  |  |
| `req` | `dnr_request *` |  |  |

**Returns:** `dnr_result`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dnr.c.md#llvmfuzzertestoneinput)

---

<a id="dnr_redirect_paths"></a>

### `dnr_redirect_paths`

`function` | [src/dnr.c:728](../../src/dnr.c#L728)

```c
size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap)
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

> **Inherited:** Documentation from [`dnr_redirect_paths`](#dnr_redirect_paths) (include/dnr.h:82).

---

<a id="dnr_header_ops"></a>

### `dnr_header_ops`

`function` | [src/dnr.c:788](../../src/dnr.c#L788)

```c
size_t dnr_header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx, char *out, size_t cap)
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

> **Inherited:** Documentation from [`dnr_header_ops`](#dnr_header_ops) (include/dnr.h:75).

---

<a id="dnr_header_ops_slow"></a>

### `dnr_header_ops_slow`

`function` | [src/dnr.c:793](../../src/dnr.c#L793)

```c
size_t dnr_header_ops_slow(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx, char *out, size_t cap)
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

---

## Macros

<a id="dnr_max_exts"></a>

### `DNR_MAX_EXTS`

`macro` | [src/dnr.c:12](../../src/dnr.c#L12)

```c
#define DNR_MAX_EXTS
```

---

<a id="dnr_max_regex_rules"></a>

### `DNR_MAX_REGEX_RULES`

`macro` | [src/dnr.c:13](../../src/dnr.c#L13)

```c
#define DNR_MAX_REGEX_RULES
```

---

<a id="dnr_host_max"></a>

### `DNR_HOST_MAX`

`macro` | [src/dnr.c:14](../../src/dnr.c#L14)

```c
#define DNR_HOST_MAX
```

across extensions; Chrome allows 1000 per extension

---

<a id="dnr_rules_file"></a>

### `DNR_RULES_FILE`

`macro` | [src/dnr.c:15](../../src/dnr.c#L15)

```c
#define DNR_RULES_FILE
```

---

<a id="dnr_max_header_rules"></a>

### `DNR_MAX_HEADER_RULES`

`macro` | [src/dnr.c:537](../../src/dnr.c#L537)

```c
#define DNR_MAX_HEADER_RULES
```

---
