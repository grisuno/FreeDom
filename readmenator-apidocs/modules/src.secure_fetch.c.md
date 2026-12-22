# `src/secure_fetch.c`

> Source: [src/secure_fetch.c:1](../../src/secure_fetch.c#L1) | language `c` | coverage 31.7% | [API index](../index.md)

## Contents

- **Structs:** [`body_sink`](#body_sink), [`tls_capture`](#tls_capture), [`fetch_ctx`](#fetch_ctx), [`sf_rcache_entry`](#sf_rcache_entry), [`sf_hop`](#sf_hop), [`sf_ws`](#sf_ws)
- **Type Aliases:** [`sink`](#sink), [`cfg`](#cfg)
- **Functions:** [`sf_global_init`](#sf_global_init), [`sf_cookie_line_matches`](#sf_cookie_line_matches), [`sf_cookie_header_for`](#sf_cookie_header_for), [`sf_cookie_sent_for`](#sf_cookie_sent_for), [`sf_cookie_put`](#sf_cookie_put), [`sf_config_default`](#sf_config_default), [`sf_user_agent_or_default`](#sf_user_agent_or_default), [`sf_accept_language_or_default`](#sf_accept_language_or_default), [`sf_impersonate_kex_groups`](#sf_impersonate_kex_groups), [`sf_impersonate_tls13_ciphers`](#sf_impersonate_tls13_ciphers), [`sf_validate_url`](#sf_validate_url), [`sf_check_tls_version`](#sf_check_tls_version), [`sf_check_group_is_pq`](#sf_check_group_is_pq), [`sf_check_chain_policy`](#sf_check_chain_policy), [`sf_enforce_policy`](#sf_enforce_policy), [`sf_is_redirect_code`](#sf_is_redirect_code), [`sf_document_url`](#sf_document_url), [`sf_header_value`](#sf_header_value), [`sf_parse_location_header`](#sf_parse_location_header), [`sf_resolve_redirect`](#sf_resolve_redirect), [`module`](#module), [`sf_response_free`](#sf_response_free), [`progress`](#progress), [`database`](#database), [`group`](#group), [`this`](#this), [`list`](#list), [`redirect`](#redirect), [`strcmp`](#strcmp), [`configuration`](#configuration), [`sf_get`](#sf_get), [`sf_post`](#sf_post), [`sf_rcache_clear`](#sf_rcache_clear), [`sf_rcache_set_backing`](#sf_rcache_set_backing), [`sf_rcache_put`](#sf_rcache_put), [`sf_rcache_get`](#sf_rcache_get), [`sf_get_follow`](#sf_get_follow), [`sf_ws_url_check`](#sf_ws_url_check), [`sf_ws_open`](#sf_ws_open), [`sf_ws_send`](#sf_ws_send), [`sf_ws_recv`](#sf_ws_recv), [`sf_ws_fd`](#sf_ws_fd), [`sf_ws_close`](#sf_ws_close), [`sf_may_resend`](#sf_may_resend), [`sf_fallback_policy`](#sf_fallback_policy), [`sf_get_follow_navigable`](#sf_get_follow_navigable), [`sf_post_navigable`](#sf_post_navigable), [`sf_request_navigable`](#sf_request_navigable)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source), [`SF_COOKIE_MAX`](#sf_cookie_max), [`SF_COOKIE_HEADER_MAX`](#sf_cookie_header_max), [`SF_GUARD_HOST_MAX`](#sf_guard_host_max), [`SF_RCACHE_SLOTS`](#sf_rcache_slots), [`SF_RCACHE_TTL_S`](#sf_rcache_ttl_s)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class body_sink
    <<struct>> body_sink
    class tls_capture
    <<struct>> tls_capture
    class sink
    <<type_alias>> sink
    class fetch_ctx
    <<struct>> fetch_ctx
    class sf_rcache_entry
    <<struct>> sf_rcache_entry
    class cfg
    <<type_alias>> cfg
    class sf_hop
    <<struct>> sf_hop
    class sf_ws
    <<struct>> sf_ws
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_secure_fetch_c__SF_COOKIE_HEADER_MAX(["SF_COOKIE_HEADER_MAX"])
    n_src_secure_fetch_c__sf_cookie_line_matches(["sf_cookie_line_matches"])
    n_src_secure_fetch_c__sf_enforce_policy(["sf_enforce_policy"])
    n_src_secure_fetch_c__sf_check_chain_policy(["sf_check_chain_policy"])
    n_src_secure_fetch_c__sf_check_group_is_pq(["sf_check_group_is_pq"])
    n_src_secure_fetch_c__sf_check_tls_version(["sf_check_tls_version"])
    n_src_secure_fetch_c__sf_rcache_get(["sf_rcache_get"])
    n_src_secure_fetch_c__strcmp(["strcmp"])
    n_src_secure_fetch_c__sf_get_follow(["sf_get_follow"])
    n_src_secure_fetch_c__sf_config_default(["sf_config_default"])
    n_src_secure_fetch_c__sf_ws_url_check(["sf_ws_url_check"])
    n_src_secure_fetch_c__sf_validate_url(["sf_validate_url"])
    n_src_secure_fetch_c__sf_ws_open(["sf_ws_open"])
    n_src_secure_fetch_c__sf_request_navigable(["sf_request_navigable"])
    n_src_secure_fetch_c__sf_get_follow_navigable(["sf_get_follow_navigable"])
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_gui_bui_flow_c__time["bui_flow.time"]
    n_src_url_c__url_validate_https["url.url_validate_https"]
    n_src_secure_fetch_c__sf_document_url(["sf_document_url"])
    n_src_secure_fetch_c__sf_header_value(["sf_header_value"])
    n_src_secure_fetch_c__sf_parse_location_header(["sf_parse_location_header"])
    n_src_secure_fetch_c__sf_resolve_redirect(["sf_resolve_redirect"])
    n_src_url_c__url_resolve_https["url.url_resolve_https"]
    n_src_secure_fetch_c__SF_COOKIE_HEADER_MAX --> n_src_secure_fetch_c__sf_cookie_line_matches
    n_src_secure_fetch_c__sf_enforce_policy --> n_src_secure_fetch_c__sf_check_chain_policy
    n_src_secure_fetch_c__sf_enforce_policy --> n_src_secure_fetch_c__sf_check_group_is_pq
    n_src_secure_fetch_c__sf_enforce_policy --> n_src_secure_fetch_c__sf_check_tls_version
    n_src_secure_fetch_c__sf_rcache_get --> n_src_secure_fetch_c__strcmp
    n_src_secure_fetch_c__sf_get_follow --> n_src_secure_fetch_c__sf_config_default
    n_src_secure_fetch_c__sf_ws_url_check --> n_src_secure_fetch_c__sf_validate_url
    n_src_secure_fetch_c__sf_ws_open --> n_src_secure_fetch_c__sf_config_default
    n_src_secure_fetch_c__sf_ws_open --> n_src_secure_fetch_c__sf_enforce_policy
    n_src_secure_fetch_c__sf_ws_open --> n_src_secure_fetch_c__sf_ws_url_check
    n_src_secure_fetch_c__sf_request_navigable --> n_src_secure_fetch_c__sf_get_follow_navigable
    n_src_secure_fetch_c__sf_request_navigable --> n_src_secure_fetch_c__strcmp
    n_src_secure_fetch_c__sf_cookie_line_matches -.-> n_src_css_color_c__strncmp
    n_src_secure_fetch_c__sf_cookie_line_matches -.-> n_src_wamr_glue_c__memcpy
    n_src_secure_fetch_c__SF_COOKIE_HEADER_MAX -.-> n_gui_bui_flow_c__time
    n_src_secure_fetch_c__SF_COOKIE_HEADER_MAX -.-> n_src_css_color_c__strncmp
    n_src_secure_fetch_c__SF_COOKIE_HEADER_MAX -.-> n_src_wamr_glue_c__memcpy
    n_src_secure_fetch_c__sf_validate_url -.-> n_src_url_c__url_validate_https
    n_src_secure_fetch_c__sf_document_url -.-> n_src_wamr_glue_c__memcpy
    n_src_secure_fetch_c__sf_header_value -.-> n_src_wamr_glue_c__memcpy
    n_src_secure_fetch_c__sf_parse_location_header -.-> n_src_wamr_glue_c__memcpy
    n_src_secure_fetch_c__sf_resolve_redirect -.-> n_src_url_c__url_resolve_https
    n_src_secure_fetch_c__sf_rcache_get -.-> n_src_wamr_glue_c__memcpy
    n_src_secure_fetch_c__sf_ws_url_check -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="body_sink"></a>

### `body_sink`

`struct` | [src/secure_fetch.c:518](../../src/secure_fetch.c#L518)

```c
typedef struct body_sink
```

---

<a id="tls_capture"></a>

### `tls_capture`

`struct` | [src/secure_fetch.c:531](../../src/secure_fetch.c#L531)

```c
typedef struct tls_capture
```

Snapshot of the negotiated TLS state. curl exposes the live SSL* only while a transfer is in progress (via CURLINFO_TLS_SSL_PTR); after curl_easy_perform returns, internals is NULL.

So we capture from inside the header/write callbacks and copy everything into owned storage, since SSL_get0_group_name / the chain pointers are only valid while the SSL object lives.

---

<a id="fetch_ctx"></a>

### `fetch_ctx`

`struct` | [src/secure_fetch.c:543](../../src/secure_fetch.c#L543)

```c
typedef struct fetch_ctx
```

---

<a id="sf_rcache_entry"></a>

### `sf_rcache_entry`

`struct` | [src/secure_fetch.c:1459](../../src/secure_fetch.c#L1459)

```c
typedef struct
```

---

<a id="sf_hop"></a>

### `sf_hop`

`struct` | [src/secure_fetch.c:1548](../../src/secure_fetch.c#L1548)

```c
typedef struct sf_hop
```

What a request carries from one redirect hop to the next.

---

<a id="sf_ws"></a>

### `sf_ws`

`struct` | [src/secure_fetch.c:1667](../../src/secure_fetch.c#L1667)

```c
struct sf_ws
```

---

## Type Aliases

<a id="sink"></a>

### `sink`

`type_alias` | [src/secure_fetch.c:542](../../src/secure_fetch.c#L542)

```c
typedef struct fetch_ctx { body_sink sink;
```

define SF_GUARD_HOST_MAX 256

---

<a id="cfg"></a>

### `cfg`

`type_alias` | [src/secure_fetch.c:1548](../../src/secure_fetch.c#L1548)

```c
typedef struct sf_hop { sf_config cfg;
```

What a request carries from one redirect hop to the next.

---

## Functions

<a id="sf_global_init"></a>

### `sf_global_init`

`function` | [src/secure_fetch.c:93](../../src/secure_fetch.c#L93)

```c
void sf_global_init(void)
```

Initialises process-global transport state (libcurl/OpenSSL) once, from the main thread, before any concurrent sf_get/sf_post. libcurl's implicit init on first use is NOT thread-safe, so an orchestrator that fetches from worker threads MUST call this first.

Idempotent; safe to call more than once. A single-threaded caller need not call it. There is intentionally no cleanup: it would race in-flight fetches at shutdown, and the OS reclaims everything on exit.

> **Inherited:** Documentation from [`sf_global_init`](#sf_global_init) (include/secure_fetch.h:267).

---

<a id="sf_cookie_line_matches"></a>

### `sf_cookie_line_matches`

`function` | [src/secure_fetch.c:114](../../src/secure_fetch.c#L114)

```c
int sf_cookie_line_matches(const char *line, const char *host, const char *path, long now, char *out, size_t outsz)
```

Pure: parses one CURLINFO_COOKIELIST Netscape line ("domain\\tflag\\tpath\\tsecure\\t expiry\\tname\\tvalue"); if the cookie applies to (host, path), is not HttpOnly and is unexpired at `now`, writes "name=value" to out (bounded) and returns 1, else 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line` | `char *` |  |  |
| `host` | `char *` |  |  |
| `path` | `char *` |  |  |
| `now` | `long` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sf_cookie_line_matches`](#sf_cookie_line_matches) (include/secure_fetch.h:288).

*Calls:* [`strncmp`](src.css_color.c.md#strncmp), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`SF_COOKIE_HEADER_MAX`](#sf_cookie_header_max)

---

<a id="sf_cookie_header_for"></a>

### `sf_cookie_header_for`

`function` | [src/secure_fetch.c:217](../../src/secure_fetch.c#L217)

```c
size_t sf_cookie_header_for(const char *url, char *out, size_t outsz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`seed_session_cookies`](gui.bui_fetch.c.md#seed_session_cookies)

---

<a id="sf_cookie_sent_for"></a>

### `sf_cookie_sent_for`

`function` | [src/secure_fetch.c:219](../../src/secure_fetch.c#L219)

```c
size_t sf_cookie_sent_for(const char *url, char *out, size_t outsz)
```

The Cookie header url's request carries, HttpOnly ones included: for the extensions, never a page.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`sf_cookie_sent_for`](#sf_cookie_sent_for) (include/secure_fetch.h:278).

---

<a id="sf_cookie_put"></a>

### `sf_cookie_put`

`function` | [src/secure_fetch.c:221](../../src/secure_fetch.c#L221)

```c
void sf_cookie_put(const char *url, const char *namevalue)
```

Injects a JS-set cookie ("name=value") into the shared jar, scoped to url's host, as if it arrived via Set-Cookie -- so a trusted page's document.cookie writes reach the next request. namevalue past the first ';' (attributes) is ignored.

No-op on malformed input.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `namevalue` | `char *` |  |  |

> **Inherited:** Documentation from [`sf_cookie_put`](#sf_cookie_put) (include/secure_fetch.h:283).

---

<a id="sf_config_default"></a>

### `sf_config_default`

`function` | [src/secure_fetch.c:242](../../src/secure_fetch.c#L242)

```c
sf_config sf_config_default(void)
```

**Returns:** `sf_config`

*Called by:* [`EXT_INITIATOR`](gui.bui_load.c.md#ext_initiator), [`ws_apply_ops`](gui.bui_nav.c.md#ws_apply_ops), [`HL_JS_NAV_MAX`](src.freedom.c.md#hl_js_nav_max), [`gets`](src.freedom.c.md#gets), [`sf_get_follow`](#sf_get_follow), [`sf_ws_open`](#sf_ws_open), [`wh_open_async`](src.ws_hub.c.md#wh_open_async)

---

<a id="sf_user_agent_or_default"></a>

### `sf_user_agent_or_default`

`function` `const` | [src/secure_fetch.c:279](../../src/secure_fetch.c#L279)

```c
const char *sf_user_agent_or_default(const char *ua)
```

Returns ua when it is a non-empty string, else SF_DEFAULT_USER_AGENT.

Pure: the single place that resolves the effective User-Agent, so the orchestrator never sends an empty header and the default lives in one tested spot.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ua` | `char *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`sf_user_agent_or_default`](#sf_user_agent_or_default) (include/secure_fetch.h:297).

---

<a id="sf_accept_language_or_default"></a>

### `sf_accept_language_or_default`

`function` `const` | [src/secure_fetch.c:283](../../src/secure_fetch.c#L283)

```c
const char *sf_accept_language_or_default(const char *lang)
```

As sf_user_agent_or_default for Accept-Language.

Both refuse a value holding a control byte (a CR/LF would split the request): the default is sent instead, never the tainted string.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lang` | `char *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`sf_accept_language_or_default`](#sf_accept_language_or_default) (include/secure_fetch.h:301).

---

<a id="sf_impersonate_kex_groups"></a>

### `sf_impersonate_kex_groups`

`function` `const` | [src/secure_fetch.c:287](../../src/secure_fetch.c#L287)

```c
const char *sf_impersonate_kex_groups(void)
```

The interim impersonation ClientHello strings (pure; single source of truth so the shaping is unit-testable without a live handshake).

Both are classical (no MLKEM).

**Returns:** `char *`

> **Inherited:** Documentation from [`sf_impersonate_kex_groups`](#sf_impersonate_kex_groups) (include/secure_fetch.h:305).

---

<a id="sf_impersonate_tls13_ciphers"></a>

### `sf_impersonate_tls13_ciphers`

`function` `const` | [src/secure_fetch.c:288](../../src/secure_fetch.c#L288)

```c
const char *sf_impersonate_tls13_ciphers(void)
```

**Returns:** `char *`

---

<a id="sf_validate_url"></a>

### `sf_validate_url`

`function` | [src/secure_fetch.c:292](../../src/secure_fetch.c#L292)

```c
sf_status sf_validate_url(const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |

**Returns:** `sf_status`

*Calls:* [`url_validate_https`](src.url.c.md#url_validate_https)

*Called by:* [`sf_ws_url_check`](#sf_ws_url_check)

---

<a id="sf_check_tls_version"></a>

### `sf_check_tls_version`

`function` | [src/secure_fetch.c:312](../../src/secure_fetch.c#L312)

```c
sf_status sf_check_tls_version(const char *negotiated_version)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `negotiated_version` | `char *` |  |  |

**Returns:** `sf_status`

*Called by:* [`sf_enforce_policy`](#sf_enforce_policy)

---

<a id="sf_check_group_is_pq"></a>

### `sf_check_group_is_pq`

`function` | [src/secure_fetch.c:317](../../src/secure_fetch.c#L317)

```c
sf_status sf_check_group_is_pq(const char *negotiated_group)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `negotiated_group` | `char *` |  |  |

**Returns:** `sf_status`

*Called by:* [`sf_enforce_policy`](#sf_enforce_policy)

---

<a id="sf_check_chain_policy"></a>

### `sf_check_chain_policy`

`function` | [src/secure_fetch.c:326](../../src/secure_fetch.c#L326)

```c
sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `chain` | `sf_chain_info *` |  |  |
| `policy` | `sf_policy` |  |  |

**Returns:** `sf_status`

*Called by:* [`sf_enforce_policy`](#sf_enforce_policy)

---

<a id="sf_enforce_policy"></a>

### `sf_enforce_policy`

`function` | [src/secure_fetch.c:336](../../src/secure_fetch.c#L336)

```c
sf_status sf_enforce_policy(const char *tls_version, const char *group, const sf_chain_info *chain, sf_policy policy)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tls_version` | `char *` |  |  |
| `group` | `char *` |  |  |
| `chain` | `sf_chain_info *` |  |  |
| `policy` | `sf_policy` |  |  |

**Returns:** `sf_status`

*Calls:* [`sf_check_chain_policy`](#sf_check_chain_policy), [`sf_check_group_is_pq`](#sf_check_group_is_pq), [`sf_check_tls_version`](#sf_check_tls_version)

*Called by:* [`sf_ws_open`](#sf_ws_open)

---

<a id="sf_is_redirect_code"></a>

### `sf_is_redirect_code`

`function` | [src/secure_fetch.c:376](../../src/secure_fetch.c#L376)

```c
int sf_is_redirect_code(long http_code)
```

Nonzero only for HTTP redirect status codes (301, 302, 303, 307, 308).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `http_code` | `long` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sf_is_redirect_code`](#sf_is_redirect_code) (include/secure_fetch.h:337).

---

<a id="sf_document_url"></a>

### `sf_document_url`

`function` | [src/secure_fetch.c:383](../../src/secure_fetch.c#L383)

```c
int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)
```

The URL a fetched document belongs to: where it finally came from, with the requested fragment when that URL has none.

Its origin, its permissions and its location are this URL's, never the requested one's (a redirect on a trusted host would lend its identity to any site). 1 = redirected, 0 = the requested document, -1 = unknown or does not fit (*out is ""): the caller must refuse it. Pure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `requested` | `char *` |  |  |
| `final_url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sf_document_url`](#sf_document_url) (include/secure_fetch.h:343).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="sf_header_value"></a>

### `sf_header_value`

`function` | [src/secure_fetch.c:396](../../src/secure_fetch.c#L396)

```c
int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)
```

Generic header-line reader for the cache validators: when header_line is `name:` (matched case-insensitively, name without the colon) copies the trimmed value to out and returns 1; 0 for another header, an empty value, or one that does not fit.

No I/O.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `header_line` | `char *` |  |  |
| `name` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sf_header_value`](#sf_header_value) (include/secure_fetch.h:354).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="sf_parse_location_header"></a>

### `sf_parse_location_header`

`function` | [src/secure_fetch.c:418](../../src/secure_fetch.c#L418)

```c
sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `header_line` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `sf_status`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="sf_resolve_redirect"></a>

### `sf_resolve_redirect`

`function` | [src/secure_fetch.c:436](../../src/secure_fetch.c#L436)

```c
sf_status sf_resolve_redirect(const char *base_url, const char *location, char *out, size_t outsz)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `base_url` | `char *` |  |  |
| `location` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `sf_status`

*Calls:* [`url_resolve_https`](src.url.c.md#url_resolve_https)

*Called by:* [`deliver_fetch_result`](gui.bui_events.c.md#deliver_fetch_result)

---

<a id="module"></a>

### `module`

`function` | [src/secure_fetch.c:441](../../src/secure_fetch.c#L441)

```c
* pure url module (DRY);
```

**Returns:** `* pure url`

---

<a id="sf_response_free"></a>

### `sf_response_free`

`function` | [src/secure_fetch.c:488](../../src/secure_fetch.c#L488)

```c
void sf_response_free(sf_response *resp)
```

Idempotent; safe on a zero-initialised struct and safe to call twice.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `resp` | `sf_response *` |  |  |

> **Inherited:** Documentation from [`sf_response_free`](#sf_response_free) (include/secure_fetch.h:425).

---

<a id="progress"></a>

### `progress`

`function` | [src/secure_fetch.c:527](../../src/secure_fetch.c#L527)

```c
* transfer is in progress (via CURLINFO_TLS_SSL_PTR);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CURLINFO_TLS_SSL_PTR` | `via` |  |  |

**Returns:** `* transfer is in`

---

<a id="database"></a>

### `database`

`function` | [src/secure_fetch.c:593](../../src/secure_fetch.c#L593)

```c
* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid handshake as unnamed and the * policy check rejects it -- exactly the sites doing TLS r
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `OpenSSL` | `OBJ_sn2nid returns 0 on 3.6` |  |  |

**Returns:** `* NID in the OBJ`

---

<a id="group"></a>

### `group`

`function` | [src/secure_fetch.c:607](../../src/secure_fetch.c#L607)

```c
* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `TLS` | `for both TLS 1.2 ECDHE and 1.3` |  |  |

**Returns:** `*`

---

<a id="this"></a>

### `this`

`function` | [src/secure_fetch.c:639](../../src/secure_fetch.c#L639)

```c
* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and causes false rejections. * If it is NULL (no group / not TLS 1.3 / no PFS), we copy ""
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `e. .` |  |  |
| `X25519` | `to " "` |  |  |

**Returns:** `* We must NOT hardcode`

---

<a id="list"></a>

### `list`

`function` | [src/secure_fetch.c:1056](../../src/secure_fetch.c#L1056)

```c
* group list (a test forcing a classical KE) is honoured. */ curl_easy_setopt(curl, CURLOPT_SSL_EC_CURVES, local->kex_groups);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `KE` | `a test forcing a classical` |  |  |

**Returns:** `* group`

---

<a id="redirect"></a>

### `redirect`

`function` | [src/secure_fetch.c:1105](../../src/secure_fetch.c#L1105)

```c
* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a * different orig...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `is` | `CURLOPT_UNRESTRICTED_AUTH 0` |  |  |

**Returns:** `*`

---

<a id="strcmp"></a>

### `strcmp`

`function` | [src/secure_fetch.c:1280](../../src/secure_fetch.c#L1280)

```c
&& strcmp(method, "PATCH") != 0)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `PATCH` |  |  |  |

**Returns:** `&&`

*Called by:* [`sf_rcache_get`](#sf_rcache_get), [`sf_request_navigable`](#sf_request_navigable)

---

<a id="configuration"></a>

### `configuration`

`function` | [src/secure_fetch.c:1330](../../src/secure_fetch.c#L1330)

```c
* configuration (version, curves, ciphers, verification) matches, and sf_enforce_policy still * runs on the live SSL* of EVERY response. The pool belongs to one thread (spec/xfer_loop.md). */ CURLcode
```

**Returns:** `*`

---

<a id="sf_get"></a>

### `sf_get`

`function` | [src/secure_fetch.c:1436](../../src/secure_fetch.c#L1436)

```c
sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `cfg` | `sf_config *` |  |  |
| `out` | `sf_response *` |  |  |

**Returns:** `sf_status`

---

<a id="sf_post"></a>

### `sf_post`

`function` | [src/secure_fetch.c:1440](../../src/secure_fetch.c#L1440)

```c
sf_status sf_post(const char *url, const sf_config *cfg, const void *body, size_t body_len, const char *content_type, sf_response *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `cfg` | `sf_config *` |  |  |
| `body` | `void *` |  |  |
| `body_len` | `size_t` |  |  |
| `content_type` | `char *` |  |  |
| `out` | `sf_response *` |  |  |

**Returns:** `sf_status`

---

<a id="sf_rcache_clear"></a>

### `sf_rcache_clear`

`function` | [src/secure_fetch.c:1470](../../src/secure_fetch.c#L1470)

```c
void sf_rcache_clear(void)
```

1 on hit

> **Inherited:** Documentation from [`sf_rcache_clear`](#sf_rcache_clear) (include/secure_fetch.h:465).

---

<a id="sf_rcache_set_backing"></a>

### `sf_rcache_set_backing`

`function` | [src/secure_fetch.c:1481](../../src/secure_fetch.c#L1481)

```c
void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `load` | `sf_rcache_load_fn` |  |  |
| `save` | `sf_rcache_save_fn` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="sf_rcache_put"></a>

### `sf_rcache_put`

`function` | [src/secure_fetch.c:1508](../../src/secure_fetch.c#L1508)

```c
int sf_rcache_put(const char *from, const char *to, time_t now)
```

Permanent-redirect memory: a 301/308 seen by sf_get_follow is remembered in RAM only (never on disk) for a day, so the same URL is not asked twice.

Remembering changes WHEN a redirect is learned, never what policy the target is fetched under.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `from` | `char *` |  |  |
| `to` | `char *` |  |  |
| `now` | `time_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sf_rcache_put`](#sf_rcache_put) (include/secure_fetch.h:463).

---

<a id="sf_rcache_get"></a>

### `sf_rcache_get`

`function` | [src/secure_fetch.c:1518](../../src/secure_fetch.c#L1518)

```c
int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `from` | `char *` |  |  |
| `now` | `time_t` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`strcmp`](#strcmp), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="sf_get_follow"></a>

### `sf_get_follow`

`function` | [src/secure_fetch.c:1583](../../src/secure_fetch.c#L1583)

```c
sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out, int max_redirects)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `cfg` | `sf_config *` |  |  |
| `out` | `sf_response *` |  |  |
| `max_redirects` | `int` |  |  |

**Returns:** `sf_status`

*Calls:* [`sf_config_default`](#sf_config_default)

*Called by:* [`HL_JS_NAV_MAX`](src.freedom.c.md#hl_js_nav_max)

---

<a id="sf_ws_url_check"></a>

### `sf_ws_url_check`

`function` | [src/secure_fetch.c:1674](../../src/secure_fetch.c#L1674)

```c
sf_status sf_ws_url_check(const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |

**Returns:** `sf_status`

*Calls:* [`sf_validate_url`](#sf_validate_url), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`sf_ws_open`](#sf_ws_open)

---

<a id="sf_ws_open"></a>

### `sf_ws_open`

`function` | [src/secure_fetch.c:1695](../../src/secure_fetch.c#L1695)

```c
sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `cfg` | `sf_config *` |  |  |
| `out` | `sf_ws **` |  |  |

**Returns:** `sf_status`

*Calls:* [`sf_config_default`](#sf_config_default), [`sf_enforce_policy`](#sf_enforce_policy), [`sf_ws_url_check`](#sf_ws_url_check)

---

<a id="sf_ws_send"></a>

### `sf_ws_send`

`function` | [src/secure_fetch.c:1754](../../src/secure_fetch.c#L1754)

```c
sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ws` | `sf_ws *` |  |  |
| `data` | `void *` |  |  |
| `len` | `size_t` |  |  |
| `binary` | `int` |  |  |

**Returns:** `sf_status`

*Called by:* [`wh_send`](src.ws_hub.c.md#wh_send)

---

<a id="sf_ws_recv"></a>

### `sf_ws_recv`

`function` | [src/secure_fetch.c:1777](../../src/secure_fetch.c#L1777)

```c
sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ws` | `sf_ws *` |  |  |
| `buf` | `void *` |  |  |
| `cap` | `size_t` |  |  |
| `got` | `size_t *` |  |  |
| `flags` | `int *` |  |  |
| `left` | `size_t *` |  |  |

**Returns:** `sf_status`

*Called by:* [`wh_on_readable`](src.ws_hub.c.md#wh_on_readable)

---

<a id="sf_ws_fd"></a>

### `sf_ws_fd`

`function` | [src/secure_fetch.c:1799](../../src/secure_fetch.c#L1799)

```c
int sf_ws_fd(const sf_ws *ws)
```

The connection's socket for poll(), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ws` | `sf_ws *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`sf_ws_fd`](#sf_ws_fd) (include/secure_fetch.h:398).

---

<a id="sf_ws_close"></a>

### `sf_ws_close`

`function` | [src/secure_fetch.c:1806](../../src/secure_fetch.c#L1806)

```c
void sf_ws_close(sf_ws *ws)
```

Sends a close frame when possible and frees the connection.

NULL is a no-op.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ws` | `sf_ws *` |  |  |

> **Inherited:** Documentation from [`sf_ws_close`](#sf_ws_close) (include/secure_fetch.h:401).

---

<a id="sf_may_resend"></a>

### `sf_may_resend`

`function` | [src/secure_fetch.c:1817](../../src/secure_fetch.c#L1817)

```c
int sf_may_resend(int idempotent, int request_sent)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idempotent` | `int` |  |  |
| `request_sent` | `int` |  |  |

**Returns:** `int`

---

<a id="sf_fallback_policy"></a>

### `sf_fallback_policy`

`function` | [src/secure_fetch.c:1821](../../src/secure_fetch.c#L1821)

```c
int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `failed` | `sf_status` |  |  |
| `tried` | `sf_policy` |  |  |
| `allowlisted` | `int` |  |  |
| `next` | `sf_policy *` |  |  |

**Returns:** `int`

---

<a id="sf_get_follow_navigable"></a>

### `sf_get_follow_navigable`

`function` | [src/secure_fetch.c:1884](../../src/secure_fetch.c#L1884)

```c
sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out, int *downgraded, int allowlisted)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `cfg` | `sf_config *` |  |  |
| `out` | `sf_response *` |  |  |
| `downgraded` | `int *` |  |  |
| `allowlisted` | `int` |  |  |

**Returns:** `sf_status`

*Called by:* [`fetch_follow_navigable`](gui.bui_load.c.md#fetch_follow_navigable), [`sf_request_navigable`](#sf_request_navigable)

---

<a id="sf_post_navigable"></a>

### `sf_post_navigable`

`function` | [src/secure_fetch.c:1889](../../src/secure_fetch.c#L1889)

```c
sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body, size_t body_len, const char *content_type, sf_response *out, int *downgraded, int allowlisted)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `cfg` | `sf_config *` |  |  |
| `body` | `void *` |  |  |
| `body_len` | `size_t` |  |  |
| `content_type` | `char *` |  |  |
| `out` | `sf_response *` |  |  |
| `downgraded` | `int *` |  |  |
| `allowlisted` | `int` |  |  |

**Returns:** `sf_status`

*Called by:* [`fetch_post_navigable`](gui.bui_load.c.md#fetch_post_navigable)

---

<a id="sf_request_navigable"></a>

### `sf_request_navigable`

`function` | [src/secure_fetch.c:1938](../../src/secure_fetch.c#L1938)

```c
sf_status sf_request_navigable(const char *url, sf_config *cfg, const char *method, const void *body, size_t body_len, sf_response *out, int *downgraded, int allowlisted)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `cfg` | `sf_config *` |  |  |
| `method` | `char *` |  |  |
| `body` | `void *` |  |  |
| `body_len` | `size_t` |  |  |
| `out` | `sf_response *` |  |  |
| `downgraded` | `int *` |  |  |
| `allowlisted` | `int` |  |  |

**Returns:** `sf_status`

*Calls:* [`rp_method_ok`](include.request_policy.h.md#rp_method_ok), [`sf_get_follow_navigable`](#sf_get_follow_navigable), [`strcmp`](#strcmp)

*Called by:* [`gets`](src.freedom.c.md#gets)

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/secure_fetch.c:12](../../src/secure_fetch.c#L12)

```c
#define _POSIX_C_SOURCE
```

---

<a id="sf_cookie_max"></a>

### `SF_COOKIE_MAX`

`macro` | [src/secure_fetch.c:184](../../src/secure_fetch.c#L184)

```c
#define SF_COOKIE_MAX
```

---

<a id="sf_cookie_header_max"></a>

### `SF_COOKIE_HEADER_MAX`

`macro` | [src/secure_fetch.c:185](../../src/secure_fetch.c#L185)

```c
#define SF_COOKIE_HEADER_MAX
```

name=value of one, as browsers cap it

*Calls:* [`time`](gui.bui_flow.c.md#time), [`strncmp`](src.css_color.c.md#strncmp), [`sf_cookie_line_matches`](#sf_cookie_line_matches), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="sf_guard_host_max"></a>

### `SF_GUARD_HOST_MAX`

`macro` | [src/secure_fetch.c:541](../../src/secure_fetch.c#L541)

```c
#define SF_GUARD_HOST_MAX
```

---

<a id="sf_rcache_slots"></a>

### `SF_RCACHE_SLOTS`

`macro` | [src/secure_fetch.c:1456](../../src/secure_fetch.c#L1456)

```c
#define SF_RCACHE_SLOTS
```

---

<a id="sf_rcache_ttl_s"></a>

### `SF_RCACHE_TTL_S`

`macro` | [src/secure_fetch.c:1457](../../src/secure_fetch.c#L1457)

```c
#define SF_RCACHE_TTL_S
```

---
