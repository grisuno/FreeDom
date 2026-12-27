# Subsystem: src (page 3 of 22)
Previous: [KB_src_p2.md](KB_src_p2.md)

## src/csp_match.c
- Doc: split_host: for (size_t i = 0; i < a.n; ++i) if (lower(a.p[i]) != lower(b.p[i])) return 0...
- Layer: utility
- Language: c
- Symbols:
  - `url_parts` (struct, line 11)
  - `url_ask` (struct, line 170)
  - `inline_ask` (struct, line 196)
  - `path` (type_alias, line 10) `typedef struct url_parts { span scheme, host, port, path;`
  - `k` (type_alias, line 169) `typedef struct url_ask { cspm_kind k;`
  - `k` (type_alias, line 195) `typedef struct inline_ask { cspm_kind k;`
  - `same_ci` (function, line 23) `static int same_ci(span a, span b)`
  - `find_char` (function, line 30) `static size_t find_char(span s, char c)`
  - `cut` (function, line 36) `static span cut(span s, size_t from, size_t to)`
  - `split_host` (function, line 39) `static void split_host(span a, span *host, span *port)`
  - `split_url` (function, line 46) `static int split_url(const char *u, url_parts *o)`
  - `scheme_ok` (function, line 69) `static int scheme_ok(span want, span have)`
  - `default_port` (function, line 76) `static const char *default_port(span scheme)`
  - `port_ok` (function, line 80) `static int port_ok(span want, const url_parts *u)`
  - `host_ok` (function, line 87) `static int host_ok(span want, span have)`
  - `hex` (function, line 96) `static int hex(char c)`
  - `path_byte` (function, line 99) `static int path_byte(span s, size_t *i)`
  - `path_ok` (function, line 108) `static int path_ok(span want, span have)`
  - `self_ok` (function, line 116) `static int self_ok(const url_parts *self, const url_parts *u)`
  - `source_ok` (function, line 123) `static int source_ok(span t, const url_parts *u, const url_parts *self, int redirected)`
  - `nonce_ok` (function, line 139) `static int nonce_ok(span t, const cspm_asker *who)`
  - `is_hash` (function, line 145) `static int is_hash(span t)`
  - `hash_ok` (function, line 147) `static int hash_ok(span t, const char *s, size_t n)`
  - `every_policy` (function, line 154) `static int every_policy(const char *list, const char *const *chain, judge_fn judge, const void *ctx)`
  - `has_token` (function, line 163) `static int has_token(span sources, const char *want)`
  - `judge_url` (function, line 172) `static int judge_url(span sources, const void *vask)`
  - `cspm_url_ok` (function, line 187) `int cspm_url_ok(const char *list, cspm_kind k, const char *url, const char *self, const cspm_aske...`
  - `judge_inline` (function, line 198) `static int judge_inline(span sources, const void *vask)`
  - `cspm_inline_ok` (function, line 214) `int cspm_inline_ok(const char *list, cspm_kind k, const char *s, size_t n, const cspm_asker *who)`
  - `judge_style_attr` (function, line 222) `static int judge_style_attr(span sources, const void *vask)`
  - `cspm_style_attr_ok` (function, line 235) `int cspm_style_attr_ok(const char *list, const char *s, size_t n)`
  - `judge_eval` (function, line 240) `static int judge_eval(span sources, const void *wasm)`
  - `cspm_eval_ok` (function, line 244) `int cspm_eval_ok(const char *list)`
  - `cspm_wasm_ok` (function, line 245) `int cspm_wasm_ok(const char *list)`
  - `judge_never` (function, line 249) `static int judge_never(span sources, const void *ctx)`
  - `cspm_has_ancestors` (function, line 251) `int cspm_has_ancestors(const char *list)`
  - `cspm_ancestor_ok` (function, line 253) `int cspm_ancestor_ok(const char *list, const char *ancestor, const char *self)`
  - `cspm_directive` (function, line 260) `const char *cspm_directive(cspm_kind k)`
  - `cspm_from_headers` (function, line 262) `char *cspm_from_headers(const char *lines, int *bad)`
- Depends on: `include/csp_match.h`, `include/sri.h`, `src/csp_internal.h`

## src/csp_request.c
- Doc: csp_request -- see include/csp_request.h and spec/csp.md.
- Layer: utility
- Language: c
- Symbols:
  - `cspr_kind` (function, line 4) `int cspr_kind(rqm_dest d)`
  - `cspr_admits` (function, line 19) `int cspr_admits(const rqm_ask *a, const char *url, int redirected)`
- Depends on: `include/csp_request.h`

