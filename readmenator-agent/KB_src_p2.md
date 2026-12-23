# Subsystem: src (page 2 of 19)
Previous: [KB_src.md](KB_src.md)

## src/chrome_layout.c
- Doc: chrome_layout -- browser chrome geometry + identity badge. spec/chrome_layout.md
- Layer: presentation
- Language: c
- Symbols:
  - `rect` (function, line 17) `static chl_rect rect(double x, double y, double w, double h)`
  - `chl_rect_has` (function, line 26) `int chl_rect_has(chl_rect r, double x, double y)`
  - `place_star` (function, line 31) `static void place_star(chl_layout *l)`
  - `chl_compute` (function, line 38) `chl_status chl_compute(double width, int csd, int tab_count, int active, chl_layout *out)`
  - `chl_set_actions` (function, line 121) `void chl_set_actions(chl_layout *l, int n)`
  - `chl_set_offer` (function, line 138) `void chl_set_offer(chl_layout *l, int on)`
  - `chl_tab_rect` (function, line 145) `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r)`
  - `chl_tab_close_rect` (function, line 155) `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r)`
  - `chl_hit` (function, line 165) `chl_part chl_hit(const chl_layout *l, double x, double y, int *tab)`
  - `chl_tab_drop_index` (function, line 205) `int chl_tab_drop_index(const chl_layout *l, double x)`
  - `chl_move_index` (function, line 215) `int chl_move_index(int i, int from, int to)`
  - `chl_tab_for_digit` (function, line 222) `int chl_tab_for_digit(int digit, int tab_count)`
  - `lower` (function, line 230) `static int lower(int c)`
  - `has_prefix_ci` (function, line 233) `static int has_prefix_ci(const char *s, const char *prefix)`
  - `host_ends_with` (function, line 240) `static int host_ends_with(const char *h, size_t n, const char *suffix)`
  - `url_host` (function, line 250) `static size_t url_host(const char *rest, const char **out)`
  - `chl_identity_of` (function, line 268) `chl_identity chl_identity_of(const char *url, int transport_known, int downgrade,
               ...`
  - `chl_identity_label` (function, line 292) `const char *chl_identity_label(chl_identity id)`
  - `chl_findbar_compute` (function, line 309) `chl_status chl_findbar_compute(double width, double height, chl_findbar *out)`
  - `chl_findbar_hit` (function, line 345) `chl_find_part chl_findbar_hit(const chl_findbar *f, double x, double y)`
  - `chl_tab_fallback_title` (function, line 357) `void chl_tab_fallback_title(const char *url, char *out, size_t cap)`
  - `CHL_TAB_CLOSE_INSET` (macro, line 9) `#define CHL_TAB_CLOSE_INSET`
  - `CHL_URL_GAP` (macro, line 11) `#define CHL_URL_GAP`
  - `CHL_ID_INSET` (macro, line 13) `#define CHL_ID_INSET`
  - `CHL_WIDTH_MAX` (macro, line 15) `#define CHL_WIDTH_MAX`
- Depends on: `include/chrome_layout.h`

## src/compositor.c
- Doc: eff_z: Not a stacking context: a positioned box with z:auto still paints in the *...
- Layer: utility
- Language: c
- Symbols:
  - `cx_forms_stacking_context` (function, line 19) `int cx_forms_stacking_context(const cx_style *s)`
  - `cx_box_layer` (function, line 37) `cx_layer cx_box_layer(const cx_style *s)`
  - `eff_z` (function, line 53) `static int eff_z(const cx_item *it)`
  - `cx_item_compare` (function, line 57) `int cx_item_compare(const cx_item *a, const cx_item *b)`
  - `insertion` (function, line 72) `* falls back to insertion (correct, only slower). */
#define CX_RUN 16u
#define CX_BUF 1024u

sta...`
  - `cx_sort` (function, line 88) `void cx_sort(cx_item *items, size_t n)`
  - `cx_ink_reach` (function, line 106) `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset)`
  - `cx_span_visible` (function, line 123) `int cx_span_visible(double top, double h, double reach, double view_top, double view_h)`
  - `CX_RUN` (macro, line 73) `#define CX_RUN`
  - `CX_BUF` (macro, line 74) `#define CX_BUF`
