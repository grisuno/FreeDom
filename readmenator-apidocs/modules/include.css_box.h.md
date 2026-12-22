# `include/css_box.h`

> Source: [include/css_box.h:1](../../include/css_box.h#L1) | language `h` | coverage 9.4% | [API index](../index.md)

## Contents

- **Functions:** [`cb_length_px`](#cb_length_px), [`cb_interp_len_px`](#cb_interp_len_px), [`block`](#block), [`cb_interp_len`](#cb_interp_len), [`cb_emit_len`](#cb_emit_len), [`cb_expand_box4`](#cb_expand_box4), [`cb_expand_box2`](#cb_expand_box2), [`cb_interp_lp`](#cb_interp_lp), [`cb_value_em_milli`](#cb_value_em_milli), [`cb_value_lh_milli`](#cb_value_lh_milli), [`rectangle`](#rectangle), [`cb_lp_can_be_nonneg`](#cb_lp_can_be_nonneg), [`cb_next_ws_token`](#cb_next_ws_token), [`cb_interp_align`](#cb_interp_align), [`cb_interp_fontsize_ex`](#cb_interp_fontsize_ex), [`cb_interp_lineheight`](#cb_interp_lineheight), [`cb_lineheight_is_length`](#cb_lineheight_is_length), [`cb_interp_weight`](#cb_interp_weight), [`cb_interp_style`](#cb_interp_style), [`cb_interp_textdeco`](#cb_interp_textdeco), [`cb_interp_display`](#cb_interp_display), [`cb_interp_gap`](#cb_interp_gap), [`cb_interp_justify`](#cb_interp_justify), [`cb_interp_gridcols`](#cb_interp_gridcols), [`cb_expand_grid_template_cols`](#cb_expand_grid_template_cols), [`cb_expand_grid_auto_cols`](#cb_expand_grid_auto_cols), [`strings`](#strings)
- **Macros:** [`CB_AUTO_REJECT`](#cb_auto_reject), [`CB_AUTO_VALUE`](#cb_auto_value), [`CB_AUTO_RESET`](#cb_auto_reset), [`CB_AUTO_RESET_NONE`](#cb_auto_reset_none)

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

<a id="cb_emit_len"></a>

### `cb_emit_len`

`function` | [include/css_box.h:24](../../include/css_box.h#L24)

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

*Called by:* [`emit_len`](src.css.c.md#emit_len), [`AUTO_RESET_NONE`](src.css_box.c.md#auto_reset_none), [`cb_expand_box2`](src.css_box.c.md#cb_expand_box2)

---

<a id="cb_expand_box4"></a>

### `cb_expand_box4`

`function` | [include/css_box.h:26](../../include/css_box.h#L26)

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

`function` | [include/css_box.h:28](../../include/css_box.h#L28)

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

`function` | [include/css_box.h:30](../../include/css_box.h#L30)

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

`function` | [include/css_box.h:32](../../include/css_box.h#L32)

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

`function` | [include/css_box.h:34](../../include/css_box.h#L34)

```c
int cb_value_lh_milli(const char *v);
```

The value's `lh` count in thousandths (bare token only), 0 if none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`AUTO_RESET_NONE`](src.css_box.c.md#auto_reset_none)

---

<a id="rectangle"></a>

### `rectangle`

`function` | [include/css_box.h:36](../../include/css_box.h#L36)

```c
* rectangle (top, right, bottom, left): px[i] + pm[i]/1000 of the border box (height for * top/bottom, width for left/right). A right/bottom inset r is the edge at 100% - r. The * `round` radii are ig
```

**Returns:** `` px[i] + pm[i]/1000 of the border box (height for * top/bottom, width for left/right). A right/bottom inset r is the edge at 100% - r. The * `round` radii are ig ``

---

<a id="cb_lp_can_be_nonneg"></a>

### `cb_lp_can_be_nonneg`

`function` | [include/css_box.h:40](../../include/css_box.h#L40)

```c
int cb_lp_can_be_nonneg(int px_val, int pct_pm);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `px_val` | `int` |  |  |
| `pct_pm` | `int` |  |  |

**Returns:** `int`

*Called by:* [`lp_can_be_nonneg`](src.css.c.md#lp_can_be_nonneg), [`AUTO_RESET_NONE`](src.css_box.c.md#auto_reset_none)

---

<a id="cb_next_ws_token"></a>

### `cb_next_ws_token`

`function` | [include/css_box.h:41](../../include/css_box.h#L41)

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

*Called by:* [`interp_bg_repeat2`](src.css.c.md#interp_bg_repeat2), [`next_ws_token`](src.css.c.md#next_ws_token), [`cb_clip_inset`](src.css_box.c.md#cb_clip_inset), [`cb_expand_box2`](src.css_box.c.md#cb_expand_box2), [`interp_len`](src.css_box.c.md#interp_len), [`ct_expand_shadow`](src.css_text.c.md#ct_expand_shadow)

---

<a id="cb_interp_align"></a>

### `cb_interp_align`

`function` | [include/css_box.h:42](../../include/css_box.h#L42)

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

`function` | [include/css_box.h:43](../../include/css_box.h#L43)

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

<a id="cb_interp_lineheight"></a>

### `cb_interp_lineheight`

`function` | [include/css_box.h:44](../../include/css_box.h#L44)

```c
int cb_interp_lineheight(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="cb_lineheight_is_length"></a>

### `cb_lineheight_is_length`

`function` | [include/css_box.h:47](../../include/css_box.h#L47)

```c
int cb_lineheight_is_length(const char *v, int line);
```

1 when `line` (cb_interp_lineheight of v) came from an em or %: its computed value is a length of the declaring element, inherited as such, unlike a number (CSS 2.1 10.8.1).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `line` | `int` |  |  |

**Returns:** `int`

---

<a id="cb_interp_weight"></a>

### `cb_interp_weight`

`function` | [include/css_box.h:48](../../include/css_box.h#L48)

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

`function` | [include/css_box.h:49](../../include/css_box.h#L49)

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

`function` | [include/css_box.h:50](../../include/css_box.h#L50)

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

`function` | [include/css_box.h:51](../../include/css_box.h#L51)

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

`function` | [include/css_box.h:52](../../include/css_box.h#L52)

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

`function` | [include/css_box.h:53](../../include/css_box.h#L53)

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

`function` | [include/css_box.h:54](../../include/css_box.h#L54)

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

`function` | [include/css_box.h:55](../../include/css_box.h#L55)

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

`function` | [include/css_box.h:56](../../include/css_box.h#L56)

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

`function` | [include/css_box.h:58](../../include/css_box.h#L58)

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