## src/css.c
- Doc: parse_num: Parses a leading non-negative number (digits + optional fraction).
- Layer: utility
- Language: c
- Symbols:
  - `parse_num` (function, line 18) `int parse_num(const char *s, double *out, const char **endp)`
  - `parse_color` (function, line 29) `static int parse_color(const char *v)`
  - `interp_color` (function, line 33) `int interp_color(const char *v)`
  - `css_wide_keyword` (function, line 46) `int css_wide_keyword(const char *v)`
  - `bg_alpha_of` (function, line 58) `int bg_alpha_of(const char *v)`
  - `interp_bg` (function, line 62) `int interp_bg(const char *v)`
  - `expand_bg_image` (function, line 70) `int expand_bg_image(const char *val, css_decl *dst, int cap,
                           char (*ur...`
  - `expand_background` (function, line 75) `int expand_background(const char *val, css_decl *dst, int cap,
                             char ...`
  - `emit_len` (function, line 80) `int emit_len(css_decl *dst, int cap, int slot, const char *val,
                    int allow_aut...`
  - `expand_box4` (function, line 85) `int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg,
                   ...`
  - `expand_box2` (function, line 90) `int expand_box2(const char *val, int slot_start, int slot_end,
                       int allow_a...`
  - `interp_len` (function, line 95) `int interp_len(const char *v, int allow_auto, int *out)`
  - `interp_lp` (function, line 99) `int interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, int...`
  - `lp_can_be_nonneg` (function, line 104) `int lp_can_be_nonneg(int px_val, int pct_pm)`
  - `next_ws_token` (function, line 108) `int next_ws_token(const char **p, char *tok, size_t cap)`
  - `interp_align` (function, line 112) `int interp_align(const char *v)`
  - `interp_fontsize_ex` (function, line 116) `int interp_fontsize_ex(const char *v, int *abs_out)`
  - `interp_lineheight` (function, line 119) `int interp_lineheight(const char *v)`
  - `interp_weight` (function, line 123) `int interp_weight(const char *v)`
  - `interp_style` (function, line 127) `int interp_style(const char *v)`
  - `interp_textdeco` (function, line 131) `int interp_textdeco(const char *v)`
  - `interp_display` (function, line 135) `int interp_display(const char *v)`
  - `interp_gap` (function, line 139) `int interp_gap(const char *v)`
  - `interp_justify` (function, line 143) `int interp_justify(const char *v)`
  - `expand_grid_template_cols` (function, line 147) `int expand_grid_template_cols(const char *val, css_decl *dst, int cap)`
  - `interp_fontfamily` (function, line 153) `int interp_fontfamily(const char *v)`
  - `interp_texttransform` (function, line 154) `int interp_texttransform(const char *v)`
  - `interp_opacity` (function, line 155) `int interp_opacity(const char *v)`
  - `expand_valign` (function, line 156) `int expand_valign(const char *val, css_decl *dst, int cap)`
  - `interp_whitespace` (function, line 157) `int interp_whitespace(const char *v)`
  - `interp_tabsize` (function, line 158) `int interp_tabsize(const char *v)`
  - `interp_textdeco_style` (function, line 159) `int interp_textdeco_style(const char *v)`
  - `interp_textdeco_thickness` (function, line 160) `int interp_textdeco_thickness(const char *v)`
  - `interp_aspect_ratio` (function, line 161) `int interp_aspect_ratio(const char *v, int *num, int *den)`
  - `interp_direction` (function, line 162) `int interp_direction(const char *v)`
  - `interp_liststyle` (function, line 163) `int interp_liststyle(const char *v)`
  - `emit_spacing` (function, line 164) `int emit_spacing(css_decl *dst, int cap, int slot, const char *val)`
  - `expand_shadow` (function, line 165) `int expand_shadow(const char *val, css_decl *dst, int cap)`
  - `interp_position` (function, line 169) `int interp_position(const char *v)`
  - `interp_boxsizing` (function, line 178) `int interp_boxsizing(const char *v)`
  - `interp_float` (function, line 184) `int interp_float(const char *v)`
  - `interp_clear` (function, line 191) `int interp_clear(const char *v)`
  - `interp_visibility` (function, line 201) `int interp_visibility(const char *v)`
  - `interp_overflow` (function, line 208) `int interp_overflow(const char *v)`
  - `interp_cursor` (function, line 240) `int interp_cursor(const char *v)`
  - `interp_text_overflow` (function, line 272) `int interp_text_overflow(const char *v)`
  - `interp_word_break` (function, line 278) `int interp_word_break(const char *v)`
  - `interp_overflow_wrap` (function, line 286) `int interp_overflow_wrap(const char *v)`
  - `interp_border_collapse` (function, line 294) `int interp_border_collapse(const char *v)`
  - `number` (function, line 303) `* number (no unit) as px (common in shorthand context like "10 5"). */
int interp_border_spacing(...`
  - `interp_empty_cells` (function, line 328) `int interp_empty_cells(const char *v)`
  - `interp_caption_side` (function, line 335) `int interp_caption_side(const char *v)`
  - `interp_table_layout` (function, line 342) `int interp_table_layout(const char *v)`
  - `interp_font_variant` (function, line 351) `int interp_font_variant(const char *v)`
  - `interp_hyphens` (function, line 379) `int interp_hyphens(const char *v)`
  - `interp_user_select` (function, line 387) `int interp_user_select(const char *v)`
  - `interp_caret_color` (function, line 396) `int interp_caret_color(const char *v)`
  - `interp_appearance` (function, line 408) `int interp_appearance(const char *v)`
  - `interp_pointer_events` (function, line 426) `int interp_pointer_events(const char *v)`
  - `interp_bg_repeat` (function, line 438) `static int interp_bg_repeat(const char *v)`
  - `interp_bg_repeat2` (function, line 449) `int interp_bg_repeat2(const char *v)`
  - `layer` (function, line 470) `* first layer (the one painted) -- so `background: url(x) no-repeat` stops tiling
 * and a later ...`
  - `expand_background_layer` (function, line 479) `int expand_background_layer(const char *val, css_decl *dst, int cap)`
  - `expand_mask_geometry` (function, line 549) `int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap)`
  - `emit_mask_image` (function, line 568) `int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap,
                  ...`
  - `interp_bg_size` (function, line 587) `int interp_bg_size(const char *v)`
  - `interp_bg_clip` (function, line 594) `int interp_bg_clip(const char *v)`
  - `interp_bg_origin` (function, line 602) `int interp_bg_origin(const char *v)`
  - `interp_bg_attachment` (function, line 609) `int interp_bg_attachment(const char *v)`
  - `interp_isolation` (function, line 616) `int interp_isolation(const char *v)`
  - `interp_contain` (function, line 622) `int interp_contain(const char *v)`
  - `interp_content_visibility` (function, line 643) `int interp_content_visibility(const char *v)`
  - `interp_image_rendering` (function, line 650) `int interp_image_rendering(const char *v)`
  - `interp_color_scheme` (function, line 658) `int interp_color_scheme(const char *v)`
  - `interp_accent_color` (function, line 671) `int interp_accent_color(const char *v)`
  - `interp_print_color_adjust` (function, line 676) `int interp_print_color_adjust(const char *v)`
  - `interp_forced_color_adjust` (function, line 682) `int interp_forced_color_adjust(const char *v)`
  - `interp_mix_blend_mode` (function, line 689) `int interp_mix_blend_mode(const char *v)`
  - `interp_object_pos` (function, line 712) `int interp_object_pos(const char *v)`
  - `interp_object_fit` (function, line 754) `int interp_object_fit(const char *v)`
  - `interp_list_style_pos` (function, line 763) `int interp_list_style_pos(const char *v)`
  - `interp_font_kerning` (function, line 769) `int interp_font_kerning(const char *v)`
  - `interp_text_rendering` (function, line 776) `int interp_text_rendering(const char *v)`
  - `interp_font_stretch` (function, line 784) `int interp_font_stretch(const char *v)`
  - `interp_resize` (function, line 797) `int interp_resize(const char *v)`
  - `interp_scroll_behavior` (function, line 805) `int interp_scroll_behavior(const char *v)`
  - `interp_overscroll_behavior` (function, line 827) `int interp_overscroll_behavior(const char *v)`
  - `interp_backface_visibility` (function, line 834) `int interp_backface_visibility(const char *v)`
  - `interp_border_style` (function, line 857) `int interp_border_style(const char *v)`
  - `sheet_viewport` (function, line 1006) `void sheet_viewport(const css_sheet *sheet, double *w, double *h)`
  - `interpret_decls` (function, line 1017) `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,
                      ...`
  - `sheet_pools_reserve` (function, line 1075) `static void sheet_pools_reserve(css_sheet *sh)`
  - `push_sel` (function, line 1081) `static int push_sel(css_sheet *sh, css_sel *sel)`
  - `push_selectors` (function, line 1104) `static void push_selectors(css_sheet *sh, const char *s, size_t ss, size_t se)`
  - `add_rule` (function, line 1127) `static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,
                     siz...`
  - `add_rule_block` (function, line 1137) `static int add_rule_block(css_sheet *sh, const char *s, size_t ds, size_t de, css_drop_log *log)`
  - `skip_at_rule` (function, line 1223) `static size_t skip_at_rule(const char *s, size_t i, size_t n)`
  - `block_end` (function, line 1239) `static size_t block_end(const char *s, size_t open, size_t n)`
  - `at_is_media` (function, line 1261) `static int at_is_media(const char *s, size_t i, size_t n)`
  - `at_keyword` (function, line 1272) `static int at_keyword(const char *s, size_t i, size_t n, const char *kw)`
  - `supports_decl_ok` (function, line 1302) `static int supports_decl_ok(void *ctx, const char *prop, const char *val)`
  - `supports_selector_ok` (function, line 1315) `static int supports_selector_ok(void *ctx, const char *sel)`
  - `supports_matches` (function, line 1324) `static int supports_matches(const char *s, size_t a, size_t b)`
  - `cq_register` (function, line 1377) `static int cq_register(css_sheet *sh, const char *text, size_t len, int max_w)`
  - `cq_holds` (function, line 1399) `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope)`
  - `layer_register` (function, line 1413) `static int layer_register(css_sheet *sh, const char *s, size_t a, size_t b,
                     ...`
  - `collect_custom_props_scoped` (function, line 1452) `void collect_custom_props_scoped(const char *s, size_t start, size_t end,
                       ...`
  - `parse_block` (function, line 1534) `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,
                        ...`
  - `csel_substr` (function, line 1312) `return known && csel_substr(val, "var(", 1);`
