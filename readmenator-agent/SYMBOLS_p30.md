# Symbols (page 30 of 42)
Previous: [SYMBOLS_p29.md](SYMBOLS_p29.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `tab_worker_run` | function | `src/tab_internal.h:577` | `void tab_worker_run(int rfd, int wfd);` |
| `tab_write_full` | function | `src/tab_internal.h:464` | `int tab_write_full(int fd, const void *buf, size_t n);` |
| `tab_write_reply` | function | `src/tab_internal.h:590` | `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...` |
| `tl_rbuf` | variable | `src/tab_internal.h:461` | `extern _Thread_local tab_iobuf tl_rbuf;` |
| `tl_wbuf` | variable | `src/tab_internal.h:462` | `extern _Thread_local tab_iobuf tl_wbuf;` |
| `unchanged` | function | `src/tab_internal.h:291` | `* is unchanged (spec/sheet_cache.md);` |
| `write_console` | function | `src/tab_internal.h:530` | `int write_console(int wfd, const fb_buffer *log);` |
| `write_field` | function | `src/tab_internal.h:582` | `int write_field(int fd, const char *s);` |
| `write_history` | function | `src/tab_internal.h:565` | `int write_history(int wfd, child_state *cs);` |
| `write_op` | function | `src/tab_internal.h:585` | `int write_op(tab *t, uint8_t op);` |
| `write_opens` | function | `src/tab_internal.h:574` | `int write_opens(int wfd, child_state *cs);` |
| `write_scroll` | function | `src/tab_internal.h:567` | `int write_scroll(int wfd, child_state *cs);` |
| `write_storage` | function | `src/tab_internal.h:573` | `int write_storage(int wfd, child_state *cs);` |
| `write_view` | function | `src/tab_internal.h:529` | `int write_view(int wfd, const pv_view *v);` |
| `write_ws` | function | `src/tab_internal.h:572` | `int write_ws(int wfd, child_state *cs);` |
| `_GNU_SOURCE` | macro | `src/tab_parent.c:6` | `#define _GNU_SOURCE` |
| `debug_send` | function | `src/tab_parent.c:279` | `static int debug_send(tab *t, int on, const char *text, size_t n)` |
| `deliver_input` | function | `src/tab_parent.c:1507` | `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)` |
| `dispose_main` | function | `src/tab_parent.c:1354` | `static void *dispose_main(void *arg)` |
| `do_click_at` | function | `src/tab_parent.c:896` | `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...` |
| `do_submit` | function | `src/tab_parent.c:926` | `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)` |
| `do_ws_event` | function | `src/tab_parent.c:1646` | `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,  ...` |
| `fd_read_io` | function | `src/tab_parent.c:220` | `static int fd_read_io(void *c, void *buf, size_t n)` |
| `gate_js_nav` | function | `src/tab_parent.c:612` | `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,        ...` |
| `geometry_encode` | function | `src/tab_parent.c:1440` | `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)` |
| `hist_ops_free` | function | `src/tab_parent.c:366` | `static void hist_ops_free(tab_hist_op *ops, size_t n)` |
| `is_activation_event` | function | `src/tab_parent.c:431` | `static int is_activation_event(const char *type)` |
| `job_discard` | function | `src/tab_parent.c:1464` | `static void job_discard(tab *t)` |
| `job_join` | function | `src/tab_parent.c:1476` | `static void job_join(tab *t)` |
| `job_main` | function | `src/tab_parent.c:1525` | `static void *job_main(void *arg)` |
| `job_start` | function | `src/tab_parent.c:1564` | `static tab_status job_start(tab *t)` |
| `open_urls_free` | function | `src/tab_parent.c:440` | `static void open_urls_free(char **u, size_t n)` |
| `read_opens` | function | `src/tab_parent.c:451` | `static tab_status read_opens(tab *t, const char *page_url, int gesture,                          ...` |
| `read_scroll` | function | `src/tab_parent.c:582` | `static tab_status read_scroll(tab *t, tab_page *out)` |
| `read_ws` | function | `src/tab_parent.c:508` | `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)` |
| `stored_free` | function | `src/tab_parent.c:553` | `static void stored_free(tab_stored *s)` |
| `tab_alive` | function | `src/tab_parent.c:1312` | `int tab_alive(const tab *t)` |
| `tab_anchor_free` | function | `src/tab_parent.c:1686` | `void tab_anchor_free(tab_anchor *a)` |
| `tab_anchor_query` | function | `src/tab_parent.c:1692` | `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,                  ...` |
| `tab_anchor_query_ex` | function | `src/tab_parent.c:1697` | `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,               ...` |
| `tab_async_busy` | function | `src/tab_parent.c:1553` | `int tab_async_busy(const tab *t)` |
| `tab_async_done` | function | `src/tab_parent.c:1557` | `int tab_async_done(const tab *t)` |
| `tab_async_fd` | function | `src/tab_parent.c:1544` | `int tab_async_fd(tab *t)` |
| `tab_async_finish` | function | `src/tab_parent.c:1617` | `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)` |
| `tab_async_join` | function | `src/tab_parent.c:24` | `static void tab_async_join(tab *t);` |
| `tab_async_sync` | function | `src/tab_parent.c:1485` | `static void tab_async_sync(tab *t)` |
| `tab_await_result` | function | `src/tab_parent.c:1060` | `static tab_status tab_await_result(tab *t)` |
| `tab_await_result_inner` | function | `src/tab_parent.c:1069` | `static tab_status tab_await_result_inner(tab *t)` |
| `tab_batch` | function | `src/tab_parent.c:49` | `static sqb *tab_batch(tab *t)` |
| `tab_batch_discard` | function | `src/tab_parent.c:358` | `static void tab_batch_discard(tab *t)` |
| `tab_batch_run` | function | `src/tab_parent.c:39` | `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)` |
| `tab_batch_run_stable` | function | `src/tab_parent.c:31` | `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)` |
| `tab_child_pid` | function | `src/tab_parent.c:1318` | `pid_t tab_child_pid(const tab *t)` |
| `tab_click` | function | `src/tab_parent.c:892` | `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)` |
| `tab_click_at` | function | `src/tab_parent.c:911` | `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)` |
| `tab_close` | function | `src/tab_parent.c:1328` | `void tab_close(tab *t)` |
| `tab_debug_must_go` | function | `src/tab_parent.c:275` | `int tab_debug_must_go(tab *t)` |
| `tab_decode_image` | function | `src/tab_parent.c:1291` | `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)` |
| `tab_decode_image_data_url` | function | `src/tab_parent.c:1298` | `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)` |
| `tab_decode_image_op` | function | `src/tab_parent.c:1242` | `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,         ...` |
| `tab_dispatch_event` | function | `src/tab_parent.c:1002` | `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,                               const ch...` |
| `tab_dispatch_mouse` | function | `src/tab_parent.c:1046` | `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,                               const ch...` |
| `tab_dispose` | function | `src/tab_parent.c:1356` | `void tab_dispose(tab *t)` |
| `tab_eval` | function | `src/tab_parent.c:1200` | `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)` |
| `tab_eval_result_free` | function | `src/tab_parent.c:1401` | `void tab_eval_result_free(tab_eval_result *r)` |
| `tab_geometry_async` | function | `src/tab_parent.c:1602` | `tab_status tab_geometry_async(tab *t, const jg_table *g)` |
| `tab_geometry_send` | function | `src/tab_parent.c:1422` | `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)` |
| `tab_grant_file` | function | `src/tab_parent.c:1322` | `size_t tab_grant_file(tab *t, const char *path, char *out, size_t cap)` |
| `tab_image_free` | function | `src/tab_parent.c:1410` | `void tab_image_free(tab_image *img)` |
| `tab_input_async` | function | `src/tab_parent.c:1587` | `tab_status tab_input_async(tab *t, iq_item *in)` |
| `tab_load` | function | `src/tab_parent.c:634` | `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)` |
| `tab_load_ex` | function | `src/tab_parent.c:661` | `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)` |
| `tab_load_full` | function | `src/tab_parent.c:677` | `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,             ...` |
| `tab_page_drop_opens` | function | `src/tab_parent.c:1364` | `void tab_page_drop_opens(tab_page *p)` |
| `tab_page_free` | function | `src/tab_parent.c:1371` | `void tab_page_free(tab_page *p)` |
| `tab_popstate` | function | `src/tab_parent.c:1639` | `tab_status tab_popstate(tab *t, int index, tab_page *out)` |
| `tab_read_view` | function | `src/tab_parent.c:1056` | `tab_status tab_read_view(tab *t, tab_page *out)` |
| `tab_read_view_ex` | function | `src/tab_parent.c:1078` | `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)` |
| `tab_resize` | function | `src/tab_parent.c:294` | `tab_status tab_resize(tab *t, int w, int h)` |
| `tab_serve_cookie` | function | `src/tab_parent.c:236` | `static int tab_serve_cookie(tab *t, int net_granted)` |
| `tab_serve_gl` | function | `src/tab_parent.c:194` | `static int tab_serve_gl(tab *t, int net_granted)` |
| `tab_serve_layout` | function | `src/tab_parent.c:175` | `static int tab_serve_layout(tab *t, int net_granted)` |
| `tab_serve_media` | function | `src/tab_parent.c:130` | `static int tab_serve_media(tab *t, int net_granted, int sound)` |
| `tab_serve_mse` | function | `src/tab_parent.c:223` | `static int tab_serve_mse(tab *t, int net_granted)` |
| `tab_serve_netwait` | function | `src/tab_parent.c:99` | `static int tab_serve_netwait(tab *t)` |
| `tab_serve_pause` | function | `src/tab_parent.c:253` | `static int tab_serve_pause(tab *t)` |
| `tab_serve_tag` | function | `src/tab_parent.c:340` | `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)` |
| `tab_serve_text` | function | `src/tab_parent.c:155` | `static int tab_serve_text(tab *t, int net_granted)` |
| `tab_set_breaks` | function | `src/tab_parent.c:285` | `tab_status tab_set_breaks(tab *t, const char *text, size_t n)` |
| `tab_set_cancel` | function | `src/tab_parent.c:644` | `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)` |
| `tab_set_debugger` | function | `src/tab_parent.c:268` | `void tab_set_debugger(tab *t, tab_pause_fn pause, tab_poke_fn poke, void *ctx)` |
| `tab_set_geometry` | function | `src/tab_parent.c:1450` | `tab_status tab_set_geometry(tab *t, const jg_table *g)` |
| `tab_set_preview` | function | `src/tab_parent.c:638` | `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)` |
| `tab_set_storage` | function | `src/tab_parent.c:1673` | `void tab_set_storage(tab *t, wst_area area, const char *blob, size_t len)` |
| `tab_submit` | function | `src/tab_parent.c:954` | `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)` |
| `tab_submit_async` | function | `src/tab_parent.c:72` | `static int tab_submit_async(tab *t, int net_granted, int css_granted)` |
| `tab_take_preview` | function | `src/tab_parent.c:307` | `static int tab_take_preview(tab *t)` |
| `tab_tick` | function | `src/tab_parent.c:916` | `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)` |
| `tab_tick_async` | function | `src/tab_parent.c:1577` | `tab_status tab_tick_async(tab *t, int elapsed_ms)` |
| `tab_write_full` | function | `src/tab_parent.c:1427` | `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);` |
| `tab_ws_event` | function | `src/tab_parent.c:1667` | `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,        ...` |
| `wait_reply` | function | `src/tab_parent.c:649` | `static int wait_reply(tab *t)` |
| `write_seeds` | function | `src/tab_parent.c:667` | `static int write_seeds(tab *t, int trusted)` |
| `ws_ops_free` | function | `src/tab_parent.c:499` | `static void ws_ops_free(tab_ws_op *ops, size_t n)` |
| `_GNU_SOURCE` | macro | `src/tab_view_in.c:6` | `#define _GNU_SOURCE` |
| `clip_pm_ok` | function | `src/tab_view_in.c:13` | `static int clip_pm_ok(int32_t v)` |
| `column` | function | `src/tab_view_in.c:313` | `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...` |
| `layout` | function | `src/tab_view_in.c:302` | `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....` |
| `rad_len_ok` | function | `src/tab_view_in.c:19` | `static int rad_len_ok(int32_t v, int dflt)` |
| `read_links` | function | `src/tab_view_in.c:48` | `static int read_links(int fd, pv_links *l)` |
| `read_motion` | function | `src/tab_view_in.c:31` | `static int read_motion(int fd, cmo_table *t)` |
| `read_view` | function | `src/tab_view_in.c:78` | `int read_view(int fd, pv_view **out)` |
| `read_view_raw` | function | `src/tab_view_in.c:91` | `static int read_view_raw(int fd, pv_view **out)` |
| `tests` | function | `src/tab_view_in.c:166` | `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...` |
| `_GNU_SOURCE` | macro | `src/tab_view_out.c:5` | `#define _GNU_SOURCE` |
| `write_links` | function | `src/tab_view_out.c:9` | `static int write_links(int wfd, const pv_links *l)` |
| `write_motion` | function | `src/tab_view_out.c:25` | `static int write_motion(int wfd, const cmo_table *t)` |
| `write_view` | function | `src/tab_view_out.c:36` | `int write_view(int wfd, const pv_view *v)` |
| `write_view_raw` | function | `src/tab_view_out.c:48` | `static int write_view_raw(int wfd, const pv_view *v)` |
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
| `TSH_BLANK_GLYPH` | macro | `src/text_shape.c:945` | `#define TSH_BLANK_GLYPH` |
| `TSH_CACHE_SLOTS` | macro | `src/text_shape.c:39` | `#define TSH_CACHE_SLOTS` |
| `TSH_FB_BLOCKS` | macro | `src/text_shape.c:1015` | `#define TSH_FB_BLOCKS` |
| `TSH_FB_CP_SLOTS` | macro | `src/text_shape.c:1033` | `#define TSH_FB_CP_SLOTS` |
| `TSH_FB_SLOTS` | macro | `src/text_shape.c:1014` | `#define TSH_FB_SLOTS` |
| `TSH_MAX_FONT_BYTES` | macro | `src/text_shape.c:35` | `#define TSH_MAX_FONT_BYTES` |
| `TSH_MAX_RUNS` | macro | `src/text_shape.c:1272` | `#define TSH_MAX_RUNS` |
| `TSH_MEASURE_SLOTS` | macro | `src/text_shape.c:1351` | `#define TSH_MEASURE_SLOTS` |
| `TSH_MEASURE_TEXT_MAX` | macro | `src/text_shape.c:1352` | `#define TSH_MEASURE_TEXT_MAX` |
| `TSH_OBLIQUE_SKEW` | macro | `src/text_shape.c:258` | `#define TSH_OBLIQUE_SKEW` |
| `TSH_SUBS_MAX` | macro | `src/text_shape.c:730` | `#define TSH_SUBS_MAX` |
| `TSH_VAR_AXES_MAX` | macro | `src/text_shape.c:407` | `#define TSH_VAR_AXES_MAX` |
| `TSH_WEB_SLOTS` | macro | `src/text_shape.c:352` | `#define TSH_WEB_SLOTS` |
| `TSH_WGHT_BOLD` | macro | `src/text_shape.c:406` | `#define TSH_WGHT_BOLD` |
| `TSH_WGHT_REGULAR` | macro | `src/text_shape.c:405` | `#define TSH_WGHT_REGULAR` |
| `TSH_WGHT_SEMIBOLD` | macro | `src/text_shape.c:42` | `#define TSH_WGHT_SEMIBOLD` |
| `_DEFAULT_SOURCE` | macro | `src/text_shape.c:14` | `#define _DEFAULT_SOURCE` |
| `_POSIX_C_SOURCE` | macro | `src/text_shape.c:12` | `#define _POSIX_C_SOURCE` |
| `ascii_ieq` | function | `src/text_shape.c:661` | `static int ascii_ieq(const char *a, const char *b)` |
| `backend_init` | function | `src/text_shape.c:131` | `static int backend_init(void)` |
| `blob` | function | `src/text_shape.c:466` | `* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare...` |
| `cairo_owning` | function | `src/text_shape.c:182` | `static cairo_font_face_t *cairo_owning(FT_Face ft, unsigned char *bytes)` |
| `characters` | function | `src/text_shape.c:269` | `* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e...` |
| `cjk_family` | function | `src/text_shape.c:1105` | `static const char *cjk_family(unsigned cp)` |
| `cover_cp` | function | `src/text_shape.c:1218` | `static int cover_cp(unsigned cp, void *vctx)` |
| `emoji_by_default` | function | `src/text_shape.c:962` | `static int emoji_by_default(unsigned cp)` |
| `emoji_entry` | function | `src/text_shape.c:1177` | `static tsh_entry *emoji_entry(void)` |
| `entry_apply_size` | function | `src/text_shape.c:78` | `static void entry_apply_size(tsh_entry *e, double px)` |
| `entry_describe` | function | `src/text_shape.c:217` | `static void entry_describe(tsh_entry *e)` |
| `entry_face` | function | `src/text_shape.c:239` | `static cairo_font_face_t *entry_face(tsh_entry *e, int faux)` |
| `entry_free` | function | `src/text_shape.c:649` | `static void entry_free(tsh_entry *e)` |
| `entry_has` | function | `src/text_shape.c:1205` | `static int entry_has(tsh_entry *e, unsigned cp)` |
| `entry_opsz_for` | function | `src/text_shape.c:69` | `static int entry_opsz_for(const tsh_entry *e, double px)` |
| `entry_synth` | function | `src/text_shape.c:227` | `static int entry_synth(const tsh_entry *e, int bold, int italic)` |
| `face` | type_alias | `src/text_shape.c:166` | `typedef struct ft_owned { FT_Face face;` |
| `fb_clear` | function | `src/text_shape.c:1042` | `static void fb_clear(void)` |
| `fb_entry` | function | `src/text_shape.c:1086` | `static tsh_entry *fb_entry(unsigned cp, int bold)` |
| `fb_entry_uncached` | function | `src/text_shape.c:1137` | `static tsh_entry *fb_entry_uncached(unsigned cp, int bold)` |
| `fb_load` | function | `src/text_shape.c:1115` | `static size_t fb_load(FcPattern *match, int bold)` |
| `fb_match_covering` | function | `src/text_shape.c:1062` | `static FcPattern *fb_match_covering(FcPattern *pat, unsigned cp)` |
| `fc_installed` | function | `src/text_shape.c:716` | `static int fc_installed(const char *name, void *ctx)` |
| `fc_resolve` | function | `src/text_shape.c:759` | `static int fc_resolve(const char *name, char *out, size_t cap, void *ctx)` |
| `file` | type_alias | `src/text_shape.c:1016` | `typedef struct tsh_fb { char file[512];` |
| `ft` | type_alias | `src/text_shape.c:119` | `typedef struct ft_lib { FT_Library ft;` |
| `ft_lib` | struct | `src/text_shape.c:119` | `` |
| `ft_owned` | struct | `src/text_shape.c:167` | `` |
| `ft_owned_free` | function | `src/text_shape.c:173` | `static void ft_owned_free(void *p)` |
| `generic_name` | function | `src/text_shape.c:105` | `static const char *generic_name(int family)` |
| `get_entry` | function | `src/text_shape.c:336` | `static tsh_entry *get_entry(int family, int bold, int italic)` |
| `get_entry_ex` | function | `src/text_shape.c:862` | `static tsh_entry *get_entry_ex(const tsh_font *f)` |
| `instance_weight` | function | `src/text_shape.c:203` | `static int instance_weight(FT_Face ft)` |
| `is_private_use` | function | `src/text_shape.c:948` | `static int is_private_use(unsigned cp)` |
| `key_weight` | function | `src/text_shape.c:500` | `static double key_weight(int bold)` |
| `lfam_index` | function | `src/text_shape.c:815` | `static int lfam_index(const char *fam)` |
| `lib_unref` | function | `src/text_shape.c:125` | `static void lib_unref(ft_lib *l)` |
| `load_entry` | function | `src/text_shape.c:332` | `static int load_entry(tsh_entry *e, int family, int bold, int italic)` |
| `load_entry_file` | function | `src/text_shape.c:302` | `static int load_entry_file(tsh_entry *e, const char *path, int index)` |
| `load_entry_named` | function | `src/text_shape.c:272` | `static int load_entry_named(tsh_entry *e, const char *fam, int bold, int italic)` |
| `loaded` | type_alias | `src/text_shape.c:43` | `typedef struct tsh_entry { int loaded;` |
| `local_clear` | function | `src/text_shape.c:804` | `static void local_clear(void)` |
| `local_entry` | function | `src/text_shape.c:842` | `static tsh_entry *local_entry(int handle, int bold, int italic)` |
| `name` | type_alias | `src/text_shape.c:787` | `typedef struct tsh_lfam { char name[TSH_FAMILY_MAX];` |
| `next_gen` | function | `src/text_shape.c:373` | `static unsigned next_gen(void)` |
| `read_font_file` | function | `src/text_shape.c:151` | `static unsigned char *read_font_file(const char *path, long *out_n)` |
| `rides_previous` | function | `src/text_shape.c:953` | `static int rides_previous(unsigned cp)` |
| `set_run_font` | function | `src/text_shape.c:260` | `static void set_run_font(cairo_t *cr, tsh_entry *e, int how, double px)` |
| `shape_entry` | function | `src/text_shape.c:1239` | `static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,             ...` |
| `shape_runs` | function | `src/text_shape.c:1276` | `static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,                ...` |
| `slice` | function | `src/text_shape.c:389` | `* woff2 slice (spec/webfont.md);` |
| `synth_base_free` | function | `src/text_shape.c:235` | `static void synth_base_free(void *p)` |
| `synth_bold_advance` | function | `src/text_shape.c:233` | `static double synth_bold_advance(double px)` |
| `tsh_cover_ctx` | struct | `src/text_shape.c:1198` | `` |
| `tsh_draw` | function | `src/text_shape.c:1403` | `tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,                     double x, doub...` |
| `tsh_entry` | struct | `src/text_shape.c:44` | `` |
| `tsh_face` | function | `src/text_shape.c:1410` | `cairo_font_face_t *tsh_face(const tsh_font *f)` |
| `tsh_face_generation` | function | `src/text_shape.c:503` | `unsigned tsh_face_generation(void)` |
| `tsh_family_is_generic` | function | `src/text_shape.c:670` | `int tsh_family_is_generic(const char *name)` |
| `tsh_fb` | struct | `src/text_shape.c:1017` | `` |
| `tsh_fb_cp` | struct | `src/text_shape.c:1034` | `` |
| `tsh_forget_text` | function | `src/text_shape.c:1416` | `void tsh_forget_text(void)` |
| `tsh_lfam` | struct | `src/text_shape.c:788` | `` |
| `tsh_llist` | struct | `src/text_shape.c:794` | `` |
| `tsh_local_handle` | function | `src/text_shape.c:823` | `int tsh_local_handle(const char *list)` |
| `tsh_measure` | function | `src/text_shape.c:1363` | `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)` |
| `tsh_measure_slot` | struct | `src/text_shape.c:1353` | `` |
| `tsh_pick_family` | function | `src/text_shape.c:703` | `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,         ...` |
| `tsh_pick_from_list` | function | `src/text_shape.c:682` | `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,                   ...` |
| `tsh_ready` | function | `src/text_shape.c:874` | `int tsh_ready(void)` |
| `tsh_segment` | function | `src/text_shape.c:977` | `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,                 tsh_...` |
| `tsh_shape` | function | `src/text_shape.c:879` | `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,                 ...` |
| `tsh_shutdown` | function | `src/text_shape.c:1418` | `void tsh_shutdown(void)` |
| `tsh_web` | struct | `src/text_shape.c:354` | `` |
| `tsh_webfont_clear` | function | `src/text_shape.c:571` | `void tsh_webfont_clear(void)` |
| `tsh_webfont_register` | function | `src/text_shape.c:507` | `int tsh_webfont_register(const char *name, const unsigned char *bytes, size_t nbytes, int bold, i...` |
| `tsh_webfont_register_weight` | function | `src/text_shape.c:511` | `int tsh_webfont_register_weight(const char *name, const unsigned char *bytes, size_t nbytes,     ...` |
| `tsh_webset` | struct | `src/text_shape.c:363` | `` |
| `tsh_webset_free` | function | `src/text_shape.c:589` | `void tsh_webset_free(tsh_webset *s)` |
| `tsh_webset_new` | function | `src/text_shape.c:577` | `tsh_webset *tsh_webset_new(void)` |
| `tsh_webset_use` | function | `src/text_shape.c:583` | `tsh_webset *tsh_webset_use(tsh_webset *s)` |
| `used` | type_alias | `src/text_shape.c:353` | `typedef struct tsh_web { int used;` |
| `utf8_next` | function | `src/text_shape.c:929` | `static unsigned utf8_next(const char *s, size_t n, size_t *len)` |
| `web_entry_free` | function | `src/text_shape.c:379` | `static void web_entry_free(tsh_web *w)` |
| `web_find` | function | `src/text_shape.c:640` | `static tsh_entry *web_find(unsigned h, int bold, int italic)` |
| `web_magic_ok` | function | `src/text_shape.c:390` | `static int web_magic_ok(const unsigned char *b, size_t n)` |
| `web_make_entry` | function | `src/text_shape.c:447` | `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, double weight,...` |
| `web_slot` | function | `src/text_shape.c:597` | `static tsh_entry *web_slot(unsigned h, int bold, int italic)` |
| `web_weighted` | function | `src/text_shape.c:611` | `static tsh_entry *web_weighted(unsigned face, int bold, int italic)` |
| `changed` | function | `src/textfield.c:63` | `static void changed(tf_field *f)` |
| `char_class` | enum | `src/textfield.c:203` | `` |
| `class_of` | function | `src/textfield.c:205` | `static char_class class_of(char ch)` |
| `edit_kind` | enum | `src/textfield.c:14` | `` |
| `erase` | function | `src/textfield.c:172` | `static void erase(tf_field *f, int dir)` |
| `history_free` | function | `src/textfield.c:45` | `static void history_free(struct tf_history *h)` |
| `place` | function | `src/textfield.c:184` | `static void place(tf_field *f, size_t pos, int extend)` |
| `remember` | function | `src/textfield.c:53` | `static void remember(tf_field *f, edit_kind kind)` |
| `reserve` | function | `src/textfield.c:89` | `static int reserve(tf_field *f, size_t len)` |
| `snap` | struct | `src/textfield.c:9` | `` |
| `splice` | function | `src/textfield.c:126` | `static tf_status splice(tf_field *f, size_t from, size_t to, const char *s, size_t n, edit_kind k...` |
| `stack` | struct | `src/textfield.c:12` | `` |
| `stack_clear` | function | `src/textfield.c:34` | `static void stack_clear(stack *k)` |
| `stack_drop_oldest` | function | `src/textfield.c:27` | `static void stack_drop_oldest(stack *k)` |
| `stack_push` | function | `src/textfield.c:36` | `static void stack_push(stack *k, const tf_field *f)` |
| `tf_backspace` | function | `src/textfield.c:181` | `void tf_backspace(tf_field *f)` |
| `tf_clear` | function | `src/textfield.c:116` | `void tf_clear(tf_field *f)` |
| `tf_cursor` | function | `src/textfield.c:286` | `size_t tf_cursor(const tf_field *f)` |
| `tf_delete` | function | `src/textfield.c:182` | `void tf_delete(tf_field *f)` |
| `tf_edge` | function | `src/textfield.c:226` | `void tf_edge(tf_field *f, int dir, int extend)` |
| `tf_end` | function | `src/textfield.c:243` | `void tf_end(tf_field *f)` |
| `tf_free` | function | `src/textfield.c:70` | `void tf_free(tf_field *f)` |
| `tf_history` | struct | `src/textfield.c:16` | `` |
| `tf_home` | function | `src/textfield.c:242` | `void tf_home(tf_field *f)` |
| `tf_init` | function | `src/textfield.c:68` | `void tf_init(tf_field *f)` |
| `tf_insert` | function | `src/textfield.c:141` | `tf_status tf_insert(tf_field *f, char c)` |
| `tf_insert_text` | function | `src/textfield.c:148` | `tf_status tf_insert_text(tf_field *f, const char *s, size_t n)` |
| `tf_len` | function | `src/textfield.c:285` | `size_t tf_len(const tf_field *f)` |
| `tf_move` | function | `src/textfield.c:201` | `void tf_move(tf_field *f, long delta)` |
| `tf_pick_word` | function | `src/textfield.c:251` | `void tf_pick_word(tf_field *f, size_t pos)` |
| `tf_redo` | function | `src/textfield.c:282` | `int tf_redo(tf_field *f)` |
| `tf_select_all` | function | `src/textfield.c:245` | `void tf_select_all(tf_field *f)` |
| `tf_selection` | function | `src/textfield.c:118` | `int tf_selection(const tf_field *f, size_t *a, size_t *b)` |
| `tf_set` | function | `src/textfield.c:102` | `tf_status tf_set(tf_field *f, const char *s)` |
| `tf_step` | function | `src/textfield.c:189` | `void tf_step(tf_field *f, long delta, int extend)` |
| `tf_take` | function | `src/textfield.c:78` | `void tf_take(tf_field *dst, tf_field *src)` |
| `tf_text` | function | `src/textfield.c:284` | `const char *tf_text(const tf_field *f)` |
| `tf_to` | function | `src/textfield.c:235` | `void tf_to(tf_field *f, size_t pos, int extend)` |
| `tf_undo` | function | `src/textfield.c:281` | `int tf_undo(tf_field *f)` |
| `tf_word` | function | `src/textfield.c:212` | `void tf_word(tf_field *f, int dir, int extend)` |
| `travel` | function | `src/textfield.c:264` | `static int travel(tf_field *f, stack *from, stack *to)` |
| `v` | type_alias | `src/textfield.c:12` | `typedef struct stack { snap v[TF_UNDO_MAX];` |
| `wipe` | function | `src/textfield.c:23` | `static void wipe(char *p, size_t n)` |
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
| `build_search` | function | `src/url.c:320` | `static url_status build_search(url_search_engine e, const char *query, char *out, size_t outsz)` |
| `cat_checked` | function | `src/url.c:40` | `static int cat_checked(char *out, size_t outsz, const char *src)` |
| `ci_prefix` | function | `src/url.c:20` | `static int ci_prefix(const char *haystack, const char *prefix)` |
| `copy_bounded` | function | `src/url.c:672` | `static url_status copy_bounded(char *out, size_t outsz, const char *a, size_t alen,              ...` |
| `copy_checked` | function | `src/url.c:32` | `static int copy_checked(char *out, size_t outsz, const char *src)` |
| `dir_len` | function | `src/url.c:159` | `static size_t dir_len(const char *base)` |
| `host_equals` | function | `src/url.c:405` | `static int host_equals(const url_parts *p, const char *want)` |
| `is_space` | function | `src/url.c:218` | `static int is_space(int c)` |
| `is_unreserved` | function | `src/url.c:222` | `static int is_unreserved(int c)` |
| `ncat_checked` | function | `src/url.c:49` | `static int ncat_checked(char *out, size_t outsz, const char *src, size_t n)` |
| `out_pop_segment` | function | `src/url.c:102` | `static void out_pop_segment(char *out, size_t *olen)` |
| `query_find_q` | function | `src/url.c:420` | `static const char *query_find_q(const char *search, size_t len, size_t *vlen)` |
| `se_of` | function | `src/url.c:312` | `static const se_row *se_of(url_search_engine e)` |
| `se_row` | struct | `src/url.c:303` | `` |
| `split_tail` | function | `src/url.c:727` | `static void split_tail(const char *rem, url_parts *out)` |
| `url_authority_len` | function | `src/url.c:91` | `size_t url_authority_len(const char *url)` |
| `url_document` | function | `src/url.c:832` | `int url_document(const char *requested, const char *final_url, char *out, size_t cap)` |
| `url_extract_userinfo` | function | `src/url.c:458` | `url_status url_extract_userinfo(const char *url, char *out, size_t outsz,                        ...` |
| `url_file_path` | function | `src/url.c:558` | `const char *url_file_path(const char *s)` |
| `url_has_scheme` | function | `src/url.c:59` | `int url_has_scheme(const char *s)` |
| `url_history_target` | function | `src/url.c:681` | `url_status url_history_target(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_is_extension` | function | `src/url.c:719` | `int url_is_extension(const char *s)` |
| `url_is_file` | function | `src/url.c:552` | `int url_is_file(const char *s)` |
| `url_is_https` | function | `src/url.c:73` | `int url_is_https(const char *s)` |
| `url_omnibox` | function | `src/url.c:326` | `url_status url_omnibox(const char *input, url_omni_kind *kind, char *out, size_t outsz)` |
| `url_omnibox_engine` | function | `src/url.c:335` | `url_status url_omnibox_engine(const char *input, url_search_engine e, url_omni_kind *kind,       ...` |
| `url_remove_dot_segments` | function | `src/url.c:109` | `url_status url_remove_dot_segments(const char *path, char *out, size_t outsz)` |
| `url_resolve_extension` | function | `src/url.c:767` | `url_status url_resolve_extension(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_resolve_file` | function | `src/url.c:562` | `url_status url_resolve_file(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_resolve_https` | function | `src/url.c:170` | `url_status url_resolve_https(const char *base, const char *ref,                              char...` |
| `url_resolve_page` | function | `src/url.c:808` | `url_status url_resolve_page(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_search_endpoint` | function | `src/url.c:316` | `const char *url_search_endpoint(url_search_engine e)` |
| `url_search_engine_host` | function | `src/url.c:318` | `const char *url_search_engine_host(url_search_engine e)` |
| `url_search_engine_name` | function | `src/url.c:317` | `const char *url_search_engine_name(url_search_engine e)` |
| `url_search_rewrite` | function | `src/url.c:438` | `url_status url_search_rewrite(const char *url, char *out, size_t outsz)` |
| `url_search_url` | function | `src/url.c:330` | `url_status url_search_url(const char *text, url_search_engine e, char *out, size_t outsz)` |
| `url_serialize` | function | `src/url.c:815` | `url_status url_serialize(const char *url, char *out, size_t cap)` |
| `url_split` | function | `src/url.c:611` | `url_status url_split(const char *url, url_parts *out)` |
| `url_split_location` | function | `src/url.c:736` | `url_status url_split_location(const char *url, url_parts *out)` |
| `url_validate_https` | function | `src/url.c:80` | `url_status url_validate_https(const char *url)` |
| `is_click_id` | function | `src/url_clean.c:8` | `static int is_click_id(const char *name, size_t n)` |
| `rewrite` | function | `src/url_clean.c:20` | `static size_t rewrite(const char *url, char *out)` |
| `ucl_strip` | function | `src/url_clean.c:46` | `int ucl_strip(const char *url, char *out, size_t cap)` |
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
| `fill_bar` | function | `src/video_controls.c:18` | `static void fill_bar(double x, double y, double w, double bh, vcl_geom *g)` |
| `finite4` | function | `src/video_controls.c:9` | `static int finite4(double a, double b, double c, double d)` |
| `in_rect` | function | `src/video_controls.c:13` | `static int in_rect(const vcl_rect *r, double px, double py)` |
| `place_on` | function | `src/video_controls.c:78` | `static double place_on(const vcl_rect *line, double px)` |
| `take_room` | function | `src/video_controls.c:53` | `static int take_room(vcl_geom *g, double w)` |
| `vcl_add_buttons` | function | `src/video_controls.c:61` | `void vcl_add_buttons(vcl_geom *g, int sound, int full)` |
| `vcl_clamp_frac` | function | `src/video_controls.c:82` | `double vcl_clamp_frac(double f)` |
| `vcl_format_time` | function | `src/video_controls.c:152` | `size_t vcl_format_time(double seconds, char *buf, size_t cap)` |
| `vcl_hit` | function | `src/video_controls.c:87` | `vcl_hit_kind vcl_hit(const vcl_geom *g, const vcl_rect *video, double px, double py,             ...` |
| `vcl_layout` | function | `src/video_controls.c:33` | `int vcl_layout(double x, double y, double w, double h, vcl_geom *g)` |
| `vcl_layout_audio` | function | `src/video_controls.c:41` | `int vcl_layout_audio(double x, double y, double w, double h, vcl_geom *g)` |
| `vcl_position` | function | `src/video_controls.c:143` | `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total)` |
| `vcl_seg_duration` | function | `src/video_controls.c:107` | `double vcl_seg_duration(double d)` |
| `vcl_segment_at` | function | `src/video_controls.c:119` | `size_t vcl_segment_at(const hls_playlist *pl, double t, double *start)` |
| `vcl_segment_start` | function | `src/video_controls.c:135` | `double vcl_segment_start(const hls_playlist *pl, size_t idx)` |
| `vcl_total` | function | `src/video_controls.c:112` | `double vcl_total(const hls_playlist *pl)` |
| `vpk_first_video` | function | `src/video_pick.c:15` | `const char *vpk_first_video(const pv_view *v)` |
| `vpk_for_frame` | function | `src/video_pick.c:35` | `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video)` |
| `vpk_own_player` | function | `src/video_pick.c:26` | `int vpk_own_player(const pv_view *v)` |
| `vsc_document` | function | `src/video_scan.c:11` | `int vsc_document(const char *body, size_t blen, char *out, size_t outsz)` |
| `bound` | function | `src/view_check.c:6` | `static int bound(int id, size_t n)` |
| `box_up` | function | `src/view_check.c:27` | `static int box_up(const pv_view *v, size_t i)` |
| `cont_up` | function | `src/view_check.c:28` | `static int cont_up(const pv_view *v, size_t i)` |
| `forest` | function | `src/view_check.c:9` | `static int forest(const pv_view *v, size_t n, int (*up)(const pv_view *, size_t))` |
| `vck_links` | function | `src/view_check.c:30` | `int vck_links(pv_view *v)` |
| `BIG` | macro | `src/wa_conv.c:11` | `#define BIG` |
| `H` | macro | `src/wa_conv.c:117` | `#define H(i)` |
| `cost` | function | `src/wa_conv.c:39` | `static size_t cost(int ch, size_t head, size_t tail)` |
| `fill` | type_alias | `src/wa_conv.c:12` | `typedef struct stage { size_t b, parts, at, fill;` |
| `gather` | function | `src/wa_conv.c:93` | `static void gather(const stage *g, const float *h, const float *x, float *yr, float *yi)` |
| `nstage` | type_alias | `src/wa_conv.c:20` | `typedef struct wa_conv { int ir_ch, wide, nstage;` |
| `spectrum` | function | `src/wa_conv.c:29` | `static void spectrum(wa_conv *v, const float *src, size_t n, size_t b, const float *tw, float *dst)` |
| `stage` | struct | `src/wa_conv.c:13` | `` |
| `turn` | function | `src/wa_conv.c:105` | `static void turn(wau_ctx *c, wa_conv *v, stage *g)` |
| `wa_conv` | struct | `src/wa_conv.c:21` | `` |
| `wa_conv_free` | function | `src/wa_conv.c:23` | `void wa_conv_free(wa_conv *v)` |
| `wa_conv_run` | function | `src/wa_conv.c:134` | `void wa_conv_run(wau_ctx *c, wa_node *nd)` |
| `wa_ir_ready` | function | `src/wa_conv.c:44` | `int wa_ir_ready(wau_ctx *c, wa_node *nd)` |
| `atan_unit` | function | `src/wa_dsp.c:37` | `static double atan_unit(double t)` |
| `cos_q` | function | `src/wa_dsp.c:17` | `static double cos_q(double r)` |
| `quarter` | function | `src/wa_dsp.c:23` | `static double quarter(double q)` |
| `scale2` | function | `src/wa_dsp.c:58` | `static double scale2(double m, int e)` |
| `sin_q` | function | `src/wa_dsp.c:12` | `static double sin_q(double r)` |
| `wad_atan2` | function | `src/wa_dsp.c:48` | `double wad_atan2(double y, double x)` |
| `wad_biquad` | function | `src/wa_dsp.c:128` | `void wad_biquad(int type, double f, double q, double g, double c[5])` |
| `wad_cos` | function | `src/wa_dsp.c:35` | `double wad_cos(double x)` |
| `wad_exp` | function | `src/wa_dsp.c:94` | `double wad_exp(double x)` |
| `wad_exp2` | function | `src/wa_dsp.c:67` | `double wad_exp2(double x)` |
| `wad_fft` | function | `src/wa_dsp.c:103` | `void wad_fft(float *re, float *im, size_t n, const float *tw, int inverse)` |
| `wad_log2` | function | `src/wa_dsp.c:76` | `double wad_log2(double x)` |
| `wad_pow` | function | `src/wa_dsp.c:93` | `double wad_pow(double a, double b)` |
| `wad_resample` | function | `src/wa_dsp.c:181` | `int wad_resample(const float *in, size_t n, double from, float *out, size_t m, double to)` |
| `wad_resampled` | function | `src/wa_dsp.c:179` | `size_t wad_resampled(size_t n, double from, double to)` |
| `wad_sin` | function | `src/wa_dsp.c:34` | `double wad_sin(double x)` |
| `wad_twiddle` | function | `src/wa_dsp.c:96` | `void wad_twiddle(float *tw, size_t n)` |
| `ANALYSER_BINS` | macro | `src/wa_nodes.c:11` | `#define ANALYSER_BINS` |
| `IIR_MAX` | macro | `src/wa_nodes.c:12` | `#define IIR_MAX` |
| `LOG2_10` | macro | `src/wa_nodes.c:10` | `#define LOG2_10` |
| `P` | macro | `src/wa_nodes.c:342` | `#define P(i)` |
| `azimuth` | function | `src/wa_nodes.c:302` | `static double azimuth(v3 rel, v3 fwd, v3 up)` |
| `build_wave` | function | `src/wa_nodes.c:43` | `static int build_wave(wau_ctx *c, float *t, const float *cosine, const float *sine, size_t n, int...` |
| `coeffs` | function | `src/wa_nodes.c:177` | `static void coeffs(const wau_ctx *c, const wa_node *nd, const float *pv, int i, double k[5])` |
| `cone_gain` | function | `src/wa_nodes.c:328` | `static double cone_gain(const wa_node *nd, v3 orient, v3 to)` |
| `cross` | function | `src/wa_nodes.c:295` | `static v3 cross(v3 a, v3 b)` |
| `curve_db` | function | `src/wa_nodes.c:368` | `static double curve_db(double x, double thr, double knee, double ratio)` |
| `db_to_gain` | function | `src/wa_nodes.c:14` | `static double db_to_gain(double db)` |
| `distance_gain` | function | `src/wa_nodes.c:316` | `static double distance_gain(const wa_node *nd, double d)` |
| `dot` | function | `src/wa_nodes.c:296` | `static double dot(v3 a, v3 b)` |
| `gain_to_db` | function | `src/wa_nodes.c:15` | `static double gain_to_db(double g)` |
| `is_flat` | function | `src/wa_nodes.c:175` | `static int is_flat(const wa_node *nd, unsigned mask)` |
| `pan_sample` | function | `src/wa_nodes.c:279` | `static void pan_sample(const wa_bus *in, float *l, float *r, int i, double pan, int stereo)` |
| `refresh_spectrum` | function | `src/wa_nodes.c:423` | `static int refresh_spectrum(wau_ctx *c, wa_node *nd)` |
| `run_analyser` | function | `src/wa_nodes.c:413` | `static void run_analyser(wa_node *nd)` |

Next: [SYMBOLS_p31.md](SYMBOLS_p31.md)
