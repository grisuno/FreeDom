# Symbols (page 29 of 41)
Previous: [SYMBOLS_p28.md](SYMBOLS_p28.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `EPIPE` | function | `src/tab_child_ev.c:643` | `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();` |
| `_GNU_SOURCE` | macro | `src/tab_child_ev.c:6` | `#define _GNU_SOURCE` |
| `child_debug_attach` | function | `src/tab_child_ev.c:488` | `void child_debug_attach(child_state *cs)` |
| `child_debug_op` | function | `src/tab_child_ev.c:495` | `static int child_debug_op(child_state *cs, int rfd)` |
| `child_handle_click` | function | `src/tab_child_ev.c:261` | `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)` |
| `child_handle_decode_image` | function | `src/tab_child_ev.c:572` | `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)` |
| `child_handle_decode_image_data` | function | `src/tab_child_ev.c:601` | `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)` |
| `child_handle_eval` | function | `src/tab_child_ev.c:512` | `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)` |
| `child_handle_event` | function | `src/tab_child_ev.c:309` | `static void child_handle_event(int wfd, child_state *cs)` |
| `child_handle_geom` | function | `src/tab_child_ev.c:426` | `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)` |
| `child_handle_mouse` | function | `src/tab_child_ev.c:371` | `static void child_handle_mouse(int wfd, child_state *cs)` |
| `child_handle_mutation` | function | `src/tab_child_ev.c:119` | `static void child_handle_mutation(int wfd, child_state *cs, int is_tick,                         ...` |
| `child_handle_mutation_ex` | function | `src/tab_child_ev.c:136` | `static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,                      ...` |
| `child_handle_submit` | function | `src/tab_child_ev.c:443` | `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)` |
| `child_new_faces` | function | `src/tab_child_ev.c:18` | `static char *child_new_faces(child_state *cs, size_t *len)` |
| `child_next_timer_ms` | function | `src/tab_child_ev.c:108` | `int32_t child_next_timer_ms(child_state *cs)` |
| `child_pause` | function | `src/tab_child_ev.c:474` | `static char *child_pause(void *vcs, const char *state, size_t n)` |
| `child_reply_after_event` | function | `src/tab_child_ev.c:129` | `static void child_reply_after_event(int wfd, child_state *cs, int default_action)` |
| `child_set_viewport` | function | `src/tab_child_ev.c:412` | `static void child_set_viewport(child_state *cs, int vp)` |
| `depth` | function | `src/tab_child_ev.c:675` | `* defense in depth (seccomp already excludes open/socket/exec);` |
| `gen_session_key` | function | `src/tab_child_ev.c:621` | `static uint64_t gen_session_key(void)` |
| `here` | function | `src/tab_child_ev.c:177` | `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...` |
| `jx_port_deliver` | function | `src/tab_child_ev.c:755` | `&& jx_port_deliver(cs.xport, (uint16_t)wid, wdata, wlen) == 0                     && wlen > 2 && ...` |
| `navigation` | function | `src/tab_child_ev.c:267` | `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written  * befo...` |
| `pointer_target` | function | `src/tab_child_ev.c:355` | `static dom_node_id pointer_target(child_state *cs, dom_node_id named, double x, double y)` |
| `read_seeds` | function | `src/tab_child_ev.c:84` | `static int read_seeds(int rfd, tab_stored *s)` |
| `stored_free` | function | `src/tab_child_ev.c:79` | `static void stored_free(tab_stored *s)` |
| `tab_worker_run` | function | `src/tab_child_ev.c:641` | `void tab_worker_run(int rfd, int wfd)` |
| `tab_write_full` | function | `src/tab_child_ev.c:241` | `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 \|\| tab_write_full(wfd, text, xl) == 0) &&...` |
| `tzset` | function | `src/tab_child_ev.c:659` | `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);` |
| `viewport_h_of` | function | `src/tab_child_ev.c:405` | `static int viewport_h_of(int vp)` |
| `write_opens` | function | `src/tab_child_ev.c:96` | `int write_opens(int wfd, child_state *cs)` |
| `write_page_op` | function | `src/tab_child_ev.c:34` | `static int write_page_op(int wfd, int32_t kind, int32_t id, const char *data, size_t len)` |
| `write_storage` | function | `src/tab_child_ev.c:63` | `int write_storage(int wfd, child_state *cs)` |
| `write_ws` | function | `src/tab_child_ev.c:42` | `int write_ws(int wfd, child_state *cs)` |
| `EXT_USER_KEY` | macro | `src/tab_child_js.c:272` | `#define EXT_USER_KEY(ext, ord)` |
| `URL` | function | `src/tab_child_js.c:36` | `* base that IS a URL (a module, a data: URL) is left alone. */ if (!url_has_scheme(base) && cs != NULL &&...` |
| `WHERE` | function | `src/tab_child_js.c:830` | `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...` |
| `_GNU_SOURCE` | macro | `src/tab_child_js.c:6` | `#define _GNU_SOURCE` |
| `autofocus_node` | function | `src/tab_child_js.c:111` | `static dom_node_id autofocus_node(const dom_index *idx)` |
| `buffer` | function | `src/tab_child_js.c:690` | `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...` |
| `child_ext_decode` | function | `src/tab_child_js.c:241` | `wx_item *child_ext_decode(child_state *cs, size_t *n)` |
| `child_ext_inject` | function | `src/tab_child_js.c:424` | `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len)` |
| `child_ext_run` | function | `src/tab_child_js.c:373` | `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at)` |
| `child_handle_load` | function | `src/tab_child_js.c:458` | `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,                   ...` |
| `child_prescript_view` | function | `src/tab_child_js.c:187` | `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,              ...` |
| `child_send_preview` | function | `src/tab_child_js.c:219` | `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)` |
| `content` | function | `src/tab_child_js.c:911` | `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...` |
| `does` | function | `src/tab_child_js.c:574` | `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js...` |
| `ext_boot` | function | `src/tab_child_js.c:310` | `static void ext_boot(child_state *cs, uint16_t ext, int world, const char *what, char *src, size_...` |
| `ext_eval` | function | `src/tab_child_js.c:279` | `static void ext_eval(child_state *cs, uint16_t ext, int world, const char *what, const char *src,...` |
| `ext_eval_in` | function | `src/tab_child_js.c:283` | `static void ext_eval_in(child_state *cs, uint16_t ext, int world, uint32_t key, const char *what,...` |
| `ext_offer` | function | `src/tab_child_js.c:304` | `static int ext_offer(child_state *cs, uint16_t ext, char *chan)` |
| `ext_scripts` | function | `src/tab_child_js.c:349` | `static void ext_scripts(child_state *cs, const wx_item *it, size_t n, uint16_t ext, wx_run_at at,...` |
| `ext_settle` | function | `src/tab_child_js.c:297` | `static void ext_settle(child_state *cs)` |
| `ext_user_open` | function | `src/tab_child_js.c:335` | `static int ext_user_open(child_state *cs, uint16_t ext, uint32_t ord, const wx_item *it)` |
| `id` | type_alias | `src/tab_child_js.c:403` | `typedef struct inject_msg { uint64_t id;` |
| `inject_failed` | function | `src/tab_child_js.c:418` | `static void inject_failed(child_state *cs, uint16_t ext, uint64_t id)` |
| `inject_head` | function | `src/tab_child_js.c:407` | `static int inject_head(const char *d, size_t len, inject_msg *o)` |
| `inject_msg` | struct | `src/tab_child_js.c:404` | `` |
| `libraries` | function | `src/tab_child_js.c:612` | `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...` |
| `once` | function | `src/tab_child_js.c:985` | `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);` |
| `page` | function | `src/tab_child_js.c:919` | `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...` |
| `swap` | function | `src/tab_child_js.c:1001` | `* display:none hiding an element via class swap (CSS, not      * DOM removal). */     if (ok && v...` |
| `tab_mod_fetch` | function | `src/tab_child_js.c:60` | `static char *tab_mod_fetch(void *host, const char *url, size_t *len)` |
| `tab_mod_resolve` | function | `src/tab_child_js.c:30` | `static int tab_mod_resolve(void *host, const char *base, const char *spec,                       ...` |
| `tab_url_resolve` | function | `src/tab_child_js.c:16` | `int tab_url_resolve(void *ctx, const char *base, const char *ref,                     char *out, ...` |
| `tab_write_full` | function | `src/tab_child_js.c:1017` | `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 \|\| tab_write_full(wfd, text, xl) == 0) &&...` |
| `write_history` | function | `src/tab_child_js.c:82` | `int write_history(int wfd, child_state *cs)` |
| `write_scroll` | function | `src/tab_child_js.c:129` | `int write_scroll(int wfd, child_state *cs)` |
| `_GNU_SOURCE` | macro | `src/tab_child_layout.c:7` | `#define _GNU_SOURCE` |
| `ask_parent` | function | `src/tab_child_layout.c:29` | `static int32_t *ask_parent(child_state *cs, pv_view *v, size_t *n)` |
| `child_install_geometry` | function | `src/tab_child_layout.c:15` | `int child_install_geometry(child_state *cs, const int32_t *words, size_t n)` |
| `child_layout` | function | `src/tab_child_layout.c:39` | `void child_layout(void *ctx)` |
| `_GNU_SOURCE` | macro | `src/tab_child_motion.c:6` | `#define _GNU_SOURCE` |
| `child_motion` | function | `src/tab_child_motion.c:17` | `void child_motion(child_state *cs, const pv_view *v)` |
| `child_motion_free` | function | `src/tab_child_motion.c:25` | `void child_motion_free(child_state *cs)` |
| `motion_event` | function | `src/tab_child_motion.c:10` | `static void motion_event(void *user, int32_t node, int ev, int anim, uint32_t what, double after_...` |
| `SETTLE_REACH` | macro | `src/tab_child_point.c:73` | `#define SETTLE_REACH` |
| `by_handle` | function | `src/tab_child_point.c:14` | `static int by_handle(const void *a, const void *b)` |
| `child_elements_at` | function | `src/tab_child_point.c:88` | `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap)` |
| `has` | function | `src/tab_child_point.c:19` | `static int has(const dom_node_id *set, size_t n, dom_node_id h)` |
| `next_in` | function | `src/tab_child_point.c:35` | `static dom_node_id next_in(const dom_index *ix, const dom_node_id *set, size_t n, dom_node_id cur...` |
| `settle_blocks` | function | `src/tab_child_point.c:77` | `static void settle_blocks(child_state *cs, double py)` |
| `stack_inputs` | function | `src/tab_child_point.c:50` | `static void stack_inputs(child_state *cs, hs_elem *e)` |
| `step` | function | `src/tab_child_point.c:25` | `static dom_node_id step(const dom_index *ix, dom_node_id p, dom_node_id c)` |
| `BASE_SCAN_MAX` | macro | `src/tab_internal.h:477` | `#define BASE_SCAN_MAX` |
| `FREEDOM_TAB_INTERNAL_H` | macro | `src/tab_internal.h:7` | `#define FREEDOM_TAB_INTERNAL_H` |
| `PV_MAX_CONTAINERS_WIRE` | macro | `src/tab_internal.h:123` | `#define PV_MAX_CONTAINERS_WIRE` |
| `TAB_ASYNC_THREADS` | macro | `src/tab_internal.h:182` | `#define TAB_ASYNC_THREADS` |
| `TAB_CANCEL_POLL_MS` | macro | `src/tab_internal.h:446` | `#define TAB_CANCEL_POLL_MS` |
| `TAB_CQ_REDERIVE_MAX` | macro | `src/tab_internal.h:325` | `#define TAB_CQ_REDERIVE_MAX` |
| `TAB_FRAME_OPENER_BIT` | macro | `src/tab_internal.h:153` | `#define TAB_FRAME_OPENER_BIT` |
| `TAB_IOBUF_BYTES` | macro | `src/tab_internal.h:80` | `#define TAB_IOBUF_BYTES` |
| `TAB_MAX_ASYNC_PENDING` | macro | `src/tab_internal.h:180` | `#define TAB_MAX_ASYNC_PENDING` |
| `TAB_MAX_BATCH_BYTES` | macro | `src/tab_internal.h:183` | `#define TAB_MAX_BATCH_BYTES` |
| `TAB_MAX_EXTERN_CSS` | macro | `src/tab_internal.h:204` | `#define TAB_MAX_EXTERN_CSS` |
| `TAB_MAX_GEOM_WORDS` | macro | `src/tab_internal.h:160` | `#define TAB_MAX_GEOM_WORDS` |
| `TAB_MAX_HIST_BYTES` | macro | `src/tab_internal.h:151` | `#define TAB_MAX_HIST_BYTES` |
| `TAB_MAX_HIST_OPS` | macro | `src/tab_internal.h:150` | `#define TAB_MAX_HIST_OPS` |
| `TAB_MAX_JS_JOBS` | macro | `src/tab_internal.h:190` | `#define TAB_MAX_JS_JOBS` |
| `TAB_MAX_NET_ROUNDS` | macro | `src/tab_internal.h:181` | `#define TAB_MAX_NET_ROUNDS` |
| `TAB_MAX_OPEN_BYTES` | macro | `src/tab_internal.h:157` | `#define TAB_MAX_OPEN_BYTES` |
| `TAB_MAX_RUNS` | macro | `src/tab_internal.h:119` | `#define TAB_MAX_RUNS` |
| `TAB_MAX_STORAGE` | macro | `src/tab_internal.h:146` | `#define TAB_MAX_STORAGE` |
| `TAB_MAX_SUBREQ` | macro | `src/tab_internal.h:187` | `#define TAB_MAX_SUBREQ` |
| `TAB_MAX_SUBRESOURCE` | macro | `src/tab_internal.h:189` | `#define TAB_MAX_SUBRESOURCE` |
| `TAB_MAX_UPLOAD` | macro | `src/tab_internal.h:188` | `#define TAB_MAX_UPLOAD` |
| `TAB_MAX_URL` | macro | `src/tab_internal.h:126` | `#define TAB_MAX_URL` |
| `TAB_MAX_USER_CSS` | macro | `src/tab_internal.h:205` | `#define TAB_MAX_USER_CSS` |
| `TAB_MAX_WS_MSG` | macro | `src/tab_internal.h:142` | `#define TAB_MAX_WS_MSG` |
| `TAB_NET_FRAMES_BIT` | macro | `src/tab_internal.h:154` | `#define TAB_NET_FRAMES_BIT` |
| `TAB_NET_INLINE_BIT` | macro | `src/tab_internal.h:155` | `#define TAB_NET_INLINE_BIT` |
| `TAB_NET_WEBGL_BIT` | macro | `src/tab_internal.h:156` | `#define TAB_NET_WEBGL_BIT` |
| `TAB_SCREEN_H` | macro | `src/tab_internal.h:107` | `#define TAB_SCREEN_H` |
| `TAB_SCREEN_W` | macro | `src/tab_internal.h:106` | `#define TAB_SCREEN_W` |
| `TAB_WIRE_A_N` | macro | `src/tab_internal.h:112` | `#define TAB_WIRE_A_N` |
| `TAB_WIRE_BOX_F_N` | macro | `src/tab_internal.h:114` | `#define TAB_WIRE_BOX_F_N` |
| `TAB_WIRE_B_N` | macro | `src/tab_internal.h:113` | `#define TAB_WIRE_B_N` |
| `TAB_WIRE_GRID_N` | macro | `src/tab_internal.h:115` | `#define TAB_WIRE_GRID_N` |
| `TAB_WIRE_HEAD_N` | macro | `src/tab_internal.h:111` | `#define TAB_WIRE_HEAD_N` |
| `budget_remaining_ms` | function | `src/tab_internal.h:516` | `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);` |
| `child_abs` | function | `src/tab_internal.h:486` | `const char *child_abs(child_state *cs, const char *url, char *out, size_t cap);` |
| `child_attach_canvases` | function | `src/tab_internal.h:561` | `void child_attach_canvases(js_context *js, pv_view *v);` |
| `child_base` | function | `src/tab_internal.h:478` | `const char *child_base(child_state *cs);` |
| `child_base_forget` | function | `src/tab_internal.h:479` | `void child_base_forget(child_state *cs);` |
| `child_computed` | function | `src/tab_internal.h:469` | `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);` |
| `child_computed_style` | function | `src/tab_internal.h:466` | `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited, int *item);` |
| `child_cookie` | function | `src/tab_internal.h:492` | `const char *child_cookie(void *vctx, const char *set);` |
| `child_cookie_forget` | function | `src/tab_internal.h:493` | `void child_cookie_forget(child_state *cs);` |
| `child_cq` | function | `src/tab_internal.h:456` | `pv_cq_src *child_cq(child_state *cs);` |
| `child_cq_geometry_changed` | function | `src/tab_internal.h:457` | `void child_cq_geometry_changed(child_state *cs);` |
| `child_csp_install` | function | `src/tab_internal.h:483` | `int child_csp_install(child_state *cs);` |
| `child_csp_metas` | function | `src/tab_internal.h:482` | `int child_csp_metas(child_state *cs);` |
| `child_csp_request_ok` | function | `src/tab_internal.h:485` | `int child_csp_request_ok(child_state *cs, const char *url, const char *req_headers);` |
| `child_csp_script_ok` | function | `src/tab_internal.h:484` | `int child_csp_script_ok(child_state *cs, const hp_script *s);` |
| `child_debug_attach` | function | `src/tab_internal.h:540` | `void child_debug_attach(child_state *cs);` |
| `child_elements_at` | function | `src/tab_internal.h:468` | `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap);` |
| `child_ext_decode` | function | `src/tab_internal.h:539` | `wx_item *child_ext_decode(child_state *cs, size_t *n);` |
| `child_ext_inject` | function | `src/tab_internal.h:545` | `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len);` |
| `child_ext_run` | function | `src/tab_internal.h:543` | `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);` |
| `child_fetch` | function | `src/tab_internal.h:488` | `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...` |
| `child_fetch_stylesheets` | function | `src/tab_internal.h:522` | `void child_fetch_stylesheets(child_state *cs);` |
| `child_gl_exec` | function | `src/tab_internal.h:499` | `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);` |
| `child_handle_load` | function | `src/tab_internal.h:553` | `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...` |
| `child_js_flush` | function | `src/tab_internal.h:532` | `void child_js_flush(child_state *cs);` |
| `child_layout` | function | `src/tab_internal.h:474` | `void child_layout(void *ctx);` |
| `child_links_free` | function | `src/tab_internal.h:525` | `void child_links_free(child_state *cs);` |
| `child_links_install` | function | `src/tab_internal.h:523` | `int child_links_install(child_state *cs);` |
| `child_links_sync` | function | `src/tab_internal.h:524` | `void child_links_sync(child_state *cs);` |
| `child_load` | function | `src/tab_internal.h:512` | `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);` |
| `child_media_frames` | function | `src/tab_internal.h:496` | `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);` |
| `child_media_pcm` | function | `src/tab_internal.h:498` | `int child_media_pcm(void *vctx, const uint8_t *bytes, size_t len, mpc_set *out);` |
| `child_motion` | function | `src/tab_internal.h:507` | `void child_motion(child_state *cs, const pv_view *v);` |
| `child_motion_free` | function | `src/tab_internal.h:508` | `void child_motion_free(child_state *cs);` |
| `child_mse` | function | `src/tab_internal.h:497` | `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);` |
| `child_net_drain` | function | `src/tab_internal.h:500` | `void child_net_drain(child_state *cs, int settle_ms);` |
| `child_next_timer_ms` | function | `src/tab_internal.h:560` | `int32_t child_next_timer_ms(child_state *cs);` |
| `child_now_us` | function | `src/tab_internal.h:505` | `uint64_t child_now_us(void);` |
| `child_pointer_state` | function | `src/tab_internal.h:464` | `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last);` |
| `child_prepare_js` | function | `src/tab_internal.h:511` | `void child_prepare_js(child_state *cs);` |
| `child_rect` | function | `src/tab_internal.h:470` | `int child_rect(void *ctx, dom_node_id h, jg_rect *out, int client[2]);` |
| `child_reset_page` | function | `src/tab_internal.h:465` | `void child_reset_page(child_state *cs);` |
| `child_scroll_margins` | function | `src/tab_internal.h:551` | `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);` |
| `child_sheets` | function | `src/tab_internal.h:458` | `shc_cache *child_sheets(child_state *cs);` |
| `child_sri_ok` | function | `src/tab_internal.h:503` | `int child_sri_ok(child_state *cs, const char *integrity, const char *body, size_t len, const char *url);` |
| `child_start_parser_async` | function | `src/tab_internal.h:501` | `int child_start_parser_async(child_state *cs, const char *src, const char *integrity);` |
| `child_state` | struct | `src/tab_internal.h:215` | `` |
| `child_state_drawn` | function | `src/tab_internal.h:460` | `void child_state_drawn(child_state *cs, double ms);` |
| `child_state_stale` | function | `src/tab_internal.h:462` | `int child_state_stale(child_state *cs);` |
| `child_text` | function | `src/tab_internal.h:495` | `int child_text(void *vctx, const cvt_req *q, const char *family, const char *text, cvt_metrics *m, float **path);` |
| `child_user_css` | function | `src/tab_internal.h:535` | `void child_user_css(child_state *cs, const char *code, size_t n, int remove);` |
| `child_write_view` | function | `src/tab_internal.h:487` | `int child_write_view(int wfd, child_state *cs, pv_view *v);` |
| `css_text` | struct | `src/tab_internal.h:209` | `` |
| `ctype_is_css` | function | `src/tab_internal.h:518` | `int ctype_is_css(const char *ctype);` |
| `ctype_is_javascript` | function | `src/tab_internal.h:517` | `int ctype_is_javascript(const char *ctype);` |
| `data_script` | function | `src/tab_internal.h:549` | `char *data_script(const char *url, size_t *len);` |
| `fd` | type_alias | `src/tab_internal.h:81` | `typedef struct tab_iobuf { int fd;` |
| `fd_write_io` | function | `src/tab_internal.h:494` | `int fd_write_io(void *c, void *buf, size_t n);` |
| `fetched` | function | `src/tab_internal.h:528` | `* load whose author sheets are not fetched (with them, every links compose includes it). */ void...` |
| `fn` | type_alias | `src/tab_internal.h:443` | `typedef struct tab_net_fn { tab_fetch_fn fn;` |
| `ignore_sigpipe` | function | `src/tab_internal.h:563` | `void ignore_sigpipe(void);` |
| `inject_video_into_view` | function | `src/tab_internal.h:548` | `void inject_video_into_view(child_state *cs, pv_view **vp);` |
| `load` | function | `src/tab_internal.h:354` | `* subresource requests this load (set per page: host in allow.conf AND js.conf);` |
| `log_external_skip` | function | `src/tab_internal.h:546` | `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);` |
| `net_reply` | struct | `src/tab_internal.h:334` | `` |
| `one` | function | `src/tab_internal.h:472` | `* script about to measure gets one (jd_layout_fn). */ int child_install_geometry(child_state *cs, const int32_t...` |
| `prof_lap` | function | `src/tab_internal.h:510` | `void prof_lap(const char *what, double *t0);` |
| `prof_now_ms` | function | `src/tab_internal.h:504` | `double prof_now_ms(void);` |
| `prof_on` | function | `src/tab_internal.h:509` | `int prof_on(void);` |
| `read_console` | function | `src/tab_internal.h:569` | `int read_console(int fd, fb_buffer *out);` |
| `read_field` | function | `src/tab_internal.h:565` | `int read_field(int fd, char **out, size_t *out_len);` |
| `read_field_max` | function | `src/tab_internal.h:566` | `int read_field_max(int fd, char **out, size_t *out_len, size_t max);` |
| `read_view` | function | `src/tab_internal.h:568` | `int read_view(int fd, pv_view **out);` |
| `status` | type_alias | `src/tab_internal.h:334` | `typedef struct net_reply { int32_t status;` |
| `tab` | struct | `src/tab_internal.h:346` | `` |
| `tab_batch_fill` | function | `src/tab_internal.h:588` | `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);` |
| `tab_fetch_one` | function | `src/tab_internal.h:580` | `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...` |
| `tab_fetch_with` | function | `src/tab_internal.h:577` | `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...` |
| `tab_iobuf` | struct | `src/tab_internal.h:81` | `` |
| `tab_net_fn` | struct | `src/tab_internal.h:443` | `` |
| `tab_net_fn_free` | function | `src/tab_internal.h:587` | `void tab_net_fn_free(void *p);` |
| `tab_op_budget_us` | function | `src/tab_internal.h:585` | `int64_t tab_op_budget_us(const tab *t);` |
| `tab_read_full` | function | `src/tab_internal.h:454` | `int tab_read_full(int fd, void *buf, size_t n);` |
| `tab_read_subreq_fields` | function | `src/tab_internal.h:583` | `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);` |
| `tab_refresh_alive` | function | `src/tab_internal.h:564` | `void tab_refresh_alive(tab *t);` |
| `tab_retire_batch` | function | `src/tab_internal.h:573` | `void tab_retire_batch(tab *t);` |
| `tab_serve_subreq` | function | `src/tab_internal.h:586` | `int tab_serve_subreq(tab *t, int net_granted, int css_granted);` |
| `tab_spawned` | struct | `src/tab_internal.h:434` | `` |
| `tab_subreq_permitted` | function | `src/tab_internal.h:574` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);` |
| `tab_url_resolve` | function | `src/tab_internal.h:521` | `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);` |
| `tab_wflush` | function | `src/tab_internal.h:452` | `int tab_wflush(void);` |
| `tab_worker_run` | function | `src/tab_internal.h:562` | `void tab_worker_run(int rfd, int wfd);` |
| `tab_write_full` | function | `src/tab_internal.h:453` | `int tab_write_full(int fd, const void *buf, size_t n);` |
| `tab_write_reply` | function | `src/tab_internal.h:575` | `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...` |
| `tl_rbuf` | variable | `src/tab_internal.h:450` | `extern _Thread_local tab_iobuf tl_rbuf;` |
| `tl_wbuf` | variable | `src/tab_internal.h:451` | `extern _Thread_local tab_iobuf tl_wbuf;` |
| `unchanged` | function | `src/tab_internal.h:284` | `* is unchanged (spec/sheet_cache.md);` |
| `write_console` | function | `src/tab_internal.h:515` | `int write_console(int wfd, const fb_buffer *log);` |
| `write_field` | function | `src/tab_internal.h:567` | `int write_field(int fd, const char *s);` |
| `write_history` | function | `src/tab_internal.h:550` | `int write_history(int wfd, child_state *cs);` |
| `write_op` | function | `src/tab_internal.h:570` | `int write_op(tab *t, uint8_t op);` |
| `write_opens` | function | `src/tab_internal.h:559` | `int write_opens(int wfd, child_state *cs);` |
| `write_scroll` | function | `src/tab_internal.h:552` | `int write_scroll(int wfd, child_state *cs);` |
| `write_storage` | function | `src/tab_internal.h:558` | `int write_storage(int wfd, child_state *cs);` |
| `write_view` | function | `src/tab_internal.h:514` | `int write_view(int wfd, const pv_view *v);` |
| `write_ws` | function | `src/tab_internal.h:557` | `int write_ws(int wfd, child_state *cs);` |
| `_GNU_SOURCE` | macro | `src/tab_parent.c:6` | `#define _GNU_SOURCE` |
| `debug_send` | function | `src/tab_parent.c:279` | `static int debug_send(tab *t, int on, const char *text, size_t n)` |
| `deliver_input` | function | `src/tab_parent.c:1481` | `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)` |
| `dispose_main` | function | `src/tab_parent.c:1328` | `static void *dispose_main(void *arg)` |
| `do_click_at` | function | `src/tab_parent.c:872` | `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...` |
| `do_submit` | function | `src/tab_parent.c:902` | `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)` |
| `do_ws_event` | function | `src/tab_parent.c:1620` | `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,  ...` |
| `fd_read_io` | function | `src/tab_parent.c:220` | `static int fd_read_io(void *c, void *buf, size_t n)` |
| `gate_js_nav` | function | `src/tab_parent.c:591` | `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,        ...` |
| `geometry_encode` | function | `src/tab_parent.c:1414` | `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)` |
| `hist_ops_free` | function | `src/tab_parent.c:347` | `static void hist_ops_free(tab_hist_op *ops, size_t n)` |
| `is_activation_event` | function | `src/tab_parent.c:412` | `static int is_activation_event(const char *type)` |
| `job_discard` | function | `src/tab_parent.c:1438` | `static void job_discard(tab *t)` |
| `job_join` | function | `src/tab_parent.c:1450` | `static void job_join(tab *t)` |
| `job_main` | function | `src/tab_parent.c:1499` | `static void *job_main(void *arg)` |
| `job_start` | function | `src/tab_parent.c:1538` | `static tab_status job_start(tab *t)` |
| `open_urls_free` | function | `src/tab_parent.c:421` | `static void open_urls_free(char **u, size_t n)` |
| `read_opens` | function | `src/tab_parent.c:432` | `static tab_status read_opens(tab *t, const char *page_url, int gesture,                          ...` |
| `read_scroll` | function | `src/tab_parent.c:561` | `static tab_status read_scroll(tab *t, tab_page *out)` |
| `read_ws` | function | `src/tab_parent.c:487` | `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)` |
| `stored_free` | function | `src/tab_parent.c:532` | `static void stored_free(tab_stored *s)` |
| `tab_alive` | function | `src/tab_parent.c:1287` | `int tab_alive(const tab *t)` |
| `tab_anchor_free` | function | `src/tab_parent.c:1660` | `void tab_anchor_free(tab_anchor *a)` |
| `tab_anchor_query` | function | `src/tab_parent.c:1666` | `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,                  ...` |
| `tab_anchor_query_ex` | function | `src/tab_parent.c:1671` | `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,               ...` |
| `tab_async_busy` | function | `src/tab_parent.c:1527` | `int tab_async_busy(const tab *t)` |
| `tab_async_done` | function | `src/tab_parent.c:1531` | `int tab_async_done(const tab *t)` |
| `tab_async_fd` | function | `src/tab_parent.c:1518` | `int tab_async_fd(tab *t)` |
| `tab_async_finish` | function | `src/tab_parent.c:1591` | `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)` |
| `tab_async_join` | function | `src/tab_parent.c:24` | `static void tab_async_join(tab *t);` |
| `tab_async_sync` | function | `src/tab_parent.c:1459` | `static void tab_async_sync(tab *t)` |
| `tab_await_result` | function | `src/tab_parent.c:1036` | `static tab_status tab_await_result(tab *t)` |
| `tab_await_result_inner` | function | `src/tab_parent.c:1045` | `static tab_status tab_await_result_inner(tab *t)` |
| `tab_batch` | function | `src/tab_parent.c:49` | `static sqb *tab_batch(tab *t)` |
| `tab_batch_discard` | function | `src/tab_parent.c:339` | `static void tab_batch_discard(tab *t)` |
| `tab_batch_run` | function | `src/tab_parent.c:39` | `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)` |
| `tab_batch_run_stable` | function | `src/tab_parent.c:31` | `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)` |
| `tab_child_pid` | function | `src/tab_parent.c:1293` | `pid_t tab_child_pid(const tab *t)` |
| `tab_click` | function | `src/tab_parent.c:868` | `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)` |
| `tab_click_at` | function | `src/tab_parent.c:887` | `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)` |
| `tab_close` | function | `src/tab_parent.c:1303` | `void tab_close(tab *t)` |
| `tab_debug_must_go` | function | `src/tab_parent.c:275` | `int tab_debug_must_go(tab *t)` |
| `tab_decode_image` | function | `src/tab_parent.c:1266` | `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)` |
| `tab_decode_image_data_url` | function | `src/tab_parent.c:1273` | `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)` |
| `tab_decode_image_op` | function | `src/tab_parent.c:1217` | `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,         ...` |
| `tab_dispatch_event` | function | `src/tab_parent.c:978` | `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,                               const ch...` |
| `tab_dispatch_mouse` | function | `src/tab_parent.c:1022` | `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,                               const ch...` |
| `tab_dispose` | function | `src/tab_parent.c:1330` | `void tab_dispose(tab *t)` |
| `tab_eval` | function | `src/tab_parent.c:1175` | `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)` |
| `tab_eval_result_free` | function | `src/tab_parent.c:1375` | `void tab_eval_result_free(tab_eval_result *r)` |
| `tab_geometry_async` | function | `src/tab_parent.c:1576` | `tab_status tab_geometry_async(tab *t, const jg_table *g)` |
| `tab_geometry_send` | function | `src/tab_parent.c:1396` | `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)` |
| `tab_grant_file` | function | `src/tab_parent.c:1297` | `size_t tab_grant_file(tab *t, const char *path, char *out, size_t cap)` |
| `tab_image_free` | function | `src/tab_parent.c:1384` | `void tab_image_free(tab_image *img)` |
| `tab_input_async` | function | `src/tab_parent.c:1561` | `tab_status tab_input_async(tab *t, iq_item *in)` |
| `tab_load` | function | `src/tab_parent.c:613` | `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)` |
| `tab_load_ex` | function | `src/tab_parent.c:640` | `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)` |
| `tab_load_full` | function | `src/tab_parent.c:656` | `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,             ...` |
| `tab_page_drop_opens` | function | `src/tab_parent.c:1338` | `void tab_page_drop_opens(tab_page *p)` |
| `tab_page_free` | function | `src/tab_parent.c:1345` | `void tab_page_free(tab_page *p)` |
| `tab_popstate` | function | `src/tab_parent.c:1613` | `tab_status tab_popstate(tab *t, int index, tab_page *out)` |
| `tab_read_view` | function | `src/tab_parent.c:1032` | `tab_status tab_read_view(tab *t, tab_page *out)` |
| `tab_read_view_ex` | function | `src/tab_parent.c:1054` | `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)` |
| `tab_resize` | function | `src/tab_parent.c:294` | `tab_status tab_resize(tab *t, int w, int h)` |
| `tab_serve_cookie` | function | `src/tab_parent.c:236` | `static int tab_serve_cookie(tab *t, int net_granted)` |
| `tab_serve_gl` | function | `src/tab_parent.c:194` | `static int tab_serve_gl(tab *t, int net_granted)` |
| `tab_serve_layout` | function | `src/tab_parent.c:175` | `static int tab_serve_layout(tab *t, int net_granted)` |
| `tab_serve_media` | function | `src/tab_parent.c:130` | `static int tab_serve_media(tab *t, int net_granted, int sound)` |
| `tab_serve_mse` | function | `src/tab_parent.c:223` | `static int tab_serve_mse(tab *t, int net_granted)` |
| `tab_serve_netwait` | function | `src/tab_parent.c:99` | `static int tab_serve_netwait(tab *t)` |
| `tab_serve_pause` | function | `src/tab_parent.c:253` | `static int tab_serve_pause(tab *t)` |
| `tab_serve_tag` | function | `src/tab_parent.c:322` | `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)` |
| `tab_serve_text` | function | `src/tab_parent.c:155` | `static int tab_serve_text(tab *t, int net_granted)` |
| `tab_set_breaks` | function | `src/tab_parent.c:285` | `tab_status tab_set_breaks(tab *t, const char *text, size_t n)` |
| `tab_set_cancel` | function | `src/tab_parent.c:623` | `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)` |
| `tab_set_debugger` | function | `src/tab_parent.c:268` | `void tab_set_debugger(tab *t, tab_pause_fn pause, tab_poke_fn poke, void *ctx)` |
| `tab_set_geometry` | function | `src/tab_parent.c:1424` | `tab_status tab_set_geometry(tab *t, const jg_table *g)` |
| `tab_set_preview` | function | `src/tab_parent.c:617` | `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)` |
| `tab_set_storage` | function | `src/tab_parent.c:1647` | `void tab_set_storage(tab *t, wst_area area, const char *blob, size_t len)` |
| `tab_submit` | function | `src/tab_parent.c:930` | `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)` |
| `tab_submit_async` | function | `src/tab_parent.c:72` | `static int tab_submit_async(tab *t, int net_granted, int css_granted)` |
| `tab_take_preview` | function | `src/tab_parent.c:307` | `static int tab_take_preview(tab *t)` |
| `tab_tick` | function | `src/tab_parent.c:892` | `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)` |
| `tab_tick_async` | function | `src/tab_parent.c:1551` | `tab_status tab_tick_async(tab *t, int elapsed_ms)` |
| `tab_write_full` | function | `src/tab_parent.c:1401` | `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);` |
| `tab_ws_event` | function | `src/tab_parent.c:1641` | `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,        ...` |
| `wait_reply` | function | `src/tab_parent.c:628` | `static int wait_reply(tab *t)` |
| `write_seeds` | function | `src/tab_parent.c:646` | `static int write_seeds(tab *t, int trusted)` |
| `ws_ops_free` | function | `src/tab_parent.c:478` | `static void ws_ops_free(tab_ws_op *ops, size_t n)` |
| `_GNU_SOURCE` | macro | `src/tab_view_in.c:6` | `#define _GNU_SOURCE` |
| `clip_pm_ok` | function | `src/tab_view_in.c:13` | `static int clip_pm_ok(int32_t v)` |
| `column` | function | `src/tab_view_in.c:309` | `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...` |
| `layout` | function | `src/tab_view_in.c:298` | `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....` |
| `rad_len_ok` | function | `src/tab_view_in.c:19` | `static int rad_len_ok(int32_t v, int dflt)` |
| `read_links` | function | `src/tab_view_in.c:48` | `static int read_links(int fd, pv_links *l)` |
| `read_motion` | function | `src/tab_view_in.c:31` | `static int read_motion(int fd, cmo_table *t)` |
| `read_view` | function | `src/tab_view_in.c:74` | `int read_view(int fd, pv_view **out)` |
| `read_view_raw` | function | `src/tab_view_in.c:87` | `static int read_view_raw(int fd, pv_view **out)` |
| `tests` | function | `src/tab_view_in.c:162` | `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...` |
| `_GNU_SOURCE` | macro | `src/tab_view_out.c:5` | `#define _GNU_SOURCE` |
| `write_links` | function | `src/tab_view_out.c:9` | `static int write_links(int wfd, const pv_links *l)` |
| `write_motion` | function | `src/tab_view_out.c:23` | `static int write_motion(int wfd, const cmo_table *t)` |
| `write_view` | function | `src/tab_view_out.c:34` | `int write_view(int wfd, const pv_view *v)` |
| `write_view_raw` | function | `src/tab_view_out.c:46` | `static int write_view_raw(int wfd, const pv_view *v)` |
| `_GNU_SOURCE` | macro | `src/tab_wire.c:5` | `#define _GNU_SOURCE` |
| `read_field` | function | `src/tab_wire.c:63` | `int read_field(int fd, char **out, size_t *out_len)` |
| `read_field_max` | function | `src/tab_wire.c:65` | `int read_field_max(int fd, char **out, size_t *out_len, size_t max)` |
| `tab_read_full` | function | `src/tab_wire.c:35` | `int tab_read_full(int fd, void *buf, size_t n)` |
| `tab_wflush` | function | `src/tab_wire.c:12` | `int tab_wflush(void)` |
| `tab_write_full` | function | `src/tab_wire.c:23` | `int tab_write_full(int fd, const void *buf, size_t n)` |
| `write_field` | function | `src/tab_wire.c:80` | `int write_field(int fd, const char *s)` |
| `TL_WEIGHT_MIN` | macro | `src/table_layout.c:15` | `#define TL_WEIGHT_MIN` |
| `tl_columns` | function | `src/table_layout.c:143` | `double tl_columns(const tl_cell *cells, size_t n, size_t ncols, double gap,                   dou...` |
| `tl_columns_fixed` | function | `src/table_layout.c:219` | `double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap,                ...` |
| `tl_distribute` | function | `src/table_layout.c:107` | `static void tl_distribute(const double *minw, const double *maxw, const int *sized,              ...` |
| `tl_fill` | struct | `src/table_layout.c:265` | `` |
| `tl_fill_rows` | function | `src/table_layout.c:302` | `double tl_fill_rows(const double *y, const double *h, const unsigned char *fixed, size_t n, doubl...` |
| `tl_intrinsic` | function | `src/table_layout.c:87` | `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap,                   dou...` |
| `tl_measure` | function | `src/table_layout.c:27` | `static void tl_measure(const tl_cell *cells, size_t n, size_t ncols, double gap,                 ...` |
| `tl_row_head` | function | `src/table_layout.c:259` | `static int tl_row_head(const double *y, size_t i)` |
| `tl_row_height` | function | `src/table_layout.c:275` | `static double tl_row_height(const tl_fill *f, size_t i, int *fixed)` |
| `tl_spread` | function | `src/table_layout.c:18` | `static void tl_spread(double *w, const double *weight, size_t c0, size_t c1, double extra)` |
| `pair_parity` | function | `src/text_case.c:8` | `static int pair_parity(uint32_t cp)` |
| `tc_is_lower` | function | `src/text_case.c:54` | `int tc_is_lower(uint32_t cp)` |
| `tc_lower` | function | `src/text_case.c:37` | `uint32_t tc_lower(uint32_t cp)` |
| `tc_smallcaps_runs` | function | `src/text_case.c:117` | `size_t tc_smallcaps_runs(const char *s, size_t n, int all, tc_run *out, size_t cap)` |
| `tc_transform` | function | `src/text_case.c:95` | `size_t tc_transform(const char *s, size_t n, int transform, int word_start,                     c...` |
| `tc_upper` | function | `src/text_case.c:18` | `uint32_t tc_upper(uint32_t cp)` |
| `utf8_decode` | function | `src/text_case.c:61` | `static size_t utf8_decode(const unsigned char *s, size_t n, uint32_t *cp)` |
| `utf8_len_of` | function | `src/text_case.c:91` | `static size_t utf8_len_of(uint32_t cp)` |
| `utf8_put` | function | `src/text_case.c:79` | `static void utf8_put(uint32_t cp, size_t len, unsigned char *out)` |
| `is_space` | function | `src/text_codec.c:29` | `static int is_space(char c)` |
| `label_row` | struct | `src/text_codec.c:7` | `` |
| `put_cp` | function | `src/text_codec.c:49` | `static size_t put_cp(char *o, uint32_t c)` |
| `restart` | function | `src/text_codec.c:95` | `static void restart(tcd_state *st)` |
| `tcd_decode` | function | `src/text_codec.c:97` | `tcd_status tcd_decode(tcd_state *st, const uint8_t *in, size_t n, int stream, char **out, size_t ...` |
| `tcd_label` | function | `src/text_codec.c:31` | `tcd_encoding tcd_label(const char *s, size_t n)` |
| `tcd_name` | function | `src/text_codec.c:44` | `const char *tcd_name(tcd_encoding e)` |
| `tcd_scrub` | function | `src/text_codec.c:167` | `void tcd_scrub(char *s, size_t n)` |
| `unit_at` | function | `src/text_codec.c:77` | `static uint32_t unit_at(const uint8_t *p, int be)` |
| `utf16_at` | function | `src/text_codec.c:80` | `static int utf16_at(const uint8_t *p, size_t n, int be, size_t *len, uint32_t *cp)` |
| `utf8_at` | function | `src/text_codec.c:62` | `static int utf8_at(const uint8_t *p, size_t n, size_t *len)` |
| `char_end` | function | `src/text_select.c:45` | `static size_t char_end(const txs_block *b, size_t off)` |
| `char_start` | function | `src/text_select.c:39` | `static size_t char_start(const txs_block *b, size_t off)` |
| `class_at` | function | `src/text_select.c:59` | `static int class_at(const txs_block *b, size_t off)` |
| `is_space` | function | `src/text_select.c:51` | `static int is_space(char c)` |
| `outside` | function | `src/text_select.c:18` | `static double outside(double v, double lo, double hi)` |
| `put` | function | `src/text_select.c:137` | `static void put(sink *k, const char *s, size_t n)` |
| `reads` | function | `src/text_select.c:180` | `static int reads(const txs_block *b, size_t n, txs_pos s, txs_pos e, const char *want, size_t wlen)` |
| `settle_forward` | function | `src/text_select.c:88` | `static int settle_forward(const txs_block *b, size_t n, txs_pos *p)` |
| `sink` | struct | `src/text_select.c:135` | `` |
| `step_back` | function | `src/text_select.c:78` | `static int step_back(const txs_block *b, txs_pos *p)` |
| `txs_all` | function | `src/text_select.c:123` | `int txs_all(const txs_block *b, size_t n, txs_pos *s, txs_pos *e)` |
| `txs_cmp` | function | `src/text_select.c:6` | `int txs_cmp(txs_pos a, txs_pos b)` |
| `txs_nearest` | function | `src/text_select.c:22` | `size_t txs_nearest(const txs_piece *p, size_t n, double x, double y)` |
| `txs_order` | function | `src/text_select.c:11` | `int txs_order(const txs_sel *sel, txs_pos *s, txs_pos *e)` |
| `txs_para` | function | `src/text_select.c:113` | `int txs_para(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e)` |
| `txs_rebase` | function | `src/text_select.c:187` | `int txs_rebase(const txs_block *b, size_t n, const char *want, size_t wlen, long node,           ...` |
| `txs_text` | function | `src/text_select.c:173` | `size_t txs_text(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *out, size_t cap)` |
| `txs_word` | function | `src/text_select.c:97` | `int txs_word(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e)` |
| `walk` | function | `src/text_select.c:143` | `static void walk(const txs_block *b, size_t n, txs_pos s, txs_pos e, sink *k)` |
| `TSH_BLANK_GLYPH` | macro | `src/text_shape.c:944` | `#define TSH_BLANK_GLYPH` |
| `TSH_CACHE_SLOTS` | macro | `src/text_shape.c:38` | `#define TSH_CACHE_SLOTS` |
| `TSH_FB_BLOCKS` | macro | `src/text_shape.c:1014` | `#define TSH_FB_BLOCKS` |
| `TSH_FB_CP_SLOTS` | macro | `src/text_shape.c:1032` | `#define TSH_FB_CP_SLOTS` |
| `TSH_FB_SLOTS` | macro | `src/text_shape.c:1013` | `#define TSH_FB_SLOTS` |
| `TSH_MAX_FONT_BYTES` | macro | `src/text_shape.c:34` | `#define TSH_MAX_FONT_BYTES` |
| `TSH_MAX_RUNS` | macro | `src/text_shape.c:1271` | `#define TSH_MAX_RUNS` |
| `TSH_MEASURE_SLOTS` | macro | `src/text_shape.c:1350` | `#define TSH_MEASURE_SLOTS` |
| `TSH_MEASURE_TEXT_MAX` | macro | `src/text_shape.c:1351` | `#define TSH_MEASURE_TEXT_MAX` |
| `TSH_OBLIQUE_SKEW` | macro | `src/text_shape.c:257` | `#define TSH_OBLIQUE_SKEW` |
| `TSH_SUBS_MAX` | macro | `src/text_shape.c:729` | `#define TSH_SUBS_MAX` |
| `TSH_VAR_AXES_MAX` | macro | `src/text_shape.c:406` | `#define TSH_VAR_AXES_MAX` |
| `TSH_WEB_SLOTS` | macro | `src/text_shape.c:351` | `#define TSH_WEB_SLOTS` |
| `TSH_WGHT_BOLD` | macro | `src/text_shape.c:405` | `#define TSH_WGHT_BOLD` |
| `TSH_WGHT_REGULAR` | macro | `src/text_shape.c:404` | `#define TSH_WGHT_REGULAR` |
| `TSH_WGHT_SEMIBOLD` | macro | `src/text_shape.c:41` | `#define TSH_WGHT_SEMIBOLD` |
| `_POSIX_C_SOURCE` | macro | `src/text_shape.c:12` | `#define _POSIX_C_SOURCE` |
| `ascii_ieq` | function | `src/text_shape.c:660` | `static int ascii_ieq(const char *a, const char *b)` |
| `backend_init` | function | `src/text_shape.c:130` | `static int backend_init(void)` |
| `blob` | function | `src/text_shape.c:465` | `* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare...` |
| `cairo_owning` | function | `src/text_shape.c:181` | `static cairo_font_face_t *cairo_owning(FT_Face ft, unsigned char *bytes)` |
| `characters` | function | `src/text_shape.c:268` | `* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e...` |
| `cjk_family` | function | `src/text_shape.c:1104` | `static const char *cjk_family(unsigned cp)` |
| `cover_cp` | function | `src/text_shape.c:1217` | `static int cover_cp(unsigned cp, void *vctx)` |
| `emoji_by_default` | function | `src/text_shape.c:961` | `static int emoji_by_default(unsigned cp)` |
| `emoji_entry` | function | `src/text_shape.c:1176` | `static tsh_entry *emoji_entry(void)` |
| `entry_apply_size` | function | `src/text_shape.c:77` | `static void entry_apply_size(tsh_entry *e, double px)` |
| `entry_describe` | function | `src/text_shape.c:216` | `static void entry_describe(tsh_entry *e)` |
| `entry_face` | function | `src/text_shape.c:238` | `static cairo_font_face_t *entry_face(tsh_entry *e, int faux)` |
| `entry_free` | function | `src/text_shape.c:648` | `static void entry_free(tsh_entry *e)` |
| `entry_has` | function | `src/text_shape.c:1204` | `static int entry_has(tsh_entry *e, unsigned cp)` |
| `entry_opsz_for` | function | `src/text_shape.c:68` | `static int entry_opsz_for(const tsh_entry *e, double px)` |
| `entry_synth` | function | `src/text_shape.c:226` | `static int entry_synth(const tsh_entry *e, int bold, int italic)` |
| `face` | type_alias | `src/text_shape.c:165` | `typedef struct ft_owned { FT_Face face;` |
| `fb_clear` | function | `src/text_shape.c:1041` | `static void fb_clear(void)` |
| `fb_entry` | function | `src/text_shape.c:1085` | `static tsh_entry *fb_entry(unsigned cp, int bold)` |
| `fb_entry_uncached` | function | `src/text_shape.c:1136` | `static tsh_entry *fb_entry_uncached(unsigned cp, int bold)` |
| `fb_load` | function | `src/text_shape.c:1114` | `static size_t fb_load(FcPattern *match, int bold)` |
| `fb_match_covering` | function | `src/text_shape.c:1061` | `static FcPattern *fb_match_covering(FcPattern *pat, unsigned cp)` |
| `fc_installed` | function | `src/text_shape.c:715` | `static int fc_installed(const char *name, void *ctx)` |
| `fc_resolve` | function | `src/text_shape.c:758` | `static int fc_resolve(const char *name, char *out, size_t cap, void *ctx)` |
| `file` | type_alias | `src/text_shape.c:1015` | `typedef struct tsh_fb { char file[512];` |
| `ft` | type_alias | `src/text_shape.c:118` | `typedef struct ft_lib { FT_Library ft;` |
| `ft_lib` | struct | `src/text_shape.c:118` | `` |
| `ft_owned` | struct | `src/text_shape.c:166` | `` |
| `ft_owned_free` | function | `src/text_shape.c:172` | `static void ft_owned_free(void *p)` |
| `generic_name` | function | `src/text_shape.c:104` | `static const char *generic_name(int family)` |
| `get_entry` | function | `src/text_shape.c:335` | `static tsh_entry *get_entry(int family, int bold, int italic)` |
| `get_entry_ex` | function | `src/text_shape.c:861` | `static tsh_entry *get_entry_ex(const tsh_font *f)` |
| `instance_weight` | function | `src/text_shape.c:202` | `static int instance_weight(FT_Face ft)` |
| `is_private_use` | function | `src/text_shape.c:947` | `static int is_private_use(unsigned cp)` |
| `key_weight` | function | `src/text_shape.c:499` | `static double key_weight(int bold)` |
| `lfam_index` | function | `src/text_shape.c:814` | `static int lfam_index(const char *fam)` |
| `lib_unref` | function | `src/text_shape.c:124` | `static void lib_unref(ft_lib *l)` |
| `load_entry` | function | `src/text_shape.c:331` | `static int load_entry(tsh_entry *e, int family, int bold, int italic)` |
| `load_entry_file` | function | `src/text_shape.c:301` | `static int load_entry_file(tsh_entry *e, const char *path, int index)` |
| `load_entry_named` | function | `src/text_shape.c:271` | `static int load_entry_named(tsh_entry *e, const char *fam, int bold, int italic)` |
| `loaded` | type_alias | `src/text_shape.c:42` | `typedef struct tsh_entry { int loaded;` |
| `local_clear` | function | `src/text_shape.c:803` | `static void local_clear(void)` |
| `local_entry` | function | `src/text_shape.c:841` | `static tsh_entry *local_entry(int handle, int bold, int italic)` |
| `name` | type_alias | `src/text_shape.c:786` | `typedef struct tsh_lfam { char name[TSH_FAMILY_MAX];` |
| `next_gen` | function | `src/text_shape.c:372` | `static unsigned next_gen(void)` |
| `read_font_file` | function | `src/text_shape.c:150` | `static unsigned char *read_font_file(const char *path, long *out_n)` |
| `rides_previous` | function | `src/text_shape.c:952` | `static int rides_previous(unsigned cp)` |
| `set_run_font` | function | `src/text_shape.c:259` | `static void set_run_font(cairo_t *cr, tsh_entry *e, int how, double px)` |
| `shape_entry` | function | `src/text_shape.c:1238` | `static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,             ...` |
| `shape_runs` | function | `src/text_shape.c:1275` | `static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,                ...` |
| `slice` | function | `src/text_shape.c:388` | `* woff2 slice (spec/webfont.md);` |
| `synth_base_free` | function | `src/text_shape.c:234` | `static void synth_base_free(void *p)` |
| `synth_bold_advance` | function | `src/text_shape.c:232` | `static double synth_bold_advance(double px)` |
| `tsh_cover_ctx` | struct | `src/text_shape.c:1197` | `` |
| `tsh_draw` | function | `src/text_shape.c:1402` | `tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,                     double x, doub...` |
| `tsh_entry` | struct | `src/text_shape.c:43` | `` |
| `tsh_face` | function | `src/text_shape.c:1409` | `cairo_font_face_t *tsh_face(const tsh_font *f)` |
| `tsh_face_generation` | function | `src/text_shape.c:502` | `unsigned tsh_face_generation(void)` |
| `tsh_family_is_generic` | function | `src/text_shape.c:669` | `int tsh_family_is_generic(const char *name)` |
| `tsh_fb` | struct | `src/text_shape.c:1016` | `` |
| `tsh_fb_cp` | struct | `src/text_shape.c:1033` | `` |
| `tsh_lfam` | struct | `src/text_shape.c:787` | `` |
| `tsh_llist` | struct | `src/text_shape.c:793` | `` |
| `tsh_local_handle` | function | `src/text_shape.c:822` | `int tsh_local_handle(const char *list)` |
| `tsh_measure` | function | `src/text_shape.c:1362` | `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)` |
| `tsh_measure_slot` | struct | `src/text_shape.c:1352` | `` |
| `tsh_pick_family` | function | `src/text_shape.c:702` | `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,         ...` |
| `tsh_pick_from_list` | function | `src/text_shape.c:681` | `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,                   ...` |
| `tsh_ready` | function | `src/text_shape.c:873` | `int tsh_ready(void)` |
| `tsh_segment` | function | `src/text_shape.c:976` | `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,                 tsh_...` |
| `tsh_shape` | function | `src/text_shape.c:878` | `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,                 ...` |
| `tsh_shutdown` | function | `src/text_shape.c:1415` | `void tsh_shutdown(void)` |
| `tsh_web` | struct | `src/text_shape.c:353` | `` |
| `tsh_webfont_clear` | function | `src/text_shape.c:570` | `void tsh_webfont_clear(void)` |
| `tsh_webfont_register` | function | `src/text_shape.c:506` | `int tsh_webfont_register(const char *name, const unsigned char *bytes, size_t nbytes, int bold, i...` |
| `tsh_webfont_register_weight` | function | `src/text_shape.c:510` | `int tsh_webfont_register_weight(const char *name, const unsigned char *bytes, size_t nbytes,     ...` |
| `tsh_webset` | struct | `src/text_shape.c:362` | `` |
| `tsh_webset_free` | function | `src/text_shape.c:588` | `void tsh_webset_free(tsh_webset *s)` |
| `tsh_webset_new` | function | `src/text_shape.c:576` | `tsh_webset *tsh_webset_new(void)` |
| `tsh_webset_use` | function | `src/text_shape.c:582` | `tsh_webset *tsh_webset_use(tsh_webset *s)` |
| `used` | type_alias | `src/text_shape.c:352` | `typedef struct tsh_web { int used;` |
| `utf8_next` | function | `src/text_shape.c:928` | `static unsigned utf8_next(const char *s, size_t n, size_t *len)` |
| `web_entry_free` | function | `src/text_shape.c:378` | `static void web_entry_free(tsh_web *w)` |
| `web_find` | function | `src/text_shape.c:639` | `static tsh_entry *web_find(unsigned h, int bold, int italic)` |
| `web_magic_ok` | function | `src/text_shape.c:389` | `static int web_magic_ok(const unsigned char *b, size_t n)` |
| `web_make_entry` | function | `src/text_shape.c:446` | `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, double weight,...` |
| `web_slot` | function | `src/text_shape.c:596` | `static tsh_entry *web_slot(unsigned h, int bold, int italic)` |
| `web_weighted` | function | `src/text_shape.c:610` | `static tsh_entry *web_weighted(unsigned face, int bold, int italic)` |

Next: [SYMBOLS_p30.md](SYMBOLS_p30.md)
