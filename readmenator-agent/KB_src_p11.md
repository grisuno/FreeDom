# Subsystem: src (page 11 of 12)
Previous: [KB_src_p10.md](KB_src_p10.md)

## src/subreq_batch.c
- Doc: subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md.
- Layer: utility
- Language: c
- Symbols:
  - `sqb_job` (struct, line 11)
  - `sqb` (struct, line 23)
  - `dup_n` (function, line 37) `static char *dup_n(const char *s, size_t n)`
  - `res_clear` (function, line 46) `static void res_clear(sqb_res *r)`
  - `job_free` (function, line 51) `static void job_free(sqb_job *j)`
  - `batch_destroy` (function, line 58) `static void batch_destroy(sqb *b)`
  - `job_main` (function, line 65) `static void *job_main(void *arg)`
  - `sqb_new` (function, line 97) `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx)`
  - `sqb_new_owned` (function, line 101) `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *))`
  - `sqb_submit` (function, line 127) `int sqb_submit(sqb *b, int refused, const sqb_req *req)`
  - `sqb_count` (function, line 154) `size_t sqb_count(const sqb *b)`
  - `sqb_wait_all` (function, line 156) `void sqb_wait_all(sqb *b)`
  - `all_done_locked` (function, line 164) `static int all_done_locked(const sqb *b)`
  - `sqb_wait_ready` (function, line 169) `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap)`
  - `sqb_remove` (function, line 191) `void sqb_remove(sqb *b, const size_t *idx, size_t k)`
  - `sqb_result` (function, line 213) `const sqb_res *sqb_result(const sqb *b, size_t i)`
  - `sqb_reset` (function, line 217) `void sqb_reset(sqb *b)`
  - `sqb_abandon` (function, line 224) `void sqb_abandon(sqb *b)`
  - `sqb_free` (function, line 247) `void sqb_free(sqb *b)`
  - `_GNU_SOURCE` (macro, line 2) `#define _GNU_SOURCE`
- Depends on: `include/subreq_batch.h`

## src/svg_paint.c
- Doc: svg_paint — Cairo back end for the shapes svg_render extracted.
- Layer: utility
- Language: c
- Symbols:
  - `svp_alpha` (function, line 31) `static double svp_alpha(int opacity, int paint_opacity)`
  - `svp_rect_path` (function, line 38) `static void svp_rect_path(cairo_t *cr, const sv_shape *sh)`
  - `svp_shape_path` (function, line 73) `static void svp_shape_path(cairo_t *cr, const sv_image *img, const sv_shape *sh)`
  - `svp_draw_text` (function, line 126) `static void svp_draw_text(cairo_t *cr, const sv_shape *sh, int current_rgb)`
  - `svp_draw` (function, line 139) `void svp_draw(cairo_t *cr, const sv_image *img,
              double x, double y, double w, doubl...`
  - `svp_draw_ex` (function, line 144) `void svp_draw_ex(cairo_t *cr, const sv_image *img,
                 double x, double y, double w,...`
- Depends on: `include/css_color.h`, `include/freedom_config.h`, `include/svg_paint.h`

## src/svg_raster.c
- Doc: svg_raster -- SVG served as an image, rasterized inside the confined worker. spec/svg_raster.md.
- Layer: utility
- Language: c
- Symbols:
  - `sr_ws` (function, line 14) `static int sr_ws(uint8_t c)`
  - `sr_skip_past` (function, line 18) `static size_t sr_skip_past(const uint8_t *b, size_t i, size_t n, const char *end)`
  - `sr_sniff` (function, line 25) `int sr_sniff(const uint8_t *bytes, size_t len)`
  - `sr_rasterize` (function, line 50) `img_status sr_rasterize(const uint8_t *bytes, size_t len, img_pixels *out)`
