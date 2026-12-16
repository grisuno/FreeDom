# API (page 16 of 19)
Previous: [API_p15.md](API_p15.md)

## src/page_view_internal.h
Depends on: `include/box_style.h`, `include/box_tree.h`, `include/css.h`, `include/css_chain.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_vars.h`, `include/dom.h`, `include/flex_layout.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/page_view.h`, `include/pres_hints.h`, `include/sheet_cache.h`, `include/svg_render.h`, `include/util.h`
Imported by: `src/page_view.c`, `src/pv_container.c`, `src/pv_inline.c`, `src/pv_live.c`, `src/pv_media.c`, `src/pv_style.c`, `src/pv_svg_markup.c`, `tests/test_page_view.c`
- `ignored` (function) `src/page_view_internal.h:96` `* color and is ignored (fail closed). */ #define PV_COLOR_TOKEN_MAX 64u /* --- author flex/grid container layout...`
- `address` (function) `src/page_view_internal.h:116` `* registry accepts must be one the solver can address (include/box_tree.h). */ _Static_assert(PV_MAX_BOXES <=...`
- `child` (function) `src/page_view_internal.h:124` `* child (NULL = anonymous item: text directly inside the container);`
- `id` (function) `src/page_view_internal.h:148` `* group id (-1 = the nearest IS the outermost: single-level float, the * painter's old path);`
- `them` (function) `src/page_view_internal.h:213` `* them (PV_BR_ATOM_SPACE);`
- `it` (function) `src/page_view_internal.h:317` `* that stretch to it (Flexbox 9.8 rule 1);`
- `round_pct` (function) `src/page_view_internal.h:493` `int round_pct(double pct);`
- `dup_n` (function) `src/page_view_internal.h:494` `char *dup_n(const char *s, size_t n);`
- `pv_ptrmap_get` (function) `src/page_view_internal.h:495` `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out);`
- `pv_ptrmap_put` (function) `src/page_view_internal.h:496` `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v);`
- `pv_ptrmap_free` (function) `src/page_view_internal.h:497` `void pv_ptrmap_free(pv_ptrmap *m);`
- `pv_node_map_free` (function) `src/page_view_internal.h:498` `void pv_node_map_free(pv_node_map *m);`
- `pv_node_map_build` (function) `src/page_view_internal.h:500` `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root, const pv_node_ids *ids);`
- `pv_new` (function) `src/page_view_internal.h:502` `pv_view *pv_new(void);`
- `pv_set_emphasis` (function) `src/page_view_internal.h:516` `void pv_set_emphasis(pv_view *v, int bold, int italic);`
- `pv_set_indent` (function) `src/page_view_internal.h:517` `void pv_set_indent(pv_view *v, int indent);`
- `pv_set_color` (function) `src/page_view_internal.h:518` `void pv_set_color(pv_view *v, int fg_rgb);`
- `pv_set_bgcolor` (function) `src/page_view_internal.h:519` `void pv_set_bgcolor(pv_view *v, int bg_rgb);`
- `pv_set_text_style` (function) `src/page_view_internal.h:520` `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);`
- `pv_set_text_ext` (function) `src/page_view_internal.h:522` `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);`
- `pv_set_container` (function) `src/page_view_internal.h:523` `void pv_set_container(pv_view *v, int cont_id, int cont_display, int cont_gap, int cont_justify, int cont_cols, int...`
- `pv_set_row_span` (function) `src/page_view_internal.h:526` `void pv_set_row_span(pv_view *v, int row_span);`
- `pv_set_grid_area` (function) `src/page_view_internal.h:527` `void pv_set_grid_area(pv_view *v, int row_start, int col_start);`
- `pv_set_grid` (function) `src/page_view_internal.h:528` `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);`
- `pv_set_grid_rows` (function) `src/page_view_internal.h:529` `void pv_set_grid_rows(pv_view *v, int grid_rows);`
- `pv_set_cont_box` (function) `src/page_view_internal.h:530` `void pv_set_cont_box(pv_view *v, int cont_box_id);`
- `pv_set_flex` (function) `src/page_view_internal.h:531` `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...`
- `pv_set_flex_mauto` (function) `src/page_view_internal.h:533` `void pv_set_flex_mauto(pv_view *v, int mauto);`
- `pv_set_cont_item` (function) `src/page_view_internal.h:534` `void pv_set_cont_item(pv_view *v, int cont_item);`
- `pv_set_float_w` (function) `src/page_view_internal.h:535` `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...`
- `pv_set_float` (function) `src/page_view_internal.h:537` `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...`
- `pv_set_box` (function) `src/page_view_internal.h:542` `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);`
- `pv_set_box_pct` (function) `src/page_view_internal.h:544` `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);`
- `pv_set_box_maxw` (function) `src/page_view_internal.h:546` `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);`
- `pv_set_ua_tag` (function) `src/page_view_internal.h:547` `void pv_set_ua_tag(pv_view *v, int ua_tag);`
- `pv_set_node_id` (function) `src/page_view_internal.h:548` `void pv_set_node_id(pv_view *v, dom_node_id node_id);`
- `pv_set_block_id` (function) `src/page_view_internal.h:549` `void pv_set_block_id(pv_view *v, int block_id);`
- `pv_set_own_box` (function) `src/page_view_internal.h:550` `void pv_set_own_box(pv_view *v, int box_id);`
- `pv_set_oof` (function) `src/page_view_internal.h:551` `void pv_set_oof(pv_view *v, int oof);`
- `pv_set_replaced_valign` (function) `src/page_view_internal.h:553` `void pv_set_replaced_valign(pv_view *v, const css_style *cs);` -- int float_oid, int float_oside, int float_oml, int float_oml_pct, int float_omr, int float_omr_pct); void...
- `pv_set_justify_self` (function) `src/page_view_internal.h:554` `void pv_set_justify_self(pv_view *v, int justify_self);`
- `pv_set_block_node` (function) `src/page_view_internal.h:555` `void pv_set_block_node(pv_view *v, dom_node_id id);`
- `pv_set_br_line` (function) `src/page_view_internal.h:556` `void pv_set_br_line(pv_view *v, int br_line);`
- `pv_set_input_checked` (function) `src/page_view_internal.h:557` `void pv_set_input_checked(pv_view *v, int checked);`
- `pv_set_input_placeholder` (function) `src/page_view_internal.h:558` `void pv_set_input_placeholder(pv_view *v, int ph_color);`
- `pv_svg_append_root_attrs` (function) `src/page_view_internal.h:559` `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);`
- `pv_placeholder_color` (function) `src/page_view_internal.h:561` `int pv_placeholder_color(const css_style *ph);`
- `pv_set_input_select_opts` (function) `src/page_view_internal.h:562` `void pv_set_input_select_opts(pv_view *v, const char *select_opts);`
- `pv_free` (function) `src/page_view_internal.h:565` `void pv_free(pv_view *v);`
- `node_next` (function) `src/page_view_internal.h:566` `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root);`
- `is_block_tag` (function) `src/page_view_internal.h:567` `int is_block_tag(lxb_tag_id_t t);`
- `is_block_like` (function) `src/page_view_internal.h:568` `int is_block_like(lxb_tag_id_t t, css_display display);`
- `is_out_of_flow` (function) `src/page_view_internal.h:569` `int is_out_of_flow(const css_style *cs);`
- `is_block_like_style` (function) `src/page_view_internal.h:570` `int is_block_like_style(lxb_tag_id_t t, const css_style *cs);`
- `generates_box_style` (function) `src/page_view_internal.h:571` `int generates_box_style(lxb_tag_id_t t, const css_style *cs);`
- `causes_block_break` (function) `src/page_view_internal.h:572` `int causes_block_break(lxb_tag_id_t t, css_display display);`
- `pre_ancestor` (function) `src/page_view_internal.h:573` `int pre_ancestor(const lxb_dom_node_t *n);`
- `text_node_is_blank` (function) `src/page_view_internal.h:574` `int text_node_is_blank(const lxb_dom_node_t *c);`
- `heading_level` (function) `src/page_view_internal.h:576` `int heading_level(lxb_tag_id_t t);`
- `node_tag` (function) `src/page_view_internal.h:577` `lxb_tag_id_t node_tag(const lxb_dom_node_t *n);`
- `in_skipped_subtree` (function) `src/page_view_internal.h:578` `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, int js_enabled);`
- `font_color_attr` (function) `src/page_view_internal.h:580` `int font_color_attr(lxb_dom_element_t *el);`
- `item_ordinal` (function) `src/page_view_internal.h:581` `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item);`
- `pv_text_ext_reset` (function) `src/page_view_internal.h:582` `void pv_text_ext_reset(pv_text_ext *e);`
- `pv_text_ext_merge` (function) `src/page_view_internal.h:583` `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs);`
- `css_has_hbox` (function) `src/page_view_internal.h:584` `int css_has_hbox(const css_style *cs);`
- `pv_mauto_of` (function) `src/page_view_internal.h:585` `int pv_mauto_of(const css_style *cs);`
- `css_hbox_resolve` (function) `src/page_view_internal.h:586` `void css_hbox_resolve(const css_style *cs, pv_box_info *out);`
- `pv_control_frame_cleared` (function) `src/page_view_internal.h:587` `int pv_control_frame_cleared(const css_style *cs);`
- `ua_field_background` (function) `src/page_view_internal.h:588` `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color);`
- `css_has_boxdeco` (function) `src/page_view_internal.h:589` `int css_has_boxdeco(const css_style *cs);`
- `cont_reg_init` (function) `src/page_view_internal.h:590` `int cont_reg_init(pv_container_reg *reg, size_t cap);`
- `cont_reg_free` (function) `src/page_view_internal.h:591` `void cont_reg_free(pv_container_reg *reg);`
- `container_id` (function) `src/page_view_internal.h:592` `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node);`
- `link_cont_chain` (function) `src/page_view_internal.h:593` `void link_cont_chain(pv_container_reg *reg, pv_item_track *tr, const pv_cont_info *cont);`
- `link_table_cont` (function) `src/page_view_internal.h:595` `void link_table_cont(pv_container_reg *reg, pv_item_track *tr, int cid, const pv_cont_info *cont);`
- `annotate_flow_run` (function) `src/page_view_internal.h:597` `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const pv_cont_info *cont, const...`
- `box_reg_has` (function) `src/page_view_internal.h:603` `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node);` -- int css_has_boxdeco(const css_style *cs); int cont_reg_init(pv_container_reg *reg, size_t cap); void...
- `box_reg_free` (function) `src/page_view_internal.h:604` `void box_reg_free(pv_box_reg *r);`
- `box_reg_id` (function) `src/page_view_internal.h:605` `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px);`
- `pseudo_box_reg` (function) `src/page_view_internal.h:607` `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double font_px);`
- `pseudo_inline_reg` (function) `src/page_view_internal.h:610` `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double...` -- const pv_cont_info *cont); void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const...
- `pseudo_generates_box` (function) `src/page_view_internal.h:612` `int pseudo_generates_box(const css_style *ps);`
- `pseudo_is_oof` (function) `src/page_view_internal.h:613` `int pseudo_is_oof(const css_style *ps);`
- `pseudo_inline_box` (function) `src/page_view_internal.h:614` `int pseudo_inline_box(const css_style *ps);`
- `pseudo_text_style` (function) `src/page_view_internal.h:615` `void pseudo_text_style(const css_style *ps, int ctx_color, int ctx_bold, int ctx_italic, int *color, int *bold, int...`
- `pseudo_is_block` (function) `src/page_view_internal.h:617` `int pseudo_is_block(const css_style *ps);`
- `pseudo_key` (function) `src/page_view_internal.h:618` `const void *pseudo_key(const lxb_dom_node_t *el, int which);`
- `pv_style_cache_init` (function) `src/page_view_internal.h:619` `int pv_style_cache_init(pv_style_cache *c);`
- `pv_style_cache_free` (function) `src/page_view_internal.h:620` `void pv_style_cache_free(pv_style_cache *c);`
- `pv_style_cache_reserve` (function) `src/page_view_internal.h:621` `void pv_style_cache_reserve(pv_style_cache *c, size_t n);`
- `pv_cached_font_px` (function) `src/page_view_internal.h:626` `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node);` -- int pseudo_generates_box(const css_style *ps); int pseudo_is_oof(const css_style *ps); int pseudo_inline_box(const...
- `pv_parent_element` (function) `src/page_view_internal.h:627` `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el);`
- `pv_table_spacing` (function) `src/page_view_internal.h:628` `int pv_table_spacing(const css_style *cs);`
- `cached_element_style_ref` (function) `src/page_view_internal.h:629` `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `pv_inherited_color` (function) `src/page_view_internal.h:631` `int pv_inherited_color(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `svg_css_paint_attrs` (function) `src/page_view_internal.h:635` `void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, char *out, size_t cap);`
- `inherited_text_color` (function) `src/page_view_internal.h:637` `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);`
- `is_inline_container_style` (function) `src/page_view_internal.h:639` `int is_inline_container_style(const css_style *cs);`
- `parent_is_author_container` (function) `src/page_view_internal.h:640` `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);`
- `box_reg_id_ex` (function) `src/page_view_internal.h:642` `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px, const css_sheet...`
- `subtree_is_oof` (function) `src/page_view_internal.h:646` `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `apply_css_replaced_size` (function) `src/page_view_internal.h:648` `void apply_css_replaced_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih);`
- `css_replaced_h_fixed` (function) `src/page_view_internal.h:650` `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `nearest_ancestor_content_width` (function) `src/page_view_internal.h:652` `int nearest_ancestor_content_width(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...`
- `css_to_fx_justify` (function) `src/page_view_internal.h:656` `int css_to_fx_justify(css_justify j);`
- `mono_generic_size` (function) `src/page_view_internal.h:657` `void mono_generic_size(const pv_text_ext *ext, int *font_scale);`
- `col_free_share` (function) `src/page_view_internal.h:658` `int col_free_share(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache, int...`
- `is_layout_container` (function) `src/page_view_internal.h:660` `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache);`
- `css_inline_boxdeco` (function) `src/page_view_internal.h:662` `int css_inline_boxdeco(const css_style *cs);`
- `li_is_list_item` (function) `src/page_view_internal.h:663` `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet, pv_style_cache *cache);`
- `pv_deep_text_oof_before` (function) `src/page_view_internal.h:665` `int pv_deep_text_oof_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
- `pv_element_has_before` (function) `src/page_view_internal.h:667` `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
- `subtree_has_own_text` (function) `src/page_view_internal.h:669` `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...`
- `media_has_source` (function) `src/page_view_internal.h:672` `int media_has_source(const lxb_dom_node_t *n);`
- `element_is_content_leaf` (function) `src/page_view_internal.h:673` `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
- `resolve_context` (function) `src/page_view_internal.h:675` `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, const char **href...`
- `out` (function) `src/page_view_internal.h:688` `* attributes and display:none descendants left out (src/pv_svg_markup.c). NULL past * SV_MAX_INPUT /...`
- `collapse_ws` (function) `src/page_view_internal.h:693` `char *collapse_ws(const char *s, size_t n);`
- `pv_frame_marked` (function) `src/page_view_internal.h:694` `int pv_frame_marked(const lxb_dom_node_t *n);`
- `parse_dim` (function) `src/page_view_internal.h:695` `int parse_dim(const lxb_char_t *s, size_t len);`
- `srcset_best_url` (function) `src/page_view_internal.h:696` `void srcset_best_url(const lxb_char_t *srcset, size_t len, int slot_width, const char **out, size_t *out_len);`
- `srcset_slot_width` (function) `src/page_view_internal.h:699` `int srcset_slot_width(const lxb_char_t *sizes, size_t slen, int viewport_w);`
- `srcset_first_url` (function) `src/page_view_internal.h:701` `void srcset_first_url(const lxb_char_t *srcset, size_t len, const char **out, size_t *out_len);`
- `find_body` (function) `src/page_view_internal.h:703` `lxb_dom_node_t *find_body(lxb_dom_node_t *root);`
- `root_style_dup` (function) `src/page_view_internal.h:705` `char *root_style_dup(const pv_root_els *roots);`
- `root_els_match` (function) `src/page_view_internal.h:706` `int root_els_match(void *ctx, const css_sel *sel);`
- `collect_root_scope` (function) `src/page_view_internal.h:707` `char *collect_root_scope(lxb_dom_node_t *root);`
- `acquire_page_sheet` (function) `src/page_view_internal.h:708` `shc_sheet *acquire_page_sheet(lxb_dom_node_t *root, const char *extern_css, size_t extern_len, int prefers_dark, int...`
- `forms_free` (function) `src/page_view_internal.h:711` `void forms_free(form_table *ft);`
- `attr_dup` (function) `src/page_view_internal.h:712` `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen);`
- `forms_add` (function) `src/page_view_internal.h:713` `int forms_add(form_table *ft, const lxb_dom_node_t *node);`
- `form_for` (function) `src/page_view_internal.h:714` `int form_for(const form_table *ft, const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
- `collect_text` (function) `src/page_view_internal.h:716` `char *collect_text(const lxb_dom_node_t *el);`
- `control_chars` (function) `src/page_view_internal.h:718` `int control_chars(lxb_dom_element_t *el, const char *name);`
- `describe_control` (function) `src/page_view_internal.h:719` `int describe_control(lxb_dom_element_t *el, lxb_tag_id_t tag, const lxb_dom_node_t *node, pv_input_type *out_type...`
- `list_marker` (function) `src/page_view_internal.h:723` `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style, char *out, size_t cap);`
- `nearest_table` (function) `src/page_view_internal.h:726` `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);`
- `nearest_row` (function) `src/page_view_internal.h:728` `const lxb_dom_node_t *nearest_row(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);`
- `parent_is_table_internal` (function) `src/page_view_internal.h:730` `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr);`
- `cell_has_nested_table` (function) `src/page_view_internal.h:731` `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr);`
- `cell_span_attr` (function) `src/page_view_internal.h:732` `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, long max);`
- `table_cell_pos` (function) `src/page_view_internal.h:734` `int table_cell_pos(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, int *row, int *col);`
- `cell_is_grid_item` (function) `src/page_view_internal.h:736` `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base, pv_flow_reg *fr);`
- `in_collected_cell` (function) `src/page_view_internal.h:738` `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base, pv_flow_reg *fr);`
- `table_columns` (function) `src/page_view_internal.h:740` `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr);`
- `in_hidden_subtree` (function) `src/page_view_internal.h:741` `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...`
- `in_boilerplate_subtree` (function) `src/page_view_internal.h:744` `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
- `in_closed_details_subtree` (function) `src/page_view_internal.h:745` `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
- `annotate_replaced_run` (function) `src/page_view_internal.h:746` `void annotate_replaced_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, pv_cont_info *cont, const...`
- `pv_root_insets` (function) `src/page_view_internal.h:751` `void pv_root_insets(const css_style *body, int out[4]);`
- `collect_page_css` (function) `src/page_view_internal.h:752` `char *collect_page_css(lxb_dom_node_t *root, const char *extern_css, size_t extern_len, size_t *outlen);`
- `pv_counters_pass` (function) `src/page_view_internal.h:754` `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);`
- `bg_from_inline` (function) `src/page_view_internal.h:755` `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block, const css_sheet *sheet, pv_style_cache *cache);`
- `append_hidden_controls` (function) `src/page_view_internal.h:757` `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache...`

## src/pdf_export.c
Depends on: `include/pdf_export.h`
- `pe_safe_basename` (function) `src/pdf_export.c:25` `pe_status pe_safe_basename(const char *title, char *out, size_t outsz)`
- `pe_build_path_ext` (function) `src/pdf_export.c:66` `pe_status pe_build_path_ext(const char *dir, const char *title, const char *ext,
                ...`
- `pe_build_path` (function) `src/pdf_export.c:91` `pe_status pe_build_path(const char *dir, const char *title, char *out, size_t outsz)`
- `pe_paginate` (function) `src/pdf_export.c:95` `size_t pe_paginate(const double *tops, const double *heights, size_t n,
                   double...`

## src/perf_trace.c
Depends on: `include/perf_trace.h`
- `pt_init` (function) `src/perf_trace.c:16` `void pt_init(pt_trace *t)`
- `pt_elapsed_us` (function) `src/perf_trace.c:21` `uint64_t pt_elapsed_us(uint64_t start_us, uint64_t end_us)`
- `pt_record` (function) `src/perf_trace.c:26` `void pt_record(pt_trace *t, pt_stage stage, uint64_t elapsed_us)`
- `pt_count` (function) `src/perf_trace.c:35` `size_t pt_count(const pt_trace *t, pt_stage stage)`
- `pt_last_us` (function) `src/perf_trace.c:40` `uint64_t pt_last_us(const pt_trace *t, pt_stage stage)`
- `pt_min_us` (function) `src/perf_trace.c:49` `uint64_t pt_min_us(const pt_trace *t, pt_stage stage)`
- `pt_max_us` (function) `src/perf_trace.c:60` `uint64_t pt_max_us(const pt_trace *t, pt_stage stage)`
- `cmp_u64` (function) `src/perf_trace.c:71` `static int cmp_u64(const void *a, const void *b)`
- `pt_median_us` (function) `src/perf_trace.c:79` `uint64_t pt_median_us(const pt_trace *t, pt_stage stage)`
- `pt_stage_name` (function) `src/perf_trace.c:89` `const char *pt_stage_name(pt_stage stage)`
- `pt_format` (function) `src/perf_trace.c:109` `size_t pt_format(const pt_trace *t, char *buf, size_t cap)`

## src/popup_link.c
Depends on: `include/popup_link.h`
- `pl_init` (function) `src/popup_link.c:10` `void pl_init(pl_table *t)`
- `find_popup` (function) `src/popup_link.c:14` `static const pl_link_entry *find_popup(const pl_table *t, uint32_t popup)`
- `find_token` (function) `src/popup_link.c:21` `static const pl_link_entry *find_token(const pl_table *t, uint32_t opener, int token)`
- `pl_link` (function) `src/popup_link.c:28` `int pl_link(pl_table *t, uint32_t opener_uid, uint32_t popup_uid, int token)`
- `pl_opener_of` (function) `src/popup_link.c:42` `int pl_opener_of(const pl_table *t, uint32_t popup_uid, uint32_t *opener_uid, int *token)`
- `pl_popup_of` (function) `src/popup_link.c:50` `uint32_t pl_popup_of(const pl_table *t, uint32_t opener_uid, int token)`
- `pl_route` (function) `src/popup_link.c:55` `int pl_route(const pl_table *t, uint32_t from_uid, int id, uint32_t *dest_uid, char *rel, size_t ...`
- `pl_gone` (function) `src/popup_link.c:65` `size_t pl_gone(pl_table *t, uint32_t uid, pl_note *out, size_t cap)`

## src/pq_seal.c
Depends on: `include/pq_seal.h`
- `pqs_buf_free` (function) `src/pq_seal.c:23` `void pqs_buf_free(uint8_t *buf, size_t len)`
- `pqs_free` (function) `src/pq_seal.c:29` `void pqs_free(pqs_keys *k)`
- `keys_wrap` (function) `src/pq_seal.c:35` `static pqs_keys *keys_wrap(EVP_PKEY *pkey)`
- `pqs_generate` (function) `src/pq_seal.c:42` `pqs_status pqs_generate(pqs_keys **out)`
- `pqs_export` (function) `src/pq_seal.c:55` `pqs_status pqs_export(const pqs_keys *k, uint8_t **der, size_t *len)`
- `pqs_import` (function) `src/pq_seal.c:68` `pqs_status pqs_import(const uint8_t *der, size_t len, pqs_keys **out)`
- `derive_key` (function) `src/pq_seal.c:81` `static int derive_key(const uint8_t ss[PQS_SS_LEN], const uint8_t wrap[LS_KEY_LEN],
             ...` -- pqs_status pqs_import(const uint8_t *der, size_t len, pqs_keys **out) { if (der == NULL || out == NULL) return...
- `pqs_seal` (function) `src/pq_seal.c:106` `pqs_status pqs_seal(const pqs_keys *k, const uint8_t wrap[LS_KEY_LEN],
                    const ...`
- `pqs_open` (function) `src/pq_seal.c:147` `pqs_status pqs_open(const pqs_keys *k, const uint8_t wrap[LS_KEY_LEN],
                    const ...`

## src/prefetch.c
Depends on: `include/import_map.h`, `include/prefetch.h`, `include/req_meta.h`, `include/url.h`
- `is_ws` (function) `src/prefetch.c:27` `static int is_ws(char c)`
- `is_name_char` (function) `src/prefetch.c:31` `static int is_name_char(char c)`
- `lower` (function) `src/prefetch.c:36` `static int lower(int c)`
- `ci_starts` (function) `src/prefetch.c:41` `static int ci_starts(const char *p, const char *end, const char *kw)` -- static int is_ws(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f'; } static int...
- `ci_find` (function) `src/prefetch.c:50` `static const char *ci_find(const char *p, const char *end, const char *kw)` -- static int lower(int c) { return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c; } /* Case-insensitive: [p,end) starts...
- `ci_eq_span` (function) `src/prefetch.c:59` `static int ci_eq_span(const char *s, size_t n, const char *kw)`
- `emit` (function) `src/prefetch.c:121` `static void emit(pf_list *out, pf_kind kind, const char *val, size_t vlen)`
- `pf_scan` (function) `src/prefetch.c:134` `int pf_scan(const char *html, size_t len, pf_list *out)`
- `pf_list_free` (function) `src/prefetch.c:203` `void pf_list_free(pf_list *l)`
- `js_ident_ch` (function) `src/prefetch.c:214` `static int js_ident_ch(char c)`
- `js_skip_ws` (function) `src/prefetch.c:219` `static size_t js_skip_ws(const char *s, size_t i, size_t n)`
- `js_skip_string` (function) `src/prefetch.c:226` `static size_t js_skip_string(const char *s, size_t i, size_t n)` -- /* --- ES module graph (spec/prefetch.md section 8) --- static int js_ident_ch(char c) { return (c >= 'a' && c <=...
- `js_take_spec` (function) `src/prefetch.c:233` `static void js_take_spec(const char *s, size_t i, size_t n,
                         char (*out)[...` -- static size_t js_skip_ws(const char *s, size_t i, size_t n) { while (i < n && (s[i] == ' ' || s[i] == '\t' || s[i]...
- `pf_scan_imports` (function) `src/prefetch.c:248` `size_t pf_scan_imports(const char *js, size_t len, char (*out)[PF_SPEC_MAX], size_t cap)`
- `pf_pool_add` (function) `src/prefetch.c:295` `int pf_pool_add(pf_pool *p, const char *url)`
- `pf_is_js` (function) `src/prefetch.c:319` `static int pf_is_js(const char *url, const char *ctype)`
- `pf_url_cb` (function) `src/prefetch.c:327` `static int pf_url_cb(void *ctx, const char *base, const char *ref, char *out, size_t outsz)`
- `pf_url_shaped` (function) `src/prefetch.c:332` `static int pf_url_shaped(const char *sp)`
- `pf_follow_imports` (function) `src/prefetch.c:341` `static void pf_follow_imports(pf_pool *p, const char *base, const char *body, size_t len)` -- Queues the static imports of a fetched module body, resolved the way the module loader resolves them: through the...
- `pf_worker` (function) `src/prefetch.c:357` `static void *pf_worker(void *arg)`
- `pf_pool_start` (function) `src/prefetch.c:397` `int pf_pool_start(pf_pool *p, const char *const *urls, size_t nurls,
                  pf_fetch_f...`
- `pool_start` (function) `src/prefetch.c:404` `static int pool_start(pf_pool *p, const char *const *urls, const int *dests, size_t nurls,
      ...` -- map (owned on success) is set BEFORE the threads start: they read it after a * fetch, unlocked, and it never changes...
- `pf_pool_take` (function) `src/prefetch.c:455` `int pf_pool_take(pf_pool *p, const char *url, int *rc, int *status,
                 char **body,...`
- `pf_find_importmap` (function) `src/prefetch.c:494` `int pf_find_importmap(const char *html, size_t len, size_t *start, size_t *n)`
- `pf_pool_start_page` (function) `src/prefetch.c:515` `int pf_pool_start_page(pf_pool *p, const char *html, size_t len, const char *page_url,
          ...`
- `pf_pool_finish` (function) `src/prefetch.c:554` `void pf_pool_finish(pf_pool *p)`
- `pf_pooled_fetch` (function) `src/prefetch.c:575` `int pf_pooled_fetch(void *vctx, const char *method, const char *url,
                    const ch...`

## src/prefs.c
Depends on: `include/prefs.h`, `include/zoom.h`
- `url_valid` (function) `src/prefs.c:26` `static int url_valid(const char *url)` -- A representable URL: 1..PREFS_MAX_URL-1 bytes, no control bytes, no DEL. * Space is allowed (local paths may carry...
- `title_clean` (function) `src/prefs.c:39` `static char *title_clean(const char *src)` -- Copies src into a fresh buffer, mapping control bytes/DEL to ' ' and truncating to PREFS_MAX_TITLE bytes on a UTF-8...
- `prefs_init` (function) `src/prefs.c:66` `void prefs_init(prefs_state *p)`
- `prefs_free` (function) `src/prefs.c:74` `void prefs_free(prefs_state *p)`
- `bookmark_push` (function) `src/prefs.c:91` `static prefs_status bookmark_push(prefs_state *p, const char *url, const char *title)` -- Appends a cleaned bookmark.
- `history_push_back` (function) `src/prefs.c:109` `static prefs_status history_push_back(prefs_state *p, const char *url)` -- Appends a history entry at the BACK preserving document order (parser path; * the API path inserts at the front).
- `prefs_bookmark_index` (function) `src/prefs.c:125` `int prefs_bookmark_index(const prefs_state *p, const char *url)`
- `prefs_bookmark_toggle` (function) `src/prefs.c:132` `prefs_status prefs_bookmark_toggle(prefs_state *p, const char *url,
                             ...`
- `prefs_history_add` (function) `src/prefs.c:152` `prefs_status prefs_history_add(prefs_state *p, const char *url)`
- `prefs_format` (function) `src/prefs.c:183` `prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len)`
- `apply_kv` (function) `src/prefs.c:231` `static void apply_kv(prefs_state *out, const char *key, long val)` -- } for (size_t i = 0; i < p->history_len; ++i) { size_t space = cap - n; if (space == 0) break; int r = snprintf(buf...
- `prefs_parse` (function) `src/prefs.c:247` `prefs_status prefs_parse(const char *text, size_t len, prefs_state *out)`
- `ci_eq` (function) `src/prefs.c:313` `static int ci_eq(char a, char b)`
- `ci_starts` (function) `src/prefs.c:319` `static int ci_starts(const char *s, const char *q)`
- `ci_contains` (function) `src/prefs.c:327` `static int ci_contains(const char *s, const char *q)`
- `url_prefix_match` (function) `src/prefs.c:336` `static int url_prefix_match(const char *url, const char *q)` -- Prefix match as the user types it: the raw URL, past the scheme, and past a * leading "www." ("wiki" hits...
- `sugg_push` (function) `src/prefs.c:348` `static void sugg_push(char *out, size_t row_len, int max_rows, int *n,
                      cons...` -- Prefix match as the user types it: the raw URL, past the scheme, and past a * leading "www." ("wiki" hits...
- `prefs_suggest` (function) `src/prefs.c:357` `int prefs_suggest(const prefs_state *p, const char *query,
                  char *out, size_t ro...`
- `sb_put` (function) `src/prefs.c:382` `static void sb_put(sbuf *b, const char *s, size_t n)`
- `sb_str` (function) `src/prefs.c:397` `static void sb_str(sbuf *b, const char *s)`
- `sb_esc` (function) `src/prefs.c:400` `static void sb_esc(sbuf *b, const char *s)` -- while (nc < b->len + n + 1) nc *= 2; char *nd = (char *)realloc(b->data, nc); if (nd == NULL) { b->oom = 1; return...
- `sb_link_item` (function) `src/prefs.c:413` `static void sb_link_item(sbuf *b, const char *url, const char *label)`
- `prefs_bookmarks_page` (function) `src/prefs.c:421` `prefs_status prefs_bookmarks_page(const prefs_state *p, char **out, size_t *out_len)`

## src/pres_hints.c
Depends on: `include/css_color.h`, `include/pres_hints.h`
- `ph_is_space` (function) `src/pres_hints.c:10` `static int ph_is_space(char c)`
- `ph_parse_dimension` (function) `src/pres_hints.c:14` `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille)`
- `ph_ci_eq` (function) `src/pres_hints.c:42` `static int ph_ci_eq(const char *s, size_t len, const char *word)`
- `ph_align` (function) `src/pres_hints.c:53` `static css_align ph_align(ph_attr_fn get, void *ctx)`
- `ph_width` (function) `src/pres_hints.c:64` `static void ph_width(ph_attr_fn get, void *ctx, css_style *cs)`
- `ph_is_heading` (function) `src/pres_hints.c:76` `static int ph_is_heading(const char *tag)`
- `ph_bgcolor` (function) `src/pres_hints.c:81` `static void ph_bgcolor(ph_attr_fn get, void *ctx, css_style *cs)` -- const char *v = get(ctx, "width", &len); int px = 0, pm = 0; switch (ph_parse_dimension(v, len, &px, &pm)) { case 1...
- `ph_apply` (function) `src/pres_hints.c:93` `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs)`
- `ph_parse_nonneg` (function) `src/pres_hints.c:140` `int ph_parse_nonneg(const char *s, size_t len, int *out)`
- `ph_table_cellpadding` (function) `src/pres_hints.c:156` `int ph_table_cellpadding(ph_attr_fn get, void *ctx)`
- `ph_cell_padding` (function) `src/pres_hints.c:164` `void ph_cell_padding(int cellpad, css_style *cs)`

## src/profile.c
Depends on: `include/disk_store.h`, `include/profile.h`
- `join_path` (function) `src/profile.c:29` `static int join_path(const profile_ctx *ctx, const char *name,
                     char *out, si...`
- `keyfile_create` (function) `src/profile.c:36` `static profile_status keyfile_create(const char *dir, const char *path,
                         ...` -- #include <unistd.h> #include <openssl/crypto.h> #include <openssl/rand.h> #define PROFILE_KEYFILE_LEN (LS_SALT_LEN +...
- `profile_open` (function) `src/profile.c:59` `profile_status profile_open(profile_ctx *ctx, const char *dir)`
- `map_ds` (function) `src/profile.c:98` `static profile_status map_ds(ds_status ds)`
- `profile_load` (function) `src/profile.c:112` `profile_status profile_load(const profile_ctx *ctx, prefs_state *out)`
- `profile_save` (function) `src/profile.c:133` `profile_status profile_save(const profile_ctx *ctx, const prefs_state *p)`
- `profile_close` (function) `src/profile.c:149` `void profile_close(profile_ctx *ctx)`

## src/pv_canvas.c
Depends on: `include/freedom_config.h`, `include/page_view.h`
- `pv_canvas_add` (function) `src/pv_canvas.c:12` `pv_status pv_canvas_add(pv_view *v, int32_t node, uint32_t w, uint32_t h, const uint8_t *argb)`
- `pv_canvas_find` (function) `src/pv_canvas.c:37` `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node)`
- `pv_canvas_count` (function) `src/pv_canvas.c:43` `size_t pv_canvas_count(const pv_view *v)`
- `pv_canvas_at` (function) `src/pv_canvas.c:45` `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i)`
- `pv_canvas_clear` (function) `src/pv_canvas.c:49` `void pv_canvas_clear(pv_view *v)`
- `pv_canvas_src_node` (function) `src/pv_canvas.c:58` `int32_t pv_canvas_src_node(const char *src)`

## src/pv_container.c
Depends on: `src/page_view_internal.h`
- `node_next` (function) `src/pv_container.c:14` `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` -- pv_container — author flex/grid containers as structure: the builder helpers, the container registry and the per-run...
- `is_block_tag` (function) `src/pv_container.c:24` `int is_block_tag(lxb_tag_id_t t)`
- `is_block_like` (function) `src/pv_container.c:49` `int is_block_like(lxb_tag_id_t t, css_display display)` -- An element should be treated as block-like (eligible for box registration, hbox, float) when its CSS display...
- `resolves` (function) `src/pv_container.c:78` `* box_tree already resolves (R4/R8) had nothing to place -- every badge/close
 * button/tooltip w...`
- `is_block_like_style` (function) `src/pv_container.c:90` `int is_block_like_style(lxb_tag_id_t t, const css_style *cs)` -- is_block_like with the out-of-flow coercion applied.
- `generates_box` (function) `src/pv_container.c:94` `static int generates_box(lxb_tag_id_t t, css_display display)`
- `generates_box_style` (function) `src/pv_container.c:106` `int generates_box_style(lxb_tag_id_t t, const css_style *cs)` -- Form controls (input/select/textarea/button) are inline-block by default but can carry author CSS like...
- `causes_block_break` (function) `src/pv_container.c:113` `int causes_block_break(lxb_tag_id_t t, css_display display)` -- Returns 1 when the element should cause a block break (start a new line). display:inline-block and display:inline do...
- `pre_ancestor` (function) `src/pv_container.c:126` `int pre_ancestor(const lxb_dom_node_t *n)` -- True when an ancestor element of `n` (inclusive) is one whose UA style is * `white-space: pre` (HTML Rendering...
- `text_node_is_blank` (function) `src/pv_container.c:137` `int text_node_is_blank(const lxb_dom_node_t *c)`
- `ua_tag_of` (function) `src/pv_container.c:158` `bx_ua_tag ua_tag_of(lxb_tag_id_t t)` -- User-agent box identity of a block-level element, from its lexbor tag id.
- `heading_level` (function) `src/pv_container.c:180` `int heading_level(lxb_tag_id_t t)`
- `is_skipped_tag` (function) `src/pv_container.c:192` `static int is_skipped_tag(lxb_tag_id_t t)`
- `node_tag` (function) `src/pv_container.c:213` `lxb_tag_id_t node_tag(const lxb_dom_node_t *n)`
- `content` (function) `src/pv_container.c:218` `* a <noscript> ancestor also suppresses content (the script would run, so the * fallback is hidden);`
- `in_skipped_subtree` (function) `src/pv_container.c:221` `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                     ...` -- Nonzero if any ancestor up to base is a non-rendered container.
- `color_attr` (function) `src/pv_container.c:240` `static int color_attr(lxb_dom_element_t *el, const char *name, size_t name_len)` -- A color-valued legacy attribute (e.g. <font color>, bgcolor) as a packed 0xRRGGBB, or -1.
- `font_color_attr` (function) `src/pv_container.c:257` `int font_color_attr(lxb_dom_element_t *el)`
- `item_space_before` (function) `src/pv_container.c:260` `static int item_space_before(const lxb_dom_node_t *item)`
- `item_ordinal` (function) `src/pv_container.c:275` `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item)` -- Ordinal for a run of container `cid` whose direct-child item is `item` (NULL = * anonymous: every such run is its...
- `it` (function) `src/pv_container.c:298` `* it (they inherit in CSS). list_style drives the <li> marker (structural);`
- `pv_content_hidden` (function) `src/pv_container.c:302` `int pv_content_hidden(int box_hidden, int run_visibility)` -- The author text-presentation extensions struct (pv_text_ext) is public now (include/page_view.h): each field...
- `pv_text_ext_reset` (function) `src/pv_container.c:308` `void pv_text_ext_reset(pv_text_ext *e)`
- `pv_text_ext_merge` (function) `src/pv_container.c:340` `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs)` -- Merges one ancestor's resolved css_style into ext, nearest ancestor first (a field * already set is not overwritten...
- `css_has_hbox` (function) `src/pv_container.c:412` `int css_has_hbox(const css_style *cs)` -- True if the resolved style declares any HORIZONTAL box property, in either half of the <length-percentage>: `width...
- `pv_mauto_of` (function) `src/pv_container.c:426` `int pv_mauto_of(const css_style *cs)` -- Pre-resolves the horizontal box (px) into a run's wire fields: l/r insets = padding + non-auto margin of each side...
- `css_hbox_resolve` (function) `src/pv_container.c:433` `void css_hbox_resolve(const css_style *cs, pv_box_info *out)`
- `css_has_position` (function) `src/pv_container.c:499` `static int css_has_position(const css_style *cs)` -- A real (non-static) position makes a block box-carrying too, so its position/insets/ * z-index ride the box-def tree...
- `border_side_cleared` (function) `src/pv_container.c:506` `static int border_side_cleared(int width, int style)` -- A side whose border the author zeroed (`border:0`, `border-width:0`) or switched off * (`border:none`); an unset...
- `pv_control_frame_cleared` (function) `src/pv_container.c:512` `int pv_control_frame_cleared(const css_style *cs)` -- The author cleared the control's frame on all four sides (pure): Firefox then paints * no native field chrome at all.
- `ua_field_background` (function) `src/pv_container.c:524` `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color)` -- A text field whose author frame replaces the native chrome (frame cleared, a border or a radius: the painter then...
- `css_has_boxdeco` (function) `src/pv_container.c:531` `int css_has_boxdeco(const css_style *cs)`
- `cont_def_reset` (function) `src/pv_container.c:663` `static void cont_def_reset(pv_cont_def *d)` -- clip:rect(...) (2026-07-30): a positioned box with a clip rect needs the box def so paint_positioned_one can apply...
- `cont_reg_init` (function) `src/pv_container.c:683` `int cont_reg_init(pv_container_reg *reg, size_t cap)` -- Allocates a registry of `cap` slots.
- `cont_reg_free` (function) `src/pv_container.c:696` `void cont_reg_free(pv_container_reg *reg)`
- `container_id` (function) `src/pv_container.c:702` `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node)` -- free(reg->node); free(reg->def); reg->node = NULL; reg->def = NULL; return -1; } reg->cap = cap; return 0; } void...
- `annotate_flow_run` (function) `src/pv_container.c:790` `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items,
                 ...` -- Stamps the last run with its element's layout annotation: container membership and item slot, flex/grid item...
- `after_pending_emit` (function) `src/pv_container.c:819` `pv_status after_pending_emit(pv_view *v, pv_container_reg *reg, pv_item_track *items,
           ...`
- `trying` (function) `src/pv_container.c:847` `* a real page passes without trying (slashdot's front page saturates it), and past
 * it box_reg_...`
- `box_reg_has` (function) `src/pv_container.c:876` `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node)`
- `box_reg_free` (function) `src/pv_container.c:882` `void box_reg_free(pv_box_reg *r)`
- `border_side_off` (function) `src/pv_container.c:888` `static int border_side_off(int style)`
- `boxdef_from_style` (function) `src/pv_container.c:895` `static void boxdef_from_style(pv_box_def *d, const css_style *cs)` -- Fills *d (decoration + hbox + bg; parent_id defaults to -1) from a resolved style.
- `here` (function) `src/pv_container.c:1006` `* always 0 here (the engine sizes boxes by their content). An intrinsic * keyword on the block axis (CSS Sizing 3...`
- `glyphs` (function) `src/pv_container.c:1057` `* glyphs (the runs carry it as their fill source);`
- `box_reg_id` (function) `src/pv_container.c:1155` `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
                  ...` -- Registers (or finds) the box for `node`. font_px is the element's COMPUTED font-size, needed because the user-agent...
- `pseudo_box_reg` (function) `src/pv_container.c:1184` `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,
                          ...` -- Registers (or finds) the GENERATED box of el's ::before / ::after (which = CSS_PSEUDO_BEFORE / CSS_PSEUDO_AFTER)...
- `pseudo_inline_reg` (function) `src/pv_container.c:1202` `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,
                      c...`
- `pseudo_generates_box` (function) `src/pv_container.c:1228` `int pseudo_generates_box(const css_style *ps)` -- True iff a generated box paints or sizes something of its own: the same gate as any element's box, plus a declared...

## src/pv_inline.c
Depends on: `src/page_view_internal.h`
- `is_bold_tag` (function) `src/pv_inline.c:20` `static int is_bold_tag(lxb_tag_id_t t)` -- Tags the user-agent sheet renders bold.
- `is_italic_tag` (function) `src/pv_inline.c:25` `static int is_italic_tag(lxb_tag_id_t t)`
- `is_mono_tag` (function) `src/pv_inline.c:31` `static int is_mono_tag(lxb_tag_id_t t)` -- Tags the UA sheet sets in monospace (HTML 15.3.4; <pre> is handled with its * white-space default).
- `mono_generic_size` (function) `src/pv_inline.c:38` `void mono_generic_size(const pv_text_ext *ext, int *font_scale)` -- A bare generic monospace (the UA family of code/kbd/samp/tt/pre, or an author list that is exactly `monospace`)...
- `is_inline_level_style` (function) `src/pv_inline.c:47` `static int is_inline_level_style(lxb_tag_id_t t, const css_style *cs)` -- Inline-level box (CSS 2.1 9.2.2): display inline or inline-block, or a tag the UA * sheet makes inline, and not...
- `inline_raise` (function) `src/pv_inline.c:56` `static void inline_raise(const lxb_dom_node_t *p, const css_style *cs,
                         c...` -- The baseline shift an inline element gives the text inside it (CSS 2.1 10.8.1), added to the one of the inline...
- `inline_rel_shift` (function) `src/pv_inline.c:82` `static void inline_rel_shift(const css_style *cs, pv_text_ext *ext)` -- position:relative of an inline-level element (CSS 2.1 9.4.3): left wins over right, top over * bottom.
- `in_mixed_line` (function) `src/pv_inline.c:91` `static int in_mixed_line(const lxb_dom_node_t *p, const css_sheet *sheet,
                       ...` -- True when `p` shares a line with inline content: a sibling that is non-blank text * or an inline-level element.
- `is_float_container_style` (function) `src/pv_inline.c:112` `static int is_float_container_style(const css_style *cs)` -- A FLOATED flex/grid container (in flow otherwise).
- `row_lone_float_side` (function) `src/pv_inline.c:120` `static int row_lone_float_side(const lxb_dom_node_t *p, const css_sheet *sheet,
                 ...` -- The float side of `p`'s LONE in-flow child when that child is a floated flex/grid * container and `p` has no text of...
- `children_all_inline_block` (function) `src/pv_inline.c:139` `static int children_all_inline_block(const lxb_dom_node_t *p, const css_sheet *sheet,
           ...`
- `it` (function) `src/pv_inline.c:167` `* without it (minified markup) keeps the row gapless -- the mixed case is a known limit. */
stati...`
- `col_has_free_space` (function) `src/pv_inline.c:192` `static int col_has_free_space(const css_style *cs)` -- True iff a column can have FREE space on its main axis: a px height or a px min-height floor.
- `flex_column_flows_as_block` (function) `src/pv_inline.c:197` `static int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs,
            ...`
- `flex_column_flows_as_block_uncached` (function) `src/pv_inline.c:206` `static int flex_column_flows_as_block_uncached(const lxb_dom_node_t *el, const css_style *cs,
   ...`
- `fold_column_gap` (function) `src/pv_inline.c:274` `static void fold_column_gap(const lxb_dom_node_t *el, css_style *cs,
                            ...` -- The gap of a column that flows as block (above) is the space BETWEEN its items (Flexbox 8.1), so every item but the...
- `column_gap_candidate` (function) `src/pv_inline.c:299` `static int column_gap_candidate(const lxb_dom_node_t *el, const css_sheet *sheet,
               ...` -- Cheap prefilter: could fold_column_gap change this element's style?
- `is_layout_container` (function) `src/pv_inline.c:309` `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs,
                          ...` -- Cheap prefilter: could fold_column_gap change this element's style?
- `css_has_hmargin` (function) `src/pv_inline.c:341` `static int css_has_hmargin(const css_style *cs)` -- A display:contents parent is transparent: the item belongs to the first * box-generating ancestor (Display 3 2.5).
- `stops_decoration` (function) `src/pv_inline.c:352` `static int stops_decoration(const lxb_dom_node_t *p, const css_style *cs,
                       ...` -- True when the decorations of p's ancestors do not reach its contents (CSS Text Decoration 3 2): an out-of-flow box...
- `item_sizes_itself` (function) `src/pv_inline.c:388` `static int item_sizes_itself(const lxb_dom_node_t *el, const css_style *cs,
                     ...`
- `li_is_list_item` (function) `src/pv_inline.c:404` `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet,
                           ...` -- A marker is generated by a `display:list-item` box (CSS Lists 3 3.1), which is what the UA sheet makes an <li>; an...
- `pv_element_has_before` (function) `src/pv_inline.c:481` `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,
                            ...` -- True when the element's resolved style carries ::before generated content (spec/css.md ::before/::after: only...
- `subtree_has_own_text` (function) `src/pv_inline.c:500` `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                   ...` -- True when the subtree holds no non-blank text of its own outside skipped / hidden / closed-details subtrees...
- `is_plain_wrapper` (function) `src/pv_inline.c:522` `static int is_plain_wrapper(const lxb_dom_node_t *c, const css_style *cs)` -- A plain wrapper: a generic container with no decoration and no size of its own, so * it adds nothing to its parent's...
- `element_is_content_leaf_d` (function) `src/pv_inline.c:534` `static int element_is_content_leaf_d(const lxb_dom_node_t *n, const css_sheet *sheet,
           ...`
- `media_has_source` (function) `src/pv_inline.c:560` `int media_has_source(const lxb_dom_node_t *n)` -- Whether a <video>/<audio> names anything to play: its own `src`, or a <source> child with one.
- `element_is_content_leaf` (function) `src/pv_inline.c:574` `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet,
                    ...`
- `resolve_context` (function) `src/pv_inline.c:579` `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                       ...`
- `node_tag` (function) `src/pv_inline.c:744` `&& node_tag(p) != LXB_TAG_TD && node_tag(p) != LXB_TAG_TH && is_inline_level_style(t, cs);`
- `outermost` (function) `src/pv_inline.c:902` `* nearest IS the outermost (single-level float, old path). */ cont->float_oid = container_id(float_reg, p);`
- `opens` (function) `src/pv_inline.c:961` `* painter applies it when the box opens (band/shared context) — seeding
             * it onto ru...`
- `css_inline_boxdeco` (function) `src/pv_inline.c:1018` `css_inline_boxdeco(cs) &&
                           !is_layout_item(p, sheet, style_cache))`
- `margins` (function) `src/pv_inline.c:1057` `* margins (boxdef_from_style) and the painter applies them when
                         * it ope...`
- `container` (function) `src/pv_inline.c:1192` `* membership in this container (and none in any container further out,
                 * since i...`
- `walk` (function) `src/pv_inline.c:1315` `* far on this walk (they are all inside this element). */

                        /* The innermo...`
- `float` (function) `src/pv_inline.c:1461` `* genuinely nested float (oid != id) takes the deferred-column path. */
    if (cont->float_oid =...`
- `collapse_ws` (function) `src/pv_inline.c:1505` `char *collapse_ws(const char *s, size_t n)` -- The DESCRIPTOR must learn it too: the presentation layer lays a container out from the table, so leaving the...
- `pv_frame_marked` (function) `src/pv_inline.c:1526` `int pv_frame_marked(const lxb_dom_node_t *n)`
- `parse_dim` (function) `src/pv_inline.c:1535` `int parse_dim(const lxb_char_t *s, size_t len)`

## src/pv_live.c
Depends on: `src/page_view_internal.h`
- `pv_build_live` (function) `src/pv_live.c:10` `pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader,
                     ...`
- `url` (function) `src/pv_live.c:35` `* fetches and drops url()/@-rules). A NULL sheet is treated as empty by the css * module, so OOM here degrades to...`
- `inside` (function) `src/pv_live.c:126` `* page inside (the top one collapses with the first child's margin), so a * margin-only body stays box-less. */...`
- `control` (function) `src/pv_live.c:446` `* caret_color tints the caret of the focused control (2026-07-10). */ pv_set_text_ext(v, &ctl_ext);`
- `px` (function) `src/pv_live.c:639` `* the viewBox extent for intrinsic px (slashdot social-icon balloon). */
                if (iw <...`
- `height` (function) `src/pv_live.c:724` `* times its height (jkanime's donghuas/ovas panes). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
- `it` (function) `src/pv_live.c:765` `* pipeline never fetches it (render_doc/the painter look the frame up). */ int fr = snprintf(frame_src, sizeof...`
- `downstream` (function) `src/pv_live.c:797` `* downstream (rp_evaluate rejects it). A bare <img> * with nothing to show keeps the old skip. */ const css_style...`
- `block_id` (function) `src/pv_live.c:909` `* box block_id (spec/float.md §7d, slashdot rail): without an * anchor the layout layer cannot position it and it...`
- `URL` (function) `src/pv_live.c:1051` `* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
- `content` (function) `src/pv_live.c:1120` `* gate is the SAME as for elements with content (is_block_like + * css_has_boxdeco): whether a box exists is decided...`
- `block` (function) `src/pv_live.c:1347` `* block (Gecko): it never resolves as its own block here. */ int opens_line = block != n && (pending_break || block...`
- `would` (function) `src/pv_live.c:1522` `* one its text would (bg), like the element's own text. */ pv_set_bgcolor(v, bg);`
- `flow` (function) `src/pv_live.c:1569` `* it is removed from flow (CSS 2.1 9.7), so neither a block change nor * a pending break may flush the band through...`
- `engine` (function) `src/pv_live.c:1700` `* layout engine (contiguous item gather) drops every cell onto its own row and
         * a 2-col...`
- `line` (function) `src/pv_live.c:1709` `* to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);`

## src/pv_media.c
Depends on: `src/page_view_internal.h`
- `present` (function) `src/pv_media.c:15` `* when no width descriptors are present (density-only or bare URLs). */
void srcset_best_url(cons...`
- `srcset_slot_width` (function) `src/pv_media.c:110` `int srcset_slot_width(const lxb_char_t *sizes, size_t slen,
                              int vie...` -- Parses a sizes attribute ("(max-width: 600px) 100vw, 50vw") and returns the effective slot width in px for the given...
- `dimensions` (function) `src/pv_media.c:156` `* viewport dimensions (data: inline detection, <picture> <source> scanning). */
void srcset_first...`
- `find_body` (function) `src/pv_media.c:188` `lxb_dom_node_t *find_body(lxb_dom_node_t *root)`
- `find_root_els` (function) `src/pv_media.c:195` `pv_root_els find_root_els(lxb_dom_node_t *root)`
- `root_style_dup` (function) `src/pv_media.c:208` `char *root_style_dup(const pv_root_els *roots)` -- css_media.root_style: <html>'s style attribute as a string.
- `attributes` (function) `src/pv_media.c:224` `* carries those attributes (spec/css.md, "Root matcher"). */
int root_els_match(void *ctx, const ...`
- `string` (function) `src/pv_media.c:235` `* Returns a heap string (caller frees) or NULL when neither carries a class —
 * NULL simply mean...`
- `acquire_page_sheet` (function) `src/pv_media.c:271` `shc_sheet *acquire_page_sheet(lxb_dom_node_t *root, const char *extern_css,
                     ...` -- The page's parsed sheet: collects the CSS text and every other parse input and asks the sheet cache for it (cache ==...
- `forms_free` (function) `src/pv_media.c:310` `void forms_free(form_table *ft)`
- `ascii_ieq` (function) `src/pv_media.c:317` `static int ascii_ieq(const char *s, const char *lit)` -- } free(root_scope); free(root_style); free(style_text); return sh; } void forms_free(form_table *ft) { for (size_t i...
- `attr_dup` (function) `src/pv_media.c:329` `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen)` -- Owned NUL-terminated copy of an attribute value, or NULL when the attribute is * absent.
- `forms_add` (function) `src/pv_media.c:338` `int forms_add(form_table *ft, const lxb_dom_node_t *node)` -- Owned NUL-terminated copy of an attribute value, or NULL when the attribute is * absent.
- `form_for` (function) `src/pv_media.c:358` `int form_for(const form_table *ft, const lxb_dom_node_t *n,
                    const lxb_dom_nod...` -- } lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)node); char *method = attr_dup(el, "method"...
- `under_unrendered` (function) `src/pv_media.c:374` `static int under_unrendered(const lxb_dom_node_t *n, const lxb_dom_node_t *el)` -- Nonzero if a descendant text node sits under a non-rendered element (a <style> or <script> nested in the collected...
- `collect_text` (function) `src/pv_media.c:387` `char *collect_text(const lxb_dom_node_t *el)` -- Concatenates the descendant text of el into an owned NUL-terminated string (the value of a <textarea> / the label of...
- `classify_input` (function) `src/pv_media.c:411` `pv_input_type classify_input(const char *type)`


Next: [API_p17.md](API_p17.md)
