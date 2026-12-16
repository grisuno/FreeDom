# Subsystem: src (page 3 of 14)
Previous: [KB_src_p2.md](KB_src_p2.md)

## src/css_expand.c
- Doc: interp_time_ms: Parses a CSS time: "2s" → 2000, "500ms" → 500, "0s" → 0. * Returns -1 on...
- Layer: utility
- Language: c
- Symbols:
  - `interp_bwidth1` (function, line 21) `int interp_bwidth1(const char *v)`
  - `interp_time_ms` (function, line 30) `int interp_time_ms(const char *v)`
  - `emit_radius_corner` (function, line 63) `int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val)`
  - `interp_bw_tok` (function, line 71) `int interp_bw_tok(const char *t, int *o)`
  - `interp_bs_tok` (function, line 72) `int interp_bs_tok(const char *t, int *o)`
  - `interp_border_color` (function, line 75) `int interp_border_color(const char *v)`
  - `interp_bc_tok` (function, line 76) `int interp_bc_tok(const char *t, int *o)`
  - `interp_outline_style` (function, line 142) `int interp_outline_style(const char *v)`
  - `expand_outline` (function, line 147) `int expand_outline(const char *val, css_decl *dst, int cap)`
  - `interp_column_count` (function, line 173) `int interp_column_count(const char *v)`
  - `interp_column_width` (function, line 185) `int interp_column_width(const char *v)`
  - `expand_columns` (function, line 196) `int expand_columns(const char *val, css_decl *dst, int cap)`
  - `expand_flex_flow` (function, line 227) `int expand_flex_flow(const char *val, css_decl *dst, int cap)`
  - `expand_column_rule` (function, line 249) `int expand_column_rule(const char *val, css_decl *dst, int cap)`
  - `interp_filter_pct` (function, line 261) `static int interp_filter_pct(const char *s)`
  - `interp_filter_deg` (function, line 275) `static int interp_filter_deg(const char *s)`
  - `filter_paren_body` (function, line 290) `static const char *filter_paren_body(char *tok, const char *fn, size_t fnlen)`
  - `item` (function, line 303) `* timing list takes its first item (CSS Animations/Transitions 1: with one
 * transition/animatio...`
  - `easing_steps` (function, line 374) `static int easing_steps(const char *tok)`
  - `anim_easing_iv` (function, line 396) `int anim_easing_iv(const char *tok)`
  - `is_anim_ident` (function, line 413) `static int is_anim_ident(const char *tok)`
  - `expand_animation` (function, line 429) `int expand_animation(const char *val, css_decl *dst, int cap)`
  - `expand_backdrop_filter` (function, line 695) `int expand_backdrop_filter(const char *val, css_decl *dst, int cap)`
  - `axis` (function, line 741) `* bare center displaces it to the free axis (`center right` = x:right, y:center).
 * Any other co...`
  - `expand_bg_size` (function, line 857) `int expand_bg_size(const char *val, css_decl *dst, int cap)`
  - `emit_content` (function, line 897) `static int emit_content(css_decl *dst, int cap, const char *str,
                        char (*c...`
  - `expand_content_attr` (function, line 909) `static int expand_content_attr(const char *val, css_decl *dst, int cap,
                         ...`
  - `expand_counter_decls` (function, line 995) `int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap,
             ...`
  - `content_string_end` (function, line 1013) `static const char *content_string_end(const char *p)`
  - `content_drop_alt` (function, line 1023) `static void content_drop_alt(char *v)`
  - `expand_content` (function, line 1042) `int expand_content(const char *decl, css_decl *dst, int cap,
                          char (*con...`
  - `expand_grid_areas` (function, line 1104) `int expand_grid_areas(const char *val, css_decl *dst, int cap,
                             char ...`
  - `expand_grid_area_lines` (function, line 1132) `static int expand_grid_area_lines(const char *val, css_decl *dst, int cap)`
  - `expand_grid_line` (function, line 1157) `int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end)`
  - `expand_grid_area` (function, line 1166) `int expand_grid_area(const char *val, css_decl *dst, int cap)`
  - `expand_grid_template` (function, line 1205) `int expand_grid_template(const char *val, css_decl *dst, int cap,
                               ...`
  - `declaration` (function, line 428) `* declaration (precedent: expand_filter);`
  - `order` (function, line 655) `* declaration order (dx, dy, optional blur >= 0);`
  - `blur` (function, line 690) `* The painter consumes only blur(Npx), but ONE value owns the slot, as with `filter`: * `none` or a valid list...`
  - `cap` (function, line 964) `* string past the cap (emit_content): a conforming declaration must not * count as a discard just because an icon...`
  - `empty` (function, line 1051) `* the slot with an explicit empty (ival -1) instead of dropping, or a * lower-priority string would leak through and...`
- Depends on: `src/css_internal.h`

