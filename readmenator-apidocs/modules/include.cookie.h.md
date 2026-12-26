# `include/cookie.h`

> Source: [include/cookie.h:1](../../include/cookie.h#L1) | language `h` | coverage 60.0% | [API index](../index.md)

## Contents

- **Structs:** [`ck_str`](#ck_str), [`ck_cookie`](#ck_cookie)
- **Type Aliases:** [`value`](#value)
- **Functions:** [`ck_from_script`](#ck_from_script), [`ck_from_response`](#ck_from_response), [`ck_make`](#ck_make), [`ck_parse_line`](#ck_parse_line), [`ck_line`](#ck_line), [`ck_applies`](#ck_applies), [`ck_expired`](#ck_expired), [`ck_shadowed`](#ck_shadowed), [`ck_same`](#ck_same), [`ck_clears`](#ck_clears), [`ck_date`](#ck_date), [`ck_document`](#ck_document)
- **Macros:** [`CK_MAX_PAIR`](#ck_max_pair), [`CK_MAX_LINE`](#ck_max_line), [`CK_MAX_ATTR`](#ck_max_attr), [`CK_EXPIRED`](#ck_expired)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class ck_str
    <<struct>> ck_str
    class value
    <<type_alias>> value
    class ck_cookie
    <<struct>> ck_cookie
```

## Structs

<a id="ck_str"></a>

### `ck_str`

`struct` `const` | [include/cookie.h:20](../../include/cookie.h#L20)

```c
typedef struct ck_str { const char *p; size_t n; } ck_str;
```

---

<a id="ck_cookie"></a>

### `ck_cookie`

`struct` | [include/cookie.h:25](../../include/cookie.h#L25)

```c
typedef struct ck_cookie
```

---

## Type Aliases

<a id="value"></a>

### `value`

`type_alias` | [include/cookie.h:24](../../include/cookie.h#L24)

```c
typedef struct ck_cookie { ck_str name, value;
```

---

## Functions

<a id="ck_from_script"></a>

### `ck_from_script`

`function` | [include/cookie.h:38](../../include/cookie.h#L38)

```c
int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie *out);
```

One document.cookie assignment on the document at host (lowercase) and path.

0 with *out filled (pointing into set, host and path), or -1 when the assignment is ignored.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `set` | `char *` |  |  |
| `host` | `char *` |  |  |
| `path` | `char *` |  |  |
| `now` | `long long` |  |  |
| `out` | `ck_cookie *` |  |  |

**Returns:** `int`

---

<a id="ck_from_response"></a>

### `ck_from_response`

`function` | [include/cookie.h:41](../../include/cookie.h#L41)

```c
int ck_from_response(const char *set, const char *host, const char *path, long long now, ck_cookie *out);
```

The same for a Set-Cookie value, which may be HttpOnly.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `set` | `char *` |  |  |
| `host` | `char *` |  |  |
| `path` | `char *` |  |  |
| `now` | `long long` |  |  |
| `out` | `ck_cookie *` |  |  |

**Returns:** `int`

---

<a id="ck_make"></a>

### `ck_make`

`function` | [include/cookie.h:45](../../include/cookie.h#L45)

```c
int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int http_only, long long expires, const char *host, const char *path, ck_cookie *out);
```

A cookie from its parts (the extensions' cookies.set), under the same rules but for HttpOnly. domain and path may be NULL: host-only, the default path.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `ck_str` |  |  |
| `value` | `ck_str` |  |  |
| `domain` | `char *` |  |  |
| `cpath` | `char *` |  |  |
| `secure` | `int` |  |  |
| `http_only` | `int` |  |  |
| `expires` | `long long` |  |  |
| `host` | `char *` |  |  |
| `path` | `char *` |  |  |
| `out` | `ck_cookie *` |  |  |

**Returns:** `int`

---

<a id="ck_parse_line"></a>

### `ck_parse_line`

`function` | [include/cookie.h:49](../../include/cookie.h#L49)

```c
int ck_parse_line(const char *line, ck_cookie *out);
```

One line of the jar (CURLINFO_COOKIELIST).

0, or -1 when it is not one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line` | `char *` |  |  |
| `out` | `ck_cookie *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_cookie.c.md#llvmfuzzertestoneinput)

---

<a id="ck_line"></a>

### `ck_line`

`function` | [include/cookie.h:52](../../include/cookie.h#L52)

```c
size_t ck_line(const ck_cookie *c, char *out, size_t cap);
```

The jar's line for c.

Its length, or 0 when it does not fit or cannot be written.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `ck_cookie *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="ck_applies"></a>

### `ck_applies`

`function` | [include/cookie.h:55](../../include/cookie.h#L55)

```c
int ck_applies(const ck_cookie *c, const char *host, const char *path);
```

1 when c is sent to host and path.

The expiry is ck_expired's.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `ck_cookie *` |  |  |
| `host` | `char *` |  |  |
| `path` | `char *` |  |  |

**Returns:** `int`

---

<a id="ck_expired"></a>

### `ck_expired`

`function` | [include/cookie.h:56](../../include/cookie.h#L56)

```c
int ck_expired(const ck_cookie *c, long long now);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `ck_cookie *` |  |  |
| `now` | `long long` |  |  |

**Returns:** `int`

---

<a id="ck_shadowed"></a>

### `ck_shadowed`

`function` | [include/cookie.h:59](../../include/cookie.h#L59)

```c
int ck_shadowed(const ck_cookie *c, const ck_cookie *old);
```

1 when a script writing c would replace old, an HttpOnly cookie: the write is ignored.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `ck_cookie *` |  |  |
| `old` | `ck_cookie *` |  |  |

**Returns:** `int`

---

<a id="ck_same"></a>

### `ck_same`

`function` | [include/cookie.h:60](../../include/cookie.h#L60)

```c
int ck_same(const ck_cookie *a, const ck_cookie *b);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `ck_cookie *` |  |  |
| `b` | `ck_cookie *` |  |  |

**Returns:** `int`

---

<a id="ck_clears"></a>

### `ck_clears`

`function` | [include/cookie.h:64](../../include/cookie.h#L64)

```c
unsigned ck_clears(const char *headers);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `headers` | `char *` |  |  |

**Returns:** `unsigned`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_cookie.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_resource_gate.c.md#llvmfuzzertestoneinput), [`storage_forget_note`](gui.bui_webreq.c.md#storage_forget_note)

---

<a id="ck_date"></a>

### `ck_date`

`function` | [include/cookie.h:67](../../include/cookie.h#L67)

```c
long long ck_date(const char *s, size_t n);
```

RFC 6265 5.1.1 cookie-date.

Seconds since the epoch (>= 0), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `long long`

---

<a id="ck_document"></a>

### `ck_document`

`function` | [include/cookie.h:71](../../include/cookie.h#L71)

```c
char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long long now, int http_only);
```

"name=value; ..." of the n jar lines for host and path: longest path first, no expired one; http_only 0: what a script may see. malloc'd ("" when none); NULL on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` | `char *const *` |  |  |
| `n` | `size_t` |  |  |
| `host` | `char *` |  |  |
| `path` | `char *` |  |  |
| `now` | `long long` |  |  |
| `http_only` | `int` |  |  |

**Returns:** `char *`

---

## Macros

<a id="ck_max_pair"></a>

### `CK_MAX_PAIR`

`macro` | [include/cookie.h:15](../../include/cookie.h#L15)

```c
#define CK_MAX_PAIR
```

---

<a id="ck_max_line"></a>

### `CK_MAX_LINE`

`macro` | [include/cookie.h:16](../../include/cookie.h#L16)

```c
#define CK_MAX_LINE
```

name + value, as browsers cap it

---

<a id="ck_max_attr"></a>

### `CK_MAX_ATTR`

`macro` | [include/cookie.h:17](../../include/cookie.h#L17)

```c
#define CK_MAX_ATTR
```

a Netscape line of the longest cookie taken

---

<a id="ck_expired"></a>

### `CK_EXPIRED`

`macro` | [include/cookie.h:18](../../include/cookie.h#L18)

```c
#define CK_EXPIRED
```

a longer path or domain is not taken

---
