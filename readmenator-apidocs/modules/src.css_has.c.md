# `src/css_has.c`

> Source: [src/css_has.c:1](../../src/css_has.c#L1) | language `c` | coverage 60.0% | [API index](../index.md)

## Contents

- **Functions:** [`cch_state_bits`](#cch_state_bits), [`csel_node_state`](#csel_node_state), [`csel_has_matches`](#csel_has_matches)
- **Macros:** [`HAS_MAX_NODES`](#has_max_nodes)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_has_c__csel_node_state(["csel_node_state"])
    n_src_css_has_c__cch_state_bits(["cch_state_bits"])
    n_src_css_has_c__csel_has_matches(["csel_has_matches"])
    n_include_css_select_h__CSEL_SUB_IS_ARG["css_select.CSEL_SUB_IS_ARG"]
    n_src_css_has_c__csel_node_state --> n_src_css_has_c__cch_state_bits
    n_src_css_has_c__csel_has_matches -.-> n_include_css_select_h__CSEL_SUB_IS_ARG
```

## Functions

<a id="cch_state_bits"></a>

### `cch_state_bits`

`function` | [src/css_has.c:24](../../src/css_has.c#L24)

```c
unsigned cch_state_bits(const cch_state *s, const void *dom_node)
```

The CSEL_STATE_* bits *s gives element dom_node (css_has.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `cch_state *` |  |  |
| `dom_node` | `void *` |  |  |

**Returns:** `unsigned`

> **Inherited:** Documentation from [`cch_state_bits`](#cch_state_bits) (include/css_chain.h:115).

*Called by:* [`csel_node_state`](#csel_node_state)

---

<a id="csel_node_state"></a>

### `csel_node_state`

`function` | [src/css_has.c:35](../../src/css_has.c#L35)

```c
unsigned csel_node_state(const void *dom_node)
```

The CSEL_STATE_* bits the document's dynamic state (css_chain.h cch_state) gives an element.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dom_node` | `void *` |  |  |

**Returns:** `unsigned`

> **Inherited:** Documentation from [`csel_node_state`](#csel_node_state) (include/css_select.h:313).

*Calls:* [`cch_state_bits`](#cch_state_bits)

---

<a id="csel_has_matches"></a>

### `csel_has_matches`

`function` | [src/css_has.c:212](../../src/css_has.c#L212)

```c
int csel_has_matches(const css_sel *sel, const css_pseudo_match *pm, const void *dom_node)
```

1 when some element stands to dom_node (a lxb_dom_node_t *) as the :has() list pm asks.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sel` | `css_sel *` |  |  |
| `pm` | `css_pseudo_match *` |  |  |
| `dom_node` | `void *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`csel_has_matches`](#csel_has_matches) (include/css_select.h:311).

*Calls:* [`CSEL_SUB_IS_ARG`](include.css_select.h.md#csel_sub_is_arg)

---

## Macros

<a id="has_max_nodes"></a>

### `HAS_MAX_NODES`

`macro` | [src/css_has.c:13](../../src/css_has.c#L13)

```c
#define HAS_MAX_NODES
```

---
