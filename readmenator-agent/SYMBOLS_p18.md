# Symbols (page 18 of 42)
Previous: [SYMBOLS_p17.md](SYMBOLS_p17.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `put_len` | function | `src/css_computed.c:37` | `static size_t put_len(char *out, size_t cap, int v, const char *unset_text)` |
| `put_lp` | function | `src/css_computed.c:43` | `static size_t put_lp(char *out, size_t cap, int v, int pm, const char *unset_text)` |
| `put_rgb` | function | `src/css_computed.c:26` | `static size_t put_rgb(char *out, size_t cap, int rgb, int alpha_pct)` |
| `put_size` | function | `src/css_computed.c:292` | `static size_t put_size(char *out, size_t cap, int v, int pm)` |
| `putf` | function | `src/css_computed.c:17` | `static size_t putf(char *out, size_t cap, const char *fmt, ...)` |
| `AT` | macro | `src/css_computed_more.c:45` | `#define AT(f)` |
| `IS` | macro | `src/css_computed_more.c:235` | `#define IS(x)` |
| `__attribute__` | function | `src/css_computed_more.c:19` | `__attribute__((format(printf, 2, 3))) static void add(wr *w, const char *fmt, ...)` |
| `at` | function | `src/css_computed_more.c:110` | `static int at(const css_style *s, size_t off)` |
| `background_image` | function | `src/css_computed_more.c:175` | `static void background_image(const css_style *s, wr *w)` |
| `box_shadow` | function | `src/css_computed_more.c:152` | `static void box_shadow(const css_style *s, wr *w)` |
| `ccm_matrix` | function | `src/css_computed_more.c:132` | `size_t ccm_matrix(char *out, size_t cap, const cmo_vals *v, double bw, double bh)` |
| `ccm_more` | function | `src/css_computed_more.c:291` | `size_t ccm_more(const ccm_input *in, const char *prop, char *out, size_t cap)` |
| `colour` | function | `src/css_computed_more.c:33` | `static void colour(wr *w, int c)` |
| `filter` | function | `src/css_computed_more.c:160` | `static void filter(const css_style *s, wr *w)` |
| `flow_relative` | function | `src/css_computed_more.c:205` | `static int flow_relative(const ccm_input *in, const char *prop, char *out, size_t cap, size_t *n)` |
| `kw` | struct | `src/css_computed_more.c:44` | `` |
| `lp` | function | `src/css_computed_more.c:113` | `static void lp(wr *w, int px, int pm)` |
| `neg` | function | `src/css_computed_more.c:30` | `static int neg(int v)` |
| `shadow_layer` | function | `src/css_computed_more.c:146` | `static void shadow_layer(wr *w, int c, const int v[4], int inset)` |
| `special` | function | `src/css_computed_more.c:233` | `static int special(const ccm_input *in, const char *p, wr *w)` |
| `text_colour` | function | `src/css_computed_more.c:39` | `static int text_colour(const ccm_input *in)` |
| `tracks` | function | `src/css_computed_more.c:197` | `static void tracks(wr *w, int n, const int *t)` |
| `transform` | function | `src/css_computed_more.c:121` | `static void transform(const ccm_input *in, wr *w)` |
| `wr` | struct | `src/css_computed_more.c:17` | `` |
| `CNT_FIELD_SEP` | macro | `src/css_counter.c:14` | `#define CNT_FIELD_SEP` |
| `CNT_ITEM_END` | macro | `src/css_counter.c:13` | `#define CNT_ITEM_END` |
| `CNT_SEQ_MARK` | macro | `src/css_counter.c:12` | `#define CNT_SEQ_MARK` |
| `CNT_STR_MAX` | macro | `src/css_counter.c:16` | `#define CNT_STR_MAX` |
| `CNT_VALUE_LIMIT` | macro | `src/css_counter.c:15` | `#define CNT_VALUE_LIMIT` |
| `QS` | macro | `src/css_counter.c:469` | `#define QS` |
| `Q_9D` | macro | `src/css_counter.c:477` | `#define Q_9D` |
| `Q_9S` | macro | `src/css_counter.c:478` | `#define Q_9S` |
| `Q_A` | macro | `src/css_counter.c:473` | `#define Q_A` |
| `Q_D` | macro | `src/css_counter.c:470` | `#define Q_D` |
| `Q_G` | macro | `src/css_counter.c:472` | `#define Q_G` |
| `Q_L9` | macro | `src/css_counter.c:476` | `#define Q_L9` |
| `Q_LD` | macro | `src/css_counter.c:474` | `#define Q_LD` |
| `Q_LS` | macro | `src/css_counter.c:475` | `#define Q_LS` |
| `Q_S` | macro | `src/css_counter.c:471` | `#define Q_S` |
| `ci_eq` | function | `src/css_counter.c:34` | `static int ci_eq(const char *a, const char *b)` |
| `clampv` | function | `src/css_counter.c:393` | `static int clampv(long v)` |
| `cnt_format` | function | `src/css_counter.c:120` | `size_t cnt_format(int style, long value, char *out, size_t cap)` |
| `cnt_hash` | function | `src/css_counter.c:18` | `unsigned cnt_hash(const char *name, size_t len)` |
| `cnt_increment` | function | `src/css_counter.c:410` | `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n)` |
| `cnt_inst` | struct | `src/css_counter.c:375` | `` |
| `cnt_is_marker` | function | `src/css_counter.c:272` | `int cnt_is_marker(const char *s)` |
| `cnt_leave` | function | `src/css_counter.c:439` | `void cnt_leave(cnt_state *s, int depth)` |
| `cnt_parse_content` | function | `src/css_counter.c:299` | `int cnt_parse_content(const char *val, char *out, size_t cap)` |
| `cnt_parse_decls` | function | `src/css_counter.c:59` | `int cnt_parse_decls(const char *val, int dflt, cnt_decl out[CNT_MAX_DECL])` |
| `cnt_parse_quotes` | function | `src/css_counter.c:444` | `int cnt_parse_quotes(const char *val, char *out, size_t cap)` |
| `cnt_quotes` | function | `src/css_counter.c:505` | `void cnt_quotes(cnt_state *s, const char *quotes, const char *lang, size_t lang_len)` |
| `cnt_reset` | function | `src/css_counter.c:397` | `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n)` |
| `cnt_resolve` | function | `src/css_counter.c:527` | `size_t cnt_resolve(cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx,                ...` |
| `cnt_set` | function | `src/css_counter.c:425` | `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n)` |
| `cnt_state` | struct | `src/css_counter.c:377` | `` |
| `cnt_state_free` | function | `src/css_counter.c:385` | `void cnt_state_free(cnt_state *s)` |
| `cnt_state_new` | function | `src/css_counter.c:384` | `cnt_state *cnt_state_new(void)` |
| `has_counter_fn` | function | `src/css_counter.c:289` | `static int has_counter_fn(const char *v)` |
| `has_quote_kw` | function | `src/css_counter.c:277` | `static int has_quote_kw(const char *v)` |
| `is_ident_char` | function | `src/css_counter.c:32` | `static int is_ident_char(unsigned char c)` |
| `is_ident_start` | function | `src/css_counter.c:29` | `static int is_ident_start(unsigned char c)` |
| `is_ws` | function | `src/css_counter.c:27` | `static int is_ws(char c)` |
| `lang_quotes` | function | `src/css_counter.c:494` | `static const char *lang_quotes(const char *lang, size_t len)` |
| `put` | function | `src/css_counter.c:102` | `static size_t put(char *out, size_t cap, size_t o, const char *s)` |
| `read_string` | function | `src/css_counter.c:201` | `static const char *read_string(const char *p, char *dst, size_t cap)` |
| `sink` | struct | `src/css_counter.c:190` | `` |
| `sk_char` | function | `src/css_counter.c:192` | `static void sk_char(sink *k, char c)` |
| `sk_quote` | function | `src/css_counter.c:515` | `static void sk_quote(sink *k, const cnt_state *s, int depth, int closing)` |
| `sk_str` | function | `src/css_counter.c:196` | `static void sk_str(sink *k, const char *s)` |
| `split_args` | function | `src/css_counter.c:238` | `static int split_args(const char *a, const char *b, char (*f)[CNT_STR_MAX], int max)` |
| `style_of` | function | `src/css_counter.c:174` | `static int style_of(const char *name)` |
| `top_of` | function | `src/css_counter.c:387` | `static cnt_inst *top_of(cnt_state *s, unsigned name)` |
| `utf8_put` | function | `src/css_counter.c:107` | `static void utf8_put(char *buf, unsigned cp)` |
| `valid_name` | function | `src/css_counter.c:45` | `static int valid_name(const char *s, size_t n)` |
| `drop_copy_text` | function | `src/css_dispatch.c:944` | `static void drop_copy_text(char *dst, size_t cap, const char *src)` |
| `drop_record` | function | `src/css_dispatch.c:963` | `void drop_record(css_drop_log *log, const char *prop, const char *val, int cause)` |
| `emit_scroll_side` | function | `src/css_dispatch.c:41` | `static int emit_scroll_side(css_decl *dst, int cap, int slot, const char *v, int padding)` |
| `final_layer_color` | function | `src/css_dispatch.c:103` | `static void final_layer_color(const char *whole, css_decl *dst, int n,                           ...` |
| `here` | function | `src/css_dispatch.c:662` | `* servers have no form here (fail closed). */ int o = csel_ci_eq(val, "none") ? CSS_SVG_PAINT_NONE : interp_color(val);` |
| `interpret_prop` | function | `src/css_dispatch.c:1054` | `int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap,                    ...` |
| `interpret_prop_dispatch` | function | `src/css_dispatch.c:116` | `static int interpret_prop_dispatch(const char *prop, const char *val, css_decl *dst, int cap,    ...` |
| `interpret_prop_value` | function | `src/css_dispatch.c:909` | `static int interpret_prop_value(const char *prop, const char *val, css_decl *dst, int cap,       ...` |
| `last_comma_item` | function | `src/css_dispatch.c:84` | `static const char *last_comma_item(const char *v)` |
| `raw_add` | function | `src/css_dispatch.c:989` | `int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl)` |
| `sentinel` | function | `src/css_dispatch.c:449` | `* cascade carries as the currentColor sentinel (in `color` the two are the * same thing);` |
| `settle_wide` | function | `src/css_dispatch.c:884` | `static void settle_wide(const char *val, css_decl *d, int n)` |
| `slots` | function | `src/css_dispatch.c:306` | `* expand to several slots (border / box-shadow / outline / flex). */ if (strcmp(prop, "top") == 0) return...` |
| `url` | function | `src/css_dispatch.c:1012` | `* Strings and unquoted url()s are copied as they are. */ static size_t space_tokens(const char *v...` |
| `wide_claim` | function | `src/css_dispatch.c:843` | `static int wide_claim(const char *prop, css_decl *dst, int cap,                       char (*urlt...` |
| `written` | function | `src/css_dispatch.c:49` | `* sides must parse or nothing is written (a shorthand is atomic). */ static int expand_scroll_box...` |
| `axis` | function | `src/css_expand.c:458` | `* bare center displaces it to the free axis (`center right` = x:right, y:center).  * Any other co...` |
| `blur` | function | `src/css_expand.c:407` | `* The painter consumes only blur(Npx), but ONE value owns the slot, as with `filter`: * `none` or a valid list...` |
| `cap` | function | `src/css_expand.c:681` | `* string past the cap (emit_content): a conforming declaration must not * count as a discard just because an icon...` |
| `comma_item_len` | function | `src/css_expand.c:288` | `size_t comma_item_len(const char *val)` |
| `content_drop_alt` | function | `src/css_expand.c:740` | `static void content_drop_alt(char *v)` |
| `content_string_end` | function | `src/css_expand.c:730` | `static const char *content_string_end(const char *p)` |
| `emit_content` | function | `src/css_expand.c:614` | `static int emit_content(css_decl *dst, int cap, const char *str,                         char (*c...` |
| `emit_radius_corner` | function | `src/css_expand.c:49` | `int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val)` |
| `empty` | function | `src/css_expand.c:768` | `* the slot with an explicit empty (ival -1) instead of dropping, or a * lower-priority string would leak through and...` |
| `expand_backdrop_filter` | function | `src/css_expand.c:412` | `int expand_backdrop_filter(const char *val, css_decl *dst, int cap)` |
| `expand_bg_size` | function | `src/css_expand.c:574` | `int expand_bg_size(const char *val, css_decl *dst, int cap)` |
| `expand_column_rule` | function | `src/css_expand.c:236` | `int expand_column_rule(const char *val, css_decl *dst, int cap)` |
| `expand_columns` | function | `src/css_expand.c:183` | `int expand_columns(const char *val, css_decl *dst, int cap)` |
| `expand_content` | function | `src/css_expand.c:759` | `int expand_content(const char *decl, css_decl *dst, int cap,                           char (*con...` |
| `expand_content_attr` | function | `src/css_expand.c:626` | `static int expand_content_attr(const char *val, css_decl *dst, int cap,                          ...` |
| `expand_counter_decls` | function | `src/css_expand.c:712` | `int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap,              ...` |
| `expand_flex_flow` | function | `src/css_expand.c:214` | `int expand_flex_flow(const char *val, css_decl *dst, int cap)` |
| `expand_grid_area` | function | `src/css_expand.c:889` | `int expand_grid_area(const char *val, css_decl *dst, int cap)` |
| `expand_grid_area_lines` | function | `src/css_expand.c:848` | `static int expand_grid_area_lines(const char *val, css_decl *dst, int cap)` |
| `expand_grid_areas` | function | `src/css_expand.c:821` | `int expand_grid_areas(const char *val, css_decl *dst, int cap,                              char ...` |
| `expand_grid_line` | function | `src/css_expand.c:880` | `int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end)` |
| `expand_grid_names` | function | `src/css_expand.c:916` | `int expand_grid_names(const char *val, css_decl *dst, int cap, int n, int slot,                  ...` |
| `expand_grid_template` | function | `src/css_expand.c:945` | `int expand_grid_template(const char *val, css_decl *dst, int cap,                                ...` |
| `expand_outline` | function | `src/css_expand.c:134` | `int expand_outline(const char *val, css_decl *dst, int cap)` |
| `filter_paren_body` | function | `src/css_expand.c:277` | `static const char *filter_paren_body(char *tok, const char *fn, size_t fnlen)` |
| `first_comma_item` | function | `src/css_expand.c:307` | `void first_comma_item(const char *val, char *buf, size_t cap)` |
| `interp_bc_tok` | function | `src/css_expand.c:62` | `int interp_bc_tok(const char *t, int *o)` |
| `interp_border_color` | function | `src/css_expand.c:61` | `int interp_border_color(const char *v)` |
| `interp_bs_tok` | function | `src/css_expand.c:58` | `int interp_bs_tok(const char *t, int *o)` |
| `interp_bw_tok` | function | `src/css_expand.c:57` | `int interp_bw_tok(const char *t, int *o)` |
| `interp_bwidth1` | function | `src/css_expand.c:21` | `int interp_bwidth1(const char *v)` |
| `interp_column_count` | function | `src/css_expand.c:160` | `int interp_column_count(const char *v)` |
| `interp_column_width` | function | `src/css_expand.c:172` | `int interp_column_width(const char *v)` |
| `interp_filter_deg` | function | `src/css_expand.c:262` | `static int interp_filter_deg(const char *s)` |
| `interp_filter_pct` | function | `src/css_expand.c:248` | `static int interp_filter_pct(const char *s)` |
| `interp_outline_style` | function | `src/css_expand.c:129` | `int interp_outline_style(const char *v)` |
| `order` | function | `src/css_expand.c:372` | `* declaration order (dx, dy, optional blur >= 0);` |
| `LIST` | function | `src/css_expand_fx.c:633` | `* transform FUNCTION LIST (CSS Transforms 1 3). * * Contract: space-separated functions apply in order and compose...` |
| `box_shadow_layer` | function | `src/css_expand_fx.c:15` | `static int box_shadow_layer(const char *val, size_t len, int out[6])` |
| `column` | function | `src/css_expand_fx.c:116` | `* column (`flex: 1 1 0%`);` |
| `copy_trim` | function | `src/css_expand_fx.c:287` | `size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)` |
| `declaration` | function | `src/css_expand_fx.c:51` | `* invalid layer drops the whole declaration (fail closed). `none` is an explicit  * no-shadow. ur...` |
| `edges` | function | `src/css_expand_fx.c:1343` | `* clip edges (cb_clip_inset);` |
| `expand_clip_path` | function | `src/css_expand_fx.c:1344` | `int expand_clip_path(const char *val, css_decl *dst, int cap,                      char (*urltab)...` |
| `expand_flex` | function | `src/css_expand_fx.c:137` | `int expand_flex(const char *val, css_decl *dst, int cap)` |
| `expand_gap` | function | `src/css_expand_fx.c:1242` | `int expand_gap(const char *val, css_decl *dst, int cap)` |
| `expand_transform_list` | function | `src/css_expand_fx.c:992` | `* LISTS compose in order through expand_transform_list (CSS Transforms 1 3);` |
| `expand_transform_origin` | function | `src/css_expand_fx.c:1210` | `int expand_transform_origin(const char *val, css_decl *dst, int cap)` |
| `font_list_alias` | function | `src/css_expand_fx.c:1388` | `void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap)` |
| `font_list_norm` | function | `src/css_expand_fx.c:1422` | `static int font_list_norm(const char *val, char *out, size_t cap)` |
| `font_part` | function | `src/css_expand_fx.c:979` | `static void font_part(css_decl *d, const char *v)` |
| `function` | function | `src/css_expand_fx.c:996` | `* transform function (perspective/rotate3d/...), or unparseable syntax,  * rejects the WHOLE decl...` |
| `has_double_dash` | function | `src/css_expand_fx.c:353` | `int has_double_dash(const char *p, size_t n)` |
| `interp_align_kw` | function | `src/css_expand_fx.c:182` | `int interp_align_kw(const char *v, int allow_auto, int allow_dist)` |
| `interp_box_orient` | function | `src/css_expand_fx.c:224` | `int interp_box_orient(const char *v)` |
| `interp_flex_basis` | function | `src/css_expand_fx.c:103` | `int interp_flex_basis(const char *v, int *out)` |
| `interp_flex_direction` | function | `src/css_expand_fx.c:206` | `int interp_flex_direction(const char *v)` |
| `interp_flex_factor` | function | `src/css_expand_fx.c:93` | `int interp_flex_factor(const char *v)` |
| `interp_flex_line_pack` | function | `src/css_expand_fx.c:251` | `int interp_flex_line_pack(const char *v)` |
| `interp_flex_wrap` | function | `src/css_expand_fx.c:261` | `int interp_flex_wrap(const char *v)` |
| `interp_grid_flow` | function | `src/css_expand_fx.c:269` | `int interp_grid_flow(const char *v)` |
| `matrix` | function | `src/css_expand_fx.c:544` | `* * Contract: the matrix() branch's math, shared so the single-function and * list paths cannot disagree. Skew lands...` |
| `origin_component` | function | `src/css_expand_fx.c:1184` | `static int origin_component(const char *tok, int axis, int *out)` |
| `parse_angle_deg` | function | `src/css_expand_fx.c:989` | `* parse_angle_deg (any of deg/grad/rad/turn, fractional allowed, rounded to * whole degrees);` |
| `parse_matrix6` | function | `src/css_expand_fx.c:597` | `static int parse_matrix6(const char *p, size_t argn, double m6[6])` |
| `parse_numlist` | function | `src/css_expand_fx.c:574` | `static int parse_numlist(const char *p, size_t argn, double *m6, int count)` |
| `property` | function | `src/css_expand_fx.c:1301` | `* error drops the whole property (fail closed). */ int expand_clip(const char *val, css_decl *dst...` |
| `selector_matches_root` | function | `src/css_expand_fx.c:410` | `int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m,                 ...` |
| `shorthand` | function | `src/css_expand_fx.c:1266` | `* An uninterpretable token drops the whole shorthand (fail closed). */ int expand_place(const cha...` |
| `shorthand` | function | `src/css_expand_fx.c:1509` | `* generic bucket keeps the rest of the shorthand (same net effect as the  * font-family longhand ...` |
| `split_top_args` | function | `src/css_expand_fx.c:610` | `static int split_top_args(const char *s, size_t n, size_t *starts, size_t *stops,                ...` |
| `strip_important` | function | `src/css_expand_fx.c:306` | `int strip_important(char *val)` |
| `subject_may_be_root` | function | `src/css_expand_fx.c:362` | `static int subject_may_be_root(const char *s, size_t a, size_t b, const char *root_scope)` |
| `tr_decompose` | function | `src/css_expand_fx.c:551` | `int tr_decompose(const double m[6], int *tx, int *ty, int *rot,                         int *sx, ...` |
| `tr_mul` | function | `src/css_expand_fx.c:531` | `void tr_mul(double out[6], const double l[6], const double r[6])` |
| `translate3d` | function | `src/css_expand_fx.c:640` | `* translate3d()/translateZ() flatten to their 2D projection (a 2D engine  * renders z as nothing,...` |
| `translateX` | function | `src/css_expand_fx.c:985` | `* translateX()/translateY() offsets in px via interp_len (allow_auto=0 -- %, * viewport units and bare non-calc...` |
| `translateZ` | function | `src/css_expand_fx.c:994` | `* translateZ(), rotateX(0) and rotateY(0) emit the identity (with the stacking * context Firefox builds);` |
| `var` | function | `src/css_expand_fx.c:331` | `* cvr_resolve then substitutes var() references when a declaration's value is  * interpreted (par...` |
| `writing` | function | `src/css_expand_fx.c:1466` | `* Wide keywords claim BOTH slots without writing (inheritance then flows, as  * the tail does for...` |
| `CG_RAD_FLOOR` | macro | `src/css_gradient.c:878` | `#define CG_RAD_FLOOR` |
| `CG_RAD_PM_MAX` | macro | `src/css_gradient.c:710` | `#define CG_RAD_PM_MAX` |
| `CG_RAD_PX_MAX` | macro | `src/css_gradient.c:711` | `#define CG_RAD_PX_MAX` |
| `CG_RAD_TOKENS` | macro | `src/css_gradient.c:709` | `#define CG_RAD_TOKENS` |
| `CG_SQRT2` | macro | `src/css_gradient.c:879` | `#define CG_SQRT2` |
| `CSS_GRAD_STOPS_MAX` | function | `src/css_gradient.c:282` | `* CSS_GRAD_STOPS_MAX (stops past the cap are kept out unvalidated), or 0 when  * the gradient fai...` |
| `angle_turn` | function | `src/css_gradient.c:107` | `static int angle_turn(const char *p, double *turn, const char **end)` |
| `bg_layer_tokens_ok` | function | `src/css_gradient.c:585` | `static int bg_layer_tokens_ok(const char *s)` |
| `cg_dmax` | function | `src/css_gradient.c:882` | `static double cg_dmax(double a, double b)` |
| `cg_dmin` | function | `src/css_gradient.c:881` | `static double cg_dmin(double a, double b)` |
| `cg_expand_background` | function | `src/css_gradient.c:625` | `int cg_expand_background(const char *val, css_decl *dst, int cap,                              ch...` |
| `cg_first_url` | function | `src/css_gradient.c:508` | `int cg_first_url(const char *val, char *out, size_t outcap)` |
| `cg_parse_linear` | function | `src/css_gradient.c:921` | `int cg_parse_linear(const char *fn, int *angle, int colors[CSS_GRAD_STOPS_MAX], int positions[CSS...` |
| `cg_parse_num` | function | `src/css_gradient.c:13` | `static int cg_parse_num(const char *s, double *out, const char **endp)` |
| `cg_parse_radial_prelude` | function | `src/css_gradient.c:794` | `int cg_parse_radial_prelude(const char *seg, cg_radial *out)` |
| `cg_radial_geometry` | function | `src/css_gradient.c:884` | `void cg_radial_geometry(const cg_radial *r, double w, double h,                         double *c...` |
| `cg_radial_len_px` | function | `src/css_gradient.c:870` | `double cg_radial_len_px(int enc, double dim)` |
| `cg_wide_keyword` | function | `src/css_gradient.c:18` | `static int cg_wide_keyword(const char *v)` |
| `conic_prelude` | function | `src/css_gradient.c:128` | `static int conic_prelude(const char *seg, int *angle, cg_radial *at)` |
| `declaration` | function | `src/css_gradient.c:578` | `* declaration (fail closed);` |
| `downstream` | function | `src/css_gradient.c:532` | `* happens downstream (render_doc.c), gated by caps.images like an <img>. */ int cg_expand_bg_imag...` |
| `emit_gradient` | function | `src/css_gradient.c:394` | `static int emit_gradient(css_decl *dst, int cap, int angle, int nstops,                          ...` |
| `emit_radial_geom` | function | `src/css_gradient.c:515` | `static int emit_radial_geom(css_decl *dst, int cap, const cg_radial *r)` |
| `find_gradient_call` | function | `src/css_gradient.c:77` | `static int find_gradient_call(const char *v, const char *fn, size_t *start,                      ...` |
| `find_radial_gradient` | function | `src/css_gradient.c:470` | `static int find_radial_gradient(const char *v, size_t *start, size_t *end,                       ...` |
| `grad_stop_pos` | function | `src/css_gradient.c:230` | `static int grad_stop_pos(const char *pp, int conic, const char **endp)` |
| `gradient` | function | `src/css_gradient.c:28` | `* or fewer than 2 stops drop the gradient (and, for the `background` shorthand,  * the whole decl...` |
| `pool` | function | `src/css_gradient.c:528` | `* pool (gradient explicitly reset);` |
| `rad_ieq` | function | `src/css_gradient.c:713` | `static int rad_ieq(const char *a, const char *b)` |
| `rad_is_len_start` | function | `src/css_gradient.c:751` | `static int rad_is_len_start(const char *t)` |
| `rad_len` | function | `src/css_gradient.c:721` | `static int rad_len(const char *tok, int *enc)` |
| `rad_parse_position` | function | `src/css_gradient.c:765` | `static int rad_parse_position(char (*tok)[CSS_VAL_TOK_MAX], int n, int *cx, int *cy)` |
| `rad_pos_kw` | function | `src/css_gradient.c:756` | `static int rad_pos_kw(const char *t, int *axis)` |
| `rad_pos_len` | function | `src/css_gradient.c:743` | `static int rad_pos_len(const char *tok, int *enc)` |
| `sRGB` | function | `src/css_gradient.c:174` | `* sRGB (spec/css_gradient.md §3b). */ static int strip_interp(char *seg)` |
| `settle_positions` | function | `src/css_gradient.c:254` | `static void settle_positions(int *pos, int n)` |
| `HAS_MAX_NODES` | macro | `src/css_has.c:13` | `#define HAS_MAX_NODES` |
| `attr` | function | `src/css_has.c:56` | `static const char *attr(node_ref n, const char *name, size_t *len)` |
| `cch_state_bits` | function | `src/css_has.c:24` | `unsigned cch_state_bits(const cch_state *s, const void *dom_node)` |
| `chain_ok` | function | `src/css_has.c:179` | `static int chain_ok(const css_sel *sel, int idx, node_ref n, node_ref anchor, int *budget)` |
| `compound_ok` | function | `src/css_has.c:138` | `static int compound_ok(const css_sel *sel, const css_sub_sel *sub, node_ref n, int *budget)` |
| `covers` | function | `src/css_has.c:18` | `static int covers(node_ref e, const void *el)` |
| `csel_has_matches` | function | `src/css_has.c:213` | `int csel_has_matches(const css_sel *sel, const css_pseudo_match *pm, const void *dom_node)` |
| `csel_node_state` | function | `src/css_has.c:35` | `unsigned csel_node_state(const void *dom_node)` |
| `has_class` | function | `src/css_has.c:124` | `static int has_class(const char *list, size_t len, const char *cls)` |
| `is_edge` | function | `src/css_has.c:67` | `static int is_edge(node_ref n, int forward, int of_type)` |
| `is_element` | function | `src/css_has.c:41` | `static int is_element(node_ref n)` |
| `kept_attr` | function | `src/css_has.c:49` | `static const char *kept_attr(lxb_dom_attr_t *a, size_t *len)` |
| `local_name` | function | `src/css_has.c:62` | `static const char *local_name(node_ref n, size_t *len)` |
| `name_is` | function | `src/css_has.c:73` | `static int name_is(node_ref n, const char *const *names)` |
| `nested_ok` | function | `src/css_has.c:166` | `static int nested_ok(const css_sel *sel, int idx, node_ref n, int *budget)` |
| `next_in` | function | `src/css_has.c:199` | `static node_ref next_in(node_ref n, node_ref top, int descend)` |
| `node_pseudo` | function | `src/css_has.c:81` | `static int node_pseudo(int kind, node_ref n)` |
| `sibling` | function | `src/css_has.c:43` | `static node_ref sibling(node_ref n, int forward)` |
| `subtree_has` | function | `src/css_has.c:205` | `static int subtree_has(const css_sel *sel, int idx, node_ref top, node_ref anchor, int deep, int ...` |
| `abs_ok` | function | `src/css_import.c:353` | `static int abs_ok(const char *u)` |
| `ci_balanced` | function | `src/css_import.c:251` | `int ci_balanced(const char *css, size_t len)` |
| `ci_link_media` | function | `src/css_import.c:220` | `int ci_link_media(const char *m, size_t len, char *out, size_t cap)` |
| `ci_rebase_urls` | function | `src/css_import.c:359` | `int ci_rebase_urls(const char *css, size_t len, const char *base,                    ci_resolve_f...` |
| `ci_repair_braces` | function | `src/css_import.c:274` | `int ci_repair_braces(char *css, size_t len, size_t *missing)` |
| `ci_scan` | function | `src/css_import.c:156` | `size_t ci_scan(const char *css, size_t len, ci_import *out, size_t cap)` |
| `ci_wrap` | function | `src/css_import.c:194` | `int ci_wrap(const ci_import *im, char *open, size_t ocap, char *close, size_t ccap)` |
| `copy_trim` | function | `src/css_import.c:53` | `static int copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)` |
| `has_scheme` | function | `src/css_import.c:306` | `static int has_scheme(const char *r)` |
| `is_ident_ch` | function | `src/css_import.c:299` | `static int is_ident_ch(char c)` |
| `is_ident_char` | function | `src/css_import.c:21` | `static int is_ident_char(char c)` |
| `is_ws` | function | `src/css_import.c:8` | `static int is_ws(char c)` |
| `kw_at` | function | `src/css_import.c:13` | `static int kw_at(const char *s, size_t i, size_t e, const char *kw)` |
| `lower` | function | `src/css_import.c:10` | `static char lower(char c)` |
| `match_paren` | function | `src/css_import.c:79` | `static size_t match_paren(const char *s, size_t i, size_t e)` |
| `parse_prelude` | function | `src/css_import.c:97` | `static int parse_prelude(const char *s, size_t a, size_t b, ci_import *im)` |
| `read_string` | function | `src/css_import.c:64` | `static size_t read_string(const char *s, size_t a, size_t e, char *dst, size_t cap)` |
| `skip_ws` | function | `src/css_import.c:27` | `static size_t skip_ws(const char *s, size_t i, size_t e)` |
| `url_arg` | function | `src/css_import.c:322` | `static int url_arg(const char *s, size_t a, size_t e, char *ref, size_t cap, size_t *end)` |
| `add_bucket` | function | `src/css_index.c:112` | `static void add_bucket(const cix_index *idx, uint64_t k, cix_run *runs, size_t *nr)` |
| `build` | function | `src/css_index.c:47` | `static void build(const css_sel *arr, css_sel *const *ptrs, size_t n, cix_index *idx)` |
| `cix_build` | function | `src/css_index.c:174` | `void cix_build(const css_sel *sels, size_t n, cix_index *idx)` |
| `cix_build_ptrs` | function | `src/css_index.c:176` | `void cix_build_ptrs(css_sel *const *sels, size_t n, cix_index *idx)` |
| `cix_candidates` | function | `src/css_index.c:135` | `size_t cix_candidates(const cix_index *idx, const css_element *el,                       uint32_t...` |
| `cix_free` | function | `src/css_index.c:40` | `void cix_free(cix_index *idx)` |
| `cix_run` | struct | `src/css_index.c:96` | `` |
| `entry_cmp` | function | `src/css_index.c:34` | `static int entry_cmp(const void *a, const void *b)` |
| `key_of` | function | `src/css_index.c:11` | `static uint64_t key_of(int kind, const char *s, size_t n, int lower)` |
| `key_of_token` | function | `src/css_index.c:26` | `static uint64_t key_of_token(int kind, const char *tok)` |
| `lower_bound` | function | `src/css_index.c:84` | `static size_t lower_bound(const cix_index *idx, uint64_t k)` |
| `push` | function | `src/css_index.c:120` | `static int push(uint32_t **buf, size_t *cap, size_t *n, uint32_t v)` |
| `rejected` | function | `src/css_index.c:102` | `static int rejected(const cix_entry *e, const css_element *el)` |
| `skip_rejected` | function | `src/css_index.c:108` | `static void skip_rejected(cix_run *r, const css_element *el)` |
| `AUTO_REJECT` | macro | `src/css_internal.h:204` | `#define AUTO_REJECT` |
| `AUTO_RESET` | macro | `src/css_internal.h:206` | `#define AUTO_RESET` |
| `AUTO_RESET_NONE` | macro | `src/css_internal.h:207` | `#define AUTO_RESET_NONE` |
| `AUTO_VALUE` | macro | `src/css_internal.h:205` | `#define AUTO_VALUE` |
| `CSS_ANIM_ITERS_FINITE_MAX` | macro | `src/css_internal.h:212` | `#define CSS_ANIM_ITERS_FINITE_MAX` |
| `CSS_ATTR_MARK` | macro | `src/css_internal.h:222` | `#define CSS_ATTR_MARK` |
| `CSS_ATTR_SEP` | macro | `src/css_internal.h:223` | `#define CSS_ATTR_SEP` |
| `CSS_CQ_TEXT_MAX` | macro | `src/css_internal.h:236` | `#define CSS_CQ_TEXT_MAX` |
| `CSS_DECL_SLOTS_MIN` | macro | `src/css_internal.h:68` | `#define CSS_DECL_SLOTS_MIN` |
| `CSS_INIT_DECLS` | macro | `src/css_internal.h:53` | `#define CSS_INIT_DECLS` |
| `CSS_INIT_RULES` | macro | `src/css_internal.h:69` | `#define CSS_INIT_RULES` |
| `CSS_INIT_SELS` | macro | `src/css_internal.h:52` | `#define CSS_INIT_SELS` |
| `CSS_INLINE_DECLS` | macro | `src/css_internal.h:70` | `#define CSS_INLINE_DECLS` |
| `CSS_MAX_CQ` | macro | `src/css_internal.h:235` | `#define CSS_MAX_CQ` |
| `CSS_MAX_FONT_FACES` | macro | `src/css_internal.h:161` | `#define CSS_MAX_FONT_FACES` |
| `CSS_MAX_RAW` | macro | `src/css_internal.h:91` | `#define CSS_MAX_RAW` |
| `CSS_MEDIA_MAX_DEPTH` | macro | `src/css_internal.h:240` | `#define CSS_MEDIA_MAX_DEPTH` |
| `CSS_VAR_POOL` | macro | `src/css_internal.h:264` | `#define CSS_VAR_POOL` |
| `CSS_WIDE_RESET` | macro | `src/css_internal.h:185` | `#define CSS_WIDE_RESET` |
| `FREEDOM_CSS_INTERNAL_H` | macro | `src/css_internal.h:7` | `#define FREEDOM_CSS_INTERNAL_H` |
| `P_META_CQSRC` | macro | `src/css_internal.h:88` | `#define P_META_CQSRC` |
| `P_META_CUSTOM` | macro | `src/css_internal.h:83` | `#define P_META_CUSTOM` |
| `P_META_VARSRC` | macro | `src/css_internal.h:84` | `#define P_META_VARSRC` |
| `apply_decl` | function | `src/css_internal.h:478` | `void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv, const css_decl *d, int spec, int layer...` |
| `bg_alpha_of` | function | `src/css_internal.h:272` | `int bg_alpha_of(const char *v);` |
| `cbl_geometry` | function | `src/css_internal.h:388` | `int cbl_geometry(const char *prop, const char *val, css_decl *dst, int cap);` |
| `cbl_image` | function | `src/css_internal.h:390` | `int cbl_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);` |
| `cbl_second_of_shorthand` | function | `src/css_internal.h:392` | `int cbl_second_of_shorthand(const char *val, css_decl *dst, int n, int cap, char (*urltab)[CSS_URL_MAX], size_t...` |
| `collect_custom_props_scoped` | function | `src/css_internal.h:468` | `void collect_custom_props_scoped(const char *s, size_t start, size_t end, const css_media *m, const char...` |
| `color_ok` | function | `src/css_internal.h:270` | `int color_ok(int c);` |
| `comma_item_len` | function | `src/css_internal.h:381` | `size_t comma_item_len(const char *val);` |
| `computed_font_size` | function | `src/css_internal.h:483` | `double computed_font_size(const css_style *o, const css_element *el);` |
| `copy_trim` | function | `src/css_internal.h:424` | `size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap);` |
| `cq_holds` | function | `src/css_internal.h:467` | `int cq_holds(const css_sheet *sheet, int id, const cmq_container *scope);` |
| `css_cand` | struct | `src/css_internal.h:257` | `` |
| `css_cq` | struct | `src/css_internal.h:145` | `` |
| `css_decl` | function | `src/css_internal.h:95` | `* text and stores the INDEX in the css_decl (int-only, see P_BG_IMAGE_URL);` |
| `css_fold_numbers` | function | `src/css_internal.h:453` | `int css_fold_numbers(const char *val, char *out, size_t cap);` |
| `css_layer_slot` | function | `src/css_internal.h:385` | `int css_layer_slot(int prop, int base);` |
| `css_match` | struct | `src/css_internal.h:251` | `` |
| `css_media_height` | function | `src/css_internal.h:473` | `int css_media_height(const css_media *m);` |
| `css_motion_list` | function | `src/css_internal.h:492` | `int css_motion_list(int slot);` |
| `css_parse_keyframes` | function | `src/css_internal.h:496` | `void css_parse_keyframes(css_sheet *sh, const char *s, size_t name, size_t open, size_t end, css_drop_log *log);` |
| `css_remap_layer` | function | `src/css_internal.h:386` | `int css_remap_layer(css_decl *dst, int n, int base);` |
| `css_rule` | struct | `src/css_internal.h:106` | `` |
| `css_sheet` | struct | `src/css_internal.h:108` | `` |
| `css_wide_keyword` | function | `src/css_internal.h:271` | `int css_wide_keyword(const char *v);` |
| `drop_record` | function | `src/css_internal.h:459` | `void drop_record(css_drop_log *log, const char *prop, const char *val, int cause);` |
| `emit` | function | `src/css_internal.h:65` | `* * It must exceed the most slots ANY single declaration can emit (the widest today * is the `background` shorthand...` |
| `emit_len` | function | `src/css_internal.h:278` | `int emit_len(css_decl *dst, int cap, int slot, const char *val, int allow_auto, int allow_neg);` |
| `emit_mask_image` | function | `src/css_internal.h:337` | `int emit_mask_image(const char *prop, const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t...` |
| `emit_radius_corner` | function | `src/css_internal.h:366` | `int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val);` |
| `emit_spacing` | function | `src/css_internal.h:310` | `int emit_spacing(css_decl *dst, int cap, int slot, const char *val);` |
| `expand_backdrop_filter` | function | `src/css_internal.h:395` | `int expand_backdrop_filter(const char *val, css_decl *dst, int cap);` |
| `expand_background` | function | `src/css_internal.h:276` | `int expand_background(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...` |
| `expand_background_layer` | function | `src/css_internal.h:335` | `int expand_background_layer(const char *val, css_decl *dst, int cap);` |
| `expand_bg_image` | function | `src/css_internal.h:274` | `int expand_bg_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);` |
| `expand_bg_position` | function | `src/css_internal.h:396` | `int expand_bg_position(const char *val, css_decl *dst, int cap);` |
| `expand_bg_size` | function | `src/css_internal.h:397` | `int expand_bg_size(const char *val, css_decl *dst, int cap);` |
| `expand_border_radius` | function | `src/css_internal.h:365` | `int expand_border_radius(const char *val, css_decl *dst, int cap);` |
| `expand_border_shorthand` | function | `src/css_internal.h:372` | `int expand_border_shorthand(const char *val, int mask, css_decl *dst, int cap);` |
| `expand_box2` | function | `src/css_internal.h:282` | `int expand_box2(const char *val, int slot_start, int slot_end, int allow_auto, int allow_neg, css_decl *dst, int cap);` |
| `expand_box4` | function | `src/css_internal.h:280` | `int expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg, css_decl *dst, int cap);` |
| `expand_box_shadow` | function | `src/css_internal.h:413` | `int expand_box_shadow(const char *val, css_decl *dst, int cap);` |
| `expand_clip` | function | `src/css_internal.h:442` | `int expand_clip(const char *val, css_decl *dst, int cap);` |
| `expand_clip_path` | function | `src/css_internal.h:443` | `int expand_clip_path(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap);` |
| `expand_column_rule` | function | `src/css_internal.h:379` | `int expand_column_rule(const char *val, css_decl *dst, int cap);` |
| `expand_columns` | function | `src/css_internal.h:377` | `int expand_columns(const char *val, css_decl *dst, int cap);` |
| `expand_content` | function | `src/css_internal.h:401` | `int expand_content(const char *decl, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent...` |
| `expand_counter_decls` | function | `src/css_internal.h:398` | `int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX]...` |
| `expand_filter` | function | `src/css_internal.h:394` | `int expand_filter(const char *val, css_decl *dst, int cap);` |
| `expand_flex` | function | `src/css_internal.h:416` | `int expand_flex(const char *val, css_decl *dst, int cap);` |
| `expand_flex_flow` | function | `src/css_internal.h:378` | `int expand_flex_flow(const char *val, css_decl *dst, int cap);` |
| `expand_font` | function | `src/css_internal.h:449` | `int expand_font(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent, size_t...` |
| `expand_fontfamily` | function | `src/css_internal.h:446` | `int expand_fontfamily(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent...` |
| `expand_gap` | function | `src/css_internal.h:440` | `int expand_gap(const char *val, css_decl *dst, int cap);` |
| `expand_grid_area` | function | `src/css_internal.h:407` | `int expand_grid_area(const char *val, css_decl *dst, int cap);` |
| `expand_grid_areas` | function | `src/css_internal.h:403` | `int expand_grid_areas(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent...` |
| `expand_grid_line` | function | `src/css_internal.h:406` | `int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end);` |
| `expand_grid_names` | function | `src/css_internal.h:408` | `int expand_grid_names(const char *val, css_decl *dst, int cap, int n, int slot, char (*contenttab)[CSS_URL_MAX]...` |
| `expand_grid_template` | function | `src/css_internal.h:410` | `int expand_grid_template(const char *val, css_decl *dst, int cap, char (*contenttab)[CSS_URL_MAX], size_t *ncontent...` |
| `expand_grid_template_cols` | function | `src/css_internal.h:298` | `int expand_grid_template_cols(const char *val, css_decl *dst, int cap);` |
| `expand_individual_transform` | function | `src/css_internal.h:433` | `int expand_individual_transform(const char *prop, const char *val, css_decl *dst, int cap);` |
| `expand_mask_geometry` | function | `src/css_internal.h:336` | `int expand_mask_geometry(const char *prop, const char *val, css_decl *dst, int cap);` |
| `expand_motion` | function | `src/css_internal.h:493` | `int expand_motion(const char *prop, const char *val, css_decl *dst, int cap, char (*tab)[CSS_URL_MAX], size_t *n...` |
| `expand_outline` | function | `src/css_internal.h:374` | `int expand_outline(const char *val, css_decl *dst, int cap);` |
| `expand_overflow` | function | `src/css_internal.h:318` | `int expand_overflow(const char *val, css_decl *dst, int cap);` |
| `expand_place` | function | `src/css_internal.h:441` | `int expand_place(const char *prop, const char *val, css_decl *dst, int cap);` |
| `expand_quad` | function | `src/css_internal.h:371` | `int expand_quad(const char *val, int slot_top, tok_interp f, css_decl *dst, int cap);` |
| `expand_shadow` | function | `src/css_internal.h:311` | `int expand_shadow(const char *val, css_decl *dst, int cap);` |
| `expand_transform` | function | `src/css_internal.h:432` | `int expand_transform(const char *val, css_decl *dst, int cap);` |
| `expand_transform_functions` | function | `src/css_internal.h:436` | `int expand_transform_functions(const char *val, css_decl *dst, int cap);` |
| `expand_transform_origin` | function | `src/css_internal.h:439` | `int expand_transform_origin(const char *val, css_decl *dst, int cap);` |
| `expand_valign` | function | `src/css_internal.h:302` | `int expand_valign(const char *val, css_decl *dst, int cap);` |
| `first_comma_item` | function | `src/css_internal.h:380` | `void first_comma_item(const char *val, char *buf, size_t cap);` |
| `fold_individual_transforms` | function | `src/css_internal.h:434` | `void fold_individual_transforms(css_style *o);` |
| `font_list_alias` | function | `src/css_internal.h:445` | `void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap);` |
| `has_double_dash` | function | `src/css_internal.h:426` | `int has_double_dash(const char *p, size_t n);` |
| `idx` | type_alias | `src/css_internal.h:257` | `typedef struct css_cand { int imp, espec, ord, idx;` |
| `interp_accent_color` | function | `src/css_internal.h:347` | `int interp_accent_color(const char *v);` |
| `interp_align` | function | `src/css_internal.h:289` | `int interp_align(const char *v);` |
| `interp_align_kw` | function | `src/css_internal.h:417` | `int interp_align_kw(const char *v, int allow_auto, int allow_dist);` |
| `interp_appearance` | function | `src/css_internal.h:332` | `int interp_appearance(const char *v);` |
| `interp_aspect_ratio` | function | `src/css_internal.h:307` | `int interp_aspect_ratio(const char *v, int *num, int *den);` |
| `interp_backface_visibility` | function | `src/css_internal.h:361` | `int interp_backface_visibility(const char *v);` |
| `interp_bc_tok` | function | `src/css_internal.h:370` | `int interp_bc_tok(const char *t, int *o);` |
| `interp_bg` | function | `src/css_internal.h:273` | `int interp_bg(const char *v);` |
| `interp_bg_attachment` | function | `src/css_internal.h:342` | `int interp_bg_attachment(const char *v);` |
| `interp_bg_clip` | function | `src/css_internal.h:340` | `int interp_bg_clip(const char *v);` |
| `interp_bg_origin` | function | `src/css_internal.h:341` | `int interp_bg_origin(const char *v);` |
| `interp_bg_repeat2` | function | `src/css_internal.h:334` | `int interp_bg_repeat2(const char *v);` |
| `interp_bg_size` | function | `src/css_internal.h:339` | `int interp_bg_size(const char *v);` |
| `interp_border_collapse` | function | `src/css_internal.h:323` | `int interp_border_collapse(const char *v);` |
| `interp_border_color` | function | `src/css_internal.h:369` | `int interp_border_color(const char *v);` |
| `interp_border_spacing` | function | `src/css_internal.h:324` | `int interp_border_spacing(const char *v);` |
| `interp_border_style` | function | `src/css_internal.h:363` | `int interp_border_style(const char *v);` |
| `interp_box_orient` | function | `src/css_internal.h:419` | `int interp_box_orient(const char *v);` |
| `interp_boxsizing` | function | `src/css_internal.h:313` | `int interp_boxsizing(const char *v);` |
| `interp_bs_tok` | function | `src/css_internal.h:368` | `int interp_bs_tok(const char *t, int *o);` |
| `interp_bw_tok` | function | `src/css_internal.h:367` | `int interp_bw_tok(const char *t, int *o);` |
| `interp_bwidth1` | function | `src/css_internal.h:364` | `int interp_bwidth1(const char *v);` |
| `interp_caption_side` | function | `src/css_internal.h:326` | `int interp_caption_side(const char *v);` |
| `interp_caret_color` | function | `src/css_internal.h:331` | `int interp_caret_color(const char *v);` |
| `interp_clear` | function | `src/css_internal.h:315` | `int interp_clear(const char *v);` |
| `interp_color` | function | `src/css_internal.h:269` | `int interp_color(const char *v);` |
| `interp_column_count` | function | `src/css_internal.h:375` | `int interp_column_count(const char *v);` |
| `interp_column_width` | function | `src/css_internal.h:376` | `int interp_column_width(const char *v);` |
| `interp_contain` | function | `src/css_internal.h:344` | `int interp_contain(const char *v);` |
| `interp_content_visibility` | function | `src/css_internal.h:345` | `int interp_content_visibility(const char *v);` |
| `interp_cursor` | function | `src/css_internal.h:319` | `int interp_cursor(const char *v);` |
| `interp_direction` | function | `src/css_internal.h:308` | `int interp_direction(const char *v);` |
| `interp_display` | function | `src/css_internal.h:295` | `int interp_display(const char *v);` |
| `interp_empty_cells` | function | `src/css_internal.h:325` | `int interp_empty_cells(const char *v);` |
| `interp_flex_basis` | function | `src/css_internal.h:415` | `int interp_flex_basis(const char *v, int *out);` |
| `interp_flex_direction` | function | `src/css_internal.h:418` | `int interp_flex_direction(const char *v);` |
| `interp_flex_factor` | function | `src/css_internal.h:414` | `int interp_flex_factor(const char *v);` |
| `interp_flex_line_pack` | function | `src/css_internal.h:421` | `int interp_flex_line_pack(const char *v);` |
| `interp_flex_pack` | function | `src/css_internal.h:420` | `int interp_flex_pack(const char *v);` |
| `interp_flex_wrap` | function | `src/css_internal.h:422` | `int interp_flex_wrap(const char *v);` |
| `interp_float` | function | `src/css_internal.h:314` | `int interp_float(const char *v);` |
| `interp_font_kerning` | function | `src/css_internal.h:354` | `int interp_font_kerning(const char *v);` |
| `interp_font_stretch` | function | `src/css_internal.h:356` | `int interp_font_stretch(const char *v);` |
| `interp_font_variant` | function | `src/css_internal.h:328` | `int interp_font_variant(const char *v);` |
| `interp_fontfamily` | function | `src/css_internal.h:299` | `int interp_fontfamily(const char *v);` |
| `interp_fontsize_ex` | function | `src/css_internal.h:290` | `int interp_fontsize_ex(const char *v, int *abs_out);` |
| `interp_forced_color_adjust` | function | `src/css_internal.h:349` | `int interp_forced_color_adjust(const char *v);` |
| `interp_gap` | function | `src/css_internal.h:296` | `int interp_gap(const char *v);` |
| `interp_grid_flow` | function | `src/css_internal.h:423` | `int interp_grid_flow(const char *v);` |
| `interp_hyphens` | function | `src/css_internal.h:329` | `int interp_hyphens(const char *v);` |
| `interp_image_rendering` | function | `src/css_internal.h:346` | `int interp_image_rendering(const char *v);` |
| `interp_int` | function | `src/css_internal.h:362` | `int interp_int(const char *v, int *out);` |
| `interp_isolation` | function | `src/css_internal.h:343` | `int interp_isolation(const char *v);` |
| `interp_justify` | function | `src/css_internal.h:297` | `int interp_justify(const char *v);` |
| `interp_len` | function | `src/css_internal.h:284` | `int interp_len(const char *v, int allow_auto, int *out);` |
| `interp_lineheight` | function | `src/css_internal.h:291` | `int interp_lineheight(const char *v);` |
| `interp_list_style_pos` | function | `src/css_internal.h:353` | `int interp_list_style_pos(const char *v);` |
| `interp_liststyle` | function | `src/css_internal.h:309` | `int interp_liststyle(const char *v);` |
| `interp_lp` | function | `src/css_internal.h:285` | `int interp_lp(const char *v, int allow_auto, int allow_pct, int *out_px, int *out_pm);` |
| `interp_mix_blend_mode` | function | `src/css_internal.h:350` | `int interp_mix_blend_mode(const char *v);` |
| `interp_object_fit` | function | `src/css_internal.h:352` | `int interp_object_fit(const char *v);` |
| `interp_object_pos` | function | `src/css_internal.h:351` | `int interp_object_pos(const char *v);` |
| `interp_opacity` | function | `src/css_internal.h:301` | `int interp_opacity(const char *v);` |
| `interp_outline_style` | function | `src/css_internal.h:373` | `int interp_outline_style(const char *v);` |
| `interp_overflow` | function | `src/css_internal.h:317` | `int interp_overflow(const char *v);` |
| `interp_overflow_wrap` | function | `src/css_internal.h:322` | `int interp_overflow_wrap(const char *v);` |
| `interp_overscroll_behavior` | function | `src/css_internal.h:360` | `int interp_overscroll_behavior(const char *v);` |
| `interp_pointer_events` | function | `src/css_internal.h:333` | `int interp_pointer_events(const char *v);` |
| `interp_position` | function | `src/css_internal.h:312` | `int interp_position(const char *v);` |
| `interp_print_color_adjust` | function | `src/css_internal.h:348` | `int interp_print_color_adjust(const char *v);` |
| `interp_resize` | function | `src/css_internal.h:357` | `int interp_resize(const char *v);` |
| `interp_scroll_behavior` | function | `src/css_internal.h:358` | `int interp_scroll_behavior(const char *v);` |
| `interp_style` | function | `src/css_internal.h:293` | `int interp_style(const char *v);` |
| `interp_table_layout` | function | `src/css_internal.h:327` | `int interp_table_layout(const char *v);` |
| `interp_tabsize` | function | `src/css_internal.h:304` | `int interp_tabsize(const char *v);` |
| `interp_text_overflow` | function | `src/css_internal.h:320` | `int interp_text_overflow(const char *v);` |
| `interp_text_rendering` | function | `src/css_internal.h:355` | `int interp_text_rendering(const char *v);` |
| `interp_textdeco` | function | `src/css_internal.h:294` | `int interp_textdeco(const char *v);` |
| `interp_textdeco_style` | function | `src/css_internal.h:305` | `int interp_textdeco_style(const char *v);` |
| `interp_textdeco_thickness` | function | `src/css_internal.h:306` | `int interp_textdeco_thickness(const char *v);` |
| `interp_texttransform` | function | `src/css_internal.h:300` | `int interp_texttransform(const char *v);` |
| `interp_touch_action` | function | `src/css_internal.h:359` | `int interp_touch_action(const char *v);` |
| `interp_user_select` | function | `src/css_internal.h:330` | `int interp_user_select(const char *v);` |
| `interp_visibility` | function | `src/css_internal.h:316` | `int interp_visibility(const char *v);` |
| `interp_weight` | function | `src/css_internal.h:292` | `int interp_weight(const char *v);` |
| `interp_whitespace` | function | `src/css_internal.h:303` | `int interp_whitespace(const char *v);` |
| `interp_word_break` | function | `src/css_internal.h:321` | `int interp_word_break(const char *v);` |
| `interpret_decls` | function | `src/css_internal.h:461` | `size_t interpret_decls(const char *s, size_t n, css_decl *dst, size_t cap, const cvr_scope *vs, css_sheet *rawsh...` |
| `interpret_prop` | function | `src/css_internal.h:455` | `int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t...` |
| `len_rebase` | function | `src/css_internal.h:477` | `char *len_rebase(const char *s, size_t n, const len_rebase_ctx *c, size_t *outlen);` |
| `len_rebase_ctx` | struct | `src/css_internal.h:243` | `` |
| `lp_can_be_nonneg` | function | `src/css_internal.h:287` | `int lp_can_be_nonneg(int px_val, int pct_pm);` |
| `next_ws_token` | function | `src/css_internal.h:288` | `int next_ws_token(const char **p, char *tok, size_t cap);` |
| `parse_block` | function | `src/css_internal.h:471` | `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end, const css_media *media, int depth...` |
| `parse_num` | function | `src/css_internal.h:268` | `int parse_num(const char *s, double *out, const char **endp);` |
| `raw_add` | function | `src/css_internal.h:460` | `int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl);` |
| `rem_px` | type_alias | `src/css_internal.h:243` | `typedef struct len_rebase_ctx { double rem_px;` |
| `sel_list_comma` | function | `src/css_internal.h:466` | `size_t sel_list_comma(const char *s, size_t i, size_t end);` |
| `selector_is_root_scoped` | function | `src/css_internal.h:429` | `int selector_is_root_scoped(const char *s, size_t a, size_t b, const char *root_scope);` |
| `selector_matches_root` | function | `src/css_internal.h:427` | `int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m, const char *root_scope);` |
| `sheet_viewport` | function | `src/css_internal.h:489` | `void sheet_viewport(const css_sheet *sheet, double *w, double *h);` |
| `strip_comments` | function | `src/css_internal.h:476` | `char *strip_comments(const char *text, size_t len, size_t *outlen);` |
| `strip_important` | function | `src/css_internal.h:425` | `int strip_important(char *val);` |
| `through` | function | `src/css_internal.h:175` | `* at the two SHARED chokepoints every property funnels through (the generic * dispatch tail, and emit_len for the...` |
| `tr_decompose` | function | `src/css_internal.h:438` | `int tr_decompose(const double m[6], int *tx, int *ty, int *rot, int *sx, int *sy, int *skx);` |
| `tr_mul` | function | `src/css_internal.h:437` | `void tr_mul(double out[6], const double l[6], const double r[6]);` |
| `var` | function | `src/css_internal.h:81` | `* value holds var(), followed by the `span` declarations the page-global * resolution produced. ival indexes the...` |
| `PC` | macro | `src/css_keyframes.c:52` | `#define PC(f)` |
| `PX` | macro | `src/css_keyframes.c:51` | `#define PX(f)` |
| `css_keyframes` | function | `src/css_keyframes.c:200` | `const cmo_kf *css_keyframes(const css_sheet *sheet, size_t *n)` |
| `css_motion_list` | function | `src/css_keyframes.c:14` | `int css_motion_list(int slot)` |
| `css_motion_vals` | function | `src/css_keyframes.c:50` | `void css_motion_vals(const css_style *s, cmo_vals *o)` |
| `css_motion_x` | function | `src/css_keyframes.c:92` | `void css_motion_x(const css_style *s, int32_t o[CMO_NX])` |
| `css_parse_keyframes` | function | `src/css_keyframes.c:154` | `void css_parse_keyframes(css_sheet *sh, const char *s, size_t name, size_t open, size_t end, css_...` |
| `emit` | function | `src/css_keyframes.c:20` | `static void emit(css_decl *d, int list, const char *txt, char (*tab)[CSS_URL_MAX], size_t *n, siz...` |
| `expand_motion` | function | `src/css_keyframes.c:32` | `int expand_motion(const char *prop, const char *val, css_decl *dst, int cap,                   ch...` |
| `groups_of` | function | `src/css_keyframes.c:127` | `static uint32_t groups_of(const css_decl *d, int n)` |
| `kf_slot` | function | `src/css_keyframes.c:140` | `static cmo_kf *kf_slot(css_sheet *sh)` |
| `len_x` | function | `src/css_keyframes.c:81` | `static int32_t len_x(const css_style *s, int px, int pct, int32_t none)` |
| `mix_x` | function | `src/css_keyframes.c:87` | `static int32_t mix_x(const int *v, int n)` |
| `ws` | function | `src/css_keyframes.c:152` | `static int ws(char c)` |
| `CL_PX_PER_IN` | macro | `src/css_length.c:21` | `#define CL_PX_PER_IN` |
| `CQ_PUT` | macro | `src/css_length.c:461` | `#define CQ_PUT(c)` |
| `cl_cq_rewrite` | function | `src/css_length.c:515` | `size_t cl_cq_rewrite(const char *s, double w, double h, double fw, double fh,                    ...` |
| `cl_ctx_initial` | function | `src/css_length.c:100` | `cl_ctx cl_ctx_initial(void)` |
| `cl_em_refit` | function | `src/css_length.c:219` | `double cl_em_refit(double px, double em, double from_font_size, double font_size)` |
| `cl_font_size` | function | `src/css_length.c:56` | `static double cl_font_size(const cl_ctx *ctx)` |
| `cl_has_cq_units` | function | `src/css_length.c:524` | `int cl_has_cq_units(const char *s)` |
| `cl_is_length_unit` | function | `src/css_length.c:167` | `int cl_is_length_unit(const char *unit, size_t unit_len)` |
| `cl_lp_used` | function | `src/css_length.c:401` | `double cl_lp_used(cl_lp lp, double basis)` |
| `cl_metric_or` | function | `src/css_length.c:67` | `static double cl_metric_or(double measured, double ratio, const cl_ctx *ctx)` |
| `cl_number` | function | `src/css_length.c:292` | `int cl_number(const char *s, double *out, const char **endp)` |
| `cl_parse_number` | function | `src/css_length.c:233` | `static int cl_parse_number(const char **pp, const char *end, double *out)` |
| `cl_resolve` | function | `src/css_length.c:383` | `cl_status cl_resolve(const char *value, const cl_ctx *ctx, double *out_px)` |
| `cl_resolve_core` | function | `src/css_length.c:309` | `static cl_status cl_resolve_core(const char *value, const cl_ctx *ctx, cl_lp *out)` |

Next: [SYMBOLS_p19.md](SYMBOLS_p19.md)
