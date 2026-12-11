# Subsystem: src (page 10 of 13)
Previous: [KB_src_p9.md](KB_src_p9.md)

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
  - `item_sizes_itself` (function, line 334) `static int item_sizes_itself(const lxb_dom_node_t *el, const css_style *cs,
                     ...`
  - `li_is_list_item` (function, line 350) `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet,
                           ...`
  - `pv_element_has_before` (function, line 427) `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,
                            ...`
  - `subtree_has_own_text` (function, line 446) `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                   ...`
  - `is_plain_wrapper` (function, line 468) `static int is_plain_wrapper(const lxb_dom_node_t *c, const css_style *cs)`
  - `element_is_content_leaf_d` (function, line 480) `static int element_is_content_leaf_d(const lxb_dom_node_t *n, const css_sheet *sheet,
           ...`
  - `media_has_source` (function, line 506) `int media_has_source(const lxb_dom_node_t *n)`
  - `element_is_content_leaf` (function, line 520) `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet,
                    ...`
  - `resolve_context` (function, line 525) `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                       ...`
  - `opens` (function, line 877) `* painter applies it when the box opens (band/shared context) — seeding
             * it onto ru...`
  - `css_inline_boxdeco` (function, line 934) `css_inline_boxdeco(cs) &&
                           !is_layout_item(p, sheet, style_cache))`
  - `margins` (function, line 973) `* margins (boxdef_from_style) and the painter applies them when
                         * it ope...`
  - `container` (function, line 1100) `* membership in this container (and none in any container further out,
                 * since i...`
  - `walk` (function, line 1223) `* far on this walk (they are all inside this element). */

                        /* The innermo...`
  - `float` (function, line 1369) `* genuinely nested float (oid != id) takes the deferred-column path. */
    if (cont->float_oid =...`
  - `collapse_ws` (function, line 1408) `char *collapse_ws(const char *s, size_t n)`
  - `pv_frame_marked` (function, line 1429) `int pv_frame_marked(const lxb_dom_node_t *n)`
  - `parse_dim` (function, line 1438) `int parse_dim(const lxb_char_t *s, size_t len)`
  - `outermost` (function, line 818) `* nearest IS the outermost (single-level float, old path). */ cont->float_oid = container_id(float_reg, p);`
  - `_POSIX_C_SOURCE` (macro, line 6) `#define _POSIX_C_SOURCE`
- Depends on: `src/page_view_internal.h`

## src/pv_live.c
- Layer: utility
- Language: c
- Symbols:
  - `pv_build_live` (function, line 10) `pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader,
                     ...`
  - `px` (function, line 629) `* the viewBox extent for intrinsic px (slashdot social-icon balloon). */
                if (iw <...`
  - `engine` (function, line 1693) `* layout engine (contiguous item gather) drops every cell onto its own row and
         * a 2-col...`
  - `url` (function, line 35) `* fetches and drops url()/@-rules). A NULL sheet is treated as empty by the css * module, so OOM here degrades to...`
  - `inside` (function, line 126) `* page inside (the top one collapses with the first child's margin), so a * margin-only body stays box-less. */...`
  - `control` (function, line 444) `* caret_color tints the caret of the focused control (2026-07-10). */ pv_set_text_ext(v, &ctl_ext);`
  - `band` (function, line 695) `* run: without its float annotation it cut the band (the icon row of a * `float:right` social list became one float...`
  - `height` (function, line 723) `* times its height (jkanime's donghuas/ovas panes). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
  - `it` (function, line 764) `* pipeline never fetches it (render_doc/the painter look the frame up). */ int fr = snprintf(frame_src, sizeof...`
  - `block_id` (function, line 902) `* box block_id (spec/float.md §7d, slashdot rail): without an * anchor the layout layer cannot position it and it...`
  - `URL` (function, line 1043) `* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);`
  - `content` (function, line 1112) `* gate is the SAME as for elements with content (is_block_like + * css_has_boxdeco): whether a box exists is decided...`
  - `block` (function, line 1329) `* block (Gecko): it never resolves as its own block here. */ int opens_line = block != n && (pending_break || block...`
  - `flow` (function, line 1562) `* it is removed from flow (CSS 2.1 9.7), so neither a block change nor * a pending break may flush the band through...`
  - `line` (function, line 1702) `* to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);`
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
  - `attributes` (function, line 209) `* carries those attributes (spec/css.md, "Root matcher"). */
