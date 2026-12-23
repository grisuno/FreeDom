# Subsystem: src (page 14 of 19)
Previous: [KB_src_p13.md](KB_src_p13.md)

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
  - `css_hbox_resolve` (function, line 435) `void css_hbox_resolve(const css_style *cs, pv_box_info *out)`
  - `css_has_position` (function, line 501) `static int css_has_position(const css_style *cs)`
  - `border_side_cleared` (function, line 508) `static int border_side_cleared(int width, int style)`
  - `pv_control_frame_cleared` (function, line 514) `int pv_control_frame_cleared(const css_style *cs)`
  - `ua_field_background` (function, line 526) `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color)`
  - `css_has_boxdeco` (function, line 533) `int css_has_boxdeco(const css_style *cs)`
  - `cont_def_reset` (function, line 666) `static void cont_def_reset(pv_cont_def *d)`
  - `cont_reg_init` (function, line 686) `int cont_reg_init(pv_container_reg *reg, size_t cap)`
  - `cont_reg_free` (function, line 699) `void cont_reg_free(pv_container_reg *reg)`
  - `container_id` (function, line 705) `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node)`
  - `annotate_flow_run` (function, line 794) `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items,
                 ...`
  - `after_pending_emit` (function, line 823) `pv_status after_pending_emit(pv_view *v, pv_container_reg *reg, pv_item_track *items,
           ...`
  - `trying` (function, line 851) `* a real page passes without trying (slashdot's front page saturates it), and past
 * it box_reg_...`
  - `box_reg_find` (function, line 881) `static int box_reg_find(const pv_box_reg *r, const lxb_dom_node_t *key)`
  - `box_reg_has` (function, line 889) `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node)`
  - `box_reg_free` (function, line 893) `void box_reg_free(pv_box_reg *r)`
  - `border_side_off` (function, line 900) `static int border_side_off(int style)`
  - `boxdef_from_style` (function, line 907) `void boxdef_from_style(pv_box_def *d, const css_style *cs)`
  - `box_reg_id` (function, line 1174) `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
                  ...`
  - `pseudo_box_reg` (function, line 1221) `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,
                          ...`
  - `pseudo_inline_reg` (function, line 1241) `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,
                      c...`
  - `pseudo_generates_box` (function, line 1252) `int pseudo_generates_box(const css_style *ps)`
  - `opens_window` (function, line 1266) `static int opens_window(const lxb_dom_node_t *a)`
  - `pv_link_table` (function, line 1277) `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *...`
  - `pv_lift_style` (function, line 1305) `char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen)`
  - `pv_keep_data` (function, line 1309) `void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d)`
  - `content` (function, line 218) `* a <noscript> ancestor also suppresses content (the script would run, so the * fallback is hidden);`
  - `it` (function, line 298) `* it (they inherit in CSS). list_style drives the <li> marker (structural);`
  - `here` (function, line 1021) `* always 0 here (the engine sizes boxes by their content). An intrinsic * keyword on the block axis (CSS Sizing 3...`
  - `glyphs` (function, line 1076) `* glyphs (the runs carry it as their fill source);`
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
  - `children_all_inline_block` (function, line 139) `static int children_all_inline_block(const lxb_dom_node_t *p, const css_sheet *sheet,
           ...`
  - `it` (function, line 167) `* without it (minified markup) keeps the row gapless -- the mixed case is a known limit. */
stati...`
  - `col_has_free_space` (function, line 192) `static int col_has_free_space(const css_style *cs)`
  - `flex_column_flows_as_block` (function, line 197) `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs,
                   ...`
  - `column_item_gives_way` (function, line 208) `static int column_item_gives_way(const css_style *col, const css_style *item)`
  - `flex_column_flows_as_block_uncached` (function, line 215) `static int flex_column_flows_as_block_uncached(const lxb_dom_node_t *el, const css_style *cs,
   ...`
  - `fold_column_gap` (function, line 284) `static void fold_column_gap(const lxb_dom_node_t *el, css_style *cs,
                            ...`
  - `column_gap_candidate` (function, line 309) `static int column_gap_candidate(const lxb_dom_node_t *el, const css_sheet *sheet,
               ...`
  - `is_layout_container` (function, line 319) `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs,
                          ...`
  - `is_anon_cell_row` (function, line 335) `static int is_anon_cell_row(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *cache)`
  - `is_hidden_input` (function, line 378) `static int is_hidden_input(const lxb_dom_node_t *n)`
  - `holds_only` (function, line 388) `static int holds_only(const lxb_dom_node_t *el, const lxb_dom_node_t *inner, const css_sheet *she...`
  - `css_has_hmargin` (function, line 408) `static int css_has_hmargin(const css_style *cs)`
  - `stops_decoration` (function, line 419) `static int stops_decoration(const lxb_dom_node_t *p, const css_style *cs,
                       ...`
  - `item_sizes_itself` (function, line 455) `static int item_sizes_itself(const lxb_dom_node_t *el, const css_style *cs,
                     ...`
  - `li_is_list_item` (function, line 471) `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet,
                           ...`
  - `float_width_px` (function, line 479) `static int float_width_px(const css_style *cs)`
  - `pv_element_has_before` (function, line 554) `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,
                            ...`
  - `has_flow_content` (function, line 567) `int has_flow_content(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet,...`
  - `subtree_has_own_text` (function, line 590) `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                   ...`
  - `is_plain_wrapper` (function, line 612) `static int is_plain_wrapper(const lxb_dom_node_t *c, const css_style *cs)`
  - `element_is_content_leaf_d` (function, line 624) `static int element_is_content_leaf_d(const lxb_dom_node_t *n, const css_sheet *sheet,
           ...`
  - `media_has_source` (function, line 650) `int media_has_source(const lxb_dom_node_t *n)`
  - `element_is_content_leaf` (function, line 664) `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet,
                    ...`
  - `area_lines` (function, line 673) `static void area_lines(const css_style *cs, unsigned name, int gl[4])`
  - `resolve_context` (function, line 684) `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                       ...`
  - `opens` (function, line 1062) `* painter applies it when the box opens (band/shared context) — seeding
             * it onto ru...`
  - `css_inline_boxdeco` (function, line 1127) `css_inline_boxdeco(cs) &&
                           !is_layout_item(p, sheet, style_cache))`
  - `margins` (function, line 1180) `* margins (boxdef_from_style) and the painter applies them when
                         * it ope...`
  - `container` (function, line 1316) `* membership in this container (and none in any container further out,
                 * since i...`
  - `walk` (function, line 1455) `* far on this walk (they are all inside this element). */

                        /* The innermo...`
  - `float` (function, line 1572) `* genuinely nested float (oid != id) takes the deferred-column path. */
    if (cont->float_oid =...`
  - `collapse_ws` (function, line 1623) `char *collapse_ws(const char *s, size_t n)`
  - `pv_frame_marked` (function, line 1644) `int pv_frame_marked(const lxb_dom_node_t *n)`
  - `parse_dim` (function, line 1653) `int parse_dim(const lxb_char_t *s, size_t len)`
  - `node_tag` (function, line 833) `&& node_tag(p) != LXB_TAG_TD && node_tag(p) != LXB_TAG_TH && is_inline_level_style(t, cs);`
  - `declares` (function, line 886) `* declares (ua_flow_box);`
  - `outermost` (function, line 1002) `* nearest IS the outermost (single-level float, old path). */ cont->float_oid = container_id(float_reg, p);`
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
  - `px` (function, line 697) `* the viewBox extent for intrinsic px (slashdot social-icon balloon). */
                if (iw <...`
  - `engine` (function, line 1815) `* layout engine (contiguous item gather) drops every cell onto its own row and
         * a 2-col...`
  - `inside` (function, line 202) `* page inside (the top one collapses with the first child's margin), so a * margin-only body stays box-less. */...`
  - `control` (function, line 520) `* caret_color tints the caret of the focused control (2026-07-10). */ pv_set_text_ext(v, &ctl_ext);`
  - `height` (function, line 785) `* times its height (jkanime's donghuas/ovas panes). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
  - `it` (function, line 826) `* pipeline never fetches it (render_doc/the painter look the frame up). */ int fr = snprintf(frame_src, sizeof...`
  - `downstream` (function, line 858) `* downstream (rp_evaluate rejects it). A bare <img> * with nothing to show keeps the old skip. */ const css_style...`
  - `block_id` (function, line 977) `* box block_id (spec/float.md §7d, slashdot rail): without an * anchor the layout layer cannot position it and it...`
  - `URL` (function, line 1120) `* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
  - `content` (function, line 1190) `* gate is the SAME as for elements with content (is_block_like + * css_has_boxdeco): whether a box exists is decided...`
  - `block` (function, line 1436) `* block (Gecko): it never resolves as its own block here. */ if (!br_oof) (void)oof_line_step(&oofl, 0...`
  - `would` (function, line 1629) `* one its text would (bg), like the element's own text. */ pv_set_bgcolor(v, bg);`
  - `flow` (function, line 1680) `* it is removed from flow (CSS 2.1 9.7), so neither a block change nor * a pending break may flush the band through...`
  - `line` (function, line 1824) `* to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);`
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
  - `form_for` (function, line 359) `int form_for(const form_table *ft, const lxb_dom_node_t *n,
                    const lxb_dom_nod...`
  - `under_unrendered` (function, line 375) `static int under_unrendered(const lxb_dom_node_t *n, const lxb_dom_node_t *el)`
  - `collect_text` (function, line 388) `char *collect_text(const lxb_dom_node_t *el)`
  - `classify_input` (function, line 412) `pv_input_type classify_input(const char *type)`
  - `has_attr` (function, line 440) `static int has_attr(lxb_dom_element_t *el, const char *name)`
  - `control_lock` (function, line 446) `int control_lock(lxb_dom_element_t *el)`
  - `add_options` (function, line 458) `static int add_options(sm_buf *b, const lxb_dom_node_t *node, unsigned off, int in_group)`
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

## src/pv_style.c
- Doc: ua_face: if (cs->margin_bottom != CSS_LEN_UNSET) h -= (double)cs->margin_bottom; return (h >...
- Layer: utility
- Language: c
- Symbols:
  - `ua_face` (enum, line 501)
  - `pseudo_is_oof` (function, line 13) `int pseudo_is_oof(const css_style *ps)`
  - `pseudo_inline_box` (function, line 22) `int pseudo_inline_box(const css_style *ps)`
  - `pseudo_text_ext` (function, line 40) `void pseudo_text_ext(pv_text_ext *e, const css_style *ps)`
  - `pseudo_is_block` (function, line 50) `int pseudo_is_block(const css_style *ps)`
  - `pseudo_key` (function, line 56) `const void *pseudo_key(const lxb_dom_node_t *el, int which)`
  - `pv_ptr_hash` (function, line 60) `static size_t pv_ptr_hash(const void *p)`
  - `pv_cache_reindex` (function, line 68) `static void pv_cache_reindex(pv_style_cache *c)`
  - `pv_style_cache_init` (function, line 78) `int pv_style_cache_init(pv_style_cache *c)`
  - `pv_style_cache_free` (function, line 100) `void pv_style_cache_free(pv_style_cache *c)`
  - `pv_style_cache_reserve` (function, line 122) `void pv_style_cache_reserve(pv_style_cache *c, size_t n)`
  - `pv_cache_find` (function, line 147) `static long pv_cache_find(const pv_style_cache *cache, const lxb_dom_node_t *node)`
  - `pv_cached_style` (function, line 158) `css_style *pv_cached_style(pv_style_cache *cache, const lxb_dom_node_t *node)`
  - `pv_cached_font_px` (function, line 167) `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node)`
  - `pv_cached_line_scale` (function, line 172) `int pv_cached_line_scale(const pv_style_cache *cache, const lxb_dom_node_t *node)`
  - `pv_cache_put` (function, line 177) `static void pv_cache_put(pv_style_cache *cache, const lxb_dom_node_t *node,
                     ...`
  - `pv_var_push` (function, line 227) `static const cvr_chain *pv_var_push(pv_style_cache *cache, cvr_table *own,
                      ...`
  - `pv_cq_push` (function, line 250) `static const cmq_container *pv_cq_push(pv_style_cache *cache, const lxb_dom_node_t *node,
       ...`
  - `pv_parent_element` (function, line 289) `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el)`
  - `pv_hint_attr` (function, line 296) `static const char *pv_hint_attr(void *ctx, const char *name, size_t *len)`
  - `pv_cell_table` (function, line 323) `static lxb_dom_element_t *pv_cell_table(lxb_dom_element_t *el)`
  - `table_role` (function, line 330) `static bx_table_role table_role(const lxb_dom_node_t *n, const css_style *cs)`
  - `color_over` (function, line 341) `static int color_over(int top, int at, int under, int au, int *a)`
  - `align_declared_above` (function, line 393) `static int align_declared_above(lxb_dom_element_t *el, const pv_style_cache *cache)`
  - `pv_apply_pres_hints` (function, line 402) `static void pv_apply_pres_hints(lxb_dom_element_t *el, css_style *cs, const pv_style_cache *cache)`
  - `css_width_declared` (function, line 491) `static int css_width_declared(const css_style *cs)`
  - `attr_type_is` (function, line 496) `static int attr_type_is(const char *type, size_t tl, const char *want)`
  - `input_face` (function, line 504) `static ua_face input_face(lxb_dom_element_t *el, lxb_tag_id_t t)`
  - `ua_control_box` (function, line 523) `static void ua_control_box(css_style *cs, ua_face face)`
  - `pv_ua_control_def` (function, line 563) `void pv_ua_control_def(pv_input_type type, dom_node_id node, pv_box_def *out)`
  - `pv_scheme_init` (function, line 586) `void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark)`
  - `settle_scheme` (function, line 607) `static void settle_scheme(css_style *cs, const pv_style_cache *cache, int parent, int is_root)`
  - `column_stretches` (function, line 618) `static int column_stretches(const css_style *cs)`
  - `blockify_column_item` (function, line 626) `static void blockify_column_item(lxb_dom_element_t *el, css_style *cs)`
  - `holds_plain_text` (function, line 644) `static int holds_plain_text(const lxb_dom_node_t *n)`
  - `flatten_text_flex` (function, line 657) `static void flatten_text_flex(const lxb_dom_element_t *el, css_style *cs, int parent_disp)`
  - `legend_child` (function, line 674) `static const lxb_dom_node_t *legend_child(const lxb_dom_node_t *fs)`
  - `ua_legend` (function, line 682) `static void ua_legend(const lxb_dom_element_t *el, css_style *cs, const css_style *fs, int behind)`
  - `ua_caption` (function, line 704) `static void ua_caption(css_style *cs, const css_style *table)`
  - `is_list_tag` (function, line 712) `static int is_list_tag(lxb_tag_id_t t)`
  - `opens_with_element` (function, line 718) `static int opens_with_element(const lxb_dom_node_t *n)`
  - `ua_flow_box` (function, line 731) `static void ua_flow_box(const lxb_dom_element_t *el, css_style *cs, double font)`
  - `ua_fieldset` (function, line 755) `static void ua_fieldset(css_style *cs, double font)`
  - `pv_resolve_block_sizes` (function, line 780) `static pv_def_h pv_resolve_block_sizes(css_style *cs, pv_def_h in)`
  - `cached_element_style_ref` (function, line 863) `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,
        ...`
  - `cached_element_style` (function, line 1025) `css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,
                   ...`
  - `inherited_text_color` (function, line 1090) `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,
                    ...`
  - `pv_generates_items` (function, line 1103) `int pv_generates_items(const css_style *cs)`
  - `is_inline_container_style` (function, line 1107) `int is_inline_container_style(const css_style *cs)`
  - `parent_is_author_container` (function, line 1118) `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,
              ...`
  - `settle_current_color` (function, line 1149) `static void settle_current_color(pv_box_def *d, const lxb_dom_node_t *node,
                     ...`
  - `clears_floats` (function, line 1161) `int clears_floats(const css_style *cs)`
  - `gap_clear_of` (function, line 1165) `int gap_clear_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)`
  - `contains_floats` (function, line 1173) `static int contains_floats(const lxb_dom_node_t *node, const css_style *cs,
                     ...`
  - `box_reg_id_ex` (function, line 1198) `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
               ...`
  - `cached_pseudo_style` (function, line 1276) `css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,
                    ...`
  - `subtree_is_oof` (function, line 1296) `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,
                          pv...`
  - `px_or_0` (function, line 1308) `static int px_or_0(int v)`
  - `size` (function, line 1318) `* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */
void apply_css_...`
  - `css_replaced_h_fixed` (function, line 1347) `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,
                         ...`
  - `builder` (function, line 1365) `* unresolvable in this flat builder (no containing width in hand). box-sizing:border-box
 * (the ...`
  - `ancestor` (function, line 1396) `* box of its nearest positioned ancestor (10.1). Fixed (the viewport) and anything else is indefi...`
  - `nearest_ancestor_definite_height` (function, line 1433) `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
       ...`
  - `parse_pct_attr` (function, line 1440) `int parse_pct_attr(const lxb_char_t *s, size_t len)`
  - `css_to_fx_justify` (function, line 1457) `int css_to_fx_justify(css_justify j)`
  - `pv_cached_vars` (function, line 1470) `const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n)`
  - `_POSIX_C_SOURCE` (macro, line 6) `#define _POSIX_C_SOURCE`
- Depends on: `include/flat_tree.h`, `src/page_view_internal.h`

## src/pv_svg_markup.c
- Doc: svm_escaped: while (nc < o->n + n + 1) nc *= 2; char *g = (char *)realloc(o->b, nc); if (g ==...
- Layer: utility
- Language: c
- Symbols:
  - `svm_buf` (struct, line 16)
  - `svm_put` (function, line 22) `static void svm_put(svm_buf *o, const char *s, size_t n)`
  - `svm_puts` (function, line 38) `static void svm_puts(svm_buf *o, const char *s)`
  - `svm_escaped` (function, line 41) `static void svm_escaped(svm_buf *o, const lxb_char_t *s, size_t n, int attr)`
  - `svm_paint` (function, line 62) `static void svm_paint(svm_buf *o, const char *name, int v)`
  - `svm_node` (function, line 74) `static void svm_node(svm_buf *o, const lxb_dom_node_t *n, int root, int depth,
                  ...`
  - `svm_href_id` (function, line 129) `static const lxb_char_t *svm_href_id(lxb_dom_element_t *el, size_t *n)`
  - `svm_next` (function, line 139) `static const lxb_dom_node_t *svm_next(const lxb_dom_node_t *n, const lxb_dom_node_t *root)`
  - `svm_by_id` (function, line 145) `static const lxb_dom_node_t *svm_by_id(const lxb_dom_node_t *root, const lxb_char_t *id, size_t n)`
  - `svm_foreign_defs` (function, line 158) `static void svm_foreign_defs(svm_buf *o, const lxb_dom_node_t *svg, const css_sheet *sheet,
     ...`
  - `pv_svg_markup` (function, line 182) `char *pv_svg_markup(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache,
     ...`
  - `SVM_MAX_DEFS` (macro, line 60) `#define SVM_MAX_DEFS`
- Depends on: `src/page_view_internal.h`

## src/render_doc.c
- Doc: rd_push: Appends one block, taking owned copies of text (required) and href (optional). *...
- Layer: presentation
- Language: c
- Symbols:
  - `utf8_sanitized_dup` (function, line 28) `static char *utf8_sanitized_dup(const char *s)`
  - `rd_push` (function, line 60) `static int rd_push(rd_doc *d, rd_kind kind, int heading_level, int block_break,
                 ...`
  - `rd_copy_font` (function, line 225) `static int rd_copy_font(rd_block *lb, const pv_run *r)`
  - `copy_structure` (function, line 241) `static void copy_structure(rd_block *lb, const pv_run *r)`
  - `rd_push_input` (function, line 296) `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)`
  - `resolve_image_decision` (function, line 334) `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,
        ...`
  - `too` (function, line 372) `* that would not fit is cleared too (never truncated-and-fetched). */
static void gate_box_image_...`
  - `ua_box_keep` (function, line 390) `static void ua_box_keep(pv_input_type type, const pv_view *view, size_t i, int *map, pv_box_def *...`
  - `ua_controls` (function, line 399) `static int ua_controls(rd_doc *d, const pv_view *view)`
  - `rd_build` (function, line 473) `rd_status rd_build(const pv_view *view, rdp_caps caps,
                   const char *top_level_u...`
  - `rd_free` (function, line 867) `void rd_free(rd_doc *d)`
  - `rd_image_url` (function, line 885) `const char *rd_image_url(const rd_doc *d, const char *url)`
  - `rd_canvas_find` (function, line 889) `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)`
  - `rd_link_of` (function, line 894) `const char *rd_link_of(const rd_doc *d, dom_node_id node)`
  - `rd_link_blank` (function, line 898) `int rd_link_blank(const rd_doc *d, const char *href)`
  - `rd_count` (function, line 902) `size_t rd_count(const rd_doc *d)`
  - `rd_at` (function, line 906) `const rd_block *rd_at(const rd_doc *d, size_t i)`
  - `rd_box_count` (function, line 911) `size_t rd_box_count(const rd_doc *d)`
  - `rd_box_at` (function, line 915) `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)`
  - `rd_cont_count` (function, line 920) `size_t rd_cont_count(const rd_doc *d)`
  - `rd_cont_at` (function, line 924) `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)`
  - `rd_kind_name` (function, line 929) `const char *rd_kind_name(rd_kind k)`
  - `rd_block_heading_level` (function, line 943) `int rd_block_heading_level(const rd_block *b)`
  - `rd_block_tag` (function, line 954) `const char *rd_block_tag(const rd_block *b)`
  - `rd_input_label` (function, line 984) `const char *rd_input_label(int input_type)`
  - `rd_input_invisible` (function, line 1004) `int rd_input_invisible(int input_type)`
  - `rd_image_label` (function, line 1008) `const char *rd_image_label(rdp_img_decision d)`
  - `rd_image_fail_label` (function, line 1019) `const char *rd_image_fail_label(img_fail_reason reason)`
  - `place` (function, line 324) `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...`
  - `unset` (function, line 827) `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...`
  - `UA_BOX` (macro, line 438) `#define UA_BOX(id)`
- Depends on: `include/box_style.h`, `include/css.h`, `include/data_url.h`, `include/render_doc.h`, `include/url.h`, `include/util.h`

## src/render_policy.c
- Layer: presentation
- Language: c
- Symbols:
  - `rdp_caps_safe` (function, line 17) `rdp_caps rdp_caps_safe(void)`
  - `rdp_is_tracking_pixel` (function, line 22) `int rdp_is_tracking_pixel(int w, int h)`
  - `rdp_image_decision` (function, line 28) `rdp_img_decision rdp_image_decision(rdp_caps caps,
                                    const char...`
  - `rdp_img_reason` (function, line 60) `const char *rdp_img_reason(rdp_img_decision d)`
  - `rdp_images_warning` (function, line 71) `const char *rdp_images_warning(void)`
- Depends on: `include/data_url.h`, `include/render_policy.h`, `include/request_policy.h`

## src/renderer.c
- Layer: presentation
- Language: c
- Symbols:
  - `child_render` (function, line 25) `static void child_render(int wfd, const char *html, size_t len)`
  - `read_field` (function, line 53) `static int read_field(int fd, char **out, size_t *out_len)`
  - `rd_render_html` (function, line 70) `rd_status rd_render_html(const char *html, size_t len, rd_result *out)`
  - `rd_result_free` (function, line 120) `void rd_result_free(rd_result *out)`
  - `write_full` (function, line 40) `&& write_full(wfd, &tl, sizeof tl) == 0 && (tl == 0 || write_full(wfd, title, tl) == 0) && write_full(wfd, &xl...`
  - `_POSIX_C_SOURCE` (macro, line 7) `#define _POSIX_C_SOURCE`
- Depends on: `include/html_parse.h`, `include/os_sandbox.h`, `include/renderer.h`, `include/util.h`


Next: [KB_src_p15.md](KB_src_p15.md)