## src/css_expand_fx.c
- Doc: box_shadow_layer: One box-shadow layer: up to four lengths in order dx, dy, blur, spread, an...
- Layer: utility
- Language: c
- Symbols:
  - `box_shadow_layer` (function, line 14) `static int box_shadow_layer(const char *val, size_t len, int out[6])`
  - `declaration` (function, line 50) `* invalid layer drops the whole declaration (fail closed). `none` is an explicit
 * no-shadow. ur...`
  - `interp_flex_factor` (function, line 92) `int interp_flex_factor(const char *v)`
  - `interp_flex_basis` (function, line 102) `int interp_flex_basis(const char *v, int *out)`
  - `expand_flex` (function, line 136) `int expand_flex(const char *val, css_decl *dst, int cap)`
  - `interp_align_kw` (function, line 181) `int interp_align_kw(const char *v, int allow_auto, int allow_dist)`
  - `interp_flex_direction` (function, line 205) `int interp_flex_direction(const char *v)`
  - `interp_box_orient` (function, line 223) `int interp_box_orient(const char *v)`
  - `interp_flex_line_pack` (function, line 250) `int interp_flex_line_pack(const char *v)`
  - `interp_flex_wrap` (function, line 260) `int interp_flex_wrap(const char *v)`
  - `interp_grid_flow` (function, line 268) `int interp_grid_flow(const char *v)`
  - `copy_trim` (function, line 286) `size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)`
  - `strip_important` (function, line 305) `int strip_important(char *val)`
  - `var` (function, line 330) `* cvr_resolve then substitutes var() references when a declaration's value is
 * interpreted (par...`
  - `has_double_dash` (function, line 352) `int has_double_dash(const char *p, size_t n)`
  - `subject_may_be_root` (function, line 361) `static int subject_may_be_root(const char *s, size_t a, size_t b, const char *root_scope)`
  - `selector_matches_root` (function, line 409) `int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m,
                ...`
  - `tr_mul` (function, line 530) `static void tr_mul(double out[6], const double l[6], const double r[6])`
  - `tr_decompose` (function, line 550) `static int tr_decompose(const double m[6], int *tx, int *ty, int *rot,
                        in...`
  - `parse_numlist` (function, line 573) `static int parse_numlist(const char *p, size_t argn, double *m6, int count)`
  - `parse_matrix6` (function, line 596) `static int parse_matrix6(const char *p, size_t argn, double m6[6])`
  - `split_top_args` (function, line 609) `static int split_top_args(const char *s, size_t n, size_t *starts, size_t *stops,
               ...`
  - `translate3d` (function, line 639) `* translate3d()/translateZ() flatten to their 2D projection (a 2D engine
 * renders z as nothing,...`
  - `function` (function, line 961) `* transform function (perspective/rotate3d/...), or unparseable syntax,
 * rejects the WHOLE decl...`
  - `origin_component` (function, line 1162) `static int origin_component(const char *tok, int axis, int *out)`
  - `expand_transform_origin` (function, line 1188) `int expand_transform_origin(const char *val, css_decl *dst, int cap)`
  - `expand_gap` (function, line 1220) `int expand_gap(const char *val, css_decl *dst, int cap)`
  - `shorthand` (function, line 1244) `* An uninterpretable token drops the whole shorthand (fail closed). */
int expand_place(const cha...`
  - `property` (function, line 1279) `* error drops the whole property (fail closed). */
int expand_clip(const char *val, css_decl *dst...`
  - `expand_clip_path` (function, line 1323) `int expand_clip_path(const char *val, css_decl *dst, int cap)`
  - `font_list_alias` (function, line 1370) `void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap)`
  - `font_list_norm` (function, line 1404) `static int font_list_norm(const char *val, char *out, size_t cap)`
  - `writing` (function, line 1448) `* Wide keywords claim BOTH slots without writing (inheritance then flows, as
 * the tail does for...`
  - `shorthand` (function, line 1491) `* generic bucket keeps the rest of the shorthand (same net effect as the
 * font-family longhand ...`
  - `column` (function, line 115) `* column (`flex: 1 1 0%`);`
  - `matrix` (function, line 543) `* * Contract: the matrix() branch's math, shared so the single-function and * list paths cannot disagree. Skew lands...`
  - `LIST` (function, line 632) `* transform FUNCTION LIST (CSS Transforms 1 3). * * Contract: space-separated functions apply in order and compose...`
  - `translateX` (function, line 950) `* translateX()/translateY() offsets in px via interp_len (allow_auto=0 -- %, * viewport units and bare non-calc...`
  - `parse_angle_deg` (function, line 954) `* parse_angle_deg (any of deg/grad/rad/turn, fractional allowed, rounded to * whole degrees);`
  - `expand_transform_list` (function, line 957) `* LISTS compose in order through expand_transform_list (CSS Transforms 1 3);`
  - `translateZ` (function, line 959) `* translateZ(), rotateX(0) and rotateY(0) emit the identity (with the stacking * context Firefox builds);`
