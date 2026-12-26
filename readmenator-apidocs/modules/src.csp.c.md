# `src/csp.c`

> Source: [src/csp.c:1](../../src/csp.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

## Contents

- **Functions:** [`csp_inline_attr_ok`](#csp_inline_attr_ok), [`csp_headers_inline_attr_ok`](#csp_headers_inline_attr_ok)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_csp_c__csp_headers_inline_attr_ok(["csp_headers_inline_attr_ok"])
    n_src_csp_c__csp_inline_attr_ok(["csp_inline_attr_ok"])
    n_src_csp_internal_h__next_part["csp_internal.next_part"]
    n_src_csp_internal_h__starts["csp_internal.starts"]
    n_src_csp_c__csp_headers_inline_attr_ok --> n_src_csp_c__csp_inline_attr_ok
    n_src_csp_c__csp_inline_attr_ok -.-> n_src_csp_internal_h__next_part
    n_src_csp_c__csp_headers_inline_attr_ok -.-> n_src_csp_internal_h__next_part
    n_src_csp_c__csp_headers_inline_attr_ok -.-> n_src_csp_internal_h__starts
```

## Functions

<a id="csp_inline_attr_ok"></a>

### `csp_inline_attr_ok`

`function` | [src/csp.c:25](../../src/csp.c#L25)

```c
int csp_inline_attr_ok(const char *list, size_t n)
```

A serialized policy list (comma separated).

1 when every policy admits inline handlers.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`csp_inline_attr_ok`](#csp_inline_attr_ok) (include/csp.h:16).

*Calls:* [`next_part`](src.csp_internal.h.md#next_part)

*Called by:* [`csp_headers_inline_attr_ok`](#csp_headers_inline_attr_ok)

---

<a id="csp_headers_inline_attr_ok"></a>

### `csp_headers_inline_attr_ok`

`function` | [src/csp.c:33](../../src/csp.c#L33)

```c
int csp_headers_inline_attr_ok(const char *lines)
```

Response header lines ("name: value\n").

NULL = unknown = 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`csp_headers_inline_attr_ok`](#csp_headers_inline_attr_ok) (include/csp.h:19).

*Calls:* [`csp_inline_attr_ok`](#csp_inline_attr_ok), [`next_part`](src.csp_internal.h.md#next_part), [`starts`](src.csp_internal.h.md#starts)

---
