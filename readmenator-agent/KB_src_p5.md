# Subsystem: src (page 5 of 19)
Previous: [KB_src_p4.md](KB_src_p4.md)

## src/css_number.c
- Doc: arguments: #include "css_internal.h" #include <math.h> #define CNUM_DEPTH_MAX 16          /*...
- Layer: utility
- Language: c
- Symbols:
  - `cnum` (struct, line 13)
  - `blanks` (function, line 17) `static void blanks(cnum *c)`
  - `arguments` (function, line 20) `static int arguments(cnum *c, double *v, int cap, int *n)`
  - `value` (function, line 34) `static int value(cnum *c, double *out)`
  - `product` (function, line 62) `static int product(cnum *c, double *out)`
  - `sum` (function, line 75) `static int sum(cnum *c, double *out)`
  - `css_fold_numbers` (function, line 91) `int css_fold_numbers(const char *val, char *out, size_t cap)`
  - `CNUM_DEPTH_MAX` (macro, line 11) `#define CNUM_DEPTH_MAX`
- Depends on: `src/css_internal.h`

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
  - `content_attr_of` (function, line 433) `static const char *content_attr_of(const css_element *el, const char *name)`
  - `inherit_bit` (function, line 443) `static unsigned inherit_bit(int slot)`
  - `css_inherit_from` (function, line 469) `void css_inherit_from(css_style *st, const css_style *parent)`
  - `INH_LEN` (function, line 482) `INH_LEN(CSS_INH_WIDTH, width, CSS_PCT_WIDTH)
    INH_LEN(CSS_INH_HEIGHT, height, CSS_PCT_HEIGHT)
...`
  - `apply_decl` (function, line 509) `void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
                     ...`
  - `css_ua_heading_em` (function, line 1026) `double css_ua_heading_em(int level)`
  - `css_computed_font_size_for_tag` (function, line 1031) `double css_computed_font_size_for_tag(const css_style *o, double inherited_px, const char *tag)`
  - `computed_font_size` (function, line 1039) `double computed_font_size(const css_style *o, const css_element *el)`
  - `page_view` (function, line 516) `* the generated text reaches page_view (which materialises it as a synthetic * run);`
  - `INH_LEN` (macro, line 473) `#define INH_LEN(bit, field, slot)`
- Depends on: `src/css_internal.h`

