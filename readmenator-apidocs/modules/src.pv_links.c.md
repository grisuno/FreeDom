# `src/pv_links.c`

> Source: [src/pv_links.c:1](../../src/pv_links.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`pv_links_clear`](#pv_links_clear), [`pv_links_href`](#pv_links_href), [`pv_links_add`](#pv_links_add), [`pv_links_find`](#pv_links_find), [`pv_links_copy`](#pv_links_copy)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_links_c__pv_links_copy(["pv_links_copy"])
    n_src_pv_links_c__pv_links_add(["pv_links_add"])
    n_src_pv_links_c__pv_links_href(["pv_links_href"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_pv_links_c__pv_links_copy --> n_src_pv_links_c__pv_links_add
    n_src_pv_links_c__pv_links_copy --> n_src_pv_links_c__pv_links_href
    n_src_pv_links_c__pv_links_href -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="pv_links_clear"></a>

### `pv_links_clear`

`function` | [src/pv_links.c:16](../../src/pv_links.c#L16)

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

`function` | [src/pv_links.c:24](../../src/pv_links.c#L24)

```c
int pv_links_href(pv_links *l, const char *href, size_t len)
```

Interns one href: its index, or -1 (empty, over FC_LINK_HREF_MAX, table full, out of memory).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pv_links *` |  |  |
| `href` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pv_links_href`](#pv_links_href) (include/page_view.h:1436).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`pv_links_copy`](#pv_links_copy)

---

<a id="pv_links_add"></a>

### `pv_links_add`

`function` | [src/pv_links.c:41](../../src/pv_links.c#L41)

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

> **Inherited:** Documentation from [`pv_links_add`](#pv_links_add) (include/page_view.h:1438).

*Called by:* [`pv_links_copy`](#pv_links_copy)

---

<a id="pv_links_find"></a>

### `pv_links_find`

`function` `const` | [src/pv_links.c:54](../../src/pv_links.c#L54)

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

> **Inherited:** Documentation from [`pv_links_find`](#pv_links_find) (include/page_view.h:1440).

---

<a id="pv_links_copy"></a>

### `pv_links_copy`

`function` | [src/pv_links.c:60](../../src/pv_links.c#L60)

```c
int pv_links_copy(pv_links *dst, const pv_links *src)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `pv_links *` |  |  |
| `src` | `pv_links *` |  |  |

**Returns:** `int`

*Calls:* [`pv_links_add`](#pv_links_add), [`pv_links_href`](#pv_links_href)

---