int root_els_match(void *ctx, const ...`
  - `string` (function, line 220) `* Returns a heap string (caller frees) or NULL when neither carries a class —
 * NULL simply mean...`
  - `acquire_page_sheet` (function, line 256) `shc_sheet *acquire_page_sheet(lxb_dom_node_t *root, const char *extern_css,
                     ...`
  - `forms_free` (function, line 292) `void forms_free(form_table *ft)`
  - `ascii_ieq` (function, line 299) `static int ascii_ieq(const char *s, const char *lit)`
  - `attr_dup` (function, line 311) `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen)`
  - `forms_add` (function, line 320) `int forms_add(form_table *ft, const lxb_dom_node_t *node)`
  - `form_for` (function, line 340) `int form_for(const form_table *ft, const lxb_dom_node_t *n,
                    const lxb_dom_nod...`
  - `under_unrendered` (function, line 356) `static int under_unrendered(const lxb_dom_node_t *n, const lxb_dom_node_t *el)`
  - `collect_text` (function, line 369) `char *collect_text(const lxb_dom_node_t *el)`
  - `classify_input` (function, line 393) `pv_input_type classify_input(const char *type)`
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
  - `cached_element_style_ref` (function, line 408) `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,
        ...`
  - `cached_element_style` (function, line 509) `css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,
                   ...`
  - `inherited_text_color` (function, line 571) `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,
                    ...`
  - `is_inline_container_style` (function, line 584) `int is_inline_container_style(const css_style *cs)`
  - `css_width_declared` (function, line 592) `static int css_width_declared(const css_style *cs)`
  - `parent_is_author_container` (function, line 599) `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,
              ...`
  - `box_reg_id_ex` (function, line 608) `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
               ...`
  - `cached_pseudo_style` (function, line 675) `css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,
                    ...`
  - `subtree_is_oof` (function, line 693) `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,
                          pv...`
  - `size` (function, line 713) `* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */
void apply_css_...`
  - `css_replaced_h_fixed` (function, line 735) `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,
                         ...`
  - `builder` (function, line 753) `* unresolvable in this flat builder (no containing width in hand). box-sizing:border-box
 * (the ...`
  - `css_to_fx_justify` (function, line 782) `int css_to_fx_justify(css_justify j)`
  - `none` (function, line 613) `* inherited when it declares none (every hamburger bar and divider drawn as * a coloured empty box). A box cannot...`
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
  - `rd_push_input` (function, line 215) `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)`
  - `resolve_image_decision` (function, line 253) `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,
        ...`
  - `too` (function, line 287) `* that would not fit is cleared too (never truncated-and-fetched). */
static void gate_box_image_...`
  - `rd_build` (function, line 299) `rd_status rd_build(const pv_view *view, rdp_caps caps,
                   const char *top_level_u...`
  - `rd_free` (function, line 766) `void rd_free(rd_doc *d)`
  - `rd_canvas_find` (function, line 784) `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)`
  - `rd_count` (function, line 789) `size_t rd_count(const rd_doc *d)`
  - `rd_at` (function, line 793) `const rd_block *rd_at(const rd_doc *d, size_t i)`
  - `rd_box_count` (function, line 798) `size_t rd_box_count(const rd_doc *d)`
  - `rd_box_at` (function, line 802) `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)`
  - `rd_cont_count` (function, line 807) `size_t rd_cont_count(const rd_doc *d)`
  - `rd_cont_at` (function, line 811) `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)`
  - `rd_kind_name` (function, line 816) `const char *rd_kind_name(rd_kind k)`
  - `rd_block_heading_level` (function, line 830) `int rd_block_heading_level(const rd_block *b)`
  - `rd_block_tag` (function, line 841) `const char *rd_block_tag(const rd_block *b)`
  - `rd_input_label` (function, line 872) `const char *rd_input_label(int input_type)`
  - `rd_input_invisible` (function, line 892) `int rd_input_invisible(int input_type)`
  - `rd_image_label` (function, line 896) `const char *rd_image_label(rdp_img_decision d)`
  - `rd_image_fail_label` (function, line 907) `const char *rd_image_fail_label(img_fail_reason reason)`
  - `place` (function, line 243) `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...`
  - `unset` (function, line 728) `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...`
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
  - `body_sink` (struct, line 512)
  - `tls_capture` (struct, line 525)
  - `fetch_ctx` (struct, line 537)
  - `sf_ws` (struct, line 1487)
  - `sf_rcache_entry` (struct, line 1313)
  - `sink` (type_alias, line 536) `typedef struct fetch_ctx { body_sink sink;`
  - `ci_starts_with` (function, line 49) `static int ci_starts_with(const char *haystack, const char *prefix)`
  - `ci_index` (function, line 61) `static long ci_index(const char *haystack, const char *needle)`
  - `sf_share_lock` (function, line 77) `static void sf_share_lock(CURL *handle, curl_lock_data data,
                          curl_lock_...`
  - `sf_share_unlock` (function, line 83) `static void sf_share_unlock(CURL *handle, curl_lock_data data, void *userptr)`
  - `sf_global_init` (function, line 90) `void sf_global_init(void)`
  - `sf_cookie_line_matches` (function, line 118) `int sf_cookie_line_matches(const char *line, const char *host, const char *path,
                ...`
  - `sf_url_host_path` (function, line 173) `static int sf_url_host_path(const char *url, char *host, size_t hostsz,
                         ...`
  - `sf_cookie_header_for` (function, line 188) `size_t sf_cookie_header_for(const char *url, char *out, size_t outsz)`
  - `sf_cookie_put` (function, line 217) `void sf_cookie_put(const char *url, const char *namevalue)`
  - `sf_config_default` (function, line 238) `sf_config sf_config_default(void)`
  - `header_value_clean` (function, line 267) `static int header_value_clean(const char *s)`
  - `sf_user_agent_or_default` (function, line 273) `const char *sf_user_agent_or_default(const char *ua)`
  - `sf_accept_language_or_default` (function, line 277) `const char *sf_accept_language_or_default(const char *lang)`
  - `sf_impersonate_kex_groups` (function, line 281) `const char *sf_impersonate_kex_groups(void)`
  - `sf_impersonate_tls13_ciphers` (function, line 282) `const char *sf_impersonate_tls13_ciphers(void)`
  - `sf_validate_url` (function, line 286) `sf_status sf_validate_url(const char *url)`
  - `sf_url_is_http` (function, line 294) `static int sf_url_is_http(const char *url)`
  - `sf_check_tls_version` (function, line 306) `sf_status sf_check_tls_version(const char *negotiated_version)`
  - `sf_check_group_is_pq` (function, line 311) `sf_status sf_check_group_is_pq(const char *negotiated_group)`
  - `sf_check_chain_policy` (function, line 320) `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)`
  - `sf_enforce_policy` (function, line 330) `sf_status sf_enforce_policy(const char *tls_version, const char *group,
                         ...`
  - `copy_checked` (function, line 361) `static int copy_checked(char *dst, size_t dstsz, const char *src)`
  - `sf_is_redirect_code` (function, line 370) `int sf_is_redirect_code(long http_code)`
  - `sf_document_url` (function, line 377) `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)`
  - `sf_header_value` (function, line 390) `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)`
  - `sf_parse_location_header` (function, line 412) `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)`
  - `sf_resolve_redirect` (function, line 430) `sf_status sf_resolve_redirect(const char *base_url, const char *location,
                       ...`
  - `sf_ci_prefix` (function, line 442) `static int sf_ci_prefix(const char *s, const char *p)`
  - `sf_response_free` (function, line 482) `void sf_response_free(sf_response *resp)`
  - `copy_bounded` (function, line 567) `static void copy_bounded(char *dst, size_t dstsz, const char *src)`
  - `get_negotiated_group_name` (function, line 578) `static const char *get_negotiated_group_name(SSL *ssl)`
  - `tls_capture_try` (function, line 611) `static void tls_capture_try(tls_capture *cap)`
  - `tls_capture_from_ssl` (function, line 621) `static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl)`
  - `header_cb` (function, line 647) `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)`
  - `write_cb` (function, line 704) `static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)`
  - `name_is_pq_sig` (function, line 736) `static int name_is_pq_sig(int pknid)`
  - `inspect_chain` (function, line 746) `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)`
  - `refused` (function, line 804) `* a private peer is then refused (fail closed). */