- Depends on: `src/css_internal.h`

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
  - `conic_prelude` (function, line 111) `static int conic_prelude(const char *seg, int *angle)`
  - `sRGB` (function, line 154) `* sRGB (spec/css_gradient.md §3b). */
static int strip_interp(char *seg)`
  - `grad_stop_pos` (function, line 210) `static int grad_stop_pos(const char *pp, int conic, const char **endp)`
  - `CSS_GRAD_STOPS_MAX` (function, line 241) `* CSS_GRAD_STOPS_MAX (stops past the cap are kept out unvalidated), or 0 when
 * the gradient fai...`
  - `emit_gradient` (function, line 352) `static int emit_gradient(css_decl *dst, int cap, int angle, int nstops,
                         ...`
  - `find_radial_gradient` (function, line 421) `static int find_radial_gradient(const char *v, size_t *start, size_t *end,
                      ...`
  - `cg_first_url` (function, line 459) `int cg_first_url(const char *val, char *out, size_t outcap)`
  - `emit_radial_geom` (function, line 466) `static int emit_radial_geom(css_decl *dst, int cap, const cg_radial *r)`
  - `downstream` (function, line 483) `* happens downstream (render_doc.c), gated by caps.images like an <img>. */
int cg_expand_bg_imag...`
  - `bg_layer_tokens_ok` (function, line 551) `static int bg_layer_tokens_ok(const char *s)`
  - `cg_expand_background` (function, line 591) `int cg_expand_background(const char *val, css_decl *dst, int cap,
                             ch...`
  - `rad_ieq` (function, line 679) `static int rad_ieq(const char *a, const char *b)`
  - `rad_len` (function, line 687) `static int rad_len(const char *tok, int *enc)`
  - `rad_is_len_start` (function, line 708) `static int rad_is_len_start(const char *t)`
  - `rad_pos_kw` (function, line 713) `static int rad_pos_kw(const char *t, int *axis)`
  - `rad_parse_position` (function, line 722) `static int rad_parse_position(char (*tok)[CSS_TOK_MAX], int n, int *cx, int *cy)`
  - `cg_parse_radial_prelude` (function, line 751) `int cg_parse_radial_prelude(const char *seg, cg_radial *out)`
  - `cg_radial_len_px` (function, line 827) `double cg_radial_len_px(int enc, double dim)`
  - `cg_dmin` (function, line 836) `static double cg_dmin(double a, double b)`
  - `cg_dmax` (function, line 837) `static double cg_dmax(double a, double b)`
  - `cg_radial_geometry` (function, line 839) `void cg_radial_geometry(const cg_radial *r, double w, double h,
                        double *c...`
  - `cg_parse_linear` (function, line 876) `int cg_parse_linear(const char *fn, int *angle, int *colors, int *positions)`
  - `pool` (function, line 479) `* pool (gradient explicitly reset);`
  - `declaration` (function, line 544) `* declaration (fail closed);`
  - `CG_RAD_TOKENS` (macro, line 675) `#define CG_RAD_TOKENS`
  - `CG_RAD_PM_MAX` (macro, line 676) `#define CG_RAD_PM_MAX`
  - `CG_RAD_PX_MAX` (macro, line 677) `#define CG_RAD_PX_MAX`
  - `CG_RAD_FLOOR` (macro, line 833) `#define CG_RAD_FLOOR`
  - `CG_SQRT2` (macro, line 834) `#define CG_SQRT2`
- Depends on: `include/css_color.h`, `include/css_decl.h`, `include/css_gradient.h`, `include/css_length.h`, `include/css_select.h`, `include/css_values.h`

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
  - `cix_run` (struct, line 98)
  - `key_of` (function, line 11) `static uint64_t key_of(int kind, const char *s, size_t n, int lower)`
  - `key_of_token` (function, line 26) `static uint64_t key_of_token(int kind, const char *tok)`
  - `entry_cmp` (function, line 34) `static int entry_cmp(const void *a, const void *b)`
  - `cix_free` (function, line 40) `void cix_free(cix_index *idx)`
  - `build` (function, line 47) `static void build(const css_sel *arr, css_sel *const *ptrs, size_t n, cix_index *idx)`
  - `lower_bound` (function, line 86) `static size_t lower_bound(const cix_index *idx, uint64_t k)`
  - `run_head` (function, line 104) `static uint32_t run_head(const cix_run *r)`
  - `add_bucket` (function, line 106) `static void add_bucket(const cix_index *idx, uint64_t k, cix_run *runs, size_t *nr)`
  - `push` (function, line 114) `static int push(uint32_t **buf, size_t *cap, size_t *n, uint32_t v)`
  - `cix_candidates` (function, line 129) `size_t cix_candidates(const cix_index *idx, const css_element *el,
                      uint32_t...`
  - `cix_build` (function, line 166) `void cix_build(const css_sel *sels, size_t n, cix_index *idx)`
  - `cix_build_ptrs` (function, line 168) `void cix_build_ptrs(css_sel *const *sels, size_t n, cix_index *idx)`
- Depends on: `include/css_index.h`

