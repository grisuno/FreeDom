# Subsystem: src (page 19 of 22)
Previous: [KB_src_p18.md](KB_src_p18.md)

## src/tab_internal.h
- Doc: tab_iobuf: Batched pipe I/O for the view codec. write_view/read_view move one int32 block and...
- Layer: utility
- Language: h
- Symbols:
  - `tab_iobuf` (struct, line 81)
  - `css_text` (struct, line 209)
  - `child_state` (struct, line 215)
  - `net_reply` (struct, line 334)
  - `tab` (struct, line 346)
  - `tab_net_fn` (struct, line 443)
  - `tab_spawned` (struct, line 434)
  - `fd` (type_alias, line 81) `typedef struct tab_iobuf { int fd;`
  - `status` (type_alias, line 334) `typedef struct net_reply { int32_t status;`
  - `fn` (type_alias, line 443) `typedef struct tab_net_fn { tab_fetch_fn fn;`
  - `unchanged` (function, line 284) `* is unchanged (spec/sheet_cache.md);`
  - `load` (function, line 354) `* subresource requests this load (set per page: host in allow.conf AND js.conf);`
  - `tab_wflush` (function, line 452) `int tab_wflush(void);`
  - `tab_write_full` (function, line 453) `int tab_write_full(int fd, const void *buf, size_t n);`
  - `tab_read_full` (function, line 454) `int tab_read_full(int fd, void *buf, size_t n);`
  - `child_cq` (function, line 456) `pv_cq_src *child_cq(child_state *cs);`
  - `child_cq_geometry_changed` (function, line 457) `void child_cq_geometry_changed(child_state *cs);`
  - `child_sheets` (function, line 458) `shc_cache *child_sheets(child_state *cs);`
  - `child_state_drawn` (function, line 460) `void child_state_drawn(child_state *cs, double ms);`
  - `child_state_stale` (function, line 462) `int child_state_stale(child_state *cs);`
  - `child_pointer_state` (function, line 464) `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last);`
  - `child_reset_page` (function, line 465) `void child_reset_page(child_state *cs);`
  - `child_computed_style` (function, line 466) `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited, int *item);`
  - `child_elements_at` (function, line 468) `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap);`
  - `child_computed` (function, line 469) `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);`
  - `child_rect` (function, line 470) `int child_rect(void *ctx, dom_node_id h, jg_rect *out, int client[2]);`
  - `one` (function, line 472) `* script about to measure gets one (jd_layout_fn). */ int child_install_geometry(child_state *cs, const int32_t...`
  - `child_layout` (function, line 474) `void child_layout(void *ctx);`
  - `child_base` (function, line 478) `const char *child_base(child_state *cs);`
  - `child_base_forget` (function, line 479) `void child_base_forget(child_state *cs);`
  - `child_csp_metas` (function, line 482) `int child_csp_metas(child_state *cs);`
  - `child_csp_install` (function, line 483) `int child_csp_install(child_state *cs);`
  - `child_csp_script_ok` (function, line 484) `int child_csp_script_ok(child_state *cs, const hp_script *s);`
  - `child_csp_request_ok` (function, line 485) `int child_csp_request_ok(child_state *cs, const char *url, const char *req_headers);`
  - `child_abs` (function, line 486) `const char *child_abs(child_state *cs, const char *url, char *out, size_t cap);`
  - `child_write_view` (function, line 487) `int child_write_view(int wfd, child_state *cs, pv_view *v);`
  - `child_fetch` (function, line 488) `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...`
  - `child_cookie` (function, line 492) `const char *child_cookie(void *vctx, const char *set);`
  - `child_cookie_forget` (function, line 493) `void child_cookie_forget(child_state *cs);`
  - `fd_write_io` (function, line 494) `int fd_write_io(void *c, void *buf, size_t n);`
  - `child_text` (function, line 495) `int child_text(void *vctx, const cvt_req *q, const char *family, const char *text, cvt_metrics *m, float **path);`
  - `child_media_frames` (function, line 496) `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);`
  - `child_mse` (function, line 497) `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);`
  - `child_media_pcm` (function, line 498) `int child_media_pcm(void *vctx, const uint8_t *bytes, size_t len, mpc_set *out);`
  - `child_gl_exec` (function, line 499) `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);`
  - `child_net_drain` (function, line 500) `void child_net_drain(child_state *cs, int settle_ms);`
  - `child_start_parser_async` (function, line 501) `int child_start_parser_async(child_state *cs, const char *src, const char *integrity);`
  - `child_sri_ok` (function, line 503) `int child_sri_ok(child_state *cs, const char *integrity, const char *body, size_t len, const char *url);`
  - `prof_now_ms` (function, line 504) `double prof_now_ms(void);`
  - `child_now_us` (function, line 505) `uint64_t child_now_us(void);`
  - `child_motion` (function, line 507) `void child_motion(child_state *cs, const pv_view *v);`
  - `child_motion_free` (function, line 508) `void child_motion_free(child_state *cs);`
  - `prof_on` (function, line 509) `int prof_on(void);`
  - `prof_lap` (function, line 510) `void prof_lap(const char *what, double *t0);`
  - `child_prepare_js` (function, line 511) `void child_prepare_js(child_state *cs);`
  - `child_load` (function, line 512) `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);`
  - `write_view` (function, line 514) `int write_view(int wfd, const pv_view *v);`
  - `write_console` (function, line 515) `int write_console(int wfd, const fb_buffer *log);`
  - `budget_remaining_ms` (function, line 516) `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);`
  - `ctype_is_javascript` (function, line 517) `int ctype_is_javascript(const char *ctype);`
  - `ctype_is_css` (function, line 518) `int ctype_is_css(const char *ctype);`
  - `tab_url_resolve` (function, line 521) `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);`
  - `child_fetch_stylesheets` (function, line 522) `void child_fetch_stylesheets(child_state *cs);`
  - `child_links_install` (function, line 523) `int child_links_install(child_state *cs);`
  - `child_links_sync` (function, line 524) `void child_links_sync(child_state *cs);`
  - `child_links_free` (function, line 525) `void child_links_free(child_state *cs);`
  - `fetched` (function, line 528) `* load whose author sheets are not fetched (with them, every links compose includes it). */ void...`
  - `child_js_flush` (function, line 532) `void child_js_flush(child_state *cs);`
  - `child_user_css` (function, line 535) `void child_user_css(child_state *cs, const char *code, size_t n, int remove);`
  - `child_ext_decode` (function, line 539) `wx_item *child_ext_decode(child_state *cs, size_t *n);`
  - `child_debug_attach` (function, line 540) `void child_debug_attach(child_state *cs);`
  - `child_ext_run` (function, line 543) `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);`
  - `child_ext_inject` (function, line 545) `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len);`
  - `log_external_skip` (function, line 546) `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);`
  - `inject_video_into_view` (function, line 548) `void inject_video_into_view(child_state *cs, pv_view **vp);`
  - `data_script` (function, line 549) `char *data_script(const char *url, size_t *len);`
  - `write_history` (function, line 550) `int write_history(int wfd, child_state *cs);`
  - `child_scroll_margins` (function, line 551) `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);`
  - `write_scroll` (function, line 552) `int write_scroll(int wfd, child_state *cs);`
  - `child_handle_load` (function, line 553) `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...`
  - `write_ws` (function, line 557) `int write_ws(int wfd, child_state *cs);`
  - `write_storage` (function, line 558) `int write_storage(int wfd, child_state *cs);`
  - `write_opens` (function, line 559) `int write_opens(int wfd, child_state *cs);`
  - `child_next_timer_ms` (function, line 560) `int32_t child_next_timer_ms(child_state *cs);`
  - `child_attach_canvases` (function, line 561) `void child_attach_canvases(js_context *js, pv_view *v);`
  - `tab_worker_run` (function, line 562) `void tab_worker_run(int rfd, int wfd);`
  - `ignore_sigpipe` (function, line 563) `void ignore_sigpipe(void);`
  - `tab_refresh_alive` (function, line 564) `void tab_refresh_alive(tab *t);`
  - `read_field` (function, line 565) `int read_field(int fd, char **out, size_t *out_len);`
  - `read_field_max` (function, line 566) `int read_field_max(int fd, char **out, size_t *out_len, size_t max);`
  - `write_field` (function, line 567) `int write_field(int fd, const char *s);`
  - `read_view` (function, line 568) `int read_view(int fd, pv_view **out);`
  - `read_console` (function, line 569) `int read_console(int fd, fb_buffer *out);`
  - `write_op` (function, line 570) `int write_op(tab *t, uint8_t op);`
  - `tab_retire_batch` (function, line 573) `void tab_retire_batch(tab *t);`
  - `tab_subreq_permitted` (function, line 574) `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);`
  - `tab_write_reply` (function, line 575) `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...`
  - `tab_fetch_with` (function, line 577) `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...`
  - `tab_fetch_one` (function, line 580) `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...`
  - `tab_read_subreq_fields` (function, line 583) `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);`
  - `tab_op_budget_us` (function, line 585) `int64_t tab_op_budget_us(const tab *t);`
  - `tab_serve_subreq` (function, line 586) `int tab_serve_subreq(tab *t, int net_granted, int css_granted);`
  - `tab_net_fn_free` (function, line 587) `void tab_net_fn_free(void *p);`
  - `tab_batch_fill` (function, line 588) `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);`
  - `tl_rbuf` (variable, line 450) `extern _Thread_local tab_iobuf tl_rbuf;`
  - `tl_wbuf` (variable, line 451) `extern _Thread_local tab_iobuf tl_wbuf;`
  - `FREEDOM_TAB_INTERNAL_H` (macro, line 7) `#define FREEDOM_TAB_INTERNAL_H`
  - `TAB_IOBUF_BYTES` (macro, line 80) `#define TAB_IOBUF_BYTES`
  - `TAB_SCREEN_W` (macro, line 106) `#define TAB_SCREEN_W`
  - `TAB_SCREEN_H` (macro, line 107) `#define TAB_SCREEN_H`
  - `TAB_WIRE_HEAD_N` (macro, line 111) `#define TAB_WIRE_HEAD_N`
  - `TAB_WIRE_A_N` (macro, line 112) `#define TAB_WIRE_A_N`
  - `TAB_WIRE_B_N` (macro, line 113) `#define TAB_WIRE_B_N`
  - `TAB_WIRE_BOX_F_N` (macro, line 114) `#define TAB_WIRE_BOX_F_N`
  - `TAB_WIRE_GRID_N` (macro, line 115) `#define TAB_WIRE_GRID_N`
  - `TAB_MAX_RUNS` (macro, line 119) `#define TAB_MAX_RUNS`
  - `PV_MAX_CONTAINERS_WIRE` (macro, line 123) `#define PV_MAX_CONTAINERS_WIRE`
  - `TAB_MAX_URL` (macro, line 126) `#define TAB_MAX_URL`
  - `TAB_MAX_WS_MSG` (macro, line 142) `#define TAB_MAX_WS_MSG`
  - `TAB_MAX_STORAGE` (macro, line 146) `#define TAB_MAX_STORAGE`
  - `TAB_MAX_HIST_OPS` (macro, line 150) `#define TAB_MAX_HIST_OPS`
  - `TAB_MAX_HIST_BYTES` (macro, line 151) `#define TAB_MAX_HIST_BYTES`
  - `TAB_FRAME_OPENER_BIT` (macro, line 153) `#define TAB_FRAME_OPENER_BIT`
  - `TAB_NET_FRAMES_BIT` (macro, line 154) `#define TAB_NET_FRAMES_BIT`
  - `TAB_NET_INLINE_BIT` (macro, line 155) `#define TAB_NET_INLINE_BIT`
  - `TAB_NET_WEBGL_BIT` (macro, line 156) `#define TAB_NET_WEBGL_BIT`
  - `TAB_MAX_OPEN_BYTES` (macro, line 157) `#define TAB_MAX_OPEN_BYTES`
  - `TAB_MAX_GEOM_WORDS` (macro, line 160) `#define TAB_MAX_GEOM_WORDS`
  - `TAB_MAX_ASYNC_PENDING` (macro, line 180) `#define TAB_MAX_ASYNC_PENDING`
  - `TAB_MAX_NET_ROUNDS` (macro, line 181) `#define TAB_MAX_NET_ROUNDS`
  - `TAB_ASYNC_THREADS` (macro, line 182) `#define TAB_ASYNC_THREADS`
  - `TAB_MAX_BATCH_BYTES` (macro, line 183) `#define TAB_MAX_BATCH_BYTES`
  - `TAB_MAX_SUBREQ` (macro, line 187) `#define TAB_MAX_SUBREQ`
  - `TAB_MAX_UPLOAD` (macro, line 188) `#define TAB_MAX_UPLOAD`
  - `TAB_MAX_SUBRESOURCE` (macro, line 189) `#define TAB_MAX_SUBRESOURCE`
  - `TAB_MAX_JS_JOBS` (macro, line 190) `#define TAB_MAX_JS_JOBS`
  - `TAB_MAX_EXTERN_CSS` (macro, line 204) `#define TAB_MAX_EXTERN_CSS`
  - `TAB_MAX_USER_CSS` (macro, line 205) `#define TAB_MAX_USER_CSS`
  - `TAB_CQ_REDERIVE_MAX` (macro, line 325) `#define TAB_CQ_REDERIVE_MAX`
  - `TAB_CANCEL_POLL_MS` (macro, line 446) `#define TAB_CANCEL_POLL_MS`
  - `BASE_SCAN_MAX` (macro, line 477) `#define BASE_SCAN_MAX`
