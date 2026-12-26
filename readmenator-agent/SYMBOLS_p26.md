# Symbols (page 26 of 41)
Previous: [SYMBOLS_p25.md](SYMBOLS_p25.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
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
| `UA_BOX` | macro | `src/render_doc.c:458` | `#define UA_BOX(id)` |
| `copy_structure` | function | `src/render_doc.c:242` | `static void copy_structure(rd_block *lb, const pv_run *r)` |
| `place` | function | `src/render_doc.c:325` | `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...` |
| `rd_at` | function | `src/render_doc.c:950` | `const rd_block *rd_at(const rd_doc *d, size_t i)` |
| `rd_block_heading_level` | function | `src/render_doc.c:997` | `int rd_block_heading_level(const rd_block *b)` |
| `rd_block_tag` | function | `src/render_doc.c:1008` | `const char *rd_block_tag(const rd_block *b)` |
| `rd_box_at` | function | `src/render_doc.c:959` | `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)` |
| `rd_box_count` | function | `src/render_doc.c:955` | `size_t rd_box_count(const rd_doc *d)` |
| `rd_build` | function | `src/render_doc.c:499` | `rd_status rd_build(const pv_view *view, rdp_caps caps,                    const char *top_level_u...` |
| `rd_canvas_find` | function | `src/render_doc.c:933` | `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)` |
| `rd_cont_at` | function | `src/render_doc.c:978` | `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)` |
| `rd_cont_count` | function | `src/render_doc.c:974` | `size_t rd_cont_count(const rd_doc *d)` |
| `rd_copy_font` | function | `src/render_doc.c:226` | `static int rd_copy_font(rd_block *lb, const pv_run *r)` |
| `rd_count` | function | `src/render_doc.c:946` | `size_t rd_count(const rd_doc *d)` |
| `rd_free` | function | `src/render_doc.c:911` | `void rd_free(rd_doc *d)` |
| `rd_image_fail_label` | function | `src/render_doc.c:1074` | `const char *rd_image_fail_label(img_fail_reason reason)` |
| `rd_image_label` | function | `src/render_doc.c:1063` | `const char *rd_image_label(rdp_img_decision d)` |
| `rd_image_url` | function | `src/render_doc.c:929` | `const char *rd_image_url(const rd_doc *d, const char *url)` |
| `rd_input_invisible` | function | `src/render_doc.c:1059` | `int rd_input_invisible(int input_type)` |
| `rd_input_label` | function | `src/render_doc.c:1038` | `const char *rd_input_label(int input_type)` |
| `rd_kind_name` | function | `src/render_doc.c:983` | `const char *rd_kind_name(rd_kind k)` |
| `rd_link_blank` | function | `src/render_doc.c:942` | `int rd_link_blank(const rd_doc *d, const char *href)` |
| `rd_link_of` | function | `src/render_doc.c:938` | `const char *rd_link_of(const rd_doc *d, dom_node_id node)` |
| `rd_motion` | function | `src/render_doc.c:964` | `const cmo_table *rd_motion(const rd_doc *d)` |
| `rd_motion_show` | function | `src/render_doc.c:968` | `void rd_motion_show(rd_doc *d, const mo_state *s)` |
| `rd_push` | function | `src/render_doc.c:60` | `static int rd_push(rd_doc *d, rd_kind kind, int heading_level, int block_break,                  ...` |
| `rd_push_input` | function | `src/render_doc.c:297` | `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)` |
| `resolve_image_decision` | function | `src/render_doc.c:335` | `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,         ...` |
| `too` | function | `src/render_doc.c:373` | `* that would not fit is cleared too (never truncated-and-fetched). */ static void gate_box_image_...` |
| `ua_box_keep` | function | `src/render_doc.c:391` | `static void ua_box_keep(pv_input_type type, const pv_view *view, size_t i, int *map, pv_box_def *...` |
| `ua_controls` | function | `src/render_doc.c:400` | `static int ua_controls(rd_doc *d, const pv_view *view)` |
| `unset` | function | `src/render_doc.c:871` | `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...` |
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
| `SF_COOKIE_HEADER_MAX` | macro | `src/secure_fetch.c:82` | `#define SF_COOKIE_HEADER_MAX` |
| `SF_GUARD_HOST_MAX` | macro | `src/secure_fetch.c:392` | `#define SF_GUARD_HOST_MAX` |
| `SF_RCACHE_SLOTS` | macro | `src/secure_fetch.c:1354` | `#define SF_RCACHE_SLOTS` |
| `SF_RCACHE_TTL_S` | macro | `src/secure_fetch.c:1355` | `#define SF_RCACHE_TTL_S` |
| `SF_SET_COOKIES_MAX` | macro | `src/secure_fetch.c:511` | `#define SF_SET_COOKIES_MAX` |
| `_POSIX_C_SOURCE` | macro | `src/secure_fetch.c:12` | `#define _POSIX_C_SOURCE` |
| `add_header` | function | `src/secure_fetch.c:816` | `static int add_header(struct curl_slist **h, const char *line)` |
| `add_header_kv` | function | `src/secure_fetch.c:830` | `static int add_header_kv(struct curl_slist **h, const char *name, const char *value)` |
| `body_sink` | struct | `src/secure_fetch.c:369` | `` |
| `cfg` | type_alias | `src/secure_fetch.c:1446` | `typedef struct sf_hop { sf_config cfg;` |
| `ci_index` | function | `src/secure_fetch.c:67` | `static long ci_index(const char *haystack, const char *needle)` |
| `ci_starts_with` | function | `src/secure_fetch.c:55` | `static int ci_starts_with(const char *haystack, const char *prefix)` |
| `circuit_make` | function | `src/secure_fetch.c:89` | `static void circuit_make(void)` |
| `circuit_secret` | function | `src/secure_fetch.c:94` | `static const char *circuit_secret(void)` |
| `configuration` | function | `src/secure_fetch.c:1223` | `* configuration (version, curves, ciphers, verification) matches, and sf_enforce_policy still * runs on the live...` |
| `copy_bounded` | function | `src/secure_fetch.c:433` | `static void copy_bounded(char *dst, size_t dstsz, const char *src)` |
| `copy_checked` | function | `src/secure_fetch.c:227` | `static int copy_checked(char *dst, size_t dstsz, const char *src)` |
| `database` | function | `src/secure_fetch.c:448` | `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...` |
| `fetch_ctx` | struct | `src/secure_fetch.c:394` | `` |
| `get_follow` | function | `src/secure_fetch.c:1500` | `static sf_status get_follow(sf_hop *hop, const char *url, sf_response *out, int max_redirects)` |
| `get_negotiated_group_name` | function | `src/secure_fetch.c:444` | `static const char *get_negotiated_group_name(SSL *ssl)` |
| `group` | function | `src/secure_fetch.c:462` | `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);` |
| `header_cb` | function | `src/secure_fetch.c:527` | `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)` |
| `header_value_clean` | function | `src/secure_fetch.c:133` | `static int header_value_clean(const char *s)` |
| `hop_becomes_get` | function | `src/secure_fetch.c:1815` | `static int hop_becomes_get(sf_hop *h)` |
| `hop_drop_header` | function | `src/secure_fetch.c:1452` | `static int hop_drop_header(sf_hop *h, const char *name)` |
| `hop_to` | function | `src/secure_fetch.c:1466` | `static sf_status hop_to(sf_hop *h, const char *from, const char *to, const char *method, const sf...` |
| `inspect_chain` | function | `src/secure_fetch.c:628` | `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)` |
| `keep_set_cookie` | function | `src/secure_fetch.c:513` | `static void keep_set_cookie(fetch_ctx *ctx, const char *line, size_t n)` |
| `lines_put` | function | `src/secure_fetch.c:1044` | `static void lines_put(char *out, size_t cap, size_t *n, const char *name, const char *value)` |
| `list` | function | `src/secure_fetch.c:942` | `* group list (a test forcing a classical KE) is honoured. */ curl_easy_setopt(curl, CURLOPT_SSL_EC_CURVES...` |
| `module` | function | `src/secure_fetch.c:292` | `* pure url module (DRY);` |
| `name_is_pq_sig` | function | `src/secure_fetch.c:618` | `static int name_is_pq_sig(int pknid)` |
| `progress` | function | `src/secure_fetch.c:378` | `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);` |
| `rcache_put_ram` | function | `src/secure_fetch.c:1387` | `static int rcache_put_ram(const char *from, const char *to, time_t now)` |
| `redirect` | function | `src/secure_fetch.c:991` | `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a      * different orig...` |
| `redirect_key` | function | `src/secure_fetch.c:1493` | `static void redirect_key(const char *url, const sf_config *cfg, char out[SF_MAX_URL])` |
| `refused` | function | `src/secure_fetch.c:686` | `* a private peer is then refused (fail closed). */ static void sf_guard_init(fetch_ctx *ctx, cons...` |
| `request_follow` | function | `src/secure_fetch.c:1826` | `static sf_status request_follow(sf_hop *h, const char *url, const char *method, const void *body,...` |
| `sf_accept_encoding` | function | `src/secure_fetch.c:824` | `static const char *sf_accept_encoding(void)` |
| `sf_accept_language_or_default` | function | `src/secure_fetch.c:143` | `const char *sf_accept_language_or_default(const char *lang)` |
| `sf_add_request_meta` | function | `src/secure_fetch.c:839` | `static int sf_add_request_meta(struct curl_slist **hdrs, const char *url, const sf_config *local,...` |
| `sf_attempt_get` | function | `src/secure_fetch.c:1769` | `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,         ...` |
| `sf_attempt_post` | function | `src/secure_fetch.c:1775` | `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,        ...` |
| `sf_check_chain_policy` | function | `src/secure_fetch.c:186` | `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)` |
| `sf_check_group_is_pq` | function | `src/secure_fetch.c:177` | `sf_status sf_check_group_is_pq(const char *negotiated_group)` |
| `sf_check_tls_version` | function | `src/secure_fetch.c:172` | `sf_status sf_check_tls_version(const char *negotiated_version)` |
| `sf_ci_prefix` | function | `src/secure_fetch.c:299` | `static int sf_ci_prefix(const char *s, const char *p)` |
| `sf_config_default` | function | `src/secure_fetch.c:99` | `sf_config sf_config_default(void)` |
| `sf_document_url` | function | `src/secure_fetch.c:243` | `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)` |
| `sf_downgrade_of` | function | `src/secure_fetch.c:1760` | `static int sf_downgrade_of(sf_policy p)` |
| `sf_enforce_policy` | function | `src/secure_fetch.c:196` | `sf_status sf_enforce_policy(const char *tls_version, const char *group,                          ...` |
| `sf_fallback_policy` | function | `src/secure_fetch.c:1739` | `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)` |
| `sf_get` | function | `src/secure_fetch.c:1334` | `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)` |
| `sf_get_follow` | function | `src/secure_fetch.c:1481` | `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,                 ...` |
| `sf_get_follow_navigable` | function | `src/secure_fetch.c:1802` | `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,             ...` |
| `sf_global_init` | function | `src/secure_fetch.c:76` | `void sf_global_init(void)` |
| `sf_guard_opensocket` | function | `src/secure_fetch.c:713` | `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,                    ...` |
| `sf_guard_prereq` | function | `src/secure_fetch.c:740` | `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,            ...` |
| `sf_header_lines` | function | `src/secure_fetch.c:1051` | `static char *sf_header_lines(const struct curl_slist *h, const char *url, const sf_config *local,...` |
| `sf_header_value` | function | `src/secure_fetch.c:247` | `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)` |
| `sf_hop` | struct | `src/secure_fetch.c:1446` | `` |
| `sf_impersonate_kex_groups` | function | `src/secure_fetch.c:147` | `const char *sf_impersonate_kex_groups(void)` |
| `sf_impersonate_tls13_ciphers` | function | `src/secure_fetch.c:148` | `const char *sf_impersonate_tls13_ciphers(void)` |
| `sf_is_redirect_code` | function | `src/secure_fetch.c:236` | `int sf_is_redirect_code(long http_code)` |
| `sf_may_resend` | function | `src/secure_fetch.c:1735` | `int sf_may_resend(int idempotent, int request_sent)` |
| `sf_navigable` | function | `src/secure_fetch.c:1780` | `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,            ...` |
| `sf_parse_location_header` | function | `src/secure_fetch.c:269` | `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)` |
| `sf_perform` | function | `src/secure_fetch.c:1325` | `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,             ...` |
| `sf_perform_once` | function | `src/secure_fetch.c:1104` | `static sf_status sf_perform_once(const char *url, const sf_config *cfg, sf_response *out,        ...` |
| `sf_post` | function | `src/secure_fetch.c:1338` | `sf_status sf_post(const char *url, const sf_config *cfg,                   const void *body, size...` |
| `sf_post_navigable` | function | `src/secure_fetch.c:1807` | `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,                   ...` |
| `sf_rcache_clear` | function | `src/secure_fetch.c:1368` | `void sf_rcache_clear(void)` |
| `sf_rcache_entry` | struct | `src/secure_fetch.c:1357` | `` |
| `sf_rcache_get` | function | `src/secure_fetch.c:1416` | `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)` |
| `sf_rcache_put` | function | `src/secure_fetch.c:1406` | `int sf_rcache_put(const char *from, const char *to, time_t now)` |
| `sf_rcache_set_backing` | function | `src/secure_fetch.c:1379` | `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)` |
| `sf_request_navigable` | function | `src/secure_fetch.c:1856` | `sf_status sf_request_navigable(const char *url, sf_config *cfg, const char *method,              ...` |
| `sf_resolve_redirect` | function | `src/secure_fetch.c:287` | `sf_status sf_resolve_redirect(const char *base_url, const char *location,                        ...` |
| `sf_response_free` | function | `src/secure_fetch.c:339` | `void sf_response_free(sf_response *resp)` |
| `sf_setup_handle` | function | `src/secure_fetch.c:896` | `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,            ...` |
| `sf_ssl_ctx_cb` | function | `src/secure_fetch.c:878` | `static CURLcode sf_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)` |
| `sf_trace_headers` | function | `src/secure_fetch.c:866` | `static int sf_trace_headers(CURL *h, curl_infotype type, char *data, size_t size, void *u)` |
| `sf_url_is_http` | function | `src/secure_fetch.c:160` | `static int sf_url_is_http(const char *url)` |
| `sf_user_agent_or_default` | function | `src/secure_fetch.c:139` | `const char *sf_user_agent_or_default(const char *ua)` |
| `sf_validate_url` | function | `src/secure_fetch.c:152` | `sf_status sf_validate_url(const char *url)` |
| `sf_ws` | struct | `src/secure_fetch.c:1581` | `` |
| `sf_ws_close` | function | `src/secure_fetch.c:1724` | `void sf_ws_close(sf_ws *ws)` |
| `sf_ws_fd` | function | `src/secure_fetch.c:1717` | `int sf_ws_fd(const sf_ws *ws)` |
| `sf_ws_open` | function | `src/secure_fetch.c:1609` | `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)` |
| `sf_ws_recv` | function | `src/secure_fetch.c:1695` | `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)` |
| `sf_ws_send` | function | `src/secure_fetch.c:1672` | `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)` |
| `sf_ws_url_check` | function | `src/secure_fetch.c:1588` | `sf_status sf_ws_url_check(const char *url)` |
| `sink` | type_alias | `src/secure_fetch.c:393` | `typedef struct fetch_ctx { body_sink sink;` |
| `strcmp` | function | `src/secure_fetch.c:1169` | `&& strcmp(method, "PATCH") != 0)` |
| `this` | function | `src/secure_fetch.c:494` | `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...` |
| `tls_capture` | struct | `src/secure_fetch.c:382` | `` |
| `tls_capture_from_ssl` | function | `src/secure_fetch.c:487` | `static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl)` |
| `tls_capture_try` | function | `src/secure_fetch.c:477` | `static void tls_capture_try(tls_capture *cap)` |
| `top_of` | function | `src/secure_fetch.c:84` | `static const char *top_of(const sf_config *c)` |
| `write_cb` | function | `src/secure_fetch.c:586` | `static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)` |
| `ws_free` | function | `src/secure_fetch.c:1600` | `static void ws_free(sf_ws *ws)` |
| `ws_ssl_info_cb` | function | `src/secure_fetch.c:1573` | `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)` |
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
| `sm_step` | function | `src/select_menu.c:87` | `int sm_step(const sm_opt *o, size_t n, int from, int dir, size_t steps)` |
| `sm_type` | function | `src/select_menu.c:102` | `int sm_type(const sm_opt *o, size_t n, int from, const char *prefix, size_t len)` |
| `CTL_GAP` | macro | `src/settings_page.c:23` | `#define CTL_GAP` |
| `CTL_H` | macro | `src/settings_page.c:22` | `#define CTL_H` |
| `CTL_PAD` | macro | `src/settings_page.c:24` | `#define CTL_PAD` |
| `GAP_CARD` | macro | `src/settings_page.c:18` | `#define GAP_CARD` |
| `HOST_H` | macro | `src/settings_page.c:25` | `#define HOST_H` |
| `MAX_SIZE` | macro | `src/settings_page.c:29` | `#define MAX_SIZE` |
| `NAV_H` | macro | `src/settings_page.c:26` | `#define NAV_H` |
| `NAV_PAD` | macro | `src/settings_page.c:27` | `#define NAV_PAD` |
| `PAD_CARD` | macro | `src/settings_page.c:16` | `#define PAD_CARD` |
| `PAD_CARD_Y` | macro | `src/settings_page.c:17` | `#define PAD_CARD_Y` |
| `PAD_PAGE` | macro | `src/settings_page.c:15` | `#define PAD_PAGE` |
| `RADIO_IND` | macro | `src/settings_page.c:21` | `#define RADIO_IND` |
| `ROW_PAD` | macro | `src/settings_page.c:19` | `#define ROW_PAD` |
| `SEARCH_TOP` | macro | `src/settings_page.c:28` | `#define SEARCH_TOP` |
| `SWITCH_W` | macro | `src/settings_page.c:20` | `#define SWITCH_W` |
| `add` | function | `src/settings_page.c:114` | `static stp_item *add(builder *b, stp_kind k, stp_act act, int arg, stp_rect r)` |
| `build_cat` | function | `src/settings_page.c:504` | `static void build_cat(builder *b, stp_cat c)` |
| `builder` | struct | `src/settings_page.c:98` | `` |
| `button` | function | `src/settings_page.c:248` | `static stp_item *button(builder *b, flow *f, stp_act act, int arg, const char *label)` |
| `cat_about` | function | `src/settings_page.c:472` | `static void cat_about(builder *b)` |
| `cat_extensions` | function | `src/settings_page.c:434` | `static void cat_extensions(builder *b)` |
| `cat_general` | function | `src/settings_page.c:264` | `static void cat_general(builder *b)` |
| `cat_identity` | function | `src/settings_page.c:403` | `static void cat_identity(builder *b)` |
| `cat_info` | struct | `src/settings_page.c:31` | `` |
| `cat_network` | function | `src/settings_page.c:384` | `static void cat_network(builder *b)` |
| `cat_privacy` | function | `src/settings_page.c:349` | `static void cat_privacy(builder *b)` |
| `cat_sites` | function | `src/settings_page.c:299` | `static void cat_sites(builder *b)` |
| `choice` | function | `src/settings_page.c:194` | `static void choice(builder *b, stp_kind k, stp_act act, int arg, int on, const char *label, const...` |
| `close_group` | function | `src/settings_page.c:178` | `static void close_group(builder *b)` |
| `fact` | function | `src/settings_page.c:209` | `static void fact(builder *b, const char *text)` |
| `field` | function | `src/settings_page.c:253` | `static void field(builder *b, stp_field id, const char *label, const char *placeholder)` |
| `flow` | struct | `src/settings_page.c:228` | `` |
| `flow_close` | function | `src/settings_page.c:246` | `static void flow_close(builder *b)` |
| `flow_open` | function | `src/settings_page.c:230` | `static flow flow_open(builder *b)` |
| `flow_put` | function | `src/settings_page.c:235` | `static stp_item *flow_put(builder *b, flow *f, stp_kind k, stp_act act, int arg, double w, const ...` |
| `fold` | function | `src/settings_page.c:128` | `static char fold(char c)` |
| `height_of` | function | `src/settings_page.c:139` | `static double height_of(const builder *b, const char *s, double w, stp_font f)` |
| `match` | function | `src/settings_page.c:130` | `static void match(builder *b, const char *text)` |
| `open_group` | function | `src/settings_page.c:159` | `static void open_group(builder *b, const char *title, const char *hint)` |
| `opt` | function | `src/settings_page.c:205` | `static void opt(builder *b, stp_opt o, const char *label, const char *sub)` |
| `sane` | function | `src/settings_page.c:518` | `static double sane(double v)` |
| `shortcut` | function | `src/settings_page.c:218` | `static void shortcut(builder *b, const char *keys, const char *what)` |
| `stp_build` | function | `src/settings_page.c:520` | `void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout ...` |
| `stp_cat_from_query` | function | `src/settings_page.c:57` | `stp_cat stp_cat_from_query(const char *query)` |
| `stp_cat_name` | function | `src/settings_page.c:45` | `const char *stp_cat_name(stp_cat c)` |
| `stp_cat_title` | function | `src/settings_page.c:49` | `const char *stp_cat_title(stp_cat c)` |
| `stp_find` | function | `src/settings_page.c:590` | `int stp_find(const stp_layout *l, int act, int arg)` |
| `stp_hit` | function | `src/settings_page.c:568` | `const stp_item *stp_hit(const stp_layout *l, double x, double y)` |
| `stp_line_h` | function | `src/settings_page.c:69` | `double stp_line_h(stp_font f)` |
| `stp_list_file` | function | `src/settings_page.c:53` | `const char *stp_list_file(stp_list l)` |
| `stp_step` | function | `src/settings_page.c:579` | `int stp_step(const stp_layout *l, int from, int dir)` |
| `stp_store_url` | function | `src/settings_page.c:426` | `const char *stp_store_url(int store)` |
| `stp_wrap` | function | `src/settings_page.c:78` | `size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len)` |
| `text_row` | function | `src/settings_page.c:149` | `static void text_row(builder *b, stp_kind k, stp_font f, const char *text)` |
| `x` | type_alias | `src/settings_page.c:228` | `typedef struct flow { double x;` |
| `ROL32` | macro | `src/sha2.c:9` | `#define ROL32(x, n)` |
| `ROR32` | macro | `src/sha2.c:8` | `#define ROR32(x, n)` |
| `ROR64` | macro | `src/sha2.c:10` | `#define ROR64(x, n)` |
| `be32` | function | `src/sha2.c:40` | `static uint32_t be32(const uint8_t *p)` |
| `be64` | function | `src/sha2.c:43` | `static uint64_t be64(const uint8_t *p)` |
| `ieq` | function | `src/sha2.c:22` | `static int ieq(const char *a, const char *b)` |
| `pad_tail` | function | `src/sha2.c:49` | `static size_t pad_tail(uint8_t *blk, size_t bs, size_t lenbytes, const uint8_t *tail, size_t tl, ...` |
| `put32` | function | `src/sha2.c:44` | `static void put32(uint8_t *p, uint32_t v)` |
| `put64` | function | `src/sha2.c:45` | `static void put64(uint8_t *p, uint64_t v)` |
| `sha1_block` | function | `src/sha2.c:61` | `static void sha1_block(uint32_t h[5], const uint8_t *p)` |
| `sha256_block` | function | `src/sha2.c:88` | `static void sha256_block(uint32_t h[8], const uint8_t *p)` |
| `sha512_block` | function | `src/sha2.c:131` | `static void sha512_block(uint64_t h[8], const uint8_t *p)` |
| `sha_alg_from_name` | function | `src/sha2.c:31` | `int sha_alg_from_name(const char *name, sha_alg *out)` |
| `sha_digest` | function | `src/sha2.c:152` | `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out)` |
| `sha_digest_len` | function | `src/sha2.c:12` | `size_t sha_digest_len(sha_alg alg)` |
| `shc_acquire` | function | `src/sheet_cache.c:180` | `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)` |
| `shc_cache` | struct | `src/sheet_cache.c:31` | `` |
| `shc_css` | function | `src/sheet_cache.c:110` | `const css_sheet *shc_css(const shc_sheet *s)` |
| `shc_current` | function | `src/sheet_cache.c:114` | `const css_sheet *shc_current(const shc_cache *c)` |
| `shc_current_text` | function | `src/sheet_cache.c:118` | `const char *shc_current_text(const shc_cache *c, size_t *len)` |
| `shc_dup` | function | `src/sheet_cache.c:74` | `static char *shc_dup(const char *src, size_t len)` |
| `shc_free` | function | `src/sheet_cache.c:104` | `void shc_free(shc_cache *c)` |
| `shc_key_matches` | function | `src/sheet_cache.c:130` | `static int shc_key_matches(const shc_sheet *s, const shc_key *k)` |
| `shc_key_store` | function | `src/sheet_cache.c:152` | `static int shc_key_store(shc_sheet *s, const shc_key *k)` |
| `shc_new` | function | `src/sheet_cache.c:92` | `shc_cache *shc_new(size_t max_text_bytes)` |
| `shc_probe` | struct | `src/sheet_cache.c:41` | `` |
| `shc_probe_match` | function | `src/sheet_cache.c:49` | `static int shc_probe_match(void *ctx, const struct css_sel *sel)` |
| `shc_queries_free` | function | `src/sheet_cache.c:69` | `static void shc_queries_free(shc_query *q, size_t n)` |
| `shc_query` | struct | `src/sheet_cache.c:12` | `` |
| `shc_release` | function | `src/sheet_cache.c:99` | `void shc_release(shc_sheet *s)` |
| `shc_set_clock` | function | `src/sheet_cache.c:176` | `void shc_set_clock(shc_cache *c, uint64_t (*now_us)(void))` |
| `shc_sheet` | struct | `src/sheet_cache.c:17` | `` |
| `shc_sheet_destroy` | function | `src/sheet_cache.c:83` | `static void shc_sheet_destroy(shc_sheet *s)` |
| `shc_stats_get` | function | `src/sheet_cache.c:124` | `void shc_stats_get(const shc_cache *c, shc_stats *out)` |
| `build` | function | `src/shims/clone.js:163` | `` |
| `clone` | function | `src/shims/clone.js:63` | `` |
| `copy` | function | `src/shims/clone.js:70` | `` |
| `fail` | function | `src/shims/clone.js:8` | `` |
| `json` | function | `src/shims/clone.js:114` | `` |
| `kind` | function | `src/shims/clone.js:40` | `` |
| `of` | class | `src/shims/clone.js:11` | `` |
| `plain` | function | `src/shims/clone.js:12` | `` |
| `platform` | function | `src/shims/clone.js:24` | `` |
| `put` | function | `src/shims/clone.js:69` | `` |
| `set` | function | `src/shims/clone.js:160` | `` |
| `transfers` | function | `src/shims/clone.js:49` | `` |
| `DOMPoint` | class | `src/shims/dom_more.js:70` | `` |
| `DOMPointReadOnly` | class | `src/shims/dom_more.js:64` | `` |
| `VideoPlaybackQuality` | class | `src/shims/dom_more.js:32` | `` |
| `attr` | function | `src/shims/dom_more.js:7` | `` |
| `caretRangeFromPoint` | method | `src/shims/dom_more.js:49` | `` |
| `constructor` | method | `src/shims/dom_more.js:33` | `` |
| `constructor` | method | `src/shims/dom_more.js:65` | `` |
| `creationTime` | method | `src/shims/dom_more.js:34` | `` |
| `defaultMuted` | method | `src/shims/dom_more.js:42` | `` |
| `fastSeek` | method | `src/shims/dom_more.js:41` | `` |
| `fromPoint` | method | `src/shims/dom_more.js:66` | `` |
| `high` | method | `src/shims/dom_more.js:17` | `` |
| `list` | function | `src/shims/dom_more.js:9` | `` |
| `low` | method | `src/shims/dom_more.js:16` | `` |
| `matrixTransform` | method | `src/shims/dom_more.js:67` | `` |
| `max` | method | `src/shims/dom_more.js:14` | `` |
| `mediaKeys` | method | `src/shims/dom_more.js:44` | `` |
| `min` | method | `src/shims/dom_more.js:13` | `` |
| `moveBefore` | method | `src/shims/dom_more.js:56` | `` |
| `num` | function | `src/shims/dom_more.js:6` | `` |
| `optimum` | method | `src/shims/dom_more.js:18` | `` |
| `preservesPitch` | method | `src/shims/dom_more.js:43` | `` |
| `read` | function | `src/shims/dom_more.js:116` | `` |
| `replaceChildren` | method | `src/shims/dom_more.js:55` | `` |
| `setNum` | function | `src/shims/dom_more.js:8` | `` |
| `toJSON` | method | `src/shims/dom_more.js:68` | `` |
| `value` | method | `src/shims/dom_more.js:15` | `` |
| `#again` | method | `src/shims/event_source.js:11` | `` |
| `#fail` | method | `src/shims/event_source.js:10` | `` |
| `#feed` | method | `src/shims/event_source.js:18` | `` |
| `#open` | method | `src/shims/event_source.js:12` | `` |
| `EventSource` | class | `src/shims/event_source.js:7` | `` |
| `constructor` | method | `src/shims/event_source.js:8` | `` |
| `url` | method | `src/shims/event_source.js:9` | `` |
| `FontFace` | class | `src/shims/font_face.js:42` | `` |
| `FontFaceSet` | class | `src/shims/font_face.js:102` | `` |
| `add` | method | `src/shims/font_face.js:104` | `` |
| `check` | method | `src/shims/font_face.js:126` | `` |
| `clean` | function | `src/shims/font_face.js:17` | `` |
| `clear` | method | `src/shims/font_face.js:116` | `` |
| `constructor` | method | `src/shims/font_face.js:43` | `` |
| `constructor` | method | `src/shims/font_face.js:103` | `` |
| `delete` | method | `src/shims/font_face.js:115` | `` |
| `embedded` | function | `src/shims/font_face.js:32` | `` |
| `entries` | method | `src/shims/font_face.js:119` | `` |
| `family` | method | `src/shims/font_face.js:59` | `` |
| `family` | method | `src/shims/font_face.js:60` | `` |
| `fire` | function | `src/shims/font_face.js:137` | `` |
| `forEach` | method | `src/shims/font_face.js:122` | `` |
| `has` | method | `src/shims/font_face.js:117` | `` |
| `keys` | method | `src/shims/font_face.js:120` | `` |
| `load` | method | `src/shims/font_face.js:63` | `` |
| `load` | method | `src/shims/font_face.js:127` | `` |
| `loaded` | method | `src/shims/font_face.js:62` | `` |
| `loading` | method | `src/shims/font_face.js:139` | `` |
| `named` | function | `src/shims/font_face.js:130` | `` |
| `ready` | method | `src/shims/font_face.js:124` | `` |
| `reset` | function | `src/shims/font_face.js:99` | `` |
| `rule` | function | `src/shims/font_face.js:88` | `` |
| `settle` | function | `src/shims/font_face.js:83` | `` |

Next: [SYMBOLS_p27.md](SYMBOLS_p27.md)
