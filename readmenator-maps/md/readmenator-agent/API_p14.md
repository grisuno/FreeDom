# API (page 14 of 26)
Previous: [API_p13.md](API_p13.md)

## src/css_box.c
Depends on: `include/css.h`, `include/css_box.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_select.h`, `include/css_values.h`
- `cb_parse_num` (function) `src/css_box.c:14` `static int cb_parse_num(const char *s, double *out, const char **endp)`
- `cb_wide_keyword` (function) `src/css_box.c:19` `static int cb_wide_keyword(const char *v)`
- `cb_copy_trim` (function) `src/css_box.c:26` `static size_t cb_copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)`
- `cb_length_px` (function) `src/css_box.c:50` `int cb_length_px(const char *v, double *px)` -- Resolves a NUL-terminated <length> token to px through the canonical resolver.
- `cb_interp_align` (function) `src/css_box.c:55` `int cb_interp_align(const char *v)`
- `RELATIVE` (function) `src/css_box.c:64` `* or RELATIVE (of the inherited size). Absolute: px/pt/rem/viewport units and the * absolute keywords. Relative: em...`
- `font_units` (function) `src/css_box.c:73` `static int font_units(double ratio)`
- `cb_interp_fontsize_ex` (function) `src/css_box.c:77` `int cb_interp_fontsize_ex(const char *v, int *abs_out)`
- `cb_interp_lineheight` (function) `src/css_box.c:150` `int cb_interp_lineheight(const char *v)` -- line-height as a percent of the natural line box.
- `cb_lineheight_is_length` (function) `src/css_box.c:199` `int cb_lineheight_is_length(const char *v, int line)`
- `cb_interp_weight` (function) `src/css_box.c:208` `int cb_interp_weight(const char *v)`
- `cb_interp_style` (function) `src/css_box.c:218` `int cb_interp_style(const char *v)`
- `cb_interp_textdeco` (function) `src/css_box.c:228` `int cb_interp_textdeco(const char *v)` -- text-decoration / text-decoration-line: OR of the line keywords underline / overline / line-through found in the...
- `cb_interp_display` (function) `src/css_box.c:248` `int cb_interp_display(const char *v)`
- `cb_interp_gap` (function) `src/css_box.c:332` `int cb_interp_gap(const char *v)` -- One gap length.
- `cb_interp_justify` (function) `src/css_box.c:339` `int cb_interp_justify(const char *v)`
- `repeat` (function) `src/css_box.c:360` `* repeat(<positive-integer>, <track-list>) into (count * tracks-in-pattern). * repeat(auto-fill|...) /...`
- `cb_starts_with_ci` (function) `src/css_box.c:371` `static int cb_starts_with_ci(const char *s, const char *pre)`
- `count_tracks` (function) `src/css_box.c:377` `static int count_tracks(const char *s, size_t n)`
- `track_minmax_min` (function) `src/css_box.c:385` `static int track_minmax_min(const char *tok)` -- The encoded `minmax()` minimum of ONE track token (spec/grid_minmax.md): 0 when the token is not a minmax, a...
- `resolve` (function) `src/css_box.c:416` `* only columns resolve (spec/grid_tracks.md). */ static int track_size_of(const char *tok);`
- `col_size_of` (function) `src/css_box.c:418` `static int col_size_of(const char *tok)`
- `track_size_of` (function) `src/css_box.c:448` `static int track_size_of(const char *tok)` -- Size of ONE track token: `<N>fr` -> -(N*100); a px/em/rem length -> px (> 0); minmax(a,b) -> the size of its max...
- `count_one_repeat` (function) `src/css_box.c:478` `static int count_one_repeat(const char *s, size_t tokstart, size_t toklen,
                      ...`
