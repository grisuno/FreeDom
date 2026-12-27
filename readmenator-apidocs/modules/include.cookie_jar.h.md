# `include/cookie_jar.h`

> Source: [include/cookie_jar.h:1](../../include/cookie_jar.h#L1) | language `h` | coverage 60.0% | [API index](../index.md)

## Contents

- **Functions:** [`cj_site`](#cj_site), [`cj_url_parts`](#cj_url_parts), [`subresource`](#subresource), [`cj_foreign`](#cj_foreign), [`cj_attach`](#cj_attach), [`cj_take`](#cj_take), [`cj_forget`](#cj_forget), [`cj_cookies`](#cj_cookies)
- **Macros:** [`CJ_SITE_MAX`](#cj_site_max)

## Functions

<a id="cj_site"></a>

### `cj_site`

`function` | [include/cookie_jar.h:20](../../include/cookie_jar.h#L20)

```c
void cj_site(const char *url, const char *top, char out[CJ_SITE_MAX]);
```

The site whose jar a request for url uses: that of top, the page in the address bar; NULL = url is it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `top` | `char *` |  |  |
| `CJ_SITE_MAX` | `char out[ ]` |  |  |

*Called by:* [`sf_ws_open`](src.secure_fetch.c.md#sf_ws_open)

---

<a id="cj_url_parts"></a>

### `cj_url_parts`

`function` | [include/cookie_jar.h:23](../../include/cookie_jar.h#L23)

```c
int cj_url_parts(const char *url, char *host, size_t hostsz, char *path, size_t pathsz);
```

Host and path ("/" when empty) of an absolute url.

0, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `host` | `char *` |  |  |
| `hostsz` | `size_t` |  |  |
| `path` | `char *` |  |  |
| `pathsz` | `size_t` |  |  |

**Returns:** `int`

---

<a id="subresource"></a>

### `subresource`

`function` | [include/cookie_jar.h:26](../../include/cookie_jar.h#L26)

```c
* subresource (NULL = a top-level navigation);
```

**Returns:** `*`

---

<a id="cj_foreign"></a>

### `cj_foreign`

`function` | [include/cookie_jar.h:31](../../include/cookie_jar.h#L31)

```c
int cj_foreign(const char *url, const char *top, const char *asker, int alone);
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

*Called by:* [`sf_ws_open`](src.secure_fetch.c.md#sf_ws_open)

---

<a id="cj_attach"></a>

### `cj_attach`

`function` | [include/cookie_jar.h:36](../../include/cookie_jar.h#L36)

```c
int cj_attach(CURL *h, const char *jar, const char *url, ck_samesite may);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `CURL *` |  |  |
| `jar` | `char *` |  |  |
| `url` | `char *` |  |  |
| `may` | `ck_samesite` |  |  |

**Returns:** `int`

*Called by:* [`sf_ws_open`](src.secure_fetch.c.md#sf_ws_open)

---

<a id="cj_take"></a>

### `cj_take`

`function` | [include/cookie_jar.h:39](../../include/cookie_jar.h#L39)

```c
void cj_take(const char *jar, const char *url, const char *set_cookies, int how);
```

After the answer: its Set-Cookie values, one per line.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jar` | `char *` |  |  |
| `url` | `char *` |  |  |
| `set_cookies` | `char *` |  |  |
| `how` | `int` |  |  |

*Called by:* [`sf_ws_open`](src.secure_fetch.c.md#sf_ws_open)

---

<a id="cj_forget"></a>

### `cj_forget`

`function` | [include/cookie_jar.h:42](../../include/cookie_jar.h#L42)

```c
void cj_forget(const char *jar, const char *url);
```

Every cookie of url's site in one jar goes.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jar` | `char *` |  |  |
| `url` | `char *` |  |  |

---

<a id="cj_cookies"></a>

### `cj_cookies`

`function` | [include/cookie_jar.h:45](../../include/cookie_jar.h#L45)

```c
char *cj_cookies(const char *jar, const char *url, int http_only, ck_samesite may);
```

The Cookie header (http_only) or document.cookie of url in a jar; malloc'd, NULL when url has none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jar` | `char *` |  |  |
| `url` | `char *` |  |  |
| `http_only` | `int` |  |  |
| `may` | `ck_samesite` |  |  |

**Returns:** `char *`

---

## Macros

<a id="cj_site_max"></a>

### `CJ_SITE_MAX`

`macro` | [include/cookie_jar.h:17](../../include/cookie_jar.h#L17)

```c
#define CJ_SITE_MAX
```

---
