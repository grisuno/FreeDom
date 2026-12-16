# Subsystem: src (page 13 of 14)
Previous: [KB_src_p12.md](KB_src_p12.md)

## src/tab_internal.h
- Doc: tab_iobuf: Batched pipe I/O for the view codec. write_view/read_view move one int32 block and...
- Layer: utility
- Language: h
- Symbols:
  - `tab_iobuf` (struct, line 66)
  - `css_text` (struct, line 184)
  - `child_state` (struct, line 190)
  - `net_reply` (struct, line 268)
  - `tab` (struct, line 280)
  - `tab_net_fn` (struct, line 360)
  - `tab_spawned` (struct, line 351)
  - `fd` (type_alias, line 66) `typedef struct tab_iobuf { int fd;`
  - `status` (type_alias, line 268) `typedef struct net_reply { int32_t status;`
  - `fn` (type_alias, line 360) `typedef struct tab_net_fn { tab_fetch_fn fn;`
  - `unchanged` (function, line 241) `* is unchanged (spec/sheet_cache.md);`
  - `load` (function, line 287) `* subresource requests this load (set per page: host in allow.conf AND js.conf);`
  - `tab_wflush` (function, line 369) `int tab_wflush(void);`
  - `tab_write_full` (function, line 370) `int tab_write_full(int fd, const void *buf, size_t n);`
  - `tab_read_full` (function, line 371) `int tab_read_full(int fd, void *buf, size_t n);`
  - `child_cq` (function, line 373) `pv_cq_src *child_cq(child_state *cs);`
  - `child_cq_geometry_changed` (function, line 374) `void child_cq_geometry_changed(child_state *cs);`
  - `child_sheets` (function, line 375) `shc_cache *child_sheets(child_state *cs);`
  - `child_reset_page` (function, line 376) `void child_reset_page(child_state *cs);`
  - `child_computed_style` (function, line 377) `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited);`
  - `child_computed` (function, line 379) `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);`
  - `child_fetch` (function, line 380) `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...`
  - `fd_write_io` (function, line 384) `int fd_write_io(void *c, void *buf, size_t n);`
  - `child_media_frames` (function, line 385) `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);`
  - `child_mse` (function, line 386) `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);`
  - `child_gl_exec` (function, line 387) `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);`
  - `child_net_drain` (function, line 388) `void child_net_drain(child_state *cs, int settle_ms);`
  - `child_start_parser_async` (function, line 389) `int child_start_parser_async(child_state *cs, const char *src);`
  - `prof_now_ms` (function, line 390) `double prof_now_ms(void);`
  - `prof_on` (function, line 391) `int prof_on(void);`
  - `prof_lap` (function, line 392) `void prof_lap(const char *what, double *t0);`
  - `child_prepare_js` (function, line 393) `void child_prepare_js(child_state *cs);`
  - `child_load` (function, line 394) `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);`
  - `write_view` (function, line 396) `int write_view(int wfd, const pv_view *v);`
  - `write_console` (function, line 397) `int write_console(int wfd, const fb_buffer *log);`
  - `budget_remaining_ms` (function, line 398) `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);`
  - `ctype_is_javascript` (function, line 399) `int ctype_is_javascript(const char *ctype);`
  - `ctype_is_css` (function, line 400) `int ctype_is_css(const char *ctype);`
  - `tab_url_resolve` (function, line 403) `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);`
  - `child_fetch_stylesheets` (function, line 404) `void child_fetch_stylesheets(child_state *cs);`
  - `child_links_install` (function, line 405) `int child_links_install(child_state *cs);`
  - `child_links_sync` (function, line 406) `void child_links_sync(child_state *cs);`
  - `child_links_free` (function, line 407) `void child_links_free(child_state *cs);`
  - `log_external_skip` (function, line 408) `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);`
  - `inject_video_into_view` (function, line 410) `void inject_video_into_view(child_state *cs, pv_view **vp);`
  - `data_script` (function, line 411) `char *data_script(const char *url, size_t *len);`
  - `write_history` (function, line 412) `int write_history(int wfd, child_state *cs);`
  - `child_scroll_margins` (function, line 413) `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);`
  - `write_scroll` (function, line 414) `int write_scroll(int wfd, child_state *cs);`
  - `child_handle_load` (function, line 415) `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...`
  - `write_ws` (function, line 419) `int write_ws(int wfd, child_state *cs);`
  - `write_storage` (function, line 420) `int write_storage(int wfd, child_state *cs);`
  - `write_opens` (function, line 421) `int write_opens(int wfd, child_state *cs);`
  - `child_next_timer_ms` (function, line 422) `int32_t child_next_timer_ms(child_state *cs);`
  - `child_attach_canvases` (function, line 423) `void child_attach_canvases(js_context *js, pv_view *v);`
  - `tab_worker_run` (function, line 424) `void tab_worker_run(int rfd, int wfd);`
  - `ignore_sigpipe` (function, line 425) `void ignore_sigpipe(void);`
  - `tab_refresh_alive` (function, line 426) `void tab_refresh_alive(tab *t);`
  - `read_field` (function, line 427) `int read_field(int fd, char **out, size_t *out_len);`
  - `read_view` (function, line 428) `int read_view(int fd, pv_view **out);`
  - `read_console` (function, line 429) `int read_console(int fd, fb_buffer *out);`
  - `write_op` (function, line 430) `int write_op(tab *t, uint8_t op);`
  - `tab_retire_batch` (function, line 433) `void tab_retire_batch(tab *t);`
  - `tab_subreq_permitted` (function, line 434) `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);`
  - `tab_write_reply` (function, line 435) `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...`
  - `tab_fetch_with` (function, line 437) `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...`
  - `tab_fetch_one` (function, line 440) `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...`
  - `tab_read_subreq_fields` (function, line 443) `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);`
  - `tab_op_budget_us` (function, line 445) `int64_t tab_op_budget_us(const tab *t);`
  - `tab_serve_subreq` (function, line 446) `int tab_serve_subreq(tab *t, int net_granted, int css_granted);`
  - `tab_net_fn_free` (function, line 447) `void tab_net_fn_free(void *p);`
  - `tab_batch_fill` (function, line 448) `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);`
  - `tl_rbuf` (variable, line 367) `extern _Thread_local tab_iobuf tl_rbuf;`
  - `tl_wbuf` (variable, line 368) `extern _Thread_local tab_iobuf tl_wbuf;`
  - `FREEDOM_TAB_INTERNAL_H` (macro, line 7) `#define FREEDOM_TAB_INTERNAL_H`
  - `TAB_IOBUF_BYTES` (macro, line 65) `#define TAB_IOBUF_BYTES`
  - `TAB_SCREEN_W` (macro, line 91) `#define TAB_SCREEN_W`
  - `TAB_SCREEN_H` (macro, line 92) `#define TAB_SCREEN_H`
  - `TAB_WIRE_HEAD_N` (macro, line 96) `#define TAB_WIRE_HEAD_N`
  - `TAB_WIRE_A_N` (macro, line 97) `#define TAB_WIRE_A_N`
  - `TAB_WIRE_B_N` (macro, line 98) `#define TAB_WIRE_B_N`
  - `TAB_WIRE_BOX_F_N` (macro, line 99) `#define TAB_WIRE_BOX_F_N`
  - `TAB_WIRE_GRID_N` (macro, line 100) `#define TAB_WIRE_GRID_N`
  - `TAB_MAX_RUNS` (macro, line 104) `#define TAB_MAX_RUNS`
  - `PV_MAX_CONTAINERS_WIRE` (macro, line 108) `#define PV_MAX_CONTAINERS_WIRE`
  - `TAB_MAX_URL` (macro, line 111) `#define TAB_MAX_URL`
  - `TAB_MAX_WS_MSG` (macro, line 125) `#define TAB_MAX_WS_MSG`
  - `TAB_MAX_STORAGE` (macro, line 129) `#define TAB_MAX_STORAGE`
  - `TAB_MAX_HIST_OPS` (macro, line 133) `#define TAB_MAX_HIST_OPS`
  - `TAB_MAX_HIST_BYTES` (macro, line 134) `#define TAB_MAX_HIST_BYTES`
  - `TAB_FRAME_OPENER_BIT` (macro, line 136) `#define TAB_FRAME_OPENER_BIT`
  - `TAB_NET_FRAMES_BIT` (macro, line 137) `#define TAB_NET_FRAMES_BIT`
  - `TAB_NET_WEBGL_BIT` (macro, line 138) `#define TAB_NET_WEBGL_BIT`
  - `TAB_MAX_OPEN_BYTES` (macro, line 139) `#define TAB_MAX_OPEN_BYTES`
  - `TAB_MAX_GEOM_WORDS` (macro, line 142) `#define TAB_MAX_GEOM_WORDS`
  - `TAB_MAX_ASYNC_PENDING` (macro, line 157) `#define TAB_MAX_ASYNC_PENDING`
  - `TAB_MAX_NET_ROUNDS` (macro, line 158) `#define TAB_MAX_NET_ROUNDS`
  - `TAB_ASYNC_THREADS` (macro, line 159) `#define TAB_ASYNC_THREADS`
  - `TAB_MAX_BATCH_BYTES` (macro, line 160) `#define TAB_MAX_BATCH_BYTES`
  - `TAB_MAX_SUBREQ` (macro, line 164) `#define TAB_MAX_SUBREQ`
  - `TAB_MAX_SUBRESOURCE` (macro, line 165) `#define TAB_MAX_SUBRESOURCE`
  - `TAB_MAX_JS_JOBS` (macro, line 166) `#define TAB_MAX_JS_JOBS`
  - `TAB_MAX_EXTERN_CSS` (macro, line 180) `#define TAB_MAX_EXTERN_CSS`
  - `TAB_CQ_REDERIVE_MAX` (macro, line 259) `#define TAB_CQ_REDERIVE_MAX`
  - `TAB_CANCEL_POLL_MS` (macro, line 363) `#define TAB_CANCEL_POLL_MS`
