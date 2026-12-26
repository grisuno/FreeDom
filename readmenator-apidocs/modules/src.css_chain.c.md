# `src/css_chain.c`

> Source: [src/css_chain.c:1](../../src/css_chain.c#L1) | language `c` | coverage 44.4% | [API index](../index.md)

## Contents

- **Structs:** [`cch_node`](#cch_node), [`cch_path`](#cch_path)
- **Functions:** [`chain`](#chain), [`demand`](#demand), [`cch_element_style_vars`](#cch_element_style_vars), [`cch_path_on_style`](#cch_path_on_style), [`cch_path_new`](#cch_path_new), [`cch_path_free`](#cch_path_free), [`cch_element_style_path`](#cch_element_style_path), [`cch_pseudo_style`](#cch_pseudo_style), [`cch_element_style`](#cch_element_style), [`cch_element_matches`](#cch_element_matches), [`cch_element_matches_any`](#cch_element_matches_any), [`cch_element_matches_any_in`](#cch_element_matches_any_in), [`cch_set_target`](#cch_set_target), [`cch_state_of`](#cch_state_of), [`cch_state_matters`](#cch_state_matters)
- **Macros:** [`CCH_TAG_MAX`](#cch_tag_max), [`CCH_ID_MAX`](#cch_id_max), [`CCH_CLASS_BUF`](#cch_class_buf), [`CCH_MAX_CLASSES`](#cch_max_classes), [`CCH_CLASS_SPILL_MAX`](#cch_class_spill_max), [`CCH_MAX_ATTRS`](#cch_max_attrs), [`CCH_ATTR_BUF`](#cch_attr_buf), [`CCH_ATTR_SPILL_MAX`](#cch_attr_spill_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class cch_node
    <<struct>> cch_node
    class cch_node_tag
    <<type_alias>> cch_node_tag
    class cch_path
    <<struct>> cch_path
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_chain_c__CCH_ATTR_SPILL_MAX(["CCH_ATTR_SPILL_MAX"])
    n_src_css_chain_c__demand(["demand"])
    n_src_css_chain_c__cch_element_matches_any(["cch_element_matches_any"])
    n_src_css_chain_c__cch_element_matches_any_in(["cch_element_matches_any_in"])
    n_src_css_chain_c__cch_set_target(["cch_set_target"])
    n_src_css_chain_c__cch_state_of(["cch_state_of"])
    n_include_css_select_h__csel_element_attr_bits["css_select.csel_element_attr_bits"]
    n_include_css_select_h__csel_element_feature_bits["css_select.csel_element_feature_bits"]
    n_include_flat_tree_h__ft_logical_parent["flat_tree.ft_logical_parent"]
    n_src_css_chain_c__cch_element_style_path(["cch_element_style_path"])
    n_src_css_cascade_c__css_resolve_el_ex["css_cascade.css_resolve_el_ex"]
    n_src_css_chain_c__cch_pseudo_style(["cch_pseudo_style"])
    n_src_css_cascade_c__css_resolve_pseudo["css_cascade.css_resolve_pseudo"]
    n_src_css_chain_c__cch_state_matters(["cch_state_matters"])
    n_include_css_chain_h__cch_state_bits["css_chain.cch_state_bits"]
    n_src_css_chain_c__CCH_ATTR_SPILL_MAX --> n_src_css_chain_c__demand
    n_src_css_chain_c__cch_element_matches_any --> n_src_css_chain_c__cch_element_matches_any_in
    n_src_css_chain_c__cch_set_target --> n_src_css_chain_c__cch_state_of
    n_src_css_chain_c__demand -.-> n_include_css_select_h__csel_element_attr_bits
    n_src_css_chain_c__demand -.-> n_include_css_select_h__csel_element_feature_bits
    n_src_css_chain_c__demand -.-> n_include_flat_tree_h__ft_logical_parent
    n_src_css_chain_c__cch_element_style_path -.-> n_include_css_select_h__csel_element_attr_bits
    n_src_css_chain_c__cch_element_style_path -.-> n_include_css_select_h__csel_element_feature_bits
    n_src_css_chain_c__cch_element_style_path -.-> n_include_flat_tree_h__ft_logical_parent
    n_src_css_chain_c__cch_element_style_path -.-> n_src_css_cascade_c__css_resolve_el_ex
    n_src_css_chain_c__cch_pseudo_style -.-> n_src_css_cascade_c__css_resolve_pseudo
    n_src_css_chain_c__cch_element_matches_any_in -.-> n_include_css_select_h__csel_element_feature_bits
    n_src_css_chain_c__cch_state_matters -.-> n_include_css_chain_h__cch_state_bits
```

## Structs

<a id="cch_node"></a>

### `cch_node`

`struct` | [src/css_chain.c:31](../../src/css_chain.c#L31)

```c
typedef struct cch_node
```

One element's selector inputs (tag/id/classes) plus its css_element view, with backing storage so the css_element pointers stay valid for the chain's lifetime.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`tag`](#cch_node-tag) | type_alias | One element's selector inputs (tag/id/classes) plus its css_element view, with backing storage so the css_element pointers stay valid for the chain's lifetime. |

<a id="cch_node-tag"></a>

#### `cch_node.tag`

`type_alias` | [src/css_chain.c:31](../../src/css_chain.c#L31)

```c
typedef struct cch_node { char tag[CCH_TAG_MAX];
```

One element's selector inputs (tag/id/classes) plus its css_element view, with backing storage so the css_element pointers stay valid for the chain's lifetime.

---

<a id="cch_path"></a>

### `cch_path`

`struct` | [src/css_chain.c:442](../../src/css_chain.c#L442)

```c
struct cch_path
```

The root->element path of the last element resolved, kept between calls.

A cascade walks the document in tree order, so consecutive elements share all but the tail of their ancestor chain: rebuilding every ancestor's selector view (attributes, classes, sibling position, bloom) per element made the cascade O(elements x depth). Here only the part of the path that changed is refilled. nodes[i].el.parent points at nodes[i-1]; the matcher follows parent links only, so the root-first storage is equivalent to build_chain's subject-first one.

---

## Functions

<a id="chain"></a>

### `chain`

`function` | [src/css_chain.c:350](../../src/css_chain.c#L350)

```c
* the ancestor chain (for descendant/child combinators), nth/nsib on every node * (so a zebra `tr:nth-child(even) td` can constrain an ancestor);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `combinators` | `for descendant/child` |  |  |

**Returns:** `* the ancestor`

---

<a id="demand"></a>

### `demand`

`function` | [src/css_chain.c:352](../../src/css_chain.c#L352)

```c
* siblings of any of them load on demand (load_prev). Returns the subject css_element (&chain[0]....
```

**Returns:** `* siblings of any of them load on`

*Calls:* [`csel_element_attr_bits`](include.css_select.h.md#csel_element_attr_bits), [`csel_element_feature_bits`](include.css_select.h.md#csel_element_feature_bits), [`ft_logical_parent`](include.flat_tree.h.md#ft_logical_parent)

*Called by:* [`CCH_ATTR_SPILL_MAX`](#cch_attr_spill_max), [`TSH_WEB_SLOTS`](src.text_shape.c.md#tsh_web_slots)

---

<a id="cch_element_style_vars"></a>

### `cch_element_style_vars`

`function` | [src/css_chain.c:401](../../src/css_chain.c#L401)

```c
css_style cch_element_style_vars(lxb_dom_element_t *el, const css_sheet *sheet, double parent_font_size, const struct cvr_chain *inherited, struct cvr_table *own_out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `parent_font_size` | `double` |  |  |
| `inherited` | `struct cvr_chain *` |  |  |
| `own_out` | `struct cvr_table *` |  |  |

**Returns:** `css_style`

---

<a id="cch_path_on_style"></a>

### `cch_path_on_style`

`function` | [src/css_chain.c:450](../../src/css_chain.c#L450)

```c
void cch_path_on_style(cch_path *p, cch_style_fn fn, void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `cch_path *` |  |  |
| `fn` | `cch_style_fn` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="cch_path_new"></a>

### `cch_path_new`

`function` | [src/css_chain.c:456](../../src/css_chain.c#L456)

```c
cch_path *cch_path_new(void)
```

**Returns:** `cch_path *`

---

<a id="cch_path_free"></a>

### `cch_path_free`

`function` | [src/css_chain.c:467](../../src/css_chain.c#L467)

```c
void cch_path_free(cch_path *pa)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pa` | `cch_path *` |  |  |

---

<a id="cch_element_style_path"></a>

### `cch_element_style_path`

`function` | [src/css_chain.c:474](../../src/css_chain.c#L474)

```c
css_style cch_element_style_path(cch_path *pa, lxb_dom_element_t *el, const css_sheet *sheet, double parent_font_size, const struct cvr_chain *inherited, const struct cmq_container *containers, struct cvr_table *own_out, int parent_line_scale)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pa` | `cch_path *` |  |  |
| `el` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `parent_font_size` | `double` |  |  |
| `inherited` | `struct cvr_chain *` |  |  |
| `containers` | `struct cmq_container *` |  |  |
| `own_out` | `struct cvr_table *` |  |  |
| `parent_line_scale` | `int` |  |  |

**Returns:** `css_style`

*Calls:* [`csel_element_attr_bits`](include.css_select.h.md#csel_element_attr_bits), [`csel_element_feature_bits`](include.css_select.h.md#csel_element_feature_bits), [`ft_logical_parent`](include.flat_tree.h.md#ft_logical_parent), [`css_resolve_el_ex`](src.css_cascade.c.md#css_resolve_el_ex)

*Called by:* [`cached_element_style_ref`](src.pv_style.c.md#cached_element_style_ref)

---

<a id="cch_pseudo_style"></a>

### `cch_pseudo_style`

`function` | [src/css_chain.c:530](../../src/css_chain.c#L530)

```c
css_style cch_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet, int which, double font_size, const struct cvr_chain *inherited, int line_scale)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `which` | `int` |  |  |
| `font_size` | `double` |  |  |
| `inherited` | `struct cvr_chain *` |  |  |
| `line_scale` | `int` |  |  |

**Returns:** `css_style`

*Calls:* [`css_resolve_pseudo`](src.css_cascade.c.md#css_resolve_pseudo)

*Called by:* [`cached_element_style_ref`](src.pv_style.c.md#cached_element_style_ref), [`cached_pseudo_style`](src.pv_style.c.md#cached_pseudo_style)

---

<a id="cch_element_style"></a>

### `cch_element_style`

`function` | [src/css_chain.c:547](../../src/css_chain.c#L547)

```c
css_style cch_element_style(lxb_dom_element_t *el, const css_sheet *sheet)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |

**Returns:** `css_style`

---

<a id="cch_element_matches"></a>

### `cch_element_matches`

`function` | [src/css_chain.c:567](../../src/css_chain.c#L567)

```c
int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel)
```

Nonzero iff the parsed selector *sel matches element `el`, built against the same bounded ancestor/sibling/attribute context as cch_element_style.

This is the single source of truth for selector matching: the DOM's querySelector and the author-CSS cascade agree by construction. `sel` is a pre-parsed css_sel (see csel_parse); NULL args return 0 (fail closed).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sel` | `css_sel *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cch_element_matches`](#cch_element_matches) (include/css_chain.h:85).

---

<a id="cch_element_matches_any"></a>

### `cch_element_matches_any`

`function` | [src/css_chain.c:571](../../src/css_chain.c#L571)

```c
int cch_element_matches_any(lxb_dom_element_t *el, const css_sel *sels, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sels` | `css_sel *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`cch_element_matches_any_in`](#cch_element_matches_any_in)

---

<a id="cch_element_matches_any_in"></a>

### `cch_element_matches_any_in`

`function` | [src/css_chain.c:575](../../src/css_chain.c#L575)

```c
int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n, lxb_dom_element_t *scope)
```

As cch_element_matches_any, with :scope bound to [`scope`](src.import_map.c.md#scope) (Element.querySelector/matches/closest); NULL keeps the unscoped meaning, :root (spec/css_select.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sels` | `css_sel *` |  |  |
| `n` | `size_t` |  |  |
| `scope` | `lxb_dom_element_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cch_element_matches_any_in`](#cch_element_matches_any_in) (include/css_chain.h:96).

*Calls:* [`csel_element_feature_bits`](include.css_select.h.md#csel_element_feature_bits)

*Called by:* [`cch_element_matches_any`](#cch_element_matches_any)

---

<a id="cch_set_target"></a>

### `cch_set_target`

`function` | [src/css_chain.c:589](../../src/css_chain.c#L589)

```c
int cch_set_target(lxb_dom_node_t *doc_node, lxb_dom_element_t *el)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc_node` | `lxb_dom_node_t *` |  |  |
| `el` | `lxb_dom_element_t *` |  |  |

**Returns:** `int`

*Calls:* [`cch_state_of`](#cch_state_of)

*Called by:* [`navigation`](src.tab_child_ev.c.md#navigation)

---

<a id="cch_state_of"></a>

### `cch_state_of`

`function` | [src/css_chain.c:598](../../src/css_chain.c#L598)

```c
cch_state *cch_state_of(lxb_dom_node_t *doc_node)
```

doc_node's state, created zeroed on the first call (it lives as long as the document).

NULL on a NULL node or OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc_node` | `lxb_dom_node_t *` |  |  |

**Returns:** `cch_state *`

> **Inherited:** Documentation from [`cch_state_of`](#cch_state_of) (include/css_chain.h:119).

*Called by:* [`cch_set_target`](#cch_set_target)

---

<a id="cch_state_matters"></a>

### `cch_state_matters`

`function` | [src/css_chain.c:607](../../src/css_chain.c#L607)

```c
int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now)
```

True when some rule of sheet could style the document differently in *now than in *was: an element that gained or lost a state matches the compound that asks for it.

Errs on the side of true; with no sheet to ask, only a moved focus counts.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `was` | `cch_state *` |  |  |
| `now` | `cch_state *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cch_state_matters`](#cch_state_matters) (include/css_chain.h:124).

*Calls:* [`cch_state_bits`](include.css_chain.h.md#cch_state_bits)

---

## Macros

<a id="cch_tag_max"></a>

### `CCH_TAG_MAX`

`macro` | [src/css_chain.c:18](../../src/css_chain.c#L18)

```c
#define CCH_TAG_MAX
```

Bounds for the element selector inputs handed to css_resolve (anti-DoS; an over-long token simply does not match, which fails closed).

---

<a id="cch_id_max"></a>

### `CCH_ID_MAX`

`macro` | [src/css_chain.c:19](../../src/css_chain.c#L19)

```c
#define CCH_ID_MAX
```

---

<a id="cch_class_buf"></a>

### `CCH_CLASS_BUF`

`macro` `inline` | [src/css_chain.c:20](../../src/css_chain.c#L20)

```c
#define CCH_CLASS_BUF
```

---

<a id="cch_max_classes"></a>

### `CCH_MAX_CLASSES`

`macro` `inline` | [src/css_chain.c:21](../../src/css_chain.c#L21)

```c
#define CCH_MAX_CLASSES
```

inline class storage; longer lists spill to the heap

---

<a id="cch_class_spill_max"></a>

### `CCH_CLASS_SPILL_MAX`

`macro` | [src/css_chain.c:24](../../src/css_chain.c#L24)

```c
#define CCH_CLASS_SPILL_MAX
```

Anti-DoS bound on one element's class list once it spills: a real page tops out in the low thousands of bytes (CSS Modules, Tailwind), never this.

---

<a id="cch_max_attrs"></a>

### `CCH_MAX_ATTRS`

`macro` `inline` | [src/css_chain.c:25](../../src/css_chain.c#L25)

```c
#define CCH_MAX_ATTRS
```

---

<a id="cch_attr_buf"></a>

### `CCH_ATTR_BUF`

`macro` `inline` | [src/css_chain.c:26](../../src/css_chain.c#L26)

```c
#define CCH_ATTR_BUF
```

inline attribute slots for [attr] selectors; more spill to the heap

---

<a id="cch_attr_spill_max"></a>

### `CCH_ATTR_SPILL_MAX`

`macro` | [src/css_chain.c:27](../../src/css_chain.c#L27)

```c
#define CCH_ATTR_SPILL_MAX
```

inline bytes for attr names+values; a longer list spills

*Calls:* [`demand`](#demand)

---