## src/css_select.c
- Doc: sub_fn: +i; } if (!digits2 || i < b) return 0; B = sign2 * (int)v2; return 1; } if (!digits1 ||...
- Layer: utility
- Language: c
- Symbols:
  - `sub_fn` (struct, line 292)
  - `sel_buf` (struct, line 1458)
  - `is_site` (struct, line 1468)
  - `csel_req` (struct, line 760)
  - `b` (type_alias, line 292) `typedef struct sub_fn { size_t a, b;`
  - `ce` (type_alias, line 1467) `typedef struct is_site { size_t cs, ce;`
  - `csel_hex_val` (function, line 23) `int csel_hex_val(char c)`
  - `csel_emit_utf8` (function, line 30) `size_t csel_emit_utf8(unsigned int cp, char *out)`
  - `csel_unescape` (function, line 52) `void csel_unescape(char *dst, size_t cap, const char *src, size_t n)`
  - `csel_escape_len` (function, line 91) `size_t csel_escape_len(const char *s, size_t i, size_t b)`
  - `csel_decl_end` (function, line 104) `size_t csel_decl_end(const char *s, size_t i, size_t b, int stop_brace)`
  - `ident_hash` (function, line 121) `static unsigned long long ident_hash(const char *s, size_t n)`
  - `csel_ident_fold` (function, line 127) `void csel_ident_fold(const char *src, size_t len, char *dst)`
  - `csel_ident_eq` (function, line 142) `int csel_ident_eq(const char *stored, const char *tok, size_t tlen)`
  - `csel_read_ident` (function, line 150) `int csel_read_ident(const char *s, size_t *ip, size_t b, char *dst, int lower)`
  - `parse_attr_sel` (function, line 184) `static int parse_attr_sel(const char *s, size_t *ip, size_t b, css_attr_match *am)`
  - `parse_nth_arg` (function, line 241) `static int parse_nth_arg(const char *s, size_t a, size_t b, int *A, int *B)`
  - `parse_pseudo` (function, line 329) `static int parse_pseudo(const char *s, size_t *ip, size_t b, css_pseudo_match *pm,
              ...`
  - `simple_pseudo_kind` (function, line 480) `static int simple_pseudo_kind(const char *nm)`
  - `csel_sub_class` (function, line 503) `int csel_sub_class(const css_sub_sel *sub, int k, char *out)`
  - `sub_add_class` (function, line 514) `static int sub_add_class(css_sub_sel *sub, const char *name)`
  - `parse_sub_compound` (function, line 523) `static int parse_sub_compound(const char *s, size_t a, size_t b, css_sub_sel *sub, sub_fn *fn)`
  - `take_nested_list` (function, line 591) `static int take_nested_list(const char *s, const sub_fn *fn, css_sel *sel)`
  - `last_arg_compound` (function, line 618) `static size_t last_arg_compound(const char *s, size_t a, size_t b, int *comb, size_t *left_end)`
  - `strict` (function, line 647) `* Returns 0 only when strict (the :not() list) and the argument is unreadable or
 * the storage i...`
  - `parse_compound` (function, line 691) `static int parse_compound(const char *s, size_t a, size_t b, css_compound *cp,
                  ...`
  - `selector` (function, line 733) `* the whole selector (fail closed). A chain deeper than CSS_MAX_COMPOUNDS is
 * dropped. Whitespa...`
  - `attr_bits` (function, line 754) `static unsigned long long attr_bits(const char *name)`
  - `csel_element_feature_bits` (function, line 762) `unsigned long long csel_element_feature_bits(const css_element *e)`
  - `csel_element_attr_bits` (function, line 773) `unsigned long long csel_element_attr_bits(const css_element *e)`
  - `sub_req` (function, line 781) `static csel_req sub_req(const css_sub_sel *u)`
  - `compound_req` (function, line 797) `static csel_req compound_req(const css_sel *sel, const css_compound *c)`
  - `sub_slot_spec` (function, line 843) `static int sub_slot_spec(const css_sub_sel *u)`
  - `nested_spec` (function, line 849) `static int nested_spec(const css_sel *sel, const css_sub_sel *u)`
  - `csel_parse_core` (function, line 860) `static int csel_parse_core(const char *s, size_t a, size_t b, css_sel *sel)`
  - `csel_compact_size` (function, line 952) `size_t csel_compact_size(int nparts)`
  - `csel_compact_dup` (function, line 958) `css_sel *csel_compact_dup(const css_sel *sel)`
  - `csel_parse` (function, line 967) `int csel_parse(const char *s, size_t a, size_t b, css_sel *sel)`
  - `el_attr_value` (function, line 976) `static const char *el_attr_value(const css_element *el, const char *name)`
  - `ends_with` (function, line 986) `static int ends_with(const char *v, const char *suf, int ci)`
  - `has_word` (function, line 994) `static int has_word(const char *v, const char *w, int ci)`
  - `attr_matches` (function, line 1009) `static int attr_matches(const css_attr_match *am, const css_element *el)`
  - `csel_attr_value_ok` (function, line 1013) `int csel_attr_value_ok(const css_attr_match *am, const char *v)`
  - `nth_matches` (function, line 1032) `static int nth_matches(int A, int B, int idx)`
  - `is_form_control` (function, line 1041) `static int is_form_control(const char *tag)`
  - `sub_sel_matches` (function, line 1054) `static int sub_sel_matches(const css_sub_sel *sub, const css_element *el)`
  - `sub_arg_matches` (function, line 1080) `static int sub_arg_matches(const css_sel *sel, int idx, const css_element *el)`
  - `compound_matches` (function, line 1200) `static int compound_matches(const css_compound *c, const css_element *el,
                       ...`
  - `built` (function, line 1235) `* chains the caller built (an element without parent/prev links never matches
 * through that com...`
  - `pseudo_is_local` (function, line 1281) `static int pseudo_is_local(int kind)`
  - `csel_needs_structure` (function, line 1294) `int csel_needs_structure(const css_sel *sel)`
  - `csel_is_shadow_scoped` (function, line 1317) `int csel_is_shadow_scoped(const css_sel *sel)`
  - `csel_in_shadow` (function, line 1325) `int csel_in_shadow(const css_element *el)`
  - `pseudo_state` (function, line 1331) `static unsigned pseudo_state(int kind)`
  - `csel_state_hit` (function, line 1355) `int csel_state_hit(const css_sel *sel, unsigned bits, const css_element *el)`
  - `csel_matches` (function, line 1375) `int csel_matches(const css_sel *sel, const css_element *el, const char *target_id,
              ...`
  - `is_sel_ws` (function, line 1385) `static int is_sel_ws(char c)`
  - `compound_end` (function, line 1389) `static size_t compound_end(const char *s, size_t i, size_t b)`
  - `close_paren` (function, line 1406) `static size_t close_paren(const char *s, size_t i, size_t b)`
  - `trim_span` (function, line 1436) `static void trim_span(const char *s, size_t *x, size_t *y)`
  - `type_len` (function, line 1442) `static size_t type_len(const char *t, size_t n)`
  - `sb_put` (function, line 1460) `static void sb_put(sel_buf *w, const char *t, size_t n)`
  - `arg_is_complex` (function, line 1476) `static int arg_is_complex(const char *s, size_t x, size_t y)`
  - `find_is_site` (function, line 1485) `static int find_is_site(const char *s, size_t a, size_t b, is_site *st)`
  - `site_spec` (function, line 1549) `static int site_spec(const char *s, size_t b, const is_site *st, int depth)`
  - `text_spec` (function, line 1590) `static int text_spec(const char *t, size_t n, int depth)`
  - `complex_alt` (function, line 1610) `static int complex_alt(const char *s, size_t b, const is_site *st, size_t x, size_t y,
          ...`
  - `push_alt` (function, line 1636) `static size_t push_alt(const char *t, size_t n, int spec, csel_is_alt *out, size_t cap,
         ...`
  - `expand_is_depth` (function, line 1661) `static int expand_is_depth(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,
     ...`
  - `csel_expand_is` (function, line 1741) `int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,
             ...`
  - `take_sub_arg` (function, line 294) `static int take_sub_arg(const char *s, size_t a, size_t b, css_sel *sel, int strict, int rel);`
  - `between` (function, line 414) `* between ( and ) is split on commas (not inside [] or ());`
  - `seven` (function, line 866) `* pay for the other seven (a css_sel is ~12.8 KiB). */ memset(sel, 0, offsetof(css_sel, parts));`
  - `pseudo_matches` (function, line 1050) `static int pseudo_matches(const css_pseudo_match *pm, const css_element *el, const css_sel *sel, const char...`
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
  - `ct_interp_whitespace` (function, line 137) `int ct_interp_whitespace(const char *v)`
  - `ct_interp_tabsize` (function, line 150) `int ct_interp_tabsize(const char *v)`
  - `ct_interp_textdeco_style` (function, line 161) `int ct_interp_textdeco_style(const char *v)`
  - `ct_interp_textdeco_thickness` (function, line 172) `int ct_interp_textdeco_thickness(const char *v)`
  - `ct_interp_aspect_ratio` (function, line 184) `int ct_interp_aspect_ratio(const char *v, int *num, int *den)`
  - `ct_interp_direction` (function, line 226) `int ct_interp_direction(const char *v)`
  - `ct_liststyle_kw` (function, line 232) `static int ct_liststyle_kw(const char *t)`
  - `ct_liststyle_unknown_name` (function, line 253) `static int ct_liststyle_unknown_name(const char *t)`
  - `ct_interp_liststyle` (function, line 264) `int ct_interp_liststyle(const char *v)`
  - `ct_emit_spacing` (function, line 298) `int ct_emit_spacing(css_decl *dst, int cap, int slot, const char *val)`
  - `ct_expand_shadow` (function, line 314) `int ct_expand_shadow(const char *val, css_decl *dst, int cap)`
- Depends on: `include/css.h`, `include/css_box.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_select.h`, `include/css_text.h`, `include/css_values.h`

## src/css_transform.c
- Doc: individual_slot: css_transform -- `transform` as ONE property, and the individual `translate`...
- Layer: utility
- Language: c
- Symbols:
  - `individual_slot` (function, line 13) `static int individual_slot(int slot)`
  - `expand_transform` (function, line 29) `int expand_transform(const char *val, css_decl *dst, int cap)`
  - `or_identity` (function, line 106) `static int or_identity(int v, int identity)`
  - `other` (function, line 111) `* other (they measure different sides), so a turn that is not a half one keeps only its own share...`
- Depends on: `src/css_internal.h`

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
  - `fn_close` (function, line 250) `static const char *fn_close(const char *open)`
  - `alpha_of_depth` (function, line 260) `static int alpha_of_depth(const char *v, int depth)`
  - `cv_interp_bg` (function, line 387) `int cv_interp_bg(const char *v)`
  - `cv_parse_color_t7` (function, line 432) `int cv_parse_color_t7(const char *v)`
  - `cv_text_color` (function, line 449) `int cv_text_color(const char *v)`
  - `cv_filter_scale` (function, line 458) `double cv_filter_scale(int pct)`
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
  - `keep_apart` (function, line 216) `static int keep_apart(char *out, size_t outcap, size_t *o, size_t at)`
  - `resolve_rec` (function, line 225) `static int resolve_rec(const char *val, size_t vlen, char *out, size_t outcap,
                  ...`
  - `cvr_resolve` (function, line 317) `int cvr_resolve(const char *val, char *out, size_t outcap, const cvr_scope *sc)`
  - `cvr_lookup` (function, line 326) `const char *cvr_lookup(const cvr_scope *sc, const char *name, size_t nlen)`
- Depends on: `include/css_select.h`, `include/css_vars.h`

## src/data_refs.c
- Doc: data_refs -- see include/data_refs.h and spec/data_refs.md.
- Layer: data_access
- Language: c
- Symbols:
  - `is_ws` (function, line 12) `static int is_ws(char c)`
  - `lower` (function, line 13) `static int lower(char c)`
  - `is_image_url` (function, line 15) `static int is_image_url(const char *s, size_t n)`
  - `fnv` (function, line 21) `static uint64_t fnv(const char *s, size_t n, uint64_t h)`
  - `dr_is_ref` (function, line 26) `int dr_is_ref(const char *s)`
  - `dr_find` (function, line 28) `const char *dr_find(const dr_table *t, const char *ref)`
  - `dr_add` (function, line 34) `const char *dr_add(dr_table *t, const char *url, size_t len)`
  - `dr_clear` (function, line 62) `void dr_clear(dr_table *t)`
  - `hex` (function, line 69) `static int hex(char c)`
  - `escape` (function, line 76) `static size_t escape(const char *s, size_t i, size_t e, char *out, size_t *n)`
  - `argument` (function, line 93) `static int argument(const char *s, size_t a, size_t e, char *buf, size_t *n, size_t *end)`
  - `ident_ch` (function, line 114) `static int ident_ch(char c)`
  - `skip_token` (function, line 120) `static size_t skip_token(const char *s, size_t i, size_t e)`
  - `url_open` (function, line 134) `static size_t url_open(const char *s, size_t i, size_t e)`
  - `may_hold` (function, line 141) `static int may_hold(const char *s, size_t n)`
  - `dr_lift` (function, line 147) `char *dr_lift(dr_table *t, const char *css, size_t len, size_t *outlen)`
  - `dr_expand` (function, line 181) `int dr_expand(const dr_table *t, const char *text, char *out, size_t cap)`
  - `IMG_LEN` (macro, line 10) `#define IMG_LEN`
- Depends on: `include/data_refs.h`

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
  - `dlist` (struct, line 26)
  - `rule` (struct, line 28)
  - `hkey` (struct, line 41)
  - `hindex` (struct, line 43)
  - `dnr_engine` (struct, line 45)
  - `modhits` (struct, line 539)
  - `ctx` (struct, line 541)
  - `best` (struct, line 585)
  - `n` (type_alias, line 25) `typedef struct dlist { size_t off, n;`
  - `priority` (type_alias, line 27) `typedef struct rule { int id, ext, priority;`
  - `h` (type_alias, line 40) `typedef struct hkey { uint64_t h;`
  - `n` (type_alias, line 538) `typedef struct modhits { size_t n;`
  - `rank` (type_alias, line 584) `typedef struct best { int set, prio, rank;`
  - `act_rank` (function, line 20) `static int act_rank(int a)`
  - `dnr_type_from_name` (function, line 67) `int dnr_type_from_name(const char *name)`
  - `method_bit` (function, line 73) `static unsigned method_bit(const char *m)`
  - `grow` (function, line 84) `static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max)`
  - `arena_put` (function, line 97) `static size_t arena_put(dnr_engine *e, const char *s, size_t len, int lower)`
  - `dnr_new` (function, line 110) `dnr_engine *dnr_new(void)`
  - `dnr_rule_count` (function, line 112) `size_t dnr_rule_count(const dnr_engine *e)`
  - `hindex_free` (function, line 114) `static void hindex_free(hindex *x)`
  - `dnr_free` (function, line 116) `void dnr_free(dnr_engine *e)`
  - `ascii_printable` (function, line 132) `static int ascii_printable(const char *s, size_t n)`
  - `str_cmp` (function, line 137) `static int str_cmp(const void *a, const void *b)`
  - `parse_domains` (function, line 140) `static int parse_domains(dnr_engine *e, const jsl_doc *d, int obj, const char *key, dlist *out, i...`
  - `parse_types` (function, line 179) `static int parse_types(const jsl_doc *d, int obj, const char *key, uint32_t *mask, int *present)`
  - `parse_methods` (function, line 199) `static int parse_methods(const jsl_doc *d, int obj, const char *key, uint32_t *mask)`
  - `int_field` (function, line 218) `static int int_field(const jsl_doc *d, int obj, const char *key, int dflt, int *out)`
  - `parse_header_ops` (function, line 230) `static int parse_header_ops(dnr_engine *e, const jsl_doc *d, int action, const char *key, ho_side...`
  - `parse_rule` (function, line 252) `static int parse_rule(dnr_engine *e, int ext, const jsl_doc *d, int obj, rule *r)`
  - `dnr_add_rules` (function, line 347) `long dnr_add_rules(dnr_engine *e, int ext, const char *json, size_t len)`
  - `fnv` (function, line 373) `static uint64_t fnv(const char *s, size_t n)`
  - `is_tok` (function, line 379) `static int is_tok(char c)`
  - `hput` (function, line 381) `static int hput(hindex *x, uint64_t h, uint32_t rule_i)`
  - `hkey_cmp` (function, line 389) `static int hkey_cmp(const void *a, const void *b)`
  - `hlower` (function, line 395) `static size_t hlower(const hindex *x, uint64_t h)`
  - `best_token` (function, line 405) `static int best_token(const rule *r, const char *body, size_t *ts, size_t *tl)`
  - `dnr_finish` (function, line 421) `int dnr_finish(dnr_engine *e)`
  - `is_sep` (function, line 459) `static int is_sep(unsigned char c)`
  - `fold` (function, line 464) `static unsigned char fold(unsigned char c, int cs)`
  - `glob_at` (function, line 468) `static int glob_at(const char *body, size_t m, const char *u, size_t s0, size_t n, int lead, int ...`
  - `host_range` (function, line 487) `static int host_range(const char *u, size_t n, size_t *hs, size_t *he)`
  - `filter_match` (function, line 507) `static int filter_match(const char *body, int left, int domain, int right, int cs, const char *u)`
  - `dnr_url_filter_match` (function, line 521) `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url)`
  - `list_has` (function, line 551) `static int list_has(const dnr_engine *e, const dlist *l, const char *host)`
  - `rule_matches` (function, line 568) `static int rule_matches(const dnr_engine *e, const rule *r, const ctx *c)`
  - `consider` (function, line 587) `static void consider(best *b, const rule *r)`
  - `eval_rule` (function, line 598) `static void eval_rule(const dnr_engine *e, uint32_t i, const ctx *c, best *per_ext, int only_allo...`
  - `lookup` (function, line 611) `static void lookup(const dnr_engine *e, const hindex *x, uint64_t h, const ctx *c, best *pe, int ...`
  - `host_suffixes` (function, line 615) `static void host_suffixes(const dnr_engine *e, const hindex *x, const char *host, const ctx *c, b...`
  - `collect` (function, line 624) `static void collect(const dnr_engine *e, const ctx *c, best *pe, int oaa, int slow)`
  - `host_of` (function, line 648) `static int host_of(const char *url, char *out)`
  - `ctx_init` (function, line 656) `static int ctx_init(ctx *c, const char *url, const char *init, dnr_type type, const char *method)`
  - `decide` (function, line 672) `static dnr_result decide(const dnr_engine *e, const dnr_request *req, int slow)`
  - `dnr_decide` (function, line 724) `dnr_result dnr_decide(const dnr_engine *e, const dnr_request *req)`
  - `dnr_decide_slow` (function, line 726) `dnr_result dnr_decide_slow(const dnr_engine *e, const dnr_request *req)`
  - `dnr_redirect_paths` (function, line 728) `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap)`
  - `mod_cmp` (function, line 742) `static int mod_cmp(const void *a, const void *b)`
  - `header_ops` (function, line 749) `static size_t header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok...`
  - `dnr_header_ops` (function, line 788) `size_t dnr_header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, v...`
  - `dnr_header_ops_slow` (function, line 793) `size_t dnr_header_ops_slow(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ...`
  - `DNR_MAX_EXTS` (macro, line 12) `#define DNR_MAX_EXTS`
  - `DNR_MAX_REGEX_RULES` (macro, line 13) `#define DNR_MAX_REGEX_RULES`
  - `DNR_HOST_MAX` (macro, line 14) `#define DNR_HOST_MAX`
  - `DNR_RULES_FILE` (macro, line 15) `#define DNR_RULES_FILE`
  - `DNR_MAX_HEADER_RULES` (macro, line 537) `#define DNR_MAX_HEADER_RULES`
- Depends on: `include/dnr.h`, `include/dnr_regex.h`, `include/header_ops.h`, `include/json_lite.h`, `include/request_policy.h`

## src/dnr_redirect.c
- Doc: dnr_redirect -- see include/dnr_redirect.h and spec/dnr_redirect.md.
- Layer: utility
- Language: c
- Symbols:
  - `obuf` (struct, line 11)
  - `piece` (struct, line 178)
  - `put` (function, line 13) `static void put(obuf *o, const char *s, size_t n)`
  - `putch` (function, line 20) `static void putch(obuf *o, char c)`
  - `put_pct` (function, line 22) `static void put_pct(obuf *o, unsigned char c)`
  - `alnum` (function, line 28) `static int alnum(unsigned char c)`
  - `put_param` (function, line 31) `static void put_param(obuf *o, const char *s, size_t n)`
  - `put_piece` (function, line 41) `static void put_piece(obuf *o, const char *s, size_t n, const char *ends)`
  - `usable` (function, line 50) `static int usable(const char *u)`
  - `str_member` (function, line 61) `static int str_member(const jsl_doc *d, int obj, const char *key, const char **s, size_t *n)`
  - `host_ok` (function, line 68) `static int host_ok(const char *s, size_t n)`
  - `port_ok` (function, line 75) `static int port_ok(const char *s, size_t n)`
  - `parse_query_transform` (function, line 85) `static int parse_query_transform(const jsl_doc *d, int q, obuf *o)`
  - `parse_transform` (function, line 111) `static int parse_transform(const jsl_doc *d, int t, obuf *o)`
  - `drd_parse` (function, line 139) `int drd_parse(const jsl_doc *d, int node, const drx *re, drd_kind *kind, char *plan, size_t cap)`
  - `span` (function, line 180) `static piece span(const char *a, const char *b)`
  - `next_rec` (function, line 183) `static char next_rec(const char **p, piece *v)`
  - `same` (function, line 193) `static int same(piece a, piece b)`
  - `param_key` (function, line 195) `static piece param_key(piece v)`
  - `transform_query` (function, line 203) `static void transform_query(const char *plan, piece q, obuf *o)`
  - `apply_transform` (function, line 252) `static int apply_transform(const char *plan, const char *url, obuf *o)`
  - `apply_regex` (function, line 307) `static int apply_regex(const char *plan, const drx *re, const char *url, obuf *o)`
  - `drd_apply` (function, line 324) `int drd_apply(drd_kind kind, const char *plan, const drx *re, const char *url, char *out, size_t ...`
  - `REC_END` (macro, line 8) `#define REC_END`
  - `KV` (macro, line 9) `#define KV`
  - `MAX_ADDS` (macro, line 200) `#define MAX_ADDS`
- Depends on: `include/dnr_redirect.h`

## src/dnr_regex.c
- Doc: perl_class: return (int)r->nn++; } static int new_class(parser *ps) { drx *r = ps->r; if (r->nc...
- Layer: utility
- Language: c
- Symbols:
  - `node` (struct, line 21)
  - `instr` (struct, line 27)
  - `cls` (struct, line 29)
  - `drx` (struct, line 31)
  - `parser` (struct, line 45)
  - `vm` (struct, line 471)
  - `job` (struct, line 563)
  - `walk` (struct, line 565)
  - `kont` (struct, line 632)
  - `bt` (struct, line 633)
  - `greedy` (type_alias, line 20) `typedef struct node { uint8_t type, c, greedy;`
  - `arg` (type_alias, line 26) `typedef struct instr { uint8_t op, arg;`
  - `bits` (type_alias, line 28) `typedef struct cls { uint8_t bits[32];`
  - `pc` (type_alias, line 562) `typedef struct job { int pc;`
  - `count` (type_alias, line 631) `typedef struct kont { int node, count;`
  - `lower` (function, line 52) `static int lower(int c)`
  - `is_word` (function, line 53) `static int is_word(int c)`
  - `new_node` (function, line 57) `static int new_node(parser *ps, uint8_t type)`
  - `new_class` (function, line 67) `static int new_class(parser *ps)`
  - `set_bit` (function, line 74) `static void set_bit(cls *c, int b)`
  - `has_bit` (function, line 75) `static int has_bit(const cls *c, int b)`
  - `perl_class` (function, line 78) `static int perl_class(cls *c, char e)`
  - `hexv` (function, line 91) `static int hexv(char c)`
  - `byte_escape` (function, line 98) `static int byte_escape(parser *ps)`
  - `fold_class` (function, line 122) `static void fold_class(cls *c)`
  - `parse_class` (function, line 127) `static int parse_class(parser *ps)`
  - `leaf_class` (function, line 165) `static int leaf_class(parser *ps, char e)`
  - `leaf_byte` (function, line 175) `static int leaf_byte(parser *ps, int b)`
  - `leaf_assert` (function, line 181) `static int leaf_assert(parser *ps, int k)`
  - `pair` (function, line 187) `static int pair(parser *ps, uint8_t type, int a, int b)`
  - `parse_atom` (function, line 195) `static int parse_atom(parser *ps, unsigned depth)`
  - `parse_count` (function, line 247) `static int parse_count(parser *ps, unsigned *mn, unsigned *mx)`
  - `parse_rep` (function, line 269) `static int parse_rep(parser *ps, unsigned depth)`
  - `parse_cat` (function, line 300) `static int parse_cat(parser *ps, unsigned depth)`
  - `parse_alt` (function, line 311) `static int parse_alt(parser *ps, unsigned depth)`
  - `top_items` (function, line 324) `static void top_items(const drx *r, int ni, int *out, size_t *n, size_t cap)`
  - `find_literal` (function, line 331) `static void find_literal(drx *r)`
  - `emit` (function, line 353) `static int emit(drx *r, uint8_t op, uint8_t arg, int x, int y)`
  - `gen` (function, line 359) `static int gen(drx *r, int ni)`
  - `drx_free` (function, line 412) `void drx_free(drx *r)`
  - `compile` (function, line 420) `static drx_status compile(const char *pat, size_t len, int case_sensitive, int save, drx **out)`
  - `drx_compile` (function, line 448) `drx_status drx_compile(const char *pat, size_t len, int case_sensitive, drx **out)`
  - `drx_compile_groups` (function, line 452) `drx_status drx_compile_groups(const char *pat, size_t len, int case_sensitive, drx **out)`
  - `drx_groups` (function, line 456) `int drx_groups(const drx *r)`
  - `assert_holds` (function, line 460) `static int assert_holds(int k, const unsigned char *t, size_t len, size_t pos)`
  - `add` (function, line 481) `static int add(vm *v, int *l, size_t *ln, int pc, size_t pos, uint32_t g)`
  - `has_run` (function, line 502) `static int has_run(const drx *r, const char *lit, size_t ln, const unsigned char *t, size_t len)`
  - `has_literal` (function, line 511) `static int has_literal(const drx *r, const unsigned char *t, size_t len)`
  - `drx_search` (function, line 519) `int drx_search(const drx *r, const char *text, size_t len)`
  - `push` (function, line 567) `static int push(walk *w, int pc, size_t pos)`
  - `walk_from` (function, line 580) `static int walk_from(const drx *r, const unsigned char *t, size_t len, size_t start, unsigned cha...`
  - `drx_match` (function, line 614) `int drx_match(const drx *r, const char *text, size_t len, size_t cap[DRX_CAPS])`
  - `bt_node` (function, line 637) `static int bt_node(bt *b, int ni, size_t pos, const kont *k)`
  - `bt_rep` (function, line 662) `static int bt_rep(bt *b, const node *x, int ni, int count, size_t pos, const kont *next)`
  - `bt_cont` (function, line 671) `static int bt_cont(bt *b, size_t pos, const kont *k)`
  - `drx_search_slow` (function, line 681) `int drx_search_slow(const drx *r, const char *text, size_t len, size_t *at)`
  - `REP_INF` (macro, line 18) `#define REP_INF`
  - `DRX_LITS` (macro, line 19) `#define DRX_LITS`
  - `DRX_STACK_PROG` (macro, line 517) `#define DRX_STACK_PROG`
  - `DRX_MAX_VISITS` (macro, line 560) `#define DRX_MAX_VISITS`
  - `DRX_MAX_JOBS` (macro, line 561) `#define DRX_MAX_JOBS`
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


Next: [KB_src_p6.md](KB_src_p6.md)
