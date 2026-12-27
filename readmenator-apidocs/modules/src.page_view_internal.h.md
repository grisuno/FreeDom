# `src/page_view_internal.h`

> Source: [src/page_view_internal.h:1](../../src/page_view_internal.h#L1) | language `h` | coverage 36.6% | [API index](../index.md)

## Contents

- **Structs:** [`pv_ptrmap`](#pv_ptrmap), [`pv_node_map`](#pv_node_map), [`pv_cont_info`](#pv_cont_info), [`pv_item_track`](#pv_item_track), [`pv_box_info`](#pv_box_info), [`pv_container_reg`](#pv_container_reg), [`pv_after_pending`](#pv_after_pending), [`oof_line`](#oof_line), [`pv_box_reg`](#pv_box_reg), [`pv_var_node`](#pv_var_node), [`pv_def_h`](#pv_def_h), [`pv_style_cache`](#pv_style_cache), [`pv_flow_reg`](#pv_flow_reg), [`pv_root_els`](#pv_root_els), [`form_rec`](#form_rec), [`form_table`](#form_table), [`pv_flow_reg`](#pv_flow_reg), [`pv_cnt_attr_ctx`](#pv_cnt_attr_ctx), [`pv_computed`](#pv_computed), [`pv_clear_gap`](#pv_clear_gap), [`pv_gen`](#pv_gen), [`pv_slot`](#pv_slot)
- **Type Aliases:** [`cols`](#cols), [`mb`](#mb), [`chain`](#chain)
- **Functions:** [`ignored`](#ignored), [`address`](#address), [`child`](#child), [`round_font`](#round_font), [`dup_n`](#dup_n), [`pv_ptrmap_get`](#pv_ptrmap_get), [`pv_ptrmap_put`](#pv_ptrmap_put), [`pv_ptrmap_free`](#pv_ptrmap_free), [`pv_node_map_free`](#pv_node_map_free), [`pv_clear_pass`](#pv_clear_pass), [`pv_node_map_build`](#pv_node_map_build), [`pv_new`](#pv_new), [`pv_set_emphasis`](#pv_set_emphasis), [`pv_set_indent`](#pv_set_indent), [`pv_set_color`](#pv_set_color), [`pv_set_bgcolor`](#pv_set_bgcolor), [`pv_set_text_style`](#pv_set_text_style), [`pv_set_text_ext`](#pv_set_text_ext), [`pv_settle_weights`](#pv_settle_weights), [`pv_set_container`](#pv_set_container), [`pv_set_row_span`](#pv_set_row_span), [`pv_set_grid_area`](#pv_set_grid_area), [`pv_set_grid`](#pv_set_grid), [`pv_set_grid_rows`](#pv_set_grid_rows), [`pv_set_cont_box`](#pv_set_cont_box), [`pv_set_flex`](#pv_set_flex), [`pv_set_flex_mauto`](#pv_set_flex_mauto), [`pv_set_cont_item`](#pv_set_cont_item), [`pv_set_float_w`](#pv_set_float_w), [`pv_set_float`](#pv_set_float), [`pv_set_box`](#pv_set_box), [`pv_set_box_pct`](#pv_set_box_pct), [`pv_set_box_maxw`](#pv_set_box_maxw), [`pv_set_ua_tag`](#pv_set_ua_tag), [`pv_set_node_id`](#pv_set_node_id), [`pv_set_block_id`](#pv_set_block_id), [`pv_set_own_box`](#pv_set_own_box), [`pv_set_oof`](#pv_set_oof), [`pv_set_replaced_valign`](#pv_set_replaced_valign), [`pv_set_justify_self`](#pv_set_justify_self), [`pv_set_block_node`](#pv_set_block_node), [`pv_set_br_line`](#pv_set_br_line), [`pv_set_input_checked`](#pv_set_input_checked), [`pv_set_input_placeholder`](#pv_set_input_placeholder), [`pv_svg_append_root_attrs`](#pv_svg_append_root_attrs), [`pv_placeholder_color`](#pv_placeholder_color), [`pv_set_input_select_opts`](#pv_set_input_select_opts), [`pv_free`](#pv_free), [`node_next`](#node_next), [`pv_motion_elements`](#pv_motion_elements), [`pv_link_table`](#pv_link_table), [`is_block_tag`](#is_block_tag), [`is_block_like`](#is_block_like), [`is_out_of_flow`](#is_out_of_flow), [`gap_clear_of`](#gap_clear_of), [`pv_clear_gap_leave`](#pv_clear_gap_leave), [`pv_clear_gap_enter`](#pv_clear_gap_enter), [`pv_clear_gap_before`](#pv_clear_gap_before), [`is_block_like_style`](#is_block_like_style), [`generates_box_style`](#generates_box_style), [`is_mono_tag`](#is_mono_tag), [`causes_block_break`](#causes_block_break), [`pre_ancestor`](#pre_ancestor), [`text_node_is_blank`](#text_node_is_blank), [`heading_level`](#heading_level), [`node_tag`](#node_tag), [`in_skipped_subtree`](#in_skipped_subtree), [`font_color_attr`](#font_color_attr), [`item_ordinal`](#item_ordinal), [`pv_text_ext_reset`](#pv_text_ext_reset), [`pv_text_ext_merge`](#pv_text_ext_merge), [`css_has_hbox`](#css_has_hbox), [`pv_mauto_of`](#pv_mauto_of), [`css_hbox_resolve`](#css_hbox_resolve), [`pv_control_frame_cleared`](#pv_control_frame_cleared), [`boxdef_from_style`](#boxdef_from_style), [`ua_field_background`](#ua_field_background), [`css_has_boxdeco`](#css_has_boxdeco), [`cont_reg_init`](#cont_reg_init), [`cont_reg_free`](#cont_reg_free), [`container_id`](#container_id), [`link_cont_chain`](#link_cont_chain), [`link_table_cont`](#link_table_cont), [`annotate_flow_run`](#annotate_flow_run), [`box_reg_has`](#box_reg_has), [`box_reg_free`](#box_reg_free), [`box_reg_find`](#box_reg_find), [`box_reg_id`](#box_reg_id), [`pseudo_box_reg`](#pseudo_box_reg), [`pseudo_inline_reg`](#pseudo_inline_reg), [`pseudo_generates_box`](#pseudo_generates_box), [`pseudo_is_oof`](#pseudo_is_oof), [`pseudo_inline_box`](#pseudo_inline_box), [`pseudo_text_ext`](#pseudo_text_ext), [`pseudo_text_style`](#pseudo_text_style), [`pseudo_is_block`](#pseudo_is_block), [`pseudo_key`](#pseudo_key), [`clears_floats`](#clears_floats), [`float_line_step`](#float_line_step), [`float_line_flag`](#float_line_flag), [`oof_line_step`](#oof_line_step), [`within`](#within), [`pv_style_cache_init`](#pv_style_cache_init), [`pv_style_cache_free`](#pv_style_cache_free), [`pv_style_cache_reserve`](#pv_style_cache_reserve), [`pv_scheme_init`](#pv_scheme_init), [`pv_cached_font_px`](#pv_cached_font_px), [`pv_cached_line_scale`](#pv_cached_line_scale), [`pv_set_strut`](#pv_set_strut), [`pv_parent_element`](#pv_parent_element), [`pv_table_spacing`](#pv_table_spacing), [`cached_element_style_ref`](#cached_element_style_ref), [`pv_inherited_color`](#pv_inherited_color), [`svg_css_paint_attrs`](#svg_css_paint_attrs), [`inherited_text_color`](#inherited_text_color), [`is_inline_container_style`](#is_inline_container_style), [`pv_generates_items`](#pv_generates_items), [`parent_is_author_container`](#parent_is_author_container), [`box_reg_id_ex`](#box_reg_id_ex), [`subtree_is_oof`](#subtree_is_oof), [`apply_css_replaced_size`](#apply_css_replaced_size), [`one`](#one), [`css_replaced_h_fixed`](#css_replaced_h_fixed), [`nearest_ancestor_content_width`](#nearest_ancestor_content_width), [`nearest_ancestor_definite_height`](#nearest_ancestor_definite_height), [`parse_pct_attr`](#parse_pct_attr), [`css_to_fx_justify`](#css_to_fx_justify), [`mono_generic_size`](#mono_generic_size), [`flex_column_flows_as_block`](#flex_column_flows_as_block), [`col_free_share`](#col_free_share), [`is_layout_item`](#is_layout_item), [`is_layout_container`](#is_layout_container), [`css_inline_boxdeco`](#css_inline_boxdeco), [`li_is_list_item`](#li_is_list_item), [`pv_deep_text_oof_before`](#pv_deep_text_oof_before), [`pv_element_has_before`](#pv_element_has_before), [`cap`](#cap), [`subtree_has_own_text`](#subtree_has_own_text), [`media_has_source`](#media_has_source), [`element_is_content_leaf`](#element_is_content_leaf), [`resolve_context`](#resolve_context), [`out`](#out), [`collapse_ws`](#collapse_ws), [`pv_frame_marked`](#pv_frame_marked), [`pv_frame_srcdoc`](#pv_frame_srcdoc), [`parse_dim`](#parse_dim), [`parse_svg_dim`](#parse_svg_dim), [`srcset_best_url`](#srcset_best_url), [`srcset_slot_width`](#srcset_slot_width), [`srcset_first_url`](#srcset_first_url), [`find_body`](#find_body), [`root_style_dup`](#root_style_dup), [`root_els_match`](#root_els_match), [`collect_root_scope`](#collect_root_scope), [`acquire_page_sheet`](#acquire_page_sheet), [`forms_free`](#forms_free), [`attr_dup`](#attr_dup), [`forms_add`](#forms_add), [`form_for`](#form_for), [`collect_text`](#collect_text), [`control_lock`](#control_lock), [`control_chars`](#control_chars), [`describe_control`](#describe_control), [`list_marker`](#list_marker), [`nearest_table`](#nearest_table), [`nearest_row`](#nearest_row), [`parent_is_table_internal`](#parent_is_table_internal), [`cell_has_nested_table`](#cell_has_nested_table), [`cell_span_attr`](#cell_span_attr), [`table_cell_slot`](#table_cell_slot), [`cell_content_align`](#cell_content_align), [`cell_is_walked`](#cell_is_walked), [`cell_is_grid_item`](#cell_is_grid_item), [`in_collected_cell`](#in_collected_cell), [`table_columns`](#table_columns), [`in_hidden_subtree`](#in_hidden_subtree), [`in_boilerplate_subtree`](#in_boilerplate_subtree), [`in_closed_details_subtree`](#in_closed_details_subtree), [`annotate_replaced_run`](#annotate_replaced_run), [`pv_root_insets`](#pv_root_insets), [`pv_cached_vars`](#pv_cached_vars), [`pv_lift_style`](#pv_lift_style), [`pv_keep_data`](#pv_keep_data), [`collect_page_css`](#collect_page_css), [`pv_counters_pass`](#pv_counters_pass), [`pv_cached_style`](#pv_cached_style), [`pv_col_widths`](#pv_col_widths), [`pv_collapse_pass`](#pv_collapse_pass), [`bg_from_inline`](#bg_from_inline), [`append_hidden_controls`](#append_hidden_controls)
- **Macros:** [`PV_MAX_DIM`](#pv_max_dim), [`PV_FONT_REL_MIN`](#pv_font_rel_min), [`PV_FONT_REL_MAX`](#pv_font_rel_max), [`PV_FONT_CHAIN_MAX`](#pv_font_chain_max), [`PV_NODE_MAP_INIT_CAP`](#pv_node_map_init_cap), [`PV_COLOR_TOKEN_MAX`](#pv_color_token_max), [`PV_MAX_GRID_COLS`](#pv_max_grid_cols), [`PV_MAX_ROW_SPAN`](#pv_max_row_span), [`PV_MAX_BOXES`](#pv_max_boxes), [`PV_ATOM_SPACE_MAX`](#pv_atom_space_max), [`PV_STYLE_RETIRE_MAX`](#pv_style_retire_max), [`PV_CQ_NODES_MAX`](#pv_cq_nodes_max), [`PV_STYLE_RESERVE_MAX`](#pv_style_reserve_max), [`PV_ROW_WRAPPERS`](#pv_row_wrappers), [`PV_MAX_INLINE_ROW_ITEMS`](#pv_max_inline_row_items), [`PV_TEXTLESS_DEPTH_MAX`](#pv_textless_depth_max), [`PV_FRAME_URL_MAX`](#pv_frame_url_max), [`PV_CELL_NESTED`](#pv_cell_nested), [`PV_CELL_RICH`](#pv_cell_rich), [`PV_MAX_STYLE_BYTES`](#pv_max_style_bytes), [`PV_COMPUTED_KEEP`](#pv_computed_keep), [`PV_UA_BUTTON_FACE`](#pv_ua_button_face), [`PV_UA_BUTTON_EDGE`](#pv_ua_button_edge), [`PV_UA_BUTTON_RADIUS`](#pv_ua_button_radius), [`PV_DARK_CANVAS`](#pv_dark_canvas), [`PV_DARK_TEXT`](#pv_dark_text), [`PV_DARK_LINK`](#pv_dark_link), [`PV_DARK_FACE`](#pv_dark_face), [`PV_UA_TEXT_MARK`](#pv_ua_text_mark), [`PV_UA_LINK_MARK`](#pv_ua_link_mark), [`PV_UA_COLOR_W`](#pv_ua_color_w), [`PV_UA_FIELD_RADIUS`](#pv_ua_field_radius), [`PV_SVG_MARKUP_DEPTH`](#pv_svg_markup_depth), [`PV_BORDER_MEDIUM`](#pv_border_medium)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class pv_ptrmap
    <<struct>> pv_ptrmap
    class pv_node_map
    <<struct>> pv_node_map
    class cols
    <<type_alias>> cols
    class pv_cont_info
    <<struct>> pv_cont_info
    pv_cont_info : id()
    class pv_item_track
    <<struct>> pv_item_track
    pv_item_track : them()
    class mb
    <<type_alias>> mb
    class pv_box_info
    <<struct>> pv_box_info
    class pv_container_reg
    <<struct>> pv_container_reg
    class pv_after_pending
    <<struct>> pv_after_pending
    class oof_line
    <<struct>> oof_line
    class oof_line_pending
    <<type_alias>> oof_line_pending
    class pv_box_reg
    <<struct>> pv_box_reg
    class chain
    <<type_alias>> chain
    class pv_var_node
    <<struct>> pv_var_node
    class pv_def_h
    <<struct>> pv_def_h
    pv_def_h : it()
    class pv_style_cache
    <<struct>> pv_style_cache
    class pv_flow_reg
    <<struct>> pv_flow_reg
    class pv_root_els
    <<struct>> pv_root_els
    class form_rec
    <<struct>> form_rec
    class form_table
    <<struct>> form_table
    class pv_flow_reg
    <<struct>> pv_flow_reg
    class pv_cnt_attr_ctx
    <<struct>> pv_cnt_attr_ctx
    class pv_computed
    <<struct>> pv_computed
    class pv_clear_gap
    <<struct>> pv_clear_gap
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_page_view_internal_h__PV_ATOM_SPACE_MAX(["PV_ATOM_SPACE_MAX"])
    n_src_page_view_internal_h__cap(["cap"])
    n_src_page_view_internal_h__PV_ATOM_SPACE_MAX --> n_src_page_view_internal_h__cap
```

## Structs

<a id="pv_ptrmap"></a>

### `pv_ptrmap`

`struct` | [src/page_view_internal.h:77](../../src/page_view_internal.h#L77)

```c
typedef struct pv_ptrmap
```

A small open-addressed map pointer -> int: the per-element verdict on a generated box (-2 display:none, -1 no box, >= 0 its box id), so the pseudo's cascade runs ONCE per element even though every text node of it asks.

Grows by doubling at half load; OOM leaves it as is (the answer is recomputed).

---

<a id="pv_node_map"></a>

### `pv_node_map`

`struct` | [src/page_view_internal.h:85](../../src/page_view_internal.h#L85)

```c
typedef struct pv_node_map
```

---

<a id="pv_cont_info"></a>

### `pv_cont_info`

`struct` | [src/page_view_internal.h:125](../../src/page_view_internal.h#L125)

```c
typedef struct pv_cont_info
```

Nearest-container info attached to a run, plus the flex per-item values (Stage 3): grow/shrink/basis/order come from the ITEM element (the container's direct child on the run's ancestor chain); direction from the container itself.

Unset sentinels: grow/shrink -1, basis/order CSS_LEN_UNSET, direction 0. [`item`](src.canvas_text.c.md#item) is that same direct child (NULL = anonymous item: text directly inside the container); pv_build maps it to the run's cont_item ordinal so inline fragments of one child share one item.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`id`](#pv_cont_info-id) | method |  |

<a id="pv_cont_info-id"></a>

#### `pv_cont_info.id`

`method` | [src/page_view_internal.h:147](../../src/page_view_internal.h#L147)

```c
* group id (-1 = the nearest IS the outermost: single-level float, the * painter's old path);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `-1` |  | `the nearest IS the outermost: single-level float` |  |
| `path` | `the * painter's old` |  |  |

**Returns:** `* group`

---

<a id="pv_item_track"></a>

### `pv_item_track`

`struct` | [src/page_view_internal.h:208](../../src/page_view_internal.h#L208)

```c
typedef struct pv_item_track
```

Per-container item-ordinal tracker: ord[cid] is the ordinal last handed out for container cid, node[cid] the direct-child element it belongs to.

A run whose item differs from the tracked one (or is NULL = anonymous) opens the next ordinal, so consecutive runs of one child share it and nested-container interruptions do not break the outer container's item continuity.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`them`](#pv_item_track-them) | method |  |

<a id="pv_item_track-them"></a>

#### `pv_item_track.them`

`method` | [src/page_view_internal.h:212](../../src/page_view_internal.h#L212)

```c
* them (PV_BR_ATOM_SPACE);
```

**Returns:** `*`

---

<a id="pv_box_info"></a>

### `pv_box_info`

`struct` | [src/page_view_internal.h:222](../../src/page_view_internal.h#L222)

```c
typedef struct pv_box_info
```

Author box model resolved for a run: horizontal placement (l/r insets, w cap, centered) from the nearest block ancestor that declares a box, plus the leaf block's own vertical-margin override (mt/mb, or PV_LEN_UNSET).

---

<a id="pv_container_reg"></a>

### `pv_container_reg`

`struct` | [src/page_view_internal.h:239](../../src/page_view_internal.h#L239)

```c
typedef struct pv_container_reg
```

Document-order registry of flex/grid container nodes, so the runs of one container share a stable id.

---

<a id="pv_after_pending"></a>

### `pv_after_pending`

`struct` | [src/page_view_internal.h:258](../../src/page_view_internal.h#L258)

```c
typedef struct pv_after_pending
```

The ::after of an element that has children is emitted when the walk LEAVES the element, so everything it must ride is captured when it is armed: the element's own container, item and block annotation, and the text style of its last text.

A generated run that carries none of it (the case when the pseudo has no box of its own) is a stray run outside the flex/grid item, which ends the item's band and starts the next item on a fresh one.

---

<a id="oof_line"></a>

### `oof_line`

`struct` | [src/page_view_internal.h:276](../../src/page_view_internal.h#L276)

```c
typedef struct oof_line
```

The line state of the flow while an out-of-flow region is walked: the region takes no part in the line it sits in nor in the break that line owes (CSS 2.1 9.7), so both come back after it.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`pending`](#oof_line-pending) | type_alias | The line state of the flow while an out-of-flow region is walked: the region takes no part in the line it sits in nor in the break that line owes (CSS 2.1... |

<a id="oof_line-pending"></a>

#### `oof_line.pending`

`type_alias` | [src/page_view_internal.h:276](../../src/page_view_internal.h#L276)

```c
typedef struct oof_line { int in, pending;
```

The line state of the flow while an out-of-flow region is walked: the region takes no part in the line it sits in nor in the break that line owes (CSS 2.1 9.7), so both come back after it.

---

<a id="pv_box_reg"></a>

### `pv_box_reg`

`struct` | [src/page_view_internal.h:286](../../src/page_view_internal.h#L286)

```c
typedef struct pv_box_reg
```

Box engine (Hito 23b-8 Step D): document-order registry of box-carrying block nodes plus each box's resolved definition (decoration + parent link).

A box's block_id is its index here, so the painter can reconstruct the box tree.

---

<a id="pv_var_node"></a>

### `pv_var_node`

`struct` | [src/page_view_internal.h:312](../../src/page_view_internal.h#L312)

```c
typedef struct pv_var_node
```

One element's custom-property node: its own winning `--name` table and the chain it inherited.

Allocated only for elements that declare something; every other element shares its parent's chain pointer.

---

<a id="pv_def_h"></a>

### `pv_def_h`

`struct` | [src/page_view_internal.h:321](../../src/page_view_internal.h#L321)

```c
typedef struct
```

The two heights a descendant resolves a percentage `height` against: its parent's definite CONTENT height (CSS 2.1 10.5), and the PADDING-box height of the nearest positioned ancestor, which is the containing block of an absolutely positioned box (10.1). -1 = indefinite.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`it`](#pv_def_h-it) | method |  |

<a id="pv_def_h-it"></a>

#### `pv_def_h.it`

`method` | [src/page_view_internal.h:330](../../src/page_view_internal.h#L330)

```c
* that stretch to it (Flexbox 9.8 rule 1);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rule` | `Flexbox 9.8 1` |  |  |

**Returns:** `* that stretch to`

---

<a id="pv_style_cache"></a>

### `pv_style_cache`

`struct` | [src/page_view_internal.h:343](../../src/page_view_internal.h#L343)

```c
typedef struct pv_style_cache
```

---

<a id="pv_flow_reg"></a>

### `pv_flow_reg`

`struct` | [src/page_view_internal.h:432](../../src/page_view_internal.h#L432)

```c
struct pv_flow_reg;
```

---

<a id="pv_root_els"></a>

### `pv_root_els`

`struct` | [src/page_view_internal.h:444](../../src/page_view_internal.h#L444)

```c
typedef struct pv_root_els
```

The document's <html> and <body> elements (either may be NULL): the roots a custom-property rule must match to feed the page-global var() table.

---

<a id="form_rec"></a>

### `form_rec`

`struct` | [src/page_view_internal.h:453](../../src/page_view_internal.h#L453)

```c
typedef struct form_rec
```

One <form> seen in document order: its grouping id is its index. action is an owned NUL-terminated copy of the raw action attribute (or NULL); method is GET unless method="post".

---

<a id="form_table"></a>

### `form_table`

`struct` | [src/page_view_internal.h:459](../../src/page_view_internal.h#L459)

```c
typedef struct form_table
```

---

<a id="pv_flow_reg"></a>

### `pv_flow_reg`

`struct` | [src/page_view_internal.h:470](../../src/page_view_internal.h#L470)

```c
typedef struct pv_flow_reg
```

The style context the table machinery needs to answer "what role does this element play", plus its one-entry memos.

sheet/cache ride here rather than as two more parameters on nine helpers: the
table role of an element is its computed `display` (CSS 2.1 17.2), so resolving it
needs the cascade, and the memo cache is what keeps that from being quadratic.

---

<a id="pv_cnt_attr_ctx"></a>

### `pv_cnt_attr_ctx`

`struct` | [src/page_view_internal.h:498](../../src/page_view_internal.h#L498)

```c
typedef struct
```

--- CSS counters (spec/css_counter.md) ------------------------------------------------
A counter's value depends on the element's position in the document, so it cannot be
resolved by the per-element, memoized cascade. This pass walks the DOM once in document
order (iteratively: depth is attacker-chosen), feeds each element's counter-reset /
counter-increment to the pure cnt_state, and rewrites the generated-content strings that
carry a counter marker with their resolved text, IN the style cache. Every later reader
of content_str / content_before_str / content_after_str then sees plain text, so the
emission code needs no counter awareness. It runs only when the sheet declares counters.

---

<a id="pv_computed"></a>

### `pv_computed`

`struct` | [src/page_view_internal.h:505](../../src/page_view_internal.h#L505)

```c
struct pv_computed
```

---

<a id="pv_clear_gap"></a>

### `pv_clear_gap`

`struct` | [src/page_view_internal.h:608](../../src/page_view_internal.h#L608)

```c
typedef struct
```

Empty elements that clear floats between two runs (src/pv_clear.c): `el` is the one the walk is in, `owed` what its parent still has to hand to the next run.

Zero-initialised.

---

<a id="pv_gen"></a>

### `pv_gen`

`struct` | [src/page_view_internal.h:686](../../src/page_view_internal.h#L686)

```c
typedef struct pv_gen
```

src/pv_generated.c: everything is the walk's own (borrowed) but host[0..n), the entered elements whose ::after is due; the walk frees host.

---

<a id="pv_slot"></a>

### `pv_slot`

`struct` | [src/page_view_internal.h:861](../../src/page_view_internal.h#L861)

```c
typedef struct { int row, col, rows, cols; } pv_slot; /* 0-based; the spans end with the row group and the table */
```

---

## Type Aliases

<a id="cols"></a>

### `cols`

`type_alias` | [src/page_view_internal.h:125](../../src/page_view_internal.h#L125)

```c
typedef struct pv_cont_info { int id, display, gap, justify, cols;
```

Nearest-container info attached to a run, plus the flex per-item values (Stage 3): grow/shrink/basis/order come from the ITEM element (the container's direct child on the run's ancestor chain); direction from the container itself.

Unset sentinels: grow/shrink -1, basis/order CSS_LEN_UNSET, direction 0. [`item`](src.canvas_text.c.md#item) is that same direct child (NULL = anonymous item: text directly inside the container); pv_build maps it to the run's cont_item ordinal so inline fragments of one child share one item.

---

<a id="mb"></a>

### `mb`

`type_alias` | [src/page_view_internal.h:222](../../src/page_view_internal.h#L222)

```c
typedef struct pv_box_info { int l, r, w, center, mt, mb;
```

Author box model resolved for a run: horizontal placement (l/r insets, w cap, centered) from the nearest block ancestor that declares a box, plus the leaf block's own vertical-margin override (mt/mb, or PV_LEN_UNSET).

---

<a id="chain"></a>

### `chain`

`type_alias` | [src/page_view_internal.h:312](../../src/page_view_internal.h#L312)

```c
typedef struct pv_var_node { cvr_chain chain;
```

One element's custom-property node: its own winning `--name` table and the chain it inherited.

Allocated only for elements that declare something; every other element shares its parent's chain pointer.

---

## Functions

<a id="ignored"></a>

### `ignored`

`function` | [src/page_view_internal.h:94](../../src/page_view_internal.h#L94)

```c
* color and is ignored (fail closed). */ #define PV_COLOR_TOKEN_MAX 64u /* --- author flex/grid container layout: structure, not author styling. render_doc * applies it ALWAYS, decoupled from caps.css
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `closed` | `fail` |  |  |

**Returns:** `* color and is`

---

<a id="address"></a>

### `address`

`function` | [src/page_view_internal.h:115](../../src/page_view_internal.h#L115)

```c
* registry accepts must be one the solver can address (include/box_tree.h). */ _Static_assert(PV_MAX_BOXES <= BT_MAX_POSITIONED, "PV_MAX_BOXES must fit the out-of-flow solver's per-box arrays");
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `include/box_tree.` |  |  |

**Returns:** `* registry accepts must be one the solver can`

---

<a id="child"></a>

### `child`

`function` | [src/page_view_internal.h:123](../../src/page_view_internal.h#L123)

```c
* child (NULL = anonymous item: text directly inside the container);
```

**Returns:** `*`

---

<a id="round_font"></a>

### `round_font`

`function` | [src/page_view_internal.h:518](../../src/page_view_internal.h#L518)

```c
int round_font(double units);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `units` | `double` |  |  |

**Returns:** `int`

---

<a id="dup_n"></a>

### `dup_n`

`function` | [src/page_view_internal.h:519](../../src/page_view_internal.h#L519)

```c
char *dup_n(const char *s, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `char *`

*Called by:* [`attr_dup`](src.pv_media.c.md#attr_dup), [`collect_text`](src.pv_media.c.md#collect_text)

---

<a id="pv_ptrmap_get"></a>

### `pv_ptrmap_get`

`function` | [src/page_view_internal.h:520](../../src/page_view_internal.h#L520)

```c
int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `pv_ptrmap *` |  |  |
| `k` | `void *` |  |  |
| `out` | `int *` |  |  |

**Returns:** `int`

*Called by:* [`box_reg_find`](src.pv_container.c.md#box_reg_find), [`pv_link_table`](src.pv_container.c.md#pv_link_table), [`flex_column_flows_as_block`](src.pv_inline.c.md#flex_column_flows_as_block)

---

<a id="pv_ptrmap_put"></a>

### `pv_ptrmap_put`

`function` | [src/page_view_internal.h:521](../../src/page_view_internal.h#L521)

```c
void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `pv_ptrmap *` |  |  |
| `k` | `void *` |  |  |
| `v` | `int` |  |  |

*Called by:* [`box_reg_id`](src.pv_container.c.md#box_reg_id), [`pseudo_box_reg`](src.pv_container.c.md#pseudo_box_reg), [`pv_link_table`](src.pv_container.c.md#pv_link_table), [`flex_column_flows_as_block`](src.pv_inline.c.md#flex_column_flows_as_block)

---

<a id="pv_ptrmap_free"></a>

### `pv_ptrmap_free`

`function` | [src/page_view_internal.h:522](../../src/page_view_internal.h#L522)

```c
void pv_ptrmap_free(pv_ptrmap *m);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `pv_ptrmap *` |  |  |

*Called by:* [`box_reg_free`](src.pv_container.c.md#box_reg_free), [`pv_link_table`](src.pv_container.c.md#pv_link_table), [`pv_style_cache_free`](src.pv_style.c.md#pv_style_cache_free)

---

<a id="pv_node_map_free"></a>

### `pv_node_map_free`

`function` | [src/page_view_internal.h:523](../../src/page_view_internal.h#L523)

```c
void pv_node_map_free(pv_node_map *m);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `pv_node_map *` |  |  |

---

<a id="pv_clear_pass"></a>

### `pv_clear_pass`

`function` | [src/page_view_internal.h:526](../../src/page_view_internal.h#L526)

```c
int pv_clear_pass(pv_view *v, const pv_node_map *map);
```

Keeps [`clear`](src.shims.perf.js.md#clear) on the first run of its block only. -1 on allocation failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `map` | `pv_node_map *` |  |  |

**Returns:** `int`

---

<a id="pv_node_map_build"></a>

### `pv_node_map_build`

`function` | [src/page_view_internal.h:527](../../src/page_view_internal.h#L527)

```c
int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root, const pv_node_ids *ids);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `pv_node_map *` |  |  |
| `root` | `lxb_dom_node_t *` |  |  |
| `ids` | `pv_node_ids *` |  |  |

**Returns:** `int`

---

<a id="pv_new"></a>

### `pv_new`

`function` | [src/page_view_internal.h:529](../../src/page_view_internal.h#L529)

```c
pv_view *pv_new(void);
```

Allocates an empty view (used by the IPC deserialiser to rebuild a view on the receiving side).

Returns NULL on allocation failure.

**Returns:** `pv_view *`

> **Inherited:** Documentation from [`pv_new`](#pv_new) (include/page_view.h:1153).

---

<a id="pv_set_emphasis"></a>

### `pv_set_emphasis`

`function` | [src/page_view_internal.h:543](../../src/page_view_internal.h#L543)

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

> **Inherited:** Documentation from [`pv_set_emphasis`](#pv_set_emphasis) (include/page_view.h:1204).

*Called by:* [`after_pending_emit`](src.pv_container.c.md#after_pending_emit)

---

<a id="pv_set_indent"></a>

### `pv_set_indent`

`function` | [src/page_view_internal.h:544](../../src/page_view_internal.h#L544)

```c
void pv_set_indent(pv_view *v, int indent);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `indent` | `int` |  |  |

*Called by:* [`after_pending_emit`](src.pv_container.c.md#after_pending_emit)

---

<a id="pv_set_color"></a>

### `pv_set_color`

`function` | [src/page_view_internal.h:545](../../src/page_view_internal.h#L545)

```c
void pv_set_color(pv_view *v, int fg_rgb);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `fg_rgb` | `int` |  |  |

*Called by:* [`after_pending_emit`](src.pv_container.c.md#after_pending_emit)

---

<a id="pv_set_bgcolor"></a>

### `pv_set_bgcolor`

`function` | [src/page_view_internal.h:546](../../src/page_view_internal.h#L546)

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

> **Inherited:** Documentation from [`pv_set_bgcolor`](#pv_set_bgcolor) (include/page_view.h:1219).

*Called by:* [`after_pending_emit`](src.pv_container.c.md#after_pending_emit)

---

<a id="pv_set_text_style"></a>

### `pv_set_text_style`

`function` | [src/page_view_internal.h:547](../../src/page_view_internal.h#L547)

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

> **Inherited:** Documentation from [`pv_set_text_style`](#pv_set_text_style) (include/page_view.h:1228).

*Called by:* [`after_pending_emit`](src.pv_container.c.md#after_pending_emit)

---

<a id="pv_set_text_ext"></a>

### `pv_set_text_ext`

`function` | [src/page_view_internal.h:549](../../src/page_view_internal.h#L549)

```c
void pv_set_text_ext(pv_view *v, const pv_text_ext *e);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `e` | `pv_text_ext *` |  |  |

*Called by:* [`after_pending_emit`](src.pv_container.c.md#after_pending_emit)

---

<a id="pv_settle_weights"></a>

### `pv_settle_weights`

`function` | [src/page_view_internal.h:551](../../src/page_view_internal.h#L551)

```c
void pv_settle_weights(pv_view *v);
```

Names the @font-face instance of every run whose weight is neither 400 nor 700 (wf_weight_face).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

---

<a id="pv_set_container"></a>

### `pv_set_container`

`function` | [src/page_view_internal.h:552](../../src/page_view_internal.h#L552)

```c
void pv_set_container(pv_view *v, int cont_id, int cont_display, int cont_gap, int cont_justify, int cont_cols, int cont_wrap, int cont_row_gap, int cont_align_items);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `cont_id` | `int` |  |  |
| `cont_display` | `int` |  |  |
| `cont_gap` | `int` |  |  |
| `cont_justify` | `int` |  |  |
| `cont_cols` | `int` |  |  |
| `cont_wrap` | `int` |  |  |
| `cont_row_gap` | `int` |  |  |
| `cont_align_items` | `int` |  |  |

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_row_span"></a>

### `pv_set_row_span`

`function` | [src/page_view_internal.h:555](../../src/page_view_internal.h#L555)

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

> **Inherited:** Documentation from [`pv_set_row_span`](#pv_set_row_span) (include/page_view.h:1336).

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_grid_area"></a>

### `pv_set_grid_area`

`function` | [src/page_view_internal.h:556](../../src/page_view_internal.h#L556)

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

> **Inherited:** Documentation from [`pv_set_grid_area`](#pv_set_grid_area) (include/page_view.h:1340).

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_grid"></a>

### `pv_set_grid`

`function` | [src/page_view_internal.h:557](../../src/page_view_internal.h#L557)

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

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_grid_rows"></a>

### `pv_set_grid_rows`

`function` | [src/page_view_internal.h:558](../../src/page_view_internal.h#L558)

```c
void pv_set_grid_rows(pv_view *v, int grid_rows);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `grid_rows` | `int` |  |  |

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_cont_box"></a>

### `pv_set_cont_box`

`function` | [src/page_view_internal.h:559](../../src/page_view_internal.h#L559)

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

> **Inherited:** Documentation from [`pv_set_cont_box`](#pv_set_cont_box) (include/page_view.h:1350).

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_flex"></a>

### `pv_set_flex`

`function` | [src/page_view_internal.h:560](../../src/page_view_internal.h#L560)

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

> **Inherited:** Documentation from [`pv_set_flex`](#pv_set_flex) (include/page_view.h:1359).

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_flex_mauto"></a>

### `pv_set_flex_mauto`

`function` | [src/page_view_internal.h:562](../../src/page_view_internal.h#L562)

```c
void pv_set_flex_mauto(pv_view *v, int mauto);
```

Stamps the last run's PV_MAUTO_* bits (other bits dropped).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `mauto` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_flex_mauto`](#pv_set_flex_mauto) (include/page_view.h:1362).

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_cont_item"></a>

### `pv_set_cont_item`

`function` | [src/page_view_internal.h:563](../../src/page_view_internal.h#L563)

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

> **Inherited:** Documentation from [`pv_set_cont_item`](#pv_set_cont_item) (include/page_view.h:1366).

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_float_w"></a>

### `pv_set_float_w`

`function` | [src/page_view_internal.h:564](../../src/page_view_internal.h#L564)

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

> **Inherited:** Documentation from [`pv_set_float_w`](#pv_set_float_w) (include/page_view.h:1377).

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_float"></a>

### `pv_set_float`

`function` | [src/page_view_internal.h:566](../../src/page_view_internal.h#L566)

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

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_box"></a>

### `pv_set_box`

`function` | [src/page_view_internal.h:571](../../src/page_view_internal.h#L571)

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

> **Inherited:** Documentation from [`pv_set_box`](#pv_set_box) (include/page_view.h:1390).

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_box_pct"></a>

### `pv_set_box_pct`

`function` | [src/page_view_internal.h:573](../../src/page_view_internal.h#L573)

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

> **Inherited:** Documentation from [`pv_set_box_pct`](#pv_set_box_pct) (include/page_view.h:1396).

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_box_maxw"></a>

### `pv_set_box_maxw`

`function` | [src/page_view_internal.h:575](../../src/page_view_internal.h#L575)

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

> **Inherited:** Documentation from [`pv_set_box_maxw`](#pv_set_box_maxw) (include/page_view.h:1401).

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_ua_tag"></a>

### `pv_set_ua_tag`

`function` | [src/page_view_internal.h:576](../../src/page_view_internal.h#L576)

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

> **Inherited:** Documentation from [`pv_set_ua_tag`](#pv_set_ua_tag) (include/page_view.h:1346).

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_node_id"></a>

### `pv_set_node_id`

`function` | [src/page_view_internal.h:577](../../src/page_view_internal.h#L577)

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

> **Inherited:** Documentation from [`pv_set_node_id`](#pv_set_node_id) (include/page_view.h:1406).

*Called by:* [`after_pending_emit`](src.pv_container.c.md#after_pending_emit)

---

<a id="pv_set_block_id"></a>

### `pv_set_block_id`

`function` | [src/page_view_internal.h:578](../../src/page_view_internal.h#L578)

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

> **Inherited:** Documentation from [`pv_set_block_id`](#pv_set_block_id) (include/page_view.h:1411).

*Called by:* [`after_pending_emit`](src.pv_container.c.md#after_pending_emit)

---

<a id="pv_set_own_box"></a>

### `pv_set_own_box`

`function` | [src/page_view_internal.h:579](../../src/page_view_internal.h#L579)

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

> **Inherited:** Documentation from [`pv_set_own_box`](#pv_set_own_box) (include/page_view.h:1415).

---

<a id="pv_set_oof"></a>

### `pv_set_oof`

`function` | [src/page_view_internal.h:580](../../src/page_view_internal.h#L580)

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

> **Inherited:** Documentation from [`pv_set_oof`](#pv_set_oof) (include/page_view.h:1419).

---

<a id="pv_set_replaced_valign"></a>

### `pv_set_replaced_valign`

`function` | [src/page_view_internal.h:582](../../src/page_view_internal.h#L582)

```c
void pv_set_replaced_valign(pv_view *v, const css_style *cs);
```

The element's own vertical-align on its replaced run (pv_run.valign).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `cs` | `css_style *` |  |  |

---

<a id="pv_set_justify_self"></a>

### `pv_set_justify_self`

`function` | [src/page_view_internal.h:583](../../src/page_view_internal.h#L583)

```c
void pv_set_justify_self(pv_view *v, int justify_self);
```

Sets the last appended run's justify_self (see pv_run.justify_self).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `justify_self` | `int` |  |  |

> **Inherited:** Documentation from [`pv_set_justify_self`](#pv_set_justify_self) (include/page_view.h:1422).

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_block_node"></a>

### `pv_set_block_node`

`function` | [src/page_view_internal.h:584](../../src/page_view_internal.h#L584)

```c
void pv_set_block_node(pv_view *v, dom_node_id id);
```

Sets the last appended run's block_node (see pv_run.block_node).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `id` | `dom_node_id` |  |  |

> **Inherited:** Documentation from [`pv_set_block_node`](#pv_set_block_node) (include/page_view.h:1425).

*Called by:* [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="pv_set_br_line"></a>

### `pv_set_br_line`

`function` | [src/page_view_internal.h:585](../../src/page_view_internal.h#L585)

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

> **Inherited:** Documentation from [`pv_set_br_line`](#pv_set_br_line) (include/page_view.h:1439).

---

<a id="pv_set_input_checked"></a>

### `pv_set_input_checked`

`function` | [src/page_view_internal.h:586](../../src/page_view_internal.h#L586)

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

> **Inherited:** Documentation from [`pv_set_input_checked`](#pv_set_input_checked) (include/page_view.h:1464).

---

<a id="pv_set_input_placeholder"></a>

### `pv_set_input_placeholder`

`function` | [src/page_view_internal.h:587](../../src/page_view_internal.h#L587)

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

`function` | [src/page_view_internal.h:588](../../src/page_view_internal.h#L588)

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

> **Inherited:** Documentation from [`pv_svg_append_root_attrs`](#pv_svg_append_root_attrs) (include/page_view.h:1475).

---

<a id="pv_placeholder_color"></a>

### `pv_placeholder_color`

`function` | [src/page_view_internal.h:590](../../src/page_view_internal.h#L590)

```c
int pv_placeholder_color(const css_style *ph);
```

ph_color for a resolved ::placeholder style (pure).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ph` | `css_style *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pv_placeholder_color`](#pv_placeholder_color) (include/page_view.h:1478).

---

<a id="pv_set_input_select_opts"></a>

### `pv_set_input_select_opts`

`function` | [src/page_view_internal.h:591](../../src/page_view_internal.h#L591)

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

> **Inherited:** Documentation from [`pv_set_input_select_opts`](#pv_set_input_select_opts) (include/page_view.h:1482).

---

<a id="pv_free"></a>

### `pv_free`

`function` | [src/page_view_internal.h:594](../../src/page_view_internal.h#L594)

```c
void pv_free(pv_view *v);
```

Idempotent; safe on NULL and safe to call twice.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |

> **Inherited:** Documentation from [`pv_free`](#pv_free) (include/page_view.h:1485).

---

<a id="node_next"></a>

### `node_next`

`function` | [src/page_view_internal.h:595](../../src/page_view_internal.h#L595)

```c
lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `node` | `lxb_dom_node_t *` |  |  |
| `root` | `lxb_dom_node_t *` |  |  |

**Returns:** `lxb_dom_node_t *`

*Called by:* [`append_hidden_controls`](src.page_view.c.md#append_hidden_controls), [`cell_has_nested_table`](src.page_view.c.md#cell_has_nested_table), [`pv_node_map_build`](src.page_view.c.md#pv_node_map_build), [`pv_collapse_pass`](src.pv_collapse.c.md#pv_collapse_pass), [`collect_text`](src.pv_media.c.md#collect_text), [`find_body`](src.pv_media.c.md#find_body), [`find_root_els`](src.pv_media.c.md#find_root_els), [`string`](src.pv_media.c.md#string), [`pv_scheme_init`](src.pv_style.c.md#pv_scheme_init)

---

<a id="pv_motion_elements"></a>

### `pv_motion_elements`

`function` | [src/page_view_internal.h:597](../../src/page_view_internal.h#L597)

```c
void pv_motion_elements(pv_view *v, const pv_style_cache *cache, const pv_node_map *ids, const css_sheet *sheet);
```

Fills v->links with the pictures and the boxes that live inside an <a href> under root.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `cache` | `pv_style_cache *` |  |  |
| `ids` | `pv_node_map *` |  |  |
| `sheet` | `css_sheet *` |  |  |

---

<a id="pv_link_table"></a>

### `pv_link_table`

`function` | [src/page_view_internal.h:598](../../src/page_view_internal.h#L598)

```c
void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *ids);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `root` | `lxb_dom_node_t *` |  |  |
| `boxes` | `pv_box_reg *` |  |  |
| `ids` | `pv_node_map *` |  |  |

---

<a id="is_block_tag"></a>

### `is_block_tag`

`function` | [src/page_view_internal.h:599](../../src/page_view_internal.h#L599)

```c
int is_block_tag(lxb_tag_id_t t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `lxb_tag_id_t` |  |  |

**Returns:** `int`

*Called by:* [`box_reg_id_ex`](src.pv_style.c.md#box_reg_id_ex)

---

<a id="is_block_like"></a>

### `is_block_like`

`function` | [src/page_view_internal.h:600](../../src/page_view_internal.h#L600)

```c
int is_block_like(lxb_tag_id_t t, css_display display);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `lxb_tag_id_t` |  |  |
| `display` | `css_display` |  |  |

**Returns:** `int`

---

<a id="is_out_of_flow"></a>

### `is_out_of_flow`

`function` | [src/page_view_internal.h:601](../../src/page_view_internal.h#L601)

```c
int is_out_of_flow(const css_style *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`generates_box_style`](src.pv_container.c.md#generates_box_style), [`is_block_like_style`](src.pv_container.c.md#is_block_like_style), [`resolves`](src.pv_container.c.md#resolves), [`resolve_context`](src.pv_inline.c.md#resolve_context), [`box_reg_id_ex`](src.pv_style.c.md#box_reg_id_ex), [`cached_element_style_ref`](src.pv_style.c.md#cached_element_style_ref), [`gap_clear_of`](src.pv_style.c.md#gap_clear_of)

---

<a id="gap_clear_of"></a>

### `gap_clear_of`

`function` | [src/page_view_internal.h:604](../../src/page_view_internal.h#L604)

```c
int gap_clear_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);
```

The css_clear an element applies between two runs: 0 for a float, an out-of-flow or a hidden one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

---

<a id="pv_clear_gap_leave"></a>

### `pv_clear_gap_leave`

`function` | [src/page_view_internal.h:614](../../src/page_view_internal.h#L614)

```c
void pv_clear_gap_leave(pv_clear_gap *g, pv_view *v, const lxb_dom_node_t *n);
```

Before the walk visits n (NULL at its end), v->count runs emitted so far.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `pv_clear_gap *` |  |  |
| `v` | `pv_view *` |  |  |
| `n` | `lxb_dom_node_t *` |  |  |

---

<a id="pv_clear_gap_enter"></a>

### `pv_clear_gap_enter`

`function` | [src/page_view_internal.h:616](../../src/page_view_internal.h#L616)

```c
void pv_clear_gap_enter(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *n, int clear);
```

n starts, with the css_clear of its own style (0 when it is not an in-flow element).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `pv_clear_gap *` |  |  |
| `v` | `pv_view *` |  |  |
| `n` | `lxb_dom_node_t *` |  |  |
| `clear` | `int` |  |  |

---

<a id="pv_clear_gap_before"></a>

### `pv_clear_gap_before`

`function` | [src/page_view_internal.h:618](../../src/page_view_internal.h#L618)

```c
void pv_clear_gap_before(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *host, int clear);
```

The ::before of host clears: its text or, when it shows nothing, the first run after it goes down.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `pv_clear_gap *` |  |  |
| `v` | `pv_view *` |  |  |
| `host` | `lxb_dom_node_t *` |  |  |
| `clear` | `int` |  |  |

*Called by:* [`pv_gen_enter`](src.pv_generated.c.md#pv_gen_enter)

---

<a id="is_block_like_style"></a>

### `is_block_like_style`

`function` | [src/page_view_internal.h:619](../../src/page_view_internal.h#L619)

```c
int is_block_like_style(lxb_tag_id_t t, const css_style *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `lxb_tag_id_t` |  |  |
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`opens`](src.pv_inline.c.md#opens), [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="generates_box_style"></a>

### `generates_box_style`

`function` | [src/page_view_internal.h:620](../../src/page_view_internal.h#L620)

```c
int generates_box_style(lxb_tag_id_t t, const css_style *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `lxb_tag_id_t` |  |  |
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="is_mono_tag"></a>

### `is_mono_tag`

`function` | [src/page_view_internal.h:621](../../src/page_view_internal.h#L621)

```c
int is_mono_tag(lxb_tag_id_t t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `lxb_tag_id_t` |  |  |

**Returns:** `int`

*Called by:* [`pv_set_strut`](src.pv_strut.c.md#pv_set_strut)

---

<a id="causes_block_break"></a>

### `causes_block_break`

`function` | [src/page_view_internal.h:622](../../src/page_view_internal.h#L622)

```c
int causes_block_break(lxb_tag_id_t t, css_display display);
```

code, kbd, samp, tt

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `lxb_tag_id_t` |  |  |
| `display` | `css_display` |  |  |

**Returns:** `int`

*Called by:* [`float_line_step`](src.pv_generated.c.md#float_line_step), [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="pre_ancestor"></a>

### `pre_ancestor`

`function` | [src/page_view_internal.h:623](../../src/page_view_internal.h#L623)

```c
int pre_ancestor(const lxb_dom_node_t *n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

---

<a id="text_node_is_blank"></a>

### `text_node_is_blank`

`function` | [src/page_view_internal.h:624](../../src/page_view_internal.h#L624)

```c
int text_node_is_blank(const lxb_dom_node_t *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Called by:* [`parent_is_table_internal`](src.page_view.c.md#parent_is_table_internal), [`has_flow_content`](src.pv_inline.c.md#has_flow_content), [`it`](src.pv_inline.c.md#it), [`subtree_has_own_text`](src.pv_inline.c.md#subtree_has_own_text)

---

<a id="heading_level"></a>

### `heading_level`

`function` | [src/page_view_internal.h:626](../../src/page_view_internal.h#L626)

```c
int heading_level(lxb_tag_id_t t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `lxb_tag_id_t` |  |  |

**Returns:** `int`

*Called by:* [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="node_tag"></a>

### `node_tag`

`function` | [src/page_view_internal.h:627](../../src/page_view_internal.h#L627)

```c
lxb_tag_id_t node_tag(const lxb_dom_node_t *n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |

**Returns:** `lxb_tag_id_t`

*Called by:* [`append_hidden_controls`](src.page_view.c.md#append_hidden_controls), [`cell_content_align`](src.page_view.c.md#cell_content_align), [`in_boilerplate_subtree`](src.page_view.c.md#in_boilerplate_subtree), [`in_closed_details_subtree`](src.page_view.c.md#in_closed_details_subtree), [`pv_clear_gap_leave`](src.pv_clear.c.md#pv_clear_gap_leave), [`pv_collapse_pass`](src.pv_collapse.c.md#pv_collapse_pass), [`pv_col_widths`](src.pv_cols.c.md#pv_col_widths), [`float_line_step`](src.pv_generated.c.md#float_line_step), [`find_body`](src.pv_media.c.md#find_body), [`find_root_els`](src.pv_media.c.md#find_root_els), [`form_for`](src.pv_media.c.md#form_for), [`string`](src.pv_media.c.md#string) and 3 more

---

<a id="in_skipped_subtree"></a>

### `in_skipped_subtree`

`function` | [src/page_view_internal.h:628](../../src/page_view_internal.h#L628)

```c
int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, int js_enabled);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `js_enabled` | `int` |  |  |

**Returns:** `int`

*Called by:* [`append_hidden_controls`](src.page_view.c.md#append_hidden_controls), [`has_flow_content`](src.pv_inline.c.md#has_flow_content), [`subtree_has_own_text`](src.pv_inline.c.md#subtree_has_own_text)

---

<a id="font_color_attr"></a>

### `font_color_attr`

`function` | [src/page_view_internal.h:630](../../src/page_view_internal.h#L630)

```c
int font_color_attr(lxb_dom_element_t *el);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |

**Returns:** `int`

*Called by:* [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="item_ordinal"></a>

### `item_ordinal`

`function` | [src/page_view_internal.h:631](../../src/page_view_internal.h#L631)

```c
int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tr` | `pv_item_track *` |  |  |
| `cid` | `int` |  |  |
| `item` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Called by:* [`annotate_replaced_run`](src.page_view.c.md#annotate_replaced_run)

---

<a id="pv_text_ext_reset"></a>

### `pv_text_ext_reset`

`function` | [src/page_view_internal.h:632](../../src/page_view_internal.h#L632)

```c
void pv_text_ext_reset(pv_text_ext *e);
```

Initialises every field of *e to its "unset" sentinel.

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `pv_text_ext *` |  |  |

> **Inherited:** Documentation from [`pv_text_ext_reset`](#pv_text_ext_reset) (include/page_view.h:1299).

*Called by:* [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="pv_text_ext_merge"></a>

### `pv_text_ext_merge`

`function` | [src/page_view_internal.h:633](../../src/page_view_internal.h#L633)

```c
void pv_text_ext_merge(pv_text_ext *e, const css_style *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `pv_text_ext *` |  |  |
| `cs` | `css_style *` |  |  |

*Called by:* [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="css_has_hbox"></a>

### `css_has_hbox`

`function` | [src/page_view_internal.h:634](../../src/page_view_internal.h#L634)

```c
int css_has_hbox(const css_style *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`opens`](src.pv_inline.c.md#opens)

---

<a id="pv_mauto_of"></a>

### `pv_mauto_of`

`function` | [src/page_view_internal.h:635](../../src/page_view_internal.h#L635)

```c
int pv_mauto_of(const css_style *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="css_hbox_resolve"></a>

### `css_hbox_resolve`

`function` | [src/page_view_internal.h:636](../../src/page_view_internal.h#L636)

```c
void css_hbox_resolve(const css_style *cs, pv_box_info *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |
| `out` | `pv_box_info *` |  |  |

*Called by:* [`opens`](src.pv_inline.c.md#opens)

---

<a id="pv_control_frame_cleared"></a>

### `pv_control_frame_cleared`

`function` | [src/page_view_internal.h:637](../../src/page_view_internal.h#L637)

```c
int pv_control_frame_cleared(const css_style *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

---

<a id="boxdef_from_style"></a>

### `boxdef_from_style`

`function` | [src/page_view_internal.h:638](../../src/page_view_internal.h#L638)

```c
void boxdef_from_style(pv_box_def *d, const css_style *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |
| `cs` | `css_style *` |  |  |

*Called by:* [`pv_ua_control_def`](src.pv_style.c.md#pv_ua_control_def), [`pv_ua_flow_def`](src.pv_style.c.md#pv_ua_flow_def)

---

<a id="ua_field_background"></a>

### `ua_field_background`

`function` | [src/page_view_internal.h:639](../../src/page_view_internal.h#L639)

```c
void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |
| `frame_cleared` | `int` |  |  |
| `ua_color` | `int` |  |  |

---

<a id="css_has_boxdeco"></a>

### `css_has_boxdeco`

`function` | [src/page_view_internal.h:640](../../src/page_view_internal.h#L640)

```c
int css_has_boxdeco(const css_style *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="cont_reg_init"></a>

### `cont_reg_init`

`function` | [src/page_view_internal.h:641](../../src/page_view_internal.h#L641)

```c
int cont_reg_init(pv_container_reg *reg, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `reg` | `pv_container_reg *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="cont_reg_free"></a>

### `cont_reg_free`

`function` | [src/page_view_internal.h:642](../../src/page_view_internal.h#L642)

```c
void cont_reg_free(pv_container_reg *reg);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `reg` | `pv_container_reg *` |  |  |

---

<a id="container_id"></a>

### `container_id`

`function` | [src/page_view_internal.h:643](../../src/page_view_internal.h#L643)

```c
int container_id(pv_container_reg *reg, const lxb_dom_node_t *node);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `reg` | `pv_container_reg *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Called by:* [`container`](src.pv_inline.c.md#container), [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="link_cont_chain"></a>

### `link_cont_chain`

`function` | [src/page_view_internal.h:644](../../src/page_view_internal.h#L644)

```c
void link_cont_chain(pv_container_reg *reg, pv_item_track *tr, const pv_cont_info *cont);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `reg` | `pv_container_reg *` |  |  |
| `tr` | `pv_item_track *` |  |  |
| `cont` | `pv_cont_info *` |  |  |

*Called by:* [`annotate_replaced_run`](src.page_view.c.md#annotate_replaced_run), [`annotate_flow_run`](src.pv_container.c.md#annotate_flow_run)

---

<a id="link_table_cont"></a>

### `link_table_cont`

`function` | [src/page_view_internal.h:646](../../src/page_view_internal.h#L646)

```c
void link_table_cont(pv_container_reg *reg, pv_item_track *tr, int cid, const pv_cont_info *cont);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `reg` | `pv_container_reg *` |  |  |
| `tr` | `pv_item_track *` |  |  |
| `cid` | `int` |  |  |
| `cont` | `pv_cont_info *` |  |  |

---

<a id="annotate_flow_run"></a>

### `annotate_flow_run`

`function` | [src/page_view_internal.h:648](../../src/page_view_internal.h#L648)

```c
void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const pv_cont_info *cont, const pv_box_info *box);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `reg` | `pv_container_reg *` |  |  |
| `items` | `pv_item_track *` |  |  |
| `cont` | `pv_cont_info *` |  |  |
| `box` | `pv_box_info *` |  |  |

---

<a id="box_reg_has"></a>

### `box_reg_has`

`function` | [src/page_view_internal.h:654](../../src/page_view_internal.h#L654)

```c
int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node);
```

Nonzero iff `node` registered a box (which then paints the node's own background).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `pv_box_reg *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

---

<a id="box_reg_free"></a>

### `box_reg_free`

`function` | [src/page_view_internal.h:655](../../src/page_view_internal.h#L655)

```c
void box_reg_free(pv_box_reg *r);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `pv_box_reg *` |  |  |

---

<a id="box_reg_find"></a>

### `box_reg_find`

`function` | [src/page_view_internal.h:656](../../src/page_view_internal.h#L656)

```c
int box_reg_find(const pv_box_reg *r, const lxb_dom_node_t *node);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `pv_box_reg *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

---

<a id="box_reg_id"></a>

### `box_reg_id`

`function` | [src/page_view_internal.h:657](../../src/page_view_internal.h#L657)

```c
int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `pv_box_reg *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |
| `cs` | `css_style *` |  |  |
| `font_px` | `double` |  |  |

**Returns:** `int`

*Called by:* [`box_reg_id_ex`](src.pv_style.c.md#box_reg_id_ex)

---

<a id="pseudo_box_reg"></a>

### `pseudo_box_reg`

`function` | [src/page_view_internal.h:659](../../src/page_view_internal.h#L659)

```c
int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double font_px);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `pv_box_reg *` |  |  |
| `el` | `lxb_dom_node_t *` |  |  |
| `which` | `int` |  |  |
| `ps` | `css_style *` |  |  |
| `parent` | `int` |  |  |
| `font_px` | `double` |  |  |

**Returns:** `int`

---

<a id="pseudo_inline_reg"></a>

### `pseudo_inline_reg`

`function` | [src/page_view_internal.h:662](../../src/page_view_internal.h#L662)

```c
int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double font_px);
```

Registers the inline box of a generated TEXT (pseudo_inline_box).

Returns its id or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `pv_box_reg *` |  |  |
| `el` | `lxb_dom_node_t *` |  |  |
| `which` | `int` |  |  |
| `ps` | `css_style *` |  |  |
| `parent` | `int` |  |  |
| `font_px` | `double` |  |  |

**Returns:** `int`

---

<a id="pseudo_generates_box"></a>

### `pseudo_generates_box`

`function` | [src/page_view_internal.h:664](../../src/page_view_internal.h#L664)

```c
int pseudo_generates_box(const css_style *ps);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ps` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`pv_element_has_before`](src.pv_inline.c.md#pv_element_has_before)

---

<a id="pseudo_is_oof"></a>

### `pseudo_is_oof`

`function` | [src/page_view_internal.h:665](../../src/page_view_internal.h#L665)

```c
int pseudo_is_oof(const css_style *ps);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ps` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`pseudo_box_reg`](src.pv_container.c.md#pseudo_box_reg), [`pv_gen_enter`](src.pv_generated.c.md#pv_gen_enter)

---

<a id="pseudo_inline_box"></a>

### `pseudo_inline_box`

`function` | [src/page_view_internal.h:666](../../src/page_view_internal.h#L666)

```c
int pseudo_inline_box(const css_style *ps);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ps` | `css_style *` |  |  |

**Returns:** `int`

---

<a id="pseudo_text_ext"></a>

### `pseudo_text_ext`

`function` | [src/page_view_internal.h:670](../../src/page_view_internal.h#L670)

```c
void pseudo_text_ext(pv_text_ext *e, const css_style *ps);
```

The generated text's font: the pseudo's own `font-family` (bucket, @font-face and list together, like pv_text_ext_merge) and weight replace the context's when it declares them (an icon font named on `[class^=icon-]:before`); otherwise e is left as it is.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `pv_text_ext *` |  |  |
| `ps` | `css_style *` |  |  |

---

<a id="pseudo_text_style"></a>

### `pseudo_text_style`

`function` | [src/page_view_internal.h:671](../../src/page_view_internal.h#L671)

```c
void pseudo_text_style(const css_style *ps, int ctx_color, int ctx_bold, int ctx_italic, int *color, int *bold, int *italic);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ps` | `css_style *` |  |  |
| `ctx_color` | `int` |  |  |
| `ctx_bold` | `int` |  |  |
| `ctx_italic` | `int` |  |  |
| `color` | `int *` |  |  |
| `bold` | `int *` |  |  |
| `italic` | `int *` |  |  |

---

<a id="pseudo_is_block"></a>

### `pseudo_is_block`

`function` | [src/page_view_internal.h:673](../../src/page_view_internal.h#L673)

```c
int pseudo_is_block(const css_style *ps);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ps` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`pseudo_box_reg`](src.pv_container.c.md#pseudo_box_reg), [`pv_gen_enter`](src.pv_generated.c.md#pv_gen_enter)

---

<a id="pseudo_key"></a>

### `pseudo_key`

`function` `const` | [src/page_view_internal.h:674](../../src/page_view_internal.h#L674)

```c
const void *pseudo_key(const lxb_dom_node_t *el, int which);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_node_t *` |  |  |
| `which` | `int` |  |  |

**Returns:** `void *`

---

<a id="clears_floats"></a>

### `clears_floats`

`function` | [src/page_view_internal.h:675](../../src/page_view_internal.h#L675)

```c
int clears_floats(const css_style *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`pv_gen_enter`](src.pv_generated.c.md#pv_gen_enter), [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="float_line_step"></a>

### `float_line_step`

`function` | [src/page_view_internal.h:679](../../src/page_view_internal.h#L679)

```c
void float_line_step(oof_line *o, pv_view *v, const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache, int *pending_break, const lxb_dom_node_t **prev_block);
```

A block-level float met after text of its line leaves that line open (CSS 2.1 9.5.1): run n, about to be appended to v, is flagged PV_BR_FLOAT when it is the float's first, and the line comes back after it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` | `oof_line *` |  |  |
| `v` | `pv_view *` |  |  |
| `n` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |
| `pending_break` | `int *` |  |  |
| `prev_block` | `lxb_dom_node_t **` |  |  |

---

<a id="float_line_flag"></a>

### `float_line_flag`

`function` | [src/page_view_internal.h:681](../../src/page_view_internal.h#L681)

```c
void float_line_flag(oof_line *o, pv_view *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` | `oof_line *` |  |  |
| `v` | `pv_view *` |  |  |

---

<a id="oof_line_step"></a>

### `oof_line_step`

`function` | [src/page_view_internal.h:682](../../src/page_view_internal.h#L682)

```c
int oof_line_step(oof_line *o, int oof, int *pending_break, const lxb_dom_node_t **prev_block);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` | `oof_line *` |  |  |
| `oof` | `int` |  |  |
| `pending_break` | `int *` |  |  |
| `prev_block` | `lxb_dom_node_t **` |  |  |

**Returns:** `int`

*Called by:* [`PV_GEN_DEPTH_MAX`](src.pv_generated.c.md#pv_gen_depth_max)

---

<a id="within"></a>

### `within`

`function` | [src/page_view_internal.h:708](../../src/page_view_internal.h#L708)

```c
* within (NULL = anywhere), emits the ::after nobody else did. */ pv_status pv_gen_leave(pv_gen *g, const lxb_dom_node_t *next, const lxb_dom_node_t *within);
```

**Returns:** `*`

---

<a id="pv_style_cache_init"></a>

### `pv_style_cache_init`

`function` | [src/page_view_internal.h:710](../../src/page_view_internal.h#L710)

```c
int pv_style_cache_init(pv_style_cache *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `pv_style_cache *` |  |  |

**Returns:** `int`

---

<a id="pv_style_cache_free"></a>

### `pv_style_cache_free`

`function` | [src/page_view_internal.h:711](../../src/page_view_internal.h#L711)

```c
void pv_style_cache_free(pv_style_cache *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `pv_style_cache *` |  |  |

*Called by:* [`pv_computed_free`](src.page_view.c.md#pv_computed_free), [`pv_computed_stamp`](src.page_view.c.md#pv_computed_stamp)

---

<a id="pv_style_cache_reserve"></a>

### `pv_style_cache_reserve`

`function` | [src/page_view_internal.h:712](../../src/page_view_internal.h#L712)

```c
void pv_style_cache_reserve(pv_style_cache *c, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `pv_style_cache *` |  |  |
| `n` | `size_t` |  |  |

---

<a id="pv_scheme_init"></a>

### `pv_scheme_init`

`function` | [src/page_view_internal.h:726](../../src/page_view_internal.h#L726)

```c
void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark);
```

What PV_UA_CSS writes for ButtonText/FieldText and LinkText: colours no author would, turned into * the used scheme's in cached_element_style_ref. define PV_UA_TEXT_MARK     0x000001 define PV_UA_LINK_MARK     0x0000ef

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cache` | `pv_style_cache *` |  |  |
| `root` | `lxb_dom_node_t *` |  |  |
| `prefers_dark` | `int` |  |  |

*Called by:* [`pv_computed_new_cached`](src.page_view.c.md#pv_computed_new_cached)

---

<a id="pv_cached_font_px"></a>

### `pv_cached_font_px`

`function` | [src/page_view_internal.h:730](../../src/page_view_internal.h#L730)

```c
double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node);
```

What PV_UA_CSS writes for ButtonText/FieldText and LinkText: colours no author would, turned into * the used scheme's in cached_element_style_ref. #define PV_UA_TEXT_MARK     0x000001 #define PV_UA_LINK_MARK     0x0000ef void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark); #define PV_UA_COLOR_W 64        /* <input type=color>, border box define PV_UA_COLOR_H 32 define PV_UA_FIELD_RADIUS  2

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cache` | `pv_style_cache *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |

**Returns:** `double`

*Called by:* [`pv_computed_get`](src.page_view.c.md#pv_computed_get), [`resolve_context`](src.pv_inline.c.md#resolve_context), [`pv_set_strut`](src.pv_strut.c.md#pv_set_strut)

---

<a id="pv_cached_line_scale"></a>

### `pv_cached_line_scale`

`function` | [src/page_view_internal.h:731](../../src/page_view_internal.h#L731)

```c
int pv_cached_line_scale(const pv_style_cache *cache, const lxb_dom_node_t *node);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cache` | `pv_style_cache *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Called by:* [`pv_computed_pseudo`](src.page_view.c.md#pv_computed_pseudo), [`pv_set_strut`](src.pv_strut.c.md#pv_set_strut)

---

<a id="pv_set_strut"></a>

### `pv_set_strut`

`function` | [src/page_view_internal.h:733](../../src/page_view_internal.h#L733)

```c
void pv_set_strut(pv_view *v, const lxb_dom_node_t *text, const css_sheet *sheet, pv_style_cache *cache);
```

pv_run.strut_* of the last run, printed by the text node `text` (src/pv_strut.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `text` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

---

<a id="pv_parent_element"></a>

### `pv_parent_element`

`function` | [src/page_view_internal.h:734](../../src/page_view_internal.h#L734)

```c
lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |

**Returns:** `lxb_dom_element_t *`

*Called by:* [`pv_computed_get`](src.page_view.c.md#pv_computed_get)

---

<a id="pv_table_spacing"></a>

### `pv_table_spacing`

`function` | [src/page_view_internal.h:735](../../src/page_view_internal.h#L735)

```c
int pv_table_spacing(const css_style *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`container`](src.pv_inline.c.md#container)

---

<a id="cached_element_style_ref"></a>

### `cached_element_style_ref`

`function` `const` | [src/page_view_internal.h:736](../../src/page_view_internal.h#L736)

```c
const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `css_style *`

*Called by:* [`bg_from_inline`](src.page_view.c.md#bg_from_inline), [`node_table_role`](src.page_view.c.md#node_table_role), [`pv_computed_get`](src.page_view.c.md#pv_computed_get), [`pv_computed_var`](src.page_view.c.md#pv_computed_var), [`float_line_step`](src.pv_generated.c.md#float_line_step), [`pv_gen_enter`](src.pv_generated.c.md#pv_gen_enter), [`it`](src.pv_inline.c.md#it), [`li_is_list_item`](src.pv_inline.c.md#li_is_list_item), [`pv_element_has_before`](src.pv_inline.c.md#pv_element_has_before), [`resolve_context`](src.pv_inline.c.md#resolve_context), [`pv_set_strut`](src.pv_strut.c.md#pv_set_strut)

---

<a id="pv_inherited_color"></a>

### `pv_inherited_color`

`function` | [src/page_view_internal.h:738](../../src/page_view_internal.h#L738)

```c
int pv_inherited_color(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

---

<a id="svg_css_paint_attrs"></a>

### `svg_css_paint_attrs`

`function` | [src/page_view_internal.h:742](../../src/page_view_internal.h#L742)

```c
void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, char *out, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

---

<a id="inherited_text_color"></a>

### `inherited_text_color`

`function` | [src/page_view_internal.h:744](../../src/page_view_internal.h#L744)

```c
int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `node` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Called by:* [`pv_computed_get`](src.page_view.c.md#pv_computed_get)

---

<a id="is_inline_container_style"></a>

### `is_inline_container_style`

`function` | [src/page_view_internal.h:746](../../src/page_view_internal.h#L746)

```c
int is_inline_container_style(const css_style *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`pseudo_box_reg`](src.pv_container.c.md#pseudo_box_reg)

---

<a id="pv_generates_items"></a>

### `pv_generates_items`

`function` | [src/page_view_internal.h:747](../../src/page_view_internal.h#L747)

```c
int pv_generates_items(const css_style *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`pv_gen_enter`](src.pv_generated.c.md#pv_gen_enter)

---

<a id="parent_is_author_container"></a>

### `parent_is_author_container`

`function` | [src/page_view_internal.h:748](../../src/page_view_internal.h#L748)

```c
int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);
```

flex or grid container: its generated boxes are items

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `node` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Called by:* [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="box_reg_id_ex"></a>

### `box_reg_id_ex`

`function` | [src/page_view_internal.h:750](../../src/page_view_internal.h#L750)

```c
int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `pv_box_reg *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |
| `cs` | `css_style *` |  |  |
| `font_px` | `double` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Called by:* [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="subtree_is_oof"></a>

### `subtree_is_oof`

`function` | [src/page_view_internal.h:754](../../src/page_view_internal.h#L754)

```c
int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Called by:* [`has_flow_content`](src.pv_inline.c.md#has_flow_content)

---

<a id="apply_css_replaced_size"></a>

### `apply_css_replaced_size`

`function` | [src/page_view_internal.h:756](../../src/page_view_internal.h#L756)

```c
void apply_css_replaced_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |
| `iw` | `int *` |  |  |
| `ih` | `int *` |  |  |

*Called by:* [`size`](src.pv_style.c.md#size)

---

<a id="one"></a>

### `one`

`function` | [src/page_view_internal.h:759](../../src/page_view_internal.h#L759)

```c
* undeclared one (spec/frame_broker.md 12). */ void frame_zero_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/frame_broker. 12` |  |  |

**Returns:** `* undeclared`

---

<a id="css_replaced_h_fixed"></a>

### `css_replaced_h_fixed`

`function` | [src/page_view_internal.h:761](../../src/page_view_internal.h#L761)

```c
int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

---

<a id="nearest_ancestor_content_width"></a>

### `nearest_ancestor_content_width`

`function` | [src/page_view_internal.h:763](../../src/page_view_internal.h#L763)

```c
int nearest_ancestor_content_width(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Called by:* [`px`](src.pv_live.c.md#px), [`builder`](src.pv_style.c.md#builder)

---

<a id="nearest_ancestor_definite_height"></a>

### `nearest_ancestor_definite_height`

`function` | [src/page_view_internal.h:768](../../src/page_view_internal.h#L768)

```c
int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache);
```

px a percentage height of n resolves against, 0 when indefinite (CSS 2.1 10.5).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

---

<a id="parse_pct_attr"></a>

### `parse_pct_attr`

`function` | [src/page_view_internal.h:771](../../src/page_view_internal.h#L771)

```c
int parse_pct_attr(const lxb_char_t *s, size_t len);
```

A `NN%` attribute in per-mille, 0 when it is not a percentage.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `lxb_char_t *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

---

<a id="css_to_fx_justify"></a>

### `css_to_fx_justify`

`function` | [src/page_view_internal.h:772](../../src/page_view_internal.h#L772)

```c
int css_to_fx_justify(css_justify j);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `j` | `css_justify` |  |  |

**Returns:** `int`

*Called by:* [`container`](src.pv_inline.c.md#container)

---

<a id="mono_generic_size"></a>

### `mono_generic_size`

`function` | [src/page_view_internal.h:773](../../src/page_view_internal.h#L773)

```c
void mono_generic_size(const pv_text_ext *ext, int *font_scale);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ext` | `pv_text_ext *` |  |  |
| `font_scale` | `int *` |  |  |

---

<a id="flex_column_flows_as_block"></a>

### `flex_column_flows_as_block`

`function` | [src/page_view_internal.h:774](../../src/page_view_internal.h#L774)

```c
int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_node_t *` |  |  |
| `cs` | `css_style *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

---

<a id="col_free_share"></a>

### `col_free_share`

`function` | [src/page_view_internal.h:776](../../src/page_view_internal.h#L776)

```c
int col_free_share(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache, int *grow);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_node_t *` |  |  |
| `cs` | `css_style *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |
| `grow` | `int *` |  |  |

**Returns:** `int`

*Called by:* [`css_inline_boxdeco`](src.pv_inline.c.md#css_inline_boxdeco), [`box_reg_id_ex`](src.pv_style.c.md#box_reg_id_ex)

---

<a id="is_layout_item"></a>

### `is_layout_item`

`function` | [src/page_view_internal.h:778](../../src/page_view_internal.h#L778)

```c
int is_layout_item(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Called by:* [`css_inline_boxdeco`](src.pv_inline.c.md#css_inline_boxdeco), [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="is_layout_container"></a>

### `is_layout_container`

`function` | [src/page_view_internal.h:779](../../src/page_view_internal.h#L779)

```c
int is_layout_container(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_node_t *` |  |  |
| `cs` | `css_style *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

---

<a id="css_inline_boxdeco"></a>

### `css_inline_boxdeco`

`function` | [src/page_view_internal.h:781](../../src/page_view_internal.h#L781)

```c
int css_inline_boxdeco(const css_style *cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `css_style *` |  |  |

**Returns:** `int`

*Called by:* [`pseudo_inline_box`](src.pv_style.c.md#pseudo_inline_box)

---

<a id="li_is_list_item"></a>

### `li_is_list_item`

`function` | [src/page_view_internal.h:782](../../src/page_view_internal.h#L782)

```c
int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `li` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

---

<a id="pv_deep_text_oof_before"></a>

### `pv_deep_text_oof_before`

`function` | [src/page_view_internal.h:784](../../src/page_view_internal.h#L784)

```c
int pv_deep_text_oof_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

---

<a id="pv_element_has_before"></a>

### `pv_element_has_before`

`function` | [src/page_view_internal.h:786](../../src/page_view_internal.h#L786)

```c
int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

---

<a id="cap"></a>

### `cap`

`function` | [src/page_view_internal.h:789](../../src/page_view_internal.h#L789)

```c
* depth cap (the caller then keeps n's own run). */ int has_flow_content(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache, int js_enabled, int reader,
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `run` | `the caller then keeps n's own` |  |  |

**Returns:** `* depth`

*Called by:* [`PV_ATOM_SPACE_MAX`](#pv_atom_space_max)

---

<a id="subtree_has_own_text"></a>

### `subtree_has_own_text`

`function` | [src/page_view_internal.h:792](../../src/page_view_internal.h#L792)

```c
int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache, int js_enabled, int reader, int depth);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |
| `js_enabled` | `int` |  |  |
| `reader` | `int` |  |  |
| `depth` | `int` |  |  |

**Returns:** `int`

---

<a id="media_has_source"></a>

### `media_has_source`

`function` | [src/page_view_internal.h:795](../../src/page_view_internal.h#L795)

```c
int media_has_source(const lxb_dom_node_t *n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

---

<a id="element_is_content_leaf"></a>

### `element_is_content_leaf`

`function` | [src/page_view_internal.h:796](../../src/page_view_internal.h#L796)

```c
int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

---

<a id="resolve_context"></a>

### `resolve_context`

`function` | [src/page_view_internal.h:798](../../src/page_view_internal.h#L798)

```c
void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, const char **href, size_t *href_len, const lxb_dom_node_t **block, int *heading, int *fg, int *bg, int *bold, int *italic, int *align, int *font_scale, int *font_abs, int *line_scale, int *deco, const lxb_dom_node_t **li, int *list_depth, int *ordered, pv_container_reg *reg, pv_cont_info *cont, pv_box_info *box, pv_text_ext *ext, pv_box_reg *box_reg, pv_container_reg *float_reg, int *block_id_out, pv_style_cache *style_cache, struct pv_flow_reg *flowreg)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `href` | `char **` |  |  |
| `href_len` | `size_t *` |  |  |
| `block` | `lxb_dom_node_t **` |  |  |
| `heading` | `int *` |  |  |
| `fg` | `int *` |  |  |
| `bg` | `int *` |  |  |
| `bold` | `int *` |  |  |
| `italic` | `int *` |  |  |
| `align` | `int *` |  |  |
| `font_scale` | `int *` |  |  |
| `font_abs` | `int *` |  |  |
| `line_scale` | `int *` |  |  |
| `deco` | `int *` |  |  |
| `li` | `lxb_dom_node_t **` |  |  |
| `list_depth` | `int *` |  |  |
| `ordered` | `int *` |  |  |
| `reg` | `pv_container_reg *` |  |  |
| `cont` | `pv_cont_info *` |  |  |
| `box` | `pv_box_info *` |  |  |
| `ext` | `pv_text_ext *` |  |  |
| `box_reg` | `pv_box_reg *` |  |  |
| `float_reg` | `pv_container_reg *` |  |  |
| `block_id_out` | `int *` |  |  |
| `style_cache` | `pv_style_cache *` |  |  |
| `flowreg` | `struct pv_flow_reg *` |  |  |

---

<a id="out"></a>

### `out`

`function` | [src/page_view_internal.h:811](../../src/page_view_internal.h#L811)

```c
* attributes and display:none descendants left out (src/pv_svg_markup.c). NULL past * SV_MAX_INPUT / PV_SVG_MARKUP_DEPTH or on OOM. */ #define PV_SVG_MARKUP_DEPTH 256 char *pv_svg_markup(const lxb_dom
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `src/pv_svg_markup.` |  |  |

**Returns:** `* attributes and display:none descendants left`

---

<a id="collapse_ws"></a>

### `collapse_ws`

`function` | [src/page_view_internal.h:816](../../src/page_view_internal.h#L816)

```c
char *collapse_ws(const char *s, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="pv_frame_marked"></a>

### `pv_frame_marked`

`function` | [src/page_view_internal.h:817](../../src/page_view_internal.h#L817)

```c
int pv_frame_marked(const lxb_dom_node_t *n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

---

<a id="pv_frame_srcdoc"></a>

### `pv_frame_srcdoc`

`function` | [src/page_view_internal.h:820](../../src/page_view_internal.h#L820)

```c
int pv_frame_srcdoc(const lxb_dom_node_t *n);
```

An <iframe> whose document is written in its srcdoc.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

---

<a id="parse_dim"></a>

### `parse_dim`

`function` | [src/page_view_internal.h:821](../../src/page_view_internal.h#L821)

```c
int parse_dim(const lxb_char_t *s, size_t len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `lxb_char_t *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

---

<a id="parse_svg_dim"></a>

### `parse_svg_dim`

`function` | [src/page_view_internal.h:822](../../src/page_view_internal.h#L822)

```c
int parse_svg_dim(const lxb_char_t *s, size_t len, double font_px);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `lxb_char_t *` |  |  |
| `len` | `size_t` |  |  |
| `font_px` | `double` |  |  |

**Returns:** `int`

---

<a id="srcset_best_url"></a>

### `srcset_best_url`

`function` | [src/page_view_internal.h:823](../../src/page_view_internal.h#L823)

```c
void srcset_best_url(const lxb_char_t *srcset, size_t len, int slot_width, const char **out, size_t *out_len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `srcset` | `lxb_char_t *` |  |  |
| `len` | `size_t` |  |  |
| `slot_width` | `int` |  |  |
| `out` | `char **` |  |  |
| `out_len` | `size_t *` |  |  |

*Called by:* [`present`](src.pv_media.c.md#present)

---

<a id="srcset_slot_width"></a>

### `srcset_slot_width`

`function` | [src/page_view_internal.h:826](../../src/page_view_internal.h#L826)

```c
int srcset_slot_width(const lxb_char_t *sizes, size_t slen, int viewport_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sizes` | `lxb_char_t *` |  |  |
| `slen` | `size_t` |  |  |
| `viewport_w` | `int` |  |  |

**Returns:** `int`

---

<a id="srcset_first_url"></a>

### `srcset_first_url`

`function` | [src/page_view_internal.h:828](../../src/page_view_internal.h#L828)

```c
void srcset_first_url(const lxb_char_t *srcset, size_t len, const char **out, size_t *out_len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `srcset` | `lxb_char_t *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `char **` |  |  |
| `out_len` | `size_t *` |  |  |

*Called by:* [`dimensions`](src.pv_media.c.md#dimensions)

---

<a id="find_body"></a>

### `find_body`

`function` | [src/page_view_internal.h:830](../../src/page_view_internal.h#L830)

```c
lxb_dom_node_t *find_body(lxb_dom_node_t *root);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` | `lxb_dom_node_t *` |  |  |

**Returns:** `lxb_dom_node_t *`

---

<a id="root_style_dup"></a>

### `root_style_dup`

`function` | [src/page_view_internal.h:832](../../src/page_view_internal.h#L832)

```c
char *root_style_dup(const pv_root_els *roots);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `roots` | `pv_root_els *` |  |  |

**Returns:** `char *`

*Called by:* [`pv_css_drops`](src.page_view.c.md#pv_css_drops)

---

<a id="root_els_match"></a>

### `root_els_match`

`function` | [src/page_view_internal.h:833](../../src/page_view_internal.h#L833)

```c
int root_els_match(void *ctx, const css_sel *sel);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `sel` | `css_sel *` |  |  |

**Returns:** `int`

*Called by:* [`attributes`](src.pv_media.c.md#attributes)

---

<a id="collect_root_scope"></a>

### `collect_root_scope`

`function` | [src/page_view_internal.h:834](../../src/page_view_internal.h#L834)

```c
char *collect_root_scope(lxb_dom_node_t *root);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` | `lxb_dom_node_t *` |  |  |

**Returns:** `char *`

*Called by:* [`pv_css_drops`](src.page_view.c.md#pv_css_drops), [`acquire_page_sheet`](src.pv_media.c.md#acquire_page_sheet), [`string`](src.pv_media.c.md#string)

---

<a id="acquire_page_sheet"></a>

### `acquire_page_sheet`

`function` | [src/page_view_internal.h:835](../../src/page_view_internal.h#L835)

```c
shc_sheet *acquire_page_sheet(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, int prefers_dark, int viewport_w, shc_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `refs` | `dr_table *` |  |  |
| `root` | `lxb_dom_node_t *` |  |  |
| `extern_css` | `char *` |  |  |
| `extern_len` | `size_t` |  |  |
| `prefers_dark` | `int` |  |  |
| `viewport_w` | `int` |  |  |
| `cache` | `shc_cache *` |  |  |

**Returns:** `shc_sheet *`

*Called by:* [`pv_computed_new_cached`](src.page_view.c.md#pv_computed_new_cached)

---

<a id="forms_free"></a>

### `forms_free`

`function` | [src/page_view_internal.h:838](../../src/page_view_internal.h#L838)

```c
void forms_free(form_table *ft);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ft` | `form_table *` |  |  |

---

<a id="attr_dup"></a>

### `attr_dup`

`function` | [src/page_view_internal.h:839](../../src/page_view_internal.h#L839)

```c
char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `name` | `char *` |  |  |
| `namelen` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="forms_add"></a>

### `forms_add`

`function` | [src/page_view_internal.h:840](../../src/page_view_internal.h#L840)

```c
int forms_add(form_table *ft, const lxb_dom_node_t *node);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ft` | `form_table *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

---

<a id="form_for"></a>

### `form_for`

`function` | [src/page_view_internal.h:841](../../src/page_view_internal.h#L841)

```c
int form_for(const form_table *ft, const lxb_dom_node_t *n, const lxb_dom_node_t *base);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ft` | `form_table *` |  |  |
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Called by:* [`append_hidden_controls`](src.page_view.c.md#append_hidden_controls)

---

<a id="collect_text"></a>

### `collect_text`

`function` | [src/page_view_internal.h:843](../../src/page_view_internal.h#L843)

```c
char *collect_text(const lxb_dom_node_t *el);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_node_t *` |  |  |

**Returns:** `char *`

---

<a id="control_lock"></a>

### `control_lock`

`function` | [src/page_view_internal.h:845](../../src/page_view_internal.h#L845)

```c
int control_lock(lxb_dom_element_t *el);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |

**Returns:** `int`

---

<a id="control_chars"></a>

### `control_chars`

`function` | [src/page_view_internal.h:846](../../src/page_view_internal.h#L846)

```c
int control_chars(lxb_dom_element_t *el, const char *name);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `name` | `char *` |  |  |

**Returns:** `int`

---

<a id="describe_control"></a>

### `describe_control`

`function` | [src/page_view_internal.h:847](../../src/page_view_internal.h#L847)

```c
int describe_control(lxb_dom_element_t *el, lxb_tag_id_t tag, const lxb_dom_node_t *node, pv_input_type *out_type, char **out_label, char **out_name, char **out_value, int *out_checked, char **out_select_opts)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` | `lxb_dom_element_t *` |  |  |
| `tag` | `lxb_tag_id_t` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |
| `out_type` | `pv_input_type *` |  |  |
| `out_label` | `char **` |  |  |
| `out_name` | `char **` |  |  |
| `out_value` | `char **` |  |  |
| `out_checked` | `int *` |  |  |
| `out_select_opts` | `char **` |  |  |

**Returns:** `int`

*Called by:* [`append_hidden_controls`](src.page_view.c.md#append_hidden_controls)

---

<a id="list_marker"></a>

### `list_marker`

`function` | [src/page_view_internal.h:851](../../src/page_view_internal.h#L851)

```c
void list_marker(int ordered, const lxb_dom_node_t *li, int list_style, char *out, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ordered` | `int` |  |  |
| `li` | `lxb_dom_node_t *` |  |  |
| `list_style` | `int` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

---

<a id="nearest_table"></a>

### `nearest_table`

`function` `const` | [src/page_view_internal.h:854](../../src/page_view_internal.h#L854)

```c
const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `fr` | `pv_flow_reg *` |  |  |

**Returns:** `lxb_dom_node_t *`

*Called by:* [`cell_is_grid_item`](src.page_view.c.md#cell_is_grid_item)

---

<a id="nearest_row"></a>

### `nearest_row`

`function` `const` | [src/page_view_internal.h:856](../../src/page_view_internal.h#L856)

```c
const lxb_dom_node_t *nearest_row(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `fr` | `pv_flow_reg *` |  |  |

**Returns:** `lxb_dom_node_t *`

---

<a id="parent_is_table_internal"></a>

### `parent_is_table_internal`

`function` | [src/page_view_internal.h:858](../../src/page_view_internal.h#L858)

```c
int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `fr` | `pv_flow_reg *` |  |  |

**Returns:** `int`

*Called by:* [`engine`](src.pv_live.c.md#engine)

---

<a id="cell_has_nested_table"></a>

### `cell_has_nested_table`

`function` | [src/page_view_internal.h:859](../../src/page_view_internal.h#L859)

```c
int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `lxb_dom_node_t *` |  |  |
| `fr` | `pv_flow_reg *` |  |  |

**Returns:** `int`

---

<a id="cell_span_attr"></a>

### `cell_span_attr`

`function` | [src/page_view_internal.h:860](../../src/page_view_internal.h#L860)

```c
int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, int max);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `lxb_dom_node_t *` |  |  |
| `name` | `char *` |  |  |
| `name_len` | `size_t` |  |  |
| `max` | `int` |  |  |

**Returns:** `int`

*Called by:* [`pv_col_widths`](src.pv_cols.c.md#pv_col_widths)

---

<a id="table_cell_slot"></a>

### `table_cell_slot`

`function` | [src/page_view_internal.h:862](../../src/page_view_internal.h#L862)

```c
int table_cell_slot(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, pv_slot *out);
```

0-based; the spans end with the row group and the table

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fr` | `pv_flow_reg *` |  |  |
| `table` | `lxb_dom_node_t *` |  |  |
| `cell` | `lxb_dom_node_t *` |  |  |
| `out` | `pv_slot *` |  |  |

**Returns:** `int`

*Called by:* [`container`](src.pv_inline.c.md#container), [`walk`](src.pv_inline.c.md#walk)

---

<a id="cell_content_align"></a>

### `cell_content_align`

`function` | [src/page_view_internal.h:863](../../src/page_view_internal.h#L863)

```c
int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

*Called by:* [`container`](src.pv_inline.c.md#container), [`walk`](src.pv_inline.c.md#walk)

---

<a id="cell_is_walked"></a>

### `cell_is_walked`

`function` | [src/page_view_internal.h:864](../../src/page_view_internal.h#L864)

```c
int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `lxb_dom_node_t *` |  |  |
| `fr` | `pv_flow_reg *` |  |  |

**Returns:** `int`

---

<a id="cell_is_grid_item"></a>

### `cell_is_grid_item`

`function` | [src/page_view_internal.h:865](../../src/page_view_internal.h#L865)

```c
int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base, pv_flow_reg *fr);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cell` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `fr` | `pv_flow_reg *` |  |  |

**Returns:** `int`

*Called by:* [`resolve_context`](src.pv_inline.c.md#resolve_context)

---

<a id="in_collected_cell"></a>

### `in_collected_cell`

`function` | [src/page_view_internal.h:867](../../src/page_view_internal.h#L867)

```c
int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base, pv_flow_reg *fr);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `fr` | `pv_flow_reg *` |  |  |

**Returns:** `int`

---

<a id="table_columns"></a>

### `table_columns`

`function` | [src/page_view_internal.h:869](../../src/page_view_internal.h#L869)

```c
int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `table` | `lxb_dom_node_t *` |  |  |
| `fr` | `pv_flow_reg *` |  |  |

**Returns:** `int`

*Called by:* [`container`](src.pv_inline.c.md#container)

---

<a id="in_hidden_subtree"></a>

### `in_hidden_subtree`

`function` | [src/page_view_internal.h:870](../../src/page_view_internal.h#L870)

```c
int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *style_cache, int js_enabled);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `style_cache` | `pv_style_cache *` |  |  |
| `js_enabled` | `int` |  |  |

**Returns:** `int`

*Called by:* [`has_flow_content`](src.pv_inline.c.md#has_flow_content), [`subtree_has_own_text`](src.pv_inline.c.md#subtree_has_own_text)

---

<a id="in_boilerplate_subtree"></a>

### `in_boilerplate_subtree`

`function` | [src/page_view_internal.h:873](../../src/page_view_internal.h#L873)

```c
int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Called by:* [`has_flow_content`](src.pv_inline.c.md#has_flow_content), [`subtree_has_own_text`](src.pv_inline.c.md#subtree_has_own_text)

---

<a id="in_closed_details_subtree"></a>

### `in_closed_details_subtree`

`function` | [src/page_view_internal.h:874](../../src/page_view_internal.h#L874)

```c
int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `lxb_dom_node_t *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |

**Returns:** `int`

*Called by:* [`has_flow_content`](src.pv_inline.c.md#has_flow_content), [`subtree_has_own_text`](src.pv_inline.c.md#subtree_has_own_text)

---

<a id="annotate_replaced_run"></a>

### `annotate_replaced_run`

`function` | [src/page_view_internal.h:875](../../src/page_view_internal.h#L875)

```c
void annotate_replaced_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, pv_cont_info *cont, const pv_text_ext *ext, int align, int fscale, int fs_abs, int lscale, int deco, int bdeco);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `reg` | `pv_container_reg *` |  |  |
| `items` | `pv_item_track *` |  |  |
| `cont` | `pv_cont_info *` |  |  |
| `ext` | `pv_text_ext *` |  |  |
| `align` | `int` |  |  |
| `fscale` | `int` |  |  |
| `fs_abs` | `int` |  |  |
| `lscale` | `int` |  |  |
| `deco` | `int` |  |  |
| `bdeco` | `int` |  |  |

---

<a id="pv_root_insets"></a>

### `pv_root_insets`

`function` | [src/page_view_internal.h:880](../../src/page_view_internal.h#L880)

```c
void pv_root_insets(const css_style *body, int out[4]);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `body` | `css_style *` |  |  |
| `out` | `int [4]` |  |  |

---

<a id="pv_cached_vars"></a>

### `pv_cached_vars`

`function` `const` | [src/page_view_internal.h:882](../../src/page_view_internal.h#L882)

```c
const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n);
```

The custom properties in scope on a cached element.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `pv_style_cache *` |  |  |
| `n` | `lxb_dom_node_t *` |  |  |

**Returns:** `cvr_chain *`

*Called by:* [`pv_computed_pseudo`](src.page_view.c.md#pv_computed_pseudo), [`pv_computed_var`](src.page_view.c.md#pv_computed_var)

---

<a id="pv_lift_style"></a>

### `pv_lift_style`

`function` | [src/page_view_internal.h:884](../../src/page_view_internal.h#L884)

```c
char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen);
```

cch_style_fn over a dr_table: the long data: images of a style="" (spec/data_refs.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `refs` | `void *` |  |  |
| `style` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `outlen` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="pv_keep_data"></a>

### `pv_keep_data`

`function` | [src/page_view_internal.h:886](../../src/page_view_internal.h#L886)

```c
void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d);
```

The view takes from refs what the images of box d name.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `refs` | `dr_table *` |  |  |
| `d` | `pv_box_def *` |  |  |

---

<a id="collect_page_css"></a>

### `collect_page_css`

`function` | [src/page_view_internal.h:887](../../src/page_view_internal.h#L887)

```c
char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, size_t *outlen);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `refs` | `dr_table *` |  |  |
| `root` | `lxb_dom_node_t *` |  |  |
| `extern_css` | `char *` |  |  |
| `extern_len` | `size_t` |  |  |
| `outlen` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`acquire_page_sheet`](src.pv_media.c.md#acquire_page_sheet)

---

<a id="pv_counters_pass"></a>

### `pv_counters_pass`

`function` | [src/page_view_internal.h:889](../../src/page_view_internal.h#L889)

```c
void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

---

<a id="pv_cached_style"></a>

### `pv_cached_style`

`function` | [src/page_view_internal.h:895](../../src/page_view_internal.h#L895)

```c
css_style *pv_cached_style(pv_style_cache *cache, const lxb_dom_node_t *node);
```

The memoized style of node, writable, or NULL when it is not in the cache.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cache` | `pv_style_cache *` |  |  |
| `node` | `lxb_dom_node_t *` |  |  |

**Returns:** `css_style *`

---

<a id="pv_col_widths"></a>

### `pv_col_widths`

`function` | [src/page_view_internal.h:898](../../src/page_view_internal.h#L898)

```c
void pv_col_widths(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache);
```

Hands the widths of table's <col>s to the cells of its first row (pv_cols.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `table` | `lxb_dom_element_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

*Called by:* [`pv_collapse_pass`](src.pv_collapse.c.md#pv_collapse_pass)

---

<a id="pv_collapse_pass"></a>

### `pv_collapse_pass`

`function` | [src/page_view_internal.h:900](../../src/page_view_internal.h#L900)

```c
void pv_collapse_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);
```

Resolves the borders of every border-collapse table into its cells' styles (pv_collapse.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

---

<a id="bg_from_inline"></a>

### `bg_from_inline`

`function` | [src/page_view_internal.h:901](../../src/page_view_internal.h#L901)

```c
int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block, const css_sheet *sheet, pv_style_cache *cache);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `lxb_dom_node_t *` |  |  |
| `block` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

**Returns:** `int`

---

<a id="append_hidden_controls"></a>

### `append_hidden_controls`

`function` | [src/page_view_internal.h:903](../../src/page_view_internal.h#L903)

```c
int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache, const form_table *forms, pv_node_map *node_map, int js_enabled);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `base` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |
| `forms` | `form_table *` |  |  |
| `node_map` | `pv_node_map *` |  |  |
| `js_enabled` | `int` |  |  |

**Returns:** `int`

---

## Macros

<a id="pv_max_dim"></a>

### `PV_MAX_DIM`

`macro` | [src/page_view_internal.h:55](../../src/page_view_internal.h#L55)

```c
#define PV_MAX_DIM
```

Upper bound for a parsed <img> declared dimension.

A declared size only feeds the tracking-pixel heuristic and the layout hint, so absurd values are clamped rather than trusted; this also keeps parse_dim free of integer overflow.

---

<a id="pv_font_rel_min"></a>

### `PV_FONT_REL_MIN`

`macro` | [src/page_view_internal.h:60](../../src/page_view_internal.h#L60)

```c
#define PV_FONT_REL_MIN
```

Bounds for the font-size relative chain (spec/css.md "font-size: absolute vs relative").

Same window the css module clamps a single declaration to (percent 10..1000), so a chain can never resolve outside what one declaration could.

---

<a id="pv_font_rel_max"></a>

### `PV_FONT_REL_MAX`

`macro` | [src/page_view_internal.h:61](../../src/page_view_internal.h#L61)

```c
#define PV_FONT_REL_MAX
```

---

<a id="pv_font_chain_max"></a>

### `PV_FONT_CHAIN_MAX`

`macro` | [src/page_view_internal.h:67](../../src/page_view_internal.h#L67)

```c
#define PV_FONT_CHAIN_MAX
```

Deepest ancestor chain walked to compute an inherited font-size.

Bounds a stack buffer against an attacker-chosen nesting depth; past it the walk falls back to the CSS initial size (a wrong `em` very deep inside a pathological document, never a stack overflow).

---

<a id="pv_node_map_init_cap"></a>

### `PV_NODE_MAP_INIT_CAP`

`macro` | [src/page_view_internal.h:83](../../src/page_view_internal.h#L83)

```c
#define PV_NODE_MAP_INIT_CAP
```

---

<a id="pv_color_token_max"></a>

### `PV_COLOR_TOKEN_MAX`

`macro` | [src/page_view_internal.h:95](../../src/page_view_internal.h#L95)

```c
#define PV_COLOR_TOKEN_MAX
```

Largest color token value extracted from markup.

A longer value is not a valid color and is ignored (fail closed).

---

<a id="pv_max_grid_cols"></a>

### `PV_MAX_GRID_COLS`

`macro` | [src/page_view_internal.h:103](../../src/page_view_internal.h#L103)

```c
#define PV_MAX_GRID_COLS
```

---

<a id="pv_max_row_span"></a>

### `PV_MAX_ROW_SPAN`

`macro` | [src/page_view_internal.h:104](../../src/page_view_internal.h#L104)

```c
#define PV_MAX_ROW_SPAN
```

---

<a id="pv_max_boxes"></a>

### `PV_MAX_BOXES`

`macro` | [src/page_view_internal.h:112](../../src/page_view_internal.h#L112)

```c
#define PV_MAX_BOXES
```

Anti-DoS bound on the BOX registry (spec/page_view.md).

Distinct from PV_MAX_CONTAINERS: a flex/grid container is a rare element, while a box is generated by anything with a border, a background, padding or a vertical margin, which on a real page is most of the document. Sized so no ordinary page is truncated -- the front page of a news site registers a few hundred -- while a page built to exhaust memory still stops.

---

<a id="pv_atom_space_max"></a>

### `PV_ATOM_SPACE_MAX`

`macro` | [src/page_view_internal.h:217](../../src/page_view_internal.h#L217)

```c
#define PV_ATOM_SPACE_MAX
```

*Calls:* [`cap`](#cap)

---

<a id="pv_style_retire_max"></a>

### `PV_STYLE_RETIRE_MAX`

`macro` | [src/page_view_internal.h:341](../../src/page_view_internal.h#L341)

```c
#define PV_STYLE_RETIRE_MAX
```

---

<a id="pv_cq_nodes_max"></a>

### `PV_CQ_NODES_MAX`

`macro` | [src/page_view_internal.h:390](../../src/page_view_internal.h#L390)

```c
#define PV_CQ_NODES_MAX
```

Chain nodes one build may allocate (anti-DoS): past it an element stops being a query container and its descendants see the enclosing one.

---

<a id="pv_style_reserve_max"></a>

### `PV_STYLE_RESERVE_MAX`

`macro` | [src/page_view_internal.h:394](../../src/page_view_internal.h#L394)

```c
#define PV_STYLE_RESERVE_MAX
```

Ceiling on the up-front reservation: a hostile document cannot make the cache claim more address space than this many styles (~7 KB each) before it has resolved one.

---

<a id="pv_row_wrappers"></a>

### `PV_ROW_WRAPPERS`

`macro` `inline` | [src/page_view_internal.h:425](../../src/page_view_internal.h#L425)

```c
#define PV_ROW_WRAPPERS
```

True iff element `p` lays its children out as a ROW of inline-level boxes: it has at least one element child, EVERY element child is display:inline-block, and it carries no text of its own beyond whitespace.

Such a parent -- a nav bar, a badge strip, a button group, a tag list -- flows its children side by side shrink-wrapped to their content, which is exactly the flex-row model the presentation layer already implements, so page_view stamps it as an ANONYMOUS flex container. Without this every inline-block child opened a full-width block box and they stacked vertically, one per line.

Deliberately narrow: MIXED content (text sitting next to an inline-block) is left
alone, because that needs real inline layout inside a line box, not a flex row --
turning it into a row would reflow the surrounding sentence. Bounded so a hostile
page cannot build an unbounded row; past the cap the presentation layer would
degrade the container to plain flow anyway.

---

<a id="pv_max_inline_row_items"></a>

### `PV_MAX_INLINE_ROW_ITEMS`

`macro` | [src/page_view_internal.h:426](../../src/page_view_internal.h#L426)

```c
#define PV_MAX_INLINE_ROW_ITEMS
```

nested undecorated inline wrappers looked through for atoms

---

<a id="pv_textless_depth_max"></a>

### `PV_TEXTLESS_DEPTH_MAX`

`macro` | [src/page_view_internal.h:430](../../src/page_view_internal.h#L430)

```c
#define PV_TEXTLESS_DEPTH_MAX
```

Depth cap for subtree_has_own_text: attacker-controlled nesting fails open to "has text", i.e. the pre-existing behavior (no entry emission).

---

<a id="pv_frame_url_max"></a>

### `PV_FRAME_URL_MAX`

`macro` | [src/page_view_internal.h:440](../../src/page_view_internal.h#L440)

```c
#define PV_FRAME_URL_MAX
```

An <iframe> the confined worker marked live (data-fzf: only the trusted-host frame shim sets it, spec/frame_broker.md section 5) is a replaced element painted from the frame's own document.

---

<a id="pv_cell_nested"></a>

### `PV_CELL_NESTED`

`macro` | [src/page_view_internal.h:482](../../src/page_view_internal.h#L482)

```c
#define PV_CELL_NESTED
```

---

<a id="pv_cell_rich"></a>

### `PV_CELL_RICH`

`macro` | [src/page_view_internal.h:483](../../src/page_view_internal.h#L483)

```c
#define PV_CELL_RICH
```

holds a nested table: a structural container

---

<a id="pv_max_style_bytes"></a>

### `PV_MAX_STYLE_BYTES`

`macro` | [src/page_view_internal.h:488](../../src/page_view_internal.h#L488)

```c
#define PV_MAX_STYLE_BYTES
```

Upper bound on concatenated <style> text (anti-DoS): a pathological document cannot make the parser allocate without limit.

One value for inline and fetched sheets alike (freedom_config.h explains why it is not smaller).

---

<a id="pv_computed_keep"></a>

### `PV_COMPUTED_KEEP`

`macro` | [src/page_view_internal.h:514](../../src/page_view_internal.h#L514)

```c
#define PV_COMPUTED_KEEP
```

---

<a id="pv_ua_button_face"></a>

### `PV_UA_BUTTON_FACE`

`macro` | [src/page_view_internal.h:714](../../src/page_view_internal.h#L714)

```c
#define PV_UA_BUTTON_FACE
```

The native button face of PV_UA_CSS (page_view.c), compared after the cascade.

---

<a id="pv_ua_button_edge"></a>

### `PV_UA_BUTTON_EDGE`

`macro` | [src/page_view_internal.h:715](../../src/page_view_internal.h#L715)

```c
#define PV_UA_BUTTON_EDGE
```

---

<a id="pv_ua_button_radius"></a>

### `PV_UA_BUTTON_RADIUS`

`macro` | [src/page_view_internal.h:716](../../src/page_view_internal.h#L716)

```c
#define PV_UA_BUTTON_RADIUS
```

---

<a id="pv_dark_canvas"></a>

### `PV_DARK_CANVAS`

`macro` | [src/page_view_internal.h:718](../../src/page_view_internal.h#L718)

```c
#define PV_DARK_CANVAS
```

The system colours of a dark `color-scheme` (Color Adjust 1 2.4): Firefox's.

---

<a id="pv_dark_text"></a>

### `PV_DARK_TEXT`

`macro` | [src/page_view_internal.h:719](../../src/page_view_internal.h#L719)

```c
#define PV_DARK_TEXT
```

---

<a id="pv_dark_link"></a>

### `PV_DARK_LINK`

`macro` | [src/page_view_internal.h:720](../../src/page_view_internal.h#L720)

```c
#define PV_DARK_LINK
```

---

<a id="pv_dark_face"></a>

### `PV_DARK_FACE`

`macro` | [src/page_view_internal.h:721](../../src/page_view_internal.h#L721)

```c
#define PV_DARK_FACE
```

---

<a id="pv_ua_text_mark"></a>

### `PV_UA_TEXT_MARK`

`macro` | [src/page_view_internal.h:724](../../src/page_view_internal.h#L724)

```c
#define PV_UA_TEXT_MARK
```

What PV_UA_CSS writes for ButtonText/FieldText and LinkText: colours no author would, turned into the used scheme's in cached_element_style_ref.

---

<a id="pv_ua_link_mark"></a>

### `PV_UA_LINK_MARK`

`macro` | [src/page_view_internal.h:725](../../src/page_view_internal.h#L725)

```c
#define PV_UA_LINK_MARK
```

---

<a id="pv_ua_color_w"></a>

### `PV_UA_COLOR_W`

`macro` | [src/page_view_internal.h:727](../../src/page_view_internal.h#L727)

```c
#define PV_UA_COLOR_W
```

---

<a id="pv_ua_field_radius"></a>

### `PV_UA_FIELD_RADIUS`

`macro` | [src/page_view_internal.h:729](../../src/page_view_internal.h#L729)

```c
#define PV_UA_FIELD_RADIUS
```

---

<a id="pv_svg_markup_depth"></a>

### `PV_SVG_MARKUP_DEPTH`

`macro` | [src/page_view_internal.h:813](../../src/page_view_internal.h#L813)

```c
#define PV_SVG_MARKUP_DEPTH
```

An inline <svg> subtree as markup with each descendant's author-CSS paint written as attributes and display:none descendants left out (src/pv_svg_markup.c).

NULL past SV_MAX_INPUT / PV_SVG_MARKUP_DEPTH or on OOM.

---

<a id="pv_border_medium"></a>

### `PV_BORDER_MEDIUM`

`macro` | [src/page_view_internal.h:892](../../src/page_view_internal.h#L892)

```c
#define PV_BORDER_MEDIUM
```

`border-width: medium`, what a border with a style and no width is.

---
