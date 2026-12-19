# `include/dom.h`

> Source: [include/dom.h:1](../../include/dom.h#L1) | language `h` | coverage 54.1% | [API index](../index.md)

## Contents

- **Enums:** [`dom_status`](#dom_status), [`dom_place`](#dom_place)
- **Type Aliases:** [`dom_node_id`](#dom_node_id), [`dom_index`](#dom_index)
- **Functions:** [`dom_free`](#dom_free), [`dom_node_count`](#dom_node_count), [`tree`](#tree), [`dom_is_connected`](#dom_is_connected), [`count`](#count), [`dom_get_by_tag`](#dom_get_by_tag), [`dom_get_by_class`](#dom_get_by_class), [`dom_matches`](#dom_matches), [`dom_document_position`](#dom_document_position), [`dom_precedes`](#dom_precedes), [`dom_tag_name`](#dom_tag_name), [`dom_get_attribute`](#dom_get_attribute), [`dom_attribute_names`](#dom_attribute_names), [`document`](#document), [`dom_document_title`](#dom_document_title), [`valid`](#valid), [`DOM`](#dom), [`dom_set_focus`](#dom_set_focus), [`dom_set_shadow_top`](#dom_set_shadow_top), [`cycle`](#cycle), [`parent`](#parent), [`dom_node_kind`](#dom_node_kind), [`index`](#index), [`length`](#length), [`process`](#process), [`sight`](#sight)
- **Macros:** [`DOM_NODE_NONE`](#dom_node_none), [`DOM_KIND_NONE`](#dom_kind_none), [`DOM_KIND_ELEMENT`](#dom_kind_element), [`DOM_KIND_TEXT`](#dom_kind_text), [`DOM_KIND_COMMENT`](#dom_kind_comment), [`DOM_MAX_HANDLES`](#dom_max_handles)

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

<a id="dom_place"></a>

### `dom_place`

`enum` | [include/dom.h:216](../../include/dom.h#L216)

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

`type_alias` | [include/dom.h:40](../../include/dom.h#L40)

```c
typedef struct dom_index dom_index;
```

Opaque queryable index.

---

## Functions

<a id="dom_free"></a>

### `dom_free`

`function` | [include/dom.h:48](../../include/dom.h#L48)

```c
void dom_free(dom_index *idx);
```

Idempotent; safe on NULL and safe to call twice.

Does not free the tree.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_anchor.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_js_dom.c.md#llvmfuzzertestoneinput)

---

<a id="dom_node_count"></a>

### `dom_node_count`

`function` | [include/dom.h:51](../../include/dom.h#L51)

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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_js_dom.c.md#llvmfuzzertestoneinput)

---

<a id="tree"></a>

### `tree`

`function` | [include/dom.h:59](../../include/dom.h#L59)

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

`function` | [include/dom.h:65](../../include/dom.h#L65)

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

`function` | [include/dom.h:68](../../include/dom.h#L68)

```c
* match count (which may exceed cap, so the caller can size a buffer). */ /* getElementsByTagName: the elements IN the document, in tree order (dom_get_by_tag also lists the ones * a script created or
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cap` | `which may exceed` |  |  |
| `buffer` | `so the caller can size a` |  |  |

**Returns:** `* match`

*Called by:* [`PV_GAP_WORD_SPACE`](include.page_view.h.md#pv_gap_word_space)

---

<a id="dom_get_by_tag"></a>

### `dom_get_by_tag`

`function` | [include/dom.h:73](../../include/dom.h#L73)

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

`function` | [include/dom.h:75](../../include/dom.h#L75)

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

<a id="dom_matches"></a>

### `dom_matches`

`function` | [include/dom.h:104](../../include/dom.h#L104)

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

`function` | [include/dom.h:114](../../include/dom.h#L114)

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

`function` | [include/dom.h:117](../../include/dom.h#L117)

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

`function` `const` | [include/dom.h:131](../../include/dom.h#L131)

```c
const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len);
```

Lowercase qualified tag name, or NULL. *len (optional) excludes the NUL.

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

`function` `const` | [include/dom.h:134](../../include/dom.h#L134)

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

`function` | [include/dom.h:141](../../include/dom.h#L141)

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

`function` | [include/dom.h:147](../../include/dom.h#L147)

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

`function` `const` | [include/dom.h:151](../../include/dom.h#L151)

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

`function` | [include/dom.h:156](../../include/dom.h#L156)

```c
* detached node stays valid (it just becomes unreachable from the root and is no * longer rendered). These never call lxb_dom_node_destroy. */ /* A counter that moves on every call that can change the
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rendered` | `it just becomes unreachable from the root and is no * longer` |  |  |

**Returns:** `* detached node stays`

*Called by:* [`dom_append_child`](src.dom.c.md#dom_append_child), [`dom_clone_node`](src.dom.c.md#dom_clone_node), [`dom_document_position`](src.dom.c.md#dom_document_position), [`dom_first_child`](src.dom.c.md#dom_first_child), [`dom_insert_before`](src.dom.c.md#dom_insert_before), [`dom_move_children`](src.dom.c.md#dom_move_children), [`dom_next_sibling`](src.dom.c.md#dom_next_sibling), [`dom_node_kind`](src.dom.c.md#dom_node_kind), [`dom_parent`](src.dom.c.md#dom_parent), [`dom_precedes`](src.dom.c.md#dom_precedes), [`dom_remove_child`](src.dom.c.md#dom_remove_child), [`dom_set_focus`](src.dom.c.md#dom_set_focus) and 4 more

---

<a id="dom"></a>

### `DOM`

`function` | [include/dom.h:167](../../include/dom.h#L167)

```c
* DOM (a <canvas>'s pixels, spec/js_canvas.md 3), so the next derivation must not be skipped. */ void dom_note_repaint(dom_index *idx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `a <canvas>'s pixels, spec/js_canvas. 3` |  |  |

**Returns:** `*`

---

<a id="dom_set_focus"></a>

### `dom_set_focus`

`function` | [include/dom.h:172](../../include/dom.h#L172)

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

`function` | [include/dom.h:176](../../include/dom.h#L176)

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

<a id="cycle"></a>

### `cycle`

`function` | [include/dom.h:198](../../include/dom.h#L198)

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

`function` | [include/dom.h:225](../../include/dom.h#L225)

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

`function` | [include/dom.h:250](../../include/dom.h#L250)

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

<a id="index"></a>

### `index`

`function` | [include/dom.h:266](../../include/dom.h#L266)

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

`function` | [include/dom.h:291](../../include/dom.h#L291)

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

`function` | [include/dom.h:298](../../include/dom.h#L298)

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

`function` | [include/dom.h:303](../../include/dom.h#L303)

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

<a id="dom_kind_none"></a>

### `DOM_KIND_NONE`

`macro` | [include/dom.h:241](../../include/dom.h#L241)

```c
#define DOM_KIND_NONE
```

--- text and comment nodes (spec/dom.md 9) ---
Character-data nodes get LAZY handles in the same arena: registered the first time
node-level navigation or creation reaches them. Element-only functions reject them.

---

<a id="dom_kind_element"></a>

### `DOM_KIND_ELEMENT`

`macro` | [include/dom.h:242](../../include/dom.h#L242)

```c
#define DOM_KIND_ELEMENT
```

---

<a id="dom_kind_text"></a>

### `DOM_KIND_TEXT`

`macro` | [include/dom.h:243](../../include/dom.h#L243)

```c
#define DOM_KIND_TEXT
```

the DOM nodeType numbers

---

<a id="dom_kind_comment"></a>

### `DOM_KIND_COMMENT`

`macro` | [include/dom.h:244](../../include/dom.h#L244)

```c
#define DOM_KIND_COMMENT
```

---

<a id="dom_max_handles"></a>

### `DOM_MAX_HANDLES`

`macro` | [include/dom.h:247](../../include/dom.h#L247)

```c
#define DOM_MAX_HANDLES
```

Upper bound of the handle arena (elements + lazy text/comment handles).

---
