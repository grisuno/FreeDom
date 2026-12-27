# Subsystem: src (page 4 of 22)
Previous: [KB_src_p3.md](KB_src_p3.md)

## src/css_computed.c
- Doc: put_lp: if (alpha_pct == 0) return putf(out, cap, "rgba(%d, %d, %d, 0)", r, g, b); if (alpha_pct...
- Layer: utility
- Language: c
- Symbols:
  - `ccm_prop` (struct, line 351)
  - `put` (function, line 9) `static size_t put(char *out, size_t cap, const char *s)`
  - `putf` (function, line 17) `static size_t putf(char *out, size_t cap, const char *fmt, ...)`
  - `put_rgb` (function, line 26) `static size_t put_rgb(char *out, size_t cap, int rgb, int alpha_pct)`
  - `put_len` (function, line 37) `static size_t put_len(char *out, size_t cap, int v, const char *unset_text)`
  - `put_lp` (function, line 43) `static size_t put_lp(char *out, size_t cap, int v, int pm, const char *unset_text)`
  - `put_enum` (function, line 50) `static size_t put_enum(char *out, size_t cap, int v, const char *const *names, size_t n,
        ...`
  - `ccm_ua_display` (function, line 57) `const char *ccm_ua_display(const char *tag)`
  - `f_display_own` (function, line 85) `static size_t f_display_own(const ccm_input *in, char *out, size_t cap)`
  - `f_display` (function, line 110) `static size_t f_display(const ccm_input *in, char *out, size_t cap)`
  - `f_position` (function, line 121) `static size_t f_position(const ccm_input *in, char *out, size_t cap)`
  - `f_visibility` (function, line 126) `static size_t f_visibility(const ccm_input *in, char *out, size_t cap)`
  - `f_float` (function, line 131) `static size_t f_float(const ccm_input *in, char *out, size_t cap)`
  - `f_clear` (function, line 136) `static size_t f_clear(const ccm_input *in, char *out, size_t cap)`
  - `f_overflow_x` (function, line 141) `static size_t f_overflow_x(const ccm_input *in, char *out, size_t cap)`
  - `f_overflow_y` (function, line 146) `static size_t f_overflow_y(const ccm_input *in, char *out, size_t cap)`
  - `f_text_align` (function, line 151) `static size_t f_text_align(const ccm_input *in, char *out, size_t cap)`
  - `f_box_sizing` (function, line 156) `static size_t f_box_sizing(const ccm_input *in, char *out, size_t cap)`
  - `f_flex_direction` (function, line 161) `static size_t f_flex_direction(const ccm_input *in, char *out, size_t cap)`
  - `f_flex_wrap` (function, line 166) `static size_t f_flex_wrap(const ccm_input *in, char *out, size_t cap)`
  - `f_justify` (function, line 171) `static size_t f_justify(const ccm_input *in, char *out, size_t cap)`
  - `f_align_items` (function, line 177) `static size_t f_align_items(const ccm_input *in, char *out, size_t cap)`
  - `f_cursor` (function, line 183) `static size_t f_cursor(const ccm_input *in, char *out, size_t cap)`
  - `f_white_space` (function, line 189) `static size_t f_white_space(const ccm_input *in, char *out, size_t cap)`
  - `f_text_transform` (function, line 194) `static size_t f_text_transform(const ccm_input *in, char *out, size_t cap)`
  - `f_font_style` (function, line 199) `static size_t f_font_style(const ccm_input *in, char *out, size_t cap)`
  - `f_font_weight` (function, line 203) `static size_t f_font_weight(const ccm_input *in, char *out, size_t cap)`
  - `f_font_family` (function, line 210) `static size_t f_font_family(const ccm_input *in, char *out, size_t cap)`
  - `f_font_size` (function, line 234) `static size_t f_font_size(const ccm_input *in, char *out, size_t cap)`
  - `f_line_height` (function, line 240) `static size_t f_line_height(const ccm_input *in, char *out, size_t cap)`
  - `f_color` (function, line 246) `static size_t f_color(const ccm_input *in, char *out, size_t cap)`
  - `f_background_color` (function, line 251) `static size_t f_background_color(const ccm_input *in, char *out, size_t cap)`
  - `f_opacity` (function, line 259) `static size_t f_opacity(const ccm_input *in, char *out, size_t cap)`
  - `f_z_index` (function, line 267) `static size_t f_z_index(const ccm_input *in, char *out, size_t cap)`
  - `f_border_style` (function, line 272) `static size_t f_border_style(int v, char *out, size_t cap)`
  - `NAME` (function, line 279) `static size_t NAME(const ccm_input *in, char *out, size_t cap)`
  - `put_size` (function, line 292) `static size_t put_size(char *out, size_t cap, int v, int pm)`
  - `f_width` (function, line 295) `static size_t f_width(const ccm_input *in, char *out, size_t cap)`
  - `f_height` (function, line 298) `static size_t f_height(const ccm_input *in, char *out, size_t cap)`
  - `NAME` (function, line 303) `static size_t NAME(const ccm_input *in, char *out, size_t cap)`
  - `f_gap` (function, line 313) `static size_t f_gap(const ccm_input *in, char *out, size_t cap)`
  - `f_border_top_style` (function, line 325) `static size_t f_border_top_style(const ccm_input *in, char *out, size_t cap)`
  - `f_border_right_style` (function, line 328) `static size_t f_border_right_style(const ccm_input *in, char *out, size_t cap)`
  - `f_border_bottom_style` (function, line 331) `static size_t f_border_bottom_style(const ccm_input *in, char *out, size_t cap)`
  - `f_border_left_style` (function, line 334) `static size_t f_border_left_style(const ccm_input *in, char *out, size_t cap)`
  - `f_flex_grow` (function, line 338) `static size_t f_flex_grow(const ccm_input *in, char *out, size_t cap)`
  - `f_flex_shrink` (function, line 341) `static size_t f_flex_shrink(const ccm_input *in, char *out, size_t cap)`
  - `f_flex_basis` (function, line 344) `static size_t f_flex_basis(const ccm_input *in, char *out, size_t cap)`
  - `ccm_get` (function, line 385) `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap)`
  - `ccm_property_count` (function, line 400) `size_t ccm_property_count(void)`
  - `ccm_property_name` (function, line 402) `const char *ccm_property_name(size_t i)`
  - `LEN_FIELD` (macro, line 278) `#define LEN_FIELD(NAME, FIELD, UNSET)`
  - `LP_FIELD` (macro, line 302) `#define LP_FIELD(NAME, FIELD, SLOT, UNSET)`
  - `CCM_NPROPS` (macro, line 383) `#define CCM_NPROPS`
- Depends on: `include/css_computed.h`

## src/css_computed_more.c
- Doc: wr: back to run its effects (transform, transitions, shadows, backgrounds).
- Layer: utility
- Language: c
- Symbols:
  - `wr` (struct, line 17)
  - `kw` (struct, line 44)
  - `__attribute__` (function, line 19) `__attribute__((format(printf, 2, 3)))
static void add(wr *w, const char *fmt, ...)`
  - `neg` (function, line 30) `static int neg(int v)`
  - `colour` (function, line 33) `static void colour(wr *w, int c)`
  - `text_colour` (function, line 39) `static int text_colour(const ccm_input *in)`
  - `at` (function, line 110) `static int at(const css_style *s, size_t off)`
  - `lp` (function, line 113) `static void lp(wr *w, int px, int pm)`
  - `transform` (function, line 121) `static void transform(const ccm_input *in, wr *w)`
  - `ccm_matrix` (function, line 132) `size_t ccm_matrix(char *out, size_t cap, const cmo_vals *v, double bw, double bh)`
  - `shadow_layer` (function, line 146) `static void shadow_layer(wr *w, int c, const int v[4], int inset)`
  - `box_shadow` (function, line 152) `static void box_shadow(const css_style *s, wr *w)`
  - `filter` (function, line 160) `static void filter(const css_style *s, wr *w)`
  - `background_image` (function, line 175) `static void background_image(const css_style *s, wr *w)`
  - `tracks` (function, line 197) `static void tracks(wr *w, int n, const int *t)`
  - `flow_relative` (function, line 205) `static int flow_relative(const ccm_input *in, const char *prop, char *out, size_t cap, size_t *n)`
  - `special` (function, line 233) `static int special(const ccm_input *in, const char *p, wr *w)`
  - `ccm_more` (function, line 291) `size_t ccm_more(const ccm_input *in, const char *prop, char *out, size_t cap)`
  - `AT` (macro, line 45) `#define AT(f)`
  - `IS` (macro, line 235) `#define IS(x)`
- Depends on: `include/css_computed.h`

## src/css_counter.c
- Doc: valid_name: A <custom-ident> usable as a counter name: identifier syntax, not a CSS-wide *...
- Layer: utility
- Language: c
- Symbols:
  - `cnt_state` (struct, line 377)
  - `sink` (struct, line 190)
  - `cnt_inst` (struct, line 375)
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
  - `has_quote_kw` (function, line 277) `static int has_quote_kw(const char *v)`
  - `has_counter_fn` (function, line 289) `static int has_counter_fn(const char *v)`
  - `cnt_parse_content` (function, line 299) `int cnt_parse_content(const char *val, char *out, size_t cap)`
  - `cnt_state_new` (function, line 384) `cnt_state *cnt_state_new(void)`
  - `cnt_state_free` (function, line 385) `void cnt_state_free(cnt_state *s)`
  - `top_of` (function, line 387) `static cnt_inst *top_of(cnt_state *s, unsigned name)`
  - `clampv` (function, line 393) `static int clampv(long v)`
  - `cnt_reset` (function, line 397) `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n)`
  - `cnt_increment` (function, line 410) `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n)`
  - `cnt_set` (function, line 425) `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n)`
  - `cnt_leave` (function, line 439) `void cnt_leave(cnt_state *s, int depth)`
  - `cnt_parse_quotes` (function, line 444) `int cnt_parse_quotes(const char *val, char *out, size_t cap)`
  - `lang_quotes` (function, line 494) `static const char *lang_quotes(const char *lang, size_t len)`
  - `cnt_quotes` (function, line 505) `void cnt_quotes(cnt_state *s, const char *quotes, const char *lang, size_t lang_len)`
  - `sk_quote` (function, line 515) `static void sk_quote(sink *k, const cnt_state *s, int depth, int closing)`
  - `cnt_resolve` (function, line 527) `size_t cnt_resolve(cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx,
               ...`
  - `CNT_SEQ_MARK` (macro, line 12) `#define CNT_SEQ_MARK`
  - `CNT_ITEM_END` (macro, line 13) `#define CNT_ITEM_END`
  - `CNT_FIELD_SEP` (macro, line 14) `#define CNT_FIELD_SEP`
  - `CNT_VALUE_LIMIT` (macro, line 15) `#define CNT_VALUE_LIMIT`
  - `CNT_STR_MAX` (macro, line 16) `#define CNT_STR_MAX`
  - `QS` (macro, line 469) `#define QS`
  - `Q_D` (macro, line 470) `#define Q_D`
  - `Q_S` (macro, line 471) `#define Q_S`
  - `Q_G` (macro, line 472) `#define Q_G`
  - `Q_A` (macro, line 473) `#define Q_A`
  - `Q_LD` (macro, line 474) `#define Q_LD`
  - `Q_LS` (macro, line 475) `#define Q_LS`
  - `Q_L9` (macro, line 476) `#define Q_L9`
  - `Q_9D` (macro, line 477) `#define Q_9D`
  - `Q_9S` (macro, line 478) `#define Q_9S`
- Depends on: `include/css_counter.h`

## src/css_dispatch.c
- Doc: emit_scroll_side: One scroll-margin/-padding side (spec/scroll_req.md 3).
- Layer: utility
- Language: c
- Symbols:
  - `emit_scroll_side` (function, line 41) `static int emit_scroll_side(css_decl *dst, int cap, int slot, const char *v, int padding)`
  - `written` (function, line 49) `* sides must parse or nothing is written (a shorthand is atomic). */
static int expand_scroll_box...`
  - `last_comma_item` (function, line 84) `static const char *last_comma_item(const char *v)`
  - `final_layer_color` (function, line 103) `static void final_layer_color(const char *whole, css_decl *dst, int n,
                          ...`
  - `interpret_prop_dispatch` (function, line 116) `static int interpret_prop_dispatch(const char *prop, const char *val, css_decl *dst, int cap,
   ...`
  - `wide_claim` (function, line 843) `static int wide_claim(const char *prop, css_decl *dst, int cap,
                      char (*urlt...`
  - `settle_wide` (function, line 884) `static void settle_wide(const char *val, css_decl *d, int n)`
  - `interpret_prop_value` (function, line 909) `static int interpret_prop_value(const char *prop, const char *val, css_decl *dst, int cap,
      ...`
  - `drop_copy_text` (function, line 944) `static void drop_copy_text(char *dst, size_t cap, const char *src)`
  - `drop_record` (function, line 963) `void drop_record(css_drop_log *log, const char *prop, const char *val, int cause)`
  - `raw_add` (function, line 989) `int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl)`
  - `url` (function, line 1012) `* Strings and unquoted url()s are copied as they are. */
static size_t space_tokens(const char *v...`
  - `interpret_prop` (function, line 1054) `int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap,
                   ...`
  - `slots` (function, line 306) `* expand to several slots (border / box-shadow / outline / flex). */ if (strcmp(prop, "top") == 0) return...`
  - `sentinel` (function, line 449) `* cascade carries as the currentColor sentinel (in `color` the two are the * same thing);`
  - `here` (function, line 662) `* servers have no form here (fail closed). */ int o = csel_ci_eq(val, "none") ? CSS_SVG_PAINT_NONE : interp_color(val);`
- Depends on: `src/css_internal.h`

## src/css_expand.c
- Doc: emit_radius_corner: One corner longhand (border-top-left-radius and friends).
- Layer: utility
- Language: c
- Symbols:
  - `interp_bwidth1` (function, line 21) `int interp_bwidth1(const char *v)`
  - `emit_radius_corner` (function, line 49) `int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val)`
  - `interp_bw_tok` (function, line 57) `int interp_bw_tok(const char *t, int *o)`
  - `interp_bs_tok` (function, line 58) `int interp_bs_tok(const char *t, int *o)`
  - `interp_border_color` (function, line 61) `int interp_border_color(const char *v)`
  - `interp_bc_tok` (function, line 62) `int interp_bc_tok(const char *t, int *o)`
  - `interp_outline_style` (function, line 129) `int interp_outline_style(const char *v)`
  - `expand_outline` (function, line 134) `int expand_outline(const char *val, css_decl *dst, int cap)`
  - `interp_column_count` (function, line 160) `int interp_column_count(const char *v)`
  - `interp_column_width` (function, line 172) `int interp_column_width(const char *v)`
  - `expand_columns` (function, line 183) `int expand_columns(const char *val, css_decl *dst, int cap)`
  - `expand_flex_flow` (function, line 214) `int expand_flex_flow(const char *val, css_decl *dst, int cap)`
  - `expand_column_rule` (function, line 236) `int expand_column_rule(const char *val, css_decl *dst, int cap)`
  - `interp_filter_pct` (function, line 248) `static int interp_filter_pct(const char *s)`
  - `interp_filter_deg` (function, line 262) `static int interp_filter_deg(const char *s)`
  - `filter_paren_body` (function, line 277) `static const char *filter_paren_body(char *tok, const char *fn, size_t fnlen)`
  - `comma_item_len` (function, line 288) `size_t comma_item_len(const char *val)`
  - `first_comma_item` (function, line 307) `void first_comma_item(const char *val, char *buf, size_t cap)`
  - `expand_backdrop_filter` (function, line 412) `int expand_backdrop_filter(const char *val, css_decl *dst, int cap)`
  - `axis` (function, line 458) `* bare center displaces it to the free axis (`center right` = x:right, y:center).
 * Any other co...`
  - `expand_bg_size` (function, line 574) `int expand_bg_size(const char *val, css_decl *dst, int cap)`
  - `emit_content` (function, line 614) `static int emit_content(css_decl *dst, int cap, const char *str,
                        char (*c...`
  - `expand_content_attr` (function, line 626) `static int expand_content_attr(const char *val, css_decl *dst, int cap,
                         ...`
  - `expand_counter_decls` (function, line 712) `int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap,
             ...`
  - `content_string_end` (function, line 730) `static const char *content_string_end(const char *p)`
  - `content_drop_alt` (function, line 740) `static void content_drop_alt(char *v)`
  - `expand_content` (function, line 759) `int expand_content(const char *decl, css_decl *dst, int cap,
                          char (*con...`
  - `expand_grid_areas` (function, line 821) `int expand_grid_areas(const char *val, css_decl *dst, int cap,
                             char ...`
  - `expand_grid_area_lines` (function, line 848) `static int expand_grid_area_lines(const char *val, css_decl *dst, int cap)`
  - `expand_grid_line` (function, line 880) `int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end)`
  - `expand_grid_area` (function, line 889) `int expand_grid_area(const char *val, css_decl *dst, int cap)`
  - `expand_grid_names` (function, line 916) `int expand_grid_names(const char *val, css_decl *dst, int cap, int n, int slot,
                 ...`
  - `expand_grid_template` (function, line 945) `int expand_grid_template(const char *val, css_decl *dst, int cap,
                               ...`
  - `order` (function, line 372) `* declaration order (dx, dy, optional blur >= 0);`
  - `blur` (function, line 407) `* The painter consumes only blur(Npx), but ONE value owns the slot, as with `filter`: * `none` or a valid list...`
  - `cap` (function, line 681) `* string past the cap (emit_content): a conforming declaration must not * count as a discard just because an icon...`
  - `empty` (function, line 768) `* the slot with an explicit empty (ival -1) instead of dropping, or a * lower-priority string would leak through and...`
- Depends on: `src/css_internal.h`

## src/css_expand_fx.c
- Doc: box_shadow_layer: One box-shadow layer: up to four lengths in order dx, dy, blur, spread, an...
- Layer: utility
- Language: c
- Symbols:
  - `box_shadow_layer` (function, line 15) `static int box_shadow_layer(const char *val, size_t len, int out[6])`
  - `declaration` (function, line 51) `* invalid layer drops the whole declaration (fail closed). `none` is an explicit
 * no-shadow. ur...`
  - `interp_flex_factor` (function, line 93) `int interp_flex_factor(const char *v)`
  - `interp_flex_basis` (function, line 103) `int interp_flex_basis(const char *v, int *out)`
  - `expand_flex` (function, line 137) `int expand_flex(const char *val, css_decl *dst, int cap)`
  - `interp_align_kw` (function, line 182) `int interp_align_kw(const char *v, int allow_auto, int allow_dist)`
  - `interp_flex_direction` (function, line 206) `int interp_flex_direction(const char *v)`
  - `interp_box_orient` (function, line 224) `int interp_box_orient(const char *v)`
  - `interp_flex_line_pack` (function, line 251) `int interp_flex_line_pack(const char *v)`
  - `interp_flex_wrap` (function, line 261) `int interp_flex_wrap(const char *v)`
  - `interp_grid_flow` (function, line 269) `int interp_grid_flow(const char *v)`
  - `copy_trim` (function, line 287) `size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)`
  - `strip_important` (function, line 306) `int strip_important(char *val)`
  - `var` (function, line 331) `* cvr_resolve then substitutes var() references when a declaration's value is
 * interpreted (par...`
  - `has_double_dash` (function, line 353) `int has_double_dash(const char *p, size_t n)`
  - `subject_may_be_root` (function, line 362) `static int subject_may_be_root(const char *s, size_t a, size_t b, const char *root_scope)`
  - `selector_matches_root` (function, line 410) `int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m,
                ...`
  - `tr_mul` (function, line 531) `void tr_mul(double out[6], const double l[6], const double r[6])`
  - `tr_decompose` (function, line 551) `int tr_decompose(const double m[6], int *tx, int *ty, int *rot,
                        int *sx, ...`
  - `parse_numlist` (function, line 574) `static int parse_numlist(const char *p, size_t argn, double *m6, int count)`
  - `parse_matrix6` (function, line 597) `static int parse_matrix6(const char *p, size_t argn, double m6[6])`
  - `split_top_args` (function, line 610) `static int split_top_args(const char *s, size_t n, size_t *starts, size_t *stops,
               ...`
  - `translate3d` (function, line 640) `* translate3d()/translateZ() flatten to their 2D projection (a 2D engine
 * renders z as nothing,...`
  - `font_part` (function, line 979) `static void font_part(css_decl *d, const char *v)`
  - `function` (function, line 996) `* transform function (perspective/rotate3d/...), or unparseable syntax,
 * rejects the WHOLE decl...`
  - `origin_component` (function, line 1184) `static int origin_component(const char *tok, int axis, int *out)`
  - `expand_transform_origin` (function, line 1210) `int expand_transform_origin(const char *val, css_decl *dst, int cap)`
  - `expand_gap` (function, line 1242) `int expand_gap(const char *val, css_decl *dst, int cap)`
  - `shorthand` (function, line 1266) `* An uninterpretable token drops the whole shorthand (fail closed). */
int expand_place(const cha...`
  - `property` (function, line 1301) `* error drops the whole property (fail closed). */
int expand_clip(const char *val, css_decl *dst...`
  - `expand_clip_path` (function, line 1344) `int expand_clip_path(const char *val, css_decl *dst, int cap,
                     char (*urltab)...`
  - `font_list_alias` (function, line 1388) `void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap)`
  - `font_list_norm` (function, line 1422) `static int font_list_norm(const char *val, char *out, size_t cap)`
  - `writing` (function, line 1466) `* Wide keywords claim BOTH slots without writing (inheritance then flows, as
 * the tail does for...`
  - `shorthand` (function, line 1509) `* generic bucket keeps the rest of the shorthand (same net effect as the
 * font-family longhand ...`
  - `column` (function, line 116) `* column (`flex: 1 1 0%`);`
  - `matrix` (function, line 544) `* * Contract: the matrix() branch's math, shared so the single-function and * list paths cannot disagree. Skew lands...`
  - `LIST` (function, line 633) `* transform FUNCTION LIST (CSS Transforms 1 3). * * Contract: space-separated functions apply in order and compose...`
  - `translateX` (function, line 985) `* translateX()/translateY() offsets in px via interp_len (allow_auto=0 -- %, * viewport units and bare non-calc...`
  - `parse_angle_deg` (function, line 989) `* parse_angle_deg (any of deg/grad/rad/turn, fractional allowed, rounded to * whole degrees);`
  - `expand_transform_list` (function, line 992) `* LISTS compose in order through expand_transform_list (CSS Transforms 1 3);`
  - `translateZ` (function, line 994) `* translateZ(), rotateX(0) and rotateY(0) emit the identity (with the stacking * context Firefox builds);`
  - `edges` (function, line 1343) `* clip edges (cb_clip_inset);`
- Depends on: `include/clip_shape.h`, `src/css_internal.h`

## src/css_gradient.c
- Doc: find_gradient_call: Locates a gradient function call `fn` (e.g. "linear-gradient(") in v...
- Layer: utility
- Language: c
- Symbols:
  - `cg_parse_num` (function, line 13) `static int cg_parse_num(const char *s, double *out, const char **endp)`
  - `cg_wide_keyword` (function, line 18) `static int cg_wide_keyword(const char *v)`
  - `gradient` (function, line 28) `* or fewer than 2 stops drop the gradient (and, for the `background` shorthand,
 * the whole decl...`
  - `find_gradient_call` (function, line 77) `static int find_gradient_call(const char *v, const char *fn, size_t *start,
                     ...`
  - `angle_turn` (function, line 107) `static int angle_turn(const char *p, double *turn, const char **end)`
  - `conic_prelude` (function, line 128) `static int conic_prelude(const char *seg, int *angle, cg_radial *at)`
  - `sRGB` (function, line 174) `* sRGB (spec/css_gradient.md §3b). */
static int strip_interp(char *seg)`
  - `grad_stop_pos` (function, line 230) `static int grad_stop_pos(const char *pp, int conic, const char **endp)`
  - `settle_positions` (function, line 254) `static void settle_positions(int *pos, int n)`
  - `CSS_GRAD_STOPS_MAX` (function, line 282) `* CSS_GRAD_STOPS_MAX (stops past the cap are kept out unvalidated), or 0 when
 * the gradient fai...`
  - `emit_gradient` (function, line 394) `static int emit_gradient(css_decl *dst, int cap, int angle, int nstops,
                         ...`
  - `find_radial_gradient` (function, line 470) `static int find_radial_gradient(const char *v, size_t *start, size_t *end,
                      ...`
  - `cg_first_url` (function, line 508) `int cg_first_url(const char *val, char *out, size_t outcap)`
  - `emit_radial_geom` (function, line 515) `static int emit_radial_geom(css_decl *dst, int cap, const cg_radial *r)`
  - `downstream` (function, line 532) `* happens downstream (render_doc.c), gated by caps.images like an <img>. */
int cg_expand_bg_imag...`
  - `bg_layer_tokens_ok` (function, line 585) `static int bg_layer_tokens_ok(const char *s)`
  - `cg_expand_background` (function, line 625) `int cg_expand_background(const char *val, css_decl *dst, int cap,
                             ch...`
  - `rad_ieq` (function, line 713) `static int rad_ieq(const char *a, const char *b)`
  - `rad_len` (function, line 721) `static int rad_len(const char *tok, int *enc)`
  - `rad_pos_len` (function, line 743) `static int rad_pos_len(const char *tok, int *enc)`
  - `rad_is_len_start` (function, line 751) `static int rad_is_len_start(const char *t)`
  - `rad_pos_kw` (function, line 756) `static int rad_pos_kw(const char *t, int *axis)`
  - `rad_parse_position` (function, line 765) `static int rad_parse_position(char (*tok)[CSS_VAL_TOK_MAX], int n, int *cx, int *cy)`
  - `cg_parse_radial_prelude` (function, line 794) `int cg_parse_radial_prelude(const char *seg, cg_radial *out)`
  - `cg_radial_len_px` (function, line 870) `double cg_radial_len_px(int enc, double dim)`
  - `cg_dmin` (function, line 881) `static double cg_dmin(double a, double b)`
  - `cg_dmax` (function, line 882) `static double cg_dmax(double a, double b)`
  - `cg_radial_geometry` (function, line 884) `void cg_radial_geometry(const cg_radial *r, double w, double h,
                        double *c...`
  - `cg_parse_linear` (function, line 921) `int cg_parse_linear(const char *fn, int *angle, int colors[CSS_GRAD_STOPS_MAX], int positions[CSS...`
  - `pool` (function, line 528) `* pool (gradient explicitly reset);`
  - `declaration` (function, line 578) `* declaration (fail closed);`
  - `CG_RAD_TOKENS` (macro, line 709) `#define CG_RAD_TOKENS`
  - `CG_RAD_PM_MAX` (macro, line 710) `#define CG_RAD_PM_MAX`
  - `CG_RAD_PX_MAX` (macro, line 711) `#define CG_RAD_PX_MAX`
  - `CG_RAD_FLOOR` (macro, line 878) `#define CG_RAD_FLOOR`
  - `CG_SQRT2` (macro, line 879) `#define CG_SQRT2`
- Depends on: `include/css_color.h`, `include/css_decl.h`, `include/css_gradient.h`, `include/css_length.h`, `include/css_select.h`, `include/css_values.h`

## src/css_has.c
- Doc: covers: reads Lexbor nodes.
- Layer: utility
- Language: c
- Symbols:
  - `covers` (function, line 18) `static int covers(node_ref e, const void *el)`
  - `cch_state_bits` (function, line 24) `unsigned cch_state_bits(const cch_state *s, const void *dom_node)`
  - `csel_node_state` (function, line 35) `unsigned csel_node_state(const void *dom_node)`
  - `is_element` (function, line 41) `static int is_element(node_ref n)`
  - `sibling` (function, line 43) `static node_ref sibling(node_ref n, int forward)`
  - `kept_attr` (function, line 49) `static const char *kept_attr(lxb_dom_attr_t *a, size_t *len)`
  - `attr` (function, line 56) `static const char *attr(node_ref n, const char *name, size_t *len)`
  - `local_name` (function, line 62) `static const char *local_name(node_ref n, size_t *len)`
  - `is_edge` (function, line 67) `static int is_edge(node_ref n, int forward, int of_type)`
  - `name_is` (function, line 73) `static int name_is(node_ref n, const char *const *names)`
  - `node_pseudo` (function, line 81) `static int node_pseudo(int kind, node_ref n)`
  - `has_class` (function, line 124) `static int has_class(const char *list, size_t len, const char *cls)`
  - `compound_ok` (function, line 138) `static int compound_ok(const css_sel *sel, const css_sub_sel *sub, node_ref n, int *budget)`
  - `nested_ok` (function, line 166) `static int nested_ok(const css_sel *sel, int idx, node_ref n, int *budget)`
  - `chain_ok` (function, line 179) `static int chain_ok(const css_sel *sel, int idx, node_ref n, node_ref anchor, int *budget)`
  - `next_in` (function, line 199) `static node_ref next_in(node_ref n, node_ref top, int descend)`
  - `subtree_has` (function, line 205) `static int subtree_has(const css_sel *sel, int idx, node_ref top, node_ref anchor, int deep, int ...`
  - `csel_has_matches` (function, line 213) `int csel_has_matches(const css_sel *sel, const css_pseudo_match *pm, const void *dom_node)`
  - `HAS_MAX_NODES` (macro, line 13) `#define HAS_MAX_NODES`
- Depends on: `include/css_chain.h`, `include/css_select.h`

## src/css_import.c
- Doc: css_import -- @import prelude reader (spec/css_import.md).
- Layer: utility
- Language: c
- Symbols:
  - `is_ws` (function, line 8) `static int is_ws(char c)`
  - `lower` (function, line 10) `static char lower(char c)`
  - `kw_at` (function, line 13) `static int kw_at(const char *s, size_t i, size_t e, const char *kw)`
  - `is_ident_char` (function, line 21) `static int is_ident_char(char c)`
  - `skip_ws` (function, line 27) `static size_t skip_ws(const char *s, size_t i, size_t e)`
  - `copy_trim` (function, line 53) `static int copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)`
  - `read_string` (function, line 64) `static size_t read_string(const char *s, size_t a, size_t e, char *dst, size_t cap)`
  - `match_paren` (function, line 79) `static size_t match_paren(const char *s, size_t i, size_t e)`
  - `parse_prelude` (function, line 97) `static int parse_prelude(const char *s, size_t a, size_t b, ci_import *im)`
  - `ci_scan` (function, line 156) `size_t ci_scan(const char *css, size_t len, ci_import *out, size_t cap)`
  - `ci_wrap` (function, line 194) `int ci_wrap(const ci_import *im, char *open, size_t ocap, char *close, size_t ccap)`
  - `ci_link_media` (function, line 220) `int ci_link_media(const char *m, size_t len, char *out, size_t cap)`
  - `ci_balanced` (function, line 251) `int ci_balanced(const char *css, size_t len)`
  - `ci_repair_braces` (function, line 274) `int ci_repair_braces(char *css, size_t len, size_t *missing)`
  - `is_ident_ch` (function, line 299) `static int is_ident_ch(char c)`
  - `has_scheme` (function, line 306) `static int has_scheme(const char *r)`
  - `url_arg` (function, line 322) `static int url_arg(const char *s, size_t a, size_t e, char *ref, size_t cap, size_t *end)`
  - `abs_ok` (function, line 353) `static int abs_ok(const char *u)`
  - `ci_rebase_urls` (function, line 359) `int ci_rebase_urls(const char *css, size_t len, const char *base,
                   ci_resolve_f...`
- Depends on: `include/css_import.h`

## src/css_index.c
- Doc: css_index -- see include/css_index.h and spec/css_index.md.
- Layer: utility
- Language: c
- Symbols:
  - `cix_run` (struct, line 96)
  - `key_of` (function, line 11) `static uint64_t key_of(int kind, const char *s, size_t n, int lower)`
  - `key_of_token` (function, line 26) `static uint64_t key_of_token(int kind, const char *tok)`
  - `entry_cmp` (function, line 34) `static int entry_cmp(const void *a, const void *b)`
  - `cix_free` (function, line 40) `void cix_free(cix_index *idx)`
  - `build` (function, line 47) `static void build(const css_sel *arr, css_sel *const *ptrs, size_t n, cix_index *idx)`
  - `lower_bound` (function, line 84) `static size_t lower_bound(const cix_index *idx, uint64_t k)`
  - `rejected` (function, line 102) `static int rejected(const cix_entry *e, const css_element *el)`
  - `skip_rejected` (function, line 108) `static void skip_rejected(cix_run *r, const css_element *el)`
  - `add_bucket` (function, line 112) `static void add_bucket(const cix_index *idx, uint64_t k, cix_run *runs, size_t *nr)`
  - `push` (function, line 120) `static int push(uint32_t **buf, size_t *cap, size_t *n, uint32_t v)`
  - `cix_candidates` (function, line 135) `size_t cix_candidates(const cix_index *idx, const css_element *el,
                      uint32_t...`
  - `cix_build` (function, line 174) `void cix_build(const css_sel *sels, size_t n, cix_index *idx)`
  - `cix_build_ptrs` (function, line 176) `void cix_build_ptrs(css_sel *const *sels, size_t n, cix_index *idx)`
- Depends on: `include/css_index.h`


Next: [KB_src_p5.md](KB_src_p5.md)
