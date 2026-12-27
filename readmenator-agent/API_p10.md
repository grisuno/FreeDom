# API (page 10 of 33)
Previous: [API_p9.md](API_p9.md)

## include/compositor.h
Imported by: `gui/bui_window.h`, `src/box_tree.c`, `src/compositor.c`, `tests/test_compositor.c`
- `cx_forms_stacking_context` (function) `include/compositor.h:60` `int cx_forms_stacking_context(const cx_style *s);` -- Does this box establish a stacking context?
- `cx_item_compare` (function) `include/compositor.h:80` `int cx_item_compare(const cx_item *a, const cx_item *b);` -- Total paint order: layer ascending, then z-index ascending (auto == 0), then document order ascending.
- `cx_sort` (function) `include/compositor.h:84` `void cx_sort(cx_item *items, size_t n);` -- Stable in-place sort of `items` into paint order (uses cx_item_compare).
- `cx_ink_reach` (function) `include/compositor.h:91` `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset);` -- How far (px, >= 0) a box's paint may reach beyond its border box (spec/compositor.md, tanda 95): each outset...
- `cx_span_visible` (function) `include/compositor.h:95` `int cx_span_visible(double top, double h, double reach, double view_top, double view_h);` -- 1 when [top - reach, top + h + reach] touches [view_top, view_top + view_h] (edges * included), else 0.

