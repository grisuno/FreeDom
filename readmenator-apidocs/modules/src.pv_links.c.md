# `src/pv_links.c`

> Source: [src/pv_links.c:1](../../src/pv_links.c#L1) | language `c` | coverage 37.5% | [API index](../index.md)

## Contents

- **Functions:** [`pv_links_clear`](#pv_links_clear), [`pv_links_href`](#pv_links_href), [`pv_links_add`](#pv_links_add), [`pv_links_find`](#pv_links_find), [`pv_links_blank_add`](#pv_links_blank_add), [`pv_links_is_blank`](#pv_links_is_blank), [`pv_links_copy`](#pv_links_copy)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_links_c__pv_links_copy(["pv_links_copy"])
    n_src_pv_links_c__pv_links_add(["pv_links_add"])
    n_src_pv_links_c__pv_links_blank_add(["pv_links_blank_add"])
    n_src_pv_links_c__pv_links_href(["pv_links_href"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_pv_links_c__pv_links_copy --> n_src_pv_links_c__pv_links_add
    n_src_pv_links_c__pv_links_copy --> n_src_pv_links_c__pv_links_blank_add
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

`function` | [src/pv_links.c:25](../../src/pv_links.c#L25)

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

`function` | [src/pv_links.c:42](../../src/pv_links.c#L42)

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

> **Inherited:** Documentation from [`pv_links_add`](#pv_links_add) (include/page_view.h:1500).

*Called by:* [`pv_links_copy`](#pv_links_copy)

---

<a id="pv_links_find"></a>

### `pv_links_find`

`function` `const` | [src/pv_links.c:55](../../src/pv_links.c#L55)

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

> **Inherited:** Documentation from [`pv_links_find`](#pv_links_find) (include/page_view.h:1502).

---

<a id="pv_links_blank_add"></a>

### `pv_links_blank_add`

`function` | [src/pv_links.c:61](../../src/pv_links.c#L61)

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

> **Inherited:** Documentation from [`pv_links_blank_add`](#pv_links_blank_add) (include/page_view.h:1504).

*Called by:* [`pv_links_copy`](#pv_links_copy)

---

<a id="pv_links_is_blank"></a>

### `pv_links_is_blank`

`function` | [src/pv_links.c:74](../../src/pv_links.c#L74)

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

<a id="pv_links_copy"></a>

### `pv_links_copy`

`function` | [src/pv_links.c:80](../../src/pv_links.c#L80)

```c
int pv_links_copy(pv_links *dst, const pv_links *src)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `pv_links *` |  |  |
| `src` | `pv_links *` |  |  |

**Returns:** `int`

*Calls:* [`pv_links_add`](#pv_links_add), [`pv_links_blank_add`](#pv_links_blank_add), [`pv_links_href`](#pv_links_href)

---
