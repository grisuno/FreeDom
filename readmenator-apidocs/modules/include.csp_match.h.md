# `include/csp_match.h`

> Source: [include/csp_match.h:1](../../include/csp_match.h#L1) | language `h` | coverage 46.2% | [API index](../index.md)

## Contents

- **Structs:** [`cspm_asker`](#cspm_asker)
- **Enums:** [`cspm_kind`](#cspm_kind)
- **Functions:** [`cspm_url_ok`](#cspm_url_ok), [`cspm_inline_ok`](#cspm_inline_ok), [`cspm_style_attr_ok`](#cspm_style_attr_ok), [`cspm_eval_ok`](#cspm_eval_ok), [`cspm_wasm_ok`](#cspm_wasm_ok), [`ancestor`](#ancestor), [`cspm_ancestor_ok`](#cspm_ancestor_ok), [`cspm_directive`](#cspm_directive), [`memory`](#memory)
- **Macros:** [`CSPM_LIST_MAX`](#cspm_list_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class cspm_kind
    <<enum>> cspm_kind
    class cspm_asker
    <<struct>> cspm_asker
```

## Structs

<a id="cspm_asker"></a>

### `cspm_asker`

`struct` `const` | [include/csp_match.h:25](../../include/csp_match.h#L25)

```c
typedef struct cspm_asker { const char *nonce; int inserted; } cspm_asker;
```

The element that asks. nonce: its nonce, "" or NULL when none. inserted: a script put it there, the parser did not (what 'strict-dynamic' trusts).

---

## Enums

<a id="cspm_kind"></a>

### `cspm_kind`

`enum` | [include/csp_match.h:16](../../include/csp_match.h#L16)

```c
typedef enum cspm_kind
```

---

## Functions

<a id="cspm_url_ok"></a>

### `cspm_url_ok`

`function` | [include/csp_match.h:28](../../include/csp_match.h#L28)

```c
int cspm_url_ok(const char *list, cspm_kind k, const char *url, const char *self, const cspm_asker *who, int redirected);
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

---

<a id="cspm_inline_ok"></a>

### `cspm_inline_ok`

`function` | [include/csp_match.h:31](../../include/csp_match.h#L31)

```c
int cspm_inline_ok(const char *list, cspm_kind k, const char *s, size_t n, const cspm_asker *who);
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

---

<a id="cspm_style_attr_ok"></a>

### `cspm_style_attr_ok`

`function` | [include/csp_match.h:34](../../include/csp_match.h#L34)

```c
int cspm_style_attr_ok(const char *list, const char *s, size_t n);
```

The style="..." of an element, s[0..n).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `char *` |  |  |
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

---

<a id="cspm_eval_ok"></a>

### `cspm_eval_ok`

`function` | [include/csp_match.h:37](../../include/csp_match.h#L37)

```c
int cspm_eval_ok(const char *list);
```

eval, new Function, a timer given a string. / WebAssembly compilation.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`jcsp_install`](src.js_csp.c.md#jcsp_install)

---

<a id="cspm_wasm_ok"></a>

### `cspm_wasm_ok`

`function` | [include/csp_match.h:38](../../include/csp_match.h#L38)

```c
int cspm_wasm_ok(const char *list);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`jcsp_install`](src.js_csp.c.md#jcsp_install)

---

<a id="ancestor"></a>

### `ancestor`

`function` | [include/csp_match.h:41](../../include/csp_match.h#L41)

```c
* origin is ancestor ("null" = opaque: only a list that declares none) above the document at self. */ int cspm_has_ancestors(const char *list);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `null` |  | `opaque: only a list that declares none` |  |

**Returns:** `* origin is`

---

<a id="cspm_ancestor_ok"></a>

### `cspm_ancestor_ok`

`function` | [include/csp_match.h:43](../../include/csp_match.h#L43)

```c
int cspm_ancestor_ok(const char *list, const char *ancestor, const char *self);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `char *` |  |  |
| `ancestor` | `char *` |  |  |
| `self` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`frp_embed_ok`](src.frame_policy.c.md#frp_embed_ok)

---

<a id="cspm_directive"></a>

### `cspm_directive`

`function` `const` | [include/csp_match.h:46](../../include/csp_match.h#L46)

```c
const char *cspm_directive(cspm_kind k);
```

The directive that refuses k in list, for a message: "script-src", ...

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` | `cspm_kind` |  |  |

**Returns:** `char *`

---

<a id="memory"></a>

### `memory`

`function` | [include/csp_match.h:49](../../include/csp_match.h#L49)

```c
* memory (*bad = 1). A set longer than CSPM_LIST_MAX becomes one that shuts everything. */ char *cspm_from_headers(const char *lines, int *bad);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bad` |  | `1` |  |

**Returns:** `*`

*Called by:* [`DRX_NONE`](include.dnr_regex.h.md#drx_none)

---

## Macros

<a id="cspm_list_max"></a>

### `CSPM_LIST_MAX`

`macro` | [include/csp_match.h:21](../../include/csp_match.h#L21)

```c
#define CSPM_LIST_MAX
```

---
