# Subsystem: src (page 2 of 16)
Previous: [KB_src.md](KB_src.md)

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
  - `anim_iters` (function, line 119) `int anim_iters(double d)`
  - `interp_lineheight` (function, line 125) `int interp_lineheight(const char *v)`
  - `interp_weight` (function, line 129) `int interp_weight(const char *v)`
  - `interp_style` (function, line 133) `int interp_style(const char *v)`
  - `interp_textdeco` (function, line 137) `int interp_textdeco(const char *v)`
  - `interp_display` (function, line 141) `int interp_display(const char *v)`
  - `interp_gap` (function, line 145) `int interp_gap(const char *v)`
  - `interp_justify` (function, line 149) `int interp_justify(const char *v)`
  - `expand_grid_template_cols` (function, line 153) `int expand_grid_template_cols(const char *val, css_decl *dst, int cap)`
  - `interp_fontfamily` (function, line 159) `int interp_fontfamily(const char *v)`
  - `interp_texttransform` (function, line 160) `int interp_texttransform(const char *v)`
  - `interp_opacity` (function, line 161) `int interp_opacity(const char *v)`
  - `expand_valign` (function, line 162) `int expand_valign(const char *val, css_decl *dst, int cap)`
  - `interp_transition_property` (function, line 163) `int interp_transition_property(const char *v)`
  - `interp_whitespace` (function, line 164) `int interp_whitespace(const char *v)`
  - `interp_tabsize` (function, line 165) `int interp_tabsize(const char *v)`
  - `interp_textdeco_style` (function, line 166) `int interp_textdeco_style(const char *v)`
  - `interp_textdeco_thickness` (function, line 167) `int interp_textdeco_thickness(const char *v)`
  - `interp_aspect_ratio` (function, line 168) `int interp_aspect_ratio(const char *v, int *num, int *den)`
  - `interp_direction` (function, line 169) `int interp_direction(const char *v)`
  - `interp_liststyle` (function, line 170) `int interp_liststyle(const char *v)`
  - `emit_spacing` (function, line 171) `int emit_spacing(css_decl *dst, int cap, int slot, const char *val)`
  - `expand_shadow` (function, line 172) `int expand_shadow(const char *val, css_decl *dst, int cap)`
  - `interp_position` (function, line 176) `int interp_position(const char *v)`
  - `interp_boxsizing` (function, line 185) `int interp_boxsizing(const char *v)`
  - `interp_float` (function, line 191) `int interp_float(const char *v)`
  - `interp_clear` (function, line 198) `int interp_clear(const char *v)`
  - `interp_visibility` (function, line 208) `int interp_visibility(const char *v)`
  - `interp_overflow` (function, line 215) `int interp_overflow(const char *v)`
  - `interp_cursor` (function, line 247) `int interp_cursor(const char *v)`
  - `interp_text_overflow` (function, line 279) `int interp_text_overflow(const char *v)`
  - `interp_word_break` (function, line 285) `int interp_word_break(const char *v)`
  - `interp_overflow_wrap` (function, line 293) `int interp_overflow_wrap(const char *v)`
  - `interp_border_collapse` (function, line 301) `int interp_border_collapse(const char *v)`
  - `number` (function, line 310) `* number (no unit) as px (common in shorthand context like "10 5"). */
int interp_border_spacing(...`
  - `interp_empty_cells` (function, line 335) `int interp_empty_cells(const char *v)`
  - `interp_caption_side` (function, line 342) `int interp_caption_side(const char *v)`
  - `interp_table_layout` (function, line 349) `int interp_table_layout(const char *v)`
  - `interp_font_variant` (function, line 356) `int interp_font_variant(const char *v)`
  - `interp_hyphens` (function, line 364) `int interp_hyphens(const char *v)`
  - `interp_user_select` (function, line 372) `int interp_user_select(const char *v)`
  - `interp_caret_color` (function, line 381) `int interp_caret_color(const char *v)`
  - `interp_appearance` (function, line 393) `int interp_appearance(const char *v)`
  - `interp_pointer_events` (function, line 411) `int interp_pointer_events(const char *v)`
  - `interp_bg_repeat` (function, line 423) `static int interp_bg_repeat(const char *v)`
  - `interp_bg_repeat2` (function, line 434) `int interp_bg_repeat2(const char *v)`
  - `layer` (function, line 455) `* first layer (the one painted) -- so `background: url(x) no-repeat` stops tiling
 * and a later ...`
  - `expand_background_layer` (function, line 464) `int expand_background_layer(const char *val, css_decl *dst, int cap)`
  - `bg_to_mask_slot` (function, line 534) `static int bg_to_mask_slot(int prop)`
  - `remap_to_mask` (function, line 548) `static int remap_to_mask(css_decl *dst, int n)`
  - `expand_mask_geometry` (function, line 557) `int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap)`
  - `emit_mask_image` (function, line 576) `int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap,
                  ...`
  - `interp_bg_size` (function, line 595) `int interp_bg_size(const char *v)`
  - `interp_bg_clip` (function, line 602) `int interp_bg_clip(const char *v)`
  - `interp_bg_origin` (function, line 610) `int interp_bg_origin(const char *v)`
  - `interp_bg_attachment` (function, line 617) `int interp_bg_attachment(const char *v)`
  - `interp_isolation` (function, line 624) `int interp_isolation(const char *v)`
  - `interp_contain` (function, line 630) `int interp_contain(const char *v)`
  - `interp_content_visibility` (function, line 651) `int interp_content_visibility(const char *v)`
  - `interp_image_rendering` (function, line 658) `int interp_image_rendering(const char *v)`
  - `interp_color_scheme` (function, line 665) `int interp_color_scheme(const char *v)`
  - `interp_accent_color` (function, line 683) `int interp_accent_color(const char *v)`
  - `interp_print_color_adjust` (function, line 688) `int interp_print_color_adjust(const char *v)`
  - `interp_forced_color_adjust` (function, line 694) `int interp_forced_color_adjust(const char *v)`
  - `interp_mix_blend_mode` (function, line 701) `int interp_mix_blend_mode(const char *v)`
  - `interp_object_pos` (function, line 724) `int interp_object_pos(const char *v)`
  - `interp_object_fit` (function, line 766) `int interp_object_fit(const char *v)`
  - `interp_list_style_pos` (function, line 775) `int interp_list_style_pos(const char *v)`
  - `interp_font_kerning` (function, line 781) `int interp_font_kerning(const char *v)`
  - `interp_text_rendering` (function, line 788) `int interp_text_rendering(const char *v)`
  - `interp_font_stretch` (function, line 796) `int interp_font_stretch(const char *v)`
  - `interp_resize` (function, line 809) `int interp_resize(const char *v)`
  - `interp_scroll_behavior` (function, line 817) `int interp_scroll_behavior(const char *v)`
  - `interp_overscroll_behavior` (function, line 839) `int interp_overscroll_behavior(const char *v)`
  - `interp_backface_visibility` (function, line 846) `int interp_backface_visibility(const char *v)`
  - `interp_border_style` (function, line 869) `int interp_border_style(const char *v)`
  - `interpret_decls` (function, line 1010) `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,
                      ...`
  - `sheet_pools_reserve` (function, line 1068) `static void sheet_pools_reserve(css_sheet *sh)`
  - `add_rule` (function, line 1074) `static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,
                     siz...`
  - `skip_at_rule` (function, line 1203) `static size_t skip_at_rule(const char *s, size_t i, size_t n)`
  - `block_end` (function, line 1219) `static size_t block_end(const char *s, size_t open, size_t n)`
  - `at_is_media` (function, line 1241) `static int at_is_media(const char *s, size_t i, size_t n)`
  - `at_keyword` (function, line 1252) `static int at_keyword(const char *s, size_t i, size_t n, const char *kw)`
  - `supports_selector_ok` (function, line 1277) `static int supports_selector_ok(void *ctx, const char *sel)`
  - `supports_matches` (function, line 1286) `static int supports_matches(const char *s, size_t a, size_t b)`
  - `cq_register` (function, line 1339) `static int cq_register(css_sheet *sh, const char *text, size_t len, int max_w)`
  - `cq_holds` (function, line 1361) `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope)`
  - `layer_register` (function, line 1375) `static int layer_register(css_sheet *sh, const char *s, size_t a, size_t b,
                     ...`
  - `collect_custom_props_scoped` (function, line 1414) `void collect_custom_props_scoped(const char *s, size_t start, size_t end,
                       ...`
  - `parse_block` (function, line 1496) `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,
                        ...`
  - `csel_substr` (function, line 1274) `return known && csel_substr(val, "var(", 1);`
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

