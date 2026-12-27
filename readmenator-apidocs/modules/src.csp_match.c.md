# `src/csp_match.c`

> Source: [src/csp_match.c:1](../../src/csp_match.c#L1) | language `c` | coverage 37.5% | [API index](../index.md)

## Contents

- **Structs:** [`url_parts`](#url_parts), [`url_ask`](#url_ask), [`inline_ask`](#inline_ask)
- **Type Aliases:** [`path`](#path), [`k`](#k), [`k`](#k)
- **Functions:** [`cspm_url_ok`](#cspm_url_ok), [`cspm_inline_ok`](#cspm_inline_ok), [`cspm_style_attr_ok`](#cspm_style_attr_ok), [`cspm_eval_ok`](#cspm_eval_ok), [`cspm_wasm_ok`](#cspm_wasm_ok), [`cspm_has_ancestors`](#cspm_has_ancestors), [`cspm_ancestor_ok`](#cspm_ancestor_ok), [`cspm_directive`](#cspm_directive), [`cspm_from_headers`](#cspm_from_headers)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class path
    <<type_alias>> path
    class url_parts
    <<struct>> url_parts
    class k
    <<type_alias>> k
    class url_ask
    <<struct>> url_ask
    class k
    <<type_alias>> k
    class inline_ask
    <<struct>> inline_ask
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_csp_match_c__cspm_from_headers(["cspm_from_headers"])
    n_src_csp_internal_h__is_ws["csp_internal.is_ws"]
    n_src_csp_internal_h__next_part["csp_internal.next_part"]
    n_src_csp_internal_h__starts["csp_internal.starts"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_csp_match_c__cspm_from_headers -.-> n_src_csp_internal_h__is_ws
    n_src_csp_match_c__cspm_from_headers -.-> n_src_csp_internal_h__next_part
    n_src_csp_match_c__cspm_from_headers -.-> n_src_csp_internal_h__starts
    n_src_csp_match_c__cspm_from_headers -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="url_parts"></a>

### `url_parts`

`struct` | [src/csp_match.c:11](../../src/csp_match.c#L11)

```c
typedef struct url_parts { span scheme, host, port, path; } url_parts;
```

---

<a id="url_ask"></a>

### `url_ask`

`struct` `const` | [src/csp_match.c:170](../../src/csp_match.c#L170)

```c
typedef struct url_ask { cspm_kind k; url_parts u, self; const cspm_asker *who; int redirected; } url_ask;
```

---

<a id="inline_ask"></a>

### `inline_ask`

`struct` `const` | [src/csp_match.c:196](../../src/csp_match.c#L196)

```c
typedef struct inline_ask { cspm_kind k; const char *s; size_t n; const cspm_asker *who; } inline_ask;
```

---

## Type Aliases

<a id="path"></a>

### `path`

`type_alias` | [src/csp_match.c:10](../../src/csp_match.c#L10)

```c
typedef struct url_parts { span scheme, host, port, path;
```

include "csp_internal.h" include "sri.h"

---

<a id="k"></a>

### `k`

`type_alias` | [src/csp_match.c:169](../../src/csp_match.c#L169)

```c
typedef struct url_ask { cspm_kind k;
```

---

<a id="k"></a>

### `k`

`type_alias` | [src/csp_match.c:195](../../src/csp_match.c#L195)

```c
typedef struct inline_ask { cspm_kind k;
```

---

## Functions

<a id="cspm_url_ok"></a>

### `cspm_url_ok`

`function` | [src/csp_match.c:187](../../src/csp_match.c#L187)

```c
int cspm_url_ok(const char *list, cspm_kind k, const char *url, const char *self, const cspm_asker *who, int redirected)
```

A request for url by the page at self. redirected: a path in a source no longer counts (CSP 3 7.6).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `char *` |  |  |
| `k` | `cspm_kind` |  |  |
| `url` | `char *` |  |  |
| `self` | `char *` |  |  |
| `who` | `cspm_asker *` |  |  |
| `redirected` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cspm_url_ok`](#cspm_url_ok) (include/csp_match.h:28).

---

<a id="cspm_inline_ok"></a>

### `cspm_inline_ok`

`function` | [src/csp_match.c:214](../../src/csp_match.c#L214)

```c
int cspm_inline_ok(const char *list, cspm_kind k, const char *s, size_t n, const cspm_asker *who)
```

An inline <script> or <style> (kind CSPM_SCRIPT or CSPM_STYLE) whose text is s[0..n).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `char *` |  |  |
| `k` | `cspm_kind` |  |  |
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `who` | `cspm_asker *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cspm_inline_ok`](#cspm_inline_ok) (include/csp_match.h:31).

---

<a id="cspm_style_attr_ok"></a>

### `cspm_style_attr_ok`

`function` | [src/csp_match.c:235](../../src/csp_match.c#L235)

```c
int cspm_style_attr_ok(const char *list, const char *s, size_t n)
```

The style="..." of an element, s[0..n).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `char *` |  |  |
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cspm_style_attr_ok`](#cspm_style_attr_ok) (include/csp_match.h:34).

---

<a id="cspm_eval_ok"></a>

### `cspm_eval_ok`

`function` | [src/csp_match.c:244](../../src/csp_match.c#L244)

```c
int cspm_eval_ok(const char *list)
```

eval, new Function, a timer given a string. / WebAssembly compilation.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cspm_eval_ok`](#cspm_eval_ok) (include/csp_match.h:37).

---

<a id="cspm_wasm_ok"></a>

### `cspm_wasm_ok`

`function` | [src/csp_match.c:245](../../src/csp_match.c#L245)

```c
int cspm_wasm_ok(const char *list)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `char *` |  |  |

**Returns:** `int`

---

<a id="cspm_has_ancestors"></a>

### `cspm_has_ancestors`

`function` | [src/csp_match.c:251](../../src/csp_match.c#L251)

```c
int cspm_has_ancestors(const char *list)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`frp_embed_ok`](src.frame_policy.c.md#frp_embed_ok)

---

<a id="cspm_ancestor_ok"></a>

### `cspm_ancestor_ok`

`function` | [src/csp_match.c:253](../../src/csp_match.c#L253)

```c
int cspm_ancestor_ok(const char *list, const char *ancestor, const char *self)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `char *` |  |  |
| `ancestor` | `char *` |  |  |
| `self` | `char *` |  |  |

**Returns:** `int`

---

<a id="cspm_directive"></a>

### `cspm_directive`

`function` `const` | [src/csp_match.c:260](../../src/csp_match.c#L260)

```c
const char *cspm_directive(cspm_kind k)
```

The directive that refuses k in list, for a message: "script-src", ...

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` | `cspm_kind` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`cspm_directive`](#cspm_directive) (include/csp_match.h:46).

---

<a id="cspm_from_headers"></a>

### `cspm_from_headers`

`function` | [src/csp_match.c:262](../../src/csp_match.c#L262)

```c
char *cspm_from_headers(const char *lines, int *bad)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` | `char *` |  |  |
| `bad` | `int *` |  |  |

**Returns:** `char *`

*Calls:* [`is_ws`](src.csp_internal.h.md#is_ws), [`next_part`](src.csp_internal.h.md#next_part), [`starts`](src.csp_internal.h.md#starts), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`HL_JS_NAV_MAX`](src.freedom.c.md#hl_js_nav_max)

---
