# Symbols (page 13 of 41)
Previous: [SYMBOLS_p12.md](SYMBOLS_p12.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `img_h` | function | `include/page_view.h:1502` | `* img_h (a px height, or -1 unset) is above the base. */ #define PV_SVG_H_PCT_BASE (-1000000) #define...` |
| `itself` | function | `include/page_view.h:434` | `* by itself (bx_width_cap2);` |
| `kind` | type_alias | `include/page_view.h:174` | `typedef struct pv_run { pv_kind kind;` |
| `node` | type_alias | `include/page_view.h:948` | `typedef struct pv_link_entry { dom_node_id node;` |
| `node` | type_alias | `include/page_view.h:1537` | `typedef struct pv_canvas { int32_t node;` |
| `nonzero` | function | `include/page_view.h:1016` | `* when nonzero (JS allowed for this page) the <noscript> subtree is suppressed. */ pv_status pv_build_ex(const...` |
| `order` | function | `include/page_view.h:360` | `* groups the runs of ONE floated element in document order (-1 = not in a float);` |
| `parent_id` | type_alias | `include/page_view.h:551` | `typedef struct pv_box_def { int parent_id;` |
| `parent_id` | type_alias | `include/page_view.h:893` | `typedef struct pv_cont_def { int parent_id;` |
| `policy` | function | `include/page_view.h:1031` | `* TRUSTED parent under full network policy (spec/tab.md §8) -- page_view stays * pure and never fetches. The...` |
| `pv_at` | function | `include/page_view.h:1487` | `const pv_run *pv_at(const pv_view *v, size_t i);` |
| `pv_box_at` | function | `include/page_view.h:1492` | `const pv_box_def *pv_box_at(const pv_view *v, size_t i);` |
| `pv_box_count` | function | `include/page_view.h:1491` | `size_t pv_box_count(const pv_view *v);` |
| `pv_box_def` | struct | `include/page_view.h:552` | `` |
| `pv_canvas` | struct | `include/page_view.h:1537` | `` |
| `pv_canvas_at` | function | `include/page_view.h:1548` | `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i);` |
| `pv_canvas_clear` | function | `include/page_view.h:1549` | `void pv_canvas_clear(pv_view *v);` |
| `pv_canvas_count` | function | `include/page_view.h:1547` | `size_t pv_canvas_count(const pv_view *v);` |
| `pv_canvas_find` | function | `include/page_view.h:1546` | `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node);` |
| `pv_canvas_src_node` | function | `include/page_view.h:1551` | `int32_t pv_canvas_src_node(const char *src);` |
| `pv_computed` | type_alias | `include/page_view.h:1108` | `typedef struct pv_computed pv_computed;` |
| `pv_computed_free` | function | `include/page_view.h:1135` | `void pv_computed_free(pv_computed *pc);` |
| `pv_computed_get` | function | `include/page_view.h:1120` | `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st, double *font_px, int *inherited_color...` |
| `pv_computed_new` | function | `include/page_view.h:1109` | `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css, size_t extern_len...` |
| `pv_computed_new_cached` | function | `include/page_view.h:1112` | `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark, const char *extern_css, size_t...` |
| `pv_computed_pseudo` | function | `include/page_view.h:1129` | `int pv_computed_pseudo(pv_computed *pc, const void *native_el, int which, css_style *st, double *font_px, int...` |
| `pv_computed_stamp` | function | `include/page_view.h:1133` | `void pv_computed_stamp(pv_computed *pc, uint64_t stamp);` |
| `pv_computed_var` | function | `include/page_view.h:1125` | `int pv_computed_var(pv_computed *pc, const void *native_el, const char *name, char *out, size_t cap);` |
| `pv_cont_at` | function | `include/page_view.h:1458` | `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i);` |
| `pv_cont_count` | function | `include/page_view.h:1457` | `size_t pv_cont_count(const pv_view *v);` |
| `pv_cont_def` | struct | `include/page_view.h:893` | `` |
| `pv_count` | function | `include/page_view.h:1486` | `size_t pv_count(const pv_view *v);` |
| `pv_cq_src` | struct | `include/page_view.h:1072` | `` |
| `pv_form_method` | enum | `include/page_view.h:159` | `` |
| `pv_free` | function | `include/page_view.h:1483` | `void pv_free(pv_view *v);` |
| `pv_input_type` | enum | `include/page_view.h:138` | `` |
| `pv_kind` | enum | `include/page_view.h:122` | `` |
| `pv_link_entry` | struct | `include/page_view.h:948` | `` |
| `pv_links` | struct | `include/page_view.h:952` | `` |
| `pv_links_add` | function | `include/page_view.h:1515` | `int pv_links_add(pv_links *l, dom_node_id node, int32_t href);` |
| `pv_links_blank_add` | function | `include/page_view.h:1519` | `int pv_links_blank_add(pv_links *l, int32_t href);` |
| `pv_links_clear` | function | `include/page_view.h:1522` | `void pv_links_clear(pv_links *l);` |
| `pv_links_copy` | function | `include/page_view.h:1521` | `int pv_links_copy(pv_links *dst, const pv_links *src);` |
| `pv_links_find` | function | `include/page_view.h:1517` | `const char *pv_links_find(const pv_links *l, dom_node_id node);` |
| `pv_links_is_blank` | function | `include/page_view.h:1520` | `int pv_links_is_blank(const pv_links *l, const char *href);` |
| `pv_motion_key` | macro | `include/page_view.h:996` | `#define pv_motion_key(node, after)` |
| `pv_new` | function | `include/page_view.h:1151` | `pv_view *pv_new(void);` |
| `pv_node_ids` | struct | `include/page_view.h:1092` | `` |
| `pv_placeholder_color` | function | `include/page_view.h:1476` | `int pv_placeholder_color(const css_style *ph);` |
| `pv_rebase` | function | `include/page_view.h:1528` | `void pv_rebase(pv_view *v, const char *base, pv_resolve_fn resolve, void *ctx);` |
| `pv_run` | struct | `include/page_view.h:174` | `` |
| `pv_set_bgcolor` | function | `include/page_view.h:1217` | `void pv_set_bgcolor(pv_view *v, int bg_rgb);` |
| `pv_set_block_id` | function | `include/page_view.h:1409` | `void pv_set_block_id(pv_view *v, int block_id);` |
| `pv_set_block_node` | function | `include/page_view.h:1423` | `void pv_set_block_node(pv_view *v, dom_node_id id);` |
| `pv_set_box` | function | `include/page_view.h:1388` | `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);` |
| `pv_set_box_maxw` | function | `include/page_view.h:1399` | `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);` |
| `pv_set_box_pct` | function | `include/page_view.h:1394` | `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);` |
| `pv_set_br_line` | function | `include/page_view.h:1437` | `void pv_set_br_line(pv_view *v, int br_line);` |
| `pv_set_color` | function | `include/page_view.h:1210` | `void pv_set_color(pv_view *v, int fg_rgb);` |
| `pv_set_cont_box` | function | `include/page_view.h:1348` | `void pv_set_cont_box(pv_view *v, int cont_box_id);` |
| `pv_set_cont_item` | function | `include/page_view.h:1364` | `void pv_set_cont_item(pv_view *v, int cont_item);` |
| `pv_set_emphasis` | function | `include/page_view.h:1202` | `void pv_set_emphasis(pv_view *v, int bold, int italic);` |
| `pv_set_flex` | function | `include/page_view.h:1357` | `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...` |
| `pv_set_flex_mauto` | function | `include/page_view.h:1360` | `void pv_set_flex_mauto(pv_view *v, int mauto);` |
| `pv_set_float` | function | `include/page_view.h:1378` | `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...` |
| `pv_set_float_w` | function | `include/page_view.h:1375` | `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...` |
| `pv_set_grad_text` | function | `include/page_view.h:1318` | `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4);` |
| `pv_set_grid` | function | `include/page_view.h:1349` | `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);` |
| `pv_set_grid_area` | function | `include/page_view.h:1338` | `void pv_set_grid_area(pv_view *v, int row_start, int col_start);` |
| `pv_set_grid_rows` | function | `include/page_view.h:1339` | `void pv_set_grid_rows(pv_view *v, int grid_rows);` |
| `pv_set_input_checked` | function | `include/page_view.h:1462` | `void pv_set_input_checked(pv_view *v, int checked);` |
| `pv_set_input_extent` | function | `include/page_view.h:1466` | `void pv_set_input_extent(pv_view *v, int cols, int rows);` |
| `pv_set_input_placeholder` | function | `include/page_view.h:1467` | `void pv_set_input_placeholder(pv_view *v, int ph_color);` |
| `pv_set_input_select_opts` | function | `include/page_view.h:1480` | `void pv_set_input_select_opts(pv_view *v, const char *select_opts);` |
| `pv_set_justify_self` | function | `include/page_view.h:1420` | `void pv_set_justify_self(pv_view *v, int justify_self);` |
| `pv_set_node_id` | function | `include/page_view.h:1404` | `void pv_set_node_id(pv_view *v, dom_node_id node_id);` |
| `pv_set_oof` | function | `include/page_view.h:1417` | `void pv_set_oof(pv_view *v, int oof);` |
| `pv_set_own_box` | function | `include/page_view.h:1413` | `void pv_set_own_box(pv_view *v, int box_id);` |
| `pv_set_row_span` | function | `include/page_view.h:1334` | `void pv_set_row_span(pv_view *v, int row_span);` |
| `pv_set_text_ext` | function | `include/page_view.h:1312` | `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);` |
| `pv_set_text_style` | function | `include/page_view.h:1226` | `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);` |
| `pv_set_ua_tag` | function | `include/page_view.h:1344` | `void pv_set_ua_tag(pv_view *v, int ua_tag);` |
| `pv_status` | enum | `include/page_view.h:40` | `` |
| `pv_svg_append_root_attrs` | function | `include/page_view.h:1473` | `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);` |
| `pv_text_ext` | struct | `include/page_view.h:1242` | `` |
| `pv_text_ext_reset` | function | `include/page_view.h:1297` | `void pv_text_ext_reset(pv_text_ext *e);` |
| `pv_ua_control_def` | function | `include/page_view.h:1447` | `void pv_ua_control_def(pv_input_type type, dom_node_id node, pv_box_def *out);` |
| `pv_ua_flow_def` | function | `include/page_view.h:1449` | `void pv_ua_flow_def(int flow, dom_node_id node, pv_box_def *out);` |
| `pv_view` | struct | `include/page_view.h:961` | `` |
| `resolved` | function | `include/page_view.h:1023` | `* author CSS is still resolved (the presentation layer decides whether to apply it). * pv_build_ex is pv_build_full...` |
| `run` | function | `include/page_view.h:1321` | `* run (cont_id, the bx_display, the parsed gap/justify/cols, plus flex-wrap/ * row-gap/align-items). No-op on an...` |
| `scale` | function | `include/page_view.h:749` | `* scale(1)) and rotate in whole degrees (transform_rotate);` |
| `shc_cache` | struct | `include/page_view.h:1061` | `` |
| `tree` | function | `include/page_view.h:797` | `* box tree (a mask covers its whole subtree);` |
| `word_spacing` | type_alias | `include/page_view.h:1242` | `typedef struct pv_text_ext { int font_family, text_transform, letter_spacing, word_spacing;` |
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
| `PT_MAX_SAMPLES` | macro | `include/perf_trace.h:35` | `#define PT_MAX_SAMPLES` |
| `order` | enum | `include/perf_trace.h:74` | `` |
| `pt_count` | function | `include/perf_trace.h:60` | `size_t pt_count(const pt_trace *t, pt_stage stage);` |
| `pt_elapsed_us` | function | `include/perf_trace.h:53` | `uint64_t pt_elapsed_us(uint64_t start_us, uint64_t end_us);` |
| `pt_format` | function | `include/perf_trace.h:79` | `size_t pt_format(const pt_trace *t, char *buf, size_t cap);` |
| `pt_init` | function | `include/perf_trace.h:49` | `void pt_init(pt_trace *t);` |
| `pt_last_us` | function | `include/perf_trace.h:63` | `uint64_t pt_last_us(const pt_trace *t, pt_stage stage);` |
| `pt_max_us` | function | `include/perf_trace.h:67` | `uint64_t pt_max_us(const pt_trace *t, pt_stage stage);` |
| `pt_median_us` | function | `include/perf_trace.h:68` | `uint64_t pt_median_us(const pt_trace *t, pt_stage stage);` |
| `pt_min_us` | function | `include/perf_trace.h:66` | `uint64_t pt_min_us(const pt_trace *t, pt_stage stage);` |
| `pt_record` | function | `include/perf_trace.h:57` | `void pt_record(pt_trace *t, pt_stage stage, uint64_t elapsed_us);` |
| `pt_stage_name` | function | `include/perf_trace.h:72` | `const char *pt_stage_name(pt_stage stage);` |
| `pt_stage_stats` | struct | `include/perf_trace.h:37` | `` |
| `pt_trace` | struct | `include/perf_trace.h:44` | `` |
| `samples` | type_alias | `include/perf_trace.h:36` | `typedef struct pt_stage_stats { uint64_t samples[PT_MAX_SAMPLES];` |
| `stage` | type_alias | `include/perf_trace.h:43` | `typedef struct pt_trace { pt_stage_stats stage[PT_STAGE_COUNT];` |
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
| `free` | function | `include/prefs.h:78` | `* free(). */ prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len);` |
| `prefs_bookmark_index` | function | `include/prefs.h:88` | `int prefs_bookmark_index(const prefs_state *p, const char *url);` |
| `prefs_bookmarks_clear` | function | `include/prefs.h:105` | `void prefs_bookmarks_clear(prefs_state *p);` |
| `prefs_entry` | struct | `include/prefs.h:45` | `` |
| `prefs_free` | function | `include/prefs.h:75` | `void prefs_free(prefs_state *p);` |
| `prefs_history_remove` | function | `include/prefs.h:102` | `void prefs_history_remove(prefs_state *p, size_t i);` |
| `prefs_init` | function | `include/prefs.h:72` | `void prefs_init(prefs_state *p);` |
| `prefs_state` | struct | `include/prefs.h:50` | `` |
| `prefs_status` | enum | `include/prefs.h:36` | `` |
| `prefs_suggest` | function | `include/prefs.h:113` | `int prefs_suggest(const prefs_state *p, const prefs_entry *marks, size_t n_marks, const char *query, char *out...` |
| `theme_mode` | type_alias | `include/prefs.h:49` | `typedef struct prefs_state { int theme_mode;` |
| `FREEDOM_PRES_HINTS_H` | macro | `include/pres_hints.h:8` | `#define FREEDOM_PRES_HINTS_H` |
| `PH_ATTR_MAX` | macro | `include/pres_hints.h:17` | `#define PH_ATTR_MAX` |
| `PH_CENTERED` | macro | `include/pres_hints.h:26` | `#define PH_CENTERED` |
| `PH_DIM_MAX_PX` | macro | `include/pres_hints.h:18` | `#define PH_DIM_MAX_PX` |
| `PH_FRAME_COLOR` | macro | `include/pres_hints.h:54` | `#define PH_FRAME_COLOR` |
| `PH_QUIRKS` | macro | `include/pres_hints.h:27` | `#define PH_QUIRKS` |
| `ph_apply` | function | `include/pres_hints.h:37` | `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs);` |
| `ph_cell_padding` | function | `include/pres_hints.h:51` | `void ph_cell_padding(int cellpad, css_style *cs);` |
| `ph_frame` | function | `include/pres_hints.h:62` | `void ph_frame(int width, int style, int color, css_style *cs);` |
| `ph_parse_dimension` | function | `include/pres_hints.h:24` | `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille);` |
| `ph_parse_nonneg` | function | `include/pres_hints.h:40` | `int ph_parse_nonneg(const char *s, size_t len, int *out);` |
| `ph_parse_valign` | function | `include/pres_hints.h:44` | `int ph_parse_valign(const char *s, size_t len);` |
| `ph_row_box` | function | `include/pres_hints.h:65` | `void ph_row_box(css_style *cs);` |
| `ph_table_border` | function | `include/pres_hints.h:58` | `int ph_table_border(ph_attr_fn get, void *ctx, int *color);` |
| `ph_table_cellpadding` | function | `include/pres_hints.h:47` | `int ph_table_cellpadding(ph_attr_fn get, void *ctx);` |
| `ph_top` | enum | `include/pres_hints.h:32` | `` |
| `ph_top_layer` | function | `include/pres_hints.h:35` | `void ph_top_layer(css_style *cs, ph_top kind, int em, const css_style *backdrop);` |
| `FREEDOM_PROFILE_H` | macro | `include/profile.h:2` | `#define FREEDOM_PROFILE_H` |
| `PROFILE_KEY_FILE` | macro | `include/profile.h:32` | `#define PROFILE_KEY_FILE` |
| `PROFILE_PREFS_FILE` | macro | `include/profile.h:33` | `#define PROFILE_PREFS_FILE` |
| `absent` | function | `include/profile.h:53` | `* the keyfile when absent (0600, atomic write);` |
| `closed` | function | `include/profile.h:54` | `* wrong size fails closed (PROFILE_ERR_KEY, never overwritten). Derives the * AEAD key (Argon2id, per-device salt)...` |
| `dir` | type_alias | `include/profile.h:45` | `typedef struct profile_ctx { char dir[1024];` |
| `profile_close` | function | `include/profile.h:72` | `void profile_close(profile_ctx *ctx);` |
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
| `IMG_FAIL_OK` | function | `include/render_doc.h:399` | `* IMG_FAIL_OK (not a failure) or the reason is unknown. */ const char *rd_image_fail_label(img_fail_reason reason);` |
| `RD_IMAGE` | function | `include/render_doc.h:60` | `* RD_IMAGE (image src) and RD_INPUT (the owning form's action);` |
| `RD_UA_CONTROL_FONT` | macro | `include/render_doc.h:66` | `#define RD_UA_CONTROL_FONT` |
| `RD_UA_CONTROL_INK` | macro | `include/render_doc.h:67` | `#define RD_UA_CONTROL_INK` |
| `decision` | function | `include/render_doc.h:393` | `* decision (e.g. "image (allowed)" / "image blocked: tracking pixel"). Never * NULL. */ const char...` |
| `default` | function | `include/render_doc.h:165` | `* default (layout is structure, not author styling, and leaks nothing to the * network) so the presentation layer...` |
| `form` | function | `include/render_doc.h:64` | `* form (-1 = none);` |
| `img_fail_reason` | enum | `include/render_doc.h:35` | `` |
| `kind` | type_alias | `include/render_doc.h:68` | `typedef struct rd_block { rd_kind kind;` |
| `list` | function | `include/render_doc.h:19` | `* inert display list (page_view) and the presentation orchestrator (the GUI and * the --headless writer). It decides...` |
| `rd_at` | function | `include/render_doc.h:347` | `const rd_block *rd_at(const rd_doc *d, size_t i);` |
| `rd_block` | struct | `include/render_doc.h:69` | `` |
| `rd_block_heading_level` | function | `include/render_doc.h:390` | `int rd_block_heading_level(const rd_block *b);` |
| `rd_block_tag` | function | `include/render_doc.h:383` | `const char *rd_block_tag(const rd_block *b);` |
| `rd_box_at` | function | `include/render_doc.h:361` | `const pv_box_def *rd_box_at(const rd_doc *d, size_t i);` |
| `rd_box_count` | function | `include/render_doc.h:360` | `size_t rd_box_count(const rd_doc *d);` |
| `rd_canvas_find` | function | `include/render_doc.h:359` | `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href);` |
| `rd_cont_at` | function | `include/render_doc.h:371` | `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i);` |
| `rd_cont_count` | function | `include/render_doc.h:370` | `size_t rd_cont_count(const rd_doc *d);` |
| `rd_count` | function | `include/render_doc.h:346` | `size_t rd_count(const rd_doc *d);` |
| `rd_doc` | struct | `include/render_doc.h:284` | `` |
| `rd_free` | function | `include/render_doc.h:343` | `void rd_free(rd_doc *d);` |
| `rd_image_url` | function | `include/render_doc.h:358` | `const char *rd_image_url(const rd_doc *d, const char *url);` |
| `rd_input_invisible` | function | `include/render_doc.h:409` | `int rd_input_invisible(int input_type);` |
| `rd_input_label` | function | `include/render_doc.h:404` | `const char *rd_input_label(int input_type);` |
| `rd_kind` | enum | `include/render_doc.h:43` | `` |
| `rd_kind_name` | function | `include/render_doc.h:375` | `const char *rd_kind_name(rd_kind k);` |
| `rd_link_blank` | function | `include/render_doc.h:354` | `int rd_link_blank(const rd_doc *d, const char *href);` |
| `rd_link_of` | function | `include/render_doc.h:352` | `const char *rd_link_of(const rd_doc *d, dom_node_id node);` |
| `rd_motion` | function | `include/render_doc.h:363` | `const cmo_table *rd_motion(const rd_doc *d);` |
| `rd_motion_show` | function | `include/render_doc.h:366` | `void rd_motion_show(rd_doc *d, const mo_state *s);` |
| `rd_status` | enum | `include/render_doc.h:324` | `` |
| `rdp_images_warning` | function | `include/render_doc.h:333` | `* rdp_images_warning() is prepended so the user is always told. Each image * becomes an RD_IMAGE block whose...` |
| `to` | function | `include/render_doc.h:270` | `* belongs to (-1 = none);` |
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
| `RP_METHOD_MAX` | macro | `include/request_policy.h:64` | `#define RP_METHOD_MAX` |
| `rp_decision` | enum | `include/request_policy.h:21` | `` |
| `rp_headers_drop` | function | `include/request_policy.h:60` | `void rp_headers_drop(char *lines, const char *name);` |
| `rp_headers_have` | function | `include/request_policy.h:73` | `static inline int rp_headers_have(const char *lines, const char *name)` |
| `rp_host_of` | function | `include/request_policy.h:30` | `int rp_host_of(const char *url, char *out, size_t out_size);` |
| `rp_method_ok` | function | `include/request_policy.h:65` | `int rp_method_ok(const char *m);` |
| `rp_redirect_to_get` | function | `include/request_policy.h:69` | `int rp_redirect_to_get(long code, const char *method);` |
| `rp_same_site` | function | `include/request_policy.h:37` | `int rp_same_site(const char *top_level_url, const char *request_url);` |
| `rp_sanitize_request_headers` | function | `include/request_policy.h:57` | `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap);` |
| `rp_site_of` | function | `include/request_policy.h:34` | `int rp_site_of(const char *host, char *out, size_t out_size);` |
| `FREEDOM_RESOURCE_GATE_H` | macro | `include/resource_gate.h:2` | `#define FREEDOM_RESOURCE_GATE_H` |
| `headers` | function | `include/resource_gate.h:13` | `* ctype and headers ("Name: value" lines) may be NULL. */ int rsg_admits(rqm_dest dest, const char *initiator, const...` |
| `rsg_coop_hop` | function | `include/resource_gate.h:31` | `void rsg_coop_hop(rsg_coop_hops *h, const char *from, const char *headers);` |
| `rsg_coop_hops` | struct | `include/resource_gate.h:28` | `` |
| `rsg_coop_keeps` | function | `include/resource_gate.h:25` | `int rsg_coop_keeps(rsg_coop_policy prev, const char *prev_origin, int fresh, rsg_coop_policy next, const char...` |
| `rsg_coop_keeps_via` | function | `include/resource_gate.h:34` | `int rsg_coop_keeps_via(rsg_coop_policy prev, const char *prev_origin, int fresh, const rsg_coop_hops *h...` |
| `FREEDOM_SCROLL_REQ_H` | macro | `include/scroll_req.h:2` | `#define FREEDOM_SCROLL_REQ_H` |
| `SRQ_MAX_COORD` | macro | `include/scroll_req.h:21` | `#define SRQ_MAX_COORD` |
| `SRQ_WIRE_N` | macro | `include/scroll_req.h:22` | `#define SRQ_WIRE_N` |
| `kind` | type_alias | `include/scroll_req.h:36` | `typedef struct srq_req { int kind;` |
| `scroll` | type_alias | `include/scroll_req.h:47` | `typedef struct srq_view { double scroll;` |
| `srq_behavior` | enum | `include/scroll_req.h:31` | `` |
| `srq_block` | enum | `include/scroll_req.h:33` | `` |
| `srq_decode` | function | `include/scroll_req.h:65` | `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out);` |
| `srq_encode` | function | `include/scroll_req.h:59` | `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N]);` |
| `srq_kind` | enum | `include/scroll_req.h:24` | `` |
| `srq_req` | struct | `include/scroll_req.h:37` | `` |
| `srq_smooth` | function | `include/scroll_req.h:77` | `int srq_smooth(const srq_req *r, int root_smooth);` |
| `srq_target` | function | `include/scroll_req.h:72` | `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom, double *out);` |
| `srq_view` | struct | `include/scroll_req.h:48` | `` |
| `FREEDOM_SECURE_FETCH_H` | macro | `include/secure_fetch.h:2` | `#define FREEDOM_SECURE_FETCH_H` |
| `SF_CONNECT_TIMEOUT_MS` | macro | `include/secure_fetch.h:268` | `#define SF_CONNECT_TIMEOUT_MS` |
| `SF_DEFAULT_KEX_GROUPS` | macro | `include/secure_fetch.h:218` | `#define SF_DEFAULT_KEX_GROUPS` |
| `SF_DEFAULT_MAX_BODY` | macro | `include/secure_fetch.h:244` | `#define SF_DEFAULT_MAX_BODY` |
| `SF_DEFAULT_MAX_REDIRECTS` | macro | `include/secure_fetch.h:270` | `#define SF_DEFAULT_MAX_REDIRECTS` |
| `SF_DEFAULT_TIMEOUT_MS` | macro | `include/secure_fetch.h:245` | `#define SF_DEFAULT_TIMEOUT_MS` |
| `SF_DEFAULT_USER_AGENT` | macro | `include/secure_fetch.h:243` | `#define SF_DEFAULT_USER_AGENT` |
| `SF_DOH_URL` | macro | `include/secure_fetch.h:272` | `#define SF_DOH_URL` |
| `SF_HDR_CANCEL` | macro | `include/secure_fetch.h:87` | `#define SF_HDR_CANCEL` |
| `SF_IMPERSONATE_KEX_GROUPS` | macro | `include/secure_fetch.h:227` | `#define SF_IMPERSONATE_KEX_GROUPS` |
| `SF_IMPERSONATE_TLS12_CIPHERS` | macro | `include/secure_fetch.h:232` | `#define SF_IMPERSONATE_TLS12_CIPHERS` |
| `SF_IMPERSONATE_TLS13_CIPHERS` | macro | `include/secure_fetch.h:228` | `#define SF_IMPERSONATE_TLS13_CIPHERS` |
| `SF_MAX_URL` | macro | `include/secure_fetch.h:274` | `#define SF_MAX_URL` |
| `SF_META_MAX` | macro | `include/secure_fetch.h:84` | `#define SF_META_MAX` |
| `SF_RESPONSE_HEADERS_MAX` | macro | `include/secure_fetch.h:85` | `#define SF_RESPONSE_HEADERS_MAX` |
| `SF_SUBRESOURCE_TIMEOUT_MS` | macro | `include/secure_fetch.h:269` | `#define SF_SUBRESOURCE_TIMEOUT_MS` |
| `SF_WS_MAX_MESSAGE` | macro | `include/secure_fetch.h:381` | `#define SF_WS_MAX_MESSAGE` |
| `bits` | function | `include/secure_fetch.h:399` | `* *flags receives CURLWS_* bits (text/binary/close/cont);` |
| `connection` | function | `include/secure_fetch.h:413` | `* on each connection (Zero Trust). Each target is re-validated and a downgrade * to http:// is refused. Exceeding...` |
| `exhausted` | function | `include/secure_fetch.h:444` | `* is exhausted (*next untouched). `allowlisted` enables the sovereignty rung. */ int sf_fallback_policy(sf_status...` |
| `left` | function | `include/secure_fetch.h:448` | `* POST only if it never left (request_sent 0): resending one that the server may already have * acted on spends a...` |
| `page` | function | `include/secure_fetch.h:293` | `* a trusted page (the caller gates). Safe from any thread. */ char *sf_document_cookie(const char *url, const char...` |
| `policy` | type_alias | `include/secure_fetch.h:90` | `typedef struct sf_config { sf_policy policy;` |
| `rp_sanitize_request_headers` | function | `include/secure_fetch.h:129` | `* rp_sanitize_request_headers ("Name: value\n" lines);` |
| `sf_accept_language_or_default` | function | `include/secure_fetch.h:309` | `const char *sf_accept_language_or_default(const char *lang);` |
| `sf_chain_info` | struct | `include/secure_fetch.h:68` | `` |
| `sf_config` | struct | `include/secure_fetch.h:91` | `` |
| `sf_cookie_sent_for` | function | `include/secure_fetch.h:289` | `size_t sf_cookie_sent_for(const char *url, const char *top, char *out, size_t outsz);` |
| `sf_cookie_store` | function | `include/secure_fetch.h:297` | `int sf_cookie_store(const char *line);` |
| `sf_document_url` | function | `include/secure_fetch.h:351` | `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap);` |
| `sf_get` | function | `include/secure_fetch.h:422` | `* sf_get (Zero Trust): an insecure POST is not representable. Does not follow * redirects (the caller inspects...` |
| `sf_global_init` | function | `include/secure_fetch.h:282` | `void sf_global_init(void);` |
| `sf_header_value` | function | `include/secure_fetch.h:362` | `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz);` |
| `sf_impersonate_kex_groups` | function | `include/secure_fetch.h:313` | `const char *sf_impersonate_kex_groups(void);` |
| `sf_impersonate_tls13_ciphers` | function | `include/secure_fetch.h:314` | `const char *sf_impersonate_tls13_ciphers(void);` |
| `sf_is_redirect_code` | function | `include/secure_fetch.h:345` | `int sf_is_redirect_code(long http_code);` |
| `sf_policy` | enum | `include/secure_fetch.h:48` | `` |
| `sf_proxy_type` | enum | `include/secure_fetch.h:77` | `` |
| `sf_rcache_clear` | function | `include/secure_fetch.h:474` | `void sf_rcache_clear(void);` |
| `sf_rcache_get` | function | `include/secure_fetch.h:473` | `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap);` |
| `sf_rcache_put` | function | `include/secure_fetch.h:472` | `int sf_rcache_put(const char *from, const char *to, time_t now);` |
| `sf_rcache_set_backing` | function | `include/secure_fetch.h:483` | `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx);` |
| `sf_response` | struct | `include/secure_fetch.h:180` | `` |
| `sf_response_free` | function | `include/secure_fetch.h:433` | `void sf_response_free(sf_response *resp);` |
| `sf_status` | enum | `include/secure_fetch.h:25` | `` |
| `sf_user_agent_or_default` | function | `include/secure_fetch.h:305` | `const char *sf_user_agent_or_default(const char *ua);` |
| `sf_ws` | type_alias | `include/secure_fetch.h:382` | `typedef struct sf_ws sf_ws;` |
| `sf_ws_close` | function | `include/secure_fetch.h:409` | `void sf_ws_close(sf_ws *ws);` |
| `sf_ws_fd` | function | `include/secure_fetch.h:406` | `int sf_ws_fd(const sf_ws *ws);` |
| `sf_xfer_phase` | enum | `include/secure_fetch.h:89` | `` |
| `skipped` | function | `include/secure_fetch.h:334` | `* skipped (a classical key exchange is accepted);` |
| `status` | type_alias | `include/secure_fetch.h:179` | `typedef struct sf_response { sf_status status;` |
| `validators` | function | `include/secure_fetch.h:19` | `* The security logic lives in pure validators (no I/O);` |
| `FREEDOM_SEL_SYNTAX_H` | macro | `include/sel_syntax.h:5` | `#define FREEDOM_SEL_SYNTAX_H` |
| `SX_MAX_DEPTH` | macro | `include/sel_syntax.h:11` | `#define SX_MAX_DEPTH` |
| `sx_valid` | function | `include/sel_syntax.h:14` | `int sx_valid(const char *s, size_t n);` |
| `FREEDOM_SELECT_MENU_H` | macro | `include/select_menu.h:2` | `#define FREEDOM_SELECT_MENU_H` |
| `SM_DISABLED` | macro | `include/select_menu.h:16` | `#define SM_DISABLED` |
| `SM_FLAGS` | macro | `include/select_menu.h:20` | `#define SM_FLAGS` |
| `SM_GROUP` | macro | `include/select_menu.h:17` | `#define SM_GROUP` |
| `SM_HIDDEN` | macro | `include/select_menu.h:19` | `#define SM_HIDDEN` |
| `SM_IN_GROUP` | macro | `include/select_menu.h:18` | `#define SM_IN_GROUP` |
| `SM_MAX_ROWS` | macro | `include/select_menu.h:22` | `#define SM_MAX_ROWS` |
| `SM_SELECTED` | macro | `include/select_menu.h:15` | `#define SM_SELECTED` |
| `h` | type_alias | `include/select_menu.h:55` | `typedef struct sm_box { double x, y, w, h;` |
| `sm_append` | function | `include/select_menu.h:36` | `int sm_append(sm_buf *b, unsigned flags, const char *value, size_t vlen, const char *label, size_t llen);` |
| `sm_box` | struct | `include/select_menu.h:56` | `` |
| `sm_buf` | struct | `include/select_menu.h:32` | `` |
| `sm_current` | function | `include/select_menu.h:44` | `int sm_current(const char *opts, int choice, sm_opt *out);` |
| `sm_opt` | struct | `include/select_menu.h:24` | `` |
| `sm_parse` | function | `include/select_menu.h:40` | `size_t sm_parse(const char *opts, int visible, sm_opt *out, size_t cap);` |
| `sm_pickable` | function | `include/select_menu.h:47` | `int sm_pickable(const sm_opt *o);` |
| `sm_place` | function | `include/select_menu.h:64` | `int sm_place(double ax, double ay, double aw, double ah, double want_w, size_t n, double row_h, double vx, double...` |
| `sm_row_at` | function | `include/select_menu.h:71` | `int sm_row_at(const sm_box *b, size_t n, size_t first, double px, double py);` |
| `sm_scroll` | function | `include/select_menu.h:68` | `size_t sm_scroll(const sm_box *b, size_t n, size_t first, int row);` |
| `sm_step` | function | `include/select_menu.h:51` | `int sm_step(const sm_opt *o, size_t n, int from, int dir, size_t steps);` |
| `sm_type` | function | `include/select_menu.h:54` | `int sm_type(const sm_opt *o, size_t n, int from, const char *prefix, size_t len);` |
| `FREEDOM_SETTINGS_PAGE_H` | macro | `include/settings_page.h:2` | `#define FREEDOM_SETTINGS_PAGE_H` |
| `STP_COLUMN_W` | macro | `include/settings_page.h:24` | `#define STP_COLUMN_W` |
| `STP_COMPACT_W` | macro | `include/settings_page.h:23` | `#define STP_COMPACT_W` |
| `STP_MAX_ENGINES` | macro | `include/settings_page.h:20` | `#define STP_MAX_ENGINES` |
| `STP_MAX_EXTS` | macro | `include/settings_page.h:19` | `#define STP_MAX_EXTS` |
| `STP_MAX_HOSTS` | macro | `include/settings_page.h:18` | `#define STP_MAX_HOSTS` |
| `STP_MAX_ITEMS` | macro | `include/settings_page.h:17` | `#define STP_MAX_ITEMS` |
| `STP_SIDE_NARROW` | macro | `include/settings_page.h:22` | `#define STP_SIDE_NARROW` |
| `STP_SIDE_W` | macro | `include/settings_page.h:21` | `#define STP_SIDE_W` |
| `cat` | type_alias | `include/settings_page.h:146` | `typedef struct stp_state { stp_cat cat;` |
| `h` | type_alias | `include/settings_page.h:128` | `typedef struct stp_rect { double x, y, w, h;` |
| `it` | type_alias | `include/settings_page.h:175` | `typedef struct stp_layout { stp_item it[STP_MAX_ITEMS];` |
| `kind` | type_alias | `include/settings_page.h:132` | `typedef struct stp_item { stp_kind kind;` |
| `stp_act` | enum | `include/settings_page.h:76` | `` |
| `stp_build` | function | `include/settings_page.h:184` | `void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout *out);` |
| `stp_cat` | enum | `include/settings_page.h:26` | `` |
| `stp_cat_name` | function | `include/settings_page.h:208` | `const char *stp_cat_name(stp_cat c);` |
| `stp_cat_title` | function | `include/settings_page.h:209` | `const char *stp_cat_title(stp_cat c);` |
| `stp_field` | enum | `include/settings_page.h:64` | `` |
| `stp_find` | function | `include/settings_page.h:195` | `int stp_find(const stp_layout *l, int act, int arg);` |
| `stp_font` | enum | `include/settings_page.h:124` | `` |
| `stp_hit` | function | `include/settings_page.h:188` | `const stp_item *stp_hit(const stp_layout *l, double x, double y);` |
| `stp_icon` | enum | `include/settings_page.h:119` | `` |
| `stp_item` | struct | `include/settings_page.h:132` | `` |
| `stp_js` | enum | `include/settings_page.h:38` | `` |
| `stp_kind` | enum | `include/settings_page.h:103` | `` |
| `stp_layout` | struct | `include/settings_page.h:176` | `` |
| `stp_line_h` | function | `include/settings_page.h:202` | `double stp_line_h(stp_font f);` |
| `stp_list` | enum | `include/settings_page.h:41` | `` |
| `stp_list_file` | function | `include/settings_page.h:212` | `const char *stp_list_file(stp_list l);` |
| `stp_opt` | enum | `include/settings_page.h:44` | `` |
| `stp_rect` | struct | `include/settings_page.h:129` | `` |
| `stp_state` | struct | `include/settings_page.h:146` | `` |
| `stp_step` | function | `include/settings_page.h:192` | `int stp_step(const stp_layout *l, int from, int dir);` |
| `stp_store` | enum | `include/settings_page.h:100` | `` |
| `stp_store_url` | function | `include/settings_page.h:101` | `const char *stp_store_url(int store);` |
| `stp_theme` | enum | `include/settings_page.h:37` | `` |
| `stp_wrap` | function | `include/settings_page.h:199` | `size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len);` |
| `FREEDOM_SHA2_H` | macro | `include/sha2.h:2` | `#define FREEDOM_SHA2_H` |
| `SHA_MAX_DIGEST` | macro | `include/sha2.h:18` | `#define SHA_MAX_DIGEST` |
| `sha_alg` | enum | `include/sha2.h:16` | `` |
| `sha_alg_from_name` | function | `include/sha2.h:24` | `int sha_alg_from_name(const char *name, sha_alg *out);` |
| `sha_digest` | function | `include/sha2.h:28` | `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out);` |
| `sha_digest_len` | function | `include/sha2.h:21` | `size_t sha_digest_len(sha_alg alg);` |
| `FREEDOM_SHEET_CACHE_H` | macro | `include/sheet_cache.h:14` | `#define FREEDOM_SHEET_CACHE_H` |
| `hits` | type_alias | `include/sheet_cache.h:43` | `typedef struct shc_stats { unsigned long hits;` |
| `shc_acquire` | function | `include/sheet_cache.h:65` | `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key);` |
| `shc_cache` | type_alias | `include/sheet_cache.h:27` | `typedef struct shc_cache shc_cache;` |
| `shc_css` | function | `include/sheet_cache.h:69` | `const css_sheet *shc_css(const shc_sheet *s);` |
| `shc_current` | function | `include/sheet_cache.h:75` | `const css_sheet *shc_current(const shc_cache *c);` |
| `shc_current_text` | function | `include/sheet_cache.h:78` | `const char *shc_current_text(const shc_cache *c, size_t *len);` |
| `shc_free` | function | `include/sheet_cache.h:60` | `void shc_free(shc_cache *c);` |
| `shc_key` | struct | `include/sheet_cache.h:37` | `` |
| `shc_new` | function | `include/sheet_cache.h:54` | `shc_cache *shc_new(size_t max_text_bytes);` |
| `shc_release` | function | `include/sheet_cache.h:72` | `void shc_release(shc_sheet *s);` |
| `shc_set_clock` | function | `include/sheet_cache.h:57` | `void shc_set_clock(shc_cache *c, uint64_t (*now_us)(void));` |
| `shc_sheet` | type_alias | `include/sheet_cache.h:29` | `typedef struct shc_sheet shc_sheet;` |
| `shc_stats` | struct | `include/sheet_cache.h:44` | `` |
| `shc_stats_get` | function | `include/sheet_cache.h:81` | `void shc_stats_get(const shc_cache *c, shc_stats *out);` |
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
| `FREEDOM_SRI_H` | macro | `include/sri.h:2` | `#define FREEDOM_SRI_H` |
| `SRI_REFUSED` | macro | `include/sri.h:16` | `#define SRI_REFUSED` |
| `sri_hash_ok` | function | `include/sri.h:19` | `int sri_hash_ok(const char *tok, size_t n, const void *data, size_t len);` |
| `sri_ok` | function | `include/sri.h:22` | `int sri_ok(const char *integrity, const void *data, size_t len);` |
| `FREEDOM_STYLE_SET_H` | macro | `include/style_set.h:2` | `#define FREEDOM_STYLE_SET_H` |
| `sts_keep_mask` | function | `include/style_set.h:13` | `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep);` |
| `SQB_MAX_JOBS` | macro | `include/subreq_batch.h:14` | `#define SQB_MAX_JOBS` |
| `SUBREQ_BATCH_H` | macro | `include/subreq_batch.h:10` | `#define SUBREQ_BATCH_H` |
| `ok` | type_alias | `include/subreq_batch.h:26` | `typedef struct sqb_res { int ok;` |
| `sqb` | type_alias | `include/subreq_batch.h:37` | `typedef struct sqb sqb;` |
| `sqb_abandon` | function | `include/subreq_batch.h:46` | `void sqb_abandon(sqb *b);` |

Next: [SYMBOLS_p14.md](SYMBOLS_p14.md)