- `walk_tracks` (function) `src/css_box.c:525` `static int walk_tracks(const char *s, size_t n, int *sizes, int *mins, int szcap, int *pos)`
- `cb_expand_grid_auto_cols` (function) `src/css_box.c:580` `int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap)` -- grid-auto-columns: one track, the size of every implicit column.
- `track_min_of` (function) `src/css_box.c:607` `static int track_min_of(const char *tok)` -- Minimum width of ONE track token for repeat(auto-fill): minmax(a,b) takes a's length; a plain track takes itself....
- `expand_auto_fill` (function) `src/css_box.c:645` `static int expand_auto_fill(const char *val, css_decl *dst, int cap)` -- repeat(auto-fill|auto-fit, <single-track pattern>) tried as a whole value: returns 1 and emits grid_cols = -min_px...
- `cb_expand_grid_template_cols` (function) `src/css_box.c:723` `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap)` -- grid-template-columns: track count PLUS the first CSS_GRID_TRACKS_MAX track sizes, emitted in lock-step (P_GRIDCOLS...
- `cb_expand_grid_template_rows` (function) `src/css_box.c:749` `int cb_expand_grid_template_rows(const char *val, css_decl *dst, int cap)`
- `accepts` (function) `src/css_box.c:809` `* itself accepts (no %: this engine has no containing block to resolve it * against, so calc() cannot reach further...`
- `calc_skip_ws` (function) `src/css_box.c:844` `static void calc_skip_ws(calc_parser *p)`
- `calc_match_fn` (function) `src/css_box.c:851` `static int calc_match_fn(calc_parser *p, const char *name)` -- basis > 0: what a percentage is compared against inside min()/max()/clamp(); 0 = unknown, and * then a percentage...
- `calc_piecewise` (function) `src/css_box.c:878` `static double calc_piecewise(const calc_val *args, int nargs, int want_pct)` -- Shared by BOTH symbolic components: the percentage is piecewise for exactly the same reason the em derivative is...
- `calc_winner` (function) `src/css_box.c:889` `static int calc_winner(const calc_val *args, int nargs, int kind, double basis)` -- same reason the em derivative is -- which operand min()/max()/clamp() selects depends on the containing block, which...
- `calc_mathfn` (function) `src/css_box.c:907` `static int calc_mathfn(calc_parser *p, calc_val *out, int depth, int kind)` -- min()/max()/clamp() (2026-07-10): comma-separated full expressions, every argument the same shape (all lengths or...
- `calc_term` (function) `src/css_box.c:1031` `static int calc_term(calc_parser *p, calc_val *out, int depth)` -- out->pct = num; out->is_length = 1;   /* a <percentage> is dimensional, like a length ++p->i; return 1; } out->px =...
- `calc_expr` (function) `src/css_box.c:1058` `static int calc_expr(calc_parser *p, calc_val *out, int depth)`
- `calc_eval_full` (function) `src/css_box.c:1080` `static int calc_eval_full(const char *v, size_t vlen, double *out_px, double *out_em,
           ...` -- Evaluates the inside of a calc(...) (v[0,vlen), the "calc(" prefix and matching ")" already stripped by the caller).
- `calc_eval_em` (function) `src/css_box.c:1094` `static int calc_eval_em(const char *v, size_t vlen, double *out_em)` -- static int calc_eval_full(const char *v, size_t vlen, double *out_px, double *out_em, double *out_pct) { calc_parser...
- `calc_unwrap` (function) `src/css_box.c:1102` `static int calc_unwrap(const char *s, size_t *inner_start, size_t *inner_len)` -- True if s (already trimmed) is a "calc(...)" call spanning the whole string (case-insensitive keyword, balanced...
- `calc_fn_kind` (function) `src/css_box.c:1154` `static int calc_fn_kind(calc_parser *p)` -- calc_val r; if (!calc_mathfn(&p, &r, 0, kind)) return 0; calc_skip_ws(&p); if (p.i != n || !r.is_length) return 0...
- `lp3_of` (function) `src/css_box.c:1161` `static cb_lp3 lp3_of(const calc_val *c)`
- `cb_math_bounds` (function) `src/css_box.c:1169` `int cb_math_bounds(const char *v, cb_lp3 *mid, cb_lp3 *lo, cb_lp3 *hi)`
- `pick_basis` (function) `src/css_box.c:1207` `static double pick_basis(const char *prop, double vw, double vh)` -- What a percentage of prop is compared against when the containing block is not known yet: the viewport, on the axis...
- `cb_math_pick` (function) `src/css_box.c:1223` `int cb_math_pick(const char *prop, const char *v, double vw, double vh, char *out, size_t cap)`
- `cb_math_length_px` (function) `src/css_box.c:1262` `int cb_math_length_px(const char *v, double *px)`
- `cb_interp_len_px` (function) `src/css_box.c:1271` `int cb_interp_len_px(const char *v, double *px)`
- `cb_interp_len` (function) `src/css_box.c:1278` `int cb_interp_len(const char *v, int allow_auto, int *out)`
- `pct_slot_of` (function) `src/css_box.c:1307` `static int pct_slot_of(int slot)` -- The css_pct_slot mirroring a px length slot, or -1 when the property does not accept the <length-percentage> type.
- `cb_value_em_milli` (function) `src/css_box.c:1357` `int cb_value_em_milli(const char *v)` -- The font-relative derivative of `v`, in thousandths of an em, saturating at CSS_EM_MILLI_MAX.
- `cb_clip_inset` (function) `src/css_box.c:1392` `int cb_clip_inset(const char *val, int px[4], int pm[4])`
- `cb_interp_lp` (function) `src/css_box.c:1426` `int cb_interp_lp(const char *v, int allow_auto, int allow_pct,
                     int *out_px, ...`
- `term` (function) `src/css_box.c:1433` `* the same expression and failed closed on the percentage term (its property * may not accept one);`
- `cb_emit_len` (function) `src/css_box.c:1530` `int cb_emit_len(css_decl *dst, int cap, int slot, const char *val,
                    int allow_...`
- `interp_len` (function) `src/css_box.c:1631` `* this file that might hand a token to interp_len (transitively: margin/padding/
 * inset, flex-b...`
- `cb_expand_box2` (function) `src/css_box.c:1704` `int cb_expand_box2(const char *val, int slot_start, int slot_end,
                       int allo...` -- Expands a two-slot logical shorthand (margin-inline / padding-block / inset-inline: one value sets both sides, two...

## src/css_cascade.c
Depends on: `src/css_internal.h`
- `css_resolve_anim_keyframes` (function) `src/css_cascade.c:14` `void css_resolve_anim_keyframes(css_style *s, const css_sheet *sheet);`
- `cand_cmp` (function) `src/css_cascade.c:17` `static int cand_cmp(const void *pa, const void *pb)`
- `cq_container_box` (function) `src/css_cascade.c:81` `static void cq_container_box(const css_element *el, double *w, double *h)` -- The element's nearest query container's content box for container query units: cqw/cqi from the nearest inline-size...
- `cq_resolve_text` (function) `src/css_cascade.c:94` `static int cq_resolve_text(char *v, size_t cap, const css_element *el, const css_sheet *sheet)` -- Rewrites container query units of v in place against el's container (spec/css_length.md * section 12).
- `apply_var_source` (function) `src/css_cascade.c:107` `static void apply_var_source(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
        ...`
- `apply_rule` (function) `src/css_cascade.c:146` `static void apply_rule(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
              ...` -- Applies one matched rule. es == NULL: the page-global meaning of every var() (markers skipped, their spans applied).
- `fold_font_relative` (function) `src/css_cascade.c:194` `static void fold_font_relative(css_style *o, int *wi, int *ws, int *wo,
                         ...` -- computed font-size.
- `lp_at` (function) `src/css_cascade.c:241` `static double lp_at(int px, int pm, double basis)` -- css_decl folded = { .prop = slot, .ival = css_round_clamp(px, -CSS_LEN_MAX, CSS_LEN_MAX), .important = wi[slot]...
- `meet_bound` (function) `src/css_cascade.c:248` `static void meet_bound(int *px, int *pm, const int bound[2], int is_max, double basis)` -- min-/max- (px, pm) meets one bound of the size itself: the tighter one stays, compared at a * containing block as...
- `fold_size_bounds` (function) `src/css_cascade.c:257` `static void fold_size_bounds(css_style *o, const int *wi, const int *ws, const int *wo,
         ...`
- `css_resolve_el` (function) `src/css_cascade.c:277` `css_style css_resolve_el(const css_sheet *sheet, const css_element *el,
                         ...`
- `css_resolve_el_ex` (function) `src/css_cascade.c:282` `css_style css_resolve_el_ex(const css_sheet *sheet, const css_element *el,
                      ...`
- `pseudo_of` (function) `src/css_cascade.c:289` `static int pseudo_of(int which)` -- } css_style css_resolve_el(const css_sheet *sheet, const css_element *el, const char *inline_style, size_t...
- `css_resolve_pseudo` (function) `src/css_cascade.c:298` `css_style css_resolve_pseudo(const css_sheet *sheet, const css_element *el, int which)`
- `resolve_core` (function) `src/css_cascade.c:309` `static css_style resolve_core(const css_sheet *sheet, const css_element *el,
                    ...` -- The cascade. want_pseudo 0 resolves the ELEMENT (a ::before/::after rule only hands it `content`)...
- `css_resolve` (function) `src/css_cascade.c:620` `css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id,
                  ...`
- `NULL` (function) `src/css_cascade.c:644` `* Sheet can be NULL (inline style, no @keyframes). */
void css_resolve_anim_keyframes(css_style *...`
- `css_font_face_count` (function) `src/css_cascade.c:676` `size_t css_font_face_count(const css_sheet *sheet)`
- `css_font_face_at` (function) `src/css_cascade.c:680` `int css_font_face_at(const css_sheet *sheet, size_t i,
                     char *family, size_t ...`
- `css_parse_inline` (function) `src/css_cascade.c:690` `css_style css_parse_inline(const char *style, size_t len)`
- `css_sheet_uses_containers` (function) `src/css_cascade.c:694` `int css_sheet_uses_containers(const css_sheet *sheet)`
- `css_sheet_uses_counters` (function) `src/css_cascade.c:702` `int css_sheet_uses_counters(const css_sheet *sheet)`
- `css_sheet_state_hit` (function) `src/css_cascade.c:712` `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const css_element *el)`
- `css_custom_value` (function) `src/css_cascade.c:718` `int css_custom_value(const css_sheet *sheet, const cvr_chain *vars, const char *name, char *out, ...`

## src/css_chain.c
Depends on: `include/css_chain.h`, `include/css_select.h`, `include/flat_tree.h`
- `cls_space` (function) `src/css_chain.c:53` `static int cls_space(char c)`
- `release_node` (function) `src/css_chain.c:100` `static void release_node(cch_node *node)`
- `release_nodes` (function) `src/css_chain.c:114` `static void release_nodes(cch_node *nodes, int n)` -- static void release_node(cch_node *node) { while (node != NULL) {   /* the node itself belongs to the caller, its...
- `capture_attrs` (function) `src/css_chain.c:121` `static void capture_attrs(cch_node *node, lxb_dom_element_t *e)` -- Captures every attribute (name lowercased) for [attr] selectors. id/class/style are attributes too, so [id=...]...
- `shadow_top_encapsulated` (function) `src/css_chain.c:176` `static int shadow_top_encapsulated(const lxb_dom_node_t *n)` -- n is a direct child of a shadow root that document rules must not reach.
- `fill_css_node` (function) `src/css_chain.c:186` `static void fill_css_node(lxb_dom_element_t *e, cch_node *node)` -- Fills *node with element e's tag/id/class tokens (no style=, no parent link yet). * Over-long tokens are simply...
- `sibling_position` (function) `src/css_chain.c:254` `static void sibling_position(lxb_dom_node_t *n, int *nth, int *nsib)` -- Computes the 1-based index of n among its ELEMENT siblings and the total element-sibling count (both walks bounded...
- `sibling_type_position` (function) `src/css_chain.c:272` `static void sibling_type_position(lxb_dom_node_t *n, int *nth, int *nsib)` -- Like sibling_position but only counts siblings with the SAME local name as n. * R2: for :nth-of-type() /...
- `count_children` (function) `src/css_chain.c:300` `static int count_children(lxb_dom_node_t *n)` -- Counts ALL child nodes (elements, text, comments) of the DOM element n. * R2: for :empty matching.
- `fill_structure` (function) `src/css_chain.c:308` `static void fill_structure(lxb_dom_node_t *n, css_element *e)` -- Counts ALL child nodes (elements, text, comments) of the DOM element n. * R2: for :empty matching. static int...
- `load_prev` (function) `src/css_chain.c:317` `static const css_element *load_prev(const css_element *e)` -- The view of the element before e, built when a `+` or `~` first reaches it: most selectors never do.
- `chain` (function) `src/css_chain.c:349` `* the ancestor chain (for descendant/child combinators), nth/nsib on every node * (so a zebra `tr:nth-child(even)...`
- `demand` (function) `src/css_chain.c:351` `* siblings of any of them load on demand (load_prev). Returns the subject css_element (&chain[0]....`
- `cch_element_style_vars` (function) `src/css_chain.c:400` `css_style cch_element_style_vars(lxb_dom_element_t *el, const css_sheet *sheet,
                 ...`
- `element_style_ls` (function) `src/css_chain.c:407` `static css_style element_style_ls(lxb_dom_element_t *el, const css_sheet *sheet,
                ...`
- `cch_path_on_style` (function) `src/css_chain.c:449` `void cch_path_on_style(cch_path *p, cch_style_fn fn, void *ctx)`
- `cch_path_new` (function) `src/css_chain.c:455` `cch_path *cch_path_new(void)`
- `path_truncate` (function) `src/css_chain.c:459` `static void path_truncate(cch_path *pa, int keep)`
- `cch_path_free` (function) `src/css_chain.c:466` `void cch_path_free(cch_path *pa)`
- `cch_element_style_path` (function) `src/css_chain.c:473` `css_style cch_element_style_path(cch_path *pa, lxb_dom_element_t *el, const css_sheet *sheet,
   ...`
- `cch_pseudo_style` (function) `src/css_chain.c:529` `css_style cch_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet, int which,
            ...`
- `cch_element_style` (function) `src/css_chain.c:545` `css_style cch_element_style(lxb_dom_element_t *el, const css_sheet *sheet)`
- `matches_in` (function) `src/css_chain.c:550` `static int matches_in(lxb_dom_element_t *el, const css_sel *sel, lxb_dom_element_t *scope)` -- size is the "parent" size its own em lengths resolve against. chain[0].el.font_size = font_size; chain[0].el.vars =...
- `cch_element_matches` (function) `src/css_chain.c:565` `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel)`
- `cch_element_matches_any` (function) `src/css_chain.c:569` `int cch_element_matches_any(lxb_dom_element_t *el, const css_sel *sels, size_t n)`
- `cch_element_matches_any_in` (function) `src/css_chain.c:573` `int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n,
            ...`
- `cch_set_target` (function) `src/css_chain.c:587` `int cch_set_target(lxb_dom_node_t *doc_node, lxb_dom_element_t *el)`
- `cch_state_of` (function) `src/css_chain.c:596` `cch_state *cch_state_of(lxb_dom_node_t *doc_node)`
- `cch_state_matters` (function) `src/css_chain.c:605` `int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now)`

## src/css_color.c
Depends on: `include/css_color.h`
- `ascii_lower` (function) `src/css_color.c:119` `static int ascii_lower(int c)`
- `hex_val` (function) `src/css_color.c:123` `static int hex_val(int c)`
- `normalize` (function) `src/css_color.c:132` `static int normalize(const char *token, char *out)` -- Trims surrounding ASCII spaces and lowercases into out (CC_TOKEN_MAX bytes). * Returns 0, or -1 if the trimmed token...
- `parse_hex` (function) `src/css_color.c:146` `static int parse_hex(const char *s, cc_rgb *out)` -- static int normalize(const char *token, char *out) { size_t start = 0; while (token[start] == ' ' || token[start] ==...
- `cc_cws` (function) `src/css_color.c:226` `static void cc_cws(cc_cp *c)`
- `cc_cfactor` (function) `src/css_color.c:229` `static int cc_cfactor(cc_cp *c, cc_cv *out, int depth)`
- `cc_cterm` (function) `src/css_color.c:250` `static int cc_cterm(cc_cp *c, cc_cv *out, int depth)`
- `cc_cexpr` (function) `src/css_color.c:269` `static int cc_cexpr(cc_cp *c, cc_cv *out, int depth)`
- `cc_fold_calc` (function) `src/css_color.c:285` `static int cc_fold_calc(const char **b, const char **e, char *buf, size_t cap)` -- When [*b, *e) is exactly one calc(...), folds it into buf (cap bytes) and repoints the span there.
- `cc_round` (function) `src/css_color.c:305` `static long cc_round(double v)` -- cc_cv r; if (cc_cfactor(&c, &r, 0) != 0) return -1; cc_cws(&c); if (c.p != y || r.v != r.v) return -1; if (r.v >...
- `parse_component` (function) `src/css_color.c:310` `static int parse_component(const char *b, const char *e, int is_alpha, int *out)` -- Parses one rgb() component in [b, e).
- `parse_hsl_comp` (function) `src/css_color.c:343` `static int parse_hsl_comp(const char *b, const char *e, int is_hue, int *out)` -- Parses one hsl() component: H is integer 0..360, S/L are 0%..100%. * Returns 0 / -1.
- `span` (function) `src/css_color.c:431` `* span (when a slash is present) into ab/ae, and returns the component count,
 * or -1. Bounded: ...`
- `parse_func` (function) `src/css_color.c:508` `static int parse_func(const char *s, cc_rgb *out)` -- Parses the functional rgb()/rgba()/hsl()/hsla() form (lowercased token).
- `lab_comp` (function) `src/css_color.c:581` `static int lab_comp(const char *b, const char *e, double pct_ref, int is_hue, double *out)` -- One component: a <number>, a <percentage> (scaled so 100% == pct_ref), `none` * (0), or -- when is_hue -- an <angle>...
- `srgb_encode` (function) `src/css_color.c:609` `static unsigned char srgb_encode(double lin)`
- `oklab_to_rgb` (function) `src/css_color.c:616` `static void oklab_to_rgb(double L, double a, double b, cc_rgb *out)`
- `lab_to_rgb` (function) `src/css_color.c:627` `static void lab_to_rgb(double L, double a, double b, cc_rgb *out)` -- return (unsigned char)cc_round(v * 255.0); } static void oklab_to_rgb(double L, double a, double b, cc_rgb *out) {...
- `parse_lab_family` (function) `src/css_color.c:643` `static int parse_lab_family(const char *s, cc_rgb *out)` -- double fy = (L + 16.0) / 116.0, fx = a / 500.0 + fy, fz = fy - b / 200.0; double xr = (fx * fx * fx > e) ? fx * fx *...
- `named_cmp` (function) `src/css_color.c:681` `static int named_cmp(const void *key, const void *element)`
- `parse_named` (function) `src/css_color.c:715` `static int parse_named(const char *s, cc_rgb *out)`
- `cc_parse` (function) `src/css_color.c:728` `cc_status cc_parse(const char *token, cc_rgb *out)`
- `strncmp` (function) `src/css_color.c:743` `strncmp(buf, "oklab(", 6) == 0 || strncmp(buf, "oklch(", 6) == 0)`
- `cc_pack` (function) `src/css_color.c:768` `int cc_pack(cc_rgb c)`
- `cc_unpack` (function) `src/css_color.c:772` `cc_rgb cc_unpack(int packed)`

## src/css_computed.c
Depends on: `include/css_computed.h`
- `put` (function) `src/css_computed.c:9` `static size_t put(char *out, size_t cap, const char *s)`
- `putf` (function) `src/css_computed.c:17` `static size_t putf(char *out, size_t cap, const char *fmt, ...)`
- `put_rgb` (function) `src/css_computed.c:26` `static size_t put_rgb(char *out, size_t cap, int rgb, int alpha_pct)`
- `put_len` (function) `src/css_computed.c:37` `static size_t put_len(char *out, size_t cap, int v, const char *unset_text)`
- `put_lp` (function) `src/css_computed.c:43` `static size_t put_lp(char *out, size_t cap, int v, int pm, const char *unset_text)` -- if (alpha_pct == 0) return putf(out, cap, "rgba(%d, %d, %d, 0)", r, g, b); if (alpha_pct % 10 == 0) return putf(out...
- `put_enum` (function) `src/css_computed.c:50` `static size_t put_enum(char *out, size_t cap, int v, const char *const *names, size_t n,
        ...`
- `ccm_ua_display` (function) `src/css_computed.c:57` `const char *ccm_ua_display(const char *tag)` -- The HTML Rendering UA sheet's `display` for a tag when the cascade declared none * (the engine keeps block-ness of...
- `f_display_own` (function) `src/css_computed.c:85` `static size_t f_display_own(const ccm_input *in, char *out, size_t cap)`
- `f_display` (function) `src/css_computed.c:108` `static size_t f_display(const ccm_input *in, char *out, size_t cap)` -- CSS Display 3 2.7: the computed value of a flex/grid item, a float or an out-of-flow box is the * block-level...
- `f_position` (function) `src/css_computed.c:119` `static size_t f_position(const ccm_input *in, char *out, size_t cap)`
- `f_visibility` (function) `src/css_computed.c:124` `static size_t f_visibility(const ccm_input *in, char *out, size_t cap)`
- `f_float` (function) `src/css_computed.c:129` `static size_t f_float(const ccm_input *in, char *out, size_t cap)`
- `f_clear` (function) `src/css_computed.c:134` `static size_t f_clear(const ccm_input *in, char *out, size_t cap)`
- `f_overflow_x` (function) `src/css_computed.c:139` `static size_t f_overflow_x(const ccm_input *in, char *out, size_t cap)`
- `f_overflow_y` (function) `src/css_computed.c:144` `static size_t f_overflow_y(const ccm_input *in, char *out, size_t cap)`
- `f_text_align` (function) `src/css_computed.c:149` `static size_t f_text_align(const ccm_input *in, char *out, size_t cap)`
- `f_box_sizing` (function) `src/css_computed.c:154` `static size_t f_box_sizing(const ccm_input *in, char *out, size_t cap)`
- `f_flex_direction` (function) `src/css_computed.c:159` `static size_t f_flex_direction(const ccm_input *in, char *out, size_t cap)`
- `f_flex_wrap` (function) `src/css_computed.c:164` `static size_t f_flex_wrap(const ccm_input *in, char *out, size_t cap)`
- `f_justify` (function) `src/css_computed.c:169` `static size_t f_justify(const ccm_input *in, char *out, size_t cap)`
- `f_align_items` (function) `src/css_computed.c:175` `static size_t f_align_items(const ccm_input *in, char *out, size_t cap)`
- `f_cursor` (function) `src/css_computed.c:181` `static size_t f_cursor(const ccm_input *in, char *out, size_t cap)`
- `f_white_space` (function) `src/css_computed.c:187` `static size_t f_white_space(const ccm_input *in, char *out, size_t cap)`
- `f_text_transform` (function) `src/css_computed.c:192` `static size_t f_text_transform(const ccm_input *in, char *out, size_t cap)`
- `f_font_style` (function) `src/css_computed.c:197` `static size_t f_font_style(const ccm_input *in, char *out, size_t cap)`
- `f_font_weight` (function) `src/css_computed.c:201` `static size_t f_font_weight(const ccm_input *in, char *out, size_t cap)`
- `f_font_family` (function) `src/css_computed.c:208` `static size_t f_font_family(const ccm_input *in, char *out, size_t cap)`
- `f_font_size` (function) `src/css_computed.c:232` `static size_t f_font_size(const ccm_input *in, char *out, size_t cap)`
- `f_line_height` (function) `src/css_computed.c:238` `static size_t f_line_height(const ccm_input *in, char *out, size_t cap)`
- `f_color` (function) `src/css_computed.c:244` `static size_t f_color(const ccm_input *in, char *out, size_t cap)`
- `f_background_color` (function) `src/css_computed.c:249` `static size_t f_background_color(const ccm_input *in, char *out, size_t cap)`
- `f_opacity` (function) `src/css_computed.c:257` `static size_t f_opacity(const ccm_input *in, char *out, size_t cap)`
- `f_z_index` (function) `src/css_computed.c:265` `static size_t f_z_index(const ccm_input *in, char *out, size_t cap)`
- `f_border_style` (function) `src/css_computed.c:270` `static size_t f_border_style(int v, char *out, size_t cap)`
- `NAME` (function) `src/css_computed.c:277` `static size_t NAME(const ccm_input *in, char *out, size_t cap)` -- define LEN_FIELD(NAME, FIELD, UNSET) \
- `put_size` (function) `src/css_computed.c:290` `static size_t put_size(char *out, size_t cap, int v, int pm)` -- A percentage or a sizing keyword has no px value here: "auto" makes the caller read the used * size from the...
- `f_width` (function) `src/css_computed.c:293` `static size_t f_width(const ccm_input *in, char *out, size_t cap)`
- `f_height` (function) `src/css_computed.c:296` `static size_t f_height(const ccm_input *in, char *out, size_t cap)`
- `NAME` (function) `src/css_computed.c:301` `static size_t NAME(const ccm_input *in, char *out, size_t cap)` -- define LP_FIELD(NAME, FIELD, SLOT, UNSET) \
- `f_gap` (function) `src/css_computed.c:311` `static size_t f_gap(const ccm_input *in, char *out, size_t cap)`
- `f_border_top_style` (function) `src/css_computed.c:323` `static size_t f_border_top_style(const ccm_input *in, char *out, size_t cap)`
- `f_border_right_style` (function) `src/css_computed.c:326` `static size_t f_border_right_style(const ccm_input *in, char *out, size_t cap)`
- `f_border_bottom_style` (function) `src/css_computed.c:329` `static size_t f_border_bottom_style(const ccm_input *in, char *out, size_t cap)`
- `f_border_left_style` (function) `src/css_computed.c:332` `static size_t f_border_left_style(const ccm_input *in, char *out, size_t cap)`
- `f_flex_grow` (function) `src/css_computed.c:336` `static size_t f_flex_grow(const ccm_input *in, char *out, size_t cap)`
- `f_flex_shrink` (function) `src/css_computed.c:339` `static size_t f_flex_shrink(const ccm_input *in, char *out, size_t cap)`
- `f_flex_basis` (function) `src/css_computed.c:342` `static size_t f_flex_basis(const ccm_input *in, char *out, size_t cap)`
- `ccm_get` (function) `src/css_computed.c:383` `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap)`
- `ccm_property_count` (function) `src/css_computed.c:396` `size_t ccm_property_count(void)`
- `ccm_property_name` (function) `src/css_computed.c:398` `const char *ccm_property_name(size_t i)`

## src/css_counter.c
Depends on: `include/css_counter.h`
- `cnt_hash` (function) `src/css_counter.c:18` `unsigned cnt_hash(const char *name, size_t len)`
- `is_ws` (function) `src/css_counter.c:27` `static int is_ws(char c)`
- `is_ident_start` (function) `src/css_counter.c:29` `static int is_ident_start(unsigned char c)`
- `is_ident_char` (function) `src/css_counter.c:32` `static int is_ident_char(unsigned char c)`
- `ci_eq` (function) `src/css_counter.c:34` `static int ci_eq(const char *a, const char *b)`
- `valid_name` (function) `src/css_counter.c:45` `static int valid_name(const char *s, size_t n)` -- A <custom-ident> usable as a counter name: identifier syntax, not a CSS-wide * keyword or `none`, and short enough...
- `cnt_parse_decls` (function) `src/css_counter.c:59` `int cnt_parse_decls(const char *val, int dflt, cnt_decl out[CNT_MAX_DECL])`
- `put` (function) `src/css_counter.c:102` `static size_t put(char *out, size_t cap, size_t o, const char *s)`
- `utf8_put` (function) `src/css_counter.c:107` `static void utf8_put(char *buf, unsigned cp)`
- `cnt_format` (function) `src/css_counter.c:120` `size_t cnt_format(int style, long value, char *out, size_t cap)`
- `style_of` (function) `src/css_counter.c:174` `static int style_of(const char *name)`
- `sk_char` (function) `src/css_counter.c:192` `static void sk_char(sink *k, char c)`
- `sk_str` (function) `src/css_counter.c:196` `static void sk_str(sink *k, const char *s)`
- `read_string` (function) `src/css_counter.c:201` `static const char *read_string(const char *p, char *dst, size_t cap)` -- A quoted string at p (p[0] is the quote).
- `split_args` (function) `src/css_counter.c:238` `static int split_args(const char *a, const char *b, char (*f)[CNT_STR_MAX], int max)` -- continue; } cp = (unsigned char)*p; } if (cp >= 0x20 && o + 1 < cap) dst[o++] = (char)cp; else if (cp >= 0x20)...
- `cnt_is_marker` (function) `src/css_counter.c:272` `int cnt_is_marker(const char *s)`
- `has_quote_kw` (function) `src/css_counter.c:277` `static int has_quote_kw(const char *v)` -- +n; } if (p >= b) break; if (*p != ',') return -1; ++p; } return n; } int cnt_is_marker(const char *s) { return s !=...
- `has_counter_fn` (function) `src/css_counter.c:289` `static int has_counter_fn(const char *v)`
- `cnt_parse_content` (function) `src/css_counter.c:299` `int cnt_parse_content(const char *val, char *out, size_t cap)`
- `cnt_state_new` (function) `src/css_counter.c:384` `cnt_state *cnt_state_new(void)`
- `cnt_state_free` (function) `src/css_counter.c:385` `void cnt_state_free(cnt_state *s)`
- `top_of` (function) `src/css_counter.c:387` `static cnt_inst *top_of(cnt_state *s, unsigned name)`
- `clampv` (function) `src/css_counter.c:393` `static int clampv(long v)`
- `cnt_reset` (function) `src/css_counter.c:397` `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n)`
- `cnt_increment` (function) `src/css_counter.c:410` `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n)`
- `cnt_set` (function) `src/css_counter.c:425` `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n)`
- `cnt_leave` (function) `src/css_counter.c:439` `void cnt_leave(cnt_state *s, int depth)`
- `cnt_parse_quotes` (function) `src/css_counter.c:444` `int cnt_parse_quotes(const char *val, char *out, size_t cap)`
- `lang_quotes` (function) `src/css_counter.c:494` `static const char *lang_quotes(const char *lang, size_t len)`
- `cnt_quotes` (function) `src/css_counter.c:505` `void cnt_quotes(cnt_state *s, const char *quotes, const char *lang, size_t lang_len)`
- `sk_quote` (function) `src/css_counter.c:515` `static void sk_quote(sink *k, const cnt_state *s, int depth, int closing)` -- } return "l" Q_D Q_S; } void cnt_quotes(cnt_state *s, const char *quotes, const char *lang, size_t lang_len) { if (s...
- `cnt_resolve` (function) `src/css_counter.c:527` `size_t cnt_resolve(cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx,
               ...`

## src/css_dispatch.c
Depends on: `src/css_internal.h`
- `emit_scroll_side` (function) `src/css_dispatch.c:39` `static int emit_scroll_side(css_decl *dst, int cap, int slot, const char *v, int padding)` -- One scroll-margin/-padding side (spec/scroll_req.md 3).
- `written` (function) `src/css_dispatch.c:47` `* sides must parse or nothing is written (a shorthand is atomic). */
static int expand_scroll_box...`
- `last_comma_item` (function) `src/css_dispatch.c:82` `static const char *last_comma_item(const char *v)` -- if (a <= 0) return 0; int b = emit_scroll_side(dst + a, cap - a, sb, bottom, padding); if (b <= 0) return 0; if...
- `final_layer_color` (function) `src/css_dispatch.c:101` `static void final_layer_color(const char *whole, css_decl *dst, int n,
                          ...` -- background-color belongs to the FINAL layer of the shorthand (Backgrounds 3 section 3.10), while * the image painted...
- `interpret_prop_dispatch` (function) `src/css_dispatch.c:114` `static int interpret_prop_dispatch(const char *prop, const char *val, css_decl *dst, int cap,
   ...`
- `slots` (function) `src/css_dispatch.c:304` `* expand to several slots (border / box-shadow / outline / flex). */ if (strcmp(prop, "top") == 0) return...`
- `sentinel` (function) `src/css_dispatch.c:446` `* cascade carries as the currentColor sentinel (in `color` the two are the * same thing);`
- `here` (function) `src/css_dispatch.c:666` `* servers have no form here (fail closed). */ int o = csel_ci_eq(val, "none") ? CSS_SVG_PAINT_NONE : interp_color(val);`
- `wide_claim` (function) `src/css_dispatch.c:941` `static int wide_claim(const char *prop, css_decl *dst, int cap,
                      char (*urlt...` -- SHORTHAND it applies to every longhand the shorthand expands to.
- `settle_wide` (function) `src/css_dispatch.c:982` `static void settle_wide(const char *val, css_decl *d, int n)` -- `background-color: initial|unset` is transparent and `border: initial|unset` is no border, not the face a control...
- `interpret_prop_value` (function) `src/css_dispatch.c:1007` `static int interpret_prop_value(const char *prop, const char *val, css_decl *dst, int cap,
      ...` -- The two value-level rules that hold for EVERY property, applied once around the dispatch so no per-property branch...
- `drop_copy_text` (function) `src/css_dispatch.c:1042` `static void drop_copy_text(char *dst, size_t cap, const char *src)` -- Copies hostile CSS text into a fixed report buffer: bounded, NUL-terminated, truncated with a visible "..." marker...
- `drop_record` (function) `src/css_dispatch.c:1061` `void drop_record(css_drop_log *log, const char *prop, const char *val, int cause)` -- Records one dropped declaration, coalescing by (property, cause).
- `raw_add` (function) `src/css_dispatch.c:1087` `int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl)` -- Interprets one declaration span s[0,n) into dst (up to cap).
- `interpret_prop` (function) `src/css_dispatch.c:1107` `int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap,
                   ...`

## src/css_expand.c
Depends on: `src/css_internal.h`
- `interp_bwidth1` (function) `src/css_expand.c:21` `int interp_bwidth1(const char *v)`
- `interp_time_ms` (function) `src/css_expand.c:30` `int interp_time_ms(const char *v)` -- Parses a CSS time: "2s" → 2000, "500ms" → 500, "0s" → 0. * Returns -1 on invalid/missing unit.
- `emit_radius_corner` (function) `src/css_expand.c:63` `int emit_radius_corner(css_decl *dst, int cap, int slot, const char *val)` -- One corner longhand (border-top-left-radius and friends).
- `interp_bw_tok` (function) `src/css_expand.c:71` `int interp_bw_tok(const char *t, int *o)` -- One corner longhand (border-top-left-radius and friends).
- `interp_bs_tok` (function) `src/css_expand.c:72` `int interp_bs_tok(const char *t, int *o)`
- `interp_border_color` (function) `src/css_expand.c:75` `int interp_border_color(const char *v)` -- A border color keeps its alpha as transparency in bits 24..30 (cv_parse_color_t7), the * encoding box-shadow already...
- `interp_bc_tok` (function) `src/css_expand.c:76` `int interp_bc_tok(const char *t, int *o)`
- `interp_outline_style` (function) `src/css_expand.c:143` `int interp_outline_style(const char *v)` -- `outline-style: auto` (CSS UI 4 section 3.3) is the UA focus ring.
- `expand_outline` (function) `src/css_expand.c:148` `int expand_outline(const char *val, css_decl *dst, int cap)`
- `interp_column_count` (function) `src/css_expand.c:174` `int interp_column_count(const char *v)` -- `column-count`: a positive <integer>, or `auto`.
- `interp_column_width` (function) `src/css_expand.c:186` `int interp_column_width(const char *v)` -- layout, for the same reason CSS_LEN_MAX lives on the emitter: it is an * anti-DoS policy of the box model, not a...
- `expand_columns` (function) `src/css_expand.c:197` `int expand_columns(const char *val, css_decl *dst, int cap)` -- `columns` shorthand: <'column-width'> || <'column-count'> in either order, one or two tokens.
- `expand_flex_flow` (function) `src/css_expand.c:228` `int expand_flex_flow(const char *val, css_decl *dst, int cap)` -- `flex-flow` shorthand: the direction and the wrap keyword in either order, one or two tokens.
- `expand_column_rule` (function) `src/css_expand.c:250` `int expand_column_rule(const char *val, css_decl *dst, int cap)` -- `column-rule` shorthand: same <line-width> || <line-style> || <color> grammar * as `border`/`outline`, so it reuses...
- `interp_filter_pct` (function) `src/css_expand.c:262` `static int interp_filter_pct(const char *s)` -- Parse a percentage (or 0..1 float) from inside a filter function's parens. * Returns 0..100 (clamped), -1 on error.
- `interp_filter_deg` (function) `src/css_expand.c:276` `static int interp_filter_deg(const char *s)` -- Parse a degrees value (e.g. "45deg") from inside a filter function's parens.
- `filter_paren_body` (function) `src/css_expand.c:291` `static const char *filter_paren_body(char *tok, const char *fn, size_t fnlen)` -- Helper: extract content inside filter(...) parens.
- `item` (function) `src/css_expand.c:304` `* timing list takes its first item (CSS Animations/Transitions 1: with one
 * transition/animatio...`
- `easing_steps` (function) `src/css_expand.c:375` `static int easing_steps(const char *tok)`
- `anim_easing_iv` (function) `src/css_expand.c:397` `int anim_easing_iv(const char *tok)`
- `is_anim_ident` (function) `src/css_expand.c:414` `static int is_anim_ident(const char *tok)` -- True when tok is a CSS <custom-ident> (the shape an animation-name takes): starts with a letter, underscore, hyphen...
- `declaration` (function) `src/css_expand.c:429` `* declaration (precedent: expand_filter);`
- `expand_animation` (function) `src/css_expand.c:430` `int expand_animation(const char *val, css_decl *dst, int cap)` -- animation shorthand (CSS Animations 1 6.2): every longhand in any order in the first top-level comma item.
- `order` (function) `src/css_expand.c:656` `* declaration order (dx, dy, optional blur >= 0);`
- `blur` (function) `src/css_expand.c:691` `* The painter consumes only blur(Npx), but ONE value owns the slot, as with `filter`: * `none` or a valid list...`
- `expand_backdrop_filter` (function) `src/css_expand.c:696` `int expand_backdrop_filter(const char *val, css_decl *dst, int cap)` -- backdrop-filter / -webkit-backdrop-filter (glassmorphism v1; spec/compositor.md).
- `axis` (function) `src/css_expand.c:742` `* bare center displaces it to the free axis (`center right` = x:right, y:center).
 * Any other co...`
- `expand_bg_size` (function) `src/css_expand.c:858` `int expand_bg_size(const char *val, css_decl *dst, int cap)` -- background-size (CSS Backgrounds 3 section 3.9): either a keyword (cover/contain) or one-to-two...
- `emit_content` (function) `src/css_expand.c:898` `static int emit_content(css_decl *dst, int cap, const char *str,
                        char (*c...` -- h = (n == 2) ? comp_px[1] : CSS_LEN_AUTO; hp = (n == 2) ? comp_pm[1] : 0; /* The bare keyword keeps its own code; an...
- `expand_content_attr` (function) `src/css_expand.c:910` `static int expand_content_attr(const char *val, css_decl *dst, int cap,
                         ...` -- /* R8: emit a content string into the pool, storing its index in ival (-1 = none). static int emit_content(css_decl...
- `cap` (function) `src/css_expand.c:965` `* string past the cap (emit_content): a conforming declaration must not * count as a discard just because an icon...`
- `expand_counter_decls` (function) `src/css_expand.c:996` `int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap,
             ...` -- counter-reset / counter-increment / counter-set: validated here (hostile text), stored VERBATIM in the content pool...
- `content_string_end` (function) `src/css_expand.c:1014` `static const char *content_string_end(const char *p)` -- int inc = (prop[8] == 'i');   /* counter-increment int set = (prop[8] == 's');   /* counter-set cnt_decl...
- `content_drop_alt` (function) `src/css_expand.c:1024` `static void content_drop_alt(char *v)` -- Cuts the alternative text off a `content` value (CSS Content 3 section 1.2, `" >>" / "next"`): * it is for assistive...
- `expand_content` (function) `src/css_expand.c:1043` `int expand_content(const char *decl, css_decl *dst, int cap,
                          char (*con...` -- R8: content property.
- `empty` (function) `src/css_expand.c:1052` `* the slot with an explicit empty (ival -1) instead of dropping, or a * lower-priority string would leak through and...`
- `expand_grid_areas` (function) `src/css_expand.c:1105` `int expand_grid_areas(const char *val, css_decl *dst, int cap,
                             char ...` -- grid-template-areas (CSS Grid 1 7.3): the value is a list of quoted strings, one per grid row.
- `expand_grid_area_lines` (function) `src/css_expand.c:1133` `static int expand_grid_area_lines(const char *val, css_decl *dst, int cap)` -- grid-area on an ITEM.
- `expand_grid_line` (function) `src/css_expand.c:1158` `int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end)` -- if (!fx_grid_line_side(part, &side[k])) return 0; if (slash == NULL) break; p = slash + 1; if (k == 3) return 0...
- `expand_grid_area` (function) `src/css_expand.c:1167` `int expand_grid_area(const char *val, css_decl *dst, int cap)`
- `expand_grid_template` (function) `src/css_expand.c:1206` `int expand_grid_template(const char *val, css_decl *dst, int cap,
                               ...` -- grid-template: <rows> / <columns>            e.g.

## src/css_expand_fx.c
Depends on: `src/css_internal.h`
- `box_shadow_layer` (function) `src/css_expand_fx.c:14` `static int box_shadow_layer(const char *val, size_t len, int out[6])` -- One box-shadow layer: up to four lengths in order dx, dy, blur, spread, an optional color, and an optional `inset`...
- `declaration` (function) `src/css_expand_fx.c:50` `* invalid layer drops the whole declaration (fail closed). `none` is an explicit
 * no-shadow. ur...`
- `interp_flex_factor` (function) `src/css_expand_fx.c:92` `int interp_flex_factor(const char *v)` -- flex-grow / flex-shrink: a non-negative number stored x100 (0.5 -> 50), clamped to * [0, CSS_FLEX_FACTOR_MAX].
- `interp_flex_basis` (function) `src/css_expand_fx.c:102` `int interp_flex_basis(const char *v, int *out)` -- flex-basis: `auto`/`content` -> CSS_LEN_AUTO; a non-negative length -> px; a percentage as per-mille encoded...
- `column` (function) `src/css_expand_fx.c:115` `* column (`flex: 1 1 0%`);`
- `expand_flex` (function) `src/css_expand_fx.c:136` `int expand_flex(const char *val, css_decl *dst, int cap)` -- flex shorthand -> the three contiguous P_FLEX_GROW/SHRINK/BASIS slots.
- `interp_align_kw` (function) `src/css_expand_fx.c:181` `int interp_align_kw(const char *v, int allow_auto, int allow_dist)` -- align-items / align-self / align-content / justify-items keyword. allow_auto is for * align-self; allow_dist...
- `interp_flex_direction` (function) `src/css_expand_fx.c:205` `int interp_flex_direction(const char *v)`
- `interp_box_orient` (function) `src/css_expand_fx.c:223` `int interp_box_orient(const char *v)` -- 2009 flexbox `box-orient` axis names onto `css_flex_direction`.
- `interp_flex_line_pack` (function) `src/css_expand_fx.c:250` `int interp_flex_line_pack(const char *v)` -- `flex-line-pack` (2012 align-content): the `flex-pack` vocabulary plus `stretch`, mapped onto the css_align_kw slots...
- `interp_flex_wrap` (function) `src/css_expand_fx.c:260` `int interp_flex_wrap(const char *v)`
- `interp_grid_flow` (function) `src/css_expand_fx.c:268` `int interp_grid_flow(const char *v)` -- if (csel_ci_eq(v, "justify")) return CSS_AK_SPACE_BETWEEN; if (csel_ci_eq(v, "distribute")) return...
- `copy_trim` (function) `src/css_expand_fx.c:286` `size_t copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)` -- Copies s[a,b) into dst (bounded, NUL-terminated), trimming ASCII whitespace from * both ends.
- `strip_important` (function) `src/css_expand_fx.c:305` `int strip_important(char *val)` -- Strips a trailing "!important" (case-insensitive, with optional whitespace before '!' and between '!' and the...
- `var` (function) `src/css_expand_fx.c:330` `* cvr_resolve then substitutes var() references when a declaration's value is
 * interpreted (par...`
- `has_double_dash` (function) `src/css_expand_fx.c:352` `int has_double_dash(const char *p, size_t n)` -- True when the caller's root matcher (css_media.scope_match) says the selector s[a,b) matches the document's <html>...
- `subject_may_be_root` (function) `src/css_expand_fx.c:361` `static int subject_may_be_root(const char *s, size_t a, size_t b, const char *root_scope)`
- `selector_matches_root` (function) `src/css_expand_fx.c:409` `int selector_matches_root(const char *s, size_t a, size_t b, const css_media *m,
                ...`
- `tr_mul` (function) `src/css_expand_fx.c:530` `void tr_mul(double out[6], const double l[6], const double r[6])` -- Right-multiply 2D affine matrices: out = l * r (r applies first).
- `matrix` (function) `src/css_expand_fx.c:543` `* * Contract: the matrix() branch's math, shared so the single-function and * list paths cannot disagree. Skew lands...`
- `tr_decompose` (function) `src/css_expand_fx.c:550` `int tr_decompose(const double m[6], int *tx, int *ty, int *rot,
                        int *sx, ...` -- QR-decompose an affine matrix into whole px/percent/degree slots.
- `parse_numlist` (function) `src/css_expand_fx.c:573` `static int parse_numlist(const char *p, size_t argn, double *m6, int count)` -- Parse matrix(a,b,c,d,e,f): six comma-separated unitless numbers.
- `parse_matrix6` (function) `src/css_expand_fx.c:596` `static int parse_matrix6(const char *p, size_t argn, double m6[6])`
- `split_top_args` (function) `src/css_expand_fx.c:609` `static int split_top_args(const char *s, size_t n, size_t *starts, size_t *stops,
               ...` -- Split a top-level comma list honouring paren depth.
- `LIST` (function) `src/css_expand_fx.c:632` `* transform FUNCTION LIST (CSS Transforms 1 3). * * Contract: space-separated functions apply in order and compose...`
- `translate3d` (function) `src/css_expand_fx.c:639` `* translate3d()/translateZ() flatten to their 2D projection (a 2D engine
 * renders z as nothing,...`
- `translateX` (function) `src/css_expand_fx.c:959` `* translateX()/translateY() offsets in px via interp_len (allow_auto=0 -- %, * viewport units and bare non-calc...`
- `parse_angle_deg` (function) `src/css_expand_fx.c:963` `* parse_angle_deg (any of deg/grad/rad/turn, fractional allowed, rounded to * whole degrees);`
- `expand_transform_list` (function) `src/css_expand_fx.c:966` `* LISTS compose in order through expand_transform_list (CSS Transforms 1 3);`
- `translateZ` (function) `src/css_expand_fx.c:968` `* translateZ(), rotateX(0) and rotateY(0) emit the identity (with the stacking * context Firefox builds);`
- `function` (function) `src/css_expand_fx.c:970` `* transform function (perspective/rotate3d/...), or unparseable syntax,
 * rejects the WHOLE decl...`
- `origin_component` (function) `src/css_expand_fx.c:1154` `static int origin_component(const char *tok, int axis, int *out)` -- One transform-origin component: keyword (axis-checked), a percent, or a bare zero. axis: 0 = x (left/right valid), 1...
- `expand_transform_origin` (function) `src/css_expand_fx.c:1180` `int expand_transform_origin(const char *val, css_decl *dst, int cap)` -- transform-origin (M1.2c): 1-2 values; keywords and percents only (px lengths fail closed -- the parser has no box...
- `expand_gap` (function) `src/css_expand_fx.c:1212` `int expand_gap(const char *val, css_decl *dst, int cap)` -- gap / grid-gap (2026-07-10): one value keeps the pre-existing semantics (both axes; row-gap stays unset and falls...
- `shorthand` (function) `src/css_expand_fx.c:1236` `* An uninterpretable token drops the whole shorthand (fail closed). */
int expand_place(const cha...`
- `property` (function) `src/css_expand_fx.c:1271` `* error drops the whole property (fail closed). */
int expand_clip(const char *val, css_decl *dst...`
- `expand_clip_path` (function) `src/css_expand_fx.c:1315` `int expand_clip_path(const char *val, css_decl *dst, int cap)` -- clip-path (CSS Masking 1 3).
- `font_list_alias` (function) `src/css_expand_fx.c:1362` `void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap)` -- Copies the normalized family list `ls` into out, replacing every name that matches a local()-only @font-face of the...
- `font_list_norm` (function) `src/css_expand_fx.c:1396` `static int font_list_norm(const char *val, char *out, size_t cap)`
- `writing` (function) `src/css_expand_fx.c:1440` `* Wide keywords claim BOTH slots without writing (inheritance then flows, as
 * the tail does for...`
- `shorthand` (function) `src/css_expand_fx.c:1483` `* generic bucket keeps the rest of the shorthand (same net effect as the
 * font-family longhand ...`

## src/css_gradient.c
Depends on: `include/css_color.h`, `include/css_decl.h`, `include/css_gradient.h`, `include/css_length.h`, `include/css_select.h`, `include/css_values.h`
- `cg_parse_num` (function) `src/css_gradient.c:13` `static int cg_parse_num(const char *s, double *out, const char **endp)`
- `cg_wide_keyword` (function) `src/css_gradient.c:18` `static int cg_wide_keyword(const char *v)`
- `gradient` (function) `src/css_gradient.c:28` `* or fewer than 2 stops drop the gradient (and, for the `background` shorthand,
 * the whole decl...`
- `find_gradient_call` (function) `src/css_gradient.c:77` `static int find_gradient_call(const char *v, const char *fn, size_t *start,
                     ...` -- Locates a gradient function call `fn` (e.g. "linear-gradient(") in v (case-insensitive; an occurrence that is the...
- `conic_prelude` (function) `src/css_gradient.c:111` `static int conic_prelude(const char *seg, int *angle)` -- conic-gradient prelude: `from <int>deg`, optionally followed by `at <pos>` (position accepted and ignored -- always...
- `sRGB` (function) `src/css_gradient.c:154` `* sRGB (spec/css_gradient.md §3b). */
static int strip_interp(char *seg)`
- `grad_stop_pos` (function) `src/css_gradient.c:210` `static int grad_stop_pos(const char *pp, int conic, const char **endp)` -- One stop position after a color: `N%` -> 0-1000 (x10); conic also accepts `Ndeg` -> the same 0-1000 turn fraction...
- `CSS_GRAD_STOPS_MAX` (function) `src/css_gradient.c:241` `* CSS_GRAD_STOPS_MAX (stops past the cap are kept out unvalidated), or 0 when
 * the gradient fai...`
- `emit_gradient` (function) `src/css_gradient.c:352` `static int emit_gradient(css_decl *dst, int cap, int angle, int nstops,
                         ...` -- Emits the gradient decl group. nstops == 0 emits only the explicit reset * (P_BG_GRAD_N = 0), which is how a...
- `find_radial_gradient` (function) `src/css_gradient.c:421` `static int find_radial_gradient(const char *v, size_t *start, size_t *end,
                      ...` -- R5c: detects radial-gradient(circle at center, color1, color2).
- `cg_first_url` (function) `src/css_gradient.c:459` `int cg_first_url(const char *val, char *out, size_t outcap)`
- `emit_radial_geom` (function) `src/css_gradient.c:466` `static int emit_radial_geom(css_decl *dst, int cap, const cg_radial *r)` -- } memcpy(urltab[*nurl], url, strlen(url) + 1); dst[0].ival = (int)*nurl; ++*nurl; return 1; } int cg_first_url(const...
- `pool` (function) `src/css_gradient.c:479` `* pool (gradient explicitly reset);`
- `downstream` (function) `src/css_gradient.c:483` `* happens downstream (render_doc.c), gated by caps.images like an <img>. */
int cg_expand_bg_imag...`
- `declaration` (function) `src/css_gradient.c:544` `* declaration (fail closed);`
- `bg_layer_tokens_ok` (function) `src/css_gradient.c:551` `static int bg_layer_tokens_ok(const char *s)` -- True iff every token of s (split on whitespace, '/' and ',') is a valid non-colour component of a background layer...
- `cg_expand_background` (function) `src/css_gradient.c:591` `int cg_expand_background(const char *val, css_decl *dst, int cap,
                             ch...`
- `rad_ieq` (function) `src/css_gradient.c:679` `static int rad_ieq(const char *a, const char *b)`
- `rad_len` (function) `src/css_gradient.c:687` `static int rad_len(const char *tok, int *enc)` -- One <length-percentage> token (`12px`, `40%`, `0`) -> the cg_radial encoding; 1 = ok.
- `rad_pos_len` (function) `src/css_gradient.c:709` `static int rad_pos_len(const char *tok, int *enc)` -- if (pm > (double)CG_RAD_PM_MAX) return 0; enc = (int)pm; return 1; } if (*e == '\0' && v == 0.0) { *enc = 0; return...
- `rad_is_len_start` (function) `src/css_gradient.c:717` `static int rad_is_len_start(const char *t)`
- `rad_pos_kw` (function) `src/css_gradient.c:722` `static int rad_pos_kw(const char *t, int *axis)` -- /* As rad_len, for a position: it may be negative, before the box. static int rad_pos_len(const char *tok, int *enc)...
- `rad_parse_position` (function) `src/css_gradient.c:731` `static int rad_parse_position(char (*tok)[CSS_VAL_TOK_MAX], int n, int *cx, int *cy)`
- `cg_parse_radial_prelude` (function) `src/css_gradient.c:760` `int cg_parse_radial_prelude(const char *seg, cg_radial *out)`
- `cg_radial_len_px` (function) `src/css_gradient.c:836` `double cg_radial_len_px(int enc, double dim)`
- `cg_dmin` (function) `src/css_gradient.c:847` `static double cg_dmin(double a, double b)`
- `cg_dmax` (function) `src/css_gradient.c:848` `static double cg_dmax(double a, double b)`
- `cg_radial_geometry` (function) `src/css_gradient.c:850` `void cg_radial_geometry(const cg_radial *r, double w, double h,
                        double *c...`
- `cg_parse_linear` (function) `src/css_gradient.c:887` `int cg_parse_linear(const char *fn, int *angle, int *colors, int *positions)`

## src/css_has.c
Depends on: `include/css_chain.h`, `include/css_select.h`
- `covers` (function) `src/css_has.c:18` `static int covers(node_ref e, const void *el)` -- reads Lexbor nodes.
- `cch_state_bits` (function) `src/css_has.c:24` `unsigned cch_state_bits(const cch_state *s, const void *dom_node)`
- `csel_node_state` (function) `src/css_has.c:35` `unsigned csel_node_state(const void *dom_node)`
- `is_element` (function) `src/css_has.c:41` `static int is_element(node_ref n)`
- `sibling` (function) `src/css_has.c:43` `static node_ref sibling(node_ref n, int forward)`
- `kept_attr` (function) `src/css_has.c:49` `static const char *kept_attr(lxb_dom_attr_t *a, size_t *len)` -- unsigned csel_node_state(const void *dom_node) { node_ref e = (node_ref)dom_node; if (e == NULL || e->owner_document...
- `attr` (function) `src/css_has.c:56` `static const char *attr(node_ref n, const char *name, size_t *len)`
- `local_name` (function) `src/css_has.c:62` `static const char *local_name(node_ref n, size_t *len)`
- `is_edge` (function) `src/css_has.c:67` `static int is_edge(node_ref n, int forward, int of_type)` -- return v != NULL ?
- `name_is` (function) `src/css_has.c:73` `static int name_is(node_ref n, const char *const *names)`
- `node_pseudo` (function) `src/css_has.c:81` `static int node_pseudo(int kind, node_ref n)`
- `has_class` (function) `src/css_has.c:116` `static int has_class(const char *list, size_t len, const char *cls)`
- `compound_ok` (function) `src/css_has.c:130` `static int compound_ok(const css_sel *sel, const css_sub_sel *sub, node_ref n, int *budget)` -- static int has_class(const char *list, size_t len, const char *cls) { size_t i = 0; while (i < len) { while (i < len...
- `nested_ok` (function) `src/css_has.c:158` `static int nested_ok(const css_sel *sel, int idx, node_ref n, int *budget)` -- if (v == NULL || !has_class(v, l, cls)) return 0; } for (int i = 0; i < sub->nattrs; ++i) if...
- `chain_ok` (function) `src/css_has.c:171` `static int chain_ok(const css_sel *sel, int idx, node_ref n, node_ref anchor, int *budget)` -- n matches compound idx of an argument and, leftwards, the rest of it, down to the anchor: the * element :has() is on.
- `next_in` (function) `src/css_has.c:191` `static node_ref next_in(node_ref n, node_ref top, int descend)` -- if (sub->has_left && idx + 1 >= sel->nsubs) return 0; for (node_ref m = up ? n->parent : sibling(n, 0); m != NULL; m...
- `subtree_has` (function) `src/css_has.c:197` `static int subtree_has(const css_sel *sel, int idx, node_ref top, node_ref anchor, int deep, int ...`
- `csel_has_matches` (function) `src/css_has.c:205` `int csel_has_matches(const css_sel *sel, const css_pseudo_match *pm, const void *dom_node)`

## src/css_import.c
Depends on: `include/css_import.h`
- `is_ws` (function) `src/css_import.c:8` `static int is_ws(char c)`
- `lower` (function) `src/css_import.c:10` `static char lower(char c)`
- `kw_at` (function) `src/css_import.c:13` `static int kw_at(const char *s, size_t i, size_t e, const char *kw)` -- css_import -- @import prelude reader (spec/css_import.md).
- `is_ident_char` (function) `src/css_import.c:21` `static int is_ident_char(char c)`
- `skip_ws` (function) `src/css_import.c:27` `static size_t skip_ws(const char *s, size_t i, size_t e)` -- static int kw_at(const char *s, size_t i, size_t e, const char *kw) { size_t n = strlen(kw); if (e - i < n) return...
- `copy_trim` (function) `src/css_import.c:53` `static int copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap)` -- Past the string that opens at s[i] (a quote), or (size_t)-1 when it does not * terminate before e or a newline (a...
- `read_string` (function) `src/css_import.c:64` `static size_t read_string(const char *s, size_t a, size_t e, char *dst, size_t cap)` -- Copies the body of the string opening at s[a] (quotes stripped, escapes kept * verbatim except an escaped quote).
- `match_paren` (function) `src/css_import.c:79` `static size_t match_paren(const char *s, size_t i, size_t e)` -- size_t end = skip_string(s, a, e); if (end == (size_t)-1) return end; size_t n = 0; for (size_t j = a + 1; j + 1 <...
- `parse_prelude` (function) `src/css_import.c:97` `static int parse_prelude(const char *s, size_t a, size_t b, ci_import *im)` -- Parses one import prelude s[a, b) (after "@import", before ';') into im. * Returns 0, or -1 when the import is...
- `ci_scan` (function) `src/css_import.c:156` `size_t ci_scan(const char *css, size_t len, ci_import *out, size_t cap)`
- `ci_wrap` (function) `src/css_import.c:194` `int ci_wrap(const ci_import *im, char *open, size_t ocap, char *close, size_t ccap)`
- `ci_link_media` (function) `src/css_import.c:220` `int ci_link_media(const char *m, size_t len, char *out, size_t cap)`
- `ci_balanced` (function) `src/css_import.c:251` `int ci_balanced(const char *css, size_t len)`
- `ci_repair_braces` (function) `src/css_import.c:274` `int ci_repair_braces(char *css, size_t len, size_t *missing)`
- `is_ident_ch` (function) `src/css_import.c:299` `static int is_ident_ch(char c)`
- `has_scheme` (function) `src/css_import.c:306` `static int has_scheme(const char *r)` -- else --depth; } } missing = depth; return 0; } static int is_ident_ch(char c) { unsigned char u = (unsigned char)c...
- `url_arg` (function) `src/css_import.c:322` `static int url_arg(const char *s, size_t a, size_t e, char *ref, size_t cap, size_t *end)` -- Reads the argument of the url( whose '(' ends at s[a-1]: the raw reference into ref and the index past ')' into...
- `abs_ok` (function) `src/css_import.c:353` `static int abs_ok(const char *u)`
- `ci_rebase_urls` (function) `src/css_import.c:359` `int ci_rebase_urls(const char *css, size_t len, const char *base,
                   ci_resolve_f...`

## src/css_index.c
Depends on: `include/css_index.h`
- `key_of` (function) `src/css_index.c:11` `static uint64_t key_of(int kind, const char *s, size_t n, int lower)` -- FNV-1a over the kind byte then the name; the tag is hashed lowercased because * compound_matches compares it with...
- `key_of_token` (function) `src/css_index.c:26` `static uint64_t key_of_token(int kind, const char *tok)` -- An element token in the canonical form csel_ident_eq compares against: as-is * when it fits CSS_TOK_MAX, folded...
- `entry_cmp` (function) `src/css_index.c:34` `static int entry_cmp(const void *a, const void *b)`
- `cix_free` (function) `src/css_index.c:40` `void cix_free(cix_index *idx)`
- `build` (function) `src/css_index.c:47` `static void build(const css_sel *arr, css_sel *const *ptrs, size_t n, cix_index *idx)`
- `lower_bound` (function) `src/css_index.c:84` `static size_t lower_bound(const cix_index *idx, uint64_t k)` -- e.key = key_of(KEY_TAG, c->tag, strlen(c->tag), 1); else { uni[nu++] = e; continue; } keyed[nk++] = e; }...
- `rejected` (function) `src/css_index.c:102` `static int rejected(const cix_entry *e, const css_element *el)` -- One sorted run of entries: the universal list, or the bucket of one key (entries with equal * keys are stored in...
- `skip_rejected` (function) `src/css_index.c:108` `static void skip_rejected(cix_run *r, const css_element *el)`
- `add_bucket` (function) `src/css_index.c:112` `static void add_bucket(const cix_index *idx, uint64_t k, cix_run *runs, size_t *nr)`
- `push` (function) `src/css_index.c:120` `static int push(uint32_t **buf, size_t *cap, size_t *n, uint32_t v)`
- `cix_candidates` (function) `src/css_index.c:135` `size_t cix_candidates(const cix_index *idx, const css_element *el,
                      uint32_t...` -- Candidates in ascending selector order without duplicates: a k-way merge of the (already * sorted) universal list...
- `cix_build` (function) `src/css_index.c:174` `void cix_build(const css_sel *sels, size_t n, cix_index *idx)`
- `cix_build_ptrs` (function) `src/css_index.c:176` `void cix_build_ptrs(css_sel *const *sels, size_t n, cix_index *idx)`


Next: [API_p15.md](API_p15.md)
