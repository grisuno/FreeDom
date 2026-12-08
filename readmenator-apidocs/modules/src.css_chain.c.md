# `src/css_chain.c`

> Source: [src/css_chain.c:1](../../src/css_chain.c#L1) | language `c` | coverage 43.5% | [API index](../index.md)

## Contents

- **Structs:** [`cch_node`](#cch_node), [`cch_path`](#cch_path)
- **Functions:** [`inputs`](#inputs), [`cch_element_style_vars`](#cch_element_style_vars), [`cch_path_new`](#cch_path_new), [`cch_path_free`](#cch_path_free), [`cch_element_style_path`](#cch_element_style_path), [`cch_pseudo_style`](#cch_pseudo_style), [`cch_element_style`](#cch_element_style), [`cch_element_matches`](#cch_element_matches), [`cch_element_matches_any`](#cch_element_matches_any), [`cch_element_matches_any_in`](#cch_element_matches_any_in), [`cch_set_target`](#cch_set_target)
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
    n_src_css_chain_c__cch_element_style_path(["cch_element_style_path"])
    n_src_css_chain_c__cch_element_style_vars(["cch_element_style_vars"])
    n_src_css_chain_c__cch_element_matches_any(["cch_element_matches_any"])
    n_src_css_chain_c__cch_element_matches_any_in(["cch_element_matches_any_in"])
    n_src_css_chain_c__inputs(["inputs"])
    n_include_css_select_h__csel_element_feature_bits["css_select.csel_element_feature_bits"]
    n_src_css_cascade_c__css_resolve_el_ex["css_cascade.css_resolve_el_ex"]
    n_src_css_chain_c__cch_pseudo_style(["cch_pseudo_style"])
    n_src_css_cascade_c__css_resolve_pseudo["css_cascade.css_resolve_pseudo"]
    n_src_css_chain_c__cch_element_style_path --> n_src_css_chain_c__cch_element_style_vars
    n_src_css_chain_c__cch_element_matches_any --> n_src_css_chain_c__cch_element_matches_any_in
    n_src_css_chain_c__inputs -.-> n_include_css_select_h__csel_element_feature_bits
    n_src_css_chain_c__cch_element_style_vars -.-> n_src_css_cascade_c__css_resolve_el_ex
    n_src_css_chain_c__cch_element_style_path -.-> n_include_css_select_h__csel_element_feature_bits
    n_src_css_chain_c__cch_element_style_path -.-> n_src_css_cascade_c__css_resolve_el_ex
    n_src_css_chain_c__cch_pseudo_style -.-> n_src_css_cascade_c__css_resolve_pseudo
    n_src_css_chain_c__cch_element_matches_any_in -.-> n_include_css_select_h__csel_element_feature_bits
```

## Structs

<a id="cch_node"></a>

### `cch_node`

`struct` | [src/css_chain.c:28](../../src/css_chain.c#L28)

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

`type_alias` | [src/css_chain.c:28](../../src/css_chain.c#L28)

```c
typedef struct cch_node { char tag[CCH_TAG_MAX];
```

One element's selector inputs (tag/id/classes) plus its css_element view, with backing storage so the css_element pointers stay valid for the chain's lifetime.

---

<a id="cch_path"></a>

### `cch_path`

`struct` | [src/css_chain.c:387](../../src/css_chain.c#L387)

```c
struct cch_path
```

The root->element path of the last element resolved, kept between calls.

A cascade walks the document in tree order, so consecutive elements share all but the tail of their ancestor chain: rebuilding every ancestor's selector view (attributes, classes, sibling position, bloom) per element made the cascade O(elements x depth). Here only the part of the path that changed is refilled. nodes[i].el.parent points at nodes[i-1]; the matcher follows parent links only, so the root-first storage is equivalent to build_chain's subject-first one.

---

## Functions

<a id="inputs"></a>

### `inputs`

`function` | [src/css_chain.c:281](../../src/css_chain.c#L281)

```c
* identical inputs (single source of truth). */ static const css_element *build_chain(lxb_dom_ele...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `truth` | `single source of` |  |  |

**Returns:** `* identical`

*Calls:* [`csel_element_feature_bits`](include.css_select.h.md#csel_element_feature_bits)

---

<a id="cch_element_style_vars"></a>

### `cch_element_style_vars`

`function` | [src/css_chain.c:350](../../src/css_chain.c#L350)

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

*Calls:* [`css_resolve_el_ex`](src.css_cascade.c.md#css_resolve_el_ex)

*Called by:* [`cch_element_style_path`](#cch_element_style_path)

---

<a id="cch_path_new"></a>

### `cch_path_new`

`function` | [src/css_chain.c:393](../../src/css_chain.c#L393)

```c
cch_path *cch_path_new(void)
```

**Returns:** `cch_path *`

---

<a id="cch_path_free"></a>

### `cch_path_free`

`function` | [src/css_chain.c:404](../../src/css_chain.c#L404)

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

`function` | [src/css_chain.c:411](../../src/css_chain.c#L411)

```c
css_style cch_element_style_path(cch_path *pa, lxb_dom_element_t *el, const css_sheet *sheet, double parent_font_size, const struct cvr_chain *inherited, const struct cmq_container *containers, struct cvr_table *own_out)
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

**Returns:** `css_style`

*Calls:* [`csel_element_feature_bits`](include.css_select.h.md#csel_element_feature_bits), [`css_resolve_el_ex`](src.css_cascade.c.md#css_resolve_el_ex), [`cch_element_style_vars`](#cch_element_style_vars)

*Called by:* [`cached_element_style_ref`](src.pv_style.c.md#cached_element_style_ref)

---

<a id="cch_pseudo_style"></a>

### `cch_pseudo_style`

`function` | [src/css_chain.c:481](../../src/css_chain.c#L481)

```c
css_style cch_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet, int which, double font_size, const struct cvr_chain *inherited)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `which` | `int` |  |  |
| `font_size` | `double` |  |  |
| `inherited` | `struct cvr_chain *` |  |  |

**Returns:** `css_style`

*Calls:* [`css_resolve_pseudo`](src.css_cascade.c.md#css_resolve_pseudo)

*Called by:* [`pv_build_live`](src.pv_live.c.md#pv_build_live), [`cached_pseudo_style`](src.pv_style.c.md#cached_pseudo_style)

---

<a id="cch_element_style"></a>

### `cch_element_style`

`function` | [src/css_chain.c:500](../../src/css_chain.c#L500)

```c
css_style cch_element_style(lxb_dom_element_t *el, const css_sheet *sheet)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |

**Returns:** `css_style`

*Called by:* [`pv_build_live`](src.pv_live.c.md#pv_build_live)

---

<a id="cch_element_matches"></a>

### `cch_element_matches`

`function` | [src/css_chain.c:524](../../src/css_chain.c#L524)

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

> **Inherited:** Documentation from [`cch_element_matches`](#cch_element_matches) (include/css_chain.h:82).

---

<a id="cch_element_matches_any"></a>

### `cch_element_matches_any`

`function` | [src/css_chain.c:528](../../src/css_chain.c#L528)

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

`function` | [src/css_chain.c:532](../../src/css_chain.c#L532)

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

> **Inherited:** Documentation from [`cch_element_matches_any_in`](#cch_element_matches_any_in) (include/css_chain.h:93).

*Calls:* [`csel_element_feature_bits`](include.css_select.h.md#csel_element_feature_bits)

*Called by:* [`cch_element_matches_any`](#cch_element_matches_any)

---

<a id="cch_set_target"></a>

### `cch_set_target`

`function` | [src/css_chain.c:546](../../src/css_chain.c#L546)

```c
int cch_set_target(lxb_dom_node_t *doc_node, lxb_dom_element_t *el)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc_node` | `lxb_dom_node_t *` |  |  |
| `el` | `lxb_dom_element_t *` |  |  |

**Returns:** `int`

*Called by:* [`navigation`](src.tab_child_ev.c.md#navigation)

---

## Macros

<a id="cch_tag_max"></a>

### `CCH_TAG_MAX`

`macro` | [src/css_chain.c:15](../../src/css_chain.c#L15)

```c
#define CCH_TAG_MAX
```

Bounds for the element selector inputs handed to css_resolve (anti-DoS; an over-long token simply does not match, which fails closed).

---

<a id="cch_id_max"></a>

### `CCH_ID_MAX`

`macro` | [src/css_chain.c:16](../../src/css_chain.c#L16)

```c
#define CCH_ID_MAX
```

---

<a id="cch_class_buf"></a>

### `CCH_CLASS_BUF`

`macro` `inline` | [src/css_chain.c:17](../../src/css_chain.c#L17)

```c
#define CCH_CLASS_BUF
```

---

<a id="cch_max_classes"></a>

### `CCH_MAX_CLASSES`

`macro` `inline` | [src/css_chain.c:18](../../src/css_chain.c#L18)

```c
#define CCH_MAX_CLASSES
```

inline class storage; longer lists spill to the heap

---

<a id="cch_class_spill_max"></a>

### `CCH_CLASS_SPILL_MAX`

`macro` | [src/css_chain.c:21](../../src/css_chain.c#L21)

```c
#define CCH_CLASS_SPILL_MAX
```

Anti-DoS bound on one element's class list once it spills: a real page tops out in the low thousands of bytes (CSS Modules, Tailwind), never this.

---

<a id="cch_max_attrs"></a>

### `CCH_MAX_ATTRS`

`macro` `inline` | [src/css_chain.c:22](../../src/css_chain.c#L22)

```c
#define CCH_MAX_ATTRS
```

---

<a id="cch_attr_buf"></a>

### `CCH_ATTR_BUF`

`macro` `inline` | [src/css_chain.c:23](../../src/css_chain.c#L23)

```c
#define CCH_ATTR_BUF
```

inline attribute slots for [attr] selectors; more spill to the heap

---

<a id="cch_attr_spill_max"></a>

### `CCH_ATTR_SPILL_MAX`

`macro` | [src/css_chain.c:24](../../src/css_chain.c#L24)

```c
#define CCH_ATTR_SPILL_MAX
```

inline bytes for attr names+values; a longer list spills

---
