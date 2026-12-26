# `include/css_box.h`

> Source: [include/css_box.h:1](../../include/css_box.h#L1) | language `h` | coverage 15.4% | [API index](../index.md)

## Contents

- **Structs:** [`cb_lp3`](#cb_lp3)
- **Functions:** [`cb_length_px`](#cb_length_px), [`cb_interp_len_px`](#cb_interp_len_px), [`block`](#block), [`cb_interp_len`](#cb_interp_len), [`cb_math_bounds`](#cb_math_bounds), [`wide`](#wide), [`cb_emit_len`](#cb_emit_len), [`cb_expand_box4`](#cb_expand_box4), [`cb_expand_box2`](#cb_expand_box2), [`cb_interp_lp`](#cb_interp_lp), [`cb_value_em_milli`](#cb_value_em_milli), [`cb_value_lh_milli`](#cb_value_lh_milli), [`rectangle`](#rectangle), [`cb_lp_can_be_nonneg`](#cb_lp_can_be_nonneg), [`cb_next_ws_token`](#cb_next_ws_token), [`cb_interp_align`](#cb_interp_align), [`cb_interp_fontsize_ex`](#cb_interp_fontsize_ex), [`cb_fontsize_px_milli`](#cb_fontsize_px_milli), [`cb_interp_lineheight`](#cb_interp_lineheight), [`number`](#number), [`cb_interp_weight`](#cb_interp_weight), [`cb_interp_style`](#cb_interp_style), [`cb_interp_textdeco`](#cb_interp_textdeco), [`cb_interp_display`](#cb_interp_display), [`cb_interp_gap`](#cb_interp_gap), [`cb_interp_justify`](#cb_interp_justify), [`cb_interp_gridcols`](#cb_interp_gridcols), [`cb_expand_grid_template_cols`](#cb_expand_grid_template_cols), [`cb_expand_grid_auto_cols`](#cb_expand_grid_auto_cols), [`strings`](#strings)
- **Macros:** [`CB_AUTO_REJECT`](#cb_auto_reject), [`CB_AUTO_VALUE`](#cb_auto_value), [`CB_AUTO_RESET`](#cb_auto_reset), [`CB_AUTO_RESET_NONE`](#cb_auto_reset_none), [`CB_BOUND_LO`](#cb_bound_lo), [`CB_BOUND_HI`](#cb_bound_hi)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class cb_lp3
    <<struct>> cb_lp3
    class cb_lp3_lh
    <<type_alias>> cb_lp3_lh
```

## Structs

<a id="cb_lp3"></a>

### `cb_lp3`

`struct` | [include/css_box.h:26](../../include/css_box.h#L26)

```c
typedef struct cb_lp3 { int px, pm, em, lh; } cb_lp3;
```

One <length-percentage>: px, per-mille and thousandths of an em and of a line (already inside px at the initial font-size).

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`lh`](#cb_lp3-lh) | type_alias | One <length-percentage>: px, per-mille and thousandths of an em and of a line (already inside px at the initial font-size). |

<a id="cb_lp3-lh"></a>

#### `cb_lp3.lh`

`type_alias` | [include/css_box.h:26](../../include/css_box.h#L26)

```c
typedef struct cb_lp3 { int px, pm, em, lh;
```

One <length-percentage>: px, per-mille and thousandths of an em and of a line (already inside px at the initial font-size).

---

## Functions

<a id="cb_length_px"></a>

### `cb_length_px`

`function` | [include/css_box.h:15](../../include/css_box.h#L15)

```c
int cb_length_px(const char *v, double *px);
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

`function` | [include/css_box.h:17](../../include/css_box.h#L17)

```c
int cb_interp_len_px(const char *v, double *px);
```

A <length>, math functions included, unrounded; 0 when v is not one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `px` | `double *` |  |  |

**Returns:** `int`

---

<a id="block"></a>

### `block`

`function` | [include/css_box.h:21](../../include/css_box.h#L21)

```c
* For contexts with no element and no containing block (media query values). */ int cb_math_length_px(const char *v, double *px);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `values` | `media query` |  |  |

**Returns:** `* For contexts with no element and no containing`

---

<a id="cb_interp_len"></a>

### `cb_interp_len`

`function` | [include/css_box.h:23](../../include/css_box.h#L23)

```c
int cb_interp_len(const char *v, int allow_auto, int *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `allow_auto` | `int` |  |  |
| `out` | `int *` |  |  |

**Returns:** `int`

*Called by:* [`ct_expand_shadow`](src.css_text.c.md#ct_expand_shadow), [`ct_interp_textdeco_thickness`](src.css_text.c.md#ct_interp_textdeco_thickness)

---

<a id="cb_math_bounds"></a>

### `cb_math_bounds`

`function` | [include/css_box.h:31](../../include/css_box.h#L31)

```c
int cb_math_bounds(const char *v, cb_lp3 *mid, cb_lp3 *lo, cb_lp3 *hi);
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

---

<a id="wide"></a>

### `wide`

`function` | [include/css_box.h:33](../../include/css_box.h#L33)

```c
* containing block is as wide (or tall) as the viewport vw x vh. Returns 1 with the new text in out, * 0 when v has none, prop does not take part, or it does not evaluate (out is then unspecified). */
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tall` | `or` |  |  |

**Returns:** `* containing block is as`

---

<a id="cb_emit_len"></a>

### `cb_emit_len`

`function` | [include/css_box.h:36](../../include/css_box.h#L36)

```c
int cb_emit_len(css_decl *dst, int cap, int slot, const char *val, int allow_auto, int allow_neg);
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

---

<a id="cb_expand_box4"></a>

### `cb_expand_box4`

`function` | [include/css_box.h:38](../../include/css_box.h#L38)

```c
int cb_expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `slot_top` | `int` |  |  |
| `allow_auto` | `int` |  |  |
| `allow_neg` | `int` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Called by:* [`expand_box4`](src.css.c.md#expand_box4)

---

<a id="cb_expand_box2"></a>

### `cb_expand_box2`

`function` | [include/css_box.h:40](../../include/css_box.h#L40)

```c
int cb_expand_box2(const char *val, int slot_start, int slot_end, int allow_auto, int allow_neg, css_decl *dst, int cap);
```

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

---

<a id="cb_interp_lp"></a>

### `cb_interp_lp`

`function` | [include/css_box.h:42](../../include/css_box.h#L42)

```c
int cb_interp_lp(const char *v, int allow_auto, int allow_pct, int *out_px, int *out_pm);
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

*Called by:* [`ct_expand_valign`](src.css_text.c.md#ct_expand_valign)

---

<a id="cb_value_em_milli"></a>

### `cb_value_em_milli`

`function` | [include/css_box.h:44](../../include/css_box.h#L44)

```c
int cb_value_em_milli(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`ct_emit_spacing`](src.css_text.c.md#ct_emit_spacing), [`ct_expand_valign`](src.css_text.c.md#ct_expand_valign)

---

<a id="cb_value_lh_milli"></a>

### `cb_value_lh_milli`

`function` | [include/css_box.h:46](../../include/css_box.h#L46)

```c
int cb_value_lh_milli(const char *v);
```

The value's [`lh`](#cb_lp3-lh) count in thousandths (bare token only), 0 if none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="rectangle"></a>

### `rectangle`

`function` | [include/css_box.h:48](../../include/css_box.h#L48)

```c
* rectangle (top, right, bottom, left): px[i] + pm[i]/1000 of the border box (height for * top/bottom, width for left/right). A right/bottom inset r is the edge at 100% - r. The * `round` radii are ig
```

**Returns:** `` px[i] + pm[i]/1000 of the border box (height for * top/bottom, width for left/right). A right/bottom inset r is the edge at 100% - r. The * `round` radii are ig ``

*Called by:* [`csh_parse`](src.clip_shape.c.md#csh_parse)

---

<a id="cb_lp_can_be_nonneg"></a>

### `cb_lp_can_be_nonneg`

`function` | [include/css_box.h:52](../../include/css_box.h#L52)

```c
int cb_lp_can_be_nonneg(int px_val, int pct_pm);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `px_val` | `int` |  |  |
| `pct_pm` | `int` |  |  |

**Returns:** `int`

*Called by:* [`lp_can_be_nonneg`](src.css.c.md#lp_can_be_nonneg), [`AUTO_RESET_NONE`](src.css_box.c.md#auto_reset_none), [`cb_emit_len`](src.css_box.c.md#cb_emit_len)

---

<a id="cb_next_ws_token"></a>

### `cb_next_ws_token`

`function` | [include/css_box.h:53](../../include/css_box.h#L53)

```c
int cb_next_ws_token(const char **p, char *tok, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `char **` |  |  |
| `tok` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`interp_bg_repeat2`](src.css.c.md#interp_bg_repeat2), [`interp_font_variant`](src.css.c.md#interp_font_variant), [`next_ws_token`](src.css.c.md#next_ws_token), [`cb_clip_inset`](src.css_box.c.md#cb_clip_inset), [`cb_expand_box2`](src.css_box.c.md#cb_expand_box2), [`interp_len`](src.css_box.c.md#interp_len), [`ct_expand_shadow`](src.css_text.c.md#ct_expand_shadow)

---

<a id="cb_interp_align"></a>

### `cb_interp_align`

`function` | [include/css_box.h:54](../../include/css_box.h#L54)

```c
int cb_interp_align(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="cb_interp_fontsize_ex"></a>

### `cb_interp_fontsize_ex`

`function` | [include/css_box.h:55](../../include/css_box.h#L55)

```c
int cb_interp_fontsize_ex(const char *v, int *abs_out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `abs_out` | `int *` |  |  |

**Returns:** `int`

---

<a id="cb_fontsize_px_milli"></a>

### `cb_fontsize_px_milli`

`function` | [include/css_box.h:58](../../include/css_box.h#L58)

```c
int cb_fontsize_px_milli(const char *v);
```

The absolute part, in thousandths of a px, of a font-size that also depends on the inherited size (`calc(.75em + 1px)`, whose share is .75); 0 for any other value.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="cb_interp_lineheight"></a>

### `cb_interp_lineheight`

`function` | [include/css_box.h:59](../../include/css_box.h#L59)

```c
int cb_interp_lineheight(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="number"></a>

### `number`

`function` | [include/css_box.h:62](../../include/css_box.h#L62)

```c
* number (CSS 2.1 10.8.1). Otherwise the thousandths of an em inside the length `line` holds for a * 16px font (`calc(1.5em + 2px)`), 0 for none. */ int cb_lineheight_em_milli(const char *v, int line)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` |  |  |  |

**Returns:** `*`

---

<a id="cb_interp_weight"></a>

### `cb_interp_weight`

`function` | [include/css_box.h:65](../../include/css_box.h#L65)

```c
int cb_interp_weight(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="cb_interp_style"></a>

### `cb_interp_style`

`function` | [include/css_box.h:66](../../include/css_box.h#L66)

```c
int cb_interp_style(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="cb_interp_textdeco"></a>

### `cb_interp_textdeco`

`function` | [include/css_box.h:67](../../include/css_box.h#L67)

```c
int cb_interp_textdeco(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="cb_interp_display"></a>

### `cb_interp_display`

`function` | [include/css_box.h:68](../../include/css_box.h#L68)

```c
int cb_interp_display(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="cb_interp_gap"></a>

### `cb_interp_gap`

`function` | [include/css_box.h:69](../../include/css_box.h#L69)

```c
int cb_interp_gap(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="cb_interp_justify"></a>

### `cb_interp_justify`

`function` | [include/css_box.h:70](../../include/css_box.h#L70)

```c
int cb_interp_justify(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="cb_interp_gridcols"></a>

### `cb_interp_gridcols`

`function` | [include/css_box.h:71](../../include/css_box.h#L71)

```c
int cb_interp_gridcols(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="cb_expand_grid_template_cols"></a>

### `cb_expand_grid_template_cols`

`function` | [include/css_box.h:72](../../include/css_box.h#L72)

```c
int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="cb_expand_grid_auto_cols"></a>

### `cb_expand_grid_auto_cols`

`function` | [include/css_box.h:73](../../include/css_box.h#L73)

```c
int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="strings"></a>

### `strings`

`function` | [include/css_box.h:75](../../include/css_box.h#L75)

```c
* Quoted area strings (the grid-template shorthand's row half) are skipped. */ int cb_expand_grid_template_rows(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `half` | `the grid-template shorthand's row` |  |  |

**Returns:** `* Quoted area`

---

## Macros

<a id="cb_auto_reject"></a>

### `CB_AUTO_REJECT`

`macro` | [include/css_box.h:10](../../include/css_box.h#L10)

```c
#define CB_AUTO_REJECT
```

---

<a id="cb_auto_value"></a>

### `CB_AUTO_VALUE`

`macro` | [include/css_box.h:11](../../include/css_box.h#L11)

```c
#define CB_AUTO_VALUE
```

---

<a id="cb_auto_reset"></a>

### `CB_AUTO_RESET`

`macro` | [include/css_box.h:12](../../include/css_box.h#L12)

```c
#define CB_AUTO_RESET
```

---

<a id="cb_auto_reset_none"></a>

### `CB_AUTO_RESET_NONE`

`macro` | [include/css_box.h:13](../../include/css_box.h#L13)

```c
#define CB_AUTO_RESET_NONE
```

---

<a id="cb_bound_lo"></a>

### `CB_BOUND_LO`

`macro` | [include/css_box.h:27](../../include/css_box.h#L27)

```c
#define CB_BOUND_LO
```

---

<a id="cb_bound_hi"></a>

### `CB_BOUND_HI`

`macro` | [include/css_box.h:28](../../include/css_box.h#L28)

```c
#define CB_BOUND_HI
```

---
