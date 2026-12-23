# `include/url.h`

> Source: [include/url.h:1](../../include/url.h#L1) | language `h` | coverage 47.6% | [API index](../index.md)

## Contents

- **Structs:** [`url_parts`](#url_parts)
- **Enums:** [`url_status`](#url_status), [`url_omni_kind`](#url_omni_kind), [`url_search_engine`](#url_search_engine)
- **Functions:** [`url_is_https`](#url_is_https), [`url_has_scheme`](#url_has_scheme), [`url_authority_len`](#url_authority_len), [`url_search_endpoint`](#url_search_endpoint), [`url_search_engine_name`](#url_search_engine_name), [`url_search_engine_host`](#url_search_engine_host), [`URL_ERR_NOT_HTTPS`](#url_err_not_https), [`path`](#path), [`url_file_path`](#url_file_path), [`url`](#url), [`url_split`](#url_split), [`password`](#password), [`url_is_extension`](#url_is_extension), [`none`](#none)
- **Macros:** [`URL_MAX_LEN`](#url_max_len), [`URL_SEARCH_ENDPOINT`](#url_search_endpoint)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class url_status
    <<enum>> url_status
    class url_omni_kind
    <<enum>> url_omni_kind
    class url_search_engine
    <<enum>> url_search_engine
    class url_parts
    <<struct>> url_parts
```

## Structs

<a id="url_parts"></a>

### `url_parts`

`struct` | [include/url.h:151](../../include/url.h#L151)

```c
typedef struct url_parts
```

Components of a validated absolute https URL, sliced for a JS location object.

Every field ALIASES the input url (not owned, valid while url is alive); lengths exclude any NUL. Absent components have length 0. pathname is the literal path span and is empty when the URL has no path (the location shim presents "" as "/").

---

## Enums

<a id="url_status"></a>

### `url_status`

`enum` | [include/url.h:32](../../include/url.h#L32)

```c
typedef enum url_status
```

---

<a id="url_omni_kind"></a>

### `url_omni_kind`

`enum` | [include/url.h:78](../../include/url.h#L78)

```c
typedef enum url_omni_kind
```

---

<a id="url_search_engine"></a>

### `url_search_engine`

`enum` | [include/url.h:101](../../include/url.h#L101)

```c
typedef enum url_search_engine
```

The search engines the omnibox can use (spec/url.md).

The profile stores the number, never a URL template: a typed query only ever goes to one of these literal https prefixes.

---

## Functions

<a id="url_is_https"></a>

### `url_is_https`

`function` | [include/url.h:42](../../include/url.h#L42)

```c
int url_is_https(const char *s);
```

Nonzero iff s begins (case-insensitively) with "https://" and the host is neither empty nor a leading '/'.

NULL => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_url.c.md#llvmfuzzertestoneinput), [`ln_resolve`](src.link_nav.c.md#ln_resolve)

---

<a id="url_has_scheme"></a>

### `url_has_scheme`

`function` | [include/url.h:46](../../include/url.h#L46)

```c
int url_has_scheme(const char *s);
```

Nonzero iff s begins with "<scheme>:" per RFC 3986 (ALPHA *( ALPHA / DIGIT / "+" / "-" / "." ) ":").

NULL => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`ln_resolve`](src.link_nav.c.md#ln_resolve), [`wxs_page_read`](src.webext_store.c.md#wxs_page_read)

---

<a id="url_authority_len"></a>

### `url_authority_len`

`function` | [include/url.h:51](../../include/url.h#L51)

```c
size_t url_authority_len(const char *url);
```

Length of "https://host[:port]" within a validated absolute https URL: the index of the first '/', '?' or '#' after the scheme (RFC 3986 3.2), or the whole length if there is none.

Assumes url passed url_validate_https.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |

**Returns:** `size_t`

---

<a id="url_search_endpoint"></a>

### `url_search_endpoint`

`function` `const` | [include/url.h:117](../../include/url.h#L117)

```c
const char *url_search_endpoint(url_search_engine e);
```

The query prefix, display name and host to trust of e; out of range => the default.

Never NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `url_search_engine` |  |  |

**Returns:** `char *`

---

<a id="url_search_engine_name"></a>

### `url_search_engine_name`

`function` `const` | [include/url.h:118](../../include/url.h#L118)

```c
const char *url_search_engine_name(url_search_engine e);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `url_search_engine` |  |  |

**Returns:** `char *`

---

<a id="url_search_engine_host"></a>

### `url_search_engine_host`

`function` `const` | [include/url.h:119](../../include/url.h#L119)

```c
const char *url_search_engine_host(url_search_engine e);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `url_search_engine` |  |  |

**Returns:** `char *`

---

<a id="url_err_not_https"></a>

### `URL_ERR_NOT_HTTPS`

`function` | [include/url.h:131](../../include/url.h#L131)

```c
* URL_ERR_NOT_HTTPS (out untouched);
```

**Returns:** `*`

---

<a id="path"></a>

### `path`

`function` | [include/url.h:137](../../include/url.h#L137)

```c
* absolute path ("file:///..."). NULL => 0. */ int url_is_file(const char *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `file` |  |  |  |

**Returns:** `* absolute`

---

<a id="url_file_path"></a>

### `url_file_path`

`function` `const` | [include/url.h:143](../../include/url.h#L143)

```c
const char *url_file_path(const char *s);
```

Returns the absolute filesystem path inside a "file:///path" URL (i.e. the "/path" part), or NULL when s is not a valid file:// URL.

The pointer aliases s (not owned).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `char *`

---

<a id="url"></a>

### `url`

`function` | [include/url.h:148](../../include/url.h#L148)

```c
* Every field ALIASES the input url (not owned, valid while url is alive);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `owned` | `not` |  |  |
| `alive` | `valid while url is` |  |  |

**Returns:** `* Every field ALIASES the input`

---

<a id="url_split"></a>

### `url_split`

`function` | [include/url.h:176](../../include/url.h#L176)

```c
* it for a network or storage decision: those take url_split (https-only). */ url_status url_split_location(const char *url, url_parts *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `only` | `https-` |  |  |

**Returns:** `* it for a network or storage decision: those take`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_js_dom.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_url.c.md#llvmfuzzertestoneinput)

---

<a id="password"></a>

### `password`

`function` | [include/url.h:182](../../include/url.h#L182)

```c
* username and password (owned, must be freed) into *username_out and * *password_out, and returns URL_OK. When there is no userinfo ("@") in the * URL, writes the original URL into out and sets *user
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `freed` | `must be` |  |  |

**Returns:** `* username and`

---

<a id="url_is_extension"></a>

### `url_is_extension`

`function` | [include/url.h:206](../../include/url.h#L206)

```c
int url_is_extension(const char *s);
```

moz-extension://<id>/path (spec/ext_background.md): an extension page's own package.

1 when s is such a URL with a non-empty authority.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`wxs_page_read`](src.webext_store.c.md#wxs_page_read)

---

<a id="none"></a>

### `none`

`function` | [include/url.h:227](../../include/url.h#L227)

```c
* that URL has none (Fetch 4.4). 1 = redirected, 0 = the requested document, -1 = unknown or does not * fit (*out is ""). Pure. */ int url_document(const char *requested, const char *final_url, char *
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Fetch` |  |  |  |

**Returns:** `* that URL has`

---

## Macros

<a id="url_max_len"></a>

### `URL_MAX_LEN`

`macro` | [include/url.h:30](../../include/url.h#L30)

```c
#define URL_MAX_LEN
```

Hard cap for any single URL the browser will act on.

Sized for the modern web: bundler URLs on real sites carry long query strings (e.g. google's /xjs/_/js/... approaches 3.5 KiB), so the classic 2 KiB ceiling silently rejected legitimate subresource fetches. 8 KiB matches the de-facto server limit (nginx large_client_header_buffers, Apache LimitRequestLine).

---

<a id="url_search_endpoint"></a>

### `URL_SEARCH_ENDPOINT`

`macro` | [include/url.h:76](../../include/url.h#L76)

```c
#define URL_SEARCH_ENDPOINT
```

The no-JS DuckDuckGo HTML endpoint (the percent-encoded query is appended).

It works without scripting, which is why it is the default search target.

---
