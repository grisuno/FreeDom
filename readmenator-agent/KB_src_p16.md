# Subsystem: src (page 16 of 18)
Previous: [KB_src_p15.md](KB_src_p15.md)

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
  - `child_frame_viewport` (function, line 355) `static void child_frame_viewport(child_state *cs)`
  - `child_handle_geom` (function, line 368) `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)`
  - `child_handle_submit` (function, line 396) `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)`
  - `child_handle_eval` (function, line 429) `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)`
  - `child_attach_canvases` (function, line 471) `void child_attach_canvases(js_context *js, pv_view *v)`
  - `child_handle_decode_image` (function, line 484) `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)`
  - `child_handle_decode_image_data` (function, line 511) `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)`
  - `gen_session_key` (function, line 531) `static uint64_t gen_session_key(void)`
  - `tab_worker_run` (function, line 551) `void tab_worker_run(int rfd, int wfd)`
  - `jx_port_deliver` (function, line 653) `&& jx_port_deliver(cs.xport, (uint16_t)wid, wdata, wlen) == 0
                    && wlen > 2 && ...`
  - `here` (function, line 140) `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...`
  - `tab_write_full` (function, line 202) `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`
  - `EPIPE` (function, line 553) `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();`
  - `tzset` (function, line 569) `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);`
  - `depth` (function, line 585) `* defense in depth (seccomp already excludes open/socket/exec);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/webcrypto.h`, `src/tab_internal.h`

## src/tab_child_js.c
- Doc: tab_mod_resolve: Resolves a module specifier against the importing module's URL.
- Layer: utility
- Language: c
- Symbols:
  - `inject_msg` (struct, line 345)
  - `id` (type_alias, line 344) `typedef struct inject_msg { uint64_t id;`
  - `tab_url_resolve` (function, line 16) `int tab_url_resolve(void *ctx, const char *base, const char *ref,
                    char *out, ...`
  - `tab_mod_resolve` (function, line 30) `static int tab_mod_resolve(void *host, const char *base, const char *spec,
                      ...`
  - `tab_mod_fetch` (function, line 60) `static char *tab_mod_fetch(void *host, const char *url, size_t *len)`
  - `write_history` (function, line 82) `int write_history(int wfd, child_state *cs)`
  - `autofocus_node` (function, line 111) `static dom_node_id autofocus_node(const dom_index *idx)`
  - `write_scroll` (function, line 129) `int write_scroll(int wfd, child_state *cs)`
  - `child_prescript_view` (function, line 187) `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,
             ...`
  - `child_send_preview` (function, line 219) `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)`
  - `child_ext_decode` (function, line 241) `wx_item *child_ext_decode(child_state *cs, size_t *n)`
  - `ext_eval` (function, line 273) `static void ext_eval(child_state *cs, uint16_t ext, int world, const char *what, const char *src,...`
  - `ext_settle` (function, line 287) `static void ext_settle(child_state *cs)`
  - `ext_offer` (function, line 294) `static int ext_offer(child_state *cs, uint16_t ext, char *chan)`
  - `ext_boot` (function, line 300) `static void ext_boot(child_state *cs, uint16_t ext, int world, const char *what, char *src, size_...`
  - `child_ext_run` (function, line 311) `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at)`
  - `inject_head` (function, line 348) `static int inject_head(const char *d, size_t len, inject_msg *o)`
  - `inject_failed` (function, line 359) `static void inject_failed(child_state *cs, uint16_t ext, uint64_t id)`
  - `child_ext_inject` (function, line 365) `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len)`
  - `child_handle_load` (function, line 399) `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,
                  ...`
  - `swap` (function, line 884) `* display:none hiding an element via class swap (CSS, not
     * DOM removal). */
    if (ok && v...`
  - `does` (function, line 505) `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js, net);`
  - `libraries` (function, line 536) `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...`
  - `buffer` (function, line 607) `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...`
  - `WHERE` (function, line 729) `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...`
  - `content` (function, line 809) `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...`
  - `page` (function, line 817) `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...`
  - `once` (function, line 875) `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);`
  - `tab_write_full` (function, line 905) `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/data_url.h`, `include/js_webgl.h`, `include/json_lite.h`, `src/tab_internal.h`