- Depends on: `include/anchor.h`, `include/anti_fp.h`, `include/box_tree.h`, `include/css.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_gradient.h`, `include/css_import.h`, `include/data_url.h`, `include/dom.h`, `include/flex_layout.h`, `include/freebug.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/identity.h`, `include/image_decode.h`, `include/import_map.h`, `include/js_canvas.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_native.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/link_nav.h`, `include/link_sheets.h`, `include/media_frames.h`, `include/os_sandbox.h`, `include/page_view.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/sheet_cache.h`, `include/subreq_batch.h`, `include/svg_raster.h`, `include/tab.h`, `include/url.h`, `include/util.h`, `include/wamr_glue.h`, `include/web_storage.h`
- Imported by: `src/tab.c`, `src/tab_child.c`, `src/tab_child_css.c`, `src/tab_child_ev.c`, `src/tab_child_js.c`, `src/tab_parent.c`

## src/tab_parent.c
- Doc: tab_batch: The batch, created on first use: with a stable fetcher it owns a copy of the pair and...
- Layer: utility
- Language: c
- Symbols:
  - `tab_batch_run_stable` (function, line 28) `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)`
  - `tab_batch_run` (function, line 36) `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)`
  - `tab_batch` (function, line 46) `static sqb *tab_batch(tab *t)`
  - `tab_submit_async` (function, line 69) `static int tab_submit_async(tab *t, int net_granted, int css_granted)`
  - `tab_serve_netwait` (function, line 95) `static int tab_serve_netwait(tab *t)`
  - `tab_serve_media` (function, line 126) `static int tab_serve_media(tab *t, int net_granted)`
  - `tab_serve_gl` (function, line 148) `static int tab_serve_gl(tab *t, int net_granted)`
  - `fd_read_io` (function, line 174) `static int fd_read_io(void *c, void *buf, size_t n)`
  - `tab_serve_mse` (function, line 177) `static int tab_serve_mse(tab *t, int net_granted)`
  - `tab_take_preview` (function, line 188) `static int tab_take_preview(tab *t)`
  - `tab_serve_tag` (function, line 203) `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)`
  - `tab_batch_discard` (function, line 215) `static void tab_batch_discard(tab *t)`
  - `hist_ops_free` (function, line 223) `static void hist_ops_free(tab_hist_op *ops, size_t n)`
  - `is_activation_event` (function, line 288) `static int is_activation_event(const char *type)`
  - `open_urls_free` (function, line 297) `static void open_urls_free(char **u, size_t n)`
  - `read_opens` (function, line 308) `static tab_status read_opens(tab *t, const char *page_url, int gesture,
                         ...`
  - `ws_ops_free` (function, line 354) `static void ws_ops_free(tab_ws_op *ops, size_t n)`
  - `read_ws` (function, line 363) `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)`
  - `read_scroll` (function, line 430) `static tab_status read_scroll(tab *t, tab_page *out)`
  - `gate_js_nav` (function, line 460) `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
       ...`
  - `tab_load` (function, line 482) `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)`
  - `tab_set_preview` (function, line 486) `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)`
  - `tab_set_cancel` (function, line 492) `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)`
  - `wait_reply` (function, line 497) `static int wait_reply(tab *t)`
  - `tab_load_ex` (function, line 509) `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)`
  - `tab_load_full` (function, line 513) `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
            ...`
  - `tab_click` (function, line 735) `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)`
  - `do_click_at` (function, line 739) `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...`
  - `tab_click_at` (function, line 754) `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)`
  - `tab_tick` (function, line 759) `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)`
  - `do_submit` (function, line 769) `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)`
  - `tab_submit` (function, line 797) `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)`
  - `tab_dispatch_event` (function, line 845) `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const ch...`
  - `tab_dispatch_mouse` (function, line 889) `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const ch...`
  - `tab_read_view` (function, line 899) `tab_status tab_read_view(tab *t, tab_page *out)`
  - `tab_await_result` (function, line 903) `static tab_status tab_await_result(tab *t)`
  - `tab_await_result_inner` (function, line 911) `static tab_status tab_await_result_inner(tab *t)`
  - `tab_read_view_ex` (function, line 920) `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)`
  - `tab_eval` (function, line 1042) `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)`
  - `tab_decode_image_op` (function, line 1083) `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,
        ...`
  - `tab_decode_image` (function, line 1130) `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)`
  - `tab_decode_image_data_url` (function, line 1137) `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)`
  - `tab_alive` (function, line 1151) `int tab_alive(const tab *t)`
  - `tab_child_pid` (function, line 1157) `pid_t tab_child_pid(const tab *t)`
  - `tab_close` (function, line 1161) `void tab_close(tab *t)`
  - `dispose_main` (function, line 1183) `static void *dispose_main(void *arg)`
  - `tab_dispose` (function, line 1185) `void tab_dispose(tab *t)`
  - `tab_page_free` (function, line 1193) `void tab_page_free(tab_page *p)`
  - `tab_eval_result_free` (function, line 1229) `void tab_eval_result_free(tab_eval_result *r)`
  - `tab_image_free` (function, line 1238) `void tab_image_free(tab_image *img)`
  - `tab_geometry_send` (function, line 1250) `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)`
  - `geometry_encode` (function, line 1268) `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)`
  - `tab_set_geometry` (function, line 1278) `tab_status tab_set_geometry(tab *t, const jg_table *g)`
  - `job_discard` (function, line 1292) `static void job_discard(tab *t)`
  - `tab_async_sync` (function, line 1305) `static void tab_async_sync(tab *t)`
  - `deliver_input` (function, line 1327) `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)`
  - `job_main` (function, line 1345) `static void *job_main(void *arg)`
  - `tab_async_fd` (function, line 1364) `int tab_async_fd(tab *t)`
  - `tab_async_busy` (function, line 1373) `int tab_async_busy(const tab *t)`
  - `tab_async_done` (function, line 1377) `int tab_async_done(const tab *t)`
  - `job_start` (function, line 1384) `static tab_status job_start(tab *t)`
  - `tab_tick_async` (function, line 1397) `tab_status tab_tick_async(tab *t, int elapsed_ms)`
  - `tab_input_async` (function, line 1407) `tab_status tab_input_async(tab *t, iq_item *in)`
  - `tab_geometry_async` (function, line 1422) `tab_status tab_geometry_async(tab *t, const jg_table *g)`
  - `tab_async_finish` (function, line 1437) `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)`
  - `tab_popstate` (function, line 1459) `tab_status tab_popstate(tab *t, int index, tab_page *out)`
  - `do_ws_event` (function, line 1466) `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
 ...`
  - `tab_ws_event` (function, line 1485) `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
       ...`
  - `tab_set_storage` (function, line 1491) `void tab_set_storage(tab *t, const char *blob, size_t len)`
  - `tab_anchor_free` (function, line 1504) `void tab_anchor_free(tab_anchor *a)`
  - `tab_anchor_query` (function, line 1510) `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                 ...`
  - `tab_anchor_query_ex` (function, line 1515) `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
              ...`
  - `tab_async_join` (function, line 21) `static void tab_async_join(tab *t);`
  - `tab_write_full` (function, line 1255) `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/gl_wire.h`, `include/gpu_proc.h`, `src/tab_internal.h`

