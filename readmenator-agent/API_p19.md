# API (page 19 of 22)
Previous: [API_p18.md](API_p18.md)

## src/pv_media.c
Depends on: `src/page_view_internal.h`
- `present` (function) `src/pv_media.c:15` `* when no width descriptors are present (density-only or bare URLs). */
void srcset_best_url(cons...`
- `srcset_slot_width` (function) `src/pv_media.c:110` `int srcset_slot_width(const lxb_char_t *sizes, size_t slen,
                              int vie...` -- Parses a sizes attribute ("(max-width: 600px) 100vw, 50vw") and returns the effective slot width in px for the given...
- `dimensions` (function) `src/pv_media.c:156` `* viewport dimensions (data: inline detection, <picture> <source> scanning). */
void srcset_first...`
- `find_body` (function) `src/pv_media.c:188` `lxb_dom_node_t *find_body(lxb_dom_node_t *root)`
- `find_root_els` (function) `src/pv_media.c:195` `pv_root_els find_root_els(lxb_dom_node_t *root)`
- `root_style_dup` (function) `src/pv_media.c:208` `char *root_style_dup(const pv_root_els *roots)` -- css_media.root_style: <html>'s style attribute as a string.
- `attributes` (function) `src/pv_media.c:224` `* carries those attributes (spec/css.md, "Root matcher"). */
int root_els_match(void *ctx, const ...`
- `string` (function) `src/pv_media.c:235` `* Returns a heap string (caller frees) or NULL when neither carries a class —
 * NULL simply mean...`
- `acquire_page_sheet` (function) `src/pv_media.c:271` `shc_sheet *acquire_page_sheet(lxb_dom_node_t *root, const char *extern_css,
                     ...` -- The page's parsed sheet: collects the CSS text and every other parse input and asks the sheet cache for it (cache ==...
