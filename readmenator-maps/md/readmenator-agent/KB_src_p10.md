# Subsystem: src (page 10 of 13)
Previous: [KB_src_p9.md](KB_src_p9.md)

## src/prefs.c
- Doc: url_valid: A representable URL: 1..PREFS_MAX_URL-1 bytes, no control bytes, no DEL. * Space is...
- Layer: utility
- Language: c
- Symbols:
  - `sbuf` (struct, line 380)
  - `url_valid` (function, line 26) `static int url_valid(const char *url)`
  - `title_clean` (function, line 39) `static char *title_clean(const char *src)`
  - `prefs_init` (function, line 66) `void prefs_init(prefs_state *p)`
  - `prefs_free` (function, line 74) `void prefs_free(prefs_state *p)`
  - `bookmark_push` (function, line 91) `static prefs_status bookmark_push(prefs_state *p, const char *url, const char *title)`
  - `history_push_back` (function, line 109) `static prefs_status history_push_back(prefs_state *p, const char *url)`
  - `prefs_bookmark_index` (function, line 125) `int prefs_bookmark_index(const prefs_state *p, const char *url)`
  - `prefs_bookmark_toggle` (function, line 132) `prefs_status prefs_bookmark_toggle(prefs_state *p, const char *url,
                             ...`
  - `prefs_history_add` (function, line 152) `prefs_status prefs_history_add(prefs_state *p, const char *url)`
  - `prefs_format` (function, line 183) `prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len)`
  - `apply_kv` (function, line 231) `static void apply_kv(prefs_state *out, const char *key, long val)`
  - `prefs_parse` (function, line 247) `prefs_status prefs_parse(const char *text, size_t len, prefs_state *out)`
  - `ci_eq` (function, line 313) `static int ci_eq(char a, char b)`
  - `ci_starts` (function, line 319) `static int ci_starts(const char *s, const char *q)`
  - `ci_contains` (function, line 327) `static int ci_contains(const char *s, const char *q)`
  - `url_prefix_match` (function, line 336) `static int url_prefix_match(const char *url, const char *q)`
  - `sugg_push` (function, line 348) `static void sugg_push(char *out, size_t row_len, int max_rows, int *n,
                      cons...`
  - `prefs_suggest` (function, line 357) `int prefs_suggest(const prefs_state *p, const char *query,
                  char *out, size_t ro...`
  - `sb_put` (function, line 382) `static void sb_put(sbuf *b, const char *s, size_t n)`
  - `sb_str` (function, line 397) `static void sb_str(sbuf *b, const char *s)`
  - `sb_esc` (function, line 400) `static void sb_esc(sbuf *b, const char *s)`
  - `sb_link_item` (function, line 413) `static void sb_link_item(sbuf *b, const char *url, const char *label)`
  - `prefs_bookmarks_page` (function, line 421) `prefs_status prefs_bookmarks_page(const prefs_state *p, char **out, size_t *out_len)`
  - `_POSIX_C_SOURCE` (macro, line 11) `#define _POSIX_C_SOURCE`
  - `PREFS_MAGIC` (macro, line 20) `#define PREFS_MAGIC`
- Depends on: `include/prefs.h`, `include/zoom.h`