- Depends on: `include/svg_paint.h`, `include/svg_raster.h`, `include/svg_render.h`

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
- Doc: tab_write_full: The buffered pipe I/O of the tab protocol.
- Layer: utility
- Language: c
- Symbols:
  - `tab_wflush` (function, line 17) `int tab_wflush(void)`
  - `tab_write_full` (function, line 28) `int tab_write_full(int fd, const void *buf, size_t n)`
  - `tab_read_full` (function, line 40) `int tab_read_full(int fd, void *buf, size_t n)`
  - `clip_pm_ok` (function, line 68) `static int clip_pm_ok(int32_t v)`
  - `rad_len_ok` (function, line 74) `static int rad_len_ok(int32_t v, int dflt)`
  - `parse_worker_fd` (function, line 84) `static int parse_worker_fd(const char *s, int *out)`
  - `tab_parse_worker_args` (function, line 96) `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)`
  - `tab_worker_dispatch` (function, line 106) `void tab_worker_dispatch(int argc, char **argv)`
  - `ignore_sigpipe` (function, line 116) `void ignore_sigpipe(void)`
  - `tab_refresh_alive` (function, line 123) `void tab_refresh_alive(tab *t)`
  - `read_field` (function, line 142) `int read_field(int fd, char **out, size_t *out_len)`
  - `read_view` (function, line 155) `int read_view(int fd, pv_view **out)`
  - `read_view_raw` (function, line 163) `static int read_view_raw(int fd, pv_view **out)`
  - `read_console` (function, line 745) `int read_console(int fd, fb_buffer *out)`
  - `write_op` (function, line 783) `int write_op(tab *t, uint8_t op)`
  - `send_request` (function, line 790) `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)`
  - `io_failure` (function, line 800) `tab_status io_failure(tab *t)`
  - `lifeline_forked` (function, line 810) `static void lifeline_forked(void)`
  - `lifeline_open` (function, line 814) `static void lifeline_open(void)`
  - `lifeline_hold` (function, line 828) `static void lifeline_hold(void)`
  - `exec_worker_child` (function, line 843) `static void exec_worker_child(int rfd, int wfd)`
  - `spawn_worker` (function, line 870) `static tab_status spawn_worker(tab_spawned *sp)`
  - `reap_spawned` (function, line 901) `static void reap_spawned(const tab_spawned *sp, int kill_it)`
  - `adopt_worker` (function, line 910) `static tab_status adopt_worker(const tab_spawned *sp, tab **out)`
  - `tab_prewarm` (function, line 932) `void tab_prewarm(void)`
  - `tab_prewarmed` (function, line 938) `int tab_prewarmed(void)`
  - `tab_prewarmed_pid` (function, line 945) `int tab_prewarmed_pid(void)`
  - `tab_shutdown_spare` (function, line 952) `void tab_shutdown_spare(void)`
  - `tab_open` (function, line 961) `tab_status tab_open(tab **out)`
  - `tab_set_media_decoder` (function, line 984) `void tab_set_media_decoder(tab *t, tab_media_fn fn)`
  - `tab_set_fetcher` (function, line 988) `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)`
  - `tab_retire_batch` (function, line 994) `void tab_retire_batch(tab *t)`
  - `tab_set_async_fetcher` (function, line 1005) `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))`
  - `tab_set_css_sink` (function, line 1013) `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)`
  - `tab_set_op_net_budget_ms` (function, line 1019) `void tab_set_op_net_budget_ms(tab *t, int ms)`
  - `tab_set_net_allowed` (function, line 1023) `void tab_set_net_allowed(tab *t, int allowed)`
  - `tab_set_lazy_ticks` (function, line 1028) `void tab_set_lazy_ticks(tab *t, int on)`
  - `tab_page_keep_view` (function, line 1033) `void tab_page_keep_view(tab_page *prev, tab_page *next)`
  - `tab_set_css_allowed` (function, line 1044) `void tab_set_css_allowed(tab *t, int allowed)`
  - `tab_last_subreq_stats` (function, line 1049) `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)`
  - `tab_set_identity` (function, line 1054) `void tab_set_identity(tab *t, const char *serialized)`
  - `tab_set_has_opener` (function, line 1062) `void tab_set_has_opener(tab *t, int on)`
  - `tab_set_frame_id` (function, line 1066) `void tab_set_frame_id(tab *t, int id)`
  - `tab_set_frame_names` (function, line 1071) `void tab_set_frame_names(tab *t, const char *names)`
  - `tab_set_viewport_w` (function, line 1077) `void tab_set_viewport_w(tab *t, int px)`
  - `tab_set_cookies` (function, line 1082) `void tab_set_cookies(tab *t, const char *cookies)`
  - `tab_subreq_permitted` (function, line 1088) `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)`
  - `tab_report_response_headers` (function, line 1102) `void tab_report_response_headers(const char *lines)`
  - `tab_report_final_url` (function, line 1116) `void tab_report_final_url(const char *url)`
  - `tab_take_final_url` (function, line 1121) `char *tab_take_final_url(void)`
  - `tab_inflight_request_headers` (function, line 1127) `const char *tab_inflight_request_headers(void)`
  - `tab_write_reply` (function, line 1133) `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,
                 ...`
  - `tab_fetch_one` (function, line 1177) `int tab_fetch_one(tab *t, const char *method, const char *url, const char *body, size_t blen,
   ...`
  - `tab_read_subreq_fields` (function, line 1185) `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,
        ...`
  - `tab_op_budget_us` (function, line 1196) `int64_t tab_op_budget_us(const tab *t)`
  - `tab_note_css_served` (function, line 1200) `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,
 ...`
  - `tab_serve_subreq` (function, line 1216) `int tab_serve_subreq(tab *t, int net_granted, int css_granted)`
  - `tab_net_fn_free` (function, line 1241) `void tab_net_fn_free(void *p)`
  - `tab_batch_fill` (function, line 1248) `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,
     ...`
  - `tests` (function, line 238) `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...`
  - `layout` (function, line 352) `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....`
  - `column` (function, line 363) `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...`
  - `fn` (function, line 1169) `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);`
  - `_GNU_SOURCE` (macro, line 8) `#define _GNU_SOURCE`
