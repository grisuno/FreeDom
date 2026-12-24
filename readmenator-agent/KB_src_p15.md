# Subsystem: src (page 15 of 19)
Previous: [KB_src_p14.md](KB_src_p14.md)

## src/pv_style.c
- Doc: ua_face: if (cs->margin_bottom != CSS_LEN_UNSET) h -= (double)cs->margin_bottom; return (h >...
- Layer: utility
- Language: c
- Symbols:
  - `ua_face` (enum, line 509)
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
  - `pv_top_of` (function, line 402) `static ph_top pv_top_of(lxb_dom_element_t *el)`
  - `pv_apply_pres_hints` (function, line 410) `static void pv_apply_pres_hints(lxb_dom_element_t *el, css_style *cs, const pv_style_cache *cache)`
  - `css_width_declared` (function, line 499) `static int css_width_declared(const css_style *cs)`
  - `attr_type_is` (function, line 504) `static int attr_type_is(const char *type, size_t tl, const char *want)`
  - `input_face` (function, line 512) `static ua_face input_face(lxb_dom_element_t *el, lxb_tag_id_t t)`
  - `ua_control_box` (function, line 531) `static void ua_control_box(css_style *cs, ua_face face)`
  - `pv_ua_control_def` (function, line 571) `void pv_ua_control_def(pv_input_type type, dom_node_id node, pv_box_def *out)`
  - `pv_ua_flow_def` (function, line 594) `void pv_ua_flow_def(int flow, dom_node_id node, pv_box_def *out)`
  - `pv_scheme_init` (function, line 606) `void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark)`
  - `settle_scheme` (function, line 627) `static void settle_scheme(css_style *cs, const pv_style_cache *cache, int parent, int is_root)`
  - `is_replaced_tag` (function, line 638) `static int is_replaced_tag(lxb_tag_id_t t)`
  - `column_stretches` (function, line 644) `static int column_stretches(const css_style *cs)`
  - `blockify_column_item` (function, line 652) `static void blockify_column_item(lxb_dom_element_t *el, css_style *cs)`
  - `holds_plain_text` (function, line 670) `static int holds_plain_text(const lxb_dom_node_t *n)`
  - `flatten_text_flex` (function, line 683) `static void flatten_text_flex(const lxb_dom_element_t *el, css_style *cs, int parent_disp)`
  - `legend_child` (function, line 700) `static const lxb_dom_node_t *legend_child(const lxb_dom_node_t *fs)`
  - `ua_legend` (function, line 708) `static void ua_legend(const lxb_dom_element_t *el, css_style *cs, const css_style *fs, int behind)`
  - `ua_caption` (function, line 730) `static void ua_caption(css_style *cs, const css_style *table)`
  - `is_list_tag` (function, line 738) `static int is_list_tag(lxb_tag_id_t t)`
  - `opens_with_element` (function, line 744) `static int opens_with_element(const lxb_dom_node_t *n)`
  - `ua_flow_box` (function, line 757) `static void ua_flow_box(const lxb_dom_element_t *el, css_style *cs, double font)`
  - `ua_fieldset` (function, line 781) `static void ua_fieldset(css_style *cs, double font)`
  - `pv_resolve_block_sizes` (function, line 806) `static pv_def_h pv_resolve_block_sizes(css_style *cs, pv_def_h in)`
  - `cached_element_style_ref` (function, line 889) `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,
        ...`
  - `cached_element_style` (function, line 1060) `css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,
                   ...`
  - `inherited_text_color` (function, line 1125) `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,
                    ...`
  - `pv_generates_items` (function, line 1138) `int pv_generates_items(const css_style *cs)`
  - `is_inline_container_style` (function, line 1142) `int is_inline_container_style(const css_style *cs)`
  - `parent_is_author_container` (function, line 1153) `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,
              ...`
  - `settle_current_color` (function, line 1184) `static void settle_current_color(pv_box_def *d, const lxb_dom_node_t *node,
                     ...`
  - `clears_floats` (function, line 1196) `int clears_floats(const css_style *cs)`
  - `gap_clear_of` (function, line 1200) `int gap_clear_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)`
  - `contains_floats` (function, line 1208) `static int contains_floats(const lxb_dom_node_t *node, const css_style *cs,
                     ...`
  - `box_reg_id_ex` (function, line 1233) `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
               ...`
  - `cached_pseudo_style` (function, line 1311) `css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,
                    ...`
  - `subtree_is_oof` (function, line 1331) `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,
                          pv...`
  - `px_or_0` (function, line 1343) `static int px_or_0(int v)`
  - `size` (function, line 1353) `* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */
void apply_css_...`
  - `css_replaced_h_fixed` (function, line 1382) `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,
                         ...`
  - `builder` (function, line 1400) `* unresolvable in this flat builder (no containing width in hand). box-sizing:border-box
 * (the ...`
  - `ancestor` (function, line 1431) `* box of its nearest positioned ancestor (10.1). Fixed (the viewport) and anything else is indefi...`
  - `nearest_ancestor_definite_height` (function, line 1468) `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
       ...`
  - `parse_pct_attr` (function, line 1475) `int parse_pct_attr(const lxb_char_t *s, size_t len)`
  - `css_to_fx_justify` (function, line 1492) `int css_to_fx_justify(css_justify j)`
  - `pv_cached_vars` (function, line 1505) `const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n)`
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
  - `rd_build` (function, line 498) `rd_status rd_build(const pv_view *view, rdp_caps caps,
                   const char *top_level_u...`
  - `rd_free` (function, line 900) `void rd_free(rd_doc *d)`
  - `rd_image_url` (function, line 918) `const char *rd_image_url(const rd_doc *d, const char *url)`
  - `rd_canvas_find` (function, line 922) `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)`
  - `rd_link_of` (function, line 927) `const char *rd_link_of(const rd_doc *d, dom_node_id node)`
  - `rd_link_blank` (function, line 931) `int rd_link_blank(const rd_doc *d, const char *href)`
  - `rd_count` (function, line 935) `size_t rd_count(const rd_doc *d)`
  - `rd_at` (function, line 939) `const rd_block *rd_at(const rd_doc *d, size_t i)`
  - `rd_box_count` (function, line 944) `size_t rd_box_count(const rd_doc *d)`
  - `rd_box_at` (function, line 948) `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)`
  - `rd_motion` (function, line 953) `const cmo_table *rd_motion(const rd_doc *d)`
  - `rd_motion_show` (function, line 957) `void rd_motion_show(rd_doc *d, const mo_state *s)`
  - `rd_cont_count` (function, line 963) `size_t rd_cont_count(const rd_doc *d)`
  - `rd_cont_at` (function, line 967) `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)`
  - `rd_kind_name` (function, line 972) `const char *rd_kind_name(rd_kind k)`
  - `rd_block_heading_level` (function, line 986) `int rd_block_heading_level(const rd_block *b)`
  - `rd_block_tag` (function, line 997) `const char *rd_block_tag(const rd_block *b)`
  - `rd_input_label` (function, line 1027) `const char *rd_input_label(int input_type)`
  - `rd_input_invisible` (function, line 1048) `int rd_input_invisible(int input_type)`
  - `rd_image_label` (function, line 1052) `const char *rd_image_label(rdp_img_decision d)`
  - `rd_image_fail_label` (function, line 1063) `const char *rd_image_fail_label(img_fail_reason reason)`
  - `place` (function, line 324) `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...`
  - `unset` (function, line 860) `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...`
  - `UA_BOX` (macro, line 457) `#define UA_BOX(id)`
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
  - `rp_headers_drop` (function, line 247) `void rp_headers_drop(char *lines, const char *name)`
  - `rp_method_ok` (function, line 263) `int rp_method_ok(const char *m)`
  - `rp_redirect_to_get` (function, line 274) `int rp_redirect_to_get(long code, const char *method)`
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
  - `body_sink` (struct, line 481)
  - `tls_capture` (struct, line 494)
  - `fetch_ctx` (struct, line 506)
  - `sf_hop` (struct, line 1521)
  - `sf_ws` (struct, line 1640)
  - `sf_rcache_entry` (struct, line 1432)
  - `sink` (type_alias, line 505) `typedef struct fetch_ctx { body_sink sink;`
  - `cfg` (type_alias, line 1521) `typedef struct sf_hop { sf_config cfg;`
  - `ci_starts_with` (function, line 53) `static int ci_starts_with(const char *haystack, const char *prefix)`
  - `ci_index` (function, line 65) `static long ci_index(const char *haystack, const char *needle)`
  - `sf_share_lock` (function, line 81) `static void sf_share_lock(CURL *handle, curl_lock_data data,
                          curl_lock_...`
  - `sf_share_unlock` (function, line 87) `static void sf_share_unlock(CURL *handle, curl_lock_data data, void *userptr)`
  - `sf_global_init` (function, line 94) `void sf_global_init(void)`
  - `sf_url_host_path` (function, line 117) `static int sf_url_host_path(const char *url, char *host, size_t hostsz,
                         ...`
  - `jar_open` (function, line 135) `static CURL *jar_open(void)`
  - `sf_cookie_lines` (function, line 143) `char **sf_cookie_lines(size_t *n)`
  - `sf_cookie_lines_free` (function, line 159) `void sf_cookie_lines_free(char **v, size_t n)`
  - `sf_cookie_store` (function, line 164) `int sf_cookie_store(const char *line)`
  - `cookies_for` (function, line 175) `static char *cookies_for(const char *url, int http_only)`
  - `sf_cookie_sent_for` (function, line 185) `size_t sf_cookie_sent_for(const char *url, char *out, size_t outsz)`
  - `sf_document_cookie` (function, line 196) `char *sf_document_cookie(const char *url, const char *set)`
  - `sf_config_default` (function, line 212) `sf_config sf_config_default(void)`
  - `header_value_clean` (function, line 245) `static int header_value_clean(const char *s)`
  - `sf_user_agent_or_default` (function, line 251) `const char *sf_user_agent_or_default(const char *ua)`
  - `sf_accept_language_or_default` (function, line 255) `const char *sf_accept_language_or_default(const char *lang)`
  - `sf_impersonate_kex_groups` (function, line 259) `const char *sf_impersonate_kex_groups(void)`
  - `sf_impersonate_tls13_ciphers` (function, line 260) `const char *sf_impersonate_tls13_ciphers(void)`
  - `sf_validate_url` (function, line 264) `sf_status sf_validate_url(const char *url)`
  - `sf_url_is_http` (function, line 272) `static int sf_url_is_http(const char *url)`
  - `sf_check_tls_version` (function, line 284) `sf_status sf_check_tls_version(const char *negotiated_version)`
  - `sf_check_group_is_pq` (function, line 289) `sf_status sf_check_group_is_pq(const char *negotiated_group)`
  - `sf_check_chain_policy` (function, line 298) `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)`
  - `sf_enforce_policy` (function, line 308) `sf_status sf_enforce_policy(const char *tls_version, const char *group,
                         ...`
  - `copy_checked` (function, line 339) `static int copy_checked(char *dst, size_t dstsz, const char *src)`
  - `sf_is_redirect_code` (function, line 348) `int sf_is_redirect_code(long http_code)`
  - `sf_document_url` (function, line 355) `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)`
  - `sf_header_value` (function, line 359) `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)`
  - `sf_parse_location_header` (function, line 381) `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)`
  - `sf_resolve_redirect` (function, line 399) `sf_status sf_resolve_redirect(const char *base_url, const char *location,
                       ...`
  - `sf_ci_prefix` (function, line 411) `static int sf_ci_prefix(const char *s, const char *p)`
  - `sf_response_free` (function, line 451) `void sf_response_free(sf_response *resp)`
  - `copy_bounded` (function, line 543) `static void copy_bounded(char *dst, size_t dstsz, const char *src)`
  - `get_negotiated_group_name` (function, line 554) `static const char *get_negotiated_group_name(SSL *ssl)`
  - `tls_capture_try` (function, line 587) `static void tls_capture_try(tls_capture *cap)`
  - `tls_capture_from_ssl` (function, line 597) `static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl)`
  - `header_cb` (function, line 623) `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)`
  - `write_cb` (function, line 680) `static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)`
  - `name_is_pq_sig` (function, line 712) `static int name_is_pq_sig(int pknid)`
  - `inspect_chain` (function, line 722) `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)`
  - `refused` (function, line 780) `* a private peer is then refused (fail closed). */
static void sf_guard_init(fetch_ctx *ctx, cons...`
  - `sf_guard_opensocket` (function, line 807) `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,
                   ...`
  - `sf_guard_prereq` (function, line 834) `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,
           ...`
  - `add_header` (function, line 910) `static int add_header(struct curl_slist **h, const char *line)`
  - `sf_accept_encoding` (function, line 918) `static const char *sf_accept_encoding(void)`
  - `add_header_kv` (function, line 924) `static int add_header_kv(struct curl_slist **h, const char *name, const char *value)`
  - `sf_add_request_meta` (function, line 933) `static int sf_add_request_meta(struct curl_slist **hdrs, const char *url, const sf_config *local,...`
  - `sf_trace_headers` (function, line 960) `static int sf_trace_headers(CURL *h, curl_infotype type, char *data, size_t size, void *u)`
  - `sf_ssl_ctx_cb` (function, line 972) `static CURLcode sf_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)`
  - `sf_setup_handle` (function, line 990) `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,
           ...`
  - `redirect` (function, line 1075) `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a
     * different orig...`
  - `lines_put` (function, line 1128) `static void lines_put(char *out, size_t cap, size_t *n, const char *name, const char *value)`
  - `sf_header_lines` (function, line 1135) `static char *sf_header_lines(const struct curl_slist *h, const char *url, const sf_config *local)`
  - `sf_perform_once` (function, line 1188) `static sf_status sf_perform_once(const char *url, const sf_config *cfg, sf_response *out,
       ...`
  - `strcmp` (function, line 1253) `&& strcmp(method, "PATCH") != 0)`
  - `sf_perform` (function, line 1400) `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,
            ...`
  - `sf_get` (function, line 1409) `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)`
  - `sf_post` (function, line 1413) `sf_status sf_post(const char *url, const sf_config *cfg,
                  const void *body, size...`
  - `sf_rcache_clear` (function, line 1443) `void sf_rcache_clear(void)`
  - `sf_rcache_set_backing` (function, line 1454) `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)`
  - `rcache_put_ram` (function, line 1462) `static int rcache_put_ram(const char *from, const char *to, time_t now)`
  - `sf_rcache_put` (function, line 1481) `int sf_rcache_put(const char *from, const char *to, time_t now)`
  - `sf_rcache_get` (function, line 1491) `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)`
  - `hop_drop_header` (function, line 1527) `static int hop_drop_header(sf_hop *h, const char *name)`
  - `hop_to` (function, line 1541) `static sf_status hop_to(sf_hop *h, const char *from, const char *to, const char *method, const sf...`
  - `sf_get_follow` (function, line 1556) `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,
                ...`
  - `get_follow` (function, line 1566) `static sf_status get_follow(sf_hop *hop, const char *url, sf_response *out, int max_redirects)`
  - `ws_ssl_info_cb` (function, line 1632) `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)`
  - `sf_ws_url_check` (function, line 1647) `sf_status sf_ws_url_check(const char *url)`
  - `ws_free` (function, line 1659) `static void ws_free(sf_ws *ws)`
  - `sf_ws_open` (function, line 1668) `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)`
  - `sf_ws_send` (function, line 1728) `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)`
  - `sf_ws_recv` (function, line 1751) `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)`
  - `sf_ws_fd` (function, line 1773) `int sf_ws_fd(const sf_ws *ws)`
  - `sf_ws_close` (function, line 1780) `void sf_ws_close(sf_ws *ws)`
  - `sf_may_resend` (function, line 1791) `int sf_may_resend(int idempotent, int request_sent)`
  - `sf_fallback_policy` (function, line 1795) `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)`
  - `sf_downgrade_of` (function, line 1816) `static int sf_downgrade_of(sf_policy p)`
  - `sf_attempt_get` (function, line 1825) `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,
        ...`
  - `sf_attempt_post` (function, line 1831) `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,
       ...`
  - `sf_navigable` (function, line 1836) `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,
           ...`
  - `sf_get_follow_navigable` (function, line 1858) `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,
            ...`
  - `sf_post_navigable` (function, line 1863) `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,
                  ...`
  - `hop_becomes_get` (function, line 1871) `static int hop_becomes_get(sf_hop *h)`
  - `request_follow` (function, line 1882) `static sf_status request_follow(sf_hop *h, const char *url, const char *method, const void *body,...`
  - `sf_request_navigable` (function, line 1912) `sf_status sf_request_navigable(const char *url, sf_config *cfg, const char *method,
             ...`
  - `module` (function, line 404) `* pure url module (DRY);`
  - `progress` (function, line 490) `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);`
  - `database` (function, line 558) `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...`
  - `group` (function, line 572) `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);`
  - `this` (function, line 604) `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...`
  - `list` (function, line 1026) `* group list (a test forcing a classical KE) is honoured. */ curl_easy_setopt(curl, CURLOPT_SSL_EC_CURVES...`
  - `configuration` (function, line 1303) `* configuration (version, curves, ciphers, verification) matches, and sf_enforce_policy still * runs on the live...`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `SF_COOKIE_HEADER_MAX` (macro, line 132) `#define SF_COOKIE_HEADER_MAX`
  - `SF_GUARD_HOST_MAX` (macro, line 504) `#define SF_GUARD_HOST_MAX`
  - `SF_RCACHE_SLOTS` (macro, line 1429) `#define SF_RCACHE_SLOTS`
  - `SF_RCACHE_TTL_S` (macro, line 1430) `#define SF_RCACHE_TTL_S`
- Depends on: `include/anti_fp.h`, `include/cookie.h`, `include/header_ops.h`, `include/net_guard.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/url.h`, `include/wire_tls.h`, `include/xfer_loop.h`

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

## src/select_menu.c
- Doc: next_record: char *o = b->s + b->n; o++ = (char)('0' + (flags & SM_FLAGS)); put_clean(o, value...
- Layer: utility
- Language: c
- Symbols:
  - `put_clean` (function, line 11) `static void put_clean(char *o, const char *s, size_t n)`
  - `sm_append` (function, line 15) `int sm_append(sm_buf *b, unsigned flags, const char *value, size_t vlen, const char *label, size_...`
  - `next_record` (function, line 40) `static int next_record(const char **p, sm_opt *o)`
  - `sm_parse` (function, line 57) `size_t sm_parse(const char *opts, int visible, sm_opt *out, size_t cap)`
  - `sm_current` (function, line 70) `int sm_current(const char *opts, int choice, sm_opt *out)`
  - `sm_pickable` (function, line 85) `int sm_pickable(const sm_opt *o)`
  - `sm_step` (function, line 87) `int sm_step(const sm_opt *o, size_t n, int from, int dir, size_t steps)`
  - `low` (function, line 100) `static char low(char c)`
  - `sm_type` (function, line 102) `int sm_type(const sm_opt *o, size_t n, int from, const char *prefix, size_t len)`
  - `sm_place` (function, line 117) `int sm_place(double ax, double ay, double aw, double ah, double want_w, size_t n, double row_h,
 ...`
  - `sm_scroll` (function, line 139) `size_t sm_scroll(const sm_box *b, size_t n, size_t first, int row)`
  - `sm_row_at` (function, line 146) `int sm_row_at(const sm_box *b, size_t n, size_t first, double px, double py)`
  - `SEP_VALUE` (macro, line 7) `#define SEP_VALUE`
  - `SEP_LABEL` (macro, line 8) `#define SEP_LABEL`
  - `SM_MAX_BYTES` (macro, line 9) `#define SM_MAX_BYTES`
- Depends on: `include/select_menu.h`


Next: [KB_src_p16.md](KB_src_p16.md)