- Depends on: `include/anchor.h`, `include/anti_fp.h`, `include/box_tree.h`, `include/cookie.h`, `include/csp_match.h`, `include/css.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_gradient.h`, `include/css_import.h`, `include/data_url.h`, `include/dbg_core.h`, `include/dom.h`, `include/flex_layout.h`, `include/freebug.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/identity.h`, `include/image_decode.h`, `include/import_map.h`, `include/js_addons.h`, `include/js_canvas.h`, `include/js_clipboard.h`, `include/js_cookie.h`, `include/js_debug.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_ext.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_named.h`, `include/js_native.h`, `include/js_navigation.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/js_web.h`, `include/js_webaudio.h`, `include/link_nav.h`, `include/link_sheets.h`, `include/media_frames.h`, `include/motion.h`, `include/os_sandbox.h`, `include/page_view.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/sheet_cache.h`, `include/subreq_batch.h`, `include/svg_raster.h`, `include/tab.h`, `include/url.h`, `include/util.h`, `include/wamr_glue.h`, `include/web_storage.h`, `include/webext.h`, `include/webfont.h`
- Imported by: `fuzz/fuzz_view_wire.c`, `src/tab.c`, `src/tab_child.c`, `src/tab_child_base.c`, `src/tab_child_box.c`, `src/tab_child_csp.c`, `src/tab_child_css.c`, `src/tab_child_ev.c`, `src/tab_child_js.c`, `src/tab_child_layout.c`, `src/tab_child_motion.c`, `src/tab_child_point.c`, `src/tab_parent.c`, `src/tab_view_in.c`, `src/tab_view_out.c`, `src/tab_wire.c`, `tests/test_view_wire.c`