- Depends on: `src/css_internal.h`

## src/css_atrule.c
- Doc: keyword_at: Scratch size for one declaration or selector handed to the caller.
- Layer: utility
- Language: c
- Symbols:
  - `skip_ws` (function, line 18) `static size_t skip_ws(const char *s, size_t i, size_t b)`
  - `keyword_at` (function, line 24) `static int keyword_at(const char *s, size_t i, size_t b, const char *kw)`
  - `close_paren` (function, line 34) `static size_t close_paren(const char *s, size_t open, size_t b)`
  - `copy_trimmed` (function, line 55) `static int copy_trimmed(const char *s, size_t a, size_t b, char *dst, size_t cap, int lower)`
  - `eval_declaration` (function, line 69) `static int eval_declaration(const char *s, size_t a, size_t b, const car_ops *ops, int *ok)`
  - `eval_in_parens` (function, line 86) `static int eval_in_parens(const char *s, size_t *i, size_t b, const car_ops *ops,
               ...`
  - `eval_condition` (function, line 115) `static int eval_condition(const char *s, size_t a, size_t b, const car_ops *ops,
                ...`
  - `car_supports` (function, line 142) `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops)`
  - `car_layer_rank` (function, line 149) `int car_layer_rank(car_layers *L, const char *name, size_t len)`
  - `css_defang_origin` (function, line 172) `size_t css_defang_origin(char *s, size_t n)`
  - `car_effective_spec` (function, line 183) `int car_effective_spec(int spec, int layer, int important)`
  - `CAR_TEXT_MAX` (macro, line 14) `#define CAR_TEXT_MAX`
