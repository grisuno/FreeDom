# Symbols (page 17 of 27)
Previous: [SYMBOLS_p16.md](SYMBOLS_p16.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `li_is_list_item` | function | `src/pv_inline.c:404` | `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet,                            ...` |
| `margins` | function | `src/pv_inline.c:1057` | `* margins (boxdef_from_style) and the painter applies them when                          * it ope...` |
| `media_has_source` | function | `src/pv_inline.c:560` | `int media_has_source(const lxb_dom_node_t *n)` |
| `mono_generic_size` | function | `src/pv_inline.c:38` | `void mono_generic_size(const pv_text_ext *ext, int *font_scale)` |
| `node_tag` | function | `src/pv_inline.c:744` | `&& node_tag(p) != LXB_TAG_TD && node_tag(p) != LXB_TAG_TH && is_inline_level_style(t, cs);` |
| `opens` | function | `src/pv_inline.c:961` | `* painter applies it when the box opens (band/shared context) — seeding              * it onto ru...` |
| `outermost` | function | `src/pv_inline.c:902` | `* nearest IS the outermost (single-level float, old path). */ cont->float_oid = container_id(float_reg, p);` |
| `parse_dim` | function | `src/pv_inline.c:1535` | `int parse_dim(const lxb_char_t *s, size_t len)` |
| `pv_element_has_before` | function | `src/pv_inline.c:481` | `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,                             ...` |
| `pv_frame_marked` | function | `src/pv_inline.c:1526` | `int pv_frame_marked(const lxb_dom_node_t *n)` |
| `resolve_context` | function | `src/pv_inline.c:579` | `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                        ...` |
| `row_lone_float_side` | function | `src/pv_inline.c:120` | `static int row_lone_float_side(const lxb_dom_node_t *p, const css_sheet *sheet,                  ...` |
| `stops_decoration` | function | `src/pv_inline.c:352` | `static int stops_decoration(const lxb_dom_node_t *p, const css_style *cs,                        ...` |
| `subtree_has_own_text` | function | `src/pv_inline.c:500` | `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                    ...` |
| `walk` | function | `src/pv_inline.c:1315` | `* far on this walk (they are all inside this element). */                          /* The innermo...` |
| `URL` | function | `src/pv_live.c:1051` | `* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);` |
| `_POSIX_C_SOURCE` | macro | `src/pv_live.c:5` | `#define _POSIX_C_SOURCE` |
| `block` | function | `src/pv_live.c:1347` | `* block (Gecko): it never resolves as its own block here. */ int opens_line = block != n && (pending_break \|\| block...` |
| `block_id` | function | `src/pv_live.c:909` | `* box block_id (spec/float.md §7d, slashdot rail): without an * anchor the layout layer cannot position it and it...` |
| `content` | function | `src/pv_live.c:1120` | `* gate is the SAME as for elements with content (is_block_like + * css_has_boxdeco): whether a box exists is decided...` |
| `control` | function | `src/pv_live.c:446` | `* caret_color tints the caret of the focused control (2026-07-10). */ pv_set_text_ext(v, &ctl_ext);` |
| `downstream` | function | `src/pv_live.c:797` | `* downstream (rp_evaluate rejects it). A bare <img> * with nothing to show keeps the old skip. */ const css_style...` |
| `engine` | function | `src/pv_live.c:1700` | `* layout engine (contiguous item gather) drops every cell onto its own row and          * a 2-col...` |
| `flow` | function | `src/pv_live.c:1569` | `* it is removed from flow (CSS 2.1 9.7), so neither a block change nor * a pending break may flush the band through...` |
| `height` | function | `src/pv_live.c:724` | `* times its height (jkanime's donghuas/ovas panes). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);` |
| `inside` | function | `src/pv_live.c:126` | `* page inside (the top one collapses with the first child's margin), so a * margin-only body stays box-less. */...` |
| `it` | function | `src/pv_live.c:765` | `* pipeline never fetches it (render_doc/the painter look the frame up). */ int fr = snprintf(frame_src, sizeof...` |
| `line` | function | `src/pv_live.c:1709` | `* to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);` |
| `pv_build_live` | function | `src/pv_live.c:10` | `pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader,                      ...` |
| `px` | function | `src/pv_live.c:639` | `* the viewBox extent for intrinsic px (slashdot social-icon balloon). */                 if (iw <...` |
| `url` | function | `src/pv_live.c:35` | `* fetches and drops url()/@-rules). A NULL sheet is treated as empty by the css * module, so OOM here degrades to...` |
| `would` | function | `src/pv_live.c:1522` | `* one its text would (bg), like the element's own text. */ pv_set_bgcolor(v, bg);` |
| `_POSIX_C_SOURCE` | macro | `src/pv_media.c:6` | `#define _POSIX_C_SOURCE` |
| `acquire_page_sheet` | function | `src/pv_media.c:271` | `shc_sheet *acquire_page_sheet(lxb_dom_node_t *root, const char *extern_css,                      ...` |
| `ascii_ieq` | function | `src/pv_media.c:317` | `static int ascii_ieq(const char *s, const char *lit)` |
| `attr_dup` | function | `src/pv_media.c:329` | `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen)` |
| `attributes` | function | `src/pv_media.c:224` | `* carries those attributes (spec/css.md, "Root matcher"). */ int root_els_match(void *ctx, const ...` |
| `classify_input` | function | `src/pv_media.c:411` | `pv_input_type classify_input(const char *type)` |
| `collect_text` | function | `src/pv_media.c:387` | `char *collect_text(const lxb_dom_node_t *el)` |
| `dimensions` | function | `src/pv_media.c:156` | `* viewport dimensions (data: inline detection, <picture> <source> scanning). */ void srcset_first...` |
| `find_body` | function | `src/pv_media.c:188` | `lxb_dom_node_t *find_body(lxb_dom_node_t *root)` |
| `find_root_els` | function | `src/pv_media.c:195` | `pv_root_els find_root_els(lxb_dom_node_t *root)` |
| `form_for` | function | `src/pv_media.c:358` | `int form_for(const form_table *ft, const lxb_dom_node_t *n,                     const lxb_dom_nod...` |
| `forms_add` | function | `src/pv_media.c:338` | `int forms_add(form_table *ft, const lxb_dom_node_t *node)` |
| `forms_free` | function | `src/pv_media.c:310` | `void forms_free(form_table *ft)` |
| `present` | function | `src/pv_media.c:15` | `* when no width descriptors are present (density-only or bare URLs). */ void srcset_best_url(cons...` |
| `root_style_dup` | function | `src/pv_media.c:208` | `char *root_style_dup(const pv_root_els *roots)` |
| `srcset_slot_width` | function | `src/pv_media.c:110` | `int srcset_slot_width(const lxb_char_t *sizes, size_t slen,                               int vie...` |
| `string` | function | `src/pv_media.c:235` | `* Returns a heap string (caller frees) or NULL when neither carries a class —  * NULL simply mean...` |
| `under_unrendered` | function | `src/pv_media.c:374` | `static int under_unrendered(const lxb_dom_node_t *n, const lxb_dom_node_t *el)` |
| `_POSIX_C_SOURCE` | macro | `src/pv_style.c:6` | `#define _POSIX_C_SOURCE` |
| `box_reg_id_ex` | function | `src/pv_style.c:737` | `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,                ...` |
| `builder` | function | `src/pv_style.c:892` | `* unresolvable in this flat builder (no containing width in hand). box-sizing:border-box  * (the ...` |
| `cached_element_style` | function | `src/pv_style.c:574` | `css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,                    ...` |
| `cached_element_style_ref` | function | `src/pv_style.c:472` | `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,         ...` |
| `cached_pseudo_style` | function | `src/pv_style.c:814` | `css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,                     ...` |
| `clears_floats` | function | `src/pv_style.c:710` | `static int clears_floats(const css_style *cs)` |
| `contains_floats` | function | `src/pv_style.c:715` | `static int contains_floats(const lxb_dom_node_t *node, const css_style *cs,                      ...` |
| `css_replaced_h_fixed` | function | `src/pv_style.c:874` | `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,                          ...` |
| `css_to_fx_justify` | function | `src/pv_style.c:921` | `int css_to_fx_justify(css_justify j)` |
| `css_width_declared` | function | `src/pv_style.c:660` | `static int css_width_declared(const css_style *cs)` |
| `inherited_text_color` | function | `src/pv_style.c:639` | `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,                     ...` |
| `is_inline_container_style` | function | `src/pv_style.c:652` | `int is_inline_container_style(const css_style *cs)` |
| `none` | function | `src/pv_style.c:742` | `* inherited when it declares none (every hamburger bar and divider drawn as * a coloured empty box). A box cannot...` |
| `parent_is_author_container` | function | `src/pv_style.c:667` | `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,               ...` |
| `pseudo_inline_box` | function | `src/pv_style.c:20` | `int pseudo_inline_box(const css_style *ps)` |
| `pseudo_is_block` | function | `src/pv_style.c:38` | `int pseudo_is_block(const css_style *ps)` |
| `pseudo_is_oof` | function | `src/pv_style.c:11` | `int pseudo_is_oof(const css_style *ps)` |
| `pseudo_key` | function | `src/pv_style.c:44` | `const void *pseudo_key(const lxb_dom_node_t *el, int which)` |
| `pv_apply_pres_hints` | function | `src/pv_style.c:310` | `static void pv_apply_pres_hints(lxb_dom_element_t *el, css_style *cs)` |
| `pv_cache_find` | function | `src/pv_style.c:134` | `static long pv_cache_find(const pv_style_cache *cache, const lxb_dom_node_t *node)` |
| `pv_cache_put` | function | `src/pv_style.c:154` | `static void pv_cache_put(pv_style_cache *cache, const lxb_dom_node_t *node,                      ...` |
| `pv_cache_reindex` | function | `src/pv_style.c:56` | `static void pv_cache_reindex(pv_style_cache *c)` |
| `pv_cached_font_px` | function | `src/pv_style.c:149` | `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node)` |
| `pv_cell_table` | function | `src/pv_style.c:294` | `static lxb_dom_element_t *pv_cell_table(lxb_dom_element_t *el)` |
| `pv_cq_push` | function | `src/pv_style.c:227` | `static const cmq_container *pv_cq_push(pv_style_cache *cache, const lxb_dom_node_t *node,        ...` |
| `pv_hint_attr` | function | `src/pv_style.c:273` | `static const char *pv_hint_attr(void *ctx, const char *name, size_t *len)` |
| `pv_parent_element` | function | `src/pv_style.c:266` | `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el)` |
| `pv_ptr_hash` | function | `src/pv_style.c:48` | `static size_t pv_ptr_hash(const void *p)` |
| `pv_resolve_block_sizes` | function | `src/pv_style.c:390` | `static pv_def_h pv_resolve_block_sizes(css_style *cs, pv_def_h in)` |
| `pv_style_cache_free` | function | `src/pv_style.c:88` | `void pv_style_cache_free(pv_style_cache *c)` |
| `pv_style_cache_init` | function | `src/pv_style.c:66` | `int pv_style_cache_init(pv_style_cache *c)` |
| `pv_style_cache_reserve` | function | `src/pv_style.c:109` | `void pv_style_cache_reserve(pv_style_cache *c, size_t n)` |
| `pv_var_push` | function | `src/pv_style.c:204` | `static const cvr_chain *pv_var_push(pv_style_cache *cache, cvr_table *own,                       ...` |
| `settle_current_color` | function | `src/pv_style.c:698` | `static void settle_current_color(pv_box_def *d, const lxb_dom_node_t *node,                      ...` |
| `size` | function | `src/pv_style.c:852` | `* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */ void apply_css_...` |
| `subtree_is_oof` | function | `src/pv_style.c:832` | `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,                           pv...` |
| `pv_svg_markup` | function | `src/pv_svg_markup.c:117` | `char *pv_svg_markup(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache,      ...` |
| `svm_buf` | struct | `src/pv_svg_markup.c:16` | `` |
| `svm_escaped` | function | `src/pv_svg_markup.c:41` | `static void svm_escaped(svm_buf *o, const lxb_char_t *s, size_t n, int attr)` |
| `svm_node` | function | `src/pv_svg_markup.c:69` | `static void svm_node(svm_buf *o, const lxb_dom_node_t *n, int root, int depth,                   ...` |
| `svm_paint` | function | `src/pv_svg_markup.c:60` | `static void svm_paint(svm_buf *o, const char *name, int v)` |
| `svm_put` | function | `src/pv_svg_markup.c:22` | `static void svm_put(svm_buf *o, const char *s, size_t n)` |
| `svm_puts` | function | `src/pv_svg_markup.c:38` | `static void svm_puts(svm_buf *o, const char *s)` |
| `place` | function | `src/render_doc.c:257` | `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...` |
| `rd_at` | function | `src/render_doc.c:810` | `const rd_block *rd_at(const rd_doc *d, size_t i)` |
| `rd_block_heading_level` | function | `src/render_doc.c:847` | `int rd_block_heading_level(const rd_block *b)` |
| `rd_block_tag` | function | `src/render_doc.c:858` | `const char *rd_block_tag(const rd_block *b)` |
| `rd_box_at` | function | `src/render_doc.c:819` | `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)` |
| `rd_box_count` | function | `src/render_doc.c:815` | `size_t rd_box_count(const rd_doc *d)` |
| `rd_build` | function | `src/render_doc.c:313` | `rd_status rd_build(const pv_view *view, rdp_caps caps,                    const char *top_level_u...` |
| `rd_canvas_find` | function | `src/render_doc.c:801` | `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)` |
| `rd_cont_at` | function | `src/render_doc.c:828` | `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)` |
| `rd_cont_count` | function | `src/render_doc.c:824` | `size_t rd_cont_count(const rd_doc *d)` |
| `rd_copy_font` | function | `src/render_doc.c:217` | `static int rd_copy_font(rd_block *lb, const pv_run *r)` |
| `rd_count` | function | `src/render_doc.c:806` | `size_t rd_count(const rd_doc *d)` |
| `rd_free` | function | `src/render_doc.c:783` | `void rd_free(rd_doc *d)` |
| `rd_image_fail_label` | function | `src/render_doc.c:924` | `const char *rd_image_fail_label(img_fail_reason reason)` |
| `rd_image_label` | function | `src/render_doc.c:913` | `const char *rd_image_label(rdp_img_decision d)` |
| `rd_input_invisible` | function | `src/render_doc.c:909` | `int rd_input_invisible(int input_type)` |
| `rd_input_label` | function | `src/render_doc.c:889` | `const char *rd_input_label(int input_type)` |
| `rd_kind_name` | function | `src/render_doc.c:833` | `const char *rd_kind_name(rd_kind k)` |
| `rd_push` | function | `src/render_doc.c:60` | `static int rd_push(rd_doc *d, rd_kind kind, int heading_level, int block_break,                  ...` |
| `rd_push_input` | function | `src/render_doc.c:229` | `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)` |
| `resolve_image_decision` | function | `src/render_doc.c:267` | `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,         ...` |
| `too` | function | `src/render_doc.c:301` | `* that would not fit is cleared too (never truncated-and-fetched). */ static void gate_box_image_...` |
| `unset` | function | `src/render_doc.c:745` | `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...` |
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
| `rp_host_of` | function | `src/request_policy.c:76` | `int rp_host_of(const char *url, char *out, size_t out_size)` |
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
| `SF_GUARD_HOST_MAX` | macro | `src/secure_fetch.c:532` | `#define SF_GUARD_HOST_MAX` |
| `SF_RCACHE_SLOTS` | macro | `src/secure_fetch.c:1366` | `#define SF_RCACHE_SLOTS` |
| `SF_RCACHE_TTL_S` | macro | `src/secure_fetch.c:1367` | `#define SF_RCACHE_TTL_S` |
| `_POSIX_C_SOURCE` | macro | `src/secure_fetch.c:12` | `#define _POSIX_C_SOURCE` |
| `add_header` | function | `src/secure_fetch.c:933` | `static int add_header(struct curl_slist **h, const char *line)` |
| `add_header_kv` | function | `src/secure_fetch.c:947` | `static int add_header_kv(struct curl_slist **h, const char *name, const char *value)` |
| `body_sink` | struct | `src/secure_fetch.c:509` | `` |
| `ci_index` | function | `src/secure_fetch.c:63` | `static long ci_index(const char *haystack, const char *needle)` |
| `ci_starts_with` | function | `src/secure_fetch.c:51` | `static int ci_starts_with(const char *haystack, const char *prefix)` |
| `configuration` | function | `src/secure_fetch.c:1242` | `* configuration (version, curves, ciphers, verification) matches, and sf_enforce_policy still * runs on the live...` |
| `copy_bounded` | function | `src/secure_fetch.c:569` | `static void copy_bounded(char *dst, size_t dstsz, const char *src)` |
| `copy_checked` | function | `src/secure_fetch.c:358` | `static int copy_checked(char *dst, size_t dstsz, const char *src)` |
| `database` | function | `src/secure_fetch.c:584` | `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...` |
| `fetch_ctx` | struct | `src/secure_fetch.c:534` | `` |
| `get_negotiated_group_name` | function | `src/secure_fetch.c:580` | `static const char *get_negotiated_group_name(SSL *ssl)` |
| `group` | function | `src/secure_fetch.c:598` | `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);` |
| `header_cb` | function | `src/secure_fetch.c:649` | `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)` |
| `header_value_clean` | function | `src/secure_fetch.c:264` | `static int header_value_clean(const char *s)` |
| `inspect_chain` | function | `src/secure_fetch.c:748` | `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)` |
| `list` | function | `src/secure_fetch.c:1047` | `* group list (a test forcing a classical KE) is honoured. */ curl_easy_setopt(curl, CURLOPT_SSL_EC_CURVES...` |
| `module` | function | `src/secure_fetch.c:432` | `* pure url module (DRY);` |
| `name_is_pq_sig` | function | `src/secure_fetch.c:738` | `static int name_is_pq_sig(int pknid)` |
| `progress` | function | `src/secure_fetch.c:518` | `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);` |
| `rcache_put_ram` | function | `src/secure_fetch.c:1399` | `static int rcache_put_ram(const char *from, const char *to, time_t now)` |
| `redirect` | function | `src/secure_fetch.c:1096` | `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a      * different orig...` |
| `refused` | function | `src/secure_fetch.c:806` | `* a private peer is then refused (fail closed). */ static void sf_guard_init(fetch_ctx *ctx, cons...` |
| `sf_accept_encoding` | function | `src/secure_fetch.c:941` | `static const char *sf_accept_encoding(void)` |
| `sf_accept_language_or_default` | function | `src/secure_fetch.c:274` | `const char *sf_accept_language_or_default(const char *lang)` |
| `sf_add_request_meta` | function | `src/secure_fetch.c:956` | `static int sf_add_request_meta(struct curl_slist **hdrs, const char *url, const sf_config *local,...` |
| `sf_attempt_get` | function | `src/secure_fetch.c:1721` | `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,         ...` |
| `sf_attempt_post` | function | `src/secure_fetch.c:1727` | `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,        ...` |
| `sf_check_chain_policy` | function | `src/secure_fetch.c:317` | `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)` |
| `sf_check_group_is_pq` | function | `src/secure_fetch.c:308` | `sf_status sf_check_group_is_pq(const char *negotiated_group)` |
| `sf_check_tls_version` | function | `src/secure_fetch.c:303` | `sf_status sf_check_tls_version(const char *negotiated_version)` |
| `sf_ci_prefix` | function | `src/secure_fetch.c:439` | `static int sf_ci_prefix(const char *s, const char *p)` |
| `sf_config_default` | function | `src/secure_fetch.c:233` | `sf_config sf_config_default(void)` |
| `sf_cookie_header_for` | function | `src/secure_fetch.c:183` | `size_t sf_cookie_header_for(const char *url, char *out, size_t outsz)` |
| `sf_cookie_line_matches` | function | `src/secure_fetch.c:113` | `int sf_cookie_line_matches(const char *line, const char *host, const char *path,                 ...` |
| `sf_cookie_put` | function | `src/secure_fetch.c:212` | `void sf_cookie_put(const char *url, const char *namevalue)` |
| `sf_document_url` | function | `src/secure_fetch.c:374` | `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)` |
| `sf_downgrade_of` | function | `src/secure_fetch.c:1712` | `static int sf_downgrade_of(sf_policy p)` |
| `sf_enforce_policy` | function | `src/secure_fetch.c:327` | `sf_status sf_enforce_policy(const char *tls_version, const char *group,                          ...` |
| `sf_fallback_policy` | function | `src/secure_fetch.c:1691` | `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)` |
| `sf_get` | function | `src/secure_fetch.c:1346` | `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)` |
| `sf_get_follow` | function | `src/secure_fetch.c:1457` | `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,                 ...` |
| `sf_get_follow_navigable` | function | `src/secure_fetch.c:1754` | `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,             ...` |
| `sf_global_init` | function | `src/secure_fetch.c:92` | `void sf_global_init(void)` |
| `sf_guard_opensocket` | function | `src/secure_fetch.c:833` | `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,                    ...` |
| `sf_guard_prereq` | function | `src/secure_fetch.c:860` | `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,            ...` |
| `sf_header_value` | function | `src/secure_fetch.c:387` | `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)` |
| `sf_impersonate_kex_groups` | function | `src/secure_fetch.c:278` | `const char *sf_impersonate_kex_groups(void)` |
| `sf_impersonate_tls13_ciphers` | function | `src/secure_fetch.c:279` | `const char *sf_impersonate_tls13_ciphers(void)` |
| `sf_is_redirect_code` | function | `src/secure_fetch.c:367` | `int sf_is_redirect_code(long http_code)` |
| `sf_may_resend` | function | `src/secure_fetch.c:1687` | `int sf_may_resend(int idempotent, int request_sent)` |
| `sf_navigable` | function | `src/secure_fetch.c:1732` | `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,            ...` |
| `sf_parse_location_header` | function | `src/secure_fetch.c:409` | `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)` |
| `sf_perform` | function | `src/secure_fetch.c:1337` | `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,             ...` |
| `sf_perform_once` | function | `src/secure_fetch.c:1153` | `static sf_status sf_perform_once(const char *url, const sf_config *cfg, sf_response *out,        ...` |
| `sf_post` | function | `src/secure_fetch.c:1350` | `sf_status sf_post(const char *url, const sf_config *cfg,                   const void *body, size...` |
| `sf_post_navigable` | function | `src/secure_fetch.c:1759` | `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,                   ...` |
| `sf_rcache_clear` | function | `src/secure_fetch.c:1380` | `void sf_rcache_clear(void)` |
| `sf_rcache_entry` | struct | `src/secure_fetch.c:1369` | `` |
| `sf_rcache_get` | function | `src/secure_fetch.c:1428` | `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)` |
| `sf_rcache_put` | function | `src/secure_fetch.c:1418` | `int sf_rcache_put(const char *from, const char *to, time_t now)` |
| `sf_rcache_set_backing` | function | `src/secure_fetch.c:1391` | `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)` |
| `sf_resolve_redirect` | function | `src/secure_fetch.c:427` | `sf_status sf_resolve_redirect(const char *base_url, const char *location,                        ...` |
| `sf_response_free` | function | `src/secure_fetch.c:479` | `void sf_response_free(sf_response *resp)` |
| `sf_setup_handle` | function | `src/secure_fetch.c:1011` | `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,            ...` |
| `sf_share_lock` | function | `src/secure_fetch.c:79` | `static void sf_share_lock(CURL *handle, curl_lock_data data,                           curl_lock_...` |
| `sf_share_unlock` | function | `src/secure_fetch.c:85` | `static void sf_share_unlock(CURL *handle, curl_lock_data data, void *userptr)` |
| `sf_ssl_ctx_cb` | function | `src/secure_fetch.c:993` | `static CURLcode sf_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)` |
| `sf_trace_headers` | function | `src/secure_fetch.c:981` | `static int sf_trace_headers(CURL *h, curl_infotype type, char *data, size_t size, void *u)` |
| `sf_url_host_path` | function | `src/secure_fetch.c:168` | `static int sf_url_host_path(const char *url, char *host, size_t hostsz,                          ...` |
| `sf_url_is_http` | function | `src/secure_fetch.c:291` | `static int sf_url_is_http(const char *url)` |
| `sf_user_agent_or_default` | function | `src/secure_fetch.c:270` | `const char *sf_user_agent_or_default(const char *ua)` |
| `sf_validate_url` | function | `src/secure_fetch.c:283` | `sf_status sf_validate_url(const char *url)` |
| `sf_ws` | struct | `src/secure_fetch.c:1537` | `` |
| `sf_ws_close` | function | `src/secure_fetch.c:1676` | `void sf_ws_close(sf_ws *ws)` |
| `sf_ws_fd` | function | `src/secure_fetch.c:1669` | `int sf_ws_fd(const sf_ws *ws)` |
| `sf_ws_open` | function | `src/secure_fetch.c:1565` | `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)` |
| `sf_ws_recv` | function | `src/secure_fetch.c:1647` | `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)` |
| `sf_ws_send` | function | `src/secure_fetch.c:1624` | `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)` |
| `sf_ws_url_check` | function | `src/secure_fetch.c:1544` | `sf_status sf_ws_url_check(const char *url)` |
| `sink` | type_alias | `src/secure_fetch.c:533` | `typedef struct fetch_ctx { body_sink sink;` |
| `this` | function | `src/secure_fetch.c:630` | `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...` |
| `tls_capture` | struct | `src/secure_fetch.c:522` | `` |
| `tls_capture_from_ssl` | function | `src/secure_fetch.c:623` | `static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl)` |
| `tls_capture_try` | function | `src/secure_fetch.c:613` | `static void tls_capture_try(tls_capture *cap)` |
| `write_cb` | function | `src/secure_fetch.c:706` | `static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)` |
| `ws_free` | function | `src/secure_fetch.c:1556` | `static void ws_free(sf_ws *ws)` |
| `ws_ssl_info_cb` | function | `src/secure_fetch.c:1529` | `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)` |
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
| `STP_KEY_MAX` | macro | `src/settings_page.c:495` | `#define STP_KEY_MAX` |
| `STP_NBOX` | macro | `src/settings_page.c:473` | `#define STP_NBOX` |
| `STP_OK` | macro | `src/settings_page.c:199` | `#define STP_OK` |
| `STP_VAL_MAX` | macro | `src/settings_page.c:496` | `#define STP_VAL_MAX` |
| `box_field` | function | `src/settings_page.c:475` | `static int *box_field(stp_changes *c, unsigned bit)` |
| `checkbox` | function | `src/settings_page.c:209` | `static void checkbox(stp_buf *o, const char *name, int on, const char *label, const char *sub)` |
| `decode` | function | `src/settings_page.c:439` | `static int decode(const char *s, size_t n, char *out, size_t cap)` |
| `hexval` | function | `src/settings_page.c:430` | `static int hexval(char c)` |
| `is_identity_key` | function | `src/settings_page.c:487` | `static int is_identity_key(const char *k)` |
| `is_lower_hex` | function | `src/settings_page.c:98` | `static int is_lower_hex(char c)` |
| `open_form` | function | `src/settings_page.c:202` | `static void open_form(stp_buf *o, const stp_state *s, const char *marker)` |
| `open_section` | function | `src/settings_page.c:224` | `static void open_section(stp_buf *o, const stp_state *s, stp_cat c)` |
| `put` | function | `src/settings_page.c:24` | `static void put(stp_buf *o, const char *s)` |
| `put_esc` | function | `src/settings_page.c:44` | `static void put_esc(stp_buf *o, const char *s)` |
| `putf` | function | `src/settings_page.c:33` | `static void putf(stp_buf *o, const char *fmt, ...)` |
| `radio` | function | `src/settings_page.c:216` | `static void radio(stp_buf *o, const char *name, const char *value, int on, const char *label,    ...` |
| `section_about` | function | `src/settings_page.c:362` | `static void section_about(stp_buf *o, const stp_state *s)` |
| `section_general` | function | `src/settings_page.c:230` | `static void section_general(stp_buf *o, const stp_state *s)` |
| `section_identity` | function | `src/settings_page.c:325` | `static void section_identity(stp_buf *o, const stp_state *s, const idn_config *id)` |
| `section_network` | function | `src/settings_page.c:306` | `static void section_network(stp_buf *o, const stp_state *s)` |
| `section_privacy` | function | `src/settings_page.c:255` | `static void section_privacy(stp_buf *o, const stp_state *s, const idn_config *id)` |
| `stp_box` | struct | `src/settings_page.c:458` | `` |
| `stp_buf` | struct | `src/settings_page.c:18` | `` |
| `stp_cat_from_name` | function | `src/settings_page.c:85` | `stp_cat stp_cat_from_name(const char *name, size_t n)` |
| `stp_cat_info` | struct | `src/settings_page.c:60` | `` |
| `stp_cat_name` | function | `src/settings_page.c:92` | `const char *stp_cat_name(stp_cat c)` |
| `stp_parse` | function | `src/settings_page.c:498` | `void stp_parse(const char *query, const char *token, stp_changes *out)` |
| `stp_render` | function | `src/settings_page.c:389` | `size_t stp_render(const stp_state *s, char *out, size_t cap)` |
| `stp_token_from_bytes` | function | `src/settings_page.c:114` | `void stp_token_from_bytes(const unsigned char bytes[STP_TOKEN_LEN / 2], char out[STP_TOKEN_LEN + 1])` |
| `stp_token_ok` | function | `src/settings_page.c:107` | `int stp_token_ok(const char *a, const char *b)` |
| `text_field` | function | `src/settings_page.c:319` | `static void text_field(stp_buf *o, const char *label, const char *name, const char *value)` |
| `token_shape` | function | `src/settings_page.c:100` | `static int token_shape(const char *t)` |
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
| `shc_acquire` | function | `src/sheet_cache.c:165` | `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)` |
| `shc_cache` | struct | `src/sheet_cache.c:31` | `` |
| `shc_css` | function | `src/sheet_cache.c:109` | `const css_sheet *shc_css(const shc_sheet *s)` |
| `shc_dup` | function | `src/sheet_cache.c:73` | `static char *shc_dup(const char *src, size_t len)` |
| `shc_free` | function | `src/sheet_cache.c:103` | `void shc_free(shc_cache *c)` |
| `shc_key_matches` | function | `src/sheet_cache.c:119` | `static int shc_key_matches(const shc_sheet *s, const shc_key *k)` |
| `shc_key_store` | function | `src/sheet_cache.c:141` | `static int shc_key_store(shc_sheet *s, const shc_key *k)` |
| `shc_new` | function | `src/sheet_cache.c:91` | `shc_cache *shc_new(size_t max_text_bytes)` |
| `shc_probe` | struct | `src/sheet_cache.c:40` | `` |
| `shc_probe_match` | function | `src/sheet_cache.c:48` | `static int shc_probe_match(void *ctx, const struct css_sel *sel)` |
| `shc_queries_free` | function | `src/sheet_cache.c:68` | `static void shc_queries_free(shc_query *q, size_t n)` |
| `shc_query` | struct | `src/sheet_cache.c:12` | `` |
| `shc_release` | function | `src/sheet_cache.c:98` | `void shc_release(shc_sheet *s)` |
| `shc_sheet` | struct | `src/sheet_cache.c:17` | `` |
| `shc_sheet_destroy` | function | `src/sheet_cache.c:82` | `static void shc_sheet_destroy(shc_sheet *s)` |
| `shc_stats_get` | function | `src/sheet_cache.c:113` | `void shc_stats_get(const shc_cache *c, shc_stats *out)` |
| `sms_active` | function | `src/smooth_scroll.c:64` | `int sms_active(const sms_state *s)` |
| `sms_goal` | function | `src/smooth_scroll.c:59` | `double sms_goal(const sms_state *s)` |
| `sms_init` | function | `src/smooth_scroll.c:7` | `void sms_init(sms_state *s, double pos)` |
| `sms_jump` | function | `src/smooth_scroll.c:15` | `void sms_jump(sms_state *s, double pos)` |
| `sms_retarget` | function | `src/smooth_scroll.c:21` | `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms)` |
| `sms_sample` | function | `src/smooth_scroll.c:35` | `double sms_sample(sms_state *s, double now_ms)` |
| `fnv1a` | function | `src/style_set.c:7` | `static uint64_t fnv1a(const char *s, size_t n)` |
| `has_layer` | function | `src/style_set.c:18` | `static int has_layer(const char *s, size_t n)` |
| `lower_ascii` | function | `src/style_set.c:13` | `static int lower_ascii(int c)` |
| `sts_keep_mask` | function | `src/style_set.c:30` | `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep)` |
| `_GNU_SOURCE` | macro | `src/subreq_batch.c:2` | `#define _GNU_SOURCE` |
| `all_done_locked` | function | `src/subreq_batch.c:170` | `static int all_done_locked(const sqb *b)` |
| `batch_destroy` | function | `src/subreq_batch.c:59` | `static void batch_destroy(sqb *b)` |
| `dup_n` | function | `src/subreq_batch.c:38` | `static char *dup_n(const char *s, size_t n)` |
| `job_free` | function | `src/subreq_batch.c:52` | `static void job_free(sqb_job *j)` |
| `job_main` | function | `src/subreq_batch.c:66` | `static void *job_main(void *arg)` |
| `res_clear` | function | `src/subreq_batch.c:47` | `static void res_clear(sqb_res *r)` |
| `sqb` | struct | `src/subreq_batch.c:24` | `` |
| `sqb_abandon` | function | `src/subreq_batch.c:230` | `void sqb_abandon(sqb *b)` |
| `sqb_count` | function | `src/subreq_batch.c:160` | `size_t sqb_count(const sqb *b)` |
| `sqb_free` | function | `src/subreq_batch.c:253` | `void sqb_free(sqb *b)` |
| `sqb_job` | struct | `src/subreq_batch.c:11` | `` |
| `sqb_new` | function | `src/subreq_batch.c:99` | `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx)` |
| `sqb_new_owned` | function | `src/subreq_batch.c:103` | `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *))` |
| `sqb_remove` | function | `src/subreq_batch.c:197` | `void sqb_remove(sqb *b, const size_t *idx, size_t k)` |
| `sqb_reset` | function | `src/subreq_batch.c:223` | `void sqb_reset(sqb *b)` |
| `sqb_result` | function | `src/subreq_batch.c:219` | `const sqb_res *sqb_result(const sqb *b, size_t i)` |
| `sqb_submit` | function | `src/subreq_batch.c:129` | `int sqb_submit(sqb *b, int refused, const sqb_req *req)` |
| `sqb_wait_all` | function | `src/subreq_batch.c:162` | `void sqb_wait_all(sqb *b)` |
| `sqb_wait_ready` | function | `src/subreq_batch.c:175` | `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap)` |
| `svp_alpha` | function | `src/svg_paint.c:31` | `static double svp_alpha(int opacity, int paint_opacity)` |
| `svp_draw` | function | `src/svg_paint.c:139` | `void svp_draw(cairo_t *cr, const sv_image *img,               double x, double y, double w, doubl...` |
| `svp_draw_ex` | function | `src/svg_paint.c:144` | `void svp_draw_ex(cairo_t *cr, const sv_image *img,                  double x, double y, double w,...` |
| `svp_draw_text` | function | `src/svg_paint.c:126` | `static void svp_draw_text(cairo_t *cr, const sv_shape *sh, int current_rgb)` |
| `svp_rect_path` | function | `src/svg_paint.c:38` | `static void svp_rect_path(cairo_t *cr, const sv_shape *sh)` |
| `svp_shape_path` | function | `src/svg_paint.c:73` | `static void svp_shape_path(cairo_t *cr, const sv_image *img, const sv_shape *sh)` |
| `sr_rasterize` | function | `src/svg_raster.c:50` | `img_status sr_rasterize(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `sr_skip_past` | function | `src/svg_raster.c:18` | `static size_t sr_skip_past(const uint8_t *b, size_t i, size_t n, const char *end)` |
| `sr_sniff` | function | `src/svg_raster.c:25` | `int sr_sniff(const uint8_t *bytes, size_t len)` |
| `sr_ws` | function | `src/svg_raster.c:14` | `static int sr_ws(uint8_t c)` |
| `SV_MAX_ATTRS` | macro | `src/svg_render.c:98` | `#define SV_MAX_ATTRS` |
| `SV_MAX_RULES` | macro | `src/svg_render.c:316` | `#define SV_MAX_RULES` |
| `id` | function | `src/svg_render.c:312` | `* one optional class and one optional id (comma lists split);` |
| `point` | function | `src/svg_render.c:746` | `* current point (SVG 8.3.6). */ int had = (prev == 'C' \|\| prev == 'c' \|\| prev == 'S' \|\| prev == 's');` |
| `r` | type_alias | `src/svg_render.c:325` | `typedef struct sv_sheet { sv_rule r[SV_MAX_RULES];` |
| `stroke` | type_alias | `src/svg_render.c:153` | `typedef struct sv_ctx { int fill, stroke;` |
| `sv_apply_decls` | function | `src/svg_render.c:452` | `static void sv_apply_decls(sv_ctx *ctx, const char *st, size_t sl)` |
| `sv_apply_prop` | function | `src/svg_render.c:266` | `static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,                           const...` |
| `sv_arc_to_cubics` | function | `src/svg_render.c:578` | `static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,                             double x0, do...` |
| `sv_attr` | struct | `src/svg_render.c:93` | `` |
| `sv_attr_get` | function | `src/svg_render.c:101` | `static const char *sv_attr_get(const sv_attr *at, size_t nat, const char *name, size_t *len)` |
| `sv_attr_num` | function | `src/svg_render.c:110` | `static double sv_attr_num(const sv_attr *at, size_t nat, const char *name, double dflt)` |
| `sv_collect_text` | function | `src/svg_render.c:915` | `static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap)` |
| `sv_ctx` | struct | `src/svg_render.c:153` | `` |
| `sv_ctx_from_attrs` | function | `src/svg_render.c:464` | `static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat,                        ...` |
| `sv_ctx_from_inline_root` | function | `src/svg_render.c:489` | `static void sv_ctx_from_inline_root(sv_ctx *ctx, const sv_attr *at, size_t nat, const sv_sheet *sh)` |
| `sv_fit` | function | `src/svg_render.c:933` | `void sv_fit(const sv_image *img, double dw, double dh,             double *scale, double *off_x, ...` |
| `sv_flag` | function | `src/svg_render.c:656` | `static int sv_flag(const char *s, size_t n, size_t *i, double *out)` |
| `sv_has_token` | function | `src/svg_render.c:421` | `static int sv_has_token(const char *l, size_t ln, const char *t, size_t tl)` |
| `sv_ident_ch` | function | `src/svg_render.c:331` | `static int sv_ident_ch(char c)` |
| `sv_is_digit` | function | `src/svg_render.c:27` | `static int sv_is_digit(char c)` |
| `sv_is_dropped_element` | function | `src/svg_render.c:825` | `static int sv_is_dropped_element(const char *name, size_t n)` |
| `sv_is_space` | function | `src/svg_render.c:23` | `static int sv_is_space(char c)` |
| `sv_lower` | function | `src/svg_render.c:29` | `static char sv_lower(char c)` |
| `sv_mat_identity` | function | `src/svg_render.c:163` | `static void sv_mat_identity(double *m)` |
| `sv_mat_mul` | function | `src/svg_render.c:168` | `static void sv_mat_mul(const double *a, const double *b, double *out)` |
| `sv_new_seg` | function | `src/svg_render.c:542` | `static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh)` |
| `sv_new_shape` | function | `src/svg_render.c:503` | `static sv_shape *sv_new_shape(sv_image *im, int kind, const sv_ctx *ctx)` |
| `sv_parse` | function | `src/svg_render.c:957` | `sv_status sv_parse(const char *markup, size_t len, sv_image *out)` |
| `sv_parse_ex` | function | `src/svg_render.c:961` | `sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)` |
| `sv_parse_path` | function | `src/svg_render.c:667` | `static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n)` |
| `sv_parse_points` | function | `src/svg_render.c:522` | `static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n)` |
| `sv_parse_root` | function | `src/svg_render.c:965` | `static sv_status sv_parse_root(const char *markup, size_t len, sv_image *out, int root_fill,     ...` |
| `sv_parse_transform` | function | `src/svg_render.c:181` | `static void sv_parse_transform(const char *s, size_t n, double *m)` |
| `sv_rule` | struct | `src/svg_render.c:318` | `` |
| `sv_rule_matches` | function | `src/svg_render.c:432` | `static int sv_rule_matches(const sv_rule *r, const char *name, size_t nl,                        ...` |
| `sv_rule_selector` | function | `src/svg_render.c:337` | `static int sv_rule_selector(const char *s, size_t n, sv_rule *r)` |
| `sv_scan_attrs` | function | `src/svg_render.c:837` | `static void sv_scan_attrs(const char *s, size_t n, size_t *i,                           sv_attr *...` |
| `sv_seg_cubic` | function | `src/svg_render.c:564` | `static int sv_seg_cubic(sv_image *im, sv_shape *sh,                         double x1, double y1,...` |
| `sv_seg_line` | function | `src/svg_render.c:557` | `static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y)` |
| `sv_seg_move` | function | `src/svg_render.c:550` | `static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y)` |
| `sv_sep` | function | `src/svg_render.c:84` | `static void sv_sep(const char *s, size_t n, size_t *i)` |
| `sv_sheet` | struct | `src/svg_render.c:326` | `` |
| `sv_sheet_collect` | function | `src/svg_render.c:404` | `static void sv_sheet_collect(sv_sheet *sh, const char *m, size_t n)` |
| `sv_sheet_parse` | function | `src/svg_render.c:361` | `static void sv_sheet_parse(sv_sheet *sh, const char *s, size_t n)` |
| `sv_skip_subtree` | function | `src/svg_render.c:883` | `static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen)` |
| `sv_span_eq` | function | `src/svg_render.c:34` | `static int sv_span_eq(const char *s, size_t n, const char *lit)` |
| `sv_style_next` | function | `src/svg_render.c:240` | `static int sv_style_next(const char *s, size_t n, size_t *i,                          const char ...` |
| `_GNU_SOURCE` | macro | `src/tab.c:8` | `#define _GNU_SOURCE` |
| `adopt_worker` | function | `src/tab.c:917` | `static tab_status adopt_worker(const tab_spawned *sp, tab **out)` |
| `clip_pm_ok` | function | `src/tab.c:69` | `static int clip_pm_ok(int32_t v)` |
| `column` | function | `src/tab.c:368` | `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...` |
| `exec_worker_child` | function | `src/tab.c:850` | `static void exec_worker_child(int rfd, int wfd)` |
| `fn` | function | `src/tab.c:1221` | `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);` |
| `ignore_sigpipe` | function | `src/tab.c:117` | `void ignore_sigpipe(void)` |
| `io_failure` | function | `src/tab.c:807` | `tab_status io_failure(tab *t)` |
| `layout` | function | `src/tab.c:357` | `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....` |
| `lifeline_forked` | function | `src/tab.c:817` | `static void lifeline_forked(void)` |
| `lifeline_hold` | function | `src/tab.c:835` | `static void lifeline_hold(void)` |
| `lifeline_open` | function | `src/tab.c:821` | `static void lifeline_open(void)` |
| `parse_worker_fd` | function | `src/tab.c:85` | `static int parse_worker_fd(const char *s, int *out)` |
| `rad_len_ok` | function | `src/tab.c:75` | `static int rad_len_ok(int32_t v, int dflt)` |
| `read_console` | function | `src/tab.c:752` | `int read_console(int fd, fb_buffer *out)` |
| `read_field` | function | `src/tab.c:143` | `int read_field(int fd, char **out, size_t *out_len)` |
| `read_view` | function | `src/tab.c:156` | `int read_view(int fd, pv_view **out)` |
| `read_view_raw` | function | `src/tab.c:164` | `static int read_view_raw(int fd, pv_view **out)` |
| `reap_spawned` | function | `src/tab.c:908` | `static void reap_spawned(const tab_spawned *sp, int kill_it)` |
| `send_request` | function | `src/tab.c:797` | `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)` |
| `spawn_worker` | function | `src/tab.c:877` | `static tab_status spawn_worker(tab_spawned *sp)` |
| `tab_batch_fill` | function | `src/tab.c:1305` | `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,      ...` |
| `tab_fetch_one` | function | `src/tab.c:1230` | `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, siz...` |
| `tab_inflight_request_headers` | function | `src/tab.c:1178` | `const char *tab_inflight_request_headers(void)` |
| `tab_last_subreq_stats` | function | `src/tab.c:1085` | `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)` |
| `tab_net_fn_free` | function | `src/tab.c:1298` | `void tab_net_fn_free(void *p)` |
| `tab_note_css_served` | function | `src/tab.c:1253` | `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,  ...` |
| `tab_op_budget_us` | function | `src/tab.c:1249` | `int64_t tab_op_budget_us(const tab *t)` |
| `tab_open` | function | `src/tab.c:968` | `tab_status tab_open(tab **out)` |
| `tab_page_keep_view` | function | `src/tab.c:1069` | `void tab_page_keep_view(tab_page *prev, tab_page *next)` |
| `tab_parse_worker_args` | function | `src/tab.c:97` | `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)` |
| `tab_prewarm` | function | `src/tab.c:939` | `void tab_prewarm(void)` |
| `tab_prewarmed` | function | `src/tab.c:945` | `int tab_prewarmed(void)` |
| `tab_prewarmed_pid` | function | `src/tab.c:952` | `int tab_prewarmed_pid(void)` |
| `tab_read_full` | function | `src/tab.c:41` | `int tab_read_full(int fd, void *buf, size_t n)` |
| `tab_read_subreq_fields` | function | `src/tab.c:1238` | `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,         ...` |
| `tab_refresh_alive` | function | `src/tab.c:124` | `void tab_refresh_alive(tab *t)` |
| `tab_report_final_url` | function | `src/tab.c:1167` | `void tab_report_final_url(const char *url)` |
| `tab_report_response_headers` | function | `src/tab.c:1153` | `void tab_report_response_headers(const char *lines)` |
| `tab_retire_batch` | function | `src/tab.c:1030` | `void tab_retire_batch(tab *t)` |
| `tab_serve_subreq` | function | `src/tab.c:1269` | `int tab_serve_subreq(tab *t, int net_granted, int css_granted)` |
| `tab_set_async_fetcher` | function | `src/tab.c:1041` | `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))` |
| `tab_set_cookies` | function | `src/tab.c:1133` | `void tab_set_cookies(tab *t, const char *cookies)` |
| `tab_set_css_allowed` | function | `src/tab.c:1080` | `void tab_set_css_allowed(tab *t, int allowed)` |
| `tab_set_css_sink` | function | `src/tab.c:1049` | `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)` |
| `tab_set_extensions` | function | `src/tab.c:1122` | `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len)` |
| `tab_set_fetcher` | function | `src/tab.c:1024` | `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)` |

Next: [SYMBOLS_p18.md](SYMBOLS_p18.md)
