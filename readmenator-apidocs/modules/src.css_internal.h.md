# `src/css_internal.h`

> Source: [src/css_internal.h:1](../../src/css_internal.h#L1) | language `h` | coverage 15.0% | [API index](../index.md)

## Contents

- **Structs:** [`css_rule`](#css_rule), [`css_sheet`](#css_sheet), [`len_rebase_ctx`](#len_rebase_ctx), [`css_match`](#css_match), [`css_cand`](#css_cand)
- **Functions:** [`emit`](#emit), [`var`](#var), [`css_decl`](#css_decl), [`through`](#through), [`parse_num`](#parse_num), [`interp_color`](#interp_color), [`color_ok`](#color_ok), [`css_wide_keyword`](#css_wide_keyword), [`bg_alpha_of`](#bg_alpha_of), [`interp_bg`](#interp_bg), [`expand_bg_image`](#expand_bg_image), [`expand_background`](#expand_background), [`emit_len`](#emit_len), [`expand_box4`](#expand_box4), [`expand_box2`](#expand_box2), [`interp_len`](#interp_len), [`interp_lp`](#interp_lp), [`lp_can_be_nonneg`](#lp_can_be_nonneg), [`next_ws_token`](#next_ws_token), [`interp_align`](#interp_align), [`interp_fontsize_ex`](#interp_fontsize_ex), [`interp_lineheight`](#interp_lineheight), [`interp_weight`](#interp_weight), [`interp_style`](#interp_style), [`interp_textdeco`](#interp_textdeco), [`interp_display`](#interp_display), [`interp_gap`](#interp_gap), [`interp_justify`](#interp_justify), [`expand_grid_template_cols`](#expand_grid_template_cols), [`interp_fontfamily`](#interp_fontfamily), [`interp_texttransform`](#interp_texttransform), [`interp_opacity`](#interp_opacity), [`expand_valign`](#expand_valign), [`interp_whitespace`](#interp_whitespace), [`interp_tabsize`](#interp_tabsize), [`interp_textdeco_style`](#interp_textdeco_style), [`interp_textdeco_thickness`](#interp_textdeco_thickness), [`interp_aspect_ratio`](#interp_aspect_ratio), [`interp_direction`](#interp_direction), [`interp_liststyle`](#interp_liststyle), [`emit_spacing`](#emit_spacing), [`expand_shadow`](#expand_shadow), [`interp_position`](#interp_position), [`interp_boxsizing`](#interp_boxsizing), [`interp_float`](#interp_float), [`interp_clear`](#interp_clear), [`interp_visibility`](#interp_visibility), [`interp_overflow`](#interp_overflow), [`expand_overflow`](#expand_overflow), [`interp_cursor`](#interp_cursor), [`interp_text_overflow`](#interp_text_overflow), [`interp_word_break`](#interp_word_break), [`interp_overflow_wrap`](#interp_overflow_wrap), [`interp_border_collapse`](#interp_border_collapse), [`interp_border_spacing`](#interp_border_spacing), [`interp_empty_cells`](#interp_empty_cells), [`interp_caption_side`](#interp_caption_side), [`interp_table_layout`](#interp_table_layout), [`interp_font_variant`](#interp_font_variant), [`interp_hyphens`](#interp_hyphens), [`interp_user_select`](#interp_user_select), [`interp_caret_color`](#interp_caret_color), [`interp_appearance`](#interp_appearance), [`interp_pointer_events`](#interp_pointer_events), [`interp_bg_repeat2`](#interp_bg_repeat2), [`expand_background_layer`](#expand_background_layer), [`expand_mask_geometry`](#expand_mask_geometry), [`emit_mask_image`](#emit_mask_image), [`interp_bg_size`](#interp_bg_size), [`interp_bg_clip`](#interp_bg_clip), [`interp_bg_origin`](#interp_bg_origin), [`interp_bg_attachment`](#interp_bg_attachment), [`interp_isolation`](#interp_isolation), [`interp_contain`](#interp_contain), [`interp_content_visibility`](#interp_content_visibility), [`interp_image_rendering`](#interp_image_rendering), [`interp_accent_color`](#interp_accent_color), [`interp_print_color_adjust`](#interp_print_color_adjust), [`interp_forced_color_adjust`](#interp_forced_color_adjust), [`interp_mix_blend_mode`](#interp_mix_blend_mode), [`interp_object_pos`](#interp_object_pos), [`interp_object_fit`](#interp_object_fit), [`interp_list_style_pos`](#interp_list_style_pos), [`interp_font_kerning`](#interp_font_kerning), [`interp_text_rendering`](#interp_text_rendering), [`interp_font_stretch`](#interp_font_stretch), [`interp_resize`](#interp_resize), [`interp_scroll_behavior`](#interp_scroll_behavior), [`interp_touch_action`](#interp_touch_action), [`interp_overscroll_behavior`](#interp_overscroll_behavior), [`interp_backface_visibility`](#interp_backface_visibility), [`interp_int`](#interp_int), [`interp_border_style`](#interp_border_style), [`interp_bwidth1`](#interp_bwidth1), [`expand_border_radius`](#expand_border_radius), [`emit_radius_corner`](#emit_radius_corner), [`interp_bw_tok`](#interp_bw_tok), [`interp_bs_tok`](#interp_bs_tok), [`interp_border_color`](#interp_border_color), [`interp_bc_tok`](#interp_bc_tok), [`expand_quad`](#expand_quad), [`expand_border_shorthand`](#expand_border_shorthand), [`interp_outline_style`](#interp_outline_style), [`expand_outline`](#expand_outline), [`interp_column_count`](#interp_column_count), [`interp_column_width`](#interp_column_width), [`expand_columns`](#expand_columns), [`expand_flex_flow`](#expand_flex_flow), [`expand_column_rule`](#expand_column_rule), [`first_comma_item`](#first_comma_item), [`comma_item_len`](#comma_item_len), [`css_layer_slot`](#css_layer_slot), [`css_remap_layer`](#css_remap_layer), [`cbl_geometry`](#cbl_geometry), [`cbl_image`](#cbl_image), [`cbl_second_of_shorthand`](#cbl_second_of_shorthand), [`expand_filter`](#expand_filter), [`expand_backdrop_filter`](#expand_backdrop_filter), [`expand_bg_position`](#expand_bg_position), [`expand_bg_size`](#expand_bg_size), [`expand_counter_decls`](#expand_counter_decls), [`expand_content`](#expand_content), [`expand_grid_areas`](#expand_grid_areas), [`expand_grid_line`](#expand_grid_line), [`expand_grid_area`](#expand_grid_area), [`expand_grid_names`](#expand_grid_names), [`expand_grid_template`](#expand_grid_template), [`expand_box_shadow`](#expand_box_shadow), [`interp_flex_factor`](#interp_flex_factor), [`interp_flex_basis`](#interp_flex_basis), [`expand_flex`](#expand_flex), [`interp_align_kw`](#interp_align_kw), [`interp_flex_direction`](#interp_flex_direction), [`interp_box_orient`](#interp_box_orient), [`interp_flex_pack`](#interp_flex_pack), [`interp_flex_line_pack`](#interp_flex_line_pack), [`interp_flex_wrap`](#interp_flex_wrap), [`interp_grid_flow`](#interp_grid_flow), [`copy_trim`](#copy_trim), [`strip_important`](#strip_important), [`has_double_dash`](#has_double_dash), [`selector_matches_root`](#selector_matches_root), [`selector_is_root_scoped`](#selector_is_root_scoped), [`expand_transform`](#expand_transform), [`expand_individual_transform`](#expand_individual_transform), [`fold_individual_transforms`](#fold_individual_transforms), [`expand_transform_functions`](#expand_transform_functions), [`tr_mul`](#tr_mul), [`tr_decompose`](#tr_decompose), [`expand_transform_origin`](#expand_transform_origin), [`expand_gap`](#expand_gap), [`expand_place`](#expand_place), [`expand_clip`](#expand_clip), [`expand_clip_path`](#expand_clip_path), [`font_list_alias`](#font_list_alias), [`expand_fontfamily`](#expand_fontfamily), [`expand_font`](#expand_font), [`css_fold_numbers`](#css_fold_numbers), [`interpret_prop`](#interpret_prop), [`drop_record`](#drop_record), [`raw_add`](#raw_add), [`interpret_decls`](#interpret_decls), [`sel_list_comma`](#sel_list_comma), [`cq_holds`](#cq_holds), [`collect_custom_props_scoped`](#collect_custom_props_scoped), [`parse_block`](#parse_block), [`css_media_height`](#css_media_height), [`strip_comments`](#strip_comments), [`len_rebase`](#len_rebase), [`apply_decl`](#apply_decl), [`computed_font_size`](#computed_font_size), [`sheet_viewport`](#sheet_viewport), [`css_motion_list`](#css_motion_list), [`expand_motion`](#expand_motion), [`css_parse_keyframes`](#css_parse_keyframes)
- **Macros:** [`CSS_INIT_SELS`](#css_init_sels), [`CSS_INIT_DECLS`](#css_init_decls), [`CSS_DECL_SLOTS_MIN`](#css_decl_slots_min), [`CSS_INIT_RULES`](#css_init_rules), [`CSS_INLINE_DECLS`](#css_inline_decls), [`P_META_CUSTOM`](#p_meta_custom), [`P_META_VARSRC`](#p_meta_varsrc), [`P_META_CQSRC`](#p_meta_cqsrc), [`CSS_MAX_RAW`](#css_max_raw), [`CSS_WIDE_RESET`](#css_wide_reset), [`AUTO_REJECT`](#auto_reject), [`AUTO_VALUE`](#auto_value), [`AUTO_RESET`](#auto_reset), [`AUTO_RESET_NONE`](#auto_reset_none), [`CSS_ANIM_ITERS_FINITE_MAX`](#css_anim_iters_finite_max), [`CSS_ATTR_MARK`](#css_attr_mark), [`CSS_ATTR_SEP`](#css_attr_sep), [`CSS_MAX_CQ`](#css_max_cq), [`CSS_CQ_TEXT_MAX`](#css_cq_text_max), [`CSS_MEDIA_MAX_DEPTH`](#css_media_max_depth), [`CSS_VAR_POOL`](#css_var_pool)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class css_rule
    <<struct>> css_rule
    class css_sheet
    <<struct>> css_sheet
    css_sheet : CSS_MAX_FONT_FACES()
    class css_sheet_css_cq
    <<struct>> css_sheet_css_cq
    class len_rebase_ctx
    <<struct>> len_rebase_ctx
    class len_rebase_ctx_rem_px
    <<type_alias>> len_rebase_ctx_rem_px
    class css_match
    <<struct>> css_match
    class css_cand
    <<struct>> css_cand
    class css_cand_idx
    <<type_alias>> css_cand_idx
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_internal_h__CSS_MEDIA_MAX_DEPTH(["CSS_MEDIA_MAX_DEPTH"])
    n_include_css_length_h__cl_lp_px["css_length.cl_lp.px"]
    n_src_css_internal_h__CSS_MEDIA_MAX_DEPTH -.-> n_include_css_length_h__cl_lp_px
```

## Structs

<a id="css_rule"></a>

### `css_rule`

`struct` | [src/css_internal.h:106](../../src/css_internal.h#L106)

```c
typedef struct { size_t start, count; } css_rule;
```

---

<a id="css_sheet"></a>

### `css_sheet`

`struct` | [src/css_internal.h:108](../../src/css_internal.h#L108)

```c
struct css_sheet
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`css_cq`](#css_sheet-css_cq) | struct | @container conditions (spec/css_mq.md): a rule inside one is kept and gated per element. cq[k].text is the prelude, parent the 1-based enclosing condition (0 =... |
| [`CSS_MAX_FONT_FACES`](#css_sheet-css_max_font_faces) | macro | @font-face declarations (v1: font-family name + src URL). |

<a id="css_sheet-css_cq"></a>

#### `css_sheet.css_cq`

`struct` | [src/css_internal.h:145](../../src/css_internal.h#L145)

```c
struct css_cq { char *text; int parent; int max_w; } *cq;
```

@container conditions (spec/css_mq.md): a rule inside one is kept and gated per element. cq[k].text is the prelude, parent the 1-based enclosing condition (0 = none), max_w the render width its layout-free bound is taken against. cur_cq is the condition the parser is inside.

Owned; emptied by sheet_rewind.

<a id="css_sheet-css_max_font_faces"></a>

#### `css_sheet.CSS_MAX_FONT_FACES`

`macro` | [src/css_internal.h:161](../../src/css_internal.h#L161)

```c
#define CSS_MAX_FONT_FACES
```

@font-face declarations (v1: font-family name + src URL).

No I/O, no network — the caller resolves and downloads the URL against the page origin, same as background-image. url() is the only source format that is not discarded (other formats like local() are ignored). The family registers even with an empty src_url (data: URLs overflow the capture cap): element matching is by family hash, and only the trusted parent ever resolves a src (spec/webfont.md b3b).

---

<a id="len_rebase_ctx"></a>

### `len_rebase_ctx`

`struct` | [src/css_internal.h:243](../../src/css_internal.h#L243)

```c
typedef struct len_rebase_ctx
```

Unit scales for len_rebase; a scale <= 0 leaves that unit family untouched.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`rem_px`](#len_rebase_ctx-rem_px) | type_alias | Unit scales for len_rebase; a scale <= 0 leaves that unit family untouched. |

<a id="len_rebase_ctx-rem_px"></a>

#### `len_rebase_ctx.rem_px`

`type_alias` | [src/css_internal.h:243](../../src/css_internal.h#L243)

```c
typedef struct len_rebase_ctx { double rem_px;
```

Unit scales for len_rebase; a scale <= 0 leaves that unit family untouched.

---

<a id="css_match"></a>

### `css_match`

`struct` | [src/css_internal.h:251](../../src/css_internal.h#L251)

```c
typedef struct css_match
```

One matched selector, remembered between the passes of the element cascade.

---

<a id="css_cand"></a>

### `css_cand`

`struct` | [src/css_internal.h:257](../../src/css_internal.h#L257)

```c
typedef struct css_cand
```

A competing `--name` declaration: cascade key, then its text.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`idx`](#css_cand-idx) | type_alias | A competing `--name` declaration: cascade key, then its text. |

<a id="css_cand-idx"></a>

#### `css_cand.idx`

`type_alias` | [src/css_internal.h:257](../../src/css_internal.h#L257)

```c
typedef struct css_cand { int imp, espec, ord, idx;
```

A competing `--name` declaration: cascade key, then its text.

---

## Functions

<a id="emit"></a>

### `emit`

`function` | [src/css_internal.h:65](../../src/css_internal.h#L65)

```c
* * It must exceed the most slots ANY single declaration can emit (the widest today * is the `background` shorthand at 12), so that finishing with this much slack * proves no declaration in the rule w
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `at` | `` the widest today * is the `background` shorthand 12 `` |  |  |

**Returns:** `* * It must exceed the most slots ANY single declaration can`

*Called by:* [`expand_motion`](src.css_keyframes.c.md#expand_motion)

---

<a id="var"></a>

### `var`

`function` | [src/css_internal.h:81](../../src/css_internal.h#L81)

```c
* value holds var(), followed by the `span` declarations the page-global * resolution produced. ival indexes the sheet's raw pool. */ #define P_META_CUSTOM (P_NSLOTS + 1) #define P_META_VARSRC (P_NSLO
```

**Returns:** `* value holds`

*Called by:* [`csel_substr`](src.css.c.md#csel_substr)

---

<a id="css_decl"></a>

### `css_decl`

`function` | [src/css_internal.h:95](../../src/css_internal.h#L95)

```c
* text and stores the INDEX in the css_decl (int-only, see P_BG_IMAGE_URL);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `only` | `int-` |  |  |
| `P_BG_IMAGE_URL` | `see` |  |  |

**Returns:** `* text and stores the INDEX in the`

---

<a id="through"></a>

### `through`

`function` | [src/css_internal.h:175](../../src/css_internal.h#L175)

```c
* at the two SHARED chokepoints every property funnels through (the generic * dispatch tail, and emit_len for the <length-percentage> family) rather than in a * per-property table that would go stale
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tail` | `the generic * dispatch` |  |  |
| `family` | `and emit_len for the <length-percentage>` |  |  |

**Returns:** `* at the two SHARED chokepoints every property funnels`

*Called by:* [`jg_move`](src.js_geom.c.md#jg_move)

---

<a id="parse_num"></a>

### `parse_num`

`function` | [src/css_internal.h:268](../../src/css_internal.h#L268)

```c
int parse_num(const char *s, double *out, const char **endp);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `out` | `double *` |  |  |
| `endp` | `char **` |  |  |

**Returns:** `int`

*Called by:* [`expand_flex`](src.css_expand_fx.c.md#expand_flex), [`interp_flex_basis`](src.css_expand_fx.c.md#interp_flex_basis), [`interp_flex_factor`](src.css_expand_fx.c.md#interp_flex_factor), [`css_parse_keyframes`](src.css_keyframes.c.md#css_parse_keyframes), [`len_rebase`](src.css_rebase.c.md#len_rebase)

---

<a id="interp_color"></a>

### `interp_color`

`function` | [src/css_internal.h:269](../../src/css_internal.h#L269)

```c
int interp_color(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`expand_outline`](src.css_expand.c.md#expand_outline)

---

<a id="color_ok"></a>

### `color_ok`

`function` | [src/css_internal.h:270](../../src/css_internal.h#L270)

```c
int color_ok(int c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `int` |  |  |

**Returns:** `int`

*Called by:* [`expand_outline`](src.css_expand.c.md#expand_outline), [`interp_bc_tok`](src.css_expand.c.md#interp_bc_tok)

---

<a id="css_wide_keyword"></a>

### `css_wide_keyword`

`function` | [src/css_internal.h:271](../../src/css_internal.h#L271)

```c
int css_wide_keyword(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`cbl_geometry`](src.css_bg_layers.c.md#cbl_geometry), [`sentinel`](src.css_dispatch.c.md#sentinel), [`expand_backdrop_filter`](src.css_expand.c.md#expand_backdrop_filter), [`shorthand`](src.css_expand_fx.c.md#shorthand), [`writing`](src.css_expand_fx.c.md#writing)

---

<a id="bg_alpha_of"></a>

### `bg_alpha_of`

`function` | [src/css_internal.h:272](../../src/css_internal.h#L272)

```c
int bg_alpha_of(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_bg"></a>

### `interp_bg`

`function` | [src/css_internal.h:273](../../src/css_internal.h#L273)

```c
int interp_bg(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="expand_bg_image"></a>

### `expand_bg_image`

`function` | [src/css_internal.h:274](../../src/css_internal.h#L274)

```c
int expand_bg_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);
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

*Called by:* [`cbl_image`](src.css_bg_layers.c.md#cbl_image)

---

<a id="expand_background"></a>

### `expand_background`

`function` | [src/css_internal.h:276](../../src/css_internal.h#L276)

```c
int expand_background(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);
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

`function` | [src/css_internal.h:278](../../src/css_internal.h#L278)

```c
int emit_len(css_decl *dst, int cap, int slot, const char *val, int allow_auto, int allow_neg);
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

*Called by:* [`emit_radius_corner`](src.css_expand.c.md#emit_radius_corner)

---

<a id="expand_box4"></a>

### `expand_box4`

`function` | [src/css_internal.h:280](../../src/css_internal.h#L280)

```c
int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg, css_decl *dst, int cap);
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

---

<a id="expand_box2"></a>

### `expand_box2`

`function` | [src/css_internal.h:282](../../src/css_internal.h#L282)

```c
int expand_box2(const char *val, int slot_start, int slot_end, int allow_auto, int allow_neg, css_decl *dst, int cap);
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

`function` | [src/css_internal.h:284](../../src/css_internal.h#L284)

```c
int interp_len(const char *v, int allow_auto, int *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `allow_auto` | `int` |  |  |
| `out` | `int *` |  |  |

**Returns:** `int`

*Called by:* [`expand_backdrop_filter`](src.css_expand.c.md#expand_backdrop_filter), [`interp_column_width`](src.css_expand.c.md#interp_column_width), [`interp_flex_basis`](src.css_expand_fx.c.md#interp_flex_basis)

---

<a id="interp_lp"></a>

### `interp_lp`

`function` | [src/css_internal.h:285](../../src/css_internal.h#L285)

```c
int interp_lp(const char *v, int allow_auto, int allow_pct, int *out_px, int *out_pm);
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

*Called by:* [`axis`](src.css_expand.c.md#axis), [`expand_bg_size`](src.css_expand.c.md#expand_bg_size), [`function`](src.css_expand_fx.c.md#function)

---

<a id="lp_can_be_nonneg"></a>

### `lp_can_be_nonneg`

`function` | [src/css_internal.h:287](../../src/css_internal.h#L287)

```c
int lp_can_be_nonneg(int px_val, int pct_pm);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `px_val` | `int` |  |  |
| `pct_pm` | `int` |  |  |

**Returns:** `int`

*Called by:* [`expand_bg_size`](src.css_expand.c.md#expand_bg_size)

---

<a id="next_ws_token"></a>

### `next_ws_token`

`function` | [src/css_internal.h:288](../../src/css_internal.h#L288)

```c
int next_ws_token(const char **p, char *tok, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `char **` |  |  |
| `tok` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`written`](src.css_dispatch.c.md#written), [`axis`](src.css_expand.c.md#axis), [`emit_radius_corner`](src.css_expand.c.md#emit_radius_corner), [`expand_backdrop_filter`](src.css_expand.c.md#expand_backdrop_filter), [`expand_bg_size`](src.css_expand.c.md#expand_bg_size), [`expand_columns`](src.css_expand.c.md#expand_columns), [`expand_flex_flow`](src.css_expand.c.md#expand_flex_flow), [`expand_outline`](src.css_expand.c.md#expand_outline), [`expand_flex`](src.css_expand_fx.c.md#expand_flex), [`expand_gap`](src.css_expand_fx.c.md#expand_gap), [`expand_transform_origin`](src.css_expand_fx.c.md#expand_transform_origin), [`shorthand`](src.css_expand_fx.c.md#shorthand) and 1 more

---

<a id="interp_align"></a>

### `interp_align`

`function` | [src/css_internal.h:289](../../src/css_internal.h#L289)

```c
int interp_align(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_fontsize_ex"></a>

### `interp_fontsize_ex`

`function` | [src/css_internal.h:290](../../src/css_internal.h#L290)

```c
int interp_fontsize_ex(const char *v, int *abs_out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `abs_out` | `int *` |  |  |

**Returns:** `int`

*Called by:* [`shorthand`](src.css_expand_fx.c.md#shorthand)

---

<a id="interp_lineheight"></a>

### `interp_lineheight`

`function` | [src/css_internal.h:291](../../src/css_internal.h#L291)

```c
int interp_lineheight(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`shorthand`](src.css_expand_fx.c.md#shorthand)

---

<a id="interp_weight"></a>

### `interp_weight`

`function` | [src/css_internal.h:292](../../src/css_internal.h#L292)

```c
int interp_weight(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`shorthand`](src.css_expand_fx.c.md#shorthand)

---

<a id="interp_style"></a>

### `interp_style`

`function` | [src/css_internal.h:293](../../src/css_internal.h#L293)

```c
int interp_style(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_textdeco"></a>

### `interp_textdeco`

`function` | [src/css_internal.h:294](../../src/css_internal.h#L294)

```c
int interp_textdeco(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_display"></a>

### `interp_display`

`function` | [src/css_internal.h:295](../../src/css_internal.h#L295)

```c
int interp_display(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_gap"></a>

### `interp_gap`

`function` | [src/css_internal.h:296](../../src/css_internal.h#L296)

```c
int interp_gap(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`expand_gap`](src.css_expand_fx.c.md#expand_gap)

---

<a id="interp_justify"></a>

### `interp_justify`

`function` | [src/css_internal.h:297](../../src/css_internal.h#L297)

```c
int interp_justify(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`shorthand`](src.css_expand_fx.c.md#shorthand)

---

<a id="expand_grid_template_cols"></a>

### `expand_grid_template_cols`

`function` | [src/css_internal.h:298](../../src/css_internal.h#L298)

```c
int expand_grid_template_cols(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Called by:* [`expand_grid_template`](src.css_expand.c.md#expand_grid_template)

---

<a id="interp_fontfamily"></a>

### `interp_fontfamily`

`function` | [src/css_internal.h:299](../../src/css_internal.h#L299)

```c
int interp_fontfamily(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`shorthand`](src.css_expand_fx.c.md#shorthand), [`writing`](src.css_expand_fx.c.md#writing)

---

<a id="interp_texttransform"></a>

### `interp_texttransform`

`function` | [src/css_internal.h:300](../../src/css_internal.h#L300)

```c
int interp_texttransform(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_opacity"></a>

### `interp_opacity`

`function` | [src/css_internal.h:301](../../src/css_internal.h#L301)

```c
int interp_opacity(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="expand_valign"></a>

### `expand_valign`

`function` | [src/css_internal.h:302](../../src/css_internal.h#L302)

```c
int expand_valign(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="interp_whitespace"></a>

### `interp_whitespace`

`function` | [src/css_internal.h:303](../../src/css_internal.h#L303)

```c
int interp_whitespace(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_tabsize"></a>

### `interp_tabsize`

`function` | [src/css_internal.h:304](../../src/css_internal.h#L304)

```c
int interp_tabsize(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_textdeco_style"></a>

### `interp_textdeco_style`

`function` | [src/css_internal.h:305](../../src/css_internal.h#L305)

```c
int interp_textdeco_style(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_textdeco_thickness"></a>

### `interp_textdeco_thickness`

`function` | [src/css_internal.h:306](../../src/css_internal.h#L306)

```c
int interp_textdeco_thickness(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_aspect_ratio"></a>

### `interp_aspect_ratio`

`function` | [src/css_internal.h:307](../../src/css_internal.h#L307)

```c
int interp_aspect_ratio(const char *v, int *num, int *den);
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

`function` | [src/css_internal.h:308](../../src/css_internal.h#L308)

```c
int interp_direction(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_liststyle"></a>

### `interp_liststyle`

`function` | [src/css_internal.h:309](../../src/css_internal.h#L309)

```c
int interp_liststyle(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="emit_spacing"></a>

### `emit_spacing`

`function` | [src/css_internal.h:310](../../src/css_internal.h#L310)

```c
int emit_spacing(css_decl *dst, int cap, int slot, const char *val);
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

`function` | [src/css_internal.h:311](../../src/css_internal.h#L311)

```c
int expand_shadow(const char *val, css_decl *dst, int cap);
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

`function` | [src/css_internal.h:312](../../src/css_internal.h#L312)

```c
int interp_position(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_boxsizing"></a>

### `interp_boxsizing`

`function` | [src/css_internal.h:313](../../src/css_internal.h#L313)

```c
int interp_boxsizing(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_float"></a>

### `interp_float`

`function` | [src/css_internal.h:314](../../src/css_internal.h#L314)

```c
int interp_float(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_clear"></a>

### `interp_clear`

`function` | [src/css_internal.h:315](../../src/css_internal.h#L315)

```c
int interp_clear(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_visibility"></a>

### `interp_visibility`

`function` | [src/css_internal.h:316](../../src/css_internal.h#L316)

```c
int interp_visibility(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_overflow"></a>

### `interp_overflow`

`function` | [src/css_internal.h:317](../../src/css_internal.h#L317)

```c
int interp_overflow(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="expand_overflow"></a>

### `expand_overflow`

`function` | [src/css_internal.h:318](../../src/css_internal.h#L318)

```c
int expand_overflow(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="interp_cursor"></a>

### `interp_cursor`

`function` | [src/css_internal.h:319](../../src/css_internal.h#L319)

```c
int interp_cursor(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_text_overflow"></a>

### `interp_text_overflow`

`function` | [src/css_internal.h:320](../../src/css_internal.h#L320)

```c
int interp_text_overflow(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_word_break"></a>

### `interp_word_break`

`function` | [src/css_internal.h:321](../../src/css_internal.h#L321)

```c
int interp_word_break(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_overflow_wrap"></a>

### `interp_overflow_wrap`

`function` | [src/css_internal.h:322](../../src/css_internal.h#L322)

```c
int interp_overflow_wrap(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_border_collapse"></a>

### `interp_border_collapse`

`function` | [src/css_internal.h:323](../../src/css_internal.h#L323)

```c
int interp_border_collapse(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_border_spacing"></a>

### `interp_border_spacing`

`function` | [src/css_internal.h:324](../../src/css_internal.h#L324)

```c
int interp_border_spacing(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`number`](src.css.c.md#number)

---

<a id="interp_empty_cells"></a>

### `interp_empty_cells`

`function` | [src/css_internal.h:325](../../src/css_internal.h#L325)

```c
int interp_empty_cells(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_caption_side"></a>

### `interp_caption_side`

`function` | [src/css_internal.h:326](../../src/css_internal.h#L326)

```c
int interp_caption_side(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_table_layout"></a>

### `interp_table_layout`

`function` | [src/css_internal.h:327](../../src/css_internal.h#L327)

```c
int interp_table_layout(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_font_variant"></a>

### `interp_font_variant`

`function` | [src/css_internal.h:328](../../src/css_internal.h#L328)

```c
int interp_font_variant(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_hyphens"></a>

### `interp_hyphens`

`function` | [src/css_internal.h:329](../../src/css_internal.h#L329)

```c
int interp_hyphens(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_user_select"></a>

### `interp_user_select`

`function` | [src/css_internal.h:330](../../src/css_internal.h#L330)

```c
int interp_user_select(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_caret_color"></a>

### `interp_caret_color`

`function` | [src/css_internal.h:331](../../src/css_internal.h#L331)

```c
int interp_caret_color(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_appearance"></a>

### `interp_appearance`

`function` | [src/css_internal.h:332](../../src/css_internal.h#L332)

```c
int interp_appearance(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_pointer_events"></a>

### `interp_pointer_events`

`function` | [src/css_internal.h:333](../../src/css_internal.h#L333)

```c
int interp_pointer_events(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_bg_repeat2"></a>

### `interp_bg_repeat2`

`function` | [src/css_internal.h:334](../../src/css_internal.h#L334)

```c
int interp_bg_repeat2(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`cbl_geometry`](src.css_bg_layers.c.md#cbl_geometry)

---

<a id="expand_background_layer"></a>

### `expand_background_layer`

`function` | [src/css_internal.h:335](../../src/css_internal.h#L335)

```c
int expand_background_layer(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="expand_mask_geometry"></a>

### `expand_mask_geometry`

`function` | [src/css_internal.h:336](../../src/css_internal.h#L336)

```c
int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prop` | `char *` |  |  |
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="emit_mask_image"></a>

### `emit_mask_image`

`function` | [src/css_internal.h:337](../../src/css_internal.h#L337)

```c
int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);
```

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

---

<a id="interp_bg_size"></a>

### `interp_bg_size`

`function` | [src/css_internal.h:339](../../src/css_internal.h#L339)

```c
int interp_bg_size(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`expand_bg_size`](src.css_expand.c.md#expand_bg_size)

---

<a id="interp_bg_clip"></a>

### `interp_bg_clip`

`function` | [src/css_internal.h:340](../../src/css_internal.h#L340)

```c
int interp_bg_clip(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_bg_origin"></a>

### `interp_bg_origin`

`function` | [src/css_internal.h:341](../../src/css_internal.h#L341)

```c
int interp_bg_origin(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_bg_attachment"></a>

### `interp_bg_attachment`

`function` | [src/css_internal.h:342](../../src/css_internal.h#L342)

```c
int interp_bg_attachment(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_isolation"></a>

### `interp_isolation`

`function` | [src/css_internal.h:343](../../src/css_internal.h#L343)

```c
int interp_isolation(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_contain"></a>

### `interp_contain`

`function` | [src/css_internal.h:344](../../src/css_internal.h#L344)

```c
int interp_contain(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_content_visibility"></a>

### `interp_content_visibility`

`function` | [src/css_internal.h:345](../../src/css_internal.h#L345)

```c
int interp_content_visibility(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_image_rendering"></a>

### `interp_image_rendering`

`function` | [src/css_internal.h:346](../../src/css_internal.h#L346)

```c
int interp_image_rendering(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_accent_color"></a>

### `interp_accent_color`

`function` | [src/css_internal.h:347](../../src/css_internal.h#L347)

```c
int interp_accent_color(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_print_color_adjust"></a>

### `interp_print_color_adjust`

`function` | [src/css_internal.h:348](../../src/css_internal.h#L348)

```c
int interp_print_color_adjust(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_forced_color_adjust"></a>

### `interp_forced_color_adjust`

`function` | [src/css_internal.h:349](../../src/css_internal.h#L349)

```c
int interp_forced_color_adjust(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_mix_blend_mode"></a>

### `interp_mix_blend_mode`

`function` | [src/css_internal.h:350](../../src/css_internal.h#L350)

```c
int interp_mix_blend_mode(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_object_pos"></a>

### `interp_object_pos`

`function` | [src/css_internal.h:351](../../src/css_internal.h#L351)

```c
int interp_object_pos(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_object_fit"></a>

### `interp_object_fit`

`function` | [src/css_internal.h:352](../../src/css_internal.h#L352)

```c
int interp_object_fit(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_list_style_pos"></a>

### `interp_list_style_pos`

`function` | [src/css_internal.h:353](../../src/css_internal.h#L353)

```c
int interp_list_style_pos(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_font_kerning"></a>

### `interp_font_kerning`

`function` | [src/css_internal.h:354](../../src/css_internal.h#L354)

```c
int interp_font_kerning(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_text_rendering"></a>

### `interp_text_rendering`

`function` | [src/css_internal.h:355](../../src/css_internal.h#L355)

```c
int interp_text_rendering(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_font_stretch"></a>

### `interp_font_stretch`

`function` | [src/css_internal.h:356](../../src/css_internal.h#L356)

```c
int interp_font_stretch(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_resize"></a>

### `interp_resize`

`function` | [src/css_internal.h:357](../../src/css_internal.h#L357)

```c
int interp_resize(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_scroll_behavior"></a>

### `interp_scroll_behavior`

`function` | [src/css_internal.h:358](../../src/css_internal.h#L358)

```c
int interp_scroll_behavior(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_touch_action"></a>

### `interp_touch_action`

`function` | [src/css_internal.h:359](../../src/css_internal.h#L359)

```c
int interp_touch_action(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_overscroll_behavior"></a>

### `interp_overscroll_behavior`

`function` | [src/css_internal.h:360](../../src/css_internal.h#L360)

```c
int interp_overscroll_behavior(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_backface_visibility"></a>

### `interp_backface_visibility`

`function` | [src/css_internal.h:361](../../src/css_internal.h#L361)

```c
int interp_backface_visibility(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_int"></a>

### `interp_int`

`function` | [src/css_internal.h:362](../../src/css_internal.h#L362)

```c
int interp_int(const char *v, int *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `out` | `int *` |  |  |

**Returns:** `int`

---

<a id="interp_border_style"></a>

### `interp_border_style`

`function` | [src/css_internal.h:363](../../src/css_internal.h#L363)

```c
int interp_border_style(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`interp_bs_tok`](src.css_expand.c.md#interp_bs_tok), [`interp_outline_style`](src.css_expand.c.md#interp_outline_style)

---

<a id="interp_bwidth1"></a>

### `interp_bwidth1`

`function` | [src/css_internal.h:364](../../src/css_internal.h#L364)

```c
int interp_bwidth1(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="expand_border_radius"></a>

### `expand_border_radius`

`function` | [src/css_internal.h:365](../../src/css_internal.h#L365)

```c
int expand_border_radius(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="emit_radius_corner"></a>

### `emit_radius_corner`

`function` | [src/css_internal.h:366](../../src/css_internal.h#L366)

```c
int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val);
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

<a id="interp_bw_tok"></a>

### `interp_bw_tok`

`function` | [src/css_internal.h:367](../../src/css_internal.h#L367)

```c
int interp_bw_tok(const char *t, int *o);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `char *` |  |  |
| `o` | `int *` |  |  |

**Returns:** `int`

---

<a id="interp_bs_tok"></a>

### `interp_bs_tok`

`function` | [src/css_internal.h:368](../../src/css_internal.h#L368)

```c
int interp_bs_tok(const char *t, int *o);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `char *` |  |  |
| `o` | `int *` |  |  |

**Returns:** `int`

---

<a id="interp_border_color"></a>

### `interp_border_color`

`function` | [src/css_internal.h:369](../../src/css_internal.h#L369)

```c
int interp_border_color(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_bc_tok"></a>

### `interp_bc_tok`

`function` | [src/css_internal.h:370](../../src/css_internal.h#L370)

```c
int interp_bc_tok(const char *t, int *o);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `char *` |  |  |
| `o` | `int *` |  |  |

**Returns:** `int`

---

<a id="expand_quad"></a>

### `expand_quad`

`function` | [src/css_internal.h:371](../../src/css_internal.h#L371)

```c
int expand_quad(const char *val, int slot_top, tok_interp f, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `slot_top` | `int` |  |  |
| `f` | `tok_interp` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="expand_border_shorthand"></a>

### `expand_border_shorthand`

`function` | [src/css_internal.h:372](../../src/css_internal.h#L372)

```c
int expand_border_shorthand(const char *val, int mask, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `mask` | `int` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="interp_outline_style"></a>

### `interp_outline_style`

`function` | [src/css_internal.h:373](../../src/css_internal.h#L373)

```c
int interp_outline_style(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="expand_outline"></a>

### `expand_outline`

`function` | [src/css_internal.h:374](../../src/css_internal.h#L374)

```c
int expand_outline(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="interp_column_count"></a>

### `interp_column_count`

`function` | [src/css_internal.h:375](../../src/css_internal.h#L375)

```c
int interp_column_count(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_column_width"></a>

### `interp_column_width`

`function` | [src/css_internal.h:376](../../src/css_internal.h#L376)

```c
int interp_column_width(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="expand_columns"></a>

### `expand_columns`

`function` | [src/css_internal.h:377](../../src/css_internal.h#L377)

```c
int expand_columns(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="expand_flex_flow"></a>

### `expand_flex_flow`

`function` | [src/css_internal.h:378](../../src/css_internal.h#L378)

```c
int expand_flex_flow(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="expand_column_rule"></a>

### `expand_column_rule`

`function` | [src/css_internal.h:379](../../src/css_internal.h#L379)

```c
int expand_column_rule(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="first_comma_item"></a>

### `first_comma_item`

`function` | [src/css_internal.h:380](../../src/css_internal.h#L380)

```c
void first_comma_item(const char *val, char *buf, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `buf` | `char *` |  |  |
| `cap` | `size_t` |  |  |

*Called by:* [`expand_mask_geometry`](src.css.c.md#expand_mask_geometry), [`cbl_geometry`](src.css_bg_layers.c.md#cbl_geometry), [`cbl_image`](src.css_bg_layers.c.md#cbl_image)

---

<a id="comma_item_len"></a>

### `comma_item_len`

`function` | [src/css_internal.h:381](../../src/css_internal.h#L381)

```c
size_t comma_item_len(const char *val);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |

**Returns:** `size_t`

---

<a id="css_layer_slot"></a>

### `css_layer_slot`

`function` | [src/css_internal.h:385](../../src/css_internal.h#L385)

```c
int css_layer_slot(int prop, int base);
```

css_bg_layers.c (spec/css_bg_layers.md).

A background longhand slot as the same component of the group of CSS_MG_* slots at [`base`](src.shims.waapi.js.md#base) (-1: it has none), and the same over n declarations (0: one had none).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prop` | `int` |  |  |
| `base` | `int` |  |  |

**Returns:** `int`

---

<a id="css_remap_layer"></a>

### `css_remap_layer`

`function` | [src/css_internal.h:386](../../src/css_internal.h#L386)

```c
int css_remap_layer(css_decl *dst, int n, int base);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `css_decl *` |  |  |
| `n` | `int` |  |  |
| `base` | `int` |  |  |

**Returns:** `int`

*Called by:* [`emit_mask_image`](src.css.c.md#emit_mask_image), [`expand_mask_geometry`](src.css.c.md#expand_mask_geometry)

---

<a id="cbl_geometry"></a>

### `cbl_geometry`

`function` | [src/css_internal.h:388](../../src/css_internal.h#L388)

```c
int cbl_geometry(const char *prop, const char *val, css_decl *dst, int cap);
```

background-repeat/-size/-position with the geometry of the second layer too.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prop` | `char *` |  |  |
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="cbl_image"></a>

### `cbl_image`

`function` | [src/css_internal.h:390](../../src/css_internal.h#L390)

```c
int cbl_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);
```

background-image: the two painted layers.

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

<a id="cbl_second_of_shorthand"></a>

### `cbl_second_of_shorthand`

`function` | [src/css_internal.h:392](../../src/css_internal.h#L392)

```c
int cbl_second_of_shorthand(const char *val, css_decl *dst, int n, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);
```

The second painted layer of the `background` list val, after the n declarations of its first item.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `n` | `int` |  |  |
| `cap` | `int` |  |  |
| `CSS_URL_MAX` | `char (*urltab)[ ]` |  |  |
| `nurl` | `size_t *` |  |  |
| `urlcap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="expand_filter"></a>

### `expand_filter`

`function` | [src/css_internal.h:394](../../src/css_internal.h#L394)

```c
int expand_filter(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="expand_backdrop_filter"></a>

### `expand_backdrop_filter`

`function` | [src/css_internal.h:395](../../src/css_internal.h#L395)

```c
int expand_backdrop_filter(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="expand_bg_position"></a>

### `expand_bg_position`

`function` | [src/css_internal.h:396](../../src/css_internal.h#L396)

```c
int expand_bg_position(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Called by:* [`expand_background_layer`](src.css.c.md#expand_background_layer), [`expand_mask_geometry`](src.css.c.md#expand_mask_geometry), [`axis`](src.css_expand.c.md#axis)

---

<a id="expand_bg_size"></a>

### `expand_bg_size`

`function` | [src/css_internal.h:397](../../src/css_internal.h#L397)

```c
int expand_bg_size(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Called by:* [`expand_background_layer`](src.css.c.md#expand_background_layer), [`expand_mask_geometry`](src.css.c.md#expand_mask_geometry)

---

<a id="expand_counter_decls"></a>

### `expand_counter_decls`

`function` | [src/css_internal.h:398](../../src/css_internal.h#L398)

```c
int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap);
```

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

---

<a id="expand_content"></a>

### `expand_content`

`function` | [src/css_internal.h:401](../../src/css_internal.h#L401)

```c
int expand_content(const char *decl, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap);
```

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

---

<a id="expand_grid_areas"></a>

### `expand_grid_areas`

`function` | [src/css_internal.h:403](../../src/css_internal.h#L403)

```c
int expand_grid_areas(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap);
```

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

---

<a id="expand_grid_line"></a>

### `expand_grid_line`

`function` | [src/css_internal.h:406](../../src/css_internal.h#L406)

```c
int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end);
```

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

`function` | [src/css_internal.h:407](../../src/css_internal.h#L407)

```c
int expand_grid_area(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="expand_grid_names"></a>

### `expand_grid_names`

`function` | [src/css_internal.h:408](../../src/css_internal.h#L408)

```c
int expand_grid_names(const char *val, css_decl *dst, int cap, int n, int slot, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap);
```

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

---

<a id="expand_grid_template"></a>

### `expand_grid_template`

`function` | [src/css_internal.h:410](../../src/css_internal.h#L410)

```c
int expand_grid_template(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap);
```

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

---

<a id="expand_box_shadow"></a>

### `expand_box_shadow`

`function` | [src/css_internal.h:413](../../src/css_internal.h#L413)

```c
int expand_box_shadow(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Called by:* [`declaration`](src.css_expand_fx.c.md#declaration)

---

<a id="interp_flex_factor"></a>

### `interp_flex_factor`

`function` | [src/css_internal.h:414](../../src/css_internal.h#L414)

```c
int interp_flex_factor(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_flex_basis"></a>

### `interp_flex_basis`

`function` | [src/css_internal.h:415](../../src/css_internal.h#L415)

```c
int interp_flex_basis(const char *v, int *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `out` | `int *` |  |  |

**Returns:** `int`

---

<a id="expand_flex"></a>

### `expand_flex`

`function` | [src/css_internal.h:416](../../src/css_internal.h#L416)

```c
int expand_flex(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="interp_align_kw"></a>

### `interp_align_kw`

`function` | [src/css_internal.h:417](../../src/css_internal.h#L417)

```c
int interp_align_kw(const char *v, int allow_auto, int allow_dist);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |
| `allow_auto` | `int` |  |  |
| `allow_dist` | `int` |  |  |

**Returns:** `int`

---

<a id="interp_flex_direction"></a>

### `interp_flex_direction`

`function` | [src/css_internal.h:418](../../src/css_internal.h#L418)

```c
int interp_flex_direction(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`expand_flex_flow`](src.css_expand.c.md#expand_flex_flow)

---

<a id="interp_box_orient"></a>

### `interp_box_orient`

`function` | [src/css_internal.h:419](../../src/css_internal.h#L419)

```c
int interp_box_orient(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_flex_pack"></a>

### `interp_flex_pack`

`function` | [src/css_internal.h:420](../../src/css_internal.h#L420)

```c
int interp_flex_pack(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_flex_line_pack"></a>

### `interp_flex_line_pack`

`function` | [src/css_internal.h:421](../../src/css_internal.h#L421)

```c
int interp_flex_line_pack(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="interp_flex_wrap"></a>

### `interp_flex_wrap`

`function` | [src/css_internal.h:422](../../src/css_internal.h#L422)

```c
int interp_flex_wrap(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`expand_flex_flow`](src.css_expand.c.md#expand_flex_flow)

---

<a id="interp_grid_flow"></a>

### `interp_grid_flow`

`function` | [src/css_internal.h:423](../../src/css_internal.h#L423)

```c
int interp_grid_flow(const char *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="copy_trim"></a>

### `copy_trim`

`function` | [src/css_internal.h:424](../../src/css_internal.h#L424)

```c
size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `a` | `size_t` |  |  |
| `b` | `size_t` |  |  |
| `dst` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="strip_important"></a>

### `strip_important`

`function` | [src/css_internal.h:425](../../src/css_internal.h#L425)

```c
int strip_important(char *val);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |

**Returns:** `int`

---

<a id="has_double_dash"></a>

### `has_double_dash`

`function` | [src/css_internal.h:426](../../src/css_internal.h#L426)

```c
int has_double_dash(const char *p, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`collect_custom_props_scoped`](src.css.c.md#collect_custom_props_scoped)

---

<a id="selector_matches_root"></a>

### `selector_matches_root`

`function` | [src/css_internal.h:427](../../src/css_internal.h#L427)

```c
int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m, const char *root_scope);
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

*Called by:* [`collect_custom_props_scoped`](src.css.c.md#collect_custom_props_scoped)

---

<a id="selector_is_root_scoped"></a>

### `selector_is_root_scoped`

`function` | [src/css_internal.h:429](../../src/css_internal.h#L429)

```c
int selector_is_root_scoped(const char *s, size_t a, size_t b, const char *root_scope);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `a` | `size_t` |  |  |
| `b` | `size_t` |  |  |
| `root_scope` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`collect_custom_props_scoped`](src.css.c.md#collect_custom_props_scoped)

---

<a id="expand_transform"></a>

### `expand_transform`

`function` | [src/css_internal.h:432](../../src/css_internal.h#L432)

```c
int expand_transform(const char *val, css_decl *dst, int cap);
```

css_transform.c: [`transform`](include.js_geom.h.md#transform) and the individual transform properties.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="expand_individual_transform"></a>

### `expand_individual_transform`

`function` | [src/css_internal.h:433](../../src/css_internal.h#L433)

```c
int expand_individual_transform(const char *prop, const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prop` | `char *` |  |  |
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="fold_individual_transforms"></a>

### `fold_individual_transforms`

`function` | [src/css_internal.h:434](../../src/css_internal.h#L434)

```c
void fold_individual_transforms(css_style *o);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` | `css_style *` |  |  |

*Called by:* [`css_style_of_decls`](src.css_cascade.c.md#css_style_of_decls), [`other`](src.css_transform.c.md#other)

---

<a id="expand_transform_functions"></a>

### `expand_transform_functions`

`function` | [src/css_internal.h:436](../../src/css_internal.h#L436)

```c
int expand_transform_functions(const char *val, css_decl *dst, int cap);
```

The slots the functions of a [`transform`](include.js_geom.h.md#transform) value name, and only those.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Called by:* [`function`](src.css_expand_fx.c.md#function), [`expand_transform`](src.css_transform.c.md#expand_transform)

---

<a id="tr_mul"></a>

### `tr_mul`

`function` | [src/css_internal.h:437](../../src/css_internal.h#L437)

```c
void tr_mul(double out[6], const double l[6], const double r[6]);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `double [6]` |  |  |
| `l` | `double [6]` |  |  |
| `r` | `double [6]` |  |  |

*Called by:* [`other`](src.css_transform.c.md#other)

---

<a id="tr_decompose"></a>

### `tr_decompose`

`function` | [src/css_internal.h:438](../../src/css_internal.h#L438)

```c
int tr_decompose(const double m[6], int *tx, int *ty, int *rot, int *sx, int *sy, int *skx);
```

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

*Called by:* [`other`](src.css_transform.c.md#other)

---

<a id="expand_transform_origin"></a>

### `expand_transform_origin`

`function` | [src/css_internal.h:439](../../src/css_internal.h#L439)

```c
int expand_transform_origin(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="expand_gap"></a>

### `expand_gap`

`function` | [src/css_internal.h:440](../../src/css_internal.h#L440)

```c
int expand_gap(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="expand_place"></a>

### `expand_place`

`function` | [src/css_internal.h:441](../../src/css_internal.h#L441)

```c
int expand_place(const char *prop, const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prop` | `char *` |  |  |
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Called by:* [`shorthand`](src.css_expand_fx.c.md#shorthand)

---

<a id="expand_clip"></a>

### `expand_clip`

`function` | [src/css_internal.h:442](../../src/css_internal.h#L442)

```c
int expand_clip(const char *val, css_decl *dst, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

*Called by:* [`property`](src.css_expand_fx.c.md#property)

---

<a id="expand_clip_path"></a>

### `expand_clip_path`

`function` | [src/css_internal.h:443](../../src/css_internal.h#L443)

```c
int expand_clip_path(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);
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

<a id="font_list_alias"></a>

### `font_list_alias`

`function` | [src/css_internal.h:445](../../src/css_internal.h#L445)

```c
void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `ls` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

*Called by:* [`apply_decl`](src.css_rebase.c.md#apply_decl)

---

<a id="expand_fontfamily"></a>

### `expand_fontfamily`

`function` | [src/css_internal.h:446](../../src/css_internal.h#L446)

```c
int expand_fontfamily(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap);
```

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

*Called by:* [`writing`](src.css_expand_fx.c.md#writing)

---

<a id="expand_font"></a>

### `expand_font`

`function` | [src/css_internal.h:449](../../src/css_internal.h#L449)

```c
int expand_font(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t contentcap);
```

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

*Called by:* [`shorthand`](src.css_expand_fx.c.md#shorthand)

---

<a id="css_fold_numbers"></a>

### `css_fold_numbers`

`function` | [src/css_internal.h:453](../../src/css_internal.h#L453)

```c
int css_fold_numbers(const char *val, char *out, size_t cap);
```

Rewrites each math function of plain numbers in val as its value.

1 when it changed something.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="interpret_prop"></a>

### `interpret_prop`

`function` | [src/css_internal.h:455](../../src/css_internal.h#L455)

```c
int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t conten
```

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
| `CSS_URL_MAX` | `char (*contenttab)[ ]` |  |  |
| `ncontent` | `size_t *` |  |  |
| `conten` | `size_t` |  |  |

**Returns:** `int`

---

<a id="drop_record"></a>

### `drop_record`

`function` | [src/css_internal.h:459](../../src/css_internal.h#L459)

```c
void drop_record(css_drop_log *log, const char *prop, const char *val, int cause);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `log` | `css_drop_log *` |  |  |
| `prop` | `char *` |  |  |
| `val` | `char *` |  |  |
| `cause` | `int` |  |  |

---

<a id="raw_add"></a>

### `raw_add`

`function` | [src/css_internal.h:460](../../src/css_internal.h#L460)

```c
int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sh` | `css_sheet *` |  |  |
| `a` | `char *` |  |  |
| `al` | `size_t` |  |  |
| `b` | `char *` |  |  |
| `bl` | `size_t` |  |  |

**Returns:** `int`

---

<a id="interpret_decls"></a>

### `interpret_decls`

`function` | [src/css_internal.h:461](../../src/css_internal.h#L461)

```c
size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap, const cvr_scope *vs, css_sheet *rawsh, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap, char (*contenttab)[CSS_URL_M
```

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
| `CSS_URL_M` | `char (*contenttab)[` |  |  |

**Returns:** `size_t`

*Called by:* [`css_parse_keyframes`](src.css_keyframes.c.md#css_parse_keyframes)

---

<a id="sel_list_comma"></a>

### `sel_list_comma`

`function` | [src/css_internal.h:466](../../src/css_internal.h#L466)

```c
size_t sel_list_comma(const char *s, size_t i, size_t end);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `i` | `size_t` |  |  |
| `end` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`collect_custom_props_scoped`](src.css.c.md#collect_custom_props_scoped), [`declaration`](src.css_expand_fx.c.md#declaration)

---

<a id="cq_holds"></a>

### `cq_holds`

`function` | [src/css_internal.h:467](../../src/css_internal.h#L467)

```c
int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `id` | `int` |  |  |
| `scope` | `cmq_container *` |  |  |

**Returns:** `int`

---

<a id="collect_custom_props_scoped"></a>

### `collect_custom_props_scoped`

`function` | [src/css_internal.h:468](../../src/css_internal.h#L468)

```c
void collect_custom_props_scoped(const char *s, size_t start, size_t end, const css_media *m, const char *root_scope, cvr_table *tab, cvr_table *initial, int depth);
```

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

*Called by:* [`css_parse_logged`](src.css_rebase.c.md#css_parse_logged)

---

<a id="parse_block"></a>

### `parse_block`

`function` | [src/css_internal.h:471](../../src/css_internal.h#L471)

```c
void parse_block(css_sheet *sh, const char *s, size_t start, size_t end, const css_media *media, int depth, css_drop_log *log);
```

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

*Called by:* [`css_parse_logged`](src.css_rebase.c.md#css_parse_logged)

---

<a id="css_media_height"></a>

### `css_media_height`

`function` | [src/css_internal.h:473](../../src/css_internal.h#L473)

```c
int css_media_height(const css_media *m);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `css_media *` |  |  |

**Returns:** `int`

---

<a id="strip_comments"></a>

### `strip_comments`

`function` | [src/css_internal.h:476](../../src/css_internal.h#L476)

```c
char *strip_comments(const char *text, size_t len, size_t *outlen);
```

Removes C-style block comments (never inside a string) and a leading BOM into a fresh NUL-terminated buffer; each comment becomes one space.

NULL on OOM. Caller frees.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `outlen` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="len_rebase"></a>

### `len_rebase`

`function` | [src/css_internal.h:477](../../src/css_internal.h#L477)

```c
char *len_rebase(const char *s, size_t n, const len_rebase_ctx *c, size_t *outlen);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `c` | `len_rebase_ctx *` |  |  |
| `outlen` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="apply_decl"></a>

### `apply_decl`

`function` | [src/css_internal.h:478](../../src/css_internal.h#L478)

```c
void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv, const css_decl *d, int spec, int layer, int ord, const char (*urltab)[CSS_URL_MAX], const char (*contenttab)[CSS_URL_MAX], i
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` | `css_style *` |  |  |
| `wi` | `int *` |  |  |
| `ws` | `int *` |  |  |
| `wo` | `int *` |  |  |
| `wem` | `int *` |  |  |
| `wv` | `int *` |  |  |
| `d` | `css_decl *` |  |  |
| `spec` | `int` |  |  |
| `layer` | `int` |  |  |
| `ord` | `int` |  |  |
| `CSS_URL_MAX` | `char (*urltab)[ ]` |  |  |
| `CSS_URL_MAX` | `char (*contenttab)[ ]` |  |  |

*Called by:* [`css_style_of_decls`](src.css_cascade.c.md#css_style_of_decls)

---

<a id="computed_font_size"></a>

### `computed_font_size`

`function` | [src/css_internal.h:483](../../src/css_internal.h#L483)

```c
double computed_font_size(const css_style *o, const css_element *el);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` | `css_style *` |  |  |
| `el` | `css_element *` |  |  |

**Returns:** `double`

---

<a id="sheet_viewport"></a>

### `sheet_viewport`

`function` | [src/css_internal.h:489](../../src/css_internal.h#L489)

```c
void sheet_viewport(const css_sheet *sheet, double *w, double *h);
```

The viewport the sheet was parsed for, in px (the normalized one without a sheet).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `w` | `double *` |  |  |
| `h` | `double *` |  |  |

---

<a id="css_motion_list"></a>

### `css_motion_list`

`function` | [src/css_internal.h:492](../../src/css_internal.h#L492)

```c
int css_motion_list(int slot);
```

src/css_keyframes.c (spec/motion.md)

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `slot` | `int` |  |  |

**Returns:** `int`

*Called by:* [`apply_decl`](src.css_rebase.c.md#apply_decl)

---

<a id="expand_motion"></a>

### `expand_motion`

`function` | [src/css_internal.h:493](../../src/css_internal.h#L493)

```c
int expand_motion(const char *prop, const char *val, css_decl *dst, int cap, char (*tab)[CSS_URL_MAX], size_t *n, size_t tabcap);
```

the CMO_* list of a P_ANIM_ or P_TRANSITION_ slot, -1 for another

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prop` | `char *` |  |  |
| `val` | `char *` |  |  |
| `dst` | `css_decl *` |  |  |
| `cap` | `int` |  |  |
| `CSS_URL_MAX` | `char (*tab)[ ]` |  |  |
| `n` | `size_t *` |  |  |
| `tabcap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="css_parse_keyframes"></a>

### `css_parse_keyframes`

`function` | [src/css_internal.h:496](../../src/css_internal.h#L496)

```c
void css_parse_keyframes(css_sheet *sh, const char *s, size_t name, size_t open, size_t end, css_drop_log *log);
```

@keyframes whose prelude starts at name and whose block is (open, end).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sh` | `css_sheet *` |  |  |
| `s` | `char *` |  |  |
| `name` | `size_t` |  |  |
| `open` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `log` | `css_drop_log *` |  |  |

*Called by:* [`parse_block`](src.css.c.md#parse_block)

---

## Macros

<a id="css_init_sels"></a>

### `CSS_INIT_SELS`

`macro` | [src/css_internal.h:52](../../src/css_internal.h#L52)

```c
#define CSS_INIT_SELS
```

Initial capacities (anti-DoS hint: start small, grow on demand).

Every real browser does this; hardcoding an artificial ceiling is a bug, not a feature.

---

<a id="css_init_decls"></a>

### `CSS_INIT_DECLS`

`macro` | [src/css_internal.h:53](../../src/css_internal.h#L53)

```c
#define CSS_INIT_DECLS
```

---

<a id="css_decl_slots_min"></a>

### `CSS_DECL_SLOTS_MIN`

`macro` | [src/css_internal.h:68](../../src/css_internal.h#L68)

```c
#define CSS_DECL_SLOTS_MIN
```

Free declaration slots guaranteed to be available before a rule's block is interpreted, and the slack that must REMAIN afterwards for the result to be trusted as complete.

Without it, a rule parsed while the sheet's array happened to be nearly full lost
every declaration after the first few, silently: the array doubled only once it
was completely full, so the free space cycled down to 1 and whichever rules landed
there were truncated. Measured with the drop log, which reported them as
"bad-value" -- a plain `width: 70%` and `margin-left: 20px` appearing as invalid
is what exposed it.

It must exceed the most slots ANY single declaration can emit (the widest today
is the `background` shorthand at 12), so that finishing with this much slack
proves no declaration in the rule was refused for lack of room.

---

<a id="css_init_rules"></a>

### `CSS_INIT_RULES`

`macro` | [src/css_internal.h:69](../../src/css_internal.h#L69)

```c
#define CSS_INIT_RULES
```

---

<a id="css_inline_decls"></a>

### `CSS_INLINE_DECLS`

`macro` | [src/css_internal.h:70](../../src/css_internal.h#L70)

```c
#define CSS_INLINE_DECLS
```

---

<a id="p_meta_custom"></a>

### `P_META_CUSTOM`

`macro` | [src/css_internal.h:83](../../src/css_internal.h#L83)

```c
#define P_META_CUSTOM
```

Meta declarations (spec/css_vars.md, "Alcance por elemento").

They live in a rule's declaration array but never claim a cascade slot: P_META_CUSTOM is a `--name: value` declaration, P_META_VARSRC the raw text of a declaration whose value holds var(), followed by the `span` declarations the page-global resolution produced. ival indexes the sheet's raw pool.

---

<a id="p_meta_varsrc"></a>

### `P_META_VARSRC`

`macro` | [src/css_internal.h:84](../../src/css_internal.h#L84)

```c
#define P_META_VARSRC
```

---

<a id="p_meta_cqsrc"></a>

### `P_META_CQSRC`

`macro` | [src/css_internal.h:88](../../src/css_internal.h#L88)

```c
#define P_META_CQSRC
```

Like P_META_VARSRC, for a value holding container query units (cqw...): re-resolved for EVERY element against its nearest query container (spec/css_length.md section 12), the span after it being the viewport meaning.

---

<a id="css_max_raw"></a>

### `CSS_MAX_RAW`

`macro` | [src/css_internal.h:91](../../src/css_internal.h#L91)

```c
#define CSS_MAX_RAW
```

Raw-pool entries per sheet (anti-DoS); past it a declaration keeps only its page-global meaning.

---

<a id="css_wide_reset"></a>

### `CSS_WIDE_RESET`

`macro` | [src/css_internal.h:185](../../src/css_internal.h#L185)

```c
#define CSS_WIDE_RESET
```

wv[] marker: a CSS-wide keyword won a slot some earlier declaration had already won (and possibly written).

Distinct from every length sentinel.

---

<a id="auto_reject"></a>

### `AUTO_REJECT`

`macro` | [src/css_internal.h:204](../../src/css_internal.h#L204)

```c
#define AUTO_REJECT
```

Length/box/grid/calc value family lives in css_box.c (single owner).

Thin wrappers keep existing call sites stable while the cascade decomposes. See spec/css_box.md.

---

<a id="auto_value"></a>

### `AUTO_VALUE`

`macro` | [src/css_internal.h:205](../../src/css_internal.h#L205)

```c
#define AUTO_VALUE
```

---

<a id="auto_reset"></a>

### `AUTO_RESET`

`macro` | [src/css_internal.h:206](../../src/css_internal.h#L206)

```c
#define AUTO_RESET
```

---

<a id="auto_reset_none"></a>

### `AUTO_RESET_NONE`

`macro` | [src/css_internal.h:207](../../src/css_internal.h#L207)

```c
#define AUTO_RESET_NONE
```

---

<a id="css_anim_iters_finite_max"></a>

### `CSS_ANIM_ITERS_FINITE_MAX`

`macro` | [src/css_internal.h:212](../../src/css_internal.h#L212)

```c
#define CSS_ANIM_ITERS_FINITE_MAX
```

An <animation-iteration-count> number as the slot stores it.

A count past CSS_ANIM_ITERS_FINITE_MAX outlasts any page session, so it IS `infinite` (-1): converting it to int was undefined behaviour (fuzz-css, 3.3e36).

---

<a id="css_attr_mark"></a>

### `CSS_ATTR_MARK`

`macro` | [src/css_internal.h:222](../../src/css_internal.h#L222)

```c
#define CSS_ATTR_MARK
```

content: attr(name[, fallback]) marker.

Stored as "\x01attr:" + lowercased name + optional "\x1f" + fallback (unescaped). The 0x01 prefix can never start a real quoted string value (a control char + literal), so the marker is unambiguous.

---

<a id="css_attr_sep"></a>

### `CSS_ATTR_SEP`

`macro` | [src/css_internal.h:223](../../src/css_internal.h#L223)

```c
#define CSS_ATTR_SEP
```

---

<a id="css_max_cq"></a>

### `CSS_MAX_CQ`

`macro` | [src/css_internal.h:235](../../src/css_internal.h#L235)

```c
#define CSS_MAX_CQ
```

Anti-DoS bounds of the @container condition table.

---

<a id="css_cq_text_max"></a>

### `CSS_CQ_TEXT_MAX`

`macro` | [src/css_internal.h:236](../../src/css_internal.h#L236)

```c
#define CSS_CQ_TEXT_MAX
```

---

<a id="css_media_max_depth"></a>

### `CSS_MEDIA_MAX_DEPTH`

`macro` | [src/css_internal.h:240](../../src/css_internal.h#L240)

```c
#define CSS_MEDIA_MAX_DEPTH
```

Nesting bound for conditional group rules (@media, @supports, @layer) -- they nest in real sheets (a @layer holding @media holding @supports).

*Calls:* [`cl_lp.px`](include.css_length.h.md#cl_lp-px)

---

<a id="css_var_pool"></a>

### `CSS_VAR_POOL`

`macro` | [src/css_internal.h:264](../../src/css_internal.h#L264)

```c
#define CSS_VAR_POOL
```

url()/content strings a re-resolved declaration may carry; they only need to live until apply_decl has copied them.

---
