# Symbols (page 26 of 42)
Previous: [SYMBOLS_p25.md](SYMBOLS_p25.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `keyfile_unseal` | function | `src/profile.c:92` | `static profile_status keyfile_unseal(const keyfile *k, const char *pw, size_t n, uint8_t kf[PROFI...` |
| `keyfile_write` | function | `src/profile.c:66` | `static profile_status keyfile_write(const char *dir, const char *path, const uint8_t *b, size_t n)` |
| `map_ds` | function | `src/profile.c:202` | `static profile_status map_ds(ds_status ds)` |
| `mark_of` | function | `src/profile.c:150` | `static int mark_of(const uint8_t key[LS_KEY_LEN], uint8_t out[32])` |
| `open_with` | function | `src/profile.c:104` | `static profile_status open_with(profile_ctx *ctx, const char *dir, const char *pw, size_t n)` |
| `profile_close` | function | `src/profile.c:257` | `void profile_close(profile_ctx *ctx)` |
| `profile_has_password` | function | `src/profile.c:141` | `int profile_has_password(const char *dir)` |
| `profile_load` | function | `src/profile.c:234` | `profile_status profile_load(const profile_ctx *ctx, prefs_state *out)` |
| `profile_open` | function | `src/profile.c:129` | `profile_status profile_open(profile_ctx *ctx, const char *dir)` |
| `profile_read` | function | `src/profile.c:216` | `profile_status profile_read(const profile_ctx *ctx, const char *name, uint8_t **out, size_t *len)` |
| `profile_resume` | function | `src/profile.c:161` | `profile_status profile_resume(profile_ctx *ctx, const char *pw, size_t n)` |
| `profile_save` | function | `src/profile.c:246` | `profile_status profile_save(const profile_ctx *ctx, const prefs_state *p)` |
| `profile_set_password` | function | `src/profile.c:175` | `profile_status profile_set_password(const char *dir, const char *old, size_t nold, const char *pw...` |
| `profile_suspend` | function | `src/profile.c:155` | `int profile_suspend(profile_ctx *ctx)` |
| `profile_unlock` | function | `src/profile.c:135` | `profile_status profile_unlock(profile_ctx *ctx, const char *dir, const char *pw, size_t n)` |
| `profile_write` | function | `src/profile.c:227` | `profile_status profile_write(const profile_ctx *ctx, const char *name, const void *data, size_t len)` |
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
| `after_pending_emit` | function | `src/pv_container.c:834` | `pv_status after_pending_emit(pv_view *v, pv_container_reg *reg, pv_item_track *items,            ...` |
| `annotate_flow_run` | function | `src/pv_container.c:805` | `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items,                  ...` |
| `border_side_cleared` | function | `src/pv_container.c:514` | `static int border_side_cleared(int width, int style)` |
| `border_side_off` | function | `src/pv_container.c:911` | `static int border_side_off(int style)` |
| `box_reg_find` | function | `src/pv_container.c:892` | `int box_reg_find(const pv_box_reg *r, const lxb_dom_node_t *key)` |
| `box_reg_free` | function | `src/pv_container.c:904` | `void box_reg_free(pv_box_reg *r)` |
| `box_reg_has` | function | `src/pv_container.c:900` | `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node)` |
| `box_reg_id` | function | `src/pv_container.c:1167` | `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,                   ...` |
| `boxdef_from_style` | function | `src/pv_container.c:918` | `void boxdef_from_style(pv_box_def *d, const css_style *cs)` |
| `causes_block_break` | function | `src/pv_container.c:114` | `int causes_block_break(lxb_tag_id_t t, css_display display)` |
| `color_attr` | function | `src/pv_container.c:241` | `static int color_attr(lxb_dom_element_t *el, const char *name, size_t name_len)` |
| `cont_def_reset` | function | `src/pv_container.c:677` | `static void cont_def_reset(pv_cont_def *d)` |
| `cont_reg_free` | function | `src/pv_container.c:710` | `void cont_reg_free(pv_container_reg *reg)` |
| `cont_reg_init` | function | `src/pv_container.c:697` | `int cont_reg_init(pv_container_reg *reg, size_t cap)` |
| `container_id` | function | `src/pv_container.c:716` | `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node)` |
| `content` | function | `src/pv_container.c:219` | `* a <noscript> ancestor also suppresses content (the script would run, so the * fallback is hidden);` |
| `css_has_boxdeco` | function | `src/pv_container.c:543` | `int css_has_boxdeco(const css_style *cs)` |
| `css_has_hbox` | function | `src/pv_container.c:416` | `int css_has_hbox(const css_style *cs)` |
| `css_has_position` | function | `src/pv_container.c:507` | `static int css_has_position(const css_style *cs)` |
| `css_hbox_resolve` | function | `src/pv_container.c:441` | `void css_hbox_resolve(const css_style *cs, pv_box_info *out)` |
| `css_moves` | function | `src/pv_container.c:539` | `static int css_moves(const css_style *cs)` |
| `font_color_attr` | function | `src/pv_container.c:258` | `int font_color_attr(lxb_dom_element_t *el)` |
| `generates_box` | function | `src/pv_container.c:95` | `static int generates_box(lxb_tag_id_t t, css_display display)` |
| `generates_box_style` | function | `src/pv_container.c:107` | `int generates_box_style(lxb_tag_id_t t, const css_style *cs)` |
| `glyphs` | function | `src/pv_container.c:1095` | `* glyphs (the runs carry it as their fill source);` |
| `heading_level` | function | `src/pv_container.c:181` | `int heading_level(lxb_tag_id_t t)` |
| `here` | function | `src/pv_container.c:1033` | `* always 0 here (the engine sizes boxes by their content). An intrinsic * keyword on the block axis (CSS Sizing 3...` |
| `in_skipped_subtree` | function | `src/pv_container.c:222` | `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                      ...` |
| `is_block_like` | function | `src/pv_container.c:50` | `int is_block_like(lxb_tag_id_t t, css_display display)` |
| `is_block_like_style` | function | `src/pv_container.c:91` | `int is_block_like_style(lxb_tag_id_t t, const css_style *cs)` |
| `is_block_tag` | function | `src/pv_container.c:25` | `int is_block_tag(lxb_tag_id_t t)` |
| `is_skipped_tag` | function | `src/pv_container.c:193` | `static int is_skipped_tag(lxb_tag_id_t t)` |
| `is_table_box` | function | `src/pv_container.c:437` | `static int is_table_box(const css_style *cs)` |
| `it` | function | `src/pv_container.c:299` | `* it (they inherit in CSS). list_style drives the <li> marker (structural);` |
| `item_ordinal` | function | `src/pv_container.c:276` | `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item)` |
| `item_space_before` | function | `src/pv_container.c:261` | `static int item_space_before(const lxb_dom_node_t *item)` |
| `motion_add` | function | `src/pv_container.c:1215` | `static int motion_add(cmo_table *t, int32_t key, const css_style *cs, const css_sheet *sheet)` |
| `node_next` | function | `src/pv_container.c:15` | `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` |
| `node_tag` | function | `src/pv_container.c:214` | `lxb_tag_id_t node_tag(const lxb_dom_node_t *n)` |
| `opens_window` | function | `src/pv_container.c:1285` | `static int opens_window(const lxb_dom_node_t *a)` |
| `own_policy` | function | `src/pv_container.c:1297` | `static int own_policy(const lxb_dom_node_t *a)` |
| `picture_policy` | function | `src/pv_container.c:1313` | `static void picture_policy(pv_view *v, dom_node_id id, int rp)` |
| `pre_ancestor` | function | `src/pv_container.c:127` | `int pre_ancestor(const lxb_dom_node_t *n)` |
| `pseudo_box_reg` | function | `src/pv_container.c:1226` | `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,                           ...` |
| `pseudo_generates_box` | function | `src/pv_container.c:1271` | `int pseudo_generates_box(const css_style *ps)` |
| `pseudo_inline_reg` | function | `src/pv_container.c:1260` | `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,                       c...` |
| `pv_content_hidden` | function | `src/pv_container.c:303` | `int pv_content_hidden(int box_hidden, int run_visibility)` |
| `pv_control_frame_cleared` | function | `src/pv_container.c:520` | `int pv_control_frame_cleared(const css_style *cs)` |
| `pv_keep_data` | function | `src/pv_container.c:1357` | `void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d)` |
| `pv_lift_style` | function | `src/pv_container.c:1353` | `char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen)` |
| `pv_link_table` | function | `src/pv_container.c:1322` | `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *...` |
| `pv_mauto_of` | function | `src/pv_container.c:430` | `int pv_mauto_of(const css_style *cs)` |
| `pv_motion_elements` | function | `src/pv_container.c:1251` | `void pv_motion_elements(pv_view *v, const pv_style_cache *cache, const pv_node_map *ids, const cs...` |
| `pv_text_ext_merge` | function | `src/pv_container.c:341` | `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs)` |
| `pv_text_ext_reset` | function | `src/pv_container.c:309` | `void pv_text_ext_reset(pv_text_ext *e)` |
| `resolves` | function | `src/pv_container.c:79` | `* box_tree already resolves (R4/R8) had nothing to place -- every badge/close  * button/tooltip w...` |
| `text_node_is_blank` | function | `src/pv_container.c:138` | `int text_node_is_blank(const lxb_dom_node_t *c)` |
| `trying` | function | `src/pv_container.c:862` | `* a real page passes without trying (slashdot's front page saturates it), and past  * it box_reg_...` |
| `ua_field_background` | function | `src/pv_container.c:532` | `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color)` |
| `ua_tag_of` | function | `src/pv_container.c:159` | `bx_ua_tag ua_tag_of(lxb_tag_id_t t)` |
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
| `parse_dim` | function | `src/pv_inline.c:1759` | `int parse_dim(const lxb_char_t *s, size_t len)` |
| `parse_svg_dim` | function | `src/pv_inline.c:1745` | `int parse_svg_dim(const lxb_char_t *s, size_t len, double font_px)` |
| `pv_element_has_before` | function | `src/pv_inline.c:609` | `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,                             ...` |
| `pv_frame_marked` | function | `src/pv_inline.c:1732` | `int pv_frame_marked(const lxb_dom_node_t *n)` |
| `pv_frame_srcdoc` | function | `src/pv_inline.c:1726` | `int pv_frame_srcdoc(const lxb_dom_node_t *n)` |
| `resolve_context` | function | `src/pv_inline.c:753` | `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                        ...` |
| `row_atoms_space_separated` | function | `src/pv_inline.c:212` | `static int row_atoms_space_separated(const lxb_dom_node_t *p, const css_sheet *sheet,            ...` |
| `row_element` | function | `src/pv_inline.c:538` | `static const lxb_dom_node_t *row_element(const lxb_dom_node_t *par, const css_sheet *sheet,      ...` |
| `row_lone_float_side` | function | `src/pv_inline.c:120` | `static int row_lone_float_side(const lxb_dom_node_t *p, const css_sheet *sheet,                  ...` |
| `stops_decoration` | function | `src/pv_inline.c:453` | `static int stops_decoration(const lxb_dom_node_t *p, const css_style *cs,                        ...` |
| `subtree_has_own_text` | function | `src/pv_inline.c:645` | `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                    ...` |
| `walk` | function | `src/pv_inline.c:1537` | `* far on this walk (they are all inside this element). */                          /* The innermo...` |
| `_POSIX_C_SOURCE` | macro | `src/pv_links.c:9` | `#define _POSIX_C_SOURCE` |
| `list_add` | function | `src/pv_links.c:66` | `static int list_add(int32_t **list, size_t *n, size_t *cap, int32_t v)` |
| `list_has` | function | `src/pv_links.c:79` | `static int list_has(const pv_links *l, const int32_t *list, size_t n, const char *href)` |
| `pv_links_add` | function | `src/pv_links.c:46` | `int pv_links_add(pv_links *l, dom_node_id node, int32_t href)` |
| `pv_links_blank_add` | function | `src/pv_links.c:85` | `int pv_links_blank_add(pv_links *l, int32_t href)` |
| `pv_links_clear` | function | `src/pv_links.c:19` | `void pv_links_clear(pv_links *l)` |
| `pv_links_copy` | function | `src/pv_links.c:110` | `int pv_links_copy(pv_links *dst, const pv_links *src)` |
| `pv_links_find` | function | `src/pv_links.c:59` | `const char *pv_links_find(const pv_links *l, dom_node_id node)` |
| `pv_links_href` | function | `src/pv_links.c:29` | `int pv_links_href(pv_links *l, const char *href, size_t len)` |
| `pv_links_is_blank` | function | `src/pv_links.c:89` | `int pv_links_is_blank(const pv_links *l, const char *href)` |
| `pv_links_policy` | function | `src/pv_links.c:99` | `int pv_links_policy(const pv_links *l, int image, const char *href)` |
| `pv_links_policy_add` | function | `src/pv_links.c:93` | `int pv_links_policy_add(pv_links *l, int32_t word)` |
| `pv_rebase` | function | `src/pv_links.c:136` | `void pv_rebase(pv_view *v, const char *base, pv_resolve_fn resolve, void *ctx)` |
| `rebase_dup` | function | `src/pv_links.c:127` | `static void rebase_dup(char **s, const char *base, pv_resolve_fn f, void *ctx)` |
| `rebased` | function | `src/pv_links.c:123` | `static const char *rebased(const char *ref, const char *base, pv_resolve_fn f, void *ctx, char *o...` |
| `URL` | function | `src/pv_live.c:1152` | `* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);` |
| `_POSIX_C_SOURCE` | macro | `src/pv_live.c:5` | `#define _POSIX_C_SOURCE` |
| `after_wbr` | function | `src/pv_live.c:31` | `static int after_wbr(const lxb_dom_node_t *n)` |
| `block_id` | function | `src/pv_live.c:1005` | `* box block_id (spec/float.md §7d, slashdot rail): without an * anchor the layout layer cannot position it and it...` |
| `box_outside_table` | function | `src/pv_live.c:19` | `static int box_outside_table(const pv_box_reg *br, int box, const lxb_dom_node_t *table)` |
| `build_tree` | function | `src/pv_live.c:75` | `static pv_status build_tree(const hp_document *doc, int js_enabled, int reader,                  ...` |
| `content` | function | `src/pv_live.c:1223` | `* gate is the SAME as for elements with content (is_block_like + * css_has_boxdeco): whether a box exists is decided...` |
| `control` | function | `src/pv_live.c:527` | `* caret_color tints the caret of the focused control (2026-07-10). */ pv_set_text_ext(v, &ctl_ext);` |
| `downstream` | function | `src/pv_live.c:879` | `* downstream (rp_evaluate rejects it). A bare <img> * with nothing to show keeps the old skip. */ const css_style...` |
| `engine` | function | `src/pv_live.c:1864` | `* layout engine (contiguous item gather) drops every cell onto its own row and          * a 2-col...` |
| `flow` | function | `src/pv_live.c:1728` | `* it is removed from flow (CSS 2.1 9.7), so neither a block change nor * a pending break may flush the band through...` |
| `height` | function | `src/pv_live.c:798` | `* times its height (jkanime's donghuas/ovas panes). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);` |
| `inside` | function | `src/pv_live.c:208` | `* page inside (the top one collapses with the first child's margin), so a * margin-only body stays box-less. */...` |
| `it` | function | `src/pv_live.c:1768` | `* only the first line opens it (and collapses its margins). A first * line that follows a newline ending the...` |
| `line` | function | `src/pv_live.c:1873` | `* to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);` |
| `line_strut` | function | `src/pv_live.c:53` | `static int line_strut(const lxb_dom_node_t *n, const css_style *cs, const pv_container_reg *reg, ...` |
| `prefix_zwsp` | function | `src/pv_live.c:42` | `static char *prefix_zwsp(const char *s)` |
| `pv_build_live` | function | `src/pv_live.c:64` | `pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader,                      ...` |
| `px` | function | `src/pv_live.c:709` | `* the viewBox extent for intrinsic px (slashdot social-icon balloon). */                 if (iw <...` |
| `would` | function | `src/pv_live.c:1677` | `* one its text would (bg), like the element's own text. */ pv_set_bgcolor(v, bg);` |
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
| `cached_element_style_ref` | function | `src/pv_style.c:966` | `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,         ...` |
| `cached_pseudo_style` | function | `src/pv_style.c:1398` | `css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,                     ...` |
| `clears_floats` | function | `src/pv_style.c:1283` | `int clears_floats(const css_style *cs)` |
| `color_over` | function | `src/pv_style.c:341` | `static int color_over(int top, int at, int under, int au, int *a)` |
| `column_stretches` | function | `src/pv_style.c:703` | `static int column_stretches(const css_style *cs)` |
| `contains_floats` | function | `src/pv_style.c:1295` | `static int contains_floats(const lxb_dom_node_t *node, const css_style *cs,                      ...` |
| `css_replaced_h_fixed` | function | `src/pv_style.c:1481` | `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,                          ...` |
| `css_to_fx_justify` | function | `src/pv_style.c:1591` | `int css_to_fx_justify(css_justify j)` |
| `css_width_declared` | function | `src/pv_style.c:558` | `static int css_width_declared(const css_style *cs)` |
| `edge_child` | function | `src/pv_style.c:437` | `static int edge_child(const lxb_dom_node_t *n, int last)` |
| `flatten_text_flex` | function | `src/pv_style.c:742` | `static void flatten_text_flex(const lxb_dom_element_t *el, css_style *cs, int parent_disp)` |
| `frame_zero_size` | function | `src/pv_style.c:1474` | `void frame_zero_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *i...` |
| `gap_clear_of` | function | `src/pv_style.c:1287` | `int gap_clear_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)` |
| `holds_plain_text` | function | `src/pv_style.c:729` | `static int holds_plain_text(const lxb_dom_node_t *n)` |
| `inherited_text_color` | function | `src/pv_style.c:1212` | `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,                     ...` |
| `input_face` | function | `src/pv_style.c:571` | `static ua_face input_face(lxb_dom_element_t *el, lxb_tag_id_t t)` |
| `instead` | function | `src/pv_style.c:867` | `* item that stretches across its container has that width instead (Flexbox 9.8). */ static void p...` |
| `is_inline_container_style` | function | `src/pv_style.c:1229` | `int is_inline_container_style(const css_style *cs)` |
| `is_list_tag` | function | `src/pv_style.c:797` | `static int is_list_tag(lxb_tag_id_t t)` |
| `is_replaced_tag` | function | `src/pv_style.c:697` | `static int is_replaced_tag(lxb_tag_id_t t)` |
| `legend_child` | function | `src/pv_style.c:759` | `static const lxb_dom_node_t *legend_child(const lxb_dom_node_t *fs)` |
| `nearest_ancestor_definite_height` | function | `src/pv_style.c:1567` | `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base,        ...` |
| `opens_with_element` | function | `src/pv_style.c:803` | `static int opens_with_element(const lxb_dom_node_t *n)` |
| `parent_is_author_container` | function | `src/pv_style.c:1240` | `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,               ...` |
| `parse_pct_attr` | function | `src/pv_style.c:1574` | `int parse_pct_attr(const lxb_char_t *s, size_t len)` |
| `ph_quirk_margins` | function | `src/pv_style.c:449` | `static void ph_quirk_margins(const lxb_dom_element_t *el, lxb_tag_id_t t, css_style *cs)` |
| `pseudo_inline_box` | function | `src/pv_style.c:22` | `int pseudo_inline_box(const css_style *ps)` |
| `pseudo_is_block` | function | `src/pv_style.c:50` | `int pseudo_is_block(const css_style *ps)` |
| `pseudo_is_oof` | function | `src/pv_style.c:13` | `int pseudo_is_oof(const css_style *ps)` |
| `pseudo_key` | function | `src/pv_style.c:56` | `const void *pseudo_key(const lxb_dom_node_t *el, int which)` |
| `pseudo_text_ext` | function | `src/pv_style.c:40` | `void pseudo_text_ext(pv_text_ext *e, const css_style *ps)` |
| `pv_apply_pres_hints` | function | `src/pv_style.c:461` | `static void pv_apply_pres_hints(lxb_dom_element_t *el, css_style *cs, const pv_style_cache *cache)` |
| `pv_cache_find` | function | `src/pv_style.c:147` | `static long pv_cache_find(const pv_style_cache *cache, const lxb_dom_node_t *node)` |
| `pv_cache_put` | function | `src/pv_style.c:177` | `static void pv_cache_put(pv_style_cache *cache, const lxb_dom_node_t *node,                      ...` |
| `pv_cache_reindex` | function | `src/pv_style.c:68` | `static void pv_cache_reindex(pv_style_cache *c)` |
| `pv_cached_font_px` | function | `src/pv_style.c:167` | `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node)` |
| `pv_cached_line_scale` | function | `src/pv_style.c:172` | `int pv_cached_line_scale(const pv_style_cache *cache, const lxb_dom_node_t *node)` |
| `pv_cached_style` | function | `src/pv_style.c:158` | `css_style *pv_cached_style(pv_style_cache *cache, const lxb_dom_node_t *node)` |
| `pv_cached_vars` | function | `src/pv_style.c:1604` | `const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n)` |
| `pv_cell_table` | function | `src/pv_style.c:323` | `static lxb_dom_element_t *pv_cell_table(lxb_dom_element_t *el)` |
| `pv_cq_push` | function | `src/pv_style.c:250` | `static const cmq_container *pv_cq_push(pv_style_cache *cache, const lxb_dom_node_t *node,        ...` |
| `pv_generates_items` | function | `src/pv_style.c:1225` | `int pv_generates_items(const css_style *cs)` |
| `pv_hint_attr` | function | `src/pv_style.c:296` | `static const char *pv_hint_attr(void *ctx, const char *name, size_t *len)` |
| `pv_parent_element` | function | `src/pv_style.c:289` | `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el)` |
| `pv_ptr_hash` | function | `src/pv_style.c:60` | `static size_t pv_ptr_hash(const void *p)` |
| `pv_resolve_block_sizes` | function | `src/pv_style.c:879` | `static pv_def_h pv_resolve_block_sizes(css_style *cs, pv_def_h in)` |
| `pv_scheme_init` | function | `src/pv_style.c:665` | `void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark)` |
| `pv_style_cache_free` | function | `src/pv_style.c:100` | `void pv_style_cache_free(pv_style_cache *c)` |
| `pv_style_cache_init` | function | `src/pv_style.c:78` | `int pv_style_cache_init(pv_style_cache *c)` |
| `pv_style_cache_reserve` | function | `src/pv_style.c:122` | `void pv_style_cache_reserve(pv_style_cache *c, size_t n)` |
| `pv_top_of` | function | `src/pv_style.c:402` | `static ph_top pv_top_of(lxb_dom_element_t *el)` |
| `pv_ua_control_def` | function | `src/pv_style.c:630` | `void pv_ua_control_def(pv_input_type type, dom_node_id node, pv_box_def *out)` |
| `pv_ua_flow_def` | function | `src/pv_style.c:653` | `void pv_ua_flow_def(int flow, dom_node_id node, pv_box_def *out)` |
| `pv_var_push` | function | `src/pv_style.c:227` | `static const cvr_chain *pv_var_push(pv_style_cache *cache, cvr_table *own,                       ...` |
| `px_or_0` | function | `src/pv_style.c:1436` | `static int px_or_0(int v)` |
| `settle_current_color` | function | `src/pv_style.c:1271` | `static void settle_current_color(pv_box_def *d, const lxb_dom_node_t *node,                      ...` |
| `settle_scheme` | function | `src/pv_style.c:686` | `static void settle_scheme(css_style *cs, const pv_style_cache *cache, int parent, int is_root)` |
| `size` | function | `src/pv_style.c:1446` | `* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */ void apply_css_...` |
| `subtree_is_oof` | function | `src/pv_style.c:1424` | `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,                           pv...` |
| `table_role` | function | `src/pv_style.c:330` | `static bx_table_role table_role(const lxb_dom_node_t *n, const css_style *cs)` |
| `ua_caption` | function | `src/pv_style.c:789` | `static void ua_caption(css_style *cs, const css_style *table)` |
| `ua_control_box` | function | `src/pv_style.c:590` | `static void ua_control_box(css_style *cs, ua_face face)` |
| `ua_face` | enum | `src/pv_style.c:568` | `` |
| `ua_fieldset` | function | `src/pv_style.c:840` | `static void ua_fieldset(css_style *cs, double font)` |
| `ua_flow_box` | function | `src/pv_style.c:816` | `static void ua_flow_box(const lxb_dom_element_t *el, css_style *cs, double font)` |
| `ua_hidden_tag` | function | `src/pv_style.c:415` | `static int ua_hidden_tag(lxb_tag_id_t t)` |
| `ua_legend` | function | `src/pv_style.c:767` | `static void ua_legend(const lxb_dom_element_t *el, css_style *cs, const css_style *fs, int behind)` |
| `ua_margin_tag` | function | `src/pv_style.c:426` | `static int ua_margin_tag(lxb_tag_id_t t)` |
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
| `UA_BOX` | macro | `src/render_doc.c:460` | `#define UA_BOX(id)` |
| `copy_structure` | function | `src/render_doc.c:244` | `static void copy_structure(rd_block *lb, const pv_run *r)` |
| `place` | function | `src/render_doc.c:327` | `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...` |
| `rd_at` | function | `src/render_doc.c:968` | `const rd_block *rd_at(const rd_doc *d, size_t i)` |
| `rd_block_heading_level` | function | `src/render_doc.c:1015` | `int rd_block_heading_level(const rd_block *b)` |
| `rd_block_tag` | function | `src/render_doc.c:1026` | `const char *rd_block_tag(const rd_block *b)` |
| `rd_box_at` | function | `src/render_doc.c:977` | `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)` |
| `rd_box_count` | function | `src/render_doc.c:973` | `size_t rd_box_count(const rd_doc *d)` |
| `rd_build` | function | `src/render_doc.c:501` | `rd_status rd_build(const pv_view *view, rdp_caps caps,                    const char *top_level_u...` |
| `rd_canvas_find` | function | `src/render_doc.c:947` | `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)` |
| `rd_cont_at` | function | `src/render_doc.c:996` | `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)` |
| `rd_cont_count` | function | `src/render_doc.c:992` | `size_t rd_cont_count(const rd_doc *d)` |
| `rd_copy_font` | function | `src/render_doc.c:228` | `static int rd_copy_font(rd_block *lb, const pv_run *r)` |
| `rd_count` | function | `src/render_doc.c:964` | `size_t rd_count(const rd_doc *d)` |
| `rd_free` | function | `src/render_doc.c:915` | `void rd_free(rd_doc *d)` |
| `rd_image_fail_label` | function | `src/render_doc.c:1092` | `const char *rd_image_fail_label(img_fail_reason reason)` |
| `rd_image_label` | function | `src/render_doc.c:1081` | `const char *rd_image_label(rdp_img_decision d)` |
| `rd_image_rpolicy` | function | `src/render_doc.c:937` | `int rd_image_rpolicy(const rd_doc *d, const char *url)` |
| `rd_image_url` | function | `src/render_doc.c:933` | `const char *rd_image_url(const rd_doc *d, const char *url)` |
| `rd_input_invisible` | function | `src/render_doc.c:1077` | `int rd_input_invisible(int input_type)` |
| `rd_input_label` | function | `src/render_doc.c:1056` | `const char *rd_input_label(int input_type)` |
| `rd_kind_name` | function | `src/render_doc.c:1001` | `const char *rd_kind_name(rd_kind k)` |
| `rd_link_blank` | function | `src/render_doc.c:956` | `int rd_link_blank(const rd_doc *d, const char *href)` |
| `rd_link_of` | function | `src/render_doc.c:952` | `const char *rd_link_of(const rd_doc *d, dom_node_id node)` |
| `rd_link_rpolicy` | function | `src/render_doc.c:960` | `int rd_link_rpolicy(const rd_doc *d, const char *href)` |
| `rd_motion` | function | `src/render_doc.c:982` | `const cmo_table *rd_motion(const rd_doc *d)` |
| `rd_motion_show` | function | `src/render_doc.c:986` | `void rd_motion_show(rd_doc *d, const mo_state *s)` |
| `rd_push` | function | `src/render_doc.c:61` | `static int rd_push(rd_doc *d, rd_kind kind, int heading_level, int block_break,                  ...` |
| `rd_push_input` | function | `src/render_doc.c:299` | `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)` |
| `resolve_image_decision` | function | `src/render_doc.c:337` | `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,         ...` |
| `too` | function | `src/render_doc.c:375` | `* that would not fit is cleared too (never truncated-and-fetched). */ static void gate_box_image_...` |
| `ua_box_keep` | function | `src/render_doc.c:393` | `static void ua_box_keep(pv_input_type type, const pv_view *view, size_t i, int *map, pv_box_def *...` |
| `ua_controls` | function | `src/render_doc.c:402` | `static int ua_controls(rd_doc *d, const pv_view *view)` |
| `unset` | function | `src/render_doc.c:875` | `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...` |
| `utf8_sanitized_dup` | function | `src/render_doc.c:29` | `static char *utf8_sanitized_dup(const char *s)` |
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
| `ACCEPT_DOC` | macro | `src/req_meta.c:12` | `#define ACCEPT_DOC` |
| `ACCEPT_FONT` | macro | `src/req_meta.c:14` | `#define ACCEPT_FONT` |
| `ACCEPT_IMAGE` | macro | `src/req_meta.c:13` | `#define ACCEPT_IMAGE` |
| `ACCEPT_MEDIA` | macro | `src/req_meta.c:15` | `#define ACCEPT_MEDIA` |
| `_GNU_SOURCE` | macro | `src/req_meta.c:2` | `#define _GNU_SOURCE` |
| `attr_of` | function | `src/req_meta.c:223` | `static int attr_of(const char *p, const char *e, const char *name, const char **v, size_t *vn)` |
| `authority_of` | function | `src/req_meta.c:47` | `static int authority_of(const char *url, const char **scheme, const char **a, const char **b)` |
| `dest_row` | struct | `src/req_meta.c:17` | `` |
| `full_url` | function | `src/req_meta.c:130` | `static int full_url(const char *initiator, const char *oi, char *out, size_t cap)` |
| `nonce_ch` | function | `src/req_meta.c:324` | `static int nonce_ch(char c)` |
| `origin_is_overlay` | function | `src/req_meta.c:111` | `static int origin_is_overlay(const char *origin)` |
| `origin_only` | function | `src/req_meta.c:120` | `static int origin_only(const char *oi, char *out, size_t cap)` |
| `rp_token` | function | `src/req_meta.c:185` | `static rqm_rpolicy rp_token(const char *s, size_t n)` |
| `rqm_accept` | function | `src/req_meta.c:39` | `const char *rqm_accept(rqm_dest d)` |
| `rqm_after_redirect` | function | `src/req_meta.c:377` | `int rqm_after_redirect(const char *initiator, const char *asked, int share, const char *headers, ...` |
| `rqm_ask_free` | function | `src/req_meta.c:403` | `void rqm_ask_free(rqm_ask *a)` |
| `rqm_ask_line` | function | `src/req_meta.c:359` | `const char *rqm_ask_line(rqm_dest d, const char *nonce, int inserted, int own_rp, char out[RQM_NO...` |
| `rqm_ask_own` | function | `src/req_meta.c:392` | `int rqm_ask_own(rqm_ask *out, const rqm_ask *a)` |
| `rqm_ask_rpolicy` | function | `src/req_meta.c:388` | `int rqm_ask_rpolicy(const rqm_ask *a, int document)` |
| `rqm_dest_line` | function | `src/req_meta.c:43` | `const char *rqm_dest_line(rqm_dest d)` |
| `rqm_dest_token` | function | `src/req_meta.c:40` | `const char *rqm_dest_token(rqm_dest d)` |
| `rqm_get_ask` | function | `src/req_meta.c:413` | `rqm_ask rqm_get_ask(void)` |
| `rqm_is_navigation` | function | `src/req_meta.c:44` | `int rqm_is_navigation(rqm_dest d)` |
| `rqm_mode` | function | `src/req_meta.c:41` | `const char *rqm_mode(rqm_dest d)` |
| `rqm_origin` | function | `src/req_meta.c:304` | `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method,        ...` |
| `rqm_origin_of` | function | `src/req_meta.c:64` | `int rqm_origin_of(const char *url, char *out, size_t cap)` |
| `rqm_priority` | function | `src/req_meta.c:42` | `const char *rqm_priority(rqm_dest d)` |
| `rqm_referer` | function | `src/req_meta.c:173` | `int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap)` |
| `rqm_referer_policy` | function | `src/req_meta.c:146` | `int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p,      ...` |
| `rqm_rp_attr` | function | `src/req_meta.c:390` | `rqm_rpolicy rqm_rp_attr(const char *s, size_t n)` |
| `rqm_rp_document` | function | `src/req_meta.c:299` | `rqm_rpolicy rqm_rp_document(rqm_rpolicy header, const char *html, size_t n)` |
| `rqm_rp_from_headers` | function | `src/req_meta.c:285` | `rqm_rpolicy rqm_rp_from_headers(const char *lines)` |
| `rqm_rp_from_html` | function | `src/req_meta.c:254` | `rqm_rpolicy rqm_rp_from_html(const char *html, size_t n)` |
| `rqm_rp_meta` | function | `src/req_meta.c:207` | `rqm_rpolicy rqm_rp_meta(const char *s, size_t n)` |
| `rqm_rp_parse` | function | `src/req_meta.c:193` | `rqm_rpolicy rqm_rp_parse(const char *s, size_t n)` |
| `rqm_set_ask` | function | `src/req_meta.c:412` | `rqm_ask rqm_set_ask(rqm_ask a)` |
| `rqm_site_of` | function | `src/req_meta.c:89` | `rqm_site rqm_site_of(const char *initiator, const char *target)` |
| `rqm_site_token` | function | `src/req_meta.c:100` | `const char *rqm_site_token(rqm_site s)` |
| `rqm_take_ask` | function | `src/req_meta.c:326` | `const char *rqm_take_ask(const char *block, rqm_ask *a)` |
| `rqm_take_dest` | function | `src/req_meta.c:352` | `const char *rqm_take_dest(const char *block, rqm_dest *d)` |
| `ws_char` | function | `src/req_meta.c:182` | `static int ws_char(char c)` |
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
| `header` | function | `src/resource_gate.c:22` | `static span header(const char *lines, const char *name, int *count)` |
| `is` | function | `src/resource_gate.c:17` | `static int is(span s, const char *word)` |
| `is_js` | function | `src/resource_gate.c:35` | `static int is_js(span t)` |
| `policy_ok` | function | `src/resource_gate.c:60` | `static int policy_ok(rqm_dest dest, const char *initiator, const char *url, const char *headers)` |
| `rsg_admits` | function | `src/resource_gate.c:71` | `int rsg_admits(rqm_dest dest, const char *initiator, const char *url, const char *ctype, const ch...` |
| `rsg_coop` | function | `src/resource_gate.c:75` | `rsg_coop_policy rsg_coop(const char *headers)` |
| `rsg_coop_hop` | function | `src/resource_gate.c:96` | `void rsg_coop_hop(rsg_coop_hops *h, const char *from, const char *headers)` |
| `rsg_coop_keeps` | function | `src/resource_gate.c:88` | `int rsg_coop_keeps(rsg_coop_policy prev, const char *prev_origin, int fresh, rsg_coop_policy next...` |
| `rsg_coop_keeps_via` | function | `src/resource_gate.c:102` | `int rsg_coop_keeps_via(rsg_coop_policy prev, const char *prev_origin, int fresh, const rsg_coop_h...` |
| `span` | struct | `src/resource_gate.c:9` | `` |
| `trim` | function | `src/resource_gate.c:11` | `static span trim(const char *p, size_t n)` |
| `type_ok` | function | `src/resource_gate.c:47` | `static int type_ok(rqm_dest dest, const char *ctype, const char *headers)` |
| `clamp_coord` | function | `src/scroll_req.c:10` | `static int32_t clamp_coord(double v)` |
| `clamp_count` | function | `src/scroll_req.c:17` | `static int32_t clamp_count(size_t n)` |
| `coord_ok` | function | `src/scroll_req.c:33` | `static int coord_ok(int32_t v)` |
| `element_scroll` | function | `src/scroll_req.c:60` | `static double element_scroll(int block, double cur, double h, double pt, double pb,              ...` |
| `srq_decode` | function | `src/scroll_req.c:37` | `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out)` |
| `srq_encode` | function | `src/scroll_req.c:21` | `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N])` |
| `srq_smooth` | function | `src/scroll_req.c:110` | `int srq_smooth(const srq_req *r, int root_smooth)` |
| `srq_target` | function | `src/scroll_req.c:80` | `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom,             ...` |
| `OPAQUE_ASKER` | macro | `src/secure_fetch.c:860` | `#define OPAQUE_ASKER` |
| `SF_COOKIE_HEADER_MAX` | macro | `src/secure_fetch.c:101` | `#define SF_COOKIE_HEADER_MAX` |
| `SF_GUARD_HOST_MAX` | macro | `src/secure_fetch.c:412` | `#define SF_GUARD_HOST_MAX` |
| `SF_RCACHE_SLOTS` | macro | `src/secure_fetch.c:1395` | `#define SF_RCACHE_SLOTS` |
| `SF_RCACHE_TTL_S` | macro | `src/secure_fetch.c:1396` | `#define SF_RCACHE_TTL_S` |
| `SF_SET_COOKIES_MAX` | macro | `src/secure_fetch.c:532` | `#define SF_SET_COOKIES_MAX` |
| `_POSIX_C_SOURCE` | macro | `src/secure_fetch.c:12` | `#define _POSIX_C_SOURCE` |
| `add_header` | function | `src/secure_fetch.c:838` | `static int add_header(struct curl_slist **h, const char *line)` |
| `add_header_kv` | function | `src/secure_fetch.c:852` | `static int add_header_kv(struct curl_slist **h, const char *name, const char *value)` |
| `body_sink` | struct | `src/secure_fetch.c:389` | `` |
| `cert_refusal_status` | function | `src/secure_fetch.c:907` | `static sf_status cert_refusal_status(cst_refusal why)` |
| `cfg` | type_alias | `src/secure_fetch.c:1487` | `typedef struct sf_hop { sf_config cfg;` |
| `ci_index` | function | `src/secure_fetch.c:86` | `static long ci_index(const char *haystack, const char *needle)` |
| `ci_starts_with` | function | `src/secure_fetch.c:57` | `static int ci_starts_with(const char *haystack, const char *prefix)` |
| `circuit_make` | function | `src/secure_fetch.c:108` | `static void circuit_make(void)` |
| `circuit_secret` | function | `src/secure_fetch.c:113` | `static const char *circuit_secret(void)` |
| `configuration` | function | `src/secure_fetch.c:1263` | `* configuration (version, curves, ciphers, verification) matches, and sf_enforce_policy still * runs on the live...` |
| `copy_bounded` | function | `src/secure_fetch.c:454` | `static void copy_bounded(char *dst, size_t dstsz, const char *src)` |
| `copy_checked` | function | `src/secure_fetch.c:247` | `static int copy_checked(char *dst, size_t dstsz, const char *src)` |
| `database` | function | `src/secure_fetch.c:469` | `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...` |
| `fetch_ctx` | struct | `src/secure_fetch.c:414` | `` |
| `get_follow` | function | `src/secure_fetch.c:1552` | `static sf_status get_follow(sf_hop *hop, const char *url, sf_response *out, int max_redirects)` |
| `get_negotiated_group_name` | function | `src/secure_fetch.c:465` | `static const char *get_negotiated_group_name(SSL *ssl)` |
| `group` | function | `src/secure_fetch.c:483` | `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);` |
| `header_cb` | function | `src/secure_fetch.c:548` | `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)` |
| `header_value_clean` | function | `src/secure_fetch.c:153` | `static int header_value_clean(const char *s)` |
| `hop_becomes_get` | function | `src/secure_fetch.c:1871` | `static int hop_becomes_get(sf_hop *h)` |
| `hop_drop_header` | function | `src/secure_fetch.c:1494` | `static int hop_drop_header(sf_hop *h, const char *name)` |
| `hop_referrer` | function | `src/secure_fetch.c:1506` | `static void hop_referrer(sf_hop *h, const char *from, const sf_response *r)` |
| `hop_to` | function | `src/secure_fetch.c:1517` | `static sf_status hop_to(sf_hop *h, const char *from, const char *to, const char *method, const sf...` |
| `inspect_chain` | function | `src/secure_fetch.c:649` | `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)` |
| `keep_set_cookie` | function | `src/secure_fetch.c:534` | `static void keep_set_cookie(fetch_ctx *ctx, const char *line, size_t n)` |
| `lines_put` | function | `src/secure_fetch.c:1082` | `static void lines_put(char *out, size_t cap, size_t *n, const char *name, const char *value)` |
| `list` | function | `src/secure_fetch.c:980` | `* group list (a test forcing a classical KE) is honoured. */ curl_easy_setopt(curl, CURLOPT_SSL_EC_CURVES...` |
| `module` | function | `src/secure_fetch.c:312` | `* pure url module (DRY);` |
| `name_is_pq_sig` | function | `src/secure_fetch.c:639` | `static int name_is_pq_sig(int pknid)` |
| `progress` | function | `src/secure_fetch.c:398` | `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);` |
| `rcache_put_ram` | function | `src/secure_fetch.c:1428` | `static int rcache_put_ram(const char *from, const char *to, time_t now)` |
| `redirect` | function | `src/secure_fetch.c:1029` | `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a      * different orig...` |
| `redirect_key` | function | `src/secure_fetch.c:1545` | `static void redirect_key(const char *url, const sf_config *cfg, char out[SF_MAX_URL])` |
| `refused` | function | `src/secure_fetch.c:707` | `* a private peer is then refused (fail closed). */ static void sf_guard_init(fetch_ctx *ctx, cons...` |
| `request_follow` | function | `src/secure_fetch.c:1882` | `static sf_status request_follow(sf_hop *h, const char *url, const char *method, const void *body,...` |

Next: [SYMBOLS_p27.md](SYMBOLS_p27.md)
