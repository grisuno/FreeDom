# `src/pv_links.c`

> Source: [src/pv_links.c:1](../../src/pv_links.c#L1) | language `c` | coverage 41.7% | [API index](../index.md)

## Contents

- **Functions:** [`pv_links_clear`](#pv_links_clear), [`pv_links_href`](#pv_links_href), [`pv_links_add`](#pv_links_add), [`pv_links_find`](#pv_links_find), [`pv_links_blank_add`](#pv_links_blank_add), [`pv_links_is_blank`](#pv_links_is_blank), [`pv_links_policy_add`](#pv_links_policy_add), [`pv_links_policy`](#pv_links_policy), [`pv_links_copy`](#pv_links_copy), [`pv_rebase`](#pv_rebase)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_links_c__pv_links_copy(["pv_links_copy"])
    n_src_pv_links_c__pv_links_add(["pv_links_add"])
    n_src_pv_links_c__pv_links_blank_add(["pv_links_blank_add"])
    n_src_pv_links_c__pv_links_href(["pv_links_href"])
    n_src_pv_links_c__pv_links_policy_add(["pv_links_policy_add"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_pv_links_c__pv_rebase(["pv_rebase"])
    n_src_pv_links_c__pv_links_copy --> n_src_pv_links_c__pv_links_add
    n_src_pv_links_c__pv_links_copy --> n_src_pv_links_c__pv_links_blank_add
    n_src_pv_links_c__pv_links_copy --> n_src_pv_links_c__pv_links_href
    n_src_pv_links_c__pv_links_copy --> n_src_pv_links_c__pv_links_policy_add
    n_src_pv_links_c__pv_links_href -.-> n_src_wamr_glue_c__memcpy
    n_src_pv_links_c__pv_rebase -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="pv_links_clear"></a>

### `pv_links_clear`

`function` | [src/pv_links.c:19](../../src/pv_links.c#L19)

```c
void pv_links_clear(pv_links *l)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pv_links *` |  |  |

---

<a id="pv_links_href"></a>

### `pv_links_href`

`function` | [src/pv_links.c:29](../../src/pv_links.c#L29)

```c
int pv_links_href(pv_links *l, const char *href, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pv_links *` |  |  |
| `href` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`pv_link_table`](src.pv_container.c.md#pv_link_table), [`pv_links_copy`](#pv_links_copy)

---

<a id="pv_links_add"></a>

### `pv_links_add`

`function` | [src/pv_links.c:46](../../src/pv_links.c#L46)

```c
int pv_links_add(pv_links *l, dom_node_id node, int32_t href)
```

Says that `node` belongs to the hyperlink of that index.

0, or -1 (bad index, table full).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pv_links *` |  |  |
| `node` | `dom_node_id` |  |  |
| `href` | `int32_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pv_links_add`](#pv_links_add) (include/page_view.h:1517).

*Called by:* [`pv_links_copy`](#pv_links_copy)

---

<a id="pv_links_find"></a>

### `pv_links_find`

`function` `const` | [src/pv_links.c:59](../../src/pv_links.c#L59)

```c
const char *pv_links_find(const pv_links *l, dom_node_id node)
```

The href `node` navigates to, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pv_links *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`pv_links_find`](#pv_links_find) (include/page_view.h:1519).

---

<a id="pv_links_blank_add"></a>

### `pv_links_blank_add`

`function` | [src/pv_links.c:85](../../src/pv_links.c#L85)

```c
int pv_links_blank_add(pv_links *l, int32_t href)
```

A link to that href asks for a new window (its target is _blank or a name no frame answers to).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pv_links *` |  |  |
| `href` | `int32_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pv_links_blank_add`](#pv_links_blank_add) (include/page_view.h:1521).

*Called by:* [`pv_links_copy`](#pv_links_copy)

---

<a id="pv_links_is_blank"></a>

### `pv_links_is_blank`

`function` | [src/pv_links.c:89](../../src/pv_links.c#L89)

```c
int pv_links_is_blank(const pv_links *l, const char *href)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pv_links *` |  |  |
| `href` | `char *` |  |  |

**Returns:** `int`

---

<a id="pv_links_policy_add"></a>

### `pv_links_policy_add`

`function` | [src/pv_links.c:93](../../src/pv_links.c#L93)

```c
int pv_links_policy_add(pv_links *l, int32_t word)
```

The Referrer Policy (rqm_rpolicy, 1..8) of a link (image 0) or a picture (image 1) with that address * (spec/req_meta.md): add answers 0 or -1; the query, 0 = none of its own; no-referrer wins, else the first. define PV_LINK_POLICY(href, image, rp) ((int32_t)((href) * 32 + ((image) ?

16 : 0) + (rp)))

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pv_links *` |  |  |
| `word` | `int32_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pv_links_policy_add`](#pv_links_policy_add) (include/page_view.h:1526).

*Called by:* [`pv_links_copy`](#pv_links_copy)

---

<a id="pv_links_policy"></a>

### `pv_links_policy`

`function` | [src/pv_links.c:99](../../src/pv_links.c#L99)

```c
int pv_links_policy(const pv_links *l, int image, const char *href)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pv_links *` |  |  |
| `image` | `int` |  |  |
| `href` | `char *` |  |  |

**Returns:** `int`

---

<a id="pv_links_copy"></a>

### `pv_links_copy`

`function` | [src/pv_links.c:110](../../src/pv_links.c#L110)

```c
int pv_links_copy(pv_links *dst, const pv_links *src)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `pv_links *` |  |  |
| `src` | `pv_links *` |  |  |

**Returns:** `int`

*Calls:* [`pv_links_add`](#pv_links_add), [`pv_links_blank_add`](#pv_links_blank_add), [`pv_links_href`](#pv_links_href), [`pv_links_policy_add`](#pv_links_policy_add)

---

<a id="pv_rebase"></a>

### `pv_rebase`

`function` | [src/pv_links.c:136](../../src/pv_links.c#L136)

```c
void pv_rebase(pv_view *v, const char *base, pv_resolve_fn resolve, void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `base` | `char *` |  |  |
| `resolve` | `pv_resolve_fn` |  |  |
| `ctx` | `void *` |  |  |

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/pv_links.c:9](../../src/pv_links.c#L9)

```c
#define _POSIX_C_SOURCE
```

pv_links -- the element -> hyperlink table a view carries (spec/page_view.md "Enlaces por elemento"); contract in include/page_view.h.

A text run names its own href. A picture, or the box of an element, does not: the click on an
<a><img></a>, on the padding of a button-like link or on an ::after stretched over a card has to
ask which hyperlink the element under it belongs to.

---
