# Symbols (page 25 of 36)
Previous: [SYMBOLS_p24.md](SYMBOLS_p24.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `preds` | function | `src/shims/xpath.js:26` | `` |
| `primary` | function | `src/shims/xpath.js:19` | `` |
| `resultType` | method | `src/shims/xpath.js:115` | `` |
| `run` | function | `src/shims/xpath.js:70` | `` |
| `singleNodeValue` | method | `src/shims/xpath.js:116` | `` |
| `spend` | function | `src/shims/xpath.js:71` | `` |
| `starts` | function | `src/shims/xpath.js:34` | `` |
| `step` | function | `src/shims/xpath.js:27` | `` |
| `test` | function | `src/shims/xpath.js:84` | `` |
| `sms_active` | function | `src/smooth_scroll.c:64` | `int sms_active(const sms_state *s)` |
| `sms_goal` | function | `src/smooth_scroll.c:59` | `double sms_goal(const sms_state *s)` |
| `sms_init` | function | `src/smooth_scroll.c:7` | `void sms_init(sms_state *s, double pos)` |
| `sms_jump` | function | `src/smooth_scroll.c:15` | `void sms_jump(sms_state *s, double pos)` |
| `sms_retarget` | function | `src/smooth_scroll.c:21` | `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms)` |
| `sms_sample` | function | `src/smooth_scroll.c:35` | `double sms_sample(sms_state *s, double now_ms)` |
| `fnv1a` | function | `src/style_set.c:7` | `static uint64_t fnv1a(const char *s, size_t n)` |
| `has_layer` | function | `src/style_set.c:18` | `static int has_layer(const char *s, size_t n)` |
| `lower_ascii` | function | `src/style_set.c:13` | `static int lower_ascii(int c)` |
| `sts_keep_mask` | function | `src/style_set.c:30` | `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep)` |
| `_GNU_SOURCE` | macro | `src/subreq_batch.c:2` | `#define _GNU_SOURCE` |
| `all_done_locked` | function | `src/subreq_batch.c:170` | `static int all_done_locked(const sqb *b)` |
| `batch_destroy` | function | `src/subreq_batch.c:59` | `static void batch_destroy(sqb *b)` |
| `dup_n` | function | `src/subreq_batch.c:38` | `static char *dup_n(const char *s, size_t n)` |
| `job_free` | function | `src/subreq_batch.c:52` | `static void job_free(sqb_job *j)` |
| `job_main` | function | `src/subreq_batch.c:66` | `static void *job_main(void *arg)` |
| `res_clear` | function | `src/subreq_batch.c:47` | `static void res_clear(sqb_res *r)` |
| `sqb` | struct | `src/subreq_batch.c:24` | `` |
| `sqb_abandon` | function | `src/subreq_batch.c:230` | `void sqb_abandon(sqb *b)` |
| `sqb_count` | function | `src/subreq_batch.c:160` | `size_t sqb_count(const sqb *b)` |
| `sqb_free` | function | `src/subreq_batch.c:253` | `void sqb_free(sqb *b)` |
| `sqb_job` | struct | `src/subreq_batch.c:11` | `` |
| `sqb_new` | function | `src/subreq_batch.c:99` | `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx)` |
| `sqb_new_owned` | function | `src/subreq_batch.c:103` | `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *))` |
| `sqb_remove` | function | `src/subreq_batch.c:197` | `void sqb_remove(sqb *b, const size_t *idx, size_t k)` |
| `sqb_reset` | function | `src/subreq_batch.c:223` | `void sqb_reset(sqb *b)` |
| `sqb_result` | function | `src/subreq_batch.c:219` | `const sqb_res *sqb_result(const sqb *b, size_t i)` |
| `sqb_submit` | function | `src/subreq_batch.c:129` | `int sqb_submit(sqb *b, int refused, const sqb_req *req)` |
| `sqb_wait_all` | function | `src/subreq_batch.c:162` | `void sqb_wait_all(sqb *b)` |
| `sqb_wait_ready` | function | `src/subreq_batch.c:175` | `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap)` |
| `svp_alpha` | function | `src/svg_paint.c:31` | `static double svp_alpha(int opacity, int paint_opacity)` |
| `svp_clip` | function | `src/svg_paint.c:151` | `static void svp_clip(cairo_t *cr, const sv_image *img, int k)` |
| `svp_draw` | function | `src/svg_paint.c:139` | `void svp_draw(cairo_t *cr, const sv_image *img,               double x, double y, double w, doubl...` |
| `svp_draw_ex` | function | `src/svg_paint.c:144` | `void svp_draw_ex(cairo_t *cr, const sv_image *img,                  double x, double y, double w,...` |
| `svp_draw_image` | function | `src/svg_paint.c:214` | `static void svp_draw_image(cairo_t *cr, const sv_shape *sh, svp_image_fn image, void *ctx)` |
| `svp_draw_images` | function | `src/svg_paint.c:229` | `void svp_draw_images(cairo_t *cr, const sv_image *img, double x, double y, double w, double h,   ...` |
| `svp_draw_text` | function | `src/svg_paint.c:126` | `static void svp_draw_text(cairo_t *cr, const sv_shape *sh, int current_rgb)` |
| `svp_rect_path` | function | `src/svg_paint.c:38` | `static void svp_rect_path(cairo_t *cr, const sv_shape *sh)` |
| `svp_set_gradient` | function | `src/svg_paint.c:174` | `static int svp_set_gradient(cairo_t *cr, const sv_grad *g, int current_rgb, double alpha)` |
| `svp_set_paint` | function | `src/svg_paint.c:203` | `static int svp_set_paint(cairo_t *cr, const sv_image *img, int grad, int packed, int current_rgb,...` |
| `svp_shape_path` | function | `src/svg_paint.c:73` | `static void svp_shape_path(cairo_t *cr, const sv_image *img, const sv_shape *sh)` |
| `sr_image` | function | `src/svg_raster.c:67` | `static cairo_surface_t *sr_image(void *vctx, const sv_shape *sh)` |
| `sr_image_drop` | function | `src/svg_raster.c:61` | `static void sr_image_drop(sr_images *c)` |
| `sr_images` | struct | `src/svg_raster.c:53` | `` |
| `sr_rasterize` | function | `src/svg_raster.c:93` | `img_status sr_rasterize(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `sr_skip_past` | function | `src/svg_raster.c:19` | `static size_t sr_skip_past(const uint8_t *b, size_t i, size_t n, const char *end)` |
| `sr_sniff` | function | `src/svg_raster.c:26` | `int sr_sniff(const uint8_t *bytes, size_t len)` |
| `sr_ws` | function | `src/svg_raster.c:15` | `static int sr_ws(uint8_t c)` |
| `SV_MAX_ATTRS` | macro | `src/svg_render.c:101` | `#define SV_MAX_ATTRS` |
| `SV_MAX_RULES` | macro | `src/svg_render.c:374` | `#define SV_MAX_RULES` |
| `id` | function | `src/svg_render.c:370` | `* one optional class and one optional id (comma lists split);` |
| `point` | function | `src/svg_render.c:834` | `* current point (SVG 8.3.6). */ int had = (prev == 'C' \|\| prev == 'c' \|\| prev == 'S' \|\| prev == 's');` |
| `r` | type_alias | `src/svg_render.c:383` | `typedef struct sv_sheet { sv_rule r[SV_MAX_RULES];` |
| `stack` | function | `src/svg_render.c:1339` | `* be able to drive the C stack (spec 2, SV_MAX_DEPTH);` |
| `stroke` | type_alias | `src/svg_render.c:202` | `typedef struct sv_ctx { int fill, stroke;` |
| `sv_apply_decls` | function | `src/svg_render.c:510` | `static void sv_apply_decls(sv_ctx *ctx, const char *st, size_t sl)` |
| `sv_apply_prop` | function | `src/svg_render.c:318` | `static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,                           const...` |
| `sv_arc_to_cubics` | function | `src/svg_render.c:666` | `static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,                             double x0, do...` |
| `sv_aspect` | function | `src/svg_render.c:1044` | `static void sv_aspect(const sv_attr *at, size_t nat, sv_image *out)` |
| `sv_attr` | struct | `src/svg_render.c:96` | `` |
| `sv_attr_get` | function | `src/svg_render.c:104` | `static const char *sv_attr_get(const sv_attr *at, size_t nat, const char *name, size_t *len)` |
| `sv_attr_len` | function | `src/svg_render.c:1155` | `static double sv_attr_len(const sv_attr *at, size_t nat, const char *name, double dflt, double ref)` |
| `sv_attr_num` | function | `src/svg_render.c:113` | `static double sv_attr_num(const sv_attr *at, size_t nat, const char *name, double dflt)` |
| `sv_collect_text` | function | `src/svg_render.c:1001` | `static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap)` |
| `sv_ctx` | struct | `src/svg_render.c:202` | `` |
| `sv_ctx_from_attrs` | function | `src/svg_render.c:522` | `static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat,                        ...` |
| `sv_ctx_from_inline_root` | function | `src/svg_render.c:551` | `static void sv_ctx_from_inline_root(sv_ctx *ctx, const sv_attr *at, size_t nat, const sv_sheet *sh)` |
| `sv_find` | function | `src/svg_render.c:1135` | `static int sv_find(sv_parser *P, sv_span ref, size_t *at, sv_tag *t)` |
| `sv_fit` | function | `src/svg_render.c:1019` | `void sv_fit(const sv_image *img, double dw, double dh,             double *scale_x, double *scale...` |
| `sv_flag` | function | `src/svg_render.c:744` | `static int sv_flag(const char *s, size_t n, size_t *i, double *out)` |
| `sv_grad_of` | function | `src/svg_render.c:1240` | `static int sv_grad_of(sv_parser *P, sv_span ref)` |
| `sv_grad_read` | function | `src/svg_render.c:1215` | `static void sv_grad_read(sv_parser *P, const sv_tag *t, sv_grad *g, int depth)` |
| `sv_grad_stops` | function | `src/svg_render.c:1186` | `static void sv_grad_stops(const sv_parser *P, const sv_tag *t, sv_grad *g)` |
| `sv_has_token` | function | `src/svg_render.c:479` | `static int sv_has_token(const char *l, size_t ln, const char *t, size_t tl)` |
| `sv_href` | function | `src/svg_render.c:1147` | `static sv_span sv_href(const sv_tag *t)` |
| `sv_id` | struct | `src/svg_render.c:565` | `` |
| `sv_ident_ch` | function | `src/svg_render.c:389` | `static int sv_ident_ch(char c)` |
| `sv_index_ids` | function | `src/svg_render.c:1099` | `static void sv_index_ids(sv_parser *P)` |
| `sv_is_digit` | function | `src/svg_render.c:30` | `static int sv_is_digit(char c)` |
| `sv_is_space` | function | `src/svg_render.c:26` | `static int sv_is_space(char c)` |
| `sv_lower` | function | `src/svg_render.c:32` | `static char sv_lower(char c)` |
| `sv_mat_identity` | function | `src/svg_render.c:215` | `static void sv_mat_identity(double *m)` |
| `sv_mat_mul` | function | `src/svg_render.c:220` | `static void sv_mat_mul(const double *a, const double *b, double *out)` |
| `sv_new_seg` | function | `src/svg_render.c:630` | `static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh)` |
| `sv_new_shape` | function | `src/svg_render.c:584` | `static sv_shape *sv_new_shape(sv_parser *P, int kind, const sv_ctx *ctx)` |
| `sv_paint` | function | `src/svg_render.c:155` | `static int sv_paint(const char *v, size_t vlen, int dflt)` |
| `sv_parse` | function | `src/svg_render.c:1073` | `sv_status sv_parse(const char *markup, size_t len, sv_image *out)` |
| `sv_parse_box` | function | `src/svg_render.c:1081` | `sv_status sv_parse_box(const char *markup, size_t len, sv_image *out, int root_fill,             ...` |
| `sv_parse_ex` | function | `src/svg_render.c:1077` | `sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)` |
| `sv_parse_path` | function | `src/svg_render.c:755` | `static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n)` |
| `sv_parse_points` | function | `src/svg_render.c:610` | `static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n)` |
| `sv_parse_root` | function | `src/svg_render.c:1535` | `static sv_status sv_parse_root(const char *markup, size_t len, sv_image *out, int root_fill,     ...` |
| `sv_parse_transform` | function | `src/svg_render.c:233` | `static void sv_parse_transform(const char *s, size_t n, double *m)` |
| `sv_parser` | struct | `src/svg_render.c:569` | `` |
| `sv_read_tag` | function | `src/svg_render.c:1124` | `static void sv_read_tag(const sv_parser *P, size_t at, sv_tag *t)` |
| `sv_root_len` | function | `src/svg_render.c:136` | `static double sv_root_len(const sv_attr *at, size_t nat, const char *name)` |
| `sv_rule` | struct | `src/svg_render.c:376` | `` |
| `sv_rule_matches` | function | `src/svg_render.c:490` | `static int sv_rule_matches(const sv_rule *r, const char *name, size_t nl,                        ...` |
| `sv_rule_selector` | function | `src/svg_render.c:395` | `static int sv_rule_selector(const char *s, size_t n, sv_rule *r)` |
| `sv_scan_attrs` | function | `src/svg_render.c:923` | `static void sv_scan_attrs(const char *s, size_t n, size_t *i,                           sv_attr *...` |
| `sv_seg_cubic` | function | `src/svg_render.c:652` | `static int sv_seg_cubic(sv_image *im, sv_shape *sh,                         double x1, double y1,...` |
| `sv_seg_line` | function | `src/svg_render.c:645` | `static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y)` |
| `sv_seg_move` | function | `src/svg_render.c:638` | `static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y)` |
| `sv_sep` | function | `src/svg_render.c:87` | `static void sv_sep(const char *s, size_t n, size_t *i)` |
| `sv_sheet` | struct | `src/svg_render.c:384` | `` |
| `sv_sheet_collect` | function | `src/svg_render.c:462` | `static void sv_sheet_collect(sv_sheet *sh, const char *m, size_t n)` |
| `sv_sheet_parse` | function | `src/svg_render.c:419` | `static void sv_sheet_parse(sv_sheet *sh, const char *s, size_t n)` |
| `sv_skip_subtree` | function | `src/svg_render.c:969` | `static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen)` |
| `sv_span` | struct | `src/svg_render.c:176` | `` |
| `sv_span_eq` | function | `src/svg_render.c:37` | `static int sv_span_eq(const char *s, size_t n, const char *lit)` |
| `sv_stop_decls` | function | `src/svg_render.c:1179` | `static void sv_stop_decls(sv_stop *st, const char *d, size_t dl)` |
| `sv_stop_prop` | function | `src/svg_render.c:1166` | `static void sv_stop_prop(sv_stop *st, const char *n, size_t nl, const char *v, size_t vl)` |
| `sv_style_next` | function | `src/svg_render.c:292` | `static int sv_style_next(const char *s, size_t n, size_t *i,                          const char ...` |
| `sv_tag` | struct | `src/svg_render.c:1117` | `` |
| `sv_take_clip` | function | `src/svg_render.c:1273` | `static void sv_take_clip(sv_parser *P, sv_ctx *ctx, int use_depth)` |
| `sv_url_ref` | function | `src/svg_render.c:179` | `static sv_span sv_url_ref(const char *v, size_t n)` |
| `sv_use` | function | `src/svg_render.c:1304` | `static void sv_use(sv_parser *P, const sv_tag *u, const sv_ctx *ctx, int use_depth)` |
| `sv_vh` | function | `src/svg_render.c:1164` | `static double sv_vh(const sv_image *im)` |
| `sv_viewbox` | function | `src/svg_render.c:1086` | `static int sv_viewbox(const sv_attr *at, size_t nat, double v[4])` |
| `sv_vw` | function | `src/svg_render.c:1163` | `static double sv_vw(const sv_image *im)` |
| `sv_walk` | function | `src/svg_render.c:1316` | `sv_walk(P, at, SV_WALK_ONE, (sv_span)` |
| `sv_walk` | function | `src/svg_render.c:1332` | `static void sv_walk(sv_parser *P, size_t i, int mode, sv_span stop, const sv_ctx *base,          ...` |
| `sv_walk` | function | `src/svg_render.c:1575` | `sv_walk(&P, 0, SV_WALK_ALL, (sv_span)` |
| `_GNU_SOURCE` | macro | `src/tab.c:8` | `#define _GNU_SOURCE` |
| `adopt_worker` | function | `src/tab.c:984` | `static tab_status adopt_worker(const tab_spawned *sp, tab **out)` |
| `clip_pm_ok` | function | `src/tab.c:70` | `static int clip_pm_ok(int32_t v)` |
| `column` | function | `src/tab.c:433` | `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...` |
| `exec_worker_child` | function | `src/tab.c:917` | `static void exec_worker_child(int rfd, int wfd)` |
| `fn` | function | `src/tab.c:1288` | `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);` |
| `ignore_sigpipe` | function | `src/tab.c:119` | `void ignore_sigpipe(void)` |
| `io_failure` | function | `src/tab.c:874` | `tab_status io_failure(tab *t)` |
| `layout` | function | `src/tab.c:422` | `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....` |
| `lifeline_forked` | function | `src/tab.c:884` | `static void lifeline_forked(void)` |
| `lifeline_hold` | function | `src/tab.c:902` | `static void lifeline_hold(void)` |
| `lifeline_open` | function | `src/tab.c:888` | `static void lifeline_open(void)` |
| `parse_worker_fd` | function | `src/tab.c:87` | `static int parse_worker_fd(const char *s, int *out)` |
| `rad_len_ok` | function | `src/tab.c:76` | `static int rad_len_ok(int32_t v, int dflt)` |
| `read_console` | function | `src/tab.c:819` | `int read_console(int fd, fb_buffer *out)` |
| `read_field` | function | `src/tab.c:189` | `int read_field(int fd, char **out, size_t *out_len)` |
| `read_field_max` | function | `src/tab.c:191` | `static int read_field_max(int fd, char **out, size_t *out_len, size_t max)` |
| `read_links` | function | `src/tab.c:162` | `static int read_links(int fd, pv_links *l)` |
| `read_motion` | function | `src/tab.c:145` | `static int read_motion(int fd, cmo_table *t)` |
| `read_view` | function | `src/tab.c:204` | `int read_view(int fd, pv_view **out)` |
| `read_view_raw` | function | `src/tab.c:212` | `static int read_view_raw(int fd, pv_view **out)` |
| `reap_spawned` | function | `src/tab.c:975` | `static void reap_spawned(const tab_spawned *sp, int kill_it)` |
| `send_request` | function | `src/tab.c:864` | `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)` |
| `spawn_worker` | function | `src/tab.c:944` | `static tab_status spawn_worker(tab_spawned *sp)` |
| `tab_batch_fill` | function | `src/tab.c:1374` | `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,      ...` |
| `tab_fetch_one` | function | `src/tab.c:1297` | `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, siz...` |
| `tab_inflight_request_headers` | function | `src/tab.c:1245` | `const char *tab_inflight_request_headers(void)` |
| `tab_last_subreq_stats` | function | `src/tab.c:1156` | `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)` |
| `tab_net_fn_free` | function | `src/tab.c:1367` | `void tab_net_fn_free(void *p)` |
| `tab_note_css_served` | function | `src/tab.c:1320` | `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,  ...` |
| `tab_op_budget_us` | function | `src/tab.c:1316` | `int64_t tab_op_budget_us(const tab *t)` |
| `tab_open` | function | `src/tab.c:1035` | `tab_status tab_open(tab **out)` |
| `tab_page_keep_view` | function | `src/tab.c:1140` | `void tab_page_keep_view(tab_page *prev, tab_page *next)` |
| `tab_parse_worker_args` | function | `src/tab.c:99` | `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)` |
| `tab_prewarm` | function | `src/tab.c:1006` | `void tab_prewarm(void)` |
| `tab_prewarmed` | function | `src/tab.c:1012` | `int tab_prewarmed(void)` |
| `tab_prewarmed_pid` | function | `src/tab.c:1019` | `int tab_prewarmed_pid(void)` |
| `tab_read_full` | function | `src/tab.c:42` | `int tab_read_full(int fd, void *buf, size_t n)` |
| `tab_read_subreq_fields` | function | `src/tab.c:1305` | `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,         ...` |
| `tab_refresh_alive` | function | `src/tab.c:126` | `void tab_refresh_alive(tab *t)` |
| `tab_report_final_url` | function | `src/tab.c:1234` | `void tab_report_final_url(const char *url)` |
| `tab_report_response_headers` | function | `src/tab.c:1220` | `void tab_report_response_headers(const char *lines)` |
| `tab_retire_batch` | function | `src/tab.c:1101` | `void tab_retire_batch(tab *t)` |
| `tab_serve_subreq` | function | `src/tab.c:1336` | `int tab_serve_subreq(tab *t, int net_granted, int css_granted)` |
| `tab_set_async_fetcher` | function | `src/tab.c:1112` | `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))` |
| `tab_set_cookie_jar` | function | `src/tab.c:1204` | `void tab_set_cookie_jar(tab *t, tab_cookie_fn fn)` |
| `tab_set_css_allowed` | function | `src/tab.c:1151` | `void tab_set_css_allowed(tab *t, int allowed)` |
| `tab_set_css_sink` | function | `src/tab.c:1120` | `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)` |
| `tab_set_extensions` | function | `src/tab.c:1193` | `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len)` |
| `tab_set_fetcher` | function | `src/tab.c:1095` | `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)` |
| `tab_set_frame_id` | function | `src/tab.c:1173` | `void tab_set_frame_id(tab *t, int id)` |
| `tab_set_frame_names` | function | `src/tab.c:1178` | `void tab_set_frame_names(tab *t, const char *names)` |
| `tab_set_has_opener` | function | `src/tab.c:1169` | `void tab_set_has_opener(tab *t, int on)` |
| `tab_set_identity` | function | `src/tab.c:1161` | `void tab_set_identity(tab *t, const char *serialized)` |
| `tab_set_lazy_ticks` | function | `src/tab.c:1135` | `void tab_set_lazy_ticks(tab *t, int on)` |
| `tab_set_live_frames` | function | `src/tab.c:1058` | `void tab_set_live_frames(tab *t, int on)` |
| `tab_set_media_decoder` | function | `src/tab.c:1083` | `void tab_set_media_decoder(tab *t, tab_media_fn fn)` |
| `tab_set_mse` | function | `src/tab.c:1087` | `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *))` |
| `tab_set_net_allowed` | function | `src/tab.c:1130` | `void tab_set_net_allowed(tab *t, int allowed)` |
| `tab_set_op_net_budget_ms` | function | `src/tab.c:1126` | `void tab_set_op_net_budget_ms(tab *t, int ms)` |
| `tab_set_text` | function | `src/tab.c:1079` | `void tab_set_text(tab *t, tab_text_fn fn)` |
| `tab_set_viewport` | function | `src/tab.c:1189` | `void tab_set_viewport(tab *t, int w, int h)` |
| `tab_set_viewport_w` | function | `src/tab.c:1184` | `void tab_set_viewport_w(tab *t, int px)` |
| `tab_set_webgl` | function | `src/tab.c:1060` | `int tab_set_webgl(tab *t, int on, const char *exe)` |
| `tab_shutdown_spare` | function | `src/tab.c:1026` | `void tab_shutdown_spare(void)` |
| `tab_subreq_permitted` | function | `src/tab.c:1206` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)` |
| `tab_take_final_url` | function | `src/tab.c:1239` | `char *tab_take_final_url(void)` |
| `tab_wflush` | function | `src/tab.c:19` | `int tab_wflush(void)` |
| `tab_worker_dispatch` | function | `src/tab.c:109` | `void tab_worker_dispatch(int argc, char **argv)` |
| `tab_write_full` | function | `src/tab.c:30` | `int tab_write_full(int fd, const void *buf, size_t n)` |
| `tab_write_reply` | function | `src/tab.c:1251` | `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,                  ...` |
| `tests` | function | `src/tab.c:287` | `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...` |
| `write_op` | function | `src/tab.c:857` | `int write_op(tab *t, uint8_t op)` |
| `FB_MAX_FILE_BYTES` | function | `src/tab_child.c:1190` | `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify  * the stream. ...` |
| `_GNU_SOURCE` | macro | `src/tab_child.c:6` | `#define _GNU_SOURCE` |
| `budget_remaining_ms` | function | `src/tab_child.c:1220` | `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)` |
| `buffer` | function | `src/tab_child.c:679` | `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...` |
| `child_computed_style` | function | `src/tab_child.c:193` | `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,                          ...` |
| `child_cookie` | function | `src/tab_child.c:328` | `const char *child_cookie(void *vctx, const char *set)` |
| `child_cookie_forget` | function | `src/tab_child.c:324` | `void child_cookie_forget(child_state *cs)` |
| `child_cq` | function | `src/tab_child.c:31` | `pv_cq_src *child_cq(child_state *cs)` |
| `child_cq_width` | function | `src/tab_child.c:17` | `static int child_cq_width(void *ctx, dom_node_id node)` |
| `child_fetch` | function | `src/tab_child.c:375` | `int child_fetch(void *vctx, const char *method, const char *url,                        const cha...` |
| `child_fetch_async` | function | `src/tab_child.c:463` | `static int child_fetch_async(void *vctx, const char *method, const char *url,                    ...` |
| `child_load` | function | `src/tab_child.c:608` | `int child_load(child_state *cs, const char *html, size_t len, int run_js,                       i...` |
| `child_media_frames` | function | `src/tab_child.c:415` | `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)` |
| `child_mse` | function | `src/tab_child.c:429` | `int child_mse(void *vctx, const mw_req *q, mw_rep *rep)` |
| `child_net_drain` | function | `src/tab_child.c:479` | `void child_net_drain(child_state *cs, int settle_ms)` |
| `child_pointer_state` | function | `src/tab_child.c:86` | `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last)` |
| `child_read_reply` | function | `src/tab_child.c:346` | `static int child_read_reply(child_state *cs, net_reply *out)` |
| `child_reset_page` | function | `src/tab_child.c:103` | `void child_reset_page(child_state *cs)` |
| `child_sheets` | function | `src/tab_child.c:57` | `shc_cache *child_sheets(child_state *cs)` |
| `child_start_parser_async` | function | `src/tab_child.c:525` | `int child_start_parser_async(child_state *cs, const char *src)` |
| `child_state_drawn` | function | `src/tab_child.c:72` | `void child_state_drawn(child_state *cs, double ms)` |
| `child_state_now` | function | `src/tab_child.c:63` | `static cch_state *child_state_now(child_state *cs)` |
| `child_state_serial` | function | `src/tab_child.c:67` | `static unsigned child_state_serial(child_state *cs)` |
| `child_state_stale` | function | `src/tab_child.c:78` | `int child_state_stale(child_state *cs)` |
| `child_text` | function | `src/tab_child.c:394` | `int child_text(void *vctx, const cvt_req *q, const char *family, const char *text, cvt_metrics *m...` |
| `child_write_subreq` | function | `src/tab_child.c:300` | `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url, ...` |
| `computed_signature` | function | `src/tab_child.c:150` | `static uint64_t computed_signature(dom_index *idx)` |
| `ctype_is_css` | function | `src/tab_child.c:1243` | `int ctype_is_css(const char *ctype)` |
| `ctype_is_javascript` | function | `src/tab_child.c:1234` | `int ctype_is_javascript(const char *ctype)` |
| `fd_read_io` | function | `src/tab_child.c:390` | `static int fd_read_io(void *c, void *buf, size_t n)` |
| `fd_write_io` | function | `src/tab_child.c:391` | `int fd_write_io(void *c, void *buf, size_t n)` |
| `log_external_skip` | function | `src/tab_child.c:1251` | `void log_external_skip(fb_buffer *log, const char *kind, const char *why,                        ...` |
| `net_reply_free` | function | `src/tab_child.c:297` | `static void net_reply_free(net_reply *r)` |
| `prof_lap` | function | `src/tab_child.c:570` | `void prof_lap(const char *what, double *t0)` |
| `prof_now_ms` | function | `src/tab_child.c:560` | `double prof_now_ms(void)` |
| `prof_on` | function | `src/tab_child.c:565` | `int prof_on(void)` |
| `run` | function | `src/tab_child.c:1264` | `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).  * Call after every ...` |
| `run_js` | function | `src/tab_child.c:581` | `* regardless of run_js (a no-JS load simply never records a request). */ /* Installs the page-ind...` |
| `sig_mix` | function | `src/tab_child.c:142` | `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)` |
| `write_field` | function | `src/tab_child.c:718` | `static int write_field(int fd, const char *s)` |
| `write_links` | function | `src/tab_child.c:725` | `static int write_links(int wfd, const pv_links *l)` |
| `write_motion` | function | `src/tab_child.c:739` | `static int write_motion(int wfd, const cmo_table *t)` |
| `write_view` | function | `src/tab_child.c:748` | `int write_view(int wfd, const pv_view *v)` |
| `write_view_raw` | function | `src/tab_child.c:760` | `static int write_view_raw(int wfd, const pv_view *v)` |
| `CB_DEPTH` | macro | `src/tab_child_box.c:13` | `#define CB_DEPTH` |
| `CB_SIBLINGS` | macro | `src/tab_child_box.c:14` | `#define CB_SIBLINGS` |
| `_GNU_SOURCE` | macro | `src/tab_child_box.c:9` | `#define _GNU_SOURCE` |
| `below_siblings` | function | `src/tab_child_box.c:74` | `static int below_siblings(child_state *cs, dom_node_id parent, dom_node_id h, int top)` |
| `block_level` | function | `src/tab_child_box.c:60` | `static int block_level(const char *d)` |
| `bt` | type_alias | `src/tab_child_box.c:15` | `typedef struct cb_edges { int ml, mr, pl, pr, pt, bl, br, bt;` |
| `cb_edges` | struct | `src/tab_child_box.c:16` | `` |
| `child_rect` | function | `src/tab_child_box.c:137` | `int child_rect(void *ctx, dom_node_id h, jg_rect *out, int client[2])` |
| `content_of` | function | `src/tab_child_box.c:65` | `static void content_of(child_state *cs, dom_node_id h, const css_style *st, const jg_rect *r, int...` |
| `edges_of` | function | `src/tab_child_box.c:32` | `static cb_edges edges_of(child_state *cs, dom_node_id h, const css_style *st, int base)` |
| `px_of` | function | `src/tab_child_box.c:18` | `static int px_of(int v, int pm, int base)` |
| `resolve` | function | `src/tab_child_box.c:84` | `static int resolve(child_state *cs, dom_node_id h, jg_rect *out, int depth)` |
| `style_of` | function | `src/tab_child_box.c:53` | `static int style_of(child_state *cs, dom_node_id h, css_style *st, char disp[32])` |
| `tag_is` | function | `src/tab_child_box.c:23` | `static int tag_is(child_state *cs, dom_node_id h, const char *const *names, size_t n)` |
| `TAB_EXT_PATH_CAP` | macro | `src/tab_child_css.c:320` | `#define TAB_EXT_PATH_CAP` |
| `_GNU_SOURCE` | macro | `src/tab_child_css.c:6` | `#define _GNU_SOURCE` |
| `adopted_last` | function | `src/tab_child_css.c:201` | `static void adopted_last(child_state *cs)` |
| `child_ext_css_compose` | function | `src/tab_child_css.c:223` | `void child_ext_css_compose(child_state *cs)` |
| `child_js_flush` | function | `src/tab_child_css.c:475` | `void child_js_flush(child_state *cs)` |
| `child_links_free` | function | `src/tab_child_css.c:379` | `void child_links_free(child_state *cs)` |
| `child_links_install` | function | `src/tab_child_css.c:415` | `int child_links_install(child_state *cs)` |
| `child_links_sync` | function | `src/tab_child_css.c:421` | `void child_links_sync(child_state *cs)` |
| `child_user_css` | function | `src/tab_child_css.c:443` | `void child_user_css(child_state *cs, const char *code, size_t n, int remove)` |
| `css_text_emit` | function | `src/tab_child_css.c:33` | `static int css_text_emit(void *ctx, const char *s, size_t n)` |
| `css_text_put` | function | `src/tab_child_css.c:16` | `static int css_text_put(css_text *t, const char *s, size_t n)` |
| `css_text_wrap` | function | `src/tab_child_css.c:79` | `static int css_text_wrap(css_text *t, const ci_import *cond)` |
| `ext_css_first` | function | `src/tab_child_css.c:191` | `static void ext_css_first(child_state *cs)` |
| `extern_append` | function | `src/tab_child_css.c:158` | `static void extern_append(child_state *cs, const css_text *t, const char *src, int raw)` |
| `extern_css_append` | function | `src/tab_child_css.c:174` | `static void extern_css_append(child_state *cs, const css_text *t, const char *src)` |
| `inline_imports_fetch` | function | `src/tab_child_css.c:295` | `static void inline_imports_fetch(child_state *cs)` |
| `link_accept` | function | `src/tab_child_css.c:387` | `static int link_accept(child_state *cs, uint32_t id, const char *body, size_t len)` |
| `link_reply` | function | `src/tab_child_css.c:403` | `static int link_reply(void *vctx, uint32_t id, int status, const char *ctype,                    ...` |
| `link_sheet` | function | `src/tab_child_css.c:334` | `static int link_sheet(void *vctx, dom_node_id h, const char *set, size_t set_len, const char **te...` |
| `links_compose` | function | `src/tab_child_css.c:231` | `static void links_compose(child_state *cs)` |
| `links_scan` | function | `src/tab_child_css.c:262` | `static int links_scan(child_state *cs)` |
| `sheet_expand` | function | `src/tab_child_css.c:108` | `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,        ...` |
| `sheet_keep_source` | function | `src/tab_child_css.c:321` | `static void sheet_keep_source(child_state *cs, uint32_t id, const char *url, const char *body, si...` |
| `sheet_text` | function | `src/tab_child_css.c:179` | `static int sheet_text(child_state *cs, const char *url, const char *body, size_t blen, css_text *...` |
| `window` | function | `src/tab_child_css.c:357` | `* the net window (cs->net_active). */ void child_fetch_stylesheets(child_state *cs)` |
| `EPIPE` | function | `src/tab_child_ev.c:555` | `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();` |
| `_GNU_SOURCE` | macro | `src/tab_child_ev.c:6` | `#define _GNU_SOURCE` |
| `child_attach_canvases` | function | `src/tab_child_ev.c:473` | `void child_attach_canvases(js_context *js, pv_view *v)` |
| `child_frame_viewport` | function | `src/tab_child_ev.c:356` | `static void child_frame_viewport(child_state *cs)` |
| `child_handle_click` | function | `src/tab_child_ev.c:223` | `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)` |
| `child_handle_decode_image` | function | `src/tab_child_ev.c:486` | `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)` |
| `child_handle_decode_image_data` | function | `src/tab_child_ev.c:513` | `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)` |
| `child_handle_eval` | function | `src/tab_child_ev.c:430` | `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)` |
| `child_handle_event` | function | `src/tab_child_ev.c:271` | `static void child_handle_event(int wfd, child_state *cs)` |
| `child_handle_geom` | function | `src/tab_child_ev.c:369` | `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)` |
| `child_handle_mouse` | function | `src/tab_child_ev.c:317` | `static void child_handle_mouse(int wfd, child_state *cs)` |
| `child_handle_mutation` | function | `src/tab_child_ev.c:82` | `static void child_handle_mutation(int wfd, child_state *cs, int is_tick,                         ...` |
| `child_handle_mutation_ex` | function | `src/tab_child_ev.c:99` | `static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,                      ...` |
| `child_handle_submit` | function | `src/tab_child_ev.c:397` | `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)` |
| `child_next_timer_ms` | function | `src/tab_child_ev.c:71` | `int32_t child_next_timer_ms(child_state *cs)` |
| `child_reply_after_event` | function | `src/tab_child_ev.c:92` | `static void child_reply_after_event(int wfd, child_state *cs, int default_action)` |
| `depth` | function | `src/tab_child_ev.c:587` | `* defense in depth (seccomp already excludes open/socket/exec);` |
| `gen_session_key` | function | `src/tab_child_ev.c:533` | `static uint64_t gen_session_key(void)` |
| `geom_parent` | function | `src/tab_child_ev.c:350` | `static dom_node_id geom_parent(void *ctx, dom_node_id n)` |
| `here` | function | `src/tab_child_ev.c:140` | `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...` |
| `jx_port_deliver` | function | `src/tab_child_ev.c:657` | `&& jx_port_deliver(cs.xport, (uint16_t)wid, wdata, wlen) == 0                     && wlen > 2 && ...` |
| `navigation` | function | `src/tab_child_ev.c:229` | `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written  * befo...` |
| `tab_worker_run` | function | `src/tab_child_ev.c:553` | `void tab_worker_run(int rfd, int wfd)` |
| `tab_write_full` | function | `src/tab_child_ev.c:203` | `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 \|\| tab_write_full(wfd, text, xl) == 0) && write_view(wfd...` |
| `tzset` | function | `src/tab_child_ev.c:571` | `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);` |
| `write_opens` | function | `src/tab_child_ev.c:59` | `int write_opens(int wfd, child_state *cs)` |
| `write_storage` | function | `src/tab_child_ev.c:45` | `int write_storage(int wfd, child_state *cs)` |
| `write_ws` | function | `src/tab_child_ev.c:18` | `int write_ws(int wfd, child_state *cs)` |
| `EXT_USER_KEY` | macro | `src/tab_child_js.c:272` | `#define EXT_USER_KEY(ext, ord)` |
| `WHERE` | function | `src/tab_child_js.c:790` | `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...` |
| `_GNU_SOURCE` | macro | `src/tab_child_js.c:6` | `#define _GNU_SOURCE` |
| `autofocus_node` | function | `src/tab_child_js.c:111` | `static dom_node_id autofocus_node(const dom_index *idx)` |
| `buffer` | function | `src/tab_child_js.c:667` | `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...` |
| `child_ext_decode` | function | `src/tab_child_js.c:241` | `wx_item *child_ext_decode(child_state *cs, size_t *n)` |
| `child_ext_inject` | function | `src/tab_child_js.c:424` | `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len)` |
| `child_ext_run` | function | `src/tab_child_js.c:373` | `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at)` |
| `child_handle_load` | function | `src/tab_child_js.c:458` | `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,                   ...` |
| `child_prescript_view` | function | `src/tab_child_js.c:187` | `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,              ...` |
| `child_send_preview` | function | `src/tab_child_js.c:219` | `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)` |
| `content` | function | `src/tab_child_js.c:870` | `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...` |
| `does` | function | `src/tab_child_js.c:563` | `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js...` |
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
| `libraries` | function | `src/tab_child_js.c:594` | `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...` |
| `once` | function | `src/tab_child_js.c:939` | `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);` |
| `page` | function | `src/tab_child_js.c:878` | `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...` |
| `swap` | function | `src/tab_child_js.c:948` | `* display:none hiding an element via class swap (CSS, not      * DOM removal). */     if (ok && v...` |
| `tab_mod_fetch` | function | `src/tab_child_js.c:60` | `static char *tab_mod_fetch(void *host, const char *url, size_t *len)` |
| `tab_mod_resolve` | function | `src/tab_child_js.c:30` | `static int tab_mod_resolve(void *host, const char *base, const char *spec,                       ...` |
| `tab_url_resolve` | function | `src/tab_child_js.c:16` | `int tab_url_resolve(void *ctx, const char *base, const char *ref,                     char *out, ...` |
| `tab_write_full` | function | `src/tab_child_js.c:964` | `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 \|\| tab_write_full(wfd, text, xl) == 0) && write_view(wfd...` |
| `write_history` | function | `src/tab_child_js.c:82` | `int write_history(int wfd, child_state *cs)` |
| `write_scroll` | function | `src/tab_child_js.c:129` | `int write_scroll(int wfd, child_state *cs)` |
| `_GNU_SOURCE` | macro | `src/tab_child_motion.c:6` | `#define _GNU_SOURCE` |
| `child_motion` | function | `src/tab_child_motion.c:17` | `void child_motion(child_state *cs, const pv_view *v)` |
| `child_motion_free` | function | `src/tab_child_motion.c:25` | `void child_motion_free(child_state *cs)` |
| `motion_event` | function | `src/tab_child_motion.c:10` | `static void motion_event(void *user, int32_t node, int ev, int anim, uint32_t what, double after_...` |
| `by_handle` | function | `src/tab_child_point.c:13` | `static int by_handle(const void *a, const void *b)` |
| `child_elements_at` | function | `src/tab_child_point.c:55` | `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap)` |
| `has` | function | `src/tab_child_point.c:18` | `static int has(const dom_node_id *set, size_t n, dom_node_id h)` |
| `next_in` | function | `src/tab_child_point.c:23` | `static dom_node_id next_in(const dom_index *ix, const dom_node_id *set, size_t n, dom_node_id cur...` |
| `stack_inputs` | function | `src/tab_child_point.c:37` | `static void stack_inputs(child_state *cs, hs_elem *e)` |
| `FREEDOM_TAB_INTERNAL_H` | macro | `src/tab_internal.h:7` | `#define FREEDOM_TAB_INTERNAL_H` |
| `PV_MAX_CONTAINERS_WIRE` | macro | `src/tab_internal.h:117` | `#define PV_MAX_CONTAINERS_WIRE` |
| `TAB_ASYNC_THREADS` | macro | `src/tab_internal.h:170` | `#define TAB_ASYNC_THREADS` |
| `TAB_CANCEL_POLL_MS` | macro | `src/tab_internal.h:408` | `#define TAB_CANCEL_POLL_MS` |
| `TAB_CQ_REDERIVE_MAX` | macro | `src/tab_internal.h:298` | `#define TAB_CQ_REDERIVE_MAX` |
| `TAB_FRAME_OPENER_BIT` | macro | `src/tab_internal.h:145` | `#define TAB_FRAME_OPENER_BIT` |
| `TAB_IOBUF_BYTES` | macro | `src/tab_internal.h:74` | `#define TAB_IOBUF_BYTES` |
| `TAB_MAX_ASYNC_PENDING` | macro | `src/tab_internal.h:168` | `#define TAB_MAX_ASYNC_PENDING` |
| `TAB_MAX_BATCH_BYTES` | macro | `src/tab_internal.h:171` | `#define TAB_MAX_BATCH_BYTES` |
| `TAB_MAX_EXTERN_CSS` | macro | `src/tab_internal.h:192` | `#define TAB_MAX_EXTERN_CSS` |
| `TAB_MAX_GEOM_WORDS` | macro | `src/tab_internal.h:151` | `#define TAB_MAX_GEOM_WORDS` |
| `TAB_MAX_HIST_BYTES` | macro | `src/tab_internal.h:143` | `#define TAB_MAX_HIST_BYTES` |
| `TAB_MAX_HIST_OPS` | macro | `src/tab_internal.h:142` | `#define TAB_MAX_HIST_OPS` |
| `TAB_MAX_JS_JOBS` | macro | `src/tab_internal.h:178` | `#define TAB_MAX_JS_JOBS` |
| `TAB_MAX_NET_ROUNDS` | macro | `src/tab_internal.h:169` | `#define TAB_MAX_NET_ROUNDS` |
| `TAB_MAX_OPEN_BYTES` | macro | `src/tab_internal.h:148` | `#define TAB_MAX_OPEN_BYTES` |
| `TAB_MAX_RUNS` | macro | `src/tab_internal.h:113` | `#define TAB_MAX_RUNS` |
| `TAB_MAX_STORAGE` | macro | `src/tab_internal.h:138` | `#define TAB_MAX_STORAGE` |
| `TAB_MAX_SUBREQ` | macro | `src/tab_internal.h:175` | `#define TAB_MAX_SUBREQ` |
| `TAB_MAX_SUBRESOURCE` | macro | `src/tab_internal.h:177` | `#define TAB_MAX_SUBRESOURCE` |
| `TAB_MAX_UPLOAD` | macro | `src/tab_internal.h:176` | `#define TAB_MAX_UPLOAD` |
| `TAB_MAX_URL` | macro | `src/tab_internal.h:120` | `#define TAB_MAX_URL` |
| `TAB_MAX_USER_CSS` | macro | `src/tab_internal.h:193` | `#define TAB_MAX_USER_CSS` |
| `TAB_MAX_WS_MSG` | macro | `src/tab_internal.h:134` | `#define TAB_MAX_WS_MSG` |
| `TAB_NET_FRAMES_BIT` | macro | `src/tab_internal.h:146` | `#define TAB_NET_FRAMES_BIT` |
| `TAB_NET_WEBGL_BIT` | macro | `src/tab_internal.h:147` | `#define TAB_NET_WEBGL_BIT` |
| `TAB_SCREEN_H` | macro | `src/tab_internal.h:101` | `#define TAB_SCREEN_H` |
| `TAB_SCREEN_W` | macro | `src/tab_internal.h:100` | `#define TAB_SCREEN_W` |
| `TAB_WIRE_A_N` | macro | `src/tab_internal.h:106` | `#define TAB_WIRE_A_N` |
| `TAB_WIRE_BOX_F_N` | macro | `src/tab_internal.h:108` | `#define TAB_WIRE_BOX_F_N` |
| `TAB_WIRE_B_N` | macro | `src/tab_internal.h:107` | `#define TAB_WIRE_B_N` |
| `TAB_WIRE_GRID_N` | macro | `src/tab_internal.h:109` | `#define TAB_WIRE_GRID_N` |
| `TAB_WIRE_HEAD_N` | macro | `src/tab_internal.h:105` | `#define TAB_WIRE_HEAD_N` |
| `budget_remaining_ms` | function | `src/tab_internal.h:457` | `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);` |
| `child_attach_canvases` | function | `src/tab_internal.h:501` | `void child_attach_canvases(js_context *js, pv_view *v);` |
| `child_computed` | function | `src/tab_internal.h:431` | `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);` |
| `child_computed_style` | function | `src/tab_internal.h:428` | `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited, int *item);` |
| `child_cookie` | function | `src/tab_internal.h:437` | `const char *child_cookie(void *vctx, const char *set);` |
| `child_cookie_forget` | function | `src/tab_internal.h:438` | `void child_cookie_forget(child_state *cs);` |
| `child_cq` | function | `src/tab_internal.h:418` | `pv_cq_src *child_cq(child_state *cs);` |
| `child_cq_geometry_changed` | function | `src/tab_internal.h:419` | `void child_cq_geometry_changed(child_state *cs);` |
| `child_elements_at` | function | `src/tab_internal.h:430` | `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap);` |
| `child_ext_decode` | function | `src/tab_internal.h:480` | `wx_item *child_ext_decode(child_state *cs, size_t *n);` |
| `child_ext_inject` | function | `src/tab_internal.h:485` | `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len);` |
| `child_ext_run` | function | `src/tab_internal.h:483` | `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);` |
| `child_fetch` | function | `src/tab_internal.h:433` | `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...` |
| `child_fetch_stylesheets` | function | `src/tab_internal.h:463` | `void child_fetch_stylesheets(child_state *cs);` |
| `child_gl_exec` | function | `src/tab_internal.h:443` | `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);` |
| `child_handle_load` | function | `src/tab_internal.h:493` | `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...` |
| `child_js_flush` | function | `src/tab_internal.h:473` | `void child_js_flush(child_state *cs);` |
| `child_links_free` | function | `src/tab_internal.h:466` | `void child_links_free(child_state *cs);` |
| `child_links_install` | function | `src/tab_internal.h:464` | `int child_links_install(child_state *cs);` |
| `child_links_sync` | function | `src/tab_internal.h:465` | `void child_links_sync(child_state *cs);` |
| `child_load` | function | `src/tab_internal.h:453` | `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);` |
| `child_media_frames` | function | `src/tab_internal.h:441` | `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);` |
| `child_motion` | function | `src/tab_internal.h:448` | `void child_motion(child_state *cs, const pv_view *v);` |
| `child_motion_free` | function | `src/tab_internal.h:449` | `void child_motion_free(child_state *cs);` |
| `child_mse` | function | `src/tab_internal.h:442` | `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);` |
| `child_net_drain` | function | `src/tab_internal.h:444` | `void child_net_drain(child_state *cs, int settle_ms);` |
| `child_next_timer_ms` | function | `src/tab_internal.h:500` | `int32_t child_next_timer_ms(child_state *cs);` |
| `child_pointer_state` | function | `src/tab_internal.h:426` | `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last);` |
| `child_prepare_js` | function | `src/tab_internal.h:452` | `void child_prepare_js(child_state *cs);` |
| `child_rect` | function | `src/tab_internal.h:432` | `int child_rect(void *ctx, dom_node_id h, jg_rect *out, int client[2]);` |
| `child_reset_page` | function | `src/tab_internal.h:427` | `void child_reset_page(child_state *cs);` |
| `child_scroll_margins` | function | `src/tab_internal.h:491` | `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);` |
| `child_sheets` | function | `src/tab_internal.h:420` | `shc_cache *child_sheets(child_state *cs);` |
| `child_start_parser_async` | function | `src/tab_internal.h:445` | `int child_start_parser_async(child_state *cs, const char *src);` |
| `child_state` | struct | `src/tab_internal.h:203` | `` |
| `child_state_drawn` | function | `src/tab_internal.h:422` | `void child_state_drawn(child_state *cs, double ms);` |
| `child_state_stale` | function | `src/tab_internal.h:424` | `int child_state_stale(child_state *cs);` |
| `child_text` | function | `src/tab_internal.h:440` | `int child_text(void *vctx, const cvt_req *q, const char *family, const char *text, cvt_metrics *m, float **path);` |
| `child_user_css` | function | `src/tab_internal.h:476` | `void child_user_css(child_state *cs, const char *code, size_t n, int remove);` |
| `css_text` | struct | `src/tab_internal.h:197` | `` |
| `ctype_is_css` | function | `src/tab_internal.h:459` | `int ctype_is_css(const char *ctype);` |
| `ctype_is_javascript` | function | `src/tab_internal.h:458` | `int ctype_is_javascript(const char *ctype);` |
| `data_script` | function | `src/tab_internal.h:489` | `char *data_script(const char *url, size_t *len);` |
| `fd` | type_alias | `src/tab_internal.h:75` | `typedef struct tab_iobuf { int fd;` |
| `fd_write_io` | function | `src/tab_internal.h:439` | `int fd_write_io(void *c, void *buf, size_t n);` |
| `fetched` | function | `src/tab_internal.h:469` | `* load whose author sheets are not fetched (with them, every links compose includes it). */ void...` |
| `fn` | type_alias | `src/tab_internal.h:405` | `typedef struct tab_net_fn { tab_fetch_fn fn;` |
| `ignore_sigpipe` | function | `src/tab_internal.h:503` | `void ignore_sigpipe(void);` |
| `inject_video_into_view` | function | `src/tab_internal.h:488` | `void inject_video_into_view(child_state *cs, pv_view **vp);` |
| `load` | function | `src/tab_internal.h:327` | `* subresource requests this load (set per page: host in allow.conf AND js.conf);` |
| `log_external_skip` | function | `src/tab_internal.h:486` | `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);` |
| `net_reply` | struct | `src/tab_internal.h:307` | `` |
| `prof_lap` | function | `src/tab_internal.h:451` | `void prof_lap(const char *what, double *t0);` |
| `prof_now_ms` | function | `src/tab_internal.h:446` | `double prof_now_ms(void);` |
| `prof_on` | function | `src/tab_internal.h:450` | `int prof_on(void);` |
| `read_console` | function | `src/tab_internal.h:507` | `int read_console(int fd, fb_buffer *out);` |
| `read_field` | function | `src/tab_internal.h:505` | `int read_field(int fd, char **out, size_t *out_len);` |
| `read_view` | function | `src/tab_internal.h:506` | `int read_view(int fd, pv_view **out);` |
| `status` | type_alias | `src/tab_internal.h:307` | `typedef struct net_reply { int32_t status;` |
| `tab` | struct | `src/tab_internal.h:319` | `` |
| `tab_batch_fill` | function | `src/tab_internal.h:526` | `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);` |
| `tab_fetch_one` | function | `src/tab_internal.h:518` | `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...` |
| `tab_fetch_with` | function | `src/tab_internal.h:515` | `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...` |
| `tab_iobuf` | struct | `src/tab_internal.h:75` | `` |
| `tab_net_fn` | struct | `src/tab_internal.h:405` | `` |
| `tab_net_fn_free` | function | `src/tab_internal.h:525` | `void tab_net_fn_free(void *p);` |
| `tab_op_budget_us` | function | `src/tab_internal.h:523` | `int64_t tab_op_budget_us(const tab *t);` |
| `tab_read_full` | function | `src/tab_internal.h:416` | `int tab_read_full(int fd, void *buf, size_t n);` |
| `tab_read_subreq_fields` | function | `src/tab_internal.h:521` | `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);` |
| `tab_refresh_alive` | function | `src/tab_internal.h:504` | `void tab_refresh_alive(tab *t);` |
| `tab_retire_batch` | function | `src/tab_internal.h:511` | `void tab_retire_batch(tab *t);` |
| `tab_serve_subreq` | function | `src/tab_internal.h:524` | `int tab_serve_subreq(tab *t, int net_granted, int css_granted);` |
| `tab_spawned` | struct | `src/tab_internal.h:396` | `` |
| `tab_subreq_permitted` | function | `src/tab_internal.h:512` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);` |
| `tab_url_resolve` | function | `src/tab_internal.h:462` | `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);` |
| `tab_wflush` | function | `src/tab_internal.h:414` | `int tab_wflush(void);` |
| `tab_worker_run` | function | `src/tab_internal.h:502` | `void tab_worker_run(int rfd, int wfd);` |
| `tab_write_full` | function | `src/tab_internal.h:415` | `int tab_write_full(int fd, const void *buf, size_t n);` |
| `tab_write_reply` | function | `src/tab_internal.h:513` | `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...` |
| `tl_rbuf` | variable | `src/tab_internal.h:412` | `extern _Thread_local tab_iobuf tl_rbuf;` |
| `tl_wbuf` | variable | `src/tab_internal.h:413` | `extern _Thread_local tab_iobuf tl_wbuf;` |
| `unchanged` | function | `src/tab_internal.h:259` | `* is unchanged (spec/sheet_cache.md);` |
| `write_console` | function | `src/tab_internal.h:456` | `int write_console(int wfd, const fb_buffer *log);` |
| `write_history` | function | `src/tab_internal.h:490` | `int write_history(int wfd, child_state *cs);` |
| `write_op` | function | `src/tab_internal.h:508` | `int write_op(tab *t, uint8_t op);` |
| `write_opens` | function | `src/tab_internal.h:499` | `int write_opens(int wfd, child_state *cs);` |
| `write_scroll` | function | `src/tab_internal.h:492` | `int write_scroll(int wfd, child_state *cs);` |
| `write_storage` | function | `src/tab_internal.h:498` | `int write_storage(int wfd, child_state *cs);` |
| `write_view` | function | `src/tab_internal.h:455` | `int write_view(int wfd, const pv_view *v);` |
| `write_ws` | function | `src/tab_internal.h:497` | `int write_ws(int wfd, child_state *cs);` |
| `_GNU_SOURCE` | macro | `src/tab_parent.c:6` | `#define _GNU_SOURCE` |
| `deliver_input` | function | `src/tab_parent.c:1367` | `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)` |
| `dispose_main` | function | `src/tab_parent.c:1225` | `static void *dispose_main(void *arg)` |
| `do_click_at` | function | `src/tab_parent.c:773` | `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...` |
| `do_submit` | function | `src/tab_parent.c:803` | `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)` |
| `do_ws_event` | function | `src/tab_parent.c:1506` | `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,  ...` |
| `fd_read_io` | function | `src/tab_parent.c:194` | `static int fd_read_io(void *c, void *buf, size_t n)` |
| `gate_js_nav` | function | `src/tab_parent.c:504` | `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,        ...` |
| `geometry_encode` | function | `src/tab_parent.c:1308` | `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)` |
| `hist_ops_free` | function | `src/tab_parent.c:263` | `static void hist_ops_free(tab_hist_op *ops, size_t n)` |
| `is_activation_event` | function | `src/tab_parent.c:328` | `static int is_activation_event(const char *type)` |

Next: [SYMBOLS_p26.md](SYMBOLS_p26.md)
