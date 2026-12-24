# Symbols (page 15 of 36)
Previous: [SYMBOLS_p14.md](SYMBOLS_p14.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `number` | function | `src/css.c:303` | `* number (no unit) as px (common in shorthand context like "10 5"). */ int interp_border_spacing(...` |
| `parse_block` | function | `src/css.c:1535` | `void parse_block(css_sheet *sh, const char *s, size_t start, size_t end,                         ...` |
| `parse_color` | function | `src/css.c:29` | `static int parse_color(const char *v)` |
| `parse_num` | function | `src/css.c:18` | `int parse_num(const char *s, double *out, const char **endp)` |
| `push_sel` | function | `src/css.c:1082` | `static int push_sel(css_sheet *sh, css_sel *sel)` |
| `push_selectors` | function | `src/css.c:1105` | `static void push_selectors(css_sheet *sh, const char *s, size_t ss, size_t se)` |
| `remap_to_mask` | function | `src/css.c:541` | `static int remap_to_mask(css_decl *dst, int n)` |
| `sheet_pools_reserve` | function | `src/css.c:1076` | `static void sheet_pools_reserve(css_sheet *sh)` |
| `sheet_viewport` | function | `src/css.c:1007` | `void sheet_viewport(const css_sheet *sheet, double *w, double *h)` |
| `skip_at_rule` | function | `src/css.c:1224` | `static size_t skip_at_rule(const char *s, size_t i, size_t n)` |
| `supports_decl_ok` | function | `src/css.c:1303` | `static int supports_decl_ok(void *ctx, const char *prop, const char *val)` |
| `supports_matches` | function | `src/css.c:1325` | `static int supports_matches(const char *s, size_t a, size_t b)` |
| `supports_selector_ok` | function | `src/css.c:1316` | `static int supports_selector_ok(void *ctx, const char *sel)` |
| `CAR_TEXT_MAX` | macro | `src/css_atrule.c:14` | `#define CAR_TEXT_MAX` |
| `car_effective_spec` | function | `src/css_atrule.c:183` | `int car_effective_spec(int spec, int layer, int important)` |
| `car_layer_rank` | function | `src/css_atrule.c:149` | `int car_layer_rank(car_layers *L, const char *name, size_t len)` |
| `car_supports` | function | `src/css_atrule.c:142` | `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops)` |
| `close_paren` | function | `src/css_atrule.c:34` | `static size_t close_paren(const char *s, size_t open, size_t b)` |
| `copy_trimmed` | function | `src/css_atrule.c:55` | `static int copy_trimmed(const char *s, size_t a, size_t b, char *dst, size_t cap, int lower)` |
| `css_defang_origin` | function | `src/css_atrule.c:172` | `size_t css_defang_origin(char *s, size_t n)` |
| `eval_condition` | function | `src/css_atrule.c:115` | `static int eval_condition(const char *s, size_t a, size_t b, const car_ops *ops,                 ...` |
| `eval_declaration` | function | `src/css_atrule.c:69` | `static int eval_declaration(const char *s, size_t a, size_t b, const car_ops *ops, int *ok)` |
| `eval_in_parens` | function | `src/css_atrule.c:86` | `static int eval_in_parens(const char *s, size_t *i, size_t b, const car_ops *ops,                ...` |
| `keyword_at` | function | `src/css_atrule.c:24` | `static int keyword_at(const char *s, size_t i, size_t b, const char *kw)` |
| `skip_ws` | function | `src/css_atrule.c:18` | `static size_t skip_ws(const char *s, size_t i, size_t b)` |
| `AUTO_REJECT` | macro | `src/css_box.c:1499` | `#define AUTO_REJECT` |
| `AUTO_RESET` | macro | `src/css_box.c:1501` | `#define AUTO_RESET` |
| `AUTO_RESET_NONE` | macro | `src/css_box.c:1505` | `#define AUTO_RESET_NONE` |
| `AUTO_VALUE` | macro | `src/css_box.c:1500` | `#define AUTO_VALUE` |
| `CSS_CALC_MAX_DEPTH` | macro | `src/css_box.c:817` | `#define CSS_CALC_MAX_DEPTH` |
| `CSS_MATHFN_MAX_ARGS` | macro | `src/css_box.c:821` | `#define CSS_MATHFN_MAX_ARGS` |
| `RELATIVE` | function | `src/css_box.c:64` | `* or RELATIVE (of the inherited size). Absolute: px/pt/rem/viewport units and the * absolute keywords. Relative: em...` |
| `accepts` | function | `src/css_box.c:809` | `* itself accepts (no %: this engine has no containing block to resolve it * against, so calc() cannot reach further...` |
| `calc_eval_em` | function | `src/css_box.c:1094` | `static int calc_eval_em(const char *v, size_t vlen, double *out_em)` |
| `calc_eval_full` | function | `src/css_box.c:1080` | `static int calc_eval_full(const char *v, size_t vlen, double *out_px, double *out_em,            ...` |
| `calc_expr` | function | `src/css_box.c:1058` | `static int calc_expr(calc_parser *p, calc_val *out, int depth)` |
| `calc_fn_kind` | function | `src/css_box.c:1154` | `static int calc_fn_kind(calc_parser *p)` |
| `calc_match_fn` | function | `src/css_box.c:851` | `static int calc_match_fn(calc_parser *p, const char *name)` |
| `calc_mathfn` | function | `src/css_box.c:907` | `static int calc_mathfn(calc_parser *p, calc_val *out, int depth, int kind)` |
| `calc_parser` | struct | `src/css_box.c:842` | `` |
| `calc_piecewise` | function | `src/css_box.c:878` | `static double calc_piecewise(const calc_val *args, int nargs, int want_pct)` |
| `calc_skip_ws` | function | `src/css_box.c:844` | `static void calc_skip_ws(calc_parser *p)` |
| `calc_term` | function | `src/css_box.c:1031` | `static int calc_term(calc_parser *p, calc_val *out, int depth)` |
| `calc_unwrap` | function | `src/css_box.c:1102` | `static int calc_unwrap(const char *s, size_t *inner_start, size_t *inner_len)` |
| `calc_val` | struct | `src/css_box.c:839` | `` |
| `calc_winner` | function | `src/css_box.c:889` | `static int calc_winner(const calc_val *args, int nargs, int kind, double basis)` |
| `cb_clip_inset` | function | `src/css_box.c:1392` | `int cb_clip_inset(const char *val, int px[4], int pm[4])` |
| `cb_copy_trim` | function | `src/css_box.c:26` | `static size_t cb_copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)` |
| `cb_emit_len` | function | `src/css_box.c:1530` | `int cb_emit_len(css_decl *dst, int cap, int slot, const char *val,                     int allow_...` |
| `cb_expand_box2` | function | `src/css_box.c:1704` | `int cb_expand_box2(const char *val, int slot_start, int slot_end,                        int allo...` |
| `cb_expand_grid_auto_cols` | function | `src/css_box.c:580` | `int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap)` |
| `cb_expand_grid_template_cols` | function | `src/css_box.c:723` | `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap)` |
| `cb_expand_grid_template_rows` | function | `src/css_box.c:749` | `int cb_expand_grid_template_rows(const char *val, css_decl *dst, int cap)` |
| `cb_interp_align` | function | `src/css_box.c:55` | `int cb_interp_align(const char *v)` |
| `cb_interp_display` | function | `src/css_box.c:248` | `int cb_interp_display(const char *v)` |
| `cb_interp_fontsize_ex` | function | `src/css_box.c:77` | `int cb_interp_fontsize_ex(const char *v, int *abs_out)` |
| `cb_interp_gap` | function | `src/css_box.c:332` | `int cb_interp_gap(const char *v)` |
| `cb_interp_justify` | function | `src/css_box.c:339` | `int cb_interp_justify(const char *v)` |
| `cb_interp_len` | function | `src/css_box.c:1278` | `int cb_interp_len(const char *v, int allow_auto, int *out)` |
| `cb_interp_len_px` | function | `src/css_box.c:1271` | `int cb_interp_len_px(const char *v, double *px)` |
| `cb_interp_lineheight` | function | `src/css_box.c:150` | `int cb_interp_lineheight(const char *v)` |
| `cb_interp_lp` | function | `src/css_box.c:1426` | `int cb_interp_lp(const char *v, int allow_auto, int allow_pct,                      int *out_px, ...` |
| `cb_interp_style` | function | `src/css_box.c:218` | `int cb_interp_style(const char *v)` |
| `cb_interp_textdeco` | function | `src/css_box.c:228` | `int cb_interp_textdeco(const char *v)` |
| `cb_interp_weight` | function | `src/css_box.c:208` | `int cb_interp_weight(const char *v)` |
| `cb_length_px` | function | `src/css_box.c:50` | `int cb_length_px(const char *v, double *px)` |
| `cb_lineheight_is_length` | function | `src/css_box.c:199` | `int cb_lineheight_is_length(const char *v, int line)` |
| `cb_math_bounds` | function | `src/css_box.c:1169` | `int cb_math_bounds(const char *v, cb_lp3 *mid, cb_lp3 *lo, cb_lp3 *hi)` |
| `cb_math_length_px` | function | `src/css_box.c:1262` | `int cb_math_length_px(const char *v, double *px)` |
| `cb_math_pick` | function | `src/css_box.c:1223` | `int cb_math_pick(const char *prop, const char *v, double vw, double vh, char *out, size_t cap)` |
| `cb_parse_num` | function | `src/css_box.c:14` | `static int cb_parse_num(const char *s, double *out, const char **endp)` |
| `cb_starts_with_ci` | function | `src/css_box.c:371` | `static int cb_starts_with_ci(const char *s, const char *pre)` |
| `cb_value_em_milli` | function | `src/css_box.c:1357` | `int cb_value_em_milli(const char *v)` |
| `cb_wide_keyword` | function | `src/css_box.c:19` | `static int cb_wide_keyword(const char *v)` |
| `col_size_of` | function | `src/css_box.c:418` | `static int col_size_of(const char *tok)` |
| `count_one_repeat` | function | `src/css_box.c:478` | `static int count_one_repeat(const char *s, size_t tokstart, size_t toklen,                       ...` |
| `count_tracks` | function | `src/css_box.c:377` | `static int count_tracks(const char *s, size_t n)` |
| `expand_auto_fill` | function | `src/css_box.c:645` | `static int expand_auto_fill(const char *val, css_decl *dst, int cap)` |
| `font_units` | function | `src/css_box.c:73` | `static int font_units(double ratio)` |
| `interp_len` | function | `src/css_box.c:1631` | `* this file that might hand a token to interp_len (transitively: margin/padding/  * inset, flex-b...` |
| `lp3_of` | function | `src/css_box.c:1161` | `static cb_lp3 lp3_of(const calc_val *c)` |
| `pct_slot_of` | function | `src/css_box.c:1307` | `static int pct_slot_of(int slot)` |
| `pick_basis` | function | `src/css_box.c:1207` | `static double pick_basis(const char *prop, double vw, double vh)` |
| `px` | type_alias | `src/css_box.c:839` | `typedef struct calc_val { double px;` |
| `repeat` | function | `src/css_box.c:360` | `* repeat(<positive-integer>, <track-list>) into (count * tracks-in-pattern). * repeat(auto-fill\|...) /...` |
| `resolve` | function | `src/css_box.c:416` | `* only columns resolve (spec/grid_tracks.md). */ static int track_size_of(const char *tok);` |
| `term` | function | `src/css_box.c:1433` | `* the same expression and failed closed on the percentage term (its property * may not accept one);` |
| `track_min_of` | function | `src/css_box.c:607` | `static int track_min_of(const char *tok)` |
| `track_minmax_min` | function | `src/css_box.c:385` | `static int track_minmax_min(const char *tok)` |
| `track_size_of` | function | `src/css_box.c:448` | `static int track_size_of(const char *tok)` |
| `walk_tracks` | function | `src/css_box.c:525` | `static int walk_tracks(const char *s, size_t n, int *sizes, int *mins, int szcap, int *pos)` |
| `apply_rule` | function | `src/css_cascade.c:145` | `static void apply_rule(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,               ...` |
| `apply_var_source` | function | `src/css_cascade.c:106` | `static void apply_var_source(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,         ...` |
| `cand_cmp` | function | `src/css_cascade.c:16` | `static int cand_cmp(const void *pa, const void *pb)` |
| `cq_container_box` | function | `src/css_cascade.c:80` | `static void cq_container_box(const css_element *el, double *w, double *h)` |
| `cq_resolve_text` | function | `src/css_cascade.c:93` | `static int cq_resolve_text(char *v, size_t cap, const css_element *el, const css_sheet *sheet)` |
| `css_custom_value` | function | `src/css_cascade.c:687` | `int css_custom_value(const css_sheet *sheet, const cvr_chain *vars, const char *name, char *out, ...` |
| `css_font_face_at` | function | `src/css_cascade.c:649` | `int css_font_face_at(const css_sheet *sheet, size_t i,                      char *family, size_t ...` |
| `css_font_face_count` | function | `src/css_cascade.c:645` | `size_t css_font_face_count(const css_sheet *sheet)` |
| `css_parse_inline` | function | `src/css_cascade.c:659` | `css_style css_parse_inline(const char *style, size_t len)` |
| `css_resolve` | function | `src/css_cascade.c:613` | `css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id,                   ...` |
| `css_resolve_el` | function | `src/css_cascade.c:276` | `css_style css_resolve_el(const css_sheet *sheet, const css_element *el,                          ...` |
| `css_resolve_el_ex` | function | `src/css_cascade.c:281` | `css_style css_resolve_el_ex(const css_sheet *sheet, const css_element *el,                       ...` |
| `css_resolve_pseudo` | function | `src/css_cascade.c:298` | `css_style css_resolve_pseudo(const css_sheet *sheet, const css_element *el, int which)` |
| `css_sheet_state_hit` | function | `src/css_cascade.c:681` | `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const css_element *el)` |
| `css_sheet_uses_containers` | function | `src/css_cascade.c:663` | `int css_sheet_uses_containers(const css_sheet *sheet)` |
| `css_sheet_uses_counters` | function | `src/css_cascade.c:671` | `int css_sheet_uses_counters(const css_sheet *sheet)` |
| `css_style_of_decls` | function | `src/css_cascade.c:634` | `css_style css_style_of_decls(const css_decl *d, int n, const char (*urls)[CSS_URL_MAX], const cha...` |
| `fold_font_relative` | function | `src/css_cascade.c:193` | `static void fold_font_relative(css_style *o, int *wi, int *ws, int *wo,                          ...` |
| `fold_size_bounds` | function | `src/css_cascade.c:256` | `static void fold_size_bounds(css_style *o, const int *wi, const int *ws, const int *wo,          ...` |
| `lp_at` | function | `src/css_cascade.c:240` | `static double lp_at(int px, int pm, double basis)` |
| `meet_bound` | function | `src/css_cascade.c:247` | `static void meet_bound(int *px, int *pm, const int bound[2], int is_max, double basis)` |
| `pseudo_of` | function | `src/css_cascade.c:288` | `static int pseudo_of(int which)` |
| `resolve_core` | function | `src/css_cascade.c:309` | `static css_style resolve_core(const css_sheet *sheet, const css_element *el,                     ...` |
| `CCH_ATTR_BUF` | macro | `src/css_chain.c:26` | `#define CCH_ATTR_BUF` |
| `CCH_ATTR_SPILL_MAX` | macro | `src/css_chain.c:27` | `#define CCH_ATTR_SPILL_MAX` |
| `CCH_CLASS_BUF` | macro | `src/css_chain.c:20` | `#define CCH_CLASS_BUF` |
| `CCH_CLASS_SPILL_MAX` | macro | `src/css_chain.c:24` | `#define CCH_CLASS_SPILL_MAX` |
| `CCH_ID_MAX` | macro | `src/css_chain.c:19` | `#define CCH_ID_MAX` |
| `CCH_MAX_ATTRS` | macro | `src/css_chain.c:25` | `#define CCH_MAX_ATTRS` |
| `CCH_MAX_CLASSES` | macro | `src/css_chain.c:21` | `#define CCH_MAX_CLASSES` |
| `CCH_TAG_MAX` | macro | `src/css_chain.c:18` | `#define CCH_TAG_MAX` |
| `capture_attrs` | function | `src/css_chain.c:121` | `static void capture_attrs(cch_node *node, lxb_dom_element_t *e)` |
| `cch_element_matches` | function | `src/css_chain.c:565` | `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel)` |
| `cch_element_matches_any` | function | `src/css_chain.c:569` | `int cch_element_matches_any(lxb_dom_element_t *el, const css_sel *sels, size_t n)` |
| `cch_element_matches_any_in` | function | `src/css_chain.c:573` | `int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n,             ...` |
| `cch_element_style` | function | `src/css_chain.c:545` | `css_style cch_element_style(lxb_dom_element_t *el, const css_sheet *sheet)` |
| `cch_element_style_path` | function | `src/css_chain.c:473` | `css_style cch_element_style_path(cch_path *pa, lxb_dom_element_t *el, const css_sheet *sheet,    ...` |
| `cch_element_style_vars` | function | `src/css_chain.c:400` | `css_style cch_element_style_vars(lxb_dom_element_t *el, const css_sheet *sheet,                  ...` |
| `cch_node` | struct | `src/css_chain.c:31` | `` |
| `cch_path` | struct | `src/css_chain.c:441` | `` |
| `cch_path_free` | function | `src/css_chain.c:466` | `void cch_path_free(cch_path *pa)` |
| `cch_path_new` | function | `src/css_chain.c:455` | `cch_path *cch_path_new(void)` |
| `cch_path_on_style` | function | `src/css_chain.c:449` | `void cch_path_on_style(cch_path *p, cch_style_fn fn, void *ctx)` |
| `cch_pseudo_style` | function | `src/css_chain.c:529` | `css_style cch_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet, int which,             ...` |
| `cch_set_target` | function | `src/css_chain.c:587` | `int cch_set_target(lxb_dom_node_t *doc_node, lxb_dom_element_t *el)` |
| `cch_state_matters` | function | `src/css_chain.c:605` | `int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now)` |
| `cch_state_of` | function | `src/css_chain.c:596` | `cch_state *cch_state_of(lxb_dom_node_t *doc_node)` |
| `chain` | function | `src/css_chain.c:349` | `* the ancestor chain (for descendant/child combinators), nth/nsib on every node * (so a zebra `tr:nth-child(even)...` |
| `cls_space` | function | `src/css_chain.c:53` | `static int cls_space(char c)` |
| `count_children` | function | `src/css_chain.c:300` | `static int count_children(lxb_dom_node_t *n)` |
| `demand` | function | `src/css_chain.c:351` | `* siblings of any of them load on demand (load_prev). Returns the subject css_element (&chain[0]....` |
| `element_style_ls` | function | `src/css_chain.c:407` | `static css_style element_style_ls(lxb_dom_element_t *el, const css_sheet *sheet,                 ...` |
| `fill_css_node` | function | `src/css_chain.c:186` | `static void fill_css_node(lxb_dom_element_t *e, cch_node *node)` |
| `fill_structure` | function | `src/css_chain.c:308` | `static void fill_structure(lxb_dom_node_t *n, css_element *e)` |
| `load_prev` | function | `src/css_chain.c:317` | `static const css_element *load_prev(const css_element *e)` |
| `matches_in` | function | `src/css_chain.c:550` | `static int matches_in(lxb_dom_element_t *el, const css_sel *sel, lxb_dom_element_t *scope)` |
| `path_truncate` | function | `src/css_chain.c:459` | `static void path_truncate(cch_path *pa, int keep)` |
| `release_node` | function | `src/css_chain.c:100` | `static void release_node(cch_node *node)` |
| `release_nodes` | function | `src/css_chain.c:114` | `static void release_nodes(cch_node *nodes, int n)` |
| `shadow_top_encapsulated` | function | `src/css_chain.c:176` | `static int shadow_top_encapsulated(const lxb_dom_node_t *n)` |
| `sibling_position` | function | `src/css_chain.c:254` | `static void sibling_position(lxb_dom_node_t *n, int *nth, int *nsib)` |
| `sibling_type_position` | function | `src/css_chain.c:272` | `static void sibling_type_position(lxb_dom_node_t *n, int *nth, int *nsib)` |
| `tag` | type_alias | `src/css_chain.c:31` | `typedef struct cch_node { char tag[CCH_TAG_MAX];` |
| `CC_CALC_DEPTH` | macro | `src/css_color.c:221` | `#define CC_CALC_DEPTH` |
| `CC_CHANNEL_MAX` | macro | `src/css_color.c:23` | `#define CC_CHANNEL_MAX` |
| `CC_HSL_SCALE` | macro | `src/css_color.c:32` | `#define CC_HSL_SCALE` |
| `CC_NUMBER_MAX_DIGITS` | macro | `src/css_color.c:29` | `#define CC_NUMBER_MAX_DIGITS` |
| `CC_PERCENT_MAX` | macro | `src/css_color.c:24` | `#define CC_PERCENT_MAX` |
| `CC_PI` | macro | `src/css_color.c:577` | `#define CC_PI` |
| `CC_TOKEN_MAX` | macro | `src/css_color.c:20` | `#define CC_TOKEN_MAX` |
| `ascii_lower` | function | `src/css_color.c:119` | `static int ascii_lower(int c)` |
| `cc_cexpr` | function | `src/css_color.c:269` | `static int cc_cexpr(cc_cp *c, cc_cv *out, int depth)` |
| `cc_cfactor` | function | `src/css_color.c:229` | `static int cc_cfactor(cc_cp *c, cc_cv *out, int depth)` |
| `cc_cp` | struct | `src/css_color.c:224` | `` |
| `cc_cterm` | function | `src/css_color.c:250` | `static int cc_cterm(cc_cp *c, cc_cv *out, int depth)` |
| `cc_cv` | struct | `src/css_color.c:223` | `` |
| `cc_cws` | function | `src/css_color.c:226` | `static void cc_cws(cc_cp *c)` |
| `cc_fold_calc` | function | `src/css_color.c:285` | `static int cc_fold_calc(const char **b, const char **e, char *buf, size_t cap)` |
| `cc_named` | struct | `src/css_color.c:34` | `` |
| `cc_pack` | function | `src/css_color.c:768` | `int cc_pack(cc_rgb c)` |
| `cc_parse` | function | `src/css_color.c:728` | `cc_status cc_parse(const char *token, cc_rgb *out)` |
| `cc_round` | function | `src/css_color.c:305` | `static long cc_round(double v)` |
| `cc_unpack` | function | `src/css_color.c:772` | `cc_rgb cc_unpack(int packed)` |
| `hex_val` | function | `src/css_color.c:123` | `static int hex_val(int c)` |
| `lab_comp` | function | `src/css_color.c:581` | `static int lab_comp(const char *b, const char *e, double pct_ref, int is_hue, double *out)` |
| `lab_to_rgb` | function | `src/css_color.c:627` | `static void lab_to_rgb(double L, double a, double b, cc_rgb *out)` |
| `named_cmp` | function | `src/css_color.c:681` | `static int named_cmp(const void *key, const void *element)` |
| `normalize` | function | `src/css_color.c:132` | `static int normalize(const char *token, char *out)` |
| `oklab_to_rgb` | function | `src/css_color.c:616` | `static void oklab_to_rgb(double L, double a, double b, cc_rgb *out)` |
| `parse_component` | function | `src/css_color.c:310` | `static int parse_component(const char *b, const char *e, int is_alpha, int *out)` |
| `parse_func` | function | `src/css_color.c:508` | `static int parse_func(const char *s, cc_rgb *out)` |
| `parse_hex` | function | `src/css_color.c:146` | `static int parse_hex(const char *s, cc_rgb *out)` |
| `parse_hsl_comp` | function | `src/css_color.c:343` | `static int parse_hsl_comp(const char *b, const char *e, int is_hue, int *out)` |
| `parse_lab_family` | function | `src/css_color.c:643` | `static int parse_lab_family(const char *s, cc_rgb *out)` |
| `parse_named` | function | `src/css_color.c:715` | `static int parse_named(const char *s, cc_rgb *out)` |
| `span` | function | `src/css_color.c:431` | `* span (when a slash is present) into ab/ae, and returns the component count,  * or -1. Bounded: ...` |
| `srgb_encode` | function | `src/css_color.c:609` | `static unsigned char srgb_encode(double lin)` |
| `strncmp` | function | `src/css_color.c:743` | `strncmp(buf, "oklab(", 6) == 0 \|\| strncmp(buf, "oklch(", 6) == 0)` |
| `v` | type_alias | `src/css_color.c:222` | `typedef struct cc_cv { double v;` |
| `CCM_NPROPS` | macro | `src/css_computed.c:381` | `#define CCM_NPROPS` |
| `LEN_FIELD` | macro | `src/css_computed.c:276` | `#define LEN_FIELD(NAME, FIELD, UNSET)` |
| `LP_FIELD` | macro | `src/css_computed.c:300` | `#define LP_FIELD(NAME, FIELD, SLOT, UNSET)` |
| `NAME` | function | `src/css_computed.c:277` | `static size_t NAME(const ccm_input *in, char *out, size_t cap)` |
| `NAME` | function | `src/css_computed.c:301` | `static size_t NAME(const ccm_input *in, char *out, size_t cap)` |
| `ccm_get` | function | `src/css_computed.c:383` | `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap)` |
| `ccm_prop` | struct | `src/css_computed.c:349` | `` |
| `ccm_property_count` | function | `src/css_computed.c:398` | `size_t ccm_property_count(void)` |
| `ccm_property_name` | function | `src/css_computed.c:400` | `const char *ccm_property_name(size_t i)` |
| `ccm_ua_display` | function | `src/css_computed.c:57` | `const char *ccm_ua_display(const char *tag)` |
| `f_align_items` | function | `src/css_computed.c:175` | `static size_t f_align_items(const ccm_input *in, char *out, size_t cap)` |
| `f_background_color` | function | `src/css_computed.c:249` | `static size_t f_background_color(const ccm_input *in, char *out, size_t cap)` |
| `f_border_bottom_style` | function | `src/css_computed.c:329` | `static size_t f_border_bottom_style(const ccm_input *in, char *out, size_t cap)` |
| `f_border_left_style` | function | `src/css_computed.c:332` | `static size_t f_border_left_style(const ccm_input *in, char *out, size_t cap)` |
| `f_border_right_style` | function | `src/css_computed.c:326` | `static size_t f_border_right_style(const ccm_input *in, char *out, size_t cap)` |
| `f_border_style` | function | `src/css_computed.c:270` | `static size_t f_border_style(int v, char *out, size_t cap)` |
| `f_border_top_style` | function | `src/css_computed.c:323` | `static size_t f_border_top_style(const ccm_input *in, char *out, size_t cap)` |
| `f_box_sizing` | function | `src/css_computed.c:154` | `static size_t f_box_sizing(const ccm_input *in, char *out, size_t cap)` |
| `f_clear` | function | `src/css_computed.c:134` | `static size_t f_clear(const ccm_input *in, char *out, size_t cap)` |
| `f_color` | function | `src/css_computed.c:244` | `static size_t f_color(const ccm_input *in, char *out, size_t cap)` |
| `f_cursor` | function | `src/css_computed.c:181` | `static size_t f_cursor(const ccm_input *in, char *out, size_t cap)` |
| `f_display` | function | `src/css_computed.c:108` | `static size_t f_display(const ccm_input *in, char *out, size_t cap)` |
| `f_display_own` | function | `src/css_computed.c:85` | `static size_t f_display_own(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_basis` | function | `src/css_computed.c:342` | `static size_t f_flex_basis(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_direction` | function | `src/css_computed.c:159` | `static size_t f_flex_direction(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_grow` | function | `src/css_computed.c:336` | `static size_t f_flex_grow(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_shrink` | function | `src/css_computed.c:339` | `static size_t f_flex_shrink(const ccm_input *in, char *out, size_t cap)` |
| `f_flex_wrap` | function | `src/css_computed.c:164` | `static size_t f_flex_wrap(const ccm_input *in, char *out, size_t cap)` |
| `f_float` | function | `src/css_computed.c:129` | `static size_t f_float(const ccm_input *in, char *out, size_t cap)` |
| `f_font_family` | function | `src/css_computed.c:208` | `static size_t f_font_family(const ccm_input *in, char *out, size_t cap)` |
| `f_font_size` | function | `src/css_computed.c:232` | `static size_t f_font_size(const ccm_input *in, char *out, size_t cap)` |
| `f_font_style` | function | `src/css_computed.c:197` | `static size_t f_font_style(const ccm_input *in, char *out, size_t cap)` |
| `f_font_weight` | function | `src/css_computed.c:201` | `static size_t f_font_weight(const ccm_input *in, char *out, size_t cap)` |
| `f_gap` | function | `src/css_computed.c:311` | `static size_t f_gap(const ccm_input *in, char *out, size_t cap)` |
| `f_height` | function | `src/css_computed.c:296` | `static size_t f_height(const ccm_input *in, char *out, size_t cap)` |
| `f_justify` | function | `src/css_computed.c:169` | `static size_t f_justify(const ccm_input *in, char *out, size_t cap)` |
| `f_line_height` | function | `src/css_computed.c:238` | `static size_t f_line_height(const ccm_input *in, char *out, size_t cap)` |
| `f_opacity` | function | `src/css_computed.c:257` | `static size_t f_opacity(const ccm_input *in, char *out, size_t cap)` |
| `f_overflow_x` | function | `src/css_computed.c:139` | `static size_t f_overflow_x(const ccm_input *in, char *out, size_t cap)` |
| `f_overflow_y` | function | `src/css_computed.c:144` | `static size_t f_overflow_y(const ccm_input *in, char *out, size_t cap)` |
| `f_position` | function | `src/css_computed.c:119` | `static size_t f_position(const ccm_input *in, char *out, size_t cap)` |
| `f_text_align` | function | `src/css_computed.c:149` | `static size_t f_text_align(const ccm_input *in, char *out, size_t cap)` |
| `f_text_transform` | function | `src/css_computed.c:192` | `static size_t f_text_transform(const ccm_input *in, char *out, size_t cap)` |
| `f_visibility` | function | `src/css_computed.c:124` | `static size_t f_visibility(const ccm_input *in, char *out, size_t cap)` |
| `f_white_space` | function | `src/css_computed.c:187` | `static size_t f_white_space(const ccm_input *in, char *out, size_t cap)` |
| `f_width` | function | `src/css_computed.c:293` | `static size_t f_width(const ccm_input *in, char *out, size_t cap)` |
| `f_z_index` | function | `src/css_computed.c:265` | `static size_t f_z_index(const ccm_input *in, char *out, size_t cap)` |
| `put` | function | `src/css_computed.c:9` | `static size_t put(char *out, size_t cap, const char *s)` |
| `put_enum` | function | `src/css_computed.c:50` | `static size_t put_enum(char *out, size_t cap, int v, const char *const *names, size_t n,         ...` |
| `put_len` | function | `src/css_computed.c:37` | `static size_t put_len(char *out, size_t cap, int v, const char *unset_text)` |
| `put_lp` | function | `src/css_computed.c:43` | `static size_t put_lp(char *out, size_t cap, int v, int pm, const char *unset_text)` |
| `put_rgb` | function | `src/css_computed.c:26` | `static size_t put_rgb(char *out, size_t cap, int rgb, int alpha_pct)` |
| `put_size` | function | `src/css_computed.c:290` | `static size_t put_size(char *out, size_t cap, int v, int pm)` |
| `putf` | function | `src/css_computed.c:17` | `static size_t putf(char *out, size_t cap, const char *fmt, ...)` |
| `AT` | macro | `src/css_computed_more.c:45` | `#define AT(f)` |
| `IS` | macro | `src/css_computed_more.c:234` | `#define IS(x)` |
| `__attribute__` | function | `src/css_computed_more.c:19` | `__attribute__((format(printf, 2, 3))) static void add(wr *w, const char *fmt, ...)` |
| `at` | function | `src/css_computed_more.c:110` | `static int at(const css_style *s, size_t off)` |
| `background_image` | function | `src/css_computed_more.c:175` | `static void background_image(const css_style *s, wr *w)` |
| `box_shadow` | function | `src/css_computed_more.c:152` | `static void box_shadow(const css_style *s, wr *w)` |
| `ccm_matrix` | function | `src/css_computed_more.c:132` | `size_t ccm_matrix(char *out, size_t cap, const cmo_vals *v, double bw, double bh)` |
| `ccm_more` | function | `src/css_computed_more.c:290` | `size_t ccm_more(const ccm_input *in, const char *prop, char *out, size_t cap)` |
| `colour` | function | `src/css_computed_more.c:33` | `static void colour(wr *w, int c)` |
| `filter` | function | `src/css_computed_more.c:160` | `static void filter(const css_style *s, wr *w)` |
| `flow_relative` | function | `src/css_computed_more.c:204` | `static int flow_relative(const ccm_input *in, const char *prop, char *out, size_t cap, size_t *n)` |
| `kw` | struct | `src/css_computed_more.c:44` | `` |
| `lp` | function | `src/css_computed_more.c:113` | `static void lp(wr *w, int px, int pm)` |
| `neg` | function | `src/css_computed_more.c:30` | `static int neg(int v)` |
| `shadow_layer` | function | `src/css_computed_more.c:146` | `static void shadow_layer(wr *w, int c, const int v[4], int inset)` |
| `special` | function | `src/css_computed_more.c:232` | `static int special(const ccm_input *in, const char *p, wr *w)` |
| `text_colour` | function | `src/css_computed_more.c:39` | `static int text_colour(const ccm_input *in)` |
| `tracks` | function | `src/css_computed_more.c:196` | `static void tracks(wr *w, int n, const int *t)` |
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
| `drop_copy_text` | function | `src/css_dispatch.c:953` | `static void drop_copy_text(char *dst, size_t cap, const char *src)` |
| `drop_record` | function | `src/css_dispatch.c:972` | `void drop_record(css_drop_log *log, const char *prop, const char *val, int cause)` |
| `emit_scroll_side` | function | `src/css_dispatch.c:39` | `static int emit_scroll_side(css_decl *dst, int cap, int slot, const char *v, int padding)` |
| `final_layer_color` | function | `src/css_dispatch.c:101` | `static void final_layer_color(const char *whole, css_decl *dst, int n,                           ...` |
| `here` | function | `src/css_dispatch.c:666` | `* servers have no form here (fail closed). */ int o = csel_ci_eq(val, "none") ? CSS_SVG_PAINT_NONE : interp_color(val);` |
| `interpret_prop` | function | `src/css_dispatch.c:1018` | `int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap,                    ...` |
| `interpret_prop_dispatch` | function | `src/css_dispatch.c:114` | `static int interpret_prop_dispatch(const char *prop, const char *val, css_decl *dst, int cap,    ...` |
| `interpret_prop_value` | function | `src/css_dispatch.c:918` | `static int interpret_prop_value(const char *prop, const char *val, css_decl *dst, int cap,       ...` |
| `last_comma_item` | function | `src/css_dispatch.c:82` | `static const char *last_comma_item(const char *v)` |
| `raw_add` | function | `src/css_dispatch.c:998` | `int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl)` |
| `sentinel` | function | `src/css_dispatch.c:446` | `* cascade carries as the currentColor sentinel (in `color` the two are the * same thing);` |
| `settle_wide` | function | `src/css_dispatch.c:893` | `static void settle_wide(const char *val, css_decl *d, int n)` |
| `slots` | function | `src/css_dispatch.c:304` | `* expand to several slots (border / box-shadow / outline / flex). */ if (strcmp(prop, "top") == 0) return...` |
| `wide_claim` | function | `src/css_dispatch.c:852` | `static int wide_claim(const char *prop, css_decl *dst, int cap,                       char (*urlt...` |
| `written` | function | `src/css_dispatch.c:47` | `* sides must parse or nothing is written (a shorthand is atomic). */ static int expand_scroll_box...` |
| `axis` | function | `src/css_expand.c:464` | `* bare center displaces it to the free axis (`center right` = x:right, y:center).  * Any other co...` |
| `blur` | function | `src/css_expand.c:413` | `* The painter consumes only blur(Npx), but ONE value owns the slot, as with `filter`: * `none` or a valid list...` |
| `cap` | function | `src/css_expand.c:687` | `* string past the cap (emit_content): a conforming declaration must not * count as a discard just because an icon...` |
| `content_drop_alt` | function | `src/css_expand.c:746` | `static void content_drop_alt(char *v)` |
| `content_string_end` | function | `src/css_expand.c:736` | `static const char *content_string_end(const char *p)` |
| `emit_content` | function | `src/css_expand.c:620` | `static int emit_content(css_decl *dst, int cap, const char *str,                         char (*c...` |
| `emit_radius_corner` | function | `src/css_expand.c:49` | `int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val)` |
| `empty` | function | `src/css_expand.c:774` | `* the slot with an explicit empty (ival -1) instead of dropping, or a * lower-priority string would leak through and...` |
| `expand_backdrop_filter` | function | `src/css_expand.c:418` | `int expand_backdrop_filter(const char *val, css_decl *dst, int cap)` |
| `expand_bg_size` | function | `src/css_expand.c:580` | `int expand_bg_size(const char *val, css_decl *dst, int cap)` |
| `expand_column_rule` | function | `src/css_expand.c:236` | `int expand_column_rule(const char *val, css_decl *dst, int cap)` |
| `expand_columns` | function | `src/css_expand.c:183` | `int expand_columns(const char *val, css_decl *dst, int cap)` |
| `expand_content` | function | `src/css_expand.c:765` | `int expand_content(const char *decl, css_decl *dst, int cap,                           char (*con...` |
| `expand_content_attr` | function | `src/css_expand.c:632` | `static int expand_content_attr(const char *val, css_decl *dst, int cap,                          ...` |
| `expand_counter_decls` | function | `src/css_expand.c:718` | `int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap,              ...` |
| `expand_flex_flow` | function | `src/css_expand.c:214` | `int expand_flex_flow(const char *val, css_decl *dst, int cap)` |
| `expand_grid_area` | function | `src/css_expand.c:889` | `int expand_grid_area(const char *val, css_decl *dst, int cap)` |
| `expand_grid_area_lines` | function | `src/css_expand.c:855` | `static int expand_grid_area_lines(const char *val, css_decl *dst, int cap)` |
| `expand_grid_areas` | function | `src/css_expand.c:827` | `int expand_grid_areas(const char *val, css_decl *dst, int cap,                              char ...` |
| `expand_grid_line` | function | `src/css_expand.c:880` | `int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end)` |
| `expand_grid_template` | function | `src/css_expand.c:928` | `int expand_grid_template(const char *val, css_decl *dst, int cap,                                ...` |
| `expand_outline` | function | `src/css_expand.c:134` | `int expand_outline(const char *val, css_decl *dst, int cap)` |
| `filter_paren_body` | function | `src/css_expand.c:277` | `static const char *filter_paren_body(char *tok, const char *fn, size_t fnlen)` |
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
| `item` | function | `src/css_expand.c:290` | `* timing list takes its first item (CSS Animations/Transitions 1: with one  * transition/animatio...` |
| `order` | function | `src/css_expand.c:378` | `* declaration order (dx, dy, optional blur >= 0);` |
| `LIST` | function | `src/css_expand_fx.c:632` | `* transform FUNCTION LIST (CSS Transforms 1 3). * * Contract: space-separated functions apply in order and compose...` |
| `box_shadow_layer` | function | `src/css_expand_fx.c:14` | `static int box_shadow_layer(const char *val, size_t len, int out[6])` |
| `column` | function | `src/css_expand_fx.c:115` | `* column (`flex: 1 1 0%`);` |
| `copy_trim` | function | `src/css_expand_fx.c:286` | `size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)` |
| `declaration` | function | `src/css_expand_fx.c:50` | `* invalid layer drops the whole declaration (fail closed). `none` is an explicit  * no-shadow. ur...` |
| `expand_clip_path` | function | `src/css_expand_fx.c:1315` | `int expand_clip_path(const char *val, css_decl *dst, int cap)` |
| `expand_flex` | function | `src/css_expand_fx.c:136` | `int expand_flex(const char *val, css_decl *dst, int cap)` |
| `expand_gap` | function | `src/css_expand_fx.c:1212` | `int expand_gap(const char *val, css_decl *dst, int cap)` |
| `expand_transform_list` | function | `src/css_expand_fx.c:966` | `* LISTS compose in order through expand_transform_list (CSS Transforms 1 3);` |
| `expand_transform_origin` | function | `src/css_expand_fx.c:1180` | `int expand_transform_origin(const char *val, css_decl *dst, int cap)` |
| `font_list_alias` | function | `src/css_expand_fx.c:1362` | `void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap)` |
| `font_list_norm` | function | `src/css_expand_fx.c:1396` | `static int font_list_norm(const char *val, char *out, size_t cap)` |
| `function` | function | `src/css_expand_fx.c:970` | `* transform function (perspective/rotate3d/...), or unparseable syntax,  * rejects the WHOLE decl...` |
| `has_double_dash` | function | `src/css_expand_fx.c:352` | `int has_double_dash(const char *p, size_t n)` |
| `interp_align_kw` | function | `src/css_expand_fx.c:181` | `int interp_align_kw(const char *v, int allow_auto, int allow_dist)` |
| `interp_box_orient` | function | `src/css_expand_fx.c:223` | `int interp_box_orient(const char *v)` |
| `interp_flex_basis` | function | `src/css_expand_fx.c:102` | `int interp_flex_basis(const char *v, int *out)` |
| `interp_flex_direction` | function | `src/css_expand_fx.c:205` | `int interp_flex_direction(const char *v)` |
| `interp_flex_factor` | function | `src/css_expand_fx.c:92` | `int interp_flex_factor(const char *v)` |
| `interp_flex_line_pack` | function | `src/css_expand_fx.c:250` | `int interp_flex_line_pack(const char *v)` |
| `interp_flex_wrap` | function | `src/css_expand_fx.c:260` | `int interp_flex_wrap(const char *v)` |
| `interp_grid_flow` | function | `src/css_expand_fx.c:268` | `int interp_grid_flow(const char *v)` |
| `matrix` | function | `src/css_expand_fx.c:543` | `* * Contract: the matrix() branch's math, shared so the single-function and * list paths cannot disagree. Skew lands...` |
| `origin_component` | function | `src/css_expand_fx.c:1154` | `static int origin_component(const char *tok, int axis, int *out)` |
| `parse_angle_deg` | function | `src/css_expand_fx.c:963` | `* parse_angle_deg (any of deg/grad/rad/turn, fractional allowed, rounded to * whole degrees);` |
| `parse_matrix6` | function | `src/css_expand_fx.c:596` | `static int parse_matrix6(const char *p, size_t argn, double m6[6])` |
| `parse_numlist` | function | `src/css_expand_fx.c:573` | `static int parse_numlist(const char *p, size_t argn, double *m6, int count)` |
| `property` | function | `src/css_expand_fx.c:1271` | `* error drops the whole property (fail closed). */ int expand_clip(const char *val, css_decl *dst...` |
| `selector_matches_root` | function | `src/css_expand_fx.c:409` | `int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m,                 ...` |
| `shorthand` | function | `src/css_expand_fx.c:1236` | `* An uninterpretable token drops the whole shorthand (fail closed). */ int expand_place(const cha...` |
| `shorthand` | function | `src/css_expand_fx.c:1483` | `* generic bucket keeps the rest of the shorthand (same net effect as the  * font-family longhand ...` |
| `split_top_args` | function | `src/css_expand_fx.c:609` | `static int split_top_args(const char *s, size_t n, size_t *starts, size_t *stops,                ...` |
| `strip_important` | function | `src/css_expand_fx.c:305` | `int strip_important(char *val)` |
| `subject_may_be_root` | function | `src/css_expand_fx.c:361` | `static int subject_may_be_root(const char *s, size_t a, size_t b, const char *root_scope)` |
| `tr_decompose` | function | `src/css_expand_fx.c:550` | `int tr_decompose(const double m[6], int *tx, int *ty, int *rot,                         int *sx, ...` |
| `tr_mul` | function | `src/css_expand_fx.c:530` | `void tr_mul(double out[6], const double l[6], const double r[6])` |
| `translate3d` | function | `src/css_expand_fx.c:639` | `* translate3d()/translateZ() flatten to their 2D projection (a 2D engine  * renders z as nothing,...` |
| `translateX` | function | `src/css_expand_fx.c:959` | `* translateX()/translateY() offsets in px via interp_len (allow_auto=0 -- %, * viewport units and bare non-calc...` |
| `translateZ` | function | `src/css_expand_fx.c:968` | `* translateZ(), rotateX(0) and rotateY(0) emit the identity (with the stacking * context Firefox builds);` |
| `var` | function | `src/css_expand_fx.c:330` | `* cvr_resolve then substitutes var() references when a declaration's value is  * interpreted (par...` |
| `writing` | function | `src/css_expand_fx.c:1440` | `* Wide keywords claim BOTH slots without writing (inheritance then flows, as  * the tail does for...` |
| `CG_RAD_FLOOR` | macro | `src/css_gradient.c:844` | `#define CG_RAD_FLOOR` |
| `CG_RAD_PM_MAX` | macro | `src/css_gradient.c:676` | `#define CG_RAD_PM_MAX` |
| `CG_RAD_PX_MAX` | macro | `src/css_gradient.c:677` | `#define CG_RAD_PX_MAX` |
| `CG_RAD_TOKENS` | macro | `src/css_gradient.c:675` | `#define CG_RAD_TOKENS` |
| `CG_SQRT2` | macro | `src/css_gradient.c:845` | `#define CG_SQRT2` |
| `CSS_GRAD_STOPS_MAX` | function | `src/css_gradient.c:241` | `* CSS_GRAD_STOPS_MAX (stops past the cap are kept out unvalidated), or 0 when  * the gradient fai...` |
| `bg_layer_tokens_ok` | function | `src/css_gradient.c:551` | `static int bg_layer_tokens_ok(const char *s)` |
| `cg_dmax` | function | `src/css_gradient.c:848` | `static double cg_dmax(double a, double b)` |
| `cg_dmin` | function | `src/css_gradient.c:847` | `static double cg_dmin(double a, double b)` |
| `cg_expand_background` | function | `src/css_gradient.c:591` | `int cg_expand_background(const char *val, css_decl *dst, int cap,                              ch...` |
| `cg_first_url` | function | `src/css_gradient.c:459` | `int cg_first_url(const char *val, char *out, size_t outcap)` |
| `cg_parse_linear` | function | `src/css_gradient.c:887` | `int cg_parse_linear(const char *fn, int *angle, int *colors, int *positions)` |
| `cg_parse_num` | function | `src/css_gradient.c:13` | `static int cg_parse_num(const char *s, double *out, const char **endp)` |
| `cg_parse_radial_prelude` | function | `src/css_gradient.c:760` | `int cg_parse_radial_prelude(const char *seg, cg_radial *out)` |
| `cg_radial_geometry` | function | `src/css_gradient.c:850` | `void cg_radial_geometry(const cg_radial *r, double w, double h,                         double *c...` |
| `cg_radial_len_px` | function | `src/css_gradient.c:836` | `double cg_radial_len_px(int enc, double dim)` |
| `cg_wide_keyword` | function | `src/css_gradient.c:18` | `static int cg_wide_keyword(const char *v)` |
| `conic_prelude` | function | `src/css_gradient.c:111` | `static int conic_prelude(const char *seg, int *angle)` |
| `declaration` | function | `src/css_gradient.c:544` | `* declaration (fail closed);` |
| `downstream` | function | `src/css_gradient.c:483` | `* happens downstream (render_doc.c), gated by caps.images like an <img>. */ int cg_expand_bg_imag...` |
| `emit_gradient` | function | `src/css_gradient.c:352` | `static int emit_gradient(css_decl *dst, int cap, int angle, int nstops,                          ...` |
| `emit_radial_geom` | function | `src/css_gradient.c:466` | `static int emit_radial_geom(css_decl *dst, int cap, const cg_radial *r)` |
| `find_gradient_call` | function | `src/css_gradient.c:77` | `static int find_gradient_call(const char *v, const char *fn, size_t *start,                      ...` |
| `find_radial_gradient` | function | `src/css_gradient.c:421` | `static int find_radial_gradient(const char *v, size_t *start, size_t *end,                       ...` |
| `grad_stop_pos` | function | `src/css_gradient.c:210` | `static int grad_stop_pos(const char *pp, int conic, const char **endp)` |
| `gradient` | function | `src/css_gradient.c:28` | `* or fewer than 2 stops drop the gradient (and, for the `background` shorthand,  * the whole decl...` |
| `pool` | function | `src/css_gradient.c:479` | `* pool (gradient explicitly reset);` |
| `rad_ieq` | function | `src/css_gradient.c:679` | `static int rad_ieq(const char *a, const char *b)` |
| `rad_is_len_start` | function | `src/css_gradient.c:717` | `static int rad_is_len_start(const char *t)` |
| `rad_len` | function | `src/css_gradient.c:687` | `static int rad_len(const char *tok, int *enc)` |
| `rad_parse_position` | function | `src/css_gradient.c:731` | `static int rad_parse_position(char (*tok)[CSS_VAL_TOK_MAX], int n, int *cx, int *cy)` |
| `rad_pos_kw` | function | `src/css_gradient.c:722` | `static int rad_pos_kw(const char *t, int *axis)` |
| `rad_pos_len` | function | `src/css_gradient.c:709` | `static int rad_pos_len(const char *tok, int *enc)` |
| `sRGB` | function | `src/css_gradient.c:154` | `* sRGB (spec/css_gradient.md §3b). */ static int strip_interp(char *seg)` |
| `HAS_MAX_NODES` | macro | `src/css_has.c:13` | `#define HAS_MAX_NODES` |
| `attr` | function | `src/css_has.c:56` | `static const char *attr(node_ref n, const char *name, size_t *len)` |
| `cch_state_bits` | function | `src/css_has.c:24` | `unsigned cch_state_bits(const cch_state *s, const void *dom_node)` |
| `chain_ok` | function | `src/css_has.c:178` | `static int chain_ok(const css_sel *sel, int idx, node_ref n, node_ref anchor, int *budget)` |
| `compound_ok` | function | `src/css_has.c:137` | `static int compound_ok(const css_sel *sel, const css_sub_sel *sub, node_ref n, int *budget)` |
| `covers` | function | `src/css_has.c:18` | `static int covers(node_ref e, const void *el)` |
| `csel_has_matches` | function | `src/css_has.c:212` | `int csel_has_matches(const css_sel *sel, const css_pseudo_match *pm, const void *dom_node)` |
| `csel_node_state` | function | `src/css_has.c:35` | `unsigned csel_node_state(const void *dom_node)` |
| `has_class` | function | `src/css_has.c:123` | `static int has_class(const char *list, size_t len, const char *cls)` |
| `is_edge` | function | `src/css_has.c:67` | `static int is_edge(node_ref n, int forward, int of_type)` |
| `is_element` | function | `src/css_has.c:41` | `static int is_element(node_ref n)` |
| `kept_attr` | function | `src/css_has.c:49` | `static const char *kept_attr(lxb_dom_attr_t *a, size_t *len)` |
| `local_name` | function | `src/css_has.c:62` | `static const char *local_name(node_ref n, size_t *len)` |
| `name_is` | function | `src/css_has.c:73` | `static int name_is(node_ref n, const char *const *names)` |
| `nested_ok` | function | `src/css_has.c:165` | `static int nested_ok(const css_sel *sel, int idx, node_ref n, int *budget)` |
| `next_in` | function | `src/css_has.c:198` | `static node_ref next_in(node_ref n, node_ref top, int descend)` |
| `node_pseudo` | function | `src/css_has.c:81` | `static int node_pseudo(int kind, node_ref n)` |
| `sibling` | function | `src/css_has.c:43` | `static node_ref sibling(node_ref n, int forward)` |
| `subtree_has` | function | `src/css_has.c:204` | `static int subtree_has(const css_sel *sel, int idx, node_ref top, node_ref anchor, int deep, int ...` |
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

Next: [SYMBOLS_p16.md](SYMBOLS_p16.md)