## src/css_box.c
- Doc: calc_val: bare0: the token was a unitless 0.
- Layer: utility
- Language: c
- Symbols:
  - `calc_val` (struct, line 807)
  - `calc_parser` (struct, line 808)
  - `px` (type_alias, line 807) `typedef struct calc_val { double px;`
  - `cb_parse_num` (function, line 13) `static int cb_parse_num(const char *s, double *out, const char **endp)`
  - `cb_wide_keyword` (function, line 18) `static int cb_wide_keyword(const char *v)`
  - `cb_copy_trim` (function, line 25) `static size_t cb_copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)`
  - `cb_length_px` (function, line 49) `int cb_length_px(const char *v, double *px)`
  - `cb_interp_align` (function, line 54) `int cb_interp_align(const char *v)`
  - `font_units` (function, line 72) `static int font_units(double ratio)`
  - `cb_interp_fontsize_ex` (function, line 76) `int cb_interp_fontsize_ex(const char *v, int *abs_out)`
  - `cb_interp_lineheight` (function, line 149) `int cb_interp_lineheight(const char *v)`
  - `cb_interp_weight` (function, line 198) `int cb_interp_weight(const char *v)`
  - `cb_interp_style` (function, line 208) `int cb_interp_style(const char *v)`
  - `cb_interp_textdeco` (function, line 218) `int cb_interp_textdeco(const char *v)`
  - `cb_interp_display` (function, line 238) `int cb_interp_display(const char *v)`
  - `cb_interp_gap` (function, line 320) `int cb_interp_gap(const char *v)`
  - `cb_interp_justify` (function, line 327) `int cb_interp_justify(const char *v)`
  - `cb_starts_with_ci` (function, line 359) `static int cb_starts_with_ci(const char *s, const char *pre)`
  - `count_tracks` (function, line 365) `static int count_tracks(const char *s, size_t n)`
  - `track_minmax_min` (function, line 373) `static int track_minmax_min(const char *tok)`
  - `col_size_of` (function, line 401) `static int col_size_of(const char *tok)`
  - `track_size_of` (function, line 428) `static int track_size_of(const char *tok)`
  - `count_one_repeat` (function, line 458) `static int count_one_repeat(const char *s, size_t tokstart, size_t toklen,
                      ...`
  - `walk_tracks` (function, line 505) `static int walk_tracks(const char *s, size_t n, int *sizes, int *mins, int szcap, int *pos)`
  - `track_min_of` (function, line 575) `static int track_min_of(const char *tok)`
  - `expand_auto_fill` (function, line 613) `static int expand_auto_fill(const char *val, css_decl *dst, int cap)`
  - `cb_expand_grid_template_cols` (function, line 691) `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap)`
  - `cb_expand_grid_template_rows` (function, line 717) `int cb_expand_grid_template_rows(const char *val, css_decl *dst, int cap)`
  - `calc_skip_ws` (function, line 810) `static void calc_skip_ws(calc_parser *p)`
  - `calc_match_fn` (function, line 817) `static int calc_match_fn(calc_parser *p, const char *name)`
  - `calc_piecewise` (function, line 844) `static double calc_piecewise(const calc_val *args, int nargs, int want_pct)`
  - `calc_mathfn` (function, line 859) `static int calc_mathfn(calc_parser *p, calc_val *out, int depth, int kind)`
  - `calc_term` (function, line 982) `static int calc_term(calc_parser *p, calc_val *out, int depth)`
  - `calc_expr` (function, line 1009) `static int calc_expr(calc_parser *p, calc_val *out, int depth)`
  - `calc_eval_full` (function, line 1031) `static int calc_eval_full(const char *v, size_t vlen, double *out_px, double *out_em,
           ...`
  - `calc_eval_em` (function, line 1045) `static int calc_eval_em(const char *v, size_t vlen, double *out_em)`
  - `calc_unwrap` (function, line 1053) `static int calc_unwrap(const char *s, size_t *inner_start, size_t *inner_len)`
  - `cb_math_length_px` (function, line 1104) `int cb_math_length_px(const char *v, double *px)`
  - `cb_interp_len_px` (function, line 1113) `int cb_interp_len_px(const char *v, double *px)`
  - `cb_interp_len` (function, line 1120) `int cb_interp_len(const char *v, int allow_auto, int *out)`
  - `pct_slot_of` (function, line 1149) `static int pct_slot_of(int slot)`
  - `cb_value_em_milli` (function, line 1199) `int cb_value_em_milli(const char *v)`
  - `cb_clip_inset` (function, line 1219) `int cb_clip_inset(const char *val, int px[4], int pm[4])`
  - `cb_interp_lp` (function, line 1253) `int cb_interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, ...`
  - `interp_len` (function, line 1429) `* this file that might hand a token to interp_len (transitively: margin/padding/
 * inset, flex-b...`
  - `cb_expand_box2` (function, line 1500) `int cb_expand_box2(const char *val, int slot_start, int slot_end,
                       int allo...`
  - `RELATIVE` (function, line 63) `* or RELATIVE (of the inherited size). Absolute: px/pt/rem/viewport units and the * absolute keywords. Relative: em...`
  - `repeat` (function, line 348) `* repeat(<positive-integer>, <track-list>) into (count * tracks-in-pattern). * repeat(auto-fill|...) /...`
  - `resolve` (function, line 399) `* only columns resolve (spec/grid_tracks.md). */ static int track_size_of(const char *tok);`
  - `accepts` (function, line 777) `* itself accepts (no %: this engine has no containing block to resolve it * against, so calc() cannot reach further...`
  - `min` (function, line 878) `* without the basis: min(50%, 600px) would compare a px half of 0 against 600 * and pick 0, i.e. collapse the...`
  - `term` (function, line 1260) `* the same expression and failed closed on the percentage term (its property * may not accept one);`
  - `CSS_CALC_MAX_DEPTH` (macro, line 785) `#define CSS_CALC_MAX_DEPTH`
  - `CSS_MATHFN_MAX_ARGS` (macro, line 789) `#define CSS_MATHFN_MAX_ARGS`
  - `AUTO_REJECT` (macro, line 1326) `#define AUTO_REJECT`
  - `AUTO_VALUE` (macro, line 1327) `#define AUTO_VALUE`
  - `AUTO_RESET` (macro, line 1328) `#define AUTO_RESET`
  - `AUTO_RESET_NONE` (macro, line 1332) `#define AUTO_RESET_NONE`