## src/tab_parent.c
- Doc: tab_batch: The batch, created on first use: with a stable fetcher it owns a copy of the pair and...
- Layer: utility
- Language: c
- Symbols:
  - `tab_batch_run_stable` (function, line 31) `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)`
  - `tab_batch_run` (function, line 39) `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)`
  - `tab_batch` (function, line 49) `static sqb *tab_batch(tab *t)`
  - `tab_submit_async` (function, line 72) `static int tab_submit_async(tab *t, int net_granted, int css_granted)`
  - `tab_serve_netwait` (function, line 99) `static int tab_serve_netwait(tab *t)`
  - `tab_serve_media` (function, line 130) `static int tab_serve_media(tab *t, int net_granted, int sound)`
  - `tab_serve_text` (function, line 155) `static int tab_serve_text(tab *t, int net_granted)`
  - `tab_serve_layout` (function, line 175) `static int tab_serve_layout(tab *t, int net_granted)`
  - `tab_serve_gl` (function, line 194) `static int tab_serve_gl(tab *t, int net_granted)`
  - `fd_read_io` (function, line 220) `static int fd_read_io(void *c, void *buf, size_t n)`
  - `tab_serve_mse` (function, line 223) `static int tab_serve_mse(tab *t, int net_granted)`
  - `tab_serve_cookie` (function, line 236) `static int tab_serve_cookie(tab *t, int net_granted)`
  - `tab_serve_pause` (function, line 253) `static int tab_serve_pause(tab *t)`
  - `tab_set_debugger` (function, line 268) `void tab_set_debugger(tab *t, tab_pause_fn pause, tab_poke_fn poke, void *ctx)`
  - `tab_debug_must_go` (function, line 275) `int tab_debug_must_go(tab *t)`
  - `debug_send` (function, line 279) `static int debug_send(tab *t, int on, const char *text, size_t n)`
  - `tab_set_breaks` (function, line 285) `tab_status tab_set_breaks(tab *t, const char *text, size_t n)`
  - `tab_resize` (function, line 294) `tab_status tab_resize(tab *t, int w, int h)`
  - `tab_take_preview` (function, line 307) `static int tab_take_preview(tab *t)`
  - `tab_serve_tag` (function, line 322) `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)`
  - `tab_batch_discard` (function, line 339) `static void tab_batch_discard(tab *t)`
  - `hist_ops_free` (function, line 347) `static void hist_ops_free(tab_hist_op *ops, size_t n)`
  - `is_activation_event` (function, line 412) `static int is_activation_event(const char *type)`
  - `open_urls_free` (function, line 421) `static void open_urls_free(char **u, size_t n)`
  - `read_opens` (function, line 432) `static tab_status read_opens(tab *t, const char *page_url, int gesture,
                         ...`
  - `ws_ops_free` (function, line 478) `static void ws_ops_free(tab_ws_op *ops, size_t n)`
  - `read_ws` (function, line 487) `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)`
  - `stored_free` (function, line 532) `static void stored_free(tab_stored *s)`
  - `read_scroll` (function, line 561) `static tab_status read_scroll(tab *t, tab_page *out)`
  - `gate_js_nav` (function, line 591) `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
       ...`
  - `tab_load` (function, line 613) `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)`
  - `tab_set_preview` (function, line 617) `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)`
  - `tab_set_cancel` (function, line 623) `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)`
  - `wait_reply` (function, line 628) `static int wait_reply(tab *t)`
  - `tab_load_ex` (function, line 640) `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)`
  - `write_seeds` (function, line 646) `static int write_seeds(tab *t, int trusted)`
  - `tab_load_full` (function, line 656) `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
            ...`
  - `tab_click` (function, line 868) `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)`
  - `do_click_at` (function, line 872) `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...`
  - `tab_click_at` (function, line 887) `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)`
  - `tab_tick` (function, line 892) `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)`
  - `do_submit` (function, line 902) `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)`
  - `tab_submit` (function, line 930) `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)`
  - `tab_dispatch_event` (function, line 978) `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const ch...`
  - `tab_dispatch_mouse` (function, line 1022) `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const ch...`
  - `tab_read_view` (function, line 1032) `tab_status tab_read_view(tab *t, tab_page *out)`
  - `tab_await_result` (function, line 1036) `static tab_status tab_await_result(tab *t)`
  - `tab_await_result_inner` (function, line 1045) `static tab_status tab_await_result_inner(tab *t)`
  - `tab_read_view_ex` (function, line 1054) `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)`
  - `tab_eval` (function, line 1175) `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)`
  - `tab_decode_image_op` (function, line 1217) `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,
        ...`
  - `tab_decode_image` (function, line 1266) `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)`
  - `tab_decode_image_data_url` (function, line 1273) `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)`
  - `tab_alive` (function, line 1287) `int tab_alive(const tab *t)`
  - `tab_child_pid` (function, line 1293) `pid_t tab_child_pid(const tab *t)`
  - `tab_grant_file` (function, line 1297) `size_t tab_grant_file(tab *t, const char *path, char *out, size_t cap)`
  - `tab_close` (function, line 1303) `void tab_close(tab *t)`
  - `dispose_main` (function, line 1328) `static void *dispose_main(void *arg)`
  - `tab_dispose` (function, line 1330) `void tab_dispose(tab *t)`
  - `tab_page_drop_opens` (function, line 1338) `void tab_page_drop_opens(tab_page *p)`
  - `tab_page_free` (function, line 1345) `void tab_page_free(tab_page *p)`
  - `tab_eval_result_free` (function, line 1375) `void tab_eval_result_free(tab_eval_result *r)`
  - `tab_image_free` (function, line 1384) `void tab_image_free(tab_image *img)`
  - `tab_geometry_send` (function, line 1396) `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)`
  - `geometry_encode` (function, line 1414) `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)`
  - `tab_set_geometry` (function, line 1424) `tab_status tab_set_geometry(tab *t, const jg_table *g)`
  - `job_discard` (function, line 1438) `static void job_discard(tab *t)`
  - `job_join` (function, line 1450) `static void job_join(tab *t)`
  - `tab_async_sync` (function, line 1459) `static void tab_async_sync(tab *t)`
  - `deliver_input` (function, line 1481) `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)`
  - `job_main` (function, line 1499) `static void *job_main(void *arg)`
  - `tab_async_fd` (function, line 1518) `int tab_async_fd(tab *t)`
  - `tab_async_busy` (function, line 1527) `int tab_async_busy(const tab *t)`
  - `tab_async_done` (function, line 1531) `int tab_async_done(const tab *t)`
  - `job_start` (function, line 1538) `static tab_status job_start(tab *t)`
  - `tab_tick_async` (function, line 1551) `tab_status tab_tick_async(tab *t, int elapsed_ms)`
  - `tab_input_async` (function, line 1561) `tab_status tab_input_async(tab *t, iq_item *in)`
  - `tab_geometry_async` (function, line 1576) `tab_status tab_geometry_async(tab *t, const jg_table *g)`
  - `tab_async_finish` (function, line 1591) `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)`
  - `tab_popstate` (function, line 1613) `tab_status tab_popstate(tab *t, int index, tab_page *out)`
  - `do_ws_event` (function, line 1620) `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
 ...`
  - `tab_ws_event` (function, line 1641) `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
       ...`
  - `tab_set_storage` (function, line 1647) `void tab_set_storage(tab *t, wst_area area, const char *blob, size_t len)`
  - `tab_anchor_free` (function, line 1660) `void tab_anchor_free(tab_anchor *a)`
  - `tab_anchor_query` (function, line 1666) `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                 ...`
  - `tab_anchor_query_ex` (function, line 1671) `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
              ...`
  - `tab_async_join` (function, line 24) `static void tab_async_join(tab *t);`
  - `tab_write_full` (function, line 1401) `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/dbg_core.h`, `include/file_grant.h`, `include/gl_wire.h`, `include/gpu_proc.h`, `src/tab_internal.h`

