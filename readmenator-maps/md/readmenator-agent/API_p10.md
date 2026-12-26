# API (page 10 of 32)
Previous: [API_p9.md](API_p9.md)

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
- `dom_set_focus` (function) `include/dom.h:200` `void dom_set_focus(dom_index *idx, dom_node_id node, int visible);` -- Records node as the focused element the :focus* pseudo-classes match (DOM_NODE_NONE: none); * visible...
- `dom_set_shadow_top` (function) `include/dom.h:204` `void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on);` -- node is (on) or stops being a direct child of its parent's shadow root (spec/flat_tree.md).
- `dom_is_shadow_top` (function) `include/dom.h:205` `int dom_is_shadow_top(const dom_index *idx, dom_node_id node);`
- `cycle` (function) `include/dom.h:230` `* Rejects a cycle (child being an ancestor of parent). Invalid handle / self / cycle * => DOM_ERR_NULL_ARG. */...`
- `parent` (function) `include/dom.h:257` `* child of parent (for the *_REF places) or an invalid handle => DOM_ERR_NULL_ARG. */ dom_status...`
- `dom_node_kind` (function) `include/dom.h:282` `int dom_node_kind(const dom_index *idx, dom_node_id node);` -- -- text and comment nodes (spec/dom.md 9) --- Character-data nodes get LAZY handles in the same arena: registered...
- `dom_tree_child_count` (function) `include/dom.h:297` `uint32_t dom_tree_child_count(dom_index *idx, dom_node_id node, int elements);`
- `dom_tree_text_content` (function) `include/dom.h:299` `const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len);` -- The same navigation inside the node's own tree (spec/js_dom.md 7k.3): a shadow root's top-level nodes, mirrored...
- `index` (function) `include/dom.h:308` `* stays valid in the index (not freed). Invalid handle / not-a-child => DOM_ERR_NULL_ARG. */ dom_status...`
- `length` (function) `include/dom.h:333` `* length (no children => an owned empty string). Uses a chain of fixed-size * blocks internally so there is no hard...`
- `process` (function) `include/dom.h:340` `* modules in the same process (style resolution). NULL for a bad or non-element * handle. Valid until the next...`
- `sight` (function) `include/dom.h:345` `* first sight (an innerHTML subtree has no handles until something asks). Registration * is not a tree change...`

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

