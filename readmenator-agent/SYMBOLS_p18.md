# Symbols (page 18 of 41)
Previous: [SYMBOLS_p17.md](SYMBOLS_p17.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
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
| `cl_resolve_lp` | function | `src/css_length.c:397` | `cl_status cl_resolve_lp(const char *value, const cl_ctx *ctx, cl_lp *out)` |
| `cl_root_font_size` | function | `src/css_length.c:60` | `static double cl_root_font_size(const cl_ctx *ctx)` |
| `cl_unit_eq` | function | `src/css_length.c:30` | `static int cl_unit_eq(const char *unit, size_t len, const char *lit)` |
| `cl_unit_is_font_relative` | function | `src/css_length.c:174` | `int cl_unit_is_font_relative(const char *unit, size_t unit_len)` |
| `cl_unit_scale` | function | `src/css_length.c:117` | `cl_status cl_unit_scale(const char *unit, size_t unit_len,                         const cl_ctx *...` |
| `cl_viewport_scale` | function | `src/css_length.c:80` | `static int cl_viewport_scale(const char *u, size_t len, const cl_ctx *ctx, double *per)` |
| `cq_format_px` | function | `src/css_length.c:431` | `static size_t cq_format_px(double v, char *buf)` |
| `cq_ident_ch` | function | `src/css_length.c:410` | `static int cq_ident_ch(char c)` |
| `cq_scan` | function | `src/css_length.c:458` | `static size_t cq_scan(const char *s, double w, double h, char *out, size_t cap, int *found)` |
| `cq_unit` | function | `src/css_length.c:417` | `static int cq_unit(const char *s, size_t n)` |
| `know` | function | `src/css_length.c:7` | `* this module cannot know (real font metrics, the viewport) arrives through  * cl_ctx rather than...` |
| `CM_MAX_TOKS` | macro | `src/css_mask.c:11` | `#define CM_MAX_TOKS` |
| `CM_TOK_MAX` | macro | `src/css_mask.c:10` | `#define CM_TOK_MAX` |
| `clip_word` | function | `src/css_mask.c:106` | `static int clip_word(const char *t)` |
| `cm_decode_layer` | function | `src/css_mask.c:47` | `void cm_decode_layer(int meta, int alphas, int poss, cm_layer *out)` |
| `cm_encode_layer` | function | `src/css_mask.c:26` | `void cm_encode_layer(const cm_layer *l, int *meta, int *alphas, int *poss)` |
| `cm_expand` | function | `src/css_mask.c:206` | `int cm_expand(const char *prop, const char *val, css_decl *dst, int cap, int webkit_vocab)` |
| `cm_is_mask_prop` | function | `src/css_mask.c:19` | `int cm_is_mask_prop(const char *prop)` |
| `composite_word` | function | `src/css_mask.c:92` | `static int composite_word(const char *t, int webkit)` |
| `emit_layers` | function | `src/css_mask.c:137` | `static int emit_layers(css_decl *dst, int cap, int shorthand, const char *val)` |
| `ieq` | function | `src/css_mask.c:13` | `static int ieq(const char *a, const char *b)` |
| `image_layer` | function | `src/css_mask.c:114` | `static int image_layer(const char *tok, cm_layer *l)` |
| `split` | function | `src/css_mask.c:65` | `static int split(const char *s, int comma, char (*out)[CM_TOK_MAX], int max)` |
| `CMO_MAX_MS` | macro | `src/css_motion.c:10` | `#define CMO_MAX_MS` |
| `X` | macro | `src/css_motion.c:167` | `#define X(p)` |
| `X4` | macro | `src/css_motion.c:168` | `#define X4(p)` |
| `append` | function | `src/css_motion.c:247` | `static int append(char *out, int first, const char *a, size_t n)` |
| `bez` | function | `src/css_motion.c:120` | `static double bez(double a, double b, double t)` |
| `blank` | function | `src/css_motion.c:21` | `static int blank(char c)` |
| `cmo_diff` | function | `src/css_motion.c:363` | `uint32_t cmo_diff(const cmo_vals *a, const cmo_vals *b, uint32_t g)` |
| `cmo_ease_at` | function | `src/css_motion.c:125` | `double cmo_ease_at(const cmo_ease *e, double t)` |
| `cmo_has_anim` | function | `src/css_motion.c:342` | `int cmo_has_anim(const cmo_css *c)` |
| `cmo_hash` | function | `src/css_motion.c:15` | `uint32_t cmo_hash(const char *s, size_t n)` |
| `cmo_kf_add` | function | `src/css_motion.c:371` | `void cmo_kf_add(cmo_kf *kf, double at, const cmo_vals *v, const cmo_ease *e)` |
| `cmo_longhand` | function | `src/css_motion.c:149` | `int cmo_longhand(const char *p)` |
| `cmo_mix` | function | `src/css_motion.c:356` | `void cmo_mix(cmo_vals *o, const cmo_vals *a, const cmo_vals *b, double p)` |
| `cmo_parse_ease` | function | `src/css_motion.c:79` | `int cmo_parse_ease(const char *a, size_t n, cmo_ease *out)` |
| `cmo_set` | function | `src/css_motion.c:229` | `int cmo_set(cmo_css *c, int list, const char *val)` |
| `cmo_shorthand` | function | `src/css_motion.c:256` | `int cmo_shorthand(const char *val, int transition, char out[CMO_LISTS][CMO_TEXT])` |
| `cmo_table_add` | function | `src/css_motion.c:405` | `int cmo_table_add(cmo_table *t, int32_t node, const cmo_css *c, const cmo_vals *base, const int32...` |
| `cmo_table_copy` | function | `src/css_motion.c:437` | `int cmo_table_copy(cmo_table *d, const cmo_table *s)` |
| `cmo_table_free` | function | `src/css_motion.c:448` | `void cmo_table_free(cmo_table *t)` |
| `cmo_table_kf` | function | `src/css_motion.c:400` | `const cmo_kf *cmo_table_kf(const cmo_table *t, uint32_t name)` |
| `cmo_table_ok` | function | `src/css_motion.c:467` | `int cmo_table_ok(const cmo_table *t)` |
| `cmo_take` | function | `src/css_motion.c:349` | `void cmo_take(cmo_vals *d, const cmo_vals *s, uint32_t g)` |
| `cmo_text` | function | `src/css_motion.c:307` | `size_t cmo_text(const cmo_css *c, int list, char *out, size_t cap)` |
| `cmo_trans_groups` | function | `src/css_motion.c:333` | `uint32_t cmo_trans_groups(const cmo_css *c)` |
| `dup_of` | function | `src/css_motion.c:429` | `static void *dup_of(const void *p, size_t n, size_t size, int *bad)` |
| `ease_ok` | function | `src/css_motion.c:456` | `static int ease_ok(const cmo_ease *e)` |
| `ease_text` | function | `src/css_motion.c:298` | `static int ease_text(const cmo_ease *e, char *o, size_t cap)` |
| `group_of` | function | `src/css_motion.c:166` | `static uint32_t group_of(const char *a, size_t n)` |
| `ident` | function | `src/css_motion.c:157` | `static int ident(const char *a, size_t n)` |
| `is` | function | `src/css_motion.c:47` | `static int is(const char *a, size_t n, const char *w)` |
| `item` | function | `src/css_motion.c:194` | `static int item(cmo_css *c, int list, int i, const char *a, size_t n)` |
| `keep` | function | `src/css_motion.c:188` | `static void keep(char dst[CMO_IDENT], const char *a, size_t n)` |
| `num` | function | `src/css_motion.c:54` | `static int num(const char *a, size_t n, double *out, const char **rest)` |
| `room` | function | `src/css_motion.c:388` | `static int room(void **p, size_t *cap, size_t n, size_t max, size_t size)` |
| `time_ms` | function | `src/css_motion.c:67` | `static int time_ms(const char *a, size_t n, double *out)` |
| `vals_ok` | function | `src/css_motion.c:461` | `static int vals_ok(const cmo_vals *v)` |
| `word` | function | `src/css_motion.c:49` | `static int word(const char *a, size_t n, const char *const *w, int nw)` |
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
| `at_is_group` | function | `src/css_nest.c:160` | `static int at_is_group(const char *nm)` |
| `at_name` | function | `src/css_nest.c:148` | `static void at_name(const char *s, size_t a, size_t b, char *nm, size_t cap)` |
| `block_end` | function | `src/css_nest.c:62` | `static size_t block_end(const char *s, size_t i, size_t n)` |
| `cn_flatten` | function | `src/css_nest.c:378` | `cn_status cn_flatten(const char *css, size_t len, char **out, size_t *out_len)` |
| `cn_has_nesting` | function | `src/css_nest.c:422` | `int cn_has_nesting(const char *css, size_t len)` |
| `cn_item` | struct | `src/css_nest.c:108` | `` |
| `cn_out` | struct | `src/css_nest.c:13` | `` |
| `cn_sels` | struct | `src/css_nest.c:170` | `` |
| `dup_span` | function | `src/css_nest.c:206` | `static char *dup_span(const char *s, size_t n)` |
| `escaped_at` | function | `src/css_nest.c:76` | `static int escaped_at(const char *s, size_t a, size_t i)` |
| `flatten_style` | function | `src/css_nest.c:292` | `static void flatten_style(cn_out *o, const char *s, size_t a, size_t b, const cn_sels *sels,     ...` |
| `flatten_top` | function | `src/css_nest.c:340` | `static void flatten_top(cn_out *o, const char *s, size_t a, size_t b, int depth)` |
| `is_ws` | function | `src/css_nest.c:47` | `static int is_ws(char c)` |
| `next` | type_alias | `src/css_nest.c:108` | `typedef struct cn_item { size_t a, b, open, close, next;` |
| `next_item` | function | `src/css_nest.c:110` | `static int next_item(const char *s, size_t i, size_t n, cn_item *it)` |
| `put` | function | `src/css_nest.c:21` | `static int put(cn_out *o, const char *s, size_t n)` |
| `put` | function | `src/css_nest.c:358` | `put(o, s + it.open + 1, e - (it.open + 1)) != 0 \|\| put(o, "}", 1) != 0)` |
| `put_sels` | function | `src/css_nest.c:278` | `static int put_sels(cn_out *o, const cn_sels *l)` |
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
| `INH_LEN` | macro | `src/css_rebase.c:473` | `#define INH_LEN(bit, field, slot)` |
| `INH_LEN` | function | `src/css_rebase.c:482` | `INH_LEN(CSS_INH_WIDTH, width, CSS_PCT_WIDTH)     INH_LEN(CSS_INH_HEIGHT, height, CSS_PCT_HEIGHT) ...` |
| `apply_decl` | function | `src/css_rebase.c:509` | `void apply_decl(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,                      ...` |
| `computed_font_size` | function | `src/css_rebase.c:1060` | `double computed_font_size(const css_style *o, const css_element *el)` |
| `content_attr_of` | function | `src/css_rebase.c:433` | `static const char *content_attr_of(const css_element *el, const char *name)` |
| `css_computed_font_size_for_tag` | function | `src/css_rebase.c:1052` | `double css_computed_font_size_for_tag(const css_style *o, double inherited_px, const char *tag)` |
| `css_free` | function | `src/css_rebase.c:407` | `void css_free(css_sheet *s)` |
| `css_inherit_from` | function | `src/css_rebase.c:469` | `void css_inherit_from(css_style *st, const css_style *parent)` |
| `css_media_height` | function | `src/css_rebase.c:30` | `int css_media_height(const css_media *m)` |
| `css_parse` | function | `src/css_rebase.c:286` | `css_status css_parse(const char *text, size_t len, css_sheet **out)` |
| `css_parse_logged` | function | `src/css_rebase.c:300` | `css_status css_parse_logged(const char *text, size_t len, const css_media *media,                ...` |
| `css_parse_media` | function | `src/css_rebase.c:290` | `css_status css_parse_media(const char *text, size_t len, const css_media *media,                 ...` |
| `css_parse_scoped` | function | `src/css_rebase.c:295` | `css_status css_parse_scoped(const char *text, size_t len, const css_media *media,                ...` |
| `css_sheet_viewport_h` | function | `src/css_rebase.c:34` | `double css_sheet_viewport_h(const css_sheet *sheet)` |
| `css_ua_heading_em` | function | `src/css_rebase.c:1047` | `double css_ua_heading_em(int level)` |
| `inherit_bit` | function | `src/css_rebase.c:443` | `static unsigned inherit_bit(int slot)` |
| `len_rebase` | function | `src/css_rebase.c:113` | `char *len_rebase(const char *s, size_t n, const len_rebase_ctx *c, size_t *outlen)` |
| `len_unit_px` | function | `src/css_rebase.c:81` | `static double len_unit_px(const char *u, size_t len, const len_rebase_ctx *c)` |
| `page_view` | function | `src/css_rebase.c:516` | `* the generated text reaches page_view (which materialises it as a synthetic * run);` |
| `rem_emit_px` | function | `src/css_rebase.c:59` | `static int rem_emit_px(char *out, size_t cap, size_t *o, double px)` |
| `rem_ident_ch` | function | `src/css_rebase.c:41` | `static int rem_ident_ch(char c)` |
| `rem_num_starts_after` | function | `src/css_rebase.c:49` | `static int rem_num_starts_after(char prev)` |
| `rem_rebase` | function | `src/css_rebase.c:185` | `static char *rem_rebase(const char *s, size_t n, double rem_px, size_t *outlen)` |
| `sheet_index` | function | `src/css_rebase.c:193` | `static void sheet_index(css_sheet *sh)` |
| `sheet_rewind` | function | `src/css_rebase.c:198` | `static void sheet_rewind(css_sheet *sh)` |
| `sheet_root_font_px` | function | `src/css_rebase.c:239` | `static double sheet_root_font_px(const css_sheet *sh, const css_media *m)` |
| `strip_comments` | function | `src/css_rebase.c:245` | `char *strip_comments(const char *text, size_t len, size_t *outlen)` |
| `var` | function | `src/css_rebase.c:255` | `* collected and forty var() declarations -- font sizes, widths, radii, the      * whole theme -- ...` |
| `arg_is_complex` | function | `src/css_select.c:1478` | `static int arg_is_complex(const char *s, size_t x, size_t y)` |
| `attr_bits` | function | `src/css_select.c:755` | `static unsigned long long attr_bits(const char *name)` |
| `attr_matches` | function | `src/css_select.c:1010` | `static int attr_matches(const css_attr_match *am, const css_element *el)` |
| `b` | type_alias | `src/css_select.c:292` | `typedef struct sub_fn { size_t a, b;` |
| `between` | function | `src/css_select.c:415` | `* between ( and ) is split on commas (not inside [] or ());` |
| `built` | function | `src/css_select.c:1237` | `* chains the caller built (an element without parent/prev links never matches  * through that com...` |
| `ce` | type_alias | `src/css_select.c:1469` | `typedef struct is_site { size_t cs, ce;` |
| `close_paren` | function | `src/css_select.c:1408` | `static size_t close_paren(const char *s, size_t i, size_t b)` |
| `complex_alt` | function | `src/css_select.c:1612` | `static int complex_alt(const char *s, size_t b, const is_site *st, size_t x, size_t y,           ...` |
| `compound_end` | function | `src/css_select.c:1391` | `static size_t compound_end(const char *s, size_t i, size_t b)` |
| `compound_matches` | function | `src/css_select.c:1202` | `static int compound_matches(const css_compound *c, const css_element *el,                        ...` |
| `compound_req` | function | `src/css_select.c:798` | `static csel_req compound_req(const css_sel *sel, const css_compound *c)` |
| `csel_attr_value_ok` | function | `src/css_select.c:1014` | `int csel_attr_value_ok(const css_attr_match *am, const char *v)` |
| `csel_compact_dup` | function | `src/css_select.c:959` | `css_sel *csel_compact_dup(const css_sel *sel)` |
| `csel_compact_size` | function | `src/css_select.c:953` | `size_t csel_compact_size(int nparts)` |
| `csel_decl_end` | function | `src/css_select.c:104` | `size_t csel_decl_end(const char *s, size_t i, size_t b, int stop_brace)` |
| `csel_element_attr_bits` | function | `src/css_select.c:774` | `unsigned long long csel_element_attr_bits(const css_element *e)` |
| `csel_element_feature_bits` | function | `src/css_select.c:763` | `unsigned long long csel_element_feature_bits(const css_element *e)` |
| `csel_emit_utf8` | function | `src/css_select.c:30` | `size_t csel_emit_utf8(unsigned int cp, char *out)` |
| `csel_escape_len` | function | `src/css_select.c:91` | `size_t csel_escape_len(const char *s, size_t i, size_t b)` |
| `csel_expand_is` | function | `src/css_select.c:1743` | `int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,              ...` |
| `csel_hex_val` | function | `src/css_select.c:23` | `int csel_hex_val(char c)` |
| `csel_ident_eq` | function | `src/css_select.c:142` | `int csel_ident_eq(const char *stored, const char *tok, size_t tlen)` |
| `csel_ident_fold` | function | `src/css_select.c:127` | `void csel_ident_fold(const char *src, size_t len, char *dst)` |
| `csel_in_shadow` | function | `src/css_select.c:1327` | `int csel_in_shadow(const css_element *el)` |
| `csel_is_shadow_scoped` | function | `src/css_select.c:1319` | `int csel_is_shadow_scoped(const css_sel *sel)` |
| `csel_matches` | function | `src/css_select.c:1377` | `int csel_matches(const css_sel *sel, const css_element *el, const char *target_id,               ...` |
| `csel_needs_structure` | function | `src/css_select.c:1296` | `int csel_needs_structure(const css_sel *sel)` |
| `csel_parse` | function | `src/css_select.c:968` | `int csel_parse(const char *s, size_t a, size_t b, css_sel *sel)` |
| `csel_parse_core` | function | `src/css_select.c:861` | `static int csel_parse_core(const char *s, size_t a, size_t b, css_sel *sel)` |
| `csel_read_ident` | function | `src/css_select.c:150` | `int csel_read_ident(const char *s, size_t *ip, size_t b, char *dst, int lower)` |
| `csel_req` | struct | `src/css_select.c:761` | `` |
| `csel_state_hit` | function | `src/css_select.c:1357` | `int csel_state_hit(const css_sel *sel, unsigned bits, const css_element *el)` |
| `csel_sub_class` | function | `src/css_select.c:504` | `int csel_sub_class(const css_sub_sel *sub, int k, char *out)` |
| `csel_unescape` | function | `src/css_select.c:52` | `void csel_unescape(char *dst, size_t cap, const char *src, size_t n)` |

Next: [SYMBOLS_p19.md](SYMBOLS_p19.md)
