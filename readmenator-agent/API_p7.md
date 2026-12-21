# API (page 7 of 22)
Previous: [API_p6.md](API_p6.md)

## include/css_computed.h
Depends on: `include/css.h`
Imported by: `src/css_computed.c`, `src/js_cssom.c`, `src/tab_internal.h`, `tests/test_css_computed.c`
- `ccm_get` (function) `include/css_computed.h:30` `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap);` -- Writes the computed value of the kebab-case property `prop` into out (cap bytes, NUL terminated).
- `ccm_ua_display` (function) `include/css_computed.h:33` `const char *ccm_ua_display(const char *tag);` -- Writes the computed value of the kebab-case property `prop` into out (cap bytes, NUL terminated).
- `ccm_property_count` (function) `include/css_computed.h:36` `size_t ccm_property_count(void);` -- Writes the computed value of the kebab-case property `prop` into out (cap bytes, NUL terminated).
- `ccm_property_name` (function) `include/css_computed.h:37` `const char *ccm_property_name(size_t i);`

## include/css_counter.h
Imported by: `fuzz/fuzz_css_counter.c`, `include/css.h`, `src/css_counter.c`, `tests/test_css_counter.c`
- `cnt_hash` (function) `include/css_counter.h:34` `unsigned cnt_hash(const char *name, size_t len);` -- FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive).
- `written` (function) `include/css_counter.h:37` `* written (0 for `none`) or -1 when invalid. `dflt` is the value of an entry with no * integer: 0 for reset, 1 for...`
- `cnt_parse_content` (function) `include/css_counter.h:44` `int cnt_parse_content(const char *val, char *out, size_t cap);` -- Parses a `content` value that uses counter()/counters().
- `cnt_is_marker` (function) `include/css_counter.h:45` `int cnt_is_marker(const char *s);`
- `cnt_format` (function) `include/css_counter.h:49` `size_t cnt_format(int style, long value, char *out, size_t cap);` -- Formats `value` in `style` (unknown or unrepresentable falls back to decimal). * Returns the length written; always...
- `cnt_state_new` (function) `include/css_counter.h:52` `cnt_state *cnt_state_new(void);`
- `cnt_state_free` (function) `include/css_counter.h:53` `void cnt_state_free(cnt_state *s);`
- `cnt_reset` (function) `include/css_counter.h:58` `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n);` -- An element at tree depth `depth` runs these in order: reset, increment, then set (CSS Lists 3 section 4.3)....
- `cnt_increment` (function) `include/css_counter.h:59` `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n);`
- `cnt_set` (function) `include/css_counter.h:60` `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n);`
- `cnt_leave` (function) `include/css_counter.h:63` `void cnt_leave(cnt_state *s, int depth);` -- The children of an element have all been walked: drop what they created * (instances created at depth >= `depth`...
- `cnt_resolve` (function) `include/css_counter.h:70` `size_t cnt_resolve(const cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx, char *out, size_t cap);` -- Expands a marker against the live state.

## include/css_decl.h
Depends on: `include/css.h`, `include/css_select.h`
Imported by: `include/css_box.h`, `include/css_gradient.h`, `include/css_mask.h`, `include/css_text.h`, `src/css_box.c`, `src/css_gradient.c`, `src/css_internal.h`, `src/css_text.c`, `src/css_values.c`, `src/page_view_internal.h`, `tests/test_css_box.c`, `tests/test_css_text.c`
- `order` (function) `include/css_decl.h:50` `* The four margin slots are contiguous in CSS shorthand order (top,right,bottom, * left);`
- `contiguous` (function) `include/css_decl.h:65` `* contiguous (dx,dy,color) so expand_shadow writes them as a group. */ P_FONTFAMILY, P_TEXTTRANSFORM...`
- `part` (function) `include/css_decl.h:220` `* each P_CLIP_* edge adds to its px part (the other half of a <length-percentage>). */ P_CLIP_TOP_PM...`

## include/css_gradient.h
Depends on: `include/css_decl.h`
Imported by: `gui/bui_window.h`, `src/css_gradient.c`, `src/css_internal.h`, `src/css_mask.c`, `src/tab_internal.h`, `tests/test_css_gradient.c`
- `cg_first_url` (function) `include/css_gradient.h:13` `int cg_first_url(const char *val, char *out, size_t outcap);` -- The first url(...) token of val, unquoted and trimmed, into out.
- `cg_expand_bg_image` (function) `include/css_gradient.h:15` `int cg_expand_bg_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...`
- `cg_expand_background` (function) `include/css_gradient.h:17` `int cg_expand_background(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...`
- `width` (function) `include/css_gradient.h:21` `* width (x, rx) or height (y, ry);`
- `out` (function) `include/css_gradient.h:36` `* Returns 1 and fills *out (defaults first) when seg is a valid prelude, 0 when seg is not * one (it is a colour...`
- `cg_radial_len_px` (function) `include/css_gradient.h:41` `double cg_radial_len_px(int enc, double dim);` -- The first comma segment of a radial-gradient() argument list, when it is a prelude.
- `zero` (function) `include/css_gradient.h:45` `* floored at a hair above zero (the spec paints the last colour for a degenerate size) and * never non-finite. Pure....`
- `cg_parse_linear` (function) `include/css_gradient.h:55` `int cg_parse_linear(const char *fn, int *angle, int *colors, int *positions);` -- Parses one `linear-gradient(...)` function (the whole text, nothing around it) into its angle (CSS degrees), packed...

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
- `cix_build` (function) `include/css_index.h:34` `void cix_build(const css_sel *sels, size_t n, cix_index *idx);` -- Builds the index over sels[0,n) into *idx, overwriting it (a built index must be * cix_free'd first).
- `cix_build_ptrs` (function) `include/css_index.h:37` `void cix_build_ptrs(css_sel *const *sels, size_t n, cix_index *idx);` -- Builds the index over sels[0,n) into *idx, overwriting it (a built index must be * cix_free'd first).
- `cix_free` (function) `include/css_index.h:40` `void cix_free(cix_index *idx);` -- Builds the index over sels[0,n) into *idx, overwriting it (a built index must be * cix_free'd first).
- `index` (function) `include/css_index.h:44` `* index (the caller then scans linearly). */ size_t cix_candidates(const cix_index *idx, const css_element *el...`

## include/css_length.h
Imported by: `src/css_box.c`, `src/css_gradient.c`, `src/css_internal.h`, `src/css_length.c`, `src/css_mq.c`, `src/css_text.c`, `src/css_values.c`, `src/page_view_internal.h`, `tests/test_css_length.c`
- `prelude` (function) `include/css_length.h:106` `* correct context for a media query prelude (whose `em` is defined to use the * initial font size, never the...`
- `cl_unit_is_font_relative` (function) `include/css_length.h:164` `* cl_unit_is_font_relative() draws. */ /* * Re-fits a resolved length to a different font-size: * * used = px + em *...`
- `cl_unit_font_ratio` (function) `include/css_length.h:189` `double cl_unit_font_ratio(const char *unit, size_t unit_len);` -- How many px one of `unit` is worth per 1px of font-size -- the per-unit derivative behind cl_lp.em.
- `here` (function) `include/css_length.h:193` `* Every input cl_resolve accepts resolves identically here (with has_pct 0);`
- `length` (function) `include/css_length.h:213` `* * A basis that is not a usable length (negative, zero, non-finite) contributes * nothing, but the absolute...`
- `cl_number` (function) `include/css_length.h:237` `int cl_number(const char *s, double *out, const char **endp);` -- Returns 1 on success, writing *out and pointing *endp at the first unconsumed character; 0 if there is no number there.
- `cl_is_length_unit` (function) `include/css_length.h:253` `int cl_is_length_unit(const char *unit, size_t unit_len);` -- Non-zero when `unit` names a <length> unit at all (any of the three families * plus px).
- `cl_cq_rewrite` (function) `include/css_length.h:275` `size_t cl_cq_rewrite(const char *s, double w, double h, double fw, double fh, char *out, size_t cap);` -- Container query length units (CSS Contain 3 section 6; spec/css_length.md section 12).
- `cl_has_cq_units` (function) `include/css_length.h:279` `int cl_has_cq_units(const char *s);` -- Container query length units (CSS Contain 3 section 6; spec/css_length.md section 12).

## include/css_mask.h
Depends on: `include/css_decl.h`
Imported by: `gui/bui_window.h`, `src/css_internal.h`, `src/css_mask.c`, `tests/test_css_mask.c`
- `cm_is_mask_prop` (function) `include/css_mask.h:28` `int cm_is_mask_prop(const char *prop);` -- One decoded layer. angle is CSS degrees; alpha[] is 0..255; pos[] is per-mille, -1 = evenly * spaced. kind 0 = no...
- `malformed` (function) `include/css_mask.h:31` `* the value is unsupported or malformed (the caller drops the declaration). */ int cm_expand(const char *prop, const...`
- `cm_encode_layer` (function) `include/css_mask.h:35` `void cm_encode_layer(const cm_layer *l, int *meta, int *alphas, int *poss);` -- Expands one mask declaration into cascade slots.
- `cm_decode_layer` (function) `include/css_mask.h:36` `void cm_decode_layer(int meta, int alphas, int poss, cm_layer *out);`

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
Imported by: `fuzz/fuzz_css.c`, `include/css_chain.h`, `include/css_decl.h`, `include/css_index.h`, `src/css_atrule.c`, `src/css_box.c`, `src/css_chain.c`, `src/css_gradient.c`, `src/css_internal.h`, `src/css_select.c`, `src/css_text.c`, `src/css_values.c`, `src/css_vars.c`, `src/dom.c`, `src/sheet_cache.c`, `tests/test_css.c`
- `csel_compact_size` (function) `include/css_select.h:178` `size_t csel_compact_size(int nparts);` -- Bytes a selector with `nparts` compounds needs: the header plus the compounds it uses.
- `csel_compact_dup` (function) `include/css_select.h:183` `css_sel *csel_compact_dup(const css_sel *sel);` -- Heap copy of *sel holding only the compounds in use (free()d by the caller); NULL on OOM or a selector with nparts...
- `csel_parse` (function) `include/css_select.h:187` `int csel_parse(const char *s, size_t a, size_t b, css_sel *sel);` -- Parses the complex selector s[a,b) into *sel (spec computed; order/rule left to * the caller).
- `csel_expand_is` (function) `include/css_select.h:207` `int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap, size_t *nout);`
- `csel_is_shadow_scoped` (function) `include/css_select.h:211` `int csel_is_shadow_scoped(const css_sel *sel);` -- repeatedly while the result still qualifies (nested :is()).
- `document` (function) `include/css_select.h:214` `* of the document (css_sel.pierces == 0) does not style it. */ int csel_in_shadow(const css_element *el);`
- `csel_state_hit` (function) `include/css_select.h:218` `int csel_state_hit(const css_sel *sel, unsigned bits, const css_element *el);` -- True when el belongs to a shadow tree whose root is encapsulated (CSS Scoping 1 section 3): a rule * of the document...
- `csel_matches` (function) `include/css_select.h:227` `int csel_matches(const css_sel *sel, const css_element *el, const char *target_id, int allow_pseudo_el, int...` -- True if *sel matches element *el against its ancestor chain. target_id (optional) is the URL fragment for :target...
- `csel_element_feature_bits` (function) `include/css_select.h:235` `unsigned long long csel_element_feature_bits(const css_element *e);` -- Ancestor filter. csel_element_feature_bits: the bits of one element's tag, id and classes (two bits per feature...
- `csel_anc_reject` (function) `include/css_select.h:236` `static inline int csel_anc_reject(const css_sel *sel, const css_element *el)`
- `conservative` (function) `include/css_select.h:243` `* Pure and conservative (anything unrecognised answers 1). A selector that answers 0 matches * from the element's...`
- `identifier` (function) `include/css_select.h:249` `* A selector identifier (tag, .class, #id) is read with CSS escapes decoded * (`.md\:flex` is the class "md:flex")...`
- `csel_emit_utf8` (function) `include/css_select.h:261` `size_t csel_emit_utf8(unsigned int cp, char *out);`
- `csel_unescape` (function) `include/css_select.h:263` `void csel_unescape(char *dst, size_t cap, const char *src, size_t n);` -- A selector identifier (tag, .class, #id) is read with CSS escapes decoded (`.md\:flex` is the class "md:flex") and...
- `csel_escape_len` (function) `include/css_select.h:265` `size_t csel_escape_len(const char *s, size_t i, size_t b);` -- does not fit is FOLDED: its first CSEL_FOLD_PREFIX bytes, CSEL_FOLD_MARK (a byte no identifier contains) and 16 hex...
- `csel_ident_fold` (function) `include/css_select.h:267` `void csel_ident_fold(const char *src, size_t len, char *dst);` -- csel_ident_eq folds the element's token the same way, so a CSS Modules name such as...
- `csel_ident_eq` (function) `include/css_select.h:269` `int csel_ident_eq(const char *stored, const char *tok, size_t tlen);` -- instead of being truncated and never matching. #define CSEL_FOLD_PREFIX   40u #define CSEL_FOLD_MARK     '\x1f'...
- `csel_read_ident` (function) `include/css_select.h:272` `int csel_read_ident(const char *s, size_t *ip, size_t b, char *dst, int lower);` -- Reads an identifier at s[*ip] (escapes decoded, non-ASCII kept, lowercased when * lower != 0) into dst (CSS_TOK_MAX).
- `csel_decl_end` (function) `include/css_select.h:277` `size_t csel_decl_end(const char *s, size_t i, size_t b, int stop_brace);` -- Index of the ';' ending the declaration that starts at s[i] (or of a '}' when stop_brace), or b: separators inside...
- `csel_lower_ch` (function) `include/css_select.h:281` `static inline char csel_lower_ch(char c)`
- `csel_ci_eq` (function) `include/css_select.h:285` `static inline int csel_ci_eq(const char *a, const char *b)`
- `csel_ci_starts` (function) `include/css_select.h:294` `static inline int csel_ci_starts(const char *a, const char *p)` -- static inline char csel_lower_ch(char c) { return (c >= 'A' && c <= 'Z') ?
- `csel_span_eq` (function) `include/css_select.h:303` `static inline int csel_span_eq(const char *a, const char *b, size_t n, int ci)` -- } return *a == '\0' && *b == '\0'; } /* True if a starts with the (lowercase) prefix p, case-insensitively. static...
- `csel_substr` (function) `include/css_select.h:314` `static inline int csel_substr(const char *hay, const char *needle, int ci)` -- Substring test (used both to drop any value carrying url() — always ci — and by * the attribute `*=` operator).
- `csel_ident_ch` (function) `include/css_select.h:322` `static inline int csel_ident_ch(char c)`

## include/css_text.h
Depends on: `include/css_decl.h`
Imported by: `src/css_internal.h`, `src/css_text.c`, `tests/test_css_text.c`
- `ct_interp_fontfamily` (function) `include/css_text.h:10` `int ct_interp_fontfamily(const char *v);`
- `ct_interp_texttransform` (function) `include/css_text.h:11` `int ct_interp_texttransform(const char *v);`
- `ct_interp_opacity` (function) `include/css_text.h:12` `int ct_interp_opacity(const char *v);`
- `ct_interp_valign` (function) `include/css_text.h:13` `int ct_interp_valign(const char *v);`
- `ct_expand_valign` (function) `include/css_text.h:14` `int ct_expand_valign(const char *val, css_decl *dst, int cap);`
- `ct_interp_transition_property` (function) `include/css_text.h:15` `int ct_interp_transition_property(const char *v);`
- `ct_interp_whitespace` (function) `include/css_text.h:16` `int ct_interp_whitespace(const char *v);`
- `ct_interp_tabsize` (function) `include/css_text.h:17` `int ct_interp_tabsize(const char *v);`
- `ct_interp_textdeco_style` (function) `include/css_text.h:18` `int ct_interp_textdeco_style(const char *v);`
- `ct_interp_textdeco_thickness` (function) `include/css_text.h:19` `int ct_interp_textdeco_thickness(const char *v);`
- `ct_interp_aspect_ratio` (function) `include/css_text.h:20` `int ct_interp_aspect_ratio(const char *v, int *num, int *den);`
- `ct_interp_direction` (function) `include/css_text.h:21` `int ct_interp_direction(const char *v);`
- `ct_interp_liststyle` (function) `include/css_text.h:22` `int ct_interp_liststyle(const char *v);`
- `ct_interp_spacing` (function) `include/css_text.h:23` `int ct_interp_spacing(const char *v, int *out);`
- `ct_emit_spacing` (function) `include/css_text.h:24` `int ct_emit_spacing(css_decl *dst, int cap, int slot, const char *val);`
- `ct_expand_shadow` (function) `include/css_text.h:25` `int ct_expand_shadow(const char *val, css_decl *dst, int cap);`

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

## include/data_url.h
Imported by: `fuzz/fuzz_data_url.c`, `gui/bui_window.h`, `src/data_url.c`, `src/image_loader.c`, `src/js_canvas.c`, `src/render_doc.c`, `src/render_policy.c`, `src/svg_raster.c`, `src/tab_child_css.c`, `src/tab_child_js.c`, `src/tab_internal.h`, `src/webfont.c`, `src/webfont_load.c`, `tests/test_data_url.c`
- `allocation` (function) `include/data_url.h:21` `* * du_base64_payload does no allocation (it only slices the caller's url string);`
- `du_is_data_url` (function) `include/data_url.h:46` `int du_is_data_url(const char *url);` -- 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/ logo/image, bounding the allocation...
- `worker` (function) `include/data_url.h:59` `* the confined worker (du_decode). */ du_status du_shape_ok(const char *url);`
- `closed` (function) `include/data_url.h:65` `* 4 fails closed (DU_ERR_BAD_BASE64) -- never decodes a partial prefix. * b64/out/out_len == NULL (with b64_len !=...`

## include/disk_store.h
Depends on: `include/local_store.h`
Imported by: `src/disk_store.c`, `src/ext_persist.c`, `src/http_cache.c`, `src/profile.c`, `tests/test_disk_store.c`
- `ds_free` (function) `include/disk_store.h:47` `void ds_free(uint8_t *buf, size_t len);` -- Reads and decrypts path.

## include/dnr.h
Imported by: `fuzz/fuzz_dnr.c`, `include/webext_store.h`, `src/dnr.c`, `tests/test_dnr.c`
- `dnr_new` (function) `include/dnr.h:45` `dnr_engine *dnr_new(void);`
- `exceeded` (function) `include/dnr.h:50` `* file is not a JSON array or a bound would be exceeded (nothing of it is kept then). */ long...`
- `dnr_finish` (function) `include/dnr.h:54` `int dnr_finish(dnr_engine *e);` -- Adds one rule-resource file (a JSON array of rules) of extension ext (0-based, the load order).
- `dnr_rule_count` (function) `include/dnr.h:56` `size_t dnr_rule_count(const dnr_engine *e);`
- `dnr_redirect_paths` (function) `include/dnr.h:64` `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap);` -- The distinct redirect paths of extension ext, at most cap of them, into out (pointers into * the engine, valid until...
- `dnr_url_filter_match` (function) `include/dnr.h:70` `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url);` -- The distinct redirect paths of extension ext, at most cap of them, into out (pointers into * the engine, valid until...
- `dnr_type_from_name` (function) `include/dnr.h:73` `int dnr_type_from_name(const char *name);` -- The distinct redirect paths of extension ext, at most cap of them, into out (pointers into * the engine, valid until...
- `dnr_free` (function) `include/dnr.h:75` `void dnr_free(dnr_engine *e);`

## include/dnr_regex.h
Imported by: `fuzz/fuzz_dnr_regex.c`, `src/dnr.c`, `src/dnr_regex.c`, `src/ext_api.c`, `tests/test_dnr_regex.c`
- `drx_search` (function) `include/dnr_regex.h:33` `int drx_search(const drx *r, const char *text, size_t len);` -- #define DRX_MAX_REPEAT  1000u   /* n and m of {n,m}, as RE2 typedef enum drx_status { DRX_OK = 0, DRX_ERR_SYNTAX...
- `drx_search_slow` (function) `include/dnr_regex.h:37` `int drx_search_slow(const drx *r, const char *text, size_t len);` -- Reference search by backtracking over the parsed tree (the fuzz oracle): 1, 0, or -1 when its * step budget ran out.
- `drx_free` (function) `include/dnr_regex.h:39` `void drx_free(drx *r);`

## include/doc_title.h
Imported by: `fuzz/fuzz_doc_title.c`, `gui/bui_window.h`, `src/doc_title.c`, `tests/test_doc_title.c`
- `dt_scan` (function) `include/doc_title.h:20` `int dt_scan(const char *html, size_t len, char *out, size_t cap);` -- Writes the text of the document's first <title> into out (NUL-terminated, valid UTF-8, whitespace collapsed and...

## include/dom.h
Depends on: `include/html_parse.h`
Imported by: `fuzz/fuzz_anchor.c`, `fuzz/fuzz_dom.c`, `fuzz/fuzz_js_dom.c`, `include/anchor.h`, `include/box_hit.h`, `include/js_dom.h`, `include/js_geom.h`, `include/page_view.h`, `src/dom.c`, `src/html_parse.c`, `src/js_dom.c`, `src/js_dom_internal.h`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/js_named.c`, `src/page_view_internal.h`, `src/tab_internal.h`, `tests/test_anchor.c`, `tests/test_dom.c`, `tests/test_js_dom.c`, `tests/test_js_env.c`, `tests/test_js_event_target.c`, `tests/test_js_native.c`, `tests/test_js_reflect.c`, `tests/test_page_view.c`
- `dom_free` (function) `include/dom.h:48` `void dom_free(dom_index *idx);` -- Builds the index over an already-parsed document. doc must outlive *out. doc == NULL / out == NULL =>...
- `dom_node_count` (function) `include/dom.h:51` `size_t dom_node_count(const dom_index *idx);` -- Builds the index over an already-parsed document. doc must outlive *out. doc == NULL / out == NULL =>...
- `tree` (function) `include/dom.h:59` `* tree (the index only grows, so a node a script removed is still registered and must not be * found);`
- `dom_is_connected` (function) `include/dom.h:67` `int dom_is_connected(const dom_index *idx, dom_node_id node);` -- Nonzero iff node is a valid element that is IN the document tree (a node a script * detached stays indexed but is...
- `count` (function) `include/dom.h:70` `* match count (which may exceed cap, so the caller can size a buffer). */ /* getElementsByTagName: the elements IN...`
- `dom_get_by_tag` (function) `include/dom.h:75` `size_t dom_get_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap);`
- `dom_get_by_class` (function) `include/dom.h:77` `size_t dom_get_by_class(const dom_index *idx, const char *cls, dom_node_id *out, size_t cap);`
- `element` (function) `include/dom.h:108` `* every custom element (Reddit's login sent each field twice). The engine's own walks keep the * piercing variants...`
- `dom_tree_query_selector_all` (function) `include/dom.h:111` `size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root, const char *selector, dom_node_id *out...`
- `dom_in_shadow_tree` (function) `include/dom.h:115` `int dom_in_shadow_tree(const dom_index *idx, dom_node_id node);` -- The same, within root's own TREE (DOM 4.2.6 "descendant"): never past a shadow root's top-level node below root...
- `dom_matches` (function) `include/dom.h:118` `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector);` -- The same, within root's own TREE (DOM 4.2.6 "descendant"): never past a shadow root's top-level node below root...
- `dom_document_position` (function) `include/dom.h:128` `size_t dom_document_position(const dom_index *idx, dom_node_id node);` -- Nearest element at or above node matching the selector list, or DOM_NODE_NONE * (Element.closest). dom_node_id...
- `dom_precedes` (function) `include/dom.h:131` `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b);` -- Nearest element at or above node matching the selector list, or DOM_NODE_NONE * (Element.closest). dom_node_id...
- `dom_tag_name` (function) `include/dom.h:145` `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len);` -- int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b); /* Node at the given document-order position...
- `dom_get_attribute` (function) `include/dom.h:148` `const char *dom_get_attribute(const dom_index *idx, dom_node_id node, const char *name, size_t *len);` -- dom_node_id dom_node_at(const dom_index *idx, size_t position); /* --- navigation (element-only; DOM_NODE_NONE at...
- `dom_attribute_names` (function) `include/dom.h:155` `size_t dom_attribute_names(const dom_index *idx, dom_node_id node, const char **names, size_t *lens, size_t cap);` -- Qualified names of node's attributes, in document order, written to names[] (borrowed, valid while idx/doc are...
- `document` (function) `include/dom.h:161` `* repeated reads never grow the document (spec/dom.md 12). Copy it to keep it. */ const char...`
- `dom_document_title` (function) `include/dom.h:165` `const char *dom_document_title(const dom_index *idx, size_t *len);` -- Concatenated text content of node's subtree, or NULL. *len (optional) excludes the NUL.
- `valid` (function) `include/dom.h:170` `* detached node stays valid (it just becomes unreachable from the root and is no * longer rendered). These never...`
- `DOM` (function) `include/dom.h:181` `* DOM (a <canvas>'s pixels, spec/js_canvas.md 3), so the next derivation must not be skipped. */ void...`
- `dom_set_focus` (function) `include/dom.h:186` `void dom_set_focus(dom_index *idx, dom_node_id node, int visible);` -- Records node as the focused element the :focus* pseudo-classes match (DOM_NODE_NONE: none); * visible...
- `dom_set_shadow_top` (function) `include/dom.h:190` `void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on);` -- node is (on) or stops being a direct child of its parent's shadow root (spec/flat_tree.md).
- `cycle` (function) `include/dom.h:212` `* Rejects a cycle (child being an ancestor of parent). Invalid handle / self / cycle * => DOM_ERR_NULL_ARG. */...`
- `parent` (function) `include/dom.h:239` `* child of parent (for the *_REF places) or an invalid handle => DOM_ERR_NULL_ARG. */ dom_status...`
- `dom_node_kind` (function) `include/dom.h:264` `int dom_node_kind(const dom_index *idx, dom_node_id node);` -- -- text and comment nodes (spec/dom.md 9) --- Character-data nodes get LAZY handles in the same arena: registered...
- `dom_tree_text_content` (function) `include/dom.h:280` `const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len);` -- The same navigation inside the node's own tree (spec/js_dom.md 7k.3): a shadow root's top-level nodes, mirrored...
- `index` (function) `include/dom.h:289` `* stays valid in the index (not freed). Invalid handle / not-a-child => DOM_ERR_NULL_ARG. */ dom_status...`
- `length` (function) `include/dom.h:314` `* length (no children => an owned empty string). Uses a chain of fixed-size * blocks internally so there is no hard...`
- `process` (function) `include/dom.h:321` `* modules in the same process (style resolution). NULL for a bad or non-element * handle. Valid until the next...`
- `sight` (function) `include/dom.h:326` `* first sight (an innerHTML subtree has no handles until something asks). Registration * is not a tree change...`

## include/dom_debug.h
Depends on: `include/render_doc.h`
Imported by: `fuzz/fuzz_dom_debug.c`, `gui/browser_ui.c`, `src/dom_debug.c`, `src/freedom.c`, `tests/test_dom_debug.c`
- `dd_format` (function) `include/dom_debug.h:36` `size_t dd_format(const rd_doc *doc, char *out, size_t cap);` -- Formats doc into out[0..cap) as a NUL-terminated, line-oriented dump (see the spec for the stable format).
- `dd_format_css` (function) `include/dom_debug.h:41` `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap);` -- CSS inspector: dumps every block with its FULL resolved css_style fields as a compact property list.

## include/download.h
Imported by: `fuzz/fuzz_download.c`, `gui/bui_window.h`, `src/download.c`, `tests/test_download.c`
- `dl_should_download` (function) `include/download.h:43` `int dl_should_download(const char *content_type, const char *content_disposition);` -- 1 if the response should be saved (attachment, or a non-renderable media type), 0 if it should be rendered.
- `literal` (function) `include/download.h:47` `* a static string literal (never freed). */ const char *dl_ext_for_type(const char *content_type);`
- `DL_ERR_OVERFLOW` (function) `include/download.h:56` `* DL_ERR_OVERFLOW (out left empty). url/content_disposition NULL => absent. */ dl_status dl_pick_name(const char...`
- `basename` (function) `include/download.h:61` `* sanitized basename (a name still containing '/' is rejected => DL_ERR_OVERFLOW, * so the path can never escape...`

## include/exact_key.h
Imported by: `fuzz/fuzz_exact_key.c`, `gui/bui_window.h`, `src/exact_key.c`, `tests/test_exact_key.c`
- `ek_init` (function) `include/exact_key.h:24` `void ek_init(ek_key *k);` -- exact_key (ek_) -- a cache key built by OBSERVING every input of what is cached, compared byte for byte...
- `ek_reset` (function) `include/exact_key.h:27` `void ek_reset(ek_key *k);` -- /* Largest key (anti-DoS); a bigger one is marked bad and never equals anything. #define EK_MAX_BYTES ((size_t)1 <<...
- `ek_put` (function) `include/exact_key.h:31` `void ek_put(ek_key *k, const void *p, size_t len);` -- Appends len bytes of p.
- `ek_equal` (function) `include/exact_key.h:34` `int ek_equal(const ek_key *a, const ek_key *b);` -- Appends len bytes of p.
- `ek_swap` (function) `include/exact_key.h:37` `void ek_swap(ek_key *a, ek_key *b);` -- Appends len bytes of p.
- `ek_free` (function) `include/exact_key.h:40` `void ek_free(ek_key *k);` -- Appends len bytes of p.

## include/ext_api.h
Imported by: `fuzz/fuzz_ext_api.c`, `gui/bui_window.h`, `src/ext_api.c`, `src/freedom.c`, `src/webext_store.c`, `tests/test_ext_api.c`
- `xa_new` (function) `include/ext_api.h:68` `xa_state *xa_new(void);`
- `xa_free` (function) `include/ext_api.h:69` `void xa_free(xa_state *s);`
- `xa_add_ext` (function) `include/ext_api.h:72` `int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len);` -- /* One tab of the window, as tabs.query sees it (the caller's strings are copied). typedef struct xa_tab { uint32_t...
- `xa_call` (function) `include/ext_api.h:76` `int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out);` -- Runs one call.
- `xa_result_free` (function) `include/ext_api.h:77` `void xa_result_free(xa_result *r);`
- `res` (function) `include/ext_api.h:81` `* the flags in *res (its json is moved into the reply: nothing to free in res). Anything that is * not a call...`
- `xa_inject_message` (function) `include/ext_api.h:90` `char *xa_inject_message(int css, const char *text, size_t len, size_t *out_len);` -- The wire message that makes a window run an injection: "e\t0\t{"css":0|1|2,"code":"..."}" (2: user origin, taken by...
- `xa_scripts_manifest` (function) `include/ext_api.h:94` `char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len);` -- ext's registered content scripts in the manifest's own shape (snake_case keys), as a JSON * array (owned; "[]" when...
- `rules` (function) `include/ext_api.h:97` `* and *rules its dynamic then session rules (JSON array), both malloc'd. 0, or -1 (none set). */ /* The persistent...`
- `xa_storage_restore` (function) `include/ext_api.h:105` `int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len);` -- Replaces ext's local and sync areas with an image from xa_storage_dump, after checking ALL of it * (known area, key...
- `xa_set_tabs` (function) `include/ext_api.h:109` `int xa_set_tabs(xa_state *s, const xa_tab *tabs, size_t n);` -- The window's tabs now, for tabs.query/tabs.get (replaces the previous list).
- `xa_grant_active_tab` (function) `include/ext_api.h:115` `int xa_grant_active_tab(xa_state *s, uint16_t ext, uint32_t id);` -- activeTab (spec/ext_pages.md 7): the user invoked ext's action on tab `id` (a uid of the last xa_set_tabs).
- `xa_net_state` (function) `include/ext_api.h:117` `int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size_t *rules_len);`

## include/ext_host.h
Depends on: `include/webext_store.h`
Imported by: `gui/bui_window.h`, `src/ext_host.c`, `src/freedom.c`
- `xh_group_start` (function) `include/ext_host.h:32` `xh_group *xh_group_start(const wxs_store *s, int verbose);` -- Starts a host for every extension of s that has a background.
- `xh_group_fd` (function) `include/ext_host.h:35` `int xh_group_fd(const xh_group *g);` -- Starts a host for every extension of s that has a background.
- `xh_group_has` (function) `include/ext_host.h:38` `int xh_group_has(const xh_group *g, uint16_t ext);` -- Starts a host for every extension of s that has a background.
- `xh_group_post` (function) `include/ext_host.h:42` `int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len);` -- Queues one wire message for extension ext's background.
- `xh_group_take` (function) `include/ext_host.h:45` `size_t xh_group_take(xh_group *g, xh_out *out, size_t cap);` -- Queues one wire message for extension ext's background.
- `xh_group_free` (function) `include/ext_host.h:48` `void xh_group_free(xh_group *g);` -- Queues one wire message for extension ext's background.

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
Imported by: `gui/bui_ext.c`, `src/ext_persist.c`, `tests/test_ext_persist.c`
- `xp_file_name` (function) `include/ext_persist.h:33` `int xp_file_name(const uint8_t key[LS_KEY_LEN], const char *ext_id, char out[XP_NAME_LEN + 1]);` -- #define XP_DIR        "extdata" #define XP_NAME_LEN   64u                       /* hex of a SHA-256 MAC #define...
- `xp_free` (function) `include/ext_persist.h:43` `void xp_free(uint8_t *buf, size_t len);`

## include/fb_cmdline.h
Imported by: `fuzz/fuzz_fb_cmdline.c`, `gui/bui_window.h`, `src/fb_cmdline.c`, `tests/test_fb_cmdline.c`, `tests/test_js_dom.c`
- `fbc_history_init` (function) `include/fb_cmdline.h:27` `void fbc_history_init(fbc_history *h);`
- `fbc_history_free` (function) `include/fb_cmdline.h:28` `void fbc_history_free(fbc_history *h);`
- `fbc_history_push` (function) `include/fb_cmdline.h:31` `int fbc_history_push(fbc_history *h, const char *text, size_t len);` -- #define FBC_BASE_MAX   256    /* bytes of a completion base path #define FBC_LIST_NAMES 40     /* candidates shown...
- `fbc_history_prev` (function) `include/fb_cmdline.h:35` `const char *fbc_history_prev(fbc_history *h, const char *cur, size_t curlen);` -- Older entry (saves cur as the draft when leaving the live line), or NULL when there is none. * The pointer is valid...
- `fbc_history_next` (function) `include/fb_cmdline.h:38` `const char *fbc_history_next(fbc_history *h);` -- Older entry (saves cur as the draft when leaving the live line), or NULL when there is none. * The pointer is valid...
- `fbc_complete_split` (function) `include/fb_cmdline.h:42` `long fbc_complete_split(const char *text, size_t n, char *base, size_t cap, size_t *prefix_off);` -- Splits the trailing property path of text[0,n): base ("a.b" of "a.b.c", "" = global) into base[cap], * *prefix_off =...
- `fbc_names_expr` (function) `include/fb_cmdline.h:46` `size_t fbc_names_expr(const char *base, char *out, size_t cap);` -- JS expression returning the newline-joined property names reachable from the path `base` * (no getter is run).
- `fbc_complete_pick` (function) `include/fb_cmdline.h:51` `size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen, char *ins, size_t ins_cap, char *list...` -- From the newline-separated `names`, those starting with prefix[0,plen): `ins` gets the longest common extension...
- `fbc_filter_passes` (function) `include/fb_cmdline.h:62` `int fbc_filter_passes(int filter, int level);`
- `fbc_filter_next` (function) `include/fb_cmdline.h:63` `int fbc_filter_next(int filter);` -- extension beyond the prefix, `list` the candidates space-separated; *count how many matched.
- `fbc_filter_label` (function) `include/fb_cmdline.h:64` `const char *fbc_filter_label(int filter);` -- the length of the insertion. size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen, char *ins...

## include/fb_panes.h
Imported by: `gui/bui_window.h`, `src/fb_cmdline.c`, `src/fb_panes.c`, `src/freedom.c`, `tests/test_fb_panes.c`, `tests/test_js_dom.c`
- `fbp_tab_label` (function) `include/fb_panes.h:34` `const char *fbp_tab_label(int tab);` -- FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted)...
- `fbp_tab_from_name` (function) `include/fb_panes.h:37` `int fbp_tab_from_name(const char *name);` -- FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) FBP_THROWS,    /* every exception...
- `fbp_tab_wrap` (function) `include/fb_panes.h:40` `int fbp_tab_wrap(int tab, int dir);` -- FBP_STORAGE,   /* cookies, localStorage and sessionStorage of the page FBP_COUNT } fbp_tab; #define FBP_SELECTOR_MAX...
- `fbp_tab_span` (function) `include/fb_panes.h:43` `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w);` -- #define FBP_SELECTOR_MAX 256   /* bytes of the user's argument (selector / index / filter) #define FBP_EXPR_MAX...
- `fbp_tab_at` (function) `include/fb_panes.h:46` `int fbp_tab_at(double x, double cell_w, double pad_cells);` -- /* Label of a tab; an out-of-range id is the console.
- `fbp_is_pane` (function) `include/fb_panes.h:49` `int fbp_is_pane(int tab);` -- /* Tab named `name` (case-insensitive), or -1 when unknown / NULL. int fbp_tab_from_name(const char *name); /* The...
- `fbp_js_quote` (function) `include/fb_panes.h:53` `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap);` -- JS string literal for s[0,n) (double-quoted).
- `fbp_expr` (function) `include/fb_panes.h:57` `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap);` -- The expression that fills `tab`'s panel for argument sel[0,n); NUL-terminated in out. * Returns its length, or 0 for...

## include/find_text.h
Imported by: `fuzz/fuzz_find_text.c`, `gui/bui_window.h`, `src/find_text.c`, `tests/test_find_text.c`
- `find_text` (function) `include/find_text.h:2` `* find_text (ft_) -- find in page over the rendered text (spec/find_text.md). * * Pure: no I/O, no global state...`
- `ft_fold` (function) `include/find_text.h:35` `uint32_t ft_fold(uint32_t cp);` -- One laid-out text piece. gap_before = 1: white space separates it from the previous * piece (another line or block...
- `written` (function) `include/find_text.h:38` `* number of code points written (<= cap, <= FT_QUERY_MAX);`
- `ft_compile` (function) `include/find_text.h:39` `size_t ft_compile(const char *q, size_t qlen, uint32_t *out, size_t cap);` -- Folds the query, trims it and collapses white space to one ' ' (U+0020).
- `exist` (function) `include/find_text.h:42` `* cap matches exist (truncated may be NULL). */ ft_status ft_search(const ft_piece *pieces, size_t n, const uint32_t...`
- `ft_spans` (function) `include/find_text.h:48` `size_t ft_spans(const ft_piece *pieces, size_t n, const ft_match *m, size_t nm, ft_span *out, size_t cap);` -- Splits matches into per-piece spans (one per piece a match touches, empty spans * dropped), in order.
- `ft_step` (function) `include/find_text.h:53` `long ft_step(long cur, size_t n, int dir);` -- Next (dir > 0) or previous (dir < 0) match index with wrap-around; -1 when n == 0. * A cur outside [0, n) starts at...

## include/flat_tree.h
Imported by: `src/css_chain.c`, `src/dom.c`, `src/flat_tree.c`, `src/pv_live.c`
- `ft_mark_top` (function) `include/flat_tree.h:21` `static inline void ft_mark_top(lxb_dom_node_t *n, int on)` -- lxb_dom_node_t.user of an ELEMENT or text: bit 0 = the node is a direct child of its parent's * shadow root; the...
- `ft_is_top` (function) `include/flat_tree.h:26` `static inline int ft_is_top(const lxb_dom_node_t *n)`
- `ft_logical_parent` (function) `include/flat_tree.h:29` `static inline lxb_dom_node_t *ft_logical_parent(const lxb_dom_node_t *n)` -- lxb_dom_node_t.user of an ELEMENT or text: bit 0 = the node is a direct child of its parent's * shadow root; the...
- `ft_project` (function) `include/flat_tree.h:40` `ft_moves *ft_project(lxb_dom_node_t *root);` -- Projects every host under root.
- `ft_restore` (function) `include/flat_tree.h:43` `void ft_restore(ft_moves *m);` -- Projects every host under root.

## include/flex_layout.h
Imported by: `fuzz/fuzz_css.c`, `fuzz/fuzz_grid_minmax.c`, `include/box_tree.h`, `include/grid_tracks.h`, `src/css_internal.h`, `src/dom_debug.c`, `src/flex_layout.c`, `src/page_view_internal.h`, `src/tab_internal.h`, `tests/test_css.c`, `tests/test_dom_debug.c`, `tests/test_flex_layout.c`, `tests/test_page_view.c`, `tests/test_render_doc.c`
- `fx_abspos_static` (function) `include/flex_layout.h:37` `void fx_abspos_static(int justify, int align, int direction, double cw, double ch, double w, double h, double *dx...` -- Flexbox 4.1: the static position of an absolutely positioned child of a flex container, as the offset (*dx, *dy) of...
- `fx_hypothetical` (function) `include/flex_layout.h:62` `double fx_hypothetical(double basis, double min, double max);` -- Hypothetical main size (CSS Flexbox 9.2.3): basis held to its maximum, then to its minimum.
- `size` (function) `include/flex_layout.h:77` `* content size (px);`
- `out` (function) `include/flex_layout.h:79` `* fx_result to out (caller-owned). n == 0 is a no-op (out may be NULL). */ fx_status fx_flex_line(const fx_item...`
- `fx_grid_cell` (function) `include/flex_layout.h:91` `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col);` -- Row and column of the index-th item placed row-major into ncols columns. * ncols == 0 yields row = col = 0...
- `shrunk` (function) `include/flex_layout.h:110` `* shrunk (the grid overflows). minv NULL = all zero. Same errors otherwise. */ fx_status...`
- `number` (function) `include/flex_layout.h:135` `* line number (negative counts from the end). */ #define FX_GL_AUTO 0 #define FX_GL_SPAN_BASE (1 << 20) #define...`
- `fx_grid_line_parse` (function) `include/flex_layout.h:146` `int fx_grid_line_parse(const char *v, int *start, int *end);` -- The shorthand `<side> [ / <side> ]` (no slash => end is auto).
- `fx_grid_line_resolve` (function) `include/flex_layout.h:151` `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span);` -- Resolves a start/end pair against ntracks explicit tracks: *pos0 = 0-based start track or -1 (auto-place), *span >= 1.
- `fx_autofill_count` (function) `include/flex_layout.h:158` `size_t fx_autofill_count(double avail, double gap, double minw);` -- repeat(auto-fill, minmax(min, max)): how many min-wide tracks fit in avail (CSS Grid 1 7.2.3.2; one gap between tracks).
- `fx_grid_column_count` (function) `include/flex_layout.h:168` `int fx_grid_column_count(int flow, int cols, int rows, size_t items);` -- Column count of a grid container (CSS Grid 1 8.5).
- `fx_grid_area_hash` (function) `include/flex_layout.h:192` `unsigned fx_grid_area_hash(const char *name);` -- FNV-1a of a trimmed, case-sensitive CSS identifier; never returns 0 for a non-empty name (0 is reserved for "unnamed").
- `offset` (function) `include/flex_layout.h:210` `* offset (from the content start, clamped to >= 0) to out_x[n]. The band does NOT wrap * (v1): an item that would...`
- `required` (function) `include/flex_layout.h:223` `* out_row is required (NULL with n > 0 yields FX_ERR_NULL_ARG);`
- `widths` (function) `include/flex_layout.h:233` `* the OUTER widths (width + ml + mr, clamped >= 0, so a negative margin narrows * the slot and a positive one widens...`
- `stored` (function) `include/flex_layout.h:247` `* stored (a % width travels as per-mille: half a per-mille of its basis). An item * still fits a row when the...`
- `FX_ERR_NULL_ARG` (function) `include/flex_layout.h:277` `* Returns FX_ERR_NULL_ARG (a required pointer NULL with n > 0), FX_ERR_RANGE * (negative h/avail, or n > FX_MAX_ITEMS);`
- `space` (function) `include/flex_layout.h:283` `* line order: positive free space (avail - sizes - gaps) is split equally among every * auto margin...`
- `fx_auto_min_size` (function) `include/flex_layout.h:314` `double fx_auto_min_size(double min_content, double basis, double author_min, int scroll_container);` -- units as fx_item.basis.
- `fx_justify_name` (function) `include/flex_layout.h:370` `const char *fx_justify_name(fx_justify j);` -- Stable, short English name of a justify mode for structured/agent output.
- `height` (function) `include/flex_layout.h:376` `* used height (h_out);`
- `it` (function) `include/flex_layout.h:393` `* children that claim it (spec/flex_layout.md, tanda 44): proportionally to * grow[i] (x100) when any grows, else...`
- `win` (function) `include/flex_layout.h:401` `* margins win (both = centre, left only = end);`
- `fx_cross_offset` (function) `include/flex_layout.h:403` `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r);` -- Cross-axis (horizontal) offset of a column item of width w in avail px. auto margins win (both = centre, left only =...

## include/frame_broker.h
Imported by: `fuzz/fuzz_frame_broker.c`, `fuzz/fuzz_popup_link.c`, `gui/bui_window.h`, `src/frame_broker.c`, `src/frame_host.c`, `tests/test_frame_broker.c`, `tests/test_frame_host.c`, `tests/test_popup_link.c`
- `fbk_origin_of` (function) `include/frame_broker.h:45` `int fbk_origin_of(const char *url, char *out, size_t cap);` -- Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1...
- `fbk_init` (function) `include/frame_broker.h:48` `int fbk_init(fbk_table *t, const char *top_url);` -- Serialized origin ("https://host[:port]", lowercase) or "null" for opaque/non-https/unparseable. * 0 on success, -1...
- `fbk_add` (function) `include/frame_broker.h:52` `int fbk_add(fbk_table *t, int parent, const char *url, int *out_id);` -- Adds a child of `parent` for url.
- `fbk_set_url` (function) `include/frame_broker.h:55` `int fbk_set_url(fbk_table *t, int id, const char *url);` -- Adds a child of `parent` for url.
- `fbk_remove` (function) `include/frame_broker.h:58` `void fbk_remove(fbk_table *t, int id);` -- Adds a child of `parent` for url.
- `it` (function) `include/frame_broker.h:61` `* addresses any other live frame of the tree by it (parent.frames[name]). */ int fbk_serial(const fbk_table *t, int id);`
- `fbk_origin` (function) `include/frame_broker.h:65` `const char *fbk_origin(const fbk_table *t, int id);` -- Serial of a live frame (> 0), 0 for the top document, a dead frame or a bad id.
- `to` (function) `include/frame_broker.h:69` `* to (default port, path and query do not matter). An opaque receiver ("null") matches only "*". NULL => 0. Shared *...`

## include/frame_clock.h
Imported by: `gui/bui_window.h`, `src/frame_clock.c`, `tests/test_frame_clock.c`
- `fc_init` (function) `include/frame_clock.h:20` `void fc_init(fc_clock *c);`
- `fc_set_active` (function) `include/frame_clock.h:21` `void fc_set_active(fc_clock *c, int active);`
- `fc_needs_tick` (function) `include/frame_clock.h:22` `int fc_needs_tick(const fc_clock *c);`
- `fc_interval_ms` (function) `include/frame_clock.h:23` `int fc_interval_ms(const fc_clock *c);`

## include/frame_host.h
Depends on: `include/js_geom.h`, `include/page_view.h`, `include/tab.h`
Imported by: `gui/bui_window.h`, `src/frame_host.c`, `src/freedom.c`, `tests/test_frame_host.c`
- `fh_new` (function) `include/frame_host.h:31` `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx, fh_top_msg_fn top_msg, void *top_ctx);` -- top_url: the trusted top document; fetch/fetch_ctx: the page's policy-gated subresource fetcher (used for the frame...
- `fh_set_async` (function) `include/frame_host.h:37` `void fh_set_async(fh_host *h, int on);` -- on != 0: each FRAME_OPEN loads its frame on a background thread and fh_tick integrates it (spec/frame_broker.md...
- `fh_set_media_decoder` (function) `include/frame_host.h:41` `void fh_set_media_decoder(fh_host *h, tab_media_fn fn);` -- Each frame worker's video-frame decoder (tab_set_media_decoder); NULL = none.
- `fh_set_extensions` (function) `include/frame_host.h:46` `void fh_set_extensions(fh_host *h, const struct wxs_store *s);`
- `fh_set_media_engine` (function) `include/frame_host.h:53` `void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close);`
- `fh_frame_engine` (function) `include/frame_host.h:57` `void *fh_frame_engine(const fh_host *h, const char *url);` -- The engine of the frame loaded from url, NULL = none; and the i-th live frame's, i in * [0, FBK_MAX_FRAMES).
- `fh_engine_at` (function) `include/frame_host.h:58` `void *fh_engine_at(const fh_host *h, int i);`
- `fh_free` (function) `include/frame_host.h:62` `void fh_free(fh_host *h);` -- Closes every frame worker and frees the host; a frame still loading is abandoned (its thread * closes its own worker...
- `fh_apply_top` (function) `include/frame_host.h:66` `void fh_apply_top(fh_host *h, const tab_page *page);` -- Processes the frame ops (kinds FRAME_OPEN/CLOSE/POST) among page->ws of the TOP document; other * kinds are ignored.
- `fh_tick` (function) `include/frame_host.h:70` `int fh_tick(fh_host *h, int elapsed_ms);` -- Advances every frame's virtual clock by elapsed_ms and processes what they posted.
- `fh_set_geometry` (function) `include/frame_host.h:75` `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g);` -- The painter's layout of the frame at url, as geometry for that frame's JS (spec/frame_broker.md section 9): copied...
- `fh_count` (function) `include/frame_host.h:78` `int fh_count(const fh_host *h);` -- The painter's layout of the frame at url, as geometry for that frame's JS (spec/frame_broker.md section 9): copied...
- `fh_window_uids` (function) `include/frame_host.h:82` `size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap);` -- The window uids of the live frames (the top excluded, frames without one skipped), up to cap; * returns how many...
- `it` (function) `include/frame_host.h:85` `* confined worker last built it (NULL when no live frame has that URL);`
- `fh_frame_view` (function) `include/frame_host.h:88` `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out);` -- Painting (spec/frame_broker.md section 5).
- `fh_frame_video` (function) `include/frame_host.h:91` `const char *fh_frame_video(const fh_host *h, const char *url);` -- Painting (spec/frame_broker.md section 5).
- `fh_set_window_hooks` (function) `include/frame_host.h:102` `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx);`
- `fh_frame_uid` (function) `include/frame_host.h:105` `uint32_t fh_frame_uid(const fh_host *h, const char *url);` -- Called after every operation of frame `uid` with its result page (WIN_* ops, window.open targets, refused opens)...
- `fh_window_url` (function) `include/frame_host.h:108` `const char *fh_window_url(const fh_host *h, uint32_t uid);` -- Called after every operation of frame `uid` with its result page (WIN_* ops, window.open targets, refused opens)...
- `fh_window_click` (function) `include/frame_host.h:111` `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node);` -- Called after every operation of frame `uid` with its result page (WIN_* ops, window.open targets, refused opens)...
- `fh_window_click_at` (function) `include/frame_host.h:113` `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y);` -- the host. url is the frame's URL. typedef void (*fh_win_fn)(void *ctx, uint32_t uid, const char *url, const tab_page...
- `fh_window_mouse` (function) `include/frame_host.h:118` `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types, int client_x, int client_y, int...` -- Pointer events on node inside frame uid at frame-local (client_x, client_y): `types` is the comma-separated sequence...
- `fh_window_key` (function) `include/frame_host.h:124` `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text);` -- One key typed while frame uid holds the keyboard: to its document.activeElement (keydown, keypress, keyup; a text...
- `fh_window_event` (function) `include/frame_host.h:128` `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len);` -- Delivers a parent-routed event (TAB_WSE_WIN_MSG / TAB_WSE_WIN_CLOSED / TAB_WSE_PORT_MSG) into * frame uid.
- `written` (function) `include/frame_host.h:132` `* Returns the length written (0 = none). Without a hook every transferred port is dropped. */ typedef size_t...`
- `fh_set_port_hook` (function) `include/frame_host.h:137` `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid);` -- Validates the MessagePort ends a message transfers from window `from` to window `to` ("gid:side,..." of len bytes)...
- `fh_generation` (function) `include/frame_host.h:140` `unsigned fh_generation(const fh_host *h);` -- Validates the MessagePort ends a message transfers from window `from` to window `to` ("gid:side,..." of len bytes)...
- `fh_console` (function) `include/frame_host.h:146` `const struct fb_buffer *fh_console(const fh_host *h);`

## include/freebug.h
Imported by: `fuzz/fuzz_freebug.c`, `gui/bui_window.h`, `include/js_dom.h`, `include/tab.h`, `src/fb_cmdline.c`, `src/frame_host.c`, `src/freebug.c`, `src/freedom.c`, `src/js_dom.c`, `src/js_embed.c`, `src/js_events.c`, `src/js_fetch.c`, `src/tab_internal.h`, `tests/test_fb_cmdline.c`, `tests/test_freebug.c`
- `fb_buffer_init` (function) `include/freebug.h:65` `void fb_buffer_init(fb_buffer *b);` -- A stored source name is truncated to this many bytes (NUL excluded).
- `truncated` (function) `include/freebug.h:69` `* A message longer than FB_MAX_ENTRY_BYTES is stored truncated (not dropped). A * dropped push raises b->overflow...`
- `copied` (function) `include/freebug.h:75` `* copied (truncated to FB_MAX_FILE_BYTES);`
- `fb_buffer_push_loc` (function) `include/freebug.h:78` `int fb_buffer_push_loc(fb_buffer *b, int level, const char *text, size_t len, const char *file, int line, int col);` -- As fb_buffer_push, but also records a source location. file (may be NULL) is copied (truncated to...
- `fb_buffer_reset` (function) `include/freebug.h:83` `void fb_buffer_reset(fb_buffer *b);` -- Frees every entry's text; resets count/total_bytes/overflow to 0 but KEEPS the * entry array allocation for reuse.
- `fb_buffer_free` (function) `include/freebug.h:86` `void fb_buffer_free(fb_buffer *b);` -- Frees every entry's text; resets count/total_bytes/overflow to 0 but KEEPS the * entry array allocation for reuse.
- `fb_buffer_count` (function) `include/freebug.h:89` `size_t fb_buffer_count(const fb_buffer *b);` -- Frees every entry's text; resets count/total_bytes/overflow to 0 but KEEPS the * entry array allocation for reuse.
- `fb_buffer_at` (function) `include/freebug.h:92` `const fb_entry *fb_buffer_at(const fb_buffer *b, size_t i);` -- Frees every entry's text; resets count/total_bytes/overflow to 0 but KEEPS the * entry array allocation for reuse.
- `fb_level_name` (function) `include/freebug.h:96` `const char *fb_level_name(int level);` -- A stable lowercase level name ("log"/"info"/"warn"/"error"/"debug"); an * out-of-range level clamps to "log".

## include/gl_wire.h
Imported by: `fuzz/fuzz_gl_wire.c`, `fuzz/fuzz_gpu_exec.c`, `src/gl_wire.c`, `src/gpu_exec.c`, `src/gpu_proc.c`, `src/js_webgl.c`, `src/tab_child.c`, `src/tab_parent.c`, `tests/test_gl_wire.c`, `tests/test_gpu_proc.c`
- `glw_write_hdr` (function) `include/gl_wire.h:154` `void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h);` -- /* Stream header of one flush: [u32 ctx][u32 canvas_w][u32 canvas_h][u32 flags] then records. #define GLW_HDR_BYTES...
- `glw_next` (function) `include/gl_wire.h:158` `int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out);` -- Decodes the record at *pos into *out and advances *pos.
- `glw_image_bytes` (function) `include/gl_wire.h:171` `size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type);` -- Appends a record to a growing buffer (*buf, *len, *cap; realloc'd).
- `glw_uniform_comps` (function) `include/gl_wire.h:174` `uint32_t glw_uniform_comps(uint32_t kind);` -- Appends a record to a growing buffer (*buf, *len, *cap; realloc'd).
- `glw_is_query` (function) `include/gl_wire.h:177` `int glw_is_query(uint16_t op);` -- Appends a record to a growing buffer (*buf, *len, *cap; realloc'd).
- `glw_reply_next` (function) `include/gl_wire.h:181` `int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out);`

## include/gpu_proc.h
Imported by: `fuzz/fuzz_gpu_exec.c`, `src/freedom.c`, `src/gpu_exec.c`, `src/gpu_proc.c`, `src/tab.c`, `src/tab_parent.c`, `tests/test_gpu_proc.c`
- `gpu_client_new` (function) `include/gpu_proc.h:38` `gpu_client *gpu_client_new(const char *exe);` -- exe: the binary to exec with --gpu-process (NULL = fork only and run gpu_proc_main in the * child: tests).
- `gpu_client_reset` (function) `include/gpu_proc.h:45` `void gpu_client_reset(gpu_client *g);` -- exe: the binary to exec with --gpu-process (NULL = fork only and run gpu_proc_main in the * child: tests).
- `gpu_client_free` (function) `include/gpu_proc.h:46` `void gpu_client_free(gpu_client *g);`
- `gpu_proc_main` (function) `include/gpu_proc.h:49` `void gpu_proc_main(int in_fd, int out_fd);` -- exe: the binary to exec with --gpu-process (NULL = fork only and run gpu_proc_main in the * child: tests).
- `gpu_exec_open` (function) `include/gpu_proc.h:54` `gpu_exec *gpu_exec_open(void);` -- /* Runs one stream.
- `gpu_exec_run` (function) `include/gpu_proc.h:56` `int gpu_exec_run(gpu_exec *x, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen, size_t *rcap);` -- uint8_t **reply, size_t *rlen); /* Kills the process (if any); the next exec starts clean. void...
- `gpu_exec_close` (function) `include/gpu_proc.h:58` `void gpu_exec_close(gpu_exec *x);`

## include/grid_tracks.h
Depends on: `include/flex_layout.h`
Imported by: `src/grid_tracks.c`
- `gtk_needs` (function) `include/grid_tracks.h:33` `unsigned gtk_needs(gtk_mode mode, const int *track, const int *minv, size_t ntrack, size_t ncols, size_t col, size_t...` -- Which contributions gtk_columns reads for an item spanning these tracks: bit 0 min, bit 1 max. * Measuring is what...
- `gtk_columns` (function) `include/grid_tracks.h:39` `double gtk_columns(gtk_mode mode, double avail, size_t ncols, double gap, const int *track, const int *minv, size_t...` -- Widths of `ncols` tracks into col_w and their left edges into col_x.

## include/group_index.h
Imported by: `fuzz/fuzz_group_index.c`, `gui/bui_window.h`, `src/group_index.c`, `tests/test_group_index.c`
- `group_index` (function) `include/group_index.h:9` `* group_index (gi_) -- stable group-by of n items by an integer key, in CSR form, so a * per-group pass visits only...`
- `gi_build` (function) `include/group_index.h:20` `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items);` -- Groups item i under keys[i] when 0 <= keys[i] < nkeys (other keys are left out).

## include/hls.h
Imported by: `fuzz/fuzz_hls.c`, `gui/bui_window.h`, `include/video_controls.h`, `src/freedom.c`, `src/hls.c`, `tests/test_hls.c`
- `hls_select_variant` (function) `include/hls.h:65` `size_t hls_select_variant(const hls_playlist *pl, int max_w, int max_h);` -- Selects the best variant from a multi-variant playlist.
- `resolved` (function) `include/hls.h:68` `* Writes the absolute URL into resolved (bounded by resolved_sz). Returns the * written length, or 0 on failure. */...`
- `hls_playlist_free` (function) `include/hls.h:74` `void hls_playlist_free(hls_playlist *pl);` -- Resolves a (possibly relative) segment URL against the playlist base URL.
- `media` (function) `include/hls.h:77` `* media (non-2xx status, HTML/text error body, empty). Recognises MPEG-TS (also * behind a fake image prefix, probed...`
- `domain` (function) `include/hls.h:87` `* domain (everything after the first label). Writes NUL-terminated into out and * returns the length, or 0 when...`

## include/host_conf.h
Depends on: `include/hostblock.h`
Imported by: `gui/bui_window.h`, `include/webext_store.h`, `src/freedom.c`, `src/host_conf.c`, `tests/test_host_conf.c`
- `hcf_shipped_dir` (function) `include/host_conf.h:29` `int hcf_shipped_dir(const char *exe, char *out, size_t cap);` -- Pure.
- `hcf_search_dirs` (function) `include/host_conf.h:35` `void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dirs *out);` -- Pure.
- `hcf_search_dirs_from_env` (function) `include/host_conf.h:38` `void hcf_search_dirs_from_env(hcf_dirs *out);` -- Pure.
- `hcf_load_filter` (function) `include/host_conf.h:42` `hb_set *hcf_load_filter(const hcf_dirs *dirs);` -- block.conf (BLOCK) + allow.conf (ALLOW) from every directory, cumulative.
- `hcf_load_allowlist` (function) `include/host_conf.h:46` `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname);` -- One file (js.conf, allow.conf, ...) from every directory as an ALLOW list.

## include/hostblock.h
Imported by: `gui/bui_window.h`, `include/host_conf.h`, `src/freedom.c`, `src/hostblock.c`, `tests/test_hostblock.c`
- `hb_new` (function) `include/hostblock.h:49` `hb_set *hb_new(void);` -- } hb_list; typedef enum hb_decision { HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /* the host is on...
- `hb_free` (function) `include/hostblock.h:52` `void hb_free(hb_set *s);` -- HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /* the host is on the blocklist (and not re-enabled) }...
- `walked` (function) `include/hostblock.h:66` `* walked (the host, then without its first label, ...): any suffix on the allowlist * => HB_ALLOW (allow wins...`
- `hb_is_allowlisted` (function) `include/hostblock.h:76` `int hb_is_allowlisted(const hb_set *s, const char *host);` -- 1 iff a domain suffix of host is explicitly on the allowlist (covers subdomains), else 0.
- `hb_count` (function) `include/hostblock.h:86` `size_t hb_count(const hb_set *s, hb_list list);` -- Number of unique domains on the given list (for tests/diagnostics).
- `hb_each` (function) `include/hostblock.h:90` `void hb_each(const hb_set *s, hb_list list, hb_visit fn, void *ctx);`
- `hb_lists` (function) `include/hostblock.h:93` `int hb_lists(const hb_set *s, hb_list list, const char *host);` -- Number of unique domains on the given list (for tests/diagnostics).

## include/hostedit.h
Imported by: `fuzz/fuzz_identity.c`, `gui/bui_window.h`, `src/hostedit.c`, `tests/test_hostedit.c`
- `he_text_has_host` (function) `include/hostedit.h:46` `int he_text_has_host(const char *text, const char *host);` -- Returns 1 if text (the body of a hosts-format file) already lists host as a domain token on a non-comment line...
- `he_suggest` (function) `include/hostedit.h:62` `int he_suggest(const char *text, const char *query, char results[][HE_MAX_HOST + 1], int max);` -- Omnibar autocomplete: treats allow.conf (a hosts-format text) as a favorites list.
- `he_cdn_kind` (function) `include/hostedit.h:69` `he_cdn_kind_t he_cdn_kind(const char *url);`


Next: [API_p8.md](API_p8.md)
