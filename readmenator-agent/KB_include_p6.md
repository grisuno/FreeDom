# Subsystem: include (page 6 of 7)
Previous: [KB_include_p5.md](KB_include_p5.md)

## include/shm_slots.h
- Doc: ss_committed: Chooses the slot to paint into: the current one if free, else the other free one.
- Layer: utility
- Language: h
- Symbols:
  - `ss_state` (struct, line 19)
  - `busy` (type_alias, line 18) `typedef struct ss_state { int busy[SS_COUNT];`
  - `ss_init` (function, line 24) `static inline void ss_init(ss_state *s)`
  - `ss_committed` (function, line 41) `static inline void ss_committed(ss_state *s, int i)`
  - `ss_released` (function, line 49) `static inline int ss_released(ss_state *s, int i)`
  - `FREEDOM_SHM_SLOTS_H` (macro, line 2) `#define FREEDOM_SHM_SLOTS_H`
  - `SS_COUNT` (macro, line 17) `#define SS_COUNT`
- Imported by: `gui/browser_ui.c`, `tests/test_shm_slots.c`

## include/smooth_scroll.h
- Doc: from: smooth_scroll (sms_) -- pure arithmetic of the page's animated scroll: a cubic ease-out...
- Layer: utility
- Language: h
- Symbols:
  - `sms_state` (struct, line 18)
  - `from` (type_alias, line 17) `typedef struct sms_state { double from;`
  - `sms_init` (function, line 27) `void sms_init(sms_state *s, double pos);`
  - `sms_jump` (function, line 28) `void sms_jump(sms_state *s, double pos);`
  - `sms_retarget` (function, line 29) `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms);`
  - `sms_sample` (function, line 30) `double sms_sample(sms_state *s, double now_ms);`
  - `sms_goal` (function, line 31) `double sms_goal(const sms_state *s);`
  - `sms_active` (function, line 32) `int sms_active(const sms_state *s);`
  - `FREEDOM_SMOOTH_SCROLL_H` (macro, line 2) `#define FREEDOM_SMOOTH_SCROLL_H`
- Imported by: `fuzz/fuzz_smooth_scroll.c`, `gui/browser_ui.c`, `src/smooth_scroll.c`, `tests/test_smooth_scroll.c`

## include/subreq_batch.h
- Doc: sqb_res: #ifndef SUBREQ_BATCH_H #define SUBREQ_BATCH_H #include <stddef.h> #define SQB_MAX_JOBS...
- Layer: utility
- Language: h
- Symbols:
  - `sqb_req` (struct, line 16)
  - `sqb_res` (struct, line 23)
  - `ok` (type_alias, line 23) `typedef struct sqb_res { int ok;`
  - `sqb` (type_alias, line 34) `typedef struct sqb sqb;`
  - `sqb_new` (function, line 37) `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx);`
  - `sqb_new_owned` (function, line 40) `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *));`
  - `sqb_abandon` (function, line 43) `void sqb_abandon(sqb *b);`
  - `sqb_submit` (function, line 47) `int sqb_submit(sqb *b, int refused, const sqb_req *req);`
  - `sqb_count` (function, line 48) `size_t sqb_count(const sqb *b);`
  - `sqb_wait_all` (function, line 50) `void sqb_wait_all(sqb *b);`
  - `sqb_result` (function, line 52) `const sqb_res *sqb_result(const sqb *b, size_t i);`
  - `sqb_wait_ready` (function, line 56) `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap);`
  - `sqb_remove` (function, line 59) `void sqb_remove(sqb *b, const size_t *idx, size_t k);`
  - `sqb_reset` (function, line 61) `void sqb_reset(sqb *b);`
  - `sqb_free` (function, line 64) `void sqb_free(sqb *b);`
  - `SUBREQ_BATCH_H` (macro, line 10) `#define SUBREQ_BATCH_H`
  - `SQB_MAX_JOBS` (macro, line 14) `#define SQB_MAX_JOBS`
- Imported by: `src/subreq_batch.c`, `src/tab.c`, `tests/test_subreq_batch.c`

## include/svg_paint.h
- Doc: svp_draw: Paints `img` into the rect [x, y, w, h] of `cr`, scaled uniformly and centred...
- Layer: utility
- Language: h
- Symbols:
  - `svp_draw` (function, line 31) `void svp_draw(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb);`
  - `way` (function, line 35) `* worker rasterizes SVG images this way (spec/svg_raster.md section 3): drawing text * would open fontconfig, i.e....`
  - `FREEDOM_SVG_PAINT_H` (macro, line 2) `#define FREEDOM_SVG_PAINT_H`
- Depends on: `include/svg_render.h`
- Imported by: `gui/browser_ui.c`, `src/svg_paint.c`, `src/svg_raster.c`

