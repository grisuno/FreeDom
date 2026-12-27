# API (page 26 of 33)
Previous: [API_p25.md](API_p25.md)

## src/page_view_internal.h
Depends on: `include/box_style.h`, `include/box_tree.h`, `include/css.h`, `include/css_chain.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_vars.h`, `include/dom.h`, `include/flex_layout.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/page_view.h`, `include/pres_hints.h`, `include/sheet_cache.h`, `include/svg_render.h`, `include/util.h`
Imported by: `src/page_view.c`, `src/pv_clear.c`, `src/pv_collapse.c`, `src/pv_cols.c`, `src/pv_container.c`, `src/pv_counters.c`, `src/pv_generated.c`, `src/pv_inline.c`, `src/pv_live.c`, `src/pv_media.c`, `src/pv_strut.c`, `src/pv_style.c`, `src/pv_svg_markup.c`, `tests/test_page_view.c`
- `ignored` (function) `src/page_view_internal.h:94` `* color and is ignored (fail closed). */ #define PV_COLOR_TOKEN_MAX 64u /* --- author flex/grid container layout...`
- `address` (function) `src/page_view_internal.h:115` `* registry accepts must be one the solver can address (include/box_tree.h). */ _Static_assert(PV_MAX_BOXES <=...`
- `child` (function) `src/page_view_internal.h:123` `* child (NULL = anonymous item: text directly inside the container);`
- `id` (function) `src/page_view_internal.h:147` `* group id (-1 = the nearest IS the outermost: single-level float, the * painter's old path);`
- `them` (function) `src/page_view_internal.h:212` `* them (PV_BR_ATOM_SPACE);`
- `it` (function) `src/page_view_internal.h:330` `* that stretch to it (Flexbox 9.8 rule 1);`
- `round_font` (function) `src/page_view_internal.h:518` `int round_font(double units);`
- `dup_n` (function) `src/page_view_internal.h:519` `char *dup_n(const char *s, size_t n);`
- `pv_ptrmap_get` (function) `src/page_view_internal.h:520` `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out);`
- `pv_ptrmap_put` (function) `src/page_view_internal.h:521` `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v);`
- `pv_ptrmap_free` (function) `src/page_view_internal.h:522` `void pv_ptrmap_free(pv_ptrmap *m);`
- `pv_node_map_free` (function) `src/page_view_internal.h:523` `void pv_node_map_free(pv_node_map *m);`
- `pv_clear_pass` (function) `src/page_view_internal.h:526` `int pv_clear_pass(pv_view *v, const pv_node_map *map);` -- }; #define PV_COMPUTED_KEEP 1024   /* styles kept between two reads: a css_style is several KB /* --- functions and...
- `pv_node_map_build` (function) `src/page_view_internal.h:527` `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root, const pv_node_ids *ids);`
- `pv_new` (function) `src/page_view_internal.h:529` `pv_view *pv_new(void);`
- `pv_set_emphasis` (function) `src/page_view_internal.h:543` `void pv_set_emphasis(pv_view *v, int bold, int italic);`
- `pv_set_indent` (function) `src/page_view_internal.h:544` `void pv_set_indent(pv_view *v, int indent);`
- `pv_set_color` (function) `src/page_view_internal.h:545` `void pv_set_color(pv_view *v, int fg_rgb);`
- `pv_set_bgcolor` (function) `src/page_view_internal.h:546` `void pv_set_bgcolor(pv_view *v, int bg_rgb);`
- `pv_set_text_style` (function) `src/page_view_internal.h:547` `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);`
- `pv_set_text_ext` (function) `src/page_view_internal.h:549` `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);`
- `pv_settle_weights` (function) `src/page_view_internal.h:551` `void pv_settle_weights(pv_view *v);` -- const char *action, int form_id, int method); pv_status pv_append_video(pv_view *v, int heading, int block_break...
- `pv_set_container` (function) `src/page_view_internal.h:552` `void pv_set_container(pv_view *v, int cont_id, int cont_display, int cont_gap, int cont_justify, int cont_cols, int...`
- `pv_set_row_span` (function) `src/page_view_internal.h:555` `void pv_set_row_span(pv_view *v, int row_span);`
- `pv_set_grid_area` (function) `src/page_view_internal.h:556` `void pv_set_grid_area(pv_view *v, int row_start, int col_start);`
- `pv_set_grid` (function) `src/page_view_internal.h:557` `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);`
- `pv_set_grid_rows` (function) `src/page_view_internal.h:558` `void pv_set_grid_rows(pv_view *v, int grid_rows);`
- `pv_set_cont_box` (function) `src/page_view_internal.h:559` `void pv_set_cont_box(pv_view *v, int cont_box_id);`
- `pv_set_flex` (function) `src/page_view_internal.h:560` `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...`
- `pv_set_flex_mauto` (function) `src/page_view_internal.h:562` `void pv_set_flex_mauto(pv_view *v, int mauto);`
- `pv_set_cont_item` (function) `src/page_view_internal.h:563` `void pv_set_cont_item(pv_view *v, int cont_item);`
- `pv_set_float_w` (function) `src/page_view_internal.h:564` `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...`
- `pv_set_float` (function) `src/page_view_internal.h:566` `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...`
- `pv_set_box` (function) `src/page_view_internal.h:571` `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);`
- `pv_set_box_pct` (function) `src/page_view_internal.h:573` `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);`
- `pv_set_box_maxw` (function) `src/page_view_internal.h:575` `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);`
- `pv_set_ua_tag` (function) `src/page_view_internal.h:576` `void pv_set_ua_tag(pv_view *v, int ua_tag);`
- `pv_set_node_id` (function) `src/page_view_internal.h:577` `void pv_set_node_id(pv_view *v, dom_node_id node_id);`
- `pv_set_block_id` (function) `src/page_view_internal.h:578` `void pv_set_block_id(pv_view *v, int block_id);`
- `pv_set_own_box` (function) `src/page_view_internal.h:579` `void pv_set_own_box(pv_view *v, int box_id);`
- `pv_set_oof` (function) `src/page_view_internal.h:580` `void pv_set_oof(pv_view *v, int oof);`
- `pv_set_replaced_valign` (function) `src/page_view_internal.h:582` `void pv_set_replaced_valign(pv_view *v, const css_style *cs);` -- int float_oid, int float_oside, int float_oml, int float_oml_pct, int float_omr, int float_omr_pct); void...
- `pv_set_justify_self` (function) `src/page_view_internal.h:583` `void pv_set_justify_self(pv_view *v, int justify_self);`
- `pv_set_block_node` (function) `src/page_view_internal.h:584` `void pv_set_block_node(pv_view *v, dom_node_id id);`
- `pv_set_br_line` (function) `src/page_view_internal.h:585` `void pv_set_br_line(pv_view *v, int br_line);`
- `pv_set_input_checked` (function) `src/page_view_internal.h:586` `void pv_set_input_checked(pv_view *v, int checked);`
- `pv_set_input_placeholder` (function) `src/page_view_internal.h:587` `void pv_set_input_placeholder(pv_view *v, int ph_color);`
- `pv_svg_append_root_attrs` (function) `src/page_view_internal.h:588` `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);`
- `pv_placeholder_color` (function) `src/page_view_internal.h:590` `int pv_placeholder_color(const css_style *ph);`
- `pv_set_input_select_opts` (function) `src/page_view_internal.h:591` `void pv_set_input_select_opts(pv_view *v, const char *select_opts);`
- `pv_free` (function) `src/page_view_internal.h:594` `void pv_free(pv_view *v);`
- `node_next` (function) `src/page_view_internal.h:595` `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root);`
- `pv_motion_elements` (function) `src/page_view_internal.h:597` `void pv_motion_elements(pv_view *v, const pv_style_cache *cache, const pv_node_map *ids, const css_sheet *sheet);` -- void pv_set_justify_self(pv_view *v, int justify_self); void pv_set_block_node(pv_view *v, dom_node_id id); void...
- `pv_link_table` (function) `src/page_view_internal.h:598` `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *ids);`
- `is_block_tag` (function) `src/page_view_internal.h:599` `int is_block_tag(lxb_tag_id_t t);`
- `is_block_like` (function) `src/page_view_internal.h:600` `int is_block_like(lxb_tag_id_t t, css_display display);`
- `is_out_of_flow` (function) `src/page_view_internal.h:601` `int is_out_of_flow(const css_style *cs);`
- `gap_clear_of` (function) `src/page_view_internal.h:604` `int gap_clear_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` -- int pv_placeholder_color(const css_style *ph); void pv_set_input_select_opts(pv_view *v, const char *select_opts)...
- `pv_clear_gap_leave` (function) `src/page_view_internal.h:614` `void pv_clear_gap_leave(pv_clear_gap *g, pv_view *v, const lxb_dom_node_t *n);` -- Empty elements that clear floats between two runs (src/pv_clear.c): `el` is the one the walk is * in, `owed` what...
- `pv_clear_gap_enter` (function) `src/page_view_internal.h:616` `void pv_clear_gap_enter(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *n, int clear);` -- Empty elements that clear floats between two runs (src/pv_clear.c): `el` is the one the walk is * in, `owed` what...
- `pv_clear_gap_before` (function) `src/page_view_internal.h:618` `void pv_clear_gap_before(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *host, int clear);` -- Empty elements that clear floats between two runs (src/pv_clear.c): `el` is the one the walk is * in, `owed` what...
- `is_block_like_style` (function) `src/page_view_internal.h:619` `int is_block_like_style(lxb_tag_id_t t, const css_style *cs);`
- `generates_box_style` (function) `src/page_view_internal.h:620` `int generates_box_style(lxb_tag_id_t t, const css_style *cs);`
- `is_mono_tag` (function) `src/page_view_internal.h:621` `int is_mono_tag(lxb_tag_id_t t);`
- `causes_block_break` (function) `src/page_view_internal.h:622` `int causes_block_break(lxb_tag_id_t t, css_display display);` -- typedef struct { const lxb_dom_node_t *el, *parent; int value, owed; size_t at; } pv_clear_gap; /* Before the walk...
- `pre_ancestor` (function) `src/page_view_internal.h:623` `int pre_ancestor(const lxb_dom_node_t *n);`
- `text_node_is_blank` (function) `src/page_view_internal.h:624` `int text_node_is_blank(const lxb_dom_node_t *c);`
- `heading_level` (function) `src/page_view_internal.h:626` `int heading_level(lxb_tag_id_t t);`
- `node_tag` (function) `src/page_view_internal.h:627` `lxb_tag_id_t node_tag(const lxb_dom_node_t *n);`
- `in_skipped_subtree` (function) `src/page_view_internal.h:628` `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, int js_enabled);`
- `font_color_attr` (function) `src/page_view_internal.h:630` `int font_color_attr(lxb_dom_element_t *el);`
- `item_ordinal` (function) `src/page_view_internal.h:631` `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item);`
- `pv_text_ext_reset` (function) `src/page_view_internal.h:632` `void pv_text_ext_reset(pv_text_ext *e);`
- `pv_text_ext_merge` (function) `src/page_view_internal.h:633` `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs);`
- `css_has_hbox` (function) `src/page_view_internal.h:634` `int css_has_hbox(const css_style *cs);`
- `pv_mauto_of` (function) `src/page_view_internal.h:635` `int pv_mauto_of(const css_style *cs);`
- `css_hbox_resolve` (function) `src/page_view_internal.h:636` `void css_hbox_resolve(const css_style *cs, pv_box_info *out);`
- `pv_control_frame_cleared` (function) `src/page_view_internal.h:637` `int pv_control_frame_cleared(const css_style *cs);`
- `boxdef_from_style` (function) `src/page_view_internal.h:638` `void boxdef_from_style(pv_box_def *d, const css_style *cs);`
- `ua_field_background` (function) `src/page_view_internal.h:639` `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color);`
- `css_has_boxdeco` (function) `src/page_view_internal.h:640` `int css_has_boxdeco(const css_style *cs);`
- `cont_reg_init` (function) `src/page_view_internal.h:641` `int cont_reg_init(pv_container_reg *reg, size_t cap);`
- `cont_reg_free` (function) `src/page_view_internal.h:642` `void cont_reg_free(pv_container_reg *reg);`
- `container_id` (function) `src/page_view_internal.h:643` `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node);`
- `link_cont_chain` (function) `src/page_view_internal.h:644` `void link_cont_chain(pv_container_reg *reg, pv_item_track *tr, const pv_cont_info *cont);`
- `link_table_cont` (function) `src/page_view_internal.h:646` `void link_table_cont(pv_container_reg *reg, pv_item_track *tr, int cid, const pv_cont_info *cont);`
- `annotate_flow_run` (function) `src/page_view_internal.h:648` `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const pv_cont_info *cont, const...`
- `box_reg_has` (function) `src/page_view_internal.h:654` `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node);` -- int css_has_boxdeco(const css_style *cs); int cont_reg_init(pv_container_reg *reg, size_t cap); void...
- `box_reg_free` (function) `src/page_view_internal.h:655` `void box_reg_free(pv_box_reg *r);`
- `box_reg_find` (function) `src/page_view_internal.h:656` `int box_reg_find(const pv_box_reg *r, const lxb_dom_node_t *node);`
- `box_reg_id` (function) `src/page_view_internal.h:657` `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px);`
- `pseudo_box_reg` (function) `src/page_view_internal.h:659` `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double font_px);`
- `pseudo_inline_reg` (function) `src/page_view_internal.h:662` `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double...` -- void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const pv_cont_info *cont, const...
- `pseudo_generates_box` (function) `src/page_view_internal.h:664` `int pseudo_generates_box(const css_style *ps);`
- `pseudo_is_oof` (function) `src/page_view_internal.h:665` `int pseudo_is_oof(const css_style *ps);`
- `pseudo_inline_box` (function) `src/page_view_internal.h:666` `int pseudo_inline_box(const css_style *ps);`
- `pseudo_text_ext` (function) `src/page_view_internal.h:670` `void pseudo_text_ext(pv_text_ext *e, const css_style *ps);` -- The generated text's font: the pseudo's own `font-family` (bucket, @font-face and list together, like...
- `pseudo_text_style` (function) `src/page_view_internal.h:671` `void pseudo_text_style(const css_style *ps, int ctx_color, int ctx_bold, int ctx_italic, int *color, int *bold, int...`
- `pseudo_is_block` (function) `src/page_view_internal.h:673` `int pseudo_is_block(const css_style *ps);`
- `pseudo_key` (function) `src/page_view_internal.h:674` `const void *pseudo_key(const lxb_dom_node_t *el, int which);`
- `clears_floats` (function) `src/page_view_internal.h:675` `int clears_floats(const css_style *cs);`
- `float_line_step` (function) `src/page_view_internal.h:679` `void float_line_step(oof_line *o, pv_view *v, const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache...` -- A block-level float met after text of its line leaves that line open (CSS 2.1 9.5.1): run n, about to be * appended...
- `float_line_flag` (function) `src/page_view_internal.h:681` `void float_line_flag(oof_line *o, pv_view *v);`
- `oof_line_step` (function) `src/page_view_internal.h:682` `int oof_line_step(oof_line *o, int oof, int *pending_break, const lxb_dom_node_t **prev_block);`
- `within` (function) `src/page_view_internal.h:708` `* within (NULL = anywhere), emits the ::after nobody else did. */ pv_status pv_gen_leave(pv_gen *g, const...`
- `pv_style_cache_init` (function) `src/page_view_internal.h:710` `int pv_style_cache_init(pv_style_cache *c);`
- `pv_style_cache_free` (function) `src/page_view_internal.h:711` `void pv_style_cache_free(pv_style_cache *c);`
- `pv_style_cache_reserve` (function) `src/page_view_internal.h:712` `void pv_style_cache_reserve(pv_style_cache *c, size_t n);`
- `pv_scheme_init` (function) `src/page_view_internal.h:726` `void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark);` -- What PV_UA_CSS writes for ButtonText/FieldText and LinkText: colours no author would, turned into * the used...
- `pv_cached_font_px` (function) `src/page_view_internal.h:730` `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node);` -- What PV_UA_CSS writes for ButtonText/FieldText and LinkText: colours no author would, turned into * the used...
- `pv_cached_line_scale` (function) `src/page_view_internal.h:731` `int pv_cached_line_scale(const pv_style_cache *cache, const lxb_dom_node_t *node);`
- `pv_set_strut` (function) `src/page_view_internal.h:733` `void pv_set_strut(pv_view *v, const lxb_dom_node_t *text, const css_sheet *sheet, pv_style_cache *cache);` -- What PV_UA_CSS writes for ButtonText/FieldText and LinkText: colours no author would, turned into * the used...
- `pv_parent_element` (function) `src/page_view_internal.h:734` `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el);`
- `pv_table_spacing` (function) `src/page_view_internal.h:735` `int pv_table_spacing(const css_style *cs);`
- `cached_element_style_ref` (function) `src/page_view_internal.h:736` `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `pv_inherited_color` (function) `src/page_view_internal.h:738` `int pv_inherited_color(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `svg_css_paint_attrs` (function) `src/page_view_internal.h:742` `void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, char *out, size_t cap);`
- `inherited_text_color` (function) `src/page_view_internal.h:744` `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);`
- `is_inline_container_style` (function) `src/page_view_internal.h:746` `int is_inline_container_style(const css_style *cs);`
- `pv_generates_items` (function) `src/page_view_internal.h:747` `int pv_generates_items(const css_style *cs);`
- `parent_is_author_container` (function) `src/page_view_internal.h:748` `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);` -- lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el); int pv_table_spacing(const css_style *cs); const...
- `box_reg_id_ex` (function) `src/page_view_internal.h:750` `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px, const css_sheet...`
- `subtree_is_oof` (function) `src/page_view_internal.h:754` `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `apply_css_replaced_size` (function) `src/page_view_internal.h:756` `void apply_css_replaced_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih);`
- `one` (function) `src/page_view_internal.h:759` `* undeclared one (spec/frame_broker.md 12). */ void frame_zero_size(lxb_dom_element_t *el, const css_sheet *sheet...`
- `css_replaced_h_fixed` (function) `src/page_view_internal.h:761` `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `nearest_ancestor_content_width` (function) `src/page_view_internal.h:763` `int nearest_ancestor_content_width(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...`
- `nearest_ancestor_definite_height` (function) `src/page_view_internal.h:768` `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...` -- An <iframe> declared 0 wide or high takes the least a painter can hold, 1 px, never the 300x150 of an * undeclared...
- `parse_pct_attr` (function) `src/page_view_internal.h:771` `int parse_pct_attr(const lxb_char_t *s, size_t len);` -- An <iframe> declared 0 wide or high takes the least a painter can hold, 1 px, never the 300x150 of an * undeclared...
- `css_to_fx_justify` (function) `src/page_view_internal.h:772` `int css_to_fx_justify(css_justify j);`
- `mono_generic_size` (function) `src/page_view_internal.h:773` `void mono_generic_size(const pv_text_ext *ext, int *font_scale);`
- `flex_column_flows_as_block` (function) `src/page_view_internal.h:774` `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache...`
- `col_free_share` (function) `src/page_view_internal.h:776` `int col_free_share(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache, int...`
- `is_layout_item` (function) `src/page_view_internal.h:778` `int is_layout_item(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `is_layout_container` (function) `src/page_view_internal.h:779` `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache);`
- `css_inline_boxdeco` (function) `src/page_view_internal.h:781` `int css_inline_boxdeco(const css_style *cs);`
- `li_is_list_item` (function) `src/page_view_internal.h:782` `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet, pv_style_cache *cache);`
- `pv_deep_text_oof_before` (function) `src/page_view_internal.h:784` `int pv_deep_text_oof_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
- `pv_element_has_before` (function) `src/page_view_internal.h:786` `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
- `cap` (function) `src/page_view_internal.h:789` `* depth cap (the caller then keeps n's own run). */ int has_flow_content(const lxb_dom_node_t *n, const...`
- `subtree_has_own_text` (function) `src/page_view_internal.h:792` `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...`
- `media_has_source` (function) `src/page_view_internal.h:795` `int media_has_source(const lxb_dom_node_t *n);`
- `element_is_content_leaf` (function) `src/page_view_internal.h:796` `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
- `resolve_context` (function) `src/page_view_internal.h:798` `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, const char **href...`
- `out` (function) `src/page_view_internal.h:811` `* attributes and display:none descendants left out (src/pv_svg_markup.c). NULL past * SV_MAX_INPUT /...`
- `collapse_ws` (function) `src/page_view_internal.h:816` `char *collapse_ws(const char *s, size_t n);`
- `pv_frame_marked` (function) `src/page_view_internal.h:817` `int pv_frame_marked(const lxb_dom_node_t *n);`
- `pv_frame_srcdoc` (function) `src/page_view_internal.h:820` `int pv_frame_srcdoc(const lxb_dom_node_t *n);` -- An inline <svg> subtree as markup with each descendant's author-CSS paint written as attributes and display:none...
- `parse_dim` (function) `src/page_view_internal.h:821` `int parse_dim(const lxb_char_t *s, size_t len);`
- `parse_svg_dim` (function) `src/page_view_internal.h:822` `int parse_svg_dim(const lxb_char_t *s, size_t len, double font_px);`
- `srcset_best_url` (function) `src/page_view_internal.h:823` `void srcset_best_url(const lxb_char_t *srcset, size_t len, int slot_width, const char **out, size_t *out_len);`
- `srcset_slot_width` (function) `src/page_view_internal.h:826` `int srcset_slot_width(const lxb_char_t *sizes, size_t slen, int viewport_w);`
- `srcset_first_url` (function) `src/page_view_internal.h:828` `void srcset_first_url(const lxb_char_t *srcset, size_t len, const char **out, size_t *out_len);`
- `find_body` (function) `src/page_view_internal.h:830` `lxb_dom_node_t *find_body(lxb_dom_node_t *root);`
- `root_style_dup` (function) `src/page_view_internal.h:832` `char *root_style_dup(const pv_root_els *roots);`
- `root_els_match` (function) `src/page_view_internal.h:833` `int root_els_match(void *ctx, const css_sel *sel);`
- `collect_root_scope` (function) `src/page_view_internal.h:834` `char *collect_root_scope(lxb_dom_node_t *root);`
- `acquire_page_sheet` (function) `src/page_view_internal.h:835` `shc_sheet *acquire_page_sheet(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, int...`
- `forms_free` (function) `src/page_view_internal.h:838` `void forms_free(form_table *ft);`
- `attr_dup` (function) `src/page_view_internal.h:839` `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen);`
- `forms_add` (function) `src/page_view_internal.h:840` `int forms_add(form_table *ft, const lxb_dom_node_t *node);`
- `form_for` (function) `src/page_view_internal.h:841` `int form_for(const form_table *ft, const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
- `collect_text` (function) `src/page_view_internal.h:843` `char *collect_text(const lxb_dom_node_t *el);`
- `control_lock` (function) `src/page_view_internal.h:845` `int control_lock(lxb_dom_element_t *el);`
- `control_chars` (function) `src/page_view_internal.h:846` `int control_chars(lxb_dom_element_t *el, const char *name);`
- `describe_control` (function) `src/page_view_internal.h:847` `int describe_control(lxb_dom_element_t *el, lxb_tag_id_t tag, const lxb_dom_node_t *node, pv_input_type *out_type...`
- `list_marker` (function) `src/page_view_internal.h:851` `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style, char *out, size_t cap);`
- `nearest_table` (function) `src/page_view_internal.h:854` `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);`
- `nearest_row` (function) `src/page_view_internal.h:856` `const lxb_dom_node_t *nearest_row(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);`
- `parent_is_table_internal` (function) `src/page_view_internal.h:858` `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr);`
- `cell_has_nested_table` (function) `src/page_view_internal.h:859` `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr);`
- `cell_span_attr` (function) `src/page_view_internal.h:860` `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, int max);`
- `table_cell_slot` (function) `src/page_view_internal.h:862` `int table_cell_slot(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, pv_slot *out);` -- const lxb_dom_node_t *node, pv_input_type *out_type, char **out_label, char **out_name, char **out_value, int...
- `cell_content_align` (function) `src/page_view_internal.h:863` `int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache);`
- `cell_is_walked` (function) `src/page_view_internal.h:864` `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr);`
- `cell_is_grid_item` (function) `src/page_view_internal.h:865` `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base, pv_flow_reg *fr);`
- `in_collected_cell` (function) `src/page_view_internal.h:867` `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base, pv_flow_reg *fr);`
- `table_columns` (function) `src/page_view_internal.h:869` `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr);`
- `in_hidden_subtree` (function) `src/page_view_internal.h:870` `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...`
- `in_boilerplate_subtree` (function) `src/page_view_internal.h:873` `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
- `in_closed_details_subtree` (function) `src/page_view_internal.h:874` `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
- `annotate_replaced_run` (function) `src/page_view_internal.h:875` `void annotate_replaced_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, pv_cont_info *cont, const...`
- `pv_root_insets` (function) `src/page_view_internal.h:880` `void pv_root_insets(const css_style *body, int out[4]);`
- `pv_cached_vars` (function) `src/page_view_internal.h:882` `const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n);` -- pv_flow_reg *fr); int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr); int in_hidden_subtree(const...
- `pv_lift_style` (function) `src/page_view_internal.h:884` `char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen);` -- int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...
- `pv_keep_data` (function) `src/page_view_internal.h:886` `void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d);` -- int js_enabled); int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base); int...
- `collect_page_css` (function) `src/page_view_internal.h:887` `char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, size_t *outlen);`
- `pv_counters_pass` (function) `src/page_view_internal.h:889` `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);`
- `pv_cached_style` (function) `src/page_view_internal.h:895` `css_style *pv_cached_style(pv_style_cache *cache, const lxb_dom_node_t *node);` -- /* The custom properties in scope on a cached element. const cvr_chain *pv_cached_vars(const pv_style_cache *c...
- `pv_col_widths` (function) `src/page_view_internal.h:898` `void pv_col_widths(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache);` -- char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen); /* The view takes from refs what the...
- `pv_collapse_pass` (function) `src/page_view_internal.h:900` `void pv_collapse_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);` -- void  pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d); char *collect_page_css(dr_table *refs...
- `bg_from_inline` (function) `src/page_view_internal.h:901` `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block, const css_sheet *sheet, pv_style_cache *cache);`
- `append_hidden_controls` (function) `src/page_view_internal.h:903` `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache...`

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
- `pt_format` (function) `src/perf_trace.c:112` `size_t pt_format(const pt_trace *t, char *buf, size_t cap)`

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
- `undo_amp` (function) `src/prefetch.c:123` `static size_t undo_amp(char *u, size_t n)` -- The ways to write & in an attribute: a query taken raw asked for another URL than the page's * own request, so the...
- `emit` (function) `src/prefetch.c:136` `static void emit(pf_list *out, pf_kind kind, const char *val, size_t vlen, const attr_span *nonce...`
- `pf_scan` (function) `src/prefetch.c:151` `int pf_scan(const char *html, size_t len, pf_list *out)`
- `pf_list_free` (function) `src/prefetch.c:228` `void pf_list_free(pf_list *l)`
- `js_ident_ch` (function) `src/prefetch.c:239` `static int js_ident_ch(char c)`
- `js_skip_ws` (function) `src/prefetch.c:244` `static size_t js_skip_ws(const char *s, size_t i, size_t n)`
- `js_skip_string` (function) `src/prefetch.c:251` `static size_t js_skip_string(const char *s, size_t i, size_t n)` -- /* --- ES module graph (spec/prefetch.md section 8) --- static int js_ident_ch(char c) { return (c >= 'a' && c <=...
- `js_take_spec` (function) `src/prefetch.c:258` `static void js_take_spec(const char *s, size_t i, size_t n,
                         char (*out)[...` -- static size_t js_skip_ws(const char *s, size_t i, size_t n) { while (i < n && (s[i] == ' ' || s[i] == '\t' || s[i]...
- `pf_scan_imports` (function) `src/prefetch.c:273` `size_t pf_scan_imports(const char *js, size_t len, char (*out)[PF_SPEC_MAX], size_t cap)`
- `pool_add` (function) `src/prefetch.c:320` `static int pool_add(pf_pool *p, const char *url, const char *nonce, int rp)`
- `pf_pool_add` (function) `src/prefetch.c:346` `int pf_pool_add(pf_pool *p, const char *url)`
- `pf_is_js` (function) `src/prefetch.c:348` `static int pf_is_js(const char *url, const char *ctype)`
- `pf_url_cb` (function) `src/prefetch.c:356` `static int pf_url_cb(void *ctx, const char *base, const char *ref, char *out, size_t outsz)`
- `pf_url_shaped` (function) `src/prefetch.c:361` `static int pf_url_shaped(const char *sp)`
- `pf_follow_imports` (function) `src/prefetch.c:370` `static void pf_follow_imports(pf_pool *p, const char *base, const pf_job *from, const char *body,...` -- Queues the static imports of a fetched module body, resolved the way the module loader resolves them: through the...
- `pf_worker` (function) `src/prefetch.c:386` `static void *pf_worker(void *arg)`
- `pf_pool_start` (function) `src/prefetch.c:430` `int pf_pool_start(pf_pool *p, const char *const *urls, size_t nurls,
                  pf_fetch_f...`
- `pool_start` (function) `src/prefetch.c:437` `static int pool_start(pf_pool *p, const char *const *urls, const int *dests, const pf_ref *refs, ...` -- map (owned on success) is set BEFORE the threads start: they read it after a * fetch, unlocked, and it never changes...
- `pf_pool_take` (function) `src/prefetch.c:499` `int pf_pool_take(pf_pool *p, const char *url, int *rc, int *status,
                 char **body,...`
- `pf_find_importmap` (function) `src/prefetch.c:538` `int pf_find_importmap(const char *html, size_t len, size_t *start, size_t *n)`
- `pf_pool_start_page` (function) `src/prefetch.c:559` `int pf_pool_start_page(pf_pool *p, const char *html, size_t len, const char *page_url,
          ...`
- `pf_pool_finish` (function) `src/prefetch.c:602` `void pf_pool_finish(pf_pool *p)`
- `pf_pooled_fetch` (function) `src/prefetch.c:624` `int pf_pooled_fetch(void *vctx, const char *method, const char *url,
                    const ch...`

## src/prefs.c
Depends on: `include/idle_lock.h`, `include/prefs.h`, `include/url.h`, `include/zoom.h`
- `url_valid` (function) `src/prefs.c:30` `static int url_valid(const char *url)` -- A representable URL: 1..PREFS_MAX_URL-1 bytes, no control bytes, no DEL. * Space is allowed (local paths may carry...
- `title_clean` (function) `src/prefs.c:43` `static char *title_clean(const char *src)` -- Copies src into a fresh buffer, mapping control bytes/DEL to ' ' and truncating to PREFS_MAX_TITLE bytes on a UTF-8...
- `prefs_init` (function) `src/prefs.c:70` `void prefs_init(prefs_state *p)`
- `prefs_free` (function) `src/prefs.c:81` `void prefs_free(prefs_state *p)`
- `bookmark_push` (function) `src/prefs.c:94` `static prefs_status bookmark_push(prefs_state *p, const char *url, const char *title)` -- Appends a cleaned bookmark.
- `history_push_back` (function) `src/prefs.c:112` `static prefs_status history_push_back(prefs_state *p, const char *url)` -- Appends a history entry at the BACK preserving document order (parser path; * the API path inserts at the front).
- `prefs_bookmark_index` (function) `src/prefs.c:128` `int prefs_bookmark_index(const prefs_state *p, const char *url)`
- `prefs_bookmark_toggle` (function) `src/prefs.c:135` `prefs_status prefs_bookmark_toggle(prefs_state *p, const char *url,
                             ...`
- `prefs_history_add` (function) `src/prefs.c:155` `prefs_status prefs_history_add(prefs_state *p, const char *url)`
- `prefs_history_forget` (function) `src/prefs.c:184` `void prefs_history_forget(prefs_state *p)`
- `prefs_history_join` (function) `src/prefs.c:195` `prefs_status prefs_history_join(prefs_state *p, const prefs_state *saved)`
- `prefs_format` (function) `src/prefs.c:206` `prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len)`
- `apply_kv` (function) `src/prefs.c:259` `static void apply_kv(prefs_state *out, const char *key, long val)` -- } for (size_t i = 0; i < p->history_len; ++i) { size_t space = cap - n; if (space == 0) break; int r = snprintf(buf...
- `prefs_parse` (function) `src/prefs.c:283` `prefs_status prefs_parse(const char *text, size_t len, prefs_state *out)`
- `ci_eq` (function) `src/prefs.c:349` `static int ci_eq(char a, char b)`
- `ci_starts` (function) `src/prefs.c:355` `static int ci_starts(const char *s, const char *q)`
- `ci_contains` (function) `src/prefs.c:363` `static int ci_contains(const char *s, const char *q)`
- `url_prefix_match` (function) `src/prefs.c:372` `static int url_prefix_match(const char *url, const char *q)` -- Prefix match as the user types it: the raw URL, past the scheme, and past a * leading "www." ("wiki" hits...
- `sugg_push` (function) `src/prefs.c:384` `static void sugg_push(char *out, size_t row_len, int max_rows, int *n,
                      cons...` -- Prefix match as the user types it: the raw URL, past the scheme, and past a * leading "www." ("wiki" hits...
- `prefs_history_remove` (function) `src/prefs.c:393` `void prefs_history_remove(prefs_state *p, size_t i)`
- `prefs_bookmarks_clear` (function) `src/prefs.c:400` `void prefs_bookmarks_clear(prefs_state *p)`
- `prefs_suggest` (function) `src/prefs.c:411` `int prefs_suggest(const prefs_state *p, const prefs_entry *marks, size_t n_marks, const char *que...`

## src/pres_hints.c
Depends on: `include/css_color.h`, `include/pres_hints.h`
- `ph_is_space` (function) `src/pres_hints.c:11` `static int ph_is_space(char c)`
- `ph_parse_dimension` (function) `src/pres_hints.c:15` `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille)`
- `ph_ci_eq` (function) `src/pres_hints.c:43` `static int ph_ci_eq(const char *s, size_t len, const char *word)`
- `ph_align` (function) `src/pres_hints.c:54` `static css_align ph_align(ph_attr_fn get, void *ctx)`
- `ph_width` (function) `src/pres_hints.c:65` `static void ph_width(ph_attr_fn get, void *ctx, css_style *cs)`
- `ph_is_heading` (function) `src/pres_hints.c:77` `static int ph_is_heading(const char *tag)`
- `ph_color` (function) `src/pres_hints.c:82` `static int ph_color(ph_attr_fn get, void *ctx, const char *name)` -- const char *v = get(ctx, "width", &len); int px = 0, pm = 0; switch (ph_parse_dimension(v, len, &px, &pm)) { case 1...
- `ph_bgcolor` (function) `src/pres_hints.c:94` `static void ph_bgcolor(ph_attr_fn get, void *ctx, css_style *cs)` -- /* A colour attribute, or -1 when absent or not a colour. static int ph_color(ph_attr_fn get, void *ctx, const char...
- `ph_hr` (function) `src/pres_hints.c:101` `static void ph_hr(ph_attr_fn get, void *ctx, css_style *cs)` -- <hr> (HTML Rendering 15.3.11).
- `ph_iframe` (function) `src/pres_hints.c:136` `static void ph_iframe(ph_attr_fn get, void *ctx, css_style *cs)` -- <iframe> (HTML Rendering 15.4.1): width in %, and the UA sheet's 2px inset frame unless the * frameborder attribute...
- `ph_default_lp` (function) `src/pres_hints.c:148` `static void ph_default_lp(css_style *cs, int *px, int slot, int v)`
- `ph_backdrop` (function) `src/pres_hints.c:153` `static void ph_backdrop(css_style *cs, int color)` -- const char *v = get(ctx, "frameborder", &len); int fb = 1; if (v != NULL && !ph_ci_eq(v, len, "yes") &&...
- `ph_t7` (function) `src/pres_hints.c:169` `static int ph_t7(int rgb, int percent)` -- int n = cs->box_shadow_n > 0 ? cs->box_shadow_n : (cs->box_shadow_color != -1 ?
- `ph_fullscreen` (function) `src/pres_hints.c:175` `static void ph_fullscreen(css_style *cs)` -- } else { if (n == CSS_BSHADOW_LAYERS) --n; memcpy(cs->box_shadow_x[n - 1], layer, sizeof layer); } cs->box_shadow_n...
- `ph_top_layer` (function) `src/pres_hints.c:198` `void ph_top_layer(css_style *cs, ph_top kind, int em, const css_style *backdrop)`
- `ph_apply` (function) `src/pres_hints.c:237` `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs)`
- `ph_parse_nonneg` (function) `src/pres_hints.c:302` `int ph_parse_nonneg(const char *s, size_t len, int *out)`
- `ph_parse_valign` (function) `src/pres_hints.c:318` `int ph_parse_valign(const char *s, size_t len)`
- `ph_table_cellpadding` (function) `src/pres_hints.c:328` `int ph_table_cellpadding(ph_attr_fn get, void *ctx)`
- `ph_cell_padding` (function) `src/pres_hints.c:336` `void ph_cell_padding(int cellpad, css_style *cs)`
- `ph_table_border` (function) `src/pres_hints.c:346` `int ph_table_border(ph_attr_fn get, void *ctx, int *color)`
- `ph_frame` (function) `src/pres_hints.c:359` `void ph_frame(int width, int style, int color, css_style *cs)`
- `ph_row_box` (function) `src/pres_hints.c:374` `void ph_row_box(css_style *cs)`

## src/profile.c
Depends on: `include/disk_store.h`, `include/profile.h`
- `join_path` (function) `src/profile.c:30` `static int join_path(const profile_ctx *ctx, const char *name,
                     char *out, si...`
- `key_path` (function) `src/profile.c:41` `static profile_status key_path(const char *dir, char *out, size_t cap)`
- `keyfile_read` (function) `src/profile.c:50` `static profile_status keyfile_read(const char *path, keyfile *k)`
- `keyfile_write` (function) `src/profile.c:66` `static profile_status keyfile_write(const char *dir, const char *path, const uint8_t *b, size_t n)` -- Writes the keyfile atomically (tmp 0600 + fsync + rename) and blanks the one it replaces: that * may be the secret...
- `keyfile_unseal` (function) `src/profile.c:92` `static profile_status keyfile_unseal(const keyfile *k, const char *pw, size_t n, uint8_t kf[PROFI...` -- return PROFILE_ERR_IO; } int d = open(dir, O_RDONLY | O_DIRECTORY | O_CLOEXEC); if (d >= 0) { (void)fsync(d)...
- `open_with` (function) `src/profile.c:104` `static profile_status open_with(profile_ctx *ctx, const char *dir, const char *pw, size_t n)` -- /* The salt and secret of a sealed keyfile. static profile_status keyfile_unseal(const keyfile *k, const char *pw...
- `profile_open` (function) `src/profile.c:129` `profile_status profile_open(profile_ctx *ctx, const char *dir)`
- `profile_unlock` (function) `src/profile.c:135` `profile_status profile_unlock(profile_ctx *ctx, const char *dir, const char *pw, size_t n)`
- `profile_has_password` (function) `src/profile.c:141` `int profile_has_password(const char *dir)`
- `mark_of` (function) `src/profile.c:150` `static int mark_of(const uint8_t key[LS_KEY_LEN], uint8_t out[32])`
- `profile_suspend` (function) `src/profile.c:155` `int profile_suspend(profile_ctx *ctx)`
- `profile_resume` (function) `src/profile.c:161` `profile_status profile_resume(profile_ctx *ctx, const char *pw, size_t n)`
- `profile_set_password` (function) `src/profile.c:175` `profile_status profile_set_password(const char *dir, const char *old, size_t nold, const char *pw...`
- `map_ds` (function) `src/profile.c:202` `static profile_status map_ds(ds_status ds)`
- `profile_read` (function) `src/profile.c:216` `profile_status profile_read(const profile_ctx *ctx, const char *name, uint8_t **out, size_t *len)`
- `profile_write` (function) `src/profile.c:227` `profile_status profile_write(const profile_ctx *ctx, const char *name, const void *data, size_t len)`
- `profile_load` (function) `src/profile.c:234` `profile_status profile_load(const profile_ctx *ctx, prefs_state *out)`
- `profile_save` (function) `src/profile.c:246` `profile_status profile_save(const profile_ctx *ctx, const prefs_state *p)`
- `profile_close` (function) `src/profile.c:257` `void profile_close(profile_ctx *ctx)`

## src/pv_canvas.c
Depends on: `include/freedom_config.h`, `include/page_view.h`
- `pv_canvas_add` (function) `src/pv_canvas.c:12` `pv_status pv_canvas_add(pv_view *v, int32_t node, uint32_t w, uint32_t h, const uint8_t *argb)`
- `pv_canvas_find` (function) `src/pv_canvas.c:37` `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node)`
- `pv_canvas_count` (function) `src/pv_canvas.c:43` `size_t pv_canvas_count(const pv_view *v)`
- `pv_canvas_at` (function) `src/pv_canvas.c:45` `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i)`
- `pv_canvas_clear` (function) `src/pv_canvas.c:49` `void pv_canvas_clear(pv_view *v)`
- `pv_canvas_src_node` (function) `src/pv_canvas.c:58` `int32_t pv_canvas_src_node(const char *src)`

## src/pv_clear.c
Depends on: `src/page_view_internal.h`
- `block_already_open` (function) `src/pv_clear.c:11` `static int block_already_open(const pv_view *v, size_t k, const lxb_dom_node_t *const *by_id, siz...` -- Freedom - `clear` belongs to the element, not to each run in it (CSS 2.1 9.5.2, spec/float.md).
- `pv_clear_pass` (function) `src/pv_clear.c:23` `int pv_clear_pass(pv_view *v, const pv_node_map *map)`
- `node_within` (function) `src/pv_clear.c:45` `static int node_within(const lxb_dom_node_t *n, const lxb_dom_node_t *anc)`
- `pv_clear_gap_leave` (function) `src/pv_clear.c:51` `void pv_clear_gap_leave(pv_clear_gap *g, pv_view *v, const lxb_dom_node_t *n)`
- `pv_clear_gap_enter` (function) `src/pv_clear.c:69` `void pv_clear_gap_enter(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *n, int clear)`
- `pv_clear_gap_before` (function) `src/pv_clear.c:76` `void pv_clear_gap_before(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *host, int clear)`

## src/pv_collapse.c
Depends on: `include/border_collapse.h`, `src/page_view_internal.h`
- `own_style` (function) `src/pv_collapse.c:23` `static css_style *own_style(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache)`
- `read_sides` (function) `src/pv_collapse.c:28` `static void read_sides(const css_style *cs, bcl_side out[4])`
- `write_sides` (function) `src/pv_collapse.c:43` `static void write_sides(css_style *cs, const bcl_side in[4])`
- `grow` (function) `src/pv_collapse.c:50` `static int grow(void **p, size_t *cap, size_t need, size_t size)`
- `keep_strip` (function) `src/pv_collapse.c:62` `static int keep_strip(table_grid *t, lxb_dom_element_t *el)`
- `add_row` (function) `src/pv_collapse.c:69` `static int add_row(table_grid *t, lxb_dom_element_t *row, const bcl_side group[4], const css_shee...` -- void *g = realloc(*p, nc * size); if (g == NULL) return 0; p = g; cap = nc; return 1; } static int...
- `add_group` (function) `src/pv_collapse.c:112` `static int add_group(table_grid *t, lxb_dom_node_t *g, const css_sheet *sheet, pv_style_cache *ca...`
- `collapse_table` (function) `src/pv_collapse.c:135` `static void collapse_table(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache)`
- `pv_collapse_pass` (function) `src/pv_collapse.c:169` `void pv_collapse_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache)`

## src/pv_cols.c
Depends on: `src/page_view_internal.h`
- `own_style` (function) `src/pv_cols.c:12` `static css_style *own_style(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)`
- `width_of` (function) `src/pv_cols.c:17` `static col_width width_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)`
- `add_cols` (function) `src/pv_cols.c:34` `static int add_cols(lxb_dom_node_t *n, col_width w, col_width *col, int at)`
- `side_px` (function) `src/pv_cols.c:41` `static int side_px(int v)`
- `give_width` (function) `src/pv_cols.c:43` `static void give_width(css_style *cs, col_width w)`
- `first_row` (function) `src/pv_cols.c:60` `static lxb_dom_node_t *first_row(lxb_dom_node_t *table, const css_sheet *sheet, pv_style_cache *c...`
- `pv_col_widths` (function) `src/pv_cols.c:76` `void pv_col_widths(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache)`

## src/pv_container.c
Depends on: `include/req_meta.h`, `src/page_view_internal.h`
- `node_next` (function) `src/pv_container.c:15` `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` -- pv_container — author flex/grid containers as structure: the builder helpers, the container registry and the per-run...
- `is_block_tag` (function) `src/pv_container.c:25` `int is_block_tag(lxb_tag_id_t t)`
- `is_block_like` (function) `src/pv_container.c:50` `int is_block_like(lxb_tag_id_t t, css_display display)` -- An element should be treated as block-like (eligible for box registration, hbox, float) when its CSS display...
- `resolves` (function) `src/pv_container.c:79` `* box_tree already resolves (R4/R8) had nothing to place -- every badge/close
 * button/tooltip w...`
- `is_block_like_style` (function) `src/pv_container.c:91` `int is_block_like_style(lxb_tag_id_t t, const css_style *cs)` -- is_block_like with the out-of-flow coercion applied.
- `generates_box` (function) `src/pv_container.c:95` `static int generates_box(lxb_tag_id_t t, css_display display)`
- `generates_box_style` (function) `src/pv_container.c:107` `int generates_box_style(lxb_tag_id_t t, const css_style *cs)` -- Form controls (input/select/textarea/button) are inline-block by default but can carry author CSS like...
- `causes_block_break` (function) `src/pv_container.c:114` `int causes_block_break(lxb_tag_id_t t, css_display display)` -- Returns 1 when the element should cause a block break (start a new line). display:inline-block and display:inline do...
- `pre_ancestor` (function) `src/pv_container.c:127` `int pre_ancestor(const lxb_dom_node_t *n)` -- True when an ancestor element of `n` (inclusive) is one whose UA style is * `white-space: pre` (HTML Rendering...
- `text_node_is_blank` (function) `src/pv_container.c:138` `int text_node_is_blank(const lxb_dom_node_t *c)`
- `ua_tag_of` (function) `src/pv_container.c:159` `bx_ua_tag ua_tag_of(lxb_tag_id_t t)` -- User-agent box identity of a block-level element, from its lexbor tag id.
- `heading_level` (function) `src/pv_container.c:181` `int heading_level(lxb_tag_id_t t)`
- `is_skipped_tag` (function) `src/pv_container.c:193` `static int is_skipped_tag(lxb_tag_id_t t)`
- `node_tag` (function) `src/pv_container.c:214` `lxb_tag_id_t node_tag(const lxb_dom_node_t *n)`
- `content` (function) `src/pv_container.c:219` `* a <noscript> ancestor also suppresses content (the script would run, so the * fallback is hidden);`
- `in_skipped_subtree` (function) `src/pv_container.c:222` `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                     ...` -- Nonzero if any ancestor up to base is a non-rendered container.
- `color_attr` (function) `src/pv_container.c:241` `static int color_attr(lxb_dom_element_t *el, const char *name, size_t name_len)` -- A color-valued legacy attribute (e.g. <font color>, bgcolor) as a packed 0xRRGGBB, or -1.
- `font_color_attr` (function) `src/pv_container.c:258` `int font_color_attr(lxb_dom_element_t *el)`
- `item_space_before` (function) `src/pv_container.c:261` `static int item_space_before(const lxb_dom_node_t *item)`
- `item_ordinal` (function) `src/pv_container.c:276` `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item)` -- Ordinal for a run of container `cid` whose direct-child item is `item` (NULL = * anonymous: every such run is its...
- `it` (function) `src/pv_container.c:299` `* it (they inherit in CSS). list_style drives the <li> marker (structural);`
- `pv_content_hidden` (function) `src/pv_container.c:303` `int pv_content_hidden(int box_hidden, int run_visibility)` -- The author text-presentation extensions struct (pv_text_ext) is public now (include/page_view.h): each field...
- `pv_text_ext_reset` (function) `src/pv_container.c:309` `void pv_text_ext_reset(pv_text_ext *e)`
- `pv_text_ext_merge` (function) `src/pv_container.c:341` `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs)` -- Merges one ancestor's resolved css_style into ext, nearest ancestor first (a field * already set is not overwritten...
- `css_has_hbox` (function) `src/pv_container.c:416` `int css_has_hbox(const css_style *cs)` -- True if the resolved style declares any HORIZONTAL box property, in either half of the <length-percentage>: `width...
- `pv_mauto_of` (function) `src/pv_container.c:430` `int pv_mauto_of(const css_style *cs)` -- Pre-resolves the horizontal box (px) into a run's wire fields: l/r insets = padding + non-auto margin of each side...
- `is_table_box` (function) `src/pv_container.c:437` `static int is_table_box(const css_style *cs)`
- `css_hbox_resolve` (function) `src/pv_container.c:441` `void css_hbox_resolve(const css_style *cs, pv_box_info *out)`
- `css_has_position` (function) `src/pv_container.c:507` `static int css_has_position(const css_style *cs)` -- A real (non-static) position makes a block box-carrying too, so its position/insets/ * z-index ride the box-def tree...
- `border_side_cleared` (function) `src/pv_container.c:514` `static int border_side_cleared(int width, int style)` -- A side whose border the author zeroed (`border:0`, `border-width:0`) or switched off * (`border:none`); an unset...
- `pv_control_frame_cleared` (function) `src/pv_container.c:520` `int pv_control_frame_cleared(const css_style *cs)` -- The author cleared the control's frame on all four sides (pure): Firefox then paints * no native field chrome at all.
- `ua_field_background` (function) `src/pv_container.c:532` `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color)` -- A text field whose author frame replaces the native chrome (frame cleared, a border or a radius: the painter then...
- `css_moves` (function) `src/pv_container.c:539` `static int css_moves(const css_style *cs)`
- `css_has_boxdeco` (function) `src/pv_container.c:543` `int css_has_boxdeco(const css_style *cs)`
- `cont_def_reset` (function) `src/pv_container.c:677` `static void cont_def_reset(pv_cont_def *d)` -- clip:rect(...) (2026-07-30): a positioned box with a clip rect needs the box def so paint_positioned_one can apply...
- `cont_reg_init` (function) `src/pv_container.c:697` `int cont_reg_init(pv_container_reg *reg, size_t cap)` -- Allocates a registry of `cap` slots.
- `cont_reg_free` (function) `src/pv_container.c:710` `void cont_reg_free(pv_container_reg *reg)`
- `container_id` (function) `src/pv_container.c:716` `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node)` -- free(reg->node); free(reg->def); reg->node = NULL; reg->def = NULL; return -1; } reg->cap = cap; return 0; } void...
- `annotate_flow_run` (function) `src/pv_container.c:805` `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items,
                 ...` -- Stamps the last run with its element's layout annotation: container membership and item slot, flex/grid item...
- `after_pending_emit` (function) `src/pv_container.c:834` `pv_status after_pending_emit(pv_view *v, pv_container_reg *reg, pv_item_track *items,
           ...`
- `trying` (function) `src/pv_container.c:862` `* a real page passes without trying (slashdot's front page saturates it), and past
 * it box_reg_...`
- `box_reg_find` (function) `src/pv_container.c:892` `int box_reg_find(const pv_box_reg *r, const lxb_dom_node_t *key)` -- V-002: realloc leaves the new tail uninitialised, and a pv_box_def read before boxdef_from_style fills it would make...
- `box_reg_has` (function) `src/pv_container.c:900` `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node)`
- `box_reg_free` (function) `src/pv_container.c:904` `void box_reg_free(pv_box_reg *r)`
- `border_side_off` (function) `src/pv_container.c:911` `static int border_side_off(int style)`
- `boxdef_from_style` (function) `src/pv_container.c:918` `void boxdef_from_style(pv_box_def *d, const css_style *cs)` -- Fills *d (decoration + hbox + bg; parent_id defaults to -1) from a resolved style.
- `here` (function) `src/pv_container.c:1033` `* always 0 here (the engine sizes boxes by their content). An intrinsic * keyword on the block axis (CSS Sizing 3...`
- `glyphs` (function) `src/pv_container.c:1095` `* glyphs (the runs carry it as their fill source);`
- `box_reg_id` (function) `src/pv_container.c:1167` `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
                  ...` -- Registers (or finds) the box for `node`. font_px is the element's COMPUTED font-size, needed because the user-agent...
- `motion_add` (function) `src/pv_container.c:1215` `static int motion_add(cmo_table *t, int32_t key, const css_style *cs, const css_sheet *sheet)` -- r->def[id].content_str[0] = '\0'; r->def[id].content_before_str[0] = '\0'; r->def[id].content_after_str[0] = '\0'...
- `pseudo_box_reg` (function) `src/pv_container.c:1226` `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,
                          ...`
- `pv_motion_elements` (function) `src/pv_container.c:1251` `void pv_motion_elements(pv_view *v, const pv_style_cache *cache, const pv_node_map *ids, const cs...` -- boxdef_from_style(&r->def[id], ps); r->def[id].parent_id = parent; r->def[id].ua_tag = (int)BX_UA_NONE...
- `pseudo_inline_reg` (function) `src/pv_container.c:1260` `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,
                      c...`
- `pseudo_generates_box` (function) `src/pv_container.c:1271` `int pseudo_generates_box(const css_style *ps)` -- True iff a generated box paints or sizes something of its own: the same gate as any element's box, plus a declared...
- `opens_window` (function) `src/pv_container.c:1285` `static int opens_window(const lxb_dom_node_t *a)` -- Only a box that is not plain inline-level: an inline generated box (the `[`/`]` round every Wikipedia reference) is...
- `own_policy` (function) `src/pv_container.c:1297` `static int own_policy(const lxb_dom_node_t *a)` -- /* HTML 7.3.1.7: a target other than the current window or its ancestors asks for another window. static int...
- `picture_policy` (function) `src/pv_container.c:1313` `static void picture_policy(pv_view *v, dom_node_id id, int rp)` -- size_t n = 0; const char *p = (const char *)lxb_dom_element_get_attribute(el, (const lxb_char_t *)"rel", 3, &n)...
- `pv_link_table` (function) `src/pv_container.c:1322` `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *...`
- `pv_lift_style` (function) `src/pv_container.c:1353` `char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen)`
- `pv_keep_data` (function) `src/pv_container.c:1357` `void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d)`

## src/pv_counters.c
Depends on: `src/page_view_internal.h`
- `pv_cnt_attr` (function) `src/pv_counters.c:8` `static const char *pv_cnt_attr(void *ctx, const char *name)`
- `pv_cnt_resolve_field` (function) `src/pv_counters.c:21` `static void pv_cnt_resolve_field(cnt_state *st, lxb_dom_element_t *el, char *field)` -- static const char *pv_cnt_attr(void *ctx, const char *name) { pv_cnt_attr_ctx *c = (pv_cnt_attr_ctx *)ctx; size_t vl...
- `pv_cnt_enter` (function) `src/pv_counters.c:52` `static int pv_cnt_enter(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,
    ...` -- Element entry: its own counter operations, then its ::before's, then the resolution of the generated text.
- `pv_cnt_exit` (function) `src/pv_counters.c:87` `static void pv_cnt_exit(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,
    ...` -- css_style *w = (css_style *)cached_element_style_ref(el, sheet, cache); if (!cnt_is_marker(w->content_before_str) &&...
- `pv_counters_pass` (function) `src/pv_counters.c:104` `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache)`

## src/pv_generated.c
Depends on: `src/page_view_internal.h`
- `float_line_flag` (function) `src/pv_generated.c:22` `void float_line_flag(oof_line *o, pv_view *v)`
- `float_line_step` (function) `src/pv_generated.c:27` `void float_line_step(oof_line *o, pv_view *v, const lxb_dom_node_t *n, const css_sheet *sheet,
  ...`
- `blank` (function) `src/pv_generated.c:56` `static int blank(const char *s)`
- `inside` (function) `src/pv_generated.c:61` `static int inside(const lxb_dom_node_t *n, const lxb_dom_node_t *anc)`
- `takes_no_space` (function) `src/pv_generated.c:68` `static int takes_no_space(const css_style *ps)` -- } static int blank(const char *s) { while (*s == ' ' || *s == '\t' || *s == '\n' || *s == '\r' || *s == '\f') ++s...
- `emit` (function) `src/pv_generated.c:77` `static pv_status emit(pv_gen *g, lxb_dom_node_t *host, int which)`
- `pv_gen_enter` (function) `src/pv_generated.c:176` `pv_status pv_gen_enter(pv_gen *g, lxb_dom_node_t *host)`
- `pv_gen_leave` (function) `src/pv_generated.c:202` `pv_status pv_gen_leave(pv_gen *g, const lxb_dom_node_t *next, const lxb_dom_node_t *within)`


Next: [API_p27.md](API_p27.md)