## src/css_internal.h
- Doc: css_cq: @container conditions (spec/css_mq.md): a rule inside one is kept and gated per element....
- Layer: utility
- Language: h
- Symbols:
  - `css_sheet` (struct, line 110)
  - `css_cq` (struct, line 147)
  - `css_keyframe_stop` (struct, line 157)
  - `len_rebase_ctx` (struct, line 260)
  - `css_match` (struct, line 268)
  - `css_cand` (struct, line 274)
  - `css_rule` (struct, line 108)
  - `rem_px` (type_alias, line 260) `typedef struct len_rebase_ctx { double rem_px;`
  - `idx` (type_alias, line 274) `typedef struct css_cand { int imp, espec, ord, idx;`
  - `emit` (function, line 66) `* * It must exceed the most slots ANY single declaration can emit (the widest today * is the `background` shorthand...`
  - `var` (function, line 83) `* value holds var(), followed by the `span` declarations the page-global * resolution produced. ival indexes the...`
  - `css_decl` (function, line 97) `* text and stores the INDEX in the css_decl (int-only, see P_BG_IMAGE_URL);`
  - `through` (function, line 192) `* at the two SHARED chokepoints every property funnels through (the generic * dispatch tail, and emit_len for the...`
  - `parse_num` (function, line 285) `int parse_num(const char *s, double *out, const char **endp);`
  - `interp_color` (function, line 286) `int interp_color(const char *v);`
  - `color_ok` (function, line 287) `int color_ok(int c);`
  - `css_wide_keyword` (function, line 288) `int css_wide_keyword(const char *v);`
  - `bg_alpha_of` (function, line 289) `int bg_alpha_of(const char *v);`
  - `interp_bg` (function, line 290) `int interp_bg(const char *v);`
  - `expand_bg_image` (function, line 291) `int expand_bg_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);`
  - `expand_background` (function, line 293) `int expand_background(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...`
  - `emit_len` (function, line 295) `int emit_len(css_decl *dst, int cap, int slot, const char *val, int allow_auto, int allow_neg);`
  - `expand_box4` (function, line 297) `int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg, css_decl *dst, int cap);`
  - `expand_box2` (function, line 299) `int expand_box2(const char *val, int slot_start, int slot_end, int allow_auto, int allow_neg, css_decl *dst, int cap);`
  - `interp_len` (function, line 301) `int interp_len(const char *v, int allow_auto, int *out);`
  - `interp_lp` (function, line 302) `int interp_lp(const char *v, int allow_auto, int allow_pct, int *out_px, int *out_pm);`
  - `lp_can_be_nonneg` (function, line 304) `int lp_can_be_nonneg(int px_val, int pct_pm);`
  - `next_ws_token` (function, line 305) `int next_ws_token(const char **p, char *tok, size_t cap);`
  - `interp_align` (function, line 306) `int interp_align(const char *v);`
  - `interp_fontsize_ex` (function, line 307) `int interp_fontsize_ex(const char *v, int *abs_out);`
  - `anim_iters` (function, line 308) `int anim_iters(double d);`
  - `interp_lineheight` (function, line 309) `int interp_lineheight(const char *v);`
  - `interp_weight` (function, line 310) `int interp_weight(const char *v);`
  - `interp_style` (function, line 311) `int interp_style(const char *v);`
  - `interp_textdeco` (function, line 312) `int interp_textdeco(const char *v);`
  - `interp_display` (function, line 313) `int interp_display(const char *v);`
  - `interp_gap` (function, line 314) `int interp_gap(const char *v);`
  - `interp_justify` (function, line 315) `int interp_justify(const char *v);`
  - `expand_grid_template_cols` (function, line 316) `int expand_grid_template_cols(const char *val, css_decl *dst, int cap);`
  - `interp_fontfamily` (function, line 317) `int interp_fontfamily(const char *v);`
  - `interp_texttransform` (function, line 318) `int interp_texttransform(const char *v);`
  - `interp_opacity` (function, line 319) `int interp_opacity(const char *v);`
  - `expand_valign` (function, line 320) `int expand_valign(const char *val, css_decl *dst, int cap);`
  - `interp_transition_property` (function, line 321) `int interp_transition_property(const char *v);`
  - `interp_whitespace` (function, line 322) `int interp_whitespace(const char *v);`
  - `interp_tabsize` (function, line 323) `int interp_tabsize(const char *v);`
  - `interp_textdeco_style` (function, line 324) `int interp_textdeco_style(const char *v);`
  - `interp_textdeco_thickness` (function, line 325) `int interp_textdeco_thickness(const char *v);`
  - `interp_aspect_ratio` (function, line 326) `int interp_aspect_ratio(const char *v, int *num, int *den);`
  - `interp_direction` (function, line 327) `int interp_direction(const char *v);`
  - `interp_liststyle` (function, line 328) `int interp_liststyle(const char *v);`
  - `emit_spacing` (function, line 329) `int emit_spacing(css_decl *dst, int cap, int slot, const char *val);`
  - `expand_shadow` (function, line 330) `int expand_shadow(const char *val, css_decl *dst, int cap);`
  - `interp_position` (function, line 331) `int interp_position(const char *v);`
  - `interp_boxsizing` (function, line 332) `int interp_boxsizing(const char *v);`
  - `interp_float` (function, line 333) `int interp_float(const char *v);`
  - `interp_clear` (function, line 334) `int interp_clear(const char *v);`
  - `interp_visibility` (function, line 335) `int interp_visibility(const char *v);`
  - `interp_overflow` (function, line 336) `int interp_overflow(const char *v);`
  - `expand_overflow` (function, line 337) `int expand_overflow(const char *val, css_decl *dst, int cap);`
  - `interp_cursor` (function, line 338) `int interp_cursor(const char *v);`
  - `interp_text_overflow` (function, line 339) `int interp_text_overflow(const char *v);`
  - `interp_word_break` (function, line 340) `int interp_word_break(const char *v);`
  - `interp_overflow_wrap` (function, line 341) `int interp_overflow_wrap(const char *v);`
  - `interp_border_collapse` (function, line 342) `int interp_border_collapse(const char *v);`
  - `interp_border_spacing` (function, line 343) `int interp_border_spacing(const char *v);`
  - `interp_empty_cells` (function, line 344) `int interp_empty_cells(const char *v);`
  - `interp_caption_side` (function, line 345) `int interp_caption_side(const char *v);`
  - `interp_table_layout` (function, line 346) `int interp_table_layout(const char *v);`
  - `interp_font_variant` (function, line 347) `int interp_font_variant(const char *v);`
  - `interp_hyphens` (function, line 348) `int interp_hyphens(const char *v);`
  - `interp_user_select` (function, line 349) `int interp_user_select(const char *v);`
  - `interp_caret_color` (function, line 350) `int interp_caret_color(const char *v);`
  - `interp_appearance` (function, line 351) `int interp_appearance(const char *v);`
  - `interp_pointer_events` (function, line 352) `int interp_pointer_events(const char *v);`
  - `interp_bg_repeat2` (function, line 353) `int interp_bg_repeat2(const char *v);`
  - `expand_background_layer` (function, line 354) `int expand_background_layer(const char *val, css_decl *dst, int cap);`
  - `expand_mask_geometry` (function, line 355) `int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap);`
  - `emit_mask_image` (function, line 356) `int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t...`
  - `interp_bg_size` (function, line 358) `int interp_bg_size(const char *v);`
  - `interp_bg_clip` (function, line 359) `int interp_bg_clip(const char *v);`
  - `interp_bg_origin` (function, line 360) `int interp_bg_origin(const char *v);`
  - `interp_bg_attachment` (function, line 361) `int interp_bg_attachment(const char *v);`
  - `interp_isolation` (function, line 362) `int interp_isolation(const char *v);`
  - `interp_contain` (function, line 363) `int interp_contain(const char *v);`
  - `interp_content_visibility` (function, line 364) `int interp_content_visibility(const char *v);`
  - `interp_image_rendering` (function, line 365) `int interp_image_rendering(const char *v);`
  - `interp_color_scheme` (function, line 366) `int interp_color_scheme(const char *v);`
  - `interp_accent_color` (function, line 367) `int interp_accent_color(const char *v);`
  - `interp_print_color_adjust` (function, line 368) `int interp_print_color_adjust(const char *v);`
  - `interp_forced_color_adjust` (function, line 369) `int interp_forced_color_adjust(const char *v);`
  - `interp_mix_blend_mode` (function, line 370) `int interp_mix_blend_mode(const char *v);`
  - `interp_object_pos` (function, line 371) `int interp_object_pos(const char *v);`
  - `interp_object_fit` (function, line 372) `int interp_object_fit(const char *v);`
  - `interp_list_style_pos` (function, line 373) `int interp_list_style_pos(const char *v);`
  - `interp_font_kerning` (function, line 374) `int interp_font_kerning(const char *v);`
  - `interp_text_rendering` (function, line 375) `int interp_text_rendering(const char *v);`
  - `interp_font_stretch` (function, line 376) `int interp_font_stretch(const char *v);`
  - `interp_resize` (function, line 377) `int interp_resize(const char *v);`
  - `interp_scroll_behavior` (function, line 378) `int interp_scroll_behavior(const char *v);`
  - `interp_touch_action` (function, line 379) `int interp_touch_action(const char *v);`
  - `interp_overscroll_behavior` (function, line 380) `int interp_overscroll_behavior(const char *v);`
  - `interp_backface_visibility` (function, line 381) `int interp_backface_visibility(const char *v);`
  - `interp_int` (function, line 382) `int interp_int(const char *v, int *out);`
  - `interp_border_style` (function, line 383) `int interp_border_style(const char *v);`
  - `interp_bwidth1` (function, line 384) `int interp_bwidth1(const char *v);`
  - `interp_time_ms` (function, line 385) `int interp_time_ms(const char *v);`
  - `expand_border_radius` (function, line 386) `int expand_border_radius(const char *val, css_decl *dst, int cap);`
  - `emit_radius_corner` (function, line 387) `int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val);`
  - `interp_bw_tok` (function, line 388) `int interp_bw_tok(const char *t, int *o);`
  - `interp_bs_tok` (function, line 389) `int interp_bs_tok(const char *t, int *o);`
  - `interp_border_color` (function, line 390) `int interp_border_color(const char *v);`
  - `interp_bc_tok` (function, line 391) `int interp_bc_tok(const char *t, int *o);`
  - `expand_quad` (function, line 392) `int expand_quad(const char *val, int slot_top, tok_interp f, css_decl *dst, int cap);`
  - `expand_border_shorthand` (function, line 393) `int expand_border_shorthand(const char *val, int mask, css_decl *dst, int cap);`
  - `interp_outline_style` (function, line 394) `int interp_outline_style(const char *v);`
  - `expand_outline` (function, line 395) `int expand_outline(const char *val, css_decl *dst, int cap);`
  - `interp_column_count` (function, line 396) `int interp_column_count(const char *v);`
  - `interp_column_width` (function, line 397) `int interp_column_width(const char *v);`
  - `expand_columns` (function, line 398) `int expand_columns(const char *val, css_decl *dst, int cap);`
  - `expand_flex_flow` (function, line 399) `int expand_flex_flow(const char *val, css_decl *dst, int cap);`
  - `expand_column_rule` (function, line 400) `int expand_column_rule(const char *val, css_decl *dst, int cap);`
  - `first_comma_item` (function, line 401) `void first_comma_item(const char *val, char *buf, size_t cap);`
  - `anim_easing_iv` (function, line 402) `int anim_easing_iv(const char *tok);`
  - `expand_animation` (function, line 403) `int expand_animation(const char *val, css_decl *dst, int cap);`
  - `expand_transition` (function, line 404) `int expand_transition(const char *val, css_decl *dst, int cap);`
  - `expand_filter` (function, line 405) `int expand_filter(const char *val, css_decl *dst, int cap);`
  - `expand_backdrop_filter` (function, line 406) `int expand_backdrop_filter(const char *val, css_decl *dst, int cap);`
  - `expand_bg_position` (function, line 407) `int expand_bg_position(const char *val, css_decl *dst, int cap);`
  - `expand_bg_size` (function, line 408) `int expand_bg_size(const char *val, css_decl *dst, int cap);`
  - `expand_counter_decls` (function, line 409) `int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX]...`
  - `expand_content` (function, line 412) `int expand_content(const char *decl, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent...`
  - `expand_grid_areas` (function, line 414) `int expand_grid_areas(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent...`
  - `expand_grid_line` (function, line 417) `int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end);`
  - `expand_grid_area` (function, line 418) `int expand_grid_area(const char *val, css_decl *dst, int cap);`
  - `expand_grid_template` (function, line 419) `int expand_grid_template(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent...`
  - `expand_box_shadow` (function, line 422) `int expand_box_shadow(const char *val, css_decl *dst, int cap);`
  - `interp_flex_factor` (function, line 423) `int interp_flex_factor(const char *v);`
  - `interp_flex_basis` (function, line 424) `int interp_flex_basis(const char *v, int *out);`
  - `expand_flex` (function, line 425) `int expand_flex(const char *val, css_decl *dst, int cap);`
  - `interp_align_kw` (function, line 426) `int interp_align_kw(const char *v, int allow_auto, int allow_dist);`
  - `interp_flex_direction` (function, line 427) `int interp_flex_direction(const char *v);`
  - `interp_box_orient` (function, line 428) `int interp_box_orient(const char *v);`
  - `interp_flex_pack` (function, line 429) `int interp_flex_pack(const char *v);`
  - `interp_flex_line_pack` (function, line 430) `int interp_flex_line_pack(const char *v);`
  - `interp_flex_wrap` (function, line 431) `int interp_flex_wrap(const char *v);`
  - `interp_grid_flow` (function, line 432) `int interp_grid_flow(const char *v);`
  - `copy_trim` (function, line 433) `size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap);`
  - `strip_important` (function, line 434) `int strip_important(char *val);`
  - `has_double_dash` (function, line 435) `int has_double_dash(const char *p, size_t n);`
  - `selector_matches_root` (function, line 436) `int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m, const char *root_scope);`
  - `selector_is_root_scoped` (function, line 438) `int selector_is_root_scoped(const char *s, size_t a, size_t b, const char *root_scope);`
  - `expand_transform` (function, line 440) `int expand_transform(const char *val, css_decl *dst, int cap);`
  - `expand_transform_origin` (function, line 441) `int expand_transform_origin(const char *val, css_decl *dst, int cap);`
  - `expand_gap` (function, line 442) `int expand_gap(const char *val, css_decl *dst, int cap);`
  - `expand_place` (function, line 443) `int expand_place(const char *prop, const char *val, css_decl *dst, int cap);`
  - `expand_clip` (function, line 444) `int expand_clip(const char *val, css_decl *dst, int cap);`
  - `expand_clip_path` (function, line 445) `int expand_clip_path(const char *val, css_decl *dst, int cap);`
  - `font_list_alias` (function, line 446) `void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap);`
  - `expand_fontfamily` (function, line 447) `int expand_fontfamily(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent...`
  - `expand_font` (function, line 450) `int expand_font(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t...`
  - `interpret_prop` (function, line 453) `int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t...`
  - `drop_record` (function, line 457) `void drop_record(css_drop_log *log, const char *prop, const char *val, int cause);`
  - `raw_add` (function, line 458) `int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl);`
  - `interpret_decls` (function, line 459) `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap, const cvr_scope *vs, css_sheet *rawsh...`
  - `sel_list_comma` (function, line 464) `size_t sel_list_comma(const char *s, size_t i, size_t end);`
  - `cq_holds` (function, line 465) `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope);`
  - `collect_custom_props_scoped` (function, line 466) `void collect_custom_props_scoped(const char *s, size_t start, size_t end, const css_media *m, const char...`
  - `parse_block` (function, line 469) `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end, const css_media *media, int depth...`
  - `css_media_height` (function, line 471) `int css_media_height(const css_media *m);`
  - `strip_comments` (function, line 474) `char *strip_comments(const char *text, size_t len, size_t *outlen);`
  - `len_rebase` (function, line 475) `char *len_rebase(const char *s, size_t n, const len_rebase_ctx *c, size_t *outlen);`
  - `apply_decl` (function, line 476) `void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv, const css_decl *d, int spec, int layer...`
  - `computed_font_size` (function, line 481) `double computed_font_size(const css_style *o, const css_element *el);`
  - `FREEDOM_CSS_INTERNAL_H` (macro, line 7) `#define FREEDOM_CSS_INTERNAL_H`
  - `CSS_INIT_SELS` (macro, line 53) `#define CSS_INIT_SELS`
  - `CSS_INIT_DECLS` (macro, line 54) `#define CSS_INIT_DECLS`
  - `CSS_DECL_SLOTS_MIN` (macro, line 69) `#define CSS_DECL_SLOTS_MIN`
  - `CSS_INIT_RULES` (macro, line 70) `#define CSS_INIT_RULES`
  - `CSS_SELS_PER_GROUP` (macro, line 71) `#define CSS_SELS_PER_GROUP`
  - `CSS_INLINE_DECLS` (macro, line 72) `#define CSS_INLINE_DECLS`
  - `P_META_CUSTOM` (macro, line 85) `#define P_META_CUSTOM`
  - `P_META_VARSRC` (macro, line 86) `#define P_META_VARSRC`
  - `P_META_CQSRC` (macro, line 90) `#define P_META_CQSRC`
  - `CSS_MAX_RAW` (macro, line 93) `#define CSS_MAX_RAW`
  - `CSS_MAX_FONT_FACES` (macro, line 178) `#define CSS_MAX_FONT_FACES`
  - `CSS_WIDE_RESET` (macro, line 202) `#define CSS_WIDE_RESET`
  - `AUTO_REJECT` (macro, line 221) `#define AUTO_REJECT`
  - `AUTO_VALUE` (macro, line 222) `#define AUTO_VALUE`
  - `AUTO_RESET` (macro, line 223) `#define AUTO_RESET`
  - `AUTO_RESET_NONE` (macro, line 224) `#define AUTO_RESET_NONE`
  - `CSS_ANIM_ITERS_FINITE_MAX` (macro, line 229) `#define CSS_ANIM_ITERS_FINITE_MAX`
  - `CSS_ATTR_MARK` (macro, line 239) `#define CSS_ATTR_MARK`
  - `CSS_ATTR_SEP` (macro, line 240) `#define CSS_ATTR_SEP`
  - `CSS_MAX_CQ` (macro, line 252) `#define CSS_MAX_CQ`
  - `CSS_CQ_TEXT_MAX` (macro, line 253) `#define CSS_CQ_TEXT_MAX`
  - `CSS_MEDIA_MAX_DEPTH` (macro, line 257) `#define CSS_MEDIA_MAX_DEPTH`
  - `CSS_VAR_POOL` (macro, line 281) `#define CSS_VAR_POOL`
