# Symbols (page 14 of 41)
Previous: [SYMBOLS_p13.md](SYMBOLS_p13.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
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
| `svp_draw_images` | function | `include/svg_paint.h:45` | `void svp_draw_images(cairo_t *cr, const sv_image *img, double x, double y, double w, double h, int current_rgb, int...` |
| `way` | function | `include/svg_paint.h:35` | `* worker rasterizes SVG images this way (spec/svg_raster.md section 3): drawing text * would open fontconfig, i.e....` |
| `FREEDOM_SVG_RASTER_H` | macro | `include/svg_raster.h:2` | `#define FREEDOM_SVG_RASTER_H` |
| `SR_MAX_DIM` | macro | `include/svg_raster.h:25` | `#define SR_MAX_DIM` |
| `SR_MAX_IMAGES` | macro | `include/svg_raster.h:23` | `#define SR_MAX_IMAGES` |
| `SR_MIN_RASTER` | macro | `include/svg_raster.h:26` | `#define SR_MIN_RASTER` |
| `SR_SNIFF_MAX` | macro | `include/svg_raster.h:24` | `#define SR_SNIFF_MAX` |
| `sr_sniff` | function | `include/svg_raster.h:30` | `int sr_sniff(const uint8_t *bytes, size_t len);` |
| `FREEDOM_SVG_RENDER_H` | macro | `include/svg_render.h:2` | `#define FREEDOM_SVG_RENDER_H` |
| `SV_DEFAULT_H` | macro | `include/svg_render.h:51` | `#define SV_DEFAULT_H` |
| `SV_DEFAULT_W` | macro | `include/svg_render.h:50` | `#define SV_DEFAULT_W` |
| `SV_MAX_BOX` | macro | `include/svg_render.h:49` | `#define SV_MAX_BOX` |
| `SV_MAX_CLIPS` | macro | `include/svg_render.h:41` | `#define SV_MAX_CLIPS` |
| `SV_MAX_DASHES` | macro | `include/svg_render.h:85` | `#define SV_MAX_DASHES` |
| `SV_MAX_DEPTH` | macro | `include/svg_render.h:36` | `#define SV_MAX_DEPTH` |
| `SV_MAX_GRADS` | macro | `include/svg_render.h:39` | `#define SV_MAX_GRADS` |
| `SV_MAX_HREF` | macro | `include/svg_render.h:42` | `#define SV_MAX_HREF` |
| `SV_MAX_IDS` | macro | `include/svg_render.h:38` | `#define SV_MAX_IDS` |
| `SV_MAX_INPUT` | macro | `include/svg_render.h:45` | `#define SV_MAX_INPUT` |
| `SV_MAX_POINTS` | macro | `include/svg_render.h:34` | `#define SV_MAX_POINTS` |
| `SV_MAX_SEGS` | macro | `include/svg_render.h:35` | `#define SV_MAX_SEGS` |
| `SV_MAX_SHAPES` | macro | `include/svg_render.h:33` | `#define SV_MAX_SHAPES` |
| `SV_MAX_STOPS` | macro | `include/svg_render.h:40` | `#define SV_MAX_STOPS` |
| `SV_MAX_USE` | macro | `include/svg_render.h:43` | `#define SV_MAX_USE` |
| `SV_MAX_VISITS` | macro | `include/svg_render.h:44` | `#define SV_MAX_VISITS` |
| `SV_TEXT_MAX` | macro | `include/svg_render.h:37` | `#define SV_TEXT_MAX` |
| `against` | function | `include/svg_render.h:171` | `* that box IS the viewport a percentage or a <symbol> measures against (SVG 2 8.9), and only the * layout knows it....` |
| `asks` | function | `include/svg_render.h:177` | `* preserveAspectRatio asks (SVG 2 8.6): meet = all of the viewBox shows, slice = it covers the box, * none = each...` |
| `count` | type_alias | `include/svg_render.h:132` | `typedef struct sv_clip { size_t first, count;` |
| `height` | type_alias | `include/svg_render.h:138` | `typedef struct sv_image { double width, height;` |
| `kind` | type_alias | `include/svg_render.h:86` | `typedef struct sv_shape { int kind;` |
| `opacity` | type_alias | `include/svg_render.h:117` | `typedef struct sv_stop { double offset, opacity;` |
| `sv_clip` | struct | `include/svg_render.h:132` | `` |
| `sv_grad` | struct | `include/svg_render.h:122` | `` |
| `sv_image` | struct | `include/svg_render.h:139` | `` |
| `sv_seg` | struct | `include/svg_render.h:75` | `` |
| `sv_shape` | struct | `include/svg_render.h:86` | `` |
| `sv_shape_kind` | enum | `include/svg_render.h:53` | `` |
| `sv_status` | enum | `include/svg_render.h:26` | `` |
| `sv_stop` | struct | `include/svg_render.h:118` | `` |
| `sv_verb` | enum | `include/svg_render.h:68` | `` |
| `user_space` | type_alias | `include/svg_render.h:122` | `typedef struct sv_grad { int radial, user_space;` |
| `verb` | type_alias | `include/svg_render.h:74` | `typedef struct sv_seg { int verb;` |
| `FREEDOM_TAB_H` | macro | `include/tab.h:2` | `#define FREEDOM_TAB_H` |
| `TAB_ANCHOR_REPLACE` | macro | `include/tab.h:590` | `#define TAB_ANCHOR_REPLACE` |
| `TAB_JOB_INPUT` | macro | `include/tab.h:386` | `#define TAB_JOB_INPUT` |
| `TAB_MAX_COOKIES` | macro | `include/tab.h:398` | `#define TAB_MAX_COOKIES` |
| `TAB_MAX_FRAME_NAMES` | macro | `include/tab.h:436` | `#define TAB_MAX_FRAME_NAMES` |
| `TAB_MAX_INPUT` | macro | `include/tab.h:206` | `#define TAB_MAX_INPUT` |
| `TAB_MAX_OPENS` | macro | `include/tab.h:105` | `#define TAB_MAX_OPENS` |
| `TAB_POINTER_LEFT_PAGE` | macro | `include/tab.h:513` | `#define TAB_POINTER_LEFT_PAGE` |
| `bytes` | function | `include/tab.h:331` | `* so the parent can retain the bytes (spec/webfont.md b3b feeds them to the * @font-face loader as extern sheets)....` |
| `cvt_metrics` | struct | `include/tab.h:259` | `` |
| `cvt_req` | struct | `include/tab.h:258` | `` |
| `decode` | function | `include/tab.h:611` | `* could not decode (caller shows the placeholder), which is not a transport error. * TAB_ERR_* is reserved for...` |
| `exclusively` | function | `include/tab.h:411` | `* exclusively (tab_subreq_permitted). Default 0: zero fetches, Privacy by Default. */ void tab_set_css_allowed(tab...` |
| `free_ctx` | function | `include/tab.h:347` | `* free_ctx(ctx) (may be NULL) runs once the tab is closed AND its last abandoned request ended, * so the fetcher may...` |
| `granted` | function | `include/tab.h:559` | `* granted (allow.conf AND js.conf);` |
| `kind` | type_alias | `include/tab.h:96` | `typedef struct tab_ws_op { int kind;` |
| `kind` | type_alias | `include/tab.h:578` | `typedef struct tab_anchor { int kind;` |
| `load` | function | `include/tab.h:430` | `* trusted load (net granted). */ void tab_set_frame_id(tab *t, int id);` |
| `mf_set` | struct | `include/tab.h:273` | `` |
| `mpc_set` | struct | `include/tab.h:276` | `` |
| `network` | function | `include/tab.h:396` | `* only for a load granted network (allow.conf AND js.conf). Called from the thread running the * operation. NULL...` |
| `none` | function | `include/tab.h:359` | `* worker sent carries none (tab_page.unchanged) -- on a live page that is almost every tick. * The caller must then...` |
| `one` | function | `include/tab.h:588` | `* history entry with push_url instead of adding one (location.replace('#x'), a fragment * set while the document...` |
| `origin` | function | `include/tab.h:403` | `* the page origin (and the tab) (web_storage snapshot, copied). Used only when the load is trusted * (net granted);` |
| `out_status` | function | `include/tab.h:247` | `* On success return 0 and set *out_status (HTTP status), *out_body / *out_body_len * (malloc'd response bytes, tab...` |
| `popstate` | function | `include/tab.h:566` | `* popstate (+ hashchange) and re-derives the view like a click. */ tab_status tab_popstate(tab *t, int index...` |
| `preorder` | function | `include/tab.h:571` | `* preorder (out->nsub handles) followed by the elements after it, at most * ANC_MAX_HANDLES -- live DOM handles, the...` |
| `replace` | type_alias | `include/tab.h:58` | `typedef struct tab_hist_op { int replace;` |
| `returned` | function | `include/tab.h:560` | `* returned (the page keeps its zeros). The worker re-checks the same condition. * g must be finished (jg_finish). */...` |
| `string` | function | `include/tab.h:517` | `* event_type is a JS event type string (e.g. "mouseover", "mouseout", "mousemove", * "mouseenter", "mouseleave"...` |
| `tab` | type_alias | `include/tab.h:50` | `typedef struct tab tab;` |
| `tab_alive` | function | `include/tab.h:624` | `int tab_alive(const tab *t);` |
| `tab_anchor` | struct | `include/tab.h:578` | `` |
| `tab_anchor_free` | function | `include/tab.h:593` | `void tab_anchor_free(tab_anchor *a);` |
| `tab_async_busy` | function | `include/tab.h:381` | `int tab_async_busy(const tab *t);` |
| `tab_async_done` | function | `include/tab.h:382` | `int tab_async_done(const tab *t);` |
| `tab_async_fd` | function | `include/tab.h:375` | `* the completion is signalled on tab_async_fd (readable). The pipe to the worker is a single * channel, so EVERY...` |
| `tab_child_pid` | function | `include/tab.h:627` | `pid_t tab_child_pid(const tab *t);` |
| `tab_close` | function | `include/tab.h:644` | `void tab_close(tab *t);` |
| `tab_debug_must_go` | function | `include/tab.h:659` | `int tab_debug_must_go(tab *t);` |
| `tab_dispose` | function | `include/tab.h:640` | `void tab_dispose(tab *t);` |
| `tab_eval_result` | struct | `include/tab.h:183` | `` |
| `tab_eval_result_free` | function | `include/tab.h:650` | `void tab_eval_result_free(tab_eval_result *r);` |
| `tab_grant_file` | function | `include/tab.h:453` | `size_t tab_grant_file(tab *t, const char *path, char *out, size_t cap);` |
| `tab_hist_op` | struct | `include/tab.h:58` | `` |
| `tab_image` | struct | `include/tab.h:196` | `` |
| `tab_image_free` | function | `include/tab.h:662` | `void tab_image_free(tab_image *img);` |
| `tab_inflight_request_headers` | function | `include/tab.h:312` | `const char *tab_inflight_request_headers(void);` |
| `tab_last_phases` | function | `include/tab.h:465` | `void tab_last_phases(const tab *t, uint64_t us[TAB_PH_N]);` |
| `tab_last_subreq_stats` | function | `include/tab.h:460` | `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us);` |
| `tab_open` | function | `include/tab.h:214` | `* and reaches tab_open (the app and the test harness) must call this first. */ void tab_worker_dispatch(int argc...` |
| `tab_page` | struct | `include/tab.h:110` | `` |
| `tab_page_drop_opens` | function | `include/tab.h:649` | `void tab_page_drop_opens(tab_page *p);` |
| `tab_page_free` | function | `include/tab.h:647` | `void tab_page_free(tab_page *p);` |
| `tab_page_keep_view` | function | `include/tab.h:366` | `void tab_page_keep_view(tab_page *prev, tab_page *next);` |
| `tab_parse_worker_args` | function | `include/tab.h:221` | `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd);` |
| `tab_prewarm` | function | `include/tab.h:230` | `void tab_prewarm(void);` |
| `tab_prewarmed` | function | `include/tab.h:233` | `int tab_prewarmed(void);` |
| `tab_prewarmed_pid` | function | `include/tab.h:236` | `int tab_prewarmed_pid(void);` |
| `tab_report_final_url` | function | `include/tab.h:317` | `void tab_report_final_url(const char *url);` |
| `tab_report_response_headers` | function | `include/tab.h:323` | `void tab_report_response_headers(const char *lines);` |
| `tab_set_cancel` | function | `include/tab.h:631` | `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx);` |
| `tab_set_cookie_jar` | function | `include/tab.h:400` | `void tab_set_cookie_jar(tab *t, tab_cookie_fn fn, const char *top);` |
| `tab_set_csp` | function | `include/tab.h:299` | `int tab_set_csp(tab *t, const char *list);` |
| `tab_set_css_sink` | function | `include/tab.h:340` | `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx);` |
| `tab_set_debugger` | function | `include/tab.h:658` | `void tab_set_debugger(tab *t, tab_pause_fn pause, tab_poke_fn poke, void *ctx);` |
| `tab_set_extensions` | function | `include/tab.h:454` | `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len);` |
| `tab_set_fetcher` | function | `include/tab.h:307` | `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx);` |
| `tab_set_frame_names` | function | `include/tab.h:437` | `void tab_set_frame_names(tab *t, const char *names);` |
| `tab_set_has_opener` | function | `include/tab.h:441` | `void tab_set_has_opener(tab *t, int on);` |
| `tab_set_identity` | function | `include/tab.h:446` | `void tab_set_identity(tab *t, const char *serialized);` |
| `tab_set_layout` | function | `include/tab.h:268` | `void tab_set_layout(tab *t, tab_layout_fn fn, void *ctx);` |
| `tab_set_media_decoder` | function | `include/tab.h:278` | `void tab_set_media_decoder(tab *t, tab_media_fn fn, tab_pcm_fn pcm);` |
| `tab_set_mse` | function | `include/tab.h:285` | `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *));` |
| `tab_set_net_allowed` | function | `include/tab.h:355` | `void tab_set_net_allowed(tab *t, int allowed);` |
| `tab_set_op_net_budget_ms` | function | `include/tab.h:370` | `void tab_set_op_net_budget_ms(tab *t, int ms);` |
| `tab_set_preview` | function | `include/tab.h:636` | `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx);` |
| `tab_set_storage` | function | `include/tab.h:405` | `void tab_set_storage(tab *t, wst_area area, const char *blob, size_t len);` |
| `tab_set_text` | function | `include/tab.h:262` | `void tab_set_text(tab *t, tab_text_fn fn);` |
| `tab_set_viewport` | function | `include/tab.h:422` | `void tab_set_viewport(tab *t, int w, int h);` |
| `tab_set_viewport_w` | function | `include/tab.h:418` | `void tab_set_viewport_w(tab *t, int px);` |
| `tab_set_webgl` | function | `include/tab.h:291` | `int tab_set_webgl(tab *t, int on, const char *exe);` |
| `tab_shutdown_spare` | function | `include/tab.h:239` | `void tab_shutdown_spare(void);` |
| `tab_status` | enum | `include/tab.h:35` | `` |
| `tab_stored` | struct | `include/tab.h:108` | `` |
| `tab_subreq_permitted` | function | `include/tab.h:470` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);` |
| `tab_take_final_url` | function | `include/tab.h:318` | `char *tab_take_final_url(void);` |
| `tab_take_response_headers` | function | `include/tab.h:327` | `char *tab_take_response_headers(void);` |
| `tab_watch_response_headers` | function | `include/tab.h:326` | `void tab_watch_response_headers(void);` |
| `tab_worker_dispatch` | function | `include/tab.h:210` | `* Call tab_worker_dispatch(argc, argv) as the FIRST thing in main(): if argv is the * internal "--tab-worker <rfd>...` |
| `tab_ws_event_kind` | enum | `include/tab.h:84` | `` |
| `tab_ws_kind` | enum | `include/tab.h:65` | `` |
| `tab_ws_op` | struct | `include/tab.h:97` | `` |
| `them` | function | `include/tab.h:294` | `* the document admits them (csp_headers_inline_attr_ok). Off by default: they are removed. */ void...` |
| `video` | function | `include/tab.h:302` | `* each one a second time to look for a video (a one-time frame URL would be spent twice). */ void...` |
| `view` | function | `include/tab.h:478` | `* <noscript> handling in the built view (off => fallback shown, on => suppressed) * and is where allowlisted...` |
| `width` | type_alias | `include/tab.h:196` | `typedef struct tab_image { uint32_t width;` |
| `FREEDOM_TABLE_LAYOUT_H` | macro | `include/table_layout.h:11` | `#define FREEDOM_TABLE_LAYOUT_H` |
| `TL_MAX_COLS` | macro | `include/table_layout.h:20` | `#define TL_MAX_COLS` |
| `TL_PER_MILLE` | macro | `include/table_layout.h:26` | `#define TL_PER_MILLE` |
| `TL_WIDTH_MAX` | macro | `include/table_layout.h:23` | `#define TL_WIDTH_MAX` |
| `col` | type_alias | `include/table_layout.h:27` | `typedef struct tl_cell { int col;` |
| `height` | function | `include/table_layout.h:68` | `* in proportion to their height (evenly when they are all empty) and the gaps stay. fixed[k] says * that cell k...` |
| `percentage` | function | `include/table_layout.h:52` | `* percentage (a spanning cell shares it evenly);` |
| `px` | function | `include/table_layout.h:41` | `* px (< 0 = auto: the table is as wide as its content, capped at avail). gap is the space * between adjacent...` |
| `tl_cell` | struct | `include/table_layout.h:28` | `` |
| `tl_columns_fixed` | function | `include/table_layout.h:56` | `double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap, double table_w, double *out);` |
| `tl_fill_rows` | function | `include/table_layout.h:72` | `double tl_fill_rows(const double *y, const double *h, const unsigned char *fixed, size_t n, double gap, double...` |
| `tl_intrinsic` | function | `include/table_layout.h:62` | `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap, double *min_total, double *max_total);` |
| `FREEDOM_TEXT_CASE_H` | macro | `include/text_case.h:2` | `#define FREEDOM_TEXT_CASE_H` |
| `TC_SMALLCAPS_SCALE` | macro | `include/text_case.h:15` | `#define TC_SMALLCAPS_SCALE` |
| `cp` | function | `include/text_case.h:19` | `* cp (identity otherwise), so a transformed text keeps its length. */ uint32_t tc_upper(uint32_t cp);` |
| `tc_is_lower` | function | `include/text_case.h:24` | `int tc_is_lower(uint32_t cp);` |
| `tc_lower` | function | `include/text_case.h:21` | `uint32_t tc_lower(uint32_t cp);` |
| `tc_run` | struct | `include/text_case.h:33` | `` |
| `tc_smallcaps_runs` | function | `include/text_case.h:41` | `size_t tc_smallcaps_runs(const char *s, size_t n, int all, tc_run *out, size_t cap);` |
| `tc_transform` | function | `include/text_case.h:29` | `size_t tc_transform(const char *s, size_t n, int transform, int word_start, char *out, size_t cap);` |
| `FREEDOM_TEXT_CODEC_H` | macro | `include/text_codec.h:6` | `#define FREEDOM_TEXT_CODEC_H` |
| `ignore_bom` | type_alias | `include/text_codec.h:19` | `typedef struct tcd_state { uint8_t enc, fatal, ignore_bom;` |
| `tcd_encoding` | enum | `include/text_codec.h:15` | `` |
| `tcd_name` | function | `include/text_codec.h:29` | `const char *tcd_name(tcd_encoding e);` |
| `tcd_scrub` | function | `include/text_codec.h:36` | `void tcd_scrub(char *utf8, size_t n);` |
| `tcd_state` | struct | `include/text_codec.h:19` | `` |
| `tcd_status` | enum | `include/text_codec.h:16` | `` |
| `FREEDOM_TEXT_SELECT_H` | macro | `include/text_select.h:6` | `#define FREEDOM_TEXT_SELECT_H` |
| `TXS_NONE` | macro | `include/text_select.h:14` | `#define TXS_NONE` |
| `TXS_REBASE_MAX` | macro | `include/text_select.h:15` | `#define TXS_REBASE_MAX` |
| `focus` | type_alias | `include/text_select.h:28` | `typedef struct txs_sel { txs_pos anchor, focus;` |
| `h` | type_alias | `include/text_select.h:32` | `typedef struct txs_piece { double x, y, w, h;` |
| `off` | type_alias | `include/text_select.h:26` | `typedef struct txs_pos { size_t block, off;` |
| `txs_all` | function | `include/text_select.h:50` | `int txs_all(const txs_block *b, size_t n, txs_pos *s, txs_pos *e);` |
| `txs_block` | struct | `include/text_select.h:18` | `` |
| `txs_cmp` | function | `include/text_select.h:39` | `int txs_cmp(txs_pos a, txs_pos b);` |
| `txs_nearest` | function | `include/text_select.h:45` | `size_t txs_nearest(const txs_piece *p, size_t n, double x, double y);` |
| `txs_order` | function | `include/text_select.h:42` | `int txs_order(const txs_sel *sel, txs_pos *s, txs_pos *e);` |
| `txs_para` | function | `include/text_select.h:49` | `int txs_para(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e);` |
| `txs_piece` | struct | `include/text_select.h:32` | `` |
| `txs_pos` | struct | `include/text_select.h:27` | `` |
| `txs_rebase` | function | `include/text_select.h:57` | `int txs_rebase(const txs_block *b, size_t n, const char *want, size_t wlen, long node, txs_pos *s, txs_pos *e);` |
| `txs_sel` | struct | `include/text_select.h:28` | `` |
| `txs_text` | function | `include/text_select.h:53` | `size_t txs_text(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *out, size_t cap);` |
| `txs_word` | function | `include/text_select.h:48` | `int txs_word(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e);` |
| `FREEDOM_TEXT_SHAPE_H` | macro | `include/text_shape.h:19` | `#define FREEDOM_TEXT_SHAPE_H` |
| `TSH_COVER_EMOJI` | macro | `include/text_shape.h:154` | `#define TSH_COVER_EMOJI` |
| `TSH_FAMILY_MAX` | macro | `include/text_shape.h:48` | `#define TSH_FAMILY_MAX` |
| `TSH_LOCAL_FAMILIES` | macro | `include/text_shape.h:47` | `#define TSH_LOCAL_FAMILIES` |
| `TSH_LOCAL_LISTS` | macro | `include/text_shape.h:46` | `#define TSH_LOCAL_LISTS` |
| `TSH_MAX_GLYPHS` | macro | `include/text_shape.h:77` | `#define TSH_MAX_GLYPHS` |
| `TSH_MAX_TEXT` | macro | `include/text_shape.h:78` | `#define TSH_MAX_TEXT` |
| `content` | function | `include/text_shape.h:11` | `* TEXT is hostile remote content (sanitised UTF-8) and is fuzzed (make fuzz-tsh);` |
| `end` | type_alias | `include/text_shape.h:149` | `typedef struct tsh_run { size_t start, end;` |
| `family` | type_alias | `include/text_shape.h:33` | `typedef struct tsh_font { int family;` |
| `form` | function | `include/text_shape.h:153` | `* form (spec/text_shape.md 8b). */ #define TSH_COVER_EMOJI 0x80000000u /* Splits [text,len) into maximal runs of one...` |
| `origin` | function | `include/text_shape.h:92` | `* glyphs are written with positions relative to origin (0,0) on the baseline, * and *out_adv holds the total pen...` |
| `tsh_face` | function | `include/text_shape.h:144` | `cairo_font_face_t *tsh_face(const tsh_font *f);` |
| `tsh_face_generation` | function | `include/text_shape.h:126` | `unsigned tsh_face_generation(void);` |
| `tsh_family_is_generic` | function | `include/text_shape.h:52` | `int tsh_family_is_generic(const char *name);` |
| `tsh_font` | struct | `include/text_shape.h:33` | `` |
| `tsh_local_handle` | function | `include/text_shape.h:75` | `int tsh_local_handle(const char *list);` |
| `tsh_measure` | function | `include/text_shape.h:101` | `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len);` |
| `tsh_pick_family` | function | `include/text_shape.h:68` | `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong, size_t n, int...` |
| `tsh_ready` | function | `include/text_shape.h:89` | `int tsh_ready(void);` |
| `tsh_run` | struct | `include/text_shape.h:149` | `` |
| `tsh_shutdown` | function | `include/text_shape.h:164` | `void tsh_shutdown(void);` |
| `tsh_status` | enum | `include/text_shape.h:80` | `` |
| `tsh_webfont_clear` | function | `include/text_shape.h:130` | `void tsh_webfont_clear(void);` |
| `tsh_webfont_register` | function | `include/text_shape.h:114` | `int tsh_webfont_register(const char *name, const unsigned char *bytes, size_t nbytes, int bold, int italic);` |
| `tsh_webfont_register_weight` | function | `include/text_shape.h:119` | `int tsh_webfont_register_weight(const char *name, const unsigned char *bytes, size_t nbytes, int bold, int italic...` |
| `tsh_webset` | type_alias | `include/text_shape.h:134` | `typedef struct tsh_webset tsh_webset;` |
| `tsh_webset_free` | function | `include/text_shape.h:137` | `void tsh_webset_free(tsh_webset *s);` |
| `tsh_webset_new` | function | `include/text_shape.h:135` | `tsh_webset *tsh_webset_new(void);` |
| `tsh_webset_use` | function | `include/text_shape.h:136` | `tsh_webset *tsh_webset_use(tsh_webset *s);` |
| `wins` | function | `include/text_shape.h:58` | `* the first name the resolver accepts wins (returns 1, family in out). Pure: the * resolver is injected (fontconfig...` |
| `FREEDOM_TEXTFIELD_H` | macro | `include/textfield.h:8` | `#define FREEDOM_TEXTFIELD_H` |
| `TF_MAX` | macro | `include/textfield.h:16` | `#define TF_MAX` |
| `TF_UNDO_MAX` | macro | `include/textfield.h:17` | `#define TF_UNDO_MAX` |
| `tf_backspace` | function | `include/textfield.h:53` | `void tf_backspace(tf_field *f);` |
| `tf_clear` | function | `include/textfield.h:46` | `void tf_clear(tf_field *f);` |
| `tf_cursor` | function | `include/textfield.h:76` | `size_t tf_cursor(const tf_field *f);` |
| `tf_delete` | function | `include/textfield.h:54` | `void tf_delete(tf_field *f);` |
| `tf_edge` | function | `include/textfield.h:60` | `void tf_edge(tf_field *f, int dir, int extend);` |
| `tf_end` | function | `include/textfield.h:63` | `void tf_end(tf_field *f);` |
| `tf_field` | struct | `include/textfield.h:22` | `` |
| `tf_free` | function | `include/textfield.h:41` | `void tf_free(tf_field *f);` |
| `tf_history` | struct | `include/textfield.h:19` | `` |
| `tf_home` | function | `include/textfield.h:62` | `void tf_home(tf_field *f);` |
| `tf_init` | function | `include/textfield.h:40` | `void tf_init(tf_field *f);` |
| `tf_len` | function | `include/textfield.h:75` | `size_t tf_len(const tf_field *f);` |
| `tf_move` | function | `include/textfield.h:57` | `void tf_move(tf_field *f, long delta);` |
| `tf_pick_word` | function | `include/textfield.h:65` | `void tf_pick_word(tf_field *f, size_t pos);` |
| `tf_redo` | function | `include/textfield.h:72` | `int tf_redo(tf_field *f);` |
| `tf_select_all` | function | `include/textfield.h:64` | `void tf_select_all(tf_field *f);` |
| `tf_selection` | function | `include/textfield.h:68` | `int tf_selection(const tf_field *f, size_t *a, size_t *b);` |
| `tf_status` | enum | `include/textfield.h:33` | `` |
| `tf_step` | function | `include/textfield.h:58` | `void tf_step(tf_field *f, long delta, int extend);` |
| `tf_take` | function | `include/textfield.h:42` | `void tf_take(tf_field *dst, tf_field *src);` |
| `tf_text` | function | `include/textfield.h:74` | `const char *tf_text(const tf_field *f);` |
| `tf_to` | function | `include/textfield.h:61` | `void tf_to(tf_field *f, size_t pos, int extend);` |
| `tf_undo` | function | `include/textfield.h:71` | `int tf_undo(tf_field *f);` |
| `tf_word` | function | `include/textfield.h:59` | `void tf_word(tf_field *f, int dir, int extend);` |
| `FREEDOM_TLS_IMPERSONATE_H` | macro | `include/tls_impersonate.h:2` | `#define FREEDOM_TLS_IMPERSONATE_H` |
| `TI_MAGIC` | macro | `include/tls_impersonate.h:60` | `#define TI_MAGIC` |
| `TI_MAX_BODY` | macro | `include/tls_impersonate.h:64` | `#define TI_MAX_BODY` |
| `TI_MAX_CHAIN` | macro | `include/tls_impersonate.h:67` | `#define TI_MAX_CHAIN` |
| `TI_MAX_GROUP` | macro | `include/tls_impersonate.h:68` | `#define TI_MAX_GROUP` |
| `TI_MAX_HEADERS` | macro | `include/tls_impersonate.h:63` | `#define TI_MAX_HEADERS` |
| `TI_MAX_METHOD` | macro | `include/tls_impersonate.h:62` | `#define TI_MAX_METHOD` |
| `TI_MAX_RESP_BODY` | macro | `include/tls_impersonate.h:66` | `#define TI_MAX_RESP_BODY` |
| `TI_MAX_RESP_HDR` | macro | `include/tls_impersonate.h:65` | `#define TI_MAX_RESP_HDR` |
| `TI_MAX_URL` | macro | `include/tls_impersonate.h:61` | `#define TI_MAX_URL` |
| `chain` | function | `include/tls_impersonate.h:32` | `* * The response carries the peer certificate chain (DER) and the negotiated group so * the TRUSTED PARENT...` |
| `path` | function | `include/tls_impersonate.h:26` | `* Zero Knowledge path (PQ-hybrid, VERIFYPEER). * * 2. ti_encode_x / ti_decode_x — the length-prefixed, fail-closed...` |
| `status` | type_alias | `include/tls_impersonate.h:82` | `typedef struct ti_resp { long status;` |
| `success` | function | `include/tls_impersonate.h:97` | `* ti_decode_* returns 0 on success (out fully populated), <0 on any malformed, * truncated or over-cap input (out...` |
| `ti_decode_req` | function | `include/tls_impersonate.h:101` | `int ti_decode_req(const uint8_t *in, size_t len, ti_req *out);` |
| `ti_decode_resp` | function | `include/tls_impersonate.h:105` | `int ti_decode_resp(const uint8_t *in, size_t len, ti_resp *out);` |
| `ti_encode_resp` | function | `include/tls_impersonate.h:104` | `size_t ti_encode_resp(const ti_resp *r, uint8_t *out, size_t out_cap);` |
| `ti_profile` | enum | `include/tls_impersonate.h:41` | `` |
| `ti_req` | struct | `include/tls_impersonate.h:72` | `` |
| `ti_req_free` | function | `include/tls_impersonate.h:102` | `void ti_req_free(ti_req *r);` |
| `ti_resp` | struct | `include/tls_impersonate.h:82` | `` |
| `ti_resp_free` | function | `include/tls_impersonate.h:106` | `void ti_resp_free(ti_resp *r);` |
| `ti_should_impersonate` | function | `include/tls_impersonate.h:56` | `int ti_should_impersonate(int host_in_allowlist, int host_js_enabled, int user_opt_in);` |
| `FREEDOM_UI_H` | macro | `include/ui.h:2` | `#define FREEDOM_UI_H` |
| `available` | function | `include/ui.h:91` | `* cheapest artifact to inspect a render where no display is available (CI, an AI * agent): export, then read the PNG...` |
| `disk` | function | `include/ui.h:118` | `* images are read from disk (confined to the document directory by render_doc). * top_url is the page origin (https...` |
| `fh_host` | struct | `include/ui.h:131` | `` |
| `images` | function | `include/ui.h:120` | `* fetcher loads no images (placeholders, as before). Any image that fails falls back * to its placeholder...` |
| `jg_table` | struct | `include/ui.h:100` | `` |
| `offset` | type_alias | `include/ui.h:30` | `typedef struct ui_line { size_t offset;` |
| `out` | function | `include/ui.h:103` | `* ui_render_png does and fills *out (jg_init'ed by the caller) with one rect per * element in document coordinates...` |
| `placeholders` | function | `include/ui.h:113` | `* above always draw image placeholders (no worker to decode hostile bytes);` |
| `rd_doc` | struct | `include/ui.h:74` | `` |
| `shortcut` | function | `include/ui.h:71` | `* from a keyboard shortcut (Ctrl+Shift+E only relaxes a weak-but-valid certificate). */ void...` |
| `space` | function | `include/ui.h:44` | `* Breaks at the last fitting space (the break space is consumed), hard-breaks * words longer than max_cols, and...` |
| `tab` | struct | `include/ui.h:110` | `` |
| `ui_clamp_scroll` | function | `include/ui.h:55` | `size_t ui_clamp_scroll(size_t desired, size_t total_lines, size_t viewport_lines);` |
| `ui_layout` | struct | `include/ui.h:35` | `` |
| `ui_layout_free` | function | `include/ui.h:52` | `void ui_layout_free(ui_layout *lay);` |
| `ui_line` | struct | `include/ui.h:30` | `` |
| `ui_persisted_prefs` | function | `include/ui.h:162` | `int ui_persisted_prefs(prefs_state *out);` |
| `ui_render_viewport_w` | function | `include/ui.h:157` | `int ui_render_viewport_w(void);` |
| `ui_status` | enum | `include/ui.h:20` | `` |
| `FREEDOM_URL_H` | macro | `include/url.h:2` | `#define FREEDOM_URL_H` |
| `URL_ERR_NOT_HTTPS` | function | `include/url.h:131` | `* URL_ERR_NOT_HTTPS (out untouched);` |
| `URL_MAX_LEN` | macro | `include/url.h:30` | `#define URL_MAX_LEN` |
| `URL_SEARCH_ENDPOINT` | macro | `include/url.h:76` | `#define URL_SEARCH_ENDPOINT` |
| `none` | function | `include/url.h:232` | `* that URL has none (Fetch 4.4). 1 = redirected, 0 = the requested document, -1 = unknown or does not * fit (*out is...` |
| `password` | function | `include/url.h:182` | `* username and password (owned, must be freed) into *username_out and * *password_out, and returns URL_OK. When...` |
| `path` | function | `include/url.h:137` | `* absolute path ("file:///..."). NULL => 0. */ int url_is_file(const char *s);` |
| `url` | function | `include/url.h:148` | `* Every field ALIASES the input url (not owned, valid while url is alive);` |
| `url_authority_len` | function | `include/url.h:51` | `size_t url_authority_len(const char *url);` |
| `url_file_path` | function | `include/url.h:143` | `const char *url_file_path(const char *s);` |
| `url_has_scheme` | function | `include/url.h:46` | `int url_has_scheme(const char *s);` |
| `url_is_extension` | function | `include/url.h:206` | `int url_is_extension(const char *s);` |
| `url_is_https` | function | `include/url.h:42` | `int url_is_https(const char *s);` |
| `url_omni_kind` | enum | `include/url.h:78` | `` |
| `url_parts` | struct | `include/url.h:151` | `` |
| `url_search_endpoint` | function | `include/url.h:117` | `const char *url_search_endpoint(url_search_engine e);` |
| `url_search_engine` | enum | `include/url.h:101` | `` |
| `url_search_engine_host` | function | `include/url.h:119` | `const char *url_search_engine_host(url_search_engine e);` |
| `url_search_engine_name` | function | `include/url.h:118` | `const char *url_search_engine_name(url_search_engine e);` |
| `url_split` | function | `include/url.h:176` | `* it for a network or storage decision: those take url_split (https-only). */ url_status url_split_location(const...` |
| `url_status` | enum | `include/url.h:32` | `` |
| `FREEDOM_URL_CLEAN_H` | macro | `include/url_clean.h:2` | `#define FREEDOM_URL_CLEAN_H` |
| `ucl_strip` | function | `include/url_clean.h:13` | `int ucl_strip(const char *url, char *out, size_t cap);` |
| `FREEDOM_URL_WHATWG_H` | macro | `include/url_whatwg.h:6` | `#define FREEDOM_URL_WHATWG_H` |
| `UW_MAX_LEN` | macro | `include/url_whatwg.h:14` | `#define UW_MAX_LEN` |
| `part` | type_alias | `include/url_whatwg.h:26` | `typedef struct uw_url { uw_span part[UW_N];` |
| `setter` | function | `include/url_whatwg.h:32` | `* UW_ORIGIN has no setter (UW_ERR_INVALID). */ uw_status uw_set(uw_url *u, uw_part part, const char *value, size_t...` |
| `uw_free` | function | `include/url_whatwg.h:36` | `void uw_free(uw_url *u);` |
| `uw_part` | enum | `include/url_whatwg.h:18` | `` |
| `uw_span` | struct | `include/url_whatwg.h:23` | `` |
| `uw_status` | enum | `include/url_whatwg.h:16` | `` |
| `uw_url` | struct | `include/url_whatwg.h:26` | `` |
| `FREEDOM_UTF8_STEP_H` | macro | `include/utf8_step.h:2` | `#define FREEDOM_UTF8_STEP_H` |
| `U8_MAX` | macro | `include/utf8_step.h:19` | `#define U8_MAX` |
| `u8_decode` | function | `include/utf8_step.h:42` | `static inline size_t u8_decode(const char *s, size_t n, uint32_t *cp)` |
| `u8_is_bidi` | function | `include/utf8_step.h:60` | `static inline int u8_is_bidi(uint32_t c)` |
| `u8_is_hidden` | function | `include/utf8_step.h:67` | `static inline int u8_is_hidden(uint32_t c)` |
| `u8_label` | function | `include/utf8_step.h:77` | `static inline size_t u8_label(const char *src, char *dst, size_t cap, int *cut)` |
| `u8_next` | function | `include/utf8_step.h:32` | `static inline size_t u8_next(const char *s, size_t len, size_t pos)` |
| `u8_prev` | function | `include/utf8_step.h:24` | `static inline size_t u8_prev(const char *s, size_t pos)` |
| `UTIL_H` | macro | `include/util.h:5` | `#define UTIL_H` |
| `fnv1a` | function | `include/util.h:67` | `static inline uint64_t fnv1a(const char *s, size_t n)` |
| `mem_contains_ci` | function | `include/util.h:43` | `static inline int mem_contains_ci(const void *hay, size_t hlen, const char *needle)` |
| `read_full` | function | `include/util.h:26` | `static inline int read_full(int fd, void *buf, size_t n)` |
| `utf8_seq_len` | function | `include/util.h:57` | `static inline size_t utf8_seq_len(unsigned char c)` |
| `write_full` | function | `include/util.h:15` | `static inline int write_full(int fd, const void *buf, size_t n)` |
| `FREEDOM_VIDEO_CONTROLS_H` | macro | `include/video_controls.h:2` | `#define FREEDOM_VIDEO_CONTROLS_H` |
| `VCL_AUDIO_H` | macro | `include/video_controls.h:22` | `#define VCL_AUDIO_H` |
| `VCL_AUDIO_MIN_H` | macro | `include/video_controls.h:23` | `#define VCL_AUDIO_MIN_H` |
| `VCL_AUDIO_W` | macro | `include/video_controls.h:21` | `#define VCL_AUDIO_W` |
| `VCL_BAR_H` | macro | `include/video_controls.h:18` | `#define VCL_BAR_H` |
| `VCL_MAX_SEGMENT_S` | macro | `include/video_controls.h:29` | `#define VCL_MAX_SEGMENT_S` |
| `VCL_MIN_H` | macro | `include/video_controls.h:20` | `#define VCL_MIN_H` |
| `VCL_MIN_W` | macro | `include/video_controls.h:19` | `#define VCL_MIN_W` |
| `VCL_PAD` | macro | `include/video_controls.h:24` | `#define VCL_PAD` |
| `VCL_SEEK_STEP_S` | macro | `include/video_controls.h:30` | `#define VCL_SEEK_STEP_S` |
| `VCL_TEXT_W` | macro | `include/video_controls.h:25` | `#define VCL_TEXT_W` |
| `VCL_TRACK_H` | macro | `include/video_controls.h:26` | `#define VCL_TRACK_H` |
| `VCL_TRACK_MIN` | macro | `include/video_controls.h:27` | `#define VCL_TRACK_MIN` |
| `VCL_VOLUME_W` | macro | `include/video_controls.h:28` | `#define VCL_VOLUME_W` |
| `bar` | type_alias | `include/video_controls.h:33` | `typedef struct vcl_geom { vcl_rect bar;` |
| `frac` | function | `include/video_controls.h:69` | `* *frac (may be NULL) receives the place for VCL_HIT_SEEK and VCL_HIT_VOLUME, else 0. */ vcl_hit_kind vcl_hit(const...` |
| `h` | type_alias | `include/video_controls.h:31` | `typedef struct vcl_rect { double x, y, w, h;` |
| `start` | function | `include/video_controls.h:80` | `* in *start (may be NULL). NULL/empty playlist => 0 and *start = 0. */ size_t vcl_segment_at(const hls_playlist *pl...` |
| `vcl_add_buttons` | function | `include/video_controls.h:66` | `void vcl_add_buttons(vcl_geom *g, int sound, int full);` |
| `vcl_clamp_frac` | function | `include/video_controls.h:90` | `double vcl_clamp_frac(double f);` |
| `vcl_format_time` | function | `include/video_controls.h:94` | `size_t vcl_format_time(double seconds, char *buf, size_t cap);` |
| `vcl_geom` | struct | `include/video_controls.h:34` | `` |
| `vcl_hit_kind` | enum | `include/video_controls.h:46` | `` |
| `vcl_layout` | function | `include/video_controls.h:58` | `int vcl_layout(double x, double y, double w, double h, vcl_geom *g);` |
| `vcl_layout_audio` | function | `include/video_controls.h:62` | `int vcl_layout_audio(double x, double y, double w, double h, vcl_geom *g);` |
| `vcl_position` | function | `include/video_controls.h:87` | `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total);` |
| `vcl_rect` | struct | `include/video_controls.h:32` | `` |
| `vcl_seg_duration` | function | `include/video_controls.h:74` | `double vcl_seg_duration(double d);` |
| `vcl_segment_start` | function | `include/video_controls.h:84` | `double vcl_segment_start(const hls_playlist *pl, size_t idx);` |
| `vcl_total` | function | `include/video_controls.h:77` | `double vcl_total(const hls_playlist *pl);` |
| `FREEDOM_VIDEO_PICK_H` | macro | `include/video_pick.h:2` | `#define FREEDOM_VIDEO_PICK_H` |
| `page` | function | `include/video_pick.h:21` | `* click belongs to the page (spec/mse.md). */ int vpk_own_player(const pv_view *v);` |
| `vpk_first_video` | function | `include/video_pick.h:18` | `const char *vpk_first_video(const pv_view *v);` |
| `vpk_for_frame` | function | `include/video_pick.h:27` | `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video);` |
| `vpk_playable` | function | `include/video_pick.h:15` | `int vpk_playable(const char *src);` |
| `FREEDOM_VIDEO_SCAN_H` | macro | `include/video_scan.h:2` | `#define FREEDOM_VIDEO_SCAN_H` |
| `VSC_URL_MAX` | macro | `include/video_scan.h:10` | `#define VSC_URL_MAX` |
| `vsc_document` | function | `include/video_scan.h:15` | `int vsc_document(const char *body, size_t blen, char *out, size_t outsz);` |
| `FREEDOM_VIEW_CHECK_H` | macro | `include/view_check.h:2` | `#define FREEDOM_VIEW_CHECK_H` |
| `vck_links` | function | `include/view_check.h:18` | `int vck_links(pv_view *v);` |
| `FREEDOM_WA_DSP_H` | macro | `include/wa_dsp.h:2` | `#define FREEDOM_WA_DSP_H` |
| `WAD_PI` | macro | `include/wa_dsp.h:15` | `#define WAD_PI` |
| `wad_atan2` | function | `include/wa_dsp.h:19` | `double wad_atan2(double y, double x);` |
| `wad_biquad` | function | `include/wa_dsp.h:30` | `void wad_biquad(int type, double f, double q, double gain_db, double c[5]);` |
| `wad_cos` | function | `include/wa_dsp.h:18` | `double wad_cos(double x);` |
| `wad_exp` | function | `include/wa_dsp.h:23` | `double wad_exp(double x);` |
| `wad_exp2` | function | `include/wa_dsp.h:20` | `double wad_exp2(double x);` |
| `wad_fft` | function | `include/wa_dsp.h:27` | `void wad_fft(float *re, float *im, size_t n, const float *tw, int inverse);` |
| `wad_log2` | function | `include/wa_dsp.h:21` | `double wad_log2(double x);` |
| `wad_pow` | function | `include/wa_dsp.h:22` | `double wad_pow(double a, double b);` |
| `wad_resample` | function | `include/wa_dsp.h:34` | `int wad_resample(const float *in, size_t n, double from, float *out, size_t m, double to);` |
| `wad_resampled` | function | `include/wa_dsp.h:33` | `size_t wad_resampled(size_t n, double from, double to);` |
| `wad_sin` | function | `include/wa_dsp.h:17` | `double wad_sin(double x);` |
| `wad_twiddle` | function | `include/wa_dsp.h:26` | `void wad_twiddle(float *tw, size_t n);` |
| `FREEDOM_WAMR_GLUE_H` | macro | `include/wamr_glue.h:2` | `#define FREEDOM_WAMR_GLUE_H` |
| `wasm_engine_t` | struct | `include/wamr_glue.h:18` | `` |
| `wasm_instance_t` | struct | `include/wamr_glue.h:17` | `` |
| `wg_engine_new` | function | `include/wamr_glue.h:24` | `struct wasm_engine_t *wg_engine_new(size_t budget);` |
| `wg_heap_used` | function | `include/wamr_glue.h:27` | `size_t wg_heap_used(void);` |
| `wg_memory` | function | `include/wamr_glue.h:34` | `int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size);` |
| `wg_memory_grow` | function | `include/wamr_glue.h:38` | `int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta);` |
| `wg_prime_stack` | function | `include/wamr_glue.h:42` | `void wg_prime_stack(void);` |
| `wg_quiet` | function | `include/wamr_glue.h:45` | `void wg_quiet(void);` |
| `wg_set_budget` | function | `include/wamr_glue.h:30` | `int wg_set_budget(struct wasm_instance_t *inst, int instructions);` |
| `FREEDOM_WEB_AUDIO_H` | macro | `include/web_audio.h:2` | `#define FREEDOM_WEB_AUDIO_H` |
| `WAU_MAX_CH` | macro | `include/web_audio.h:19` | `#define WAU_MAX_CH` |
| `WAU_MAX_CONNS` | macro | `include/web_audio.h:21` | `#define WAU_MAX_CONNS` |
| `WAU_MAX_DELAY_S` | macro | `include/web_audio.h:23` | `#define WAU_MAX_DELAY_S` |
| `WAU_MAX_EVENTS` | macro | `include/web_audio.h:20` | `#define WAU_MAX_EVENTS` |
| `WAU_MAX_NODES` | macro | `include/web_audio.h:18` | `#define WAU_MAX_NODES` |
| `WAU_MAX_PARAMS` | macro | `include/web_audio.h:37` | `#define WAU_MAX_PARAMS` |
| `WAU_MAX_RATE` | macro | `include/web_audio.h:25` | `#define WAU_MAX_RATE` |
| `WAU_MAX_SAMPLES` | macro | `include/web_audio.h:22` | `#define WAU_MAX_SAMPLES` |
| `WAU_MIN_RATE` | macro | `include/web_audio.h:24` | `#define WAU_MIN_RATE` |
| `WAU_QUANTUM` | macro | `include/web_audio.h:17` | `#define WAU_QUANTUM` |
| `wau_analyse` | function | `include/web_audio.h:96` | `int wau_analyse(wau_ctx *c, int id, int what, float *out, size_t n);` |
| `wau_connect` | function | `include/web_audio.h:65` | `int wau_connect(wau_ctx *c, int src, int out, int dst, int in);` |
| `wau_connect_param` | function | `include/web_audio.h:66` | `int wau_connect_param(wau_ctx *c, int src, int out, int dst, int param);` |
| `wau_ctx` | type_alias | `include/web_audio.h:54` | `typedef struct wau_ctx wau_ctx;` |
| `wau_data` | function | `include/web_audio.h:82` | `int wau_data(wau_ctx *c, int id, const float *const *plane, int ch, size_t n, double rate);` |
| `wau_disconnect` | function | `include/web_audio.h:69` | `int wau_disconnect(wau_ctx *c, int src, int out, int dst, int in, int param);` |
| `wau_ended` | function | `include/web_audio.h:93` | `int wau_ended(wau_ctx *c);` |
| `wau_event` | enum | `include/web_audio.h:53` | `` |
| `wau_free` | function | `include/web_audio.h:59` | `void wau_free(wau_ctx *c);` |
| `wau_iir` | function | `include/web_audio.h:85` | `int wau_iir(wau_ctx *c, int id, const double *ff, int nff, const double *fb, int nfb);` |
| `wau_key` | enum | `include/web_audio.h:39` | `` |
| `wau_kind` | enum | `include/web_audio.h:27` | `` |
| `wau_new` | function | `include/web_audio.h:58` | `wau_ctx *wau_new(double rate, int ch);` |
| `wau_node` | function | `include/web_audio.h:64` | `int wau_node(wau_ctx *c, wau_kind k, int n, double x);` |
| `wau_param_cancel` | function | `include/web_audio.h:77` | `int wau_param_cancel(wau_ctx *c, int id, int p, double t, int hold);` |
| `wau_param_event` | function | `include/web_audio.h:76` | `int wau_param_event(wau_ctx *c, int id, int p, wau_event e, double v, double t, double x, const float *curve, size_t n);` |
| `wau_param_get` | function | `include/web_audio.h:74` | `double wau_param_get(const wau_ctx *c, int id, int p);` |
| `wau_param_krate` | function | `include/web_audio.h:75` | `int wau_param_krate(wau_ctx *c, int id, int p, int on);` |
| `wau_param_set` | function | `include/web_audio.h:73` | `int wau_param_set(wau_ctx *c, int id, int p, double v);` |
| `wau_reduction` | function | `include/web_audio.h:97` | `double wau_reduction(const wau_ctx *c, int id);` |
| `wau_render` | function | `include/web_audio.h:91` | `int wau_render(wau_ctx *c, float *const *out, size_t quanta);` |
| `wau_response` | function | `include/web_audio.h:98` | `int wau_response(const wau_ctx *c, int id, const float *hz, float *mag, float *phase, size_t n);` |
| `wau_script_due` | function | `include/web_audio.h:100` | `int wau_script_due(const wau_ctx *c, int id);` |
| `wau_script_swap` | function | `include/web_audio.h:101` | `int wau_script_swap(wau_ctx *c, int id, float *in, const float *out);` |
| `wau_set` | function | `include/web_audio.h:70` | `int wau_set(wau_ctx *c, int id, wau_key k, double v);` |
| `wau_share` | function | `include/web_audio.h:83` | `int wau_share(wau_ctx *c, int dst, int src);` |
| `wau_start` | function | `include/web_audio.h:87` | `int wau_start(wau_ctx *c, int id, double when, double offset, double duration);` |
| `wau_stop` | function | `include/web_audio.h:88` | `int wau_stop(wau_ctx *c, int id, double when);` |
| `wau_time` | function | `include/web_audio.h:60` | `double wau_time(const wau_ctx *c);` |
| `FREEDOM_WEB_REQUEST_H` | macro | `include/web_request.h:2` | `#define FREEDOM_WEB_REQUEST_H` |
| `WR_MAX_EXTS` | macro | `include/web_request.h:17` | `#define WR_MAX_EXTS` |
| `WR_MAX_FILTERS` | macro | `include/web_request.h:22` | `#define WR_MAX_FILTERS` |
| `WR_MAX_HEADERS` | macro | `include/web_request.h:20` | `#define WR_MAX_HEADERS` |
| `WR_MAX_LISTENERS` | macro | `include/web_request.h:18` | `#define WR_MAX_LISTENERS` |
| `WR_MAX_REDIRECTS` | macro | `include/web_request.h:23` | `#define WR_MAX_REDIRECTS` |
| `WR_MAX_URL` | macro | `include/web_request.h:21` | `#define WR_MAX_URL` |
| `WR_MAX_URLS` | macro | `include/web_request.h:19` | `#define WR_MAX_URLS` |
| `from` | function | `include/web_request.h:84` | `* permissions cover where it came from (r->url) and who asked. Forgets the request either way. */ int...` |
| `url` | function | `include/web_request.h:74` | `* goes to url (cap bytes);` |
| `wr_answer_headers` | function | `include/web_request.h:81` | `int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block, size_t cap);` |
| `wr_answer_id` | function | `include/web_request.h:71` | `int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen);` |
| `wr_ext_gone` | function | `include/web_request.h:63` | `void wr_ext_gone(wr_state *s, uint16_t ext);` |
| `wr_filter_piece` | function | `include/web_request.h:88` | `int wr_filter_piece(const char *data, size_t len, uint64_t *ask, int *last, const char **b64, size_t *blen);` |
| `wr_free` | function | `include/web_request.h:49` | `void wr_free(wr_state *s);` |
| `wr_may_block` | function | `include/web_request.h:56` | `int wr_may_block(const wr_state *s, uint16_t ext);` |
| `wr_message` | function | `include/web_request.h:60` | `int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len);` |
| `wr_new` | function | `include/web_request.h:48` | `wr_state *wr_new(void);` |
| `wr_question` | function | `include/web_request.h:67` | `char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask, int *blocking...` |
| `wr_request` | struct | `include/web_request.h:32` | `` |
| `wr_set_ext` | function | `include/web_request.h:53` | `int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len);` |
| `wr_state` | type_alias | `include/web_request.h:29` | `typedef struct wr_state wr_state;` |
| `wr_type_name` | function | `include/web_request.h:91` | `const char *wr_type_name(int dest);` |
| `FREEDOM_WEB_STORAGE_H` | macro | `include/web_storage.h:2` | `#define FREEDOM_WEB_STORAGE_H` |
| `WST_MAX_KEYS` | macro | `include/web_storage.h:19` | `#define WST_MAX_KEYS` |
| `WST_MAX_ORIGINS` | macro | `include/web_storage.h:18` | `#define WST_MAX_ORIGINS` |
| `WST_ORIGIN_MAX` | macro | `include/web_storage.h:21` | `#define WST_ORIGIN_MAX` |
| `WST_QUOTA` | macro | `include/web_storage.h:20` | `#define WST_QUOTA` |
| `full` | function | `include/web_storage.h:49` | `* validating it in full (wst_decode_check). Returns 0, or -1 when invalid (fn is then * never called). The one...` |
| `wst_area` | enum | `include/web_storage.h:24` | `` |
| `wst_copy_scope` | function | `include/web_storage.h:71` | `void wst_copy_scope(wst_db *db, uint32_t from, uint32_t to);` |
| `wst_db` | type_alias | `include/web_storage.h:25` | `typedef struct wst_db wst_db;` |
| `wst_decode_check` | function | `include/web_storage.h:41` | `int wst_decode_check(const char *blob, size_t len);` |
| `wst_drop_scope` | function | `include/web_storage.h:67` | `void wst_drop_scope(wst_db *db, uint32_t scope);` |
| `wst_encode` | function | `include/web_storage.h:37` | `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len);` |
| `wst_free` | function | `include/web_storage.h:32` | `void wst_free(wst_db *db);` |
| `wst_new` | function | `include/web_storage.h:29` | `wst_db *wst_new(void);` |
| `wst_origin_bytes` | function | `include/web_storage.h:74` | `size_t wst_origin_bytes(const wst_db *db, const char *origin);` |
| `wst_replace` | function | `include/web_storage.h:46` | `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len);` |
| `wst_scoped` | function | `include/web_storage.h:64` | `int wst_scoped(uint32_t scope, const char *origin, char *out, size_t cap);` |
| `CWS_ID_LEN` | macro | `include/web_store.h:17` | `#define CWS_ID_LEN` |
| `CWS_MAX_PROOFS` | macro | `include/web_store.h:19` | `#define CWS_MAX_PROOFS` |
| `CWS_URL_MAX` | macro | `include/web_store.h:18` | `#define CWS_URL_MAX` |

Next: [SYMBOLS_p15.md](SYMBOLS_p15.md)