## src/table_layout.c
- Doc: table_layout (tl_) -- see include/table_layout.h and spec/table_layout.md.
- Layer: presentation
- Language: c
- Symbols:
  - `tl_spread` (function, line 14) `static void tl_spread(double *w, const double *weight, size_t c0, size_t c1, double extra)`
  - `tl_measure` (function, line 23) `static void tl_measure(const tl_cell *cells, size_t n, size_t ncols, double gap,
                ...`
  - `tl_intrinsic` (function, line 78) `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`
  - `tl_distribute` (function, line 98) `static void tl_distribute(const double *minw, const double *maxw, const int *sized,
             ...`
  - `tl_columns` (function, line 134) `double tl_columns(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`
- Depends on: `include/table_layout.h`

## src/text_case.c
- Doc: Latin Extended-A and the Cyrillic historic block pair letters on adjacent code
- Layer: utility
- Language: c
- Symbols:
  - `pair_parity` (function, line 8) `static int pair_parity(uint32_t cp)`
  - `tc_upper` (function, line 18) `uint32_t tc_upper(uint32_t cp)`
  - `tc_lower` (function, line 37) `uint32_t tc_lower(uint32_t cp)`
  - `tc_is_lower` (function, line 54) `int tc_is_lower(uint32_t cp)`
  - `utf8_decode` (function, line 61) `static size_t utf8_decode(const unsigned char *s, size_t n, uint32_t *cp)`
  - `utf8_put` (function, line 79) `static void utf8_put(uint32_t cp, size_t len, unsigned char *out)`
  - `utf8_len_of` (function, line 91) `static size_t utf8_len_of(uint32_t cp)`
  - `tc_transform` (function, line 95) `size_t tc_transform(const char *s, size_t n, int transform, int word_start,
                    c...`
  - `tc_smallcaps_runs` (function, line 117) `size_t tc_smallcaps_runs(const char *s, size_t n, tc_run *out, size_t cap)`
