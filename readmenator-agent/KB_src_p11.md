# Subsystem: src (page 11 of 16)
Previous: [KB_src_p10.md](KB_src_p10.md)

## src/page_view_internal.h
- Doc: pv_ptrmap: A small open-addressed map pointer -> int: the per-element verdict on a generated box...
- Layer: presentation
- Language: h
- Symbols:
  - `pv_ptrmap` (struct, line 77)
  - `pv_node_map` (struct, line 85)
  - `pv_cont_info` (struct, line 124)
  - `pv_item_track` (struct, line 207)
  - `pv_box_info` (struct, line 221)
  - `pv_container_reg` (struct, line 238)
  - `pv_after_pending` (struct, line 257)
  - `pv_box_reg` (struct, line 276)
  - `pv_var_node` (struct, line 297)
  - `pv_style_cache` (struct, line 326)
  - `pv_flow_reg` (struct, line 409)
  - `pv_root_els` (struct, line 421)
  - `form_rec` (struct, line 430)
  - `form_table` (struct, line 436)
  - `pv_flow_reg` (struct, line 447)
  - `pv_computed` (struct, line 484)
  - `pv_def_h` (struct, line 306)
  - `pv_cnt_attr_ctx` (struct, line 477)
  - `cols` (type_alias, line 124) `typedef struct pv_cont_info { int id, display, gap, justify, cols;`
  - `mb` (type_alias, line 221) `typedef struct pv_box_info { int l, r, w, center, mt, mb;`
  - `chain` (type_alias, line 297) `typedef struct pv_var_node { cvr_chain chain;`
  - `ignored` (function, line 94) `* color and is ignored (fail closed). */ #define PV_COLOR_TOKEN_MAX 64u /* --- author flex/grid container layout...`
  - `address` (function, line 114) `* registry accepts must be one the solver can address (include/box_tree.h). */ _Static_assert(PV_MAX_BOXES <=...`
  - `child` (function, line 122) `* child (NULL = anonymous item: text directly inside the container);`
  - `id` (function, line 146) `* group id (-1 = the nearest IS the outermost: single-level float, the * painter's old path);`
  - `them` (function, line 211) `* them (PV_BR_ATOM_SPACE);`
  - `it` (function, line 315) `* that stretch to it (Flexbox 9.8 rule 1);`
  - `round_font` (function, line 491) `int round_font(double units);`
  - `dup_n` (function, line 492) `char *dup_n(const char *s, size_t n);`
  - `pv_ptrmap_get` (function, line 493) `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out);`
  - `pv_ptrmap_put` (function, line 494) `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v);`
  - `pv_ptrmap_free` (function, line 495) `void pv_ptrmap_free(pv_ptrmap *m);`
  - `pv_node_map_free` (function, line 496) `void pv_node_map_free(pv_node_map *m);`
  - `pv_node_map_build` (function, line 498) `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root, const pv_node_ids *ids);`
  - `pv_new` (function, line 500) `pv_view *pv_new(void);`
  - `pv_set_emphasis` (function, line 514) `void pv_set_emphasis(pv_view *v, int bold, int italic);`
  - `pv_set_indent` (function, line 515) `void pv_set_indent(pv_view *v, int indent);`
  - `pv_set_color` (function, line 516) `void pv_set_color(pv_view *v, int fg_rgb);`
  - `pv_set_bgcolor` (function, line 517) `void pv_set_bgcolor(pv_view *v, int bg_rgb);`
  - `pv_set_text_style` (function, line 518) `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);`
  - `pv_set_text_ext` (function, line 520) `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);`
  - `pv_settle_weights` (function, line 522) `void pv_settle_weights(pv_view *v);`
  - `pv_set_container` (function, line 523) `void pv_set_container(pv_view *v, int cont_id, int cont_display, int cont_gap, int cont_justify, int cont_cols, int...`
  - `pv_set_row_span` (function, line 526) `void pv_set_row_span(pv_view *v, int row_span);`
  - `pv_set_grid_area` (function, line 527) `void pv_set_grid_area(pv_view *v, int row_start, int col_start);`
  - `pv_set_grid` (function, line 528) `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);`
  - `pv_set_grid_rows` (function, line 529) `void pv_set_grid_rows(pv_view *v, int grid_rows);`
  - `pv_set_cont_box` (function, line 530) `void pv_set_cont_box(pv_view *v, int cont_box_id);`
  - `pv_set_flex` (function, line 531) `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...`
  - `pv_set_flex_mauto` (function, line 533) `void pv_set_flex_mauto(pv_view *v, int mauto);`
  - `pv_set_cont_item` (function, line 534) `void pv_set_cont_item(pv_view *v, int cont_item);`
  - `pv_set_float_w` (function, line 535) `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...`
  - `pv_set_float` (function, line 537) `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...`
  - `pv_set_box` (function, line 542) `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);`
  - `pv_set_box_pct` (function, line 544) `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);`
  - `pv_set_box_maxw` (function, line 546) `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);`
  - `pv_set_ua_tag` (function, line 547) `void pv_set_ua_tag(pv_view *v, int ua_tag);`
  - `pv_set_node_id` (function, line 548) `void pv_set_node_id(pv_view *v, dom_node_id node_id);`
  - `pv_set_block_id` (function, line 549) `void pv_set_block_id(pv_view *v, int block_id);`
  - `pv_set_own_box` (function, line 550) `void pv_set_own_box(pv_view *v, int box_id);`
  - `pv_set_oof` (function, line 551) `void pv_set_oof(pv_view *v, int oof);`
  - `pv_set_replaced_valign` (function, line 553) `void pv_set_replaced_valign(pv_view *v, const css_style *cs);`
  - `pv_set_justify_self` (function, line 554) `void pv_set_justify_self(pv_view *v, int justify_self);`
  - `pv_set_block_node` (function, line 555) `void pv_set_block_node(pv_view *v, dom_node_id id);`
  - `pv_set_br_line` (function, line 556) `void pv_set_br_line(pv_view *v, int br_line);`
  - `pv_set_input_checked` (function, line 557) `void pv_set_input_checked(pv_view *v, int checked);`
  - `pv_set_input_placeholder` (function, line 558) `void pv_set_input_placeholder(pv_view *v, int ph_color);`
  - `pv_svg_append_root_attrs` (function, line 559) `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);`
  - `pv_placeholder_color` (function, line 561) `int pv_placeholder_color(const css_style *ph);`
  - `pv_set_input_select_opts` (function, line 562) `void pv_set_input_select_opts(pv_view *v, const char *select_opts);`
  - `pv_free` (function, line 565) `void pv_free(pv_view *v);`
  - `node_next` (function, line 566) `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root);`
  - `pv_link_table` (function, line 568) `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *ids);`
  - `is_block_tag` (function, line 569) `int is_block_tag(lxb_tag_id_t t);`
  - `is_block_like` (function, line 570) `int is_block_like(lxb_tag_id_t t, css_display display);`
  - `is_out_of_flow` (function, line 571) `int is_out_of_flow(const css_style *cs);`
  - `is_block_like_style` (function, line 572) `int is_block_like_style(lxb_tag_id_t t, const css_style *cs);`
  - `generates_box_style` (function, line 573) `int generates_box_style(lxb_tag_id_t t, const css_style *cs);`
  - `causes_block_break` (function, line 574) `int causes_block_break(lxb_tag_id_t t, css_display display);`
  - `pre_ancestor` (function, line 575) `int pre_ancestor(const lxb_dom_node_t *n);`
  - `text_node_is_blank` (function, line 576) `int text_node_is_blank(const lxb_dom_node_t *c);`
  - `heading_level` (function, line 578) `int heading_level(lxb_tag_id_t t);`
  - `node_tag` (function, line 579) `lxb_tag_id_t node_tag(const lxb_dom_node_t *n);`
  - `in_skipped_subtree` (function, line 580) `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, int js_enabled);`
  - `font_color_attr` (function, line 582) `int font_color_attr(lxb_dom_element_t *el);`
  - `item_ordinal` (function, line 583) `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item);`
  - `pv_text_ext_reset` (function, line 584) `void pv_text_ext_reset(pv_text_ext *e);`
  - `pv_text_ext_merge` (function, line 585) `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs);`
  - `css_has_hbox` (function, line 586) `int css_has_hbox(const css_style *cs);`
  - `pv_mauto_of` (function, line 587) `int pv_mauto_of(const css_style *cs);`
  - `css_hbox_resolve` (function, line 588) `void css_hbox_resolve(const css_style *cs, pv_box_info *out);`
  - `pv_control_frame_cleared` (function, line 589) `int pv_control_frame_cleared(const css_style *cs);`
  - `ua_field_background` (function, line 590) `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color);`
  - `css_has_boxdeco` (function, line 591) `int css_has_boxdeco(const css_style *cs);`
  - `cont_reg_init` (function, line 592) `int cont_reg_init(pv_container_reg *reg, size_t cap);`
  - `cont_reg_free` (function, line 593) `void cont_reg_free(pv_container_reg *reg);`
  - `container_id` (function, line 594) `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node);`
  - `link_cont_chain` (function, line 595) `void link_cont_chain(pv_container_reg *reg, pv_item_track *tr, const pv_cont_info *cont);`
  - `link_table_cont` (function, line 597) `void link_table_cont(pv_container_reg *reg, pv_item_track *tr, int cid, const pv_cont_info *cont);`
  - `annotate_flow_run` (function, line 599) `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const pv_cont_info *cont, const...`
  - `box_reg_has` (function, line 605) `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node);`
  - `box_reg_free` (function, line 606) `void box_reg_free(pv_box_reg *r);`
  - `box_reg_id` (function, line 607) `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px);`
  - `pseudo_box_reg` (function, line 609) `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double font_px);`
  - `pseudo_inline_reg` (function, line 612) `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double...`
  - `pseudo_generates_box` (function, line 614) `int pseudo_generates_box(const css_style *ps);`
  - `pseudo_is_oof` (function, line 615) `int pseudo_is_oof(const css_style *ps);`
  - `pseudo_inline_box` (function, line 616) `int pseudo_inline_box(const css_style *ps);`
  - `pseudo_text_style` (function, line 617) `void pseudo_text_style(const css_style *ps, int ctx_color, int ctx_bold, int ctx_italic, int *color, int *bold, int...`
  - `pseudo_is_block` (function, line 619) `int pseudo_is_block(const css_style *ps);`
  - `pseudo_key` (function, line 620) `const void *pseudo_key(const lxb_dom_node_t *el, int which);`
  - `pv_style_cache_init` (function, line 621) `int pv_style_cache_init(pv_style_cache *c);`
  - `pv_style_cache_free` (function, line 622) `void pv_style_cache_free(pv_style_cache *c);`
  - `pv_style_cache_reserve` (function, line 623) `void pv_style_cache_reserve(pv_style_cache *c, size_t n);`
  - `pv_cached_font_px` (function, line 629) `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node);`
  - `pv_parent_element` (function, line 630) `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el);`
  - `pv_table_spacing` (function, line 631) `int pv_table_spacing(const css_style *cs);`
  - `cached_element_style_ref` (function, line 632) `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_inherited_color` (function, line 634) `int pv_inherited_color(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `svg_css_paint_attrs` (function, line 638) `void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, char *out, size_t cap);`
  - `inherited_text_color` (function, line 640) `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);`
  - `is_inline_container_style` (function, line 642) `int is_inline_container_style(const css_style *cs);`
  - `parent_is_author_container` (function, line 643) `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);`
  - `box_reg_id_ex` (function, line 645) `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px, const css_sheet...`
  - `subtree_is_oof` (function, line 649) `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `apply_css_replaced_size` (function, line 651) `void apply_css_replaced_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih);`
  - `css_replaced_h_fixed` (function, line 653) `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `nearest_ancestor_content_width` (function, line 655) `int nearest_ancestor_content_width(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...`
  - `nearest_ancestor_definite_height` (function, line 660) `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...`
  - `parse_pct_attr` (function, line 663) `int parse_pct_attr(const lxb_char_t *s, size_t len);`
  - `css_to_fx_justify` (function, line 664) `int css_to_fx_justify(css_justify j);`
  - `mono_generic_size` (function, line 665) `void mono_generic_size(const pv_text_ext *ext, int *font_scale);`
  - `flex_column_flows_as_block` (function, line 666) `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache...`
  - `col_free_share` (function, line 668) `int col_free_share(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache, int...`
  - `is_layout_container` (function, line 670) `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache);`
  - `css_inline_boxdeco` (function, line 672) `int css_inline_boxdeco(const css_style *cs);`
  - `li_is_list_item` (function, line 673) `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_deep_text_oof_before` (function, line 675) `int pv_deep_text_oof_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_element_has_before` (function, line 677) `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
  - `cap` (function, line 680) `* depth cap (the caller then keeps n's own run). */ int has_flow_content(const lxb_dom_node_t *n, const...`
  - `subtree_has_own_text` (function, line 683) `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...`
  - `media_has_source` (function, line 686) `int media_has_source(const lxb_dom_node_t *n);`
  - `element_is_content_leaf` (function, line 687) `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
  - `resolve_context` (function, line 689) `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, const char **href...`
  - `out` (function, line 702) `* attributes and display:none descendants left out (src/pv_svg_markup.c). NULL past * SV_MAX_INPUT /...`
  - `collapse_ws` (function, line 707) `char *collapse_ws(const char *s, size_t n);`
  - `pv_frame_marked` (function, line 708) `int pv_frame_marked(const lxb_dom_node_t *n);`
  - `parse_dim` (function, line 709) `int parse_dim(const lxb_char_t *s, size_t len);`
  - `srcset_best_url` (function, line 710) `void srcset_best_url(const lxb_char_t *srcset, size_t len, int slot_width, const char **out, size_t *out_len);`
  - `srcset_slot_width` (function, line 713) `int srcset_slot_width(const lxb_char_t *sizes, size_t slen, int viewport_w);`
  - `srcset_first_url` (function, line 715) `void srcset_first_url(const lxb_char_t *srcset, size_t len, const char **out, size_t *out_len);`
  - `find_body` (function, line 717) `lxb_dom_node_t *find_body(lxb_dom_node_t *root);`
  - `root_style_dup` (function, line 719) `char *root_style_dup(const pv_root_els *roots);`
  - `root_els_match` (function, line 720) `int root_els_match(void *ctx, const css_sel *sel);`
  - `collect_root_scope` (function, line 721) `char *collect_root_scope(lxb_dom_node_t *root);`
  - `acquire_page_sheet` (function, line 722) `shc_sheet *acquire_page_sheet(lxb_dom_node_t *root, const char *extern_css, size_t extern_len, int prefers_dark, int...`
  - `forms_free` (function, line 725) `void forms_free(form_table *ft);`
  - `attr_dup` (function, line 726) `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen);`
  - `forms_add` (function, line 727) `int forms_add(form_table *ft, const lxb_dom_node_t *node);`
  - `form_for` (function, line 728) `int form_for(const form_table *ft, const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
  - `collect_text` (function, line 730) `char *collect_text(const lxb_dom_node_t *el);`
  - `control_chars` (function, line 732) `int control_chars(lxb_dom_element_t *el, const char *name);`
  - `describe_control` (function, line 733) `int describe_control(lxb_dom_element_t *el, lxb_tag_id_t tag, const lxb_dom_node_t *node, pv_input_type *out_type...`
  - `list_marker` (function, line 737) `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style, char *out, size_t cap);`
  - `nearest_table` (function, line 740) `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);`
  - `nearest_row` (function, line 742) `const lxb_dom_node_t *nearest_row(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);`
  - `parent_is_table_internal` (function, line 744) `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr);`
  - `cell_has_nested_table` (function, line 745) `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr);`
  - `cell_span_attr` (function, line 746) `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, long max);`
  - `table_cell_pos` (function, line 748) `int table_cell_pos(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, int *row, int *col);`
  - `cell_is_walked` (function, line 750) `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr);`
  - `cell_is_grid_item` (function, line 751) `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base, pv_flow_reg *fr);`
  - `in_collected_cell` (function, line 753) `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base, pv_flow_reg *fr);`
  - `table_columns` (function, line 755) `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr);`
  - `in_hidden_subtree` (function, line 756) `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...`
  - `in_boilerplate_subtree` (function, line 759) `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
  - `in_closed_details_subtree` (function, line 760) `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
  - `annotate_replaced_run` (function, line 761) `void annotate_replaced_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, pv_cont_info *cont, const...`
  - `pv_root_insets` (function, line 766) `void pv_root_insets(const css_style *body, int out[4]);`
  - `collect_page_css` (function, line 767) `char *collect_page_css(lxb_dom_node_t *root, const char *extern_css, size_t extern_len, size_t *outlen);`
  - `pv_counters_pass` (function, line 769) `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);`
  - `bg_from_inline` (function, line 770) `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block, const css_sheet *sheet, pv_style_cache *cache);`
  - `append_hidden_controls` (function, line 772) `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache...`
  - `FREEDOM_PAGE_VIEW_INTERNAL_H` (macro, line 7) `#define FREEDOM_PAGE_VIEW_INTERNAL_H`
  - `PV_MAX_DIM` (macro, line 55) `#define PV_MAX_DIM`
  - `PV_FONT_REL_MIN` (macro, line 60) `#define PV_FONT_REL_MIN`
  - `PV_FONT_REL_MAX` (macro, line 61) `#define PV_FONT_REL_MAX`
  - `PV_FONT_CHAIN_MAX` (macro, line 67) `#define PV_FONT_CHAIN_MAX`
  - `PV_NODE_MAP_INIT_CAP` (macro, line 83) `#define PV_NODE_MAP_INIT_CAP`
  - `PV_COLOR_TOKEN_MAX` (macro, line 95) `#define PV_COLOR_TOKEN_MAX`
  - `PV_MAX_GRID_COLS` (macro, line 103) `#define PV_MAX_GRID_COLS`
  - `PV_MAX_BOXES` (macro, line 111) `#define PV_MAX_BOXES`
  - `PV_ATOM_SPACE_MAX` (macro, line 216) `#define PV_ATOM_SPACE_MAX`
  - `PV_STYLE_RETIRE_MAX` (macro, line 324) `#define PV_STYLE_RETIRE_MAX`
  - `PV_CQ_NODES_MAX` (macro, line 368) `#define PV_CQ_NODES_MAX`
  - `PV_STYLE_RESERVE_MAX` (macro, line 372) `#define PV_STYLE_RESERVE_MAX`
  - `PV_MAX_INLINE_ROW_ITEMS` (macro, line 403) `#define PV_MAX_INLINE_ROW_ITEMS`
  - `PV_TEXTLESS_DEPTH_MAX` (macro, line 407) `#define PV_TEXTLESS_DEPTH_MAX`
  - `PV_FRAME_URL_MAX` (macro, line 417) `#define PV_FRAME_URL_MAX`
  - `PV_CELL_NESTED` (macro, line 461) `#define PV_CELL_NESTED`
  - `PV_CELL_RICH` (macro, line 462) `#define PV_CELL_RICH`
  - `PV_MAX_STYLE_BYTES` (macro, line 467) `#define PV_MAX_STYLE_BYTES`
  - `PV_UA_BUTTON_FACE` (macro, line 625) `#define PV_UA_BUTTON_FACE`
  - `PV_UA_BUTTON_EDGE` (macro, line 626) `#define PV_UA_BUTTON_EDGE`
  - `PV_UA_BUTTON_RADIUS` (macro, line 627) `#define PV_UA_BUTTON_RADIUS`
  - `PV_UA_FIELD_RADIUS` (macro, line 628) `#define PV_UA_FIELD_RADIUS`
  - `PV_SVG_MARKUP_DEPTH` (macro, line 704) `#define PV_SVG_MARKUP_DEPTH`
- Depends on: `include/box_style.h`, `include/box_tree.h`, `include/css.h`, `include/css_chain.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_vars.h`, `include/dom.h`, `include/flex_layout.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/page_view.h`, `include/pres_hints.h`, `include/sheet_cache.h`, `include/svg_render.h`, `include/util.h`
- Imported by: `src/page_view.c`, `src/pv_container.c`, `src/pv_inline.c`, `src/pv_live.c`, `src/pv_media.c`, `src/pv_style.c`, `src/pv_svg_markup.c`, `tests/test_page_view.c`

## src/pdf_export.c
- Layer: utility
- Language: c
- Symbols:
  - `pe_safe_basename` (function, line 25) `pe_status pe_safe_basename(const char *title, char *out, size_t outsz)`
  - `pe_build_path_ext` (function, line 66) `pe_status pe_build_path_ext(const char *dir, const char *title, const char *ext,
                ...`
  - `pe_build_path` (function, line 91) `pe_status pe_build_path(const char *dir, const char *title, char *out, size_t outsz)`
  - `pe_paginate` (function, line 95) `size_t pe_paginate(const double *tops, const double *heights, size_t n,
                   double...`
- Depends on: `include/pdf_export.h`

## src/perf_trace.c
- Layer: utility
- Language: c
- Symbols:
  - `pt_init` (function, line 16) `void pt_init(pt_trace *t)`
  - `pt_elapsed_us` (function, line 21) `uint64_t pt_elapsed_us(uint64_t start_us, uint64_t end_us)`
  - `pt_record` (function, line 26) `void pt_record(pt_trace *t, pt_stage stage, uint64_t elapsed_us)`
  - `pt_count` (function, line 35) `size_t pt_count(const pt_trace *t, pt_stage stage)`
  - `pt_last_us` (function, line 40) `uint64_t pt_last_us(const pt_trace *t, pt_stage stage)`
  - `pt_min_us` (function, line 49) `uint64_t pt_min_us(const pt_trace *t, pt_stage stage)`
  - `pt_max_us` (function, line 60) `uint64_t pt_max_us(const pt_trace *t, pt_stage stage)`
  - `cmp_u64` (function, line 71) `static int cmp_u64(const void *a, const void *b)`
  - `pt_median_us` (function, line 79) `uint64_t pt_median_us(const pt_trace *t, pt_stage stage)`
  - `pt_stage_name` (function, line 89) `const char *pt_stage_name(pt_stage stage)`
  - `pt_format` (function, line 109) `size_t pt_format(const pt_trace *t, char *buf, size_t cap)`
  - `PT_LINE_CAP` (macro, line 107) `#define PT_LINE_CAP`
- Depends on: `include/perf_trace.h`

## src/popup_link.c
- Layer: utility
- Language: c
- Symbols:
  - `pl_init` (function, line 10) `void pl_init(pl_table *t)`
  - `find_popup` (function, line 14) `static const pl_link_entry *find_popup(const pl_table *t, uint32_t popup)`
  - `find_token` (function, line 21) `static const pl_link_entry *find_token(const pl_table *t, uint32_t opener, int token)`
  - `pl_link` (function, line 28) `int pl_link(pl_table *t, uint32_t opener_uid, uint32_t popup_uid, int token)`
  - `pl_opener_of` (function, line 42) `int pl_opener_of(const pl_table *t, uint32_t popup_uid, uint32_t *opener_uid, int *token)`
  - `pl_popup_of` (function, line 50) `uint32_t pl_popup_of(const pl_table *t, uint32_t opener_uid, int token)`
  - `pl_route` (function, line 55) `int pl_route(const pl_table *t, uint32_t from_uid, int id, uint32_t *dest_uid, char *rel, size_t ...`
  - `pl_gone` (function, line 65) `size_t pl_gone(pl_table *t, uint32_t uid, pl_note *out, size_t cap)`
- Depends on: `include/popup_link.h`

## src/pq_seal.c
- Doc: derive_key: pqs_status pqs_import(const uint8_t *der, size_t len, pqs_keys **out) { if (der ==...
- Layer: utility
- Language: c
- Symbols:
  - `pqs_keys` (struct, line 19)
  - `pqs_buf_free` (function, line 23) `void pqs_buf_free(uint8_t *buf, size_t len)`
  - `pqs_free` (function, line 29) `void pqs_free(pqs_keys *k)`
  - `keys_wrap` (function, line 35) `static pqs_keys *keys_wrap(EVP_PKEY *pkey)`
  - `pqs_generate` (function, line 42) `pqs_status pqs_generate(pqs_keys **out)`
  - `pqs_export` (function, line 55) `pqs_status pqs_export(const pqs_keys *k, uint8_t **der, size_t *len)`
  - `pqs_import` (function, line 68) `pqs_status pqs_import(const uint8_t *der, size_t len, pqs_keys **out)`
  - `derive_key` (function, line 81) `static int derive_key(const uint8_t ss[PQS_SS_LEN], const uint8_t wrap[LS_KEY_LEN],
             ...`
  - `pqs_seal` (function, line 106) `pqs_status pqs_seal(const pqs_keys *k, const uint8_t wrap[LS_KEY_LEN],
                    const ...`
  - `pqs_open` (function, line 147) `pqs_status pqs_open(const pqs_keys *k, const uint8_t wrap[LS_KEY_LEN],
                    const ...`
  - `PQS_SS_LEN` (macro, line 17) `#define PQS_SS_LEN`
- Depends on: `include/pq_seal.h`

## src/prefetch.c
- Doc: ci_starts: static int is_ws(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' ||...
- Layer: utility
- Language: c
- Symbols:
  - `attr_span` (struct, line 66)
  - `is_ws` (function, line 27) `static int is_ws(char c)`
  - `is_name_char` (function, line 31) `static int is_name_char(char c)`
  - `lower` (function, line 36) `static int lower(int c)`
  - `ci_starts` (function, line 41) `static int ci_starts(const char *p, const char *end, const char *kw)`
  - `ci_find` (function, line 50) `static const char *ci_find(const char *p, const char *end, const char *kw)`
  - `ci_eq_span` (function, line 59) `static int ci_eq_span(const char *s, size_t n, const char *kw)`
  - `emit` (function, line 121) `static void emit(pf_list *out, pf_kind kind, const char *val, size_t vlen)`
  - `pf_scan` (function, line 134) `int pf_scan(const char *html, size_t len, pf_list *out)`
  - `pf_list_free` (function, line 203) `void pf_list_free(pf_list *l)`
  - `js_ident_ch` (function, line 214) `static int js_ident_ch(char c)`
  - `js_skip_ws` (function, line 219) `static size_t js_skip_ws(const char *s, size_t i, size_t n)`
  - `js_skip_string` (function, line 226) `static size_t js_skip_string(const char *s, size_t i, size_t n)`
  - `js_take_spec` (function, line 233) `static void js_take_spec(const char *s, size_t i, size_t n,
                         char (*out)[...`
  - `pf_scan_imports` (function, line 248) `size_t pf_scan_imports(const char *js, size_t len, char (*out)[PF_SPEC_MAX], size_t cap)`
  - `pf_pool_add` (function, line 295) `int pf_pool_add(pf_pool *p, const char *url)`
  - `pf_is_js` (function, line 319) `static int pf_is_js(const char *url, const char *ctype)`
  - `pf_url_cb` (function, line 327) `static int pf_url_cb(void *ctx, const char *base, const char *ref, char *out, size_t outsz)`
  - `pf_url_shaped` (function, line 332) `static int pf_url_shaped(const char *sp)`
  - `pf_follow_imports` (function, line 341) `static void pf_follow_imports(pf_pool *p, const char *base, const char *body, size_t len)`
  - `pf_worker` (function, line 357) `static void *pf_worker(void *arg)`
  - `pf_pool_start` (function, line 397) `int pf_pool_start(pf_pool *p, const char *const *urls, size_t nurls,
                  pf_fetch_f...`
  - `pool_start` (function, line 404) `static int pool_start(pf_pool *p, const char *const *urls, const int *dests, size_t nurls,
      ...`
  - `pf_pool_take` (function, line 455) `int pf_pool_take(pf_pool *p, const char *url, int *rc, int *status,
                 char **body,...`
  - `pf_find_importmap` (function, line 494) `int pf_find_importmap(const char *html, size_t len, size_t *start, size_t *n)`
  - `pf_pool_start_page` (function, line 515) `int pf_pool_start_page(pf_pool *p, const char *html, size_t len, const char *page_url,
          ...`
  - `pf_pool_finish` (function, line 554) `void pf_pool_finish(pf_pool *p)`
  - `pf_pooled_fetch` (function, line 575) `int pf_pooled_fetch(void *vctx, const char *method, const char *url,
                    const ch...`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `PF_MAX_URL` (macro, line 25) `#define PF_MAX_URL`
- Depends on: `include/import_map.h`, `include/prefetch.h`, `include/req_meta.h`, `include/url.h`

## src/prefs.c
- Doc: url_valid: A representable URL: 1..PREFS_MAX_URL-1 bytes, no control bytes, no DEL. * Space is...
- Layer: utility
- Language: c
- Symbols:
  - `sbuf` (struct, line 391)
  - `url_valid` (function, line 27) `static int url_valid(const char *url)`
  - `title_clean` (function, line 40) `static char *title_clean(const char *src)`
  - `prefs_init` (function, line 67) `void prefs_init(prefs_state *p)`
  - `prefs_free` (function, line 77) `void prefs_free(prefs_state *p)`
  - `bookmark_push` (function, line 94) `static prefs_status bookmark_push(prefs_state *p, const char *url, const char *title)`
  - `history_push_back` (function, line 112) `static prefs_status history_push_back(prefs_state *p, const char *url)`
  - `prefs_bookmark_index` (function, line 128) `int prefs_bookmark_index(const prefs_state *p, const char *url)`
  - `prefs_bookmark_toggle` (function, line 135) `prefs_status prefs_bookmark_toggle(prefs_state *p, const char *url,
                             ...`
  - `prefs_history_add` (function, line 155) `prefs_status prefs_history_add(prefs_state *p, const char *url)`
  - `prefs_format` (function, line 186) `prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len)`
  - `apply_kv` (function, line 238) `static void apply_kv(prefs_state *out, const char *key, long val)`
  - `prefs_parse` (function, line 258) `prefs_status prefs_parse(const char *text, size_t len, prefs_state *out)`
  - `ci_eq` (function, line 324) `static int ci_eq(char a, char b)`
  - `ci_starts` (function, line 330) `static int ci_starts(const char *s, const char *q)`
  - `ci_contains` (function, line 338) `static int ci_contains(const char *s, const char *q)`
  - `url_prefix_match` (function, line 347) `static int url_prefix_match(const char *url, const char *q)`
  - `sugg_push` (function, line 359) `static void sugg_push(char *out, size_t row_len, int max_rows, int *n,
                      cons...`
  - `prefs_suggest` (function, line 368) `int prefs_suggest(const prefs_state *p, const char *query,
                  char *out, size_t ro...`
  - `sb_put` (function, line 393) `static void sb_put(sbuf *b, const char *s, size_t n)`
  - `sb_str` (function, line 408) `static void sb_str(sbuf *b, const char *s)`
  - `sb_esc` (function, line 411) `static void sb_esc(sbuf *b, const char *s)`
  - `sb_link_item` (function, line 424) `static void sb_link_item(sbuf *b, const char *url, const char *label)`
  - `prefs_bookmarks_page` (function, line 432) `prefs_status prefs_bookmarks_page(const prefs_state *p, char **out, size_t *out_len)`
  - `_POSIX_C_SOURCE` (macro, line 11) `#define _POSIX_C_SOURCE`
  - `PREFS_MAGIC` (macro, line 21) `#define PREFS_MAGIC`
- Depends on: `include/prefs.h`, `include/url.h`, `include/zoom.h`

## src/pres_hints.c
- Doc: pres_hints (ph_) -- see include/pres_hints.h and spec/pres_hints.md.
- Layer: utility
- Language: c
- Symbols:
  - `ph_is_space` (function, line 10) `static int ph_is_space(char c)`
  - `ph_parse_dimension` (function, line 14) `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille)`
  - `ph_ci_eq` (function, line 42) `static int ph_ci_eq(const char *s, size_t len, const char *word)`
  - `ph_align` (function, line 53) `static css_align ph_align(ph_attr_fn get, void *ctx)`
  - `ph_width` (function, line 64) `static void ph_width(ph_attr_fn get, void *ctx, css_style *cs)`
  - `ph_is_heading` (function, line 76) `static int ph_is_heading(const char *tag)`
  - `ph_color` (function, line 81) `static int ph_color(ph_attr_fn get, void *ctx, const char *name)`
  - `ph_bgcolor` (function, line 93) `static void ph_bgcolor(ph_attr_fn get, void *ctx, css_style *cs)`
  - `ph_hr` (function, line 100) `static void ph_hr(ph_attr_fn get, void *ctx, css_style *cs)`
  - `ph_apply` (function, line 133) `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs)`
  - `ph_parse_nonneg` (function, line 181) `int ph_parse_nonneg(const char *s, size_t len, int *out)`
  - `ph_table_cellpadding` (function, line 197) `int ph_table_cellpadding(ph_attr_fn get, void *ctx)`
  - `ph_cell_padding` (function, line 205) `void ph_cell_padding(int cellpad, css_style *cs)`
  - `PH_PER_MILLE_MAX` (macro, line 8) `#define PH_PER_MILLE_MAX`
- Depends on: `include/css_color.h`, `include/pres_hints.h`

## src/profile.c
- Doc: keyfile_create: #include <unistd.h> #include <openssl/crypto.h> #include <openssl/rand.h>...
- Layer: utility
- Language: c
- Symbols:
  - `join_path` (function, line 29) `static int join_path(const profile_ctx *ctx, const char *name,
                     char *out, si...`
  - `keyfile_create` (function, line 36) `static profile_status keyfile_create(const char *dir, const char *path,
                         ...`
  - `profile_open` (function, line 59) `profile_status profile_open(profile_ctx *ctx, const char *dir)`
  - `map_ds` (function, line 98) `static profile_status map_ds(ds_status ds)`
  - `profile_load` (function, line 112) `profile_status profile_load(const profile_ctx *ctx, prefs_state *out)`
  - `profile_save` (function, line 133) `profile_status profile_save(const profile_ctx *ctx, const prefs_state *p)`
  - `profile_close` (function, line 149) `void profile_close(profile_ctx *ctx)`
  - `_POSIX_C_SOURCE` (macro, line 11) `#define _POSIX_C_SOURCE`
  - `PROFILE_KEYFILE_LEN` (macro, line 27) `#define PROFILE_KEYFILE_LEN`
- Depends on: `include/disk_store.h`, `include/profile.h`

## src/pv_canvas.c
- Layer: utility
- Language: c
- Symbols:
  - `pv_canvas_add` (function, line 12) `pv_status pv_canvas_add(pv_view *v, int32_t node, uint32_t w, uint32_t h, const uint8_t *argb)`
  - `pv_canvas_find` (function, line 37) `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node)`
  - `pv_canvas_count` (function, line 43) `size_t pv_canvas_count(const pv_view *v)`
  - `pv_canvas_at` (function, line 45) `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i)`
  - `pv_canvas_clear` (function, line 49) `void pv_canvas_clear(pv_view *v)`
  - `pv_canvas_src_node` (function, line 58) `int32_t pv_canvas_src_node(const char *src)`
- Depends on: `include/freedom_config.h`, `include/page_view.h`

## src/pv_container.c
- Doc: node_next: pv_container — author flex/grid containers as structure: the builder helpers, the...
- Layer: infrastructure
- Language: c
- Symbols:
  - `node_next` (function, line 14) `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)`
  - `is_block_tag` (function, line 24) `int is_block_tag(lxb_tag_id_t t)`
  - `is_block_like` (function, line 49) `int is_block_like(lxb_tag_id_t t, css_display display)`
  - `resolves` (function, line 78) `* box_tree already resolves (R4/R8) had nothing to place -- every badge/close
 * button/tooltip w...`
  - `is_block_like_style` (function, line 90) `int is_block_like_style(lxb_tag_id_t t, const css_style *cs)`
  - `generates_box` (function, line 94) `static int generates_box(lxb_tag_id_t t, css_display display)`
  - `generates_box_style` (function, line 106) `int generates_box_style(lxb_tag_id_t t, const css_style *cs)`
  - `causes_block_break` (function, line 113) `int causes_block_break(lxb_tag_id_t t, css_display display)`
  - `pre_ancestor` (function, line 126) `int pre_ancestor(const lxb_dom_node_t *n)`
  - `text_node_is_blank` (function, line 137) `int text_node_is_blank(const lxb_dom_node_t *c)`
  - `ua_tag_of` (function, line 158) `bx_ua_tag ua_tag_of(lxb_tag_id_t t)`
  - `heading_level` (function, line 180) `int heading_level(lxb_tag_id_t t)`
  - `is_skipped_tag` (function, line 192) `static int is_skipped_tag(lxb_tag_id_t t)`
  - `node_tag` (function, line 213) `lxb_tag_id_t node_tag(const lxb_dom_node_t *n)`
  - `in_skipped_subtree` (function, line 221) `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                     ...`
  - `color_attr` (function, line 240) `static int color_attr(lxb_dom_element_t *el, const char *name, size_t name_len)`
  - `font_color_attr` (function, line 257) `int font_color_attr(lxb_dom_element_t *el)`
  - `item_space_before` (function, line 260) `static int item_space_before(const lxb_dom_node_t *item)`
  - `item_ordinal` (function, line 275) `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item)`
  - `pv_content_hidden` (function, line 302) `int pv_content_hidden(int box_hidden, int run_visibility)`
  - `pv_text_ext_reset` (function, line 308) `void pv_text_ext_reset(pv_text_ext *e)`
  - `pv_text_ext_merge` (function, line 340) `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs)`
  - `css_has_hbox` (function, line 413) `int css_has_hbox(const css_style *cs)`
  - `pv_mauto_of` (function, line 427) `int pv_mauto_of(const css_style *cs)`
  - `css_hbox_resolve` (function, line 434) `void css_hbox_resolve(const css_style *cs, pv_box_info *out)`
  - `css_has_position` (function, line 500) `static int css_has_position(const css_style *cs)`
  - `border_side_cleared` (function, line 507) `static int border_side_cleared(int width, int style)`
  - `pv_control_frame_cleared` (function, line 513) `int pv_control_frame_cleared(const css_style *cs)`
  - `ua_field_background` (function, line 525) `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color)`
  - `css_has_boxdeco` (function, line 532) `int css_has_boxdeco(const css_style *cs)`
  - `cont_def_reset` (function, line 664) `static void cont_def_reset(pv_cont_def *d)`
  - `cont_reg_init` (function, line 684) `int cont_reg_init(pv_container_reg *reg, size_t cap)`
  - `cont_reg_free` (function, line 697) `void cont_reg_free(pv_container_reg *reg)`
  - `container_id` (function, line 703) `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node)`
  - `annotate_flow_run` (function, line 792) `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items,
                 ...`
  - `after_pending_emit` (function, line 821) `pv_status after_pending_emit(pv_view *v, pv_container_reg *reg, pv_item_track *items,
           ...`
  - `trying` (function, line 849) `* a real page passes without trying (slashdot's front page saturates it), and past
 * it box_reg_...`
  - `box_reg_has` (function, line 878) `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node)`
  - `box_reg_free` (function, line 884) `void box_reg_free(pv_box_reg *r)`
  - `border_side_off` (function, line 890) `static int border_side_off(int style)`
  - `boxdef_from_style` (function, line 897) `static void boxdef_from_style(pv_box_def *d, const css_style *cs)`
  - `box_reg_id` (function, line 1158) `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
                  ...`
  - `pseudo_box_reg` (function, line 1187) `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,
                          ...`
  - `pseudo_inline_reg` (function, line 1205) `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,
                      c...`
  - `pseudo_generates_box` (function, line 1231) `int pseudo_generates_box(const css_style *ps)`
  - `pv_link_table` (function, line 1244) `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *...`
  - `content` (function, line 218) `* a <noscript> ancestor also suppresses content (the script would run, so the * fallback is hidden);`
  - `it` (function, line 298) `* it (they inherit in CSS). list_style drives the <li> marker (structural);`
  - `here` (function, line 1009) `* always 0 here (the engine sizes boxes by their content). An intrinsic * keyword on the block axis (CSS Sizing 3...`
  - `glyphs` (function, line 1060) `* glyphs (the runs carry it as their fill source);`
  - `_POSIX_C_SOURCE` (macro, line 6) `#define _POSIX_C_SOURCE`
- Depends on: `src/page_view_internal.h`


Next: [KB_src_p12.md](KB_src_p12.md)
