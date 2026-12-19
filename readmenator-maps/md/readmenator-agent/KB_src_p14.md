# Subsystem: src (page 14 of 16)
Previous: [KB_src_p13.md](KB_src_p13.md)

## src/tab.c
- Doc: tab_write_full: The buffered pipe I/O of the tab protocol.
- Layer: utility
- Language: c
- Symbols:
  - `tab_wflush` (function, line 18) `int tab_wflush(void)`
  - `tab_write_full` (function, line 29) `int tab_write_full(int fd, const void *buf, size_t n)`
  - `tab_read_full` (function, line 41) `int tab_read_full(int fd, void *buf, size_t n)`
  - `clip_pm_ok` (function, line 69) `static int clip_pm_ok(int32_t v)`
  - `rad_len_ok` (function, line 75) `static int rad_len_ok(int32_t v, int dflt)`
  - `parse_worker_fd` (function, line 85) `static int parse_worker_fd(const char *s, int *out)`
  - `tab_parse_worker_args` (function, line 97) `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)`
  - `tab_worker_dispatch` (function, line 107) `void tab_worker_dispatch(int argc, char **argv)`
  - `ignore_sigpipe` (function, line 117) `void ignore_sigpipe(void)`
  - `tab_refresh_alive` (function, line 124) `void tab_refresh_alive(tab *t)`
  - `read_links` (function, line 142) `static int read_links(int fd, pv_links *l)`
  - `read_field` (function, line 162) `int read_field(int fd, char **out, size_t *out_len)`
  - `read_view` (function, line 175) `int read_view(int fd, pv_view **out)`
  - `read_view_raw` (function, line 183) `static int read_view_raw(int fd, pv_view **out)`
  - `read_console` (function, line 775) `int read_console(int fd, fb_buffer *out)`
  - `write_op` (function, line 813) `int write_op(tab *t, uint8_t op)`
  - `send_request` (function, line 820) `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)`
  - `io_failure` (function, line 830) `tab_status io_failure(tab *t)`
  - `lifeline_forked` (function, line 840) `static void lifeline_forked(void)`
  - `lifeline_open` (function, line 844) `static void lifeline_open(void)`
  - `lifeline_hold` (function, line 858) `static void lifeline_hold(void)`
  - `exec_worker_child` (function, line 873) `static void exec_worker_child(int rfd, int wfd)`
  - `spawn_worker` (function, line 900) `static tab_status spawn_worker(tab_spawned *sp)`
  - `reap_spawned` (function, line 931) `static void reap_spawned(const tab_spawned *sp, int kill_it)`
  - `adopt_worker` (function, line 940) `static tab_status adopt_worker(const tab_spawned *sp, tab **out)`
  - `tab_prewarm` (function, line 962) `void tab_prewarm(void)`
  - `tab_prewarmed` (function, line 968) `int tab_prewarmed(void)`
  - `tab_prewarmed_pid` (function, line 975) `int tab_prewarmed_pid(void)`
  - `tab_shutdown_spare` (function, line 982) `void tab_shutdown_spare(void)`
  - `tab_open` (function, line 991) `tab_status tab_open(tab **out)`
  - `tab_set_live_frames` (function, line 1014) `void tab_set_live_frames(tab *t, int on)`
  - `tab_set_webgl` (function, line 1016) `int tab_set_webgl(tab *t, int on, const char *exe)`
  - `tab_set_media_decoder` (function, line 1035) `void tab_set_media_decoder(tab *t, tab_media_fn fn)`
  - `tab_set_mse` (function, line 1039) `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *))`
  - `tab_set_fetcher` (function, line 1047) `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)`
  - `tab_retire_batch` (function, line 1053) `void tab_retire_batch(tab *t)`
  - `tab_set_async_fetcher` (function, line 1064) `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))`
  - `tab_set_css_sink` (function, line 1072) `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)`
  - `tab_set_op_net_budget_ms` (function, line 1078) `void tab_set_op_net_budget_ms(tab *t, int ms)`
  - `tab_set_net_allowed` (function, line 1082) `void tab_set_net_allowed(tab *t, int allowed)`
  - `tab_set_lazy_ticks` (function, line 1087) `void tab_set_lazy_ticks(tab *t, int on)`
  - `tab_page_keep_view` (function, line 1092) `void tab_page_keep_view(tab_page *prev, tab_page *next)`
  - `tab_set_css_allowed` (function, line 1103) `void tab_set_css_allowed(tab *t, int allowed)`
  - `tab_last_subreq_stats` (function, line 1108) `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)`
  - `tab_set_identity` (function, line 1113) `void tab_set_identity(tab *t, const char *serialized)`
  - `tab_set_has_opener` (function, line 1121) `void tab_set_has_opener(tab *t, int on)`
  - `tab_set_frame_id` (function, line 1125) `void tab_set_frame_id(tab *t, int id)`
  - `tab_set_frame_names` (function, line 1130) `void tab_set_frame_names(tab *t, const char *names)`
  - `tab_set_viewport_w` (function, line 1136) `void tab_set_viewport_w(tab *t, int px)`
  - `tab_set_viewport` (function, line 1141) `void tab_set_viewport(tab *t, int w, int h)`
  - `tab_set_extensions` (function, line 1145) `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len)`
  - `tab_set_cookies` (function, line 1156) `void tab_set_cookies(tab *t, const char *cookies)`
  - `tab_subreq_permitted` (function, line 1162) `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)`
  - `tab_report_response_headers` (function, line 1176) `void tab_report_response_headers(const char *lines)`
  - `tab_report_final_url` (function, line 1190) `void tab_report_final_url(const char *url)`
  - `tab_take_final_url` (function, line 1195) `char *tab_take_final_url(void)`
  - `tab_inflight_request_headers` (function, line 1201) `const char *tab_inflight_request_headers(void)`
  - `tab_write_reply` (function, line 1207) `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,
                 ...`
  - `tab_fetch_one` (function, line 1253) `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, siz...`
  - `tab_read_subreq_fields` (function, line 1261) `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,
        ...`
  - `tab_op_budget_us` (function, line 1272) `int64_t tab_op_budget_us(const tab *t)`
  - `tab_note_css_served` (function, line 1276) `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,
 ...`
  - `tab_serve_subreq` (function, line 1292) `int tab_serve_subreq(tab *t, int net_granted, int css_granted)`
  - `tab_net_fn_free` (function, line 1321) `void tab_net_fn_free(void *p)`
  - `tab_batch_fill` (function, line 1328) `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,
     ...`
  - `tests` (function, line 258) `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...`
  - `layout` (function, line 376) `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....`
  - `column` (function, line 387) `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...`
  - `fn` (function, line 1244) `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);`
  - `_GNU_SOURCE` (macro, line 8) `#define _GNU_SOURCE`
