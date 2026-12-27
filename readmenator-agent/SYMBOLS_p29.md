# Symbols (page 29 of 42)
Previous: [SYMBOLS_p28.md](SYMBOLS_p28.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `sqb_new_owned` | function | `src/subreq_batch.c:103` | `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *))` |
| `sqb_remove` | function | `src/subreq_batch.c:195` | `void sqb_remove(sqb *b, const size_t *idx, size_t k)` |
| `sqb_reset` | function | `src/subreq_batch.c:221` | `void sqb_reset(sqb *b)` |
| `sqb_result` | function | `src/subreq_batch.c:217` | `const sqb_res *sqb_result(const sqb *b, size_t i)` |
| `sqb_submit` | function | `src/subreq_batch.c:129` | `int sqb_submit(sqb *b, int refused, const sqb_req *req)` |
| `sqb_wait_all` | function | `src/subreq_batch.c:160` | `void sqb_wait_all(sqb *b)` |
| `sqb_wait_ready` | function | `src/subreq_batch.c:173` | `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap)` |
| `SVP_MAX_DASHES` | macro | `src/svg_paint.c:151` | `#define SVP_MAX_DASHES` |
| `svp_alpha` | function | `src/svg_paint.c:31` | `static double svp_alpha(int opacity, int paint_opacity)` |
| `svp_clip` | function | `src/svg_paint.c:164` | `static void svp_clip(cairo_t *cr, const sv_image *img, int k)` |
| `svp_draw` | function | `src/svg_paint.c:139` | `void svp_draw(cairo_t *cr, const sv_image *img,               double x, double y, double w, doubl...` |
| `svp_draw_ex` | function | `src/svg_paint.c:144` | `void svp_draw_ex(cairo_t *cr, const sv_image *img,                  double x, double y, double w,...` |
| `svp_draw_image` | function | `src/svg_paint.c:227` | `static void svp_draw_image(cairo_t *cr, const sv_shape *sh, svp_image_fn image, void *ctx)` |
| `svp_draw_images` | function | `src/svg_paint.c:242` | `void svp_draw_images(cairo_t *cr, const sv_image *img, double x, double y, double w, double h,   ...` |
| `svp_draw_text` | function | `src/svg_paint.c:126` | `static void svp_draw_text(cairo_t *cr, const sv_shape *sh, int current_rgb)` |
| `svp_rect_path` | function | `src/svg_paint.c:38` | `static void svp_rect_path(cairo_t *cr, const sv_shape *sh)` |
| `svp_set_dash` | function | `src/svg_paint.c:152` | `static void svp_set_dash(cairo_t *cr, const sv_shape *sh)` |
| `svp_set_gradient` | function | `src/svg_paint.c:187` | `static int svp_set_gradient(cairo_t *cr, const sv_grad *g, int current_rgb, double alpha)` |
| `svp_set_paint` | function | `src/svg_paint.c:216` | `static int svp_set_paint(cairo_t *cr, const sv_image *img, int grad, int packed, int current_rgb,...` |
| `svp_shape_path` | function | `src/svg_paint.c:73` | `static void svp_shape_path(cairo_t *cr, const sv_image *img, const sv_shape *sh)` |
| `sr_image` | function | `src/svg_raster.c:67` | `static cairo_surface_t *sr_image(void *vctx, const sv_shape *sh)` |
| `sr_image_drop` | function | `src/svg_raster.c:61` | `static void sr_image_drop(sr_images *c)` |
| `sr_images` | struct | `src/svg_raster.c:53` | `` |
| `sr_rasterize` | function | `src/svg_raster.c:93` | `img_status sr_rasterize(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `sr_skip_past` | function | `src/svg_raster.c:19` | `static size_t sr_skip_past(const uint8_t *b, size_t i, size_t n, const char *end)` |
| `sr_sniff` | function | `src/svg_raster.c:26` | `int sr_sniff(const uint8_t *bytes, size_t len)` |
| `sr_ws` | function | `src/svg_raster.c:15` | `static int sr_ws(uint8_t c)` |
| `SV_MAX_ATTRS` | macro | `src/svg_render.c:101` | `#define SV_MAX_ATTRS` |
| `SV_MAX_RULES` | macro | `src/svg_render.c:424` | `#define SV_MAX_RULES` |
| `id` | function | `src/svg_render.c:420` | `* one optional class and one optional id (comma lists split);` |
| `point` | function | `src/svg_render.c:892` | `* current point (SVG 8.3.6). */ int had = (prev == 'C' \|\| prev == 'c' \|\| prev == 'S' \|\| prev == 's');` |
| `r` | type_alias | `src/svg_render.c:433` | `typedef struct sv_sheet { sv_rule r[SV_MAX_RULES];` |
| `stack` | function | `src/svg_render.c:1447` | `* be able to drive the C stack (spec 2, SV_MAX_DEPTH);` |
| `stroke` | type_alias | `src/svg_render.c:202` | `typedef struct sv_ctx { int fill, stroke;` |
| `sv_apply_decls` | function | `src/svg_render.c:560` | `static void sv_apply_decls(sv_ctx *ctx, const char *st, size_t sl)` |
| `sv_apply_prop` | function | `src/svg_render.c:360` | `static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,                           const...` |
| `sv_arc_to_cubics` | function | `src/svg_render.c:724` | `static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,                             double x0, do...` |
| `sv_aspect` | function | `src/svg_render.c:1102` | `static void sv_aspect(const sv_attr *at, size_t nat, sv_image *out)` |
| `sv_attr` | struct | `src/svg_render.c:96` | `` |
| `sv_attr_get` | function | `src/svg_render.c:104` | `static const char *sv_attr_get(const sv_attr *at, size_t nat, const char *name, size_t *len)` |
| `sv_attr_len` | function | `src/svg_render.c:1213` | `static double sv_attr_len(const sv_attr *at, size_t nat, const char *name, double dflt, double ref)` |
| `sv_attr_num` | function | `src/svg_render.c:113` | `static double sv_attr_num(const sv_attr *at, size_t nat, const char *name, double dflt)` |
| `sv_collect_text` | function | `src/svg_render.c:1059` | `static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap)` |
| `sv_ctx` | struct | `src/svg_render.c:202` | `` |
| `sv_ctx_from_attrs` | function | `src/svg_render.c:572` | `static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat,                        ...` |
| `sv_ctx_from_inline_root` | function | `src/svg_render.c:601` | `static void sv_ctx_from_inline_root(sv_ctx *ctx, const sv_attr *at, size_t nat, const sv_sheet *sh)` |
| `sv_find` | function | `src/svg_render.c:1193` | `static int sv_find(sv_parser *P, sv_span ref, size_t *at, sv_tag *t)` |
| `sv_fit` | function | `src/svg_render.c:1077` | `void sv_fit(const sv_image *img, double dw, double dh,             double *scale_x, double *scale...` |
| `sv_flag` | function | `src/svg_render.c:802` | `static int sv_flag(const char *s, size_t n, size_t *i, double *out)` |
| `sv_grad_of` | function | `src/svg_render.c:1298` | `static int sv_grad_of(sv_parser *P, sv_span ref)` |
| `sv_grad_read` | function | `src/svg_render.c:1273` | `static void sv_grad_read(sv_parser *P, const sv_tag *t, sv_grad *g, int depth)` |
| `sv_grad_stops` | function | `src/svg_render.c:1244` | `static void sv_grad_stops(const sv_parser *P, const sv_tag *t, sv_grad *g)` |
| `sv_has_token` | function | `src/svg_render.c:529` | `static int sv_has_token(const char *l, size_t ln, const char *t, size_t tl)` |
| `sv_href` | function | `src/svg_render.c:1205` | `static sv_span sv_href(const sv_tag *t)` |
| `sv_id` | struct | `src/svg_render.c:615` | `` |
| `sv_ident_ch` | function | `src/svg_render.c:439` | `static int sv_ident_ch(char c)` |
| `sv_index_ids` | function | `src/svg_render.c:1157` | `static void sv_index_ids(sv_parser *P)` |
| `sv_is_digit` | function | `src/svg_render.c:30` | `static int sv_is_digit(char c)` |
| `sv_is_space` | function | `src/svg_render.c:26` | `static int sv_is_space(char c)` |
| `sv_lower` | function | `src/svg_render.c:32` | `static char sv_lower(char c)` |
| `sv_mat_identity` | function | `src/svg_render.c:220` | `static void sv_mat_identity(double *m)` |
| `sv_mat_mul` | function | `src/svg_render.c:225` | `static void sv_mat_mul(const double *a, const double *b, double *out)` |
| `sv_new_seg` | function | `src/svg_render.c:688` | `static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh)` |
| `sv_new_shape` | function | `src/svg_render.c:634` | `static sv_shape *sv_new_shape(sv_parser *P, int kind, const sv_ctx *ctx)` |
| `sv_overlay_of` | function | `src/svg_render.c:1331` | `static int sv_overlay_of(sv_parser *P, sv_span ref)` |
| `sv_paint` | function | `src/svg_render.c:155` | `static int sv_paint(const char *v, size_t vlen, int dflt)` |
| `sv_parse` | function | `src/svg_render.c:1131` | `sv_status sv_parse(const char *markup, size_t len, sv_image *out)` |
| `sv_parse_box` | function | `src/svg_render.c:1139` | `sv_status sv_parse_box(const char *markup, size_t len, sv_image *out, int root_fill,             ...` |
| `sv_parse_dashes` | function | `src/svg_render.c:324` | `static void sv_parse_dashes(const char *v, size_t vl, sv_ctx *ctx)` |
| `sv_parse_ex` | function | `src/svg_render.c:1135` | `sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)` |
| `sv_parse_path` | function | `src/svg_render.c:813` | `static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n)` |
| `sv_parse_points` | function | `src/svg_render.c:668` | `static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n)` |
| `sv_parse_root` | function | `src/svg_render.c:1643` | `static sv_status sv_parse_root(const char *markup, size_t len, sv_image *out, int root_fill,     ...` |
| `sv_parse_transform` | function | `src/svg_render.c:238` | `static void sv_parse_transform(const char *s, size_t n, double *m)` |
| `sv_parser` | struct | `src/svg_render.c:619` | `` |
| `sv_path_fn` | function | `src/svg_render.c:342` | `static sv_span sv_path_fn(const char *v, size_t n, int *even_odd)` |
| `sv_read_tag` | function | `src/svg_render.c:1182` | `static void sv_read_tag(const sv_parser *P, size_t at, sv_tag *t)` |
| `sv_root_len` | function | `src/svg_render.c:136` | `static double sv_root_len(const sv_attr *at, size_t nat, const char *name)` |
| `sv_rule` | struct | `src/svg_render.c:426` | `` |
| `sv_rule_matches` | function | `src/svg_render.c:540` | `static int sv_rule_matches(const sv_rule *r, const char *name, size_t nl,                        ...` |
| `sv_rule_selector` | function | `src/svg_render.c:445` | `static int sv_rule_selector(const char *s, size_t n, sv_rule *r)` |
| `sv_scan_attrs` | function | `src/svg_render.c:981` | `static void sv_scan_attrs(const char *s, size_t n, size_t *i,                           sv_attr *...` |
| `sv_seg_cubic` | function | `src/svg_render.c:710` | `static int sv_seg_cubic(sv_image *im, sv_shape *sh,                         double x1, double y1,...` |
| `sv_seg_line` | function | `src/svg_render.c:703` | `static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y)` |
| `sv_seg_move` | function | `src/svg_render.c:696` | `static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y)` |
| `sv_sep` | function | `src/svg_render.c:87` | `static void sv_sep(const char *s, size_t n, size_t *i)` |
| `sv_sheet` | struct | `src/svg_render.c:434` | `` |
| `sv_sheet_collect` | function | `src/svg_render.c:512` | `static void sv_sheet_collect(sv_sheet *sh, const char *m, size_t n)` |
| `sv_sheet_parse` | function | `src/svg_render.c:469` | `static void sv_sheet_parse(sv_sheet *sh, const char *s, size_t n)` |
| `sv_skip_subtree` | function | `src/svg_render.c:1027` | `static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen)` |
| `sv_span` | struct | `src/svg_render.c:176` | `` |
| `sv_span_eq` | function | `src/svg_render.c:37` | `static int sv_span_eq(const char *s, size_t n, const char *lit)` |
| `sv_stop_decls` | function | `src/svg_render.c:1237` | `static void sv_stop_decls(sv_stop *st, const char *d, size_t dl)` |
| `sv_stop_prop` | function | `src/svg_render.c:1224` | `static void sv_stop_prop(sv_stop *st, const char *n, size_t nl, const char *v, size_t vl)` |
| `sv_style_next` | function | `src/svg_render.c:297` | `static int sv_style_next(const char *s, size_t n, size_t *i,                          const char ...` |
| `sv_tag` | struct | `src/svg_render.c:1175` | `` |
| `sv_take_clip` | function | `src/svg_render.c:1367` | `static void sv_take_clip(sv_parser *P, sv_ctx *ctx, int use_depth)` |
| `sv_url_ref` | function | `src/svg_render.c:179` | `static sv_span sv_url_ref(const char *v, size_t n)` |
| `sv_use` | function | `src/svg_render.c:1412` | `static void sv_use(sv_parser *P, const sv_tag *u, const sv_ctx *ctx, int use_depth)` |
| `sv_vh` | function | `src/svg_render.c:1222` | `static double sv_vh(const sv_image *im)` |
| `sv_viewbox` | function | `src/svg_render.c:1144` | `static int sv_viewbox(const sv_attr *at, size_t nat, double v[4])` |
| `sv_vw` | function | `src/svg_render.c:1221` | `static double sv_vw(const sv_image *im)` |
| `sv_walk` | function | `src/svg_render.c:1424` | `sv_walk(P, at, SV_WALK_ONE, (sv_span)` |
| `sv_walk` | function | `src/svg_render.c:1440` | `static void sv_walk(sv_parser *P, size_t i, int mode, sv_span stop, const sv_ctx *base,          ...` |
| `sv_walk` | function | `src/svg_render.c:1683` | `sv_walk(&P, 0, SV_WALK_ALL, (sv_span)` |
| `_GNU_SOURCE` | macro | `src/tab.c:8` | `#define _GNU_SOURCE` |
| `adopt_worker` | function | `src/tab.c:242` | `static tab_status adopt_worker(const tab_spawned *sp, tab **out)` |
| `exec_worker_child` | function | `src/tab.c:174` | `static void exec_worker_child(int rfd, int wfd)` |
| `fn` | function | `src/tab.c:603` | `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);` |
| `ignore_sigpipe` | function | `src/tab.c:49` | `void ignore_sigpipe(void)` |
| `io_failure` | function | `src/tab.c:131` | `tab_status io_failure(tab *t)` |
| `lifeline_forked` | function | `src/tab.c:141` | `static void lifeline_forked(void)` |
| `lifeline_hold` | function | `src/tab.c:159` | `static void lifeline_hold(void)` |
| `lifeline_open` | function | `src/tab.c:145` | `static void lifeline_open(void)` |
| `parse_worker_fd` | function | `src/tab.c:17` | `static int parse_worker_fd(const char *s, int *out)` |
| `read_console` | function | `src/tab.c:76` | `int read_console(int fd, fb_buffer *out)` |
| `reap_spawned` | function | `src/tab.c:233` | `static void reap_spawned(const tab_spawned *sp, int kill_it)` |
| `send_request` | function | `src/tab.c:121` | `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)` |
| `spawn_worker` | function | `src/tab.c:201` | `static tab_status spawn_worker(tab_spawned *sp)` |
| `tab_batch_fill` | function | `src/tab.c:689` | `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,      ...` |
| `tab_csp` | function | `src/tab.c:426` | `const char *tab_csp(const tab *t)` |
| `tab_fetch_one` | function | `src/tab.c:612` | `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, siz...` |
| `tab_inflight_request_headers` | function | `src/tab.c:560` | `const char *tab_inflight_request_headers(void)` |
| `tab_is_apart` | function | `src/tab.c:410` | `int  tab_is_apart(const tab *t)` |
| `tab_is_opaque` | function | `src/tab.c:411` | `int  tab_is_opaque(const tab *t)` |
| `tab_last_phases` | function | `src/tab.c:454` | `void tab_last_phases(const tab *t, uint64_t us[TAB_PH_N])` |
| `tab_last_subreq_stats` | function | `src/tab.c:449` | `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)` |
| `tab_net_fn_free` | function | `src/tab.c:682` | `void tab_net_fn_free(void *p)` |
| `tab_note_css_served` | function | `src/tab.c:635` | `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,  ...` |
| `tab_op_budget_us` | function | `src/tab.c:631` | `int64_t tab_op_budget_us(const tab *t)` |
| `tab_open` | function | `src/tab.c:293` | `tab_status tab_open(tab **out)` |
| `tab_page_keep_view` | function | `src/tab.c:433` | `void tab_page_keep_view(tab_page *prev, tab_page *next)` |
| `tab_parse_worker_args` | function | `src/tab.c:29` | `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)` |
| `tab_prewarm` | function | `src/tab.c:264` | `void tab_prewarm(void)` |
| `tab_prewarmed` | function | `src/tab.c:270` | `int tab_prewarmed(void)` |
| `tab_prewarmed_pid` | function | `src/tab.c:277` | `int tab_prewarmed_pid(void)` |
| `tab_read_subreq_fields` | function | `src/tab.c:620` | `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,         ...` |
| `tab_referrer_policy` | function | `src/tab.c:413` | `int tab_referrer_policy(const tab *t)` |
| `tab_refresh_alive` | function | `src/tab.c:56` | `void tab_refresh_alive(tab *t)` |
| `tab_report_final_url` | function | `src/tab.c:549` | `void tab_report_final_url(const char *url)` |
| `tab_report_response_headers` | function | `src/tab.c:522` | `void tab_report_response_headers(const char *lines)` |
| `tab_retire_batch` | function | `src/tab.c:367` | `void tab_retire_batch(tab *t)` |
| `tab_serve_subreq` | function | `src/tab.c:651` | `int tab_serve_subreq(tab *t, int net_granted, int css_granted)` |
| `tab_set_async_fetcher` | function | `src/tab.c:378` | `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))` |
| `tab_set_cookie_jar` | function | `src/tab.c:501` | `void tab_set_cookie_jar(tab *t, tab_cookie_fn fn, const char *top)` |
| `tab_set_csp` | function | `src/tab.c:417` | `int tab_set_csp(tab *t, const char *list)` |
| `tab_set_css_allowed` | function | `src/tab.c:444` | `void tab_set_css_allowed(tab *t, int allowed)` |
| `tab_set_css_sink` | function | `src/tab.c:386` | `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)` |
| `tab_set_extensions` | function | `src/tab.c:490` | `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len)` |
| `tab_set_fetcher` | function | `src/tab.c:361` | `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)` |
| `tab_set_frame_id` | function | `src/tab.c:470` | `void tab_set_frame_id(tab *t, int id)` |
| `tab_set_frame_names` | function | `src/tab.c:475` | `void tab_set_frame_names(tab *t, const char *names)` |
| `tab_set_has_opener` | function | `src/tab.c:466` | `void tab_set_has_opener(tab *t, int on)` |
| `tab_set_identity` | function | `src/tab.c:458` | `void tab_set_identity(tab *t, const char *serialized)` |
| `tab_set_inline_handlers` | function | `src/tab.c:401` | `void tab_set_inline_handlers(tab *t, int on)` |
| `tab_set_layout` | function | `src/tab.c:341` | `void tab_set_layout(tab *t, tab_layout_fn fn, void *ctx)` |
| `tab_set_lazy_ticks` | function | `src/tab.c:428` | `void tab_set_lazy_ticks(tab *t, int on)` |
| `tab_set_live_frames` | function | `src/tab.c:316` | `void tab_set_live_frames(tab *t, int on)` |
| `tab_set_media_decoder` | function | `src/tab.c:347` | `void tab_set_media_decoder(tab *t, tab_media_fn fn, tab_pcm_fn pcm)` |
| `tab_set_mse` | function | `src/tab.c:353` | `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *))` |
| `tab_set_net_allowed` | function | `src/tab.c:396` | `void tab_set_net_allowed(tab *t, int allowed)` |
| `tab_set_op_net_budget_ms` | function | `src/tab.c:392` | `void tab_set_op_net_budget_ms(tab *t, int ms)` |
| `tab_set_referrer_policy` | function | `src/tab.c:405` | `void tab_set_referrer_policy(tab *t, int header)` |
| `tab_set_standing` | function | `src/tab.c:409` | `void tab_set_standing(tab *t, int opaque, int apart)` |
| `tab_set_text` | function | `src/tab.c:337` | `void tab_set_text(tab *t, tab_text_fn fn)` |
| `tab_set_viewport` | function | `src/tab.c:486` | `void tab_set_viewport(tab *t, int w, int h)` |
| `tab_set_viewport_w` | function | `src/tab.c:481` | `void tab_set_viewport_w(tab *t, int px)` |
| `tab_set_webgl` | function | `src/tab.c:318` | `int tab_set_webgl(tab *t, int on, const char *exe)` |
| `tab_shutdown_spare` | function | `src/tab.c:284` | `void tab_shutdown_spare(void)` |
| `tab_subreq_permitted` | function | `src/tab.c:508` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)` |
| `tab_take_final_url` | function | `src/tab.c:554` | `char *tab_take_final_url(void)` |
| `tab_take_response_headers` | function | `src/tab.c:540` | `char *tab_take_response_headers(void)` |
| `tab_watch_response_headers` | function | `src/tab.c:534` | `void tab_watch_response_headers(void)` |
| `tab_worker_dispatch` | function | `src/tab.c:39` | `void tab_worker_dispatch(int argc, char **argv)` |
| `tab_write_full` | function | `src/tab.c:574` | `&& tab_write_full(t->req_fd, &rlen, sizeof rlen) == 0 && (rlen == 0 \|\| tab_write_full(t->req_fd, rbody, rlen) == 0)...` |
| `tab_write_reply` | function | `src/tab.c:566` | `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,                  ...` |
| `write_op` | function | `src/tab.c:114` | `int write_op(tab *t, uint8_t op)` |
| `FB_MAX_FILE_BYTES` | function | `src/tab_child.c:769` | `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify  * the stream. ...` |
| `_GNU_SOURCE` | macro | `src/tab_child.c:6` | `#define _GNU_SOURCE` |
| `budget_remaining_ms` | function | `src/tab_child.c:799` | `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)` |
| `buffer` | function | `src/tab_child.c:728` | `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...` |
| `child_computed_style` | function | `src/tab_child.c:208` | `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,                          ...` |
| `child_cookie` | function | `src/tab_child.c:355` | `const char *child_cookie(void *vctx, const char *set)` |
| `child_cookie_forget` | function | `src/tab_child.c:351` | `void child_cookie_forget(child_state *cs)` |
| `child_cq` | function | `src/tab_child.c:31` | `pv_cq_src *child_cq(child_state *cs)` |
| `child_cq_width` | function | `src/tab_child.c:17` | `static int child_cq_width(void *ctx, dom_node_id node)` |
| `child_fetch` | function | `src/tab_child.c:402` | `int child_fetch(void *vctx, const char *method, const char *url,                        const cha...` |
| `child_fetch_async` | function | `src/tab_child.c:498` | `static int child_fetch_async(void *vctx, const char *method, const char *url,                    ...` |
| `child_load` | function | `src/tab_child.c:654` | `int child_load(child_state *cs, const char *html, size_t len, int run_js,                       i...` |
| `child_media_frames` | function | `src/tab_child.c:450` | `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)` |
| `child_media_pcm` | function | `src/tab_child.c:457` | `int child_media_pcm(void *vctx, const uint8_t *bytes, size_t len, mpc_set *out)` |
| `child_mse` | function | `src/tab_child.c:464` | `int child_mse(void *vctx, const mw_req *q, mw_rep *rep)` |
| `child_net_drain` | function | `src/tab_child.c:514` | `void child_net_drain(child_state *cs, int settle_ms)` |
| `child_now_us` | function | `src/tab_child.c:57` | `uint64_t child_now_us(void)` |
| `child_pointer_state` | function | `src/tab_child.c:93` | `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last)` |
| `child_read_reply` | function | `src/tab_child.c:373` | `static int child_read_reply(child_state *cs, net_reply *out)` |
| `child_reset_page` | function | `src/tab_child.c:110` | `void child_reset_page(child_state *cs)` |
| `child_sheets` | function | `src/tab_child.c:61` | `shc_cache *child_sheets(child_state *cs)` |
| `child_sri_ok` | function | `src/tab_child.c:597` | `int child_sri_ok(child_state *cs, const char *integrity, const char *body, size_t len, const char...` |
| `child_start_parser_async` | function | `src/tab_child.c:573` | `int child_start_parser_async(child_state *cs, const char *src, const char *integrity)` |
| `child_state_drawn` | function | `src/tab_child.c:79` | `void child_state_drawn(child_state *cs, double ms)` |
| `child_state_now` | function | `src/tab_child.c:70` | `static cch_state *child_state_now(child_state *cs)` |
| `child_state_serial` | function | `src/tab_child.c:74` | `static unsigned child_state_serial(child_state *cs)` |
| `child_state_stale` | function | `src/tab_child.c:85` | `int child_state_stale(child_state *cs)` |
| `child_text` | function | `src/tab_child.c:421` | `int child_text(void *vctx, const cvt_req *q, const char *family, const char *text, cvt_metrics *m...` |
| `child_write_subreq` | function | `src/tab_child.c:315` | `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url, ...` |
| `computed_signature` | function | `src/tab_child.c:165` | `static uint64_t computed_signature(dom_index *idx)` |
| `ctype_is_css` | function | `src/tab_child.c:822` | `int ctype_is_css(const char *ctype)` |
| `ctype_is_javascript` | function | `src/tab_child.c:813` | `int ctype_is_javascript(const char *ctype)` |
| `fd_read_io` | function | `src/tab_child.c:417` | `static int fd_read_io(void *c, void *buf, size_t n)` |
| `fd_write_io` | function | `src/tab_child.c:418` | `int fd_write_io(void *c, void *buf, size_t n)` |
| `log_external_skip` | function | `src/tab_child.c:830` | `void log_external_skip(fb_buffer *log, const char *kind, const char *why,                        ...` |
| `net_reply_free` | function | `src/tab_child.c:312` | `static void net_reply_free(net_reply *r)` |
| `prof_lap` | function | `src/tab_child.c:616` | `void prof_lap(const char *what, double *t0)` |
| `prof_now_ms` | function | `src/tab_child.c:606` | `double prof_now_ms(void)` |
| `prof_on` | function | `src/tab_child.c:611` | `int prof_on(void)` |
| `put_literal` | function | `src/tab_child.c:558` | `static char *put_literal(char *w, const char *s)` |
| `run` | function | `src/tab_child.c:843` | `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).  * Call after every ...` |
| `run_js` | function | `src/tab_child.c:627` | `* regardless of run_js (a no-JS load simply never records a request). */ /* Installs the page-ind...` |
| `send_media` | function | `src/tab_child.c:442` | `static int send_media(child_state *cs, uint8_t tag, const uint8_t *bytes, size_t len)` |
| `sig_mix` | function | `src/tab_child.c:157` | `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)` |
| `_GNU_SOURCE` | macro | `src/tab_child_base.c:9` | `#define _GNU_SOURCE` |
| `child_abs` | function | `src/tab_child_base.c:39` | `const char *child_abs(child_state *cs, const char *url, char *out, size_t cap)` |
| `child_base` | function | `src/tab_child_base.c:13` | `const char *child_base(child_state *cs)` |
| `child_base_forget` | function | `src/tab_child_base.c:33` | `void child_base_forget(child_state *cs)` |
| `child_write_view` | function | `src/tab_child_base.c:44` | `int child_write_view(int wfd, child_state *cs, pv_view *v)` |
| `CB_DEPTH` | macro | `src/tab_child_box.c:13` | `#define CB_DEPTH` |
| `CB_SIBLINGS` | macro | `src/tab_child_box.c:14` | `#define CB_SIBLINGS` |
| `_GNU_SOURCE` | macro | `src/tab_child_box.c:9` | `#define _GNU_SOURCE` |
| `below_siblings` | function | `src/tab_child_box.c:74` | `static int below_siblings(child_state *cs, dom_node_id parent, dom_node_id h, int top)` |
| `block_level` | function | `src/tab_child_box.c:60` | `static int block_level(const char *d)` |
| `bt` | type_alias | `src/tab_child_box.c:15` | `typedef struct cb_edges { int ml, mr, pl, pr, pt, bl, br, bt;` |
| `cb_edges` | struct | `src/tab_child_box.c:16` | `` |
| `child_rect` | function | `src/tab_child_box.c:156` | `int child_rect(void *ctx, dom_node_id h, jg_rect *out, int client[2])` |
| `content_of` | function | `src/tab_child_box.c:65` | `static void content_of(child_state *cs, dom_node_id h, const css_style *st, const jg_rect *r, int...` |
| `edges_of` | function | `src/tab_child_box.c:32` | `static cb_edges edges_of(child_state *cs, dom_node_id h, const css_style *st, int base)` |
| `hold_item_margins` | function | `src/tab_child_box.c:86` | `static void hold_item_margins(child_state *cs, dom_node_id h, css_style *st, jg_rect *out)` |
| `px_of` | function | `src/tab_child_box.c:18` | `static int px_of(int v, int pm, int base)` |
| `resolve` | function | `src/tab_child_box.c:102` | `static int resolve(child_state *cs, dom_node_id h, jg_rect *out, int depth)` |
| `style_of` | function | `src/tab_child_box.c:53` | `static int style_of(child_state *cs, dom_node_id h, css_style *st, char disp[32])` |
| `tag_is` | function | `src/tab_child_box.c:23` | `static int tag_is(child_state *cs, dom_node_id h, const char *const *names, size_t n)` |
| `SHUT` | macro | `src/tab_child_csp.c:11` | `#define SHUT` |
| `_GNU_SOURCE` | macro | `src/tab_child_csp.c:5` | `#define _GNU_SOURCE` |
| `child_csp_install` | function | `src/tab_child_csp.c:99` | `int child_csp_install(child_state *cs)` |
| `child_csp_metas` | function | `src/tab_child_csp.c:21` | `int child_csp_metas(child_state *cs)` |
| `child_csp_request_ok` | function | `src/tab_child_csp.c:116` | `int child_csp_request_ok(child_state *cs, const char *url, const rqm_ask *ask)` |
| `child_csp_script_ok` | function | `src/tab_child_csp.c:101` | `int child_csp_script_ok(child_state *cs, const hp_script *s)` |
| `child_csp_style_attrs` | function | `src/tab_child_csp.c:83` | `int child_csp_style_attrs(child_state *cs)` |
| `child_csp_styles` | function | `src/tab_child_csp.c:43` | `int child_csp_styles(child_state *cs)` |
| `refused` | function | `src/tab_child_csp.c:14` | `static void refused(child_state *cs, const char *what, cspm_kind k, const char *url)` |
| `style_attr_ok` | function | `src/tab_child_csp.c:76` | `static int style_attr_ok(void *ctx, const char *text, size_t len)` |
| `TAB_EXT_PATH_CAP` | macro | `src/tab_child_css.c:324` | `#define TAB_EXT_PATH_CAP` |
| `_GNU_SOURCE` | macro | `src/tab_child_css.c:6` | `#define _GNU_SOURCE` |
| `adopted_last` | function | `src/tab_child_css.c:205` | `static void adopted_last(child_state *cs)` |
| `child_ext_css_compose` | function | `src/tab_child_css.c:227` | `void child_ext_css_compose(child_state *cs)` |
| `child_get_sheet` | function | `src/tab_child_css.c:40` | `static char *child_get_sheet(child_state *cs, const char *kind, const char *url, const char *inte...` |
| `child_js_flush` | function | `src/tab_child_css.c:510` | `void child_js_flush(child_state *cs)` |
| `child_links_free` | function | `src/tab_child_css.c:404` | `void child_links_free(child_state *cs)` |
| `child_links_install` | function | `src/tab_child_css.c:447` | `int child_links_install(child_state *cs)` |
| `child_links_sync` | function | `src/tab_child_css.c:453` | `void child_links_sync(child_state *cs)` |
| `child_user_css` | function | `src/tab_child_css.c:478` | `void child_user_css(child_state *cs, const char *code, size_t n, int remove)` |
| `css_text_emit` | function | `src/tab_child_css.c:33` | `static int css_text_emit(void *ctx, const char *s, size_t n)` |
| `css_text_put` | function | `src/tab_child_css.c:16` | `static int css_text_put(css_text *t, const char *s, size_t n)` |
| `css_text_wrap` | function | `src/tab_child_css.c:83` | `static int css_text_wrap(css_text *t, const ci_import *cond)` |
| `element_policy` | function | `src/tab_child_css.c:368` | `static int element_policy(child_state *cs, dom_node_id node)` |
| `ext_css_first` | function | `src/tab_child_css.c:195` | `static void ext_css_first(child_state *cs)` |
| `extern_append` | function | `src/tab_child_css.c:162` | `static void extern_append(child_state *cs, const css_text *t, const char *src, int raw)` |
| `extern_css_append` | function | `src/tab_child_css.c:178` | `static void extern_css_append(child_state *cs, const css_text *t, const char *src)` |
| `inline_imports_fetch` | function | `src/tab_child_css.c:299` | `static void inline_imports_fetch(child_state *cs)` |
| `link_accept` | function | `src/tab_child_css.c:412` | `static int link_accept(child_state *cs, uint32_t id, const char *body, size_t len)` |
| `link_reply` | function | `src/tab_child_css.c:428` | `static int link_reply(void *vctx, uint32_t id, int status, const char *ctype,                    ...` |
| `link_sheet` | function | `src/tab_child_css.c:338` | `static int link_sheet(void *vctx, dom_node_id h, int who, const char *set, size_t set_len, const ...` |
| `links_compose` | function | `src/tab_child_css.c:235` | `static void links_compose(child_state *cs)` |
| `links_scan` | function | `src/tab_child_css.c:266` | `static int links_scan(child_state *cs)` |
| `sheet_expand` | function | `src/tab_child_css.c:112` | `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,        ...` |
| `sheet_keep_source` | function | `src/tab_child_css.c:325` | `static void sheet_keep_source(child_state *cs, uint32_t id, const char *url, const char *body, si...` |
| `sheet_text` | function | `src/tab_child_css.c:183` | `static int sheet_text(child_state *cs, const char *url, const char *body, size_t blen, css_text *...` |
| `window` | function | `src/tab_child_css.c:377` | `* the net window (cs->net_active). */ void child_fetch_stylesheets(child_state *cs)` |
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
| `WHERE` | function | `src/tab_child_js.c:844` | `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...` |
| `_GNU_SOURCE` | macro | `src/tab_child_js.c:6` | `#define _GNU_SOURCE` |
| `autofocus_node` | function | `src/tab_child_js.c:111` | `static dom_node_id autofocus_node(const dom_index *idx)` |
| `buffer` | function | `src/tab_child_js.c:703` | `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...` |
| `child_ext_decode` | function | `src/tab_child_js.c:241` | `wx_item *child_ext_decode(child_state *cs, size_t *n)` |
| `child_ext_inject` | function | `src/tab_child_js.c:424` | `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len)` |
| `child_ext_run` | function | `src/tab_child_js.c:373` | `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at)` |
| `child_frame_fetch` | function | `src/tab_child_js.c:459` | `static int child_frame_fetch(void *ctx, const char *method, const char *url, const char *body, si...` |
| `child_handle_load` | function | `src/tab_child_js.c:469` | `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,                   ...` |
| `child_prescript_view` | function | `src/tab_child_js.c:187` | `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,              ...` |
| `child_send_preview` | function | `src/tab_child_js.c:219` | `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)` |
| `content` | function | `src/tab_child_js.c:927` | `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...` |
| `does` | function | `src/tab_child_js.c:585` | `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js...` |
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
| `libraries` | function | `src/tab_child_js.c:623` | `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...` |
| `once` | function | `src/tab_child_js.c:1001` | `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);` |
| `page` | function | `src/tab_child_js.c:935` | `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...` |
| `swap` | function | `src/tab_child_js.c:1017` | `* display:none hiding an element via class swap (CSS, not      * DOM removal). */     if (ok && v...` |
| `tab_mod_fetch` | function | `src/tab_child_js.c:60` | `static char *tab_mod_fetch(void *host, const char *url, size_t *len)` |
| `tab_mod_resolve` | function | `src/tab_child_js.c:30` | `static int tab_mod_resolve(void *host, const char *base, const char *spec,                       ...` |
| `tab_url_resolve` | function | `src/tab_child_js.c:16` | `int tab_url_resolve(void *ctx, const char *base, const char *ref,                     char *out, ...` |
| `tab_write_full` | function | `src/tab_child_js.c:1033` | `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 \|\| tab_write_full(wfd, text, xl) == 0) &&...` |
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
| `BASE_SCAN_MAX` | macro | `src/tab_internal.h:488` | `#define BASE_SCAN_MAX` |
| `FREEDOM_TAB_INTERNAL_H` | macro | `src/tab_internal.h:7` | `#define FREEDOM_TAB_INTERNAL_H` |
| `PV_MAX_CONTAINERS_WIRE` | macro | `src/tab_internal.h:124` | `#define PV_MAX_CONTAINERS_WIRE` |
| `TAB_ASYNC_THREADS` | macro | `src/tab_internal.h:184` | `#define TAB_ASYNC_THREADS` |
| `TAB_CANCEL_POLL_MS` | macro | `src/tab_internal.h:457` | `#define TAB_CANCEL_POLL_MS` |
| `TAB_CQ_REDERIVE_MAX` | macro | `src/tab_internal.h:332` | `#define TAB_CQ_REDERIVE_MAX` |
| `TAB_FRAME_OPENER_BIT` | macro | `src/tab_internal.h:154` | `#define TAB_FRAME_OPENER_BIT` |
| `TAB_IOBUF_BYTES` | macro | `src/tab_internal.h:81` | `#define TAB_IOBUF_BYTES` |
| `TAB_MAX_ASYNC_PENDING` | macro | `src/tab_internal.h:182` | `#define TAB_MAX_ASYNC_PENDING` |
| `TAB_MAX_BATCH_BYTES` | macro | `src/tab_internal.h:185` | `#define TAB_MAX_BATCH_BYTES` |
| `TAB_MAX_EXTERN_CSS` | macro | `src/tab_internal.h:206` | `#define TAB_MAX_EXTERN_CSS` |
| `TAB_MAX_GEOM_WORDS` | macro | `src/tab_internal.h:161` | `#define TAB_MAX_GEOM_WORDS` |
| `TAB_MAX_HIST_BYTES` | macro | `src/tab_internal.h:152` | `#define TAB_MAX_HIST_BYTES` |
| `TAB_MAX_HIST_OPS` | macro | `src/tab_internal.h:151` | `#define TAB_MAX_HIST_OPS` |
| `TAB_MAX_JS_JOBS` | macro | `src/tab_internal.h:192` | `#define TAB_MAX_JS_JOBS` |
| `TAB_MAX_NET_ROUNDS` | macro | `src/tab_internal.h:183` | `#define TAB_MAX_NET_ROUNDS` |
| `TAB_MAX_OPEN_BYTES` | macro | `src/tab_internal.h:158` | `#define TAB_MAX_OPEN_BYTES` |
| `TAB_MAX_RUNS` | macro | `src/tab_internal.h:120` | `#define TAB_MAX_RUNS` |
| `TAB_MAX_STORAGE` | macro | `src/tab_internal.h:147` | `#define TAB_MAX_STORAGE` |
| `TAB_MAX_SUBREQ` | macro | `src/tab_internal.h:189` | `#define TAB_MAX_SUBREQ` |
| `TAB_MAX_SUBRESOURCE` | macro | `src/tab_internal.h:191` | `#define TAB_MAX_SUBRESOURCE` |
| `TAB_MAX_UPLOAD` | macro | `src/tab_internal.h:190` | `#define TAB_MAX_UPLOAD` |
| `TAB_MAX_URL` | macro | `src/tab_internal.h:127` | `#define TAB_MAX_URL` |
| `TAB_MAX_USER_CSS` | macro | `src/tab_internal.h:207` | `#define TAB_MAX_USER_CSS` |
| `TAB_MAX_WS_MSG` | macro | `src/tab_internal.h:143` | `#define TAB_MAX_WS_MSG` |
| `TAB_NET_FRAMES_BIT` | macro | `src/tab_internal.h:155` | `#define TAB_NET_FRAMES_BIT` |
| `TAB_NET_INLINE_BIT` | macro | `src/tab_internal.h:156` | `#define TAB_NET_INLINE_BIT` |
| `TAB_NET_WEBGL_BIT` | macro | `src/tab_internal.h:157` | `#define TAB_NET_WEBGL_BIT` |
| `TAB_SCREEN_H` | macro | `src/tab_internal.h:108` | `#define TAB_SCREEN_H` |
| `TAB_SCREEN_W` | macro | `src/tab_internal.h:107` | `#define TAB_SCREEN_W` |
| `TAB_WIRE_A_N` | macro | `src/tab_internal.h:113` | `#define TAB_WIRE_A_N` |
| `TAB_WIRE_BOX_F_N` | macro | `src/tab_internal.h:115` | `#define TAB_WIRE_BOX_F_N` |
| `TAB_WIRE_B_N` | macro | `src/tab_internal.h:114` | `#define TAB_WIRE_B_N` |
| `TAB_WIRE_GRID_N` | macro | `src/tab_internal.h:116` | `#define TAB_WIRE_GRID_N` |
| `TAB_WIRE_HEAD_N` | macro | `src/tab_internal.h:112` | `#define TAB_WIRE_HEAD_N` |
| `budget_remaining_ms` | function | `src/tab_internal.h:531` | `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);` |
| `child_abs` | function | `src/tab_internal.h:501` | `const char *child_abs(child_state *cs, const char *url, char *out, size_t cap);` |
| `child_attach_canvases` | function | `src/tab_internal.h:576` | `void child_attach_canvases(js_context *js, pv_view *v);` |
| `child_base` | function | `src/tab_internal.h:489` | `const char *child_base(child_state *cs);` |
| `child_base_forget` | function | `src/tab_internal.h:490` | `void child_base_forget(child_state *cs);` |
| `child_computed` | function | `src/tab_internal.h:480` | `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);` |
| `child_computed_style` | function | `src/tab_internal.h:477` | `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited, int *item);` |
| `child_cookie` | function | `src/tab_internal.h:507` | `const char *child_cookie(void *vctx, const char *set);` |
| `child_cookie_forget` | function | `src/tab_internal.h:508` | `void child_cookie_forget(child_state *cs);` |
| `child_cq` | function | `src/tab_internal.h:467` | `pv_cq_src *child_cq(child_state *cs);` |
| `child_cq_geometry_changed` | function | `src/tab_internal.h:468` | `void child_cq_geometry_changed(child_state *cs);` |
| `child_csp_install` | function | `src/tab_internal.h:494` | `int child_csp_install(child_state *cs);` |
| `child_csp_metas` | function | `src/tab_internal.h:493` | `int child_csp_metas(child_state *cs);` |
| `child_csp_request_ok` | function | `src/tab_internal.h:500` | `int child_csp_request_ok(child_state *cs, const char *url, const rqm_ask *ask);` |
| `child_csp_script_ok` | function | `src/tab_internal.h:499` | `int child_csp_script_ok(child_state *cs, const hp_script *s);` |
| `child_csp_style_attrs` | function | `src/tab_internal.h:498` | `int child_csp_style_attrs(child_state *cs);` |
| `child_csp_styles` | function | `src/tab_internal.h:497` | `int child_csp_styles(child_state *cs);` |
| `child_debug_attach` | function | `src/tab_internal.h:555` | `void child_debug_attach(child_state *cs);` |
| `child_elements_at` | function | `src/tab_internal.h:479` | `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap);` |
| `child_ext_decode` | function | `src/tab_internal.h:554` | `wx_item *child_ext_decode(child_state *cs, size_t *n);` |
| `child_ext_inject` | function | `src/tab_internal.h:560` | `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len);` |
| `child_ext_run` | function | `src/tab_internal.h:558` | `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);` |
| `child_fetch` | function | `src/tab_internal.h:503` | `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...` |
| `child_fetch_stylesheets` | function | `src/tab_internal.h:537` | `void child_fetch_stylesheets(child_state *cs);` |
| `child_gl_exec` | function | `src/tab_internal.h:514` | `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);` |
| `child_handle_load` | function | `src/tab_internal.h:568` | `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...` |
| `child_js_flush` | function | `src/tab_internal.h:547` | `void child_js_flush(child_state *cs);` |
| `child_layout` | function | `src/tab_internal.h:485` | `void child_layout(void *ctx);` |
| `child_links_free` | function | `src/tab_internal.h:540` | `void child_links_free(child_state *cs);` |
| `child_links_install` | function | `src/tab_internal.h:538` | `int child_links_install(child_state *cs);` |
| `child_links_sync` | function | `src/tab_internal.h:539` | `void child_links_sync(child_state *cs);` |
| `child_load` | function | `src/tab_internal.h:527` | `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);` |
| `child_media_frames` | function | `src/tab_internal.h:511` | `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);` |
| `child_media_pcm` | function | `src/tab_internal.h:513` | `int child_media_pcm(void *vctx, const uint8_t *bytes, size_t len, mpc_set *out);` |
| `child_motion` | function | `src/tab_internal.h:522` | `void child_motion(child_state *cs, const pv_view *v);` |
| `child_motion_free` | function | `src/tab_internal.h:523` | `void child_motion_free(child_state *cs);` |
| `child_mse` | function | `src/tab_internal.h:512` | `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);` |
| `child_net_drain` | function | `src/tab_internal.h:515` | `void child_net_drain(child_state *cs, int settle_ms);` |
| `child_next_timer_ms` | function | `src/tab_internal.h:575` | `int32_t child_next_timer_ms(child_state *cs);` |
| `child_now_us` | function | `src/tab_internal.h:520` | `uint64_t child_now_us(void);` |
| `child_pointer_state` | function | `src/tab_internal.h:475` | `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last);` |
| `child_prepare_js` | function | `src/tab_internal.h:526` | `void child_prepare_js(child_state *cs);` |
| `child_rect` | function | `src/tab_internal.h:481` | `int child_rect(void *ctx, dom_node_id h, jg_rect *out, int client[2]);` |
| `child_reset_page` | function | `src/tab_internal.h:476` | `void child_reset_page(child_state *cs);` |
| `child_scroll_margins` | function | `src/tab_internal.h:566` | `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);` |
| `child_sheets` | function | `src/tab_internal.h:469` | `shc_cache *child_sheets(child_state *cs);` |
| `child_sri_ok` | function | `src/tab_internal.h:518` | `int child_sri_ok(child_state *cs, const char *integrity, const char *body, size_t len, const char *url);` |
| `child_start_parser_async` | function | `src/tab_internal.h:516` | `int child_start_parser_async(child_state *cs, const char *src, const char *integrity);` |
| `child_state` | struct | `src/tab_internal.h:217` | `` |
| `child_state_drawn` | function | `src/tab_internal.h:471` | `void child_state_drawn(child_state *cs, double ms);` |
| `child_state_stale` | function | `src/tab_internal.h:473` | `int child_state_stale(child_state *cs);` |
| `child_text` | function | `src/tab_internal.h:510` | `int child_text(void *vctx, const cvt_req *q, const char *family, const char *text, cvt_metrics *m, float **path);` |
| `child_user_css` | function | `src/tab_internal.h:550` | `void child_user_css(child_state *cs, const char *code, size_t n, int remove);` |
| `child_write_view` | function | `src/tab_internal.h:502` | `int child_write_view(int wfd, child_state *cs, pv_view *v);` |
| `css_text` | struct | `src/tab_internal.h:211` | `` |
| `ctype_is_css` | function | `src/tab_internal.h:533` | `int ctype_is_css(const char *ctype);` |
| `ctype_is_javascript` | function | `src/tab_internal.h:532` | `int ctype_is_javascript(const char *ctype);` |
| `data_script` | function | `src/tab_internal.h:564` | `char *data_script(const char *url, size_t *len);` |
| `fd` | type_alias | `src/tab_internal.h:82` | `typedef struct tab_iobuf { int fd;` |
| `fd_write_io` | function | `src/tab_internal.h:509` | `int fd_write_io(void *c, void *buf, size_t n);` |
| `fetched` | function | `src/tab_internal.h:543` | `* load whose author sheets are not fetched (with them, every links compose includes it). */ void...` |
| `fn` | type_alias | `src/tab_internal.h:454` | `typedef struct tab_net_fn { tab_fetch_fn fn;` |
| `ignore_sigpipe` | function | `src/tab_internal.h:578` | `void ignore_sigpipe(void);` |
| `inject_video_into_view` | function | `src/tab_internal.h:563` | `void inject_video_into_view(child_state *cs, pv_view **vp);` |
| `load` | function | `src/tab_internal.h:361` | `* subresource requests this load (set per page: host in allow.conf AND js.conf);` |
| `log_external_skip` | function | `src/tab_internal.h:561` | `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);` |
| `net_reply` | struct | `src/tab_internal.h:341` | `` |
| `one` | function | `src/tab_internal.h:483` | `* script about to measure gets one (jd_layout_fn). */ int child_install_geometry(child_state *cs, const int32_t...` |
| `prof_lap` | function | `src/tab_internal.h:525` | `void prof_lap(const char *what, double *t0);` |
| `prof_now_ms` | function | `src/tab_internal.h:519` | `double prof_now_ms(void);` |
| `prof_on` | function | `src/tab_internal.h:524` | `int prof_on(void);` |
| `read_console` | function | `src/tab_internal.h:584` | `int read_console(int fd, fb_buffer *out);` |
| `read_field` | function | `src/tab_internal.h:580` | `int read_field(int fd, char **out, size_t *out_len);` |
| `read_field_max` | function | `src/tab_internal.h:581` | `int read_field_max(int fd, char **out, size_t *out_len, size_t max);` |
| `read_view` | function | `src/tab_internal.h:583` | `int read_view(int fd, pv_view **out);` |
| `status` | type_alias | `src/tab_internal.h:341` | `typedef struct net_reply { int32_t status;` |
| `tab` | struct | `src/tab_internal.h:353` | `` |
| `tab_batch_fill` | function | `src/tab_internal.h:603` | `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);` |
| `tab_fetch_one` | function | `src/tab_internal.h:595` | `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...` |
| `tab_fetch_with` | function | `src/tab_internal.h:592` | `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...` |
| `tab_iobuf` | struct | `src/tab_internal.h:82` | `` |
| `tab_net_fn` | struct | `src/tab_internal.h:454` | `` |
| `tab_net_fn_free` | function | `src/tab_internal.h:602` | `void tab_net_fn_free(void *p);` |
| `tab_op_budget_us` | function | `src/tab_internal.h:600` | `int64_t tab_op_budget_us(const tab *t);` |
| `tab_read_full` | function | `src/tab_internal.h:465` | `int tab_read_full(int fd, void *buf, size_t n);` |
| `tab_read_subreq_fields` | function | `src/tab_internal.h:598` | `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);` |
| `tab_refresh_alive` | function | `src/tab_internal.h:579` | `void tab_refresh_alive(tab *t);` |
| `tab_retire_batch` | function | `src/tab_internal.h:588` | `void tab_retire_batch(tab *t);` |
| `tab_serve_subreq` | function | `src/tab_internal.h:601` | `int tab_serve_subreq(tab *t, int net_granted, int css_granted);` |
| `tab_spawned` | struct | `src/tab_internal.h:445` | `` |
| `tab_subreq_permitted` | function | `src/tab_internal.h:589` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);` |
| `tab_url_resolve` | function | `src/tab_internal.h:536` | `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);` |
| `tab_wflush` | function | `src/tab_internal.h:463` | `int tab_wflush(void);` |

Next: [SYMBOLS_p30.md](SYMBOLS_p30.md)