- Depends on: `src/tab_internal.h`

## src/tab_child.c
- Doc: child_cq_width: pv_cq_src.width: the element's laid-out border-box width from the last geometry...
- Layer: utility
- Language: c
- Symbols:
  - `child_cq_width` (function, line 15) `static int child_cq_width(void *ctx, dom_node_id node)`
  - `child_cq` (function, line 29) `pv_cq_src *child_cq(child_state *cs)`
  - `child_sheets` (function, line 55) `shc_cache *child_sheets(child_state *cs)`
  - `child_reset_page` (function, line 60) `void child_reset_page(child_state *cs)`
  - `sig_mix` (function, line 82) `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)`
  - `computed_signature` (function, line 90) `static uint64_t computed_signature(const dom_index *idx)`
  - `child_computed_style` (function, line 133) `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,
                         ...`
  - `net_reply_free` (function, line 190) `static void net_reply_free(net_reply *r)`
  - `child_write_subreq` (function, line 193) `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url,
...`
  - `child_read_reply` (function, line 218) `static int child_read_reply(child_state *cs, net_reply *out)`
  - `child_fetch` (function, line 246) `int child_fetch(void *vctx, const char *method, const char *url,
                       const cha...`
  - `fd_read_io` (function, line 261) `static int fd_read_io(void *c, void *buf, size_t n)`
  - `fd_write_io` (function, line 262) `int fd_write_io(void *c, void *buf, size_t n)`
  - `child_media_frames` (function, line 267) `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)`
  - `child_fetch_async` (function, line 281) `static int child_fetch_async(void *vctx, const char *method, const char *url,
                   ...`
  - `child_net_drain` (function, line 297) `void child_net_drain(child_state *cs, int settle_ms)`
  - `child_start_parser_async` (function, line 341) `int child_start_parser_async(child_state *cs, const char *src)`
  - `prof_now_ms` (function, line 376) `double prof_now_ms(void)`
  - `prof_on` (function, line 381) `int prof_on(void)`
  - `prof_lap` (function, line 386) `void prof_lap(const char *what, double *t0)`
  - `run_js` (function, line 397) `* regardless of run_js (a no-JS load simply never records a request). */
/* Installs the page-ind...`
  - `child_load` (function, line 424) `int child_load(child_state *cs, const char *html, size_t len, int run_js,
                      i...`
  - `write_field` (function, line 529) `static int write_field(int fd, const char *s)`
  - `write_view` (function, line 535) `int write_view(int wfd, const pv_view *v)`
  - `write_view_raw` (function, line 546) `static int write_view_raw(int wfd, const pv_view *v)`
  - `FB_MAX_FILE_BYTES` (function, line 996) `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify
 * the stream. ...`
  - `budget_remaining_ms` (function, line 1026) `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)`
  - `ctype_is_javascript` (function, line 1040) `int ctype_is_javascript(const char *ctype)`
  - `ctype_is_css` (function, line 1049) `int ctype_is_css(const char *ctype)`
  - `log_external_skip` (function, line 1057) `void log_external_skip(fb_buffer *log, const char *kind, const char *why,
                       ...`
  - `run` (function, line 1070) `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).
 * Call after every ...`
  - `buffer` (function, line 493) `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `src/tab_internal.h`

## src/tab_child_ev.c
- Doc: write_ws: Writes the WebSocket block of a response: [n:int32] then per op *...
- Layer: utility
- Language: c
- Symbols:
  - `write_ws` (function, line 17) `int write_ws(int wfd, child_state *cs)`
  - `write_storage` (function, line 34) `int write_storage(int wfd, child_state *cs)`
  - `write_opens` (function, line 48) `int write_opens(int wfd, child_state *cs)`
  - `child_next_timer_ms` (function, line 60) `int32_t child_next_timer_ms(child_state *cs)`
  - `child_handle_mutation` (function, line 71) `static void child_handle_mutation(int wfd, child_state *cs, int is_tick,
                        ...`
  - `child_reply_after_event` (function, line 81) `static void child_reply_after_event(int wfd, child_state *cs, int default_action)`
  - `child_handle_mutation_ex` (function, line 88) `static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,
                     ...`
  - `child_handle_click` (function, line 208) `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)`
  - `navigation` (function, line 214) `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written
 * befo...`
  - `child_handle_event` (function, line 256) `static void child_handle_event(int wfd, child_state *cs)`
  - `child_handle_mouse` (function, line 302) `static void child_handle_mouse(int wfd, child_state *cs)`
  - `geom_parent` (function, line 333) `static dom_node_id geom_parent(void *ctx, dom_node_id n)`
  - `child_handle_geom` (function, line 341) `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)`
  - `child_handle_submit` (function, line 368) `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)`
  - `child_handle_eval` (function, line 401) `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)`
  - `child_attach_canvases` (function, line 443) `void child_attach_canvases(js_context *js, pv_view *v)`
  - `child_handle_decode_image` (function, line 456) `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)`
  - `child_handle_decode_image_data` (function, line 483) `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)`
  - `gen_session_key` (function, line 503) `static uint64_t gen_session_key(void)`
  - `tab_worker_run` (function, line 523) `void tab_worker_run(int rfd, int wfd)`
  - `here` (function, line 129) `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...`
  - `tab_write_full` (function, line 188) `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`
  - `EPIPE` (function, line 525) `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();`
  - `tzset` (function, line 541) `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);`
  - `depth` (function, line 556) `* defense in depth (seccomp already excludes open/socket/exec);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `src/tab_internal.h`

