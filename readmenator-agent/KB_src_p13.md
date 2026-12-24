# Subsystem: src (page 13 of 19)
Previous: [KB_src_p12.md](KB_src_p12.md)

## src/page_view.c
- Doc: round_font: Rounds a font-size share (CSS_FONT_ONE units) to int, clamped to the same window one...
- Layer: presentation
- Language: c
- Symbols:
  - `round_font` (function, line 34) `int round_font(double units)`
  - `cp1252_to_ucs` (function, line 53) `static unsigned int cp1252_to_ucs(unsigned char c)`
  - `utf8_encode` (function, line 67) `static size_t utf8_encode(unsigned int cp, char *out)`
  - `utf8_sanitized_dup` (function, line 80) `static char *utf8_sanitized_dup(const char *s)`
  - `dup_n` (function, line 114) `char *dup_n(const char *s, size_t n)`
  - `run_init_common` (function, line 128) `static void run_init_common(pv_run *r)`
  - `pv_ptrmap_slot` (function, line 261) `static size_t pv_ptrmap_slot(const pv_ptrmap *m, const void *k)`
  - `pv_ptrmap_get` (function, line 271) `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out)`
  - `pv_ptrmap_put` (function, line 279) `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v)`
  - `pv_ptrmap_free` (function, line 301) `void pv_ptrmap_free(pv_ptrmap *m)`
  - `pv_node_map_init` (function, line 307) `static int pv_node_map_init(pv_node_map *m)`
  - `pv_node_map_free` (function, line 317) `void pv_node_map_free(pv_node_map *m)`
  - `pv_node_map_build` (function, line 369) `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root,
                             co...`
  - `pv_new` (function, line 380) `pv_view *pv_new(void)`
  - `pv_append` (function, line 384) `pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break,
                    c...`
  - `pv_append_image` (function, line 420) `pv_status pv_append_image(pv_view *v, int heading, int block_break,
                          con...`
  - `pv_append_input` (function, line 450) `pv_status pv_append_input(pv_view *v, int heading, int block_break,
                          pv_...`
  - `pv_append_video` (function, line 490) `pv_status pv_append_video(pv_view *v, int heading, int block_break,
                          con...`
  - `pv_append_svg` (function, line 526) `pv_status pv_append_svg(pv_view *v, int heading, int block_break,
                        const c...`
  - `pv_set_emphasis` (function, line 555) `void pv_set_emphasis(pv_view *v, int bold, int italic)`
  - `pv_set_indent` (function, line 562) `void pv_set_indent(pv_view *v, int indent)`
  - `pv_set_color` (function, line 567) `void pv_set_color(pv_view *v, int fg_rgb)`
  - `pv_set_bgcolor` (function, line 572) `void pv_set_bgcolor(pv_view *v, int bg_rgb)`
  - `pv_set_text_style` (function, line 577) `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs,
                ...`
  - `pv_set_grad_text` (function, line 588) `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4)`
  - `pv_settle_weights` (function, line 596) `void pv_settle_weights(pv_view *v)`
  - `pv_set_text_ext` (function, line 606) `void pv_set_text_ext(pv_view *v, const pv_text_ext *e)`
  - `ignored` (function, line 652) `* source is ignored (fail-visible: never invisible text from half a
     * pattern). A real text-...`
  - `pv_set_container` (function, line 667) `void pv_set_container(pv_view *v, int cont_id, int cont_display,
                      int cont_g...`
  - `pv_set_row_span` (function, line 682) `void pv_set_row_span(pv_view *v, int row_span)`
  - `pv_set_grid_area` (function, line 686) `void pv_set_grid_area(pv_view *v, int row_start, int col_start)`
  - `pv_set_grid` (function, line 693) `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span)`
  - `pv_set_grid_rows` (function, line 703) `void pv_set_grid_rows(pv_view *v, int grid_rows)`
  - `pv_set_cont_box` (function, line 707) `void pv_set_cont_box(pv_view *v, int cont_box_id)`
  - `pv_set_flex` (function, line 711) `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis,
                 int...`
  - `pv_set_flex_mauto` (function, line 723) `void pv_set_flex_mauto(pv_view *v, int mauto)`
  - `pv_set_cont_item` (function, line 729) `void pv_set_cont_item(pv_view *v, int cont_item)`
  - `pv_set_float_w` (function, line 734) `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box,
                    ...`
  - `pv_set_float` (function, line 745) `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear,
                int ...`
  - `pv_set_box` (function, line 767) `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w,
                int box_center, int ...`
  - `pv_set_box_pct` (function, line 779) `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct,
                    ...`
  - `pv_set_box_maxw` (function, line 790) `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct)`
  - `pv_set_ua_tag` (function, line 797) `void pv_set_ua_tag(pv_view *v, int ua_tag)`
  - `pv_set_node_id` (function, line 803) `void pv_set_node_id(pv_view *v, dom_node_id node_id)`
  - `pv_set_block_id` (function, line 808) `void pv_set_block_id(pv_view *v, int block_id)`
  - `pv_set_own_box` (function, line 813) `void pv_set_own_box(pv_view *v, int box_id)`
  - `pv_set_replaced_valign` (function, line 818) `void pv_set_replaced_valign(pv_view *v, const css_style *cs)`
  - `pv_set_oof` (function, line 827) `void pv_set_oof(pv_view *v, int oof)`
  - `pv_set_justify_self` (function, line 832) `void pv_set_justify_self(pv_view *v, int justify_self)`
  - `pv_set_block_node` (function, line 837) `void pv_set_block_node(pv_view *v, dom_node_id id)`
  - `pv_set_br_line` (function, line 842) `void pv_set_br_line(pv_view *v, int br_line)`
  - `pv_set_input_checked` (function, line 847) `void pv_set_input_checked(pv_view *v, int checked)`
  - `pv_set_input_extent` (function, line 852) `void pv_set_input_extent(pv_view *v, int cols, int rows)`
  - `pv_set_input_placeholder` (function, line 859) `void pv_set_input_placeholder(pv_view *v, int ph_color)`
  - `pv_svg_append_root_attrs` (function, line 864) `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs,
               ...`
  - `pv_placeholder_color` (function, line 893) `int pv_placeholder_color(const css_style *ph)`
  - `pv_set_input_select_opts` (function, line 901) `void pv_set_input_select_opts(pv_view *v, const char *select_opts)`
  - `pv_add_cont_def` (function, line 909) `pv_status pv_add_cont_def(pv_view *v, const pv_cont_def *d)`
  - `pv_cont_count` (function, line 922) `size_t pv_cont_count(const pv_view *v)`
  - `pv_cont_at` (function, line 926) `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i)`
  - `pv_add_box_def` (function, line 931) `pv_status pv_add_box_def(pv_view *v, const pv_box_def *d)`
  - `pv_free` (function, line 944) `void pv_free(pv_view *v)`
  - `pv_count` (function, line 966) `size_t pv_count(const pv_view *v)`
  - `pv_at` (function, line 970) `const pv_run *pv_at(const pv_view *v, size_t i)`
  - `pv_box_count` (function, line 975) `size_t pv_box_count(const pv_view *v)`
  - `pv_box_at` (function, line 979) `const pv_box_def *pv_box_at(const pv_view *v, size_t i)`
  - `li_ordinal` (function, line 989) `static int li_ordinal(const lxb_dom_node_t *li)`
  - `roman_marker` (function, line 1015) `static void roman_marker(int n, int upper, char *out, size_t cap)`
  - `list_marker` (function, line 1040) `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style,
                        c...`
  - `node_table_role` (function, line 1069) `bx_table_role node_table_role(const lxb_dom_node_t *n, const pv_flow_reg *fr)`
  - `parent_is_table_internal` (function, line 1130) `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr)`
  - `cell_has_nested_table` (function, line 1162) `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr)`
  - `next_skip` (function, line 1176) `static lxb_dom_node_t *next_skip(lxb_dom_node_t *n, const lxb_dom_node_t *root)`
  - `cell_span_attr` (function, line 1186) `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, int max)`
  - `table_next_row` (function, line 1198) `static const lxb_dom_node_t *table_next_row(const lxb_dom_node_t *table,
                        ...`
  - `table_is_its_row` (function, line 1213) `static int table_is_its_row(const lxb_dom_node_t *table, const pv_flow_reg *fr)`
  - `spans_whole_group` (function, line 1218) `static int spans_whole_group(const lxb_dom_node_t *cell)`
  - `table_scan` (function, line 1231) `static int table_scan(const lxb_dom_node_t *table, pv_ptrmap *pos, const pv_flow_reg *fr,
       ...`
  - `table_cell_slot` (function, line 1270) `int table_cell_slot(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, pv_...`
  - `cell_kind` (function, line 1301) `static unsigned cell_kind(pv_flow_reg *fr, const lxb_dom_node_t *cell)`
  - `own_cell_align` (function, line 1314) `static int own_cell_align(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)`
  - `cell_content_align` (function, line 1330) `int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache)`
  - `cell_is_walked` (function, line 1346) `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr)`
  - `cell_is_grid_item` (function, line 1350) `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base,
                   ...`
  - `in_collected_cell` (function, line 1360) `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                      ...`
  - `table_columns` (function, line 1374) `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr)`
  - `style_single_text` (function, line 1385) `static const char *style_single_text(const lxb_dom_node_t *n, size_t *len)`
  - `append_style_text` (function, line 1399) `static int append_style_text(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)`
  - `style_media` (function, line 1422) `static const char *style_media(const lxb_dom_node_t *n, size_t *len)`
  - `append_style_sheet` (function, line 1430) `static int append_style_sheet(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)`
  - `collect_style_text` (function, line 1469) `static char *collect_style_text(lxb_dom_node_t *root, size_t *outlen)`
  - `hides_itself` (function, line 1521) `static int hides_itself(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *style_ca...`
  - `in_hidden_subtree` (function, line 1545) `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                      ...`
  - `in_boilerplate_subtree` (function, line 1575) `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)`
  - `in_closed_details_subtree` (function, line 1590) `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)`
  - `pv_build` (function, line 1610) `pv_status pv_build(const hp_document *doc, pv_view **out)`
  - `pv_build_ex` (function, line 1614) `pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out)`
  - `pv_build_full` (function, line 1618) `pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader,
                     ...`
  - `annotate_replaced_run` (function, line 1640) `void annotate_replaced_run(pv_view *v, pv_container_reg *reg,
                                  p...`
  - `tree_has_q` (function, line 1715) `static int tree_has_q(const lxb_dom_node_t *root)`
  - `pv_root_insets` (function, line 1743) `void pv_root_insets(const css_style *body, int out[4])`
  - `adopted_tail` (function, line 1755) `static const char *adopted_tail(const char *ext, size_t len, size_t *head_len, size_t *tail_len)`
  - `append_after` (function, line 1770) `static void append_after(char **text, size_t *len, const char *tail, size_t tl)`
  - `lift_data` (function, line 1784) `static char *lift_data(dr_table *refs, char *text, size_t *len)`
  - `collect_page_css` (function, line 1794) `char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css,
            ...`
  - `pv_build_styled` (function, line 1828) `pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,
                   ...`
  - `bg_from_inline` (function, line 1838) `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block,
                        ...`
  - `pv_build_cached` (function, line 1849) `pv_status pv_build_cached(const hp_document *doc, int js_enabled, int reader,
                   ...`
  - `pv_build_cq` (function, line 1856) `pv_status pv_build_cq(const hp_document *doc, int js_enabled, int reader,
                      i...`
  - `append_hidden_controls` (function, line 1866) `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet,
      ...`
  - `pv_css_drops` (function, line 1896) `pv_status pv_css_drops(const hp_document *doc, int prefers_dark,
                       const cha...`
  - `pv_computed_new` (function, line 1926) `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css,
  ...`
  - `pv_computed_new_cached` (function, line 1931) `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark,
                   ...`
  - `inherit_text` (function, line 1950) `static void inherit_text(css_style *st, const css_style *up)`
  - `computed_cache` (function, line 1965) `static pv_style_cache *computed_cache(pv_computed *pc)`
  - `pv_computed_stamp` (function, line 1975) `void pv_computed_stamp(pv_computed *pc, uint64_t stamp)`
  - `pv_computed_get` (function, line 1981) `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st,
                    do...`
  - `pv_computed_var` (function, line 2013) `int pv_computed_var(pv_computed *pc, const void *native_el, const char *name, char *out, size_t cap)`
  - `pv_computed_pseudo` (function, line 2026) `int pv_computed_pseudo(pv_computed *pc, const void *native_el, int which, css_style *st, double *...`
  - `pv_computed_free` (function, line 2043) `void pv_computed_free(pv_computed *pc)`
  - `positions` (function, line 103) `* positions (cp == 0) keep the legacy '?' fallback. */ unsigned int cp = cp1252_to_ucs(c);`
  - `_POSIX_C_SOURCE` (macro, line 7) `#define _POSIX_C_SOURCE`