- Depends on: `include/gpu_proc.h`, `src/tab_internal.h`

## src/tab_child.c
- Doc: child_cq_width: pv_cq_src.width: the element's laid-out border-box width from the last geometry...
- Layer: utility
- Language: c
- Symbols:
  - `child_cq_width` (function, line 17) `static int child_cq_width(void *ctx, dom_node_id node)`
  - `child_cq` (function, line 31) `pv_cq_src *child_cq(child_state *cs)`
  - `child_sheets` (function, line 57) `shc_cache *child_sheets(child_state *cs)`
  - `child_state_now` (function, line 63) `static cch_state *child_state_now(child_state *cs)`
  - `child_state_serial` (function, line 67) `static unsigned child_state_serial(child_state *cs)`
  - `child_state_drawn` (function, line 72) `void child_state_drawn(child_state *cs, double ms)`
  - `child_state_stale` (function, line 78) `int child_state_stale(child_state *cs)`
  - `child_pointer_state` (function, line 86) `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last)`
  - `child_reset_page` (function, line 103) `void child_reset_page(child_state *cs)`
  - `sig_mix` (function, line 140) `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)`
  - `computed_signature` (function, line 148) `static uint64_t computed_signature(dom_index *idx)`
  - `child_computed_style` (function, line 191) `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,
                         ...`
  - `net_reply_free` (function, line 269) `static void net_reply_free(net_reply *r)`
  - `child_write_subreq` (function, line 272) `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url,
...`
  - `child_read_reply` (function, line 297) `static int child_read_reply(child_state *cs, net_reply *out)`
  - `child_fetch` (function, line 325) `int child_fetch(void *vctx, const char *method, const char *url,
                       const cha...`
  - `fd_read_io` (function, line 340) `static int fd_read_io(void *c, void *buf, size_t n)`
  - `fd_write_io` (function, line 341) `int fd_write_io(void *c, void *buf, size_t n)`
  - `child_media_frames` (function, line 346) `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)`
  - `child_mse` (function, line 360) `int child_mse(void *vctx, const mw_req *q, mw_rep *rep)`
  - `child_fetch_async` (function, line 394) `static int child_fetch_async(void *vctx, const char *method, const char *url,
                   ...`
  - `child_net_drain` (function, line 410) `void child_net_drain(child_state *cs, int settle_ms)`
  - `child_start_parser_async` (function, line 456) `int child_start_parser_async(child_state *cs, const char *src)`
  - `prof_now_ms` (function, line 491) `double prof_now_ms(void)`
  - `prof_on` (function, line 496) `int prof_on(void)`
  - `prof_lap` (function, line 501) `void prof_lap(const char *what, double *t0)`
  - `run_js` (function, line 512) `* regardless of run_js (a no-JS load simply never records a request). */
/* Installs the page-ind...`
  - `child_load` (function, line 539) `int child_load(child_state *cs, const char *html, size_t len, int run_js,
                      i...`
  - `write_field` (function, line 647) `static int write_field(int fd, const char *s)`
  - `write_links` (function, line 654) `static int write_links(int wfd, const pv_links *l)`
  - `write_view` (function, line 666) `int write_view(int wfd, const pv_view *v)`
  - `write_view_raw` (function, line 678) `static int write_view_raw(int wfd, const pv_view *v)`
  - `FB_MAX_FILE_BYTES` (function, line 1138) `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify
 * the stream. ...`
  - `budget_remaining_ms` (function, line 1168) `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)`
  - `ctype_is_javascript` (function, line 1182) `int ctype_is_javascript(const char *ctype)`
  - `ctype_is_css` (function, line 1191) `int ctype_is_css(const char *ctype)`
  - `log_external_skip` (function, line 1199) `void log_external_skip(fb_buffer *log, const char *kind, const char *why,
                       ...`
  - `run` (function, line 1212) `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).
 * Call after every ...`
  - `buffer` (function, line 608) `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/gl_wire.h`, `include/js_webauthn.h`, `src/tab_internal.h`