- Depends on: `include/css.h`, `include/css_atrule.h`, `include/css_box.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_gradient.h`, `include/css_index.h`, `include/css_length.h`, `include/css_mask.h`, `include/css_mq.h`, `include/css_nest.h`, `include/css_select.h`, `include/css_text.h`, `include/css_values.h`, `include/css_vars.h`, `include/flex_layout.h`, `include/interp.h`, `include/webfont.h`
- Imported by: `src/css.c`, `src/css_cascade.c`, `src/css_dispatch.c`, `src/css_expand.c`, `src/css_expand_fx.c`, `src/css_rebase.c`

## src/css_length.c
- Doc: cl_unit_eq: ASCII case-insensitive compare of a possibly-unterminated unit slice against a...
- Layer: utility
- Language: c
- Symbols:
  - `know` (function, line 7) `* this module cannot know (real font metrics, the viewport) arrives through
 * cl_ctx rather than...`
  - `cl_unit_eq` (function, line 30) `static int cl_unit_eq(const char *unit, size_t len, const char *lit)`
  - `cl_font_size` (function, line 56) `static double cl_font_size(const cl_ctx *ctx)`
  - `cl_root_font_size` (function, line 60) `static double cl_root_font_size(const cl_ctx *ctx)`
  - `cl_metric_or` (function, line 67) `static double cl_metric_or(double measured, double ratio, const cl_ctx *ctx)`
  - `cl_viewport_scale` (function, line 80) `static int cl_viewport_scale(const char *u, size_t len, const cl_ctx *ctx, double *per)`
  - `cl_ctx_initial` (function, line 100) `cl_ctx cl_ctx_initial(void)`
  - `cl_unit_scale` (function, line 117) `cl_status cl_unit_scale(const char *unit, size_t unit_len,
                        const cl_ctx *...`
  - `cl_is_length_unit` (function, line 167) `int cl_is_length_unit(const char *unit, size_t unit_len)`
  - `cl_unit_is_font_relative` (function, line 174) `int cl_unit_is_font_relative(const char *unit, size_t unit_len)`
  - `cl_em_refit` (function, line 219) `double cl_em_refit(double px, double em, double from_font_size, double font_size)`
  - `cl_parse_number` (function, line 233) `static int cl_parse_number(const char **pp, const char *end, double *out)`
  - `cl_number` (function, line 292) `int cl_number(const char *s, double *out, const char **endp)`
  - `cl_resolve_core` (function, line 309) `static cl_status cl_resolve_core(const char *value, const cl_ctx *ctx, cl_lp *out)`
  - `cl_resolve` (function, line 377) `cl_status cl_resolve(const char *value, const cl_ctx *ctx, double *out_px)`
  - `cl_resolve_lp` (function, line 391) `cl_status cl_resolve_lp(const char *value, const cl_ctx *ctx, cl_lp *out)`
  - `cl_lp_used` (function, line 395) `double cl_lp_used(cl_lp lp, double basis)`
  - `cq_ident_ch` (function, line 404) `static int cq_ident_ch(char c)`
  - `cq_unit` (function, line 411) `static int cq_unit(const char *s, size_t n)`
  - `cq_format_px` (function, line 425) `static size_t cq_format_px(double v, char *buf)`
  - `cq_scan` (function, line 452) `static size_t cq_scan(const char *s, double w, double h, char *out, size_t cap, int *found)`
  - `cl_cq_rewrite` (function, line 509) `size_t cl_cq_rewrite(const char *s, double w, double h, double fw, double fh,
                   ...`
  - `cl_has_cq_units` (function, line 518) `int cl_has_cq_units(const char *s)`
  - `CL_PX_PER_IN` (macro, line 21) `#define CL_PX_PER_IN`
  - `CQ_PUT` (macro, line 455) `#define CQ_PUT(c)`
