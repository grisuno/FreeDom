# Subsystem: src (page 10 of 11)
Previous: [KB_src_p9.md](KB_src_p9.md)

## src/svg_render.c
- Doc: svg_render — inline <svg> markup -> a bounded list of geometric shapes.
- Layer: presentation
- Language: c
- Symbols:
  - `sv_attr` (struct, line 91)
  - `sv_ctx` (struct, line 151)
  - `stroke` (type_alias, line 151) `typedef struct sv_ctx { int fill, stroke;`
  - `sv_is_space` (function, line 21) `static int sv_is_space(char c)`
  - `sv_is_digit` (function, line 25) `static int sv_is_digit(char c)`
  - `sv_lower` (function, line 27) `static char sv_lower(char c)`
  - `sv_span_eq` (function, line 32) `static int sv_span_eq(const char *s, size_t n, const char *lit)`
  - `sv_sep` (function, line 82) `static void sv_sep(const char *s, size_t n, size_t *i)`
  - `sv_attr_get` (function, line 99) `static const char *sv_attr_get(const sv_attr *at, size_t nat, const char *name, size_t *len)`
  - `sv_attr_num` (function, line 108) `static double sv_attr_num(const sv_attr *at, size_t nat, const char *name, double dflt)`
  - `sv_mat_identity` (function, line 161) `static void sv_mat_identity(double *m)`
  - `sv_mat_mul` (function, line 166) `static void sv_mat_mul(const double *a, const double *b, double *out)`
  - `sv_parse_transform` (function, line 179) `static void sv_parse_transform(const char *s, size_t n, double *m)`
  - `sv_style_next` (function, line 238) `static int sv_style_next(const char *s, size_t n, size_t *i,
                         const char ...`
  - `sv_apply_prop` (function, line 260) `static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,
                          const...`
  - `sv_ctx_from_attrs` (function, line 307) `static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat)`
  - `sv_new_shape` (function, line 324) `static sv_shape *sv_new_shape(sv_image *im, int kind, const sv_ctx *ctx)`
  - `sv_parse_points` (function, line 343) `static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n)`
  - `sv_new_seg` (function, line 363) `static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh)`
  - `sv_seg_move` (function, line 371) `static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y)`
  - `sv_seg_line` (function, line 378) `static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y)`
  - `sv_seg_cubic` (function, line 385) `static int sv_seg_cubic(sv_image *im, sv_shape *sh,
                        double x1, double y1,...`
  - `sv_arc_to_cubics` (function, line 399) `static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,
                            double x0, do...`
  - `sv_flag` (function, line 477) `static int sv_flag(const char *s, size_t n, size_t *i, double *out)`
  - `sv_parse_path` (function, line 488) `static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n)`
  - `sv_is_dropped_element` (function, line 646) `static int sv_is_dropped_element(const char *name, size_t n)`
  - `sv_scan_attrs` (function, line 658) `static void sv_scan_attrs(const char *s, size_t n, size_t *i,
                          sv_attr *...`
  - `sv_skip_subtree` (function, line 704) `static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen)`
  - `sv_collect_text` (function, line 736) `static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap)`
  - `sv_fit` (function, line 754) `void sv_fit(const sv_image *img, double dw, double dh,
            double *scale, double *off_x, ...`
  - `sv_parse` (function, line 774) `sv_status sv_parse(const char *markup, size_t len, sv_image *out)`
  - `sv_parse_ex` (function, line 778) `sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)`
  - `point` (function, line 567) `* current point (SVG 8.3.6). */ int had = (prev == 'C' || prev == 'c' || prev == 'S' || prev == 's');`
  - `SV_MAX_ATTRS` (macro, line 96) `#define SV_MAX_ATTRS`
- Depends on: `include/css_color.h`, `include/svg_render.h`