## src/tab_child_css.c
- Doc: css_text_wrap: Replaces t with "<open>t\n<close>" for cond's layer/supports/media wrapper.
- Layer: utility
- Language: c
- Symbols:
  - `css_text_put` (function, line 16) `static int css_text_put(css_text *t, const char *s, size_t n)`
  - `css_text_emit` (function, line 33) `static int css_text_emit(void *ctx, const char *s, size_t n)`
  - `css_text_wrap` (function, line 79) `static int css_text_wrap(css_text *t, const ci_import *cond)`
  - `sheet_expand` (function, line 108) `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,
       ...`
  - `extern_append` (function, line 158) `static void extern_append(child_state *cs, const css_text *t, const char *src, int raw)`
  - `extern_css_append` (function, line 174) `static void extern_css_append(child_state *cs, const css_text *t, const char *src)`
  - `sheet_text` (function, line 179) `static int sheet_text(child_state *cs, const char *url, const char *body, size_t blen, css_text *...`
  - `ext_css_first` (function, line 191) `static void ext_css_first(child_state *cs)`
  - `adopted_last` (function, line 201) `static void adopted_last(child_state *cs)`
  - `child_ext_css_compose` (function, line 223) `void child_ext_css_compose(child_state *cs)`
  - `links_compose` (function, line 231) `static void links_compose(child_state *cs)`
  - `links_scan` (function, line 262) `static int links_scan(child_state *cs)`
  - `inline_imports_fetch` (function, line 295) `static void inline_imports_fetch(child_state *cs)`
  - `window` (function, line 323) `* the net window (cs->net_active). */
void child_fetch_stylesheets(child_state *cs)`
  - `child_links_free` (function, line 343) `void child_links_free(child_state *cs)`
  - `link_accept` (function, line 351) `static int link_accept(child_state *cs, uint32_t id, const char *body, size_t len)`
  - `link_reply` (function, line 366) `static int link_reply(void *vctx, uint32_t id, int status, const char *ctype,
                   ...`
  - `child_links_install` (function, line 378) `int child_links_install(child_state *cs)`
  - `child_links_sync` (function, line 384) `void child_links_sync(child_state *cs)`
  - `child_user_css` (function, line 406) `int child_user_css(child_state *cs, const char *data, size_t len)`
  - `child_js_flush` (function, line 429) `void child_js_flush(child_state *cs)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/data_url.h`, `include/js_adopt.h`, `include/js_link.h`, `include/json_lite.h`, `include/link_sheets.h`, `include/req_meta.h`, `src/tab_internal.h`