## include/cookie.h
Imported by: `fuzz/fuzz_cookie.c`, `fuzz/fuzz_resource_gate.c`, `gui/bui_webreq.c`, `include/cookie_jar.h`, `src/cookie.c`, `src/js_cookie.c`, `src/tab_internal.h`, `tests/test_cookie.c`
- `ck_from_script` (function) `include/cookie.h:38` `int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie *out);` -- One document.cookie assignment on the document at host (lowercase) and path.
- `ck_from_response` (function) `include/cookie.h:41` `int ck_from_response(const char *set, const char *host, const char *path, long long now, ck_cookie *out);` -- One document.cookie assignment on the document at host (lowercase) and path.
- `ck_make` (function) `include/cookie.h:45` `int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int http_only, long long...` -- A cookie from its parts (the extensions' cookies.set), under the same rules but for HttpOnly. * domain and path may...
- `ck_parse_line` (function) `include/cookie.h:49` `int ck_parse_line(const char *line, ck_cookie *out);` -- A cookie from its parts (the extensions' cookies.set), under the same rules but for HttpOnly. * domain and path may...
- `ck_line` (function) `include/cookie.h:52` `size_t ck_line(const ck_cookie *c, char *out, size_t cap);` -- A cookie from its parts (the extensions' cookies.set), under the same rules but for HttpOnly. * domain and path may...
- `ck_applies` (function) `include/cookie.h:55` `int ck_applies(const ck_cookie *c, const char *host, const char *path);` -- A cookie from its parts (the extensions' cookies.set), under the same rules but for HttpOnly. * domain and path may...
- `ck_expired` (function) `include/cookie.h:56` `int ck_expired(const ck_cookie *c, long long now);`
- `ck_shadowed` (function) `include/cookie.h:59` `int ck_shadowed(const ck_cookie *c, const ck_cookie *old);` -- int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int http_only, long long...
- `ck_same` (function) `include/cookie.h:60` `int ck_same(const ck_cookie *a, const ck_cookie *b);`
- `ck_clears` (function) `include/cookie.h:64` `unsigned ck_clears(const char *headers);`
- `ck_date` (function) `include/cookie.h:67` `long long ck_date(const char *s, size_t n);` -- /* 1 when c is sent to host and path.
- `ck_document` (function) `include/cookie.h:71` `char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long long now, int http_only);` -- "name=value; ..." of the n jar lines for host and path: longest path first, no expired one; * http_only 0: what a...

## include/cookie_jar.h
Depends on: `include/cookie.h`
Imported by: `gui/bui_load.c`, `src/cookie_jar.c`, `src/secure_fetch.c`
- `cj_site` (function) `include/cookie_jar.h:20` `void cj_site(const char *url, const char *top, char out[CJ_SITE_MAX]);` -- #define FREEDOM_COOKIE_JAR_H #ifdef __cplusplus #error "Freedom is pure C (C11).
- `cj_url_parts` (function) `include/cookie_jar.h:23` `int cj_url_parts(const char *url, char *host, size_t hostsz, char *path, size_t pathsz);` -- #error "Freedom is pure C (C11).
- `subresource` (function) `include/cookie_jar.h:26` `* subresource (NULL = a top-level navigation);`
- `cj_foreign` (function) `include/cookie_jar.h:31` `int cj_foreign(const char *url, const char *top, const char *asker, int alone);` -- Nonzero: asker, inside the page top, is not of its site (or alone: opaque, or framed by a stranger) and wants...
- `cj_attach` (function) `include/cookie_jar.h:36` `int cj_attach(CURL *h, const char *jar, const char *url, ck_samesite may);`
- `cj_take` (function) `include/cookie_jar.h:39` `void cj_take(const char *jar, const char *url, const char *set_cookies, int how);` -- Gives h the cookies of a jar for url.
- `cj_forget` (function) `include/cookie_jar.h:42` `void cj_forget(const char *jar, const char *url);` -- Gives h the cookies of a jar for url.
- `cj_cookies` (function) `include/cookie_jar.h:45` `char *cj_cookies(const char *jar, const char *url, int http_only, ck_samesite may);` -- Gives h the cookies of a jar for url.

## include/csp.h
Imported by: `fuzz/fuzz_csp.c`, `gui/bui_fetch.c`, `src/csp.c`, `src/frame_host.c`, `src/freedom.c`, `src/html_parse.c`, `tests/test_csp.c`
- `csp_inline_attr_ok` (function) `include/csp.h:16` `int csp_inline_attr_ok(const char *list, size_t n);` -- csp -- whether a document's Content-Security-Policy lets its inline event handlers run (spec/csp.md).
- `csp_headers_inline_attr_ok` (function) `include/csp.h:19` `int csp_headers_inline_attr_ok(const char *lines);` -- csp -- whether a document's Content-Security-Policy lets its inline event handlers run (spec/csp.md).

## include/csp_match.h
Imported by: `gui/bui_fetch.c`, `gui/bui_media.c`, `include/csp_request.h`, `src/csp_match.c`, `src/frame_host.c`, `src/frame_policy.c`, `src/freedom.c`, `src/js_csp.c`, `src/tab_internal.h`, `tests/test_csp_match.c`
- `cspm_url_ok` (function) `include/csp_match.h:28` `int cspm_url_ok(const char *list, cspm_kind k, const char *url, const char *self, const cspm_asker *who, int...` -- The element that asks. nonce: its nonce, "" or NULL when none. inserted: a script put it there, the parser did not *...
- `cspm_inline_ok` (function) `include/csp_match.h:31` `int cspm_inline_ok(const char *list, cspm_kind k, const char *s, size_t n, const cspm_asker *who);` -- The element that asks. nonce: its nonce, "" or NULL when none. inserted: a script put it there, the parser did not *...
- `cspm_style_attr_ok` (function) `include/csp_match.h:34` `int cspm_style_attr_ok(const char *list, const char *s, size_t n);` -- The element that asks. nonce: its nonce, "" or NULL when none. inserted: a script put it there, the parser did not *...
- `cspm_eval_ok` (function) `include/csp_match.h:37` `int cspm_eval_ok(const char *list);` -- The element that asks. nonce: its nonce, "" or NULL when none. inserted: a script put it there, the parser did not *...
- `cspm_wasm_ok` (function) `include/csp_match.h:38` `int cspm_wasm_ok(const char *list);`
- `ancestor` (function) `include/csp_match.h:41` `* origin is ancestor ("null" = opaque: only a list that declares none) above the document at self. */ int...`
- `cspm_ancestor_ok` (function) `include/csp_match.h:43` `int cspm_ancestor_ok(const char *list, const char *ancestor, const char *self);`
- `cspm_directive` (function) `include/csp_match.h:46` `const char *cspm_directive(cspm_kind k);` -- frame-ancestors: whether a policy of list declares it, and whether every one that does admits a document whose *...
- `memory` (function) `include/csp_match.h:49` `* memory (*bad = 1). A set longer than CSPM_LIST_MAX becomes one that shuts everything. */ char...`

## include/csp_request.h
Depends on: `include/csp_match.h`, `include/req_meta.h`
Imported by: `fuzz/fuzz_req_meta.c`, `gui/bui_window.h`, `src/csp_request.c`, `src/freedom.c`, `src/tab_internal.h`, `tests/test_csp_request.c`
- `cspr_kind` (function) `include/csp_request.h:12` `int cspr_kind(rqm_dest d);` -- csp_request (cspr_) -- whether the policies of the document that asks admit a request (spec/csp.md). * Pure....
- `cspr_admits` (function) `include/csp_request.h:15` `int cspr_admits(const rqm_ask *a, const char *url, int redirected);` -- csp_request (cspr_) -- whether the policies of the document that asks admit a request (spec/csp.md). * Pure....

## include/css.h
Depends on: `include/clip_shape.h`, `include/css_color.h`, `include/css_counter.h`, `include/css_motion.h`, `include/css_mq.h`, `include/flex_layout.h`
Imported by: `fuzz/fuzz_border_collapse.c`, `fuzz/fuzz_css.c`, `fuzz/fuzz_ext_api.c`, `fuzz/fuzz_grid_tracks.c`, `fuzz/fuzz_text_case.c`, `gui/bui_mask_img.c`, `gui/bui_theme.c`, `gui/bui_window.h`, `include/box_style.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_decl.h`, `include/css_select.h`, `include/page_view.h`, `include/pres_hints.h`, `include/sheet_cache.h`, `src/border_collapse.c`, `src/box_tree.c`, `src/compositor.c`, `src/css_atrule.c`, `src/css_box.c`, `src/css_internal.h`, `src/css_length.c`, `src/css_text.c`, `src/css_values.c`, `src/dom_debug.c`, `src/grid_tracks.c`, `src/js_native.c`, `src/page_view_internal.h`, `src/render_doc.c`, `src/tab_internal.h`, `src/text_case.c`, `src/text_shape.c`, `tests/test_border_collapse.c`, `tests/test_box_tree.c`, `tests/test_compositor.c`, `tests/test_css.c`, `tests/test_css_drops.c`, `tests/test_css_gradient.c`, `tests/test_css_length.c`, `tests/test_css_text.c`, `tests/test_css_values.c`, `tests/test_dom_debug.c`, `tests/test_grid_tracks.c`, `tests/test_page_view.c`, `tests/test_render_doc.c`, `tests/test_tab.c`, `tests/test_text_case.c`, `tests/test_text_shape.c`, `tests/test_webfont_load.c`
- `verbatim` (function) `include/css.h:107` `* the quoted row strings verbatim (flex_layout parses them);`
- `css_line_height_px` (function) `include/css.h:123` `static inline double css_line_height_px(int line_scale, double font_px)` -- A line-height that is an absolute <length> (px, pt, rem, ...) is NOT a multiple of the font-size (CSS 2.1 10.8.1)...
- `POINTER` (function) `include/css.h:262` `* POINTER (shows the hand cursor already used for links) from every other value * (shows the default arrow);`
- `interp_color_scheme` (function) `include/css.h:414` `int interp_color_scheme(const char *v);` -- /* content-visibility.
- `container` (function) `include/css.h:752` `* container (Display 3 section 2);`
- `family` (function) `include/css.h:813` `* LOCAL family (spec/text_shape.md section 7);`
- `translate` (function) `include/css.h:993` `* translate()/translateX()/translateY();`
- `scaleY` (function) `include/css.h:994` `* scaleY() as a PERCENT of identity (100 = scale(1) * convention);`
- `declared` (function) `include/css.h:998` `* function was not declared (identity: 0 offset / 100% scale / 0deg). * Percentage translate arguments are not...`
- `slots` (function) `include/css.h:1007` `* parse time into ALL seven slots (singular matrices fail closed);`
- `parent` (function) `include/css.h:1100` `* parent (the root) leaves the initial values. */ void css_inherit_from(css_style *st, const css_style *parent);`
- `css_sheet_uses_counters` (function) `include/css.h:1145` `int css_sheet_uses_counters(const css_sheet *sheet);` -- 1 when any rule of the sheet declares counter-reset / counter-increment. page_view * runs its document-order counter...
- `css_sheet_viewport_h` (function) `include/css.h:1148` `double css_sheet_viewport_h(const css_sheet *sheet);` -- 1 when any rule of the sheet declares counter-reset / counter-increment. page_view * runs its document-order counter...
- `css_sheet_uses_containers` (function) `include/css.h:1152` `int css_sheet_uses_containers(const css_sheet *sheet);` -- 1 when the sheet holds any rule gated by an @container condition: only then does * the engine need to track query...
- `palette` (function) `include/css.h:1169` `* so an inactive theme * palette (a dark palette in a light render) can never clobber the active one. *...`
- `them` (function) `include/css.h:1224` `* all of them (CSS Cascade 5 section 6.2). Page text must pass through css_defang_origin first. */ #define...`
- `css_free` (function) `include/css.h:1232` `void css_free(css_sheet *s);` -- Replaces every U+FFFF in s[0,n) (UTF-8 EF BF BF) by U+FFFD in place, so hostile text can never * spell...
- `order` (function) `include/css.h:1235` `* cascade order (specificity, then document order), then the element's own * inline_style (which wins)....`
- `css_prev_element` (function) `include/css.h:1330` `static inline const css_element *css_prev_element(const css_element *e)` -- Loads `prev` when a selector asks for it (css_prev_element); NULL = prev is already final. * May cache into the...
- `css_custom_value` (function) `include/css.h:1341` `int css_custom_value(const css_sheet *sheet, const struct cvr_chain *vars, const char *name, char *out, size_t cap);` -- As css_resolve, but matches descendant (`A B`) and child (`A > B`) combinators against el's ancestor chain. el ==...
- `inherited_px` (function) `include/css.h:1368` `* whose PARENT computes to inherited_px (<= 0 = unknown -> the CSS initial). * * Exported because the caller that...`
- `css_ua_heading_em` (function) `include/css.h:1380` `double css_ua_heading_em(int level);` -- The user-agent sheet's font-size of <h1>..<h6> as a multiple of the parent's (HTML Rendering 15.3.6: 2em, 1.5em...
- `name` (function) `include/css.h:1385` `* name (NULL = not a heading). */ double css_computed_font_size_for_tag(const css_style *o, double inherited_px...`
- `css_font_face_count` (function) `include/css.h:1395` `size_t css_font_face_count(const css_sheet *sheet);` -- Web font access: returns the number of @font-face declarations parsed into the sheet, and copies the i-th...
- `css_font_face_at` (function) `include/css.h:1396` `int css_font_face_at(const css_sheet *sheet, size_t i, char *family, size_t fam_cap, char *src_url, size_t url_cap);`
- `css_keyframes` (function) `include/css.h:1401` `const cmo_kf *css_keyframes(const css_sheet *sheet, size_t *n);` -- Web font access: returns the number of @font-face declarations parsed into the sheet, and copies the i-th...
- `css_motion_vals` (function) `include/css.h:1403` `void css_motion_vals(const css_style *s, cmo_vals *out);` -- Web font access: returns the number of @font-face declarations parsed into the sheet, and copies the i-th...
- `css_motion_x` (function) `include/css.h:1405` `void css_motion_x(const css_style *s, int32_t out[CMO_NX]);` -- Web font access: returns the number of @font-face declarations parsed into the sheet, and copies the i-th...
- `css_sheet_state_hit` (function) `include/css.h:1410` `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const struct css_element *el);` -- True when a compound of some selector asks for one of the CSEL_STATE_* bits (also inside :not() and the like) and...
- `one` (function) `include/css.h:1413` `* one (spec/css_bg_layers.md). */ void cbl_resolve(const css_style *cs, int geo[CSS_MASK_GEO_N]);`

## include/css_atrule.h
Imported by: `src/css_atrule.c`, `src/css_internal.h`, `tests/test_css_atrule.c`
- `car_supports` (function) `include/css_atrule.h:30` `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops);` -- The questions @supports asks the caller's own engine. prop is lowercased and * both strings are trimmed and...
- `car_layer_rank` (function) `include/css_atrule.h:41` `int car_layer_rank(car_layers *L, const char *name, size_t len);` -- Rank (1..CAR_MAX_LAYERS) of the layer whose full dotted name is name[0,len), registering it on first sight. len == 0...
- `car_effective_spec` (function) `include/css_atrule.h:45` `int car_effective_spec(int spec, int layer, int important);` -- Folds layer rank and specificity into one comparable value (layer first). layer * 0 = unlayered.

## include/css_box.h
Depends on: `include/css_decl.h`
Imported by: `src/clip_shape.c`, `src/css_box.c`, `src/css_internal.h`, `src/css_mq.c`, `src/css_text.c`, `tests/test_css_box.c`
- `cb_length_px` (function) `include/css_box.h:15` `int cb_length_px(const char *v, double *px);`
- `cb_interp_len_px` (function) `include/css_box.h:17` `int cb_interp_len_px(const char *v, double *px);` -- #ifdef __cplusplus #error "Freedom is pure C (C11).
- `block` (function) `include/css_box.h:21` `* For contexts with no element and no containing block (media query values). */ int cb_math_length_px(const char *v...`
- `cb_interp_len` (function) `include/css_box.h:23` `int cb_interp_len(const char *v, int allow_auto, int *out);`
- `cb_math_bounds` (function) `include/css_box.h:31` `int cb_math_bounds(const char *v, cb_lp3 *mid, cb_lp3 *lo, cb_lp3 *hi);` -- Splits a value that is ONE min()/max() of two lengths or a clamp() into a value and its bounds: * used = max(lo...
- `wide` (function) `include/css_box.h:33` `* containing block is as wide (or tall) as the viewport vw x vh. Returns 1 with the new text in out, * 0 when v has...`
- `cb_emit_len` (function) `include/css_box.h:36` `int cb_emit_len(css_decl *dst, int cap, int slot, const char *val, int allow_auto, int allow_neg);`
- `cb_expand_box4` (function) `include/css_box.h:38` `int cb_expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg, css_decl *dst, int cap);`
- `cb_expand_box2` (function) `include/css_box.h:40` `int cb_expand_box2(const char *val, int slot_start, int slot_end, int allow_auto, int allow_neg, css_decl *dst, int...`
- `cb_interp_lp` (function) `include/css_box.h:42` `int cb_interp_lp(const char *v, int allow_auto, int allow_pct, int *out_px, int *out_pm);`
- `cb_value_em_milli` (function) `include/css_box.h:44` `int cb_value_em_milli(const char *v);`
- `cb_value_lh_milli` (function) `include/css_box.h:46` `int cb_value_lh_milli(const char *v);` -- Replaces every min()/max()/clamp() of v holding a percentage by the operand it selects when the containing block is...
- `rectangle` (function) `include/css_box.h:48` `* rectangle (top, right, bottom, left): px[i] + pm[i]/1000 of the border box (height for * top/bottom, width for...`
- `cb_lp_can_be_nonneg` (function) `include/css_box.h:52` `int cb_lp_can_be_nonneg(int px_val, int pct_pm);`
- `cb_next_ws_token` (function) `include/css_box.h:53` `int cb_next_ws_token(const char **p, char *tok, size_t cap);`
- `cb_interp_align` (function) `include/css_box.h:54` `int cb_interp_align(const char *v);`
- `cb_interp_fontsize_ex` (function) `include/css_box.h:55` `int cb_interp_fontsize_ex(const char *v, int *abs_out);`
- `cb_fontsize_px_milli` (function) `include/css_box.h:58` `int cb_fontsize_px_milli(const char *v);` -- The absolute part, in thousandths of a px, of a font-size that also depends on the inherited size * (`calc(.75em +...
- `cb_interp_lineheight` (function) `include/css_box.h:59` `int cb_interp_lineheight(const char *v);`
- `number` (function) `include/css_box.h:62` `* number (CSS 2.1 10.8.1). Otherwise the thousandths of an em inside the length `line` holds for a * 16px font...`
- `cb_interp_weight` (function) `include/css_box.h:65` `int cb_interp_weight(const char *v);`
- `cb_interp_style` (function) `include/css_box.h:66` `int cb_interp_style(const char *v);`
- `cb_interp_textdeco` (function) `include/css_box.h:67` `int cb_interp_textdeco(const char *v);`
- `cb_interp_display` (function) `include/css_box.h:68` `int cb_interp_display(const char *v);`
- `cb_interp_gap` (function) `include/css_box.h:69` `int cb_interp_gap(const char *v);`
- `cb_interp_justify` (function) `include/css_box.h:70` `int cb_interp_justify(const char *v);`
- `cb_interp_gridcols` (function) `include/css_box.h:71` `int cb_interp_gridcols(const char *v);`
- `cb_expand_grid_template_cols` (function) `include/css_box.h:72` `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap);`
- `cb_expand_grid_auto_cols` (function) `include/css_box.h:73` `int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap);`
- `strings` (function) `include/css_box.h:75` `* Quoted area strings (the grid-template shorthand's row half) are skipped. */ int...`

## include/css_chain.h
Depends on: `include/css.h`, `include/css_select.h`
Imported by: `src/css_chain.c`, `src/css_has.c`, `src/dom.c`, `src/page_view_internal.h`, `src/tab_internal.h`, `tests/test_page_view.c`
- `cch_path_new` (function) `include/css_chain.h:70` `cch_path *cch_path_new(void);`
- `cch_path_on_style` (function) `include/css_chain.h:73` `void cch_path_on_style(cch_path *p, cch_style_fn fn, void *ctx);`
- `cch_path_free` (function) `include/css_chain.h:74` `void cch_path_free(cch_path *pa);`
- `cch_element_matches` (function) `include/css_chain.h:85` `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel);` -- Nonzero iff the parsed selector *sel matches element `el`, built against the same bounded ancestor/sibling/attribute...
- `lacks` (function) `include/css_chain.h:89` `* the element lacks (csel's subj_req) is rejected before the ancestor chain is built: on a * query that scans a...`
- `cch_element_matches_any_in` (function) `include/css_chain.h:96` `int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n, lxb_dom_element_t *scope);` -- As cch_element_matches_any, with :scope bound to `scope` (Element.querySelector/matches/closest); * NULL keeps the...
- `COMPARED` (function) `include/css_chain.h:102` `* pointer is only ever COMPARED (a detached element is never freed while the document * lives). Returns 1 when the...`
- `cch_state_bits` (function) `include/css_chain.h:115` `unsigned cch_state_bits(const cch_state *s, const void *dom_node);` -- The document's dynamic state (spec/css_select.md "Estado dinamico"): what :hover, :active and * :focus* match.
- `cch_state_of` (function) `include/css_chain.h:119` `cch_state *cch_state_of(lxb_dom_node_t *doc_node);` -- doc_node's state, created zeroed on the first call (it lives as long as the document).
- `cch_state_matters` (function) `include/css_chain.h:124` `int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now);` -- True when some rule of sheet could style the document differently in *now than in *was: an element that gained or...
- `box` (function) `include/css_chain.h:127` `* generated box (css_resolve_pseudo) against the same element context. * font_size is el's own COMPUTED font-size...`

## include/css_color.h
Imported by: `gui/bui_theme.c`, `gui/bui_window.h`, `include/css.h`, `src/canvas2d.c`, `src/css_box.c`, `src/css_color.c`, `src/css_gradient.c`, `src/css_internal.h`, `src/css_text.c`, `src/css_values.c`, `src/ext_action.c`, `src/page_view_internal.h`, `src/pres_hints.c`, `src/svg_paint.c`, `src/svg_render.c`, `tests/test_css_color.c`
- `cc_pack` (function) `include/css_color.h:49` `int cc_pack(cc_rgb c);` -- Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color"...

## include/css_computed.h
Depends on: `include/css.h`
Imported by: `src/css_computed.c`, `src/css_computed_more.c`, `src/js_cssom.c`, `src/tab_internal.h`, `tests/test_css_computed.c`
- `ccm_get` (function) `include/css_computed.h:31` `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap);` -- Writes the computed value of the kebab-case property `prop` into out (cap bytes, NUL terminated).
- `ccm_matrix` (function) `include/css_computed.h:34` `size_t ccm_matrix(char *out, size_t cap, const cmo_vals *v, double bw, double bh);` -- Writes the computed value of the kebab-case property `prop` into out (cap bytes, NUL terminated).
- `ccm_more` (function) `include/css_computed.h:36` `size_t ccm_more(const ccm_input *in, const char *prop, char *out, size_t cap);` -- Writes the computed value of the kebab-case property `prop` into out (cap bytes, NUL terminated).
- `ccm_ua_display` (function) `include/css_computed.h:39` `const char *ccm_ua_display(const char *tag);` -- Writes the computed value of the kebab-case property `prop` into out (cap bytes, NUL terminated).
- `ccm_property_count` (function) `include/css_computed.h:42` `size_t ccm_property_count(void);` -- Writes the computed value of the kebab-case property `prop` into out (cap bytes, NUL terminated).
- `ccm_property_name` (function) `include/css_computed.h:43` `const char *ccm_property_name(size_t i);`

## include/css_counter.h
Imported by: `fuzz/fuzz_css_counter.c`, `include/css.h`, `src/css_counter.c`, `tests/test_css_counter.c`
- `cnt_hash` (function) `include/css_counter.h:35` `unsigned cnt_hash(const char *name, size_t len);` -- FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive).
- `written` (function) `include/css_counter.h:38` `* written (0 for `none`) or -1 when invalid. `dflt` is the value of an entry with no * integer: 0 for reset, 1 for...`
- `cnt_parse_quotes` (function) `include/css_counter.h:44` `int cnt_parse_quotes(const char *val, char *out, size_t cap);` -- Normalizes a `quotes` value into `out`: "n" (none), "a" (auto) or 'l' followed by the strings, * each closed by a...
- `cnt_parse_content` (function) `include/css_counter.h:49` `int cnt_parse_content(const char *val, char *out, size_t cap);` -- Parses a `content` value that uses counter()/counters() or a quote keyword.
- `cnt_is_marker` (function) `include/css_counter.h:50` `int cnt_is_marker(const char *s);`
- `cnt_format` (function) `include/css_counter.h:54` `size_t cnt_format(int style, long value, char *out, size_t cap);` -- Formats `value` in `style` (unknown or unrepresentable falls back to decimal). * Returns the length written; always...
- `cnt_state_new` (function) `include/css_counter.h:57` `cnt_state *cnt_state_new(void);`
- `cnt_state_free` (function) `include/css_counter.h:58` `void cnt_state_free(cnt_state *s);`
- `cnt_reset` (function) `include/css_counter.h:63` `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n);` -- An element at tree depth `depth` runs these in order: reset, increment, then set (CSS Lists 3 section 4.3)....
- `cnt_increment` (function) `include/css_counter.h:64` `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n);`
- `cnt_set` (function) `include/css_counter.h:65` `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n);`
- `cnt_leave` (function) `include/css_counter.h:68` `void cnt_leave(cnt_state *s, int depth);` -- The children of an element have all been walked: drop what they created * (instances created at depth >= `depth`...
- `cnt_quotes` (function) `include/css_counter.h:75` `void cnt_quotes(cnt_state *s, const char *quotes, const char *lang, size_t lang_len);` -- The quotation marks the next cnt_resolve writes: a normalized `quotes` value (NULL or "" is * auto) and, for auto...
- `cnt_resolve` (function) `include/css_counter.h:79` `size_t cnt_resolve(cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx, char *out, size_t cap);` -- Expands a marker against the live state, moving its quote depth.

## include/css_decl.h
Depends on: `include/css.h`, `include/css_select.h`
Imported by: `include/css_box.h`, `include/css_gradient.h`, `include/css_mask.h`, `include/css_text.h`, `src/css_box.c`, `src/css_gradient.c`, `src/css_internal.h`, `src/css_text.c`, `src/css_values.c`, `src/page_view_internal.h`, `tests/test_css_box.c`, `tests/test_css_text.c`
- `order` (function) `include/css_decl.h:49` `* The four margin slots are contiguous in CSS shorthand order (top,right,bottom, * left);`
- `contiguous` (function) `include/css_decl.h:64` `* contiguous (dx,dy,color) so expand_shadow writes them as a group. */ P_FONTFAMILY, P_TEXTTRANSFORM...`
- `part` (function) `include/css_decl.h:223` `* each P_CLIP_* edge adds to its px part (the other half of a <length-percentage>). */ P_CLIP_TOP_PM...`

## include/css_gradient.h
Depends on: `include/css_decl.h`
Imported by: `gui/bui_window.h`, `src/css_gradient.c`, `src/css_internal.h`, `src/css_mask.c`, `src/tab_internal.h`, `tests/test_css.c`, `tests/test_css_gradient.c`
- `cg_first_url` (function) `include/css_gradient.h:13` `int cg_first_url(const char *val, char *out, size_t outcap);` -- The first url(...) token of val, unquoted and trimmed, into out.
- `cg_expand_bg_image` (function) `include/css_gradient.h:15` `int cg_expand_bg_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...`
- `cg_expand_background` (function) `include/css_gradient.h:17` `int cg_expand_background(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...`
- `width` (function) `include/css_gradient.h:21` `* width (x, rx) or height (y, ry);`
- `out` (function) `include/css_gradient.h:40` `* Returns 1 and fills *out (defaults first) when seg is a valid prelude, 0 when seg is not * one (it is a colour...`
- `cg_radial_len_px` (function) `include/css_gradient.h:45` `double cg_radial_len_px(int enc, double dim);` -- The first comma segment of a radial-gradient() argument list, when it is a prelude.
- `zero` (function) `include/css_gradient.h:49` `* floored at a hair above zero (the spec paints the last colour for a degenerate size) and * never non-finite. Pure....`
- `cg_parse_linear` (function) `include/css_gradient.h:59` `int cg_parse_linear(const char *fn, int *angle, int colors[CSS_GRAD_STOPS_MAX], int positions[CSS_GRAD_STOPS_MAX]);` -- Parses one `linear-gradient(...)` function (the whole text, nothing around it) into its angle (CSS degrees), packed...

## include/css_import.h
Imported by: `fuzz/fuzz_css_import.c`, `fuzz/fuzz_html_parse.c`, `src/css_import.c`, `src/page_view.c`, `src/tab_internal.h`, `tests/test_css_import.c`, `tests/test_tab.c`
- `ci_scan` (function) `include/css_import.h:36` `size_t ci_scan(const char *css, size_t len, ci_import *out, size_t cap);` -- Reads the leading @import rules of css[0,len) into out (at most cap).
- `ci_wrap` (function) `include/css_import.h:41` `int ci_wrap(const ci_import *im, char *open, size_t ocap, char *close, size_t ccap);` -- Builds the wrapper for one import: open = "@layer N {@supports (S) {@media M {" (only the parts present) and close =...
- `ci_link_media` (function) `include/css_import.h:53` `int ci_link_media(const char *m, size_t len, char *out, size_t cap);` -- Classifies a <link media> attribute m[0,len) and, for CI_LM_WRAP, copies the whitespace-trimmed list into out...
- `ci_balanced` (function) `include/css_import.h:57` `int ci_balanced(const char *css, size_t len);` -- 1 iff every comment and string in css[0,len) terminates and the braces outside * them never go negative and end at...
- `zero` (function) `include/css_import.h:60` `* outside comments and strings that would take the depth below zero (a stray closer, which * the parser folds into...`
- `url` (function) `include/css_import.h:75` `* rewritten to url("ABS"), ABS = resolve(base, ref) (spec/css_import.md, "Rebase"). * Fragment-only, schemed, empty...`

## include/css_index.h
Depends on: `include/css_select.h`
Imported by: `src/css_index.c`, `src/css_internal.h`, `tests/test_css_index.c`
- `selector` (function) `include/css_index.h:5` `* selective simple selector (id, else first class, else tag, else universal). * cix_candidates returns, in ascending...`
- `cix_build` (function) `include/css_index.h:38` `void cix_build(const css_sel *sels, size_t n, cix_index *idx);` -- Builds the index over sels[0,n) into *idx, overwriting it (a built index must be * cix_free'd first).
- `cix_build_ptrs` (function) `include/css_index.h:41` `void cix_build_ptrs(css_sel *const *sels, size_t n, cix_index *idx);` -- Builds the index over sels[0,n) into *idx, overwriting it (a built index must be * cix_free'd first).
- `cix_free` (function) `include/css_index.h:44` `void cix_free(cix_index *idx);` -- Builds the index over sels[0,n) into *idx, overwriting it (a built index must be * cix_free'd first).
- `index` (function) `include/css_index.h:48` `* index (the caller then scans linearly). */ size_t cix_candidates(const cix_index *idx, const css_element *el...`

## include/css_length.h
Imported by: `gui/bui_valign.c`, `src/clip_shape.c`, `src/css_box.c`, `src/css_gradient.c`, `src/css_internal.h`, `src/css_length.c`, `src/css_mq.c`, `src/css_text.c`, `src/css_values.c`, `src/page_view_internal.h`, `src/svg_render.c`, `tests/test_css_length.c`
- `font` (function) `include/css_length.h:43` `* painter measures it per font (gui/bui_text.c);`
- `prelude` (function) `include/css_length.h:108` `* correct context for a media query prelude (whose `em` is defined to use the * initial font size, never the...`
- `cl_unit_is_font_relative` (function) `include/css_length.h:169` `* cl_unit_is_font_relative() draws. */ /* * Re-fits a resolved length to a different font-size: * * used = px + em *...`
- `cl_unit_font_ratio` (function) `include/css_length.h:194` `double cl_unit_font_ratio(const char *unit, size_t unit_len);` -- How many px one of `unit` is worth per 1px of font-size -- the per-unit derivative behind cl_lp.em.
- `here` (function) `include/css_length.h:198` `* Every input cl_resolve accepts resolves identically here (with has_pct 0);`
- `length` (function) `include/css_length.h:218` `* * A basis that is not a usable length (negative, zero, non-finite) contributes * nothing, but the absolute...`
- `cl_number` (function) `include/css_length.h:242` `int cl_number(const char *s, double *out, const char **endp);` -- Returns 1 on success, writing *out and pointing *endp at the first unconsumed character; 0 if there is no number there.
- `cl_is_length_unit` (function) `include/css_length.h:258` `int cl_is_length_unit(const char *unit, size_t unit_len);` -- Non-zero when `unit` names a <length> unit at all (any of the three families * plus px).
- `cl_cq_rewrite` (function) `include/css_length.h:280` `size_t cl_cq_rewrite(const char *s, double w, double h, double fw, double fh, char *out, size_t cap);` -- Container query length units (CSS Contain 3 section 6; spec/css_length.md section 12).
- `cl_has_cq_units` (function) `include/css_length.h:284` `int cl_has_cq_units(const char *s);` -- Container query length units (CSS Contain 3 section 6; spec/css_length.md section 12).

## include/css_mask.h
Depends on: `include/css_decl.h`
Imported by: `gui/bui_window.h`, `src/css_internal.h`, `src/css_mask.c`, `tests/test_css_mask.c`
- `cm_is_mask_prop` (function) `include/css_mask.h:28` `int cm_is_mask_prop(const char *prop);` -- One decoded layer. angle is CSS degrees; alpha[] is 0..255; pos[] is per-mille, -1 = evenly * spaced. kind 0 = no...
- `malformed` (function) `include/css_mask.h:31` `* the value is unsupported or malformed (the caller drops the declaration). */ int cm_expand(const char *prop, const...`
- `cm_encode_layer` (function) `include/css_mask.h:35` `void cm_encode_layer(const cm_layer *l, int *meta, int *alphas, int *poss);` -- Expands one mask declaration into cascade slots.
- `cm_decode_layer` (function) `include/css_mask.h:36` `void cm_decode_layer(int meta, int alphas, int poss, cm_layer *out);`

## include/css_motion.h
Imported by: `include/css.h`, `include/motion.h`, `include/page_view.h`, `src/css_motion.c`, `tests/test_css_motion.c`
- `cmo_hash` (function) `include/css_motion.h:103` `uint32_t cmo_hash(const char *s, size_t n);`
- `cmo_longhand` (function) `include/css_motion.h:106` `int cmo_longhand(const char *prop);` -- } cmo_node; /* A view's moving elements.
- `cmo_set` (function) `include/css_motion.h:109` `int cmo_set(cmo_css *c, int list, const char *val);` -- Writes val into its list of *c, the whole list or nothing.
- `cmo_text` (function) `include/css_motion.h:111` `size_t cmo_text(const cmo_css *c, int list, char *out, size_t cap);` -- Writes val into its list of *c, the whole list or nothing.
- `cmo_shorthand` (function) `include/css_motion.h:114` `int cmo_shorthand(const char *val, int transition, char out[CMO_LISTS][CMO_TEXT]);` -- The longhands of an `animation` (transition 0) or `transition` value: out[list] gets its text. * 1, or 0 when the...
- `cmo_parse_ease` (function) `include/css_motion.h:116` `int cmo_parse_ease(const char *val, size_t n, cmo_ease *out);` -- The longhands of an `animation` (transition 0) or `transition` value: out[list] gets its text. * 1, or 0 when the...
- `cmo_ease_at` (function) `include/css_motion.h:118` `double cmo_ease_at(const cmo_ease *e, double t);` -- The longhands of an `animation` (transition 0) or `transition` value: out[list] gets its text. * 1, or 0 when the...
- `cmo_trans_groups` (function) `include/css_motion.h:121` `uint32_t cmo_trans_groups(const cmo_css *c);` -- The longhands of an `animation` (transition 0) or `transition` value: out[list] gets its text. * 1, or 0 when the...
- `cmo_has_anim` (function) `include/css_motion.h:122` `int cmo_has_anim(const cmo_css *c);`
- `cmo_kf_add` (function) `include/css_motion.h:125` `void cmo_kf_add(cmo_kf *kf, double at, const cmo_vals *v, const cmo_ease *e);` -- The longhands of an `animation` (transition 0) or `transition` value: out[list] gets its text. * 1, or 0 when the...
- `cmo_table_add` (function) `include/css_motion.h:129` `int cmo_table_add(cmo_table *t, int32_t node, const cmo_css *c, const cmo_vals *base, const int32_t x[CMO_NX], const...` -- Adds an element; the spec is shared with an equal one. kfs: where its keyframes are looked up * (the last of a name...
- `cmo_table_kf` (function) `include/css_motion.h:130` `const cmo_kf *cmo_table_kf(const cmo_table *t, uint32_t name);`
- `cmo_table_copy` (function) `include/css_motion.h:131` `int cmo_table_copy(cmo_table *dst, const cmo_table *src);`
- `cmo_table_free` (function) `include/css_motion.h:132` `void cmo_table_free(cmo_table *t);`
- `cmo_table_ok` (function) `include/css_motion.h:134` `int cmo_table_ok(const cmo_table *t);` -- Adds an element; the spec is shared with an equal one. kfs: where its keyframes are looked up * (the last of a name...
- `cmo_mix` (function) `include/css_motion.h:137` `void cmo_mix(cmo_vals *out, const cmo_vals *a, const cmo_vals *b, double p);` -- Adds an element; the spec is shared with an equal one. kfs: where its keyframes are looked up * (the last of a name...
- `cmo_diff` (function) `include/css_motion.h:139` `uint32_t cmo_diff(const cmo_vals *a, const cmo_vals *b, uint32_t g);` -- Adds an element; the spec is shared with an equal one. kfs: where its keyframes are looked up * (the last of a name...
- `cmo_take` (function) `include/css_motion.h:141` `void cmo_take(cmo_vals *dst, const cmo_vals *src, uint32_t g);` -- Adds an element; the spec is shared with an equal one. kfs: where its keyframes are looked up * (the last of a name...

## include/css_mq.h
Imported by: `fuzz/fuzz_css.c`, `include/css.h`, `src/css_internal.h`, `src/css_mq.c`, `tests/test_css_mq.c`
- `cmq_matches` (function) `include/css_mq.h:28` `int cmq_matches(const char *s, size_t len, const cmq_env *env);` -- 1 iff the media query list s[0,len) matches env; malformed/unknown parts fail * closed.
- `cmq_container_surely` (function) `include/css_mq.h:34` `int cmq_container_surely(const char *s, size_t len, int max_width);` -- @container condition s[0,len) (optionally led by a container name) is SURELY true for every container no wider than...
- `cmq_name_hash` (function) `include/css_mq.h:50` `unsigned cmq_name_hash(const char *s, size_t n);` -- Case-sensitive hash of a container name (custom-ident); never 0 for a non-empty * name, 0 for NULL/empty.
- `cmq_container_decl` (function) `include/css_mq.h:63` `int cmq_container_decl(const char *prop, const char *val, int *type, unsigned names[CMQ_CONTAINER_NAMES], int...` -- Interprets a `container-type`, `container-name` or `container` declaration value. *type (CMQ_CT_*) is written when...

## include/css_nest.h
Imported by: `fuzz/fuzz_css_nest.c`, `src/css_internal.h`, `src/css_nest.c`, `tests/test_css_nest.c`
- `cn_has_nesting` (function) `include/css_nest.h:27` `int cn_has_nesting(const char *css, size_t len);` -- 1 iff some style rule's block holds a nested block (a rule or a conditional at-rule). * Linear, allocation-free.

## include/css_select.h
Depends on: `include/css.h`
Imported by: `fuzz/fuzz_css.c`, `include/css_chain.h`, `include/css_decl.h`, `include/css_index.h`, `src/css_atrule.c`, `src/css_box.c`, `src/css_chain.c`, `src/css_gradient.c`, `src/css_has.c`, `src/css_internal.h`, `src/css_select.c`, `src/css_text.c`, `src/css_values.c`, `src/css_vars.c`, `src/dom.c`, `src/sheet_cache.c`, `tests/test_css.c`, `tests/test_fullscreen.c`
- `csel_sub_class` (function) `include/css_select.h:135` `int csel_sub_class(const css_sub_sel *sub, int k, char *out);` -- One functional pseudo-class of its own (`:where(:not([hidden="x"]))`): fn_kind is PSEUDO_NOT, PSEUDO_IS...
- `csel_compact_size` (function) `include/css_select.h:203` `size_t csel_compact_size(int nparts);` -- Bytes a selector with `nparts` compounds needs: the header plus the compounds it uses.
- `csel_compact_dup` (function) `include/css_select.h:208` `css_sel *csel_compact_dup(const css_sel *sel);` -- Heap copy of *sel holding only the compounds in use (free()d by the caller); NULL on OOM or a selector with nparts...
- `csel_parse` (function) `include/css_select.h:212` `int csel_parse(const char *s, size_t a, size_t b, css_sel *sel);` -- Parses the complex selector s[a,b) into *sel (spec computed; order/rule left to * the caller).
- `csel_expand_is` (function) `include/css_select.h:233` `int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap, size_t *nout);`
- `csel_is_shadow_scoped` (function) `include/css_select.h:237` `int csel_is_shadow_scoped(const css_sel *sel);` -- repeatedly while the result still qualifies (nested :is()).
- `document` (function) `include/css_select.h:240` `* of the document (css_sel.pierces == 0) does not style it. */ int csel_in_shadow(const css_element *el);`
- `csel_state_hit` (function) `include/css_select.h:244` `int csel_state_hit(const css_sel *sel, unsigned bits, const css_element *el);` -- True when el belongs to a shadow tree whose root is encapsulated (CSS Scoping 1 section 3): a rule * of the document...
- `csel_matches` (function) `include/css_select.h:253` `int csel_matches(const css_sel *sel, const css_element *el, const char *target_id, int allow_pseudo_el, int...` -- True if *sel matches element *el against its ancestor chain. target_id (optional) is the URL fragment for :target...
- `csel_element_feature_bits` (function) `include/css_select.h:261` `unsigned long long csel_element_feature_bits(const css_element *e);` -- Ancestor filter. csel_element_feature_bits: the bits of one element's tag, id and classes (two bits per feature...
- `csel_element_attr_bits` (function) `include/css_select.h:265` `unsigned long long csel_element_attr_bits(const css_element *e);` -- The element's attribute names, one bit each, plus CSEL_ATTRS_KNOWN: css_element.own_attrs.
- `csel_anc_reject` (function) `include/css_select.h:266` `static inline int csel_anc_reject(const css_sel *sel, const css_element *el)`
- `conservative` (function) `include/css_select.h:274` `* Pure and conservative (anything unrecognised answers 1). A selector that answers 0 matches * from the element's...`
- `identifier` (function) `include/css_select.h:280` `* A selector identifier (tag, .class, #id) is read with CSS escapes decoded * (`.md\:flex` is the class "md:flex")...`
- `csel_emit_utf8` (function) `include/css_select.h:292` `size_t csel_emit_utf8(unsigned int cp, char *out);`
- `csel_unescape` (function) `include/css_select.h:294` `void csel_unescape(char *dst, size_t cap, const char *src, size_t n);` -- A selector identifier (tag, .class, #id) is read with CSS escapes decoded (`.md\:flex` is the class "md:flex") and...
- `csel_escape_len` (function) `include/css_select.h:296` `size_t csel_escape_len(const char *s, size_t i, size_t b);` -- does not fit is FOLDED: its first CSEL_FOLD_PREFIX bytes, CSEL_FOLD_MARK (a byte no identifier contains) and 16 hex...
- `csel_ident_fold` (function) `include/css_select.h:298` `void csel_ident_fold(const char *src, size_t len, char *dst);` -- csel_ident_eq folds the element's token the same way, so a CSS Modules name such as...
- `csel_ident_eq` (function) `include/css_select.h:300` `int csel_ident_eq(const char *stored, const char *tok, size_t tlen);` -- instead of being truncated and never matching. #define CSEL_FOLD_PREFIX   40u #define CSEL_FOLD_MARK     '\x1f'...
- `csel_read_ident` (function) `include/css_select.h:303` `int csel_read_ident(const char *s, size_t *ip, size_t b, char *dst, int lower);` -- Reads an identifier at s[*ip] (escapes decoded, non-ASCII kept, lowercased when * lower != 0) into dst (CSS_TOK_MAX).
- `csel_attr_value_ok` (function) `include/css_select.h:306` `int csel_attr_value_ok(const css_attr_match *am, const char *v);` -- Reads an identifier at s[*ip] (escapes decoded, non-ASCII kept, lowercased when * lower != 0) into dst (CSS_TOK_MAX).
- `csel_has_matches` (function) `include/css_select.h:311` `int csel_has_matches(const css_sel *sel, const css_pseudo_match *pm, const void *dom_node);` -- Reads an identifier at s[*ip] (escapes decoded, non-ASCII kept, lowercased when * lower != 0) into dst (CSS_TOK_MAX).
- `csel_node_state` (function) `include/css_select.h:313` `unsigned csel_node_state(const void *dom_node);` -- Reads an identifier at s[*ip] (escapes decoded, non-ASCII kept, lowercased when * lower != 0) into dst (CSS_TOK_MAX).
- `csel_decl_end` (function) `include/css_select.h:318` `size_t csel_decl_end(const char *s, size_t i, size_t b, int stop_brace);` -- Index of the ';' ending the declaration that starts at s[i] (or of a '}' when stop_brace), or b: separators inside...
- `csel_lower_ch` (function) `include/css_select.h:322` `static inline char csel_lower_ch(char c)`
- `csel_ci_eq` (function) `include/css_select.h:326` `static inline int csel_ci_eq(const char *a, const char *b)`
- `csel_ci_starts` (function) `include/css_select.h:335` `static inline int csel_ci_starts(const char *a, const char *p)` -- static inline char csel_lower_ch(char c) { return (c >= 'A' && c <= 'Z') ?
- `csel_span_eq` (function) `include/css_select.h:344` `static inline int csel_span_eq(const char *a, const char *b, size_t n, int ci)` -- } return *a == '\0' && *b == '\0'; } /* True if a starts with the (lowercase) prefix p, case-insensitively. static...
- `csel_substr` (function) `include/css_select.h:355` `static inline int csel_substr(const char *hay, const char *needle, int ci)` -- Substring test (used both to drop any value carrying url() — always ci — and by * the attribute `*=` operator).
- `csel_ident_ch` (function) `include/css_select.h:363` `static inline int csel_ident_ch(char c)`

## include/css_text.h
Depends on: `include/css_decl.h`
Imported by: `src/css_internal.h`, `src/css_text.c`, `tests/test_css_text.c`
- `ct_interp_fontfamily` (function) `include/css_text.h:10` `int ct_interp_fontfamily(const char *v);`
- `ct_interp_texttransform` (function) `include/css_text.h:11` `int ct_interp_texttransform(const char *v);`
- `ct_interp_opacity` (function) `include/css_text.h:12` `int ct_interp_opacity(const char *v);`
- `ct_interp_valign` (function) `include/css_text.h:13` `int ct_interp_valign(const char *v);`
- `ct_expand_valign` (function) `include/css_text.h:14` `int ct_expand_valign(const char *val, css_decl *dst, int cap);`
- `ct_interp_whitespace` (function) `include/css_text.h:15` `int ct_interp_whitespace(const char *v);`
- `ct_interp_tabsize` (function) `include/css_text.h:16` `int ct_interp_tabsize(const char *v);`
- `ct_interp_textdeco_style` (function) `include/css_text.h:17` `int ct_interp_textdeco_style(const char *v);`
- `ct_interp_textdeco_thickness` (function) `include/css_text.h:18` `int ct_interp_textdeco_thickness(const char *v);`
- `ct_interp_aspect_ratio` (function) `include/css_text.h:19` `int ct_interp_aspect_ratio(const char *v, int *num, int *den);`
- `ct_interp_direction` (function) `include/css_text.h:20` `int ct_interp_direction(const char *v);`
- `ct_interp_liststyle` (function) `include/css_text.h:21` `int ct_interp_liststyle(const char *v);`
- `ct_interp_spacing` (function) `include/css_text.h:22` `int ct_interp_spacing(const char *v, int *out);`
- `ct_emit_spacing` (function) `include/css_text.h:23` `int ct_emit_spacing(css_decl *dst, int cap, int slot, const char *val);`
- `ct_expand_shadow` (function) `include/css_text.h:24` `int ct_expand_shadow(const char *val, css_decl *dst, int cap);`

## include/css_values.h
Imported by: `gui/bui_window.h`, `src/canvas2d.c`, `src/css_box.c`, `src/css_gradient.c`, `src/css_internal.h`, `src/css_text.c`, `src/css_values.c`, `tests/test_css_values.c`
- `cv_parse_color` (function) `include/css_values.h:12` `int cv_parse_color(const char *v);`
- `cv_interp_color` (function) `include/css_values.h:13` `int cv_interp_color(const char *v);`
- `cv_color_ok` (function) `include/css_values.h:14` `int cv_color_ok(int c);`
- `cv_bg_alpha_of` (function) `include/css_values.h:15` `int cv_bg_alpha_of(const char *v);`
- `cv_filter_scale` (function) `include/css_values.h:20` `double cv_filter_scale(int pct);` -- The multiplier a filter() brightness/contrast/saturate percentage means (150 -> 1.5).
- `cv_parse_color_t7` (function) `include/css_values.h:24` `int cv_parse_color_t7(const char *v);` -- cv_parse_color with the color's alpha as TRANSPARENCY in bits 24..30 (0 opaque, 127 clear): an opaque color is...
- `black` (function) `include/css_values.h:27` `* transparent black (127 << 24) -- text that paints nothing, not an absent * value. CC_COLOR_CURRENT and -1...`
- `cv_interp_bg` (function) `include/css_values.h:30` `int cv_interp_bg(const char *v);`

## include/css_vars.h
Imported by: `src/css_internal.h`, `src/css_vars.c`, `src/page_view_internal.h`, `tests/test_css.c`, `tests/test_css_vars.c`
- `name` (function) `include/css_vars.h:62` `* name (last declaration wins). Returns 1 when stored, 0 when dropped: a name that * is not "--" + at least one...`
- `cvr_get` (function) `include/css_vars.h:69` `const char *cvr_get(const cvr_table *t, const char *name, size_t nlen);` -- The stored value for name[0,nlen), or NULL.
- `cvr_count` (function) `include/css_vars.h:71` `size_t cvr_count(const cvr_table *t);`
- `cvr_reset` (function) `include/css_vars.h:75` `void cvr_reset(cvr_table *t);` -- Frees every stored string and empties the table, keeping its arrays for reuse. * NULL-safe.
- `cvr_free` (function) `include/css_vars.h:78` `void cvr_free(cvr_table *t);` -- Frees every stored string and empties the table, keeping its arrays for reuse. * NULL-safe. void cvr_reset(cvr_table...
- `cvr_collect_decls` (function) `include/css_vars.h:83` `void cvr_collect_decls(cvr_table *t, const char *s, size_t a, size_t b);` -- Scans the declaration span s[a,b) for `--ident : value` pairs and stores each (a trailing !important is stripped).
- `declaration` (function) `include/css_vars.h:91` `* then drops the whole declaration (CSS Variables 1: invalid at computed time). */ int cvr_resolve(const char *val...`
- `cvr_lookup` (function) `include/css_vars.h:96` `const char *cvr_lookup(const cvr_scope *sc, const char *name, size_t nlen);` -- The value name[0,nlen) has in scope sc (same lookup order as cvr_resolve), or * NULL.

## include/data_refs.h
Imported by: `fuzz/fuzz_data_refs.c`, `include/page_view.h`, `src/data_refs.c`, `tests/test_data_refs.c`
- `dr_add` (function) `include/data_refs.h:33` `const char *dr_add(dr_table *t, const char *url, size_t len);` -- Stores url[0, len) once.
- `dr_find` (function) `include/data_refs.h:36` `const char *dr_find(const dr_table *t, const char *ref);` -- Stores url[0, len) once.
- `dr_is_ref` (function) `include/data_refs.h:37` `int dr_is_ref(const char *s);`
- `dr_clear` (function) `include/data_refs.h:38` `void dr_clear(dr_table *t);`
- `dr_lift` (function) `include/data_refs.h:42` `char *dr_lift(dr_table *t, const char *css, size_t len, size_t *outlen);` -- css with every long url(data:image/...) replaced by its reference: a new NUL-terminated text * (*outlen bytes), or...
- `dr_expand` (function) `include/data_refs.h:45` `int dr_expand(const dr_table *t, const char *text, char *out, size_t cap);` -- css with every long url(data:image/...) replaced by its reference: a new NUL-terminated text * (*outlen bytes), or...

## include/data_url.h
Imported by: `fuzz/fuzz_data_url.c`, `gui/bui_pagemenu.c`, `gui/bui_window.h`, `src/data_url.c`, `src/ext_action.c`, `src/ext_host.c`, `src/image_loader.c`, `src/js_canvas.c`, `src/render_doc.c`, `src/render_policy.c`, `src/svg_raster.c`, `src/tab_child_css.c`, `src/tab_child_js.c`, `src/tab_internal.h`, `src/webfont.c`, `src/webfont_load.c`, `tests/test_data_url.c`
- `allocation` (function) `include/data_url.h:21` `* * du_base64_payload does no allocation (it only slices the caller's url string);`
- `du_is_data_url` (function) `include/data_url.h:46` `int du_is_data_url(const char *url);` -- 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation...
- `worker` (function) `include/data_url.h:59` `* the confined worker (du_decode). */ du_status du_shape_ok(const char *url);`
- `closed` (function) `include/data_url.h:65` `* 4 fails closed (DU_ERR_BAD_BASE64) -- never decodes a partial prefix. * b64/out/out_len == NULL (with b64_len !=...`

## include/dbg_core.h
Imported by: `fuzz/fuzz_dbg_core.c`, `gui/bui_debug.c`, `gui/bui_freebug.c`, `src/dbg_core.c`, `src/js_debug.c`, `src/tab_internal.h`, `src/tab_parent.c`, `tests/test_dbg_core.c`, `tests/test_js_debug.c`, `tests/test_tab.c`
- `dbg_breaks_free` (function) `include/dbg_core.h:34` `void dbg_breaks_free(dbg_breaks *b);`
- `dbg_breaks_has` (function) `include/dbg_core.h:36` `int dbg_breaks_has(const dbg_breaks *b, const char *file, size_t flen, int line);` -- typedef struct dbg_break { char    *file;                  /* owned int      line;                  /* from 1...
- `dbg_breaks_toggle` (function) `include/dbg_core.h:38` `int dbg_breaks_toggle(dbg_breaks *b, const char *file, size_t flen, int line);` -- char    *file;                  /* owned int      line;                  /* from 1 uint32_t id...
- `dbg_breaks_write` (function) `include/dbg_core.h:40` `size_t dbg_breaks_write(const dbg_breaks *b, char *out, size_t cap);` -- uint32_t id;                    /* the engine's name for file (dbg_stmt); 0 = not set } dbg_break; typedef struct...
- `dbg_breaks_read` (function) `include/dbg_core.h:42` `int dbg_breaks_read(dbg_breaks *b, const char *text, size_t n);` -- typedef struct dbg_breaks { dbg_break at[DBG_MAX_BREAKS]; size_t    n; } dbg_breaks;                       /* {0} is...
- `dbg_needs_depth` (function) `include/dbg_core.h:60` `int dbg_needs_depth(const dbg_stepper *s);` -- enum { DBG_CMD_RUN = 'c', DBG_CMD_INTO = 'i', DBG_CMD_OVER = 'n', DBG_CMD_OUT = 'o', DBG_CMD_EVAL = 'e'...
- `task` (function) `include/dbg_core.h:62` `* another task (an event, a timer) runs. */ dbg_why dbg_stmt(dbg_stepper *s, const dbg_place *at, int...`
- `dbg_go` (function) `include/dbg_core.h:65` `void dbg_go(dbg_stepper *s, int cmd, const dbg_place *at);` -- Called before every statement.

## include/disk_store.h
Depends on: `include/local_store.h`
Imported by: `src/disk_store.c`, `src/ext_persist.c`, `src/http_cache.c`, `src/profile.c`, `tests/test_disk_store.c`
- `ds_free` (function) `include/disk_store.h:47` `void ds_free(uint8_t *buf, size_t len);` -- Reads and decrypts path.

## include/dnr.h
Depends on: `include/dnr_redirect.h`
Imported by: `fuzz/fuzz_dnr.c`, `include/webext_store.h`, `src/dnr.c`, `tests/test_dnr.c`
- `dnr_new` (function) `include/dnr.h:55` `dnr_engine *dnr_new(void);`
- `exceeded` (function) `include/dnr.h:60` `* file is not a JSON array or a bound would be exceeded (nothing of it is kept then). */ long...`
- `dnr_finish` (function) `include/dnr.h:64` `int dnr_finish(dnr_engine *e);` -- Adds one rule-resource file (a JSON array of rules) of extension ext (0-based, the load order).
- `dnr_rule_count` (function) `include/dnr.h:66` `size_t dnr_rule_count(const dnr_engine *e);`
- `dnr_header_ops` (function) `include/dnr.h:75` `size_t dnr_header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx, char...` -- What the matching modifyHeaders rules do to the request (response 0) or its response (1), as a header_ops block in out.
- `dnr_header_ops_slow` (function) `include/dnr.h:77` `size_t dnr_header_ops_slow(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx...`
- `dnr_redirect_paths` (function) `include/dnr.h:82` `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap);` -- The distinct redirect paths of extension ext, at most cap of them, into out (pointers into * the engine, valid until...
- `dnr_url_filter_match` (function) `include/dnr.h:88` `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url);` -- The distinct redirect paths of extension ext, at most cap of them, into out (pointers into * the engine, valid until...
- `dnr_type_from_name` (function) `include/dnr.h:91` `int dnr_type_from_name(const char *name);` -- The distinct redirect paths of extension ext, at most cap of them, into out (pointers into * the engine, valid until...
- `dnr_free` (function) `include/dnr.h:93` `void dnr_free(dnr_engine *e);`

## include/dnr_redirect.h
Depends on: `include/dnr_regex.h`, `include/json_lite.h`
Imported by: `include/dnr.h`, `src/dnr_redirect.c`
- `drd_parse` (function) `include/dnr_redirect.h:27` `int drd_parse(const jsl_doc *d, int node, const drx *re, drd_kind *kind, char *plan, size_t cap);` -- Compiles the action.redirect object `node` into a NUL-terminated plan (never holding a NUL inside). re: the compiled...
- `drd_apply` (function) `include/dnr_redirect.h:31` `int drd_apply(drd_kind kind, const char *plan, const drx *re, const char *url, char *out, size_t cap);` -- The address the plan gives for url, NUL-terminated into out.

## include/dnr_regex.h
Imported by: `fuzz/fuzz_dnr_regex.c`, `include/dnr_redirect.h`, `src/dnr.c`, `src/dnr_regex.c`, `src/ext_api.c`, `tests/test_dnr_regex.c`
- `drx_groups` (function) `include/dnr_regex.h:38` `int drx_groups(const drx *r);` -- DRX_OK = 0, DRX_ERR_SYNTAX,   /* outside the accepted subset (isRegexSupported: syntaxError) DRX_ERR_MEMORY    /*...
- `drx_match` (function) `include/dnr_regex.h:42` `int drx_match(const drx *r, const char *text, size_t len, size_t cap[DRX_CAPS]);` -- The leftmost match and its groups, preferring earlier alternatives as RE2 does.
- `drx_search` (function) `include/dnr_regex.h:45` `int drx_search(const drx *r, const char *text, size_t len);` -- The leftmost match and its groups, preferring earlier alternatives as RE2 does.
- `drx_search_slow` (function) `include/dnr_regex.h:50` `int drx_search_slow(const drx *r, const char *text, size_t len, size_t *at);` -- Reference search by backtracking over the parsed tree (the fuzz oracle): 1, 0, or -1 when its step budget ran out....
- `drx_free` (function) `include/dnr_regex.h:52` `void drx_free(drx *r);`

## include/doc_title.h
Imported by: `fuzz/fuzz_doc_title.c`, `gui/bui_window.h`, `src/doc_title.c`, `tests/test_doc_title.c`
- `dt_scan` (function) `include/doc_title.h:20` `int dt_scan(const char *html, size_t len, char *out, size_t cap);` -- Writes the text of the document's first <title> into out (NUL-terminated, valid UTF-8, whitespace collapsed and...

## include/dom.h
Depends on: `include/html_parse.h`
Imported by: `fuzz/fuzz_anchor.c`, `fuzz/fuzz_dom.c`, `fuzz/fuzz_js_dom.c`, `include/anchor.h`, `include/box_hit.h`, `include/hit_stack.h`, `include/js_dom.h`, `include/js_geom.h`, `include/page_view.h`, `src/dom.c`, `src/html_parse.c`, `src/js_dom.c`, `src/js_dom_internal.h`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_named.c`, `src/page_view_internal.h`, `src/tab_internal.h`, `tests/test_anchor.c`, `tests/test_dom.c`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`, `tests/test_page_view.c`
- `dom_free` (function) `include/dom.h:50` `void dom_free(dom_index *idx);` -- Builds the index over an already-parsed document. doc must outlive *out. doc == NULL / out == NULL =>...
- `dom_node_count` (function) `include/dom.h:53` `size_t dom_node_count(const dom_index *idx);` -- Builds the index over an already-parsed document. doc must outlive *out. doc == NULL / out == NULL =>...
- `tree` (function) `include/dom.h:61` `* tree (the index only grows, so a node a script removed is still registered and must not be * found);`
- `dom_is_connected` (function) `include/dom.h:69` `int dom_is_connected(const dom_index *idx, dom_node_id node);` -- Nonzero iff node is a valid element that is IN the document tree (a node a script * detached stays indexed but is...
- `count` (function) `include/dom.h:72` `* match count (which may exceed cap, so the caller can size a buffer). */ /* getElementsByTagName: the elements IN...`
- `dom_get_by_tag` (function) `include/dom.h:77` `size_t dom_get_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap);`
- `dom_get_by_class` (function) `include/dom.h:79` `size_t dom_get_by_class(const dom_index *idx, const char *cls, dom_node_id *out, size_t cap);`
- `element` (function) `include/dom.h:110` `* every custom element (Reddit's login sent each field twice). The engine's own walks keep the * piercing variants...`
- `dom_tree_query_selector_all` (function) `include/dom.h:113` `size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root, const char *selector, dom_node_id *out...`
- `dom_in_shadow_tree` (function) `include/dom.h:117` `int dom_in_shadow_tree(const dom_index *idx, dom_node_id node);` -- The same, within root's own TREE (DOM 4.2.6 "descendant"): never past a shadow root's top-level node below root...
- `dom_matches` (function) `include/dom.h:120` `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector);` -- The same, within root's own TREE (DOM 4.2.6 "descendant"): never past a shadow root's top-level node below root...
- `dom_document_position` (function) `include/dom.h:130` `size_t dom_document_position(const dom_index *idx, dom_node_id node);` -- Nearest element at or above node matching the selector list, or DOM_NODE_NONE * (Element.closest). dom_node_id...
- `dom_precedes` (function) `include/dom.h:133` `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b);` -- Nearest element at or above node matching the selector list, or DOM_NODE_NONE * (Element.closest). dom_node_id...
- `dom_tag_name` (function) `include/dom.h:151` `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len);`
- `dom_get_attribute` (function) `include/dom.h:154` `const char *dom_get_attribute(const dom_index *idx, dom_node_id node, const char *name, size_t *len);` -- dom_node_id dom_parent(const dom_index *idx, dom_node_id node); dom_node_id dom_first_child(const dom_index *idx...
- `dom_attribute_names` (function) `include/dom.h:161` `size_t dom_attribute_names(const dom_index *idx, dom_node_id node, const char **names, size_t *lens, size_t cap);` -- Qualified names of node's attributes, in document order, written to names[] (borrowed, valid while idx/doc are...
- `document` (function) `include/dom.h:167` `* repeated reads never grow the document (spec/dom.md 12). Copy it to keep it. */ const char...`
- `dom_document_title` (function) `include/dom.h:171` `const char *dom_document_title(const dom_index *idx, size_t *len);` -- Concatenated text content of node's subtree, or NULL. *len (optional) excludes the NUL.
- `valid` (function) `include/dom.h:176` `* detached node stays valid (it just becomes unreachable from the root and is no * longer rendered). These never...`
- `dom_quirks` (function) `include/dom.h:187` `int dom_quirks(const dom_index *idx);` -- A counter that moves on every call that can change the rendered tree (set text/title, append/insert/move/remove...
- `DOM` (function) `include/dom.h:190` `* DOM (a <canvas>'s pixels, spec/js_canvas.md 3), so the next derivation must not be skipped. */ void...`
- `dom_set_sheet_off` (function) `include/dom.h:195` `void dom_set_sheet_off(dom_index *idx, dom_node_id node, int off);` -- The sheet of <style>/<link> node is out of the cascade by script (`sheet.disabled`).
- `dom_sheet_off` (function) `include/dom.h:196` `int dom_sheet_off(const dom_index *idx, dom_node_id node);`
- `apply` (function) `include/dom.h:199` `* apply (spec/csp.md): one refused is left empty. NULL: every one may. */ typedef int (*dom_style_ok_fn)(void *ctx...`
- `dom_set_style_gate` (function) `include/dom.h:201` `void dom_set_style_gate(dom_index *idx, dom_style_ok_fn ok, void *ctx);`
- `dom_set_focus` (function) `include/dom.h:207` `void dom_set_focus(dom_index *idx, dom_node_id node, int visible);` -- Records node as the focused element the :focus* pseudo-classes match (DOM_NODE_NONE: none); * visible...
- `dom_set_shadow_top` (function) `include/dom.h:211` `void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on);` -- node is (on) or stops being a direct child of its parent's shadow root (spec/flat_tree.md).
- `dom_is_shadow_top` (function) `include/dom.h:212` `int dom_is_shadow_top(const dom_index *idx, dom_node_id node);`
- `cycle` (function) `include/dom.h:237` `* Rejects a cycle (child being an ancestor of parent). Invalid handle / self / cycle * => DOM_ERR_NULL_ARG. */...`
- `parent` (function) `include/dom.h:264` `* child of parent (for the *_REF places) or an invalid handle => DOM_ERR_NULL_ARG. */ dom_status...`
- `dom_node_kind` (function) `include/dom.h:289` `int dom_node_kind(const dom_index *idx, dom_node_id node);` -- -- text and comment nodes (spec/dom.md 9) --- Character-data nodes get LAZY handles in the same arena: registered...
- `dom_tree_child_count` (function) `include/dom.h:304` `uint32_t dom_tree_child_count(dom_index *idx, dom_node_id node, int elements);`
- `dom_tree_text_content` (function) `include/dom.h:306` `const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len);` -- The same navigation inside the node's own tree (spec/js_dom.md 7k.3): a shadow root's top-level nodes, mirrored...
- `index` (function) `include/dom.h:315` `* stays valid in the index (not freed). Invalid handle / not-a-child => DOM_ERR_NULL_ARG. */ dom_status...`
- `length` (function) `include/dom.h:340` `* length (no children => an owned empty string). Uses a chain of fixed-size * blocks internally so there is no hard...`
- `process` (function) `include/dom.h:347` `* modules in the same process (style resolution). NULL for a bad or non-element * handle. Valid until the next...`
- `sight` (function) `include/dom.h:352` `* first sight (an innerHTML subtree has no handles until something asks). Registration * is not a tree change...`

## include/dom_debug.h
Depends on: `include/render_doc.h`
Imported by: `fuzz/fuzz_dom_debug.c`, `gui/browser_ui.c`, `src/dom_debug.c`, `src/freedom.c`, `tests/test_dom_debug.c`
- `dd_format` (function) `include/dom_debug.h:36` `size_t dd_format(const rd_doc *doc, char *out, size_t cap);` -- Formats doc into out[0..cap) as a NUL-terminated, line-oriented dump (see the spec for the stable format).
- `dd_format_css` (function) `include/dom_debug.h:41` `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap);` -- CSS inspector: dumps every block with its FULL resolved css_style fields as a compact property list.

## include/download.h
Imported by: `fuzz/fuzz_download.c`, `gui/bui_window.h`, `src/download.c`, `src/freedom.c`, `tests/test_download.c`
- `dl_should_download` (function) `include/download.h:43` `int dl_should_download(const char *content_type, const char *content_disposition);` -- 1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.
- `dl_is_text` (function) `include/download.h:47` `int dl_is_text(const char *content_type);` -- 1 when a document of this type is text to be read, not markup to be parsed: text/plain, JSON, XML, * scripts, style...
- `dl_is_text_path` (function) `include/download.h:50` `int dl_is_text_path(const char *path);` -- 1 when a document of this type is text to be read, not markup to be parsed: text/plain, JSON, XML, * scripts, style...
- `dl_text_page` (function) `include/download.h:54` `char *dl_text_page(const char *body, size_t len, const char *title, size_t *out_len);` -- The page that shows such a document: body escaped inside a <pre>, titled title (NULL = none), so * nothing in it is...
- `dl_image_page` (function) `include/download.h:59` `char *dl_image_page(const char *body, size_t len, const char *content_type, const char *path, size_t *out_len);` -- The page that shows one image: content_type (or, when it is NULL, the extension of path) names an image Freedom...
- `dl_is_image_page` (function) `include/download.h:64` `int dl_is_image_page(const char *html, size_t len);` -- 1 when html is exactly what dl_image_page makes: a page whose whole content is one image already inside it.
- `dl_original` (function) `include/download.h:68` `char *dl_original(const char *html, size_t len, char *type, size_t type_cap, size_t *out_len);` -- The bytes a page made by dl_text_page or dl_image_page was made from, for saving, with their type in * type.
- `literal` (function) `include/download.h:72` `* a static string literal (never freed). */ const char *dl_ext_for_type(const char *content_type);`
- `DL_ERR_OVERFLOW` (function) `include/download.h:81` `* DL_ERR_OVERFLOW (out left empty). url/content_disposition NULL => absent. */ dl_status dl_pick_name(const char...`
- `basename` (function) `include/download.h:86` `* sanitized basename (a name still containing '/' is rejected => DL_ERR_OVERFLOW, * so the path can never escape...`

## include/exact_key.h
Imported by: `fuzz/fuzz_exact_key.c`, `gui/bui_window.h`, `src/exact_key.c`, `tests/test_exact_key.c`
- `ek_init` (function) `include/exact_key.h:24` `void ek_init(ek_key *k);` -- exact_key (ek_) -- a cache key built by OBSERVING every input of what is cached, compared byte for byte...
- `ek_reset` (function) `include/exact_key.h:27` `void ek_reset(ek_key *k);` -- /* Largest key (anti-DoS); a bigger one is marked bad and never equals anything. #define EK_MAX_BYTES ((size_t)1 <<...
- `ek_put` (function) `include/exact_key.h:31` `void ek_put(ek_key *k, const void *p, size_t len);` -- Appends len bytes of p.
- `ek_equal` (function) `include/exact_key.h:34` `int ek_equal(const ek_key *a, const ek_key *b);` -- Appends len bytes of p.
- `ek_swap` (function) `include/exact_key.h:37` `void ek_swap(ek_key *a, ek_key *b);` -- Appends len bytes of p.
- `ek_free` (function) `include/exact_key.h:40` `void ek_free(ek_key *k);` -- Appends len bytes of p.

## include/ext_action.h
Depends on: `include/json_lite.h`
Imported by: `fuzz/fuzz_ext_action.c`, `include/ext_api.h`, `src/ext_action.c`, `tests/test_ext_action.c`
- `xc_new` (function) `include/ext_action.h:35` `xc_action *xc_new(const jsl_doc *d, int root);` -- /* Borrowed until the next call on the action.
- `xc_free` (function) `include/ext_action.h:36` `void xc_free(xc_action *a);`
- `xc_call_tab` (function) `include/ext_action.h:39` `uint32_t xc_call_tab(const char *what, const jsl_doc *d, int args);` -- const char    *badge;      /* "" none uint32_t       badge_bg, badge_fg; int            enabled; const char...
- `xc_call` (function) `include/ext_action.h:43` `int xc_call(xc_action *a, const char *what, const jsl_doc *d, int args, char **json, int *changed, const char **why);` -- Runs action.<what>(args...).
- `xc_view_of` (function) `include/ext_action.h:46` `void xc_view_of(const xc_action *a, uint32_t tab, xc_view *out);` -- Runs action.<what>(args...).
- `xc_tab_load` (function) `include/ext_action.h:49` `void xc_tab_load(xc_action *a, uint32_t tab);` -- Runs action.<what>(args...).
- `xc_tab_reset` (function) `include/ext_action.h:53` `int xc_tab_reset(xc_action *a, uint32_t tab, int gone);` -- tab has its new document: what belonged to the one before ends, what was set during the load * stays; with gone...


Next: [API_p11.md](API_p11.md)