- Depends on: `include/css.h`, `include/css_box.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_select.h`, `include/css_values.h`

## src/css_cascade.c
- Doc: cq_container_box: The element's nearest query container's content box for container query units...
- Layer: utility
- Language: c
- Symbols:
  - `cand_cmp` (function, line 17) `static int cand_cmp(const void *pa, const void *pb)`
  - `cq_container_box` (function, line 81) `static void cq_container_box(const css_element *el, double *w, double *h)`
  - `cq_resolve_text` (function, line 94) `static int cq_resolve_text(char *v, size_t cap, const css_element *el, const css_sheet *sheet)`
  - `apply_var_source` (function, line 109) `static void apply_var_source(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
        ...`
  - `apply_rule` (function, line 137) `static void apply_rule(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
              ...`
  - `fold_font_relative` (function, line 185) `static void fold_font_relative(css_style *o, int *wi, int *ws, int *wo,
                         ...`
  - `css_resolve_el` (function, line 216) `css_style css_resolve_el(const css_sheet *sheet, const css_element *el,
                         ...`
  - `css_resolve_el_ex` (function, line 221) `css_style css_resolve_el_ex(const css_sheet *sheet, const css_element *el,
                      ...`
  - `pseudo_of` (function, line 228) `static int pseudo_of(int which)`
  - `css_resolve_pseudo` (function, line 237) `css_style css_resolve_pseudo(const css_sheet *sheet, const css_element *el, int which)`
  - `resolve_core` (function, line 248) `static css_style resolve_core(const css_sheet *sheet, const css_element *el,
                    ...`
  - `css_resolve` (function, line 547) `css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id,
                  ...`
  - `NULL` (function, line 571) `* Sheet can be NULL (inline style, no @keyframes). */
void css_resolve_anim_keyframes(css_style *...`
  - `css_font_face_count` (function, line 603) `size_t css_font_face_count(const css_sheet *sheet)`
  - `css_font_face_at` (function, line 607) `int css_font_face_at(const css_sheet *sheet, size_t i,
                     char *family, size_t ...`
  - `css_parse_inline` (function, line 617) `css_style css_parse_inline(const char *style, size_t len)`
  - `css_sheet_uses_containers` (function, line 621) `int css_sheet_uses_containers(const css_sheet *sheet)`
  - `css_sheet_uses_counters` (function, line 629) `int css_sheet_uses_counters(const css_sheet *sheet)`
  - `css_sheet_state_hit` (function, line 637) `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const css_element *el)`
  - `css_resolve_anim_keyframes` (function, line 14) `void css_resolve_anim_keyframes(css_style *s, const css_sheet *sheet);`