## src/tab_child_ev.c
- Doc: write_ws: Writes the WebSocket block of a response: [n:int32] then per op *...
- Layer: utility
- Language: c
- Symbols:
  - `write_ws` (function, line 18) `int write_ws(int wfd, child_state *cs)`
  - `write_storage` (function, line 45) `int write_storage(int wfd, child_state *cs)`
  - `write_opens` (function, line 59) `int write_opens(int wfd, child_state *cs)`
  - `child_next_timer_ms` (function, line 71) `int32_t child_next_timer_ms(child_state *cs)`
  - `child_handle_mutation` (function, line 82) `static void child_handle_mutation(int wfd, child_state *cs, int is_tick,
                        ...`
  - `child_reply_after_event` (function, line 92) `static void child_reply_after_event(int wfd, child_state *cs, int default_action)`
  - `child_handle_mutation_ex` (function, line 99) `static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,
                     ...`
  - `child_handle_click` (function, line 222) `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)`
  - `navigation` (function, line 228) `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written
 * befo...`
  - `child_handle_event` (function, line 270) `static void child_handle_event(int wfd, child_state *cs)`
  - `child_handle_mouse` (function, line 316) `static void child_handle_mouse(int wfd, child_state *cs)`
  - `geom_parent` (function, line 349) `static dom_node_id geom_parent(void *ctx, dom_node_id n)`
  - `child_handle_geom` (function, line 357) `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)`
  - `child_handle_submit` (function, line 384) `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)`
  - `child_handle_eval` (function, line 417) `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)`
  - `child_attach_canvases` (function, line 459) `void child_attach_canvases(js_context *js, pv_view *v)`
  - `child_handle_decode_image` (function, line 472) `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)`
  - `child_handle_decode_image_data` (function, line 499) `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)`
  - `gen_session_key` (function, line 519) `static uint64_t gen_session_key(void)`
  - `tab_worker_run` (function, line 539) `void tab_worker_run(int rfd, int wfd)`
  - `jx_port_deliver` (function, line 642) `&& jx_port_deliver(cs.xport, (uint16_t)wid, wdata, wlen) == 0
                    && wlen > 2 && ...`
  - `here` (function, line 140) `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...`
  - `tab_write_full` (function, line 202) `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`
  - `EPIPE` (function, line 541) `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();`
  - `tzset` (function, line 557) `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);`
  - `depth` (function, line 573) `* defense in depth (seccomp already excludes open/socket/exec);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/webcrypto.h`, `src/tab_internal.h`

## src/tab_child_js.c
- Doc: tab_mod_resolve: Resolves a module specifier against the importing module's URL.
- Layer: utility
- Language: c
- Symbols:
  - `tab_url_resolve` (function, line 15) `int tab_url_resolve(void *ctx, const char *base, const char *ref,
                    char *out, ...`
  - `tab_mod_resolve` (function, line 29) `static int tab_mod_resolve(void *host, const char *base, const char *spec,
                      ...`
  - `tab_mod_fetch` (function, line 59) `static char *tab_mod_fetch(void *host, const char *url, size_t *len)`
  - `write_history` (function, line 81) `int write_history(int wfd, child_state *cs)`
  - `autofocus_node` (function, line 110) `static dom_node_id autofocus_node(const dom_index *idx)`
  - `write_scroll` (function, line 128) `int write_scroll(int wfd, child_state *cs)`
  - `child_prescript_view` (function, line 178) `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,
             ...`
  - `child_send_preview` (function, line 210) `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)`
  - `child_ext_decode` (function, line 232) `wx_item *child_ext_decode(child_state *cs, size_t *n)`
  - `child_ext_run` (function, line 262) `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at)`
  - `child_handle_load` (function, line 299) `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,
                  ...`
  - `swap` (function, line 781) `* display:none hiding an element via class swap (CSS, not
     * DOM removal). */
    if (ok && v...`
  - `does` (function, line 403) `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js, net);`
  - `libraries` (function, line 434) `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...`
  - `buffer` (function, line 504) `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...`
  - `WHERE` (function, line 626) `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...`
  - `content` (function, line 706) `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...`
  - `page` (function, line 714) `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...`
  - `once` (function, line 772) `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);`
  - `tab_write_full` (function, line 802) `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/data_url.h`, `include/js_webgl.h`, `src/tab_internal.h`