## src/pres_hints.c
- Doc: pres_hints (ph_) -- see include/pres_hints.h and spec/pres_hints.md.
- Layer: utility
- Language: c
- Symbols:
  - `ph_is_space` (function, line 10) `static int ph_is_space(char c)`
  - `ph_parse_dimension` (function, line 14) `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille)`
  - `ph_ci_eq` (function, line 42) `static int ph_ci_eq(const char *s, size_t len, const char *word)`
  - `ph_align` (function, line 53) `static css_align ph_align(ph_attr_fn get, void *ctx)`
  - `ph_width` (function, line 64) `static void ph_width(ph_attr_fn get, void *ctx, css_style *cs)`
  - `ph_is_heading` (function, line 76) `static int ph_is_heading(const char *tag)`
  - `ph_bgcolor` (function, line 81) `static void ph_bgcolor(ph_attr_fn get, void *ctx, css_style *cs)`
  - `ph_apply` (function, line 93) `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs)`
  - `ph_parse_nonneg` (function, line 140) `int ph_parse_nonneg(const char *s, size_t len, int *out)`
  - `ph_table_cellpadding` (function, line 156) `int ph_table_cellpadding(ph_attr_fn get, void *ctx)`
  - `ph_cell_padding` (function, line 164) `void ph_cell_padding(int cellpad, css_style *cs)`
  - `PH_PER_MILLE_MAX` (macro, line 8) `#define PH_PER_MILLE_MAX`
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
  - `pv_text_ext_merge` (function, line 338) `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs)`
  - `css_has_hbox` (function, line 410) `int css_has_hbox(const css_style *cs)`
  - `pv_mauto_of` (function, line 424) `int pv_mauto_of(const css_style *cs)`
  - `css_hbox_resolve` (function, line 431) `void css_hbox_resolve(const css_style *cs, pv_box_info *out)`
  - `css_has_position` (function, line 484) `static int css_has_position(const css_style *cs)`
  - `border_side_cleared` (function, line 491) `static int border_side_cleared(int width, int style)`
  - `pv_control_frame_cleared` (function, line 497) `int pv_control_frame_cleared(const css_style *cs)`
  - `ua_field_background` (function, line 509) `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color)`
  - `css_has_boxdeco` (function, line 516) `int css_has_boxdeco(const css_style *cs)`
  - `cont_def_reset` (function, line 648) `static void cont_def_reset(pv_cont_def *d)`
  - `cont_reg_init` (function, line 668) `int cont_reg_init(pv_container_reg *reg, size_t cap)`
  - `cont_reg_free` (function, line 681) `void cont_reg_free(pv_container_reg *reg)`
  - `container_id` (function, line 687) `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node)`
  - `annotate_flow_run` (function, line 775) `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items,
                 ...`
  - `after_pending_emit` (function, line 804) `pv_status after_pending_emit(pv_view *v, pv_container_reg *reg, pv_item_track *items,
           ...`
  - `trying` (function, line 831) `* a real page passes without trying (slashdot's front page saturates it), and past
 * it box_reg_...`
  - `box_reg_free` (function, line 860) `void box_reg_free(pv_box_reg *r)`
  - `boxdef_from_style` (function, line 869) `static void boxdef_from_style(pv_box_def *d, const css_style *cs)`
  - `box_reg_id` (function, line 1122) `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
                  ...`
  - `pseudo_box_reg` (function, line 1151) `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,
                          ...`
  - `pseudo_generates_box` (function, line 1172) `int pseudo_generates_box(const css_style *ps)`
  - `content` (function, line 218) `* a <noscript> ancestor also suppresses content (the script would run, so the * fallback is hidden);`
  - `it` (function, line 298) `* it (they inherit in CSS). list_style drives the <li> marker (structural);`
  - `here` (function, line 973) `* always 0 here (the engine sizes boxes by their content). An intrinsic * keyword on the block axis (CSS Sizing 3...`
  - `glyphs` (function, line 1024) `* glyphs (the runs carry it as their fill source);`
  - `_POSIX_C_SOURCE` (macro, line 6) `#define _POSIX_C_SOURCE`
- Depends on: `src/page_view_internal.h`

