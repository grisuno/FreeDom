# Subsystem: src (page 4 of 16)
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
  - `strip_comments` (function, line 245) `char *strip_comments(const char *text, size_t len, size_t *outlen)`
  - `var` (function, line 255) `* collected and forty var() declarations -- font sizes, widths, radii, the
     * whole theme -- ...`
  - `css_parse` (function, line 286) `css_status css_parse(const char *text, size_t len, css_sheet **out)`
  - `css_parse_media` (function, line 290) `css_status css_parse_media(const char *text, size_t len, const css_media *media,
                ...`
  - `css_parse_scoped` (function, line 295) `css_status css_parse_scoped(const char *text, size_t len, const css_media *media,
               ...`
  - `css_parse_logged` (function, line 300) `css_status css_parse_logged(const char *text, size_t len, const css_media *media,
               ...`
  - `css_free` (function, line 407) `void css_free(css_sheet *s)`
  - `content_attr_of` (function, line 432) `static const char *content_attr_of(const css_element *el, const char *name)`
  - `inherit_bit` (function, line 442) `static unsigned inherit_bit(int slot)`
  - `css_inherit_from` (function, line 468) `void css_inherit_from(css_style *st, const css_style *parent)`
  - `INH_LEN` (function, line 477) `INH_LEN(CSS_INH_WIDTH, width, CSS_PCT_WIDTH)
    INH_LEN(CSS_INH_HEIGHT, height, CSS_PCT_HEIGHT)
...`
  - `css_ua_heading_em` (function, line 1006) `double css_ua_heading_em(int level)`
  - `css_computed_font_size_for_tag` (function, line 1011) `double css_computed_font_size_for_tag(const css_style *o, double inherited_px, const char *tag)`
  - `computed_font_size` (function, line 1019) `double computed_font_size(const css_style *o, const css_element *el)`
  - `page_view` (function, line 504) `* the generated text reaches page_view (which materialises it as a synthetic * run);`
  - `INH_LEN` (macro, line 472) `#define INH_LEN(bit, field, slot)`
- Depends on: `src/css_internal.h`