## src/tab_internal.h
- Doc: tab_iobuf: Batched pipe I/O for the view codec. write_view/read_view move one int32 block and...
- Layer: utility
- Language: h
- Symbols:
  - `tab_iobuf` (struct, line 69)
  - `css_text` (struct, line 188)
  - `child_state` (struct, line 194)
  - `net_reply` (struct, line 296)
  - `tab` (struct, line 308)
  - `tab_net_fn` (struct, line 391)
  - `tab_spawned` (struct, line 382)
  - `fd` (type_alias, line 69) `typedef struct tab_iobuf { int fd;`
  - `status` (type_alias, line 296) `typedef struct net_reply { int32_t status;`
  - `fn` (type_alias, line 391) `typedef struct tab_net_fn { tab_fetch_fn fn;`
  - `unchanged` (function, line 248) `* is unchanged (spec/sheet_cache.md);`
  - `load` (function, line 315) `* subresource requests this load (set per page: host in allow.conf AND js.conf);`
  - `tab_wflush` (function, line 400) `int tab_wflush(void);`
  - `tab_write_full` (function, line 401) `int tab_write_full(int fd, const void *buf, size_t n);`
  - `tab_read_full` (function, line 402) `int tab_read_full(int fd, void *buf, size_t n);`
  - `child_cq` (function, line 404) `pv_cq_src *child_cq(child_state *cs);`
  - `child_cq_geometry_changed` (function, line 405) `void child_cq_geometry_changed(child_state *cs);`
  - `child_sheets` (function, line 406) `shc_cache *child_sheets(child_state *cs);`
  - `child_state_drawn` (function, line 408) `void child_state_drawn(child_state *cs, double ms);`
  - `child_state_stale` (function, line 410) `int child_state_stale(child_state *cs);`
  - `child_pointer_state` (function, line 412) `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last);`
  - `child_reset_page` (function, line 413) `void child_reset_page(child_state *cs);`
  - `child_computed_style` (function, line 414) `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited, int *item);`
  - `child_computed` (function, line 416) `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);`
  - `child_fetch` (function, line 417) `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...`
  - `fd_write_io` (function, line 421) `int fd_write_io(void *c, void *buf, size_t n);`
  - `child_media_frames` (function, line 422) `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);`
  - `child_mse` (function, line 423) `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);`
  - `child_gl_exec` (function, line 424) `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);`
  - `child_net_drain` (function, line 425) `void child_net_drain(child_state *cs, int settle_ms);`
  - `child_start_parser_async` (function, line 426) `int child_start_parser_async(child_state *cs, const char *src);`
  - `prof_now_ms` (function, line 427) `double prof_now_ms(void);`
  - `prof_on` (function, line 428) `int prof_on(void);`
  - `prof_lap` (function, line 429) `void prof_lap(const char *what, double *t0);`
  - `child_prepare_js` (function, line 430) `void child_prepare_js(child_state *cs);`
  - `child_load` (function, line 431) `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);`
  - `write_view` (function, line 433) `int write_view(int wfd, const pv_view *v);`
  - `write_console` (function, line 434) `int write_console(int wfd, const fb_buffer *log);`
  - `budget_remaining_ms` (function, line 435) `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);`
  - `ctype_is_javascript` (function, line 436) `int ctype_is_javascript(const char *ctype);`
  - `ctype_is_css` (function, line 437) `int ctype_is_css(const char *ctype);`
  - `tab_url_resolve` (function, line 440) `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);`
  - `child_fetch_stylesheets` (function, line 441) `void child_fetch_stylesheets(child_state *cs);`
  - `child_links_install` (function, line 442) `int child_links_install(child_state *cs);`
  - `child_links_sync` (function, line 443) `void child_links_sync(child_state *cs);`
  - `child_links_free` (function, line 444) `void child_links_free(child_state *cs);`
  - `fetched` (function, line 447) `* load whose author sheets are not fetched (with them, every links compose includes it). */ void...`
  - `child_js_flush` (function, line 451) `void child_js_flush(child_state *cs);`
  - `child_user_css` (function, line 454) `int child_user_css(child_state *cs, const char *data, size_t len);`
  - `child_ext_decode` (function, line 458) `wx_item *child_ext_decode(child_state *cs, size_t *n);`
  - `child_ext_run` (function, line 461) `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);`
  - `log_external_skip` (function, line 462) `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);`
  - `inject_video_into_view` (function, line 464) `void inject_video_into_view(child_state *cs, pv_view **vp);`
  - `data_script` (function, line 465) `char *data_script(const char *url, size_t *len);`
  - `write_history` (function, line 466) `int write_history(int wfd, child_state *cs);`
  - `child_scroll_margins` (function, line 467) `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);`
  - `write_scroll` (function, line 468) `int write_scroll(int wfd, child_state *cs);`
  - `child_handle_load` (function, line 469) `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...`
  - `write_ws` (function, line 473) `int write_ws(int wfd, child_state *cs);`
  - `write_storage` (function, line 474) `int write_storage(int wfd, child_state *cs);`
  - `write_opens` (function, line 475) `int write_opens(int wfd, child_state *cs);`
  - `child_next_timer_ms` (function, line 476) `int32_t child_next_timer_ms(child_state *cs);`
  - `child_attach_canvases` (function, line 477) `void child_attach_canvases(js_context *js, pv_view *v);`
  - `tab_worker_run` (function, line 478) `void tab_worker_run(int rfd, int wfd);`
  - `ignore_sigpipe` (function, line 479) `void ignore_sigpipe(void);`
  - `tab_refresh_alive` (function, line 480) `void tab_refresh_alive(tab *t);`
  - `read_field` (function, line 481) `int read_field(int fd, char **out, size_t *out_len);`
  - `read_view` (function, line 482) `int read_view(int fd, pv_view **out);`
  - `read_console` (function, line 483) `int read_console(int fd, fb_buffer *out);`
  - `write_op` (function, line 484) `int write_op(tab *t, uint8_t op);`
  - `tab_retire_batch` (function, line 487) `void tab_retire_batch(tab *t);`
  - `tab_subreq_permitted` (function, line 488) `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);`
  - `tab_write_reply` (function, line 489) `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...`
  - `tab_fetch_with` (function, line 491) `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...`
  - `tab_fetch_one` (function, line 494) `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...`
  - `tab_read_subreq_fields` (function, line 497) `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);`
  - `tab_op_budget_us` (function, line 499) `int64_t tab_op_budget_us(const tab *t);`
  - `tab_serve_subreq` (function, line 500) `int tab_serve_subreq(tab *t, int net_granted, int css_granted);`
  - `tab_net_fn_free` (function, line 501) `void tab_net_fn_free(void *p);`
  - `tab_batch_fill` (function, line 502) `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);`
  - `tl_rbuf` (variable, line 398) `extern _Thread_local tab_iobuf tl_rbuf;`
  - `tl_wbuf` (variable, line 399) `extern _Thread_local tab_iobuf tl_wbuf;`
  - `FREEDOM_TAB_INTERNAL_H` (macro, line 7) `#define FREEDOM_TAB_INTERNAL_H`
  - `TAB_IOBUF_BYTES` (macro, line 68) `#define TAB_IOBUF_BYTES`
  - `TAB_SCREEN_W` (macro, line 94) `#define TAB_SCREEN_W`
  - `TAB_SCREEN_H` (macro, line 95) `#define TAB_SCREEN_H`
  - `TAB_WIRE_HEAD_N` (macro, line 99) `#define TAB_WIRE_HEAD_N`
  - `TAB_WIRE_A_N` (macro, line 100) `#define TAB_WIRE_A_N`
  - `TAB_WIRE_B_N` (macro, line 101) `#define TAB_WIRE_B_N`
  - `TAB_WIRE_BOX_F_N` (macro, line 102) `#define TAB_WIRE_BOX_F_N`
  - `TAB_WIRE_GRID_N` (macro, line 103) `#define TAB_WIRE_GRID_N`
  - `TAB_MAX_RUNS` (macro, line 107) `#define TAB_MAX_RUNS`
  - `PV_MAX_CONTAINERS_WIRE` (macro, line 111) `#define PV_MAX_CONTAINERS_WIRE`
  - `TAB_MAX_URL` (macro, line 114) `#define TAB_MAX_URL`
  - `TAB_MAX_WS_MSG` (macro, line 128) `#define TAB_MAX_WS_MSG`
  - `TAB_MAX_STORAGE` (macro, line 132) `#define TAB_MAX_STORAGE`
  - `TAB_MAX_HIST_OPS` (macro, line 136) `#define TAB_MAX_HIST_OPS`
  - `TAB_MAX_HIST_BYTES` (macro, line 137) `#define TAB_MAX_HIST_BYTES`
  - `TAB_FRAME_OPENER_BIT` (macro, line 139) `#define TAB_FRAME_OPENER_BIT`
  - `TAB_NET_FRAMES_BIT` (macro, line 140) `#define TAB_NET_FRAMES_BIT`
  - `TAB_NET_WEBGL_BIT` (macro, line 141) `#define TAB_NET_WEBGL_BIT`
  - `TAB_MAX_OPEN_BYTES` (macro, line 142) `#define TAB_MAX_OPEN_BYTES`
  - `TAB_MAX_GEOM_WORDS` (macro, line 145) `#define TAB_MAX_GEOM_WORDS`
  - `TAB_MAX_ASYNC_PENDING` (macro, line 160) `#define TAB_MAX_ASYNC_PENDING`
  - `TAB_MAX_NET_ROUNDS` (macro, line 161) `#define TAB_MAX_NET_ROUNDS`
  - `TAB_ASYNC_THREADS` (macro, line 162) `#define TAB_ASYNC_THREADS`
  - `TAB_MAX_BATCH_BYTES` (macro, line 163) `#define TAB_MAX_BATCH_BYTES`
  - `TAB_MAX_SUBREQ` (macro, line 167) `#define TAB_MAX_SUBREQ`
  - `TAB_MAX_SUBRESOURCE` (macro, line 168) `#define TAB_MAX_SUBRESOURCE`
  - `TAB_MAX_JS_JOBS` (macro, line 169) `#define TAB_MAX_JS_JOBS`
  - `TAB_MAX_EXTERN_CSS` (macro, line 183) `#define TAB_MAX_EXTERN_CSS`
  - `TAB_MAX_USER_CSS` (macro, line 184) `#define TAB_MAX_USER_CSS`
  - `TAB_CQ_REDERIVE_MAX` (macro, line 287) `#define TAB_CQ_REDERIVE_MAX`
  - `TAB_CANCEL_POLL_MS` (macro, line 394) `#define TAB_CANCEL_POLL_MS`