- Depends on: `include/css.h`, `include/css_atrule.h`, `include/css_select.h`

## src/css_bg_layers.c
- Doc: The layers of `background` (CSS Backgrounds 3 section 2.4).
- Layer: utility
- Language: c
- Symbols:
  - `css_layer_slot` (function, line 8) `int css_layer_slot(int prop, int base)`
  - `css_remap_layer` (function, line 24) `int css_remap_layer(css_decl *dst, int n, int base)`
  - `one` (function, line 33) `static int one(css_decl *dst, int cap, int prop, int ival)`
  - `next_item` (function, line 41) `static const char *next_item(const char *v)`
  - `cbl_geometry` (function, line 46) `int cbl_geometry(const char *prop, const char *val, css_decl *dst, int cap)`
  - `image_kind` (function, line 70) `static int image_kind(const css_decl *d, int n)`
  - `add_second` (function, line 81) `static int add_second(const char *rest, int kind, int shorthand, css_decl *dst, int n, int cap,
 ...`
  - `cbl_image` (function, line 122) `int cbl_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl,...`
  - `cbl_second_of_shorthand` (function, line 152) `int cbl_second_of_shorthand(const char *val, css_decl *dst, int n, int cap,
                     ...`
  - `cbl_resolve` (function, line 157) `void cbl_resolve(const css_style *cs, int geo[CSS_MASK_GEO_N])`
- Depends on: `src/css_internal.h`

