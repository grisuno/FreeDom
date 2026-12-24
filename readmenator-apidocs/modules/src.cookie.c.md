# `src/cookie.c`

> Source: [src/cookie.c:1](../../src/cookie.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

## Contents

- **Functions:** [`ck_make`](#ck_make), [`ck_from_script`](#ck_from_script), [`ck_parse_line`](#ck_parse_line), [`ck_line`](#ck_line), [`ck_applies`](#ck_applies), [`ck_expired`](#ck_expired), [`ck_same`](#ck_same), [`ck_shadowed`](#ck_shadowed), [`ck_date`](#ck_date), [`ck_document`](#ck_document)
- **Macros:** [`IS`](#is)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_cookie_c__ck_from_script(["ck_from_script"])
    n_src_cookie_c__IS(["IS"])
    n_src_cookie_c__ck_date(["ck_date"])
    n_src_cookie_c__ck_make(["ck_make"])
    n_src_cookie_c__ck_parse_line(["ck_parse_line"])
    n_src_cookie_c__ck_shadowed(["ck_shadowed"])
    n_src_cookie_c__ck_same(["ck_same"])
    n_src_cookie_c__ck_document(["ck_document"])
    n_src_cookie_c__ck_applies(["ck_applies"])
    n_src_cookie_c__ck_expired(["ck_expired"])
    n_src_shims_xpath_js__starts["xpath.starts"]
    n_src_shims_platform_js__clean["platform.clean"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_include_gl_wire_h__glw_reply_seq["gl_wire.glw_reply.seq"]
    n_src_cookie_c__ck_from_script --> n_src_cookie_c__IS
    n_src_cookie_c__ck_from_script --> n_src_cookie_c__ck_date
    n_src_cookie_c__ck_from_script --> n_src_cookie_c__ck_make
    n_src_cookie_c__ck_parse_line --> n_src_cookie_c__IS
    n_src_cookie_c__ck_shadowed --> n_src_cookie_c__ck_same
    n_src_cookie_c__ck_document --> n_src_cookie_c__ck_applies
    n_src_cookie_c__ck_document --> n_src_cookie_c__ck_expired
    n_src_cookie_c__ck_document --> n_src_cookie_c__ck_parse_line
    n_src_cookie_c__IS -.-> n_src_shims_xpath_js__starts
    n_src_cookie_c__ck_make -.-> n_src_shims_platform_js__clean
    n_src_cookie_c__ck_make -.-> n_src_shims_xpath_js__starts
    n_src_cookie_c__ck_from_script -.-> n_src_shims_platform_js__clean
    n_src_cookie_c__ck_from_script -.-> n_src_shims_xpath_js__starts
    n_src_cookie_c__ck_from_script -.-> n_src_wamr_glue_c__memcpy
    n_src_cookie_c__ck_parse_line -.-> n_src_css_color_c__strncmp
    n_src_cookie_c__ck_same -.-> n_include_gl_wire_h__glw_reply_seq
    n_src_cookie_c__ck_document -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="ck_make"></a>

### `ck_make`

`function` | [src/cookie.c:67](../../src/cookie.c#L67)

```c
int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int http_only, long long expires, const char *host, const char *path, ck_cookie *out)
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

> **Inherited:** Documentation from [`ck_make`](#ck_make) (include/cookie.h:38).

*Calls:* [`clean`](src.shims.platform.js.md#clean), [`starts`](src.shims.xpath.js.md#starts)

*Called by:* [`ck_from_script`](#ck_from_script)

---

<a id="ck_from_script"></a>

### `ck_from_script`

`function` | [src/cookie.c:92](../../src/cookie.c#L92)

```c
int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie *out)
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

> **Inherited:** Documentation from [`ck_from_script`](#ck_from_script) (include/cookie.h:34).

*Calls:* [`IS`](#is), [`ck_date`](#ck_date), [`ck_make`](#ck_make), [`clean`](src.shims.platform.js.md#clean), [`starts`](src.shims.xpath.js.md#starts), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="ck_parse_line"></a>

### `ck_parse_line`

`function` | [src/cookie.c:140](../../src/cookie.c#L140)

```c
int ck_parse_line(const char *line, ck_cookie *out)
```

One line of the jar (CURLINFO_COOKIELIST).

0, or -1 when it is not one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line` | `char *` |  |  |
| `out` | `ck_cookie *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ck_parse_line`](#ck_parse_line) (include/cookie.h:42).

*Calls:* [`IS`](#is), [`strncmp`](src.css_color.c.md#strncmp)

*Called by:* [`ck_document`](#ck_document)

---

<a id="ck_line"></a>

### `ck_line`

`function` | [src/cookie.c:171](../../src/cookie.c#L171)

```c
size_t ck_line(const ck_cookie *c, char *out, size_t cap)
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

> **Inherited:** Documentation from [`ck_line`](#ck_line) (include/cookie.h:45).

---

<a id="ck_applies"></a>

### `ck_applies`

`function` | [src/cookie.c:183](../../src/cookie.c#L183)

```c
int ck_applies(const ck_cookie *c, const char *host, const char *path)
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

> **Inherited:** Documentation from [`ck_applies`](#ck_applies) (include/cookie.h:48).

*Called by:* [`ck_document`](#ck_document)

---

<a id="ck_expired"></a>

### `ck_expired`

`function` | [src/cookie.c:193](../../src/cookie.c#L193)

```c
int ck_expired(const ck_cookie *c, long long now)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `ck_cookie *` |  |  |
| `now` | `long long` |  |  |

**Returns:** `int`

*Called by:* [`ck_document`](#ck_document)

---

<a id="ck_same"></a>

### `ck_same`

`function` | [src/cookie.c:195](../../src/cookie.c#L195)

```c
int ck_same(const ck_cookie *a, const ck_cookie *b)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `ck_cookie *` |  |  |
| `b` | `ck_cookie *` |  |  |

**Returns:** `int`

*Calls:* [`glw_reply.seq`](include.gl_wire.h.md#glw_reply-seq)

*Called by:* [`ck_shadowed`](#ck_shadowed)

---

<a id="ck_shadowed"></a>

### `ck_shadowed`

`function` | [src/cookie.c:199](../../src/cookie.c#L199)

```c
int ck_shadowed(const ck_cookie *c, const ck_cookie *old)
```

1 when a script writing c would replace old, an HttpOnly cookie: the write is ignored.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `ck_cookie *` |  |  |
| `old` | `ck_cookie *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ck_shadowed`](#ck_shadowed) (include/cookie.h:52).

*Calls:* [`ck_same`](#ck_same)

---

<a id="ck_date"></a>

### `ck_date`

`function` | [src/cookie.c:242](../../src/cookie.c#L242)

```c
long long ck_date(const char *s, size_t n)
```

RFC 6265 5.1.1 cookie-date.

Seconds since the epoch (>= 0), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `long long`

> **Inherited:** Documentation from [`ck_date`](#ck_date) (include/cookie.h:56).

*Called by:* [`ck_from_script`](#ck_from_script)

---

<a id="ck_document"></a>

### `ck_document`

`function` | [src/cookie.c:270](../../src/cookie.c#L270)

```c
char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long long now, int http_only)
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

> **Inherited:** Documentation from [`ck_document`](#ck_document) (include/cookie.h:60).

*Calls:* [`ck_applies`](#ck_applies), [`ck_expired`](#ck_expired), [`ck_parse_line`](#ck_parse_line), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="is"></a>

### `IS`

`macro` | [src/cookie.c:17](../../src/cookie.c#L17)

```c
#define IS(a, lit)
```

*Calls:* [`starts`](src.shims.xpath.js.md#starts)

*Called by:* [`ck_from_script`](#ck_from_script), [`ck_parse_line`](#ck_parse_line)

---