## src/pv_inline.c
- Doc: is_bold_tag: Tags the user-agent sheet renders bold.
- Layer: utility
- Language: c
- Symbols:
  - `is_bold_tag` (function, line 20) `static int is_bold_tag(lxb_tag_id_t t)`
  - `is_italic_tag` (function, line 25) `static int is_italic_tag(lxb_tag_id_t t)`
  - `is_mono_tag` (function, line 31) `static int is_mono_tag(lxb_tag_id_t t)`
  - `mono_generic_size` (function, line 38) `void mono_generic_size(const pv_text_ext *ext, int *font_scale)`
  - `is_inline_level_style` (function, line 47) `static int is_inline_level_style(lxb_tag_id_t t, const css_style *cs)`
  - `in_mixed_line` (function, line 55) `static int in_mixed_line(const lxb_dom_node_t *p, const css_sheet *sheet,
                       ...`
  - `is_float_container_style` (function, line 76) `static int is_float_container_style(const css_style *cs)`
  - `row_lone_float_side` (function, line 84) `static int row_lone_float_side(const lxb_dom_node_t *p, const css_sheet *sheet,
                 ...`
  - `children_all_inline_block` (function, line 103) `static int children_all_inline_block(const lxb_dom_node_t *p, const css_sheet *sheet,
           ...`
  - `it` (function, line 131) `* without it (minified markup) keeps the row gapless -- the mixed case is a known limit. */
stati...`
  - `col_has_free_space` (function, line 156) `static int col_has_free_space(const css_style *cs)`
  - `flex_column_flows_as_block` (function, line 161) `static int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs,
            ...`
  - `flex_column_flows_as_block_uncached` (function, line 170) `static int flex_column_flows_as_block_uncached(const lxb_dom_node_t *el, const css_style *cs,
   ...`
  - `fold_column_gap` (function, line 238) `static void fold_column_gap(const lxb_dom_node_t *el, css_style *cs,
                            ...`
  - `column_gap_candidate` (function, line 263) `static int column_gap_candidate(const lxb_dom_node_t *el, const css_sheet *sheet,
               ...`
  - `is_layout_container` (function, line 273) `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs,
                          ...`
  - `css_has_hmargin` (function, line 305) `static int css_has_hmargin(const css_style *cs)`
  - `stops_decoration` (function, line 316) `static int stops_decoration(const lxb_dom_node_t *p, const css_style *cs,
                       ...`
  - `item_sizes_itself` (function, line 350) `static int item_sizes_itself(const lxb_dom_node_t *el, const css_style *cs,
                     ...`
  - `li_is_list_item` (function, line 366) `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet,
                           ...`
  - `pv_element_has_before` (function, line 443) `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,
                            ...`
  - `subtree_has_own_text` (function, line 462) `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                   ...`
  - `is_plain_wrapper` (function, line 484) `static int is_plain_wrapper(const lxb_dom_node_t *c, const css_style *cs)`
  - `element_is_content_leaf_d` (function, line 496) `static int element_is_content_leaf_d(const lxb_dom_node_t *n, const css_sheet *sheet,
           ...`
  - `media_has_source` (function, line 522) `int media_has_source(const lxb_dom_node_t *n)`
  - `element_is_content_leaf` (function, line 536) `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet,
                    ...`
  - `resolve_context` (function, line 541) `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                       ...`
  - `opens` (function, line 900) `* painter applies it when the box opens (band/shared context) — seeding
             * it onto ru...`
  - `css_inline_boxdeco` (function, line 957) `css_inline_boxdeco(cs) &&
                           !is_layout_item(p, sheet, style_cache))`
  - `margins` (function, line 996) `* margins (boxdef_from_style) and the painter applies them when
                         * it ope...`
  - `container` (function, line 1128) `* membership in this container (and none in any container further out,
                 * since i...`
  - `walk` (function, line 1251) `* far on this walk (they are all inside this element). */

                        /* The innermo...`
  - `float` (function, line 1397) `* genuinely nested float (oid != id) takes the deferred-column path. */
    if (cont->float_oid =...`
  - `collapse_ws` (function, line 1433) `char *collapse_ws(const char *s, size_t n)`
  - `pv_frame_marked` (function, line 1454) `int pv_frame_marked(const lxb_dom_node_t *n)`
  - `parse_dim` (function, line 1463) `int parse_dim(const lxb_char_t *s, size_t len)`
  - `outermost` (function, line 841) `* nearest IS the outermost (single-level float, old path). */ cont->float_oid = container_id(float_reg, p);`
  - `_POSIX_C_SOURCE` (macro, line 6) `#define _POSIX_C_SOURCE`
- Depends on: `src/page_view_internal.h`