- Depends on: `src/css_internal.h`

## src/css_chain.c
- Doc: cch_node: One element's selector inputs (tag/id/classes) plus its css_element view, with *...
- Layer: utility
- Language: c
- Symbols:
  - `cch_node` (struct, line 29)
  - `cch_path` (struct, line 465)
  - `tag` (type_alias, line 29) `typedef struct cch_node { char tag[CCH_TAG_MAX];`
  - `cls_space` (function, line 45) `static int cls_space(char c)`
  - `release_node` (function, line 92) `static void release_node(cch_node *node)`
  - `release_nodes` (function, line 100) `static void release_nodes(cch_node *nodes, int n)`
  - `capture_attrs` (function, line 107) `static void capture_attrs(cch_node *node, lxb_dom_element_t *e)`
  - `shadow_top_encapsulated` (function, line 162) `static int shadow_top_encapsulated(const lxb_dom_node_t *n)`
  - `covers` (function, line 171) `static int covers(const lxb_dom_element_t *e, const void *el)`
  - `state_bits` (function, line 177) `static unsigned state_bits(const cch_state *s, const lxb_dom_element_t *e)`
  - `dynamic_bits` (function, line 187) `static unsigned dynamic_bits(lxb_dom_element_t *e)`
  - `fill_css_node` (function, line 194) `static void fill_css_node(lxb_dom_element_t *e, cch_node *node)`
  - `sibling_position` (function, line 257) `static void sibling_position(lxb_dom_node_t *n, int *nth, int *nsib)`
  - `same_name` (function, line 273) `static int same_name(lxb_dom_node_t *a, const lxb_char_t *name, size_t nl)`
  - `sibling_types` (function, line 283) `static void sibling_types(lxb_dom_node_t *subj, lxb_dom_node_t *const *sib, cch_node *sn, int ns)`
  - `sibling_type_position` (function, line 314) `static void sibling_type_position(lxb_dom_node_t *n, int *nth, int *nsib)`
  - `count_children` (function, line 342) `static int count_children(lxb_dom_node_t *n)`
  - `inputs` (function, line 356) `* identical inputs (single source of truth). */
static const css_element *build_chain(lxb_dom_ele...`
  - `cch_element_style_vars` (function, line 428) `css_style cch_element_style_vars(lxb_dom_element_t *el, const css_sheet *sheet,
                 ...`
  - `cch_path_new` (function, line 471) `cch_path *cch_path_new(void)`
  - `path_truncate` (function, line 475) `static void path_truncate(cch_path *pa, int keep)`
  - `cch_path_free` (function, line 482) `void cch_path_free(cch_path *pa)`
  - `cch_element_style_path` (function, line 489) `css_style cch_element_style_path(cch_path *pa, lxb_dom_element_t *el, const css_sheet *sheet,
   ...`
  - `cch_pseudo_style` (function, line 562) `css_style cch_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet, int which,
            ...`
  - `cch_element_style` (function, line 581) `css_style cch_element_style(lxb_dom_element_t *el, const css_sheet *sheet)`
  - `matches_in` (function, line 586) `static int matches_in(lxb_dom_element_t *el, const css_sel *sel, lxb_dom_element_t *scope)`
  - `cch_element_matches` (function, line 605) `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel)`
  - `cch_element_matches_any` (function, line 609) `int cch_element_matches_any(lxb_dom_element_t *el, const css_sel *sels, size_t n)`
  - `cch_element_matches_any_in` (function, line 613) `int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n,
            ...`
  - `cch_set_target` (function, line 627) `int cch_set_target(lxb_dom_node_t *doc_node, lxb_dom_element_t *el)`
  - `cch_state_of` (function, line 636) `cch_state *cch_state_of(lxb_dom_node_t *doc_node)`
  - `cch_state_matters` (function, line 645) `int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now)`
  - `CCH_TAG_MAX` (macro, line 16) `#define CCH_TAG_MAX`
  - `CCH_ID_MAX` (macro, line 17) `#define CCH_ID_MAX`
  - `CCH_CLASS_BUF` (macro, line 18) `#define CCH_CLASS_BUF`
  - `CCH_MAX_CLASSES` (macro, line 19) `#define CCH_MAX_CLASSES`
  - `CCH_CLASS_SPILL_MAX` (macro, line 22) `#define CCH_CLASS_SPILL_MAX`
  - `CCH_MAX_ATTRS` (macro, line 23) `#define CCH_MAX_ATTRS`
  - `CCH_ATTR_BUF` (macro, line 24) `#define CCH_ATTR_BUF`
  - `CCH_ATTR_SPILL_MAX` (macro, line 25) `#define CCH_ATTR_SPILL_MAX`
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

