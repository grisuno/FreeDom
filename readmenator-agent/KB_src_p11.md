# Subsystem: src (page 11 of 14)
Previous: [KB_src_p10.md](KB_src_p10.md)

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
  - `flex_column_flows_as_block` (function, line 197) `static int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs,
            ...`
  - `flex_column_flows_as_block_uncached` (function, line 206) `static int flex_column_flows_as_block_uncached(const lxb_dom_node_t *el, const css_style *cs,
   ...`
  - `fold_column_gap` (function, line 274) `static void fold_column_gap(const lxb_dom_node_t *el, css_style *cs,
                            ...`
  - `column_gap_candidate` (function, line 299) `static int column_gap_candidate(const lxb_dom_node_t *el, const css_sheet *sheet,
               ...`
  - `is_layout_container` (function, line 309) `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs,
                          ...`
  - `css_has_hmargin` (function, line 341) `static int css_has_hmargin(const css_style *cs)`
  - `stops_decoration` (function, line 352) `static int stops_decoration(const lxb_dom_node_t *p, const css_style *cs,
                       ...`
  - `item_sizes_itself` (function, line 388) `static int item_sizes_itself(const lxb_dom_node_t *el, const css_style *cs,
                     ...`
  - `li_is_list_item` (function, line 404) `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet,
                           ...`
  - `pv_element_has_before` (function, line 481) `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,
                            ...`
  - `subtree_has_own_text` (function, line 500) `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                   ...`
  - `is_plain_wrapper` (function, line 522) `static int is_plain_wrapper(const lxb_dom_node_t *c, const css_style *cs)`
  - `element_is_content_leaf_d` (function, line 534) `static int element_is_content_leaf_d(const lxb_dom_node_t *n, const css_sheet *sheet,
           ...`
  - `media_has_source` (function, line 560) `int media_has_source(const lxb_dom_node_t *n)`
  - `element_is_content_leaf` (function, line 574) `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet,
                    ...`
  - `resolve_context` (function, line 579) `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                       ...`
  - `opens` (function, line 961) `* painter applies it when the box opens (band/shared context) — seeding
             * it onto ru...`
  - `css_inline_boxdeco` (function, line 1018) `css_inline_boxdeco(cs) &&
                           !is_layout_item(p, sheet, style_cache))`
  - `margins` (function, line 1057) `* margins (boxdef_from_style) and the painter applies them when
                         * it ope...`
  - `container` (function, line 1192) `* membership in this container (and none in any container further out,
                 * since i...`
  - `walk` (function, line 1315) `* far on this walk (they are all inside this element). */

                        /* The innermo...`
  - `float` (function, line 1461) `* genuinely nested float (oid != id) takes the deferred-column path. */
    if (cont->float_oid =...`
  - `collapse_ws` (function, line 1505) `char *collapse_ws(const char *s, size_t n)`
  - `pv_frame_marked` (function, line 1526) `int pv_frame_marked(const lxb_dom_node_t *n)`
  - `parse_dim` (function, line 1535) `int parse_dim(const lxb_char_t *s, size_t len)`
  - `node_tag` (function, line 744) `&& node_tag(p) != LXB_TAG_TD && node_tag(p) != LXB_TAG_TH && is_inline_level_style(t, cs);`
  - `outermost` (function, line 902) `* nearest IS the outermost (single-level float, old path). */ cont->float_oid = container_id(float_reg, p);`
  - `_POSIX_C_SOURCE` (macro, line 6) `#define _POSIX_C_SOURCE`
- Depends on: `src/page_view_internal.h`

