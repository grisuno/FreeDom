# Subsystem: src (page 4 of 15)
Previous: [KB_src_p3.md](KB_src_p3.md)

## src/css_mq.c
- Doc: read_word: static int is_space(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'...
- Layer: utility
- Language: c
- Symbols:
  - `mq_cur` (struct, line 26)
  - `fval` (struct, line 97)
  - `kind` (type_alias, line 96) `typedef struct fval { fv_kind kind;`
  - `lower_ch` (function, line 32) `static char lower_ch(char c)`
  - `is_space` (function, line 36) `static int is_space(char c)`
  - `is_ident_ch` (function, line 40) `static int is_ident_ch(char c)`
  - `skip_ws` (function, line 45) `static void skip_ws(mq_cur *c)`
  - `read_word` (function, line 50) `static int read_word(mq_cur *c, char *w, size_t cap)`
  - `peek_word` (function, line 62) `static int peek_word(const mq_cur *c, char *w, size_t cap)`
  - `and3` (function, line 67) `static int and3(int a, int b)`
  - `or3` (function, line 73) `static int or3(int a, int b)`
  - `not3` (function, line 79) `static int not3(int a)`
  - `copy_trim_lower` (function, line 84) `static int copy_trim_lower(const char *s, size_t a, size_t b, char *dst, size_t cap)`
  - `feature_of` (function, line 107) `static fval feature_of(const char *name, const cmq_env *env)`
  - `read_num` (function, line 163) `static int read_num(const char *t, double *out, const char **end)`
  - `parse_value` (function, line 168) `static int parse_value(const char *t, int unit, double *out)`
  - `cmp_op` (function, line 208) `static int cmp_op(double lhs, int op, double rhs)`
  - `flip_op` (function, line 220) `static int flip_op(int op)`
  - `bool_ctx` (function, line 231) `static int bool_ctx(const fval *v)`
  - `eval_plain` (function, line 239) `static int eval_plain(const char *name, const char *value, const cmq_env *env)`
  - `read_op` (function, line 268) `static int read_op(const char **p)`
  - `eval_range` (function, line 282) `static int eval_range(const char *t, const cmq_env *env)`
  - `eval_feature` (function, line 330) `static int eval_feature(const char *s, size_t a, size_t b, const cmq_env *env)`
  - `eval_in_parens` (function, line 355) `static int eval_in_parens(mq_cur *c, int depth)`
  - `eval_cond` (function, line 382) `static int eval_cond(mq_cur *c, int depth)`
  - `eval_query` (function, line 406) `static int eval_query(const char *s, size_t a, size_t b, const cmq_env *env)`
  - `cmq_matches` (function, line 460) `int cmq_matches(const char *s, size_t len, const cmq_env *env)`
  - `has_word` (function, line 481) `static int has_word(const char *t, const char *w)`
  - `cmq_container_surely` (function, line 537) `int cmq_container_surely(const char *s, size_t len, int max_width)`
  - `cmq_name_hash` (function, line 549) `unsigned cmq_name_hash(const char *s, size_t n)`
  - `cmq_container_holds` (function, line 556) `int cmq_container_holds(const char *s, size_t len, const cmq_container *scope, int max_width)`
  - `container_type_kw` (function, line 580) `static int container_type_kw(const char *s, size_t n, int *type)`
  - `container_names` (function, line 596) `static int container_names(const char *s, size_t n, unsigned names[CMQ_CONTAINER_NAMES])`
  - `cmq_container_decl` (function, line 618) `int cmq_container_decl(const char *prop, const char *val, int *type,
                       unsig...`
  - `CMQ_DEVICE_W` (macro, line 19) `#define CMQ_DEVICE_W`
  - `CMQ_DEVICE_H` (macro, line 20) `#define CMQ_DEVICE_H`
  - `CMQ_DPPX` (macro, line 21) `#define CMQ_DPPX`
  - `CMQ_COLOR_BITS` (macro, line 22) `#define CMQ_COLOR_BITS`
  - `CMQ_DPI_PER_DPPX` (macro, line 23) `#define CMQ_DPI_PER_DPPX`
  - `CMQ_CM_PER_IN` (macro, line 24) `#define CMQ_CM_PER_IN`
  - `MQ_EPS` (macro, line 205) `#define MQ_EPS`
- Depends on: `include/css_box.h`, `include/css_length.h`, `include/css_mq.h`

## src/css_nest.c
- Doc: cn_item: One item of a block body: a declaration [a,b) (open == 0) or a nested block with *...
- Layer: utility
- Language: c
- Symbols:
  - `cn_out` (struct, line 13)
  - `cn_item` (struct, line 107)
  - `cn_sels` (struct, line 169)
  - `next` (type_alias, line 107) `typedef struct cn_item { size_t a, b, open, close, next;`
  - `put` (function, line 21) `static int put(cn_out *o, const char *s, size_t n)`
  - `puts_` (function, line 39) `static int puts_(cn_out *o, const char *s)`
  - `rewind_to` (function, line 42) `static void rewind_to(cn_out *o, size_t mark)`
  - `is_ws` (function, line 47) `static int is_ws(char c)`
  - `skip_quoted` (function, line 50) `static size_t skip_quoted(const char *s, size_t i, size_t n)`
  - `block_end` (function, line 62) `static size_t block_end(const char *s, size_t i, size_t n)`
  - `escaped_at` (function, line 75) `static int escaped_at(const char *s, size_t a, size_t i)`
  - `next_item` (function, line 109) `static int next_item(const char *s, size_t i, size_t n, cn_item *it)`
  - `at_name` (function, line 147) `static void at_name(const char *s, size_t a, size_t b, char *nm, size_t cap)`
  - `at_is_group` (function, line 159) `static int at_is_group(const char *nm)`
  - `sels_free` (function, line 174) `static void sels_free(cn_sels *l)`
  - `split_list` (function, line 181) `static int split_list(const char *s, size_t a, size_t b, size_t *sa, size_t *sb, int max)`
  - `dup_span` (function, line 205) `static char *dup_span(const char *s, size_t n)`
  - `resolve_one` (function, line 216) `static char *resolve_one(const char *p, const char *c, size_t cn)`
  - `resolve_list` (function, line 253) `static int resolve_list(const char *s, size_t a, size_t b, const cn_sels *parents,
              ...`
  - `put_sels` (function, line 277) `static int put_sels(cn_out *o, const cn_sels *l)`
  - `flatten_style` (function, line 291) `static void flatten_style(cn_out *o, const char *s, size_t a, size_t b, const cn_sels *sels,
    ...`
  - `flatten_top` (function, line 339) `static void flatten_top(cn_out *o, const char *s, size_t a, size_t b, int depth)`
  - `put` (function, line 357) `put(o, s + it.open + 1, e - (it.open + 1)) != 0 || put(o, "}", 1) != 0)`
  - `cn_flatten` (function, line 377) `cn_status cn_flatten(const char *css, size_t len, char **out, size_t *out_len)`
  - `cn_has_nesting` (function, line 419) `int cn_has_nesting(const char *css, size_t len)`
  - `CN_STACK_MAX` (macro, line 11) `#define CN_STACK_MAX`
- Depends on: `include/css_nest.h`

## src/css_rebase.c
- Doc: rem_ident_ch: True for a character that continues a CSS identifier, so a `rem` glued to one is *...
- Layer: utility
- Language: c
- Symbols:
  - `css_media_height` (function, line 30) `int css_media_height(const css_media *m)`
  - `css_sheet_viewport_h` (function, line 34) `double css_sheet_viewport_h(const css_sheet *sheet)`
  - `rem_ident_ch` (function, line 41) `static int rem_ident_ch(char c)`
  - `rem_num_starts_after` (function, line 49) `static int rem_num_starts_after(char prev)`
  - `rem_emit_px` (function, line 59) `static int rem_emit_px(char *out, size_t cap, size_t *o, double px)`
  - `len_unit_px` (function, line 81) `static double len_unit_px(const char *u, size_t len, const len_rebase_ctx *c)`
  - `len_rebase` (function, line 113) `char *len_rebase(const char *s, size_t n, const len_rebase_ctx *c, size_t *outlen)`
  - `rem_rebase` (function, line 185) `static char *rem_rebase(const char *s, size_t n, double rem_px, size_t *outlen)`
  - `sheet_index` (function, line 193) `static void sheet_index(css_sheet *sh)`
  - `sheet_rewind` (function, line 198) `static void sheet_rewind(css_sheet *sh)`
  - `sheet_root_font_px` (function, line 239) `static double sheet_root_font_px(const css_sheet *sh, const css_media *m)`
  - `strip_comments` (function, line 250) `char *strip_comments(const char *text, size_t len, size_t *outlen)`
  - `var` (function, line 260) `* collected and forty var() declarations -- font sizes, widths, radii, the
     * whole theme -- ...`
  - `css_parse` (function, line 291) `css_status css_parse(const char *text, size_t len, css_sheet **out)`
  - `css_parse_media` (function, line 295) `css_status css_parse_media(const char *text, size_t len, const css_media *media,
                ...`
  - `css_parse_scoped` (function, line 300) `css_status css_parse_scoped(const char *text, size_t len, const css_media *media,
               ...`
  - `css_parse_logged` (function, line 305) `css_status css_parse_logged(const char *text, size_t len, const css_media *media,
               ...`
  - `css_free` (function, line 412) `void css_free(css_sheet *s)`
  - `content_attr_of` (function, line 437) `static const char *content_attr_of(const css_element *el, const char *name)`
  - `apply_decl` (function, line 446) `void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
                     ...`
  - `parent` (function, line 486) `* property from the parent (`inherit`), and an unset non-inherited one
         * stands at its i...`
  - `css_ua_heading_em` (function, line 950) `double css_ua_heading_em(int level)`
  - `css_computed_font_size_for_tag` (function, line 955) `double css_computed_font_size_for_tag(const css_style *o, double inherited_px, const char *tag)`
  - `computed_font_size` (function, line 963) `double computed_font_size(const css_style *o, const css_element *el)`
  - `page_view` (function, line 453) `* the generated text reaches page_view (which materialises it as a synthetic * run);`
- Depends on: `src/css_internal.h`

## src/css_select.c
- Doc: csel_hex_val: CSS Syntax 4.3.7 escape consumption (moved from css.c; shared by quoted content...
- Layer: utility
- Language: c
- Symbols:
  - `sel_buf` (struct, line 1348)
  - `is_site` (struct, line 1358)
  - `ce` (type_alias, line 1357) `typedef struct is_site { size_t cs, ce;`
  - `csel_hex_val` (function, line 25) `int csel_hex_val(char c)`
  - `csel_emit_utf8` (function, line 32) `size_t csel_emit_utf8(unsigned int cp, char *out)`
  - `csel_unescape` (function, line 54) `void csel_unescape(char *dst, size_t cap, const char *src, size_t n)`
  - `csel_escape_len` (function, line 93) `size_t csel_escape_len(const char *s, size_t i, size_t b)`
  - `csel_decl_end` (function, line 106) `size_t csel_decl_end(const char *s, size_t i, size_t b, int stop_brace)`
  - `ident_hash` (function, line 123) `static unsigned long long ident_hash(const char *s, size_t n)`
  - `csel_ident_fold` (function, line 129) `void csel_ident_fold(const char *src, size_t len, char *dst)`
  - `csel_ident_eq` (function, line 144) `int csel_ident_eq(const char *stored, const char *tok, size_t tlen)`
  - `csel_read_ident` (function, line 152) `int csel_read_ident(const char *s, size_t *ip, size_t b, char *dst, int lower)`
  - `parse_attr_sel` (function, line 186) `static int parse_attr_sel(const char *s, size_t *ip, size_t b, css_attr_match *am)`
  - `parse_nth_arg` (function, line 243) `static int parse_nth_arg(const char *s, size_t a, size_t b, int *A, int *B)`
  - `simple_pseudo_kind` (function, line 441) `static int simple_pseudo_kind(const char *nm)`
  - `parse_sub_compound` (function, line 463) `static int parse_sub_compound(const char *s, size_t a, size_t b, css_sub_sel *sub)`
  - `is_sel_space` (function, line 510) `static int is_sel_space(char c)`
  - `last_arg_compound` (function, line 516) `static size_t last_arg_compound(const char *s, size_t a, size_t b, int *comb, size_t *left_end)`
  - `parse_compound` (function, line 575) `static int parse_compound(const char *s, size_t a, size_t b, css_compound *cp,
                  ...`
  - `selector` (function, line 617) `* the whole selector (fail closed). A chain deeper than CSS_MAX_COMPOUNDS is
 * dropped. Whitespa...`
  - `csel_element_feature_bits` (function, line 637) `unsigned long long csel_element_feature_bits(const css_element *e)`
  - `compute_anc_req` (function, line 652) `static unsigned long long compute_anc_req(const css_sel *sel)`
  - `csel_parse_core` (function, line 665) `static int csel_parse_core(const char *s, size_t a, size_t b, css_sel *sel)`
  - `compound_req` (function, line 761) `static unsigned long long compound_req(const css_compound *c)`
  - `compute_subj_req` (function, line 770) `static unsigned long long compute_subj_req(const css_sel *sel)`
  - `csel_compact_size` (function, line 781) `size_t csel_compact_size(int nparts)`
  - `csel_compact_dup` (function, line 787) `css_sel *csel_compact_dup(const css_sel *sel)`
  - `csel_parse` (function, line 796) `int csel_parse(const char *s, size_t a, size_t b, css_sel *sel)`
  - `el_attr_value` (function, line 807) `static const char *el_attr_value(const css_element *el, const char *name)`
  - `ends_with` (function, line 817) `static int ends_with(const char *v, const char *suf, int ci)`
  - `has_word` (function, line 825) `static int has_word(const char *v, const char *w, int ci)`
  - `attr_matches` (function, line 840) `static int attr_matches(const css_attr_match *am, const css_element *el)`
  - `nth_matches` (function, line 860) `static int nth_matches(int A, int B, int idx)`
  - `is_form_control` (function, line 869) `static int is_form_control(const char *tag)`
  - `sub_sel_matches` (function, line 882) `static int sub_sel_matches(const css_sub_sel *sub, const css_element *el)`
  - `sub_arg_matches` (function, line 911) `static int sub_arg_matches(const css_sel *sel, int idx, const css_element *el)`
  - `compound_matches` (function, line 1149) `static int compound_matches(const css_compound *c, const css_element *el,
                       ...`
  - `built` (function, line 1184) `* chains the caller built (an element without parent/prev links never matches
 * through that com...`
  - `pseudo_is_local` (function, line 1229) `static int pseudo_is_local(int kind)`
  - `csel_needs_structure` (function, line 1242) `int csel_needs_structure(const css_sel *sel)`
  - `csel_matches` (function, line 1265) `int csel_matches(const css_sel *sel, const css_element *el, const char *target_id,
              ...`
  - `is_sel_ws` (function, line 1275) `static int is_sel_ws(char c)`
  - `compound_end` (function, line 1279) `static size_t compound_end(const char *s, size_t i, size_t b)`
  - `close_paren` (function, line 1296) `static size_t close_paren(const char *s, size_t i, size_t b)`
  - `trim_span` (function, line 1326) `static void trim_span(const char *s, size_t *x, size_t *y)`
  - `type_len` (function, line 1332) `static size_t type_len(const char *t, size_t n)`
  - `sb_put` (function, line 1350) `static void sb_put(sel_buf *w, const char *t, size_t n)`
  - `arg_is_complex` (function, line 1365) `static int arg_is_complex(const char *s, size_t x, size_t y)`
  - `find_is_site` (function, line 1374) `static int find_is_site(const char *s, size_t a, size_t b, is_site *st)`
  - `site_spec` (function, line 1436) `static int site_spec(const char *s, size_t b, const is_site *st, int depth)`
  - `text_spec` (function, line 1477) `static int text_spec(const char *t, size_t n, int depth)`
  - `complex_alt` (function, line 1497) `static int complex_alt(const char *s, size_t b, const is_site *st, size_t x, size_t y,
          ...`
  - `push_alt` (function, line 1523) `static size_t push_alt(const char *t, size_t n, int spec, csel_is_alt *out, size_t cap,
         ...`
  - `expand_is_depth` (function, line 1548) `static int expand_is_depth(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,
     ...`
  - `csel_expand_is` (function, line 1619) `int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,
             ...`
  - `take_sub_arg` (function, line 295) `static int take_sub_arg(const char *s, size_t a, size_t b, css_sel *sel, int strict, int chain);`
  - `between` (function, line 386) `* between ( and ) is split on commas (not inside [] or ());`
  - `seven` (function, line 671) `* pay for the other seven (a css_sel is ~12.8 KiB). */ memset(sel, 0, offsetof(css_sel, parts));`
  - `pseudo_matches` (function, line 878) `static int pseudo_matches(const css_pseudo_match *pm, const css_element *el, const css_sel *sel, const char...`
  - `HAS_MAX_DEPTH` (macro, line 1008) `#define HAS_MAX_DEPTH`
- Depends on: `include/css_select.h`

## src/css_text.c
- Doc: --- text-presentation extensions (Hito 23b-6) ---
- Layer: utility
- Language: c
- Symbols:
  - `ct_family_of` (function, line 18) `static int ct_family_of(const char *name)`
  - `ct_interp_fontfamily` (function, line 47) `int ct_interp_fontfamily(const char *v)`
  - `ct_interp_texttransform` (function, line 69) `int ct_interp_texttransform(const char *v)`
  - `ct_interp_valign` (function, line 91) `int ct_interp_valign(const char *v)`
  - `ct_expand_valign` (function, line 122) `int ct_expand_valign(const char *val, css_decl *dst, int cap)`
  - `transition_prop_one` (function, line 139) `static int transition_prop_one(const char *v)`
  - `ct_interp_whitespace` (function, line 182) `int ct_interp_whitespace(const char *v)`
  - `ct_interp_tabsize` (function, line 195) `int ct_interp_tabsize(const char *v)`
  - `ct_interp_textdeco_style` (function, line 206) `int ct_interp_textdeco_style(const char *v)`
  - `ct_interp_textdeco_thickness` (function, line 217) `int ct_interp_textdeco_thickness(const char *v)`
  - `ct_interp_aspect_ratio` (function, line 229) `int ct_interp_aspect_ratio(const char *v, int *num, int *den)`
  - `ct_interp_direction` (function, line 271) `int ct_interp_direction(const char *v)`
  - `ct_liststyle_kw` (function, line 277) `static int ct_liststyle_kw(const char *t)`
  - `ct_liststyle_unknown_name` (function, line 298) `static int ct_liststyle_unknown_name(const char *t)`
  - `ct_interp_liststyle` (function, line 309) `int ct_interp_liststyle(const char *v)`
  - `ct_emit_spacing` (function, line 344) `int ct_emit_spacing(css_decl *dst, int cap, int slot, const char *val)`
  - `ct_expand_shadow` (function, line 357) `int ct_expand_shadow(const char *val, css_decl *dst, int cap)`
- Depends on: `include/css.h`, `include/css_box.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_select.h`, `include/css_text.h`, `include/css_values.h`

## src/css_values.c
- Doc: light_dark_arg: light-dark(<light>, <dark>) (CSS Color 5 section 6) at v: copies the LIGHT...
- Layer: utility
- Language: c
- Symbols:
  - `cv_parse_num` (function, line 11) `static int cv_parse_num(const char *s, double *out, const char **endp)`
  - `light_dark_arg` (function, line 24) `static int light_dark_arg(const char *v, char *buf, size_t cap, const char **end)`
  - `is_light_dark` (function, line 47) `static int is_light_dark(const char *v)`
  - `parse_color_depth` (function, line 55) `static int parse_color_depth(const char *v, int depth)`
  - `cv_parse_color` (function, line 87) `int cv_parse_color(const char *v)`
  - `cv_interp_color` (function, line 92) `int cv_interp_color(const char *v)`
  - `cv_color_ok` (function, line 97) `int cv_color_ok(int c)`
  - `mix_arg` (function, line 106) `static int mix_arg(const char *s, size_t n, double *pct, double *alpha, int *rgb, int depth)`
  - `mix_solve` (function, line 155) `static int mix_solve(const char *v, int depth, int *rgb_out, double *alpha_out)`
  - `mix_color` (function, line 216) `static int mix_color(const char *v, int depth)`
  - `mix_alpha` (function, line 224) `static int mix_alpha(const char *v, int depth)`
  - `cv_bg_alpha_of` (function, line 244) `int cv_bg_alpha_of(const char *v)`
  - `alpha_of_depth` (function, line 249) `static int alpha_of_depth(const char *v, int depth)`
  - `cv_interp_bg` (function, line 374) `int cv_interp_bg(const char *v)`
  - `cv_parse_color_t7` (function, line 419) `int cv_parse_color_t7(const char *v)`
  - `cv_text_color` (function, line 436) `int cv_text_color(const char *v)`
  - `cv_filter_scale` (function, line 445) `double cv_filter_scale(int pct)`
  - `CV_LD_MAX` (macro, line 18) `#define CV_LD_MAX`
- Depends on: `include/css.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_select.h`, `include/css_values.h`

## src/css_vars.c
- Doc: find_slot: Index into t->slot where name lives, or the empty slot where it would go. * Requires...
- Layer: utility
- Language: c
- Symbols:
  - `name_hash` (function, line 12) `static size_t name_hash(const char *s, size_t n)`
  - `dup_n` (function, line 21) `static char *dup_n(const char *s, size_t n)`
  - `find_slot` (function, line 32) `static size_t find_slot(const cvr_table *t, const char *name, size_t nlen)`
  - `grow` (function, line 45) `static int grow(cvr_table *t)`
  - `cvr_set` (function, line 67) `int cvr_set(cvr_table *t, const char *name, size_t nlen, const char *value, size_t vlen)`
  - `cvr_get` (function, line 94) `const char *cvr_get(const cvr_table *t, const char *name, size_t nlen)`
  - `cvr_count` (function, line 100) `size_t cvr_count(const cvr_table *t)`
  - `cvr_reset` (function, line 102) `void cvr_reset(cvr_table *t)`
  - `cvr_free` (function, line 112) `void cvr_free(cvr_table *t)`
  - `is_ws` (function, line 120) `static int is_ws(char c)`
  - `without_important` (function, line 124) `static size_t without_important(const char *val, size_t n)`
  - `cvr_collect_decls` (function, line 139) `void cvr_collect_decls(cvr_table *t, const char *s, size_t a, size_t b)`
  - `wide_keyword` (function, line 168) `static int wide_keyword(const char *v)`
  - `scope_get` (function, line 179) `static const char *scope_get(const cvr_scope *sc, const char *name, size_t nlen)`
  - `env_value` (function, line 204) `static const char *env_value(const char *name, size_t n)`
  - `resolve_rec` (function, line 214) `static int resolve_rec(const char *val, size_t vlen, char *out, size_t outcap,
                  ...`
  - `cvr_resolve` (function, line 303) `int cvr_resolve(const char *val, char *out, size_t outcap, const cvr_scope *sc)`
  - `cvr_lookup` (function, line 312) `const char *cvr_lookup(const cvr_scope *sc, const char *name, size_t nlen)`
- Depends on: `include/css_select.h`, `include/css_vars.h`

## src/data_url.c
- Doc: b64_val: 0-63 for a base64 alphabet character, -1 otherwise.
- Layer: data_access
- Language: c
- Symbols:
  - `lower` (function, line 16) `static int lower(char c)`
  - `ci_starts_with` (function, line 20) `static int ci_starts_with(const char *s, const char *prefix)`
  - `du_is_data_url` (function, line 28) `int du_is_data_url(const char *url)`
  - `du_base64_payload` (function, line 32) `du_status du_base64_payload(const char *url, const char **payload, size_t *payload_len)`
  - `du_shape_ok` (function, line 59) `du_status du_shape_ok(const char *url)`
  - `b64_val` (function, line 70) `static int b64_val(unsigned char c)`
  - `du_base64_decode` (function, line 79) `du_status du_base64_decode(const char *b64, size_t b64_len, uint8_t **out, size_t *out_len)`
  - `hexval` (function, line 117) `static int hexval(char c)`
  - `ascii_ws` (function, line 124) `static int ascii_ws(char c)`
  - `ends_ci` (function, line 129) `static int ends_ci(const char *s, size_t n, const char *suf)`
  - `du_decode` (function, line 140) `du_status du_decode(const char *url, char *mime, size_t mime_cap, uint8_t **out, size_t *out_len)`
- Depends on: `include/data_url.h`

## src/disk_store.c
- Doc: fsync_dir: Best-effort fsync of the directory holding path, for crash durability of the * rename.
- Layer: data_access
- Language: c
- Symbols:
  - `fsync_dir` (function, line 32) `static void fsync_dir(const char *path)`
  - `map_ls` (function, line 50) `static ds_status map_ls(ls_status s)`
  - `ds_write` (function, line 66) `ds_status ds_write(const char *path, const uint8_t key[LS_KEY_LEN], ls_aead aead,
               ...`
  - `ds_read` (function, line 103) `ds_status ds_read(const char *path, const uint8_t key[LS_KEY_LEN],
                  uint8_t **ou...`
  - `ds_free` (function, line 136) `void ds_free(uint8_t *buf, size_t len)`
  - `_POSIX_C_SOURCE` (macro, line 11) `#define _POSIX_C_SOURCE`
- Depends on: `include/disk_store.h`, `include/local_store.h`, `include/util.h`

## src/dnr.c
- Doc: Within one priority: allow = allowAllRequests > block > upgradeScheme > redirect.
- Layer: utility
- Language: c
- Symbols:
  - `dlist` (struct, line 23)
  - `rule` (struct, line 25)
  - `hkey` (struct, line 35)
  - `hindex` (struct, line 37)
  - `dnr_engine` (struct, line 39)
  - `ctx` (struct, line 475)
  - `best` (struct, line 517)
  - `n` (type_alias, line 22) `typedef struct dlist { size_t off, n;`
  - `priority` (type_alias, line 24) `typedef struct rule { int id, ext, priority;`
  - `h` (type_alias, line 34) `typedef struct hkey { uint64_t h;`
  - `rank` (type_alias, line 516) `typedef struct best { int set, prio, rank;`
  - `act_rank` (function, line 17) `static int act_rank(int a)`
  - `dnr_type_from_name` (function, line 58) `int dnr_type_from_name(const char *name)`
  - `method_bit` (function, line 64) `static unsigned method_bit(const char *m)`
  - `grow` (function, line 75) `static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max)`
  - `arena_put` (function, line 88) `static size_t arena_put(dnr_engine *e, const char *s, size_t len, int lower)`
  - `dnr_new` (function, line 101) `dnr_engine *dnr_new(void)`
  - `dnr_rule_count` (function, line 103) `size_t dnr_rule_count(const dnr_engine *e)`
  - `hindex_free` (function, line 105) `static void hindex_free(hindex *x)`
  - `dnr_free` (function, line 107) `void dnr_free(dnr_engine *e)`
  - `ascii_printable` (function, line 121) `static int ascii_printable(const char *s, size_t n)`
  - `str_cmp` (function, line 126) `static int str_cmp(const void *a, const void *b)`
  - `parse_domains` (function, line 129) `static int parse_domains(dnr_engine *e, const jsl_doc *d, int obj, const char *key, dlist *out, i...`
  - `parse_types` (function, line 168) `static int parse_types(const jsl_doc *d, int obj, const char *key, uint32_t *mask, int *present)`
  - `parse_methods` (function, line 188) `static int parse_methods(const jsl_doc *d, int obj, const char *key, uint32_t *mask)`
  - `int_field` (function, line 207) `static int int_field(const jsl_doc *d, int obj, const char *key, int dflt, int *out)`
  - `parse_rule` (function, line 218) `static int parse_rule(dnr_engine *e, int ext, const jsl_doc *d, int obj, rule *r)`
  - `dnr_add_rules` (function, line 289) `long dnr_add_rules(dnr_engine *e, int ext, const char *json, size_t len)`
  - `fnv` (function, line 312) `static uint64_t fnv(const char *s, size_t n)`
  - `is_tok` (function, line 318) `static int is_tok(char c)`
  - `hput` (function, line 320) `static int hput(hindex *x, uint64_t h, uint32_t rule_i)`
  - `hkey_cmp` (function, line 328) `static int hkey_cmp(const void *a, const void *b)`
  - `hlower` (function, line 334) `static size_t hlower(const hindex *x, uint64_t h)`
  - `best_token` (function, line 344) `static int best_token(const rule *r, const char *body, size_t *ts, size_t *tl)`
  - `dnr_finish` (function, line 360) `int dnr_finish(dnr_engine *e)`
  - `is_sep` (function, line 397) `static int is_sep(unsigned char c)`
  - `fold` (function, line 402) `static unsigned char fold(unsigned char c, int cs)`
  - `glob_at` (function, line 406) `static int glob_at(const char *body, size_t m, const char *u, size_t s0, size_t n, int lead, int ...`
  - `host_range` (function, line 425) `static int host_range(const char *u, size_t n, size_t *hs, size_t *he)`
  - `filter_match` (function, line 445) `static int filter_match(const char *body, int left, int domain, int right, int cs, const char *u)`
  - `dnr_url_filter_match` (function, line 459) `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url)`
  - `list_has` (function, line 484) `static int list_has(const dnr_engine *e, const dlist *l, const char *host)`
  - `rule_matches` (function, line 501) `static int rule_matches(const dnr_engine *e, const rule *r, const ctx *c)`
  - `consider` (function, line 519) `static void consider(best *b, const rule *r)`
  - `eval_rule` (function, line 530) `static void eval_rule(const dnr_engine *e, uint32_t i, const ctx *c, best *per_ext, int only_allo...`
  - `lookup` (function, line 536) `static void lookup(const dnr_engine *e, const hindex *x, uint64_t h, const ctx *c, best *pe, int ...`
  - `host_suffixes` (function, line 540) `static void host_suffixes(const dnr_engine *e, const hindex *x, const char *host, const ctx *c, b...`
  - `collect` (function, line 549) `static void collect(const dnr_engine *e, const ctx *c, best *pe, int oaa, int slow)`
  - `host_of` (function, line 573) `static int host_of(const char *url, char *out)`
  - `ctx_init` (function, line 581) `static int ctx_init(ctx *c, const char *url, const char *init, dnr_type type, const char *method)`
  - `decide` (function, line 597) `static dnr_result decide(const dnr_engine *e, const dnr_request *req, int slow)`
  - `dnr_decide` (function, line 639) `dnr_result dnr_decide(const dnr_engine *e, const dnr_request *req)`
  - `dnr_decide_slow` (function, line 641) `dnr_result dnr_decide_slow(const dnr_engine *e, const dnr_request *req)`
  - `dnr_redirect_paths` (function, line 643) `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap)`
  - `DNR_MAX_EXTS` (macro, line 10) `#define DNR_MAX_EXTS`
  - `DNR_HOST_MAX` (macro, line 11) `#define DNR_HOST_MAX`
  - `DNR_RULES_FILE` (macro, line 12) `#define DNR_RULES_FILE`
- Depends on: `include/dnr.h`, `include/json_lite.h`, `include/request_policy.h`

## src/doc_title.c
- Doc: doc_title -- the <title> of a received document that has not been laid out yet.
- Layer: utility
- Language: c
- Symbols:
  - `dt_writer` (struct, line 12)
  - `is_ascii_space` (function, line 19) `static int is_ascii_space(unsigned c)`
  - `is_bidi_control` (function, line 23) `static int is_bidi_control(uint32_t cp)`
  - `lower` (function, line 28) `static unsigned lower(unsigned c)`
  - `utf8_next` (function, line 62) `static size_t utf8_next(const unsigned char *s, size_t n, uint32_t *cp)`
  - `char_ref` (function, line 83) `static size_t char_ref(const unsigned char *s, size_t n, uint32_t *cp)`
  - `at_end_tag` (function, line 116) `static int at_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)`
  - `find_end_tag` (function, line 125) `static size_t find_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)`
  - `dt_scan` (function, line 131) `int dt_scan(const char *html, size_t len, char *out, size_t cap)`
  - `DT_REPLACEMENT` (macro, line 8) `#define DT_REPLACEMENT`
  - `DT_MAX_CP` (macro, line 9) `#define DT_MAX_CP`
  - `DT_REF_DIGITS` (macro, line 10) `#define DT_REF_DIGITS`
- Depends on: `include/doc_title.h`

## src/dom.c
- Doc: to_lower_buf: #include <stdint.h> #include <stdlib.h> #include <string.h> #include...
- Layer: utility
- Language: c
- Symbols:
  - `sm_entry` (struct, line 55)
  - `strmap` (struct, line 64)
  - `pm_entry` (struct, line 154)
  - `ptrmap` (struct, line 160)
  - `dom_index` (struct, line 220)
  - `ih_block` (struct, line 918)
  - `ih_acc` (struct, line 923)
  - `to_lower_buf` (function, line 33) `static int to_lower_buf(const char *s, size_t n, char *out, size_t outcap)`
  - `ptr_hash` (function, line 45) `static size_t ptr_hash(const void *p)`
  - `sm_entry_append` (function, line 70) `static int sm_entry_append(sm_entry *e, dom_node_id id)`
  - `sm_grow` (function, line 82) `static int sm_grow(strmap *m)`
  - `sm_put` (function, line 99) `static int sm_put(strmap *m, const char *key, size_t klen, dom_node_id id)`
  - `sm_find` (function, line 127) `static const sm_entry *sm_find(const strmap *m, const char *key, size_t klen)`
  - `sm_free` (function, line 139) `static void sm_free(strmap *m)`
  - `pm_grow` (function, line 166) `static int pm_grow(ptrmap *m)`
  - `pm_put` (function, line 183) `static int pm_put(ptrmap *m, const void *key, dom_node_id id)`
  - `pm_get` (function, line 200) `static int pm_get(const ptrmap *m, const void *key, dom_node_id *out)`
  - `pm_free` (function, line 211) `static void pm_free(ptrmap *m)`
  - `node_next` (function, line 236) `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)`
  - `valid` (function, line 246) `static int valid(const dom_index *idx, dom_node_id n)`
  - `index_element` (function, line 258) `static int index_element(dom_index *idx, lxb_dom_element_t *el, dom_node_id id)`
  - `dom_build` (function, line 295) `dom_status dom_build(const hp_document *doc, dom_index **out)`
  - `dom_free` (function, line 337) `void dom_free(dom_index *idx)`
  - `dom_mutation_count` (function, line 349) `uint64_t dom_mutation_count(const dom_index *idx)`
  - `dom_note_repaint` (function, line 353) `void dom_note_repaint(dom_index *idx)`
  - `dom_node_count` (function, line 357) `size_t dom_node_count(const dom_index *idx)`
  - `node_in_document` (function, line 365) `static int node_in_document(const lxb_dom_node_t *node)`
  - `dom_get_element_by_id` (function, line 371) `dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id)`
  - `dom_is_connected` (function, line 377) `int dom_is_connected(const dom_index *idx, dom_node_id node)`
  - `dom_get_connected_by_id` (function, line 381) `dom_node_id dom_get_connected_by_id(const dom_index *idx, const char *id)`
  - `copy_ids` (function, line 404) `static size_t copy_ids(const sm_entry *e, dom_node_id *out, size_t cap)`
  - `dom_live_by_tag` (function, line 411) `size_t dom_live_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap)`
  - `dom_get_by_tag` (function, line 429) `size_t dom_get_by_tag(const dom_index *idx, const char *tag,
                      dom_node_id *o...`
  - `dom_get_by_class` (function, line 438) `size_t dom_get_by_class(const dom_index *idx, const char *cls,
                        dom_node_i...`
  - `id_of` (function, line 451) `static dom_node_id id_of(const dom_index *idx, const lxb_dom_node_t *node)`
  - `parse_selector_list` (function, line 461) `static size_t parse_selector_list(const char *sel, css_sel *out, size_t cap)`
  - `node_matches_any` (function, line 503) `static int node_matches_any(const lxb_dom_node_t *cn, const css_sel *sels, size_t nsel,
         ...`
  - `count` (function, line 512) `* count (may exceed cap), and returns DOM_NODE_NONE. */
static dom_node_id qs_walk(const dom_inde...`
  - `dom_query_selector` (function, line 542) `dom_node_id dom_query_selector(const dom_index *idx, dom_node_id root,
                          ...`
  - `dom_query_selector_all` (function, line 551) `size_t dom_query_selector_all(const dom_index *idx, dom_node_id root,
                           ...`
  - `dom_matches` (function, line 562) `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector)`
  - `dom_closest` (function, line 571) `dom_node_id dom_closest(const dom_index *idx, dom_node_id node,
                        const cha...`
  - `dom_document_position` (function, line 587) `size_t dom_document_position(const dom_index *idx, dom_node_id node)`
  - `dom_precedes` (function, line 592) `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b)`
  - `dom_node_at` (function, line 597) `dom_node_id dom_node_at(const dom_index *idx, size_t position)`
  - `dom_parent` (function, line 602) `dom_node_id dom_parent(const dom_index *idx, dom_node_id node)`
  - `dom_first_child` (function, line 612) `dom_node_id dom_first_child(const dom_index *idx, dom_node_id node)`
  - `dom_next_sibling` (function, line 620) `dom_node_id dom_next_sibling(const dom_index *idx, dom_node_id node)`
  - `dom_tag_name` (function, line 628) `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len)`
  - `dom_get_attribute` (function, line 639) `const char *dom_get_attribute(const dom_index *idx, dom_node_id node,
                           ...`
  - `dom_attribute_names` (function, line 661) `size_t dom_attribute_names(const dom_index *idx, dom_node_id node,
                           con...`
  - `dom_text_content` (function, line 679) `const char *dom_text_content(dom_index *idx, dom_node_id node, size_t *len)`
  - `dom_document_title` (function, line 705) `const char *dom_document_title(const dom_index *idx, size_t *len)`
  - `dom_set_text_content` (function, line 718) `dom_status dom_set_text_content(dom_index *idx, dom_node_id node,
                               ...`
  - `dom_set_document_title` (function, line 753) `dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len)`
  - `idx_push` (function, line 765) `static dom_status idx_push(dom_index *idx, lxb_dom_node_t *node, dom_node_id *out_id)`
  - `dom_create_element` (function, line 783) `dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id)`
  - `dom_append_child` (function, line 803) `dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child)`
  - `dom_remove_child` (function, line 818) `dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child)`
  - `dom_set_attribute` (function, line 827) `dom_status dom_set_attribute(dom_index *idx, dom_node_id node,
                             const...`
  - `dom_remove_attribute` (function, line 857) `dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name)`
  - `index_subtree` (function, line 867) `static dom_status index_subtree(dom_index *idx, lxb_dom_node_t *sub)`
  - `dom_set_inner_html` (function, line 877) `dom_status dom_set_inner_html(dom_index *idx, dom_node_id node,
                              con...`
  - `ih_append` (function, line 931) `static lxb_status_t ih_append(const lxb_char_t *data, size_t len, void *ctx)`
  - `ih_free` (function, line 958) `static void ih_free(ih_acc *a)`
  - `dom_get_inner_html` (function, line 985) `dom_status dom_get_inner_html(const dom_index *idx, dom_node_id node,
                           ...`
  - `dom_insert_before` (function, line 1015) `dom_status dom_insert_before(dom_index *idx, dom_node_id parent, dom_node_id child,
             ...`
  - `dom_clone_node` (function, line 1033) `dom_status dom_clone_node(dom_index *idx, dom_node_id node, int deep, dom_node_id *out_id)`
  - `dom_move_children` (function, line 1047) `dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent,
               ...`
  - `char_kind` (function, line 1081) `static int char_kind(const lxb_dom_node_t *n)`
  - `handle_of` (function, line 1092) `static dom_node_id handle_of(dom_index *idx, lxb_dom_node_t *n)`
  - `dom_node_kind` (function, line 1100) `int dom_node_kind(const dom_index *idx, dom_node_id node)`
  - `dom_child_node` (function, line 1104) `dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last)`
  - `dom_sibling_node` (function, line 1111) `dom_node_id dom_sibling_node(dom_index *idx, dom_node_id node, int prev)`
  - `dom_create_char_node` (function, line 1118) `dom_status dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len,
         ...`
  - `dom_handle_of_native` (function, line 1132) `dom_node_id dom_handle_of_native(dom_index *idx, const void *native)`
  - `dom_native_node` (function, line 1138) `const void *dom_native_node(const dom_index *idx, dom_node_id node)`
  - `dom_take_template_content` (function, line 1142) `dom_status dom_take_template_content(dom_index *idx, dom_node_id tmpl, dom_node_id holder)`
  - `dom_set_custom_defined` (function, line 1160) `dom_status dom_set_custom_defined(dom_index *idx, dom_node_id node)`
  - `_POSIX_C_SOURCE` (macro, line 11) `#define _POSIX_C_SOURCE`
  - `DOM_QS_MAX_SELECTORS` (macro, line 448) `#define DOM_QS_MAX_SELECTORS`
  - `IH_BLOCK_SIZE` (macro, line 916) `#define IH_BLOCK_SIZE`
- Depends on: `include/css_chain.h`, `include/css_select.h`, `include/dom.h`, `include/html_parse.h`, `include/util.h`


Next: [KB_src_p5.md](KB_src_p5.md)