- Depends on: `include/css.h`, `include/text_case.h`

## src/text_shape.c
- Doc: ft_lib: A FreeType face and the bytes it reads live as long as cairo's reference to them: cairo...
- Layer: utility
- Language: c
- Symbols:
  - `tsh_entry` (struct, line 39)
  - `ft_lib` (struct, line 107)
  - `ft_owned` (struct, line 155)
  - `tsh_web` (struct, line 274)
  - `tsh_lfam` (struct, line 622)
  - `tsh_llist` (struct, line 628)
  - `tsh_fb` (struct, line 824)
  - `tsh_cover_ctx` (struct, line 968)
  - `tsh_fb_cp` (struct, line 840)
  - `tsh_measure_slot` (struct, line 1099)
  - `loaded` (type_alias, line 38) `typedef struct tsh_entry { int loaded;`
  - `ft` (type_alias, line 107) `typedef struct ft_lib { FT_Library ft;`
  - `face` (type_alias, line 154) `typedef struct ft_owned { FT_Face face;`
  - `used` (type_alias, line 273) `typedef struct tsh_web { int used;`
  - `name` (type_alias, line 621) `typedef struct tsh_lfam { char name[TSH_FAMILY_MAX];`
  - `file` (type_alias, line 823) `typedef struct tsh_fb { char file[512];`
  - `entry_opsz_for` (function, line 57) `static int entry_opsz_for(const tsh_entry *e, double px)`
  - `entry_apply_size` (function, line 66) `static void entry_apply_size(tsh_entry *e, double px)`
  - `generic_name` (function, line 93) `static const char *generic_name(int family)`
  - `lib_unref` (function, line 113) `static void lib_unref(ft_lib *l)`
  - `backend_init` (function, line 119) `static int backend_init(void)`
  - `read_font_file` (function, line 139) `static unsigned char *read_font_file(const char *path, long *out_n)`
  - `ft_owned_free` (function, line 161) `static void ft_owned_free(void *p)`
  - `cairo_owning` (function, line 170) `static cairo_font_face_t *cairo_owning(FT_Face ft, unsigned char *bytes)`
  - `load_entry_named` (function, line 193) `static int load_entry_named(tsh_entry *e, const char *fam, int bold, int italic)`
  - `load_entry_file` (function, line 223) `static int load_entry_file(tsh_entry *e, const char *path, int index)`
  - `load_entry` (function, line 252) `static int load_entry(tsh_entry *e, int family, int bold, int italic)`
  - `get_entry` (function, line 256) `static tsh_entry *get_entry(int family, int bold, int italic)`
  - `web_entry_free` (function, line 284) `static void web_entry_free(tsh_web *w)`
  - `web_magic_ok` (function, line 295) `static int web_magic_ok(const unsigned char *b, size_t n)`
  - `web_make_entry` (function, line 352) `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, int bold,
    ...`
  - `tsh_face_generation` (function, line 407) `unsigned tsh_face_generation(void)`
  - `tsh_webfont_register` (function, line 409) `int tsh_webfont_register(const char *name,
                         const unsigned char *bytes, s...`
  - `tsh_webfont_clear` (function, line 466) `void tsh_webfont_clear(void)`
  - `web_find` (function, line 472) `static tsh_entry *web_find(unsigned h, int bold, int italic)`
  - `entry_free` (function, line 484) `static void entry_free(tsh_entry *e)`
  - `ascii_ieq` (function, line 495) `static int ascii_ieq(const char *a, const char *b)`
  - `tsh_family_is_generic` (function, line 504) `int tsh_family_is_generic(const char *name)`
  - `tsh_pick_from_list` (function, line 516) `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,
                  ...`
  - `tsh_pick_family` (function, line 537) `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,
        ...`
  - `fc_installed` (function, line 550) `static int fc_installed(const char *name, void *ctx)`
  - `fc_resolve` (function, line 593) `static int fc_resolve(const char *name, char *out, size_t cap, void *ctx)`
  - `local_clear` (function, line 638) `static void local_clear(void)`
  - `lfam_index` (function, line 649) `static int lfam_index(const char *fam)`
  - `tsh_local_handle` (function, line 657) `int tsh_local_handle(const char *list)`
  - `local_entry` (function, line 676) `static tsh_entry *local_entry(int handle, int bold, int italic)`
  - `get_entry_ex` (function, line 696) `static tsh_entry *get_entry_ex(const tsh_font *f)`
  - `tsh_ready` (function, line 708) `int tsh_ready(void)`
  - `tsh_shape` (function, line 713) `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,
                ...`
  - `utf8_next` (function, line 763) `static unsigned utf8_next(const char *s, size_t n, size_t *len)`
  - `is_private_use` (function, line 782) `static int is_private_use(unsigned cp)`
  - `rides_previous` (function, line 787) `static int rides_previous(unsigned cp)`
  - `tsh_segment` (function, line 795) `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,
                tsh_...`
  - `fb_clear` (function, line 848) `static void fb_clear(void)`
  - `fb_match_covering` (function, line 868) `static FcPattern *fb_match_covering(FcPattern *pat, FcCharSet *cs)`
  - `fb_entry` (function, line 890) `static tsh_entry *fb_entry(unsigned cp, int bold)`
  - `fb_entry_uncached` (function, line 907) `static tsh_entry *fb_entry_uncached(unsigned cp, int bold)`
  - `cover_cp` (function, line 977) `static int cover_cp(unsigned cp, void *vctx)`
  - `shape_entry` (function, line 991) `static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,
            ...`
  - `shape_runs` (function, line 1028) `static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,
               ...`
  - `tsh_measure` (function, line 1109) `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)`
  - `tsh_draw` (function, line 1144) `tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,
                    double x, doub...`
  - `tsh_face` (function, line 1151) `cairo_font_face_t *tsh_face(const tsh_font *f)`
  - `tsh_shutdown` (function, line 1157) `void tsh_shutdown(void)`
  - `characters` (function, line 190) `* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e...`
  - `slice` (function, line 294) `* woff2 slice (spec/webfont.md);`
  - `blob` (function, line 371) `* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare...`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `TSH_MAX_FONT_BYTES` (macro, line 33) `#define TSH_MAX_FONT_BYTES`
  - `TSH_CACHE_SLOTS` (macro, line 37) `#define TSH_CACHE_SLOTS`
  - `TSH_WEB_SLOTS` (macro, line 272) `#define TSH_WEB_SLOTS`
  - `TSH_WGHT_REGULAR` (macro, line 310) `#define TSH_WGHT_REGULAR`
  - `TSH_WGHT_BOLD` (macro, line 311) `#define TSH_WGHT_BOLD`
  - `TSH_VAR_AXES_MAX` (macro, line 312) `#define TSH_VAR_AXES_MAX`
  - `TSH_SUBS_MAX` (macro, line 564) `#define TSH_SUBS_MAX`
  - `TSH_BLANK_GLYPH` (macro, line 779) `#define TSH_BLANK_GLYPH`
  - `TSH_FB_SLOTS` (macro, line 821) `#define TSH_FB_SLOTS`
  - `TSH_FB_BLOCKS` (macro, line 822) `#define TSH_FB_BLOCKS`
  - `TSH_FB_CP_SLOTS` (macro, line 839) `#define TSH_FB_CP_SLOTS`
  - `TSH_MAX_RUNS` (macro, line 1024) `#define TSH_MAX_RUNS`
  - `TSH_MEASURE_SLOTS` (macro, line 1097) `#define TSH_MEASURE_SLOTS`
  - `TSH_MEASURE_TEXT_MAX` (macro, line 1098) `#define TSH_MEASURE_TEXT_MAX`
