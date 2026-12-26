# `include/css_chain.h`

> Source: [include/css_chain.h:1](../../include/css_chain.h#L1) | language `h` | coverage 42.1% | [API index](../index.md)

## Contents

- **Structs:** [`cvr_chain`](#cvr_chain), [`cvr_table`](#cvr_table), [`cch_state`](#cch_state)
- **Type Aliases:** [`cch_path`](#cch_path)
- **Functions:** [`cch_path_new`](#cch_path_new), [`cch_path_on_style`](#cch_path_on_style), [`cch_path_free`](#cch_path_free), [`cch_element_matches`](#cch_element_matches), [`lacks`](#lacks), [`cch_element_matches_any_in`](#cch_element_matches_any_in), [`COMPARED`](#compared), [`cch_state_bits`](#cch_state_bits), [`cch_state_of`](#cch_state_of), [`cch_state_matters`](#cch_state_matters), [`box`](#box)
- **Macros:** [`CCH_CHAIN_MAX`](#cch_chain_max), [`CCH_SIB_MAX`](#cch_sib_max), [`CCH_NTH_MAX`](#cch_nth_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class cvr_chain
    <<struct>> cvr_chain
    class cvr_table
    <<struct>> cvr_table
    class cch_path
    <<type_alias>> cch_path
    class cch_state
    <<struct>> cch_state
```

## Structs

<a id="cvr_chain"></a>

### `cvr_chain`

`struct` | [include/css_chain.h:51](../../include/css_chain.h#L51)

```c
struct cvr_chain;
```

---

<a id="cvr_table"></a>

### `cvr_table`

`struct` | [include/css_chain.h:52](../../include/css_chain.h#L52)

```c
struct cvr_table;
```

---

<a id="cch_state"></a>

### `cch_state`

`struct` | [include/css_chain.h:108](../../include/css_chain.h#L108)

```c
typedef struct cch_state
```

The document's dynamic state (spec/css_select.md "Estado dinamico"): what :hover, :active and :focus* match.

Elements are compared by pointer only. serial moves with every change.

---

## Type Aliases

<a id="cch_path"></a>

### `cch_path`

`type_alias` | [include/css_chain.h:69](../../include/css_chain.h#L69)

```c
typedef struct cch_path cch_path;
```

A persistent root->element path shared by consecutive resolutions in ONE build over a document that does not change meanwhile (spec/css_chain.md). cch_element_style_path is cch_element_style_vars with the ancestor chain reused from the previous call instead of rebuilt; the result is identical. pa == NULL (or a chain deeper than CCH_CHAIN_MAX) takes the uncached route.

The path must not outlive a DOM mutation: free it when the build ends.

---

## Functions

<a id="cch_path_new"></a>

### `cch_path_new`

`function` | [include/css_chain.h:70](../../include/css_chain.h#L70)

```c
cch_path *cch_path_new(void);
```

**Returns:** `cch_path *`

---

<a id="cch_path_on_style"></a>

### `cch_path_on_style`

`function` | [include/css_chain.h:73](../../include/css_chain.h#L73)

```c
void cch_path_on_style(cch_path *p, cch_style_fn fn, void *ctx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `cch_path *` |  |  |
| `fn` | `cch_style_fn` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="cch_path_free"></a>

### `cch_path_free`

`function` | [include/css_chain.h:74](../../include/css_chain.h#L74)

```c
void cch_path_free(cch_path *pa);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pa` | `cch_path *` |  |  |

---

<a id="cch_element_matches"></a>

### `cch_element_matches`

`function` | [include/css_chain.h:85](../../include/css_chain.h#L85)

```c
int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel);
```

Nonzero iff the parsed selector *sel matches element `el`, built against the same bounded ancestor/sibling/attribute context as cch_element_style.

This is the single source of truth for selector matching: the DOM's querySelector and the author-CSS cascade agree by construction. `sel` is a pre-parsed css_sel (see csel_parse); NULL args return 0 (fail closed).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sel` | `css_sel *` |  |  |

**Returns:** `int`

---

<a id="lacks"></a>

### `lacks`

`function` | [include/css_chain.h:89](../../include/css_chain.h#L89)

```c
* the element lacks (csel's subj_req) is rejected before the ancestor chain is built: on a * query that scans a whole document nearly every candidate dies there, so the scan no longer * pays O(depth)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `subj_req` | `csel's` |  |  |

**Returns:** `* the element`

---

<a id="cch_element_matches_any_in"></a>

### `cch_element_matches_any_in`

`function` | [include/css_chain.h:96](../../include/css_chain.h#L96)

```c
int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n, lxb_dom_element_t *scope);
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

---

<a id="compared"></a>

### `COMPARED`

`function` | [include/css_chain.h:102](../../include/css_chain.h#L102)

```c
* pointer is only ever COMPARED (a detached element is never freed while the document * lives). Returns 1 when the target changed, 0 when it was already el or doc_node is NULL. */ int cch_set_target(l
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lives` | `a detached element is never freed while the document *` |  |  |

**Returns:** `* pointer is only ever`

---

<a id="cch_state_bits"></a>

### `cch_state_bits`

`function` | [include/css_chain.h:115](../../include/css_chain.h#L115)

```c
unsigned cch_state_bits(const cch_state *s, const void *dom_node);
```

The CSEL_STATE_* bits *s gives element dom_node (css_has.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `cch_state *` |  |  |
| `dom_node` | `void *` |  |  |

**Returns:** `unsigned`

*Called by:* [`cch_state_matters`](src.css_chain.c.md#cch_state_matters)

---

<a id="cch_state_of"></a>

### `cch_state_of`

`function` | [include/css_chain.h:119](../../include/css_chain.h#L119)

```c
cch_state *cch_state_of(lxb_dom_node_t *doc_node);
```

doc_node's state, created zeroed on the first call (it lives as long as the document).

NULL on a NULL node or OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc_node` | `lxb_dom_node_t *` |  |  |

**Returns:** `cch_state *`

*Called by:* [`dom_set_focus`](src.dom.c.md#dom_set_focus)

---

<a id="cch_state_matters"></a>

### `cch_state_matters`

`function` | [include/css_chain.h:124](../../include/css_chain.h#L124)

```c
int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now);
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

---

<a id="box"></a>

### `box`

`function` | [include/css_chain.h:127](../../include/css_chain.h#L127)

```c
* generated box (css_resolve_pseudo) against the same element context. * font_size is el's own COMPUTED font-size (the pseudo inherits it) and * inherited el's own custom-property chain (NULL = none);
```

**Returns:** `* generated`

---

## Macros

<a id="cch_chain_max"></a>

### `CCH_CHAIN_MAX`

`macro` | [include/css_chain.h:26](../../include/css_chain.h#L26)

```c
#define CCH_CHAIN_MAX
```

Bounds (anti-DoS; beyond each the context reads unknown/absent, fail closed): ancestors carried for combinator matching, preceding siblings a `+`/`~` can reach from the element or an ancestor, and the sibling-position walk cap.

---

<a id="cch_sib_max"></a>

### `CCH_SIB_MAX`

`macro` | [include/css_chain.h:27](../../include/css_chain.h#L27)

```c
#define CCH_SIB_MAX
```

---

<a id="cch_nth_max"></a>

### `CCH_NTH_MAX`

`macro` | [include/css_chain.h:28](../../include/css_chain.h#L28)

```c
#define CCH_NTH_MAX
```

---