- Depends on: `include/css.h`, `include/css_length.h`

## src/css_mask.c
- Doc: A layer token can be a whole url(...) (a data: SVG icon is routinely 400-900 bytes): the token...
- Layer: utility
- Language: c
- Symbols:
  - `ieq` (function, line 13) `static int ieq(const char *a, const char *b)`
  - `cm_is_mask_prop` (function, line 19) `int cm_is_mask_prop(const char *prop)`
  - `cm_encode_layer` (function, line 26) `void cm_encode_layer(const cm_layer *l, int *meta, int *alphas, int *poss)`
  - `cm_decode_layer` (function, line 47) `void cm_decode_layer(int meta, int alphas, int poss, cm_layer *out)`
  - `split` (function, line 65) `static int split(const char *s, int comma, char (*out)[CM_TOK_MAX], int max)`
  - `composite_word` (function, line 92) `static int composite_word(const char *t, int webkit)`
  - `clip_word` (function, line 106) `static int clip_word(const char *t)`
  - `image_layer` (function, line 114) `static int image_layer(const char *tok, cm_layer *l)`
  - `emit_layers` (function, line 132) `static int emit_layers(css_decl *dst, int cap, int shorthand, const char *val)`
  - `cm_expand` (function, line 201) `int cm_expand(const char *prop, const char *val, css_decl *dst, int cap, int webkit_vocab)`
  - `CM_TOK_MAX` (macro, line 10) `#define CM_TOK_MAX`
  - `CM_MAX_TOKS` (macro, line 11) `#define CM_MAX_TOKS`
- Depends on: `include/css_gradient.h`, `include/css_mask.h`


Next: [KB_src_p4.md](KB_src_p4.md)
