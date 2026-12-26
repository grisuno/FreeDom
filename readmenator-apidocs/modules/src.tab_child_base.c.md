# `src/tab_child_base.c`

> Source: [src/tab_child_base.c:1](../../src/tab_child_base.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`child_base`](#child_base), [`child_base_forget`](#child_base_forget), [`child_abs`](#child_abs), [`child_write_view`](#child_write_view)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_child_base_c__child_abs(["child_abs"])
    n_src_tab_child_base_c__child_base(["child_base"])
    n_src_tab_child_base_c__child_write_view(["child_write_view"])
    n_src_dom_c__dom_live_by_tag["dom.dom_live_by_tag"]
    n_src_dom_c__dom_mutation_count["dom.dom_mutation_count"]
    n_src_tab_internal_h__tab_url_resolve["tab_internal.tab_url_resolve"]
    n_src_tab_internal_h__write_view["tab_internal.write_view"]
    n_src_tab_child_base_c__child_abs --> n_src_tab_child_base_c__child_base
    n_src_tab_child_base_c__child_write_view --> n_src_tab_child_base_c__child_base
    n_src_tab_child_base_c__child_base -.-> n_src_dom_c__dom_live_by_tag
    n_src_tab_child_base_c__child_base -.-> n_src_dom_c__dom_mutation_count
    n_src_tab_child_base_c__child_base -.-> n_src_tab_internal_h__tab_url_resolve
    n_src_tab_child_base_c__child_abs -.-> n_src_tab_internal_h__tab_url_resolve
    n_src_tab_child_base_c__child_write_view -.-> n_src_tab_internal_h__write_view
```

## Functions

<a id="child_base"></a>

### `child_base`

`function` `const` | [src/tab_child_base.c:13](../../src/tab_child_base.c#L13)

```c
const char *child_base(child_state *cs)
```

tab_child_base.c: the document base URL (HTML 2.4.3), and what leaves the worker made absolute with it. * child_abs returns url itself when it has a scheme or does not resolve. define BASE_SCAN_MAX 8

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`child_base`](#child_base) (src/tab_internal.h:478).

*Calls:* [`dom_live_by_tag`](src.dom.c.md#dom_live_by_tag), [`dom_mutation_count`](src.dom.c.md#dom_mutation_count), [`tab_url_resolve`](src.tab_internal.h.md#tab_url_resolve)

*Called by:* [`child_abs`](#child_abs), [`child_write_view`](#child_write_view)

---

<a id="child_base_forget"></a>

### `child_base_forget`

`function` | [src/tab_child_base.c:33](../../src/tab_child_base.c#L33)

```c
void child_base_forget(child_state *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

---

<a id="child_abs"></a>

### `child_abs`

`function` `const` | [src/tab_child_base.c:39](../../src/tab_child_base.c#L39)

```c
const char *child_abs(child_state *cs, const char *url, char *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `char *`

*Calls:* [`child_base`](#child_base), [`tab_url_resolve`](src.tab_internal.h.md#tab_url_resolve)

---

<a id="child_write_view"></a>

### `child_write_view`

`function` | [src/tab_child_base.c:44](../../src/tab_child_base.c#L44)

```c
int child_write_view(int wfd, child_state *cs, pv_view *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `cs` | `child_state *` |  |  |
| `v` | `pv_view *` |  |  |

**Returns:** `int`

*Calls:* [`child_base`](#child_base), [`write_view`](src.tab_internal.h.md#write_view)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/tab_child_base.c:9](../../src/tab_child_base.c#L9)

```c
#define _GNU_SOURCE
```

tab_child_base -- the document base URL (HTML 2.4.3) in the worker: the first connected <base href> resolved against the page's address, or that address (spec/tab.md "URL base").

The parent resolves a relative address against the page of the TAB, which is neither the page of an
iframe nor aware of <base>: what leaves the worker is absolute whenever this worker can say so. It
widens nothing -- the parent judges the absolute address like any other.

---
