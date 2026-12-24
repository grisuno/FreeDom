# Symbols (page 22 of 36)
Previous: [SYMBOLS_p21.md](SYMBOLS_p21.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `pv_set_box_maxw` | function | `src/page_view.c:790` | `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct)` |
| `pv_set_box_pct` | function | `src/page_view.c:779` | `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct,                     ...` |
| `pv_set_br_line` | function | `src/page_view.c:842` | `void pv_set_br_line(pv_view *v, int br_line)` |
| `pv_set_color` | function | `src/page_view.c:567` | `void pv_set_color(pv_view *v, int fg_rgb)` |
| `pv_set_cont_box` | function | `src/page_view.c:707` | `void pv_set_cont_box(pv_view *v, int cont_box_id)` |
| `pv_set_cont_item` | function | `src/page_view.c:729` | `void pv_set_cont_item(pv_view *v, int cont_item)` |
| `pv_set_container` | function | `src/page_view.c:667` | `void pv_set_container(pv_view *v, int cont_id, int cont_display,                       int cont_g...` |
| `pv_set_emphasis` | function | `src/page_view.c:555` | `void pv_set_emphasis(pv_view *v, int bold, int italic)` |
| `pv_set_flex` | function | `src/page_view.c:711` | `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis,                  int...` |
| `pv_set_flex_mauto` | function | `src/page_view.c:723` | `void pv_set_flex_mauto(pv_view *v, int mauto)` |
| `pv_set_float` | function | `src/page_view.c:745` | `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear,                 int ...` |
| `pv_set_float_w` | function | `src/page_view.c:734` | `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box,                     ...` |
| `pv_set_grad_text` | function | `src/page_view.c:588` | `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4)` |
| `pv_set_grid` | function | `src/page_view.c:693` | `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span)` |
| `pv_set_grid_area` | function | `src/page_view.c:686` | `void pv_set_grid_area(pv_view *v, int row_start, int col_start)` |
| `pv_set_grid_rows` | function | `src/page_view.c:703` | `void pv_set_grid_rows(pv_view *v, int grid_rows)` |
| `pv_set_indent` | function | `src/page_view.c:562` | `void pv_set_indent(pv_view *v, int indent)` |
| `pv_set_input_checked` | function | `src/page_view.c:847` | `void pv_set_input_checked(pv_view *v, int checked)` |
| `pv_set_input_extent` | function | `src/page_view.c:852` | `void pv_set_input_extent(pv_view *v, int cols, int rows)` |
| `pv_set_input_placeholder` | function | `src/page_view.c:859` | `void pv_set_input_placeholder(pv_view *v, int ph_color)` |
| `pv_set_input_select_opts` | function | `src/page_view.c:901` | `void pv_set_input_select_opts(pv_view *v, const char *select_opts)` |
| `pv_set_justify_self` | function | `src/page_view.c:832` | `void pv_set_justify_self(pv_view *v, int justify_self)` |
| `pv_set_node_id` | function | `src/page_view.c:803` | `void pv_set_node_id(pv_view *v, dom_node_id node_id)` |
| `pv_set_oof` | function | `src/page_view.c:827` | `void pv_set_oof(pv_view *v, int oof)` |
| `pv_set_own_box` | function | `src/page_view.c:813` | `void pv_set_own_box(pv_view *v, int box_id)` |
| `pv_set_replaced_valign` | function | `src/page_view.c:818` | `void pv_set_replaced_valign(pv_view *v, const css_style *cs)` |
| `pv_set_row_span` | function | `src/page_view.c:682` | `void pv_set_row_span(pv_view *v, int row_span)` |
| `pv_set_text_ext` | function | `src/page_view.c:606` | `void pv_set_text_ext(pv_view *v, const pv_text_ext *e)` |
| `pv_set_text_style` | function | `src/page_view.c:577` | `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs,                 ...` |
| `pv_set_ua_tag` | function | `src/page_view.c:797` | `void pv_set_ua_tag(pv_view *v, int ua_tag)` |
| `pv_settle_weights` | function | `src/page_view.c:596` | `void pv_settle_weights(pv_view *v)` |
| `pv_svg_append_root_attrs` | function | `src/page_view.c:864` | `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs,                ...` |
| `roman_marker` | function | `src/page_view.c:1015` | `static void roman_marker(int n, int upper, char *out, size_t cap)` |
| `round_font` | function | `src/page_view.c:34` | `int round_font(double units)` |
| `run_init_common` | function | `src/page_view.c:128` | `static void run_init_common(pv_run *r)` |
| `spans_whole_group` | function | `src/page_view.c:1218` | `static int spans_whole_group(const lxb_dom_node_t *cell)` |
| `style_media` | function | `src/page_view.c:1422` | `static const char *style_media(const lxb_dom_node_t *n, size_t *len)` |
| `style_single_text` | function | `src/page_view.c:1385` | `static const char *style_single_text(const lxb_dom_node_t *n, size_t *len)` |
| `table_cell_slot` | function | `src/page_view.c:1270` | `int table_cell_slot(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, pv_...` |
| `table_columns` | function | `src/page_view.c:1374` | `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr)` |
| `table_is_its_row` | function | `src/page_view.c:1213` | `static int table_is_its_row(const lxb_dom_node_t *table, const pv_flow_reg *fr)` |
| `table_next_row` | function | `src/page_view.c:1198` | `static const lxb_dom_node_t *table_next_row(const lxb_dom_node_t *table,                         ...` |
| `table_scan` | function | `src/page_view.c:1231` | `static int table_scan(const lxb_dom_node_t *table, pv_ptrmap *pos, const pv_flow_reg *fr,        ...` |
| `tree_has_q` | function | `src/page_view.c:1715` | `static int tree_has_q(const lxb_dom_node_t *root)` |
| `utf8_encode` | function | `src/page_view.c:67` | `static size_t utf8_encode(unsigned int cp, char *out)` |
| `utf8_sanitized_dup` | function | `src/page_view.c:80` | `static char *utf8_sanitized_dup(const char *s)` |
| `FREEDOM_PAGE_VIEW_INTERNAL_H` | macro | `src/page_view_internal.h:7` | `#define FREEDOM_PAGE_VIEW_INTERNAL_H` |
| `PV_ATOM_SPACE_MAX` | macro | `src/page_view_internal.h:217` | `#define PV_ATOM_SPACE_MAX` |
| `PV_BORDER_MEDIUM` | macro | `src/page_view_internal.h:871` | `#define PV_BORDER_MEDIUM` |
| `PV_CELL_NESTED` | macro | `src/page_view_internal.h:476` | `#define PV_CELL_NESTED` |
| `PV_CELL_RICH` | macro | `src/page_view_internal.h:477` | `#define PV_CELL_RICH` |
| `PV_COLOR_TOKEN_MAX` | macro | `src/page_view_internal.h:95` | `#define PV_COLOR_TOKEN_MAX` |
| `PV_COMPUTED_KEEP` | macro | `src/page_view_internal.h:508` | `#define PV_COMPUTED_KEEP` |
| `PV_CQ_NODES_MAX` | macro | `src/page_view_internal.h:384` | `#define PV_CQ_NODES_MAX` |
| `PV_DARK_CANVAS` | macro | `src/page_view_internal.h:704` | `#define PV_DARK_CANVAS` |
| `PV_DARK_FACE` | macro | `src/page_view_internal.h:707` | `#define PV_DARK_FACE` |
| `PV_DARK_LINK` | macro | `src/page_view_internal.h:706` | `#define PV_DARK_LINK` |
| `PV_DARK_TEXT` | macro | `src/page_view_internal.h:705` | `#define PV_DARK_TEXT` |
| `PV_FONT_CHAIN_MAX` | macro | `src/page_view_internal.h:67` | `#define PV_FONT_CHAIN_MAX` |
| `PV_FONT_REL_MAX` | macro | `src/page_view_internal.h:61` | `#define PV_FONT_REL_MAX` |
| `PV_FONT_REL_MIN` | macro | `src/page_view_internal.h:60` | `#define PV_FONT_REL_MIN` |
| `PV_FRAME_URL_MAX` | macro | `src/page_view_internal.h:434` | `#define PV_FRAME_URL_MAX` |
| `PV_MAX_BOXES` | macro | `src/page_view_internal.h:112` | `#define PV_MAX_BOXES` |
| `PV_MAX_DIM` | macro | `src/page_view_internal.h:55` | `#define PV_MAX_DIM` |
| `PV_MAX_GRID_COLS` | macro | `src/page_view_internal.h:103` | `#define PV_MAX_GRID_COLS` |
| `PV_MAX_INLINE_ROW_ITEMS` | macro | `src/page_view_internal.h:420` | `#define PV_MAX_INLINE_ROW_ITEMS` |
| `PV_MAX_ROW_SPAN` | macro | `src/page_view_internal.h:104` | `#define PV_MAX_ROW_SPAN` |
| `PV_MAX_STYLE_BYTES` | macro | `src/page_view_internal.h:482` | `#define PV_MAX_STYLE_BYTES` |
| `PV_NODE_MAP_INIT_CAP` | macro | `src/page_view_internal.h:83` | `#define PV_NODE_MAP_INIT_CAP` |
| `PV_ROW_WRAPPERS` | macro | `src/page_view_internal.h:419` | `#define PV_ROW_WRAPPERS` |
| `PV_STYLE_RESERVE_MAX` | macro | `src/page_view_internal.h:388` | `#define PV_STYLE_RESERVE_MAX` |
| `PV_STYLE_RETIRE_MAX` | macro | `src/page_view_internal.h:335` | `#define PV_STYLE_RETIRE_MAX` |
| `PV_SVG_MARKUP_DEPTH` | macro | `src/page_view_internal.h:796` | `#define PV_SVG_MARKUP_DEPTH` |
| `PV_TEXTLESS_DEPTH_MAX` | macro | `src/page_view_internal.h:424` | `#define PV_TEXTLESS_DEPTH_MAX` |
| `PV_UA_BUTTON_EDGE` | macro | `src/page_view_internal.h:701` | `#define PV_UA_BUTTON_EDGE` |
| `PV_UA_BUTTON_FACE` | macro | `src/page_view_internal.h:700` | `#define PV_UA_BUTTON_FACE` |
| `PV_UA_BUTTON_RADIUS` | macro | `src/page_view_internal.h:702` | `#define PV_UA_BUTTON_RADIUS` |
| `PV_UA_COLOR_H` | macro | `src/page_view_internal.h:714` | `#define PV_UA_COLOR_H` |
| `PV_UA_COLOR_W` | macro | `src/page_view_internal.h:713` | `#define PV_UA_COLOR_W` |
| `PV_UA_FIELD_RADIUS` | macro | `src/page_view_internal.h:715` | `#define PV_UA_FIELD_RADIUS` |
| `PV_UA_LINK_MARK` | macro | `src/page_view_internal.h:711` | `#define PV_UA_LINK_MARK` |
| `PV_UA_TEXT_MARK` | macro | `src/page_view_internal.h:710` | `#define PV_UA_TEXT_MARK` |
| `acquire_page_sheet` | function | `src/page_view_internal.h:814` | `shc_sheet *acquire_page_sheet(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, int...` |
| `address` | function | `src/page_view_internal.h:115` | `* registry accepts must be one the solver can address (include/box_tree.h). */ _Static_assert(PV_MAX_BOXES <=...` |
| `annotate_flow_run` | function | `src/page_view_internal.h:640` | `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const pv_cont_info *cont, const...` |
| `annotate_replaced_run` | function | `src/page_view_internal.h:854` | `void annotate_replaced_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, pv_cont_info *cont, const...` |
| `append_hidden_controls` | function | `src/page_view_internal.h:882` | `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache...` |
| `apply_css_replaced_size` | function | `src/page_view_internal.h:742` | `void apply_css_replaced_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih);` |
| `attr_dup` | function | `src/page_view_internal.h:818` | `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen);` |
| `bg_from_inline` | function | `src/page_view_internal.h:880` | `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block, const css_sheet *sheet, pv_style_cache *cache);` |
| `box_reg_find` | function | `src/page_view_internal.h:648` | `int box_reg_find(const pv_box_reg *r, const lxb_dom_node_t *node);` |
| `box_reg_free` | function | `src/page_view_internal.h:647` | `void box_reg_free(pv_box_reg *r);` |
| `box_reg_has` | function | `src/page_view_internal.h:646` | `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node);` |
| `box_reg_id` | function | `src/page_view_internal.h:649` | `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px);` |
| `box_reg_id_ex` | function | `src/page_view_internal.h:736` | `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px, const css_sheet...` |
| `boxdef_from_style` | function | `src/page_view_internal.h:630` | `void boxdef_from_style(pv_box_def *d, const css_style *cs);` |
| `cached_element_style_ref` | function | `src/page_view_internal.h:722` | `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `cap` | function | `src/page_view_internal.h:772` | `* depth cap (the caller then keeps n's own run). */ int has_flow_content(const lxb_dom_node_t *n, const...` |
| `causes_block_break` | function | `src/page_view_internal.h:614` | `int causes_block_break(lxb_tag_id_t t, css_display display);` |
| `cell_content_align` | function | `src/page_view_internal.h:842` | `int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache);` |
| `cell_has_nested_table` | function | `src/page_view_internal.h:838` | `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr);` |
| `cell_is_grid_item` | function | `src/page_view_internal.h:844` | `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base, pv_flow_reg *fr);` |
| `cell_is_walked` | function | `src/page_view_internal.h:843` | `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr);` |
| `cell_span_attr` | function | `src/page_view_internal.h:839` | `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, int max);` |
| `chain` | type_alias | `src/page_view_internal.h:307` | `typedef struct pv_var_node { cvr_chain chain;` |
| `child` | function | `src/page_view_internal.h:123` | `* child (NULL = anonymous item: text directly inside the container);` |
| `clears_floats` | function | `src/page_view_internal.h:667` | `int clears_floats(const css_style *cs);` |
| `col_free_share` | function | `src/page_view_internal.h:759` | `int col_free_share(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache, int...` |
| `collapse_ws` | function | `src/page_view_internal.h:799` | `char *collapse_ws(const char *s, size_t n);` |
| `collect_page_css` | function | `src/page_view_internal.h:866` | `char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, size_t *outlen);` |
| `collect_root_scope` | function | `src/page_view_internal.h:813` | `char *collect_root_scope(lxb_dom_node_t *root);` |
| `collect_text` | function | `src/page_view_internal.h:822` | `char *collect_text(const lxb_dom_node_t *el);` |
| `cols` | type_alias | `src/page_view_internal.h:125` | `typedef struct pv_cont_info { int id, display, gap, justify, cols;` |
| `cont_reg_free` | function | `src/page_view_internal.h:634` | `void cont_reg_free(pv_container_reg *reg);` |
| `cont_reg_init` | function | `src/page_view_internal.h:633` | `int cont_reg_init(pv_container_reg *reg, size_t cap);` |
| `container_id` | function | `src/page_view_internal.h:635` | `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node);` |
| `control_chars` | function | `src/page_view_internal.h:825` | `int control_chars(lxb_dom_element_t *el, const char *name);` |
| `control_lock` | function | `src/page_view_internal.h:824` | `int control_lock(lxb_dom_element_t *el);` |
| `css_has_boxdeco` | function | `src/page_view_internal.h:632` | `int css_has_boxdeco(const css_style *cs);` |
| `css_has_hbox` | function | `src/page_view_internal.h:626` | `int css_has_hbox(const css_style *cs);` |
| `css_hbox_resolve` | function | `src/page_view_internal.h:628` | `void css_hbox_resolve(const css_style *cs, pv_box_info *out);` |
| `css_inline_boxdeco` | function | `src/page_view_internal.h:764` | `int css_inline_boxdeco(const css_style *cs);` |
| `css_replaced_h_fixed` | function | `src/page_view_internal.h:744` | `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `css_to_fx_justify` | function | `src/page_view_internal.h:755` | `int css_to_fx_justify(css_justify j);` |
| `describe_control` | function | `src/page_view_internal.h:826` | `int describe_control(lxb_dom_element_t *el, lxb_tag_id_t tag, const lxb_dom_node_t *node, pv_input_type *out_type...` |
| `dup_n` | function | `src/page_view_internal.h:513` | `char *dup_n(const char *s, size_t n);` |
| `element_is_content_leaf` | function | `src/page_view_internal.h:779` | `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `find_body` | function | `src/page_view_internal.h:809` | `lxb_dom_node_t *find_body(lxb_dom_node_t *root);` |
| `flex_column_flows_as_block` | function | `src/page_view_internal.h:757` | `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache...` |
| `font_color_attr` | function | `src/page_view_internal.h:622` | `int font_color_attr(lxb_dom_element_t *el);` |
| `form_for` | function | `src/page_view_internal.h:820` | `int form_for(const form_table *ft, const lxb_dom_node_t *n, const lxb_dom_node_t *base);` |
| `form_rec` | struct | `src/page_view_internal.h:447` | `` |
| `form_table` | struct | `src/page_view_internal.h:453` | `` |
| `forms_add` | function | `src/page_view_internal.h:819` | `int forms_add(form_table *ft, const lxb_dom_node_t *node);` |
| `forms_free` | function | `src/page_view_internal.h:817` | `void forms_free(form_table *ft);` |
| `gap_clear_of` | function | `src/page_view_internal.h:598` | `int gap_clear_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `generates_box_style` | function | `src/page_view_internal.h:612` | `int generates_box_style(lxb_tag_id_t t, const css_style *cs);` |
| `heading_level` | function | `src/page_view_internal.h:618` | `int heading_level(lxb_tag_id_t t);` |
| `id` | function | `src/page_view_internal.h:147` | `* group id (-1 = the nearest IS the outermost: single-level float, the * painter's old path);` |
| `ignored` | function | `src/page_view_internal.h:94` | `* color and is ignored (fail closed). */ #define PV_COLOR_TOKEN_MAX 64u /* --- author flex/grid container layout...` |
| `in_boilerplate_subtree` | function | `src/page_view_internal.h:852` | `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);` |
| `in_closed_details_subtree` | function | `src/page_view_internal.h:853` | `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);` |
| `in_collected_cell` | function | `src/page_view_internal.h:846` | `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base, pv_flow_reg *fr);` |
| `in_hidden_subtree` | function | `src/page_view_internal.h:849` | `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...` |
| `in_skipped_subtree` | function | `src/page_view_internal.h:620` | `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, int js_enabled);` |
| `inherited_text_color` | function | `src/page_view_internal.h:730` | `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);` |
| `is_block_like` | function | `src/page_view_internal.h:594` | `int is_block_like(lxb_tag_id_t t, css_display display);` |
| `is_block_like_style` | function | `src/page_view_internal.h:611` | `int is_block_like_style(lxb_tag_id_t t, const css_style *cs);` |
| `is_block_tag` | function | `src/page_view_internal.h:593` | `int is_block_tag(lxb_tag_id_t t);` |
| `is_inline_container_style` | function | `src/page_view_internal.h:732` | `int is_inline_container_style(const css_style *cs);` |
| `is_layout_container` | function | `src/page_view_internal.h:762` | `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache);` |
| `is_layout_item` | function | `src/page_view_internal.h:761` | `int is_layout_item(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `is_mono_tag` | function | `src/page_view_internal.h:613` | `int is_mono_tag(lxb_tag_id_t t);` |
| `is_out_of_flow` | function | `src/page_view_internal.h:595` | `int is_out_of_flow(const css_style *cs);` |
| `it` | function | `src/page_view_internal.h:325` | `* that stretch to it (Flexbox 9.8 rule 1);` |
| `item_ordinal` | function | `src/page_view_internal.h:623` | `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item);` |
| `li_is_list_item` | function | `src/page_view_internal.h:765` | `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet, pv_style_cache *cache);` |
| `link_cont_chain` | function | `src/page_view_internal.h:636` | `void link_cont_chain(pv_container_reg *reg, pv_item_track *tr, const pv_cont_info *cont);` |
| `link_table_cont` | function | `src/page_view_internal.h:638` | `void link_table_cont(pv_container_reg *reg, pv_item_track *tr, int cid, const pv_cont_info *cont);` |
| `list_marker` | function | `src/page_view_internal.h:830` | `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style, char *out, size_t cap);` |
| `mb` | type_alias | `src/page_view_internal.h:222` | `typedef struct pv_box_info { int l, r, w, center, mt, mb;` |
| `media_has_source` | function | `src/page_view_internal.h:778` | `int media_has_source(const lxb_dom_node_t *n);` |
| `mono_generic_size` | function | `src/page_view_internal.h:756` | `void mono_generic_size(const pv_text_ext *ext, int *font_scale);` |
| `nearest_ancestor_content_width` | function | `src/page_view_internal.h:746` | `int nearest_ancestor_content_width(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...` |
| `nearest_ancestor_definite_height` | function | `src/page_view_internal.h:751` | `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...` |
| `nearest_row` | function | `src/page_view_internal.h:835` | `const lxb_dom_node_t *nearest_row(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);` |
| `nearest_table` | function | `src/page_view_internal.h:833` | `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);` |
| `node_next` | function | `src/page_view_internal.h:589` | `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root);` |
| `node_tag` | function | `src/page_view_internal.h:619` | `lxb_tag_id_t node_tag(const lxb_dom_node_t *n);` |
| `oof_line` | struct | `src/page_view_internal.h:276` | `` |
| `oof_line_step` | function | `src/page_view_internal.h:669` | `int oof_line_step(oof_line *o, int oof, int *pending_break, const lxb_dom_node_t **prev_block);` |
| `out` | function | `src/page_view_internal.h:794` | `* attributes and display:none descendants left out (src/pv_svg_markup.c). NULL past * SV_MAX_INPUT /...` |
| `parent_is_author_container` | function | `src/page_view_internal.h:734` | `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);` |
| `parent_is_table_internal` | function | `src/page_view_internal.h:837` | `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr);` |
| `parse_dim` | function | `src/page_view_internal.h:801` | `int parse_dim(const lxb_char_t *s, size_t len);` |
| `parse_pct_attr` | function | `src/page_view_internal.h:754` | `int parse_pct_attr(const lxb_char_t *s, size_t len);` |
| `pending` | type_alias | `src/page_view_internal.h:276` | `typedef struct oof_line { int in, pending;` |
| `pre_ancestor` | function | `src/page_view_internal.h:615` | `int pre_ancestor(const lxb_dom_node_t *n);` |
| `pseudo_box_reg` | function | `src/page_view_internal.h:651` | `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double font_px);` |
| `pseudo_generates_box` | function | `src/page_view_internal.h:656` | `int pseudo_generates_box(const css_style *ps);` |
| `pseudo_inline_box` | function | `src/page_view_internal.h:658` | `int pseudo_inline_box(const css_style *ps);` |
| `pseudo_inline_reg` | function | `src/page_view_internal.h:654` | `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double...` |
| `pseudo_is_block` | function | `src/page_view_internal.h:665` | `int pseudo_is_block(const css_style *ps);` |
| `pseudo_is_oof` | function | `src/page_view_internal.h:657` | `int pseudo_is_oof(const css_style *ps);` |
| `pseudo_key` | function | `src/page_view_internal.h:666` | `const void *pseudo_key(const lxb_dom_node_t *el, int which);` |
| `pseudo_text_ext` | function | `src/page_view_internal.h:662` | `void pseudo_text_ext(pv_text_ext *e, const css_style *ps);` |
| `pseudo_text_style` | function | `src/page_view_internal.h:663` | `void pseudo_text_style(const css_style *ps, int ctx_color, int ctx_bold, int ctx_italic, int *color, int *bold, int...` |
| `pv_after_pending` | struct | `src/page_view_internal.h:258` | `` |
| `pv_box_info` | struct | `src/page_view_internal.h:222` | `` |
| `pv_box_reg` | struct | `src/page_view_internal.h:281` | `` |
| `pv_cached_font_px` | function | `src/page_view_internal.h:716` | `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node);` |
| `pv_cached_line_scale` | function | `src/page_view_internal.h:717` | `int pv_cached_line_scale(const pv_style_cache *cache, const lxb_dom_node_t *node);` |
| `pv_cached_style` | function | `src/page_view_internal.h:874` | `css_style *pv_cached_style(pv_style_cache *cache, const lxb_dom_node_t *node);` |
| `pv_cached_vars` | function | `src/page_view_internal.h:861` | `const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n);` |
| `pv_clear_gap` | struct | `src/page_view_internal.h:602` | `` |
| `pv_clear_gap_enter` | function | `src/page_view_internal.h:610` | `void pv_clear_gap_enter(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *n, int clear);` |
| `pv_clear_gap_leave` | function | `src/page_view_internal.h:608` | `void pv_clear_gap_leave(pv_clear_gap *g, pv_view *v, const lxb_dom_node_t *n);` |
| `pv_clear_pass` | function | `src/page_view_internal.h:520` | `int pv_clear_pass(pv_view *v, const pv_node_map *map);` |
| `pv_cnt_attr_ctx` | struct | `src/page_view_internal.h:492` | `` |
| `pv_col_widths` | function | `src/page_view_internal.h:877` | `void pv_col_widths(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_collapse_pass` | function | `src/page_view_internal.h:879` | `void pv_collapse_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_computed` | struct | `src/page_view_internal.h:499` | `` |
| `pv_cont_info` | struct | `src/page_view_internal.h:125` | `` |
| `pv_container_reg` | struct | `src/page_view_internal.h:239` | `` |
| `pv_control_frame_cleared` | function | `src/page_view_internal.h:629` | `int pv_control_frame_cleared(const css_style *cs);` |
| `pv_counters_pass` | function | `src/page_view_internal.h:868` | `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_deep_text_oof_before` | function | `src/page_view_internal.h:767` | `int pv_deep_text_oof_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_def_h` | struct | `src/page_view_internal.h:316` | `` |
| `pv_element_has_before` | function | `src/page_view_internal.h:769` | `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_flow_reg` | struct | `src/page_view_internal.h:426` | `` |
| `pv_flow_reg` | struct | `src/page_view_internal.h:464` | `` |
| `pv_frame_marked` | function | `src/page_view_internal.h:800` | `int pv_frame_marked(const lxb_dom_node_t *n);` |
| `pv_free` | function | `src/page_view_internal.h:588` | `void pv_free(pv_view *v);` |
| `pv_gen` | struct | `src/page_view_internal.h:673` | `` |
| `pv_generates_items` | function | `src/page_view_internal.h:733` | `int pv_generates_items(const css_style *cs);` |
| `pv_inherited_color` | function | `src/page_view_internal.h:724` | `int pv_inherited_color(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_item_track` | struct | `src/page_view_internal.h:208` | `` |
| `pv_keep_data` | function | `src/page_view_internal.h:865` | `void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d);` |
| `pv_lift_style` | function | `src/page_view_internal.h:863` | `char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen);` |
| `pv_link_table` | function | `src/page_view_internal.h:592` | `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *ids);` |
| `pv_mauto_of` | function | `src/page_view_internal.h:627` | `int pv_mauto_of(const css_style *cs);` |
| `pv_motion_elements` | function | `src/page_view_internal.h:591` | `void pv_motion_elements(pv_view *v, const pv_style_cache *cache, const pv_node_map *ids, const css_sheet *sheet);` |
| `pv_new` | function | `src/page_view_internal.h:523` | `pv_view *pv_new(void);` |
| `pv_node_map` | struct | `src/page_view_internal.h:85` | `` |
| `pv_node_map_build` | function | `src/page_view_internal.h:521` | `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root, const pv_node_ids *ids);` |
| `pv_node_map_free` | function | `src/page_view_internal.h:517` | `void pv_node_map_free(pv_node_map *m);` |
| `pv_parent_element` | function | `src/page_view_internal.h:720` | `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el);` |
| `pv_placeholder_color` | function | `src/page_view_internal.h:584` | `int pv_placeholder_color(const css_style *ph);` |
| `pv_ptrmap` | struct | `src/page_view_internal.h:77` | `` |
| `pv_ptrmap_free` | function | `src/page_view_internal.h:516` | `void pv_ptrmap_free(pv_ptrmap *m);` |
| `pv_ptrmap_get` | function | `src/page_view_internal.h:514` | `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out);` |
| `pv_ptrmap_put` | function | `src/page_view_internal.h:515` | `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v);` |
| `pv_root_els` | struct | `src/page_view_internal.h:438` | `` |
| `pv_root_insets` | function | `src/page_view_internal.h:859` | `void pv_root_insets(const css_style *body, int out[4]);` |
| `pv_scheme_init` | function | `src/page_view_internal.h:712` | `void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark);` |
| `pv_set_bgcolor` | function | `src/page_view_internal.h:540` | `void pv_set_bgcolor(pv_view *v, int bg_rgb);` |
| `pv_set_block_id` | function | `src/page_view_internal.h:572` | `void pv_set_block_id(pv_view *v, int block_id);` |
| `pv_set_block_node` | function | `src/page_view_internal.h:578` | `void pv_set_block_node(pv_view *v, dom_node_id id);` |
| `pv_set_box` | function | `src/page_view_internal.h:565` | `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);` |
| `pv_set_box_maxw` | function | `src/page_view_internal.h:569` | `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);` |
| `pv_set_box_pct` | function | `src/page_view_internal.h:567` | `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);` |
| `pv_set_br_line` | function | `src/page_view_internal.h:579` | `void pv_set_br_line(pv_view *v, int br_line);` |
| `pv_set_color` | function | `src/page_view_internal.h:539` | `void pv_set_color(pv_view *v, int fg_rgb);` |
| `pv_set_cont_box` | function | `src/page_view_internal.h:553` | `void pv_set_cont_box(pv_view *v, int cont_box_id);` |
| `pv_set_cont_item` | function | `src/page_view_internal.h:557` | `void pv_set_cont_item(pv_view *v, int cont_item);` |
| `pv_set_container` | function | `src/page_view_internal.h:546` | `void pv_set_container(pv_view *v, int cont_id, int cont_display, int cont_gap, int cont_justify, int cont_cols, int...` |
| `pv_set_emphasis` | function | `src/page_view_internal.h:537` | `void pv_set_emphasis(pv_view *v, int bold, int italic);` |
| `pv_set_flex` | function | `src/page_view_internal.h:554` | `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...` |
| `pv_set_flex_mauto` | function | `src/page_view_internal.h:556` | `void pv_set_flex_mauto(pv_view *v, int mauto);` |
| `pv_set_float` | function | `src/page_view_internal.h:560` | `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...` |
| `pv_set_float_w` | function | `src/page_view_internal.h:558` | `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...` |
| `pv_set_grid` | function | `src/page_view_internal.h:551` | `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);` |
| `pv_set_grid_area` | function | `src/page_view_internal.h:550` | `void pv_set_grid_area(pv_view *v, int row_start, int col_start);` |
| `pv_set_grid_rows` | function | `src/page_view_internal.h:552` | `void pv_set_grid_rows(pv_view *v, int grid_rows);` |
| `pv_set_indent` | function | `src/page_view_internal.h:538` | `void pv_set_indent(pv_view *v, int indent);` |
| `pv_set_input_checked` | function | `src/page_view_internal.h:580` | `void pv_set_input_checked(pv_view *v, int checked);` |
| `pv_set_input_placeholder` | function | `src/page_view_internal.h:581` | `void pv_set_input_placeholder(pv_view *v, int ph_color);` |
| `pv_set_input_select_opts` | function | `src/page_view_internal.h:585` | `void pv_set_input_select_opts(pv_view *v, const char *select_opts);` |
| `pv_set_justify_self` | function | `src/page_view_internal.h:577` | `void pv_set_justify_self(pv_view *v, int justify_self);` |
| `pv_set_node_id` | function | `src/page_view_internal.h:571` | `void pv_set_node_id(pv_view *v, dom_node_id node_id);` |
| `pv_set_oof` | function | `src/page_view_internal.h:574` | `void pv_set_oof(pv_view *v, int oof);` |
| `pv_set_own_box` | function | `src/page_view_internal.h:573` | `void pv_set_own_box(pv_view *v, int box_id);` |
| `pv_set_replaced_valign` | function | `src/page_view_internal.h:576` | `void pv_set_replaced_valign(pv_view *v, const css_style *cs);` |
| `pv_set_row_span` | function | `src/page_view_internal.h:549` | `void pv_set_row_span(pv_view *v, int row_span);` |
| `pv_set_strut` | function | `src/page_view_internal.h:719` | `void pv_set_strut(pv_view *v, const lxb_dom_node_t *text, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_set_text_ext` | function | `src/page_view_internal.h:543` | `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);` |
| `pv_set_text_style` | function | `src/page_view_internal.h:541` | `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);` |
| `pv_set_ua_tag` | function | `src/page_view_internal.h:570` | `void pv_set_ua_tag(pv_view *v, int ua_tag);` |
| `pv_settle_weights` | function | `src/page_view_internal.h:545` | `void pv_settle_weights(pv_view *v);` |
| `pv_slot` | struct | `src/page_view_internal.h:840` | `` |
| `pv_style_cache` | struct | `src/page_view_internal.h:337` | `` |
| `pv_style_cache_free` | function | `src/page_view_internal.h:697` | `void pv_style_cache_free(pv_style_cache *c);` |
| `pv_style_cache_init` | function | `src/page_view_internal.h:696` | `int pv_style_cache_init(pv_style_cache *c);` |
| `pv_style_cache_reserve` | function | `src/page_view_internal.h:698` | `void pv_style_cache_reserve(pv_style_cache *c, size_t n);` |
| `pv_svg_append_root_attrs` | function | `src/page_view_internal.h:582` | `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);` |
| `pv_table_spacing` | function | `src/page_view_internal.h:721` | `int pv_table_spacing(const css_style *cs);` |
| `pv_text_ext_merge` | function | `src/page_view_internal.h:625` | `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs);` |
| `pv_text_ext_reset` | function | `src/page_view_internal.h:624` | `void pv_text_ext_reset(pv_text_ext *e);` |
| `pv_var_node` | struct | `src/page_view_internal.h:307` | `` |
| `resolve_context` | function | `src/page_view_internal.h:781` | `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, const char **href...` |
| `root_els_match` | function | `src/page_view_internal.h:812` | `int root_els_match(void *ctx, const css_sel *sel);` |
| `root_style_dup` | function | `src/page_view_internal.h:811` | `char *root_style_dup(const pv_root_els *roots);` |
| `round_font` | function | `src/page_view_internal.h:512` | `int round_font(double units);` |
| `srcset_best_url` | function | `src/page_view_internal.h:802` | `void srcset_best_url(const lxb_char_t *srcset, size_t len, int slot_width, const char **out, size_t *out_len);` |
| `srcset_first_url` | function | `src/page_view_internal.h:807` | `void srcset_first_url(const lxb_char_t *srcset, size_t len, const char **out, size_t *out_len);` |
| `srcset_slot_width` | function | `src/page_view_internal.h:805` | `int srcset_slot_width(const lxb_char_t *sizes, size_t slen, int viewport_w);` |
| `subtree_has_own_text` | function | `src/page_view_internal.h:775` | `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...` |
| `subtree_is_oof` | function | `src/page_view_internal.h:740` | `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `svg_css_paint_attrs` | function | `src/page_view_internal.h:728` | `void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, char *out, size_t cap);` |
| `table_cell_slot` | function | `src/page_view_internal.h:841` | `int table_cell_slot(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, pv_slot *out);` |
| `table_columns` | function | `src/page_view_internal.h:848` | `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr);` |
| `text_node_is_blank` | function | `src/page_view_internal.h:616` | `int text_node_is_blank(const lxb_dom_node_t *c);` |
| `them` | function | `src/page_view_internal.h:212` | `* them (PV_BR_ATOM_SPACE);` |
| `ua_field_background` | function | `src/page_view_internal.h:631` | `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color);` |
| `within` | function | `src/page_view_internal.h:694` | `* within (NULL = anywhere), emits the ::after nobody else did. */ pv_status pv_gen_leave(pv_gen *g, const...` |
| `pe_build_path` | function | `src/pdf_export.c:91` | `pe_status pe_build_path(const char *dir, const char *title, char *out, size_t outsz)` |
| `pe_build_path_ext` | function | `src/pdf_export.c:66` | `pe_status pe_build_path_ext(const char *dir, const char *title, const char *ext,                 ...` |
| `pe_paginate` | function | `src/pdf_export.c:95` | `size_t pe_paginate(const double *tops, const double *heights, size_t n,                    double...` |
| `pe_safe_basename` | function | `src/pdf_export.c:25` | `pe_status pe_safe_basename(const char *title, char *out, size_t outsz)` |
| `PT_LINE_CAP` | macro | `src/perf_trace.c:107` | `#define PT_LINE_CAP` |
| `cmp_u64` | function | `src/perf_trace.c:71` | `static int cmp_u64(const void *a, const void *b)` |
| `pt_count` | function | `src/perf_trace.c:35` | `size_t pt_count(const pt_trace *t, pt_stage stage)` |
| `pt_elapsed_us` | function | `src/perf_trace.c:21` | `uint64_t pt_elapsed_us(uint64_t start_us, uint64_t end_us)` |
| `pt_format` | function | `src/perf_trace.c:109` | `size_t pt_format(const pt_trace *t, char *buf, size_t cap)` |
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
| `emit` | function | `src/prefetch.c:121` | `static void emit(pf_list *out, pf_kind kind, const char *val, size_t vlen)` |
| `is_name_char` | function | `src/prefetch.c:31` | `static int is_name_char(char c)` |
| `is_ws` | function | `src/prefetch.c:27` | `static int is_ws(char c)` |
| `js_ident_ch` | function | `src/prefetch.c:214` | `static int js_ident_ch(char c)` |
| `js_skip_string` | function | `src/prefetch.c:226` | `static size_t js_skip_string(const char *s, size_t i, size_t n)` |
| `js_skip_ws` | function | `src/prefetch.c:219` | `static size_t js_skip_ws(const char *s, size_t i, size_t n)` |
| `js_take_spec` | function | `src/prefetch.c:233` | `static void js_take_spec(const char *s, size_t i, size_t n,                          char (*out)[...` |
| `lower` | function | `src/prefetch.c:36` | `static int lower(int c)` |
| `pf_find_importmap` | function | `src/prefetch.c:494` | `int pf_find_importmap(const char *html, size_t len, size_t *start, size_t *n)` |
| `pf_follow_imports` | function | `src/prefetch.c:341` | `static void pf_follow_imports(pf_pool *p, const char *base, const char *body, size_t len)` |
| `pf_is_js` | function | `src/prefetch.c:319` | `static int pf_is_js(const char *url, const char *ctype)` |
| `pf_list_free` | function | `src/prefetch.c:203` | `void pf_list_free(pf_list *l)` |
| `pf_pool_add` | function | `src/prefetch.c:295` | `int pf_pool_add(pf_pool *p, const char *url)` |
| `pf_pool_finish` | function | `src/prefetch.c:554` | `void pf_pool_finish(pf_pool *p)` |
| `pf_pool_start` | function | `src/prefetch.c:397` | `int pf_pool_start(pf_pool *p, const char *const *urls, size_t nurls,                   pf_fetch_f...` |
| `pf_pool_start_page` | function | `src/prefetch.c:515` | `int pf_pool_start_page(pf_pool *p, const char *html, size_t len, const char *page_url,           ...` |
| `pf_pool_take` | function | `src/prefetch.c:455` | `int pf_pool_take(pf_pool *p, const char *url, int *rc, int *status,                  char **body,...` |
| `pf_pooled_fetch` | function | `src/prefetch.c:575` | `int pf_pooled_fetch(void *vctx, const char *method, const char *url,                     const ch...` |
| `pf_scan` | function | `src/prefetch.c:134` | `int pf_scan(const char *html, size_t len, pf_list *out)` |
| `pf_scan_imports` | function | `src/prefetch.c:248` | `size_t pf_scan_imports(const char *js, size_t len, char (*out)[PF_SPEC_MAX], size_t cap)` |
| `pf_url_cb` | function | `src/prefetch.c:327` | `static int pf_url_cb(void *ctx, const char *base, const char *ref, char *out, size_t outsz)` |
| `pf_url_shaped` | function | `src/prefetch.c:332` | `static int pf_url_shaped(const char *sp)` |
| `pf_worker` | function | `src/prefetch.c:357` | `static void *pf_worker(void *arg)` |
| `pool_start` | function | `src/prefetch.c:404` | `static int pool_start(pf_pool *p, const char *const *urls, const int *dests, size_t nurls,       ...` |
| `PREFS_MAGIC` | macro | `src/prefs.c:21` | `#define PREFS_MAGIC` |
| `_POSIX_C_SOURCE` | macro | `src/prefs.c:11` | `#define _POSIX_C_SOURCE` |
| `apply_kv` | function | `src/prefs.c:238` | `static void apply_kv(prefs_state *out, const char *key, long val)` |
| `bookmark_push` | function | `src/prefs.c:94` | `static prefs_status bookmark_push(prefs_state *p, const char *url, const char *title)` |
| `ci_contains` | function | `src/prefs.c:338` | `static int ci_contains(const char *s, const char *q)` |
| `ci_eq` | function | `src/prefs.c:324` | `static int ci_eq(char a, char b)` |
| `ci_starts` | function | `src/prefs.c:330` | `static int ci_starts(const char *s, const char *q)` |
| `history_push_back` | function | `src/prefs.c:112` | `static prefs_status history_push_back(prefs_state *p, const char *url)` |
| `prefs_bookmark_index` | function | `src/prefs.c:128` | `int prefs_bookmark_index(const prefs_state *p, const char *url)` |
| `prefs_bookmark_toggle` | function | `src/prefs.c:135` | `prefs_status prefs_bookmark_toggle(prefs_state *p, const char *url,                              ...` |
| `prefs_bookmarks_page` | function | `src/prefs.c:432` | `prefs_status prefs_bookmarks_page(const prefs_state *p, char **out, size_t *out_len)` |
| `prefs_format` | function | `src/prefs.c:186` | `prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len)` |
| `prefs_free` | function | `src/prefs.c:77` | `void prefs_free(prefs_state *p)` |
| `prefs_history_add` | function | `src/prefs.c:155` | `prefs_status prefs_history_add(prefs_state *p, const char *url)` |
| `prefs_init` | function | `src/prefs.c:67` | `void prefs_init(prefs_state *p)` |
| `prefs_parse` | function | `src/prefs.c:258` | `prefs_status prefs_parse(const char *text, size_t len, prefs_state *out)` |
| `prefs_suggest` | function | `src/prefs.c:368` | `int prefs_suggest(const prefs_state *p, const char *query,                   char *out, size_t ro...` |
| `sb_esc` | function | `src/prefs.c:411` | `static void sb_esc(sbuf *b, const char *s)` |
| `sb_link_item` | function | `src/prefs.c:424` | `static void sb_link_item(sbuf *b, const char *url, const char *label)` |
| `sb_put` | function | `src/prefs.c:393` | `static void sb_put(sbuf *b, const char *s, size_t n)` |
| `sb_str` | function | `src/prefs.c:408` | `static void sb_str(sbuf *b, const char *s)` |
| `sbuf` | struct | `src/prefs.c:391` | `` |
| `sugg_push` | function | `src/prefs.c:359` | `static void sugg_push(char *out, size_t row_len, int max_rows, int *n,                       cons...` |
| `title_clean` | function | `src/prefs.c:40` | `static char *title_clean(const char *src)` |
| `url_prefix_match` | function | `src/prefs.c:347` | `static int url_prefix_match(const char *url, const char *q)` |
| `url_valid` | function | `src/prefs.c:27` | `static int url_valid(const char *url)` |
| `PH_PER_MILLE_MAX` | macro | `src/pres_hints.c:9` | `#define PH_PER_MILLE_MAX` |
| `ph_align` | function | `src/pres_hints.c:54` | `static css_align ph_align(ph_attr_fn get, void *ctx)` |
| `ph_apply` | function | `src/pres_hints.c:212` | `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs)` |
| `ph_backdrop` | function | `src/pres_hints.c:153` | `static void ph_backdrop(css_style *cs, int color)` |
| `ph_bgcolor` | function | `src/pres_hints.c:94` | `static void ph_bgcolor(ph_attr_fn get, void *ctx, css_style *cs)` |
| `ph_cell_padding` | function | `src/pres_hints.c:302` | `void ph_cell_padding(int cellpad, css_style *cs)` |
| `ph_ci_eq` | function | `src/pres_hints.c:43` | `static int ph_ci_eq(const char *s, size_t len, const char *word)` |
| `ph_color` | function | `src/pres_hints.c:82` | `static int ph_color(ph_attr_fn get, void *ctx, const char *name)` |
| `ph_default_lp` | function | `src/pres_hints.c:148` | `static void ph_default_lp(css_style *cs, int *px, int slot, int v)` |
| `ph_frame` | function | `src/pres_hints.c:325` | `void ph_frame(int width, int style, int color, css_style *cs)` |
| `ph_hr` | function | `src/pres_hints.c:101` | `static void ph_hr(ph_attr_fn get, void *ctx, css_style *cs)` |
| `ph_iframe` | function | `src/pres_hints.c:136` | `static void ph_iframe(ph_attr_fn get, void *ctx, css_style *cs)` |
| `ph_is_heading` | function | `src/pres_hints.c:77` | `static int ph_is_heading(const char *tag)` |
| `ph_is_space` | function | `src/pres_hints.c:11` | `static int ph_is_space(char c)` |
| `ph_parse_dimension` | function | `src/pres_hints.c:15` | `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille)` |
| `ph_parse_nonneg` | function | `src/pres_hints.c:268` | `int ph_parse_nonneg(const char *s, size_t len, int *out)` |
| `ph_parse_valign` | function | `src/pres_hints.c:284` | `int ph_parse_valign(const char *s, size_t len)` |
| `ph_row_box` | function | `src/pres_hints.c:340` | `void ph_row_box(css_style *cs)` |
| `ph_t7` | function | `src/pres_hints.c:169` | `static int ph_t7(int rgb, int percent)` |
| `ph_table_border` | function | `src/pres_hints.c:312` | `int ph_table_border(ph_attr_fn get, void *ctx, int *color)` |
| `ph_table_cellpadding` | function | `src/pres_hints.c:294` | `int ph_table_cellpadding(ph_attr_fn get, void *ctx)` |
| `ph_top_layer` | function | `src/pres_hints.c:174` | `void ph_top_layer(css_style *cs, ph_top kind, int em, const css_style *backdrop)` |
| `ph_width` | function | `src/pres_hints.c:65` | `static void ph_width(ph_attr_fn get, void *ctx, css_style *cs)` |
| `PROFILE_KEYFILE_LEN` | macro | `src/profile.c:27` | `#define PROFILE_KEYFILE_LEN` |
| `_POSIX_C_SOURCE` | macro | `src/profile.c:11` | `#define _POSIX_C_SOURCE` |
| `join_path` | function | `src/profile.c:29` | `static int join_path(const profile_ctx *ctx, const char *name,                      char *out, si...` |
| `keyfile_create` | function | `src/profile.c:36` | `static profile_status keyfile_create(const char *dir, const char *path,                          ...` |
| `map_ds` | function | `src/profile.c:98` | `static profile_status map_ds(ds_status ds)` |
| `profile_close` | function | `src/profile.c:149` | `void profile_close(profile_ctx *ctx)` |
| `profile_load` | function | `src/profile.c:112` | `profile_status profile_load(const profile_ctx *ctx, prefs_state *out)` |
| `profile_open` | function | `src/profile.c:59` | `profile_status profile_open(profile_ctx *ctx, const char *dir)` |
| `profile_save` | function | `src/profile.c:133` | `profile_status profile_save(const profile_ctx *ctx, const prefs_state *p)` |
| `pv_canvas_add` | function | `src/pv_canvas.c:12` | `pv_status pv_canvas_add(pv_view *v, int32_t node, uint32_t w, uint32_t h, const uint8_t *argb)` |
| `pv_canvas_at` | function | `src/pv_canvas.c:45` | `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i)` |
| `pv_canvas_clear` | function | `src/pv_canvas.c:49` | `void pv_canvas_clear(pv_view *v)` |
| `pv_canvas_count` | function | `src/pv_canvas.c:43` | `size_t pv_canvas_count(const pv_view *v)` |
| `pv_canvas_find` | function | `src/pv_canvas.c:37` | `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node)` |
| `pv_canvas_src_node` | function | `src/pv_canvas.c:58` | `int32_t pv_canvas_src_node(const char *src)` |
| `block_already_open` | function | `src/pv_clear.c:11` | `static int block_already_open(const pv_view *v, size_t k, const lxb_dom_node_t *const *by_id, siz...` |
| `node_within` | function | `src/pv_clear.c:45` | `static int node_within(const lxb_dom_node_t *n, const lxb_dom_node_t *anc)` |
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
| `after_pending_emit` | function | `src/pv_container.c:832` | `pv_status after_pending_emit(pv_view *v, pv_container_reg *reg, pv_item_track *items,            ...` |
| `annotate_flow_run` | function | `src/pv_container.c:803` | `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items,                  ...` |
| `border_side_cleared` | function | `src/pv_container.c:512` | `static int border_side_cleared(int width, int style)` |
| `border_side_off` | function | `src/pv_container.c:909` | `static int border_side_off(int style)` |
| `box_reg_find` | function | `src/pv_container.c:890` | `int box_reg_find(const pv_box_reg *r, const lxb_dom_node_t *key)` |
| `box_reg_free` | function | `src/pv_container.c:902` | `void box_reg_free(pv_box_reg *r)` |
| `box_reg_has` | function | `src/pv_container.c:898` | `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node)` |
| `box_reg_id` | function | `src/pv_container.c:1158` | `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,                   ...` |
| `boxdef_from_style` | function | `src/pv_container.c:916` | `void boxdef_from_style(pv_box_def *d, const css_style *cs)` |
| `causes_block_break` | function | `src/pv_container.c:113` | `int causes_block_break(lxb_tag_id_t t, css_display display)` |
| `color_attr` | function | `src/pv_container.c:240` | `static int color_attr(lxb_dom_element_t *el, const char *name, size_t name_len)` |
| `cont_def_reset` | function | `src/pv_container.c:675` | `static void cont_def_reset(pv_cont_def *d)` |
| `cont_reg_free` | function | `src/pv_container.c:708` | `void cont_reg_free(pv_container_reg *reg)` |
| `cont_reg_init` | function | `src/pv_container.c:695` | `int cont_reg_init(pv_container_reg *reg, size_t cap)` |
| `container_id` | function | `src/pv_container.c:714` | `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node)` |
| `content` | function | `src/pv_container.c:218` | `* a <noscript> ancestor also suppresses content (the script would run, so the * fallback is hidden);` |
| `css_has_boxdeco` | function | `src/pv_container.c:541` | `int css_has_boxdeco(const css_style *cs)` |
| `css_has_hbox` | function | `src/pv_container.c:414` | `int css_has_hbox(const css_style *cs)` |
| `css_has_position` | function | `src/pv_container.c:505` | `static int css_has_position(const css_style *cs)` |
| `css_hbox_resolve` | function | `src/pv_container.c:439` | `void css_hbox_resolve(const css_style *cs, pv_box_info *out)` |
| `css_moves` | function | `src/pv_container.c:537` | `static int css_moves(const css_style *cs)` |
| `font_color_attr` | function | `src/pv_container.c:257` | `int font_color_attr(lxb_dom_element_t *el)` |
| `generates_box` | function | `src/pv_container.c:94` | `static int generates_box(lxb_tag_id_t t, css_display display)` |
| `generates_box_style` | function | `src/pv_container.c:106` | `int generates_box_style(lxb_tag_id_t t, const css_style *cs)` |
| `glyphs` | function | `src/pv_container.c:1086` | `* glyphs (the runs carry it as their fill source);` |
| `heading_level` | function | `src/pv_container.c:180` | `int heading_level(lxb_tag_id_t t)` |
| `here` | function | `src/pv_container.c:1030` | `* always 0 here (the engine sizes boxes by their content). An intrinsic * keyword on the block axis (CSS Sizing 3...` |
| `in_skipped_subtree` | function | `src/pv_container.c:221` | `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                      ...` |
| `is_block_like` | function | `src/pv_container.c:49` | `int is_block_like(lxb_tag_id_t t, css_display display)` |
| `is_block_like_style` | function | `src/pv_container.c:90` | `int is_block_like_style(lxb_tag_id_t t, const css_style *cs)` |
| `is_block_tag` | function | `src/pv_container.c:24` | `int is_block_tag(lxb_tag_id_t t)` |
| `is_skipped_tag` | function | `src/pv_container.c:192` | `static int is_skipped_tag(lxb_tag_id_t t)` |
| `is_table_box` | function | `src/pv_container.c:435` | `static int is_table_box(const css_style *cs)` |
| `it` | function | `src/pv_container.c:298` | `* it (they inherit in CSS). list_style drives the <li> marker (structural);` |
| `item_ordinal` | function | `src/pv_container.c:275` | `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item)` |
| `item_space_before` | function | `src/pv_container.c:260` | `static int item_space_before(const lxb_dom_node_t *item)` |
| `motion_add` | function | `src/pv_container.c:1206` | `static int motion_add(cmo_table *t, int32_t key, const css_style *cs, const css_sheet *sheet)` |
| `node_next` | function | `src/pv_container.c:14` | `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` |
| `node_tag` | function | `src/pv_container.c:213` | `lxb_tag_id_t node_tag(const lxb_dom_node_t *n)` |
| `opens_window` | function | `src/pv_container.c:1275` | `static int opens_window(const lxb_dom_node_t *a)` |
| `pre_ancestor` | function | `src/pv_container.c:126` | `int pre_ancestor(const lxb_dom_node_t *n)` |
| `pseudo_box_reg` | function | `src/pv_container.c:1217` | `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,                           ...` |
| `pseudo_generates_box` | function | `src/pv_container.c:1261` | `int pseudo_generates_box(const css_style *ps)` |
| `pseudo_inline_reg` | function | `src/pv_container.c:1250` | `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,                       c...` |
| `pv_content_hidden` | function | `src/pv_container.c:302` | `int pv_content_hidden(int box_hidden, int run_visibility)` |

Next: [SYMBOLS_p23.md](SYMBOLS_p23.md)