## src/tab_child_point.c
- Doc: next_in: #include "hit_stack.h" #include "js_geom.h" static int by_handle(const void *a, const...
- Layer: utility
- Language: c
- Symbols:
  - `by_handle` (function, line 13) `static int by_handle(const void *a, const void *b)`
  - `has` (function, line 18) `static int has(const dom_node_id *set, size_t n, dom_node_id h)`
  - `next_in` (function, line 23) `static dom_node_id next_in(const dom_index *ix, const dom_node_id *set, size_t n, dom_node_id cur...`
  - `stack_inputs` (function, line 37) `static void stack_inputs(child_state *cs, hs_elem *e)`
  - `child_elements_at` (function, line 55) `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap)`
- Depends on: `include/hit_stack.h`, `include/js_geom.h`, `src/tab_internal.h`

## src/tab_internal.h
- Doc: tab_iobuf: Batched pipe I/O for the view codec. write_view/read_view move one int32 block and...
- Layer: utility
- Language: h
- Symbols:
  - `tab_iobuf` (struct, line 70)
  - `css_text` (struct, line 189)
  - `child_state` (struct, line 195)
  - `net_reply` (struct, line 297)
  - `tab` (struct, line 309)
  - `tab_net_fn` (struct, line 393)
  - `tab_spawned` (struct, line 384)
  - `fd` (type_alias, line 70) `typedef struct tab_iobuf { int fd;`
  - `status` (type_alias, line 297) `typedef struct net_reply { int32_t status;`
  - `fn` (type_alias, line 393) `typedef struct tab_net_fn { tab_fetch_fn fn;`
  - `unchanged` (function, line 249) `* is unchanged (spec/sheet_cache.md);`
  - `load` (function, line 316) `* subresource requests this load (set per page: host in allow.conf AND js.conf);`
  - `tab_wflush` (function, line 402) `int tab_wflush(void);`
  - `tab_write_full` (function, line 403) `int tab_write_full(int fd, const void *buf, size_t n);`
  - `tab_read_full` (function, line 404) `int tab_read_full(int fd, void *buf, size_t n);`
  - `child_cq` (function, line 406) `pv_cq_src *child_cq(child_state *cs);`
  - `child_cq_geometry_changed` (function, line 407) `void child_cq_geometry_changed(child_state *cs);`
  - `child_sheets` (function, line 408) `shc_cache *child_sheets(child_state *cs);`
  - `child_state_drawn` (function, line 410) `void child_state_drawn(child_state *cs, double ms);`
  - `child_state_stale` (function, line 412) `int child_state_stale(child_state *cs);`
  - `child_pointer_state` (function, line 414) `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last);`
  - `child_reset_page` (function, line 415) `void child_reset_page(child_state *cs);`
  - `child_computed_style` (function, line 416) `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited, int *item);`
  - `child_elements_at` (function, line 418) `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap);`
  - `child_computed` (function, line 419) `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);`
  - `child_fetch` (function, line 420) `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...`
  - `fd_write_io` (function, line 424) `int fd_write_io(void *c, void *buf, size_t n);`
  - `child_media_frames` (function, line 425) `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);`
  - `child_mse` (function, line 426) `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);`
  - `child_gl_exec` (function, line 427) `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);`
  - `child_net_drain` (function, line 428) `void child_net_drain(child_state *cs, int settle_ms);`
  - `child_start_parser_async` (function, line 429) `int child_start_parser_async(child_state *cs, const char *src);`
  - `prof_now_ms` (function, line 430) `double prof_now_ms(void);`
  - `prof_on` (function, line 431) `int prof_on(void);`
  - `prof_lap` (function, line 432) `void prof_lap(const char *what, double *t0);`
  - `child_prepare_js` (function, line 433) `void child_prepare_js(child_state *cs);`
  - `child_load` (function, line 434) `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);`
  - `write_view` (function, line 436) `int write_view(int wfd, const pv_view *v);`
  - `write_console` (function, line 437) `int write_console(int wfd, const fb_buffer *log);`
  - `budget_remaining_ms` (function, line 438) `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);`
  - `ctype_is_javascript` (function, line 439) `int ctype_is_javascript(const char *ctype);`
  - `ctype_is_css` (function, line 440) `int ctype_is_css(const char *ctype);`
  - `tab_url_resolve` (function, line 443) `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);`
  - `child_fetch_stylesheets` (function, line 444) `void child_fetch_stylesheets(child_state *cs);`
  - `child_links_install` (function, line 445) `int child_links_install(child_state *cs);`
  - `child_links_sync` (function, line 446) `void child_links_sync(child_state *cs);`
  - `child_links_free` (function, line 447) `void child_links_free(child_state *cs);`
  - `fetched` (function, line 450) `* load whose author sheets are not fetched (with them, every links compose includes it). */ void...`
  - `child_js_flush` (function, line 454) `void child_js_flush(child_state *cs);`
  - `child_user_css` (function, line 457) `void child_user_css(child_state *cs, const char *code, size_t n, int remove);`
  - `child_ext_decode` (function, line 461) `wx_item *child_ext_decode(child_state *cs, size_t *n);`
  - `child_ext_run` (function, line 464) `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);`
  - `child_ext_inject` (function, line 466) `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len);`
  - `log_external_skip` (function, line 467) `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);`
  - `inject_video_into_view` (function, line 469) `void inject_video_into_view(child_state *cs, pv_view **vp);`
  - `data_script` (function, line 470) `char *data_script(const char *url, size_t *len);`
  - `write_history` (function, line 471) `int write_history(int wfd, child_state *cs);`
  - `child_scroll_margins` (function, line 472) `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);`
  - `write_scroll` (function, line 473) `int write_scroll(int wfd, child_state *cs);`
  - `child_handle_load` (function, line 474) `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...`
  - `write_ws` (function, line 478) `int write_ws(int wfd, child_state *cs);`
  - `write_storage` (function, line 479) `int write_storage(int wfd, child_state *cs);`
  - `write_opens` (function, line 480) `int write_opens(int wfd, child_state *cs);`
  - `child_next_timer_ms` (function, line 481) `int32_t child_next_timer_ms(child_state *cs);`
  - `child_attach_canvases` (function, line 482) `void child_attach_canvases(js_context *js, pv_view *v);`
  - `tab_worker_run` (function, line 483) `void tab_worker_run(int rfd, int wfd);`
  - `ignore_sigpipe` (function, line 484) `void ignore_sigpipe(void);`
  - `tab_refresh_alive` (function, line 485) `void tab_refresh_alive(tab *t);`
  - `read_field` (function, line 486) `int read_field(int fd, char **out, size_t *out_len);`
  - `read_view` (function, line 487) `int read_view(int fd, pv_view **out);`
  - `read_console` (function, line 488) `int read_console(int fd, fb_buffer *out);`
  - `write_op` (function, line 489) `int write_op(tab *t, uint8_t op);`
  - `tab_retire_batch` (function, line 492) `void tab_retire_batch(tab *t);`
  - `tab_subreq_permitted` (function, line 493) `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);`
  - `tab_write_reply` (function, line 494) `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...`
  - `tab_fetch_with` (function, line 496) `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...`
  - `tab_fetch_one` (function, line 499) `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...`
  - `tab_read_subreq_fields` (function, line 502) `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);`
  - `tab_op_budget_us` (function, line 504) `int64_t tab_op_budget_us(const tab *t);`
  - `tab_serve_subreq` (function, line 505) `int tab_serve_subreq(tab *t, int net_granted, int css_granted);`
  - `tab_net_fn_free` (function, line 506) `void tab_net_fn_free(void *p);`
  - `tab_batch_fill` (function, line 507) `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);`
  - `tl_rbuf` (variable, line 400) `extern _Thread_local tab_iobuf tl_rbuf;`
  - `tl_wbuf` (variable, line 401) `extern _Thread_local tab_iobuf tl_wbuf;`
  - `FREEDOM_TAB_INTERNAL_H` (macro, line 7) `#define FREEDOM_TAB_INTERNAL_H`
  - `TAB_IOBUF_BYTES` (macro, line 69) `#define TAB_IOBUF_BYTES`
  - `TAB_SCREEN_W` (macro, line 95) `#define TAB_SCREEN_W`
  - `TAB_SCREEN_H` (macro, line 96) `#define TAB_SCREEN_H`
  - `TAB_WIRE_HEAD_N` (macro, line 100) `#define TAB_WIRE_HEAD_N`
  - `TAB_WIRE_A_N` (macro, line 101) `#define TAB_WIRE_A_N`
  - `TAB_WIRE_B_N` (macro, line 102) `#define TAB_WIRE_B_N`
  - `TAB_WIRE_BOX_F_N` (macro, line 103) `#define TAB_WIRE_BOX_F_N`
  - `TAB_WIRE_GRID_N` (macro, line 104) `#define TAB_WIRE_GRID_N`
  - `TAB_MAX_RUNS` (macro, line 108) `#define TAB_MAX_RUNS`
  - `PV_MAX_CONTAINERS_WIRE` (macro, line 112) `#define PV_MAX_CONTAINERS_WIRE`
  - `TAB_MAX_URL` (macro, line 115) `#define TAB_MAX_URL`
  - `TAB_MAX_WS_MSG` (macro, line 129) `#define TAB_MAX_WS_MSG`
  - `TAB_MAX_STORAGE` (macro, line 133) `#define TAB_MAX_STORAGE`
  - `TAB_MAX_HIST_OPS` (macro, line 137) `#define TAB_MAX_HIST_OPS`
  - `TAB_MAX_HIST_BYTES` (macro, line 138) `#define TAB_MAX_HIST_BYTES`
  - `TAB_FRAME_OPENER_BIT` (macro, line 140) `#define TAB_FRAME_OPENER_BIT`
  - `TAB_NET_FRAMES_BIT` (macro, line 141) `#define TAB_NET_FRAMES_BIT`
  - `TAB_NET_WEBGL_BIT` (macro, line 142) `#define TAB_NET_WEBGL_BIT`
  - `TAB_MAX_OPEN_BYTES` (macro, line 143) `#define TAB_MAX_OPEN_BYTES`
  - `TAB_MAX_GEOM_WORDS` (macro, line 146) `#define TAB_MAX_GEOM_WORDS`
  - `TAB_MAX_ASYNC_PENDING` (macro, line 161) `#define TAB_MAX_ASYNC_PENDING`
  - `TAB_MAX_NET_ROUNDS` (macro, line 162) `#define TAB_MAX_NET_ROUNDS`
  - `TAB_ASYNC_THREADS` (macro, line 163) `#define TAB_ASYNC_THREADS`
  - `TAB_MAX_BATCH_BYTES` (macro, line 164) `#define TAB_MAX_BATCH_BYTES`
  - `TAB_MAX_SUBREQ` (macro, line 168) `#define TAB_MAX_SUBREQ`
  - `TAB_MAX_SUBRESOURCE` (macro, line 169) `#define TAB_MAX_SUBRESOURCE`
  - `TAB_MAX_JS_JOBS` (macro, line 170) `#define TAB_MAX_JS_JOBS`
  - `TAB_MAX_EXTERN_CSS` (macro, line 184) `#define TAB_MAX_EXTERN_CSS`
  - `TAB_MAX_USER_CSS` (macro, line 185) `#define TAB_MAX_USER_CSS`
  - `TAB_CQ_REDERIVE_MAX` (macro, line 288) `#define TAB_CQ_REDERIVE_MAX`
  - `TAB_CANCEL_POLL_MS` (macro, line 396) `#define TAB_CANCEL_POLL_MS`
