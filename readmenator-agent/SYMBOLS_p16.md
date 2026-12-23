# Symbols (page 16 of 34)
Previous: [SYMBOLS_p15.md](SYMBOLS_p15.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `puts_` | function | `src/css_nest.c:39` | `static int puts_(cn_out *o, const char *s)` |
| `resolve_list` | function | `src/css_nest.c:254` | `static int resolve_list(const char *s, size_t a, size_t b, const cn_sels *parents,               ...` |
| `resolve_one` | function | `src/css_nest.c:217` | `static char *resolve_one(const char *p, const char *c, size_t cn)` |
| `rewind_to` | function | `src/css_nest.c:42` | `static void rewind_to(cn_out *o, size_t mark)` |
| `sels_free` | function | `src/css_nest.c:175` | `static void sels_free(cn_sels *l)` |
| `skip_quoted` | function | `src/css_nest.c:50` | `static size_t skip_quoted(const char *s, size_t i, size_t n)` |
| `split_list` | function | `src/css_nest.c:182` | `static int split_list(const char *s, size_t a, size_t b, size_t *sa, size_t *sb, int max)` |
| `CNUM_DEPTH_MAX` | macro | `src/css_number.c:11` | `#define CNUM_DEPTH_MAX` |
| `arguments` | function | `src/css_number.c:20` | `static int arguments(cnum *c, double *v, int cap, int *n)` |
| `blanks` | function | `src/css_number.c:17` | `static void blanks(cnum *c)` |
| `cnum` | struct | `src/css_number.c:13` | `` |
| `css_fold_numbers` | function | `src/css_number.c:91` | `int css_fold_numbers(const char *val, char *out, size_t cap)` |
| `product` | function | `src/css_number.c:62` | `static int product(cnum *c, double *out)` |
| `sum` | function | `src/css_number.c:75` | `static int sum(cnum *c, double *out)` |
| `value` | function | `src/css_number.c:34` | `static int value(cnum *c, double *out)` |
| `INH_LEN` | macro | `src/css_rebase.c:472` | `#define INH_LEN(bit, field, slot)` |
| `INH_LEN` | function | `src/css_rebase.c:481` | `INH_LEN(CSS_INH_WIDTH, width, CSS_PCT_WIDTH)     INH_LEN(CSS_INH_HEIGHT, height, CSS_PCT_HEIGHT) ...` |
| `apply_decl` | function | `src/css_rebase.c:508` | `void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,                      ...` |
| `computed_font_size` | function | `src/css_rebase.c:1056` | `double computed_font_size(const css_style *o, const css_element *el)` |
| `content_attr_of` | function | `src/css_rebase.c:432` | `static const char *content_attr_of(const css_element *el, const char *name)` |
| `css_computed_font_size_for_tag` | function | `src/css_rebase.c:1048` | `double css_computed_font_size_for_tag(const css_style *o, double inherited_px, const char *tag)` |
| `css_free` | function | `src/css_rebase.c:407` | `void css_free(css_sheet *s)` |
| `css_inherit_from` | function | `src/css_rebase.c:468` | `void css_inherit_from(css_style *st, const css_style *parent)` |
| `css_media_height` | function | `src/css_rebase.c:30` | `int css_media_height(const css_media *m)` |
| `css_parse` | function | `src/css_rebase.c:286` | `css_status css_parse(const char *text, size_t len, css_sheet **out)` |
| `css_parse_logged` | function | `src/css_rebase.c:300` | `css_status css_parse_logged(const char *text, size_t len, const css_media *media,                ...` |
| `css_parse_media` | function | `src/css_rebase.c:290` | `css_status css_parse_media(const char *text, size_t len, const css_media *media,                 ...` |
| `css_parse_scoped` | function | `src/css_rebase.c:295` | `css_status css_parse_scoped(const char *text, size_t len, const css_media *media,                ...` |
| `css_sheet_viewport_h` | function | `src/css_rebase.c:34` | `double css_sheet_viewport_h(const css_sheet *sheet)` |
| `css_ua_heading_em` | function | `src/css_rebase.c:1043` | `double css_ua_heading_em(int level)` |
| `inherit_bit` | function | `src/css_rebase.c:442` | `static unsigned inherit_bit(int slot)` |
| `len_rebase` | function | `src/css_rebase.c:113` | `char *len_rebase(const char *s, size_t n, const len_rebase_ctx *c, size_t *outlen)` |
| `len_unit_px` | function | `src/css_rebase.c:81` | `static double len_unit_px(const char *u, size_t len, const len_rebase_ctx *c)` |
| `page_view` | function | `src/css_rebase.c:515` | `* the generated text reaches page_view (which materialises it as a synthetic * run);` |
| `rem_emit_px` | function | `src/css_rebase.c:59` | `static int rem_emit_px(char *out, size_t cap, size_t *o, double px)` |
| `rem_ident_ch` | function | `src/css_rebase.c:41` | `static int rem_ident_ch(char c)` |
| `rem_num_starts_after` | function | `src/css_rebase.c:49` | `static int rem_num_starts_after(char prev)` |
| `rem_rebase` | function | `src/css_rebase.c:185` | `static char *rem_rebase(const char *s, size_t n, double rem_px, size_t *outlen)` |
| `sheet_index` | function | `src/css_rebase.c:193` | `static void sheet_index(css_sheet *sh)` |
| `sheet_rewind` | function | `src/css_rebase.c:198` | `static void sheet_rewind(css_sheet *sh)` |
| `sheet_root_font_px` | function | `src/css_rebase.c:239` | `static double sheet_root_font_px(const css_sheet *sh, const css_media *m)` |
| `strip_comments` | function | `src/css_rebase.c:245` | `char *strip_comments(const char *text, size_t len, size_t *outlen)` |
| `var` | function | `src/css_rebase.c:255` | `* collected and forty var() declarations -- font sizes, widths, radii, the      * whole theme -- ...` |
| `arg_is_complex` | function | `src/css_select.c:1460` | `static int arg_is_complex(const char *s, size_t x, size_t y)` |
| `attr_bits` | function | `src/css_select.c:747` | `static unsigned long long attr_bits(const char *name)` |
| `attr_matches` | function | `src/css_select.c:1002` | `static int attr_matches(const css_attr_match *am, const css_element *el)` |
| `b` | type_alias | `src/css_select.c:292` | `typedef struct sub_fn { size_t a, b;` |
| `between` | function | `src/css_select.c:410` | `* between ( and ) is split on commas (not inside [] or ());` |
| `built` | function | `src/css_select.c:1219` | `* chains the caller built (an element without parent/prev links never matches  * through that com...` |
| `ce` | type_alias | `src/css_select.c:1451` | `typedef struct is_site { size_t cs, ce;` |
| `close_paren` | function | `src/css_select.c:1390` | `static size_t close_paren(const char *s, size_t i, size_t b)` |
| `complex_alt` | function | `src/css_select.c:1594` | `static int complex_alt(const char *s, size_t b, const is_site *st, size_t x, size_t y,           ...` |
| `compound_end` | function | `src/css_select.c:1373` | `static size_t compound_end(const char *s, size_t i, size_t b)` |
| `compound_matches` | function | `src/css_select.c:1184` | `static int compound_matches(const css_compound *c, const css_element *el,                        ...` |
| `compound_req` | function | `src/css_select.c:790` | `static csel_req compound_req(const css_sel *sel, const css_compound *c)` |
| `csel_attr_value_ok` | function | `src/css_select.c:1006` | `int csel_attr_value_ok(const css_attr_match *am, const char *v)` |
| `csel_compact_dup` | function | `src/css_select.c:951` | `css_sel *csel_compact_dup(const css_sel *sel)` |
| `csel_compact_size` | function | `src/css_select.c:945` | `size_t csel_compact_size(int nparts)` |
| `csel_decl_end` | function | `src/css_select.c:104` | `size_t csel_decl_end(const char *s, size_t i, size_t b, int stop_brace)` |
| `csel_element_attr_bits` | function | `src/css_select.c:766` | `unsigned long long csel_element_attr_bits(const css_element *e)` |
| `csel_element_feature_bits` | function | `src/css_select.c:755` | `unsigned long long csel_element_feature_bits(const css_element *e)` |
| `csel_emit_utf8` | function | `src/css_select.c:30` | `size_t csel_emit_utf8(unsigned int cp, char *out)` |
| `csel_escape_len` | function | `src/css_select.c:91` | `size_t csel_escape_len(const char *s, size_t i, size_t b)` |
| `csel_expand_is` | function | `src/css_select.c:1725` | `int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,              ...` |
| `csel_hex_val` | function | `src/css_select.c:23` | `int csel_hex_val(char c)` |
| `csel_ident_eq` | function | `src/css_select.c:142` | `int csel_ident_eq(const char *stored, const char *tok, size_t tlen)` |
| `csel_ident_fold` | function | `src/css_select.c:127` | `void csel_ident_fold(const char *src, size_t len, char *dst)` |
| `csel_in_shadow` | function | `src/css_select.c:1309` | `int csel_in_shadow(const css_element *el)` |
| `csel_is_shadow_scoped` | function | `src/css_select.c:1301` | `int csel_is_shadow_scoped(const css_sel *sel)` |
| `csel_matches` | function | `src/css_select.c:1359` | `int csel_matches(const css_sel *sel, const css_element *el, const char *target_id,               ...` |
| `csel_needs_structure` | function | `src/css_select.c:1278` | `int csel_needs_structure(const css_sel *sel)` |
| `csel_parse` | function | `src/css_select.c:960` | `int csel_parse(const char *s, size_t a, size_t b, css_sel *sel)` |
| `csel_parse_core` | function | `src/css_select.c:853` | `static int csel_parse_core(const char *s, size_t a, size_t b, css_sel *sel)` |
| `csel_read_ident` | function | `src/css_select.c:150` | `int csel_read_ident(const char *s, size_t *ip, size_t b, char *dst, int lower)` |
| `csel_req` | struct | `src/css_select.c:753` | `` |
| `csel_state_hit` | function | `src/css_select.c:1339` | `int csel_state_hit(const css_sel *sel, unsigned bits, const css_element *el)` |
| `csel_sub_class` | function | `src/css_select.c:496` | `int csel_sub_class(const css_sub_sel *sub, int k, char *out)` |
| `csel_unescape` | function | `src/css_select.c:52` | `void csel_unescape(char *dst, size_t cap, const char *src, size_t n)` |
| `el_attr_value` | function | `src/css_select.c:969` | `static const char *el_attr_value(const css_element *el, const char *name)` |
| `ends_with` | function | `src/css_select.c:979` | `static int ends_with(const char *v, const char *suf, int ci)` |
| `expand_is_depth` | function | `src/css_select.c:1645` | `static int expand_is_depth(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,      ...` |
| `find_is_site` | function | `src/css_select.c:1469` | `static int find_is_site(const char *s, size_t a, size_t b, is_site *st)` |
| `has_word` | function | `src/css_select.c:987` | `static int has_word(const char *v, const char *w, int ci)` |
| `ident_hash` | function | `src/css_select.c:121` | `static unsigned long long ident_hash(const char *s, size_t n)` |
| `is_form_control` | function | `src/css_select.c:1034` | `static int is_form_control(const char *tag)` |
| `is_sel_ws` | function | `src/css_select.c:1369` | `static int is_sel_ws(char c)` |
| `is_site` | struct | `src/css_select.c:1452` | `` |
| `last_arg_compound` | function | `src/css_select.c:611` | `static size_t last_arg_compound(const char *s, size_t a, size_t b, int *comb, size_t *left_end)` |
| `nested_spec` | function | `src/css_select.c:842` | `static int nested_spec(const css_sel *sel, const css_sub_sel *u)` |
| `nth_matches` | function | `src/css_select.c:1025` | `static int nth_matches(int A, int B, int idx)` |
| `parse_attr_sel` | function | `src/css_select.c:184` | `static int parse_attr_sel(const char *s, size_t *ip, size_t b, css_attr_match *am)` |
| `parse_compound` | function | `src/css_select.c:684` | `static int parse_compound(const char *s, size_t a, size_t b, css_compound *cp,                   ...` |
| `parse_nth_arg` | function | `src/css_select.c:241` | `static int parse_nth_arg(const char *s, size_t a, size_t b, int *A, int *B)` |
| `parse_pseudo` | function | `src/css_select.c:329` | `static int parse_pseudo(const char *s, size_t *ip, size_t b, css_pseudo_match *pm,               ...` |
| `parse_sub_compound` | function | `src/css_select.c:516` | `static int parse_sub_compound(const char *s, size_t a, size_t b, css_sub_sel *sub, sub_fn *fn)` |
| `pseudo_is_local` | function | `src/css_select.c:1265` | `static int pseudo_is_local(int kind)` |
| `pseudo_matches` | function | `src/css_select.c:1043` | `static int pseudo_matches(const css_pseudo_match *pm, const css_element *el, const css_sel *sel, const char...` |
| `pseudo_state` | function | `src/css_select.c:1315` | `static unsigned pseudo_state(int kind)` |
| `push_alt` | function | `src/css_select.c:1620` | `static size_t push_alt(const char *t, size_t n, int spec, csel_is_alt *out, size_t cap,          ...` |
| `sb_put` | function | `src/css_select.c:1444` | `static void sb_put(sel_buf *w, const char *t, size_t n)` |
| `sel_buf` | struct | `src/css_select.c:1442` | `` |
| `selector` | function | `src/css_select.c:726` | `* the whole selector (fail closed). A chain deeper than CSS_MAX_COMPOUNDS is  * dropped. Whitespa...` |
| `seven` | function | `src/css_select.c:859` | `* pay for the other seven (a css_sel is ~12.8 KiB). */ memset(sel, 0, offsetof(css_sel, parts));` |
| `simple_pseudo_kind` | function | `src/css_select.c:474` | `static int simple_pseudo_kind(const char *nm)` |
| `site_spec` | function | `src/css_select.c:1533` | `static int site_spec(const char *s, size_t b, const is_site *st, int depth)` |
| `strict` | function | `src/css_select.c:640` | `* Returns 0 only when strict (the :not() list) and the argument is unreadable or  * the storage i...` |
| `sub_add_class` | function | `src/css_select.c:507` | `static int sub_add_class(css_sub_sel *sub, const char *name)` |
| `sub_arg_matches` | function | `src/css_select.c:1073` | `static int sub_arg_matches(const css_sel *sel, int idx, const css_element *el)` |
| `sub_fn` | struct | `src/css_select.c:292` | `` |
| `sub_req` | function | `src/css_select.c:774` | `static csel_req sub_req(const css_sub_sel *u)` |
| `sub_sel_matches` | function | `src/css_select.c:1047` | `static int sub_sel_matches(const css_sub_sel *sub, const css_element *el)` |
| `sub_slot_spec` | function | `src/css_select.c:836` | `static int sub_slot_spec(const css_sub_sel *u)` |
| `take_nested_list` | function | `src/css_select.c:584` | `static int take_nested_list(const char *s, const sub_fn *fn, css_sel *sel)` |
| `take_sub_arg` | function | `src/css_select.c:294` | `static int take_sub_arg(const char *s, size_t a, size_t b, css_sel *sel, int strict, int rel);` |
| `text_spec` | function | `src/css_select.c:1574` | `static int text_spec(const char *t, size_t n, int depth)` |
| `trim_span` | function | `src/css_select.c:1420` | `static void trim_span(const char *s, size_t *x, size_t *y)` |
| `type_len` | function | `src/css_select.c:1426` | `static size_t type_len(const char *t, size_t n)` |
| `ct_emit_spacing` | function | `src/css_text.c:343` | `int ct_emit_spacing(css_decl *dst, int cap, int slot, const char *val)` |
| `ct_expand_shadow` | function | `src/css_text.c:359` | `int ct_expand_shadow(const char *val, css_decl *dst, int cap)` |
| `ct_expand_valign` | function | `src/css_text.c:122` | `int ct_expand_valign(const char *val, css_decl *dst, int cap)` |
| `ct_family_of` | function | `src/css_text.c:18` | `static int ct_family_of(const char *name)` |
| `ct_interp_aspect_ratio` | function | `src/css_text.c:229` | `int ct_interp_aspect_ratio(const char *v, int *num, int *den)` |
| `ct_interp_direction` | function | `src/css_text.c:271` | `int ct_interp_direction(const char *v)` |
| `ct_interp_fontfamily` | function | `src/css_text.c:47` | `int ct_interp_fontfamily(const char *v)` |
| `ct_interp_liststyle` | function | `src/css_text.c:309` | `int ct_interp_liststyle(const char *v)` |
| `ct_interp_tabsize` | function | `src/css_text.c:195` | `int ct_interp_tabsize(const char *v)` |
| `ct_interp_textdeco_style` | function | `src/css_text.c:206` | `int ct_interp_textdeco_style(const char *v)` |
| `ct_interp_textdeco_thickness` | function | `src/css_text.c:217` | `int ct_interp_textdeco_thickness(const char *v)` |
| `ct_interp_texttransform` | function | `src/css_text.c:69` | `int ct_interp_texttransform(const char *v)` |
| `ct_interp_valign` | function | `src/css_text.c:91` | `int ct_interp_valign(const char *v)` |
| `ct_interp_whitespace` | function | `src/css_text.c:182` | `int ct_interp_whitespace(const char *v)` |
| `ct_liststyle_kw` | function | `src/css_text.c:277` | `static int ct_liststyle_kw(const char *t)` |
| `ct_liststyle_unknown_name` | function | `src/css_text.c:298` | `static int ct_liststyle_unknown_name(const char *t)` |
| `transition_prop_one` | function | `src/css_text.c:139` | `static int transition_prop_one(const char *v)` |
| `expand_transform` | function | `src/css_transform.c:29` | `int expand_transform(const char *val, css_decl *dst, int cap)` |
| `individual_slot` | function | `src/css_transform.c:13` | `static int individual_slot(int slot)` |
| `or_identity` | function | `src/css_transform.c:106` | `static int or_identity(int v, int identity)` |
| `other` | function | `src/css_transform.c:111` | `* other (they measure different sides), so a turn that is not a half one keeps only its own share...` |
| `CV_LD_MAX` | macro | `src/css_values.c:18` | `#define CV_LD_MAX` |
| `alpha_of_depth` | function | `src/css_values.c:260` | `static int alpha_of_depth(const char *v, int depth)` |
| `cv_bg_alpha_of` | function | `src/css_values.c:244` | `int cv_bg_alpha_of(const char *v)` |
| `cv_color_ok` | function | `src/css_values.c:97` | `int cv_color_ok(int c)` |
| `cv_filter_scale` | function | `src/css_values.c:458` | `double cv_filter_scale(int pct)` |
| `cv_interp_bg` | function | `src/css_values.c:387` | `int cv_interp_bg(const char *v)` |
| `cv_interp_color` | function | `src/css_values.c:92` | `int cv_interp_color(const char *v)` |
| `cv_parse_color` | function | `src/css_values.c:87` | `int cv_parse_color(const char *v)` |
| `cv_parse_color_t7` | function | `src/css_values.c:432` | `int cv_parse_color_t7(const char *v)` |
| `cv_parse_num` | function | `src/css_values.c:11` | `static int cv_parse_num(const char *s, double *out, const char **endp)` |
| `cv_text_color` | function | `src/css_values.c:449` | `int cv_text_color(const char *v)` |
| `fn_close` | function | `src/css_values.c:250` | `static const char *fn_close(const char *open)` |
| `is_light_dark` | function | `src/css_values.c:47` | `static int is_light_dark(const char *v)` |
| `light_dark_arg` | function | `src/css_values.c:24` | `static int light_dark_arg(const char *v, char *buf, size_t cap, const char **end)` |
| `mix_alpha` | function | `src/css_values.c:224` | `static int mix_alpha(const char *v, int depth)` |
| `mix_arg` | function | `src/css_values.c:106` | `static int mix_arg(const char *s, size_t n, double *pct, double *alpha, int *rgb, int depth)` |
| `mix_color` | function | `src/css_values.c:216` | `static int mix_color(const char *v, int depth)` |
| `mix_solve` | function | `src/css_values.c:155` | `static int mix_solve(const char *v, int depth, int *rgb_out, double *alpha_out)` |
| `parse_color_depth` | function | `src/css_values.c:55` | `static int parse_color_depth(const char *v, int depth)` |
| `cvr_collect_decls` | function | `src/css_vars.c:139` | `void cvr_collect_decls(cvr_table *t, const char *s, size_t a, size_t b)` |
| `cvr_count` | function | `src/css_vars.c:100` | `size_t cvr_count(const cvr_table *t)` |
| `cvr_free` | function | `src/css_vars.c:112` | `void cvr_free(cvr_table *t)` |
| `cvr_get` | function | `src/css_vars.c:94` | `const char *cvr_get(const cvr_table *t, const char *name, size_t nlen)` |
| `cvr_lookup` | function | `src/css_vars.c:326` | `const char *cvr_lookup(const cvr_scope *sc, const char *name, size_t nlen)` |
| `cvr_reset` | function | `src/css_vars.c:102` | `void cvr_reset(cvr_table *t)` |
| `cvr_resolve` | function | `src/css_vars.c:317` | `int cvr_resolve(const char *val, char *out, size_t outcap, const cvr_scope *sc)` |
| `cvr_set` | function | `src/css_vars.c:67` | `int cvr_set(cvr_table *t, const char *name, size_t nlen, const char *value, size_t vlen)` |
| `dup_n` | function | `src/css_vars.c:21` | `static char *dup_n(const char *s, size_t n)` |
| `env_value` | function | `src/css_vars.c:204` | `static const char *env_value(const char *name, size_t n)` |
| `find_slot` | function | `src/css_vars.c:32` | `static size_t find_slot(const cvr_table *t, const char *name, size_t nlen)` |
| `grow` | function | `src/css_vars.c:45` | `static int grow(cvr_table *t)` |
| `is_ws` | function | `src/css_vars.c:120` | `static int is_ws(char c)` |
| `keep_apart` | function | `src/css_vars.c:216` | `static int keep_apart(char *out, size_t outcap, size_t *o, size_t at)` |
| `name_hash` | function | `src/css_vars.c:12` | `static size_t name_hash(const char *s, size_t n)` |
| `resolve_rec` | function | `src/css_vars.c:225` | `static int resolve_rec(const char *val, size_t vlen, char *out, size_t outcap,                   ...` |
| `scope_get` | function | `src/css_vars.c:179` | `static const char *scope_get(const cvr_scope *sc, const char *name, size_t nlen)` |
| `wide_keyword` | function | `src/css_vars.c:168` | `static int wide_keyword(const char *v)` |
| `without_important` | function | `src/css_vars.c:124` | `static size_t without_important(const char *val, size_t n)` |
| `IMG_LEN` | macro | `src/data_refs.c:10` | `#define IMG_LEN` |
| `argument` | function | `src/data_refs.c:93` | `static int argument(const char *s, size_t a, size_t e, char *buf, size_t *n, size_t *end)` |
| `dr_add` | function | `src/data_refs.c:34` | `const char *dr_add(dr_table *t, const char *url, size_t len)` |
| `dr_clear` | function | `src/data_refs.c:62` | `void dr_clear(dr_table *t)` |
| `dr_expand` | function | `src/data_refs.c:181` | `int dr_expand(const dr_table *t, const char *text, char *out, size_t cap)` |
| `dr_find` | function | `src/data_refs.c:28` | `const char *dr_find(const dr_table *t, const char *ref)` |
| `dr_is_ref` | function | `src/data_refs.c:26` | `int dr_is_ref(const char *s)` |
| `dr_lift` | function | `src/data_refs.c:147` | `char *dr_lift(dr_table *t, const char *css, size_t len, size_t *outlen)` |
| `escape` | function | `src/data_refs.c:76` | `static size_t escape(const char *s, size_t i, size_t e, char *out, size_t *n)` |
| `fnv` | function | `src/data_refs.c:21` | `static uint64_t fnv(const char *s, size_t n, uint64_t h)` |
| `hex` | function | `src/data_refs.c:69` | `static int hex(char c)` |
| `ident_ch` | function | `src/data_refs.c:114` | `static int ident_ch(char c)` |
| `is_image_url` | function | `src/data_refs.c:15` | `static int is_image_url(const char *s, size_t n)` |
| `is_ws` | function | `src/data_refs.c:12` | `static int is_ws(char c)` |
| `lower` | function | `src/data_refs.c:13` | `static int lower(char c)` |
| `may_hold` | function | `src/data_refs.c:141` | `static int may_hold(const char *s, size_t n)` |
| `skip_token` | function | `src/data_refs.c:120` | `static size_t skip_token(const char *s, size_t i, size_t e)` |
| `url_open` | function | `src/data_refs.c:134` | `static size_t url_open(const char *s, size_t i, size_t e)` |
| `ascii_ws` | function | `src/data_url.c:124` | `static int ascii_ws(char c)` |
| `b64_val` | function | `src/data_url.c:70` | `static int b64_val(unsigned char c)` |
| `ci_starts_with` | function | `src/data_url.c:20` | `static int ci_starts_with(const char *s, const char *prefix)` |
| `du_base64_decode` | function | `src/data_url.c:79` | `du_status du_base64_decode(const char *b64, size_t b64_len, uint8_t **out, size_t *out_len)` |
| `du_base64_payload` | function | `src/data_url.c:32` | `du_status du_base64_payload(const char *url, const char **payload, size_t *payload_len)` |
| `du_decode` | function | `src/data_url.c:140` | `du_status du_decode(const char *url, char *mime, size_t mime_cap, uint8_t **out, size_t *out_len)` |
| `du_is_data_url` | function | `src/data_url.c:28` | `int du_is_data_url(const char *url)` |
| `du_shape_ok` | function | `src/data_url.c:59` | `du_status du_shape_ok(const char *url)` |
| `ends_ci` | function | `src/data_url.c:129` | `static int ends_ci(const char *s, size_t n, const char *suf)` |
| `hexval` | function | `src/data_url.c:117` | `static int hexval(char c)` |
| `lower` | function | `src/data_url.c:16` | `static int lower(char c)` |
| `_POSIX_C_SOURCE` | macro | `src/disk_store.c:11` | `#define _POSIX_C_SOURCE` |
| `ds_free` | function | `src/disk_store.c:136` | `void ds_free(uint8_t *buf, size_t len)` |
| `ds_read` | function | `src/disk_store.c:103` | `ds_status ds_read(const char *path, const uint8_t key[LS_KEY_LEN],                   uint8_t **ou...` |
| `ds_write` | function | `src/disk_store.c:66` | `ds_status ds_write(const char *path, const uint8_t key[LS_KEY_LEN], ls_aead aead,                ...` |
| `fsync_dir` | function | `src/disk_store.c:32` | `static void fsync_dir(const char *path)` |
| `map_ls` | function | `src/disk_store.c:50` | `static ds_status map_ls(ls_status s)` |
| `DNR_HOST_MAX` | macro | `src/dnr.c:14` | `#define DNR_HOST_MAX` |
| `DNR_MAX_EXTS` | macro | `src/dnr.c:12` | `#define DNR_MAX_EXTS` |
| `DNR_MAX_HEADER_RULES` | macro | `src/dnr.c:537` | `#define DNR_MAX_HEADER_RULES` |
| `DNR_MAX_REGEX_RULES` | macro | `src/dnr.c:13` | `#define DNR_MAX_REGEX_RULES` |
| `DNR_RULES_FILE` | macro | `src/dnr.c:15` | `#define DNR_RULES_FILE` |
| `act_rank` | function | `src/dnr.c:20` | `static int act_rank(int a)` |
| `arena_put` | function | `src/dnr.c:97` | `static size_t arena_put(dnr_engine *e, const char *s, size_t len, int lower)` |
| `ascii_printable` | function | `src/dnr.c:132` | `static int ascii_printable(const char *s, size_t n)` |
| `best` | struct | `src/dnr.c:585` | `` |
| `best_token` | function | `src/dnr.c:405` | `static int best_token(const rule *r, const char *body, size_t *ts, size_t *tl)` |
| `collect` | function | `src/dnr.c:624` | `static void collect(const dnr_engine *e, const ctx *c, best *pe, int oaa, int slow)` |
| `consider` | function | `src/dnr.c:587` | `static void consider(best *b, const rule *r)` |
| `ctx` | struct | `src/dnr.c:541` | `` |
| `ctx_init` | function | `src/dnr.c:656` | `static int ctx_init(ctx *c, const char *url, const char *init, dnr_type type, const char *method)` |
| `decide` | function | `src/dnr.c:672` | `static dnr_result decide(const dnr_engine *e, const dnr_request *req, int slow)` |
| `dlist` | struct | `src/dnr.c:26` | `` |
| `dnr_add_rules` | function | `src/dnr.c:347` | `long dnr_add_rules(dnr_engine *e, int ext, const char *json, size_t len)` |
| `dnr_decide` | function | `src/dnr.c:724` | `dnr_result dnr_decide(const dnr_engine *e, const dnr_request *req)` |
| `dnr_decide_slow` | function | `src/dnr.c:726` | `dnr_result dnr_decide_slow(const dnr_engine *e, const dnr_request *req)` |
| `dnr_engine` | struct | `src/dnr.c:45` | `` |
| `dnr_finish` | function | `src/dnr.c:421` | `int dnr_finish(dnr_engine *e)` |
| `dnr_free` | function | `src/dnr.c:116` | `void dnr_free(dnr_engine *e)` |
| `dnr_header_ops` | function | `src/dnr.c:788` | `size_t dnr_header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, v...` |
| `dnr_header_ops_slow` | function | `src/dnr.c:793` | `size_t dnr_header_ops_slow(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ...` |
| `dnr_new` | function | `src/dnr.c:110` | `dnr_engine *dnr_new(void)` |
| `dnr_redirect_paths` | function | `src/dnr.c:728` | `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap)` |
| `dnr_rule_count` | function | `src/dnr.c:112` | `size_t dnr_rule_count(const dnr_engine *e)` |
| `dnr_type_from_name` | function | `src/dnr.c:67` | `int dnr_type_from_name(const char *name)` |
| `dnr_url_filter_match` | function | `src/dnr.c:521` | `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url)` |
| `eval_rule` | function | `src/dnr.c:598` | `static void eval_rule(const dnr_engine *e, uint32_t i, const ctx *c, best *per_ext, int only_allo...` |
| `filter_match` | function | `src/dnr.c:507` | `static int filter_match(const char *body, int left, int domain, int right, int cs, const char *u)` |
| `fnv` | function | `src/dnr.c:373` | `static uint64_t fnv(const char *s, size_t n)` |
| `fold` | function | `src/dnr.c:464` | `static unsigned char fold(unsigned char c, int cs)` |
| `glob_at` | function | `src/dnr.c:468` | `static int glob_at(const char *body, size_t m, const char *u, size_t s0, size_t n, int lead, int ...` |
| `grow` | function | `src/dnr.c:84` | `static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max)` |
| `h` | type_alias | `src/dnr.c:40` | `typedef struct hkey { uint64_t h;` |
| `header_ops` | function | `src/dnr.c:749` | `static size_t header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok...` |
| `hindex` | struct | `src/dnr.c:43` | `` |
| `hindex_free` | function | `src/dnr.c:114` | `static void hindex_free(hindex *x)` |
| `hkey` | struct | `src/dnr.c:41` | `` |
| `hkey_cmp` | function | `src/dnr.c:389` | `static int hkey_cmp(const void *a, const void *b)` |
| `hlower` | function | `src/dnr.c:395` | `static size_t hlower(const hindex *x, uint64_t h)` |
| `host_of` | function | `src/dnr.c:648` | `static int host_of(const char *url, char *out)` |
| `host_range` | function | `src/dnr.c:487` | `static int host_range(const char *u, size_t n, size_t *hs, size_t *he)` |
| `host_suffixes` | function | `src/dnr.c:615` | `static void host_suffixes(const dnr_engine *e, const hindex *x, const char *host, const ctx *c, b...` |
| `hput` | function | `src/dnr.c:381` | `static int hput(hindex *x, uint64_t h, uint32_t rule_i)` |
| `int_field` | function | `src/dnr.c:218` | `static int int_field(const jsl_doc *d, int obj, const char *key, int dflt, int *out)` |
| `is_sep` | function | `src/dnr.c:459` | `static int is_sep(unsigned char c)` |
| `is_tok` | function | `src/dnr.c:379` | `static int is_tok(char c)` |
| `list_has` | function | `src/dnr.c:551` | `static int list_has(const dnr_engine *e, const dlist *l, const char *host)` |
| `lookup` | function | `src/dnr.c:611` | `static void lookup(const dnr_engine *e, const hindex *x, uint64_t h, const ctx *c, best *pe, int ...` |
| `method_bit` | function | `src/dnr.c:73` | `static unsigned method_bit(const char *m)` |
| `mod_cmp` | function | `src/dnr.c:742` | `static int mod_cmp(const void *a, const void *b)` |
| `modhits` | struct | `src/dnr.c:539` | `` |
| `n` | type_alias | `src/dnr.c:25` | `typedef struct dlist { size_t off, n;` |
| `n` | type_alias | `src/dnr.c:538` | `typedef struct modhits { size_t n;` |
| `parse_domains` | function | `src/dnr.c:140` | `static int parse_domains(dnr_engine *e, const jsl_doc *d, int obj, const char *key, dlist *out, i...` |
| `parse_header_ops` | function | `src/dnr.c:230` | `static int parse_header_ops(dnr_engine *e, const jsl_doc *d, int action, const char *key, ho_side...` |
| `parse_methods` | function | `src/dnr.c:199` | `static int parse_methods(const jsl_doc *d, int obj, const char *key, uint32_t *mask)` |
| `parse_rule` | function | `src/dnr.c:252` | `static int parse_rule(dnr_engine *e, int ext, const jsl_doc *d, int obj, rule *r)` |
| `parse_types` | function | `src/dnr.c:179` | `static int parse_types(const jsl_doc *d, int obj, const char *key, uint32_t *mask, int *present)` |
| `priority` | type_alias | `src/dnr.c:27` | `typedef struct rule { int id, ext, priority;` |
| `rank` | type_alias | `src/dnr.c:584` | `typedef struct best { int set, prio, rank;` |
| `rule` | struct | `src/dnr.c:28` | `` |
| `rule_matches` | function | `src/dnr.c:568` | `static int rule_matches(const dnr_engine *e, const rule *r, const ctx *c)` |
| `str_cmp` | function | `src/dnr.c:137` | `static int str_cmp(const void *a, const void *b)` |
| `KV` | macro | `src/dnr_redirect.c:9` | `#define KV` |
| `MAX_ADDS` | macro | `src/dnr_redirect.c:200` | `#define MAX_ADDS` |
| `REC_END` | macro | `src/dnr_redirect.c:8` | `#define REC_END` |
| `alnum` | function | `src/dnr_redirect.c:28` | `static int alnum(unsigned char c)` |
| `apply_regex` | function | `src/dnr_redirect.c:307` | `static int apply_regex(const char *plan, const drx *re, const char *url, obuf *o)` |
| `apply_transform` | function | `src/dnr_redirect.c:252` | `static int apply_transform(const char *plan, const char *url, obuf *o)` |
| `drd_apply` | function | `src/dnr_redirect.c:324` | `int drd_apply(drd_kind kind, const char *plan, const drx *re, const char *url, char *out, size_t ...` |
| `drd_parse` | function | `src/dnr_redirect.c:139` | `int drd_parse(const jsl_doc *d, int node, const drx *re, drd_kind *kind, char *plan, size_t cap)` |
| `host_ok` | function | `src/dnr_redirect.c:68` | `static int host_ok(const char *s, size_t n)` |
| `next_rec` | function | `src/dnr_redirect.c:183` | `static char next_rec(const char **p, piece *v)` |
| `obuf` | struct | `src/dnr_redirect.c:11` | `` |
| `param_key` | function | `src/dnr_redirect.c:195` | `static piece param_key(piece v)` |
| `parse_query_transform` | function | `src/dnr_redirect.c:85` | `static int parse_query_transform(const jsl_doc *d, int q, obuf *o)` |
| `parse_transform` | function | `src/dnr_redirect.c:111` | `static int parse_transform(const jsl_doc *d, int t, obuf *o)` |
| `piece` | struct | `src/dnr_redirect.c:178` | `` |
| `port_ok` | function | `src/dnr_redirect.c:75` | `static int port_ok(const char *s, size_t n)` |
| `put` | function | `src/dnr_redirect.c:13` | `static void put(obuf *o, const char *s, size_t n)` |
| `put_param` | function | `src/dnr_redirect.c:31` | `static void put_param(obuf *o, const char *s, size_t n)` |
| `put_pct` | function | `src/dnr_redirect.c:22` | `static void put_pct(obuf *o, unsigned char c)` |
| `put_piece` | function | `src/dnr_redirect.c:41` | `static void put_piece(obuf *o, const char *s, size_t n, const char *ends)` |
| `putch` | function | `src/dnr_redirect.c:20` | `static void putch(obuf *o, char c)` |
| `same` | function | `src/dnr_redirect.c:193` | `static int same(piece a, piece b)` |
| `span` | function | `src/dnr_redirect.c:180` | `static piece span(const char *a, const char *b)` |
| `str_member` | function | `src/dnr_redirect.c:61` | `static int str_member(const jsl_doc *d, int obj, const char *key, const char **s, size_t *n)` |
| `transform_query` | function | `src/dnr_redirect.c:203` | `static void transform_query(const char *plan, piece q, obuf *o)` |
| `usable` | function | `src/dnr_redirect.c:50` | `static int usable(const char *u)` |
| `DRX_LITS` | macro | `src/dnr_regex.c:19` | `#define DRX_LITS` |
| `DRX_MAX_JOBS` | macro | `src/dnr_regex.c:561` | `#define DRX_MAX_JOBS` |
| `DRX_MAX_VISITS` | macro | `src/dnr_regex.c:560` | `#define DRX_MAX_VISITS` |
| `DRX_STACK_PROG` | macro | `src/dnr_regex.c:517` | `#define DRX_STACK_PROG` |
| `REP_INF` | macro | `src/dnr_regex.c:18` | `#define REP_INF` |
| `add` | function | `src/dnr_regex.c:481` | `static int add(vm *v, int *l, size_t *ln, int pc, size_t pos, uint32_t g)` |
| `arg` | type_alias | `src/dnr_regex.c:26` | `typedef struct instr { uint8_t op, arg;` |
| `assert_holds` | function | `src/dnr_regex.c:460` | `static int assert_holds(int k, const unsigned char *t, size_t len, size_t pos)` |
| `bits` | type_alias | `src/dnr_regex.c:28` | `typedef struct cls { uint8_t bits[32];` |
| `bt` | struct | `src/dnr_regex.c:633` | `` |
| `bt_cont` | function | `src/dnr_regex.c:671` | `static int bt_cont(bt *b, size_t pos, const kont *k)` |
| `bt_node` | function | `src/dnr_regex.c:637` | `static int bt_node(bt *b, int ni, size_t pos, const kont *k)` |
| `bt_rep` | function | `src/dnr_regex.c:662` | `static int bt_rep(bt *b, const node *x, int ni, int count, size_t pos, const kont *next)` |
| `byte_escape` | function | `src/dnr_regex.c:98` | `static int byte_escape(parser *ps)` |
| `cls` | struct | `src/dnr_regex.c:29` | `` |
| `compile` | function | `src/dnr_regex.c:420` | `static drx_status compile(const char *pat, size_t len, int case_sensitive, int save, drx **out)` |
| `count` | type_alias | `src/dnr_regex.c:631` | `typedef struct kont { int node, count;` |
| `drx` | struct | `src/dnr_regex.c:31` | `` |
| `drx_compile` | function | `src/dnr_regex.c:448` | `drx_status drx_compile(const char *pat, size_t len, int case_sensitive, drx **out)` |
| `drx_compile_groups` | function | `src/dnr_regex.c:452` | `drx_status drx_compile_groups(const char *pat, size_t len, int case_sensitive, drx **out)` |
| `drx_free` | function | `src/dnr_regex.c:412` | `void drx_free(drx *r)` |
| `drx_groups` | function | `src/dnr_regex.c:456` | `int drx_groups(const drx *r)` |
| `drx_match` | function | `src/dnr_regex.c:614` | `int drx_match(const drx *r, const char *text, size_t len, size_t cap[DRX_CAPS])` |
| `drx_search` | function | `src/dnr_regex.c:519` | `int drx_search(const drx *r, const char *text, size_t len)` |
| `drx_search_slow` | function | `src/dnr_regex.c:681` | `int drx_search_slow(const drx *r, const char *text, size_t len, size_t *at)` |
| `emit` | function | `src/dnr_regex.c:353` | `static int emit(drx *r, uint8_t op, uint8_t arg, int x, int y)` |
| `find_literal` | function | `src/dnr_regex.c:331` | `static void find_literal(drx *r)` |
| `fold_class` | function | `src/dnr_regex.c:122` | `static void fold_class(cls *c)` |
| `gen` | function | `src/dnr_regex.c:359` | `static int gen(drx *r, int ni)` |
| `greedy` | type_alias | `src/dnr_regex.c:20` | `typedef struct node { uint8_t type, c, greedy;` |
| `has_bit` | function | `src/dnr_regex.c:75` | `static int has_bit(const cls *c, int b)` |
| `has_literal` | function | `src/dnr_regex.c:511` | `static int has_literal(const drx *r, const unsigned char *t, size_t len)` |
| `has_run` | function | `src/dnr_regex.c:502` | `static int has_run(const drx *r, const char *lit, size_t ln, const unsigned char *t, size_t len)` |
| `hexv` | function | `src/dnr_regex.c:91` | `static int hexv(char c)` |
| `instr` | struct | `src/dnr_regex.c:27` | `` |
| `is_word` | function | `src/dnr_regex.c:53` | `static int is_word(int c)` |
| `job` | struct | `src/dnr_regex.c:563` | `` |
| `kont` | struct | `src/dnr_regex.c:632` | `` |
| `leaf_assert` | function | `src/dnr_regex.c:181` | `static int leaf_assert(parser *ps, int k)` |
| `leaf_byte` | function | `src/dnr_regex.c:175` | `static int leaf_byte(parser *ps, int b)` |
| `leaf_class` | function | `src/dnr_regex.c:165` | `static int leaf_class(parser *ps, char e)` |
| `lower` | function | `src/dnr_regex.c:52` | `static int lower(int c)` |
| `new_class` | function | `src/dnr_regex.c:67` | `static int new_class(parser *ps)` |
| `new_node` | function | `src/dnr_regex.c:57` | `static int new_node(parser *ps, uint8_t type)` |
| `node` | struct | `src/dnr_regex.c:21` | `` |
| `pair` | function | `src/dnr_regex.c:187` | `static int pair(parser *ps, uint8_t type, int a, int b)` |
| `parse_alt` | function | `src/dnr_regex.c:311` | `static int parse_alt(parser *ps, unsigned depth)` |
| `parse_atom` | function | `src/dnr_regex.c:195` | `static int parse_atom(parser *ps, unsigned depth)` |
| `parse_cat` | function | `src/dnr_regex.c:300` | `static int parse_cat(parser *ps, unsigned depth)` |
| `parse_class` | function | `src/dnr_regex.c:127` | `static int parse_class(parser *ps)` |
| `parse_count` | function | `src/dnr_regex.c:247` | `static int parse_count(parser *ps, unsigned *mn, unsigned *mx)` |
| `parse_rep` | function | `src/dnr_regex.c:269` | `static int parse_rep(parser *ps, unsigned depth)` |
| `parser` | struct | `src/dnr_regex.c:45` | `` |
| `pc` | type_alias | `src/dnr_regex.c:562` | `typedef struct job { int pc;` |
| `perl_class` | function | `src/dnr_regex.c:78` | `static int perl_class(cls *c, char e)` |
| `push` | function | `src/dnr_regex.c:567` | `static int push(walk *w, int pc, size_t pos)` |
| `set_bit` | function | `src/dnr_regex.c:74` | `static void set_bit(cls *c, int b)` |
| `top_items` | function | `src/dnr_regex.c:324` | `static void top_items(const drx *r, int ni, int *out, size_t *n, size_t cap)` |
| `vm` | struct | `src/dnr_regex.c:471` | `` |
| `walk` | struct | `src/dnr_regex.c:565` | `` |
| `walk_from` | function | `src/dnr_regex.c:580` | `static int walk_from(const drx *r, const unsigned char *t, size_t len, size_t start, unsigned cha...` |
| `DT_MAX_CP` | macro | `src/doc_title.c:9` | `#define DT_MAX_CP` |
| `DT_REF_DIGITS` | macro | `src/doc_title.c:10` | `#define DT_REF_DIGITS` |
| `DT_REPLACEMENT` | macro | `src/doc_title.c:8` | `#define DT_REPLACEMENT` |
| `at_end_tag` | function | `src/doc_title.c:116` | `static int at_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)` |
| `char_ref` | function | `src/doc_title.c:83` | `static size_t char_ref(const unsigned char *s, size_t n, uint32_t *cp)` |
| `dt_scan` | function | `src/doc_title.c:131` | `int dt_scan(const char *html, size_t len, char *out, size_t cap)` |
| `dt_writer` | struct | `src/doc_title.c:12` | `` |
| `find_end_tag` | function | `src/doc_title.c:125` | `static size_t find_end_tag(const unsigned char *s, size_t i, size_t n, const char *name)` |
| `is_ascii_space` | function | `src/doc_title.c:19` | `static int is_ascii_space(unsigned c)` |
| `is_bidi_control` | function | `src/doc_title.c:23` | `static int is_bidi_control(uint32_t cp)` |
| `lower` | function | `src/doc_title.c:28` | `static unsigned lower(unsigned c)` |
| `utf8_next` | function | `src/doc_title.c:62` | `static size_t utf8_next(const unsigned char *s, size_t n, uint32_t *cp)` |
| `DOM_QS_INLINE_SELECTORS` | macro | `src/dom.c:488` | `#define DOM_QS_INLINE_SELECTORS` |
| `DOM_QS_MAX_SELECTORS` | macro | `src/dom.c:489` | `#define DOM_QS_MAX_SELECTORS` |
| `IH_BLOCK_SIZE` | macro | `src/dom.c:1087` | `#define IH_BLOCK_SIZE` |
| `_POSIX_C_SOURCE` | macro | `src/dom.c:11` | `#define _POSIX_C_SOURCE` |
| `char_kind` | function | `src/dom.c:1262` | `static int char_kind(const lxb_dom_node_t *n)` |
| `connected_by_id` | function | `src/dom.c:420` | `static dom_node_id connected_by_id(const dom_index *idx, const char *id, int tree_only)` |
| `copy_ids` | function | `src/dom.c:444` | `static size_t copy_ids(const sm_entry *e, dom_node_id *out, size_t cap)` |
| `count` | function | `src/dom.c:553` | `* count (may exceed cap), and returns DOM_NODE_NONE. */ /* node_next, without entering a shadow r...` |
| `dom_append_child` | function | `src/dom.c:974` | `dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child)` |
| `dom_attribute_names` | function | `src/dom.c:774` | `size_t dom_attribute_names(const dom_index *idx, dom_node_id node,                            con...` |
| `dom_build` | function | `src/dom.c:296` | `dom_status dom_build(const hp_document *doc, dom_index **out)` |
| `dom_child_node` | function | `src/dom.c:1285` | `dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last)` |
| `dom_clone_node` | function | `src/dom.c:1208` | `dom_status dom_clone_node(dom_index *idx, dom_node_id node, int deep, dom_node_id *out_id)` |
| `dom_closest` | function | `src/dom.c:686` | `dom_node_id dom_closest(const dom_index *idx, dom_node_id node,                         const cha...` |
| `dom_create_char_node` | function | `src/dom.c:1340` | `dom_status dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len,          ...` |
| `dom_create_element` | function | `src/dom.c:954` | `dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id)` |
| `dom_document_position` | function | `src/dom.c:700` | `size_t dom_document_position(const dom_index *idx, dom_node_id node)` |
| `dom_document_title` | function | `src/dom.c:873` | `const char *dom_document_title(const dom_index *idx, size_t *len)` |
| `dom_first_child` | function | `src/dom.c:725` | `dom_node_id dom_first_child(const dom_index *idx, dom_node_id node)` |
| `dom_free` | function | `src/dom.c:338` | `void dom_free(dom_index *idx)` |
| `dom_get_attribute` | function | `src/dom.c:752` | `const char *dom_get_attribute(const dom_index *idx, dom_node_id node,                            ...` |
| `dom_get_by_class` | function | `src/dom.c:478` | `size_t dom_get_by_class(const dom_index *idx, const char *cls,                         dom_node_i...` |
| `dom_get_by_tag` | function | `src/dom.c:469` | `size_t dom_get_by_tag(const dom_index *idx, const char *tag,                       dom_node_id *o...` |
| `dom_get_connected_by_id` | function | `src/dom.c:412` | `dom_node_id dom_get_connected_by_id(const dom_index *idx, const char *id)` |
| `dom_get_element_by_id` | function | `src/dom.c:400` | `dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id)` |
| `dom_get_inner_html` | function | `src/dom.c:1156` | `dom_status dom_get_inner_html(const dom_index *idx, dom_node_id node,                            ...` |
| `dom_get_tree_by_id` | function | `src/dom.c:416` | `dom_node_id dom_get_tree_by_id(const dom_index *idx, const char *id)` |
| `dom_handle_of_native` | function | `src/dom.c:1354` | `dom_node_id dom_handle_of_native(dom_index *idx, const void *native)` |
| `dom_in_shadow_tree` | function | `src/dom.c:657` | `int dom_in_shadow_tree(const dom_index *idx, dom_node_id node)` |
| `dom_index` | struct | `src/dom.c:221` | `` |
| `dom_insert_before` | function | `src/dom.c:1190` | `dom_status dom_insert_before(dom_index *idx, dom_node_id parent, dom_node_id child,              ...` |
| `dom_is_connected` | function | `src/dom.c:406` | `int dom_is_connected(const dom_index *idx, dom_node_id node)` |
| `dom_live_by_tag` | function | `src/dom.c:451` | `size_t dom_live_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap)` |
| `dom_matches` | function | `src/dom.c:675` | `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector)` |
| `dom_move_children` | function | `src/dom.c:1228` | `dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent,                ...` |
| `dom_mutation_count` | function | `src/dom.c:350` | `uint64_t dom_mutation_count(const dom_index *idx)` |
| `dom_native_node` | function | `src/dom.c:1360` | `const void *dom_native_node(const dom_index *idx, dom_node_id node)` |
| `dom_next_sibling` | function | `src/dom.c:733` | `dom_node_id dom_next_sibling(const dom_index *idx, dom_node_id node)` |
| `dom_node_at` | function | `src/dom.c:710` | `dom_node_id dom_node_at(const dom_index *idx, size_t position)` |
| `dom_node_count` | function | `src/dom.c:386` | `size_t dom_node_count(const dom_index *idx)` |
| `dom_node_kind` | function | `src/dom.c:1281` | `int dom_node_kind(const dom_index *idx, dom_node_id node)` |
| `dom_note_repaint` | function | `src/dom.c:369` | `void dom_note_repaint(dom_index *idx)` |
| `dom_parent` | function | `src/dom.c:715` | `dom_node_id dom_parent(const dom_index *idx, dom_node_id node)` |
| `dom_precedes` | function | `src/dom.c:705` | `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b)` |
| `dom_query_selector` | function | `src/dom.c:627` | `dom_node_id dom_query_selector(const dom_index *idx, dom_node_id root,                           ...` |
| `dom_query_selector_all` | function | `src/dom.c:664` | `size_t dom_query_selector_all(const dom_index *idx, dom_node_id root,                            ...` |
| `dom_remove_attribute` | function | `src/dom.c:1028` | `dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name)` |
| `dom_remove_child` | function | `src/dom.c:989` | `dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child)` |
| `dom_set_attribute` | function | `src/dom.c:998` | `dom_status dom_set_attribute(dom_index *idx, dom_node_id node,                              const...` |
| `dom_set_custom_defined` | function | `src/dom.c:1382` | `dom_status dom_set_custom_defined(dom_index *idx, dom_node_id node)` |
| `dom_set_document_title` | function | `src/dom.c:924` | `dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len)` |
| `dom_set_focus` | function | `src/dom.c:354` | `void dom_set_focus(dom_index *idx, dom_node_id node, int visible)` |
| `dom_set_inner_html` | function | `src/dom.c:1048` | `dom_status dom_set_inner_html(dom_index *idx, dom_node_id node,                               con...` |
| `dom_set_shadow_top` | function | `src/dom.c:363` | `void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on)` |
| `dom_set_sheet_off` | function | `src/dom.c:373` | `void dom_set_sheet_off(dom_index *idx, dom_node_id node, int off)` |
| `dom_set_text_content` | function | `src/dom.c:886` | `dom_status dom_set_text_content(dom_index *idx, dom_node_id node,                                ...` |
| `dom_sheet_off` | function | `src/dom.c:382` | `int dom_sheet_off(const dom_index *idx, dom_node_id node)` |
| `dom_sibling_node` | function | `src/dom.c:1292` | `dom_node_id dom_sibling_node(dom_index *idx, dom_node_id node, int prev)` |
| `dom_tag_name` | function | `src/dom.c:741` | `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len)` |
| `dom_take_template_content` | function | `src/dom.c:1364` | `dom_status dom_take_template_content(dom_index *idx, dom_node_id tmpl, dom_node_id holder)` |
| `dom_text_content` | function | `src/dom.c:847` | `const char *dom_text_content(dom_index *idx, dom_node_id node, size_t *len)` |
| `dom_tree_child_count` | function | `src/dom.c:1320` | `uint32_t dom_tree_child_count(dom_index *idx, dom_node_id node, int elements)` |
| `dom_tree_child_node` | function | `src/dom.c:1314` | `dom_node_id dom_tree_child_node(dom_index *idx, dom_node_id node, int last, int elements)` |
| `dom_tree_query_selector` | function | `src/dom.c:637` | `dom_node_id dom_tree_query_selector(const dom_index *idx, dom_node_id root, const char *selector)` |
| `dom_tree_query_selector_all` | function | `src/dom.c:646` | `size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root,                       ...` |
| `dom_tree_sibling_node` | function | `src/dom.c:1327` | `dom_node_id dom_tree_sibling_node(dom_index *idx, dom_node_id node, int prev, int elements)` |
| `dom_tree_text_content` | function | `src/dom.c:834` | `const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len)` |
| `handle_of` | function | `src/dom.c:1273` | `static dom_node_id handle_of(dom_index *idx, lxb_dom_node_t *n)` |
| `id_of` | function | `src/dom.c:492` | `static dom_node_id id_of(const dom_index *idx, const lxb_dom_node_t *node)` |
| `idx_push` | function | `src/dom.c:936` | `static dom_status idx_push(dom_index *idx, lxb_dom_node_t *node, dom_node_id *out_id)` |
| `ih_acc` | struct | `src/dom.c:1094` | `` |
| `ih_append` | function | `src/dom.c:1102` | `static lxb_status_t ih_append(const lxb_char_t *data, size_t len, void *ctx)` |
| `ih_block` | struct | `src/dom.c:1089` | `` |
| `ih_free` | function | `src/dom.c:1129` | `static void ih_free(ih_acc *a)` |
| `index_element` | function | `src/dom.c:259` | `static int index_element(dom_index *idx, lxb_dom_element_t *el, dom_node_id id)` |
| `index_subtree` | function | `src/dom.c:1038` | `static dom_status index_subtree(dom_index *idx, lxb_dom_node_t *sub)` |
| `node_in_document` | function | `src/dom.c:394` | `static int node_in_document(const lxb_dom_node_t *node)` |
| `node_matches_any` | function | `src/dom.c:544` | `static int node_matches_any(const lxb_dom_node_t *cn, const css_sel *sels, size_t nsel,          ...` |
| `node_next` | function | `src/dom.c:237` | `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` |
| `parse_selector_list` | function | `src/dom.c:502` | `static size_t parse_selector_list(const char *sel, css_sel *out, size_t cap)` |
| `pm_entry` | struct | `src/dom.c:155` | `` |
| `pm_free` | function | `src/dom.c:212` | `static void pm_free(ptrmap *m)` |
| `pm_get` | function | `src/dom.c:201` | `static int pm_get(const ptrmap *m, const void *key, dom_node_id *out)` |
| `pm_grow` | function | `src/dom.c:167` | `static int pm_grow(ptrmap *m)` |
| `pm_put` | function | `src/dom.c:184` | `static int pm_put(ptrmap *m, const void *key, dom_node_id id)` |
| `ptr_hash` | function | `src/dom.c:46` | `static size_t ptr_hash(const void *p)` |
| `ptrmap` | struct | `src/dom.c:161` | `` |
| `qs_list` | struct | `src/dom.c:604` | `` |
| `qs_list_done` | function | `src/dom.c:623` | `static void qs_list_done(qs_list *q)` |
| `qs_list_parse` | function | `src/dom.c:610` | `static void qs_list_parse(qs_list *q, const char *selector)` |
| `qs_walk` | function | `src/dom.c:573` | `static dom_node_id qs_walk(const dom_index *idx, dom_node_id root,                            con...` |
| `same_tree` | function | `src/dom.c:1302` | `static int same_tree(const lxb_dom_node_t *a, const lxb_dom_node_t *b)` |
| `sm_entry` | struct | `src/dom.c:56` | `` |
| `sm_entry_append` | function | `src/dom.c:71` | `static int sm_entry_append(sm_entry *e, dom_node_id id)` |
| `sm_find` | function | `src/dom.c:128` | `static const sm_entry *sm_find(const strmap *m, const char *key, size_t klen)` |
| `sm_free` | function | `src/dom.c:140` | `static void sm_free(strmap *m)` |
| `sm_grow` | function | `src/dom.c:83` | `static int sm_grow(strmap *m)` |
| `sm_put` | function | `src/dom.c:100` | `static int sm_put(strmap *m, const char *key, size_t klen, dom_node_id id)` |
| `strmap` | struct | `src/dom.c:65` | `` |
| `to_lower_buf` | function | `src/dom.c:34` | `static int to_lower_buf(const char *s, size_t n, char *out, size_t outcap)` |
| `top_slot` | struct | `src/dom.c:796` | `` |
| `tops_restore` | function | `src/dom.c:826` | `static void tops_restore(top_slot *t, size_t count)` |
| `tops_take` | function | `src/dom.c:798` | `static int tops_take(lxb_dom_node_t *root, top_slot **out, size_t *count)` |
| `tree_step` | function | `src/dom.c:1307` | `static lxb_dom_node_t *tree_step(lxb_dom_node_t *c, int back, int elements)` |
| `valid` | function | `src/dom.c:247` | `static int valid(const dom_index *idx, dom_node_id n)` |
| `dd_align_name` | function | `src/dom_debug.c:108` | `static const char *dd_align_name(int a)` |
| `dd_block_line` | function | `src/dom_debug.c:323` | `static void dd_block_line(dd_cursor *c, size_t i, const rd_block *b)` |
| `dd_border_style_name` | function | `src/dom_debug.c:228` | `static const char *dd_border_style_name(int s)` |
| `dd_box_line` | function | `src/dom_debug.c:261` | `static void dd_box_line(dd_cursor *c, size_t id, const pv_box_def *b)` |
| `dd_color` | function | `src/dom_debug.c:83` | `static void dd_color(dd_cursor *c, int rgb)` |
| `dd_cursor` | struct | `src/dom_debug.c:24` | `` |
| `dd_cursor_name` | function | `src/dom_debug.c:166` | `static const char *dd_cursor_name(int c)` |
| `dd_display_name` | function | `src/dom_debug.c:88` | `static const char *dd_display_name(int d)` |
| `dd_emit` | function | `src/dom_debug.c:36` | `static void dd_emit(dd_cursor *c, const char *s, size_t len)` |
| `dd_format` | function | `src/dom_debug.c:402` | `size_t dd_format(const rd_doc *doc, char *out, size_t cap)` |
| `dd_format_css` | function | `src/dom_debug.c:434` | `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap)` |
| `dd_image_rendering_name` | function | `src/dom_debug.c:219` | `static const char *dd_image_rendering_name(int r)` |

Next: [SYMBOLS_p17.md](SYMBOLS_p17.md)
