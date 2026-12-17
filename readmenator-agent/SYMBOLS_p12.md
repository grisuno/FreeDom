# Symbols (page 12 of 26)
Previous: [SYMBOLS_p11.md](SYMBOLS_p11.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `cl_unit_eq` | function | `src/css_length.c:30` | `static int cl_unit_eq(const char *unit, size_t len, const char *lit)` |
| `cl_unit_is_font_relative` | function | `src/css_length.c:174` | `int cl_unit_is_font_relative(const char *unit, size_t unit_len)` |
| `cl_unit_scale` | function | `src/css_length.c:117` | `cl_status cl_unit_scale(const char *unit, size_t unit_len,                         const cl_ctx *...` |
| `cl_viewport_scale` | function | `src/css_length.c:80` | `static int cl_viewport_scale(const char *u, size_t len, const cl_ctx *ctx, double *per)` |
| `cq_format_px` | function | `src/css_length.c:425` | `static size_t cq_format_px(double v, char *buf)` |
| `cq_ident_ch` | function | `src/css_length.c:404` | `static int cq_ident_ch(char c)` |
| `cq_scan` | function | `src/css_length.c:452` | `static size_t cq_scan(const char *s, double w, double h, char *out, size_t cap, int *found)` |
| `cq_unit` | function | `src/css_length.c:411` | `static int cq_unit(const char *s, size_t n)` |
| `know` | function | `src/css_length.c:7` | `* this module cannot know (real font metrics, the viewport) arrives through  * cl_ctx rather than...` |
| `CM_MAX_TOKS` | macro | `src/css_mask.c:11` | `#define CM_MAX_TOKS` |
| `CM_TOK_MAX` | macro | `src/css_mask.c:10` | `#define CM_TOK_MAX` |
| `clip_word` | function | `src/css_mask.c:106` | `static int clip_word(const char *t)` |
| `cm_decode_layer` | function | `src/css_mask.c:47` | `void cm_decode_layer(int meta, int alphas, int poss, cm_layer *out)` |
| `cm_encode_layer` | function | `src/css_mask.c:26` | `void cm_encode_layer(const cm_layer *l, int *meta, int *alphas, int *poss)` |
| `cm_expand` | function | `src/css_mask.c:201` | `int cm_expand(const char *prop, const char *val, css_decl *dst, int cap, int webkit_vocab)` |
| `cm_is_mask_prop` | function | `src/css_mask.c:19` | `int cm_is_mask_prop(const char *prop)` |
| `composite_word` | function | `src/css_mask.c:92` | `static int composite_word(const char *t, int webkit)` |
| `emit_layers` | function | `src/css_mask.c:132` | `static int emit_layers(css_decl *dst, int cap, int shorthand, const char *val)` |
| `ieq` | function | `src/css_mask.c:13` | `static int ieq(const char *a, const char *b)` |
| `image_layer` | function | `src/css_mask.c:114` | `static int image_layer(const char *tok, cm_layer *l)` |
| `split` | function | `src/css_mask.c:65` | `static int split(const char *s, int comma, char (*out)[CM_TOK_MAX], int max)` |
| `CMQ_CM_PER_IN` | macro | `src/css_mq.c:24` | `#define CMQ_CM_PER_IN` |
| `CMQ_COLOR_BITS` | macro | `src/css_mq.c:22` | `#define CMQ_COLOR_BITS` |
| `CMQ_DEVICE_H` | macro | `src/css_mq.c:20` | `#define CMQ_DEVICE_H` |
| `CMQ_DEVICE_W` | macro | `src/css_mq.c:19` | `#define CMQ_DEVICE_W` |
| `CMQ_DPI_PER_DPPX` | macro | `src/css_mq.c:23` | `#define CMQ_DPI_PER_DPPX` |
| `CMQ_DPPX` | macro | `src/css_mq.c:21` | `#define CMQ_DPPX` |
| `MQ_EPS` | macro | `src/css_mq.c:205` | `#define MQ_EPS` |
| `and3` | function | `src/css_mq.c:67` | `static int and3(int a, int b)` |
| `bool_ctx` | function | `src/css_mq.c:231` | `static int bool_ctx(const fval *v)` |
| `cmp_op` | function | `src/css_mq.c:208` | `static int cmp_op(double lhs, int op, double rhs)` |
| `cmq_container_decl` | function | `src/css_mq.c:618` | `int cmq_container_decl(const char *prop, const char *val, int *type,                        unsig...` |
| `cmq_container_holds` | function | `src/css_mq.c:556` | `int cmq_container_holds(const char *s, size_t len, const cmq_container *scope, int max_width)` |
| `cmq_container_surely` | function | `src/css_mq.c:537` | `int cmq_container_surely(const char *s, size_t len, int max_width)` |
| `cmq_matches` | function | `src/css_mq.c:460` | `int cmq_matches(const char *s, size_t len, const cmq_env *env)` |
| `cmq_name_hash` | function | `src/css_mq.c:549` | `unsigned cmq_name_hash(const char *s, size_t n)` |
| `container_names` | function | `src/css_mq.c:596` | `static int container_names(const char *s, size_t n, unsigned names[CMQ_CONTAINER_NAMES])` |
| `container_type_kw` | function | `src/css_mq.c:580` | `static int container_type_kw(const char *s, size_t n, int *type)` |
| `copy_trim_lower` | function | `src/css_mq.c:84` | `static int copy_trim_lower(const char *s, size_t a, size_t b, char *dst, size_t cap)` |
| `eval_cond` | function | `src/css_mq.c:382` | `static int eval_cond(mq_cur *c, int depth)` |
| `eval_feature` | function | `src/css_mq.c:330` | `static int eval_feature(const char *s, size_t a, size_t b, const cmq_env *env)` |
| `eval_in_parens` | function | `src/css_mq.c:355` | `static int eval_in_parens(mq_cur *c, int depth)` |
| `eval_plain` | function | `src/css_mq.c:239` | `static int eval_plain(const char *name, const char *value, const cmq_env *env)` |
| `eval_query` | function | `src/css_mq.c:406` | `static int eval_query(const char *s, size_t a, size_t b, const cmq_env *env)` |
| `eval_range` | function | `src/css_mq.c:282` | `static int eval_range(const char *t, const cmq_env *env)` |
| `feature_of` | function | `src/css_mq.c:107` | `static fval feature_of(const char *name, const cmq_env *env)` |
| `flip_op` | function | `src/css_mq.c:220` | `static int flip_op(int op)` |
| `fval` | struct | `src/css_mq.c:97` | `` |
| `has_word` | function | `src/css_mq.c:481` | `static int has_word(const char *t, const char *w)` |
| `is_ident_ch` | function | `src/css_mq.c:40` | `static int is_ident_ch(char c)` |
| `is_space` | function | `src/css_mq.c:36` | `static int is_space(char c)` |
| `kind` | type_alias | `src/css_mq.c:96` | `typedef struct fval { fv_kind kind;` |
| `lower_ch` | function | `src/css_mq.c:32` | `static char lower_ch(char c)` |
| `mq_cur` | struct | `src/css_mq.c:26` | `` |
| `not3` | function | `src/css_mq.c:79` | `static int not3(int a)` |
| `or3` | function | `src/css_mq.c:73` | `static int or3(int a, int b)` |
| `parse_value` | function | `src/css_mq.c:168` | `static int parse_value(const char *t, int unit, double *out)` |
| `peek_word` | function | `src/css_mq.c:62` | `static int peek_word(const mq_cur *c, char *w, size_t cap)` |
| `read_num` | function | `src/css_mq.c:163` | `static int read_num(const char *t, double *out, const char **end)` |
| `read_op` | function | `src/css_mq.c:268` | `static int read_op(const char **p)` |
| `read_word` | function | `src/css_mq.c:50` | `static int read_word(mq_cur *c, char *w, size_t cap)` |
| `skip_ws` | function | `src/css_mq.c:45` | `static void skip_ws(mq_cur *c)` |
| `CN_STACK_MAX` | macro | `src/css_nest.c:11` | `#define CN_STACK_MAX` |
| `at_is_group` | function | `src/css_nest.c:159` | `static int at_is_group(const char *nm)` |
| `at_name` | function | `src/css_nest.c:147` | `static void at_name(const char *s, size_t a, size_t b, char *nm, size_t cap)` |
| `block_end` | function | `src/css_nest.c:62` | `static size_t block_end(const char *s, size_t i, size_t n)` |
| `cn_flatten` | function | `src/css_nest.c:377` | `cn_status cn_flatten(const char *css, size_t len, char **out, size_t *out_len)` |
| `cn_has_nesting` | function | `src/css_nest.c:419` | `int cn_has_nesting(const char *css, size_t len)` |
| `cn_item` | struct | `src/css_nest.c:107` | `` |
| `cn_out` | struct | `src/css_nest.c:13` | `` |
| `cn_sels` | struct | `src/css_nest.c:169` | `` |
| `dup_span` | function | `src/css_nest.c:205` | `static char *dup_span(const char *s, size_t n)` |
| `escaped_at` | function | `src/css_nest.c:75` | `static int escaped_at(const char *s, size_t a, size_t i)` |
| `flatten_style` | function | `src/css_nest.c:291` | `static void flatten_style(cn_out *o, const char *s, size_t a, size_t b, const cn_sels *sels,     ...` |
| `flatten_top` | function | `src/css_nest.c:339` | `static void flatten_top(cn_out *o, const char *s, size_t a, size_t b, int depth)` |
| `is_ws` | function | `src/css_nest.c:47` | `static int is_ws(char c)` |
| `next` | type_alias | `src/css_nest.c:107` | `typedef struct cn_item { size_t a, b, open, close, next;` |
| `next_item` | function | `src/css_nest.c:109` | `static int next_item(const char *s, size_t i, size_t n, cn_item *it)` |
| `put` | function | `src/css_nest.c:21` | `static int put(cn_out *o, const char *s, size_t n)` |
| `put` | function | `src/css_nest.c:357` | `put(o, s + it.open + 1, e - (it.open + 1)) != 0 \|\| put(o, "}", 1) != 0)` |
| `put_sels` | function | `src/css_nest.c:277` | `static int put_sels(cn_out *o, const cn_sels *l)` |
| `puts_` | function | `src/css_nest.c:39` | `static int puts_(cn_out *o, const char *s)` |
| `resolve_list` | function | `src/css_nest.c:253` | `static int resolve_list(const char *s, size_t a, size_t b, const cn_sels *parents,               ...` |
| `resolve_one` | function | `src/css_nest.c:216` | `static char *resolve_one(const char *p, const char *c, size_t cn)` |
| `rewind_to` | function | `src/css_nest.c:42` | `static void rewind_to(cn_out *o, size_t mark)` |
| `sels_free` | function | `src/css_nest.c:174` | `static void sels_free(cn_sels *l)` |
| `skip_quoted` | function | `src/css_nest.c:50` | `static size_t skip_quoted(const char *s, size_t i, size_t n)` |
| `split_list` | function | `src/css_nest.c:181` | `static int split_list(const char *s, size_t a, size_t b, size_t *sa, size_t *sb, int max)` |
| `apply_decl` | function | `src/css_rebase.c:446` | `void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,                      ...` |
| `computed_font_size` | function | `src/css_rebase.c:963` | `double computed_font_size(const css_style *o, const css_element *el)` |
| `content_attr_of` | function | `src/css_rebase.c:437` | `static const char *content_attr_of(const css_element *el, const char *name)` |
| `css_computed_font_size_for_tag` | function | `src/css_rebase.c:955` | `double css_computed_font_size_for_tag(const css_style *o, double inherited_px, const char *tag)` |
| `css_free` | function | `src/css_rebase.c:412` | `void css_free(css_sheet *s)` |
| `css_media_height` | function | `src/css_rebase.c:30` | `int css_media_height(const css_media *m)` |
| `css_parse` | function | `src/css_rebase.c:291` | `css_status css_parse(const char *text, size_t len, css_sheet **out)` |
| `css_parse_logged` | function | `src/css_rebase.c:305` | `css_status css_parse_logged(const char *text, size_t len, const css_media *media,                ...` |
| `css_parse_media` | function | `src/css_rebase.c:295` | `css_status css_parse_media(const char *text, size_t len, const css_media *media,                 ...` |
| `css_parse_scoped` | function | `src/css_rebase.c:300` | `css_status css_parse_scoped(const char *text, size_t len, const css_media *media,                ...` |
| `css_sheet_viewport_h` | function | `src/css_rebase.c:34` | `double css_sheet_viewport_h(const css_sheet *sheet)` |
| `css_ua_heading_em` | function | `src/css_rebase.c:950` | `double css_ua_heading_em(int level)` |
| `len_rebase` | function | `src/css_rebase.c:113` | `char *len_rebase(const char *s, size_t n, const len_rebase_ctx *c, size_t *outlen)` |
| `len_unit_px` | function | `src/css_rebase.c:81` | `static double len_unit_px(const char *u, size_t len, const len_rebase_ctx *c)` |
| `page_view` | function | `src/css_rebase.c:453` | `* the generated text reaches page_view (which materialises it as a synthetic * run);` |
| `parent` | function | `src/css_rebase.c:486` | `* property from the parent (`inherit`), and an unset non-inherited one          * stands at its i...` |
| `rem_emit_px` | function | `src/css_rebase.c:59` | `static int rem_emit_px(char *out, size_t cap, size_t *o, double px)` |
| `rem_ident_ch` | function | `src/css_rebase.c:41` | `static int rem_ident_ch(char c)` |
| `rem_num_starts_after` | function | `src/css_rebase.c:49` | `static int rem_num_starts_after(char prev)` |
| `rem_rebase` | function | `src/css_rebase.c:185` | `static char *rem_rebase(const char *s, size_t n, double rem_px, size_t *outlen)` |
| `sheet_index` | function | `src/css_rebase.c:193` | `static void sheet_index(css_sheet *sh)` |
| `sheet_rewind` | function | `src/css_rebase.c:198` | `static void sheet_rewind(css_sheet *sh)` |
| `sheet_root_font_px` | function | `src/css_rebase.c:239` | `static double sheet_root_font_px(const css_sheet *sh, const css_media *m)` |
| `strip_comments` | function | `src/css_rebase.c:250` | `char *strip_comments(const char *text, size_t len, size_t *outlen)` |
| `var` | function | `src/css_rebase.c:260` | `* collected and forty var() declarations -- font sizes, widths, radii, the      * whole theme -- ...` |
| `HAS_MAX_DEPTH` | macro | `src/css_select.c:1008` | `#define HAS_MAX_DEPTH` |
| `arg_is_complex` | function | `src/css_select.c:1365` | `static int arg_is_complex(const char *s, size_t x, size_t y)` |
| `attr_matches` | function | `src/css_select.c:840` | `static int attr_matches(const css_attr_match *am, const css_element *el)` |
| `between` | function | `src/css_select.c:386` | `* between ( and ) is split on commas (not inside [] or ());` |
| `built` | function | `src/css_select.c:1184` | `* chains the caller built (an element without parent/prev links never matches  * through that com...` |
| `ce` | type_alias | `src/css_select.c:1357` | `typedef struct is_site { size_t cs, ce;` |
| `close_paren` | function | `src/css_select.c:1296` | `static size_t close_paren(const char *s, size_t i, size_t b)` |
| `complex_alt` | function | `src/css_select.c:1497` | `static int complex_alt(const char *s, size_t b, const is_site *st, size_t x, size_t y,           ...` |
| `compound_end` | function | `src/css_select.c:1279` | `static size_t compound_end(const char *s, size_t i, size_t b)` |
| `compound_matches` | function | `src/css_select.c:1149` | `static int compound_matches(const css_compound *c, const css_element *el,                        ...` |
| `compound_req` | function | `src/css_select.c:761` | `static unsigned long long compound_req(const css_compound *c)` |
| `compute_anc_req` | function | `src/css_select.c:652` | `static unsigned long long compute_anc_req(const css_sel *sel)` |
| `compute_subj_req` | function | `src/css_select.c:770` | `static unsigned long long compute_subj_req(const css_sel *sel)` |
| `csel_compact_dup` | function | `src/css_select.c:787` | `css_sel *csel_compact_dup(const css_sel *sel)` |
| `csel_compact_size` | function | `src/css_select.c:781` | `size_t csel_compact_size(int nparts)` |
| `csel_decl_end` | function | `src/css_select.c:106` | `size_t csel_decl_end(const char *s, size_t i, size_t b, int stop_brace)` |
| `csel_element_feature_bits` | function | `src/css_select.c:637` | `unsigned long long csel_element_feature_bits(const css_element *e)` |
| `csel_emit_utf8` | function | `src/css_select.c:32` | `size_t csel_emit_utf8(unsigned int cp, char *out)` |
| `csel_escape_len` | function | `src/css_select.c:93` | `size_t csel_escape_len(const char *s, size_t i, size_t b)` |
| `csel_expand_is` | function | `src/css_select.c:1619` | `int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,              ...` |
| `csel_hex_val` | function | `src/css_select.c:25` | `int csel_hex_val(char c)` |
| `csel_ident_eq` | function | `src/css_select.c:144` | `int csel_ident_eq(const char *stored, const char *tok, size_t tlen)` |
| `csel_ident_fold` | function | `src/css_select.c:129` | `void csel_ident_fold(const char *src, size_t len, char *dst)` |
| `csel_matches` | function | `src/css_select.c:1265` | `int csel_matches(const css_sel *sel, const css_element *el, const char *target_id,               ...` |
| `csel_needs_structure` | function | `src/css_select.c:1242` | `int csel_needs_structure(const css_sel *sel)` |
| `csel_parse` | function | `src/css_select.c:796` | `int csel_parse(const char *s, size_t a, size_t b, css_sel *sel)` |
| `csel_parse_core` | function | `src/css_select.c:665` | `static int csel_parse_core(const char *s, size_t a, size_t b, css_sel *sel)` |
| `csel_read_ident` | function | `src/css_select.c:152` | `int csel_read_ident(const char *s, size_t *ip, size_t b, char *dst, int lower)` |
| `csel_unescape` | function | `src/css_select.c:54` | `void csel_unescape(char *dst, size_t cap, const char *src, size_t n)` |
| `el_attr_value` | function | `src/css_select.c:807` | `static const char *el_attr_value(const css_element *el, const char *name)` |
| `ends_with` | function | `src/css_select.c:817` | `static int ends_with(const char *v, const char *suf, int ci)` |
| `expand_is_depth` | function | `src/css_select.c:1548` | `static int expand_is_depth(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,      ...` |
| `find_is_site` | function | `src/css_select.c:1374` | `static int find_is_site(const char *s, size_t a, size_t b, is_site *st)` |
| `has_word` | function | `src/css_select.c:825` | `static int has_word(const char *v, const char *w, int ci)` |
| `ident_hash` | function | `src/css_select.c:123` | `static unsigned long long ident_hash(const char *s, size_t n)` |
| `is_form_control` | function | `src/css_select.c:869` | `static int is_form_control(const char *tag)` |
| `is_sel_space` | function | `src/css_select.c:510` | `static int is_sel_space(char c)` |
| `is_sel_ws` | function | `src/css_select.c:1275` | `static int is_sel_ws(char c)` |
| `is_site` | struct | `src/css_select.c:1358` | `` |
| `last_arg_compound` | function | `src/css_select.c:516` | `static size_t last_arg_compound(const char *s, size_t a, size_t b, int *comb, size_t *left_end)` |
| `nth_matches` | function | `src/css_select.c:860` | `static int nth_matches(int A, int B, int idx)` |
| `parse_attr_sel` | function | `src/css_select.c:186` | `static int parse_attr_sel(const char *s, size_t *ip, size_t b, css_attr_match *am)` |
| `parse_compound` | function | `src/css_select.c:575` | `static int parse_compound(const char *s, size_t a, size_t b, css_compound *cp,                   ...` |
| `parse_nth_arg` | function | `src/css_select.c:243` | `static int parse_nth_arg(const char *s, size_t a, size_t b, int *A, int *B)` |
| `parse_sub_compound` | function | `src/css_select.c:463` | `static int parse_sub_compound(const char *s, size_t a, size_t b, css_sub_sel *sub)` |
| `pseudo_is_local` | function | `src/css_select.c:1229` | `static int pseudo_is_local(int kind)` |
| `pseudo_matches` | function | `src/css_select.c:878` | `static int pseudo_matches(const css_pseudo_match *pm, const css_element *el, const css_sel *sel, const char...` |
| `push_alt` | function | `src/css_select.c:1523` | `static size_t push_alt(const char *t, size_t n, int spec, csel_is_alt *out, size_t cap,          ...` |
| `sb_put` | function | `src/css_select.c:1350` | `static void sb_put(sel_buf *w, const char *t, size_t n)` |
| `sel_buf` | struct | `src/css_select.c:1348` | `` |
| `selector` | function | `src/css_select.c:617` | `* the whole selector (fail closed). A chain deeper than CSS_MAX_COMPOUNDS is  * dropped. Whitespa...` |
| `seven` | function | `src/css_select.c:671` | `* pay for the other seven (a css_sel is ~12.8 KiB). */ memset(sel, 0, offsetof(css_sel, parts));` |
| `simple_pseudo_kind` | function | `src/css_select.c:441` | `static int simple_pseudo_kind(const char *nm)` |
| `site_spec` | function | `src/css_select.c:1436` | `static int site_spec(const char *s, size_t b, const is_site *st, int depth)` |
| `sub_arg_matches` | function | `src/css_select.c:911` | `static int sub_arg_matches(const css_sel *sel, int idx, const css_element *el)` |
| `sub_sel_matches` | function | `src/css_select.c:882` | `static int sub_sel_matches(const css_sub_sel *sub, const css_element *el)` |
| `take_sub_arg` | function | `src/css_select.c:295` | `static int take_sub_arg(const char *s, size_t a, size_t b, css_sel *sel, int strict, int chain);` |
| `text_spec` | function | `src/css_select.c:1477` | `static int text_spec(const char *t, size_t n, int depth)` |
| `trim_span` | function | `src/css_select.c:1326` | `static void trim_span(const char *s, size_t *x, size_t *y)` |
| `type_len` | function | `src/css_select.c:1332` | `static size_t type_len(const char *t, size_t n)` |
| `ct_emit_spacing` | function | `src/css_text.c:344` | `int ct_emit_spacing(css_decl *dst, int cap, int slot, const char *val)` |
| `ct_expand_shadow` | function | `src/css_text.c:357` | `int ct_expand_shadow(const char *val, css_decl *dst, int cap)` |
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
| `CV_LD_MAX` | macro | `src/css_values.c:18` | `#define CV_LD_MAX` |
| `alpha_of_depth` | function | `src/css_values.c:249` | `static int alpha_of_depth(const char *v, int depth)` |
| `cv_bg_alpha_of` | function | `src/css_values.c:244` | `int cv_bg_alpha_of(const char *v)` |
| `cv_color_ok` | function | `src/css_values.c:97` | `int cv_color_ok(int c)` |
| `cv_filter_scale` | function | `src/css_values.c:445` | `double cv_filter_scale(int pct)` |
| `cv_interp_bg` | function | `src/css_values.c:374` | `int cv_interp_bg(const char *v)` |
| `cv_interp_color` | function | `src/css_values.c:92` | `int cv_interp_color(const char *v)` |
| `cv_parse_color` | function | `src/css_values.c:87` | `int cv_parse_color(const char *v)` |
| `cv_parse_color_t7` | function | `src/css_values.c:419` | `int cv_parse_color_t7(const char *v)` |
| `cv_parse_num` | function | `src/css_values.c:11` | `static int cv_parse_num(const char *s, double *out, const char **endp)` |
| `cv_text_color` | function | `src/css_values.c:436` | `int cv_text_color(const char *v)` |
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
| `cvr_lookup` | function | `src/css_vars.c:312` | `const char *cvr_lookup(const cvr_scope *sc, const char *name, size_t nlen)` |
| `cvr_reset` | function | `src/css_vars.c:102` | `void cvr_reset(cvr_table *t)` |
| `cvr_resolve` | function | `src/css_vars.c:303` | `int cvr_resolve(const char *val, char *out, size_t outcap, const cvr_scope *sc)` |
| `cvr_set` | function | `src/css_vars.c:67` | `int cvr_set(cvr_table *t, const char *name, size_t nlen, const char *value, size_t vlen)` |
| `dup_n` | function | `src/css_vars.c:21` | `static char *dup_n(const char *s, size_t n)` |
| `env_value` | function | `src/css_vars.c:204` | `static const char *env_value(const char *name, size_t n)` |
| `find_slot` | function | `src/css_vars.c:32` | `static size_t find_slot(const cvr_table *t, const char *name, size_t nlen)` |
| `grow` | function | `src/css_vars.c:45` | `static int grow(cvr_table *t)` |
| `is_ws` | function | `src/css_vars.c:120` | `static int is_ws(char c)` |
| `name_hash` | function | `src/css_vars.c:12` | `static size_t name_hash(const char *s, size_t n)` |
| `resolve_rec` | function | `src/css_vars.c:214` | `static int resolve_rec(const char *val, size_t vlen, char *out, size_t outcap,                   ...` |
| `scope_get` | function | `src/css_vars.c:179` | `static const char *scope_get(const cvr_scope *sc, const char *name, size_t nlen)` |
| `wide_keyword` | function | `src/css_vars.c:168` | `static int wide_keyword(const char *v)` |
| `without_important` | function | `src/css_vars.c:124` | `static size_t without_important(const char *val, size_t n)` |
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
| `DNR_HOST_MAX` | macro | `src/dnr.c:11` | `#define DNR_HOST_MAX` |
| `DNR_MAX_EXTS` | macro | `src/dnr.c:10` | `#define DNR_MAX_EXTS` |
| `DNR_RULES_FILE` | macro | `src/dnr.c:12` | `#define DNR_RULES_FILE` |
| `act_rank` | function | `src/dnr.c:17` | `static int act_rank(int a)` |
| `arena_put` | function | `src/dnr.c:88` | `static size_t arena_put(dnr_engine *e, const char *s, size_t len, int lower)` |
| `ascii_printable` | function | `src/dnr.c:121` | `static int ascii_printable(const char *s, size_t n)` |
| `best` | struct | `src/dnr.c:517` | `` |
| `best_token` | function | `src/dnr.c:344` | `static int best_token(const rule *r, const char *body, size_t *ts, size_t *tl)` |
| `collect` | function | `src/dnr.c:549` | `static void collect(const dnr_engine *e, const ctx *c, best *pe, int oaa, int slow)` |
| `consider` | function | `src/dnr.c:519` | `static void consider(best *b, const rule *r)` |
| `ctx` | struct | `src/dnr.c:475` | `` |
| `ctx_init` | function | `src/dnr.c:581` | `static int ctx_init(ctx *c, const char *url, const char *init, dnr_type type, const char *method)` |
| `decide` | function | `src/dnr.c:597` | `static dnr_result decide(const dnr_engine *e, const dnr_request *req, int slow)` |
| `dlist` | struct | `src/dnr.c:23` | `` |
| `dnr_add_rules` | function | `src/dnr.c:289` | `long dnr_add_rules(dnr_engine *e, int ext, const char *json, size_t len)` |
| `dnr_decide` | function | `src/dnr.c:639` | `dnr_result dnr_decide(const dnr_engine *e, const dnr_request *req)` |
| `dnr_decide_slow` | function | `src/dnr.c:641` | `dnr_result dnr_decide_slow(const dnr_engine *e, const dnr_request *req)` |
| `dnr_engine` | struct | `src/dnr.c:39` | `` |
| `dnr_finish` | function | `src/dnr.c:360` | `int dnr_finish(dnr_engine *e)` |
| `dnr_free` | function | `src/dnr.c:107` | `void dnr_free(dnr_engine *e)` |
| `dnr_new` | function | `src/dnr.c:101` | `dnr_engine *dnr_new(void)` |
| `dnr_redirect_paths` | function | `src/dnr.c:643` | `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap)` |
| `dnr_rule_count` | function | `src/dnr.c:103` | `size_t dnr_rule_count(const dnr_engine *e)` |
| `dnr_type_from_name` | function | `src/dnr.c:58` | `int dnr_type_from_name(const char *name)` |
| `dnr_url_filter_match` | function | `src/dnr.c:459` | `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url)` |
| `eval_rule` | function | `src/dnr.c:530` | `static void eval_rule(const dnr_engine *e, uint32_t i, const ctx *c, best *per_ext, int only_allo...` |
| `filter_match` | function | `src/dnr.c:445` | `static int filter_match(const char *body, int left, int domain, int right, int cs, const char *u)` |
| `fnv` | function | `src/dnr.c:312` | `static uint64_t fnv(const char *s, size_t n)` |
| `fold` | function | `src/dnr.c:402` | `static unsigned char fold(unsigned char c, int cs)` |
| `glob_at` | function | `src/dnr.c:406` | `static int glob_at(const char *body, size_t m, const char *u, size_t s0, size_t n, int lead, int ...` |
| `grow` | function | `src/dnr.c:75` | `static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max)` |
| `h` | type_alias | `src/dnr.c:34` | `typedef struct hkey { uint64_t h;` |
| `hindex` | struct | `src/dnr.c:37` | `` |
| `hindex_free` | function | `src/dnr.c:105` | `static void hindex_free(hindex *x)` |
| `hkey` | struct | `src/dnr.c:35` | `` |
| `hkey_cmp` | function | `src/dnr.c:328` | `static int hkey_cmp(const void *a, const void *b)` |
| `hlower` | function | `src/dnr.c:334` | `static size_t hlower(const hindex *x, uint64_t h)` |
| `host_of` | function | `src/dnr.c:573` | `static int host_of(const char *url, char *out)` |
| `host_range` | function | `src/dnr.c:425` | `static int host_range(const char *u, size_t n, size_t *hs, size_t *he)` |
| `host_suffixes` | function | `src/dnr.c:540` | `static void host_suffixes(const dnr_engine *e, const hindex *x, const char *host, const ctx *c, b...` |
| `hput` | function | `src/dnr.c:320` | `static int hput(hindex *x, uint64_t h, uint32_t rule_i)` |
| `int_field` | function | `src/dnr.c:207` | `static int int_field(const jsl_doc *d, int obj, const char *key, int dflt, int *out)` |
| `is_sep` | function | `src/dnr.c:397` | `static int is_sep(unsigned char c)` |
| `is_tok` | function | `src/dnr.c:318` | `static int is_tok(char c)` |
| `list_has` | function | `src/dnr.c:484` | `static int list_has(const dnr_engine *e, const dlist *l, const char *host)` |
| `lookup` | function | `src/dnr.c:536` | `static void lookup(const dnr_engine *e, const hindex *x, uint64_t h, const ctx *c, best *pe, int ...` |
| `method_bit` | function | `src/dnr.c:64` | `static unsigned method_bit(const char *m)` |
| `n` | type_alias | `src/dnr.c:22` | `typedef struct dlist { size_t off, n;` |
| `parse_domains` | function | `src/dnr.c:129` | `static int parse_domains(dnr_engine *e, const jsl_doc *d, int obj, const char *key, dlist *out, i...` |
| `parse_methods` | function | `src/dnr.c:188` | `static int parse_methods(const jsl_doc *d, int obj, const char *key, uint32_t *mask)` |
| `parse_rule` | function | `src/dnr.c:218` | `static int parse_rule(dnr_engine *e, int ext, const jsl_doc *d, int obj, rule *r)` |
| `parse_types` | function | `src/dnr.c:168` | `static int parse_types(const jsl_doc *d, int obj, const char *key, uint32_t *mask, int *present)` |
| `priority` | type_alias | `src/dnr.c:24` | `typedef struct rule { int id, ext, priority;` |
| `rank` | type_alias | `src/dnr.c:516` | `typedef struct best { int set, prio, rank;` |
| `rule` | struct | `src/dnr.c:25` | `` |
| `rule_matches` | function | `src/dnr.c:501` | `static int rule_matches(const dnr_engine *e, const rule *r, const ctx *c)` |
| `str_cmp` | function | `src/dnr.c:126` | `static int str_cmp(const void *a, const void *b)` |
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
| `DOM_QS_MAX_SELECTORS` | macro | `src/dom.c:448` | `#define DOM_QS_MAX_SELECTORS` |
| `IH_BLOCK_SIZE` | macro | `src/dom.c:916` | `#define IH_BLOCK_SIZE` |
| `_POSIX_C_SOURCE` | macro | `src/dom.c:11` | `#define _POSIX_C_SOURCE` |
| `char_kind` | function | `src/dom.c:1081` | `static int char_kind(const lxb_dom_node_t *n)` |
| `copy_ids` | function | `src/dom.c:404` | `static size_t copy_ids(const sm_entry *e, dom_node_id *out, size_t cap)` |
| `count` | function | `src/dom.c:512` | `* count (may exceed cap), and returns DOM_NODE_NONE. */ static dom_node_id qs_walk(const dom_inde...` |
| `dom_append_child` | function | `src/dom.c:803` | `dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child)` |
| `dom_attribute_names` | function | `src/dom.c:661` | `size_t dom_attribute_names(const dom_index *idx, dom_node_id node,                            con...` |
| `dom_build` | function | `src/dom.c:295` | `dom_status dom_build(const hp_document *doc, dom_index **out)` |
| `dom_child_node` | function | `src/dom.c:1104` | `dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last)` |
| `dom_clone_node` | function | `src/dom.c:1033` | `dom_status dom_clone_node(dom_index *idx, dom_node_id node, int deep, dom_node_id *out_id)` |
| `dom_closest` | function | `src/dom.c:571` | `dom_node_id dom_closest(const dom_index *idx, dom_node_id node,                         const cha...` |
| `dom_create_char_node` | function | `src/dom.c:1118` | `dom_status dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len,          ...` |
| `dom_create_element` | function | `src/dom.c:783` | `dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id)` |
| `dom_document_position` | function | `src/dom.c:587` | `size_t dom_document_position(const dom_index *idx, dom_node_id node)` |
| `dom_document_title` | function | `src/dom.c:705` | `const char *dom_document_title(const dom_index *idx, size_t *len)` |
| `dom_first_child` | function | `src/dom.c:612` | `dom_node_id dom_first_child(const dom_index *idx, dom_node_id node)` |
| `dom_free` | function | `src/dom.c:337` | `void dom_free(dom_index *idx)` |
| `dom_get_attribute` | function | `src/dom.c:639` | `const char *dom_get_attribute(const dom_index *idx, dom_node_id node,                            ...` |
| `dom_get_by_class` | function | `src/dom.c:438` | `size_t dom_get_by_class(const dom_index *idx, const char *cls,                         dom_node_i...` |
| `dom_get_by_tag` | function | `src/dom.c:429` | `size_t dom_get_by_tag(const dom_index *idx, const char *tag,                       dom_node_id *o...` |
| `dom_get_connected_by_id` | function | `src/dom.c:381` | `dom_node_id dom_get_connected_by_id(const dom_index *idx, const char *id)` |
| `dom_get_element_by_id` | function | `src/dom.c:371` | `dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id)` |
| `dom_get_inner_html` | function | `src/dom.c:985` | `dom_status dom_get_inner_html(const dom_index *idx, dom_node_id node,                            ...` |
| `dom_handle_of_native` | function | `src/dom.c:1132` | `dom_node_id dom_handle_of_native(dom_index *idx, const void *native)` |
| `dom_index` | struct | `src/dom.c:220` | `` |
| `dom_insert_before` | function | `src/dom.c:1015` | `dom_status dom_insert_before(dom_index *idx, dom_node_id parent, dom_node_id child,              ...` |
| `dom_is_connected` | function | `src/dom.c:377` | `int dom_is_connected(const dom_index *idx, dom_node_id node)` |
| `dom_live_by_tag` | function | `src/dom.c:411` | `size_t dom_live_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap)` |
| `dom_matches` | function | `src/dom.c:562` | `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector)` |
| `dom_move_children` | function | `src/dom.c:1047` | `dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent,                ...` |
| `dom_mutation_count` | function | `src/dom.c:349` | `uint64_t dom_mutation_count(const dom_index *idx)` |
| `dom_native_node` | function | `src/dom.c:1138` | `const void *dom_native_node(const dom_index *idx, dom_node_id node)` |
| `dom_next_sibling` | function | `src/dom.c:620` | `dom_node_id dom_next_sibling(const dom_index *idx, dom_node_id node)` |
| `dom_node_at` | function | `src/dom.c:597` | `dom_node_id dom_node_at(const dom_index *idx, size_t position)` |
| `dom_node_count` | function | `src/dom.c:357` | `size_t dom_node_count(const dom_index *idx)` |
| `dom_node_kind` | function | `src/dom.c:1100` | `int dom_node_kind(const dom_index *idx, dom_node_id node)` |
| `dom_note_repaint` | function | `src/dom.c:353` | `void dom_note_repaint(dom_index *idx)` |
| `dom_parent` | function | `src/dom.c:602` | `dom_node_id dom_parent(const dom_index *idx, dom_node_id node)` |
| `dom_precedes` | function | `src/dom.c:592` | `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b)` |
| `dom_query_selector` | function | `src/dom.c:542` | `dom_node_id dom_query_selector(const dom_index *idx, dom_node_id root,                           ...` |
| `dom_query_selector_all` | function | `src/dom.c:551` | `size_t dom_query_selector_all(const dom_index *idx, dom_node_id root,                            ...` |
| `dom_remove_attribute` | function | `src/dom.c:857` | `dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name)` |
| `dom_remove_child` | function | `src/dom.c:818` | `dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child)` |
| `dom_set_attribute` | function | `src/dom.c:827` | `dom_status dom_set_attribute(dom_index *idx, dom_node_id node,                              const...` |
| `dom_set_custom_defined` | function | `src/dom.c:1160` | `dom_status dom_set_custom_defined(dom_index *idx, dom_node_id node)` |
| `dom_set_document_title` | function | `src/dom.c:753` | `dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len)` |
| `dom_set_inner_html` | function | `src/dom.c:877` | `dom_status dom_set_inner_html(dom_index *idx, dom_node_id node,                               con...` |
| `dom_set_text_content` | function | `src/dom.c:718` | `dom_status dom_set_text_content(dom_index *idx, dom_node_id node,                                ...` |
| `dom_sibling_node` | function | `src/dom.c:1111` | `dom_node_id dom_sibling_node(dom_index *idx, dom_node_id node, int prev)` |
| `dom_tag_name` | function | `src/dom.c:628` | `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len)` |
| `dom_take_template_content` | function | `src/dom.c:1142` | `dom_status dom_take_template_content(dom_index *idx, dom_node_id tmpl, dom_node_id holder)` |
| `dom_text_content` | function | `src/dom.c:679` | `const char *dom_text_content(dom_index *idx, dom_node_id node, size_t *len)` |
| `handle_of` | function | `src/dom.c:1092` | `static dom_node_id handle_of(dom_index *idx, lxb_dom_node_t *n)` |
| `id_of` | function | `src/dom.c:451` | `static dom_node_id id_of(const dom_index *idx, const lxb_dom_node_t *node)` |
| `idx_push` | function | `src/dom.c:765` | `static dom_status idx_push(dom_index *idx, lxb_dom_node_t *node, dom_node_id *out_id)` |
| `ih_acc` | struct | `src/dom.c:923` | `` |
| `ih_append` | function | `src/dom.c:931` | `static lxb_status_t ih_append(const lxb_char_t *data, size_t len, void *ctx)` |
| `ih_block` | struct | `src/dom.c:918` | `` |
| `ih_free` | function | `src/dom.c:958` | `static void ih_free(ih_acc *a)` |
| `index_element` | function | `src/dom.c:258` | `static int index_element(dom_index *idx, lxb_dom_element_t *el, dom_node_id id)` |
| `index_subtree` | function | `src/dom.c:867` | `static dom_status index_subtree(dom_index *idx, lxb_dom_node_t *sub)` |
| `node_in_document` | function | `src/dom.c:365` | `static int node_in_document(const lxb_dom_node_t *node)` |
| `node_matches_any` | function | `src/dom.c:503` | `static int node_matches_any(const lxb_dom_node_t *cn, const css_sel *sels, size_t nsel,          ...` |
| `node_next` | function | `src/dom.c:236` | `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` |
| `parse_selector_list` | function | `src/dom.c:461` | `static size_t parse_selector_list(const char *sel, css_sel *out, size_t cap)` |
| `pm_entry` | struct | `src/dom.c:154` | `` |
| `pm_free` | function | `src/dom.c:211` | `static void pm_free(ptrmap *m)` |
| `pm_get` | function | `src/dom.c:200` | `static int pm_get(const ptrmap *m, const void *key, dom_node_id *out)` |
| `pm_grow` | function | `src/dom.c:166` | `static int pm_grow(ptrmap *m)` |
| `pm_put` | function | `src/dom.c:183` | `static int pm_put(ptrmap *m, const void *key, dom_node_id id)` |
| `ptr_hash` | function | `src/dom.c:45` | `static size_t ptr_hash(const void *p)` |
| `ptrmap` | struct | `src/dom.c:160` | `` |
| `sm_entry` | struct | `src/dom.c:55` | `` |
| `sm_entry_append` | function | `src/dom.c:70` | `static int sm_entry_append(sm_entry *e, dom_node_id id)` |
| `sm_find` | function | `src/dom.c:127` | `static const sm_entry *sm_find(const strmap *m, const char *key, size_t klen)` |
| `sm_free` | function | `src/dom.c:139` | `static void sm_free(strmap *m)` |
| `sm_grow` | function | `src/dom.c:82` | `static int sm_grow(strmap *m)` |
| `sm_put` | function | `src/dom.c:99` | `static int sm_put(strmap *m, const char *key, size_t klen, dom_node_id id)` |
| `strmap` | struct | `src/dom.c:64` | `` |
| `to_lower_buf` | function | `src/dom.c:33` | `static int to_lower_buf(const char *s, size_t n, char *out, size_t outcap)` |
| `valid` | function | `src/dom.c:246` | `static int valid(const dom_index *idx, dom_node_id n)` |
| `dd_align_name` | function | `src/dom_debug.c:108` | `static const char *dd_align_name(int a)` |
| `dd_block_line` | function | `src/dom_debug.c:323` | `static void dd_block_line(dd_cursor *c, size_t i, const rd_block *b)` |
| `dd_border_style_name` | function | `src/dom_debug.c:228` | `static const char *dd_border_style_name(int s)` |
| `dd_box_line` | function | `src/dom_debug.c:261` | `static void dd_box_line(dd_cursor *c, size_t id, const pv_box_def *b)` |
| `dd_color` | function | `src/dom_debug.c:83` | `static void dd_color(dd_cursor *c, int rgb)` |
| `dd_cursor` | struct | `src/dom_debug.c:24` | `` |
| `dd_cursor_name` | function | `src/dom_debug.c:166` | `static const char *dd_cursor_name(int c)` |
| `dd_display_name` | function | `src/dom_debug.c:88` | `static const char *dd_display_name(int d)` |
| `dd_emit` | function | `src/dom_debug.c:36` | `static void dd_emit(dd_cursor *c, const char *s, size_t len)` |
| `dd_format` | function | `src/dom_debug.c:400` | `size_t dd_format(const rd_doc *doc, char *out, size_t cap)` |
| `dd_format_css` | function | `src/dom_debug.c:432` | `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap)` |
| `dd_image_rendering_name` | function | `src/dom_debug.c:219` | `static const char *dd_image_rendering_name(int r)` |
| `dd_inset` | function | `src/dom_debug.c:204` | `static int dd_inset(int v)` |
| `dd_justify_name` | function | `src/dom_debug.c:96` | `static const char *dd_justify_name(int j)` |
| `dd_mix_blend_name` | function | `src/dom_debug.c:137` | `static const char *dd_mix_blend_name(int m)` |
| `dd_object_fit_name` | function | `src/dom_debug.c:208` | `static const char *dd_object_fit_name(int o)` |
| `dd_overflow_name` | function | `src/dom_debug.c:157` | `static const char *dd_overflow_name(int o)` |
| `dd_position_name` | function | `src/dom_debug.c:118` | `static const char *dd_position_name(int p)` |
| `dd_printf` | function | `src/dom_debug.c:48` | `static void dd_printf(dd_cursor *c, const char *fmt, ...)` |
| `dd_putc` | function | `src/dom_debug.c:31` | `static void dd_putc(dd_cursor *c, char ch)` |
| `dd_puts` | function | `src/dom_debug.c:40` | `static void dd_puts(dd_cursor *c, const char *s)` |
| `dd_text_overflow_name` | function | `src/dom_debug.c:199` | `static const char *dd_text_overflow_name(int t)` |
| `dd_visibility_name` | function | `src/dom_debug.c:129` | `static const char *dd_visibility_name(int v)` |
| `dd_w` | function | `src/dom_debug.c:80` | `static int dd_w(int v)` |
| `ci_find` | function | `src/download.c:19` | `static const char *ci_find(const char *hay, const char *needle)` |
| `copy_span` | function | `src/download.c:85` | `static void copy_span(const char *src, const char *end, char *buf, size_t bufsz)` |
| `dl_build_path` | function | `src/download.c:195` | `dl_status dl_build_path(const char *dir, const char *name, char *out, size_t outsz)` |
| `dl_check_size` | function | `src/download.c:213` | `dl_status dl_check_size(size_t len)` |
| `dl_ext_for_type` | function | `src/download.c:58` | `const char *dl_ext_for_type(const char *content_type)` |
| `dl_pick_name` | function | `src/download.c:153` | `dl_status dl_pick_name(const char *url, const char *content_disposition,                        c...` |
| `dl_should_download` | function | `src/download.c:47` | `int dl_should_download(const char *content_type, const char *content_disposition)` |
| `extract_disposition_name` | function | `src/download.c:96` | `static int extract_disposition_name(const char *cd, char *buf, size_t bufsz)` |
| `extract_url_name` | function | `src/download.c:134` | `static int extract_url_name(const char *url, char *buf, size_t bufsz)` |
| `has_extension` | function | `src/download.c:148` | `static int has_extension(const char *name)` |
| `lc` | function | `src/download.c:13` | `static int lc(int c)` |
| `media_type` | function | `src/download.c:33` | `static void media_type(const char *content_type, char *buf, size_t bufsz)` |
| `ek_equal` | function | `src/exact_key.c:36` | `int ek_equal(const ek_key *a, const ek_key *b)` |
| `ek_free` | function | `src/exact_key.c:48` | `void ek_free(ek_key *k)` |
| `ek_init` | function | `src/exact_key.c:6` | `void ek_init(ek_key *k)` |
| `ek_put` | function | `src/exact_key.c:19` | `void ek_put(ek_key *k, const void *p, size_t len)` |
| `ek_reset` | function | `src/exact_key.c:13` | `void ek_reset(ek_key *k)` |
| `ek_swap` | function | `src/exact_key.c:41` | `void ek_swap(ek_key *a, ek_key *b)` |
| `dup_n` | function | `src/fb_cmdline.c:10` | `static char *dup_n(const char *s, size_t n)` |
| `fbc_complete_pick` | function | `src/fb_cmdline.c:118` | `size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen,                     ...` |
| `fbc_complete_split` | function | `src/fb_cmdline.c:74` | `long fbc_complete_split(const char *text, size_t n, char *base, size_t cap, size_t *prefix_off)` |
| `fbc_filter_label` | function | `src/fb_cmdline.c:173` | `const char *fbc_filter_label(int filter)` |
| `fbc_filter_next` | function | `src/fb_cmdline.c:168` | `int fbc_filter_next(int filter)` |
| `fbc_filter_passes` | function | `src/fb_cmdline.c:159` | `int fbc_filter_passes(int filter, int level)` |
| `fbc_history_free` | function | `src/fb_cmdline.c:23` | `void fbc_history_free(fbc_history *h)` |
| `fbc_history_init` | function | `src/fb_cmdline.c:19` | `void fbc_history_init(fbc_history *h)` |
| `fbc_history_next` | function | `src/fb_cmdline.c:63` | `const char *fbc_history_next(fbc_history *h)` |
| `fbc_history_prev` | function | `src/fb_cmdline.c:53` | `const char *fbc_history_prev(fbc_history *h, const char *cur, size_t curlen)` |
| `fbc_history_push` | function | `src/fb_cmdline.c:32` | `int fbc_history_push(fbc_history *h, const char *text, size_t len)` |
| `fbc_names_expr` | function | `src/fb_cmdline.c:95` | `size_t fbc_names_expr(const char *base, char *out, size_t cap)` |
| `path_char` | function | `src/fb_cmdline.c:70` | `static int path_char(char c)` |
| `fbp_expr` | function | `src/fb_panes.c:186` | `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap)` |
| `fbp_is_pane` | function | `src/fb_panes.c:155` | `int fbp_is_pane(int tab)` |
| `fbp_js_quote` | function | `src/fb_panes.c:157` | `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap)` |
| `fbp_tab_at` | function | `src/fb_panes.c:145` | `int fbp_tab_at(double px, double cell_w, double pad_cells)` |
| `fbp_tab_from_name` | function | `src/fb_panes.c:123` | `int fbp_tab_from_name(const char *name)` |
| `fbp_tab_label` | function | `src/fb_panes.c:112` | `const char *fbp_tab_label(int tab)` |
| `fbp_tab_span` | function | `src/fb_panes.c:136` | `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w)` |
| `fbp_tab_wrap` | function | `src/fb_panes.c:130` | `int fbp_tab_wrap(int tab, int dir)` |
| `ieq` | function | `src/fb_panes.c:114` | `static int ieq(const char *a, const char *b)` |
| `tab_ok` | function | `src/fb_panes.c:110` | `static int tab_ok(int tab)` |
| `FT_INVALID` | macro | `src/find_text.c:4` | `#define FT_INVALID` |
| `decode` | function | `src/find_text.c:40` | `static size_t decode(const unsigned char *s, size_t n, uint32_t *cp)` |
| `ft_compile` | function | `src/find_text.c:59` | `size_t ft_compile(const char *q, size_t qlen, uint32_t *out, size_t cap)` |
| `ft_fold` | function | `src/find_text.c:13` | `uint32_t ft_fold(uint32_t cp)` |
| `ft_search` | function | `src/find_text.c:127` | `ft_status ft_search(const ft_piece *pieces, size_t n, const uint32_t *q, size_t qn,              ...` |
| `ft_spans` | function | `src/find_text.c:158` | `size_t ft_spans(const ft_piece *pieces, size_t n, const ft_match *m, size_t nm,                 f...` |
| `ft_step` | function | `src/find_text.c:180` | `long ft_step(long cur, size_t n, int dir)` |
| `is_ws` | function | `src/find_text.c:33` | `static int is_ws(uint32_t cp)` |
| `match_at` | function | `src/find_text.c:100` | `static int match_at(const ft_piece *p, size_t n, ft_pos s, const uint32_t *q, size_t qn,         ...` |
| `peek` | function | `src/find_text.c:92` | `static uint32_t peek(const ft_piece *p, ft_pos pos, size_t *adv)` |
| `piece_len` | function | `src/find_text.c:78` | `static size_t piece_len(const ft_piece *p)` |
| `settle` | function | `src/find_text.c:81` | `static int settle(const ft_piece *p, size_t n, ft_pos *pos)` |
| `FX_EPS` | macro | `src/flex_layout.c:17` | `#define FX_EPS` |
| `FX_MAX_ITEMS` | function | `src/flex_layout.c:5` | `* bounded by FX_MAX_ITEMS (no VLAs). The flex algorithm follows the CSS single-line * model (9.7): grow distributes...` |
| `area_token_is_null_cell` | function | `src/flex_layout.c:430` | `static int area_token_is_null_cell(const char *tok, size_t len)` |
| `float_pack_impl` | function | `src/flex_layout.c:553` | `static fx_status float_pack_impl(const double *width, const int *side, size_t n,                 ...` |
| `fx_auto_margins` | function | `src/flex_layout.c:704` | `fx_status fx_auto_margins(fx_result *res, size_t n, const unsigned char *auto_l,                 ...` |
| `fx_auto_min_size` | function | `src/flex_layout.c:727` | `double fx_auto_min_size(double min_content, double basis, double author_min,                     ...` |
| `fx_autofill_count` | function | `src/flex_layout.c:150` | `size_t fx_autofill_count(double avail, double gap, double minw)` |
| `fx_col_free_split` | function | `src/flex_layout.c:1029` | `fx_status fx_col_free_split(double free_px, const int *grow, const int *mauto, size_t n,         ...` |
| `fx_column_place` | function | `src/flex_layout.c:824` | `fx_status fx_column_place(const double *h, const double *grow, size_t n, double gap,             ...` |
| `fx_column_place_m` | function | `src/flex_layout.c:831` | `fx_status fx_column_place_m(const double *h, const double *grow, const int *mauto,               ...` |
| `fx_cross_offset` | function | `src/flex_layout.c:892` | `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r)` |
| `fx_flex_line` | function | `src/flex_layout.c:88` | `fx_status fx_flex_line(const fx_item *items, size_t n, double avail, double gap,                 ...` |
| `fx_float_insets` | function | `src/flex_layout.c:598` | `fx_status fx_float_insets(const fx_float_rect *r, size_t n, double y, double h,                  ...` |
| `fx_float_pack` | function | `src/flex_layout.c:638` | `fx_status fx_float_pack(const double *width, const int *side, size_t n,                         d...` |
| `fx_float_pack_mq` | function | `src/flex_layout.c:660` | `fx_status fx_float_pack_mq(const double *width, const int *side,                            const...` |
| `fx_float_pack_wrap` | function | `src/flex_layout.c:643` | `fx_status fx_float_pack_wrap(const double *width, const int *side, size_t n,                     ...` |
| `fx_grid_area_hash` | function | `src/flex_layout.c:406` | `unsigned fx_grid_area_hash(const char *name)` |
| `fx_grid_area_rect` | function | `src/flex_layout.c:511` | `fx_status fx_grid_area_rect(const fx_area_map *m, unsigned name,                             int ...` |
| `fx_grid_areas_parse` | function | `src/flex_layout.c:436` | `fx_status fx_grid_areas_parse(const char *tmpl, fx_area_map *out)` |
| `fx_grid_cell` | function | `src/flex_layout.c:692` | `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col)` |
| `fx_grid_column_count` | function | `src/flex_layout.c:142` | `int fx_grid_column_count(int flow, int cols, int rows, size_t items)` |
| `fx_grid_columns` | function | `src/flex_layout.c:137` | `fx_status fx_grid_columns(double avail, size_t ncols, double gap,                           doubl...` |

Next: [SYMBOLS_p13.md](SYMBOLS_p13.md)
