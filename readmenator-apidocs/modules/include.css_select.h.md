# `include/css_select.h`

> Source: [include/css_select.h:1](../../include/css_select.h#L1) | language `h` | coverage 68.4% | [API index](../index.md)

## Contents

- **Structs:** [`css_attr_match`](#css_attr_match), [`css_sub_sel`](#css_sub_sel), [`css_pseudo_match`](#css_pseudo_match), [`css_compound`](#css_compound), [`css_sel`](#css_sel), [`csel_is_alt`](#csel_is_alt)
- **Type Aliases:** [`tag`](#tag), [`comb`](#comb)
- **Functions:** [`csel_sub_class`](#csel_sub_class), [`csel_compact_size`](#csel_compact_size), [`csel_compact_dup`](#csel_compact_dup), [`csel_parse`](#csel_parse), [`csel_expand_is`](#csel_expand_is), [`csel_is_shadow_scoped`](#csel_is_shadow_scoped), [`document`](#document), [`csel_state_hit`](#csel_state_hit), [`csel_matches`](#csel_matches), [`csel_element_feature_bits`](#csel_element_feature_bits), [`csel_element_attr_bits`](#csel_element_attr_bits), [`csel_anc_reject`](#csel_anc_reject), [`conservative`](#conservative), [`identifier`](#identifier), [`csel_emit_utf8`](#csel_emit_utf8), [`csel_unescape`](#csel_unescape), [`csel_escape_len`](#csel_escape_len), [`csel_ident_fold`](#csel_ident_fold), [`csel_ident_eq`](#csel_ident_eq), [`csel_read_ident`](#csel_read_ident), [`csel_attr_value_ok`](#csel_attr_value_ok), [`csel_has_matches`](#csel_has_matches), [`csel_node_state`](#csel_node_state), [`csel_decl_end`](#csel_decl_end), [`csel_lower_ch`](#csel_lower_ch), [`csel_ci_eq`](#csel_ci_eq), [`csel_ci_starts`](#csel_ci_starts), [`csel_span_eq`](#csel_span_eq), [`csel_substr`](#csel_substr), [`csel_ident_ch`](#csel_ident_ch)
- **Macros:** [`CSS_TOK_MAX`](#css_tok_max), [`CSS_VAL_TOK_MAX`](#css_val_tok_max), [`CSS_MAX_CLASSES_PER_SEL`](#css_max_classes_per_sel), [`CSEL_TOP_ATTR`](#csel_top_attr), [`CSS_MAX_SUB_SELS`](#css_max_sub_sels), [`CSS_SUB_MAX_ATTRS`](#css_sub_max_attrs), [`CSS_SUB_MAX_PSEUDOS`](#css_sub_max_pseudos), [`CSEL_SUB_IS_ARG`](#csel_sub_is_arg), [`CSEL_IS_TEXT_MAX`](#csel_is_text_max), [`CSEL_IS_MAX_ALT`](#csel_is_max_alt), [`CSEL_ATTRS_KNOWN`](#csel_attrs_known), [`CSEL_FOLD_PREFIX`](#csel_fold_prefix), [`CSEL_FOLD_MARK`](#csel_fold_mark), [`CSEL_IDENT_SCRATCH`](#csel_ident_scratch)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class css_attr_match
    <<struct>> css_attr_match
    class css_attr_match_name
    <<type_alias>> css_attr_match_name
    class tag
    <<type_alias>> tag
    class css_sub_sel
    <<struct>> css_sub_sel
    class css_pseudo_match
    <<struct>> css_pseudo_match
    class css_pseudo_match_kind
    <<type_alias>> css_pseudo_match_kind
    class css_compound
    <<struct>> css_compound
    class css_compound_tag
    <<type_alias>> css_compound_tag
    class comb
    <<type_alias>> comb
    class css_sel
    <<struct>> css_sel
    class csel_is_alt
    <<struct>> csel_is_alt
    class csel_is_alt_text
    <<type_alias>> csel_is_alt_text
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_include_css_select_h__csel_ci_eq(["csel_ci_eq"])
    n_include_css_select_h__csel_lower_ch(["csel_lower_ch"])
    n_include_css_select_h__csel_ci_starts(["csel_ci_starts"])
    n_include_css_select_h__csel_span_eq(["csel_span_eq"])
    n_include_css_select_h__csel_substr(["csel_substr"])
    n_include_css_select_h__CSEL_SUB_IS_ARG(["CSEL_SUB_IS_ARG"])
    n_src_shims_font_face_js__FontFaceSet_has["font_face.FontFaceSet.has"]
    n_include_css_select_h__csel_ci_eq --> n_include_css_select_h__csel_lower_ch
    n_include_css_select_h__csel_ci_starts --> n_include_css_select_h__csel_lower_ch
    n_include_css_select_h__csel_span_eq --> n_include_css_select_h__csel_lower_ch
    n_include_css_select_h__csel_substr --> n_include_css_select_h__csel_span_eq
    n_include_css_select_h__CSEL_SUB_IS_ARG -.-> n_src_shims_font_face_js__FontFaceSet_has
```

## Structs

<a id="css_attr_match"></a>

### `css_attr_match`

`struct` | [include/css_select.h:104](../../include/css_select.h#L104)

```c
typedef struct css_attr_match
```

One attribute selector inside a compound: name OP value, with a case flag.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`name`](#css_attr_match-name) | type_alias | One attribute selector inside a compound: name OP value, with a case flag. |

<a id="css_attr_match-name"></a>

#### `css_attr_match.name`

`type_alias` | [include/css_select.h:104](../../include/css_select.h#L104)

```c
typedef struct css_attr_match { char name[CSS_TOK_MAX];
```

One attribute selector inside a compound: name OP value, with a case flag.

---

<a id="css_sub_sel"></a>

### `css_sub_sel`

`struct` | [include/css_select.h:111](../../include/css_select.h#L111)

```c
typedef struct css_sub_sel
```

---

<a id="css_pseudo_match"></a>

### `css_pseudo_match`

`struct` | [include/css_select.h:143](../../include/css_select.h#L143)

```c
typedef struct css_pseudo_match
```

One pseudo-class inside a compound. a/b are the An+B coefficients of the nth-child family (unused otherwise). sub_first/sub_count index into the parent css_sel.subs[] for :not/:is/:where, or -1/0 for no sub-selectors.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`kind`](#css_pseudo_match-kind) | type_alias | One pseudo-class inside a compound. a/b are the An+B coefficients of the nth-child family (unused otherwise). sub_first/sub_count index into the parent... |

<a id="css_pseudo_match-kind"></a>

#### `css_pseudo_match.kind`

`type_alias` | [include/css_select.h:143](../../include/css_select.h#L143)

```c
typedef struct css_pseudo_match { int kind;
```

One pseudo-class inside a compound. a/b are the An+B coefficients of the nth-child family (unused otherwise). sub_first/sub_count index into the parent css_sel.subs[] for :not/:is/:where, or -1/0 for no sub-selectors.

---

<a id="css_compound"></a>

### `css_compound`

`struct` | [include/css_select.h:155](../../include/css_select.h#L155)

```c
typedef struct css_compound
```

One compound selector: optional type, optional id, zero+ classes, zero+ [attr], zero+ pseudo-classes.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`tag`](#css_compound-tag) | type_alias | One compound selector: optional type, optional id, zero+ classes, zero+ [attr], zero+ pseudo-classes. |

<a id="css_compound-tag"></a>

#### `css_compound.tag`

`type_alias` | [include/css_select.h:155](../../include/css_select.h#L155)

```c
typedef struct css_compound { char tag[CSS_TOK_MAX];
```

One compound selector: optional type, optional id, zero+ classes, zero+ [attr], zero+ pseudo-classes.

---

<a id="css_sel"></a>

### `css_sel`

`struct` | [include/css_select.h:172](../../include/css_select.h#L172)

```c
typedef struct css_sel
```

A complex selector: a chain of compounds, parts[nparts-1] being the subject (the element a rule styles). comb[k] (k>=1) is the combinator to the LEFT of parts[k]; comb[0] is unused.

A single compound is nparts == 1. subs[] holds sub-selectors for :not()/:is()/:where() pseudo-classes, indexed by css_pseudo_match.sub_first.

---

<a id="csel_is_alt"></a>

### `csel_is_alt`

`struct` | [include/css_select.h:229](../../include/css_select.h#L229)

```c
typedef struct csel_is_alt
```

When the FIRST compound of the complex selector s[a,b) holds `:is(...)` or `:where(...)` one of whose arguments has a combinator, or with more arguments than a selector has slots (CSS_MAX_SUB_SELS: they are dealt out in groups), the selector is rewritten as a list of plain selectors that together match exactly the same elements: X:is(S1, P c Q) R  ->  X:is(S1) R ,  P c (X+Q) R (X+Q = one compound with both sets of conditions).

Each alternative carries the specificity of the ORIGINAL selector (:is() = its most specific argument, :where() = 0), which the caller stores over what csel_parse computed for the rewritten text. Applied repeatedly while the result still qualifies (nested :is()). Returns 1 when the selector was rewritten: *nout alternatives are in out[0..cap) (each text NUL-terminated; 0 alternatives = it can never match, e.g. `b:is(.w i)`). Returns 0 * when it does not qualify or does not fit: parse it as written. define CSEL_IS_TEXT_MAX 512 define CSEL_IS_MAX_ALT  8

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`text`](#csel_is_alt-text) | type_alias | When the FIRST compound of the complex selector s[a,b) holds `:is(...)` or `:where(...)` one of whose arguments has a combinator, or with more arguments than a... |

<a id="csel_is_alt-text"></a>

#### `csel_is_alt.text`

`type_alias` | [include/css_select.h:229](../../include/css_select.h#L229)

```c
typedef struct csel_is_alt { char text[CSEL_IS_TEXT_MAX];
```

When the FIRST compound of the complex selector s[a,b) holds `:is(...)` or `:where(...)` one of whose arguments has a combinator, or with more arguments than a selector has slots (CSS_MAX_SUB_SELS: they are dealt out in groups), the selector is rewritten as a list of plain selectors that together match exactly the same elements: X:is(S1, P c Q) R  ->  X:is(S1) R ,  P c (X+Q) R (X+Q = one compound with both sets of conditions).

Each alternative carries the specificity of the ORIGINAL selector (:is() = its most specific argument, :where() = 0), which the caller stores over what csel_parse computed for the rewritten text. Applied repeatedly while the result still qualifies (nested :is()). Returns 1 when the selector was rewritten: *nout alternatives are in out[0..cap) (each text NUL-terminated; 0 alternatives = it can never match, e.g. `b:is(.w i)`). Returns 0 * when it does not qualify or does not fit: parse it as written. define CSEL_IS_TEXT_MAX 512 define CSEL_IS_MAX_ALT  8

---

## Type Aliases

<a id="tag"></a>

### `tag`

`type_alias` | [include/css_select.h:110](../../include/css_select.h#L110)

```c
typedef struct css_sub_sel { char tag[CSS_TOK_MAX];
```

---

<a id="comb"></a>

### `comb`

`type_alias` | [include/css_select.h:172](../../include/css_select.h#L172)

```c
typedef struct css_sel { int comb[CSS_MAX_COMPOUNDS];
```

A complex selector: a chain of compounds, parts[nparts-1] being the subject (the element a rule styles). comb[k] (k>=1) is the combinator to the LEFT of parts[k]; comb[0] is unused.

A single compound is nparts == 1. subs[] holds sub-selectors for :not()/:is()/:where() pseudo-classes, indexed by css_pseudo_match.sub_first.

---

## Functions

<a id="csel_sub_class"></a>

### `csel_sub_class`

`function` | [include/css_select.h:135](../../include/css_select.h#L135)

```c
int csel_sub_class(const css_sub_sel *sub, int k, char *out);
```

The k-th class of a sub-selector, copied to out (CSS_TOK_MAX bytes).

0 past the last.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sub` | `css_sub_sel *` |  |  |
| `k` | `int` |  |  |
| `out` | `char *` |  |  |

**Returns:** `int`

---

<a id="csel_compact_size"></a>

### `csel_compact_size`

`function` | [include/css_select.h:203](../../include/css_select.h#L203)

```c
size_t csel_compact_size(int nparts);
```

Bytes a selector with `nparts` compounds needs: the header plus the compounds it uses.

A full css_sel is ~12.8 KiB; a typical rule selector (1-3 compounds) needs a third of that, and a stylesheet holds tens of thousands of them.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `nparts` | `int` |  |  |

**Returns:** `size_t`

---

<a id="csel_compact_dup"></a>

### `csel_compact_dup`

`function` | [include/css_select.h:208](../../include/css_select.h#L208)

```c
css_sel *csel_compact_dup(const css_sel *sel);
```

Heap copy of *sel holding only the compounds in use (free()d by the caller); NULL on OOM or a selector with nparts outside [1, CSS_MAX_COMPOUNDS].

The copy is read-only for matching: parts[k] for k >= nparts is not backed by memory.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sel` | `css_sel *` |  |  |

**Returns:** `css_sel *`

---

<a id="csel_parse"></a>

### `csel_parse`

`function` | [include/css_select.h:212](../../include/css_select.h#L212)

```c
int csel_parse(const char *s, size_t a, size_t b, css_sel *sel);
```

Parses the complex selector s[a,b) into *sel (spec computed; order/rule left to the caller).

Returns 1 if supported, 0 to drop the selector (fail closed).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `a` | `size_t` |  |  |
| `b` | `size_t` |  |  |
| `sel` | `css_sel *` |  |  |

**Returns:** `int`

---

<a id="csel_expand_is"></a>

### `csel_expand_is`

`function` | [include/css_select.h:233](../../include/css_select.h#L233)

```c
int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap, size_t *nout);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `a` | `size_t` |  |  |
| `b` | `size_t` |  |  |
| `out` | `csel_is_alt *` |  |  |
| `cap` | `size_t` |  |  |
| `nout` | `size_t *` |  |  |

**Returns:** `int`

---

<a id="csel_is_shadow_scoped"></a>

### `csel_is_shadow_scoped`

`function` | [include/css_select.h:237](../../include/css_select.h#L237)

```c
int csel_is_shadow_scoped(const css_sel *sel);
```

True when sel is a shadow root's own rule: the scope attribute spec/js_dom.md 7k.1 writes into it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sel` | `css_sel *` |  |  |

**Returns:** `int`

---

<a id="document"></a>

### `document`

`function` | [include/css_select.h:240](../../include/css_select.h#L240)

```c
* of the document (css_sel.pierces == 0) does not style it. */ int csel_in_shadow(const css_element *el);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pierces` | `css_sel.` | `= 0` |  |

**Returns:** `* of the`

---

<a id="csel_state_hit"></a>

### `csel_state_hit`

`function` | [include/css_select.h:244](../../include/css_select.h#L244)

```c
int csel_state_hit(const css_sel *sel, unsigned bits, const css_element *el);
```

css_sheet_state_hit for one selector (include/css.h).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sel` | `css_sel *` |  |  |
| `bits` | `unsigned` |  |  |
| `el` | `css_element *` |  |  |

**Returns:** `int`

---

<a id="csel_matches"></a>

### `csel_matches`

`function` | [include/css_select.h:253](../../include/css_select.h#L253)

```c
int csel_matches(const css_sel *sel, const css_element *el, const char *target_id, int allow_pseudo_el, int *pseudo_kind);
```

True if *sel matches element *el against its ancestor chain. target_id (optional) is the URL fragment for :target matching; NULL -> never matches. allow_pseudo_el: 1 = CSS cascade mode (::before/::after match), 0 = DOM query mode (pseudo-elements never match real elements). pseudo_kind (optional, may be NULL): when non-NULL and the subject compound matched via PSEUDO_BEFORE or PSEUDO_AFTER, *pseudo_kind is set to that pseudo-element kind; otherwise set to -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sel` | `css_sel *` |  |  |
| `el` | `css_element *` |  |  |
| `target_id` | `char *` |  |  |
| `allow_pseudo_el` | `int` |  |  |
| `pseudo_kind` | `int *` |  |  |

**Returns:** `int`

---

<a id="csel_element_feature_bits"></a>

### `csel_element_feature_bits`

`function` | [include/css_select.h:261](../../include/css_select.h#L261)

```c
unsigned long long csel_element_feature_bits(const css_element *e);
```

Ancestor filter. csel_element_feature_bits: the bits of one element's tag, id and classes (two bits per feature, hashed the way csel_ident_eq compares). csel_anc_reject: 1 when the selector REQUIRES a feature that none of the element's ancestors has (or that the element itself lacks: a class or tag of its own compound), so it cannot match and need not be evaluated; 0 when it might.

Conservative by construction: no bloom (anc_bloom_valid == 0) or no requirement answers 0, and only compounds reachable through descendant/child combinators count.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `css_element *` |  |  |

**Returns:** `unsigned long long`

*Called by:* [`cch_element_matches_any_in`](src.css_chain.c.md#cch_element_matches_any_in), [`cch_element_style_path`](src.css_chain.c.md#cch_element_style_path), [`demand`](src.css_chain.c.md#demand)

---

<a id="csel_element_attr_bits"></a>

### `csel_element_attr_bits`

`function` | [include/css_select.h:265](../../include/css_select.h#L265)

```c
unsigned long long csel_element_attr_bits(const css_element *e);
```

The element's attribute names, one bit each, plus CSEL_ATTRS_KNOWN: css_element.own_attrs.

A view * that leaves it 0 does not know them, and no selector is refused for an attribute. define CSEL_ATTRS_KNOWN (1ull << 63)

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `css_element *` |  |  |

**Returns:** `unsigned long long`

*Called by:* [`cch_element_style_path`](src.css_chain.c.md#cch_element_style_path), [`demand`](src.css_chain.c.md#demand)

---

<a id="csel_anc_reject"></a>

### `csel_anc_reject`

`function` `inline` `static` | [include/css_select.h:266](../../include/css_select.h#L266)

```c
static inline int csel_anc_reject(const css_sel *sel, const css_element *el)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sel` | `css_sel *` |  |  |
| `el` | `css_element *` |  |  |

**Returns:** `int`

---

<a id="conservative"></a>

### `conservative`

`function` | [include/css_select.h:274](../../include/css_select.h#L274)

```c
* Pure and conservative (anything unrecognised answers 1). A selector that answers 0 matches * from the element's own tag/id/classes/attributes and its ancestors alone, so the caller can * skip scanni
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `answers` | `anything unrecognised 1` |  |  |

**Returns:** `* Pure and`

---

<a id="identifier"></a>

### `identifier`

`function` | [include/css_select.h:280](../../include/css_select.h#L280)

```c
* A selector identifier (tag, .class, #id) is read with CSS escapes decoded * (`.md\:flex` is the class "md:flex") and stored in a CSS_TOK_MAX slot. One that * does not fit is FOLDED: its first CSEL_F
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `class` |  |  |  |
| `id` |  |  |  |

**Returns:** `* A selector`

---

<a id="csel_emit_utf8"></a>

### `csel_emit_utf8`

`function` | [include/css_select.h:292](../../include/css_select.h#L292)

```c
size_t csel_emit_utf8(unsigned int cp, char *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cp` | `unsigned int` |  |  |
| `out` | `char *` |  |  |

**Returns:** `size_t`

---

<a id="csel_unescape"></a>

### `csel_unescape`

`function` | [include/css_select.h:294](../../include/css_select.h#L294)

```c
void csel_unescape(char *dst, size_t cap, const char *src, size_t n);
```

Decodes CSS escapes in src[0,n) into dst (cap bytes, NUL-terminated, truncates).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `char *` |  |  |
| `cap` | `size_t` |  |  |
| `src` | `char *` |  |  |
| `n` | `size_t` |  |  |

---

<a id="csel_escape_len"></a>

### `csel_escape_len`

`function` | [include/css_select.h:296](../../include/css_select.h#L296)

```c
size_t csel_escape_len(const char *s, size_t i, size_t b);
```

Bytes the escape starting at s[i] occupies (0 when s[i] does not start one).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `i` | `size_t` |  |  |
| `b` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="csel_ident_fold"></a>

### `csel_ident_fold`

`function` | [include/css_select.h:298](../../include/css_select.h#L298)

```c
void csel_ident_fold(const char *src, size_t len, char *dst);
```

dst (CSS_TOK_MAX bytes) receives src[0,len) as-is, or folded when too long.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `src` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `dst` | `char *` |  |  |

---

<a id="csel_ident_eq"></a>

### `csel_ident_eq`

`function` | [include/css_select.h:300](../../include/css_select.h#L300)

```c
int csel_ident_eq(const char *stored, const char *tok, size_t tlen);
```

A stored (possibly folded) identifier against an element token of tlen bytes.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `stored` | `char *` |  |  |
| `tok` | `char *` |  |  |
| `tlen` | `size_t` |  |  |

**Returns:** `int`

---

<a id="csel_read_ident"></a>

### `csel_read_ident`

`function` | [include/css_select.h:303](../../include/css_select.h#L303)

```c
int csel_read_ident(const char *s, size_t *ip, size_t b, char *dst, int lower);
```

Reads an identifier at s[*ip] (escapes decoded, non-ASCII kept, lowercased when lower != 0) into dst (CSS_TOK_MAX).

Returns 0, *ip untouched, when none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `ip` | `size_t *` |  |  |
| `b` | `size_t` |  |  |
| `dst` | `char *` |  |  |
| `lower` | `int` |  |  |

**Returns:** `int`

---

<a id="csel_attr_value_ok"></a>

### `csel_attr_value_ok`

`function` | [include/css_select.h:306](../../include/css_select.h#L306)

```c
int csel_attr_value_ok(const css_attr_match *am, const char *v);
```

Attribute selector am against an attribute's value (NULL = the element has none).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `am` | `css_attr_match *` |  |  |
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="csel_has_matches"></a>

### `csel_has_matches`

`function` | [include/css_select.h:311](../../include/css_select.h#L311)

```c
int csel_has_matches(const css_sel *sel, const css_pseudo_match *pm, const void *dom_node);
```

1 when some element stands to dom_node (a lxb_dom_node_t *) as the :has() list pm asks.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sel` | `css_sel *` |  |  |
| `pm` | `css_pseudo_match *` |  |  |
| `dom_node` | `void *` |  |  |

**Returns:** `int`

---

<a id="csel_node_state"></a>

### `csel_node_state`

`function` | [include/css_select.h:313](../../include/css_select.h#L313)

```c
unsigned csel_node_state(const void *dom_node);
```

The CSEL_STATE_* bits the document's dynamic state (css_chain.h cch_state) gives an element.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dom_node` | `void *` |  |  |

**Returns:** `unsigned`

---

<a id="csel_decl_end"></a>

### `csel_decl_end`

`function` | [include/css_select.h:318](../../include/css_select.h#L318)

```c
size_t csel_decl_end(const char *s, size_t i, size_t b, int stop_brace);
```

Index of the ';' ending the declaration that starts at s[i] (or of a '}' when stop_brace), or b: separators inside quotes, inside (...) such as url(data:a;b), or escaped, are not separators (CSS Syntax 5 section 5.4.4).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `i` | `size_t` |  |  |
| `b` | `size_t` |  |  |
| `stop_brace` | `int` |  |  |

**Returns:** `size_t`

*Called by:* [`cvr_collect_decls`](src.css_vars.c.md#cvr_collect_decls)

---

<a id="csel_lower_ch"></a>

### `csel_lower_ch`

`function` `inline` `static` | [include/css_select.h:322](../../include/css_select.h#L322)

```c
static inline char csel_lower_ch(char c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `char` |  |  |

**Returns:** `char`

*Called by:* [`csel_ci_eq`](#csel_ci_eq), [`csel_ci_starts`](#csel_ci_starts), [`csel_span_eq`](#csel_span_eq), [`parse_block`](src.css.c.md#parse_block), [`font_list_alias`](src.css_expand_fx.c.md#font_list_alias), [`CG_RAD_PX_MAX`](src.css_gradient.c.md#cg_rad_px_max), [`gradient`](src.css_gradient.c.md#gradient), [`sRGB`](src.css_gradient.c.md#srgb), [`css_fold_numbers`](src.css_number.c.md#css_fold_numbers), [`len_rebase`](src.css_rebase.c.md#len_rebase), [`csel_read_ident`](src.css_select.c.md#csel_read_ident)

---

<a id="csel_ci_eq"></a>

### `csel_ci_eq`

`function` `inline` `static` | [include/css_select.h:326](../../include/css_select.h#L326)

```c
static inline int csel_ci_eq(const char *a, const char *b)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `char *` |  |  |
| `b` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_lower_ch`](#csel_lower_ch)

*Called by:* [`css_wide_keyword`](src.css.c.md#css_wide_keyword), [`expand_background_layer`](src.css.c.md#expand_background_layer), [`interp_accent_color`](src.css.c.md#interp_accent_color), [`interp_appearance`](src.css.c.md#interp_appearance), [`interp_backface_visibility`](src.css.c.md#interp_backface_visibility), [`interp_bg_attachment`](src.css.c.md#interp_bg_attachment), [`interp_bg_clip`](src.css.c.md#interp_bg_clip), [`interp_bg_origin`](src.css.c.md#interp_bg_origin), [`interp_bg_size`](src.css.c.md#interp_bg_size), [`interp_border_collapse`](src.css.c.md#interp_border_collapse), [`interp_border_style`](src.css.c.md#interp_border_style), [`interp_boxsizing`](src.css.c.md#interp_boxsizing) and 87 more

---

<a id="csel_ci_starts"></a>

### `csel_ci_starts`

`function` `inline` `static` | [include/css_select.h:335](../../include/css_select.h#L335)

```c
static inline int csel_ci_starts(const char *a, const char *p)
```

True if a starts with the (lowercase) prefix p, case-insensitively.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `char *` |  |  |
| `p` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_lower_ch`](#csel_lower_ch)

*Called by:* [`cb_interp_justify`](src.css_box.c.md#cb_interp_justify), [`interp_align_kw`](src.css_expand_fx.c.md#interp_align_kw)

---

<a id="csel_span_eq"></a>

### `csel_span_eq`

`function` `inline` `static` | [include/css_select.h:344](../../include/css_select.h#L344)

```c
static inline int csel_span_eq(const char *a, const char *b, size_t n, int ci)
```

True if a[0,n) equals b[0,n) up to n chars (b NUL-terminated), case-folded when ci.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `char *` |  |  |
| `b` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `ci` | `int` |  |  |

**Returns:** `int`

*Calls:* [`csel_lower_ch`](#csel_lower_ch)

*Called by:* [`csel_substr`](#csel_substr), [`interp_color_scheme`](src.css.c.md#interp_color_scheme), [`cb_emit_len`](src.css_box.c.md#cb_emit_len), [`function`](src.css_expand_fx.c.md#function), [`csel_attr_value_ok`](src.css_select.c.md#csel_attr_value_ok)

---

<a id="csel_substr"></a>

### `csel_substr`

`function` `inline` `static` | [include/css_select.h:355](../../include/css_select.h#L355)

```c
static inline int csel_substr(const char *hay, const char *needle, int ci)
```

Substring test (used both to drop any value carrying url() — always ci — and by the attribute `*=` operator).

A non-empty needle only; an empty one never matches.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `hay` | `char *` |  |  |
| `needle` | `char *` |  |  |
| `ci` | `int` |  |  |

**Returns:** `int`

*Calls:* [`csel_span_eq`](#csel_span_eq)

*Called by:* [`cb_expand_grid_template_cols`](src.css_box.c.md#cb_expand_grid_template_cols), [`cb_expand_grid_template_rows`](src.css_box.c.md#cb_expand_grid_template_rows), [`csel_attr_value_ok`](src.css_select.c.md#csel_attr_value_ok), [`ct_expand_shadow`](src.css_text.c.md#ct_expand_shadow), [`ct_interp_fontfamily`](src.css_text.c.md#ct_interp_fontfamily), [`ct_interp_liststyle`](src.css_text.c.md#ct_interp_liststyle)

---

<a id="csel_ident_ch"></a>

### `csel_ident_ch`

`function` `inline` `static` | [include/css_select.h:363](../../include/css_select.h#L363)

```c
static inline int csel_ident_ch(char c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `char` |  |  |

**Returns:** `int`

*Called by:* [`parse_block`](src.css.c.md#parse_block), [`cb_math_pick`](src.css_box.c.md#cb_math_pick), [`csel_read_ident`](src.css_select.c.md#csel_read_ident), [`cvr_collect_decls`](src.css_vars.c.md#cvr_collect_decls)

---

## Macros

<a id="css_tok_max"></a>

### `CSS_TOK_MAX`

`macro` | [include/css_select.h:27](../../include/css_select.h#L27)

```c
#define CSS_TOK_MAX
```

Bytes of one name of a selector (tag, class, id, attribute), NUL included.

---

<a id="css_val_tok_max"></a>

### `CSS_VAL_TOK_MAX`

`macro` | [include/css_select.h:31](../../include/css_select.h#L31)

```c
#define CSS_VAL_TOK_MAX
```

Bytes of one component of a declaration's value, NUL included.

Not the selector's bound: a fluid spacing scale resolves its variables to `calc(calc(clamp(...) + 1.5em + clamp(...)) + ...)`, one component of a `padding`, and at 64 the whole declaration was lost.

---

<a id="css_max_classes_per_sel"></a>

### `CSS_MAX_CLASSES_PER_SEL`

`macro` | [include/css_select.h:32](../../include/css_select.h#L32)

```c
#define CSS_MAX_CLASSES_PER_SEL
```

---

<a id="csel_top_attr"></a>

### `CSEL_TOP_ATTR`

`macro` | [include/css_select.h:95](../../include/css_select.h#L95)

```c
#define CSEL_TOP_ATTR
```

Host mark of an element in the top layer: "p" an open popover, "m" a modal dialog.

---

<a id="css_max_sub_sels"></a>

### `CSS_MAX_SUB_SELS`

`macro` | [include/css_select.h:99](../../include/css_select.h#L99)

```c
#define CSS_MAX_SUB_SELS
```

Sub-selector for :not()/:is()/:where(): simple compounds with only tag/.class/#id/[attr]/simple pseudo-classes, joined by descendant/child combinators.

Bounded: CSS_MAX_SUB_SELS per selector, a functional pseudo-class inside an argument is one level deep.

---

<a id="css_sub_max_attrs"></a>

### `CSS_SUB_MAX_ATTRS`

`macro` | [include/css_select.h:100](../../include/css_select.h#L100)

```c
#define CSS_SUB_MAX_ATTRS
```

---

<a id="css_sub_max_pseudos"></a>

### `CSS_SUB_MAX_PSEUDOS`

`macro` | [include/css_select.h:101](../../include/css_select.h#L101)

```c
#define CSS_SUB_MAX_PSEUDOS
```

---

<a id="csel_sub_is_arg"></a>

### `CSEL_SUB_IS_ARG`

`macro` | [include/css_select.h:138](../../include/css_select.h#L138)

```c
#define CSEL_SUB_IS_ARG(sub)
```

The slot opens an argument of the outer pseudo-class (not a left compound, not a nested one).

*Calls:* [`FontFaceSet.has`](src.shims.font_face.js.md#fontfaceset-has)

*Called by:* [`csel_has_matches`](src.css_has.c.md#csel_has_matches)

---

<a id="csel_is_text_max"></a>

### `CSEL_IS_TEXT_MAX`

`macro` | [include/css_select.h:227](../../include/css_select.h#L227)

```c
#define CSEL_IS_TEXT_MAX
```

:is()/:where() with a COMPLEX argument (spec/css_select.md "Argumentos complejos").

When the FIRST compound of the complex selector s[a,b) holds `:is(...)` or `:where(...)` one of whose arguments has a combinator, or with more arguments than a selector has slots (CSS_MAX_SUB_SELS: they are dealt out in groups), the selector is rewritten as a list of plain selectors that together match exactly the same elements: X:is(S1, P c Q) R  ->  X:is(S1) R ,  P c (X+Q) R (X+Q = one compound with both sets of conditions). Each alternative carries the specificity of the ORIGINAL selector (:is() = its most specific argument, :where() = 0), which the caller stores over what csel_parse computed for the rewritten text. Applied repeatedly while the result still qualifies (nested :is()). Returns 1 when the selector was rewritten: *nout alternatives are in out[0..cap) (each text NUL-terminated; 0 alternatives = it can never match, e.g. `b:is(.w i)`). Returns 0 when it does not qualify or does not fit: parse it as written.

---

<a id="csel_is_max_alt"></a>

### `CSEL_IS_MAX_ALT`

`macro` | [include/css_select.h:228](../../include/css_select.h#L228)

```c
#define CSEL_IS_MAX_ALT
```

---

<a id="csel_attrs_known"></a>

### `CSEL_ATTRS_KNOWN`

`macro` | [include/css_select.h:264](../../include/css_select.h#L264)

```c
#define CSEL_ATTRS_KNOWN
```

The element's attribute names, one bit each, plus CSEL_ATTRS_KNOWN: css_element.own_attrs.

A view that leaves it 0 does not know them, and no selector is refused for an attribute.

---

<a id="csel_fold_prefix"></a>

### `CSEL_FOLD_PREFIX`

`macro` | [include/css_select.h:287](../../include/css_select.h#L287)

```c
#define CSEL_FOLD_PREFIX
```

--- Identifiers: escapes and long names (spec/css_select.md, 2026-09-29) ---
A selector identifier (tag, .class, #id) is read with CSS escapes decoded
(`.md\:flex` is the class "md:flex") and stored in a CSS_TOK_MAX slot. One that
does not fit is FOLDED: its first CSEL_FOLD_PREFIX bytes, CSEL_FOLD_MARK (a byte
no identifier contains) and 16 hex digits of a 64-bit hash of the whole name.
csel_ident_eq folds the element's token the same way, so a CSS Modules name such
as `Primer_Brand__LogoSuite-module__...___bUhyS` (72 bytes) matches exactly
instead of being truncated and never matching.

---

<a id="csel_fold_mark"></a>

### `CSEL_FOLD_MARK`

`macro` | [include/css_select.h:288](../../include/css_select.h#L288)

```c
#define CSEL_FOLD_MARK
```

---

<a id="csel_ident_scratch"></a>

### `CSEL_IDENT_SCRATCH`

`macro` | [include/css_select.h:289](../../include/css_select.h#L289)

```c
#define CSEL_IDENT_SCRATCH
```

---
