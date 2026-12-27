# Symbols (page 25 of 42)
Previous: [SYMBOLS_p24.md](SYMBOLS_p24.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `cell_content_align` | function | `src/page_view.c:1220` | `int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache)` |
| `cell_has_nested_table` | function | `src/page_view.c:1052` | `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr)` |
| `cell_is_grid_item` | function | `src/page_view.c:1240` | `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base,                    ...` |
| `cell_is_walked` | function | `src/page_view.c:1236` | `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr)` |
| `cell_kind` | function | `src/page_view.c:1191` | `static unsigned cell_kind(pv_flow_reg *fr, const lxb_dom_node_t *cell)` |
| `cell_span_attr` | function | `src/page_view.c:1076` | `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, int max)` |
| `collect_page_css` | function | `src/page_view.c:1684` | `char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css,             ...` |
| `collect_style_text` | function | `src/page_view.c:1359` | `static char *collect_style_text(lxb_dom_node_t *root, size_t *outlen)` |
| `computed_cache` | function | `src/page_view.c:1855` | `static pv_style_cache *computed_cache(pv_computed *pc)` |
| `cp1252_to_ucs` | function | `src/page_view.c:53` | `static unsigned int cp1252_to_ucs(unsigned char c)` |
| `dup_n` | function | `src/page_view.c:114` | `char *dup_n(const char *s, size_t n)` |
| `hides_itself` | function | `src/page_view.c:1411` | `static int hides_itself(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *style_ca...` |
| `ignored` | function | `src/page_view.c:542` | `* source is ignored (fail-visible: never invisible text from half a      * pattern). A real text-...` |
| `in_boilerplate_subtree` | function | `src/page_view.c:1465` | `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)` |
| `in_closed_details_subtree` | function | `src/page_view.c:1480` | `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)` |
| `in_collected_cell` | function | `src/page_view.c:1250` | `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                       ...` |
| `in_hidden_subtree` | function | `src/page_view.c:1435` | `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                       ...` |
| `inherit_text` | function | `src/page_view.c:1840` | `static void inherit_text(css_style *st, const css_style *up)` |
| `li_ordinal` | function | `src/page_view.c:879` | `static int li_ordinal(const lxb_dom_node_t *li)` |
| `lift_data` | function | `src/page_view.c:1674` | `static char *lift_data(dr_table *refs, char *text, size_t *len)` |
| `list_marker` | function | `src/page_view.c:930` | `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style,                         c...` |
| `next_skip` | function | `src/page_view.c:1066` | `static lxb_dom_node_t *next_skip(lxb_dom_node_t *n, const lxb_dom_node_t *root)` |
| `node_table_role` | function | `src/page_view.c:959` | `bx_table_role node_table_role(const lxb_dom_node_t *n, const pv_flow_reg *fr)` |
| `own_cell_align` | function | `src/page_view.c:1204` | `static int own_cell_align(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)` |
| `parent_is_table_internal` | function | `src/page_view.c:1020` | `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr)` |
| `positions` | function | `src/page_view.c:103` | `* positions (cp == 0) keep the legacy '?' fallback. */ unsigned int cp = cp1252_to_ucs(c);` |
| `pv_add_box_def` | function | `src/page_view.c:821` | `pv_status pv_add_box_def(pv_view *v, const pv_box_def *d)` |
| `pv_add_cont_def` | function | `src/page_view.c:799` | `pv_status pv_add_cont_def(pv_view *v, const pv_cont_def *d)` |
| `pv_append` | function | `src/page_view.c:311` | `pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break,                     c...` |
| `pv_append_image` | function | `src/page_view.c:335` | `pv_status pv_append_image(pv_view *v, int heading, int block_break,                           con...` |
| `pv_append_input` | function | `src/page_view.c:358` | `pv_status pv_append_input(pv_view *v, int heading, int block_break,                           pv_...` |
| `pv_append_svg` | function | `src/page_view.c:422` | `pv_status pv_append_svg(pv_view *v, int heading, int block_break,                         const c...` |
| `pv_append_video` | function | `src/page_view.c:392` | `pv_status pv_append_video(pv_view *v, int heading, int block_break,                           con...` |
| `pv_at` | function | `src/page_view.c:860` | `const pv_run *pv_at(const pv_view *v, size_t i)` |
| `pv_box_at` | function | `src/page_view.c:869` | `const pv_box_def *pv_box_at(const pv_view *v, size_t i)` |
| `pv_box_count` | function | `src/page_view.c:865` | `size_t pv_box_count(const pv_view *v)` |
| `pv_build` | function | `src/page_view.c:1500` | `pv_status pv_build(const hp_document *doc, pv_view **out)` |
| `pv_build_cached` | function | `src/page_view.c:1739` | `pv_status pv_build_cached(const hp_document *doc, int js_enabled, int reader,                    ...` |
| `pv_build_cq` | function | `src/page_view.c:1746` | `pv_status pv_build_cq(const hp_document *doc, int js_enabled, int reader,                       i...` |
| `pv_build_ex` | function | `src/page_view.c:1504` | `pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out)` |
| `pv_build_full` | function | `src/page_view.c:1508` | `pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader,                      ...` |
| `pv_build_styled` | function | `src/page_view.c:1718` | `pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,                    ...` |
| `pv_computed_free` | function | `src/page_view.c:1933` | `void pv_computed_free(pv_computed *pc)` |
| `pv_computed_get` | function | `src/page_view.c:1871` | `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st,                     do...` |
| `pv_computed_new` | function | `src/page_view.c:1816` | `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css,   ...` |
| `pv_computed_new_cached` | function | `src/page_view.c:1821` | `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark,                    ...` |
| `pv_computed_pseudo` | function | `src/page_view.c:1916` | `int pv_computed_pseudo(pv_computed *pc, const void *native_el, int which, css_style *st, double *...` |
| `pv_computed_stamp` | function | `src/page_view.c:1865` | `void pv_computed_stamp(pv_computed *pc, uint64_t stamp)` |
| `pv_computed_var` | function | `src/page_view.c:1903` | `int pv_computed_var(pv_computed *pc, const void *native_el, const char *name, char *out, size_t cap)` |
| `pv_cont_at` | function | `src/page_view.c:816` | `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i)` |
| `pv_cont_count` | function | `src/page_view.c:812` | `size_t pv_cont_count(const pv_view *v)` |
| `pv_count` | function | `src/page_view.c:856` | `size_t pv_count(const pv_view *v)` |
| `pv_css_drops` | function | `src/page_view.c:1786` | `pv_status pv_css_drops(const hp_document *doc, int prefers_dark,                        const cha...` |
| `pv_free` | function | `src/page_view.c:834` | `void pv_free(pv_view *v)` |
| `pv_new` | function | `src/page_view.c:297` | `pv_view *pv_new(void)` |
| `pv_node_map_build` | function | `src/page_view.c:286` | `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root,                              co...` |
| `pv_node_map_free` | function | `src/page_view.c:234` | `void pv_node_map_free(pv_node_map *m)` |
| `pv_node_map_init` | function | `src/page_view.c:224` | `static int pv_node_map_init(pv_node_map *m)` |
| `pv_placeholder_color` | function | `src/page_view.c:783` | `int pv_placeholder_color(const css_style *ph)` |
| `pv_ptrmap_free` | function | `src/page_view.c:218` | `void pv_ptrmap_free(pv_ptrmap *m)` |
| `pv_ptrmap_get` | function | `src/page_view.c:188` | `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out)` |
| `pv_ptrmap_put` | function | `src/page_view.c:196` | `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v)` |
| `pv_ptrmap_slot` | function | `src/page_view.c:178` | `static size_t pv_ptrmap_slot(const pv_ptrmap *m, const void *k)` |
| `pv_root_insets` | function | `src/page_view.c:1633` | `void pv_root_insets(const css_style *body, int out[4])` |
| `pv_set_bgcolor` | function | `src/page_view.c:462` | `void pv_set_bgcolor(pv_view *v, int bg_rgb)` |
| `pv_set_block_id` | function | `src/page_view.c:698` | `void pv_set_block_id(pv_view *v, int block_id)` |
| `pv_set_block_node` | function | `src/page_view.c:727` | `void pv_set_block_node(pv_view *v, dom_node_id id)` |
| `pv_set_box` | function | `src/page_view.c:657` | `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w,                 int box_center, int ...` |
| `pv_set_box_maxw` | function | `src/page_view.c:680` | `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct)` |
| `pv_set_box_pct` | function | `src/page_view.c:669` | `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct,                     ...` |
| `pv_set_br_line` | function | `src/page_view.c:732` | `void pv_set_br_line(pv_view *v, int br_line)` |
| `pv_set_color` | function | `src/page_view.c:457` | `void pv_set_color(pv_view *v, int fg_rgb)` |
| `pv_set_cont_box` | function | `src/page_view.c:597` | `void pv_set_cont_box(pv_view *v, int cont_box_id)` |
| `pv_set_cont_item` | function | `src/page_view.c:619` | `void pv_set_cont_item(pv_view *v, int cont_item)` |
| `pv_set_container` | function | `src/page_view.c:557` | `void pv_set_container(pv_view *v, int cont_id, int cont_display,                       int cont_g...` |
| `pv_set_emphasis` | function | `src/page_view.c:445` | `void pv_set_emphasis(pv_view *v, int bold, int italic)` |
| `pv_set_flex` | function | `src/page_view.c:601` | `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis,                  int...` |
| `pv_set_flex_mauto` | function | `src/page_view.c:613` | `void pv_set_flex_mauto(pv_view *v, int mauto)` |
| `pv_set_float` | function | `src/page_view.c:635` | `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear,                 int ...` |
| `pv_set_float_w` | function | `src/page_view.c:624` | `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box,                     ...` |
| `pv_set_grad_text` | function | `src/page_view.c:478` | `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4)` |
| `pv_set_grid` | function | `src/page_view.c:583` | `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span)` |
| `pv_set_grid_area` | function | `src/page_view.c:576` | `void pv_set_grid_area(pv_view *v, int row_start, int col_start)` |
| `pv_set_grid_rows` | function | `src/page_view.c:593` | `void pv_set_grid_rows(pv_view *v, int grid_rows)` |
| `pv_set_indent` | function | `src/page_view.c:452` | `void pv_set_indent(pv_view *v, int indent)` |
| `pv_set_input_checked` | function | `src/page_view.c:737` | `void pv_set_input_checked(pv_view *v, int checked)` |
| `pv_set_input_extent` | function | `src/page_view.c:742` | `void pv_set_input_extent(pv_view *v, int cols, int rows)` |
| `pv_set_input_placeholder` | function | `src/page_view.c:749` | `void pv_set_input_placeholder(pv_view *v, int ph_color)` |
| `pv_set_input_select_opts` | function | `src/page_view.c:791` | `void pv_set_input_select_opts(pv_view *v, const char *select_opts)` |
| `pv_set_justify_self` | function | `src/page_view.c:722` | `void pv_set_justify_self(pv_view *v, int justify_self)` |
| `pv_set_node_id` | function | `src/page_view.c:693` | `void pv_set_node_id(pv_view *v, dom_node_id node_id)` |
| `pv_set_oof` | function | `src/page_view.c:717` | `void pv_set_oof(pv_view *v, int oof)` |
| `pv_set_own_box` | function | `src/page_view.c:703` | `void pv_set_own_box(pv_view *v, int box_id)` |
| `pv_set_replaced_valign` | function | `src/page_view.c:708` | `void pv_set_replaced_valign(pv_view *v, const css_style *cs)` |
| `pv_set_row_span` | function | `src/page_view.c:572` | `void pv_set_row_span(pv_view *v, int row_span)` |
| `pv_set_text_ext` | function | `src/page_view.c:496` | `void pv_set_text_ext(pv_view *v, const pv_text_ext *e)` |
| `pv_set_text_style` | function | `src/page_view.c:467` | `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs,                 ...` |
| `pv_set_ua_tag` | function | `src/page_view.c:687` | `void pv_set_ua_tag(pv_view *v, int ua_tag)` |
| `pv_settle_weights` | function | `src/page_view.c:486` | `void pv_settle_weights(pv_view *v)` |
| `pv_svg_append_root_attrs` | function | `src/page_view.c:754` | `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs,                ...` |
| `roman_marker` | function | `src/page_view.c:905` | `static void roman_marker(int n, int upper, char *out, size_t cap)` |
| `round_font` | function | `src/page_view.c:34` | `int round_font(double units)` |
| `run_init_common` | function | `src/page_view.c:128` | `static void run_init_common(pv_run *r)` |
| `run_room` | function | `src/page_view.c:301` | `static int run_room(pv_view *v)` |
| `spans_whole_group` | function | `src/page_view.c:1108` | `static int spans_whole_group(const lxb_dom_node_t *cell)` |
| `style_media` | function | `src/page_view.c:1312` | `static const char *style_media(const lxb_dom_node_t *n, size_t *len)` |
| `style_single_text` | function | `src/page_view.c:1275` | `static const char *style_single_text(const lxb_dom_node_t *n, size_t *len)` |
| `table_cell_slot` | function | `src/page_view.c:1160` | `int table_cell_slot(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, pv_...` |
| `table_columns` | function | `src/page_view.c:1264` | `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr)` |
| `table_is_its_row` | function | `src/page_view.c:1103` | `static int table_is_its_row(const lxb_dom_node_t *table, const pv_flow_reg *fr)` |
| `table_next_row` | function | `src/page_view.c:1088` | `static const lxb_dom_node_t *table_next_row(const lxb_dom_node_t *table,                         ...` |
| `table_scan` | function | `src/page_view.c:1121` | `static int table_scan(const lxb_dom_node_t *table, pv_ptrmap *pos, const pv_flow_reg *fr,        ...` |
| `tree_has_q` | function | `src/page_view.c:1605` | `static int tree_has_q(const lxb_dom_node_t *root)` |
| `utf8_encode` | function | `src/page_view.c:67` | `static size_t utf8_encode(unsigned int cp, char *out)` |
| `utf8_sanitized_dup` | function | `src/page_view.c:80` | `static char *utf8_sanitized_dup(const char *s)` |
| `FREEDOM_PAGE_VIEW_INTERNAL_H` | macro | `src/page_view_internal.h:7` | `#define FREEDOM_PAGE_VIEW_INTERNAL_H` |
| `PV_ATOM_SPACE_MAX` | macro | `src/page_view_internal.h:217` | `#define PV_ATOM_SPACE_MAX` |
| `PV_BORDER_MEDIUM` | macro | `src/page_view_internal.h:892` | `#define PV_BORDER_MEDIUM` |
| `PV_CELL_NESTED` | macro | `src/page_view_internal.h:482` | `#define PV_CELL_NESTED` |
| `PV_CELL_RICH` | macro | `src/page_view_internal.h:483` | `#define PV_CELL_RICH` |
| `PV_COLOR_TOKEN_MAX` | macro | `src/page_view_internal.h:95` | `#define PV_COLOR_TOKEN_MAX` |
| `PV_COMPUTED_KEEP` | macro | `src/page_view_internal.h:514` | `#define PV_COMPUTED_KEEP` |
| `PV_CQ_NODES_MAX` | macro | `src/page_view_internal.h:390` | `#define PV_CQ_NODES_MAX` |
| `PV_DARK_CANVAS` | macro | `src/page_view_internal.h:718` | `#define PV_DARK_CANVAS` |
| `PV_DARK_FACE` | macro | `src/page_view_internal.h:721` | `#define PV_DARK_FACE` |
| `PV_DARK_LINK` | macro | `src/page_view_internal.h:720` | `#define PV_DARK_LINK` |
| `PV_DARK_TEXT` | macro | `src/page_view_internal.h:719` | `#define PV_DARK_TEXT` |
| `PV_FONT_CHAIN_MAX` | macro | `src/page_view_internal.h:67` | `#define PV_FONT_CHAIN_MAX` |
| `PV_FONT_REL_MAX` | macro | `src/page_view_internal.h:61` | `#define PV_FONT_REL_MAX` |
| `PV_FONT_REL_MIN` | macro | `src/page_view_internal.h:60` | `#define PV_FONT_REL_MIN` |
| `PV_FRAME_URL_MAX` | macro | `src/page_view_internal.h:440` | `#define PV_FRAME_URL_MAX` |
| `PV_MAX_BOXES` | macro | `src/page_view_internal.h:112` | `#define PV_MAX_BOXES` |
| `PV_MAX_DIM` | macro | `src/page_view_internal.h:55` | `#define PV_MAX_DIM` |
| `PV_MAX_GRID_COLS` | macro | `src/page_view_internal.h:103` | `#define PV_MAX_GRID_COLS` |
| `PV_MAX_INLINE_ROW_ITEMS` | macro | `src/page_view_internal.h:426` | `#define PV_MAX_INLINE_ROW_ITEMS` |
| `PV_MAX_ROW_SPAN` | macro | `src/page_view_internal.h:104` | `#define PV_MAX_ROW_SPAN` |
| `PV_MAX_STYLE_BYTES` | macro | `src/page_view_internal.h:488` | `#define PV_MAX_STYLE_BYTES` |
| `PV_NODE_MAP_INIT_CAP` | macro | `src/page_view_internal.h:83` | `#define PV_NODE_MAP_INIT_CAP` |
| `PV_ROW_WRAPPERS` | macro | `src/page_view_internal.h:425` | `#define PV_ROW_WRAPPERS` |
| `PV_STYLE_RESERVE_MAX` | macro | `src/page_view_internal.h:394` | `#define PV_STYLE_RESERVE_MAX` |
| `PV_STYLE_RETIRE_MAX` | macro | `src/page_view_internal.h:341` | `#define PV_STYLE_RETIRE_MAX` |
| `PV_SVG_MARKUP_DEPTH` | macro | `src/page_view_internal.h:813` | `#define PV_SVG_MARKUP_DEPTH` |
| `PV_TEXTLESS_DEPTH_MAX` | macro | `src/page_view_internal.h:430` | `#define PV_TEXTLESS_DEPTH_MAX` |
| `PV_UA_BUTTON_EDGE` | macro | `src/page_view_internal.h:715` | `#define PV_UA_BUTTON_EDGE` |
| `PV_UA_BUTTON_FACE` | macro | `src/page_view_internal.h:714` | `#define PV_UA_BUTTON_FACE` |
| `PV_UA_BUTTON_RADIUS` | macro | `src/page_view_internal.h:716` | `#define PV_UA_BUTTON_RADIUS` |
| `PV_UA_COLOR_H` | macro | `src/page_view_internal.h:728` | `#define PV_UA_COLOR_H` |
| `PV_UA_COLOR_W` | macro | `src/page_view_internal.h:727` | `#define PV_UA_COLOR_W` |
| `PV_UA_FIELD_RADIUS` | macro | `src/page_view_internal.h:729` | `#define PV_UA_FIELD_RADIUS` |
| `PV_UA_LINK_MARK` | macro | `src/page_view_internal.h:725` | `#define PV_UA_LINK_MARK` |
| `PV_UA_TEXT_MARK` | macro | `src/page_view_internal.h:724` | `#define PV_UA_TEXT_MARK` |
| `acquire_page_sheet` | function | `src/page_view_internal.h:835` | `shc_sheet *acquire_page_sheet(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, int...` |
| `address` | function | `src/page_view_internal.h:115` | `* registry accepts must be one the solver can address (include/box_tree.h). */ _Static_assert(PV_MAX_BOXES <=...` |
| `annotate_flow_run` | function | `src/page_view_internal.h:648` | `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const pv_cont_info *cont, const...` |
| `annotate_replaced_run` | function | `src/page_view_internal.h:875` | `void annotate_replaced_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, pv_cont_info *cont, const...` |
| `append_hidden_controls` | function | `src/page_view_internal.h:903` | `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache...` |
| `apply_css_replaced_size` | function | `src/page_view_internal.h:756` | `void apply_css_replaced_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih);` |
| `attr_dup` | function | `src/page_view_internal.h:839` | `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen);` |
| `bg_from_inline` | function | `src/page_view_internal.h:901` | `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block, const css_sheet *sheet, pv_style_cache *cache);` |
| `box_reg_find` | function | `src/page_view_internal.h:656` | `int box_reg_find(const pv_box_reg *r, const lxb_dom_node_t *node);` |
| `box_reg_free` | function | `src/page_view_internal.h:655` | `void box_reg_free(pv_box_reg *r);` |
| `box_reg_has` | function | `src/page_view_internal.h:654` | `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node);` |
| `box_reg_id` | function | `src/page_view_internal.h:657` | `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px);` |
| `box_reg_id_ex` | function | `src/page_view_internal.h:750` | `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px, const css_sheet...` |
| `boxdef_from_style` | function | `src/page_view_internal.h:638` | `void boxdef_from_style(pv_box_def *d, const css_style *cs);` |
| `cached_element_style_ref` | function | `src/page_view_internal.h:736` | `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `cap` | function | `src/page_view_internal.h:789` | `* depth cap (the caller then keeps n's own run). */ int has_flow_content(const lxb_dom_node_t *n, const...` |
| `causes_block_break` | function | `src/page_view_internal.h:622` | `int causes_block_break(lxb_tag_id_t t, css_display display);` |
| `cell_content_align` | function | `src/page_view_internal.h:863` | `int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache);` |
| `cell_has_nested_table` | function | `src/page_view_internal.h:859` | `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr);` |
| `cell_is_grid_item` | function | `src/page_view_internal.h:865` | `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base, pv_flow_reg *fr);` |
| `cell_is_walked` | function | `src/page_view_internal.h:864` | `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr);` |
| `cell_span_attr` | function | `src/page_view_internal.h:860` | `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, int max);` |
| `chain` | type_alias | `src/page_view_internal.h:312` | `typedef struct pv_var_node { cvr_chain chain;` |
| `child` | function | `src/page_view_internal.h:123` | `* child (NULL = anonymous item: text directly inside the container);` |
| `clears_floats` | function | `src/page_view_internal.h:675` | `int clears_floats(const css_style *cs);` |
| `col_free_share` | function | `src/page_view_internal.h:776` | `int col_free_share(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache, int...` |
| `collapse_ws` | function | `src/page_view_internal.h:816` | `char *collapse_ws(const char *s, size_t n);` |
| `collect_page_css` | function | `src/page_view_internal.h:887` | `char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, size_t *outlen);` |
| `collect_root_scope` | function | `src/page_view_internal.h:834` | `char *collect_root_scope(lxb_dom_node_t *root);` |
| `collect_text` | function | `src/page_view_internal.h:843` | `char *collect_text(const lxb_dom_node_t *el);` |
| `cols` | type_alias | `src/page_view_internal.h:125` | `typedef struct pv_cont_info { int id, display, gap, justify, cols;` |
| `cont_reg_free` | function | `src/page_view_internal.h:642` | `void cont_reg_free(pv_container_reg *reg);` |
| `cont_reg_init` | function | `src/page_view_internal.h:641` | `int cont_reg_init(pv_container_reg *reg, size_t cap);` |
| `container_id` | function | `src/page_view_internal.h:643` | `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node);` |
| `control_chars` | function | `src/page_view_internal.h:846` | `int control_chars(lxb_dom_element_t *el, const char *name);` |
| `control_lock` | function | `src/page_view_internal.h:845` | `int control_lock(lxb_dom_element_t *el);` |
| `css_has_boxdeco` | function | `src/page_view_internal.h:640` | `int css_has_boxdeco(const css_style *cs);` |
| `css_has_hbox` | function | `src/page_view_internal.h:634` | `int css_has_hbox(const css_style *cs);` |
| `css_hbox_resolve` | function | `src/page_view_internal.h:636` | `void css_hbox_resolve(const css_style *cs, pv_box_info *out);` |
| `css_inline_boxdeco` | function | `src/page_view_internal.h:781` | `int css_inline_boxdeco(const css_style *cs);` |
| `css_replaced_h_fixed` | function | `src/page_view_internal.h:761` | `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `css_to_fx_justify` | function | `src/page_view_internal.h:772` | `int css_to_fx_justify(css_justify j);` |
| `describe_control` | function | `src/page_view_internal.h:847` | `int describe_control(lxb_dom_element_t *el, lxb_tag_id_t tag, const lxb_dom_node_t *node, pv_input_type *out_type...` |
| `dup_n` | function | `src/page_view_internal.h:519` | `char *dup_n(const char *s, size_t n);` |
| `element_is_content_leaf` | function | `src/page_view_internal.h:796` | `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `find_body` | function | `src/page_view_internal.h:830` | `lxb_dom_node_t *find_body(lxb_dom_node_t *root);` |
| `flex_column_flows_as_block` | function | `src/page_view_internal.h:774` | `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache...` |
| `float_line_flag` | function | `src/page_view_internal.h:681` | `void float_line_flag(oof_line *o, pv_view *v);` |
| `float_line_step` | function | `src/page_view_internal.h:679` | `void float_line_step(oof_line *o, pv_view *v, const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache...` |
| `font_color_attr` | function | `src/page_view_internal.h:630` | `int font_color_attr(lxb_dom_element_t *el);` |
| `form_for` | function | `src/page_view_internal.h:841` | `int form_for(const form_table *ft, const lxb_dom_node_t *n, const lxb_dom_node_t *base);` |
| `form_rec` | struct | `src/page_view_internal.h:453` | `` |
| `form_table` | struct | `src/page_view_internal.h:459` | `` |
| `forms_add` | function | `src/page_view_internal.h:840` | `int forms_add(form_table *ft, const lxb_dom_node_t *node);` |
| `forms_free` | function | `src/page_view_internal.h:838` | `void forms_free(form_table *ft);` |
| `gap_clear_of` | function | `src/page_view_internal.h:604` | `int gap_clear_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `generates_box_style` | function | `src/page_view_internal.h:620` | `int generates_box_style(lxb_tag_id_t t, const css_style *cs);` |
| `heading_level` | function | `src/page_view_internal.h:626` | `int heading_level(lxb_tag_id_t t);` |
| `id` | function | `src/page_view_internal.h:147` | `* group id (-1 = the nearest IS the outermost: single-level float, the * painter's old path);` |
| `ignored` | function | `src/page_view_internal.h:94` | `* color and is ignored (fail closed). */ #define PV_COLOR_TOKEN_MAX 64u /* --- author flex/grid container layout...` |
| `in_boilerplate_subtree` | function | `src/page_view_internal.h:873` | `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);` |
| `in_closed_details_subtree` | function | `src/page_view_internal.h:874` | `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);` |
| `in_collected_cell` | function | `src/page_view_internal.h:867` | `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base, pv_flow_reg *fr);` |
| `in_hidden_subtree` | function | `src/page_view_internal.h:870` | `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...` |
| `in_skipped_subtree` | function | `src/page_view_internal.h:628` | `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, int js_enabled);` |
| `inherited_text_color` | function | `src/page_view_internal.h:744` | `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);` |
| `is_block_like` | function | `src/page_view_internal.h:600` | `int is_block_like(lxb_tag_id_t t, css_display display);` |
| `is_block_like_style` | function | `src/page_view_internal.h:619` | `int is_block_like_style(lxb_tag_id_t t, const css_style *cs);` |
| `is_block_tag` | function | `src/page_view_internal.h:599` | `int is_block_tag(lxb_tag_id_t t);` |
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
| `list_marker` | function | `src/page_view_internal.h:851` | `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style, char *out, size_t cap);` |
| `mb` | type_alias | `src/page_view_internal.h:222` | `typedef struct pv_box_info { int l, r, w, center, mt, mb;` |
| `media_has_source` | function | `src/page_view_internal.h:795` | `int media_has_source(const lxb_dom_node_t *n);` |
| `mono_generic_size` | function | `src/page_view_internal.h:773` | `void mono_generic_size(const pv_text_ext *ext, int *font_scale);` |
| `nearest_ancestor_content_width` | function | `src/page_view_internal.h:763` | `int nearest_ancestor_content_width(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...` |
| `nearest_ancestor_definite_height` | function | `src/page_view_internal.h:768` | `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...` |
| `nearest_row` | function | `src/page_view_internal.h:856` | `const lxb_dom_node_t *nearest_row(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);` |
| `nearest_table` | function | `src/page_view_internal.h:854` | `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);` |
| `node_next` | function | `src/page_view_internal.h:595` | `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root);` |
| `node_tag` | function | `src/page_view_internal.h:627` | `lxb_tag_id_t node_tag(const lxb_dom_node_t *n);` |
| `one` | function | `src/page_view_internal.h:759` | `* undeclared one (spec/frame_broker.md 12). */ void frame_zero_size(lxb_dom_element_t *el, const css_sheet *sheet...` |
| `oof_line` | struct | `src/page_view_internal.h:276` | `` |
| `oof_line_step` | function | `src/page_view_internal.h:682` | `int oof_line_step(oof_line *o, int oof, int *pending_break, const lxb_dom_node_t **prev_block);` |
| `out` | function | `src/page_view_internal.h:811` | `* attributes and display:none descendants left out (src/pv_svg_markup.c). NULL past * SV_MAX_INPUT /...` |
| `parent_is_author_container` | function | `src/page_view_internal.h:748` | `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);` |
| `parent_is_table_internal` | function | `src/page_view_internal.h:858` | `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr);` |
| `parse_dim` | function | `src/page_view_internal.h:821` | `int parse_dim(const lxb_char_t *s, size_t len);` |
| `parse_pct_attr` | function | `src/page_view_internal.h:771` | `int parse_pct_attr(const lxb_char_t *s, size_t len);` |
| `parse_svg_dim` | function | `src/page_view_internal.h:822` | `int parse_svg_dim(const lxb_char_t *s, size_t len, double font_px);` |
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
| `pv_cached_style` | function | `src/page_view_internal.h:895` | `css_style *pv_cached_style(pv_style_cache *cache, const lxb_dom_node_t *node);` |
| `pv_cached_vars` | function | `src/page_view_internal.h:882` | `const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n);` |
| `pv_clear_gap` | struct | `src/page_view_internal.h:608` | `` |
| `pv_clear_gap_before` | function | `src/page_view_internal.h:618` | `void pv_clear_gap_before(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *host, int clear);` |
| `pv_clear_gap_enter` | function | `src/page_view_internal.h:616` | `void pv_clear_gap_enter(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *n, int clear);` |
| `pv_clear_gap_leave` | function | `src/page_view_internal.h:614` | `void pv_clear_gap_leave(pv_clear_gap *g, pv_view *v, const lxb_dom_node_t *n);` |
| `pv_clear_pass` | function | `src/page_view_internal.h:526` | `int pv_clear_pass(pv_view *v, const pv_node_map *map);` |
| `pv_cnt_attr_ctx` | struct | `src/page_view_internal.h:498` | `` |
| `pv_col_widths` | function | `src/page_view_internal.h:898` | `void pv_col_widths(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_collapse_pass` | function | `src/page_view_internal.h:900` | `void pv_collapse_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_computed` | struct | `src/page_view_internal.h:505` | `` |
| `pv_cont_info` | struct | `src/page_view_internal.h:125` | `` |
| `pv_container_reg` | struct | `src/page_view_internal.h:239` | `` |
| `pv_control_frame_cleared` | function | `src/page_view_internal.h:637` | `int pv_control_frame_cleared(const css_style *cs);` |
| `pv_counters_pass` | function | `src/page_view_internal.h:889` | `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_deep_text_oof_before` | function | `src/page_view_internal.h:784` | `int pv_deep_text_oof_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_def_h` | struct | `src/page_view_internal.h:321` | `` |
| `pv_element_has_before` | function | `src/page_view_internal.h:786` | `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_flow_reg` | struct | `src/page_view_internal.h:432` | `` |
| `pv_flow_reg` | struct | `src/page_view_internal.h:470` | `` |
| `pv_frame_marked` | function | `src/page_view_internal.h:817` | `int pv_frame_marked(const lxb_dom_node_t *n);` |
| `pv_frame_srcdoc` | function | `src/page_view_internal.h:820` | `int pv_frame_srcdoc(const lxb_dom_node_t *n);` |
| `pv_free` | function | `src/page_view_internal.h:594` | `void pv_free(pv_view *v);` |
| `pv_gen` | struct | `src/page_view_internal.h:686` | `` |
| `pv_generates_items` | function | `src/page_view_internal.h:747` | `int pv_generates_items(const css_style *cs);` |
| `pv_inherited_color` | function | `src/page_view_internal.h:738` | `int pv_inherited_color(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_item_track` | struct | `src/page_view_internal.h:208` | `` |
| `pv_keep_data` | function | `src/page_view_internal.h:886` | `void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d);` |
| `pv_lift_style` | function | `src/page_view_internal.h:884` | `char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen);` |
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
| `pv_root_insets` | function | `src/page_view_internal.h:880` | `void pv_root_insets(const css_style *body, int out[4]);` |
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
| `pv_slot` | struct | `src/page_view_internal.h:861` | `` |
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
| `root_els_match` | function | `src/page_view_internal.h:833` | `int root_els_match(void *ctx, const css_sel *sel);` |
| `root_style_dup` | function | `src/page_view_internal.h:832` | `char *root_style_dup(const pv_root_els *roots);` |
| `round_font` | function | `src/page_view_internal.h:518` | `int round_font(double units);` |
| `srcset_best_url` | function | `src/page_view_internal.h:823` | `void srcset_best_url(const lxb_char_t *srcset, size_t len, int slot_width, const char **out, size_t *out_len);` |
| `srcset_first_url` | function | `src/page_view_internal.h:828` | `void srcset_first_url(const lxb_char_t *srcset, size_t len, const char **out, size_t *out_len);` |
| `srcset_slot_width` | function | `src/page_view_internal.h:826` | `int srcset_slot_width(const lxb_char_t *sizes, size_t slen, int viewport_w);` |
| `subtree_has_own_text` | function | `src/page_view_internal.h:792` | `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...` |
| `subtree_is_oof` | function | `src/page_view_internal.h:754` | `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `svg_css_paint_attrs` | function | `src/page_view_internal.h:742` | `void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, char *out, size_t cap);` |
| `table_cell_slot` | function | `src/page_view_internal.h:862` | `int table_cell_slot(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, pv_slot *out);` |
| `table_columns` | function | `src/page_view_internal.h:869` | `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr);` |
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
| `emit` | function | `src/prefetch.c:136` | `static void emit(pf_list *out, pf_kind kind, const char *val, size_t vlen, const attr_span *nonce...` |
| `is_name_char` | function | `src/prefetch.c:31` | `static int is_name_char(char c)` |
| `is_ws` | function | `src/prefetch.c:27` | `static int is_ws(char c)` |
| `js_ident_ch` | function | `src/prefetch.c:239` | `static int js_ident_ch(char c)` |
| `js_skip_string` | function | `src/prefetch.c:251` | `static size_t js_skip_string(const char *s, size_t i, size_t n)` |
| `js_skip_ws` | function | `src/prefetch.c:244` | `static size_t js_skip_ws(const char *s, size_t i, size_t n)` |
| `js_take_spec` | function | `src/prefetch.c:258` | `static void js_take_spec(const char *s, size_t i, size_t n,                          char (*out)[...` |
| `lower` | function | `src/prefetch.c:36` | `static int lower(int c)` |
| `pf_find_importmap` | function | `src/prefetch.c:538` | `int pf_find_importmap(const char *html, size_t len, size_t *start, size_t *n)` |
| `pf_follow_imports` | function | `src/prefetch.c:370` | `static void pf_follow_imports(pf_pool *p, const char *base, const pf_job *from, const char *body,...` |
| `pf_is_js` | function | `src/prefetch.c:348` | `static int pf_is_js(const char *url, const char *ctype)` |
| `pf_list_free` | function | `src/prefetch.c:228` | `void pf_list_free(pf_list *l)` |
| `pf_pool_add` | function | `src/prefetch.c:346` | `int pf_pool_add(pf_pool *p, const char *url)` |
| `pf_pool_finish` | function | `src/prefetch.c:602` | `void pf_pool_finish(pf_pool *p)` |
| `pf_pool_start` | function | `src/prefetch.c:430` | `int pf_pool_start(pf_pool *p, const char *const *urls, size_t nurls,                   pf_fetch_f...` |
| `pf_pool_start_page` | function | `src/prefetch.c:559` | `int pf_pool_start_page(pf_pool *p, const char *html, size_t len, const char *page_url,           ...` |
| `pf_pool_take` | function | `src/prefetch.c:499` | `int pf_pool_take(pf_pool *p, const char *url, int *rc, int *status,                  char **body,...` |
| `pf_pooled_fetch` | function | `src/prefetch.c:624` | `int pf_pooled_fetch(void *vctx, const char *method, const char *url,                     const ch...` |
| `pf_scan` | function | `src/prefetch.c:151` | `int pf_scan(const char *html, size_t len, pf_list *out)` |
| `pf_scan_imports` | function | `src/prefetch.c:273` | `size_t pf_scan_imports(const char *js, size_t len, char (*out)[PF_SPEC_MAX], size_t cap)` |
| `pf_url_cb` | function | `src/prefetch.c:356` | `static int pf_url_cb(void *ctx, const char *base, const char *ref, char *out, size_t outsz)` |
| `pf_url_shaped` | function | `src/prefetch.c:361` | `static int pf_url_shaped(const char *sp)` |
| `pf_worker` | function | `src/prefetch.c:386` | `static void *pf_worker(void *arg)` |
| `pool_add` | function | `src/prefetch.c:320` | `static int pool_add(pf_pool *p, const char *url, const char *nonce, int rp)` |
| `pool_start` | function | `src/prefetch.c:437` | `static int pool_start(pf_pool *p, const char *const *urls, const int *dests, const pf_ref *refs, ...` |
| `undo_amp` | function | `src/prefetch.c:123` | `static size_t undo_amp(char *u, size_t n)` |
| `PREFS_MAGIC` | macro | `src/prefs.c:24` | `#define PREFS_MAGIC` |
| `_POSIX_C_SOURCE` | macro | `src/prefs.c:11` | `#define _POSIX_C_SOURCE` |
| `apply_kv` | function | `src/prefs.c:259` | `static void apply_kv(prefs_state *out, const char *key, long val)` |
| `bookmark_push` | function | `src/prefs.c:94` | `static prefs_status bookmark_push(prefs_state *p, const char *url, const char *title)` |
| `ci_contains` | function | `src/prefs.c:363` | `static int ci_contains(const char *s, const char *q)` |
| `ci_eq` | function | `src/prefs.c:349` | `static int ci_eq(char a, char b)` |
| `ci_starts` | function | `src/prefs.c:355` | `static int ci_starts(const char *s, const char *q)` |
| `history_push_back` | function | `src/prefs.c:112` | `static prefs_status history_push_back(prefs_state *p, const char *url)` |
| `prefs_bookmark_index` | function | `src/prefs.c:128` | `int prefs_bookmark_index(const prefs_state *p, const char *url)` |
| `prefs_bookmark_toggle` | function | `src/prefs.c:135` | `prefs_status prefs_bookmark_toggle(prefs_state *p, const char *url,                              ...` |
| `prefs_bookmarks_clear` | function | `src/prefs.c:400` | `void prefs_bookmarks_clear(prefs_state *p)` |
| `prefs_format` | function | `src/prefs.c:206` | `prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len)` |
| `prefs_free` | function | `src/prefs.c:81` | `void prefs_free(prefs_state *p)` |
| `prefs_history_add` | function | `src/prefs.c:155` | `prefs_status prefs_history_add(prefs_state *p, const char *url)` |
| `prefs_history_forget` | function | `src/prefs.c:184` | `void prefs_history_forget(prefs_state *p)` |
| `prefs_history_join` | function | `src/prefs.c:195` | `prefs_status prefs_history_join(prefs_state *p, const prefs_state *saved)` |
| `prefs_history_remove` | function | `src/prefs.c:393` | `void prefs_history_remove(prefs_state *p, size_t i)` |
| `prefs_init` | function | `src/prefs.c:70` | `void prefs_init(prefs_state *p)` |
| `prefs_parse` | function | `src/prefs.c:283` | `prefs_status prefs_parse(const char *text, size_t len, prefs_state *out)` |
| `prefs_suggest` | function | `src/prefs.c:411` | `int prefs_suggest(const prefs_state *p, const prefs_entry *marks, size_t n_marks, const char *que...` |
| `sugg_push` | function | `src/prefs.c:384` | `static void sugg_push(char *out, size_t row_len, int max_rows, int *n,                       cons...` |
| `title_clean` | function | `src/prefs.c:43` | `static char *title_clean(const char *src)` |
| `url_prefix_match` | function | `src/prefs.c:372` | `static int url_prefix_match(const char *url, const char *q)` |
| `url_valid` | function | `src/prefs.c:30` | `static int url_valid(const char *url)` |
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
| `PROFILE_KEYFILE_LEN` | macro | `src/profile.c:28` | `#define PROFILE_KEYFILE_LEN` |
| `PROFILE_SEALED_LEN` | macro | `src/profile.c:37` | `#define PROFILE_SEALED_LEN` |
| `_POSIX_C_SOURCE` | macro | `src/profile.c:11` | `#define _POSIX_C_SOURCE` |
| `b` | type_alias | `src/profile.c:38` | `typedef struct keyfile { uint8_t b[PROFILE_SEALED_LEN];` |
| `join_path` | function | `src/profile.c:30` | `static int join_path(const profile_ctx *ctx, const char *name,                      char *out, si...` |
| `key_path` | function | `src/profile.c:41` | `static profile_status key_path(const char *dir, char *out, size_t cap)` |
| `keyfile` | struct | `src/profile.c:39` | `` |
| `keyfile_read` | function | `src/profile.c:50` | `static profile_status keyfile_read(const char *path, keyfile *k)` |

Next: [SYMBOLS_p26.md](SYMBOLS_p26.md)
