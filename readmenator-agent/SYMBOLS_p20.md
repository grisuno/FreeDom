# Symbols (page 20 of 33)
Previous: [SYMBOLS_p19.md](SYMBOLS_p19.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `pgl_fonts_run` | function | `src/page_load.c:161` | `void pgl_fonts_run(pgl_fonts *f)` |
| `pgl_fonts_url` | function | `src/page_load.c:171` | `const char *pgl_fonts_url(const pgl_fonts *f)` |
| `pgl_run` | function | `src/page_load.c:74` | `void pgl_run(pgl_load *l)` |
| `PM_QUOTE` | macro | `src/page_menu.c:8` | `#define PM_QUOTE` |
| `add` | function | `src/page_menu.c:15` | `static pm_row *add(build *b, pm_action a, const char *label, const char *keys, int enabled)` |
| `add_extension` | function | `src/page_menu.c:38` | `static void add_extension(build *b, const pm_ext *x)` |
| `build` | struct | `src/page_menu.c:10` | `` |
| `height_of` | function | `src/page_menu.c:12` | `static double height_of(pm_action a, double row_h)` |
| `pm_build` | function | `src/page_menu.c:57` | `size_t pm_build(const pm_ctx *c, const pm_ext *x, size_t nx, double max_h, pm_row *out, size_t cap)` |
| `pm_place` | function | `src/page_menu.c:112` | `void pm_place(double px, double py, double w, const pm_row *rows, size_t n,               double ...` |
| `pm_row_at` | function | `src/page_menu.c:138` | `int pm_row_at(const pm_box *b, const pm_row *rows, size_t n, double x, double y)` |
| `pm_row_y` | function | `src/page_menu.c:130` | `double pm_row_y(const pm_box *b, const pm_row *rows, size_t n, size_t i)` |
| `pm_step` | function | `src/page_menu.c:149` | `int pm_step(const pm_row *rows, size_t n, int from, int dir)` |
| `pm_takes` | function | `src/page_menu.c:136` | `int pm_takes(const pm_row *r)` |
| `quote` | function | `src/page_menu.c:29` | `static void quote(const char *s, char *out, size_t cap)` |
| `_POSIX_C_SOURCE` | macro | `src/page_view.c:7` | `#define _POSIX_C_SOURCE` |
| `adopted_tail` | function | `src/page_view.c:1765` | `static const char *adopted_tail(const char *ext, size_t len, size_t *head_len, size_t *tail_len)` |
| `annotate_replaced_run` | function | `src/page_view.c:1650` | `void annotate_replaced_run(pv_view *v, pv_container_reg *reg,                                   p...` |
| `append_after` | function | `src/page_view.c:1780` | `static void append_after(char **text, size_t *len, const char *tail, size_t tl)` |
| `append_hidden_controls` | function | `src/page_view.c:1876` | `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet,       ...` |
| `append_style_sheet` | function | `src/page_view.c:1446` | `static int append_style_sheet(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)` |
| `append_style_text` | function | `src/page_view.c:1415` | `static int append_style_text(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)` |
| `bg_from_inline` | function | `src/page_view.c:1848` | `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block,                         ...` |
| `cell_content_align` | function | `src/page_view.c:1318` | `int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache)` |
| `cell_has_nested_table` | function | `src/page_view.c:1160` | `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr)` |
| `cell_is_grid_item` | function | `src/page_view.c:1338` | `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base,                    ...` |
| `cell_is_rich` | function | `src/page_view.c:1265` | `static int cell_is_rich(const lxb_dom_node_t *cell, const pv_flow_reg *fr)` |
| `cell_is_walked` | function | `src/page_view.c:1334` | `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr)` |
| `cell_kind` | function | `src/page_view.c:1289` | `static unsigned cell_kind(pv_flow_reg *fr, const lxb_dom_node_t *cell)` |
| `cell_span_attr` | function | `src/page_view.c:1184` | `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len,                ...` |
| `collect_page_css` | function | `src/page_view.c:1804` | `char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css,             ...` |
| `collect_style_text` | function | `src/page_view.c:1485` | `static char *collect_style_text(lxb_dom_node_t *root, size_t *outlen)` |
| `cp1252_to_ucs` | function | `src/page_view.c:54` | `static unsigned int cp1252_to_ucs(unsigned char c)` |
| `dup_n` | function | `src/page_view.c:115` | `char *dup_n(const char *s, size_t n)` |
| `hides_itself` | function | `src/page_view.c:1537` | `static int hides_itself(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *style_ca...` |
| `ignored` | function | `src/page_view.c:651` | `* source is ignored (fail-visible: never invisible text from half a      * pattern). A real text-...` |
| `in_boilerplate_subtree` | function | `src/page_view.c:1585` | `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)` |
| `in_closed_details_subtree` | function | `src/page_view.c:1600` | `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)` |
| `in_collected_cell` | function | `src/page_view.c:1348` | `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                       ...` |
| `in_hidden_subtree` | function | `src/page_view.c:1555` | `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                       ...` |
| `inherit_text` | function | `src/page_view.c:1960` | `static void inherit_text(css_style *st, const css_style *up)` |
| `li_ordinal` | function | `src/page_view.c:987` | `static int li_ordinal(const lxb_dom_node_t *li)` |
| `lift_data` | function | `src/page_view.c:1794` | `static char *lift_data(dr_table *refs, char *text, size_t *len)` |
| `list_marker` | function | `src/page_view.c:1038` | `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style,                         c...` |
| `next_skip` | function | `src/page_view.c:1174` | `static lxb_dom_node_t *next_skip(lxb_dom_node_t *n, const lxb_dom_node_t *root)` |
| `node_table_role` | function | `src/page_view.c:1067` | `bx_table_role node_table_role(const lxb_dom_node_t *n, const pv_flow_reg *fr)` |
| `own_cell_align` | function | `src/page_view.c:1302` | `static int own_cell_align(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)` |
| `parent_is_table_internal` | function | `src/page_view.c:1128` | `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr)` |
| `positions` | function | `src/page_view.c:104` | `* positions (cp == 0) keep the legacy '?' fallback. */ unsigned int cp = cp1252_to_ucs(c);` |
| `pv_add_box_def` | function | `src/page_view.c:930` | `pv_status pv_add_box_def(pv_view *v, const pv_box_def *d)` |
| `pv_add_cont_def` | function | `src/page_view.c:908` | `pv_status pv_add_cont_def(pv_view *v, const pv_cont_def *d)` |
| `pv_append` | function | `src/page_view.c:383` | `pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break,                     c...` |
| `pv_append_image` | function | `src/page_view.c:419` | `pv_status pv_append_image(pv_view *v, int heading, int block_break,                           con...` |
| `pv_append_input` | function | `src/page_view.c:449` | `pv_status pv_append_input(pv_view *v, int heading, int block_break,                           pv_...` |
| `pv_append_svg` | function | `src/page_view.c:525` | `pv_status pv_append_svg(pv_view *v, int heading, int block_break,                         const c...` |
| `pv_append_video` | function | `src/page_view.c:489` | `pv_status pv_append_video(pv_view *v, int heading, int block_break,                           con...` |
| `pv_at` | function | `src/page_view.c:968` | `const pv_run *pv_at(const pv_view *v, size_t i)` |
| `pv_box_at` | function | `src/page_view.c:977` | `const pv_box_def *pv_box_at(const pv_view *v, size_t i)` |
| `pv_box_count` | function | `src/page_view.c:973` | `size_t pv_box_count(const pv_view *v)` |
| `pv_build` | function | `src/page_view.c:1620` | `pv_status pv_build(const hp_document *doc, pv_view **out)` |
| `pv_build_cached` | function | `src/page_view.c:1859` | `pv_status pv_build_cached(const hp_document *doc, int js_enabled, int reader,                    ...` |
| `pv_build_cq` | function | `src/page_view.c:1866` | `pv_status pv_build_cq(const hp_document *doc, int js_enabled, int reader,                       i...` |
| `pv_build_ex` | function | `src/page_view.c:1624` | `pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out)` |
| `pv_build_full` | function | `src/page_view.c:1628` | `pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader,                      ...` |
| `pv_build_styled` | function | `src/page_view.c:1838` | `pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,                    ...` |
| `pv_computed_free` | function | `src/page_view.c:2022` | `void pv_computed_free(pv_computed *pc)` |
| `pv_computed_get` | function | `src/page_view.c:1973` | `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st,                     do...` |
| `pv_computed_new` | function | `src/page_view.c:1936` | `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css,   ...` |
| `pv_computed_new_cached` | function | `src/page_view.c:1941` | `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark,                    ...` |
| `pv_computed_var` | function | `src/page_view.c:2008` | `int pv_computed_var(pv_computed *pc, const void *native_el, const char *name, char *out, size_t cap)` |
| `pv_cont_at` | function | `src/page_view.c:925` | `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i)` |
| `pv_cont_count` | function | `src/page_view.c:921` | `size_t pv_cont_count(const pv_view *v)` |
| `pv_count` | function | `src/page_view.c:964` | `size_t pv_count(const pv_view *v)` |
| `pv_css_drops` | function | `src/page_view.c:1906` | `pv_status pv_css_drops(const hp_document *doc, int prefers_dark,                        const cha...` |
| `pv_free` | function | `src/page_view.c:943` | `void pv_free(pv_view *v)` |
| `pv_new` | function | `src/page_view.c:379` | `pv_view *pv_new(void)` |
| `pv_node_map_build` | function | `src/page_view.c:368` | `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root,                              co...` |
| `pv_node_map_free` | function | `src/page_view.c:316` | `void pv_node_map_free(pv_node_map *m)` |
| `pv_node_map_init` | function | `src/page_view.c:306` | `static int pv_node_map_init(pv_node_map *m)` |
| `pv_placeholder_color` | function | `src/page_view.c:892` | `int pv_placeholder_color(const css_style *ph)` |
| `pv_ptrmap_free` | function | `src/page_view.c:300` | `void pv_ptrmap_free(pv_ptrmap *m)` |
| `pv_ptrmap_get` | function | `src/page_view.c:270` | `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out)` |
| `pv_ptrmap_put` | function | `src/page_view.c:278` | `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v)` |
| `pv_ptrmap_slot` | function | `src/page_view.c:260` | `static size_t pv_ptrmap_slot(const pv_ptrmap *m, const void *k)` |
| `pv_root_insets` | function | `src/page_view.c:1753` | `void pv_root_insets(const css_style *body, int out[4])` |
| `pv_set_bgcolor` | function | `src/page_view.c:571` | `void pv_set_bgcolor(pv_view *v, int bg_rgb)` |
| `pv_set_block_id` | function | `src/page_view.c:807` | `void pv_set_block_id(pv_view *v, int block_id)` |
| `pv_set_block_node` | function | `src/page_view.c:836` | `void pv_set_block_node(pv_view *v, dom_node_id id)` |
| `pv_set_box` | function | `src/page_view.c:766` | `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w,                 int box_center, int ...` |
| `pv_set_box_maxw` | function | `src/page_view.c:789` | `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct)` |
| `pv_set_box_pct` | function | `src/page_view.c:778` | `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct,                     ...` |
| `pv_set_br_line` | function | `src/page_view.c:841` | `void pv_set_br_line(pv_view *v, int br_line)` |
| `pv_set_color` | function | `src/page_view.c:566` | `void pv_set_color(pv_view *v, int fg_rgb)` |
| `pv_set_cont_box` | function | `src/page_view.c:706` | `void pv_set_cont_box(pv_view *v, int cont_box_id)` |
| `pv_set_cont_item` | function | `src/page_view.c:728` | `void pv_set_cont_item(pv_view *v, int cont_item)` |
| `pv_set_container` | function | `src/page_view.c:666` | `void pv_set_container(pv_view *v, int cont_id, int cont_display,                       int cont_g...` |
| `pv_set_emphasis` | function | `src/page_view.c:554` | `void pv_set_emphasis(pv_view *v, int bold, int italic)` |
| `pv_set_flex` | function | `src/page_view.c:710` | `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis,                  int...` |
| `pv_set_flex_mauto` | function | `src/page_view.c:722` | `void pv_set_flex_mauto(pv_view *v, int mauto)` |
| `pv_set_float` | function | `src/page_view.c:744` | `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear,                 int ...` |
| `pv_set_float_w` | function | `src/page_view.c:733` | `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box,                     ...` |
| `pv_set_grad_text` | function | `src/page_view.c:587` | `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4)` |
| `pv_set_grid` | function | `src/page_view.c:692` | `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span)` |
| `pv_set_grid_area` | function | `src/page_view.c:685` | `void pv_set_grid_area(pv_view *v, int row_start, int col_start)` |
| `pv_set_grid_rows` | function | `src/page_view.c:702` | `void pv_set_grid_rows(pv_view *v, int grid_rows)` |
| `pv_set_indent` | function | `src/page_view.c:561` | `void pv_set_indent(pv_view *v, int indent)` |
| `pv_set_input_checked` | function | `src/page_view.c:846` | `void pv_set_input_checked(pv_view *v, int checked)` |
| `pv_set_input_extent` | function | `src/page_view.c:851` | `void pv_set_input_extent(pv_view *v, int cols, int rows)` |
| `pv_set_input_placeholder` | function | `src/page_view.c:858` | `void pv_set_input_placeholder(pv_view *v, int ph_color)` |
| `pv_set_input_select_opts` | function | `src/page_view.c:900` | `void pv_set_input_select_opts(pv_view *v, const char *select_opts)` |
| `pv_set_justify_self` | function | `src/page_view.c:831` | `void pv_set_justify_self(pv_view *v, int justify_self)` |
| `pv_set_node_id` | function | `src/page_view.c:802` | `void pv_set_node_id(pv_view *v, dom_node_id node_id)` |
| `pv_set_oof` | function | `src/page_view.c:826` | `void pv_set_oof(pv_view *v, int oof)` |
| `pv_set_own_box` | function | `src/page_view.c:812` | `void pv_set_own_box(pv_view *v, int box_id)` |
| `pv_set_replaced_valign` | function | `src/page_view.c:817` | `void pv_set_replaced_valign(pv_view *v, const css_style *cs)` |
| `pv_set_row_span` | function | `src/page_view.c:681` | `void pv_set_row_span(pv_view *v, int row_span)` |
| `pv_set_text_ext` | function | `src/page_view.c:605` | `void pv_set_text_ext(pv_view *v, const pv_text_ext *e)` |
| `pv_set_text_style` | function | `src/page_view.c:576` | `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs,                 ...` |
| `pv_set_ua_tag` | function | `src/page_view.c:796` | `void pv_set_ua_tag(pv_view *v, int ua_tag)` |
| `pv_settle_weights` | function | `src/page_view.c:595` | `void pv_settle_weights(pv_view *v)` |
| `pv_svg_append_root_attrs` | function | `src/page_view.c:863` | `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs,                ...` |
| `roman_marker` | function | `src/page_view.c:1013` | `static void roman_marker(int n, int upper, char *out, size_t cap)` |
| `round_font` | function | `src/page_view.c:35` | `int round_font(double units)` |
| `run_init_common` | function | `src/page_view.c:129` | `static void run_init_common(pv_run *r)` |
| `style_media` | function | `src/page_view.c:1438` | `static const char *style_media(const lxb_dom_node_t *n, size_t *len)` |
| `style_single_text` | function | `src/page_view.c:1401` | `static const char *style_single_text(const lxb_dom_node_t *n, size_t *len)` |
| `table_columns` | function | `src/page_view.c:1364` | `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr)` |
| `table_columns_scan` | function | `src/page_view.c:1373` | `static int table_columns_scan(const lxb_dom_node_t *table, const pv_flow_reg *fr)` |
| `table_is_its_row` | function | `src/page_view.c:1212` | `static int table_is_its_row(const lxb_dom_node_t *table, const pv_flow_reg *fr)` |
| `table_next_row` | function | `src/page_view.c:1197` | `static const lxb_dom_node_t *table_next_row(const lxb_dom_node_t *table,                         ...` |
| `tree_has_q` | function | `src/page_view.c:1725` | `static int tree_has_q(const lxb_dom_node_t *root)` |
| `utf8_encode` | function | `src/page_view.c:68` | `static size_t utf8_encode(unsigned int cp, char *out)` |
| `utf8_sanitized_dup` | function | `src/page_view.c:81` | `static char *utf8_sanitized_dup(const char *s)` |
| `FREEDOM_PAGE_VIEW_INTERNAL_H` | macro | `src/page_view_internal.h:7` | `#define FREEDOM_PAGE_VIEW_INTERNAL_H` |
| `PV_ATOM_SPACE_MAX` | macro | `src/page_view_internal.h:216` | `#define PV_ATOM_SPACE_MAX` |
| `PV_BORDER_MEDIUM` | macro | `src/page_view_internal.h:843` | `#define PV_BORDER_MEDIUM` |
| `PV_CELL_NESTED` | macro | `src/page_view_internal.h:472` | `#define PV_CELL_NESTED` |
| `PV_CELL_RICH` | macro | `src/page_view_internal.h:473` | `#define PV_CELL_RICH` |
| `PV_COLOR_TOKEN_MAX` | macro | `src/page_view_internal.h:95` | `#define PV_COLOR_TOKEN_MAX` |
| `PV_CQ_NODES_MAX` | macro | `src/page_view_internal.h:379` | `#define PV_CQ_NODES_MAX` |
| `PV_DARK_CANVAS` | macro | `src/page_view_internal.h:678` | `#define PV_DARK_CANVAS` |
| `PV_DARK_FACE` | macro | `src/page_view_internal.h:681` | `#define PV_DARK_FACE` |
| `PV_DARK_LINK` | macro | `src/page_view_internal.h:680` | `#define PV_DARK_LINK` |
| `PV_DARK_TEXT` | macro | `src/page_view_internal.h:679` | `#define PV_DARK_TEXT` |
| `PV_FONT_CHAIN_MAX` | macro | `src/page_view_internal.h:67` | `#define PV_FONT_CHAIN_MAX` |
| `PV_FONT_REL_MAX` | macro | `src/page_view_internal.h:61` | `#define PV_FONT_REL_MAX` |
| `PV_FONT_REL_MIN` | macro | `src/page_view_internal.h:60` | `#define PV_FONT_REL_MIN` |
| `PV_FRAME_URL_MAX` | macro | `src/page_view_internal.h:428` | `#define PV_FRAME_URL_MAX` |
| `PV_MAX_BOXES` | macro | `src/page_view_internal.h:111` | `#define PV_MAX_BOXES` |
| `PV_MAX_DIM` | macro | `src/page_view_internal.h:55` | `#define PV_MAX_DIM` |
| `PV_MAX_GRID_COLS` | macro | `src/page_view_internal.h:103` | `#define PV_MAX_GRID_COLS` |
| `PV_MAX_INLINE_ROW_ITEMS` | macro | `src/page_view_internal.h:414` | `#define PV_MAX_INLINE_ROW_ITEMS` |
| `PV_MAX_STYLE_BYTES` | macro | `src/page_view_internal.h:478` | `#define PV_MAX_STYLE_BYTES` |
| `PV_NODE_MAP_INIT_CAP` | macro | `src/page_view_internal.h:83` | `#define PV_NODE_MAP_INIT_CAP` |
| `PV_STYLE_RESERVE_MAX` | macro | `src/page_view_internal.h:383` | `#define PV_STYLE_RESERVE_MAX` |
| `PV_STYLE_RETIRE_MAX` | macro | `src/page_view_internal.h:330` | `#define PV_STYLE_RETIRE_MAX` |
| `PV_SVG_MARKUP_DEPTH` | macro | `src/page_view_internal.h:767` | `#define PV_SVG_MARKUP_DEPTH` |
| `PV_TEXTLESS_DEPTH_MAX` | macro | `src/page_view_internal.h:418` | `#define PV_TEXTLESS_DEPTH_MAX` |
| `PV_UA_BUTTON_EDGE` | macro | `src/page_view_internal.h:675` | `#define PV_UA_BUTTON_EDGE` |
| `PV_UA_BUTTON_FACE` | macro | `src/page_view_internal.h:674` | `#define PV_UA_BUTTON_FACE` |
| `PV_UA_BUTTON_RADIUS` | macro | `src/page_view_internal.h:676` | `#define PV_UA_BUTTON_RADIUS` |
| `PV_UA_COLOR_H` | macro | `src/page_view_internal.h:688` | `#define PV_UA_COLOR_H` |
| `PV_UA_COLOR_W` | macro | `src/page_view_internal.h:687` | `#define PV_UA_COLOR_W` |
| `PV_UA_FIELD_RADIUS` | macro | `src/page_view_internal.h:689` | `#define PV_UA_FIELD_RADIUS` |
| `PV_UA_LINK_MARK` | macro | `src/page_view_internal.h:685` | `#define PV_UA_LINK_MARK` |
| `PV_UA_TEXT_MARK` | macro | `src/page_view_internal.h:684` | `#define PV_UA_TEXT_MARK` |
| `acquire_page_sheet` | function | `src/page_view_internal.h:785` | `shc_sheet *acquire_page_sheet(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, int...` |
| `address` | function | `src/page_view_internal.h:114` | `* registry accepts must be one the solver can address (include/box_tree.h). */ _Static_assert(PV_MAX_BOXES <=...` |
| `annotate_flow_run` | function | `src/page_view_internal.h:615` | `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const pv_cont_info *cont, const...` |
| `annotate_replaced_run` | function | `src/page_view_internal.h:826` | `void annotate_replaced_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, pv_cont_info *cont, const...` |
| `append_hidden_controls` | function | `src/page_view_internal.h:854` | `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache...` |
| `apply_css_replaced_size` | function | `src/page_view_internal.h:713` | `void apply_css_replaced_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih);` |
| `attr_dup` | function | `src/page_view_internal.h:789` | `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen);` |
| `bg_from_inline` | function | `src/page_view_internal.h:852` | `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block, const css_sheet *sheet, pv_style_cache *cache);` |
| `box_reg_free` | function | `src/page_view_internal.h:622` | `void box_reg_free(pv_box_reg *r);` |
| `box_reg_has` | function | `src/page_view_internal.h:621` | `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node);` |
| `box_reg_id` | function | `src/page_view_internal.h:623` | `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px);` |
| `box_reg_id_ex` | function | `src/page_view_internal.h:707` | `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px, const css_sheet...` |
| `boxdef_from_style` | function | `src/page_view_internal.h:605` | `void boxdef_from_style(pv_box_def *d, const css_style *cs);` |
| `cached_element_style_ref` | function | `src/page_view_internal.h:693` | `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `cap` | function | `src/page_view_internal.h:743` | `* depth cap (the caller then keeps n's own run). */ int has_flow_content(const lxb_dom_node_t *n, const...` |
| `causes_block_break` | function | `src/page_view_internal.h:589` | `int causes_block_break(lxb_tag_id_t t, css_display display);` |
| `cell_content_align` | function | `src/page_view_internal.h:814` | `int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache);` |
| `cell_has_nested_table` | function | `src/page_view_internal.h:809` | `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr);` |
| `cell_is_grid_item` | function | `src/page_view_internal.h:816` | `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base, pv_flow_reg *fr);` |
| `cell_is_walked` | function | `src/page_view_internal.h:815` | `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr);` |
| `cell_span_attr` | function | `src/page_view_internal.h:810` | `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, long max);` |
| `chain` | type_alias | `src/page_view_internal.h:302` | `typedef struct pv_var_node { cvr_chain chain;` |
| `child` | function | `src/page_view_internal.h:122` | `* child (NULL = anonymous item: text directly inside the container);` |
| `clears_floats` | function | `src/page_view_internal.h:641` | `int clears_floats(const css_style *cs);` |
| `col_free_share` | function | `src/page_view_internal.h:730` | `int col_free_share(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache, int...` |
| `collapse_ws` | function | `src/page_view_internal.h:770` | `char *collapse_ws(const char *s, size_t n);` |
| `collect_page_css` | function | `src/page_view_internal.h:838` | `char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, size_t *outlen);` |
| `collect_root_scope` | function | `src/page_view_internal.h:784` | `char *collect_root_scope(lxb_dom_node_t *root);` |
| `collect_text` | function | `src/page_view_internal.h:793` | `char *collect_text(const lxb_dom_node_t *el);` |
| `cols` | type_alias | `src/page_view_internal.h:124` | `typedef struct pv_cont_info { int id, display, gap, justify, cols;` |
| `cont_reg_free` | function | `src/page_view_internal.h:609` | `void cont_reg_free(pv_container_reg *reg);` |
| `cont_reg_init` | function | `src/page_view_internal.h:608` | `int cont_reg_init(pv_container_reg *reg, size_t cap);` |
| `container_id` | function | `src/page_view_internal.h:610` | `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node);` |
| `control_chars` | function | `src/page_view_internal.h:796` | `int control_chars(lxb_dom_element_t *el, const char *name);` |
| `control_lock` | function | `src/page_view_internal.h:795` | `int control_lock(lxb_dom_element_t *el);` |
| `css_has_boxdeco` | function | `src/page_view_internal.h:607` | `int css_has_boxdeco(const css_style *cs);` |
| `css_has_hbox` | function | `src/page_view_internal.h:601` | `int css_has_hbox(const css_style *cs);` |
| `css_hbox_resolve` | function | `src/page_view_internal.h:603` | `void css_hbox_resolve(const css_style *cs, pv_box_info *out);` |
| `css_inline_boxdeco` | function | `src/page_view_internal.h:735` | `int css_inline_boxdeco(const css_style *cs);` |
| `css_replaced_h_fixed` | function | `src/page_view_internal.h:715` | `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `css_to_fx_justify` | function | `src/page_view_internal.h:726` | `int css_to_fx_justify(css_justify j);` |
| `describe_control` | function | `src/page_view_internal.h:797` | `int describe_control(lxb_dom_element_t *el, lxb_tag_id_t tag, const lxb_dom_node_t *node, pv_input_type *out_type...` |
| `dup_n` | function | `src/page_view_internal.h:505` | `char *dup_n(const char *s, size_t n);` |
| `element_is_content_leaf` | function | `src/page_view_internal.h:750` | `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `find_body` | function | `src/page_view_internal.h:780` | `lxb_dom_node_t *find_body(lxb_dom_node_t *root);` |
| `flex_column_flows_as_block` | function | `src/page_view_internal.h:728` | `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache...` |
| `font_color_attr` | function | `src/page_view_internal.h:597` | `int font_color_attr(lxb_dom_element_t *el);` |
| `form_for` | function | `src/page_view_internal.h:791` | `int form_for(const form_table *ft, const lxb_dom_node_t *n, const lxb_dom_node_t *base);` |
| `form_rec` | struct | `src/page_view_internal.h:441` | `` |
| `form_table` | struct | `src/page_view_internal.h:447` | `` |
| `forms_add` | function | `src/page_view_internal.h:790` | `int forms_add(form_table *ft, const lxb_dom_node_t *node);` |
| `forms_free` | function | `src/page_view_internal.h:788` | `void forms_free(form_table *ft);` |
| `generates_box_style` | function | `src/page_view_internal.h:588` | `int generates_box_style(lxb_tag_id_t t, const css_style *cs);` |
| `heading_level` | function | `src/page_view_internal.h:593` | `int heading_level(lxb_tag_id_t t);` |
| `id` | function | `src/page_view_internal.h:146` | `* group id (-1 = the nearest IS the outermost: single-level float, the * painter's old path);` |
| `ignored` | function | `src/page_view_internal.h:94` | `* color and is ignored (fail closed). */ #define PV_COLOR_TOKEN_MAX 64u /* --- author flex/grid container layout...` |
| `in_boilerplate_subtree` | function | `src/page_view_internal.h:824` | `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);` |
| `in_closed_details_subtree` | function | `src/page_view_internal.h:825` | `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);` |
| `in_collected_cell` | function | `src/page_view_internal.h:818` | `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base, pv_flow_reg *fr);` |
| `in_hidden_subtree` | function | `src/page_view_internal.h:821` | `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...` |
| `in_skipped_subtree` | function | `src/page_view_internal.h:595` | `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, int js_enabled);` |
| `inherited_text_color` | function | `src/page_view_internal.h:701` | `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);` |
| `is_block_like` | function | `src/page_view_internal.h:585` | `int is_block_like(lxb_tag_id_t t, css_display display);` |
| `is_block_like_style` | function | `src/page_view_internal.h:587` | `int is_block_like_style(lxb_tag_id_t t, const css_style *cs);` |
| `is_block_tag` | function | `src/page_view_internal.h:584` | `int is_block_tag(lxb_tag_id_t t);` |
| `is_inline_container_style` | function | `src/page_view_internal.h:703` | `int is_inline_container_style(const css_style *cs);` |
| `is_layout_container` | function | `src/page_view_internal.h:733` | `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache);` |
| `is_layout_item` | function | `src/page_view_internal.h:732` | `int is_layout_item(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `is_out_of_flow` | function | `src/page_view_internal.h:586` | `int is_out_of_flow(const css_style *cs);` |
| `it` | function | `src/page_view_internal.h:320` | `* that stretch to it (Flexbox 9.8 rule 1);` |
| `item_ordinal` | function | `src/page_view_internal.h:598` | `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item);` |
| `li_is_list_item` | function | `src/page_view_internal.h:736` | `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet, pv_style_cache *cache);` |
| `link_cont_chain` | function | `src/page_view_internal.h:611` | `void link_cont_chain(pv_container_reg *reg, pv_item_track *tr, const pv_cont_info *cont);` |
| `link_table_cont` | function | `src/page_view_internal.h:613` | `void link_table_cont(pv_container_reg *reg, pv_item_track *tr, int cid, const pv_cont_info *cont);` |
| `list_marker` | function | `src/page_view_internal.h:801` | `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style, char *out, size_t cap);` |
| `mb` | type_alias | `src/page_view_internal.h:221` | `typedef struct pv_box_info { int l, r, w, center, mt, mb;` |
| `media_has_source` | function | `src/page_view_internal.h:749` | `int media_has_source(const lxb_dom_node_t *n);` |
| `mono_generic_size` | function | `src/page_view_internal.h:727` | `void mono_generic_size(const pv_text_ext *ext, int *font_scale);` |
| `nearest_ancestor_content_width` | function | `src/page_view_internal.h:717` | `int nearest_ancestor_content_width(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...` |
| `nearest_ancestor_definite_height` | function | `src/page_view_internal.h:722` | `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...` |
| `nearest_row` | function | `src/page_view_internal.h:806` | `const lxb_dom_node_t *nearest_row(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);` |
| `nearest_table` | function | `src/page_view_internal.h:804` | `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);` |
| `node_next` | function | `src/page_view_internal.h:581` | `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root);` |
| `node_tag` | function | `src/page_view_internal.h:594` | `lxb_tag_id_t node_tag(const lxb_dom_node_t *n);` |
| `oof_line` | struct | `src/page_view_internal.h:275` | `` |
| `oof_line_step` | function | `src/page_view_internal.h:643` | `int oof_line_step(oof_line *o, int oof, int *pending_break, const lxb_dom_node_t **prev_block);` |
| `out` | function | `src/page_view_internal.h:765` | `* attributes and display:none descendants left out (src/pv_svg_markup.c). NULL past * SV_MAX_INPUT /...` |
| `parent_is_author_container` | function | `src/page_view_internal.h:705` | `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);` |
| `parent_is_table_internal` | function | `src/page_view_internal.h:808` | `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr);` |
| `parse_dim` | function | `src/page_view_internal.h:772` | `int parse_dim(const lxb_char_t *s, size_t len);` |
| `parse_pct_attr` | function | `src/page_view_internal.h:725` | `int parse_pct_attr(const lxb_char_t *s, size_t len);` |
| `pending` | type_alias | `src/page_view_internal.h:275` | `typedef struct oof_line { int in, pending;` |
| `pre_ancestor` | function | `src/page_view_internal.h:590` | `int pre_ancestor(const lxb_dom_node_t *n);` |
| `pseudo_box_reg` | function | `src/page_view_internal.h:625` | `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double font_px);` |
| `pseudo_generates_box` | function | `src/page_view_internal.h:630` | `int pseudo_generates_box(const css_style *ps);` |
| `pseudo_inline_box` | function | `src/page_view_internal.h:632` | `int pseudo_inline_box(const css_style *ps);` |
| `pseudo_inline_reg` | function | `src/page_view_internal.h:628` | `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double...` |
| `pseudo_is_block` | function | `src/page_view_internal.h:639` | `int pseudo_is_block(const css_style *ps);` |
| `pseudo_is_oof` | function | `src/page_view_internal.h:631` | `int pseudo_is_oof(const css_style *ps);` |
| `pseudo_key` | function | `src/page_view_internal.h:640` | `const void *pseudo_key(const lxb_dom_node_t *el, int which);` |
| `pseudo_text_ext` | function | `src/page_view_internal.h:636` | `void pseudo_text_ext(pv_text_ext *e, const css_style *ps);` |
| `pseudo_text_style` | function | `src/page_view_internal.h:637` | `void pseudo_text_style(const css_style *ps, int ctx_color, int ctx_bold, int ctx_italic, int *color, int *bold, int...` |
| `pv_after_pending` | struct | `src/page_view_internal.h:257` | `` |
| `pv_box_info` | struct | `src/page_view_internal.h:221` | `` |
| `pv_box_reg` | struct | `src/page_view_internal.h:280` | `` |
| `pv_cached_font_px` | function | `src/page_view_internal.h:690` | `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node);` |
| `pv_cached_style` | function | `src/page_view_internal.h:846` | `css_style *pv_cached_style(pv_style_cache *cache, const lxb_dom_node_t *node);` |
| `pv_cached_vars` | function | `src/page_view_internal.h:833` | `const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n);` |
| `pv_clear_pass` | function | `src/page_view_internal.h:512` | `int pv_clear_pass(pv_view *v, const pv_node_map *map);` |
| `pv_cnt_attr_ctx` | struct | `src/page_view_internal.h:488` | `` |
| `pv_col_widths` | function | `src/page_view_internal.h:849` | `void pv_col_widths(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_collapse_pass` | function | `src/page_view_internal.h:851` | `void pv_collapse_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_computed` | struct | `src/page_view_internal.h:495` | `` |
| `pv_cont_info` | struct | `src/page_view_internal.h:124` | `` |
| `pv_container_reg` | struct | `src/page_view_internal.h:238` | `` |
| `pv_control_frame_cleared` | function | `src/page_view_internal.h:604` | `int pv_control_frame_cleared(const css_style *cs);` |
| `pv_counters_pass` | function | `src/page_view_internal.h:840` | `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_deep_text_oof_before` | function | `src/page_view_internal.h:738` | `int pv_deep_text_oof_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_def_h` | struct | `src/page_view_internal.h:311` | `` |
| `pv_element_has_before` | function | `src/page_view_internal.h:740` | `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_flow_reg` | struct | `src/page_view_internal.h:420` | `` |
| `pv_flow_reg` | struct | `src/page_view_internal.h:458` | `` |
| `pv_frame_marked` | function | `src/page_view_internal.h:771` | `int pv_frame_marked(const lxb_dom_node_t *n);` |
| `pv_free` | function | `src/page_view_internal.h:580` | `void pv_free(pv_view *v);` |
| `pv_gen` | struct | `src/page_view_internal.h:647` | `` |
| `pv_generates_items` | function | `src/page_view_internal.h:704` | `int pv_generates_items(const css_style *cs);` |
| `pv_inherited_color` | function | `src/page_view_internal.h:695` | `int pv_inherited_color(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_item_track` | struct | `src/page_view_internal.h:207` | `` |
| `pv_keep_data` | function | `src/page_view_internal.h:837` | `void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d);` |
| `pv_lift_style` | function | `src/page_view_internal.h:835` | `char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen);` |
| `pv_link_table` | function | `src/page_view_internal.h:583` | `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *ids);` |
| `pv_mauto_of` | function | `src/page_view_internal.h:602` | `int pv_mauto_of(const css_style *cs);` |
| `pv_new` | function | `src/page_view_internal.h:515` | `pv_view *pv_new(void);` |
| `pv_node_map` | struct | `src/page_view_internal.h:85` | `` |
| `pv_node_map_build` | function | `src/page_view_internal.h:513` | `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root, const pv_node_ids *ids);` |
| `pv_node_map_free` | function | `src/page_view_internal.h:509` | `void pv_node_map_free(pv_node_map *m);` |
| `pv_parent_element` | function | `src/page_view_internal.h:691` | `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el);` |
| `pv_placeholder_color` | function | `src/page_view_internal.h:576` | `int pv_placeholder_color(const css_style *ph);` |
| `pv_ptrmap` | struct | `src/page_view_internal.h:77` | `` |
| `pv_ptrmap_free` | function | `src/page_view_internal.h:508` | `void pv_ptrmap_free(pv_ptrmap *m);` |
| `pv_ptrmap_get` | function | `src/page_view_internal.h:506` | `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out);` |
| `pv_ptrmap_put` | function | `src/page_view_internal.h:507` | `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v);` |
| `pv_root_els` | struct | `src/page_view_internal.h:432` | `` |
| `pv_root_insets` | function | `src/page_view_internal.h:831` | `void pv_root_insets(const css_style *body, int out[4]);` |
| `pv_scheme_init` | function | `src/page_view_internal.h:686` | `void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark);` |
| `pv_set_bgcolor` | function | `src/page_view_internal.h:532` | `void pv_set_bgcolor(pv_view *v, int bg_rgb);` |
| `pv_set_block_id` | function | `src/page_view_internal.h:564` | `void pv_set_block_id(pv_view *v, int block_id);` |
| `pv_set_block_node` | function | `src/page_view_internal.h:570` | `void pv_set_block_node(pv_view *v, dom_node_id id);` |
| `pv_set_box` | function | `src/page_view_internal.h:557` | `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);` |
| `pv_set_box_maxw` | function | `src/page_view_internal.h:561` | `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);` |
| `pv_set_box_pct` | function | `src/page_view_internal.h:559` | `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);` |
| `pv_set_br_line` | function | `src/page_view_internal.h:571` | `void pv_set_br_line(pv_view *v, int br_line);` |
| `pv_set_color` | function | `src/page_view_internal.h:531` | `void pv_set_color(pv_view *v, int fg_rgb);` |
| `pv_set_cont_box` | function | `src/page_view_internal.h:545` | `void pv_set_cont_box(pv_view *v, int cont_box_id);` |
| `pv_set_cont_item` | function | `src/page_view_internal.h:549` | `void pv_set_cont_item(pv_view *v, int cont_item);` |
| `pv_set_container` | function | `src/page_view_internal.h:538` | `void pv_set_container(pv_view *v, int cont_id, int cont_display, int cont_gap, int cont_justify, int cont_cols, int...` |
| `pv_set_emphasis` | function | `src/page_view_internal.h:529` | `void pv_set_emphasis(pv_view *v, int bold, int italic);` |
| `pv_set_flex` | function | `src/page_view_internal.h:546` | `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...` |
| `pv_set_flex_mauto` | function | `src/page_view_internal.h:548` | `void pv_set_flex_mauto(pv_view *v, int mauto);` |
| `pv_set_float` | function | `src/page_view_internal.h:552` | `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...` |
| `pv_set_float_w` | function | `src/page_view_internal.h:550` | `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...` |
| `pv_set_grid` | function | `src/page_view_internal.h:543` | `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);` |
| `pv_set_grid_area` | function | `src/page_view_internal.h:542` | `void pv_set_grid_area(pv_view *v, int row_start, int col_start);` |
| `pv_set_grid_rows` | function | `src/page_view_internal.h:544` | `void pv_set_grid_rows(pv_view *v, int grid_rows);` |
| `pv_set_indent` | function | `src/page_view_internal.h:530` | `void pv_set_indent(pv_view *v, int indent);` |
| `pv_set_input_checked` | function | `src/page_view_internal.h:572` | `void pv_set_input_checked(pv_view *v, int checked);` |
| `pv_set_input_placeholder` | function | `src/page_view_internal.h:573` | `void pv_set_input_placeholder(pv_view *v, int ph_color);` |
| `pv_set_input_select_opts` | function | `src/page_view_internal.h:577` | `void pv_set_input_select_opts(pv_view *v, const char *select_opts);` |
| `pv_set_justify_self` | function | `src/page_view_internal.h:569` | `void pv_set_justify_self(pv_view *v, int justify_self);` |
| `pv_set_node_id` | function | `src/page_view_internal.h:563` | `void pv_set_node_id(pv_view *v, dom_node_id node_id);` |
| `pv_set_oof` | function | `src/page_view_internal.h:566` | `void pv_set_oof(pv_view *v, int oof);` |
| `pv_set_own_box` | function | `src/page_view_internal.h:565` | `void pv_set_own_box(pv_view *v, int box_id);` |
| `pv_set_replaced_valign` | function | `src/page_view_internal.h:568` | `void pv_set_replaced_valign(pv_view *v, const css_style *cs);` |
| `pv_set_row_span` | function | `src/page_view_internal.h:541` | `void pv_set_row_span(pv_view *v, int row_span);` |
| `pv_set_text_ext` | function | `src/page_view_internal.h:535` | `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);` |
| `pv_set_text_style` | function | `src/page_view_internal.h:533` | `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);` |
| `pv_set_ua_tag` | function | `src/page_view_internal.h:562` | `void pv_set_ua_tag(pv_view *v, int ua_tag);` |
| `pv_settle_weights` | function | `src/page_view_internal.h:537` | `void pv_settle_weights(pv_view *v);` |
| `pv_style_cache` | struct | `src/page_view_internal.h:332` | `` |
| `pv_style_cache_free` | function | `src/page_view_internal.h:671` | `void pv_style_cache_free(pv_style_cache *c);` |
| `pv_style_cache_init` | function | `src/page_view_internal.h:670` | `int pv_style_cache_init(pv_style_cache *c);` |
| `pv_style_cache_reserve` | function | `src/page_view_internal.h:672` | `void pv_style_cache_reserve(pv_style_cache *c, size_t n);` |
| `pv_svg_append_root_attrs` | function | `src/page_view_internal.h:574` | `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);` |
| `pv_table_spacing` | function | `src/page_view_internal.h:692` | `int pv_table_spacing(const css_style *cs);` |
| `pv_text_ext_merge` | function | `src/page_view_internal.h:600` | `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs);` |
| `pv_text_ext_reset` | function | `src/page_view_internal.h:599` | `void pv_text_ext_reset(pv_text_ext *e);` |
| `pv_var_node` | struct | `src/page_view_internal.h:302` | `` |
| `resolve_context` | function | `src/page_view_internal.h:752` | `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, const char **href...` |
| `root_els_match` | function | `src/page_view_internal.h:783` | `int root_els_match(void *ctx, const css_sel *sel);` |
| `root_style_dup` | function | `src/page_view_internal.h:782` | `char *root_style_dup(const pv_root_els *roots);` |
| `round_font` | function | `src/page_view_internal.h:504` | `int round_font(double units);` |
| `srcset_best_url` | function | `src/page_view_internal.h:773` | `void srcset_best_url(const lxb_char_t *srcset, size_t len, int slot_width, const char **out, size_t *out_len);` |
| `srcset_first_url` | function | `src/page_view_internal.h:778` | `void srcset_first_url(const lxb_char_t *srcset, size_t len, const char **out, size_t *out_len);` |
| `srcset_slot_width` | function | `src/page_view_internal.h:776` | `int srcset_slot_width(const lxb_char_t *sizes, size_t slen, int viewport_w);` |
| `subtree_has_own_text` | function | `src/page_view_internal.h:746` | `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...` |
| `subtree_is_oof` | function | `src/page_view_internal.h:711` | `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `svg_css_paint_attrs` | function | `src/page_view_internal.h:699` | `void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, char *out, size_t cap);` |
| `table_cell_pos` | function | `src/page_view_internal.h:812` | `int table_cell_pos(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, int *row, int *col);` |
| `table_columns` | function | `src/page_view_internal.h:820` | `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr);` |
| `text_node_is_blank` | function | `src/page_view_internal.h:591` | `int text_node_is_blank(const lxb_dom_node_t *c);` |
| `them` | function | `src/page_view_internal.h:211` | `* them (PV_BR_ATOM_SPACE);` |
| `ua_field_background` | function | `src/page_view_internal.h:606` | `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color);` |
| `within` | function | `src/page_view_internal.h:668` | `* within (NULL = anywhere), emits the ::after nobody else did. */ pv_status pv_gen_leave(pv_gen *g, const...` |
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
| `ph_apply` | function | `src/pres_hints.c:134` | `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs)` |
| `ph_bgcolor` | function | `src/pres_hints.c:94` | `static void ph_bgcolor(ph_attr_fn get, void *ctx, css_style *cs)` |
| `ph_cell_padding` | function | `src/pres_hints.c:219` | `void ph_cell_padding(int cellpad, css_style *cs)` |
| `ph_ci_eq` | function | `src/pres_hints.c:43` | `static int ph_ci_eq(const char *s, size_t len, const char *word)` |
| `ph_color` | function | `src/pres_hints.c:82` | `static int ph_color(ph_attr_fn get, void *ctx, const char *name)` |
| `ph_frame` | function | `src/pres_hints.c:242` | `void ph_frame(int width, int style, int color, css_style *cs)` |
| `ph_hr` | function | `src/pres_hints.c:101` | `static void ph_hr(ph_attr_fn get, void *ctx, css_style *cs)` |
| `ph_is_heading` | function | `src/pres_hints.c:77` | `static int ph_is_heading(const char *tag)` |
| `ph_is_space` | function | `src/pres_hints.c:11` | `static int ph_is_space(char c)` |
| `ph_parse_dimension` | function | `src/pres_hints.c:15` | `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille)` |
| `ph_parse_nonneg` | function | `src/pres_hints.c:185` | `int ph_parse_nonneg(const char *s, size_t len, int *out)` |
| `ph_parse_valign` | function | `src/pres_hints.c:201` | `int ph_parse_valign(const char *s, size_t len)` |
| `ph_row_box` | function | `src/pres_hints.c:257` | `void ph_row_box(css_style *cs)` |
| `ph_table_border` | function | `src/pres_hints.c:229` | `int ph_table_border(ph_attr_fn get, void *ctx, int *color)` |
| `ph_table_cellpadding` | function | `src/pres_hints.c:211` | `int ph_table_cellpadding(ph_attr_fn get, void *ctx)` |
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

Next: [SYMBOLS_p21.md](SYMBOLS_p21.md)
