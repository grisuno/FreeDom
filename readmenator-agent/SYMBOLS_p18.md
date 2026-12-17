# Symbols (page 18 of 27)
Previous: [SYMBOLS_p17.md](SYMBOLS_p17.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `tab_set_frame_id` | function | `src/tab.c:1102` | `void tab_set_frame_id(tab *t, int id)` |
| `tab_set_frame_names` | function | `src/tab.c:1107` | `void tab_set_frame_names(tab *t, const char *names)` |
| `tab_set_has_opener` | function | `src/tab.c:1098` | `void tab_set_has_opener(tab *t, int on)` |
| `tab_set_identity` | function | `src/tab.c:1090` | `void tab_set_identity(tab *t, const char *serialized)` |
| `tab_set_lazy_ticks` | function | `src/tab.c:1064` | `void tab_set_lazy_ticks(tab *t, int on)` |
| `tab_set_live_frames` | function | `src/tab.c:991` | `void tab_set_live_frames(tab *t, int on)` |
| `tab_set_media_decoder` | function | `src/tab.c:1012` | `void tab_set_media_decoder(tab *t, tab_media_fn fn)` |
| `tab_set_mse` | function | `src/tab.c:1016` | `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *))` |
| `tab_set_net_allowed` | function | `src/tab.c:1059` | `void tab_set_net_allowed(tab *t, int allowed)` |
| `tab_set_op_net_budget_ms` | function | `src/tab.c:1055` | `void tab_set_op_net_budget_ms(tab *t, int ms)` |
| `tab_set_viewport` | function | `src/tab.c:1118` | `void tab_set_viewport(tab *t, int w, int h)` |
| `tab_set_viewport_w` | function | `src/tab.c:1113` | `void tab_set_viewport_w(tab *t, int px)` |
| `tab_set_webgl` | function | `src/tab.c:993` | `int tab_set_webgl(tab *t, int on, const char *exe)` |
| `tab_shutdown_spare` | function | `src/tab.c:959` | `void tab_shutdown_spare(void)` |
| `tab_subreq_permitted` | function | `src/tab.c:1139` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)` |
| `tab_take_final_url` | function | `src/tab.c:1172` | `char *tab_take_final_url(void)` |
| `tab_wflush` | function | `src/tab.c:18` | `int tab_wflush(void)` |
| `tab_worker_dispatch` | function | `src/tab.c:107` | `void tab_worker_dispatch(int argc, char **argv)` |
| `tab_write_full` | function | `src/tab.c:29` | `int tab_write_full(int fd, const void *buf, size_t n)` |
| `tab_write_reply` | function | `src/tab.c:1184` | `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,                  ...` |
| `tests` | function | `src/tab.c:239` | `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...` |
| `write_op` | function | `src/tab.c:790` | `int write_op(tab *t, uint8_t op)` |
| `FB_MAX_FILE_BYTES` | function | `src/tab_child.c:1055` | `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify  * the stream. ...` |
| `_GNU_SOURCE` | macro | `src/tab_child.c:6` | `#define _GNU_SOURCE` |
| `budget_remaining_ms` | function | `src/tab_child.c:1085` | `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)` |
| `buffer` | function | `src/tab_child.c:541` | `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...` |
| `child_computed_style` | function | `src/tab_child.c:141` | `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,                          ...` |
| `child_cq` | function | `src/tab_child.c:31` | `pv_cq_src *child_cq(child_state *cs)` |
| `child_cq_width` | function | `src/tab_child.c:17` | `static int child_cq_width(void *ctx, dom_node_id node)` |
| `child_fetch` | function | `src/tab_child.c:258` | `int child_fetch(void *vctx, const char *method, const char *url,                        const cha...` |
| `child_fetch_async` | function | `src/tab_child.c:327` | `static int child_fetch_async(void *vctx, const char *method, const char *url,                    ...` |
| `child_load` | function | `src/tab_child.c:472` | `int child_load(child_state *cs, const char *html, size_t len, int run_js,                       i...` |
| `child_media_frames` | function | `src/tab_child.c:279` | `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)` |
| `child_mse` | function | `src/tab_child.c:293` | `int child_mse(void *vctx, const mw_req *q, mw_rep *rep)` |
| `child_net_drain` | function | `src/tab_child.c:343` | `void child_net_drain(child_state *cs, int settle_ms)` |
| `child_read_reply` | function | `src/tab_child.c:230` | `static int child_read_reply(child_state *cs, net_reply *out)` |
| `child_reset_page` | function | `src/tab_child.c:62` | `void child_reset_page(child_state *cs)` |
| `child_sheets` | function | `src/tab_child.c:57` | `shc_cache *child_sheets(child_state *cs)` |
| `child_start_parser_async` | function | `src/tab_child.c:389` | `int child_start_parser_async(child_state *cs, const char *src)` |
| `child_write_subreq` | function | `src/tab_child.c:205` | `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url, ...` |
| `computed_signature` | function | `src/tab_child.c:98` | `static uint64_t computed_signature(dom_index *idx)` |
| `ctype_is_css` | function | `src/tab_child.c:1108` | `int ctype_is_css(const char *ctype)` |
| `ctype_is_javascript` | function | `src/tab_child.c:1099` | `int ctype_is_javascript(const char *ctype)` |
| `fd_read_io` | function | `src/tab_child.c:273` | `static int fd_read_io(void *c, void *buf, size_t n)` |
| `fd_write_io` | function | `src/tab_child.c:274` | `int fd_write_io(void *c, void *buf, size_t n)` |
| `log_external_skip` | function | `src/tab_child.c:1116` | `void log_external_skip(fb_buffer *log, const char *kind, const char *why,                        ...` |
| `net_reply_free` | function | `src/tab_child.c:202` | `static void net_reply_free(net_reply *r)` |
| `prof_lap` | function | `src/tab_child.c:434` | `void prof_lap(const char *what, double *t0)` |
| `prof_now_ms` | function | `src/tab_child.c:424` | `double prof_now_ms(void)` |
| `prof_on` | function | `src/tab_child.c:429` | `int prof_on(void)` |
| `run` | function | `src/tab_child.c:1129` | `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).  * Call after every ...` |
| `run_js` | function | `src/tab_child.c:445` | `* regardless of run_js (a no-JS load simply never records a request). */ /* Installs the page-ind...` |
| `sig_mix` | function | `src/tab_child.c:90` | `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)` |
| `write_field` | function | `src/tab_child.c:580` | `static int write_field(int fd, const char *s)` |
| `write_view` | function | `src/tab_child.c:586` | `int write_view(int wfd, const pv_view *v)` |
| `write_view_raw` | function | `src/tab_child.c:597` | `static int write_view_raw(int wfd, const pv_view *v)` |
| `_GNU_SOURCE` | macro | `src/tab_child_css.c:6` | `#define _GNU_SOURCE` |
| `child_ext_css_compose` | function | `src/tab_child_css.c:191` | `void child_ext_css_compose(child_state *cs)` |
| `child_links_free` | function | `src/tab_child_css.c:301` | `void child_links_free(child_state *cs)` |
| `child_links_install` | function | `src/tab_child_css.c:336` | `int child_links_install(child_state *cs)` |
| `child_links_sync` | function | `src/tab_child_css.c:342` | `void child_links_sync(child_state *cs)` |
| `css_text_emit` | function | `src/tab_child_css.c:31` | `static int css_text_emit(void *ctx, const char *s, size_t n)` |
| `css_text_put` | function | `src/tab_child_css.c:14` | `static int css_text_put(css_text *t, const char *s, size_t n)` |
| `css_text_wrap` | function | `src/tab_child_css.c:77` | `static int css_text_wrap(css_text *t, const ci_import *cond)` |
| `ext_css_first` | function | `src/tab_child_css.c:182` | `static void ext_css_first(child_state *cs)` |
| `inline_imports_fetch` | function | `src/tab_child_css.c:259` | `static void inline_imports_fetch(child_state *cs)` |
| `link_accept` | function | `src/tab_child_css.c:309` | `static int link_accept(child_state *cs, uint32_t id, const char *body, size_t len)` |
| `link_reply` | function | `src/tab_child_css.c:324` | `static int link_reply(void *vctx, uint32_t id, int status, const char *ctype,                    ...` |
| `links_compose` | function | `src/tab_child_css.c:197` | `static void links_compose(child_state *cs)` |
| `links_scan` | function | `src/tab_child_css.c:226` | `static int links_scan(child_state *cs)` |
| `sheet_expand` | function | `src/tab_child_css.c:106` | `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,        ...` |
| `sheet_text` | function | `src/tab_child_css.c:170` | `static int sheet_text(child_state *cs, const char *url, const char *body, size_t blen, css_text *...` |
| `window` | function | `src/tab_child_css.c:281` | `* the net window (cs->net_active). */ void child_fetch_stylesheets(child_state *cs)` |
| `EPIPE` | function | `src/tab_child_ev.c:536` | `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();` |
| `_GNU_SOURCE` | macro | `src/tab_child_ev.c:6` | `#define _GNU_SOURCE` |
| `child_attach_canvases` | function | `src/tab_child_ev.c:454` | `void child_attach_canvases(js_context *js, pv_view *v)` |
| `child_handle_click` | function | `src/tab_child_ev.c:219` | `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)` |
| `child_handle_decode_image` | function | `src/tab_child_ev.c:467` | `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)` |
| `child_handle_decode_image_data` | function | `src/tab_child_ev.c:494` | `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)` |
| `child_handle_eval` | function | `src/tab_child_ev.c:412` | `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)` |
| `child_handle_event` | function | `src/tab_child_ev.c:267` | `static void child_handle_event(int wfd, child_state *cs)` |
| `child_handle_geom` | function | `src/tab_child_ev.c:352` | `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)` |
| `child_handle_mouse` | function | `src/tab_child_ev.c:313` | `static void child_handle_mouse(int wfd, child_state *cs)` |
| `child_handle_mutation` | function | `src/tab_child_ev.c:82` | `static void child_handle_mutation(int wfd, child_state *cs, int is_tick,                         ...` |
| `child_handle_mutation_ex` | function | `src/tab_child_ev.c:99` | `static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,                      ...` |
| `child_handle_submit` | function | `src/tab_child_ev.c:379` | `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)` |
| `child_next_timer_ms` | function | `src/tab_child_ev.c:71` | `int32_t child_next_timer_ms(child_state *cs)` |
| `child_reply_after_event` | function | `src/tab_child_ev.c:92` | `static void child_reply_after_event(int wfd, child_state *cs, int default_action)` |
| `depth` | function | `src/tab_child_ev.c:568` | `* defense in depth (seccomp already excludes open/socket/exec);` |
| `gen_session_key` | function | `src/tab_child_ev.c:514` | `static uint64_t gen_session_key(void)` |
| `geom_parent` | function | `src/tab_child_ev.c:344` | `static dom_node_id geom_parent(void *ctx, dom_node_id n)` |
| `here` | function | `src/tab_child_ev.c:140` | `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...` |
| `navigation` | function | `src/tab_child_ev.c:225` | `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written  * befo...` |
| `tab_worker_run` | function | `src/tab_child_ev.c:534` | `void tab_worker_run(int rfd, int wfd)` |
| `tab_write_full` | function | `src/tab_child_ev.c:199` | `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 \|\| tab_write_full(wfd, text, xl) == 0) && write_view(wfd...` |
| `tzset` | function | `src/tab_child_ev.c:552` | `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);` |
| `write_opens` | function | `src/tab_child_ev.c:59` | `int write_opens(int wfd, child_state *cs)` |
| `write_storage` | function | `src/tab_child_ev.c:45` | `int write_storage(int wfd, child_state *cs)` |
| `write_ws` | function | `src/tab_child_ev.c:18` | `int write_ws(int wfd, child_state *cs)` |
| `WHERE` | function | `src/tab_child_js.c:607` | `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...` |
| `_GNU_SOURCE` | macro | `src/tab_child_js.c:6` | `#define _GNU_SOURCE` |
| `buffer` | function | `src/tab_child_js.c:485` | `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...` |
| `child_ext_decode` | function | `src/tab_child_js.c:215` | `wx_item *child_ext_decode(child_state *cs, size_t *n)` |
| `child_ext_run` | function | `src/tab_child_js.c:245` | `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at)` |
| `child_handle_load` | function | `src/tab_child_js.c:282` | `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,                   ...` |
| `child_prescript_view` | function | `src/tab_child_js.c:161` | `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,              ...` |
| `child_send_preview` | function | `src/tab_child_js.c:193` | `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)` |
| `content` | function | `src/tab_child_js.c:687` | `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...` |
| `does` | function | `src/tab_child_js.c:386` | `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js, net);` |
| `libraries` | function | `src/tab_child_js.c:416` | `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...` |
| `once` | function | `src/tab_child_js.c:751` | `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);` |
| `page` | function | `src/tab_child_js.c:695` | `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...` |
| `swap` | function | `src/tab_child_js.c:760` | `* display:none hiding an element via class swap (CSS, not      * DOM removal). */     if (ok && v...` |
| `tab_mod_fetch` | function | `src/tab_child_js.c:58` | `static char *tab_mod_fetch(void *host, const char *url, size_t *len)` |
| `tab_mod_resolve` | function | `src/tab_child_js.c:28` | `static int tab_mod_resolve(void *host, const char *base, const char *spec,                       ...` |
| `tab_url_resolve` | function | `src/tab_child_js.c:15` | `int tab_url_resolve(void *ctx, const char *base, const char *ref,                     char *out, ...` |
| `tab_write_full` | function | `src/tab_child_js.c:781` | `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 \|\| tab_write_full(wfd, text, xl) == 0) && write_view(wfd...` |
| `write_history` | function | `src/tab_child_js.c:80` | `int write_history(int wfd, child_state *cs)` |
| `write_scroll` | function | `src/tab_child_js.c:112` | `int write_scroll(int wfd, child_state *cs)` |
| `FREEDOM_TAB_INTERNAL_H` | macro | `src/tab_internal.h:7` | `#define FREEDOM_TAB_INTERNAL_H` |
| `PV_MAX_CONTAINERS_WIRE` | macro | `src/tab_internal.h:110` | `#define PV_MAX_CONTAINERS_WIRE` |
| `TAB_ASYNC_THREADS` | macro | `src/tab_internal.h:161` | `#define TAB_ASYNC_THREADS` |
| `TAB_CANCEL_POLL_MS` | macro | `src/tab_internal.h:374` | `#define TAB_CANCEL_POLL_MS` |
| `TAB_CQ_REDERIVE_MAX` | macro | `src/tab_internal.h:267` | `#define TAB_CQ_REDERIVE_MAX` |
| `TAB_FRAME_OPENER_BIT` | macro | `src/tab_internal.h:138` | `#define TAB_FRAME_OPENER_BIT` |
| `TAB_IOBUF_BYTES` | macro | `src/tab_internal.h:67` | `#define TAB_IOBUF_BYTES` |
| `TAB_MAX_ASYNC_PENDING` | macro | `src/tab_internal.h:159` | `#define TAB_MAX_ASYNC_PENDING` |
| `TAB_MAX_BATCH_BYTES` | macro | `src/tab_internal.h:162` | `#define TAB_MAX_BATCH_BYTES` |
| `TAB_MAX_EXTERN_CSS` | macro | `src/tab_internal.h:182` | `#define TAB_MAX_EXTERN_CSS` |
| `TAB_MAX_GEOM_WORDS` | macro | `src/tab_internal.h:144` | `#define TAB_MAX_GEOM_WORDS` |
| `TAB_MAX_HIST_BYTES` | macro | `src/tab_internal.h:136` | `#define TAB_MAX_HIST_BYTES` |
| `TAB_MAX_HIST_OPS` | macro | `src/tab_internal.h:135` | `#define TAB_MAX_HIST_OPS` |
| `TAB_MAX_JS_JOBS` | macro | `src/tab_internal.h:168` | `#define TAB_MAX_JS_JOBS` |
| `TAB_MAX_NET_ROUNDS` | macro | `src/tab_internal.h:160` | `#define TAB_MAX_NET_ROUNDS` |
| `TAB_MAX_OPEN_BYTES` | macro | `src/tab_internal.h:141` | `#define TAB_MAX_OPEN_BYTES` |
| `TAB_MAX_RUNS` | macro | `src/tab_internal.h:106` | `#define TAB_MAX_RUNS` |
| `TAB_MAX_STORAGE` | macro | `src/tab_internal.h:131` | `#define TAB_MAX_STORAGE` |
| `TAB_MAX_SUBREQ` | macro | `src/tab_internal.h:166` | `#define TAB_MAX_SUBREQ` |
| `TAB_MAX_SUBRESOURCE` | macro | `src/tab_internal.h:167` | `#define TAB_MAX_SUBRESOURCE` |
| `TAB_MAX_URL` | macro | `src/tab_internal.h:113` | `#define TAB_MAX_URL` |
| `TAB_MAX_WS_MSG` | macro | `src/tab_internal.h:127` | `#define TAB_MAX_WS_MSG` |
| `TAB_NET_FRAMES_BIT` | macro | `src/tab_internal.h:139` | `#define TAB_NET_FRAMES_BIT` |
| `TAB_NET_WEBGL_BIT` | macro | `src/tab_internal.h:140` | `#define TAB_NET_WEBGL_BIT` |
| `TAB_SCREEN_H` | macro | `src/tab_internal.h:94` | `#define TAB_SCREEN_H` |
| `TAB_SCREEN_W` | macro | `src/tab_internal.h:93` | `#define TAB_SCREEN_W` |
| `TAB_WIRE_A_N` | macro | `src/tab_internal.h:99` | `#define TAB_WIRE_A_N` |
| `TAB_WIRE_BOX_F_N` | macro | `src/tab_internal.h:101` | `#define TAB_WIRE_BOX_F_N` |
| `TAB_WIRE_B_N` | macro | `src/tab_internal.h:100` | `#define TAB_WIRE_B_N` |
| `TAB_WIRE_GRID_N` | macro | `src/tab_internal.h:102` | `#define TAB_WIRE_GRID_N` |
| `TAB_WIRE_HEAD_N` | macro | `src/tab_internal.h:98` | `#define TAB_WIRE_HEAD_N` |
| `budget_remaining_ms` | function | `src/tab_internal.h:409` | `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);` |
| `child_attach_canvases` | function | `src/tab_internal.h:445` | `void child_attach_canvases(js_context *js, pv_view *v);` |
| `child_computed` | function | `src/tab_internal.h:390` | `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);` |
| `child_computed_style` | function | `src/tab_internal.h:388` | `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited);` |
| `child_cq` | function | `src/tab_internal.h:384` | `pv_cq_src *child_cq(child_state *cs);` |
| `child_cq_geometry_changed` | function | `src/tab_internal.h:385` | `void child_cq_geometry_changed(child_state *cs);` |
| `child_ext_decode` | function | `src/tab_internal.h:426` | `wx_item *child_ext_decode(child_state *cs, size_t *n);` |
| `child_ext_run` | function | `src/tab_internal.h:429` | `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);` |
| `child_fetch` | function | `src/tab_internal.h:391` | `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...` |
| `child_fetch_stylesheets` | function | `src/tab_internal.h:415` | `void child_fetch_stylesheets(child_state *cs);` |
| `child_gl_exec` | function | `src/tab_internal.h:398` | `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);` |
| `child_handle_load` | function | `src/tab_internal.h:437` | `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...` |
| `child_links_free` | function | `src/tab_internal.h:418` | `void child_links_free(child_state *cs);` |
| `child_links_install` | function | `src/tab_internal.h:416` | `int child_links_install(child_state *cs);` |
| `child_links_sync` | function | `src/tab_internal.h:417` | `void child_links_sync(child_state *cs);` |
| `child_load` | function | `src/tab_internal.h:405` | `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);` |
| `child_media_frames` | function | `src/tab_internal.h:396` | `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);` |
| `child_mse` | function | `src/tab_internal.h:397` | `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);` |
| `child_net_drain` | function | `src/tab_internal.h:399` | `void child_net_drain(child_state *cs, int settle_ms);` |
| `child_next_timer_ms` | function | `src/tab_internal.h:444` | `int32_t child_next_timer_ms(child_state *cs);` |
| `child_prepare_js` | function | `src/tab_internal.h:404` | `void child_prepare_js(child_state *cs);` |
| `child_reset_page` | function | `src/tab_internal.h:387` | `void child_reset_page(child_state *cs);` |
| `child_scroll_margins` | function | `src/tab_internal.h:435` | `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);` |
| `child_sheets` | function | `src/tab_internal.h:386` | `shc_cache *child_sheets(child_state *cs);` |
| `child_start_parser_async` | function | `src/tab_internal.h:400` | `int child_start_parser_async(child_state *cs, const char *src);` |
| `child_state` | struct | `src/tab_internal.h:192` | `` |
| `css_text` | struct | `src/tab_internal.h:186` | `` |
| `ctype_is_css` | function | `src/tab_internal.h:411` | `int ctype_is_css(const char *ctype);` |
| `ctype_is_javascript` | function | `src/tab_internal.h:410` | `int ctype_is_javascript(const char *ctype);` |
| `data_script` | function | `src/tab_internal.h:433` | `char *data_script(const char *url, size_t *len);` |
| `fd` | type_alias | `src/tab_internal.h:68` | `typedef struct tab_iobuf { int fd;` |
| `fd_write_io` | function | `src/tab_internal.h:395` | `int fd_write_io(void *c, void *buf, size_t n);` |
| `fetched` | function | `src/tab_internal.h:421` | `* load whose author sheets are not fetched (with them, every links compose includes it). */ void...` |
| `fn` | type_alias | `src/tab_internal.h:371` | `typedef struct tab_net_fn { tab_fetch_fn fn;` |
| `ignore_sigpipe` | function | `src/tab_internal.h:447` | `void ignore_sigpipe(void);` |
| `inject_video_into_view` | function | `src/tab_internal.h:432` | `void inject_video_into_view(child_state *cs, pv_view **vp);` |
| `load` | function | `src/tab_internal.h:295` | `* subresource requests this load (set per page: host in allow.conf AND js.conf);` |
| `log_external_skip` | function | `src/tab_internal.h:430` | `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);` |
| `net_reply` | struct | `src/tab_internal.h:276` | `` |
| `prof_lap` | function | `src/tab_internal.h:403` | `void prof_lap(const char *what, double *t0);` |
| `prof_now_ms` | function | `src/tab_internal.h:401` | `double prof_now_ms(void);` |
| `prof_on` | function | `src/tab_internal.h:402` | `int prof_on(void);` |
| `read_console` | function | `src/tab_internal.h:451` | `int read_console(int fd, fb_buffer *out);` |
| `read_field` | function | `src/tab_internal.h:449` | `int read_field(int fd, char **out, size_t *out_len);` |
| `read_view` | function | `src/tab_internal.h:450` | `int read_view(int fd, pv_view **out);` |
| `status` | type_alias | `src/tab_internal.h:276` | `typedef struct net_reply { int32_t status;` |
| `tab` | struct | `src/tab_internal.h:288` | `` |
| `tab_batch_fill` | function | `src/tab_internal.h:470` | `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);` |
| `tab_fetch_one` | function | `src/tab_internal.h:462` | `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...` |
| `tab_fetch_with` | function | `src/tab_internal.h:459` | `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...` |
| `tab_iobuf` | struct | `src/tab_internal.h:68` | `` |
| `tab_net_fn` | struct | `src/tab_internal.h:371` | `` |
| `tab_net_fn_free` | function | `src/tab_internal.h:469` | `void tab_net_fn_free(void *p);` |
| `tab_op_budget_us` | function | `src/tab_internal.h:467` | `int64_t tab_op_budget_us(const tab *t);` |
| `tab_read_full` | function | `src/tab_internal.h:382` | `int tab_read_full(int fd, void *buf, size_t n);` |
| `tab_read_subreq_fields` | function | `src/tab_internal.h:465` | `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);` |
| `tab_refresh_alive` | function | `src/tab_internal.h:448` | `void tab_refresh_alive(tab *t);` |
| `tab_retire_batch` | function | `src/tab_internal.h:455` | `void tab_retire_batch(tab *t);` |
| `tab_serve_subreq` | function | `src/tab_internal.h:468` | `int tab_serve_subreq(tab *t, int net_granted, int css_granted);` |
| `tab_spawned` | struct | `src/tab_internal.h:362` | `` |
| `tab_subreq_permitted` | function | `src/tab_internal.h:456` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);` |
| `tab_url_resolve` | function | `src/tab_internal.h:414` | `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);` |
| `tab_wflush` | function | `src/tab_internal.h:380` | `int tab_wflush(void);` |
| `tab_worker_run` | function | `src/tab_internal.h:446` | `void tab_worker_run(int rfd, int wfd);` |
| `tab_write_full` | function | `src/tab_internal.h:381` | `int tab_write_full(int fd, const void *buf, size_t n);` |
| `tab_write_reply` | function | `src/tab_internal.h:457` | `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...` |
| `tl_rbuf` | variable | `src/tab_internal.h:378` | `extern _Thread_local tab_iobuf tl_rbuf;` |
| `tl_wbuf` | variable | `src/tab_internal.h:379` | `extern _Thread_local tab_iobuf tl_wbuf;` |
| `unchanged` | function | `src/tab_internal.h:243` | `* is unchanged (spec/sheet_cache.md);` |
| `write_console` | function | `src/tab_internal.h:408` | `int write_console(int wfd, const fb_buffer *log);` |
| `write_history` | function | `src/tab_internal.h:434` | `int write_history(int wfd, child_state *cs);` |
| `write_op` | function | `src/tab_internal.h:452` | `int write_op(tab *t, uint8_t op);` |
| `write_opens` | function | `src/tab_internal.h:443` | `int write_opens(int wfd, child_state *cs);` |
| `write_scroll` | function | `src/tab_internal.h:436` | `int write_scroll(int wfd, child_state *cs);` |
| `write_storage` | function | `src/tab_internal.h:442` | `int write_storage(int wfd, child_state *cs);` |
| `write_view` | function | `src/tab_internal.h:407` | `int write_view(int wfd, const pv_view *v);` |
| `write_ws` | function | `src/tab_internal.h:441` | `int write_ws(int wfd, child_state *cs);` |
| `_GNU_SOURCE` | macro | `src/tab_parent.c:6` | `#define _GNU_SOURCE` |
| `deliver_input` | function | `src/tab_parent.c:1333` | `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)` |
| `dispose_main` | function | `src/tab_parent.c:1189` | `static void *dispose_main(void *arg)` |
| `do_click_at` | function | `src/tab_parent.c:744` | `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...` |
| `do_submit` | function | `src/tab_parent.c:774` | `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)` |
| `do_ws_event` | function | `src/tab_parent.c:1472` | `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,  ...` |
| `fd_read_io` | function | `src/tab_parent.c:174` | `static int fd_read_io(void *c, void *buf, size_t n)` |
| `gate_js_nav` | function | `src/tab_parent.c:461` | `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,        ...` |
| `geometry_encode` | function | `src/tab_parent.c:1274` | `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)` |
| `hist_ops_free` | function | `src/tab_parent.c:223` | `static void hist_ops_free(tab_hist_op *ops, size_t n)` |
| `is_activation_event` | function | `src/tab_parent.c:288` | `static int is_activation_event(const char *type)` |
| `job_discard` | function | `src/tab_parent.c:1298` | `static void job_discard(tab *t)` |
| `job_main` | function | `src/tab_parent.c:1351` | `static void *job_main(void *arg)` |
| `job_start` | function | `src/tab_parent.c:1390` | `static tab_status job_start(tab *t)` |
| `open_urls_free` | function | `src/tab_parent.c:297` | `static void open_urls_free(char **u, size_t n)` |
| `read_opens` | function | `src/tab_parent.c:308` | `static tab_status read_opens(tab *t, const char *page_url, int gesture,                          ...` |
| `read_scroll` | function | `src/tab_parent.c:431` | `static tab_status read_scroll(tab *t, tab_page *out)` |
| `read_ws` | function | `src/tab_parent.c:363` | `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)` |
| `tab_alive` | function | `src/tab_parent.c:1156` | `int tab_alive(const tab *t)` |
| `tab_anchor_free` | function | `src/tab_parent.c:1510` | `void tab_anchor_free(tab_anchor *a)` |
| `tab_anchor_query` | function | `src/tab_parent.c:1516` | `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,                  ...` |
| `tab_anchor_query_ex` | function | `src/tab_parent.c:1521` | `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,               ...` |
| `tab_async_busy` | function | `src/tab_parent.c:1379` | `int tab_async_busy(const tab *t)` |
| `tab_async_done` | function | `src/tab_parent.c:1383` | `int tab_async_done(const tab *t)` |
| `tab_async_fd` | function | `src/tab_parent.c:1370` | `int tab_async_fd(tab *t)` |
| `tab_async_finish` | function | `src/tab_parent.c:1443` | `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)` |
| `tab_async_join` | function | `src/tab_parent.c:21` | `static void tab_async_join(tab *t);` |
| `tab_async_sync` | function | `src/tab_parent.c:1311` | `static void tab_async_sync(tab *t)` |
| `tab_await_result` | function | `src/tab_parent.c:908` | `static tab_status tab_await_result(tab *t)` |
| `tab_await_result_inner` | function | `src/tab_parent.c:916` | `static tab_status tab_await_result_inner(tab *t)` |
| `tab_batch` | function | `src/tab_parent.c:46` | `static sqb *tab_batch(tab *t)` |
| `tab_batch_discard` | function | `src/tab_parent.c:215` | `static void tab_batch_discard(tab *t)` |
| `tab_batch_run` | function | `src/tab_parent.c:36` | `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)` |
| `tab_batch_run_stable` | function | `src/tab_parent.c:28` | `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)` |
| `tab_child_pid` | function | `src/tab_parent.c:1162` | `pid_t tab_child_pid(const tab *t)` |
| `tab_click` | function | `src/tab_parent.c:740` | `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)` |
| `tab_click_at` | function | `src/tab_parent.c:759` | `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)` |
| `tab_close` | function | `src/tab_parent.c:1166` | `void tab_close(tab *t)` |
| `tab_decode_image` | function | `src/tab_parent.c:1135` | `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)` |
| `tab_decode_image_data_url` | function | `src/tab_parent.c:1142` | `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)` |
| `tab_decode_image_op` | function | `src/tab_parent.c:1088` | `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,         ...` |
| `tab_dispatch_event` | function | `src/tab_parent.c:850` | `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,                               const ch...` |
| `tab_dispatch_mouse` | function | `src/tab_parent.c:894` | `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,                               const ch...` |
| `tab_dispose` | function | `src/tab_parent.c:1191` | `void tab_dispose(tab *t)` |
| `tab_eval` | function | `src/tab_parent.c:1047` | `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)` |
| `tab_eval_result_free` | function | `src/tab_parent.c:1235` | `void tab_eval_result_free(tab_eval_result *r)` |
| `tab_geometry_async` | function | `src/tab_parent.c:1428` | `tab_status tab_geometry_async(tab *t, const jg_table *g)` |
| `tab_geometry_send` | function | `src/tab_parent.c:1256` | `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)` |
| `tab_image_free` | function | `src/tab_parent.c:1244` | `void tab_image_free(tab_image *img)` |
| `tab_input_async` | function | `src/tab_parent.c:1413` | `tab_status tab_input_async(tab *t, iq_item *in)` |
| `tab_load` | function | `src/tab_parent.c:483` | `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)` |
| `tab_load_ex` | function | `src/tab_parent.c:510` | `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)` |
| `tab_load_full` | function | `src/tab_parent.c:514` | `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,             ...` |
| `tab_page_free` | function | `src/tab_parent.c:1199` | `void tab_page_free(tab_page *p)` |
| `tab_popstate` | function | `src/tab_parent.c:1465` | `tab_status tab_popstate(tab *t, int index, tab_page *out)` |
| `tab_read_view` | function | `src/tab_parent.c:904` | `tab_status tab_read_view(tab *t, tab_page *out)` |
| `tab_read_view_ex` | function | `src/tab_parent.c:925` | `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)` |
| `tab_serve_gl` | function | `src/tab_parent.c:148` | `static int tab_serve_gl(tab *t, int net_granted)` |
| `tab_serve_media` | function | `src/tab_parent.c:126` | `static int tab_serve_media(tab *t, int net_granted)` |
| `tab_serve_mse` | function | `src/tab_parent.c:177` | `static int tab_serve_mse(tab *t, int net_granted)` |
| `tab_serve_netwait` | function | `src/tab_parent.c:95` | `static int tab_serve_netwait(tab *t)` |
| `tab_serve_tag` | function | `src/tab_parent.c:203` | `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)` |
| `tab_set_cancel` | function | `src/tab_parent.c:493` | `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)` |
| `tab_set_geometry` | function | `src/tab_parent.c:1284` | `tab_status tab_set_geometry(tab *t, const jg_table *g)` |
| `tab_set_preview` | function | `src/tab_parent.c:487` | `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)` |
| `tab_set_storage` | function | `src/tab_parent.c:1497` | `void tab_set_storage(tab *t, const char *blob, size_t len)` |
| `tab_submit` | function | `src/tab_parent.c:802` | `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)` |
| `tab_submit_async` | function | `src/tab_parent.c:69` | `static int tab_submit_async(tab *t, int net_granted, int css_granted)` |
| `tab_take_preview` | function | `src/tab_parent.c:188` | `static int tab_take_preview(tab *t)` |
| `tab_tick` | function | `src/tab_parent.c:764` | `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)` |
| `tab_tick_async` | function | `src/tab_parent.c:1403` | `tab_status tab_tick_async(tab *t, int elapsed_ms)` |
| `tab_write_full` | function | `src/tab_parent.c:1261` | `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);` |
| `tab_ws_event` | function | `src/tab_parent.c:1491` | `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,        ...` |
| `wait_reply` | function | `src/tab_parent.c:498` | `static int wait_reply(tab *t)` |
| `ws_ops_free` | function | `src/tab_parent.c:354` | `static void ws_ops_free(tab_ws_op *ops, size_t n)` |
| `tl_columns` | function | `src/table_layout.c:134` | `double tl_columns(const tl_cell *cells, size_t n, size_t ncols, double gap,                   dou...` |
| `tl_distribute` | function | `src/table_layout.c:98` | `static void tl_distribute(const double *minw, const double *maxw, const int *sized,              ...` |
| `tl_intrinsic` | function | `src/table_layout.c:78` | `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap,                   dou...` |
| `tl_measure` | function | `src/table_layout.c:23` | `static void tl_measure(const tl_cell *cells, size_t n, size_t ncols, double gap,                 ...` |
| `tl_spread` | function | `src/table_layout.c:14` | `static void tl_spread(double *w, const double *weight, size_t c0, size_t c1, double extra)` |
| `pair_parity` | function | `src/text_case.c:8` | `static int pair_parity(uint32_t cp)` |
| `tc_is_lower` | function | `src/text_case.c:54` | `int tc_is_lower(uint32_t cp)` |
| `tc_lower` | function | `src/text_case.c:37` | `uint32_t tc_lower(uint32_t cp)` |
| `tc_smallcaps_runs` | function | `src/text_case.c:117` | `size_t tc_smallcaps_runs(const char *s, size_t n, tc_run *out, size_t cap)` |
| `tc_transform` | function | `src/text_case.c:95` | `size_t tc_transform(const char *s, size_t n, int transform, int word_start,                     c...` |
| `tc_upper` | function | `src/text_case.c:18` | `uint32_t tc_upper(uint32_t cp)` |
| `utf8_decode` | function | `src/text_case.c:61` | `static size_t utf8_decode(const unsigned char *s, size_t n, uint32_t *cp)` |
| `utf8_len_of` | function | `src/text_case.c:91` | `static size_t utf8_len_of(uint32_t cp)` |
| `utf8_put` | function | `src/text_case.c:79` | `static void utf8_put(uint32_t cp, size_t len, unsigned char *out)` |
| `TSH_BLANK_GLYPH` | macro | `src/text_shape.c:779` | `#define TSH_BLANK_GLYPH` |
| `TSH_CACHE_SLOTS` | macro | `src/text_shape.c:37` | `#define TSH_CACHE_SLOTS` |
| `TSH_FB_BLOCKS` | macro | `src/text_shape.c:822` | `#define TSH_FB_BLOCKS` |
| `TSH_FB_CP_SLOTS` | macro | `src/text_shape.c:839` | `#define TSH_FB_CP_SLOTS` |
| `TSH_FB_SLOTS` | macro | `src/text_shape.c:821` | `#define TSH_FB_SLOTS` |
| `TSH_MAX_FONT_BYTES` | macro | `src/text_shape.c:33` | `#define TSH_MAX_FONT_BYTES` |
| `TSH_MAX_RUNS` | macro | `src/text_shape.c:1024` | `#define TSH_MAX_RUNS` |
| `TSH_MEASURE_SLOTS` | macro | `src/text_shape.c:1097` | `#define TSH_MEASURE_SLOTS` |
| `TSH_MEASURE_TEXT_MAX` | macro | `src/text_shape.c:1098` | `#define TSH_MEASURE_TEXT_MAX` |
| `TSH_SUBS_MAX` | macro | `src/text_shape.c:564` | `#define TSH_SUBS_MAX` |
| `TSH_VAR_AXES_MAX` | macro | `src/text_shape.c:312` | `#define TSH_VAR_AXES_MAX` |
| `TSH_WEB_SLOTS` | macro | `src/text_shape.c:272` | `#define TSH_WEB_SLOTS` |
| `TSH_WGHT_BOLD` | macro | `src/text_shape.c:311` | `#define TSH_WGHT_BOLD` |
| `TSH_WGHT_REGULAR` | macro | `src/text_shape.c:310` | `#define TSH_WGHT_REGULAR` |
| `_POSIX_C_SOURCE` | macro | `src/text_shape.c:12` | `#define _POSIX_C_SOURCE` |
| `ascii_ieq` | function | `src/text_shape.c:495` | `static int ascii_ieq(const char *a, const char *b)` |
| `backend_init` | function | `src/text_shape.c:119` | `static int backend_init(void)` |
| `blob` | function | `src/text_shape.c:371` | `* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare...` |
| `cairo_owning` | function | `src/text_shape.c:170` | `static cairo_font_face_t *cairo_owning(FT_Face ft, unsigned char *bytes)` |
| `characters` | function | `src/text_shape.c:190` | `* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e...` |
| `cover_cp` | function | `src/text_shape.c:977` | `static int cover_cp(unsigned cp, void *vctx)` |
| `entry_apply_size` | function | `src/text_shape.c:66` | `static void entry_apply_size(tsh_entry *e, double px)` |
| `entry_free` | function | `src/text_shape.c:484` | `static void entry_free(tsh_entry *e)` |
| `entry_opsz_for` | function | `src/text_shape.c:57` | `static int entry_opsz_for(const tsh_entry *e, double px)` |
| `face` | type_alias | `src/text_shape.c:154` | `typedef struct ft_owned { FT_Face face;` |
| `fb_clear` | function | `src/text_shape.c:848` | `static void fb_clear(void)` |
| `fb_entry` | function | `src/text_shape.c:890` | `static tsh_entry *fb_entry(unsigned cp, int bold)` |
| `fb_entry_uncached` | function | `src/text_shape.c:907` | `static tsh_entry *fb_entry_uncached(unsigned cp, int bold)` |
| `fb_match_covering` | function | `src/text_shape.c:868` | `static FcPattern *fb_match_covering(FcPattern *pat, FcCharSet *cs)` |
| `fc_installed` | function | `src/text_shape.c:550` | `static int fc_installed(const char *name, void *ctx)` |
| `fc_resolve` | function | `src/text_shape.c:593` | `static int fc_resolve(const char *name, char *out, size_t cap, void *ctx)` |
| `file` | type_alias | `src/text_shape.c:823` | `typedef struct tsh_fb { char file[512];` |
| `ft` | type_alias | `src/text_shape.c:107` | `typedef struct ft_lib { FT_Library ft;` |
| `ft_lib` | struct | `src/text_shape.c:107` | `` |
| `ft_owned` | struct | `src/text_shape.c:155` | `` |
| `ft_owned_free` | function | `src/text_shape.c:161` | `static void ft_owned_free(void *p)` |
| `generic_name` | function | `src/text_shape.c:93` | `static const char *generic_name(int family)` |
| `get_entry` | function | `src/text_shape.c:256` | `static tsh_entry *get_entry(int family, int bold, int italic)` |
| `get_entry_ex` | function | `src/text_shape.c:696` | `static tsh_entry *get_entry_ex(const tsh_font *f)` |
| `is_private_use` | function | `src/text_shape.c:782` | `static int is_private_use(unsigned cp)` |
| `lfam_index` | function | `src/text_shape.c:649` | `static int lfam_index(const char *fam)` |
| `lib_unref` | function | `src/text_shape.c:113` | `static void lib_unref(ft_lib *l)` |
| `load_entry` | function | `src/text_shape.c:252` | `static int load_entry(tsh_entry *e, int family, int bold, int italic)` |
| `load_entry_file` | function | `src/text_shape.c:223` | `static int load_entry_file(tsh_entry *e, const char *path, int index)` |
| `load_entry_named` | function | `src/text_shape.c:193` | `static int load_entry_named(tsh_entry *e, const char *fam, int bold, int italic)` |
| `loaded` | type_alias | `src/text_shape.c:38` | `typedef struct tsh_entry { int loaded;` |
| `local_clear` | function | `src/text_shape.c:638` | `static void local_clear(void)` |
| `local_entry` | function | `src/text_shape.c:676` | `static tsh_entry *local_entry(int handle, int bold, int italic)` |
| `name` | type_alias | `src/text_shape.c:621` | `typedef struct tsh_lfam { char name[TSH_FAMILY_MAX];` |
| `read_font_file` | function | `src/text_shape.c:139` | `static unsigned char *read_font_file(const char *path, long *out_n)` |
| `rides_previous` | function | `src/text_shape.c:787` | `static int rides_previous(unsigned cp)` |
| `shape_entry` | function | `src/text_shape.c:991` | `static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,             ...` |
| `shape_runs` | function | `src/text_shape.c:1028` | `static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,                ...` |
| `slice` | function | `src/text_shape.c:294` | `* woff2 slice (spec/webfont.md);` |
| `tsh_cover_ctx` | struct | `src/text_shape.c:968` | `` |
| `tsh_draw` | function | `src/text_shape.c:1144` | `tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,                     double x, doub...` |
| `tsh_entry` | struct | `src/text_shape.c:39` | `` |
| `tsh_face` | function | `src/text_shape.c:1151` | `cairo_font_face_t *tsh_face(const tsh_font *f)` |
| `tsh_face_generation` | function | `src/text_shape.c:407` | `unsigned tsh_face_generation(void)` |
| `tsh_family_is_generic` | function | `src/text_shape.c:504` | `int tsh_family_is_generic(const char *name)` |
| `tsh_fb` | struct | `src/text_shape.c:824` | `` |
| `tsh_fb_cp` | struct | `src/text_shape.c:840` | `` |
| `tsh_lfam` | struct | `src/text_shape.c:622` | `` |
| `tsh_llist` | struct | `src/text_shape.c:628` | `` |
| `tsh_local_handle` | function | `src/text_shape.c:657` | `int tsh_local_handle(const char *list)` |
| `tsh_measure` | function | `src/text_shape.c:1109` | `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)` |
| `tsh_measure_slot` | struct | `src/text_shape.c:1099` | `` |
| `tsh_pick_family` | function | `src/text_shape.c:537` | `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,         ...` |
| `tsh_pick_from_list` | function | `src/text_shape.c:516` | `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,                   ...` |
| `tsh_ready` | function | `src/text_shape.c:708` | `int tsh_ready(void)` |
| `tsh_segment` | function | `src/text_shape.c:795` | `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,                 tsh_...` |
| `tsh_shape` | function | `src/text_shape.c:713` | `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,                 ...` |
| `tsh_shutdown` | function | `src/text_shape.c:1157` | `void tsh_shutdown(void)` |
| `tsh_web` | struct | `src/text_shape.c:274` | `` |
| `tsh_webfont_clear` | function | `src/text_shape.c:466` | `void tsh_webfont_clear(void)` |
| `tsh_webfont_register` | function | `src/text_shape.c:409` | `int tsh_webfont_register(const char *name,                          const unsigned char *bytes, s...` |
| `used` | type_alias | `src/text_shape.c:273` | `typedef struct tsh_web { int used;` |
| `utf8_next` | function | `src/text_shape.c:763` | `static unsigned utf8_next(const char *s, size_t n, size_t *len)` |
| `web_entry_free` | function | `src/text_shape.c:284` | `static void web_entry_free(tsh_web *w)` |
| `web_find` | function | `src/text_shape.c:472` | `static tsh_entry *web_find(unsigned h, int bold, int italic)` |
| `web_magic_ok` | function | `src/text_shape.c:295` | `static int web_magic_ok(const unsigned char *b, size_t n)` |
| `web_make_entry` | function | `src/text_shape.c:352` | `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, int bold,     ...` |
| `tf_backspace` | function | `src/textfield.c:47` | `void tf_backspace(tf_field *f)` |
| `tf_clear` | function | `src/textfield.c:20` | `void tf_clear(tf_field *f)` |
| `tf_cursor` | function | `src/textfield.c:91` | `size_t tf_cursor(const tf_field *f)` |
| `tf_delete` | function | `src/textfield.c:55` | `void tf_delete(tf_field *f)` |
| `tf_end` | function | `src/textfield.c:78` | `void tf_end(tf_field *f)` |
| `tf_home` | function | `src/textfield.c:73` | `void tf_home(tf_field *f)` |
| `tf_insert` | function | `src/textfield.c:35` | `tf_status tf_insert(tf_field *f, char c)` |
| `tf_len` | function | `src/textfield.c:87` | `size_t tf_len(const tf_field *f)` |
| `tf_move` | function | `src/textfield.c:62` | `void tf_move(tf_field *f, long delta)` |
| `tf_set` | function | `src/textfield.c:24` | `tf_status tf_set(tf_field *f, const char *s)` |
| `tf_text` | function | `src/textfield.c:83` | `const char *tf_text(const tf_field *f)` |
| `whole` | function | `src/textfield.c:6` | `* the buffer is rejected whole (fail closed), never applied partially.  */  #include "textfield.h...` |
| `bounded_len` | function | `src/tls_impersonate.c:25` | `static size_t bounded_len(const char *s, size_t max)` |
| `get_bytes` | function | `src/tls_impersonate.c:89` | `static void get_bytes(ti_rd *r, size_t cap, uint8_t **out, size_t *out_len)` |
| `get_str` | function | `src/tls_impersonate.c:103` | `static char *get_str(ti_rd *r, size_t cap)` |
| `get_u32` | function | `src/tls_impersonate.c:70` | `static uint32_t get_u32(ti_rd *r)` |
| `get_u64` | function | `src/tls_impersonate.c:80` | `static uint64_t get_u64(ti_rd *r)` |
| `get_u8` | function | `src/tls_impersonate.c:65` | `static uint8_t get_u8(ti_rd *r)` |
| `put_blob` | function | `src/tls_impersonate.c:53` | `static void put_blob(ti_wr *w, const uint8_t *b, size_t n)` |
| `put_u32` | function | `src/tls_impersonate.c:40` | `static void put_u32(ti_wr *w, uint32_t v)` |
| `put_u64` | function | `src/tls_impersonate.c:48` | `static void put_u64(ti_wr *w, uint64_t v)` |
| `put_u8` | function | `src/tls_impersonate.c:35` | `static void put_u8(ti_wr *w, uint8_t v)` |
| `ti_decode_req` | function | `src/tls_impersonate.c:140` | `int ti_decode_req(const uint8_t *in, size_t len, ti_req *out)` |
| `ti_decode_resp` | function | `src/tls_impersonate.c:196` | `int ti_decode_resp(const uint8_t *in, size_t len, ti_resp *out)` |
| `ti_encode_req` | function | `src/tls_impersonate.c:122` | `size_t ti_encode_req(const ti_req *r, uint8_t *out, size_t out_cap)` |
| `ti_encode_resp` | function | `src/tls_impersonate.c:177` | `size_t ti_encode_resp(const ti_resp *r, uint8_t *out, size_t out_cap)` |
| `ti_rd` | struct | `src/tls_impersonate.c:63` | `` |
| `ti_req_free` | function | `src/tls_impersonate.c:166` | `void ti_req_free(ti_req *r)` |
| `ti_resp_free` | function | `src/tls_impersonate.c:230` | `void ti_resp_free(ti_resp *r)` |
| `ti_should_impersonate` | function | `src/tls_impersonate.c:18` | `int ti_should_impersonate(int host_in_allowlist, int host_js_enabled,                           i...` |
| `ti_wr` | struct | `src/tls_impersonate.c:33` | `` |
| `valid_profile` | function | `src/tls_impersonate.c:116` | `static int valid_profile(int p)` |
| `layout_push` | function | `src/ui_layout.c:13` | `static int layout_push(ui_layout *lay, size_t offset, size_t len)` |
| `ui_clamp_scroll` | function | `src/ui_layout.c:99` | `size_t ui_clamp_scroll(size_t desired, size_t total_lines, size_t viewport_lines)` |
| `ui_layout_free` | function | `src/ui_layout.c:91` | `void ui_layout_free(ui_layout *lay)` |
| `ui_wrap_text` | function | `src/ui_layout.c:27` | `ui_status ui_wrap_text(const char *text, size_t len, size_t max_cols, ui_layout *out)` |
| `_POSIX_C_SOURCE` | macro | `src/url.c:9` | `#define _POSIX_C_SOURCE` |
| `append_query_encoded` | function | `src/url.c:229` | `static int append_query_encoded(char *out, size_t outsz, const char *src)` |
| `assumed` | function | `src/url.c:254` | `* assumed (the caller already routed whitespace to search). */ static int looks_like_host(const c...` |
| `build_search` | function | `src/url.c:303` | `static url_status build_search(const char *query, char *out, size_t outsz)` |
| `cat_checked` | function | `src/url.c:40` | `static int cat_checked(char *out, size_t outsz, const char *src)` |
| `ci_prefix` | function | `src/url.c:20` | `static int ci_prefix(const char *haystack, const char *prefix)` |
| `copy_bounded` | function | `src/url.c:645` | `static url_status copy_bounded(char *out, size_t outsz, const char *a, size_t alen,              ...` |
| `copy_checked` | function | `src/url.c:32` | `static int copy_checked(char *out, size_t outsz, const char *src)` |
| `dir_len` | function | `src/url.c:159` | `static size_t dir_len(const char *base)` |
| `host_equals` | function | `src/url.c:378` | `static int host_equals(const url_parts *p, const char *want)` |
| `is_space` | function | `src/url.c:218` | `static int is_space(int c)` |
| `is_unreserved` | function | `src/url.c:222` | `static int is_unreserved(int c)` |
| `ncat_checked` | function | `src/url.c:49` | `static int ncat_checked(char *out, size_t outsz, const char *src, size_t n)` |
| `out_pop_segment` | function | `src/url.c:102` | `static void out_pop_segment(char *out, size_t *olen)` |
| `query_find_q` | function | `src/url.c:393` | `static const char *query_find_q(const char *search, size_t len, size_t *vlen)` |
| `url_authority_len` | function | `src/url.c:91` | `size_t url_authority_len(const char *url)` |
| `url_extract_userinfo` | function | `src/url.c:431` | `url_status url_extract_userinfo(const char *url, char *out, size_t outsz,                        ...` |
| `url_file_path` | function | `src/url.c:531` | `const char *url_file_path(const char *s)` |
| `url_has_scheme` | function | `src/url.c:59` | `int url_has_scheme(const char *s)` |
| `url_history_target` | function | `src/url.c:654` | `url_status url_history_target(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_is_file` | function | `src/url.c:525` | `int url_is_file(const char *s)` |
| `url_is_https` | function | `src/url.c:73` | `int url_is_https(const char *s)` |
| `url_omnibox` | function | `src/url.c:309` | `url_status url_omnibox(const char *input, url_omni_kind *kind, char *out, size_t outsz)` |
| `url_remove_dot_segments` | function | `src/url.c:109` | `url_status url_remove_dot_segments(const char *path, char *out, size_t outsz)` |
| `url_resolve_file` | function | `src/url.c:535` | `url_status url_resolve_file(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_resolve_https` | function | `src/url.c:170` | `url_status url_resolve_https(const char *base, const char *ref,                              char...` |
| `url_search_rewrite` | function | `src/url.c:411` | `url_status url_search_rewrite(const char *url, char *out, size_t outsz)` |
| `url_split` | function | `src/url.c:584` | `url_status url_split(const char *url, url_parts *out)` |
| `url_split_location` | function | `src/url.c:688` | `url_status url_split_location(const char *url, url_parts *out)` |
| `url_validate_https` | function | `src/url.c:80` | `url_status url_validate_https(const char *url)` |
| `LX` | macro | `src/url_whatwg.c:11` | `#define LX(s)` |
| `MARK_N` | macro | `src/url_whatwg.c:43` | `#define MARK_N` |
| `contains` | function | `src/url_whatwg.c:60` | `static int contains(const char *s, size_t n, const char *pat, size_t pn)` |
| `emit` | function | `src/url_whatwg.c:128` | `static int emit(sink *k, const mark *m, uw_span *out)` |
| `enc` | type_alias | `src/url_whatwg.c:44` | `typedef struct mark { char raw[4], enc[10];` |
| `fill` | function | `src/url_whatwg.c:164` | `static uw_status fill(const lxb_url_t *url, const mark *m, uw_url *out)` |
| `has_lone` | function | `src/url_whatwg.c:54` | `static int has_lone(const char *s, size_t n)` |
| `has_tuple_origin` | function | `src/url_whatwg.c:136` | `static int has_tuple_origin(const uw_span *proto)` |
| `is_hex` | function | `src/url_whatwg.c:46` | `static int is_hex(char c)` |
| `lone_percent` | function | `src/url_whatwg.c:50` | `static int lone_percent(const char *s, size_t n, size_t i)` |
| `mark` | struct | `src/url_whatwg.c:44` | `` |
| `mark_pick` | function | `src/url_whatwg.c:67` | `static int mark_pick(mark *m, const char *a, size_t an, const char *b, size_t bn)` |
| `marked` | function | `src/url_whatwg.c:86` | `static char *marked(const mark *m, const char *s, size_t n, size_t *out_n)` |
| `origin_of` | function | `src/url_whatwg.c:143` | `static int origin_of(uw_url *u, int nested)` |
| `parser_close` | function | `src/url_whatwg.c:206` | `static void parser_close(lxb_url_parser_t *p)` |
| `parser_open` | function | `src/url_whatwg.c:200` | `static lxb_url_parser_t *parser_open(void)` |
| `put` | function | `src/url_whatwg.c:16` | `static void put(sink *k, const char *d, size_t n)` |
| `sink` | struct | `src/url_whatwg.c:14` | `` |
| `sink_cb` | function | `src/url_whatwg.c:31` | `static lxb_status_t sink_cb(const lxb_char_t *data, size_t len, void *ctx)` |
| `unmark` | function | `src/url_whatwg.c:100` | `static void unmark(const mark *m, sink *k)` |
| `uw_free` | function | `src/url_whatwg.c:292` | `void uw_free(uw_url *u)` |
| `uw_parse` | function | `src/url_whatwg.c:212` | `uw_status uw_parse(const char *in, size_t in_len, const char *base, size_t base_len, uw_url *out)` |
| `uw_set` | function | `src/url_whatwg.c:241` | `uw_status uw_set(uw_url *u, uw_part part, const char *v, size_t n)` |
| `valid_utf8` | function | `src/url_whatwg.c:113` | `static int valid_utf8(const char *s, size_t n)` |
| `finite4` | function | `src/video_controls.c:7` | `static int finite4(double a, double b, double c, double d)` |
| `in_rect` | function | `src/video_controls.c:11` | `static int in_rect(const vcl_rect *r, double px, double py)` |
| `vcl_clamp_frac` | function | `src/video_controls.c:34` | `double vcl_clamp_frac(double f)` |
| `vcl_format_time` | function | `src/video_controls.c:99` | `size_t vcl_format_time(double seconds, char *buf, size_t cap)` |
| `vcl_hit` | function | `src/video_controls.c:39` | `vcl_hit_kind vcl_hit(const vcl_geom *g, const vcl_rect *video, double px, double py,             ...` |

Next: [SYMBOLS_p19.md](SYMBOLS_p19.md)
