# `src/pv_clear.c`

> Source: [src/pv_clear.c:1](../../src/pv_clear.c#L1) | language `c` | coverage 100.0% | [API index](../index.md)

Freedom - [`clear`](src.shims.perf.js.md#clear) belongs to the element, not to each run in it (CSS 2.1 9.5.2, spec/float.md).

## Contents

- **Functions:** [`pv_clear_pass`](#pv_clear_pass), [`pv_clear_gap_leave`](#pv_clear_gap_leave), [`pv_clear_gap_enter`](#pv_clear_gap_enter), [`pv_clear_gap_before`](#pv_clear_gap_before)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_clear_c__pv_clear_gap_leave(["pv_clear_gap_leave"])
    n_src_page_view_internal_h__node_tag["page_view_internal.node_tag"]
    n_src_pv_clear_c__pv_clear_gap_leave -.-> n_src_page_view_internal_h__node_tag
```

## Functions

<a id="pv_clear_pass"></a>

### `pv_clear_pass`

`function` | [src/pv_clear.c:23](../../src/pv_clear.c#L23)

```c
int pv_clear_pass(pv_view *v, const pv_node_map *map)
```

Keeps [`clear`](src.shims.perf.js.md#clear) on the first run of its block only. -1 on allocation failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `map` | `pv_node_map *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pv_clear_pass`](#pv_clear_pass) (src/page_view_internal.h:526).

---

<a id="pv_clear_gap_leave"></a>

### `pv_clear_gap_leave`

`function` | [src/pv_clear.c:51](../../src/pv_clear.c#L51)

```c
void pv_clear_gap_leave(pv_clear_gap *g, pv_view *v, const lxb_dom_node_t *n)
```

Before the walk visits n (NULL at its end), v->count runs emitted so far.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `pv_clear_gap *` |  |  |
| `v` | `pv_view *` |  |  |
| `n` | `lxb_dom_node_t *` |  |  |

> **Inherited:** Documentation from [`pv_clear_gap_leave`](#pv_clear_gap_leave) (src/page_view_internal.h:614).

*Calls:* [`node_tag`](src.page_view_internal.h.md#node_tag)

---

<a id="pv_clear_gap_enter"></a>

### `pv_clear_gap_enter`

`function` | [src/pv_clear.c:69](../../src/pv_clear.c#L69)

```c
void pv_clear_gap_enter(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *n, int clear)
```

n starts, with the css_clear of its own style (0 when it is not an in-flow element).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `pv_clear_gap *` |  |  |
| `v` | `pv_view *` |  |  |
| `n` | `lxb_dom_node_t *` |  |  |
| `clear` | `int` |  |  |

> **Inherited:** Documentation from [`pv_clear_gap_enter`](#pv_clear_gap_enter) (src/page_view_internal.h:616).

---

<a id="pv_clear_gap_before"></a>

### `pv_clear_gap_before`

`function` | [src/pv_clear.c:76](../../src/pv_clear.c#L76)

```c
void pv_clear_gap_before(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *host, int clear)
```

The ::before of host clears: its text or, when it shows nothing, the first run after it goes down.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `pv_clear_gap *` |  |  |
| `v` | `pv_view *` |  |  |
| `host` | `lxb_dom_node_t *` |  |  |
| `clear` | `int` |  |  |

> **Inherited:** Documentation from [`pv_clear_gap_before`](#pv_clear_gap_before) (src/page_view_internal.h:618).

---
