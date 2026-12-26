# `src/css_expand.c`

> Source: [src/css_expand.c:1](../../src/css_expand.c#L1) | language `c` | coverage 63.3% | [API index](../index.md)

## Contents

- **Functions:** [`interp_bwidth1`](#interp_bwidth1), [`emit_radius_corner`](#emit_radius_corner), [`interp_bw_tok`](#interp_bw_tok), [`interp_bs_tok`](#interp_bs_tok), [`interp_border_color`](#interp_border_color), [`interp_bc_tok`](#interp_bc_tok), [`interp_outline_style`](#interp_outline_style), [`expand_outline`](#expand_outline), [`interp_column_count`](#interp_column_count), [`interp_column_width`](#interp_column_width), [`expand_columns`](#expand_columns), [`expand_flex_flow`](#expand_flex_flow), [`expand_column_rule`](#expand_column_rule), [`comma_item_len`](#comma_item_len), [`first_comma_item`](#first_comma_item), [`order`](#order), [`blur`](#blur), [`expand_backdrop_filter`](#expand_backdrop_filter), [`axis`](#axis), [`expand_bg_size`](#expand_bg_size), [`cap`](#cap), [`expand_counter_decls`](#expand_counter_decls), [`expand_content`](#expand_content), [`empty`](#empty), [`expand_grid_areas`](#expand_grid_areas), [`expand_grid_line`](#expand_grid_line), [`expand_grid_area`](#expand_grid_area), [`expand_grid_names`](#expand_grid_names), [`expand_grid_template`](#expand_grid_template)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_expand_c__interp_bc_tok(["interp_bc_tok"])
    n_src_css_expand_c__interp_border_color(["interp_border_color"])
    n_src_css_expand_c__expand_outline(["expand_outline"])
    n_src_css_expand_c__interp_outline_style(["interp_outline_style"])
    n_src_css_expand_c__expand_columns(["expand_columns"])
    n_src_css_expand_c__interp_column_count(["interp_column_count"])
    n_src_css_expand_c__interp_column_width(["interp_column_width"])
    n_src_css_expand_c__first_comma_item(["first_comma_item"])
    n_src_css_expand_c__comma_item_len(["comma_item_len"])
    n_src_css_expand_c__expand_backdrop_filter(["expand_backdrop_filter"])
    n_src_css_expand_c__blur(["blur"])
    n_src_css_expand_c__expand_grid_template(["expand_grid_template"])
    n_src_css_expand_c__expand_grid_areas(["expand_grid_areas"])
    n_src_css_expand_c__expand_grid_names(["expand_grid_names"])
    n_src_css_expand_c__emit_radius_corner(["emit_radius_corner"])
    n_src_css_internal_h__emit_len["css_internal.emit_len"]
    n_src_css_internal_h__next_ws_token["css_internal.next_ws_token"]
    n_src_css_expand_c__interp_bs_tok(["interp_bs_tok"])
    n_src_css_internal_h__interp_border_style["css_internal.interp_border_style"]
    n_src_css_internal_h__color_ok["css_internal.color_ok"]
    n_include_css_select_h__csel_ci_eq["css_select.csel_ci_eq"]
    n_src_css_internal_h__interp_color["css_internal.interp_color"]
    n_src_css_internal_h__interp_len["css_internal.interp_len"]
    n_src_css_expand_c__expand_flex_flow(["expand_flex_flow"])
    n_src_css_internal_h__interp_flex_direction["css_internal.interp_flex_direction"]
    n_src_css_internal_h__interp_flex_wrap["css_internal.interp_flex_wrap"]
    n_src_css_expand_c__interp_bc_tok --> n_src_css_expand_c__interp_border_color
    n_src_css_expand_c__expand_outline --> n_src_css_expand_c__interp_outline_style
    n_src_css_expand_c__expand_columns --> n_src_css_expand_c__interp_column_count
    n_src_css_expand_c__expand_columns --> n_src_css_expand_c__interp_column_width
    n_src_css_expand_c__first_comma_item --> n_src_css_expand_c__comma_item_len
    n_src_css_expand_c__expand_backdrop_filter --> n_src_css_expand_c__blur
    n_src_css_expand_c__expand_grid_template --> n_src_css_expand_c__expand_grid_areas
    n_src_css_expand_c__expand_grid_template --> n_src_css_expand_c__expand_grid_names
    n_src_css_expand_c__emit_radius_corner -.-> n_src_css_internal_h__emit_len
    n_src_css_expand_c__emit_radius_corner -.-> n_src_css_internal_h__next_ws_token
    n_src_css_expand_c__interp_bs_tok -.-> n_src_css_internal_h__interp_border_style
    n_src_css_expand_c__interp_bc_tok -.-> n_src_css_internal_h__color_ok
    n_src_css_expand_c__interp_outline_style -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_expand_c__interp_outline_style -.-> n_src_css_internal_h__interp_border_style
    n_src_css_expand_c__expand_outline -.-> n_src_css_internal_h__color_ok
    n_src_css_expand_c__expand_outline -.-> n_src_css_internal_h__interp_color
    n_src_css_expand_c__expand_outline -.-> n_src_css_internal_h__next_ws_token
    n_src_css_expand_c__interp_column_count -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_expand_c__interp_column_width -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_expand_c__interp_column_width -.-> n_src_css_internal_h__interp_len
    n_src_css_expand_c__expand_columns -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_expand_c__expand_columns -.-> n_src_css_internal_h__next_ws_token
    n_src_css_expand_c__expand_flex_flow -.-> n_src_css_internal_h__interp_flex_direction
    n_src_css_expand_c__expand_flex_flow -.-> n_src_css_internal_h__interp_flex_wrap
```

## Functions

<a id="interp_bwidth1"></a>

### `interp_bwidth1`

`function` | [src/css_expand.c:21](../../src/css_expand.c#L21)

```c
int interp_bwidth1(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="emit_radius_corner"></a>

### `emit_radius_corner`

`function` | [src/css_expand.c:49](../../src/css_expand.c#L49)

```c
int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val)
```

One corner longhand (border-top-left-radius and friends).

Same elliptical simplification as the shorthand: `8px 4px` keeps the horizontal 8px.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `slot` | `int` |  |  |
| `val` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`emit_len`](src.css_internal.h.md#emit_len), [`next_ws_token`](src.css_internal.h.md#next_ws_token)

---

<a id="interp_bw_tok"></a>

### `interp_bw_tok`

`function` | [src/css_expand.c:57](../../src/css_expand.c#L57)

```c
int interp_bw_tok(const char *t, int *o)
```

token classifiers for the per-category border-{width,style,color} quad expanders.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `char *` |  |  |
| `o` | `int *` |  |  |

**Returns:** `int`

---

<a id="interp_bs_tok"></a>

### `interp_bs_tok`

`function` | [src/css_expand.c:58](../../src/css_expand.c#L58)

```c
int interp_bs_tok(const char *t, int *o)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `char *` |  |  |
| `o` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`interp_border_style`](src.css_internal.h.md#interp_border_style)

---

<a id="interp_border_color"></a>

### `interp_border_color`

`function` | [src/css_expand.c:61](../../src/css_expand.c#L61)

```c
int interp_border_color(const char *v)
```

A border color keeps its alpha as transparency in bits 24..30 (cv_parse_color_t7), the encoding box-shadow already uses; the painter reads it (spec/css.md, 2026-11-23).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`interp_bc_tok`](#interp_bc_tok)

---

<a id="interp_bc_tok"></a>

### `interp_bc_tok`

`function` | [src/css_expand.c:62](../../src/css_expand.c#L62)

```c
int interp_bc_tok(const char *t, int *o)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `char *` |  |  |
| `o` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`interp_border_color`](#interp_border_color), [`color_ok`](src.css_internal.h.md#color_ok)

---

<a id="interp_outline_style"></a>

### `interp_outline_style`

`function` | [src/css_expand.c:129](../../src/css_expand.c#L129)

```c
int interp_outline_style(const char *v)
```

`outline-style: auto` (CSS UI 4 section 3.3) is the UA focus ring.

This engine draws it as the solid ring it looks like; the keyword exists only on outlines, never on borders, so it is mapped here and not in interp_border_style.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`interp_border_style`](src.css_internal.h.md#interp_border_style)

*Called by:* [`expand_outline`](#expand_outline)

---

<a id="expand_outline"></a>

### `expand_outline`

`function` | [src/css_expand.c:134](../../src/css_expand.c#L134)

```c
int expand_outline(const char *val, css_decl *dst, int cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`interp_outline_style`](#interp_outline_style), [`color_ok`](src.css_internal.h.md#color_ok), [`interp_color`](src.css_internal.h.md#interp_color), [`next_ws_token`](src.css_internal.h.md#next_ws_token)

---

<a id="interp_column_count"></a>

### `interp_column_count`

`function` | [src/css_expand.c:160](../../src/css_expand.c#L160)

```c
int interp_column_count(const char *v)
```

`column-count`: a positive <integer>, or `auto`.

Anything else fails closed. The count is clamped to FX_MAX_COLUMNS' worth of sanity here rather than in layout, for the same reason CSS_LEN_MAX lives on the emitter: it is an anti-DoS policy of the box model, not a property of the value.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

*Called by:* [`expand_columns`](#expand_columns)

---

<a id="interp_column_width"></a>

### `interp_column_width`

`function` | [src/css_expand.c:172](../../src/css_expand.c#L172)

```c
int interp_column_width(const char *v)
```

`column-width`: a non-negative <length>, or `auto` (0).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`interp_len`](src.css_internal.h.md#interp_len)

*Called by:* [`expand_columns`](#expand_columns)

---

<a id="expand_columns"></a>

### `expand_columns`

`function` | [src/css_expand.c:183](../../src/css_expand.c#L183)

```c
int expand_columns(const char *val, css_decl *dst, int cap)
```

[`columns`](gui.bui_boxes.c.md#columns) shorthand: <'column-width'> || <'column-count'> in either order, one or two tokens.

A bare number is the count, a length is the width, `auto` fills whichever slot is still free -- which is exactly the grammar, and the reason a positional reading would mis-parse the very common `columns: 2`.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`interp_column_count`](#interp_column_count), [`interp_column_width`](#interp_column_width), [`next_ws_token`](src.css_internal.h.md#next_ws_token)

---

<a id="expand_flex_flow"></a>

### `expand_flex_flow`

`function` | [src/css_expand.c:214](../../src/css_expand.c#L214)

```c
int expand_flex_flow(const char *val, css_decl *dst, int cap)
```

`flex-flow` shorthand: the direction and the wrap keyword in either order, one or two tokens.

Fails closed on an unknown token rather than applying half the declaration.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`interp_flex_direction`](src.css_internal.h.md#interp_flex_direction), [`interp_flex_wrap`](src.css_internal.h.md#interp_flex_wrap), [`next_ws_token`](src.css_internal.h.md#next_ws_token)

---

<a id="expand_column_rule"></a>

### `expand_column_rule`

`function` | [src/css_expand.c:236](../../src/css_expand.c#L236)

```c
int expand_column_rule(const char *val, css_decl *dst, int cap)
```

`column-rule` shorthand: same <line-width> || <line-style> || <color> grammar as `border`/[`outline`](src.shims.svg_dom.js.md#outline), so it reuses classify_box_edge rather than repeating it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="comma_item_len"></a>

### `comma_item_len`

`function` | [src/css_expand.c:288](../../src/css_expand.c#L288)

```c
size_t comma_item_len(const char *val)
```

Bytes of val before its first top-level comma: one inside parentheses or quotes separates nothing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |

**Returns:** `size_t`

*Called by:* [`first_comma_item`](#first_comma_item)

---

<a id="first_comma_item"></a>

### `first_comma_item`

`function` | [src/css_expand.c:307](../../src/css_expand.c#L307)

```c
void first_comma_item(const char *val, char *buf, size_t cap)
```

Copies the first top-level comma item of val into buf, trimmed of surrounding blanks. v1 represents a single animation/transition, so every timing list takes its first item (CSS Animations/Transitions 1: with one transition/animation running, extra items have nothing to apply to).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `buf` | `char *` |  |  |
| `cap` | `size_t` |  |  |

*Calls:* [`comma_item_len`](#comma_item_len), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="order"></a>

### `order`

`function` | [src/css_expand.c:372](../../src/css_expand.c#L372)

```c
* declaration order (dx, dy, optional blur >= 0);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `blur` | `optional >` | `0` |  |

**Returns:** `* declaration`

---

<a id="blur"></a>

### `blur`

`function` | [src/css_expand.c:407](../../src/css_expand.c#L407)

```c
* The painter consumes only blur(Npx), but ONE value owns the slot, as with `filter`: * `none` or a valid list without blur() writes 0 so it cancels a lower rule's blur, and * a CSS-wide keyword claim
```

**Returns:** `* The painter consumes only`

*Called by:* [`expand_backdrop_filter`](#expand_backdrop_filter)

---

<a id="expand_backdrop_filter"></a>

### `expand_backdrop_filter`

`function` | [src/css_expand.c:412](../../src/css_expand.c#L412)

```c
int expand_backdrop_filter(const char *val, css_decl *dst, int cap)
```

backdrop-filter / -webkit-backdrop-filter (glassmorphism v1; spec/compositor.md).

The painter consumes only blur(Npx), but ONE value owns the slot, as with [`filter`](src.shims.xpath.js.md#filter): `none` or a valid list without blur() writes 0 so it cancels a lower rule's blur, and a CSS-wide keyword claims the slot without writing. A list is valid only when every token is a filter function (Filter Effects 1 section 5); anything else, url() included, is an invalid declaration that leaves the cascade alone.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`shadow`](fuzz.fuzz_ext_msg.c.md#shadow), [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`opacity`](include.svg_render.h.md#opacity), [`strncmp`](src.css_color.c.md#strncmp), [`blur`](#blur), [`css_wide_keyword`](src.css_internal.h.md#css_wide_keyword), [`interp_len`](src.css_internal.h.md#interp_len), [`next_ws_token`](src.css_internal.h.md#next_ws_token)

---

<a id="axis"></a>

### `axis`

`function` | [src/css_expand.c:458](../../src/css_expand.c#L458)

```c
* bare center displaces it to the free axis (`center right` = x:right, y:center). * Any other co...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `right` | `` `center ` `` | `x:right` |  |
| `center` | `y:` |  |  |

**Returns:** `* bare center displaces it to the free`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`expand_bg_position`](src.css_internal.h.md#expand_bg_position), [`interp_lp`](src.css_internal.h.md#interp_lp), [`next_ws_token`](src.css_internal.h.md#next_ws_token)

---

<a id="expand_bg_size"></a>

### `expand_bg_size`

`function` | [src/css_expand.c:574](../../src/css_expand.c#L574)

```c
int expand_bg_size(const char *val, css_decl *dst, int cap)
```

background-size (CSS Backgrounds 3 section 3.9): either a keyword (cover/contain) or one-to-two <length-percentage>|auto components, where one component means "that width, auto height".

The keyword and the explicit pair are different kinds of value and take different slots; both are emitted on every declaration so whichever the author wrote CLEARS the other.

Only the keyword form existed, so `background-size: 44px 12px` (11 declarations
on ddg alone) and every calc() pair were dropped, taking the icon sprites with
them.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`interp_bg_size`](src.css_internal.h.md#interp_bg_size), [`interp_lp`](src.css_internal.h.md#interp_lp), [`lp_can_be_nonneg`](src.css_internal.h.md#lp_can_be_nonneg), [`next_ws_token`](src.css_internal.h.md#next_ws_token)

---

<a id="cap"></a>

### `cap`

`function` | [src/css_expand.c:681](../../src/css_expand.c#L681)

```c
* string past the cap (emit_content): a conforming declaration must not * count as a discard just because an icon font ate the pool. */ if (*ncontent >= contentcap) return emit_content(dst, cap, NULL,
```

**Returns:** `a conforming declaration must not * count as a discard just because an icon font ate the pool. */ if (*ncontent >`

---

<a id="expand_counter_decls"></a>

### `expand_counter_decls`

`function` | [src/css_expand.c:712](../../src/css_expand.c#L712)

```c
int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap)
```

counter-reset / counter-increment / counter-set: validated here (hostile text), stored VERBATIM in the content pool and re-parsed when the declaration is applied.

`none` claims the slot with -1. An invalid list drops the whole declaration (fail closed).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prop` | `char *` |  |  |
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `CSS_URL_MAX` | `char (*contenttab)[ ]` |  |  |
| `ncontent` | `size_t *` |  |  |
| `contentcap` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`cnt_parse_decls`](src.css_counter.c.md#cnt_parse_decls), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="expand_content"></a>

### `expand_content`

`function` | [src/css_expand.c:759](../../src/css_expand.c#L759)

```c
int expand_content(const char *decl, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap)
```

R8: content property.

Extracts quoted string, stores in content pool, emits P_CONTENT with pool index. Returns 1 if parsed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `decl` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `CSS_URL_MAX` | `char (*contenttab)[ ]` |  |  |
| `ncontent` | `size_t *` |  |  |
| `contentcap` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="empty"></a>

### `empty`

`function` | [src/css_expand.c:768](../../src/css_expand.c#L768)

```c
* the slot with an explicit empty (ival -1) instead of dropping, or a * lower-priority string would leak through and the drops gate would count * a conforming declaration as a discard. */ if (csel_ci_
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ival` |  |  |  |

**Returns:** `* the slot with an`

---

<a id="expand_grid_areas"></a>

### `expand_grid_areas`

`function` | [src/css_expand.c:821](../../src/css_expand.c#L821)

```c
int expand_grid_areas(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap)
```

grid-template-areas (CSS Grid 1 7.3): the value is a list of quoted strings, one per grid row.

It is stored VERBATIM in the shared string pool and parsed into a cell grid later, by flex_layout, where the geometry lives -- the cascade's job is only to decide which declaration wins.

`none` resets it to the empty string (an explicit "no template" that overrides a
lower-tier declaration, which is why it emits rather than returning 0). Anything
with no quoted string in it, or longer than the cap, is DROPPED: half a template
would place items against a grid the author never wrote. url() is refused like
everywhere else -- a template can never be one, and the guard costs nothing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `CSS_URL_MAX` | `char (*contenttab)[ ]` |  |  |
| `ncontent` | `size_t *` |  |  |
| `contentcap` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`expand_grid_template`](#expand_grid_template)

---

<a id="expand_grid_line"></a>

### `expand_grid_line`

`function` | [src/css_expand.c:880](../../src/css_expand.c#L880)

```c
int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end)
```

grid-column / grid-row: `<side> [ / <side> ]` into the axis's two longhands.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `p_start` | `int` |  |  |
| `p_end` | `int` |  |  |

**Returns:** `int`

---

<a id="expand_grid_area"></a>

### `expand_grid_area`

`function` | [src/css_expand.c:889](../../src/css_expand.c#L889)

```c
int expand_grid_area(const char *val, css_decl *dst, int cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`fx_grid_line_side`](src.flex_layout.c.md#fx_grid_line_side)

---

<a id="expand_grid_names"></a>

### `expand_grid_names`

`function` | [src/css_expand.c:916](../../src/css_expand.c#L916)

```c
int expand_grid_names(const char *val, css_decl *dst, int cap, int n, int slot, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap)
```

The line names of a track list ride the content pool as the text of the list, one more declaration after its tracks; a list without names says so, or an earlier rule's would stay.

A full pool loses the names, not the tracks.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `n` | `int` |  |  |
| `slot` | `int` |  |  |
| `CSS_URL_MAX` | `char (*contenttab)[ ]` |  |  |
| `ncontent` | `size_t *` |  |  |
| `contentcap` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`expand_grid_template`](#expand_grid_template)

---

<a id="expand_grid_template"></a>

### `expand_grid_template`

`function` | [src/css_expand.c:945](../../src/css_expand.c#L945)

```c
int expand_grid_template(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap)
```

The `grid-template` shorthand (CSS Grid 1 7.4).

Two forms reach a real page:

grid-template: <rows> / <columns>            e.g. `auto / 15.5rem minmax(0,1fr)`
  grid-template: "a b" 1fr "c d" 1fr / 20% 1fr  (rows interleaved with areas)

Both are handled by splitting on the LAST top-level `/` -- top-level because
minmax(0,1fr) and repeat(2, 1fr) contain commas and parens but never a bare
slash -- and feeding each half to the longhand expander it already has. When the
row half contains quoted strings it is ALSO the areas template, which is exactly
how the shorthand is defined; expand_grid_areas ignores the track sizes between
the strings. Without a slash the whole value is the rows half.

`grid` is the same shorthand plus the implicit-track properties this engine does
not model, so it routes here too: taking the tracks and areas from it is strictly
better than dropping the declaration.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `CSS_URL_MAX` | `char (*contenttab)[ ]` |  |  |
| `ncontent` | `size_t *` |  |  |
| `contentcap` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`cb_expand_grid_template_rows`](src.css_box.c.md#cb_expand_grid_template_rows), [`expand_grid_areas`](#expand_grid_areas), [`expand_grid_names`](#expand_grid_names), [`expand_grid_template_cols`](src.css_internal.h.md#expand_grid_template_cols), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
