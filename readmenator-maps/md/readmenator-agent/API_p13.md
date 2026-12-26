# API (page 13 of 32)
Previous: [API_p12.md](API_p12.md)

## include/page_view.h
Depends on: `include/css.h`, `include/css_motion.h`, `include/data_refs.h`, `include/dom.h`, `include/html_parse.h`
Imported by: `fuzz/fuzz_box_tree.c`, `fuzz/fuzz_dom_debug.c`, `fuzz/fuzz_page_view.c`, `gui/bui_files.c`, `include/box_tree.h`, `include/frame_host.h`, `include/render_doc.h`, `include/tab.h`, `include/video_pick.h`, `include/view_check.h`, `src/dom_debug.c`, `src/freedom.c`, `src/page_view_internal.h`, `src/pv_canvas.c`, `src/pv_links.c`, `src/tab_internal.h`, `tests/test_box_tree.c`, `tests/test_dom_debug.c`, `tests/test_js_adopt.c`, `tests/test_page_view.c`, `tests/test_render_doc.c`
- `container` (function) `include/page_view.h:295` `* cont_id groups runs of one container (-1 = none);`
- `bx_display` (function) `include/page_view.h:296` `* bx_display (flex/grid);`
- `order` (function) `include/page_view.h:360` `* groups the runs of ONE floated element in document order (-1 = not in a float);`
- `itself` (function) `include/page_view.h:434` `* by itself (bx_width_cap2);`
- `box` (function) `include/page_view.h:570` `* middle of this box (HTML 15.3.13);`
- `CSS_LEN_UNSET` (function) `include/page_view.h:674` `* CSS_LEN_UNSET (unset) / CSS_LEN_AUTO. z_index is signed, or CSS_LEN_UNSET. v1 * paints only position:relative (an...`
- `scale` (function) `include/page_view.h:749` `* scale(1)) and rotate in whole degrees (transform_rotate);`
- `tree` (function) `include/page_view.h:797` `* box tree (a mask covers its whole subtree);`
- `declare` (function) `include/page_view.h:1004` `* margin the author did not declare (px or %), 0 on a declared side (the body's * own box, or nothing for 0, owns...`
- `nonzero` (function) `include/page_view.h:1016` `* when nonzero (JS allowed for this page) the <noscript> subtree is suppressed. */ pv_status pv_build_ex(const...`
- `resolved` (function) `include/page_view.h:1023` `* author CSS is still resolved (the presentation layer decides whether to apply it). * pv_build_ex is pv_build_full...`
- `policy` (function) `include/page_view.h:1031` `* TRUSTED parent under full network policy (spec/tab.md §8) -- page_view stays * pure and never fetches. The...`
- `pv_computed_new` (function) `include/page_view.h:1109` `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css, size_t extern_len...`
- `pv_computed_new_cached` (function) `include/page_view.h:1112` `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark, const char *extern_css, size_t...` -- getComputedStyle bridge (spec/js_computed_style.md).
- `pv_computed_get` (function) `include/page_view.h:1120` `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st, double *font_px, int *inherited_color...` -- Resolves native_el (a dom_native_node pointer of the SAME document) into *st; when non-NULL, *font_px receives its...
- `pv_computed_var` (function) `include/page_view.h:1125` `int pv_computed_var(pv_computed *pc, const void *native_el, const char *name, char *out, size_t cap);` -- The computed value of the custom property `name` ("--x") of native_el, var() substituted.
- `pv_computed_pseudo` (function) `include/page_view.h:1129` `int pv_computed_pseudo(pv_computed *pc, const void *native_el, int which, css_style *st, double *font_px, int...` -- The style of the element's `which` (CSS_PSEUDO_*) pseudo-element, what it inherits from the element * included.
- `pv_computed_stamp` (function) `include/page_view.h:1133` `void pv_computed_stamp(pv_computed *pc, uint64_t stamp);` -- The style of the element's `which` (CSS_PSEUDO_*) pseudo-element, what it inherits from the element * included.
- `pv_computed_free` (function) `include/page_view.h:1135` `void pv_computed_free(pv_computed *pc);`
- `cause` (function) `include/page_view.h:1139` `* cause (spec/css_drops.md). Builds no view and changes nothing -- it exists so * "what is this page's CSS losing?"...`
- `pv_new` (function) `include/page_view.h:1151` `pv_view *pv_new(void);` -- Allocates an empty view (used by the IPC deserialiser to rebuild a view on the * receiving side).
- `form` (function) `include/page_view.h:1170` `* form (-1 if none);`
- `pv_set_emphasis` (function) `include/page_view.h:1202` `void pv_set_emphasis(pv_view *v, int bold, int italic);` -- Sets the inline emphasis flags (bold from <b>/<strong>/<th>, italic from <i>/<em>) on the most recently appended run.
- `default` (function) `include/page_view.h:1207` `* structure is carried by default (not gated by caps.css). */ void pv_set_indent(pv_view *v, int indent);`
- `pv_set_color` (function) `include/page_view.h:1210` `void pv_set_color(pv_view *v, int fg_rgb);`
- `pv_set_bgcolor` (function) `include/page_view.h:1217` `void pv_set_bgcolor(pv_view *v, int bg_rgb);` -- Sets the author background-color (packed 0xRRGGBB, or -1 for none) on the most recently appended run.
- `pv_set_text_style` (function) `include/page_view.h:1226` `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);` -- Sets the author text presentation (text_align as a css_align, font_scale as a font-size percent or 0, font_abs as 1...
- `pv_text_ext_reset` (function) `include/page_view.h:1297` `void pv_text_ext_reset(pv_text_ext *e);` -- Gradient text (2026-07-19). text_fill: -webkit-text-fill-color from the nearest ancestor that sets it (packed /...
- `ancestors` (function) `include/page_view.h:1302` `* itself by walking its ancestors (css_visibility, 0 = unset). * * An explicit value on the run WINS over the box...`
- `pv_set_text_ext` (function) `include/page_view.h:1312` `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);`
- `pv_set_grad_text` (function) `include/page_view.h:1318` `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4);` -- Sets the gradient-text fill (grad_text_*) verbatim on the most recently appended run. n < 2 is a no-op (no gradient).
- `run` (function) `include/page_view.h:1321` `* run (cont_id, the bx_display, the parsed gap/justify/cols, plus flex-wrap/ * row-gap/align-items). No-op on an...`
- `pv_set_row_span` (function) `include/page_view.h:1334` `void pv_set_row_span(pv_view *v, int row_span);` -- Sets the container's grid track sizes and this run's ITEM column span on the most recently appended run...
- `pv_set_grid_area` (function) `include/page_view.h:1338` `void pv_set_grid_area(pv_view *v, int row_start, int col_start);` -- Sets the last run's RESOLVED named-grid cell (-1, -1 = auto-placed).
- `pv_set_grid_rows` (function) `include/page_view.h:1339` `void pv_set_grid_rows(pv_view *v, int grid_rows);`
- `pv_set_ua_tag` (function) `include/page_view.h:1344` `void pv_set_ua_tag(pv_view *v, int ua_tag);` -- Sets the last run's ua_tag (a bx_ua_tag code: the user-agent box identity of its nearest block-level ancestor).
- `pv_set_cont_box` (function) `include/page_view.h:1348` `void pv_set_cont_box(pv_view *v, int cont_box_id);` -- Sets the last run's cont_box_id (the box enclosing its container's items; -1 = * none).
- `pv_set_grid` (function) `include/page_view.h:1349` `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);`
- `pv_set_flex` (function) `include/page_view.h:1357` `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...` -- Stage 3: sets the flex per-item values on the most recently appended run — the ITEM's resolved grow/shrink (x100, -1...
- `pv_set_flex_mauto` (function) `include/page_view.h:1360` `void pv_set_flex_mauto(pv_view *v, int mauto);` -- Stage 3: sets the flex per-item values on the most recently appended run — the ITEM's resolved grow/shrink (x100, -1...
- `pv_set_cont_item` (function) `include/page_view.h:1364` `void pv_set_cont_item(pv_view *v, int cont_item);` -- Sets the container-item ordinal on the most recently appended run (-1 = none). * No-op on an empty or NULL view; the...
- `pv_set_float_w` (function) `include/page_view.h:1375` `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...` -- Stamps the float founder's own declared width halves (pv_run.float_w) on the * most recently appended run.
- `pv_set_float` (function) `include/page_view.h:1378` `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...`
- `pv_set_box` (function) `include/page_view.h:1388` `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);` -- Sets the author box model on the most recently appended run (left/right insets, width cap, centered flag, and...
- `pv_set_box_pct` (function) `include/page_view.h:1394` `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);` -- Sets the symbolic percentage width cap (per-mille, 0 = none; Hito 32) on the most recently appended run.
- `pv_set_box_maxw` (function) `include/page_view.h:1399` `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);` -- Sets the max-width cap (px half, 0 = none; per-mille half, 0 = none) on the most * recently appended run.
- `pv_set_node_id` (function) `include/page_view.h:1404` `void pv_set_node_id(pv_view *v, dom_node_id node_id);` -- Keystone (Stage 0) setter for the most recently appended run: the dom_node_id of the source element.
- `pv_set_block_id` (function) `include/page_view.h:1409` `void pv_set_block_id(pv_view *v, int block_id);` -- Box engine (Hito 23b-8) setter for the most recently appended run: the block_id of the box-carrying block it belongs...
- `pv_set_own_box` (function) `include/page_view.h:1413` `void pv_set_own_box(pv_view *v, int box_id);` -- Records the replaced element's own box def index on the last appended run.
- `pv_set_oof` (function) `include/page_view.h:1417` `void pv_set_oof(pv_view *v, int oof);` -- Records out-of-flow subtree membership on the last appended run (see * pv_run.oof_subtree).
- `pv_set_justify_self` (function) `include/page_view.h:1420` `void pv_set_justify_self(pv_view *v, int justify_self);` -- Records out-of-flow subtree membership on the last appended run (see * pv_run.oof_subtree).
- `pv_set_block_node` (function) `include/page_view.h:1423` `void pv_set_block_node(pv_view *v, dom_node_id id);` -- Records out-of-flow subtree membership on the last appended run (see * pv_run.oof_subtree).
- `pv_set_br_line` (function) `include/page_view.h:1437` `void pv_set_br_line(pv_view *v, int br_line);` -- Sets the last appended run's PV_BR_* flags (see pv_run.br_line); other bits * are dropped.
- `pv_ua_control_def` (function) `include/page_view.h:1447` `void pv_ua_control_def(pv_input_type type, dom_node_id node, pv_box_def *out);` -- The box the user agent's sheet alone gives a form control of this type: no value of the author's * (what a page...
- `pv_ua_flow_def` (function) `include/page_view.h:1449` `void pv_ua_flow_def(int flow, dom_node_id node, pv_box_def *out);` -- The box the user agent's sheet alone gives a form control of this type: no value of the author's * (what a page...
- `pv_cont_count` (function) `include/page_view.h:1457` `size_t pv_cont_count(const pv_view *v);` -- pv_cont_count is v->ncont (0 when v is NULL); pv_cont_at returns conts[i] * (i == a cont_id) or NULL when out of...
- `pv_cont_at` (function) `include/page_view.h:1458` `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i);`
- `pv_set_input_checked` (function) `include/page_view.h:1462` `void pv_set_input_checked(pv_view *v, int checked);` -- Sets the input's checked state (-1 n/a, 0 unchecked, 1 checked) on the most * recently appended run.
- `pv_set_input_extent` (function) `include/page_view.h:1466` `void pv_set_input_extent(pv_view *v, int cols, int rows);` -- Sets the input's checked state (-1 n/a, 0 unchecked, 1 checked) on the most * recently appended run.
- `pv_set_input_placeholder` (function) `include/page_view.h:1467` `void pv_set_input_placeholder(pv_view *v, int ph_color);`
- `pv_svg_append_root_attrs` (function) `include/page_view.h:1473` `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);` -- Appends attrs (e.g.
- `pv_placeholder_color` (function) `include/page_view.h:1476` `int pv_placeholder_color(const css_style *ph);` -- Appends attrs (e.g.
- `pv_set_input_select_opts` (function) `include/page_view.h:1480` `void pv_set_input_select_opts(pv_view *v, const char *select_opts);` -- Sets the <select> options string ("opt||label||opt||label") on the most recently * appended run, taking an owned copy.
- `pv_free` (function) `include/page_view.h:1483` `void pv_free(pv_view *v);` -- Sets the <select> options string ("opt||label||opt||label") on the most recently * appended run, taking an owned copy.
- `pv_count` (function) `include/page_view.h:1486` `size_t pv_count(const pv_view *v);` -- Sets the <select> options string ("opt||label||opt||label") on the most recently * appended run, taking an owned copy.
- `pv_at` (function) `include/page_view.h:1487` `const pv_run *pv_at(const pv_view *v, size_t i);`
- `pv_box_count` (function) `include/page_view.h:1491` `size_t pv_box_count(const pv_view *v);` -- Box tree accessors (Step D). pv_box_count is the number of box definitions; * pv_box_at returns boxes[i] (i == a...
- `pv_box_at` (function) `include/page_view.h:1492` `const pv_box_def *pv_box_at(const pv_view *v, size_t i);`
- `img_h` (function) `include/page_view.h:1502` `* img_h (a px height, or -1 unset) is above the base. */ #define PV_SVG_H_PCT_BASE (-1000000) #define...`
- `pv_links_add` (function) `include/page_view.h:1515` `int pv_links_add(pv_links *l, dom_node_id node, int32_t href);` -- PV_SVG_H_PCT_BASE - per-mille, so the layout resolves it against the box it lays out in.
- `pv_links_find` (function) `include/page_view.h:1517` `const char *pv_links_find(const pv_links *l, dom_node_id node);` -- #define PV_SVG_H_PCT_BASE (-1000000) #define PV_SVG_H_PCT_MAX  100000      /* 10000 %: past it the marker would not...
- `pv_links_blank_add` (function) `include/page_view.h:1519` `int pv_links_blank_add(pv_links *l, int32_t href);` -- #define PV_SVG_H_IS_PCT(h) ((h) < PV_SVG_H_PCT_BASE) #define PV_SVG_H_PCT_OF(h) (PV_SVG_H_PCT_BASE - (h)) /* An...
- `pv_links_is_blank` (function) `include/page_view.h:1520` `int pv_links_is_blank(const pv_links *l, const char *href);`
- `pv_links_copy` (function) `include/page_view.h:1521` `int pv_links_copy(pv_links *dst, const pv_links *src);`
- `pv_links_clear` (function) `include/page_view.h:1522` `void pv_links_clear(pv_links *l);`
- `pv_rebase` (function) `include/page_view.h:1528` `void pv_rebase(pv_view *v, const char *base, pv_resolve_fn resolve, void *ctx);`
- `pv_canvas_find` (function) `include/page_view.h:1546` `const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node);`
- `pv_canvas_count` (function) `include/page_view.h:1547` `size_t pv_canvas_count(const pv_view *v);`
- `pv_canvas_at` (function) `include/page_view.h:1548` `const pv_canvas *pv_canvas_at(const pv_view *v, size_t i);`
- `pv_canvas_clear` (function) `include/page_view.h:1549` `void pv_canvas_clear(pv_view *v);`
- `pv_canvas_src_node` (function) `include/page_view.h:1551` `int32_t pv_canvas_src_node(const char *src);` -- Attaches a copy of a canvas bitmap (src/pv_canvas.c).

## include/pdf_export.h
Imported by: `fuzz/fuzz_pdf_export.c`, `gui/bui_window.h`, `src/download.c`, `src/pdf_export.c`, `tests/test_pdf_export.c`
- `fallback` (function) `include/pdf_export.h:46` `* fallback (PE_ERR_OVERFLOW, out left empty). title == NULL is treated as empty. * Does NOT append the extension...`
- `trusted` (function) `include/pdf_export.h:51` `* dir is trusted (chosen by the app from XDG/$HOME);`
- `literal` (function) `include/pdf_export.h:52` `* trusted literal (e.g. PE_EXT / PE_EXT_PNG);`
- `pe_paginate` (function) `include/pdf_export.h:70` `size_t pe_paginate(const double *tops, const double *heights, size_t n, double page_h, int *out_page, double...` -- Deterministic pagination: lays the rows (document-space tops + heights, in order) onto pages of usable height page_h...

## include/perf_trace.h
Imported by: `src/freedom.c`, `src/perf_trace.c`, `tests/test_perf_trace.c`
- `pt_init` (function) `include/perf_trace.h:49` `void pt_init(pt_trace *t);` -- #define PT_MAX_SAMPLES 256 typedef struct pt_stage_stats { uint64_t samples[PT_MAX_SAMPLES]; size_t   fill;   /*...
- `pt_elapsed_us` (function) `include/perf_trace.h:53` `uint64_t pt_elapsed_us(uint64_t start_us, uint64_t end_us);` -- end_us - start_us with an anti-underflow guard: end < start yields 0 * instead of wrapping to a huge uint64_t.
- `pt_record` (function) `include/perf_trace.h:57` `void pt_record(pt_trace *t, pt_stage stage, uint64_t elapsed_us);` -- Record one sample (microseconds) for the given stage.
- `pt_count` (function) `include/perf_trace.h:60` `size_t pt_count(const pt_trace *t, pt_stage stage);` -- Record one sample (microseconds) for the given stage.
- `pt_last_us` (function) `include/perf_trace.h:63` `uint64_t pt_last_us(const pt_trace *t, pt_stage stage);` -- Record one sample (microseconds) for the given stage.
- `pt_min_us` (function) `include/perf_trace.h:66` `uint64_t pt_min_us(const pt_trace *t, pt_stage stage);` -- Record one sample (microseconds) for the given stage.
- `pt_max_us` (function) `include/perf_trace.h:67` `uint64_t pt_max_us(const pt_trace *t, pt_stage stage);`
- `pt_median_us` (function) `include/perf_trace.h:68` `uint64_t pt_median_us(const pt_trace *t, pt_stage stage);`
- `pt_stage_name` (function) `include/perf_trace.h:72` `const char *pt_stage_name(pt_stage stage);` -- Short lowercase stage name ("fetch".."shape"); "unknown" if out of range. * Static string, never NULL.
- `pt_format` (function) `include/perf_trace.h:79` `size_t pt_format(const pt_trace *t, char *buf, size_t cap);` -- Deterministic dump, one line per stage with count > 0, enum order: stage=<name> n=<total> last_us=<n> min_us=<n>...

## include/popup_link.h
Imported by: `fuzz/fuzz_popup_link.c`, `gui/bui_window.h`, `src/popup_link.c`, `tests/test_popup_link.c`
- `pl_init` (function) `include/popup_link.h:32` `void pl_init(pl_table *t);`
- `pl_link` (function) `include/popup_link.h:36` `int pl_link(pl_table *t, uint32_t opener_uid, uint32_t popup_uid, int token);` -- Records that opener_uid opened popup_uid as `token`.
- `pl_opener_of` (function) `include/popup_link.h:39` `int pl_opener_of(const pl_table *t, uint32_t popup_uid, uint32_t *opener_uid, int *token);` -- Records that opener_uid opened popup_uid as `token`.
- `pl_popup_of` (function) `include/popup_link.h:42` `uint32_t pl_popup_of(const pl_table *t, uint32_t opener_uid, int token);` -- Records that opener_uid opened popup_uid as `token`.
- `pl_route` (function) `include/popup_link.h:46` `int pl_route(const pl_table *t, uint32_t from_uid, int id, uint32_t *dest_uid, char *rel, size_t cap);` -- Routes a message from from_uid. id == 0: to its opener, rel "w<token>". id > 0: to its popup * `id`, rel "o".
- `pl_gone` (function) `include/popup_link.h:51` `size_t pl_gone(pl_table *t, uint32_t uid, pl_note *out, size_t cap);` -- Tab uid is gone: removes every link it is part of and writes up to cap notifications (openers learn their popup...

## include/pq_seal.h
Depends on: `include/local_store.h`
Imported by: `src/http_cache.c`, `src/pq_seal.c`, `tests/test_pq_seal.c`
- `pqs_free` (function) `include/pq_seal.h:41` `void pqs_free(pqs_keys *k);`
- `pqs_buf_free` (function) `include/pq_seal.h:51` `void pqs_buf_free(uint8_t *buf, size_t len);` -- DER of the PRIVATE key: secret, the caller seals it before it touches disk. *der is owned * (release with...

## include/prefetch.h
Imported by: `fuzz/fuzz_prefetch.c`, `gui/bui_window.h`, `src/freedom.c`, `src/page_load.c`, `src/prefetch.c`, `tests/test_prefetch.c`
- `pf_scan` (function) `include/prefetch.h:63` `int pf_scan(const char *html, size_t len, pf_list *out);` -- Lookahead scan of hostile HTML.
- `pf_list_free` (function) `include/prefetch.h:64` `void pf_list_free(pf_list *l);`
- `specifiers` (function) `include/prefetch.h:112` `* specifiers (each < PF_SPEC_MAX) into out[k] and returns how many. Pure. */ size_t pf_scan_imports(const char *js...`
- `pf_find_importmap` (function) `include/prefetch.h:117` `int pf_find_importmap(const char *html, size_t len, size_t *start, size_t *n);` -- Span of the first <script type=importmap> body in html (pure, bounded): 1 with * [*start, *start + *n) set, or 0...
- `started` (function) `include/prefetch.h:123` `* to fetch or no thread started (the caller fetches serially). */ int pf_pool_start_page(pf_pool *p, const char...`
- `pf_pool_add` (function) `include/prefetch.h:129` `int pf_pool_add(pf_pool *p, const char *url);` -- Queues one more URL on a started pool (deduplicated, bounded by PF_MAX_JOBS). * Returns 1 when added, 0 when already...
- `fetch` (function) `include/prefetch.h:134` `* claiming jobs and running fetch(ctx, "GET", url, ...). Returns 0 on success or * -1 when no thread could start...`
- `pf_pool_take` (function) `include/prefetch.h:147` `int pf_pool_take(pf_pool *p, const char *url, int *rc, int *status, char **body, size_t *len, char **ctype);` -- Cache-first take.
- `pf_pool_finish` (function) `include/prefetch.h:153` `void pf_pool_finish(pf_pool *p);` -- Joins the worker threads and frees every unconsumed result.
- `pool` (function) `include/prefetch.h:157` `* whose URL is pooled is served from the pool (a failed prefetch propagates the * failure -- never refetched);`
- `pf_pooled_fetch` (function) `include/prefetch.h:167` `int pf_pooled_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int...`

## include/prefs.h
Imported by: `fuzz/fuzz_prefs.c`, `gui/bui_window.h`, `include/profile.h`, `include/ui.h`, `src/prefs.c`, `tests/test_prefs.c`, `tests/test_profile.c`
- `prefs_init` (function) `include/prefs.h:72` `void prefs_init(prefs_state *p);` -- Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- `prefs_free` (function) `include/prefs.h:75` `void prefs_free(prefs_state *p);` -- Safe defaults (a virgin session: everything private/off, zoom 100%, * remember_history on).
- `free` (function) `include/prefs.h:78` `* free(). */ prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len);`
- `prefs_bookmark_index` (function) `include/prefs.h:88` `int prefs_bookmark_index(const prefs_state *p, const char *url);` -- Parses text[0..len) over an out ALREADY initialised with prefs_init.
- `prefs_history_remove` (function) `include/prefs.h:102` `void prefs_history_remove(prefs_state *p, size_t i);` -- Records a visit: dedup (an existing entry moves to the front; a visit equal to the front is a no-op), FIFO eviction...
- `prefs_bookmarks_clear` (function) `include/prefs.h:105` `void prefs_bookmarks_clear(prefs_state *p);` -- Records a visit: dedup (an existing entry moves to the front; a visit equal to the front is a no-op), FIFO eviction...
- `prefs_suggest` (function) `include/prefs.h:113` `int prefs_suggest(const prefs_state *p, const prefs_entry *marks, size_t n_marks, const char *query, char *out...` -- Omnibox autocomplete: up to max_rows distinct URLs matching query (case- insensitive) written to out (rows of...

## include/pres_hints.h
Depends on: `include/css.h`
Imported by: `fuzz/fuzz_table_layout.c`, `src/page_view_internal.h`, `src/pres_hints.c`, `tests/test_pres_hints.c`
- `ph_parse_dimension` (function) `include/pres_hints.h:24` `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille);` -- #ifdef __cplusplus #error "Freedom is pure C11 by policy; C++ is not supported." #endif #include <stddef.h> #include...
- `ph_top_layer` (function) `include/pres_hints.h:35` `void ph_top_layer(css_style *cs, ph_top kind, int em, const css_style *backdrop);` -- em: the element's font-size in px. backdrop: its resolved ::backdrop, or NULL; the backdrop is * painted as one more...
- `ph_apply` (function) `include/pres_hints.h:37` `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs);`
- `ph_parse_nonneg` (function) `include/pres_hints.h:40` `int ph_parse_nonneg(const char *s, size_t len, int *out);` -- em: the element's font-size in px. backdrop: its resolved ::backdrop, or NULL; the backdrop is * painted as one more...
- `ph_parse_valign` (function) `include/pres_hints.h:44` `int ph_parse_valign(const char *s, size_t len);` -- The `valign` of a table element as a css_align_kw (start, center, end), CSS_AK_UNSET when absent * or unknown.
- `ph_table_cellpadding` (function) `include/pres_hints.h:47` `int ph_table_cellpadding(ph_attr_fn get, void *ctx);` -- The `valign` of a table element as a css_align_kw (start, center, end), CSS_AK_UNSET when absent * or unknown.
- `ph_cell_padding` (function) `include/pres_hints.h:51` `void ph_cell_padding(int cellpad, css_style *cs);` -- A table cell's padding: every side the cascade left unset takes cellpad px, or the UA * sheet's 1px when cellpad < 0.
- `ph_table_border` (function) `include/pres_hints.h:58` `int ph_table_border(ph_attr_fn get, void *ctx, int *color);` -- <table border>: the frame width it asks for (absent 0, no number 1), and *color, its * bordercolor or PH_FRAME_COLOR.
- `ph_frame` (function) `include/pres_hints.h:62` `void ph_frame(int width, int style, int color, css_style *cs);` -- Fills the border sides the author left alone (HTML Rendering 15.3.8): width px, style * CSS_BST_OUTSET for the table...
- `ph_row_box` (function) `include/pres_hints.h:65` `void ph_row_box(css_style *cs);` -- Fills the border sides the author left alone (HTML Rendering 15.3.8): width px, style * CSS_BST_OUTSET for the table...

## include/profile.h
Depends on: `include/local_store.h`, `include/prefs.h`
Imported by: `gui/bui_window.h`, `src/profile.c`, `tests/test_profile.c`
- `absent` (function) `include/profile.h:53` `* the keyfile when absent (0600, atomic write);`
- `closed` (function) `include/profile.h:54` `* wrong size fails closed (PROFILE_ERR_KEY, never overwritten). Derives the * AEAD key (Argon2id, per-device salt)...`
- `profile_close` (function) `include/profile.h:72` `void profile_close(profile_ctx *ctx);` -- Another sealed file of the profile, by a name of its own (no '/').

## include/render_doc.h
Depends on: `include/motion.h`, `include/page_view.h`, `include/render_policy.h`
Imported by: `fuzz/fuzz_dom_debug.c`, `fuzz/fuzz_view_wire.c`, `gui/bui_window.h`, `include/dom_debug.h`, `src/freedom.c`, `src/render_doc.c`, `tests/test_dom_debug.c`, `tests/test_render_doc.c`
- `list` (function) `include/render_doc.h:19` `* inert display list (page_view) and the presentation orchestrator (the GUI and * the --headless writer). It decides...`
- `RD_IMAGE` (function) `include/render_doc.h:60` `* RD_IMAGE (image src) and RD_INPUT (the owning form's action);`
- `form` (function) `include/render_doc.h:64` `* form (-1 = none);`
- `default` (function) `include/render_doc.h:165` `* default (layout is structure, not author styling, and leaks nothing to the * network) so the presentation layer...`
- `to` (function) `include/render_doc.h:270` `* belongs to (-1 = none);`
- `rdp_images_warning` (function) `include/render_doc.h:333` `* rdp_images_warning() is prepended so the user is always told. Each image * becomes an RD_IMAGE block whose...`
- `rd_free` (function) `include/render_doc.h:343` `void rd_free(rd_doc *d);` -- Builds the paint-ready document from an inert display list and the page's capabilities. view == NULL is treated as...
- `rd_count` (function) `include/render_doc.h:346` `size_t rd_count(const rd_doc *d);` -- images and caps.images is false, a single RD_NOTICE block carrying rdp_images_warning() is prepended so the user is...
- `rd_at` (function) `include/render_doc.h:347` `const rd_block *rd_at(const rd_doc *d, size_t i);`
- `rd_link_of` (function) `include/render_doc.h:352` `const char *rd_link_of(const rd_doc *d, dom_node_id node);` -- Box tree accessors (Step D). rd_box_count is the number of box definitions (0 when * caps.css is off); rd_box_at...
- `rd_link_blank` (function) `include/render_doc.h:354` `int rd_link_blank(const rd_doc *d, const char *href);` -- Box tree accessors (Step D). rd_box_count is the number of box definitions (0 when * caps.css is off); rd_box_at...
- `rd_image_url` (function) `include/render_doc.h:358` `const char *rd_image_url(const rd_doc *d, const char *url);` -- What a box image field asks for: itself, or the long data: URL it is a reference to (NULL when the * document has...
- `rd_canvas_find` (function) `include/render_doc.h:359` `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href);`
- `rd_box_count` (function) `include/render_doc.h:360` `size_t rd_box_count(const rd_doc *d);`
- `rd_box_at` (function) `include/render_doc.h:361` `const pv_box_def *rd_box_at(const rd_doc *d, size_t i);`
- `rd_motion` (function) `include/render_doc.h:363` `const cmo_table *rd_motion(const rd_doc *d);` -- What a box image field asks for: itself, or the long data: URL it is a reference to (NULL when the * document has...
- `rd_motion_show` (function) `include/render_doc.h:366` `void rd_motion_show(rd_doc *d, const mo_state *s);` -- Points each box of d at what s shows of it now (mo_get).
- `rd_cont_count` (function) `include/render_doc.h:370` `size_t rd_cont_count(const rd_doc *d);` -- Container table accessors. rd_cont_count is the number of containers; rd_cont_at * returns conts[i] (i == a run's...
- `rd_cont_at` (function) `include/render_doc.h:371` `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i);`
- `rd_kind_name` (function) `include/render_doc.h:375` `const char *rd_kind_name(rd_kind k);` -- Stable, short English name of a block kind for structured/agent output.
- `rd_block_tag` (function) `include/render_doc.h:383` `const char *rd_block_tag(const rd_block *b);` -- Canonical HTML tag name for a block, so the presentation layer can look up its user-agent box (box_style) without...
- `rd_block_heading_level` (function) `include/render_doc.h:390` `int rd_block_heading_level(const rd_block *b);` -- Effective heading level of a block, 0 when it is not heading content.
- `decision` (function) `include/render_doc.h:393` `* decision (e.g. "image (allowed)" / "image blocked: tracking pixel"). Never * NULL. */ const char...`
- `IMG_FAIL_OK` (function) `include/render_doc.h:399` `* IMG_FAIL_OK (not a failure) or the reason is unknown. */ const char *rd_image_fail_label(img_fail_reason reason);`
- `rd_input_label` (function) `include/render_doc.h:404` `const char *rd_input_label(int input_type);` -- Stable, short English name of a form control type (a pv_input_type value), e.g. * "text" / "password" / "submit".
- `rd_input_invisible` (function) `include/render_doc.h:409` `int rd_input_invisible(int input_type);` -- Nonzero iff a control of this type has no face of its own and is therefore never laid out or painted: a hidden...

## include/render_policy.h
Imported by: `fuzz/fuzz_dom_debug.c`, `gui/bui_window.h`, `include/render_doc.h`, `include/webcaps.h`, `src/freedom.c`, `src/render_policy.c`, `tests/test_dom_debug.c`, `tests/test_render_doc.c`, `tests/test_render_policy.c`
- `rdp_is_tracking_pixel` (function) `include/render_policy.h:53` `int rdp_is_tracking_pixel(int w, int h);` -- Tracking-pixel heuristic over an image's declared dimensions. w/h negative means "unknown".
- `size` (function) `include/render_policy.h:56` `* announced size (e.g. <img width height>);`
- `rdp_img_reason` (function) `include/render_policy.h:66` `const char *rdp_img_reason(rdp_img_decision d);` -- Stable, short, English reason string for structured/agent-friendly output. * Never NULL; an unknown enum value...
- `rdp_images_warning` (function) `include/render_policy.h:69` `const char *rdp_images_warning(void);` -- Stable, short, English reason string for structured/agent-friendly output. * Never NULL; an unknown enum value...

## include/renderer.h
Imported by: `src/renderer.c`, `tests/test_renderer.c`
- `rd_result_free` (function) `include/renderer.h:46` `void rd_result_free(rd_result *out);` -- Renders untrusted HTML out-of-process and returns an inert title + text. html == NULL or out == NULL => RD_ERR_NULL_ARG.

## include/req_meta.h
Imported by: `fuzz/fuzz_req_meta.c`, `include/resource_gate.h`, `include/secure_fetch.h`, `src/frame_host.c`, `src/prefetch.c`, `src/req_meta.c`, `src/tab_child_css.c`, `src/web_request.c`, `src/webext_store.c`, `src/webfont_load.c`, `tests/test_ext_host.c`, `tests/test_req_meta.c`, `tests/test_web_request.c`, `tests/test_webext.c`
- `rqm_accept` (function) `include/req_meta.h:22` `const char *rqm_accept(rqm_dest d);` -- Header values for a destination; never NULL except rqm_priority (NULL = header not sent).
- `rqm_dest_token` (function) `include/req_meta.h:23` `const char *rqm_dest_token(rqm_dest d);`
- `rqm_mode` (function) `include/req_meta.h:24` `const char *rqm_mode(rqm_dest d);`
- `rqm_priority` (function) `include/req_meta.h:25` `const char *rqm_priority(rqm_dest d);`
- `rqm_is_navigation` (function) `include/req_meta.h:26` `int rqm_is_navigation(rqm_dest d);`
- `rqm_site_token` (function) `include/req_meta.h:30` `const char *rqm_site_token(rqm_site s);`
- `rqm_origin_of` (function) `include/req_meta.h:34` `int rqm_origin_of(const char *url, char *out, size_t cap);` -- "scheme://host[:port]" of url, lower case, default port dropped; wss reads as https.
- `is` (function) `include/req_meta.h:37` `* origin where it is (a trusted page). */ int rqm_referer(const char *initiator, const char *target, int share, char...`
- `rqm_referer_policy` (function) `include/req_meta.h:51` `int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p, char *out, size_t cap);` -- rqm_referer under the initiator's policy (8.3), capped by the doctrine: across origins only when * share, never from...
- `rqm_origin` (function) `include/req_meta.h:62` `int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method, int share, char *out...` -- Origin header for a request: 1 = written ("null" when it must be sent but may not be told), * 0 = none is sent.
- `rqm_take_dest` (function) `include/req_meta.h:68` `const char *rqm_take_dest(const char *block, rqm_dest *d);` -- The worker's header block may start with one line ":token" naming the destination.
- `rqm_dest_line` (function) `include/req_meta.h:70` `const char *rqm_dest_line(rqm_dest d);` -- The worker's header block may start with one line ":token" naming the destination.

## include/request_policy.h
Imported by: `fuzz/fuzz_hls.c`, `fuzz/fuzz_request_headers.c`, `gui/bui_window.h`, `src/cookie.c`, `src/cookie_jar.c`, `src/dnr.c`, `src/freedom.c`, `src/hls.c`, `src/render_policy.c`, `src/req_meta.c`, `src/request_policy.c`, `src/secure_fetch.c`, `src/tab_internal.h`, `src/web_request.c`, `tests/test_request_flow.c`, `tests/test_request_policy.c`
- `rp_host_of` (function) `include/request_policy.h:30` `int rp_host_of(const char *url, char *out, size_t out_size);` -- Lowercased host of an absolute URL into out.
- `rp_site_of` (function) `include/request_policy.h:34` `int rp_site_of(const char *host, char *out, size_t out_size);` -- Registrable domain ("site") of a host into out (simplified public-suffix * rule).
- `rp_same_site` (function) `include/request_policy.h:37` `int rp_same_site(const char *top_level_url, const char *request_url);` -- Registrable domain ("site") of a host into out (simplified public-suffix * rule).
- `rp_sanitize_request_headers` (function) `include/request_policy.h:57` `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap);` -- Filters the page-supplied header block `raw` ("Name: value" lines separated by '\n') into `out` (same format...
- `rp_headers_drop` (function) `include/request_policy.h:60` `void rp_headers_drop(char *lines, const char *name);` -- Filters the page-supplied header block `raw` ("Name: value" lines separated by '\n') into `out` (same format...
- `rp_method_ok` (function) `include/request_policy.h:65` `int rp_method_ok(const char *m);` -- 1 when m is a method a page may ask for: an HTTP token of at most RP_METHOD_MAX bytes that is not * CONNECT, TRACE...
- `rp_redirect_to_get` (function) `include/request_policy.h:69` `int rp_redirect_to_get(long code, const char *method);` -- 1 when a redirect with status code answers method by GET without a body (Fetch 4.4 step 12): * 303 for anything but...
- `rp_headers_have` (function) `include/request_policy.h:73` `static inline int rp_headers_have(const char *lines, const char *name)` -- 1 when the sanitized block `lines` carries a header called `name` (case-insensitive).

## include/resource_gate.h
Depends on: `include/req_meta.h`
Imported by: `fuzz/fuzz_resource_gate.c`, `gui/bui_window.h`, `src/freedom.c`, `src/resource_gate.c`, `tests/test_resource_gate.c`
- `headers` (function) `include/resource_gate.h:13` `* ctype and headers ("Name: value" lines) may be NULL. */ int rsg_admits(rqm_dest dest, const char *initiator, const...`
- `rsg_coop_keeps` (function) `include/resource_gate.h:25` `int rsg_coop_keeps(rsg_coop_policy prev, const char *prev_origin, int fresh, rsg_coop_policy next, const char...` -- 1 when a window stays linked to its opener and its popups as its document changes from prev to next (origins as *...
- `rsg_coop_hop` (function) `include/resource_gate.h:31` `void rsg_coop_hop(rsg_coop_hops *h, const char *from, const char *headers);` -- 1 when a window stays linked to its opener and its popups as its document changes from prev to next (origins as *...
- `rsg_coop_keeps_via` (function) `include/resource_gate.h:34` `int rsg_coop_keeps_via(rsg_coop_policy prev, const char *prev_origin, int fresh, const rsg_coop_hops *h...` -- 1 when a window stays linked to its opener and its popups as its document changes from prev to next (origins as *...

## include/scroll_req.h
Imported by: `fuzz/fuzz_scroll_req.c`, `gui/bui_window.h`, `include/tab.h`, `src/js_location.c`, `src/scroll_req.c`, `src/tab_internal.h`, `tests/test_js_dom.c`, `tests/test_scroll_req.c`
- `srq_encode` (function) `include/scroll_req.h:59` `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N]);` -- Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom, n, nsub.
- `srq_decode` (function) `include/scroll_req.h:65` `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out);` -- Reads a record written by srq_encode, validating EVERY field: enums in range, |coords| <= SRQ_MAX_COORD, n <=...
- `srq_target` (function) `include/scroll_req.h:72` `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom, double *out);` -- The scroll offset r asks for, in [0, v->max_scroll]. el_top/el_bottom are the target's document box (SRQ_ELEMENT...
- `srq_smooth` (function) `include/scroll_req.h:77` `int srq_smooth(const srq_req *r, int root_smooth);` -- 1 when the scroll should animate: SRQ_SMOOTH, or SRQ_AUTO with the root's computed * scroll-behavior smooth...

## include/secure_fetch.h
Depends on: `include/anti_fp.h`, `include/req_meta.h`
Imported by: `gui/bui_window.h`, `include/cached_fetch.h`, `include/ws_hub.h`, `src/cookie_jar.c`, `src/freedom.c`, `src/secure_fetch.c`, `src/tab_internal.h`, `tests/itest_secure_fetch.c`, `tests/test_request_flow.c`, `tests/test_secure_fetch.c`
- `validators` (function) `include/secure_fetch.h:19` `* The security logic lives in pure validators (no I/O);`
- `rp_sanitize_request_headers` (function) `include/secure_fetch.h:129` `* rp_sanitize_request_headers ("Name: value\n" lines);`
- `sf_global_init` (function) `include/secure_fetch.h:282` `void sf_global_init(void);` -- Initialises process-global transport state (libcurl/OpenSSL) once, from the main thread, before any concurrent...
- `sf_cookie_sent_for` (function) `include/secure_fetch.h:289` `size_t sf_cookie_sent_for(const char *url, const char *top, char *out, size_t outsz);` -- Initialises process-global transport state (libcurl/OpenSSL) once, from the main thread, before any concurrent...
- `page` (function) `include/secure_fetch.h:293` `* a trusted page (the caller gates). Safe from any thread. */ char *sf_document_cookie(const char *url, const char...`
- `sf_cookie_store` (function) `include/secure_fetch.h:297` `int sf_cookie_store(const char *line);` -- document.cookie on the document at url (spec/cookie.md): set != NULL applies that assignment first.
- `sf_user_agent_or_default` (function) `include/secure_fetch.h:305` `const char *sf_user_agent_or_default(const char *ua);` -- Returns ua when it is a non-empty string, else SF_DEFAULT_USER_AGENT.
- `sf_accept_language_or_default` (function) `include/secure_fetch.h:309` `const char *sf_accept_language_or_default(const char *lang);` -- As sf_user_agent_or_default for Accept-Language.
- `sf_impersonate_kex_groups` (function) `include/secure_fetch.h:313` `const char *sf_impersonate_kex_groups(void);` -- The interim impersonation ClientHello strings (pure; single source of truth so the * shaping is unit-testable...
- `sf_impersonate_tls13_ciphers` (function) `include/secure_fetch.h:314` `const char *sf_impersonate_tls13_ciphers(void);`
- `skipped` (function) `include/secure_fetch.h:334` `* skipped (a classical key exchange is accepted);`
- `sf_is_redirect_code` (function) `include/secure_fetch.h:345` `int sf_is_redirect_code(long http_code);` -- Enforces the full connection policy in order: TLS version, then KE group, then certificate chain.
- `sf_document_url` (function) `include/secure_fetch.h:351` `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap);` -- The URL a fetched document belongs to: where it finally came from, with the requested fragment when that URL has none.
- `sf_header_value` (function) `include/secure_fetch.h:362` `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz);` -- Generic header-line reader for the cache validators: when header_line is `name:` (matched case-insensitively, name...
- `bits` (function) `include/secure_fetch.h:399` `* *flags receives CURLWS_* bits (text/binary/close/cont);`
- `sf_ws_fd` (function) `include/secure_fetch.h:406` `int sf_ws_fd(const sf_ws *ws);` -- Non-blocking: reads one frame chunk into buf. *got == 0 when nothing is pending. *flags receives CURLWS_* bits...
- `sf_ws_close` (function) `include/secure_fetch.h:409` `void sf_ws_close(sf_ws *ws);` -- Non-blocking: reads one frame chunk into buf. *got == 0 when nothing is pending. *flags receives CURLWS_* bits...
- `connection` (function) `include/secure_fetch.h:413` `* on each connection (Zero Trust). Each target is re-validated and a downgrade * to http:// is refused. Exceeding...`
- `sf_get` (function) `include/secure_fetch.h:422` `* sf_get (Zero Trust): an insecure POST is not representable. Does not follow * redirects (the caller inspects...`
- `sf_response_free` (function) `include/secure_fetch.h:433` `void sf_response_free(sf_response *resp);` -- Performs an HTTPS POST under the given policy, sending body (body_len bytes) with the given Content-Type.
- `exhausted` (function) `include/secure_fetch.h:444` `* is exhausted (*next untouched). `allowlisted` enables the sovereignty rung. */ int sf_fallback_policy(sf_status...`
- `left` (function) `include/secure_fetch.h:448` `* POST only if it never left (request_sent 0): resending one that the server may already have * acted on spends a...`
- `sf_rcache_put` (function) `include/secure_fetch.h:472` `int sf_rcache_put(const char *from, const char *to, time_t now);` -- Permanent-redirect memory: a 301/308 seen by sf_get_follow is remembered in RAM for a day, so the same URL is not...
- `sf_rcache_get` (function) `include/secure_fetch.h:473` `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap);`
- `sf_rcache_clear` (function) `include/secure_fetch.h:474` `void sf_rcache_clear(void);` -- Permanent-redirect memory: a 301/308 seen by sf_get_follow is remembered in RAM for a day, so the same URL is not...
- `sf_rcache_set_backing` (function) `include/secure_fetch.h:483` `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx);`

## include/sel_syntax.h
Imported by: `fuzz/fuzz_sel_syntax.c`, `src/js_dom.c`, `src/sel_syntax.c`, `tests/test_sel_syntax.c`
- `sx_valid` (function) `include/sel_syntax.h:14` `int sx_valid(const char *s, size_t n);` -- sel_syntax (sx_) -- is a selectors string well formed?

## include/select_menu.h
Imported by: `fuzz/fuzz_select_menu.c`, `gui/bui_window.h`, `src/pv_media.c`, `src/select_menu.c`, `tests/test_page_view.c`, `tests/test_select_menu.c`
- `sm_append` (function) `include/select_menu.h:36` `int sm_append(sm_buf *b, unsigned flags, const char *value, size_t vlen, const char *label, size_t llen);` -- Appends one record; control bytes become spaces.
- `sm_parse` (function) `include/select_menu.h:40` `size_t sm_parse(const char *opts, int visible, sm_opt *out, size_t cap);` -- The records of opts in order, up to cap in out (NULL to count).
- `sm_current` (function) `include/select_menu.h:44` `int sm_current(const char *opts, int choice, sm_opt *out);` -- The option a select shows and submits: number `choice` when it is one (what the user picked), else * the last...
- `sm_pickable` (function) `include/select_menu.h:47` `int sm_pickable(const sm_opt *o);` -- The option a select shows and submits: number `choice` when it is one (what the user picked), else * the last...
- `sm_step` (function) `include/select_menu.h:51` `int sm_step(const sm_opt *o, size_t n, int from, int dir, size_t steps);` -- The next pickable row from `from` in direction dir (+-1), n steps; stays at the last one it can * reach. from -1...
- `sm_type` (function) `include/select_menu.h:54` `int sm_type(const sm_opt *o, size_t n, int from, const char *prefix, size_t len);` -- The next pickable row from `from` in direction dir (+-1), n steps; stays at the last one it can * reach. from -1...
- `sm_place` (function) `include/select_menu.h:64` `int sm_place(double ax, double ay, double aw, double ah, double want_w, size_t n, double row_h, double vx, double...` -- Places a list of n rows for the control at (ax, ay, aw, ah), want_w wide, inside the area * (vx, vy, vw, vh).
- `sm_scroll` (function) `include/select_menu.h:68` `size_t sm_scroll(const sm_box *b, size_t n, size_t first, int row);` -- Places a list of n rows for the control at (ax, ay, aw, ah), want_w wide, inside the area * (vx, vy, vw, vh).
- `sm_row_at` (function) `include/select_menu.h:71` `int sm_row_at(const sm_box *b, size_t n, size_t first, double px, double py);` -- Places a list of n rows for the control at (ax, ay, aw, ah), want_w wide, inside the area * (vx, vy, vw, vh).

## include/settings_page.h
Imported by: `fuzz/fuzz_settings_page.c`, `gui/bui_window.h`, `include/bookmark_page.h`, `src/settings_page.c`, `tests/test_settings_page.c`
- `stp_store_url` (function) `include/settings_page.h:101` `const char *stp_store_url(int store);`
- `stp_build` (function) `include/settings_page.h:184` `void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout *out);` -- int                engine;       /* the one in use; out of range selects none const char        *engine_note;  /*...
- `stp_hit` (function) `include/settings_page.h:188` `const stp_item *stp_hit(const stp_layout *l, double x, double y);` -- } stp_state; typedef struct stp_layout { stp_item it[STP_MAX_ITEMS]; int      n; double   side_w;                 /*...
- `stp_step` (function) `include/settings_page.h:192` `int stp_step(const stp_layout *l, int from, int dir);` -- Keyboard focus: the next interactive item after index from in direction dir, wrapping. * from = -1 starts at the...
- `stp_find` (function) `include/settings_page.h:195` `int stp_find(const stp_layout *l, int act, int arg);` -- Keyboard focus: the next interactive item after index from in direction dir, wrapping. * from = -1 starts at the...
- `stp_wrap` (function) `include/settings_page.h:199` `size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len);` -- First line of s at width w: returns where the next line starts, *len is what this line * shows.
- `stp_line_h` (function) `include/settings_page.h:202` `double stp_line_h(stp_font f);` -- First line of s at width w: returns where the next line starts, *len is what this line * shows.
- `stp_cat_name` (function) `include/settings_page.h:208` `const char *stp_cat_name(stp_cat c);` -- First line of s at width w: returns where the next line starts, *len is what this line * shows.
- `stp_cat_title` (function) `include/settings_page.h:209` `const char *stp_cat_title(stp_cat c);`
- `stp_list_file` (function) `include/settings_page.h:212` `const char *stp_list_file(stp_list l);` -- shows.

## include/sha2.h
Imported by: `src/js_env.c`, `src/sha2.c`, `src/sri.c`, `tests/test_sha2.c`, `tests/test_tab_sri.c`
- `sha_digest_len` (function) `include/sha2.h:21` `size_t sha_digest_len(sha_alg alg);` -- sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- `sha_alg_from_name` (function) `include/sha2.h:24` `int sha_alg_from_name(const char *name, sha_alg *out);` -- sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and allocation-free.
- `sha_digest` (function) `include/sha2.h:28` `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out);` -- Hashes data[0..len) into out (>= sha_digest_len(alg) bytes).

## include/sheet_cache.h
Depends on: `include/css.h`
Imported by: `fuzz/fuzz_page_view.c`, `src/page_view_internal.h`, `src/sheet_cache.c`, `src/tab_internal.h`, `tests/test_page_view.c`, `tests/test_sheet_cache.c`
- `shc_new` (function) `include/sheet_cache.h:54` `shc_cache *shc_new(size_t max_text_bytes);` -- max_text_bytes: texts longer than this are parsed but never retained; 0 selects * FC_SHC_MAX_TEXT_BYTES.
- `shc_set_clock` (function) `include/sheet_cache.h:57` `void shc_set_clock(shc_cache *c, uint64_t (*now_us)(void));` -- max_text_bytes: texts longer than this are parsed but never retained; 0 selects * FC_SHC_MAX_TEXT_BYTES.
- `shc_free` (function) `include/sheet_cache.h:60` `void shc_free(shc_cache *c);` -- max_text_bytes: texts longer than this are parsed but never retained; 0 selects * FC_SHC_MAX_TEXT_BYTES.
- `shc_acquire` (function) `include/sheet_cache.h:65` `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key);` -- The parsed sheet for *key: the retained one when every input matches, a fresh parse otherwise. cache == NULL parses...
- `shc_css` (function) `include/sheet_cache.h:69` `const css_sheet *shc_css(const shc_sheet *s);` -- The read-only sheet behind a handle; NULL when the parse itself failed (the css * module treats a NULL sheet as...
- `shc_release` (function) `include/sheet_cache.h:72` `void shc_release(shc_sheet *s);` -- The read-only sheet behind a handle; NULL when the parse itself failed (the css * module treats a NULL sheet as...
- `shc_current` (function) `include/sheet_cache.h:75` `const css_sheet *shc_current(const shc_cache *c);` -- The read-only sheet behind a handle; NULL when the parse itself failed (the css * module treats a NULL sheet as...
- `shc_current_text` (function) `include/sheet_cache.h:78` `const char *shc_current_text(const shc_cache *c, size_t *len);` -- The read-only sheet behind a handle; NULL when the parse itself failed (the css * module treats a NULL sheet as...
- `shc_stats_get` (function) `include/sheet_cache.h:81` `void shc_stats_get(const shc_cache *c, shc_stats *out);` -- The read-only sheet behind a handle; NULL when the parse itself failed (the css * module treats a NULL sheet as...

## include/shm_slots.h
Imported by: `gui/bui_window.h`, `tests/test_shm_slots.c`
- `ss_init` (function) `include/shm_slots.h:24` `static inline void ss_init(ss_state *s)`
- `ss_committed` (function) `include/shm_slots.h:41` `static inline void ss_committed(ss_state *s, int i)` -- Chooses the slot to paint into: the current one if free, else the other free one.
- `ss_released` (function) `include/shm_slots.h:49` `static inline int ss_released(ss_state *s, int i)` -- if (!s->busy[i]) { s->back = i; return i; } } return -1; } /* The painted slot was attached and committed. static...

## include/smooth_scroll.h
Imported by: `fuzz/fuzz_smooth_scroll.c`, `gui/bui_window.h`, `src/smooth_scroll.c`, `tests/test_smooth_scroll.c`
- `sms_init` (function) `include/smooth_scroll.h:27` `void sms_init(sms_state *s, double pos);`
- `sms_jump` (function) `include/smooth_scroll.h:28` `void sms_jump(sms_state *s, double pos);`
- `sms_retarget` (function) `include/smooth_scroll.h:29` `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms);`
- `sms_sample` (function) `include/smooth_scroll.h:30` `double sms_sample(sms_state *s, double now_ms);`
- `sms_goal` (function) `include/smooth_scroll.h:31` `double sms_goal(const sms_state *s);`
- `sms_active` (function) `include/smooth_scroll.h:32` `int sms_active(const sms_state *s);`

## include/sri.h
Imported by: `fuzz/fuzz_sri.c`, `src/csp_match.c`, `src/js_fetch.c`, `src/sri.c`, `src/tab_child.c`, `tests/test_sri.c`
- `sri_hash_ok` (function) `include/sri.h:19` `int sri_hash_ok(const char *tok, size_t n, const void *data, size_t len);` -- sri -- Subresource Integrity (spec/sri.md): whether bytes are the ones an integrity attribute names.
- `sri_ok` (function) `include/sri.h:22` `int sri_ok(const char *integrity, const void *data, size_t len);` -- sri -- Subresource Integrity (spec/sri.md): whether bytes are the ones an integrity attribute names.

## include/style_set.h
Imported by: `fuzz/fuzz_style_set.c`, `src/page_view.c`, `src/style_set.c`, `tests/test_style_set.c`
- `sts_keep_mask` (function) `include/style_set.h:13` `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep);` -- Which of the n <style> texts reach the cascade (spec/style_set.md). keep[i] = 0 when a LATER text is byte-identical...

## include/subreq_batch.h
Imported by: `src/subreq_batch.c`, `src/tab_internal.h`, `tests/test_subreq_batch.c`
- `sqb_new` (function) `include/subreq_batch.h:40` `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx);`
- `sqb_new_owned` (function) `include/subreq_batch.h:43` `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *));` -- sqb_new whose ctx the batch OWNS: free_ctx(ctx) runs once the batch is freed AND every * abandoned request has...
- `sqb_abandon` (function) `include/subreq_batch.h:46` `void sqb_abandon(sqb *b);` -- Frees every finished job and ABANDONS every running one: its thread is detached, its result * is discarded when it...
- `sqb_submit` (function) `include/subreq_batch.h:50` `int sqb_submit(sqb *b, int refused, const sqb_req *req);` -- Queues one request. refused != 0 queues a ready-made failure (no thread, no fetch) so the result count always equals...
- `sqb_count` (function) `include/subreq_batch.h:51` `size_t sqb_count(const sqb *b);`
- `sqb_wait_all` (function) `include/subreq_batch.h:53` `void sqb_wait_all(sqb *b);` -- Queues one request. refused != 0 queues a ready-made failure (no thread, no fetch) so the result count always equals...
- `sqb_result` (function) `include/subreq_batch.h:55` `const sqb_res *sqb_result(const sqb *b, size_t i);` -- Queues one request. refused != 0 queues a ready-made failure (no thread, no fetch) so the result count always equals...
- `sqb_wait_ready` (function) `include/subreq_batch.h:59` `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap);` -- Waits until every request finished or `wait_ms` elapsed (0 = do not wait), then writes the indices of EVERY finished...
- `sqb_remove` (function) `include/subreq_batch.h:62` `void sqb_remove(sqb *b, const size_t *idx, size_t k);` -- Joins and frees the jobs at the k ascending indices (unfinished or out-of-range ones are * skipped); the others keep...
- `sqb_reset` (function) `include/subreq_batch.h:64` `void sqb_reset(sqb *b);` -- Joins and frees the jobs at the k ascending indices (unfinished or out-of-range ones are * skipped); the others keep...
- `sqb_free` (function) `include/subreq_batch.h:67` `void sqb_free(sqb *b);` -- Abandons what is still running (sqb_abandon) and releases the batch; the memory goes when the * last abandoned...

## include/svg_paint.h
Depends on: `include/svg_render.h`
Imported by: `gui/bui_window.h`, `src/svg_paint.c`, `src/svg_raster.c`
- `svp_draw` (function) `include/svg_paint.h:31` `void svp_draw(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb);` -- Paints `img` into the rect [x, y, w, h] of `cr`, scaled uniformly and centred ("xMidYMid meet"). current_rgb is the...
- `way` (function) `include/svg_paint.h:35` `* worker rasterizes SVG images this way (spec/svg_raster.md section 3): drawing text * would open fontconfig, i.e....`
- `svp_draw_images` (function) `include/svg_paint.h:45` `void svp_draw_images(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb, int...` -- svp_draw_ex that also paints embedded images, through image.

## include/svg_raster.h
Depends on: `include/image_decode.h`
Imported by: `fuzz/fuzz_image_decode.c`, `src/js_canvas.c`, `src/svg_raster.c`, `src/tab_internal.h`, `tests/test_svg_raster.c`
- `sr_sniff` (function) `include/svg_raster.h:30` `int sr_sniff(const uint8_t *bytes, size_t len);` -- 1 when the first element of the document (after BOM, whitespace, the XML * declaration, comments and a doctype) is...

## include/svg_render.h
Imported by: `fuzz/fuzz_svg_render.c`, `gui/bui_window.h`, `include/svg_paint.h`, `src/page_view_internal.h`, `src/svg_raster.c`, `src/svg_render.c`, `tests/test_page_view.c`, `tests/test_svg_render.c`
- `against` (function) `include/svg_render.h:171` `* that box IS the viewport a percentage or a <symbol> measures against (SVG 2 8.9), and only the * layout knows it....`
- `asks` (function) `include/svg_render.h:177` `* preserveAspectRatio asks (SVG 2 8.6): meet = all of the viewBox shows, slice = it covers the box, * none = each...`

## include/tab.h
Depends on: `include/freebug.h`, `include/input_queue.h`, `include/js_geom.h`, `include/mse_wire.h`, `include/page_view.h`, `include/scroll_req.h`, `include/web_storage.h`
Imported by: `gui/bui_window.h`, `include/frame_host.h`, `include/image_loader.h`, `include/page_load.h`, `src/ext_host.c`, `src/freedom.c`, `src/tab_internal.h`, `tests/test_ext_host.c`, `tests/test_frame_host.c`, `tests/test_fullscreen.c`, `tests/test_js_adopt.c`, `tests/test_js_blob.c`, `tests/test_js_members.c`, `tests/test_js_navigation.c`, `tests/test_js_wasm.c`, `tests/test_js_web.c`, `tests/test_page_load.c`, `tests/test_tab.c`, `tests/test_tab_csp.c`, `tests/test_tab_sri.c`, `tests/test_webext.c`
- `tab_worker_dispatch` (function) `include/tab.h:210` `* Call tab_worker_dispatch(argc, argv) as the FIRST thing in main(): if argv is the * internal "--tab-worker <rfd>...`
- `tab_open` (function) `include/tab.h:214` `* and reaches tab_open (the app and the test harness) must call this first. */ void tab_worker_dispatch(int argc...`
- `tab_parse_worker_args` (function) `include/tab.h:221` `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd);` -- Pure validator of the worker handoff arguments (the security-relevant surface of the exec): returns nonzero and...
- `tab_prewarm` (function) `include/tab.h:230` `void tab_prewarm(void);` -- Starts one idle, confined worker in advance so the next tab_open does not wait for fork + exec + sandbox setup...
- `tab_prewarmed` (function) `include/tab.h:233` `int tab_prewarmed(void);` -- Starts one idle, confined worker in advance so the next tab_open does not wait for fork + exec + sandbox setup...
- `tab_prewarmed_pid` (function) `include/tab.h:236` `int tab_prewarmed_pid(void);` -- Starts one idle, confined worker in advance so the next tab_open does not wait for fork + exec + sandbox setup...
- `tab_shutdown_spare` (function) `include/tab.h:239` `void tab_shutdown_spare(void);` -- Starts one idle, confined worker in advance so the next tab_open does not wait for fork + exec + sandbox setup...
- `out_status` (function) `include/tab.h:247` `* On success return 0 and set *out_status (HTTP status), *out_body / *out_body_len * (malloc'd response bytes, tab...`
- `tab_set_text` (function) `include/tab.h:262` `void tab_set_text(tab *t, tab_text_fn fn);`
- `tab_set_layout` (function) `include/tab.h:268` `void tab_set_layout(tab *t, tab_layout_fn fn, void *ctx);`
- `tab_set_media_decoder` (function) `include/tab.h:278` `void tab_set_media_decoder(tab *t, tab_media_fn fn, tab_pcm_fn pcm);`
- `tab_set_mse` (function) `include/tab.h:285` `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *));`
- `tab_set_webgl` (function) `include/tab.h:291` `int tab_set_webgl(tab *t, int on, const char *exe);` -- WebGL for trusted loads (spec/webgl.md): on = 1 serves the worker's command streams through this tab's own isolated...
- `them` (function) `include/tab.h:294` `* the document admits them (csp_headers_inline_attr_ok). Off by default: they are removed. */ void...`
- `tab_set_csp` (function) `include/tab.h:299` `int tab_set_csp(tab *t, const char *list);` -- The policies the document came with (cspm_from_headers), copied; NULL = none.
- `video` (function) `include/tab.h:302` `* each one a second time to look for a video (a one-time frame URL would be spent twice). */ void...`
- `tab_set_fetcher` (function) `include/tab.h:307` `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx);` -- Installs the subresource fetcher used for XHR/fetch (NULL clears it: requests are then * refused). fn/ctx must...
- `tab_inflight_request_headers` (function) `include/tab.h:312` `const char *tab_inflight_request_headers(void);` -- Inside a tab_fetch_fn call: the request headers the page attached to this XHR/fetch, already filtered by...
- `tab_report_final_url` (function) `include/tab.h:317` `void tab_report_final_url(const char *url);` -- Where the body a tab_fetch_fn just delivered finally came from (redirects followed).
- `tab_take_final_url` (function) `include/tab.h:318` `char *tab_take_final_url(void);`
- `tab_report_response_headers` (function) `include/tab.h:323` `void tab_report_response_headers(const char *lines);` -- Inside a tab_fetch_fn call: reports the response header lines ("name: value\n", no Set-Cookie) the page's XHR/fetch...
- `tab_watch_response_headers` (function) `include/tab.h:326` `void tab_watch_response_headers(void);` -- For a caller that runs a tab_fetch_fn itself: watch before the call, take after it (owned; NULL when * the fetcher...
- `tab_take_response_headers` (function) `include/tab.h:327` `char *tab_take_response_headers(void);`
- `bytes` (function) `include/tab.h:331` `* so the parent can retain the bytes (spec/webfont.md b3b feeds them to the * @font-face loader as extern sheets)....`
- `tab_set_css_sink` (function) `include/tab.h:340` `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx);`
- `free_ctx` (function) `include/tab.h:347` `* free_ctx(ctx) (may be NULL) runs once the tab is closed AND its last abandoned request ended, * so the fetcher may...`
- `tab_set_net_allowed` (function) `include/tab.h:355` `void tab_set_net_allowed(tab *t, int allowed);` -- Grants/revokes page-JS network access (XMLHttpRequest/fetch) for the NEXT load.
- `none` (function) `include/tab.h:359` `* worker sent carries none (tab_page.unchanged) -- on a live page that is almost every tick. * The caller must then...`
- `tab_page_keep_view` (function) `include/tab.h:366` `void tab_page_keep_view(tab_page *prev, tab_page *next);` -- For a caller that replaces its page with each tick's: when `next` is unchanged, moves the * title, text and view of...
- `tab_set_op_net_budget_ms` (function) `include/tab.h:370` `void tab_set_op_net_budget_ms(tab *t, int ms);` -- Per-operation network time budget in ms for requests the worker issues AFTER the load * (default...
- `tab_async_fd` (function) `include/tab.h:375` `* the completion is signalled on tab_async_fd (readable). The pipe to the worker is a single * channel, so EVERY...`
- `tab_async_busy` (function) `include/tab.h:381` `int tab_async_busy(const tab *t);`
- `tab_async_done` (function) `include/tab.h:382` `int tab_async_done(const tab *t);` -- -- Asynchronous jobs (spec/tab.md "ticks asíncronos")
- `network` (function) `include/tab.h:396` `* only for a load granted network (allow.conf AND js.conf). Called from the thread running the * operation. NULL...`
- `tab_set_cookie_jar` (function) `include/tab.h:400` `void tab_set_cookie_jar(tab *t, tab_cookie_fn fn, const char *top);`
- `origin` (function) `include/tab.h:403` `* the page origin (and the tab) (web_storage snapshot, copied). Used only when the load is trusted * (net granted);`
- `tab_set_storage` (function) `include/tab.h:405` `void tab_set_storage(tab *t, wst_area area, const char *blob, size_t len);` -- Seeds localStorage or sessionStorage for the next load from the parent's in-memory store for the page origin (and...
- `exclusively` (function) `include/tab.h:411` `* exclusively (tab_subreq_permitted). Default 0: zero fetches, Privacy by Default. */ void tab_set_css_allowed(tab...`
- `tab_set_viewport_w` (function) `include/tab.h:418` `void tab_set_viewport_w(tab *t, int px);` -- Sets the render viewport width (px) used to evaluate @media width queries on the NEXT load, so a responsive page...
- `tab_set_viewport` (function) `include/tab.h:422` `void tab_set_viewport(tab *t, int w, int h);` -- As tab_set_viewport_w, with the window's real height too (vh, root percentages, height queries, * innerHeight while...
- `load` (function) `include/tab.h:430` `* trusted load (net granted). */ void tab_set_frame_id(tab *t, int id);`
- `tab_set_frame_names` (function) `include/tab.h:437` `void tab_set_frame_names(tab *t, const char *names);` -- The named windows an iframe document can reach (spec/frame_broker.md section 11): "<serial> <name>" of the frame...
- `tab_set_has_opener` (function) `include/tab.h:441` `void tab_set_has_opener(tab *t, int on);` -- on != 0: the NEXT loads of this worker are a script-opened window with a live opener, so a * trusted page gets...
- `tab_set_identity` (function) `include/tab.h:446` `void tab_set_identity(tab *t, const char *serialized);` -- The user's identity override (idn_serialize text, spec/identity.md) for the NEXT loads: the worker applies it to...
- `tab_grant_file` (function) `include/tab.h:453` `size_t tab_grant_file(tab *t, const char *path, char *out, size_t cap);` -- Lets the CURRENT document of the tab read one file the user picked (spec/js_blob.md): writes its line * for...
- `tab_set_extensions` (function) `include/tab.h:454` `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len);`
- `tab_last_subreq_stats` (function) `include/tab.h:460` `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us);` -- Subresources the parent served for the LAST load (the worker's TAG_SUBREQ: XHR, fetch, external scripts, ES...
- `tab_last_phases` (function) `include/tab.h:465` `void tab_last_phases(const tab *t, uint64_t us[TAB_PH_N]);`
- `tab_subreq_permitted` (function) `include/tab.h:470` `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);` -- Pure parent-side subresource gate (Zero Trust: decided from the PARENT's grants for this load, never the worker's...
- `view` (function) `include/tab.h:478` `* <noscript> handling in the built view (off => fallback shown, on => suppressed) * and is where allowlisted...`
- `string` (function) `include/tab.h:517` `* event_type is a JS event type string (e.g. "mouseover", "mouseout", "mousemove", * "mouseenter", "mouseleave"...`
- `granted` (function) `include/tab.h:559` `* granted (allow.conf AND js.conf);`
- `returned` (function) `include/tab.h:560` `* returned (the page keeps its zeros). The worker re-checks the same condition. * g must be finished (jg_finish). */...`
- `popstate` (function) `include/tab.h:566` `* popstate (+ hashchange) and re-derives the view like a click. */ tab_status tab_popstate(tab *t, int index...`
- `preorder` (function) `include/tab.h:571` `* preorder (out->nsub handles) followed by the elements after it, at most * ANC_MAX_HANDLES -- live DOM handles, the...`
- `one` (function) `include/tab.h:588` `* history entry with push_url instead of adding one (location.replace('#x'), a fragment * set while the document...`
- `tab_anchor_free` (function) `include/tab.h:593` `void tab_anchor_free(tab_anchor *a);`
- `decode` (function) `include/tab.h:611` `* could not decode (caller shows the placeholder), which is not a transport error. * TAB_ERR_* is reserved for...`
- `tab_alive` (function) `include/tab.h:624` `int tab_alive(const tab *t);` -- Same contract as tab_decode_image, for an inline data: URI image (RFC 2397 base64 variant): data_url slices the...
- `tab_child_pid` (function) `include/tab.h:627` `pid_t tab_child_pid(const tab *t);` -- Same contract as tab_decode_image, for an inline data: URI image (RFC 2397 base64 variant): data_url slices the...
- `tab_set_cancel` (function) `include/tab.h:631` `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx);` -- While a load waits for the worker, cancelled(ctx) is polled (~10 Hz, on the loading thread): * nonzero kills the...
- `tab_set_preview` (function) `include/tab.h:636` `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx);`
- `tab_dispose` (function) `include/tab.h:640` `void tab_dispose(tab *t);` -- tab_close without waiting: the worker is killed now, and whatever a background job still holds * is joined and freed...
- `tab_close` (function) `include/tab.h:644` `void tab_close(tab *t);` -- tab_close without waiting: the worker is killed now, and whatever a background job still holds * is joined and freed...
- `tab_page_free` (function) `include/tab.h:647` `void tab_page_free(tab_page *p);` -- tab_close without waiting: the worker is killed now, and whatever a background job still holds * is joined and freed...
- `tab_page_drop_opens` (function) `include/tab.h:649` `void tab_page_drop_opens(tab_page *p);` -- tab_close without waiting: the worker is killed now, and whatever a background job still holds * is joined and freed...
- `tab_eval_result_free` (function) `include/tab.h:650` `void tab_eval_result_free(tab_eval_result *r);`
- `tab_set_debugger` (function) `include/tab.h:658` `void tab_set_debugger(tab *t, tab_pause_fn pause, tab_poke_fn poke, void *ctx);`
- `tab_debug_must_go` (function) `include/tab.h:659` `int tab_debug_must_go(tab *t);`
- `tab_image_free` (function) `include/tab.h:662` `void tab_image_free(tab_image *img);`

## include/table_layout.h
Imported by: `fuzz/fuzz_table_layout.c`, `gui/bui_window.h`, `src/table_layout.c`, `tests/test_table_layout.c`
- `px` (function) `include/table_layout.h:41` `* px (< 0 = auto: the table is as wide as its content, capped at avail). gap is the space * between adjacent...`
- `percentage` (function) `include/table_layout.h:52` `* percentage (a spanning cell shares it evenly);`
- `tl_columns_fixed` (function) `include/table_layout.h:56` `double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap, double table_w, double *out);` -- `table-layout: fixed` (CSS 2.1 17.5.2.1) for a table of declared width table_w: only the cells passed -- the ones of...
- `tl_intrinsic` (function) `include/table_layout.h:62` `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap, double *min_total, double *max_total);` -- The table's min-content and max-content widths (columns plus gaps): what it contributes when it is itself a cell of...
- `height` (function) `include/table_layout.h:68` `* in proportion to their height (evenly when they are all empty) and the gaps stay. fixed[k] says * that cell k...`
- `tl_fill_rows` (function) `include/table_layout.h:72` `double tl_fill_rows(const double *y, const double *h, const unsigned char *fixed, size_t n, double gap, double...` -- Stretches a laid-out table of height used_h to fill_h (CSS 2.1 17.5.3): cell k covers [y[k], y[k] + h[k]] from the...

## include/text_case.h
Imported by: `fuzz/fuzz_text_case.c`, `gui/bui_window.h`, `src/text_case.c`, `tests/test_text_case.c`
- `cp` (function) `include/text_case.h:19` `* cp (identity otherwise), so a transformed text keeps its length. */ uint32_t tc_upper(uint32_t cp);`
- `tc_lower` (function) `include/text_case.h:21` `uint32_t tc_lower(uint32_t cp);`
- `tc_is_lower` (function) `include/text_case.h:24` `int tc_is_lower(uint32_t cp);` -- Simple 1:1 case mapping for ASCII, Latin-1, Latin Extended-A, basic Greek and basic Cyrillic.
- `tc_transform` (function) `include/text_case.h:29` `size_t tc_transform(const char *s, size_t n, int transform, int word_start, char *out, size_t cap);` -- Copies s[0,n) to out applying transform (CSS_TT_UPPERCASE / _LOWERCASE / _CAPITALIZE; any other value copies...
- `tc_smallcaps_runs` (function) `include/text_case.h:41` `size_t tc_smallcaps_runs(const char *s, size_t n, int all, tc_run *out, size_t cap);` -- Splits s[0,n) into consecutive maximal runs of lowercase letters vs the rest, covering the whole text in order; with...

## include/text_codec.h
Imported by: `fuzz/fuzz_text_codec.c`, `src/js_text.c`, `src/text_codec.c`, `tests/test_text_codec.c`
- `tcd_name` (function) `include/text_codec.h:29` `const char *tcd_name(tcd_encoding e);` -- typedef enum tcd_encoding { TCD_NONE = 0, TCD_UTF8, TCD_UTF16LE, TCD_UTF16BE, TCD_WINDOWS_1252 } tcd_encoding...
- `tcd_scrub` (function) `include/text_codec.h:36` `void tcd_scrub(char *utf8, size_t n);` -- Decodes n more bytes to well-formed UTF-8 (NUL-terminated, the caller frees). stream = 0 ends the * text: a cut...

## include/text_select.h
Imported by: `fuzz/fuzz_text_select.c`, `gui/bui_textsel.c`, `src/text_select.c`, `tests/test_text_select.c`
- `txs_cmp` (function) `include/text_select.h:39` `int txs_cmp(txs_pos a, txs_pos b);`
- `txs_order` (function) `include/text_select.h:42` `int txs_order(const txs_sel *sel, txs_pos *s, txs_pos *e);` -- One painted fragment: its rectangle, the horizontal extent of the line that holds it and the * bytes of the document...
- `txs_nearest` (function) `include/text_select.h:45` `size_t txs_nearest(const txs_piece *p, size_t n, double x, double y);` -- bytes of the document it draws. typedef struct txs_piece { double x, y, w, h; double cx0, cx1; int    layer...
- `txs_word` (function) `include/text_select.h:48` `int txs_word(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e);` -- double cx0, cx1; int    layer;           /* what paints later has the higher one size_t block, off, len; }...
- `txs_para` (function) `include/text_select.h:49` `int txs_para(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e);`
- `txs_all` (function) `include/text_select.h:50` `int txs_all(const txs_block *b, size_t n, txs_pos *s, txs_pos *e);`
- `txs_text` (function) `include/text_select.h:53` `size_t txs_text(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *out, size_t cap);` -- int txs_cmp(txs_pos a, txs_pos b); /* The ends in document order.
- `txs_rebase` (function) `include/text_select.h:57` `int txs_rebase(const txs_block *b, size_t n, const char *want, size_t wlen, long node, txs_pos *s, txs_pos *e);` -- Moves [*s, *e) to where the same text (want, wlen) is in these blocks; node is the element the * selection started in.


Next: [API_p14.md](API_p14.md)
