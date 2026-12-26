# Symbols (page 9 of 41)
Previous: [SYMBOLS_p8.md](SYMBOLS_p8.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `CNT_MAX_INSTANCES` | macro | `include/css_counter.h:18` | `#define CNT_MAX_INSTANCES` |
| `CNT_NAME_MAX` | macro | `include/css_counter.h:19` | `#define CNT_NAME_MAX` |
| `CNT_QUOTES_MAX` | macro | `include/css_counter.h:20` | `#define CNT_QUOTES_MAX` |
| `FREEDOM_CSS_COUNTER_H` | macro | `include/css_counter.h:9` | `#define FREEDOM_CSS_COUNTER_H` |
| `cnt_decl` | struct | `include/css_counter.h:22` | `` |
| `cnt_format` | function | `include/css_counter.h:54` | `size_t cnt_format(int style, long value, char *out, size_t cap);` |
| `cnt_hash` | function | `include/css_counter.h:35` | `unsigned cnt_hash(const char *name, size_t len);` |
| `cnt_increment` | function | `include/css_counter.h:64` | `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n);` |
| `cnt_is_marker` | function | `include/css_counter.h:50` | `int cnt_is_marker(const char *s);` |
| `cnt_leave` | function | `include/css_counter.h:68` | `void cnt_leave(cnt_state *s, int depth);` |
| `cnt_parse_content` | function | `include/css_counter.h:49` | `int cnt_parse_content(const char *val, char *out, size_t cap);` |
| `cnt_parse_quotes` | function | `include/css_counter.h:44` | `int cnt_parse_quotes(const char *val, char *out, size_t cap);` |
| `cnt_quotes` | function | `include/css_counter.h:75` | `void cnt_quotes(cnt_state *s, const char *quotes, const char *lang, size_t lang_len);` |
| `cnt_reset` | function | `include/css_counter.h:63` | `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n);` |
| `cnt_resolve` | function | `include/css_counter.h:79` | `size_t cnt_resolve(cnt_state *s, const char *marker, cnt_attr_fn attr, void *ctx, char *out, size_t cap);` |
| `cnt_set` | function | `include/css_counter.h:65` | `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n);` |
| `cnt_state` | type_alias | `include/css_counter.h:55` | `typedef struct cnt_state cnt_state;` |
| `cnt_state_free` | function | `include/css_counter.h:58` | `void cnt_state_free(cnt_state *s);` |
| `cnt_state_new` | function | `include/css_counter.h:57` | `cnt_state *cnt_state_new(void);` |
| `cnt_style` | enum | `include/css_counter.h:27` | `` |
| `name` | type_alias | `include/css_counter.h:21` | `typedef struct cnt_decl { unsigned name;` |
| `written` | function | `include/css_counter.h:38` | `* written (0 for `none`) or -1 when invalid. `dflt` is the value of an entry with no * integer: 0 for reset, 1 for...` |
| `CSS_INLINE_BG_URLS` | macro | `include/css_decl.h:27` | `#define CSS_INLINE_BG_URLS` |
| `CSS_MAX_BG_URLS` | macro | `include/css_decl.h:23` | `#define CSS_MAX_BG_URLS` |
| `CSS_MAX_CONTENT_URLS` | macro | `include/css_decl.h:24` | `#define CSS_MAX_CONTENT_URLS` |
| `CSS_MAX_KEYFRAME_DECLS` | macro | `include/css_decl.h:26` | `#define CSS_MAX_KEYFRAME_DECLS` |
| `CSS_POOL_HEADROOM` | macro | `include/css_decl.h:22` | `#define CSS_POOL_HEADROOM` |
| `CSS_POOL_INIT` | macro | `include/css_decl.h:21` | `#define CSS_POOL_INIT` |
| `CSS_WIDE_PROBE_DECLS` | macro | `include/css_decl.h:34` | `#define CSS_WIDE_PROBE_DECLS` |
| `FREEDOM_CSS_DECL_H` | macro | `include/css_decl.h:2` | `#define FREEDOM_CSS_DECL_H` |
| `contiguous` | function | `include/css_decl.h:64` | `* contiguous (dx,dy,color) so expand_shadow writes them as a group. */ P_FONTFAMILY, P_TEXTTRANSFORM...` |
| `css_decl` | struct | `include/css_decl.h:272` | `` |
| `order` | function | `include/css_decl.h:49` | `* The four margin slots are contiguous in CSS shorthand order (top,right,bottom, * left);` |
| `part` | function | `include/css_decl.h:223` | `* each P_CLIP_* edge adds to its px part (the other half of a <length-percentage>). */ P_CLIP_TOP_PM...` |
| `prop` | type_alias | `include/css_decl.h:271` | `typedef struct css_decl { int prop;` |
| `CG_LEN_UNSET` | macro | `include/css_gradient.h:26` | `#define CG_LEN_UNSET` |
| `CG_NEG_END` | macro | `include/css_gradient.h:25` | `#define CG_NEG_END` |
| `CG_NEG_PM` | macro | `include/css_gradient.h:23` | `#define CG_NEG_PM` |
| `CG_NEG_PX` | macro | `include/css_gradient.h:24` | `#define CG_NEG_PX` |
| `FREEDOM_CSS_GRADIENT_H` | macro | `include/css_gradient.h:2` | `#define FREEDOM_CSS_GRADIENT_H` |
| `cg_expand_background` | function | `include/css_gradient.h:17` | `int cg_expand_background(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...` |
| `cg_expand_bg_image` | function | `include/css_gradient.h:15` | `int cg_expand_bg_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t...` |
| `cg_first_url` | function | `include/css_gradient.h:13` | `int cg_first_url(const char *val, char *out, size_t outcap);` |
| `cg_parse_linear` | function | `include/css_gradient.h:59` | `int cg_parse_linear(const char *fn, int *angle, int colors[CSS_GRAD_STOPS_MAX], int positions[CSS_GRAD_STOPS_MAX]);` |
| `cg_radial` | struct | `include/css_gradient.h:32` | `` |
| `cg_radial_len_px` | function | `include/css_gradient.h:45` | `double cg_radial_len_px(int enc, double dim);` |
| `cg_radial_shape` | enum | `include/css_gradient.h:27` | `` |
| `cg_radial_size` | enum | `include/css_gradient.h:28` | `` |
| `out` | function | `include/css_gradient.h:40` | `* Returns 1 and fills *out (defaults first) when seg is a valid prelude, 0 when seg is not * one (it is a colour...` |
| `shape` | type_alias | `include/css_gradient.h:32` | `typedef struct cg_radial { int shape;` |
| `width` | function | `include/css_gradient.h:21` | `* width (x, rx) or height (y, ry);` |
| `zero` | function | `include/css_gradient.h:49` | `* floored at a hair above zero (the spec paints the last colour for a degenerate size) and * never non-finite. Pure....` |
| `CI_COND_MAX` | macro | `include/css_import.h:20` | `#define CI_COND_MAX` |
| `CI_LM_ALL` | macro | `include/css_import.h:44` | `#define CI_LM_ALL` |
| `CI_LM_SKIP` | macro | `include/css_import.h:46` | `#define CI_LM_SKIP` |
| `CI_LM_WRAP` | macro | `include/css_import.h:45` | `#define CI_LM_WRAP` |
| `CI_MAX_DEPTH` | macro | `include/css_import.h:21` | `#define CI_MAX_DEPTH` |
| `CI_MAX_PER_PAGE` | macro | `include/css_import.h:22` | `#define CI_MAX_PER_PAGE` |
| `CI_MAX_PER_SHEET` | macro | `include/css_import.h:23` | `#define CI_MAX_PER_SHEET` |
| `CI_URL_MAX` | macro | `include/css_import.h:19` | `#define CI_URL_MAX` |
| `FREEDOM_CSS_IMPORT_H` | macro | `include/css_import.h:2` | `#define FREEDOM_CSS_IMPORT_H` |
| `ci_balanced` | function | `include/css_import.h:57` | `int ci_balanced(const char *css, size_t len);` |
| `ci_import` | struct | `include/css_import.h:25` | `` |
| `ci_link_media` | function | `include/css_import.h:53` | `int ci_link_media(const char *m, size_t len, char *out, size_t cap);` |
| `ci_scan` | function | `include/css_import.h:36` | `size_t ci_scan(const char *css, size_t len, ci_import *out, size_t cap);` |
| `ci_wrap` | function | `include/css_import.h:41` | `int ci_wrap(const ci_import *im, char *open, size_t ocap, char *close, size_t ccap);` |
| `url` | type_alias | `include/css_import.h:24` | `typedef struct ci_import { char url[CI_URL_MAX];` |
| `url` | function | `include/css_import.h:75` | `* rewritten to url("ABS"), ABS = resolve(base, ref) (spec/css_import.md, "Rebase"). * Fragment-only, schemed, empty...` |
| `zero` | function | `include/css_import.h:60` | `* outside comments and strings that would take the depth below zero (a stray closer, which * the parser folds into...` |
| `FREEDOM_CSS_INDEX_H` | macro | `include/css_index.h:12` | `#define FREEDOM_CSS_INDEX_H` |
| `cix_build` | function | `include/css_index.h:38` | `void cix_build(const css_sel *sels, size_t n, cix_index *idx);` |
| `cix_build_ptrs` | function | `include/css_index.h:41` | `void cix_build_ptrs(css_sel *const *sels, size_t n, cix_index *idx);` |
| `cix_entry` | struct | `include/css_index.h:19` | `` |
| `cix_free` | function | `include/css_index.h:44` | `void cix_free(cix_index *idx);` |
| `cix_index` | struct | `include/css_index.h:27` | `` |
| `index` | function | `include/css_index.h:48` | `* index (the caller then scans linearly). */ size_t cix_candidates(const cix_index *idx, const css_element *el...` |
| `key` | type_alias | `include/css_index.h:18` | `typedef struct cix_entry { uint64_t key;` |
| `selector` | function | `include/css_index.h:5` | `* selective simple selector (id, else first class, else tag, else universal). * cix_candidates returns, in ascending...` |
| `CL_FALLBACK_CAP_RATIO` | macro | `include/css_length.h:67` | `#define CL_FALLBACK_CAP_RATIO` |
| `CL_FALLBACK_CH_RATIO` | macro | `include/css_length.h:66` | `#define CL_FALLBACK_CH_RATIO` |
| `CL_FALLBACK_EX_RATIO` | macro | `include/css_length.h:59` | `#define CL_FALLBACK_EX_RATIO` |
| `CL_FALLBACK_IC_RATIO` | macro | `include/css_length.h:68` | `#define CL_FALLBACK_IC_RATIO` |
| `CL_INITIAL_FONT_SIZE` | macro | `include/css_length.h:39` | `#define CL_INITIAL_FONT_SIZE` |
| `CL_MAX_TOKEN` | macro | `include/css_length.h:33` | `#define CL_MAX_TOKEN` |
| `CL_NORMAL_LINE_RATIO` | macro | `include/css_length.h:47` | `#define CL_NORMAL_LINE_RATIO` |
| `FREEDOM_CSS_LENGTH_H` | macro | `include/css_length.h:2` | `#define FREEDOM_CSS_LENGTH_H` |
| `cl_cq_rewrite` | function | `include/css_length.h:280` | `size_t cl_cq_rewrite(const char *s, double w, double h, double fw, double fh, char *out, size_t cap);` |
| `cl_ctx` | struct | `include/css_length.h:93` | `` |
| `cl_has_cq_units` | function | `include/css_length.h:284` | `int cl_has_cq_units(const char *s);` |
| `cl_is_length_unit` | function | `include/css_length.h:258` | `int cl_is_length_unit(const char *unit, size_t unit_len);` |
| `cl_lp` | struct | `include/css_length.h:141` | `` |
| `cl_number` | function | `include/css_length.h:242` | `int cl_number(const char *s, double *out, const char **endp);` |
| `cl_status` | enum | `include/css_length.h:70` | `` |
| `cl_unit_font_ratio` | function | `include/css_length.h:194` | `double cl_unit_font_ratio(const char *unit, size_t unit_len);` |
| `cl_unit_is_font_relative` | function | `include/css_length.h:169` | `* cl_unit_is_font_relative() draws. */ /* * Re-fits a resolved length to a different font-size: * * used = px + em *...` |
| `font` | function | `include/css_length.h:43` | `* painter measures it per font (gui/bui_text.c);` |
| `font_size` | type_alias | `include/css_length.h:93` | `typedef struct cl_ctx { double font_size;` |
| `here` | function | `include/css_length.h:198` | `* Every input cl_resolve accepts resolves identically here (with has_pct 0);` |
| `length` | function | `include/css_length.h:218` | `* * A basis that is not a usable length (negative, zero, non-finite) contributes * nothing, but the absolute...` |
| `prelude` | function | `include/css_length.h:108` | `* correct context for a media query prelude (whose `em` is defined to use the * initial font size, never the...` |
| `px` | type_alias | `include/css_length.h:141` | `typedef struct cl_lp { double px;` |
| `CM_LAYERS` | macro | `include/css_mask.h:12` | `#define CM_LAYERS` |
| `FREEDOM_CSS_MASK_H` | macro | `include/css_mask.h:2` | `#define FREEDOM_CSS_MASK_H` |
| `cm_clip` | enum | `include/css_mask.h:15` | `` |
| `cm_comp` | enum | `include/css_mask.h:14` | `` |
| `cm_decode_layer` | function | `include/css_mask.h:36` | `void cm_decode_layer(int meta, int alphas, int poss, cm_layer *out);` |
| `cm_encode_layer` | function | `include/css_mask.h:35` | `void cm_encode_layer(const cm_layer *l, int *meta, int *alphas, int *poss);` |
| `cm_is_mask_prop` | function | `include/css_mask.h:28` | `int cm_is_mask_prop(const char *prop);` |
| `cm_layer` | struct | `include/css_mask.h:19` | `` |
| `kind` | type_alias | `include/css_mask.h:19` | `typedef struct cm_layer { int kind;` |
| `malformed` | function | `include/css_mask.h:31` | `* the value is unsupported or malformed (the caller drops the declaration). */ int cm_expand(const char *prop, const...` |
| `CMO_ANIMS` | macro | `include/css_motion.h:16` | `#define CMO_ANIMS` |
| `CMO_ANY` | macro | `include/css_motion.h:39` | `#define CMO_ANY` |
| `CMO_IDENT` | macro | `include/css_motion.h:22` | `#define CMO_IDENT` |
| `CMO_MAX_KF` | macro | `include/css_motion.h:19` | `#define CMO_MAX_KF` |
| `CMO_MAX_NODES` | macro | `include/css_motion.h:21` | `#define CMO_MAX_NODES` |
| `CMO_MAX_SPECS` | macro | `include/css_motion.h:20` | `#define CMO_MAX_SPECS` |
| `CMO_STOPS` | macro | `include/css_motion.h:18` | `#define CMO_STOPS` |
| `CMO_TEXT` | macro | `include/css_motion.h:23` | `#define CMO_TEXT` |
| `CMO_TRANS` | macro | `include/css_motion.h:17` | `#define CMO_TRANS` |
| `CMO_X_NONE` | macro | `include/css_motion.h:38` | `#define CMO_X_NONE` |
| `FREEDOM_CSS_MOTION_H` | macro | `include/css_motion.h:7` | `#define FREEDOM_CSS_MOTION_H` |
| `at` | type_alias | `include/css_motion.h:75` | `typedef struct cmo_stop { float at;` |
| `cmo_css` | struct | `include/css_motion.h:63` | `` |
| `cmo_diff` | function | `include/css_motion.h:139` | `uint32_t cmo_diff(const cmo_vals *a, const cmo_vals *b, uint32_t g);` |
| `cmo_ease` | struct | `include/css_motion.h:56` | `` |
| `cmo_ease_at` | function | `include/css_motion.h:118` | `double cmo_ease_at(const cmo_ease *e, double t);` |
| `cmo_has_anim` | function | `include/css_motion.h:122` | `int cmo_has_anim(const cmo_css *c);` |
| `cmo_hash` | function | `include/css_motion.h:103` | `uint32_t cmo_hash(const char *s, size_t n);` |
| `cmo_kf` | struct | `include/css_motion.h:83` | `` |
| `cmo_kf_add` | function | `include/css_motion.h:125` | `void cmo_kf_add(cmo_kf *kf, double at, const cmo_vals *v, const cmo_ease *e);` |
| `cmo_longhand` | function | `include/css_motion.h:106` | `int cmo_longhand(const char *prop);` |
| `cmo_mix` | function | `include/css_motion.h:137` | `void cmo_mix(cmo_vals *out, const cmo_vals *a, const cmo_vals *b, double p);` |
| `cmo_node` | struct | `include/css_motion.h:88` | `` |
| `cmo_parse_ease` | function | `include/css_motion.h:116` | `int cmo_parse_ease(const char *val, size_t n, cmo_ease *out);` |
| `cmo_set` | function | `include/css_motion.h:109` | `int cmo_set(cmo_css *c, int list, const char *val);` |
| `cmo_shorthand` | function | `include/css_motion.h:114` | `int cmo_shorthand(const char *val, int transition, char out[CMO_LISTS][CMO_TEXT]);` |
| `cmo_stop` | struct | `include/css_motion.h:76` | `` |
| `cmo_table` | struct | `include/css_motion.h:95` | `` |
| `cmo_table_add` | function | `include/css_motion.h:129` | `int cmo_table_add(cmo_table *t, int32_t node, const cmo_css *c, const cmo_vals *base, const int32_t x[CMO_NX], const...` |
| `cmo_table_copy` | function | `include/css_motion.h:131` | `int cmo_table_copy(cmo_table *dst, const cmo_table *src);` |
| `cmo_table_free` | function | `include/css_motion.h:132` | `void cmo_table_free(cmo_table *t);` |
| `cmo_table_kf` | function | `include/css_motion.h:130` | `const cmo_kf *cmo_table_kf(const cmo_table *t, uint32_t name);` |
| `cmo_table_ok` | function | `include/css_motion.h:134` | `int cmo_table_ok(const cmo_table *t);` |
| `cmo_take` | function | `include/css_motion.h:141` | `void cmo_take(cmo_vals *dst, const cmo_vals *src, uint32_t g);` |
| `cmo_text` | function | `include/css_motion.h:111` | `size_t cmo_text(const cmo_css *c, int list, char *out, size_t cap);` |
| `cmo_trans_groups` | function | `include/css_motion.h:121` | `uint32_t cmo_trans_groups(const cmo_css *c);` |
| `cmo_vals` | struct | `include/css_motion.h:48` | `` |
| `jump` | type_alias | `include/css_motion.h:55` | `typedef struct cmo_ease { uint8_t kind, jump;` |
| `mask` | type_alias | `include/css_motion.h:47` | `typedef struct cmo_vals { uint32_t mask;` |
| `n` | type_alias | `include/css_motion.h:63` | `typedef struct cmo_css { uint8_t n[CMO_LISTS];` |
| `n` | type_alias | `include/css_motion.h:82` | `typedef struct cmo_kf { uint32_t name, n;` |
| `spec` | type_alias | `include/css_motion.h:87` | `typedef struct cmo_node { int32_t node, spec;` |
| `CMQ_CONTAINER_NAMES` | macro | `include/css_mq.h:37` | `#define CMQ_CONTAINER_NAMES` |
| `CMQ_MAX_DEPTH` | macro | `include/css_mq.h:16` | `#define CMQ_MAX_DEPTH` |
| `CMQ_TOK_MAX` | macro | `include/css_mq.h:17` | `#define CMQ_TOK_MAX` |
| `FREEDOM_CSS_MQ_H` | macro | `include/css_mq.h:2` | `#define FREEDOM_CSS_MQ_H` |
| `cmq_container` | struct | `include/css_mq.h:41` | `` |
| `cmq_container_decl` | function | `include/css_mq.h:63` | `int cmq_container_decl(const char *prop, const char *val, int *type, unsigned names[CMQ_CONTAINER_NAMES], int...` |
| `cmq_container_surely` | function | `include/css_mq.h:34` | `int cmq_container_surely(const char *s, size_t len, int max_width);` |
| `cmq_env` | struct | `include/css_mq.h:19` | `` |
| `cmq_matches` | function | `include/css_mq.h:28` | `int cmq_matches(const char *s, size_t len, const cmq_env *env);` |
| `cmq_name_hash` | function | `include/css_mq.h:50` | `unsigned cmq_name_hash(const char *s, size_t n);` |
| `names` | type_alias | `include/css_mq.h:41` | `typedef struct cmq_container { unsigned names[CMQ_CONTAINER_NAMES];` |
| `width_px` | type_alias | `include/css_mq.h:18` | `typedef struct cmq_env { int width_px;` |
| `CN_MAX_DEPTH` | macro | `include/css_nest.h:18` | `#define CN_MAX_DEPTH` |
| `CN_MAX_OUT_FACTOR` | macro | `include/css_nest.h:20` | `#define CN_MAX_OUT_FACTOR` |
| `CN_MAX_SELECTORS` | macro | `include/css_nest.h:19` | `#define CN_MAX_SELECTORS` |
| `CN_OUT_SLACK` | macro | `include/css_nest.h:21` | `#define CN_OUT_SLACK` |
| `FREEDOM_CSS_NEST_H` | macro | `include/css_nest.h:10` | `#define FREEDOM_CSS_NEST_H` |
| `cn_has_nesting` | function | `include/css_nest.h:27` | `int cn_has_nesting(const char *css, size_t len);` |
| `cn_status` | enum | `include/css_nest.h:23` | `` |
| `CSEL_ATTRS_KNOWN` | macro | `include/css_select.h:264` | `#define CSEL_ATTRS_KNOWN` |
| `CSEL_FOLD_MARK` | macro | `include/css_select.h:288` | `#define CSEL_FOLD_MARK` |
| `CSEL_FOLD_PREFIX` | macro | `include/css_select.h:287` | `#define CSEL_FOLD_PREFIX` |
| `CSEL_IDENT_SCRATCH` | macro | `include/css_select.h:289` | `#define CSEL_IDENT_SCRATCH` |
| `CSEL_IS_MAX_ALT` | macro | `include/css_select.h:228` | `#define CSEL_IS_MAX_ALT` |
| `CSEL_IS_TEXT_MAX` | macro | `include/css_select.h:227` | `#define CSEL_IS_TEXT_MAX` |
| `CSEL_SUB_IS_ARG` | macro | `include/css_select.h:138` | `#define CSEL_SUB_IS_ARG(sub)` |
| `CSEL_TOP_ATTR` | macro | `include/css_select.h:95` | `#define CSEL_TOP_ATTR` |
| `CSS_MAX_CLASSES_PER_SEL` | macro | `include/css_select.h:32` | `#define CSS_MAX_CLASSES_PER_SEL` |
| `CSS_MAX_SUB_SELS` | macro | `include/css_select.h:99` | `#define CSS_MAX_SUB_SELS` |
| `CSS_SUB_MAX_ATTRS` | macro | `include/css_select.h:100` | `#define CSS_SUB_MAX_ATTRS` |
| `CSS_SUB_MAX_PSEUDOS` | macro | `include/css_select.h:101` | `#define CSS_SUB_MAX_PSEUDOS` |
| `CSS_TOK_MAX` | macro | `include/css_select.h:27` | `#define CSS_TOK_MAX` |
| `CSS_VAL_TOK_MAX` | macro | `include/css_select.h:31` | `#define CSS_VAL_TOK_MAX` |
| `FREEDOM_CSS_SELECT_H` | macro | `include/css_select.h:2` | `#define FREEDOM_CSS_SELECT_H` |
| `comb` | type_alias | `include/css_select.h:172` | `typedef struct css_sel { int comb[CSS_MAX_COMPOUNDS];` |
| `conservative` | function | `include/css_select.h:274` | `* Pure and conservative (anything unrecognised answers 1). A selector that answers 0 matches * from the element's...` |
| `csel_anc_reject` | function | `include/css_select.h:266` | `static inline int csel_anc_reject(const css_sel *sel, const css_element *el)` |
| `csel_attr_value_ok` | function | `include/css_select.h:306` | `int csel_attr_value_ok(const css_attr_match *am, const char *v);` |
| `csel_ci_eq` | function | `include/css_select.h:326` | `static inline int csel_ci_eq(const char *a, const char *b)` |
| `csel_ci_starts` | function | `include/css_select.h:335` | `static inline int csel_ci_starts(const char *a, const char *p)` |
| `csel_compact_dup` | function | `include/css_select.h:208` | `css_sel *csel_compact_dup(const css_sel *sel);` |
| `csel_compact_size` | function | `include/css_select.h:203` | `size_t csel_compact_size(int nparts);` |
| `csel_decl_end` | function | `include/css_select.h:318` | `size_t csel_decl_end(const char *s, size_t i, size_t b, int stop_brace);` |
| `csel_element_attr_bits` | function | `include/css_select.h:265` | `unsigned long long csel_element_attr_bits(const css_element *e);` |
| `csel_element_feature_bits` | function | `include/css_select.h:261` | `unsigned long long csel_element_feature_bits(const css_element *e);` |
| `csel_emit_utf8` | function | `include/css_select.h:292` | `size_t csel_emit_utf8(unsigned int cp, char *out);` |
| `csel_escape_len` | function | `include/css_select.h:296` | `size_t csel_escape_len(const char *s, size_t i, size_t b);` |
| `csel_expand_is` | function | `include/css_select.h:233` | `int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap, size_t *nout);` |
| `csel_has_matches` | function | `include/css_select.h:311` | `int csel_has_matches(const css_sel *sel, const css_pseudo_match *pm, const void *dom_node);` |
| `csel_ident_ch` | function | `include/css_select.h:363` | `static inline int csel_ident_ch(char c)` |
| `csel_ident_eq` | function | `include/css_select.h:300` | `int csel_ident_eq(const char *stored, const char *tok, size_t tlen);` |
| `csel_ident_fold` | function | `include/css_select.h:298` | `void csel_ident_fold(const char *src, size_t len, char *dst);` |
| `csel_is_alt` | struct | `include/css_select.h:229` | `` |
| `csel_is_shadow_scoped` | function | `include/css_select.h:237` | `int csel_is_shadow_scoped(const css_sel *sel);` |
| `csel_lower_ch` | function | `include/css_select.h:322` | `static inline char csel_lower_ch(char c)` |
| `csel_matches` | function | `include/css_select.h:253` | `int csel_matches(const css_sel *sel, const css_element *el, const char *target_id, int allow_pseudo_el, int...` |
| `csel_node_state` | function | `include/css_select.h:313` | `unsigned csel_node_state(const void *dom_node);` |
| `csel_parse` | function | `include/css_select.h:212` | `int csel_parse(const char *s, size_t a, size_t b, css_sel *sel);` |
| `csel_read_ident` | function | `include/css_select.h:303` | `int csel_read_ident(const char *s, size_t *ip, size_t b, char *dst, int lower);` |
| `csel_span_eq` | function | `include/css_select.h:344` | `static inline int csel_span_eq(const char *a, const char *b, size_t n, int ci)` |
| `csel_state_hit` | function | `include/css_select.h:244` | `int csel_state_hit(const css_sel *sel, unsigned bits, const css_element *el);` |
| `csel_sub_class` | function | `include/css_select.h:135` | `int csel_sub_class(const css_sub_sel *sub, int k, char *out);` |
| `csel_substr` | function | `include/css_select.h:355` | `static inline int csel_substr(const char *hay, const char *needle, int ci)` |
| `csel_unescape` | function | `include/css_select.h:294` | `void csel_unescape(char *dst, size_t cap, const char *src, size_t n);` |
| `css_attr_match` | struct | `include/css_select.h:104` | `` |
| `css_compound` | struct | `include/css_select.h:155` | `` |
| `css_pseudo_match` | struct | `include/css_select.h:143` | `` |
| `css_sel` | struct | `include/css_select.h:172` | `` |
| `css_sub_sel` | struct | `include/css_select.h:111` | `` |
| `document` | function | `include/css_select.h:240` | `* of the document (css_sel.pierces == 0) does not style it. */ int csel_in_shadow(const css_element *el);` |
| `identifier` | function | `include/css_select.h:280` | `* A selector identifier (tag, .class, #id) is read with CSS escapes decoded * (`.md\:flex` is the class "md:flex")...` |
| `kind` | type_alias | `include/css_select.h:143` | `typedef struct css_pseudo_match { int kind;` |
| `name` | type_alias | `include/css_select.h:104` | `typedef struct css_attr_match { char name[CSS_TOK_MAX];` |
| `tag` | type_alias | `include/css_select.h:110` | `typedef struct css_sub_sel { char tag[CSS_TOK_MAX];` |
| `tag` | type_alias | `include/css_select.h:155` | `typedef struct css_compound { char tag[CSS_TOK_MAX];` |
| `text` | type_alias | `include/css_select.h:229` | `typedef struct csel_is_alt { char text[CSEL_IS_TEXT_MAX];` |
| `FREEDOM_CSS_TEXT_H` | macro | `include/css_text.h:2` | `#define FREEDOM_CSS_TEXT_H` |
| `ct_emit_spacing` | function | `include/css_text.h:23` | `int ct_emit_spacing(css_decl *dst, int cap, int slot, const char *val);` |
| `ct_expand_shadow` | function | `include/css_text.h:24` | `int ct_expand_shadow(const char *val, css_decl *dst, int cap);` |
| `ct_expand_valign` | function | `include/css_text.h:14` | `int ct_expand_valign(const char *val, css_decl *dst, int cap);` |
| `ct_interp_aspect_ratio` | function | `include/css_text.h:19` | `int ct_interp_aspect_ratio(const char *v, int *num, int *den);` |
| `ct_interp_direction` | function | `include/css_text.h:20` | `int ct_interp_direction(const char *v);` |
| `ct_interp_fontfamily` | function | `include/css_text.h:10` | `int ct_interp_fontfamily(const char *v);` |
| `ct_interp_liststyle` | function | `include/css_text.h:21` | `int ct_interp_liststyle(const char *v);` |
| `ct_interp_opacity` | function | `include/css_text.h:12` | `int ct_interp_opacity(const char *v);` |
| `ct_interp_spacing` | function | `include/css_text.h:22` | `int ct_interp_spacing(const char *v, int *out);` |
| `ct_interp_tabsize` | function | `include/css_text.h:16` | `int ct_interp_tabsize(const char *v);` |
| `ct_interp_textdeco_style` | function | `include/css_text.h:17` | `int ct_interp_textdeco_style(const char *v);` |
| `ct_interp_textdeco_thickness` | function | `include/css_text.h:18` | `int ct_interp_textdeco_thickness(const char *v);` |
| `ct_interp_texttransform` | function | `include/css_text.h:11` | `int ct_interp_texttransform(const char *v);` |
| `ct_interp_valign` | function | `include/css_text.h:13` | `int ct_interp_valign(const char *v);` |
| `ct_interp_whitespace` | function | `include/css_text.h:15` | `int ct_interp_whitespace(const char *v);` |
| `FREEDOM_CSS_VALUES_H` | macro | `include/css_values.h:2` | `#define FREEDOM_CSS_VALUES_H` |
| `black` | function | `include/css_values.h:27` | `* transparent black (127 << 24) -- text that paints nothing, not an absent * value. CC_COLOR_CURRENT and -1...` |
| `cv_bg_alpha_of` | function | `include/css_values.h:15` | `int cv_bg_alpha_of(const char *v);` |
| `cv_color_ok` | function | `include/css_values.h:14` | `int cv_color_ok(int c);` |
| `cv_filter_scale` | function | `include/css_values.h:20` | `double cv_filter_scale(int pct);` |
| `cv_interp_bg` | function | `include/css_values.h:30` | `int cv_interp_bg(const char *v);` |
| `cv_interp_color` | function | `include/css_values.h:13` | `int cv_interp_color(const char *v);` |
| `cv_parse_color` | function | `include/css_values.h:12` | `int cv_parse_color(const char *v);` |
| `cv_parse_color_t7` | function | `include/css_values.h:24` | `int cv_parse_color_t7(const char *v);` |
| `CVR_CHAIN_MAX` | macro | `include/css_vars.h:45` | `#define CVR_CHAIN_MAX` |
| `CVR_MAX_DEPTH` | macro | `include/css_vars.h:22` | `#define CVR_MAX_DEPTH` |
| `CVR_MAX_ENTRIES` | macro | `include/css_vars.h:21` | `#define CVR_MAX_ENTRIES` |
| `CVR_MAX_LOOKUPS` | macro | `include/css_vars.h:26` | `#define CVR_MAX_LOOKUPS` |
| `CVR_NAME_MAX` | macro | `include/css_vars.h:19` | `#define CVR_NAME_MAX` |
| `CVR_VALUE_MAX` | macro | `include/css_vars.h:20` | `#define CVR_VALUE_MAX` |
| `FREEDOM_CSS_VARS_H` | macro | `include/css_vars.h:2` | `#define FREEDOM_CSS_VARS_H` |
| `cvr_chain` | struct | `include/css_vars.h:46` | `` |
| `cvr_collect_decls` | function | `include/css_vars.h:83` | `void cvr_collect_decls(cvr_table *t, const char *s, size_t a, size_t b);` |
| `cvr_count` | function | `include/css_vars.h:71` | `size_t cvr_count(const cvr_table *t);` |
| `cvr_ent` | struct | `include/css_vars.h:28` | `` |
| `cvr_free` | function | `include/css_vars.h:78` | `void cvr_free(cvr_table *t);` |
| `cvr_get` | function | `include/css_vars.h:69` | `const char *cvr_get(const cvr_table *t, const char *name, size_t nlen);` |
| `cvr_lookup` | function | `include/css_vars.h:96` | `const char *cvr_lookup(const cvr_scope *sc, const char *name, size_t nlen);` |
| `cvr_reset` | function | `include/css_vars.h:75` | `void cvr_reset(cvr_table *t);` |
| `cvr_scope` | struct | `include/css_vars.h:54` | `` |
| `cvr_table` | struct | `include/css_vars.h:35` | `` |
| `declaration` | function | `include/css_vars.h:91` | `* then drops the whole declaration (CSS Variables 1: invalid at computed time). */ int cvr_resolve(const char *val...` |
| `name` | function | `include/css_vars.h:62` | `* name (last declaration wins). Returns 1 when stored, 0 when dropped: a name that * is not "--" + at least one...` |
| `DR_KEY_MAX` | macro | `include/data_refs.h:15` | `#define DR_KEY_MAX` |
| `DR_MAX_BYTES` | macro | `include/data_refs.h:18` | `#define DR_MAX_BYTES` |
| `DR_MAX_ENTRIES` | macro | `include/data_refs.h:17` | `#define DR_MAX_ENTRIES` |
| `DR_MIN_LEN` | macro | `include/data_refs.h:16` | `#define DR_MIN_LEN` |
| `DR_SCHEME` | macro | `include/data_refs.h:14` | `#define DR_SCHEME` |
| `FREEDOM_DATA_REFS_H` | macro | `include/data_refs.h:2` | `#define FREEDOM_DATA_REFS_H` |
| `dr_add` | function | `include/data_refs.h:33` | `const char *dr_add(dr_table *t, const char *url, size_t len);` |
| `dr_clear` | function | `include/data_refs.h:38` | `void dr_clear(dr_table *t);` |
| `dr_entry` | struct | `include/data_refs.h:20` | `` |
| `dr_expand` | function | `include/data_refs.h:45` | `int dr_expand(const dr_table *t, const char *text, char *out, size_t cap);` |
| `dr_find` | function | `include/data_refs.h:36` | `const char *dr_find(const dr_table *t, const char *ref);` |
| `dr_is_ref` | function | `include/data_refs.h:37` | `int dr_is_ref(const char *s);` |
| `dr_lift` | function | `include/data_refs.h:42` | `char *dr_lift(dr_table *t, const char *css, size_t len, size_t *outlen);` |
| `dr_table` | struct | `include/data_refs.h:26` | `` |
| `key` | type_alias | `include/data_refs.h:19` | `typedef struct dr_entry { char key[DR_KEY_MAX];` |
| `DU_MAX_ENCODED_LEN` | macro | `include/data_url.h:43` | `#define DU_MAX_ENCODED_LEN` |
| `FREEDOM_DATA_URL_H` | macro | `include/data_url.h:2` | `#define FREEDOM_DATA_URL_H` |
| `allocation` | function | `include/data_url.h:21` | `* * du_base64_payload does no allocation (it only slices the caller's url string);` |
| `closed` | function | `include/data_url.h:65` | `* 4 fails closed (DU_ERR_BAD_BASE64) -- never decodes a partial prefix. * b64/out/out_len == NULL (with b64_len !=...` |
| `du_is_data_url` | function | `include/data_url.h:46` | `int du_is_data_url(const char *url);` |
| `du_status` | enum | `include/data_url.h:27` | `` |
| `worker` | function | `include/data_url.h:59` | `* the confined worker (du_decode). */ du_status du_shape_ok(const char *url);` |
| `DBG_CMD_MAX` | macro | `include/dbg_core.h:21` | `#define DBG_CMD_MAX` |
| `DBG_FILE_MAX` | macro | `include/dbg_core.h:17` | `#define DBG_FILE_MAX` |
| `DBG_LINE_MAX` | macro | `include/dbg_core.h:18` | `#define DBG_LINE_MAX` |
| `DBG_MAX_BREAKS` | macro | `include/dbg_core.h:16` | `#define DBG_MAX_BREAKS` |
| `DBG_STATE_MAX` | macro | `include/dbg_core.h:20` | `#define DBG_STATE_MAX` |
| `DBG_TEXT_MAX` | macro | `include/dbg_core.h:19` | `#define DBG_TEXT_MAX` |
| `FREEDOM_DBG_CORE_H` | macro | `include/dbg_core.h:2` | `#define FREEDOM_DBG_CORE_H` |
| `at` | type_alias | `include/dbg_core.h:28` | `typedef struct dbg_breaks { dbg_break at[DBG_MAX_BREAKS];` |
| `breaks` | type_alias | `include/dbg_core.h:51` | `typedef struct dbg_stepper { dbg_breaks breaks;` |
| `dbg_break` | struct | `include/dbg_core.h:23` | `` |
| `dbg_breaks` | struct | `include/dbg_core.h:29` | `` |
| `dbg_breaks_free` | function | `include/dbg_core.h:34` | `void dbg_breaks_free(dbg_breaks *b);` |
| `dbg_breaks_has` | function | `include/dbg_core.h:36` | `int dbg_breaks_has(const dbg_breaks *b, const char *file, size_t flen, int line);` |
| `dbg_breaks_read` | function | `include/dbg_core.h:42` | `int dbg_breaks_read(dbg_breaks *b, const char *text, size_t n);` |
| `dbg_breaks_toggle` | function | `include/dbg_core.h:38` | `int dbg_breaks_toggle(dbg_breaks *b, const char *file, size_t flen, int line);` |
| `dbg_breaks_write` | function | `include/dbg_core.h:40` | `size_t dbg_breaks_write(const dbg_breaks *b, char *out, size_t cap);` |
| `dbg_go` | function | `include/dbg_core.h:65` | `void dbg_go(dbg_stepper *s, int cmd, const dbg_place *at);` |
| `dbg_needs_depth` | function | `include/dbg_core.h:60` | `int dbg_needs_depth(const dbg_stepper *s);` |
| `dbg_place` | struct | `include/dbg_core.h:50` | `` |
| `dbg_stepper` | struct | `include/dbg_core.h:52` | `` |
| `dbg_why` | enum | `include/dbg_core.h:48` | `` |
| `file` | type_alias | `include/dbg_core.h:49` | `typedef struct dbg_place { uint32_t file;` |
| `task` | function | `include/dbg_core.h:62` | `* another task (an event, a timer) runs. */ dbg_why dbg_stmt(dbg_stepper *s, const dbg_place *at, int...` |
| `FREEDOM_DISK_STORE_H` | macro | `include/disk_store.h:2` | `#define FREEDOM_DISK_STORE_H` |
| `ds_free` | function | `include/disk_store.h:47` | `void ds_free(uint8_t *buf, size_t len);` |
| `ds_status` | enum | `include/disk_store.h:25` | `` |
| `DNR_MAX_DOMAIN_ENTRIES` | macro | `include/dnr.h:20` | `#define DNR_MAX_DOMAIN_ENTRIES` |
| `DNR_MAX_EXT_PATH` | macro | `include/dnr.h:21` | `#define DNR_MAX_EXT_PATH` |
| `DNR_MAX_FILTER` | macro | `include/dnr.h:19` | `#define DNR_MAX_FILTER` |
| `DNR_MAX_RULES` | macro | `include/dnr.h:18` | `#define DNR_MAX_RULES` |
| `FREEDOM_DNR_H` | macro | `include/dnr.h:2` | `#define FREEDOM_DNR_H` |
| `dnr_engine` | type_alias | `include/dnr.h:31` | `typedef struct dnr_engine dnr_engine;` |
| `dnr_finish` | function | `include/dnr.h:64` | `int dnr_finish(dnr_engine *e);` |
| `dnr_free` | function | `include/dnr.h:93` | `void dnr_free(dnr_engine *e);` |
| `dnr_header_ops` | function | `include/dnr.h:75` | `size_t dnr_header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx, char...` |
| `dnr_header_ops_slow` | function | `include/dnr.h:77` | `size_t dnr_header_ops_slow(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx...` |
| `dnr_new` | function | `include/dnr.h:55` | `dnr_engine *dnr_new(void);` |
| `dnr_redirect_paths` | function | `include/dnr.h:82` | `size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap);` |
| `dnr_request` | struct | `include/dnr.h:37` | `` |
| `dnr_result` | struct | `include/dnr.h:48` | `` |
| `dnr_rule_count` | function | `include/dnr.h:66` | `size_t dnr_rule_count(const dnr_engine *e);` |
| `dnr_type_from_name` | function | `include/dnr.h:91` | `int dnr_type_from_name(const char *name);` |
| `dnr_url_filter_match` | function | `include/dnr.h:88` | `int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url);` |
| `exceeded` | function | `include/dnr.h:60` | `* file is not a JSON array or a bound would be exceeded (nothing of it is kept then). */ long...` |
| `verdict` | type_alias | `include/dnr.h:47` | `typedef struct dnr_result { dnr_verdict verdict;` |
| `DRD_MAX_PLAN` | macro | `include/dnr_redirect.h:20` | `#define DRD_MAX_PLAN` |
| `DRD_MAX_URL` | macro | `include/dnr_redirect.h:19` | `#define DRD_MAX_URL` |
| `FREEDOM_DNR_REDIRECT_H` | macro | `include/dnr_redirect.h:2` | `#define FREEDOM_DNR_REDIRECT_H` |
| `drd_apply` | function | `include/dnr_redirect.h:31` | `int drd_apply(drd_kind kind, const char *plan, const drx *re, const char *url, char *out, size_t cap);` |
| `drd_parse` | function | `include/dnr_redirect.h:27` | `int drd_parse(const jsl_doc *d, int node, const drx *re, drd_kind *kind, char *plan, size_t cap);` |
| `DRX_CAPS` | macro | `include/dnr_regex.h:20` | `#define DRX_CAPS` |
| `DRX_MAX_DEPTH` | macro | `include/dnr_regex.h:18` | `#define DRX_MAX_DEPTH` |
| `DRX_MAX_PATTERN` | macro | `include/dnr_regex.h:16` | `#define DRX_MAX_PATTERN` |
| `DRX_MAX_PROG` | macro | `include/dnr_regex.h:17` | `#define DRX_MAX_PROG` |
| `DRX_MAX_REPEAT` | macro | `include/dnr_regex.h:19` | `#define DRX_MAX_REPEAT` |
| `DRX_NONE` | macro | `include/dnr_regex.h:21` | `#define DRX_NONE` |
| `FREEDOM_DNR_REGEX_H` | macro | `include/dnr_regex.h:2` | `#define FREEDOM_DNR_REGEX_H` |
| `drx` | type_alias | `include/dnr_regex.h:28` | `typedef struct drx drx;` |
| `drx_free` | function | `include/dnr_regex.h:52` | `void drx_free(drx *r);` |
| `drx_groups` | function | `include/dnr_regex.h:38` | `int drx_groups(const drx *r);` |
| `drx_match` | function | `include/dnr_regex.h:42` | `int drx_match(const drx *r, const char *text, size_t len, size_t cap[DRX_CAPS]);` |
| `drx_search` | function | `include/dnr_regex.h:45` | `int drx_search(const drx *r, const char *text, size_t len);` |
| `drx_search_slow` | function | `include/dnr_regex.h:50` | `int drx_search_slow(const drx *r, const char *text, size_t len, size_t *at);` |
| `drx_status` | enum | `include/dnr_regex.h:23` | `` |
| `DT_SCAN_MAX` | macro | `include/doc_title.h:14` | `#define DT_SCAN_MAX` |
| `FREEDOM_DOC_TITLE_H` | macro | `include/doc_title.h:5` | `#define FREEDOM_DOC_TITLE_H` |
| `dt_scan` | function | `include/doc_title.h:20` | `int dt_scan(const char *html, size_t len, char *out, size_t cap);` |
| `DOM` | function | `include/dom.h:190` | `* DOM (a <canvas>'s pixels, spec/js_canvas.md 3), so the next derivation must not be skipped. */ void...` |
| `DOM_KIND_COMMENT` | macro | `include/dom.h:276` | `#define DOM_KIND_COMMENT` |
| `DOM_KIND_ELEMENT` | macro | `include/dom.h:274` | `#define DOM_KIND_ELEMENT` |
| `DOM_KIND_NONE` | macro | `include/dom.h:273` | `#define DOM_KIND_NONE` |
| `DOM_KIND_TEXT` | macro | `include/dom.h:275` | `#define DOM_KIND_TEXT` |
| `DOM_MAX_HANDLES` | macro | `include/dom.h:279` | `#define DOM_MAX_HANDLES` |
| `DOM_NODE_NONE` | macro | `include/dom.h:37` | `#define DOM_NODE_NONE` |
| `DOM_NODE_PAGE` | macro | `include/dom.h:39` | `#define DOM_NODE_PAGE` |
| `FREEDOM_DOM_H` | macro | `include/dom.h:2` | `#define FREEDOM_DOM_H` |
| `count` | function | `include/dom.h:72` | `* match count (which may exceed cap, so the caller can size a buffer). */ /* getElementsByTagName: the elements IN...` |
| `cycle` | function | `include/dom.h:230` | `* Rejects a cycle (child being an ancestor of parent). Invalid handle / self / cycle * => DOM_ERR_NULL_ARG. */...` |
| `document` | function | `include/dom.h:167` | `* repeated reads never grow the document (spec/dom.md 12). Copy it to keep it. */ const char...` |
| `dom_attribute_names` | function | `include/dom.h:161` | `size_t dom_attribute_names(const dom_index *idx, dom_node_id node, const char **names, size_t *lens, size_t cap);` |
| `dom_document_position` | function | `include/dom.h:130` | `size_t dom_document_position(const dom_index *idx, dom_node_id node);` |
| `dom_document_title` | function | `include/dom.h:171` | `const char *dom_document_title(const dom_index *idx, size_t *len);` |
| `dom_free` | function | `include/dom.h:50` | `void dom_free(dom_index *idx);` |
| `dom_get_attribute` | function | `include/dom.h:154` | `const char *dom_get_attribute(const dom_index *idx, dom_node_id node, const char *name, size_t *len);` |
| `dom_get_by_class` | function | `include/dom.h:79` | `size_t dom_get_by_class(const dom_index *idx, const char *cls, dom_node_id *out, size_t cap);` |
| `dom_get_by_tag` | function | `include/dom.h:77` | `size_t dom_get_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap);` |
| `dom_in_shadow_tree` | function | `include/dom.h:117` | `int dom_in_shadow_tree(const dom_index *idx, dom_node_id node);` |
| `dom_index` | type_alias | `include/dom.h:42` | `typedef struct dom_index dom_index;` |
| `dom_is_connected` | function | `include/dom.h:69` | `int dom_is_connected(const dom_index *idx, dom_node_id node);` |
| `dom_is_shadow_top` | function | `include/dom.h:205` | `int dom_is_shadow_top(const dom_index *idx, dom_node_id node);` |
| `dom_matches` | function | `include/dom.h:120` | `int dom_matches(const dom_index *idx, dom_node_id node, const char *selector);` |
| `dom_node_count` | function | `include/dom.h:53` | `size_t dom_node_count(const dom_index *idx);` |
| `dom_node_id` | type_alias | `include/dom.h:34` | `typedef uint32_t dom_node_id;` |
| `dom_node_kind` | function | `include/dom.h:282` | `int dom_node_kind(const dom_index *idx, dom_node_id node);` |
| `dom_ns` | enum | `include/dom.h:148` | `` |
| `dom_place` | enum | `include/dom.h:248` | `` |
| `dom_precedes` | function | `include/dom.h:133` | `int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b);` |
| `dom_quirks` | function | `include/dom.h:187` | `int dom_quirks(const dom_index *idx);` |
| `dom_set_focus` | function | `include/dom.h:200` | `void dom_set_focus(dom_index *idx, dom_node_id node, int visible);` |
| `dom_set_shadow_top` | function | `include/dom.h:204` | `void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on);` |
| `dom_set_sheet_off` | function | `include/dom.h:195` | `void dom_set_sheet_off(dom_index *idx, dom_node_id node, int off);` |
| `dom_sheet_off` | function | `include/dom.h:196` | `int dom_sheet_off(const dom_index *idx, dom_node_id node);` |
| `dom_status` | enum | `include/dom.h:26` | `` |
| `dom_tag_name` | function | `include/dom.h:151` | `const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len);` |
| `dom_tree_child_count` | function | `include/dom.h:297` | `uint32_t dom_tree_child_count(dom_index *idx, dom_node_id node, int elements);` |
| `dom_tree_query_selector_all` | function | `include/dom.h:113` | `size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root, const char *selector, dom_node_id *out...` |
| `dom_tree_text_content` | function | `include/dom.h:299` | `const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len);` |
| `element` | function | `include/dom.h:110` | `* every custom element (Reddit's login sent each field twice). The engine's own walks keep the * piercing variants...` |
| `index` | function | `include/dom.h:308` | `* stays valid in the index (not freed). Invalid handle / not-a-child => DOM_ERR_NULL_ARG. */ dom_status...` |
| `length` | function | `include/dom.h:333` | `* length (no children => an owned empty string). Uses a chain of fixed-size * blocks internally so there is no hard...` |
| `parent` | function | `include/dom.h:257` | `* child of parent (for the *_REF places) or an invalid handle => DOM_ERR_NULL_ARG. */ dom_status...` |
| `process` | function | `include/dom.h:340` | `* modules in the same process (style resolution). NULL for a bad or non-element * handle. Valid until the next...` |
| `sight` | function | `include/dom.h:345` | `* first sight (an innerHTML subtree has no handles until something asks). Registration * is not a tree change...` |
| `tree` | function | `include/dom.h:61` | `* tree (the index only grows, so a node a script removed is still registered and must not be * found);` |
| `valid` | function | `include/dom.h:176` | `* detached node stays valid (it just becomes unreachable from the root and is no * longer rendered). These never...` |
| `DD_FIELD_MAX` | macro | `include/dom_debug.h:28` | `#define DD_FIELD_MAX` |
| `FREEDOM_DOM_DEBUG_H` | macro | `include/dom_debug.h:2` | `#define FREEDOM_DOM_DEBUG_H` |
| `dd_format` | function | `include/dom_debug.h:36` | `size_t dd_format(const rd_doc *doc, char *out, size_t cap);` |
| `dd_format_css` | function | `include/dom_debug.h:41` | `size_t dd_format_css(const rd_doc *doc, char *out, size_t cap);` |
| `DL_ERR_OVERFLOW` | function | `include/download.h:81` | `* DL_ERR_OVERFLOW (out left empty). url/content_disposition NULL => absent. */ dl_status dl_pick_name(const char...` |
| `DL_FALLBACK_NAME` | macro | `include/download.h:30` | `#define DL_FALLBACK_NAME` |
| `DL_MAX_BYTES` | macro | `include/download.h:31` | `#define DL_MAX_BYTES` |
| `DL_NAME_MAX` | macro | `include/download.h:29` | `#define DL_NAME_MAX` |
| `FREEDOM_DOWNLOAD_H` | macro | `include/download.h:2` | `#define FREEDOM_DOWNLOAD_H` |
| `basename` | function | `include/download.h:86` | `* sanitized basename (a name still containing '/' is rejected => DL_ERR_OVERFLOW, * so the path can never escape...` |
| `dl_image_page` | function | `include/download.h:59` | `char *dl_image_page(const char *body, size_t len, const char *content_type, const char *path, size_t *out_len);` |
| `dl_is_image_page` | function | `include/download.h:64` | `int dl_is_image_page(const char *html, size_t len);` |
| `dl_is_text` | function | `include/download.h:47` | `int dl_is_text(const char *content_type);` |
| `dl_is_text_path` | function | `include/download.h:50` | `int dl_is_text_path(const char *path);` |
| `dl_original` | function | `include/download.h:68` | `char *dl_original(const char *html, size_t len, char *type, size_t type_cap, size_t *out_len);` |
| `dl_should_download` | function | `include/download.h:43` | `int dl_should_download(const char *content_type, const char *content_disposition);` |
| `dl_status` | enum | `include/download.h:33` | `` |
| `dl_text_page` | function | `include/download.h:54` | `char *dl_text_page(const char *body, size_t len, const char *title, size_t *out_len);` |
| `literal` | function | `include/download.h:72` | `* a static string literal (never freed). */ const char *dl_ext_for_type(const char *content_type);` |
| `EK_MAX_BYTES` | macro | `include/exact_key.h:15` | `#define EK_MAX_BYTES` |
| `FREEDOM_EXACT_KEY_H` | macro | `include/exact_key.h:2` | `#define FREEDOM_EXACT_KEY_H` |
| `ek_equal` | function | `include/exact_key.h:34` | `int ek_equal(const ek_key *a, const ek_key *b);` |
| `ek_free` | function | `include/exact_key.h:40` | `void ek_free(ek_key *k);` |
| `ek_init` | function | `include/exact_key.h:24` | `void ek_init(ek_key *k);` |
| `ek_key` | struct | `include/exact_key.h:17` | `` |
| `ek_put` | function | `include/exact_key.h:31` | `void ek_put(ek_key *k, const void *p, size_t len);` |
| `ek_reset` | function | `include/exact_key.h:27` | `void ek_reset(ek_key *k);` |
| `ek_swap` | function | `include/exact_key.h:37` | `void ek_swap(ek_key *a, ek_key *b);` |
| `FREEDOM_EXT_ACTION_H` | macro | `include/ext_action.h:6` | `#define FREEDOM_EXT_ACTION_H` |
| `XC_BADGE_MAX` | macro | `include/ext_action.h:16` | `#define XC_BADGE_MAX` |
| `XC_ICON_MAX` | macro | `include/ext_action.h:14` | `#define XC_ICON_MAX` |
| `XC_ICON_PX` | macro | `include/ext_action.h:13` | `#define XC_ICON_PX` |
| `XC_MAX_TABS` | macro | `include/ext_action.h:17` | `#define XC_MAX_TABS` |
| `XC_TITLE_MAX` | macro | `include/ext_action.h:15` | `#define XC_TITLE_MAX` |
| `xc_action` | type_alias | `include/ext_action.h:18` | `typedef struct xc_action xc_action;` |
| `xc_call` | function | `include/ext_action.h:43` | `int xc_call(xc_action *a, const char *what, const jsl_doc *d, int args, char **json, int *changed, const char **why);` |
| `xc_call_tab` | function | `include/ext_action.h:39` | `uint32_t xc_call_tab(const char *what, const jsl_doc *d, int args);` |
| `xc_free` | function | `include/ext_action.h:36` | `void xc_free(xc_action *a);` |
| `xc_new` | function | `include/ext_action.h:35` | `xc_action *xc_new(const jsl_doc *d, int root);` |
| `xc_tab_load` | function | `include/ext_action.h:49` | `void xc_tab_load(xc_action *a, uint32_t tab);` |
| `xc_tab_reset` | function | `include/ext_action.h:53` | `int xc_tab_reset(xc_action *a, uint32_t tab, int gone);` |
| `xc_view` | struct | `include/ext_action.h:22` | `` |
| `xc_view_of` | function | `include/ext_action.h:46` | `void xc_view_of(const xc_action *a, uint32_t tab, xc_view *out);` |
| `FREEDOM_EXT_API_H` | macro | `include/ext_api.h:8` | `#define FREEDOM_EXT_API_H` |
| `NULL` | function | `include/ext_api.h:160` | `* NULL (gone, disabled). *kept: the change must be stored (xa_storage_dump). */ char *xa_menu_clicked(xa_state *s...` |
| `XA_CALLER_BG` | macro | `include/ext_api.h:101` | `#define XA_CALLER_BG` |
| `XA_MAX_AREA` | macro | `include/ext_api.h:17` | `#define XA_MAX_AREA` |
| `XA_MAX_CALL` | macro | `include/ext_api.h:22` | `#define XA_MAX_CALL` |
| `XA_MAX_EXTS` | macro | `include/ext_api.h:16` | `#define XA_MAX_EXTS` |
| `XA_MAX_FILES` | macro | `include/ext_api.h:24` | `#define XA_MAX_FILES` |
| `XA_MAX_FRAMES` | macro | `include/ext_api.h:85` | `#define XA_MAX_FRAMES` |
| `XA_MAX_INJECT` | macro | `include/ext_api.h:25` | `#define XA_MAX_INJECT` |
| `XA_MAX_KEYS` | macro | `include/ext_api.h:18` | `#define XA_MAX_KEYS` |
| `XA_MAX_REGEX_RULES` | macro | `include/ext_api.h:21` | `#define XA_MAX_REGEX_RULES` |
| `XA_MAX_RULES` | macro | `include/ext_api.h:20` | `#define XA_MAX_RULES` |
| `XA_MAX_SCRIPTS` | macro | `include/ext_api.h:19` | `#define XA_MAX_SCRIPTS` |
| `XA_MAX_TABS` | macro | `include/ext_api.h:86` | `#define XA_MAX_TABS` |
| `XA_MAX_TARGETS` | macro | `include/ext_api.h:23` | `#define XA_MAX_TARGETS` |
| `XA_VERSION_MAX` | macro | `include/ext_api.h:84` | `#define XA_VERSION_MAX` |
| `id` | type_alias | `include/ext_api.h:71` | `typedef struct xa_frame { uint32_t id;` |
| `id` | type_alias | `include/ext_api.h:72` | `typedef struct xa_tab { uint32_t id;` |
| `res` | function | `include/ext_api.h:109` | `* the flags in *res (its json is moved into the reply: nothing to free in res). Anything that is * not a call...` |
| `rules` | function | `include/ext_api.h:130` | `* and *rules its dynamic then session rules (JSON array), both malloc'd. 0, or -1 (none set). */ /* The persistent...` |
| `xa_action_clicked` | function | `include/ext_api.h:154` | `char *xa_action_clicked(const xa_state *s, uint16_t ext, uint32_t id, size_t *len);` |
| `xa_action_view` | function | `include/ext_api.h:150` | `void xa_action_view(const xa_state *s, uint16_t ext, uint32_t tab, xc_view *out);` |
| `xa_add_ext` | function | `include/ext_api.h:92` | `int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len);` |
| `xa_call` | function | `include/ext_api.h:96` | `int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out);` |
| `xa_frame` | struct | `include/ext_api.h:71` | `` |
| `xa_free` | function | `include/ext_api.h:89` | `void xa_free(xa_state *s);` |
| `xa_grant_active_tab` | function | `include/ext_api.h:167` | `int xa_grant_active_tab(xa_state *s, uint16_t ext, uint32_t id);` |
| `xa_inject_message` | function | `include/ext_api.h:122` | `char *xa_inject_message(const xa_result *r, uint64_t id, const char *text, size_t len, const char *meta, size_t...` |
| `xa_may_inject` | function | `include/ext_api.h:117` | `int xa_may_inject(const xa_state *s, uint16_t ext, uint32_t uid);` |
| `xa_menu_rows` | function | `include/ext_api.h:157` | `size_t xa_menu_rows(const xa_state *s, uint16_t ext, const xu_ctx *c, xu_row *rows, size_t cap);` |
| `xa_net_state` | function | `include/ext_api.h:169` | `int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size_t *rules_len);` |
| `xa_new` | function | `include/ext_api.h:88` | `xa_state *xa_new(void);` |
| `xa_result` | struct | `include/ext_api.h:29` | `` |
| `xa_result_free` | function | `include/ext_api.h:97` | `void xa_result_free(xa_result *r);` |
| `xa_scripts_manifest` | function | `include/ext_api.h:127` | `char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len);` |
| `xa_set_caller` | function | `include/ext_api.h:102` | `void xa_set_caller(xa_state *s, uint32_t tab);` |
| `xa_set_next_tab` | function | `include/ext_api.h:105` | `void xa_set_next_tab(xa_state *s, uint32_t id);` |
| `xa_set_tabs` | function | `include/ext_api.h:143` | `int xa_set_tabs(xa_state *s, const xa_tab *tabs, size_t n);` |
| `xa_state` | type_alias | `include/ext_api.h:26` | `typedef struct xa_state xa_state;` |
| `xa_storage_restore` | function | `include/ext_api.h:139` | `int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len);` |

Next: [SYMBOLS_p10.md](SYMBOLS_p10.md)