## src/tab.c
- Doc: tab_iobuf: Batched pipe I/O for the view codec. write_view/read_view move one int32 block and...
- Layer: utility
- Language: c
- Symbols:
  - `tab_iobuf` (struct, line 69)
  - `child_state` (struct, line 244)
  - `net_reply` (struct, line 500)
  - `css_text` (struct, line 1613)
  - `tab` (struct, line 3200)
  - `tab_net_fn` (struct, line 4403)
  - `tab_spawned` (struct, line 4017)
  - `fd` (type_alias, line 69) `typedef struct tab_iobuf { int fd;`
  - `status` (type_alias, line 500) `typedef struct net_reply { int32_t status;`
  - `fn` (type_alias, line 4403) `typedef struct tab_net_fn { tab_fetch_fn fn;`
  - `tab_wflush` (function, line 78) `static int tab_wflush(void)`
  - `tab_write_full` (function, line 85) `static int tab_write_full(int fd, const void *buf, size_t n)`
  - `tab_read_full` (function, line 97) `static int tab_read_full(int fd, void *buf, size_t n)`
  - `clip_pm_ok` (function, line 159) `static int clip_pm_ok(int32_t v)`
  - `rad_len_ok` (function, line 165) `static int rad_len_ok(int32_t v, int dflt)`
  - `child_cq_width` (function, line 318) `static int child_cq_width(void *ctx, dom_node_id node)`
  - `child_cq` (function, line 332) `static pv_cq_src *child_cq(child_state *cs)`
  - `child_sheets` (function, line 358) `static shc_cache *child_sheets(child_state *cs)`
  - `child_reset_page` (function, line 363) `static void child_reset_page(child_state *cs)`
  - `sig_mix` (function, line 385) `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)`
  - `computed_signature` (function, line 393) `static uint64_t computed_signature(const dom_index *idx)`
  - `child_computed_style` (function, line 436) `static int child_computed_style(child_state *cs, dom_node_id h, css_style *st,
                  ...`
  - `net_reply_free` (function, line 508) `static void net_reply_free(net_reply *r)`
  - `child_write_subreq` (function, line 511) `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url,
...`
  - `child_read_reply` (function, line 536) `static int child_read_reply(child_state *cs, net_reply *out)`
  - `child_fetch` (function, line 564) `static int child_fetch(void *vctx, const char *method, const char *url,
                       co...`
  - `fd_read_io` (function, line 579) `static int fd_read_io(void *c, void *buf, size_t n)`
  - `fd_write_io` (function, line 580) `static int fd_write_io(void *c, void *buf, size_t n)`
  - `child_media_frames` (function, line 585) `static int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)`
  - `child_fetch_async` (function, line 599) `static int child_fetch_async(void *vctx, const char *method, const char *url,
                   ...`
  - `child_net_drain` (function, line 615) `static void child_net_drain(child_state *cs, int settle_ms)`
  - `child_start_parser_async` (function, line 659) `static int child_start_parser_async(child_state *cs, const char *src)`
  - `prof_now_ms` (function, line 694) `static double prof_now_ms(void)`
  - `prof_on` (function, line 699) `static int prof_on(void)`
  - `prof_lap` (function, line 704) `static void prof_lap(const char *what, double *t0)`
  - `run_js` (function, line 715) `* regardless of run_js (a no-JS load simply never records a request). */
/* Installs the page-ind...`
  - `child_load` (function, line 742) `static int child_load(child_state *cs, const char *html, size_t len, int run_js,
                ...`
  - `write_field` (function, line 847) `static int write_field(int fd, const char *s)`
  - `write_view` (function, line 889) `static int write_view(int wfd, const pv_view *v)`
  - `write_view_raw` (function, line 900) `static int write_view_raw(int wfd, const pv_view *v)`
  - `FB_MAX_FILE_BYTES` (function, line 1350) `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify
 * the stream. ...`
  - `budget_remaining_ms` (function, line 1380) `static uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)`
  - `ctype_is_javascript` (function, line 1394) `static int ctype_is_javascript(const char *ctype)`
  - `ctype_is_css` (function, line 1403) `static int ctype_is_css(const char *ctype)`
  - `log_external_skip` (function, line 1411) `static void log_external_skip(fb_buffer *log, const char *kind, const char *why,
                ...`
  - `run` (function, line 1429) `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).
 * Call after every ...`
  - `tab_url_resolve` (function, line 1480) `static int tab_url_resolve(void *ctx, const char *base, const char *ref,
                        ...`
  - `tab_mod_resolve` (function, line 1489) `static int tab_mod_resolve(void *host, const char *base, const char *spec,
                      ...`
  - `tab_mod_fetch` (function, line 1519) `static char *tab_mod_fetch(void *host, const char *url, size_t *len)`
  - `write_history` (function, line 1541) `static int write_history(int wfd, child_state *cs)`
  - `write_scroll` (function, line 1572) `static int write_scroll(int wfd, child_state *cs)`
  - `css_text_put` (function, line 1619) `static int css_text_put(css_text *t, const char *s, size_t n)`
  - `css_text_emit` (function, line 1636) `static int css_text_emit(void *ctx, const char *s, size_t n)`
  - `css_text_wrap` (function, line 1672) `static int css_text_wrap(css_text *t, const ci_import *cond)`
  - `sheet_expand` (function, line 1701) `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,
       ...`
  - `sheets` (function, line 1768) `* sheets (their own text is read from the DOM by page_view). Every failure is
 * fail-open for th...`
  - `child_prescript_view` (function, line 1834) `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,
             ...`
  - `child_send_preview` (function, line 1866) `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)`
  - `child_handle_load` (function, line 1888) `static void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,
           ...`
  - `swap` (function, line 2320) `* display:none hiding an element via class swap (CSS, not
     * DOM removal). */
    if (ok && v...`
  - `write_ws` (function, line 2366) `static int write_ws(int wfd, child_state *cs)`
  - `write_storage` (function, line 2383) `static int write_storage(int wfd, child_state *cs)`
  - `write_opens` (function, line 2397) `static int write_opens(int wfd, child_state *cs)`
  - `child_next_timer_ms` (function, line 2409) `static int32_t child_next_timer_ms(child_state *cs)`
  - `child_handle_mutation` (function, line 2429) `static void child_handle_mutation(int wfd, child_state *cs, int is_tick,
                        ...`
  - `child_reply_after_event` (function, line 2439) `static void child_reply_after_event(int wfd, child_state *cs, int default_action)`
  - `child_handle_mutation_ex` (function, line 2446) `static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,
                     ...`
  - `child_handle_click` (function, line 2566) `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)`
  - `navigation` (function, line 2572) `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written
 * befo...`
  - `child_handle_event` (function, line 2620) `static void child_handle_event(int wfd, child_state *cs)`
  - `child_handle_mouse` (function, line 2666) `static void child_handle_mouse(int wfd, child_state *cs)`
  - `geom_parent` (function, line 2697) `static dom_node_id geom_parent(void *ctx, dom_node_id n)`
  - `child_handle_geom` (function, line 2705) `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)`
  - `child_handle_submit` (function, line 2732) `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)`
  - `child_handle_eval` (function, line 2765) `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)`
  - `child_attach_canvases` (function, line 2807) `static void child_attach_canvases(js_context *js, pv_view *v)`
  - `child_handle_decode_image` (function, line 2820) `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)`
  - `child_handle_decode_image_data` (function, line 2847) `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)`
  - `gen_session_key` (function, line 2867) `static uint64_t gen_session_key(void)`
  - `tab_worker_run` (function, line 2887) `static void tab_worker_run(int rfd, int wfd)`
  - `parse_worker_fd` (function, line 3168) `static int parse_worker_fd(const char *s, int *out)`
  - `tab_parse_worker_args` (function, line 3180) `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)`
  - `tab_worker_dispatch` (function, line 3190) `void tab_worker_dispatch(int argc, char **argv)`
  - `ignore_sigpipe` (function, line 3264) `static void ignore_sigpipe(void)`
  - `tab_refresh_alive` (function, line 3271) `static void tab_refresh_alive(tab *t)`
  - `read_field` (function, line 3290) `static int read_field(int fd, char **out, size_t *out_len)`
  - `read_view` (function, line 3307) `static int read_view(int fd, pv_view **out)`
  - `read_view_raw` (function, line 3315) `static int read_view_raw(int fd, pv_view **out)`
  - `read_console` (function, line 3897) `static int read_console(int fd, fb_buffer *out)`
  - `write_op` (function, line 3935) `static int write_op(tab *t, uint8_t op)`
  - `send_request` (function, line 3942) `static tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)`
  - `io_failure` (function, line 3952) `static tab_status io_failure(tab *t)`
  - `lifeline_forked` (function, line 3962) `static void lifeline_forked(void)`
  - `lifeline_open` (function, line 3966) `static void lifeline_open(void)`
  - `lifeline_hold` (function, line 3980) `static void lifeline_hold(void)`
  - `exec_worker_child` (function, line 3995) `static void exec_worker_child(int rfd, int wfd)`
  - `spawn_worker` (function, line 4029) `static tab_status spawn_worker(tab_spawned *sp)`
  - `reap_spawned` (function, line 4060) `static void reap_spawned(const tab_spawned *sp, int kill_it)`
  - `adopt_worker` (function, line 4069) `static tab_status adopt_worker(const tab_spawned *sp, tab **out)`
  - `tab_prewarm` (function, line 4091) `void tab_prewarm(void)`
  - `tab_prewarmed` (function, line 4097) `int tab_prewarmed(void)`
  - `tab_prewarmed_pid` (function, line 4104) `int tab_prewarmed_pid(void)`
  - `tab_shutdown_spare` (function, line 4111) `void tab_shutdown_spare(void)`
  - `tab_open` (function, line 4120) `tab_status tab_open(tab **out)`
  - `tab_set_media_decoder` (function, line 4143) `void tab_set_media_decoder(tab *t, tab_media_fn fn)`
  - `tab_set_fetcher` (function, line 4147) `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)`
  - `tab_retire_batch` (function, line 4153) `static void tab_retire_batch(tab *t)`
  - `tab_set_async_fetcher` (function, line 4164) `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))`
  - `tab_set_css_sink` (function, line 4172) `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)`
  - `tab_set_op_net_budget_ms` (function, line 4178) `void tab_set_op_net_budget_ms(tab *t, int ms)`
  - `tab_set_net_allowed` (function, line 4182) `void tab_set_net_allowed(tab *t, int allowed)`
  - `tab_set_lazy_ticks` (function, line 4187) `void tab_set_lazy_ticks(tab *t, int on)`
  - `tab_page_keep_view` (function, line 4192) `void tab_page_keep_view(tab_page *prev, tab_page *next)`
  - `tab_set_css_allowed` (function, line 4203) `void tab_set_css_allowed(tab *t, int allowed)`
  - `tab_last_subreq_stats` (function, line 4208) `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)`
  - `tab_set_identity` (function, line 4213) `void tab_set_identity(tab *t, const char *serialized)`
  - `tab_set_has_opener` (function, line 4221) `void tab_set_has_opener(tab *t, int on)`
  - `tab_set_frame_id` (function, line 4225) `void tab_set_frame_id(tab *t, int id)`
  - `tab_set_frame_names` (function, line 4230) `void tab_set_frame_names(tab *t, const char *names)`
  - `tab_set_viewport_w` (function, line 4236) `void tab_set_viewport_w(tab *t, int px)`
  - `tab_set_cookies` (function, line 4241) `void tab_set_cookies(tab *t, const char *cookies)`
  - `tab_subreq_permitted` (function, line 4247) `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)`
  - `tab_report_response_headers` (function, line 4261) `void tab_report_response_headers(const char *lines)`
  - `tab_report_final_url` (function, line 4275) `void tab_report_final_url(const char *url)`
  - `tab_take_final_url` (function, line 4280) `char *tab_take_final_url(void)`
  - `tab_inflight_request_headers` (function, line 4286) `const char *tab_inflight_request_headers(void)`
  - `tab_write_reply` (function, line 4292) `static int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,
          ...`
  - `tab_fetch_one` (function, line 4336) `static int tab_fetch_one(tab *t, const char *method, const char *url, const char *body, size_t bl...`
  - `tab_read_subreq_fields` (function, line 4344) `static int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,
 ...`
  - `tab_op_budget_us` (function, line 4355) `static int64_t tab_op_budget_us(const tab *t)`
  - `tab_note_css_served` (function, line 4359) `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,
 ...`
  - `tab_serve_subreq` (function, line 4375) `static int tab_serve_subreq(tab *t, int net_granted, int css_granted)`
  - `tab_net_fn_free` (function, line 4405) `static void tab_net_fn_free(void *p)`
  - `tab_batch_fill` (function, line 4412) `static int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs...`
  - `tab_batch_run_stable` (function, line 4420) `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)`
  - `tab_batch_run` (function, line 4428) `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)`
  - `tab_batch` (function, line 4438) `static sqb *tab_batch(tab *t)`
  - `tab_submit_async` (function, line 4461) `static int tab_submit_async(tab *t, int net_granted, int css_granted)`
  - `tab_serve_netwait` (function, line 4485) `static int tab_serve_netwait(tab *t)`
  - `tab_serve_media` (function, line 4516) `static int tab_serve_media(tab *t, int net_granted)`
  - `tab_take_preview` (function, line 4535) `static int tab_take_preview(tab *t)`
  - `tab_serve_tag` (function, line 4550) `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)`
  - `tab_batch_discard` (function, line 4560) `static void tab_batch_discard(tab *t)`
  - `hist_ops_free` (function, line 4568) `static void hist_ops_free(tab_hist_op *ops, size_t n)`
  - `is_activation_event` (function, line 4633) `static int is_activation_event(const char *type)`
  - `open_urls_free` (function, line 4642) `static void open_urls_free(char **u, size_t n)`
  - `read_opens` (function, line 4656) `static tab_status read_opens(tab *t, const char *page_url, int gesture,
                         ...`
  - `ws_ops_free` (function, line 4702) `static void ws_ops_free(tab_ws_op *ops, size_t n)`
  - `read_ws` (function, line 4711) `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)`
  - `read_scroll` (function, line 4778) `static tab_status read_scroll(tab *t, tab_page *out)`
  - `gate_js_nav` (function, line 4804) `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
       ...`
  - `tab_load` (function, line 4826) `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)`
  - `tab_set_preview` (function, line 4830) `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)`
  - `tab_set_cancel` (function, line 4836) `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)`
  - `wait_reply` (function, line 4844) `static int wait_reply(tab *t)`
  - `tab_load_ex` (function, line 4856) `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)`
  - `tab_load_full` (function, line 4860) `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
            ...`
  - `tab_click` (function, line 5079) `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)`
  - `do_click_at` (function, line 5083) `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...`
  - `tab_click_at` (function, line 5098) `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)`
  - `tab_tick` (function, line 5103) `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)`
  - `do_submit` (function, line 5113) `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)`
  - `tab_submit` (function, line 5141) `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)`
  - `tab_dispatch_event` (function, line 5189) `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const ch...`
  - `tab_dispatch_mouse` (function, line 5233) `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const ch...`
  - `tab_read_view` (function, line 5243) `tab_status tab_read_view(tab *t, tab_page *out)`
  - `tab_await_result` (function, line 5252) `static tab_status tab_await_result(tab *t)`
  - `tab_await_result_inner` (function, line 5260) `static tab_status tab_await_result_inner(tab *t)`
  - `tab_read_view_ex` (function, line 5269) `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)`
  - `tab_eval` (function, line 5391) `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)`
  - `tab_decode_image_op` (function, line 5432) `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,
        ...`
  - `tab_decode_image` (function, line 5479) `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)`
  - `tab_decode_image_data_url` (function, line 5486) `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)`
  - `tab_alive` (function, line 5500) `int tab_alive(const tab *t)`
  - `tab_child_pid` (function, line 5506) `pid_t tab_child_pid(const tab *t)`
  - `tab_close` (function, line 5510) `void tab_close(tab *t)`
  - `dispose_main` (function, line 5529) `static void *dispose_main(void *arg)`
  - `tab_dispose` (function, line 5531) `void tab_dispose(tab *t)`
  - `tab_page_free` (function, line 5539) `void tab_page_free(tab_page *p)`
  - `tab_eval_result_free` (function, line 5575) `void tab_eval_result_free(tab_eval_result *r)`
  - `tab_image_free` (function, line 5584) `void tab_image_free(tab_image *img)`
  - `tab_geometry_send` (function, line 5596) `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)`
  - `geometry_encode` (function, line 5614) `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)`
  - `tab_set_geometry` (function, line 5624) `tab_status tab_set_geometry(tab *t, const jg_table *g)`
  - `job_discard` (function, line 5638) `static void job_discard(tab *t)`
  - `tab_async_sync` (function, line 5651) `static void tab_async_sync(tab *t)`
  - `deliver_input` (function, line 5676) `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)`
  - `job_main` (function, line 5694) `static void *job_main(void *arg)`
  - `tab_async_fd` (function, line 5713) `int tab_async_fd(tab *t)`
  - `tab_async_busy` (function, line 5722) `int tab_async_busy(const tab *t)`
  - `tab_async_done` (function, line 5726) `int tab_async_done(const tab *t)`
  - `job_start` (function, line 5733) `static tab_status job_start(tab *t)`
  - `tab_tick_async` (function, line 5746) `tab_status tab_tick_async(tab *t, int elapsed_ms)`
  - `tab_input_async` (function, line 5756) `tab_status tab_input_async(tab *t, iq_item *in)`
  - `tab_geometry_async` (function, line 5771) `tab_status tab_geometry_async(tab *t, const jg_table *g)`
  - `tab_async_finish` (function, line 5786) `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)`
  - `tab_popstate` (function, line 5808) `tab_status tab_popstate(tab *t, int index, tab_page *out)`
  - `do_ws_event` (function, line 5815) `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
 ...`
  - `tab_ws_event` (function, line 5834) `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
       ...`
  - `tab_set_storage` (function, line 5840) `void tab_set_storage(tab *t, const char *blob, size_t len)`
  - `tab_anchor_free` (function, line 5853) `void tab_anchor_free(tab_anchor *a)`
  - `tab_anchor_query` (function, line 5859) `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                 ...`
  - `tab_anchor_query_ex` (function, line 5864) `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
              ...`
  - `unchanged` (function, line 289) `* is unchanged (spec/sheet_cache.md);`
  - `tab_async_join` (function, line 309) `static void tab_async_join(tab *t);`
  - `buffer` (function, line 811) `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...`
  - `blocks` (function, line 881) `* * The scalar fields are marshalled as bulk int32 blocks (head[6], block A[36], the * grid array, block B[26])...`
  - `does` (function, line 1986) `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js, net);`
  - `libraries` (function, line 2008) `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...`
  - `WHERE` (function, line 2178) `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...`
  - `content` (function, line 2255) `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...`
  - `page` (function, line 2263) `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...`
  - `once` (function, line 2311) `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);`
  - `write_full` (function, line 2341) `&& write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || write_full(wfd, text, xl) == 0) && write_view(wfd...`
  - `here` (function, line 2487) `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...`
  - `EPIPE` (function, line 2889) `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();`
  - `tzset` (function, line 2905) `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);`
  - `depth` (function, line 2920) `* defense in depth (seccomp already excludes open/socket/exec);`
  - `load` (function, line 3207) `* subresource requests this load (set per page: host in allow.conf AND js.conf);`
  - `tests` (function, line 3390) `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...`
  - `layout` (function, line 3504) `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....`
  - `column` (function, line 3515) `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...`
  - `fn` (function, line 4328) `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);`
  - `frames` (function, line 5249) `* TAG_SUBREQ frames (XHR/fetch/import()/script src) on the way: the same gated fetcher as the * load, net grant of...`
  - `_GNU_SOURCE` (macro, line 14) `#define _GNU_SOURCE`
  - `TAB_IOBUF_BYTES` (macro, line 68) `#define TAB_IOBUF_BYTES`
  - `write_full` (macro, line 122) `#define write_full(fd, buf, n)`
  - `read_full` (macro, line 123) `#define read_full(fd, buf, n)`
  - `TAB_SCREEN_W` (macro, line 146) `#define TAB_SCREEN_W`
  - `TAB_SCREEN_H` (macro, line 147) `#define TAB_SCREEN_H`
  - `TAB_WIRE_HEAD_N` (macro, line 151) `#define TAB_WIRE_HEAD_N`
  - `TAB_WIRE_A_N` (macro, line 152) `#define TAB_WIRE_A_N`
  - `TAB_WIRE_B_N` (macro, line 153) `#define TAB_WIRE_B_N`
  - `TAB_WIRE_BOX_F_N` (macro, line 154) `#define TAB_WIRE_BOX_F_N`
  - `TAB_WIRE_GRID_N` (macro, line 155) `#define TAB_WIRE_GRID_N`
  - `TAB_MAX_RUNS` (macro, line 174) `#define TAB_MAX_RUNS`
  - `PV_MAX_CONTAINERS_WIRE` (macro, line 178) `#define PV_MAX_CONTAINERS_WIRE`
  - `TAB_MAX_URL` (macro, line 181) `#define TAB_MAX_URL`
  - `TAB_MAX_WS_MSG` (macro, line 195) `#define TAB_MAX_WS_MSG`
  - `TAB_MAX_STORAGE` (macro, line 199) `#define TAB_MAX_STORAGE`
  - `TAB_MAX_HIST_OPS` (macro, line 203) `#define TAB_MAX_HIST_OPS`
  - `TAB_MAX_HIST_BYTES` (macro, line 204) `#define TAB_MAX_HIST_BYTES`
  - `TAB_FRAME_OPENER_BIT` (macro, line 206) `#define TAB_FRAME_OPENER_BIT`
  - `TAB_MAX_OPEN_BYTES` (macro, line 207) `#define TAB_MAX_OPEN_BYTES`
  - `TAB_MAX_GEOM_WORDS` (macro, line 210) `#define TAB_MAX_GEOM_WORDS`
  - `TAB_MAX_ASYNC_PENDING` (macro, line 224) `#define TAB_MAX_ASYNC_PENDING`
  - `TAB_MAX_NET_ROUNDS` (macro, line 225) `#define TAB_MAX_NET_ROUNDS`
  - `TAB_ASYNC_THREADS` (macro, line 226) `#define TAB_ASYNC_THREADS`
  - `TAB_MAX_BATCH_BYTES` (macro, line 227) `#define TAB_MAX_BATCH_BYTES`
  - `TAB_MAX_SUBREQ` (macro, line 231) `#define TAB_MAX_SUBREQ`
  - `TAB_MAX_SUBRESOURCE` (macro, line 232) `#define TAB_MAX_SUBRESOURCE`
  - `TAB_MAX_JS_JOBS` (macro, line 233) `#define TAB_MAX_JS_JOBS`
  - `TAB_CQ_REDERIVE_MAX` (macro, line 314) `#define TAB_CQ_REDERIVE_MAX`
  - `TAB_MAX_EXTERN_CSS` (macro, line 1423) `#define TAB_MAX_EXTERN_CSS`
  - `TAB_CANCEL_POLL_MS` (macro, line 4843) `#define TAB_CANCEL_POLL_MS`
- Depends on: `include/anchor.h`, `include/anti_fp.h`, `include/box_tree.h`, `include/css.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_gradient.h`, `include/css_import.h`, `include/data_url.h`, `include/dom.h`, `include/flex_layout.h`, `include/freebug.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/identity.h`, `include/image_decode.h`, `include/import_map.h`, `include/js_canvas.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_media.h`, `include/js_native.h`, `include/js_sandbox.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/link_nav.h`, `include/media_frames.h`, `include/os_sandbox.h`, `include/page_view.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/sheet_cache.h`, `include/subreq_batch.h`, `include/svg_raster.h`, `include/tab.h`, `include/url.h`, `include/util.h`, `include/wamr_glue.h`, `include/web_storage.h`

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


Next: [KB_src_p11.md](KB_src_p11.md)