## src/pv_live.c
- Layer: utility
- Language: c
- Symbols:
  - `pv_build_live` (function, line 10) `pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader,
                     ...`
  - `px` (function, line 639) `* the viewBox extent for intrinsic px (slashdot social-icon balloon). */
                if (iw <...`
  - `engine` (function, line 1700) `* layout engine (contiguous item gather) drops every cell onto its own row and
         * a 2-col...`
  - `url` (function, line 35) `* fetches and drops url()/@-rules). A NULL sheet is treated as empty by the css * module, so OOM here degrades to...`
  - `inside` (function, line 126) `* page inside (the top one collapses with the first child's margin), so a * margin-only body stays box-less. */...`
  - `control` (function, line 446) `* caret_color tints the caret of the focused control (2026-07-10). */ pv_set_text_ext(v, &ctl_ext);`
  - `height` (function, line 724) `* times its height (jkanime's donghuas/ovas panes). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
  - `it` (function, line 765) `* pipeline never fetches it (render_doc/the painter look the frame up). */ int fr = snprintf(frame_src, sizeof...`
  - `downstream` (function, line 797) `* downstream (rp_evaluate rejects it). A bare <img> * with nothing to show keeps the old skip. */ const css_style...`
  - `block_id` (function, line 909) `* box block_id (spec/float.md §7d, slashdot rail): without an * anchor the layout layer cannot position it and it...`
  - `URL` (function, line 1051) `* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
  - `content` (function, line 1120) `* gate is the SAME as for elements with content (is_block_like + * css_has_boxdeco): whether a box exists is decided...`
  - `block` (function, line 1347) `* block (Gecko): it never resolves as its own block here. */ int opens_line = block != n && (pending_break || block...`
  - `would` (function, line 1522) `* one its text would (bg), like the element's own text. */ pv_set_bgcolor(v, bg);`
  - `flow` (function, line 1569) `* it is removed from flow (CSS 2.1 9.7), so neither a block change nor * a pending break may flush the band through...`
  - `line` (function, line 1709) `* to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);`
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
- Doc: pseudo_inline_box: A plain inline ::before/::after WITH TEXT that paints a background of its own...
- Layer: utility
- Language: c
- Symbols:
  - `pseudo_is_oof` (function, line 11) `int pseudo_is_oof(const css_style *ps)`
  - `pseudo_inline_box` (function, line 20) `int pseudo_inline_box(const css_style *ps)`
  - `pseudo_is_block` (function, line 38) `int pseudo_is_block(const css_style *ps)`
  - `pseudo_key` (function, line 44) `const void *pseudo_key(const lxb_dom_node_t *el, int which)`
  - `pv_ptr_hash` (function, line 48) `static size_t pv_ptr_hash(const void *p)`
  - `pv_cache_reindex` (function, line 56) `static void pv_cache_reindex(pv_style_cache *c)`
  - `pv_style_cache_init` (function, line 66) `int pv_style_cache_init(pv_style_cache *c)`
  - `pv_style_cache_free` (function, line 88) `void pv_style_cache_free(pv_style_cache *c)`
  - `pv_style_cache_reserve` (function, line 109) `void pv_style_cache_reserve(pv_style_cache *c, size_t n)`
  - `pv_cache_find` (function, line 134) `static long pv_cache_find(const pv_style_cache *cache, const lxb_dom_node_t *node)`
  - `pv_cached_font_px` (function, line 149) `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node)`
  - `pv_cache_put` (function, line 154) `static void pv_cache_put(pv_style_cache *cache, const lxb_dom_node_t *node,
                     ...`
  - `pv_var_push` (function, line 204) `static const cvr_chain *pv_var_push(pv_style_cache *cache, cvr_table *own,
                      ...`
  - `pv_cq_push` (function, line 227) `static const cmq_container *pv_cq_push(pv_style_cache *cache, const lxb_dom_node_t *node,
       ...`
  - `pv_parent_element` (function, line 266) `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el)`
  - `pv_hint_attr` (function, line 273) `static const char *pv_hint_attr(void *ctx, const char *name, size_t *len)`
  - `pv_cell_table` (function, line 294) `static lxb_dom_element_t *pv_cell_table(lxb_dom_element_t *el)`
  - `pv_apply_pres_hints` (function, line 310) `static void pv_apply_pres_hints(lxb_dom_element_t *el, css_style *cs)`
  - `pv_resolve_block_sizes` (function, line 390) `static pv_def_h pv_resolve_block_sizes(css_style *cs, pv_def_h in)`
  - `cached_element_style_ref` (function, line 472) `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,
        ...`
  - `cached_element_style` (function, line 574) `css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,
                   ...`
  - `inherited_text_color` (function, line 639) `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,
                    ...`
  - `is_inline_container_style` (function, line 652) `int is_inline_container_style(const css_style *cs)`
  - `css_width_declared` (function, line 660) `static int css_width_declared(const css_style *cs)`
  - `parent_is_author_container` (function, line 667) `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,
              ...`
  - `settle_current_color` (function, line 698) `static void settle_current_color(pv_box_def *d, const lxb_dom_node_t *node,
                     ...`
  - `clears_floats` (function, line 710) `static int clears_floats(const css_style *cs)`
  - `contains_floats` (function, line 715) `static int contains_floats(const lxb_dom_node_t *node, const css_style *cs,
                     ...`
  - `box_reg_id_ex` (function, line 737) `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
               ...`
  - `cached_pseudo_style` (function, line 814) `css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,
                    ...`
  - `subtree_is_oof` (function, line 832) `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,
                          pv...`
  - `size` (function, line 852) `* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */
void apply_css_...`
  - `css_replaced_h_fixed` (function, line 874) `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,
                         ...`
  - `builder` (function, line 892) `* unresolvable in this flat builder (no containing width in hand). box-sizing:border-box
 * (the ...`
  - `css_to_fx_justify` (function, line 921) `int css_to_fx_justify(css_justify j)`
  - `none` (function, line 742) `* inherited when it declares none (every hamburger bar and divider drawn as * a coloured empty box). A box cannot...`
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
  - `rd_copy_font` (function, line 217) `static int rd_copy_font(rd_block *lb, const pv_run *r)`
  - `rd_push_input` (function, line 229) `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)`
  - `resolve_image_decision` (function, line 267) `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,
        ...`
  - `too` (function, line 301) `* that would not fit is cleared too (never truncated-and-fetched). */
static void gate_box_image_...`
  - `rd_build` (function, line 313) `rd_status rd_build(const pv_view *view, rdp_caps caps,
                   const char *top_level_u...`
  - `rd_free` (function, line 783) `void rd_free(rd_doc *d)`
  - `rd_canvas_find` (function, line 801) `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)`
  - `rd_count` (function, line 806) `size_t rd_count(const rd_doc *d)`
  - `rd_at` (function, line 810) `const rd_block *rd_at(const rd_doc *d, size_t i)`
  - `rd_box_count` (function, line 815) `size_t rd_box_count(const rd_doc *d)`
  - `rd_box_at` (function, line 819) `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)`
  - `rd_cont_count` (function, line 824) `size_t rd_cont_count(const rd_doc *d)`
  - `rd_cont_at` (function, line 828) `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)`
  - `rd_kind_name` (function, line 833) `const char *rd_kind_name(rd_kind k)`
  - `rd_block_heading_level` (function, line 847) `int rd_block_heading_level(const rd_block *b)`
  - `rd_block_tag` (function, line 858) `const char *rd_block_tag(const rd_block *b)`
  - `rd_input_label` (function, line 889) `const char *rd_input_label(int input_type)`
  - `rd_input_invisible` (function, line 909) `int rd_input_invisible(int input_type)`
  - `rd_image_label` (function, line 913) `const char *rd_image_label(rdp_img_decision d)`
  - `rd_image_fail_label` (function, line 924) `const char *rd_image_fail_label(img_fail_reason reason)`
  - `place` (function, line 257) `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...`
  - `unset` (function, line 745) `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...`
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
  - `origin_only` (function, line 117) `static int origin_only(const char *oi, char *out, size_t cap)`
  - `full_url` (function, line 127) `static int full_url(const char *initiator, const char *oi, char *out, size_t cap)`
  - `rqm_referer_policy` (function, line 143) `int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p,
     ...`
  - `rqm_referer` (function, line 170) `int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap)`
  - `ws_char` (function, line 179) `static int ws_char(char c)`
  - `rp_token` (function, line 182) `static rqm_rpolicy rp_token(const char *s, size_t n)`
  - `rqm_rp_parse` (function, line 190) `rqm_rpolicy rqm_rp_parse(const char *s, size_t n)`
  - `rqm_rp_meta` (function, line 204) `rqm_rpolicy rqm_rp_meta(const char *s, size_t n)`
  - `attr_of` (function, line 220) `static int attr_of(const char *p, const char *e, const char *name, const char **v, size_t *vn)`
  - `rqm_rp_from_html` (function, line 251) `rqm_rpolicy rqm_rp_from_html(const char *html, size_t n)`
  - `rqm_origin` (function, line 282) `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method,
       ...`
  - `rqm_take_dest` (function, line 302) `const char *rqm_take_dest(const char *block, rqm_dest *d)`
  - `rqm_set_ask` (function, line 316) `rqm_ask rqm_set_ask(rqm_ask a)`
  - `rqm_get_ask` (function, line 317) `rqm_ask rqm_get_ask(void)`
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

## src/secure_fetch.c
- Doc: tls_capture: Snapshot of the negotiated TLS state. curl exposes the live SSL* only while a...
- Layer: utility
- Language: c
- Symbols:
  - `body_sink` (struct, line 509)
  - `tls_capture` (struct, line 522)
  - `fetch_ctx` (struct, line 534)
  - `sf_ws` (struct, line 1537)
  - `sf_rcache_entry` (struct, line 1369)
  - `sink` (type_alias, line 533) `typedef struct fetch_ctx { body_sink sink;`
  - `ci_starts_with` (function, line 51) `static int ci_starts_with(const char *haystack, const char *prefix)`
  - `ci_index` (function, line 63) `static long ci_index(const char *haystack, const char *needle)`
  - `sf_share_lock` (function, line 79) `static void sf_share_lock(CURL *handle, curl_lock_data data,
                          curl_lock_...`
  - `sf_share_unlock` (function, line 85) `static void sf_share_unlock(CURL *handle, curl_lock_data data, void *userptr)`
  - `sf_global_init` (function, line 92) `void sf_global_init(void)`
  - `sf_cookie_line_matches` (function, line 113) `int sf_cookie_line_matches(const char *line, const char *host, const char *path,
                ...`
  - `sf_url_host_path` (function, line 168) `static int sf_url_host_path(const char *url, char *host, size_t hostsz,
                         ...`
  - `sf_cookie_header_for` (function, line 183) `size_t sf_cookie_header_for(const char *url, char *out, size_t outsz)`
  - `sf_cookie_put` (function, line 212) `void sf_cookie_put(const char *url, const char *namevalue)`
  - `sf_config_default` (function, line 233) `sf_config sf_config_default(void)`
  - `header_value_clean` (function, line 264) `static int header_value_clean(const char *s)`
  - `sf_user_agent_or_default` (function, line 270) `const char *sf_user_agent_or_default(const char *ua)`
  - `sf_accept_language_or_default` (function, line 274) `const char *sf_accept_language_or_default(const char *lang)`
  - `sf_impersonate_kex_groups` (function, line 278) `const char *sf_impersonate_kex_groups(void)`
  - `sf_impersonate_tls13_ciphers` (function, line 279) `const char *sf_impersonate_tls13_ciphers(void)`
  - `sf_validate_url` (function, line 283) `sf_status sf_validate_url(const char *url)`
  - `sf_url_is_http` (function, line 291) `static int sf_url_is_http(const char *url)`
  - `sf_check_tls_version` (function, line 303) `sf_status sf_check_tls_version(const char *negotiated_version)`
  - `sf_check_group_is_pq` (function, line 308) `sf_status sf_check_group_is_pq(const char *negotiated_group)`
  - `sf_check_chain_policy` (function, line 317) `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)`
  - `sf_enforce_policy` (function, line 327) `sf_status sf_enforce_policy(const char *tls_version, const char *group,
                         ...`
  - `copy_checked` (function, line 358) `static int copy_checked(char *dst, size_t dstsz, const char *src)`
  - `sf_is_redirect_code` (function, line 367) `int sf_is_redirect_code(long http_code)`
  - `sf_document_url` (function, line 374) `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)`
  - `sf_header_value` (function, line 387) `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)`
  - `sf_parse_location_header` (function, line 409) `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)`
  - `sf_resolve_redirect` (function, line 427) `sf_status sf_resolve_redirect(const char *base_url, const char *location,
                       ...`
  - `sf_ci_prefix` (function, line 439) `static int sf_ci_prefix(const char *s, const char *p)`
  - `sf_response_free` (function, line 479) `void sf_response_free(sf_response *resp)`
  - `copy_bounded` (function, line 569) `static void copy_bounded(char *dst, size_t dstsz, const char *src)`
  - `get_negotiated_group_name` (function, line 580) `static const char *get_negotiated_group_name(SSL *ssl)`
  - `tls_capture_try` (function, line 613) `static void tls_capture_try(tls_capture *cap)`
  - `tls_capture_from_ssl` (function, line 623) `static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl)`
  - `header_cb` (function, line 649) `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)`
  - `write_cb` (function, line 706) `static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)`
  - `name_is_pq_sig` (function, line 738) `static int name_is_pq_sig(int pknid)`
  - `inspect_chain` (function, line 748) `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)`
  - `refused` (function, line 806) `* a private peer is then refused (fail closed). */
static void sf_guard_init(fetch_ctx *ctx, cons...`
  - `sf_guard_opensocket` (function, line 833) `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,
                   ...`
  - `sf_guard_prereq` (function, line 860) `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,
           ...`
  - `add_header` (function, line 933) `static int add_header(struct curl_slist **h, const char *line)`
  - `sf_accept_encoding` (function, line 941) `static const char *sf_accept_encoding(void)`
  - `add_header_kv` (function, line 947) `static int add_header_kv(struct curl_slist **h, const char *name, const char *value)`
  - `sf_add_request_meta` (function, line 956) `static int sf_add_request_meta(struct curl_slist **hdrs, const char *url, const sf_config *local,...`
  - `sf_trace_headers` (function, line 981) `static int sf_trace_headers(CURL *h, curl_infotype type, char *data, size_t size, void *u)`
  - `sf_ssl_ctx_cb` (function, line 993) `static CURLcode sf_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)`
  - `sf_setup_handle` (function, line 1011) `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,
           ...`
  - `redirect` (function, line 1096) `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a
     * different orig...`
  - `sf_perform_once` (function, line 1153) `static sf_status sf_perform_once(const char *url, const sf_config *cfg, sf_response *out,
       ...`
  - `sf_perform` (function, line 1337) `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,
            ...`
  - `sf_get` (function, line 1346) `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)`
  - `sf_post` (function, line 1350) `sf_status sf_post(const char *url, const sf_config *cfg,
                  const void *body, size...`
  - `sf_rcache_clear` (function, line 1380) `void sf_rcache_clear(void)`
  - `sf_rcache_set_backing` (function, line 1391) `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)`
  - `rcache_put_ram` (function, line 1399) `static int rcache_put_ram(const char *from, const char *to, time_t now)`
  - `sf_rcache_put` (function, line 1418) `int sf_rcache_put(const char *from, const char *to, time_t now)`
  - `sf_rcache_get` (function, line 1428) `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)`
  - `sf_get_follow` (function, line 1457) `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,
                ...`
  - `ws_ssl_info_cb` (function, line 1529) `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)`
  - `sf_ws_url_check` (function, line 1544) `sf_status sf_ws_url_check(const char *url)`
  - `ws_free` (function, line 1556) `static void ws_free(sf_ws *ws)`
  - `sf_ws_open` (function, line 1565) `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)`
  - `sf_ws_send` (function, line 1624) `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)`
  - `sf_ws_recv` (function, line 1647) `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)`
  - `sf_ws_fd` (function, line 1669) `int sf_ws_fd(const sf_ws *ws)`
  - `sf_ws_close` (function, line 1676) `void sf_ws_close(sf_ws *ws)`
  - `sf_may_resend` (function, line 1687) `int sf_may_resend(int idempotent, int request_sent)`
  - `sf_fallback_policy` (function, line 1691) `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)`
  - `sf_downgrade_of` (function, line 1712) `static int sf_downgrade_of(sf_policy p)`
  - `sf_attempt_get` (function, line 1721) `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,
        ...`
  - `sf_attempt_post` (function, line 1727) `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,
       ...`
  - `sf_navigable` (function, line 1732) `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,
           ...`
  - `sf_get_follow_navigable` (function, line 1754) `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,
            ...`
  - `sf_post_navigable` (function, line 1759) `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,
                  ...`
  - `module` (function, line 432) `* pure url module (DRY);`
  - `progress` (function, line 518) `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);`
  - `database` (function, line 584) `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...`
  - `group` (function, line 598) `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);`
  - `this` (function, line 630) `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...`
  - `list` (function, line 1047) `* group list (a test forcing a classical KE) is honoured. */ curl_easy_setopt(curl, CURLOPT_SSL_EC_CURVES...`
  - `configuration` (function, line 1242) `* configuration (version, curves, ciphers, verification) matches, and sf_enforce_policy still * runs on the live...`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `SF_GUARD_HOST_MAX` (macro, line 532) `#define SF_GUARD_HOST_MAX`
  - `SF_RCACHE_SLOTS` (macro, line 1366) `#define SF_RCACHE_SLOTS`
  - `SF_RCACHE_TTL_S` (macro, line 1367) `#define SF_RCACHE_TTL_S`
- Depends on: `include/anti_fp.h`, `include/net_guard.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/url.h`, `include/wire_tls.h`, `include/xfer_loop.h`

## src/sel_syntax.c
- Doc: sel_syntax (sx_) -- is a selectors string well formed?
- Layer: utility
- Language: c
- Symbols:
  - `sx_in` (struct, line 11)
  - `is_ws` (function, line 13) `static bool is_ws(unsigned char c)`
  - `is_hex` (function, line 14) `static bool is_hex(unsigned char c)`
  - `name_start` (function, line 17) `static bool name_start(unsigned char c)`
  - `name_ch` (function, line 20) `static bool name_ch(unsigned char c)`
  - `skip_ws` (function, line 23) `static size_t skip_ws(const sx_in *in, size_t p)`
  - `escape` (function, line 37) `static size_t escape(const sx_in *in, size_t p)`
  - `starts_escape` (function, line 51) `static bool starts_escape(const sx_in *in, size_t p)`
  - `ident` (function, line 56) `static size_t ident(const sx_in *in, size_t p)`
  - `string` (function, line 73) `static size_t string(const sx_in *in, size_t p)`
  - `balanced` (function, line 86) `static size_t balanced(sx_in *in, size_t p, bool *nonempty)`
  - `name_is` (function, line 106) `static bool name_is(const sx_in *in, size_t a, size_t b, const char *w)`
  - `pseudo` (function, line 116) `static size_t pseudo(sx_in *in, size_t p)`
  - `attribute` (function, line 139) `static size_t attribute(const sx_in *in, size_t p)`
  - `ends_compound` (function, line 175) `static bool ends_compound(const sx_in *in, size_t p)`
  - `compound` (function, line 182) `static size_t compound(sx_in *in, size_t p)`
  - `complex_sel` (function, line 207) `static size_t complex_sel(sx_in *in, size_t p, bool relative)`
  - `list` (function, line 227) `static size_t list(sx_in *in, size_t p, bool nested, bool relative)`
  - `sx_valid` (function, line 237) `int sx_valid(const char *s, size_t n)`
  - `FAIL` (macro, line 9) `#define FAIL`
- Depends on: `include/sel_syntax.h`


Next: [KB_src_p12.md](KB_src_p12.md)