static void sf_guard_init(fetch_ctx *ctx, cons...`
  - `sf_guard_opensocket` (function, line 831) `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,
                   ...`
  - `sf_guard_prereq` (function, line 858) `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,
           ...`
  - `add_header` (function, line 931) `static int add_header(struct curl_slist **h, const char *line)`
  - `sf_setup_handle` (function, line 945) `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,
           ...`
  - `redirect` (function, line 1027) `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a
     * different orig...`
  - `sf_perform` (function, line 1119) `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,
            ...`
  - `sf_get` (function, line 1290) `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)`
  - `sf_post` (function, line 1294) `sf_status sf_post(const char *url, const sf_config *cfg,
                  const void *body, size...`
  - `sf_rcache_clear` (function, line 1324) `void sf_rcache_clear(void)`
  - `sf_rcache_set_backing` (function, line 1335) `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)`
  - `rcache_put_ram` (function, line 1343) `static int rcache_put_ram(const char *from, const char *to, time_t now)`
  - `sf_rcache_put` (function, line 1362) `int sf_rcache_put(const char *from, const char *to, time_t now)`
  - `sf_rcache_get` (function, line 1372) `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)`
  - `sf_get_follow` (function, line 1401) `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,
                ...`
  - `ws_ssl_info_cb` (function, line 1473) `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)`
  - `ws_ssl_ctx_cb` (function, line 1480) `static CURLcode ws_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)`
  - `sf_ws_url_check` (function, line 1494) `sf_status sf_ws_url_check(const char *url)`
  - `ws_free` (function, line 1506) `static void ws_free(sf_ws *ws)`
  - `sf_ws_open` (function, line 1515) `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)`
  - `sf_ws_send` (function, line 1571) `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)`
  - `sf_ws_recv` (function, line 1594) `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)`
  - `sf_ws_fd` (function, line 1616) `int sf_ws_fd(const sf_ws *ws)`
  - `sf_ws_close` (function, line 1623) `void sf_ws_close(sf_ws *ws)`
  - `sf_may_resend` (function, line 1634) `int sf_may_resend(int idempotent, int request_sent)`
  - `sf_fallback_policy` (function, line 1638) `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)`
  - `sf_downgrade_of` (function, line 1659) `static int sf_downgrade_of(sf_policy p)`
  - `sf_attempt_get` (function, line 1668) `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,
        ...`
  - `sf_attempt_post` (function, line 1674) `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,
       ...`
  - `sf_navigable` (function, line 1679) `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,
           ...`
  - `sf_get_follow_navigable` (function, line 1701) `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,
            ...`
  - `sf_post_navigable` (function, line 1706) `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,
                  ...`
  - `module` (function, line 435) `* pure url module (DRY);`
  - `progress` (function, line 521) `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);`
  - `database` (function, line 582) `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...`
  - `group` (function, line 596) `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);`
  - `this` (function, line 628) `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `SF_GUARD_HOST_MAX` (macro, line 535) `#define SF_GUARD_HOST_MAX`
  - `SF_RCACHE_SLOTS` (macro, line 1310) `#define SF_RCACHE_SLOTS`
  - `SF_RCACHE_TTL_S` (macro, line 1311) `#define SF_RCACHE_TTL_S`