## src/css_box.c
- Doc: calc_val: bare0: the token was a unitless 0.
- Layer: utility
- Language: c
- Symbols:
  - `calc_val` (struct, line 851)
  - `calc_parser` (struct, line 854)
  - `px` (type_alias, line 851) `typedef struct calc_val { double px;`
  - `cb_parse_num` (function, line 14) `static int cb_parse_num(const char *s, double *out, const char **endp)`
  - `cb_wide_keyword` (function, line 19) `static int cb_wide_keyword(const char *v)`
  - `cb_copy_trim` (function, line 26) `static size_t cb_copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)`
  - `cb_length_px` (function, line 50) `int cb_length_px(const char *v, double *px)`
  - `cb_interp_align` (function, line 55) `int cb_interp_align(const char *v)`
  - `font_units` (function, line 73) `static int font_units(double ratio)`
  - `cb_interp_fontsize_ex` (function, line 77) `int cb_interp_fontsize_ex(const char *v, int *abs_out)`
  - `cb_fontsize_px_milli` (function, line 142) `int cb_fontsize_px_milli(const char *v)`
  - `cb_interp_lineheight` (function, line 154) `int cb_interp_lineheight(const char *v)`
  - `cb_lineheight_em_milli` (function, line 204) `int cb_lineheight_em_milli(const char *v, int line)`
  - `cb_interp_weight` (function, line 218) `int cb_interp_weight(const char *v)`
  - `cb_interp_style` (function, line 228) `int cb_interp_style(const char *v)`
  - `cb_interp_textdeco` (function, line 238) `int cb_interp_textdeco(const char *v)`
  - `cb_interp_display` (function, line 258) `int cb_interp_display(const char *v)`
  - `cb_interp_gap` (function, line 342) `int cb_interp_gap(const char *v)`
  - `cb_interp_justify` (function, line 349) `int cb_interp_justify(const char *v)`
  - `cb_starts_with_ci` (function, line 381) `static int cb_starts_with_ci(const char *s, const char *pre)`
  - `count_tracks` (function, line 387) `static int count_tracks(const char *s, size_t n)`
  - `track_minmax_min` (function, line 395) `static int track_minmax_min(const char *tok)`
  - `col_size_of` (function, line 428) `static int col_size_of(const char *tok)`
  - `track_size_of` (function, line 460) `static int track_size_of(const char *tok)`
  - `count_one_repeat` (function, line 490) `static int count_one_repeat(const char *s, size_t tokstart, size_t toklen,
                      ...`
  - `walk_tracks` (function, line 537) `static int walk_tracks(const char *s, size_t n, int *sizes, int *mins, int szcap, int *pos)`
  - `cb_expand_grid_auto_cols` (function, line 592) `int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap)`
  - `track_min_of` (function, line 619) `static int track_min_of(const char *tok)`
  - `expand_auto_fill` (function, line 657) `static int expand_auto_fill(const char *val, css_decl *dst, int cap)`
  - `cb_expand_grid_template_cols` (function, line 735) `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap)`
  - `cb_expand_grid_template_rows` (function, line 761) `int cb_expand_grid_template_rows(const char *val, css_decl *dst, int cap)`
  - `calc_skip_ws` (function, line 856) `static void calc_skip_ws(calc_parser *p)`
  - `calc_match_fn` (function, line 863) `static int calc_match_fn(calc_parser *p, const char *name)`
  - `calc_piecewise` (function, line 890) `static void calc_piecewise(const calc_val *args, int nargs, calc_val *out)`
  - `calc_winner` (function, line 903) `static int calc_winner(const calc_val *args, int nargs, int kind, double basis)`
  - `calc_mathfn` (function, line 921) `static int calc_mathfn(calc_parser *p, calc_val *out, int depth, int kind)`
  - `calc_term` (function, line 1046) `static int calc_term(calc_parser *p, calc_val *out, int depth)`
  - `calc_expr` (function, line 1075) `static int calc_expr(calc_parser *p, calc_val *out, int depth)`
  - `calc_eval_val` (function, line 1098) `static int calc_eval_val(const char *v, size_t vlen, calc_val *r)`
  - `calc_eval_full` (function, line 1105) `static int calc_eval_full(const char *v, size_t vlen, double *out_px, double *out_em,
           ...`
  - `calc_eval_em` (function, line 1116) `static int calc_eval_em(const char *v, size_t vlen, double *out_em)`
  - `calc_unwrap` (function, line 1124) `static int calc_unwrap(const char *s, size_t *inner_start, size_t *inner_len)`
  - `calc_fn_kind` (function, line 1176) `static int calc_fn_kind(calc_parser *p)`
  - `lp3_of` (function, line 1183) `static cb_lp3 lp3_of(const calc_val *c)`
  - `cb_math_bounds` (function, line 1192) `int cb_math_bounds(const char *v, cb_lp3 *mid, cb_lp3 *lo, cb_lp3 *hi)`
  - `pick_basis` (function, line 1230) `static double pick_basis(const char *prop, double vw, double vh)`
  - `cb_math_pick` (function, line 1246) `int cb_math_pick(const char *prop, const char *v, double vw, double vh, char *out, size_t cap)`
  - `cb_math_length_px` (function, line 1285) `int cb_math_length_px(const char *v, double *px)`
  - `cb_interp_len_px` (function, line 1294) `int cb_interp_len_px(const char *v, double *px)`
  - `cb_interp_len` (function, line 1301) `int cb_interp_len(const char *v, int allow_auto, int *out)`
  - `pct_slot_of` (function, line 1330) `static int pct_slot_of(int slot)`
  - `cb_value_em_milli` (function, line 1380) `int cb_value_em_milli(const char *v)`
  - `cb_value_lh_milli` (function, line 1402) `int cb_value_lh_milli(const char *v)`
  - `cb_clip_inset` (function, line 1420) `int cb_clip_inset(const char *val, int px[4], int pm[4])`
  - `cb_interp_lp` (function, line 1454) `int cb_interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, ...`
  - `cb_emit_len` (function, line 1558) `int cb_emit_len(css_decl *dst, int cap, int slot, const char *val,
                    int allow_...`
  - `interp_len` (function, line 1659) `* this file that might hand a token to interp_len (transitively: margin/padding/
 * inset, flex-b...`
  - `cb_expand_box2` (function, line 1732) `int cb_expand_box2(const char *val, int slot_start, int slot_end,
                       int allo...`
  - `RELATIVE` (function, line 64) `* or RELATIVE (of the inherited size). Absolute: px/pt/rem/viewport units and the * absolute keywords. Relative: em...`
  - `repeat` (function, line 370) `* repeat(<positive-integer>, <track-list>) into (count * tracks-in-pattern). * repeat(auto-fill|...) /...`
  - `resolve` (function, line 426) `* only columns resolve (spec/grid_tracks.md). */ static int track_size_of(const char *tok);`
  - `accepts` (function, line 821) `* itself accepts (no %: this engine has no containing block to resolve it * against, so calc() cannot reach further...`
  - `term` (function, line 1461) `* the same expression and failed closed on the percentage term (its property * may not accept one);`
  - `CSS_CALC_MAX_DEPTH` (macro, line 829) `#define CSS_CALC_MAX_DEPTH`
  - `CSS_MATHFN_MAX_ARGS` (macro, line 833) `#define CSS_MATHFN_MAX_ARGS`
  - `AUTO_REJECT` (macro, line 1527) `#define AUTO_REJECT`
  - `AUTO_VALUE` (macro, line 1528) `#define AUTO_VALUE`
  - `AUTO_RESET` (macro, line 1529) `#define AUTO_RESET`
  - `AUTO_RESET_NONE` (macro, line 1533) `#define AUTO_RESET_NONE`