- Depends on: `include/css_import.h`, `include/flat_tree.h`, `include/style_set.h`, `include/webfont.h`, `src/page_view_internal.h`

## src/page_view_internal.h
- Doc: pv_ptrmap: A small open-addressed map pointer -> int: the per-element verdict on a generated box...
- Layer: presentation
- Language: h
- Symbols:
  - `pv_ptrmap` (struct, line 77)
  - `pv_node_map` (struct, line 85)
  - `pv_cont_info` (struct, line 125)
  - `pv_item_track` (struct, line 208)
  - `pv_box_info` (struct, line 222)
  - `pv_container_reg` (struct, line 239)
  - `pv_after_pending` (struct, line 258)
  - `oof_line` (struct, line 276)
  - `pv_box_reg` (struct, line 281)
  - `pv_var_node` (struct, line 307)
  - `pv_style_cache` (struct, line 337)
  - `pv_flow_reg` (struct, line 426)
  - `pv_root_els` (struct, line 438)
  - `form_rec` (struct, line 447)
  - `form_table` (struct, line 453)
  - `pv_flow_reg` (struct, line 464)
  - `pv_computed` (struct, line 499)
  - `pv_gen` (struct, line 673)
  - `pv_def_h` (struct, line 316)
  - `pv_cnt_attr_ctx` (struct, line 492)
  - `pv_clear_gap` (struct, line 602)
  - `pv_slot` (struct, line 840)
  - `cols` (type_alias, line 125) `typedef struct pv_cont_info { int id, display, gap, justify, cols;`
  - `mb` (type_alias, line 222) `typedef struct pv_box_info { int l, r, w, center, mt, mb;`
  - `pending` (type_alias, line 276) `typedef struct oof_line { int in, pending;`
  - `chain` (type_alias, line 307) `typedef struct pv_var_node { cvr_chain chain;`
  - `ignored` (function, line 94) `* color and is ignored (fail closed). */ #define PV_COLOR_TOKEN_MAX 64u /* --- author flex/grid container layout...`
  - `address` (function, line 115) `* registry accepts must be one the solver can address (include/box_tree.h). */ _Static_assert(PV_MAX_BOXES <=...`
  - `child` (function, line 123) `* child (NULL = anonymous item: text directly inside the container);`
  - `id` (function, line 147) `* group id (-1 = the nearest IS the outermost: single-level float, the * painter's old path);`
  - `them` (function, line 212) `* them (PV_BR_ATOM_SPACE);`
  - `it` (function, line 325) `* that stretch to it (Flexbox 9.8 rule 1);`
  - `round_font` (function, line 512) `int round_font(double units);`
  - `dup_n` (function, line 513) `char *dup_n(const char *s, size_t n);`
  - `pv_ptrmap_get` (function, line 514) `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out);`
  - `pv_ptrmap_put` (function, line 515) `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v);`
  - `pv_ptrmap_free` (function, line 516) `void pv_ptrmap_free(pv_ptrmap *m);`
  - `pv_node_map_free` (function, line 517) `void pv_node_map_free(pv_node_map *m);`
  - `pv_clear_pass` (function, line 520) `int pv_clear_pass(pv_view *v, const pv_node_map *map);`
  - `pv_node_map_build` (function, line 521) `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root, const pv_node_ids *ids);`
  - `pv_new` (function, line 523) `pv_view *pv_new(void);`
  - `pv_set_emphasis` (function, line 537) `void pv_set_emphasis(pv_view *v, int bold, int italic);`
  - `pv_set_indent` (function, line 538) `void pv_set_indent(pv_view *v, int indent);`
  - `pv_set_color` (function, line 539) `void pv_set_color(pv_view *v, int fg_rgb);`
  - `pv_set_bgcolor` (function, line 540) `void pv_set_bgcolor(pv_view *v, int bg_rgb);`
  - `pv_set_text_style` (function, line 541) `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);`
  - `pv_set_text_ext` (function, line 543) `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);`
  - `pv_settle_weights` (function, line 545) `void pv_settle_weights(pv_view *v);`
  - `pv_set_container` (function, line 546) `void pv_set_container(pv_view *v, int cont_id, int cont_display, int cont_gap, int cont_justify, int cont_cols, int...`
  - `pv_set_row_span` (function, line 549) `void pv_set_row_span(pv_view *v, int row_span);`
  - `pv_set_grid_area` (function, line 550) `void pv_set_grid_area(pv_view *v, int row_start, int col_start);`
  - `pv_set_grid` (function, line 551) `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);`
  - `pv_set_grid_rows` (function, line 552) `void pv_set_grid_rows(pv_view *v, int grid_rows);`
  - `pv_set_cont_box` (function, line 553) `void pv_set_cont_box(pv_view *v, int cont_box_id);`
  - `pv_set_flex` (function, line 554) `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...`
  - `pv_set_flex_mauto` (function, line 556) `void pv_set_flex_mauto(pv_view *v, int mauto);`
  - `pv_set_cont_item` (function, line 557) `void pv_set_cont_item(pv_view *v, int cont_item);`
  - `pv_set_float_w` (function, line 558) `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...`
  - `pv_set_float` (function, line 560) `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...`
  - `pv_set_box` (function, line 565) `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);`
  - `pv_set_box_pct` (function, line 567) `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);`
  - `pv_set_box_maxw` (function, line 569) `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);`
  - `pv_set_ua_tag` (function, line 570) `void pv_set_ua_tag(pv_view *v, int ua_tag);`
  - `pv_set_node_id` (function, line 571) `void pv_set_node_id(pv_view *v, dom_node_id node_id);`
  - `pv_set_block_id` (function, line 572) `void pv_set_block_id(pv_view *v, int block_id);`
  - `pv_set_own_box` (function, line 573) `void pv_set_own_box(pv_view *v, int box_id);`
  - `pv_set_oof` (function, line 574) `void pv_set_oof(pv_view *v, int oof);`
  - `pv_set_replaced_valign` (function, line 576) `void pv_set_replaced_valign(pv_view *v, const css_style *cs);`
  - `pv_set_justify_self` (function, line 577) `void pv_set_justify_self(pv_view *v, int justify_self);`
  - `pv_set_block_node` (function, line 578) `void pv_set_block_node(pv_view *v, dom_node_id id);`
  - `pv_set_br_line` (function, line 579) `void pv_set_br_line(pv_view *v, int br_line);`
  - `pv_set_input_checked` (function, line 580) `void pv_set_input_checked(pv_view *v, int checked);`
  - `pv_set_input_placeholder` (function, line 581) `void pv_set_input_placeholder(pv_view *v, int ph_color);`
  - `pv_svg_append_root_attrs` (function, line 582) `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);`
  - `pv_placeholder_color` (function, line 584) `int pv_placeholder_color(const css_style *ph);`
  - `pv_set_input_select_opts` (function, line 585) `void pv_set_input_select_opts(pv_view *v, const char *select_opts);`
  - `pv_free` (function, line 588) `void pv_free(pv_view *v);`
  - `node_next` (function, line 589) `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root);`
  - `pv_motion_elements` (function, line 591) `void pv_motion_elements(pv_view *v, const pv_style_cache *cache, const pv_node_map *ids, const css_sheet *sheet);`
  - `pv_link_table` (function, line 592) `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *ids);`
  - `is_block_tag` (function, line 593) `int is_block_tag(lxb_tag_id_t t);`
  - `is_block_like` (function, line 594) `int is_block_like(lxb_tag_id_t t, css_display display);`
  - `is_out_of_flow` (function, line 595) `int is_out_of_flow(const css_style *cs);`
  - `gap_clear_of` (function, line 598) `int gap_clear_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_clear_gap_leave` (function, line 608) `void pv_clear_gap_leave(pv_clear_gap *g, pv_view *v, const lxb_dom_node_t *n);`
  - `pv_clear_gap_enter` (function, line 610) `void pv_clear_gap_enter(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *n, int clear);`
  - `is_block_like_style` (function, line 611) `int is_block_like_style(lxb_tag_id_t t, const css_style *cs);`
  - `generates_box_style` (function, line 612) `int generates_box_style(lxb_tag_id_t t, const css_style *cs);`
  - `is_mono_tag` (function, line 613) `int is_mono_tag(lxb_tag_id_t t);`
  - `causes_block_break` (function, line 614) `int causes_block_break(lxb_tag_id_t t, css_display display);`
  - `pre_ancestor` (function, line 615) `int pre_ancestor(const lxb_dom_node_t *n);`
  - `text_node_is_blank` (function, line 616) `int text_node_is_blank(const lxb_dom_node_t *c);`
  - `heading_level` (function, line 618) `int heading_level(lxb_tag_id_t t);`
  - `node_tag` (function, line 619) `lxb_tag_id_t node_tag(const lxb_dom_node_t *n);`
  - `in_skipped_subtree` (function, line 620) `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, int js_enabled);`
  - `font_color_attr` (function, line 622) `int font_color_attr(lxb_dom_element_t *el);`
  - `item_ordinal` (function, line 623) `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item);`
  - `pv_text_ext_reset` (function, line 624) `void pv_text_ext_reset(pv_text_ext *e);`
  - `pv_text_ext_merge` (function, line 625) `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs);`
  - `css_has_hbox` (function, line 626) `int css_has_hbox(const css_style *cs);`
  - `pv_mauto_of` (function, line 627) `int pv_mauto_of(const css_style *cs);`
  - `css_hbox_resolve` (function, line 628) `void css_hbox_resolve(const css_style *cs, pv_box_info *out);`
  - `pv_control_frame_cleared` (function, line 629) `int pv_control_frame_cleared(const css_style *cs);`
  - `boxdef_from_style` (function, line 630) `void boxdef_from_style(pv_box_def *d, const css_style *cs);`
  - `ua_field_background` (function, line 631) `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color);`
  - `css_has_boxdeco` (function, line 632) `int css_has_boxdeco(const css_style *cs);`
  - `cont_reg_init` (function, line 633) `int cont_reg_init(pv_container_reg *reg, size_t cap);`
  - `cont_reg_free` (function, line 634) `void cont_reg_free(pv_container_reg *reg);`
  - `container_id` (function, line 635) `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node);`
  - `link_cont_chain` (function, line 636) `void link_cont_chain(pv_container_reg *reg, pv_item_track *tr, const pv_cont_info *cont);`
  - `link_table_cont` (function, line 638) `void link_table_cont(pv_container_reg *reg, pv_item_track *tr, int cid, const pv_cont_info *cont);`
  - `annotate_flow_run` (function, line 640) `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const pv_cont_info *cont, const...`
  - `box_reg_has` (function, line 646) `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node);`
  - `box_reg_free` (function, line 647) `void box_reg_free(pv_box_reg *r);`
  - `box_reg_find` (function, line 648) `int box_reg_find(const pv_box_reg *r, const lxb_dom_node_t *node);`
  - `box_reg_id` (function, line 649) `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px);`
  - `pseudo_box_reg` (function, line 651) `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double font_px);`
  - `pseudo_inline_reg` (function, line 654) `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double...`
  - `pseudo_generates_box` (function, line 656) `int pseudo_generates_box(const css_style *ps);`
  - `pseudo_is_oof` (function, line 657) `int pseudo_is_oof(const css_style *ps);`
  - `pseudo_inline_box` (function, line 658) `int pseudo_inline_box(const css_style *ps);`
  - `pseudo_text_ext` (function, line 662) `void pseudo_text_ext(pv_text_ext *e, const css_style *ps);`
  - `pseudo_text_style` (function, line 663) `void pseudo_text_style(const css_style *ps, int ctx_color, int ctx_bold, int ctx_italic, int *color, int *bold, int...`
  - `pseudo_is_block` (function, line 665) `int pseudo_is_block(const css_style *ps);`
  - `pseudo_key` (function, line 666) `const void *pseudo_key(const lxb_dom_node_t *el, int which);`
  - `clears_floats` (function, line 667) `int clears_floats(const css_style *cs);`
  - `oof_line_step` (function, line 669) `int oof_line_step(oof_line *o, int oof, int *pending_break, const lxb_dom_node_t **prev_block);`
  - `within` (function, line 694) `* within (NULL = anywhere), emits the ::after nobody else did. */ pv_status pv_gen_leave(pv_gen *g, const...`
  - `pv_style_cache_init` (function, line 696) `int pv_style_cache_init(pv_style_cache *c);`
  - `pv_style_cache_free` (function, line 697) `void pv_style_cache_free(pv_style_cache *c);`
  - `pv_style_cache_reserve` (function, line 698) `void pv_style_cache_reserve(pv_style_cache *c, size_t n);`
  - `pv_scheme_init` (function, line 712) `void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark);`
  - `pv_cached_font_px` (function, line 716) `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node);`
  - `pv_cached_line_scale` (function, line 717) `int pv_cached_line_scale(const pv_style_cache *cache, const lxb_dom_node_t *node);`
  - `pv_set_strut` (function, line 719) `void pv_set_strut(pv_view *v, const lxb_dom_node_t *text, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_parent_element` (function, line 720) `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el);`
  - `pv_table_spacing` (function, line 721) `int pv_table_spacing(const css_style *cs);`
  - `cached_element_style_ref` (function, line 722) `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_inherited_color` (function, line 724) `int pv_inherited_color(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `svg_css_paint_attrs` (function, line 728) `void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, char *out, size_t cap);`
  - `inherited_text_color` (function, line 730) `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);`
  - `is_inline_container_style` (function, line 732) `int is_inline_container_style(const css_style *cs);`
  - `pv_generates_items` (function, line 733) `int pv_generates_items(const css_style *cs);`
  - `parent_is_author_container` (function, line 734) `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);`
  - `box_reg_id_ex` (function, line 736) `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px, const css_sheet...`
  - `subtree_is_oof` (function, line 740) `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `apply_css_replaced_size` (function, line 742) `void apply_css_replaced_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih);`
  - `css_replaced_h_fixed` (function, line 744) `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `nearest_ancestor_content_width` (function, line 746) `int nearest_ancestor_content_width(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...`
  - `nearest_ancestor_definite_height` (function, line 751) `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...`
  - `parse_pct_attr` (function, line 754) `int parse_pct_attr(const lxb_char_t *s, size_t len);`
  - `css_to_fx_justify` (function, line 755) `int css_to_fx_justify(css_justify j);`
  - `mono_generic_size` (function, line 756) `void mono_generic_size(const pv_text_ext *ext, int *font_scale);`
  - `flex_column_flows_as_block` (function, line 757) `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache...`
  - `col_free_share` (function, line 759) `int col_free_share(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache, int...`
  - `is_layout_item` (function, line 761) `int is_layout_item(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `is_layout_container` (function, line 762) `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache);`
  - `css_inline_boxdeco` (function, line 764) `int css_inline_boxdeco(const css_style *cs);`
  - `li_is_list_item` (function, line 765) `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_deep_text_oof_before` (function, line 767) `int pv_deep_text_oof_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_element_has_before` (function, line 769) `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
  - `cap` (function, line 772) `* depth cap (the caller then keeps n's own run). */ int has_flow_content(const lxb_dom_node_t *n, const...`
  - `subtree_has_own_text` (function, line 775) `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...`
  - `media_has_source` (function, line 778) `int media_has_source(const lxb_dom_node_t *n);`
  - `element_is_content_leaf` (function, line 779) `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
  - `resolve_context` (function, line 781) `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, const char **href...`
  - `out` (function, line 794) `* attributes and display:none descendants left out (src/pv_svg_markup.c). NULL past * SV_MAX_INPUT /...`
  - `collapse_ws` (function, line 799) `char *collapse_ws(const char *s, size_t n);`
  - `pv_frame_marked` (function, line 800) `int pv_frame_marked(const lxb_dom_node_t *n);`
  - `parse_dim` (function, line 801) `int parse_dim(const lxb_char_t *s, size_t len);`
  - `srcset_best_url` (function, line 802) `void srcset_best_url(const lxb_char_t *srcset, size_t len, int slot_width, const char **out, size_t *out_len);`
  - `srcset_slot_width` (function, line 805) `int srcset_slot_width(const lxb_char_t *sizes, size_t slen, int viewport_w);`
  - `srcset_first_url` (function, line 807) `void srcset_first_url(const lxb_char_t *srcset, size_t len, const char **out, size_t *out_len);`
  - `find_body` (function, line 809) `lxb_dom_node_t *find_body(lxb_dom_node_t *root);`
  - `root_style_dup` (function, line 811) `char *root_style_dup(const pv_root_els *roots);`
  - `root_els_match` (function, line 812) `int root_els_match(void *ctx, const css_sel *sel);`
  - `collect_root_scope` (function, line 813) `char *collect_root_scope(lxb_dom_node_t *root);`
  - `acquire_page_sheet` (function, line 814) `shc_sheet *acquire_page_sheet(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, int...`
  - `forms_free` (function, line 817) `void forms_free(form_table *ft);`
  - `attr_dup` (function, line 818) `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen);`
  - `forms_add` (function, line 819) `int forms_add(form_table *ft, const lxb_dom_node_t *node);`
  - `form_for` (function, line 820) `int form_for(const form_table *ft, const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
  - `collect_text` (function, line 822) `char *collect_text(const lxb_dom_node_t *el);`
  - `control_lock` (function, line 824) `int control_lock(lxb_dom_element_t *el);`
  - `control_chars` (function, line 825) `int control_chars(lxb_dom_element_t *el, const char *name);`
  - `describe_control` (function, line 826) `int describe_control(lxb_dom_element_t *el, lxb_tag_id_t tag, const lxb_dom_node_t *node, pv_input_type *out_type...`
  - `list_marker` (function, line 830) `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style, char *out, size_t cap);`
  - `nearest_table` (function, line 833) `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);`
  - `nearest_row` (function, line 835) `const lxb_dom_node_t *nearest_row(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);`
  - `parent_is_table_internal` (function, line 837) `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr);`
  - `cell_has_nested_table` (function, line 838) `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr);`
  - `cell_span_attr` (function, line 839) `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, int max);`
  - `table_cell_slot` (function, line 841) `int table_cell_slot(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, pv_slot *out);`
  - `cell_content_align` (function, line 842) `int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache);`
  - `cell_is_walked` (function, line 843) `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr);`
  - `cell_is_grid_item` (function, line 844) `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base, pv_flow_reg *fr);`
  - `in_collected_cell` (function, line 846) `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base, pv_flow_reg *fr);`
  - `table_columns` (function, line 848) `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr);`
  - `in_hidden_subtree` (function, line 849) `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...`
  - `in_boilerplate_subtree` (function, line 852) `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
  - `in_closed_details_subtree` (function, line 853) `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
  - `annotate_replaced_run` (function, line 854) `void annotate_replaced_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, pv_cont_info *cont, const...`
  - `pv_root_insets` (function, line 859) `void pv_root_insets(const css_style *body, int out[4]);`
  - `pv_cached_vars` (function, line 861) `const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n);`
  - `pv_lift_style` (function, line 863) `char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen);`
  - `pv_keep_data` (function, line 865) `void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d);`
  - `collect_page_css` (function, line 866) `char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, size_t *outlen);`
  - `pv_counters_pass` (function, line 868) `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_cached_style` (function, line 874) `css_style *pv_cached_style(pv_style_cache *cache, const lxb_dom_node_t *node);`
  - `pv_col_widths` (function, line 877) `void pv_col_widths(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_collapse_pass` (function, line 879) `void pv_collapse_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);`
  - `bg_from_inline` (function, line 880) `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block, const css_sheet *sheet, pv_style_cache *cache);`
  - `append_hidden_controls` (function, line 882) `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache...`
  - `FREEDOM_PAGE_VIEW_INTERNAL_H` (macro, line 7) `#define FREEDOM_PAGE_VIEW_INTERNAL_H`
  - `PV_MAX_DIM` (macro, line 55) `#define PV_MAX_DIM`
  - `PV_FONT_REL_MIN` (macro, line 60) `#define PV_FONT_REL_MIN`
  - `PV_FONT_REL_MAX` (macro, line 61) `#define PV_FONT_REL_MAX`
  - `PV_FONT_CHAIN_MAX` (macro, line 67) `#define PV_FONT_CHAIN_MAX`
  - `PV_NODE_MAP_INIT_CAP` (macro, line 83) `#define PV_NODE_MAP_INIT_CAP`
  - `PV_COLOR_TOKEN_MAX` (macro, line 95) `#define PV_COLOR_TOKEN_MAX`
  - `PV_MAX_GRID_COLS` (macro, line 103) `#define PV_MAX_GRID_COLS`
  - `PV_MAX_ROW_SPAN` (macro, line 104) `#define PV_MAX_ROW_SPAN`
  - `PV_MAX_BOXES` (macro, line 112) `#define PV_MAX_BOXES`
  - `PV_ATOM_SPACE_MAX` (macro, line 217) `#define PV_ATOM_SPACE_MAX`
  - `PV_STYLE_RETIRE_MAX` (macro, line 335) `#define PV_STYLE_RETIRE_MAX`
  - `PV_CQ_NODES_MAX` (macro, line 384) `#define PV_CQ_NODES_MAX`
  - `PV_STYLE_RESERVE_MAX` (macro, line 388) `#define PV_STYLE_RESERVE_MAX`
  - `PV_ROW_WRAPPERS` (macro, line 419) `#define PV_ROW_WRAPPERS`
  - `PV_MAX_INLINE_ROW_ITEMS` (macro, line 420) `#define PV_MAX_INLINE_ROW_ITEMS`
  - `PV_TEXTLESS_DEPTH_MAX` (macro, line 424) `#define PV_TEXTLESS_DEPTH_MAX`
  - `PV_FRAME_URL_MAX` (macro, line 434) `#define PV_FRAME_URL_MAX`
  - `PV_CELL_NESTED` (macro, line 476) `#define PV_CELL_NESTED`
  - `PV_CELL_RICH` (macro, line 477) `#define PV_CELL_RICH`
  - `PV_MAX_STYLE_BYTES` (macro, line 482) `#define PV_MAX_STYLE_BYTES`
  - `PV_COMPUTED_KEEP` (macro, line 508) `#define PV_COMPUTED_KEEP`
  - `PV_UA_BUTTON_FACE` (macro, line 700) `#define PV_UA_BUTTON_FACE`
  - `PV_UA_BUTTON_EDGE` (macro, line 701) `#define PV_UA_BUTTON_EDGE`
  - `PV_UA_BUTTON_RADIUS` (macro, line 702) `#define PV_UA_BUTTON_RADIUS`
  - `PV_DARK_CANVAS` (macro, line 704) `#define PV_DARK_CANVAS`
  - `PV_DARK_TEXT` (macro, line 705) `#define PV_DARK_TEXT`
  - `PV_DARK_LINK` (macro, line 706) `#define PV_DARK_LINK`
  - `PV_DARK_FACE` (macro, line 707) `#define PV_DARK_FACE`
  - `PV_UA_TEXT_MARK` (macro, line 710) `#define PV_UA_TEXT_MARK`
  - `PV_UA_LINK_MARK` (macro, line 711) `#define PV_UA_LINK_MARK`
  - `PV_UA_COLOR_W` (macro, line 713) `#define PV_UA_COLOR_W`
  - `PV_UA_COLOR_H` (macro, line 714) `#define PV_UA_COLOR_H`
  - `PV_UA_FIELD_RADIUS` (macro, line 715) `#define PV_UA_FIELD_RADIUS`
  - `PV_SVG_MARKUP_DEPTH` (macro, line 796) `#define PV_SVG_MARKUP_DEPTH`
  - `PV_BORDER_MEDIUM` (macro, line 871) `#define PV_BORDER_MEDIUM`
- Depends on: `include/box_style.h`, `include/box_tree.h`, `include/css.h`, `include/css_chain.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_vars.h`, `include/dom.h`, `include/flex_layout.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/page_view.h`, `include/pres_hints.h`, `include/sheet_cache.h`, `include/svg_render.h`, `include/util.h`
- Imported by: `src/page_view.c`, `src/pv_clear.c`, `src/pv_collapse.c`, `src/pv_cols.c`, `src/pv_container.c`, `src/pv_counters.c`, `src/pv_generated.c`, `src/pv_inline.c`, `src/pv_live.c`, `src/pv_media.c`, `src/pv_strut.c`, `src/pv_style.c`, `src/pv_svg_markup.c`, `tests/test_page_view.c`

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


Next: [KB_src_p14.md](KB_src_p14.md)
