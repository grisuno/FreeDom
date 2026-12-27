# `src/cookie_jar.c`

> Source: [src/cookie_jar.c:1](../../src/cookie_jar.c#L1) | language `c` | coverage 72.2% | [API index](../index.md)

--- ephemeral cookie jars (in-memory, zero persistence, Zero Knowledge) ---

## Contents

- **Structs:** [`jar_mark`](#jar_mark), [`cj_jar`](#cj_jar)
- **Functions:** [`cj_url_parts`](#cj_url_parts), [`cj_site`](#cj_site), [`sf_cookie_store`](#sf_cookie_store), [`cj_may_send`](#cj_may_send), [`cj_foreign`](#cj_foreign), [`cj_attach`](#cj_attach), [`cj_take`](#cj_take), [`cj_forget`](#cj_forget), [`cj_cookies`](#cj_cookies), [`sf_cookie_sent_for`](#sf_cookie_sent_for), [`sf_document_cookie`](#sf_document_cookie)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source), [`CJ_JARS_MAX`](#cj_jars_max), [`CJ_MARKS_MAX`](#cj_marks_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class jar_mark
    <<struct>> jar_mark
    class cj_jar
    <<struct>> cj_jar
    class cj_jar_site
    <<type_alias>> cj_jar_site
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_cookie_jar_c__cj_site(["cj_site"])
    n_src_cookie_jar_c__cj_url_parts(["cj_url_parts"])
    n_src_cookie_jar_c__sf_cookie_store(["sf_cookie_store"])
    n_src_cookie_jar_c__cj_may_send(["cj_may_send"])
    n_src_cookie_jar_c__cj_foreign(["cj_foreign"])
    n_src_cookie_jar_c__cj_attach(["cj_attach"])
    n_src_cookie_jar_c__cj_take(["cj_take"])
    n_src_cookie_jar_c__cj_forget(["cj_forget"])
    n_src_cookie_jar_c__cj_cookies(["cj_cookies"])
    n_src_cookie_jar_c__sf_cookie_sent_for(["sf_cookie_sent_for"])
    n_src_cookie_jar_c__sf_document_cookie(["sf_document_cookie"])
    n_include_url_h__url_split["url.url_split"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_include_request_policy_h__rp_site_of["request_policy.rp_site_of"]
    n_src_cookie_jar_c__cj_site --> n_src_cookie_jar_c__cj_url_parts
    n_src_cookie_jar_c__sf_cookie_store --> n_src_cookie_jar_c__cj_site
    n_src_cookie_jar_c__cj_may_send --> n_src_cookie_jar_c__cj_site
    n_src_cookie_jar_c__cj_foreign --> n_src_cookie_jar_c__cj_site
    n_src_cookie_jar_c__cj_attach --> n_src_cookie_jar_c__cj_url_parts
    n_src_cookie_jar_c__cj_take --> n_src_cookie_jar_c__cj_url_parts
    n_src_cookie_jar_c__cj_forget --> n_src_cookie_jar_c__cj_site
    n_src_cookie_jar_c__cj_cookies --> n_src_cookie_jar_c__cj_url_parts
    n_src_cookie_jar_c__sf_cookie_sent_for --> n_src_cookie_jar_c__cj_cookies
    n_src_cookie_jar_c__sf_cookie_sent_for --> n_src_cookie_jar_c__cj_may_send
    n_src_cookie_jar_c__sf_cookie_sent_for --> n_src_cookie_jar_c__cj_site
    n_src_cookie_jar_c__sf_document_cookie --> n_src_cookie_jar_c__cj_cookies
    n_src_cookie_jar_c__sf_document_cookie --> n_src_cookie_jar_c__cj_may_send
    n_src_cookie_jar_c__sf_document_cookie --> n_src_cookie_jar_c__cj_site
    n_src_cookie_jar_c__sf_document_cookie --> n_src_cookie_jar_c__cj_url_parts
    n_src_cookie_jar_c__cj_url_parts -.-> n_include_url_h__url_split
    n_src_cookie_jar_c__cj_url_parts -.-> n_src_wamr_glue_c__memcpy
    n_src_cookie_jar_c__cj_site -.-> n_include_request_policy_h__rp_site_of
    n_src_cookie_jar_c__cj_site -.-> n_src_wamr_glue_c__memcpy
    n_src_cookie_jar_c__sf_cookie_sent_for -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="jar_mark"></a>

### `jar_mark`

`struct` | [src/cookie_jar.c:22](../../src/cookie_jar.c#L22)

```c
typedef struct jar_mark { char *key; ck_samesite mode; } jar_mark; /* a cookie with SameSite: libcurl forgets it */
```

#include <stdlib.h> #include <string.h> #include <strings.h> #include <time.h> #include "request_policy.h" #include "secure_fetch.h" #include "url.h" /* --- ephemeral cookie jars (in-memory, zero persistence, Zero Knowledge) --- /* One share -- cookies and resolved names -- per site in the address bar (spec/cookie.md 4). define CJ_JARS_MAX 512u define CJ_MARKS_MAX 2048u

---

<a id="cj_jar"></a>

### `cj_jar`

`struct` | [src/cookie_jar.c:23](../../src/cookie_jar.c#L23)

```c
typedef struct cj_jar
```

a cookie with SameSite: libcurl forgets it

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`site`](#cj_jar-site) | type_alias | a cookie with SameSite: libcurl forgets it |

<a id="cj_jar-site"></a>

#### `cj_jar.site`

`type_alias` | [src/cookie_jar.c:23](../../src/cookie_jar.c#L23)

```c
typedef struct cj_jar { char site[CJ_SITE_MAX];
```

a cookie with SameSite: libcurl forgets it

---

## Functions

<a id="cj_url_parts"></a>

### `cj_url_parts`

`function` | [src/cookie_jar.c:53](../../src/cookie_jar.c#L53)

```c
int cj_url_parts(const char *url, char *host, size_t hostsz, char *path, size_t pathsz)
```

Extracts host + path from a validated https url into caller buffers (path defaults to "/").

Returns 0 on success, -1 on failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `host` | `char *` |  |  |
| `hostsz` | `size_t` |  |  |
| `path` | `char *` |  |  |
| `pathsz` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`url_split`](include.url.h.md#url_split), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`cj_attach`](#cj_attach), [`cj_cookies`](#cj_cookies), [`cj_site`](#cj_site), [`cj_take`](#cj_take), [`sf_document_cookie`](#sf_document_cookie)

---

<a id="cj_site"></a>

### `cj_site`

`function` | [src/cookie_jar.c:69](../../src/cookie_jar.c#L69)

```c
void cj_site(const char *url, const char *top, char out[CJ_SITE_MAX])
```

The site whose jar a request uses: the page in the address bar's, or its own when it is that page.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `top` | `char *` |  |  |
| `CJ_SITE_MAX` | `char out[ ]` |  |  |

*Calls:* [`rp_site_of`](include.request_policy.h.md#rp_site_of), [`cj_url_parts`](#cj_url_parts), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`cj_foreign`](#cj_foreign), [`cj_forget`](#cj_forget), [`cj_may_send`](#cj_may_send), [`sf_cookie_sent_for`](#sf_cookie_sent_for), [`sf_cookie_store`](#sf_cookie_store), [`sf_document_cookie`](#sf_document_cookie)

---

<a id="sf_cookie_store"></a>

### `sf_cookie_store`

`function` | [src/cookie_jar.c:217](../../src/cookie_jar.c#L217)

```c
int sf_cookie_store(const char *line)
```

Puts one jar line (cookie.h ck_parse_line) into the jar its own site has when visited.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sf_cookie_store`](#sf_cookie_store) (include/secure_fetch.h:306).

*Calls:* [`cj_site`](#cj_site)

---

<a id="cj_may_send"></a>

### `cj_may_send`

`function` | [src/cookie_jar.c:242](../../src/cookie_jar.c#L242)

```c
ck_samesite cj_may_send(const char *url, const char *top, const char *asker, const char *nav_from, const char *method)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `top` | `char *` |  |  |
| `asker` | `char *` |  |  |
| `nav_from` | `char *` |  |  |
| `method` | `char *` |  |  |

**Returns:** `ck_samesite`

*Calls:* [`cj_site`](#cj_site)

*Called by:* [`sf_cookie_sent_for`](#sf_cookie_sent_for), [`sf_document_cookie`](#sf_document_cookie), [`OPAQUE_ASKER`](src.secure_fetch.c.md#opaque_asker)

---

<a id="cj_foreign"></a>

### `cj_foreign`

`function` | [src/cookie_jar.c:256](../../src/cookie_jar.c#L256)

```c
int cj_foreign(const char *url, const char *top, const char *asker, int alone)
```

Nonzero: asker, inside the page top, is not of its site (or alone: opaque, or framed by a stranger) and wants something of that site.

It gets no cookie at all, for it can read the answer. Pure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `top` | `char *` |  |  |
| `asker` | `char *` |  |  |
| `alone` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cj_foreign`](#cj_foreign) (include/cookie_jar.h:31).

*Calls:* [`cj_site`](#cj_site)

---

<a id="cj_attach"></a>

### `cj_attach`

`function` | [src/cookie_jar.c:267](../../src/cookie_jar.c#L267)

```c
int cj_attach(CURL *h, const char *jar, const char *url, ck_samesite may)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `CURL *` |  |  |
| `jar` | `char *` |  |  |
| `url` | `char *` |  |  |
| `may` | `ck_samesite` |  |  |

**Returns:** `int`

*Calls:* [`cj_url_parts`](#cj_url_parts)

---

<a id="cj_take"></a>

### `cj_take`

`function` | [src/cookie_jar.c:280](../../src/cookie_jar.c#L280)

```c
void cj_take(const char *jar, const char *url, const char *set_cookies, int how)
```

After the answer: its Set-Cookie values, one per line.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jar` | `char *` |  |  |
| `url` | `char *` |  |  |
| `set_cookies` | `char *` |  |  |
| `how` | `int` |  |  |

> **Inherited:** Documentation from [`cj_take`](#cj_take) (include/cookie_jar.h:39).

*Calls:* [`cj_url_parts`](#cj_url_parts)

---

<a id="cj_forget"></a>

### `cj_forget`

`function` | [src/cookie_jar.c:293](../../src/cookie_jar.c#L293)

```c
void cj_forget(const char *jar, const char *url)
```

Every cookie of the site of url in one jar, whatever its host below it, path or HttpOnly.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jar` | `char *` |  |  |
| `url` | `char *` |  |  |

*Calls:* [`cj_site`](#cj_site)

---

<a id="cj_cookies"></a>

### `cj_cookies`

`function` | [src/cookie_jar.c:310](../../src/cookie_jar.c#L310)

```c
char *cj_cookies(const char *site, const char *url, int http_only, ck_samesite may)
```

The Cookie header (http_only) or document.cookie of url in a jar; malloc'd, NULL when url has none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `site` | `char *` |  |  |
| `url` | `char *` |  |  |
| `http_only` | `int` |  |  |
| `may` | `ck_samesite` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`cj_cookies`](#cj_cookies) (include/cookie_jar.h:45).

*Calls:* [`cj_url_parts`](#cj_url_parts)

*Called by:* [`sf_cookie_sent_for`](#sf_cookie_sent_for), [`sf_document_cookie`](#sf_document_cookie)

---

<a id="sf_cookie_sent_for"></a>

### `sf_cookie_sent_for`

`function` | [src/cookie_jar.c:320](../../src/cookie_jar.c#L320)

```c
size_t sf_cookie_sent_for(const char *url, const char *top, char *out, size_t outsz)
```

The Cookie header url's request carries, HttpOnly ones included: for the extensions, never a page.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `top` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`sf_cookie_sent_for`](#sf_cookie_sent_for) (include/secure_fetch.h:298).

*Calls:* [`cj_cookies`](#cj_cookies), [`cj_may_send`](#cj_may_send), [`cj_site`](#cj_site), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="sf_document_cookie"></a>

### `sf_document_cookie`

`function` | [src/cookie_jar.c:334](../../src/cookie_jar.c#L334)

```c
char *sf_document_cookie(const char *url, const char *top, const char *set)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `top` | `char *` |  |  |
| `set` | `char *` |  |  |

**Returns:** `char *`

*Calls:* [`cj_cookies`](#cj_cookies), [`cj_may_send`](#cj_may_send), [`cj_site`](#cj_site), [`cj_url_parts`](#cj_url_parts)

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/cookie_jar.c:1](../../src/cookie_jar.c#L1)

```c
#define _POSIX_C_SOURCE
```

---

<a id="cj_jars_max"></a>

### `CJ_JARS_MAX`

`macro` | [src/cookie_jar.c:20](../../src/cookie_jar.c#L20)

```c
#define CJ_JARS_MAX
```

One share -- cookies and resolved names -- per site in the address bar (spec/cookie.md 4).

---

<a id="cj_marks_max"></a>

### `CJ_MARKS_MAX`

`macro` | [src/cookie_jar.c:21](../../src/cookie_jar.c#L21)

```c
#define CJ_MARKS_MAX
```

---