- Depends on: `include/css.h`, `include/css_box.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_select.h`, `include/css_values.h`

## src/css_cascade.c
- Doc: cq_container_box: The element's nearest query container's content box for container query units...
- Layer: utility
- Language: c
- Symbols:
  - `cand_cmp` (function, line 16) `static int cand_cmp(const void *pa, const void *pb)`
  - `cq_container_box` (function, line 80) `static void cq_container_box(const css_element *el, double *w, double *h)`
  - `cq_resolve_text` (function, line 93) `static int cq_resolve_text(char *v, size_t cap, const css_element *el, const css_sheet *sheet)`
  - `apply_var_source` (function, line 106) `static void apply_var_source(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
        ...`
  - `apply_rule` (function, line 145) `static void apply_rule(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
              ...`
  - `fold_font_relative` (function, line 193) `static void fold_font_relative(css_style *o, int *wi, int *ws, int *wo,
                         ...`
  - `lp_at` (function, line 256) `static double lp_at(int px, int pm, double basis)`
  - `meet_bound` (function, line 263) `static void meet_bound(int *px, int *pm, const int bound[2], int is_max, double basis)`
  - `fold_size_bounds` (function, line 272) `static void fold_size_bounds(css_style *o, const int *wi, const int *ws, const int *wo,
         ...`
  - `css_resolve_el` (function, line 292) `css_style css_resolve_el(const css_sheet *sheet, const css_element *el,
                         ...`
  - `css_resolve_el_ex` (function, line 297) `css_style css_resolve_el_ex(const css_sheet *sheet, const css_element *el,
                      ...`
  - `pseudo_of` (function, line 304) `static int pseudo_of(int which)`
  - `css_resolve_pseudo` (function, line 314) `css_style css_resolve_pseudo(const css_sheet *sheet, const css_element *el, int which)`
  - `resolve_core` (function, line 325) `static css_style resolve_core(const css_sheet *sheet, const css_element *el,
                    ...`
  - `css_resolve` (function, line 631) `css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id,
                  ...`
  - `css_style_of_decls` (function, line 652) `css_style css_style_of_decls(const css_decl *d, int n, const char (*urls)[CSS_URL_MAX], const cha...`
  - `css_font_face_count` (function, line 663) `size_t css_font_face_count(const css_sheet *sheet)`
  - `css_font_face_at` (function, line 667) `int css_font_face_at(const css_sheet *sheet, size_t i,
                     char *family, size_t ...`
  - `css_parse_inline` (function, line 677) `css_style css_parse_inline(const char *style, size_t len)`
  - `css_sheet_uses_containers` (function, line 681) `int css_sheet_uses_containers(const css_sheet *sheet)`
  - `css_sheet_uses_counters` (function, line 689) `int css_sheet_uses_counters(const css_sheet *sheet)`
  - `css_sheet_state_hit` (function, line 699) `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const css_element *el)`
  - `css_custom_value` (function, line 705) `int css_custom_value(const css_sheet *sheet, const cvr_chain *vars, const char *name, char *out, ...`
