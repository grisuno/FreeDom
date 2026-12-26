# `include/css.h`

> Source: [include/css.h:1](../../include/css.h#L1) | language `h` | coverage 69.8% | [API index](../index.md)

## Contents

- **Structs:** [`css_style`](#css_style), [`css_sel`](#css_sel), [`css_drop`](#css_drop), [`css_drop_log`](#css_drop_log), [`css_attr`](#css_attr), [`css_element`](#css_element), [`cvr_table`](#cvr_table)
- **Enums:** [`css_status`](#css_status), [`css_align`](#css_align), [`css_display`](#css_display), [`css_justify`](#css_justify), [`css_font_family`](#css_font_family), [`css_text_transform`](#css_text_transform), [`css_valign`](#css_valign), [`css_white_space`](#css_white_space), [`css_list_style`](#css_list_style), [`css_position`](#css_position), [`css_box_sizing`](#css_box_sizing), [`css_border_style`](#css_border_style), [`css_flex_direction`](#css_flex_direction), [`css_flex_wrap`](#css_flex_wrap), [`css_align_kw`](#css_align_kw), [`css_grid_flow`](#css_grid_flow), [`css_float`](#css_float), [`css_clear`](#css_clear), [`css_visibility`](#css_visibility), [`css_overflow`](#css_overflow), [`css_cursor`](#css_cursor), [`css_text_overflow`](#css_text_overflow), [`css_word_break`](#css_word_break), [`css_text_decoration_style`](#css_text_decoration_style), [`css_direction`](#css_direction), [`css_border_collapse`](#css_border_collapse), [`css_empty_cells`](#css_empty_cells), [`css_caption_side`](#css_caption_side), [`css_table_layout`](#css_table_layout), [`css_font_variant`](#css_font_variant), [`css_hyphens`](#css_hyphens), [`css_user_select`](#css_user_select), [`css_appearance`](#css_appearance), [`css_pointer_events`](#css_pointer_events), [`css_bg_repeat`](#css_bg_repeat), [`css_bg_size`](#css_bg_size), [`css_bg_clip`](#css_bg_clip), [`css_bg_origin`](#css_bg_origin), [`css_bg_attachment`](#css_bg_attachment), [`css_isolation`](#css_isolation), [`css_content_visibility`](#css_content_visibility), [`css_image_rendering`](#css_image_rendering), [`css_color_scheme`](#css_color_scheme), [`css_print_color_adjust`](#css_print_color_adjust), [`css_forced_color_adjust`](#css_forced_color_adjust), [`css_mix_blend`](#css_mix_blend), [`css_object_fit`](#css_object_fit), [`css_list_pos`](#css_list_pos), [`css_font_kerning`](#css_font_kerning), [`css_text_rendering`](#css_text_rendering), [`css_font_stretch`](#css_font_stretch), [`css_resize`](#css_resize), [`css_scroll_behavior`](#css_scroll_behavior), [`css_touch_action`](#css_touch_action), [`css_overscroll`](#css_overscroll), [`css_column_fill`](#css_column_fill), [`css_column_span`](#css_column_span), [`css_backface`](#css_backface), [`css_pct_slot`](#css_pct_slot), [`css_drop_cause`](#css_drop_cause)
- **Type Aliases:** [`color`](#color), [`css_sheet`](#css_sheet)
- **Functions:** [`verbatim`](#verbatim), [`css_line_height_px`](#css_line_height_px), [`POINTER`](#pointer), [`interp_color_scheme`](#interp_color_scheme), [`parent`](#parent), [`css_sheet_uses_counters`](#css_sheet_uses_counters), [`css_sheet_viewport_h`](#css_sheet_viewport_h), [`css_sheet_uses_containers`](#css_sheet_uses_containers), [`palette`](#palette), [`them`](#them), [`css_free`](#css_free), [`order`](#order), [`css_prev_element`](#css_prev_element), [`css_custom_value`](#css_custom_value), [`inherited_px`](#inherited_px), [`css_ua_heading_em`](#css_ua_heading_em), [`name`](#name), [`css_font_face_count`](#css_font_face_count), [`css_font_face_at`](#css_font_face_at), [`css_keyframes`](#css_keyframes), [`css_motion_vals`](#css_motion_vals), [`css_motion_x`](#css_motion_x), [`css_sheet_state_hit`](#css_sheet_state_hit), [`one`](#one)
- **Macros:** [`CSS_DISP_INLINE_OUTER`](#css_disp_inline_outer), [`CSS_DISP_INNER_MASK`](#css_disp_inner_mask), [`CSS_DISP_LEGACY_BOX`](#css_disp_legacy_box), [`CSS_GAP_MAX`](#css_gap_max), [`CSS_GRID_COLS_MAX`](#css_grid_cols_max), [`CSS_GRID_TRACKS_MAX`](#css_grid_tracks_max), [`CSS_GRID_AREAS_MAX`](#css_grid_areas_max), [`CSS_GRAD_STOPS_MAX`](#css_grad_stops_max), [`CSS_LINE_MIN`](#css_line_min), [`CSS_LINE_NORMAL`](#css_line_normal), [`CSS_LINE_MAX`](#css_line_max), [`CSS_LINE_ABS_BASE`](#css_line_abs_base), [`CSS_LINE_ABS_MAX_PX`](#css_line_abs_max_px), [`CSS_SVG_PAINT_NONE`](#css_svg_paint_none), [`CSS_FONT_LIST_MAX`](#css_font_list_max), [`CSS_URL_MAX`](#css_url_max), [`CSS_DECO_UNDERLINE`](#css_deco_underline), [`CSS_DECO_LINE_THROUGH`](#css_deco_line_through), [`CSS_DECO_OVERLINE`](#css_deco_overline), [`CSS_CONTAIN_SIZE`](#css_contain_size), [`CSS_CONTAIN_LAYOUT`](#css_contain_layout), [`CSS_CONTAIN_STYLE`](#css_contain_style), [`CSS_CONTAIN_PAINT`](#css_contain_paint), [`CSS_OBJPOS_PACK`](#css_objpos_pack), [`CSS_OBJPOS_X`](#css_objpos_x), [`CSS_OBJPOS_Y`](#css_objpos_y), [`CSS_BORDER_W_MAX`](#css_border_w_max), [`CSS_BORDER_SPACING_MAX`](#css_border_spacing_max), [`CSS_FLEX_FACTOR_MAX`](#css_flex_factor_max), [`CSS_GRID_SPAN_MAX`](#css_grid_span_max), [`CSS_SPACING_MAX`](#css_spacing_max), [`CSS_WEIGHT_NORMAL`](#css_weight_normal), [`CSS_WEIGHT_BOLD`](#css_weight_bold), [`CSS_WEIGHT_BOLD_MIN`](#css_weight_bold_min), [`CSS_SPACING_ONE`](#css_spacing_one), [`CSS_SHADOW_MAX`](#css_shadow_max), [`CSS_BSHADOW_LAYERS`](#css_bshadow_layers), [`CSS_LEN_MAX`](#css_len_max), [`CSS_TRACK_MIN_CONTENT`](#css_track_min_content), [`CSS_TRACK_MAX_CONTENT`](#css_track_max_content), [`CSS_TRACK_ZERO`](#css_track_zero), [`CSS_TRACK_PCT`](#css_track_pct), [`CSS_TRACK_PCT_MAX`](#css_track_pct_max), [`CSS_TMIN_MIN_CONTENT`](#css_tmin_min_content), [`CSS_TMIN_MAX_CONTENT`](#css_tmin_max_content), [`CSS_TMIN_AUTO`](#css_tmin_auto), [`CSS_TMIN_CALC`](#css_tmin_calc), [`CSS_TMIN_MAX`](#css_tmin_max), [`CSS_LEN_UNSET`](#css_len_unset), [`CSS_LEN_AUTO`](#css_len_auto), [`CSS_LEN_END`](#css_len_end), [`CSS_LEN_MIN_CONTENT`](#css_len_min_content), [`CSS_LEN_MAX_CONTENT`](#css_len_max_content), [`CSS_LEN_FIT_CONTENT`](#css_len_fit_content), [`CSS_LEN_IS_INTRINSIC`](#css_len_is_intrinsic), [`CSS_PCT_MAX`](#css_pct_max), [`CSS_EM_MILLI_MAX`](#css_em_milli_max), [`CSS_FONT_SIZE_MAX`](#css_font_size_max), [`CSS_FONT_ONE`](#css_font_one), [`CSS_FONT_SCALE_MIN`](#css_font_scale_min), [`CSS_FONT_SCALE_MAX`](#css_font_scale_max), [`CSS_COLUMN_COUNT_MAX`](#css_column_count_max), [`CSS_MAX_COMPOUNDS`](#css_max_compounds), [`CSS_MAX_ATTR_SEL`](#css_max_attr_sel), [`CSS_MAX_PSEUDO_SEL`](#css_max_pseudo_sel), [`CSS_NTH_MAX`](#css_nth_max), [`CSS_MEDIA_DEFAULT_WIDTH`](#css_media_default_width), [`CSS_MEDIA_DEFAULT_HEIGHT`](#css_media_default_height), [`CSS_DROP_PROP_MAX`](#css_drop_prop_max), [`CSS_DROP_VAL_MAX`](#css_drop_val_max), [`CSS_UA_LAYER`](#css_ua_layer), [`CSS_USER_ORIGIN_AT`](#css_user_origin_at), [`CSS_PSEUDO_BEFORE`](#css_pseudo_before), [`CSS_PSEUDO_AFTER`](#css_pseudo_after), [`CSS_PSEUDO_PLACEHOLDER`](#css_pseudo_placeholder), [`CSS_PSEUDO_BACKDROP`](#css_pseudo_backdrop)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class css_status
    <<enum>> css_status
    class css_align
    <<enum>> css_align
    class css_display
    <<enum>> css_display
    class css_justify
    <<enum>> css_justify
    class css_font_family
    <<enum>> css_font_family
    class css_text_transform
    <<enum>> css_text_transform
    class css_valign
    <<enum>> css_valign
    class css_white_space
    <<enum>> css_white_space
    class css_list_style
    <<enum>> css_list_style
    class css_position
    <<enum>> css_position
    class css_box_sizing
    <<enum>> css_box_sizing
    class css_border_style
    <<enum>> css_border_style
    class css_flex_direction
    <<enum>> css_flex_direction
    class css_flex_wrap
    <<enum>> css_flex_wrap
    class css_align_kw
    <<enum>> css_align_kw
    class css_grid_flow
    <<enum>> css_grid_flow
    class css_float
    <<enum>> css_float
    class css_clear
    <<enum>> css_clear
    class css_visibility
    <<enum>> css_visibility
    class css_overflow
    <<enum>> css_overflow
    class css_cursor
    <<enum>> css_cursor
    class css_text_overflow
    <<enum>> css_text_overflow
    class css_word_break
    <<enum>> css_word_break
    class css_text_decoration_style
    <<enum>> css_text_decoration_style
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_include_css_h__CSS_COLUMN_COUNT_MAX(["CSS_COLUMN_COUNT_MAX"])
    n_include_flex_layout_h__size["flex_layout.size"]
    n_include_css_h__CSS_COLUMN_COUNT_MAX -.-> n_include_flex_layout_h__size
```

## Structs

<a id="css_style"></a>

### `css_style`

`struct` | [include/css.h:678](../../include/css.h#L678)

```c
typedef struct css_style
```

A resolved presentation.

Each field uses a sentinel for "unset" so the caller can layer inheritance (take the first ancestor that sets each inheriting one). The flex/grid container fields (gap/justify/grid_cols) are NOT inherited: they describe the container element itself, so the caller reads them from that element's resolved style, not up the ancestor chain.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`container`](#css_style-container) | method |  |
| [`family`](#css_style-family) | method |  |
| [`translate`](#css_style-translate) | method |  |
| [`scaleY`](#css_style-scaley) | method |  |
| [`declared`](#css_style-declared) | method |  |
| [`slots`](#css_style-slots) | method |  |

<a id="css_style-container"></a>

#### `css_style.container`

`method` | [include/css.h:752](../../include/css.h#L752)

```c
* container (Display 3 section 2);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `section` | `Display 3 2` |  |  |

**Returns:** `*`

<a id="css_style-family"></a>

#### `css_style.family`

`method` | [include/css.h:813](../../include/css.h#L813)

```c
* LOCAL family (spec/text_shape.md section 7);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `section` | `spec/text_shape.md 7` |  |  |

**Returns:** `* LOCAL`

<a id="css_style-translate"></a>

#### `css_style.translate`

`method` | [include/css.h:993](../../include/css.h#L993)

```c
* translate()/translateX()/translateY();
```

**Returns:** `*`

*Called by:* [`function`](src.css_expand_fx.c.md#function)

<a id="css_style-scaley"></a>

#### `css_style.scaleY`

`method` | [include/css.h:994](../../include/css.h#L994)

```c
* scaleY() as a PERCENT of identity (100 = scale(1) * convention);
```

**Returns:** `*`

<a id="css_style-declared"></a>

#### `css_style.declared`

`method` | [include/css.h:998](../../include/css.h#L998)

```c
* function was not declared (identity: 0 offset / 100% scale / 0deg). * Percentage translate arguments are not supported (the whole declaration * fails closed to unset -- see expand_transform in css.c
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `deg` | `identity: 0 offset / 100% scale / 0` |  |  |

**Returns:** `* was not`

*Called by:* [`PV_W_MIN_CONTENT`](include.page_view.h.md#pv_w_min_content)

<a id="css_style-slots"></a>

#### `css_style.slots`

`method` | [include/css.h:1007](../../include/css.h#L1007)

```c
* parse time into ALL seven slots (singular matrices fail closed);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `closed` | `singular matrices fail` |  |  |

**Returns:** `* parse time into ALL seven`

---

<a id="css_sel"></a>

### `css_sel`

`struct` | [include/css.h:1108](../../include/css.h#L1108)

```c
struct css_sel; /* css_select.h */
```

Render-time media context for evaluating @media at parse time. width_px is a fixed, normalized desktop width, so a (min/max-width) query leaks no real viewport size (anti-fingerprinting).

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`prefers_dark`](#css_sel-prefers_dark) | type_alias | css_select.h |
| [`css_media`](#css_sel-css_media) | struct |  |

<a id="css_sel-prefers_dark"></a>

#### `css_sel.prefers_dark`

`type_alias` | [include/css.h:1109](../../include/css.h#L1109)

```c
typedef struct css_media { int prefers_dark;
```

css_select.h

<a id="css_sel-css_media"></a>

#### `css_sel.css_media`

`struct` | [include/css.h:1110](../../include/css.h#L1110)

```c
typedef struct css_media
```

---

<a id="css_drop"></a>

### `css_drop`

`struct` | [include/css.h:1192](../../include/css.h#L1192)

```c
typedef struct css_drop
```

One coalesced drop: every occurrence of the same (property, cause) pair folds into a single entry, because a real sheet repeats one unsupported property hundreds of times and an un-grouped listing is unreadable.

`val` samples the FIRST occurrence, bounded and sanitised (control bytes -> '.'), because it is hostile remote text headed for a terminal.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`prop`](#css_drop-prop) | type_alias | One coalesced drop: every occurrence of the same (property, cause) pair folds into a single entry, because a real sheet repeats one unsupported property... |

<a id="css_drop-prop"></a>

#### `css_drop.prop`

`type_alias` | [include/css.h:1192](../../include/css.h#L1192)

```c
typedef struct css_drop { char prop[CSS_DROP_PROP_MAX];
```

One coalesced drop: every occurrence of the same (property, cause) pair folds into a single entry, because a real sheet repeats one unsupported property hundreds of times and an un-grouped listing is unreadable.

`val` samples the FIRST occurrence, bounded and sanitised (control bytes -> '.'), because it is hostile remote text headed for a terminal.

---

<a id="css_drop_log"></a>

### `css_drop_log`

`struct` | [include/css.h:1204](../../include/css.h#L1204)

```c
typedef struct css_drop_log
```

Optional write-only sink the parser fills while parsing.

[`items`](gui.bui_container.c.md#items) is CALLER-OWNED (the parser allocates nothing, so the log adds no OOM path); items == NULL or cap == 0 disables the listing but NOT the counting, so a report can always state the true magnitude ("N dropped, first M listed") instead of silently understating it. Nothing recorded here feeds back into the cascade.

---

<a id="css_attr"></a>

### `css_attr`

`struct` | [include/css.h:1246](../../include/css.h#L1246)

```c
typedef struct css_attr
```

One element attribute, for attribute selectors ([attr], [attr=v], [attr~=v], ...). name is the lowercased local name; value is the attribute text ("" if empty).

Both alias caller storage (nothing is copied/owned).

---

<a id="css_element"></a>

### `css_element`

`struct` | [include/css.h:1256](../../include/css.h#L1256)

```c
typedef struct css_element
```

An element plus its ancestor chain, for combinator matching.

Each field aliases caller storage (nothing is copied/owned). parent walks toward the root (NULL at the top). A bounded/partial chain is fine: a descendant compound that would have matched a missing deeper ancestor simply does not match (fail closed). attrs/nattrs may be empty (NULL/0): an attribute selector then simply does not match.

---

<a id="cvr_table"></a>

### `cvr_table`

`struct` | [include/css.h:1343](../../include/css.h#L1343)

```c
struct cvr_table;
```

---

## Enums

<a id="css_status"></a>

### `css_status`

`enum` | [include/css.h:33](../../include/css.h#L33)

```c
typedef enum css_status
```

---

<a id="css_align"></a>

### `css_align`

`enum` | [include/css.h:39](../../include/css.h#L39)

```c
typedef enum css_align
```

---

<a id="css_display"></a>

### `css_display`

`enum` | [include/css.h:47](../../include/css.h#L47)

```c
typedef enum css_display
```

---

<a id="css_justify"></a>

### `css_justify`

`enum` | [include/css.h:92](../../include/css.h#L92)

```c
typedef enum css_justify { /* justify-content (flex/grid main axis) */
```

---

<a id="css_font_family"></a>

### `css_font_family`

`enum` | [include/css.h:153](../../include/css.h#L153)

```c
typedef enum css_font_family
```

Generic font family bucket (font-family).

A specific family name is mapped to its generic group; an unrecognised name leaves the field unset (UA sans-serif).

---

<a id="css_text_transform"></a>

### `css_text_transform`

`enum` | [include/css.h:159](../../include/css.h#L159)

```c
typedef enum css_text_transform
```

text-transform.

0 is unset; CSS_TT_NONE is an explicit `none`.

---

<a id="css_valign"></a>

### `css_valign`

`enum` | [include/css.h:164](../../include/css.h#L164)

```c
typedef enum css_valign
```

vertical-align (subset: only the inline shifts).

0 unset.

---

<a id="css_white_space"></a>

### `css_white_space`

`enum` | [include/css.h:170](../../include/css.h#L170)

```c
typedef enum css_white_space
```

white-space (subset: only the wrap/keep distinction is consumed).

0 unset.

---

<a id="css_list_style"></a>

### `css_list_style`

`enum` | [include/css.h:176](../../include/css.h#L176)

```c
typedef enum css_list_style
```

list-style-type (and the type token of the list-style shorthand).

0 unset.

---

<a id="css_position"></a>

### `css_position`

`enum` | [include/css.h:188](../../include/css.h#L188)

```c
typedef enum css_position
```

position.

0 unset; STATIC is the explicit in-flow default. RELATIVE offsets the box from its in-flow spot; ABSOLUTE/FIXED take it out of flow; STICKY is the scroll-pinned hybrid. The engine resolves the keyword here; how far each is honoured at paint time is the presentation layer's call (a later milestone).

---

<a id="css_box_sizing"></a>

### `css_box_sizing`

`enum` | [include/css.h:195](../../include/css.h#L195)

```c
typedef enum css_box_sizing
```

box-sizing.

0 unset; CONTENT is content-box (width excludes padding/border), BORDER is border-box (width includes them).

---

<a id="css_border_style"></a>

### `css_border_style`

`enum` | [include/css.h:202](../../include/css.h#L202)

```c
typedef enum css_border_style
```

border-style / outline-style (subset).

0 unset; NONE/HIDDEN paint nothing. The decorative variants are recognised so the cascade keeps them; the painter may collapse the fancier ones (groove/ridge/inset/outset) to solid.

---

<a id="css_flex_direction"></a>

### `css_flex_direction`

`enum` | [include/css.h:209](../../include/css.h#L209)

```c
typedef enum css_flex_direction
```

flex-direction.

0 unset.

---

<a id="css_flex_wrap"></a>

### `css_flex_wrap`

`enum` | [include/css.h:215](../../include/css.h#L215)

```c
typedef enum css_flex_wrap
```

flex-wrap.

0 unset.

---

<a id="css_align_kw"></a>

### `css_align_kw`

`enum` | [include/css.h:221](../../include/css.h#L221)

```c
typedef enum css_align_kw
```

align-items / align-self / align-content / justify-items (cross-axis alignment).

0 unset. AUTO only applies to align-self (it inherits the parent's align-items).

---

<a id="css_grid_flow"></a>

### `css_grid_flow`

`enum` | [include/css.h:228](../../include/css.h#L228)

```c
typedef enum css_grid_flow
```

grid-auto-flow (subset: the row/column axis only; `dense` is ignored).

0 unset.

---

<a id="css_float"></a>

### `css_float`

`enum` | [include/css.h:234](../../include/css.h#L234)

```c
typedef enum css_float
```

float.

0 unset; NONE is the explicit in-flow default. LEFT/RIGHT take the box out of normal flow into a side-by-side float band (see spec/float.md).

---

<a id="css_clear"></a>

### `css_clear`

`enum` | [include/css.h:240](../../include/css.h#L240)

```c
typedef enum css_clear
```

clear.

0 unset; NONE is the default. LEFT/RIGHT/BOTH drop the box below preceding floats (v1 collapses the three to "end the float band").

---

<a id="css_visibility"></a>

### `css_visibility`

`enum` | [include/css.h:248](../../include/css.h#L248)

```c
typedef enum css_visibility
```

visibility.

0 unset; VISIBLE is the explicit default. HIDDEN paints nothing for the box and its content but keeps its layout space (unlike display:none, which removes it). COLLAPSE (meant for table rows/columns) has no real table-row model here, so it collapses to the same HIDDEN behaviour -- a documented simplification.

---

<a id="css_overflow"></a>

### `css_overflow`

`enum` | [include/css.h:257](../../include/css.h#L257)

```c
typedef enum css_overflow
```

overflow / overflow-x / overflow-y.

0 unset; VISIBLE is the explicit default. This static, non-interactive renderer has no scrollbar machinery, so SCROLL/AUTO/HIDDEN are resolved distinctly (for debug_dom / a future scrolling milestone) but the v1 presentation layer only distinguishes "clips" (HIDDEN/SCROLL/AUTO) from VISIBLE -- see spec/css.md for the exact staged scope.

---

<a id="css_cursor"></a>

### `css_cursor`

`enum` | [include/css.h:267](../../include/css.h#L267)

```c
typedef enum css_cursor
```

cursor (subset of the CSS keyword list).

0 unset. v1 paint only distinguishes POINTER (shows the hand cursor already used for links) from every other value (shows the default arrow); the rest are resolved for completeness/debug_dom and a future milestone that loads more cursor theme shapes -- see spec/css.md. APPEND only: the codes ride the render IPC as ints (pv_box_def), so existing codes never renumber.

---

<a id="css_text_overflow"></a>

### `css_text_overflow`

`enum` | [include/css.h:280](../../include/css.h#L280)

```c
typedef enum css_text_overflow
```

text-overflow.

0 unset; CLIP is the explicit default. ELLIPSIS only has a visible effect where a line cannot wrap (white-space:nowrap) and would otherwise overflow its box -- see spec/css.md.

---

<a id="css_word_break"></a>

### `css_word_break`

`enum` | [include/css.h:295](../../include/css.h#L295)

```c
typedef enum css_word_break
```

word-break / overflow-wrap / word-wrap.

0 unset; NORMAL is the explicit UA default (no mid-word break). The two breaking modes carry the distinct CSS semantics: BREAK      -- `word-break: break-all`: break greedily between any two clusters to fill each line, even when the whole word would fit on the next line. BREAK_WORD -- `overflow-wrap: break-word` and its alias `word-wrap`: break a word ONLY as a last resort, i.e. when it cannot fit on a line by itself. A word that would fit on the next line wraps whole (never mid-cluster). ANYWHERE   -- `overflow-wrap: anywhere`, `word-break: break-word`: the same, and the min-content width counts those breaks (a table column may shrink to a letter). Collapsing the first two into one value made every `word-wrap:break-word` page (a near universal defensive rule) chop its last word on every line -- see spec/css.md.

---

<a id="css_text_decoration_style"></a>

### `css_text_decoration_style`

`enum` | [include/css.h:304](../../include/css.h#L304)

```c
typedef enum css_text_decoration_style
```

text-decoration-style (Hito 23b-6 extension).

0 unset; the line drawing style for underline/overline/line-through. The painter may collapse the fancier ones to solid (v1 fallback).

---

<a id="css_direction"></a>

### `css_direction`

`enum` | [include/css.h:311](../../include/css.h#L311)

```c
typedef enum css_direction
```

direction (Hito 23b-6 extension).

0 unset; LTR is the explicit default. RTL flips the inline flow direction.

---

<a id="css_border_collapse"></a>

### `css_border_collapse`

`enum` | [include/css.h:317](../../include/css.h#L317)

```c
typedef enum css_border_collapse
```

border-collapse.

0 unset; SEPARATE is the explicit default (separate cell borders); COLLAPSE merges adjacent borders into one.

---

<a id="css_empty_cells"></a>

### `css_empty_cells`

`enum` | [include/css.h:323](../../include/css.h#L323)

```c
typedef enum css_empty_cells
```

empty-cells.

0 unset; SHOW draws cell background/border for empty <td>/<th>; HIDE suppresses them (only when border-collapse is separate).

---

<a id="css_caption_side"></a>

### `css_caption_side`

`enum` | [include/css.h:329](../../include/css.h#L329)

```c
typedef enum css_caption_side
```

caption-side.

0 unset; TOP is the explicit default; BOTTOM places the <caption> below the table.

---

<a id="css_table_layout"></a>

### `css_table_layout`

`enum` | [include/css.h:335](../../include/css.h#L335)

```c
typedef enum css_table_layout
```

table-layout.

0 unset; AUTO is the explicit default (automatic table layout); FIXED uses the declared column widths first.

---

<a id="css_font_variant"></a>

### `css_font_variant`

`enum` | [include/css.h:341](../../include/css.h#L341)

```c
typedef enum css_font_variant
```

font-variant (subset: the caps keywords).

0 unset; NORMAL is the explicit default; SMALL_CAPS renders lowercase as small capitals, ALL_SMALL_CAPS every letter.

---

<a id="css_hyphens"></a>

### `css_hyphens`

`enum` | [include/css.h:347](../../include/css.h#L347)

```c
typedef enum css_hyphens
```

hyphens.

0 unset; MANUAL is the explicit default (hyphen only at &shy;); AUTO allows the UA to hyphenate; NONE disables hyphenation.

---

<a id="css_user_select"></a>

### `css_user_select`

`enum` | [include/css.h:353](../../include/css.h#L353)

```c
typedef enum css_user_select
```

user-select.

0 unset; AUTO is the explicit default; NONE prevents selection; TEXT allows; ALL selects all on one click.

---

<a id="css_appearance"></a>

### `css_appearance`

`enum` | [include/css.h:359](../../include/css.h#L359)

```c
typedef enum css_appearance
```

appearance.

0 unset; AUTO is the explicit default (native-looking); NONE removes native styling (common CSS reset).

---

<a id="css_pointer_events"></a>

### `css_pointer_events`

`enum` | [include/css.h:365](../../include/css.h#L365)

```c
typedef enum css_pointer_events
```

pointer-events.

0 unset; AUTO is the explicit default; NONE makes the element not a hit-test target.

---

<a id="css_bg_repeat"></a>

### `css_bg_repeat`

`enum` | [include/css.h:370](../../include/css.h#L370)

```c
typedef enum css_bg_repeat
```

background-repeat.

0 unset.

---

<a id="css_bg_size"></a>

### `css_bg_size`

`enum` | [include/css.h:375](../../include/css.h#L375)

```c
typedef enum css_bg_size
```

background-size.

0 unset.

---

<a id="css_bg_clip"></a>

### `css_bg_clip`

`enum` | [include/css.h:379](../../include/css.h#L379)

```c
typedef enum css_bg_clip
```

background-clip.

0 unset.

---

<a id="css_bg_origin"></a>

### `css_bg_origin`

`enum` | [include/css.h:384](../../include/css.h#L384)

```c
typedef enum css_bg_origin
```

background-origin.

0 unset.

---

<a id="css_bg_attachment"></a>

### `css_bg_attachment`

`enum` | [include/css.h:388](../../include/css.h#L388)

```c
typedef enum css_bg_attachment
```

background-attachment.

0 unset.

---

<a id="css_isolation"></a>

### `css_isolation`

`enum` | [include/css.h:392](../../include/css.h#L392)

```c
typedef enum css_isolation
```

isolation.

0 unset.

---

<a id="css_content_visibility"></a>

### `css_content_visibility`

`enum` | [include/css.h:401](../../include/css.h#L401)

```c
typedef enum css_content_visibility
```

content-visibility.

0 unset.

---

<a id="css_image_rendering"></a>

### `css_image_rendering`

`enum` | [include/css.h:405](../../include/css.h#L405)

```c
typedef enum css_image_rendering
```

image-rendering.

0 unset.

---

<a id="css_color_scheme"></a>

### `css_color_scheme`

`enum` | [include/css.h:409](../../include/css.h#L409)

```c
typedef enum css_color_scheme
```

color-scheme.

0 unset.

---

<a id="css_print_color_adjust"></a>

### `css_print_color_adjust`

`enum` | [include/css.h:416](../../include/css.h#L416)

```c
typedef enum css_print_color_adjust
```

print-color-adjust.

0 unset.

---

<a id="css_forced_color_adjust"></a>

### `css_forced_color_adjust`

`enum` | [include/css.h:420](../../include/css.h#L420)

```c
typedef enum css_forced_color_adjust
```

forced-color-adjust.

0 unset.

---

<a id="css_mix_blend"></a>

### `css_mix_blend`

`enum` | [include/css.h:425](../../include/css.h#L425)

```c
typedef enum css_mix_blend
```

mix-blend-mode.

0 unset.

---

<a id="css_object_fit"></a>

### `css_object_fit`

`enum` | [include/css.h:433](../../include/css.h#L433)

```c
typedef enum css_object_fit
```

object-fit.

0 unset.

---

<a id="css_list_pos"></a>

### `css_list_pos`

`enum` | [include/css.h:445](../../include/css.h#L445)

```c
typedef enum css_list_pos
```

list-style-position.

0 unset.

---

<a id="css_font_kerning"></a>

### `css_font_kerning`

`enum` | [include/css.h:449](../../include/css.h#L449)

```c
typedef enum css_font_kerning
```

font-kerning.

0 unset.

---

<a id="css_text_rendering"></a>

### `css_text_rendering`

`enum` | [include/css.h:453](../../include/css.h#L453)

```c
typedef enum css_text_rendering
```

text-rendering.

0 unset.

---

<a id="css_font_stretch"></a>

### `css_font_stretch`

`enum` | [include/css.h:458](../../include/css.h#L458)

```c
typedef enum css_font_stretch
```

font-stretch.

0 unset. Maps keyword to a percentage value.

---

<a id="css_resize"></a>

### `css_resize`

`enum` | [include/css.h:464](../../include/css.h#L464)

```c
typedef enum css_resize
```

resize.

0 unset.

---

<a id="css_scroll_behavior"></a>

### `css_scroll_behavior`

`enum` | [include/css.h:468](../../include/css.h#L468)

```c
typedef enum css_scroll_behavior
```

scroll-behavior.

0 unset.

---

<a id="css_touch_action"></a>

### `css_touch_action`

`enum` | [include/css.h:472](../../include/css.h#L472)

```c
typedef enum css_touch_action
```

touch-action.

0 unset.

---

<a id="css_overscroll"></a>

### `css_overscroll`

`enum` | [include/css.h:476](../../include/css.h#L476)

```c
typedef enum css_overscroll
```

overscroll-behavior.

0 unset.

---

<a id="css_column_fill"></a>

### `css_column_fill`

`enum` | [include/css.h:481](../../include/css.h#L481)

```c
typedef enum css_column_fill
```

column-fill.

0 unset; BALANCE is the CSS initial value (columns come out as even as possible); AUTO fills each column to the container height in turn.

---

<a id="css_column_span"></a>

### `css_column_span`

`enum` | [include/css.h:486](../../include/css.h#L486)

```c
typedef enum css_column_span
```

column-span.

0 unset; NONE is the initial value; ALL makes the element span every column, splitting the multi-column flow around it.

---

<a id="css_backface"></a>

### `css_backface`

`enum` | [include/css.h:490](../../include/css.h#L490)

```c
typedef enum css_backface
```

backface-visibility.

0 unset.

---

<a id="css_pct_slot"></a>

### `css_pct_slot`

`enum` | [include/css.h:592](../../include/css.h#L592)

```c
typedef enum css_pct_slot
```

---

<a id="css_drop_cause"></a>

### `css_drop_cause`

`enum` | [include/css.h:1179](../../include/css.h#L1179)

```c
typedef enum css_drop_cause
```

Why a declaration was discarded.

The distinction is the point of the log: the two causes need different fixes, and BAD_VALUE is the dangerous one because the property IS implemented -- it shows up in every name-based inventory while the declaration is lost anyway (a leading-dot number, a percentage inside a shorthand, a `pt` length have each cost a whole parity batch). See spec/css_drops.md.

---

## Type Aliases

<a id="color"></a>

### `color`

`type_alias` | [include/css.h:678](../../include/css.h#L678)

```c
typedef struct css_style { int color;
```

A resolved presentation.

Each field uses a sentinel for "unset" so the caller can layer inheritance (take the first ancestor that sets each inheriting one). The flex/grid container fields (gap/justify/grid_cols) are NOT inherited: they describe the container element itself, so the caller reads them from that element's resolved style, not up the ancestor chain.

---

<a id="css_sheet"></a>

### `css_sheet`

`type_alias` | [include/css.h:1102](../../include/css.h#L1102)

```c
typedef struct css_sheet css_sheet;
```

---

## Functions

<a id="verbatim"></a>

### `verbatim`

`function` | [include/css.h:107](../../include/css.h#L107)

```c
* the quoted row strings verbatim (flex_layout parses them);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `them` | `flex_layout parses` |  |  |

**Returns:** `* the quoted row strings`

---

<a id="css_line_height_px"></a>

### `css_line_height_px`

`function` `inline` `static` | [include/css.h:123](../../include/css.h#L123)

```c
static inline double css_line_height_px(int line_scale, double font_px)
```

The used px of an encoded line-height at font_px; 0 for unset/normal (<= 0).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `line_scale` | `int` |  |  |
| `font_px` | `double` |  |  |

**Returns:** `double`

*Called by:* [`bx_line_height_px`](src.box_style.c.md#bx_line_height_px)

---

<a id="pointer"></a>

### `POINTER`

`function` | [include/css.h:262](../../include/css.h#L262)

```c
* POINTER (shows the hand cursor already used for links) from every other value * (shows the default arrow);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `links` | `shows the hand cursor already used for` |  |  |

**Returns:** `*`

---

<a id="interp_color_scheme"></a>

### `interp_color_scheme`

`function` | [include/css.h:414](../../include/css.h#L414)

```c
int interp_color_scheme(const char *v);
```

The scheme a `color-scheme` value (or <meta name=color-scheme>) names, -1 when none.

Pure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `char *` |  |  |

**Returns:** `int`

---

<a id="parent"></a>

### `parent`

`function` | [include/css.h:1100](../../include/css.h#L1100)

```c
* parent (the root) leaves the initial values. */ void css_inherit_from(css_style *st, const css_style *parent);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` | `the` |  |  |

**Returns:** `*`

---

<a id="css_sheet_uses_counters"></a>

### `css_sheet_uses_counters`

`function` | [include/css.h:1145](../../include/css.h#L1145)

```c
int css_sheet_uses_counters(const css_sheet *sheet);
```

1 when any rule of the sheet declares counter-reset / counter-increment. page_view runs its document-order counter pass only then (it costs a second tree walk).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |

**Returns:** `int`

---

<a id="css_sheet_viewport_h"></a>

### `css_sheet_viewport_h`

`function` | [include/css.h:1148](../../include/css.h#L1148)

```c
double css_sheet_viewport_h(const css_sheet *sheet);
```

Viewport height (px) the sheet was parsed for: the initial containing block's.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |

**Returns:** `double`

---

<a id="css_sheet_uses_containers"></a>

### `css_sheet_uses_containers`

`function` | [include/css.h:1152](../../include/css.h#L1152)

```c
int css_sheet_uses_containers(const css_sheet *sheet);
```

1 when the sheet holds any rule gated by an @container condition: only then does the engine need to track query containers and their widths.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |

**Returns:** `int`

---

<a id="palette"></a>

### `palette`

`function` | [include/css.h:1169](../../include/css.h#L1169)

```c
* so an inactive theme * palette (a dark palette in a light render) can never clobber the active one. * css_parse/css_parse_media delegate here with root_scope == NULL. */ css_status css_parse_scoped(
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `render` | `a dark palette in a light` |  |  |

**Returns:** `* so an inactive theme *`

---

<a id="them"></a>

### `them`

`function` | [include/css.h:1224](../../include/css.h#L1224)

```c
* all of them (CSS Cascade 5 section 6.2). Page text must pass through css_defang_origin first. */ #define CSS_USER_ORIGIN_AT "\xef\xbf\xbfuser" /* Replaces every U+FFFF in s[0,n) (UTF-8 EF BF BF) by
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `section` | `CSS Cascade 5 6.2` |  |  |

**Returns:** `* all of`

---

<a id="css_free"></a>

### `css_free`

`function` | [include/css.h:1232](../../include/css.h#L1232)

```c
void css_free(css_sheet *s);
```

Idempotent; NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `css_sheet *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css.c.md#llvmfuzzertestoneinput)

---

<a id="order"></a>

### `order`

`function` | [include/css.h:1235](../../include/css.h#L1235)

```c
* cascade order (specificity, then document order), then the element's own * inline_style (which wins). sheet/tag/classes/inline_style may be NULL. Pure, * allocates nothing, reentrant. Inheritance is
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `order` | `then document` |  |  |

**Returns:** `* cascade`

---

<a id="css_prev_element"></a>

### `css_prev_element`

`function` `const` `inline` `static` | [include/css.h:1330](../../include/css.h#L1330)

```c
static inline const css_element *css_prev_element(const css_element *e)
```

The previous element sibling, loaded on first use.

NULL when there is none (or it is unknown).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `css_element *` |  |  |

**Returns:** `css_element *`

*Called by:* [`built`](src.css_select.c.md#built)

---

<a id="css_custom_value"></a>

### `css_custom_value`

`function` | [include/css.h:1341](../../include/css.h#L1341)

```c
int css_custom_value(const css_sheet *sheet, const struct cvr_chain *vars, const char *name, char *out, size_t cap);
```

The computed value of custom property [`name`](#name) where [`vars`](src.js_debug.c.md#vars) is in scope: 1 and the text, or 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `vars` | `struct cvr_chain *` |  |  |
| `name` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="inherited_px"></a>

### `inherited_px`

`function` | [include/css.h:1368](../../include/css.h#L1368)

```c
* whose PARENT computes to inherited_px (<= 0 = unknown -> the CSS initial). * * Exported because the caller that walks the DOM is the one that can supply the * inherited value, and it needs the same
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `<` |  | `0 = unknown -> the CSS initial` |  |

**Returns:** `* whose PARENT computes to`

---

<a id="css_ua_heading_em"></a>

### `css_ua_heading_em`

`function` | [include/css.h:1380](../../include/css.h#L1380)

```c
double css_ua_heading_em(int level);
```

The user-agent sheet's font-size of <h1>..<h6> as a multiple of the parent's (HTML Rendering 15.3.6: 2em, 1.5em, 1.17em, 1em, .83em, .67em).

1.0 for any other level. The ONE table: the painter's theme reads it too.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `level` | `int` |  |  |

**Returns:** `double`

*Called by:* [`ui_theme_default`](gui.bui_theme.c.md#ui_theme_default)

---

<a id="name"></a>

### `name`

`function` | [include/css.h:1385](../../include/css.h#L1385)

```c
* name (NULL = not a heading). */ double css_computed_font_size_for_tag(const css_style *o, double inherited_px, const char *tag);
```

**Returns:** `*`

---

<a id="css_font_face_count"></a>

### `css_font_face_count`

`function` | [include/css.h:1395](../../include/css.h#L1395)

```c
size_t css_font_face_count(const css_sheet *sheet);
```

Web font access: returns the number of @font-face declarations parsed into the sheet, and copies the i-th declaration's family and src URL into the caller's buffers (both sized CSS_TOK_MAX / CSS_URL_MAX).

Returns 0 on success, -1 if i is out of range.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |

**Returns:** `size_t`

---

<a id="css_font_face_at"></a>

### `css_font_face_at`

`function` | [include/css.h:1396](../../include/css.h#L1396)

```c
int css_font_face_at(const css_sheet *sheet, size_t i, char *family, size_t fam_cap, char *src_url, size_t url_cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `i` | `size_t` |  |  |
| `family` | `char *` |  |  |
| `fam_cap` | `size_t` |  |  |
| `src_url` | `char *` |  |  |
| `url_cap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="css_keyframes"></a>

### `css_keyframes`

`function` `const` | [include/css.h:1401](../../include/css.h#L1401)

```c
const cmo_kf *css_keyframes(const css_sheet *sheet, size_t *n);
```

The sheet's @keyframes in order (the last of a name wins), *n of them; NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `n` | `size_t *` |  |  |

**Returns:** `cmo_kf *`

---

<a id="css_motion_vals"></a>

### `css_motion_vals`

`function` | [include/css.h:1403](../../include/css.h#L1403)

```c
void css_motion_vals(const css_style *s, cmo_vals *out);
```

What the painter can move of a computed style, every group set.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `css_style *` |  |  |
| `out` | `cmo_vals *` |  |  |

---

<a id="css_motion_x"></a>

### `css_motion_x`

`function` | [include/css.h:1405](../../include/css.h#L1405)

```c
void css_motion_x(const css_style *s, int32_t out[CMO_NX]);
```

The CMO_X_* properties of s as numbers to compare.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `css_style *` |  |  |
| `CMO_NX` | `int32_t out[ ]` |  |  |

---

<a id="css_sheet_state_hit"></a>

### `css_sheet_state_hit`

`function` | [include/css.h:1410](../../include/css.h#L1410)

```c
int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const struct css_element *el);
```

True when a compound of some selector asks for one of the CSEL_STATE_* bits (also inside :not() and the like) and its type, id and classes are el's.

Conservative: attributes and structure are not looked at. NULL sheet: 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheet` | `css_sheet *` |  |  |
| `bits` | `unsigned` |  |  |
| `el` | `struct css_element *` |  |  |

**Returns:** `int`

---

<a id="one"></a>

### `one`

`function` | [include/css.h:1413](../../include/css.h#L1413)

```c
* one (spec/css_bg_layers.md). */ void cbl_resolve(const css_style *cs, int geo[CSS_MASK_GEO_N]);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/css_bg_layers.` |  |  |

**Returns:** `*`

---

## Macros

<a id="css_disp_inline_outer"></a>

### `CSS_DISP_INLINE_OUTER`

`macro` | [include/css.h:85](../../include/css.h#L85)

```c
#define CSS_DISP_INLINE_OUTER
```

OR-ed by cb_interp_display into the code of an INLINE-level flex/grid container (`inline-flex`, `inline-grid`, `inline flex`...).

The cascade splits it off into css_style.display_inline, so css_style.display only ever holds a css_display.

---

<a id="css_disp_inner_mask"></a>

### `CSS_DISP_INNER_MASK`

`macro` | [include/css.h:86](../../include/css.h#L86)

```c
#define CSS_DISP_INNER_MASK
```

---

<a id="css_disp_legacy_box"></a>

### `CSS_DISP_LEGACY_BOX`

`macro` | [include/css.h:90](../../include/css.h#L90)

```c
#define CSS_DISP_LEGACY_BOX
```

The declared display was the 2009 draft's `-webkit-box`/`-moz-box` (laid out as flex), which with `-webkit-box-orient: vertical` and a line clamp is a BLOCK container instead (CSS Overflow 4 "-webkit-line-clamp").

---

<a id="css_gap_max"></a>

### `CSS_GAP_MAX`

`macro` | [include/css.h:103](../../include/css.h#L103)

```c
#define CSS_GAP_MAX
```

Anti-DoS bounds for the flex/grid container params.

---

<a id="css_grid_cols_max"></a>

### `CSS_GRID_COLS_MAX`

`macro` | [include/css.h:104](../../include/css.h#L104)

```c
#define CSS_GRID_COLS_MAX
```

px cap on gap

---

<a id="css_grid_tracks_max"></a>

### `CSS_GRID_TRACKS_MAX`

`macro` | [include/css.h:105](../../include/css.h#L105)

```c
#define CSS_GRID_TRACKS_MAX
```

cap on grid-template-columns track count

---

<a id="css_grid_areas_max"></a>

### `CSS_GRID_AREAS_MAX`

`macro` | [include/css.h:111](../../include/css.h#L111)

```c
#define CSS_GRID_AREAS_MAX
```

Cap on the raw `grid-template-areas` text kept on a resolved style.

It holds the quoted row strings verbatim (flex_layout parses them); a template longer than this is DROPPED, never truncated -- half a template would place items against a grid the author never wrote. Sized for the real thing: the largest in the measured corpus (Wikipedia's Vector page container) is 66 bytes.

---

<a id="css_grad_stops_max"></a>

### `CSS_GRAD_STOPS_MAX`

`macro` | [include/css.h:112](../../include/css.h#L112)

```c
#define CSS_GRAD_STOPS_MAX
```

---

<a id="css_line_min"></a>

### `CSS_LINE_MIN`

`macro` | [include/css.h:113](../../include/css.h#L113)

```c
#define CSS_LINE_MIN
```

cap on linear-gradient color stops (extra kept out)

---

<a id="css_line_normal"></a>

### `CSS_LINE_NORMAL`

`macro` | [include/css.h:114](../../include/css.h#L114)

```c
#define CSS_LINE_NORMAL
```

line-height floor (percent): `line-height:0` is real

---

<a id="css_line_max"></a>

### `CSS_LINE_MAX`

`macro` | [include/css.h:115](../../include/css.h#L115)

```c
#define CSS_LINE_MAX
```

an explicit `normal`, which stops an inherited value

---

<a id="css_line_abs_base"></a>

### `CSS_LINE_ABS_BASE`

`macro` | [include/css.h:120](../../include/css.h#L120)

```c
#define CSS_LINE_ABS_BASE
```

A line-height that is an absolute <length> (px, pt, rem, ...) is NOT a multiple of the font-size (CSS 2.1 10.8.1) and inherits as that length: it travels as CSS_LINE_ABS_BASE + tenths of px, up to CSS_LINE_ABS_MAX_PX. bx_line_height_px is the one place that reads either encoding.

---

<a id="css_line_abs_max_px"></a>

### `CSS_LINE_ABS_MAX_PX`

`macro` | [include/css.h:121](../../include/css.h#L121)

```c
#define CSS_LINE_ABS_MAX_PX
```

---

<a id="css_svg_paint_none"></a>

### `CSS_SVG_PAINT_NONE`

`macro` | [include/css.h:133](../../include/css.h#L133)

```c
#define CSS_SVG_PAINT_NONE
```

---

<a id="css_font_list_max"></a>

### `CSS_FONT_LIST_MAX`

`macro` | [include/css.h:134](../../include/css.h#L134)

```c
#define CSS_FONT_LIST_MAX
```

fill/stroke: none (distinct from every CC_COLOR_* sentinel)

---

<a id="css_url_max"></a>

### `CSS_URL_MAX`

`macro` | [include/css.h:135](../../include/css.h#L135)

```c
#define CSS_URL_MAX
```

bytes of a normalized font-family list (truncated at a name boundary)

---

<a id="css_deco_underline"></a>

### `CSS_DECO_UNDERLINE`

`macro` | [include/css.h:147](../../include/css.h#L147)

```c
#define CSS_DECO_UNDERLINE
```

text-decoration line bits, OR-combined into css_style.text_decoration.

The field is -1 when unset and 0 for an explicit `none` (so `a { text-decoration: none }` can drop the default link underline).

---

<a id="css_deco_line_through"></a>

### `CSS_DECO_LINE_THROUGH`

`macro` | [include/css.h:148](../../include/css.h#L148)

```c
#define CSS_DECO_LINE_THROUGH
```

---

<a id="css_deco_overline"></a>

### `CSS_DECO_OVERLINE`

`macro` | [include/css.h:149](../../include/css.h#L149)

```c
#define CSS_DECO_OVERLINE
```

---

<a id="css_contain_size"></a>

### `CSS_CONTAIN_SIZE`

`macro` | [include/css.h:396](../../include/css.h#L396)

```c
#define CSS_CONTAIN_SIZE
```

contain bitmask values.

0 = none/unset.

---

<a id="css_contain_layout"></a>

### `CSS_CONTAIN_LAYOUT`

`macro` | [include/css.h:397](../../include/css.h#L397)

```c
#define CSS_CONTAIN_LAYOUT
```

---

<a id="css_contain_style"></a>

### `CSS_CONTAIN_STYLE`

`macro` | [include/css.h:398](../../include/css.h#L398)

```c
#define CSS_CONTAIN_STYLE
```

---

<a id="css_contain_paint"></a>

### `CSS_CONTAIN_PAINT`

`macro` | [include/css.h:399](../../include/css.h#L399)

```c
#define CSS_CONTAIN_PAINT
```

---

<a id="css_objpos_pack"></a>

### `CSS_OBJPOS_PACK`

`macro` | [include/css.h:441](../../include/css.h#L441)

```c
#define CSS_OBJPOS_PACK(x_pm, y_pm)
```

object-position packed in one int so it crosses the IPC codec as ONE field: ((x_pm + 1) << 16) | (y_pm + 1), each axis in per-mille of the free space (0 = start edge, 500 = centre, 1000 = end edge).

0 = not declared = centred.

*Called by:* [`interp_object_pos`](src.css.c.md#interp_object_pos)

---

<a id="css_objpos_x"></a>

### `CSS_OBJPOS_X`

`macro` | [include/css.h:442](../../include/css.h#L442)

```c
#define CSS_OBJPOS_X(p)
```

*Called by:* [`place_object`](gui.bui_docflow.c.md#place_object)

---

<a id="css_objpos_y"></a>

### `CSS_OBJPOS_Y`

`macro` | [include/css.h:443](../../include/css.h#L443)

```c
#define CSS_OBJPOS_Y(p)
```

*Called by:* [`place_object`](gui.bui_docflow.c.md#place_object)

---

<a id="css_border_w_max"></a>

### `CSS_BORDER_W_MAX`

`macro` | [include/css.h:497](../../include/css.h#L497)

```c
#define CSS_BORDER_W_MAX
```

Anti-DoS clamps for the layout properties.

Insets/z-index/order reuse CSS_LEN_*. Border/outline widths and radius are non-negative px clamped to CSS_LEN_MAX. border-spacing is clamped to [0, CSS_SPACING_MAX] like letter-spacing (a table with 200+ px cell spacing is layout-poison, not a legitimate value).

---

<a id="css_border_spacing_max"></a>

### `CSS_BORDER_SPACING_MAX`

`macro` | [include/css.h:498](../../include/css.h#L498)

```c
#define CSS_BORDER_SPACING_MAX
```

---

<a id="css_flex_factor_max"></a>

### `CSS_FLEX_FACTOR_MAX`

`macro` | [include/css.h:499](../../include/css.h#L499)

```c
#define CSS_FLEX_FACTOR_MAX
```

---

<a id="css_grid_span_max"></a>

### `CSS_GRID_SPAN_MAX`

`macro` | [include/css.h:500](../../include/css.h#L500)

```c
#define CSS_GRID_SPAN_MAX
```

flex-grow/-shrink stored x100; ~1000.0 cap

---

<a id="css_spacing_max"></a>

### `CSS_SPACING_MAX`

`macro` | [include/css.h:504](../../include/css.h#L504)

```c
#define CSS_SPACING_MAX
```

Anti-DoS clamps for the new metric properties (px, absolute value). text-indent reuses the box-model CSS_LEN_MAX clamp (below).

---

<a id="css_weight_normal"></a>

### `CSS_WEIGHT_NORMAL`

`macro` | [include/css.h:505](../../include/css.h#L505)

```c
#define CSS_WEIGHT_NORMAL
```

letter-spacing / word-spacing, px

---

<a id="css_weight_bold"></a>

### `CSS_WEIGHT_BOLD`

`macro` | [include/css.h:506](../../include/css.h#L506)

```c
#define CSS_WEIGHT_BOLD
```

---

<a id="css_weight_bold_min"></a>

### `CSS_WEIGHT_BOLD_MIN`

`macro` | [include/css.h:507](../../include/css.h#L507)

```c
#define CSS_WEIGHT_BOLD_MIN
```

---

<a id="css_spacing_one"></a>

### `CSS_SPACING_ONE`

`macro` | [include/css.h:508](../../include/css.h#L508)

```c
#define CSS_SPACING_ONE
```

from here a weight is css_style.bold

---

<a id="css_shadow_max"></a>

### `CSS_SHADOW_MAX`

`macro` | [include/css.h:509](../../include/css.h#L509)

```c
#define CSS_SHADOW_MAX
```

units of css_style.letter_spacing and word_spacing per px

---

<a id="css_bshadow_layers"></a>

### `CSS_BSHADOW_LAYERS`

`macro` | [include/css.h:510](../../include/css.h#L510)

```c
#define CSS_BSHADOW_LAYERS
```

text-shadow offsets

---

<a id="css_len_max"></a>

### `CSS_LEN_MAX`

`macro` | [include/css.h:515](../../include/css.h#L515)

```c
#define CSS_LEN_MAX
```

Box-model lengths (margin/padding/width/max-width), in px.

Two out-of-band sentinels distinguish "not declared" and the 'auto' keyword from a real length; a real length is clamped to [-CSS_LEN_MAX, CSS_LEN_MAX] (anti-DoS).

---

<a id="css_track_min_content"></a>

### `CSS_TRACK_MIN_CONTENT`

`macro` | [include/css.h:518](../../include/css.h#L518)

```c
#define CSS_TRACK_MIN_CONTENT
```

A grid track size past the length range (css_style.grid_col_w): content keywords and N/1000 of the grid.

And the minmax() minimums that are not a length (css_style.grid_col_min).

---

<a id="css_track_max_content"></a>

### `CSS_TRACK_MAX_CONTENT`

`macro` | [include/css.h:519](../../include/css.h#L519)

```c
#define CSS_TRACK_MAX_CONTENT
```

---

<a id="css_track_zero"></a>

### `CSS_TRACK_ZERO`

`macro` | [include/css.h:520](../../include/css.h#L520)

```c
#define CSS_TRACK_ZERO
```

---

<a id="css_track_pct"></a>

### `CSS_TRACK_PCT`

`macro` | [include/css.h:521](../../include/css.h#L521)

```c
#define CSS_TRACK_PCT
```

`0`: a length, where 0 itself says auto

---

<a id="css_track_pct_max"></a>

### `CSS_TRACK_PCT_MAX`

`macro` | [include/css.h:522](../../include/css.h#L522)

```c
#define CSS_TRACK_PCT_MAX
```

---

<a id="css_tmin_min_content"></a>

### `CSS_TMIN_MIN_CONTENT`

`macro` | [include/css.h:523](../../include/css.h#L523)

```c
#define CSS_TMIN_MIN_CONTENT
```

---

<a id="css_tmin_max_content"></a>

### `CSS_TMIN_MAX_CONTENT`

`macro` | [include/css.h:524](../../include/css.h#L524)

```c
#define CSS_TMIN_MAX_CONTENT
```

---

<a id="css_tmin_auto"></a>

### `CSS_TMIN_AUTO`

`macro` | [include/css.h:525](../../include/css.h#L525)

```c
#define CSS_TMIN_AUTO
```

---

<a id="css_tmin_calc"></a>

### `CSS_TMIN_CALC`

`macro` | [include/css.h:528](../../include/css.h#L528)

```c
#define CSS_TMIN_CALC
```

The px half of a `calc(P% + Npx)` track rides its minimum slot as CSS_TMIN_CALC + N, |N| at most CSS_LEN_MAX; the track itself is the CSS_TRACK_PCT one.

---

<a id="css_tmin_max"></a>

### `CSS_TMIN_MAX`

`macro` | [include/css.h:529](../../include/css.h#L529)

```c
#define CSS_TMIN_MAX
```

---

<a id="css_len_unset"></a>

### `CSS_LEN_UNSET`

`macro` | [include/css.h:530](../../include/css.h#L530)

```c
#define CSS_LEN_UNSET
```

---

<a id="css_len_auto"></a>

### `CSS_LEN_AUTO`

`macro` | [include/css.h:531](../../include/css.h#L531)

```c
#define CSS_LEN_AUTO
```

INT_MIN: property not set

---

<a id="css_len_end"></a>

### `CSS_LEN_END`

`macro` | [include/css.h:532](../../include/css.h#L532)

```c
#define CSS_LEN_END
```

INT_MIN+1: the 'auto' keyword

---

<a id="css_len_min_content"></a>

### `CSS_LEN_MIN_CONTENT`

`macro` | [include/css.h:539](../../include/css.h#L539)

```c
#define CSS_LEN_MIN_CONTENT
```

Intrinsic sizing keywords (CSS Sizing 3 5.1).

Like `auto` these are not lengths -- they name a measurement only layout can take -- so they ride the same out-of-band sentinel channel rather than a parallel per-property flag. A consumer that does not know them must treat them as `auto`, which is what the spec's fallback behaviour already is for a box that cannot measure itself.

---

<a id="css_len_max_content"></a>

### `CSS_LEN_MAX_CONTENT`

`macro` | [include/css.h:540](../../include/css.h#L540)

```c
#define CSS_LEN_MAX_CONTENT
```

INT_MIN+3

---

<a id="css_len_fit_content"></a>

### `CSS_LEN_FIT_CONTENT`

`macro` | [include/css.h:541](../../include/css.h#L541)

```c
#define CSS_LEN_FIT_CONTENT
```

INT_MIN+4

---

<a id="css_len_is_intrinsic"></a>

### `CSS_LEN_IS_INTRINSIC`

`macro` | [include/css.h:544](../../include/css.h#L544)

```c
#define CSS_LEN_IS_INTRINSIC(v)
```

True when `v` is one of the intrinsic keywords above.

*Called by:* [`bx_width_cap`](src.box_style.c.md#bx_width_cap), [`boxdef_from_style`](src.pv_container.c.md#boxdef_from_style), [`css_hbox_resolve`](src.pv_container.c.md#css_hbox_resolve), [`instead`](src.pv_style.c.md#instead)

---

<a id="css_pct_max"></a>

### `CSS_PCT_MAX`

`macro` | [include/css.h:567](../../include/css.h#L567)

```c
#define CSS_PCT_MAX
```

--- <length-percentage>: the percentage channel (spec/css_length.md 7) -----

A percentage cannot be resolved by the parser: it needs the containing block,
which only layout knows. So it travels SYMBOLICALLY, in per-mille of that
block's relevant dimension (50% -> 500, 33.333% -> 333), beside the px value
of the same property, and the two are combined exactly once, at layout, by
cl_lp_used / bx_lp_px.

Per-mille integers rather than a double because the whole render IPC is
integer; a tenth of a percent is finer than any real stylesheet asks for.

0 means "no percentage component", which is not a lie: contributing 0% of a
containing block contributes nothing. What makes that safe is that EVERY
emitter of a <length-percentage> writes both slots, so a more specific
`width: 200px` clears a less specific `width: 50%` in the cascade instead of
silently combining with it.

This replaces the ad-hoc width_pct/max_width_pct pair: a percentage is a
property of the VALUE TYPE, not of [`width`](include.chrome_layout.h.md#width).

---

<a id="css_em_milli_max"></a>

### `CSS_EM_MILLI_MAX`

`macro` | [include/css.h:573](../../include/css.h#L573)

```c
#define CSS_EM_MILLI_MAX
```

Anti-DoS cap on the font-relative component of a length, in thousandths of an em (+-1000em).

Saturating like CSS_PCT_MAX and for the same reason: the value is an author-supplied multiplier of the font-size, and a page asking for 1e9em must be clamped rather than allowed to overflow the fold.

---

<a id="css_font_size_max"></a>

### `CSS_FONT_SIZE_MAX`

`macro` | [include/css.h:579](../../include/css.h#L579)

```c
#define CSS_FONT_SIZE_MAX
```

Anti-DoS ceiling on a computed font-size, in px.

Bounds the value every font-relative length is multiplied by, so a page nesting `font-size:2em` hundreds deep saturates instead of running the geometry away. Generous: no real stylesheet asks for text taller than this.

---

<a id="css_font_one"></a>

### `CSS_FONT_ONE`

`macro` | [include/css.h:582](../../include/css.h#L582)

```c
#define CSS_FONT_ONE
```

100 % of a font-size in font_scale units.

A whole percent made 14px 14.08px, a line 1px too tall.

---

<a id="css_font_scale_min"></a>

### `CSS_FONT_SCALE_MIN`

`macro` | [include/css.h:585](../../include/css.h#L585)

```c
#define CSS_FONT_SCALE_MIN
```

What `font-size:0` is laid out at, 0.1px of the root's 16: no size of its own (0 is "unset"), and neither the text nor the space between inline-blocks may show.

---

<a id="css_font_scale_max"></a>

### `CSS_FONT_SCALE_MAX`

`macro` | [include/css.h:586](../../include/css.h#L586)

```c
#define CSS_FONT_SCALE_MAX
```

---

<a id="css_column_count_max"></a>

### `CSS_COLUMN_COUNT_MAX`

`macro` | [include/css.h:590](../../include/css.h#L590)

```c
#define CSS_COLUMN_COUNT_MAX
```

Anti-DoS cap on `column-count`.

Real stylesheets ask for two to four; a page demanding thousands of columns is layout poison, not a legitimate value.

*Calls:* [`size`](include.flex_layout.h.md#size)

---

<a id="css_max_compounds"></a>

### `CSS_MAX_COMPOUNDS`

`macro` | [include/css.h:645](../../include/css.h#L645)

```c
#define CSS_MAX_COMPOUNDS
```

Max compounds in one complex selector (subject + ancestor/parent constraints), i.e. the number of space/`>`/`+`/`~`-separated parts.

A deeper chain is dropped (fail closed). Real sites nest well past four: a bound of 4 silently dropped slashdot's `#firehose article header h2 a` (5) so its story titles rendered black-on-teal instead of white, and its layout rules on `article header ...` never applied. Eight covers the overwhelming majority of author selectors (measured against slashdot's ~3400-selector sheet: depth<=6 is 99 percent; depth 7-9 are a handful of comment-moderation rules) while staying bounded against a CSS DoS. Cost is O(CSS_MAX_COMPOUNDS) per compiled selector (sizeof(css_sel) ~= 1.4 KiB per compound), so keep this modest.

---

<a id="css_max_attr_sel"></a>

### `CSS_MAX_ATTR_SEL`

`macro` | [include/css.h:649](../../include/css.h#L649)

```c
#define CSS_MAX_ATTR_SEL
```

Max attribute selectors ([attr], [attr=v], ...) in one compound.

More are dropped (the whole selector fails closed).

---

<a id="css_max_pseudo_sel"></a>

### `CSS_MAX_PSEUDO_SEL`

`macro` | [include/css.h:653](../../include/css.h#L653)

```c
#define CSS_MAX_PSEUDO_SEL
```

Max pseudo-classes (:link, :nth-child(...), ...) in one compound.

More are dropped (the whole selector fails closed).

---

<a id="css_nth_max"></a>

### `CSS_NTH_MAX`

`macro` | [include/css.h:657](../../include/css.h#L657)

```c
#define CSS_NTH_MAX
```

Bound on the A/B coefficients of :nth-child(An+B) (anti-DoS; larger drops the selector, fail closed).

---

<a id="css_media_default_width"></a>

### `CSS_MEDIA_DEFAULT_WIDTH`

`macro` | [include/css.h:1129](../../include/css.h#L1129)

```c
#define CSS_MEDIA_DEFAULT_WIDTH
```

---

<a id="css_media_default_height"></a>

### `CSS_MEDIA_DEFAULT_HEIGHT`

`macro` | [include/css.h:1134](../../include/css.h#L1134)

```c
#define CSS_MEDIA_DEFAULT_HEIGHT
```

Normalized viewport height paired with CSS_MEDIA_DEFAULT_WIDTH (16:9 desktop, the top fp_bucket_screen bucket). vw/vh/vmin/vmax lengths resolve against this fixed 1920x1080 viewport at parse time, so a hostile stylesheet never learns real window geometry (anti-fingerprinting; see spec/css.md "Viewport units").

---

<a id="css_drop_prop_max"></a>

### `CSS_DROP_PROP_MAX`

`macro` | [include/css.h:1184](../../include/css.h#L1184)

```c
#define CSS_DROP_PROP_MAX
```

---

<a id="css_drop_val_max"></a>

### `CSS_DROP_VAL_MAX`

`macro` | [include/css.h:1185](../../include/css.h#L1185)

```c
#define CSS_DROP_VAL_MAX
```

---

<a id="css_ua_layer"></a>

### `CSS_UA_LAYER`

`macro` | [include/css.h:1219](../../include/css.h#L1219)

```c
#define CSS_UA_LAYER
```

The cascade layer of the browser's own sheet; it styles shadow trees too.

---

<a id="css_user_origin_at"></a>

### `CSS_USER_ORIGIN_AT`

`macro` | [include/css.h:1225](../../include/css.h#L1225)

```c
#define CSS_USER_ORIGIN_AT
```

The at-rule name only the trusted composer writes around an extension's user-origin CSS (insertCSS origin USER, spec/js_adopt.md 6): "@<U+FFFF>user{...}" at the top level of a sheet is the user origin -- its !important beats every author declaration, its normal ones lose to all of them (CSS Cascade 5 section 6.2).

Page text must pass through css_defang_origin first.

---

<a id="css_pseudo_before"></a>

### `CSS_PSEUDO_BEFORE`

`macro` | [include/css.h:1353](../../include/css.h#L1353)

```c
#define CSS_PSEUDO_BEFORE
```

Which generated box css_resolve_pseudo resolves (CSS 2.1 12.1).

---

<a id="css_pseudo_after"></a>

### `CSS_PSEUDO_AFTER`

`macro` | [include/css.h:1354](../../include/css.h#L1354)

```c
#define CSS_PSEUDO_AFTER
```

---

<a id="css_pseudo_placeholder"></a>

### `CSS_PSEUDO_PLACEHOLDER`

`macro` | [include/css.h:1355](../../include/css.h#L1355)

```c
#define CSS_PSEUDO_PLACEHOLDER
```

---

<a id="css_pseudo_backdrop"></a>

### `CSS_PSEUDO_BACKDROP`

`macro` | [include/css.h:1356](../../include/css.h#L1356)

```c
#define CSS_PSEUDO_BACKDROP
```

::placeholder of a text control

---
