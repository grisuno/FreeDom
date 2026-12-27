# `src/dom.c`

> Source: [src/dom.c:1](../../src/dom.c#L1) | language `c` | coverage 24.1% | [API index](../index.md)

## Contents

- **Structs:** [`sm_entry`](#sm_entry), [`strmap`](#strmap), [`pm_entry`](#pm_entry), [`ptrmap`](#ptrmap), [`dom_index`](#dom_index), [`qs_list`](#qs_list), [`top_slot`](#top_slot), [`ih_block`](#ih_block), [`ih_acc`](#ih_acc)
- **Functions:** [`dom_build`](#dom_build), [`dom_free`](#dom_free), [`dom_quirks`](#dom_quirks), [`dom_mutation_count`](#dom_mutation_count), [`dom_set_focus`](#dom_set_focus), [`dom_is_shadow_top`](#dom_is_shadow_top), [`dom_set_shadow_top`](#dom_set_shadow_top), [`dom_note_repaint`](#dom_note_repaint), [`dom_set_sheet_off`](#dom_set_sheet_off), [`dom_sheet_off`](#dom_sheet_off), [`dom_node_count`](#dom_node_count), [`dom_get_element_by_id`](#dom_get_element_by_id), [`dom_is_connected`](#dom_is_connected), [`dom_get_connected_by_id`](#dom_get_connected_by_id), [`dom_get_tree_by_id`](#dom_get_tree_by_id), [`dom_live_by_tag`](#dom_live_by_tag), [`dom_get_by_tag`](#dom_get_by_tag), [`dom_get_by_class`](#dom_get_by_class), [`count`](#count), [`dom_query_selector`](#dom_query_selector), [`dom_tree_query_selector`](#dom_tree_query_selector), [`dom_tree_query_selector_all`](#dom_tree_query_selector_all), [`dom_in_shadow_tree`](#dom_in_shadow_tree), [`dom_query_selector_all`](#dom_query_selector_all), [`dom_matches`](#dom_matches), [`dom_closest`](#dom_closest), [`dom_document_position`](#dom_document_position), [`dom_precedes`](#dom_precedes), [`dom_node_at`](#dom_node_at), [`dom_parent`](#dom_parent), [`dom_first_child`](#dom_first_child), [`dom_next_sibling`](#dom_next_sibling), [`dom_tag_name`](#dom_tag_name), [`dom_get_attribute`](#dom_get_attribute), [`dom_attribute_names`](#dom_attribute_names), [`dom_tree_text_content`](#dom_tree_text_content), [`dom_text_content`](#dom_text_content), [`dom_document_title`](#dom_document_title), [`dom_set_text_content`](#dom_set_text_content), [`dom_set_document_title`](#dom_set_document_title), [`dom_create_element`](#dom_create_element), [`dom_create_element_ns`](#dom_create_element_ns), [`dom_namespace`](#dom_namespace), [`dom_append_child`](#dom_append_child), [`dom_remove_child`](#dom_remove_child), [`dom_set_attribute`](#dom_set_attribute), [`dom_remove_attribute`](#dom_remove_attribute), [`dom_set_style_gate`](#dom_set_style_gate), [`dom_write_attribute`](#dom_write_attribute), [`dom_set_inner_html`](#dom_set_inner_html), [`dom_get_inner_html`](#dom_get_inner_html), [`dom_insert_before`](#dom_insert_before), [`dom_clone_node`](#dom_clone_node), [`dom_move_children`](#dom_move_children), [`dom_node_kind`](#dom_node_kind), [`dom_child_node`](#dom_child_node), [`dom_sibling_node`](#dom_sibling_node), [`dom_tree_child_node`](#dom_tree_child_node), [`dom_tree_child_count`](#dom_tree_child_count), [`dom_tree_sibling_node`](#dom_tree_sibling_node), [`dom_create_char_node`](#dom_create_char_node), [`dom_handle_of_native`](#dom_handle_of_native), [`dom_native_node`](#dom_native_node), [`dom_take_template_content`](#dom_take_template_content), [`dom_set_custom_defined`](#dom_set_custom_defined)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source), [`DOM_QS_INLINE_SELECTORS`](#dom_qs_inline_selectors), [`DOM_QS_MAX_SELECTORS`](#dom_qs_max_selectors), [`IH_BLOCK_SIZE`](#ih_block_size)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class sm_entry
    <<struct>> sm_entry
    class strmap
    <<struct>> strmap
    class pm_entry
    <<struct>> pm_entry
    class ptrmap
    <<struct>> ptrmap
    class dom_index
    <<struct>> dom_index
    class qs_list
    <<struct>> qs_list
    class top_slot
    <<struct>> top_slot
    class ih_block
    <<struct>> ih_block
    class ih_acc
    <<struct>> ih_acc
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_dom_c__dom_build(["dom_build"])
    n_src_dom_c__dom_free(["dom_free"])
    n_src_dom_c__dom_set_sheet_off(["dom_set_sheet_off"])
    n_src_dom_c__dom_tag_name(["dom_tag_name"])
    n_src_dom_c__dom_live_by_tag(["dom_live_by_tag"])
    n_src_dom_c__dom_get_by_tag(["dom_get_by_tag"])
    n_src_dom_c__dom_is_connected(["dom_is_connected"])
    n_src_dom_c__dom_query_selector_all(["dom_query_selector_all"])
    n_src_dom_c__dom_tree_text_content(["dom_tree_text_content"])
    n_src_dom_c__dom_text_content(["dom_text_content"])
    n_src_dom_c__dom_create_element(["dom_create_element"])
    n_src_dom_c__dom_create_element_ns(["dom_create_element_ns"])
    n_src_dom_c__dom_write_attribute(["dom_write_attribute"])
    n_src_dom_c__dom_set_attribute(["dom_set_attribute"])
    n_src_dom_c__dom_insert_before(["dom_insert_before"])
    n_src_dom_c__dom_append_child(["dom_append_child"])
    n_src_dom_c__dom_tree_child_count(["dom_tree_child_count"])
    n_src_dom_c__dom_tree_child_node(["dom_tree_child_node"])
    n_src_dom_c__dom_tree_sibling_node(["dom_tree_sibling_node"])
    n_include_html_parse_h__hp_document_root["html_parse.hp_document_root"]
    n_src_dom_c__dom_set_focus(["dom_set_focus"])
    n_include_css_chain_h__cch_state_of["css_chain.cch_state_of"]
    n_include_dom_h__valid["dom.valid"]
    n_src_dom_c__dom_is_shadow_top(["dom_is_shadow_top"])
    n_include_flat_tree_h__ft_is_top["flat_tree.ft_is_top"]
    n_src_dom_c__dom_set_shadow_top(["dom_set_shadow_top"])
    n_include_flat_tree_h__ft_mark_top["flat_tree.ft_mark_top"]
    n_include_flat_tree_h__ft_set_sheet_off["flat_tree.ft_set_sheet_off"]
    n_include_flat_tree_h__ft_sheet_off["flat_tree.ft_sheet_off"]
    n_src_dom_c__dom_sheet_off(["dom_sheet_off"])
    n_src_dom_c__dom_build --> n_src_dom_c__dom_free
    n_src_dom_c__dom_set_sheet_off --> n_src_dom_c__dom_tag_name
    n_src_dom_c__dom_live_by_tag --> n_src_dom_c__dom_get_by_tag
    n_src_dom_c__dom_live_by_tag --> n_src_dom_c__dom_is_connected
    n_src_dom_c__dom_live_by_tag --> n_src_dom_c__dom_query_selector_all
    n_src_dom_c__dom_tree_text_content --> n_src_dom_c__dom_text_content
    n_src_dom_c__dom_create_element --> n_src_dom_c__dom_create_element_ns
    n_src_dom_c__dom_write_attribute --> n_src_dom_c__dom_set_attribute
    n_src_dom_c__dom_insert_before --> n_src_dom_c__dom_append_child
    n_src_dom_c__dom_tree_child_count --> n_src_dom_c__dom_tree_child_node
    n_src_dom_c__dom_tree_child_count --> n_src_dom_c__dom_tree_sibling_node
    n_src_dom_c__dom_build -.-> n_include_html_parse_h__hp_document_root
    n_src_dom_c__dom_set_focus -.-> n_include_css_chain_h__cch_state_of
    n_src_dom_c__dom_set_focus -.-> n_include_dom_h__valid
    n_src_dom_c__dom_is_shadow_top -.-> n_include_dom_h__valid
    n_src_dom_c__dom_is_shadow_top -.-> n_include_flat_tree_h__ft_is_top
    n_src_dom_c__dom_set_shadow_top -.-> n_include_dom_h__valid
    n_src_dom_c__dom_set_shadow_top -.-> n_include_flat_tree_h__ft_is_top
    n_src_dom_c__dom_set_shadow_top -.-> n_include_flat_tree_h__ft_mark_top
    n_src_dom_c__dom_set_sheet_off -.-> n_include_dom_h__valid
    n_src_dom_c__dom_set_sheet_off -.-> n_include_flat_tree_h__ft_set_sheet_off
    n_src_dom_c__dom_set_sheet_off -.-> n_include_flat_tree_h__ft_sheet_off
    n_src_dom_c__dom_sheet_off -.-> n_include_dom_h__valid
    n_src_dom_c__dom_sheet_off -.-> n_include_flat_tree_h__ft_sheet_off
```

## Structs

<a id="sm_entry"></a>

### `sm_entry`

`struct` | [src/dom.c:57](../../src/dom.c#L57)

```c
typedef struct sm_entry
```

---

<a id="strmap"></a>

### `strmap`

`struct` | [src/dom.c:66](../../src/dom.c#L66)

```c
typedef struct strmap
```

---

<a id="pm_entry"></a>

### `pm_entry`

`struct` | [src/dom.c:156](../../src/dom.c#L156)

```c
typedef struct pm_entry
```

---

<a id="ptrmap"></a>

### `ptrmap`

`struct` | [src/dom.c:162](../../src/dom.c#L162)

```c
typedef struct ptrmap
```

---

<a id="dom_index"></a>

### `dom_index`

`struct` | [src/dom.c:222](../../src/dom.c#L222)

```c
struct dom_index
```

---

<a id="qs_list"></a>

### `qs_list`

`struct` | [src/dom.c:613](../../src/dom.c#L613)

```c
typedef struct
```

---

<a id="top_slot"></a>

### `top_slot`

`struct` | [src/dom.c:825](../../src/dom.c#L825)

```c
typedef struct { lxb_dom_node_t *n, *parent, *next; } top_slot;
```

Shadow content mirrored under a host (flat_tree.h) is another tree: a host's text and markup are its light tree's (DOM 4.4, HTML 8.5).

The mirrored top-level nodes of the subtree are taken out, the ordinary Lexbor path runs, and they go back where they were (reverse order, so each one's recorded next sibling is already back). A subtree without them is untouched.

---

<a id="ih_block"></a>

### `ih_block`

`struct` | [src/dom.c:1161](../../src/dom.c#L1161)

```c
typedef struct ih_block
```

---

<a id="ih_acc"></a>

### `ih_acc`

`struct` | [src/dom.c:1166](../../src/dom.c#L1166)

```c
typedef struct ih_acc
```

---

## Functions

<a id="dom_build"></a>

### `dom_build`

`function` | [src/dom.c:299](../../src/dom.c#L299)

```c
dom_status dom_build(const hp_document *doc, dom_index **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `out` | `dom_index **` |  |  |

**Returns:** `dom_status`

*Calls:* [`hp_document_root`](include.html_parse.h.md#hp_document_root), [`dom_free`](#dom_free)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_anchor.c.md#llvmfuzzertestoneinput), [`child_load`](src.tab_child.c.md#child_load), [`run_js`](src.tab_child.c.md#run_js)

---

<a id="dom_free"></a>

### `dom_free`

`function` | [src/dom.c:341](../../src/dom.c#L341)

```c
void dom_free(dom_index *idx)
```

Idempotent; safe on NULL and safe to call twice.

Does not free the tree.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |

> **Inherited:** Documentation from [`dom_free`](#dom_free) (include/dom.h:50).

*Called by:* [`dom_build`](#dom_build)

---

<a id="dom_quirks"></a>

### `dom_quirks`

`function` | [src/dom.c:353](../../src/dom.c#L353)

```c
int dom_quirks(const dom_index *idx)
```

1 iff the document is in quirks mode (HTML 13.2.6.4.1): what document.compatMode calls BackCompat.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dom_quirks`](#dom_quirks) (include/dom.h:187).

---

<a id="dom_mutation_count"></a>

### `dom_mutation_count`

`function` | [src/dom.c:357](../../src/dom.c#L357)

```c
uint64_t dom_mutation_count(const dom_index *idx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |

**Returns:** `uint64_t`

*Called by:* [`child_computed_style`](src.tab_child.c.md#child_computed_style), [`child_base`](src.tab_child_base.c.md#child_base), [`child_csp_styles`](src.tab_child_csp.c.md#child_csp_styles), [`child_links_sync`](src.tab_child_css.c.md#child_links_sync), [`window`](src.tab_child_css.c.md#window), [`child_handle_load`](src.tab_child_js.c.md#child_handle_load), [`child_layout`](src.tab_child_layout.c.md#child_layout)

---

<a id="dom_set_focus"></a>

### `dom_set_focus`

`function` | [src/dom.c:361](../../src/dom.c#L361)

```c
void dom_set_focus(dom_index *idx, dom_node_id node, int visible)
```

Records node as the focused element the :focus* pseudo-classes match (DOM_NODE_NONE: none); visible: :focus-visible too.

Does not count as a mutation.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `visible` | `int` |  |  |

> **Inherited:** Documentation from [`dom_set_focus`](#dom_set_focus) (include/dom.h:207).

*Calls:* [`cch_state_of`](include.css_chain.h.md#cch_state_of), [`valid`](include.dom.h.md#valid)

---

<a id="dom_is_shadow_top"></a>

### `dom_is_shadow_top`

`function` | [src/dom.c:370](../../src/dom.c#L370)

```c
int dom_is_shadow_top(const dom_index *idx, dom_node_id node)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `int`

*Calls:* [`valid`](include.dom.h.md#valid), [`ft_is_top`](include.flat_tree.h.md#ft_is_top)

---

<a id="dom_set_shadow_top"></a>

### `dom_set_shadow_top`

`function` | [src/dom.c:372](../../src/dom.c#L372)

```c
void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on)
```

node is (on) or stops being a direct child of its parent's shadow root (spec/flat_tree.md).

An invalid id is a no-op.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `on` | `int` |  |  |

> **Inherited:** Documentation from [`dom_set_shadow_top`](#dom_set_shadow_top) (include/dom.h:211).

*Calls:* [`valid`](include.dom.h.md#valid), [`ft_is_top`](include.flat_tree.h.md#ft_is_top), [`ft_mark_top`](include.flat_tree.h.md#ft_mark_top)

---

<a id="dom_note_repaint"></a>

### `dom_note_repaint`

`function` | [src/dom.c:378](../../src/dom.c#L378)

```c
void dom_note_repaint(dom_index *idx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |

---

<a id="dom_set_sheet_off"></a>

### `dom_set_sheet_off`

`function` | [src/dom.c:382](../../src/dom.c#L382)

```c
void dom_set_sheet_off(dom_index *idx, dom_node_id node, int off)
```

The sheet of <style>/<link> node is out of the cascade by script (`sheet.disabled`).

Setting it counts as a mutation: the view derived before is stale.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `off` | `int` |  |  |

> **Inherited:** Documentation from [`dom_set_sheet_off`](#dom_set_sheet_off) (include/dom.h:195).

*Calls:* [`valid`](include.dom.h.md#valid), [`ft_set_sheet_off`](include.flat_tree.h.md#ft_set_sheet_off), [`ft_sheet_off`](include.flat_tree.h.md#ft_sheet_off), [`dom_tag_name`](#dom_tag_name)

---

<a id="dom_sheet_off"></a>

### `dom_sheet_off`

`function` | [src/dom.c:391](../../src/dom.c#L391)

```c
int dom_sheet_off(const dom_index *idx, dom_node_id node)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `int`

*Calls:* [`valid`](include.dom.h.md#valid), [`ft_sheet_off`](include.flat_tree.h.md#ft_sheet_off)

---

<a id="dom_node_count"></a>

### `dom_node_count`

`function` | [src/dom.c:395](../../src/dom.c#L395)

```c
size_t dom_node_count(const dom_index *idx)
```

Number of element nodes indexed.

NULL idx => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`dom_node_count`](#dom_node_count) (include/dom.h:53).

---

<a id="dom_get_element_by_id"></a>

### `dom_get_element_by_id`

`function` | [src/dom.c:409](../../src/dom.c#L409)

```c
dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `id` | `char *` |  |  |

**Returns:** `dom_node_id`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dom.c.md#llvmfuzzertestoneinput)

---

<a id="dom_is_connected"></a>

### `dom_is_connected`

`function` | [src/dom.c:415](../../src/dom.c#L415)

```c
int dom_is_connected(const dom_index *idx, dom_node_id node)
```

Nonzero iff node is a valid element that is IN the document tree (a node a script detached stays indexed but is not connected).

NULL idx / invalid node => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dom_is_connected`](#dom_is_connected) (include/dom.h:69).

*Called by:* [`dom_live_by_tag`](#dom_live_by_tag)

---

<a id="dom_get_connected_by_id"></a>

### `dom_get_connected_by_id`

`function` | [src/dom.c:421](../../src/dom.c#L421)

```c
dom_node_id dom_get_connected_by_id(const dom_index *idx, const char *id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `id` | `char *` |  |  |

**Returns:** `dom_node_id`

---

<a id="dom_get_tree_by_id"></a>

### `dom_get_tree_by_id`

`function` | [src/dom.c:425](../../src/dom.c#L425)

```c
dom_node_id dom_get_tree_by_id(const dom_index *idx, const char *id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `id` | `char *` |  |  |

**Returns:** `dom_node_id`

---

<a id="dom_live_by_tag"></a>

### `dom_live_by_tag`

`function` | [src/dom.c:460](../../src/dom.c#L460)

```c
size_t dom_live_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `tag` | `char *` |  |  |
| `out` | `dom_node_id *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Calls:* [`dom_get_by_tag`](#dom_get_by_tag), [`dom_is_connected`](#dom_is_connected), [`dom_query_selector_all`](#dom_query_selector_all)

*Called by:* [`child_base`](src.tab_child_base.c.md#child_base)

---

<a id="dom_get_by_tag"></a>

### `dom_get_by_tag`

`function` | [src/dom.c:478](../../src/dom.c#L478)

```c
size_t dom_get_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `tag` | `char *` |  |  |
| `out` | `dom_node_id *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`dom_live_by_tag`](#dom_live_by_tag)

---

<a id="dom_get_by_class"></a>

### `dom_get_by_class`

`function` | [src/dom.c:487](../../src/dom.c#L487)

```c
size_t dom_get_by_class(const dom_index *idx, const char *cls, dom_node_id *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `cls` | `char *` |  |  |
| `out` | `dom_node_id *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="count"></a>

### `count`

`function` | [src/dom.c:562](../../src/dom.c#L562)

```c
* count (may exceed cap), and returns DOM_NODE_NONE. */ /* node_next, without entering a shadow r...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cap` | `may exceed` |  |  |

**Returns:** `*`

*Calls:* [`ft_is_top`](include.flat_tree.h.md#ft_is_top)

---

<a id="dom_query_selector"></a>

### `dom_query_selector`

`function` | [src/dom.c:636](../../src/dom.c#L636)

```c
dom_node_id dom_query_selector(const dom_index *idx, dom_node_id root, const char *selector)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `root` | `dom_node_id` |  |  |
| `selector` | `char *` |  |  |

**Returns:** `dom_node_id`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dom.c.md#llvmfuzzertestoneinput)

---

<a id="dom_tree_query_selector"></a>

### `dom_tree_query_selector`

`function` | [src/dom.c:646](../../src/dom.c#L646)

```c
dom_node_id dom_tree_query_selector(const dom_index *idx, dom_node_id root, const char *selector)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `root` | `dom_node_id` |  |  |
| `selector` | `char *` |  |  |

**Returns:** `dom_node_id`

---

<a id="dom_tree_query_selector_all"></a>

### `dom_tree_query_selector_all`

`function` | [src/dom.c:655](../../src/dom.c#L655)

```c
size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root, const char *selector, dom_node_id *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `root` | `dom_node_id` |  |  |
| `selector` | `char *` |  |  |
| `out` | `dom_node_id *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="dom_in_shadow_tree"></a>

### `dom_in_shadow_tree`

`function` | [src/dom.c:666](../../src/dom.c#L666)

```c
int dom_in_shadow_tree(const dom_index *idx, dom_node_id node)
```

1 when node lies inside a shadow tree, below a shadow root's top-level node (mirrored content).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dom_in_shadow_tree`](#dom_in_shadow_tree) (include/dom.h:117).

*Calls:* [`valid`](include.dom.h.md#valid), [`ft_is_top`](include.flat_tree.h.md#ft_is_top)

---

<a id="dom_query_selector_all"></a>

### `dom_query_selector_all`

`function` | [src/dom.c:673](../../src/dom.c#L673)

```c
size_t dom_query_selector_all(const dom_index *idx, dom_node_id root, const char *selector, dom_node_id *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `root` | `dom_node_id` |  |  |
| `selector` | `char *` |  |  |
| `out` | `dom_node_id *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dom.c.md#llvmfuzzertestoneinput), [`dom_live_by_tag`](#dom_live_by_tag)

---

<a id="dom_matches"></a>

### `dom_matches`

`function` | [src/dom.c:684](../../src/dom.c#L684)

```c
int dom_matches(const dom_index *idx, dom_node_id node, const char *selector)
```

Nonzero iff node itself matches the selector list (Element.matches).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `selector` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dom_matches`](#dom_matches) (include/dom.h:120).

---

<a id="dom_closest"></a>

### `dom_closest`

`function` | [src/dom.c:695](../../src/dom.c#L695)

```c
dom_node_id dom_closest(const dom_index *idx, dom_node_id node, const char *selector)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `selector` | `char *` |  |  |

**Returns:** `dom_node_id`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dom.c.md#llvmfuzzertestoneinput)

---

<a id="dom_document_position"></a>

### `dom_document_position`

`function` | [src/dom.c:709](../../src/dom.c#L709)

```c
size_t dom_document_position(const dom_index *idx, dom_node_id node)
```

0-based document-order position of node, or 0 if node is invalid.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`dom_document_position`](#dom_document_position) (include/dom.h:130).

*Calls:* [`valid`](include.dom.h.md#valid)

---

<a id="dom_precedes"></a>

### `dom_precedes`

`function` | [src/dom.c:714](../../src/dom.c#L714)

```c
int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b)
```

Nonzero iff a precedes b in document order.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `a` | `dom_node_id` |  |  |
| `b` | `dom_node_id` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dom_precedes`](#dom_precedes) (include/dom.h:133).

*Calls:* [`valid`](include.dom.h.md#valid)

---

<a id="dom_node_at"></a>

### `dom_node_at`

`function` | [src/dom.c:719](../../src/dom.c#L719)

```c
dom_node_id dom_node_at(const dom_index *idx, size_t position)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `position` | `size_t` |  |  |

**Returns:** `dom_node_id`

---

<a id="dom_parent"></a>

### `dom_parent`

`function` | [src/dom.c:724](../../src/dom.c#L724)

```c
dom_node_id dom_parent(const dom_index *idx, dom_node_id node)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `dom_node_id`

*Calls:* [`valid`](include.dom.h.md#valid)

*Called by:* [`_GNU_SOURCE`](src.tab_child_layout.c.md#_gnu_source), [`child_elements_at`](src.tab_child_point.c.md#child_elements_at)

---

<a id="dom_first_child"></a>

### `dom_first_child`

`function` | [src/dom.c:734](../../src/dom.c#L734)

```c
dom_node_id dom_first_child(const dom_index *idx, dom_node_id node)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `dom_node_id`

*Calls:* [`valid`](include.dom.h.md#valid)

*Called by:* [`jd_process_iframes`](src.js_embed.c.md#jd_process_iframes)

---

<a id="dom_next_sibling"></a>

### `dom_next_sibling`

`function` | [src/dom.c:742](../../src/dom.c#L742)

```c
dom_node_id dom_next_sibling(const dom_index *idx, dom_node_id node)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `dom_node_id`

*Calls:* [`valid`](include.dom.h.md#valid)

*Called by:* [`jd_process_iframes`](src.js_embed.c.md#jd_process_iframes)

---

<a id="dom_tag_name"></a>

### `dom_tag_name`

`function` `const` | [src/dom.c:750](../../src/dom.c#L750)

```c
const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`dom_set_sheet_off`](#dom_set_sheet_off)

---

<a id="dom_get_attribute"></a>

### `dom_get_attribute`

`function` `const` | [src/dom.c:761](../../src/dom.c#L761)

```c
const char *dom_get_attribute(const dom_index *idx, dom_node_id node, const char *name, size_t *len)
```

Attribute value by name, or NULL if absent. *len (optional) excludes NUL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `name` | `char *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`dom_get_attribute`](#dom_get_attribute) (include/dom.h:154).

*Calls:* [`lxb_dom_element_has_attribute`](src.html_parse.c.md#lxb_dom_element_has_attribute)

---

<a id="dom_attribute_names"></a>

### `dom_attribute_names`

`function` | [src/dom.c:802](../../src/dom.c#L802)

```c
size_t dom_attribute_names(const dom_index *idx, dom_node_id node, const char **names, size_t *lens, size_t cap)
```

Qualified names of node's attributes, in document order, written to names[] (borrowed, valid while idx/doc are alive) with matching lens[] (excluding NUL).

Writes at most cap entries; returns the total attribute count (which may exceed cap, so the caller can tell it truncated). node without attributes returns 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `names` | `char **` |  |  |
| `lens` | `size_t *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`dom_attribute_names`](#dom_attribute_names) (include/dom.h:161).

---

<a id="dom_tree_text_content"></a>

### `dom_tree_text_content`

`function` `const` | [src/dom.c:863](../../src/dom.c#L863)

```c
const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len)
```

dom_text_content of the node's own tree: shadow content mirrored below a host is left out.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`dom_tree_text_content`](#dom_tree_text_content) (include/dom.h:306).

*Calls:* [`valid`](include.dom.h.md#valid), [`dom_text_content`](#dom_text_content)

---

<a id="dom_text_content"></a>

### `dom_text_content`

`function` `const` | [src/dom.c:876](../../src/dom.c#L876)

```c
const char *dom_text_content(dom_index *idx, dom_node_id node, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Calls:* [`valid`](include.dom.h.md#valid)

*Called by:* [`dom_tree_text_content`](#dom_tree_text_content), [`child_csp_styles`](src.tab_child_csp.c.md#child_csp_styles)

---

<a id="dom_document_title"></a>

### `dom_document_title`

`function` `const` | [src/dom.c:902](../../src/dom.c#L902)

```c
const char *dom_document_title(const dom_index *idx, size_t *len)
```

Current document <title> text (borrowed), or NULL. *len excludes the NUL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`dom_document_title`](#dom_document_title) (include/dom.h:171).

---

<a id="dom_set_text_content"></a>

### `dom_set_text_content`

`function` | [src/dom.c:915](../../src/dom.c#L915)

```c
dom_status dom_set_text_content(dom_index *idx, dom_node_id node, const char *text, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `dom_status`

*Calls:* [`valid`](include.dom.h.md#valid), [`ft_is_top`](include.flat_tree.h.md#ft_is_top)

---

<a id="dom_set_document_title"></a>

### `dom_set_document_title`

`function` | [src/dom.c:953](../../src/dom.c#L953)

```c
dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `dom_status`

---

<a id="dom_create_element"></a>

### `dom_create_element`

`function` | [src/dom.c:993](../../src/dom.c#L993)

```c
dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `tag` | `char *` |  |  |
| `out_id` | `dom_node_id *` |  |  |

**Returns:** `dom_status`

*Calls:* [`dom_create_element_ns`](#dom_create_element_ns)

*Called by:* [`jd_process_iframes`](src.js_embed.c.md#jd_process_iframes)

---

<a id="dom_create_element_ns"></a>

### `dom_create_element_ns`

`function` | [src/dom.c:997](../../src/dom.c#L997)

```c
dom_status dom_create_element_ns(dom_index *idx, dom_ns ns, const char *tag, dom_node_id *out_id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `ns` | `dom_ns` |  |  |
| `tag` | `char *` |  |  |
| `out_id` | `dom_node_id *` |  |  |

**Returns:** `dom_status`

*Called by:* [`dom_create_element`](#dom_create_element)

---

<a id="dom_namespace"></a>

### `dom_namespace`

`function` | [src/dom.c:1014](../../src/dom.c#L1014)

```c
dom_ns dom_namespace(const dom_index *idx, dom_node_id node)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `dom_ns`

---

<a id="dom_append_child"></a>

### `dom_append_child`

`function` | [src/dom.c:1020](../../src/dom.c#L1020)

```c
dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `parent` | `dom_node_id` |  |  |
| `child` | `dom_node_id` |  |  |

**Returns:** `dom_status`

*Calls:* [`valid`](include.dom.h.md#valid)

*Called by:* [`dom_insert_before`](#dom_insert_before), [`jd_process_iframes`](src.js_embed.c.md#jd_process_iframes)

---

<a id="dom_remove_child"></a>

### `dom_remove_child`

`function` | [src/dom.c:1035](../../src/dom.c#L1035)

```c
dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `parent` | `dom_node_id` |  |  |
| `child` | `dom_node_id` |  |  |

**Returns:** `dom_status`

*Calls:* [`valid`](include.dom.h.md#valid)

---

<a id="dom_set_attribute"></a>

### `dom_set_attribute`

`function` | [src/dom.c:1044](../../src/dom.c#L1044)

```c
dom_status dom_set_attribute(dom_index *idx, dom_node_id node, const char *name, const char *value)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `name` | `char *` |  |  |
| `value` | `char *` |  |  |

**Returns:** `dom_status`

*Calls:* [`is_ws`](src.csp_internal.h.md#is_ws)

*Called by:* [`dom_write_attribute`](#dom_write_attribute), [`jd_process_iframes`](src.js_embed.c.md#jd_process_iframes)

---

<a id="dom_remove_attribute"></a>

### `dom_remove_attribute`

`function` | [src/dom.c:1074](../../src/dom.c#L1074)

```c
dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `name` | `char *` |  |  |

**Returns:** `dom_status`

*Called by:* [`child_csp_style_attrs`](src.tab_child_csp.c.md#child_csp_style_attrs)

---

<a id="dom_set_style_gate"></a>

### `dom_set_style_gate`

`function` | [src/dom.c:1094](../../src/dom.c#L1094)

```c
void dom_set_style_gate(dom_index *idx, dom_style_ok_fn ok, void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `ok` | `dom_style_ok_fn` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="dom_write_attribute"></a>

### `dom_write_attribute`

`function` | [src/dom.c:1100](../../src/dom.c#L1100)

```c
dom_status dom_write_attribute(dom_index *idx, dom_node_id node, const char *name, const char *value)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `name` | `char *` |  |  |
| `value` | `char *` |  |  |

**Returns:** `dom_status`

*Calls:* [`dom_set_attribute`](#dom_set_attribute)

---

<a id="dom_set_inner_html"></a>

### `dom_set_inner_html`

`function` | [src/dom.c:1120](../../src/dom.c#L1120)

```c
dom_status dom_set_inner_html(dom_index *idx, dom_node_id node, const char *html, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `html` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `dom_status`

---

<a id="dom_get_inner_html"></a>

### `dom_get_inner_html`

`function` | [src/dom.c:1228](../../src/dom.c#L1228)

```c
dom_status dom_get_inner_html(const dom_index *idx, dom_node_id node, char **out, size_t *out_len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `out` | `char **` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `dom_status`

---

<a id="dom_insert_before"></a>

### `dom_insert_before`

`function` | [src/dom.c:1262](../../src/dom.c#L1262)

```c
dom_status dom_insert_before(dom_index *idx, dom_node_id parent, dom_node_id child, dom_node_id ref)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `parent` | `dom_node_id` |  |  |
| `child` | `dom_node_id` |  |  |
| `ref` | `dom_node_id` |  |  |

**Returns:** `dom_status`

*Calls:* [`valid`](include.dom.h.md#valid), [`dom_append_child`](#dom_append_child)

---

<a id="dom_clone_node"></a>

### `dom_clone_node`

`function` | [src/dom.c:1280](../../src/dom.c#L1280)

```c
dom_status dom_clone_node(dom_index *idx, dom_node_id node, int deep, dom_node_id *out_id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `deep` | `int` |  |  |
| `out_id` | `dom_node_id *` |  |  |

**Returns:** `dom_status`

*Calls:* [`valid`](include.dom.h.md#valid), [`ft_mark_top`](include.flat_tree.h.md#ft_mark_top)

---

<a id="dom_move_children"></a>

### `dom_move_children`

`function` | [src/dom.c:1300](../../src/dom.c#L1300)

```c
dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent, dom_place where, dom_node_id ref)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `src` | `dom_node_id` |  |  |
| `parent` | `dom_node_id` |  |  |
| `where` | `dom_place` |  |  |
| `ref` | `dom_node_id` |  |  |

**Returns:** `dom_status`

*Calls:* [`valid`](include.dom.h.md#valid)

---

<a id="dom_node_kind"></a>

### `dom_node_kind`

`function` | [src/dom.c:1353](../../src/dom.c#L1353)

```c
int dom_node_kind(const dom_index *idx, dom_node_id node)
```

DOM_KIND_* of node, DOM_KIND_NONE for an invalid handle.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dom_node_kind`](#dom_node_kind) (include/dom.h:289).

*Calls:* [`valid`](include.dom.h.md#valid)

---

<a id="dom_child_node"></a>

### `dom_child_node`

`function` | [src/dom.c:1357](../../src/dom.c#L1357)

```c
dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `last` | `int` |  |  |

**Returns:** `dom_node_id`

---

<a id="dom_sibling_node"></a>

### `dom_sibling_node`

`function` | [src/dom.c:1364](../../src/dom.c#L1364)

```c
dom_node_id dom_sibling_node(dom_index *idx, dom_node_id node, int prev)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `prev` | `int` |  |  |

**Returns:** `dom_node_id`

*Calls:* [`valid`](include.dom.h.md#valid)

---

<a id="dom_tree_child_node"></a>

### `dom_tree_child_node`

`function` | [src/dom.c:1386](../../src/dom.c#L1386)

```c
dom_node_id dom_tree_child_node(dom_index *idx, dom_node_id node, int last, int elements)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `last` | `int` |  |  |
| `elements` | `int` |  |  |

**Returns:** `dom_node_id`

*Called by:* [`dom_tree_child_count`](#dom_tree_child_count)

---

<a id="dom_tree_child_count"></a>

### `dom_tree_child_count`

`function` | [src/dom.c:1392](../../src/dom.c#L1392)

```c
uint32_t dom_tree_child_count(dom_index *idx, dom_node_id node, int elements)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `elements` | `int` |  |  |

**Returns:** `uint32_t`

*Calls:* [`dom_tree_child_node`](#dom_tree_child_node), [`dom_tree_sibling_node`](#dom_tree_sibling_node)

---

<a id="dom_tree_sibling_node"></a>

### `dom_tree_sibling_node`

`function` | [src/dom.c:1399](../../src/dom.c#L1399)

```c
dom_node_id dom_tree_sibling_node(dom_index *idx, dom_node_id node, int prev, int elements)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `prev` | `int` |  |  |
| `elements` | `int` |  |  |

**Returns:** `dom_node_id`

*Calls:* [`valid`](include.dom.h.md#valid)

*Called by:* [`dom_tree_child_count`](#dom_tree_child_count)

---

<a id="dom_create_char_node"></a>

### `dom_create_char_node`

`function` | [src/dom.c:1412](../../src/dom.c#L1412)

```c
dom_status dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len, dom_node_id *out_id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `kind` | `int` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out_id` | `dom_node_id *` |  |  |

**Returns:** `dom_status`

---

<a id="dom_handle_of_native"></a>

### `dom_handle_of_native`

`function` | [src/dom.c:1426](../../src/dom.c#L1426)

```c
dom_node_id dom_handle_of_native(dom_index *idx, const void *native)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `native` | `void *` |  |  |

**Returns:** `dom_node_id`

---

<a id="dom_native_node"></a>

### `dom_native_node`

`function` `const` | [src/dom.c:1432](../../src/dom.c#L1432)

```c
const void *dom_native_node(const dom_index *idx, dom_node_id node)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `void *`

*Called by:* [`child_computed_style`](src.tab_child.c.md#child_computed_style), [`child_pointer_state`](src.tab_child.c.md#child_pointer_state), [`navigation`](src.tab_child_ev.c.md#navigation)

---

<a id="dom_take_template_content"></a>

### `dom_take_template_content`

`function` | [src/dom.c:1436](../../src/dom.c#L1436)

```c
dom_status dom_take_template_content(dom_index *idx, dom_node_id tmpl, dom_node_id holder)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `tmpl` | `dom_node_id` |  |  |
| `holder` | `dom_node_id` |  |  |

**Returns:** `dom_status`

---

<a id="dom_set_custom_defined"></a>

### `dom_set_custom_defined`

`function` | [src/dom.c:1454](../../src/dom.c#L1454)

```c
dom_status dom_set_custom_defined(dom_index *idx, dom_node_id node)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `dom_status`

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/dom.c:11](../../src/dom.c#L11)

```c
#define _POSIX_C_SOURCE
```

---

<a id="dom_qs_inline_selectors"></a>

### `DOM_QS_INLINE_SELECTORS`

`macro` | [src/dom.c:497](../../src/dom.c#L497)

```c
#define DOM_QS_INLINE_SELECTORS
```

Complex selectors of one list kept on the stack; a longer list goes to the heap, up to the anti-DoS cap (a page's own query never reaches it).

---

<a id="dom_qs_max_selectors"></a>

### `DOM_QS_MAX_SELECTORS`

`macro` | [src/dom.c:498](../../src/dom.c#L498)

```c
#define DOM_QS_MAX_SELECTORS
```

---

<a id="ih_block_size"></a>

### `IH_BLOCK_SIZE`

`macro` | [src/dom.c:1159](../../src/dom.c#L1159)

```c
#define IH_BLOCK_SIZE
```

Accumulator for innerHTML serialization using a chain of fixed-size blocks.

When one block fills up, a new one is allocated and linked — no single contiguous allocation cap (anti-DoS is OOM from malloc, not an arbitrary cap). Blocks are freed by freeing the chain head.

---