## include/ext_api.h
Depends on: `include/ext_action.h`, `include/ext_menu.h`
Imported by: `fuzz/fuzz_ext_api.c`, `gui/bui_window.h`, `src/ext_api.c`, `src/freedom.c`, `src/webext_store.c`, `tests/test_ext_api.c`, `tests/test_ext_host.c`
- `xa_new` (function) `include/ext_api.h:88` `xa_state *xa_new(void);`
- `xa_free` (function) `include/ext_api.h:89` `void xa_free(xa_state *s);`
- `xa_add_ext` (function) `include/ext_api.h:92` `int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len);` -- int             loading; const char     *pending;   /* the address being loaded, NULL = url uint64_t        doc...
- `xa_call` (function) `include/ext_api.h:96` `int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out);` -- Runs one call.
- `xa_result_free` (function) `include/ext_api.h:97` `void xa_result_free(xa_result *r);`
- `xa_set_caller` (function) `include/ext_api.h:102` `void xa_set_caller(xa_state *s, uint32_t tab);` -- The tab the next calls come from, as the trusted parent knows it (tabs.getCurrent); 0 = none (a * background, the...
- `xa_set_next_tab` (function) `include/ext_api.h:105` `void xa_set_next_tab(xa_state *s, uint32_t id);` -- The tab the next calls come from, as the trusted parent knows it (tabs.getCurrent); 0 = none (a * background, the...
- `res` (function) `include/ext_api.h:109` `* the flags in *res (its json is moved into the reply: nothing to free in res). Anything that is * not a call...`
- `xa_may_inject` (function) `include/ext_api.h:117` `int xa_may_inject(const xa_state *s, uint16_t ext, uint32_t uid);` -- 1 when ext may run code in window uid (a tab or frame of the last xa_set_tabs) as it is now: a * host permission...
- `xa_inject_message` (function) `include/ext_api.h:122` `char *xa_inject_message(const xa_result *r, uint64_t id, const char *text, size_t len, const char *meta, size_t...` -- The wire message that makes a window run injection r (spec/ext_inject.md): "i\t<id>\t{...}"; id 0 when no answer is...
- `xa_scripts_manifest` (function) `include/ext_api.h:127` `char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len);` -- ext's registered content scripts in the manifest's own shape (snake_case keys), as a JSON * array (owned; "[]" when...
- `rules` (function) `include/ext_api.h:130` `* and *rules its dynamic then session rules (JSON array), both malloc'd. 0, or -1 (none set). */ /* The persistent...`
- `xa_storage_restore` (function) `include/ext_api.h:139` `int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len);` -- Replaces ext's local and sync areas with an image from xa_storage_dump, after checking ALL of it * (known area, key...
- `xa_set_tabs` (function) `include/ext_api.h:143` `int xa_set_tabs(xa_state *s, const xa_tab *tabs, size_t n);` -- The window's tabs now, for tabs.query/tabs.get.
- `xa_tab_events` (function) `include/ext_api.h:147` `char *xa_tab_events(const xa_state *s, uint16_t ext, size_t *len);` -- What the last xa_set_tabs that returned 1 changed, as the wire message ext's background gets *...
- `xa_action_view` (function) `include/ext_api.h:150` `void xa_action_view(const xa_state *s, uint16_t ext, uint32_t tab, xc_view *out);` -- What the last xa_set_tabs that returned 1 changed, as the wire message ext's background gets *...
- `xa_action_clicked` (function) `include/ext_api.h:154` `char *xa_action_clicked(const xa_state *s, uint16_t ext, uint32_t id, size_t *len);` -- The user pressed ext's toolbar button, which has no popup: action.onClicked(tab) for tab id, as the * same wire message.
- `xa_menu_rows` (function) `include/ext_api.h:157` `size_t xa_menu_rows(const xa_state *s, uint16_t ext, const xu_ctx *c, xu_row *rows, size_t cap);` -- The user pressed ext's toolbar button, which has no popup: action.onClicked(tab) for tab id, as the * same wire message.
- `NULL` (function) `include/ext_api.h:160` `* NULL (gone, disabled). *kept: the change must be stored (xa_storage_dump). */ char *xa_menu_clicked(xa_state *s...`
- `xa_grant_active_tab` (function) `include/ext_api.h:167` `int xa_grant_active_tab(xa_state *s, uint16_t ext, uint32_t id);` -- activeTab (spec/ext_pages.md 7): the user invoked ext's action on tab `id` (a uid of the last xa_set_tabs).
- `xa_net_state` (function) `include/ext_api.h:169` `int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size_t *rules_len);`

## include/ext_buf.h
Imported by: `src/ext_action.c`, `src/ext_api.c`, `src/ext_menu.c`
- `xb_put` (function) `include/ext_buf.h:16` `static inline void xb_put(xb *b, const char *s, size_t l)`
- `xb_puts` (function) `include/ext_buf.h:32` `static inline void xb_puts(xb *b, const char *s)`
- `xb_str` (function) `include/ext_buf.h:35` `static inline void xb_str(xb *b, const char *s, size_t l)` -- while (c < b->n + l + 1) c *= 2; char *g = (char *)realloc(b->p, c); if (g == NULL) { b->bad = 1; return; } b->p =...

## include/ext_host.h
Depends on: `include/web_request.h`, `include/webext_store.h`
Imported by: `gui/bui_window.h`, `src/ext_host.c`, `src/freedom.c`, `tests/test_ext_host.c`
- `xh_group_start` (function) `include/ext_host.h:47` `xh_group *xh_group_start(const wxs_store *s, const xh_net *net, int verbose);` -- Starts a host for every extension of s that has a background.
- `xh_group_fd` (function) `include/ext_host.h:50` `int xh_group_fd(const xh_group *g);` -- Starts a host for every extension of s that has a background.
- `xh_group_has` (function) `include/ext_host.h:53` `int xh_group_has(const xh_group *g, uint16_t ext);` -- Starts a host for every extension of s that has a background.
- `xh_group_post` (function) `include/ext_host.h:57` `int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len);` -- Queues one wire message for extension ext's background.
- `xh_group_take` (function) `include/ext_host.h:60` `size_t xh_group_take(xh_group *g, xh_out *out, size_t cap);` -- Queues one wire message for extension ext's background.
- `xh_filter_body` (function) `include/ext_host.h:72` `int xh_filter_body(xh_group *g, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **body, size_t *len);` -- filterResponseData: hands the body of answered request r to every background that asked for it, in install order...
- `xh_gate_set` (function) `include/ext_host.h:85` `void xh_gate_set(xh_gate *t, xh_group *g);` -- define XH_GATE_INIT { PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER, NULL, 0, 0 }
- `xh_gate_filter` (function) `include/ext_host.h:89` `int xh_gate_filter(xh_gate *t, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **body, size_t *len);`
- `xh_group_free` (function) `include/ext_host.h:92` `void xh_group_free(xh_group *g);` -- pthread_mutex_t mu; pthread_cond_t  cv; xh_group       *g; unsigned        users; uint64_t        seq;      /*...

## include/ext_inject.h
Imported by: `fuzz/fuzz_ext_inject.c`, `gui/bui_window.h`, `src/ext_inject.c`, `tests/test_ext_inject.c`
- `xj_new` (function) `include/ext_inject.h:31` `xj_table *xj_new(void);`
- `xj_free` (function) `include/ext_inject.h:32` `void xj_free(xj_table *t);`
- `id` (function) `include/ext_inject.h:35` `* Returns its id (> 0), or 0 when the table is full, OOM or an argument is invalid. */ uint64_t xj_open(xj_table *t...`
- `xj_parse` (function) `include/ext_inject.h:40` `int xj_parse(const char *d, size_t len, uint64_t *id, const char **body, size_t *blen);` -- Opens an injection into n windows (uids nonzero; frames[i] is the frameId reported for each). * Returns its id (>...
- `xj_answer` (function) `include/ext_inject.h:44` `int xj_answer(xj_table *t, uint64_t id, uint32_t uid, uint16_t ext, const char *body, size_t blen, xj_done *out);` -- Window uid answers for ext.
- `xj_gone` (function) `include/ext_inject.h:48` `size_t xj_gone(xj_table *t, uint32_t uid, uint64_t id, xj_done *out, size_t cap);` -- Window uid cannot answer injection id (id 0: any, the window is gone; what it asked is * forgotten too).
- `xj_bg_gone` (function) `include/ext_inject.h:51` `void xj_bg_gone(xj_table *t, uint16_t ext);` -- Window uid cannot answer injection id (id 0: any, the window is gone; what it asked is * forgotten too).
- `xj_live` (function) `include/ext_inject.h:53` `size_t xj_live(const xj_table *t);`
- `xj_done_free` (function) `include/ext_inject.h:54` `void xj_done_free(xj_done *d);`

## include/ext_install.h
Imported by: `fuzz/fuzz_ext_install.c`, `gui/bui_window.h`, `src/ext_install.c`, `tests/test_ext_install.c`
- `xi_offer` (function) `include/ext_install.h:46` `int xi_offer(const char *url, const char *content_type);` -- 1 when the response is a package to offer: a package Content-Type, or a URL path ending in * .xpi/.crx (query and...
- `xi_stem` (function) `include/ext_install.h:53` `int xi_stem(const char *id, char *out, size_t cap);` -- id as the stem of the file its package is kept in (the id of the installed extension): 1, or 0 when * nothing usable...
- `xi_status_text` (function) `include/ext_install.h:56` `const char *xi_status_text(xi_status st);` -- id as the stem of the file its package is kept in (the id of the installed extension): 1, or 0 when * nothing usable...

## include/ext_menu.h
Depends on: `include/json_lite.h`
Imported by: `fuzz/fuzz_ext_menu.c`, `include/ext_api.h`, `include/page_menu.h`, `src/ext_api.c`, `src/ext_menu.c`, `tests/test_ext_menu.c`
- `xu_new` (function) `include/ext_menu.h:43` `xu_menu *xu_new(void);`
- `xu_free` (function) `include/ext_menu.h:44` `void xu_free(xu_menu *m);`
- `xu_clear` (function) `include/ext_menu.h:45` `void xu_clear(xu_menu *m);`
- `xu_create` (function) `include/ext_menu.h:48` `int xu_create(xu_menu *m, const jsl_doc *d, int props, const char **why);` -- typedef struct xu_row { char    label[XU_LABEL_MAX]; char    id[XU_ID_MAX];      /* for xu_click xu_type type; int...
- `xu_update` (function) `include/ext_menu.h:49` `int xu_update(xu_menu *m, const jsl_doc *d, int id, int props, const char **why);`
- `xu_remove` (function) `include/ext_menu.h:50` `int xu_remove(xu_menu *m, const jsl_doc *d, int id, const char **why);`
- `xu_rows` (function) `include/ext_menu.h:53` `size_t xu_rows(const xu_menu *m, const xu_ctx *c, xu_row *rows, size_t cap);` -- int     depth, checked, enabled; int     group;              /* a parent: it opens nothing and is not chosen }...
- `xu_click` (function) `include/ext_menu.h:57` `char *xu_click(xu_menu *m, const char *id, const xu_ctx *c);` -- The user chose id: its new state, and the `info` object as JSON (owned).
- `xu_dump` (function) `include/ext_menu.h:60` `char *xu_dump(const xu_menu *m);` -- The user chose id: its new state, and the `info` object as JSON (owned).
- `xu_restore` (function) `include/ext_menu.h:61` `xu_menu *xu_restore(const char *json, size_t len);`

## include/ext_msg.h
Imported by: `fuzz/fuzz_ext_msg.c`, `gui/bui_window.h`, `src/ext_msg.c`, `tests/test_ext_msg.c`, `tests/test_webext.c`
- `xm_parse` (function) `include/ext_msg.h:33` `int xm_parse(const char *d, size_t len, xm_parsed *out);` -- 0 and *out for a well-formed message, -1 otherwise (unknown kind, bad or oversized id, * missing separators, empty...
- `xm_format` (function) `include/ext_msg.h:37` `size_t xm_format(char kind, uint64_t n, const char *json, size_t jl, char *out, size_t cap);` -- Writes "<kind>\t<n>\t" + json[0..jl) into out (cap bytes, NUL added). * Returns the length, or 0 when it does not...
- `xm_init` (function) `include/ext_msg.h:69` `void xm_init(xm_router *x);`
- `xm_open` (function) `include/ext_msg.h:73` `uint64_t xm_open(xm_router *x, xm_dir dir, uint32_t from_uid, uint32_t to_uid, uint64_t local, uint16_t ext);` -- Opens a request and returns its parent id (> 0), or 0 when the table is full or an * argument is invalid (a to-tab...
- `xm_close` (function) `include/ext_msg.h:79` `int xm_close(xm_router *x, uint64_t id, uint32_t replier_uid, uint16_t ext, xm_req *out);` -- Closes request id when `replier_uid` (XM_BG_UID for a background) answering for extension `ext` is exactly the one...
- `out` (function) `include/ext_msg.h:82` `* answer is closed and copied to out (up to cap) so the asker can be told, and every port it * held is closed and...`
- `xm_bg_gone` (function) `include/ext_msg.h:87` `size_t xm_bg_gone(xm_router *x, uint16_t ext, xm_req *out, size_t cap);` -- Window uid is gone: every request it asked is closed silently, every request it had to answer is closed and copied...
- `xm_live` (function) `include/ext_msg.h:89` `size_t xm_live(const xm_router *x);`
- `xm_ports_live` (function) `include/ext_msg.h:90` `size_t xm_ports_live(const xm_router *x);`
- `xm_from_window` (function) `include/ext_msg.h:116` `int xm_from_window(xm_router *x, const xm_sender *s, uint16_t ext, const char *d, size_t len, xm_delivery *out);` -- A content script of extension ext in window s spoke (`d`, `len` = one wire message).
- `xm_from_bg` (function) `include/ext_msg.h:120` `int xm_from_bg(xm_router *x, uint16_t ext, const char *d, size_t len, xm_delivery *out);` -- A content script of extension ext in window s spoke (`d`, `len` = one wire message).
- `xm_notice` (function) `include/ext_msg.h:124` `int xm_notice(const xm_req *q, xm_delivery *out);` -- The notice for what xm_gone/xm_bg_gone closed: "x" (no answer) to whoever asked a request, * "d" (disconnect) to the...
- `xm_delivery_free` (function) `include/ext_msg.h:126` `void xm_delivery_free(xm_delivery *d);`

## include/ext_persist.h
Depends on: `include/local_store.h`
Imported by: `gui/bui_addons.c`, `gui/bui_ext.c`, `src/ext_persist.c`, `tests/test_ext_persist.c`
- `xp_file_name` (function) `include/ext_persist.h:33` `int xp_file_name(const uint8_t key[LS_KEY_LEN], const char *ext_id, char out[XP_NAME_LEN + 1]);` -- #define XP_DIR        "extdata" #define XP_NAME_LEN   64u                       /* hex of a SHA-256 MAC #define...
- `xp_free` (function) `include/ext_persist.h:43` `void xp_free(uint8_t *buf, size_t len);`


Next: [API_p11.md](API_p11.md)
