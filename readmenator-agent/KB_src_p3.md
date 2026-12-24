# Subsystem: src (page 3 of 19)
Previous: [KB_src_p2.md](KB_src_p2.md)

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
  - `lp_at` (function, line 240) `static double lp_at(int px, int pm, double basis)`
  - `meet_bound` (function, line 247) `static void meet_bound(int *px, int *pm, const int bound[2], int is_max, double basis)`
  - `fold_size_bounds` (function, line 256) `static void fold_size_bounds(css_style *o, const int *wi, const int *ws, const int *wo,
         ...`
  - `css_resolve_el` (function, line 276) `css_style css_resolve_el(const css_sheet *sheet, const css_element *el,
                         ...`
  - `css_resolve_el_ex` (function, line 281) `css_style css_resolve_el_ex(const css_sheet *sheet, const css_element *el,
                      ...`
  - `pseudo_of` (function, line 288) `static int pseudo_of(int which)`
  - `css_resolve_pseudo` (function, line 298) `css_style css_resolve_pseudo(const css_sheet *sheet, const css_element *el, int which)`
  - `resolve_core` (function, line 309) `static css_style resolve_core(const css_sheet *sheet, const css_element *el,
                    ...`
  - `css_resolve` (function, line 613) `css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id,
                  ...`
  - `css_style_of_decls` (function, line 634) `css_style css_style_of_decls(const css_decl *d, int n, const char (*urls)[CSS_URL_MAX], const cha...`
  - `css_font_face_count` (function, line 645) `size_t css_font_face_count(const css_sheet *sheet)`
  - `css_font_face_at` (function, line 649) `int css_font_face_at(const css_sheet *sheet, size_t i,
                     char *family, size_t ...`
  - `css_parse_inline` (function, line 659) `css_style css_parse_inline(const char *style, size_t len)`
  - `css_sheet_uses_containers` (function, line 663) `int css_sheet_uses_containers(const css_sheet *sheet)`
  - `css_sheet_uses_counters` (function, line 671) `int css_sheet_uses_counters(const css_sheet *sheet)`
  - `css_sheet_state_hit` (function, line 681) `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const css_element *el)`
  - `css_custom_value` (function, line 687) `int css_custom_value(const css_sheet *sheet, const cvr_chain *vars, const char *name, char *out, ...`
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

