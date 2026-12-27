# `include/dom.h`

> Source: [include/dom.h:1](../../include/dom.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Enums:** [`dom_status`](#dom_status), [`dom_ns`](#dom_ns), [`dom_place`](#dom_place)
- **Type Aliases:** [`dom_node_id`](#dom_node_id), [`dom_index`](#dom_index)
- **Functions:** [`dom_free`](#dom_free), [`dom_node_count`](#dom_node_count), [`tree`](#tree), [`dom_is_connected`](#dom_is_connected), [`count`](#count), [`dom_get_by_tag`](#dom_get_by_tag), [`dom_get_by_class`](#dom_get_by_class), [`element`](#element), [`dom_tree_query_selector_all`](#dom_tree_query_selector_all), [`dom_in_shadow_tree`](#dom_in_shadow_tree), [`dom_matches`](#dom_matches), [`dom_document_position`](#dom_document_position), [`dom_precedes`](#dom_precedes), [`dom_tag_name`](#dom_tag_name), [`dom_get_attribute`](#dom_get_attribute), [`dom_attribute_names`](#dom_attribute_names), [`document`](#document), [`dom_document_title`](#dom_document_title), [`valid`](#valid), [`dom_quirks`](#dom_quirks), [`DOM`](#dom), [`dom_set_sheet_off`](#dom_set_sheet_off), [`dom_sheet_off`](#dom_sheet_off), [`apply`](#apply), [`dom_set_style_gate`](#dom_set_style_gate), [`dom_set_focus`](#dom_set_focus), [`dom_set_shadow_top`](#dom_set_shadow_top), [`dom_is_shadow_top`](#dom_is_shadow_top), [`cycle`](#cycle), [`parent`](#parent), [`dom_node_kind`](#dom_node_kind), [`dom_tree_child_count`](#dom_tree_child_count), [`dom_tree_text_content`](#dom_tree_text_content), [`index`](#index), [`length`](#length), [`process`](#process), [`sight`](#sight)
- **Macros:** [`DOM_NODE_NONE`](#dom_node_none), [`DOM_NODE_PAGE`](#dom_node_page), [`DOM_KIND_NONE`](#dom_kind_none), [`DOM_KIND_ELEMENT`](#dom_kind_element), [`DOM_KIND_TEXT`](#dom_kind_text), [`DOM_KIND_COMMENT`](#dom_kind_comment), [`DOM_MAX_HANDLES`](#dom_max_handles)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class dom_status
    <<enum>> dom_status
    class dom_node_id
    <<type_alias>> dom_node_id
    class dom_index
    <<type_alias>> dom_index
    class dom_ns
    <<enum>> dom_ns
    class dom_place
    <<enum>> dom_place
```

## Enums

<a id="dom_status"></a>

### `dom_status`

`enum` | [include/dom.h:26](../../include/dom.h#L26)

```c
typedef enum dom_status
```

---

<a id="dom_ns"></a>

### `dom_ns`

`enum` | [include/dom.h:148](../../include/dom.h#L148)

```c
typedef enum dom_ns { DOM_NS_HTML = 0, DOM_NS_SVG = 1, DOM_NS_MATHML = 2 } dom_ns;
```

The namespace an element was created or parsed in; anything but SVG and MathML counts as HTML.

---

<a id="dom_place"></a>

### `dom_place`

`enum` | [include/dom.h:255](../../include/dom.h#L255)

```c
typedef enum dom_place
```

Where dom_move_children places the moved nodes (insertAdjacent* needs all four: "after this node" and "first" cannot be expressed by an element-only reference).

---

## Type Aliases

<a id="dom_node_id"></a>

### `dom_node_id`

`type_alias` | [include/dom.h:34](../../include/dom.h#L34)

```c
typedef uint32_t dom_node_id;
```

Integer node handle.

Assigned in document order at build time.

---

<a id="dom_index"></a>

### `dom_index`

`type_alias` | [include/dom.h:42](../../include/dom.h#L42)

```c
typedef struct dom_index dom_index;
```

Opaque queryable index.

---

## Functions

<a id="dom_free"></a>

### `dom_free`

`function` | [include/dom.h:50](../../include/dom.h#L50)

```c
void dom_free(dom_index *idx);
```

Idempotent; safe on NULL and safe to call twice.

Does not free the tree.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_anchor.c.md#llvmfuzzertestoneinput)

---

<a id="dom_node_count"></a>

### `dom_node_count`

`function` | [include/dom.h:53](../../include/dom.h#L53)

```c
size_t dom_node_count(const dom_index *idx);
```

Number of element nodes indexed.

NULL idx => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |

**Returns:** `size_t`

---

<a id="tree"></a>

### `tree`

`function` | [include/dom.h:61](../../include/dom.h#L61)

```c
* tree (the index only grows, so a node a script removed is still registered and must not be * found);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `grows` | `the index only` |  |  |
| `found` | `so a node a script removed is still registered and must not be *` |  |  |

**Returns:** `*`

---

<a id="dom_is_connected"></a>

### `dom_is_connected`

`function` | [include/dom.h:69](../../include/dom.h#L69)

```c
int dom_is_connected(const dom_index *idx, dom_node_id node);
```

Nonzero iff node is a valid element that is IN the document tree (a node a script detached stays indexed but is not connected).

NULL idx / invalid node => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_anchor.c.md#llvmfuzzertestoneinput)

---

<a id="count"></a>

### `count`

`function` | [include/dom.h:72](../../include/dom.h#L72)

```c
* match count (which may exceed cap, so the caller can size a buffer). */ /* getElementsByTagName: the elements IN the document, in tree order (dom_get_by_tag also lists the ones * a script created or
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cap` | `which may exceed` |  |  |
| `buffer` | `so the caller can size a` |  |  |

**Returns:** `* match`

*Called by:* [`PV_TABLE_FIXED`](include.page_view.h.md#pv_table_fixed)

---

<a id="dom_get_by_tag"></a>

### `dom_get_by_tag`

`function` | [include/dom.h:77](../../include/dom.h#L77)

```c
size_t dom_get_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `tag` | `char *` |  |  |
| `out` | `dom_node_id *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`jd_process_iframes`](src.js_embed.c.md#jd_process_iframes)

---

<a id="dom_get_by_class"></a>

### `dom_get_by_class`

`function` | [include/dom.h:79](../../include/dom.h#L79)

```c
size_t dom_get_by_class(const dom_index *idx, const char *cls, dom_node_id *out, size_t cap);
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

<a id="element"></a>

### `element`

`function` | [include/dom.h:110](../../include/dom.h#L110)

```c
* every custom element (Reddit's login sent each field twice). The engine's own walks keep the * piercing variants above. */ dom_node_id dom_tree_query_selector(const dom_index *idx, dom_node_id root,
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `twice` | `Reddit's login sent each field` |  |  |

**Returns:** `* every custom`

*Called by:* [`ANC_MAX_HANDLES`](include.anchor.h.md#anc_max_handles), [`PV_TABLE_FIXED`](include.page_view.h.md#pv_table_fixed)

---

<a id="dom_tree_query_selector_all"></a>

### `dom_tree_query_selector_all`

`function` | [include/dom.h:113](../../include/dom.h#L113)

```c
size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root, const char *selector, dom_node_id *out, size_t cap);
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

`function` | [include/dom.h:117](../../include/dom.h#L117)

```c
int dom_in_shadow_tree(const dom_index *idx, dom_node_id node);
```

1 when node lies inside a shadow tree, below a shadow root's top-level node (mirrored content).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `int`

---

<a id="dom_matches"></a>

### `dom_matches`

`function` | [include/dom.h:120](../../include/dom.h#L120)

```c
int dom_matches(const dom_index *idx, dom_node_id node, const char *selector);
```

Nonzero iff node itself matches the selector list (Element.matches).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `selector` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dom.c.md#llvmfuzzertestoneinput)

---

<a id="dom_document_position"></a>

### `dom_document_position`

`function` | [include/dom.h:130](../../include/dom.h#L130)

```c
size_t dom_document_position(const dom_index *idx, dom_node_id node);
```

0-based document-order position of node, or 0 if node is invalid.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `size_t`

---

<a id="dom_precedes"></a>

### `dom_precedes`

`function` | [include/dom.h:133](../../include/dom.h#L133)

```c
int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b);
```

Nonzero iff a precedes b in document order.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `a` | `dom_node_id` |  |  |
| `b` | `dom_node_id` |  |  |

**Returns:** `int`

---

<a id="dom_tag_name"></a>

### `dom_tag_name`

`function` `const` | [include/dom.h:151](../../include/dom.h#L151)

```c
const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`jd_process_iframes`](src.js_embed.c.md#jd_process_iframes)

---

<a id="dom_get_attribute"></a>

### `dom_get_attribute`

`function` `const` | [include/dom.h:154](../../include/dom.h#L154)

```c
const char *dom_get_attribute(const dom_index *idx, dom_node_id node, const char *name, size_t *len);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_anchor.c.md#llvmfuzzertestoneinput), [`jd_process_iframes`](src.js_embed.c.md#jd_process_iframes)

---

<a id="dom_attribute_names"></a>

### `dom_attribute_names`

`function` | [include/dom.h:161](../../include/dom.h#L161)

```c
size_t dom_attribute_names(const dom_index *idx, dom_node_id node, const char **names, size_t *lens, size_t cap);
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

---

<a id="document"></a>

### `document`

`function` | [include/dom.h:167](../../include/dom.h#L167)

```c
* repeated reads never grow the document (spec/dom.md 12). Copy it to keep it. */ const char *dom_text_content(dom_index *idx, dom_node_id node, size_t *len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/dom. 12` |  |  |

**Returns:** `* repeated reads never grow the`

---

<a id="dom_document_title"></a>

### `dom_document_title`

`function` `const` | [include/dom.h:171](../../include/dom.h#L171)

```c
const char *dom_document_title(const dom_index *idx, size_t *len);
```

Current document <title> text (borrowed), or NULL. *len excludes the NUL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="valid"></a>

### `valid`

`function` | [include/dom.h:176](../../include/dom.h#L176)

```c
* detached node stays valid (it just becomes unreachable from the root and is no * longer rendered). These never call lxb_dom_node_destroy. */ /* A counter that moves on every call that can change the
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rendered` | `it just becomes unreachable from the root and is no * longer` |  |  |

**Returns:** `* detached node stays`

*Called by:* [`dom_append_child`](src.dom.c.md#dom_append_child), [`dom_clone_node`](src.dom.c.md#dom_clone_node), [`dom_document_position`](src.dom.c.md#dom_document_position), [`dom_first_child`](src.dom.c.md#dom_first_child), [`dom_in_shadow_tree`](src.dom.c.md#dom_in_shadow_tree), [`dom_insert_before`](src.dom.c.md#dom_insert_before), [`dom_is_shadow_top`](src.dom.c.md#dom_is_shadow_top), [`dom_move_children`](src.dom.c.md#dom_move_children), [`dom_next_sibling`](src.dom.c.md#dom_next_sibling), [`dom_node_kind`](src.dom.c.md#dom_node_kind), [`dom_parent`](src.dom.c.md#dom_parent), [`dom_precedes`](src.dom.c.md#dom_precedes) and 10 more

---

<a id="dom_quirks"></a>

### `dom_quirks`

`function` | [include/dom.h:187](../../include/dom.h#L187)

```c
int dom_quirks(const dom_index *idx);
```

1 iff the document is in quirks mode (HTML 13.2.6.4.1): what document.compatMode calls BackCompat.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |

**Returns:** `int`

---

<a id="dom"></a>

### `DOM`

`function` | [include/dom.h:190](../../include/dom.h#L190)

```c
* DOM (a <canvas>'s pixels, spec/js_canvas.md 3), so the next derivation must not be skipped. */ void dom_note_repaint(dom_index *idx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `a <canvas>'s pixels, spec/js_canvas. 3` |  |  |

**Returns:** `*`

---

<a id="dom_set_sheet_off"></a>

### `dom_set_sheet_off`

`function` | [include/dom.h:195](../../include/dom.h#L195)

```c
void dom_set_sheet_off(dom_index *idx, dom_node_id node, int off);
```

The sheet of <style>/<link> node is out of the cascade by script (`sheet.disabled`).

Setting it counts as a mutation: the view derived before is stale.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `off` | `int` |  |  |

---

<a id="dom_sheet_off"></a>

### `dom_sheet_off`

`function` | [include/dom.h:196](../../include/dom.h#L196)

```c
int dom_sheet_off(const dom_index *idx, dom_node_id node);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `int`

---

<a id="apply"></a>

### `apply`

`function` | [include/dom.h:199](../../include/dom.h#L199)

```c
* apply (spec/csp.md): one refused is left empty. NULL: every one may. */ typedef int (*dom_style_ok_fn)(void *ctx, const char *text, size_t len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/csp.` |  |  |

**Returns:** `one refused is left empty. NULL: every one may. */ typedef int (*dom_style_ok_fn)(void *ctx, const char *text, size_t len)`

---

<a id="dom_set_style_gate"></a>

### `dom_set_style_gate`

`function` | [include/dom.h:201](../../include/dom.h#L201)

```c
void dom_set_style_gate(dom_index *idx, dom_style_ok_fn ok, void *ctx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `ok` | `dom_style_ok_fn` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="dom_set_focus"></a>

### `dom_set_focus`

`function` | [include/dom.h:207](../../include/dom.h#L207)

```c
void dom_set_focus(dom_index *idx, dom_node_id node, int visible);
```

Records node as the focused element the :focus* pseudo-classes match (DOM_NODE_NONE: none); visible: :focus-visible too.

Does not count as a mutation.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `visible` | `int` |  |  |

---

<a id="dom_set_shadow_top"></a>

### `dom_set_shadow_top`

`function` | [include/dom.h:211](../../include/dom.h#L211)

```c
void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on);
```

node is (on) or stops being a direct child of its parent's shadow root (spec/flat_tree.md).

An invalid id is a no-op.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `on` | `int` |  |  |

---

<a id="dom_is_shadow_top"></a>

### `dom_is_shadow_top`

`function` | [include/dom.h:212](../../include/dom.h#L212)

```c
int dom_is_shadow_top(const dom_index *idx, dom_node_id node);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `int`

---

<a id="cycle"></a>

### `cycle`

`function` | [include/dom.h:237](../../include/dom.h#L237)

```c
* Rejects a cycle (child being an ancestor of parent). Invalid handle / self / cycle * => DOM_ERR_NULL_ARG. */ dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `parent` | `child being an ancestor of` |  |  |

**Returns:** `* Rejects a`

---

<a id="parent"></a>

### `parent`

`function` | [include/dom.h:264](../../include/dom.h#L264)

```c
* child of parent (for the *_REF places) or an invalid handle => DOM_ERR_NULL_ARG. */ dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent, dom_place where, dom_node_id ref
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `places` | `for the *_REF` |  |  |

**Returns:** `* child of`

---

<a id="dom_node_kind"></a>

### `dom_node_kind`

`function` | [include/dom.h:289](../../include/dom.h#L289)

```c
int dom_node_kind(const dom_index *idx, dom_node_id node);
```

DOM_KIND_* of node, DOM_KIND_NONE for an invalid handle.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `int`

---

<a id="dom_tree_child_count"></a>

### `dom_tree_child_count`

`function` | [include/dom.h:304](../../include/dom.h#L304)

```c
uint32_t dom_tree_child_count(dom_index *idx, dom_node_id node, int elements);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `elements` | `int` |  |  |

**Returns:** `uint32_t`

---

<a id="dom_tree_text_content"></a>

### `dom_tree_text_content`

`function` `const` | [include/dom.h:306](../../include/dom.h#L306)

```c
const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len);
```

dom_text_content of the node's own tree: shadow content mirrored below a host is left out.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `node` | `dom_node_id` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="index"></a>

### `index`

`function` | [include/dom.h:315](../../include/dom.h#L315)

```c
* stays valid in the index (not freed). Invalid handle / not-a-child => DOM_ERR_NULL_ARG. */ dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `freed` | `not` |  |  |

**Returns:** `* stays valid in the`

---

<a id="length"></a>

### `length`

`function` | [include/dom.h:340](../../include/dom.h#L340)

```c
* length (no children => an owned empty string). Uses a chain of fixed-size * blocks internally so there is no hard cap — OOM from malloc is the only limit. * Invalid handle / NULL out => DOM_ERR_NULL
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `string` | `no children => an owned empty` |  |  |

**Returns:** `*`

---

<a id="process"></a>

### `process`

`function` | [include/dom.h:347](../../include/dom.h#L347)

```c
* modules in the same process (style resolution). NULL for a bad or non-element * handle. Valid until the next mutation of that node. */ const void *dom_native_node(const dom_index *idx, dom_node_id n
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `resolution` | `style` |  |  |

**Returns:** `* modules in the same`

---

<a id="sight"></a>

### `sight`

`function` | [include/dom.h:352](../../include/dom.h#L352)

```c
* first sight (an innerHTML subtree has no handles until something asks). Registration * is not a tree change: dom_mutation_count does not move. DOM_NODE_NONE for NULL args, * a node kind the index ne
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `asks` | `an innerHTML subtree has no handles until something` |  |  |

**Returns:** `* first`

---

## Macros

<a id="dom_node_none"></a>

### `DOM_NODE_NONE`

`macro` | [include/dom.h:37](../../include/dom.h#L37)

```c
#define DOM_NODE_NONE
```

"No such node" sentinel returned by lookups and navigation.

---

<a id="dom_node_page"></a>

### `DOM_NODE_PAGE`

`macro` | [include/dom.h:39](../../include/dom.h#L39)

```c
#define DOM_NODE_PAGE
```

Not a handle: in a pointer event, the point itself -- the reader looks up what is there.

---

<a id="dom_kind_none"></a>

### `DOM_KIND_NONE`

`macro` | [include/dom.h:280](../../include/dom.h#L280)

```c
#define DOM_KIND_NONE
```

--- text and comment nodes (spec/dom.md 9) ---
Character-data nodes get LAZY handles in the same arena: registered the first time
node-level navigation or creation reaches them. Element-only functions reject them.

---

<a id="dom_kind_element"></a>

### `DOM_KIND_ELEMENT`

`macro` | [include/dom.h:281](../../include/dom.h#L281)

```c
#define DOM_KIND_ELEMENT
```

---

<a id="dom_kind_text"></a>

### `DOM_KIND_TEXT`

`macro` | [include/dom.h:282](../../include/dom.h#L282)

```c
#define DOM_KIND_TEXT
```

the DOM nodeType numbers

---

<a id="dom_kind_comment"></a>

### `DOM_KIND_COMMENT`

`macro` | [include/dom.h:283](../../include/dom.h#L283)

```c
#define DOM_KIND_COMMENT
```

---

<a id="dom_max_handles"></a>

### `DOM_MAX_HANDLES`

`macro` | [include/dom.h:286](../../include/dom.h#L286)

```c
#define DOM_MAX_HANDLES
```

Upper bound of the handle arena (elements + lazy text/comment handles).

---