## src/css_select.c
- Doc: csel_hex_val: CSS Syntax 4.3.7 escape consumption (moved from css.c; shared by quoted content...
- Layer: utility
- Language: c
- Symbols:
  - `sel_buf` (struct, line 1406)
  - `is_site` (struct, line 1416)
  - `ce` (type_alias, line 1415) `typedef struct is_site { size_t cs, ce;`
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
  - `csel_is_shadow_scoped` (function, line 1265) `int csel_is_shadow_scoped(const css_sel *sel)`
  - `csel_in_shadow` (function, line 1273) `int csel_in_shadow(const css_element *el)`
  - `pseudo_state` (function, line 1279) `static unsigned pseudo_state(int kind)`
  - `csel_state_hit` (function, line 1303) `int csel_state_hit(const css_sel *sel, unsigned bits, const css_element *el)`
  - `csel_matches` (function, line 1323) `int csel_matches(const css_sel *sel, const css_element *el, const char *target_id,
              ...`
  - `is_sel_ws` (function, line 1333) `static int is_sel_ws(char c)`
  - `compound_end` (function, line 1337) `static size_t compound_end(const char *s, size_t i, size_t b)`
  - `close_paren` (function, line 1354) `static size_t close_paren(const char *s, size_t i, size_t b)`
  - `trim_span` (function, line 1384) `static void trim_span(const char *s, size_t *x, size_t *y)`
  - `type_len` (function, line 1390) `static size_t type_len(const char *t, size_t n)`
  - `sb_put` (function, line 1408) `static void sb_put(sel_buf *w, const char *t, size_t n)`
  - `arg_is_complex` (function, line 1423) `static int arg_is_complex(const char *s, size_t x, size_t y)`
  - `find_is_site` (function, line 1432) `static int find_is_site(const char *s, size_t a, size_t b, is_site *st)`
  - `site_spec` (function, line 1494) `static int site_spec(const char *s, size_t b, const is_site *st, int depth)`
  - `text_spec` (function, line 1535) `static int text_spec(const char *t, size_t n, int depth)`
  - `complex_alt` (function, line 1555) `static int complex_alt(const char *s, size_t b, const is_site *st, size_t x, size_t y,
          ...`
  - `push_alt` (function, line 1581) `static size_t push_alt(const char *t, size_t n, int spec, csel_is_alt *out, size_t cap,
         ...`
  - `expand_is_depth` (function, line 1606) `static int expand_is_depth(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,
     ...`
  - `csel_expand_is` (function, line 1677) `int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,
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
  - `ct_emit_spacing` (function, line 343) `int ct_emit_spacing(css_decl *dst, int cap, int slot, const char *val)`
  - `ct_expand_shadow` (function, line 358) `int ct_expand_shadow(const char *val, css_decl *dst, int cap)`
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
  - `dlist` (struct, line 25)
  - `rule` (struct, line 27)
  - `hkey` (struct, line 38)
  - `hindex` (struct, line 40)
  - `dnr_engine` (struct, line 42)
  - `ctx` (struct, line 498)
  - `best` (struct, line 541)
  - `n` (type_alias, line 24) `typedef struct dlist { size_t off, n;`
  - `priority` (type_alias, line 26) `typedef struct rule { int id, ext, priority;`
  - `h` (type_alias, line 37) `typedef struct hkey { uint64_t h;`
  - `rank` (type_alias, line 540) `typedef struct best { int set, prio, rank;`
  - `act_rank` (function, line 19) `static int act_rank(int a)`
  - `dnr_type_from_name` (function, line 63) `int dnr_type_from_name(const char *name)`
  - `method_bit` (function, line 69) `static unsigned method_bit(const char *m)`
  - `grow` (function, line 80) `static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max)`
  - `arena_put` (function, line 93) `static size_t arena_put(dnr_engine *e, const char *s, size_t len, int lower)`
  - `dnr_new` (function, line 106) `dnr_engine *dnr_new(void)`
  - `dnr_rule_count` (function, line 108) `size_t dnr_rule_count(const dnr_engine *e)`
  - `hindex_free` (function, line 110) `static void hindex_free(hindex *x)`
  - `dnr_free` (function, line 112) `void dnr_free(dnr_engine *e)`
  - `ascii_printable` (function, line 128) `static int ascii_printable(const char *s, size_t n)`
  - `str_cmp` (function, line 133) `static int str_cmp(const void *a, const void *b)`
  - `parse_domains` (function, line 136) `static int parse_domains(dnr_engine *e, const jsl_doc *d, int obj, const char *key, dlist *out, i...`
  - `parse_types` (function, line 175) `static int parse_types(const jsl_doc *d, int obj, const char *key, uint32_t *mask, int *present)`
  - `parse_methods` (function, line 195) `static int parse_methods(const jsl_doc *d, int obj, const char *key, uint32_t *mask)`
  - `int_field` (function, line 214) `static int int_field(const jsl_doc *d, int obj, const char *key, int dflt, int *out)`
  - `parse_rule` (function, line 225) `static int parse_rule(dnr_engine *e, int ext, const jsl_doc *d, int obj, rule *r)`
  - `dnr_add_rules` (function, line 309) `long dnr_add_rules(dnr_engine *e, int ext, const char *json, size_t len)`
  - `fnv` (function, line 335) `static uint64_t fnv(const char *s, size_t n)`
  - `is_tok` (function, line 341) `static int is_tok(char c)`
  - `hput` (function, line 343) `static int hput(hindex *x, uint64_t h, uint32_t rule_i)`
  - `hkey_cmp` (function, line 351) `static int hkey_cmp(const void *a, const void *b)`
  - `hlower` (function, line 357) `static size_t hlower(const hindex *x, uint64_t h)`
  - `best_token` (function, line 367) `static int best_token(const rule *r, const char *body, size_t *ts, size_t *tl)`
  - `dnr_finish` (function, line 383) `int dnr_finish(dnr_engine *e)`
  - `is_sep` (function, line 420) `static int is_sep(unsigned char c)`
  - `fold` (function, line 425) `static unsigned char fold(unsigned char c, int cs)`
  - `glob_at` (function, line 429) `static int glob_at(const char *body, size_t m, const char *u, size_t s0, size_t n, int lead, int ...`
  - `host_range` (function, line 448) `static int host_range(const char *u, size_t n, size_t *hs, size_t *he)`
  - `filter_match` (function, line 468) `static int filter_match(const char *body, int left, int domain, int right, int cs, const char *u)`
  - `dnr_url_filter_match` (function, line 482) `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url)`
  - `list_has` (function, line 507) `static int list_has(const dnr_engine *e, const dlist *l, const char *host)`
  - `rule_matches` (function, line 524) `static int rule_matches(const dnr_engine *e, const rule *r, const ctx *c)`
  - `consider` (function, line 543) `static void consider(best *b, const rule *r)`
  - `eval_rule` (function, line 554) `static void eval_rule(const dnr_engine *e, uint32_t i, const ctx *c, best *per_ext, int only_allo...`
  - `lookup` (function, line 560) `static void lookup(const dnr_engine *e, const hindex *x, uint64_t h, const ctx *c, best *pe, int ...`
  - `host_suffixes` (function, line 564) `static void host_suffixes(const dnr_engine *e, const hindex *x, const char *host, const ctx *c, b...`
  - `collect` (function, line 573) `static void collect(const dnr_engine *e, const ctx *c, best *pe, int oaa, int slow)`
  - `host_of` (function, line 597) `static int host_of(const char *url, char *out)`
  - `ctx_init` (function, line 605) `static int ctx_init(ctx *c, const char *url, const char *init, dnr_type type, const char *method)`
  - `decide` (function, line 621) `static dnr_result decide(const dnr_engine *e, const dnr_request *req, int slow)`
  - `dnr_decide` (function, line 663) `dnr_result dnr_decide(const dnr_engine *e, const dnr_request *req)`
  - `dnr_decide_slow` (function, line 665) `dnr_result dnr_decide_slow(const dnr_engine *e, const dnr_request *req)`
  - `dnr_redirect_paths` (function, line 667) `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap)`
  - `DNR_MAX_EXTS` (macro, line 11) `#define DNR_MAX_EXTS`
  - `DNR_MAX_REGEX_RULES` (macro, line 12) `#define DNR_MAX_REGEX_RULES`
  - `DNR_HOST_MAX` (macro, line 13) `#define DNR_HOST_MAX`
  - `DNR_RULES_FILE` (macro, line 14) `#define DNR_RULES_FILE`
- Depends on: `include/dnr.h`, `include/dnr_regex.h`, `include/json_lite.h`, `include/request_policy.h`

## src/dnr_regex.c
- Doc: perl_class: return (int)r->nn++; } static int new_class(parser *ps) { drx *r = ps->r; if (r->nc...
- Layer: utility
- Language: c
- Symbols:
  - `node` (struct, line 21)
  - `instr` (struct, line 27)
  - `cls` (struct, line 29)
  - `drx` (struct, line 31)
  - `parser` (struct, line 44)
  - `vm` (struct, line 448)
  - `kont` (struct, line 536)
  - `bt` (struct, line 537)
  - `greedy` (type_alias, line 20) `typedef struct node { uint8_t type, c, greedy;`
  - `arg` (type_alias, line 26) `typedef struct instr { uint8_t op, arg;`
  - `bits` (type_alias, line 28) `typedef struct cls { uint8_t bits[32];`
  - `count` (type_alias, line 535) `typedef struct kont { int node, count;`
  - `lower` (function, line 51) `static int lower(int c)`
  - `is_word` (function, line 52) `static int is_word(int c)`
  - `new_node` (function, line 56) `static int new_node(parser *ps, uint8_t type)`
  - `new_class` (function, line 66) `static int new_class(parser *ps)`
  - `set_bit` (function, line 73) `static void set_bit(cls *c, int b)`
  - `has_bit` (function, line 74) `static int has_bit(const cls *c, int b)`
  - `perl_class` (function, line 77) `static int perl_class(cls *c, char e)`
  - `hexv` (function, line 90) `static int hexv(char c)`
  - `byte_escape` (function, line 97) `static int byte_escape(parser *ps)`
  - `fold_class` (function, line 121) `static void fold_class(cls *c)`
  - `parse_class` (function, line 126) `static int parse_class(parser *ps)`
  - `leaf_class` (function, line 164) `static int leaf_class(parser *ps, char e)`
  - `leaf_byte` (function, line 174) `static int leaf_byte(parser *ps, int b)`
  - `leaf_assert` (function, line 180) `static int leaf_assert(parser *ps, int k)`
  - `pair` (function, line 186) `static int pair(parser *ps, uint8_t type, int a, int b)`
  - `parse_atom` (function, line 194) `static int parse_atom(parser *ps, unsigned depth)`
  - `parse_count` (function, line 239) `static int parse_count(parser *ps, unsigned *mn, unsigned *mx)`
  - `parse_rep` (function, line 261) `static int parse_rep(parser *ps, unsigned depth)`
  - `parse_cat` (function, line 292) `static int parse_cat(parser *ps, unsigned depth)`
  - `parse_alt` (function, line 303) `static int parse_alt(parser *ps, unsigned depth)`
  - `top_items` (function, line 316) `static void top_items(const drx *r, int ni, int *out, size_t *n, size_t cap)`
  - `find_literal` (function, line 322) `static void find_literal(drx *r)`
  - `emit` (function, line 344) `static int emit(drx *r, uint8_t op, uint8_t arg, int x, int y)`
  - `gen` (function, line 350) `static int gen(drx *r, int ni)`
  - `drx_free` (function, line 400) `void drx_free(drx *r)`
  - `drx_compile` (function, line 408) `drx_status drx_compile(const char *pat, size_t len, int case_sensitive, drx **out)`
  - `assert_holds` (function, line 437) `static int assert_holds(int k, const unsigned char *t, size_t len, size_t pos)`
  - `add` (function, line 458) `static int add(vm *v, int *l, size_t *ln, int pc, size_t pos, uint32_t g)`
  - `has_run` (function, line 478) `static int has_run(const drx *r, const char *lit, size_t ln, const unsigned char *t, size_t len)`
  - `has_literal` (function, line 487) `static int has_literal(const drx *r, const unsigned char *t, size_t len)`
  - `drx_search` (function, line 495) `int drx_search(const drx *r, const char *text, size_t len)`
  - `bt_node` (function, line 541) `static int bt_node(bt *b, int ni, size_t pos, const kont *k)`
  - `bt_rep` (function, line 565) `static int bt_rep(bt *b, const node *x, int ni, int count, size_t pos, const kont *next)`
  - `bt_cont` (function, line 574) `static int bt_cont(bt *b, size_t pos, const kont *k)`
  - `drx_search_slow` (function, line 584) `int drx_search_slow(const drx *r, const char *text, size_t len)`
  - `REP_INF` (macro, line 18) `#define REP_INF`
  - `DRX_LITS` (macro, line 19) `#define DRX_LITS`
  - `DRX_STACK_PROG` (macro, line 493) `#define DRX_STACK_PROG`
- Depends on: `include/dnr_regex.h`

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


Next: [KB_src_p5.md](KB_src_p5.md)