- Depends on: `include/anchor.h`, `include/anti_fp.h`, `include/box_tree.h`, `include/css.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_gradient.h`, `include/css_import.h`, `include/data_url.h`, `include/dom.h`, `include/flex_layout.h`, `include/freebug.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/identity.h`, `include/image_decode.h`, `include/import_map.h`, `include/js_canvas.h`, `include/js_clipboard.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_ext.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_named.h`, `include/js_native.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/link_nav.h`, `include/link_sheets.h`, `include/media_frames.h`, `include/os_sandbox.h`, `include/page_view.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/sheet_cache.h`, `include/subreq_batch.h`, `include/svg_raster.h`, `include/tab.h`, `include/url.h`, `include/util.h`, `include/wamr_glue.h`, `include/web_storage.h`, `include/webext.h`
- Imported by: `src/tab.c`, `src/tab_child.c`, `src/tab_child_css.c`, `src/tab_child_ev.c`, `src/tab_child_js.c`, `src/tab_child_point.c`, `src/tab_parent.c`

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
  - `read_scroll` (function, line 432) `static tab_status read_scroll(tab *t, tab_page *out)`
  - `gate_js_nav` (function, line 462) `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
       ...`
  - `tab_load` (function, line 484) `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)`
  - `tab_set_preview` (function, line 488) `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)`
  - `tab_set_cancel` (function, line 494) `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)`
  - `wait_reply` (function, line 499) `static int wait_reply(tab *t)`
  - `tab_load_ex` (function, line 511) `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)`
  - `tab_load_full` (function, line 515) `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
            ...`
  - `tab_click` (function, line 742) `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)`
  - `do_click_at` (function, line 746) `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...`
  - `tab_click_at` (function, line 761) `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)`
  - `tab_tick` (function, line 766) `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)`
  - `do_submit` (function, line 776) `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)`
  - `tab_submit` (function, line 804) `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)`
  - `tab_dispatch_event` (function, line 852) `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const ch...`
  - `tab_dispatch_mouse` (function, line 896) `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const ch...`
  - `tab_read_view` (function, line 906) `tab_status tab_read_view(tab *t, tab_page *out)`
  - `tab_await_result` (function, line 910) `static tab_status tab_await_result(tab *t)`
  - `tab_await_result_inner` (function, line 918) `static tab_status tab_await_result_inner(tab *t)`
  - `tab_read_view_ex` (function, line 927) `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)`
  - `tab_eval` (function, line 1049) `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)`
  - `tab_decode_image_op` (function, line 1090) `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,
        ...`
  - `tab_decode_image` (function, line 1137) `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)`
  - `tab_decode_image_data_url` (function, line 1144) `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)`
  - `tab_alive` (function, line 1158) `int tab_alive(const tab *t)`
  - `tab_child_pid` (function, line 1164) `pid_t tab_child_pid(const tab *t)`
  - `tab_close` (function, line 1168) `void tab_close(tab *t)`
  - `dispose_main` (function, line 1191) `static void *dispose_main(void *arg)`
  - `tab_dispose` (function, line 1193) `void tab_dispose(tab *t)`
  - `tab_page_free` (function, line 1201) `void tab_page_free(tab_page *p)`
  - `tab_eval_result_free` (function, line 1237) `void tab_eval_result_free(tab_eval_result *r)`
  - `tab_image_free` (function, line 1246) `void tab_image_free(tab_image *img)`
  - `tab_geometry_send` (function, line 1258) `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)`
  - `geometry_encode` (function, line 1276) `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)`
  - `tab_set_geometry` (function, line 1286) `tab_status tab_set_geometry(tab *t, const jg_table *g)`
  - `job_discard` (function, line 1300) `static void job_discard(tab *t)`
  - `tab_async_sync` (function, line 1313) `static void tab_async_sync(tab *t)`
  - `deliver_input` (function, line 1335) `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)`
  - `job_main` (function, line 1353) `static void *job_main(void *arg)`
  - `tab_async_fd` (function, line 1372) `int tab_async_fd(tab *t)`
  - `tab_async_busy` (function, line 1381) `int tab_async_busy(const tab *t)`
  - `tab_async_done` (function, line 1385) `int tab_async_done(const tab *t)`
  - `job_start` (function, line 1392) `static tab_status job_start(tab *t)`
  - `tab_tick_async` (function, line 1405) `tab_status tab_tick_async(tab *t, int elapsed_ms)`
  - `tab_input_async` (function, line 1415) `tab_status tab_input_async(tab *t, iq_item *in)`
  - `tab_geometry_async` (function, line 1430) `tab_status tab_geometry_async(tab *t, const jg_table *g)`
  - `tab_async_finish` (function, line 1445) `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)`
  - `tab_popstate` (function, line 1467) `tab_status tab_popstate(tab *t, int index, tab_page *out)`
  - `do_ws_event` (function, line 1474) `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
 ...`
  - `tab_ws_event` (function, line 1495) `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
       ...`
  - `tab_set_storage` (function, line 1501) `void tab_set_storage(tab *t, const char *blob, size_t len)`
  - `tab_anchor_free` (function, line 1514) `void tab_anchor_free(tab_anchor *a)`
  - `tab_anchor_query` (function, line 1520) `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                 ...`
  - `tab_anchor_query_ex` (function, line 1525) `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
              ...`
  - `tab_async_join` (function, line 21) `static void tab_async_join(tab *t);`
  - `tab_write_full` (function, line 1263) `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);`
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
  - `tl_columns_fixed` (function, line 210) `double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap,
               ...`
  - `tl_tops_above` (function, line 250) `static size_t tl_tops_above(const double *y, size_t n, double p)`
  - `tl_moved` (function, line 262) `static double tl_moved(double p, size_t gaps, size_t above, size_t rows, double gap, double tall,...`
  - `tl_fill_rows` (function, line 267) `double tl_fill_rows(const double *y, const double *h, size_t n, double gap, double used_h, double...`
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