- Depends on: `include/css.h`, `include/text_shape.h`, `include/webfont.h`

## src/textfield.c
- Layer: utility
- Language: c
- Symbols:
  - `whole` (function, line 6) `* the buffer is rejected whole (fail closed), never applied partially.
 */

#include "textfield.h...`
  - `tf_clear` (function, line 20) `void tf_clear(tf_field *f)`
  - `tf_set` (function, line 24) `tf_status tf_set(tf_field *f, const char *s)`
  - `tf_insert` (function, line 35) `tf_status tf_insert(tf_field *f, char c)`
  - `tf_backspace` (function, line 47) `void tf_backspace(tf_field *f)`
  - `tf_delete` (function, line 55) `void tf_delete(tf_field *f)`
  - `tf_move` (function, line 62) `void tf_move(tf_field *f, long delta)`
  - `tf_home` (function, line 73) `void tf_home(tf_field *f)`
  - `tf_end` (function, line 78) `void tf_end(tf_field *f)`
  - `tf_text` (function, line 83) `const char *tf_text(const tf_field *f)`
  - `tf_len` (function, line 87) `size_t tf_len(const tf_field *f)`
  - `tf_cursor` (function, line 91) `size_t tf_cursor(const tf_field *f)`
- Depends on: `include/textfield.h`

