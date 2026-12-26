# `src/css_expand_fx.c`

> Source: [src/css_expand_fx.c:1](../../src/css_expand_fx.c#L1) | language `c` | coverage 44.4% | [API index](../index.md)

## Contents

- **Functions:** [`declaration`](#declaration), [`interp_flex_factor`](#interp_flex_factor), [`interp_flex_basis`](#interp_flex_basis), [`column`](#column), [`expand_flex`](#expand_flex), [`interp_align_kw`](#interp_align_kw), [`interp_flex_direction`](#interp_flex_direction), [`interp_box_orient`](#interp_box_orient), [`interp_flex_line_pack`](#interp_flex_line_pack), [`interp_flex_wrap`](#interp_flex_wrap), [`interp_grid_flow`](#interp_grid_flow), [`copy_trim`](#copy_trim), [`strip_important`](#strip_important), [`var`](#var), [`has_double_dash`](#has_double_dash), [`selector_matches_root`](#selector_matches_root), [`tr_mul`](#tr_mul), [`matrix`](#matrix), [`tr_decompose`](#tr_decompose), [`LIST`](#list), [`translate3d`](#translate3d), [`translateX`](#translatex), [`parse_angle_deg`](#parse_angle_deg), [`expand_transform_list`](#expand_transform_list), [`translateZ`](#translatez), [`function`](#function), [`expand_transform_origin`](#expand_transform_origin), [`expand_gap`](#expand_gap), [`shorthand`](#shorthand), [`property`](#property), [`edges`](#edges), [`expand_clip_path`](#expand_clip_path), [`font_list_alias`](#font_list_alias), [`writing`](#writing), [`shorthand`](#shorthand)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_expand_fx_c__expand_flex(["expand_flex"])
    n_src_css_expand_fx_c__interp_flex_basis(["interp_flex_basis"])
    n_src_css_expand_fx_c__function(["function"])
    n_src_css_expand_fx_c__copy_trim(["copy_trim"])
    n_src_css_expand_fx_c__expand_transform_list(["expand_transform_list"])
    n_src_css_expand_fx_c__matrix(["matrix"])
    n_src_css_expand_fx_c__parse_angle_deg(["parse_angle_deg"])
    n_src_css_expand_fx_c__tr_decompose(["tr_decompose"])
    n_src_css_expand_fx_c__translate3d(["translate3d"])
    n_src_css_expand_fx_c__shorthand(["shorthand"])
    n_src_css_expand_fx_c__interp_align_kw(["interp_align_kw"])
    n_src_css_expand_fx_c__declaration(["declaration"])
    n_include_css_select_h__csel_ci_eq["css_select.csel_ci_eq"]
    n_src_css_internal_h__expand_box_shadow["css_internal.expand_box_shadow"]
    n_src_css_internal_h__sel_list_comma["css_internal.sel_list_comma"]
    n_src_css_expand_fx_c__interp_flex_factor(["interp_flex_factor"])
    n_src_css_internal_h__parse_num["css_internal.parse_num"]
    n_src_css_internal_h__interp_len["css_internal.interp_len"]
    n_src_css_internal_h__next_ws_token["css_internal.next_ws_token"]
    n_include_css_select_h__csel_ci_starts["css_select.csel_ci_starts"]
    n_src_css_expand_fx_c__interp_flex_direction(["interp_flex_direction"])
    n_src_css_expand_fx_c__interp_box_orient(["interp_box_orient"])
    n_src_css_expand_fx_c__interp_flex_line_pack(["interp_flex_line_pack"])
    n_src_css_expand_fx_c__interp_flex_wrap(["interp_flex_wrap"])
    n_src_css_expand_fx_c__expand_flex --> n_src_css_expand_fx_c__interp_flex_basis
    n_src_css_expand_fx_c__function --> n_src_css_expand_fx_c__copy_trim
    n_src_css_expand_fx_c__function --> n_src_css_expand_fx_c__expand_transform_list
    n_src_css_expand_fx_c__function --> n_src_css_expand_fx_c__matrix
    n_src_css_expand_fx_c__function --> n_src_css_expand_fx_c__parse_angle_deg
    n_src_css_expand_fx_c__function --> n_src_css_expand_fx_c__tr_decompose
    n_src_css_expand_fx_c__function --> n_src_css_expand_fx_c__translate3d
    n_src_css_expand_fx_c__shorthand --> n_src_css_expand_fx_c__interp_align_kw
    n_src_css_expand_fx_c__declaration -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_expand_fx_c__declaration -.-> n_src_css_internal_h__expand_box_shadow
    n_src_css_expand_fx_c__declaration -.-> n_src_css_internal_h__sel_list_comma
    n_src_css_expand_fx_c__interp_flex_factor -.-> n_src_css_internal_h__parse_num
    n_src_css_expand_fx_c__interp_flex_basis -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_expand_fx_c__interp_flex_basis -.-> n_src_css_internal_h__interp_len
    n_src_css_expand_fx_c__interp_flex_basis -.-> n_src_css_internal_h__parse_num
    n_src_css_expand_fx_c__expand_flex -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_expand_fx_c__expand_flex -.-> n_src_css_internal_h__next_ws_token
    n_src_css_expand_fx_c__expand_flex -.-> n_src_css_internal_h__parse_num
    n_src_css_expand_fx_c__interp_align_kw -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_expand_fx_c__interp_align_kw -.-> n_include_css_select_h__csel_ci_starts
    n_src_css_expand_fx_c__interp_flex_direction -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_expand_fx_c__interp_box_orient -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_expand_fx_c__interp_flex_line_pack -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_expand_fx_c__interp_flex_wrap -.-> n_include_css_select_h__csel_ci_eq
```

## Functions

<a id="declaration"></a>

### `declaration`

`function` | [src/css_expand_fx.c:51](../../src/css_expand_fx.c#L51)

```c
* invalid layer drops the whole declaration (fail closed). `none` is an explicit * no-shadow. ur...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `closed` | `fail` |  |  |

**Returns:** `* invalid layer drops the whole`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`expand_box_shadow`](src.css_internal.h.md#expand_box_shadow), [`sel_list_comma`](src.css_internal.h.md#sel_list_comma)

---

<a id="interp_flex_factor"></a>

### `interp_flex_factor`

`function` | [src/css_expand_fx.c:93](../../src/css_expand_fx.c#L93)

```c
int interp_flex_factor(const char *v)
```

flex-grow / flex-shrink: a non-negative number stored x100 (0.5 -> 50), clamped to [0, CSS_FLEX_FACTOR_MAX].

Negative / unparseable -> -1 (dropped, stays unset).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`parse_num`](src.css_internal.h.md#parse_num)

---

<a id="interp_flex_basis"></a>

### `interp_flex_basis`

`function` | [src/css_expand_fx.c:103](../../src/css_expand_fx.c#L103)

```c
int interp_flex_basis(const char *v, int *out)
```

flex-basis: `auto`/`content` -> CSS_LEN_AUTO; a non-negative length -> px; a percentage as per-mille encoded negative (e.g.

75% -> -(1000000+750)). Returns 1 with *out, 0 if unsupported.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `out` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`interp_len`](src.css_internal.h.md#interp_len), [`parse_num`](src.css_internal.h.md#parse_num)

*Called by:* [`expand_flex`](#expand_flex)

---

<a id="column"></a>

### `column`

`function` | [src/css_expand_fx.c:116](../../src/css_expand_fx.c#L116)

```c
* column (`flex: 1 1 0%`);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `flex` |  |  |  |

**Returns:** `*`

---

<a id="expand_flex"></a>

### `expand_flex`

`function` | [src/css_expand_fx.c:137](../../src/css_expand_fx.c#L137)

```c
int expand_flex(const char *val, css_decl *dst, int cap)
```

flex shorthand -> the three contiguous P_FLEX_GROW/SHRINK/BASIS slots.

Keywords none/auto/initial; otherwise up to three values (a unitless number is grow then shrink; a length/auto is basis). Defaults: shrink 1, basis 0 when a grow is given, else basis auto.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`interp_flex_basis`](#interp_flex_basis), [`next_ws_token`](src.css_internal.h.md#next_ws_token), [`parse_num`](src.css_internal.h.md#parse_num)

---

<a id="interp_align_kw"></a>

### `interp_align_kw`

`function` | [src/css_expand_fx.c:182](../../src/css_expand_fx.c#L182)

```c
int interp_align_kw(const char *v, int allow_auto, int allow_dist)
```

align-items / align-self / align-content / justify-items keyword. allow_auto is for align-self; allow_dist (space-*) is for align-content.

Unknown -> -1 (drop).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `allow_auto` | `int` |  |  |
| `allow_dist` | `int` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`csel_ci_starts`](include.css_select.h.md#csel_ci_starts)

*Called by:* [`shorthand`](#shorthand)

---

<a id="interp_flex_direction"></a>

### `interp_flex_direction`

`function` | [src/css_expand_fx.c:206](../../src/css_expand_fx.c#L206)

```c
int interp_flex_direction(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_box_orient"></a>

### `interp_box_orient`

`function` | [src/css_expand_fx.c:224](../../src/css_expand_fx.c#L224)

```c
int interp_box_orient(const char *v)
```

2009 flexbox `box-orient` axis names onto [`css_flex_direction`](include.css.h.md#css_flex_direction).

Contract: the 2009 draft names the main axis, not the direction, so
`horizontal`/`inline-axis` mean row and `vertical`/`block-axis` mean
column. Modern `row`/[`column`](#column) spellings are NOT accepted here: they belong
to `flex-direction`, and accepting them would merge two grammars. Reached
via the strip-prefix-and-ask-again rule (`-webkit-box-orient` strips to
`box-orient`), never dispatched under a prefixed name directly.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_flex_line_pack"></a>

### `interp_flex_line_pack`

`function` | [src/css_expand_fx.c:251](../../src/css_expand_fx.c#L251)

```c
int interp_flex_line_pack(const char *v)
```

`flex-line-pack` (2012 align-content): the `flex-pack` vocabulary plus `stretch`, mapped onto the css_align_kw slots `align-content` reads.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_flex_wrap"></a>

### `interp_flex_wrap`

`function` | [src/css_expand_fx.c:261](../../src/css_expand_fx.c#L261)

```c
int interp_flex_wrap(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_grid_flow"></a>

### `interp_grid_flow`

`function` | [src/css_expand_fx.c:269](../../src/css_expand_fx.c#L269)

```c
int interp_grid_flow(const char *v)
```

grid-auto-flow: the first row/column axis keyword wins; `dense` ignored.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="copy_trim"></a>

### `copy_trim`

`function` | [src/css_expand_fx.c:287](../../src/css_expand_fx.c#L287)

```c
size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)
```

Copies s[a,b) into dst (bounded, NUL-terminated), trimming ASCII whitespace from both ends.

Returns the trimmed length, or SIZE_MAX if it does not fit dst.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `a` | `size_t` |  |  |
| `b` | `size_t` |  |  |
| `dst` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`function`](#function)

---

<a id="strip_important"></a>

### `strip_important`

`function` | [src/css_expand_fx.c:306](../../src/css_expand_fx.c#L306)

```c
int strip_important(char *val)
```

Strips a trailing "!important" (case-insensitive, with optional whitespace before '!' and between '!' and the keyword) from val, in place.

Returns 1 if found. A '!' that does not begin "!important" is left intact (the value will fail to interpret).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="var"></a>

### `var`

`function` | [src/css_expand_fx.c:331](../../src/css_expand_fx.c#L331)

```c
* cvr_resolve then substitutes var() references when a declaration's value is * interpreted (par...
```

**Returns:** `* cvr_resolve then substitutes`

---

<a id="has_double_dash"></a>

### `has_double_dash`

`function` | [src/css_expand_fx.c:353](../../src/css_expand_fx.c#L353)

```c
int has_double_dash(const char *p, size_t n)
```

True when the caller's root matcher (css_media.scope_match) says the selector s[a,b) matches the document's <html> or <body>.

This is what lets an attribute- scoped palette (`[data-color-mode=dark][data-dark-theme=dark]`) apply exactly when the real root carries it; the css module never sees the DOM, the caller answers with the same matcher the cascade uses. No matcher, or a selector csel_parse refuses: not root-scoped (fail safe).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

---

<a id="selector_matches_root"></a>

### `selector_matches_root`

`function` | [src/css_expand_fx.c:410](../../src/css_expand_fx.c#L410)

```c
int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m, const char *root_scope)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `a` | `size_t` |  |  |
| `b` | `size_t` |  |  |
| `m` | `css_media *` |  |  |
| `root_scope` | `char *` |  |  |

**Returns:** `int`

---

<a id="tr_mul"></a>

### `tr_mul`

`function` | [src/css_expand_fx.c:531](../../src/css_expand_fx.c#L531)

```c
void tr_mul(double out[6], const double l[6], const double r[6])
```

Right-multiply 2D affine matrices: out = l * r (r applies first).

Contract: matrices are {a,b,c,d,e,f} with x' = a*x + c*y + e and
y' = b*x + d*y + f, the layout expand_transform's matrix() branch
decomposes. Pure arithmetic, no allocation, no I/O.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `double [6]` |  |  |
| `l` | `double [6]` |  |  |
| `r` | `double [6]` |  |  |

---

<a id="matrix"></a>

### `matrix`

`function` | [src/css_expand_fx.c:544](../../src/css_expand_fx.c#L544)

```c
* * Contract: the matrix() branch's math, shared so the single-function and * list paths cannot disagree. Skew lands on skx only (the decomposition * convention: a shear pair has a family of factoriza
```

**Returns:** `* * Contract: the`

*Called by:* [`ccm_matrix`](src.css_computed_more.c.md#ccm_matrix), [`function`](#function), [`SVGTransform.type`](src.shims.svg_dom.js.md#svgtransform-type)

---

<a id="tr_decompose"></a>

### `tr_decompose`

`function` | [src/css_expand_fx.c:551](../../src/css_expand_fx.c#L551)

```c
int tr_decompose(const double m[6], int *tx, int *ty, int *rot, int *sx, int *sy, int *skx)
```

QR-decompose an affine matrix into whole px/percent/degree slots.

Contract: the matrix() branch's math, shared so the single-function and
list paths cannot disagree. Skew lands on skx only (the decomposition
convention: a shear pair has a family of factorizations and this one pins
sky to zero); skewY inside a multi-function list is therefore approximated
and documented as such in expand_transform_list. Returns 0 when singular
(zero first column or zero determinant): the caller falls back or fails.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `double [6]` |  |  |
| `tx` | `int *` |  |  |
| `ty` | `int *` |  |  |
| `rot` | `int *` |  |  |
| `sx` | `int *` |  |  |
| `sy` | `int *` |  |  |
| `skx` | `int *` |  |  |

**Returns:** `int`

*Called by:* [`function`](#function)

---

<a id="list"></a>

### `LIST`

`function` | [src/css_expand_fx.c:633](../../src/css_expand_fx.c#L633)

```c
* transform FUNCTION LIST (CSS Transforms 1 3). * * Contract: space-separated functions apply in order and compose into one * affine matrix, QR-decomposed into the seven slots (shared with matrix()).
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Transforms` | `CSS 1 3` |  |  |

**Returns:** `* transform FUNCTION`

---

<a id="translate3d"></a>

### `translate3d`

`function` | [src/css_expand_fx.c:640](../../src/css_expand_fx.c#L640)

```c
* translate3d()/translateZ() flatten to their 2D projection (a 2D engine * renders z as nothing,...
```

**Returns:** `*`

*Called by:* [`function`](#function)

---

<a id="translatex"></a>

### `translateX`

`function` | [src/css_expand_fx.c:985](../../src/css_expand_fx.c#L985)

```c
* translateX()/translateY() offsets in px via interp_len (allow_auto=0 -- %, * viewport units and bare non-calc numbers all fail closed, same as any other * box-model length here);
```

**Returns:** `*`

---

<a id="parse_angle_deg"></a>

### `parse_angle_deg`

`function` | [src/css_expand_fx.c:989](../../src/css_expand_fx.c#L989)

```c
* parse_angle_deg (any of deg/grad/rad/turn, fractional allowed, rounded to * whole degrees);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `turn` | `any of deg/grad/rad/` |  |  |
| `allowed` | `fractional` |  |  |
| `degrees` | `rounded to * whole` |  |  |

**Returns:** `*`

*Called by:* [`function`](#function)

---

<a id="expand_transform_list"></a>

### `expand_transform_list`

`function` | [src/css_expand_fx.c:992](../../src/css_expand_fx.c#L992)

```c
* LISTS compose in order through expand_transform_list (CSS Transforms 1 3);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Transforms` | `CSS 1 3` |  |  |

**Returns:** `* LISTS compose in order through`

*Called by:* [`function`](#function)

---

<a id="translatez"></a>

### `translateZ`

`function` | [src/css_expand_fx.c:994](../../src/css_expand_fx.c#L994)

```c
* translateZ(), rotateX(0) and rotateY(0) emit the identity (with the stacking * context Firefox builds);
```

**Returns:** `*`

---

<a id="function"></a>

### `function`

`function` | [src/css_expand_fx.c:996](../../src/css_expand_fx.c#L996)

```c
* transform function (perspective/rotate3d/...), or unparseable syntax, * rejects the WHOLE decl...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rotate3d` | `perspective/ /...` |  |  |

**Returns:** `* transform`

*Calls:* [`css_style.translate`](include.css.h.md#css_style-translate), [`csel_span_eq`](include.css_select.h.md#csel_span_eq), [`copy_trim`](#copy_trim), [`expand_transform_list`](#expand_transform_list), [`matrix`](#matrix), [`parse_angle_deg`](#parse_angle_deg), [`tr_decompose`](#tr_decompose), [`translate3d`](#translate3d), [`expand_transform_functions`](src.css_internal.h.md#expand_transform_functions), [`interp_lp`](src.css_internal.h.md#interp_lp)

*Called by:* [`fbc_names_expr`](src.fb_cmdline.c.md#fbc_names_expr), [`fbp_expr`](src.fb_panes.c.md#fbp_expr), [`jds_install`](src.js_dynscript.c.md#jds_install), [`jd_fire_event`](src.js_events.c.md#jd_fire_event), [`jd_fire_mouse_event`](src.js_events.c.md#jd_fire_mouse_event), [`jd_install_intact`](src.js_fetch.c.md#jd_install_intact), [`jt_enable_frames`](src.js_trusted.c.md#jt_enable_frames), [`jt_enable_windows`](src.js_trusted.c.md#jt_enable_windows), [`jwb_install_page`](src.js_web.c.md#jwb_install_page), [`mix`](src.shims.kit.js.md#mix), [`nameOf`](src.shims.motion.js.md#nameof), [`iface0`](src.shims.svg_dom.js.md#iface0) and 9 more

---

<a id="expand_transform_origin"></a>

### `expand_transform_origin`

`function` | [src/css_expand_fx.c:1210](../../src/css_expand_fx.c#L1210)

```c
int expand_transform_origin(const char *val, css_decl *dst, int cap)
```

transform-origin (M1.2c): 1-2 values; keywords and percents only (px lengths fail closed -- the parser has no box size to resolve them against).

One value names the x axis (y = 50% center) unless it is a y-only keyword. Two keyword values may come in either order ("bottom left" == "left bottom"), per CSS. Emits both percent slots; unset downstream means the CSS default 50% 50%.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`next_ws_token`](src.css_internal.h.md#next_ws_token)

---

<a id="expand_gap"></a>

### `expand_gap`

`function` | [src/css_expand_fx.c:1242](../../src/css_expand_fx.c#L1242)

```c
int expand_gap(const char *val, css_decl *dst, int cap)
```

gap / grid-gap (2026-07-10): one value keeps the pre-existing semantics (both axes; row-gap stays unset and falls back to gap downstream), two values are `<row> <col>` (row feeds row-gap, col feeds gap). column-gap stays a single-value longhand in the dispatch below.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`interp_gap`](src.css_internal.h.md#interp_gap), [`next_ws_token`](src.css_internal.h.md#next_ws_token)

---

<a id="shorthand"></a>

### `shorthand`

`function` | [src/css_expand_fx.c:1266](../../src/css_expand_fx.c#L1266)

```c
* An uninterpretable token drops the whole shorthand (fail closed). */ int expand_place(const cha...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `closed` | `fail` |  |  |

**Returns:** `* An uninterpretable token drops the whole`

*Calls:* [`interp_align_kw`](#interp_align_kw), [`expand_place`](src.css_internal.h.md#expand_place), [`interp_justify`](src.css_internal.h.md#interp_justify), [`next_ws_token`](src.css_internal.h.md#next_ws_token)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_motion.c.md#llvmfuzzertestoneinput)

---

<a id="property"></a>

### `property`

`function` | [src/css_expand_fx.c:1301](../../src/css_expand_fx.c#L1301)

```c
* error drops the whole property (fail closed). */ int expand_clip(const char *val, css_decl *dst...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `closed` | `fail` |  |  |

**Returns:** `* error drops the whole`

*Calls:* [`rect`](gui.bui_paint.c.md#rect), [`expand_clip`](src.css_internal.h.md#expand_clip)

---

<a id="edges"></a>

### `edges`

`function` | [src/css_expand_fx.c:1343](../../src/css_expand_fx.c#L1343)

```c
* clip edges (cb_clip_inset);
```

**Returns:** `* clip`

---

<a id="expand_clip_path"></a>

### `expand_clip_path`

`function` | [src/css_expand_fx.c:1344](../../src/css_expand_fx.c#L1344)

```c
int expand_clip_path(const char *val, css_decl *dst, int cap, char (*urltab)...
```

clip-path (CSS Masking 1 3).

Every basic shape or url() makes the element a STACKING CONTEXT, carried by the isolation channel (same effect on paint order, no new wire field), so a negative-z glow inside `.hero{clip-path:inset(0)}` stays above the hero's own background. What clip_shape.h models travels as text; an inset() it cannot read is a clip rectangle on the clip edges (cb_clip_inset); path() and url() clip nothing. `none` releases all three.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `urltab` | `char (* )...` |  |  |

**Returns:** `int`

*Calls:* [`rect`](gui.bui_paint.c.md#rect), [`csh_parse`](include.clip_shape.h.md#csh_parse), [`cb_clip_inset`](src.css_box.c.md#cb_clip_inset), [`strncmp`](src.css_color.c.md#strncmp), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="font_list_alias"></a>

### `font_list_alias`

`function` | [src/css_expand_fx.c:1388](../../src/css_expand_fx.c#L1388)

```c
void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap)
```

Copies the normalized family list `ls` into out, replacing every name that matches a local()-only @font-face of the sheet by that face's local() name, marked '=' (spec/webfont.md 2c): `pnf{src:local("Arial")}` makes `x,pnf,serif` read `x,=arial,serif`, and the font resolver matches `=arial` only against an installed face whose FULL name is Arial.

Truncation keeps whole names only.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `ls` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

*Calls:* [`csel_lower_ch`](include.css_select.h.md#csel_lower_ch), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="writing"></a>

### `writing`

`function` | [src/css_expand_fx.c:1466](../../src/css_expand_fx.c#L1466)

```c
* Wide keywords claim BOTH slots without writing (inheritance then flows, as * the tail does for single-slot properties). */ int expand_fontfamily(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `flows` | `inheritance then` |  |  |
| `properties` | `as * the tail does for single-slot` |  |  |

**Returns:** `* Wide keywords claim BOTH slots without`

*Calls:* [`css_wide_keyword`](src.css_internal.h.md#css_wide_keyword), [`expand_fontfamily`](src.css_internal.h.md#expand_fontfamily), [`interp_fontfamily`](src.css_internal.h.md#interp_fontfamily), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="shorthand"></a>

### `shorthand`

`function` | [src/css_expand_fx.c:1509](../../src/css_expand_fx.c#L1509)

```c
* generic bucket keeps the rest of the shorthand (same net effect as the * font-family longhand dropping an unknown name). */ int expand_font(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `same net effect as the * font-family longhand dropping an unknown` |  |  |

**Returns:** `* generic bucket keeps the rest of the`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`cb_lineheight_em_milli`](src.css_box.c.md#cb_lineheight_em_milli), [`css_wide_keyword`](src.css_internal.h.md#css_wide_keyword), [`expand_font`](src.css_internal.h.md#expand_font), [`interp_fontfamily`](src.css_internal.h.md#interp_fontfamily), [`interp_fontsize_ex`](src.css_internal.h.md#interp_fontsize_ex), [`interp_lineheight`](src.css_internal.h.md#interp_lineheight), [`interp_weight`](src.css_internal.h.md#interp_weight), [`next_ws_token`](src.css_internal.h.md#next_ws_token), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
