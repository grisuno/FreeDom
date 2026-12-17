# Symbols (page 8 of 26)
Previous: [SYMBOLS_p7.md](SYMBOLS_p7.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `bx_display` | function | `include/page_view.h:262` | `* bx_display (flex/grid);` |
| `cause` | function | `include/page_view.h:1058` | `* cause (spec/css_drops.md). Builds no view and changes nothing -- it exists so * "what is this page's CSS losing?"...` |
| `container` | function | `include/page_view.h:261` | `* cont_id groups runs of one container (-1 = none);` |
| `declare` | function | `include/page_view.h:935` | `* margin the author did not declare (px or %), 0 on a declared side (the body's * own box, or nothing for 0, owns...` |
| `default` | function | `include/page_view.h:1126` | `* structure is carried by default (not gated by caps.css). */ void pv_set_indent(pv_view *v, int indent);` |
| `form` | function | `include/page_view.h:1089` | `* form (-1 if none);` |
| `itself` | function | `include/page_view.h:390` | `* by itself (bx_width_cap2);` |
| `kind` | type_alias | `include/page_view.h:148` | `typedef struct pv_run { pv_kind kind;` |
| `node` | type_alias | `include/page_view.h:1419` | `typedef struct pv_canvas { int32_t node;` |
| `nonzero` | function | `include/page_view.h:947` | `* when nonzero (JS allowed for this page) the <noscript> subtree is suppressed. */ pv_status pv_build_ex(const...` |
| `order` | function | `include/page_view.h:326` | `* groups the runs of ONE floated element in document order (-1 = not in a float);` |
| `parent_id` | type_alias | `include/page_view.h:499` | `typedef struct pv_box_def { int parent_id;` |
| `parent_id` | type_alias | `include/page_view.h:846` | `typedef struct pv_cont_def { int parent_id;` |
| `policy` | function | `include/page_view.h:962` | `* TRUSTED parent under full network policy (spec/tab.md §8) -- page_view stays * pure and never fetches. The...` |
| `pv_at` | function | `include/page_view.h:1397` | `const pv_run *pv_at(const pv_view *v, size_t i);` |
| `pv_box_at` | function | `include/page_view.h:1402` | `const pv_box_def *pv_box_at(const pv_view *v, size_t i);` |
| `pv_box_count` | function | `include/page_view.h:1401` | `size_t pv_box_count(const pv_view *v);` |
| `pv_box_def` | struct | `include/page_view.h:499` | `` |
| `pv_canvas` | struct | `include/page_view.h:1419` | `` |
| `pv_canvas_at` | function | `include/page_view.h:1430` | `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i);` |
| `pv_canvas_clear` | function | `include/page_view.h:1431` | `void pv_canvas_clear(pv_view *v);` |
| `pv_canvas_count` | function | `include/page_view.h:1429` | `size_t pv_canvas_count(const pv_view *v);` |
| `pv_canvas_find` | function | `include/page_view.h:1428` | `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node);` |
| `pv_canvas_src_node` | function | `include/page_view.h:1433` | `int32_t pv_canvas_src_node(const char *src);` |
| `pv_computed` | type_alias | `include/page_view.h:1039` | `typedef struct pv_computed pv_computed;` |
| `pv_computed_free` | function | `include/page_view.h:1054` | `void pv_computed_free(pv_computed *pc);` |
| `pv_computed_get` | function | `include/page_view.h:1051` | `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st, double *font_px, int *inherited_color);` |
| `pv_computed_new` | function | `include/page_view.h:1040` | `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css, size_t extern_len...` |
| `pv_computed_new_cached` | function | `include/page_view.h:1043` | `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark, const char *extern_css, size_t...` |
| `pv_cont_at` | function | `include/page_view.h:1368` | `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i);` |
| `pv_cont_count` | function | `include/page_view.h:1367` | `size_t pv_cont_count(const pv_view *v);` |
| `pv_cont_def` | struct | `include/page_view.h:847` | `` |
| `pv_count` | function | `include/page_view.h:1396` | `size_t pv_count(const pv_view *v);` |
| `pv_cq_src` | struct | `include/page_view.h:1003` | `` |
| `pv_form_method` | enum | `include/page_view.h:134` | `` |
| `pv_free` | function | `include/page_view.h:1393` | `void pv_free(pv_view *v);` |
| `pv_input_type` | enum | `include/page_view.h:114` | `` |
| `pv_kind` | enum | `include/page_view.h:98` | `` |
| `pv_new` | function | `include/page_view.h:1070` | `pv_view *pv_new(void);` |
| `pv_node_ids` | struct | `include/page_view.h:1023` | `` |
| `pv_placeholder_color` | function | `include/page_view.h:1386` | `int pv_placeholder_color(const css_style *ph);` |
| `pv_run` | struct | `include/page_view.h:148` | `` |
| `pv_set_bgcolor` | function | `include/page_view.h:1136` | `void pv_set_bgcolor(pv_view *v, int bg_rgb);` |
| `pv_set_block_id` | function | `include/page_view.h:1326` | `void pv_set_block_id(pv_view *v, int block_id);` |
| `pv_set_block_node` | function | `include/page_view.h:1340` | `void pv_set_block_node(pv_view *v, dom_node_id id);` |
| `pv_set_box` | function | `include/page_view.h:1305` | `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);` |
| `pv_set_box_maxw` | function | `include/page_view.h:1316` | `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);` |
| `pv_set_box_pct` | function | `include/page_view.h:1311` | `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);` |
| `pv_set_br_line` | function | `include/page_view.h:1352` | `void pv_set_br_line(pv_view *v, int br_line);` |
| `pv_set_color` | function | `include/page_view.h:1129` | `void pv_set_color(pv_view *v, int fg_rgb);` |
| `pv_set_cont_box` | function | `include/page_view.h:1265` | `void pv_set_cont_box(pv_view *v, int cont_box_id);` |
| `pv_set_cont_item` | function | `include/page_view.h:1281` | `void pv_set_cont_item(pv_view *v, int cont_item);` |
| `pv_set_emphasis` | function | `include/page_view.h:1121` | `void pv_set_emphasis(pv_view *v, int bold, int italic);` |
| `pv_set_flex` | function | `include/page_view.h:1274` | `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...` |
| `pv_set_flex_mauto` | function | `include/page_view.h:1277` | `void pv_set_flex_mauto(pv_view *v, int mauto);` |
| `pv_set_float` | function | `include/page_view.h:1295` | `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...` |
| `pv_set_float_w` | function | `include/page_view.h:1292` | `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...` |
| `pv_set_grad_text` | function | `include/page_view.h:1235` | `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4);` |
| `pv_set_grid` | function | `include/page_view.h:1266` | `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);` |
| `pv_set_grid_area` | function | `include/page_view.h:1255` | `void pv_set_grid_area(pv_view *v, int row_start, int col_start);` |
| `pv_set_grid_rows` | function | `include/page_view.h:1256` | `void pv_set_grid_rows(pv_view *v, int grid_rows);` |
| `pv_set_input_checked` | function | `include/page_view.h:1372` | `void pv_set_input_checked(pv_view *v, int checked);` |
| `pv_set_input_extent` | function | `include/page_view.h:1376` | `void pv_set_input_extent(pv_view *v, int cols, int rows);` |
| `pv_set_input_placeholder` | function | `include/page_view.h:1377` | `void pv_set_input_placeholder(pv_view *v, int ph_color);` |
| `pv_set_input_select_opts` | function | `include/page_view.h:1390` | `void pv_set_input_select_opts(pv_view *v, const char *select_opts);` |
| `pv_set_justify_self` | function | `include/page_view.h:1337` | `void pv_set_justify_self(pv_view *v, int justify_self);` |
| `pv_set_node_id` | function | `include/page_view.h:1321` | `void pv_set_node_id(pv_view *v, dom_node_id node_id);` |
| `pv_set_oof` | function | `include/page_view.h:1334` | `void pv_set_oof(pv_view *v, int oof);` |
| `pv_set_own_box` | function | `include/page_view.h:1330` | `void pv_set_own_box(pv_view *v, int box_id);` |
| `pv_set_row_span` | function | `include/page_view.h:1251` | `void pv_set_row_span(pv_view *v, int row_span);` |
| `pv_set_text_ext` | function | `include/page_view.h:1229` | `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);` |
| `pv_set_text_style` | function | `include/page_view.h:1145` | `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);` |
| `pv_set_ua_tag` | function | `include/page_view.h:1261` | `void pv_set_ua_tag(pv_view *v, int ua_tag);` |
| `pv_status` | enum | `include/page_view.h:34` | `` |
| `pv_svg_append_root_attrs` | function | `include/page_view.h:1383` | `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);` |
| `pv_text_ext` | struct | `include/page_view.h:1161` | `` |
| `pv_text_ext_reset` | function | `include/page_view.h:1214` | `void pv_text_ext_reset(pv_text_ext *e);` |
| `pv_view` | struct | `include/page_view.h:898` | `` |
| `resolved` | function | `include/page_view.h:954` | `* author CSS is still resolved (the presentation layer decides whether to apply it). * pv_build_ex is pv_build_full...` |
| `run` | function | `include/page_view.h:1238` | `* run (cont_id, the bx_display, the parsed gap/justify/cols, plus flex-wrap/ * row-gap/align-items). No-op on an...` |
| `scale` | function | `include/page_view.h:682` | `* scale(1)) and rotate in whole degrees (transform_rotate);` |
| `shc_cache` | struct | `include/page_view.h:992` | `` |
| `tree` | function | `include/page_view.h:727` | `* box tree (a mask covers its whole subtree);` |
| `word_spacing` | type_alias | `include/page_view.h:1161` | `typedef struct pv_text_ext { int font_family, text_transform, letter_spacing, word_spacing;` |
| `FREEDOM_PDF_EXPORT_H` | macro | `include/pdf_export.h:2` | `#define FREEDOM_PDF_EXPORT_H` |
| `PE_EXT` | macro | `include/pdf_export.h:29` | `#define PE_EXT` |
| `PE_EXT_PNG` | macro | `include/pdf_export.h:30` | `#define PE_EXT_PNG` |
| `PE_FALLBACK_NAME` | macro | `include/pdf_export.h:31` | `#define PE_FALLBACK_NAME` |
| `PE_NAME_MAX` | macro | `include/pdf_export.h:28` | `#define PE_NAME_MAX` |
| `fallback` | function | `include/pdf_export.h:46` | `* fallback (PE_ERR_OVERFLOW, out left empty). title == NULL is treated as empty. * Does NOT append the extension...` |
| `literal` | function | `include/pdf_export.h:52` | `* trusted literal (e.g. PE_EXT / PE_EXT_PNG);` |
| `pe_paginate` | function | `include/pdf_export.h:70` | `size_t pe_paginate(const double *tops, const double *heights, size_t n, double page_h, int *out_page, double...` |
| `pe_status` | enum | `include/pdf_export.h:33` | `` |
| `trusted` | function | `include/pdf_export.h:51` | `* dir is trusted (chosen by the app from XDG/$HOME);` |
| `FREEDOM_PERF_TRACE_H` | macro | `include/perf_trace.h:2` | `#define FREEDOM_PERF_TRACE_H` |
| `PT_MAX_SAMPLES` | macro | `include/perf_trace.h:32` | `#define PT_MAX_SAMPLES` |
| `order` | enum | `include/perf_trace.h:71` | `` |
| `pt_count` | function | `include/perf_trace.h:57` | `size_t pt_count(const pt_trace *t, pt_stage stage);` |
| `pt_elapsed_us` | function | `include/perf_trace.h:50` | `uint64_t pt_elapsed_us(uint64_t start_us, uint64_t end_us);` |
| `pt_format` | function | `include/perf_trace.h:76` | `size_t pt_format(const pt_trace *t, char *buf, size_t cap);` |
| `pt_init` | function | `include/perf_trace.h:46` | `void pt_init(pt_trace *t);` |
| `pt_last_us` | function | `include/perf_trace.h:60` | `uint64_t pt_last_us(const pt_trace *t, pt_stage stage);` |
| `pt_max_us` | function | `include/perf_trace.h:64` | `uint64_t pt_max_us(const pt_trace *t, pt_stage stage);` |
| `pt_median_us` | function | `include/perf_trace.h:65` | `uint64_t pt_median_us(const pt_trace *t, pt_stage stage);` |
| `pt_min_us` | function | `include/perf_trace.h:63` | `uint64_t pt_min_us(const pt_trace *t, pt_stage stage);` |
| `pt_record` | function | `include/perf_trace.h:54` | `void pt_record(pt_trace *t, pt_stage stage, uint64_t elapsed_us);` |
| `pt_stage_name` | function | `include/perf_trace.h:69` | `const char *pt_stage_name(pt_stage stage);` |
| `pt_stage_stats` | struct | `include/perf_trace.h:34` | `` |
| `pt_trace` | struct | `include/perf_trace.h:41` | `` |
| `samples` | type_alias | `include/perf_trace.h:33` | `typedef struct pt_stage_stats { uint64_t samples[PT_MAX_SAMPLES];` |
| `stage` | type_alias | `include/perf_trace.h:40` | `typedef struct pt_trace { pt_stage_stats stage[PT_STAGE_COUNT];` |
| `FREEDOM_POPUP_LINK_H` | macro | `include/popup_link.h:2` | `#define FREEDOM_POPUP_LINK_H` |
| `PL_MAX_LINKS` | macro | `include/popup_link.h:17` | `#define PL_MAX_LINKS` |
| `PL_MAX_TOKEN` | macro | `include/popup_link.h:18` | `#define PL_MAX_TOKEN` |
| `PL_REL_MAX` | macro | `include/popup_link.h:19` | `#define PL_REL_MAX` |
| `dest` | type_alias | `include/popup_link.h:30` | `typedef struct pl_note { uint32_t dest;` |
| `e` | type_alias | `include/popup_link.h:26` | `typedef struct pl_table { pl_link_entry e[PL_MAX_LINKS];` |
| `opener` | type_alias | `include/popup_link.h:20` | `typedef struct pl_link_entry { uint32_t opener;` |
| `pl_gone` | function | `include/popup_link.h:51` | `size_t pl_gone(pl_table *t, uint32_t uid, pl_note *out, size_t cap);` |
| `pl_init` | function | `include/popup_link.h:32` | `void pl_init(pl_table *t);` |
| `pl_link` | function | `include/popup_link.h:36` | `int pl_link(pl_table *t, uint32_t opener_uid, uint32_t popup_uid, int token);` |
| `pl_link_entry` | struct | `include/popup_link.h:21` | `` |
| `pl_note` | struct | `include/popup_link.h:30` | `` |
| `pl_opener_of` | function | `include/popup_link.h:39` | `int pl_opener_of(const pl_table *t, uint32_t popup_uid, uint32_t *opener_uid, int *token);` |
| `pl_popup_of` | function | `include/popup_link.h:42` | `uint32_t pl_popup_of(const pl_table *t, uint32_t opener_uid, int token);` |
| `pl_route` | function | `include/popup_link.h:46` | `int pl_route(const pl_table *t, uint32_t from_uid, int id, uint32_t *dest_uid, char *rel, size_t cap);` |
| `pl_table` | struct | `include/popup_link.h:27` | `` |
| `FREEDOM_PQ_SEAL_H` | macro | `include/pq_seal.h:2` | `#define FREEDOM_PQ_SEAL_H` |
| `PQS_CT_LEN` | macro | `include/pq_seal.h:22` | `#define PQS_CT_LEN` |
| `PQS_MAGIC` | macro | `include/pq_seal.h:20` | `#define PQS_MAGIC` |
| `PQS_MAGIC_LEN` | macro | `include/pq_seal.h:21` | `#define PQS_MAGIC_LEN` |
| `pqs_buf_free` | function | `include/pq_seal.h:51` | `void pqs_buf_free(uint8_t *buf, size_t len);` |
| `pqs_free` | function | `include/pq_seal.h:41` | `void pqs_free(pqs_keys *k);` |
| `pqs_keys` | type_alias | `include/pq_seal.h:33` | `typedef struct pqs_keys pqs_keys;` |
| `pqs_status` | enum | `include/pq_seal.h:24` | `` |
| `FREEDOM_PREFETCH_H` | macro | `include/prefetch.h:2` | `#define FREEDOM_PREFETCH_H` |
| `PF_MAX_IMPORTS` | macro | `include/prefetch.h:51` | `#define PF_MAX_IMPORTS` |
| `PF_MAX_JOBS` | macro | `include/prefetch.h:50` | `#define PF_MAX_JOBS` |
| `PF_MAX_REFS` | macro | `include/prefetch.h:48` | `#define PF_MAX_REFS` |
| `PF_MAX_THREADS` | macro | `include/prefetch.h:49` | `#define PF_MAX_THREADS` |
| `PF_SPEC_MAX` | macro | `include/prefetch.h:52` | `#define PF_SPEC_MAX` |
| `fetch` | function | `include/prefetch.h:134` | `* claiming jobs and running fetch(ctx, "GET", url, ...). Returns 0 on success or * -1 when no thread could start...` |
| `inner` | type_alias | `include/prefetch.h:161` | `typedef struct pf_gated_fetch { pf_fetch_fn inner;` |
| `jobs` | type_alias | `include/prefetch.h:91` | `typedef struct pf_pool { pf_job jobs[PF_MAX_JOBS];` |
| `kind` | type_alias | `include/prefetch.h:43` | `typedef struct pf_ref { pf_kind kind;` |
| `pf_find_importmap` | function | `include/prefetch.h:117` | `int pf_find_importmap(const char *html, size_t len, size_t *start, size_t *n);` |
| `pf_gated_fetch` | struct | `include/prefetch.h:161` | `` |
| `pf_job` | struct | `include/prefetch.h:81` | `` |
| `pf_job_state` | enum | `include/prefetch.h:74` | `` |
| `pf_kind` | enum | `include/prefetch.h:35` | `` |
| `pf_list` | struct | `include/prefetch.h:54` | `` |
| `pf_list_free` | function | `include/prefetch.h:64` | `void pf_list_free(pf_list *l);` |
| `pf_pool` | struct | `include/prefetch.h:92` | `` |
| `pf_pool_add` | function | `include/prefetch.h:129` | `int pf_pool_add(pf_pool *p, const char *url);` |
| `pf_pool_finish` | function | `include/prefetch.h:153` | `void pf_pool_finish(pf_pool *p);` |
| `pf_pool_take` | function | `include/prefetch.h:147` | `int pf_pool_take(pf_pool *p, const char *url, int *rc, int *status, char **body, size_t *len, char **ctype);` |
| `pf_pooled_fetch` | function | `include/prefetch.h:167` | `int pf_pooled_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...` |
| `pf_ref` | struct | `include/prefetch.h:43` | `` |
| `pf_scan` | function | `include/prefetch.h:63` | `int pf_scan(const char *html, size_t len, pf_list *out);` |
| `pool` | function | `include/prefetch.h:157` | `* whose URL is pooled is served from the pool (a failed prefetch propagates the * failure -- never refetched);` |
| `refs` | type_alias | `include/prefetch.h:53` | `typedef struct pf_list { pf_ref refs[PF_MAX_REFS];` |
| `specifiers` | function | `include/prefetch.h:112` | `* specifiers (each < PF_SPEC_MAX) into out[k] and returns how many. Pure. */ size_t pf_scan_imports(const char *js...` |
| `started` | function | `include/prefetch.h:123` | `* to fetch or no thread started (the caller fetches serially). */ int pf_pool_start_page(pf_pool *p, const char...` |
| `FREEDOM_PREFS_H` | macro | `include/prefs.h:2` | `#define FREEDOM_PREFS_H` |
| `PREFS_MAX_BOOKMARKS` | macro | `include/prefs.h:29` | `#define PREFS_MAX_BOOKMARKS` |
| `PREFS_MAX_HISTORY` | macro | `include/prefs.h:30` | `#define PREFS_MAX_HISTORY` |
| `PREFS_MAX_TEXT` | macro | `include/prefs.h:31` | `#define PREFS_MAX_TEXT` |
| `PREFS_MAX_TITLE` | macro | `include/prefs.h:28` | `#define PREFS_MAX_TITLE` |
| `PREFS_MAX_URL` | macro | `include/prefs.h:27` | `#define PREFS_MAX_URL` |
| `PREFS_PAGE_HISTORY` | macro | `include/prefs.h:34` | `#define PREFS_PAGE_HISTORY` |
| `PREFS_VERSION` | macro | `include/prefs.h:26` | `#define PREFS_VERSION` |
| `anyway` | function | `include/prefs.h:106` | `* page is rendered by the normal confined pipeline anyway (defence in depth). * *out is owned (free());` |
| `free` | function | `include/prefs.h:72` | `* free(). */ prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len);` |
| `prefs_bookmark_index` | function | `include/prefs.h:82` | `int prefs_bookmark_index(const prefs_state *p, const char *url);` |
| `prefs_entry` | struct | `include/prefs.h:45` | `` |
| `prefs_free` | function | `include/prefs.h:69` | `void prefs_free(prefs_state *p);` |
| `prefs_init` | function | `include/prefs.h:66` | `void prefs_init(prefs_state *p);` |
| `prefs_state` | struct | `include/prefs.h:50` | `` |
| `prefs_status` | enum | `include/prefs.h:36` | `` |
| `prefs_suggest` | function | `include/prefs.h:101` | `int prefs_suggest(const prefs_state *p, const char *query, char *out, size_t row_len, int max_rows);` |
| `theme_mode` | type_alias | `include/prefs.h:49` | `typedef struct prefs_state { int theme_mode;` |
| `FREEDOM_PRES_HINTS_H` | macro | `include/pres_hints.h:8` | `#define FREEDOM_PRES_HINTS_H` |
| `PH_ATTR_MAX` | macro | `include/pres_hints.h:17` | `#define PH_ATTR_MAX` |
| `PH_CENTERED` | macro | `include/pres_hints.h:26` | `#define PH_CENTERED` |
| `PH_DIM_MAX_PX` | macro | `include/pres_hints.h:18` | `#define PH_DIM_MAX_PX` |
| `PH_QUIRKS` | macro | `include/pres_hints.h:27` | `#define PH_QUIRKS` |
| `ph_apply` | function | `include/pres_hints.h:31` | `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs);` |
| `ph_cell_padding` | function | `include/pres_hints.h:41` | `void ph_cell_padding(int cellpad, css_style *cs);` |
| `ph_parse_dimension` | function | `include/pres_hints.h:24` | `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille);` |
| `ph_parse_nonneg` | function | `include/pres_hints.h:34` | `int ph_parse_nonneg(const char *s, size_t len, int *out);` |
| `ph_table_cellpadding` | function | `include/pres_hints.h:37` | `int ph_table_cellpadding(ph_attr_fn get, void *ctx);` |
| `FREEDOM_PROFILE_H` | macro | `include/profile.h:2` | `#define FREEDOM_PROFILE_H` |
| `PROFILE_KEY_FILE` | macro | `include/profile.h:32` | `#define PROFILE_KEY_FILE` |
| `PROFILE_PREFS_FILE` | macro | `include/profile.h:33` | `#define PROFILE_PREFS_FILE` |
| `absent` | function | `include/profile.h:53` | `* the keyfile when absent (0600, atomic write);` |
| `closed` | function | `include/profile.h:54` | `* wrong size fails closed (PROFILE_ERR_KEY, never overwritten). Derives the * AEAD key (Argon2id, per-device salt)...` |
| `dir` | type_alias | `include/profile.h:45` | `typedef struct profile_ctx { char dir[1024];` |
| `profile_close` | function | `include/profile.h:67` | `void profile_close(profile_ctx *ctx);` |
| `profile_ctx` | struct | `include/profile.h:46` | `` |
| `profile_status` | enum | `include/profile.h:35` | `` |
| `FREEDOM_PSL_DATA_H` | macro | `include/psl_data.h:2` | `#define FREEDOM_PSL_DATA_H` |
| `psl_exceptions` | variable | `include/psl_data.h:25` | `extern const char *const psl_exceptions[];` |
| `psl_exceptions_n` | variable | `include/psl_data.h:26` | `extern const size_t psl_exceptions_n;` |
| `psl_rules` | variable | `include/psl_data.h:21` | `extern const char *const psl_rules[];` |
| `psl_rules_n` | variable | `include/psl_data.h:22` | `extern const size_t psl_rules_n;` |
| `psl_wildcards` | variable | `include/psl_data.h:23` | `extern const char *const psl_wildcards[];` |
| `psl_wildcards_n` | variable | `include/psl_data.h:24` | `extern const size_t psl_wildcards_n;` |
| `FREEDOM_RENDER_DOC_H` | macro | `include/render_doc.h:2` | `#define FREEDOM_RENDER_DOC_H` |
| `IMG_FAIL_OK` | function | `include/render_doc.h:371` | `* IMG_FAIL_OK (not a failure) or the reason is unknown. */ const char *rd_image_fail_label(img_fail_reason reason);` |
| `RD_IMAGE` | function | `include/render_doc.h:59` | `* RD_IMAGE (image src) and RD_INPUT (the owning form's action);` |
| `decision` | function | `include/render_doc.h:365` | `* decision (e.g. "image (allowed)" / "image blocked: tracking pixel"). Never * NULL. */ const char...` |
| `default` | function | `include/render_doc.h:156` | `* default (layout is structure, not author styling, and leaks nothing to the * network) so the presentation layer...` |
| `form` | function | `include/render_doc.h:63` | `* form (-1 = none);` |
| `img_fail_reason` | enum | `include/render_doc.h:34` | `` |
| `kind` | type_alias | `include/render_doc.h:64` | `typedef struct rd_block { rd_kind kind;` |
| `list` | function | `include/render_doc.h:18` | `* inert display list (page_view) and the presentation orchestrator (the GUI and * the --headless writer). It decides...` |
| `rd_at` | function | `include/render_doc.h:331` | `const rd_block *rd_at(const rd_doc *d, size_t i);` |
| `rd_block` | struct | `include/render_doc.h:64` | `` |
| `rd_block_heading_level` | function | `include/render_doc.h:362` | `int rd_block_heading_level(const rd_block *b);` |
| `rd_block_tag` | function | `include/render_doc.h:355` | `const char *rd_block_tag(const rd_block *b);` |
| `rd_box_at` | function | `include/render_doc.h:338` | `const pv_box_def *rd_box_at(const rd_doc *d, size_t i);` |
| `rd_box_count` | function | `include/render_doc.h:337` | `size_t rd_box_count(const rd_doc *d);` |
| `rd_canvas_find` | function | `include/render_doc.h:336` | `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href);` |
| `rd_cont_at` | function | `include/render_doc.h:343` | `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i);` |
| `rd_cont_count` | function | `include/render_doc.h:342` | `size_t rd_cont_count(const rd_doc *d);` |
| `rd_count` | function | `include/render_doc.h:330` | `size_t rd_count(const rd_doc *d);` |
| `rd_doc` | struct | `include/render_doc.h:270` | `` |
| `rd_free` | function | `include/render_doc.h:327` | `void rd_free(rd_doc *d);` |
| `rd_input_invisible` | function | `include/render_doc.h:381` | `int rd_input_invisible(int input_type);` |
| `rd_input_label` | function | `include/render_doc.h:376` | `const char *rd_input_label(int input_type);` |
| `rd_kind` | enum | `include/render_doc.h:42` | `` |
| `rd_kind_name` | function | `include/render_doc.h:347` | `const char *rd_kind_name(rd_kind k);` |
| `rd_status` | enum | `include/render_doc.h:308` | `` |
| `rdp_images_warning` | function | `include/render_doc.h:317` | `* rdp_images_warning() is prepended so the user is always told. Each image * becomes an RD_IMAGE block whose...` |
| `to` | function | `include/render_doc.h:256` | `* belongs to (-1 = none);` |
| `FREEDOM_RENDER_POLICY_H` | macro | `include/render_policy.h:2` | `#define FREEDOM_RENDER_POLICY_H` |
| `RDP_TRACKER_MAX_DIM` | macro | `include/render_policy.h:27` | `#define RDP_TRACKER_MAX_DIM` |
| `images` | type_alias | `include/render_policy.h:32` | `typedef struct rdp_caps { bool images;` |
| `rdp_caps` | struct | `include/render_policy.h:32` | `` |
| `rdp_images_warning` | function | `include/render_policy.h:69` | `const char *rdp_images_warning(void);` |
| `rdp_img_decision` | enum | `include/render_policy.h:39` | `` |
| `rdp_img_reason` | function | `include/render_policy.h:66` | `const char *rdp_img_reason(rdp_img_decision d);` |
| `rdp_is_tracking_pixel` | function | `include/render_policy.h:53` | `int rdp_is_tracking_pixel(int w, int h);` |
| `size` | function | `include/render_policy.h:56` | `* announced size (e.g. <img width height>);` |
| `FREEDOM_RENDERER_H` | macro | `include/renderer.h:2` | `#define FREEDOM_RENDERER_H` |
| `RD_MAX_FIELD` | macro | `include/renderer.h:38` | `#define RD_MAX_FIELD` |
| `RD_MAX_INPUT` | macro | `include/renderer.h:37` | `#define RD_MAX_INPUT` |
| `rd_result` | struct | `include/renderer.h:29` | `` |
| `rd_result_free` | function | `include/renderer.h:46` | `void rd_result_free(rd_result *out);` |
| `rd_status` | enum | `include/renderer.h:20` | `` |
| `status` | type_alias | `include/renderer.h:28` | `typedef struct rd_result { rd_status status;` |
| `FREEDOM_REQ_META_H` | macro | `include/req_meta.h:4` | `#define FREEDOM_REQ_META_H` |
| `RQM_ORIGIN_MAX` | macro | `include/req_meta.h:18` | `#define RQM_ORIGIN_MAX` |
| `RQM_REFERER_MAX` | macro | `include/req_meta.h:17` | `#define RQM_REFERER_MAX` |
| `RQM_RP_DEFAULT` | macro | `include/req_meta.h:46` | `#define RQM_RP_DEFAULT` |
| `RQM_RP_SCAN_MAX` | macro | `include/req_meta.h:47` | `#define RQM_RP_SCAN_MAX` |
| `is` | function | `include/req_meta.h:37` | `* origin where it is (a trusted page). */ int rqm_referer(const char *initiator, const char *target, int share, char...` |
| `rqm_accept` | function | `include/req_meta.h:22` | `const char *rqm_accept(rqm_dest d);` |
| `rqm_ask` | struct | `include/req_meta.h:75` | `` |
| `rqm_dest_line` | function | `include/req_meta.h:70` | `const char *rqm_dest_line(rqm_dest d);` |
| `rqm_dest_token` | function | `include/req_meta.h:23` | `const char *rqm_dest_token(rqm_dest d);` |
| `rqm_is_navigation` | function | `include/req_meta.h:26` | `int rqm_is_navigation(rqm_dest d);` |
| `rqm_mode` | function | `include/req_meta.h:24` | `const char *rqm_mode(rqm_dest d);` |
| `rqm_origin` | function | `include/req_meta.h:62` | `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method, int share, char *out...` |
| `rqm_origin_of` | function | `include/req_meta.h:34` | `int rqm_origin_of(const char *url, char *out, size_t cap);` |
| `rqm_priority` | function | `include/req_meta.h:25` | `const char *rqm_priority(rqm_dest d);` |
| `rqm_referer_policy` | function | `include/req_meta.h:51` | `int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p, char *out, size_t cap);` |
| `rqm_site_token` | function | `include/req_meta.h:30` | `const char *rqm_site_token(rqm_site s);` |
| `rqm_take_dest` | function | `include/req_meta.h:68` | `const char *rqm_take_dest(const char *block, rqm_dest *d);` |
| `FREEDOM_REQUEST_POLICY_H` | macro | `include/request_policy.h:2` | `#define FREEDOM_REQUEST_POLICY_H` |
| `RP_HDR_MAX_BYTES` | macro | `include/request_policy.h:44` | `#define RP_HDR_MAX_BYTES` |
| `RP_HDR_MAX_COUNT` | macro | `include/request_policy.h:43` | `#define RP_HDR_MAX_COUNT` |
| `RP_HDR_NAME_MAX` | macro | `include/request_policy.h:45` | `#define RP_HDR_NAME_MAX` |
| `RP_HDR_VALUE_MAX` | macro | `include/request_policy.h:46` | `#define RP_HDR_VALUE_MAX` |
| `rp_decision` | enum | `include/request_policy.h:21` | `` |
| `rp_headers_have` | function | `include/request_policy.h:61` | `static inline int rp_headers_have(const char *lines, const char *name)` |
| `rp_host_of` | function | `include/request_policy.h:30` | `int rp_host_of(const char *url, char *out, size_t out_size);` |
| `rp_same_site` | function | `include/request_policy.h:37` | `int rp_same_site(const char *top_level_url, const char *request_url);` |
| `rp_sanitize_request_headers` | function | `include/request_policy.h:57` | `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap);` |
| `rp_site_of` | function | `include/request_policy.h:34` | `int rp_site_of(const char *host, char *out, size_t out_size);` |
| `FREEDOM_SCROLL_REQ_H` | macro | `include/scroll_req.h:2` | `#define FREEDOM_SCROLL_REQ_H` |
| `SRQ_MAX_COORD` | macro | `include/scroll_req.h:21` | `#define SRQ_MAX_COORD` |
| `SRQ_WIRE_N` | macro | `include/scroll_req.h:22` | `#define SRQ_WIRE_N` |
| `kind` | type_alias | `include/scroll_req.h:36` | `typedef struct srq_req { int kind;` |
| `scroll` | type_alias | `include/scroll_req.h:46` | `typedef struct srq_view { double scroll;` |
| `srq_behavior` | enum | `include/scroll_req.h:31` | `` |
| `srq_block` | enum | `include/scroll_req.h:33` | `` |
| `srq_decode` | function | `include/scroll_req.h:64` | `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out);` |
| `srq_encode` | function | `include/scroll_req.h:58` | `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N]);` |
| `srq_kind` | enum | `include/scroll_req.h:24` | `` |
| `srq_req` | struct | `include/scroll_req.h:37` | `` |
| `srq_smooth` | function | `include/scroll_req.h:76` | `int srq_smooth(const srq_req *r, int root_smooth);` |
| `srq_target` | function | `include/scroll_req.h:71` | `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom, double *out);` |
| `srq_view` | struct | `include/scroll_req.h:47` | `` |
| `EXCLUDED` | function | `include/secure_fetch.h:256` | `* cookies are EXCLUDED (network-only, never exposed to JS) and expired cookies skipped. * Only for a TRUSTED host...` |
| `FREEDOM_SECURE_FETCH_H` | macro | `include/secure_fetch.h:2` | `#define FREEDOM_SECURE_FETCH_H` |
| `SF_CONNECT_TIMEOUT_MS` | macro | `include/secure_fetch.h:239` | `#define SF_CONNECT_TIMEOUT_MS` |
| `SF_DEFAULT_KEX_GROUPS` | macro | `include/secure_fetch.h:189` | `#define SF_DEFAULT_KEX_GROUPS` |
| `SF_DEFAULT_MAX_BODY` | macro | `include/secure_fetch.h:215` | `#define SF_DEFAULT_MAX_BODY` |
| `SF_DEFAULT_MAX_REDIRECTS` | macro | `include/secure_fetch.h:241` | `#define SF_DEFAULT_MAX_REDIRECTS` |
| `SF_DEFAULT_TIMEOUT_MS` | macro | `include/secure_fetch.h:216` | `#define SF_DEFAULT_TIMEOUT_MS` |
| `SF_DEFAULT_USER_AGENT` | macro | `include/secure_fetch.h:214` | `#define SF_DEFAULT_USER_AGENT` |
| `SF_IMPERSONATE_KEX_GROUPS` | macro | `include/secure_fetch.h:198` | `#define SF_IMPERSONATE_KEX_GROUPS` |
| `SF_IMPERSONATE_TLS12_CIPHERS` | macro | `include/secure_fetch.h:203` | `#define SF_IMPERSONATE_TLS12_CIPHERS` |
| `SF_IMPERSONATE_TLS13_CIPHERS` | macro | `include/secure_fetch.h:199` | `#define SF_IMPERSONATE_TLS13_CIPHERS` |
| `SF_MAX_URL` | macro | `include/secure_fetch.h:242` | `#define SF_MAX_URL` |
| `SF_META_MAX` | macro | `include/secure_fetch.h:84` | `#define SF_META_MAX` |
| `SF_RESPONSE_HEADERS_MAX` | macro | `include/secure_fetch.h:85` | `#define SF_RESPONSE_HEADERS_MAX` |
| `SF_SUBRESOURCE_TIMEOUT_MS` | macro | `include/secure_fetch.h:240` | `#define SF_SUBRESOURCE_TIMEOUT_MS` |
| `SF_WS_MAX_MESSAGE` | macro | `include/secure_fetch.h:353` | `#define SF_WS_MAX_MESSAGE` |
| `bits` | function | `include/secure_fetch.h:371` | `* *flags receives CURLWS_* bits (text/binary/close/cont);` |
| `connection` | function | `include/secure_fetch.h:385` | `* on each connection (Zero Trust). Each target is re-validated and a downgrade * to http:// is refused. Exceeding...` |
| `exhausted` | function | `include/secure_fetch.h:416` | `* is exhausted (*next untouched). `allowlisted` enables the sovereignty rung. */ int sf_fallback_policy(sf_status...` |
| `left` | function | `include/secure_fetch.h:420` | `* POST only if it never left (request_sent 0): resending one that the server may already have * acted on spends a...` |
| `policy` | type_alias | `include/secure_fetch.h:86` | `typedef struct sf_config { sf_policy policy;` |
| `rp_sanitize_request_headers` | function | `include/secure_fetch.h:122` | `* rp_sanitize_request_headers ("Name: value\n" lines);` |
| `sf_accept_language_or_default` | function | `include/secure_fetch.h:281` | `const char *sf_accept_language_or_default(const char *lang);` |
| `sf_chain_info` | struct | `include/secure_fetch.h:68` | `` |
| `sf_config` | struct | `include/secure_fetch.h:87` | `` |
| `sf_cookie_line_matches` | function | `include/secure_fetch.h:268` | `int sf_cookie_line_matches(const char *line, const char *host, const char *path, long now, char *out, size_t outsz);` |
| `sf_cookie_put` | function | `include/secure_fetch.h:263` | `void sf_cookie_put(const char *url, const char *namevalue);` |
| `sf_document_url` | function | `include/secure_fetch.h:323` | `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap);` |
| `sf_get` | function | `include/secure_fetch.h:394` | `* sf_get (Zero Trust): an insecure POST is not representable. Does not follow * redirects (the caller inspects...` |
| `sf_global_init` | function | `include/secure_fetch.h:250` | `void sf_global_init(void);` |
| `sf_header_value` | function | `include/secure_fetch.h:334` | `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz);` |
| `sf_impersonate_kex_groups` | function | `include/secure_fetch.h:285` | `const char *sf_impersonate_kex_groups(void);` |
| `sf_impersonate_tls13_ciphers` | function | `include/secure_fetch.h:286` | `const char *sf_impersonate_tls13_ciphers(void);` |
| `sf_is_redirect_code` | function | `include/secure_fetch.h:317` | `int sf_is_redirect_code(long http_code);` |
| `sf_policy` | enum | `include/secure_fetch.h:48` | `` |
| `sf_proxy_type` | enum | `include/secure_fetch.h:77` | `` |
| `sf_rcache_clear` | function | `include/secure_fetch.h:436` | `void sf_rcache_clear(void);` |
| `sf_rcache_get` | function | `include/secure_fetch.h:435` | `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap);` |
| `sf_rcache_put` | function | `include/secure_fetch.h:434` | `int sf_rcache_put(const char *from, const char *to, time_t now);` |
| `sf_rcache_set_backing` | function | `include/secure_fetch.h:445` | `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx);` |
| `sf_response` | struct | `include/secure_fetch.h:151` | `` |
| `sf_response_free` | function | `include/secure_fetch.h:405` | `void sf_response_free(sf_response *resp);` |
| `sf_status` | enum | `include/secure_fetch.h:25` | `` |
| `sf_user_agent_or_default` | function | `include/secure_fetch.h:277` | `const char *sf_user_agent_or_default(const char *ua);` |
| `sf_ws` | type_alias | `include/secure_fetch.h:354` | `typedef struct sf_ws sf_ws;` |
| `sf_ws_close` | function | `include/secure_fetch.h:381` | `void sf_ws_close(sf_ws *ws);` |
| `sf_ws_fd` | function | `include/secure_fetch.h:378` | `int sf_ws_fd(const sf_ws *ws);` |
| `skipped` | function | `include/secure_fetch.h:306` | `* skipped (a classical key exchange is accepted);` |
| `status` | type_alias | `include/secure_fetch.h:150` | `typedef struct sf_response { sf_status status;` |
| `validators` | function | `include/secure_fetch.h:19` | `* The security logic lives in pure validators (no I/O);` |
| `FREEDOM_SEL_SYNTAX_H` | macro | `include/sel_syntax.h:5` | `#define FREEDOM_SEL_SYNTAX_H` |
| `SX_MAX_DEPTH` | macro | `include/sel_syntax.h:11` | `#define SX_MAX_DEPTH` |
| `sx_valid` | function | `include/sel_syntax.h:14` | `int sx_valid(const char *s, size_t n);` |
| `FREEDOM_SETTINGS_PAGE_H` | macro | `include/settings_page.h:2` | `#define FREEDOM_SETTINGS_PAGE_H` |
| `STP_PAGE_MAX` | macro | `include/settings_page.h:20` | `#define STP_PAGE_MAX` |
| `STP_TOKEN_LEN` | macro | `include/settings_page.h:19` | `#define STP_TOKEN_LEN` |
| `cat` | type_alias | `include/settings_page.h:35` | `typedef struct stp_state { stp_cat cat;` |
| `stp_cat` | enum | `include/settings_page.h:22` | `` |
| `stp_cat_name` | function | `include/settings_page.h:91` | `const char *stp_cat_name(stp_cat c);` |
| `stp_changes` | struct | `include/settings_page.h:68` | `` |
| `stp_js` | enum | `include/settings_page.h:32` | `` |
| `stp_parse` | function | `include/settings_page.h:85` | `void stp_parse(const char *query, const char *token, stp_changes *out);` |
| `stp_render` | function | `include/settings_page.h:81` | `size_t stp_render(const stp_state *s, char *out, size_t cap);` |
| `stp_state` | struct | `include/settings_page.h:35` | `` |
| `stp_theme` | enum | `include/settings_page.h:31` | `` |
| `stp_token_from_bytes` | function | `include/settings_page.h:99` | `void stp_token_from_bytes(const unsigned char bytes[STP_TOKEN_LEN / 2], char out[STP_TOKEN_LEN + 1]);` |
| `stp_token_ok` | function | `include/settings_page.h:95` | `int stp_token_ok(const char *a, const char *b);` |
| `token_ok` | type_alias | `include/settings_page.h:68` | `typedef struct stp_changes { int token_ok;` |
| `FREEDOM_SHA2_H` | macro | `include/sha2.h:2` | `#define FREEDOM_SHA2_H` |
| `SHA_MAX_DIGEST` | macro | `include/sha2.h:18` | `#define SHA_MAX_DIGEST` |
| `sha_alg` | enum | `include/sha2.h:16` | `` |
| `sha_alg_from_name` | function | `include/sha2.h:24` | `int sha_alg_from_name(const char *name, sha_alg *out);` |
| `sha_digest` | function | `include/sha2.h:28` | `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out);` |
| `sha_digest_len` | function | `include/sha2.h:21` | `size_t sha_digest_len(sha_alg alg);` |
| `FREEDOM_SHEET_CACHE_H` | macro | `include/sheet_cache.h:14` | `#define FREEDOM_SHEET_CACHE_H` |
| `hits` | type_alias | `include/sheet_cache.h:42` | `typedef struct shc_stats { unsigned long hits;` |
| `shc_acquire` | function | `include/sheet_cache.h:60` | `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key);` |
| `shc_cache` | type_alias | `include/sheet_cache.h:26` | `typedef struct shc_cache shc_cache;` |
| `shc_css` | function | `include/sheet_cache.h:64` | `const css_sheet *shc_css(const shc_sheet *s);` |
| `shc_free` | function | `include/sheet_cache.h:55` | `void shc_free(shc_cache *c);` |
| `shc_key` | struct | `include/sheet_cache.h:36` | `` |
| `shc_new` | function | `include/sheet_cache.h:52` | `shc_cache *shc_new(size_t max_text_bytes);` |
| `shc_release` | function | `include/sheet_cache.h:67` | `void shc_release(shc_sheet *s);` |
| `shc_sheet` | type_alias | `include/sheet_cache.h:28` | `typedef struct shc_sheet shc_sheet;` |
| `shc_stats` | struct | `include/sheet_cache.h:43` | `` |
| `shc_stats_get` | function | `include/sheet_cache.h:70` | `void shc_stats_get(const shc_cache *c, shc_stats *out);` |
| `FREEDOM_SHM_SLOTS_H` | macro | `include/shm_slots.h:2` | `#define FREEDOM_SHM_SLOTS_H` |
| `SS_COUNT` | macro | `include/shm_slots.h:17` | `#define SS_COUNT` |
| `busy` | type_alias | `include/shm_slots.h:18` | `typedef struct ss_state { int busy[SS_COUNT];` |
| `ss_committed` | function | `include/shm_slots.h:41` | `static inline void ss_committed(ss_state *s, int i)` |
| `ss_init` | function | `include/shm_slots.h:24` | `static inline void ss_init(ss_state *s)` |
| `ss_released` | function | `include/shm_slots.h:49` | `static inline int ss_released(ss_state *s, int i)` |
| `ss_state` | struct | `include/shm_slots.h:19` | `` |
| `FREEDOM_SMOOTH_SCROLL_H` | macro | `include/smooth_scroll.h:2` | `#define FREEDOM_SMOOTH_SCROLL_H` |
| `from` | type_alias | `include/smooth_scroll.h:17` | `typedef struct sms_state { double from;` |
| `sms_active` | function | `include/smooth_scroll.h:32` | `int sms_active(const sms_state *s);` |
| `sms_goal` | function | `include/smooth_scroll.h:31` | `double sms_goal(const sms_state *s);` |
| `sms_init` | function | `include/smooth_scroll.h:27` | `void sms_init(sms_state *s, double pos);` |
| `sms_jump` | function | `include/smooth_scroll.h:28` | `void sms_jump(sms_state *s, double pos);` |
| `sms_retarget` | function | `include/smooth_scroll.h:29` | `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms);` |
| `sms_sample` | function | `include/smooth_scroll.h:30` | `double sms_sample(sms_state *s, double now_ms);` |
| `sms_state` | struct | `include/smooth_scroll.h:18` | `` |
| `FREEDOM_STYLE_SET_H` | macro | `include/style_set.h:2` | `#define FREEDOM_STYLE_SET_H` |
| `sts_keep_mask` | function | `include/style_set.h:13` | `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep);` |
| `SQB_MAX_JOBS` | macro | `include/subreq_batch.h:14` | `#define SQB_MAX_JOBS` |
| `SUBREQ_BATCH_H` | macro | `include/subreq_batch.h:10` | `#define SUBREQ_BATCH_H` |
| `ok` | type_alias | `include/subreq_batch.h:26` | `typedef struct sqb_res { int ok;` |
| `sqb` | type_alias | `include/subreq_batch.h:37` | `typedef struct sqb sqb;` |
| `sqb_abandon` | function | `include/subreq_batch.h:46` | `void sqb_abandon(sqb *b);` |
| `sqb_count` | function | `include/subreq_batch.h:51` | `size_t sqb_count(const sqb *b);` |
| `sqb_free` | function | `include/subreq_batch.h:67` | `void sqb_free(sqb *b);` |
| `sqb_new` | function | `include/subreq_batch.h:40` | `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx);` |
| `sqb_new_owned` | function | `include/subreq_batch.h:43` | `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *));` |
| `sqb_remove` | function | `include/subreq_batch.h:62` | `void sqb_remove(sqb *b, const size_t *idx, size_t k);` |
| `sqb_req` | struct | `include/subreq_batch.h:16` | `` |
| `sqb_res` | struct | `include/subreq_batch.h:26` | `` |
| `sqb_reset` | function | `include/subreq_batch.h:64` | `void sqb_reset(sqb *b);` |
| `sqb_result` | function | `include/subreq_batch.h:55` | `const sqb_res *sqb_result(const sqb *b, size_t i);` |
| `sqb_submit` | function | `include/subreq_batch.h:50` | `int sqb_submit(sqb *b, int refused, const sqb_req *req);` |
| `sqb_wait_all` | function | `include/subreq_batch.h:53` | `void sqb_wait_all(sqb *b);` |
| `sqb_wait_ready` | function | `include/subreq_batch.h:59` | `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap);` |
| `FREEDOM_SVG_PAINT_H` | macro | `include/svg_paint.h:2` | `#define FREEDOM_SVG_PAINT_H` |
| `svp_draw` | function | `include/svg_paint.h:31` | `void svp_draw(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb);` |
| `way` | function | `include/svg_paint.h:35` | `* worker rasterizes SVG images this way (spec/svg_raster.md section 3): drawing text * would open fontconfig, i.e....` |
| `FREEDOM_SVG_RASTER_H` | macro | `include/svg_raster.h:2` | `#define FREEDOM_SVG_RASTER_H` |
| `SR_MAX_DIM` | macro | `include/svg_raster.h:24` | `#define SR_MAX_DIM` |
| `SR_MIN_RASTER` | macro | `include/svg_raster.h:25` | `#define SR_MIN_RASTER` |
| `SR_SNIFF_MAX` | macro | `include/svg_raster.h:23` | `#define SR_SNIFF_MAX` |
| `sr_sniff` | function | `include/svg_raster.h:29` | `int sr_sniff(const uint8_t *bytes, size_t len);` |
| `FREEDOM_SVG_RENDER_H` | macro | `include/svg_render.h:2` | `#define FREEDOM_SVG_RENDER_H` |
| `SV_DEFAULT_H` | macro | `include/svg_render.h:42` | `#define SV_DEFAULT_H` |
| `SV_DEFAULT_W` | macro | `include/svg_render.h:41` | `#define SV_DEFAULT_W` |
| `SV_MAX_DEPTH` | macro | `include/svg_render.h:35` | `#define SV_MAX_DEPTH` |
| `SV_MAX_INPUT` | macro | `include/svg_render.h:37` | `#define SV_MAX_INPUT` |
| `SV_MAX_POINTS` | macro | `include/svg_render.h:33` | `#define SV_MAX_POINTS` |
| `SV_MAX_SEGS` | macro | `include/svg_render.h:34` | `#define SV_MAX_SEGS` |
| `SV_MAX_SHAPES` | macro | `include/svg_render.h:32` | `#define SV_MAX_SHAPES` |
| `SV_TEXT_MAX` | macro | `include/svg_render.h:36` | `#define SV_TEXT_MAX` |
| `height` | type_alias | `include/svg_render.h:104` | `typedef struct sv_image { double width, height;` |
| `kind` | type_alias | `include/svg_render.h:75` | `typedef struct sv_shape { int kind;` |
| `sv_fit` | function | `include/svg_render.h:132` | `void sv_fit(const sv_image *img, double dw, double dh, double *scale, double *off_x, double *off_y);` |
| `sv_image` | struct | `include/svg_render.h:104` | `` |
| `sv_seg` | struct | `include/svg_render.h:65` | `` |
| `sv_shape` | struct | `include/svg_render.h:75` | `` |
| `sv_shape_kind` | enum | `include/svg_render.h:44` | `` |
| `sv_status` | enum | `include/svg_render.h:25` | `` |
| `sv_verb` | enum | `include/svg_render.h:58` | `` |
| `verb` | type_alias | `include/svg_render.h:64` | `typedef struct sv_seg { int verb;` |
| `FREEDOM_TAB_H` | macro | `include/tab.h:2` | `#define FREEDOM_TAB_H` |
| `TAB_ANCHOR_REPLACE` | macro | `include/tab.h:532` | `#define TAB_ANCHOR_REPLACE` |
| `TAB_JOB_INPUT` | macro | `include/tab.h:345` | `#define TAB_JOB_INPUT` |
| `TAB_MAX_FRAME_NAMES` | macro | `include/tab.h:390` | `#define TAB_MAX_FRAME_NAMES` |
| `TAB_MAX_INPUT` | macro | `include/tab.h:194` | `#define TAB_MAX_INPUT` |
| `TAB_MAX_OPENS` | macro | `include/tab.h:90` | `#define TAB_MAX_OPENS` |
| `bytes` | function | `include/tab.h:290` | `* so the parent can retain the bytes (spec/webfont.md b3b feeds them to the * @font-face loader as extern sheets)....` |
| `decode` | function | `include/tab.h:553` | `* could not decode (caller shows the placeholder), which is not a transport error. * TAB_ERR_* is reserved for...` |
| `exclusively` | function | `include/tab.h:369` | `* exclusively (tab_subreq_permitted). Default 0: zero fetches, Privacy by Default. */ void tab_set_css_allowed(tab...` |
| `free_ctx` | function | `include/tab.h:306` | `* free_ctx(ctx) (may be NULL) runs once the tab is closed AND its last abandoned request ended, * so the fetcher may...` |
| `granted` | function | `include/tab.h:501` | `* granted (allow.conf AND js.conf);` |
| `jar` | function | `include/tab.h:354` | `* the trusted parent read from its ephemeral network jar (sf_cookie_header_for). Only * meaningful for a trusted...` |
| `kind` | type_alias | `include/tab.h:82` | `typedef struct tab_ws_op { int kind;` |
| `kind` | type_alias | `include/tab.h:520` | `typedef struct tab_anchor { int kind;` |
| `load` | function | `include/tab.h:384` | `* trusted load (net granted). */ void tab_set_frame_id(tab *t, int id);` |
| `mf_set` | struct | `include/tab.h:247` | `` |
| `none` | function | `include/tab.h:318` | `* worker sent carries none (tab_page.unchanged) -- on a live page that is almost every tick. * The caller must then...` |
| `one` | function | `include/tab.h:530` | `* history entry with push_url instead of adding one (location.replace('#x'), a fragment * set while the document...` |
| `origin` | function | `include/tab.h:361` | `* page origin (web_storage snapshot, copied). Used only when the load is trusted * (net granted);` |
| `out_status` | function | `include/tab.h:235` | `* On success return 0 and set *out_status (HTTP status), *out_body / *out_body_len * (malloc'd response bytes, tab...` |
| `popstate` | function | `include/tab.h:508` | `* popstate (+ hashchange) and re-derives the view like a click. */ tab_status tab_popstate(tab *t, int index...` |
| `preorder` | function | `include/tab.h:513` | `* preorder (out->nsub handles) followed by the elements after it, at most * ANC_MAX_HANDLES -- live DOM handles, the...` |
| `replace` | type_alias | `include/tab.h:57` | `typedef struct tab_hist_op { int replace;` |
| `returned` | function | `include/tab.h:502` | `* returned (the page keeps its zeros). The worker re-checks the same condition. * g must be finished (jg_finish). */...` |
| `string` | function | `include/tab.h:459` | `* event_type is a JS event type string (e.g. "mouseover", "mouseout", "mousemove", * "mouseenter", "mouseleave"...` |
| `tab` | type_alias | `include/tab.h:49` | `typedef struct tab tab;` |
| `tab_alive` | function | `include/tab.h:566` | `int tab_alive(const tab *t);` |
| `tab_anchor` | struct | `include/tab.h:520` | `` |
| `tab_anchor_free` | function | `include/tab.h:535` | `void tab_anchor_free(tab_anchor *a);` |
| `tab_async_busy` | function | `include/tab.h:340` | `int tab_async_busy(const tab *t);` |
| `tab_async_done` | function | `include/tab.h:341` | `int tab_async_done(const tab *t);` |
| `tab_async_fd` | function | `include/tab.h:334` | `* the completion is signalled on tab_async_fd (readable). The pipe to the worker is a single * channel, so EVERY...` |
| `tab_child_pid` | function | `include/tab.h:569` | `pid_t tab_child_pid(const tab *t);` |
| `tab_close` | function | `include/tab.h:586` | `void tab_close(tab *t);` |
| `tab_dispose` | function | `include/tab.h:582` | `void tab_dispose(tab *t);` |
| `tab_eval_result` | struct | `include/tab.h:172` | `` |
| `tab_eval_result_free` | function | `include/tab.h:590` | `void tab_eval_result_free(tab_eval_result *r);` |
| `tab_hist_op` | struct | `include/tab.h:57` | `` |
| `tab_image` | struct | `include/tab.h:185` | `` |
| `tab_image_free` | function | `include/tab.h:591` | `void tab_image_free(tab_image *img);` |
| `tab_inflight_request_headers` | function | `include/tab.h:275` | `const char *tab_inflight_request_headers(void);` |
| `tab_last_subreq_stats` | function | `include/tab.h:411` | `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us);` |
| `tab_open` | function | `include/tab.h:202` | `* and reaches tab_open (the app and the test harness) must call this first. */ void tab_worker_dispatch(int argc...` |
| `tab_page` | struct | `include/tab.h:92` | `` |
| `tab_page_free` | function | `include/tab.h:589` | `void tab_page_free(tab_page *p);` |
| `tab_page_keep_view` | function | `include/tab.h:325` | `void tab_page_keep_view(tab_page *prev, tab_page *next);` |
| `tab_parse_worker_args` | function | `include/tab.h:209` | `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd);` |
| `tab_prewarm` | function | `include/tab.h:218` | `void tab_prewarm(void);` |
| `tab_prewarmed` | function | `include/tab.h:221` | `int tab_prewarmed(void);` |
| `tab_prewarmed_pid` | function | `include/tab.h:224` | `int tab_prewarmed_pid(void);` |
| `tab_report_final_url` | function | `include/tab.h:280` | `void tab_report_final_url(const char *url);` |

Next: [SYMBOLS_p9.md](SYMBOLS_p9.md)