- Depends on: `src/css_internal.h`

## src/css_chain.c
- Doc: cch_node: One element's selector inputs (tag/id/classes) plus its css_element view, with *...
- Layer: utility
- Language: c
- Symbols:
  - `cch_node` (struct, line 31)
  - `cch_path` (struct, line 442)
  - `tag` (type_alias, line 31) `typedef struct cch_node { char tag[CCH_TAG_MAX];`
  - `cls_space` (function, line 53) `static int cls_space(char c)`
  - `release_node` (function, line 101) `static void release_node(cch_node *node)`
  - `release_nodes` (function, line 115) `static void release_nodes(cch_node *nodes, int n)`
  - `capture_attrs` (function, line 122) `static void capture_attrs(cch_node *node, lxb_dom_element_t *e)`
  - `shadow_top_encapsulated` (function, line 177) `static int shadow_top_encapsulated(const lxb_dom_node_t *n)`
  - `fill_css_node` (function, line 187) `static void fill_css_node(lxb_dom_element_t *e, cch_node *node)`
  - `sibling_position` (function, line 255) `static void sibling_position(lxb_dom_node_t *n, int *nth, int *nsib)`
  - `sibling_type_position` (function, line 273) `static void sibling_type_position(lxb_dom_node_t *n, int *nth, int *nsib)`
  - `count_children` (function, line 301) `static int count_children(lxb_dom_node_t *n)`
  - `fill_structure` (function, line 309) `static void fill_structure(lxb_dom_node_t *n, css_element *e)`
  - `load_prev` (function, line 318) `static const css_element *load_prev(const css_element *e)`
  - `demand` (function, line 352) `* siblings of any of them load on demand (load_prev). Returns the subject css_element (&chain[0]....`
  - `cch_element_style_vars` (function, line 401) `css_style cch_element_style_vars(lxb_dom_element_t *el, const css_sheet *sheet,
                 ...`
  - `element_style_ls` (function, line 408) `static css_style element_style_ls(lxb_dom_element_t *el, const css_sheet *sheet,
                ...`
  - `cch_path_on_style` (function, line 450) `void cch_path_on_style(cch_path *p, cch_style_fn fn, void *ctx)`
  - `cch_path_new` (function, line 456) `cch_path *cch_path_new(void)`
  - `path_truncate` (function, line 460) `static void path_truncate(cch_path *pa, int keep)`
  - `cch_path_free` (function, line 467) `void cch_path_free(cch_path *pa)`
  - `cch_element_style_path` (function, line 474) `css_style cch_element_style_path(cch_path *pa, lxb_dom_element_t *el, const css_sheet *sheet,
   ...`
  - `cch_pseudo_style` (function, line 530) `css_style cch_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet, int which,
            ...`
  - `cch_element_style` (function, line 547) `css_style cch_element_style(lxb_dom_element_t *el, const css_sheet *sheet)`
  - `matches_in` (function, line 552) `static int matches_in(lxb_dom_element_t *el, const css_sel *sel, lxb_dom_element_t *scope)`
  - `cch_element_matches` (function, line 567) `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel)`
  - `cch_element_matches_any` (function, line 571) `int cch_element_matches_any(lxb_dom_element_t *el, const css_sel *sels, size_t n)`
  - `cch_element_matches_any_in` (function, line 575) `int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n,
            ...`
  - `cch_set_target` (function, line 589) `int cch_set_target(lxb_dom_node_t *doc_node, lxb_dom_element_t *el)`
  - `cch_state_of` (function, line 598) `cch_state *cch_state_of(lxb_dom_node_t *doc_node)`
  - `cch_state_matters` (function, line 607) `int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now)`
  - `chain` (function, line 350) `* the ancestor chain (for descendant/child combinators), nth/nsib on every node * (so a zebra `tr:nth-child(even)...`
  - `CCH_TAG_MAX` (macro, line 18) `#define CCH_TAG_MAX`
  - `CCH_ID_MAX` (macro, line 19) `#define CCH_ID_MAX`
  - `CCH_CLASS_BUF` (macro, line 20) `#define CCH_CLASS_BUF`
  - `CCH_MAX_CLASSES` (macro, line 21) `#define CCH_MAX_CLASSES`
  - `CCH_CLASS_SPILL_MAX` (macro, line 24) `#define CCH_CLASS_SPILL_MAX`
  - `CCH_MAX_ATTRS` (macro, line 25) `#define CCH_MAX_ATTRS`
  - `CCH_ATTR_BUF` (macro, line 26) `#define CCH_ATTR_BUF`
  - `CCH_ATTR_SPILL_MAX` (macro, line 27) `#define CCH_ATTR_SPILL_MAX`
