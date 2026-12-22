# Subsystem: src (page 12 of 18)
Previous: [KB_src_p11.md](KB_src_p11.md)

## src/page_load.c
- Doc: css_sink: c[n] = '\0'; return c; } void pgl_css_free(pgl_css *c) { if (c == NULL) return; for...
- Layer: presentation
- Language: c
- Symbols:
  - `pgl_fonts` (struct, line 100)
  - `dup_n` (function, line 21) `static char *dup_n(const char *s, size_t n)`
  - `pgl_css_free` (function, line 30) `void pgl_css_free(pgl_css *c)`
  - `css_sink` (function, line 40) `static void css_sink(void *ctx, const char *url, const char *body, size_t len, const char *ctype)`
  - `pgl_run` (function, line 74) `void pgl_run(pgl_load *l)`
  - `pgl_fonts_new` (function, line 112) `pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url,
      ...`
  - `fetch_keep` (function, line 134) `static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)`
  - `fetch_kept` (function, line 148) `static int fetch_kept(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)`
  - `pgl_fonts_run` (function, line 161) `void pgl_fonts_run(pgl_fonts *f)`
  - `pgl_fonts_apply` (function, line 166) `int pgl_fonts_apply(pgl_fonts *f)`
  - `pgl_fonts_url` (function, line 171) `const char *pgl_fonts_url(const pgl_fonts *f)`
  - `pgl_fonts_free` (function, line 173) `void pgl_fonts_free(pgl_fonts *f)`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
  - `PGL_CSS_MAX_SHEETS` (macro, line 17) `#define PGL_CSS_MAX_SHEETS`
  - `PGL_CSS_MAX_BYTES` (macro, line 18) `#define PGL_CSS_MAX_BYTES`
  - `PGL_FONTS_MAX` (macro, line 19) `#define PGL_FONTS_MAX`
- Depends on: `include/link_nav.h`, `include/page_load.h`, `include/prefetch.h`, `include/url.h`, `include/webfont_load.h`

## src/page_menu.c
- Doc: page_menu (pm_) -- the right-click menu. spec/page_menu.md.
- Layer: presentation
- Language: c
- Symbols:
  - `build` (struct, line 10)
  - `height_of` (function, line 12) `static double height_of(pm_action a, double row_h)`
  - `add` (function, line 15) `static pm_row *add(build *b, pm_action a, const char *label, const char *keys, int enabled)`
  - `quote` (function, line 29) `static void quote(const char *s, char *out, size_t cap)`
  - `add_extension` (function, line 38) `static void add_extension(build *b, const pm_ext *x)`
  - `pm_build` (function, line 57) `size_t pm_build(const pm_ctx *c, const pm_ext *x, size_t nx, double max_h, pm_row *out, size_t cap)`
  - `pm_place` (function, line 112) `void pm_place(double px, double py, double w, const pm_row *rows, size_t n,
              double ...`
  - `pm_row_y` (function, line 130) `double pm_row_y(const pm_box *b, const pm_row *rows, size_t n, size_t i)`
  - `pm_takes` (function, line 136) `int pm_takes(const pm_row *r)`
  - `pm_row_at` (function, line 138) `int pm_row_at(const pm_box *b, const pm_row *rows, size_t n, double x, double y)`
  - `pm_step` (function, line 149) `int pm_step(const pm_row *rows, size_t n, int from, int dir)`
  - `PM_QUOTE` (macro, line 8) `#define PM_QUOTE`
- Depends on: `include/page_menu.h`

## src/page_view.c
- Doc: round_font: Rounds a font-size share (CSS_FONT_ONE units) to int, clamped to the same window one...
- Layer: presentation
- Language: c
- Symbols:
  - `round_font` (function, line 35) `int round_font(double units)`
  - `cp1252_to_ucs` (function, line 54) `static unsigned int cp1252_to_ucs(unsigned char c)`
  - `utf8_encode` (function, line 68) `static size_t utf8_encode(unsigned int cp, char *out)`
  - `utf8_sanitized_dup` (function, line 81) `static char *utf8_sanitized_dup(const char *s)`
  - `dup_n` (function, line 115) `char *dup_n(const char *s, size_t n)`
  - `run_init_common` (function, line 129) `static void run_init_common(pv_run *r)`
  - `pv_ptrmap_slot` (function, line 260) `static size_t pv_ptrmap_slot(const pv_ptrmap *m, const void *k)`
  - `pv_ptrmap_get` (function, line 270) `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out)`
  - `pv_ptrmap_put` (function, line 278) `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v)`
  - `pv_ptrmap_free` (function, line 300) `void pv_ptrmap_free(pv_ptrmap *m)`
  - `pv_node_map_init` (function, line 306) `static int pv_node_map_init(pv_node_map *m)`
  - `pv_node_map_free` (function, line 316) `void pv_node_map_free(pv_node_map *m)`
  - `pv_node_map_build` (function, line 368) `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root,
                             co...`
  - `pv_new` (function, line 379) `pv_view *pv_new(void)`
  - `pv_append` (function, line 383) `pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break,
                    c...`
  - `pv_append_image` (function, line 419) `pv_status pv_append_image(pv_view *v, int heading, int block_break,
                          con...`
  - `pv_append_input` (function, line 449) `pv_status pv_append_input(pv_view *v, int heading, int block_break,
                          pv_...`
  - `pv_append_video` (function, line 489) `pv_status pv_append_video(pv_view *v, int heading, int block_break,
                          con...`
  - `pv_append_svg` (function, line 525) `pv_status pv_append_svg(pv_view *v, int heading, int block_break,
                        const c...`
  - `pv_set_emphasis` (function, line 554) `void pv_set_emphasis(pv_view *v, int bold, int italic)`
  - `pv_set_indent` (function, line 561) `void pv_set_indent(pv_view *v, int indent)`
  - `pv_set_color` (function, line 566) `void pv_set_color(pv_view *v, int fg_rgb)`
  - `pv_set_bgcolor` (function, line 571) `void pv_set_bgcolor(pv_view *v, int bg_rgb)`
  - `pv_set_text_style` (function, line 576) `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs,
                ...`
  - `pv_set_grad_text` (function, line 587) `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4)`
  - `pv_settle_weights` (function, line 595) `void pv_settle_weights(pv_view *v)`
  - `pv_set_text_ext` (function, line 605) `void pv_set_text_ext(pv_view *v, const pv_text_ext *e)`
  - `ignored` (function, line 651) `* source is ignored (fail-visible: never invisible text from half a
     * pattern). A real text-...`
  - `pv_set_container` (function, line 666) `void pv_set_container(pv_view *v, int cont_id, int cont_display,
                      int cont_g...`
  - `pv_set_row_span` (function, line 681) `void pv_set_row_span(pv_view *v, int row_span)`
  - `pv_set_grid_area` (function, line 685) `void pv_set_grid_area(pv_view *v, int row_start, int col_start)`
  - `pv_set_grid` (function, line 692) `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span)`
  - `pv_set_grid_rows` (function, line 702) `void pv_set_grid_rows(pv_view *v, int grid_rows)`
  - `pv_set_cont_box` (function, line 706) `void pv_set_cont_box(pv_view *v, int cont_box_id)`
  - `pv_set_flex` (function, line 710) `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis,
                 int...`
  - `pv_set_flex_mauto` (function, line 722) `void pv_set_flex_mauto(pv_view *v, int mauto)`
  - `pv_set_cont_item` (function, line 728) `void pv_set_cont_item(pv_view *v, int cont_item)`
  - `pv_set_float_w` (function, line 733) `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box,
                    ...`
  - `pv_set_float` (function, line 744) `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear,
                int ...`
  - `pv_set_box` (function, line 766) `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w,
                int box_center, int ...`
  - `pv_set_box_pct` (function, line 778) `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct,
                    ...`
  - `pv_set_box_maxw` (function, line 789) `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct)`
  - `pv_set_ua_tag` (function, line 796) `void pv_set_ua_tag(pv_view *v, int ua_tag)`
  - `pv_set_node_id` (function, line 802) `void pv_set_node_id(pv_view *v, dom_node_id node_id)`
  - `pv_set_block_id` (function, line 807) `void pv_set_block_id(pv_view *v, int block_id)`
  - `pv_set_own_box` (function, line 812) `void pv_set_own_box(pv_view *v, int box_id)`
  - `pv_set_replaced_valign` (function, line 817) `void pv_set_replaced_valign(pv_view *v, const css_style *cs)`
  - `pv_set_oof` (function, line 826) `void pv_set_oof(pv_view *v, int oof)`
  - `pv_set_justify_self` (function, line 831) `void pv_set_justify_self(pv_view *v, int justify_self)`
  - `pv_set_block_node` (function, line 836) `void pv_set_block_node(pv_view *v, dom_node_id id)`
  - `pv_set_br_line` (function, line 841) `void pv_set_br_line(pv_view *v, int br_line)`
  - `pv_set_input_checked` (function, line 846) `void pv_set_input_checked(pv_view *v, int checked)`
  - `pv_set_input_extent` (function, line 851) `void pv_set_input_extent(pv_view *v, int cols, int rows)`
  - `pv_set_input_placeholder` (function, line 858) `void pv_set_input_placeholder(pv_view *v, int ph_color)`
  - `pv_svg_append_root_attrs` (function, line 863) `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs,
               ...`
  - `pv_placeholder_color` (function, line 892) `int pv_placeholder_color(const css_style *ph)`
  - `pv_set_input_select_opts` (function, line 900) `void pv_set_input_select_opts(pv_view *v, const char *select_opts)`
  - `pv_add_cont_def` (function, line 908) `pv_status pv_add_cont_def(pv_view *v, const pv_cont_def *d)`
  - `pv_cont_count` (function, line 921) `size_t pv_cont_count(const pv_view *v)`
  - `pv_cont_at` (function, line 925) `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i)`
  - `pv_add_box_def` (function, line 930) `pv_status pv_add_box_def(pv_view *v, const pv_box_def *d)`
  - `pv_free` (function, line 943) `void pv_free(pv_view *v)`
  - `pv_count` (function, line 964) `size_t pv_count(const pv_view *v)`
  - `pv_at` (function, line 968) `const pv_run *pv_at(const pv_view *v, size_t i)`
  - `pv_box_count` (function, line 973) `size_t pv_box_count(const pv_view *v)`
  - `pv_box_at` (function, line 977) `const pv_box_def *pv_box_at(const pv_view *v, size_t i)`
  - `li_ordinal` (function, line 987) `static int li_ordinal(const lxb_dom_node_t *li)`
  - `roman_marker` (function, line 1013) `static void roman_marker(int n, int upper, char *out, size_t cap)`
  - `list_marker` (function, line 1038) `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style,
                        c...`
  - `node_table_role` (function, line 1067) `bx_table_role node_table_role(const lxb_dom_node_t *n, const pv_flow_reg *fr)`
  - `parent_is_table_internal` (function, line 1128) `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr)`
  - `cell_has_nested_table` (function, line 1160) `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr)`
  - `next_skip` (function, line 1174) `static lxb_dom_node_t *next_skip(lxb_dom_node_t *n, const lxb_dom_node_t *root)`
  - `cell_span_attr` (function, line 1184) `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len,
               ...`
  - `table_next_row` (function, line 1197) `static const lxb_dom_node_t *table_next_row(const lxb_dom_node_t *table,
                        ...`
  - `table_is_its_row` (function, line 1212) `static int table_is_its_row(const lxb_dom_node_t *table, const pv_flow_reg *fr)`
  - `cell_is_rich` (function, line 1265) `static int cell_is_rich(const lxb_dom_node_t *cell, const pv_flow_reg *fr)`
  - `cell_kind` (function, line 1289) `static unsigned cell_kind(pv_flow_reg *fr, const lxb_dom_node_t *cell)`
  - `own_cell_align` (function, line 1302) `static int own_cell_align(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)`
  - `cell_content_align` (function, line 1318) `int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache)`
  - `cell_is_walked` (function, line 1334) `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr)`
  - `cell_is_grid_item` (function, line 1338) `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base,
                   ...`
  - `in_collected_cell` (function, line 1348) `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                      ...`
  - `table_columns` (function, line 1364) `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr)`
  - `table_columns_scan` (function, line 1373) `static int table_columns_scan(const lxb_dom_node_t *table, const pv_flow_reg *fr)`
  - `style_single_text` (function, line 1401) `static const char *style_single_text(const lxb_dom_node_t *n, size_t *len)`
  - `append_style_text` (function, line 1415) `static int append_style_text(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)`
  - `style_media` (function, line 1438) `static const char *style_media(const lxb_dom_node_t *n, size_t *len)`
  - `append_style_sheet` (function, line 1446) `static int append_style_sheet(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)`
  - `collect_style_text` (function, line 1485) `static char *collect_style_text(lxb_dom_node_t *root, size_t *outlen)`
  - `hides_itself` (function, line 1537) `static int hides_itself(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *style_ca...`
  - `in_hidden_subtree` (function, line 1555) `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                      ...`
  - `in_boilerplate_subtree` (function, line 1585) `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)`
  - `in_closed_details_subtree` (function, line 1600) `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)`
  - `pv_build` (function, line 1620) `pv_status pv_build(const hp_document *doc, pv_view **out)`
  - `pv_build_ex` (function, line 1624) `pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out)`
  - `pv_build_full` (function, line 1628) `pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader,
                     ...`
  - `annotate_replaced_run` (function, line 1650) `void annotate_replaced_run(pv_view *v, pv_container_reg *reg,
                                  p...`
  - `tree_has_q` (function, line 1725) `static int tree_has_q(const lxb_dom_node_t *root)`
  - `pv_root_insets` (function, line 1753) `void pv_root_insets(const css_style *body, int out[4])`
  - `adopted_tail` (function, line 1765) `static const char *adopted_tail(const char *ext, size_t len, size_t *head_len, size_t *tail_len)`
  - `append_after` (function, line 1780) `static void append_after(char **text, size_t *len, const char *tail, size_t tl)`
  - `lift_data` (function, line 1794) `static char *lift_data(dr_table *refs, char *text, size_t *len)`
  - `collect_page_css` (function, line 1804) `char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css,
            ...`
  - `pv_build_styled` (function, line 1838) `pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,
                   ...`
  - `bg_from_inline` (function, line 1848) `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block,
                        ...`
  - `pv_build_cached` (function, line 1859) `pv_status pv_build_cached(const hp_document *doc, int js_enabled, int reader,
                   ...`
  - `pv_build_cq` (function, line 1866) `pv_status pv_build_cq(const hp_document *doc, int js_enabled, int reader,
                      i...`
  - `append_hidden_controls` (function, line 1876) `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet,
      ...`
  - `pv_css_drops` (function, line 1906) `pv_status pv_css_drops(const hp_document *doc, int prefers_dark,
                       const cha...`
  - `pv_computed_new` (function, line 1936) `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css,
  ...`
  - `pv_computed_new_cached` (function, line 1941) `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark,
                   ...`
  - `inherit_text` (function, line 1960) `static void inherit_text(css_style *st, const css_style *up)`
  - `pv_computed_get` (function, line 1973) `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st,
                    do...`
  - `pv_computed_var` (function, line 2008) `int pv_computed_var(pv_computed *pc, const void *native_el, const char *name, char *out, size_t cap)`
  - `pv_computed_free` (function, line 2022) `void pv_computed_free(pv_computed *pc)`
  - `positions` (function, line 104) `* positions (cp == 0) keep the legacy '?' fallback. */ unsigned int cp = cp1252_to_ucs(c);`
  - `_POSIX_C_SOURCE` (macro, line 7) `#define _POSIX_C_SOURCE`
- Depends on: `include/css_import.h`, `include/flat_tree.h`, `include/style_set.h`, `include/webfont.h`, `src/page_view_internal.h`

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
  - `oof_line` (struct, line 275)
  - `pv_box_reg` (struct, line 280)
  - `pv_var_node` (struct, line 302)
  - `pv_style_cache` (struct, line 332)
  - `pv_flow_reg` (struct, line 420)
  - `pv_root_els` (struct, line 432)
  - `form_rec` (struct, line 441)
  - `form_table` (struct, line 447)
  - `pv_flow_reg` (struct, line 458)
  - `pv_computed` (struct, line 495)
  - `pv_gen` (struct, line 647)
  - `pv_def_h` (struct, line 311)
  - `pv_cnt_attr_ctx` (struct, line 488)
  - `cols` (type_alias, line 124) `typedef struct pv_cont_info { int id, display, gap, justify, cols;`
  - `mb` (type_alias, line 221) `typedef struct pv_box_info { int l, r, w, center, mt, mb;`
  - `pending` (type_alias, line 275) `typedef struct oof_line { int in, pending;`
  - `chain` (type_alias, line 302) `typedef struct pv_var_node { cvr_chain chain;`
  - `ignored` (function, line 94) `* color and is ignored (fail closed). */ #define PV_COLOR_TOKEN_MAX 64u /* --- author flex/grid container layout...`
  - `address` (function, line 114) `* registry accepts must be one the solver can address (include/box_tree.h). */ _Static_assert(PV_MAX_BOXES <=...`
  - `child` (function, line 122) `* child (NULL = anonymous item: text directly inside the container);`
  - `id` (function, line 146) `* group id (-1 = the nearest IS the outermost: single-level float, the * painter's old path);`
  - `them` (function, line 211) `* them (PV_BR_ATOM_SPACE);`
  - `it` (function, line 320) `* that stretch to it (Flexbox 9.8 rule 1);`
  - `round_font` (function, line 504) `int round_font(double units);`
  - `dup_n` (function, line 505) `char *dup_n(const char *s, size_t n);`
  - `pv_ptrmap_get` (function, line 506) `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out);`
  - `pv_ptrmap_put` (function, line 507) `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v);`
  - `pv_ptrmap_free` (function, line 508) `void pv_ptrmap_free(pv_ptrmap *m);`
  - `pv_node_map_free` (function, line 509) `void pv_node_map_free(pv_node_map *m);`
  - `pv_clear_pass` (function, line 512) `int pv_clear_pass(pv_view *v, const pv_node_map *map);`
  - `pv_node_map_build` (function, line 513) `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root, const pv_node_ids *ids);`
  - `pv_new` (function, line 515) `pv_view *pv_new(void);`
  - `pv_set_emphasis` (function, line 529) `void pv_set_emphasis(pv_view *v, int bold, int italic);`
  - `pv_set_indent` (function, line 530) `void pv_set_indent(pv_view *v, int indent);`
  - `pv_set_color` (function, line 531) `void pv_set_color(pv_view *v, int fg_rgb);`
  - `pv_set_bgcolor` (function, line 532) `void pv_set_bgcolor(pv_view *v, int bg_rgb);`
  - `pv_set_text_style` (function, line 533) `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);`
  - `pv_set_text_ext` (function, line 535) `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);`
  - `pv_settle_weights` (function, line 537) `void pv_settle_weights(pv_view *v);`
  - `pv_set_container` (function, line 538) `void pv_set_container(pv_view *v, int cont_id, int cont_display, int cont_gap, int cont_justify, int cont_cols, int...`
  - `pv_set_row_span` (function, line 541) `void pv_set_row_span(pv_view *v, int row_span);`
  - `pv_set_grid_area` (function, line 542) `void pv_set_grid_area(pv_view *v, int row_start, int col_start);`
  - `pv_set_grid` (function, line 543) `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);`
  - `pv_set_grid_rows` (function, line 544) `void pv_set_grid_rows(pv_view *v, int grid_rows);`
  - `pv_set_cont_box` (function, line 545) `void pv_set_cont_box(pv_view *v, int cont_box_id);`
  - `pv_set_flex` (function, line 546) `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...`
  - `pv_set_flex_mauto` (function, line 548) `void pv_set_flex_mauto(pv_view *v, int mauto);`
  - `pv_set_cont_item` (function, line 549) `void pv_set_cont_item(pv_view *v, int cont_item);`
  - `pv_set_float_w` (function, line 550) `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...`
  - `pv_set_float` (function, line 552) `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...`
  - `pv_set_box` (function, line 557) `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);`
  - `pv_set_box_pct` (function, line 559) `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);`
  - `pv_set_box_maxw` (function, line 561) `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);`
  - `pv_set_ua_tag` (function, line 562) `void pv_set_ua_tag(pv_view *v, int ua_tag);`
  - `pv_set_node_id` (function, line 563) `void pv_set_node_id(pv_view *v, dom_node_id node_id);`
  - `pv_set_block_id` (function, line 564) `void pv_set_block_id(pv_view *v, int block_id);`
  - `pv_set_own_box` (function, line 565) `void pv_set_own_box(pv_view *v, int box_id);`
  - `pv_set_oof` (function, line 566) `void pv_set_oof(pv_view *v, int oof);`
  - `pv_set_replaced_valign` (function, line 568) `void pv_set_replaced_valign(pv_view *v, const css_style *cs);`
  - `pv_set_justify_self` (function, line 569) `void pv_set_justify_self(pv_view *v, int justify_self);`
  - `pv_set_block_node` (function, line 570) `void pv_set_block_node(pv_view *v, dom_node_id id);`
  - `pv_set_br_line` (function, line 571) `void pv_set_br_line(pv_view *v, int br_line);`
  - `pv_set_input_checked` (function, line 572) `void pv_set_input_checked(pv_view *v, int checked);`
  - `pv_set_input_placeholder` (function, line 573) `void pv_set_input_placeholder(pv_view *v, int ph_color);`
  - `pv_svg_append_root_attrs` (function, line 574) `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);`
  - `pv_placeholder_color` (function, line 576) `int pv_placeholder_color(const css_style *ph);`
  - `pv_set_input_select_opts` (function, line 577) `void pv_set_input_select_opts(pv_view *v, const char *select_opts);`
  - `pv_free` (function, line 580) `void pv_free(pv_view *v);`
  - `node_next` (function, line 581) `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root);`
  - `pv_link_table` (function, line 583) `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *ids);`
  - `is_block_tag` (function, line 584) `int is_block_tag(lxb_tag_id_t t);`
  - `is_block_like` (function, line 585) `int is_block_like(lxb_tag_id_t t, css_display display);`
  - `is_out_of_flow` (function, line 586) `int is_out_of_flow(const css_style *cs);`
  - `is_block_like_style` (function, line 587) `int is_block_like_style(lxb_tag_id_t t, const css_style *cs);`
  - `generates_box_style` (function, line 588) `int generates_box_style(lxb_tag_id_t t, const css_style *cs);`
  - `causes_block_break` (function, line 589) `int causes_block_break(lxb_tag_id_t t, css_display display);`
  - `pre_ancestor` (function, line 590) `int pre_ancestor(const lxb_dom_node_t *n);`
  - `text_node_is_blank` (function, line 591) `int text_node_is_blank(const lxb_dom_node_t *c);`
  - `heading_level` (function, line 593) `int heading_level(lxb_tag_id_t t);`
  - `node_tag` (function, line 594) `lxb_tag_id_t node_tag(const lxb_dom_node_t *n);`
  - `in_skipped_subtree` (function, line 595) `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, int js_enabled);`
  - `font_color_attr` (function, line 597) `int font_color_attr(lxb_dom_element_t *el);`
  - `item_ordinal` (function, line 598) `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item);`
  - `pv_text_ext_reset` (function, line 599) `void pv_text_ext_reset(pv_text_ext *e);`
  - `pv_text_ext_merge` (function, line 600) `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs);`
  - `css_has_hbox` (function, line 601) `int css_has_hbox(const css_style *cs);`
  - `pv_mauto_of` (function, line 602) `int pv_mauto_of(const css_style *cs);`
  - `css_hbox_resolve` (function, line 603) `void css_hbox_resolve(const css_style *cs, pv_box_info *out);`
  - `pv_control_frame_cleared` (function, line 604) `int pv_control_frame_cleared(const css_style *cs);`
  - `boxdef_from_style` (function, line 605) `void boxdef_from_style(pv_box_def *d, const css_style *cs);`
  - `ua_field_background` (function, line 606) `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color);`
  - `css_has_boxdeco` (function, line 607) `int css_has_boxdeco(const css_style *cs);`
  - `cont_reg_init` (function, line 608) `int cont_reg_init(pv_container_reg *reg, size_t cap);`
  - `cont_reg_free` (function, line 609) `void cont_reg_free(pv_container_reg *reg);`
  - `container_id` (function, line 610) `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node);`
  - `link_cont_chain` (function, line 611) `void link_cont_chain(pv_container_reg *reg, pv_item_track *tr, const pv_cont_info *cont);`
  - `link_table_cont` (function, line 613) `void link_table_cont(pv_container_reg *reg, pv_item_track *tr, int cid, const pv_cont_info *cont);`
  - `annotate_flow_run` (function, line 615) `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const pv_cont_info *cont, const...`
  - `box_reg_has` (function, line 621) `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node);`
  - `box_reg_free` (function, line 622) `void box_reg_free(pv_box_reg *r);`
  - `box_reg_id` (function, line 623) `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px);`
  - `pseudo_box_reg` (function, line 625) `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double font_px);`
  - `pseudo_inline_reg` (function, line 628) `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double...`
  - `pseudo_generates_box` (function, line 630) `int pseudo_generates_box(const css_style *ps);`
  - `pseudo_is_oof` (function, line 631) `int pseudo_is_oof(const css_style *ps);`
  - `pseudo_inline_box` (function, line 632) `int pseudo_inline_box(const css_style *ps);`
  - `pseudo_text_ext` (function, line 636) `void pseudo_text_ext(pv_text_ext *e, const css_style *ps);`
  - `pseudo_text_style` (function, line 637) `void pseudo_text_style(const css_style *ps, int ctx_color, int ctx_bold, int ctx_italic, int *color, int *bold, int...`
  - `pseudo_is_block` (function, line 639) `int pseudo_is_block(const css_style *ps);`
  - `pseudo_key` (function, line 640) `const void *pseudo_key(const lxb_dom_node_t *el, int which);`
  - `clears_floats` (function, line 641) `int clears_floats(const css_style *cs);`
  - `oof_line_step` (function, line 643) `int oof_line_step(oof_line *o, int oof, int *pending_break, const lxb_dom_node_t **prev_block);`
  - `within` (function, line 668) `* within (NULL = anywhere), emits the ::after nobody else did. */ pv_status pv_gen_leave(pv_gen *g, const...`
  - `pv_style_cache_init` (function, line 670) `int pv_style_cache_init(pv_style_cache *c);`
  - `pv_style_cache_free` (function, line 671) `void pv_style_cache_free(pv_style_cache *c);`
  - `pv_style_cache_reserve` (function, line 672) `void pv_style_cache_reserve(pv_style_cache *c, size_t n);`
  - `pv_scheme_init` (function, line 686) `void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark);`
  - `pv_cached_font_px` (function, line 690) `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node);`
  - `pv_parent_element` (function, line 691) `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el);`
  - `pv_table_spacing` (function, line 692) `int pv_table_spacing(const css_style *cs);`
  - `cached_element_style_ref` (function, line 693) `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_inherited_color` (function, line 695) `int pv_inherited_color(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `svg_css_paint_attrs` (function, line 699) `void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, char *out, size_t cap);`
  - `inherited_text_color` (function, line 701) `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);`
  - `is_inline_container_style` (function, line 703) `int is_inline_container_style(const css_style *cs);`
  - `pv_generates_items` (function, line 704) `int pv_generates_items(const css_style *cs);`
  - `parent_is_author_container` (function, line 705) `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);`
  - `box_reg_id_ex` (function, line 707) `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px, const css_sheet...`
  - `subtree_is_oof` (function, line 711) `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `apply_css_replaced_size` (function, line 713) `void apply_css_replaced_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih);`
  - `css_replaced_h_fixed` (function, line 715) `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `nearest_ancestor_content_width` (function, line 717) `int nearest_ancestor_content_width(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...`
  - `nearest_ancestor_definite_height` (function, line 722) `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...`
  - `parse_pct_attr` (function, line 725) `int parse_pct_attr(const lxb_char_t *s, size_t len);`
  - `css_to_fx_justify` (function, line 726) `int css_to_fx_justify(css_justify j);`
  - `mono_generic_size` (function, line 727) `void mono_generic_size(const pv_text_ext *ext, int *font_scale);`
  - `flex_column_flows_as_block` (function, line 728) `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache...`
  - `col_free_share` (function, line 730) `int col_free_share(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache, int...`
  - `is_layout_item` (function, line 732) `int is_layout_item(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `is_layout_container` (function, line 733) `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache);`
  - `css_inline_boxdeco` (function, line 735) `int css_inline_boxdeco(const css_style *cs);`
  - `li_is_list_item` (function, line 736) `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_deep_text_oof_before` (function, line 738) `int pv_deep_text_oof_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_element_has_before` (function, line 740) `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
  - `cap` (function, line 743) `* depth cap (the caller then keeps n's own run). */ int has_flow_content(const lxb_dom_node_t *n, const...`
  - `subtree_has_own_text` (function, line 746) `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...`
  - `media_has_source` (function, line 749) `int media_has_source(const lxb_dom_node_t *n);`
  - `element_is_content_leaf` (function, line 750) `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
  - `resolve_context` (function, line 752) `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, const char **href...`
  - `out` (function, line 765) `* attributes and display:none descendants left out (src/pv_svg_markup.c). NULL past * SV_MAX_INPUT /...`
  - `collapse_ws` (function, line 770) `char *collapse_ws(const char *s, size_t n);`
  - `pv_frame_marked` (function, line 771) `int pv_frame_marked(const lxb_dom_node_t *n);`
  - `parse_dim` (function, line 772) `int parse_dim(const lxb_char_t *s, size_t len);`
  - `srcset_best_url` (function, line 773) `void srcset_best_url(const lxb_char_t *srcset, size_t len, int slot_width, const char **out, size_t *out_len);`
  - `srcset_slot_width` (function, line 776) `int srcset_slot_width(const lxb_char_t *sizes, size_t slen, int viewport_w);`
  - `srcset_first_url` (function, line 778) `void srcset_first_url(const lxb_char_t *srcset, size_t len, const char **out, size_t *out_len);`
  - `find_body` (function, line 780) `lxb_dom_node_t *find_body(lxb_dom_node_t *root);`
  - `root_style_dup` (function, line 782) `char *root_style_dup(const pv_root_els *roots);`
  - `root_els_match` (function, line 783) `int root_els_match(void *ctx, const css_sel *sel);`
  - `collect_root_scope` (function, line 784) `char *collect_root_scope(lxb_dom_node_t *root);`
  - `acquire_page_sheet` (function, line 785) `shc_sheet *acquire_page_sheet(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, int...`
  - `forms_free` (function, line 788) `void forms_free(form_table *ft);`
  - `attr_dup` (function, line 789) `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen);`
  - `forms_add` (function, line 790) `int forms_add(form_table *ft, const lxb_dom_node_t *node);`
  - `form_for` (function, line 791) `int form_for(const form_table *ft, const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
  - `collect_text` (function, line 793) `char *collect_text(const lxb_dom_node_t *el);`
  - `control_lock` (function, line 795) `int control_lock(lxb_dom_element_t *el);`
  - `control_chars` (function, line 796) `int control_chars(lxb_dom_element_t *el, const char *name);`
  - `describe_control` (function, line 797) `int describe_control(lxb_dom_element_t *el, lxb_tag_id_t tag, const lxb_dom_node_t *node, pv_input_type *out_type...`
  - `list_marker` (function, line 801) `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style, char *out, size_t cap);`
  - `nearest_table` (function, line 804) `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);`
  - `nearest_row` (function, line 806) `const lxb_dom_node_t *nearest_row(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);`
  - `parent_is_table_internal` (function, line 808) `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr);`
  - `cell_has_nested_table` (function, line 809) `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr);`
  - `cell_span_attr` (function, line 810) `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, long max);`
  - `table_cell_pos` (function, line 812) `int table_cell_pos(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, int *row, int *col);`
  - `cell_content_align` (function, line 814) `int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache);`
  - `cell_is_walked` (function, line 815) `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr);`
  - `cell_is_grid_item` (function, line 816) `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base, pv_flow_reg *fr);`
  - `in_collected_cell` (function, line 818) `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base, pv_flow_reg *fr);`
  - `table_columns` (function, line 820) `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr);`
  - `in_hidden_subtree` (function, line 821) `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...`
  - `in_boilerplate_subtree` (function, line 824) `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
  - `in_closed_details_subtree` (function, line 825) `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
  - `annotate_replaced_run` (function, line 826) `void annotate_replaced_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, pv_cont_info *cont, const...`
  - `pv_root_insets` (function, line 831) `void pv_root_insets(const css_style *body, int out[4]);`
  - `pv_cached_vars` (function, line 833) `const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n);`
  - `pv_lift_style` (function, line 835) `char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen);`
  - `pv_keep_data` (function, line 837) `void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d);`
  - `collect_page_css` (function, line 838) `char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, size_t *outlen);`
  - `pv_counters_pass` (function, line 840) `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_cached_style` (function, line 846) `css_style *pv_cached_style(pv_style_cache *cache, const lxb_dom_node_t *node);`
  - `pv_col_widths` (function, line 849) `void pv_col_widths(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_collapse_pass` (function, line 851) `void pv_collapse_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);`
  - `bg_from_inline` (function, line 852) `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block, const css_sheet *sheet, pv_style_cache *cache);`
  - `append_hidden_controls` (function, line 854) `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache...`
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
  - `PV_STYLE_RETIRE_MAX` (macro, line 330) `#define PV_STYLE_RETIRE_MAX`
  - `PV_CQ_NODES_MAX` (macro, line 379) `#define PV_CQ_NODES_MAX`
  - `PV_STYLE_RESERVE_MAX` (macro, line 383) `#define PV_STYLE_RESERVE_MAX`
  - `PV_MAX_INLINE_ROW_ITEMS` (macro, line 414) `#define PV_MAX_INLINE_ROW_ITEMS`
  - `PV_TEXTLESS_DEPTH_MAX` (macro, line 418) `#define PV_TEXTLESS_DEPTH_MAX`
  - `PV_FRAME_URL_MAX` (macro, line 428) `#define PV_FRAME_URL_MAX`
  - `PV_CELL_NESTED` (macro, line 472) `#define PV_CELL_NESTED`
  - `PV_CELL_RICH` (macro, line 473) `#define PV_CELL_RICH`
  - `PV_MAX_STYLE_BYTES` (macro, line 478) `#define PV_MAX_STYLE_BYTES`
  - `PV_UA_BUTTON_FACE` (macro, line 674) `#define PV_UA_BUTTON_FACE`
  - `PV_UA_BUTTON_EDGE` (macro, line 675) `#define PV_UA_BUTTON_EDGE`
  - `PV_UA_BUTTON_RADIUS` (macro, line 676) `#define PV_UA_BUTTON_RADIUS`
  - `PV_DARK_CANVAS` (macro, line 678) `#define PV_DARK_CANVAS`
  - `PV_DARK_TEXT` (macro, line 679) `#define PV_DARK_TEXT`
  - `PV_DARK_LINK` (macro, line 680) `#define PV_DARK_LINK`
  - `PV_DARK_FACE` (macro, line 681) `#define PV_DARK_FACE`
  - `PV_UA_TEXT_MARK` (macro, line 684) `#define PV_UA_TEXT_MARK`
  - `PV_UA_LINK_MARK` (macro, line 685) `#define PV_UA_LINK_MARK`
  - `PV_UA_COLOR_W` (macro, line 687) `#define PV_UA_COLOR_W`
  - `PV_UA_COLOR_H` (macro, line 688) `#define PV_UA_COLOR_H`
  - `PV_UA_FIELD_RADIUS` (macro, line 689) `#define PV_UA_FIELD_RADIUS`
  - `PV_SVG_MARKUP_DEPTH` (macro, line 767) `#define PV_SVG_MARKUP_DEPTH`
  - `PV_BORDER_MEDIUM` (macro, line 843) `#define PV_BORDER_MEDIUM`
- Depends on: `include/box_style.h`, `include/box_tree.h`, `include/css.h`, `include/css_chain.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_vars.h`, `include/dom.h`, `include/flex_layout.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/page_view.h`, `include/pres_hints.h`, `include/sheet_cache.h`, `include/svg_render.h`, `include/util.h`
- Imported by: `src/page_view.c`, `src/pv_clear.c`, `src/pv_collapse.c`, `src/pv_cols.c`, `src/pv_container.c`, `src/pv_counters.c`, `src/pv_generated.c`, `src/pv_inline.c`, `src/pv_live.c`, `src/pv_media.c`, `src/pv_style.c`, `src/pv_svg_markup.c`, `tests/test_page_view.c`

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


Next: [KB_src_p13.md](KB_src_p13.md)