- Depends on: `include/anti_fp.h`, `include/net_guard.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/url.h`

## src/settings_page.c
- Doc: decode: Percent-decodes s[0..n) into out (cap bytes, terminated); '+' is a space.
- Layer: presentation
- Language: c
- Symbols:
  - `stp_buf` (struct, line 18)
  - `stp_cat_info` (struct, line 60)
  - `stp_box` (struct, line 458)
  - `put` (function, line 24) `static void put(stp_buf *o, const char *s)`
  - `putf` (function, line 33) `static void putf(stp_buf *o, const char *fmt, ...)`
  - `put_esc` (function, line 44) `static void put_esc(stp_buf *o, const char *s)`
  - `stp_cat_from_name` (function, line 85) `stp_cat stp_cat_from_name(const char *name, size_t n)`
  - `stp_cat_name` (function, line 92) `const char *stp_cat_name(stp_cat c)`
  - `is_lower_hex` (function, line 98) `static int is_lower_hex(char c)`
  - `token_shape` (function, line 100) `static int token_shape(const char *t)`
  - `stp_token_ok` (function, line 107) `int stp_token_ok(const char *a, const char *b)`
  - `stp_token_from_bytes` (function, line 114) `void stp_token_from_bytes(const unsigned char bytes[STP_TOKEN_LEN / 2], char out[STP_TOKEN_LEN + 1])`
  - `open_form` (function, line 202) `static void open_form(stp_buf *o, const stp_state *s, const char *marker)`
  - `checkbox` (function, line 209) `static void checkbox(stp_buf *o, const char *name, int on, const char *label, const char *sub)`
  - `radio` (function, line 216) `static void radio(stp_buf *o, const char *name, const char *value, int on, const char *label,
   ...`
  - `open_section` (function, line 224) `static void open_section(stp_buf *o, const stp_state *s, stp_cat c)`
  - `section_general` (function, line 230) `static void section_general(stp_buf *o, const stp_state *s)`
  - `section_privacy` (function, line 255) `static void section_privacy(stp_buf *o, const stp_state *s, const idn_config *id)`
  - `section_network` (function, line 306) `static void section_network(stp_buf *o, const stp_state *s)`
  - `text_field` (function, line 319) `static void text_field(stp_buf *o, const char *label, const char *name, const char *value)`
  - `section_identity` (function, line 325) `static void section_identity(stp_buf *o, const stp_state *s, const idn_config *id)`
  - `section_about` (function, line 362) `static void section_about(stp_buf *o, const stp_state *s)`
  - `stp_render` (function, line 389) `size_t stp_render(const stp_state *s, char *out, size_t cap)`
  - `hexval` (function, line 430) `static int hexval(char c)`
  - `decode` (function, line 439) `static int decode(const char *s, size_t n, char *out, size_t cap)`
  - `box_field` (function, line 475) `static int *box_field(stp_changes *c, unsigned bit)`
  - `is_identity_key` (function, line 487) `static int is_identity_key(const char *k)`
  - `stp_parse` (function, line 498) `void stp_parse(const char *query, const char *token, stp_changes *out)`
  - `STP_OK` (macro, line 199) `#define STP_OK`
  - `STP_NBOX` (macro, line 473) `#define STP_NBOX`
  - `STP_KEY_MAX` (macro, line 495) `#define STP_KEY_MAX`
  - `STP_VAL_MAX` (macro, line 496) `#define STP_VAL_MAX`
