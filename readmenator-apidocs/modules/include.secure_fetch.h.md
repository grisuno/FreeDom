# `include/secure_fetch.h`

> Source: [include/secure_fetch.h:1](../../include/secure_fetch.h#L1) | language `h` | coverage 51.9% | [API index](../index.md)

## Contents

- **Structs:** [`sf_chain_info`](#sf_chain_info), [`sf_config`](#sf_config), [`sf_response`](#sf_response)
- **Enums:** [`sf_status`](#sf_status), [`sf_policy`](#sf_policy), [`sf_proxy_type`](#sf_proxy_type)
- **Type Aliases:** [`policy`](#policy), [`status`](#status), [`sf_ws`](#sf_ws)
- **Functions:** [`validators`](#validators), [`sf_global_init`](#sf_global_init), [`EXCLUDED`](#excluded), [`sf_cookie_sent_for`](#sf_cookie_sent_for), [`sf_cookie_put`](#sf_cookie_put), [`sf_cookie_line_matches`](#sf_cookie_line_matches), [`sf_user_agent_or_default`](#sf_user_agent_or_default), [`sf_accept_language_or_default`](#sf_accept_language_or_default), [`sf_impersonate_kex_groups`](#sf_impersonate_kex_groups), [`sf_impersonate_tls13_ciphers`](#sf_impersonate_tls13_ciphers), [`skipped`](#skipped), [`sf_is_redirect_code`](#sf_is_redirect_code), [`sf_document_url`](#sf_document_url), [`sf_header_value`](#sf_header_value), [`bits`](#bits), [`sf_ws_fd`](#sf_ws_fd), [`sf_ws_close`](#sf_ws_close), [`connection`](#connection), [`sf_get`](#sf_get), [`sf_response_free`](#sf_response_free), [`exhausted`](#exhausted), [`left`](#left), [`sf_rcache_put`](#sf_rcache_put), [`sf_rcache_get`](#sf_rcache_get), [`sf_rcache_clear`](#sf_rcache_clear), [`sf_rcache_set_backing`](#sf_rcache_set_backing)
- **Macros:** [`SF_META_MAX`](#sf_meta_max), [`SF_RESPONSE_HEADERS_MAX`](#sf_response_headers_max), [`SF_HDR_CANCEL`](#sf_hdr_cancel), [`SF_DEFAULT_KEX_GROUPS`](#sf_default_kex_groups), [`SF_IMPERSONATE_KEX_GROUPS`](#sf_impersonate_kex_groups), [`SF_IMPERSONATE_TLS13_CIPHERS`](#sf_impersonate_tls13_ciphers), [`SF_IMPERSONATE_TLS12_CIPHERS`](#sf_impersonate_tls12_ciphers), [`SF_DEFAULT_USER_AGENT`](#sf_default_user_agent), [`SF_DEFAULT_MAX_BODY`](#sf_default_max_body), [`SF_DEFAULT_TIMEOUT_MS`](#sf_default_timeout_ms), [`SF_CONNECT_TIMEOUT_MS`](#sf_connect_timeout_ms), [`SF_SUBRESOURCE_TIMEOUT_MS`](#sf_subresource_timeout_ms), [`SF_DEFAULT_MAX_REDIRECTS`](#sf_default_max_redirects), [`SF_MAX_URL`](#sf_max_url), [`SF_WS_MAX_MESSAGE`](#sf_ws_max_message)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class sf_status
    <<enum>> sf_status
    class sf_policy
    <<enum>> sf_policy
    class sf_chain_info
    <<struct>> sf_chain_info
    class sf_proxy_type
    <<enum>> sf_proxy_type
    class policy
    <<type_alias>> policy
    class sf_config
    <<struct>> sf_config
    sf_config : rp_sanitize_request_headers()
    class status
    <<type_alias>> status
    class sf_response
    <<struct>> sf_response
    class sf_ws
    <<type_alias>> sf_ws
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_include_secure_fetch_h__SF_HDR_CANCEL(["SF_HDR_CANCEL"])
    n_include_req_meta_h__is["req_meta.is"]
    n_include_url_h__password["url.password"]
    n_include_secure_fetch_h__SF_HDR_CANCEL -.-> n_include_req_meta_h__is
    n_include_secure_fetch_h__SF_HDR_CANCEL -.-> n_include_url_h__password
```

## Structs

<a id="sf_chain_info"></a>

### `sf_chain_info`

`struct` | [include/secure_fetch.h:68](../../include/secure_fetch.h#L68)

```c
typedef struct sf_chain_info
```

Minimal view of the verified certificate chain, used by sf_check_chain_policy.

Kept as plain data so the policy check is a pure, directly testable function.

---

<a id="sf_config"></a>

### `sf_config`

`struct` | [include/secure_fetch.h:89](../../include/secure_fetch.h#L89)

```c
typedef struct sf_config
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`rp_sanitize_request_headers`](#sf_config-rp_sanitize_request_headers) | method |  |

<a id="sf_config-rp_sanitize_request_headers"></a>

#### `sf_config.rp_sanitize_request_headers`

`method` | [include/secure_fetch.h:127](../../include/secure_fetch.h#L127)

```c
* rp_sanitize_request_headers ("Name: value\n" lines);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` | `"Name: value\n"` |  |  |

**Returns:** `*`

---

<a id="sf_response"></a>

### `sf_response`

`struct` | [include/secure_fetch.h:168](../../include/secure_fetch.h#L168)

```c
typedef struct sf_response
```

---

## Enums

<a id="sf_status"></a>

### `sf_status`

`enum` | [include/secure_fetch.h:25](../../include/secure_fetch.h#L25)

```c
typedef enum sf_status
```

Result codes.

SF_OK == 0; every other value is a hard failure.

---

<a id="sf_policy"></a>

### `sf_policy`

`enum` | [include/secure_fetch.h:48](../../include/secure_fetch.h#L48)

```c
typedef enum sf_policy
```

Post-quantum enforcement policy.

---

<a id="sf_proxy_type"></a>

### `sf_proxy_type`

`enum` | [include/secure_fetch.h:77](../../include/secure_fetch.h#L77)

```c
typedef enum sf_proxy_type
```

Socket-level anonymity proxy (Privacy by Default, Principle 3).

The realm router (net_realm) decides which one to use per request; secure_fetch just applies it.

---

## Type Aliases

<a id="policy"></a>

### `policy`

`type_alias` | [include/secure_fetch.h:88](../../include/secure_fetch.h#L88)

```c
typedef struct sf_config { sf_policy policy;
```

sf_config.hdr_cb: do not send it

---

<a id="status"></a>

### `status`

`type_alias` | [include/secure_fetch.h:167](../../include/secure_fetch.h#L167)

```c
typedef struct sf_response { sf_status status;
```

---

<a id="sf_ws"></a>

### `sf_ws`

`type_alias` | [include/secure_fetch.h:374](../../include/secure_fetch.h#L374)

```c
typedef struct sf_ws sf_ws;
```

per-message cap (anti-DoS)

---

## Functions

<a id="validators"></a>

### `validators`

`function` | [include/secure_fetch.h:19](../../include/secure_fetch.h#L19)

```c
* The security logic lives in pure validators (no I/O);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `O` | `no I/` |  |  |

**Returns:** `* The security logic lives in pure`

---

<a id="sf_global_init"></a>

### `sf_global_init`

`function` | [include/secure_fetch.h:267](../../include/secure_fetch.h#L267)

```c
void sf_global_init(void);
```

Initialises process-global transport state (libcurl/OpenSSL) once, from the main thread, before any concurrent sf_get/sf_post. libcurl's implicit init on first use is NOT thread-safe, so an orchestrator that fetches from worker threads MUST call this first.

Idempotent; safe to call more than once. A single-threaded caller need not call it. There is intentionally no cleanup: it would race in-flight fetches at shutdown, and the OS reclaims everything on exit.

---

<a id="excluded"></a>

### `EXCLUDED`

`function` | [include/secure_fetch.h:273](../../include/secure_fetch.h#L273)

```c
* cookies are EXCLUDED (network-only, never exposed to JS) and expired cookies skipped. * Only for a TRUSTED host (the caller gates on allow.conf AND js.conf). 0 on empty/error. */ size_t sf_cookie_he
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `only` | `network-` |  |  |
| `JS` | `never exposed to` |  |  |

**Returns:** `* cookies are`

---

<a id="sf_cookie_sent_for"></a>

### `sf_cookie_sent_for`

`function` | [include/secure_fetch.h:278](../../include/secure_fetch.h#L278)

```c
size_t sf_cookie_sent_for(const char *url, char *out, size_t outsz);
```

The Cookie header url's request carries, HttpOnly ones included: for the extensions, never a page.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="sf_cookie_put"></a>

### `sf_cookie_put`

`function` | [include/secure_fetch.h:283](../../include/secure_fetch.h#L283)

```c
void sf_cookie_put(const char *url, const char *namevalue);
```

Injects a JS-set cookie ("name=value") into the shared jar, scoped to url's host, as if it arrived via Set-Cookie -- so a trusted page's document.cookie writes reach the next request. namevalue past the first ';' (attributes) is ignored.

No-op on malformed input.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `namevalue` | `char *` |  |  |

---

<a id="sf_cookie_line_matches"></a>

### `sf_cookie_line_matches`

`function` | [include/secure_fetch.h:288](../../include/secure_fetch.h#L288)

```c
int sf_cookie_line_matches(const char *line, const char *host, const char *path, long now, char *out, size_t outsz);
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

---

<a id="sf_user_agent_or_default"></a>

### `sf_user_agent_or_default`

`function` `const` | [include/secure_fetch.h:297](../../include/secure_fetch.h#L297)

```c
const char *sf_user_agent_or_default(const char *ua);
```

Returns ua when it is a non-empty string, else SF_DEFAULT_USER_AGENT.

Pure: the single place that resolves the effective User-Agent, so the orchestrator never sends an empty header and the default lives in one tested spot.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ua` | `char *` |  |  |

**Returns:** `char *`

---

<a id="sf_accept_language_or_default"></a>

### `sf_accept_language_or_default`

`function` `const` | [include/secure_fetch.h:301](../../include/secure_fetch.h#L301)

```c
const char *sf_accept_language_or_default(const char *lang);
```

As sf_user_agent_or_default for Accept-Language.

Both refuse a value holding a control byte (a CR/LF would split the request): the default is sent instead, never the tainted string.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lang` | `char *` |  |  |

**Returns:** `char *`

---

<a id="sf_impersonate_kex_groups"></a>

### `sf_impersonate_kex_groups`

`function` `const` | [include/secure_fetch.h:305](../../include/secure_fetch.h#L305)

```c
const char *sf_impersonate_kex_groups(void);
```

The interim impersonation ClientHello strings (pure; single source of truth so the shaping is unit-testable without a live handshake).

Both are classical (no MLKEM).

**Returns:** `char *`

---

<a id="sf_impersonate_tls13_ciphers"></a>

### `sf_impersonate_tls13_ciphers`

`function` `const` | [include/secure_fetch.h:306](../../include/secure_fetch.h#L306)

```c
const char *sf_impersonate_tls13_ciphers(void);
```

**Returns:** `char *`

---

<a id="skipped"></a>

### `skipped`

`function` | [include/secure_fetch.h:326](../../include/secure_fetch.h#L326)

```c
* skipped (a classical key exchange is accepted);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `accepted` | `a classical key exchange is` |  |  |

**Returns:** `*`

---

<a id="sf_is_redirect_code"></a>

### `sf_is_redirect_code`

`function` | [include/secure_fetch.h:337](../../include/secure_fetch.h#L337)

```c
int sf_is_redirect_code(long http_code);
```

Nonzero only for HTTP redirect status codes (301, 302, 303, 307, 308).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `http_code` | `long` |  |  |

**Returns:** `int`

---

<a id="sf_document_url"></a>

### `sf_document_url`

`function` | [include/secure_fetch.h:343](../../include/secure_fetch.h#L343)

```c
int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap);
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

*Called by:* [`HL_JS_NAV_MAX`](src.freedom.c.md#hl_js_nav_max)

---

<a id="sf_header_value"></a>

### `sf_header_value`

`function` | [include/secure_fetch.h:354](../../include/secure_fetch.h#L354)

```c
int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz);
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

---

<a id="bits"></a>

### `bits`

`function` | [include/secure_fetch.h:391](../../include/secure_fetch.h#L391)

```c
* *flags receives CURLWS_* bits (text/binary/close/cont);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cont` | `text/binary/close/` |  |  |

**Returns:** `* *flags receives CURLWS_*`

---

<a id="sf_ws_fd"></a>

### `sf_ws_fd`

`function` | [include/secure_fetch.h:398](../../include/secure_fetch.h#L398)

```c
int sf_ws_fd(const sf_ws *ws);
```

The connection's socket for poll(), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ws` | `sf_ws *` |  |  |

**Returns:** `int`

---

<a id="sf_ws_close"></a>

### `sf_ws_close`

`function` | [include/secure_fetch.h:401](../../include/secure_fetch.h#L401)

```c
void sf_ws_close(sf_ws *ws);
```

Sends a close frame when possible and frees the connection.

NULL is a no-op.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ws` | `sf_ws *` |  |  |

---

<a id="connection"></a>

### `connection`

`function` | [include/secure_fetch.h:405](../../include/secure_fetch.h#L405)

```c
* on each connection (Zero Trust). Each target is re-validated and a downgrade * to http:// is refused. Exceeding max_redirects => SF_ERR_TOO_MANY_REDIRECTS. * On SF_OK, *out is the final response and
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Trust` | `Zero` |  |  |

**Returns:** `* on each`

---

<a id="sf_get"></a>

### `sf_get`

`function` | [include/secure_fetch.h:414](../../include/secure_fetch.h#L414)

```c
* sf_get (Zero Trust): an insecure POST is not representable. Does not follow * redirects (the caller inspects out->http_code / out->location and decides). * cfg == NULL => sf_config_default(). url ==
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Trust` | `Zero` |  |  |

**Returns:** `an insecure POST is not representable. Does not follow * redirects (the caller inspects out->http_code / out->location and decides). * cfg`

---

<a id="sf_response_free"></a>

### `sf_response_free`

`function` | [include/secure_fetch.h:425](../../include/secure_fetch.h#L425)

```c
void sf_response_free(sf_response *resp);
```

Idempotent; safe on a zero-initialised struct and safe to call twice.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `resp` | `sf_response *` |  |  |

*Called by:* [`HL_JS_NAV_MAX`](src.freedom.c.md#hl_js_nav_max), [`gets`](src.freedom.c.md#gets)

---

<a id="exhausted"></a>

### `exhausted`

`function` | [include/secure_fetch.h:436](../../include/secure_fetch.h#L436)

```c
* is exhausted (*next untouched). `allowlisted` enables the sovereignty rung. */ int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `untouched` | `*next` |  |  |

**Returns:** `* is`

---

<a id="left"></a>

### `left`

`function` | [include/secure_fetch.h:440](../../include/secure_fetch.h#L440)

```c
* POST only if it never left (request_sent 0): resending one that the server may already have * acted on spends a single-use token twice (a reCAPTCHA answer, a payment). */ int sf_may_resend(int idemp
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `request_sent` |  |  |  |

**Returns:** `resending one that the server may already have * acted on spends a single-use token twice (a reCAPTCHA answer, a payment). */ int sf_may_resend(int idemp`

---

<a id="sf_rcache_put"></a>

### `sf_rcache_put`

`function` | [include/secure_fetch.h:463](../../include/secure_fetch.h#L463)

```c
int sf_rcache_put(const char *from, const char *to, time_t now);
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

---

<a id="sf_rcache_get"></a>

### `sf_rcache_get`

`function` | [include/secure_fetch.h:464](../../include/secure_fetch.h#L464)

```c
int sf_rcache_get(const char *from, time_t now, char *out, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `from` | `char *` |  |  |
| `now` | `time_t` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="sf_rcache_clear"></a>

### `sf_rcache_clear`

`function` | [include/secure_fetch.h:465](../../include/secure_fetch.h#L465)

```c
void sf_rcache_clear(void);
```

1 on hit

---

<a id="sf_rcache_set_backing"></a>

### `sf_rcache_set_backing`

`function` | [include/secure_fetch.h:474](../../include/secure_fetch.h#L474)

```c
void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `load` | `sf_rcache_load_fn` |  |  |
| `save` | `sf_rcache_save_fn` |  |  |
| `ctx` | `void *` |  |  |

---

## Macros

<a id="sf_meta_max"></a>

### `SF_META_MAX`

`macro` | [include/secure_fetch.h:84](../../include/secure_fetch.h#L84)

```c
#define SF_META_MAX
```

Longest validator/cache-control value kept (longer ones are dropped, never truncated).

---

<a id="sf_response_headers_max"></a>

### `SF_RESPONSE_HEADERS_MAX`

`macro` | [include/secure_fetch.h:85](../../include/secure_fetch.h#L85)

```c
#define SF_RESPONSE_HEADERS_MAX
```

---

<a id="sf_hdr_cancel"></a>

### `SF_HDR_CANCEL`

`macro` | [include/secure_fetch.h:87](../../include/secure_fetch.h#L87)

```c
#define SF_HDR_CANCEL
```

*Calls:* [`is`](include.req_meta.h.md#is), [`password`](include.url.h.md#password)

---

<a id="sf_default_kex_groups"></a>

### `SF_DEFAULT_KEX_GROUPS`

`macro` | [include/secure_fetch.h:206](../../include/secure_fetch.h#L206)

```c
#define SF_DEFAULT_KEX_GROUPS
```

PQ-hybrid is preferred (listed first); classical groups are also offered so a non-PQ host completes the TLS 1.3 handshake and yields a clean SF_ERR_KEM_NOT_PQ under the strict policy (instead of an opaque handshake failure) — which lets the orchestrator offer the classical-KE navigability fallback.

Offering a classical group never weakens the strict policy: a classical *negotiated* group is still rejected by sf_check_group_is_pq.

---

<a id="sf_impersonate_kex_groups"></a>

### `SF_IMPERSONATE_KEX_GROUPS`

`macro` | [include/secure_fetch.h:215](../../include/secure_fetch.h#L215)

```c
#define SF_IMPERSONATE_KEX_GROUPS
```

Interim impersonation ClientHello shaping (OpenSSL, Hito TLS Fase 3).

A classical profile consistent with FP_USER_AGENT (Firefox): it DROPS X25519MLKEM768 (almost no shipping Firefox of our advertised version offers MLKEM, so offering it under that UA is the single loudest TLS tell) and orders the TLS 1.3 ciphersuites Firefox-style (AES-128-GCM, CHACHA20, AES-256-GCM). A Chrome ClientHello under a Firefox UA would be a NEW mismatch, so the interim matches the identity we already send; byte-exact Chrome JA3 is the BoringSSL helper (spec/tls_impersonate.md). Groups mirror Firefox 128's supported_groups order.

---

<a id="sf_impersonate_tls13_ciphers"></a>

### `SF_IMPERSONATE_TLS13_CIPHERS`

`macro` | [include/secure_fetch.h:216](../../include/secure_fetch.h#L216)

```c
#define SF_IMPERSONATE_TLS13_CIPHERS
```

---

<a id="sf_impersonate_tls12_ciphers"></a>

### `SF_IMPERSONATE_TLS12_CIPHERS`

`macro` | [include/secure_fetch.h:220](../../include/secure_fetch.h#L220)

```c
#define SF_IMPERSONATE_TLS12_CIPHERS
```

Firefox 128 TLS 1.2 ciphersuite list (OpenSSL names, in wire order).

OpenSSL's default advertises ~80 TLS 1.2 suites; Firefox advertises ~14, so restricting the list is the single biggest shrink of the JA3/JA4 cipher field toward the browser.

---

<a id="sf_default_user_agent"></a>

### `SF_DEFAULT_USER_AGENT`

`macro` | [include/secure_fetch.h:231](../../include/secure_fetch.h#L231)

```c
#define SF_DEFAULT_USER_AGENT
```

The default User-Agent IS the anti-fingerprinting identity (FP_USER_AGENT): it must match navigator.userAgent exactly and must not advertise "Freedom" (that is a unique fingerprint and a bot signal that breaks sites like Google).

Demoting the old "Freedom/0.1" to merely a brand string was deliberate; never reintroduce a product name here. The user can still override per session in the menu.

---

<a id="sf_default_max_body"></a>

### `SF_DEFAULT_MAX_BODY`

`macro` | [include/secure_fetch.h:232](../../include/secure_fetch.h#L232)

```c
#define SF_DEFAULT_MAX_BODY
```

---

<a id="sf_default_timeout_ms"></a>

### `SF_DEFAULT_TIMEOUT_MS`

`macro` | [include/secure_fetch.h:233](../../include/secure_fetch.h#L233)

```c
#define SF_DEFAULT_TIMEOUT_MS
```

---

<a id="sf_connect_timeout_ms"></a>

### `SF_CONNECT_TIMEOUT_MS`

`macro` | [include/secure_fetch.h:256](../../include/secure_fetch.h#L256)

```c
#define SF_CONNECT_TIMEOUT_MS
```

Connect deadline, and the shorter total budget a SUBRESOURCE gets.

These exist because a page is not one fetch. A document that names twenty
stylesheets, scripts and images pays the timeout of every one of them, and
with only a 30 s total timeout and NO connect deadline at all, a single
blackholed host burned the whole 30 s inside the TCP/TLS handshake -- twenty
of those is a page that takes minutes to appear. Measured on a real site:
1.5 s with no subresources, 32 s with author CSS, past 400 s with images.

SF_CONNECT_TIMEOUT_MS bounds only the handshake: a peer that has not
completed one in this long is not about to. It is deliberately generous
enough for a slow mobile link plus a Tor/I2P hop, which is why it is not
one or two seconds.

SF_SUBRESOURCE_TIMEOUT_MS is the total budget for a stylesheet, script or
image. A subresource is optional by construction -- the page renders without
it -- so waiting the document's full budget for one trades a guaranteed
delay for a possible improvement. The document itself keeps
SF_DEFAULT_TIMEOUT_MS: there is nothing to show without it.

---

<a id="sf_subresource_timeout_ms"></a>

### `SF_SUBRESOURCE_TIMEOUT_MS`

`macro` | [include/secure_fetch.h:257](../../include/secure_fetch.h#L257)

```c
#define SF_SUBRESOURCE_TIMEOUT_MS
```

---

<a id="sf_default_max_redirects"></a>

### `SF_DEFAULT_MAX_REDIRECTS`

`macro` | [include/secure_fetch.h:258](../../include/secure_fetch.h#L258)

```c
#define SF_DEFAULT_MAX_REDIRECTS
```

---

<a id="sf_max_url"></a>

### `SF_MAX_URL`

`macro` | [include/secure_fetch.h:259](../../include/secure_fetch.h#L259)

```c
#define SF_MAX_URL
```

---

<a id="sf_ws_max_message"></a>

### `SF_WS_MAX_MESSAGE`

`macro` | [include/secure_fetch.h:373](../../include/secure_fetch.h#L373)

```c
#define SF_WS_MAX_MESSAGE
```

---