## src/tab_child_js.c
- Doc: tab_url_resolve: Plain URL resolution of ref against base (https, or a local file confined to...
- Layer: utility
- Language: c
- Symbols:
  - `tab_url_resolve` (function, line 19) `static int tab_url_resolve(void *ctx, const char *base, const char *ref,
                        ...`
  - `tab_mod_resolve` (function, line 28) `static int tab_mod_resolve(void *host, const char *base, const char *spec,
                      ...`
  - `tab_mod_fetch` (function, line 58) `static char *tab_mod_fetch(void *host, const char *url, size_t *len)`
  - `write_history` (function, line 80) `int write_history(int wfd, child_state *cs)`
  - `write_scroll` (function, line 111) `int write_scroll(int wfd, child_state *cs)`
  - `css_text_put` (function, line 150) `static int css_text_put(css_text *t, const char *s, size_t n)`
  - `css_text_emit` (function, line 167) `static int css_text_emit(void *ctx, const char *s, size_t n)`
  - `css_text_wrap` (function, line 203) `static int css_text_wrap(css_text *t, const ci_import *cond)`
  - `sheet_expand` (function, line 232) `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,
       ...`
  - `sheets` (function, line 299) `* sheets (their own text is read from the DOM by page_view). Every failure is
 * fail-open for th...`
  - `child_prescript_view` (function, line 363) `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,
             ...`
  - `child_send_preview` (function, line 395) `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)`
  - `child_handle_load` (function, line 417) `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,
                  ...`
  - `swap` (function, line 849) `* display:none hiding an element via class swap (CSS, not
     * DOM removal). */
    if (ok && v...`
  - `does` (function, line 515) `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js, net);`
  - `libraries` (function, line 537) `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...`
  - `buffer` (function, line 595) `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...`
  - `WHERE` (function, line 707) `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...`
  - `content` (function, line 784) `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...`
  - `page` (function, line 792) `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...`
  - `once` (function, line 840) `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);`
  - `tab_write_full` (function, line 870) `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `src/tab_internal.h`

## src/tab_internal.h
- Doc: tab_iobuf: Batched pipe I/O for the view codec. write_view/read_view move one int32 block and...
- Layer: utility
- Language: h
- Symbols:
  - `tab_iobuf` (struct, line 63)
  - `child_state` (struct, line 171)
  - `net_reply` (struct, line 242)
  - `css_text` (struct, line 257)
  - `tab` (struct, line 265)
  - `tab_net_fn` (struct, line 337)
  - `tab_spawned` (struct, line 328)
  - `fd` (type_alias, line 63) `typedef struct tab_iobuf { int fd;`
  - `status` (type_alias, line 242) `typedef struct net_reply { int32_t status;`
  - `fn` (type_alias, line 337) `typedef struct tab_net_fn { tab_fetch_fn fn;`
  - `unchanged` (function, line 216) `* is unchanged (spec/sheet_cache.md);`
  - `load` (function, line 272) `* subresource requests this load (set per page: host in allow.conf AND js.conf);`
  - `tab_wflush` (function, line 346) `int tab_wflush(void);`
  - `tab_write_full` (function, line 347) `int tab_write_full(int fd, const void *buf, size_t n);`
  - `tab_read_full` (function, line 348) `int tab_read_full(int fd, void *buf, size_t n);`
  - `child_cq` (function, line 350) `pv_cq_src *child_cq(child_state *cs);`
  - `child_cq_geometry_changed` (function, line 351) `void child_cq_geometry_changed(child_state *cs);`
  - `child_sheets` (function, line 352) `shc_cache *child_sheets(child_state *cs);`
  - `child_reset_page` (function, line 353) `void child_reset_page(child_state *cs);`
  - `child_computed_style` (function, line 354) `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited);`
  - `child_computed` (function, line 356) `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);`
  - `child_fetch` (function, line 357) `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...`
  - `fd_write_io` (function, line 361) `int fd_write_io(void *c, void *buf, size_t n);`
  - `child_media_frames` (function, line 362) `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);`
  - `child_net_drain` (function, line 363) `void child_net_drain(child_state *cs, int settle_ms);`
  - `child_start_parser_async` (function, line 364) `int child_start_parser_async(child_state *cs, const char *src);`
  - `prof_now_ms` (function, line 365) `double prof_now_ms(void);`
  - `prof_on` (function, line 366) `int prof_on(void);`
  - `prof_lap` (function, line 367) `void prof_lap(const char *what, double *t0);`
  - `child_prepare_js` (function, line 368) `void child_prepare_js(child_state *cs);`
  - `child_load` (function, line 369) `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);`
  - `write_view` (function, line 371) `int write_view(int wfd, const pv_view *v);`
  - `write_console` (function, line 372) `int write_console(int wfd, const fb_buffer *log);`
  - `budget_remaining_ms` (function, line 373) `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);`
  - `ctype_is_javascript` (function, line 374) `int ctype_is_javascript(const char *ctype);`
  - `ctype_is_css` (function, line 375) `int ctype_is_css(const char *ctype);`
  - `log_external_skip` (function, line 376) `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);`
  - `inject_video_into_view` (function, line 378) `void inject_video_into_view(child_state *cs, pv_view **vp);`
  - `data_script` (function, line 379) `char *data_script(const char *url, size_t *len);`
  - `write_history` (function, line 380) `int write_history(int wfd, child_state *cs);`
  - `child_scroll_margins` (function, line 381) `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);`
  - `write_scroll` (function, line 382) `int write_scroll(int wfd, child_state *cs);`
  - `child_handle_load` (function, line 383) `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...`
  - `write_ws` (function, line 387) `int write_ws(int wfd, child_state *cs);`
  - `write_storage` (function, line 388) `int write_storage(int wfd, child_state *cs);`
  - `write_opens` (function, line 389) `int write_opens(int wfd, child_state *cs);`
  - `child_next_timer_ms` (function, line 390) `int32_t child_next_timer_ms(child_state *cs);`
  - `child_attach_canvases` (function, line 391) `void child_attach_canvases(js_context *js, pv_view *v);`
  - `tab_worker_run` (function, line 392) `void tab_worker_run(int rfd, int wfd);`
  - `ignore_sigpipe` (function, line 393) `void ignore_sigpipe(void);`
  - `tab_refresh_alive` (function, line 394) `void tab_refresh_alive(tab *t);`
  - `read_field` (function, line 395) `int read_field(int fd, char **out, size_t *out_len);`
  - `read_view` (function, line 396) `int read_view(int fd, pv_view **out);`
  - `read_console` (function, line 397) `int read_console(int fd, fb_buffer *out);`
  - `write_op` (function, line 398) `int write_op(tab *t, uint8_t op);`
  - `tab_retire_batch` (function, line 401) `void tab_retire_batch(tab *t);`
  - `tab_subreq_permitted` (function, line 402) `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);`
  - `tab_write_reply` (function, line 403) `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...`
  - `tab_fetch_with` (function, line 405) `int tab_fetch_with(tab_fetch_fn fn, void *fctx, const char *method, const char *url, const char *body, size_t blen...`
  - `tab_fetch_one` (function, line 408) `int tab_fetch_one(tab *t, const char *method, const char *url, const char *body, size_t blen, const char *rawh, int...`
  - `tab_read_subreq_fields` (function, line 411) `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);`
  - `tab_op_budget_us` (function, line 413) `int64_t tab_op_budget_us(const tab *t);`
  - `tab_serve_subreq` (function, line 414) `int tab_serve_subreq(tab *t, int net_granted, int css_granted);`
  - `tab_net_fn_free` (function, line 415) `void tab_net_fn_free(void *p);`
  - `tab_batch_fill` (function, line 416) `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);`
  - `tl_rbuf` (variable, line 344) `extern _Thread_local tab_iobuf tl_rbuf;`
  - `tl_wbuf` (variable, line 345) `extern _Thread_local tab_iobuf tl_wbuf;`
  - `FREEDOM_TAB_INTERNAL_H` (macro, line 7) `#define FREEDOM_TAB_INTERNAL_H`
  - `TAB_IOBUF_BYTES` (macro, line 62) `#define TAB_IOBUF_BYTES`
  - `TAB_SCREEN_W` (macro, line 88) `#define TAB_SCREEN_W`
  - `TAB_SCREEN_H` (macro, line 89) `#define TAB_SCREEN_H`
  - `TAB_WIRE_HEAD_N` (macro, line 93) `#define TAB_WIRE_HEAD_N`
  - `TAB_WIRE_A_N` (macro, line 94) `#define TAB_WIRE_A_N`
  - `TAB_WIRE_B_N` (macro, line 95) `#define TAB_WIRE_B_N`
  - `TAB_WIRE_BOX_F_N` (macro, line 96) `#define TAB_WIRE_BOX_F_N`
  - `TAB_WIRE_GRID_N` (macro, line 97) `#define TAB_WIRE_GRID_N`
  - `TAB_MAX_RUNS` (macro, line 101) `#define TAB_MAX_RUNS`
  - `PV_MAX_CONTAINERS_WIRE` (macro, line 105) `#define PV_MAX_CONTAINERS_WIRE`
  - `TAB_MAX_URL` (macro, line 108) `#define TAB_MAX_URL`
  - `TAB_MAX_WS_MSG` (macro, line 122) `#define TAB_MAX_WS_MSG`
  - `TAB_MAX_STORAGE` (macro, line 126) `#define TAB_MAX_STORAGE`
  - `TAB_MAX_HIST_OPS` (macro, line 130) `#define TAB_MAX_HIST_OPS`
  - `TAB_MAX_HIST_BYTES` (macro, line 131) `#define TAB_MAX_HIST_BYTES`
  - `TAB_FRAME_OPENER_BIT` (macro, line 133) `#define TAB_FRAME_OPENER_BIT`
  - `TAB_MAX_OPEN_BYTES` (macro, line 134) `#define TAB_MAX_OPEN_BYTES`
  - `TAB_MAX_GEOM_WORDS` (macro, line 137) `#define TAB_MAX_GEOM_WORDS`
  - `TAB_MAX_ASYNC_PENDING` (macro, line 151) `#define TAB_MAX_ASYNC_PENDING`
  - `TAB_MAX_NET_ROUNDS` (macro, line 152) `#define TAB_MAX_NET_ROUNDS`
  - `TAB_ASYNC_THREADS` (macro, line 153) `#define TAB_ASYNC_THREADS`
  - `TAB_MAX_BATCH_BYTES` (macro, line 154) `#define TAB_MAX_BATCH_BYTES`
  - `TAB_MAX_SUBREQ` (macro, line 158) `#define TAB_MAX_SUBREQ`
  - `TAB_MAX_SUBRESOURCE` (macro, line 159) `#define TAB_MAX_SUBRESOURCE`
  - `TAB_MAX_JS_JOBS` (macro, line 160) `#define TAB_MAX_JS_JOBS`
  - `TAB_CQ_REDERIVE_MAX` (macro, line 233) `#define TAB_CQ_REDERIVE_MAX`
  - `TAB_MAX_EXTERN_CSS` (macro, line 253) `#define TAB_MAX_EXTERN_CSS`
  - `TAB_CANCEL_POLL_MS` (macro, line 340) `#define TAB_CANCEL_POLL_MS`