## src/tls_impersonate.c
- Doc: get_bytes: | ((uint32_t)r->p[r->off + 3] << 24); r->off += 4; return v; } static uint64_t...
- Layer: utility
- Language: c
- Symbols:
  - `ti_wr` (struct, line 33)
  - `ti_rd` (struct, line 63)
  - `ti_should_impersonate` (function, line 18) `int ti_should_impersonate(int host_in_allowlist, int host_js_enabled,
                          i...`
  - `bounded_len` (function, line 25) `static size_t bounded_len(const char *s, size_t max)`
  - `put_u8` (function, line 35) `static void put_u8(ti_wr *w, uint8_t v)`
  - `put_u32` (function, line 40) `static void put_u32(ti_wr *w, uint32_t v)`
  - `put_u64` (function, line 48) `static void put_u64(ti_wr *w, uint64_t v)`
  - `put_blob` (function, line 53) `static void put_blob(ti_wr *w, const uint8_t *b, size_t n)`
  - `get_u8` (function, line 65) `static uint8_t get_u8(ti_rd *r)`
  - `get_u32` (function, line 70) `static uint32_t get_u32(ti_rd *r)`
  - `get_u64` (function, line 80) `static uint64_t get_u64(ti_rd *r)`
  - `get_bytes` (function, line 89) `static void get_bytes(ti_rd *r, size_t cap, uint8_t **out, size_t *out_len)`
  - `get_str` (function, line 103) `static char *get_str(ti_rd *r, size_t cap)`
  - `valid_profile` (function, line 116) `static int valid_profile(int p)`
  - `ti_encode_req` (function, line 122) `size_t ti_encode_req(const ti_req *r, uint8_t *out, size_t out_cap)`
  - `ti_decode_req` (function, line 140) `int ti_decode_req(const uint8_t *in, size_t len, ti_req *out)`
  - `ti_req_free` (function, line 166) `void ti_req_free(ti_req *r)`
  - `ti_encode_resp` (function, line 177) `size_t ti_encode_resp(const ti_resp *r, uint8_t *out, size_t out_cap)`
  - `ti_decode_resp` (function, line 196) `int ti_decode_resp(const uint8_t *in, size_t len, ti_resp *out)`
  - `ti_resp_free` (function, line 230) `void ti_resp_free(ti_resp *r)`
