# Symbols (page 21 of 33)
Previous: [SYMBOLS_p20.md](SYMBOLS_p20.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `block_already_open` | function | `src/pv_clear.c:11` | `static int block_already_open(const pv_view *v, size_t k, const lxb_dom_node_t *const *by_id, siz...` |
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
| `after_pending_emit` | function | `src/pv_container.c:823` | `pv_status after_pending_emit(pv_view *v, pv_container_reg *reg, pv_item_track *items,            ...` |
| `annotate_flow_run` | function | `src/pv_container.c:794` | `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items,                  ...` |
| `border_side_cleared` | function | `src/pv_container.c:508` | `static int border_side_cleared(int width, int style)` |
| `border_side_off` | function | `src/pv_container.c:900` | `static int border_side_off(int style)` |
| `box_reg_find` | function | `src/pv_container.c:881` | `static int box_reg_find(const pv_box_reg *r, const lxb_dom_node_t *key)` |
| `box_reg_free` | function | `src/pv_container.c:893` | `void box_reg_free(pv_box_reg *r)` |
| `box_reg_has` | function | `src/pv_container.c:889` | `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node)` |
| `box_reg_id` | function | `src/pv_container.c:1173` | `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,                   ...` |
| `boxdef_from_style` | function | `src/pv_container.c:907` | `void boxdef_from_style(pv_box_def *d, const css_style *cs)` |
| `causes_block_break` | function | `src/pv_container.c:113` | `int causes_block_break(lxb_tag_id_t t, css_display display)` |
| `color_attr` | function | `src/pv_container.c:240` | `static int color_attr(lxb_dom_element_t *el, const char *name, size_t name_len)` |
| `cont_def_reset` | function | `src/pv_container.c:666` | `static void cont_def_reset(pv_cont_def *d)` |
| `cont_reg_free` | function | `src/pv_container.c:699` | `void cont_reg_free(pv_container_reg *reg)` |
| `cont_reg_init` | function | `src/pv_container.c:686` | `int cont_reg_init(pv_container_reg *reg, size_t cap)` |
| `container_id` | function | `src/pv_container.c:705` | `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node)` |
| `content` | function | `src/pv_container.c:218` | `* a <noscript> ancestor also suppresses content (the script would run, so the * fallback is hidden);` |
| `css_has_boxdeco` | function | `src/pv_container.c:533` | `int css_has_boxdeco(const css_style *cs)` |
| `css_has_hbox` | function | `src/pv_container.c:414` | `int css_has_hbox(const css_style *cs)` |
| `css_has_position` | function | `src/pv_container.c:501` | `static int css_has_position(const css_style *cs)` |
| `css_hbox_resolve` | function | `src/pv_container.c:435` | `void css_hbox_resolve(const css_style *cs, pv_box_info *out)` |
| `font_color_attr` | function | `src/pv_container.c:257` | `int font_color_attr(lxb_dom_element_t *el)` |
| `generates_box` | function | `src/pv_container.c:94` | `static int generates_box(lxb_tag_id_t t, css_display display)` |
| `generates_box_style` | function | `src/pv_container.c:106` | `int generates_box_style(lxb_tag_id_t t, const css_style *cs)` |
| `glyphs` | function | `src/pv_container.c:1075` | `* glyphs (the runs carry it as their fill source);` |
| `heading_level` | function | `src/pv_container.c:180` | `int heading_level(lxb_tag_id_t t)` |
| `here` | function | `src/pv_container.c:1021` | `* always 0 here (the engine sizes boxes by their content). An intrinsic * keyword on the block axis (CSS Sizing 3...` |
| `in_skipped_subtree` | function | `src/pv_container.c:221` | `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                      ...` |
| `is_block_like` | function | `src/pv_container.c:49` | `int is_block_like(lxb_tag_id_t t, css_display display)` |
| `is_block_like_style` | function | `src/pv_container.c:90` | `int is_block_like_style(lxb_tag_id_t t, const css_style *cs)` |
| `is_block_tag` | function | `src/pv_container.c:24` | `int is_block_tag(lxb_tag_id_t t)` |
| `is_skipped_tag` | function | `src/pv_container.c:192` | `static int is_skipped_tag(lxb_tag_id_t t)` |
| `it` | function | `src/pv_container.c:298` | `* it (they inherit in CSS). list_style drives the <li> marker (structural);` |
| `item_ordinal` | function | `src/pv_container.c:275` | `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item)` |
| `item_space_before` | function | `src/pv_container.c:260` | `static int item_space_before(const lxb_dom_node_t *item)` |
| `node_next` | function | `src/pv_container.c:14` | `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` |
| `node_tag` | function | `src/pv_container.c:213` | `lxb_tag_id_t node_tag(const lxb_dom_node_t *n)` |
| `pre_ancestor` | function | `src/pv_container.c:126` | `int pre_ancestor(const lxb_dom_node_t *n)` |
| `pseudo_box_reg` | function | `src/pv_container.c:1220` | `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,                           ...` |
| `pseudo_generates_box` | function | `src/pv_container.c:1251` | `int pseudo_generates_box(const css_style *ps)` |
| `pseudo_inline_reg` | function | `src/pv_container.c:1240` | `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,                       c...` |
| `pv_content_hidden` | function | `src/pv_container.c:302` | `int pv_content_hidden(int box_hidden, int run_visibility)` |
| `pv_control_frame_cleared` | function | `src/pv_container.c:514` | `int pv_control_frame_cleared(const css_style *cs)` |
| `pv_keep_data` | function | `src/pv_container.c:1292` | `void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d)` |
| `pv_lift_style` | function | `src/pv_container.c:1288` | `char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen)` |
| `pv_link_table` | function | `src/pv_container.c:1264` | `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *...` |
| `pv_mauto_of` | function | `src/pv_container.c:428` | `int pv_mauto_of(const css_style *cs)` |
| `pv_text_ext_merge` | function | `src/pv_container.c:340` | `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs)` |
| `pv_text_ext_reset` | function | `src/pv_container.c:308` | `void pv_text_ext_reset(pv_text_ext *e)` |
| `resolves` | function | `src/pv_container.c:78` | `* box_tree already resolves (R4/R8) had nothing to place -- every badge/close  * button/tooltip w...` |
| `text_node_is_blank` | function | `src/pv_container.c:137` | `int text_node_is_blank(const lxb_dom_node_t *c)` |
| `trying` | function | `src/pv_container.c:851` | `* a real page passes without trying (slashdot's front page saturates it), and past  * it box_reg_...` |
| `ua_field_background` | function | `src/pv_container.c:526` | `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color)` |
| `ua_tag_of` | function | `src/pv_container.c:158` | `bx_ua_tag ua_tag_of(lxb_tag_id_t t)` |
| `pv_cnt_attr` | function | `src/pv_counters.c:8` | `static const char *pv_cnt_attr(void *ctx, const char *name)` |
| `pv_cnt_enter` | function | `src/pv_counters.c:52` | `static int pv_cnt_enter(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,     ...` |
| `pv_cnt_exit` | function | `src/pv_counters.c:87` | `static void pv_cnt_exit(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,     ...` |
| `pv_cnt_resolve_field` | function | `src/pv_counters.c:21` | `static void pv_cnt_resolve_field(cnt_state *st, lxb_dom_element_t *el, char *field)` |
| `pv_counters_pass` | function | `src/pv_counters.c:104` | `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache)` |
| `PV_GEN_DEPTH_MAX` | macro | `src/pv_generated.c:12` | `#define PV_GEN_DEPTH_MAX` |
| `blank` | function | `src/pv_generated.c:22` | `static int blank(const char *s)` |
| `emit` | function | `src/pv_generated.c:43` | `static pv_status emit(pv_gen *g, lxb_dom_node_t *host, int which)` |
| `inside` | function | `src/pv_generated.c:27` | `static int inside(const lxb_dom_node_t *n, const lxb_dom_node_t *anc)` |
| `pv_gen_enter` | function | `src/pv_generated.c:141` | `pv_status pv_gen_enter(pv_gen *g, lxb_dom_node_t *host)` |
| `pv_gen_leave` | function | `src/pv_generated.c:161` | `pv_status pv_gen_leave(pv_gen *g, const lxb_dom_node_t *next, const lxb_dom_node_t *within)` |
| `takes_no_space` | function | `src/pv_generated.c:34` | `static int takes_no_space(const css_style *ps)` |
| `_POSIX_C_SOURCE` | macro | `src/pv_inline.c:6` | `#define _POSIX_C_SOURCE` |
| `area_lines` | function | `src/pv_inline.c:673` | `static void area_lines(const css_style *cs, unsigned name, int gl[4])` |
| `children_all_inline_block` | function | `src/pv_inline.c:139` | `static int children_all_inline_block(const lxb_dom_node_t *p, const css_sheet *sheet,            ...` |
| `col_has_free_space` | function | `src/pv_inline.c:192` | `static int col_has_free_space(const css_style *cs)` |
| `collapse_ws` | function | `src/pv_inline.c:1621` | `char *collapse_ws(const char *s, size_t n)` |
| `column_gap_candidate` | function | `src/pv_inline.c:309` | `static int column_gap_candidate(const lxb_dom_node_t *el, const css_sheet *sheet,                ...` |
| `column_item_gives_way` | function | `src/pv_inline.c:208` | `static int column_item_gives_way(const css_style *col, const css_style *item)` |
| `container` | function | `src/pv_inline.c:1311` | `* membership in this container (and none in any container further out,                  * since i...` |
| `css_has_hmargin` | function | `src/pv_inline.c:408` | `static int css_has_hmargin(const css_style *cs)` |
| `css_inline_boxdeco` | function | `src/pv_inline.c:1124` | `css_inline_boxdeco(cs) &&                            !is_layout_item(p, sheet, style_cache))` |
| `declares` | function | `src/pv_inline.c:884` | `* declares (ua_flow_box);` |
| `element_is_content_leaf` | function | `src/pv_inline.c:664` | `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet,                     ...` |
| `element_is_content_leaf_d` | function | `src/pv_inline.c:624` | `static int element_is_content_leaf_d(const lxb_dom_node_t *n, const css_sheet *sheet,            ...` |
| `flex_column_flows_as_block` | function | `src/pv_inline.c:197` | `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs,                    ...` |
| `flex_column_flows_as_block_uncached` | function | `src/pv_inline.c:215` | `static int flex_column_flows_as_block_uncached(const lxb_dom_node_t *el, const css_style *cs,    ...` |
| `float` | function | `src/pv_inline.c:1570` | `* genuinely nested float (oid != id) takes the deferred-column path. */     if (cont->float_oid =...` |
| `float_width_px` | function | `src/pv_inline.c:479` | `static int float_width_px(const css_style *cs)` |
| `fold_column_gap` | function | `src/pv_inline.c:284` | `static void fold_column_gap(const lxb_dom_node_t *el, css_style *cs,                             ...` |
| `has_flow_content` | function | `src/pv_inline.c:567` | `int has_flow_content(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet,...` |
| `holds_only` | function | `src/pv_inline.c:388` | `static int holds_only(const lxb_dom_node_t *el, const lxb_dom_node_t *inner, const css_sheet *she...` |
| `in_mixed_line` | function | `src/pv_inline.c:91` | `static int in_mixed_line(const lxb_dom_node_t *p, const css_sheet *sheet,                        ...` |
| `inline_raise` | function | `src/pv_inline.c:56` | `static void inline_raise(const lxb_dom_node_t *p, const css_style *cs,                          c...` |
| `inline_rel_shift` | function | `src/pv_inline.c:82` | `static void inline_rel_shift(const css_style *cs, pv_text_ext *ext)` |
| `is_anon_cell_row` | function | `src/pv_inline.c:335` | `static int is_anon_cell_row(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *cache)` |
| `is_bold_tag` | function | `src/pv_inline.c:20` | `static int is_bold_tag(lxb_tag_id_t t)` |
| `is_float_container_style` | function | `src/pv_inline.c:112` | `static int is_float_container_style(const css_style *cs)` |
| `is_hidden_input` | function | `src/pv_inline.c:378` | `static int is_hidden_input(const lxb_dom_node_t *n)` |
| `is_inline_level_style` | function | `src/pv_inline.c:47` | `static int is_inline_level_style(lxb_tag_id_t t, const css_style *cs)` |
| `is_italic_tag` | function | `src/pv_inline.c:25` | `static int is_italic_tag(lxb_tag_id_t t)` |
| `is_layout_container` | function | `src/pv_inline.c:319` | `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs,                           ...` |
| `is_mono_tag` | function | `src/pv_inline.c:30` | `static int is_mono_tag(lxb_tag_id_t t)` |
| `is_plain_wrapper` | function | `src/pv_inline.c:612` | `static int is_plain_wrapper(const lxb_dom_node_t *c, const css_style *cs)` |
| `it` | function | `src/pv_inline.c:167` | `* without it (minified markup) keeps the row gapless -- the mixed case is a known limit. */ stati...` |
| `item_sizes_itself` | function | `src/pv_inline.c:455` | `static int item_sizes_itself(const lxb_dom_node_t *el, const css_style *cs,                      ...` |
| `li_is_list_item` | function | `src/pv_inline.c:471` | `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet,                            ...` |
| `margins` | function | `src/pv_inline.c:1175` | `* margins (boxdef_from_style) and the painter applies them when                          * it ope...` |
| `media_has_source` | function | `src/pv_inline.c:650` | `int media_has_source(const lxb_dom_node_t *n)` |
| `mono_generic_size` | function | `src/pv_inline.c:38` | `void mono_generic_size(const pv_text_ext *ext, int *font_scale)` |
| `node_tag` | function | `src/pv_inline.c:833` | `&& node_tag(p) != LXB_TAG_TD && node_tag(p) != LXB_TAG_TH && is_inline_level_style(t, cs);` |
| `opens` | function | `src/pv_inline.c:1059` | `* painter applies it when the box opens (band/shared context) — seeding              * it onto ru...` |
| `outermost` | function | `src/pv_inline.c:999` | `* nearest IS the outermost (single-level float, old path). */ cont->float_oid = container_id(float_reg, p);` |
| `parse_dim` | function | `src/pv_inline.c:1651` | `int parse_dim(const lxb_char_t *s, size_t len)` |
| `pv_element_has_before` | function | `src/pv_inline.c:554` | `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,                             ...` |
| `pv_frame_marked` | function | `src/pv_inline.c:1642` | `int pv_frame_marked(const lxb_dom_node_t *n)` |
| `resolve_context` | function | `src/pv_inline.c:684` | `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                        ...` |
| `row_lone_float_side` | function | `src/pv_inline.c:120` | `static int row_lone_float_side(const lxb_dom_node_t *p, const css_sheet *sheet,                  ...` |
| `stops_decoration` | function | `src/pv_inline.c:419` | `static int stops_decoration(const lxb_dom_node_t *p, const css_style *cs,                        ...` |
| `subtree_has_own_text` | function | `src/pv_inline.c:590` | `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                    ...` |
| `walk` | function | `src/pv_inline.c:1451` | `* far on this walk (they are all inside this element). */                          /* The innermo...` |
| `pv_links_add` | function | `src/pv_links.c:41` | `int pv_links_add(pv_links *l, dom_node_id node, int32_t href)` |
| `pv_links_clear` | function | `src/pv_links.c:16` | `void pv_links_clear(pv_links *l)` |
| `pv_links_copy` | function | `src/pv_links.c:60` | `int pv_links_copy(pv_links *dst, const pv_links *src)` |
| `pv_links_find` | function | `src/pv_links.c:54` | `const char *pv_links_find(const pv_links *l, dom_node_id node)` |
| `pv_links_href` | function | `src/pv_links.c:24` | `int pv_links_href(pv_links *l, const char *href, size_t len)` |
| `URL` | function | `src/pv_live.c:1144` | `* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);` |
| `_POSIX_C_SOURCE` | macro | `src/pv_live.c:5` | `#define _POSIX_C_SOURCE` |
| `after_wbr` | function | `src/pv_live.c:31` | `static int after_wbr(const lxb_dom_node_t *n)` |
| `block` | function | `src/pv_live.c:1460` | `* block (Gecko): it never resolves as its own block here. */ if (!br_oof) (void)oof_line_step(&oofl, 0...` |
| `block_id` | function | `src/pv_live.c:1001` | `* box block_id (spec/float.md §7d, slashdot rail): without an * anchor the layout layer cannot position it and it...` |
| `box_outside_table` | function | `src/pv_live.c:19` | `static int box_outside_table(const pv_box_reg *br, int box, const lxb_dom_node_t *table)` |
| `build_tree` | function | `src/pv_live.c:73` | `static pv_status build_tree(const hp_document *doc, int js_enabled, int reader,                  ...` |
| `content` | function | `src/pv_live.c:1214` | `* gate is the SAME as for elements with content (is_block_like + * css_has_boxdeco): whether a box exists is decided...` |
| `control` | function | `src/pv_live.c:544` | `* caret_color tints the caret of the focused control (2026-07-10). */ pv_set_text_ext(v, &ctl_ext);` |
| `downstream` | function | `src/pv_live.c:882` | `* downstream (rp_evaluate rejects it). A bare <img> * with nothing to show keeps the old skip. */ const css_style...` |
| `engine` | function | `src/pv_live.c:1837` | `* layout engine (contiguous item gather) drops every cell onto its own row and          * a 2-col...` |
| `flow` | function | `src/pv_live.c:1704` | `* it is removed from flow (CSS 2.1 9.7), so neither a block change nor * a pending break may flush the band through...` |
| `height` | function | `src/pv_live.c:809` | `* times its height (jkanime's donghuas/ovas panes). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);` |
| `inside` | function | `src/pv_live.c:201` | `* page inside (the top one collapses with the first child's margin), so a * margin-only body stays box-less. */...` |
| `it` | function | `src/pv_live.c:850` | `* pipeline never fetches it (render_doc/the painter look the frame up). */ int fr = snprintf(frame_src, sizeof...` |
| `line` | function | `src/pv_live.c:1846` | `* to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);` |
| `line_strut` | function | `src/pv_live.c:53` | `static int line_strut(const lxb_dom_node_t *n, const css_style *cs, const pv_container_reg *reg, ...` |
| `prefix_zwsp` | function | `src/pv_live.c:42` | `static char *prefix_zwsp(const char *s)` |
| `pv_build_live` | function | `src/pv_live.c:62` | `pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader,                      ...` |
| `px` | function | `src/pv_live.c:721` | `* the viewBox extent for intrinsic px (slashdot social-icon balloon). */                 if (iw <...` |
| `would` | function | `src/pv_live.c:1653` | `* one its text would (bg), like the element's own text. */ pv_set_bgcolor(v, bg);` |
| `_POSIX_C_SOURCE` | macro | `src/pv_media.c:6` | `#define _POSIX_C_SOURCE` |
| `acquire_page_sheet` | function | `src/pv_media.c:272` | `shc_sheet *acquire_page_sheet(dr_table *refs, lxb_dom_node_t *root, const char *extern_css,      ...` |
| `add_options` | function | `src/pv_media.c:458` | `static int add_options(sm_buf *b, const lxb_dom_node_t *node, unsigned off, int in_group)` |
| `ascii_ieq` | function | `src/pv_media.c:318` | `static int ascii_ieq(const char *s, const char *lit)` |
| `attr_dup` | function | `src/pv_media.c:330` | `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen)` |
| `attributes` | function | `src/pv_media.c:225` | `* carries those attributes (spec/css.md, "Root matcher"). */ int root_els_match(void *ctx, const ...` |
| `classify_input` | function | `src/pv_media.c:412` | `pv_input_type classify_input(const char *type)` |
| `collect_text` | function | `src/pv_media.c:388` | `char *collect_text(const lxb_dom_node_t *el)` |
| `control_lock` | function | `src/pv_media.c:446` | `int control_lock(lxb_dom_element_t *el)` |
| `dimensions` | function | `src/pv_media.c:157` | `* viewport dimensions (data: inline detection, <picture> <source> scanning). */ void srcset_first...` |
| `find_body` | function | `src/pv_media.c:189` | `lxb_dom_node_t *find_body(lxb_dom_node_t *root)` |
| `find_root_els` | function | `src/pv_media.c:196` | `pv_root_els find_root_els(lxb_dom_node_t *root)` |
| `form_for` | function | `src/pv_media.c:359` | `int form_for(const form_table *ft, const lxb_dom_node_t *n,                     const lxb_dom_nod...` |
| `forms_add` | function | `src/pv_media.c:339` | `int forms_add(form_table *ft, const lxb_dom_node_t *node)` |
| `forms_free` | function | `src/pv_media.c:311` | `void forms_free(form_table *ft)` |
| `has_attr` | function | `src/pv_media.c:440` | `static int has_attr(lxb_dom_element_t *el, const char *name)` |
| `present` | function | `src/pv_media.c:16` | `* when no width descriptors are present (density-only or bare URLs). */ void srcset_best_url(cons...` |
| `root_style_dup` | function | `src/pv_media.c:209` | `char *root_style_dup(const pv_root_els *roots)` |
| `srcset_slot_width` | function | `src/pv_media.c:111` | `int srcset_slot_width(const lxb_char_t *sizes, size_t slen,                               int vie...` |
| `string` | function | `src/pv_media.c:236` | `* Returns a heap string (caller frees) or NULL when neither carries a class —  * NULL simply mean...` |
| `under_unrendered` | function | `src/pv_media.c:375` | `static int under_unrendered(const lxb_dom_node_t *n, const lxb_dom_node_t *el)` |
| `_POSIX_C_SOURCE` | macro | `src/pv_style.c:6` | `#define _POSIX_C_SOURCE` |
| `ancestor` | function | `src/pv_style.c:1314` | `* box of its nearest positioned ancestor (10.1). Fixed (the viewport) and anything else is indefi...` |
| `attr_type_is` | function | `src/pv_style.c:422` | `static int attr_type_is(const char *type, size_t tl, const char *want)` |
| `blockify_column_item` | function | `src/pv_style.c:552` | `static void blockify_column_item(lxb_dom_element_t *el, css_style *cs)` |
| `box_reg_id_ex` | function | `src/pv_style.c:1116` | `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,                ...` |
| `builder` | function | `src/pv_style.c:1283` | `* unresolvable in this flat builder (no containing width in hand). box-sizing:border-box  * (the ...` |
| `cached_element_style` | function | `src/pv_style.c:950` | `css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,                    ...` |
| `cached_element_style_ref` | function | `src/pv_style.c:789` | `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,         ...` |
| `cached_pseudo_style` | function | `src/pv_style.c:1194` | `css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,                     ...` |
| `clears_floats` | function | `src/pv_style.c:1086` | `int clears_floats(const css_style *cs)` |
| `column_stretches` | function | `src/pv_style.c:544` | `static int column_stretches(const css_style *cs)` |
| `contains_floats` | function | `src/pv_style.c:1091` | `static int contains_floats(const lxb_dom_node_t *node, const css_style *cs,                      ...` |
| `css_replaced_h_fixed` | function | `src/pv_style.c:1265` | `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,                          ...` |
| `css_to_fx_justify` | function | `src/pv_style.c:1375` | `int css_to_fx_justify(css_justify j)` |
| `css_width_declared` | function | `src/pv_style.c:417` | `static int css_width_declared(const css_style *cs)` |
| `flatten_text_flex` | function | `src/pv_style.c:583` | `static void flatten_text_flex(const lxb_dom_element_t *el, css_style *cs, int parent_disp)` |
| `holds_plain_text` | function | `src/pv_style.c:570` | `static int holds_plain_text(const lxb_dom_node_t *n)` |
| `inherited_text_color` | function | `src/pv_style.c:1015` | `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,                     ...` |
| `input_face` | function | `src/pv_style.c:430` | `static ua_face input_face(lxb_dom_element_t *el, lxb_tag_id_t t)` |
| `is_inline_container_style` | function | `src/pv_style.c:1032` | `int is_inline_container_style(const css_style *cs)` |
| `is_list_tag` | function | `src/pv_style.c:638` | `static int is_list_tag(lxb_tag_id_t t)` |
| `legend_child` | function | `src/pv_style.c:600` | `static const lxb_dom_node_t *legend_child(const lxb_dom_node_t *fs)` |
| `nearest_ancestor_definite_height` | function | `src/pv_style.c:1351` | `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base,        ...` |
| `opens_with_element` | function | `src/pv_style.c:644` | `static int opens_with_element(const lxb_dom_node_t *n)` |
| `parent_is_author_container` | function | `src/pv_style.c:1043` | `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,               ...` |
| `parse_pct_attr` | function | `src/pv_style.c:1358` | `int parse_pct_attr(const lxb_char_t *s, size_t len)` |
| `pseudo_inline_box` | function | `src/pv_style.c:21` | `int pseudo_inline_box(const css_style *ps)` |
| `pseudo_is_block` | function | `src/pv_style.c:49` | `int pseudo_is_block(const css_style *ps)` |
| `pseudo_is_oof` | function | `src/pv_style.c:12` | `int pseudo_is_oof(const css_style *ps)` |
| `pseudo_key` | function | `src/pv_style.c:55` | `const void *pseudo_key(const lxb_dom_node_t *el, int which)` |
| `pseudo_text_ext` | function | `src/pv_style.c:39` | `void pseudo_text_ext(pv_text_ext *e, const css_style *ps)` |
| `pv_apply_pres_hints` | function | `src/pv_style.c:333` | `static void pv_apply_pres_hints(lxb_dom_element_t *el, css_style *cs)` |
| `pv_cache_find` | function | `src/pv_style.c:146` | `static long pv_cache_find(const pv_style_cache *cache, const lxb_dom_node_t *node)` |
| `pv_cache_put` | function | `src/pv_style.c:171` | `static void pv_cache_put(pv_style_cache *cache, const lxb_dom_node_t *node,                      ...` |
| `pv_cache_reindex` | function | `src/pv_style.c:67` | `static void pv_cache_reindex(pv_style_cache *c)` |
| `pv_cached_font_px` | function | `src/pv_style.c:166` | `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node)` |
| `pv_cached_style` | function | `src/pv_style.c:157` | `css_style *pv_cached_style(pv_style_cache *cache, const lxb_dom_node_t *node)` |
| `pv_cached_vars` | function | `src/pv_style.c:1388` | `const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n)` |
| `pv_cell_table` | function | `src/pv_style.c:317` | `static lxb_dom_element_t *pv_cell_table(lxb_dom_element_t *el)` |
| `pv_cq_push` | function | `src/pv_style.c:244` | `static const cmq_container *pv_cq_push(pv_style_cache *cache, const lxb_dom_node_t *node,        ...` |
| `pv_generates_items` | function | `src/pv_style.c:1028` | `int pv_generates_items(const css_style *cs)` |
| `pv_hint_attr` | function | `src/pv_style.c:290` | `static const char *pv_hint_attr(void *ctx, const char *name, size_t *len)` |
| `pv_parent_element` | function | `src/pv_style.c:283` | `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el)` |
| `pv_ptr_hash` | function | `src/pv_style.c:59` | `static size_t pv_ptr_hash(const void *p)` |
| `pv_resolve_block_sizes` | function | `src/pv_style.c:706` | `static pv_def_h pv_resolve_block_sizes(css_style *cs, pv_def_h in)` |
| `pv_scheme_init` | function | `src/pv_style.c:512` | `void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark)` |
| `pv_style_cache_free` | function | `src/pv_style.c:99` | `void pv_style_cache_free(pv_style_cache *c)` |
| `pv_style_cache_init` | function | `src/pv_style.c:77` | `int pv_style_cache_init(pv_style_cache *c)` |
| `pv_style_cache_reserve` | function | `src/pv_style.c:121` | `void pv_style_cache_reserve(pv_style_cache *c, size_t n)` |
| `pv_ua_control_def` | function | `src/pv_style.c:489` | `void pv_ua_control_def(pv_input_type type, dom_node_id node, pv_box_def *out)` |
| `pv_var_push` | function | `src/pv_style.c:221` | `static const cvr_chain *pv_var_push(pv_style_cache *cache, cvr_table *own,                       ...` |
| `px_or_0` | function | `src/pv_style.c:1226` | `static int px_or_0(int v)` |
| `settle_current_color` | function | `src/pv_style.c:1074` | `static void settle_current_color(pv_box_def *d, const lxb_dom_node_t *node,                      ...` |
| `settle_scheme` | function | `src/pv_style.c:533` | `static void settle_scheme(css_style *cs, const pv_style_cache *cache, int parent, int is_root)` |
| `size` | function | `src/pv_style.c:1236` | `* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */ void apply_css_...` |
| `subtree_is_oof` | function | `src/pv_style.c:1214` | `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,                           pv...` |
| `ua_caption` | function | `src/pv_style.c:630` | `static void ua_caption(css_style *cs, const css_style *table)` |
| `ua_control_box` | function | `src/pv_style.c:449` | `static void ua_control_box(css_style *cs, ua_face face)` |
| `ua_face` | enum | `src/pv_style.c:427` | `` |
| `ua_fieldset` | function | `src/pv_style.c:681` | `static void ua_fieldset(css_style *cs, double font)` |
| `ua_flow_box` | function | `src/pv_style.c:657` | `static void ua_flow_box(const lxb_dom_element_t *el, css_style *cs, double font)` |
| `ua_legend` | function | `src/pv_style.c:608` | `static void ua_legend(const lxb_dom_element_t *el, css_style *cs, const css_style *fs, int behind)` |
| `SVM_MAX_DEFS` | macro | `src/pv_svg_markup.c:60` | `#define SVM_MAX_DEFS` |
| `pv_svg_markup` | function | `src/pv_svg_markup.c:182` | `char *pv_svg_markup(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache,      ...` |
| `svm_buf` | struct | `src/pv_svg_markup.c:16` | `` |
| `svm_by_id` | function | `src/pv_svg_markup.c:145` | `static const lxb_dom_node_t *svm_by_id(const lxb_dom_node_t *root, const lxb_char_t *id, size_t n)` |
| `svm_escaped` | function | `src/pv_svg_markup.c:41` | `static void svm_escaped(svm_buf *o, const lxb_char_t *s, size_t n, int attr)` |
| `svm_foreign_defs` | function | `src/pv_svg_markup.c:158` | `static void svm_foreign_defs(svm_buf *o, const lxb_dom_node_t *svg, const css_sheet *sheet,      ...` |
| `svm_href_id` | function | `src/pv_svg_markup.c:129` | `static const lxb_char_t *svm_href_id(lxb_dom_element_t *el, size_t *n)` |
| `svm_next` | function | `src/pv_svg_markup.c:139` | `static const lxb_dom_node_t *svm_next(const lxb_dom_node_t *n, const lxb_dom_node_t *root)` |
| `svm_node` | function | `src/pv_svg_markup.c:74` | `static void svm_node(svm_buf *o, const lxb_dom_node_t *n, int root, int depth,                   ...` |
| `svm_paint` | function | `src/pv_svg_markup.c:62` | `static void svm_paint(svm_buf *o, const char *name, int v)` |
| `svm_put` | function | `src/pv_svg_markup.c:22` | `static void svm_put(svm_buf *o, const char *s, size_t n)` |
| `svm_puts` | function | `src/pv_svg_markup.c:38` | `static void svm_puts(svm_buf *o, const char *s)` |
| `UA_BOX` | macro | `src/render_doc.c:377` | `#define UA_BOX(id)` |
| `place` | function | `src/render_doc.c:263` | `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...` |
| `rd_at` | function | `src/render_doc.c:931` | `const rd_block *rd_at(const rd_doc *d, size_t i)` |
| `rd_block_heading_level` | function | `src/render_doc.c:968` | `int rd_block_heading_level(const rd_block *b)` |
| `rd_block_tag` | function | `src/render_doc.c:979` | `const char *rd_block_tag(const rd_block *b)` |
| `rd_box_at` | function | `src/render_doc.c:940` | `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)` |
| `rd_box_count` | function | `src/render_doc.c:936` | `size_t rd_box_count(const rd_doc *d)` |
| `rd_build` | function | `src/render_doc.c:412` | `rd_status rd_build(const pv_view *view, rdp_caps caps,                    const char *top_level_u...` |
| `rd_canvas_find` | function | `src/render_doc.c:918` | `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)` |
| `rd_cont_at` | function | `src/render_doc.c:949` | `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)` |
| `rd_cont_count` | function | `src/render_doc.c:945` | `size_t rd_cont_count(const rd_doc *d)` |
| `rd_copy_font` | function | `src/render_doc.c:223` | `static int rd_copy_font(rd_block *lb, const pv_run *r)` |
| `rd_count` | function | `src/render_doc.c:927` | `size_t rd_count(const rd_doc *d)` |
| `rd_free` | function | `src/render_doc.c:896` | `void rd_free(rd_doc *d)` |
| `rd_image_fail_label` | function | `src/render_doc.c:1044` | `const char *rd_image_fail_label(img_fail_reason reason)` |
| `rd_image_label` | function | `src/render_doc.c:1033` | `const char *rd_image_label(rdp_img_decision d)` |
| `rd_image_url` | function | `src/render_doc.c:914` | `const char *rd_image_url(const rd_doc *d, const char *url)` |
| `rd_input_invisible` | function | `src/render_doc.c:1029` | `int rd_input_invisible(int input_type)` |
| `rd_input_label` | function | `src/render_doc.c:1009` | `const char *rd_input_label(int input_type)` |
| `rd_kind_name` | function | `src/render_doc.c:954` | `const char *rd_kind_name(rd_kind k)` |
| `rd_link_of` | function | `src/render_doc.c:923` | `const char *rd_link_of(const rd_doc *d, dom_node_id node)` |
| `rd_push` | function | `src/render_doc.c:60` | `static int rd_push(rd_doc *d, rd_kind kind, int heading_level, int block_break,                  ...` |
| `rd_push_input` | function | `src/render_doc.c:235` | `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)` |
| `resolve_image_decision` | function | `src/render_doc.c:273` | `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,         ...` |
| `too` | function | `src/render_doc.c:311` | `* that would not fit is cleared too (never truncated-and-fetched). */ static void gate_box_image_...` |
| `ua_box_keep` | function | `src/render_doc.c:329` | `static void ua_box_keep(pv_input_type type, const pv_view *view, size_t i, int *map, pv_box_def *...` |
| `ua_controls` | function | `src/render_doc.c:338` | `static int ua_controls(rd_doc *d, const pv_view *view)` |
| `unset` | function | `src/render_doc.c:856` | `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...` |
| `utf8_sanitized_dup` | function | `src/render_doc.c:28` | `static char *utf8_sanitized_dup(const char *s)` |
| `rdp_caps_safe` | function | `src/render_policy.c:17` | `rdp_caps rdp_caps_safe(void)` |
| `rdp_image_decision` | function | `src/render_policy.c:28` | `rdp_img_decision rdp_image_decision(rdp_caps caps,                                     const char...` |
| `rdp_images_warning` | function | `src/render_policy.c:71` | `const char *rdp_images_warning(void)` |
| `rdp_img_reason` | function | `src/render_policy.c:60` | `const char *rdp_img_reason(rdp_img_decision d)` |
| `rdp_is_tracking_pixel` | function | `src/render_policy.c:22` | `int rdp_is_tracking_pixel(int w, int h)` |
| `_POSIX_C_SOURCE` | macro | `src/renderer.c:7` | `#define _POSIX_C_SOURCE` |
| `child_render` | function | `src/renderer.c:25` | `static void child_render(int wfd, const char *html, size_t len)` |
| `rd_render_html` | function | `src/renderer.c:70` | `rd_status rd_render_html(const char *html, size_t len, rd_result *out)` |
| `rd_result_free` | function | `src/renderer.c:120` | `void rd_result_free(rd_result *out)` |
| `read_field` | function | `src/renderer.c:53` | `static int read_field(int fd, char **out, size_t *out_len)` |
| `write_full` | function | `src/renderer.c:40` | `&& write_full(wfd, &tl, sizeof tl) == 0 && (tl == 0 \|\| write_full(wfd, title, tl) == 0) && write_full(wfd, &xl...` |
| `ACCEPT_DOC` | macro | `src/req_meta.c:9` | `#define ACCEPT_DOC` |
| `ACCEPT_FONT` | macro | `src/req_meta.c:11` | `#define ACCEPT_FONT` |
| `ACCEPT_IMAGE` | macro | `src/req_meta.c:10` | `#define ACCEPT_IMAGE` |
| `ACCEPT_MEDIA` | macro | `src/req_meta.c:12` | `#define ACCEPT_MEDIA` |
| `attr_of` | function | `src/req_meta.c:220` | `static int attr_of(const char *p, const char *e, const char *name, const char **v, size_t *vn)` |
| `authority_of` | function | `src/req_meta.c:44` | `static int authority_of(const char *url, const char **scheme, const char **a, const char **b)` |
| `dest_row` | struct | `src/req_meta.c:14` | `` |
| `full_url` | function | `src/req_meta.c:127` | `static int full_url(const char *initiator, const char *oi, char *out, size_t cap)` |
| `origin_is_overlay` | function | `src/req_meta.c:108` | `static int origin_is_overlay(const char *origin)` |
| `origin_only` | function | `src/req_meta.c:117` | `static int origin_only(const char *oi, char *out, size_t cap)` |
| `rp_token` | function | `src/req_meta.c:182` | `static rqm_rpolicy rp_token(const char *s, size_t n)` |
| `rqm_accept` | function | `src/req_meta.c:36` | `const char *rqm_accept(rqm_dest d)` |
| `rqm_dest_line` | function | `src/req_meta.c:40` | `const char *rqm_dest_line(rqm_dest d)` |
| `rqm_dest_token` | function | `src/req_meta.c:37` | `const char *rqm_dest_token(rqm_dest d)` |
| `rqm_get_ask` | function | `src/req_meta.c:317` | `rqm_ask rqm_get_ask(void)` |
| `rqm_is_navigation` | function | `src/req_meta.c:41` | `int rqm_is_navigation(rqm_dest d)` |
| `rqm_mode` | function | `src/req_meta.c:38` | `const char *rqm_mode(rqm_dest d)` |
| `rqm_origin` | function | `src/req_meta.c:282` | `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method,        ...` |
| `rqm_origin_of` | function | `src/req_meta.c:61` | `int rqm_origin_of(const char *url, char *out, size_t cap)` |
| `rqm_priority` | function | `src/req_meta.c:39` | `const char *rqm_priority(rqm_dest d)` |
| `rqm_referer` | function | `src/req_meta.c:170` | `int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap)` |
| `rqm_referer_policy` | function | `src/req_meta.c:143` | `int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p,      ...` |
| `rqm_rp_from_html` | function | `src/req_meta.c:251` | `rqm_rpolicy rqm_rp_from_html(const char *html, size_t n)` |
| `rqm_rp_meta` | function | `src/req_meta.c:204` | `rqm_rpolicy rqm_rp_meta(const char *s, size_t n)` |
| `rqm_rp_parse` | function | `src/req_meta.c:190` | `rqm_rpolicy rqm_rp_parse(const char *s, size_t n)` |
| `rqm_set_ask` | function | `src/req_meta.c:316` | `rqm_ask rqm_set_ask(rqm_ask a)` |
| `rqm_site_of` | function | `src/req_meta.c:86` | `rqm_site rqm_site_of(const char *initiator, const char *target)` |
| `rqm_site_token` | function | `src/req_meta.c:97` | `const char *rqm_site_token(rqm_site s)` |
| `rqm_take_dest` | function | `src/req_meta.c:302` | `const char *rqm_take_dest(const char *block, rqm_dest *d)` |
| `ws_char` | function | `src/req_meta.c:179` | `static int ws_char(char c)` |
| `RP_MAX_HOST` | macro | `src/request_policy.c:17` | `#define RP_MAX_HOST` |
| `RP_MAX_LABELS` | macro | `src/request_policy.c:18` | `#define RP_MAX_LABELS` |
| `ci_starts_with` | function | `src/request_policy.c:26` | `static int ci_starts_with(const char *s, const char *prefix)` |
| `hdr_forbidden` | function | `src/request_policy.c:184` | `static int hdr_forbidden(const char *n, size_t len)` |
| `hdr_lower` | function | `src/request_policy.c:162` | `static int hdr_lower(int c)` |
| `hdr_name_has_prefix` | function | `src/request_policy.c:171` | `static int hdr_name_has_prefix(const char *a, size_t alen, const char *lit)` |
| `hdr_name_ieq` | function | `src/request_policy.c:164` | `static int hdr_name_ieq(const char *a, size_t alen, const char *lit)` |
| `hdr_token_char` | function | `src/request_policy.c:178` | `static int hdr_token_char(unsigned char c)` |
| `lower` | function | `src/request_policy.c:22` | `static char lower(char c)` |
| `psl_cmp` | function | `src/request_policy.c:36` | `static int psl_cmp(const void *key, const void *elem)` |
| `psl_in` | function | `src/request_policy.c:40` | `static int psl_in(const char *const *arr, size_t n, const char *key)` |
| `public_suffix_labels` | function | `src/request_policy.c:48` | `static size_t public_suffix_labels(const char *host, const size_t *off, size_t n)` |
| `rp_evaluate` | function | `src/request_policy.c:143` | `rp_decision rp_evaluate(const char *top_level_url, const char *request_url)` |
| `rp_headers_drop` | function | `src/request_policy.c:247` | `void rp_headers_drop(char *lines, const char *name)` |
| `rp_host_of` | function | `src/request_policy.c:76` | `int rp_host_of(const char *url, char *out, size_t out_size)` |
| `rp_method_ok` | function | `src/request_policy.c:263` | `int rp_method_ok(const char *m)` |
| `rp_redirect_to_get` | function | `src/request_policy.c:274` | `int rp_redirect_to_get(long code, const char *method)` |
| `rp_same_site` | function | `src/request_policy.c:134` | `int rp_same_site(const char *top_level_url, const char *request_url)` |
| `rp_sanitize_request_headers` | function | `src/request_policy.c:197` | `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap)` |
| `rp_site_of` | function | `src/request_policy.c:102` | `int rp_site_of(const char *host, char *out, size_t out_size)` |
| `clamp_coord` | function | `src/scroll_req.c:10` | `static int32_t clamp_coord(double v)` |
| `clamp_count` | function | `src/scroll_req.c:17` | `static int32_t clamp_count(size_t n)` |
| `coord_ok` | function | `src/scroll_req.c:33` | `static int coord_ok(int32_t v)` |
| `element_scroll` | function | `src/scroll_req.c:60` | `static double element_scroll(int block, double cur, double h, double pt, double pb,              ...` |
| `srq_decode` | function | `src/scroll_req.c:37` | `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out)` |
| `srq_encode` | function | `src/scroll_req.c:21` | `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N])` |
| `srq_smooth` | function | `src/scroll_req.c:110` | `int srq_smooth(const srq_req *r, int root_smooth)` |
| `srq_target` | function | `src/scroll_req.c:80` | `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom,             ...` |
| `SF_COOKIE_HEADER_MAX` | macro | `src/secure_fetch.c:185` | `#define SF_COOKIE_HEADER_MAX` |
| `SF_COOKIE_MAX` | macro | `src/secure_fetch.c:184` | `#define SF_COOKIE_MAX` |
| `SF_GUARD_HOST_MAX` | macro | `src/secure_fetch.c:541` | `#define SF_GUARD_HOST_MAX` |
| `SF_RCACHE_SLOTS` | macro | `src/secure_fetch.c:1456` | `#define SF_RCACHE_SLOTS` |
| `SF_RCACHE_TTL_S` | macro | `src/secure_fetch.c:1457` | `#define SF_RCACHE_TTL_S` |
| `_POSIX_C_SOURCE` | macro | `src/secure_fetch.c:12` | `#define _POSIX_C_SOURCE` |
| `add_header` | function | `src/secure_fetch.c:942` | `static int add_header(struct curl_slist **h, const char *line)` |
| `add_header_kv` | function | `src/secure_fetch.c:956` | `static int add_header_kv(struct curl_slist **h, const char *name, const char *value)` |
| `body_sink` | struct | `src/secure_fetch.c:518` | `` |
| `cfg` | type_alias | `src/secure_fetch.c:1548` | `typedef struct sf_hop { sf_config cfg;` |
| `ci_index` | function | `src/secure_fetch.c:64` | `static long ci_index(const char *haystack, const char *needle)` |
| `ci_starts_with` | function | `src/secure_fetch.c:52` | `static int ci_starts_with(const char *haystack, const char *prefix)` |
| `configuration` | function | `src/secure_fetch.c:1330` | `* configuration (version, curves, ciphers, verification) matches, and sf_enforce_policy still * runs on the live...` |
| `cookies_for` | function | `src/secure_fetch.c:187` | `static size_t cookies_for(const char *url, int http_only, char *out, size_t outsz)` |
| `copy_bounded` | function | `src/secure_fetch.c:578` | `static void copy_bounded(char *dst, size_t dstsz, const char *src)` |
| `copy_checked` | function | `src/secure_fetch.c:367` | `static int copy_checked(char *dst, size_t dstsz, const char *src)` |
| `database` | function | `src/secure_fetch.c:593` | `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...` |
| `fetch_ctx` | struct | `src/secure_fetch.c:543` | `` |
| `get_follow` | function | `src/secure_fetch.c:1593` | `static sf_status get_follow(sf_hop *hop, const char *url, sf_response *out, int max_redirects)` |
| `get_negotiated_group_name` | function | `src/secure_fetch.c:589` | `static const char *get_negotiated_group_name(SSL *ssl)` |
| `group` | function | `src/secure_fetch.c:607` | `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);` |
| `header_cb` | function | `src/secure_fetch.c:658` | `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)` |
| `header_value_clean` | function | `src/secure_fetch.c:273` | `static int header_value_clean(const char *s)` |
| `hop_becomes_get` | function | `src/secure_fetch.c:1897` | `static int hop_becomes_get(sf_hop *h)` |
| `hop_drop_header` | function | `src/secure_fetch.c:1554` | `static int hop_drop_header(sf_hop *h, const char *name)` |
| `hop_to` | function | `src/secure_fetch.c:1568` | `static sf_status hop_to(sf_hop *h, const char *from, const char *to, const char *method, const sf...` |
| `inspect_chain` | function | `src/secure_fetch.c:757` | `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)` |
| `lines_put` | function | `src/secure_fetch.c:1158` | `static void lines_put(char *out, size_t cap, size_t *n, const char *name, const char *value)` |
| `list` | function | `src/secure_fetch.c:1056` | `* group list (a test forcing a classical KE) is honoured. */ curl_easy_setopt(curl, CURLOPT_SSL_EC_CURVES...` |
| `module` | function | `src/secure_fetch.c:441` | `* pure url module (DRY);` |
| `name_is_pq_sig` | function | `src/secure_fetch.c:747` | `static int name_is_pq_sig(int pknid)` |
| `progress` | function | `src/secure_fetch.c:527` | `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);` |
| `rcache_put_ram` | function | `src/secure_fetch.c:1489` | `static int rcache_put_ram(const char *from, const char *to, time_t now)` |
| `redirect` | function | `src/secure_fetch.c:1105` | `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a      * different orig...` |
| `refused` | function | `src/secure_fetch.c:815` | `* a private peer is then refused (fail closed). */ static void sf_guard_init(fetch_ctx *ctx, cons...` |
| `request_follow` | function | `src/secure_fetch.c:1908` | `static sf_status request_follow(sf_hop *h, const char *url, const char *method, const void *body,...` |
| `sf_accept_encoding` | function | `src/secure_fetch.c:950` | `static const char *sf_accept_encoding(void)` |
| `sf_accept_language_or_default` | function | `src/secure_fetch.c:283` | `const char *sf_accept_language_or_default(const char *lang)` |
| `sf_add_request_meta` | function | `src/secure_fetch.c:965` | `static int sf_add_request_meta(struct curl_slist **hdrs, const char *url, const sf_config *local,...` |
| `sf_attempt_get` | function | `src/secure_fetch.c:1851` | `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,         ...` |
| `sf_attempt_post` | function | `src/secure_fetch.c:1857` | `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,        ...` |
| `sf_check_chain_policy` | function | `src/secure_fetch.c:326` | `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)` |
| `sf_check_group_is_pq` | function | `src/secure_fetch.c:317` | `sf_status sf_check_group_is_pq(const char *negotiated_group)` |
| `sf_check_tls_version` | function | `src/secure_fetch.c:312` | `sf_status sf_check_tls_version(const char *negotiated_version)` |
| `sf_ci_prefix` | function | `src/secure_fetch.c:448` | `static int sf_ci_prefix(const char *s, const char *p)` |
| `sf_config_default` | function | `src/secure_fetch.c:242` | `sf_config sf_config_default(void)` |
| `sf_cookie_header_for` | function | `src/secure_fetch.c:217` | `size_t sf_cookie_header_for(const char *url, char *out, size_t outsz)` |
| `sf_cookie_line_matches` | function | `src/secure_fetch.c:114` | `int sf_cookie_line_matches(const char *line, const char *host, const char *path,                 ...` |
| `sf_cookie_put` | function | `src/secure_fetch.c:221` | `void sf_cookie_put(const char *url, const char *namevalue)` |
| `sf_cookie_sent_for` | function | `src/secure_fetch.c:219` | `size_t sf_cookie_sent_for(const char *url, char *out, size_t outsz)` |
| `sf_document_url` | function | `src/secure_fetch.c:383` | `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)` |
| `sf_downgrade_of` | function | `src/secure_fetch.c:1842` | `static int sf_downgrade_of(sf_policy p)` |
| `sf_enforce_policy` | function | `src/secure_fetch.c:336` | `sf_status sf_enforce_policy(const char *tls_version, const char *group,                          ...` |
| `sf_fallback_policy` | function | `src/secure_fetch.c:1821` | `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)` |
| `sf_get` | function | `src/secure_fetch.c:1436` | `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)` |
| `sf_get_follow` | function | `src/secure_fetch.c:1583` | `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,                 ...` |
| `sf_get_follow_navigable` | function | `src/secure_fetch.c:1884` | `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,             ...` |
| `sf_global_init` | function | `src/secure_fetch.c:93` | `void sf_global_init(void)` |
| `sf_guard_opensocket` | function | `src/secure_fetch.c:842` | `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,                    ...` |
| `sf_guard_prereq` | function | `src/secure_fetch.c:869` | `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,            ...` |
| `sf_header_lines` | function | `src/secure_fetch.c:1165` | `static char *sf_header_lines(const struct curl_slist *h, const char *url, const sf_config *local)` |
| `sf_header_value` | function | `src/secure_fetch.c:396` | `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)` |
| `sf_hop` | struct | `src/secure_fetch.c:1548` | `` |
| `sf_impersonate_kex_groups` | function | `src/secure_fetch.c:287` | `const char *sf_impersonate_kex_groups(void)` |
| `sf_impersonate_tls13_ciphers` | function | `src/secure_fetch.c:288` | `const char *sf_impersonate_tls13_ciphers(void)` |
| `sf_is_redirect_code` | function | `src/secure_fetch.c:376` | `int sf_is_redirect_code(long http_code)` |
| `sf_may_resend` | function | `src/secure_fetch.c:1817` | `int sf_may_resend(int idempotent, int request_sent)` |
| `sf_navigable` | function | `src/secure_fetch.c:1862` | `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,            ...` |
| `sf_parse_location_header` | function | `src/secure_fetch.c:418` | `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)` |
| `sf_perform` | function | `src/secure_fetch.c:1427` | `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,             ...` |
| `sf_perform_once` | function | `src/secure_fetch.c:1218` | `static sf_status sf_perform_once(const char *url, const sf_config *cfg, sf_response *out,        ...` |
| `sf_post` | function | `src/secure_fetch.c:1440` | `sf_status sf_post(const char *url, const sf_config *cfg,                   const void *body, size...` |
| `sf_post_navigable` | function | `src/secure_fetch.c:1889` | `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,                   ...` |
| `sf_rcache_clear` | function | `src/secure_fetch.c:1470` | `void sf_rcache_clear(void)` |
| `sf_rcache_entry` | struct | `src/secure_fetch.c:1459` | `` |
| `sf_rcache_get` | function | `src/secure_fetch.c:1518` | `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)` |
| `sf_rcache_put` | function | `src/secure_fetch.c:1508` | `int sf_rcache_put(const char *from, const char *to, time_t now)` |
| `sf_rcache_set_backing` | function | `src/secure_fetch.c:1481` | `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)` |
| `sf_request_navigable` | function | `src/secure_fetch.c:1938` | `sf_status sf_request_navigable(const char *url, sf_config *cfg, const char *method,              ...` |
| `sf_resolve_redirect` | function | `src/secure_fetch.c:436` | `sf_status sf_resolve_redirect(const char *base_url, const char *location,                        ...` |
| `sf_response_free` | function | `src/secure_fetch.c:488` | `void sf_response_free(sf_response *resp)` |
| `sf_setup_handle` | function | `src/secure_fetch.c:1020` | `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,            ...` |
| `sf_share_lock` | function | `src/secure_fetch.c:80` | `static void sf_share_lock(CURL *handle, curl_lock_data data,                           curl_lock_...` |
| `sf_share_unlock` | function | `src/secure_fetch.c:86` | `static void sf_share_unlock(CURL *handle, curl_lock_data data, void *userptr)` |
| `sf_ssl_ctx_cb` | function | `src/secure_fetch.c:1002` | `static CURLcode sf_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)` |
| `sf_trace_headers` | function | `src/secure_fetch.c:990` | `static int sf_trace_headers(CURL *h, curl_infotype type, char *data, size_t size, void *u)` |
| `sf_url_host_path` | function | `src/secure_fetch.c:169` | `static int sf_url_host_path(const char *url, char *host, size_t hostsz,                          ...` |
| `sf_url_is_http` | function | `src/secure_fetch.c:300` | `static int sf_url_is_http(const char *url)` |
| `sf_user_agent_or_default` | function | `src/secure_fetch.c:279` | `const char *sf_user_agent_or_default(const char *ua)` |
| `sf_validate_url` | function | `src/secure_fetch.c:292` | `sf_status sf_validate_url(const char *url)` |
| `sf_ws` | struct | `src/secure_fetch.c:1667` | `` |
| `sf_ws_close` | function | `src/secure_fetch.c:1806` | `void sf_ws_close(sf_ws *ws)` |
| `sf_ws_fd` | function | `src/secure_fetch.c:1799` | `int sf_ws_fd(const sf_ws *ws)` |
| `sf_ws_open` | function | `src/secure_fetch.c:1695` | `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)` |
| `sf_ws_recv` | function | `src/secure_fetch.c:1777` | `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)` |
| `sf_ws_send` | function | `src/secure_fetch.c:1754` | `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)` |
| `sf_ws_url_check` | function | `src/secure_fetch.c:1674` | `sf_status sf_ws_url_check(const char *url)` |
| `sink` | type_alias | `src/secure_fetch.c:542` | `typedef struct fetch_ctx { body_sink sink;` |
| `strcmp` | function | `src/secure_fetch.c:1280` | `&& strcmp(method, "PATCH") != 0)` |
| `this` | function | `src/secure_fetch.c:639` | `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...` |
| `tls_capture` | struct | `src/secure_fetch.c:531` | `` |
| `tls_capture_from_ssl` | function | `src/secure_fetch.c:632` | `static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl)` |
| `tls_capture_try` | function | `src/secure_fetch.c:622` | `static void tls_capture_try(tls_capture *cap)` |
| `write_cb` | function | `src/secure_fetch.c:715` | `static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)` |
| `ws_free` | function | `src/secure_fetch.c:1686` | `static void ws_free(sf_ws *ws)` |
| `ws_ssl_info_cb` | function | `src/secure_fetch.c:1659` | `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)` |
| `FAIL` | macro | `src/sel_syntax.c:9` | `#define FAIL` |
| `attribute` | function | `src/sel_syntax.c:139` | `static size_t attribute(const sx_in *in, size_t p)` |
| `balanced` | function | `src/sel_syntax.c:86` | `static size_t balanced(sx_in *in, size_t p, bool *nonempty)` |
| `complex_sel` | function | `src/sel_syntax.c:207` | `static size_t complex_sel(sx_in *in, size_t p, bool relative)` |
| `compound` | function | `src/sel_syntax.c:182` | `static size_t compound(sx_in *in, size_t p)` |
| `ends_compound` | function | `src/sel_syntax.c:175` | `static bool ends_compound(const sx_in *in, size_t p)` |
| `escape` | function | `src/sel_syntax.c:37` | `static size_t escape(const sx_in *in, size_t p)` |
| `ident` | function | `src/sel_syntax.c:56` | `static size_t ident(const sx_in *in, size_t p)` |
| `is_hex` | function | `src/sel_syntax.c:14` | `static bool is_hex(unsigned char c)` |
| `is_ws` | function | `src/sel_syntax.c:13` | `static bool is_ws(unsigned char c)` |
| `list` | function | `src/sel_syntax.c:227` | `static size_t list(sx_in *in, size_t p, bool nested, bool relative)` |
| `name_ch` | function | `src/sel_syntax.c:20` | `static bool name_ch(unsigned char c)` |
| `name_is` | function | `src/sel_syntax.c:106` | `static bool name_is(const sx_in *in, size_t a, size_t b, const char *w)` |
| `name_start` | function | `src/sel_syntax.c:17` | `static bool name_start(unsigned char c)` |
| `pseudo` | function | `src/sel_syntax.c:116` | `static size_t pseudo(sx_in *in, size_t p)` |
| `skip_ws` | function | `src/sel_syntax.c:23` | `static size_t skip_ws(const sx_in *in, size_t p)` |
| `starts_escape` | function | `src/sel_syntax.c:51` | `static bool starts_escape(const sx_in *in, size_t p)` |
| `string` | function | `src/sel_syntax.c:73` | `static size_t string(const sx_in *in, size_t p)` |
| `sx_in` | struct | `src/sel_syntax.c:11` | `` |
| `sx_valid` | function | `src/sel_syntax.c:237` | `int sx_valid(const char *s, size_t n)` |
| `SEP_LABEL` | macro | `src/select_menu.c:8` | `#define SEP_LABEL` |
| `SEP_VALUE` | macro | `src/select_menu.c:7` | `#define SEP_VALUE` |
| `SM_MAX_BYTES` | macro | `src/select_menu.c:9` | `#define SM_MAX_BYTES` |
| `low` | function | `src/select_menu.c:100` | `static char low(char c)` |
| `next_record` | function | `src/select_menu.c:40` | `static int next_record(const char **p, sm_opt *o)` |
| `put_clean` | function | `src/select_menu.c:11` | `static void put_clean(char *o, const char *s, size_t n)` |
| `sm_append` | function | `src/select_menu.c:15` | `int sm_append(sm_buf *b, unsigned flags, const char *value, size_t vlen, const char *label, size_...` |
| `sm_current` | function | `src/select_menu.c:70` | `int sm_current(const char *opts, int choice, sm_opt *out)` |
| `sm_parse` | function | `src/select_menu.c:57` | `size_t sm_parse(const char *opts, int visible, sm_opt *out, size_t cap)` |
| `sm_pickable` | function | `src/select_menu.c:85` | `int sm_pickable(const sm_opt *o)` |
| `sm_place` | function | `src/select_menu.c:117` | `int sm_place(double ax, double ay, double aw, double ah, double want_w, size_t n, double row_h,  ...` |
| `sm_row_at` | function | `src/select_menu.c:146` | `int sm_row_at(const sm_box *b, size_t n, size_t first, double px, double py)` |
| `sm_scroll` | function | `src/select_menu.c:139` | `size_t sm_scroll(const sm_box *b, size_t n, size_t first, int row)` |

Next: [SYMBOLS_p22.md](SYMBOLS_p22.md)