- Depends on: `include/compositor.h`, `include/css.h`

## src/cookie.c
- Doc: domain_match: while (s.n > 0 && (s.p[0] == ' ' || s.p[0] == '\t')) { ++s.p; --s.n; } while (s.n...
- Layer: utility
- Language: c
- Symbols:
  - `lower` (function, line 10) `static char lower(char c)`
  - `ieq` (function, line 12) `static int ieq(ck_str a, const char *b, size_t n)`
  - `starts` (function, line 19) `static int starts(ck_str a, const char *lit, size_t n)`
  - `seq` (function, line 21) `static int seq(ck_str a, ck_str b)`
  - `trim` (function, line 23) `static ck_str trim(ck_str s)`
  - `clean` (function, line 29) `static int clean(ck_str s)`
  - `domain_match` (function, line 38) `static int domain_match(const char *host, ck_str domain)`
  - `is_ip` (function, line 44) `static int is_ip(const char *host)`
  - `public_suffix` (function, line 50) `static int public_suffix(ck_str d)`
  - `default_path` (function, line 58) `static ck_str default_path(const char *path)`
  - `ck_make` (function, line 67) `int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int htt...`
  - `ck_from_script` (function, line 92) `int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie ...`
  - `ck_parse_line` (function, line 140) `int ck_parse_line(const char *line, ck_cookie *out)`
  - `ck_line` (function, line 171) `size_t ck_line(const ck_cookie *c, char *out, size_t cap)`
  - `ck_applies` (function, line 183) `int ck_applies(const ck_cookie *c, const char *host, const char *path)`
  - `ck_expired` (function, line 193) `int ck_expired(const ck_cookie *c, long long now)`
  - `ck_same` (function, line 195) `int ck_same(const ck_cookie *a, const ck_cookie *b)`
  - `ck_shadowed` (function, line 199) `int ck_shadowed(const ck_cookie *c, const ck_cookie *old)`
  - `delimiter` (function, line 203) `static int delimiter(char c)`
  - `digits` (function, line 209) `static int digits(ck_str t, size_t lo, size_t hi, size_t *used)`
  - `hms` (function, line 218) `static int hms(ck_str t, int *h, int *m, int *s)`
  - `days_from_civil` (function, line 235) `static long long days_from_civil(long long y, int m, int d)`
  - `ck_date` (function, line 242) `long long ck_date(const char *s, size_t n)`
  - `ck_document` (function, line 270) `char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long lo...`
  - `IS` (macro, line 17) `#define IS(a, lit)`
- Depends on: `include/cookie.h`, `include/request_policy.h`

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
  - `interp_color_scheme` (function, line 666) `int interp_color_scheme(const char *v)`
  - `interp_accent_color` (function, line 679) `int interp_accent_color(const char *v)`
  - `interp_print_color_adjust` (function, line 684) `int interp_print_color_adjust(const char *v)`
  - `interp_forced_color_adjust` (function, line 690) `int interp_forced_color_adjust(const char *v)`
  - `interp_mix_blend_mode` (function, line 697) `int interp_mix_blend_mode(const char *v)`
  - `interp_object_pos` (function, line 720) `int interp_object_pos(const char *v)`
  - `interp_object_fit` (function, line 762) `int interp_object_fit(const char *v)`
  - `interp_list_style_pos` (function, line 771) `int interp_list_style_pos(const char *v)`
  - `interp_font_kerning` (function, line 777) `int interp_font_kerning(const char *v)`
  - `interp_text_rendering` (function, line 784) `int interp_text_rendering(const char *v)`
  - `interp_font_stretch` (function, line 792) `int interp_font_stretch(const char *v)`
  - `interp_resize` (function, line 805) `int interp_resize(const char *v)`
  - `interp_scroll_behavior` (function, line 813) `int interp_scroll_behavior(const char *v)`
  - `interp_overscroll_behavior` (function, line 835) `int interp_overscroll_behavior(const char *v)`
  - `interp_backface_visibility` (function, line 842) `int interp_backface_visibility(const char *v)`
  - `interp_border_style` (function, line 865) `int interp_border_style(const char *v)`
  - `sheet_viewport` (function, line 1014) `void sheet_viewport(const css_sheet *sheet, double *w, double *h)`
  - `interpret_decls` (function, line 1025) `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap,
                      ...`
  - `sheet_pools_reserve` (function, line 1083) `static void sheet_pools_reserve(css_sheet *sh)`
  - `push_sel` (function, line 1089) `static int push_sel(css_sheet *sh, css_sel *sel)`
  - `push_selectors` (function, line 1112) `static void push_selectors(css_sheet *sh, const char *s, size_t ss, size_t se)`
  - `add_rule` (function, line 1135) `static void add_rule(css_sheet *sh, const char *s, size_t ss, size_t se,
                     siz...`
  - `add_rule_block` (function, line 1145) `static int add_rule_block(css_sheet *sh, const char *s, size_t ds, size_t de, css_drop_log *log)`
  - `skip_at_rule` (function, line 1231) `static size_t skip_at_rule(const char *s, size_t i, size_t n)`
  - `block_end` (function, line 1247) `static size_t block_end(const char *s, size_t open, size_t n)`
  - `at_is_media` (function, line 1269) `static int at_is_media(const char *s, size_t i, size_t n)`
  - `at_keyword` (function, line 1280) `static int at_keyword(const char *s, size_t i, size_t n, const char *kw)`
  - `supports_decl_ok` (function, line 1310) `static int supports_decl_ok(void *ctx, const char *prop, const char *val)`
  - `supports_selector_ok` (function, line 1323) `static int supports_selector_ok(void *ctx, const char *sel)`
  - `supports_matches` (function, line 1332) `static int supports_matches(const char *s, size_t a, size_t b)`
  - `cq_register` (function, line 1385) `static int cq_register(css_sheet *sh, const char *text, size_t len, int max_w)`
  - `cq_holds` (function, line 1407) `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope)`
  - `layer_register` (function, line 1421) `static int layer_register(css_sheet *sh, const char *s, size_t a, size_t b,
                     ...`
  - `collect_custom_props_scoped` (function, line 1460) `void collect_custom_props_scoped(const char *s, size_t start, size_t end,
                       ...`
  - `parse_block` (function, line 1542) `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,
                        ...`
  - `csel_substr` (function, line 1320) `return known && csel_substr(val, "var(", 1);`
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
  - `calc_val` (struct, line 839)
  - `calc_parser` (struct, line 842)
  - `px` (type_alias, line 839) `typedef struct calc_val { double px;`
  - `cb_parse_num` (function, line 14) `static int cb_parse_num(const char *s, double *out, const char **endp)`
  - `cb_wide_keyword` (function, line 19) `static int cb_wide_keyword(const char *v)`
  - `cb_copy_trim` (function, line 26) `static size_t cb_copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)`
  - `cb_length_px` (function, line 50) `int cb_length_px(const char *v, double *px)`
  - `cb_interp_align` (function, line 55) `int cb_interp_align(const char *v)`
  - `font_units` (function, line 73) `static int font_units(double ratio)`
  - `cb_interp_fontsize_ex` (function, line 77) `int cb_interp_fontsize_ex(const char *v, int *abs_out)`
  - `cb_interp_lineheight` (function, line 150) `int cb_interp_lineheight(const char *v)`
  - `cb_lineheight_is_length` (function, line 199) `int cb_lineheight_is_length(const char *v, int line)`
  - `cb_interp_weight` (function, line 208) `int cb_interp_weight(const char *v)`
  - `cb_interp_style` (function, line 218) `int cb_interp_style(const char *v)`
  - `cb_interp_textdeco` (function, line 228) `int cb_interp_textdeco(const char *v)`
  - `cb_interp_display` (function, line 248) `int cb_interp_display(const char *v)`
  - `cb_interp_gap` (function, line 332) `int cb_interp_gap(const char *v)`
  - `cb_interp_justify` (function, line 339) `int cb_interp_justify(const char *v)`
  - `cb_starts_with_ci` (function, line 371) `static int cb_starts_with_ci(const char *s, const char *pre)`
  - `count_tracks` (function, line 377) `static int count_tracks(const char *s, size_t n)`
  - `track_minmax_min` (function, line 385) `static int track_minmax_min(const char *tok)`
  - `col_size_of` (function, line 418) `static int col_size_of(const char *tok)`
  - `track_size_of` (function, line 448) `static int track_size_of(const char *tok)`
  - `count_one_repeat` (function, line 478) `static int count_one_repeat(const char *s, size_t tokstart, size_t toklen,
                      ...`
  - `walk_tracks` (function, line 525) `static int walk_tracks(const char *s, size_t n, int *sizes, int *mins, int szcap, int *pos)`
  - `cb_expand_grid_auto_cols` (function, line 580) `int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap)`
  - `track_min_of` (function, line 607) `static int track_min_of(const char *tok)`
  - `expand_auto_fill` (function, line 645) `static int expand_auto_fill(const char *val, css_decl *dst, int cap)`
  - `cb_expand_grid_template_cols` (function, line 723) `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap)`
  - `cb_expand_grid_template_rows` (function, line 749) `int cb_expand_grid_template_rows(const char *val, css_decl *dst, int cap)`
  - `calc_skip_ws` (function, line 844) `static void calc_skip_ws(calc_parser *p)`
  - `calc_match_fn` (function, line 851) `static int calc_match_fn(calc_parser *p, const char *name)`
  - `calc_piecewise` (function, line 878) `static double calc_piecewise(const calc_val *args, int nargs, int want_pct)`
  - `calc_winner` (function, line 889) `static int calc_winner(const calc_val *args, int nargs, int kind, double basis)`
  - `calc_mathfn` (function, line 907) `static int calc_mathfn(calc_parser *p, calc_val *out, int depth, int kind)`
  - `calc_term` (function, line 1031) `static int calc_term(calc_parser *p, calc_val *out, int depth)`
  - `calc_expr` (function, line 1058) `static int calc_expr(calc_parser *p, calc_val *out, int depth)`
  - `calc_eval_full` (function, line 1080) `static int calc_eval_full(const char *v, size_t vlen, double *out_px, double *out_em,
           ...`
  - `calc_eval_em` (function, line 1094) `static int calc_eval_em(const char *v, size_t vlen, double *out_em)`
  - `calc_unwrap` (function, line 1102) `static int calc_unwrap(const char *s, size_t *inner_start, size_t *inner_len)`
  - `calc_fn_kind` (function, line 1154) `static int calc_fn_kind(calc_parser *p)`
  - `lp3_of` (function, line 1161) `static cb_lp3 lp3_of(const calc_val *c)`
  - `cb_math_bounds` (function, line 1169) `int cb_math_bounds(const char *v, cb_lp3 *mid, cb_lp3 *lo, cb_lp3 *hi)`
  - `pick_basis` (function, line 1207) `static double pick_basis(const char *prop, double vw, double vh)`
  - `cb_math_pick` (function, line 1223) `int cb_math_pick(const char *prop, const char *v, double vw, double vh, char *out, size_t cap)`
  - `cb_math_length_px` (function, line 1262) `int cb_math_length_px(const char *v, double *px)`
  - `cb_interp_len_px` (function, line 1271) `int cb_interp_len_px(const char *v, double *px)`
  - `cb_interp_len` (function, line 1278) `int cb_interp_len(const char *v, int allow_auto, int *out)`
  - `pct_slot_of` (function, line 1307) `static int pct_slot_of(int slot)`
  - `cb_value_em_milli` (function, line 1357) `int cb_value_em_milli(const char *v)`
  - `cb_clip_inset` (function, line 1392) `int cb_clip_inset(const char *val, int px[4], int pm[4])`
  - `cb_interp_lp` (function, line 1426) `int cb_interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, ...`
  - `cb_emit_len` (function, line 1530) `int cb_emit_len(css_decl *dst, int cap, int slot, const char *val,
                    int allow_...`
  - `interp_len` (function, line 1631) `* this file that might hand a token to interp_len (transitively: margin/padding/
 * inset, flex-b...`
  - `cb_expand_box2` (function, line 1704) `int cb_expand_box2(const char *val, int slot_start, int slot_end,
                       int allo...`
  - `RELATIVE` (function, line 64) `* or RELATIVE (of the inherited size). Absolute: px/pt/rem/viewport units and the * absolute keywords. Relative: em...`
  - `repeat` (function, line 360) `* repeat(<positive-integer>, <track-list>) into (count * tracks-in-pattern). * repeat(auto-fill|...) /...`
  - `resolve` (function, line 416) `* only columns resolve (spec/grid_tracks.md). */ static int track_size_of(const char *tok);`
  - `accepts` (function, line 809) `* itself accepts (no %: this engine has no containing block to resolve it * against, so calc() cannot reach further...`
  - `term` (function, line 1433) `* the same expression and failed closed on the percentage term (its property * may not accept one);`
  - `CSS_CALC_MAX_DEPTH` (macro, line 817) `#define CSS_CALC_MAX_DEPTH`
  - `CSS_MATHFN_MAX_ARGS` (macro, line 821) `#define CSS_MATHFN_MAX_ARGS`
  - `AUTO_REJECT` (macro, line 1499) `#define AUTO_REJECT`
  - `AUTO_VALUE` (macro, line 1500) `#define AUTO_VALUE`
  - `AUTO_RESET` (macro, line 1501) `#define AUTO_RESET`
  - `AUTO_RESET_NONE` (macro, line 1505) `#define AUTO_RESET_NONE`
- Depends on: `include/css.h`, `include/css_box.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_select.h`, `include/css_values.h`

## src/css_cascade.c
- Doc: cq_container_box: The element's nearest query container's content box for container query units...
- Layer: utility
- Language: c
- Symbols:
  - `cand_cmp` (function, line 17) `static int cand_cmp(const void *pa, const void *pb)`
  - `cq_container_box` (function, line 81) `static void cq_container_box(const css_element *el, double *w, double *h)`
  - `cq_resolve_text` (function, line 94) `static int cq_resolve_text(char *v, size_t cap, const css_element *el, const css_sheet *sheet)`
  - `apply_var_source` (function, line 107) `static void apply_var_source(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
        ...`
  - `apply_rule` (function, line 146) `static void apply_rule(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
              ...`
  - `fold_font_relative` (function, line 194) `static void fold_font_relative(css_style *o, int *wi, int *ws, int *wo,
                         ...`
  - `lp_at` (function, line 241) `static double lp_at(int px, int pm, double basis)`
  - `meet_bound` (function, line 248) `static void meet_bound(int *px, int *pm, const int bound[2], int is_max, double basis)`
  - `fold_size_bounds` (function, line 257) `static void fold_size_bounds(css_style *o, const int *wi, const int *ws, const int *wo,
         ...`
  - `css_resolve_el` (function, line 277) `css_style css_resolve_el(const css_sheet *sheet, const css_element *el,
                         ...`
  - `css_resolve_el_ex` (function, line 282) `css_style css_resolve_el_ex(const css_sheet *sheet, const css_element *el,
                      ...`
  - `pseudo_of` (function, line 289) `static int pseudo_of(int which)`
  - `css_resolve_pseudo` (function, line 298) `css_style css_resolve_pseudo(const css_sheet *sheet, const css_element *el, int which)`
  - `resolve_core` (function, line 309) `static css_style resolve_core(const css_sheet *sheet, const css_element *el,
                    ...`
  - `css_resolve` (function, line 620) `css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id,
                  ...`
  - `NULL` (function, line 644) `* Sheet can be NULL (inline style, no @keyframes). */
void css_resolve_anim_keyframes(css_style *...`
  - `css_font_face_count` (function, line 676) `size_t css_font_face_count(const css_sheet *sheet)`
  - `css_font_face_at` (function, line 680) `int css_font_face_at(const css_sheet *sheet, size_t i,
                     char *family, size_t ...`
  - `css_parse_inline` (function, line 690) `css_style css_parse_inline(const char *style, size_t len)`
  - `css_sheet_uses_containers` (function, line 694) `int css_sheet_uses_containers(const css_sheet *sheet)`
  - `css_sheet_uses_counters` (function, line 702) `int css_sheet_uses_counters(const css_sheet *sheet)`
  - `css_sheet_state_hit` (function, line 712) `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const css_element *el)`
  - `css_custom_value` (function, line 718) `int css_custom_value(const css_sheet *sheet, const cvr_chain *vars, const char *name, char *out, ...`
  - `css_resolve_anim_keyframes` (function, line 14) `void css_resolve_anim_keyframes(css_style *s, const css_sheet *sheet);`
- Depends on: `src/css_internal.h`

## src/css_chain.c
- Doc: cch_node: One element's selector inputs (tag/id/classes) plus its css_element view, with *...
- Layer: utility
- Language: c
- Symbols:
  - `cch_node` (struct, line 31)
  - `cch_path` (struct, line 441)
  - `tag` (type_alias, line 31) `typedef struct cch_node { char tag[CCH_TAG_MAX];`
  - `cls_space` (function, line 53) `static int cls_space(char c)`
  - `release_node` (function, line 100) `static void release_node(cch_node *node)`
  - `release_nodes` (function, line 114) `static void release_nodes(cch_node *nodes, int n)`
  - `capture_attrs` (function, line 121) `static void capture_attrs(cch_node *node, lxb_dom_element_t *e)`
  - `shadow_top_encapsulated` (function, line 176) `static int shadow_top_encapsulated(const lxb_dom_node_t *n)`
  - `fill_css_node` (function, line 186) `static void fill_css_node(lxb_dom_element_t *e, cch_node *node)`
  - `sibling_position` (function, line 254) `static void sibling_position(lxb_dom_node_t *n, int *nth, int *nsib)`
  - `sibling_type_position` (function, line 272) `static void sibling_type_position(lxb_dom_node_t *n, int *nth, int *nsib)`
  - `count_children` (function, line 300) `static int count_children(lxb_dom_node_t *n)`
  - `fill_structure` (function, line 308) `static void fill_structure(lxb_dom_node_t *n, css_element *e)`
  - `load_prev` (function, line 317) `static const css_element *load_prev(const css_element *e)`
  - `demand` (function, line 351) `* siblings of any of them load on demand (load_prev). Returns the subject css_element (&chain[0]....`
  - `cch_element_style_vars` (function, line 400) `css_style cch_element_style_vars(lxb_dom_element_t *el, const css_sheet *sheet,
                 ...`
  - `element_style_ls` (function, line 407) `static css_style element_style_ls(lxb_dom_element_t *el, const css_sheet *sheet,
                ...`
  - `cch_path_on_style` (function, line 449) `void cch_path_on_style(cch_path *p, cch_style_fn fn, void *ctx)`
  - `cch_path_new` (function, line 455) `cch_path *cch_path_new(void)`
  - `path_truncate` (function, line 459) `static void path_truncate(cch_path *pa, int keep)`
  - `cch_path_free` (function, line 466) `void cch_path_free(cch_path *pa)`
  - `cch_element_style_path` (function, line 473) `css_style cch_element_style_path(cch_path *pa, lxb_dom_element_t *el, const css_sheet *sheet,
   ...`
  - `cch_pseudo_style` (function, line 529) `css_style cch_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet, int which,
            ...`
  - `cch_element_style` (function, line 545) `css_style cch_element_style(lxb_dom_element_t *el, const css_sheet *sheet)`
  - `matches_in` (function, line 550) `static int matches_in(lxb_dom_element_t *el, const css_sel *sel, lxb_dom_element_t *scope)`
  - `cch_element_matches` (function, line 565) `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel)`
  - `cch_element_matches_any` (function, line 569) `int cch_element_matches_any(lxb_dom_element_t *el, const css_sel *sels, size_t n)`
  - `cch_element_matches_any_in` (function, line 573) `int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n,
            ...`
  - `cch_set_target` (function, line 587) `int cch_set_target(lxb_dom_node_t *doc_node, lxb_dom_element_t *el)`
  - `cch_state_of` (function, line 596) `cch_state *cch_state_of(lxb_dom_node_t *doc_node)`
  - `cch_state_matters` (function, line 605) `int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now)`
  - `chain` (function, line 349) `* the ancestor chain (for descendant/child combinators), nth/nsib on every node * (so a zebra `tr:nth-child(even)...`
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


Next: [KB_src_p3.md](KB_src_p3.md)