## src/pv_live.c
- Layer: utility
- Language: c
- Symbols:
  - `pv_build_live` (function, line 10) `pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader,
                     ...`
  - `px` (function, line 638) `* the viewBox extent for intrinsic px (slashdot social-icon balloon). */
                if (iw <...`
  - `engine` (function, line 1698) `* layout engine (contiguous item gather) drops every cell onto its own row and
         * a 2-col...`
  - `url` (function, line 35) `* fetches and drops url()/@-rules). A NULL sheet is treated as empty by the css * module, so OOM here degrades to...`
  - `inside` (function, line 126) `* page inside (the top one collapses with the first child's margin), so a * margin-only body stays box-less. */...`
  - `control` (function, line 449) `* caret_color tints the caret of the focused control (2026-07-10). */ pv_set_text_ext(v, &ctl_ext);`
  - `band` (function, line 699) `* run: without its float annotation it cut the band (the icon row of a * `float:right` social list became one float...`
  - `height` (function, line 727) `* times its height (jkanime's donghuas/ovas panes). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
  - `it` (function, line 768) `* pipeline never fetches it (render_doc/the painter look the frame up). */ int fr = snprintf(frame_src, sizeof...`
  - `downstream` (function, line 800) `* downstream (rp_evaluate rejects it). A bare <img> * with nothing to show keeps the old skip. */ const css_style...`
  - `block_id` (function, line 907) `* box block_id (spec/float.md §7d, slashdot rail): without an * anchor the layout layer cannot position it and it...`
  - `URL` (function, line 1048) `* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
  - `content` (function, line 1117) `* gate is the SAME as for elements with content (is_block_like + * css_has_boxdeco): whether a box exists is decided...`
  - `block` (function, line 1334) `* block (Gecko): it never resolves as its own block here. */ int opens_line = block != n && (pending_break || block...`
  - `flow` (function, line 1567) `* it is removed from flow (CSS 2.1 9.7), so neither a block change nor * a pending break may flush the band through...`
  - `line` (function, line 1707) `* to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);`
  - `_POSIX_C_SOURCE` (macro, line 5) `#define _POSIX_C_SOURCE`
- Depends on: `src/page_view_internal.h`

## src/pv_media.c
- Doc: srcset_slot_width: Parses a sizes attribute ("(max-width: 600px) 100vw, 50vw") and returns the...
- Layer: utility
- Language: c
- Symbols:
  - `present` (function, line 15) `* when no width descriptors are present (density-only or bare URLs). */
void srcset_best_url(cons...`
  - `srcset_slot_width` (function, line 110) `int srcset_slot_width(const lxb_char_t *sizes, size_t slen,
                              int vie...`
  - `dimensions` (function, line 156) `* viewport dimensions (data: inline detection, <picture> <source> scanning). */
void srcset_first...`
  - `find_body` (function, line 188) `lxb_dom_node_t *find_body(lxb_dom_node_t *root)`
  - `find_root_els` (function, line 195) `pv_root_els find_root_els(lxb_dom_node_t *root)`
  - `root_style_dup` (function, line 208) `char *root_style_dup(const pv_root_els *roots)`
  - `attributes` (function, line 224) `* carries those attributes (spec/css.md, "Root matcher"). */
int root_els_match(void *ctx, const ...`
  - `string` (function, line 235) `* Returns a heap string (caller frees) or NULL when neither carries a class —
 * NULL simply mean...`
  - `acquire_page_sheet` (function, line 271) `shc_sheet *acquire_page_sheet(lxb_dom_node_t *root, const char *extern_css,
                     ...`
  - `forms_free` (function, line 310) `void forms_free(form_table *ft)`
  - `ascii_ieq` (function, line 317) `static int ascii_ieq(const char *s, const char *lit)`
  - `attr_dup` (function, line 329) `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen)`
  - `forms_add` (function, line 338) `int forms_add(form_table *ft, const lxb_dom_node_t *node)`
  - `form_for` (function, line 358) `int form_for(const form_table *ft, const lxb_dom_node_t *n,
                    const lxb_dom_nod...`
  - `under_unrendered` (function, line 374) `static int under_unrendered(const lxb_dom_node_t *n, const lxb_dom_node_t *el)`
  - `collect_text` (function, line 387) `char *collect_text(const lxb_dom_node_t *el)`
  - `classify_input` (function, line 411) `pv_input_type classify_input(const char *type)`
  - `_POSIX_C_SOURCE` (macro, line 6) `#define _POSIX_C_SOURCE`
- Depends on: `src/page_view_internal.h`

## src/pv_style.c
- Doc: pseudo_inline_box: A plain inline ::before WITH TEXT whose margin/padding/border moves that text...
- Layer: utility
- Language: c
- Symbols:
  - `pseudo_is_oof` (function, line 11) `int pseudo_is_oof(const css_style *ps)`
  - `pseudo_inline_box` (function, line 19) `int pseudo_inline_box(const css_style *ps)`
  - `pseudo_is_block` (function, line 36) `int pseudo_is_block(const css_style *ps)`
  - `pseudo_key` (function, line 42) `const void *pseudo_key(const lxb_dom_node_t *el, int which)`
  - `pv_ptr_hash` (function, line 46) `static size_t pv_ptr_hash(const void *p)`
  - `pv_cache_reindex` (function, line 54) `static void pv_cache_reindex(pv_style_cache *c)`
  - `pv_style_cache_init` (function, line 64) `int pv_style_cache_init(pv_style_cache *c)`
  - `pv_style_cache_free` (function, line 86) `void pv_style_cache_free(pv_style_cache *c)`
  - `pv_style_cache_reserve` (function, line 107) `void pv_style_cache_reserve(pv_style_cache *c, size_t n)`
  - `pv_cache_find` (function, line 132) `static long pv_cache_find(const pv_style_cache *cache, const lxb_dom_node_t *node)`
  - `pv_cached_font_px` (function, line 147) `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node)`
  - `pv_cache_put` (function, line 152) `static void pv_cache_put(pv_style_cache *cache, const lxb_dom_node_t *node,
                     ...`
  - `pv_var_push` (function, line 202) `static const cvr_chain *pv_var_push(pv_style_cache *cache, cvr_table *own,
                      ...`
  - `pv_cq_push` (function, line 225) `static const cmq_container *pv_cq_push(pv_style_cache *cache, const lxb_dom_node_t *node,
       ...`
  - `pv_parent_element` (function, line 264) `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el)`
  - `pv_hint_attr` (function, line 271) `static const char *pv_hint_attr(void *ctx, const char *name, size_t *len)`
  - `pv_cell_table` (function, line 292) `static lxb_dom_element_t *pv_cell_table(lxb_dom_element_t *el)`
  - `pv_apply_pres_hints` (function, line 308) `static void pv_apply_pres_hints(lxb_dom_element_t *el, css_style *cs)`
  - `pv_resolve_block_sizes` (function, line 380) `static pv_def_h pv_resolve_block_sizes(css_style *cs, pv_def_h in)`
  - `cached_element_style_ref` (function, line 454) `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,
        ...`
  - `cached_element_style` (function, line 556) `css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,
                   ...`
  - `inherited_text_color` (function, line 621) `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,
                    ...`
  - `is_inline_container_style` (function, line 634) `int is_inline_container_style(const css_style *cs)`
  - `css_width_declared` (function, line 642) `static int css_width_declared(const css_style *cs)`
  - `parent_is_author_container` (function, line 649) `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,
              ...`
  - `settle_current_color` (function, line 680) `static void settle_current_color(pv_box_def *d, const lxb_dom_node_t *node,
                     ...`
  - `box_reg_id_ex` (function, line 692) `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
               ...`
  - `cached_pseudo_style` (function, line 768) `css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,
                    ...`
  - `subtree_is_oof` (function, line 786) `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,
                          pv...`
  - `size` (function, line 806) `* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */
void apply_css_...`
  - `css_replaced_h_fixed` (function, line 828) `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,
                         ...`
  - `builder` (function, line 846) `* unresolvable in this flat builder (no containing width in hand). box-sizing:border-box
 * (the ...`
  - `css_to_fx_justify` (function, line 875) `int css_to_fx_justify(css_justify j)`
  - `none` (function, line 697) `* inherited when it declares none (every hamburger bar and divider drawn as * a coloured empty box). A box cannot...`
  - `_POSIX_C_SOURCE` (macro, line 6) `#define _POSIX_C_SOURCE`
- Depends on: `src/page_view_internal.h`

## src/pv_svg_markup.c
- Doc: svm_escaped: while (nc < o->n + n + 1) nc *= 2; char *g = (char *)realloc(o->b, nc); if (g ==...
- Layer: utility
- Language: c
- Symbols:
  - `svm_buf` (struct, line 16)
  - `svm_put` (function, line 22) `static void svm_put(svm_buf *o, const char *s, size_t n)`
  - `svm_puts` (function, line 38) `static void svm_puts(svm_buf *o, const char *s)`
  - `svm_escaped` (function, line 41) `static void svm_escaped(svm_buf *o, const lxb_char_t *s, size_t n, int attr)`
  - `svm_paint` (function, line 60) `static void svm_paint(svm_buf *o, const char *name, int v)`
  - `svm_node` (function, line 69) `static void svm_node(svm_buf *o, const lxb_dom_node_t *n, int root, int depth,
                  ...`
  - `pv_svg_markup` (function, line 117) `char *pv_svg_markup(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache,
     ...`
- Depends on: `src/page_view_internal.h`

## src/render_doc.c
- Doc: rd_push: Appends one block, taking owned copies of text (required) and href (optional). *...
- Layer: presentation
- Language: c
- Symbols:
  - `utf8_sanitized_dup` (function, line 28) `static char *utf8_sanitized_dup(const char *s)`
  - `rd_push` (function, line 60) `static int rd_push(rd_doc *d, rd_kind kind, int heading_level, int block_break,
                 ...`
  - `rd_copy_font` (function, line 215) `static int rd_copy_font(rd_block *lb, const pv_run *r)`
  - `rd_push_input` (function, line 227) `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)`
  - `resolve_image_decision` (function, line 265) `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,
        ...`
  - `too` (function, line 299) `* that would not fit is cleared too (never truncated-and-fetched). */
static void gate_box_image_...`
  - `rd_build` (function, line 311) `rd_status rd_build(const pv_view *view, rdp_caps caps,
                   const char *top_level_u...`
  - `rd_free` (function, line 776) `void rd_free(rd_doc *d)`
  - `rd_canvas_find` (function, line 794) `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)`
  - `rd_count` (function, line 799) `size_t rd_count(const rd_doc *d)`
  - `rd_at` (function, line 803) `const rd_block *rd_at(const rd_doc *d, size_t i)`
  - `rd_box_count` (function, line 808) `size_t rd_box_count(const rd_doc *d)`
  - `rd_box_at` (function, line 812) `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)`
  - `rd_cont_count` (function, line 817) `size_t rd_cont_count(const rd_doc *d)`
  - `rd_cont_at` (function, line 821) `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)`
  - `rd_kind_name` (function, line 826) `const char *rd_kind_name(rd_kind k)`
  - `rd_block_heading_level` (function, line 840) `int rd_block_heading_level(const rd_block *b)`
  - `rd_block_tag` (function, line 851) `const char *rd_block_tag(const rd_block *b)`
  - `rd_input_label` (function, line 882) `const char *rd_input_label(int input_type)`
  - `rd_input_invisible` (function, line 902) `int rd_input_invisible(int input_type)`
  - `rd_image_label` (function, line 906) `const char *rd_image_label(rdp_img_decision d)`
  - `rd_image_fail_label` (function, line 917) `const char *rd_image_fail_label(img_fail_reason reason)`
  - `place` (function, line 255) `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...`
  - `unset` (function, line 738) `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...`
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

## src/req_meta.c
- Doc: req_meta -- see include/req_meta.h and spec/req_meta.md.
- Layer: utility
- Language: c
- Symbols:
  - `dest_row` (struct, line 14)
  - `rqm_accept` (function, line 36) `const char *rqm_accept(rqm_dest d)`
  - `rqm_dest_token` (function, line 37) `const char *rqm_dest_token(rqm_dest d)`
  - `rqm_mode` (function, line 38) `const char *rqm_mode(rqm_dest d)`
  - `rqm_priority` (function, line 39) `const char *rqm_priority(rqm_dest d)`
  - `rqm_dest_line` (function, line 40) `const char *rqm_dest_line(rqm_dest d)`
  - `rqm_is_navigation` (function, line 41) `int rqm_is_navigation(rqm_dest d)`
  - `authority_of` (function, line 44) `static int authority_of(const char *url, const char **scheme, const char **a, const char **b)`
  - `rqm_origin_of` (function, line 61) `int rqm_origin_of(const char *url, char *out, size_t cap)`
  - `rqm_site_of` (function, line 86) `rqm_site rqm_site_of(const char *initiator, const char *target)`
  - `rqm_site_token` (function, line 97) `const char *rqm_site_token(rqm_site s)`
  - `origin_is_overlay` (function, line 108) `static int origin_is_overlay(const char *origin)`
  - `rqm_referer` (function, line 116) `int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap)`
  - `rqm_origin` (function, line 145) `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method,
       ...`
  - `rqm_take_dest` (function, line 165) `const char *rqm_take_dest(const char *block, rqm_dest *d)`
  - `rqm_set_ask` (function, line 179) `rqm_ask rqm_set_ask(rqm_ask a)`
  - `rqm_get_ask` (function, line 180) `rqm_ask rqm_get_ask(void)`
  - `ACCEPT_DOC` (macro, line 9) `#define ACCEPT_DOC`
  - `ACCEPT_IMAGE` (macro, line 10) `#define ACCEPT_IMAGE`
  - `ACCEPT_FONT` (macro, line 11) `#define ACCEPT_FONT`
  - `ACCEPT_MEDIA` (macro, line 12) `#define ACCEPT_MEDIA`
- Depends on: `include/req_meta.h`, `include/request_policy.h`

## src/request_policy.c
- Doc: public_suffix_labels: Number of labels of the public suffix (eTLD) of a lowercased host...
- Layer: business_logic
- Language: c
- Symbols:
  - `lower` (function, line 22) `static char lower(char c)`
  - `ci_starts_with` (function, line 26) `static int ci_starts_with(const char *s, const char *prefix)`
  - `psl_cmp` (function, line 36) `static int psl_cmp(const void *key, const void *elem)`
  - `psl_in` (function, line 40) `static int psl_in(const char *const *arr, size_t n, const char *key)`
  - `public_suffix_labels` (function, line 48) `static size_t public_suffix_labels(const char *host, const size_t *off, size_t n)`
  - `rp_host_of` (function, line 76) `int rp_host_of(const char *url, char *out, size_t out_size)`
  - `rp_site_of` (function, line 102) `int rp_site_of(const char *host, char *out, size_t out_size)`
  - `rp_same_site` (function, line 134) `int rp_same_site(const char *top_level_url, const char *request_url)`
  - `rp_evaluate` (function, line 143) `rp_decision rp_evaluate(const char *top_level_url, const char *request_url)`
  - `hdr_lower` (function, line 162) `static int hdr_lower(int c)`
  - `hdr_name_ieq` (function, line 164) `static int hdr_name_ieq(const char *a, size_t alen, const char *lit)`
  - `hdr_name_has_prefix` (function, line 171) `static int hdr_name_has_prefix(const char *a, size_t alen, const char *lit)`
  - `hdr_token_char` (function, line 178) `static int hdr_token_char(unsigned char c)`
  - `hdr_forbidden` (function, line 184) `static int hdr_forbidden(const char *n, size_t len)`
  - `rp_sanitize_request_headers` (function, line 197) `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap)`
  - `RP_MAX_HOST` (macro, line 17) `#define RP_MAX_HOST`
  - `RP_MAX_LABELS` (macro, line 18) `#define RP_MAX_LABELS`
- Depends on: `include/psl_data.h`, `include/request_policy.h`

## src/scroll_req.c
- Doc: element_scroll: The element's scroll for one block alignment inside the optimal viewing region *...
- Layer: utility
- Language: c
- Symbols:
  - `clamp_coord` (function, line 10) `static int32_t clamp_coord(double v)`
  - `clamp_count` (function, line 17) `static int32_t clamp_count(size_t n)`
  - `srq_encode` (function, line 21) `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N])`
  - `coord_ok` (function, line 33) `static int coord_ok(int32_t v)`
  - `srq_decode` (function, line 37) `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out)`
  - `element_scroll` (function, line 60) `static double element_scroll(int block, double cur, double h, double pt, double pb,
             ...`
  - `srq_target` (function, line 80) `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom,
            ...`
  - `srq_smooth` (function, line 110) `int srq_smooth(const srq_req *r, int root_smooth)`
- Depends on: `include/scroll_req.h`


Next: [KB_src_p11.md](KB_src_p11.md)
