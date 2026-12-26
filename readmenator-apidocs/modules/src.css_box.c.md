# `src/css_box.c`

> Source: [src/css_box.c:1](../../src/css_box.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Structs:** [`calc_val`](#calc_val), [`calc_parser`](#calc_parser)
- **Functions:** [`cb_length_px`](#cb_length_px), [`cb_interp_align`](#cb_interp_align), [`RELATIVE`](#relative), [`cb_interp_fontsize_ex`](#cb_interp_fontsize_ex), [`cb_fontsize_px_milli`](#cb_fontsize_px_milli), [`cb_interp_lineheight`](#cb_interp_lineheight), [`cb_lineheight_em_milli`](#cb_lineheight_em_milli), [`cb_interp_weight`](#cb_interp_weight), [`cb_interp_style`](#cb_interp_style), [`cb_interp_textdeco`](#cb_interp_textdeco), [`cb_interp_display`](#cb_interp_display), [`cb_interp_gap`](#cb_interp_gap), [`cb_interp_justify`](#cb_interp_justify), [`repeat`](#repeat), [`resolve`](#resolve), [`cb_expand_grid_auto_cols`](#cb_expand_grid_auto_cols), [`cb_expand_grid_template_cols`](#cb_expand_grid_template_cols), [`cb_expand_grid_template_rows`](#cb_expand_grid_template_rows), [`accepts`](#accepts), [`cb_math_bounds`](#cb_math_bounds), [`cb_math_pick`](#cb_math_pick), [`cb_math_length_px`](#cb_math_length_px), [`cb_interp_len_px`](#cb_interp_len_px), [`cb_interp_len`](#cb_interp_len), [`cb_value_em_milli`](#cb_value_em_milli), [`cb_value_lh_milli`](#cb_value_lh_milli), [`cb_clip_inset`](#cb_clip_inset), [`cb_interp_lp`](#cb_interp_lp), [`term`](#term), [`cb_emit_len`](#cb_emit_len), [`interp_len`](#interp_len), [`cb_expand_box2`](#cb_expand_box2)
- **Macros:** [`CSS_CALC_MAX_DEPTH`](#css_calc_max_depth), [`CSS_MATHFN_MAX_ARGS`](#css_mathfn_max_args), [`AUTO_REJECT`](#auto_reject), [`AUTO_VALUE`](#auto_value), [`AUTO_RESET`](#auto_reset), [`AUTO_RESET_NONE`](#auto_reset_none)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class calc_val
    <<struct>> calc_val
    class calc_val_px
    <<type_alias>> calc_val_px
    class calc_parser
    <<struct>> calc_parser
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_box_c__cb_interp_fontsize_ex(["cb_interp_fontsize_ex"])
    n_src_css_box_c__cb_length_px(["cb_length_px"])
    n_src_css_box_c__cb_interp_lineheight(["cb_interp_lineheight"])
    n_src_css_box_c__cb_interp_gap(["cb_interp_gap"])
    n_src_css_box_c__cb_interp_len(["cb_interp_len"])
    n_src_css_box_c__cb_math_pick(["cb_math_pick"])
    n_src_css_box_c__cb_math_bounds(["cb_math_bounds"])
    n_src_css_box_c__cb_interp_len_px(["cb_interp_len_px"])
    n_src_css_box_c__cb_clip_inset(["cb_clip_inset"])
    n_src_css_box_c__cb_interp_lp(["cb_interp_lp"])
    n_src_css_box_c__AUTO_RESET_NONE(["AUTO_RESET_NONE"])
    n_src_css_box_c__cb_emit_len(["cb_emit_len"])
    n_src_css_box_c__cb_value_em_milli(["cb_value_em_milli"])
    n_src_css_box_c__cb_value_lh_milli(["cb_value_lh_milli"])
    n_src_css_box_c__cb_expand_box2(["cb_expand_box2"])
    n_src_css_length_c__cl_ctx_initial["css_length.cl_ctx_initial"]
    n_src_css_length_c__cl_resolve["css_length.cl_resolve"]
    n_src_css_box_c__cb_interp_align(["cb_interp_align"])
    n_include_css_select_h__csel_ci_eq["css_select.csel_ci_eq"]
    n_src_css_box_c__cb_interp_weight(["cb_interp_weight"])
    n_src_css_box_c__cb_interp_style(["cb_interp_style"])
    n_src_css_box_c__cb_interp_textdeco(["cb_interp_textdeco"])
    n_src_css_box_c__cb_interp_display(["cb_interp_display"])
    n_src_css_box_c__cb_interp_justify(["cb_interp_justify"])
    n_src_css_box_c__cb_interp_fontsize_ex --> n_src_css_box_c__cb_length_px
    n_src_css_box_c__cb_interp_lineheight --> n_src_css_box_c__cb_length_px
    n_src_css_box_c__cb_interp_gap --> n_src_css_box_c__cb_interp_len
    n_src_css_box_c__cb_math_pick --> n_src_css_box_c__cb_math_bounds
    n_src_css_box_c__cb_interp_len_px --> n_src_css_box_c__cb_length_px
    n_src_css_box_c__cb_interp_len --> n_src_css_box_c__cb_length_px
    n_src_css_box_c__cb_clip_inset --> n_src_css_box_c__cb_interp_lp
    n_src_css_box_c__cb_interp_lp --> n_src_css_box_c__cb_interp_len
    n_src_css_box_c__AUTO_RESET_NONE --> n_src_css_box_c__cb_math_bounds
    n_src_css_box_c__cb_emit_len --> n_src_css_box_c__cb_interp_lp
    n_src_css_box_c__cb_emit_len --> n_src_css_box_c__cb_value_em_milli
    n_src_css_box_c__cb_emit_len --> n_src_css_box_c__cb_value_lh_milli
    n_src_css_box_c__cb_expand_box2 --> n_src_css_box_c__cb_emit_len
    n_src_css_box_c__cb_length_px -.-> n_src_css_length_c__cl_ctx_initial
    n_src_css_box_c__cb_length_px -.-> n_src_css_length_c__cl_resolve
    n_src_css_box_c__cb_interp_align -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_box_c__cb_interp_fontsize_ex -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_box_c__cb_interp_lineheight -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_box_c__cb_interp_weight -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_box_c__cb_interp_style -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_box_c__cb_interp_textdeco -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_box_c__cb_interp_display -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_box_c__cb_interp_gap -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_box_c__cb_interp_justify -.-> n_include_css_select_h__csel_ci_eq
```

## Structs

<a id="calc_val"></a>

### `calc_val`

`struct` | [src/css_box.c:851](../../src/css_box.c#L851)

```c
typedef struct calc_val { double px; double em; double lh; double pct; int is_length; int bare0; } calc_val;
```

bare0: the token was a unitless 0.

Under +/- it may stand for a length (lenient, like every engine's legacy path); under * and / it is the NUMBER zero, or the Tailwind idiom calc(<length> * var(--reverse)) with --reverse:0 fails as length*length.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`px`](#calc_val-px) | type_alias | bare0: the token was a unitless 0. |

<a id="calc_val-px"></a>

#### `calc_val.px`

`type_alias` | [src/css_box.c:851](../../src/css_box.c#L851)

```c
typedef struct calc_val { double px;
```

bare0: the token was a unitless 0.

Under +/- it may stand for a length (lenient, like every engine's legacy path); under * and / it is the NUMBER zero, or the Tailwind idiom calc(<length> * var(--reverse)) with --reverse:0 fails as length*length.

---

<a id="calc_parser"></a>

### `calc_parser`

`struct` `const` | [src/css_box.c:854](../../src/css_box.c#L854)

```c
typedef struct calc_parser { const char *s; size_t n, i; double basis; } calc_parser;
```

basis > 0: what a percentage is compared against inside min()/max()/clamp(); 0 = unknown, and then a percentage there fails the function.

---

## Functions

<a id="cb_length_px"></a>

### `cb_length_px`

`function` | [src/css_box.c:50](../../src/css_box.c#L50)

```c
int cb_length_px(const char *v, double *px)
```

Resolves a NUL-terminated <length> token to px through the canonical resolver.

Returns 1 on success. This is the ONLY place in the cascade that turns a unit into pixels -- see spec/css_length.md for why that matters.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `px` | `double *` |  |  |

**Returns:** `int`

*Calls:* [`cl_ctx_initial`](src.css_length.c.md#cl_ctx_initial), [`cl_resolve`](src.css_length.c.md#cl_resolve)

*Called by:* [`cb_interp_fontsize_ex`](#cb_interp_fontsize_ex), [`cb_interp_len`](#cb_interp_len), [`cb_interp_len_px`](#cb_interp_len_px), [`cb_interp_lineheight`](#cb_interp_lineheight)

---

<a id="cb_interp_align"></a>

### `cb_interp_align`

`function` | [src/css_box.c:55](../../src/css_box.c#L55)

```c
int cb_interp_align(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="relative"></a>

### `RELATIVE`

`function` | [src/css_box.c:64](../../src/css_box.c#L64)

```c
* or RELATIVE (of the inherited size). Absolute: px/pt/rem/viewport units and the * absolute keywords. Relative: em, %, and smaller/larger. *abs is written on every * path, including the -1 failure, s
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `size` | `of the inherited` |  |  |

**Returns:** `* or`

---

<a id="cb_interp_fontsize_ex"></a>

### `cb_interp_fontsize_ex`

`function` | [src/css_box.c:77](../../src/css_box.c#L77)

```c
int cb_interp_fontsize_ex(const char *v, int *abs_out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `abs_out` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`cb_length_px`](#cb_length_px)

---

<a id="cb_fontsize_px_milli"></a>

### `cb_fontsize_px_milli`

`function` | [src/css_box.c:142](../../src/css_box.c#L142)

```c
int cb_fontsize_px_milli(const char *v)
```

The absolute part, in thousandths of a px, of a font-size that also depends on the inherited size (`calc(.75em + 1px)`, whose share is .75); 0 for any other value.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cb_fontsize_px_milli`](#cb_fontsize_px_milli) (include/css_box.h:58).

---

<a id="cb_interp_lineheight"></a>

### `cb_interp_lineheight`

`function` | [src/css_box.c:154](../../src/css_box.c#L154)

```c
int cb_interp_lineheight(const char *v)
```

line-height as a percent of the natural line box.

A unitless multiplier ("1.5" -> 150) or a percent ("160%" -> 160); "normal" is CSS_LINE_NORMAL. Absolute px/em line-heights need a font size we don't have here, so they are dropped (return -1). Clamped to [CSS_LINE_MIN, CSS_LINE_MAX] (anti-DoS).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`cb_length_px`](#cb_length_px)

---

<a id="cb_lineheight_em_milli"></a>

### `cb_lineheight_em_milli`

`function` | [src/css_box.c:204](../../src/css_box.c#L204)

```c
int cb_lineheight_em_milli(const char *v, int line)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `line` | `int` |  |  |

**Returns:** `int`

*Called by:* [`shorthand`](src.css_expand_fx.c.md#shorthand)

---

<a id="cb_interp_weight"></a>

### `cb_interp_weight`

`function` | [src/css_box.c:218](../../src/css_box.c#L218)

```c
int cb_interp_weight(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="cb_interp_style"></a>

### `cb_interp_style`

`function` | [src/css_box.c:228](../../src/css_box.c#L228)

```c
int cb_interp_style(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="cb_interp_textdeco"></a>

### `cb_interp_textdeco`

`function` | [src/css_box.c:238](../../src/css_box.c#L238)

```c
int cb_interp_textdeco(const char *v)
```

text-decoration / text-decoration-line: OR of the line keywords underline / overline / line-through found in the (space-separated) value.

"none" -> 0 (explicit removal). Style/color/thickness tokens (wavy, red, 2px, solid, ...) are ignored. A value carrying no line keyword at all is unsupported -> -1 (dropped).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="cb_interp_display"></a>

### `cb_interp_display`

`function` | [src/css_box.c:258](../../src/css_box.c#L258)

```c
int cb_interp_display(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="cb_interp_gap"></a>

### `cb_interp_gap`

`function` | [src/css_box.c:342](../../src/css_box.c#L342)

```c
int cb_interp_gap(const char *v)
```

One gap length.

Reuses interp_len (px / em / rem / bare 0 / calc() / math functions), so a `gap: 1em` is 16px instead of the old misparse-as-1px, and a trailing junk token fails closed. Negative fails; clamped to CSS_GAP_MAX.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`cb_interp_len`](#cb_interp_len)

---

<a id="cb_interp_justify"></a>

### `cb_interp_justify`

`function` | [src/css_box.c:349](../../src/css_box.c#L349)

```c
int cb_interp_justify(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`csel_ci_starts`](include.css_select.h.md#csel_ci_starts)

---

<a id="repeat"></a>

### `repeat`

`function` | [src/css_box.c:370](../../src/css_box.c#L370)

```c
* repeat(<positive-integer>, <track-list>) into (count * tracks-in-pattern). * repeat(auto-fill|...) / repeat(auto-fit|...) need an available width this pure * parser does not have, so they fail the W
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `integer` | `<positive- >` |  |  |
| `list` | `<track- >` |  |  |

**Returns:** `*`

---

<a id="resolve"></a>

### `resolve`

`function` | [src/css_box.c:426](../../src/css_box.c#L426)

```c
* only columns resolve (spec/grid_tracks.md). */ static int track_size_of(const char *tok);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/grid_tracks.` |  |  |

**Returns:** `* only columns`

---

<a id="cb_expand_grid_auto_cols"></a>

### `cb_expand_grid_auto_cols`

`function` | [src/css_box.c:592](../../src/css_box.c#L592)

```c
int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap)
```

grid-auto-columns: one track, the size of every implicit column.

A list of several is not representable and stays a visible drop.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="cb_expand_grid_template_cols"></a>

### `cb_expand_grid_template_cols`

`function` | [src/css_box.c:735](../../src/css_box.c#L735)

```c
int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap)
```

grid-template-columns: track count PLUS the first CSS_GRID_TRACKS_MAX track sizes, emitted in lock-step (P_GRIDCOLS + P_GRID_TRACK0..7; unsized slots emit 0 = auto so a higher-tier declaration fully resets a lower-tier one). none/url()/malformed drop the declaration, exactly like interp_gridcols.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`csel_substr`](include.css_select.h.md#csel_substr)

---

<a id="cb_expand_grid_template_rows"></a>

### `cb_expand_grid_template_rows`

`function` | [src/css_box.c:761](../../src/css_box.c#L761)

```c
int cb_expand_grid_template_rows(const char *val, css_decl *dst, int cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`csel_substr`](include.css_select.h.md#csel_substr), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`expand_grid_template`](src.css_expand.c.md#expand_grid_template)

---

<a id="accepts"></a>

### `accepts`

`function` | [src/css_box.c:821](../../src/css_box.c#L821)

```c
* itself accepts (no %: this engine has no containing block to resolve it * against, so calc() cannot reach further than interp_len already can). Bounded: * the whole expression already lives inside o
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `against` | `no %: this engine has no containing block to resolve it *` |  |  |
| `can` | `so calc() cannot reach further than interp_len already` |  |  |

**Returns:** `* itself`

---

<a id="cb_math_bounds"></a>

### `cb_math_bounds`

`function` | [src/css_box.c:1192](../../src/css_box.c#L1192)

```c
int cb_math_bounds(const char *v, cb_lp3 *mid, cb_lp3 *lo, cb_lp3 *hi)
```

Splits a value that is ONE min()/max() of two lengths or a clamp() into a value and its bounds: used = max(lo, min(mid, hi)).

Returns the CB_BOUND_* present, 0 when v is no such value.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `mid` | `cb_lp3 *` |  |  |
| `lo` | `cb_lp3 *` |  |  |
| `hi` | `cb_lp3 *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cb_math_bounds`](#cb_math_bounds) (include/css_box.h:31).

*Called by:* [`AUTO_RESET_NONE`](#auto_reset_none), [`cb_math_pick`](#cb_math_pick)

---

<a id="cb_math_pick"></a>

### `cb_math_pick`

`function` | [src/css_box.c:1246](../../src/css_box.c#L1246)

```c
int cb_math_pick(const char *prop, const char *v, double vw, double vh, char *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prop` | `char *` |  |  |
| `v` | `char *` |  |  |
| `vw` | `double` |  |  |
| `vh` | `double` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`csel_ident_ch`](include.css_select.h.md#csel_ident_ch), [`cb_math_bounds`](#cb_math_bounds)

---

<a id="cb_math_length_px"></a>

### `cb_math_length_px`

`function` | [src/css_box.c:1285](../../src/css_box.c#L1285)

```c
int cb_math_length_px(const char *v, double *px)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `px` | `double *` |  |  |

**Returns:** `int`

---

<a id="cb_interp_len_px"></a>

### `cb_interp_len_px`

`function` | [src/css_box.c:1294](../../src/css_box.c#L1294)

```c
int cb_interp_len_px(const char *v, double *px)
```

A <length>, math functions included, unrounded; 0 when v is not one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `px` | `double *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cb_interp_len_px`](#cb_interp_len_px) (include/css_box.h:17).

*Calls:* [`cb_length_px`](#cb_length_px)

---

<a id="cb_interp_len"></a>

### `cb_interp_len`

`function` | [src/css_box.c:1301](../../src/css_box.c#L1301)

```c
int cb_interp_len(const char *v, int allow_auto, int *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `allow_auto` | `int` |  |  |
| `out` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`cb_length_px`](#cb_length_px)

*Called by:* [`cb_interp_gap`](#cb_interp_gap), [`cb_interp_lp`](#cb_interp_lp)

---

<a id="cb_value_em_milli"></a>

### `cb_value_em_milli`

`function` | [src/css_box.c:1380](../../src/css_box.c#L1380)

```c
int cb_value_em_milli(const char *v)
```

The font-relative derivative of `v`, in thousandths of an em, saturating at CSS_EM_MILLI_MAX.

Zero for anything that does not move with the font-size -- which includes a plain px value, a percentage, `auto`, and any value this module could not parse as a length at all.

Deliberately re-resolves rather than being plumbed through interp_len's 17
call sites: the derivative is a property of the VALUE TEXT, so asking the one
canonical resolver for it keeps a single source of truth. calc() answers for
its own sum via calc_eval; a bare token answers through cl_resolve_lp.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`cl_ctx_initial`](src.css_length.c.md#cl_ctx_initial), [`cl_resolve_lp`](src.css_length.c.md#cl_resolve_lp)

*Called by:* [`cb_emit_len`](#cb_emit_len)

---

<a id="cb_value_lh_milli"></a>

### `cb_value_lh_milli`

`function` | [src/css_box.c:1402](../../src/css_box.c#L1402)

```c
int cb_value_lh_milli(const char *v)
```

The [`lh`](include.css_box.h.md#cb_lp3-lh) count of `v` in thousandths, for the cascade to re-resolve against the element's computed line-height (spec/css_length.md section 8.6).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`cl_ctx_initial`](src.css_length.c.md#cl_ctx_initial), [`cl_resolve_lp`](src.css_length.c.md#cl_resolve_lp)

*Called by:* [`cb_emit_len`](#cb_emit_len)

---

<a id="cb_clip_inset"></a>

### `cb_clip_inset`

`function` | [src/css_box.c:1420](../../src/css_box.c#L1420)

```c
int cb_clip_inset(const char *val, int px[4], int pm[4])
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `px` | `int [4]` |  |  |
| `pm` | `int [4]` |  |  |

**Returns:** `int`

*Calls:* [`cb_next_ws_token`](include.css_box.h.md#cb_next_ws_token), [`cb_interp_lp`](#cb_interp_lp), [`strncmp`](src.css_color.c.md#strncmp), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`expand_clip_path`](src.css_expand_fx.c.md#expand_clip_path)

---

<a id="cb_interp_lp"></a>

### `cb_interp_lp`

`function` | [src/css_box.c:1454](../../src/css_box.c#L1454)

```c
int cb_interp_lp(const char *v, int allow_auto, int allow_pct, int *out_px, int *out_pm)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `allow_auto` | `int` |  |  |
| `allow_pct` | `int` |  |  |
| `out_px` | `int *` |  |  |
| `out_pm` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`cb_interp_len`](#cb_interp_len), [`cl_ctx_initial`](src.css_length.c.md#cl_ctx_initial), [`cl_resolve_lp`](src.css_length.c.md#cl_resolve_lp)

*Called by:* [`cb_clip_inset`](#cb_clip_inset), [`cb_emit_len`](#cb_emit_len)

---

<a id="term"></a>

### `term`

`function` | [src/css_box.c:1461](../../src/css_box.c#L1461)

```c
* the same expression and failed closed on the percentage term (its property * may not accept one);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `one` | `its property * may not accept` |  |  |

**Returns:** `* the same expression and failed closed on the percentage`

---

<a id="cb_emit_len"></a>

### `cb_emit_len`

`function` | [src/css_box.c:1558](../../src/css_box.c#L1558)

```c
int cb_emit_len(css_decl *dst, int cap, int slot, const char *val, int allow_auto, int allow_neg)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `slot` | `int` |  |  |
| `val` | `char *` |  |  |
| `allow_auto` | `int` |  |  |
| `allow_neg` | `int` |  |  |

**Returns:** `int`

*Calls:* [`cb_lp_can_be_nonneg`](include.css_box.h.md#cb_lp_can_be_nonneg), [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`csel_span_eq`](include.css_select.h.md#csel_span_eq), [`cb_interp_lp`](#cb_interp_lp), [`cb_value_em_milli`](#cb_value_em_milli), [`cb_value_lh_milli`](#cb_value_lh_milli)

*Called by:* [`cb_expand_box2`](#cb_expand_box2)

---

<a id="interp_len"></a>

### `interp_len`

`function` | [src/css_box.c:1659](../../src/css_box.c#L1659)

```c
* this file that might hand a token to interp_len (transitively: margin/padding/ * inset, flex-basis, border/outline width, text-shadow/box-shadow offsets) uses * this helper, so calc() works uniformly instead of only in single-value * properties. Returns 0 (tok untouched) when there is nothing left to read. */ int cb_next_ws_token(const char **p, char *tok, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `inset` | `transitively: margin/padding/ *` |  |  |
| `basis` | `flex-` |  |  |
| `width` | `border/outline` |  |  |
| `offsets` | `text-shadow/box-shadow` |  |  |

**Returns:** `* this file that might hand a token to`

*Calls:* [`cb_next_ws_token`](include.css_box.h.md#cb_next_ws_token)

---

<a id="cb_expand_box2"></a>

### `cb_expand_box2`

`function` | [src/css_box.c:1732](../../src/css_box.c#L1732)

```c
int cb_expand_box2(const char *val, int slot_start, int slot_end, int allow_auto, int allow_neg, css_decl *dst, int cap)
```

Expands a two-slot logical shorthand (margin-inline / padding-block / inset-inline: one value sets both sides, two set start then end; 2026-07-10).

Fail closed on zero, more than two, or any uninterpretable token.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `slot_start` | `int` |  |  |
| `slot_end` | `int` |  |  |
| `allow_auto` | `int` |  |  |
| `allow_neg` | `int` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`cb_next_ws_token`](include.css_box.h.md#cb_next_ws_token), [`cb_emit_len`](#cb_emit_len), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="css_calc_max_depth"></a>

### `CSS_CALC_MAX_DEPTH`

`macro` | [src/css_box.c:829](../../src/css_box.c#L829)

```c
#define CSS_CALC_MAX_DEPTH
```

--- calc() for length values -------------------------------------------------

A small recursive-descent evaluator over +, -, *, / and parens. Operands are
plain numbers or px/em/rem/vw/vh/vmin/vmax lengths -- the same units interp_len
itself accepts (no %: this engine has no containing block to resolve it
against, so calc() cannot reach further than interp_len already can). Bounded:
the whole expression already lives inside one CSS_VAL_TOK_MAX token,
and CSS_CALC_MAX_DEPTH additionally caps parenthesis nesting -- never unbounded
recursion. Dimensionally checked like real calc(): +/- require both sides to be
the same "shape" (both lengths, or both bare numbers); * requires at least one
bare-number side; / requires a bare-number, non-zero divisor. A bare-number
*result* (e.g. calc(2 * 3), no length anywhere) is not a valid length -> fails.

---

<a id="css_mathfn_max_args"></a>

### `CSS_MATHFN_MAX_ARGS`

`macro` | [src/css_box.c:833](../../src/css_box.c#L833)

```c
#define CSS_MATHFN_MAX_ARGS
```

Max arguments of one min()/max() call (clamp() takes exactly three).

More fail the declaration (anti-DoS; the whole value already fits one CSS_VAL_TOK_MAX token).

---

<a id="auto_reject"></a>

### `AUTO_REJECT`

`macro` | [src/css_box.c:1527](../../src/css_box.c#L1527)

```c
#define AUTO_REJECT
```

How `auto` is treated for a given <length-percentage> slot.

The distinction is not cosmetic. On a margin, `auto` is a real value with real
behaviour (it absorbs free space, which is how `margin:0 auto` centres). On
width/height/min/max it means "size to content" -- and content sizing IS this
engine's behaviour for an undeclared box dimension, so the correct
representation of `width:auto` is an unset dimension whose CASCADE SLOT is
claimed. Claiming matters: `.a{width:200px} .a.b{width:auto}` must come out
content-sized, and dropping the second declaration (which is what happened
before) left the 200px in place. 90 declarations in the measured corpus.

---

<a id="auto_value"></a>

### `AUTO_VALUE`

`macro` | [src/css_box.c:1528](../../src/css_box.c#L1528)

```c
#define AUTO_VALUE
```

`auto` is not in this property's value grammar

---

<a id="auto_reset"></a>

### `AUTO_RESET`

`macro` | [src/css_box.c:1529](../../src/css_box.c#L1529)

```c
#define AUTO_RESET
```

`auto` is a distinct value -> CSS_LEN_AUTO

---

<a id="auto_reset_none"></a>

### `AUTO_RESET_NONE`

`macro` | [src/css_box.c:1533](../../src/css_box.c#L1533)

```c
#define AUTO_RESET_NONE
```

max-width/max-height take `none`, not `auto`, as their "no constraint" initial value (CSS 2.1 section 10.4).

Same reset semantics, different spelling -- kept a distinct mode so `width:none`, which is not valid CSS, still fails closed.

*Calls:* [`cb_lp_can_be_nonneg`](include.css_box.h.md#cb_lp_can_be_nonneg), [`cb_math_bounds`](#cb_math_bounds)

---