- `forms_free` (function) `src/pv_media.c:310` `void forms_free(form_table *ft)`
- `ascii_ieq` (function) `src/pv_media.c:317` `static int ascii_ieq(const char *s, const char *lit)` -- } free(root_scope); free(root_style); free(style_text); return sh; } void forms_free(form_table *ft) { for (size_t i...
- `attr_dup` (function) `src/pv_media.c:329` `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen)` -- Owned NUL-terminated copy of an attribute value, or NULL when the attribute is * absent.
- `forms_add` (function) `src/pv_media.c:338` `int forms_add(form_table *ft, const lxb_dom_node_t *node)` -- Owned NUL-terminated copy of an attribute value, or NULL when the attribute is * absent.
- `form_for` (function) `src/pv_media.c:358` `int form_for(const form_table *ft, const lxb_dom_node_t *n,
                    const lxb_dom_nod...` -- } lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)node); char *method = attr_dup(el, "method"...
- `under_unrendered` (function) `src/pv_media.c:374` `static int under_unrendered(const lxb_dom_node_t *n, const lxb_dom_node_t *el)` -- Nonzero if a descendant text node sits under a non-rendered element (a <style> or <script> nested in the collected...
- `collect_text` (function) `src/pv_media.c:387` `char *collect_text(const lxb_dom_node_t *el)` -- Concatenates the descendant text of el into an owned NUL-terminated string (the value of a <textarea> / the label of...
- `classify_input` (function) `src/pv_media.c:411` `pv_input_type classify_input(const char *type)`

## src/pv_style.c
Depends on: `src/page_view_internal.h`
- `pseudo_is_oof` (function) `src/pv_style.c:12` `int pseudo_is_oof(const css_style *ps)`
- `pseudo_inline_box` (function) `src/pv_style.c:21` `int pseudo_inline_box(const css_style *ps)` -- A plain inline ::before/::after WITH TEXT that paints a background of its own (the run carries its element's) or...
- `pseudo_is_block` (function) `src/pv_style.c:39` `int pseudo_is_block(const css_style *ps)`
- `pseudo_key` (function) `src/pv_style.c:45` `const void *pseudo_key(const lxb_dom_node_t *el, int which)` -- declared values, so a ::before was neither its own colour nor the heading's weight. void pseudo_text_style(const...
- `pv_ptr_hash` (function) `src/pv_style.c:49` `static size_t pv_ptr_hash(const void *p)`
- `pv_cache_reindex` (function) `src/pv_style.c:57` `static void pv_cache_reindex(pv_style_cache *c)`
- `pv_style_cache_init` (function) `src/pv_style.c:67` `int pv_style_cache_init(pv_style_cache *c)`
- `pv_style_cache_free` (function) `src/pv_style.c:89` `void pv_style_cache_free(pv_style_cache *c)`
- `pv_style_cache_reserve` (function) `src/pv_style.c:110` `void pv_style_cache_reserve(pv_style_cache *c, size_t n)` -- Sizes an EMPTY cache for n elements up front.
- `pv_cache_find` (function) `src/pv_style.c:135` `static long pv_cache_find(const pv_style_cache *cache, const lxb_dom_node_t *node)` -- cch_element_style(el, sheet), memoized in *cache.
- `pv_cached_font_px` (function) `src/pv_style.c:150` `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node)` -- The COMPUTED font-size memoized for `node`, or 0 when it is not in the cache (no cache, or the element's style was...
- `pv_cache_put` (function) `src/pv_style.c:155` `static void pv_cache_put(pv_style_cache *cache, const lxb_dom_node_t *node,
                     ...`
- `pv_var_push` (function) `src/pv_style.c:205` `static const cvr_chain *pv_var_push(pv_style_cache *cache, cvr_table *own,
                      ...` -- Takes ownership of *own (left zeroed) as a new chain node over `parent`. * Returns the node's chain, or `parent`...
- `pv_cq_push` (function) `src/pv_style.c:228` `static const cmq_container *pv_cq_push(pv_style_cache *cache, const lxb_dom_node_t *node,
       ...` -- The scope an element's children see: `parent` unless the element is itself a query container, in which case a new...
- `pv_parent_element` (function) `src/pv_style.c:267` `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el)` -- int bw = (id != DOM_NODE_NONE) ? src->width(src->ctx, id) : -1; if (bw >= 0) n->width_px = (bw > edges) ? bw - edges...
- `pv_hint_attr` (function) `src/pv_style.c:274` `static const char *pv_hint_attr(void *ctx, const char *name, size_t *len)` -- } } cache->cqn[cache->ncqn++] = n; return n; } /* The nearest ancestor that is an element, or NULL at the root....
- `pv_cell_table` (function) `src/pv_style.c:295` `static lxb_dom_element_t *pv_cell_table(lxb_dom_element_t *el)` -- static int pv_centered_by_ancestor(lxb_dom_element_t *el) { lxb_dom_element_t *p = pv_parent_element(el); for (int...
- `pv_apply_pres_hints` (function) `src/pv_style.c:311` `static void pv_apply_pres_hints(lxb_dom_element_t *el, css_style *cs)` -- border-spacing as the table grid's gap (spec/pres_hints.md): never negative, and * none at all in the collapsing...
- `css_width_declared` (function) `src/pv_style.c:391` `static int css_width_declared(const css_style *cs)`
- `attr_type_is` (function) `src/pv_style.c:396` `static int attr_type_is(const char *type, size_t tl, const char *want)`
- `input_face` (function) `src/pv_style.c:403` `static ua_face input_face(lxb_dom_element_t *el, lxb_tag_id_t t)`
- `ua_control_box` (function) `src/pv_style.c:421` `static void ua_control_box(css_style *cs, ua_face face)` -- Firefox's forms.css, filled into whatever the author left undeclared.
- `column_stretches` (function) `src/pv_style.c:456` `static int column_stretches(const css_style *cs)` -- if (*bs[i] == CSS_BST_UNSET && *bw[i] != 0) bs[i] = native ?
- `blockify_column_item` (function) `src/pv_style.c:464` `static void blockify_column_item(lxb_dom_element_t *el, css_style *cs)` -- An item of such a column is blockified (Display 3 2.7) and, with an auto width and no auto margin, as wide as the...
- `ua_fieldset` (function) `src/pv_style.c:483` `static void ua_fieldset(css_style *cs, double font)` -- UA sheet: fieldset { margin: 0 2px; border: 2px groove; padding: .35em .75em .625em } (HTML 15.3.13), side by side *...
- `pv_resolve_block_sizes` (function) `src/pv_style.c:508` `static pv_def_h pv_resolve_block_sizes(css_style *cs, pv_def_h in)`
- `cached_element_style_ref` (function) `src/pv_style.c:590` `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,
        ...` -- The same, returning a pointer to the memoized entry instead of a copy: css_style is ~7 KB, and the ancestor/subtree...
- `cached_element_style` (function) `src/pv_style.c:707` `css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,
                   ...`
- `inherited_text_color` (function) `src/pv_style.c:772` `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,
                    ...` -- The computed `color` of an element: its own declaration, else its nearest ancestor's (`color` inherits). -1 when no...
- `is_inline_container_style` (function) `src/pv_style.c:785` `int is_inline_container_style(const css_style *cs)` -- An inline-level flex/grid container (`inline-flex`, `inline-grid`; CSS Display 3 * section 2): an atom of its line...
- `parent_is_author_container` (function) `src/pv_style.c:796` `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,
              ...` -- The parent element's own display is flex or grid (an AUTHOR container, as opposed * to the anonymous row synthesised...
- `settle_current_color` (function) `src/pv_style.c:827` `static void settle_current_color(pv_box_def *d, const lxb_dom_node_t *node,
                     ...` -- A border, outline or shadow whose colour is undeclared or `currentColor` takes the element's computed `color`...
- `clears_floats` (function) `src/pv_style.c:839` `static int clears_floats(const css_style *cs)`
- `contains_floats` (function) `src/pv_style.c:844` `static int contains_floats(const lxb_dom_node_t *node, const css_style *cs,
                     ...` -- const int width[5] = { d->bord_tw, d->bord_rw, d->bord_bw, d->bord_lw, d->outline_w }; int known = 0, cur = -1; for...
- `box_reg_id_ex` (function) `src/pv_style.c:867` `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
               ...`
- `none` (function) `src/pv_style.c:872` `* inherited when it declares none (every hamburger bar and divider drawn as * a coloured empty box). A box cannot...`
- `cached_pseudo_style` (function) `src/pv_style.c:937` `css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,
                    ...` -- The ::before/::after generated box's style of el (spec/page_view.md "Cajas generadas"): resolved against el's...
- `subtree_is_oof` (function) `src/pv_style.c:957` `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,
                          pv...` -- True iff the element itself is out of flow (position:absolute/fixed) or descends from one.
- `px_or_0` (function) `src/pv_style.c:969` `static int px_or_0(int v)`
- `size` (function) `src/pv_style.c:979` `* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */
void apply_css_...`
- `css_replaced_h_fixed` (function) `src/pv_style.c:1008` `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,
                         ...` -- HTML 15.4.3).
- `builder` (function) `src/pv_style.c:1026` `* unresolvable in this flat builder (no containing width in hand). box-sizing:border-box
 * (the ...`
- `ancestor` (function) `src/pv_style.c:1057` `* box of its nearest positioned ancestor (10.1). Fixed (the viewport) and anything else is indefi...`
- `nearest_ancestor_definite_height` (function) `src/pv_style.c:1094` `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
       ...`
- `parse_pct_attr` (function) `src/pv_style.c:1101` `int parse_pct_attr(const lxb_char_t *s, size_t len)` -- p = p->parent; } } } return 0; } int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t...
- `css_to_fx_justify` (function) `src/pv_style.c:1118` `int css_to_fx_justify(css_justify j)` -- Maps a css_justify (resolved by the css cascade) to a flex_layout fx_justify. * Unset / start / unknown all fall to...

## src/pv_svg_markup.c
Depends on: `src/page_view_internal.h`
- `svm_put` (function) `src/pv_svg_markup.c:22` `static void svm_put(svm_buf *o, const char *s, size_t n)`
- `svm_puts` (function) `src/pv_svg_markup.c:38` `static void svm_puts(svm_buf *o, const char *s)`
- `svm_escaped` (function) `src/pv_svg_markup.c:41` `static void svm_escaped(svm_buf *o, const lxb_char_t *s, size_t n, int attr)` -- while (nc < o->n + n + 1) nc *= 2; char *g = (char *)realloc(o->b, nc); if (g == NULL) { o->bad = 1; return; } o->b...
- `svm_paint` (function) `src/pv_svg_markup.c:62` `static void svm_paint(svm_buf *o, const char *name, int v)`
- `svm_node` (function) `src/pv_svg_markup.c:74` `static void svm_node(svm_buf *o, const lxb_dom_node_t *n, int root, int depth,
                  ...`
- `svm_href_id` (function) `src/pv_svg_markup.c:129` `static const lxb_char_t *svm_href_id(lxb_dom_element_t *el, size_t *n)` -- snprintf(t, sizeof t, " opacity=\"0.%02d\"", cs->opacity); svm_puts(o, t); } } svm_puts(o, ">"); for (const...
- `svm_next` (function) `src/pv_svg_markup.c:139` `static const lxb_dom_node_t *svm_next(const lxb_dom_node_t *n, const lxb_dom_node_t *root)`
- `svm_by_id` (function) `src/pv_svg_markup.c:145` `static const lxb_dom_node_t *svm_by_id(const lxb_dom_node_t *root, const lxb_char_t *id, size_t n)`
- `svm_foreign_defs` (function) `src/pv_svg_markup.c:158` `static void svm_foreign_defs(svm_buf *o, const lxb_dom_node_t *svg, const css_sheet *sheet,
     ...` -- A <use> often names a symbol of ANOTHER <svg> of the page (an icon sprite): those targets travel with the markup...
- `pv_svg_markup` (function) `src/pv_svg_markup.c:182` `char *pv_svg_markup(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache,
     ...`

## src/render_doc.c
Depends on: `include/box_style.h`, `include/css.h`, `include/data_url.h`, `include/render_doc.h`, `include/url.h`, `include/util.h`
- `utf8_sanitized_dup` (function) `src/render_doc.c:28` `static char *utf8_sanitized_dup(const char *s)`
- `rd_push` (function) `src/render_doc.c:60` `static int rd_push(rd_doc *d, rd_kind kind, int heading_level, int block_break,
                 ...` -- Appends one block, taking owned copies of text (required) and href (optional). * Returns 0 on success, -1 on...
- `rd_copy_font` (function) `src/render_doc.c:217` `static int rd_copy_font(rd_block *lb, const pv_run *r)` -- The author font of a run (size, family bucket, @font-face, named list).
- `rd_push_input` (function) `src/render_doc.c:229` `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)` -- Appends an RD_INPUT block, copying text (placeholder/label), the form action * (href), and the control name/value.
- `place` (function) `src/render_doc.c:257` `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...`
- `resolve_image_decision` (function) `src/render_doc.c:267` `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,
        ...` -- Resolves raw_src (possibly relative, or a data: URI) against top_level_url and judges it under the exact same policy...
- `too` (function) `src/render_doc.c:301` `* that would not fit is cleared too (never truncated-and-fetched). */
static void gate_box_image_...`
- `rd_build` (function) `src/render_doc.c:313` `rd_status rd_build(const pv_view *view, rdp_caps caps,
                   const char *top_level_u...`
- `unset` (function) `src/render_doc.c:746` `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...`
- `rd_free` (function) `src/render_doc.c:784` `void rd_free(rd_doc *d)`
- `rd_canvas_find` (function) `src/render_doc.c:802` `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)`
- `rd_link_of` (function) `src/render_doc.c:807` `const char *rd_link_of(const rd_doc *d, dom_node_id node)`
- `rd_count` (function) `src/render_doc.c:811` `size_t rd_count(const rd_doc *d)`
- `rd_at` (function) `src/render_doc.c:815` `const rd_block *rd_at(const rd_doc *d, size_t i)`
- `rd_box_count` (function) `src/render_doc.c:820` `size_t rd_box_count(const rd_doc *d)`
- `rd_box_at` (function) `src/render_doc.c:824` `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)`
- `rd_cont_count` (function) `src/render_doc.c:829` `size_t rd_cont_count(const rd_doc *d)`
- `rd_cont_at` (function) `src/render_doc.c:833` `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)`
- `rd_kind_name` (function) `src/render_doc.c:838` `const char *rd_kind_name(rd_kind k)`
- `rd_block_heading_level` (function) `src/render_doc.c:852` `int rd_block_heading_level(const rd_block *b)`
- `rd_block_tag` (function) `src/render_doc.c:863` `const char *rd_block_tag(const rd_block *b)`
- `rd_input_label` (function) `src/render_doc.c:894` `const char *rd_input_label(int input_type)`
- `rd_input_invisible` (function) `src/render_doc.c:914` `int rd_input_invisible(int input_type)`
- `rd_image_label` (function) `src/render_doc.c:918` `const char *rd_image_label(rdp_img_decision d)`
- `rd_image_fail_label` (function) `src/render_doc.c:929` `const char *rd_image_fail_label(img_fail_reason reason)`

## src/render_policy.c
Depends on: `include/data_url.h`, `include/render_policy.h`, `include/request_policy.h`
- `rdp_caps_safe` (function) `src/render_policy.c:17` `rdp_caps rdp_caps_safe(void)`
- `rdp_is_tracking_pixel` (function) `src/render_policy.c:22` `int rdp_is_tracking_pixel(int w, int h)`
- `rdp_image_decision` (function) `src/render_policy.c:28` `rdp_img_decision rdp_image_decision(rdp_caps caps,
                                    const char...`
- `rdp_img_reason` (function) `src/render_policy.c:60` `const char *rdp_img_reason(rdp_img_decision d)`
- `rdp_images_warning` (function) `src/render_policy.c:71` `const char *rdp_images_warning(void)`

## src/renderer.c
Depends on: `include/html_parse.h`, `include/os_sandbox.h`, `include/renderer.h`, `include/util.h`
- `child_render` (function) `src/renderer.c:25` `static void child_render(int wfd, const char *html, size_t len)`
- `write_full` (function) `src/renderer.c:40` `&& write_full(wfd, &tl, sizeof tl) == 0 && (tl == 0 || write_full(wfd, title, tl) == 0) && write_full(wfd, &xl...`
- `read_field` (function) `src/renderer.c:53` `static int read_field(int fd, char **out, size_t *out_len)`
- `rd_render_html` (function) `src/renderer.c:70` `rd_status rd_render_html(const char *html, size_t len, rd_result *out)`
- `rd_result_free` (function) `src/renderer.c:120` `void rd_result_free(rd_result *out)`

## src/req_meta.c
Depends on: `include/req_meta.h`, `include/request_policy.h`
- `rqm_accept` (function) `src/req_meta.c:36` `const char *rqm_accept(rqm_dest d)`
- `rqm_dest_token` (function) `src/req_meta.c:37` `const char *rqm_dest_token(rqm_dest d)`
- `rqm_mode` (function) `src/req_meta.c:38` `const char *rqm_mode(rqm_dest d)`
- `rqm_priority` (function) `src/req_meta.c:39` `const char *rqm_priority(rqm_dest d)`
- `rqm_dest_line` (function) `src/req_meta.c:40` `const char *rqm_dest_line(rqm_dest d)`
- `rqm_is_navigation` (function) `src/req_meta.c:41` `int rqm_is_navigation(rqm_dest d)`
- `authority_of` (function) `src/req_meta.c:44` `static int authority_of(const char *url, const char **scheme, const char **a, const char **b)` -- }; static const struct dest_row *row_of(rqm_dest d) { return &ROWS[((unsigned)d < (unsigned)RQM_DEST_COUNT) ? d...
- `rqm_origin_of` (function) `src/req_meta.c:61` `int rqm_origin_of(const char *url, char *out, size_t cap)`
- `rqm_site_of` (function) `src/req_meta.c:86` `rqm_site rqm_site_of(const char *initiator, const char *target)`
- `rqm_site_token` (function) `src/req_meta.c:97` `const char *rqm_site_token(rqm_site s)`
- `origin_is_overlay` (function) `src/req_meta.c:108` `static int origin_is_overlay(const char *origin)` -- return rp_same_site(oi, ot) ?
- `origin_only` (function) `src/req_meta.c:117` `static int origin_only(const char *oi, char *out, size_t cap)` -- } return "cross-site"; } /* An overlay service never tells another origin that the user came from it. static int...
- `full_url` (function) `src/req_meta.c:127` `static int full_url(const char *initiator, const char *oi, char *out, size_t cap)` -- The initiator's URL without credentials or fragment (Referrer Policy 8.4); a path that is not * plain ASCII or does...
- `rqm_referer_policy` (function) `src/req_meta.c:143` `int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p,
     ...`
- `rqm_referer` (function) `src/req_meta.c:170` `int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap)`
- `ws_char` (function) `src/req_meta.c:179` `static int ws_char(char c)`
- `rp_token` (function) `src/req_meta.c:182` `static rqm_rpolicy rp_token(const char *s, size_t n)` -- } int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap) { return...
- `rqm_rp_parse` (function) `src/req_meta.c:190` `rqm_rpolicy rqm_rp_parse(const char *s, size_t n)`
- `rqm_rp_meta` (function) `src/req_meta.c:204` `rqm_rpolicy rqm_rp_meta(const char *s, size_t n)`
- `attr_of` (function) `src/req_meta.c:220` `static int attr_of(const char *p, const char *e, const char *name, const char **v, size_t *vn)` -- for (size_t i = 0; i < n; ++i) if (s[i] == ',') return RQM_RP_UNSET; static const struct { const char *k...
- `rqm_rp_from_html` (function) `src/req_meta.c:251` `rqm_rpolicy rqm_rp_from_html(const char *html, size_t n)`
- `rqm_origin` (function) `src/req_meta.c:282` `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method,
       ...`
- `rqm_take_dest` (function) `src/req_meta.c:302` `const char *rqm_take_dest(const char *block, rqm_dest *d)`
- `rqm_set_ask` (function) `src/req_meta.c:316` `rqm_ask rqm_set_ask(rqm_ask a)`
- `rqm_get_ask` (function) `src/req_meta.c:317` `rqm_ask rqm_get_ask(void)`

## src/request_policy.c
Depends on: `include/psl_data.h`, `include/request_policy.h`
- `lower` (function) `src/request_policy.c:22` `static char lower(char c)`
- `ci_starts_with` (function) `src/request_policy.c:26` `static int ci_starts_with(const char *s, const char *prefix)`
- `psl_cmp` (function) `src/request_policy.c:36` `static int psl_cmp(const void *key, const void *elem)`
- `psl_in` (function) `src/request_policy.c:40` `static int psl_in(const char *const *arr, size_t n, const char *key)`
- `public_suffix_labels` (function) `src/request_policy.c:48` `static size_t public_suffix_labels(const char *host, const size_t *off, size_t n)` -- Number of labels of the public suffix (eTLD) of a lowercased host, applying the full PSL algorithm: exception rules...
- `rp_host_of` (function) `src/request_policy.c:76` `int rp_host_of(const char *url, char *out, size_t out_size)`
- `rp_site_of` (function) `src/request_policy.c:102` `int rp_site_of(const char *host, char *out, size_t out_size)`
- `rp_same_site` (function) `src/request_policy.c:134` `int rp_same_site(const char *top_level_url, const char *request_url)`
- `rp_evaluate` (function) `src/request_policy.c:143` `rp_decision rp_evaluate(const char *top_level_url, const char *request_url)`
- `hdr_lower` (function) `src/request_policy.c:162` `static int hdr_lower(int c)`
- `hdr_name_ieq` (function) `src/request_policy.c:164` `static int hdr_name_ieq(const char *a, size_t alen, const char *lit)`
- `hdr_name_has_prefix` (function) `src/request_policy.c:171` `static int hdr_name_has_prefix(const char *a, size_t alen, const char *lit)`
- `hdr_token_char` (function) `src/request_policy.c:178` `static int hdr_token_char(unsigned char c)`
- `hdr_forbidden` (function) `src/request_policy.c:184` `static int hdr_forbidden(const char *n, size_t len)` -- static int hdr_name_has_prefix(const char *a, size_t alen, const char *lit) { size_t n = strlen(lit); if (alen < n)...
- `rp_sanitize_request_headers` (function) `src/request_policy.c:197` `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap)`

## src/scroll_req.c
Depends on: `include/scroll_req.h`
- `clamp_coord` (function) `src/scroll_req.c:10` `static int32_t clamp_coord(double v)`
- `clamp_count` (function) `src/scroll_req.c:17` `static int32_t clamp_count(size_t n)`
- `srq_encode` (function) `src/scroll_req.c:21` `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N])`
- `coord_ok` (function) `src/scroll_req.c:33` `static int coord_ok(int32_t v)`
- `srq_decode` (function) `src/scroll_req.c:37` `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out)`
- `element_scroll` (function) `src/scroll_req.c:60` `static double element_scroll(int block, double cur, double h, double pt, double pb,
             ...` -- The element's scroll for one block alignment inside the optimal viewing region * [scroll + pt, scroll + h - pb]...
- `srq_target` (function) `src/scroll_req.c:80` `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom,
            ...`
- `srq_smooth` (function) `src/scroll_req.c:110` `int srq_smooth(const srq_req *r, int root_smooth)`

## src/secure_fetch.c
Depends on: `include/anti_fp.h`, `include/net_guard.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/url.h`, `include/wire_tls.h`, `include/xfer_loop.h`
- `ci_starts_with` (function) `src/secure_fetch.c:51` `static int ci_starts_with(const char *haystack, const char *prefix)` -- /* --- small helpers (no libc locale dependence) --- static int ci_equal(const char *a, const char *b) { while (*a...
- `ci_index` (function) `src/secure_fetch.c:63` `static long ci_index(const char *haystack, const char *needle)` -- /* Case-insensitive: does haystack start with prefix? static int ci_starts_with(const char *haystack, const char...
- `sf_share_lock` (function) `src/secure_fetch.c:79` `static void sf_share_lock(CURL *handle, curl_lock_data data,
                          curl_lock_...`
- `sf_share_unlock` (function) `src/secure_fetch.c:85` `static void sf_share_unlock(CURL *handle, curl_lock_data data, void *userptr)`
- `sf_global_init` (function) `src/secure_fetch.c:92` `void sf_global_init(void)`
- `sf_cookie_line_matches` (function) `src/secure_fetch.c:113` `int sf_cookie_line_matches(const char *line, const char *host, const char *path,
                ...`
- `sf_url_host_path` (function) `src/secure_fetch.c:168` `static int sf_url_host_path(const char *url, char *host, size_t hostsz,
                         ...` -- Extracts host + path from a validated https url into caller buffers (path defaults * to "/").
- `sf_cookie_header_for` (function) `src/secure_fetch.c:183` `size_t sf_cookie_header_for(const char *url, char *out, size_t outsz)`
- `sf_cookie_put` (function) `src/secure_fetch.c:212` `void sf_cookie_put(const char *url, const char *namevalue)`
- `sf_config_default` (function) `src/secure_fetch.c:233` `sf_config sf_config_default(void)`
- `header_value_clean` (function) `src/secure_fetch.c:264` `static int header_value_clean(const char *s)` -- c.dest = RQM_DOCUMENT; c.nav_from = NULL; c.nav_scripted = 0; c.share_referrer = 0; c.progress_ctx = NULL...
- `sf_user_agent_or_default` (function) `src/secure_fetch.c:270` `const char *sf_user_agent_or_default(const char *ua)`
- `sf_accept_language_or_default` (function) `src/secure_fetch.c:274` `const char *sf_accept_language_or_default(const char *lang)`
- `sf_impersonate_kex_groups` (function) `src/secure_fetch.c:278` `const char *sf_impersonate_kex_groups(void)`
- `sf_impersonate_tls13_ciphers` (function) `src/secure_fetch.c:279` `const char *sf_impersonate_tls13_ciphers(void)`
- `sf_validate_url` (function) `src/secure_fetch.c:283` `sf_status sf_validate_url(const char *url)`
- `sf_url_is_http` (function) `src/secure_fetch.c:291` `static int sf_url_is_http(const char *url)` -- Nonzero iff url is "http://host..." (case-insensitive) with a non-empty host.
- `sf_check_tls_version` (function) `src/secure_fetch.c:303` `sf_status sf_check_tls_version(const char *negotiated_version)`
- `sf_check_group_is_pq` (function) `src/secure_fetch.c:308` `sf_status sf_check_group_is_pq(const char *negotiated_group)`
- `sf_check_chain_policy` (function) `src/secure_fetch.c:317` `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)`
- `sf_enforce_policy` (function) `src/secure_fetch.c:327` `sf_status sf_enforce_policy(const char *tls_version, const char *group,
                         ...`
- `copy_checked` (function) `src/secure_fetch.c:358` `static int copy_checked(char *dst, size_t dstsz, const char *src)`
- `sf_is_redirect_code` (function) `src/secure_fetch.c:367` `int sf_is_redirect_code(long http_code)`
- `sf_document_url` (function) `src/secure_fetch.c:374` `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)`
- `sf_header_value` (function) `src/secure_fetch.c:387` `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)`
- `sf_parse_location_header` (function) `src/secure_fetch.c:409` `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)`
- `sf_resolve_redirect` (function) `src/secure_fetch.c:427` `sf_status sf_resolve_redirect(const char *base_url, const char *location,
                       ...`
- `module` (function) `src/secure_fetch.c:432` `* pure url module (DRY);`
- `sf_ci_prefix` (function) `src/secure_fetch.c:439` `static int sf_ci_prefix(const char *s, const char *p)` -- Reference resolution + the https-only / no-downgrade policy live in the pure url module (DRY); a redirect is just a...
- `sf_response_free` (function) `src/secure_fetch.c:479` `void sf_response_free(sf_response *resp)`
- `progress` (function) `src/secure_fetch.c:518` `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);`
- `copy_bounded` (function) `src/secure_fetch.c:569` `static void copy_bounded(char *dst, size_t dstsz, const char *src)`
- `get_negotiated_group_name` (function) `src/secure_fetch.c:580` `static const char *get_negotiated_group_name(SSL *ssl)` -- static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len); static void...
- `database` (function) `src/secure_fetch.c:584` `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...`
- `group` (function) `src/secure_fetch.c:598` `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);`
- `tls_capture_try` (function) `src/secure_fetch.c:613` `static void tls_capture_try(tls_capture *cap)` -- nid = SSL_get_shared_group(ssl, 0); #endif if (nid == 0) { return NULL; /* There is no negotiated group (e.g., TLS...
- `tls_capture_from_ssl` (function) `src/secure_fetch.c:623` `static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl)` -- static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl); /* Idempotent: takes the TLS snapshot the first time...
- `this` (function) `src/secure_fetch.c:630` `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...`
- `header_cb` (function) `src/secure_fetch.c:649` `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)` -- Fires for every HTTP response (status line + headers) even when there is no * body, so it is the reliable point to...
- `write_cb` (function) `src/secure_fetch.c:706` `static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)`
- `name_is_pq_sig` (function) `src/secure_fetch.c:738` `static int name_is_pq_sig(int pknid)` -- if (grown == NULL) { sink->overflow = 2; /* OOM marker return 0; } sink->data = grown; sink->cap = newcap; }...
- `inspect_chain` (function) `src/secure_fetch.c:748` `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)` -- Walks the verified chain into *info. sigbuf receives the leaf signature alg name. * Returns 0 on success, nonzero if...
- `refused` (function) `src/secure_fetch.c:806` `* a private peer is then refused (fail closed). */
static void sf_guard_init(fetch_ctx *ctx, cons...`
- `sf_guard_opensocket` (function) `src/secure_fetch.c:833` `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,
                   ...` -- CURLOPT_OPENSOCKETFUNCTION: judged on the RESOLVED address before a socket exists, so a refused request sends...
- `sf_guard_prereq` (function) `src/secure_fetch.c:860` `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,
           ...` -- CURLOPT_PREREQFUNCTION: the same decision on the peer of the connection actually used, which covers one REUSED from...
- `add_header` (function) `src/secure_fetch.c:933` `static int add_header(struct curl_slist **h, const char *line)` -- Appends one header line without losing the list on OOM (the plain "h = curl_slist_append(h, ...)" idiom dropped the...
- `sf_accept_encoding` (function) `src/secure_fetch.c:941` `static const char *sf_accept_encoding(void)` -- Appends one header line without losing the list on OOM (the plain "h = curl_slist_append(h, ...)" idiom dropped the...
- `add_header_kv` (function) `src/secure_fetch.c:947` `static int add_header_kv(struct curl_slist **h, const char *name, const char *value)`
- `sf_add_request_meta` (function) `src/secure_fetch.c:956` `static int sf_add_request_meta(struct curl_slist **hdrs, const char *url, const sf_config *local,...` -- What the request is for and who asks (spec/req_meta.md): Referer, Origin, Sec-Fetch-*, Priority. * A redirect hop...
- `sf_trace_headers` (function) `src/secure_fetch.c:981` `static int sf_trace_headers(CURL *h, curl_infotype type, char *data, size_t size, void *u)` -- if (rqm_origin(from, url, local->dest, method, local->share_referrer, val, sizeof val) && add_header_kv(hdrs...
- `sf_ssl_ctx_cb` (function) `src/secure_fetch.c:993` `static CURLcode sf_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)` -- Every connection's SSL_CTX: Firefox's ClientHello, and for a WebSocket the TLS snapshot hook. * A profile OpenSSL...
- `sf_setup_handle` (function) `src/secure_fetch.c:1011` `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,
           ...` -- The ONE place a curl handle is configured for a request (spec/secure_fetch.md): URL, realm proxy, TLS floor + KE...
- `list` (function) `src/secure_fetch.c:1047` `* group list (a test forcing a classical KE) is honoured. */ curl_easy_setopt(curl, CURLOPT_SSL_EC_CURVES...`
- `redirect` (function) `src/secure_fetch.c:1096` `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a
     * different orig...`
- `sf_perform_once` (function) `src/secure_fetch.c:1153` `static sf_status sf_perform_once(const char *url, const sf_config *cfg, sf_response *out,
       ...` -- The shared request engine for sf_get and sf_post.
- `configuration` (function) `src/secure_fetch.c:1242` `* configuration (version, curves, ciphers, verification) matches, and sf_enforce_policy still * runs on the live...`
- `sf_perform` (function) `src/secure_fetch.c:1337` `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,
            ...` -- A served delegated credential aborts the handshake (OpenSSL cannot verify one): try once more * without announcing it.
- `sf_get` (function) `src/secure_fetch.c:1346` `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)`
- `sf_post` (function) `src/secure_fetch.c:1350` `sf_status sf_post(const char *url, const sf_config *cfg,
                  const void *body, size...`
- `sf_rcache_clear` (function) `src/secure_fetch.c:1380` `void sf_rcache_clear(void)`
- `sf_rcache_set_backing` (function) `src/secure_fetch.c:1391` `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)`
- `rcache_put_ram` (function) `src/secure_fetch.c:1399` `static int rcache_put_ram(const char *from, const char *to, time_t now)`
- `sf_rcache_put` (function) `src/secure_fetch.c:1418` `int sf_rcache_put(const char *from, const char *to, time_t now)`
- `sf_rcache_get` (function) `src/secure_fetch.c:1428` `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)`
- `sf_get_follow` (function) `src/secure_fetch.c:1457` `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,
                ...`
- `ws_ssl_info_cb` (function) `src/secure_fetch.c:1529` `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)` -- An upgraded (CONNECT_ONLY) connection never runs the header callback that snapshots TLS for a fetch, and curl no...
- `sf_ws_url_check` (function) `src/secure_fetch.c:1544` `sf_status sf_ws_url_check(const char *url)`
- `ws_free` (function) `src/secure_fetch.c:1556` `static void ws_free(sf_ws *ws)`
- `sf_ws_open` (function) `src/secure_fetch.c:1565` `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)`
- `sf_ws_send` (function) `src/secure_fetch.c:1624` `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)`
- `sf_ws_recv` (function) `src/secure_fetch.c:1647` `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)`
- `sf_ws_fd` (function) `src/secure_fetch.c:1669` `int sf_ws_fd(const sf_ws *ws)`
- `sf_ws_close` (function) `src/secure_fetch.c:1676` `void sf_ws_close(sf_ws *ws)`
- `sf_may_resend` (function) `src/secure_fetch.c:1687` `int sf_may_resend(int idempotent, int request_sent)`
- `sf_fallback_policy` (function) `src/secure_fetch.c:1691` `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)`
- `sf_downgrade_of` (function) `src/secure_fetch.c:1712` `static int sf_downgrade_of(sf_policy p)`
- `sf_attempt_get` (function) `src/secure_fetch.c:1721` `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,
        ...`
- `sf_attempt_post` (function) `src/secure_fetch.c:1727` `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,
       ...`
- `sf_navigable` (function) `src/secure_fetch.c:1732` `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,
           ...`
- `sf_get_follow_navigable` (function) `src/secure_fetch.c:1754` `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,
            ...`
- `sf_post_navigable` (function) `src/secure_fetch.c:1759` `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,
                  ...`

## src/sel_syntax.c
Depends on: `include/sel_syntax.h`
- `is_ws` (function) `src/sel_syntax.c:13` `static bool is_ws(unsigned char c)`
- `is_hex` (function) `src/sel_syntax.c:14` `static bool is_hex(unsigned char c)`
- `name_start` (function) `src/sel_syntax.c:17` `static bool name_start(unsigned char c)`
- `name_ch` (function) `src/sel_syntax.c:20` `static bool name_ch(unsigned char c)`
- `skip_ws` (function) `src/sel_syntax.c:23` `static size_t skip_ws(const sx_in *in, size_t p)` -- #define FAIL ((size_t)-1) typedef struct { const unsigned char *s; size_t n; int depth; } sx_in; static bool...
- `escape` (function) `src/sel_syntax.c:37` `static size_t escape(const sx_in *in, size_t p)` -- static size_t skip_ws(const sx_in *in, size_t p) { for (;;) { while (p < in->n && is_ws(in->s[p])) p++; if (p + 1 <...
- `starts_escape` (function) `src/sel_syntax.c:51` `static bool starts_escape(const sx_in *in, size_t p)`
- `ident` (function) `src/sel_syntax.c:56` `static size_t ident(const sx_in *in, size_t p)`
- `string` (function) `src/sel_syntax.c:73` `static size_t string(const sx_in *in, size_t p)` -- q++; if (!(q < in->n && (in->s[q] == '-' || name_start(in->s[q]) || starts_escape(in, q)))) return FAIL; } else if...
- `balanced` (function) `src/sel_syntax.c:86` `static size_t balanced(sx_in *in, size_t p, bool *nonempty)` -- /* A quoted string; a raw newline is a bad string, EOF closes it. static size_t string(const sx_in *in, size_t p) {...
- `name_is` (function) `src/sel_syntax.c:106` `static bool name_is(const sx_in *in, size_t a, size_t b, const char *w)`
- `pseudo` (function) `src/sel_syntax.c:116` `static size_t pseudo(sx_in *in, size_t p)`
- `attribute` (function) `src/sel_syntax.c:139` `static size_t attribute(const sx_in *in, size_t p)`
- `ends_compound` (function) `src/sel_syntax.c:175` `static bool ends_compound(const sx_in *in, size_t p)`
- `compound` (function) `src/sel_syntax.c:182` `static size_t compound(sx_in *in, size_t p)`
- `complex_sel` (function) `src/sel_syntax.c:207` `static size_t complex_sel(sx_in *in, size_t p, bool relative)` -- } } while (!ends_compound(in, p)) { unsigned char c = in->s[p]; if (c == '#' || c == '.') p = ident(in, p + 1); else...
- `list` (function) `src/sel_syntax.c:227` `static size_t list(sx_in *in, size_t p, bool nested, bool relative)`
- `sx_valid` (function) `src/sel_syntax.c:237` `int sx_valid(const char *s, size_t n)`

## src/settings_page.c
Depends on: `include/settings_page.h`, `include/utf8_step.h`
- `stp_cat_name` (function) `src/settings_page.c:44` `const char *stp_cat_name(stp_cat c)`
- `stp_cat_title` (function) `src/settings_page.c:48` `const char *stp_cat_title(stp_cat c)`
- `stp_list_file` (function) `src/settings_page.c:52` `const char *stp_list_file(stp_list l)`
- `stp_cat_from_query` (function) `src/settings_page.c:56` `stp_cat stp_cat_from_query(const char *query)`
- `stp_line_h` (function) `src/settings_page.c:68` `double stp_line_h(stp_font f)`
- `stp_wrap` (function) `src/settings_page.c:77` `size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len)`
- `add` (function) `src/settings_page.c:113` `static stp_item *add(builder *b, stp_kind k, stp_act act, int arg, stp_rect r)`
- `fold` (function) `src/settings_page.c:127` `static char fold(char c)`
- `match` (function) `src/settings_page.c:129` `static void match(builder *b, const char *text)`
- `height_of` (function) `src/settings_page.c:138` `static double height_of(const builder *b, const char *s, double w, stp_font f)`
- `text_row` (function) `src/settings_page.c:148` `static void text_row(builder *b, stp_kind k, stp_font f, const char *text)`
- `open_group` (function) `src/settings_page.c:158` `static void open_group(builder *b, const char *title, const char *hint)`
- `close_group` (function) `src/settings_page.c:177` `static void close_group(builder *b)`
- `choice` (function) `src/settings_page.c:193` `static void choice(builder *b, stp_kind k, stp_act act, int arg, int on, const char *label, const...` -- b->o->n = b->g_n; b->y = b->g_y; return; } b->titled = 1; b->y += PAD_CARD_Y; if (b->g_card < b->o->n) { stp_item *c...
- `opt` (function) `src/settings_page.c:204` `static void opt(builder *b, stp_opt o, const char *label, const char *sub)`
- `fact` (function) `src/settings_page.c:208` `static void fact(builder *b, const char *text)`
- `shortcut` (function) `src/settings_page.c:217` `static void shortcut(builder *b, const char *keys, const char *what)`
- `flow_open` (function) `src/settings_page.c:229` `static flow flow_open(builder *b)`
- `flow_put` (function) `src/settings_page.c:234` `static stp_item *flow_put(builder *b, flow *f, stp_kind k, stp_act act, int arg, double w, const ...`
- `flow_close` (function) `src/settings_page.c:245` `static void flow_close(builder *b)`
- `button` (function) `src/settings_page.c:247` `static stp_item *button(builder *b, flow *f, stp_act act, int arg, const char *label)`
- `field` (function) `src/settings_page.c:252` `static void field(builder *b, stp_field id, const char *label, const char *placeholder)`
- `cat_general` (function) `src/settings_page.c:263` `static void cat_general(builder *b)`
- `cat_sites` (function) `src/settings_page.c:298` `static void cat_sites(builder *b)`
- `cat_privacy` (function) `src/settings_page.c:348` `static void cat_privacy(builder *b)`
- `cat_network` (function) `src/settings_page.c:377` `static void cat_network(builder *b)`
- `cat_identity` (function) `src/settings_page.c:391` `static void cat_identity(builder *b)`
- `cat_extensions` (function) `src/settings_page.c:414` `static void cat_extensions(builder *b)`
- `cat_about` (function) `src/settings_page.c:434` `static void cat_about(builder *b)`
- `build_cat` (function) `src/settings_page.c:459` `static void build_cat(builder *b, stp_cat c)`
- `sane` (function) `src/settings_page.c:473` `static double sane(double v)`
- `stp_build` (function) `src/settings_page.c:475` `void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout ...`
- `stp_hit` (function) `src/settings_page.c:522` `const stp_item *stp_hit(const stp_layout *l, double x, double y)`
- `stp_step` (function) `src/settings_page.c:533` `int stp_step(const stp_layout *l, int from, int dir)`
- `stp_find` (function) `src/settings_page.c:544` `int stp_find(const stp_layout *l, stp_act act, int arg)`

## src/sha2.c
Depends on: `include/sha2.h`
- `sha_digest_len` (function) `src/sha2.c:12` `size_t sha_digest_len(sha_alg alg)`
- `ieq` (function) `src/sha2.c:22` `static int ieq(const char *a, const char *b)`
- `sha_alg_from_name` (function) `src/sha2.c:31` `int sha_alg_from_name(const char *name, sha_alg *out)`
- `be32` (function) `src/sha2.c:40` `static uint32_t be32(const uint8_t *p)`
- `be64` (function) `src/sha2.c:43` `static uint64_t be64(const uint8_t *p)`
- `put32` (function) `src/sha2.c:44` `static void put32(uint8_t *p, uint32_t v)`
- `put64` (function) `src/sha2.c:45` `static void put64(uint8_t *p, uint64_t v)`
- `pad_tail` (function) `src/sha2.c:49` `static size_t pad_tail(uint8_t *blk, size_t bs, size_t lenbytes, const uint8_t *tail, size_t tl,
...` -- Pads the tail of a message into at most two blocks of `bs` bytes with a `lenbytes`-byte * big-endian bit length.
- `sha1_block` (function) `src/sha2.c:61` `static void sha1_block(uint32_t h[5], const uint8_t *p)`
- `sha256_block` (function) `src/sha2.c:88` `static void sha256_block(uint32_t h[8], const uint8_t *p)`
- `sha512_block` (function) `src/sha2.c:131` `static void sha512_block(uint64_t h[8], const uint8_t *p)`
- `sha_digest` (function) `src/sha2.c:152` `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out)`

## src/sheet_cache.c
Depends on: `include/css_select.h`, `include/freedom_config.h`, `include/sheet_cache.h`
- `shc_probe_match` (function) `src/sheet_cache.c:48` `static int shc_probe_match(void *ctx, const struct css_sel *sel)`
- `shc_queries_free` (function) `src/sheet_cache.c:68` `static void shc_queries_free(shc_query *q, size_t n)`
- `shc_dup` (function) `src/sheet_cache.c:73` `static char *shc_dup(const char *src, size_t len)`
- `shc_sheet_destroy` (function) `src/sheet_cache.c:82` `static void shc_sheet_destroy(shc_sheet *s)`
- `shc_new` (function) `src/sheet_cache.c:91` `shc_cache *shc_new(size_t max_text_bytes)`
- `shc_release` (function) `src/sheet_cache.c:98` `void shc_release(shc_sheet *s)`
- `shc_free` (function) `src/sheet_cache.c:103` `void shc_free(shc_cache *c)`
- `shc_css` (function) `src/sheet_cache.c:109` `const css_sheet *shc_css(const shc_sheet *s)`
- `shc_current` (function) `src/sheet_cache.c:113` `const css_sheet *shc_current(const shc_cache *c)`
- `shc_stats_get` (function) `src/sheet_cache.c:117` `void shc_stats_get(const shc_cache *c, shc_stats *out)`
- `shc_key_matches` (function) `src/sheet_cache.c:123` `static int shc_key_matches(const shc_sheet *s, const shc_key *k)`
- `shc_key_store` (function) `src/sheet_cache.c:145` `static int shc_key_store(shc_sheet *s, const shc_key *k)` -- Copies the static key into *s.
- `shc_acquire` (function) `src/sheet_cache.c:169` `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)`

## src/smooth_scroll.c
Depends on: `include/smooth_scroll.h`
- `sms_init` (function) `src/smooth_scroll.c:7` `void sms_init(sms_state *s, double pos)`
- `sms_jump` (function) `src/smooth_scroll.c:15` `void sms_jump(sms_state *s, double pos)`
- `sms_retarget` (function) `src/smooth_scroll.c:21` `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms)`
- `sms_sample` (function) `src/smooth_scroll.c:35` `double sms_sample(sms_state *s, double now_ms)`
- `sms_goal` (function) `src/smooth_scroll.c:59` `double sms_goal(const sms_state *s)`
- `sms_active` (function) `src/smooth_scroll.c:64` `int sms_active(const sms_state *s)`

## src/style_set.c
Depends on: `include/style_set.h`
- `fnv1a` (function) `src/style_set.c:7` `static uint64_t fnv1a(const char *s, size_t n)`
- `lower_ascii` (function) `src/style_set.c:13` `static int lower_ascii(int c)`
- `has_layer` (function) `src/style_set.c:18` `static int has_layer(const char *s, size_t n)` -- #include <stdlib.h> #include <string.h> static uint64_t fnv1a(const char *s, size_t n) { uint64_t h =...
- `sts_keep_mask` (function) `src/style_set.c:30` `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep)`

## src/subreq_batch.c
Depends on: `include/subreq_batch.h`
- `dup_n` (function) `src/subreq_batch.c:38` `static char *dup_n(const char *s, size_t n)`
- `res_clear` (function) `src/subreq_batch.c:47` `static void res_clear(sqb_res *r)`
- `job_free` (function) `src/subreq_batch.c:52` `static void job_free(sqb_job *j)`
- `batch_destroy` (function) `src/subreq_batch.c:59` `static void batch_destroy(sqb *b)`
- `job_main` (function) `src/subreq_batch.c:66` `static void *job_main(void *arg)`
- `sqb_new` (function) `src/subreq_batch.c:99` `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx)`
- `sqb_new_owned` (function) `src/subreq_batch.c:103` `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *))`
- `sqb_submit` (function) `src/subreq_batch.c:129` `int sqb_submit(sqb *b, int refused, const sqb_req *req)`
- `sqb_count` (function) `src/subreq_batch.c:160` `size_t sqb_count(const sqb *b)`
- `sqb_wait_all` (function) `src/subreq_batch.c:162` `void sqb_wait_all(sqb *b)`
- `all_done_locked` (function) `src/subreq_batch.c:170` `static int all_done_locked(const sqb *b)`
- `sqb_wait_ready` (function) `src/subreq_batch.c:175` `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap)`
- `sqb_remove` (function) `src/subreq_batch.c:197` `void sqb_remove(sqb *b, const size_t *idx, size_t k)`
- `sqb_result` (function) `src/subreq_batch.c:219` `const sqb_res *sqb_result(const sqb *b, size_t i)`
- `sqb_reset` (function) `src/subreq_batch.c:223` `void sqb_reset(sqb *b)`
- `sqb_abandon` (function) `src/subreq_batch.c:230` `void sqb_abandon(sqb *b)`
- `sqb_free` (function) `src/subreq_batch.c:253` `void sqb_free(sqb *b)`

## src/svg_paint.c
Depends on: `include/css_color.h`, `include/freedom_config.h`, `include/svg_paint.h`
- `svp_alpha` (function) `src/svg_paint.c:31` `static double svp_alpha(int opacity, int paint_opacity)` -- Resolves a shape's packed paint into an RGB triple.
- `svp_rect_path` (function) `src/svg_paint.c:38` `static void svp_rect_path(cairo_t *cr, const sv_shape *sh)` -- r = (double)((c >> 16) & 0xFF) / 255.0; g = (double)((c >> 8) & 0xFF) / 255.0; b = (double)(c & 0xFF) / 255.0...
- `svp_shape_path` (function) `src/svg_paint.c:73` `static void svp_shape_path(cairo_t *cr, const sv_image *img, const sv_shape *sh)`
- `svp_draw_text` (function) `src/svg_paint.c:126` `static void svp_draw_text(cairo_t *cr, const sv_shape *sh, int current_rgb)`
- `svp_draw` (function) `src/svg_paint.c:139` `void svp_draw(cairo_t *cr, const sv_image *img,
              double x, double y, double w, doubl...`
- `svp_draw_ex` (function) `src/svg_paint.c:144` `void svp_draw_ex(cairo_t *cr, const sv_image *img,
                 double x, double y, double w,...`
- `svp_clip` (function) `src/svg_paint.c:151` `static void svp_clip(cairo_t *cr, const sv_image *img, int k)` -- Intersects the clip with clip k and its parents.
- `svp_set_gradient` (function) `src/svg_paint.c:174` `static int svp_set_gradient(cairo_t *cr, const sv_grad *g, int current_rgb, double alpha)` -- Sets gradient g as the source for the current path.
- `svp_set_paint` (function) `src/svg_paint.c:203` `static int svp_set_paint(cairo_t *cr, const sv_image *img, int grad, int packed, int current_rgb,...` -- double r = 0.0, gr = 0.0, b = 0.0; (void)svp_color(g->stop[i].color, current_rgb, &r, &gr, &b)...
- `svp_draw_image` (function) `src/svg_paint.c:214` `static void svp_draw_image(cairo_t *cr, const sv_shape *sh, svp_image_fn image, void *ctx)` -- } /* The paint of a fill or a stroke as the source: its gradient when it has one, else its colour. static int...
- `svp_draw_images` (function) `src/svg_paint.c:229` `void svp_draw_images(cairo_t *cr, const sv_image *img, double x, double y, double w, double h,
  ...`

## src/svg_raster.c
Depends on: `include/data_url.h`, `include/svg_paint.h`, `include/svg_raster.h`, `include/svg_render.h`
- `sr_ws` (function) `src/svg_raster.c:15` `static int sr_ws(uint8_t c)`
- `sr_skip_past` (function) `src/svg_raster.c:19` `static size_t sr_skip_past(const uint8_t *b, size_t i, size_t n, const char *end)` -- Skips past the first occurrence of the NUL-terminated `end` in b[i, n); returns * the index just after it, or n when...
- `sr_sniff` (function) `src/svg_raster.c:26` `int sr_sniff(const uint8_t *bytes, size_t len)`
- `sr_image_drop` (function) `src/svg_raster.c:61` `static void sr_image_drop(sr_images *c)`
- `sr_image` (function) `src/svg_raster.c:67` `static cairo_surface_t *sr_image(void *vctx, const sv_shape *sh)`
- `sr_rasterize` (function) `src/svg_raster.c:93` `img_status sr_rasterize(const uint8_t *bytes, size_t len, img_pixels *out)`


Next: [API_p20.md](API_p20.md)