## include/svg_raster.h
- Doc: sr_sniff: 1 when the first element of the document (after BOM, whitespace, the XML *...
- Layer: utility
- Language: h
- Symbols:
  - `sr_sniff` (function, line 29) `int sr_sniff(const uint8_t *bytes, size_t len);`
  - `FREEDOM_SVG_RASTER_H` (macro, line 2) `#define FREEDOM_SVG_RASTER_H`
  - `SR_SNIFF_MAX` (macro, line 23) `#define SR_SNIFF_MAX`
  - `SR_MAX_DIM` (macro, line 24) `#define SR_MAX_DIM`
  - `SR_MIN_RASTER` (macro, line 25) `#define SR_MIN_RASTER`
- Depends on: `include/image_decode.h`
- Imported by: `fuzz/fuzz_image_decode.c`, `src/svg_raster.c`, `src/tab.c`, `tests/test_svg_raster.c`

## include/svg_render.h
- Doc: sv_shape: One paintable shape, already resolved: presentation attributes inherited from the <g>...
- Layer: presentation
- Language: h
- Symbols:
  - `sv_seg` (struct, line 65)
  - `sv_shape` (struct, line 75)
  - `sv_image` (struct, line 104)
  - `sv_status` (enum, line 25)
  - `sv_shape_kind` (enum, line 44)
  - `sv_verb` (enum, line 58)
  - `verb` (type_alias, line 64) `typedef struct sv_seg { int verb;`
  - `kind` (type_alias, line 75) `typedef struct sv_shape { int kind;`
  - `height` (type_alias, line 104) `typedef struct sv_image { double width, height;`
  - `sv_fit` (function, line 131) `void sv_fit(const sv_image *img, double dw, double dh, double *scale, double *off_x, double *off_y);`
  - `FREEDOM_SVG_RENDER_H` (macro, line 2) `#define FREEDOM_SVG_RENDER_H`
  - `SV_MAX_SHAPES` (macro, line 32) `#define SV_MAX_SHAPES`
  - `SV_MAX_POINTS` (macro, line 33) `#define SV_MAX_POINTS`
  - `SV_MAX_SEGS` (macro, line 34) `#define SV_MAX_SEGS`
  - `SV_MAX_DEPTH` (macro, line 35) `#define SV_MAX_DEPTH`
  - `SV_TEXT_MAX` (macro, line 36) `#define SV_TEXT_MAX`
  - `SV_MAX_INPUT` (macro, line 37) `#define SV_MAX_INPUT`
  - `SV_DEFAULT_W` (macro, line 41) `#define SV_DEFAULT_W`
  - `SV_DEFAULT_H` (macro, line 42) `#define SV_DEFAULT_H`
- Imported by: `fuzz/fuzz_svg_render.c`, `gui/browser_ui.c`, `include/svg_paint.h`, `src/page_view.c`, `src/svg_raster.c`, `src/svg_render.c`, `tests/test_svg_render.c`

## include/tab.h
- Doc: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState...
- Layer: utility
- Language: h
- Symbols:
  - `tab_hist_op` (struct, line 55)
  - `tab_ws_op` (struct, line 73)
  - `tab_page` (struct, line 80)
  - `tab_eval_result` (struct, line 150)
  - `tab_image` (struct, line 163)
  - `tab_anchor` (struct, line 435)
  - `tab_status` (enum, line 32)
  - `tab_ws_kind` (enum, line 62)
  - `tab_ws_event_kind` (enum, line 68)
  - `tab` (type_alias, line 47) `typedef struct tab tab;`
  - `replace` (type_alias, line 55) `typedef struct tab_hist_op { int replace;`
  - `kind` (type_alias, line 72) `typedef struct tab_ws_op { int kind;`
  - `width` (type_alias, line 163) `typedef struct tab_image { uint32_t width;`
  - `kind` (type_alias, line 435) `typedef struct tab_anchor { int kind;`
  - `tab_worker_dispatch` (function, line 176) `* Call tab_worker_dispatch(argc, argv) as the FIRST thing in main(): if argv is the * internal "--tab-worker <rfd>...`
  - `tab_open` (function, line 180) `* and reaches tab_open (the app and the test harness) must call this first. */ void tab_worker_dispatch(int argc...`
  - `tab_parse_worker_args` (function, line 187) `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd);`
  - `tab_prewarm` (function, line 196) `void tab_prewarm(void);`
  - `tab_prewarmed` (function, line 199) `int tab_prewarmed(void);`
  - `tab_prewarmed_pid` (function, line 202) `int tab_prewarmed_pid(void);`
  - `tab_shutdown_spare` (function, line 205) `void tab_shutdown_spare(void);`
  - `out_status` (function, line 213) `* On success return 0 and set *out_status (HTTP status), *out_body / *out_body_len * (malloc'd response bytes, tab...`
  - `tab_set_fetcher` (function, line 224) `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx);`
  - `tab_inflight_request_headers` (function, line 229) `const char *tab_inflight_request_headers(void);`
  - `tab_report_response_headers` (function, line 234) `void tab_report_response_headers(const char *lines);`
  - `bytes` (function, line 238) `* so the parent can retain the bytes (spec/webfont.md b3b feeds them to the * @font-face loader as extern sheets)....`
  - `tab_set_css_sink` (function, line 247) `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx);`
  - `free_ctx` (function, line 254) `* free_ctx(ctx) (may be NULL) runs once the tab is closed AND its last abandoned request ended, * so the fetcher may...`
  - `tab_set_net_allowed` (function, line 262) `void tab_set_net_allowed(tab *t, int allowed);`
  - `none` (function, line 266) `* worker sent carries none (tab_page.unchanged) -- on a live page that is almost every tick. * The caller must then...`
  - `tab_page_keep_view` (function, line 273) `void tab_page_keep_view(tab_page *prev, tab_page *next);`
  - `tab_set_op_net_budget_ms` (function, line 277) `void tab_set_op_net_budget_ms(tab *t, int ms);`
  - `tab_async_fd` (function, line 282) `* the completion is signalled on tab_async_fd (readable). The pipe to the worker is a single * channel, so EVERY...`
  - `tab_async_busy` (function, line 288) `int tab_async_busy(const tab *t);`
  - `jar` (function, line 295) `* the trusted parent read from its ephemeral network jar (sf_cookie_header_for). Only * meaningful for a trusted...`
  - `tab_set_cookies` (function, line 299) `void tab_set_cookies(tab *t, const char *cookies);`
  - `origin` (function, line 302) `* page origin (web_storage snapshot, copied). Used only when the load is trusted * (net granted);`
  - `tab_set_storage` (function, line 304) `void tab_set_storage(tab *t, const char *blob, size_t len);`
  - `exclusively` (function, line 310) `* exclusively (tab_subreq_permitted). Default 0: zero fetches, Privacy by Default. */ void tab_set_css_allowed(tab...`
  - `tab_set_viewport_w` (function, line 318) `void tab_set_viewport_w(tab *t, int px);`
  - `load` (function, line 322) `* trusted load (net granted). */ void tab_set_frame_id(tab *t, int id);`
  - `tab_set_identity` (function, line 328) `void tab_set_identity(tab *t, const char *serialized);`
  - `tab_last_subreq_stats` (function, line 334) `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us);`
  - `tab_subreq_permitted` (function, line 339) `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);`
  - `view` (function, line 347) `* <noscript> handling in the built view (off => fallback shown, on => suppressed) * and is where allowlisted...`
  - `string` (function, line 367) `* event_type is a JS event type string (e.g. "keydown", "input", "change"). * key is the keyboard key value (may be...`
  - `granted` (function, line 416) `* granted (allow.conf AND js.conf);`
  - `returned` (function, line 417) `* returned (the page keeps its zeros). The worker re-checks the same condition. * g must be finished (jg_finish). */...`
  - `popstate` (function, line 423) `* popstate (+ hashchange) and re-derives the view like a click. */ tab_status tab_popstate(tab *t, int index...`
  - `preorder` (function, line 428) `* preorder (out->nsub handles) followed by the elements after it, at most * ANC_MAX_HANDLES -- live DOM handles, the...`
  - `one` (function, line 445) `* history entry with push_url instead of adding one (location.replace('#x'), a fragment * set while the document...`
  - `tab_anchor_free` (function, line 450) `void tab_anchor_free(tab_anchor *a);`
  - `decode` (function, line 468) `* could not decode (caller shows the placeholder), which is not a transport error. * TAB_ERR_* is reserved for...`
  - `tab_alive` (function, line 481) `int tab_alive(const tab *t);`
  - `tab_child_pid` (function, line 484) `pid_t tab_child_pid(const tab *t);`
  - `tab_close` (function, line 487) `void tab_close(tab *t);`
  - `tab_page_free` (function, line 490) `void tab_page_free(tab_page *p);`
  - `tab_eval_result_free` (function, line 491) `void tab_eval_result_free(tab_eval_result *r);`
  - `tab_image_free` (function, line 492) `void tab_image_free(tab_image *img);`
  - `FREEDOM_TAB_H` (macro, line 2) `#define FREEDOM_TAB_H`
  - `TAB_MAX_INPUT` (macro, line 172) `#define TAB_MAX_INPUT`
  - `TAB_ANCHOR_REPLACE` (macro, line 447) `#define TAB_ANCHOR_REPLACE`
- Depends on: `include/freebug.h`, `include/js_geom.h`, `include/page_view.h`, `include/scroll_req.h`
- Imported by: `gui/browser_ui.c`, `include/frame_host.h`, `src/freedom.c`, `src/tab.c`, `tests/test_frame_host.c`, `tests/test_tab.c`

## include/table_layout.h
- Doc: table_layout (tl_) -- used column widths of a table (automatic table layout).
- Layer: presentation
- Language: h
- Symbols:
  - `tl_cell` (struct, line 28)
  - `col` (type_alias, line 27) `typedef struct tl_cell { int col;`
  - `px` (function, line 41) `* px (< 0 = auto: the table is as wide as its content, capped at avail). gap is the space * between adjacent...`
  - `tl_intrinsic` (function, line 53) `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap, double *min_total, double *max_total);`
  - `FREEDOM_TABLE_LAYOUT_H` (macro, line 11) `#define FREEDOM_TABLE_LAYOUT_H`
  - `TL_MAX_COLS` (macro, line 20) `#define TL_MAX_COLS`
  - `TL_WIDTH_MAX` (macro, line 23) `#define TL_WIDTH_MAX`
  - `TL_PER_MILLE` (macro, line 26) `#define TL_PER_MILLE`
- Imported by: `fuzz/fuzz_table_layout.c`, `gui/browser_ui.c`, `src/table_layout.c`, `tests/test_table_layout.c`

## include/text_case.h
- Doc: Case mapping for text-transform and synthesized small caps (spec/text_case.md).
- Layer: utility
- Language: h
- Symbols:
  - `tc_run` (struct, line 33)
  - `cp` (function, line 19) `* cp (identity otherwise), so a transformed text keeps its length. */ uint32_t tc_upper(uint32_t cp);`
  - `tc_lower` (function, line 21) `uint32_t tc_lower(uint32_t cp);`
  - `tc_is_lower` (function, line 24) `int tc_is_lower(uint32_t cp);`
  - `tc_transform` (function, line 29) `size_t tc_transform(const char *s, size_t n, int transform, int word_start, char *out, size_t cap);`
  - `tc_smallcaps_runs` (function, line 41) `size_t tc_smallcaps_runs(const char *s, size_t n, tc_run *out, size_t cap);`
  - `FREEDOM_TEXT_CASE_H` (macro, line 2) `#define FREEDOM_TEXT_CASE_H`
  - `TC_SMALLCAPS_SCALE` (macro, line 15) `#define TC_SMALLCAPS_SCALE`
- Imported by: `fuzz/fuzz_text_case.c`, `gui/browser_ui.c`, `src/text_case.c`, `tests/test_text_case.c`

## include/text_shape.h
- Doc: tsh_font: Font selector: a css_font_family bucket (CSS_FF_*) plus weight/slant flags.
- Layer: utility
- Language: h
- Symbols:
  - `tsh_font` (struct, line 33)
  - `tsh_run` (struct, line 138)
  - `tsh_status` (enum, line 80)
  - `family` (type_alias, line 33) `typedef struct tsh_font { int family;`
  - `end` (type_alias, line 138) `typedef struct tsh_run { size_t start, end;`
  - `content` (function, line 11) `* TEXT is hostile remote content (sanitised UTF-8) and is fuzzed (make fuzz-tsh);`
  - `tsh_family_is_generic` (function, line 52) `int tsh_family_is_generic(const char *name);`
  - `wins` (function, line 58) `* the first name the resolver accepts wins (returns 1, family in out). Pure: the * resolver is injected (fontconfig...`
  - `tsh_pick_family` (function, line 68) `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong, size_t n, int...`
  - `tsh_local_handle` (function, line 75) `int tsh_local_handle(const char *list);`
  - `tsh_ready` (function, line 89) `int tsh_ready(void);`
  - `origin` (function, line 92) `* glyphs are written with positions relative to origin (0,0) on the baseline, * and *out_adv holds the total pen...`
  - `tsh_measure` (function, line 101) `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len);`
  - `tsh_webfont_register` (function, line 114) `int tsh_webfont_register(const char *name, const unsigned char *bytes, size_t nbytes, int bold, int italic);`
  - `tsh_face_generation` (function, line 122) `unsigned tsh_face_generation(void);`
  - `tsh_webfont_clear` (function, line 126) `void tsh_webfont_clear(void);`
  - `tsh_face` (function, line 133) `cairo_font_face_t *tsh_face(const tsh_font *f);`
  - `own` (function, line 142) `* face of their own (controls, combining marks, variation selectors, ZWJ/ZWNJ) * stay in the run before them....`
  - `tsh_shutdown` (function, line 149) `void tsh_shutdown(void);`
  - `FREEDOM_TEXT_SHAPE_H` (macro, line 19) `#define FREEDOM_TEXT_SHAPE_H`
  - `TSH_LOCAL_LISTS` (macro, line 46) `#define TSH_LOCAL_LISTS`
  - `TSH_LOCAL_FAMILIES` (macro, line 47) `#define TSH_LOCAL_FAMILIES`
  - `TSH_FAMILY_MAX` (macro, line 48) `#define TSH_FAMILY_MAX`
  - `TSH_MAX_GLYPHS` (macro, line 77) `#define TSH_MAX_GLYPHS`
  - `TSH_MAX_TEXT` (macro, line 78) `#define TSH_MAX_TEXT`
- Imported by: `fuzz/fuzz_text_shape.c`, `fuzz/fuzz_webfont_register.c`, `gui/browser_ui.c`, `src/freedom.c`, `src/text_shape.c`, `src/webfont_load.c`, `tests/test_text_shape.c`, `tests/test_webfont_load.c`

## include/textfield.h
- Doc: tf_init: typedef struct tf_field { char   buf[TF_CAP]; /* content, always NUL-terminated at...
- Layer: utility
- Language: h
- Symbols:
  - `tf_field` (struct, line 25)
  - `tf_status` (enum, line 31)
  - `buf` (type_alias, line 24) `typedef struct tf_field { char buf[TF_CAP];`
  - `tf_init` (function, line 38) `void tf_init(tf_field *f);`
  - `tf_clear` (function, line 45) `void tf_clear(tf_field *f);`
  - `tf_backspace` (function, line 53) `void tf_backspace(tf_field *f);`
  - `tf_delete` (function, line 56) `void tf_delete(tf_field *f);`
  - `tf_move` (function, line 59) `void tf_move(tf_field *f, long delta);`
  - `tf_home` (function, line 62) `void tf_home(tf_field *f);`
  - `tf_end` (function, line 63) `void tf_end(tf_field *f);`
  - `tf_text` (function, line 66) `const char *tf_text(const tf_field *f);`
  - `tf_len` (function, line 67) `size_t tf_len(const tf_field *f);`
  - `tf_cursor` (function, line 68) `size_t tf_cursor(const tf_field *f);`
  - `FREEDOM_TEXTFIELD_H` (macro, line 2) `#define FREEDOM_TEXTFIELD_H`
  - `TF_CAP` (macro, line 23) `#define TF_CAP`
- Imported by: `gui/browser_ui.c`, `src/textfield.c`, `tests/test_textfield.c`

## include/tls_impersonate.h
- Doc: ti_req: Request: parent -> helper.
- Layer: utility
- Language: h
- Symbols:
  - `ti_req` (struct, line 72)
  - `ti_resp` (struct, line 82)
  - `ti_profile` (enum, line 41)
  - `status` (type_alias, line 82) `typedef struct ti_resp { long status;`
  - `path` (function, line 26) `* Zero Knowledge path (PQ-hybrid, VERIFYPEER). * * 2. ti_encode_x / ti_decode_x — the length-prefixed, fail-closed...`
  - `chain` (function, line 32) `* * The response carries the peer certificate chain (DER) and the negotiated group so * the TRUSTED PARENT...`
  - `ti_should_impersonate` (function, line 56) `int ti_should_impersonate(int host_in_allowlist, int host_js_enabled, int user_opt_in);`
  - `success` (function, line 97) `* ti_decode_* returns 0 on success (out fully populated), <0 on any malformed, * truncated or over-cap input (out...`
  - `ti_decode_req` (function, line 101) `int ti_decode_req(const uint8_t *in, size_t len, ti_req *out);`
  - `ti_req_free` (function, line 102) `void ti_req_free(ti_req *r);`
  - `ti_encode_resp` (function, line 104) `size_t ti_encode_resp(const ti_resp *r, uint8_t *out, size_t out_cap);`
  - `ti_decode_resp` (function, line 105) `int ti_decode_resp(const uint8_t *in, size_t len, ti_resp *out);`
  - `ti_resp_free` (function, line 106) `void ti_resp_free(ti_resp *r);`
  - `FREEDOM_TLS_IMPERSONATE_H` (macro, line 2) `#define FREEDOM_TLS_IMPERSONATE_H`
  - `TI_MAGIC` (macro, line 60) `#define TI_MAGIC`
  - `TI_MAX_URL` (macro, line 61) `#define TI_MAX_URL`
  - `TI_MAX_METHOD` (macro, line 62) `#define TI_MAX_METHOD`
  - `TI_MAX_HEADERS` (macro, line 63) `#define TI_MAX_HEADERS`
  - `TI_MAX_BODY` (macro, line 64) `#define TI_MAX_BODY`
  - `TI_MAX_RESP_HDR` (macro, line 65) `#define TI_MAX_RESP_HDR`
  - `TI_MAX_RESP_BODY` (macro, line 66) `#define TI_MAX_RESP_BODY`
  - `TI_MAX_CHAIN` (macro, line 67) `#define TI_MAX_CHAIN`
  - `TI_MAX_GROUP` (macro, line 68) `#define TI_MAX_GROUP`
- Imported by: `fuzz/fuzz_tls_impersonate.c`, `gui/browser_ui.c`, `src/freedom.c`, `src/tls_impersonate.c`, `tests/test_tls_impersonate.c`

## include/ui.h
- Doc: ui_line: A laid-out line is a contiguous slice [offset, offset+len) of the source * text (no...
- Layer: presentation
- Language: h
- Symbols:
  - `ui_line` (struct, line 30)
  - `ui_layout` (struct, line 35)
  - `rd_doc` (struct, line 74)
  - `jg_table` (struct, line 100)
  - `tab` (struct, line 110)
  - `fh_host` (struct, line 130)
  - `ui_status` (enum, line 20)
  - `offset` (type_alias, line 30) `typedef struct ui_line { size_t offset;`
  - `space` (function, line 44) `* Breaks at the last fitting space (the break space is consumed), hard-breaks * words longer than max_cols, and...`
  - `ui_layout_free` (function, line 52) `void ui_layout_free(ui_layout *lay);`
  - `ui_clamp_scroll` (function, line 55) `size_t ui_clamp_scroll(size_t desired, size_t total_lines, size_t viewport_lines);`
  - `shortcut` (function, line 71) `* from a keyboard shortcut (Ctrl+Shift+E only relaxes a weak-but-valid certificate). */ void...`
  - `available` (function, line 91) `* cheapest artifact to inspect a render where no display is available (CI, an AI * agent): export, then read the PNG...`
  - `out` (function, line 103) `* ui_render_png does and fills *out (jg_init'ed by the caller) with one rect per * element in document coordinates...`
  - `placeholders` (function, line 113) `* above always draw image placeholders (no worker to decode hostile bytes);`
  - `disk` (function, line 118) `* images are read from disk (confined to the document directory by render_doc). * top_url is the page origin (https...`
  - `images` (function, line 120) `* fetcher loads no images (placeholders, as before). Any image that fails falls back * to its placeholder...`
  - `ui_render_viewport_w` (function, line 156) `int ui_render_viewport_w(void);`
  - `ui_persisted_prefs` (function, line 161) `int ui_persisted_prefs(prefs_state *out);`
  - `FREEDOM_UI_H` (macro, line 2) `#define FREEDOM_UI_H`
- Depends on: `include/prefs.h`
- Imported by: `gui/browser_ui.c`, `gui/freedom_view.c`, `gui/ui_render.c`, `src/freedom.c`, `src/ui_layout.c`, `tests/test_ui.c`

## include/url.h
- Doc: url_parts: Components of a validated absolute https URL, sliced for a JS location object.
- Layer: utility
- Language: h
- Symbols:
  - `url_parts` (struct, line 129)
  - `url_status` (enum, line 32)
  - `url_omni_kind` (enum, line 78)
  - `url_is_https` (function, line 42) `int url_is_https(const char *s);`
  - `url_has_scheme` (function, line 46) `int url_has_scheme(const char *s);`
  - `url_authority_len` (function, line 51) `size_t url_authority_len(const char *url);`
  - `URL_ERR_NOT_HTTPS` (function, line 109) `* URL_ERR_NOT_HTTPS (out untouched);`
  - `path` (function, line 115) `* absolute path ("file:///..."). NULL => 0. */ int url_is_file(const char *s);`
  - `url_file_path` (function, line 121) `const char *url_file_path(const char *s);`
  - `url` (function, line 126) `* Every field ALIASES the input url (not owned, valid while url is alive);`
  - `url_split` (function, line 153) `* it for a network or storage decision: those take url_split (https-only). */ url_status url_split_location(const...`
  - `password` (function, line 159) `* username and password (owned, must be freed) into *username_out and * *password_out, and returns URL_OK. When...`
  - `FREEDOM_URL_H` (macro, line 2) `#define FREEDOM_URL_H`
  - `URL_MAX_LEN` (macro, line 30) `#define URL_MAX_LEN`
  - `URL_SEARCH_ENDPOINT` (macro, line 76) `#define URL_SEARCH_ENDPOINT`
- Imported by: `fuzz/fuzz_anchor.c`, `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_url.c`, `gui/browser_ui.c`, `include/form.h`, `include/js_dom.h`, `include/js_location.h`, `src/freedom.c`, `src/js_location.c`, `src/link_nav.c`, `src/prefetch.c`, `src/render_doc.c`, `src/secure_fetch.c`, `src/tab.c`, `src/url.c`, `src/webfont_load.c`, `tests/test_js_dom.c`, `tests/test_tab.c`, `tests/test_url.c`

## include/util.h
- Doc: — shared pure helpers (no I/O except where noted).
- Layer: utility
- Language: h
- Symbols:
  - `write_full` (function, line 15) `static inline int write_full(int fd, const void *buf, size_t n)`
  - `read_full` (function, line 26) `static inline int read_full(int fd, void *buf, size_t n)`
  - `mem_contains_ci` (function, line 43) `static inline int mem_contains_ci(const void *hay, size_t hlen, const char *needle)`
  - `utf8_seq_len` (function, line 57) `static inline size_t utf8_seq_len(unsigned char c)`
  - `fnv1a` (function, line 67) `static inline uint64_t fnv1a(const char *s, size_t n)`
  - `UTIL_H` (macro, line 5) `#define UTIL_H`
- Imported by: `src/browser.c`, `src/disk_store.c`, `src/dom.c`, `src/hostblock.c`, `src/html_parse.c`, `src/media_decoder.c`, `src/page_view.c`, `src/render_doc.c`, `src/renderer.c`, `src/tab.c`

## include/video_controls.h
- Doc: vcl_layout: Lays out the bar inside the video rect (x,y,w,h).
- Layer: utility
- Language: h
- Symbols:
  - `vcl_rect` (struct, line 27)
  - `vcl_geom` (struct, line 29)
  - `vcl_hit_kind` (enum, line 38)
  - `h` (type_alias, line 26) `typedef struct vcl_rect { double x, y, w, h;`
  - `bar` (type_alias, line 28) `typedef struct vcl_geom { vcl_rect bar;`
  - `vcl_layout` (function, line 47) `int vcl_layout(double x, double y, double w, double h, vcl_geom *g);`
  - `frac` (function, line 50) `* *frac (may be NULL) receives the track position for VCL_HIT_SEEK, else 0. */ vcl_hit_kind vcl_hit(const vcl_geom...`
  - `vcl_seg_duration` (function, line 55) `double vcl_seg_duration(double d);`
  - `vcl_total` (function, line 58) `double vcl_total(const hls_playlist *pl);`
  - `start` (function, line 61) `* in *start (may be NULL). NULL/empty playlist => 0 and *start = 0. */ size_t vcl_segment_at(const hls_playlist *pl...`
  - `vcl_segment_start` (function, line 65) `double vcl_segment_start(const hls_playlist *pl, size_t idx);`
  - `vcl_position` (function, line 68) `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total);`
  - `vcl_clamp_frac` (function, line 71) `double vcl_clamp_frac(double f);`
  - `vcl_format_time` (function, line 75) `size_t vcl_format_time(double seconds, char *buf, size_t cap);`
  - `FREEDOM_VIDEO_CONTROLS_H` (macro, line 2) `#define FREEDOM_VIDEO_CONTROLS_H`
  - `VCL_BAR_H` (macro, line 18) `#define VCL_BAR_H`
  - `VCL_MIN_W` (macro, line 19) `#define VCL_MIN_W`
  - `VCL_MIN_H` (macro, line 20) `#define VCL_MIN_H`
  - `VCL_PAD` (macro, line 21) `#define VCL_PAD`
  - `VCL_TEXT_W` (macro, line 22) `#define VCL_TEXT_W`
  - `VCL_TRACK_H` (macro, line 23) `#define VCL_TRACK_H`
  - `VCL_MAX_SEGMENT_S` (macro, line 24) `#define VCL_MAX_SEGMENT_S`
  - `VCL_SEEK_STEP_S` (macro, line 25) `#define VCL_SEEK_STEP_S`
- Depends on: `include/hls.h`
- Imported by: `fuzz/fuzz_video_controls.c`, `gui/browser_ui.c`, `gui/browser_ui_internal.h`, `src/video_controls.c`, `tests/test_video_controls.c`

## include/video_pick.h
- Doc: Which video a click plays (spec/video_pick.md).
- Layer: utility
- Language: h
- Symbols:
  - `vpk_playable` (function, line 15) `int vpk_playable(const char *src);`
  - `vpk_first_video` (function, line 18) `const char *vpk_first_video(const pv_view *v);`
  - `vpk_for_frame` (function, line 23) `const char *vpk_for_frame(const pv_view *frame_view, const char *top_video);`
  - `FREEDOM_VIDEO_PICK_H` (macro, line 2) `#define FREEDOM_VIDEO_PICK_H`
- Depends on: `include/page_view.h`
- Imported by: `gui/browser_ui.c`, `src/video_pick.c`, `tests/test_video_pick.c`

## include/web_storage.h
- Doc: wst_new: web_storage — in-MEMORY localStorage for trusted hosts (owner decision: nothing...
- Layer: data_access
- Language: h
- Symbols:
  - `wst_db` (type_alias, line 21) `typedef struct wst_db wst_db;`
  - `wst_new` (function, line 25) `wst_db *wst_new(void);`
  - `wst_free` (function, line 28) `void wst_free(wst_db *db);`
  - `wst_encode` (function, line 33) `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len);`
  - `wst_decode_check` (function, line 37) `int wst_decode_check(const char *blob, size_t len);`
  - `wst_replace` (function, line 42) `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len);`
  - `full` (function, line 45) `* validating it in full (wst_decode_check). Returns 0, or -1 when invalid (fn is then * never called). The one...`
  - `wst_origin_bytes` (function, line 59) `size_t wst_origin_bytes(const wst_db *db, const char *origin);`
  - `FREEDOM_WEB_STORAGE_H` (macro, line 2) `#define FREEDOM_WEB_STORAGE_H`
  - `WST_MAX_ORIGINS` (macro, line 17) `#define WST_MAX_ORIGINS`
  - `WST_MAX_KEYS` (macro, line 18) `#define WST_MAX_KEYS`
  - `WST_QUOTA` (macro, line 19) `#define WST_QUOTA`
  - `WST_ORIGIN_MAX` (macro, line 20) `#define WST_ORIGIN_MAX`
- Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_web_storage.c`, `gui/browser_ui.c`, `src/js_dom.c`, `src/js_trusted.c`, `src/tab.c`, `src/web_storage.c`, `tests/test_js_dom.c`, `tests/test_tab.c`, `tests/test_web_storage.c`

## include/webcaps.h
- Doc: wc_caps: Full capability table for one page.
- Layer: utility
- Language: h
- Symbols:
  - `wc_caps` (struct, line 38)
  - `wc_input` (struct, line 57)
  - `js` (type_alias, line 38) `typedef struct wc_caps { /* leak-free (global): granted by user toggle or allow.conf presentation-trust. */ bool js;`
  - `js_mode` (type_alias, line 57) `typedef struct wc_input { jsp_mode js_mode;`
  - `FREEDOM_WEBCAPS_H` (macro, line 2) `#define FREEDOM_WEBCAPS_H`
- Depends on: `include/js_policy.h`, `include/render_policy.h`
- Imported by: `gui/browser_ui.c`, `src/freedom.c`, `src/webcaps.c`, `tests/test_webcaps.c`

## include/webfont.h
- Doc: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- Layer: utility
- Language: h
- Symbols:
  - `wf_ref` (struct, line 31)
  - `wf_list` (struct, line 46)
  - `family` (type_alias, line 30) `typedef struct wf_ref { char family[WF_FAMILY_MAX];`
  - `wf_name_hash` (function, line 69) `static inline unsigned wf_name_hash(const char *s, size_t n)`
  - `here` (function, line 38) `* set with the decoded bytes owned here (freed by wf_list_free);`
  - `wf_scan` (function, line 52) `int wf_scan(const char *css, size_t len, wf_list *out);`
  - `wf_list_free` (function, line 53) `void wf_list_free(wf_list *l);`
  - `boundaries` (function, line 57) `* boundaries (scan_inline accumulation, loader collection). */ void wf_ref_move(wf_ref *dst, wf_ref *src);`
  - `wf_supported_format` (function, line 60) `int wf_supported_format(const char *fmt);`
  - `FREEDOM_WEBFONT_H` (macro, line 2) `#define FREEDOM_WEBFONT_H`
  - `WF_FAMILY_MAX` (macro, line 20) `#define WF_FAMILY_MAX`
  - `WF_URL_MAX` (macro, line 21) `#define WF_URL_MAX`
  - `WF_FORMAT_MAX` (macro, line 22) `#define WF_FORMAT_MAX`
  - `WF_MAX_REFS` (macro, line 23) `#define WF_MAX_REFS`
  - `WF_MAX_FACE_BYTES` (macro, line 24) `#define WF_MAX_FACE_BYTES`
  - `WF_MAX_TOTAL_BYTES` (macro, line 25) `#define WF_MAX_TOTAL_BYTES`
  - `WF_DATA_URL_MAX` (macro, line 29) `#define WF_DATA_URL_MAX`
- Imported by: `fuzz/fuzz_webfont.c`, `fuzz/fuzz_webfont_register.c`, `gui/browser_ui.c`, `src/css.c`, `src/freedom.c`, `src/text_shape.c`, `src/webfont.c`, `src/webfont_load.c`, `tests/test_css.c`, `tests/test_page_view.c`, `tests/test_text_shape.c`, `tests/test_webfont.c`, `tests/test_webfont_load.c`

## include/webfont_load.h
- Doc: wf_sheet: One collected stylesheet: text plus the URL it was fetched from (the * resolution base...
- Layer: utility
- Language: h
- Symbols:
  - `wf_sheet` (struct, line 24)
  - `free` (function, line 31) `* free()), *out_status the HTTP status. Nonzero on refusal/error (fail-closed: * the face is skipped, never the...`
  - `skipped` (function, line 47) `* URLs are skipped (no base). Returns faces registered (>= 0) otherwise. */ int wf_load_document(wf_fetch_fn fetch...`
  - `FREEDOM_WEBFONT_LOAD_H` (macro, line 2) `#define FREEDOM_WEBFONT_LOAD_H`
  - `WF_LOAD_TRIES_PER_KEY` (macro, line 52) `#define WF_LOAD_TRIES_PER_KEY`
  - `WF_LOAD_MAX_KEYS` (macro, line 53) `#define WF_LOAD_MAX_KEYS`
  - `WF_LOAD_MAX_FETCHES` (macro, line 54) `#define WF_LOAD_MAX_FETCHES`
- Imported by: `gui/browser_ui.c`, `src/freedom.c`, `src/webfont_load.c`, `tests/test_webfont_load.c`

## include/wl_display.h
- Doc: wd_pick: Choose the lowest-numbered "wayland-N" (N = digits only) from names[0..n).
- Layer: utility
- Language: h
- Symbols:
  - `pure` (function, line 3) `* wd_pick is pure (no I/O);`
  - `wd_pick` (function, line 16) `int wd_pick(const char *const *names, size_t n, char *out, size_t cap);`
  - `wd_resolve_env` (function, line 20) `int wd_resolve_env(void);`
  - `FREEDOM_WL_DISPLAY_H` (macro, line 6) `#define FREEDOM_WL_DISPLAY_H`
  - `WD_OK` (macro, line 10) `#define WD_OK`
  - `WD_NONE` (macro, line 11) `#define WD_NONE`
- Imported by: `src/freedom.c`, `src/wl_display.c`, `tests/test_wl_display.c`

## include/wl_guard.h
- Doc: wlg_start: wl_guard -- keeps the Wayland connection drained while the GUI thread is busy.
- Layer: utility
- Language: h
- Symbols:
  - `wl_display` (struct, line 8)
  - `wl_guard` (type_alias, line 21) `typedef struct wl_guard wl_guard;`
  - `wlg_start` (function, line 25) `wl_guard *wlg_start(struct wl_display *display);`
  - `wlg_stop` (function, line 28) `void wlg_stop(wl_guard *g);`
  - `FREEDOM_WL_GUARD_H` (macro, line 2) `#define FREEDOM_WL_GUARD_H`
- Imported by: `gui/browser_ui.c`, `src/wl_guard.c`, `tests/test_wl_guard.c`


Next: [KB_include_p7.md](KB_include_p7.md)