## src/css_computed.c
- Doc: put_lp: if (alpha_pct == 0) return putf(out, cap, "rgba(%d, %d, %d, 0)", r, g, b); if (alpha_pct...
- Layer: utility
- Language: c
- Symbols:
  - `ccm_prop` (struct, line 347)
  - `put` (function, line 9) `static size_t put(char *out, size_t cap, const char *s)`
  - `putf` (function, line 17) `static size_t putf(char *out, size_t cap, const char *fmt, ...)`
  - `put_rgb` (function, line 26) `static size_t put_rgb(char *out, size_t cap, int rgb, int alpha_pct)`
  - `put_len` (function, line 37) `static size_t put_len(char *out, size_t cap, int v, const char *unset_text)`
  - `put_lp` (function, line 43) `static size_t put_lp(char *out, size_t cap, int v, int pm, const char *unset_text)`
  - `put_enum` (function, line 50) `static size_t put_enum(char *out, size_t cap, int v, const char *const *names, size_t n,
        ...`
  - `ccm_ua_display` (function, line 57) `const char *ccm_ua_display(const char *tag)`
  - `f_display_own` (function, line 85) `static size_t f_display_own(const ccm_input *in, char *out, size_t cap)`
  - `f_display` (function, line 108) `static size_t f_display(const ccm_input *in, char *out, size_t cap)`
  - `f_position` (function, line 119) `static size_t f_position(const ccm_input *in, char *out, size_t cap)`
  - `f_visibility` (function, line 124) `static size_t f_visibility(const ccm_input *in, char *out, size_t cap)`
  - `f_float` (function, line 129) `static size_t f_float(const ccm_input *in, char *out, size_t cap)`
  - `f_clear` (function, line 134) `static size_t f_clear(const ccm_input *in, char *out, size_t cap)`
  - `f_overflow_x` (function, line 139) `static size_t f_overflow_x(const ccm_input *in, char *out, size_t cap)`
  - `f_overflow_y` (function, line 144) `static size_t f_overflow_y(const ccm_input *in, char *out, size_t cap)`
  - `f_text_align` (function, line 149) `static size_t f_text_align(const ccm_input *in, char *out, size_t cap)`
  - `f_box_sizing` (function, line 154) `static size_t f_box_sizing(const ccm_input *in, char *out, size_t cap)`
  - `f_flex_direction` (function, line 159) `static size_t f_flex_direction(const ccm_input *in, char *out, size_t cap)`
  - `f_flex_wrap` (function, line 164) `static size_t f_flex_wrap(const ccm_input *in, char *out, size_t cap)`
  - `f_justify` (function, line 169) `static size_t f_justify(const ccm_input *in, char *out, size_t cap)`
  - `f_align_items` (function, line 175) `static size_t f_align_items(const ccm_input *in, char *out, size_t cap)`
  - `f_cursor` (function, line 181) `static size_t f_cursor(const ccm_input *in, char *out, size_t cap)`
  - `f_white_space` (function, line 187) `static size_t f_white_space(const ccm_input *in, char *out, size_t cap)`
  - `f_text_transform` (function, line 192) `static size_t f_text_transform(const ccm_input *in, char *out, size_t cap)`
  - `f_font_style` (function, line 197) `static size_t f_font_style(const ccm_input *in, char *out, size_t cap)`
  - `f_font_weight` (function, line 201) `static size_t f_font_weight(const ccm_input *in, char *out, size_t cap)`
  - `f_font_family` (function, line 208) `static size_t f_font_family(const ccm_input *in, char *out, size_t cap)`
  - `f_font_size` (function, line 232) `static size_t f_font_size(const ccm_input *in, char *out, size_t cap)`
  - `f_line_height` (function, line 238) `static size_t f_line_height(const ccm_input *in, char *out, size_t cap)`
  - `f_color` (function, line 244) `static size_t f_color(const ccm_input *in, char *out, size_t cap)`
  - `f_background_color` (function, line 249) `static size_t f_background_color(const ccm_input *in, char *out, size_t cap)`
  - `f_opacity` (function, line 255) `static size_t f_opacity(const ccm_input *in, char *out, size_t cap)`
  - `f_z_index` (function, line 263) `static size_t f_z_index(const ccm_input *in, char *out, size_t cap)`
  - `f_border_style` (function, line 268) `static size_t f_border_style(int v, char *out, size_t cap)`
  - `NAME` (function, line 275) `static size_t NAME(const ccm_input *in, char *out, size_t cap)`
  - `put_size` (function, line 288) `static size_t put_size(char *out, size_t cap, int v, int pm)`
  - `f_width` (function, line 291) `static size_t f_width(const ccm_input *in, char *out, size_t cap)`
  - `f_height` (function, line 294) `static size_t f_height(const ccm_input *in, char *out, size_t cap)`
  - `NAME` (function, line 299) `static size_t NAME(const ccm_input *in, char *out, size_t cap)`
  - `f_gap` (function, line 309) `static size_t f_gap(const ccm_input *in, char *out, size_t cap)`
  - `f_border_top_style` (function, line 321) `static size_t f_border_top_style(const ccm_input *in, char *out, size_t cap)`
  - `f_border_right_style` (function, line 324) `static size_t f_border_right_style(const ccm_input *in, char *out, size_t cap)`
  - `f_border_bottom_style` (function, line 327) `static size_t f_border_bottom_style(const ccm_input *in, char *out, size_t cap)`
  - `f_border_left_style` (function, line 330) `static size_t f_border_left_style(const ccm_input *in, char *out, size_t cap)`
  - `f_flex_grow` (function, line 334) `static size_t f_flex_grow(const ccm_input *in, char *out, size_t cap)`
  - `f_flex_shrink` (function, line 337) `static size_t f_flex_shrink(const ccm_input *in, char *out, size_t cap)`
  - `f_flex_basis` (function, line 340) `static size_t f_flex_basis(const ccm_input *in, char *out, size_t cap)`
  - `ccm_get` (function, line 381) `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap)`
  - `ccm_property_count` (function, line 394) `size_t ccm_property_count(void)`
  - `ccm_property_name` (function, line 396) `const char *ccm_property_name(size_t i)`
  - `LEN_FIELD` (macro, line 274) `#define LEN_FIELD(NAME, FIELD, UNSET)`
  - `LP_FIELD` (macro, line 298) `#define LP_FIELD(NAME, FIELD, SLOT, UNSET)`
  - `CCM_NPROPS` (macro, line 379) `#define CCM_NPROPS`
- Depends on: `include/css_computed.h`

## src/css_counter.c
- Doc: valid_name: A <custom-ident> usable as a counter name: identifier syntax, not a CSS-wide *...
- Layer: utility
- Language: c
- Symbols:
  - `cnt_state` (struct, line 361)
  - `sink` (struct, line 190)
  - `cnt_inst` (struct, line 359)
  - `cnt_hash` (function, line 18) `unsigned cnt_hash(const char *name, size_t len)`
  - `is_ws` (function, line 27) `static int is_ws(char c)`
  - `is_ident_start` (function, line 29) `static int is_ident_start(unsigned char c)`
  - `is_ident_char` (function, line 32) `static int is_ident_char(unsigned char c)`
  - `ci_eq` (function, line 34) `static int ci_eq(const char *a, const char *b)`
  - `valid_name` (function, line 45) `static int valid_name(const char *s, size_t n)`
  - `cnt_parse_decls` (function, line 59) `int cnt_parse_decls(const char *val, int dflt, cnt_decl out[CNT_MAX_DECL])`
  - `put` (function, line 102) `static size_t put(char *out, size_t cap, size_t o, const char *s)`
  - `utf8_put` (function, line 107) `static void utf8_put(char *buf, unsigned cp)`
  - `cnt_format` (function, line 120) `size_t cnt_format(int style, long value, char *out, size_t cap)`
  - `style_of` (function, line 174) `static int style_of(const char *name)`
  - `sk_char` (function, line 192) `static void sk_char(sink *k, char c)`
  - `sk_str` (function, line 196) `static void sk_str(sink *k, const char *s)`
  - `read_string` (function, line 201) `static const char *read_string(const char *p, char *dst, size_t cap)`
  - `split_args` (function, line 238) `static int split_args(const char *a, const char *b, char (*f)[CNT_STR_MAX], int max)`
  - `cnt_is_marker` (function, line 272) `int cnt_is_marker(const char *s)`
  - `has_counter_fn` (function, line 276) `static int has_counter_fn(const char *v)`
  - `cnt_parse_content` (function, line 286) `int cnt_parse_content(const char *val, char *out, size_t cap)`
  - `cnt_state_new` (function, line 366) `cnt_state *cnt_state_new(void)`
  - `cnt_state_free` (function, line 367) `void cnt_state_free(cnt_state *s)`
  - `top_of` (function, line 369) `static cnt_inst *top_of(cnt_state *s, unsigned name)`
  - `clampv` (function, line 375) `static int clampv(long v)`
  - `cnt_reset` (function, line 379) `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n)`
  - `cnt_increment` (function, line 392) `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n)`
  - `cnt_set` (function, line 407) `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n)`
  - `cnt_leave` (function, line 421) `void cnt_leave(cnt_state *s, int depth)`
  - `cnt_resolve` (function, line 426) `size_t cnt_resolve(const cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx,
         ...`
  - `CNT_SEQ_MARK` (macro, line 12) `#define CNT_SEQ_MARK`
  - `CNT_ITEM_END` (macro, line 13) `#define CNT_ITEM_END`
  - `CNT_FIELD_SEP` (macro, line 14) `#define CNT_FIELD_SEP`
  - `CNT_VALUE_LIMIT` (macro, line 15) `#define CNT_VALUE_LIMIT`
  - `CNT_STR_MAX` (macro, line 16) `#define CNT_STR_MAX`
- Depends on: `include/css_counter.h`

## src/css_dispatch.c
- Doc: is_inert_prop: Properties that are valid CSS but change nothing in a static, non-interactive...
- Layer: utility
- Language: c
- Symbols:
  - `multiplying` (function, line 14) `* instead of the two multiplying (no page measured needs both on one element).
 * A third (z) com...`
  - `is_inert_prop` (function, line 67) `static int is_inert_prop(const char *prop)`
  - `emit_scroll_side` (function, line 92) `static int emit_scroll_side(css_decl *dst, int cap, int slot, const char *v, int padding)`
  - `written` (function, line 100) `* sides must parse or nothing is written (a shorthand is atomic). */
static int expand_scroll_box...`
  - `interpret_prop_dispatch` (function, line 134) `static int interpret_prop_dispatch(const char *prop, const char *val, css_decl *dst, int cap,
   ...`
  - `wide_claim` (function, line 951) `static int wide_claim(const char *prop, css_decl *dst, int cap,
                      char (*urlt...`
  - `settle_wide_font` (function, line 990) `static void settle_wide_font(const char *val, css_decl *d, int n)`
  - `interpret_prop_value` (function, line 1010) `static int interpret_prop_value(const char *prop, const char *val, css_decl *dst, int cap,
      ...`
  - `drop_copy_text` (function, line 1039) `static void drop_copy_text(char *dst, size_t cap, const char *src)`
  - `drop_record` (function, line 1058) `void drop_record(css_drop_log *log, const char *prop, const char *val, int cause)`
  - `raw_add` (function, line 1084) `int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl)`
  - `interpret_prop` (function, line 1104) `int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap,
                   ...`
  - `slots` (function, line 324) `* expand to several slots (border / box-shadow / outline / flex). */ if (strcmp(prop, "top") == 0) return...`
  - `sentinel` (function, line 464) `* cascade carries as the currentColor sentinel (in `color` the two are the * same thing);`
  - `here` (function, line 683) `* servers have no form here (fail closed). */ int o = csel_ci_eq(val, "none") ? CSS_SVG_PAINT_NONE : interp_color(val);`
- Depends on: `src/css_internal.h`


Next: [KB_src_p3.md](KB_src_p3.md)
