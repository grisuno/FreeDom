# `src/css.c`

> Source: [src/css.c:1](../../src/css.c#L1) | language `c` | coverage 44.8% | [API index](../index.md)

## Contents

- **Functions:** [`parse_num`](#parse_num), [`interp_color`](#interp_color), [`css_wide_keyword`](#css_wide_keyword), [`bg_alpha_of`](#bg_alpha_of), [`interp_bg`](#interp_bg), [`expand_bg_image`](#expand_bg_image), [`expand_background`](#expand_background), [`emit_len`](#emit_len), [`expand_box4`](#expand_box4), [`expand_box2`](#expand_box2), [`interp_len`](#interp_len), [`interp_lp`](#interp_lp), [`lp_can_be_nonneg`](#lp_can_be_nonneg), [`next_ws_token`](#next_ws_token), [`interp_align`](#interp_align), [`interp_fontsize_ex`](#interp_fontsize_ex), [`anim_iters`](#anim_iters), [`interp_lineheight`](#interp_lineheight), [`interp_weight`](#interp_weight), [`interp_style`](#interp_style), [`interp_textdeco`](#interp_textdeco), [`interp_display`](#interp_display), [`interp_gap`](#interp_gap), [`interp_justify`](#interp_justify), [`expand_grid_template_cols`](#expand_grid_template_cols), [`interp_fontfamily`](#interp_fontfamily), [`interp_texttransform`](#interp_texttransform), [`interp_opacity`](#interp_opacity), [`expand_valign`](#expand_valign), [`interp_transition_property`](#interp_transition_property), [`interp_whitespace`](#interp_whitespace), [`interp_tabsize`](#interp_tabsize), [`interp_textdeco_style`](#interp_textdeco_style), [`interp_textdeco_thickness`](#interp_textdeco_thickness), [`interp_aspect_ratio`](#interp_aspect_ratio), [`interp_direction`](#interp_direction), [`interp_liststyle`](#interp_liststyle), [`emit_spacing`](#emit_spacing), [`expand_shadow`](#expand_shadow), [`interp_position`](#interp_position), [`interp_boxsizing`](#interp_boxsizing), [`interp_float`](#interp_float), [`interp_clear`](#interp_clear), [`interp_visibility`](#interp_visibility), [`interp_overflow`](#interp_overflow), [`interp_cursor`](#interp_cursor), [`interp_text_overflow`](#interp_text_overflow), [`interp_word_break`](#interp_word_break), [`interp_overflow_wrap`](#interp_overflow_wrap), [`interp_border_collapse`](#interp_border_collapse), [`number`](#number), [`interp_empty_cells`](#interp_empty_cells), [`interp_caption_side`](#interp_caption_side), [`interp_table_layout`](#interp_table_layout), [`interp_font_variant`](#interp_font_variant), [`interp_hyphens`](#interp_hyphens), [`interp_user_select`](#interp_user_select), [`interp_caret_color`](#interp_caret_color), [`interp_appearance`](#interp_appearance), [`interp_pointer_events`](#interp_pointer_events), [`interp_bg_repeat2`](#interp_bg_repeat2), [`layer`](#layer), [`expand_background_layer`](#expand_background_layer), [`expand_mask_geometry`](#expand_mask_geometry), [`emit_mask_image`](#emit_mask_image), [`interp_bg_size`](#interp_bg_size), [`interp_bg_clip`](#interp_bg_clip), [`interp_bg_origin`](#interp_bg_origin), [`interp_bg_attachment`](#interp_bg_attachment), [`interp_isolation`](#interp_isolation), [`interp_contain`](#interp_contain), [`interp_content_visibility`](#interp_content_visibility), [`interp_image_rendering`](#interp_image_rendering), [`interp_color_scheme`](#interp_color_scheme), [`interp_accent_color`](#interp_accent_color), [`interp_print_color_adjust`](#interp_print_color_adjust), [`interp_forced_color_adjust`](#interp_forced_color_adjust), [`interp_mix_blend_mode`](#interp_mix_blend_mode), [`interp_object_pos`](#interp_object_pos), [`interp_object_fit`](#interp_object_fit), [`interp_list_style_pos`](#interp_list_style_pos), [`interp_font_kerning`](#interp_font_kerning), [`interp_text_rendering`](#interp_text_rendering), [`interp_font_stretch`](#interp_font_stretch), [`interp_resize`](#interp_resize), [`interp_scroll_behavior`](#interp_scroll_behavior), [`interp_overscroll_behavior`](#interp_overscroll_behavior), [`interp_backface_visibility`](#interp_backface_visibility), [`interp_border_style`](#interp_border_style), [`sheet_viewport`](#sheet_viewport), [`interpret_decls`](#interpret_decls), [`csel_substr`](#csel_substr), [`cq_holds`](#cq_holds), [`collect_custom_props_scoped`](#collect_custom_props_scoped), [`parse_block`](#parse_block)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_c__number(["number"])
    n_src_css_c__interp_len(["interp_len"])
    n_src_css_c__parse_num(["parse_num"])
    n_src_css_c__layer(["layer"])
    n_src_css_c__interp_lp(["interp_lp"])
    n_src_css_c__expand_background_layer(["expand_background_layer"])
    n_src_css_c__interp_bg_repeat2(["interp_bg_repeat2"])
    n_src_css_c__next_ws_token(["next_ws_token"])
    n_src_css_c__expand_mask_geometry(["expand_mask_geometry"])
    n_src_css_c__emit_mask_image(["emit_mask_image"])
    n_src_css_c__css_wide_keyword(["css_wide_keyword"])
    n_src_css_c__interp_object_pos(["interp_object_pos"])
    n_src_css_c__parse_block(["parse_block"])
    n_src_css_c__interpret_decls(["interpret_decls"])
    n_include_css_select_h__csel_ci_eq["css_select.csel_ci_eq"]
    n_src_css_c__expand_bg_image(["expand_bg_image"])
    n_include_css_gradient_h__cg_expand_bg_image["css_gradient.cg_expand_bg_image"]
    n_src_css_c__expand_box4(["expand_box4"])
    n_include_css_box_h__cb_expand_box4["css_box.cb_expand_box4"]
    n_src_css_c__lp_can_be_nonneg(["lp_can_be_nonneg"])
    n_include_css_box_h__cb_lp_can_be_nonneg["css_box.cb_lp_can_be_nonneg"]
    n_include_css_box_h__cb_next_ws_token["css_box.cb_next_ws_token"]
    n_src_css_c__interp_opacity(["interp_opacity"])
    n_include_css_text_h__ct_interp_opacity["css_text.ct_interp_opacity"]
    n_src_css_c__interp_transition_property(["interp_transition_property"])
    n_include_css_text_h__ct_interp_transition_property["css_text.ct_interp_transition_property"]
    n_src_css_c__interp_position(["interp_position"])
    n_src_css_c__interp_boxsizing(["interp_boxsizing"])
    n_src_css_c__interp_float(["interp_float"])
    n_src_css_c__interp_clear(["interp_clear"])
    n_src_css_c__interp_visibility(["interp_visibility"])
    n_src_css_c__interp_overflow(["interp_overflow"])
    n_src_css_c__number --> n_src_css_c__interp_len
    n_src_css_c__number --> n_src_css_c__parse_num
    n_src_css_c__layer --> n_src_css_c__interp_lp
    n_src_css_c__expand_background_layer --> n_src_css_c__interp_bg_repeat2
    n_src_css_c__expand_background_layer --> n_src_css_c__next_ws_token
    n_src_css_c__expand_mask_geometry --> n_src_css_c__interp_bg_repeat2
    n_src_css_c__emit_mask_image --> n_src_css_c__css_wide_keyword
    n_src_css_c__emit_mask_image --> n_src_css_c__expand_background_layer
    n_src_css_c__interp_object_pos --> n_src_css_c__next_ws_token
    n_src_css_c__parse_block --> n_src_css_c__interpret_decls
    n_src_css_c__parse_block --> n_src_css_c__parse_num
    n_src_css_c__css_wide_keyword -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_c__expand_bg_image -.-> n_include_css_gradient_h__cg_expand_bg_image
    n_src_css_c__expand_box4 -.-> n_include_css_box_h__cb_expand_box4
    n_src_css_c__lp_can_be_nonneg -.-> n_include_css_box_h__cb_lp_can_be_nonneg
    n_src_css_c__next_ws_token -.-> n_include_css_box_h__cb_next_ws_token
    n_src_css_c__interp_opacity -.-> n_include_css_text_h__ct_interp_opacity
    n_src_css_c__interp_transition_property -.-> n_include_css_text_h__ct_interp_transition_property
    n_src_css_c__interp_position -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_c__interp_boxsizing -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_c__interp_float -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_c__interp_clear -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_c__interp_visibility -.-> n_include_css_select_h__csel_ci_eq
    n_src_css_c__interp_overflow -.-> n_include_css_select_h__csel_ci_eq
```

## Functions

<a id="parse_num"></a>

### `parse_num`

`function` | [src/css.c:18](../../src/css.c#L18)

```c
int parse_num(const char *s, double *out, const char **endp)
```

Parses a leading non-negative number (digits + optional fraction).

Returns 1 on success, setting *out and *endp to the first unconsumed char.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `out` | `double *` |  |  |
| `endp` | `char **` |  |  |

**Returns:** `int`

*Called by:* [`number`](#number), [`parse_block`](#parse_block)

---

<a id="interp_color"></a>

### `interp_color`

`function` | [src/css.c:33](../../src/css.c#L33)

```c
int interp_color(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="css_wide_keyword"></a>

### `css_wide_keyword`

`function` | [src/css.c:46](../../src/css.c#L46)

```c
int css_wide_keyword(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

*Called by:* [`emit_mask_image`](#emit_mask_image)

---

<a id="bg_alpha_of"></a>

### `bg_alpha_of`

`function` | [src/css.c:58](../../src/css.c#L58)

```c
int bg_alpha_of(const char *v)
```

Alpha (4th) component of the first rgba()/hsla() call inside v, as a percent 0..100; CSS_LEN_UNSET when there is none.

Accepts a bare 0..1 float or an N% form -- the same shapes css_color validates (it parses the channel and discards it; the color itself resolves there unchanged). A malformed alpha yields UNSET here AND an invalid color there, so the declaration still fails closed as a whole.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_bg"></a>

### `interp_bg`

`function` | [src/css.c:62](../../src/css.c#L62)

```c
int interp_bg(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="expand_bg_image"></a>

### `expand_bg_image`

`function` | [src/css.c:70](../../src/css.c#L70)

```c
int expand_bg_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `CSS_URL_MAX` | `char (*urltab)[ ]` |  |  |
| `nurl` | `size_t *` |  |  |
| `urlcap` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`cg_expand_bg_image`](include.css_gradient.h.md#cg_expand_bg_image)

---

<a id="expand_background"></a>

### `expand_background`

`function` | [src/css.c:75](../../src/css.c#L75)

```c
int expand_background(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `CSS_URL_MAX` | `char (*urltab)[ ]` |  |  |
| `nurl` | `size_t *` |  |  |
| `urlcap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="emit_len"></a>

### `emit_len`

`function` | [src/css.c:80](../../src/css.c#L80)

```c
int emit_len(css_decl *dst, int cap, int slot, const char *val, int allow_auto, int allow_neg)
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

<a id="expand_box4"></a>

### `expand_box4`

`function` | [src/css.c:85](../../src/css.c#L85)

```c
int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg, css_decl *dst, int cap)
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

*Calls:* [`cb_expand_box4`](include.css_box.h.md#cb_expand_box4)

---

<a id="expand_box2"></a>

### `expand_box2`

`function` | [src/css.c:90](../../src/css.c#L90)

```c
int expand_box2(const char *val, int slot_start, int slot_end, int allow_auto, int allow_neg, css_decl *dst, int cap)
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

<a id="interp_len"></a>

### `interp_len`

`function` | [src/css.c:95](../../src/css.c#L95)

```c
int interp_len(const char *v, int allow_auto, int *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `allow_auto` | `int` |  |  |
| `out` | `int *` |  |  |

**Returns:** `int`

*Called by:* [`number`](#number)

---

<a id="interp_lp"></a>

### `interp_lp`

`function` | [src/css.c:99](../../src/css.c#L99)

```c
int interp_lp(const char *v, int allow_auto, int allow_pct, int *out_px, int *out_pm)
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

*Called by:* [`layer`](#layer)

---

<a id="lp_can_be_nonneg"></a>

### `lp_can_be_nonneg`

`function` | [src/css.c:104](../../src/css.c#L104)

```c
int lp_can_be_nonneg(int px_val, int pct_pm)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `px_val` | `int` |  |  |
| `pct_pm` | `int` |  |  |

**Returns:** `int`

*Calls:* [`cb_lp_can_be_nonneg`](include.css_box.h.md#cb_lp_can_be_nonneg)

---

<a id="next_ws_token"></a>

### `next_ws_token`

`function` | [src/css.c:108](../../src/css.c#L108)

```c
int next_ws_token(const char **p, char *tok, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `char **` |  |  |
| `tok` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`cb_next_ws_token`](include.css_box.h.md#cb_next_ws_token)

*Called by:* [`expand_background_layer`](#expand_background_layer), [`interp_object_pos`](#interp_object_pos)

---

<a id="interp_align"></a>

### `interp_align`

`function` | [src/css.c:112](../../src/css.c#L112)

```c
int interp_align(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_fontsize_ex"></a>

### `interp_fontsize_ex`

`function` | [src/css.c:116](../../src/css.c#L116)

```c
int interp_fontsize_ex(const char *v, int *abs_out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `abs_out` | `int *` |  |  |

**Returns:** `int`

---

<a id="anim_iters"></a>

### `anim_iters`

`function` | [src/css.c:119](../../src/css.c#L119)

```c
int anim_iters(double d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `double` |  |  |

**Returns:** `int`

---

<a id="interp_lineheight"></a>

### `interp_lineheight`

`function` | [src/css.c:125](../../src/css.c#L125)

```c
int interp_lineheight(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_weight"></a>

### `interp_weight`

`function` | [src/css.c:129](../../src/css.c#L129)

```c
int interp_weight(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_style"></a>

### `interp_style`

`function` | [src/css.c:133](../../src/css.c#L133)

```c
int interp_style(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_textdeco"></a>

### `interp_textdeco`

`function` | [src/css.c:137](../../src/css.c#L137)

```c
int interp_textdeco(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_display"></a>

### `interp_display`

`function` | [src/css.c:141](../../src/css.c#L141)

```c
int interp_display(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_gap"></a>

### `interp_gap`

`function` | [src/css.c:145](../../src/css.c#L145)

```c
int interp_gap(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_justify"></a>

### `interp_justify`

`function` | [src/css.c:149](../../src/css.c#L149)

```c
int interp_justify(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="expand_grid_template_cols"></a>

### `expand_grid_template_cols`

`function` | [src/css.c:153](../../src/css.c#L153)

```c
int expand_grid_template_cols(const char *val, css_decl *dst, int cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="interp_fontfamily"></a>

### `interp_fontfamily`

`function` | [src/css.c:159](../../src/css.c#L159)

```c
int interp_fontfamily(const char *v)
```

Text-presentation family lives in css_text.c (single owner).

Wrappers keep call sites stable. See spec/css_text.md.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_texttransform"></a>

### `interp_texttransform`

`function` | [src/css.c:160](../../src/css.c#L160)

```c
int interp_texttransform(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_opacity"></a>

### `interp_opacity`

`function` | [src/css.c:161](../../src/css.c#L161)

```c
int interp_opacity(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`ct_interp_opacity`](include.css_text.h.md#ct_interp_opacity)

---

<a id="expand_valign"></a>

### `expand_valign`

`function` | [src/css.c:162](../../src/css.c#L162)

```c
int expand_valign(const char *val, css_decl *dst, int cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="interp_transition_property"></a>

### `interp_transition_property`

`function` | [src/css.c:163](../../src/css.c#L163)

```c
int interp_transition_property(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`ct_interp_transition_property`](include.css_text.h.md#ct_interp_transition_property)

---

<a id="interp_whitespace"></a>

### `interp_whitespace`

`function` | [src/css.c:164](../../src/css.c#L164)

```c
int interp_whitespace(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_tabsize"></a>

### `interp_tabsize`

`function` | [src/css.c:165](../../src/css.c#L165)

```c
int interp_tabsize(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_textdeco_style"></a>

### `interp_textdeco_style`

`function` | [src/css.c:166](../../src/css.c#L166)

```c
int interp_textdeco_style(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_textdeco_thickness"></a>

### `interp_textdeco_thickness`

`function` | [src/css.c:167](../../src/css.c#L167)

```c
int interp_textdeco_thickness(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_aspect_ratio"></a>

### `interp_aspect_ratio`

`function` | [src/css.c:168](../../src/css.c#L168)

```c
int interp_aspect_ratio(const char *v, int *num, int *den)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `num` | `int *` |  |  |
| `den` | `int *` |  |  |

**Returns:** `int`

---

<a id="interp_direction"></a>

### `interp_direction`

`function` | [src/css.c:169](../../src/css.c#L169)

```c
int interp_direction(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_liststyle"></a>

### `interp_liststyle`

`function` | [src/css.c:170](../../src/css.c#L170)

```c
int interp_liststyle(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="emit_spacing"></a>

### `emit_spacing`

`function` | [src/css.c:171](../../src/css.c#L171)

```c
int emit_spacing(css_decl *dst, int cap, int slot, const char *val)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `slot` | `int` |  |  |
| `val` | `char *` |  |  |

**Returns:** `int`

---

<a id="expand_shadow"></a>

### `expand_shadow`

`function` | [src/css.c:172](../../src/css.c#L172)

```c
int expand_shadow(const char *val, css_decl *dst, int cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="interp_position"></a>

### `interp_position`

`function` | [src/css.c:176](../../src/css.c#L176)

```c
int interp_position(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_boxsizing"></a>

### `interp_boxsizing`

`function` | [src/css.c:185](../../src/css.c#L185)

```c
int interp_boxsizing(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_float"></a>

### `interp_float`

`function` | [src/css.c:191](../../src/css.c#L191)

```c
int interp_float(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_clear"></a>

### `interp_clear`

`function` | [src/css.c:198](../../src/css.c#L198)

```c
int interp_clear(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_visibility"></a>

### `interp_visibility`

`function` | [src/css.c:208](../../src/css.c#L208)

```c
int interp_visibility(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_overflow"></a>

### `interp_overflow`

`function` | [src/css.c:215](../../src/css.c#L215)

```c
int interp_overflow(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_cursor"></a>

### `interp_cursor`

`function` | [src/css.c:247](../../src/css.c#L247)

```c
int interp_cursor(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_text_overflow"></a>

### `interp_text_overflow`

`function` | [src/css.c:279](../../src/css.c#L279)

```c
int interp_text_overflow(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_word_break"></a>

### `interp_word_break`

`function` | [src/css.c:285](../../src/css.c#L285)

```c
int interp_word_break(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_overflow_wrap"></a>

### `interp_overflow_wrap`

`function` | [src/css.c:293](../../src/css.c#L293)

```c
int interp_overflow_wrap(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_border_collapse"></a>

### `interp_border_collapse`

`function` | [src/css.c:301](../../src/css.c#L301)

```c
int interp_border_collapse(const char *v)
```

border-collapse: collapse/separate. -1 if unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="number"></a>

### `number`

`function` | [src/css.c:310](../../src/css.c#L310)

```c
* number (no unit) as px (common in shorthand context like "10 5"). */ int interp_border_spacing(...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `unit` | `no` |  |  |

**Returns:** `*`

*Calls:* [`interp_len`](#interp_len), [`parse_num`](#parse_num), [`interp_border_spacing`](src.css_internal.h.md#interp_border_spacing)

---

<a id="interp_empty_cells"></a>

### `interp_empty_cells`

`function` | [src/css.c:335](../../src/css.c#L335)

```c
int interp_empty_cells(const char *v)
```

empty-cells: show/hide. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_caption_side"></a>

### `interp_caption_side`

`function` | [src/css.c:342](../../src/css.c#L342)

```c
int interp_caption_side(const char *v)
```

caption-side: top/bottom. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_table_layout"></a>

### `interp_table_layout`

`function` | [src/css.c:349](../../src/css.c#L349)

```c
int interp_table_layout(const char *v)
```

table-layout: auto/fixed. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_font_variant"></a>

### `interp_font_variant`

`function` | [src/css.c:356](../../src/css.c#L356)

```c
int interp_font_variant(const char *v)
```

font-variant (subset: only small-caps). normal/small-caps. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_hyphens"></a>

### `interp_hyphens`

`function` | [src/css.c:364](../../src/css.c#L364)

```c
int interp_hyphens(const char *v)
```

hyphens: none/manual/auto. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_user_select"></a>

### `interp_user_select`

`function` | [src/css.c:372](../../src/css.c#L372)

```c
int interp_user_select(const char *v)
```

user-select: none/text/all/auto. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_caret_color"></a>

### `interp_caret_color`

`function` | [src/css.c:381](../../src/css.c#L381)

```c
int interp_caret_color(const char *v)
```

caret-color: auto -> CSS_LEN_AUTO sentinel; color -> 0xRRGGBB; -1 unset.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_appearance"></a>

### `interp_appearance`

`function` | [src/css.c:393](../../src/css.c#L393)

```c
int interp_appearance(const char *v)
```

appearance (CSS Basic UI 4 section 6.1).

Beyond auto/none the property takes the "compat" keywords (button, textfield, checkbox, ...), every one of which names a NATIVE control look. This engine draws one chrome per control type from the element's own tag, so every compat keyword means the same thing it does: keep the native appearance. They resolve to AUTO rather than being dropped, because the declaration's real job on a page is to compete for the slot against a `none` that would strip the chrome.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_pointer_events"></a>

### `interp_pointer_events`

`function` | [src/css.c:411](../../src/css.c#L411)

```c
int interp_pointer_events(const char *v)
```

pointer-events.

Beyond auto/none the property takes the SVG hit-testing keywords (visiblePainted, fill, stroke, all, ...), which differ only in WHICH part of an SVG shape is a hit target. This engine hit-tests a box, not a shape, so every one of them means "this element is a target" -- the same answer as `auto`. Only `none` is a different answer, and it is the one pages actually rely on.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_bg_repeat2"></a>

### `interp_bg_repeat2`

`function` | [src/css.c:434](../../src/css.c#L434)

```c
int interp_bg_repeat2(const char *v)
```

Two-value background-repeat (CSS Backgrounds 3 3.4): `repeat no-repeat` is repeat-x, `no-repeat repeat` is repeat-y, a matching pair is the one keyword.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`cb_next_ws_token`](include.css_box.h.md#cb_next_ws_token)

*Called by:* [`expand_background_layer`](#expand_background_layer), [`expand_mask_geometry`](#expand_mask_geometry)

---

<a id="layer"></a>

### `layer`

`function` | [src/css.c:455](../../src/css.c#L455)

```c
* first layer (the one painted) -- so `background: url(x) no-repeat` stops tiling * and a later ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `painted` | `the one` |  |  |

**Returns:** `* first`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`interp_lp`](#interp_lp)

---

<a id="expand_background_layer"></a>

### `expand_background_layer`

`function` | [src/css.c:464](../../src/css.c#L464)

```c
int expand_background_layer(const char *val, css_decl *dst, int cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`interp_bg_repeat2`](#interp_bg_repeat2), [`next_ws_token`](#next_ws_token), [`expand_bg_position`](src.css_internal.h.md#expand_bg_position), [`expand_bg_size`](src.css_internal.h.md#expand_bg_size), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`emit_mask_image`](#emit_mask_image)

---

<a id="expand_mask_geometry"></a>

### `expand_mask_geometry`

`function` | [src/css.c:557](../../src/css.c#L557)

```c
int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prop` | `char *` |  |  |
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Calls:* [`interp_bg_repeat2`](#interp_bg_repeat2), [`expand_bg_position`](src.css_internal.h.md#expand_bg_position), [`expand_bg_size`](src.css_internal.h.md#expand_bg_size), [`first_comma_item`](src.css_internal.h.md#first_comma_item)

---

<a id="emit_mask_image"></a>

### `emit_mask_image`

`function` | [src/css.c:576](../../src/css.c#L576)

```c
int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap)
```

mask / mask-image with a url(): the URL into the image pool (gated downstream like a background-image; a data: SVG is decoded by the worker, spec/svg_raster.md) and, for the shorthand, the layer's repeat/position/size.

The longhand leaves the geometry to its own properties.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prop` | `char *` |  |  |
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `CSS_URL_MAX` | `char (*urltab)[ ]` |  |  |
| `nurl` | `size_t *` |  |  |
| `urlcap` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`css_wide_keyword`](#css_wide_keyword), [`expand_background_layer`](#expand_background_layer), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="interp_bg_size"></a>

### `interp_bg_size`

`function` | [src/css.c:595](../../src/css.c#L595)

```c
int interp_bg_size(const char *v)
```

background-size: auto/cover/contain. -1 unknown (lengths dropped).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_bg_clip"></a>

### `interp_bg_clip`

`function` | [src/css.c:602](../../src/css.c#L602)

```c
int interp_bg_clip(const char *v)
```

background-clip: border-box/padding-box/content-box/text. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_bg_origin"></a>

### `interp_bg_origin`

`function` | [src/css.c:610](../../src/css.c#L610)

```c
int interp_bg_origin(const char *v)
```

background-origin: padding-box/border-box/content-box. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_bg_attachment"></a>

### `interp_bg_attachment`

`function` | [src/css.c:617](../../src/css.c#L617)

```c
int interp_bg_attachment(const char *v)
```

background-attachment: scroll/fixed/local. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_isolation"></a>

### `interp_isolation`

`function` | [src/css.c:624](../../src/css.c#L624)

```c
int interp_isolation(const char *v)
```

isolation: auto/isolate. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_contain"></a>

### `interp_contain`

`function` | [src/css.c:630](../../src/css.c#L630)

```c
int interp_contain(const char *v)
```

contain: none/strict/content / space-separated size layout style paint.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_content_visibility"></a>

### `interp_content_visibility`

`function` | [src/css.c:651](../../src/css.c#L651)

```c
int interp_content_visibility(const char *v)
```

content-visibility: visible/auto/hidden. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_image_rendering"></a>

### `interp_image_rendering`

`function` | [src/css.c:658](../../src/css.c#L658)

```c
int interp_image_rendering(const char *v)
```

image-rendering: auto/pixelated/crisp-edges. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_color_scheme"></a>

### `interp_color_scheme`

`function` | [src/css.c:666](../../src/css.c#L666)

```c
int interp_color_scheme(const char *v)
```

color-scheme: normal, or a list naming light, dark or both (Color Adjust 1 2.2); [`only`](src.freedom.c.md#only) and unknown schemes add nothing. -1 when the list names neither.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`csel_span_eq`](include.css_select.h.md#csel_span_eq)

---

<a id="interp_accent_color"></a>

### `interp_accent_color`

`function` | [src/css.c:679](../../src/css.c#L679)

```c
int interp_accent_color(const char *v)
```

accent-color: auto -> CSS_LEN_AUTO; color -> 0xRRGGBB; -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_print_color_adjust"></a>

### `interp_print_color_adjust`

`function` | [src/css.c:684](../../src/css.c#L684)

```c
int interp_print_color_adjust(const char *v)
```

print-color-adjust: economy/exact. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_forced_color_adjust"></a>

### `interp_forced_color_adjust`

`function` | [src/css.c:690](../../src/css.c#L690)

```c
int interp_forced_color_adjust(const char *v)
```

forced-color-adjust: auto/none. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_mix_blend_mode"></a>

### `interp_mix_blend_mode`

`function` | [src/css.c:697](../../src/css.c#L697)

```c
int interp_mix_blend_mode(const char *v)
```

mix-blend-mode: normal/multiply/screen/… -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_object_pos"></a>

### `interp_object_pos`

`function` | [src/css.c:720](../../src/css.c#L720)

```c
int interp_object_pos(const char *v)
```

object-position: <position> restricted to keywords and percentages (a length would need the free space at paint time, so it fails closed).

Returns a CSS_OBJPOS_PACK value or -1. One value sets one axis and centres the other; with two, a vertical keyword first (or a horizontal one second) swaps the axes.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`CSS_OBJPOS_PACK`](include.css.h.md#css_objpos_pack), [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq), [`next_ws_token`](#next_ws_token), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="interp_object_fit"></a>

### `interp_object_fit`

`function` | [src/css.c:762](../../src/css.c#L762)

```c
int interp_object_fit(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_list_style_pos"></a>

### `interp_list_style_pos`

`function` | [src/css.c:771](../../src/css.c#L771)

```c
int interp_list_style_pos(const char *v)
```

list-style-position: inside/outside. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_font_kerning"></a>

### `interp_font_kerning`

`function` | [src/css.c:777](../../src/css.c#L777)

```c
int interp_font_kerning(const char *v)
```

font-kerning: auto/normal/none. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_text_rendering"></a>

### `interp_text_rendering`

`function` | [src/css.c:784](../../src/css.c#L784)

```c
int interp_text_rendering(const char *v)
```

text-rendering: auto/optimizeSpeed/optimizeLegibility/geometricPrecision. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_font_stretch"></a>

### `interp_font_stretch`

`function` | [src/css.c:792](../../src/css.c#L792)

```c
int interp_font_stretch(const char *v)
```

font-stretch: normal/condensed/expanded/etc. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_resize"></a>

### `interp_resize`

`function` | [src/css.c:805](../../src/css.c#L805)

```c
int interp_resize(const char *v)
```

resize: none/both/horizontal/vertical. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_scroll_behavior"></a>

### `interp_scroll_behavior`

`function` | [src/css.c:813](../../src/css.c#L813)

```c
int interp_scroll_behavior(const char *v)
```

scroll-behavior: auto/smooth. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_overscroll_behavior"></a>

### `interp_overscroll_behavior`

`function` | [src/css.c:835](../../src/css.c#L835)

```c
int interp_overscroll_behavior(const char *v)
```

overscroll-behavior: auto/contain/none. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_backface_visibility"></a>

### `interp_backface_visibility`

`function` | [src/css.c:842](../../src/css.c#L842)

```c
int interp_backface_visibility(const char *v)
```

backface-visibility: visible/hidden. -1 unknown.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="interp_border_style"></a>

### `interp_border_style`

`function` | [src/css.c:865](../../src/css.c#L865)

```c
int interp_border_style(const char *v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`csel_ci_eq`](include.css_select.h.md#csel_ci_eq)

---

<a id="sheet_viewport"></a>

### `sheet_viewport`

`function` | [src/css.c:1014](../../src/css.c#L1014)

```c
void sheet_viewport(const css_sheet *sheet, double *w, double *h)
```

The viewport the sheet was parsed for, in px (the normalized one without a sheet).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `w` | `double *` |  |  |
| `h` | `double *` |  |  |

> **Inherited:** Documentation from [`sheet_viewport`](#sheet_viewport) (src/css_internal.h:495).

---

<a id="interpret_decls"></a>

### `interpret_decls`

`function` | [src/css.c:1025](../../src/css.c#L1025)

```c
size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap, const cvr_scope *vs, css_sheet *rawsh, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap, css_drop_log *log)
```

Splits a ';'-separated declaration block into dst (up to cap).

Returns count. tab/ntab is the custom-property table var() resolves against (NULL/0 when none, e.g. an inline style resolved against a NULL sheet). urltab/nurl/urlcap is the background-image url() pool (see P_BG_IMAGE_URL).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `size_t` |  |  |
| `vs` | `cvr_scope *` |  |  |
| `rawsh` | `css_sheet *` |  |  |
| `CSS_URL_MAX` | `char (*urltab)[ ]` |  |  |
| `nurl` | `size_t *` |  |  |
| `urlcap` | `size_t` |  |  |
| `CSS_URL_MAX` | `char (*contenttab)[ ]` |  |  |
| `ncontent` | `size_t *` |  |  |
| `contentcap` | `size_t` |  |  |
| `log` | `css_drop_log *` |  |  |

**Returns:** `size_t`

*Called by:* [`parse_block`](#parse_block)

---

<a id="csel_substr"></a>

### `csel_substr`

`function` | [src/css.c:1320](../../src/css.c#L1320)

```c
return known && csel_substr(val, "var(", 1);
```

Substring test (used both to drop any value carrying url() — always ci — and by the attribute `*=` operator).

A non-empty needle only; an empty one never matches.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `var` |  |  |  |
| `1);` |  |  |  |

**Returns:** `return known &&`

> **Inherited:** Documentation from [`csel_substr`](#csel_substr) (include/css_select.h:347).

*Calls:* [`var`](src.css_internal.h.md#var)

---

<a id="cq_holds"></a>

### `cq_holds`

`function` | [src/css.c:1407](../../src/css.c#L1407)

```c
int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope)
```

Every @container condition from id outward holds for an element whose ancestor containers are [`scope`](src.import_map.c.md#scope).

A parent id is always smaller than its child's, so the walk terminates.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `id` | `int` |  |  |
| `scope` | `cmq_container *` |  |  |

**Returns:** `int`

*Calls:* [`cmq_container_holds`](src.css_mq.c.md#cmq_container_holds)

---

<a id="collect_custom_props_scoped"></a>

### `collect_custom_props_scoped`

`function` | [src/css.c:1460](../../src/css.c#L1460)

```c
void collect_custom_props_scoped(const char *s, size_t start, size_t end, const css_media *m, const char *root_scope, cvr_table *tab, cvr_table *initial, int depth)
```

Structure-aware custom-property collection (see the block comment above cvr_collect_decls): walks s[start,end) with the same @media gating as parse_block (a non-matching block — e.g. a dark palette in a light render — is skipped whole; other @-rules are opaque) and folds `--name: value` declarations into tab only from rules with a root-scoped selector (selector_is_root_scoped against root_scope).

Runs BEFORE parse_block so every rule's var() references resolve against the complete applicable table regardless of document order.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `m` | `css_media *` |  |  |
| `root_scope` | `char *` |  |  |
| `tab` | `cvr_table *` |  |  |
| `initial` | `cvr_table *` |  |  |
| `depth` | `int` |  |  |

*Calls:* [`has_double_dash`](src.css_internal.h.md#has_double_dash), [`sel_list_comma`](src.css_internal.h.md#sel_list_comma), [`selector_is_root_scoped`](src.css_internal.h.md#selector_is_root_scoped), [`selector_matches_root`](src.css_internal.h.md#selector_matches_root)

---

<a id="parse_block"></a>

### `parse_block`

`function` | [src/css.c:1542](../../src/css.c#L1542)

```c
void parse_block(css_sheet *sh, const char *s, size_t start, size_t end, const css_media *media, int depth, css_drop_log *log)
```

Parses rules in s[start,end).

A matched @media block is descended into (bounded depth); @import/@font-face/other @-rules and a non-matching @media are skipped.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sh` | `css_sheet *` |  |  |
| `s` | `char *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `media` | `css_media *` |  |  |
| `depth` | `int` |  |  |
| `log` | `css_drop_log *` |  |  |

*Calls:* [`csel_ident_ch`](include.css_select.h.md#csel_ident_ch), [`csel_lower_ch`](include.css_select.h.md#csel_lower_ch), [`interpret_decls`](#interpret_decls), [`parse_num`](#parse_num), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
