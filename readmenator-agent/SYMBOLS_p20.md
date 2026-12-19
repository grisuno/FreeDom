# Symbols (page 20 of 28)
Previous: [SYMBOLS_p19.md](SYMBOLS_p19.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `write_opens` | function | `src/tab_internal.h:475` | `int write_opens(int wfd, child_state *cs);` |
| `write_scroll` | function | `src/tab_internal.h:468` | `int write_scroll(int wfd, child_state *cs);` |
| `write_storage` | function | `src/tab_internal.h:474` | `int write_storage(int wfd, child_state *cs);` |
| `write_view` | function | `src/tab_internal.h:433` | `int write_view(int wfd, const pv_view *v);` |
| `write_ws` | function | `src/tab_internal.h:473` | `int write_ws(int wfd, child_state *cs);` |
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
| `TSH_BLANK_GLYPH` | macro | `src/text_shape.c:815` | `#define TSH_BLANK_GLYPH` |
| `TSH_CACHE_SLOTS` | macro | `src/text_shape.c:37` | `#define TSH_CACHE_SLOTS` |
| `TSH_FB_BLOCKS` | macro | `src/text_shape.c:858` | `#define TSH_FB_BLOCKS` |
| `TSH_FB_CP_SLOTS` | macro | `src/text_shape.c:875` | `#define TSH_FB_CP_SLOTS` |
| `TSH_FB_SLOTS` | macro | `src/text_shape.c:857` | `#define TSH_FB_SLOTS` |
| `TSH_MAX_FONT_BYTES` | macro | `src/text_shape.c:33` | `#define TSH_MAX_FONT_BYTES` |
| `TSH_MAX_RUNS` | macro | `src/text_shape.c:1060` | `#define TSH_MAX_RUNS` |
| `TSH_MEASURE_SLOTS` | macro | `src/text_shape.c:1133` | `#define TSH_MEASURE_SLOTS` |
| `TSH_MEASURE_TEXT_MAX` | macro | `src/text_shape.c:1134` | `#define TSH_MEASURE_TEXT_MAX` |
| `TSH_SUBS_MAX` | macro | `src/text_shape.c:600` | `#define TSH_SUBS_MAX` |
| `TSH_VAR_AXES_MAX` | macro | `src/text_shape.c:313` | `#define TSH_VAR_AXES_MAX` |
| `TSH_WEB_SLOTS` | macro | `src/text_shape.c:272` | `#define TSH_WEB_SLOTS` |
| `TSH_WGHT_BOLD` | macro | `src/text_shape.c:312` | `#define TSH_WGHT_BOLD` |
| `TSH_WGHT_REGULAR` | macro | `src/text_shape.c:311` | `#define TSH_WGHT_REGULAR` |
| `_POSIX_C_SOURCE` | macro | `src/text_shape.c:12` | `#define _POSIX_C_SOURCE` |
| `ascii_ieq` | function | `src/text_shape.c:531` | `static int ascii_ieq(const char *a, const char *b)` |
| `backend_init` | function | `src/text_shape.c:119` | `static int backend_init(void)` |
| `blob` | function | `src/text_shape.c:372` | `* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare...` |
| `cairo_owning` | function | `src/text_shape.c:170` | `static cairo_font_face_t *cairo_owning(FT_Face ft, unsigned char *bytes)` |
| `characters` | function | `src/text_shape.c:190` | `* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e...` |
| `cover_cp` | function | `src/text_shape.c:1013` | `static int cover_cp(unsigned cp, void *vctx)` |
| `entry_apply_size` | function | `src/text_shape.c:66` | `static void entry_apply_size(tsh_entry *e, double px)` |
| `entry_free` | function | `src/text_shape.c:520` | `static void entry_free(tsh_entry *e)` |
| `entry_opsz_for` | function | `src/text_shape.c:57` | `static int entry_opsz_for(const tsh_entry *e, double px)` |
| `face` | type_alias | `src/text_shape.c:154` | `typedef struct ft_owned { FT_Face face;` |
| `fb_clear` | function | `src/text_shape.c:884` | `static void fb_clear(void)` |
| `fb_entry` | function | `src/text_shape.c:926` | `static tsh_entry *fb_entry(unsigned cp, int bold)` |
| `fb_entry_uncached` | function | `src/text_shape.c:943` | `static tsh_entry *fb_entry_uncached(unsigned cp, int bold)` |
| `fb_match_covering` | function | `src/text_shape.c:904` | `static FcPattern *fb_match_covering(FcPattern *pat, FcCharSet *cs)` |
| `fc_installed` | function | `src/text_shape.c:586` | `static int fc_installed(const char *name, void *ctx)` |
| `fc_resolve` | function | `src/text_shape.c:629` | `static int fc_resolve(const char *name, char *out, size_t cap, void *ctx)` |
| `file` | type_alias | `src/text_shape.c:859` | `typedef struct tsh_fb { char file[512];` |
| `ft` | type_alias | `src/text_shape.c:107` | `typedef struct ft_lib { FT_Library ft;` |
| `ft_lib` | struct | `src/text_shape.c:107` | `` |
| `ft_owned` | struct | `src/text_shape.c:155` | `` |
| `ft_owned_free` | function | `src/text_shape.c:161` | `static void ft_owned_free(void *p)` |
| `generic_name` | function | `src/text_shape.c:93` | `static const char *generic_name(int family)` |
| `get_entry` | function | `src/text_shape.c:256` | `static tsh_entry *get_entry(int family, int bold, int italic)` |
| `get_entry_ex` | function | `src/text_shape.c:732` | `static tsh_entry *get_entry_ex(const tsh_font *f)` |
| `is_private_use` | function | `src/text_shape.c:818` | `static int is_private_use(unsigned cp)` |
| `key_weight` | function | `src/text_shape.c:405` | `static double key_weight(int bold)` |
| `lfam_index` | function | `src/text_shape.c:685` | `static int lfam_index(const char *fam)` |
| `lib_unref` | function | `src/text_shape.c:113` | `static void lib_unref(ft_lib *l)` |
| `load_entry` | function | `src/text_shape.c:252` | `static int load_entry(tsh_entry *e, int family, int bold, int italic)` |
| `load_entry_file` | function | `src/text_shape.c:223` | `static int load_entry_file(tsh_entry *e, const char *path, int index)` |
| `load_entry_named` | function | `src/text_shape.c:193` | `static int load_entry_named(tsh_entry *e, const char *fam, int bold, int italic)` |
| `loaded` | type_alias | `src/text_shape.c:38` | `typedef struct tsh_entry { int loaded;` |
| `local_clear` | function | `src/text_shape.c:674` | `static void local_clear(void)` |
| `local_entry` | function | `src/text_shape.c:712` | `static tsh_entry *local_entry(int handle, int bold, int italic)` |
| `name` | type_alias | `src/text_shape.c:657` | `typedef struct tsh_lfam { char name[TSH_FAMILY_MAX];` |
| `read_font_file` | function | `src/text_shape.c:139` | `static unsigned char *read_font_file(const char *path, long *out_n)` |
| `rides_previous` | function | `src/text_shape.c:823` | `static int rides_previous(unsigned cp)` |
| `shape_entry` | function | `src/text_shape.c:1027` | `static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,             ...` |
| `shape_runs` | function | `src/text_shape.c:1064` | `static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,                ...` |
| `slice` | function | `src/text_shape.c:295` | `* woff2 slice (spec/webfont.md);` |
| `tsh_cover_ctx` | struct | `src/text_shape.c:1004` | `` |
| `tsh_draw` | function | `src/text_shape.c:1180` | `tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,                     double x, doub...` |
| `tsh_entry` | struct | `src/text_shape.c:39` | `` |
| `tsh_face` | function | `src/text_shape.c:1187` | `cairo_font_face_t *tsh_face(const tsh_font *f)` |
| `tsh_face_generation` | function | `src/text_shape.c:410` | `unsigned tsh_face_generation(void)` |
| `tsh_family_is_generic` | function | `src/text_shape.c:540` | `int tsh_family_is_generic(const char *name)` |
| `tsh_fb` | struct | `src/text_shape.c:860` | `` |
| `tsh_fb_cp` | struct | `src/text_shape.c:876` | `` |
| `tsh_lfam` | struct | `src/text_shape.c:658` | `` |
| `tsh_llist` | struct | `src/text_shape.c:664` | `` |
| `tsh_local_handle` | function | `src/text_shape.c:693` | `int tsh_local_handle(const char *list)` |
| `tsh_measure` | function | `src/text_shape.c:1145` | `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)` |
| `tsh_measure_slot` | struct | `src/text_shape.c:1135` | `` |
| `tsh_pick_family` | function | `src/text_shape.c:573` | `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,         ...` |
| `tsh_pick_from_list` | function | `src/text_shape.c:552` | `int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,                   ...` |
| `tsh_ready` | function | `src/text_shape.c:744` | `int tsh_ready(void)` |
| `tsh_segment` | function | `src/text_shape.c:831` | `int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,                 tsh_...` |
| `tsh_shape` | function | `src/text_shape.c:749` | `tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,                 ...` |
| `tsh_shutdown` | function | `src/text_shape.c:1193` | `void tsh_shutdown(void)` |
| `tsh_web` | struct | `src/text_shape.c:274` | `` |
| `tsh_webfont_clear` | function | `src/text_shape.c:471` | `void tsh_webfont_clear(void)` |
| `tsh_webfont_register` | function | `src/text_shape.c:412` | `int tsh_webfont_register(const char *name,                          const unsigned char *bytes, s...` |
| `used` | type_alias | `src/text_shape.c:273` | `typedef struct tsh_web { int used;` |
| `utf8_next` | function | `src/text_shape.c:799` | `static unsigned utf8_next(const char *s, size_t n, size_t *len)` |
| `web_entry_free` | function | `src/text_shape.c:285` | `static void web_entry_free(tsh_web *w)` |
| `web_find` | function | `src/text_shape.c:515` | `static tsh_entry *web_find(unsigned h, int bold, int italic)` |
| `web_magic_ok` | function | `src/text_shape.c:296` | `static int web_magic_ok(const unsigned char *b, size_t n)` |
| `web_make_entry` | function | `src/text_shape.c:353` | `static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, double weight,...` |
| `web_slot` | function | `src/text_shape.c:477` | `static tsh_entry *web_slot(unsigned h, int bold, int italic)` |
| `web_weighted` | function | `src/text_shape.c:491` | `static tsh_entry *web_weighted(unsigned face, int bold, int italic)` |
| `cut` | function | `src/textfield.c:49` | `static void cut(tf_field *f, size_t from, size_t to)` |
| `tf_backspace` | function | `src/textfield.c:55` | `void tf_backspace(tf_field *f)` |
| `tf_clear` | function | `src/textfield.c:22` | `void tf_clear(tf_field *f)` |
| `tf_cursor` | function | `src/textfield.c:91` | `size_t tf_cursor(const tf_field *f)` |
| `tf_delete` | function | `src/textfield.c:62` | `void tf_delete(tf_field *f)` |
| `tf_end` | function | `src/textfield.c:78` | `void tf_end(tf_field *f)` |
| `tf_home` | function | `src/textfield.c:73` | `void tf_home(tf_field *f)` |
| `tf_insert` | function | `src/textfield.c:37` | `tf_status tf_insert(tf_field *f, char c)` |
| `tf_len` | function | `src/textfield.c:87` | `size_t tf_len(const tf_field *f)` |
| `tf_move` | function | `src/textfield.c:67` | `void tf_move(tf_field *f, long delta)` |
| `tf_set` | function | `src/textfield.c:26` | `tf_status tf_set(tf_field *f, const char *s)` |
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
| `url_is_extension` | function | `src/url.c:718` | `int url_is_extension(const char *s)` |
| `url_is_file` | function | `src/url.c:525` | `int url_is_file(const char *s)` |
| `url_is_https` | function | `src/url.c:73` | `int url_is_https(const char *s)` |
| `url_omnibox` | function | `src/url.c:309` | `url_status url_omnibox(const char *input, url_omni_kind *kind, char *out, size_t outsz)` |
| `url_remove_dot_segments` | function | `src/url.c:109` | `url_status url_remove_dot_segments(const char *path, char *out, size_t outsz)` |
| `url_resolve_extension` | function | `src/url.c:725` | `url_status url_resolve_extension(const char *base, const char *ref, char *out, size_t outsz)` |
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
| `wcr_pkcs8_encode` | function | `src/webcrypto.c:363` | `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, s...` |
| `wcr_point_len` | function | `src/webcrypto.c:22` | `size_t wcr_point_len(wcr_curve c)` |
| `wcr_prime` | function | `src/webcrypto.c:395` | `void wcr_prime(void)` |
| `wcr_random` | function | `src/webcrypto.c:25` | `int wcr_random(uint8_t *out, size_t n)` |
| `wcr_scalar_len` | function | `src/webcrypto.c:21` | `size_t wcr_scalar_len(wcr_curve c)` |
| `wcr_spki_decode` | function | `src/webcrypto.c:348` | `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q)` |
| `wcr_spki_encode` | function | `src/webcrypto.c:335` | `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len)` |
| `SLIT` | macro | `src/webext.c:774` | `#define SLIT(s, lit)` |
| `SLIT` | function | `src/webext.c:798` | `SLIT(&s, "(function()` |
| `WX_HDR` | macro | `src/webext.c:11` | `#define WX_HDR` |
| `WX_ID_MAX` | macro | `src/webext.c:10` | `#define WX_ID_MAX` |
| `WX_ITEM_HDR` | macro | `src/webext.c:12` | `#define WX_ITEM_HDR` |
| `WX_MAX_PATH_LEN` | macro | `src/webext.c:9` | `#define WX_MAX_PATH_LEN` |
| `WX_MAX_PATTERN_LEN` | macro | `src/webext.c:8` | `#define WX_MAX_PATTERN_LEN` |
| `any_glob` | function | `src/webext.c:173` | `static int any_glob(const wx_list *l, const char *url)` |
| `any_pattern` | function | `src/webext.c:168` | `static int any_pattern(const wx_list *l, const char *url)` |
| `cscript_free` | function | `src/webext.c:220` | `static void cscript_free(wx_cscript *c)` |
| `dup_n` | function | `src/webext.c:16` | `static char *dup_n(const char *s, size_t n)` |
| `eq_ci` | function | `src/webext.c:27` | `static int eq_ci(const char *a, size_t al, const char *b, size_t bl)` |
| `gecko_id` | function | `src/webext.c:269` | `static const char *gecko_id(const jsl_doc *d, int root)` |
| `has_permission` | function | `src/webext.c:294` | `static int has_permission(const jsl_doc *d, int root, const char *a, const char *b)` |
| `ident_ok` | function | `src/webext.c:776` | `static int ident_ok(const char *c)` |
| `le32` | function | `src/webext.c:505` | `static void le32(uint8_t *p, uint32_t v)` |
| `list_free` | function | `src/webext.c:33` | `static void list_free(wx_list *l)` |
| `lower` | function | `src/webext.c:25` | `static char lower(char c)` |
| `message_of` | function | `src/webext.c:464` | `static const char *message_of(const jsl_doc *d, const char *name, size_t nl)` |
| `name_char` | function | `src/webext.c:460` | `static int name_char(char c)` |
| `page_path` | function | `src/webext.c:365` | `static char *page_path(const jsl_doc *d, int obj, const char *key, int *oom)` |
| `rd32` | function | `src/webext.c:506` | `static uint32_t rd32(const uint8_t *p)` |
| `read_cscript` | function | `src/webext.c:226` | `static int read_cscript(const jsl_doc *d, int o, wx_cscript *c)` |
| `read_dnr` | function | `src/webext.c:306` | `static int read_dnr(const jsl_doc *d, int root, wx_manifest *m)` |
| `read_pages` | function | `src/webext.c:377` | `static int read_pages(const jsl_doc *d, int root, wx_manifest *m)` |
| `sanitized_id` | function | `src/webext.c:248` | `static char *sanitized_id(const char *s, int braces)` |
| `sbuf` | struct | `src/webext.c:756` | `` |
| `scheme_is` | function | `src/webext.c:108` | `static int scheme_is(const url_parts *u, const char *s)` |
| `split_url` | function | `src/webext.c:80` | `static int split_url(const char *url, url_parts *u)` |
| `sput` | function | `src/webext.c:758` | `static void sput(sbuf *s, const char *t, size_t l)` |
| `star_match` | function | `src/webext.c:41` | `static int star_match(const char *p, size_t pl, const char *s, size_t sl, int qmark)` |
| `text_field` | function | `src/webext.c:262` | `static char *text_field(const jsl_doc *d, int root, const char *key)` |
| `url_no_fragment` | function | `src/webext.c:166` | `static size_t url_no_fragment(const char *url)` |
| `url_parts` | struct | `src/webext.c:74` | `` |
| `web_scheme` | function | `src/webext.c:110` | `static int web_scheme(const url_parts *u)` |
| `wx_buf_add` | function | `src/webext.c:512` | `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, si...` |
| `wx_buf_free` | function | `src/webext.c:510` | `void wx_buf_free(wx_buf *b)` |
| `wx_buf_init` | function | `src/webext.c:508` | `void wx_buf_init(wx_buf *b)` |
| `wx_buf_mark` | function | `src/webext.c:540` | `size_t wx_buf_mark(const wx_buf *b, uint32_t *count)` |
| `wx_buf_rollback` | function | `src/webext.c:545` | `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count)` |
| `wx_buf_take` | function | `src/webext.c:551` | `uint8_t *wx_buf_take(wx_buf *b, size_t *len)` |
| `wx_bundle_decode` | function | `src/webext.c:579` | `int wx_bundle_decode(const uint8_t *p, size_t n, wx_item *items, size_t cap, size_t *count)` |
| `wx_bundle_ext_mask` | function | `src/webext.c:562` | `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n)` |
| `wx_cscript_applies` | function | `src/webext.c:182` | `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame)` |
| `wx_ext_url` | function | `src/webext.c:390` | `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap)` |
| `wx_glob` | function | `src/webext.c:161` | `int wx_glob(const char *glob, const char *url)` |
| `wx_i18n_expand` | function | `src/webext.c:474` | `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen)` |
| `wx_js_program` | function | `src/webext.c:827` | `char *wx_js_program(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, size_t *len)` |
| `wx_js_program_ch` | function | `src/webext.c:785` | `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at,           ...` |
| `wx_manifest_free` | function | `src/webext.c:279` | `void wx_manifest_free(wx_manifest *m)` |
| `wx_manifest_parse` | function | `src/webext.c:417` | `wx_status wx_manifest_parse(const char *text, size_t len, const char *fallback_id, wx_manifest *out)` |
| `wx_match_pattern` | function | `src/webext.c:114` | `int wx_match_pattern(const char *pattern, const char *url)` |
| `wx_path_ok` | function | `src/webext.c:55` | `int wx_path_ok(const char *rel)` |
| `WXS_ID_CAP` | macro | `src/webext_store.c:56` | `#define WXS_ID_CAP` |
| `WXS_MAX_REDIRECTS` | macro | `src/webext_store.c:55` | `#define WXS_MAX_REDIRECTS` |
| `WXS_MAX_RULES_FILE` | macro | `src/webext_store.c:54` | `#define WXS_MAX_RULES_FILE` |
| `_GNU_SOURCE` | macro | `src/webext_store.c:1` | `#define _GNU_SOURCE` |
| `dfd` | type_alias | `src/webext_store.c:32` | `typedef struct wxs_src { int dfd;` |
| `dnr_type_of` | function | `src/webext_store.c:541` | `static dnr_type dnr_type_of(int dest)` |
| `dyn_free` | function | `src/webext_store.c:147` | `static void dyn_free(wxs_dyn *d)` |
| `entries_free` | function | `src/webext_store.c:139` | `static void entries_free(wxs_entry *en, const wx_manifest *m)` |
| `ext_free` | function | `src/webext_store.c:154` | `static void ext_free(wxs_ext *x)` |
| `files_free` | function | `src/webext_store.c:131` | `static void files_free(wxs_file *f, size_t n)` |
| `load_into` | function | `src/webext_store.c:370` | `static void load_into(wxs_store *s, const char *root)` |
| `load_one` | function | `src/webext_store.c:299` | `static int load_one(wxs_store *s, int rootfd, const char *name, wxs_ext *x)` |
| `m` | type_alias | `src/webext_store.c:36` | `typedef struct wxs_ext { wx_manifest m;` |
| `m` | type_alias | `src/webext_store.c:60` | `typedef struct wxs_dyn { wx_manifest m;` |
| `messages_of` | function | `src/webext_store.c:183` | `static char *messages_of(const wxs_src *src, const wx_manifest *m, size_t *len)` |
| `name_cmp` | function | `src/webext_store.c:368` | `static int name_cmp(const void *a, const void *b)` |
| `net_build` | function | `src/webext_store.c:245` | `static dnr_engine *net_build(const wxs_store *s, int verbose)` |
| `net_start` | function | `src/webext_store.c:294` | `static void net_start(wxs_store *s)` |
| `package_suffix` | function | `src/webext_store.c:200` | `static const char *package_suffix(const char *name)` |
| `read_beneath` | function | `src/webext_store.c:77` | `static char *read_beneath(int dirfd, const char *rel, size_t cap, size_t *len)` |
| `read_list` | function | `src/webext_store.c:170` | `static wxs_file *read_list(const wxs_src *src, const wx_list *l)` |
| `src_close` | function | `src/webext_store.c:237` | `static void src_close(wxs_src *src, char *pkg)` |
| `src_read` | function | `src/webext_store.c:122` | `static char *src_read(const wxs_src *s, const char *rel, size_t cap, size_t *len)` |
| `store_new` | function | `src/webext_store.c:397` | `static wxs_store *store_new(void)` |
| `war_extend` | function | `src/webext_store.c:269` | `static void war_extend(wxs_store *s, const dnr_engine *e)` |
| `wxs_apply_api` | function | `src/webext_store.c:774` | `int wxs_apply_api(wxs_store *s, const xa_state *api, size_t ext, const xa_result *res)` |
| `wxs_bg_bundle` | function | `src/webext_store.c:676` | `uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len)` |
| `wxs_bg_doc` | function | `src/webext_store.c:741` | `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len)` |
| `wxs_bundle_for` | function | `src/webext_store.c:454` | `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len)` |
| `wxs_count` | function | `src/webext_store.c:432` | `size_t wxs_count(const wxs_store *s)` |
| `wxs_dyn` | struct | `src/webext_store.c:60` | `` |
| `wxs_entry` | struct | `src/webext_store.c:26` | `` |
| `wxs_ext` | struct | `src/webext_store.c:37` | `` |
| `wxs_ext_applies` | function | `src/webext_store.c:486` | `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame)` |
| `wxs_ext_id` | function | `src/webext_store.c:663` | `const char *wxs_ext_id(const wxs_store *s, size_t ext)` |
| `wxs_ext_index` | function | `src/webext_store.c:693` | `size_t wxs_ext_index(const wxs_store *s, const char *id)` |
| `wxs_file` | struct | `src/webext_store.c:21` | `` |
| `wxs_free` | function | `src/webext_store.c:651` | `void wxs_free(wxs_store *s)` |
| `wxs_id` | function | `src/webext_store.c:433` | `const char *wxs_id(const wxs_store *s, size_t i)` |
| `wxs_is_disabled` | function | `src/webext_store.c:392` | `int wxs_is_disabled(const char *name)` |
| `wxs_load_dirs` | function | `src/webext_store.c:419` | `wxs_store *wxs_load_dirs(const hcf_dirs *dirs)` |
| `wxs_load_root` | function | `src/webext_store.c:411` | `wxs_store *wxs_load_root(const char *root)` |
| `wxs_manifest_json` | function | `src/webext_store.c:498` | `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len)` |
| `wxs_mime_of` | function | `src/webext_store.c:580` | `const char *wxs_mime_of(const char *path)` |
| `wxs_name` | function | `src/webext_store.c:434` | `const char *wxs_name(const wxs_store *s, size_t i)` |
| `wxs_net_decide` | function | `src/webext_store.c:557` | `dnr_result wxs_net_decide(const wxs_store *s, const char *url, const char *initiator, int dest, c...` |
| `wxs_net_rule_count` | function | `src/webext_store.c:596` | `size_t wxs_net_rule_count(const wxs_store *s)` |
| `wxs_options` | function | `src/webext_store.c:704` | `const char *wxs_options(const wxs_store *s, size_t ext)` |
| `wxs_page_bundle` | function | `src/webext_store.c:708` | `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, size_t *len)` |
| `wxs_page_read` | function | `src/webext_store.c:723` | `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const...` |
| `wxs_popup` | function | `src/webext_store.c:700` | `const char *wxs_popup(const wxs_store *s, size_t ext)` |
| `wxs_read` | function | `src/webext_store.c:667` | `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len)` |
| `wxs_redirect_body` | function | `src/webext_store.c:567` | `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len)` |
| `wxs_set_dynamic` | function | `src/webext_store.c:505` | `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len)` |
| `wxs_set_net` | function | `src/webext_store.c:605` | `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len,               ...` |
| `wxs_src` | struct | `src/webext_store.c:32` | `` |
| `wxs_store` | struct | `src/webext_store.c:66` | `` |
| `wxs_styles` | function | `src/webext_store.c:475` | `int wxs_styles(const wxs_store *s, const char *url, int is_frame)` |
| `candidates` | function | `src/webfont.c:7` | `* understanding just far enough to find candidates (family + first url() per * src entry + weight/style descriptors);` |
| `ci_eq_span` | function | `src/webfont.c:28` | `static int ci_eq_span(const char *s, size_t n, const char *kw)` |
| `emit` | function | `src/webfont.c:129` | `static void emit(wf_list *out, const char *family,                  const char *url, size_t ulen,...` |
| `emit_data` | function | `src/webfont.c:146` | `static void emit_data(wf_list *out, const char *family,                       const char *span, s...` |
| `emit_family_format` | function | `src/webfont.c:101` | `static void emit_family_format(wf_ref *r, const char *family, const char *format)` |
| `emit_slot` | function | `src/webfont.c:86` | `static wf_ref *emit_slot(wf_list *out)` |
| `has_face` | function | `src/webfont.c:219` | `static int has_face(const wf_list *l, const char *family, int bold, int italic)` |
| `is_ws` | function | `src/webfont.c:19` | `static int is_ws(char c)` |
| `lower_ch` | function | `src/webfont.c:23` | `static int lower_ch(char c)` |
| `lower_ch` | function | `src/webfont.c:368` | `&& lower_ch(s[k]) == 's' && k + 3 < bend                 && lower_ch(s[k + 1]) == 'r' && lower_ch...` |
| `range_covers` | function | `src/webfont.c:199` | `static int range_covers(const char *s, size_t n, unsigned long cp)` |
| `range_hex` | function | `src/webfont.c:181` | `static size_t range_hex(const char *s, size_t n, unsigned long *lo, unsigned long *hi)` |
| `scan_face_block` | function | `src/webfont.c:230` | `static void scan_face_block(const char *s, size_t bstart, size_t bend,                           ...` |
| `span_is_data` | function | `src/webfont.c:117` | `static int span_is_data(const char *span, size_t slen)` |
| `wf_list_free` | function | `src/webfont.c:49` | `void wf_list_free(wf_list *l)` |
| `wf_ref_move` | function | `src/webfont.c:64` | `void wf_ref_move(wf_ref *dst, wf_ref *src)` |
| `wf_scan` | function | `src/webfont.c:484` | `int wf_scan(const char *css, size_t len, wf_list *out)` |
| `wf_supported_format` | function | `src/webfont.c:74` | `int wf_supported_format(const char *fmt)` |
| `WF_DATA_URL_MAX` | macro | `src/webfont_load.c:93` | `#define WF_DATA_URL_MAX` |
| `ctype_ok` | function | `src/webfont_load.c:25` | `static int ctype_ok(const char *ct)` |
| `document_pass` | function | `src/webfont_load.c:245` | `static int document_pass(wf_fetch_fn fetch, void *fctx, const char *page_url,                    ...` |
| `fetch` | type_alias | `src/webfont_load.c:57` | `typedef struct wf_cursor { wf_fetch_fn fetch;` |
| `hash` | type_alias | `src/webfont_load.c:47` | `typedef struct wf_key { unsigned hash;` |
| `here` | function | `src/webfont_load.c:23` | `* filtered here (a "" hint may still name one);` |
| `key_find` | function | `src/webfont_load.c:68` | `static int key_find(wf_key *keys, size_t nkeys, unsigned h, int b, int i)` |
| `process_refs` | function | `src/webfont_load.c:181` | `static void process_refs(wf_cursor *cur, const wf_ref *refs, size_t nrefs, const char *base_url)` |
| `ref` | function | `src/webfont_load.c:173` | `* their ref (the register call copies what it keeps). */ if (!is_data) free(fbytes);` |
| `scan_inline` | function | `src/webfont_load.c:194` | `static void scan_inline(const char *html, size_t len, const char *page_url,                      ...` |
| `wf_cursor` | struct | `src/webfont_load.c:57` | `` |
| `wf_key` | struct | `src/webfont_load.c:47` | `` |
| `wf_load_document` | function | `src/webfont_load.c:280` | `int wf_load_document(wf_fetch_fn fetch, void *fctx, const char *page_url,                      co...` |
| `wf_prefetch_document` | function | `src/webfont_load.c:286` | `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url,                    ...` |

Next: [SYMBOLS_p21.md](SYMBOLS_p21.md)
