# API (page 31 of 33)
Previous: [API_p30.md](API_p30.md)

## src/tab_internal.h
Depends on: `include/anchor.h`, `include/anti_fp.h`, `include/box_tree.h`, `include/cookie.h`, `include/csp_match.h`, `include/csp_request.h`, `include/css.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_gradient.h`, `include/css_import.h`, `include/data_url.h`, `include/dbg_core.h`, `include/dom.h`, `include/flex_layout.h`, `include/freebug.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/identity.h`, `include/image_decode.h`, `include/import_map.h`, `include/js_addons.h`, `include/js_canvas.h`, `include/js_clipboard.h`, `include/js_cookie.h`, `include/js_debug.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_ext.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_named.h`, `include/js_native.h`, `include/js_navigation.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/js_web.h`, `include/js_webaudio.h`, `include/link_nav.h`, `include/link_sheets.h`, `include/media_frames.h`, `include/motion.h`, `include/os_sandbox.h`, `include/page_view.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/sheet_cache.h`, `include/subreq_batch.h`, `include/svg_raster.h`, `include/tab.h`, `include/url.h`, `include/util.h`, `include/wamr_glue.h`, `include/web_storage.h`, `include/webext.h`, `include/webfont.h`
Imported by: `fuzz/fuzz_view_wire.c`, `src/tab.c`, `src/tab_child.c`, `src/tab_child_base.c`, `src/tab_child_box.c`, `src/tab_child_csp.c`, `src/tab_child_css.c`, `src/tab_child_ev.c`, `src/tab_child_js.c`, `src/tab_child_layout.c`, `src/tab_child_motion.c`, `src/tab_child_point.c`, `src/tab_parent.c`, `src/tab_view_in.c`, `src/tab_view_out.c`, `src/tab_wire.c`, `tests/test_view_wire.c`
- `unchanged` (function) `src/tab_internal.h:291` `* is unchanged (spec/sheet_cache.md);`
- `load` (function) `src/tab_internal.h:361` `* subresource requests this load (set per page: host in allow.conf AND js.conf);`
- `tab_wflush` (function) `src/tab_internal.h:463` `int tab_wflush(void);`
- `tab_write_full` (function) `src/tab_internal.h:464` `int tab_write_full(int fd, const void *buf, size_t n);`
- `tab_read_full` (function) `src/tab_internal.h:465` `int tab_read_full(int fd, void *buf, size_t n);`
- `child_cq` (function) `src/tab_internal.h:467` `pv_cq_src *child_cq(child_state *cs);`
- `child_cq_geometry_changed` (function) `src/tab_internal.h:468` `void child_cq_geometry_changed(child_state *cs);`
- `child_sheets` (function) `src/tab_internal.h:469` `shc_cache *child_sheets(child_state *cs);`
- `child_state_drawn` (function) `src/tab_internal.h:471` `void child_state_drawn(child_state *cs, double ms);` -- #define TAB_CANCEL_POLL_MS 100 /* --- functions and data one unit provides to another --- extern _Thread_local...
- `child_state_stale` (function) `src/tab_internal.h:473` `int child_state_stale(child_state *cs);` -- /* --- functions and data one unit provides to another --- extern _Thread_local tab_iobuf tl_rbuf; extern...
- `child_pointer_state` (function) `src/tab_internal.h:475` `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last);` -- extern _Thread_local tab_iobuf tl_rbuf; extern _Thread_local tab_iobuf tl_wbuf; int tab_wflush(void); int...
- `child_reset_page` (function) `src/tab_internal.h:476` `void child_reset_page(child_state *cs);`
- `child_computed_style` (function) `src/tab_internal.h:477` `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited, int *item);`
- `child_elements_at` (function) `src/tab_internal.h:479` `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap);`
- `child_computed` (function) `src/tab_internal.h:480` `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);` -- dom_node_id child_node_id(void *ctx, const void *native); pv_cq_src *child_cq(child_state *cs); void...
- `child_rect` (function) `src/tab_internal.h:481` `int child_rect(void *ctx, dom_node_id h, jg_rect *out, int client[2]);`
- `one` (function) `src/tab_internal.h:483` `* script about to measure gets one (jd_layout_fn). */ int child_install_geometry(child_state *cs, const int32_t...`
- `child_layout` (function) `src/tab_internal.h:485` `void child_layout(void *ctx);`
- `child_base` (function) `src/tab_internal.h:489` `const char *child_base(child_state *cs);` -- the document base URL (HTML 2.4.3), and what leaves the worker made absolute with it. * child_abs returns url itself...
- `child_base_forget` (function) `src/tab_internal.h:490` `void child_base_forget(child_state *cs);`
- `child_csp_metas` (function) `src/tab_internal.h:493` `int child_csp_metas(child_state *cs);` -- adds the document's <meta> policies to cs->csp (-1: no memory), gives the page's script its own share, * and judges...
- `child_csp_install` (function) `src/tab_internal.h:494` `int child_csp_install(child_state *cs);`
- `child_csp_styles` (function) `src/tab_internal.h:497` `int child_csp_styles(child_state *cs);` -- What the policies refuse of the document's own style: a <style> stops counting, now or when a script writes it; a *...
- `child_csp_style_attrs` (function) `src/tab_internal.h:498` `int child_csp_style_attrs(child_state *cs);`
- `child_csp_script_ok` (function) `src/tab_internal.h:499` `int child_csp_script_ok(child_state *cs, const hp_script *s);`
- `child_csp_request_ok` (function) `src/tab_internal.h:500` `int child_csp_request_ok(child_state *cs, const char *url, const rqm_ask *ask);`
- `child_abs` (function) `src/tab_internal.h:501` `const char *child_abs(child_state *cs, const char *url, char *out, size_t cap);`
- `child_write_view` (function) `src/tab_internal.h:502` `int child_write_view(int wfd, child_state *cs, pv_view *v);`
- `child_fetch` (function) `src/tab_internal.h:503` `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...`
- `child_cookie` (function) `src/tab_internal.h:507` `const char *child_cookie(void *vctx, const char *set);`
- `child_cookie_forget` (function) `src/tab_internal.h:508` `void child_cookie_forget(child_state *cs);`
- `fd_write_io` (function) `src/tab_internal.h:509` `int fd_write_io(void *c, void *buf, size_t n);`
- `child_text` (function) `src/tab_internal.h:510` `int child_text(void *vctx, const cvt_req *q, const char *family, const char *text, cvt_metrics *m, float **path);`
- `child_media_frames` (function) `src/tab_internal.h:511` `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);`
- `child_mse` (function) `src/tab_internal.h:512` `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);`
- `child_media_pcm` (function) `src/tab_internal.h:513` `int child_media_pcm(void *vctx, const uint8_t *bytes, size_t len, mpc_set *out);`
- `child_gl_exec` (function) `src/tab_internal.h:514` `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);`
- `child_net_drain` (function) `src/tab_internal.h:515` `void child_net_drain(child_state *cs, int settle_ms);`
- `child_start_parser_async` (function) `src/tab_internal.h:516` `int child_start_parser_async(child_state *cs, const char *src, const char *integrity);`
- `child_sri_ok` (function) `src/tab_internal.h:518` `int child_sri_ok(child_state *cs, const char *integrity, const char *body, size_t len, const char *url);` -- const char *body, size_t body_len, const char *req_headers, int *out_status, char **out_body, size_t *out_body_len...
- `prof_now_ms` (function) `src/tab_internal.h:519` `double prof_now_ms(void);`
- `child_now_us` (function) `src/tab_internal.h:520` `uint64_t child_now_us(void);`
- `child_motion` (function) `src/tab_internal.h:522` `void child_motion(child_state *cs, const pv_view *v);` -- void child_cookie_forget(child_state *cs); int fd_write_io(void *c, void *buf, size_t n); int child_text(void *vctx...
- `child_motion_free` (function) `src/tab_internal.h:523` `void child_motion_free(child_state *cs);`
- `prof_on` (function) `src/tab_internal.h:524` `int prof_on(void);`
- `prof_lap` (function) `src/tab_internal.h:525` `void prof_lap(const char *what, double *t0);`
- `child_prepare_js` (function) `src/tab_internal.h:526` `void child_prepare_js(child_state *cs);`
- `child_load` (function) `src/tab_internal.h:527` `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);`
- `write_view` (function) `src/tab_internal.h:529` `int write_view(int wfd, const pv_view *v);`
- `write_console` (function) `src/tab_internal.h:530` `int write_console(int wfd, const fb_buffer *log);`
- `budget_remaining_ms` (function) `src/tab_internal.h:531` `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);`
- `ctype_is_javascript` (function) `src/tab_internal.h:532` `int ctype_is_javascript(const char *ctype);`
- `ctype_is_css` (function) `src/tab_internal.h:533` `int ctype_is_css(const char *ctype);`
- `tab_url_resolve` (function) `src/tab_internal.h:536` `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);` -- Plain URL resolution of ref against base (https, or a local file confined to its document's * directory). ctx is...
- `child_fetch_stylesheets` (function) `src/tab_internal.h:537` `void child_fetch_stylesheets(child_state *cs);`
- `child_links_install` (function) `src/tab_internal.h:538` `int child_links_install(child_state *cs);`
- `child_links_sync` (function) `src/tab_internal.h:539` `void child_links_sync(child_state *cs);`
- `child_links_free` (function) `src/tab_internal.h:540` `void child_links_free(child_state *cs);`
- `fetched` (function) `src/tab_internal.h:543` `* load whose author sheets are not fetched (with them, every links compose includes it). */ void...`
- `child_js_flush` (function) `src/tab_internal.h:547` `void child_js_flush(child_state *cs);` -- Flushes custom elements and shadow scoping, then takes the page's adopted sheets: a change * recomposes the sheet...
- `child_user_css` (function) `src/tab_internal.h:550` `void child_user_css(child_state *cs, const char *code, size_t n, int remove);` -- An extension's user-origin CSS from the parent ("e\t0\t{"css":2,...}"): kept for this page and * composed.
- `child_ext_decode` (function) `src/tab_internal.h:554` `wx_item *child_ext_decode(child_state *cs, size_t *n);` -- Decodes this load's bundle and keeps its sheets in cs->ext_css.
- `child_debug_attach` (function) `src/tab_internal.h:555` `void child_debug_attach(child_state *cs);`
- `child_ext_run` (function) `src/tab_internal.h:558` `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);` -- Decodes this load's bundle and keeps its sheets in cs->ext_css.
- `child_ext_inject` (function) `src/tab_internal.h:560` `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len);` -- Decodes this load's bundle and keeps its sheets in cs->ext_css.
- `log_external_skip` (function) `src/tab_internal.h:561` `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);`
- `inject_video_into_view` (function) `src/tab_internal.h:563` `void inject_video_into_view(child_state *cs, pv_view **vp);`
- `data_script` (function) `src/tab_internal.h:564` `char *data_script(const char *url, size_t *len);`
- `write_history` (function) `src/tab_internal.h:565` `int write_history(int wfd, child_state *cs);`
- `child_scroll_margins` (function) `src/tab_internal.h:566` `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);`
- `write_scroll` (function) `src/tab_internal.h:567` `int write_scroll(int wfd, child_state *cs);`
- `child_handle_load` (function) `src/tab_internal.h:568` `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...`
- `write_ws` (function) `src/tab_internal.h:572` `int write_ws(int wfd, child_state *cs);`
- `write_storage` (function) `src/tab_internal.h:573` `int write_storage(int wfd, child_state *cs);`
- `write_opens` (function) `src/tab_internal.h:574` `int write_opens(int wfd, child_state *cs);`
- `child_next_timer_ms` (function) `src/tab_internal.h:575` `int32_t child_next_timer_ms(child_state *cs);`
- `child_attach_canvases` (function) `src/tab_internal.h:576` `void child_attach_canvases(js_context *js, pv_view *v);`
- `tab_worker_run` (function) `src/tab_internal.h:577` `void tab_worker_run(int rfd, int wfd);`
- `ignore_sigpipe` (function) `src/tab_internal.h:578` `void ignore_sigpipe(void);`
- `tab_refresh_alive` (function) `src/tab_internal.h:579` `void tab_refresh_alive(tab *t);`
- `read_field` (function) `src/tab_internal.h:580` `int read_field(int fd, char **out, size_t *out_len);`
- `read_field_max` (function) `src/tab_internal.h:581` `int read_field_max(int fd, char **out, size_t *out_len, size_t max);`
- `write_field` (function) `src/tab_internal.h:582` `int write_field(int fd, const char *s);`
- `read_view` (function) `src/tab_internal.h:583` `int read_view(int fd, pv_view **out);` -- int run_js, int net, int reader, int prefers_dark, int css, int viewport_w, const char *page_url, const tab_stored...
- `read_console` (function) `src/tab_internal.h:584` `int read_console(int fd, fb_buffer *out);`
- `write_op` (function) `src/tab_internal.h:585` `int write_op(tab *t, uint8_t op);`
- `tab_retire_batch` (function) `src/tab_internal.h:588` `void tab_retire_batch(tab *t);`
- `tab_subreq_permitted` (function) `src/tab_internal.h:589` `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);`
- `tab_write_reply` (function) `src/tab_internal.h:590` `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...`
- `tab_fetch_with` (function) `src/tab_internal.h:592` `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...`
- `tab_fetch_one` (function) `src/tab_internal.h:595` `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...`
- `tab_read_subreq_fields` (function) `src/tab_internal.h:598` `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);`
- `tab_op_budget_us` (function) `src/tab_internal.h:600` `int64_t tab_op_budget_us(const tab *t);`
- `tab_serve_subreq` (function) `src/tab_internal.h:601` `int tab_serve_subreq(tab *t, int net_granted, int css_granted);`
- `tab_net_fn_free` (function) `src/tab_internal.h:602` `void tab_net_fn_free(void *p);`
- `tab_batch_fill` (function) `src/tab_internal.h:603` `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);`

## src/tab_parent.c
Depends on: `include/dbg_core.h`, `include/file_grant.h`, `include/gl_wire.h`, `include/gpu_proc.h`, `src/tab_internal.h`
- `tab_async_join` (function) `src/tab_parent.c:24` `static void tab_async_join(tab *t);`
- `tab_batch_run_stable` (function) `src/tab_parent.c:31` `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)`
- `tab_batch_run` (function) `src/tab_parent.c:39` `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)`
- `tab_batch` (function) `src/tab_parent.c:49` `static sqb *tab_batch(tab *t)` -- The batch, created on first use: with a stable fetcher it owns a copy of the pair and its * requests may be...
- `tab_submit_async` (function) `src/tab_parent.c:72` `static int tab_submit_async(tab *t, int net_granted, int css_granted)` -- TAG_SUBREQ_ASYNC: reads and gates the frame like tab_serve_subreq, then starts the fetch on a batch thread and goes...
- `tab_serve_netwait` (function) `src/tab_parent.c:99` `static int tab_serve_netwait(tab *t)` -- TAG_NETWAIT [wait_ms:uint32]: waits up to wait_ms (everything, without a stable fetcher) and writes [k:uint32] plus...
- `tab_serve_media` (function) `src/tab_parent.c:130` `static int tab_serve_media(tab *t, int net_granted, int sound)` -- TAG_MEDIA, TAG_PCM: decodes the worker's media bytes only on a load the parent granted network to * and with a...
- `tab_serve_text` (function) `src/tab_parent.c:155` `static int tab_serve_text(tab *t, int net_granted)` -- TAG_TEXT: shapes one canvas string, only on a load the parent granted network to: a font's * measures are the page's...
- `tab_serve_layout` (function) `src/tab_parent.c:175` `static int tab_serve_layout(tab *t, int net_granted)` -- txt[q.text_len] = '\0'; cvt_metrics m; float *path = NULL; uint32_t ok = net_granted && t->text != NULL &&...
- `tab_serve_gl` (function) `src/tab_parent.c:194` `static int tab_serve_gl(tab *t, int net_granted)` -- TAG_GL: a WebGL command stream, run in this tab's GPU process only on a load the parent granted network to...
- `fd_read_io` (function) `src/tab_parent.c:220` `static int fd_read_io(void *c, void *buf, size_t n)`
- `tab_serve_mse` (function) `src/tab_parent.c:223` `static int tab_serve_mse(tab *t, int net_granted)` -- if (t->in_op) t->op_net_us += (int64_t)(f1.tv_sec - f0.tv_sec) * 1000000 + (f1.tv_nsec - f0.tv_nsec) / 1000; } }...
- `tab_serve_cookie` (function) `src/tab_parent.c:236` `static int tab_serve_cookie(tab *t, int net_granted)` -- TAG_COOKIE: document.cookie of the page THIS side loaded, never of a URL the worker names, on a * load the parent...
- `tab_serve_pause` (function) `src/tab_parent.c:253` `static int tab_serve_pause(tab *t)` -- if (tab_read_full(t->resp_fd, &has, 1) != 0 || tab_read_full(t->resp_fd, &n, sizeof n) != 0 || n > CK_MAX_LINE)...
- `tab_set_debugger` (function) `src/tab_parent.c:268` `void tab_set_debugger(tab *t, tab_pause_fn pause, tab_poke_fn poke, void *ctx)`
- `tab_debug_must_go` (function) `src/tab_parent.c:275` `int tab_debug_must_go(tab *t)`
- `debug_send` (function) `src/tab_parent.c:279` `static int debug_send(tab *t, int on, const char *text, size_t n)`
- `tab_set_breaks` (function) `src/tab_parent.c:285` `tab_status tab_set_breaks(tab *t, const char *text, size_t n)`
- `tab_resize` (function) `src/tab_parent.c:294` `tab_status tab_resize(tab *t, int w, int h)`
- `tab_take_preview` (function) `src/tab_parent.c:307` `static int tab_take_preview(tab *t)`
- `tab_serve_tag` (function) `src/tab_parent.c:340` `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)` -- Serves the frame kinds the worker may send while it runs: 1 = served, 0 = not a subrequest * tag, -1 = pipe/protocol...
- `tab_batch_discard` (function) `src/tab_parent.c:358` `static void tab_batch_discard(tab *t)` -- if (tag == TAG_POLICY)       return tab_take_policy(t) == 0 ?
- `hist_ops_free` (function) `src/tab_parent.c:366` `static void hist_ops_free(tab_hist_op *ops, size_t n)`
- `is_activation_event` (function) `src/tab_parent.c:431` `static int is_activation_event(const char *type)` -- HTML 6.4.2 activation-triggering input events: only these let a page open a * window.
- `open_urls_free` (function) `src/tab_parent.c:440` `static void open_urls_free(char **u, size_t n)`
- `read_opens` (function) `src/tab_parent.c:451` `static tab_status read_opens(tab *t, const char *page_url, int gesture,
                         ...` -- Reads the window.open block (see write_opens): "token\turl" lines.
- `ws_ops_free` (function) `src/tab_parent.c:499` `static void ws_ops_free(tab_ws_op *ops, size_t n)`
- `read_ws` (function) `src/tab_parent.c:508` `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)` -- Reads the WebSocket block (see write_ws), bounded by JT_WS_MAX_OPS ops and JT_WS_MAX_BYTES of payload for the page...
- `stored_free` (function) `src/tab_parent.c:553` `static void stored_free(tab_stored *s)`
- `read_scroll` (function) `src/tab_parent.c:582` `static tab_status read_scroll(tab *t, tab_page *out)` -- Reads the scroll block of a response (see write_scroll) into out->scroll / out->scroll_handles.
- `gate_js_nav` (function) `src/tab_parent.c:612` `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
       ...` -- Gates a raw JS navigation request against the page URL in the trusted parent (Zero Trust: a compromised worker...
- `tab_load` (function) `src/tab_parent.c:634` `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)`
- `tab_set_preview` (function) `src/tab_parent.c:638` `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)`
- `tab_set_cancel` (function) `src/tab_parent.c:644` `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)`
- `wait_reply` (function) `src/tab_parent.c:649` `static int wait_reply(tab *t)`
- `tab_load_ex` (function) `src/tab_parent.c:661` `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)`
- `write_seeds` (function) `src/tab_parent.c:667` `static int write_seeds(tab *t, int trusted)` -- The storage seeds of OP_LOAD, one per area; none unless the load is trusted (the worker also * re-checks net).
- `tab_load_full` (function) `src/tab_parent.c:677` `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
            ...`
- `tab_click` (function) `src/tab_parent.c:892` `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)`
- `do_click_at` (function) `src/tab_parent.c:896` `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...`
- `tab_click_at` (function) `src/tab_parent.c:911` `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)`
- `tab_tick` (function) `src/tab_parent.c:916` `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)`
- `do_submit` (function) `src/tab_parent.c:926` `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)` -- Dispatches a submit event on the form enclosing node_id.
- `tab_submit` (function) `src/tab_parent.c:954` `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)`
- `tab_dispatch_event` (function) `src/tab_parent.c:1002` `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const ch...`
- `tab_dispatch_mouse` (function) `src/tab_parent.c:1046` `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const ch...`
- `tab_read_view` (function) `src/tab_parent.c:1056` `tab_status tab_read_view(tab *t, tab_page *out)` -- Reads the TAG_RESULT + TAG_VIEW response into *out (titles + view + console). * Used by tab_mutation_request...
- `tab_await_result` (function) `src/tab_parent.c:1060` `static tab_status tab_await_result(tab *t)`
- `tab_await_result_inner` (function) `src/tab_parent.c:1069` `static tab_status tab_await_result_inner(tab *t)`
- `tab_read_view_ex` (function) `src/tab_parent.c:1078` `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)`
- `tab_eval` (function) `src/tab_parent.c:1200` `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)`
- `tab_decode_image_op` (function) `src/tab_parent.c:1242` `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,
        ...` -- Shared by tab_decode_image and tab_decode_image_data_url: sends `bytes` under opcode `op` and parses the...
- `tab_decode_image` (function) `src/tab_parent.c:1291` `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)`
- `tab_decode_image_data_url` (function) `src/tab_parent.c:1298` `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)`
- `tab_alive` (function) `src/tab_parent.c:1312` `int tab_alive(const tab *t)`
- `tab_child_pid` (function) `src/tab_parent.c:1318` `pid_t tab_child_pid(const tab *t)`
- `tab_grant_file` (function) `src/tab_parent.c:1322` `size_t tab_grant_file(tab *t, const char *path, char *out, size_t cap)`
- `tab_close` (function) `src/tab_parent.c:1328` `void tab_close(tab *t)`
- `dispose_main` (function) `src/tab_parent.c:1354` `static void *dispose_main(void *arg)`
- `tab_dispose` (function) `src/tab_parent.c:1356` `void tab_dispose(tab *t)`
- `tab_page_drop_opens` (function) `src/tab_parent.c:1364` `void tab_page_drop_opens(tab_page *p)`
- `tab_page_free` (function) `src/tab_parent.c:1371` `void tab_page_free(tab_page *p)`
- `tab_eval_result_free` (function) `src/tab_parent.c:1401` `void tab_eval_result_free(tab_eval_result *r)`
- `tab_image_free` (function) `src/tab_parent.c:1410` `void tab_image_free(tab_image *img)`
- `tab_geometry_send` (function) `src/tab_parent.c:1422` `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)` -- Writes one encoded geometry table and waits for its acknowledgement (serving any network the * observer callbacks it...
- `tab_write_full` (function) `src/tab_parent.c:1427` `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);`
- `geometry_encode` (function) `src/tab_parent.c:1440` `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)`
- `tab_set_geometry` (function) `src/tab_parent.c:1450` `tab_status tab_set_geometry(tab *t, const jg_table *g)`
- `job_discard` (function) `src/tab_parent.c:1464` `static void job_discard(tab *t)`
- `job_join` (function) `src/tab_parent.c:1476` `static void job_join(tab *t)` -- /* ---- background jobs (tab_tick_async / tab_geometry_async) ---- static void job_discard(tab *t) { t->lazy_ok = 0...
- `tab_async_sync` (function) `src/tab_parent.c:1485` `static void tab_async_sync(tab *t)` -- Waits for a running job and DISCARDS its result: any other worker call is about to change * the page, so the...
- `deliver_input` (function) `src/tab_parent.c:1507` `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)` -- One queued event, on the job's thread.
- `job_main` (function) `src/tab_parent.c:1525` `static void *job_main(void *arg)`
- `tab_async_fd` (function) `src/tab_parent.c:1544` `int tab_async_fd(tab *t)`
- `tab_async_busy` (function) `src/tab_parent.c:1553` `int tab_async_busy(const tab *t)`
- `tab_async_done` (function) `src/tab_parent.c:1557` `int tab_async_done(const tab *t)`
- `job_start` (function) `src/tab_parent.c:1564` `static tab_status job_start(tab *t)`
- `tab_tick_async` (function) `src/tab_parent.c:1577` `tab_status tab_tick_async(tab *t, int elapsed_ms)`
- `tab_input_async` (function) `src/tab_parent.c:1587` `tab_status tab_input_async(tab *t, iq_item *in)`
- `tab_geometry_async` (function) `src/tab_parent.c:1602` `tab_status tab_geometry_async(tab *t, const jg_table *g)`
- `tab_async_finish` (function) `src/tab_parent.c:1617` `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)`
- `tab_popstate` (function) `src/tab_parent.c:1639` `tab_status tab_popstate(tab *t, int index, tab_page *out)`
- `do_ws_event` (function) `src/tab_parent.c:1646` `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
 ...`
- `tab_ws_event` (function) `src/tab_parent.c:1667` `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
       ...`
- `tab_set_storage` (function) `src/tab_parent.c:1673` `void tab_set_storage(tab *t, wst_area area, const char *blob, size_t len)`
- `tab_anchor_free` (function) `src/tab_parent.c:1686` `void tab_anchor_free(tab_anchor *a)`
- `tab_anchor_query` (function) `src/tab_parent.c:1692` `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                 ...`
- `tab_anchor_query_ex` (function) `src/tab_parent.c:1697` `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
              ...`

## src/tab_view_in.c
Depends on: `include/view_check.h`, `src/tab_internal.h`
- `clip_pm_ok` (function) `src/tab_view_in.c:13` `static int clip_pm_ok(int32_t v)` -- A clip-edge percentage off the wire: per-mille, bounded like CSS_PCT_MAX (a hostile * worker cannot hand the painter...
- `rad_len_ok` (function) `src/tab_view_in.c:19` `static int rad_len_ok(int32_t v, int dflt)` -- A radial-gradient length off the wire (cg_radial encoding, css_gradient.h).
- `read_motion` (function) `src/tab_view_in.c:31` `static int read_motion(int fd, cmo_table *t)` -- The motion table (spec/motion.md 3): counts, then the three arrays as they are; nothing in them is a * pointer, and...
- `read_links` (function) `src/tab_view_in.c:48` `static int read_links(int fd, pv_links *l)` -- if (h[2] == 0) return h[0] == 0 && h[1] == 0 ?
- `read_view` (function) `src/tab_view_in.c:78` `int read_view(int fd, pv_view **out)`
- `read_view_raw` (function) `src/tab_view_in.c:91` `static int read_view_raw(int fd, pv_view **out)`
- `tests` (function) `src/tab_view_in.c:166` `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...`
- `layout` (function) `src/tab_view_in.c:302` `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....`
- `column` (function) `src/tab_view_in.c:313` `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...`

## src/tab_view_out.c
Depends on: `src/tab_internal.h`
- `write_links` (function) `src/tab_view_out.c:9` `static int write_links(int wfd, const pv_links *l)`
- `write_motion` (function) `src/tab_view_out.c:25` `static int write_motion(int wfd, const cmo_table *t)`
- `write_view` (function) `src/tab_view_out.c:36` `int write_view(int wfd, const pv_view *v)`
- `write_view_raw` (function) `src/tab_view_out.c:48` `static int write_view_raw(int wfd, const pv_view *v)`

## src/tab_wire.c
Depends on: `src/tab_internal.h`
- `tab_wflush` (function) `src/tab_wire.c:12` `int tab_wflush(void)`
- `tab_write_full` (function) `src/tab_wire.c:23` `int tab_write_full(int fd, const void *buf, size_t n)` -- The buffered pipe I/O of the tab protocol.
- `tab_read_full` (function) `src/tab_wire.c:35` `int tab_read_full(int fd, void *buf, size_t n)`
- `read_field` (function) `src/tab_wire.c:63` `int read_field(int fd, char **out, size_t *out_len)` -- Read one length-prefixed owned field from the child, capped against * amplification. *out is NUL-terminated.
- `read_field_max` (function) `src/tab_wire.c:65` `int read_field_max(int fd, char **out, size_t *out_len, size_t max)`
- `write_field` (function) `src/tab_wire.c:80` `int write_field(int fd, const char *s)` -- Writes one length-prefixed string field (the write mirror of read_field): a size_t * length then the bytes, with...

## src/table_layout.c
Depends on: `include/table_layout.h`
- `tl_spread` (function) `src/table_layout.c:18` `static void tl_spread(double *w, const double *weight, size_t c0, size_t c1, double extra)` -- Weights that sum to less than this px carry no proportion: a denormal one loses it to rounding, * and the columns...
- `tl_measure` (function) `src/table_layout.c:27` `static void tl_measure(const tl_cell *cells, size_t n, size_t ncols, double gap,
                ...` -- Weights that sum to less than this px carry no proportion: a denormal one loses it to rounding, * and the columns...
- `tl_intrinsic` (function) `src/table_layout.c:87` `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`
- `tl_distribute` (function) `src/table_layout.c:107` `static void tl_distribute(const double *minw, const double *maxw, const int *sized,
             ...` -- Shares `used` px among the columns with take[c] != 0 (CSS 2.1 17.5.2.2, css-tables-3 3.9): above the sum of their...
- `tl_columns` (function) `src/table_layout.c:143` `double tl_columns(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`
- `tl_columns_fixed` (function) `src/table_layout.c:219` `double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap,
               ...`
- `tl_row_head` (function) `src/table_layout.c:259` `static int tl_row_head(const double *y, size_t i)` -- size_t open = 0; for (size_t c = 0; c < ncols; ++c) { used += out[c]; open += !sized[c]; } double left = room...
- `tl_row_height` (function) `src/table_layout.c:275` `static double tl_row_height(const tl_fill *f, size_t i, int *fixed)` -- if (fabs(y[k] - y[i]) <= 0.5) return 0; return 1; } typedef struct { const double *y, *h; const unsigned char...
- `tl_fill_rows` (function) `src/table_layout.c:302` `double tl_fill_rows(const double *y, const double *h, const unsigned char *fixed, size_t n, doubl...`

## src/text_case.c
Depends on: `include/css.h`, `include/text_case.h`
- `pair_parity` (function) `src/text_case.c:8` `static int pair_parity(uint32_t cp)` -- Latin Extended-A and the Cyrillic historic block pair letters on adjacent code points, uppercase first.
- `tc_upper` (function) `src/text_case.c:18` `uint32_t tc_upper(uint32_t cp)`
- `tc_lower` (function) `src/text_case.c:37` `uint32_t tc_lower(uint32_t cp)`
- `tc_is_lower` (function) `src/text_case.c:54` `int tc_is_lower(uint32_t cp)`
- `utf8_decode` (function) `src/text_case.c:61` `static size_t utf8_decode(const unsigned char *s, size_t n, uint32_t *cp)` -- Decodes one UTF-8 code point of s[0,n) into *cp.
- `utf8_put` (function) `src/text_case.c:79` `static void utf8_put(uint32_t cp, size_t len, unsigned char *out)` -- if ((c >> 5) == 0x6) { if (n < 2 || (s[1] & 0xC0) != 0x80) return 0; cp = ((c & 0x1Fu) << 6) | (s[1] & 0x3Fu)...
- `utf8_len_of` (function) `src/text_case.c:91` `static size_t utf8_len_of(uint32_t cp)`
- `tc_transform` (function) `src/text_case.c:95` `size_t tc_transform(const char *s, size_t n, int transform, int word_start,
                    c...`
- `tc_smallcaps_runs` (function) `src/text_case.c:117` `size_t tc_smallcaps_runs(const char *s, size_t n, int all, tc_run *out, size_t cap)`

## src/text_codec.c
Depends on: `include/text_codec.h`
- `is_space` (function) `src/text_codec.c:29` `static int is_space(char c)`
- `tcd_label` (function) `src/text_codec.c:31` `tcd_encoding tcd_label(const char *s, size_t n)`
- `tcd_name` (function) `src/text_codec.c:44` `const char *tcd_name(tcd_encoding e)`
- `put_cp` (function) `src/text_codec.c:49` `static size_t put_cp(char *o, uint32_t c)`
- `utf8_at` (function) `src/text_codec.c:62` `static int utf8_at(const uint8_t *p, size_t n, size_t *len)` -- static size_t put_cp(char *o, uint32_t c) { if (c < 0x80) { o[0] = (char)c; return 1; } if (c < 0x800) { o[0] =...
- `unit_at` (function) `src/text_codec.c:77` `static uint32_t unit_at(const uint8_t *p, int be)`
- `utf16_at` (function) `src/text_codec.c:80` `static int utf16_at(const uint8_t *p, size_t n, int be, size_t *len, uint32_t *cp)` -- if (need == 9) return 0; if (c == 0xE0) lo = 0xA0; else if (c == 0xED) hi = 0x9F; else if (c == 0xF0) lo = 0x90...
- `restart` (function) `src/text_codec.c:95` `static void restart(tcd_state *st)`
- `tcd_decode` (function) `src/text_codec.c:97` `tcd_status tcd_decode(tcd_state *st, const uint8_t *in, size_t n, int stream, char **out, size_t ...`
- `tcd_scrub` (function) `src/text_codec.c:167` `void tcd_scrub(char *s, size_t n)`

## src/text_select.c
Depends on: `include/text_select.h`
- `txs_cmp` (function) `src/text_select.c:6` `int txs_cmp(txs_pos a, txs_pos b)`
- `txs_order` (function) `src/text_select.c:11` `int txs_order(const txs_sel *sel, txs_pos *s, txs_pos *e)`
- `outside` (function) `src/text_select.c:18` `static double outside(double v, double lo, double hi)`
- `txs_nearest` (function) `src/text_select.c:22` `size_t txs_nearest(const txs_piece *p, size_t n, double x, double y)`
- `char_start` (function) `src/text_select.c:39` `static size_t char_start(const txs_block *b, size_t off)` -- for (size_t i = 0; p != NULL && i < n; ++i) { double d = outside(x, p[i].cx0, p[i].cx1) + outside(y, p[i].y, p[i].y...
- `char_end` (function) `src/text_select.c:45` `static size_t char_end(const txs_block *b, size_t off)`
- `is_space` (function) `src/text_select.c:51` `static int is_space(char c)`
- `class_at` (function) `src/text_select.c:59` `static int class_at(const txs_block *b, size_t off)` -- What the character starting at off belongs to.
- `step_back` (function) `src/text_select.c:78` `static int step_back(const txs_block *b, txs_pos *p)` -- unsigned char d = left > 1 ?
- `settle_forward` (function) `src/text_select.c:88` `static int settle_forward(const txs_block *b, size_t n, txs_pos *p)`
- `txs_word` (function) `src/text_select.c:97` `int txs_word(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e)`
- `txs_para` (function) `src/text_select.c:113` `int txs_para(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e)`
- `txs_all` (function) `src/text_select.c:123` `int txs_all(const txs_block *b, size_t n, txs_pos *s, txs_pos *e)`
- `put` (function) `src/text_select.c:137` `static void put(sink *k, const char *s, size_t n)`
- `walk` (function) `src/text_select.c:143` `static void walk(const txs_block *b, size_t n, txs_pos s, txs_pos e, sink *k)`
- `txs_text` (function) `src/text_select.c:173` `size_t txs_text(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *out, size_t cap)`
- `reads` (function) `src/text_select.c:180` `static int reads(const txs_block *b, size_t n, txs_pos s, txs_pos e, const char *want, size_t wlen)` -- } for (; run < to && is_space(t->text[run]) && !t->pre; ++run) blank = 1; at = run; } } } size_t txs_text(const...
- `txs_rebase` (function) `src/text_select.c:187` `int txs_rebase(const txs_block *b, size_t n, const char *want, size_t wlen, long node,
          ...`

## src/text_shape.c
Depends on: `include/css.h`, `include/text_shape.h`, `include/webfont.h`, `src/emoji_pres.inc`
- `entry_opsz_for` (function) `src/text_shape.c:69` `static int entry_opsz_for(const tsh_entry *e, double px)` -- The optical size a face is set at for a font size of px (CSS Fonts 4 section 8.1, * font-optical-sizing:auto): the...
- `entry_apply_size` (function) `src/text_shape.c:78` `static void entry_apply_size(tsh_entry *e, double px)` -- Points the entry's HarfBuzz font at the instance for this size.
- `generic_name` (function) `src/text_shape.c:105` `static const char *generic_name(int family)`
- `lib_unref` (function) `src/text_shape.c:125` `static void lib_unref(ft_lib *l)`
- `backend_init` (function) `src/text_shape.c:131` `static int backend_init(void)`
- `read_font_file` (function) `src/text_shape.c:151` `static unsigned char *read_font_file(const char *path, long *out_n)`
- `ft_owned_free` (function) `src/text_shape.c:173` `static void ft_owned_free(void *p)`
- `cairo_owning` (function) `src/text_shape.c:182` `static cairo_font_face_t *cairo_owning(FT_Face ft, unsigned char *bytes)` -- FT_Face        face; unsigned char *bytes; ft_lib        *lib; } ft_owned; static void ft_owned_free(void *p) {...
- `instance_weight` (function) `src/text_shape.c:203` `static int instance_weight(FT_Face ft)` -- The wght of the named instance fontconfig chose in a variable system font, or 0: its OS/2 table * still states the...
- `entry_describe` (function) `src/text_shape.c:217` `static void entry_describe(tsh_entry *e)`
- `entry_synth` (function) `src/text_shape.c:227` `static int entry_synth(const tsh_entry *e, int bold, int italic)` -- FT_Done_MM_Var(ft->glyph->library, mm); return weight; } static void entry_describe(tsh_entry *e) { const TT_OS2...
- `synth_bold_advance` (function) `src/text_shape.c:233` `static double synth_bold_advance(double px)` -- int inst = instance_weight(e->ftface); int weight = e->has_wght ? e->wght : (inst > 0) ? inst : (os2 != NULL &&...
- `synth_base_free` (function) `src/text_shape.c:235` `static void synth_base_free(void *p)`
- `entry_face` (function) `src/text_shape.c:239` `static cairo_font_face_t *entry_face(tsh_entry *e, int faux)` -- The Cairo face that paints e, emboldened when faux.
- `set_run_font` (function) `src/text_shape.c:260` `static void set_run_font(cairo_t *cr, tsh_entry *e, int how, double px)`
- `characters` (function) `src/text_shape.c:269` `* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e...`
- `load_entry_named` (function) `src/text_shape.c:272` `static int load_entry_named(tsh_entry *e, const char *fam, int bold, int italic)`
- `load_entry_file` (function) `src/text_shape.c:302` `static int load_entry_file(tsh_entry *e, const char *path, int index)` -- Loads face `index` of the font file at `path` into e (FreeType + cairo + * HarfBuzz over one owned copy of the bytes).
- `load_entry` (function) `src/text_shape.c:332` `static int load_entry(tsh_entry *e, int family, int bold, int italic)`
- `get_entry` (function) `src/text_shape.c:336` `static tsh_entry *get_entry(int family, int bold, int italic)`
- `next_gen` (function) `src/text_shape.c:373` `static unsigned next_gen(void)`
- `web_entry_free` (function) `src/text_shape.c:379` `static void web_entry_free(tsh_web *w)`
- `slice` (function) `src/text_shape.c:389` `* woff2 slice (spec/webfont.md);`
- `web_magic_ok` (function) `src/text_shape.c:390` `static int web_magic_ok(const unsigned char *b, size_t n)` -- True for font programs FreeType parses without new decoders: wOFF/TrueType/ CFF-OpenType (and the mac aliases). wOF2...
- `web_make_entry` (function) `src/text_shape.c:447` `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, double weight,...`
- `blob` (function) `src/text_shape.c:466` `* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare...`
- `key_weight` (function) `src/text_shape.c:500` `static double key_weight(int bold)`
- `tsh_face_generation` (function) `src/text_shape.c:503` `unsigned tsh_face_generation(void)` -- e->nbytes = (long)nbytes; e->ftface = ft; e->cface = cf; e->blob = blob; e->hbface = hf; e->hbfont = hfont...
- `tsh_webfont_register` (function) `src/text_shape.c:507` `int tsh_webfont_register(const char *name, const unsigned char *bytes, size_t nbytes, int bold, i...`
- `tsh_webfont_register_weight` (function) `src/text_shape.c:511` `int tsh_webfont_register_weight(const char *name, const unsigned char *bytes, size_t nbytes,
    ...`
- `tsh_webfont_clear` (function) `src/text_shape.c:571` `void tsh_webfont_clear(void)`
- `tsh_webset_new` (function) `src/text_shape.c:577` `tsh_webset *tsh_webset_new(void)`
- `tsh_webset_use` (function) `src/text_shape.c:583` `tsh_webset *tsh_webset_use(tsh_webset *s)`
- `tsh_webset_free` (function) `src/text_shape.c:589` `void tsh_webset_free(tsh_webset *s)`
- `web_slot` (function) `src/text_shape.c:597` `static tsh_entry *web_slot(unsigned h, int bold, int italic)`
- `web_weighted` (function) `src/text_shape.c:611` `static tsh_entry *web_weighted(unsigned face, int bold, int italic)` -- The instance wf_weight_face names: made once from the family's variable face, or the family's own * 400/700 face...
- `web_find` (function) `src/text_shape.c:640` `static tsh_entry *web_find(unsigned h, int bold, int italic)` -- A family that lacks the style asked for answers with the nearest face it has (CSS Fonts 4 5.2): the * slope first...
- `entry_free` (function) `src/text_shape.c:649` `static void entry_free(tsh_entry *e)`
- `ascii_ieq` (function) `src/text_shape.c:661` `static int ascii_ieq(const char *a, const char *b)`
- `tsh_family_is_generic` (function) `src/text_shape.c:670` `int tsh_family_is_generic(const char *name)`
- `tsh_pick_from_list` (function) `src/text_shape.c:682` `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,
                  ...`
- `tsh_pick_family` (function) `src/text_shape.c:703` `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,
        ...`
- `fc_installed` (function) `src/text_shape.c:716` `static int fc_installed(const char *name, void *ctx)` -- const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong, size_t n, int...
- `fc_resolve` (function) `src/text_shape.c:759` `static int fc_resolve(const char *name, char *out, size_t cap, void *ctx)`
- `local_clear` (function) `src/text_shape.c:804` `static void local_clear(void)`
- `lfam_index` (function) `src/text_shape.c:815` `static int lfam_index(const char *fam)`
- `tsh_local_handle` (function) `src/text_shape.c:823` `int tsh_local_handle(const char *list)`
- `local_entry` (function) `src/text_shape.c:842` `static tsh_entry *local_entry(int handle, int bold, int italic)`
- `get_entry_ex` (function) `src/text_shape.c:862` `static tsh_entry *get_entry_ex(const tsh_font *f)` -- Entry for a full font selector: a registered @font-face wins over the local bucket stack; a set-but-unregistered...
- `tsh_ready` (function) `src/text_shape.c:874` `int tsh_ready(void)`
- `tsh_shape` (function) `src/text_shape.c:879` `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,
                ...`
- `utf8_next` (function) `src/text_shape.c:929` `static unsigned utf8_next(const char *s, size_t n, size_t *len)` -- Decodes one UTF-8 sequence at s[0..n): the code point (U+FFFD for a malformed * sequence) and its byte length (>= 1...
- `is_private_use` (function) `src/text_shape.c:948` `static int is_private_use(unsigned cp)` -- if (l > n) l = 1; if (l == 1) { *len = 1; return (c < 0x80) ? c : 0xFFFDu; } unsigned cp = c & (0x7fu >> l); for...
- `rides_previous` (function) `src/text_shape.c:953` `static int rides_previous(unsigned cp)` -- cp = (cp << 6) | (u[k] & 0x3fu); } len = l; return cp; } #define TSH_BLANK_GLYPH ((unsigned long)-1) /* Private Use...
- `emoji_by_default` (function) `src/text_shape.c:962` `static int emoji_by_default(unsigned cp)` -- static int is_private_use(unsigned cp) { return (cp >= 0xe000 && cp <= 0xf8ff) || cp >= 0xf0000; } /* A character...
- `tsh_segment` (function) `src/text_shape.c:977` `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,
                tsh_...`
- `fb_clear` (function) `src/text_shape.c:1042` `static void fb_clear(void)`
- `fb_match_covering` (function) `src/text_shape.c:1062` `static FcPattern *fb_match_covering(FcPattern *pat, unsigned cp)` -- FcFontMatch(pat) among the installed fonts that have cp.
- `fb_entry` (function) `src/text_shape.c:1086` `static tsh_entry *fb_entry(unsigned cp, int bold)`
- `cjk_family` (function) `src/text_shape.c:1105` `static const char *cjk_family(unsigned cp)` -- The family that covers the East Asian scripts in every weight, asked for first; fontconfig's * substitution answers...
- `fb_load` (function) `src/text_shape.c:1115` `static size_t fb_load(FcPattern *match, int bold)` -- The family that covers the East Asian scripts in every weight, asked for first; fontconfig's * substitution answers...
- `fb_entry_uncached` (function) `src/text_shape.c:1137` `static tsh_entry *fb_entry_uncached(unsigned cp, int bold)`
- `emoji_entry` (function) `src/text_shape.c:1177` `static tsh_entry *emoji_entry(void)` -- FcPatternDestroy(pat); FcCharSetDestroy(cs); FcCharSet *mcs = NULL; size_t at = 0; if (match != NULL &&...
- `entry_has` (function) `src/text_shape.c:1205` `static int entry_has(tsh_entry *e, unsigned cp)`
- `cover_cp` (function) `src/text_shape.c:1218` `static int cover_cp(unsigned cp, void *vctx)` -- cover callback: 0 when the requested face has the glyph (or nothing else * does), else the id of the fallback face...
- `shape_entry` (function) `src/text_shape.c:1239` `static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,
            ...` -- } if (e == NULL) { if (cp == ' ' || entry_has(c->primary, cp)) return 0; if (is_private_use(cp)) return 0; e =...
- `shape_runs` (function) `src/text_shape.c:1276` `static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,
               ...` -- Measures (cr == NULL) or draws [text,len) run by run, each with the face that * has its glyphs.
- `tsh_measure` (function) `src/text_shape.c:1363` `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)`
- `tsh_draw` (function) `src/text_shape.c:1403` `tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,
                    double x, doub...`
- `tsh_face` (function) `src/text_shape.c:1410` `cairo_font_face_t *tsh_face(const tsh_font *f)`
- `tsh_forget_text` (function) `src/text_shape.c:1416` `void tsh_forget_text(void)`
- `tsh_shutdown` (function) `src/text_shape.c:1418` `void tsh_shutdown(void)`

## src/textfield.c
Depends on: `include/textfield.h`, `include/utf8_step.h`
- `wipe` (function) `src/textfield.c:23` `static void wipe(char *p, size_t n)` -- typedef struct snap { char *s; size_t len, cursor, anchor; } snap; /* A stack of the states to go back to, oldest...
- `stack_drop_oldest` (function) `src/textfield.c:27` `static void stack_drop_oldest(stack *k)`
- `stack_clear` (function) `src/textfield.c:34` `static void stack_clear(stack *k)`
- `stack_push` (function) `src/textfield.c:36` `static void stack_push(stack *k, const tf_field *f)`
- `history_free` (function) `src/textfield.c:45` `static void history_free(struct tf_history *h)`
- `remember` (function) `src/textfield.c:53` `static void remember(tf_field *f, edit_kind kind)` -- memcpy(s.s, tf_text(f), f->len + 1); while (k->n > 0 && (k->n == TF_UNDO_MAX || k->bytes + s.len > TF_MAX))...
- `changed` (function) `src/textfield.c:63` `static void changed(tf_field *f)`
- `tf_init` (function) `src/textfield.c:68` `void tf_init(tf_field *f)`
- `tf_free` (function) `src/textfield.c:70` `void tf_free(tf_field *f)`
- `tf_take` (function) `src/textfield.c:78` `void tf_take(tf_field *dst, tf_field *src)`
- `reserve` (function) `src/textfield.c:89` `static int reserve(tf_field *f, size_t len)`
- `tf_set` (function) `src/textfield.c:102` `tf_status tf_set(tf_field *f, const char *s)`
- `tf_clear` (function) `src/textfield.c:116` `void tf_clear(tf_field *f)`
- `tf_selection` (function) `src/textfield.c:118` `int tf_selection(const tf_field *f, size_t *a, size_t *b)`
- `splice` (function) `src/textfield.c:126` `static tf_status splice(tf_field *f, size_t from, size_t to, const char *s, size_t n, edit_kind k...` -- changed(f); return TF_OK; } void tf_clear(tf_field *f) { (void)tf_set(f, ""); } int tf_selection(const tf_field *f...
- `tf_insert` (function) `src/textfield.c:141` `tf_status tf_insert(tf_field *f, char c)`
- `tf_insert_text` (function) `src/textfield.c:148` `tf_status tf_insert_text(tf_field *f, const char *s, size_t n)`
- `erase` (function) `src/textfield.c:172` `static void erase(tf_field *f, int dir)`
- `tf_backspace` (function) `src/textfield.c:181` `void tf_backspace(tf_field *f)`
- `tf_delete` (function) `src/textfield.c:182` `void tf_delete(tf_field *f)`
- `place` (function) `src/textfield.c:184` `static void place(tf_field *f, size_t pos, int extend)`
- `tf_step` (function) `src/textfield.c:189` `void tf_step(tf_field *f, long delta, int extend)`
- `tf_move` (function) `src/textfield.c:201` `void tf_move(tf_field *f, long delta)`
- `class_of` (function) `src/textfield.c:205` `static char_class class_of(char ch)`
- `tf_word` (function) `src/textfield.c:212` `void tf_word(tf_field *f, int dir, int extend)`
- `tf_edge` (function) `src/textfield.c:226` `void tf_edge(tf_field *f, int dir, int extend)`
- `tf_to` (function) `src/textfield.c:235` `void tf_to(tf_field *f, size_t pos, int extend)`
- `tf_home` (function) `src/textfield.c:242` `void tf_home(tf_field *f)`
- `tf_end` (function) `src/textfield.c:243` `void tf_end(tf_field *f)`
- `tf_select_all` (function) `src/textfield.c:245` `void tf_select_all(tf_field *f)`
- `tf_pick_word` (function) `src/textfield.c:251` `void tf_pick_word(tf_field *f, size_t pos)`
- `travel` (function) `src/textfield.c:264` `static int travel(tf_field *f, stack *from, stack *to)` -- void tf_pick_word(tf_field *f, size_t pos) { if (f == NULL || f->len == 0) return; const char *s = f->buf; if (pos...
- `tf_undo` (function) `src/textfield.c:281` `int tf_undo(tf_field *f)`
- `tf_redo` (function) `src/textfield.c:282` `int tf_redo(tf_field *f)`
- `tf_text` (function) `src/textfield.c:284` `const char *tf_text(const tf_field *f)`
- `tf_len` (function) `src/textfield.c:285` `size_t tf_len(const tf_field *f)`
- `tf_cursor` (function) `src/textfield.c:286` `size_t tf_cursor(const tf_field *f)`

## src/tls_impersonate.c
Depends on: `include/tls_impersonate.h`
- `ti_should_impersonate` (function) `src/tls_impersonate.c:18` `int ti_should_impersonate(int host_in_allowlist, int host_js_enabled,
                          i...`
- `bounded_len` (function) `src/tls_impersonate.c:25` `static size_t bounded_len(const char *s, size_t max)`
- `put_u8` (function) `src/tls_impersonate.c:35` `static void put_u8(ti_wr *w, uint8_t v)`
- `put_u32` (function) `src/tls_impersonate.c:40` `static void put_u32(ti_wr *w, uint32_t v)`
- `put_u64` (function) `src/tls_impersonate.c:48` `static void put_u64(ti_wr *w, uint64_t v)`
- `put_blob` (function) `src/tls_impersonate.c:53` `static void put_blob(ti_wr *w, const uint8_t *b, size_t n)`
- `get_u8` (function) `src/tls_impersonate.c:65` `static uint8_t get_u8(ti_rd *r)`
- `get_u32` (function) `src/tls_impersonate.c:70` `static uint32_t get_u32(ti_rd *r)`
- `get_u64` (function) `src/tls_impersonate.c:80` `static uint64_t get_u64(ti_rd *r)`
- `get_bytes` (function) `src/tls_impersonate.c:89` `static void get_bytes(ti_rd *r, size_t cap, uint8_t **out, size_t *out_len)` -- | ((uint32_t)r->p[r->off + 3] << 24); r->off += 4; return v; } static uint64_t get_u64(ti_rd *r) { if (r->err ||...
- `get_str` (function) `src/tls_impersonate.c:103` `static char *get_str(ti_rd *r, size_t cap)` -- static void get_bytes(ti_rd *r, size_t cap, uint8_t **out, size_t *out_len) { out = NULL; *out_len = 0; uint32_t n =...
- `valid_profile` (function) `src/tls_impersonate.c:116` `static int valid_profile(int p)`
- `ti_encode_req` (function) `src/tls_impersonate.c:122` `size_t ti_encode_req(const ti_req *r, uint8_t *out, size_t out_cap)`
- `ti_decode_req` (function) `src/tls_impersonate.c:140` `int ti_decode_req(const uint8_t *in, size_t len, ti_req *out)`
- `ti_req_free` (function) `src/tls_impersonate.c:166` `void ti_req_free(ti_req *r)`
- `ti_encode_resp` (function) `src/tls_impersonate.c:177` `size_t ti_encode_resp(const ti_resp *r, uint8_t *out, size_t out_cap)`
- `ti_decode_resp` (function) `src/tls_impersonate.c:196` `int ti_decode_resp(const uint8_t *in, size_t len, ti_resp *out)`
- `ti_resp_free` (function) `src/tls_impersonate.c:230` `void ti_resp_free(ti_resp *r)`

## src/ui_layout.c
Depends on: `include/ui.h`
- `layout_push` (function) `src/ui_layout.c:13` `static int layout_push(ui_layout *lay, size_t offset, size_t len)`
- `ui_wrap_text` (function) `src/ui_layout.c:27` `ui_status ui_wrap_text(const char *text, size_t len, size_t max_cols, ui_layout *out)`
- `ui_layout_free` (function) `src/ui_layout.c:91` `void ui_layout_free(ui_layout *lay)`
- `ui_clamp_scroll` (function) `src/ui_layout.c:99` `size_t ui_clamp_scroll(size_t desired, size_t total_lines, size_t viewport_lines)`

## src/url.c
Depends on: `include/url.h`
- `ci_prefix` (function) `src/url.c:20` `static int ci_prefix(const char *haystack, const char *prefix)` -- produced; every assembly is bounded and reports overflow rather than truncate.  #define _POSIX_C_SOURCE 200809L...
- `copy_checked` (function) `src/url.c:32` `static int copy_checked(char *out, size_t outsz, const char *src)` -- /* Case-insensitive: does haystack start with prefix? static int ci_prefix(const char *haystack, const char *prefix)...
- `cat_checked` (function) `src/url.c:40` `static int cat_checked(char *out, size_t outsz, const char *src)` -- +haystack; ++prefix; } return 1; } /* Bounded copy: out gets src (NUL-terminated).
- `ncat_checked` (function) `src/url.c:49` `static int ncat_checked(char *out, size_t outsz, const char *src, size_t n)` -- memcpy(out, src, n + 1); return 0; } /* Bounded append: out += src.
- `url_has_scheme` (function) `src/url.c:59` `int url_has_scheme(const char *s)`
- `url_is_https` (function) `src/url.c:73` `int url_is_https(const char *s)`
- `url_validate_https` (function) `src/url.c:80` `url_status url_validate_https(const char *url)`
- `url_authority_len` (function) `src/url.c:91` `size_t url_authority_len(const char *url)`
- `out_pop_segment` (function) `src/url.c:102` `static void out_pop_segment(char *out, size_t *olen)` -- RFC 3986 3.2: the authority ends at the first '/', '?' or '#'.
- `url_remove_dot_segments` (function) `src/url.c:109` `url_status url_remove_dot_segments(const char *path, char *out, size_t outsz)`
- `dir_len` (function) `src/url.c:159` `static size_t dir_len(const char *base)` -- Length of base up to and including the last path '/', ignoring query/fragment. * If the path carries no slash...
- `url_resolve_https` (function) `src/url.c:170` `url_status url_resolve_https(const char *base, const char *ref,
                             char...`
- `is_space` (function) `src/url.c:218` `static int is_space(int c)`
- `is_unreserved` (function) `src/url.c:222` `static int is_unreserved(int c)`
- `append_query_encoded` (function) `src/url.c:229` `static int append_query_encoded(char *out, size_t outsz, const char *src)` -- Percent-encodes src into a query value appended to out (space -> '+', every * non-unreserved byte -> %XX).
- `assumed` (function) `src/url.c:254` `* assumed (the caller already routed whitespace to search). */
static int looks_like_host(const c...`
- `se_of` (function) `src/url.c:312` `static const se_row *se_of(url_search_engine e)`
- `url_search_endpoint` (function) `src/url.c:316` `const char *url_search_endpoint(url_search_engine e)`
- `url_search_engine_name` (function) `src/url.c:317` `const char *url_search_engine_name(url_search_engine e)`
- `url_search_engine_host` (function) `src/url.c:318` `const char *url_search_engine_host(url_search_engine e)`
- `build_search` (function) `src/url.c:320` `static url_status build_search(url_search_engine e, const char *query, char *out, size_t outsz)`
- `url_omnibox` (function) `src/url.c:326` `url_status url_omnibox(const char *input, url_omni_kind *kind, char *out, size_t outsz)`
- `url_search_url` (function) `src/url.c:330` `url_status url_search_url(const char *text, url_search_engine e, char *out, size_t outsz)`
- `url_omnibox_engine` (function) `src/url.c:335` `url_status url_omnibox_engine(const char *input, url_search_engine e, url_omni_kind *kind,
      ...`
- `host_equals` (function) `src/url.c:405` `static int host_equals(const url_parts *p, const char *want)` -- Any remaining explicit scheme is never executed nor downgraded: search for it * (so "javascript:...", "file:..."...
- `query_find_q` (function) `src/url.c:420` `static const char *query_find_q(const char *search, size_t len, size_t *vlen)` -- Returns a pointer to the value of the "q" parameter within a "?a=b&q=v&..." search span, with its length in *vlen...
- `url_search_rewrite` (function) `src/url.c:438` `url_status url_search_rewrite(const char *url, char *out, size_t outsz)`
- `url_extract_userinfo` (function) `src/url.c:458` `url_status url_extract_userinfo(const char *url, char *out, size_t outsz,
                       ...`
- `url_is_file` (function) `src/url.c:552` `int url_is_file(const char *s)`
- `url_file_path` (function) `src/url.c:558` `const char *url_file_path(const char *s)`
- `url_resolve_file` (function) `src/url.c:562` `url_status url_resolve_file(const char *base, const char *ref, char *out, size_t outsz)`
- `url_split` (function) `src/url.c:611` `url_status url_split(const char *url, url_parts *out)`
- `copy_bounded` (function) `src/url.c:672` `static url_status copy_bounded(char *out, size_t outsz, const char *a, size_t alen,
             ...`
- `url_history_target` (function) `src/url.c:681` `url_status url_history_target(const char *base, const char *ref, char *out, size_t outsz)`
- `url_is_extension` (function) `src/url.c:719` `int url_is_extension(const char *s)`
- `split_tail` (function) `src/url.c:727` `static void split_tail(const char *rem, url_parts *out)` -- || strncasecmp(pb.origin, po.origin, pb.origin_len) != 0) return URL_ERR_NOT_HTTPS; return URL_OK; } static const...
- `url_split_location` (function) `src/url.c:736` `url_status url_split_location(const char *url, url_parts *out)`
- `url_resolve_extension` (function) `src/url.c:767` `url_status url_resolve_extension(const char *base, const char *ref, char *out, size_t outsz)`
- `url_resolve_page` (function) `src/url.c:808` `url_status url_resolve_page(const char *base, const char *ref, char *out, size_t outsz)`
- `url_serialize` (function) `src/url.c:815` `url_status url_serialize(const char *url, char *out, size_t cap)`
- `url_document` (function) `src/url.c:832` `int url_document(const char *requested, const char *final_url, char *out, size_t cap)`


Next: [API_p32.md](API_p32.md)