- Depends on: `include/tls_impersonate.h`

## src/ui_layout.c
- Layer: presentation
- Language: c
- Symbols:
  - `layout_push` (function, line 13) `static int layout_push(ui_layout *lay, size_t offset, size_t len)`
  - `ui_wrap_text` (function, line 27) `ui_status ui_wrap_text(const char *text, size_t len, size_t max_cols, ui_layout *out)`
  - `ui_layout_free` (function, line 91) `void ui_layout_free(ui_layout *lay)`
  - `ui_clamp_scroll` (function, line 99) `size_t ui_clamp_scroll(size_t desired, size_t total_lines, size_t viewport_lines)`
- Depends on: `include/ui.h`

## src/url.c
- Doc: ci_prefix: produced; every assembly is bounded and reports overflow rather than truncate....
- Layer: utility
- Language: c
- Symbols:
  - `ci_prefix` (function, line 20) `static int ci_prefix(const char *haystack, const char *prefix)`
  - `copy_checked` (function, line 32) `static int copy_checked(char *out, size_t outsz, const char *src)`
  - `cat_checked` (function, line 40) `static int cat_checked(char *out, size_t outsz, const char *src)`
  - `ncat_checked` (function, line 49) `static int ncat_checked(char *out, size_t outsz, const char *src, size_t n)`
  - `url_has_scheme` (function, line 59) `int url_has_scheme(const char *s)`
  - `url_is_https` (function, line 73) `int url_is_https(const char *s)`
  - `url_validate_https` (function, line 80) `url_status url_validate_https(const char *url)`
  - `url_authority_len` (function, line 91) `size_t url_authority_len(const char *url)`
  - `out_pop_segment` (function, line 102) `static void out_pop_segment(char *out, size_t *olen)`
  - `url_remove_dot_segments` (function, line 109) `url_status url_remove_dot_segments(const char *path, char *out, size_t outsz)`
  - `dir_len` (function, line 159) `static size_t dir_len(const char *base)`
  - `url_resolve_https` (function, line 170) `url_status url_resolve_https(const char *base, const char *ref,
                             char...`
  - `is_space` (function, line 218) `static int is_space(int c)`
  - `is_unreserved` (function, line 222) `static int is_unreserved(int c)`
  - `append_query_encoded` (function, line 229) `static int append_query_encoded(char *out, size_t outsz, const char *src)`
  - `assumed` (function, line 254) `* assumed (the caller already routed whitespace to search). */
static int looks_like_host(const c...`
  - `build_search` (function, line 303) `static url_status build_search(const char *query, char *out, size_t outsz)`
  - `url_omnibox` (function, line 309) `url_status url_omnibox(const char *input, url_omni_kind *kind, char *out, size_t outsz)`
  - `host_equals` (function, line 378) `static int host_equals(const url_parts *p, const char *want)`
  - `query_find_q` (function, line 393) `static const char *query_find_q(const char *search, size_t len, size_t *vlen)`
  - `url_search_rewrite` (function, line 411) `url_status url_search_rewrite(const char *url, char *out, size_t outsz)`
  - `url_extract_userinfo` (function, line 431) `url_status url_extract_userinfo(const char *url, char *out, size_t outsz,
                       ...`
  - `url_is_file` (function, line 525) `int url_is_file(const char *s)`
  - `url_file_path` (function, line 531) `const char *url_file_path(const char *s)`
  - `url_resolve_file` (function, line 535) `url_status url_resolve_file(const char *base, const char *ref, char *out, size_t outsz)`
  - `url_split` (function, line 584) `url_status url_split(const char *url, url_parts *out)`
  - `copy_bounded` (function, line 645) `static url_status copy_bounded(char *out, size_t outsz, const char *a, size_t alen,
             ...`
  - `url_history_target` (function, line 654) `url_status url_history_target(const char *base, const char *ref, char *out, size_t outsz)`
  - `url_split_location` (function, line 688) `url_status url_split_location(const char *url, url_parts *out)`
  - `_POSIX_C_SOURCE` (macro, line 9) `#define _POSIX_C_SOURCE`