- Depends on: `include/anchor.h`, `include/anti_fp.h`, `include/box_tree.h`, `include/css.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_gradient.h`, `include/css_import.h`, `include/data_url.h`, `include/dom.h`, `include/flex_layout.h`, `include/freebug.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/identity.h`, `include/image_decode.h`, `include/import_map.h`, `include/js_canvas.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_ext.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_named.h`, `include/js_native.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/link_nav.h`, `include/link_sheets.h`, `include/media_frames.h`, `include/os_sandbox.h`, `include/page_view.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/sheet_cache.h`, `include/subreq_batch.h`, `include/svg_raster.h`, `include/tab.h`, `include/url.h`, `include/util.h`, `include/wamr_glue.h`, `include/web_storage.h`, `include/webext.h`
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
  - `read_scroll` (function, line 431) `static tab_status read_scroll(tab *t, tab_page *out)`
  - `gate_js_nav` (function, line 461) `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
       ...`
  - `tab_load` (function, line 483) `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)`
  - `tab_set_preview` (function, line 487) `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)`
  - `tab_set_cancel` (function, line 493) `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)`
  - `wait_reply` (function, line 498) `static int wait_reply(tab *t)`
  - `tab_load_ex` (function, line 510) `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)`
  - `tab_load_full` (function, line 514) `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
            ...`
  - `tab_click` (function, line 740) `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)`
  - `do_click_at` (function, line 744) `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...`
  - `tab_click_at` (function, line 759) `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)`
  - `tab_tick` (function, line 764) `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)`
  - `do_submit` (function, line 774) `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)`
  - `tab_submit` (function, line 802) `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)`
  - `tab_dispatch_event` (function, line 850) `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const ch...`
  - `tab_dispatch_mouse` (function, line 894) `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const ch...`
  - `tab_read_view` (function, line 904) `tab_status tab_read_view(tab *t, tab_page *out)`
  - `tab_await_result` (function, line 908) `static tab_status tab_await_result(tab *t)`
  - `tab_await_result_inner` (function, line 916) `static tab_status tab_await_result_inner(tab *t)`
  - `tab_read_view_ex` (function, line 925) `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)`
  - `tab_eval` (function, line 1047) `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)`
  - `tab_decode_image_op` (function, line 1088) `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,
        ...`
  - `tab_decode_image` (function, line 1135) `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)`
  - `tab_decode_image_data_url` (function, line 1142) `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)`
  - `tab_alive` (function, line 1156) `int tab_alive(const tab *t)`
  - `tab_child_pid` (function, line 1162) `pid_t tab_child_pid(const tab *t)`
  - `tab_close` (function, line 1166) `void tab_close(tab *t)`
  - `dispose_main` (function, line 1189) `static void *dispose_main(void *arg)`
  - `tab_dispose` (function, line 1191) `void tab_dispose(tab *t)`
  - `tab_page_free` (function, line 1199) `void tab_page_free(tab_page *p)`
  - `tab_eval_result_free` (function, line 1235) `void tab_eval_result_free(tab_eval_result *r)`
  - `tab_image_free` (function, line 1244) `void tab_image_free(tab_image *img)`
  - `tab_geometry_send` (function, line 1256) `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)`
  - `geometry_encode` (function, line 1274) `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)`
  - `tab_set_geometry` (function, line 1284) `tab_status tab_set_geometry(tab *t, const jg_table *g)`
  - `job_discard` (function, line 1298) `static void job_discard(tab *t)`
  - `tab_async_sync` (function, line 1311) `static void tab_async_sync(tab *t)`
  - `deliver_input` (function, line 1333) `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)`
  - `job_main` (function, line 1351) `static void *job_main(void *arg)`
  - `tab_async_fd` (function, line 1370) `int tab_async_fd(tab *t)`
  - `tab_async_busy` (function, line 1379) `int tab_async_busy(const tab *t)`
  - `tab_async_done` (function, line 1383) `int tab_async_done(const tab *t)`
  - `job_start` (function, line 1390) `static tab_status job_start(tab *t)`
  - `tab_tick_async` (function, line 1403) `tab_status tab_tick_async(tab *t, int elapsed_ms)`
  - `tab_input_async` (function, line 1413) `tab_status tab_input_async(tab *t, iq_item *in)`
  - `tab_geometry_async` (function, line 1428) `tab_status tab_geometry_async(tab *t, const jg_table *g)`
  - `tab_async_finish` (function, line 1443) `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)`
  - `tab_popstate` (function, line 1465) `tab_status tab_popstate(tab *t, int index, tab_page *out)`
  - `do_ws_event` (function, line 1472) `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
 ...`
  - `tab_ws_event` (function, line 1491) `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
       ...`
  - `tab_set_storage` (function, line 1497) `void tab_set_storage(tab *t, const char *blob, size_t len)`
  - `tab_anchor_free` (function, line 1510) `void tab_anchor_free(tab_anchor *a)`
  - `tab_anchor_query` (function, line 1516) `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                 ...`
  - `tab_anchor_query_ex` (function, line 1521) `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
              ...`
  - `tab_async_join` (function, line 21) `static void tab_async_join(tab *t);`
  - `tab_write_full` (function, line 1261) `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);`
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


Next: [KB_src_p15.md](KB_src_p15.md)
