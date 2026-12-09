# Symbols (page 16 of 23)
Previous: [SYMBOLS_p15.md](SYMBOLS_p15.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `child_computed_style` | function | `src/tab_internal.h:359` | `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited);` |
| `child_cq` | function | `src/tab_internal.h:355` | `pv_cq_src *child_cq(child_state *cs);` |
| `child_cq_geometry_changed` | function | `src/tab_internal.h:356` | `void child_cq_geometry_changed(child_state *cs);` |
| `child_fetch` | function | `src/tab_internal.h:362` | `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...` |
| `child_gl_exec` | function | `src/tab_internal.h:368` | `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);` |
| `child_handle_load` | function | `src/tab_internal.h:389` | `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...` |
| `child_load` | function | `src/tab_internal.h:375` | `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);` |
| `child_media_frames` | function | `src/tab_internal.h:367` | `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);` |
| `child_net_drain` | function | `src/tab_internal.h:369` | `void child_net_drain(child_state *cs, int settle_ms);` |
| `child_next_timer_ms` | function | `src/tab_internal.h:396` | `int32_t child_next_timer_ms(child_state *cs);` |
| `child_prepare_js` | function | `src/tab_internal.h:374` | `void child_prepare_js(child_state *cs);` |
| `child_reset_page` | function | `src/tab_internal.h:358` | `void child_reset_page(child_state *cs);` |
| `child_scroll_margins` | function | `src/tab_internal.h:387` | `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);` |
| `child_sheets` | function | `src/tab_internal.h:357` | `shc_cache *child_sheets(child_state *cs);` |
| `child_start_parser_async` | function | `src/tab_internal.h:370` | `int child_start_parser_async(child_state *cs, const char *src);` |
| `child_state` | struct | `src/tab_internal.h:172` | `` |
| `css_text` | struct | `src/tab_internal.h:259` | `` |
| `ctype_is_css` | function | `src/tab_internal.h:381` | `int ctype_is_css(const char *ctype);` |
| `ctype_is_javascript` | function | `src/tab_internal.h:380` | `int ctype_is_javascript(const char *ctype);` |
| `data_script` | function | `src/tab_internal.h:385` | `char *data_script(const char *url, size_t *len);` |
| `fd` | type_alias | `src/tab_internal.h:63` | `typedef struct tab_iobuf { int fd;` |
| `fd_write_io` | function | `src/tab_internal.h:366` | `int fd_write_io(void *c, void *buf, size_t n);` |
| `fn` | type_alias | `src/tab_internal.h:342` | `typedef struct tab_net_fn { tab_fetch_fn fn;` |
| `ignore_sigpipe` | function | `src/tab_internal.h:399` | `void ignore_sigpipe(void);` |
| `inject_video_into_view` | function | `src/tab_internal.h:384` | `void inject_video_into_view(child_state *cs, pv_view **vp);` |
| `load` | function | `src/tab_internal.h:274` | `* subresource requests this load (set per page: host in allow.conf AND js.conf);` |
| `log_external_skip` | function | `src/tab_internal.h:382` | `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);` |
| `net_reply` | struct | `src/tab_internal.h:244` | `` |
| `prof_lap` | function | `src/tab_internal.h:373` | `void prof_lap(const char *what, double *t0);` |
| `prof_now_ms` | function | `src/tab_internal.h:371` | `double prof_now_ms(void);` |
| `prof_on` | function | `src/tab_internal.h:372` | `int prof_on(void);` |
| `read_console` | function | `src/tab_internal.h:403` | `int read_console(int fd, fb_buffer *out);` |
| `read_field` | function | `src/tab_internal.h:401` | `int read_field(int fd, char **out, size_t *out_len);` |
| `read_view` | function | `src/tab_internal.h:402` | `int read_view(int fd, pv_view **out);` |
| `status` | type_alias | `src/tab_internal.h:244` | `typedef struct net_reply { int32_t status;` |
| `tab` | struct | `src/tab_internal.h:267` | `` |
| `tab_batch_fill` | function | `src/tab_internal.h:422` | `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);` |
| `tab_fetch_one` | function | `src/tab_internal.h:414` | `int tab_fetch_one(tab *t, const char *method, const char *url, const char *body, size_t blen, const char *rawh, int...` |
| `tab_fetch_with` | function | `src/tab_internal.h:411` | `int tab_fetch_with(tab_fetch_fn fn, void *fctx, const char *method, const char *url, const char *body, size_t blen...` |
| `tab_iobuf` | struct | `src/tab_internal.h:63` | `` |
| `tab_net_fn` | struct | `src/tab_internal.h:342` | `` |
| `tab_net_fn_free` | function | `src/tab_internal.h:421` | `void tab_net_fn_free(void *p);` |
| `tab_op_budget_us` | function | `src/tab_internal.h:419` | `int64_t tab_op_budget_us(const tab *t);` |
| `tab_read_full` | function | `src/tab_internal.h:353` | `int tab_read_full(int fd, void *buf, size_t n);` |
| `tab_read_subreq_fields` | function | `src/tab_internal.h:417` | `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);` |
| `tab_refresh_alive` | function | `src/tab_internal.h:400` | `void tab_refresh_alive(tab *t);` |
| `tab_retire_batch` | function | `src/tab_internal.h:407` | `void tab_retire_batch(tab *t);` |
| `tab_serve_subreq` | function | `src/tab_internal.h:420` | `int tab_serve_subreq(tab *t, int net_granted, int css_granted);` |
| `tab_spawned` | struct | `src/tab_internal.h:333` | `` |
| `tab_subreq_permitted` | function | `src/tab_internal.h:408` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);` |
| `tab_wflush` | function | `src/tab_internal.h:351` | `int tab_wflush(void);` |
| `tab_worker_run` | function | `src/tab_internal.h:398` | `void tab_worker_run(int rfd, int wfd);` |
| `tab_write_full` | function | `src/tab_internal.h:352` | `int tab_write_full(int fd, const void *buf, size_t n);` |
| `tab_write_reply` | function | `src/tab_internal.h:409` | `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...` |
| `tl_rbuf` | variable | `src/tab_internal.h:349` | `extern _Thread_local tab_iobuf tl_rbuf;` |
| `tl_wbuf` | variable | `src/tab_internal.h:350` | `extern _Thread_local tab_iobuf tl_wbuf;` |
| `unchanged` | function | `src/tab_internal.h:218` | `* is unchanged (spec/sheet_cache.md);` |
| `write_console` | function | `src/tab_internal.h:378` | `int write_console(int wfd, const fb_buffer *log);` |
| `write_history` | function | `src/tab_internal.h:386` | `int write_history(int wfd, child_state *cs);` |
| `write_op` | function | `src/tab_internal.h:404` | `int write_op(tab *t, uint8_t op);` |
| `write_opens` | function | `src/tab_internal.h:395` | `int write_opens(int wfd, child_state *cs);` |
| `write_scroll` | function | `src/tab_internal.h:388` | `int write_scroll(int wfd, child_state *cs);` |
| `write_storage` | function | `src/tab_internal.h:394` | `int write_storage(int wfd, child_state *cs);` |
| `write_view` | function | `src/tab_internal.h:377` | `int write_view(int wfd, const pv_view *v);` |
| `write_ws` | function | `src/tab_internal.h:393` | `int write_ws(int wfd, child_state *cs);` |
| `_GNU_SOURCE` | macro | `src/tab_parent.c:6` | `#define _GNU_SOURCE` |
| `deliver_input` | function | `src/tab_parent.c:1303` | `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)` |
| `dispose_main` | function | `src/tab_parent.c:1159` | `static void *dispose_main(void *arg)` |
| `do_click_at` | function | `src/tab_parent.c:716` | `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...` |
| `do_submit` | function | `src/tab_parent.c:746` | `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)` |
| `do_ws_event` | function | `src/tab_parent.c:1442` | `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,  ...` |
| `gate_js_nav` | function | `src/tab_parent.c:439` | `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,        ...` |
| `geometry_encode` | function | `src/tab_parent.c:1244` | `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)` |
| `hist_ops_free` | function | `src/tab_parent.c:206` | `static void hist_ops_free(tab_hist_op *ops, size_t n)` |
| `is_activation_event` | function | `src/tab_parent.c:271` | `static int is_activation_event(const char *type)` |
| `job_discard` | function | `src/tab_parent.c:1268` | `static void job_discard(tab *t)` |
| `job_main` | function | `src/tab_parent.c:1321` | `static void *job_main(void *arg)` |
| `job_start` | function | `src/tab_parent.c:1360` | `static tab_status job_start(tab *t)` |
| `open_urls_free` | function | `src/tab_parent.c:280` | `static void open_urls_free(char **u, size_t n)` |
| `read_opens` | function | `src/tab_parent.c:291` | `static tab_status read_opens(tab *t, const char *page_url, int gesture,                          ...` |
| `read_scroll` | function | `src/tab_parent.c:413` | `static tab_status read_scroll(tab *t, tab_page *out)` |
| `read_ws` | function | `src/tab_parent.c:346` | `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)` |
| `tab_alive` | function | `src/tab_parent.c:1128` | `int tab_alive(const tab *t)` |
| `tab_anchor_free` | function | `src/tab_parent.c:1480` | `void tab_anchor_free(tab_anchor *a)` |
| `tab_anchor_query` | function | `src/tab_parent.c:1486` | `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,                  ...` |
| `tab_anchor_query_ex` | function | `src/tab_parent.c:1491` | `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,               ...` |
| `tab_async_busy` | function | `src/tab_parent.c:1349` | `int tab_async_busy(const tab *t)` |
| `tab_async_done` | function | `src/tab_parent.c:1353` | `int tab_async_done(const tab *t)` |
| `tab_async_fd` | function | `src/tab_parent.c:1340` | `int tab_async_fd(tab *t)` |
| `tab_async_finish` | function | `src/tab_parent.c:1413` | `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)` |
| `tab_async_join` | function | `src/tab_parent.c:21` | `static void tab_async_join(tab *t);` |
| `tab_async_sync` | function | `src/tab_parent.c:1281` | `static void tab_async_sync(tab *t)` |
| `tab_await_result` | function | `src/tab_parent.c:880` | `static tab_status tab_await_result(tab *t)` |
| `tab_await_result_inner` | function | `src/tab_parent.c:888` | `static tab_status tab_await_result_inner(tab *t)` |
| `tab_batch` | function | `src/tab_parent.c:46` | `static sqb *tab_batch(tab *t)` |
| `tab_batch_discard` | function | `src/tab_parent.c:198` | `static void tab_batch_discard(tab *t)` |
| `tab_batch_run` | function | `src/tab_parent.c:36` | `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)` |
| `tab_batch_run_stable` | function | `src/tab_parent.c:28` | `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)` |
| `tab_child_pid` | function | `src/tab_parent.c:1134` | `pid_t tab_child_pid(const tab *t)` |
| `tab_click` | function | `src/tab_parent.c:712` | `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)` |
| `tab_click_at` | function | `src/tab_parent.c:731` | `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)` |
| `tab_close` | function | `src/tab_parent.c:1138` | `void tab_close(tab *t)` |
| `tab_decode_image` | function | `src/tab_parent.c:1107` | `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)` |
| `tab_decode_image_data_url` | function | `src/tab_parent.c:1114` | `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)` |
| `tab_decode_image_op` | function | `src/tab_parent.c:1060` | `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,         ...` |
| `tab_dispatch_event` | function | `src/tab_parent.c:822` | `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,                               const ch...` |
| `tab_dispatch_mouse` | function | `src/tab_parent.c:866` | `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,                               const ch...` |
| `tab_dispose` | function | `src/tab_parent.c:1161` | `void tab_dispose(tab *t)` |
| `tab_eval` | function | `src/tab_parent.c:1019` | `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)` |
| `tab_eval_result_free` | function | `src/tab_parent.c:1205` | `void tab_eval_result_free(tab_eval_result *r)` |
| `tab_geometry_async` | function | `src/tab_parent.c:1398` | `tab_status tab_geometry_async(tab *t, const jg_table *g)` |
| `tab_geometry_send` | function | `src/tab_parent.c:1226` | `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)` |
| `tab_image_free` | function | `src/tab_parent.c:1214` | `void tab_image_free(tab_image *img)` |
| `tab_input_async` | function | `src/tab_parent.c:1383` | `tab_status tab_input_async(tab *t, iq_item *in)` |
| `tab_load` | function | `src/tab_parent.c:461` | `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)` |
| `tab_load_ex` | function | `src/tab_parent.c:488` | `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)` |
| `tab_load_full` | function | `src/tab_parent.c:492` | `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,             ...` |
| `tab_page_free` | function | `src/tab_parent.c:1169` | `void tab_page_free(tab_page *p)` |
| `tab_popstate` | function | `src/tab_parent.c:1435` | `tab_status tab_popstate(tab *t, int index, tab_page *out)` |
| `tab_read_view` | function | `src/tab_parent.c:876` | `tab_status tab_read_view(tab *t, tab_page *out)` |
| `tab_read_view_ex` | function | `src/tab_parent.c:897` | `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)` |
| `tab_serve_gl` | function | `src/tab_parent.c:146` | `static int tab_serve_gl(tab *t, int net_granted)` |
| `tab_serve_media` | function | `src/tab_parent.c:124` | `static int tab_serve_media(tab *t, int net_granted)` |
| `tab_serve_netwait` | function | `src/tab_parent.c:93` | `static int tab_serve_netwait(tab *t)` |
| `tab_serve_tag` | function | `src/tab_parent.c:187` | `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)` |
| `tab_set_cancel` | function | `src/tab_parent.c:471` | `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)` |
| `tab_set_geometry` | function | `src/tab_parent.c:1254` | `tab_status tab_set_geometry(tab *t, const jg_table *g)` |
| `tab_set_preview` | function | `src/tab_parent.c:465` | `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)` |
| `tab_set_storage` | function | `src/tab_parent.c:1467` | `void tab_set_storage(tab *t, const char *blob, size_t len)` |
| `tab_submit` | function | `src/tab_parent.c:774` | `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)` |
| `tab_submit_async` | function | `src/tab_parent.c:69` | `static int tab_submit_async(tab *t, int net_granted, int css_granted)` |
| `tab_take_preview` | function | `src/tab_parent.c:172` | `static int tab_take_preview(tab *t)` |
| `tab_tick` | function | `src/tab_parent.c:736` | `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)` |
| `tab_tick_async` | function | `src/tab_parent.c:1373` | `tab_status tab_tick_async(tab *t, int elapsed_ms)` |
| `tab_write_full` | function | `src/tab_parent.c:1231` | `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);` |
| `tab_ws_event` | function | `src/tab_parent.c:1461` | `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,        ...` |
| `wait_reply` | function | `src/tab_parent.c:476` | `static int wait_reply(tab *t)` |
| `ws_ops_free` | function | `src/tab_parent.c:337` | `static void ws_ops_free(tab_ws_op *ops, size_t n)` |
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
| `finite4` | function | `src/video_controls.c:7` | `static int finite4(double a, double b, double c, double d)` |
| `in_rect` | function | `src/video_controls.c:11` | `static int in_rect(const vcl_rect *r, double px, double py)` |
| `vcl_clamp_frac` | function | `src/video_controls.c:34` | `double vcl_clamp_frac(double f)` |
| `vcl_format_time` | function | `src/video_controls.c:99` | `size_t vcl_format_time(double seconds, char *buf, size_t cap)` |
| `vcl_hit` | function | `src/video_controls.c:39` | `vcl_hit_kind vcl_hit(const vcl_geom *g, const vcl_rect *video, double px, double py,             ...` |
| `vcl_layout` | function | `src/video_controls.c:15` | `int vcl_layout(double x, double y, double w, double h, vcl_geom *g)` |
| `vcl_position` | function | `src/video_controls.c:90` | `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total)` |
| `vcl_seg_duration` | function | `src/video_controls.c:54` | `double vcl_seg_duration(double d)` |
| `vcl_segment_at` | function | `src/video_controls.c:66` | `size_t vcl_segment_at(const hls_playlist *pl, double t, double *start)` |
| `vcl_segment_start` | function | `src/video_controls.c:82` | `double vcl_segment_start(const hls_playlist *pl, size_t idx)` |
| `vcl_total` | function | `src/video_controls.c:59` | `double vcl_total(const hls_playlist *pl)` |
| `vpk_first_video` | function | `src/video_pick.c:15` | `const char *vpk_first_video(const pv_view *v)` |
| `vpk_for_frame` | function | `src/video_pick.c:26` | `const char *vpk_for_frame(const pv_view *frame_view, const char *top_video)` |
| `WG_HDR` | macro | `src/wamr_glue.c:65` | `#define WG_HDR` |
| `configuration` | function | `src/wamr_glue.c:3` | `* configuration (WAMR_CFLAGS);` |
| `memcpy` | function | `src/wamr_glue.c:71` | `memcpy(p, &(size_t)` |
| `memcpy` | function | `src/wamr_glue.c:94` | `memcpy(q, &(size_t)` |
| `rt_of` | function | `src/wamr_glue.c:16` | `static wasm_module_inst_t rt_of(struct wasm_instance_t *inst)` |
| `wg_engine_new` | function | `src/wamr_glue.c:99` | `struct wasm_engine_t *wg_engine_new(size_t budget)` |
| `wg_free` | function | `src/wamr_glue.c:76` | `static void wg_free(void *ptr)` |
| `wg_heap_used` | function | `src/wamr_glue.c:109` | `size_t wg_heap_used(void)` |
| `wg_malloc` | function | `src/wamr_glue.c:67` | `static void *wg_malloc(unsigned int size)` |
| `wg_memory` | function | `src/wamr_glue.c:29` | `int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size)` |
| `wg_memory_grow` | function | `src/wamr_glue.c:42` | `int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta)` |
| `wg_prime_stack` | function | `src/wamr_glue.c:57` | `void wg_prime_stack(void)` |
| `wg_quiet` | function | `src/wamr_glue.c:53` | `void wg_quiet(void)` |
| `wg_realloc` | function | `src/wamr_glue.c:85` | `static void *wg_realloc(void *ptr, unsigned int size)` |
| `wg_set_budget` | function | `src/wamr_glue.c:20` | `int wg_set_budget(struct wasm_instance_t *inst, int instructions)` |
| `check` | function | `src/web_storage.c:65` | `static int check(const char *blob, size_t len, size_t *bytes_out)` |
| `find` | function | `src/web_storage.c:118` | `static wst_origin *find(const wst_db *db, const char *origin)` |
| `get_u32` | function | `src/web_storage.c:25` | `static uint32_t get_u32(const unsigned char *p)` |
| `key_cmp` | function | `src/web_storage.c:56` | `static int key_cmp(const void *a, const void *b)` |
| `key_ref` | struct | `src/web_storage.c:54` | `` |
| `put_u32` | function | `src/web_storage.c:201` | `static void put_u32(char *b, uint32_t v)` |
| `utf8_ok` | function | `src/web_storage.c:32` | `static int utf8_ok(const unsigned char *s, size_t n)` |
| `wst_db` | struct | `src/web_storage.c:20` | `` |
| `wst_decode_check` | function | `src/web_storage.c:101` | `int wst_decode_check(const char *blob, size_t len)` |
| `wst_encode` | function | `src/web_storage.c:125` | `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len)` |
| `wst_foreach` | function | `src/web_storage.c:181` | `int wst_foreach(const char *blob, size_t len,                 void (*fn)(void *ctx, const char *k...` |
| `wst_free` | function | `src/web_storage.c:109` | `void wst_free(wst_db *db)` |
| `wst_new` | function | `src/web_storage.c:105` | `wst_db *wst_new(void)` |
| `wst_origin` | struct | `src/web_storage.c:12` | `` |
| `wst_origin_bytes` | function | `src/web_storage.c:175` | `size_t wst_origin_bytes(const wst_db *db, const char *origin)` |
| `wst_pack` | function | `src/web_storage.c:206` | `int wst_pack(const char *const *keys, const size_t *klens,              const char *const *vals, ...` |
| `wst_replace` | function | `src/web_storage.c:140` | `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len)` |
| `wc_derive` | function | `src/webcaps.c:17` | `wc_caps wc_derive(wc_input in)` |
| `wc_from_flags` | function | `src/webcaps.c:45` | `wc_caps wc_from_flags(bool js, bool css, bool images)` |
| `wc_render_caps` | function | `src/webcaps.c:56` | `rdp_caps wc_render_caps(wc_caps c)` |
| `wc_safe` | function | `src/webcaps.c:12` | `wc_caps wc_safe(void)` |
| `wc_tick_quota` | function | `src/webcaps.c:63` | `int wc_tick_quota(const wc_caps *c)` |
| `candidates` | function | `src/webfont.c:7` | `* understanding just far enough to find candidates (family + first url() per * src entry + weight/style descriptors);` |
| `ci_eq_span` | function | `src/webfont.c:28` | `static int ci_eq_span(const char *s, size_t n, const char *kw)` |
| `emit` | function | `src/webfont.c:129` | `static void emit(wf_list *out, const char *family,                  const char *url, size_t ulen,...` |
| `emit_data` | function | `src/webfont.c:145` | `static void emit_data(wf_list *out, const char *family,                       const char *span, s...` |
| `emit_family_format` | function | `src/webfont.c:101` | `static void emit_family_format(wf_ref *r, const char *family, const char *format)` |
| `emit_slot` | function | `src/webfont.c:86` | `static wf_ref *emit_slot(wf_list *out)` |
| `is_ws` | function | `src/webfont.c:19` | `static int is_ws(char c)` |
| `lower_ch` | function | `src/webfont.c:23` | `static int lower_ch(char c)` |
| `lower_ch` | function | `src/webfont.c:313` | `&& lower_ch(s[k]) == 's' && k + 3 < bend                 && lower_ch(s[k + 1]) == 'r' && lower_ch...` |
| `scan_face_block` | function | `src/webfont.c:182` | `static void scan_face_block(const char *s, size_t bstart, size_t bend,                           ...` |
| `span_is_data` | function | `src/webfont.c:117` | `static int span_is_data(const char *span, size_t slen)` |
| `wf_list_free` | function | `src/webfont.c:49` | `void wf_list_free(wf_list *l)` |
| `wf_ref_move` | function | `src/webfont.c:64` | `void wf_ref_move(wf_ref *dst, wf_ref *src)` |
| `wf_scan` | function | `src/webfont.c:429` | `int wf_scan(const char *css, size_t len, wf_list *out)` |
| `wf_supported_format` | function | `src/webfont.c:74` | `int wf_supported_format(const char *fmt)` |
| `WF_DATA_URL_MAX` | macro | `src/webfont_load.c:92` | `#define WF_DATA_URL_MAX` |
| `ctype_ok` | function | `src/webfont_load.c:24` | `static int ctype_ok(const char *ct)` |
| `document_pass` | function | `src/webfont_load.c:230` | `static int document_pass(wf_fetch_fn fetch, void *fctx, const char *page_url,                    ...` |
| `fetch` | type_alias | `src/webfont_load.c:56` | `typedef struct wf_cursor { wf_fetch_fn fetch;` |
| `hash` | type_alias | `src/webfont_load.c:46` | `typedef struct wf_key { unsigned hash;` |
| `here` | function | `src/webfont_load.c:22` | `* filtered here (a "" hint may still name one);` |
| `key_find` | function | `src/webfont_load.c:67` | `static int key_find(wf_key *keys, size_t nkeys, unsigned h, int b, int i)` |
| `ref` | function | `src/webfont_load.c:168` | `* their ref (the register call copies what it keeps). */ if (!is_data) free(fbytes);` |
| `scan_inline` | function | `src/webfont_load.c:179` | `static void scan_inline(const char *html, size_t len, const char *page_url,                      ...` |
| `wf_cursor` | struct | `src/webfont_load.c:56` | `` |
| `wf_key` | struct | `src/webfont_load.c:46` | `` |
| `wf_load_document` | function | `src/webfont_load.c:265` | `int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url,                      co...` |
| `wf_prefetch_document` | function | `src/webfont_load.c:271` | `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url,                    ...` |
| `WD_MAX_NAMES` | macro | `src/wl_display.c:10` | `#define WD_MAX_NAMES` |
| `WD_NAME_MAX` | macro | `src/wl_display.c:11` | `#define WD_NAME_MAX` |
| `WD_PREFIX` | macro | `src/wl_display.c:8` | `#define WD_PREFIX` |
| `WD_PREFIX_LEN` | macro | `src/wl_display.c:9` | `#define WD_PREFIX_LEN` |
| `_POSIX_C_SOURCE` | macro | `src/wl_display.c:1` | `#define _POSIX_C_SOURCE` |
| `wd_index` | function | `src/wl_display.c:13` | `static int wd_index(const char *name, unsigned long *idx)` |
| `wd_pick` | function | `src/wl_display.c:27` | `int wd_pick(const char *const *names, size_t n, char *out, size_t cap)` |
| `wd_resolve_env` | function | `src/wl_display.c:42` | `int wd_resolve_env(void)` |
| `WLG_POLL_MS` | macro | `src/wl_guard.c:17` | `#define WLG_POLL_MS` |
| `_DEFAULT_SOURCE` | macro | `src/wl_guard.c:5` | `#define _DEFAULT_SOURCE` |
| `guard_main` | function | `src/wl_guard.c:26` | `static void *guard_main(void *arg)` |
| `wl_guard` | struct | `src/wl_guard.c:19` | `` |
| `wlg_start` | function | `src/wl_guard.c:45` | `wl_guard *wlg_start(struct wl_display *display)` |
| `wlg_stop` | function | `src/wl_guard.c:61` | `void wlg_stop(wl_guard *g)` |
| `WH_READS_PER_PUMP` | macro | `src/ws_hub.c:21` | `#define WH_READS_PER_PUMP` |
| `WH_RECV_CHUNK` | macro | `src/ws_hub.c:22` | `#define WH_RECV_CHUNK` |
| `_POSIX_C_SOURCE` | macro | `src/ws_hub.c:6` | `#define _POSIX_C_SOURCE` |
| `conn_clear` | function | `src/ws_hub.c:98` | `static void conn_clear(wh_conn *c)` |
| `dup_str` | function | `src/ws_hub.c:54` | `static char *dup_str(const char *s)` |
| `fail_conn` | function | `src/ws_hub.c:258` | `static void fail_conn(wh_conn *c, int id, wh_emit_fn emit, void *ctx)` |
| `find_id` | function | `src/ws_hub.c:104` | `static wh_conn *find_id(wh_hub *h, int id)` |
| `find_token` | function | `src/ws_hub.c:110` | `static wh_conn *find_token(wh_hub *h, uint64_t token)` |
| `job_free` | function | `src/ws_hub.c:63` | `static void job_free(wh_job *j)` |
| `job_str` | function | `src/ws_hub.c:71` | `static int job_str(wh_job *j, size_t slot, const char **field)` |
| `open_thread` | function | `src/ws_hub.c:79` | `static void *open_thread(void *arg)` |
| `used` | type_alias | `src/ws_hub.c:23` | `typedef struct wh_conn { int used;` |
| `wfd` | type_alias | `src/ws_hub.c:43` | `typedef struct wh_job { int wfd;` |
| `wh_close` | function | `src/ws_hub.c:228` | `void wh_close(wh_hub *h, int id)` |
| `wh_close_all` | function | `src/ws_hub.c:234` | `void wh_close_all(wh_hub *h)` |
| `wh_conn` | struct | `src/ws_hub.c:24` | `` |
| `wh_count` | function | `src/ws_hub.c:314` | `size_t wh_count(const wh_hub *h)` |
| `wh_free` | function | `src/ws_hub.c:129` | `void wh_free(wh_hub *h)` |
| `wh_hub` | struct | `src/ws_hub.c:35` | `` |
| `wh_job` | struct | `src/ws_hub.c:43` | `` |
| `wh_new` | function | `src/ws_hub.c:116` | `wh_hub *wh_new(void)` |
| `wh_notify_fd` | function | `src/ws_hub.c:144` | `int wh_notify_fd(const wh_hub *h)` |
| `wh_on_notify` | function | `src/ws_hub.c:192` | `void wh_on_notify(wh_hub *h, wh_emit_fn emit, void *ctx)` |
| `wh_on_readable` | function | `src/ws_hub.c:266` | `void wh_on_readable(wh_hub *h, int id, wh_emit_fn emit, void *ctx)` |
| `wh_open_async` | function | `src/ws_hub.c:148` | `int wh_open_async(wh_hub *h, int id, const char *url, const sf_config *cfg)` |
| `wh_poll_fds` | function | `src/ws_hub.c:240` | `size_t wh_poll_fds(const wh_hub *h, struct pollfd *out, int *ids, size_t cap)` |
| `wh_send` | function | `src/ws_hub.c:221` | `int wh_send(wh_hub *h, int id, const void *data, size_t len, int binary)` |
| `ZM_LADDER_N` | macro | `src/zoom.c:12` | `#define ZM_LADDER_N` |
| `zm_apply` | function | `src/zoom.c:44` | `double zm_apply(double base_px, int pct)` |
| `zm_clamp` | function | `src/zoom.c:14` | `int zm_clamp(int pct)` |
| `zm_reset` | function | `src/zoom.c:36` | `int zm_reset(void)` |
| `zm_scale` | function | `src/zoom.c:40` | `double zm_scale(int pct)` |
| `zm_zoom_in` | function | `src/zoom.c:20` | `int zm_zoom_in(int pct)` |
| `zm_zoom_out` | function | `src/zoom.c:28` | `int zm_zoom_out(int pct)` |
| `CHECK` | macro | `tests/itest_secure_fetch.c:18` | `#define CHECK(cond, msg)` |
| `always_cancel` | function | `tests/itest_secure_fetch.c:16` | `static int always_cancel(void *ctx)` |
| `main` | function | `tests/itest_secure_fetch.c:28` | `int main(void)` |
| `main` | function | `tests/test_about_page.c:61` | `int main(void)` |
| `test_canonical` | function | `tests/test_about_page.c:52` | `static void test_canonical(void **state)` |
| `test_names_and_aliases` | function | `tests/test_about_page.c:10` | `static void test_names_and_aliases(void **state)` |
| `test_query_and_fragment` | function | `tests/test_about_page.c:35` | `static void test_query_and_fragment(void **state)` |
| `test_rejects_loose_names` | function | `tests/test_about_page.c:21` | `static void test_rejects_loose_names(void **state)` |
| `attr` | function | `tests/test_anchor.c:33` | `static const char *attr(const fixture *f, dom_node_id n, const char *name)` |
| `fixture` | struct | `tests/test_anchor.c:15` | `` |
| `load` | function | `tests/test_anchor.c:17` | `static int load(fixture *f, const char *html)` |
| `main` | function | `tests/test_anchor.c:222` | `int main(void)` |
| `tag` | function | `tests/test_anchor.c:29` | `static const char *tag(const fixture *f, dom_node_id n)` |
| `test_collect_subtree_then_following` | function | `tests/test_anchor.c:134` | `static void test_collect_subtree_then_following(void **state)` |
| `test_percent_decode` | function | `tests/test_anchor.c:37` | `static void test_percent_decode(void **state)` |
| `test_resolve_decoded` | function | `tests/test_anchor.c:97` | `static void test_resolve_decoded(void **state)` |
| `test_resolve_id_then_name` | function | `tests/test_anchor.c:54` | `static void test_resolve_id_then_name(void **state)` |
| `test_resolve_name_only_on_a` | function | `tests/test_anchor.c:71` | `static void test_resolve_name_only_on_a(void **state)` |
| `test_resolve_rejects_detached_and_bad_args` | function | `tests/test_anchor.c:112` | `static void test_resolve_rejects_detached_and_bad_args(void **state)` |
| `test_resolve_top_and_empty` | function | `tests/test_anchor.c:80` | `static void test_resolve_top_and_empty(void **state)` |
| `test_scroll_for` | function | `tests/test_anchor.c:212` | `static void test_scroll_for(void **state)` |
| `test_target_box` | function | `tests/test_anchor.c:163` | `static void test_target_box(void **state)` |
| `test_target_top` | function | `tests/test_anchor.c:186` | `static void test_target_top(void **state)` |
| `unload` | function | `tests/test_anchor.c:24` | `static void unload(fixture *f)` |
| `main` | function | `tests/test_anti_fp.c:197` | `int main(void)` |
| `test_boolean_props` | function | `tests/test_anti_fp.c:74` | `static void test_boolean_props(void **state)` |
| `test_bucket_screen` | function | `tests/test_anti_fp.c:83` | `static void test_bucket_screen(void **state)` |
| `test_coarsen_time` | function | `tests/test_anti_fp.c:18` | `static void test_coarsen_time(void **state)` |
| `test_identity_is_fixed` | function | `tests/test_anti_fp.c:34` | `static void test_identity_is_fixed(void **state)` |
| `test_legacy_identity_fixed` | function | `tests/test_anti_fp.c:61` | `static void test_legacy_identity_fixed(void **state)` |
| `test_origin_key_deterministic` | function | `tests/test_anti_fp.c:146` | `static void test_origin_key_deterministic(void **state)` |
| `test_origin_key_empty_namespace` | function | `tests/test_anti_fp.c:171` | `static void test_origin_key_empty_namespace(void **state)` |
| `test_origin_key_per_session` | function | `tests/test_anti_fp.c:165` | `static void test_origin_key_per_session(void **state)` |
| `test_origin_key_per_site` | function | `tests/test_anti_fp.c:153` | `static void test_origin_key_per_site(void **state)` |
| `test_origin_key_unlinks_readback` | function | `tests/test_anti_fp.c:183` | `static void test_origin_key_unlinks_readback(void **state)` |
| `test_perturb_bounded_lsb` | function | `tests/test_anti_fp.c:111` | `static void test_perturb_bounded_lsb(void **state)` |
| `test_perturb_deterministic` | function | `tests/test_anti_fp.c:101` | `static void test_perturb_deterministic(void **state)` |
| `test_perturb_key_sensitive` | function | `tests/test_anti_fp.c:126` | `static void test_perturb_key_sensitive(void **state)` |
| `test_perturb_safe_edges` | function | `tests/test_anti_fp.c:136` | `static void test_perturb_safe_edges(void **state)` |
| `cx` | function | `tests/test_app_menu.c:11` | `static double cx(am_rect r)` |
| `cy` | function | `tests/test_app_menu.c:12` | `static double cy(am_rect r)` |
| `main` | function | `tests/test_app_menu.c:122` | `int main(void)` |
| `test_hit_matches_geometry` | function | `tests/test_app_menu.c:62` | `static void test_hit_matches_geometry(void **state)` |
| `test_keyboard_step_skips_separators` | function | `tests/test_app_menu.c:105` | `static void test_keyboard_step_skips_separators(void **state)` |
| `test_layout_right_aligned_and_stacked` | function | `tests/test_app_menu.c:37` | `static void test_layout_right_aligned_and_stacked(void **state)` |
| `test_model_is_firefox_like` | function | `tests/test_app_menu.c:14` | `static void test_model_is_firefox_like(void **state)` |
| `test_short_window_compresses_inside_panel` | function | `tests/test_app_menu.c:90` | `static void test_short_window_compresses_inside_panel(void **state)` |
| `dbl_eq` | function | `tests/test_block_flow.c:21` | `static int dbl_eq(double a, double b)` |
| `main` | function | `tests/test_block_flow.c:105` | `int main(void)` |
| `test_collapse_n_edges` | function | `tests/test_block_flow.c:84` | `static void test_collapse_n_edges(void **state)` |
| `test_collapse_n_matches_binary` | function | `tests/test_block_flow.c:70` | `static void test_collapse_n_matches_binary(void **state)` |
| `test_margins_adjoin` | function | `tests/test_block_flow.c:95` | `static void test_margins_adjoin(void **state)` |
| `test_non_finite_is_absent` | function | `tests/test_block_flow.c:59` | `static void test_non_finite_is_absent(void **state)` |
| `test_two_negative_take_the_most_negative` | function | `tests/test_block_flow.c:50` | `static void test_two_negative_take_the_most_negative(void **state)` |
| `test_two_positive_collapse_to_max` | function | `tests/test_block_flow.c:29` | `static void test_two_positive_collapse_to_max(void **state)` |
| `main` | function | `tests/test_box_blur.c:181` | `int main(void)` |
| `mass` | function | `tests/test_box_blur.c:11` | `static long mass(const unsigned char *b, int n)` |
| `put_px` | function | `tests/test_box_blur.c:80` | `static void put_px(unsigned char *d, int stride, int x, int y, unsigned char a)` |
| `ref_blur` | function | `tests/test_box_blur.c:147` | `static void ref_blur(unsigned char *buf, int w, int h, int stride, double sigma)` |
| `ref_line` | function | `tests/test_box_blur.c:134` | `static void ref_line(unsigned char *p, int n, int step, int bw, unsigned char *tmp)` |
| `rng_next` | function | `tests/test_box_blur.c:159` | `static unsigned rng_next(unsigned *s)` |
| `test_blur_matches_reference_byte_for_byte` | function | `tests/test_box_blur.c:161` | `static void test_blur_matches_reference_byte_for_byte(void **state)` |
| `test_box_sizes` | function | `tests/test_box_blur.c:17` | `static void test_box_sizes(void **state)` |
| `test_impulse_conserves_mass_and_is_symmetric` | function | `tests/test_box_blur.c:34` | `static void test_impulse_conserves_mass_and_is_symmetric(void **state)` |
| `test_ink_rect_covers_every_pixel_the_blur_can_touch` | function | `tests/test_box_blur.c:112` | `static void test_ink_rect_covers_every_pixel_the_blur_can_touch(void **state)` |
| `test_ink_rect_empty_surface_has_no_ink` | function | `tests/test_box_blur.c:85` | `static void test_ink_rect_empty_surface_has_no_ink(void **state)` |
| `test_ink_rect_grows_by_the_blur_reach_and_clamps` | function | `tests/test_box_blur.c:93` | `static void test_ink_rect_grows_by_the_blur_reach_and_clamps(void **state)` |

Next: [SYMBOLS_p17.md](SYMBOLS_p17.md)