## src/css_computed.c
- Doc: put_lp: if (alpha_pct == 0) return putf(out, cap, "rgba(%d, %d, %d, 0)", r, g, b); if (alpha_pct...
- Layer: utility
- Language: c
- Symbols:
  - `ccm_prop` (struct, line 349)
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
  - `f_opacity` (function, line 257) `static size_t f_opacity(const ccm_input *in, char *out, size_t cap)`
  - `f_z_index` (function, line 265) `static size_t f_z_index(const ccm_input *in, char *out, size_t cap)`
  - `f_border_style` (function, line 270) `static size_t f_border_style(int v, char *out, size_t cap)`
  - `NAME` (function, line 277) `static size_t NAME(const ccm_input *in, char *out, size_t cap)`
  - `put_size` (function, line 290) `static size_t put_size(char *out, size_t cap, int v, int pm)`
  - `f_width` (function, line 293) `static size_t f_width(const ccm_input *in, char *out, size_t cap)`
  - `f_height` (function, line 296) `static size_t f_height(const ccm_input *in, char *out, size_t cap)`
  - `NAME` (function, line 301) `static size_t NAME(const ccm_input *in, char *out, size_t cap)`
  - `f_gap` (function, line 311) `static size_t f_gap(const ccm_input *in, char *out, size_t cap)`
  - `f_border_top_style` (function, line 323) `static size_t f_border_top_style(const ccm_input *in, char *out, size_t cap)`
  - `f_border_right_style` (function, line 326) `static size_t f_border_right_style(const ccm_input *in, char *out, size_t cap)`
  - `f_border_bottom_style` (function, line 329) `static size_t f_border_bottom_style(const ccm_input *in, char *out, size_t cap)`
  - `f_border_left_style` (function, line 332) `static size_t f_border_left_style(const ccm_input *in, char *out, size_t cap)`
  - `f_flex_grow` (function, line 336) `static size_t f_flex_grow(const ccm_input *in, char *out, size_t cap)`
  - `f_flex_shrink` (function, line 339) `static size_t f_flex_shrink(const ccm_input *in, char *out, size_t cap)`
  - `f_flex_basis` (function, line 342) `static size_t f_flex_basis(const ccm_input *in, char *out, size_t cap)`
  - `ccm_get` (function, line 383) `size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap)`
  - `ccm_property_count` (function, line 398) `size_t ccm_property_count(void)`
  - `ccm_property_name` (function, line 400) `const char *ccm_property_name(size_t i)`
  - `LEN_FIELD` (macro, line 276) `#define LEN_FIELD(NAME, FIELD, UNSET)`
  - `LP_FIELD` (macro, line 300) `#define LP_FIELD(NAME, FIELD, SLOT, UNSET)`
  - `CCM_NPROPS` (macro, line 381) `#define CCM_NPROPS`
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
  - `tracks` (function, line 196) `static void tracks(wr *w, int n, const int *t)`
  - `flow_relative` (function, line 204) `static int flow_relative(const ccm_input *in, const char *prop, char *out, size_t cap, size_t *n)`
  - `special` (function, line 232) `static int special(const ccm_input *in, const char *p, wr *w)`
  - `ccm_more` (function, line 290) `size_t ccm_more(const ccm_input *in, const char *prop, char *out, size_t cap)`
  - `AT` (macro, line 45) `#define AT(f)`
  - `IS` (macro, line 234) `#define IS(x)`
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
  - `emit_scroll_side` (function, line 39) `static int emit_scroll_side(css_decl *dst, int cap, int slot, const char *v, int padding)`
  - `written` (function, line 47) `* sides must parse or nothing is written (a shorthand is atomic). */
static int expand_scroll_box...`
  - `last_comma_item` (function, line 82) `static const char *last_comma_item(const char *v)`
  - `final_layer_color` (function, line 101) `static void final_layer_color(const char *whole, css_decl *dst, int n,
                          ...`
  - `interpret_prop_dispatch` (function, line 114) `static int interpret_prop_dispatch(const char *prop, const char *val, css_decl *dst, int cap,
   ...`
  - `wide_claim` (function, line 852) `static int wide_claim(const char *prop, css_decl *dst, int cap,
                      char (*urlt...`
  - `settle_wide` (function, line 893) `static void settle_wide(const char *val, css_decl *d, int n)`
  - `interpret_prop_value` (function, line 918) `static int interpret_prop_value(const char *prop, const char *val, css_decl *dst, int cap,
      ...`
  - `drop_copy_text` (function, line 953) `static void drop_copy_text(char *dst, size_t cap, const char *src)`
  - `drop_record` (function, line 972) `void drop_record(css_drop_log *log, const char *prop, const char *val, int cause)`
  - `raw_add` (function, line 998) `int raw_add(css_sheet *sh, const char *a, size_t al, const char *b, size_t bl)`
  - `interpret_prop` (function, line 1018) `int interpret_prop(const char *prop, const char *val, css_decl *dst, int cap,
                   ...`
  - `slots` (function, line 304) `* expand to several slots (border / box-shadow / outline / flex). */ if (strcmp(prop, "top") == 0) return...`
  - `sentinel` (function, line 446) `* cascade carries as the currentColor sentinel (in `color` the two are the * same thing);`
  - `here` (function, line 666) `* servers have no form here (fail closed). */ int o = csel_ci_eq(val, "none") ? CSS_SVG_PAINT_NONE : interp_color(val);`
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
  - `item` (function, line 290) `* timing list takes its first item (CSS Animations/Transitions 1: with one
 * transition/animatio...`
  - `expand_backdrop_filter` (function, line 418) `int expand_backdrop_filter(const char *val, css_decl *dst, int cap)`
  - `axis` (function, line 464) `* bare center displaces it to the free axis (`center right` = x:right, y:center).
 * Any other co...`
  - `expand_bg_size` (function, line 580) `int expand_bg_size(const char *val, css_decl *dst, int cap)`
  - `emit_content` (function, line 620) `static int emit_content(css_decl *dst, int cap, const char *str,
                        char (*c...`
  - `expand_content_attr` (function, line 632) `static int expand_content_attr(const char *val, css_decl *dst, int cap,
                         ...`
  - `expand_counter_decls` (function, line 718) `int expand_counter_decls(const char *prop, const char *val, css_decl *dst, int cap,
             ...`
  - `content_string_end` (function, line 736) `static const char *content_string_end(const char *p)`
  - `content_drop_alt` (function, line 746) `static void content_drop_alt(char *v)`
  - `expand_content` (function, line 765) `int expand_content(const char *decl, css_decl *dst, int cap,
                          char (*con...`
  - `expand_grid_areas` (function, line 827) `int expand_grid_areas(const char *val, css_decl *dst, int cap,
                             char ...`
  - `expand_grid_area_lines` (function, line 855) `static int expand_grid_area_lines(const char *val, css_decl *dst, int cap)`
  - `expand_grid_line` (function, line 880) `int expand_grid_line(const char *val, css_decl *dst, int cap, int p_start, int p_end)`
  - `expand_grid_area` (function, line 889) `int expand_grid_area(const char *val, css_decl *dst, int cap)`
  - `expand_grid_template` (function, line 928) `int expand_grid_template(const char *val, css_decl *dst, int cap,
                               ...`
  - `order` (function, line 378) `* declaration order (dx, dy, optional blur >= 0);`
  - `blur` (function, line 413) `* The painter consumes only blur(Npx), but ONE value owns the slot, as with `filter`: * `none` or a valid list...`
  - `cap` (function, line 687) `* string past the cap (emit_content): a conforming declaration must not * count as a discard just because an icon...`
  - `empty` (function, line 774) `* the slot with an explicit empty (ival -1) instead of dropping, or a * lower-priority string would leak through and...`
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
  - `tr_mul` (function, line 530) `void tr_mul(double out[6], const double l[6], const double r[6])`
  - `tr_decompose` (function, line 550) `int tr_decompose(const double m[6], int *tx, int *ty, int *rot,
                        int *sx, ...`
  - `parse_numlist` (function, line 573) `static int parse_numlist(const char *p, size_t argn, double *m6, int count)`
  - `parse_matrix6` (function, line 596) `static int parse_matrix6(const char *p, size_t argn, double m6[6])`
  - `split_top_args` (function, line 609) `static int split_top_args(const char *s, size_t n, size_t *starts, size_t *stops,
               ...`
  - `translate3d` (function, line 639) `* translate3d()/translateZ() flatten to their 2D projection (a 2D engine
 * renders z as nothing,...`
  - `function` (function, line 970) `* transform function (perspective/rotate3d/...), or unparseable syntax,
 * rejects the WHOLE decl...`
  - `origin_component` (function, line 1154) `static int origin_component(const char *tok, int axis, int *out)`
  - `expand_transform_origin` (function, line 1180) `int expand_transform_origin(const char *val, css_decl *dst, int cap)`
  - `expand_gap` (function, line 1212) `int expand_gap(const char *val, css_decl *dst, int cap)`
  - `shorthand` (function, line 1236) `* An uninterpretable token drops the whole shorthand (fail closed). */
int expand_place(const cha...`
  - `property` (function, line 1271) `* error drops the whole property (fail closed). */
int expand_clip(const char *val, css_decl *dst...`
  - `expand_clip_path` (function, line 1315) `int expand_clip_path(const char *val, css_decl *dst, int cap)`
  - `font_list_alias` (function, line 1362) `void font_list_alias(const css_sheet *sheet, const char *ls, char *out, size_t cap)`
  - `font_list_norm` (function, line 1396) `static int font_list_norm(const char *val, char *out, size_t cap)`
  - `writing` (function, line 1440) `* Wide keywords claim BOTH slots without writing (inheritance then flows, as
 * the tail does for...`
  - `shorthand` (function, line 1483) `* generic bucket keeps the rest of the shorthand (same net effect as the
 * font-family longhand ...`
  - `column` (function, line 115) `* column (`flex: 1 1 0%`);`
  - `matrix` (function, line 543) `* * Contract: the matrix() branch's math, shared so the single-function and * list paths cannot disagree. Skew lands...`
  - `LIST` (function, line 632) `* transform FUNCTION LIST (CSS Transforms 1 3). * * Contract: space-separated functions apply in order and compose...`
  - `translateX` (function, line 959) `* translateX()/translateY() offsets in px via interp_len (allow_auto=0 -- %, * viewport units and bare non-calc...`
  - `parse_angle_deg` (function, line 963) `* parse_angle_deg (any of deg/grad/rad/turn, fractional allowed, rounded to * whole degrees);`
  - `expand_transform_list` (function, line 966) `* LISTS compose in order through expand_transform_list (CSS Transforms 1 3);`
  - `translateZ` (function, line 968) `* translateZ(), rotateX(0) and rotateY(0) emit the identity (with the stacking * context Firefox builds);`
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
  - `rad_pos_len` (function, line 709) `static int rad_pos_len(const char *tok, int *enc)`
  - `rad_is_len_start` (function, line 717) `static int rad_is_len_start(const char *t)`
  - `rad_pos_kw` (function, line 722) `static int rad_pos_kw(const char *t, int *axis)`
  - `rad_parse_position` (function, line 731) `static int rad_parse_position(char (*tok)[CSS_VAL_TOK_MAX], int n, int *cx, int *cy)`
  - `cg_parse_radial_prelude` (function, line 760) `int cg_parse_radial_prelude(const char *seg, cg_radial *out)`
  - `cg_radial_len_px` (function, line 836) `double cg_radial_len_px(int enc, double dim)`
  - `cg_dmin` (function, line 847) `static double cg_dmin(double a, double b)`
  - `cg_dmax` (function, line 848) `static double cg_dmax(double a, double b)`
  - `cg_radial_geometry` (function, line 850) `void cg_radial_geometry(const cg_radial *r, double w, double h,
                        double *c...`
  - `cg_parse_linear` (function, line 887) `int cg_parse_linear(const char *fn, int *angle, int *colors, int *positions)`
  - `pool` (function, line 479) `* pool (gradient explicitly reset);`
  - `declaration` (function, line 544) `* declaration (fail closed);`
  - `CG_RAD_TOKENS` (macro, line 675) `#define CG_RAD_TOKENS`
  - `CG_RAD_PM_MAX` (macro, line 676) `#define CG_RAD_PM_MAX`
  - `CG_RAD_PX_MAX` (macro, line 677) `#define CG_RAD_PX_MAX`
  - `CG_RAD_FLOOR` (macro, line 844) `#define CG_RAD_FLOOR`
  - `CG_SQRT2` (macro, line 845) `#define CG_SQRT2`
- Depends on: `include/css_color.h`, `include/css_decl.h`, `include/css_gradient.h`, `include/css_length.h`, `include/css_select.h`, `include/css_values.h`


Next: [KB_src_p4.md](KB_src_p4.md)
