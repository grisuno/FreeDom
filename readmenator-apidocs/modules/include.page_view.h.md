# `include/page_view.h`

> Source: [include/page_view.h:1](../../include/page_view.h#L1) | language `h` | coverage 56.2% | [API index](../index.md)

## Contents

- **Structs:** [`pv_run`](#pv_run), [`pv_box_def`](#pv_box_def), [`pv_cont_def`](#pv_cont_def), [`pv_link_entry`](#pv_link_entry), [`pv_links`](#pv_links), [`pv_view`](#pv_view), [`shc_cache`](#shc_cache), [`pv_cq_src`](#pv_cq_src), [`pv_node_ids`](#pv_node_ids), [`pv_text_ext`](#pv_text_ext), [`pv_canvas`](#pv_canvas)
- **Enums:** [`pv_status`](#pv_status), [`pv_kind`](#pv_kind), [`pv_input_type`](#pv_input_type), [`pv_form_method`](#pv_form_method)
- **Type Aliases:** [`kind`](#kind), [`parent_id`](#parent_id), [`parent_id`](#parent_id), [`node`](#node), [`pv_computed`](#pv_computed), [`node`](#node)
- **Functions:** [`declare`](#declare), [`nonzero`](#nonzero), [`resolved`](#resolved), [`policy`](#policy), [`pv_computed_new`](#pv_computed_new), [`pv_computed_new_cached`](#pv_computed_new_cached), [`pv_computed_get`](#pv_computed_get), [`pv_computed_var`](#pv_computed_var), [`pv_computed_pseudo`](#pv_computed_pseudo), [`pv_computed_stamp`](#pv_computed_stamp), [`pv_computed_free`](#pv_computed_free), [`cause`](#cause), [`pv_new`](#pv_new), [`form`](#form), [`pv_set_emphasis`](#pv_set_emphasis), [`default`](#default), [`pv_set_color`](#pv_set_color), [`pv_set_bgcolor`](#pv_set_bgcolor), [`pv_set_text_style`](#pv_set_text_style), [`pv_text_ext_reset`](#pv_text_ext_reset), [`ancestors`](#ancestors), [`pv_set_text_ext`](#pv_set_text_ext), [`pv_set_grad_text`](#pv_set_grad_text), [`run`](#run), [`pv_set_row_span`](#pv_set_row_span), [`pv_set_grid_area`](#pv_set_grid_area), [`pv_set_grid_rows`](#pv_set_grid_rows), [`pv_set_ua_tag`](#pv_set_ua_tag), [`pv_set_cont_box`](#pv_set_cont_box), [`pv_set_grid`](#pv_set_grid), [`pv_set_flex`](#pv_set_flex), [`pv_set_flex_mauto`](#pv_set_flex_mauto), [`pv_set_cont_item`](#pv_set_cont_item), [`pv_set_float_w`](#pv_set_float_w), [`pv_set_float`](#pv_set_float), [`pv_set_box`](#pv_set_box), [`pv_set_box_pct`](#pv_set_box_pct), [`pv_set_box_maxw`](#pv_set_box_maxw), [`pv_set_node_id`](#pv_set_node_id), [`pv_set_block_id`](#pv_set_block_id), [`pv_set_own_box`](#pv_set_own_box), [`pv_set_oof`](#pv_set_oof), [`pv_set_justify_self`](#pv_set_justify_self), [`pv_set_block_node`](#pv_set_block_node), [`pv_set_br_line`](#pv_set_br_line), [`pv_ua_control_def`](#pv_ua_control_def), [`pv_ua_flow_def`](#pv_ua_flow_def), [`pv_cont_count`](#pv_cont_count), [`pv_cont_at`](#pv_cont_at), [`pv_set_input_checked`](#pv_set_input_checked), [`pv_set_input_extent`](#pv_set_input_extent), [`pv_set_input_placeholder`](#pv_set_input_placeholder), [`pv_svg_append_root_attrs`](#pv_svg_append_root_attrs), [`pv_placeholder_color`](#pv_placeholder_color), [`pv_set_input_select_opts`](#pv_set_input_select_opts), [`pv_free`](#pv_free), [`pv_count`](#pv_count), [`pv_at`](#pv_at), [`pv_box_count`](#pv_box_count), [`pv_box_at`](#pv_box_at), [`img_h`](#img_h), [`pv_links_add`](#pv_links_add), [`pv_links_find`](#pv_links_find), [`pv_links_blank_add`](#pv_links_blank_add), [`pv_links_is_blank`](#pv_links_is_blank), [`pv_links_policy_add`](#pv_links_policy_add), [`pv_links_policy`](#pv_links_policy), [`pv_links_copy`](#pv_links_copy), [`pv_links_clear`](#pv_links_clear), [`pv_rebase`](#pv_rebase), [`pv_canvas_find`](#pv_canvas_find), [`pv_canvas_count`](#pv_canvas_count), [`pv_canvas_at`](#pv_canvas_at), [`pv_canvas_clear`](#pv_canvas_clear), [`pv_canvas_src_node`](#pv_canvas_src_node)
- **Macros:** [`PV_ADOPTED_MARK`](#pv_adopted_mark), [`PV_BSHADOW_LAYERS`](#pv_bshadow_layers), [`PV_UA_FLOW_PAD`](#pv_ua_flow_pad), [`PV_UA_FLOW_LEFT`](#pv_ua_flow_left), [`PV_UA_FLOW_RIGHT`](#pv_ua_flow_right), [`PV_UA_FLOW_EM`](#pv_ua_flow_em), [`PV_UA_FLOW_ALL`](#pv_ua_flow_all), [`PV_CAPTION_TOP`](#pv_caption_top), [`PV_CAPTION_BOTTOM`](#pv_caption_bottom), [`PV_MAUTO_LEFT`](#pv_mauto_left), [`PV_MAUTO_RIGHT`](#pv_mauto_right), [`PV_VALIGN_LEN_BASE`](#pv_valign_len_base), [`PV_VALIGN_LEN_MAX`](#pv_valign_len_max), [`PV_VALIGN_LEN`](#pv_valign_len), [`PV_VALIGN_IS_LEN`](#pv_valign_is_len), [`PV_VALIGN_PX`](#pv_valign_px), [`PV_RAISE_BASE`](#pv_raise_base), [`PV_RAISE_MAX`](#pv_raise_max), [`PV_RAISE`](#pv_raise), [`PV_IS_RAISE`](#pv_is_raise), [`PV_RAISE_PX`](#pv_raise_px), [`PV_ITEM_VA_BASE`](#pv_item_va_base), [`PV_ITEM_VA`](#pv_item_va), [`PV_ITEM_VA_OF`](#pv_item_va_of), [`PV_VALIGN_LINE_TOP`](#pv_valign_line_top), [`PV_VALIGN_LINE_BOTTOM`](#pv_valign_line_bottom), [`PV_MAUTO_TOP`](#pv_mauto_top), [`PV_MAUTO_BOTTOM`](#pv_mauto_bottom), [`PV_LEN_UNSET`](#pv_len_unset), [`PV_LEN_AUTO`](#pv_len_auto), [`PV_LEN_END`](#pv_len_end), [`PV_GRID_TRACKS`](#pv_grid_tracks), [`PV_MAX_CONTAINERS`](#pv_max_containers), [`PV_MAX_FLOATS`](#pv_max_floats), [`PV_CONT_DEPTH`](#pv_cont_depth), [`PV_BG_URL_MAX`](#pv_bg_url_max), [`PV_MASK_GEO_N`](#pv_mask_geo_n), [`PV_MINW_MIN_CONTENT`](#pv_minw_min_content), [`PV_MINW_MAX_CONTENT`](#pv_minw_max_content), [`PV_W_MIN_CONTENT`](#pv_w_min_content), [`PV_GAP_WORD_SPACE`](#pv_gap_word_space), [`PV_TABLE_AUTO`](#pv_table_auto), [`PV_TABLE_FIXED`](#pv_table_fixed), [`pv_motion_key`](#pv_motion_key), [`PV_UA_BODY_MARGIN`](#pv_ua_body_margin), [`PV_UA_FIELD_BG`](#pv_ua_field_bg), [`PV_VIEWPORT_MAX`](#pv_viewport_max), [`PV_VIEWPORT`](#pv_viewport), [`PV_VIEWPORT_W`](#pv_viewport_w), [`PV_CQ_MAX`](#pv_cq_max), [`PV_BR_EMPTY`](#pv_br_empty), [`PV_BR_CONT`](#pv_br_cont), [`PV_BR_FLOAT`](#pv_br_float), [`PV_BR_ATOM_SPACE`](#pv_br_atom_space), [`PV_PH_THEME`](#pv_ph_theme), [`PV_PH_HIDDEN`](#pv_ph_hidden), [`PV_FRAME_SCHEME`](#pv_frame_scheme), [`PV_SVG_H_PCT_BASE`](#pv_svg_h_pct_base), [`PV_SVG_H_PCT_MAX`](#pv_svg_h_pct_max), [`PV_SVG_H_IS_PCT`](#pv_svg_h_is_pct), [`PV_SVG_H_PCT_OF`](#pv_svg_h_pct_of), [`PV_FRAME_DEF_W`](#pv_frame_def_w), [`PV_LINK_POLICY`](#pv_link_policy), [`PV_CANVAS_SCHEME`](#pv_canvas_scheme), [`PV_CANVAS_DEF_W`](#pv_canvas_def_w)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class pv_status
    <<enum>> pv_status
    class pv_kind
    <<enum>> pv_kind
    class pv_input_type
    <<enum>> pv_input_type
    class pv_form_method
    <<enum>> pv_form_method
    class kind
    <<type_alias>> kind
    class pv_run
    <<struct>> pv_run
    pv_run : PV_MEDIA_CONTROLS()
    pv_run : PV_MEDIA_AUDIO()
    pv_run : PV_STRUT_BLOCK()
    pv_run : container()
    pv_run : bx_display()
    pv_run : order()
    pv_run : PV_STRUT_OWN_FONT()
    pv_run : itself()
    pv_run : PV_CTL_MAX()
    class parent_id
    <<type_alias>> parent_id
    class pv_box_def
    <<struct>> pv_box_def
    pv_box_def : box()
    pv_box_def : CSS_LEN_UNSET()
    pv_box_def : scale()
    pv_box_def : tree()
    class parent_id
    <<type_alias>> parent_id
    class pv_cont_def
    <<struct>> pv_cont_def
    class node
    <<type_alias>> node
    class pv_link_entry
    <<struct>> pv_link_entry
    class pv_links
    <<struct>> pv_links
    class pv_view
    <<struct>> pv_view
    class shc_cache
    <<struct>> shc_cache
    class pv_cq_src
    <<struct>> pv_cq_src
    class pv_node_ids
    <<struct>> pv_node_ids
    class pv_computed
    <<type_alias>> pv_computed
    class pv_text_ext
    <<struct>> pv_text_ext
    class pv_text_ext_word_spacing
    <<type_alias>> pv_text_ext_word_spacing
    class node
    <<type_alias>> node
    class pv_canvas
    <<struct>> pv_canvas
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_include_page_view_h__PV_W_MIN_CONTENT(["PV_W_MIN_CONTENT"])
    n_include_page_view_h__pv_box_def_box(["pv_box_def.box"])
    n_include_page_view_h__PV_TABLE_FIXED(["PV_TABLE_FIXED"])
    n_include_page_view_h__pv_run_bx_display(["pv_run.bx_display"])
    n_include_box_tree_h__insets["box_tree.insets"]
    n_include_css_h__css_clear["css.css_clear"]
    n_include_css_h__css_style_declared["css.css_style.declared"]
    n_src_shims_font_face_js__settled["font_face.settled"]
    n_include_dom_h__count["dom.count"]
    n_include_dom_h__element["dom.element"]
    n_include_page_view_h__PV_W_MIN_CONTENT --> n_include_page_view_h__pv_box_def_box
    n_include_page_view_h__PV_TABLE_FIXED --> n_include_page_view_h__pv_run_bx_display
    n_include_page_view_h__PV_W_MIN_CONTENT -.-> n_include_box_tree_h__insets
    n_include_page_view_h__PV_W_MIN_CONTENT -.-> n_include_css_h__css_clear
    n_include_page_view_h__PV_W_MIN_CONTENT -.-> n_include_css_h__css_style_declared
    n_include_page_view_h__PV_W_MIN_CONTENT -.-> n_src_shims_font_face_js__settled
    n_include_page_view_h__PV_TABLE_FIXED -.-> n_include_dom_h__count
    n_include_page_view_h__PV_TABLE_FIXED -.-> n_include_dom_h__element
```

## Structs

<a id="pv_run"></a>

### `pv_run`

`struct` | [include/page_view.h:174](../../include/page_view.h#L174)

```c
typedef struct pv_run
```

One inline run in document order. text is owned, NUL-terminated, valid UTF-8 (the alt text for PV_IMAGE, possibly empty). href is owned and NUL-terminated for PV_LINK runs, NULL otherwise. src is owned and NUL-terminated for PV_IMAGE runs (the image URL, data with provenance, never fetched here), NULL otherwise; img_w/img_h carry the declared <img> dimensions in pixels, or -1 when unknown.

An image is never a link, so href and src are never both set. fg_rgb carries the author foreground color (nearest inline style "color:" or <font color>) packed as 0xRRGGBB, or -1 when none/unparseable; it is presentation data the renderer applies only when author CSS is enabled.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`PV_MEDIA_CONTROLS`](#pv_run-pv_media_controls) | macro | 1 when img_h is the element's CSS px height (not an attribute): with a % width it is kept, not scaled |
| [`PV_MEDIA_AUDIO`](#pv_run-pv_media_audio) | macro | pv_run.media: the page asks for the browser's controls |
| [`PV_STRUT_BLOCK`](#pv_run-pv_strut_block) | macro | it is an <audio>: a bar, no picture |
| [`container`](#pv_run-container) | method |  |
| [`bx_display`](#pv_run-bx_display) | method |  |
| [`order`](#pv_run-order) | method |  |
| [`PV_STRUT_OWN_FONT`](#pv_run-pv_strut_own_font) | macro | The strut of the line (CSS 2.1 10.8.1) when the block's font is larger than the run's: its font-size (1/CSS_FONT_ONE of 16px; 0 = none), line-height... |
| [`itself`](#pv_run-itself) | method |  |
| [`PV_CTL_MAX`](#pv_run-pv_ctl_max) | macro |  |

<a id="pv_run-pv_media_controls"></a>

#### `pv_run.PV_MEDIA_CONTROLS`

`macro` | [include/page_view.h:190](../../include/page_view.h#L190)

```c
#define PV_MEDIA_CONTROLS
```

1 when img_h is the element's CSS px height (not an attribute): with a % width it is kept, not scaled

<a id="pv_run-pv_media_audio"></a>

#### `pv_run.PV_MEDIA_AUDIO`

`macro` | [include/page_view.h:191](../../include/page_view.h#L191)

```c
#define PV_MEDIA_AUDIO
```

pv_run.media: the page asks for the browser's controls

<a id="pv_run-pv_strut_block"></a>

#### `pv_run.PV_STRUT_BLOCK`

`macro` | [include/page_view.h:192](../../include/page_view.h#L192)

```c
#define PV_STRUT_BLOCK
```

it is an <audio>: a bar, no picture

<a id="pv_run-container"></a>

#### `pv_run.container`

`method` | [include/page_view.h:295](../../include/page_view.h#L295)

```c
* cont_id groups runs of one container (-1 = none);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `-1` |  | `none` |  |

**Returns:** `* cont_id groups runs of one`

<a id="pv_run-bx_display"></a>

#### `pv_run.bx_display`

`method` | [include/page_view.h:296](../../include/page_view.h#L296)

```c
* bx_display (flex/grid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `grid` | `flex/` |  |  |

**Returns:** `*`

*Called by:* [`PV_TABLE_FIXED`](#pv_table_fixed), [`RD_UA_CONTROL_INK`](include.render_doc.h.md#rd_ua_control_ink)

<a id="pv_run-order"></a>

#### `pv_run.order`

`method` | [include/page_view.h:360](../../include/page_view.h#L360)

```c
* groups the runs of ONE floated element in document order (-1 = not in a float);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `-1` |  | `not in a float` |  |

**Returns:** `* groups the runs of ONE floated element in document`

<a id="pv_run-pv_strut_own_font"></a>

#### `pv_run.PV_STRUT_OWN_FONT`

`macro` | [include/page_view.h:373](../../include/page_view.h#L373)

```c
#define PV_STRUT_OWN_FONT
```

The strut of the line (CSS 2.1 10.8.1) when the block's font is larger than the run's: its font-size (1/CSS_FONT_ONE of 16px; 0 = none), line-height (css_style.line_scale, 0 = normal), family bucket (PV_STRUT_OWN_FONT = the run's font) and @font-face hash.

<a id="pv_run-itself"></a>

#### `pv_run.itself`

`method` | [include/page_view.h:434](../../include/page_view.h#L434)

```c
* by itself (bx_width_cap2);
```

**Returns:** `* by`

<a id="pv_run-pv_ctl_max"></a>

#### `pv_run.PV_CTL_MAX`

`macro` | [include/page_view.h:518](../../include/page_view.h#L518)

```c
#define PV_CTL_MAX
```

---

<a id="pv_box_def"></a>

### `pv_box_def`

`struct` | [include/page_view.h:552](../../include/page_view.h#L552)

```c
typedef struct pv_box_def
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`box`](#pv_box_def-box) | method |  |
| [`CSS_LEN_UNSET`](#pv_box_def-css_len_unset) | method |  |
| [`scale`](#pv_box_def-scale) | method |  |
| [`tree`](#pv_box_def-tree) | method |  |

<a id="pv_box_def-box"></a>

#### `pv_box_def.box`

`method` | [include/page_view.h:570](../../include/page_view.h#L570)

```c
* middle of this box (HTML 15.3.13);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `HTML` |  |  |  |

**Returns:** `* middle of this`

*Called by:* [`PV_W_MIN_CONTENT`](#pv_w_min_content)

<a id="pv_box_def-css_len_unset"></a>

#### `pv_box_def.CSS_LEN_UNSET`

`method` | [include/page_view.h:674](../../include/page_view.h#L674)

```c
* CSS_LEN_UNSET (unset) / CSS_LEN_AUTO. z_index is signed, or CSS_LEN_UNSET. v1 * paints only position:relative (an in-flow offset, reader-safe);
```

**Returns:** `*`

*Called by:* [`RD_UA_CONTROL_INK`](include.render_doc.h.md#rd_ua_control_ink)

<a id="pv_box_def-scale"></a>

#### `pv_box_def.scale`

`method` | [include/page_view.h:749](../../include/page_view.h#L749)

```c
* scale(1)) and rotate in whole degrees (transform_rotate);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `1` |  |  |  |

**Returns:** `*`

<a id="pv_box_def-tree"></a>

#### `pv_box_def.tree`

`method` | [include/page_view.h:797](../../include/page_view.h#L797)

```c
* box tree (a mask covers its whole subtree);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `subtree` | `a mask covers its whole` |  |  |

**Returns:** `* box`

*Called by:* [`EXIT_USAGE`](src.freedom.c.md#exit_usage)

---

<a id="pv_cont_def"></a>

### `pv_cont_def`

`struct` | [include/page_view.h:893](../../include/page_view.h#L893)

```c
typedef struct pv_cont_def
```

table-layout: fixed on a table of declared width (CSS 2.1 17.5.2.1)

---

<a id="pv_link_entry"></a>

### `pv_link_entry`

`struct` | [include/page_view.h:948](../../include/page_view.h#L948)

```c
typedef struct pv_link_entry
```

The hyperlink of the elements a click can land on without a text run: pictures and boxes.

---

<a id="pv_links"></a>

### `pv_links`

`struct` | [include/page_view.h:952](../../include/page_view.h#L952)

```c
typedef struct pv_links
```

---

<a id="pv_view"></a>

### `pv_view`

`struct` | [include/page_view.h:963](../../include/page_view.h#L963)

```c
typedef struct pv_view
```

---

<a id="shc_cache"></a>

### `shc_cache`

`struct` | [include/page_view.h:1063](../../include/page_view.h#L1063)

```c
struct shc_cache;
```

As pv_build_styled, but the parsed stylesheet comes from *sheets (spec/sheet_cache.md): a derivation whose CSS text, @media inputs and root attributes are byte-identical to the previous one skips the parse. sheets == NULL is pv_build_styled exactly.

The produced view is the same either way; the cache is owned by the caller and must outlive the call only.

---

<a id="pv_cq_src"></a>

### `pv_cq_src`

`struct` | [include/page_view.h:1074](../../include/page_view.h#L1074)

```c
typedef struct pv_cq_src
```

Query-container widths for @container (spec/css_mq.md, "Container queries con layout").

The caller supplies width(): the laid-out BORDER-box width in px of an element, or -1 when unknown. The build reports back the containers it met -- node, the horizontal padding+border it subtracted, and the content width it evaluated * with (-1 = unknown) -- so the caller can tell when a later layout changed one. define PV_CQ_MAX 256

---

<a id="pv_node_ids"></a>

### `pv_node_ids`

`struct` | [include/page_view.h:1094](../../include/page_view.h#L1094)

```c
typedef struct pv_node_ids
```

Element identity for a LIVE document (spec/page_view.md "Los ids de la vista son handles del DOM vivo"): id_of returns the handle the caller's DOM index gives a native element, or DOM_NODE_NONE.

Every node id the view carries is then that handle instead of the element's document ordinal.

---

<a id="pv_text_ext"></a>

### `pv_text_ext`

`struct` | [include/page_view.h:1244](../../include/page_view.h#L1244)

```c
typedef struct pv_text_ext
```

The author text-presentation extensions of one run, resolved from the nearest ancestor that sets each field (they all inherit in CSS).

The 20+ fields used to be positional parameters of pv_set_text_ext -- a signature that grew with every property batch; the struct is the contract now. list_style is resolved here too but is NOT a run field: page_view bakes the <li> marker into the run text (structure), so pv_set_text_ext ignores it. Initialise with pv_text_ext_reset (every field to its "unset" sentinel), then set what the caller resolved.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`word_spacing`](#pv_text_ext-word_spacing) | type_alias | The author text-presentation extensions of one run, resolved from the nearest ancestor that sets each field (they all inherit in CSS). |

<a id="pv_text_ext-word_spacing"></a>

#### `pv_text_ext.word_spacing`

`type_alias` | [include/page_view.h:1244](../../include/page_view.h#L1244)

```c
typedef struct pv_text_ext { int font_family, text_transform, letter_spacing, word_spacing;
```

The author text-presentation extensions of one run, resolved from the nearest ancestor that sets each field (they all inherit in CSS).

The 20+ fields used to be positional parameters of pv_set_text_ext -- a signature that grew with every property batch; the struct is the contract now. list_style is resolved here too but is NOT a run field: page_view bakes the <li> marker into the run text (structure), so pv_set_text_ext ignores it. Initialise with pv_text_ext_reset (every field to its "unset" sentinel), then set what the caller resolved.

---

<a id="pv_canvas"></a>

### `pv_canvas`

`struct` | [include/page_view.h:1544](../../include/page_view.h#L1544)

```c
typedef struct pv_canvas
```

One canvas bitmap: premultiplied ARGB32, stride == w*4, data owned.

---

## Enums

<a id="pv_status"></a>

### `pv_status`

`enum` | [include/page_view.h:40](../../include/page_view.h#L40)

```c
typedef enum pv_status
```

---

<a id="pv_kind"></a>

### `pv_kind`

`enum` | [include/page_view.h:122](../../include/page_view.h#L122)

```c
typedef enum pv_kind
```

---

<a id="pv_input_type"></a>

### `pv_input_type`

`enum` | [include/page_view.h:138](../../include/page_view.h#L138)

```c
typedef enum pv_input_type
```

Class of a PV_INPUT control.

Drives how the GUI paints and submits it. Unknown input types collapse to PV_IN_TEXT (a one-line editable box).

---

<a id="pv_form_method"></a>

### `pv_form_method`

`enum` | [include/page_view.h:159](../../include/page_view.h#L159)

```c
typedef enum pv_form_method
```

Form method carried on a PV_INPUT run (denormalised from the owning <form>).

---

## Type Aliases

<a id="kind"></a>

### `kind`

`type_alias` | [include/page_view.h:174](../../include/page_view.h#L174)

```c
typedef struct pv_run { pv_kind kind;
```

One inline run in document order. text is owned, NUL-terminated, valid UTF-8 (the alt text for PV_IMAGE, possibly empty). href is owned and NUL-terminated for PV_LINK runs, NULL otherwise. src is owned and NUL-terminated for PV_IMAGE runs (the image URL, data with provenance, never fetched here), NULL otherwise; img_w/img_h carry the declared <img> dimensions in pixels, or -1 when unknown.

An image is never a link, so href and src are never both set. fg_rgb carries the author foreground color (nearest inline style "color:" or <font color>) packed as 0xRRGGBB, or -1 when none/unparseable; it is presentation data the renderer applies only when author CSS is enabled.

---

<a id="parent_id"></a>

### `parent_id`

`type_alias` | [include/page_view.h:551](../../include/page_view.h#L551)

```c
typedef struct pv_box_def { int parent_id;
```

pv_box_def.box_w_intrinsic: width:min-content (Sizing 3 5.1)

---

<a id="parent_id"></a>

### `parent_id`

`type_alias` | [include/page_view.h:893](../../include/page_view.h#L893)

```c
typedef struct pv_cont_def { int parent_id;
```

table-layout: fixed on a table of declared width (CSS 2.1 17.5.2.1)

---

<a id="node"></a>

### `node`

`type_alias` | [include/page_view.h:948](../../include/page_view.h#L948)

```c
typedef struct pv_link_entry { dom_node_id node;
```

The hyperlink of the elements a click can land on without a text run: pictures and boxes.

---

<a id="pv_computed"></a>

### `pv_computed`

`type_alias` | [include/page_view.h:1110](../../include/page_view.h#L1110)

```c
typedef struct pv_computed pv_computed;
```

getComputedStyle bridge (spec/js_computed_style.md).

A pv_computed retains the parsed sheet of a document so single elements can be resolved with the full cascade (author sheets, inheritance, capas, !important) long after pv_build_styled has dropped its own. It is a snapshot of the document's CSS: rebuild it when the tree mutates. NULL on a document with no root or on OOM.

---

<a id="node"></a>

### `node`

`type_alias` | [include/page_view.h:1544](../../include/page_view.h#L1544)

```c
typedef struct pv_canvas { int32_t node;
```

One canvas bitmap: premultiplied ARGB32, stride == w*4, data owned.

---

## Functions

<a id="declare"></a>

### `declare`

`function` | [include/page_view.h:1006](../../include/page_view.h#L1006)

```c
* margin the author did not declare (px or %), 0 on a declared side (the body's * own box, or nothing for 0, owns it). Order top, right, bottom, left. Pure. */ void pv_root_insets(const css_style *bod
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `or` | `px %` |  |  |

**Returns:** `* margin the author did not`

---

<a id="nonzero"></a>

### `nonzero`

`function` | [include/page_view.h:1018](../../include/page_view.h#L1018)

```c
* when nonzero (JS allowed for this page) the <noscript> subtree is suppressed. */ pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `page` | `JS allowed for this` |  |  |

**Returns:** `* when`

---

<a id="resolved"></a>

### `resolved`

`function` | [include/page_view.h:1025](../../include/page_view.h#L1025)

```c
* author CSS is still resolved (the presentation layer decides whether to apply it). * pv_build_ex is pv_build_full with reader == 0 and prefers_dark == 0. */ pv_status pv_build_full(const hp_document
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `it` | `the presentation layer decides whether to apply` |  |  |

**Returns:** `* author CSS is still`

---

<a id="policy"></a>

### `policy`

`function` | [include/page_view.h:1033](../../include/page_view.h#L1033)

```c
* TRUSTED parent under full network policy (spec/tab.md §8) -- page_view stays * pure and never fetches. The external text precedes the document's own <style> * blocks in the parsed sheet (document-or
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/tab. §8` |  |  |

**Returns:** `* TRUSTED parent under full network`

*Called by:* [`EXIT_USAGE`](src.freedom.c.md#exit_usage)

---

<a id="pv_computed_new"></a>

### `pv_computed_new`

`function` | [include/page_view.h:1111](../../include/page_view.h#L1111)

```c
pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css, size_t extern_len, int viewport_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `prefers_dark` | `int` |  |  |
| `extern_css` | `char *` |  |  |
| `extern_len` | `size_t` |  |  |
| `viewport_w` | `int` |  |  |

**Returns:** `pv_computed *`

---

<a id="pv_computed_new_cached"></a>

### `pv_computed_new_cached`

`function` | [include/page_view.h:1114](../../include/page_view.h#L1114)

```c
pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark, const char *extern_css, size_t extern_len, int viewport_w, struct shc_cache *sheets);
```

As pv_computed_new, sharing the parsed sheet with *sheets (NULL == pv_computed_new).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `prefers_dark` | `int` |  |  |
| `extern_css` | `char *` |  |  |
| `extern_len` | `size_t` |  |  |
| `viewport_w` | `int` |  |  |
| `sheets` | `struct shc_cache *` |  |  |

**Returns:** `pv_computed *`

---

<a id="pv_computed_get"></a>

### `pv_computed_get`

`function` | [include/page_view.h:1122](../../include/page_view.h#L1122)

```c
int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st, double *font_px, int *inherited_color, int *item);
```

Resolves native_el (a dom_native_node pointer of the SAME document) into *st; when non-NULL, *font_px receives its computed font-size and *inherited_color the nearest ancestor's declared color (-1 = none).

0 on success, -1 on a NULL argument, a non-element node or OOM (outputs untouched).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pc` | `pv_computed *` |  |  |
| `native_el` | `void *` |  |  |
| `st` | `css_style *` |  |  |
| `font_px` | `double *` |  |  |
| `inherited_color` | `int *` |  |  |
| `item` | `int *` |  |  |

**Returns:** `int`

---

<a id="pv_computed_var"></a>

### `pv_computed_var`

`function` | [include/page_view.h:1127](../../include/page_view.h#L1127)

```c
int pv_computed_var(pv_computed *pc, const void *native_el, const char *name, char *out, size_t cap);
```

The computed value of the custom property `name` ("--x") of native_el, var() substituted.

Its length; 0 when it has none; -1 on a bad argument, OOM or an out too small.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pc` | `pv_computed *` |  |  |
| `native_el` | `void *` |  |  |
| `name` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="pv_computed_pseudo"></a>

### `pv_computed_pseudo`

`function` | [include/page_view.h:1131](../../include/page_view.h#L1131)

```c
int pv_computed_pseudo(pv_computed *pc, const void *native_el, int which, css_style *st, double *font_px, int *inherited_color);
```

The style of the element's `which` (CSS_PSEUDO_*) pseudo-element, what it inherits from the element included.

0, or -1 as pv_computed_get.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pc` | `pv_computed *` |  |  |
| `native_el` | `void *` |  |  |
| `which` | `int` |  |  |
| `st` | `css_style *` |  |  |
| `font_px` | `double *` |  |  |
| `inherited_color` | `int *` |  |  |

**Returns:** `int`

---

<a id="pv_computed_stamp"></a>

### `pv_computed_stamp`

`function` | [include/page_view.h:1135](../../include/page_view.h#L1135)

```c
void pv_computed_stamp(pv_computed *pc, uint64_t stamp);
```

Says which tree and element states the next reads are about: a new stamp drops the styles kept.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pc` | `pv_computed *` |  |  |
| `stamp` | `uint64_t` |  |  |

---

<a id="pv_computed_free"></a>

### `pv_computed_free`

`function` | [include/page_view.h:1137](../../include/page_view.h#L1137)

```c
void pv_computed_free(pv_computed *pc);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pc` | `pv_computed *` |  |  |

---

<a id="cause"></a>

### `cause`

`function` | [include/page_view.h:1141](../../include/page_view.h#L1141)

```c
* cause (spec/css_drops.md). Builds no view and changes nothing -- it exists so * "what is this page's CSS losing?" is a measurement instead of a grep over the * dispatch, which sees property names on
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/css_drops.` |  |  |

**Returns:** `*`

---

<a id="pv_new"></a>

### `pv_new`

`function` | [include/page_view.h:1153](../../include/page_view.h#L1153)

```c
pv_view *pv_new(void);
```

Allocates an empty view (used by the IPC deserialiser to rebuild a view on the receiving side).

Returns NULL on allocation failure.

**Returns:** `pv_view *`

---

<a id="form"></a>

### `form`

`function` | [include/page_view.h:1172](../../include/page_view.h#L1172)

```c
* form (-1 if none);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `none` | `-1 if` |  |  |

**Returns:** `*`

---

<a id="pv_set_emphasis"></a>

### `pv_set_emphasis`

`function` | [include/page_view.h:1204](../../include/page_view.h#L1204)

```c
void pv_set_emphasis(pv_view *v, int bold, int italic);
```

Sets the inline emphasis flags (bold from <b>/<strong>/<th>, italic from <i>/<em>) on the most recently appended run.

No-op on an empty or NULL view. Both append helpers default a new run to bold=0, italic=0. Emphasis is structure (which glyph weight/slant), not author styling, so it is carried by default and is not gated by caps.css.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `bold` | `int` |  |  |
| `italic` | `int` |  |  |

---

<a id="default"></a>

### `default`

`function` | [include/page_view.h:1209](../../include/page_view.h#L1209)

```c
* structure is carried by default (not gated by caps.css). */ void pv_set_indent(pv_view *v, int indent);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `not gated by caps.` |  |  |

**Returns:** `* structure is carried by`

---

<a id="pv_set_color"></a>

### `pv_set_color`

`function` | [include/page_view.h:1212](../../include/page_view.h#L1212)

```c
void pv_set_color(pv_view *v, int fg_rgb);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `fg_rgb` | `int` |  |  |

---

<a id="pv_set_bgcolor"></a>

### `pv_set_bgcolor`

`function` | [include/page_view.h:1219](../../include/page_view.h#L1219)

```c
void pv_set_bgcolor(pv_view *v, int bg_rgb);
```

Sets the author background-color (packed 0xRRGGBB, or -1 for none) on the most recently appended run.

No-op when the view is empty or NULL. Both append helpers default a new run's bg_rgb to -1. background-color does not inherit in CSS; in this flat model pv_build resolves it from the nearest ancestor that sets one, so a block's background shows behind its text runs.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `bg_rgb` | `int` |  |  |

---

<a id="pv_set_text_style"></a>

### `pv_set_text_style`

`function` | [include/page_view.h:1228](../../include/page_view.h#L1228)

```c
void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);
```

Sets the author text presentation (text_align as a css_align, font_scale as a font-size percent or 0, font_abs as 1 when that percent is of the 16px root, line_scale as a line-height percent or 0, text_decoration as an OR of CSS_DECO_* / 0 none / -1 unset) on the most recently appended run.

No-op on an empty or NULL view. The append helpers default text_align/font_scale/ font_abs/line_scale to 0 and text_decoration to -1. Like author colors, render_doc applies these only with caps.css.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `text_align` | `int` |  |  |
| `font_scale` | `int` |  |  |
| `font_abs` | `int` |  |  |
| `line_scale` | `int` |  |  |
| `text_decoration` | `int` |  |  |

---

<a id="pv_text_ext_reset"></a>

### `pv_text_ext_reset`

`function` | [include/page_view.h:1299](../../include/page_view.h#L1299)

```c
void pv_text_ext_reset(pv_text_ext *e);
```

Initialises every field of *e to its "unset" sentinel.

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `pv_text_ext *` |  |  |

---

<a id="ancestors"></a>

### `ancestors`

`function` | [include/page_view.h:1304](../../include/page_view.h#L1304)

```c
* itself by walking its ancestors (css_visibility, 0 = unset). * * An explicit value on the run WINS over the box stack in both directions: that is * what makes `visibility` inherited-but-overridable,
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `0` |  | `unset` |  |

**Returns:** `* itself by walking its`

---

<a id="pv_set_text_ext"></a>

### `pv_set_text_ext`

`function` | [include/page_view.h:1314](../../include/page_view.h#L1314)

```c
void pv_set_text_ext(pv_view *v, const pv_text_ext *e);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `e` | `pv_text_ext *` |  |  |

---

<a id="pv_set_grad_text"></a>

### `pv_set_grad_text`

`function` | [include/page_view.h:1320](../../include/page_view.h#L1320)

```c
void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4);
```

Sets the gradient-text fill (grad_text_*) verbatim on the most recently appended run. n < 2 is a no-op (no gradient).

Used by the IPC read path, which receives the already-resolved fields; the build path engages gradient text through pv_set_text_ext's bg-clip:text + transparent-fill rule.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `n` | `int` |  |  |
| `angle` | `int` |  |  |
| `c4` | `int *` |  |  |

---

<a id="run"></a>

### `run`

`function` | [include/page_view.h:1323](../../include/page_view.h#L1323)

```c
* run (cont_id, the bx_display, the parsed gap/justify/cols, plus flex-wrap/ * row-gap/align-items). No-op on an empty or NULL view. Both append helpers * default cont_id to -1 (no container), cont_wr
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bx_display` | `the` |  |  |
| `cols` | `the parsed gap/justify/` |  |  |
| `items` | `plus flex-wrap/ * row-gap/align-` |  |  |

**Returns:** `*`

---

<a id="pv_set_row_span"></a>

### `pv_set_row_span`

`function` | [include/page_view.h:1336](../../include/page_view.h#L1336)

```c
void pv_set_row_span(pv_view *v, int row_span);
```

Sets the container's grid track sizes and this run's ITEM column span on the most recently appended run (2026-07-11). col_w points at up to PV_GRID_TRACKS encoded sizes (0 auto / >0 px / <0 fr x100; NULL or n <= 0 leaves all-auto); col_span is the item's `grid-column: span N` (<= 0 = 1).

No-op on an empty or NULL view. The append helpers default everything to 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `row_span` | `int` |  |  |

---

<a id="pv_set_grid_area"></a>

### `pv_set_grid_area`

`function` | [include/page_view.h:1340](../../include/page_view.h#L1340)

```c
void pv_set_grid_area(pv_view *v, int row_start, int col_start);
```

Sets the last run's RESOLVED named-grid cell (-1, -1 = auto-placed).

See spec/grid_areas.md; the name matching happens in pv_build, never downstream.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `row_start` | `int` |  |  |
| `col_start` | `int` |  |  |

---

<a id="pv_set_grid_rows"></a>

### `pv_set_grid_rows`

`function` | [include/page_view.h:1341](../../include/page_view.h#L1341)

```c
void pv_set_grid_rows(pv_view *v, int grid_rows);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `grid_rows` | `int` |  |  |

---

<a id="pv_set_ua_tag"></a>

### `pv_set_ua_tag`

`function` | [include/page_view.h:1346](../../include/page_view.h#L1346)

```c
void pv_set_ua_tag(pv_view *v, int ua_tag);
```

Sets the last run's ua_tag (a bx_ua_tag code: the user-agent box identity of its nearest block-level ancestor).

Out-of-range values fail closed to BX_UA_NONE, i.e. no user-agent margin. No-op on an empty view. spec/box_style.md 4d.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `ua_tag` | `int` |  |  |

---

<a id="pv_set_cont_box"></a>

### `pv_set_cont_box`

`function` | [include/page_view.h:1350](../../include/page_view.h#L1350)

```c
void pv_set_cont_box(pv_view *v, int cont_box_id);
```

Sets the last run's cont_box_id (the box enclosing its container's items; -1 = none).

No-op on an empty view.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `cont_box_id` | `int` |  |  |

---

<a id="pv_set_grid"></a>

### `pv_set_grid`

`function` | [include/page_view.h:1351](../../include/page_view.h#L1351)

```c
void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `col_w` | `int *` |  |  |
| `n` | `int` |  |  |
| `col_span` | `int` |  |  |

---

<a id="pv_set_flex"></a>

### `pv_set_flex`

`function` | [include/page_view.h:1359](../../include/page_view.h#L1359)

```c
void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int flex_align_self);
```

Stage 3: sets the flex per-item values on the most recently appended run — the ITEM's resolved grow/shrink (x100, -1 unset), basis (px / CSS_LEN_AUTO / CSS_LEN_UNSET), order (CSS_LEN_UNSET unset) and align-self (css_align_kw, 0 unset), plus the CONTAINER's flex-direction (css_flex_direction, 0 unset -> row).

No-op on an empty or NULL view. The append helpers default them to the unset sentinels.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `flex_grow` | `int` |  |  |
| `flex_shrink` | `int` |  |  |
| `flex_basis` | `int` |  |  |
| `flex_order` | `int` |  |  |
| `flex_direction` | `int` |  |  |
| `flex_align_self` | `int` |  |  |

---

<a id="pv_set_flex_mauto"></a>

### `pv_set_flex_mauto`

`function` | [include/page_view.h:1362](../../include/page_view.h#L1362)

```c
void pv_set_flex_mauto(pv_view *v, int mauto);
```

Stamps the last run's PV_MAUTO_* bits (other bits dropped).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `mauto` | `int` |  |  |

---

<a id="pv_set_cont_item"></a>

### `pv_set_cont_item`

`function` | [include/page_view.h:1366](../../include/page_view.h#L1366)

```c
void pv_set_cont_item(pv_view *v, int cont_item);
```

Sets the container-item ordinal on the most recently appended run (-1 = none).

No-op on an empty or NULL view; the append helpers default cont_item to -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `cont_item` | `int` |  |  |

---

<a id="pv_set_float_w"></a>

### `pv_set_float_w`

`function` | [include/page_view.h:1377](../../include/page_view.h#L1377)

```c
void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int float_obox);
```

Stamps the float founder's own declared width halves (pv_run.float_w) on the most recently appended run.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `float_w` | `int` |  |  |
| `float_w_pct` | `int` |  |  |
| `float_box` | `int` |  |  |
| `float_ow` | `int` |  |  |
| `float_ow_pct` | `int` |  |  |
| `float_obox` | `int` |  |  |

---

<a id="pv_set_float"></a>

### `pv_set_float`

`function` | [include/page_view.h:1380](../../include/page_view.h#L1380)

```c
void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int float_mr, int float_mr_pct, int float_oid, int float_oside, int float_oml, int float_oml_pct, int float_omr, int float_omr_pct)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `float_side` | `int` |  |  |
| `float_id` | `int` |  |  |
| `float_clear` | `int` |  |  |
| `float_ml` | `int` |  |  |
| `float_ml_pct` | `int` |  |  |
| `float_mr` | `int` |  |  |
| `float_mr_pct` | `int` |  |  |
| `float_oid` | `int` |  |  |
| `float_oside` | `int` |  |  |
| `float_oml` | `int` |  |  |
| `float_oml_pct` | `int` |  |  |
| `float_omr` | `int` |  |  |
| `float_omr_pct` | `int` |  |  |

---

<a id="pv_set_box"></a>

### `pv_set_box`

`function` | [include/page_view.h:1390](../../include/page_view.h#L1390)

```c
void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);
```

Sets the author box model on the most recently appended run (left/right insets, width cap, centered flag, and top/bottom margin overrides in px; box_mt/box_mb may be PV_LEN_UNSET).

No-op on an empty or NULL view. The append helpers default box_l/r/w/center to 0 and box_mt/box_mb to PV_LEN_UNSET.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `box_l` | `int` |  |  |
| `box_r` | `int` |  |  |
| `box_w` | `int` |  |  |
| `box_center` | `int` |  |  |
| `box_mt` | `int` |  |  |
| `box_mb` | `int` |  |  |

---

<a id="pv_set_box_pct"></a>

### `pv_set_box_pct`

`function` | [include/page_view.h:1396](../../include/page_view.h#L1396)

```c
void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);
```

Sets the symbolic percentage width cap (per-mille, 0 = none; Hito 32) on the most recently appended run.

No-op on an empty or NULL view; the append helpers default box_w_pct to 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `box_w_pct` | `int` |  |  |
| `box_l_pct` | `int` |  |  |
| `box_r_pct` | `int` |  |  |
| `box_mt_pct` | `int` |  |  |
| `box_mb_pct` | `int` |  |  |

---

<a id="pv_set_box_maxw"></a>

### `pv_set_box_maxw`

`function` | [include/page_view.h:1401](../../include/page_view.h#L1401)

```c
void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);
```

Sets the max-width cap (px half, 0 = none; per-mille half, 0 = none) on the most recently appended run.

No-op on an empty or NULL view; appends default to 0/0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `box_mw` | `int` |  |  |
| `box_mw_pct` | `int` |  |  |

---

<a id="pv_set_node_id"></a>

### `pv_set_node_id`

`function` | [include/page_view.h:1406](../../include/page_view.h#L1406)

```c
void pv_set_node_id(pv_view *v, dom_node_id node_id);
```

Keystone (Stage 0) setter for the most recently appended run: the dom_node_id of the source element.

No-op on an empty or NULL view; the append helpers default node_id to DOM_NODE_NONE.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `node_id` | `dom_node_id` |  |  |

---

<a id="pv_set_block_id"></a>

### `pv_set_block_id`

`function` | [include/page_view.h:1411](../../include/page_view.h#L1411)

```c
void pv_set_block_id(pv_view *v, int block_id);
```

Box engine (Hito 23b-8) setter for the most recently appended run: the block_id of the box-carrying block it belongs to (-1 = none).

No-op on an empty or NULL view; the append helpers default block_id to -1. The box's decoration is on pv_box_def.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `block_id` | `int` |  |  |

---

<a id="pv_set_own_box"></a>

### `pv_set_own_box`

`function` | [include/page_view.h:1415](../../include/page_view.h#L1415)

```c
void pv_set_own_box(pv_view *v, int box_id);
```

Records the replaced element's own box def index on the last appended run.

See pv_run.own_box_id for why this is separate from pv_set_block_id.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `box_id` | `int` |  |  |

---

<a id="pv_set_oof"></a>

### `pv_set_oof`

`function` | [include/page_view.h:1419](../../include/page_view.h#L1419)

```c
void pv_set_oof(pv_view *v, int oof);
```

Records out-of-flow subtree membership on the last appended run (see pv_run.oof_subtree).

No-op on an empty or NULL view.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `oof` | `int` |  |  |

---

<a id="pv_set_justify_self"></a>

### `pv_set_justify_self`

`function` | [include/page_view.h:1422](../../include/page_view.h#L1422)

```c
void pv_set_justify_self(pv_view *v, int justify_self);
```

Sets the last appended run's justify_self (see pv_run.justify_self).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `justify_self` | `int` |  |  |

---

<a id="pv_set_block_node"></a>

### `pv_set_block_node`

`function` | [include/page_view.h:1425](../../include/page_view.h#L1425)

```c
void pv_set_block_node(pv_view *v, dom_node_id id);
```

Sets the last appended run's block_node (see pv_run.block_node).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `id` | `dom_node_id` |  |  |

---

<a id="pv_set_br_line"></a>

### `pv_set_br_line`

`function` | [include/page_view.h:1439](../../include/page_view.h#L1439)

```c
void pv_set_br_line(pv_view *v, int br_line);
```

Sets the last appended run's PV_BR_* flags (see pv_run.br_line); other bits are dropped.

No-op on an empty or NULL view.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `br_line` | `int` |  |  |

---

<a id="pv_ua_control_def"></a>

### `pv_ua_control_def`

`function` | [include/page_view.h:1449](../../include/page_view.h#L1449)

```c
void pv_ua_control_def(pv_input_type type, dom_node_id node, pv_box_def *out);
```

The box the user agent's sheet alone gives a form control of this type: no value of the author's (what a page rendered without author CSS shows).

PV_IN_HIDDEN gives a bare block box.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `type` | `pv_input_type` |  |  |
| `node` | `dom_node_id` |  |  |
| `out` | `pv_box_def *` |  |  |

---

<a id="pv_ua_flow_def"></a>

### `pv_ua_flow_def`

`function` | [include/page_view.h:1451](../../include/page_view.h#L1451)

```c
void pv_ua_flow_def(int flow, dom_node_id node, pv_box_def *out);
```

The box of a list, quote or dd as the user agent's sheet alone draws it; flow = PV_UA_FLOW_*.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `flow` | `int` |  |  |
| `node` | `dom_node_id` |  |  |
| `out` | `pv_box_def *` |  |  |

---

<a id="pv_cont_count"></a>

### `pv_cont_count`

`function` | [include/page_view.h:1459](../../include/page_view.h#L1459)

```c
size_t pv_cont_count(const pv_view *v);
```

pv_cont_count is v->ncont (0 when v is NULL); pv_cont_at returns conts[i] (i == a cont_id) or NULL when out of range / NULL view.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

**Returns:** `size_t`

---

<a id="pv_cont_at"></a>

### `pv_cont_at`

`function` `const` | [include/page_view.h:1460](../../include/page_view.h#L1460)

```c
const pv_cont_def *pv_cont_at(const pv_view *v, size_t i);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `pv_cont_def *`

---

<a id="pv_set_input_checked"></a>

### `pv_set_input_checked`

`function` | [include/page_view.h:1464](../../include/page_view.h#L1464)

```c
void pv_set_input_checked(pv_view *v, int checked);
```

Sets the input's checked state (-1 n/a, 0 unchecked, 1 checked) on the most recently appended run.

No-op on an empty or NULL view.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `checked` | `int` |  |  |

---

<a id="pv_set_input_extent"></a>

### `pv_set_input_extent`

`function` | [include/page_view.h:1468](../../include/page_view.h#L1468)

```c
void pv_set_input_extent(pv_view *v, int cols, int rows);
```

Sets the last run's ph_color (PV_PH_THEME, PV_PH_HIDDEN or 0xRRGGBB).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `cols` | `int` |  |  |
| `rows` | `int` |  |  |

---

<a id="pv_set_input_placeholder"></a>

### `pv_set_input_placeholder`

`function` | [include/page_view.h:1469](../../include/page_view.h#L1469)

```c
void pv_set_input_placeholder(pv_view *v, int ph_color);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `ph_color` | `int` |  |  |

---

<a id="pv_svg_append_root_attrs"></a>

### `pv_svg_append_root_attrs`

`function` | [include/page_view.h:1475](../../include/page_view.h#L1475)

```c
char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);
```

Appends attrs (e.g.

` stroke="#ff0000"`) to the END of the root <svg> start tag of markup[0,len): the SVG parser applies attributes in order, so the CSS value the cascade resolved wins over the author's attribute, as CSS does. A new NUL-terminated string (caller frees) with its length in *out_len, or NULL on OOM or when markup has no start tag. Pure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `markup` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `attrs` | `char *` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="pv_placeholder_color"></a>

### `pv_placeholder_color`

`function` | [include/page_view.h:1478](../../include/page_view.h#L1478)

```c
int pv_placeholder_color(const css_style *ph);
```

ph_color for a resolved ::placeholder style (pure).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ph` | `css_style *` |  |  |

**Returns:** `int`

---

<a id="pv_set_input_select_opts"></a>

### `pv_set_input_select_opts`

`function` | [include/page_view.h:1482](../../include/page_view.h#L1482)

```c
void pv_set_input_select_opts(pv_view *v, const char *select_opts);
```

Sets the <select> options string ("opt||label||opt||label") on the most recently appended run, taking an owned copy.

No-op on a NULL view or empty cap.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `select_opts` | `char *` |  |  |

---

<a id="pv_free"></a>

### `pv_free`

`function` | [include/page_view.h:1485](../../include/page_view.h#L1485)

```c
void pv_free(pv_view *v);
```

Idempotent; safe on NULL and safe to call twice.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

---

<a id="pv_count"></a>

### `pv_count`

`function` | [include/page_view.h:1488](../../include/page_view.h#L1488)

```c
size_t pv_count(const pv_view *v);
```

Read accessors.

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

**Returns:** `size_t`

---

<a id="pv_at"></a>

### `pv_at`

`function` `const` | [include/page_view.h:1489](../../include/page_view.h#L1489)

```c
const pv_run *pv_at(const pv_view *v, size_t i);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `pv_run *`

---

<a id="pv_box_count"></a>

### `pv_box_count`

`function` | [include/page_view.h:1493](../../include/page_view.h#L1493)

```c
size_t pv_box_count(const pv_view *v);
```

Box tree accessors (Step D). pv_box_count is the number of box definitions; pv_box_at returns boxes[i] (i == a block_id) or NULL when out of range / NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

**Returns:** `size_t`

---

<a id="pv_box_at"></a>

### `pv_box_at`

`function` `const` | [include/page_view.h:1494](../../include/page_view.h#L1494)

```c
const pv_box_def *pv_box_at(const pv_view *v, size_t i);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `pv_box_def *`

---

<a id="img_h"></a>

### `img_h`

`function` | [include/page_view.h:1504](../../include/page_view.h#L1504)

```c
* img_h (a px height, or -1 unset) is above the base. */ #define PV_SVG_H_PCT_BASE (-1000000) #define PV_SVG_H_PCT_MAX 100000 /* 10000 %: past it the marker would not round-trip */ #define PV_SVG_H_IS
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `height` | `a px` |  |  |
| `unset` | `or -1` |  |  |

**Returns:** `*`

---

<a id="pv_links_add"></a>

### `pv_links_add`

`function` | [include/page_view.h:1517](../../include/page_view.h#L1517)

```c
int pv_links_add(pv_links *l, dom_node_id node, int32_t href);
```

Says that [`node`](#node) belongs to the hyperlink of that index.

0, or -1 (bad index, table full).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pv_links *` |  |  |
| `node` | `dom_node_id` |  |  |
| `href` | `int32_t` |  |  |

**Returns:** `int`

---

<a id="pv_links_find"></a>

### `pv_links_find`

`function` `const` | [include/page_view.h:1519](../../include/page_view.h#L1519)

```c
const char *pv_links_find(const pv_links *l, dom_node_id node);
```

The href [`node`](#node) navigates to, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pv_links *` |  |  |
| `node` | `dom_node_id` |  |  |

**Returns:** `char *`

---

<a id="pv_links_blank_add"></a>

### `pv_links_blank_add`

`function` | [include/page_view.h:1521](../../include/page_view.h#L1521)

```c
int pv_links_blank_add(pv_links *l, int32_t href);
```

A link to that href asks for a new window (its target is _blank or a name no frame answers to).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pv_links *` |  |  |
| `href` | `int32_t` |  |  |

**Returns:** `int`

---

<a id="pv_links_is_blank"></a>

### `pv_links_is_blank`

`function` | [include/page_view.h:1522](../../include/page_view.h#L1522)

```c
int pv_links_is_blank(const pv_links *l, const char *href);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pv_links *` |  |  |
| `href` | `char *` |  |  |

**Returns:** `int`

---

<a id="pv_links_policy_add"></a>

### `pv_links_policy_add`

`function` | [include/page_view.h:1526](../../include/page_view.h#L1526)

```c
int pv_links_policy_add(pv_links *l, int32_t word);
```

The Referrer Policy (rqm_rpolicy, 1..8) of a link (image 0) or a picture (image 1) with that address * (spec/req_meta.md): add answers 0 or -1; the query, 0 = none of its own; no-referrer wins, else the first. define PV_LINK_POLICY(href, image, rp) ((int32_t)((href) * 32 + ((image) ?

16 : 0) + (rp)))

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pv_links *` |  |  |
| `word` | `int32_t` |  |  |

**Returns:** `int`

---

<a id="pv_links_policy"></a>

### `pv_links_policy`

`function` | [include/page_view.h:1527](../../include/page_view.h#L1527)

```c
int pv_links_policy(const pv_links *l, int image, const char *href);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pv_links *` |  |  |
| `image` | `int` |  |  |
| `href` | `char *` |  |  |

**Returns:** `int`

---

<a id="pv_links_copy"></a>

### `pv_links_copy`

`function` | [include/page_view.h:1528](../../include/page_view.h#L1528)

```c
int pv_links_copy(pv_links *dst, const pv_links *src);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `pv_links *` |  |  |
| `src` | `pv_links *` |  |  |

**Returns:** `int`

---

<a id="pv_links_clear"></a>

### `pv_links_clear`

`function` | [include/page_view.h:1529](../../include/page_view.h#L1529)

```c
void pv_links_clear(pv_links *l);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `pv_links *` |  |  |

---

<a id="pv_rebase"></a>

### `pv_rebase`

`function` | [include/page_view.h:1535](../../include/page_view.h#L1535)

```c
void pv_rebase(pv_view *v, const char *base, pv_resolve_fn resolve, void *ctx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `base` | `char *` |  |  |
| `resolve` | `pv_resolve_fn` |  |  |
| `ctx` | `void *` |  |  |

---

<a id="pv_canvas_find"></a>

### `pv_canvas_find`

`function` `const` | [include/page_view.h:1553](../../include/page_view.h#L1553)

```c
const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `node` | `int32_t` |  |  |

**Returns:** `pv_canvas *`

---

<a id="pv_canvas_count"></a>

### `pv_canvas_count`

`function` | [include/page_view.h:1554](../../include/page_view.h#L1554)

```c
size_t pv_canvas_count(const pv_view *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

**Returns:** `size_t`

---

<a id="pv_canvas_at"></a>

### `pv_canvas_at`

`function` `const` | [include/page_view.h:1555](../../include/page_view.h#L1555)

```c
const pv_canvas *pv_canvas_at(const pv_view *v, size_t i);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `pv_canvas *`

---

<a id="pv_canvas_clear"></a>

### `pv_canvas_clear`

`function` | [include/page_view.h:1556](../../include/page_view.h#L1556)

```c
void pv_canvas_clear(pv_view *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

---

<a id="pv_canvas_src_node"></a>

### `pv_canvas_src_node`

`function` | [include/page_view.h:1558](../../include/page_view.h#L1558)

```c
int32_t pv_canvas_src_node(const char *src);
```

The node id a canvas src names, or -1 when src is not a well-formed PV_CANVAS_SCHEME.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `src` | `char *` |  |  |

**Returns:** `int32_t`

---

## Macros

<a id="pv_adopted_mark"></a>

### `PV_ADOPTED_MARK`

`macro` | [include/page_view.h:15](../../include/page_view.h#L15)

```c
#define PV_ADOPTED_MARK
```

Separates the sheets that precede the document's <style> text (extension, <link>, @import) from the adopted sheets that follow it (spec/js_adopt.md).

A comment, so it is inert if ever parsed.

---

<a id="pv_bshadow_layers"></a>

### `PV_BSHADOW_LAYERS`

`macro` | [include/page_view.h:50](../../include/page_view.h#L50)

```c
#define PV_BSHADOW_LAYERS
```

box-shadow layers a box carries (mirrors CSS_BSHADOW_LAYERS).

---

<a id="pv_ua_flow_pad"></a>

### `PV_UA_FLOW_PAD`

`macro` | [include/page_view.h:54](../../include/page_view.h#L54)

```c
#define PV_UA_FLOW_PAD
```

pv_box_def.ua_flow: which of its insets the user agent's sheet gave (HTML 15.3.3, 15.3.7), so they stay without author CSS.

PAD/LEFT/RIGHT: 40px of left padding, left margin, right margin; EM: 1em above and below.

---

<a id="pv_ua_flow_left"></a>

### `PV_UA_FLOW_LEFT`

`macro` | [include/page_view.h:55](../../include/page_view.h#L55)

```c
#define PV_UA_FLOW_LEFT
```

---

<a id="pv_ua_flow_right"></a>

### `PV_UA_FLOW_RIGHT`

`macro` | [include/page_view.h:56](../../include/page_view.h#L56)

```c
#define PV_UA_FLOW_RIGHT
```

---

<a id="pv_ua_flow_em"></a>

### `PV_UA_FLOW_EM`

`macro` | [include/page_view.h:57](../../include/page_view.h#L57)

```c
#define PV_UA_FLOW_EM
```

---

<a id="pv_ua_flow_all"></a>

### `PV_UA_FLOW_ALL`

`macro` | [include/page_view.h:58](../../include/page_view.h#L58)

```c
#define PV_UA_FLOW_ALL
```

---

<a id="pv_caption_top"></a>

### `PV_CAPTION_TOP`

`macro` | [include/page_view.h:61](../../include/page_view.h#L61)

```c
#define PV_CAPTION_TOP
```

pv_box_def.legend of a table's caption, by its caption-side.

---

<a id="pv_caption_bottom"></a>

### `PV_CAPTION_BOTTOM`

`macro` | [include/page_view.h:62](../../include/page_view.h#L62)

```c
#define PV_CAPTION_BOTTOM
```

---

<a id="pv_mauto_left"></a>

### `PV_MAUTO_LEFT`

`macro` | [include/page_view.h:64](../../include/page_view.h#L64)

```c
#define PV_MAUTO_LEFT
```

---

<a id="pv_mauto_right"></a>

### `PV_MAUTO_RIGHT`

`macro` | [include/page_view.h:65](../../include/page_view.h#L65)

```c
#define PV_MAUTO_RIGHT
```

---

<a id="pv_valign_len_base"></a>

### `PV_VALIGN_LEN_BASE`

`macro` | [include/page_view.h:67](../../include/page_view.h#L67)

```c
#define PV_VALIGN_LEN_BASE
```

pv_run.valign of a replaced run whose vertical-align is a length (positive = raised).

---

<a id="pv_valign_len_max"></a>

### `PV_VALIGN_LEN_MAX`

`macro` | [include/page_view.h:68](../../include/page_view.h#L68)

```c
#define PV_VALIGN_LEN_MAX
```

---

<a id="pv_valign_len"></a>

### `PV_VALIGN_LEN`

`macro` | [include/page_view.h:69](../../include/page_view.h#L69)

```c
#define PV_VALIGN_LEN(px)
```

*Called by:* [`pv_set_replaced_valign`](src.page_view.c.md#pv_set_replaced_valign), [`boxdef_from_style`](src.pv_container.c.md#boxdef_from_style)

---

<a id="pv_valign_is_len"></a>

### `PV_VALIGN_IS_LEN`

`macro` | [include/page_view.h:70](../../include/page_view.h#L70)

```c
#define PV_VALIGN_IS_LEN(v)
```

*Called by:* [`repl_ascent`](gui.bui_replaced.c.md#repl_ascent), [`valign_raise_atom`](gui.bui_valign.c.md#valign_raise_atom)

---

<a id="pv_valign_px"></a>

### `PV_VALIGN_PX`

`macro` | [include/page_view.h:72](../../include/page_view.h#L72)

```c
#define PV_VALIGN_PX(v)
```

*Called by:* [`repl_ascent`](gui.bui_replaced.c.md#repl_ascent), [`valign_raise_atom`](gui.bui_valign.c.md#valign_raise_atom)

---

<a id="pv_raise_base"></a>

### `PV_RAISE_BASE`

`macro` | [include/page_view.h:76](../../include/page_view.h#L76)

```c
#define PV_RAISE_BASE
```

pv_run.valign of TEXT (spec/page_view.md): a plain css_valign keyword is the enclosing atom's or cell's and never moves the glyphs.

The inline elements around the text give the sum of their shifts, in tenths of a px (positive = raised), or hang it from an edge of the line box.

---

<a id="pv_raise_max"></a>

### `PV_RAISE_MAX`

`macro` | [include/page_view.h:77](../../include/page_view.h#L77)

```c
#define PV_RAISE_MAX
```

---

<a id="pv_raise"></a>

### `PV_RAISE`

`macro` | [include/page_view.h:78](../../include/page_view.h#L78)

```c
#define PV_RAISE(tenths)
```

*Called by:* [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="pv_is_raise"></a>

### `PV_IS_RAISE`

`macro` | [include/page_view.h:79](../../include/page_view.h#L79)

```c
#define PV_IS_RAISE(v)
```

*Called by:* [`flow_text_block`](gui.bui_flow.c.md#flow_text_block)

---

<a id="pv_raise_px"></a>

### `PV_RAISE_PX`

`macro` | [include/page_view.h:80](../../include/page_view.h#L80)

```c
#define PV_RAISE_PX(v)
```

*Called by:* [`flow_text_block`](gui.bui_flow.c.md#flow_text_block)

---

<a id="pv_item_va_base"></a>

### `PV_ITEM_VA_BASE`

`macro` | [include/page_view.h:83](../../include/page_view.h#L83)

```c
#define PV_ITEM_VA_BASE
```

align-self of an item of an anonymous inline-block row (pv_cont_def.anon_row): align-self does not apply to an inline-level box, so the slot carries the item's own css_valign.

---

<a id="pv_item_va"></a>

### `PV_ITEM_VA`

`macro` | [include/page_view.h:84](../../include/page_view.h#L84)

```c
#define PV_ITEM_VA(kw)
```

*Called by:* [`container`](src.pv_inline.c.md#container), [`walk`](src.pv_inline.c.md#walk)

---

<a id="pv_item_va_of"></a>

### `PV_ITEM_VA_OF`

`macro` | [include/page_view.h:85](../../include/page_view.h#L85)

```c
#define PV_ITEM_VA_OF(a)
```

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="pv_valign_line_top"></a>

### `PV_VALIGN_LINE_TOP`

`macro` | [include/page_view.h:87](../../include/page_view.h#L87)

```c
#define PV_VALIGN_LINE_TOP
```

---

<a id="pv_valign_line_bottom"></a>

### `PV_VALIGN_LINE_BOTTOM`

`macro` | [include/page_view.h:88](../../include/page_view.h#L88)

```c
#define PV_VALIGN_LINE_BOTTOM
```

---

<a id="pv_mauto_top"></a>

### `PV_MAUTO_TOP`

`macro` | [include/page_view.h:89](../../include/page_view.h#L89)

```c
#define PV_MAUTO_TOP
```

---

<a id="pv_mauto_bottom"></a>

### `PV_MAUTO_BOTTOM`

`macro` | [include/page_view.h:90](../../include/page_view.h#L90)

```c
#define PV_MAUTO_BOTTOM
```

vertical auto margins: the main axis of a column

---

<a id="pv_len_unset"></a>

### `PV_LEN_UNSET`

`macro` | [include/page_view.h:94](../../include/page_view.h#L94)

```c
#define PV_LEN_UNSET
```

Sentinel for an unset author box vertical-margin override (box_mt/box_mb): the presentation layer then uses the user-agent margin.

Matches CSS_LEN_UNSET.

---

<a id="pv_len_auto"></a>

### `PV_LEN_AUTO`

`macro` | [include/page_view.h:95](../../include/page_view.h#L95)

```c
#define PV_LEN_AUTO
```

---

<a id="pv_len_end"></a>

### `PV_LEN_END`

`macro` | [include/page_view.h:96](../../include/page_view.h#L96)

```c
#define PV_LEN_END
```

matches CSS_LEN_AUTO: center

---

<a id="pv_grid_tracks"></a>

### `PV_GRID_TRACKS`

`macro` | [include/page_view.h:99](../../include/page_view.h#L99)

```c
#define PV_GRID_TRACKS
```

Sized grid tracks carried per run (2026-07-11).

Mirrors CSS_GRID_TRACKS_MAX in css.h (page_view.c static-asserts they agree); tracks past it lay out as auto.

---

<a id="pv_max_containers"></a>

### `PV_MAX_CONTAINERS`

`macro` | [include/page_view.h:106](../../include/page_view.h#L106)

```c
#define PV_MAX_CONTAINERS
```

Anti-DoS bound on the flex/grid container table (and the id space of a run's cont_id).

Sized so no ordinary page is truncated: a design-system front page makes every link an inline-flex and every list a flex, and GitHub's registers ~450 -- at the old 256 the containers past the cap silently fell back to flow. The IPC codec (src/tab.c) rejects a table larger than this.

---

<a id="pv_max_floats"></a>

### `PV_MAX_FLOATS`

`macro` | [include/page_view.h:108](../../include/page_view.h#L108)

```c
#define PV_MAX_FLOATS
```

Bound on distinct floated elements (float ids), unchanged.

---

<a id="pv_cont_depth"></a>

### `PV_CONT_DEPTH`

`macro` | [include/page_view.h:113](../../include/page_view.h#L113)

```c
#define PV_CONT_DEPTH
```

Depth of the flex/grid container chain page_view tracks and the presentation layer walks.

A React application nests dozens (Facebook's login form sits under 26 flex columns: at the old 8 it fell apart); past this the outer levels are dropped and those containers lay out as top level -- degrading to flat layout, never looping.

---

<a id="pv_bg_url_max"></a>

### `PV_BG_URL_MAX`

`macro` | [include/page_view.h:119](../../include/page_view.h#L119)

```c
#define PV_BG_URL_MAX
```

Background-image url() buffer (2026-07-16).

Mirrors CSS_URL_MAX in css.h (page_view.c static-asserts they agree); page_view stays decoupled from css.h in this header, like the rest of the css-enum-mirroring int fields. Sized to hold the RESOLVED absolute URL too (render_doc.c resolves in place), not just the raw author-CSS token.

---

<a id="pv_mask_geo_n"></a>

### `PV_MASK_GEO_N`

`macro` | [include/page_view.h:120](../../include/page_view.h#L120)

```c
#define PV_MASK_GEO_N
```

---

<a id="pv_minw_min_content"></a>

### `PV_MINW_MIN_CONTENT`

`macro` | [include/page_view.h:548](../../include/page_view.h#L548)

```c
#define PV_MINW_MIN_CONTENT
```

Box engine (Hito 23b-8 Step D): one entry of the box-definition TREE.

The box decoration and the parent link live here, not on each run, so a box is described once (extinguishing the Step A per-run duplication) and a TEXT-LESS wrapper box (one that owns no direct run, e.g. a card div whose only child is a body div) is still representable. A box's block_id IS its index in pv_view.boxes; a run carries only its block_id (which box it belongs to) and finds its parent via boxes[block_id].parent_id. parent_id is the block_id of the nearest box-carrying block ancestor, or -1 for a root box. The decoration fields mirror the Step A sentinels exactly (border widths/radius/outline width PV_LEN_UNSET, colors -1, the rest 0). The whole list is author presentation: render_doc copies it only with caps.css (empty otherwise -> default render byte-identical).

---

<a id="pv_minw_max_content"></a>

### `PV_MINW_MAX_CONTENT`

`macro` | [include/page_view.h:549](../../include/page_view.h#L549)

```c
#define PV_MINW_MAX_CONTENT
```

pv_box_def.box_min_w_set: min-width:min-content

---

<a id="pv_w_min_content"></a>

### `PV_W_MIN_CONTENT`

`macro` | [include/page_view.h:550](../../include/page_view.h#L550)

```c
#define PV_W_MIN_CONTENT
```

... max-content

*Calls:* [`insets`](include.box_tree.h.md#insets), [`css_clear`](include.css.h.md#css_clear), [`css_style.declared`](include.css.h.md#css_style-declared), [`pv_box_def.box`](#pv_box_def-box), [`settled`](src.shims.font_face.js.md#settled)

---

<a id="pv_gap_word_space"></a>

### `PV_GAP_WORD_SPACE`

`macro` | [include/page_view.h:889](../../include/page_view.h#L889)

```c
#define PV_GAP_WORD_SPACE
```

pv_cont_def.gap marker of an anonymous inline-block row whose atoms are separated by collapsible white space: the gap is ONE word space of the row's font, which only the trusted side can measure (the worker has no fonts).

Never set on an author container.

---

<a id="pv_table_auto"></a>

### `PV_TABLE_AUTO`

`macro` | [include/page_view.h:891](../../include/page_view.h#L891)

```c
#define PV_TABLE_AUTO
```

---

<a id="pv_table_fixed"></a>

### `PV_TABLE_FIXED`

`macro` | [include/page_view.h:892](../../include/page_view.h#L892)

```c
#define PV_TABLE_FIXED
```

*Calls:* [`count`](include.dom.h.md#count), [`element`](include.dom.h.md#element), [`pv_run.bx_display`](#pv_run-bx_display)

---

<a id="pv_motion_key"></a>

### `pv_motion_key`

`macro` | [include/page_view.h:998](../../include/page_view.h#L998)

```c
#define pv_motion_key(node, after)
```

A generated box in the motion table (after: ::after); a node's own box is its id.

*Called by:* [`pseudo_box_reg`](src.pv_container.c.md#pseudo_box_reg)

---

<a id="pv_ua_body_margin"></a>

### `PV_UA_BODY_MARGIN`

`macro` | [include/page_view.h:1001](../../include/page_view.h#L1001)

```c
#define PV_UA_BODY_MARGIN
```

The UA stylesheet's body margin (HTML Rendering 15.3.1).

---

<a id="pv_ua_field_bg"></a>

### `PV_UA_FIELD_BG`

`macro` | [include/page_view.h:1003](../../include/page_view.h#L1003)

```c
#define PV_UA_FIELD_BG
```

UA `background-color: Field` of a text control (Firefox light: white).

---

<a id="pv_viewport_max"></a>

### `PV_VIEWPORT_MAX`

`macro` | [include/page_view.h:1042](../../include/page_view.h#L1042)

```c
#define PV_VIEWPORT_MAX
```

Every `viewport_w` below is a viewport: a plain width (the height is then the normalized 1080), or PV_VIEWPORT(w, h), which a trusted page gets so that vh, root percentages and height queries are the window's (spec/page_view.md "Alto del viewport").

Out of range falls back to the width.

---

<a id="pv_viewport"></a>

### `PV_VIEWPORT`

`macro` | [include/page_view.h:1043](../../include/page_view.h#L1043)

```c
#define PV_VIEWPORT(w, h)
```

*Called by:* [`tab_set_viewport`](src.tab.c.md#tab_set_viewport), [`tab_resize`](src.tab_parent.c.md#tab_resize)

---

<a id="pv_viewport_w"></a>

### `PV_VIEWPORT_W`

`macro` | [include/page_view.h:1045](../../include/page_view.h#L1045)

```c
#define PV_VIEWPORT_W(v)
```

*Called by:* [`pv_css_drops`](src.page_view.c.md#pv_css_drops), [`acquire_page_sheet`](src.pv_media.c.md#acquire_page_sheet), [`child_handle_load`](src.tab_child_js.c.md#child_handle_load), [`child_elements_at`](src.tab_child_point.c.md#child_elements_at)

---

<a id="pv_cq_max"></a>

### `PV_CQ_MAX`

`macro` | [include/page_view.h:1073](../../include/page_view.h#L1073)

```c
#define PV_CQ_MAX
```

Query-container widths for @container (spec/css_mq.md, "Container queries con layout").

The caller supplies width(): the laid-out BORDER-box width in px of an element, or -1 when unknown. The build reports back the containers it met -- node, the horizontal padding+border it subtracted, and the content width it evaluated with (-1 = unknown) -- so the caller can tell when a later layout changed one.

---

<a id="pv_br_empty"></a>

### `PV_BR_EMPTY`

`macro` | [include/page_view.h:1428](../../include/page_view.h#L1428)

```c
#define PV_BR_EMPTY
```

pv_run.br_line flags.

---

<a id="pv_br_cont"></a>

### `PV_BR_CONT`

`macro` | [include/page_view.h:1429](../../include/page_view.h#L1429)

```c
#define PV_BR_CONT
```

---

<a id="pv_br_float"></a>

### `PV_BR_FLOAT`

`macro` | [include/page_view.h:1431](../../include/page_view.h#L1431)

```c
#define PV_BR_FLOAT
```

This run opens a block-level float met after text of the line around it: it goes beside that line.

---

<a id="pv_br_atom_space"></a>

### `PV_BR_ATOM_SPACE`

`macro` | [include/page_view.h:1435](../../include/page_view.h#L1435)

```c
#define PV_BR_ATOM_SPACE
```

The run opens an atom of an anonymous inline-block row that collapsible white space separates from the atom before it, in a row where not every pair is separated (spec/page_view.md "El espacio entre atomos").

Set by pv_build only.

---

<a id="pv_ph_theme"></a>

### `PV_PH_THEME`

`macro` | [include/page_view.h:1465](../../include/page_view.h#L1465)

```c
#define PV_PH_THEME
```

---

<a id="pv_ph_hidden"></a>

### `PV_PH_HIDDEN`

`macro` | [include/page_view.h:1466](../../include/page_view.h#L1466)

```c
#define PV_PH_HIDDEN
```

---

<a id="pv_frame_scheme"></a>

### `PV_FRAME_SCHEME`

`macro` | [include/page_view.h:1500](../../include/page_view.h#L1500)

```c
#define PV_FRAME_SCHEME
```

Internal scheme of the src of a live <iframe> run (a PV_IMAGE): the frame's own document is its pixels, never a fetched image (spec/frame_broker.md section 5).

No <img> can resolve it. "N:" (the frame's token, data-fzf) comes before the src.

---

<a id="pv_svg_h_pct_base"></a>

### `PV_SVG_H_PCT_BASE`

`macro` | [include/page_view.h:1505](../../include/page_view.h#L1505)

```c
#define PV_SVG_H_PCT_BASE
```

An inline <svg> whose `height` is a percentage of a containing block the worker cannot size (an absolutely positioned wrapper of an auto-height box, CSS 2.1 10.5) carries it in its img_h as PV_SVG_H_PCT_BASE - per-mille, so the layout resolves it against the box it lays out in.

Any other img_h (a px height, or -1 unset) is above the base.

---

<a id="pv_svg_h_pct_max"></a>

### `PV_SVG_H_PCT_MAX`

`macro` | [include/page_view.h:1506](../../include/page_view.h#L1506)

```c
#define PV_SVG_H_PCT_MAX
```

---

<a id="pv_svg_h_is_pct"></a>

### `PV_SVG_H_IS_PCT`

`macro` | [include/page_view.h:1507](../../include/page_view.h#L1507)

```c
#define PV_SVG_H_IS_PCT(h)
```

10000 %: past it the marker would not round-trip

---

<a id="pv_svg_h_pct_of"></a>

### `PV_SVG_H_PCT_OF`

`macro` | [include/page_view.h:1508](../../include/page_view.h#L1508)

```c
#define PV_SVG_H_PCT_OF(h)
```

*Called by:* [`svg_pct_height`](gui.bui_flow.c.md#svg_pct_height)

---

<a id="pv_frame_def_w"></a>

### `PV_FRAME_DEF_W`

`macro` | [include/page_view.h:1511](../../include/page_view.h#L1511)

```c
#define PV_FRAME_DEF_W
```

An <iframe> that declares no size (HTML Rendering 15.4.1).

---

<a id="pv_link_policy"></a>

### `PV_LINK_POLICY`

`macro` | [include/page_view.h:1525](../../include/page_view.h#L1525)

```c
#define PV_LINK_POLICY(href, image, rp)
```

The Referrer Policy (rqm_rpolicy, 1..8) of a link (image 0) or a picture (image 1) with that address (spec/req_meta.md): add answers 0 or -1; the query, 0 = none of its own; no-referrer wins, else the first.

*Called by:* [`pv_link_table`](src.pv_container.c.md#pv_link_table)

---

<a id="pv_canvas_scheme"></a>

### `PV_CANVAS_SCHEME`

`macro` | [include/page_view.h:1539](../../include/page_view.h#L1539)

```c
#define PV_CANVAS_SCHEME
```

Internal scheme of a scripted <canvas> run (a PV_IMAGE): "freedom-canvas:<node id>".

Its pixels are the pv_canvas of that node in the same view, never a fetched image (spec/js_canvas.md 4).

---

<a id="pv_canvas_def_w"></a>

### `PV_CANVAS_DEF_W`

`macro` | [include/page_view.h:1540](../../include/page_view.h#L1540)

```c
#define PV_CANVAS_DEF_W
```

---
