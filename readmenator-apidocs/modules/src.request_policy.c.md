# `src/request_policy.c`

> Source: [src/request_policy.c:1](../../src/request_policy.c#L1) | language `c` | coverage 72.7% | [API index](../index.md)

## Contents

- **Functions:** [`rp_host_of`](#rp_host_of), [`rp_site_of`](#rp_site_of), [`rp_same_site`](#rp_same_site), [`rp_evaluate`](#rp_evaluate), [`rp_sanitize_request_headers`](#rp_sanitize_request_headers), [`rp_headers_drop`](#rp_headers_drop), [`rp_method_ok`](#rp_method_ok), [`rp_redirect_to_get`](#rp_redirect_to_get)
- **Macros:** [`RP_MAX_HOST`](#rp_max_host), [`RP_MAX_LABELS`](#rp_max_labels)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_request_policy_c__rp_same_site(["rp_same_site"])
    n_src_request_policy_c__rp_host_of(["rp_host_of"])
    n_src_request_policy_c__rp_site_of(["rp_site_of"])
    n_src_request_policy_c__rp_evaluate(["rp_evaluate"])
    n_src_request_policy_c__RP_MAX_LABELS(["RP_MAX_LABELS"])
    n_src_csp_internal_h__lower["csp_internal.lower"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_request_policy_c__rp_sanitize_request_headers(["rp_sanitize_request_headers"])
    n_include_request_policy_h__rp_headers_have["request_policy.rp_headers_have"]
    n_src_request_policy_c__rp_same_site --> n_src_request_policy_c__rp_host_of
    n_src_request_policy_c__rp_same_site --> n_src_request_policy_c__rp_site_of
    n_src_request_policy_c__rp_evaluate --> n_src_request_policy_c__rp_host_of
    n_src_request_policy_c__rp_evaluate --> n_src_request_policy_c__rp_site_of
    n_src_request_policy_c__RP_MAX_LABELS -.-> n_src_csp_internal_h__lower
    n_src_request_policy_c__rp_host_of -.-> n_src_csp_internal_h__lower
    n_src_request_policy_c__rp_site_of -.-> n_src_csp_internal_h__lower
    n_src_request_policy_c__rp_site_of -.-> n_src_wamr_glue_c__memcpy
    n_src_request_policy_c__rp_sanitize_request_headers -.-> n_include_request_policy_h__rp_headers_have
    n_src_request_policy_c__rp_sanitize_request_headers -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="rp_host_of"></a>

### `rp_host_of`

`function` | [src/request_policy.c:76](../../src/request_policy.c#L76)

```c
int rp_host_of(const char *url, char *out, size_t out_size)
```

Lowercased host of an absolute URL into out.

Returns 0 on success, -1 if no host can be parsed or it does not fit in out.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `out_size` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`rp_host_of`](#rp_host_of) (include/request_policy.h:30).

*Calls:* [`lower`](src.csp_internal.h.md#lower)

*Called by:* [`rp_evaluate`](#rp_evaluate), [`rp_same_site`](#rp_same_site)

---

<a id="rp_site_of"></a>

### `rp_site_of`

`function` | [src/request_policy.c:102](../../src/request_policy.c#L102)

```c
int rp_site_of(const char *host, char *out, size_t out_size)
```

Registrable domain ("site") of a host into out (simplified public-suffix rule).

Returns 0 on success, -1 on empty host or insufficient buffer.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `host` | `char *` |  |  |
| `out` | `char *` |  |  |
| `out_size` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`rp_site_of`](#rp_site_of) (include/request_policy.h:34).

*Calls:* [`lower`](src.csp_internal.h.md#lower), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`rp_evaluate`](#rp_evaluate), [`rp_same_site`](#rp_same_site)

---

<a id="rp_same_site"></a>

### `rp_same_site`

`function` | [src/request_policy.c:134](../../src/request_policy.c#L134)

```c
int rp_same_site(const char *top_level_url, const char *request_url)
```

1 if both URLs share the same site, 0 otherwise (including parse failure).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `top_level_url` | `char *` |  |  |
| `request_url` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`rp_same_site`](#rp_same_site) (include/request_policy.h:37).

*Calls:* [`rp_host_of`](#rp_host_of), [`rp_site_of`](#rp_site_of)

---

<a id="rp_evaluate"></a>

### `rp_evaluate`

`function` | [src/request_policy.c:143](../../src/request_policy.c#L143)

```c
rp_decision rp_evaluate(const char *top_level_url, const char *request_url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `top_level_url` | `char *` |  |  |
| `request_url` | `char *` |  |  |

**Returns:** `rp_decision`

*Calls:* [`rp_host_of`](#rp_host_of), [`rp_site_of`](#rp_site_of)

*Called by:* [`rdp_image_decision`](src.render_policy.c.md#rdp_image_decision)

---

<a id="rp_sanitize_request_headers"></a>

### `rp_sanitize_request_headers`

`function` | [src/request_policy.c:197](../../src/request_policy.c#L197)

```c
int rp_sanitize_request_headers(const char *raw, char *out, size_t cap)
```

Filters the page-supplied header block `raw` ("Name: value" lines separated by '\n') into [`out`](src.web_request.c.md#out) (same format, '\n'-terminated lines, NUL-terminated) keeping ONLY headers a page may set: well-formed token name and a value free of control bytes, within the count/size caps, and not on the forbidden list (identity and framing headers the browser owns: Host, Cookie, Referer, User-Agent, Accept-Language, Accept-Encoding, Connection, Content-Length, Transfer-Encoding, TE, Upgrade, Expect, Date, DNT, Via, Origin, Sec-*, Proxy-*, X-HTTP-Method*, Access-Control-Request-*).

A repeated name keeps its first occurrence. Pure; fail-closed (anything doubtful is dropped, never rewritten). Returns the number of headers kept, or -1 on NULL/zero-capacity arguments.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `raw` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`rp_sanitize_request_headers`](#rp_sanitize_request_headers) (include/request_policy.h:57).

*Calls:* [`rp_headers_have`](include.request_policy.h.md#rp_headers_have), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="rp_headers_drop"></a>

### `rp_headers_drop`

`function` | [src/request_policy.c:247](../../src/request_policy.c#L247)

```c
void rp_headers_drop(char *lines, const char *name)
```

Removes every line of the sanitized block [`lines`](include.req_meta.h.md#lines) whose name is `name` (lowercase), in place.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` | `char *` |  |  |
| `name` | `char *` |  |  |

> **Inherited:** Documentation from [`rp_headers_drop`](#rp_headers_drop) (include/request_policy.h:60).

---

<a id="rp_method_ok"></a>

### `rp_method_ok`

`function` | [src/request_policy.c:263](../../src/request_policy.c#L263)

```c
int rp_method_ok(const char *m)
```

1 when m is a method a page may ask for: an HTTP token of at most RP_METHOD_MAX bytes that is not * CONNECT, TRACE or TRACK (Fetch 2.2.1). define RP_METHOD_MAX 32

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`rp_method_ok`](#rp_method_ok) (include/request_policy.h:65).

---

<a id="rp_redirect_to_get"></a>

### `rp_redirect_to_get`

`function` | [src/request_policy.c:274](../../src/request_policy.c#L274)

```c
int rp_redirect_to_get(long code, const char *method)
```

1 when a redirect with status code answers method by GET without a body (Fetch 4.4 step 12): 303 for anything but GET/HEAD, 301 and 302 for POST.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` | `long` |  |  |
| `method` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`rp_redirect_to_get`](#rp_redirect_to_get) (include/request_policy.h:69).

---

## Macros

<a id="rp_max_host"></a>

### `RP_MAX_HOST`

`macro` | [src/request_policy.c:17](../../src/request_policy.c#L17)

```c
#define RP_MAX_HOST
```

---

<a id="rp_max_labels"></a>

### `RP_MAX_LABELS`

`macro` | [src/request_policy.c:18](../../src/request_policy.c#L18)

```c
#define RP_MAX_LABELS
```

RFC 1035 maximum host length

*Calls:* [`lower`](src.csp_internal.h.md#lower)

---