- Depends on: `include/anchor.h`, `include/anti_fp.h`, `include/box_tree.h`, `include/css.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_gradient.h`, `include/css_import.h`, `include/data_url.h`, `include/dom.h`, `include/flex_layout.h`, `include/freebug.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/identity.h`, `include/image_decode.h`, `include/import_map.h`, `include/js_canvas.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_media.h`, `include/js_native.h`, `include/js_sandbox.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/link_nav.h`, `include/media_frames.h`, `include/os_sandbox.h`, `include/page_view.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/sheet_cache.h`, `include/subreq_batch.h`, `include/svg_raster.h`, `include/tab.h`, `include/url.h`, `include/util.h`, `include/wamr_glue.h`, `include/web_storage.h`
- Imported by: `src/tab.c`, `src/tab_child.c`, `src/tab_child_ev.c`, `src/tab_child_js.c`, `src/tab_parent.c`

## src/tab_parent.c
- Doc: tab_batch: The batch, created on first use: with a stable fetcher it owns a copy of the pair and...
- Layer: utility
- Language: c
- Symbols:
  - `tab_batch_run_stable` (function, line 26) `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)`
  - `tab_batch_run` (function, line 34) `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)`
  - `tab_batch` (function, line 44) `static sqb *tab_batch(tab *t)`
  - `tab_submit_async` (function, line 67) `static int tab_submit_async(tab *t, int net_granted, int css_granted)`
  - `tab_serve_netwait` (function, line 91) `static int tab_serve_netwait(tab *t)`
  - `tab_serve_media` (function, line 122) `static int tab_serve_media(tab *t, int net_granted)`
  - `tab_take_preview` (function, line 141) `static int tab_take_preview(tab *t)`
  - `tab_serve_tag` (function, line 156) `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)`
  - `tab_batch_discard` (function, line 166) `static void tab_batch_discard(tab *t)`
  - `hist_ops_free` (function, line 174) `static void hist_ops_free(tab_hist_op *ops, size_t n)`
  - `is_activation_event` (function, line 239) `static int is_activation_event(const char *type)`
  - `open_urls_free` (function, line 248) `static void open_urls_free(char **u, size_t n)`
  - `read_opens` (function, line 259) `static tab_status read_opens(tab *t, const char *page_url, int gesture,
                         ...`
  - `ws_ops_free` (function, line 305) `static void ws_ops_free(tab_ws_op *ops, size_t n)`
  - `read_ws` (function, line 314) `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)`
  - `read_scroll` (function, line 381) `static tab_status read_scroll(tab *t, tab_page *out)`
  - `gate_js_nav` (function, line 407) `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
       ...`
  - `tab_load` (function, line 429) `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)`
  - `tab_set_preview` (function, line 433) `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)`
  - `tab_set_cancel` (function, line 439) `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)`
  - `wait_reply` (function, line 444) `static int wait_reply(tab *t)`
  - `tab_load_ex` (function, line 456) `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)`
  - `tab_load_full` (function, line 460) `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
            ...`
  - `tab_click` (function, line 679) `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)`
  - `do_click_at` (function, line 683) `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...`
  - `tab_click_at` (function, line 698) `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)`
  - `tab_tick` (function, line 703) `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)`
  - `do_submit` (function, line 713) `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)`
  - `tab_submit` (function, line 741) `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)`
  - `tab_dispatch_event` (function, line 789) `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const ch...`
  - `tab_dispatch_mouse` (function, line 833) `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const ch...`
  - `tab_read_view` (function, line 843) `tab_status tab_read_view(tab *t, tab_page *out)`
  - `tab_await_result` (function, line 847) `static tab_status tab_await_result(tab *t)`
  - `tab_await_result_inner` (function, line 855) `static tab_status tab_await_result_inner(tab *t)`
  - `tab_read_view_ex` (function, line 864) `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)`
  - `tab_eval` (function, line 986) `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)`
  - `tab_decode_image_op` (function, line 1027) `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,
        ...`
  - `tab_decode_image` (function, line 1074) `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)`
  - `tab_decode_image_data_url` (function, line 1081) `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)`
  - `tab_alive` (function, line 1095) `int tab_alive(const tab *t)`
  - `tab_child_pid` (function, line 1101) `pid_t tab_child_pid(const tab *t)`
  - `tab_close` (function, line 1105) `void tab_close(tab *t)`
  - `dispose_main` (function, line 1124) `static void *dispose_main(void *arg)`
  - `tab_dispose` (function, line 1126) `void tab_dispose(tab *t)`
  - `tab_page_free` (function, line 1134) `void tab_page_free(tab_page *p)`
  - `tab_eval_result_free` (function, line 1170) `void tab_eval_result_free(tab_eval_result *r)`
  - `tab_image_free` (function, line 1179) `void tab_image_free(tab_image *img)`
  - `tab_geometry_send` (function, line 1191) `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)`
  - `geometry_encode` (function, line 1209) `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)`
  - `tab_set_geometry` (function, line 1219) `tab_status tab_set_geometry(tab *t, const jg_table *g)`
  - `job_discard` (function, line 1233) `static void job_discard(tab *t)`
  - `tab_async_sync` (function, line 1246) `static void tab_async_sync(tab *t)`
  - `deliver_input` (function, line 1268) `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)`
  - `job_main` (function, line 1286) `static void *job_main(void *arg)`
  - `tab_async_fd` (function, line 1305) `int tab_async_fd(tab *t)`
  - `tab_async_busy` (function, line 1314) `int tab_async_busy(const tab *t)`
  - `tab_async_done` (function, line 1318) `int tab_async_done(const tab *t)`
  - `job_start` (function, line 1325) `static tab_status job_start(tab *t)`
  - `tab_tick_async` (function, line 1338) `tab_status tab_tick_async(tab *t, int elapsed_ms)`
  - `tab_input_async` (function, line 1348) `tab_status tab_input_async(tab *t, iq_item *in)`
  - `tab_geometry_async` (function, line 1363) `tab_status tab_geometry_async(tab *t, const jg_table *g)`
  - `tab_async_finish` (function, line 1378) `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)`
  - `tab_popstate` (function, line 1400) `tab_status tab_popstate(tab *t, int index, tab_page *out)`
  - `do_ws_event` (function, line 1407) `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
 ...`
  - `tab_ws_event` (function, line 1426) `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
       ...`
  - `tab_set_storage` (function, line 1432) `void tab_set_storage(tab *t, const char *blob, size_t len)`
  - `tab_anchor_free` (function, line 1445) `void tab_anchor_free(tab_anchor *a)`
  - `tab_anchor_query` (function, line 1451) `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                 ...`
  - `tab_anchor_query_ex` (function, line 1456) `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
              ...`
  - `tab_async_join` (function, line 19) `static void tab_async_join(tab *t);`
  - `tab_write_full` (function, line 1196) `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `src/tab_internal.h`


Next: [KB_src_p12.md](KB_src_p12.md)
