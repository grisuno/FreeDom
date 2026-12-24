# Subsystem: src (page 14 of 19)
Previous: [KB_src_p13.md](KB_src_p13.md)

## src/prefetch.c
- Doc: ci_starts: static int is_ws(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' ||...
- Layer: utility
- Language: c
- Symbols:
  - `attr_span` (struct, line 66)
  - `is_ws` (function, line 27) `static int is_ws(char c)`
  - `is_name_char` (function, line 31) `static int is_name_char(char c)`
  - `lower` (function, line 36) `static int lower(int c)`
  - `ci_starts` (function, line 41) `static int ci_starts(const char *p, const char *end, const char *kw)`
  - `ci_find` (function, line 50) `static const char *ci_find(const char *p, const char *end, const char *kw)`
  - `ci_eq_span` (function, line 59) `static int ci_eq_span(const char *s, size_t n, const char *kw)`
  - `emit` (function, line 121) `static void emit(pf_list *out, pf_kind kind, const char *val, size_t vlen)`
  - `pf_scan` (function, line 134) `int pf_scan(const char *html, size_t len, pf_list *out)`
  - `pf_list_free` (function, line 203) `void pf_list_free(pf_list *l)`
  - `js_ident_ch` (function, line 214) `static int js_ident_ch(char c)`
  - `js_skip_ws` (function, line 219) `static size_t js_skip_ws(const char *s, size_t i, size_t n)`
  - `js_skip_string` (function, line 226) `static size_t js_skip_string(const char *s, size_t i, size_t n)`
  - `js_take_spec` (function, line 233) `static void js_take_spec(const char *s, size_t i, size_t n,
                         char (*out)[...`
  - `pf_scan_imports` (function, line 248) `size_t pf_scan_imports(const char *js, size_t len, char (*out)[PF_SPEC_MAX], size_t cap)`
  - `pf_pool_add` (function, line 295) `int pf_pool_add(pf_pool *p, const char *url)`
  - `pf_is_js` (function, line 319) `static int pf_is_js(const char *url, const char *ctype)`
  - `pf_url_cb` (function, line 327) `static int pf_url_cb(void *ctx, const char *base, const char *ref, char *out, size_t outsz)`
  - `pf_url_shaped` (function, line 332) `static int pf_url_shaped(const char *sp)`
  - `pf_follow_imports` (function, line 341) `static void pf_follow_imports(pf_pool *p, const char *base, const char *body, size_t len)`
  - `pf_worker` (function, line 357) `static void *pf_worker(void *arg)`
  - `pf_pool_start` (function, line 397) `int pf_pool_start(pf_pool *p, const char *const *urls, size_t nurls,
                  pf_fetch_f...`
  - `pool_start` (function, line 404) `static int pool_start(pf_pool *p, const char *const *urls, const int *dests, size_t nurls,
      ...`
  - `pf_pool_take` (function, line 455) `int pf_pool_take(pf_pool *p, const char *url, int *rc, int *status,
                 char **body,...`
  - `pf_find_importmap` (function, line 494) `int pf_find_importmap(const char *html, size_t len, size_t *start, size_t *n)`
  - `pf_pool_start_page` (function, line 515) `int pf_pool_start_page(pf_pool *p, const char *html, size_t len, const char *page_url,
          ...`
  - `pf_pool_finish` (function, line 554) `void pf_pool_finish(pf_pool *p)`
  - `pf_pooled_fetch` (function, line 575) `int pf_pooled_fetch(void *vctx, const char *method, const char *url,
                    const ch...`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `PF_MAX_URL` (macro, line 25) `#define PF_MAX_URL`
- Depends on: `include/import_map.h`, `include/prefetch.h`, `include/req_meta.h`, `include/url.h`

## src/prefs.c
- Doc: url_valid: A representable URL: 1..PREFS_MAX_URL-1 bytes, no control bytes, no DEL. * Space is...
- Layer: utility
- Language: c
- Symbols:
  - `sbuf` (struct, line 391)
  - `url_valid` (function, line 27) `static int url_valid(const char *url)`
  - `title_clean` (function, line 40) `static char *title_clean(const char *src)`
  - `prefs_init` (function, line 67) `void prefs_init(prefs_state *p)`
  - `prefs_free` (function, line 77) `void prefs_free(prefs_state *p)`
  - `bookmark_push` (function, line 94) `static prefs_status bookmark_push(prefs_state *p, const char *url, const char *title)`
  - `history_push_back` (function, line 112) `static prefs_status history_push_back(prefs_state *p, const char *url)`
  - `prefs_bookmark_index` (function, line 128) `int prefs_bookmark_index(const prefs_state *p, const char *url)`
  - `prefs_bookmark_toggle` (function, line 135) `prefs_status prefs_bookmark_toggle(prefs_state *p, const char *url,
                             ...`
  - `prefs_history_add` (function, line 155) `prefs_status prefs_history_add(prefs_state *p, const char *url)`
  - `prefs_format` (function, line 186) `prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len)`
  - `apply_kv` (function, line 238) `static void apply_kv(prefs_state *out, const char *key, long val)`
  - `prefs_parse` (function, line 258) `prefs_status prefs_parse(const char *text, size_t len, prefs_state *out)`
  - `ci_eq` (function, line 324) `static int ci_eq(char a, char b)`
  - `ci_starts` (function, line 330) `static int ci_starts(const char *s, const char *q)`
  - `ci_contains` (function, line 338) `static int ci_contains(const char *s, const char *q)`
  - `url_prefix_match` (function, line 347) `static int url_prefix_match(const char *url, const char *q)`
  - `sugg_push` (function, line 359) `static void sugg_push(char *out, size_t row_len, int max_rows, int *n,
                      cons...`
  - `prefs_suggest` (function, line 368) `int prefs_suggest(const prefs_state *p, const char *query,
                  char *out, size_t ro...`
  - `sb_put` (function, line 393) `static void sb_put(sbuf *b, const char *s, size_t n)`
  - `sb_str` (function, line 408) `static void sb_str(sbuf *b, const char *s)`
  - `sb_esc` (function, line 411) `static void sb_esc(sbuf *b, const char *s)`
  - `sb_link_item` (function, line 424) `static void sb_link_item(sbuf *b, const char *url, const char *label)`
  - `prefs_bookmarks_page` (function, line 432) `prefs_status prefs_bookmarks_page(const prefs_state *p, char **out, size_t *out_len)`
  - `_POSIX_C_SOURCE` (macro, line 11) `#define _POSIX_C_SOURCE`
  - `PREFS_MAGIC` (macro, line 21) `#define PREFS_MAGIC`
- Depends on: `include/prefs.h`, `include/url.h`, `include/zoom.h`

## src/pres_hints.c
- Doc: pres_hints (ph_) -- see include/pres_hints.h and spec/pres_hints.md.
- Layer: utility
- Language: c
- Symbols:
  - `ph_is_space` (function, line 11) `static int ph_is_space(char c)`
  - `ph_parse_dimension` (function, line 15) `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille)`
  - `ph_ci_eq` (function, line 43) `static int ph_ci_eq(const char *s, size_t len, const char *word)`
  - `ph_align` (function, line 54) `static css_align ph_align(ph_attr_fn get, void *ctx)`
  - `ph_width` (function, line 65) `static void ph_width(ph_attr_fn get, void *ctx, css_style *cs)`
  - `ph_is_heading` (function, line 77) `static int ph_is_heading(const char *tag)`
  - `ph_color` (function, line 82) `static int ph_color(ph_attr_fn get, void *ctx, const char *name)`
  - `ph_bgcolor` (function, line 94) `static void ph_bgcolor(ph_attr_fn get, void *ctx, css_style *cs)`
  - `ph_hr` (function, line 101) `static void ph_hr(ph_attr_fn get, void *ctx, css_style *cs)`
  - `ph_iframe` (function, line 136) `static void ph_iframe(ph_attr_fn get, void *ctx, css_style *cs)`
  - `ph_default_lp` (function, line 148) `static void ph_default_lp(css_style *cs, int *px, int slot, int v)`
  - `ph_backdrop` (function, line 153) `static void ph_backdrop(css_style *cs, int color)`
  - `ph_t7` (function, line 169) `static int ph_t7(int rgb, int percent)`
  - `ph_top_layer` (function, line 174) `void ph_top_layer(css_style *cs, ph_top kind, int em, const css_style *backdrop)`
  - `ph_apply` (function, line 212) `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs)`
  - `ph_parse_nonneg` (function, line 268) `int ph_parse_nonneg(const char *s, size_t len, int *out)`
  - `ph_parse_valign` (function, line 284) `int ph_parse_valign(const char *s, size_t len)`
  - `ph_table_cellpadding` (function, line 294) `int ph_table_cellpadding(ph_attr_fn get, void *ctx)`
  - `ph_cell_padding` (function, line 302) `void ph_cell_padding(int cellpad, css_style *cs)`
  - `ph_table_border` (function, line 312) `int ph_table_border(ph_attr_fn get, void *ctx, int *color)`
  - `ph_frame` (function, line 325) `void ph_frame(int width, int style, int color, css_style *cs)`
  - `ph_row_box` (function, line 340) `void ph_row_box(css_style *cs)`
  - `PH_PER_MILLE_MAX` (macro, line 9) `#define PH_PER_MILLE_MAX`
- Depends on: `include/css_color.h`, `include/pres_hints.h`

## src/profile.c
- Doc: keyfile_create: #include <unistd.h> #include <openssl/crypto.h> #include <openssl/rand.h>...
- Layer: utility
- Language: c
- Symbols:
  - `join_path` (function, line 29) `static int join_path(const profile_ctx *ctx, const char *name,
                     char *out, si...`
  - `keyfile_create` (function, line 36) `static profile_status keyfile_create(const char *dir, const char *path,
                         ...`
  - `profile_open` (function, line 59) `profile_status profile_open(profile_ctx *ctx, const char *dir)`
  - `map_ds` (function, line 98) `static profile_status map_ds(ds_status ds)`
  - `profile_load` (function, line 112) `profile_status profile_load(const profile_ctx *ctx, prefs_state *out)`
  - `profile_save` (function, line 133) `profile_status profile_save(const profile_ctx *ctx, const prefs_state *p)`
  - `profile_close` (function, line 149) `void profile_close(profile_ctx *ctx)`
  - `_POSIX_C_SOURCE` (macro, line 11) `#define _POSIX_C_SOURCE`
  - `PROFILE_KEYFILE_LEN` (macro, line 27) `#define PROFILE_KEYFILE_LEN`
- Depends on: `include/disk_store.h`, `include/profile.h`

## src/pv_canvas.c
- Layer: utility
- Language: c
- Symbols:
  - `pv_canvas_add` (function, line 12) `pv_status pv_canvas_add(pv_view *v, int32_t node, uint32_t w, uint32_t h, const uint8_t *argb)`
  - `pv_canvas_find` (function, line 37) `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node)`
  - `pv_canvas_count` (function, line 43) `size_t pv_canvas_count(const pv_view *v)`
  - `pv_canvas_at` (function, line 45) `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i)`
  - `pv_canvas_clear` (function, line 49) `void pv_canvas_clear(pv_view *v)`
  - `pv_canvas_src_node` (function, line 58) `int32_t pv_canvas_src_node(const char *src)`
- Depends on: `include/freedom_config.h`, `include/page_view.h`

## src/pv_clear.c
- Doc: Freedom - `clear` belongs to the element, not to each run in it (CSS 2.1 9.5.2, spec/float.md).
- Layer: utility
- Language: c
- Symbols:
  - `block_already_open` (function, line 11) `static int block_already_open(const pv_view *v, size_t k, const lxb_dom_node_t *const *by_id, siz...`
  - `pv_clear_pass` (function, line 23) `int pv_clear_pass(pv_view *v, const pv_node_map *map)`
  - `node_within` (function, line 45) `static int node_within(const lxb_dom_node_t *n, const lxb_dom_node_t *anc)`
  - `pv_clear_gap_leave` (function, line 51) `void pv_clear_gap_leave(pv_clear_gap *g, pv_view *v, const lxb_dom_node_t *n)`
  - `pv_clear_gap_enter` (function, line 69) `void pv_clear_gap_enter(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *n, int clear)`
- Depends on: `src/page_view_internal.h`

## src/pv_collapse.c
- Doc: the collapsing border model over the parsed tables (spec/border_collapse.md).
- Layer: utility
- Language: c
- Symbols:
  - `table_grid` (struct, line 12)
  - `own_style` (function, line 23) `static css_style *own_style(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache)`
  - `read_sides` (function, line 28) `static void read_sides(const css_style *cs, bcl_side out[4])`
  - `write_sides` (function, line 43) `static void write_sides(css_style *cs, const bcl_side in[4])`
  - `grow` (function, line 50) `static int grow(void **p, size_t *cap, size_t need, size_t size)`
  - `keep_strip` (function, line 62) `static int keep_strip(table_grid *t, lxb_dom_element_t *el)`
  - `add_row` (function, line 69) `static int add_row(table_grid *t, lxb_dom_element_t *row, const bcl_side group[4], const css_shee...`
  - `add_group` (function, line 112) `static int add_group(table_grid *t, lxb_dom_node_t *g, const css_sheet *sheet, pv_style_cache *ca...`
  - `collapse_table` (function, line 135) `static void collapse_table(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache)`
  - `pv_collapse_pass` (function, line 169) `void pv_collapse_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache)`
- Depends on: `include/border_collapse.h`, `src/page_view_internal.h`

## src/pv_cols.c
- Doc: `<col>`/`<colgroup>` widths (CSS 2.1 17.3, spec/table_layout.md).
- Layer: utility
- Language: c
- Symbols:
  - `col_width` (struct, line 10)
  - `own_style` (function, line 12) `static css_style *own_style(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)`
  - `width_of` (function, line 17) `static col_width width_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)`
  - `add_cols` (function, line 34) `static int add_cols(lxb_dom_node_t *n, col_width w, col_width *col, int at)`
  - `side_px` (function, line 41) `static int side_px(int v)`
  - `give_width` (function, line 43) `static void give_width(css_style *cs, col_width w)`
  - `first_row` (function, line 60) `static lxb_dom_node_t *first_row(lxb_dom_node_t *table, const css_sheet *sheet, pv_style_cache *c...`
  - `pv_col_widths` (function, line 76) `void pv_col_widths(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache)`
- Depends on: `src/page_view_internal.h`

## src/pv_container.c
- Doc: node_next: pv_container — author flex/grid containers as structure: the builder helpers, the...
- Layer: infrastructure
- Language: c
- Symbols:
  - `node_next` (function, line 14) `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)`
  - `is_block_tag` (function, line 24) `int is_block_tag(lxb_tag_id_t t)`
  - `is_block_like` (function, line 49) `int is_block_like(lxb_tag_id_t t, css_display display)`
  - `resolves` (function, line 78) `* box_tree already resolves (R4/R8) had nothing to place -- every badge/close
 * button/tooltip w...`
  - `is_block_like_style` (function, line 90) `int is_block_like_style(lxb_tag_id_t t, const css_style *cs)`
  - `generates_box` (function, line 94) `static int generates_box(lxb_tag_id_t t, css_display display)`
  - `generates_box_style` (function, line 106) `int generates_box_style(lxb_tag_id_t t, const css_style *cs)`
  - `causes_block_break` (function, line 113) `int causes_block_break(lxb_tag_id_t t, css_display display)`
  - `pre_ancestor` (function, line 126) `int pre_ancestor(const lxb_dom_node_t *n)`
  - `text_node_is_blank` (function, line 137) `int text_node_is_blank(const lxb_dom_node_t *c)`
  - `ua_tag_of` (function, line 158) `bx_ua_tag ua_tag_of(lxb_tag_id_t t)`
  - `heading_level` (function, line 180) `int heading_level(lxb_tag_id_t t)`
  - `is_skipped_tag` (function, line 192) `static int is_skipped_tag(lxb_tag_id_t t)`
  - `node_tag` (function, line 213) `lxb_tag_id_t node_tag(const lxb_dom_node_t *n)`
  - `in_skipped_subtree` (function, line 221) `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                     ...`
  - `color_attr` (function, line 240) `static int color_attr(lxb_dom_element_t *el, const char *name, size_t name_len)`
  - `font_color_attr` (function, line 257) `int font_color_attr(lxb_dom_element_t *el)`
  - `item_space_before` (function, line 260) `static int item_space_before(const lxb_dom_node_t *item)`
  - `item_ordinal` (function, line 275) `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item)`
  - `pv_content_hidden` (function, line 302) `int pv_content_hidden(int box_hidden, int run_visibility)`
  - `pv_text_ext_reset` (function, line 308) `void pv_text_ext_reset(pv_text_ext *e)`
  - `pv_text_ext_merge` (function, line 340) `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs)`
  - `css_has_hbox` (function, line 414) `int css_has_hbox(const css_style *cs)`
  - `pv_mauto_of` (function, line 428) `int pv_mauto_of(const css_style *cs)`
  - `is_table_box` (function, line 435) `static int is_table_box(const css_style *cs)`
  - `css_hbox_resolve` (function, line 439) `void css_hbox_resolve(const css_style *cs, pv_box_info *out)`
  - `css_has_position` (function, line 505) `static int css_has_position(const css_style *cs)`
  - `border_side_cleared` (function, line 512) `static int border_side_cleared(int width, int style)`
  - `pv_control_frame_cleared` (function, line 518) `int pv_control_frame_cleared(const css_style *cs)`
  - `ua_field_background` (function, line 530) `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color)`
  - `css_moves` (function, line 537) `static int css_moves(const css_style *cs)`
  - `css_has_boxdeco` (function, line 541) `int css_has_boxdeco(const css_style *cs)`
  - `cont_def_reset` (function, line 675) `static void cont_def_reset(pv_cont_def *d)`
  - `cont_reg_init` (function, line 695) `int cont_reg_init(pv_container_reg *reg, size_t cap)`
  - `cont_reg_free` (function, line 708) `void cont_reg_free(pv_container_reg *reg)`
  - `container_id` (function, line 714) `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node)`
  - `annotate_flow_run` (function, line 803) `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items,
                 ...`
  - `after_pending_emit` (function, line 832) `pv_status after_pending_emit(pv_view *v, pv_container_reg *reg, pv_item_track *items,
           ...`
  - `trying` (function, line 860) `* a real page passes without trying (slashdot's front page saturates it), and past
 * it box_reg_...`
  - `box_reg_find` (function, line 890) `int box_reg_find(const pv_box_reg *r, const lxb_dom_node_t *key)`
  - `box_reg_has` (function, line 898) `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node)`
  - `box_reg_free` (function, line 902) `void box_reg_free(pv_box_reg *r)`
  - `border_side_off` (function, line 909) `static int border_side_off(int style)`
  - `boxdef_from_style` (function, line 916) `void boxdef_from_style(pv_box_def *d, const css_style *cs)`
  - `box_reg_id` (function, line 1158) `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
                  ...`
  - `motion_add` (function, line 1206) `static int motion_add(cmo_table *t, int32_t key, const css_style *cs, const css_sheet *sheet)`
  - `pseudo_box_reg` (function, line 1217) `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,
                          ...`
  - `pv_motion_elements` (function, line 1241) `void pv_motion_elements(pv_view *v, const pv_style_cache *cache, const pv_node_map *ids, const cs...`
  - `pseudo_inline_reg` (function, line 1250) `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,
                      c...`
  - `pseudo_generates_box` (function, line 1261) `int pseudo_generates_box(const css_style *ps)`
  - `opens_window` (function, line 1275) `static int opens_window(const lxb_dom_node_t *a)`
  - `pv_link_table` (function, line 1286) `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *...`
  - `pv_lift_style` (function, line 1314) `char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen)`
  - `pv_keep_data` (function, line 1318) `void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d)`
  - `content` (function, line 218) `* a <noscript> ancestor also suppresses content (the script would run, so the * fallback is hidden);`
  - `it` (function, line 298) `* it (they inherit in CSS). list_style drives the <li> marker (structural);`
  - `here` (function, line 1030) `* always 0 here (the engine sizes boxes by their content). An intrinsic * keyword on the block axis (CSS Sizing 3...`
  - `glyphs` (function, line 1086) `* glyphs (the runs carry it as their fill source);`
  - `_POSIX_C_SOURCE` (macro, line 6) `#define _POSIX_C_SOURCE`
- Depends on: `src/page_view_internal.h`

## src/pv_counters.c
- Doc: pv_cnt_resolve_field: static const char *pv_cnt_attr(void *ctx, const char *name) {...
- Layer: utility
- Language: c
- Symbols:
  - `pv_cnt_attr` (function, line 8) `static const char *pv_cnt_attr(void *ctx, const char *name)`
  - `pv_cnt_resolve_field` (function, line 21) `static void pv_cnt_resolve_field(cnt_state *st, lxb_dom_element_t *el, char *field)`
  - `pv_cnt_enter` (function, line 52) `static int pv_cnt_enter(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,
    ...`
  - `pv_cnt_exit` (function, line 87) `static void pv_cnt_exit(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,
    ...`
  - `pv_counters_pass` (function, line 104) `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache)`
- Depends on: `src/page_view_internal.h`

## src/pv_generated.c
- Doc: takes_no_space: } static int blank(const char *s) { while (*s == ' ' || *s == '\t' || *s == '\n'...
- Layer: utility
- Language: c
- Symbols:
  - `blank` (function, line 22) `static int blank(const char *s)`
  - `inside` (function, line 27) `static int inside(const lxb_dom_node_t *n, const lxb_dom_node_t *anc)`
  - `takes_no_space` (function, line 34) `static int takes_no_space(const css_style *ps)`
  - `emit` (function, line 43) `static pv_status emit(pv_gen *g, lxb_dom_node_t *host, int which)`
  - `pv_gen_enter` (function, line 141) `pv_status pv_gen_enter(pv_gen *g, lxb_dom_node_t *host)`
  - `pv_gen_leave` (function, line 161) `pv_status pv_gen_leave(pv_gen *g, const lxb_dom_node_t *next, const lxb_dom_node_t *within)`
  - `PV_GEN_DEPTH_MAX` (macro, line 12) `#define PV_GEN_DEPTH_MAX`
- Depends on: `src/page_view_internal.h`

## src/pv_inline.c
- Doc: is_bold_tag: Tags the user-agent sheet renders bold.
- Layer: utility
- Language: c
- Symbols:
  - `is_bold_tag` (function, line 20) `static int is_bold_tag(lxb_tag_id_t t)`
  - `is_italic_tag` (function, line 25) `static int is_italic_tag(lxb_tag_id_t t)`
  - `is_mono_tag` (function, line 30) `int is_mono_tag(lxb_tag_id_t t)`
  - `mono_generic_size` (function, line 38) `void mono_generic_size(const pv_text_ext *ext, int *font_scale)`
  - `is_inline_level_style` (function, line 47) `static int is_inline_level_style(lxb_tag_id_t t, const css_style *cs)`
  - `inline_raise` (function, line 56) `static void inline_raise(const lxb_dom_node_t *p, const css_style *cs,
                         c...`
  - `inline_rel_shift` (function, line 82) `static void inline_rel_shift(const css_style *cs, pv_text_ext *ext)`
  - `in_mixed_line` (function, line 91) `static int in_mixed_line(const lxb_dom_node_t *p, const css_sheet *sheet,
                       ...`
  - `is_float_container_style` (function, line 112) `static int is_float_container_style(const css_style *cs)`
  - `row_lone_float_side` (function, line 120) `static int row_lone_float_side(const lxb_dom_node_t *p, const css_sheet *sheet,
                 ...`
  - `children_all_inline_block` (function, line 152) `static int children_all_inline_block(const lxb_dom_node_t *p, const css_sheet *sheet,
           ...`
  - `atoms_under` (function, line 158) `static int atoms_under(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *cache, in...`
  - `it` (function, line 187) `* without it (minified markup) keeps the row gapless -- the mixed case is a known limit. */
stati...`
  - `row_atoms_space_separated` (function, line 212) `static int row_atoms_space_separated(const lxb_dom_node_t *p, const css_sheet *sheet,
           ...`
  - `col_has_free_space` (function, line 221) `static int col_has_free_space(const css_style *cs)`
  - `flex_column_flows_as_block` (function, line 226) `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs,
                   ...`
  - `column_item_gives_way` (function, line 237) `static int column_item_gives_way(const css_style *col, const css_style *item)`
  - `flex_column_flows_as_block_uncached` (function, line 244) `static int flex_column_flows_as_block_uncached(const lxb_dom_node_t *el, const css_style *cs,
   ...`
  - `fold_column_gap` (function, line 313) `static void fold_column_gap(const lxb_dom_node_t *el, css_style *cs,
                            ...`
  - `column_gap_candidate` (function, line 338) `static int column_gap_candidate(const lxb_dom_node_t *el, const css_sheet *sheet,
               ...`
  - `is_layout_container` (function, line 348) `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs,
                          ...`
  - `is_anon_cell_row` (function, line 364) `static int is_anon_cell_row(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *cache)`
  - `is_hidden_input` (function, line 407) `static int is_hidden_input(const lxb_dom_node_t *n)`
  - `holds_only` (function, line 417) `static int holds_only(const lxb_dom_node_t *el, const lxb_dom_node_t *inner, const css_sheet *she...`
  - `css_has_hmargin` (function, line 437) `static int css_has_hmargin(const css_style *cs)`
  - `stops_decoration` (function, line 448) `static int stops_decoration(const lxb_dom_node_t *p, const css_style *cs,
                       ...`
  - `item_sizes_itself` (function, line 484) `static int item_sizes_itself(const lxb_dom_node_t *el, const css_style *cs,
                     ...`
  - `li_is_list_item` (function, line 500) `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet,
                           ...`
  - `float_width_px` (function, line 508) `static int float_width_px(const css_style *cs)`
  - `row_element` (function, line 533) `static const lxb_dom_node_t *row_element(const lxb_dom_node_t *par, const css_sheet *sheet,
     ...`
  - `is_row_wrapper` (function, line 544) `static int is_row_wrapper(const lxb_dom_node_t *p, const css_style *cs, const css_sheet *sheet,
 ...`
  - `pv_element_has_before` (function, line 604) `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,
                            ...`
  - `has_flow_content` (function, line 617) `int has_flow_content(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet,...`
  - `subtree_has_own_text` (function, line 640) `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                   ...`
  - `is_plain_wrapper` (function, line 662) `static int is_plain_wrapper(const lxb_dom_node_t *c, const css_style *cs)`
  - `element_is_content_leaf_d` (function, line 674) `static int element_is_content_leaf_d(const lxb_dom_node_t *n, const css_sheet *sheet,
           ...`
  - `media_has_source` (function, line 700) `int media_has_source(const lxb_dom_node_t *n)`
  - `element_is_content_leaf` (function, line 714) `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet,
                    ...`
  - `area_lines` (function, line 723) `static void area_lines(const css_style *cs, unsigned name, int gl[4])`
  - `resolve_context` (function, line 734) `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                       ...`
  - `opens` (function, line 1112) `* painter applies it when the box opens (band/shared context) — seeding
             * it onto ru...`
  - `css_inline_boxdeco` (function, line 1177) `css_inline_boxdeco(cs) &&
                           !is_layout_item(p, sheet, style_cache))`
  - `margins` (function, line 1230) `* margins (boxdef_from_style) and the painter applies them when
                         * it ope...`
  - `container` (function, line 1366) `* membership in this container (and none in any container further out,
                 * since i...`
  - `walk` (function, line 1505) `* far on this walk (they are all inside this element). */

                        /* The innermo...`
  - `float` (function, line 1622) `* genuinely nested float (oid != id) takes the deferred-column path. */
    if (cont->float_oid =...`
  - `collapse_ws` (function, line 1673) `char *collapse_ws(const char *s, size_t n)`
  - `pv_frame_marked` (function, line 1694) `int pv_frame_marked(const lxb_dom_node_t *n)`
  - `parse_dim` (function, line 1705) `int parse_dim(const lxb_char_t *s, size_t len)`
  - `node_tag` (function, line 883) `&& node_tag(p) != LXB_TAG_TD && node_tag(p) != LXB_TAG_TH && is_inline_level_style(t, cs);`
  - `declares` (function, line 936) `* declares (ua_flow_box);`
  - `outermost` (function, line 1052) `* nearest IS the outermost (single-level float, old path). */ cont->float_oid = container_id(float_reg, p);`
  - `_POSIX_C_SOURCE` (macro, line 6) `#define _POSIX_C_SOURCE`
- Depends on: `src/page_view_internal.h`

## src/pv_links.c
- Layer: utility
- Language: c
- Symbols:
  - `pv_links_clear` (function, line 16) `void pv_links_clear(pv_links *l)`
  - `pv_links_href` (function, line 25) `int pv_links_href(pv_links *l, const char *href, size_t len)`
  - `pv_links_add` (function, line 42) `int pv_links_add(pv_links *l, dom_node_id node, int32_t href)`
  - `pv_links_find` (function, line 55) `const char *pv_links_find(const pv_links *l, dom_node_id node)`
  - `pv_links_blank_add` (function, line 61) `int pv_links_blank_add(pv_links *l, int32_t href)`
  - `pv_links_is_blank` (function, line 74) `int pv_links_is_blank(const pv_links *l, const char *href)`
  - `pv_links_copy` (function, line 80) `int pv_links_copy(pv_links *dst, const pv_links *src)`
- Depends on: `include/freedom_config.h`, `include/page_view.h`

## src/pv_live.c
- Doc: box_outside_table: The first box of the chain from `box` that is the table's own or further out...
- Layer: utility
- Language: c
- Symbols:
  - `box_outside_table` (function, line 19) `static int box_outside_table(const pv_box_reg *br, int box, const lxb_dom_node_t *table)`
  - `after_wbr` (function, line 31) `static int after_wbr(const lxb_dom_node_t *n)`
  - `prefix_zwsp` (function, line 42) `static char *prefix_zwsp(const char *s)`
  - `line_strut` (function, line 53) `static int line_strut(const lxb_dom_node_t *n, const css_style *cs, const pv_container_reg *reg,
...`
  - `pv_build_live` (function, line 62) `pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader,
                     ...`
  - `build_tree` (function, line 73) `static pv_status build_tree(const hp_document *doc, int js_enabled, int reader,
                 ...`
  - `px` (function, line 700) `* the viewBox extent for intrinsic px (slashdot social-icon balloon). */
                if (iw <...`
  - `engine` (function, line 1821) `* layout engine (contiguous item gather) drops every cell onto its own row and
         * a 2-col...`
  - `inside` (function, line 205) `* page inside (the top one collapses with the first child's margin), so a * margin-only body stays box-less. */...`
  - `control` (function, line 523) `* caret_color tints the caret of the focused control (2026-07-10). */ pv_set_text_ext(v, &ctl_ext);`
  - `height` (function, line 788) `* times its height (jkanime's donghuas/ovas panes). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
  - `it` (function, line 829) `* pipeline never fetches it (render_doc/the painter look the frame up). */ int fr = snprintf(frame_src, sizeof...`
  - `downstream` (function, line 862) `* downstream (rp_evaluate rejects it). A bare <img> * with nothing to show keeps the old skip. */ const css_style...`
  - `block_id` (function, line 983) `* box block_id (spec/float.md §7d, slashdot rail): without an * anchor the layout layer cannot position it and it...`
  - `URL` (function, line 1126) `* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
  - `content` (function, line 1196) `* gate is the SAME as for elements with content (is_block_like + * css_has_boxdeco): whether a box exists is decided...`
  - `block` (function, line 1442) `* block (Gecko): it never resolves as its own block here. */ if (!br_oof) (void)oof_line_step(&oofl, 0...`
  - `would` (function, line 1635) `* one its text would (bg), like the element's own text. */ pv_set_bgcolor(v, bg);`
  - `flow` (function, line 1686) `* it is removed from flow (CSS 2.1 9.7), so neither a block change nor * a pending break may flush the band through...`
  - `line` (function, line 1830) `* to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);`
  - `_POSIX_C_SOURCE` (macro, line 5) `#define _POSIX_C_SOURCE`
- Depends on: `include/flat_tree.h`, `src/page_view_internal.h`

## src/pv_media.c
- Doc: srcset_slot_width: Parses a sizes attribute ("(max-width: 600px) 100vw, 50vw") and returns the...
- Layer: utility
- Language: c
- Symbols:
  - `present` (function, line 16) `* when no width descriptors are present (density-only or bare URLs). */
void srcset_best_url(cons...`
  - `srcset_slot_width` (function, line 111) `int srcset_slot_width(const lxb_char_t *sizes, size_t slen,
                              int vie...`
  - `dimensions` (function, line 157) `* viewport dimensions (data: inline detection, <picture> <source> scanning). */
void srcset_first...`
  - `find_body` (function, line 189) `lxb_dom_node_t *find_body(lxb_dom_node_t *root)`
  - `find_root_els` (function, line 196) `pv_root_els find_root_els(lxb_dom_node_t *root)`
  - `root_style_dup` (function, line 209) `char *root_style_dup(const pv_root_els *roots)`
  - `attributes` (function, line 225) `* carries those attributes (spec/css.md, "Root matcher"). */
int root_els_match(void *ctx, const ...`
  - `string` (function, line 236) `* Returns a heap string (caller frees) or NULL when neither carries a class —
 * NULL simply mean...`
  - `acquire_page_sheet` (function, line 272) `shc_sheet *acquire_page_sheet(dr_table *refs, lxb_dom_node_t *root, const char *extern_css,
     ...`
  - `forms_free` (function, line 311) `void forms_free(form_table *ft)`
  - `ascii_ieq` (function, line 318) `static int ascii_ieq(const char *s, const char *lit)`
  - `attr_dup` (function, line 330) `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen)`
  - `forms_add` (function, line 339) `int forms_add(form_table *ft, const lxb_dom_node_t *node)`
  - `form_for` (function, line 362) `int form_for(const form_table *ft, const lxb_dom_node_t *n,
                    const lxb_dom_nod...`
  - `under_unrendered` (function, line 378) `static int under_unrendered(const lxb_dom_node_t *n, const lxb_dom_node_t *el)`
  - `collect_text` (function, line 391) `char *collect_text(const lxb_dom_node_t *el)`
  - `classify_input` (function, line 415) `pv_input_type classify_input(const char *type)`
  - `has_attr` (function, line 444) `static int has_attr(lxb_dom_element_t *el, const char *name)`
  - `control_lock` (function, line 450) `int control_lock(lxb_dom_element_t *el)`
  - `add_options` (function, line 462) `static int add_options(sm_buf *b, const lxb_dom_node_t *node, unsigned off, int in_group)`
  - `_POSIX_C_SOURCE` (macro, line 6) `#define _POSIX_C_SOURCE`
- Depends on: `include/select_menu.h`, `src/page_view_internal.h`

## src/pv_strut.c
- Doc: the strut of the lines a small inline text sits on (spec/page_view.md "Strut").
- Layer: utility
- Language: c
- Symbols:
  - `line_block` (function, line 13) `static const lxb_dom_node_t *line_block(const lxb_dom_node_t *el, const css_sheet *sheet, pv_styl...`
  - `generic_only` (function, line 25) `static int generic_only(const char *list)`
  - `font_owner` (function, line 33) `static const lxb_dom_node_t *font_owner(const lxb_dom_node_t *el, const css_sheet *sheet, pv_styl...`
  - `pv_set_strut` (function, line 42) `void pv_set_strut(pv_view *v, const lxb_dom_node_t *text, const css_sheet *sheet, pv_style_cache ...`
- Depends on: `include/freedom_config.h`, `src/page_view_internal.h`


Next: [KB_src_p15.md](KB_src_p15.md)
