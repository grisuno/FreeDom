# Symbols (page 7 of 33)
Previous: [SYMBOLS_p6.md](SYMBOLS_p6.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `css_line_height_px` | function | `include/css.h:120` | `static inline double css_line_height_px(int line_scale, double font_px)` |
| `css_list_pos` | enum | `include/css.h:442` | `` |
| `css_list_style` | enum | `include/css.h:173` | `` |
| `css_media` | struct | `include/css.h:1121` | `` |
| `css_mix_blend` | enum | `include/css.h:422` | `` |
| `css_object_fit` | enum | `include/css.h:430` | `` |
| `css_overflow` | enum | `include/css.h:254` | `` |
| `css_overscroll` | enum | `include/css.h:473` | `` |
| `css_pct_slot` | enum | `include/css.h:588` | `` |
| `css_pointer_events` | enum | `include/css.h:362` | `` |
| `css_position` | enum | `include/css.h:185` | `` |
| `css_print_color_adjust` | enum | `include/css.h:413` | `` |
| `css_resize` | enum | `include/css.h:461` | `` |
| `css_resolve_anim_keyframes` | function | `include/css.h:1406` | `void css_resolve_anim_keyframes(css_style *s, const css_sheet *sheet);` |
| `css_scroll_behavior` | enum | `include/css.h:465` | `` |
| `css_sel` | struct | `include/css.h:1119` | `` |
| `css_sheet` | type_alias | `include/css.h:1113` | `typedef struct css_sheet css_sheet;` |
| `css_sheet_state_hit` | function | `include/css.h:1411` | `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const struct css_element *el);` |
| `css_sheet_uses_containers` | function | `include/css.h:1163` | `int css_sheet_uses_containers(const css_sheet *sheet);` |
| `css_sheet_uses_counters` | function | `include/css.h:1156` | `int css_sheet_uses_counters(const css_sheet *sheet);` |
| `css_sheet_viewport_h` | function | `include/css.h:1159` | `double css_sheet_viewport_h(const css_sheet *sheet);` |
| `css_status` | enum | `include/css.h:30` | `` |
| `css_style` | struct | `include/css.h:674` | `` |
| `css_table_layout` | enum | `include/css.h:332` | `` |
| `css_text_decoration_style` | enum | `include/css.h:301` | `` |
| `css_text_overflow` | enum | `include/css.h:277` | `` |
| `css_text_rendering` | enum | `include/css.h:450` | `` |
| `css_text_transform` | enum | `include/css.h:156` | `` |
| `css_touch_action` | enum | `include/css.h:469` | `` |
| `css_ua_heading_em` | function | `include/css.h:1382` | `double css_ua_heading_em(int level);` |
| `css_user_select` | enum | `include/css.h:350` | `` |
| `css_valign` | enum | `include/css.h:161` | `` |
| `css_visibility` | enum | `include/css.h:245` | `` |
| `css_white_space` | enum | `include/css.h:167` | `` |
| `css_word_break` | enum | `include/css.h:292` | `` |
| `cvr_table` | struct | `include/css.h:1346` | `` |
| `declared` | function | `include/css.h:987` | `* function was not declared (identity: 0 offset / 100% scale / 0deg). * Percentage translate arguments are not...` |
| `family` | function | `include/css.h:804` | `* LOCAL family (spec/text_shape.md section 7);` |
| `inherited_px` | function | `include/css.h:1370` | `* whose PARENT computes to inherited_px (<= 0 = unknown -> the CSS initial). * * Exported because the caller that...` |
| `interp_color_scheme` | function | `include/css.h:411` | `int interp_color_scheme(const char *v);` |
| `name` | function | `include/css.h:1387` | `* name (NULL = not a heading). */ double css_computed_font_size_for_tag(const css_style *o, double inherited_px...` |
| `order` | function | `include/css.h:1246` | `* cascade order (specificity, then document order), then the element's own * inline_style (which wins)....` |
| `palette` | function | `include/css.h:1180` | `* so an inactive theme * palette (a dark palette in a light render) can never clobber the active one. *...` |
| `parent` | function | `include/css.h:1111` | `* parent (the root) leaves the initial values. */ void css_inherit_from(css_style *st, const css_style *parent);` |
| `prefers_dark` | type_alias | `include/css.h:1120` | `typedef struct css_media { int prefers_dark;` |
| `prop` | type_alias | `include/css.h:1203` | `typedef struct css_drop { char prop[CSS_DROP_PROP_MAX];` |
| `scaleY` | function | `include/css.h:983` | `* scaleY() as a PERCENT of identity (100 = scale(1) * convention);` |
| `slots` | function | `include/css.h:996` | `* parse time into ALL seven slots (singular matrices fail closed);` |
| `them` | function | `include/css.h:1235` | `* all of them (CSS Cascade 5 section 6.2). Page text must pass through css_defang_origin first. */ #define...` |
| `translate` | function | `include/css.h:982` | `* translate()/translateX()/translateY();` |
| `verbatim` | function | `include/css.h:104` | `* the quoted row strings verbatim (flex_layout parses them);` |
| `CAR_INLINE_SPEC` | macro | `include/css_atrule.h:18` | `#define CAR_INLINE_SPEC` |
| `CAR_LAYER_NAME_MAX` | macro | `include/css_atrule.h:17` | `#define CAR_LAYER_NAME_MAX` |
| `CAR_LAYER_USER` | macro | `include/css_atrule.h:19` | `#define CAR_LAYER_USER` |
| `CAR_MAX_DEPTH` | macro | `include/css_atrule.h:15` | `#define CAR_MAX_DEPTH` |
| `CAR_MAX_LAYERS` | macro | `include/css_atrule.h:16` | `#define CAR_MAX_LAYERS` |
| `FREEDOM_CSS_ATRULE_H` | macro | `include/css_atrule.h:2` | `#define FREEDOM_CSS_ATRULE_H` |
| `car_effective_spec` | function | `include/css_atrule.h:45` | `int car_effective_spec(int spec, int layer, int important);` |
| `car_layer_rank` | function | `include/css_atrule.h:41` | `int car_layer_rank(car_layers *L, const char *name, size_t len);` |
| `car_layers` | struct | `include/css_atrule.h:32` | `` |
| `car_ops` | struct | `include/css_atrule.h:23` | `` |
| `car_supports` | function | `include/css_atrule.h:30` | `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops);` |
| `CB_AUTO_REJECT` | macro | `include/css_box.h:10` | `#define CB_AUTO_REJECT` |
| `CB_AUTO_RESET` | macro | `include/css_box.h:12` | `#define CB_AUTO_RESET` |
| `CB_AUTO_RESET_NONE` | macro | `include/css_box.h:13` | `#define CB_AUTO_RESET_NONE` |
| `CB_AUTO_VALUE` | macro | `include/css_box.h:11` | `#define CB_AUTO_VALUE` |
| `FREEDOM_CSS_BOX_H` | macro | `include/css_box.h:2` | `#define FREEDOM_CSS_BOX_H` |
| `block` | function | `include/css_box.h:21` | `* For contexts with no element and no containing block (media query values). */ int cb_math_length_px(const char *v...` |
| `cb_emit_len` | function | `include/css_box.h:24` | `int cb_emit_len(css_decl *dst, int cap, int slot, const char *val, int allow_auto, int allow_neg);` |
| `cb_expand_box2` | function | `include/css_box.h:28` | `int cb_expand_box2(const char *val, int slot_start, int slot_end, int allow_auto, int allow_neg, css_decl *dst, int...` |
| `cb_expand_box4` | function | `include/css_box.h:26` | `int cb_expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg, css_decl *dst, int cap);` |
| `cb_expand_grid_auto_cols` | function | `include/css_box.h:56` | `int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap);` |
| `cb_expand_grid_template_cols` | function | `include/css_box.h:55` | `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap);` |
| `cb_interp_align` | function | `include/css_box.h:42` | `int cb_interp_align(const char *v);` |
| `cb_interp_display` | function | `include/css_box.h:51` | `int cb_interp_display(const char *v);` |
| `cb_interp_fontsize_ex` | function | `include/css_box.h:43` | `int cb_interp_fontsize_ex(const char *v, int *abs_out);` |
| `cb_interp_gap` | function | `include/css_box.h:52` | `int cb_interp_gap(const char *v);` |
| `cb_interp_gridcols` | function | `include/css_box.h:54` | `int cb_interp_gridcols(const char *v);` |
| `cb_interp_justify` | function | `include/css_box.h:53` | `int cb_interp_justify(const char *v);` |
| `cb_interp_len` | function | `include/css_box.h:23` | `int cb_interp_len(const char *v, int allow_auto, int *out);` |
| `cb_interp_len_px` | function | `include/css_box.h:17` | `int cb_interp_len_px(const char *v, double *px);` |
| `cb_interp_lineheight` | function | `include/css_box.h:44` | `int cb_interp_lineheight(const char *v);` |
| `cb_interp_lp` | function | `include/css_box.h:30` | `int cb_interp_lp(const char *v, int allow_auto, int allow_pct, int *out_px, int *out_pm);` |
| `cb_interp_style` | function | `include/css_box.h:49` | `int cb_interp_style(const char *v);` |
| `cb_interp_textdeco` | function | `include/css_box.h:50` | `int cb_interp_textdeco(const char *v);` |
| `cb_interp_weight` | function | `include/css_box.h:48` | `int cb_interp_weight(const char *v);` |
| `cb_length_px` | function | `include/css_box.h:15` | `int cb_length_px(const char *v, double *px);` |
| `cb_lineheight_is_length` | function | `include/css_box.h:47` | `int cb_lineheight_is_length(const char *v, int line);` |
| `cb_lp_can_be_nonneg` | function | `include/css_box.h:40` | `int cb_lp_can_be_nonneg(int px_val, int pct_pm);` |
| `cb_next_ws_token` | function | `include/css_box.h:41` | `int cb_next_ws_token(const char **p, char *tok, size_t cap);` |
| `cb_value_em_milli` | function | `include/css_box.h:32` | `int cb_value_em_milli(const char *v);` |
| `cb_value_lh_milli` | function | `include/css_box.h:34` | `int cb_value_lh_milli(const char *v);` |
| `rectangle` | function | `include/css_box.h:36` | `* rectangle (top, right, bottom, left): px[i] + pm[i]/1000 of the border box (height for * top/bottom, width for...` |
| `strings` | function | `include/css_box.h:58` | `* Quoted area strings (the grid-template shorthand's row half) are skipped. */ int...` |
| `CCH_CHAIN_MAX` | macro | `include/css_chain.h:26` | `#define CCH_CHAIN_MAX` |
| `CCH_NTH_MAX` | macro | `include/css_chain.h:28` | `#define CCH_NTH_MAX` |
| `CCH_SIB_MAX` | macro | `include/css_chain.h:27` | `#define CCH_SIB_MAX` |
| `COMPARED` | function | `include/css_chain.h:102` | `* pointer is only ever COMPARED (a detached element is never freed while the document * lives). Returns 1 when the...` |
| `FREEDOM_CSS_CHAIN_H` | macro | `include/css_chain.h:2` | `#define FREEDOM_CSS_CHAIN_H` |
| `box` | function | `include/css_chain.h:127` | `* generated box (css_resolve_pseudo) against the same element context. * font_size is el's own COMPUTED font-size...` |
| `cch_element_matches` | function | `include/css_chain.h:85` | `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel);` |
| `cch_element_matches_any_in` | function | `include/css_chain.h:96` | `int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n, lxb_dom_element_t *scope);` |
| `cch_path` | type_alias | `include/css_chain.h:69` | `typedef struct cch_path cch_path;` |
| `cch_path_free` | function | `include/css_chain.h:74` | `void cch_path_free(cch_path *pa);` |
| `cch_path_new` | function | `include/css_chain.h:70` | `cch_path *cch_path_new(void);` |
| `cch_path_on_style` | function | `include/css_chain.h:73` | `void cch_path_on_style(cch_path *p, cch_style_fn fn, void *ctx);` |
| `cch_state` | struct | `include/css_chain.h:108` | `` |
| `cch_state_bits` | function | `include/css_chain.h:115` | `unsigned cch_state_bits(const cch_state *s, const void *dom_node);` |
| `cch_state_matters` | function | `include/css_chain.h:124` | `int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now);` |
| `cch_state_of` | function | `include/css_chain.h:119` | `cch_state *cch_state_of(lxb_dom_node_t *doc_node);` |
| `cvr_chain` | struct | `include/css_chain.h:51` | `` |
| `cvr_table` | struct | `include/css_chain.h:52` | `` |
| `lacks` | function | `include/css_chain.h:89` | `* the element lacks (csel's subj_req) is rejected before the ancestor chain is built: on a * query that scans a...` |
| `CC_COLOR_CURRENT` | macro | `include/css_color.h:59` | `#define CC_COLOR_CURRENT` |
| `CC_COLOR_TRANSPARENT` | macro | `include/css_color.h:60` | `#define CC_COLOR_TRANSPARENT` |
| `FREEDOM_CSS_COLOR_H` | macro | `include/css_color.h:2` | `#define FREEDOM_CSS_COLOR_H` |
| `b` | type_alias | `include/css_color.h:26` | `typedef struct cc_rgb { unsigned char r, g, b;` |
| `cc_pack` | function | `include/css_color.h:49` | `int cc_pack(cc_rgb c);` |
| `cc_rgb` | struct | `include/css_color.h:27` | `` |
| `cc_status` | enum | `include/css_color.h:31` | `` |
| `CCM_VALUE_MAX` | macro | `include/css_computed.h:17` | `#define CCM_VALUE_MAX` |
| `FREEDOM_CSS_COMPUTED_H` | macro | `include/css_computed.h:2` | `#define FREEDOM_CSS_COMPUTED_H` |
| `ccm_get` | function | `include/css_computed.h:30` | `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap);` |
| `ccm_input` | struct | `include/css_computed.h:19` | `` |
| `ccm_property_count` | function | `include/css_computed.h:36` | `size_t ccm_property_count(void);` |
| `ccm_property_name` | function | `include/css_computed.h:37` | `const char *ccm_property_name(size_t i);` |
| `ccm_ua_display` | function | `include/css_computed.h:33` | `const char *ccm_ua_display(const char *tag);` |
| `CNT_MAX_DECL` | macro | `include/css_counter.h:17` | `#define CNT_MAX_DECL` |
| `CNT_MAX_INSTANCES` | macro | `include/css_counter.h:18` | `#define CNT_MAX_INSTANCES` |
| `CNT_NAME_MAX` | macro | `include/css_counter.h:19` | `#define CNT_NAME_MAX` |
| `CNT_QUOTES_MAX` | macro | `include/css_counter.h:20` | `#define CNT_QUOTES_MAX` |
| `FREEDOM_CSS_COUNTER_H` | macro | `include/css_counter.h:9` | `#define FREEDOM_CSS_COUNTER_H` |
| `cnt_decl` | struct | `include/css_counter.h:22` | `` |
| `cnt_format` | function | `include/css_counter.h:54` | `size_t cnt_format(int style, long value, char *out, size_t cap);` |
| `cnt_hash` | function | `include/css_counter.h:35` | `unsigned cnt_hash(const char *name, size_t len);` |
| `cnt_increment` | function | `include/css_counter.h:64` | `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n);` |
| `cnt_is_marker` | function | `include/css_counter.h:50` | `int cnt_is_marker(const char *s);` |
| `cnt_leave` | function | `include/css_counter.h:68` | `void cnt_leave(cnt_state *s, int depth);` |
| `cnt_parse_content` | function | `include/css_counter.h:49` | `int cnt_parse_content(const char *val, char *out, size_t cap);` |
| `cnt_parse_quotes` | function | `include/css_counter.h:44` | `int cnt_parse_quotes(const char *val, char *out, size_t cap);` |
| `cnt_quotes` | function | `include/css_counter.h:75` | `void cnt_quotes(cnt_state *s, const char *quotes, const char *lang, size_t lang_len);` |
| `cnt_reset` | function | `include/css_counter.h:63` | `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n);` |
| `cnt_resolve` | function | `include/css_counter.h:79` | `size_t cnt_resolve(cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx, char *out, size_t cap);` |
| `cnt_set` | function | `include/css_counter.h:65` | `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n);` |
| `cnt_state` | type_alias | `include/css_counter.h:55` | `typedef struct cnt_state cnt_state;` |
| `cnt_state_free` | function | `include/css_counter.h:58` | `void cnt_state_free(cnt_state *s);` |
| `cnt_state_new` | function | `include/css_counter.h:57` | `cnt_state *cnt_state_new(void);` |
| `cnt_style` | enum | `include/css_counter.h:27` | `` |
| `name` | type_alias | `include/css_counter.h:21` | `typedef struct cnt_decl { unsigned name;` |
| `written` | function | `include/css_counter.h:38` | `* written (0 for `none`) or -1 when invalid. `dflt` is the value of an entry with no * integer: 0 for reset, 1 for...` |
| `CSS_INLINE_BG_URLS` | macro | `include/css_decl.h:28` | `#define CSS_INLINE_BG_URLS` |
| `CSS_MAX_BG_URLS` | macro | `include/css_decl.h:22` | `#define CSS_MAX_BG_URLS` |
| `CSS_MAX_CONTENT_URLS` | macro | `include/css_decl.h:23` | `#define CSS_MAX_CONTENT_URLS` |
| `CSS_MAX_KEYFRAMES` | macro | `include/css_decl.h:25` | `#define CSS_MAX_KEYFRAMES` |
| `CSS_MAX_KEYFRAME_DECLS` | macro | `include/css_decl.h:27` | `#define CSS_MAX_KEYFRAME_DECLS` |
| `CSS_MAX_KEYFRAME_STOPS` | macro | `include/css_decl.h:26` | `#define CSS_MAX_KEYFRAME_STOPS` |
| `CSS_POOL_HEADROOM` | macro | `include/css_decl.h:21` | `#define CSS_POOL_HEADROOM` |
| `CSS_POOL_INIT` | macro | `include/css_decl.h:20` | `#define CSS_POOL_INIT` |
| `CSS_WIDE_PROBE_DECLS` | macro | `include/css_decl.h:35` | `#define CSS_WIDE_PROBE_DECLS` |
| `FREEDOM_CSS_DECL_H` | macro | `include/css_decl.h:2` | `#define FREEDOM_CSS_DECL_H` |
| `contiguous` | function | `include/css_decl.h:65` | `* contiguous (dx,dy,color) so expand_shadow writes them as a group. */ P_FONTFAMILY, P_TEXTTRANSFORM...` |
| `css_decl` | struct | `include/css_decl.h:255` | `` |
| `order` | function | `include/css_decl.h:50` | `* The four margin slots are contiguous in CSS shorthand order (top,right,bottom, * left);` |
| `part` | function | `include/css_decl.h:224` | `* each P_CLIP_* edge adds to its px part (the other half of a <length-percentage>). */ P_CLIP_TOP_PM...` |
| `prop` | type_alias | `include/css_decl.h:254` | `typedef struct css_decl { int prop;` |
| `CG_LEN_UNSET` | macro | `include/css_gradient.h:22` | `#define CG_LEN_UNSET` |
| `FREEDOM_CSS_GRADIENT_H` | macro | `include/css_gradient.h:2` | `#define FREEDOM_CSS_GRADIENT_H` |
| `cg_expand_background` | function | `include/css_gradient.h:17` | `int cg_expand_background(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...` |
| `cg_expand_bg_image` | function | `include/css_gradient.h:15` | `int cg_expand_bg_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...` |
| `cg_first_url` | function | `include/css_gradient.h:13` | `int cg_first_url(const char *val, char *out, size_t outcap);` |
| `cg_parse_linear` | function | `include/css_gradient.h:55` | `int cg_parse_linear(const char *fn, int *angle, int *colors, int *positions);` |
| `cg_radial` | struct | `include/css_gradient.h:28` | `` |
| `cg_radial_len_px` | function | `include/css_gradient.h:41` | `double cg_radial_len_px(int enc, double dim);` |
| `cg_radial_shape` | enum | `include/css_gradient.h:23` | `` |
| `cg_radial_size` | enum | `include/css_gradient.h:24` | `` |
| `out` | function | `include/css_gradient.h:36` | `* Returns 1 and fills *out (defaults first) when seg is a valid prelude, 0 when seg is not * one (it is a colour...` |
| `shape` | type_alias | `include/css_gradient.h:28` | `typedef struct cg_radial { int shape;` |
| `width` | function | `include/css_gradient.h:21` | `* width (x, rx) or height (y, ry);` |
| `zero` | function | `include/css_gradient.h:45` | `* floored at a hair above zero (the spec paints the last colour for a degenerate size) and * never non-finite. Pure....` |
| `CI_COND_MAX` | macro | `include/css_import.h:20` | `#define CI_COND_MAX` |
| `CI_LM_ALL` | macro | `include/css_import.h:44` | `#define CI_LM_ALL` |
| `CI_LM_SKIP` | macro | `include/css_import.h:46` | `#define CI_LM_SKIP` |
| `CI_LM_WRAP` | macro | `include/css_import.h:45` | `#define CI_LM_WRAP` |
| `CI_MAX_DEPTH` | macro | `include/css_import.h:21` | `#define CI_MAX_DEPTH` |
| `CI_MAX_PER_PAGE` | macro | `include/css_import.h:22` | `#define CI_MAX_PER_PAGE` |
| `CI_MAX_PER_SHEET` | macro | `include/css_import.h:23` | `#define CI_MAX_PER_SHEET` |
| `CI_URL_MAX` | macro | `include/css_import.h:19` | `#define CI_URL_MAX` |
| `FREEDOM_CSS_IMPORT_H` | macro | `include/css_import.h:2` | `#define FREEDOM_CSS_IMPORT_H` |
| `ci_balanced` | function | `include/css_import.h:57` | `int ci_balanced(const char *css, size_t len);` |
| `ci_import` | struct | `include/css_import.h:25` | `` |
| `ci_link_media` | function | `include/css_import.h:53` | `int ci_link_media(const char *m, size_t len, char *out, size_t cap);` |
| `ci_scan` | function | `include/css_import.h:36` | `size_t ci_scan(const char *css, size_t len, ci_import *out, size_t cap);` |
| `ci_wrap` | function | `include/css_import.h:41` | `int ci_wrap(const ci_import *im, char *open, size_t ocap, char *close, size_t ccap);` |
| `url` | type_alias | `include/css_import.h:24` | `typedef struct ci_import { char url[CI_URL_MAX];` |
| `url` | function | `include/css_import.h:75` | `* rewritten to url("ABS"), ABS = resolve(base, ref) (spec/css_import.md, "Rebase"). * Fragment-only, schemed, empty...` |
| `zero` | function | `include/css_import.h:60` | `* outside comments and strings that would take the depth below zero (a stray closer, which * the parser folds into...` |
| `FREEDOM_CSS_INDEX_H` | macro | `include/css_index.h:12` | `#define FREEDOM_CSS_INDEX_H` |
| `cix_build` | function | `include/css_index.h:38` | `void cix_build(const css_sel *sels, size_t n, cix_index *idx);` |
| `cix_build_ptrs` | function | `include/css_index.h:41` | `void cix_build_ptrs(css_sel *const *sels, size_t n, cix_index *idx);` |
| `cix_entry` | struct | `include/css_index.h:19` | `` |
| `cix_free` | function | `include/css_index.h:44` | `void cix_free(cix_index *idx);` |
| `cix_index` | struct | `include/css_index.h:27` | `` |
| `index` | function | `include/css_index.h:48` | `* index (the caller then scans linearly). */ size_t cix_candidates(const cix_index *idx, const css_element *el...` |
| `key` | type_alias | `include/css_index.h:18` | `typedef struct cix_entry { uint64_t key;` |
| `selector` | function | `include/css_index.h:5` | `* selective simple selector (id, else first class, else tag, else universal). * cix_candidates returns, in ascending...` |
| `CL_FALLBACK_CAP_RATIO` | macro | `include/css_length.h:67` | `#define CL_FALLBACK_CAP_RATIO` |
| `CL_FALLBACK_CH_RATIO` | macro | `include/css_length.h:66` | `#define CL_FALLBACK_CH_RATIO` |
| `CL_FALLBACK_EX_RATIO` | macro | `include/css_length.h:59` | `#define CL_FALLBACK_EX_RATIO` |
| `CL_FALLBACK_IC_RATIO` | macro | `include/css_length.h:68` | `#define CL_FALLBACK_IC_RATIO` |
| `CL_INITIAL_FONT_SIZE` | macro | `include/css_length.h:39` | `#define CL_INITIAL_FONT_SIZE` |
| `CL_MAX_TOKEN` | macro | `include/css_length.h:33` | `#define CL_MAX_TOKEN` |
| `CL_NORMAL_LINE_RATIO` | macro | `include/css_length.h:47` | `#define CL_NORMAL_LINE_RATIO` |
| `FREEDOM_CSS_LENGTH_H` | macro | `include/css_length.h:2` | `#define FREEDOM_CSS_LENGTH_H` |
| `cl_cq_rewrite` | function | `include/css_length.h:280` | `size_t cl_cq_rewrite(const char *s, double w, double h, double fw, double fh, char *out, size_t cap);` |
| `cl_ctx` | struct | `include/css_length.h:93` | `` |
| `cl_has_cq_units` | function | `include/css_length.h:284` | `int cl_has_cq_units(const char *s);` |
| `cl_is_length_unit` | function | `include/css_length.h:258` | `int cl_is_length_unit(const char *unit, size_t unit_len);` |
| `cl_lp` | struct | `include/css_length.h:141` | `` |
| `cl_number` | function | `include/css_length.h:242` | `int cl_number(const char *s, double *out, const char **endp);` |
| `cl_status` | enum | `include/css_length.h:70` | `` |
| `cl_unit_font_ratio` | function | `include/css_length.h:194` | `double cl_unit_font_ratio(const char *unit, size_t unit_len);` |
| `cl_unit_is_font_relative` | function | `include/css_length.h:169` | `* cl_unit_is_font_relative() draws. */ /* * Re-fits a resolved length to a different font-size: * * used = px + em *...` |
| `font` | function | `include/css_length.h:43` | `* painter measures it per font (gui/bui_text.c);` |
| `font_size` | type_alias | `include/css_length.h:93` | `typedef struct cl_ctx { double font_size;` |
| `here` | function | `include/css_length.h:198` | `* Every input cl_resolve accepts resolves identically here (with has_pct 0);` |
| `length` | function | `include/css_length.h:218` | `* * A basis that is not a usable length (negative, zero, non-finite) contributes * nothing, but the absolute...` |
| `prelude` | function | `include/css_length.h:108` | `* correct context for a media query prelude (whose `em` is defined to use the * initial font size, never the...` |
| `px` | type_alias | `include/css_length.h:141` | `typedef struct cl_lp { double px;` |
| `CM_LAYERS` | macro | `include/css_mask.h:12` | `#define CM_LAYERS` |
| `FREEDOM_CSS_MASK_H` | macro | `include/css_mask.h:2` | `#define FREEDOM_CSS_MASK_H` |
| `cm_clip` | enum | `include/css_mask.h:15` | `` |
| `cm_comp` | enum | `include/css_mask.h:14` | `` |
| `cm_decode_layer` | function | `include/css_mask.h:36` | `void cm_decode_layer(int meta, int alphas, int poss, cm_layer *out);` |
| `cm_encode_layer` | function | `include/css_mask.h:35` | `void cm_encode_layer(const cm_layer *l, int *meta, int *alphas, int *poss);` |
| `cm_is_mask_prop` | function | `include/css_mask.h:28` | `int cm_is_mask_prop(const char *prop);` |
| `cm_layer` | struct | `include/css_mask.h:19` | `` |
| `kind` | type_alias | `include/css_mask.h:19` | `typedef struct cm_layer { int kind;` |
| `malformed` | function | `include/css_mask.h:31` | `* the value is unsupported or malformed (the caller drops the declaration). */ int cm_expand(const char *prop, const...` |
| `CMQ_CONTAINER_NAMES` | macro | `include/css_mq.h:37` | `#define CMQ_CONTAINER_NAMES` |
| `CMQ_MAX_DEPTH` | macro | `include/css_mq.h:16` | `#define CMQ_MAX_DEPTH` |
| `CMQ_TOK_MAX` | macro | `include/css_mq.h:17` | `#define CMQ_TOK_MAX` |
| `FREEDOM_CSS_MQ_H` | macro | `include/css_mq.h:2` | `#define FREEDOM_CSS_MQ_H` |
| `cmq_container` | struct | `include/css_mq.h:41` | `` |
| `cmq_container_decl` | function | `include/css_mq.h:63` | `int cmq_container_decl(const char *prop, const char *val, int *type, unsigned names[CMQ_CONTAINER_NAMES], int...` |
| `cmq_container_surely` | function | `include/css_mq.h:34` | `int cmq_container_surely(const char *s, size_t len, int max_width);` |
| `cmq_env` | struct | `include/css_mq.h:19` | `` |
| `cmq_matches` | function | `include/css_mq.h:28` | `int cmq_matches(const char *s, size_t len, const cmq_env *env);` |
| `cmq_name_hash` | function | `include/css_mq.h:50` | `unsigned cmq_name_hash(const char *s, size_t n);` |
| `names` | type_alias | `include/css_mq.h:41` | `typedef struct cmq_container { unsigned names[CMQ_CONTAINER_NAMES];` |
| `width_px` | type_alias | `include/css_mq.h:18` | `typedef struct cmq_env { int width_px;` |
| `CN_MAX_DEPTH` | macro | `include/css_nest.h:18` | `#define CN_MAX_DEPTH` |
| `CN_MAX_OUT_FACTOR` | macro | `include/css_nest.h:20` | `#define CN_MAX_OUT_FACTOR` |
| `CN_MAX_SELECTORS` | macro | `include/css_nest.h:19` | `#define CN_MAX_SELECTORS` |
| `CN_OUT_SLACK` | macro | `include/css_nest.h:21` | `#define CN_OUT_SLACK` |
| `FREEDOM_CSS_NEST_H` | macro | `include/css_nest.h:10` | `#define FREEDOM_CSS_NEST_H` |
| `cn_has_nesting` | function | `include/css_nest.h:27` | `int cn_has_nesting(const char *css, size_t len);` |
| `cn_status` | enum | `include/css_nest.h:23` | `` |
| `CSEL_ATTRS_KNOWN` | macro | `include/css_select.h:256` | `#define CSEL_ATTRS_KNOWN` |
| `CSEL_FOLD_MARK` | macro | `include/css_select.h:280` | `#define CSEL_FOLD_MARK` |
| `CSEL_FOLD_PREFIX` | macro | `include/css_select.h:279` | `#define CSEL_FOLD_PREFIX` |
| `CSEL_IDENT_SCRATCH` | macro | `include/css_select.h:281` | `#define CSEL_IDENT_SCRATCH` |
| `CSEL_IS_MAX_ALT` | macro | `include/css_select.h:220` | `#define CSEL_IS_MAX_ALT` |
| `CSEL_IS_TEXT_MAX` | macro | `include/css_select.h:219` | `#define CSEL_IS_TEXT_MAX` |
| `CSEL_SUB_IS_ARG` | macro | `include/css_select.h:131` | `#define CSEL_SUB_IS_ARG(sub)` |
| `CSS_MAX_CLASSES_PER_SEL` | macro | `include/css_select.h:32` | `#define CSS_MAX_CLASSES_PER_SEL` |
| `CSS_MAX_SUB_SELS` | macro | `include/css_select.h:92` | `#define CSS_MAX_SUB_SELS` |
| `CSS_SUB_MAX_ATTRS` | macro | `include/css_select.h:93` | `#define CSS_SUB_MAX_ATTRS` |
| `CSS_SUB_MAX_PSEUDOS` | macro | `include/css_select.h:94` | `#define CSS_SUB_MAX_PSEUDOS` |
| `CSS_TOK_MAX` | macro | `include/css_select.h:27` | `#define CSS_TOK_MAX` |
| `CSS_VAL_TOK_MAX` | macro | `include/css_select.h:31` | `#define CSS_VAL_TOK_MAX` |
| `FREEDOM_CSS_SELECT_H` | macro | `include/css_select.h:2` | `#define FREEDOM_CSS_SELECT_H` |
| `comb` | type_alias | `include/css_select.h:164` | `typedef struct css_sel { int comb[CSS_MAX_COMPOUNDS];` |
| `conservative` | function | `include/css_select.h:266` | `* Pure and conservative (anything unrecognised answers 1). A selector that answers 0 matches * from the element's...` |
| `csel_anc_reject` | function | `include/css_select.h:258` | `static inline int csel_anc_reject(const css_sel *sel, const css_element *el)` |
| `csel_attr_value_ok` | function | `include/css_select.h:298` | `int csel_attr_value_ok(const css_attr_match *am, const char *v);` |
| `csel_ci_eq` | function | `include/css_select.h:318` | `static inline int csel_ci_eq(const char *a, const char *b)` |
| `csel_ci_starts` | function | `include/css_select.h:327` | `static inline int csel_ci_starts(const char *a, const char *p)` |
| `csel_compact_dup` | function | `include/css_select.h:200` | `css_sel *csel_compact_dup(const css_sel *sel);` |
| `csel_compact_size` | function | `include/css_select.h:195` | `size_t csel_compact_size(int nparts);` |
| `csel_decl_end` | function | `include/css_select.h:310` | `size_t csel_decl_end(const char *s, size_t i, size_t b, int stop_brace);` |
| `csel_element_attr_bits` | function | `include/css_select.h:257` | `unsigned long long csel_element_attr_bits(const css_element *e);` |
| `csel_element_feature_bits` | function | `include/css_select.h:253` | `unsigned long long csel_element_feature_bits(const css_element *e);` |
| `csel_emit_utf8` | function | `include/css_select.h:284` | `size_t csel_emit_utf8(unsigned int cp, char *out);` |
| `csel_escape_len` | function | `include/css_select.h:288` | `size_t csel_escape_len(const char *s, size_t i, size_t b);` |
| `csel_expand_is` | function | `include/css_select.h:225` | `int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap, size_t *nout);` |
| `csel_has_matches` | function | `include/css_select.h:303` | `int csel_has_matches(const css_sel *sel, const css_pseudo_match *pm, const void *dom_node);` |
| `csel_ident_ch` | function | `include/css_select.h:355` | `static inline int csel_ident_ch(char c)` |
| `csel_ident_eq` | function | `include/css_select.h:292` | `int csel_ident_eq(const char *stored, const char *tok, size_t tlen);` |
| `csel_ident_fold` | function | `include/css_select.h:290` | `void csel_ident_fold(const char *src, size_t len, char *dst);` |
| `csel_is_alt` | struct | `include/css_select.h:221` | `` |
| `csel_is_shadow_scoped` | function | `include/css_select.h:229` | `int csel_is_shadow_scoped(const css_sel *sel);` |
| `csel_lower_ch` | function | `include/css_select.h:314` | `static inline char csel_lower_ch(char c)` |
| `csel_matches` | function | `include/css_select.h:245` | `int csel_matches(const css_sel *sel, const css_element *el, const char *target_id, int allow_pseudo_el, int...` |
| `csel_node_state` | function | `include/css_select.h:305` | `unsigned csel_node_state(const void *dom_node);` |
| `csel_parse` | function | `include/css_select.h:204` | `int csel_parse(const char *s, size_t a, size_t b, css_sel *sel);` |
| `csel_read_ident` | function | `include/css_select.h:295` | `int csel_read_ident(const char *s, size_t *ip, size_t b, char *dst, int lower);` |
| `csel_span_eq` | function | `include/css_select.h:336` | `static inline int csel_span_eq(const char *a, const char *b, size_t n, int ci)` |
| `csel_state_hit` | function | `include/css_select.h:236` | `int csel_state_hit(const css_sel *sel, unsigned bits, const css_element *el);` |
| `csel_sub_class` | function | `include/css_select.h:128` | `int csel_sub_class(const css_sub_sel *sub, int k, char *out);` |
| `csel_substr` | function | `include/css_select.h:347` | `static inline int csel_substr(const char *hay, const char *needle, int ci)` |
| `csel_unescape` | function | `include/css_select.h:286` | `void csel_unescape(char *dst, size_t cap, const char *src, size_t n);` |
| `css_attr_match` | struct | `include/css_select.h:97` | `` |
| `css_compound` | struct | `include/css_select.h:147` | `` |
| `css_pseudo_match` | struct | `include/css_select.h:136` | `` |
| `css_sel` | struct | `include/css_select.h:164` | `` |
| `css_sub_sel` | struct | `include/css_select.h:104` | `` |
| `document` | function | `include/css_select.h:232` | `* of the document (css_sel.pierces == 0) does not style it. */ int csel_in_shadow(const css_element *el);` |
| `identifier` | function | `include/css_select.h:272` | `* A selector identifier (tag, .class, #id) is read with CSS escapes decoded * (`.md\:flex` is the class "md:flex")...` |
| `kind` | type_alias | `include/css_select.h:136` | `typedef struct css_pseudo_match { int kind;` |
| `name` | type_alias | `include/css_select.h:97` | `typedef struct css_attr_match { char name[CSS_TOK_MAX];` |
| `tag` | type_alias | `include/css_select.h:103` | `typedef struct css_sub_sel { char tag[CSS_TOK_MAX];` |
| `tag` | type_alias | `include/css_select.h:147` | `typedef struct css_compound { char tag[CSS_TOK_MAX];` |
| `text` | type_alias | `include/css_select.h:221` | `typedef struct csel_is_alt { char text[CSEL_IS_TEXT_MAX];` |
| `FREEDOM_CSS_TEXT_H` | macro | `include/css_text.h:2` | `#define FREEDOM_CSS_TEXT_H` |
| `ct_emit_spacing` | function | `include/css_text.h:24` | `int ct_emit_spacing(css_decl *dst, int cap, int slot, const char *val);` |
| `ct_expand_shadow` | function | `include/css_text.h:25` | `int ct_expand_shadow(const char *val, css_decl *dst, int cap);` |
| `ct_expand_valign` | function | `include/css_text.h:14` | `int ct_expand_valign(const char *val, css_decl *dst, int cap);` |
| `ct_interp_aspect_ratio` | function | `include/css_text.h:20` | `int ct_interp_aspect_ratio(const char *v, int *num, int *den);` |
| `ct_interp_direction` | function | `include/css_text.h:21` | `int ct_interp_direction(const char *v);` |
| `ct_interp_fontfamily` | function | `include/css_text.h:10` | `int ct_interp_fontfamily(const char *v);` |
| `ct_interp_liststyle` | function | `include/css_text.h:22` | `int ct_interp_liststyle(const char *v);` |
| `ct_interp_opacity` | function | `include/css_text.h:12` | `int ct_interp_opacity(const char *v);` |
| `ct_interp_spacing` | function | `include/css_text.h:23` | `int ct_interp_spacing(const char *v, int *out);` |
| `ct_interp_tabsize` | function | `include/css_text.h:17` | `int ct_interp_tabsize(const char *v);` |
| `ct_interp_textdeco_style` | function | `include/css_text.h:18` | `int ct_interp_textdeco_style(const char *v);` |
| `ct_interp_textdeco_thickness` | function | `include/css_text.h:19` | `int ct_interp_textdeco_thickness(const char *v);` |
| `ct_interp_texttransform` | function | `include/css_text.h:11` | `int ct_interp_texttransform(const char *v);` |
| `ct_interp_transition_property` | function | `include/css_text.h:15` | `int ct_interp_transition_property(const char *v);` |
| `ct_interp_valign` | function | `include/css_text.h:13` | `int ct_interp_valign(const char *v);` |
| `ct_interp_whitespace` | function | `include/css_text.h:16` | `int ct_interp_whitespace(const char *v);` |
| `FREEDOM_CSS_VALUES_H` | macro | `include/css_values.h:2` | `#define FREEDOM_CSS_VALUES_H` |
| `black` | function | `include/css_values.h:27` | `* transparent black (127 << 24) -- text that paints nothing, not an absent * value. CC_COLOR_CURRENT and -1...` |
| `cv_bg_alpha_of` | function | `include/css_values.h:15` | `int cv_bg_alpha_of(const char *v);` |
| `cv_color_ok` | function | `include/css_values.h:14` | `int cv_color_ok(int c);` |
| `cv_filter_scale` | function | `include/css_values.h:20` | `double cv_filter_scale(int pct);` |
| `cv_interp_bg` | function | `include/css_values.h:30` | `int cv_interp_bg(const char *v);` |
| `cv_interp_color` | function | `include/css_values.h:13` | `int cv_interp_color(const char *v);` |
| `cv_parse_color` | function | `include/css_values.h:12` | `int cv_parse_color(const char *v);` |
| `cv_parse_color_t7` | function | `include/css_values.h:24` | `int cv_parse_color_t7(const char *v);` |
| `CVR_CHAIN_MAX` | macro | `include/css_vars.h:45` | `#define CVR_CHAIN_MAX` |
| `CVR_MAX_DEPTH` | macro | `include/css_vars.h:22` | `#define CVR_MAX_DEPTH` |
| `CVR_MAX_ENTRIES` | macro | `include/css_vars.h:21` | `#define CVR_MAX_ENTRIES` |
| `CVR_MAX_LOOKUPS` | macro | `include/css_vars.h:26` | `#define CVR_MAX_LOOKUPS` |
| `CVR_NAME_MAX` | macro | `include/css_vars.h:19` | `#define CVR_NAME_MAX` |
| `CVR_VALUE_MAX` | macro | `include/css_vars.h:20` | `#define CVR_VALUE_MAX` |
| `FREEDOM_CSS_VARS_H` | macro | `include/css_vars.h:2` | `#define FREEDOM_CSS_VARS_H` |
| `cvr_chain` | struct | `include/css_vars.h:46` | `` |
| `cvr_collect_decls` | function | `include/css_vars.h:83` | `void cvr_collect_decls(cvr_table *t, const char *s, size_t a, size_t b);` |
| `cvr_count` | function | `include/css_vars.h:71` | `size_t cvr_count(const cvr_table *t);` |
| `cvr_ent` | struct | `include/css_vars.h:28` | `` |
| `cvr_free` | function | `include/css_vars.h:78` | `void cvr_free(cvr_table *t);` |
| `cvr_get` | function | `include/css_vars.h:69` | `const char *cvr_get(const cvr_table *t, const char *name, size_t nlen);` |
| `cvr_lookup` | function | `include/css_vars.h:96` | `const char *cvr_lookup(const cvr_scope *sc, const char *name, size_t nlen);` |
| `cvr_reset` | function | `include/css_vars.h:75` | `void cvr_reset(cvr_table *t);` |
| `cvr_scope` | struct | `include/css_vars.h:54` | `` |
| `cvr_table` | struct | `include/css_vars.h:35` | `` |
| `declaration` | function | `include/css_vars.h:91` | `* then drops the whole declaration (CSS Variables 1: invalid at computed time). */ int cvr_resolve(const char *val...` |
| `name` | function | `include/css_vars.h:62` | `* name (last declaration wins). Returns 1 when stored, 0 when dropped: a name that * is not "--" + at least one...` |
| `DR_KEY_MAX` | macro | `include/data_refs.h:15` | `#define DR_KEY_MAX` |
| `DR_MAX_BYTES` | macro | `include/data_refs.h:18` | `#define DR_MAX_BYTES` |
| `DR_MAX_ENTRIES` | macro | `include/data_refs.h:17` | `#define DR_MAX_ENTRIES` |
| `DR_MIN_LEN` | macro | `include/data_refs.h:16` | `#define DR_MIN_LEN` |
| `DR_SCHEME` | macro | `include/data_refs.h:14` | `#define DR_SCHEME` |
| `FREEDOM_DATA_REFS_H` | macro | `include/data_refs.h:2` | `#define FREEDOM_DATA_REFS_H` |
| `dr_add` | function | `include/data_refs.h:33` | `const char *dr_add(dr_table *t, const char *url, size_t len);` |
| `dr_clear` | function | `include/data_refs.h:38` | `void dr_clear(dr_table *t);` |
| `dr_entry` | struct | `include/data_refs.h:20` | `` |
| `dr_expand` | function | `include/data_refs.h:45` | `int dr_expand(const dr_table *t, const char *text, char *out, size_t cap);` |
| `dr_find` | function | `include/data_refs.h:36` | `const char *dr_find(const dr_table *t, const char *ref);` |
| `dr_is_ref` | function | `include/data_refs.h:37` | `int dr_is_ref(const char *s);` |
| `dr_lift` | function | `include/data_refs.h:42` | `char *dr_lift(dr_table *t, const char *css, size_t len, size_t *outlen);` |
| `dr_table` | struct | `include/data_refs.h:26` | `` |
| `key` | type_alias | `include/data_refs.h:19` | `typedef struct dr_entry { char key[DR_KEY_MAX];` |
| `DU_MAX_ENCODED_LEN` | macro | `include/data_url.h:43` | `#define DU_MAX_ENCODED_LEN` |
| `FREEDOM_DATA_URL_H` | macro | `include/data_url.h:2` | `#define FREEDOM_DATA_URL_H` |
| `allocation` | function | `include/data_url.h:21` | `* * du_base64_payload does no allocation (it only slices the caller's url string);` |
| `closed` | function | `include/data_url.h:65` | `* 4 fails closed (DU_ERR_BAD_BASE64) -- never decodes a partial prefix. * b64/out/out_len == NULL (with b64_len !=...` |
| `du_is_data_url` | function | `include/data_url.h:46` | `int du_is_data_url(const char *url);` |
| `du_status` | enum | `include/data_url.h:27` | `` |
| `worker` | function | `include/data_url.h:59` | `* the confined worker (du_decode). */ du_status du_shape_ok(const char *url);` |
| `FREEDOM_DISK_STORE_H` | macro | `include/disk_store.h:2` | `#define FREEDOM_DISK_STORE_H` |
| `ds_free` | function | `include/disk_store.h:47` | `void ds_free(uint8_t *buf, size_t len);` |
| `ds_status` | enum | `include/disk_store.h:25` | `` |
| `DNR_MAX_DOMAIN_ENTRIES` | macro | `include/dnr.h:20` | `#define DNR_MAX_DOMAIN_ENTRIES` |
| `DNR_MAX_EXT_PATH` | macro | `include/dnr.h:21` | `#define DNR_MAX_EXT_PATH` |
| `DNR_MAX_FILTER` | macro | `include/dnr.h:19` | `#define DNR_MAX_FILTER` |
| `DNR_MAX_RULES` | macro | `include/dnr.h:18` | `#define DNR_MAX_RULES` |
| `FREEDOM_DNR_H` | macro | `include/dnr.h:2` | `#define FREEDOM_DNR_H` |
| `dnr_engine` | type_alias | `include/dnr.h:31` | `typedef struct dnr_engine dnr_engine;` |
| `dnr_finish` | function | `include/dnr.h:64` | `int dnr_finish(dnr_engine *e);` |
| `dnr_free` | function | `include/dnr.h:93` | `void dnr_free(dnr_engine *e);` |
| `dnr_header_ops` | function | `include/dnr.h:75` | `size_t dnr_header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx, char...` |
| `dnr_header_ops_slow` | function | `include/dnr.h:77` | `size_t dnr_header_ops_slow(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx...` |
| `dnr_new` | function | `include/dnr.h:55` | `dnr_engine *dnr_new(void);` |
| `dnr_redirect_paths` | function | `include/dnr.h:82` | `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap);` |
| `dnr_request` | struct | `include/dnr.h:37` | `` |
| `dnr_result` | struct | `include/dnr.h:48` | `` |
| `dnr_rule_count` | function | `include/dnr.h:66` | `size_t dnr_rule_count(const dnr_engine *e);` |
| `dnr_type_from_name` | function | `include/dnr.h:91` | `int dnr_type_from_name(const char *name);` |
| `dnr_url_filter_match` | function | `include/dnr.h:88` | `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url);` |
| `exceeded` | function | `include/dnr.h:60` | `* file is not a JSON array or a bound would be exceeded (nothing of it is kept then). */ long...` |
| `verdict` | type_alias | `include/dnr.h:47` | `typedef struct dnr_result { dnr_verdict verdict;` |
| `DRD_MAX_PLAN` | macro | `include/dnr_redirect.h:20` | `#define DRD_MAX_PLAN` |
| `DRD_MAX_URL` | macro | `include/dnr_redirect.h:19` | `#define DRD_MAX_URL` |
| `FREEDOM_DNR_REDIRECT_H` | macro | `include/dnr_redirect.h:2` | `#define FREEDOM_DNR_REDIRECT_H` |
| `drd_apply` | function | `include/dnr_redirect.h:31` | `int drd_apply(drd_kind kind, const char *plan, const drx *re, const char *url, char *out, size_t cap);` |
| `drd_parse` | function | `include/dnr_redirect.h:27` | `int drd_parse(const jsl_doc *d, int node, const drx *re, drd_kind *kind, char *plan, size_t cap);` |
| `DRX_CAPS` | macro | `include/dnr_regex.h:20` | `#define DRX_CAPS` |
| `DRX_MAX_DEPTH` | macro | `include/dnr_regex.h:18` | `#define DRX_MAX_DEPTH` |
| `DRX_MAX_PATTERN` | macro | `include/dnr_regex.h:16` | `#define DRX_MAX_PATTERN` |
| `DRX_MAX_PROG` | macro | `include/dnr_regex.h:17` | `#define DRX_MAX_PROG` |
| `DRX_MAX_REPEAT` | macro | `include/dnr_regex.h:19` | `#define DRX_MAX_REPEAT` |
| `DRX_NONE` | macro | `include/dnr_regex.h:21` | `#define DRX_NONE` |
| `FREEDOM_DNR_REGEX_H` | macro | `include/dnr_regex.h:2` | `#define FREEDOM_DNR_REGEX_H` |
| `drx` | type_alias | `include/dnr_regex.h:28` | `typedef struct drx drx;` |
| `drx_free` | function | `include/dnr_regex.h:52` | `void drx_free(drx *r);` |
| `drx_groups` | function | `include/dnr_regex.h:38` | `int drx_groups(const drx *r);` |
| `drx_match` | function | `include/dnr_regex.h:42` | `int drx_match(const drx *r, const char *text, size_t len, size_t cap[DRX_CAPS]);` |
| `drx_search` | function | `include/dnr_regex.h:45` | `int drx_search(const drx *r, const char *text, size_t len);` |
| `drx_search_slow` | function | `include/dnr_regex.h:50` | `int drx_search_slow(const drx *r, const char *text, size_t len, size_t *at);` |
| `drx_status` | enum | `include/dnr_regex.h:23` | `` |
| `DT_SCAN_MAX` | macro | `include/doc_title.h:14` | `#define DT_SCAN_MAX` |
| `FREEDOM_DOC_TITLE_H` | macro | `include/doc_title.h:5` | `#define FREEDOM_DOC_TITLE_H` |
| `dt_scan` | function | `include/doc_title.h:20` | `int dt_scan(const char *html, size_t len, char *out, size_t cap);` |
| `DOM` | function | `include/dom.h:181` | `* DOM (a <canvas>'s pixels, spec/js_canvas.md 3), so the next derivation must not be skipped. */ void...` |
| `DOM_KIND_COMMENT` | macro | `include/dom.h:263` | `#define DOM_KIND_COMMENT` |
| `DOM_KIND_ELEMENT` | macro | `include/dom.h:261` | `#define DOM_KIND_ELEMENT` |
| `DOM_KIND_NONE` | macro | `include/dom.h:260` | `#define DOM_KIND_NONE` |
| `DOM_KIND_TEXT` | macro | `include/dom.h:262` | `#define DOM_KIND_TEXT` |
| `DOM_MAX_HANDLES` | macro | `include/dom.h:266` | `#define DOM_MAX_HANDLES` |
| `DOM_NODE_NONE` | macro | `include/dom.h:37` | `#define DOM_NODE_NONE` |
| `FREEDOM_DOM_H` | macro | `include/dom.h:2` | `#define FREEDOM_DOM_H` |
| `count` | function | `include/dom.h:70` | `* match count (which may exceed cap, so the caller can size a buffer). */ /* getElementsByTagName: the elements IN...` |
| `cycle` | function | `include/dom.h:217` | `* Rejects a cycle (child being an ancestor of parent). Invalid handle / self / cycle * => DOM_ERR_NULL_ARG. */...` |
| `document` | function | `include/dom.h:161` | `* repeated reads never grow the document (spec/dom.md 12). Copy it to keep it. */ const char...` |
| `dom_attribute_names` | function | `include/dom.h:155` | `size_t dom_attribute_names(const dom_index *idx, dom_node_id node, const char **names, size_t *lens, size_t cap);` |
| `dom_document_position` | function | `include/dom.h:128` | `size_t dom_document_position(const dom_index *idx, dom_node_id node);` |
| `dom_document_title` | function | `include/dom.h:165` | `const char *dom_document_title(const dom_index *idx, size_t *len);` |
| `dom_free` | function | `include/dom.h:48` | `void dom_free(dom_index *idx);` |
| `dom_get_attribute` | function | `include/dom.h:148` | `const char *dom_get_attribute(const dom_index *idx, dom_node_id node, const char *name, size_t *len);` |
| `dom_get_by_class` | function | `include/dom.h:77` | `size_t dom_get_by_class(const dom_index *idx, const char *cls, dom_node_id *out, size_t cap);` |
| `dom_get_by_tag` | function | `include/dom.h:75` | `size_t dom_get_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap);` |
| `dom_in_shadow_tree` | function | `include/dom.h:115` | `int dom_in_shadow_tree(const dom_index *idx, dom_node_id node);` |
| `dom_index` | type_alias | `include/dom.h:40` | `typedef struct dom_index dom_index;` |
| `dom_is_connected` | function | `include/dom.h:67` | `int dom_is_connected(const dom_index *idx, dom_node_id node);` |
| `dom_matches` | function | `include/dom.h:118` | `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector);` |
| `dom_node_count` | function | `include/dom.h:51` | `size_t dom_node_count(const dom_index *idx);` |
| `dom_node_id` | type_alias | `include/dom.h:34` | `typedef uint32_t dom_node_id;` |
| `dom_node_kind` | function | `include/dom.h:269` | `int dom_node_kind(const dom_index *idx, dom_node_id node);` |
| `dom_place` | enum | `include/dom.h:235` | `` |
| `dom_precedes` | function | `include/dom.h:131` | `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b);` |
| `dom_set_focus` | function | `include/dom.h:191` | `void dom_set_focus(dom_index *idx, dom_node_id node, int visible);` |
| `dom_set_shadow_top` | function | `include/dom.h:195` | `void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on);` |
| `dom_set_sheet_off` | function | `include/dom.h:186` | `void dom_set_sheet_off(dom_index *idx, dom_node_id node, int off);` |
| `dom_sheet_off` | function | `include/dom.h:187` | `int dom_sheet_off(const dom_index *idx, dom_node_id node);` |
| `dom_status` | enum | `include/dom.h:26` | `` |
| `dom_tag_name` | function | `include/dom.h:145` | `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len);` |
| `dom_tree_query_selector_all` | function | `include/dom.h:111` | `size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root, const char *selector, dom_node_id *out...` |
| `dom_tree_text_content` | function | `include/dom.h:285` | `const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len);` |
| `element` | function | `include/dom.h:108` | `* every custom element (Reddit's login sent each field twice). The engine's own walks keep the * piercing variants...` |
| `index` | function | `include/dom.h:294` | `* stays valid in the index (not freed). Invalid handle / not-a-child => DOM_ERR_NULL_ARG. */ dom_status...` |
| `length` | function | `include/dom.h:319` | `* length (no children => an owned empty string). Uses a chain of fixed-size * blocks internally so there is no hard...` |
| `parent` | function | `include/dom.h:244` | `* child of parent (for the *_REF places) or an invalid handle => DOM_ERR_NULL_ARG. */ dom_status...` |
| `process` | function | `include/dom.h:326` | `* modules in the same process (style resolution). NULL for a bad or non-element * handle. Valid until the next...` |
| `sight` | function | `include/dom.h:331` | `* first sight (an innerHTML subtree has no handles until something asks). Registration * is not a tree change...` |
| `tree` | function | `include/dom.h:59` | `* tree (the index only grows, so a node a script removed is still registered and must not be * found);` |
| `valid` | function | `include/dom.h:170` | `* detached node stays valid (it just becomes unreachable from the root and is no * longer rendered). These never...` |
| `DD_FIELD_MAX` | macro | `include/dom_debug.h:28` | `#define DD_FIELD_MAX` |
| `FREEDOM_DOM_DEBUG_H` | macro | `include/dom_debug.h:2` | `#define FREEDOM_DOM_DEBUG_H` |
| `dd_format` | function | `include/dom_debug.h:36` | `size_t dd_format(const rd_doc *doc, char *out, size_t cap);` |
| `dd_format_css` | function | `include/dom_debug.h:41` | `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap);` |
| `DL_ERR_OVERFLOW` | function | `include/download.h:81` | `* DL_ERR_OVERFLOW (out left empty). url/content_disposition NULL => absent. */ dl_status dl_pick_name(const char...` |
| `DL_FALLBACK_NAME` | macro | `include/download.h:30` | `#define DL_FALLBACK_NAME` |
| `DL_MAX_BYTES` | macro | `include/download.h:31` | `#define DL_MAX_BYTES` |
| `DL_NAME_MAX` | macro | `include/download.h:29` | `#define DL_NAME_MAX` |
| `FREEDOM_DOWNLOAD_H` | macro | `include/download.h:2` | `#define FREEDOM_DOWNLOAD_H` |
| `basename` | function | `include/download.h:86` | `* sanitized basename (a name still containing '/' is rejected => DL_ERR_OVERFLOW, * so the path can never escape...` |
| `dl_image_page` | function | `include/download.h:59` | `char *dl_image_page(const char *body, size_t len, const char *content_type, const char *path, size_t *out_len);` |
| `dl_is_image_page` | function | `include/download.h:64` | `int dl_is_image_page(const char *html, size_t len);` |
| `dl_is_text` | function | `include/download.h:47` | `int dl_is_text(const char *content_type);` |
| `dl_is_text_path` | function | `include/download.h:50` | `int dl_is_text_path(const char *path);` |
| `dl_original` | function | `include/download.h:68` | `char *dl_original(const char *html, size_t len, char *type, size_t type_cap, size_t *out_len);` |
| `dl_should_download` | function | `include/download.h:43` | `int dl_should_download(const char *content_type, const char *content_disposition);` |
| `dl_status` | enum | `include/download.h:33` | `` |
| `dl_text_page` | function | `include/download.h:54` | `char *dl_text_page(const char *body, size_t len, const char *title, size_t *out_len);` |
| `literal` | function | `include/download.h:72` | `* a static string literal (never freed). */ const char *dl_ext_for_type(const char *content_type);` |
| `EK_MAX_BYTES` | macro | `include/exact_key.h:15` | `#define EK_MAX_BYTES` |
| `FREEDOM_EXACT_KEY_H` | macro | `include/exact_key.h:2` | `#define FREEDOM_EXACT_KEY_H` |
| `ek_equal` | function | `include/exact_key.h:34` | `int ek_equal(const ek_key *a, const ek_key *b);` |
| `ek_free` | function | `include/exact_key.h:40` | `void ek_free(ek_key *k);` |
| `ek_init` | function | `include/exact_key.h:24` | `void ek_init(ek_key *k);` |
| `ek_key` | struct | `include/exact_key.h:17` | `` |
| `ek_put` | function | `include/exact_key.h:31` | `void ek_put(ek_key *k, const void *p, size_t len);` |

Next: [SYMBOLS_p8.md](SYMBOLS_p8.md)