## src/text_shape.c
- Doc: ft_lib: A FreeType face and the bytes it reads live as long as cairo's reference to them: cairo...
- Layer: utility
- Language: c
- Symbols:
  - `tsh_entry` (struct, line 43)
  - `ft_lib` (struct, line 118)
  - `ft_owned` (struct, line 166)
  - `tsh_web` (struct, line 353)
  - `tsh_webset` (struct, line 362)
  - `tsh_lfam` (struct, line 782)
  - `tsh_llist` (struct, line 788)
  - `tsh_fb` (struct, line 1011)
  - `tsh_cover_ctx` (struct, line 1192)
  - `tsh_fb_cp` (struct, line 1028)
  - `tsh_measure_slot` (struct, line 1347)
  - `loaded` (type_alias, line 42) `typedef struct tsh_entry { int loaded;`
  - `ft` (type_alias, line 118) `typedef struct ft_lib { FT_Library ft;`
  - `face` (type_alias, line 165) `typedef struct ft_owned { FT_Face face;`
  - `used` (type_alias, line 352) `typedef struct tsh_web { int used;`
  - `name` (type_alias, line 781) `typedef struct tsh_lfam { char name[TSH_FAMILY_MAX];`
  - `file` (type_alias, line 1010) `typedef struct tsh_fb { char file[512];`
  - `entry_opsz_for` (function, line 68) `static int entry_opsz_for(const tsh_entry *e, double px)`
  - `entry_apply_size` (function, line 77) `static void entry_apply_size(tsh_entry *e, double px)`
  - `generic_name` (function, line 104) `static const char *generic_name(int family)`
  - `lib_unref` (function, line 124) `static void lib_unref(ft_lib *l)`
  - `backend_init` (function, line 130) `static int backend_init(void)`
  - `read_font_file` (function, line 150) `static unsigned char *read_font_file(const char *path, long *out_n)`
  - `ft_owned_free` (function, line 172) `static void ft_owned_free(void *p)`
  - `cairo_owning` (function, line 181) `static cairo_font_face_t *cairo_owning(FT_Face ft, unsigned char *bytes)`
  - `instance_weight` (function, line 202) `static int instance_weight(FT_Face ft)`
  - `entry_describe` (function, line 216) `static void entry_describe(tsh_entry *e)`
  - `entry_synth` (function, line 226) `static int entry_synth(const tsh_entry *e, int bold, int italic)`
  - `synth_bold_advance` (function, line 232) `static double synth_bold_advance(double px)`
  - `synth_base_free` (function, line 234) `static void synth_base_free(void *p)`
  - `entry_face` (function, line 238) `static cairo_font_face_t *entry_face(tsh_entry *e, int faux)`
  - `set_run_font` (function, line 259) `static void set_run_font(cairo_t *cr, tsh_entry *e, int how, double px)`
  - `load_entry_named` (function, line 271) `static int load_entry_named(tsh_entry *e, const char *fam, int bold, int italic)`
  - `load_entry_file` (function, line 301) `static int load_entry_file(tsh_entry *e, const char *path, int index)`
  - `load_entry` (function, line 331) `static int load_entry(tsh_entry *e, int family, int bold, int italic)`
  - `get_entry` (function, line 335) `static tsh_entry *get_entry(int family, int bold, int italic)`
  - `next_gen` (function, line 372) `static unsigned next_gen(void)`
  - `web_entry_free` (function, line 378) `static void web_entry_free(tsh_web *w)`
  - `web_magic_ok` (function, line 389) `static int web_magic_ok(const unsigned char *b, size_t n)`
  - `web_make_entry` (function, line 446) `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, double weight,...`
  - `key_weight` (function, line 499) `static double key_weight(int bold)`
  - `tsh_face_generation` (function, line 502) `unsigned tsh_face_generation(void)`
  - `tsh_webfont_register` (function, line 506) `int tsh_webfont_register(const char *name,
                         const unsigned char *bytes, s...`
  - `tsh_webfont_clear` (function, line 565) `void tsh_webfont_clear(void)`
  - `tsh_webset_new` (function, line 571) `tsh_webset *tsh_webset_new(void)`
  - `tsh_webset_use` (function, line 577) `tsh_webset *tsh_webset_use(tsh_webset *s)`
  - `tsh_webset_free` (function, line 583) `void tsh_webset_free(tsh_webset *s)`
  - `web_slot` (function, line 591) `static tsh_entry *web_slot(unsigned h, int bold, int italic)`
  - `web_weighted` (function, line 605) `static tsh_entry *web_weighted(unsigned face, int bold, int italic)`
  - `web_find` (function, line 634) `static tsh_entry *web_find(unsigned h, int bold, int italic)`
  - `entry_free` (function, line 643) `static void entry_free(tsh_entry *e)`
  - `ascii_ieq` (function, line 655) `static int ascii_ieq(const char *a, const char *b)`
  - `tsh_family_is_generic` (function, line 664) `int tsh_family_is_generic(const char *name)`
  - `tsh_pick_from_list` (function, line 676) `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,
                  ...`
  - `tsh_pick_family` (function, line 697) `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,
        ...`
  - `fc_installed` (function, line 710) `static int fc_installed(const char *name, void *ctx)`
  - `fc_resolve` (function, line 753) `static int fc_resolve(const char *name, char *out, size_t cap, void *ctx)`
  - `local_clear` (function, line 798) `static void local_clear(void)`
  - `lfam_index` (function, line 809) `static int lfam_index(const char *fam)`
  - `tsh_local_handle` (function, line 817) `int tsh_local_handle(const char *list)`
  - `local_entry` (function, line 836) `static tsh_entry *local_entry(int handle, int bold, int italic)`
  - `get_entry_ex` (function, line 856) `static tsh_entry *get_entry_ex(const tsh_font *f)`
  - `tsh_ready` (function, line 868) `int tsh_ready(void)`
  - `tsh_shape` (function, line 873) `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,
                ...`
  - `utf8_next` (function, line 923) `static unsigned utf8_next(const char *s, size_t n, size_t *len)`
  - `is_private_use` (function, line 942) `static int is_private_use(unsigned cp)`
  - `rides_previous` (function, line 947) `static int rides_previous(unsigned cp)`
  - `emoji_by_default` (function, line 956) `static int emoji_by_default(unsigned cp)`
  - `tsh_segment` (function, line 971) `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,
                tsh_...`
  - `fb_clear` (function, line 1036) `static void fb_clear(void)`
  - `fb_match_covering` (function, line 1056) `static FcPattern *fb_match_covering(FcPattern *pat, unsigned cp)`
  - `fb_entry` (function, line 1080) `static tsh_entry *fb_entry(unsigned cp, int bold)`
  - `cjk_family` (function, line 1099) `static const char *cjk_family(unsigned cp)`
  - `fb_load` (function, line 1109) `static size_t fb_load(FcPattern *match, int bold)`
  - `fb_entry_uncached` (function, line 1131) `static tsh_entry *fb_entry_uncached(unsigned cp, int bold)`
  - `emoji_entry` (function, line 1171) `static tsh_entry *emoji_entry(void)`
  - `entry_has` (function, line 1199) `static int entry_has(tsh_entry *e, unsigned cp)`
  - `cover_cp` (function, line 1212) `static int cover_cp(unsigned cp, void *vctx)`
  - `shape_entry` (function, line 1233) `static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,
            ...`
  - `shape_runs` (function, line 1270) `static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,
               ...`
  - `tsh_measure` (function, line 1357) `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)`
  - `tsh_draw` (function, line 1397) `tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,
                    double x, doub...`
  - `tsh_face` (function, line 1404) `cairo_font_face_t *tsh_face(const tsh_font *f)`
  - `tsh_shutdown` (function, line 1410) `void tsh_shutdown(void)`
  - `characters` (function, line 268) `* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e...`
  - `slice` (function, line 388) `* woff2 slice (spec/webfont.md);`
  - `blob` (function, line 465) `* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare...`
  - `_POSIX_C_SOURCE` (macro, line 12) `#define _POSIX_C_SOURCE`
  - `TSH_MAX_FONT_BYTES` (macro, line 34) `#define TSH_MAX_FONT_BYTES`
  - `TSH_CACHE_SLOTS` (macro, line 38) `#define TSH_CACHE_SLOTS`
  - `TSH_WGHT_SEMIBOLD` (macro, line 41) `#define TSH_WGHT_SEMIBOLD`
  - `TSH_OBLIQUE_SKEW` (macro, line 257) `#define TSH_OBLIQUE_SKEW`
  - `TSH_WEB_SLOTS` (macro, line 351) `#define TSH_WEB_SLOTS`
  - `TSH_WGHT_REGULAR` (macro, line 404) `#define TSH_WGHT_REGULAR`
  - `TSH_WGHT_BOLD` (macro, line 405) `#define TSH_WGHT_BOLD`
  - `TSH_VAR_AXES_MAX` (macro, line 406) `#define TSH_VAR_AXES_MAX`
  - `TSH_SUBS_MAX` (macro, line 724) `#define TSH_SUBS_MAX`
  - `TSH_BLANK_GLYPH` (macro, line 939) `#define TSH_BLANK_GLYPH`
  - `TSH_FB_SLOTS` (macro, line 1008) `#define TSH_FB_SLOTS`
  - `TSH_FB_BLOCKS` (macro, line 1009) `#define TSH_FB_BLOCKS`
  - `TSH_FB_CP_SLOTS` (macro, line 1027) `#define TSH_FB_CP_SLOTS`
  - `TSH_MAX_RUNS` (macro, line 1266) `#define TSH_MAX_RUNS`
  - `TSH_MEASURE_SLOTS` (macro, line 1345) `#define TSH_MEASURE_SLOTS`
  - `TSH_MEASURE_TEXT_MAX` (macro, line 1346) `#define TSH_MEASURE_TEXT_MAX`
- Depends on: `include/css.h`, `include/text_shape.h`, `include/webfont.h`, `src/emoji_pres.inc`


Next: [KB_src_p17.md](KB_src_p17.md)
