# Symbols (page 15 of 23)
Previous: [SYMBOLS_p14.md](SYMBOLS_p14.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `checkbox` | function | `src/settings_page.c:209` | `static void checkbox(stp_buf *o, const char *name, int on, const char *label, const char *sub)` |
| `decode` | function | `src/settings_page.c:439` | `static int decode(const char *s, size_t n, char *out, size_t cap)` |
| `hexval` | function | `src/settings_page.c:430` | `static int hexval(char c)` |
| `is_identity_key` | function | `src/settings_page.c:487` | `static int is_identity_key(const char *k)` |
| `is_lower_hex` | function | `src/settings_page.c:98` | `static int is_lower_hex(char c)` |
| `open_form` | function | `src/settings_page.c:202` | `static void open_form(stp_buf *o, const stp_state *s, const char *marker)` |
| `open_section` | function | `src/settings_page.c:224` | `static void open_section(stp_buf *o, const stp_state *s, stp_cat c)` |
| `put` | function | `src/settings_page.c:24` | `static void put(stp_buf *o, const char *s)` |
| `put_esc` | function | `src/settings_page.c:44` | `static void put_esc(stp_buf *o, const char *s)` |
| `putf` | function | `src/settings_page.c:33` | `static void putf(stp_buf *o, const char *fmt, ...)` |
| `radio` | function | `src/settings_page.c:216` | `static void radio(stp_buf *o, const char *name, const char *value, int on, const char *label,    ...` |
| `section_about` | function | `src/settings_page.c:362` | `static void section_about(stp_buf *o, const stp_state *s)` |
| `section_general` | function | `src/settings_page.c:230` | `static void section_general(stp_buf *o, const stp_state *s)` |
| `section_identity` | function | `src/settings_page.c:325` | `static void section_identity(stp_buf *o, const stp_state *s, const idn_config *id)` |
| `section_network` | function | `src/settings_page.c:306` | `static void section_network(stp_buf *o, const stp_state *s)` |
| `section_privacy` | function | `src/settings_page.c:255` | `static void section_privacy(stp_buf *o, const stp_state *s, const idn_config *id)` |
| `stp_box` | struct | `src/settings_page.c:458` | `` |
| `stp_buf` | struct | `src/settings_page.c:18` | `` |
| `stp_cat_from_name` | function | `src/settings_page.c:85` | `stp_cat stp_cat_from_name(const char *name, size_t n)` |
| `stp_cat_info` | struct | `src/settings_page.c:60` | `` |
| `stp_cat_name` | function | `src/settings_page.c:92` | `const char *stp_cat_name(stp_cat c)` |
| `stp_parse` | function | `src/settings_page.c:498` | `void stp_parse(const char *query, const char *token, stp_changes *out)` |
| `stp_render` | function | `src/settings_page.c:389` | `size_t stp_render(const stp_state *s, char *out, size_t cap)` |
| `stp_token_from_bytes` | function | `src/settings_page.c:114` | `void stp_token_from_bytes(const unsigned char bytes[STP_TOKEN_LEN / 2], char out[STP_TOKEN_LEN + 1])` |
| `stp_token_ok` | function | `src/settings_page.c:107` | `int stp_token_ok(const char *a, const char *b)` |
| `text_field` | function | `src/settings_page.c:319` | `static void text_field(stp_buf *o, const char *label, const char *name, const char *value)` |
| `token_shape` | function | `src/settings_page.c:100` | `static int token_shape(const char *t)` |
| `ROL32` | macro | `src/sha2.c:9` | `#define ROL32(x, n)` |
| `ROR32` | macro | `src/sha2.c:8` | `#define ROR32(x, n)` |
| `ROR64` | macro | `src/sha2.c:10` | `#define ROR64(x, n)` |
| `be32` | function | `src/sha2.c:40` | `static uint32_t be32(const uint8_t *p)` |
| `be64` | function | `src/sha2.c:43` | `static uint64_t be64(const uint8_t *p)` |
| `ieq` | function | `src/sha2.c:22` | `static int ieq(const char *a, const char *b)` |
| `pad_tail` | function | `src/sha2.c:49` | `static size_t pad_tail(uint8_t *blk, size_t bs, size_t lenbytes, const uint8_t *tail, size_t tl, ...` |
| `put32` | function | `src/sha2.c:44` | `static void put32(uint8_t *p, uint32_t v)` |
| `put64` | function | `src/sha2.c:45` | `static void put64(uint8_t *p, uint64_t v)` |
| `sha1_block` | function | `src/sha2.c:61` | `static void sha1_block(uint32_t h[5], const uint8_t *p)` |
| `sha256_block` | function | `src/sha2.c:88` | `static void sha256_block(uint32_t h[8], const uint8_t *p)` |
| `sha512_block` | function | `src/sha2.c:131` | `static void sha512_block(uint64_t h[8], const uint8_t *p)` |
| `sha_alg_from_name` | function | `src/sha2.c:31` | `int sha_alg_from_name(const char *name, sha_alg *out)` |
| `sha_digest` | function | `src/sha2.c:152` | `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out)` |
| `sha_digest_len` | function | `src/sha2.c:12` | `size_t sha_digest_len(sha_alg alg)` |
| `shc_acquire` | function | `src/sheet_cache.c:155` | `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)` |
| `shc_cache` | struct | `src/sheet_cache.c:30` | `` |
| `shc_css` | function | `src/sheet_cache.c:107` | `const css_sheet *shc_css(const shc_sheet *s)` |
| `shc_dup` | function | `src/sheet_cache.c:72` | `static char *shc_dup(const char *src, size_t len)` |
| `shc_free` | function | `src/sheet_cache.c:101` | `void shc_free(shc_cache *c)` |
| `shc_key_matches` | function | `src/sheet_cache.c:117` | `static int shc_key_matches(const shc_sheet *s, const shc_key *k)` |
| `shc_key_store` | function | `src/sheet_cache.c:136` | `static int shc_key_store(shc_sheet *s, const shc_key *k)` |
| `shc_new` | function | `src/sheet_cache.c:89` | `shc_cache *shc_new(size_t max_text_bytes)` |
| `shc_probe` | struct | `src/sheet_cache.c:39` | `` |
| `shc_probe_match` | function | `src/sheet_cache.c:47` | `static int shc_probe_match(void *ctx, const struct css_sel *sel)` |
| `shc_queries_free` | function | `src/sheet_cache.c:67` | `static void shc_queries_free(shc_query *q, size_t n)` |
| `shc_query` | struct | `src/sheet_cache.c:12` | `` |
| `shc_release` | function | `src/sheet_cache.c:96` | `void shc_release(shc_sheet *s)` |
| `shc_sheet` | struct | `src/sheet_cache.c:17` | `` |
| `shc_sheet_destroy` | function | `src/sheet_cache.c:81` | `static void shc_sheet_destroy(shc_sheet *s)` |
| `shc_stats_get` | function | `src/sheet_cache.c:111` | `void shc_stats_get(const shc_cache *c, shc_stats *out)` |
| `sms_active` | function | `src/smooth_scroll.c:64` | `int sms_active(const sms_state *s)` |
| `sms_goal` | function | `src/smooth_scroll.c:59` | `double sms_goal(const sms_state *s)` |
| `sms_init` | function | `src/smooth_scroll.c:7` | `void sms_init(sms_state *s, double pos)` |
| `sms_jump` | function | `src/smooth_scroll.c:15` | `void sms_jump(sms_state *s, double pos)` |
| `sms_retarget` | function | `src/smooth_scroll.c:21` | `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms)` |
| `sms_sample` | function | `src/smooth_scroll.c:35` | `double sms_sample(sms_state *s, double now_ms)` |
| `_GNU_SOURCE` | macro | `src/subreq_batch.c:2` | `#define _GNU_SOURCE` |
| `all_done_locked` | function | `src/subreq_batch.c:164` | `static int all_done_locked(const sqb *b)` |
| `batch_destroy` | function | `src/subreq_batch.c:58` | `static void batch_destroy(sqb *b)` |
| `dup_n` | function | `src/subreq_batch.c:37` | `static char *dup_n(const char *s, size_t n)` |
| `job_free` | function | `src/subreq_batch.c:51` | `static void job_free(sqb_job *j)` |
| `job_main` | function | `src/subreq_batch.c:65` | `static void *job_main(void *arg)` |
| `res_clear` | function | `src/subreq_batch.c:46` | `static void res_clear(sqb_res *r)` |
| `sqb` | struct | `src/subreq_batch.c:23` | `` |
| `sqb_abandon` | function | `src/subreq_batch.c:224` | `void sqb_abandon(sqb *b)` |
| `sqb_count` | function | `src/subreq_batch.c:154` | `size_t sqb_count(const sqb *b)` |
| `sqb_free` | function | `src/subreq_batch.c:247` | `void sqb_free(sqb *b)` |
| `sqb_job` | struct | `src/subreq_batch.c:11` | `` |
| `sqb_new` | function | `src/subreq_batch.c:97` | `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx)` |
| `sqb_new_owned` | function | `src/subreq_batch.c:101` | `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *))` |
| `sqb_remove` | function | `src/subreq_batch.c:191` | `void sqb_remove(sqb *b, const size_t *idx, size_t k)` |
| `sqb_reset` | function | `src/subreq_batch.c:217` | `void sqb_reset(sqb *b)` |
| `sqb_result` | function | `src/subreq_batch.c:213` | `const sqb_res *sqb_result(const sqb *b, size_t i)` |
| `sqb_submit` | function | `src/subreq_batch.c:127` | `int sqb_submit(sqb *b, int refused, const sqb_req *req)` |
| `sqb_wait_all` | function | `src/subreq_batch.c:156` | `void sqb_wait_all(sqb *b)` |
| `sqb_wait_ready` | function | `src/subreq_batch.c:169` | `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap)` |
| `svp_alpha` | function | `src/svg_paint.c:31` | `static double svp_alpha(int opacity, int paint_opacity)` |
| `svp_draw` | function | `src/svg_paint.c:139` | `void svp_draw(cairo_t *cr, const sv_image *img,               double x, double y, double w, doubl...` |
| `svp_draw_ex` | function | `src/svg_paint.c:144` | `void svp_draw_ex(cairo_t *cr, const sv_image *img,                  double x, double y, double w,...` |
| `svp_draw_text` | function | `src/svg_paint.c:126` | `static void svp_draw_text(cairo_t *cr, const sv_shape *sh, int current_rgb)` |
| `svp_rect_path` | function | `src/svg_paint.c:38` | `static void svp_rect_path(cairo_t *cr, const sv_shape *sh)` |
| `svp_shape_path` | function | `src/svg_paint.c:73` | `static void svp_shape_path(cairo_t *cr, const sv_image *img, const sv_shape *sh)` |
| `sr_rasterize` | function | `src/svg_raster.c:50` | `img_status sr_rasterize(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `sr_skip_past` | function | `src/svg_raster.c:18` | `static size_t sr_skip_past(const uint8_t *b, size_t i, size_t n, const char *end)` |
| `sr_sniff` | function | `src/svg_raster.c:25` | `int sr_sniff(const uint8_t *bytes, size_t len)` |
| `sr_ws` | function | `src/svg_raster.c:14` | `static int sr_ws(uint8_t c)` |
| `SV_MAX_ATTRS` | macro | `src/svg_render.c:96` | `#define SV_MAX_ATTRS` |
| `point` | function | `src/svg_render.c:567` | `* current point (SVG 8.3.6). */ int had = (prev == 'C' \|\| prev == 'c' \|\| prev == 'S' \|\| prev == 's');` |
| `stroke` | type_alias | `src/svg_render.c:151` | `typedef struct sv_ctx { int fill, stroke;` |
| `sv_apply_prop` | function | `src/svg_render.c:260` | `static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,                           const...` |
| `sv_arc_to_cubics` | function | `src/svg_render.c:399` | `static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,                             double x0, do...` |
| `sv_attr` | struct | `src/svg_render.c:91` | `` |
| `sv_attr_get` | function | `src/svg_render.c:99` | `static const char *sv_attr_get(const sv_attr *at, size_t nat, const char *name, size_t *len)` |
| `sv_attr_num` | function | `src/svg_render.c:108` | `static double sv_attr_num(const sv_attr *at, size_t nat, const char *name, double dflt)` |
| `sv_collect_text` | function | `src/svg_render.c:736` | `static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap)` |
| `sv_ctx` | struct | `src/svg_render.c:151` | `` |
| `sv_ctx_from_attrs` | function | `src/svg_render.c:307` | `static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat)` |
| `sv_fit` | function | `src/svg_render.c:754` | `void sv_fit(const sv_image *img, double dw, double dh,             double *scale, double *off_x, ...` |
| `sv_flag` | function | `src/svg_render.c:477` | `static int sv_flag(const char *s, size_t n, size_t *i, double *out)` |
| `sv_is_digit` | function | `src/svg_render.c:25` | `static int sv_is_digit(char c)` |
| `sv_is_dropped_element` | function | `src/svg_render.c:646` | `static int sv_is_dropped_element(const char *name, size_t n)` |
| `sv_is_space` | function | `src/svg_render.c:21` | `static int sv_is_space(char c)` |
| `sv_lower` | function | `src/svg_render.c:27` | `static char sv_lower(char c)` |
| `sv_mat_identity` | function | `src/svg_render.c:161` | `static void sv_mat_identity(double *m)` |
| `sv_mat_mul` | function | `src/svg_render.c:166` | `static void sv_mat_mul(const double *a, const double *b, double *out)` |
| `sv_new_seg` | function | `src/svg_render.c:363` | `static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh)` |
| `sv_new_shape` | function | `src/svg_render.c:324` | `static sv_shape *sv_new_shape(sv_image *im, int kind, const sv_ctx *ctx)` |
| `sv_parse` | function | `src/svg_render.c:774` | `sv_status sv_parse(const char *markup, size_t len, sv_image *out)` |
| `sv_parse_ex` | function | `src/svg_render.c:778` | `sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)` |
| `sv_parse_path` | function | `src/svg_render.c:488` | `static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n)` |
| `sv_parse_points` | function | `src/svg_render.c:343` | `static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n)` |
| `sv_parse_transform` | function | `src/svg_render.c:179` | `static void sv_parse_transform(const char *s, size_t n, double *m)` |
| `sv_scan_attrs` | function | `src/svg_render.c:658` | `static void sv_scan_attrs(const char *s, size_t n, size_t *i,                           sv_attr *...` |
| `sv_seg_cubic` | function | `src/svg_render.c:385` | `static int sv_seg_cubic(sv_image *im, sv_shape *sh,                         double x1, double y1,...` |
| `sv_seg_line` | function | `src/svg_render.c:378` | `static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y)` |
| `sv_seg_move` | function | `src/svg_render.c:371` | `static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y)` |
| `sv_sep` | function | `src/svg_render.c:82` | `static void sv_sep(const char *s, size_t n, size_t *i)` |
| `sv_skip_subtree` | function | `src/svg_render.c:704` | `static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen)` |
| `sv_span_eq` | function | `src/svg_render.c:32` | `static int sv_span_eq(const char *s, size_t n, const char *lit)` |
| `sv_style_next` | function | `src/svg_render.c:238` | `static int sv_style_next(const char *s, size_t n, size_t *i,                          const char ...` |
| `_GNU_SOURCE` | macro | `src/tab.c:8` | `#define _GNU_SOURCE` |
| `adopt_worker` | function | `src/tab.c:910` | `static tab_status adopt_worker(const tab_spawned *sp, tab **out)` |
| `clip_pm_ok` | function | `src/tab.c:68` | `static int clip_pm_ok(int32_t v)` |
| `column` | function | `src/tab.c:363` | `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...` |
| `exec_worker_child` | function | `src/tab.c:843` | `static void exec_worker_child(int rfd, int wfd)` |
| `fn` | function | `src/tab.c:1169` | `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);` |
| `ignore_sigpipe` | function | `src/tab.c:116` | `void ignore_sigpipe(void)` |
| `io_failure` | function | `src/tab.c:800` | `tab_status io_failure(tab *t)` |
| `layout` | function | `src/tab.c:352` | `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....` |
| `lifeline_forked` | function | `src/tab.c:810` | `static void lifeline_forked(void)` |
| `lifeline_hold` | function | `src/tab.c:828` | `static void lifeline_hold(void)` |
| `lifeline_open` | function | `src/tab.c:814` | `static void lifeline_open(void)` |
| `parse_worker_fd` | function | `src/tab.c:84` | `static int parse_worker_fd(const char *s, int *out)` |
| `rad_len_ok` | function | `src/tab.c:74` | `static int rad_len_ok(int32_t v, int dflt)` |
| `read_console` | function | `src/tab.c:745` | `int read_console(int fd, fb_buffer *out)` |
| `read_field` | function | `src/tab.c:142` | `int read_field(int fd, char **out, size_t *out_len)` |
| `read_view` | function | `src/tab.c:155` | `int read_view(int fd, pv_view **out)` |
| `read_view_raw` | function | `src/tab.c:163` | `static int read_view_raw(int fd, pv_view **out)` |
| `reap_spawned` | function | `src/tab.c:901` | `static void reap_spawned(const tab_spawned *sp, int kill_it)` |
| `send_request` | function | `src/tab.c:790` | `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)` |
| `spawn_worker` | function | `src/tab.c:870` | `static tab_status spawn_worker(tab_spawned *sp)` |
| `tab_batch_fill` | function | `src/tab.c:1248` | `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,      ...` |
| `tab_fetch_one` | function | `src/tab.c:1177` | `int tab_fetch_one(tab *t, const char *method, const char *url, const char *body, size_t blen,    ...` |
| `tab_inflight_request_headers` | function | `src/tab.c:1127` | `const char *tab_inflight_request_headers(void)` |
| `tab_last_subreq_stats` | function | `src/tab.c:1049` | `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)` |
| `tab_net_fn_free` | function | `src/tab.c:1241` | `void tab_net_fn_free(void *p)` |
| `tab_note_css_served` | function | `src/tab.c:1200` | `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,  ...` |
| `tab_op_budget_us` | function | `src/tab.c:1196` | `int64_t tab_op_budget_us(const tab *t)` |
| `tab_open` | function | `src/tab.c:961` | `tab_status tab_open(tab **out)` |
| `tab_page_keep_view` | function | `src/tab.c:1033` | `void tab_page_keep_view(tab_page *prev, tab_page *next)` |
| `tab_parse_worker_args` | function | `src/tab.c:96` | `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)` |
| `tab_prewarm` | function | `src/tab.c:932` | `void tab_prewarm(void)` |
| `tab_prewarmed` | function | `src/tab.c:938` | `int tab_prewarmed(void)` |
| `tab_prewarmed_pid` | function | `src/tab.c:945` | `int tab_prewarmed_pid(void)` |
| `tab_read_full` | function | `src/tab.c:40` | `int tab_read_full(int fd, void *buf, size_t n)` |
| `tab_read_subreq_fields` | function | `src/tab.c:1185` | `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,         ...` |
| `tab_refresh_alive` | function | `src/tab.c:123` | `void tab_refresh_alive(tab *t)` |
| `tab_report_final_url` | function | `src/tab.c:1116` | `void tab_report_final_url(const char *url)` |
| `tab_report_response_headers` | function | `src/tab.c:1102` | `void tab_report_response_headers(const char *lines)` |
| `tab_retire_batch` | function | `src/tab.c:994` | `void tab_retire_batch(tab *t)` |
| `tab_serve_subreq` | function | `src/tab.c:1216` | `int tab_serve_subreq(tab *t, int net_granted, int css_granted)` |
| `tab_set_async_fetcher` | function | `src/tab.c:1005` | `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))` |
| `tab_set_cookies` | function | `src/tab.c:1082` | `void tab_set_cookies(tab *t, const char *cookies)` |
| `tab_set_css_allowed` | function | `src/tab.c:1044` | `void tab_set_css_allowed(tab *t, int allowed)` |
| `tab_set_css_sink` | function | `src/tab.c:1013` | `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)` |
| `tab_set_fetcher` | function | `src/tab.c:988` | `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)` |
| `tab_set_frame_id` | function | `src/tab.c:1066` | `void tab_set_frame_id(tab *t, int id)` |
| `tab_set_frame_names` | function | `src/tab.c:1071` | `void tab_set_frame_names(tab *t, const char *names)` |
| `tab_set_has_opener` | function | `src/tab.c:1062` | `void tab_set_has_opener(tab *t, int on)` |
| `tab_set_identity` | function | `src/tab.c:1054` | `void tab_set_identity(tab *t, const char *serialized)` |
| `tab_set_lazy_ticks` | function | `src/tab.c:1028` | `void tab_set_lazy_ticks(tab *t, int on)` |
| `tab_set_media_decoder` | function | `src/tab.c:984` | `void tab_set_media_decoder(tab *t, tab_media_fn fn)` |
| `tab_set_net_allowed` | function | `src/tab.c:1023` | `void tab_set_net_allowed(tab *t, int allowed)` |
| `tab_set_op_net_budget_ms` | function | `src/tab.c:1019` | `void tab_set_op_net_budget_ms(tab *t, int ms)` |
| `tab_set_viewport_w` | function | `src/tab.c:1077` | `void tab_set_viewport_w(tab *t, int px)` |
| `tab_shutdown_spare` | function | `src/tab.c:952` | `void tab_shutdown_spare(void)` |
| `tab_subreq_permitted` | function | `src/tab.c:1088` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)` |
| `tab_take_final_url` | function | `src/tab.c:1121` | `char *tab_take_final_url(void)` |
| `tab_wflush` | function | `src/tab.c:17` | `int tab_wflush(void)` |
| `tab_worker_dispatch` | function | `src/tab.c:106` | `void tab_worker_dispatch(int argc, char **argv)` |
| `tab_write_full` | function | `src/tab.c:28` | `int tab_write_full(int fd, const void *buf, size_t n)` |
| `tab_write_reply` | function | `src/tab.c:1133` | `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,                  ...` |
| `tests` | function | `src/tab.c:238` | `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...` |
| `write_op` | function | `src/tab.c:783` | `int write_op(tab *t, uint8_t op)` |
| `FB_MAX_FILE_BYTES` | function | `src/tab_child.c:996` | `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify  * the stream. ...` |
| `_GNU_SOURCE` | macro | `src/tab_child.c:6` | `#define _GNU_SOURCE` |
| `budget_remaining_ms` | function | `src/tab_child.c:1026` | `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)` |
| `buffer` | function | `src/tab_child.c:493` | `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...` |
| `child_computed_style` | function | `src/tab_child.c:133` | `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,                          ...` |
| `child_cq` | function | `src/tab_child.c:29` | `pv_cq_src *child_cq(child_state *cs)` |
| `child_cq_width` | function | `src/tab_child.c:15` | `static int child_cq_width(void *ctx, dom_node_id node)` |
| `child_fetch` | function | `src/tab_child.c:246` | `int child_fetch(void *vctx, const char *method, const char *url,                        const cha...` |
| `child_fetch_async` | function | `src/tab_child.c:281` | `static int child_fetch_async(void *vctx, const char *method, const char *url,                    ...` |
| `child_load` | function | `src/tab_child.c:424` | `int child_load(child_state *cs, const char *html, size_t len, int run_js,                       i...` |
| `child_media_frames` | function | `src/tab_child.c:267` | `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)` |
| `child_net_drain` | function | `src/tab_child.c:297` | `void child_net_drain(child_state *cs, int settle_ms)` |
| `child_read_reply` | function | `src/tab_child.c:218` | `static int child_read_reply(child_state *cs, net_reply *out)` |
| `child_reset_page` | function | `src/tab_child.c:60` | `void child_reset_page(child_state *cs)` |
| `child_sheets` | function | `src/tab_child.c:55` | `shc_cache *child_sheets(child_state *cs)` |
| `child_start_parser_async` | function | `src/tab_child.c:341` | `int child_start_parser_async(child_state *cs, const char *src)` |
| `child_write_subreq` | function | `src/tab_child.c:193` | `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url, ...` |
| `computed_signature` | function | `src/tab_child.c:90` | `static uint64_t computed_signature(const dom_index *idx)` |
| `ctype_is_css` | function | `src/tab_child.c:1049` | `int ctype_is_css(const char *ctype)` |
| `ctype_is_javascript` | function | `src/tab_child.c:1040` | `int ctype_is_javascript(const char *ctype)` |
| `fd_read_io` | function | `src/tab_child.c:261` | `static int fd_read_io(void *c, void *buf, size_t n)` |
| `fd_write_io` | function | `src/tab_child.c:262` | `int fd_write_io(void *c, void *buf, size_t n)` |
| `log_external_skip` | function | `src/tab_child.c:1057` | `void log_external_skip(fb_buffer *log, const char *kind, const char *why,                        ...` |
| `net_reply_free` | function | `src/tab_child.c:190` | `static void net_reply_free(net_reply *r)` |
| `prof_lap` | function | `src/tab_child.c:386` | `void prof_lap(const char *what, double *t0)` |
| `prof_now_ms` | function | `src/tab_child.c:376` | `double prof_now_ms(void)` |
| `prof_on` | function | `src/tab_child.c:381` | `int prof_on(void)` |
| `run` | function | `src/tab_child.c:1070` | `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).  * Call after every ...` |
| `run_js` | function | `src/tab_child.c:397` | `* regardless of run_js (a no-JS load simply never records a request). */ /* Installs the page-ind...` |
| `sig_mix` | function | `src/tab_child.c:82` | `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)` |
| `write_field` | function | `src/tab_child.c:529` | `static int write_field(int fd, const char *s)` |
| `write_view` | function | `src/tab_child.c:535` | `int write_view(int wfd, const pv_view *v)` |
| `write_view_raw` | function | `src/tab_child.c:546` | `static int write_view_raw(int wfd, const pv_view *v)` |
| `EPIPE` | function | `src/tab_child_ev.c:525` | `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();` |
| `_GNU_SOURCE` | macro | `src/tab_child_ev.c:6` | `#define _GNU_SOURCE` |
| `child_attach_canvases` | function | `src/tab_child_ev.c:443` | `void child_attach_canvases(js_context *js, pv_view *v)` |
| `child_handle_click` | function | `src/tab_child_ev.c:208` | `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)` |
| `child_handle_decode_image` | function | `src/tab_child_ev.c:456` | `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)` |
| `child_handle_decode_image_data` | function | `src/tab_child_ev.c:483` | `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)` |
| `child_handle_eval` | function | `src/tab_child_ev.c:401` | `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)` |
| `child_handle_event` | function | `src/tab_child_ev.c:256` | `static void child_handle_event(int wfd, child_state *cs)` |
| `child_handle_geom` | function | `src/tab_child_ev.c:341` | `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)` |
| `child_handle_mouse` | function | `src/tab_child_ev.c:302` | `static void child_handle_mouse(int wfd, child_state *cs)` |
| `child_handle_mutation` | function | `src/tab_child_ev.c:71` | `static void child_handle_mutation(int wfd, child_state *cs, int is_tick,                         ...` |
| `child_handle_mutation_ex` | function | `src/tab_child_ev.c:88` | `static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,                      ...` |
| `child_handle_submit` | function | `src/tab_child_ev.c:368` | `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)` |
| `child_next_timer_ms` | function | `src/tab_child_ev.c:60` | `int32_t child_next_timer_ms(child_state *cs)` |
| `child_reply_after_event` | function | `src/tab_child_ev.c:81` | `static void child_reply_after_event(int wfd, child_state *cs, int default_action)` |
| `depth` | function | `src/tab_child_ev.c:556` | `* defense in depth (seccomp already excludes open/socket/exec);` |
| `gen_session_key` | function | `src/tab_child_ev.c:503` | `static uint64_t gen_session_key(void)` |
| `geom_parent` | function | `src/tab_child_ev.c:333` | `static dom_node_id geom_parent(void *ctx, dom_node_id n)` |
| `here` | function | `src/tab_child_ev.c:129` | `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...` |
| `navigation` | function | `src/tab_child_ev.c:214` | `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written  * befo...` |
| `tab_worker_run` | function | `src/tab_child_ev.c:523` | `void tab_worker_run(int rfd, int wfd)` |
| `tab_write_full` | function | `src/tab_child_ev.c:188` | `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 \|\| tab_write_full(wfd, text, xl) == 0) && write_view(wfd...` |
| `tzset` | function | `src/tab_child_ev.c:541` | `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);` |
| `write_opens` | function | `src/tab_child_ev.c:48` | `int write_opens(int wfd, child_state *cs)` |
| `write_storage` | function | `src/tab_child_ev.c:34` | `int write_storage(int wfd, child_state *cs)` |
| `write_ws` | function | `src/tab_child_ev.c:17` | `int write_ws(int wfd, child_state *cs)` |
| `WHERE` | function | `src/tab_child_js.c:707` | `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...` |
| `_GNU_SOURCE` | macro | `src/tab_child_js.c:6` | `#define _GNU_SOURCE` |
| `buffer` | function | `src/tab_child_js.c:595` | `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...` |
| `child_handle_load` | function | `src/tab_child_js.c:417` | `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,                   ...` |
| `child_prescript_view` | function | `src/tab_child_js.c:363` | `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,              ...` |
| `child_send_preview` | function | `src/tab_child_js.c:395` | `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)` |
| `content` | function | `src/tab_child_js.c:784` | `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...` |
| `css_text_emit` | function | `src/tab_child_js.c:167` | `static int css_text_emit(void *ctx, const char *s, size_t n)` |
| `css_text_put` | function | `src/tab_child_js.c:150` | `static int css_text_put(css_text *t, const char *s, size_t n)` |
| `css_text_wrap` | function | `src/tab_child_js.c:203` | `static int css_text_wrap(css_text *t, const ci_import *cond)` |
| `does` | function | `src/tab_child_js.c:515` | `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js, net);` |
| `libraries` | function | `src/tab_child_js.c:537` | `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...` |
| `once` | function | `src/tab_child_js.c:840` | `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);` |
| `page` | function | `src/tab_child_js.c:792` | `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...` |
| `sheet_expand` | function | `src/tab_child_js.c:232` | `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,        ...` |
| `sheets` | function | `src/tab_child_js.c:299` | `* sheets (their own text is read from the DOM by page_view). Every failure is  * fail-open for th...` |
| `swap` | function | `src/tab_child_js.c:849` | `* display:none hiding an element via class swap (CSS, not      * DOM removal). */     if (ok && v...` |
| `tab_mod_fetch` | function | `src/tab_child_js.c:58` | `static char *tab_mod_fetch(void *host, const char *url, size_t *len)` |
| `tab_mod_resolve` | function | `src/tab_child_js.c:28` | `static int tab_mod_resolve(void *host, const char *base, const char *spec,                       ...` |
| `tab_url_resolve` | function | `src/tab_child_js.c:19` | `static int tab_url_resolve(void *ctx, const char *base, const char *ref,                         ...` |
| `tab_write_full` | function | `src/tab_child_js.c:870` | `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 \|\| tab_write_full(wfd, text, xl) == 0) && write_view(wfd...` |
| `write_history` | function | `src/tab_child_js.c:80` | `int write_history(int wfd, child_state *cs)` |
| `write_scroll` | function | `src/tab_child_js.c:111` | `int write_scroll(int wfd, child_state *cs)` |
| `FREEDOM_TAB_INTERNAL_H` | macro | `src/tab_internal.h:7` | `#define FREEDOM_TAB_INTERNAL_H` |
| `PV_MAX_CONTAINERS_WIRE` | macro | `src/tab_internal.h:105` | `#define PV_MAX_CONTAINERS_WIRE` |
| `TAB_ASYNC_THREADS` | macro | `src/tab_internal.h:153` | `#define TAB_ASYNC_THREADS` |
| `TAB_CANCEL_POLL_MS` | macro | `src/tab_internal.h:340` | `#define TAB_CANCEL_POLL_MS` |
| `TAB_CQ_REDERIVE_MAX` | macro | `src/tab_internal.h:233` | `#define TAB_CQ_REDERIVE_MAX` |
| `TAB_FRAME_OPENER_BIT` | macro | `src/tab_internal.h:133` | `#define TAB_FRAME_OPENER_BIT` |
| `TAB_IOBUF_BYTES` | macro | `src/tab_internal.h:62` | `#define TAB_IOBUF_BYTES` |
| `TAB_MAX_ASYNC_PENDING` | macro | `src/tab_internal.h:151` | `#define TAB_MAX_ASYNC_PENDING` |
| `TAB_MAX_BATCH_BYTES` | macro | `src/tab_internal.h:154` | `#define TAB_MAX_BATCH_BYTES` |
| `TAB_MAX_EXTERN_CSS` | macro | `src/tab_internal.h:253` | `#define TAB_MAX_EXTERN_CSS` |
| `TAB_MAX_GEOM_WORDS` | macro | `src/tab_internal.h:137` | `#define TAB_MAX_GEOM_WORDS` |
| `TAB_MAX_HIST_BYTES` | macro | `src/tab_internal.h:131` | `#define TAB_MAX_HIST_BYTES` |
| `TAB_MAX_HIST_OPS` | macro | `src/tab_internal.h:130` | `#define TAB_MAX_HIST_OPS` |
| `TAB_MAX_JS_JOBS` | macro | `src/tab_internal.h:160` | `#define TAB_MAX_JS_JOBS` |
| `TAB_MAX_NET_ROUNDS` | macro | `src/tab_internal.h:152` | `#define TAB_MAX_NET_ROUNDS` |
| `TAB_MAX_OPEN_BYTES` | macro | `src/tab_internal.h:134` | `#define TAB_MAX_OPEN_BYTES` |
| `TAB_MAX_RUNS` | macro | `src/tab_internal.h:101` | `#define TAB_MAX_RUNS` |
| `TAB_MAX_STORAGE` | macro | `src/tab_internal.h:126` | `#define TAB_MAX_STORAGE` |
| `TAB_MAX_SUBREQ` | macro | `src/tab_internal.h:158` | `#define TAB_MAX_SUBREQ` |
| `TAB_MAX_SUBRESOURCE` | macro | `src/tab_internal.h:159` | `#define TAB_MAX_SUBRESOURCE` |
| `TAB_MAX_URL` | macro | `src/tab_internal.h:108` | `#define TAB_MAX_URL` |
| `TAB_MAX_WS_MSG` | macro | `src/tab_internal.h:122` | `#define TAB_MAX_WS_MSG` |
| `TAB_SCREEN_H` | macro | `src/tab_internal.h:89` | `#define TAB_SCREEN_H` |
| `TAB_SCREEN_W` | macro | `src/tab_internal.h:88` | `#define TAB_SCREEN_W` |
| `TAB_WIRE_A_N` | macro | `src/tab_internal.h:94` | `#define TAB_WIRE_A_N` |
| `TAB_WIRE_BOX_F_N` | macro | `src/tab_internal.h:96` | `#define TAB_WIRE_BOX_F_N` |
| `TAB_WIRE_B_N` | macro | `src/tab_internal.h:95` | `#define TAB_WIRE_B_N` |
| `TAB_WIRE_GRID_N` | macro | `src/tab_internal.h:97` | `#define TAB_WIRE_GRID_N` |
| `TAB_WIRE_HEAD_N` | macro | `src/tab_internal.h:93` | `#define TAB_WIRE_HEAD_N` |
| `budget_remaining_ms` | function | `src/tab_internal.h:373` | `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);` |
| `child_attach_canvases` | function | `src/tab_internal.h:391` | `void child_attach_canvases(js_context *js, pv_view *v);` |
| `child_computed` | function | `src/tab_internal.h:356` | `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);` |
| `child_computed_style` | function | `src/tab_internal.h:354` | `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited);` |
| `child_cq` | function | `src/tab_internal.h:350` | `pv_cq_src *child_cq(child_state *cs);` |
| `child_cq_geometry_changed` | function | `src/tab_internal.h:351` | `void child_cq_geometry_changed(child_state *cs);` |
| `child_fetch` | function | `src/tab_internal.h:357` | `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...` |
| `child_handle_load` | function | `src/tab_internal.h:383` | `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...` |
| `child_load` | function | `src/tab_internal.h:369` | `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);` |
| `child_media_frames` | function | `src/tab_internal.h:362` | `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);` |
| `child_net_drain` | function | `src/tab_internal.h:363` | `void child_net_drain(child_state *cs, int settle_ms);` |
| `child_next_timer_ms` | function | `src/tab_internal.h:390` | `int32_t child_next_timer_ms(child_state *cs);` |
| `child_prepare_js` | function | `src/tab_internal.h:368` | `void child_prepare_js(child_state *cs);` |
| `child_reset_page` | function | `src/tab_internal.h:353` | `void child_reset_page(child_state *cs);` |
| `child_scroll_margins` | function | `src/tab_internal.h:381` | `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);` |
| `child_sheets` | function | `src/tab_internal.h:352` | `shc_cache *child_sheets(child_state *cs);` |
| `child_start_parser_async` | function | `src/tab_internal.h:364` | `int child_start_parser_async(child_state *cs, const char *src);` |
| `child_state` | struct | `src/tab_internal.h:171` | `` |
| `css_text` | struct | `src/tab_internal.h:257` | `` |
| `ctype_is_css` | function | `src/tab_internal.h:375` | `int ctype_is_css(const char *ctype);` |
| `ctype_is_javascript` | function | `src/tab_internal.h:374` | `int ctype_is_javascript(const char *ctype);` |
| `data_script` | function | `src/tab_internal.h:379` | `char *data_script(const char *url, size_t *len);` |
| `fd` | type_alias | `src/tab_internal.h:63` | `typedef struct tab_iobuf { int fd;` |
| `fd_write_io` | function | `src/tab_internal.h:361` | `int fd_write_io(void *c, void *buf, size_t n);` |
| `fn` | type_alias | `src/tab_internal.h:337` | `typedef struct tab_net_fn { tab_fetch_fn fn;` |
| `ignore_sigpipe` | function | `src/tab_internal.h:393` | `void ignore_sigpipe(void);` |
| `inject_video_into_view` | function | `src/tab_internal.h:378` | `void inject_video_into_view(child_state *cs, pv_view **vp);` |
| `load` | function | `src/tab_internal.h:272` | `* subresource requests this load (set per page: host in allow.conf AND js.conf);` |
| `log_external_skip` | function | `src/tab_internal.h:376` | `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);` |
| `net_reply` | struct | `src/tab_internal.h:242` | `` |
| `prof_lap` | function | `src/tab_internal.h:367` | `void prof_lap(const char *what, double *t0);` |
| `prof_now_ms` | function | `src/tab_internal.h:365` | `double prof_now_ms(void);` |
| `prof_on` | function | `src/tab_internal.h:366` | `int prof_on(void);` |
| `read_console` | function | `src/tab_internal.h:397` | `int read_console(int fd, fb_buffer *out);` |
| `read_field` | function | `src/tab_internal.h:395` | `int read_field(int fd, char **out, size_t *out_len);` |
| `read_view` | function | `src/tab_internal.h:396` | `int read_view(int fd, pv_view **out);` |
| `status` | type_alias | `src/tab_internal.h:242` | `typedef struct net_reply { int32_t status;` |
| `tab` | struct | `src/tab_internal.h:265` | `` |
| `tab_batch_fill` | function | `src/tab_internal.h:416` | `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);` |
| `tab_fetch_one` | function | `src/tab_internal.h:408` | `int tab_fetch_one(tab *t, const char *method, const char *url, const char *body, size_t blen, const char *rawh, int...` |
| `tab_fetch_with` | function | `src/tab_internal.h:405` | `int tab_fetch_with(tab_fetch_fn fn, void *fctx, const char *method, const char *url, const char *body, size_t blen...` |
| `tab_iobuf` | struct | `src/tab_internal.h:63` | `` |
| `tab_net_fn` | struct | `src/tab_internal.h:337` | `` |
| `tab_net_fn_free` | function | `src/tab_internal.h:415` | `void tab_net_fn_free(void *p);` |
| `tab_op_budget_us` | function | `src/tab_internal.h:413` | `int64_t tab_op_budget_us(const tab *t);` |
| `tab_read_full` | function | `src/tab_internal.h:348` | `int tab_read_full(int fd, void *buf, size_t n);` |
| `tab_read_subreq_fields` | function | `src/tab_internal.h:411` | `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);` |
| `tab_refresh_alive` | function | `src/tab_internal.h:394` | `void tab_refresh_alive(tab *t);` |
| `tab_retire_batch` | function | `src/tab_internal.h:401` | `void tab_retire_batch(tab *t);` |
| `tab_serve_subreq` | function | `src/tab_internal.h:414` | `int tab_serve_subreq(tab *t, int net_granted, int css_granted);` |
| `tab_spawned` | struct | `src/tab_internal.h:328` | `` |
| `tab_subreq_permitted` | function | `src/tab_internal.h:402` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);` |
| `tab_wflush` | function | `src/tab_internal.h:346` | `int tab_wflush(void);` |
| `tab_worker_run` | function | `src/tab_internal.h:392` | `void tab_worker_run(int rfd, int wfd);` |
| `tab_write_full` | function | `src/tab_internal.h:347` | `int tab_write_full(int fd, const void *buf, size_t n);` |
| `tab_write_reply` | function | `src/tab_internal.h:403` | `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...` |
| `tl_rbuf` | variable | `src/tab_internal.h:344` | `extern _Thread_local tab_iobuf tl_rbuf;` |
| `tl_wbuf` | variable | `src/tab_internal.h:345` | `extern _Thread_local tab_iobuf tl_wbuf;` |
| `unchanged` | function | `src/tab_internal.h:216` | `* is unchanged (spec/sheet_cache.md);` |
| `write_console` | function | `src/tab_internal.h:372` | `int write_console(int wfd, const fb_buffer *log);` |
| `write_history` | function | `src/tab_internal.h:380` | `int write_history(int wfd, child_state *cs);` |
| `write_op` | function | `src/tab_internal.h:398` | `int write_op(tab *t, uint8_t op);` |
| `write_opens` | function | `src/tab_internal.h:389` | `int write_opens(int wfd, child_state *cs);` |
| `write_scroll` | function | `src/tab_internal.h:382` | `int write_scroll(int wfd, child_state *cs);` |
| `write_storage` | function | `src/tab_internal.h:388` | `int write_storage(int wfd, child_state *cs);` |
| `write_view` | function | `src/tab_internal.h:371` | `int write_view(int wfd, const pv_view *v);` |
| `write_ws` | function | `src/tab_internal.h:387` | `int write_ws(int wfd, child_state *cs);` |
| `_GNU_SOURCE` | macro | `src/tab_parent.c:6` | `#define _GNU_SOURCE` |
| `deliver_input` | function | `src/tab_parent.c:1268` | `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)` |
| `dispose_main` | function | `src/tab_parent.c:1124` | `static void *dispose_main(void *arg)` |
| `do_click_at` | function | `src/tab_parent.c:683` | `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...` |
| `do_submit` | function | `src/tab_parent.c:713` | `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)` |
| `do_ws_event` | function | `src/tab_parent.c:1407` | `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,  ...` |
| `gate_js_nav` | function | `src/tab_parent.c:407` | `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,        ...` |
| `geometry_encode` | function | `src/tab_parent.c:1209` | `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)` |
| `hist_ops_free` | function | `src/tab_parent.c:174` | `static void hist_ops_free(tab_hist_op *ops, size_t n)` |
| `is_activation_event` | function | `src/tab_parent.c:239` | `static int is_activation_event(const char *type)` |
| `job_discard` | function | `src/tab_parent.c:1233` | `static void job_discard(tab *t)` |
| `job_main` | function | `src/tab_parent.c:1286` | `static void *job_main(void *arg)` |
| `job_start` | function | `src/tab_parent.c:1325` | `static tab_status job_start(tab *t)` |
| `open_urls_free` | function | `src/tab_parent.c:248` | `static void open_urls_free(char **u, size_t n)` |
| `read_opens` | function | `src/tab_parent.c:259` | `static tab_status read_opens(tab *t, const char *page_url, int gesture,                          ...` |
| `read_scroll` | function | `src/tab_parent.c:381` | `static tab_status read_scroll(tab *t, tab_page *out)` |
| `read_ws` | function | `src/tab_parent.c:314` | `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)` |
| `tab_alive` | function | `src/tab_parent.c:1095` | `int tab_alive(const tab *t)` |
| `tab_anchor_free` | function | `src/tab_parent.c:1445` | `void tab_anchor_free(tab_anchor *a)` |
| `tab_anchor_query` | function | `src/tab_parent.c:1451` | `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,                  ...` |
| `tab_anchor_query_ex` | function | `src/tab_parent.c:1456` | `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,               ...` |
| `tab_async_busy` | function | `src/tab_parent.c:1314` | `int tab_async_busy(const tab *t)` |
| `tab_async_done` | function | `src/tab_parent.c:1318` | `int tab_async_done(const tab *t)` |
| `tab_async_fd` | function | `src/tab_parent.c:1305` | `int tab_async_fd(tab *t)` |
| `tab_async_finish` | function | `src/tab_parent.c:1378` | `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)` |
| `tab_async_join` | function | `src/tab_parent.c:19` | `static void tab_async_join(tab *t);` |
| `tab_async_sync` | function | `src/tab_parent.c:1246` | `static void tab_async_sync(tab *t)` |
| `tab_await_result` | function | `src/tab_parent.c:847` | `static tab_status tab_await_result(tab *t)` |
| `tab_await_result_inner` | function | `src/tab_parent.c:855` | `static tab_status tab_await_result_inner(tab *t)` |
| `tab_batch` | function | `src/tab_parent.c:44` | `static sqb *tab_batch(tab *t)` |
| `tab_batch_discard` | function | `src/tab_parent.c:166` | `static void tab_batch_discard(tab *t)` |
| `tab_batch_run` | function | `src/tab_parent.c:34` | `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)` |
| `tab_batch_run_stable` | function | `src/tab_parent.c:26` | `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)` |
| `tab_child_pid` | function | `src/tab_parent.c:1101` | `pid_t tab_child_pid(const tab *t)` |
| `tab_click` | function | `src/tab_parent.c:679` | `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)` |
| `tab_click_at` | function | `src/tab_parent.c:698` | `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)` |
| `tab_close` | function | `src/tab_parent.c:1105` | `void tab_close(tab *t)` |
| `tab_decode_image` | function | `src/tab_parent.c:1074` | `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)` |
| `tab_decode_image_data_url` | function | `src/tab_parent.c:1081` | `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)` |
| `tab_decode_image_op` | function | `src/tab_parent.c:1027` | `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,         ...` |
| `tab_dispatch_event` | function | `src/tab_parent.c:789` | `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,                               const ch...` |
| `tab_dispatch_mouse` | function | `src/tab_parent.c:833` | `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,                               const ch...` |
| `tab_dispose` | function | `src/tab_parent.c:1126` | `void tab_dispose(tab *t)` |
| `tab_eval` | function | `src/tab_parent.c:986` | `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)` |
| `tab_eval_result_free` | function | `src/tab_parent.c:1170` | `void tab_eval_result_free(tab_eval_result *r)` |
| `tab_geometry_async` | function | `src/tab_parent.c:1363` | `tab_status tab_geometry_async(tab *t, const jg_table *g)` |
| `tab_geometry_send` | function | `src/tab_parent.c:1191` | `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)` |
| `tab_image_free` | function | `src/tab_parent.c:1179` | `void tab_image_free(tab_image *img)` |
| `tab_input_async` | function | `src/tab_parent.c:1348` | `tab_status tab_input_async(tab *t, iq_item *in)` |
| `tab_load` | function | `src/tab_parent.c:429` | `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)` |
| `tab_load_ex` | function | `src/tab_parent.c:456` | `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)` |
| `tab_load_full` | function | `src/tab_parent.c:460` | `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,             ...` |
| `tab_page_free` | function | `src/tab_parent.c:1134` | `void tab_page_free(tab_page *p)` |
| `tab_popstate` | function | `src/tab_parent.c:1400` | `tab_status tab_popstate(tab *t, int index, tab_page *out)` |
| `tab_read_view` | function | `src/tab_parent.c:843` | `tab_status tab_read_view(tab *t, tab_page *out)` |
| `tab_read_view_ex` | function | `src/tab_parent.c:864` | `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)` |
| `tab_serve_media` | function | `src/tab_parent.c:122` | `static int tab_serve_media(tab *t, int net_granted)` |
| `tab_serve_netwait` | function | `src/tab_parent.c:91` | `static int tab_serve_netwait(tab *t)` |
| `tab_serve_tag` | function | `src/tab_parent.c:156` | `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)` |
| `tab_set_cancel` | function | `src/tab_parent.c:439` | `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)` |
| `tab_set_geometry` | function | `src/tab_parent.c:1219` | `tab_status tab_set_geometry(tab *t, const jg_table *g)` |
| `tab_set_preview` | function | `src/tab_parent.c:433` | `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)` |
| `tab_set_storage` | function | `src/tab_parent.c:1432` | `void tab_set_storage(tab *t, const char *blob, size_t len)` |
| `tab_submit` | function | `src/tab_parent.c:741` | `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)` |
| `tab_submit_async` | function | `src/tab_parent.c:67` | `static int tab_submit_async(tab *t, int net_granted, int css_granted)` |
| `tab_take_preview` | function | `src/tab_parent.c:141` | `static int tab_take_preview(tab *t)` |
| `tab_tick` | function | `src/tab_parent.c:703` | `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)` |
| `tab_tick_async` | function | `src/tab_parent.c:1338` | `tab_status tab_tick_async(tab *t, int elapsed_ms)` |
| `tab_write_full` | function | `src/tab_parent.c:1196` | `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);` |
| `tab_ws_event` | function | `src/tab_parent.c:1426` | `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,        ...` |
| `wait_reply` | function | `src/tab_parent.c:444` | `static int wait_reply(tab *t)` |
| `ws_ops_free` | function | `src/tab_parent.c:305` | `static void ws_ops_free(tab_ws_op *ops, size_t n)` |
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

Next: [SYMBOLS_p16.md](SYMBOLS_p16.md)
