# API (page 24 of 25)
Previous: [API_p23.md](API_p23.md)

## src/tab_internal.h
Depends on: `include/anchor.h`, `include/anti_fp.h`, `include/box_tree.h`, `include/css.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_gradient.h`, `include/css_import.h`, `include/data_url.h`, `include/dom.h`, `include/flex_layout.h`, `include/freebug.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/identity.h`, `include/image_decode.h`, `include/import_map.h`, `include/js_canvas.h`, `include/js_clipboard.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_ext.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_named.h`, `include/js_native.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/link_nav.h`, `include/link_sheets.h`, `include/media_frames.h`, `include/os_sandbox.h`, `include/page_view.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/sheet_cache.h`, `include/subreq_batch.h`, `include/svg_raster.h`, `include/tab.h`, `include/url.h`, `include/util.h`, `include/wamr_glue.h`, `include/web_storage.h`, `include/webext.h`
Imported by: `src/tab.c`, `src/tab_child.c`, `src/tab_child_css.c`, `src/tab_child_ev.c`, `src/tab_child_js.c`, `src/tab_child_point.c`, `src/tab_parent.c`
- `unchanged` (function) `src/tab_internal.h:249` `* is unchanged (spec/sheet_cache.md);`
- `load` (function) `src/tab_internal.h:316` `* subresource requests this load (set per page: host in allow.conf AND js.conf);`
- `tab_wflush` (function) `src/tab_internal.h:402` `int tab_wflush(void);`
- `tab_write_full` (function) `src/tab_internal.h:403` `int tab_write_full(int fd, const void *buf, size_t n);`
- `tab_read_full` (function) `src/tab_internal.h:404` `int tab_read_full(int fd, void *buf, size_t n);`
- `child_cq` (function) `src/tab_internal.h:406` `pv_cq_src *child_cq(child_state *cs);`
- `child_cq_geometry_changed` (function) `src/tab_internal.h:407` `void child_cq_geometry_changed(child_state *cs);`
- `child_sheets` (function) `src/tab_internal.h:408` `shc_cache *child_sheets(child_state *cs);`
- `child_state_drawn` (function) `src/tab_internal.h:410` `void child_state_drawn(child_state *cs, double ms);` -- #define TAB_CANCEL_POLL_MS 100 /* --- functions and data one unit provides to another --- extern _Thread_local...
- `child_state_stale` (function) `src/tab_internal.h:412` `int child_state_stale(child_state *cs);` -- /* --- functions and data one unit provides to another --- extern _Thread_local tab_iobuf tl_rbuf; extern...
- `child_pointer_state` (function) `src/tab_internal.h:414` `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last);` -- extern _Thread_local tab_iobuf tl_rbuf; extern _Thread_local tab_iobuf tl_wbuf; int tab_wflush(void); int...
- `child_reset_page` (function) `src/tab_internal.h:415` `void child_reset_page(child_state *cs);`
- `child_computed_style` (function) `src/tab_internal.h:416` `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited, int *item);`
- `child_elements_at` (function) `src/tab_internal.h:418` `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap);`
- `child_computed` (function) `src/tab_internal.h:419` `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);` -- dom_node_id child_node_id(void *ctx, const void *native); pv_cq_src *child_cq(child_state *cs); void...
- `child_fetch` (function) `src/tab_internal.h:420` `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...`
- `fd_write_io` (function) `src/tab_internal.h:424` `int fd_write_io(void *c, void *buf, size_t n);`
- `child_media_frames` (function) `src/tab_internal.h:425` `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);`
- `child_mse` (function) `src/tab_internal.h:426` `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);`
- `child_gl_exec` (function) `src/tab_internal.h:427` `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);`
- `child_net_drain` (function) `src/tab_internal.h:428` `void child_net_drain(child_state *cs, int settle_ms);`
- `child_start_parser_async` (function) `src/tab_internal.h:429` `int child_start_parser_async(child_state *cs, const char *src);`
- `prof_now_ms` (function) `src/tab_internal.h:430` `double prof_now_ms(void);`
- `prof_on` (function) `src/tab_internal.h:431` `int prof_on(void);`
- `prof_lap` (function) `src/tab_internal.h:432` `void prof_lap(const char *what, double *t0);`
- `child_prepare_js` (function) `src/tab_internal.h:433` `void child_prepare_js(child_state *cs);`
- `child_load` (function) `src/tab_internal.h:434` `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);`
- `write_view` (function) `src/tab_internal.h:436` `int write_view(int wfd, const pv_view *v);`
- `write_console` (function) `src/tab_internal.h:437` `int write_console(int wfd, const fb_buffer *log);`
- `budget_remaining_ms` (function) `src/tab_internal.h:438` `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);`
- `ctype_is_javascript` (function) `src/tab_internal.h:439` `int ctype_is_javascript(const char *ctype);`
- `ctype_is_css` (function) `src/tab_internal.h:440` `int ctype_is_css(const char *ctype);`
- `tab_url_resolve` (function) `src/tab_internal.h:443` `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);` -- Plain URL resolution of ref against base (https, or a local file confined to its document's * directory). ctx is...
- `child_fetch_stylesheets` (function) `src/tab_internal.h:444` `void child_fetch_stylesheets(child_state *cs);`
- `child_links_install` (function) `src/tab_internal.h:445` `int child_links_install(child_state *cs);`
- `child_links_sync` (function) `src/tab_internal.h:446` `void child_links_sync(child_state *cs);`
- `child_links_free` (function) `src/tab_internal.h:447` `void child_links_free(child_state *cs);`
- `fetched` (function) `src/tab_internal.h:450` `* load whose author sheets are not fetched (with them, every links compose includes it). */ void...`
- `child_js_flush` (function) `src/tab_internal.h:454` `void child_js_flush(child_state *cs);` -- Flushes custom elements and shadow scoping, then takes the page's adopted sheets: a change * recomposes the sheet...
- `child_user_css` (function) `src/tab_internal.h:457` `void child_user_css(child_state *cs, const char *code, size_t n, int remove);` -- An extension's user-origin CSS from the parent ("e\t0\t{"css":2,...}"): kept for this page and * composed.
- `child_ext_decode` (function) `src/tab_internal.h:461` `wx_item *child_ext_decode(child_state *cs, size_t *n);` -- Decodes this load's bundle and keeps its sheets in cs->ext_css.
- `child_ext_run` (function) `src/tab_internal.h:464` `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);` -- Decodes this load's bundle and keeps its sheets in cs->ext_css.
- `child_ext_inject` (function) `src/tab_internal.h:466` `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len);` -- Decodes this load's bundle and keeps its sheets in cs->ext_css.
- `log_external_skip` (function) `src/tab_internal.h:467` `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);`
- `inject_video_into_view` (function) `src/tab_internal.h:469` `void inject_video_into_view(child_state *cs, pv_view **vp);`
- `data_script` (function) `src/tab_internal.h:470` `char *data_script(const char *url, size_t *len);`
- `write_history` (function) `src/tab_internal.h:471` `int write_history(int wfd, child_state *cs);`
- `child_scroll_margins` (function) `src/tab_internal.h:472` `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);`
- `write_scroll` (function) `src/tab_internal.h:473` `int write_scroll(int wfd, child_state *cs);`
- `child_handle_load` (function) `src/tab_internal.h:474` `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...`
- `write_ws` (function) `src/tab_internal.h:478` `int write_ws(int wfd, child_state *cs);`
- `write_storage` (function) `src/tab_internal.h:479` `int write_storage(int wfd, child_state *cs);`
- `write_opens` (function) `src/tab_internal.h:480` `int write_opens(int wfd, child_state *cs);`
- `child_next_timer_ms` (function) `src/tab_internal.h:481` `int32_t child_next_timer_ms(child_state *cs);`
- `child_attach_canvases` (function) `src/tab_internal.h:482` `void child_attach_canvases(js_context *js, pv_view *v);`
- `tab_worker_run` (function) `src/tab_internal.h:483` `void tab_worker_run(int rfd, int wfd);`
- `ignore_sigpipe` (function) `src/tab_internal.h:484` `void ignore_sigpipe(void);`
- `tab_refresh_alive` (function) `src/tab_internal.h:485` `void tab_refresh_alive(tab *t);`
- `read_field` (function) `src/tab_internal.h:486` `int read_field(int fd, char **out, size_t *out_len);`
- `read_view` (function) `src/tab_internal.h:487` `int read_view(int fd, pv_view **out);`
- `read_console` (function) `src/tab_internal.h:488` `int read_console(int fd, fb_buffer *out);`
- `write_op` (function) `src/tab_internal.h:489` `int write_op(tab *t, uint8_t op);`
- `tab_retire_batch` (function) `src/tab_internal.h:492` `void tab_retire_batch(tab *t);`
- `tab_subreq_permitted` (function) `src/tab_internal.h:493` `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);`
- `tab_write_reply` (function) `src/tab_internal.h:494` `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...`
- `tab_fetch_with` (function) `src/tab_internal.h:496` `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...`
- `tab_fetch_one` (function) `src/tab_internal.h:499` `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...`
- `tab_read_subreq_fields` (function) `src/tab_internal.h:502` `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);`
- `tab_op_budget_us` (function) `src/tab_internal.h:504` `int64_t tab_op_budget_us(const tab *t);`
- `tab_serve_subreq` (function) `src/tab_internal.h:505` `int tab_serve_subreq(tab *t, int net_granted, int css_granted);`
- `tab_net_fn_free` (function) `src/tab_internal.h:506` `void tab_net_fn_free(void *p);`
- `tab_batch_fill` (function) `src/tab_internal.h:507` `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);`

## src/tab_parent.c
Depends on: `include/gl_wire.h`, `include/gpu_proc.h`, `src/tab_internal.h`
- `tab_async_join` (function) `src/tab_parent.c:21` `static void tab_async_join(tab *t);`
- `tab_batch_run_stable` (function) `src/tab_parent.c:28` `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)`
- `tab_batch_run` (function) `src/tab_parent.c:36` `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)`
- `tab_batch` (function) `src/tab_parent.c:46` `static sqb *tab_batch(tab *t)` -- The batch, created on first use: with a stable fetcher it owns a copy of the pair and its * requests may be...
- `tab_submit_async` (function) `src/tab_parent.c:69` `static int tab_submit_async(tab *t, int net_granted, int css_granted)` -- TAG_SUBREQ_ASYNC: reads and gates the frame like tab_serve_subreq, then starts the fetch on a batch thread and goes...
- `tab_serve_netwait` (function) `src/tab_parent.c:95` `static int tab_serve_netwait(tab *t)` -- TAG_NETWAIT [wait_ms:uint32]: waits up to wait_ms (everything, without a stable fetcher) and writes [k:uint32] plus...
- `tab_serve_media` (function) `src/tab_parent.c:126` `static int tab_serve_media(tab *t, int net_granted)` -- TAG_MEDIA: decodes the worker's media bytes only on a load the parent granted network to and * with a decoder...
- `tab_serve_gl` (function) `src/tab_parent.c:148` `static int tab_serve_gl(tab *t, int net_granted)` -- TAG_GL: a WebGL command stream, run in this tab's GPU process only on a load the parent granted network to...
- `fd_read_io` (function) `src/tab_parent.c:174` `static int fd_read_io(void *c, void *buf, size_t n)`
- `tab_serve_mse` (function) `src/tab_parent.c:177` `static int tab_serve_mse(tab *t, int net_granted)` -- if (t->in_op) t->op_net_us += (int64_t)(f1.tv_sec - f0.tv_sec) * 1000000 + (f1.tv_nsec - f0.tv_nsec) / 1000; } }...
- `tab_take_preview` (function) `src/tab_parent.c:188` `static int tab_take_preview(tab *t)`
- `tab_serve_tag` (function) `src/tab_parent.c:203` `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)` -- Serves the frame kinds the worker may send while it runs: 1 = served, 0 = not a subrequest * tag, -1 = pipe/protocol...
- `tab_batch_discard` (function) `src/tab_parent.c:215` `static void tab_batch_discard(tab *t)` -- Serves the frame kinds the worker may send while it runs: 1 = served, 0 = not a subrequest * tag, -1 = pipe/protocol...
- `hist_ops_free` (function) `src/tab_parent.c:223` `static void hist_ops_free(tab_hist_op *ops, size_t n)`
- `is_activation_event` (function) `src/tab_parent.c:288` `static int is_activation_event(const char *type)` -- HTML 6.4.2 activation-triggering input events: only these let a page open a * window.
- `open_urls_free` (function) `src/tab_parent.c:297` `static void open_urls_free(char **u, size_t n)`
- `read_opens` (function) `src/tab_parent.c:308` `static tab_status read_opens(tab *t, const char *page_url, int gesture,
                         ...` -- Reads the window.open block (see write_opens): "token\turl" lines.
- `ws_ops_free` (function) `src/tab_parent.c:354` `static void ws_ops_free(tab_ws_op *ops, size_t n)`
- `read_ws` (function) `src/tab_parent.c:363` `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)` -- Reads the WebSocket block (see write_ws), bounded by JT_WS_MAX_OPS ops and JT_WS_MAX_BYTES of payload for the page...
- `read_scroll` (function) `src/tab_parent.c:432` `static tab_status read_scroll(tab *t, tab_page *out)` -- Reads the scroll block of a response (see write_scroll) into out->scroll / out->scroll_handles.
- `gate_js_nav` (function) `src/tab_parent.c:462` `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
       ...` -- Gates a raw JS navigation request against the page URL in the trusted parent (Zero Trust: a compromised worker...
- `tab_load` (function) `src/tab_parent.c:484` `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)`
- `tab_set_preview` (function) `src/tab_parent.c:488` `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)`
- `tab_set_cancel` (function) `src/tab_parent.c:494` `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)`
- `wait_reply` (function) `src/tab_parent.c:499` `static int wait_reply(tab *t)`
- `tab_load_ex` (function) `src/tab_parent.c:511` `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)`
- `tab_load_full` (function) `src/tab_parent.c:515` `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
            ...`
- `tab_click` (function) `src/tab_parent.c:742` `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)`
- `do_click_at` (function) `src/tab_parent.c:746` `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...`
- `tab_click_at` (function) `src/tab_parent.c:761` `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)`
- `tab_tick` (function) `src/tab_parent.c:766` `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)`
- `do_submit` (function) `src/tab_parent.c:776` `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)` -- Dispatches a submit event on the form enclosing node_id.
- `tab_submit` (function) `src/tab_parent.c:804` `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)`
- `tab_dispatch_event` (function) `src/tab_parent.c:852` `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const ch...`
- `tab_dispatch_mouse` (function) `src/tab_parent.c:896` `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const ch...`
- `tab_read_view` (function) `src/tab_parent.c:906` `tab_status tab_read_view(tab *t, tab_page *out)` -- Reads the TAG_RESULT + TAG_VIEW response into *out (titles + view + console). * Used by tab_mutation_request...
- `tab_await_result` (function) `src/tab_parent.c:910` `static tab_status tab_await_result(tab *t)`
- `tab_await_result_inner` (function) `src/tab_parent.c:918` `static tab_status tab_await_result_inner(tab *t)`
- `tab_read_view_ex` (function) `src/tab_parent.c:927` `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)`
- `tab_eval` (function) `src/tab_parent.c:1049` `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)`
- `tab_decode_image_op` (function) `src/tab_parent.c:1090` `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,
        ...` -- Shared by tab_decode_image and tab_decode_image_data_url: sends `bytes` under opcode `op` and parses the...
- `tab_decode_image` (function) `src/tab_parent.c:1137` `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)`
- `tab_decode_image_data_url` (function) `src/tab_parent.c:1144` `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)`
- `tab_alive` (function) `src/tab_parent.c:1158` `int tab_alive(const tab *t)`
- `tab_child_pid` (function) `src/tab_parent.c:1164` `pid_t tab_child_pid(const tab *t)`
- `tab_close` (function) `src/tab_parent.c:1168` `void tab_close(tab *t)`
- `dispose_main` (function) `src/tab_parent.c:1191` `static void *dispose_main(void *arg)`
- `tab_dispose` (function) `src/tab_parent.c:1193` `void tab_dispose(tab *t)`
- `tab_page_free` (function) `src/tab_parent.c:1201` `void tab_page_free(tab_page *p)`
- `tab_eval_result_free` (function) `src/tab_parent.c:1237` `void tab_eval_result_free(tab_eval_result *r)`
- `tab_image_free` (function) `src/tab_parent.c:1246` `void tab_image_free(tab_image *img)`
- `tab_geometry_send` (function) `src/tab_parent.c:1258` `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)` -- Writes one encoded geometry table and waits for its acknowledgement (serving any network the * observer callbacks it...
- `tab_write_full` (function) `src/tab_parent.c:1263` `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);`
- `geometry_encode` (function) `src/tab_parent.c:1276` `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)`
- `tab_set_geometry` (function) `src/tab_parent.c:1286` `tab_status tab_set_geometry(tab *t, const jg_table *g)`
- `job_discard` (function) `src/tab_parent.c:1300` `static void job_discard(tab *t)`
- `tab_async_sync` (function) `src/tab_parent.c:1313` `static void tab_async_sync(tab *t)` -- Waits for a running job and DISCARDS its result: any other worker call is about to change * the page, so the...
- `deliver_input` (function) `src/tab_parent.c:1335` `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)` -- One queued event, on the job's thread.
- `job_main` (function) `src/tab_parent.c:1353` `static void *job_main(void *arg)`
- `tab_async_fd` (function) `src/tab_parent.c:1372` `int tab_async_fd(tab *t)`
- `tab_async_busy` (function) `src/tab_parent.c:1381` `int tab_async_busy(const tab *t)`
- `tab_async_done` (function) `src/tab_parent.c:1385` `int tab_async_done(const tab *t)`
- `job_start` (function) `src/tab_parent.c:1392` `static tab_status job_start(tab *t)`
- `tab_tick_async` (function) `src/tab_parent.c:1405` `tab_status tab_tick_async(tab *t, int elapsed_ms)`
- `tab_input_async` (function) `src/tab_parent.c:1415` `tab_status tab_input_async(tab *t, iq_item *in)`
- `tab_geometry_async` (function) `src/tab_parent.c:1430` `tab_status tab_geometry_async(tab *t, const jg_table *g)`
- `tab_async_finish` (function) `src/tab_parent.c:1445` `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)`
- `tab_popstate` (function) `src/tab_parent.c:1467` `tab_status tab_popstate(tab *t, int index, tab_page *out)`
- `do_ws_event` (function) `src/tab_parent.c:1474` `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
 ...`
- `tab_ws_event` (function) `src/tab_parent.c:1495` `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
       ...`
- `tab_set_storage` (function) `src/tab_parent.c:1501` `void tab_set_storage(tab *t, const char *blob, size_t len)`
- `tab_anchor_free` (function) `src/tab_parent.c:1514` `void tab_anchor_free(tab_anchor *a)`
- `tab_anchor_query` (function) `src/tab_parent.c:1520` `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                 ...`
- `tab_anchor_query_ex` (function) `src/tab_parent.c:1525` `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
              ...`

## src/table_layout.c
Depends on: `include/table_layout.h`
- `tl_spread` (function) `src/table_layout.c:14` `static void tl_spread(double *w, const double *weight, size_t c0, size_t c1, double extra)` -- A width from the caller: non-finite or negative reads as 0, and anything past TL_WIDTH_MAX * is capped so sums over...
- `tl_measure` (function) `src/table_layout.c:23` `static void tl_measure(const tl_cell *cells, size_t n, size_t ncols, double gap,
                ...` -- if (!isfinite(v) || v <= 0.0) return 0.0; return (v > TL_WIDTH_MAX) ?
- `tl_intrinsic` (function) `src/table_layout.c:78` `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`
- `tl_distribute` (function) `src/table_layout.c:98` `static void tl_distribute(const double *minw, const double *maxw, const int *sized,
             ...` -- Shares `used` px among the columns with take[c] != 0 (CSS 2.1 17.5.2.2, css-tables-3 3.9): above the sum of their...
- `tl_columns` (function) `src/table_layout.c:134` `double tl_columns(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`
- `tl_columns_fixed` (function) `src/table_layout.c:210` `double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap,
               ...`
- `tl_tops_above` (function) `src/table_layout.c:250` `static size_t tl_tops_above(const double *y, size_t n, double p)` -- size_t open = 0; for (size_t c = 0; c < ncols; ++c) { used += out[c]; open += !sized[c]; } double left = room...
- `tl_moved` (function) `src/table_layout.c:262` `static double tl_moved(double p, size_t gaps, size_t above, size_t rows, double gap, double tall,...` -- /* Distinct row tops above p (strictly), out of the n cells.
- `tl_fill_rows` (function) `src/table_layout.c:267` `double tl_fill_rows(const double *y, const double *h, size_t n, double gap, double used_h, double...`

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
- `tc_smallcaps_runs` (function) `src/text_case.c:117` `size_t tc_smallcaps_runs(const char *s, size_t n, tc_run *out, size_t cap)`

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
- `entry_opsz_for` (function) `src/text_shape.c:68` `static int entry_opsz_for(const tsh_entry *e, double px)` -- The optical size a face is set at for a font size of px (CSS Fonts 4 section 8.1, * font-optical-sizing:auto): the...
- `entry_apply_size` (function) `src/text_shape.c:77` `static void entry_apply_size(tsh_entry *e, double px)` -- Points the entry's HarfBuzz font at the instance for this size.
- `generic_name` (function) `src/text_shape.c:104` `static const char *generic_name(int family)`
- `lib_unref` (function) `src/text_shape.c:124` `static void lib_unref(ft_lib *l)`
- `backend_init` (function) `src/text_shape.c:130` `static int backend_init(void)`
- `read_font_file` (function) `src/text_shape.c:150` `static unsigned char *read_font_file(const char *path, long *out_n)`
- `ft_owned_free` (function) `src/text_shape.c:172` `static void ft_owned_free(void *p)`
- `cairo_owning` (function) `src/text_shape.c:181` `static cairo_font_face_t *cairo_owning(FT_Face ft, unsigned char *bytes)` -- FT_Face        face; unsigned char *bytes; ft_lib        *lib; } ft_owned; static void ft_owned_free(void *p) {...
- `instance_weight` (function) `src/text_shape.c:202` `static int instance_weight(FT_Face ft)` -- The wght of the named instance fontconfig chose in a variable system font, or 0: its OS/2 table * still states the...
- `entry_describe` (function) `src/text_shape.c:216` `static void entry_describe(tsh_entry *e)`
- `entry_synth` (function) `src/text_shape.c:226` `static int entry_synth(const tsh_entry *e, int bold, int italic)` -- FT_Done_MM_Var(ft->glyph->library, mm); return weight; } static void entry_describe(tsh_entry *e) { const TT_OS2...
- `synth_bold_advance` (function) `src/text_shape.c:232` `static double synth_bold_advance(double px)` -- int inst = instance_weight(e->ftface); int weight = e->has_wght ? e->wght : (inst > 0) ? inst : (os2 != NULL &&...
- `synth_base_free` (function) `src/text_shape.c:234` `static void synth_base_free(void *p)`
- `entry_face` (function) `src/text_shape.c:238` `static cairo_font_face_t *entry_face(tsh_entry *e, int faux)` -- The Cairo face that paints e, emboldened when faux.
- `set_run_font` (function) `src/text_shape.c:259` `static void set_run_font(cairo_t *cr, tsh_entry *e, int how, double px)`
- `characters` (function) `src/text_shape.c:268` `* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e...`
- `load_entry_named` (function) `src/text_shape.c:271` `static int load_entry_named(tsh_entry *e, const char *fam, int bold, int italic)`
- `load_entry_file` (function) `src/text_shape.c:301` `static int load_entry_file(tsh_entry *e, const char *path, int index)` -- Loads face `index` of the font file at `path` into e (FreeType + cairo + * HarfBuzz over one owned copy of the bytes).
- `load_entry` (function) `src/text_shape.c:331` `static int load_entry(tsh_entry *e, int family, int bold, int italic)`
- `get_entry` (function) `src/text_shape.c:335` `static tsh_entry *get_entry(int family, int bold, int italic)`
- `next_gen` (function) `src/text_shape.c:372` `static unsigned next_gen(void)`
- `web_entry_free` (function) `src/text_shape.c:378` `static void web_entry_free(tsh_web *w)`
- `slice` (function) `src/text_shape.c:388` `* woff2 slice (spec/webfont.md);`
- `web_magic_ok` (function) `src/text_shape.c:389` `static int web_magic_ok(const unsigned char *b, size_t n)` -- True for font programs FreeType parses without new decoders: wOFF/TrueType/ CFF-OpenType (and the mac aliases). wOF2...
- `web_make_entry` (function) `src/text_shape.c:446` `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, double weight,...`
- `blob` (function) `src/text_shape.c:465` `* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare...`
- `key_weight` (function) `src/text_shape.c:499` `static double key_weight(int bold)`
- `tsh_face_generation` (function) `src/text_shape.c:502` `unsigned tsh_face_generation(void)` -- e->nbytes = (long)nbytes; e->ftface = ft; e->cface = cf; e->blob = blob; e->hbface = hf; e->hbfont = hfont...
- `tsh_webfont_register` (function) `src/text_shape.c:506` `int tsh_webfont_register(const char *name,
                         const unsigned char *bytes, s...`
- `tsh_webfont_clear` (function) `src/text_shape.c:565` `void tsh_webfont_clear(void)`
- `tsh_webset_new` (function) `src/text_shape.c:571` `tsh_webset *tsh_webset_new(void)`
- `tsh_webset_use` (function) `src/text_shape.c:577` `tsh_webset *tsh_webset_use(tsh_webset *s)`
- `tsh_webset_free` (function) `src/text_shape.c:583` `void tsh_webset_free(tsh_webset *s)`
- `web_slot` (function) `src/text_shape.c:591` `static tsh_entry *web_slot(unsigned h, int bold, int italic)`
- `web_weighted` (function) `src/text_shape.c:605` `static tsh_entry *web_weighted(unsigned face, int bold, int italic)` -- The instance wf_weight_face names: made once from the family's variable face, or the family's own * 400/700 face...
- `web_find` (function) `src/text_shape.c:634` `static tsh_entry *web_find(unsigned h, int bold, int italic)` -- A family that lacks the style asked for answers with the nearest face it has (CSS Fonts 4 5.2): the * slope first...
- `entry_free` (function) `src/text_shape.c:643` `static void entry_free(tsh_entry *e)`
- `ascii_ieq` (function) `src/text_shape.c:655` `static int ascii_ieq(const char *a, const char *b)`
- `tsh_family_is_generic` (function) `src/text_shape.c:664` `int tsh_family_is_generic(const char *name)`
- `tsh_pick_from_list` (function) `src/text_shape.c:676` `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,
                  ...`
- `tsh_pick_family` (function) `src/text_shape.c:697` `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,
        ...`
- `fc_installed` (function) `src/text_shape.c:710` `static int fc_installed(const char *name, void *ctx)` -- const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong, size_t n, int...
- `fc_resolve` (function) `src/text_shape.c:753` `static int fc_resolve(const char *name, char *out, size_t cap, void *ctx)`
- `local_clear` (function) `src/text_shape.c:798` `static void local_clear(void)`
- `lfam_index` (function) `src/text_shape.c:809` `static int lfam_index(const char *fam)`
- `tsh_local_handle` (function) `src/text_shape.c:817` `int tsh_local_handle(const char *list)`
- `local_entry` (function) `src/text_shape.c:836` `static tsh_entry *local_entry(int handle, int bold, int italic)`
- `get_entry_ex` (function) `src/text_shape.c:856` `static tsh_entry *get_entry_ex(const tsh_font *f)` -- Entry for a full font selector: a registered @font-face wins over the local bucket stack; a set-but-unregistered...
- `tsh_ready` (function) `src/text_shape.c:868` `int tsh_ready(void)`
- `tsh_shape` (function) `src/text_shape.c:873` `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,
                ...`
- `utf8_next` (function) `src/text_shape.c:923` `static unsigned utf8_next(const char *s, size_t n, size_t *len)` -- Decodes one UTF-8 sequence at s[0..n): the code point (U+FFFD for a malformed * sequence) and its byte length (>= 1...
- `is_private_use` (function) `src/text_shape.c:942` `static int is_private_use(unsigned cp)` -- if (l > n) l = 1; if (l == 1) { *len = 1; return (c < 0x80) ? c : 0xFFFDu; } unsigned cp = c & (0x7fu >> l); for...
- `rides_previous` (function) `src/text_shape.c:947` `static int rides_previous(unsigned cp)` -- cp = (cp << 6) | (u[k] & 0x3fu); } len = l; return cp; } #define TSH_BLANK_GLYPH ((unsigned long)-1) /* Private Use...
- `emoji_by_default` (function) `src/text_shape.c:956` `static int emoji_by_default(unsigned cp)` -- static int is_private_use(unsigned cp) { return (cp >= 0xe000 && cp <= 0xf8ff) || cp >= 0xf0000; } /* A character...
- `tsh_segment` (function) `src/text_shape.c:971` `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,
                tsh_...`
- `fb_clear` (function) `src/text_shape.c:1036` `static void fb_clear(void)`
- `fb_match_covering` (function) `src/text_shape.c:1056` `static FcPattern *fb_match_covering(FcPattern *pat, unsigned cp)` -- FcFontMatch(pat) among the installed fonts that have cp.
- `fb_entry` (function) `src/text_shape.c:1080` `static tsh_entry *fb_entry(unsigned cp, int bold)`
- `cjk_family` (function) `src/text_shape.c:1099` `static const char *cjk_family(unsigned cp)` -- The family that covers the East Asian scripts in every weight, asked for first; fontconfig's * substitution answers...
- `fb_load` (function) `src/text_shape.c:1109` `static size_t fb_load(FcPattern *match, int bold)` -- The family that covers the East Asian scripts in every weight, asked for first; fontconfig's * substitution answers...
- `fb_entry_uncached` (function) `src/text_shape.c:1131` `static tsh_entry *fb_entry_uncached(unsigned cp, int bold)`
- `emoji_entry` (function) `src/text_shape.c:1171` `static tsh_entry *emoji_entry(void)` -- FcPatternDestroy(pat); FcCharSetDestroy(cs); FcCharSet *mcs = NULL; size_t at = 0; if (match != NULL &&...
- `entry_has` (function) `src/text_shape.c:1199` `static int entry_has(tsh_entry *e, unsigned cp)`
- `cover_cp` (function) `src/text_shape.c:1212` `static int cover_cp(unsigned cp, void *vctx)` -- cover callback: 0 when the requested face has the glyph (or nothing else * does), else the id of the fallback face...
- `shape_entry` (function) `src/text_shape.c:1233` `static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,
            ...` -- } if (e == NULL) { if (cp == ' ' || entry_has(c->primary, cp)) return 0; if (is_private_use(cp)) return 0; e =...
- `shape_runs` (function) `src/text_shape.c:1270` `static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,
               ...` -- Measures (cr == NULL) or draws [text,len) run by run, each with the face that * has its glyphs.
- `tsh_measure` (function) `src/text_shape.c:1357` `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)`
- `tsh_draw` (function) `src/text_shape.c:1397` `tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,
                    double x, doub...`
- `tsh_face` (function) `src/text_shape.c:1404` `cairo_font_face_t *tsh_face(const tsh_font *f)`
- `tsh_shutdown` (function) `src/text_shape.c:1410` `void tsh_shutdown(void)`

## src/textfield.c
Depends on: `include/textfield.h`, `include/utf8_step.h`
- `stack_drop_oldest` (function) `src/textfield.c:22` `static void stack_drop_oldest(stack *k)`
- `stack_clear` (function) `src/textfield.c:29` `static void stack_clear(stack *k)`
- `stack_push` (function) `src/textfield.c:31` `static void stack_push(stack *k, const tf_field *f)`
- `history_free` (function) `src/textfield.c:40` `static void history_free(struct tf_history *h)`
- `remember` (function) `src/textfield.c:48` `static void remember(tf_field *f, edit_kind kind)` -- memcpy(s.s, tf_text(f), f->len + 1); while (k->n > 0 && (k->n == TF_UNDO_MAX || k->bytes + s.len > TF_MAX))...
- `changed` (function) `src/textfield.c:57` `static void changed(tf_field *f)`
- `tf_init` (function) `src/textfield.c:62` `void tf_init(tf_field *f)`
- `tf_free` (function) `src/textfield.c:64` `void tf_free(tf_field *f)`
- `tf_take` (function) `src/textfield.c:71` `void tf_take(tf_field *dst, tf_field *src)`
- `reserve` (function) `src/textfield.c:82` `static int reserve(tf_field *f, size_t len)`
- `tf_set` (function) `src/textfield.c:94` `tf_status tf_set(tf_field *f, const char *s)`
- `tf_clear` (function) `src/textfield.c:107` `void tf_clear(tf_field *f)`
- `tf_selection` (function) `src/textfield.c:109` `int tf_selection(const tf_field *f, size_t *a, size_t *b)`
- `splice` (function) `src/textfield.c:117` `static tf_status splice(tf_field *f, size_t from, size_t to, const char *s, size_t n, edit_kind k...` -- changed(f); return TF_OK; } void tf_clear(tf_field *f) { (void)tf_set(f, ""); } int tf_selection(const tf_field *f...
- `tf_insert` (function) `src/textfield.c:131` `tf_status tf_insert(tf_field *f, char c)`
- `tf_insert_text` (function) `src/textfield.c:138` `tf_status tf_insert_text(tf_field *f, const char *s, size_t n)`
- `erase` (function) `src/textfield.c:161` `static void erase(tf_field *f, int dir)`
- `tf_backspace` (function) `src/textfield.c:170` `void tf_backspace(tf_field *f)`
- `tf_delete` (function) `src/textfield.c:171` `void tf_delete(tf_field *f)`
- `place` (function) `src/textfield.c:173` `static void place(tf_field *f, size_t pos, int extend)`
- `tf_step` (function) `src/textfield.c:178` `void tf_step(tf_field *f, long delta, int extend)`
- `tf_move` (function) `src/textfield.c:190` `void tf_move(tf_field *f, long delta)`
- `class_of` (function) `src/textfield.c:194` `static char_class class_of(char ch)`
- `tf_word` (function) `src/textfield.c:201` `void tf_word(tf_field *f, int dir, int extend)`
- `tf_edge` (function) `src/textfield.c:215` `void tf_edge(tf_field *f, int dir, int extend)`
- `tf_to` (function) `src/textfield.c:224` `void tf_to(tf_field *f, size_t pos, int extend)`
- `tf_home` (function) `src/textfield.c:231` `void tf_home(tf_field *f)`
- `tf_end` (function) `src/textfield.c:232` `void tf_end(tf_field *f)`
- `tf_select_all` (function) `src/textfield.c:234` `void tf_select_all(tf_field *f)`
- `tf_pick_word` (function) `src/textfield.c:240` `void tf_pick_word(tf_field *f, size_t pos)`
- `travel` (function) `src/textfield.c:253` `static int travel(tf_field *f, stack *from, stack *to)` -- void tf_pick_word(tf_field *f, size_t pos) { if (f == NULL || f->len == 0) return; const char *s = f->buf; if (pos...
- `tf_undo` (function) `src/textfield.c:270` `int tf_undo(tf_field *f)`
- `tf_redo` (function) `src/textfield.c:271` `int tf_redo(tf_field *f)`
- `tf_text` (function) `src/textfield.c:273` `const char *tf_text(const tf_field *f)`
- `tf_len` (function) `src/textfield.c:274` `size_t tf_len(const tf_field *f)`
- `tf_cursor` (function) `src/textfield.c:275` `size_t tf_cursor(const tf_field *f)`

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
- `url_split_location` (function) `src/url.c:717` `url_status url_split_location(const char *url, url_parts *out)`
- `url_is_extension` (function) `src/url.c:747` `int url_is_extension(const char *s)`
- `url_resolve_extension` (function) `src/url.c:754` `url_status url_resolve_extension(const char *base, const char *ref, char *out, size_t outsz)`
- `url_resolve_page` (function) `src/url.c:795` `url_status url_resolve_page(const char *base, const char *ref, char *out, size_t outsz)`

## src/url_whatwg.c
Depends on: `include/url.h`, `include/url_whatwg.h`
- `put` (function) `src/url_whatwg.c:16` `static void put(sink *k, const char *d, size_t n)`
- `sink_cb` (function) `src/url_whatwg.c:31` `static lxb_status_t sink_cb(const lxb_char_t *data, size_t len, void *ctx)`
- `is_hex` (function) `src/url_whatwg.c:46` `static int is_hex(char c)`
- `lone_percent` (function) `src/url_whatwg.c:50` `static int lone_percent(const char *s, size_t n, size_t i)`
- `has_lone` (function) `src/url_whatwg.c:54` `static int has_lone(const char *s, size_t n)`
- `contains` (function) `src/url_whatwg.c:60` `static int contains(const char *s, size_t n, const char *pat, size_t pn)`
- `mark_pick` (function) `src/url_whatwg.c:67` `static int mark_pick(mark *m, const char *a, size_t an, const char *b, size_t bn)` -- static int has_lone(const char *s, size_t n) { for (size_t i = 0; i < n; ++i) if (lone_percent(s, n, i)) return 1...
- `marked` (function) `src/url_whatwg.c:86` `static char *marked(const mark *m, const char *s, size_t n, size_t *out_n)` -- const unsigned char u[3] = { 0xEE, 0x80, (unsigned char)(0x80u + k) }; for (int i = 0; i < 3; ++i) { m->raw[i] =...
- `unmark` (function) `src/url_whatwg.c:100` `static void unmark(const mark *m, sink *k)`
- `valid_utf8` (function) `src/url_whatwg.c:113` `static int valid_utf8(const char *s, size_t n)` -- static void unmark(const mark *m, sink *k) { if (m == NULL || m->raw[0] == 0 || k->s == NULL) return; size_t w = 0...
- `emit` (function) `src/url_whatwg.c:128` `static int emit(sink *k, const mark *m, uw_span *out)`
- `has_tuple_origin` (function) `src/url_whatwg.c:136` `static int has_tuple_origin(const uw_span *proto)`
- `origin_of` (function) `src/url_whatwg.c:143` `static int origin_of(uw_url *u, int nested)`
- `fill` (function) `src/url_whatwg.c:164` `static uw_status fill(const lxb_url_t *url, const mark *m, uw_url *out)` -- } else { uw_url in; const uw_span *path = &u->part[UW_PATHNAME]; if (!nested && strcmp(p->s, "blob:") == 0 &&...
- `parser_open` (function) `src/url_whatwg.c:200` `static lxb_url_parser_t *parser_open(void)`
- `parser_close` (function) `src/url_whatwg.c:206` `static void parser_close(lxb_url_parser_t *p)`
- `uw_parse` (function) `src/url_whatwg.c:212` `uw_status uw_parse(const char *in, size_t in_len, const char *base, size_t base_len, uw_url *out)`
- `uw_set` (function) `src/url_whatwg.c:241` `uw_status uw_set(uw_url *u, uw_part part, const char *v, size_t n)`
- `uw_free` (function) `src/url_whatwg.c:292` `void uw_free(uw_url *u)`

## src/video_controls.c
Depends on: `include/video_controls.h`
- `finite4` (function) `src/video_controls.c:7` `static int finite4(double a, double b, double c, double d)`
- `in_rect` (function) `src/video_controls.c:11` `static int in_rect(const vcl_rect *r, double px, double py)`
- `vcl_layout` (function) `src/video_controls.c:15` `int vcl_layout(double x, double y, double w, double h, vcl_geom *g)`
- `vcl_clamp_frac` (function) `src/video_controls.c:34` `double vcl_clamp_frac(double f)`
- `vcl_hit` (function) `src/video_controls.c:39` `vcl_hit_kind vcl_hit(const vcl_geom *g, const vcl_rect *video, double px, double py,
            ...`
- `vcl_seg_duration` (function) `src/video_controls.c:54` `double vcl_seg_duration(double d)`
- `vcl_total` (function) `src/video_controls.c:59` `double vcl_total(const hls_playlist *pl)`
- `vcl_segment_at` (function) `src/video_controls.c:66` `size_t vcl_segment_at(const hls_playlist *pl, double t, double *start)`
- `vcl_segment_start` (function) `src/video_controls.c:82` `double vcl_segment_start(const hls_playlist *pl, size_t idx)`
- `vcl_position` (function) `src/video_controls.c:90` `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total)`
- `vcl_format_time` (function) `src/video_controls.c:99` `size_t vcl_format_time(double seconds, char *buf, size_t cap)`

## src/video_pick.c
Depends on: `include/video_pick.h`
- `vpk_first_video` (function) `src/video_pick.c:15` `const char *vpk_first_video(const pv_view *v)`
- `vpk_own_player` (function) `src/video_pick.c:26` `int vpk_own_player(const pv_view *v)`
- `vpk_for_frame` (function) `src/video_pick.c:35` `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video)`

## src/video_scan.c
Depends on: `include/video_scan.h`
- `vsc_document` (function) `src/video_scan.c:11` `int vsc_document(const char *body, size_t blen, char *out, size_t outsz)` -- Scans a body buffer for `.m3u8` (HLS) or `.mp4` (progressive) video URLs.

## src/wamr_glue.c
Depends on: `include/wamr_glue.h`
- `configuration` (function) `src/wamr_glue.c:3` `* configuration (WAMR_CFLAGS);`
- `rt_of` (function) `src/wamr_glue.c:16` `static wasm_module_inst_t rt_of(struct wasm_instance_t *inst)`
- `wg_set_budget` (function) `src/wamr_glue.c:20` `int wg_set_budget(struct wasm_instance_t *inst, int instructions)`
- `wg_memory` (function) `src/wamr_glue.c:29` `int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size)`
- `wg_memory_grow` (function) `src/wamr_glue.c:42` `int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta)`
- `wg_quiet` (function) `src/wamr_glue.c:53` `void wg_quiet(void)`
- `wg_prime_stack` (function) `src/wamr_glue.c:57` `void wg_prime_stack(void)`
- `wg_malloc` (function) `src/wamr_glue.c:67` `static void *wg_malloc(unsigned int size)`
- `memcpy` (function) `src/wamr_glue.c:71` `memcpy(p, &(size_t)`
- `wg_free` (function) `src/wamr_glue.c:76` `static void wg_free(void *ptr)`
- `wg_realloc` (function) `src/wamr_glue.c:85` `static void *wg_realloc(void *ptr, unsigned int size)`
- `memcpy` (function) `src/wamr_glue.c:94` `memcpy(q, &(size_t)`
- `wg_engine_new` (function) `src/wamr_glue.c:99` `struct wasm_engine_t *wg_engine_new(size_t budget)`
- `wg_heap_used` (function) `src/wamr_glue.c:109` `size_t wg_heap_used(void)`


Next: [API_p25.md](API_p25.md)
