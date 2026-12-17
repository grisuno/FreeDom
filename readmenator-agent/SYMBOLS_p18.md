# Symbols (page 18 of 27)
Previous: [SYMBOLS_p17.md](SYMBOLS_p17.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `svp_draw` | function | `src/svg_paint.c:139` | `void svp_draw(cairo_t *cr, const sv_image *img,               double x, double y, double w, doubl...` |
| `svp_draw_ex` | function | `src/svg_paint.c:144` | `void svp_draw_ex(cairo_t *cr, const sv_image *img,                  double x, double y, double w,...` |
| `svp_draw_text` | function | `src/svg_paint.c:126` | `static void svp_draw_text(cairo_t *cr, const sv_shape *sh, int current_rgb)` |
| `svp_rect_path` | function | `src/svg_paint.c:38` | `static void svp_rect_path(cairo_t *cr, const sv_shape *sh)` |
| `svp_shape_path` | function | `src/svg_paint.c:73` | `static void svp_shape_path(cairo_t *cr, const sv_image *img, const sv_shape *sh)` |
| `sr_rasterize` | function | `src/svg_raster.c:50` | `img_status sr_rasterize(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `sr_skip_past` | function | `src/svg_raster.c:18` | `static size_t sr_skip_past(const uint8_t *b, size_t i, size_t n, const char *end)` |
| `sr_sniff` | function | `src/svg_raster.c:25` | `int sr_sniff(const uint8_t *bytes, size_t len)` |
| `sr_ws` | function | `src/svg_raster.c:14` | `static int sr_ws(uint8_t c)` |
| `SV_MAX_ATTRS` | macro | `src/svg_render.c:98` | `#define SV_MAX_ATTRS` |
| `SV_MAX_RULES` | macro | `src/svg_render.c:316` | `#define SV_MAX_RULES` |
| `id` | function | `src/svg_render.c:312` | `* one optional class and one optional id (comma lists split);` |
| `point` | function | `src/svg_render.c:746` | `* current point (SVG 8.3.6). */ int had = (prev == 'C' \|\| prev == 'c' \|\| prev == 'S' \|\| prev == 's');` |
| `r` | type_alias | `src/svg_render.c:325` | `typedef struct sv_sheet { sv_rule r[SV_MAX_RULES];` |
| `stroke` | type_alias | `src/svg_render.c:153` | `typedef struct sv_ctx { int fill, stroke;` |
| `sv_apply_decls` | function | `src/svg_render.c:452` | `static void sv_apply_decls(sv_ctx *ctx, const char *st, size_t sl)` |
| `sv_apply_prop` | function | `src/svg_render.c:266` | `static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,                           const...` |
| `sv_arc_to_cubics` | function | `src/svg_render.c:578` | `static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,                             double x0, do...` |
| `sv_attr` | struct | `src/svg_render.c:93` | `` |
| `sv_attr_get` | function | `src/svg_render.c:101` | `static const char *sv_attr_get(const sv_attr *at, size_t nat, const char *name, size_t *len)` |
| `sv_attr_num` | function | `src/svg_render.c:110` | `static double sv_attr_num(const sv_attr *at, size_t nat, const char *name, double dflt)` |
| `sv_collect_text` | function | `src/svg_render.c:915` | `static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap)` |
| `sv_ctx` | struct | `src/svg_render.c:153` | `` |
| `sv_ctx_from_attrs` | function | `src/svg_render.c:464` | `static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat,                        ...` |
| `sv_ctx_from_inline_root` | function | `src/svg_render.c:489` | `static void sv_ctx_from_inline_root(sv_ctx *ctx, const sv_attr *at, size_t nat, const sv_sheet *sh)` |
| `sv_fit` | function | `src/svg_render.c:933` | `void sv_fit(const sv_image *img, double dw, double dh,             double *scale, double *off_x, ...` |
| `sv_flag` | function | `src/svg_render.c:656` | `static int sv_flag(const char *s, size_t n, size_t *i, double *out)` |
| `sv_has_token` | function | `src/svg_render.c:421` | `static int sv_has_token(const char *l, size_t ln, const char *t, size_t tl)` |
| `sv_ident_ch` | function | `src/svg_render.c:331` | `static int sv_ident_ch(char c)` |
| `sv_is_digit` | function | `src/svg_render.c:27` | `static int sv_is_digit(char c)` |
| `sv_is_dropped_element` | function | `src/svg_render.c:825` | `static int sv_is_dropped_element(const char *name, size_t n)` |
| `sv_is_space` | function | `src/svg_render.c:23` | `static int sv_is_space(char c)` |
| `sv_lower` | function | `src/svg_render.c:29` | `static char sv_lower(char c)` |
| `sv_mat_identity` | function | `src/svg_render.c:163` | `static void sv_mat_identity(double *m)` |
| `sv_mat_mul` | function | `src/svg_render.c:168` | `static void sv_mat_mul(const double *a, const double *b, double *out)` |
| `sv_new_seg` | function | `src/svg_render.c:542` | `static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh)` |
| `sv_new_shape` | function | `src/svg_render.c:503` | `static sv_shape *sv_new_shape(sv_image *im, int kind, const sv_ctx *ctx)` |
| `sv_parse` | function | `src/svg_render.c:957` | `sv_status sv_parse(const char *markup, size_t len, sv_image *out)` |
| `sv_parse_ex` | function | `src/svg_render.c:961` | `sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)` |
| `sv_parse_path` | function | `src/svg_render.c:667` | `static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n)` |
| `sv_parse_points` | function | `src/svg_render.c:522` | `static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n)` |
| `sv_parse_root` | function | `src/svg_render.c:965` | `static sv_status sv_parse_root(const char *markup, size_t len, sv_image *out, int root_fill,     ...` |
| `sv_parse_transform` | function | `src/svg_render.c:181` | `static void sv_parse_transform(const char *s, size_t n, double *m)` |
| `sv_rule` | struct | `src/svg_render.c:318` | `` |
| `sv_rule_matches` | function | `src/svg_render.c:432` | `static int sv_rule_matches(const sv_rule *r, const char *name, size_t nl,                        ...` |
| `sv_rule_selector` | function | `src/svg_render.c:337` | `static int sv_rule_selector(const char *s, size_t n, sv_rule *r)` |
| `sv_scan_attrs` | function | `src/svg_render.c:837` | `static void sv_scan_attrs(const char *s, size_t n, size_t *i,                           sv_attr *...` |
| `sv_seg_cubic` | function | `src/svg_render.c:564` | `static int sv_seg_cubic(sv_image *im, sv_shape *sh,                         double x1, double y1,...` |
| `sv_seg_line` | function | `src/svg_render.c:557` | `static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y)` |
| `sv_seg_move` | function | `src/svg_render.c:550` | `static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y)` |
| `sv_sep` | function | `src/svg_render.c:84` | `static void sv_sep(const char *s, size_t n, size_t *i)` |
| `sv_sheet` | struct | `src/svg_render.c:326` | `` |
| `sv_sheet_collect` | function | `src/svg_render.c:404` | `static void sv_sheet_collect(sv_sheet *sh, const char *m, size_t n)` |
| `sv_sheet_parse` | function | `src/svg_render.c:361` | `static void sv_sheet_parse(sv_sheet *sh, const char *s, size_t n)` |
| `sv_skip_subtree` | function | `src/svg_render.c:883` | `static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen)` |
| `sv_span_eq` | function | `src/svg_render.c:34` | `static int sv_span_eq(const char *s, size_t n, const char *lit)` |
| `sv_style_next` | function | `src/svg_render.c:240` | `static int sv_style_next(const char *s, size_t n, size_t *i,                          const char ...` |
| `_GNU_SOURCE` | macro | `src/tab.c:8` | `#define _GNU_SOURCE` |
| `adopt_worker` | function | `src/tab.c:917` | `static tab_status adopt_worker(const tab_spawned *sp, tab **out)` |
| `clip_pm_ok` | function | `src/tab.c:69` | `static int clip_pm_ok(int32_t v)` |
| `column` | function | `src/tab.c:368` | `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...` |
| `exec_worker_child` | function | `src/tab.c:850` | `static void exec_worker_child(int rfd, int wfd)` |
| `fn` | function | `src/tab.c:1221` | `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);` |
| `ignore_sigpipe` | function | `src/tab.c:117` | `void ignore_sigpipe(void)` |
| `io_failure` | function | `src/tab.c:807` | `tab_status io_failure(tab *t)` |
| `layout` | function | `src/tab.c:357` | `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....` |
| `lifeline_forked` | function | `src/tab.c:817` | `static void lifeline_forked(void)` |
| `lifeline_hold` | function | `src/tab.c:835` | `static void lifeline_hold(void)` |
| `lifeline_open` | function | `src/tab.c:821` | `static void lifeline_open(void)` |
| `parse_worker_fd` | function | `src/tab.c:85` | `static int parse_worker_fd(const char *s, int *out)` |
| `rad_len_ok` | function | `src/tab.c:75` | `static int rad_len_ok(int32_t v, int dflt)` |
| `read_console` | function | `src/tab.c:752` | `int read_console(int fd, fb_buffer *out)` |
| `read_field` | function | `src/tab.c:143` | `int read_field(int fd, char **out, size_t *out_len)` |
| `read_view` | function | `src/tab.c:156` | `int read_view(int fd, pv_view **out)` |
| `read_view_raw` | function | `src/tab.c:164` | `static int read_view_raw(int fd, pv_view **out)` |
| `reap_spawned` | function | `src/tab.c:908` | `static void reap_spawned(const tab_spawned *sp, int kill_it)` |
| `send_request` | function | `src/tab.c:797` | `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)` |
| `spawn_worker` | function | `src/tab.c:877` | `static tab_status spawn_worker(tab_spawned *sp)` |
| `tab_batch_fill` | function | `src/tab.c:1305` | `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,      ...` |
| `tab_fetch_one` | function | `src/tab.c:1230` | `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, siz...` |
| `tab_inflight_request_headers` | function | `src/tab.c:1178` | `const char *tab_inflight_request_headers(void)` |
| `tab_last_subreq_stats` | function | `src/tab.c:1085` | `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)` |
| `tab_net_fn_free` | function | `src/tab.c:1298` | `void tab_net_fn_free(void *p)` |
| `tab_note_css_served` | function | `src/tab.c:1253` | `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,  ...` |
| `tab_op_budget_us` | function | `src/tab.c:1249` | `int64_t tab_op_budget_us(const tab *t)` |
| `tab_open` | function | `src/tab.c:968` | `tab_status tab_open(tab **out)` |
| `tab_page_keep_view` | function | `src/tab.c:1069` | `void tab_page_keep_view(tab_page *prev, tab_page *next)` |
| `tab_parse_worker_args` | function | `src/tab.c:97` | `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)` |
| `tab_prewarm` | function | `src/tab.c:939` | `void tab_prewarm(void)` |
| `tab_prewarmed` | function | `src/tab.c:945` | `int tab_prewarmed(void)` |
| `tab_prewarmed_pid` | function | `src/tab.c:952` | `int tab_prewarmed_pid(void)` |
| `tab_read_full` | function | `src/tab.c:41` | `int tab_read_full(int fd, void *buf, size_t n)` |
| `tab_read_subreq_fields` | function | `src/tab.c:1238` | `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,         ...` |
| `tab_refresh_alive` | function | `src/tab.c:124` | `void tab_refresh_alive(tab *t)` |
| `tab_report_final_url` | function | `src/tab.c:1167` | `void tab_report_final_url(const char *url)` |
| `tab_report_response_headers` | function | `src/tab.c:1153` | `void tab_report_response_headers(const char *lines)` |
| `tab_retire_batch` | function | `src/tab.c:1030` | `void tab_retire_batch(tab *t)` |
| `tab_serve_subreq` | function | `src/tab.c:1269` | `int tab_serve_subreq(tab *t, int net_granted, int css_granted)` |
| `tab_set_async_fetcher` | function | `src/tab.c:1041` | `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))` |
| `tab_set_cookies` | function | `src/tab.c:1133` | `void tab_set_cookies(tab *t, const char *cookies)` |
| `tab_set_css_allowed` | function | `src/tab.c:1080` | `void tab_set_css_allowed(tab *t, int allowed)` |
| `tab_set_css_sink` | function | `src/tab.c:1049` | `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)` |
| `tab_set_extensions` | function | `src/tab.c:1122` | `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len)` |
| `tab_set_fetcher` | function | `src/tab.c:1024` | `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)` |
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
| `FB_MAX_FILE_BYTES` | function | `src/tab_child.c:1062` | `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify  * the stream. ...` |
| `_GNU_SOURCE` | macro | `src/tab_child.c:6` | `#define _GNU_SOURCE` |
| `budget_remaining_ms` | function | `src/tab_child.c:1092` | `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)` |
| `buffer` | function | `src/tab_child.c:548` | `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...` |
| `child_computed_style` | function | `src/tab_child.c:148` | `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,                          ...` |
| `child_cq` | function | `src/tab_child.c:31` | `pv_cq_src *child_cq(child_state *cs)` |
| `child_cq_width` | function | `src/tab_child.c:17` | `static int child_cq_width(void *ctx, dom_node_id node)` |
| `child_fetch` | function | `src/tab_child.c:265` | `int child_fetch(void *vctx, const char *method, const char *url,                        const cha...` |
| `child_fetch_async` | function | `src/tab_child.c:334` | `static int child_fetch_async(void *vctx, const char *method, const char *url,                    ...` |
| `child_load` | function | `src/tab_child.c:479` | `int child_load(child_state *cs, const char *html, size_t len, int run_js,                       i...` |
| `child_media_frames` | function | `src/tab_child.c:286` | `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)` |
| `child_mse` | function | `src/tab_child.c:300` | `int child_mse(void *vctx, const mw_req *q, mw_rep *rep)` |
| `child_net_drain` | function | `src/tab_child.c:350` | `void child_net_drain(child_state *cs, int settle_ms)` |
| `child_read_reply` | function | `src/tab_child.c:237` | `static int child_read_reply(child_state *cs, net_reply *out)` |
| `child_reset_page` | function | `src/tab_child.c:62` | `void child_reset_page(child_state *cs)` |
| `child_sheets` | function | `src/tab_child.c:57` | `shc_cache *child_sheets(child_state *cs)` |
| `child_start_parser_async` | function | `src/tab_child.c:396` | `int child_start_parser_async(child_state *cs, const char *src)` |
| `child_write_subreq` | function | `src/tab_child.c:212` | `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url, ...` |
| `computed_signature` | function | `src/tab_child.c:105` | `static uint64_t computed_signature(dom_index *idx)` |
| `ctype_is_css` | function | `src/tab_child.c:1115` | `int ctype_is_css(const char *ctype)` |
| `ctype_is_javascript` | function | `src/tab_child.c:1106` | `int ctype_is_javascript(const char *ctype)` |
| `fd_read_io` | function | `src/tab_child.c:280` | `static int fd_read_io(void *c, void *buf, size_t n)` |
| `fd_write_io` | function | `src/tab_child.c:281` | `int fd_write_io(void *c, void *buf, size_t n)` |
| `log_external_skip` | function | `src/tab_child.c:1123` | `void log_external_skip(fb_buffer *log, const char *kind, const char *why,                        ...` |
| `net_reply_free` | function | `src/tab_child.c:209` | `static void net_reply_free(net_reply *r)` |
| `prof_lap` | function | `src/tab_child.c:441` | `void prof_lap(const char *what, double *t0)` |
| `prof_now_ms` | function | `src/tab_child.c:431` | `double prof_now_ms(void)` |
| `prof_on` | function | `src/tab_child.c:436` | `int prof_on(void)` |
| `run` | function | `src/tab_child.c:1136` | `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).  * Call after every ...` |
| `run_js` | function | `src/tab_child.c:452` | `* regardless of run_js (a no-JS load simply never records a request). */ /* Installs the page-ind...` |
| `sig_mix` | function | `src/tab_child.c:97` | `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)` |
| `write_field` | function | `src/tab_child.c:587` | `static int write_field(int fd, const char *s)` |
| `write_view` | function | `src/tab_child.c:593` | `int write_view(int wfd, const pv_view *v)` |
| `write_view_raw` | function | `src/tab_child.c:604` | `static int write_view_raw(int wfd, const pv_view *v)` |
| `_GNU_SOURCE` | macro | `src/tab_child_css.c:6` | `#define _GNU_SOURCE` |
| `adopted_last` | function | `src/tab_child_css.c:201` | `static void adopted_last(child_state *cs)` |
| `child_ext_css_compose` | function | `src/tab_child_css.c:223` | `void child_ext_css_compose(child_state *cs)` |
| `child_js_flush` | function | `src/tab_child_css.c:423` | `void child_js_flush(child_state *cs)` |
| `child_links_free` | function | `src/tab_child_css.c:337` | `void child_links_free(child_state *cs)` |
| `child_links_install` | function | `src/tab_child_css.c:372` | `int child_links_install(child_state *cs)` |
| `child_links_sync` | function | `src/tab_child_css.c:378` | `void child_links_sync(child_state *cs)` |
| `child_user_css` | function | `src/tab_child_css.c:400` | `int child_user_css(child_state *cs, const char *data, size_t len)` |
| `css_text_emit` | function | `src/tab_child_css.c:33` | `static int css_text_emit(void *ctx, const char *s, size_t n)` |
| `css_text_put` | function | `src/tab_child_css.c:16` | `static int css_text_put(css_text *t, const char *s, size_t n)` |
| `css_text_wrap` | function | `src/tab_child_css.c:79` | `static int css_text_wrap(css_text *t, const ci_import *cond)` |
| `ext_css_first` | function | `src/tab_child_css.c:191` | `static void ext_css_first(child_state *cs)` |
| `extern_append` | function | `src/tab_child_css.c:158` | `static void extern_append(child_state *cs, const css_text *t, const char *src, int raw)` |
| `extern_css_append` | function | `src/tab_child_css.c:174` | `static void extern_css_append(child_state *cs, const css_text *t, const char *src)` |
| `inline_imports_fetch` | function | `src/tab_child_css.c:295` | `static void inline_imports_fetch(child_state *cs)` |
| `link_accept` | function | `src/tab_child_css.c:345` | `static int link_accept(child_state *cs, uint32_t id, const char *body, size_t len)` |
| `link_reply` | function | `src/tab_child_css.c:360` | `static int link_reply(void *vctx, uint32_t id, int status, const char *ctype,                    ...` |
| `links_compose` | function | `src/tab_child_css.c:231` | `static void links_compose(child_state *cs)` |
| `links_scan` | function | `src/tab_child_css.c:262` | `static int links_scan(child_state *cs)` |
| `sheet_expand` | function | `src/tab_child_css.c:108` | `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,        ...` |
| `sheet_text` | function | `src/tab_child_css.c:179` | `static int sheet_text(child_state *cs, const char *url, const char *body, size_t blen, css_text *...` |
| `window` | function | `src/tab_child_css.c:317` | `* the net window (cs->net_active). */ void child_fetch_stylesheets(child_state *cs)` |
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
| `jx_port_deliver` | function | `src/tab_child_ev.c:636` | `&& jx_port_deliver(cs.xport, (uint16_t)wid, wdata, wlen) == 0                     && wlen > 2 && ...` |
| `navigation` | function | `src/tab_child_ev.c:225` | `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written  * befo...` |
| `tab_worker_run` | function | `src/tab_child_ev.c:534` | `void tab_worker_run(int rfd, int wfd)` |
| `tab_write_full` | function | `src/tab_child_ev.c:199` | `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 \|\| tab_write_full(wfd, text, xl) == 0) && write_view(wfd...` |
| `tzset` | function | `src/tab_child_ev.c:552` | `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);` |
| `write_opens` | function | `src/tab_child_ev.c:59` | `int write_opens(int wfd, child_state *cs)` |
| `write_storage` | function | `src/tab_child_ev.c:45` | `int write_storage(int wfd, child_state *cs)` |
| `write_ws` | function | `src/tab_child_ev.c:18` | `int write_ws(int wfd, child_state *cs)` |
| `WHERE` | function | `src/tab_child_js.c:608` | `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...` |
| `_GNU_SOURCE` | macro | `src/tab_child_js.c:6` | `#define _GNU_SOURCE` |
| `buffer` | function | `src/tab_child_js.c:486` | `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...` |
| `child_ext_decode` | function | `src/tab_child_js.c:216` | `wx_item *child_ext_decode(child_state *cs, size_t *n)` |
| `child_ext_run` | function | `src/tab_child_js.c:246` | `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at)` |
| `child_handle_load` | function | `src/tab_child_js.c:283` | `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,                   ...` |
| `child_prescript_view` | function | `src/tab_child_js.c:162` | `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,              ...` |
| `child_send_preview` | function | `src/tab_child_js.c:194` | `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)` |
| `content` | function | `src/tab_child_js.c:688` | `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...` |
| `does` | function | `src/tab_child_js.c:387` | `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js, net);` |
| `libraries` | function | `src/tab_child_js.c:417` | `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...` |
| `once` | function | `src/tab_child_js.c:752` | `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);` |
| `page` | function | `src/tab_child_js.c:696` | `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...` |
| `swap` | function | `src/tab_child_js.c:761` | `* display:none hiding an element via class swap (CSS, not      * DOM removal). */     if (ok && v...` |
| `tab_mod_fetch` | function | `src/tab_child_js.c:59` | `static char *tab_mod_fetch(void *host, const char *url, size_t *len)` |
| `tab_mod_resolve` | function | `src/tab_child_js.c:29` | `static int tab_mod_resolve(void *host, const char *base, const char *spec,                       ...` |
| `tab_url_resolve` | function | `src/tab_child_js.c:15` | `int tab_url_resolve(void *ctx, const char *base, const char *ref,                     char *out, ...` |
| `tab_write_full` | function | `src/tab_child_js.c:782` | `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 \|\| tab_write_full(wfd, text, xl) == 0) && write_view(wfd...` |
| `write_history` | function | `src/tab_child_js.c:81` | `int write_history(int wfd, child_state *cs)` |
| `write_scroll` | function | `src/tab_child_js.c:113` | `int write_scroll(int wfd, child_state *cs)` |
| `FREEDOM_TAB_INTERNAL_H` | macro | `src/tab_internal.h:7` | `#define FREEDOM_TAB_INTERNAL_H` |
| `PV_MAX_CONTAINERS_WIRE` | macro | `src/tab_internal.h:110` | `#define PV_MAX_CONTAINERS_WIRE` |
| `TAB_ASYNC_THREADS` | macro | `src/tab_internal.h:161` | `#define TAB_ASYNC_THREADS` |
| `TAB_CANCEL_POLL_MS` | macro | `src/tab_internal.h:380` | `#define TAB_CANCEL_POLL_MS` |
| `TAB_CQ_REDERIVE_MAX` | macro | `src/tab_internal.h:273` | `#define TAB_CQ_REDERIVE_MAX` |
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
| `TAB_MAX_USER_CSS` | macro | `src/tab_internal.h:183` | `#define TAB_MAX_USER_CSS` |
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
| `budget_remaining_ms` | function | `src/tab_internal.h:415` | `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);` |
| `child_attach_canvases` | function | `src/tab_internal.h:457` | `void child_attach_canvases(js_context *js, pv_view *v);` |
| `child_computed` | function | `src/tab_internal.h:396` | `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);` |
| `child_computed_style` | function | `src/tab_internal.h:394` | `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited);` |
| `child_cq` | function | `src/tab_internal.h:390` | `pv_cq_src *child_cq(child_state *cs);` |
| `child_cq_geometry_changed` | function | `src/tab_internal.h:391` | `void child_cq_geometry_changed(child_state *cs);` |
| `child_ext_decode` | function | `src/tab_internal.h:438` | `wx_item *child_ext_decode(child_state *cs, size_t *n);` |
| `child_ext_run` | function | `src/tab_internal.h:441` | `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);` |
| `child_fetch` | function | `src/tab_internal.h:397` | `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...` |
| `child_fetch_stylesheets` | function | `src/tab_internal.h:421` | `void child_fetch_stylesheets(child_state *cs);` |
| `child_gl_exec` | function | `src/tab_internal.h:404` | `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);` |
| `child_handle_load` | function | `src/tab_internal.h:449` | `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...` |
| `child_js_flush` | function | `src/tab_internal.h:431` | `void child_js_flush(child_state *cs);` |
| `child_links_free` | function | `src/tab_internal.h:424` | `void child_links_free(child_state *cs);` |
| `child_links_install` | function | `src/tab_internal.h:422` | `int child_links_install(child_state *cs);` |
| `child_links_sync` | function | `src/tab_internal.h:423` | `void child_links_sync(child_state *cs);` |
| `child_load` | function | `src/tab_internal.h:411` | `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);` |
| `child_media_frames` | function | `src/tab_internal.h:402` | `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);` |
| `child_mse` | function | `src/tab_internal.h:403` | `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);` |
| `child_net_drain` | function | `src/tab_internal.h:405` | `void child_net_drain(child_state *cs, int settle_ms);` |
| `child_next_timer_ms` | function | `src/tab_internal.h:456` | `int32_t child_next_timer_ms(child_state *cs);` |
| `child_prepare_js` | function | `src/tab_internal.h:410` | `void child_prepare_js(child_state *cs);` |
| `child_reset_page` | function | `src/tab_internal.h:393` | `void child_reset_page(child_state *cs);` |
| `child_scroll_margins` | function | `src/tab_internal.h:447` | `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);` |
| `child_sheets` | function | `src/tab_internal.h:392` | `shc_cache *child_sheets(child_state *cs);` |
| `child_start_parser_async` | function | `src/tab_internal.h:406` | `int child_start_parser_async(child_state *cs, const char *src);` |
| `child_state` | struct | `src/tab_internal.h:193` | `` |
| `child_user_css` | function | `src/tab_internal.h:434` | `int child_user_css(child_state *cs, const char *data, size_t len);` |
| `css_text` | struct | `src/tab_internal.h:187` | `` |
| `ctype_is_css` | function | `src/tab_internal.h:417` | `int ctype_is_css(const char *ctype);` |
| `ctype_is_javascript` | function | `src/tab_internal.h:416` | `int ctype_is_javascript(const char *ctype);` |
| `data_script` | function | `src/tab_internal.h:445` | `char *data_script(const char *url, size_t *len);` |
| `fd` | type_alias | `src/tab_internal.h:68` | `typedef struct tab_iobuf { int fd;` |
| `fd_write_io` | function | `src/tab_internal.h:401` | `int fd_write_io(void *c, void *buf, size_t n);` |
| `fetched` | function | `src/tab_internal.h:427` | `* load whose author sheets are not fetched (with them, every links compose includes it). */ void...` |
| `fn` | type_alias | `src/tab_internal.h:377` | `typedef struct tab_net_fn { tab_fetch_fn fn;` |
| `ignore_sigpipe` | function | `src/tab_internal.h:459` | `void ignore_sigpipe(void);` |
| `inject_video_into_view` | function | `src/tab_internal.h:444` | `void inject_video_into_view(child_state *cs, pv_view **vp);` |
| `load` | function | `src/tab_internal.h:301` | `* subresource requests this load (set per page: host in allow.conf AND js.conf);` |
| `log_external_skip` | function | `src/tab_internal.h:442` | `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);` |
| `net_reply` | struct | `src/tab_internal.h:282` | `` |
| `prof_lap` | function | `src/tab_internal.h:409` | `void prof_lap(const char *what, double *t0);` |
| `prof_now_ms` | function | `src/tab_internal.h:407` | `double prof_now_ms(void);` |
| `prof_on` | function | `src/tab_internal.h:408` | `int prof_on(void);` |
| `read_console` | function | `src/tab_internal.h:463` | `int read_console(int fd, fb_buffer *out);` |
| `read_field` | function | `src/tab_internal.h:461` | `int read_field(int fd, char **out, size_t *out_len);` |
| `read_view` | function | `src/tab_internal.h:462` | `int read_view(int fd, pv_view **out);` |
| `status` | type_alias | `src/tab_internal.h:282` | `typedef struct net_reply { int32_t status;` |
| `tab` | struct | `src/tab_internal.h:294` | `` |
| `tab_batch_fill` | function | `src/tab_internal.h:482` | `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);` |
| `tab_fetch_one` | function | `src/tab_internal.h:474` | `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...` |
| `tab_fetch_with` | function | `src/tab_internal.h:471` | `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...` |
| `tab_iobuf` | struct | `src/tab_internal.h:68` | `` |
| `tab_net_fn` | struct | `src/tab_internal.h:377` | `` |
| `tab_net_fn_free` | function | `src/tab_internal.h:481` | `void tab_net_fn_free(void *p);` |
| `tab_op_budget_us` | function | `src/tab_internal.h:479` | `int64_t tab_op_budget_us(const tab *t);` |
| `tab_read_full` | function | `src/tab_internal.h:388` | `int tab_read_full(int fd, void *buf, size_t n);` |
| `tab_read_subreq_fields` | function | `src/tab_internal.h:477` | `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);` |
| `tab_refresh_alive` | function | `src/tab_internal.h:460` | `void tab_refresh_alive(tab *t);` |
| `tab_retire_batch` | function | `src/tab_internal.h:467` | `void tab_retire_batch(tab *t);` |
| `tab_serve_subreq` | function | `src/tab_internal.h:480` | `int tab_serve_subreq(tab *t, int net_granted, int css_granted);` |
| `tab_spawned` | struct | `src/tab_internal.h:368` | `` |
| `tab_subreq_permitted` | function | `src/tab_internal.h:468` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);` |
| `tab_url_resolve` | function | `src/tab_internal.h:420` | `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);` |
| `tab_wflush` | function | `src/tab_internal.h:386` | `int tab_wflush(void);` |
| `tab_worker_run` | function | `src/tab_internal.h:458` | `void tab_worker_run(int rfd, int wfd);` |
| `tab_write_full` | function | `src/tab_internal.h:387` | `int tab_write_full(int fd, const void *buf, size_t n);` |
| `tab_write_reply` | function | `src/tab_internal.h:469` | `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...` |
| `tl_rbuf` | variable | `src/tab_internal.h:384` | `extern _Thread_local tab_iobuf tl_rbuf;` |
| `tl_wbuf` | variable | `src/tab_internal.h:385` | `extern _Thread_local tab_iobuf tl_wbuf;` |
| `unchanged` | function | `src/tab_internal.h:244` | `* is unchanged (spec/sheet_cache.md);` |
| `write_console` | function | `src/tab_internal.h:414` | `int write_console(int wfd, const fb_buffer *log);` |
| `write_history` | function | `src/tab_internal.h:446` | `int write_history(int wfd, child_state *cs);` |
| `write_op` | function | `src/tab_internal.h:464` | `int write_op(tab *t, uint8_t op);` |
| `write_opens` | function | `src/tab_internal.h:455` | `int write_opens(int wfd, child_state *cs);` |
| `write_scroll` | function | `src/tab_internal.h:448` | `int write_scroll(int wfd, child_state *cs);` |
| `write_storage` | function | `src/tab_internal.h:454` | `int write_storage(int wfd, child_state *cs);` |
| `write_view` | function | `src/tab_internal.h:413` | `int write_view(int wfd, const pv_view *v);` |
| `write_ws` | function | `src/tab_internal.h:453` | `int write_ws(int wfd, child_state *cs);` |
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

Next: [SYMBOLS_p19.md](SYMBOLS_p19.md)