- Depends on: `include/css_chain.h`, `include/css_select.h`, `include/flat_tree.h`

## src/css_color.c
- Doc: normalize: Trims surrounding ASCII spaces and lowercases into out (CC_TOKEN_MAX bytes). *...
- Layer: utility
- Language: c
- Symbols:
  - `cc_named` (struct, line 34)
  - `cc_cv` (struct, line 223)
  - `cc_cp` (struct, line 224)
  - `v` (type_alias, line 222) `typedef struct cc_cv { double v;`
  - `ascii_lower` (function, line 119) `static int ascii_lower(int c)`
  - `hex_val` (function, line 123) `static int hex_val(int c)`
  - `normalize` (function, line 132) `static int normalize(const char *token, char *out)`
  - `parse_hex` (function, line 146) `static int parse_hex(const char *s, cc_rgb *out)`
  - `cc_cws` (function, line 226) `static void cc_cws(cc_cp *c)`
  - `cc_cfactor` (function, line 229) `static int cc_cfactor(cc_cp *c, cc_cv *out, int depth)`
  - `cc_cterm` (function, line 250) `static int cc_cterm(cc_cp *c, cc_cv *out, int depth)`
  - `cc_cexpr` (function, line 269) `static int cc_cexpr(cc_cp *c, cc_cv *out, int depth)`
  - `cc_fold_calc` (function, line 285) `static int cc_fold_calc(const char **b, const char **e, char *buf, size_t cap)`
  - `cc_round` (function, line 305) `static long cc_round(double v)`
  - `parse_component` (function, line 310) `static int parse_component(const char *b, const char *e, int is_alpha, int *out)`
  - `parse_hsl_comp` (function, line 343) `static int parse_hsl_comp(const char *b, const char *e, int is_hue, int *out)`
  - `span` (function, line 431) `* span (when a slash is present) into ab/ae, and returns the component count,
 * or -1. Bounded: ...`
  - `parse_func` (function, line 508) `static int parse_func(const char *s, cc_rgb *out)`
  - `lab_comp` (function, line 581) `static int lab_comp(const char *b, const char *e, double pct_ref, int is_hue, double *out)`
  - `srgb_encode` (function, line 609) `static unsigned char srgb_encode(double lin)`
  - `oklab_to_rgb` (function, line 616) `static void oklab_to_rgb(double L, double a, double b, cc_rgb *out)`
  - `lab_to_rgb` (function, line 627) `static void lab_to_rgb(double L, double a, double b, cc_rgb *out)`
  - `parse_lab_family` (function, line 643) `static int parse_lab_family(const char *s, cc_rgb *out)`
  - `named_cmp` (function, line 681) `static int named_cmp(const void *key, const void *element)`
  - `parse_named` (function, line 715) `static int parse_named(const char *s, cc_rgb *out)`
  - `cc_parse` (function, line 728) `cc_status cc_parse(const char *token, cc_rgb *out)`
  - `strncmp` (function, line 743) `strncmp(buf, "oklab(", 6) == 0 || strncmp(buf, "oklch(", 6) == 0)`
  - `cc_pack` (function, line 768) `int cc_pack(cc_rgb c)`
  - `cc_unpack` (function, line 772) `cc_rgb cc_unpack(int packed)`
  - `CC_TOKEN_MAX` (macro, line 20) `#define CC_TOKEN_MAX`
  - `CC_CHANNEL_MAX` (macro, line 23) `#define CC_CHANNEL_MAX`
  - `CC_PERCENT_MAX` (macro, line 24) `#define CC_PERCENT_MAX`
  - `CC_NUMBER_MAX_DIGITS` (macro, line 29) `#define CC_NUMBER_MAX_DIGITS`
  - `CC_HSL_SCALE` (macro, line 32) `#define CC_HSL_SCALE`
  - `CC_CALC_DEPTH` (macro, line 221) `#define CC_CALC_DEPTH`
  - `CC_PI` (macro, line 577) `#define CC_PI`
- Depends on: `include/css_color.h`


Next: [KB_src_p4.md](KB_src_p4.md)
