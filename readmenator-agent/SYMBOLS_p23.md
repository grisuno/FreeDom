# Symbols (page 23 of 33)
Previous: [SYMBOLS_p22.md](SYMBOLS_p22.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `read_view` | function | `src/tab_internal.h:487` | `int read_view(int fd, pv_view **out);` |
| `status` | type_alias | `src/tab_internal.h:297` | `typedef struct net_reply { int32_t status;` |
| `tab` | struct | `src/tab_internal.h:309` | `` |
| `tab_batch_fill` | function | `src/tab_internal.h:507` | `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);` |
| `tab_fetch_one` | function | `src/tab_internal.h:499` | `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...` |
| `tab_fetch_with` | function | `src/tab_internal.h:496` | `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...` |
| `tab_iobuf` | struct | `src/tab_internal.h:70` | `` |
| `tab_net_fn` | struct | `src/tab_internal.h:393` | `` |
| `tab_net_fn_free` | function | `src/tab_internal.h:506` | `void tab_net_fn_free(void *p);` |
| `tab_op_budget_us` | function | `src/tab_internal.h:504` | `int64_t tab_op_budget_us(const tab *t);` |
| `tab_read_full` | function | `src/tab_internal.h:404` | `int tab_read_full(int fd, void *buf, size_t n);` |
| `tab_read_subreq_fields` | function | `src/tab_internal.h:502` | `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);` |
| `tab_refresh_alive` | function | `src/tab_internal.h:485` | `void tab_refresh_alive(tab *t);` |
| `tab_retire_batch` | function | `src/tab_internal.h:492` | `void tab_retire_batch(tab *t);` |
| `tab_serve_subreq` | function | `src/tab_internal.h:505` | `int tab_serve_subreq(tab *t, int net_granted, int css_granted);` |
| `tab_spawned` | struct | `src/tab_internal.h:384` | `` |
| `tab_subreq_permitted` | function | `src/tab_internal.h:493` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);` |
| `tab_url_resolve` | function | `src/tab_internal.h:443` | `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);` |
| `tab_wflush` | function | `src/tab_internal.h:402` | `int tab_wflush(void);` |
| `tab_worker_run` | function | `src/tab_internal.h:483` | `void tab_worker_run(int rfd, int wfd);` |
| `tab_write_full` | function | `src/tab_internal.h:403` | `int tab_write_full(int fd, const void *buf, size_t n);` |
| `tab_write_reply` | function | `src/tab_internal.h:494` | `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...` |
| `tl_rbuf` | variable | `src/tab_internal.h:400` | `extern _Thread_local tab_iobuf tl_rbuf;` |
| `tl_wbuf` | variable | `src/tab_internal.h:401` | `extern _Thread_local tab_iobuf tl_wbuf;` |
| `unchanged` | function | `src/tab_internal.h:249` | `* is unchanged (spec/sheet_cache.md);` |
| `write_console` | function | `src/tab_internal.h:437` | `int write_console(int wfd, const fb_buffer *log);` |
| `write_history` | function | `src/tab_internal.h:471` | `int write_history(int wfd, child_state *cs);` |
| `write_op` | function | `src/tab_internal.h:489` | `int write_op(tab *t, uint8_t op);` |
| `write_opens` | function | `src/tab_internal.h:480` | `int write_opens(int wfd, child_state *cs);` |
| `write_scroll` | function | `src/tab_internal.h:473` | `int write_scroll(int wfd, child_state *cs);` |
| `write_storage` | function | `src/tab_internal.h:479` | `int write_storage(int wfd, child_state *cs);` |
| `write_view` | function | `src/tab_internal.h:436` | `int write_view(int wfd, const pv_view *v);` |
| `write_ws` | function | `src/tab_internal.h:478` | `int write_ws(int wfd, child_state *cs);` |
| `_GNU_SOURCE` | macro | `src/tab_parent.c:6` | `#define _GNU_SOURCE` |
| `deliver_input` | function | `src/tab_parent.c:1335` | `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)` |
| `dispose_main` | function | `src/tab_parent.c:1191` | `static void *dispose_main(void *arg)` |
| `do_click_at` | function | `src/tab_parent.c:746` | `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...` |
| `do_submit` | function | `src/tab_parent.c:776` | `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)` |
| `do_ws_event` | function | `src/tab_parent.c:1474` | `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,  ...` |
| `fd_read_io` | function | `src/tab_parent.c:174` | `static int fd_read_io(void *c, void *buf, size_t n)` |
| `gate_js_nav` | function | `src/tab_parent.c:462` | `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,        ...` |
| `geometry_encode` | function | `src/tab_parent.c:1276` | `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)` |
| `hist_ops_free` | function | `src/tab_parent.c:223` | `static void hist_ops_free(tab_hist_op *ops, size_t n)` |
| `is_activation_event` | function | `src/tab_parent.c:288` | `static int is_activation_event(const char *type)` |
| `job_discard` | function | `src/tab_parent.c:1300` | `static void job_discard(tab *t)` |
| `job_main` | function | `src/tab_parent.c:1353` | `static void *job_main(void *arg)` |
| `job_start` | function | `src/tab_parent.c:1392` | `static tab_status job_start(tab *t)` |
| `open_urls_free` | function | `src/tab_parent.c:297` | `static void open_urls_free(char **u, size_t n)` |
| `read_opens` | function | `src/tab_parent.c:308` | `static tab_status read_opens(tab *t, const char *page_url, int gesture,                          ...` |
| `read_scroll` | function | `src/tab_parent.c:432` | `static tab_status read_scroll(tab *t, tab_page *out)` |
| `read_ws` | function | `src/tab_parent.c:363` | `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)` |
| `tab_alive` | function | `src/tab_parent.c:1158` | `int tab_alive(const tab *t)` |
| `tab_anchor_free` | function | `src/tab_parent.c:1514` | `void tab_anchor_free(tab_anchor *a)` |
| `tab_anchor_query` | function | `src/tab_parent.c:1520` | `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,                  ...` |
| `tab_anchor_query_ex` | function | `src/tab_parent.c:1525` | `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,               ...` |
| `tab_async_busy` | function | `src/tab_parent.c:1381` | `int tab_async_busy(const tab *t)` |
| `tab_async_done` | function | `src/tab_parent.c:1385` | `int tab_async_done(const tab *t)` |
| `tab_async_fd` | function | `src/tab_parent.c:1372` | `int tab_async_fd(tab *t)` |
| `tab_async_finish` | function | `src/tab_parent.c:1445` | `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)` |
| `tab_async_join` | function | `src/tab_parent.c:21` | `static void tab_async_join(tab *t);` |
| `tab_async_sync` | function | `src/tab_parent.c:1313` | `static void tab_async_sync(tab *t)` |
| `tab_await_result` | function | `src/tab_parent.c:910` | `static tab_status tab_await_result(tab *t)` |
| `tab_await_result_inner` | function | `src/tab_parent.c:918` | `static tab_status tab_await_result_inner(tab *t)` |
| `tab_batch` | function | `src/tab_parent.c:46` | `static sqb *tab_batch(tab *t)` |
| `tab_batch_discard` | function | `src/tab_parent.c:215` | `static void tab_batch_discard(tab *t)` |
| `tab_batch_run` | function | `src/tab_parent.c:36` | `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)` |
| `tab_batch_run_stable` | function | `src/tab_parent.c:28` | `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)` |
| `tab_child_pid` | function | `src/tab_parent.c:1164` | `pid_t tab_child_pid(const tab *t)` |
| `tab_click` | function | `src/tab_parent.c:742` | `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)` |
| `tab_click_at` | function | `src/tab_parent.c:761` | `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)` |
| `tab_close` | function | `src/tab_parent.c:1168` | `void tab_close(tab *t)` |
| `tab_decode_image` | function | `src/tab_parent.c:1137` | `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)` |
| `tab_decode_image_data_url` | function | `src/tab_parent.c:1144` | `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)` |
| `tab_decode_image_op` | function | `src/tab_parent.c:1090` | `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,         ...` |
| `tab_dispatch_event` | function | `src/tab_parent.c:852` | `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,                               const ch...` |
| `tab_dispatch_mouse` | function | `src/tab_parent.c:896` | `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,                               const ch...` |
| `tab_dispose` | function | `src/tab_parent.c:1193` | `void tab_dispose(tab *t)` |
| `tab_eval` | function | `src/tab_parent.c:1049` | `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)` |
| `tab_eval_result_free` | function | `src/tab_parent.c:1237` | `void tab_eval_result_free(tab_eval_result *r)` |
| `tab_geometry_async` | function | `src/tab_parent.c:1430` | `tab_status tab_geometry_async(tab *t, const jg_table *g)` |
| `tab_geometry_send` | function | `src/tab_parent.c:1258` | `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)` |
| `tab_image_free` | function | `src/tab_parent.c:1246` | `void tab_image_free(tab_image *img)` |
| `tab_input_async` | function | `src/tab_parent.c:1415` | `tab_status tab_input_async(tab *t, iq_item *in)` |
| `tab_load` | function | `src/tab_parent.c:484` | `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)` |
| `tab_load_ex` | function | `src/tab_parent.c:511` | `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)` |
| `tab_load_full` | function | `src/tab_parent.c:515` | `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,             ...` |
| `tab_page_free` | function | `src/tab_parent.c:1201` | `void tab_page_free(tab_page *p)` |
| `tab_popstate` | function | `src/tab_parent.c:1467` | `tab_status tab_popstate(tab *t, int index, tab_page *out)` |
| `tab_read_view` | function | `src/tab_parent.c:906` | `tab_status tab_read_view(tab *t, tab_page *out)` |
| `tab_read_view_ex` | function | `src/tab_parent.c:927` | `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)` |
| `tab_serve_gl` | function | `src/tab_parent.c:148` | `static int tab_serve_gl(tab *t, int net_granted)` |
| `tab_serve_media` | function | `src/tab_parent.c:126` | `static int tab_serve_media(tab *t, int net_granted)` |
| `tab_serve_mse` | function | `src/tab_parent.c:177` | `static int tab_serve_mse(tab *t, int net_granted)` |
| `tab_serve_netwait` | function | `src/tab_parent.c:95` | `static int tab_serve_netwait(tab *t)` |
| `tab_serve_tag` | function | `src/tab_parent.c:203` | `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)` |
| `tab_set_cancel` | function | `src/tab_parent.c:494` | `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)` |
| `tab_set_geometry` | function | `src/tab_parent.c:1286` | `tab_status tab_set_geometry(tab *t, const jg_table *g)` |
| `tab_set_preview` | function | `src/tab_parent.c:488` | `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)` |
| `tab_set_storage` | function | `src/tab_parent.c:1501` | `void tab_set_storage(tab *t, const char *blob, size_t len)` |
| `tab_submit` | function | `src/tab_parent.c:804` | `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)` |
| `tab_submit_async` | function | `src/tab_parent.c:69` | `static int tab_submit_async(tab *t, int net_granted, int css_granted)` |
| `tab_take_preview` | function | `src/tab_parent.c:188` | `static int tab_take_preview(tab *t)` |
| `tab_tick` | function | `src/tab_parent.c:766` | `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)` |
| `tab_tick_async` | function | `src/tab_parent.c:1405` | `tab_status tab_tick_async(tab *t, int elapsed_ms)` |
| `tab_write_full` | function | `src/tab_parent.c:1263` | `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);` |
| `tab_ws_event` | function | `src/tab_parent.c:1495` | `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,        ...` |
| `wait_reply` | function | `src/tab_parent.c:499` | `static int wait_reply(tab *t)` |
| `ws_ops_free` | function | `src/tab_parent.c:354` | `static void ws_ops_free(tab_ws_op *ops, size_t n)` |
| `tl_columns` | function | `src/table_layout.c:134` | `double tl_columns(const tl_cell *cells, size_t n, size_t ncols, double gap,                   dou...` |
| `tl_columns_fixed` | function | `src/table_layout.c:210` | `double tl_columns_fixed(const tl_cell *cells, size_t n, size_t ncols, double gap,                ...` |
| `tl_distribute` | function | `src/table_layout.c:98` | `static void tl_distribute(const double *minw, const double *maxw, const int *sized,              ...` |
| `tl_fill_rows` | function | `src/table_layout.c:267` | `double tl_fill_rows(const double *y, const double *h, size_t n, double gap, double used_h, double...` |
| `tl_intrinsic` | function | `src/table_layout.c:78` | `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap,                   dou...` |
| `tl_measure` | function | `src/table_layout.c:23` | `static void tl_measure(const tl_cell *cells, size_t n, size_t ncols, double gap,                 ...` |
| `tl_moved` | function | `src/table_layout.c:262` | `static double tl_moved(double p, size_t gaps, size_t above, size_t rows, double gap, double tall,...` |
| `tl_spread` | function | `src/table_layout.c:14` | `static void tl_spread(double *w, const double *weight, size_t c0, size_t c1, double extra)` |
| `tl_tops_above` | function | `src/table_layout.c:250` | `static size_t tl_tops_above(const double *y, size_t n, double p)` |
| `pair_parity` | function | `src/text_case.c:8` | `static int pair_parity(uint32_t cp)` |
| `tc_is_lower` | function | `src/text_case.c:54` | `int tc_is_lower(uint32_t cp)` |
| `tc_lower` | function | `src/text_case.c:37` | `uint32_t tc_lower(uint32_t cp)` |
| `tc_smallcaps_runs` | function | `src/text_case.c:117` | `size_t tc_smallcaps_runs(const char *s, size_t n, tc_run *out, size_t cap)` |
| `tc_transform` | function | `src/text_case.c:95` | `size_t tc_transform(const char *s, size_t n, int transform, int word_start,                     c...` |
| `tc_upper` | function | `src/text_case.c:18` | `uint32_t tc_upper(uint32_t cp)` |
| `utf8_decode` | function | `src/text_case.c:61` | `static size_t utf8_decode(const unsigned char *s, size_t n, uint32_t *cp)` |
| `utf8_len_of` | function | `src/text_case.c:91` | `static size_t utf8_len_of(uint32_t cp)` |
| `utf8_put` | function | `src/text_case.c:79` | `static void utf8_put(uint32_t cp, size_t len, unsigned char *out)` |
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
| `TSH_BLANK_GLYPH` | macro | `src/text_shape.c:939` | `#define TSH_BLANK_GLYPH` |
| `TSH_CACHE_SLOTS` | macro | `src/text_shape.c:38` | `#define TSH_CACHE_SLOTS` |
| `TSH_FB_BLOCKS` | macro | `src/text_shape.c:1009` | `#define TSH_FB_BLOCKS` |
| `TSH_FB_CP_SLOTS` | macro | `src/text_shape.c:1027` | `#define TSH_FB_CP_SLOTS` |
| `TSH_FB_SLOTS` | macro | `src/text_shape.c:1008` | `#define TSH_FB_SLOTS` |
| `TSH_MAX_FONT_BYTES` | macro | `src/text_shape.c:34` | `#define TSH_MAX_FONT_BYTES` |
| `TSH_MAX_RUNS` | macro | `src/text_shape.c:1266` | `#define TSH_MAX_RUNS` |
| `TSH_MEASURE_SLOTS` | macro | `src/text_shape.c:1345` | `#define TSH_MEASURE_SLOTS` |
| `TSH_MEASURE_TEXT_MAX` | macro | `src/text_shape.c:1346` | `#define TSH_MEASURE_TEXT_MAX` |
| `TSH_OBLIQUE_SKEW` | macro | `src/text_shape.c:257` | `#define TSH_OBLIQUE_SKEW` |
| `TSH_SUBS_MAX` | macro | `src/text_shape.c:724` | `#define TSH_SUBS_MAX` |
| `TSH_VAR_AXES_MAX` | macro | `src/text_shape.c:406` | `#define TSH_VAR_AXES_MAX` |
| `TSH_WEB_SLOTS` | macro | `src/text_shape.c:351` | `#define TSH_WEB_SLOTS` |
| `TSH_WGHT_BOLD` | macro | `src/text_shape.c:405` | `#define TSH_WGHT_BOLD` |
| `TSH_WGHT_REGULAR` | macro | `src/text_shape.c:404` | `#define TSH_WGHT_REGULAR` |
| `TSH_WGHT_SEMIBOLD` | macro | `src/text_shape.c:41` | `#define TSH_WGHT_SEMIBOLD` |
| `_POSIX_C_SOURCE` | macro | `src/text_shape.c:12` | `#define _POSIX_C_SOURCE` |
| `ascii_ieq` | function | `src/text_shape.c:655` | `static int ascii_ieq(const char *a, const char *b)` |
| `backend_init` | function | `src/text_shape.c:130` | `static int backend_init(void)` |
| `blob` | function | `src/text_shape.c:465` | `* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare...` |
| `cairo_owning` | function | `src/text_shape.c:181` | `static cairo_font_face_t *cairo_owning(FT_Face ft, unsigned char *bytes)` |
| `characters` | function | `src/text_shape.c:268` | `* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e...` |
| `cjk_family` | function | `src/text_shape.c:1099` | `static const char *cjk_family(unsigned cp)` |
| `cover_cp` | function | `src/text_shape.c:1212` | `static int cover_cp(unsigned cp, void *vctx)` |
| `emoji_by_default` | function | `src/text_shape.c:956` | `static int emoji_by_default(unsigned cp)` |
| `emoji_entry` | function | `src/text_shape.c:1171` | `static tsh_entry *emoji_entry(void)` |
| `entry_apply_size` | function | `src/text_shape.c:77` | `static void entry_apply_size(tsh_entry *e, double px)` |
| `entry_describe` | function | `src/text_shape.c:216` | `static void entry_describe(tsh_entry *e)` |
| `entry_face` | function | `src/text_shape.c:238` | `static cairo_font_face_t *entry_face(tsh_entry *e, int faux)` |
| `entry_free` | function | `src/text_shape.c:643` | `static void entry_free(tsh_entry *e)` |
| `entry_has` | function | `src/text_shape.c:1199` | `static int entry_has(tsh_entry *e, unsigned cp)` |
| `entry_opsz_for` | function | `src/text_shape.c:68` | `static int entry_opsz_for(const tsh_entry *e, double px)` |
| `entry_synth` | function | `src/text_shape.c:226` | `static int entry_synth(const tsh_entry *e, int bold, int italic)` |
| `face` | type_alias | `src/text_shape.c:165` | `typedef struct ft_owned { FT_Face face;` |
| `fb_clear` | function | `src/text_shape.c:1036` | `static void fb_clear(void)` |
| `fb_entry` | function | `src/text_shape.c:1080` | `static tsh_entry *fb_entry(unsigned cp, int bold)` |
| `fb_entry_uncached` | function | `src/text_shape.c:1131` | `static tsh_entry *fb_entry_uncached(unsigned cp, int bold)` |
| `fb_load` | function | `src/text_shape.c:1109` | `static size_t fb_load(FcPattern *match, int bold)` |
| `fb_match_covering` | function | `src/text_shape.c:1056` | `static FcPattern *fb_match_covering(FcPattern *pat, unsigned cp)` |
| `fc_installed` | function | `src/text_shape.c:710` | `static int fc_installed(const char *name, void *ctx)` |
| `fc_resolve` | function | `src/text_shape.c:753` | `static int fc_resolve(const char *name, char *out, size_t cap, void *ctx)` |
| `file` | type_alias | `src/text_shape.c:1010` | `typedef struct tsh_fb { char file[512];` |
| `ft` | type_alias | `src/text_shape.c:118` | `typedef struct ft_lib { FT_Library ft;` |
| `ft_lib` | struct | `src/text_shape.c:118` | `` |
| `ft_owned` | struct | `src/text_shape.c:166` | `` |
| `ft_owned_free` | function | `src/text_shape.c:172` | `static void ft_owned_free(void *p)` |
| `generic_name` | function | `src/text_shape.c:104` | `static const char *generic_name(int family)` |
| `get_entry` | function | `src/text_shape.c:335` | `static tsh_entry *get_entry(int family, int bold, int italic)` |
| `get_entry_ex` | function | `src/text_shape.c:856` | `static tsh_entry *get_entry_ex(const tsh_font *f)` |
| `instance_weight` | function | `src/text_shape.c:202` | `static int instance_weight(FT_Face ft)` |
| `is_private_use` | function | `src/text_shape.c:942` | `static int is_private_use(unsigned cp)` |
| `key_weight` | function | `src/text_shape.c:499` | `static double key_weight(int bold)` |
| `lfam_index` | function | `src/text_shape.c:809` | `static int lfam_index(const char *fam)` |
| `lib_unref` | function | `src/text_shape.c:124` | `static void lib_unref(ft_lib *l)` |
| `load_entry` | function | `src/text_shape.c:331` | `static int load_entry(tsh_entry *e, int family, int bold, int italic)` |
| `load_entry_file` | function | `src/text_shape.c:301` | `static int load_entry_file(tsh_entry *e, const char *path, int index)` |
| `load_entry_named` | function | `src/text_shape.c:271` | `static int load_entry_named(tsh_entry *e, const char *fam, int bold, int italic)` |
| `loaded` | type_alias | `src/text_shape.c:42` | `typedef struct tsh_entry { int loaded;` |
| `local_clear` | function | `src/text_shape.c:798` | `static void local_clear(void)` |
| `local_entry` | function | `src/text_shape.c:836` | `static tsh_entry *local_entry(int handle, int bold, int italic)` |
| `name` | type_alias | `src/text_shape.c:781` | `typedef struct tsh_lfam { char name[TSH_FAMILY_MAX];` |
| `next_gen` | function | `src/text_shape.c:372` | `static unsigned next_gen(void)` |
| `read_font_file` | function | `src/text_shape.c:150` | `static unsigned char *read_font_file(const char *path, long *out_n)` |
| `rides_previous` | function | `src/text_shape.c:947` | `static int rides_previous(unsigned cp)` |
| `set_run_font` | function | `src/text_shape.c:259` | `static void set_run_font(cairo_t *cr, tsh_entry *e, int how, double px)` |
| `shape_entry` | function | `src/text_shape.c:1233` | `static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,             ...` |
| `shape_runs` | function | `src/text_shape.c:1270` | `static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,                ...` |
| `slice` | function | `src/text_shape.c:388` | `* woff2 slice (spec/webfont.md);` |
| `synth_base_free` | function | `src/text_shape.c:234` | `static void synth_base_free(void *p)` |
| `synth_bold_advance` | function | `src/text_shape.c:232` | `static double synth_bold_advance(double px)` |
| `tsh_cover_ctx` | struct | `src/text_shape.c:1192` | `` |
| `tsh_draw` | function | `src/text_shape.c:1397` | `tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,                     double x, doub...` |
| `tsh_entry` | struct | `src/text_shape.c:43` | `` |
| `tsh_face` | function | `src/text_shape.c:1404` | `cairo_font_face_t *tsh_face(const tsh_font *f)` |
| `tsh_face_generation` | function | `src/text_shape.c:502` | `unsigned tsh_face_generation(void)` |
| `tsh_family_is_generic` | function | `src/text_shape.c:664` | `int tsh_family_is_generic(const char *name)` |
| `tsh_fb` | struct | `src/text_shape.c:1011` | `` |
| `tsh_fb_cp` | struct | `src/text_shape.c:1028` | `` |
| `tsh_lfam` | struct | `src/text_shape.c:782` | `` |
| `tsh_llist` | struct | `src/text_shape.c:788` | `` |
| `tsh_local_handle` | function | `src/text_shape.c:817` | `int tsh_local_handle(const char *list)` |
| `tsh_measure` | function | `src/text_shape.c:1357` | `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)` |
| `tsh_measure_slot` | struct | `src/text_shape.c:1347` | `` |
| `tsh_pick_family` | function | `src/text_shape.c:697` | `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,         ...` |
| `tsh_pick_from_list` | function | `src/text_shape.c:676` | `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,                   ...` |
| `tsh_ready` | function | `src/text_shape.c:868` | `int tsh_ready(void)` |
| `tsh_segment` | function | `src/text_shape.c:971` | `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,                 tsh_...` |
| `tsh_shape` | function | `src/text_shape.c:873` | `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,                 ...` |
| `tsh_shutdown` | function | `src/text_shape.c:1410` | `void tsh_shutdown(void)` |
| `tsh_web` | struct | `src/text_shape.c:353` | `` |
| `tsh_webfont_clear` | function | `src/text_shape.c:565` | `void tsh_webfont_clear(void)` |
| `tsh_webfont_register` | function | `src/text_shape.c:506` | `int tsh_webfont_register(const char *name,                          const unsigned char *bytes, s...` |
| `tsh_webset` | struct | `src/text_shape.c:362` | `` |
| `tsh_webset_free` | function | `src/text_shape.c:583` | `void tsh_webset_free(tsh_webset *s)` |
| `tsh_webset_new` | function | `src/text_shape.c:571` | `tsh_webset *tsh_webset_new(void)` |
| `tsh_webset_use` | function | `src/text_shape.c:577` | `tsh_webset *tsh_webset_use(tsh_webset *s)` |
| `used` | type_alias | `src/text_shape.c:352` | `typedef struct tsh_web { int used;` |
| `utf8_next` | function | `src/text_shape.c:923` | `static unsigned utf8_next(const char *s, size_t n, size_t *len)` |
| `web_entry_free` | function | `src/text_shape.c:378` | `static void web_entry_free(tsh_web *w)` |
| `web_find` | function | `src/text_shape.c:634` | `static tsh_entry *web_find(unsigned h, int bold, int italic)` |
| `web_magic_ok` | function | `src/text_shape.c:389` | `static int web_magic_ok(const unsigned char *b, size_t n)` |
| `web_make_entry` | function | `src/text_shape.c:446` | `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, double weight,...` |
| `web_slot` | function | `src/text_shape.c:591` | `static tsh_entry *web_slot(unsigned h, int bold, int italic)` |
| `web_weighted` | function | `src/text_shape.c:605` | `static tsh_entry *web_weighted(unsigned face, int bold, int italic)` |
| `changed` | function | `src/textfield.c:57` | `static void changed(tf_field *f)` |
| `char_class` | enum | `src/textfield.c:192` | `` |
| `class_of` | function | `src/textfield.c:194` | `static char_class class_of(char ch)` |
| `edit_kind` | enum | `src/textfield.c:14` | `` |
| `erase` | function | `src/textfield.c:161` | `static void erase(tf_field *f, int dir)` |
| `history_free` | function | `src/textfield.c:40` | `static void history_free(struct tf_history *h)` |
| `place` | function | `src/textfield.c:173` | `static void place(tf_field *f, size_t pos, int extend)` |
| `remember` | function | `src/textfield.c:48` | `static void remember(tf_field *f, edit_kind kind)` |
| `reserve` | function | `src/textfield.c:82` | `static int reserve(tf_field *f, size_t len)` |
| `snap` | struct | `src/textfield.c:9` | `` |
| `splice` | function | `src/textfield.c:117` | `static tf_status splice(tf_field *f, size_t from, size_t to, const char *s, size_t n, edit_kind k...` |
| `stack` | struct | `src/textfield.c:12` | `` |
| `stack_clear` | function | `src/textfield.c:29` | `static void stack_clear(stack *k)` |
| `stack_drop_oldest` | function | `src/textfield.c:22` | `static void stack_drop_oldest(stack *k)` |
| `stack_push` | function | `src/textfield.c:31` | `static void stack_push(stack *k, const tf_field *f)` |
| `tf_backspace` | function | `src/textfield.c:170` | `void tf_backspace(tf_field *f)` |
| `tf_clear` | function | `src/textfield.c:107` | `void tf_clear(tf_field *f)` |
| `tf_cursor` | function | `src/textfield.c:275` | `size_t tf_cursor(const tf_field *f)` |
| `tf_delete` | function | `src/textfield.c:171` | `void tf_delete(tf_field *f)` |
| `tf_edge` | function | `src/textfield.c:215` | `void tf_edge(tf_field *f, int dir, int extend)` |
| `tf_end` | function | `src/textfield.c:232` | `void tf_end(tf_field *f)` |
| `tf_free` | function | `src/textfield.c:64` | `void tf_free(tf_field *f)` |
| `tf_history` | struct | `src/textfield.c:16` | `` |
| `tf_home` | function | `src/textfield.c:231` | `void tf_home(tf_field *f)` |
| `tf_init` | function | `src/textfield.c:62` | `void tf_init(tf_field *f)` |
| `tf_insert` | function | `src/textfield.c:131` | `tf_status tf_insert(tf_field *f, char c)` |
| `tf_insert_text` | function | `src/textfield.c:138` | `tf_status tf_insert_text(tf_field *f, const char *s, size_t n)` |
| `tf_len` | function | `src/textfield.c:274` | `size_t tf_len(const tf_field *f)` |
| `tf_move` | function | `src/textfield.c:190` | `void tf_move(tf_field *f, long delta)` |
| `tf_pick_word` | function | `src/textfield.c:240` | `void tf_pick_word(tf_field *f, size_t pos)` |
| `tf_redo` | function | `src/textfield.c:271` | `int tf_redo(tf_field *f)` |
| `tf_select_all` | function | `src/textfield.c:234` | `void tf_select_all(tf_field *f)` |
| `tf_selection` | function | `src/textfield.c:109` | `int tf_selection(const tf_field *f, size_t *a, size_t *b)` |
| `tf_set` | function | `src/textfield.c:94` | `tf_status tf_set(tf_field *f, const char *s)` |
| `tf_step` | function | `src/textfield.c:178` | `void tf_step(tf_field *f, long delta, int extend)` |
| `tf_take` | function | `src/textfield.c:71` | `void tf_take(tf_field *dst, tf_field *src)` |
| `tf_text` | function | `src/textfield.c:273` | `const char *tf_text(const tf_field *f)` |
| `tf_to` | function | `src/textfield.c:224` | `void tf_to(tf_field *f, size_t pos, int extend)` |
| `tf_undo` | function | `src/textfield.c:270` | `int tf_undo(tf_field *f)` |
| `tf_word` | function | `src/textfield.c:201` | `void tf_word(tf_field *f, int dir, int extend)` |
| `travel` | function | `src/textfield.c:253` | `static int travel(tf_field *f, stack *from, stack *to)` |
| `v` | type_alias | `src/textfield.c:12` | `typedef struct stack { snap v[TF_UNDO_MAX];` |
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
| `url_authority_len` | function | `src/url.c:91` | `size_t url_authority_len(const char *url)` |
| `url_extract_userinfo` | function | `src/url.c:458` | `url_status url_extract_userinfo(const char *url, char *out, size_t outsz,                        ...` |
| `url_file_path` | function | `src/url.c:558` | `const char *url_file_path(const char *s)` |
| `url_has_scheme` | function | `src/url.c:59` | `int url_has_scheme(const char *s)` |
| `url_history_target` | function | `src/url.c:681` | `url_status url_history_target(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_is_extension` | function | `src/url.c:747` | `int url_is_extension(const char *s)` |
| `url_is_file` | function | `src/url.c:552` | `int url_is_file(const char *s)` |
| `url_is_https` | function | `src/url.c:73` | `int url_is_https(const char *s)` |
| `url_omnibox` | function | `src/url.c:326` | `url_status url_omnibox(const char *input, url_omni_kind *kind, char *out, size_t outsz)` |
| `url_omnibox_engine` | function | `src/url.c:335` | `url_status url_omnibox_engine(const char *input, url_search_engine e, url_omni_kind *kind,       ...` |
| `url_remove_dot_segments` | function | `src/url.c:109` | `url_status url_remove_dot_segments(const char *path, char *out, size_t outsz)` |
| `url_resolve_extension` | function | `src/url.c:754` | `url_status url_resolve_extension(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_resolve_file` | function | `src/url.c:562` | `url_status url_resolve_file(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_resolve_https` | function | `src/url.c:170` | `url_status url_resolve_https(const char *base, const char *ref,                              char...` |
| `url_resolve_page` | function | `src/url.c:795` | `url_status url_resolve_page(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_search_endpoint` | function | `src/url.c:316` | `const char *url_search_endpoint(url_search_engine e)` |
| `url_search_engine_host` | function | `src/url.c:318` | `const char *url_search_engine_host(url_search_engine e)` |
| `url_search_engine_name` | function | `src/url.c:317` | `const char *url_search_engine_name(url_search_engine e)` |
| `url_search_rewrite` | function | `src/url.c:438` | `url_status url_search_rewrite(const char *url, char *out, size_t outsz)` |
| `url_search_url` | function | `src/url.c:330` | `url_status url_search_url(const char *text, url_search_engine e, char *out, size_t outsz)` |
| `url_split` | function | `src/url.c:611` | `url_status url_split(const char *url, url_parts *out)` |
| `url_split_location` | function | `src/url.c:717` | `url_status url_split_location(const char *url, url_parts *out)` |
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
| `vcl_layout` | function | `src/video_controls.c:15` | `int vcl_layout(double x, double y, double w, double h, vcl_geom *g)` |
| `vcl_position` | function | `src/video_controls.c:90` | `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total)` |
| `vcl_seg_duration` | function | `src/video_controls.c:54` | `double vcl_seg_duration(double d)` |
| `vcl_segment_at` | function | `src/video_controls.c:66` | `size_t vcl_segment_at(const hls_playlist *pl, double t, double *start)` |
| `vcl_segment_start` | function | `src/video_controls.c:82` | `double vcl_segment_start(const hls_playlist *pl, size_t idx)` |
| `vcl_total` | function | `src/video_controls.c:59` | `double vcl_total(const hls_playlist *pl)` |
| `vpk_first_video` | function | `src/video_pick.c:15` | `const char *vpk_first_video(const pv_view *v)` |
| `vpk_for_frame` | function | `src/video_pick.c:35` | `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video)` |
| `vpk_own_player` | function | `src/video_pick.c:26` | `int vpk_own_player(const pv_view *v)` |
| `vsc_document` | function | `src/video_scan.c:11` | `int vsc_document(const char *body, size_t blen, char *out, size_t outsz)` |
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
| `_GNU_SOURCE` | macro | `src/web_request.c:4` | `#define _GNU_SOURCE` |
| `add_op` | function | `src/web_request.c:424` | `static int add_op(char *block, size_t cap, ho_side side, char op, const hdr *h)` |
| `any_match` | function | `src/web_request.c:218` | `static int any_match(const wr_list *l, const char *url)` |
| `can_block` | function | `src/web_request.c:20` | `static int can_block(wr_event ev)` |
| `diff_name` | function | `src/web_request.c:431` | `static int diff_name(const jsl_doc *d, int list, ho_side side, const char *lines, const hdr *h, c...` |
| `ext_clear` | function | `src/web_request.c:103` | `static void ext_clear(wr_ext *x)` |
| `has` | function | `src/web_request.c:223` | `static int has(const wr_list *l, const char *s)` |
| `hdr` | struct | `src/web_request.c:404` | `` |
| `id` | type_alias | `src/web_request.c:23` | `typedef struct wr_listener { uint64_t id;` |
| `ieq` | function | `src/web_request.c:393` | `static int ieq(const char *a, size_t n, const char *b, size_t m)` |
| `list_add` | function | `src/web_request.c:65` | `static int list_add(wr_list *l, const char *s)` |
| `list_free` | function | `src/web_request.c:58` | `static void list_free(wr_list *l)` |
| `list_read` | function | `src/web_request.c:75` | `static int list_read(const jsl_doc *d, int node, wr_list *l, size_t cap)` |
| `listen_to` | function | `src/web_request.c:169` | `static void listen_to(wr_ext *x, uint64_t id, const char *json, size_t len)` |
| `listener_free` | function | `src/web_request.c:85` | `static void listener_free(wr_listener *l)` |
| `listeners_clear` | function | `src/web_request.c:90` | `static void listeners_clear(wr_ext *x)` |
| `matchable` | function | `src/web_request.c:210` | `static const char *matchable(const char *url, char buf[WX_URL_MAX + 1])` |
| `next_line` | function | `src/web_request.c:260` | `static int next_line(const char **p, const char **name, size_t *nl, const char **value, size_t *vl)` |
| `nth_answer` | function | `src/web_request.c:407` | `static int nth_answer(const jsl_doc *d, int list, const char *name, size_t nl, size_t k, hdr *h)` |
| `nth_line` | function | `src/web_request.c:417` | `static int nth_line(const char *lines, const char *name, size_t nl, size_t k, hdr *h)` |
| `out` | struct | `src/web_request.c:228` | `` |
| `perm_block` | type_alias | `src/web_request.c:32` | `typedef struct wr_ext { int perm, perm_block;` |
| `put` | function | `src/web_request.c:230` | `static void put(out *o, const char *s, size_t l)` |
| `put_field` | function | `src/web_request.c:248` | `static void put_field(out *o, const char *key, const char *v, size_t max)` |
| `put_headers` | function | `src/web_request.c:277` | `static void put_headers(out *o, const char *key, const char *lines)` |
| `puts_` | function | `src/web_request.c:245` | `static void puts_(out *o, const char *s)` |
| `split` | function | `src/web_request.c:145` | `static int split(const char *d, size_t len, char k, uint64_t *id, size_t *rest)` |
| `unlisten` | function | `src/web_request.c:159` | `static void unlisten(wr_ext *x, uint64_t id)` |
| `wr_answer` | function | `src/web_request.c:374` | `wr_verdict wr_answer(const char *json, size_t len, char *url, size_t cap)` |
| `wr_answer_headers` | function | `src/web_request.c:452` | `int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block,...` |
| `wr_answer_id` | function | `src/web_request.c:364` | `int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen)` |
| `wr_ext` | struct | `src/web_request.c:33` | `` |
| `wr_ext_gone` | function | `src/web_request.c:99` | `void wr_ext_gone(wr_state *s, uint16_t ext)` |
| `wr_free` | function | `src/web_request.c:109` | `void wr_free(wr_state *s)` |
| `wr_list` | struct | `src/web_request.c:22` | `` |
| `wr_listener` | struct | `src/web_request.c:24` | `` |
| `wr_may_block` | function | `src/web_request.c:140` | `int wr_may_block(const wr_state *s, uint16_t ext)` |
| `wr_message` | function | `src/web_request.c:198` | `int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len)` |
| `wr_new` | function | `src/web_request.c:97` | `wr_state *wr_new(void)` |
| `wr_question` | function | `src/web_request.c:302` | `char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask...` |
| `wr_set_ext` | function | `src/web_request.c:115` | `int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len)` |
| `wr_state` | struct | `src/web_request.c:40` | `` |
| `wr_type_name` | function | `src/web_request.c:42` | `const char *wr_type_name(int dest)` |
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
| `aes` | function | `src/webcrypto.c:209` | `static const EVP_CIPHER *aes(size_t klen, const char *mode)` |
| `curve_of` | function | `src/webcrypto.c:76` | `static wcr_curve curve_of(EVP_PKEY *pkey)` |
| `ec_key` | function | `src/webcrypto.c:31` | `static EVP_PKEY *ec_key(wcr_curve c, const uint8_t *d, const uint8_t *q)` |
| `ec_parts` | function | `src/webcrypto.c:60` | `static int ec_parts(EVP_PKEY *pkey, wcr_curve c, uint8_t *d, uint8_t *q)` |
| `p1363_from_der` | function | `src/webcrypto.c:142` | `static int p1363_from_der(const uint8_t *der, size_t n, size_t sl, uint8_t *sig)` |
| `wcr_aes_cbc` | function | `src/webcrypto.c:259` | `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, s...` |
| `wcr_aes_ctr` | function | `src/webcrypto.c:277` | `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits,      ...` |
| `wcr_aes_gcm` | function | `src/webcrypto.c:218` | `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,       ...` |
| `wcr_ec_check` | function | `src/webcrypto.c:96` | `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen)` |
| `wcr_ec_generate` | function | `src/webcrypto.c:88` | `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q)` |
| `wcr_ec_pair_check` | function | `src/webcrypto.c:103` | `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q)` |
| `wcr_ecdh` | function | `src/webcrypto.c:110` | `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z)` |
| `wcr_ecdsa_sign` | function | `src/webcrypto.c:153` | `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q,                  ...` |
| `wcr_ecdsa_verify` | function | `src/webcrypto.c:170` | `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n,    ...` |
| `wcr_hash_len` | function | `src/webcrypto.c:23` | `size_t wcr_hash_len(wcr_hash h)` |
| `wcr_hkdf` | function | `src/webcrypto.c:303` | `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn,           ...` |
| `wcr_hmac` | function | `src/webcrypto.c:200` | `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *...` |
| `wcr_pbkdf2` | function | `src/webcrypto.c:323` | `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn,         ...` |
| `wcr_pkcs8_decode` | function | `src/webcrypto.c:377` | `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q)` |

Next: [SYMBOLS_p24.md](SYMBOLS_p24.md)
