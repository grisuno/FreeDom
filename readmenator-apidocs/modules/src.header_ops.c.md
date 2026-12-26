# `src/header_ops.c`

> Source: [src/header_ops.c:1](../../src/header_ops.c#L1) | language `c` | coverage 70.0% | [API index](../index.md)

## Contents

- **Functions:** [`ho_allowed`](#ho_allowed), [`ho_add`](#ho_add), [`ho_next`](#ho_next), [`ho_removes`](#ho_removes), [`ho_merge`](#ho_merge), [`ho_apply`](#ho_apply), [`ho_value`](#ho_value), [`ho_cors_admits`](#ho_cors_admits)
- **Macros:** [`IN`](#in)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_header_ops_c__ho_allowed(["ho_allowed"])
    n_src_header_ops_c__IN(["IN"])
    n_src_header_ops_c__ho_add(["ho_add"])
    n_src_header_ops_c__ho_removes(["ho_removes"])
    n_src_header_ops_c__ho_next(["ho_next"])
    n_src_header_ops_c__ho_merge(["ho_merge"])
    n_src_header_ops_c__ho_apply(["ho_apply"])
    n_src_shims_dom_more_js__low["dom_more.low"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_header_ops_c__ho_value(["ho_value"])
    n_src_header_ops_c__ho_allowed --> n_src_header_ops_c__IN
    n_src_header_ops_c__ho_add --> n_src_header_ops_c__ho_allowed
    n_src_header_ops_c__ho_removes --> n_src_header_ops_c__ho_next
    n_src_header_ops_c__ho_merge --> n_src_header_ops_c__ho_next
    n_src_header_ops_c__ho_apply --> n_src_header_ops_c__ho_next
    n_src_header_ops_c__IN -.-> n_src_shims_dom_more_js__low
    n_src_header_ops_c__ho_add -.-> n_src_shims_dom_more_js__low
    n_src_header_ops_c__ho_add -.-> n_src_wamr_glue_c__memcpy
    n_src_header_ops_c__ho_merge -.-> n_src_wamr_glue_c__memcpy
    n_src_header_ops_c__ho_apply -.-> n_src_wamr_glue_c__memcpy
    n_src_header_ops_c__ho_value -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="ho_allowed"></a>

### `ho_allowed`

`function` | [src/header_ops.c:32](../../src/header_ops.c#L32)

```c
int ho_allowed(ho_side side, char op, const char *name, size_t len)
```

1 when an extension may apply op ('-', '=', '+') to header name on that side.

Never the headers that frame the message or route it; a request's Cookie can only be removed, a response's Set-Cookie not touched; append on a request only where Chrome allows it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `side` | `ho_side` |  |  |
| `op` | `char` |  |  |
| `name` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ho_allowed`](#ho_allowed) (include/header_ops.h:26).

*Calls:* [`IN`](#in)

*Called by:* [`ho_add`](#ho_add)

---

<a id="ho_add"></a>

### `ho_add`

`function` | [src/header_ops.c:44](../../src/header_ops.c#L44)

```c
int ho_add(char *block, size_t cap, ho_side side, char op, const char *name, size_t nl, const char *value, size_t vl)
```

Appends one operation to block (NUL-terminated, cap bytes). value is ignored for '-'.

0, or -1 when it is not allowed, malformed, or does not fit (the block is then unchanged).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `block` | `char *` |  |  |
| `cap` | `size_t` |  |  |
| `side` | `ho_side` |  |  |
| `op` | `char` |  |  |
| `name` | `char *` |  |  |
| `nl` | `size_t` |  |  |
| `value` | `char *` |  |  |
| `vl` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ho_add`](#ho_add) (include/header_ops.h:30).

*Calls:* [`ho_allowed`](#ho_allowed), [`low`](src.shims.dom_more.js.md#low), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="ho_next"></a>

### `ho_next`

`function` | [src/header_ops.c:67](../../src/header_ops.c#L67)

```c
int ho_next(const char **p, ho_op *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `char **` |  |  |
| `out` | `ho_op *` |  |  |

**Returns:** `int`

*Called by:* [`ho_apply`](#ho_apply), [`ho_merge`](#ho_merge), [`ho_removes`](#ho_removes)

---

<a id="ho_removes"></a>

### `ho_removes`

`function` | [src/header_ops.c:83](../../src/header_ops.c#L83)

```c
int ho_removes(const char *block, const char *name)
```

1 when block removes header name (lowercase).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `block` | `char *` |  |  |
| `name` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ho_removes`](#ho_removes) (include/header_ops.h:38).

*Calls:* [`ho_next`](#ho_next)

---

<a id="ho_merge"></a>

### `ho_merge`

`function` | [src/header_ops.c:89](../../src/header_ops.c#L89)

```c
void ho_merge(char *dst, size_t cap, const char *src, int same_ext)
```

Merges the operations of src into dst, the lower-priority ones: a header dst already removes is left alone, and one it sets or appends to only takes more appends, and only when same_ext.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `char *` |  |  |
| `cap` | `size_t` |  |  |
| `src` | `char *` |  |  |
| `same_ext` | `int` |  |  |

> **Inherited:** Documentation from [`ho_merge`](#ho_merge) (include/header_ops.h:35).

*Calls:* [`ho_next`](#ho_next), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="ho_apply"></a>

### `ho_apply`

`function` | [src/header_ops.c:118](../../src/header_ops.c#L118)

```c
char *ho_apply(const char *lines, const char *block)
```

The header lines ("Name: value\n") after block, in a new string; NULL when out of memory.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` | `char *` |  |  |
| `block` | `char *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`ho_apply`](#ho_apply) (include/header_ops.h:41).

*Calls:* [`ho_next`](#ho_next), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="ho_value"></a>

### `ho_value`

`function` | [src/header_ops.c:158](../../src/header_ops.c#L158)

```c
long ho_value(const char *lines, const char *name, char *out, size_t cap)
```

The value of header name (any case) in lines, copied to out.

Its length, or -1 when absent or longer than cap allows.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` | `char *` |  |  |
| `name` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`ho_value`](#ho_value) (include/header_ops.h:45).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="ho_cors_admits"></a>

### `ho_cors_admits`

`function` | [src/header_ops.c:175](../../src/header_ops.c#L175)

```c
int ho_cors_admits(const char *lines, const char *origin)
```

1 when the answer whose header lines these are lets origin read it without credentials (Fetch 4.10): exactly one Access-Control-Allow-Origin, "*" or that origin.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` | `char *` |  |  |
| `origin` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ho_cors_admits`](#ho_cors_admits) (include/header_ops.h:49).

---

## Macros

<a id="in"></a>

### `IN`

`macro` | [src/header_ops.c:20](../../src/header_ops.c#L20)

```c
#define IN(l, name, len)
```

*Calls:* [`low`](src.shims.dom_more.js.md#low)

*Called by:* [`ho_allowed`](#ho_allowed)

---
