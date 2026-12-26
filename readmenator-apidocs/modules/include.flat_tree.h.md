# `include/flat_tree.h`

> Source: [include/flat_tree.h:1](../../include/flat_tree.h#L1) | language `h` | coverage 54.5% | [API index](../index.md)

## Contents

- **Type Aliases:** [`ft_moves`](#ft_moves)
- **Functions:** [`ft_set_sheet_off`](#ft_set_sheet_off), [`ft_sheet_off`](#ft_sheet_off), [`ft_mark_top`](#ft_mark_top), [`ft_is_top`](#ft_is_top), [`ft_logical_parent`](#ft_logical_parent), [`ft_project`](#ft_project), [`ft_restore`](#ft_restore)
- **Macros:** [`FT_MAX_MOVES`](#ft_max_moves), [`FT_FLAGS`](#ft_flags)

## Type Aliases

<a id="ft_moves"></a>

### `ft_moves`

`type_alias` | [include/flat_tree.h:43](../../include/flat_tree.h#L43)

```c
typedef struct ft_moves ft_moves;
```

---

## Functions

<a id="ft_set_sheet_off"></a>

### `ft_set_sheet_off`

`function` `inline` `static` | [include/flat_tree.h:23](../../include/flat_tree.h#L23)

```c
static inline void ft_set_sheet_off(lxb_dom_node_t *n, int off)
```

lxb_dom_node_t.user of an ELEMENT or text: bit 0 = the node is a direct child of its parent's shadow root; bit 1 = a <style>/<link> whose sheet script disabled (CSSOM 6.2 `disabled`); the * rest = for a <slot> holding projected nodes, its host. define FT_FLAGS ((uintptr_t)3)

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `off` | `int` |  |  |

*Called by:* [`dom_set_sheet_off`](src.dom.c.md#dom_set_sheet_off)

---

<a id="ft_sheet_off"></a>

### `ft_sheet_off`

`function` `inline` `static` | [include/flat_tree.h:27](../../include/flat_tree.h#L27)

```c
static inline int ft_sheet_off(const lxb_dom_node_t *n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Called by:* [`dom_set_sheet_off`](src.dom.c.md#dom_set_sheet_off), [`dom_sheet_off`](src.dom.c.md#dom_sheet_off)

---

<a id="ft_mark_top"></a>

### `ft_mark_top`

`function` `inline` `static` | [include/flat_tree.h:29](../../include/flat_tree.h#L29)

```c
static inline void ft_mark_top(lxb_dom_node_t *n, int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `on` | `int` |  |  |

*Called by:* [`dom_clone_node`](src.dom.c.md#dom_clone_node), [`dom_set_shadow_top`](src.dom.c.md#dom_set_shadow_top)

---

<a id="ft_is_top"></a>

### `ft_is_top`

`function` `inline` `static` | [include/flat_tree.h:34](../../include/flat_tree.h#L34)

```c
static inline int ft_is_top(const lxb_dom_node_t *n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Called by:* [`count`](src.dom.c.md#count), [`dom_in_shadow_tree`](src.dom.c.md#dom_in_shadow_tree), [`dom_is_shadow_top`](src.dom.c.md#dom_is_shadow_top), [`dom_set_shadow_top`](src.dom.c.md#dom_set_shadow_top), [`dom_set_text_content`](src.dom.c.md#dom_set_text_content), [`ft_project`](src.flat_tree.c.md#ft_project)

---

<a id="ft_logical_parent"></a>

### `ft_logical_parent`

`function` `inline` `static` | [include/flat_tree.h:37](../../include/flat_tree.h#L37)

```c
static inline lxb_dom_node_t *ft_logical_parent(const lxb_dom_node_t *n)
```

The parent the author wrote: a node projected into a slot is still its host's child.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |

**Returns:** `lxb_dom_node_t *`

*Called by:* [`cch_element_style_path`](src.css_chain.c.md#cch_element_style_path), [`demand`](src.css_chain.c.md#demand)

---

<a id="ft_project"></a>

### `ft_project`

`function` | [include/flat_tree.h:48](../../include/flat_tree.h#L48)

```c
ft_moves *ft_project(lxb_dom_node_t *root);
```

Projects every host under root.

Returns the undo record, NULL when nothing moved (no shadow root, or out of memory: the tree is then untouched).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` | `lxb_dom_node_t *` |  |  |

**Returns:** `ft_moves *`

*Called by:* [`pv_build_live`](src.pv_live.c.md#pv_build_live)

---

<a id="ft_restore"></a>

### `ft_restore`

`function` | [include/flat_tree.h:51](../../include/flat_tree.h#L51)

```c
void ft_restore(ft_moves *m);
```

Puts every node back and frees m.

NULL is a no-op.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `ft_moves *` |  |  |

*Called by:* [`pv_build_live`](src.pv_live.c.md#pv_build_live)

---

## Macros

<a id="ft_max_moves"></a>

### `FT_MAX_MOVES`

`macro` | [include/flat_tree.h:17](../../include/flat_tree.h#L17)

```c
#define FT_MAX_MOVES
```

Light children projected in one derivation; past it the rest stay where they are.

---

<a id="ft_flags"></a>

### `FT_FLAGS`

`macro` | [include/flat_tree.h:22](../../include/flat_tree.h#L22)

```c
#define FT_FLAGS
```

lxb_dom_node_t.user of an ELEMENT or text: bit 0 = the node is a direct child of its parent's shadow root; bit 1 = a <style>/<link> whose sheet script disabled (CSSOM 6.2 `disabled`); the rest = for a <slot> holding projected nodes, its host.

---