- Depends on: `include/settings_page.h`

## src/sha2.c
- Doc: pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a...
- Layer: utility
- Language: c
- Symbols:
  - `sha_digest_len` (function, line 12) `size_t sha_digest_len(sha_alg alg)`
  - `ieq` (function, line 22) `static int ieq(const char *a, const char *b)`
  - `sha_alg_from_name` (function, line 31) `int sha_alg_from_name(const char *name, sha_alg *out)`
  - `be32` (function, line 40) `static uint32_t be32(const uint8_t *p)`
  - `be64` (function, line 43) `static uint64_t be64(const uint8_t *p)`
  - `put32` (function, line 44) `static void put32(uint8_t *p, uint32_t v)`
  - `put64` (function, line 45) `static void put64(uint8_t *p, uint64_t v)`
  - `pad_tail` (function, line 49) `static size_t pad_tail(uint8_t *blk, size_t bs, size_t lenbytes, const uint8_t *tail, size_t tl,
...`
  - `sha1_block` (function, line 61) `static void sha1_block(uint32_t h[5], const uint8_t *p)`
  - `sha256_block` (function, line 88) `static void sha256_block(uint32_t h[8], const uint8_t *p)`
  - `sha512_block` (function, line 131) `static void sha512_block(uint64_t h[8], const uint8_t *p)`
  - `sha_digest` (function, line 152) `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out)`
  - `ROR32` (macro, line 8) `#define ROR32(x, n)`
  - `ROL32` (macro, line 9) `#define ROL32(x, n)`
  - `ROR64` (macro, line 10) `#define ROR64(x, n)`
- Depends on: `include/sha2.h`

## src/sheet_cache.c
- Doc: sheet_cache -- see include/sheet_cache.h and spec/sheet_cache.md.
- Layer: infrastructure
- Language: c
- Symbols:
  - `shc_query` (struct, line 12)
  - `shc_sheet` (struct, line 17)
  - `shc_cache` (struct, line 30)
  - `shc_probe` (struct, line 39)
  - `shc_probe_match` (function, line 47) `static int shc_probe_match(void *ctx, const struct css_sel *sel)`
  - `shc_queries_free` (function, line 67) `static void shc_queries_free(shc_query *q, size_t n)`
  - `shc_dup` (function, line 72) `static char *shc_dup(const char *src, size_t len)`
  - `shc_sheet_destroy` (function, line 81) `static void shc_sheet_destroy(shc_sheet *s)`
  - `shc_new` (function, line 89) `shc_cache *shc_new(size_t max_text_bytes)`
  - `shc_release` (function, line 96) `void shc_release(shc_sheet *s)`
  - `shc_free` (function, line 101) `void shc_free(shc_cache *c)`
  - `shc_css` (function, line 107) `const css_sheet *shc_css(const shc_sheet *s)`
  - `shc_stats_get` (function, line 111) `void shc_stats_get(const shc_cache *c, shc_stats *out)`
  - `shc_key_matches` (function, line 117) `static int shc_key_matches(const shc_sheet *s, const shc_key *k)`
  - `shc_key_store` (function, line 136) `static int shc_key_store(shc_sheet *s, const shc_key *k)`
  - `shc_acquire` (function, line 155) `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)`
- Depends on: `include/css_select.h`, `include/freedom_config.h`, `include/sheet_cache.h`


Next: [KB_src_p11.md](KB_src_p11.md)
