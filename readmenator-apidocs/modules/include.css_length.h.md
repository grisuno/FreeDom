# `include/css_length.h`

> Source: [include/css_length.h:1](../../include/css_length.h#L1) | language `h` | coverage 60.9% | [API index](../index.md)

## Contents

- **Structs:** [`cl_ctx`](#cl_ctx), [`cl_lp`](#cl_lp)
- **Enums:** [`cl_status`](#cl_status)
- **Functions:** [`font`](#font), [`prelude`](#prelude), [`cl_unit_is_font_relative`](#cl_unit_is_font_relative), [`cl_unit_font_ratio`](#cl_unit_font_ratio), [`here`](#here), [`length`](#length), [`cl_number`](#cl_number), [`cl_is_length_unit`](#cl_is_length_unit), [`cl_cq_rewrite`](#cl_cq_rewrite), [`cl_has_cq_units`](#cl_has_cq_units)
- **Macros:** [`CL_MAX_TOKEN`](#cl_max_token), [`CL_INITIAL_FONT_SIZE`](#cl_initial_font_size), [`CL_NORMAL_LINE_RATIO`](#cl_normal_line_ratio), [`CL_FALLBACK_EX_RATIO`](#cl_fallback_ex_ratio), [`CL_FALLBACK_CH_RATIO`](#cl_fallback_ch_ratio), [`CL_FALLBACK_CAP_RATIO`](#cl_fallback_cap_ratio), [`CL_FALLBACK_IC_RATIO`](#cl_fallback_ic_ratio)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class cl_status
    <<enum>> cl_status
    class cl_ctx
    <<struct>> cl_ctx
    class cl_ctx_font_size
    <<type_alias>> cl_ctx_font_size
    class cl_lp
    <<struct>> cl_lp
    class cl_lp_px
    <<type_alias>> cl_lp_px
```

## Structs

<a id="cl_ctx"></a>

### `cl_ctx`

`struct` | [include/css_length.h:93](../../include/css_length.h#L93)

```c
typedef struct cl_ctx
```

The state a <length> is measured against.

A CSS length is a number PLUS its context; making that context an explicit argument is what keeps the conversion factors out of the call sites.

Anti-fingerprinting doctrine: viewport_w/viewport_h default to the NORMALIZED
desktop (CSS_MEDIA_DEFAULT_WIDTH/HEIGHT), never the real window. A computed
length must never leak real window geometry to hostile content. Only @media
width queries see the render width.

The four font-metric fields are <= 0 until a font has actually been measured,
in which case the spec-named fallbacks above apply. They exist so text_shape
(trusted side, local fonts) can supply real metrics later without this module
changing at all.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`font_size`](#cl_ctx-font_size) | type_alias | The state a <length> is measured against. |

<a id="cl_ctx-font_size"></a>

#### `cl_ctx.font_size`

`type_alias` | [include/css_length.h:93](../../include/css_length.h#L93)

```c
typedef struct cl_ctx { double font_size;
```

The state a <length> is measured against.

A CSS length is a number PLUS its context; making that context an explicit argument is what keeps the conversion factors out of the call sites.

Anti-fingerprinting doctrine: viewport_w/viewport_h default to the NORMALIZED
desktop (CSS_MEDIA_DEFAULT_WIDTH/HEIGHT), never the real window. A computed
length must never leak real window geometry to hostile content. Only @media
width queries see the render width.

The four font-metric fields are <= 0 until a font has actually been measured,
in which case the spec-named fallbacks above apply. They exist so text_shape
(trusted side, local fonts) can supply real metrics later without this module
changing at all.

---

<a id="cl_lp"></a>

### `cl_lp`

`struct` | [include/css_length.h:141](../../include/css_length.h#L141)

```c
typedef struct cl_lp
```

A resolved <length-percentage> (CSS Values 4 section 5.3): the absolute px component and the percentage component, kept SEPARATE because only the caller knows the containing block the percentage measures against.

The two coexist rather than being alternatives: `calc(100% - 10px)` is one
computed value with px == -10 and pct == 100 (CSS Values 4 section 10.3), so
a union or an "either/or" enum could not represent it.

pct is in PERCENT units (50% -> 50.0), not a fraction: it is what the author
wrote. The engine's wire format stores per-mille integers, but that is the
IPC codec's convention, not this type's.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`px`](#cl_lp-px) | type_alias | A resolved <length-percentage> (CSS Values 4 section 5.3): the absolute px component and the percentage component, kept SEPARATE because only the caller knows... |

<a id="cl_lp-px"></a>

#### `cl_lp.px`

`type_alias` | [include/css_length.h:141](../../include/css_length.h#L141)

```c
typedef struct cl_lp { double px;
```

A resolved <length-percentage> (CSS Values 4 section 5.3): the absolute px component and the percentage component, kept SEPARATE because only the caller knows the containing block the percentage measures against.

The two coexist rather than being alternatives: `calc(100% - 10px)` is one
computed value with px == -10 and pct == 100 (CSS Values 4 section 10.3), so
a union or an "either/or" enum could not represent it.

pct is in PERCENT units (50% -> 50.0), not a fraction: it is what the author
wrote. The engine's wire format stores per-mille integers, but that is the
IPC codec's convention, not this type's.

---

## Enums

<a id="cl_status"></a>

### `cl_status`

`enum` | [include/css_length.h:70](../../include/css_length.h#L70)

```c
typedef enum cl_status
```

---

## Functions

<a id="font"></a>

### `font`

`function` | [include/css_length.h:43](../../include/css_length.h#L43)

```c
* painter measures it per font (gui/bui_text.c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `gui/bui_text.` |  |  |

**Returns:** `* painter measures it per`

---

<a id="prelude"></a>

### `prelude`

`function` | [include/css_length.h:108](../../include/css_length.h#L108)

```c
* correct context for a media query prelude (whose `em` is defined to use the * initial font size, never the author's root) and the conservative default * everywhere else. */ cl_ctx cl_ctx_initial(voi
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `size` | `` whose `em` is defined to use the * initial font `` |  |  |
| `root` | `never the author's` |  |  |

**Returns:** `* correct context for a media query`

---

<a id="cl_unit_is_font_relative"></a>

### `cl_unit_is_font_relative`

`function` | [include/css_length.h:169](../../include/css_length.h#L169)

```c
* cl_unit_is_font_relative() draws. */ /* * Re-fits a resolved length to a different font-size: * * used = px + em * (font_size - from_font_size) * * This is the whole rule and the only place the deri
```

**Returns:** `*`

---

<a id="cl_unit_font_ratio"></a>

### `cl_unit_font_ratio`

`function` | [include/css_length.h:194](../../include/css_length.h#L194)

```c
double cl_unit_font_ratio(const char *unit, size_t unit_len);
```

How many px one of `unit` is worth per 1px of font-size -- the per-unit derivative behind cl_lp.em.

[`em`](include.css_box.h.md#cb_lp3-em) answers 1, `ex` its 0.5 fallback ratio, and every non-font-relative unit (px, pt, vw, and rem/rlh) answers 0.

Read out of the cl_unit_scale table rather than written by hand, so a unit
added to section 6.1 gets its coefficient automatically and the two can never
disagree. Exported for calc(), which tokenizes its own dimensions and needs
the derivative of each term to sum them.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `unit` | `char *` |  |  |
| `unit_len` | `size_t` |  |  |

**Returns:** `double`

---

<a id="here"></a>

### `here`

`function` | [include/css_length.h:198](../../include/css_length.h#L198)

```c
* Every input cl_resolve accepts resolves identically here (with has_pct 0);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `has_pct` | `with 0` |  |  |

**Returns:** `* Every input cl_resolve accepts resolves identically`

---

<a id="length"></a>

### `length`

`function` | [include/css_length.h:218](../../include/css_length.h#L218)

```c
* * A basis that is not a usable length (negative, zero, non-finite) contributes * nothing, but the absolute component still survives: dropping it would throw * away a length the author did state. */
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `finite` | `non-` |  |  |

**Returns:** `* * A basis that is not a usable`

---

<a id="cl_number"></a>

### `cl_number`

`function` | [include/css_length.h:242](../../include/css_length.h#L242)

```c
int cl_number(const char *s, double *out, const char **endp);
```

Parses a CSS <number> at the start of `s` (CSS Syntax Level 3, 4.3.12):

[+-]?  ( digit+ ('.' digit*)?  |  '.' digit+ )  ( [eE] [+-]? digit+ )?

Returns 1 on success, writing *out and pointing *endp at the first
unconsumed character; 0 if there is no number there.

Exported because it is the same grammar for a length, a colour channel, an
opacity and a transform argument, and having one implementation is what
prevents them from disagreeing. The previous private parser required a digit
BEFORE the decimal point, so the extremely common `.5` spelling -- as in
`rgba(0,0,0,.5)`, `opacity:.75` or `padding:0 28px 0 .75em` -- was rejected
and the whole declaration dropped.

Locale-independent by construction: it never calls strtod, so a locale whose
decimal separator is ',' cannot truncate "1.5px" to 1px.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `out` | `double *` |  |  |
| `endp` | `char **` |  |  |

**Returns:** `int`

*Called by:* [`ct_interp_aspect_ratio`](src.css_text.c.md#ct_interp_aspect_ratio), [`ct_interp_tabsize`](src.css_text.c.md#ct_interp_tabsize)

---

<a id="cl_is_length_unit"></a>

### `cl_is_length_unit`

`function` | [include/css_length.h:258](../../include/css_length.h#L258)

```c
int cl_is_length_unit(const char *unit, size_t unit_len);
```

Non-zero when `unit` names a <length> unit at all (any of the three families plus px).

Used to tell "unsupported unit" apart from "not a length".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `unit` | `char *` |  |  |
| `unit_len` | `size_t` |  |  |

**Returns:** `int`

---

<a id="cl_cq_rewrite"></a>

### `cl_cq_rewrite`

`function` | [include/css_length.h:280](../../include/css_length.h#L280)

```c
size_t cl_cq_rewrite(const char *s, double w, double h, double fw, double fh, char *out, size_t cap);
```

Container query length units (CSS Contain 3 section 6; spec/css_length.md section 12).

Rewrites every <number>cqw/cqh/cqi/cqb/cqmin/cqmax dimension of s into px against the query container's content box w x h; a side < 0 (unknown, or no eligible container) uses fw/fh, the small viewport. Strings, url(...) bodies and identifiers that merely contain the letters are copied untouched. Writes a NUL-terminated result to out and returns its length, or (size_t)-1 when it does not fit (the caller drops the value).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `fw` | `double` |  |  |
| `fh` | `double` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="cl_has_cq_units"></a>

### `cl_has_cq_units`

`function` | [include/css_length.h:284](../../include/css_length.h#L284)

```c
int cl_has_cq_units(const char *s);
```

1 when s holds at least one container query length dimension (same scanner).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

---

## Macros

<a id="cl_max_token"></a>

### `CL_MAX_TOKEN`

`macro` | [include/css_length.h:33](../../include/css_length.h#L33)

```c
#define CL_MAX_TOKEN
```

Longest value accepted.

A <length> token is a number plus at most a handful of ASCII unit characters; anything longer is not a length and fails closed rather than being scanned. Also bounds a value that is missing its NUL.

---

<a id="cl_initial_font_size"></a>

### `CL_INITIAL_FONT_SIZE`

`macro` | [include/css_length.h:39](../../include/css_length.h#L39)

```c
#define CL_INITIAL_FONT_SIZE
```

CSS initial value of `font-size` (the `medium` absolute-size keyword mapped to px).

Not a Freedom convention: it is what every UA uses as the initial computed font-size, and it is the value against which a media query's [`em`](include.css_box.h.md#cb_lp3-em) is defined to resolve.

---

<a id="cl_normal_line_ratio"></a>

### `CL_NORMAL_LINE_RATIO`

`macro` | [include/css_length.h:47](../../include/css_length.h#L47)

```c
#define CL_NORMAL_LINE_RATIO
```

Ratio used for `line_height` in cl_ctx_initial and for `lh` under `line-height: normal`: the font's natural line box (ascent + descent).

The painter measures it per font (gui/bui_text.c); the worker, which never opens a font, uses the default sans face's -- Noto Sans, hhea 1069 + 293 per 1000 em, which is also what Firefox lays `normal` out with on this platform. A smaller value made every `max-height: Nlh` clamp cut its last line in half.

---

<a id="cl_fallback_ex_ratio"></a>

### `CL_FALLBACK_EX_RATIO`

`macro` | [include/css_length.h:59](../../include/css_length.h#L59)

```c
#define CL_FALLBACK_EX_RATIO
```

Spec-named fallbacks for font metrics the caller has not supplied.

CSS Values 4: 6.1.1 ex  -- "a value of 0.5em should be used" when x-height is unknown. 6.1.2 ch  -- the `0` glyph "must be assumed to be 0.5em wide" when unknown; deliberately NOT followed, see CL_FALLBACK_CH_RATIO below. 6.1.3 cap -- falls back to the font's ascent metric; 0.7em approximates the cap-height of the default serif/sans faces. 6.1.4 ic  -- the CJK water ideograph "must be assumed to be 1em" when unknown. These are ratios of the element's font-size, never absolute px.

---

<a id="cl_fallback_ch_ratio"></a>

### `CL_FALLBACK_CH_RATIO`

`macro` | [include/css_length.h:66](../../include/css_length.h#L66)

```c
#define CL_FALLBACK_CH_RATIO
```

ch (tanda 90): the cascade runs in the confined worker, which never touches a font (and must not learn the local ones: anti-fingerprinting), so [`ch`](include.js_ext.h.md#ch) is always this ratio.

The spec's 0.5em is the advance of `0` in Times; nearly every page that uses [`ch`](include.js_ext.h.md#ch) sets a sans face, whose `0` is wider -- Arial/Helvetica/Liberation Sans 0.556, the web's canonical sans metric (Firefox here, default sans, measures 0.5725). At 0.5 a `16ch` heading was 448 px where Firefox gives 513 and its text wrapped a line early.

---

<a id="cl_fallback_cap_ratio"></a>

### `CL_FALLBACK_CAP_RATIO`

`macro` | [include/css_length.h:67](../../include/css_length.h#L67)

```c
#define CL_FALLBACK_CAP_RATIO
```

---

<a id="cl_fallback_ic_ratio"></a>

### `CL_FALLBACK_IC_RATIO`

`macro` | [include/css_length.h:68](../../include/css_length.h#L68)

```c
#define CL_FALLBACK_IC_RATIO
```

---
