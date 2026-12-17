# Symbols (page 17 of 27)
Previous: [SYMBOLS_p16.md](SYMBOLS_p16.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `pv_set_cont_box` | function | `src/page_view_internal.h:530` | `void pv_set_cont_box(pv_view *v, int cont_box_id);` |
| `pv_set_cont_item` | function | `src/page_view_internal.h:534` | `void pv_set_cont_item(pv_view *v, int cont_item);` |
| `pv_set_container` | function | `src/page_view_internal.h:523` | `void pv_set_container(pv_view *v, int cont_id, int cont_display, int cont_gap, int cont_justify, int cont_cols, int...` |
| `pv_set_emphasis` | function | `src/page_view_internal.h:516` | `void pv_set_emphasis(pv_view *v, int bold, int italic);` |
| `pv_set_flex` | function | `src/page_view_internal.h:531` | `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...` |
| `pv_set_flex_mauto` | function | `src/page_view_internal.h:533` | `void pv_set_flex_mauto(pv_view *v, int mauto);` |
| `pv_set_float` | function | `src/page_view_internal.h:537` | `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...` |
| `pv_set_float_w` | function | `src/page_view_internal.h:535` | `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...` |
| `pv_set_grid` | function | `src/page_view_internal.h:528` | `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);` |
| `pv_set_grid_area` | function | `src/page_view_internal.h:527` | `void pv_set_grid_area(pv_view *v, int row_start, int col_start);` |
| `pv_set_grid_rows` | function | `src/page_view_internal.h:529` | `void pv_set_grid_rows(pv_view *v, int grid_rows);` |
| `pv_set_indent` | function | `src/page_view_internal.h:517` | `void pv_set_indent(pv_view *v, int indent);` |
| `pv_set_input_checked` | function | `src/page_view_internal.h:557` | `void pv_set_input_checked(pv_view *v, int checked);` |
| `pv_set_input_placeholder` | function | `src/page_view_internal.h:558` | `void pv_set_input_placeholder(pv_view *v, int ph_color);` |
| `pv_set_input_select_opts` | function | `src/page_view_internal.h:562` | `void pv_set_input_select_opts(pv_view *v, const char *select_opts);` |
| `pv_set_justify_self` | function | `src/page_view_internal.h:554` | `void pv_set_justify_self(pv_view *v, int justify_self);` |
| `pv_set_node_id` | function | `src/page_view_internal.h:548` | `void pv_set_node_id(pv_view *v, dom_node_id node_id);` |
| `pv_set_oof` | function | `src/page_view_internal.h:551` | `void pv_set_oof(pv_view *v, int oof);` |
| `pv_set_own_box` | function | `src/page_view_internal.h:550` | `void pv_set_own_box(pv_view *v, int box_id);` |
| `pv_set_replaced_valign` | function | `src/page_view_internal.h:553` | `void pv_set_replaced_valign(pv_view *v, const css_style *cs);` |
| `pv_set_row_span` | function | `src/page_view_internal.h:526` | `void pv_set_row_span(pv_view *v, int row_span);` |
| `pv_set_text_ext` | function | `src/page_view_internal.h:522` | `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);` |
| `pv_set_text_style` | function | `src/page_view_internal.h:520` | `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);` |
| `pv_set_ua_tag` | function | `src/page_view_internal.h:547` | `void pv_set_ua_tag(pv_view *v, int ua_tag);` |
| `pv_style_cache` | struct | `src/page_view_internal.h:328` | `` |
| `pv_style_cache_free` | function | `src/page_view_internal.h:620` | `void pv_style_cache_free(pv_style_cache *c);` |
| `pv_style_cache_init` | function | `src/page_view_internal.h:619` | `int pv_style_cache_init(pv_style_cache *c);` |
| `pv_style_cache_reserve` | function | `src/page_view_internal.h:621` | `void pv_style_cache_reserve(pv_style_cache *c, size_t n);` |
| `pv_svg_append_root_attrs` | function | `src/page_view_internal.h:559` | `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);` |
| `pv_table_spacing` | function | `src/page_view_internal.h:628` | `int pv_table_spacing(const css_style *cs);` |
| `pv_text_ext_merge` | function | `src/page_view_internal.h:583` | `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs);` |
| `pv_text_ext_reset` | function | `src/page_view_internal.h:582` | `void pv_text_ext_reset(pv_text_ext *e);` |
| `pv_var_node` | struct | `src/page_view_internal.h:299` | `` |
| `resolve_context` | function | `src/page_view_internal.h:675` | `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, const char **href...` |
| `root_els_match` | function | `src/page_view_internal.h:706` | `int root_els_match(void *ctx, const css_sel *sel);` |
| `root_style_dup` | function | `src/page_view_internal.h:705` | `char *root_style_dup(const pv_root_els *roots);` |
| `round_pct` | function | `src/page_view_internal.h:493` | `int round_pct(double pct);` |
| `srcset_best_url` | function | `src/page_view_internal.h:696` | `void srcset_best_url(const lxb_char_t *srcset, size_t len, int slot_width, const char **out, size_t *out_len);` |
| `srcset_first_url` | function | `src/page_view_internal.h:701` | `void srcset_first_url(const lxb_char_t *srcset, size_t len, const char **out, size_t *out_len);` |
| `srcset_slot_width` | function | `src/page_view_internal.h:699` | `int srcset_slot_width(const lxb_char_t *sizes, size_t slen, int viewport_w);` |
| `subtree_has_own_text` | function | `src/page_view_internal.h:669` | `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...` |
| `subtree_is_oof` | function | `src/page_view_internal.h:646` | `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `svg_css_paint_attrs` | function | `src/page_view_internal.h:635` | `void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, char *out, size_t cap);` |
| `table_cell_pos` | function | `src/page_view_internal.h:734` | `int table_cell_pos(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, int *row, int *col);` |
| `table_columns` | function | `src/page_view_internal.h:740` | `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr);` |
| `text_node_is_blank` | function | `src/page_view_internal.h:574` | `int text_node_is_blank(const lxb_dom_node_t *c);` |
| `them` | function | `src/page_view_internal.h:213` | `* them (PV_BR_ATOM_SPACE);` |
| `ua_field_background` | function | `src/page_view_internal.h:588` | `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color);` |
| `pe_build_path` | function | `src/pdf_export.c:91` | `pe_status pe_build_path(const char *dir, const char *title, char *out, size_t outsz)` |
| `pe_build_path_ext` | function | `src/pdf_export.c:66` | `pe_status pe_build_path_ext(const char *dir, const char *title, const char *ext,                 ...` |
| `pe_paginate` | function | `src/pdf_export.c:95` | `size_t pe_paginate(const double *tops, const double *heights, size_t n,                    double...` |
| `pe_safe_basename` | function | `src/pdf_export.c:25` | `pe_status pe_safe_basename(const char *title, char *out, size_t outsz)` |
| `PT_LINE_CAP` | macro | `src/perf_trace.c:107` | `#define PT_LINE_CAP` |
| `cmp_u64` | function | `src/perf_trace.c:71` | `static int cmp_u64(const void *a, const void *b)` |
| `pt_count` | function | `src/perf_trace.c:35` | `size_t pt_count(const pt_trace *t, pt_stage stage)` |
| `pt_elapsed_us` | function | `src/perf_trace.c:21` | `uint64_t pt_elapsed_us(uint64_t start_us, uint64_t end_us)` |
| `pt_format` | function | `src/perf_trace.c:109` | `size_t pt_format(const pt_trace *t, char *buf, size_t cap)` |
| `pt_init` | function | `src/perf_trace.c:16` | `void pt_init(pt_trace *t)` |
| `pt_last_us` | function | `src/perf_trace.c:40` | `uint64_t pt_last_us(const pt_trace *t, pt_stage stage)` |
| `pt_max_us` | function | `src/perf_trace.c:60` | `uint64_t pt_max_us(const pt_trace *t, pt_stage stage)` |
| `pt_median_us` | function | `src/perf_trace.c:79` | `uint64_t pt_median_us(const pt_trace *t, pt_stage stage)` |
| `pt_min_us` | function | `src/perf_trace.c:49` | `uint64_t pt_min_us(const pt_trace *t, pt_stage stage)` |
| `pt_record` | function | `src/perf_trace.c:26` | `void pt_record(pt_trace *t, pt_stage stage, uint64_t elapsed_us)` |
| `pt_stage_name` | function | `src/perf_trace.c:89` | `const char *pt_stage_name(pt_stage stage)` |
| `find_popup` | function | `src/popup_link.c:14` | `static const pl_link_entry *find_popup(const pl_table *t, uint32_t popup)` |
| `find_token` | function | `src/popup_link.c:21` | `static const pl_link_entry *find_token(const pl_table *t, uint32_t opener, int token)` |
| `pl_gone` | function | `src/popup_link.c:65` | `size_t pl_gone(pl_table *t, uint32_t uid, pl_note *out, size_t cap)` |
| `pl_init` | function | `src/popup_link.c:10` | `void pl_init(pl_table *t)` |
| `pl_link` | function | `src/popup_link.c:28` | `int pl_link(pl_table *t, uint32_t opener_uid, uint32_t popup_uid, int token)` |
| `pl_opener_of` | function | `src/popup_link.c:42` | `int pl_opener_of(const pl_table *t, uint32_t popup_uid, uint32_t *opener_uid, int *token)` |
| `pl_popup_of` | function | `src/popup_link.c:50` | `uint32_t pl_popup_of(const pl_table *t, uint32_t opener_uid, int token)` |
| `pl_route` | function | `src/popup_link.c:55` | `int pl_route(const pl_table *t, uint32_t from_uid, int id, uint32_t *dest_uid, char *rel, size_t ...` |
| `PQS_SS_LEN` | macro | `src/pq_seal.c:17` | `#define PQS_SS_LEN` |
| `derive_key` | function | `src/pq_seal.c:81` | `static int derive_key(const uint8_t ss[PQS_SS_LEN], const uint8_t wrap[LS_KEY_LEN],              ...` |
| `keys_wrap` | function | `src/pq_seal.c:35` | `static pqs_keys *keys_wrap(EVP_PKEY *pkey)` |
| `pqs_buf_free` | function | `src/pq_seal.c:23` | `void pqs_buf_free(uint8_t *buf, size_t len)` |
| `pqs_export` | function | `src/pq_seal.c:55` | `pqs_status pqs_export(const pqs_keys *k, uint8_t **der, size_t *len)` |
| `pqs_free` | function | `src/pq_seal.c:29` | `void pqs_free(pqs_keys *k)` |
| `pqs_generate` | function | `src/pq_seal.c:42` | `pqs_status pqs_generate(pqs_keys **out)` |
| `pqs_import` | function | `src/pq_seal.c:68` | `pqs_status pqs_import(const uint8_t *der, size_t len, pqs_keys **out)` |
| `pqs_keys` | struct | `src/pq_seal.c:19` | `` |
| `pqs_open` | function | `src/pq_seal.c:147` | `pqs_status pqs_open(const pqs_keys *k, const uint8_t wrap[LS_KEY_LEN],                     const ...` |
| `pqs_seal` | function | `src/pq_seal.c:106` | `pqs_status pqs_seal(const pqs_keys *k, const uint8_t wrap[LS_KEY_LEN],                     const ...` |
| `PF_MAX_URL` | macro | `src/prefetch.c:25` | `#define PF_MAX_URL` |
| `_POSIX_C_SOURCE` | macro | `src/prefetch.c:12` | `#define _POSIX_C_SOURCE` |
| `attr_span` | struct | `src/prefetch.c:66` | `` |
| `ci_eq_span` | function | `src/prefetch.c:59` | `static int ci_eq_span(const char *s, size_t n, const char *kw)` |
| `ci_find` | function | `src/prefetch.c:50` | `static const char *ci_find(const char *p, const char *end, const char *kw)` |
| `ci_starts` | function | `src/prefetch.c:41` | `static int ci_starts(const char *p, const char *end, const char *kw)` |
| `emit` | function | `src/prefetch.c:121` | `static void emit(pf_list *out, pf_kind kind, const char *val, size_t vlen)` |
| `is_name_char` | function | `src/prefetch.c:31` | `static int is_name_char(char c)` |
| `is_ws` | function | `src/prefetch.c:27` | `static int is_ws(char c)` |
| `js_ident_ch` | function | `src/prefetch.c:214` | `static int js_ident_ch(char c)` |
| `js_skip_string` | function | `src/prefetch.c:226` | `static size_t js_skip_string(const char *s, size_t i, size_t n)` |
| `js_skip_ws` | function | `src/prefetch.c:219` | `static size_t js_skip_ws(const char *s, size_t i, size_t n)` |
| `js_take_spec` | function | `src/prefetch.c:233` | `static void js_take_spec(const char *s, size_t i, size_t n,                          char (*out)[...` |
| `lower` | function | `src/prefetch.c:36` | `static int lower(int c)` |
| `pf_find_importmap` | function | `src/prefetch.c:494` | `int pf_find_importmap(const char *html, size_t len, size_t *start, size_t *n)` |
| `pf_follow_imports` | function | `src/prefetch.c:341` | `static void pf_follow_imports(pf_pool *p, const char *base, const char *body, size_t len)` |
| `pf_is_js` | function | `src/prefetch.c:319` | `static int pf_is_js(const char *url, const char *ctype)` |
| `pf_list_free` | function | `src/prefetch.c:203` | `void pf_list_free(pf_list *l)` |
| `pf_pool_add` | function | `src/prefetch.c:295` | `int pf_pool_add(pf_pool *p, const char *url)` |
| `pf_pool_finish` | function | `src/prefetch.c:554` | `void pf_pool_finish(pf_pool *p)` |
| `pf_pool_start` | function | `src/prefetch.c:397` | `int pf_pool_start(pf_pool *p, const char *const *urls, size_t nurls,                   pf_fetch_f...` |
| `pf_pool_start_page` | function | `src/prefetch.c:515` | `int pf_pool_start_page(pf_pool *p, const char *html, size_t len, const char *page_url,           ...` |
| `pf_pool_take` | function | `src/prefetch.c:455` | `int pf_pool_take(pf_pool *p, const char *url, int *rc, int *status,                  char **body,...` |
| `pf_pooled_fetch` | function | `src/prefetch.c:575` | `int pf_pooled_fetch(void *vctx, const char *method, const char *url,                     const ch...` |
| `pf_scan` | function | `src/prefetch.c:134` | `int pf_scan(const char *html, size_t len, pf_list *out)` |
| `pf_scan_imports` | function | `src/prefetch.c:248` | `size_t pf_scan_imports(const char *js, size_t len, char (*out)[PF_SPEC_MAX], size_t cap)` |
| `pf_url_cb` | function | `src/prefetch.c:327` | `static int pf_url_cb(void *ctx, const char *base, const char *ref, char *out, size_t outsz)` |
| `pf_url_shaped` | function | `src/prefetch.c:332` | `static int pf_url_shaped(const char *sp)` |
| `pf_worker` | function | `src/prefetch.c:357` | `static void *pf_worker(void *arg)` |
| `pool_start` | function | `src/prefetch.c:404` | `static int pool_start(pf_pool *p, const char *const *urls, const int *dests, size_t nurls,       ...` |
| `PREFS_MAGIC` | macro | `src/prefs.c:20` | `#define PREFS_MAGIC` |
| `_POSIX_C_SOURCE` | macro | `src/prefs.c:11` | `#define _POSIX_C_SOURCE` |
| `apply_kv` | function | `src/prefs.c:231` | `static void apply_kv(prefs_state *out, const char *key, long val)` |
| `bookmark_push` | function | `src/prefs.c:91` | `static prefs_status bookmark_push(prefs_state *p, const char *url, const char *title)` |
| `ci_contains` | function | `src/prefs.c:327` | `static int ci_contains(const char *s, const char *q)` |
| `ci_eq` | function | `src/prefs.c:313` | `static int ci_eq(char a, char b)` |
| `ci_starts` | function | `src/prefs.c:319` | `static int ci_starts(const char *s, const char *q)` |
| `history_push_back` | function | `src/prefs.c:109` | `static prefs_status history_push_back(prefs_state *p, const char *url)` |
| `prefs_bookmark_index` | function | `src/prefs.c:125` | `int prefs_bookmark_index(const prefs_state *p, const char *url)` |
| `prefs_bookmark_toggle` | function | `src/prefs.c:132` | `prefs_status prefs_bookmark_toggle(prefs_state *p, const char *url,                              ...` |
| `prefs_bookmarks_page` | function | `src/prefs.c:421` | `prefs_status prefs_bookmarks_page(const prefs_state *p, char **out, size_t *out_len)` |
| `prefs_format` | function | `src/prefs.c:183` | `prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len)` |
| `prefs_free` | function | `src/prefs.c:74` | `void prefs_free(prefs_state *p)` |
| `prefs_history_add` | function | `src/prefs.c:152` | `prefs_status prefs_history_add(prefs_state *p, const char *url)` |
| `prefs_init` | function | `src/prefs.c:66` | `void prefs_init(prefs_state *p)` |
| `prefs_parse` | function | `src/prefs.c:247` | `prefs_status prefs_parse(const char *text, size_t len, prefs_state *out)` |
| `prefs_suggest` | function | `src/prefs.c:357` | `int prefs_suggest(const prefs_state *p, const char *query,                   char *out, size_t ro...` |
| `sb_esc` | function | `src/prefs.c:400` | `static void sb_esc(sbuf *b, const char *s)` |
| `sb_link_item` | function | `src/prefs.c:413` | `static void sb_link_item(sbuf *b, const char *url, const char *label)` |
| `sb_put` | function | `src/prefs.c:382` | `static void sb_put(sbuf *b, const char *s, size_t n)` |
| `sb_str` | function | `src/prefs.c:397` | `static void sb_str(sbuf *b, const char *s)` |
| `sbuf` | struct | `src/prefs.c:380` | `` |
| `sugg_push` | function | `src/prefs.c:348` | `static void sugg_push(char *out, size_t row_len, int max_rows, int *n,                       cons...` |
| `title_clean` | function | `src/prefs.c:39` | `static char *title_clean(const char *src)` |
| `url_prefix_match` | function | `src/prefs.c:336` | `static int url_prefix_match(const char *url, const char *q)` |
| `url_valid` | function | `src/prefs.c:26` | `static int url_valid(const char *url)` |
| `PH_PER_MILLE_MAX` | macro | `src/pres_hints.c:8` | `#define PH_PER_MILLE_MAX` |
| `ph_align` | function | `src/pres_hints.c:53` | `static css_align ph_align(ph_attr_fn get, void *ctx)` |
| `ph_apply` | function | `src/pres_hints.c:93` | `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs)` |
| `ph_bgcolor` | function | `src/pres_hints.c:81` | `static void ph_bgcolor(ph_attr_fn get, void *ctx, css_style *cs)` |
| `ph_cell_padding` | function | `src/pres_hints.c:164` | `void ph_cell_padding(int cellpad, css_style *cs)` |
| `ph_ci_eq` | function | `src/pres_hints.c:42` | `static int ph_ci_eq(const char *s, size_t len, const char *word)` |
| `ph_is_heading` | function | `src/pres_hints.c:76` | `static int ph_is_heading(const char *tag)` |
| `ph_is_space` | function | `src/pres_hints.c:10` | `static int ph_is_space(char c)` |
| `ph_parse_dimension` | function | `src/pres_hints.c:14` | `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille)` |
| `ph_parse_nonneg` | function | `src/pres_hints.c:140` | `int ph_parse_nonneg(const char *s, size_t len, int *out)` |
| `ph_table_cellpadding` | function | `src/pres_hints.c:156` | `int ph_table_cellpadding(ph_attr_fn get, void *ctx)` |
| `ph_width` | function | `src/pres_hints.c:64` | `static void ph_width(ph_attr_fn get, void *ctx, css_style *cs)` |
| `PROFILE_KEYFILE_LEN` | macro | `src/profile.c:27` | `#define PROFILE_KEYFILE_LEN` |
| `_POSIX_C_SOURCE` | macro | `src/profile.c:11` | `#define _POSIX_C_SOURCE` |
| `join_path` | function | `src/profile.c:29` | `static int join_path(const profile_ctx *ctx, const char *name,                      char *out, si...` |
| `keyfile_create` | function | `src/profile.c:36` | `static profile_status keyfile_create(const char *dir, const char *path,                          ...` |
| `map_ds` | function | `src/profile.c:98` | `static profile_status map_ds(ds_status ds)` |
| `profile_close` | function | `src/profile.c:149` | `void profile_close(profile_ctx *ctx)` |
| `profile_load` | function | `src/profile.c:112` | `profile_status profile_load(const profile_ctx *ctx, prefs_state *out)` |
| `profile_open` | function | `src/profile.c:59` | `profile_status profile_open(profile_ctx *ctx, const char *dir)` |
| `profile_save` | function | `src/profile.c:133` | `profile_status profile_save(const profile_ctx *ctx, const prefs_state *p)` |
| `pv_canvas_add` | function | `src/pv_canvas.c:12` | `pv_status pv_canvas_add(pv_view *v, int32_t node, uint32_t w, uint32_t h, const uint8_t *argb)` |
| `pv_canvas_at` | function | `src/pv_canvas.c:45` | `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i)` |
| `pv_canvas_clear` | function | `src/pv_canvas.c:49` | `void pv_canvas_clear(pv_view *v)` |
| `pv_canvas_count` | function | `src/pv_canvas.c:43` | `size_t pv_canvas_count(const pv_view *v)` |
| `pv_canvas_find` | function | `src/pv_canvas.c:37` | `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node)` |
| `pv_canvas_src_node` | function | `src/pv_canvas.c:58` | `int32_t pv_canvas_src_node(const char *src)` |
| `_POSIX_C_SOURCE` | macro | `src/pv_container.c:6` | `#define _POSIX_C_SOURCE` |
| `after_pending_emit` | function | `src/pv_container.c:819` | `pv_status after_pending_emit(pv_view *v, pv_container_reg *reg, pv_item_track *items,            ...` |
| `annotate_flow_run` | function | `src/pv_container.c:790` | `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items,                  ...` |
| `border_side_cleared` | function | `src/pv_container.c:506` | `static int border_side_cleared(int width, int style)` |
| `border_side_off` | function | `src/pv_container.c:888` | `static int border_side_off(int style)` |
| `box_reg_free` | function | `src/pv_container.c:882` | `void box_reg_free(pv_box_reg *r)` |
| `box_reg_has` | function | `src/pv_container.c:876` | `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node)` |
| `box_reg_id` | function | `src/pv_container.c:1155` | `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,                   ...` |
| `boxdef_from_style` | function | `src/pv_container.c:895` | `static void boxdef_from_style(pv_box_def *d, const css_style *cs)` |
| `causes_block_break` | function | `src/pv_container.c:113` | `int causes_block_break(lxb_tag_id_t t, css_display display)` |
| `color_attr` | function | `src/pv_container.c:240` | `static int color_attr(lxb_dom_element_t *el, const char *name, size_t name_len)` |
| `cont_def_reset` | function | `src/pv_container.c:663` | `static void cont_def_reset(pv_cont_def *d)` |
| `cont_reg_free` | function | `src/pv_container.c:696` | `void cont_reg_free(pv_container_reg *reg)` |
| `cont_reg_init` | function | `src/pv_container.c:683` | `int cont_reg_init(pv_container_reg *reg, size_t cap)` |
| `container_id` | function | `src/pv_container.c:702` | `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node)` |
| `content` | function | `src/pv_container.c:218` | `* a <noscript> ancestor also suppresses content (the script would run, so the * fallback is hidden);` |
| `css_has_boxdeco` | function | `src/pv_container.c:531` | `int css_has_boxdeco(const css_style *cs)` |
| `css_has_hbox` | function | `src/pv_container.c:412` | `int css_has_hbox(const css_style *cs)` |
| `css_has_position` | function | `src/pv_container.c:499` | `static int css_has_position(const css_style *cs)` |
| `css_hbox_resolve` | function | `src/pv_container.c:433` | `void css_hbox_resolve(const css_style *cs, pv_box_info *out)` |
| `font_color_attr` | function | `src/pv_container.c:257` | `int font_color_attr(lxb_dom_element_t *el)` |
| `generates_box` | function | `src/pv_container.c:94` | `static int generates_box(lxb_tag_id_t t, css_display display)` |
| `generates_box_style` | function | `src/pv_container.c:106` | `int generates_box_style(lxb_tag_id_t t, const css_style *cs)` |
| `glyphs` | function | `src/pv_container.c:1057` | `* glyphs (the runs carry it as their fill source);` |
| `heading_level` | function | `src/pv_container.c:180` | `int heading_level(lxb_tag_id_t t)` |
| `here` | function | `src/pv_container.c:1006` | `* always 0 here (the engine sizes boxes by their content). An intrinsic * keyword on the block axis (CSS Sizing 3...` |
| `in_skipped_subtree` | function | `src/pv_container.c:221` | `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                      ...` |
| `is_block_like` | function | `src/pv_container.c:49` | `int is_block_like(lxb_tag_id_t t, css_display display)` |
| `is_block_like_style` | function | `src/pv_container.c:90` | `int is_block_like_style(lxb_tag_id_t t, const css_style *cs)` |
| `is_block_tag` | function | `src/pv_container.c:24` | `int is_block_tag(lxb_tag_id_t t)` |
| `is_skipped_tag` | function | `src/pv_container.c:192` | `static int is_skipped_tag(lxb_tag_id_t t)` |
| `it` | function | `src/pv_container.c:298` | `* it (they inherit in CSS). list_style drives the <li> marker (structural);` |
| `item_ordinal` | function | `src/pv_container.c:275` | `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item)` |
| `item_space_before` | function | `src/pv_container.c:260` | `static int item_space_before(const lxb_dom_node_t *item)` |
| `node_next` | function | `src/pv_container.c:14` | `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` |
| `node_tag` | function | `src/pv_container.c:213` | `lxb_tag_id_t node_tag(const lxb_dom_node_t *n)` |
| `pre_ancestor` | function | `src/pv_container.c:126` | `int pre_ancestor(const lxb_dom_node_t *n)` |
| `pseudo_box_reg` | function | `src/pv_container.c:1184` | `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,                           ...` |
| `pseudo_generates_box` | function | `src/pv_container.c:1228` | `int pseudo_generates_box(const css_style *ps)` |
| `pseudo_inline_reg` | function | `src/pv_container.c:1202` | `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,                       c...` |
| `pv_content_hidden` | function | `src/pv_container.c:302` | `int pv_content_hidden(int box_hidden, int run_visibility)` |
| `pv_control_frame_cleared` | function | `src/pv_container.c:512` | `int pv_control_frame_cleared(const css_style *cs)` |
| `pv_mauto_of` | function | `src/pv_container.c:426` | `int pv_mauto_of(const css_style *cs)` |
| `pv_text_ext_merge` | function | `src/pv_container.c:340` | `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs)` |
| `pv_text_ext_reset` | function | `src/pv_container.c:308` | `void pv_text_ext_reset(pv_text_ext *e)` |
| `resolves` | function | `src/pv_container.c:78` | `* box_tree already resolves (R4/R8) had nothing to place -- every badge/close  * button/tooltip w...` |
| `text_node_is_blank` | function | `src/pv_container.c:137` | `int text_node_is_blank(const lxb_dom_node_t *c)` |
| `trying` | function | `src/pv_container.c:847` | `* a real page passes without trying (slashdot's front page saturates it), and past  * it box_reg_...` |
| `ua_field_background` | function | `src/pv_container.c:524` | `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color)` |
| `ua_tag_of` | function | `src/pv_container.c:158` | `bx_ua_tag ua_tag_of(lxb_tag_id_t t)` |
| `_POSIX_C_SOURCE` | macro | `src/pv_inline.c:6` | `#define _POSIX_C_SOURCE` |
| `children_all_inline_block` | function | `src/pv_inline.c:139` | `static int children_all_inline_block(const lxb_dom_node_t *p, const css_sheet *sheet,            ...` |
| `col_has_free_space` | function | `src/pv_inline.c:192` | `static int col_has_free_space(const css_style *cs)` |
| `collapse_ws` | function | `src/pv_inline.c:1505` | `char *collapse_ws(const char *s, size_t n)` |
| `column_gap_candidate` | function | `src/pv_inline.c:299` | `static int column_gap_candidate(const lxb_dom_node_t *el, const css_sheet *sheet,                ...` |
| `container` | function | `src/pv_inline.c:1192` | `* membership in this container (and none in any container further out,                  * since i...` |
| `css_has_hmargin` | function | `src/pv_inline.c:341` | `static int css_has_hmargin(const css_style *cs)` |
| `css_inline_boxdeco` | function | `src/pv_inline.c:1018` | `css_inline_boxdeco(cs) &&                            !is_layout_item(p, sheet, style_cache))` |
| `element_is_content_leaf` | function | `src/pv_inline.c:574` | `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet,                     ...` |
| `element_is_content_leaf_d` | function | `src/pv_inline.c:534` | `static int element_is_content_leaf_d(const lxb_dom_node_t *n, const css_sheet *sheet,            ...` |
| `flex_column_flows_as_block` | function | `src/pv_inline.c:197` | `static int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs,             ...` |
| `flex_column_flows_as_block_uncached` | function | `src/pv_inline.c:206` | `static int flex_column_flows_as_block_uncached(const lxb_dom_node_t *el, const css_style *cs,    ...` |
| `float` | function | `src/pv_inline.c:1461` | `* genuinely nested float (oid != id) takes the deferred-column path. */     if (cont->float_oid =...` |
| `fold_column_gap` | function | `src/pv_inline.c:274` | `static void fold_column_gap(const lxb_dom_node_t *el, css_style *cs,                             ...` |
| `in_mixed_line` | function | `src/pv_inline.c:91` | `static int in_mixed_line(const lxb_dom_node_t *p, const css_sheet *sheet,                        ...` |
| `inline_raise` | function | `src/pv_inline.c:56` | `static void inline_raise(const lxb_dom_node_t *p, const css_style *cs,                          c...` |
| `inline_rel_shift` | function | `src/pv_inline.c:82` | `static void inline_rel_shift(const css_style *cs, pv_text_ext *ext)` |
| `is_bold_tag` | function | `src/pv_inline.c:20` | `static int is_bold_tag(lxb_tag_id_t t)` |
| `is_float_container_style` | function | `src/pv_inline.c:112` | `static int is_float_container_style(const css_style *cs)` |
| `is_inline_level_style` | function | `src/pv_inline.c:47` | `static int is_inline_level_style(lxb_tag_id_t t, const css_style *cs)` |
| `is_italic_tag` | function | `src/pv_inline.c:25` | `static int is_italic_tag(lxb_tag_id_t t)` |
| `is_layout_container` | function | `src/pv_inline.c:309` | `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs,                           ...` |
| `is_mono_tag` | function | `src/pv_inline.c:31` | `static int is_mono_tag(lxb_tag_id_t t)` |
| `is_plain_wrapper` | function | `src/pv_inline.c:522` | `static int is_plain_wrapper(const lxb_dom_node_t *c, const css_style *cs)` |
| `it` | function | `src/pv_inline.c:167` | `* without it (minified markup) keeps the row gapless -- the mixed case is a known limit. */ stati...` |
| `item_sizes_itself` | function | `src/pv_inline.c:388` | `static int item_sizes_itself(const lxb_dom_node_t *el, const css_style *cs,                      ...` |
| `li_is_list_item` | function | `src/pv_inline.c:404` | `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet,                            ...` |
| `margins` | function | `src/pv_inline.c:1057` | `* margins (boxdef_from_style) and the painter applies them when                          * it ope...` |
| `media_has_source` | function | `src/pv_inline.c:560` | `int media_has_source(const lxb_dom_node_t *n)` |
| `mono_generic_size` | function | `src/pv_inline.c:38` | `void mono_generic_size(const pv_text_ext *ext, int *font_scale)` |
| `node_tag` | function | `src/pv_inline.c:744` | `&& node_tag(p) != LXB_TAG_TD && node_tag(p) != LXB_TAG_TH && is_inline_level_style(t, cs);` |
| `opens` | function | `src/pv_inline.c:961` | `* painter applies it when the box opens (band/shared context) — seeding              * it onto ru...` |
| `outermost` | function | `src/pv_inline.c:902` | `* nearest IS the outermost (single-level float, old path). */ cont->float_oid = container_id(float_reg, p);` |
| `parse_dim` | function | `src/pv_inline.c:1535` | `int parse_dim(const lxb_char_t *s, size_t len)` |
| `pv_element_has_before` | function | `src/pv_inline.c:481` | `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,                             ...` |
| `pv_frame_marked` | function | `src/pv_inline.c:1526` | `int pv_frame_marked(const lxb_dom_node_t *n)` |
| `resolve_context` | function | `src/pv_inline.c:579` | `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                        ...` |
| `row_lone_float_side` | function | `src/pv_inline.c:120` | `static int row_lone_float_side(const lxb_dom_node_t *p, const css_sheet *sheet,                  ...` |
| `stops_decoration` | function | `src/pv_inline.c:352` | `static int stops_decoration(const lxb_dom_node_t *p, const css_style *cs,                        ...` |
| `subtree_has_own_text` | function | `src/pv_inline.c:500` | `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                    ...` |
| `walk` | function | `src/pv_inline.c:1315` | `* far on this walk (they are all inside this element). */                          /* The innermo...` |
| `URL` | function | `src/pv_live.c:1051` | `* path resolves it against the page URL (ln_resolve). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);` |
| `_POSIX_C_SOURCE` | macro | `src/pv_live.c:5` | `#define _POSIX_C_SOURCE` |
| `block` | function | `src/pv_live.c:1347` | `* block (Gecko): it never resolves as its own block here. */ int opens_line = block != n && (pending_break \|\| block...` |
| `block_id` | function | `src/pv_live.c:909` | `* box block_id (spec/float.md §7d, slashdot rail): without an * anchor the layout layer cannot position it and it...` |
| `content` | function | `src/pv_live.c:1120` | `* gate is the SAME as for elements with content (is_block_like + * css_has_boxdeco): whether a box exists is decided...` |
| `control` | function | `src/pv_live.c:446` | `* caret_color tints the caret of the focused control (2026-07-10). */ pv_set_text_ext(v, &ctl_ext);` |
| `downstream` | function | `src/pv_live.c:797` | `* downstream (rp_evaluate rejects it). A bare <img> * with nothing to show keeps the old skip. */ const css_style...` |
| `engine` | function | `src/pv_live.c:1700` | `* layout engine (contiguous item gather) drops every cell onto its own row and          * a 2-col...` |
| `flow` | function | `src/pv_live.c:1569` | `* it is removed from flow (CSS 2.1 9.7), so neither a block change nor * a pending break may flush the band through...` |
| `height` | function | `src/pv_live.c:724` | `* times its height (jkanime's donghuas/ovas panes). */ lxb_dom_element_t *el = lxb_dom_interface_element(n);` |
| `inside` | function | `src/pv_live.c:126` | `* page inside (the top one collapses with the first child's margin), so a * margin-only body stays box-less. */...` |
| `it` | function | `src/pv_live.c:765` | `* pipeline never fetches it (render_doc/the painter look the frame up). */ int fr = snprintf(frame_src, sizeof...` |
| `line` | function | `src/pv_live.c:1709` | `* to paint an empty line (Wikipedia: 412 such runs = ~11000px of blank page);` |
| `pv_build_live` | function | `src/pv_live.c:10` | `pv_status pv_build_live(const hp_document *doc, int js_enabled, int reader,                      ...` |
| `px` | function | `src/pv_live.c:639` | `* the viewBox extent for intrinsic px (slashdot social-icon balloon). */                 if (iw <...` |
| `url` | function | `src/pv_live.c:35` | `* fetches and drops url()/@-rules). A NULL sheet is treated as empty by the css * module, so OOM here degrades to...` |
| `would` | function | `src/pv_live.c:1522` | `* one its text would (bg), like the element's own text. */ pv_set_bgcolor(v, bg);` |
| `_POSIX_C_SOURCE` | macro | `src/pv_media.c:6` | `#define _POSIX_C_SOURCE` |
| `acquire_page_sheet` | function | `src/pv_media.c:271` | `shc_sheet *acquire_page_sheet(lxb_dom_node_t *root, const char *extern_css,                      ...` |
| `ascii_ieq` | function | `src/pv_media.c:317` | `static int ascii_ieq(const char *s, const char *lit)` |
| `attr_dup` | function | `src/pv_media.c:329` | `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen)` |
| `attributes` | function | `src/pv_media.c:224` | `* carries those attributes (spec/css.md, "Root matcher"). */ int root_els_match(void *ctx, const ...` |
| `classify_input` | function | `src/pv_media.c:411` | `pv_input_type classify_input(const char *type)` |
| `collect_text` | function | `src/pv_media.c:387` | `char *collect_text(const lxb_dom_node_t *el)` |
| `dimensions` | function | `src/pv_media.c:156` | `* viewport dimensions (data: inline detection, <picture> <source> scanning). */ void srcset_first...` |
| `find_body` | function | `src/pv_media.c:188` | `lxb_dom_node_t *find_body(lxb_dom_node_t *root)` |
| `find_root_els` | function | `src/pv_media.c:195` | `pv_root_els find_root_els(lxb_dom_node_t *root)` |
| `form_for` | function | `src/pv_media.c:358` | `int form_for(const form_table *ft, const lxb_dom_node_t *n,                     const lxb_dom_nod...` |
| `forms_add` | function | `src/pv_media.c:338` | `int forms_add(form_table *ft, const lxb_dom_node_t *node)` |
| `forms_free` | function | `src/pv_media.c:310` | `void forms_free(form_table *ft)` |
| `present` | function | `src/pv_media.c:15` | `* when no width descriptors are present (density-only or bare URLs). */ void srcset_best_url(cons...` |
| `root_style_dup` | function | `src/pv_media.c:208` | `char *root_style_dup(const pv_root_els *roots)` |
| `srcset_slot_width` | function | `src/pv_media.c:110` | `int srcset_slot_width(const lxb_char_t *sizes, size_t slen,                               int vie...` |
| `string` | function | `src/pv_media.c:235` | `* Returns a heap string (caller frees) or NULL when neither carries a class —  * NULL simply mean...` |
| `under_unrendered` | function | `src/pv_media.c:374` | `static int under_unrendered(const lxb_dom_node_t *n, const lxb_dom_node_t *el)` |
| `_POSIX_C_SOURCE` | macro | `src/pv_style.c:6` | `#define _POSIX_C_SOURCE` |
| `box_reg_id_ex` | function | `src/pv_style.c:737` | `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,                ...` |
| `builder` | function | `src/pv_style.c:892` | `* unresolvable in this flat builder (no containing width in hand). box-sizing:border-box  * (the ...` |
| `cached_element_style` | function | `src/pv_style.c:574` | `css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,                    ...` |
| `cached_element_style_ref` | function | `src/pv_style.c:472` | `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,         ...` |
| `cached_pseudo_style` | function | `src/pv_style.c:814` | `css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,                     ...` |
| `clears_floats` | function | `src/pv_style.c:710` | `static int clears_floats(const css_style *cs)` |
| `contains_floats` | function | `src/pv_style.c:715` | `static int contains_floats(const lxb_dom_node_t *node, const css_style *cs,                      ...` |
| `css_replaced_h_fixed` | function | `src/pv_style.c:874` | `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,                          ...` |
| `css_to_fx_justify` | function | `src/pv_style.c:921` | `int css_to_fx_justify(css_justify j)` |
| `css_width_declared` | function | `src/pv_style.c:660` | `static int css_width_declared(const css_style *cs)` |
| `inherited_text_color` | function | `src/pv_style.c:639` | `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,                     ...` |
| `is_inline_container_style` | function | `src/pv_style.c:652` | `int is_inline_container_style(const css_style *cs)` |
| `none` | function | `src/pv_style.c:742` | `* inherited when it declares none (every hamburger bar and divider drawn as * a coloured empty box). A box cannot...` |
| `parent_is_author_container` | function | `src/pv_style.c:667` | `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,               ...` |
| `pseudo_inline_box` | function | `src/pv_style.c:20` | `int pseudo_inline_box(const css_style *ps)` |
| `pseudo_is_block` | function | `src/pv_style.c:38` | `int pseudo_is_block(const css_style *ps)` |
| `pseudo_is_oof` | function | `src/pv_style.c:11` | `int pseudo_is_oof(const css_style *ps)` |
| `pseudo_key` | function | `src/pv_style.c:44` | `const void *pseudo_key(const lxb_dom_node_t *el, int which)` |
| `pv_apply_pres_hints` | function | `src/pv_style.c:310` | `static void pv_apply_pres_hints(lxb_dom_element_t *el, css_style *cs)` |
| `pv_cache_find` | function | `src/pv_style.c:134` | `static long pv_cache_find(const pv_style_cache *cache, const lxb_dom_node_t *node)` |
| `pv_cache_put` | function | `src/pv_style.c:154` | `static void pv_cache_put(pv_style_cache *cache, const lxb_dom_node_t *node,                      ...` |
| `pv_cache_reindex` | function | `src/pv_style.c:56` | `static void pv_cache_reindex(pv_style_cache *c)` |
| `pv_cached_font_px` | function | `src/pv_style.c:149` | `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node)` |
| `pv_cell_table` | function | `src/pv_style.c:294` | `static lxb_dom_element_t *pv_cell_table(lxb_dom_element_t *el)` |
| `pv_cq_push` | function | `src/pv_style.c:227` | `static const cmq_container *pv_cq_push(pv_style_cache *cache, const lxb_dom_node_t *node,        ...` |
| `pv_hint_attr` | function | `src/pv_style.c:273` | `static const char *pv_hint_attr(void *ctx, const char *name, size_t *len)` |
| `pv_parent_element` | function | `src/pv_style.c:266` | `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el)` |
| `pv_ptr_hash` | function | `src/pv_style.c:48` | `static size_t pv_ptr_hash(const void *p)` |
| `pv_resolve_block_sizes` | function | `src/pv_style.c:390` | `static pv_def_h pv_resolve_block_sizes(css_style *cs, pv_def_h in)` |
| `pv_style_cache_free` | function | `src/pv_style.c:88` | `void pv_style_cache_free(pv_style_cache *c)` |
| `pv_style_cache_init` | function | `src/pv_style.c:66` | `int pv_style_cache_init(pv_style_cache *c)` |
| `pv_style_cache_reserve` | function | `src/pv_style.c:109` | `void pv_style_cache_reserve(pv_style_cache *c, size_t n)` |
| `pv_var_push` | function | `src/pv_style.c:204` | `static const cvr_chain *pv_var_push(pv_style_cache *cache, cvr_table *own,                       ...` |
| `settle_current_color` | function | `src/pv_style.c:698` | `static void settle_current_color(pv_box_def *d, const lxb_dom_node_t *node,                      ...` |
| `size` | function | `src/pv_style.c:852` | `* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */ void apply_css_...` |
| `subtree_is_oof` | function | `src/pv_style.c:832` | `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,                           pv...` |
| `pv_svg_markup` | function | `src/pv_svg_markup.c:117` | `char *pv_svg_markup(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache,      ...` |
| `svm_buf` | struct | `src/pv_svg_markup.c:16` | `` |
| `svm_escaped` | function | `src/pv_svg_markup.c:41` | `static void svm_escaped(svm_buf *o, const lxb_char_t *s, size_t n, int attr)` |
| `svm_node` | function | `src/pv_svg_markup.c:69` | `static void svm_node(svm_buf *o, const lxb_dom_node_t *n, int root, int depth,                   ...` |
| `svm_paint` | function | `src/pv_svg_markup.c:60` | `static void svm_paint(svm_buf *o, const char *name, int v)` |
| `svm_put` | function | `src/pv_svg_markup.c:22` | `static void svm_put(svm_buf *o, const char *s, size_t n)` |
| `svm_puts` | function | `src/pv_svg_markup.c:38` | `static void svm_puts(svm_buf *o, const char *s)` |
| `place` | function | `src/render_doc.c:257` | `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...` |
| `rd_at` | function | `src/render_doc.c:810` | `const rd_block *rd_at(const rd_doc *d, size_t i)` |
| `rd_block_heading_level` | function | `src/render_doc.c:847` | `int rd_block_heading_level(const rd_block *b)` |
| `rd_block_tag` | function | `src/render_doc.c:858` | `const char *rd_block_tag(const rd_block *b)` |
| `rd_box_at` | function | `src/render_doc.c:819` | `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)` |
| `rd_box_count` | function | `src/render_doc.c:815` | `size_t rd_box_count(const rd_doc *d)` |
| `rd_build` | function | `src/render_doc.c:313` | `rd_status rd_build(const pv_view *view, rdp_caps caps,                    const char *top_level_u...` |
| `rd_canvas_find` | function | `src/render_doc.c:801` | `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)` |
| `rd_cont_at` | function | `src/render_doc.c:828` | `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)` |
| `rd_cont_count` | function | `src/render_doc.c:824` | `size_t rd_cont_count(const rd_doc *d)` |
| `rd_copy_font` | function | `src/render_doc.c:217` | `static int rd_copy_font(rd_block *lb, const pv_run *r)` |
| `rd_count` | function | `src/render_doc.c:806` | `size_t rd_count(const rd_doc *d)` |
| `rd_free` | function | `src/render_doc.c:783` | `void rd_free(rd_doc *d)` |
| `rd_image_fail_label` | function | `src/render_doc.c:924` | `const char *rd_image_fail_label(img_fail_reason reason)` |
| `rd_image_label` | function | `src/render_doc.c:913` | `const char *rd_image_label(rdp_img_decision d)` |
| `rd_input_invisible` | function | `src/render_doc.c:909` | `int rd_input_invisible(int input_type)` |
| `rd_input_label` | function | `src/render_doc.c:889` | `const char *rd_input_label(int input_type)` |
| `rd_kind_name` | function | `src/render_doc.c:833` | `const char *rd_kind_name(rd_kind k)` |
| `rd_push` | function | `src/render_doc.c:60` | `static int rd_push(rd_doc *d, rd_kind kind, int heading_level, int block_break,                  ...` |
| `rd_push_input` | function | `src/render_doc.c:229` | `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)` |
| `resolve_image_decision` | function | `src/render_doc.c:267` | `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,         ...` |
| `too` | function | `src/render_doc.c:301` | `* that would not fit is cleared too (never truncated-and-fetched). */ static void gate_box_image_...` |
| `unset` | function | `src/render_doc.c:745` | `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...` |
| `utf8_sanitized_dup` | function | `src/render_doc.c:28` | `static char *utf8_sanitized_dup(const char *s)` |
| `rdp_caps_safe` | function | `src/render_policy.c:17` | `rdp_caps rdp_caps_safe(void)` |
| `rdp_image_decision` | function | `src/render_policy.c:28` | `rdp_img_decision rdp_image_decision(rdp_caps caps,                                     const char...` |
| `rdp_images_warning` | function | `src/render_policy.c:71` | `const char *rdp_images_warning(void)` |
| `rdp_img_reason` | function | `src/render_policy.c:60` | `const char *rdp_img_reason(rdp_img_decision d)` |
| `rdp_is_tracking_pixel` | function | `src/render_policy.c:22` | `int rdp_is_tracking_pixel(int w, int h)` |
| `_POSIX_C_SOURCE` | macro | `src/renderer.c:7` | `#define _POSIX_C_SOURCE` |
| `child_render` | function | `src/renderer.c:25` | `static void child_render(int wfd, const char *html, size_t len)` |
| `rd_render_html` | function | `src/renderer.c:70` | `rd_status rd_render_html(const char *html, size_t len, rd_result *out)` |
| `rd_result_free` | function | `src/renderer.c:120` | `void rd_result_free(rd_result *out)` |
| `read_field` | function | `src/renderer.c:53` | `static int read_field(int fd, char **out, size_t *out_len)` |
| `write_full` | function | `src/renderer.c:40` | `&& write_full(wfd, &tl, sizeof tl) == 0 && (tl == 0 \|\| write_full(wfd, title, tl) == 0) && write_full(wfd, &xl...` |
| `ACCEPT_DOC` | macro | `src/req_meta.c:9` | `#define ACCEPT_DOC` |
| `ACCEPT_FONT` | macro | `src/req_meta.c:11` | `#define ACCEPT_FONT` |
| `ACCEPT_IMAGE` | macro | `src/req_meta.c:10` | `#define ACCEPT_IMAGE` |
| `ACCEPT_MEDIA` | macro | `src/req_meta.c:12` | `#define ACCEPT_MEDIA` |
| `attr_of` | function | `src/req_meta.c:220` | `static int attr_of(const char *p, const char *e, const char *name, const char **v, size_t *vn)` |
| `authority_of` | function | `src/req_meta.c:44` | `static int authority_of(const char *url, const char **scheme, const char **a, const char **b)` |
| `dest_row` | struct | `src/req_meta.c:14` | `` |
| `full_url` | function | `src/req_meta.c:127` | `static int full_url(const char *initiator, const char *oi, char *out, size_t cap)` |
| `origin_is_overlay` | function | `src/req_meta.c:108` | `static int origin_is_overlay(const char *origin)` |
| `origin_only` | function | `src/req_meta.c:117` | `static int origin_only(const char *oi, char *out, size_t cap)` |
| `rp_token` | function | `src/req_meta.c:182` | `static rqm_rpolicy rp_token(const char *s, size_t n)` |
| `rqm_accept` | function | `src/req_meta.c:36` | `const char *rqm_accept(rqm_dest d)` |
| `rqm_dest_line` | function | `src/req_meta.c:40` | `const char *rqm_dest_line(rqm_dest d)` |
| `rqm_dest_token` | function | `src/req_meta.c:37` | `const char *rqm_dest_token(rqm_dest d)` |
| `rqm_get_ask` | function | `src/req_meta.c:317` | `rqm_ask rqm_get_ask(void)` |
| `rqm_is_navigation` | function | `src/req_meta.c:41` | `int rqm_is_navigation(rqm_dest d)` |
| `rqm_mode` | function | `src/req_meta.c:38` | `const char *rqm_mode(rqm_dest d)` |
| `rqm_origin` | function | `src/req_meta.c:282` | `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method,        ...` |
| `rqm_origin_of` | function | `src/req_meta.c:61` | `int rqm_origin_of(const char *url, char *out, size_t cap)` |
| `rqm_priority` | function | `src/req_meta.c:39` | `const char *rqm_priority(rqm_dest d)` |
| `rqm_referer` | function | `src/req_meta.c:170` | `int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap)` |
| `rqm_referer_policy` | function | `src/req_meta.c:143` | `int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p,      ...` |
| `rqm_rp_from_html` | function | `src/req_meta.c:251` | `rqm_rpolicy rqm_rp_from_html(const char *html, size_t n)` |
| `rqm_rp_meta` | function | `src/req_meta.c:204` | `rqm_rpolicy rqm_rp_meta(const char *s, size_t n)` |
| `rqm_rp_parse` | function | `src/req_meta.c:190` | `rqm_rpolicy rqm_rp_parse(const char *s, size_t n)` |
| `rqm_set_ask` | function | `src/req_meta.c:316` | `rqm_ask rqm_set_ask(rqm_ask a)` |
| `rqm_site_of` | function | `src/req_meta.c:86` | `rqm_site rqm_site_of(const char *initiator, const char *target)` |
| `rqm_site_token` | function | `src/req_meta.c:97` | `const char *rqm_site_token(rqm_site s)` |
| `rqm_take_dest` | function | `src/req_meta.c:302` | `const char *rqm_take_dest(const char *block, rqm_dest *d)` |
| `ws_char` | function | `src/req_meta.c:179` | `static int ws_char(char c)` |
| `RP_MAX_HOST` | macro | `src/request_policy.c:17` | `#define RP_MAX_HOST` |
| `RP_MAX_LABELS` | macro | `src/request_policy.c:18` | `#define RP_MAX_LABELS` |
| `ci_starts_with` | function | `src/request_policy.c:26` | `static int ci_starts_with(const char *s, const char *prefix)` |
| `hdr_forbidden` | function | `src/request_policy.c:184` | `static int hdr_forbidden(const char *n, size_t len)` |
| `hdr_lower` | function | `src/request_policy.c:162` | `static int hdr_lower(int c)` |
| `hdr_name_has_prefix` | function | `src/request_policy.c:171` | `static int hdr_name_has_prefix(const char *a, size_t alen, const char *lit)` |
| `hdr_name_ieq` | function | `src/request_policy.c:164` | `static int hdr_name_ieq(const char *a, size_t alen, const char *lit)` |
| `hdr_token_char` | function | `src/request_policy.c:178` | `static int hdr_token_char(unsigned char c)` |
| `lower` | function | `src/request_policy.c:22` | `static char lower(char c)` |
| `psl_cmp` | function | `src/request_policy.c:36` | `static int psl_cmp(const void *key, const void *elem)` |
| `psl_in` | function | `src/request_policy.c:40` | `static int psl_in(const char *const *arr, size_t n, const char *key)` |
| `public_suffix_labels` | function | `src/request_policy.c:48` | `static size_t public_suffix_labels(const char *host, const size_t *off, size_t n)` |
| `rp_evaluate` | function | `src/request_policy.c:143` | `rp_decision rp_evaluate(const char *top_level_url, const char *request_url)` |
| `rp_host_of` | function | `src/request_policy.c:76` | `int rp_host_of(const char *url, char *out, size_t out_size)` |
| `rp_same_site` | function | `src/request_policy.c:134` | `int rp_same_site(const char *top_level_url, const char *request_url)` |
| `rp_sanitize_request_headers` | function | `src/request_policy.c:197` | `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap)` |
| `rp_site_of` | function | `src/request_policy.c:102` | `int rp_site_of(const char *host, char *out, size_t out_size)` |
| `clamp_coord` | function | `src/scroll_req.c:10` | `static int32_t clamp_coord(double v)` |
| `clamp_count` | function | `src/scroll_req.c:17` | `static int32_t clamp_count(size_t n)` |
| `coord_ok` | function | `src/scroll_req.c:33` | `static int coord_ok(int32_t v)` |
| `element_scroll` | function | `src/scroll_req.c:60` | `static double element_scroll(int block, double cur, double h, double pt, double pb,              ...` |
| `srq_decode` | function | `src/scroll_req.c:37` | `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out)` |
| `srq_encode` | function | `src/scroll_req.c:21` | `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N])` |
| `srq_smooth` | function | `src/scroll_req.c:110` | `int srq_smooth(const srq_req *r, int root_smooth)` |
| `srq_target` | function | `src/scroll_req.c:80` | `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom,             ...` |
| `SF_GUARD_HOST_MAX` | macro | `src/secure_fetch.c:532` | `#define SF_GUARD_HOST_MAX` |
| `SF_RCACHE_SLOTS` | macro | `src/secure_fetch.c:1366` | `#define SF_RCACHE_SLOTS` |
| `SF_RCACHE_TTL_S` | macro | `src/secure_fetch.c:1367` | `#define SF_RCACHE_TTL_S` |
| `_POSIX_C_SOURCE` | macro | `src/secure_fetch.c:12` | `#define _POSIX_C_SOURCE` |
| `add_header` | function | `src/secure_fetch.c:933` | `static int add_header(struct curl_slist **h, const char *line)` |
| `add_header_kv` | function | `src/secure_fetch.c:947` | `static int add_header_kv(struct curl_slist **h, const char *name, const char *value)` |
| `body_sink` | struct | `src/secure_fetch.c:509` | `` |
| `ci_index` | function | `src/secure_fetch.c:63` | `static long ci_index(const char *haystack, const char *needle)` |
| `ci_starts_with` | function | `src/secure_fetch.c:51` | `static int ci_starts_with(const char *haystack, const char *prefix)` |
| `configuration` | function | `src/secure_fetch.c:1242` | `* configuration (version, curves, ciphers, verification) matches, and sf_enforce_policy still * runs on the live...` |
| `copy_bounded` | function | `src/secure_fetch.c:569` | `static void copy_bounded(char *dst, size_t dstsz, const char *src)` |
| `copy_checked` | function | `src/secure_fetch.c:358` | `static int copy_checked(char *dst, size_t dstsz, const char *src)` |
| `database` | function | `src/secure_fetch.c:584` | `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...` |
| `fetch_ctx` | struct | `src/secure_fetch.c:534` | `` |
| `get_negotiated_group_name` | function | `src/secure_fetch.c:580` | `static const char *get_negotiated_group_name(SSL *ssl)` |
| `group` | function | `src/secure_fetch.c:598` | `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);` |
| `header_cb` | function | `src/secure_fetch.c:649` | `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)` |
| `header_value_clean` | function | `src/secure_fetch.c:264` | `static int header_value_clean(const char *s)` |
| `inspect_chain` | function | `src/secure_fetch.c:748` | `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)` |
| `list` | function | `src/secure_fetch.c:1047` | `* group list (a test forcing a classical KE) is honoured. */ curl_easy_setopt(curl, CURLOPT_SSL_EC_CURVES...` |
| `module` | function | `src/secure_fetch.c:432` | `* pure url module (DRY);` |
| `name_is_pq_sig` | function | `src/secure_fetch.c:738` | `static int name_is_pq_sig(int pknid)` |
| `progress` | function | `src/secure_fetch.c:518` | `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);` |
| `rcache_put_ram` | function | `src/secure_fetch.c:1399` | `static int rcache_put_ram(const char *from, const char *to, time_t now)` |
| `redirect` | function | `src/secure_fetch.c:1096` | `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a      * different orig...` |
| `refused` | function | `src/secure_fetch.c:806` | `* a private peer is then refused (fail closed). */ static void sf_guard_init(fetch_ctx *ctx, cons...` |
| `sf_accept_encoding` | function | `src/secure_fetch.c:941` | `static const char *sf_accept_encoding(void)` |
| `sf_accept_language_or_default` | function | `src/secure_fetch.c:274` | `const char *sf_accept_language_or_default(const char *lang)` |
| `sf_add_request_meta` | function | `src/secure_fetch.c:956` | `static int sf_add_request_meta(struct curl_slist **hdrs, const char *url, const sf_config *local,...` |
| `sf_attempt_get` | function | `src/secure_fetch.c:1721` | `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,         ...` |
| `sf_attempt_post` | function | `src/secure_fetch.c:1727` | `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,        ...` |
| `sf_check_chain_policy` | function | `src/secure_fetch.c:317` | `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)` |
| `sf_check_group_is_pq` | function | `src/secure_fetch.c:308` | `sf_status sf_check_group_is_pq(const char *negotiated_group)` |
| `sf_check_tls_version` | function | `src/secure_fetch.c:303` | `sf_status sf_check_tls_version(const char *negotiated_version)` |
| `sf_ci_prefix` | function | `src/secure_fetch.c:439` | `static int sf_ci_prefix(const char *s, const char *p)` |
| `sf_config_default` | function | `src/secure_fetch.c:233` | `sf_config sf_config_default(void)` |
| `sf_cookie_header_for` | function | `src/secure_fetch.c:183` | `size_t sf_cookie_header_for(const char *url, char *out, size_t outsz)` |
| `sf_cookie_line_matches` | function | `src/secure_fetch.c:113` | `int sf_cookie_line_matches(const char *line, const char *host, const char *path,                 ...` |
| `sf_cookie_put` | function | `src/secure_fetch.c:212` | `void sf_cookie_put(const char *url, const char *namevalue)` |
| `sf_document_url` | function | `src/secure_fetch.c:374` | `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)` |
| `sf_downgrade_of` | function | `src/secure_fetch.c:1712` | `static int sf_downgrade_of(sf_policy p)` |
| `sf_enforce_policy` | function | `src/secure_fetch.c:327` | `sf_status sf_enforce_policy(const char *tls_version, const char *group,                          ...` |
| `sf_fallback_policy` | function | `src/secure_fetch.c:1691` | `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)` |
| `sf_get` | function | `src/secure_fetch.c:1346` | `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)` |
| `sf_get_follow` | function | `src/secure_fetch.c:1457` | `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,                 ...` |
| `sf_get_follow_navigable` | function | `src/secure_fetch.c:1754` | `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,             ...` |
| `sf_global_init` | function | `src/secure_fetch.c:92` | `void sf_global_init(void)` |
| `sf_guard_opensocket` | function | `src/secure_fetch.c:833` | `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,                    ...` |
| `sf_guard_prereq` | function | `src/secure_fetch.c:860` | `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,            ...` |
| `sf_header_value` | function | `src/secure_fetch.c:387` | `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)` |
| `sf_impersonate_kex_groups` | function | `src/secure_fetch.c:278` | `const char *sf_impersonate_kex_groups(void)` |
| `sf_impersonate_tls13_ciphers` | function | `src/secure_fetch.c:279` | `const char *sf_impersonate_tls13_ciphers(void)` |
| `sf_is_redirect_code` | function | `src/secure_fetch.c:367` | `int sf_is_redirect_code(long http_code)` |
| `sf_may_resend` | function | `src/secure_fetch.c:1687` | `int sf_may_resend(int idempotent, int request_sent)` |
| `sf_navigable` | function | `src/secure_fetch.c:1732` | `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,            ...` |
| `sf_parse_location_header` | function | `src/secure_fetch.c:409` | `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)` |
| `sf_perform` | function | `src/secure_fetch.c:1337` | `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,             ...` |
| `sf_perform_once` | function | `src/secure_fetch.c:1153` | `static sf_status sf_perform_once(const char *url, const sf_config *cfg, sf_response *out,        ...` |
| `sf_post` | function | `src/secure_fetch.c:1350` | `sf_status sf_post(const char *url, const sf_config *cfg,                   const void *body, size...` |
| `sf_post_navigable` | function | `src/secure_fetch.c:1759` | `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,                   ...` |
| `sf_rcache_clear` | function | `src/secure_fetch.c:1380` | `void sf_rcache_clear(void)` |
| `sf_rcache_entry` | struct | `src/secure_fetch.c:1369` | `` |
| `sf_rcache_get` | function | `src/secure_fetch.c:1428` | `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)` |
| `sf_rcache_put` | function | `src/secure_fetch.c:1418` | `int sf_rcache_put(const char *from, const char *to, time_t now)` |
| `sf_rcache_set_backing` | function | `src/secure_fetch.c:1391` | `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)` |
| `sf_resolve_redirect` | function | `src/secure_fetch.c:427` | `sf_status sf_resolve_redirect(const char *base_url, const char *location,                        ...` |
| `sf_response_free` | function | `src/secure_fetch.c:479` | `void sf_response_free(sf_response *resp)` |

Next: [SYMBOLS_p18.md](SYMBOLS_p18.md)
