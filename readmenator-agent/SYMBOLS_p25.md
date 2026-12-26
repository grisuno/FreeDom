# Symbols (page 25 of 41)
Previous: [SYMBOLS_p24.md](SYMBOLS_p24.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `is_inline_container_style` | function | `src/page_view_internal.h:746` | `int is_inline_container_style(const css_style *cs);` |
| `is_layout_container` | function | `src/page_view_internal.h:779` | `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache);` |
| `is_layout_item` | function | `src/page_view_internal.h:778` | `int is_layout_item(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `is_mono_tag` | function | `src/page_view_internal.h:621` | `int is_mono_tag(lxb_tag_id_t t);` |
| `is_out_of_flow` | function | `src/page_view_internal.h:601` | `int is_out_of_flow(const css_style *cs);` |
| `it` | function | `src/page_view_internal.h:330` | `* that stretch to it (Flexbox 9.8 rule 1);` |
| `item_ordinal` | function | `src/page_view_internal.h:631` | `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item);` |
| `li_is_list_item` | function | `src/page_view_internal.h:782` | `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet, pv_style_cache *cache);` |
| `link_cont_chain` | function | `src/page_view_internal.h:644` | `void link_cont_chain(pv_container_reg *reg, pv_item_track *tr, const pv_cont_info *cont);` |
| `link_table_cont` | function | `src/page_view_internal.h:646` | `void link_table_cont(pv_container_reg *reg, pv_item_track *tr, int cid, const pv_cont_info *cont);` |
| `list_marker` | function | `src/page_view_internal.h:848` | `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style, char *out, size_t cap);` |
| `mb` | type_alias | `src/page_view_internal.h:222` | `typedef struct pv_box_info { int l, r, w, center, mt, mb;` |
| `media_has_source` | function | `src/page_view_internal.h:795` | `int media_has_source(const lxb_dom_node_t *n);` |
| `mono_generic_size` | function | `src/page_view_internal.h:773` | `void mono_generic_size(const pv_text_ext *ext, int *font_scale);` |
| `nearest_ancestor_content_width` | function | `src/page_view_internal.h:763` | `int nearest_ancestor_content_width(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...` |
| `nearest_ancestor_definite_height` | function | `src/page_view_internal.h:768` | `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...` |
| `nearest_row` | function | `src/page_view_internal.h:853` | `const lxb_dom_node_t *nearest_row(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);` |
| `nearest_table` | function | `src/page_view_internal.h:851` | `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);` |
| `node_next` | function | `src/page_view_internal.h:595` | `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root);` |
| `node_tag` | function | `src/page_view_internal.h:627` | `lxb_tag_id_t node_tag(const lxb_dom_node_t *n);` |
| `one` | function | `src/page_view_internal.h:759` | `* undeclared one (spec/frame_broker.md 12). */ void frame_zero_size(lxb_dom_element_t *el, const css_sheet *sheet...` |
| `oof_line` | struct | `src/page_view_internal.h:276` | `` |
| `oof_line_step` | function | `src/page_view_internal.h:682` | `int oof_line_step(oof_line *o, int oof, int *pending_break, const lxb_dom_node_t **prev_block);` |
| `out` | function | `src/page_view_internal.h:811` | `* attributes and display:none descendants left out (src/pv_svg_markup.c). NULL past * SV_MAX_INPUT /...` |
| `parent_is_author_container` | function | `src/page_view_internal.h:748` | `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);` |
| `parent_is_table_internal` | function | `src/page_view_internal.h:855` | `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr);` |
| `parse_dim` | function | `src/page_view_internal.h:818` | `int parse_dim(const lxb_char_t *s, size_t len);` |
| `parse_pct_attr` | function | `src/page_view_internal.h:771` | `int parse_pct_attr(const lxb_char_t *s, size_t len);` |
| `parse_svg_dim` | function | `src/page_view_internal.h:819` | `int parse_svg_dim(const lxb_char_t *s, size_t len, double font_px);` |
| `pending` | type_alias | `src/page_view_internal.h:276` | `typedef struct oof_line { int in, pending;` |
| `pre_ancestor` | function | `src/page_view_internal.h:623` | `int pre_ancestor(const lxb_dom_node_t *n);` |
| `pseudo_box_reg` | function | `src/page_view_internal.h:659` | `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double font_px);` |
| `pseudo_generates_box` | function | `src/page_view_internal.h:664` | `int pseudo_generates_box(const css_style *ps);` |
| `pseudo_inline_box` | function | `src/page_view_internal.h:666` | `int pseudo_inline_box(const css_style *ps);` |
| `pseudo_inline_reg` | function | `src/page_view_internal.h:662` | `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double...` |
| `pseudo_is_block` | function | `src/page_view_internal.h:673` | `int pseudo_is_block(const css_style *ps);` |
| `pseudo_is_oof` | function | `src/page_view_internal.h:665` | `int pseudo_is_oof(const css_style *ps);` |
| `pseudo_key` | function | `src/page_view_internal.h:674` | `const void *pseudo_key(const lxb_dom_node_t *el, int which);` |
| `pseudo_text_ext` | function | `src/page_view_internal.h:670` | `void pseudo_text_ext(pv_text_ext *e, const css_style *ps);` |
| `pseudo_text_style` | function | `src/page_view_internal.h:671` | `void pseudo_text_style(const css_style *ps, int ctx_color, int ctx_bold, int ctx_italic, int *color, int *bold, int...` |
| `pv_after_pending` | struct | `src/page_view_internal.h:258` | `` |
| `pv_box_info` | struct | `src/page_view_internal.h:222` | `` |
| `pv_box_reg` | struct | `src/page_view_internal.h:286` | `` |
| `pv_cached_font_px` | function | `src/page_view_internal.h:730` | `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node);` |
| `pv_cached_line_scale` | function | `src/page_view_internal.h:731` | `int pv_cached_line_scale(const pv_style_cache *cache, const lxb_dom_node_t *node);` |
| `pv_cached_style` | function | `src/page_view_internal.h:892` | `css_style *pv_cached_style(pv_style_cache *cache, const lxb_dom_node_t *node);` |
| `pv_cached_vars` | function | `src/page_view_internal.h:879` | `const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n);` |
| `pv_clear_gap` | struct | `src/page_view_internal.h:608` | `` |
| `pv_clear_gap_before` | function | `src/page_view_internal.h:618` | `void pv_clear_gap_before(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *host, int clear);` |
| `pv_clear_gap_enter` | function | `src/page_view_internal.h:616` | `void pv_clear_gap_enter(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *n, int clear);` |
| `pv_clear_gap_leave` | function | `src/page_view_internal.h:614` | `void pv_clear_gap_leave(pv_clear_gap *g, pv_view *v, const lxb_dom_node_t *n);` |
| `pv_clear_pass` | function | `src/page_view_internal.h:526` | `int pv_clear_pass(pv_view *v, const pv_node_map *map);` |
| `pv_cnt_attr_ctx` | struct | `src/page_view_internal.h:498` | `` |
| `pv_col_widths` | function | `src/page_view_internal.h:895` | `void pv_col_widths(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_collapse_pass` | function | `src/page_view_internal.h:897` | `void pv_collapse_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_computed` | struct | `src/page_view_internal.h:505` | `` |
| `pv_cont_info` | struct | `src/page_view_internal.h:125` | `` |
| `pv_container_reg` | struct | `src/page_view_internal.h:239` | `` |
| `pv_control_frame_cleared` | function | `src/page_view_internal.h:637` | `int pv_control_frame_cleared(const css_style *cs);` |
| `pv_counters_pass` | function | `src/page_view_internal.h:886` | `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_deep_text_oof_before` | function | `src/page_view_internal.h:784` | `int pv_deep_text_oof_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_def_h` | struct | `src/page_view_internal.h:321` | `` |
| `pv_element_has_before` | function | `src/page_view_internal.h:786` | `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_flow_reg` | struct | `src/page_view_internal.h:432` | `` |
| `pv_flow_reg` | struct | `src/page_view_internal.h:470` | `` |
| `pv_frame_marked` | function | `src/page_view_internal.h:817` | `int pv_frame_marked(const lxb_dom_node_t *n);` |
| `pv_free` | function | `src/page_view_internal.h:594` | `void pv_free(pv_view *v);` |
| `pv_gen` | struct | `src/page_view_internal.h:686` | `` |
| `pv_generates_items` | function | `src/page_view_internal.h:747` | `int pv_generates_items(const css_style *cs);` |
| `pv_inherited_color` | function | `src/page_view_internal.h:738` | `int pv_inherited_color(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_item_track` | struct | `src/page_view_internal.h:208` | `` |
| `pv_keep_data` | function | `src/page_view_internal.h:883` | `void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d);` |
| `pv_lift_style` | function | `src/page_view_internal.h:881` | `char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen);` |
| `pv_link_table` | function | `src/page_view_internal.h:598` | `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *ids);` |
| `pv_mauto_of` | function | `src/page_view_internal.h:635` | `int pv_mauto_of(const css_style *cs);` |
| `pv_motion_elements` | function | `src/page_view_internal.h:597` | `void pv_motion_elements(pv_view *v, const pv_style_cache *cache, const pv_node_map *ids, const css_sheet *sheet);` |
| `pv_new` | function | `src/page_view_internal.h:529` | `pv_view *pv_new(void);` |
| `pv_node_map` | struct | `src/page_view_internal.h:85` | `` |
| `pv_node_map_build` | function | `src/page_view_internal.h:527` | `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root, const pv_node_ids *ids);` |
| `pv_node_map_free` | function | `src/page_view_internal.h:523` | `void pv_node_map_free(pv_node_map *m);` |
| `pv_parent_element` | function | `src/page_view_internal.h:734` | `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el);` |
| `pv_placeholder_color` | function | `src/page_view_internal.h:590` | `int pv_placeholder_color(const css_style *ph);` |
| `pv_ptrmap` | struct | `src/page_view_internal.h:77` | `` |
| `pv_ptrmap_free` | function | `src/page_view_internal.h:522` | `void pv_ptrmap_free(pv_ptrmap *m);` |
| `pv_ptrmap_get` | function | `src/page_view_internal.h:520` | `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out);` |
| `pv_ptrmap_put` | function | `src/page_view_internal.h:521` | `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v);` |
| `pv_root_els` | struct | `src/page_view_internal.h:444` | `` |
| `pv_root_insets` | function | `src/page_view_internal.h:877` | `void pv_root_insets(const css_style *body, int out[4]);` |
| `pv_scheme_init` | function | `src/page_view_internal.h:726` | `void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark);` |
| `pv_set_bgcolor` | function | `src/page_view_internal.h:546` | `void pv_set_bgcolor(pv_view *v, int bg_rgb);` |
| `pv_set_block_id` | function | `src/page_view_internal.h:578` | `void pv_set_block_id(pv_view *v, int block_id);` |
| `pv_set_block_node` | function | `src/page_view_internal.h:584` | `void pv_set_block_node(pv_view *v, dom_node_id id);` |
| `pv_set_box` | function | `src/page_view_internal.h:571` | `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);` |
| `pv_set_box_maxw` | function | `src/page_view_internal.h:575` | `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);` |
| `pv_set_box_pct` | function | `src/page_view_internal.h:573` | `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);` |
| `pv_set_br_line` | function | `src/page_view_internal.h:585` | `void pv_set_br_line(pv_view *v, int br_line);` |
| `pv_set_color` | function | `src/page_view_internal.h:545` | `void pv_set_color(pv_view *v, int fg_rgb);` |
| `pv_set_cont_box` | function | `src/page_view_internal.h:559` | `void pv_set_cont_box(pv_view *v, int cont_box_id);` |
| `pv_set_cont_item` | function | `src/page_view_internal.h:563` | `void pv_set_cont_item(pv_view *v, int cont_item);` |
| `pv_set_container` | function | `src/page_view_internal.h:552` | `void pv_set_container(pv_view *v, int cont_id, int cont_display, int cont_gap, int cont_justify, int cont_cols, int...` |
| `pv_set_emphasis` | function | `src/page_view_internal.h:543` | `void pv_set_emphasis(pv_view *v, int bold, int italic);` |
| `pv_set_flex` | function | `src/page_view_internal.h:560` | `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...` |
| `pv_set_flex_mauto` | function | `src/page_view_internal.h:562` | `void pv_set_flex_mauto(pv_view *v, int mauto);` |
| `pv_set_float` | function | `src/page_view_internal.h:566` | `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...` |
| `pv_set_float_w` | function | `src/page_view_internal.h:564` | `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...` |
| `pv_set_grid` | function | `src/page_view_internal.h:557` | `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);` |
| `pv_set_grid_area` | function | `src/page_view_internal.h:556` | `void pv_set_grid_area(pv_view *v, int row_start, int col_start);` |
| `pv_set_grid_rows` | function | `src/page_view_internal.h:558` | `void pv_set_grid_rows(pv_view *v, int grid_rows);` |
| `pv_set_indent` | function | `src/page_view_internal.h:544` | `void pv_set_indent(pv_view *v, int indent);` |
| `pv_set_input_checked` | function | `src/page_view_internal.h:586` | `void pv_set_input_checked(pv_view *v, int checked);` |
| `pv_set_input_placeholder` | function | `src/page_view_internal.h:587` | `void pv_set_input_placeholder(pv_view *v, int ph_color);` |
| `pv_set_input_select_opts` | function | `src/page_view_internal.h:591` | `void pv_set_input_select_opts(pv_view *v, const char *select_opts);` |
| `pv_set_justify_self` | function | `src/page_view_internal.h:583` | `void pv_set_justify_self(pv_view *v, int justify_self);` |
| `pv_set_node_id` | function | `src/page_view_internal.h:577` | `void pv_set_node_id(pv_view *v, dom_node_id node_id);` |
| `pv_set_oof` | function | `src/page_view_internal.h:580` | `void pv_set_oof(pv_view *v, int oof);` |
| `pv_set_own_box` | function | `src/page_view_internal.h:579` | `void pv_set_own_box(pv_view *v, int box_id);` |
| `pv_set_replaced_valign` | function | `src/page_view_internal.h:582` | `void pv_set_replaced_valign(pv_view *v, const css_style *cs);` |
| `pv_set_row_span` | function | `src/page_view_internal.h:555` | `void pv_set_row_span(pv_view *v, int row_span);` |
| `pv_set_strut` | function | `src/page_view_internal.h:733` | `void pv_set_strut(pv_view *v, const lxb_dom_node_t *text, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_set_text_ext` | function | `src/page_view_internal.h:549` | `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);` |
| `pv_set_text_style` | function | `src/page_view_internal.h:547` | `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);` |
| `pv_set_ua_tag` | function | `src/page_view_internal.h:576` | `void pv_set_ua_tag(pv_view *v, int ua_tag);` |
| `pv_settle_weights` | function | `src/page_view_internal.h:551` | `void pv_settle_weights(pv_view *v);` |
| `pv_slot` | struct | `src/page_view_internal.h:858` | `` |
| `pv_style_cache` | struct | `src/page_view_internal.h:343` | `` |
| `pv_style_cache_free` | function | `src/page_view_internal.h:711` | `void pv_style_cache_free(pv_style_cache *c);` |
| `pv_style_cache_init` | function | `src/page_view_internal.h:710` | `int pv_style_cache_init(pv_style_cache *c);` |
| `pv_style_cache_reserve` | function | `src/page_view_internal.h:712` | `void pv_style_cache_reserve(pv_style_cache *c, size_t n);` |
| `pv_svg_append_root_attrs` | function | `src/page_view_internal.h:588` | `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);` |
| `pv_table_spacing` | function | `src/page_view_internal.h:735` | `int pv_table_spacing(const css_style *cs);` |
| `pv_text_ext_merge` | function | `src/page_view_internal.h:633` | `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs);` |
| `pv_text_ext_reset` | function | `src/page_view_internal.h:632` | `void pv_text_ext_reset(pv_text_ext *e);` |
| `pv_var_node` | struct | `src/page_view_internal.h:312` | `` |
| `resolve_context` | function | `src/page_view_internal.h:798` | `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, const char **href...` |
| `root_els_match` | function | `src/page_view_internal.h:830` | `int root_els_match(void *ctx, const css_sel *sel);` |
| `root_style_dup` | function | `src/page_view_internal.h:829` | `char *root_style_dup(const pv_root_els *roots);` |
| `round_font` | function | `src/page_view_internal.h:518` | `int round_font(double units);` |
| `srcset_best_url` | function | `src/page_view_internal.h:820` | `void srcset_best_url(const lxb_char_t *srcset, size_t len, int slot_width, const char **out, size_t *out_len);` |
| `srcset_first_url` | function | `src/page_view_internal.h:825` | `void srcset_first_url(const lxb_char_t *srcset, size_t len, const char **out, size_t *out_len);` |
| `srcset_slot_width` | function | `src/page_view_internal.h:823` | `int srcset_slot_width(const lxb_char_t *sizes, size_t slen, int viewport_w);` |
| `subtree_has_own_text` | function | `src/page_view_internal.h:792` | `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...` |
| `subtree_is_oof` | function | `src/page_view_internal.h:754` | `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `svg_css_paint_attrs` | function | `src/page_view_internal.h:742` | `void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, char *out, size_t cap);` |
| `table_cell_slot` | function | `src/page_view_internal.h:859` | `int table_cell_slot(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, pv_slot *out);` |
| `table_columns` | function | `src/page_view_internal.h:866` | `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr);` |
| `text_node_is_blank` | function | `src/page_view_internal.h:624` | `int text_node_is_blank(const lxb_dom_node_t *c);` |
| `them` | function | `src/page_view_internal.h:212` | `* them (PV_BR_ATOM_SPACE);` |
| `ua_field_background` | function | `src/page_view_internal.h:639` | `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color);` |
| `within` | function | `src/page_view_internal.h:708` | `* within (NULL = anywhere), emits the ::after nobody else did. */ pv_status pv_gen_leave(pv_gen *g, const...` |
| `pe_build_path` | function | `src/pdf_export.c:91` | `pe_status pe_build_path(const char *dir, const char *title, char *out, size_t outsz)` |
| `pe_build_path_ext` | function | `src/pdf_export.c:66` | `pe_status pe_build_path_ext(const char *dir, const char *title, const char *ext,                 ...` |
| `pe_paginate` | function | `src/pdf_export.c:95` | `size_t pe_paginate(const double *tops, const double *heights, size_t n,                    double...` |
| `pe_safe_basename` | function | `src/pdf_export.c:25` | `pe_status pe_safe_basename(const char *title, char *out, size_t outsz)` |
| `PT_LINE_CAP` | macro | `src/perf_trace.c:110` | `#define PT_LINE_CAP` |
| `cmp_u64` | function | `src/perf_trace.c:71` | `static int cmp_u64(const void *a, const void *b)` |
| `pt_count` | function | `src/perf_trace.c:35` | `size_t pt_count(const pt_trace *t, pt_stage stage)` |
| `pt_elapsed_us` | function | `src/perf_trace.c:21` | `uint64_t pt_elapsed_us(uint64_t start_us, uint64_t end_us)` |
| `pt_format` | function | `src/perf_trace.c:112` | `size_t pt_format(const pt_trace *t, char *buf, size_t cap)` |
| `pt_init` | function | `src/perf_trace.c:16` | `void pt_init(pt_trace *t)` |
| `pt_last_us` | function | `src/perf_trace.c:40` | `uint64_t pt_last_us(const pt_trace *t, pt_stage stage)` |
| `pt_max_us` | function | `src/perf_trace.c:60` | `uint64_t pt_max_us(const pt_trace *t, pt_stage stage)` |
| `pt_median_us` | function | `src/perf_trace.c:79` | `uint64_t pt_median_us(const pt_trace *t, pt_stage stage)` |
| `pt_min_us` | function | `src/perf_trace.c:49` | `uint64_t pt_min_us(const pt_trace *t, pt_stage stage)` |
| `pt_record` | function | `src/perf_trace.c:26` | `void pt_record(pt_trace *t, pt_stage stage, uint64_t elapsed_us)` |
| `pt_stage_name` | function | `src/perf_trace.c:89` | `const char *pt_stage_name(pt_stage stage)` |
| `find_popup` | function | `src/popup_link.c:14` | `static const pl_link_entry *find_popup(const pl_table *t, uint32_t popup)` |
| `find_token` | function | `src/popup_link.c:21` | `static const pl_link_entry *find_token(const pl_table *t, uint32_t opener, int token)` |
| `pl_gone` | function | `src/popup_link.c:65` | `size_t pl_gone(pl_table *t, uint32_t uid, pl_note *out, size_t cap)` |
| `pl_init` | function | `src/popup_link.c:10` | `void pl_init(pl_table *t)` |
| `pl_link` | function | `src/popup_link.c:28` | `int pl_link(pl_table *t, uint32_t opener_uid, uint32_t popup_uid, int token)` |
| `pl_opener_of` | function | `src/popup_link.c:42` | `int pl_opener_of(const pl_table *t, uint32_t popup_uid, uint32_t *opener_uid, int *token)` |
| `pl_popup_of` | function | `src/popup_link.c:50` | `uint32_t pl_popup_of(const pl_table *t, uint32_t opener_uid, int token)` |
| `pl_route` | function | `src/popup_link.c:55` | `int pl_route(const pl_table *t, uint32_t from_uid, int id, uint32_t *dest_uid, char *rel, size_t ...` |
| `PQS_SS_LEN` | macro | `src/pq_seal.c:17` | `#define PQS_SS_LEN` |
| `derive_key` | function | `src/pq_seal.c:81` | `static int derive_key(const uint8_t ss[PQS_SS_LEN], const uint8_t wrap[LS_KEY_LEN],              ...` |
| `keys_wrap` | function | `src/pq_seal.c:35` | `static pqs_keys *keys_wrap(EVP_PKEY *pkey)` |
| `pqs_buf_free` | function | `src/pq_seal.c:23` | `void pqs_buf_free(uint8_t *buf, size_t len)` |
| `pqs_export` | function | `src/pq_seal.c:55` | `pqs_status pqs_export(const pqs_keys *k, uint8_t **der, size_t *len)` |
| `pqs_free` | function | `src/pq_seal.c:29` | `void pqs_free(pqs_keys *k)` |
| `pqs_generate` | function | `src/pq_seal.c:42` | `pqs_status pqs_generate(pqs_keys **out)` |
| `pqs_import` | function | `src/pq_seal.c:68` | `pqs_status pqs_import(const uint8_t *der, size_t len, pqs_keys **out)` |
| `pqs_keys` | struct | `src/pq_seal.c:19` | `` |
| `pqs_open` | function | `src/pq_seal.c:147` | `pqs_status pqs_open(const pqs_keys *k, const uint8_t wrap[LS_KEY_LEN],                     const ...` |
| `pqs_seal` | function | `src/pq_seal.c:106` | `pqs_status pqs_seal(const pqs_keys *k, const uint8_t wrap[LS_KEY_LEN],                     const ...` |
| `PF_MAX_URL` | macro | `src/prefetch.c:25` | `#define PF_MAX_URL` |
| `_POSIX_C_SOURCE` | macro | `src/prefetch.c:12` | `#define _POSIX_C_SOURCE` |
| `attr_span` | struct | `src/prefetch.c:66` | `` |
| `ci_eq_span` | function | `src/prefetch.c:59` | `static int ci_eq_span(const char *s, size_t n, const char *kw)` |
| `ci_find` | function | `src/prefetch.c:50` | `static const char *ci_find(const char *p, const char *end, const char *kw)` |
| `ci_starts` | function | `src/prefetch.c:41` | `static int ci_starts(const char *p, const char *end, const char *kw)` |
| `emit` | function | `src/prefetch.c:136` | `static void emit(pf_list *out, pf_kind kind, const char *val, size_t vlen)` |
| `is_name_char` | function | `src/prefetch.c:31` | `static int is_name_char(char c)` |
| `is_ws` | function | `src/prefetch.c:27` | `static int is_ws(char c)` |
| `js_ident_ch` | function | `src/prefetch.c:229` | `static int js_ident_ch(char c)` |
| `js_skip_string` | function | `src/prefetch.c:241` | `static size_t js_skip_string(const char *s, size_t i, size_t n)` |
| `js_skip_ws` | function | `src/prefetch.c:234` | `static size_t js_skip_ws(const char *s, size_t i, size_t n)` |
| `js_take_spec` | function | `src/prefetch.c:248` | `static void js_take_spec(const char *s, size_t i, size_t n,                          char (*out)[...` |
| `lower` | function | `src/prefetch.c:36` | `static int lower(int c)` |
| `pf_find_importmap` | function | `src/prefetch.c:509` | `int pf_find_importmap(const char *html, size_t len, size_t *start, size_t *n)` |
| `pf_follow_imports` | function | `src/prefetch.c:356` | `static void pf_follow_imports(pf_pool *p, const char *base, const char *body, size_t len)` |
| `pf_is_js` | function | `src/prefetch.c:334` | `static int pf_is_js(const char *url, const char *ctype)` |
| `pf_list_free` | function | `src/prefetch.c:218` | `void pf_list_free(pf_list *l)` |
| `pf_pool_add` | function | `src/prefetch.c:310` | `int pf_pool_add(pf_pool *p, const char *url)` |
| `pf_pool_finish` | function | `src/prefetch.c:569` | `void pf_pool_finish(pf_pool *p)` |
| `pf_pool_start` | function | `src/prefetch.c:412` | `int pf_pool_start(pf_pool *p, const char *const *urls, size_t nurls,                   pf_fetch_f...` |
| `pf_pool_start_page` | function | `src/prefetch.c:530` | `int pf_pool_start_page(pf_pool *p, const char *html, size_t len, const char *page_url,           ...` |
| `pf_pool_take` | function | `src/prefetch.c:470` | `int pf_pool_take(pf_pool *p, const char *url, int *rc, int *status,                  char **body,...` |
| `pf_pooled_fetch` | function | `src/prefetch.c:590` | `int pf_pooled_fetch(void *vctx, const char *method, const char *url,                     const ch...` |
| `pf_scan` | function | `src/prefetch.c:149` | `int pf_scan(const char *html, size_t len, pf_list *out)` |
| `pf_scan_imports` | function | `src/prefetch.c:263` | `size_t pf_scan_imports(const char *js, size_t len, char (*out)[PF_SPEC_MAX], size_t cap)` |
| `pf_url_cb` | function | `src/prefetch.c:342` | `static int pf_url_cb(void *ctx, const char *base, const char *ref, char *out, size_t outsz)` |
| `pf_url_shaped` | function | `src/prefetch.c:347` | `static int pf_url_shaped(const char *sp)` |
| `pf_worker` | function | `src/prefetch.c:372` | `static void *pf_worker(void *arg)` |
| `pool_start` | function | `src/prefetch.c:419` | `static int pool_start(pf_pool *p, const char *const *urls, const int *dests, size_t nurls,       ...` |
| `undo_amp` | function | `src/prefetch.c:123` | `static size_t undo_amp(char *u, size_t n)` |
| `PREFS_MAGIC` | macro | `src/prefs.c:21` | `#define PREFS_MAGIC` |
| `_POSIX_C_SOURCE` | macro | `src/prefs.c:11` | `#define _POSIX_C_SOURCE` |
| `apply_kv` | function | `src/prefs.c:234` | `static void apply_kv(prefs_state *out, const char *key, long val)` |
| `bookmark_push` | function | `src/prefs.c:90` | `static prefs_status bookmark_push(prefs_state *p, const char *url, const char *title)` |
| `ci_contains` | function | `src/prefs.c:336` | `static int ci_contains(const char *s, const char *q)` |
| `ci_eq` | function | `src/prefs.c:322` | `static int ci_eq(char a, char b)` |
| `ci_starts` | function | `src/prefs.c:328` | `static int ci_starts(const char *s, const char *q)` |
| `history_push_back` | function | `src/prefs.c:108` | `static prefs_status history_push_back(prefs_state *p, const char *url)` |
| `prefs_bookmark_index` | function | `src/prefs.c:124` | `int prefs_bookmark_index(const prefs_state *p, const char *url)` |
| `prefs_bookmark_toggle` | function | `src/prefs.c:131` | `prefs_status prefs_bookmark_toggle(prefs_state *p, const char *url,                              ...` |
| `prefs_bookmarks_clear` | function | `src/prefs.c:373` | `void prefs_bookmarks_clear(prefs_state *p)` |
| `prefs_format` | function | `src/prefs.c:182` | `prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len)` |
| `prefs_free` | function | `src/prefs.c:77` | `void prefs_free(prefs_state *p)` |
| `prefs_history_add` | function | `src/prefs.c:151` | `prefs_status prefs_history_add(prefs_state *p, const char *url)` |
| `prefs_history_remove` | function | `src/prefs.c:366` | `void prefs_history_remove(prefs_state *p, size_t i)` |
| `prefs_init` | function | `src/prefs.c:67` | `void prefs_init(prefs_state *p)` |
| `prefs_parse` | function | `src/prefs.c:256` | `prefs_status prefs_parse(const char *text, size_t len, prefs_state *out)` |
| `prefs_suggest` | function | `src/prefs.c:384` | `int prefs_suggest(const prefs_state *p, const prefs_entry *marks, size_t n_marks, const char *que...` |
| `sugg_push` | function | `src/prefs.c:357` | `static void sugg_push(char *out, size_t row_len, int max_rows, int *n,                       cons...` |
| `title_clean` | function | `src/prefs.c:40` | `static char *title_clean(const char *src)` |
| `url_prefix_match` | function | `src/prefs.c:345` | `static int url_prefix_match(const char *url, const char *q)` |
| `url_valid` | function | `src/prefs.c:27` | `static int url_valid(const char *url)` |
| `PH_PER_MILLE_MAX` | macro | `src/pres_hints.c:9` | `#define PH_PER_MILLE_MAX` |
| `ph_align` | function | `src/pres_hints.c:54` | `static css_align ph_align(ph_attr_fn get, void *ctx)` |
| `ph_apply` | function | `src/pres_hints.c:237` | `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs)` |
| `ph_backdrop` | function | `src/pres_hints.c:153` | `static void ph_backdrop(css_style *cs, int color)` |
| `ph_bgcolor` | function | `src/pres_hints.c:94` | `static void ph_bgcolor(ph_attr_fn get, void *ctx, css_style *cs)` |
| `ph_cell_padding` | function | `src/pres_hints.c:336` | `void ph_cell_padding(int cellpad, css_style *cs)` |
| `ph_ci_eq` | function | `src/pres_hints.c:43` | `static int ph_ci_eq(const char *s, size_t len, const char *word)` |
| `ph_color` | function | `src/pres_hints.c:82` | `static int ph_color(ph_attr_fn get, void *ctx, const char *name)` |
| `ph_default_lp` | function | `src/pres_hints.c:148` | `static void ph_default_lp(css_style *cs, int *px, int slot, int v)` |
| `ph_frame` | function | `src/pres_hints.c:359` | `void ph_frame(int width, int style, int color, css_style *cs)` |
| `ph_fullscreen` | function | `src/pres_hints.c:175` | `static void ph_fullscreen(css_style *cs)` |
| `ph_hr` | function | `src/pres_hints.c:101` | `static void ph_hr(ph_attr_fn get, void *ctx, css_style *cs)` |
| `ph_iframe` | function | `src/pres_hints.c:136` | `static void ph_iframe(ph_attr_fn get, void *ctx, css_style *cs)` |
| `ph_is_heading` | function | `src/pres_hints.c:77` | `static int ph_is_heading(const char *tag)` |
| `ph_is_space` | function | `src/pres_hints.c:11` | `static int ph_is_space(char c)` |
| `ph_parse_dimension` | function | `src/pres_hints.c:15` | `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille)` |
| `ph_parse_nonneg` | function | `src/pres_hints.c:302` | `int ph_parse_nonneg(const char *s, size_t len, int *out)` |
| `ph_parse_valign` | function | `src/pres_hints.c:318` | `int ph_parse_valign(const char *s, size_t len)` |
| `ph_row_box` | function | `src/pres_hints.c:374` | `void ph_row_box(css_style *cs)` |
| `ph_t7` | function | `src/pres_hints.c:169` | `static int ph_t7(int rgb, int percent)` |
| `ph_table_border` | function | `src/pres_hints.c:346` | `int ph_table_border(ph_attr_fn get, void *ctx, int *color)` |
| `ph_table_cellpadding` | function | `src/pres_hints.c:328` | `int ph_table_cellpadding(ph_attr_fn get, void *ctx)` |
| `ph_top_layer` | function | `src/pres_hints.c:198` | `void ph_top_layer(css_style *cs, ph_top kind, int em, const css_style *backdrop)` |
| `ph_width` | function | `src/pres_hints.c:65` | `static void ph_width(ph_attr_fn get, void *ctx, css_style *cs)` |
| `PROFILE_KEYFILE_LEN` | macro | `src/profile.c:27` | `#define PROFILE_KEYFILE_LEN` |
| `_POSIX_C_SOURCE` | macro | `src/profile.c:11` | `#define _POSIX_C_SOURCE` |
| `join_path` | function | `src/profile.c:29` | `static int join_path(const profile_ctx *ctx, const char *name,                      char *out, si...` |
| `keyfile_create` | function | `src/profile.c:36` | `static profile_status keyfile_create(const char *dir, const char *path,                          ...` |
| `map_ds` | function | `src/profile.c:98` | `static profile_status map_ds(ds_status ds)` |
| `profile_close` | function | `src/profile.c:153` | `void profile_close(profile_ctx *ctx)` |
| `profile_load` | function | `src/profile.c:130` | `profile_status profile_load(const profile_ctx *ctx, prefs_state *out)` |
| `profile_open` | function | `src/profile.c:59` | `profile_status profile_open(profile_ctx *ctx, const char *dir)` |
| `profile_read` | function | `src/profile.c:112` | `profile_status profile_read(const profile_ctx *ctx, const char *name, uint8_t **out, size_t *len)` |
| `profile_save` | function | `src/profile.c:142` | `profile_status profile_save(const profile_ctx *ctx, const prefs_state *p)` |
| `profile_write` | function | `src/profile.c:123` | `profile_status profile_write(const profile_ctx *ctx, const char *name, const void *data, size_t len)` |
| `pv_canvas_add` | function | `src/pv_canvas.c:12` | `pv_status pv_canvas_add(pv_view *v, int32_t node, uint32_t w, uint32_t h, const uint8_t *argb)` |
| `pv_canvas_at` | function | `src/pv_canvas.c:45` | `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i)` |
| `pv_canvas_clear` | function | `src/pv_canvas.c:49` | `void pv_canvas_clear(pv_view *v)` |
| `pv_canvas_count` | function | `src/pv_canvas.c:43` | `size_t pv_canvas_count(const pv_view *v)` |
| `pv_canvas_find` | function | `src/pv_canvas.c:37` | `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node)` |
| `pv_canvas_src_node` | function | `src/pv_canvas.c:58` | `int32_t pv_canvas_src_node(const char *src)` |
| `block_already_open` | function | `src/pv_clear.c:11` | `static int block_already_open(const pv_view *v, size_t k, const lxb_dom_node_t *const *by_id, siz...` |
| `node_within` | function | `src/pv_clear.c:45` | `static int node_within(const lxb_dom_node_t *n, const lxb_dom_node_t *anc)` |
| `pv_clear_gap_before` | function | `src/pv_clear.c:76` | `void pv_clear_gap_before(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *host, int clear)` |
| `pv_clear_gap_enter` | function | `src/pv_clear.c:69` | `void pv_clear_gap_enter(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *n, int clear)` |
| `pv_clear_gap_leave` | function | `src/pv_clear.c:51` | `void pv_clear_gap_leave(pv_clear_gap *g, pv_view *v, const lxb_dom_node_t *n)` |
| `pv_clear_pass` | function | `src/pv_clear.c:23` | `int pv_clear_pass(pv_view *v, const pv_node_map *map)` |
| `add_group` | function | `src/pv_collapse.c:112` | `static int add_group(table_grid *t, lxb_dom_node_t *g, const css_sheet *sheet, pv_style_cache *ca...` |
| `add_row` | function | `src/pv_collapse.c:69` | `static int add_row(table_grid *t, lxb_dom_element_t *row, const bcl_side group[4], const css_shee...` |
| `collapse_table` | function | `src/pv_collapse.c:135` | `static void collapse_table(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache)` |
| `grow` | function | `src/pv_collapse.c:50` | `static int grow(void **p, size_t *cap, size_t need, size_t size)` |
| `keep_strip` | function | `src/pv_collapse.c:62` | `static int keep_strip(table_grid *t, lxb_dom_element_t *el)` |
| `own_style` | function | `src/pv_collapse.c:23` | `static css_style *own_style(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache)` |
| `pv_collapse_pass` | function | `src/pv_collapse.c:169` | `void pv_collapse_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache)` |
| `read_sides` | function | `src/pv_collapse.c:28` | `static void read_sides(const css_style *cs, bcl_side out[4])` |
| `table_grid` | struct | `src/pv_collapse.c:12` | `` |
| `write_sides` | function | `src/pv_collapse.c:43` | `static void write_sides(css_style *cs, const bcl_side in[4])` |
| `add_cols` | function | `src/pv_cols.c:34` | `static int add_cols(lxb_dom_node_t *n, col_width w, col_width *col, int at)` |
| `col_width` | struct | `src/pv_cols.c:10` | `` |
| `first_row` | function | `src/pv_cols.c:60` | `static lxb_dom_node_t *first_row(lxb_dom_node_t *table, const css_sheet *sheet, pv_style_cache *c...` |
| `give_width` | function | `src/pv_cols.c:43` | `static void give_width(css_style *cs, col_width w)` |
| `own_style` | function | `src/pv_cols.c:12` | `static css_style *own_style(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)` |
| `pv_col_widths` | function | `src/pv_cols.c:76` | `void pv_col_widths(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache)` |
| `side_px` | function | `src/pv_cols.c:41` | `static int side_px(int v)` |
| `width_of` | function | `src/pv_cols.c:17` | `static col_width width_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)` |
| `_POSIX_C_SOURCE` | macro | `src/pv_container.c:6` | `#define _POSIX_C_SOURCE` |
| `after_pending_emit` | function | `src/pv_container.c:833` | `pv_status after_pending_emit(pv_view *v, pv_container_reg *reg, pv_item_track *items,            ...` |
| `annotate_flow_run` | function | `src/pv_container.c:804` | `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items,                  ...` |
| `border_side_cleared` | function | `src/pv_container.c:513` | `static int border_side_cleared(int width, int style)` |
| `border_side_off` | function | `src/pv_container.c:910` | `static int border_side_off(int style)` |
| `box_reg_find` | function | `src/pv_container.c:891` | `int box_reg_find(const pv_box_reg *r, const lxb_dom_node_t *key)` |
| `box_reg_free` | function | `src/pv_container.c:903` | `void box_reg_free(pv_box_reg *r)` |
| `box_reg_has` | function | `src/pv_container.c:899` | `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node)` |
| `box_reg_id` | function | `src/pv_container.c:1166` | `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,                   ...` |
| `boxdef_from_style` | function | `src/pv_container.c:917` | `void boxdef_from_style(pv_box_def *d, const css_style *cs)` |
| `causes_block_break` | function | `src/pv_container.c:113` | `int causes_block_break(lxb_tag_id_t t, css_display display)` |
| `color_attr` | function | `src/pv_container.c:240` | `static int color_attr(lxb_dom_element_t *el, const char *name, size_t name_len)` |
| `cont_def_reset` | function | `src/pv_container.c:676` | `static void cont_def_reset(pv_cont_def *d)` |
| `cont_reg_free` | function | `src/pv_container.c:709` | `void cont_reg_free(pv_container_reg *reg)` |
| `cont_reg_init` | function | `src/pv_container.c:696` | `int cont_reg_init(pv_container_reg *reg, size_t cap)` |
| `container_id` | function | `src/pv_container.c:715` | `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node)` |
| `content` | function | `src/pv_container.c:218` | `* a <noscript> ancestor also suppresses content (the script would run, so the * fallback is hidden);` |
| `css_has_boxdeco` | function | `src/pv_container.c:542` | `int css_has_boxdeco(const css_style *cs)` |
| `css_has_hbox` | function | `src/pv_container.c:415` | `int css_has_hbox(const css_style *cs)` |
| `css_has_position` | function | `src/pv_container.c:506` | `static int css_has_position(const css_style *cs)` |
| `css_hbox_resolve` | function | `src/pv_container.c:440` | `void css_hbox_resolve(const css_style *cs, pv_box_info *out)` |
| `css_moves` | function | `src/pv_container.c:538` | `static int css_moves(const css_style *cs)` |
| `font_color_attr` | function | `src/pv_container.c:257` | `int font_color_attr(lxb_dom_element_t *el)` |
| `generates_box` | function | `src/pv_container.c:94` | `static int generates_box(lxb_tag_id_t t, css_display display)` |
| `generates_box_style` | function | `src/pv_container.c:106` | `int generates_box_style(lxb_tag_id_t t, const css_style *cs)` |
| `glyphs` | function | `src/pv_container.c:1094` | `* glyphs (the runs carry it as their fill source);` |
| `heading_level` | function | `src/pv_container.c:180` | `int heading_level(lxb_tag_id_t t)` |
| `here` | function | `src/pv_container.c:1032` | `* always 0 here (the engine sizes boxes by their content). An intrinsic * keyword on the block axis (CSS Sizing 3...` |
| `in_skipped_subtree` | function | `src/pv_container.c:221` | `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                      ...` |
| `is_block_like` | function | `src/pv_container.c:49` | `int is_block_like(lxb_tag_id_t t, css_display display)` |
| `is_block_like_style` | function | `src/pv_container.c:90` | `int is_block_like_style(lxb_tag_id_t t, const css_style *cs)` |
| `is_block_tag` | function | `src/pv_container.c:24` | `int is_block_tag(lxb_tag_id_t t)` |
| `is_skipped_tag` | function | `src/pv_container.c:192` | `static int is_skipped_tag(lxb_tag_id_t t)` |
| `is_table_box` | function | `src/pv_container.c:436` | `static int is_table_box(const css_style *cs)` |
| `it` | function | `src/pv_container.c:298` | `* it (they inherit in CSS). list_style drives the <li> marker (structural);` |
| `item_ordinal` | function | `src/pv_container.c:275` | `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item)` |
| `item_space_before` | function | `src/pv_container.c:260` | `static int item_space_before(const lxb_dom_node_t *item)` |
| `motion_add` | function | `src/pv_container.c:1214` | `static int motion_add(cmo_table *t, int32_t key, const css_style *cs, const css_sheet *sheet)` |
| `node_next` | function | `src/pv_container.c:14` | `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` |
| `node_tag` | function | `src/pv_container.c:213` | `lxb_tag_id_t node_tag(const lxb_dom_node_t *n)` |
| `opens_window` | function | `src/pv_container.c:1284` | `static int opens_window(const lxb_dom_node_t *a)` |
| `pre_ancestor` | function | `src/pv_container.c:126` | `int pre_ancestor(const lxb_dom_node_t *n)` |
| `pseudo_box_reg` | function | `src/pv_container.c:1225` | `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,                           ...` |
| `pseudo_generates_box` | function | `src/pv_container.c:1270` | `int pseudo_generates_box(const css_style *ps)` |
| `pseudo_inline_reg` | function | `src/pv_container.c:1259` | `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,                       c...` |
| `pv_content_hidden` | function | `src/pv_container.c:302` | `int pv_content_hidden(int box_hidden, int run_visibility)` |
| `pv_control_frame_cleared` | function | `src/pv_container.c:519` | `int pv_control_frame_cleared(const css_style *cs)` |
| `pv_keep_data` | function | `src/pv_container.c:1327` | `void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d)` |
| `pv_lift_style` | function | `src/pv_container.c:1323` | `char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen)` |
| `pv_link_table` | function | `src/pv_container.c:1295` | `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *...` |
| `pv_mauto_of` | function | `src/pv_container.c:429` | `int pv_mauto_of(const css_style *cs)` |
| `pv_motion_elements` | function | `src/pv_container.c:1250` | `void pv_motion_elements(pv_view *v, const pv_style_cache *cache, const pv_node_map *ids, const cs...` |
| `pv_text_ext_merge` | function | `src/pv_container.c:340` | `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs)` |
| `pv_text_ext_reset` | function | `src/pv_container.c:308` | `void pv_text_ext_reset(pv_text_ext *e)` |
| `resolves` | function | `src/pv_container.c:78` | `* box_tree already resolves (R4/R8) had nothing to place -- every badge/close  * button/tooltip w...` |
| `text_node_is_blank` | function | `src/pv_container.c:137` | `int text_node_is_blank(const lxb_dom_node_t *c)` |
| `trying` | function | `src/pv_container.c:861` | `* a real page passes without trying (slashdot's front page saturates it), and past  * it box_reg_...` |
| `ua_field_background` | function | `src/pv_container.c:531` | `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color)` |
| `ua_tag_of` | function | `src/pv_container.c:158` | `bx_ua_tag ua_tag_of(lxb_tag_id_t t)` |
| `pv_cnt_attr` | function | `src/pv_counters.c:8` | `static const char *pv_cnt_attr(void *ctx, const char *name)` |
| `pv_cnt_enter` | function | `src/pv_counters.c:52` | `static int pv_cnt_enter(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,     ...` |
| `pv_cnt_exit` | function | `src/pv_counters.c:87` | `static void pv_cnt_exit(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,     ...` |
| `pv_cnt_resolve_field` | function | `src/pv_counters.c:21` | `static void pv_cnt_resolve_field(cnt_state *st, lxb_dom_element_t *el, char *field)` |
| `pv_counters_pass` | function | `src/pv_counters.c:104` | `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache)` |
| `PV_GEN_DEPTH_MAX` | macro | `src/pv_generated.c:12` | `#define PV_GEN_DEPTH_MAX` |
| `blank` | function | `src/pv_generated.c:56` | `static int blank(const char *s)` |
| `emit` | function | `src/pv_generated.c:77` | `static pv_status emit(pv_gen *g, lxb_dom_node_t *host, int which)` |
| `float_line_flag` | function | `src/pv_generated.c:22` | `void float_line_flag(oof_line *o, pv_view *v)` |
| `float_line_step` | function | `src/pv_generated.c:27` | `void float_line_step(oof_line *o, pv_view *v, const lxb_dom_node_t *n, const css_sheet *sheet,   ...` |
| `inside` | function | `src/pv_generated.c:61` | `static int inside(const lxb_dom_node_t *n, const lxb_dom_node_t *anc)` |
| `pv_gen_enter` | function | `src/pv_generated.c:176` | `pv_status pv_gen_enter(pv_gen *g, lxb_dom_node_t *host)` |
| `pv_gen_leave` | function | `src/pv_generated.c:202` | `pv_status pv_gen_leave(pv_gen *g, const lxb_dom_node_t *next, const lxb_dom_node_t *within)` |
| `takes_no_space` | function | `src/pv_generated.c:68` | `static int takes_no_space(const css_style *ps)` |
| `_POSIX_C_SOURCE` | macro | `src/pv_inline.c:6` | `#define _POSIX_C_SOURCE` |
| `area_lines` | function | `src/pv_inline.c:732` | `static void area_lines(const css_style *cs, const pv_cont_def *cd, unsigned name, int gl[4])` |
| `atoms_under` | function | `src/pv_inline.c:158` | `static int atoms_under(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *cache, in...` |
| `box` | function | `src/pv_inline.c:1260` | `* box (its own, or one around the inline-level box the run is in),                          * the...` |
| `children_all_inline_block` | function | `src/pv_inline.c:152` | `static int children_all_inline_block(const lxb_dom_node_t *p, const css_sheet *sheet,            ...` |
| `col_has_free_space` | function | `src/pv_inline.c:221` | `static int col_has_free_space(const css_style *cs)` |
| `collapse_ws` | function | `src/pv_inline.c:1705` | `char *collapse_ws(const char *s, size_t n)` |
| `column_gap_candidate` | function | `src/pv_inline.c:343` | `static int column_gap_candidate(const lxb_dom_node_t *el, const css_sheet *sheet,                ...` |
| `column_item_gives_way` | function | `src/pv_inline.c:237` | `static int column_item_gives_way(const css_style *col, const css_style *item)` |
| `container` | function | `src/pv_inline.c:1398` | `* membership in this container (and none in any container further out,                  * since i...` |
| `css_has_hmargin` | function | `src/pv_inline.c:442` | `static int css_has_hmargin(const css_style *cs)` |
| `css_inline_boxdeco` | function | `src/pv_inline.c:1197` | `css_inline_boxdeco(cs) &&                            !is_layout_item(p, sheet, style_cache))` |
| `declares` | function | `src/pv_inline.c:956` | `* declares (ua_flow_box);` |
| `element_is_content_leaf` | function | `src/pv_inline.c:723` | `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet,                     ...` |
| `element_is_content_leaf_d` | function | `src/pv_inline.c:683` | `static int element_is_content_leaf_d(const lxb_dom_node_t *n, const css_sheet *sheet,            ...` |
| `flex_column_flows_as_block` | function | `src/pv_inline.c:226` | `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs,                    ...` |
| `flex_column_flows_as_block_uncached` | function | `src/pv_inline.c:244` | `static int flex_column_flows_as_block_uncached(const lxb_dom_node_t *el, const css_style *cs,    ...` |
| `float` | function | `src/pv_inline.c:1654` | `* genuinely nested float (oid != id) takes the deferred-column path. */     if (cont->float_oid =...` |
| `float_width_px` | function | `src/pv_inline.c:513` | `static int float_width_px(const css_style *cs)` |
| `fold_column_gap` | function | `src/pv_inline.c:318` | `static void fold_column_gap(const lxb_dom_node_t *el, css_style *cs,                             ...` |
| `has_flow_content` | function | `src/pv_inline.c:622` | `int has_flow_content(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet,...` |
| `holds_only` | function | `src/pv_inline.c:422` | `static int holds_only(const lxb_dom_node_t *el, const lxb_dom_node_t *inner, const css_sheet *she...` |
| `in_mixed_line` | function | `src/pv_inline.c:91` | `static int in_mixed_line(const lxb_dom_node_t *p, const css_sheet *sheet,                        ...` |
| `inline_raise` | function | `src/pv_inline.c:56` | `static void inline_raise(const lxb_dom_node_t *p, const css_style *cs,                          c...` |
| `inline_rel_shift` | function | `src/pv_inline.c:82` | `static void inline_rel_shift(const css_style *cs, pv_text_ext *ext)` |
| `is_anon_cell_row` | function | `src/pv_inline.c:369` | `static int is_anon_cell_row(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *cache)` |
| `is_bold_tag` | function | `src/pv_inline.c:20` | `static int is_bold_tag(lxb_tag_id_t t)` |
| `is_float_container_style` | function | `src/pv_inline.c:112` | `static int is_float_container_style(const css_style *cs)` |
| `is_hidden_input` | function | `src/pv_inline.c:412` | `static int is_hidden_input(const lxb_dom_node_t *n)` |
| `is_inline_level_style` | function | `src/pv_inline.c:47` | `static int is_inline_level_style(lxb_tag_id_t t, const css_style *cs)` |
| `is_italic_tag` | function | `src/pv_inline.c:25` | `static int is_italic_tag(lxb_tag_id_t t)` |
| `is_layout_container` | function | `src/pv_inline.c:353` | `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs,                           ...` |
| `is_mono_tag` | function | `src/pv_inline.c:30` | `int is_mono_tag(lxb_tag_id_t t)` |
| `is_plain_wrapper` | function | `src/pv_inline.c:667` | `static int is_plain_wrapper(const lxb_dom_node_t *c, const css_style *cs)` |
| `is_row_wrapper` | function | `src/pv_inline.c:549` | `static int is_row_wrapper(const lxb_dom_node_t *p, const css_style *cs, const css_sheet *sheet,  ...` |
| `it` | function | `src/pv_inline.c:187` | `* without it (minified markup) keeps the row gapless -- the mixed case is a known limit. */ stati...` |
| `item_sizes_itself` | function | `src/pv_inline.c:489` | `static int item_sizes_itself(const lxb_dom_node_t *el, const css_style *cs,                      ...` |
| `li_is_list_item` | function | `src/pv_inline.c:505` | `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet,                            ...` |
| `media_has_source` | function | `src/pv_inline.c:709` | `int media_has_source(const lxb_dom_node_t *n)` |
| `mono_generic_size` | function | `src/pv_inline.c:38` | `void mono_generic_size(const pv_text_ext *ext, int *font_scale)` |
| `node_tag` | function | `src/pv_inline.c:902` | `&& node_tag(p) != LXB_TAG_TD && node_tag(p) != LXB_TAG_TH && is_inline_level_style(t, cs);` |
| `opens` | function | `src/pv_inline.c:1132` | `* painter applies it when the box opens (band/shared context) — seeding              * it onto ru...` |
| `outermost` | function | `src/pv_inline.c:1072` | `* nearest IS the outermost (single-level float, old path). */ cont->float_oid = container_id(float_reg, p);` |
| `parse_dim` | function | `src/pv_inline.c:1752` | `int parse_dim(const lxb_char_t *s, size_t len)` |
| `parse_svg_dim` | function | `src/pv_inline.c:1738` | `int parse_svg_dim(const lxb_char_t *s, size_t len, double font_px)` |
| `pv_element_has_before` | function | `src/pv_inline.c:609` | `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,                             ...` |
| `pv_frame_marked` | function | `src/pv_inline.c:1726` | `int pv_frame_marked(const lxb_dom_node_t *n)` |
| `resolve_context` | function | `src/pv_inline.c:753` | `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                        ...` |
| `row_atoms_space_separated` | function | `src/pv_inline.c:212` | `static int row_atoms_space_separated(const lxb_dom_node_t *p, const css_sheet *sheet,            ...` |
| `row_element` | function | `src/pv_inline.c:538` | `static const lxb_dom_node_t *row_element(const lxb_dom_node_t *par, const css_sheet *sheet,      ...` |
| `row_lone_float_side` | function | `src/pv_inline.c:120` | `static int row_lone_float_side(const lxb_dom_node_t *p, const css_sheet *sheet,                  ...` |
| `stops_decoration` | function | `src/pv_inline.c:453` | `static int stops_decoration(const lxb_dom_node_t *p, const css_style *cs,                        ...` |
| `subtree_has_own_text` | function | `src/pv_inline.c:645` | `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                    ...` |
| `walk` | function | `src/pv_inline.c:1537` | `* far on this walk (they are all inside this element). */                          /* The innermo...` |
| `_POSIX_C_SOURCE` | macro | `src/pv_links.c:9` | `#define _POSIX_C_SOURCE` |
| `pv_links_add` | function | `src/pv_links.c:44` | `int pv_links_add(pv_links *l, dom_node_id node, int32_t href)` |
| `pv_links_blank_add` | function | `src/pv_links.c:63` | `int pv_links_blank_add(pv_links *l, int32_t href)` |
| `pv_links_clear` | function | `src/pv_links.c:18` | `void pv_links_clear(pv_links *l)` |
| `pv_links_copy` | function | `src/pv_links.c:82` | `int pv_links_copy(pv_links *dst, const pv_links *src)` |
| `pv_links_find` | function | `src/pv_links.c:57` | `const char *pv_links_find(const pv_links *l, dom_node_id node)` |
| `pv_links_href` | function | `src/pv_links.c:27` | `int pv_links_href(pv_links *l, const char *href, size_t len)` |
| `pv_links_is_blank` | function | `src/pv_links.c:76` | `int pv_links_is_blank(const pv_links *l, const char *href)` |
| `pv_rebase` | function | `src/pv_links.c:106` | `void pv_rebase(pv_view *v, const char *base, pv_resolve_fn resolve, void *ctx)` |
| `rebase_dup` | function | `src/pv_links.c:97` | `static void rebase_dup(char **s, const char *base, pv_resolve_fn f, void *ctx)` |
| `rebased` | function | `src/pv_links.c:93` | `static const char *rebased(const char *ref, const char *base, pv_resolve_fn f, void *ctx, char *o...` |
| `URL` | function | `src/pv_live.c:1151` | `* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);` |
| `_POSIX_C_SOURCE` | macro | `src/pv_live.c:5` | `#define _POSIX_C_SOURCE` |
| `after_wbr` | function | `src/pv_live.c:31` | `static int after_wbr(const lxb_dom_node_t *n)` |
| `block_id` | function | `src/pv_live.c:1004` | `* box block_id (spec/float.md §7d, slashdot rail): without an * anchor the layout layer cannot position it and it...` |
| `box_outside_table` | function | `src/pv_live.c:19` | `static int box_outside_table(const pv_box_reg *br, int box, const lxb_dom_node_t *table)` |
| `build_tree` | function | `src/pv_live.c:75` | `static pv_status build_tree(const hp_document *doc, int js_enabled, int reader,                  ...` |
| `content` | function | `src/pv_live.c:1222` | `* gate is the SAME as for elements with content (is_block_like + * css_has_boxdeco): whether a box exists is decided...` |
| `control` | function | `src/pv_live.c:527` | `* caret_color tints the caret of the focused control (2026-07-10). */ pv_set_text_ext(v, &ctl_ext);` |
| `downstream` | function | `src/pv_live.c:878` | `* downstream (rp_evaluate rejects it). A bare <img> * with nothing to show keeps the old skip. */ const css_style...` |
| `engine` | function | `src/pv_live.c:1863` | `* layout engine (contiguous item gather) drops every cell onto its own row and          * a 2-col...` |
| `flow` | function | `src/pv_live.c:1727` | `* it is removed from flow (CSS 2.1 9.7), so neither a block change nor * a pending break may flush the band through...` |
| `height` | function | `src/pv_live.c:798` | `* times its height (jkanime's donghuas/ovas panes). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);` |
| `inside` | function | `src/pv_live.c:208` | `* page inside (the top one collapses with the first child's margin), so a * margin-only body stays box-less. */...` |
| `it` | function | `src/pv_live.c:1767` | `* only the first line opens it (and collapses its margins). A first * line that follows a newline ending the...` |
| `line` | function | `src/pv_live.c:1872` | `* to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);` |
| `line_strut` | function | `src/pv_live.c:53` | `static int line_strut(const lxb_dom_node_t *n, const css_style *cs, const pv_container_reg *reg, ...` |
| `prefix_zwsp` | function | `src/pv_live.c:42` | `static char *prefix_zwsp(const char *s)` |
| `pv_build_live` | function | `src/pv_live.c:64` | `pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader,                      ...` |
| `px` | function | `src/pv_live.c:709` | `* the viewBox extent for intrinsic px (slashdot social-icon balloon). */                 if (iw <...` |
| `would` | function | `src/pv_live.c:1676` | `* one its text would (bg), like the element's own text. */ pv_set_bgcolor(v, bg);` |
| `_POSIX_C_SOURCE` | macro | `src/pv_media.c:6` | `#define _POSIX_C_SOURCE` |
| `acquire_page_sheet` | function | `src/pv_media.c:272` | `shc_sheet *acquire_page_sheet(dr_table *refs, lxb_dom_node_t *root, const char *extern_css,      ...` |
| `add_options` | function | `src/pv_media.c:462` | `static int add_options(sm_buf *b, const lxb_dom_node_t *node, unsigned off, int in_group)` |
| `ascii_ieq` | function | `src/pv_media.c:318` | `static int ascii_ieq(const char *s, const char *lit)` |
| `attr_dup` | function | `src/pv_media.c:330` | `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen)` |
| `attributes` | function | `src/pv_media.c:225` | `* carries those attributes (spec/css.md, "Root matcher"). */ int root_els_match(void *ctx, const ...` |
| `classify_input` | function | `src/pv_media.c:415` | `pv_input_type classify_input(const char *type)` |
| `collect_text` | function | `src/pv_media.c:391` | `char *collect_text(const lxb_dom_node_t *el)` |
| `control_lock` | function | `src/pv_media.c:450` | `int control_lock(lxb_dom_element_t *el)` |
| `dimensions` | function | `src/pv_media.c:157` | `* viewport dimensions (data: inline detection, <picture> <source> scanning). */ void srcset_first...` |
| `find_body` | function | `src/pv_media.c:189` | `lxb_dom_node_t *find_body(lxb_dom_node_t *root)` |
| `find_root_els` | function | `src/pv_media.c:196` | `pv_root_els find_root_els(lxb_dom_node_t *root)` |
| `form_for` | function | `src/pv_media.c:362` | `int form_for(const form_table *ft, const lxb_dom_node_t *n,                     const lxb_dom_nod...` |
| `forms_add` | function | `src/pv_media.c:339` | `int forms_add(form_table *ft, const lxb_dom_node_t *node)` |
| `forms_free` | function | `src/pv_media.c:311` | `void forms_free(form_table *ft)` |
| `has_attr` | function | `src/pv_media.c:444` | `static int has_attr(lxb_dom_element_t *el, const char *name)` |
| `present` | function | `src/pv_media.c:16` | `* when no width descriptors are present (density-only or bare URLs). */ void srcset_best_url(cons...` |
| `root_style_dup` | function | `src/pv_media.c:209` | `char *root_style_dup(const pv_root_els *roots)` |
| `srcset_slot_width` | function | `src/pv_media.c:111` | `int srcset_slot_width(const lxb_char_t *sizes, size_t slen,                               int vie...` |
| `string` | function | `src/pv_media.c:236` | `* Returns a heap string (caller frees) or NULL when neither carries a class —  * NULL simply mean...` |
| `under_unrendered` | function | `src/pv_media.c:378` | `static int under_unrendered(const lxb_dom_node_t *n, const lxb_dom_node_t *el)` |
| `font_owner` | function | `src/pv_strut.c:33` | `static const lxb_dom_node_t *font_owner(const lxb_dom_node_t *el, const css_sheet *sheet, pv_styl...` |
| `generic_only` | function | `src/pv_strut.c:25` | `static int generic_only(const char *list)` |
| `line_block` | function | `src/pv_strut.c:13` | `static const lxb_dom_node_t *line_block(const lxb_dom_node_t *el, const css_sheet *sheet, pv_styl...` |
| `pv_set_strut` | function | `src/pv_strut.c:42` | `void pv_set_strut(pv_view *v, const lxb_dom_node_t *text, const css_sheet *sheet, pv_style_cache ...` |
| `_POSIX_C_SOURCE` | macro | `src/pv_style.c:6` | `#define _POSIX_C_SOURCE` |
| `align_declared_above` | function | `src/pv_style.c:393` | `static int align_declared_above(lxb_dom_element_t *el, const pv_style_cache *cache)` |
| `ancestor` | function | `src/pv_style.c:1530` | `* box of its nearest positioned ancestor (10.1). Fixed (the viewport) and anything else is indefi...` |
| `attr_type_is` | function | `src/pv_style.c:563` | `static int attr_type_is(const char *type, size_t tl, const char *want)` |
| `blockify_column_item` | function | `src/pv_style.c:711` | `static void blockify_column_item(lxb_dom_element_t *el, css_style *cs)` |
| `box_reg_id_ex` | function | `src/pv_style.c:1320` | `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,                ...` |
| `builder` | function | `src/pv_style.c:1499` | `* unresolvable in this flat builder (no containing width in hand). box-sizing:border-box  * (the ...` |
| `cached_element_style` | function | `src/pv_style.c:1147` | `css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,                    ...` |

Next: [SYMBOLS_p26.md](SYMBOLS_p26.md)
