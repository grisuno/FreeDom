# `src/csp_internal.h`

> Source: [src/csp_internal.h:1](../../src/csp_internal.h#L1) | language `h` | coverage 33.3% | [API index](../index.md)

The tokens of a serialized policy, shared by csp.c and csp_match.c.

## Contents

- **Structs:** [`span`](#span)
- **Functions:** [`is_ws`](#is_ws), [`lower`](#lower), [`starts`](#starts), [`is`](#is), [`next_part`](#next_part), [`next_token`](#next_token), [`find_directive`](#find_directive)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_csp_internal_h__starts(["starts"])
    n_src_csp_internal_h__lower(["lower"])
    n_src_csp_internal_h__next_token(["next_token"])
    n_src_csp_internal_h__is_ws(["is_ws"])
    n_src_csp_internal_h__find_directive(["find_directive"])
    n_src_csp_internal_h__is(["is"])
    n_src_csp_internal_h__next_part(["next_part"])
    n_src_csp_internal_h__starts --> n_src_csp_internal_h__lower
    n_src_csp_internal_h__next_token --> n_src_csp_internal_h__is_ws
    n_src_csp_internal_h__find_directive --> n_src_csp_internal_h__is
    n_src_csp_internal_h__find_directive --> n_src_csp_internal_h__next_part
    n_src_csp_internal_h__find_directive --> n_src_csp_internal_h__next_token
```

## Structs

<a id="span"></a>

### `span`

`struct` `const` | [src/csp_internal.h:8](../../src/csp_internal.h#L8)

```c
typedef struct span { const char *p; size_t n; } span;
```

---

## Functions

<a id="is_ws"></a>

### `is_ws`

`function` `inline` `static` | [src/csp_internal.h:10](../../src/csp_internal.h#L10)

```c
static inline int is_ws(char c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `char` |  |  |

**Returns:** `int`

*Called by:* [`next_token`](#next_token), [`cspm_from_headers`](src.csp_match.c.md#cspm_from_headers), [`CAR_TEXT_MAX`](src.css_atrule.c.md#car_text_max), [`cnt_parse_content`](src.css_counter.c.md#cnt_parse_content), [`cnt_parse_decls`](src.css_counter.c.md#cnt_parse_decls), [`cnt_parse_quotes`](src.css_counter.c.md#cnt_parse_quotes), [`cvr_collect_decls`](src.css_vars.c.md#cvr_collect_decls), [`IMG_LEN`](src.data_refs.c.md#img_len), [`dom_set_attribute`](src.dom.c.md#dom_set_attribute), [`ft_compile`](src.find_text.c.md#ft_compile), [`ft_search`](src.find_text.c.md#ft_search), [`PF_MAX_URL`](src.prefetch.c.md#pf_max_url) and 1 more

---

<a id="lower"></a>

### `lower`

`function` `inline` `static` | [src/csp_internal.h:12](../../src/csp_internal.h#L12)

```c
static inline char lower(char c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `char` |  |  |

**Returns:** `char`

*Called by:* [`starts`](#starts), [`du_base64_payload`](src.data_url.c.md#du_base64_payload), [`drx_search`](src.dnr_regex.c.md#drx_search), [`dt_scan`](src.doc_title.c.md#dt_scan), [`_POSIX_C_SOURCE`](src.ext_install.c.md#_posix_c_source), [`hb_check`](src.hostblock.c.md#hb_check), [`hb_is_allowlisted`](src.hostblock.c.md#hb_is_allowlisted), [`mst_add`](src.mse_store.c.md#mst_add), [`mst_find`](src.mse_store.c.md#mst_find), [`mst_remove`](src.mse_store.c.md#mst_remove), [`NR_MAX_HOST`](src.net_realm.c.md#nr_max_host), [`nr_classify_host`](src.net_realm.c.md#nr_classify_host) and 3 more

---

<a id="starts"></a>

### `starts`

`function` `inline` `static` | [src/csp_internal.h:14](../../src/csp_internal.h#L14)

```c
static inline int starts(span s, const char *lit)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `span` |  |  |
| `lit` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`lower`](#lower)

*Called by:* [`csp_headers_inline_attr_ok`](src.csp.c.md#csp_headers_inline_attr_ok), [`cspm_from_headers`](src.csp_match.c.md#cspm_from_headers), [`PREFIX`](src.sri.c.md#prefix)

---

<a id="is"></a>

### `is`

`function` `inline` `static` | [src/csp_internal.h:22](../../src/csp_internal.h#L22)

```c
static inline int is(span s, const char *lit)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `span` |  |  |
| `lit` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`find_directive`](#find_directive), [`frp_sandbox`](src.frame_policy.c.md#frp_sandbox)

---

<a id="next_part"></a>

### `next_part`

`function` `inline` `static` | [src/csp_internal.h:25](../../src/csp_internal.h#L25)

```c
static inline int next_part(span *rest, char sep, span *out)
```

The next piece of *rest up to sep; 0 when nothing is left.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rest` | `span *` |  |  |
| `sep` | `char` |  |  |
| `out` | `span *` |  |  |

**Returns:** `int`

*Called by:* [`csp_headers_inline_attr_ok`](src.csp.c.md#csp_headers_inline_attr_ok), [`csp_inline_attr_ok`](src.csp.c.md#csp_inline_attr_ok), [`find_directive`](#find_directive), [`cspm_from_headers`](src.csp_match.c.md#cspm_from_headers), [`frp_sandbox_csp`](src.frame_policy.c.md#frp_sandbox_csp)

---

<a id="next_token"></a>

### `next_token`

`function` `inline` `static` | [src/csp_internal.h:35](../../src/csp_internal.h#L35)

```c
static inline int next_token(span *rest, span *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rest` | `span *` |  |  |
| `out` | `span *` |  |  |

**Returns:** `int`

*Calls:* [`is_ws`](#is_ws)

*Called by:* [`find_directive`](#find_directive), [`frp_sandbox`](src.frame_policy.c.md#frp_sandbox), [`sri_ok`](src.sri.c.md#sri_ok)

---

<a id="find_directive"></a>

### `find_directive`

`function` `inline` `static` | [src/csp_internal.h:44](../../src/csp_internal.h#L44)

```c
static inline int find_directive(span policy, const char *const *names, span *out)
```

The first of names (NULL ended, most specific first) that policy declares; its sources in *out.

0 = none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `policy` | `span` |  |  |
| `names` | `char *const *` |  |  |
| `out` | `span *` |  |  |

**Returns:** `int`

*Calls:* [`is`](#is), [`next_part`](#next_part), [`next_token`](#next_token)

*Called by:* [`frp_sandbox_csp`](src.frame_policy.c.md#frp_sandbox_csp)

---