## src/tab_view_in.c
- Doc: clip_pm_ok: A clip-edge percentage off the wire: per-mille, bounded like CSS_PCT_MAX (a hostile...
- Layer: presentation
- Language: c
- Symbols:
  - `clip_pm_ok` (function, line 13) `static int clip_pm_ok(int32_t v)`
  - `rad_len_ok` (function, line 19) `static int rad_len_ok(int32_t v, int dflt)`
  - `read_motion` (function, line 31) `static int read_motion(int fd, cmo_table *t)`
  - `read_links` (function, line 48) `static int read_links(int fd, pv_links *l)`
  - `read_view` (function, line 74) `int read_view(int fd, pv_view **out)`
  - `read_view_raw` (function, line 87) `static int read_view_raw(int fd, pv_view **out)`
  - `tests` (function, line 162) `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...`
  - `layout` (function, line 298) `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....`
  - `column` (function, line 309) `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/view_check.h`, `src/tab_internal.h`

## src/tab_view_out.c
- Layer: presentation
- Language: c
- Symbols:
  - `write_links` (function, line 9) `static int write_links(int wfd, const pv_links *l)`
  - `write_motion` (function, line 23) `static int write_motion(int wfd, const cmo_table *t)`
  - `write_view` (function, line 34) `int write_view(int wfd, const pv_view *v)`
  - `write_view_raw` (function, line 46) `static int write_view_raw(int wfd, const pv_view *v)`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
- Depends on: `src/tab_internal.h`

## src/tab_wire.c
- Doc: tab_write_full: The buffered pipe I/O of the tab protocol.
- Layer: utility
- Language: c
- Symbols:
  - `tab_wflush` (function, line 12) `int tab_wflush(void)`
  - `tab_write_full` (function, line 23) `int tab_write_full(int fd, const void *buf, size_t n)`
  - `tab_read_full` (function, line 35) `int tab_read_full(int fd, void *buf, size_t n)`
  - `read_field` (function, line 63) `int read_field(int fd, char **out, size_t *out_len)`
  - `read_field_max` (function, line 65) `int read_field_max(int fd, char **out, size_t *out_len, size_t max)`
  - `write_field` (function, line 80) `int write_field(int fd, const char *s)`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
- Depends on: `src/tab_internal.h`

## src/table_layout.c
- Doc: table_layout (tl_) -- see include/table_layout.h and spec/table_layout.md.
- Layer: presentation
- Language: c
- Symbols:
  - `tl_fill` (struct, line 265)
  - `tl_spread` (function, line 18) `static void tl_spread(double *w, const double *weight, size_t c0, size_t c1, double extra)`
  - `tl_measure` (function, line 27) `static void tl_measure(const tl_cell *cells, size_t n, size_t ncols, double gap,
                ...`
  - `tl_intrinsic` (function, line 87) `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`
  - `tl_distribute` (function, line 107) `static void tl_distribute(const double *minw, const double *maxw, const int *sized,
             ...`
  - `tl_columns` (function, line 143) `double tl_columns(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`
  - `tl_columns_fixed` (function, line 219) `double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap,
               ...`
  - `tl_row_head` (function, line 259) `static int tl_row_head(const double *y, size_t i)`
  - `tl_row_height` (function, line 275) `static double tl_row_height(const tl_fill *f, size_t i, int *fixed)`
  - `tl_fill_rows` (function, line 302) `double tl_fill_rows(const double *y, const double *h, const unsigned char *fixed, size_t n, doubl...`
  - `TL_WEIGHT_MIN` (macro, line 15) `#define TL_WEIGHT_MIN`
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
  - `tc_smallcaps_runs` (function, line 117) `size_t tc_smallcaps_runs(const char *s, size_t n, int all, tc_run *out, size_t cap)`
- Depends on: `include/css.h`, `include/text_case.h`

## src/text_codec.c
- Doc: text_codec -- Encoding Standard decoders (spec/text_codec.md).
- Layer: utility
- Language: c
- Symbols:
  - `label_row` (struct, line 7)
  - `is_space` (function, line 29) `static int is_space(char c)`
  - `tcd_label` (function, line 31) `tcd_encoding tcd_label(const char *s, size_t n)`
  - `tcd_name` (function, line 44) `const char *tcd_name(tcd_encoding e)`
  - `put_cp` (function, line 49) `static size_t put_cp(char *o, uint32_t c)`
  - `utf8_at` (function, line 62) `static int utf8_at(const uint8_t *p, size_t n, size_t *len)`
  - `unit_at` (function, line 77) `static uint32_t unit_at(const uint8_t *p, int be)`
  - `utf16_at` (function, line 80) `static int utf16_at(const uint8_t *p, size_t n, int be, size_t *len, uint32_t *cp)`
  - `restart` (function, line 95) `static void restart(tcd_state *st)`
  - `tcd_decode` (function, line 97) `tcd_status tcd_decode(tcd_state *st, const uint8_t *in, size_t n, int stream, char **out, size_t ...`
  - `tcd_scrub` (function, line 167) `void tcd_scrub(char *s, size_t n)`
- Depends on: `include/text_codec.h`

## src/text_select.c
- Doc: text_select (txs_) -- selecting and copying the text of a page. spec/text_select.md.
- Layer: utility
- Language: c
- Symbols:
  - `sink` (struct, line 135)
  - `txs_cmp` (function, line 6) `int txs_cmp(txs_pos a, txs_pos b)`
  - `txs_order` (function, line 11) `int txs_order(const txs_sel *sel, txs_pos *s, txs_pos *e)`
  - `outside` (function, line 18) `static double outside(double v, double lo, double hi)`
  - `txs_nearest` (function, line 22) `size_t txs_nearest(const txs_piece *p, size_t n, double x, double y)`
  - `char_start` (function, line 39) `static size_t char_start(const txs_block *b, size_t off)`
  - `char_end` (function, line 45) `static size_t char_end(const txs_block *b, size_t off)`
  - `is_space` (function, line 51) `static int is_space(char c)`
  - `class_at` (function, line 59) `static int class_at(const txs_block *b, size_t off)`
  - `step_back` (function, line 78) `static int step_back(const txs_block *b, txs_pos *p)`
  - `settle_forward` (function, line 88) `static int settle_forward(const txs_block *b, size_t n, txs_pos *p)`
  - `txs_word` (function, line 97) `int txs_word(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e)`
  - `txs_para` (function, line 113) `int txs_para(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e)`
  - `txs_all` (function, line 123) `int txs_all(const txs_block *b, size_t n, txs_pos *s, txs_pos *e)`
  - `put` (function, line 137) `static void put(sink *k, const char *s, size_t n)`
  - `walk` (function, line 143) `static void walk(const txs_block *b, size_t n, txs_pos s, txs_pos e, sink *k)`
  - `txs_text` (function, line 173) `size_t txs_text(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *out, size_t cap)`
  - `reads` (function, line 180) `static int reads(const txs_block *b, size_t n, txs_pos s, txs_pos e, const char *want, size_t wlen)`
  - `txs_rebase` (function, line 187) `int txs_rebase(const txs_block *b, size_t n, const char *want, size_t wlen, long node,
          ...`
- Depends on: `include/text_select.h`


Next: [KB_src_p20.md](KB_src_p20.md)