- Depends on: `include/url.h`

## src/url_whatwg.c
- Doc: url_whatwg -- see include/url_whatwg.h and spec/url_whatwg.md.
- Layer: utility
- Language: c
- Symbols:
  - `sink` (struct, line 14)
  - `mark` (struct, line 44)
  - `enc` (type_alias, line 44) `typedef struct mark { char raw[4], enc[10];`
  - `put` (function, line 16) `static void put(sink *k, const char *d, size_t n)`
  - `sink_cb` (function, line 31) `static lxb_status_t sink_cb(const lxb_char_t *data, size_t len, void *ctx)`
  - `is_hex` (function, line 46) `static int is_hex(char c)`
  - `lone_percent` (function, line 50) `static int lone_percent(const char *s, size_t n, size_t i)`
  - `has_lone` (function, line 54) `static int has_lone(const char *s, size_t n)`
  - `contains` (function, line 60) `static int contains(const char *s, size_t n, const char *pat, size_t pn)`
  - `mark_pick` (function, line 67) `static int mark_pick(mark *m, const char *a, size_t an, const char *b, size_t bn)`
  - `marked` (function, line 86) `static char *marked(const mark *m, const char *s, size_t n, size_t *out_n)`
  - `unmark` (function, line 100) `static void unmark(const mark *m, sink *k)`
  - `valid_utf8` (function, line 113) `static int valid_utf8(const char *s, size_t n)`
  - `emit` (function, line 128) `static int emit(sink *k, const mark *m, uw_span *out)`
  - `has_tuple_origin` (function, line 136) `static int has_tuple_origin(const uw_span *proto)`
  - `origin_of` (function, line 143) `static int origin_of(uw_url *u, int nested)`
  - `fill` (function, line 164) `static uw_status fill(const lxb_url_t *url, const mark *m, uw_url *out)`
  - `parser_open` (function, line 200) `static lxb_url_parser_t *parser_open(void)`
  - `parser_close` (function, line 206) `static void parser_close(lxb_url_parser_t *p)`
  - `uw_parse` (function, line 212) `uw_status uw_parse(const char *in, size_t in_len, const char *base, size_t base_len, uw_url *out)`
  - `uw_set` (function, line 241) `uw_status uw_set(uw_url *u, uw_part part, const char *v, size_t n)`
  - `uw_free` (function, line 292) `void uw_free(uw_url *u)`
  - `LX` (macro, line 11) `#define LX(s)`
  - `MARK_N` (macro, line 43) `#define MARK_N`
- Depends on: `include/url.h`, `include/url_whatwg.h`

## src/video_controls.c
- Layer: utility
- Language: c
- Symbols:
  - `finite4` (function, line 7) `static int finite4(double a, double b, double c, double d)`
  - `in_rect` (function, line 11) `static int in_rect(const vcl_rect *r, double px, double py)`
  - `vcl_layout` (function, line 15) `int vcl_layout(double x, double y, double w, double h, vcl_geom *g)`
  - `vcl_clamp_frac` (function, line 34) `double vcl_clamp_frac(double f)`
  - `vcl_hit` (function, line 39) `vcl_hit_kind vcl_hit(const vcl_geom *g, const vcl_rect *video, double px, double py,
            ...`
  - `vcl_seg_duration` (function, line 54) `double vcl_seg_duration(double d)`
  - `vcl_total` (function, line 59) `double vcl_total(const hls_playlist *pl)`
  - `vcl_segment_at` (function, line 66) `size_t vcl_segment_at(const hls_playlist *pl, double t, double *start)`
  - `vcl_segment_start` (function, line 82) `double vcl_segment_start(const hls_playlist *pl, size_t idx)`
  - `vcl_position` (function, line 90) `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total)`
  - `vcl_format_time` (function, line 99) `size_t vcl_format_time(double seconds, char *buf, size_t cap)`
- Depends on: `include/video_controls.h`

## src/video_pick.c
- Doc: Only an absolute http(s) URL names a stream the decoder can fetch; anything else a script stored...
- Layer: utility
- Language: c
- Symbols:
  - `vpk_first_video` (function, line 15) `const char *vpk_first_video(const pv_view *v)`
  - `vpk_own_player` (function, line 26) `int vpk_own_player(const pv_view *v)`
  - `vpk_for_frame` (function, line 35) `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video)`
- Depends on: `include/video_pick.h`


Next: [KB_src_p14.md](KB_src_p14.md)
