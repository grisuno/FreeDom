# Subsystem: src (page 18 of 22)
Previous: [KB_src_p17.md](KB_src_p17.md)

## src/svg_render.c
- Doc: svg_render — inline <svg> markup -> a bounded list of geometric shapes.
- Layer: presentation
- Language: c
- Symbols:
  - `sv_attr` (struct, line 96)
  - `sv_span` (struct, line 176)
  - `sv_ctx` (struct, line 202)
  - `sv_rule` (struct, line 426)
  - `sv_sheet` (struct, line 434)
  - `sv_id` (struct, line 615)
  - `sv_parser` (struct, line 619)
  - `sv_tag` (struct, line 1175)
  - `stroke` (type_alias, line 202) `typedef struct sv_ctx { int fill, stroke;`
  - `r` (type_alias, line 433) `typedef struct sv_sheet { sv_rule r[SV_MAX_RULES];`
  - `sv_is_space` (function, line 26) `static int sv_is_space(char c)`
  - `sv_is_digit` (function, line 30) `static int sv_is_digit(char c)`
  - `sv_lower` (function, line 32) `static char sv_lower(char c)`
  - `sv_span_eq` (function, line 37) `static int sv_span_eq(const char *s, size_t n, const char *lit)`
  - `sv_sep` (function, line 87) `static void sv_sep(const char *s, size_t n, size_t *i)`
  - `sv_attr_get` (function, line 104) `static const char *sv_attr_get(const sv_attr *at, size_t nat, const char *name, size_t *len)`
  - `sv_attr_num` (function, line 113) `static double sv_attr_num(const sv_attr *at, size_t nat, const char *name, double dflt)`
  - `sv_root_len` (function, line 136) `static double sv_root_len(const sv_attr *at, size_t nat, const char *name)`
  - `sv_paint` (function, line 155) `static int sv_paint(const char *v, size_t vlen, int dflt)`
  - `sv_url_ref` (function, line 179) `static sv_span sv_url_ref(const char *v, size_t n)`
  - `sv_mat_identity` (function, line 220) `static void sv_mat_identity(double *m)`
  - `sv_mat_mul` (function, line 225) `static void sv_mat_mul(const double *a, const double *b, double *out)`
  - `sv_parse_transform` (function, line 238) `static void sv_parse_transform(const char *s, size_t n, double *m)`
  - `sv_style_next` (function, line 297) `static int sv_style_next(const char *s, size_t n, size_t *i,
                         const char ...`
  - `sv_parse_dashes` (function, line 324) `static void sv_parse_dashes(const char *v, size_t vl, sv_ctx *ctx)`
  - `sv_path_fn` (function, line 342) `static sv_span sv_path_fn(const char *v, size_t n, int *even_odd)`
  - `sv_apply_prop` (function, line 360) `static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,
                          const...`
  - `sv_ident_ch` (function, line 439) `static int sv_ident_ch(char c)`
  - `sv_rule_selector` (function, line 445) `static int sv_rule_selector(const char *s, size_t n, sv_rule *r)`
  - `sv_sheet_parse` (function, line 469) `static void sv_sheet_parse(sv_sheet *sh, const char *s, size_t n)`
  - `sv_sheet_collect` (function, line 512) `static void sv_sheet_collect(sv_sheet *sh, const char *m, size_t n)`
  - `sv_has_token` (function, line 529) `static int sv_has_token(const char *l, size_t ln, const char *t, size_t tl)`
  - `sv_rule_matches` (function, line 540) `static int sv_rule_matches(const sv_rule *r, const char *name, size_t nl,
                       ...`
  - `sv_apply_decls` (function, line 560) `static void sv_apply_decls(sv_ctx *ctx, const char *st, size_t sl)`
  - `sv_ctx_from_attrs` (function, line 572) `static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat,
                       ...`
  - `sv_ctx_from_inline_root` (function, line 601) `static void sv_ctx_from_inline_root(sv_ctx *ctx, const sv_attr *at, size_t nat, const sv_sheet *sh)`
  - `sv_new_shape` (function, line 634) `static sv_shape *sv_new_shape(sv_parser *P, int kind, const sv_ctx *ctx)`
  - `sv_parse_points` (function, line 668) `static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n)`
  - `sv_new_seg` (function, line 688) `static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh)`
  - `sv_seg_move` (function, line 696) `static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y)`
  - `sv_seg_line` (function, line 703) `static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y)`
  - `sv_seg_cubic` (function, line 710) `static int sv_seg_cubic(sv_image *im, sv_shape *sh,
                        double x1, double y1,...`
  - `sv_arc_to_cubics` (function, line 724) `static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,
                            double x0, do...`
  - `sv_flag` (function, line 802) `static int sv_flag(const char *s, size_t n, size_t *i, double *out)`
  - `sv_parse_path` (function, line 813) `static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n)`
  - `sv_scan_attrs` (function, line 981) `static void sv_scan_attrs(const char *s, size_t n, size_t *i,
                          sv_attr *...`
  - `sv_skip_subtree` (function, line 1027) `static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen)`
  - `sv_collect_text` (function, line 1059) `static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap)`
  - `sv_fit` (function, line 1077) `void sv_fit(const sv_image *img, double dw, double dh,
            double *scale_x, double *scale...`
  - `sv_aspect` (function, line 1102) `static void sv_aspect(const sv_attr *at, size_t nat, sv_image *out)`
  - `sv_parse` (function, line 1131) `sv_status sv_parse(const char *markup, size_t len, sv_image *out)`
  - `sv_parse_ex` (function, line 1135) `sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)`
  - `sv_parse_box` (function, line 1139) `sv_status sv_parse_box(const char *markup, size_t len, sv_image *out, int root_fill,
            ...`
  - `sv_viewbox` (function, line 1144) `static int sv_viewbox(const sv_attr *at, size_t nat, double v[4])`
  - `sv_index_ids` (function, line 1157) `static void sv_index_ids(sv_parser *P)`
  - `sv_read_tag` (function, line 1182) `static void sv_read_tag(const sv_parser *P, size_t at, sv_tag *t)`
  - `sv_find` (function, line 1193) `static int sv_find(sv_parser *P, sv_span ref, size_t *at, sv_tag *t)`
  - `sv_href` (function, line 1205) `static sv_span sv_href(const sv_tag *t)`
  - `sv_attr_len` (function, line 1213) `static double sv_attr_len(const sv_attr *at, size_t nat, const char *name, double dflt, double ref)`
  - `sv_vw` (function, line 1221) `static double sv_vw(const sv_image *im)`
  - `sv_vh` (function, line 1222) `static double sv_vh(const sv_image *im)`
  - `sv_stop_prop` (function, line 1224) `static void sv_stop_prop(sv_stop *st, const char *n, size_t nl, const char *v, size_t vl)`
  - `sv_stop_decls` (function, line 1237) `static void sv_stop_decls(sv_stop *st, const char *d, size_t dl)`
  - `sv_grad_stops` (function, line 1244) `static void sv_grad_stops(const sv_parser *P, const sv_tag *t, sv_grad *g)`
  - `sv_grad_read` (function, line 1273) `static void sv_grad_read(sv_parser *P, const sv_tag *t, sv_grad *g, int depth)`
  - `sv_grad_of` (function, line 1298) `static int sv_grad_of(sv_parser *P, sv_span ref)`
  - `sv_overlay_of` (function, line 1331) `static int sv_overlay_of(sv_parser *P, sv_span ref)`
  - `sv_take_clip` (function, line 1367) `static void sv_take_clip(sv_parser *P, sv_ctx *ctx, int use_depth)`
  - `sv_use` (function, line 1412) `static void sv_use(sv_parser *P, const sv_tag *u, const sv_ctx *ctx, int use_depth)`
  - `sv_walk` (function, line 1424) `sv_walk(P, at, SV_WALK_ONE, (sv_span)`
  - `sv_walk` (function, line 1440) `static void sv_walk(sv_parser *P, size_t i, int mode, sv_span stop, const sv_ctx *base,
         ...`
  - `sv_parse_root` (function, line 1643) `static sv_status sv_parse_root(const char *markup, size_t len, sv_image *out, int root_fill,
    ...`
  - `sv_walk` (function, line 1683) `sv_walk(&P, 0, SV_WALK_ALL, (sv_span)`
  - `id` (function, line 420) `* one optional class and one optional id (comma lists split);`
  - `point` (function, line 892) `* current point (SVG 8.3.6). */ int had = (prev == 'C' || prev == 'c' || prev == 'S' || prev == 's');`
  - `stack` (function, line 1447) `* be able to drive the C stack (spec 2, SV_MAX_DEPTH);`
  - `SV_MAX_ATTRS` (macro, line 101) `#define SV_MAX_ATTRS`
  - `SV_MAX_RULES` (macro, line 424) `#define SV_MAX_RULES`
- Depends on: `include/css_color.h`, `include/css_length.h`, `include/svg_render.h`

## src/tab.c
- Doc: parse_worker_fd: (include/tab.h, spec/tab.md).
- Layer: utility
- Language: c
- Symbols:
  - `parse_worker_fd` (function, line 17) `static int parse_worker_fd(const char *s, int *out)`
  - `tab_parse_worker_args` (function, line 29) `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)`
  - `tab_worker_dispatch` (function, line 39) `void tab_worker_dispatch(int argc, char **argv)`
  - `ignore_sigpipe` (function, line 49) `void ignore_sigpipe(void)`
  - `tab_refresh_alive` (function, line 56) `void tab_refresh_alive(tab *t)`
  - `read_console` (function, line 76) `int read_console(int fd, fb_buffer *out)`
  - `write_op` (function, line 114) `int write_op(tab *t, uint8_t op)`
  - `send_request` (function, line 121) `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)`
  - `io_failure` (function, line 131) `tab_status io_failure(tab *t)`
  - `lifeline_forked` (function, line 141) `static void lifeline_forked(void)`
  - `lifeline_open` (function, line 145) `static void lifeline_open(void)`
  - `lifeline_hold` (function, line 159) `static void lifeline_hold(void)`
  - `exec_worker_child` (function, line 174) `static void exec_worker_child(int rfd, int wfd)`
  - `spawn_worker` (function, line 201) `static tab_status spawn_worker(tab_spawned *sp)`
  - `reap_spawned` (function, line 233) `static void reap_spawned(const tab_spawned *sp, int kill_it)`
  - `adopt_worker` (function, line 242) `static tab_status adopt_worker(const tab_spawned *sp, tab **out)`
  - `tab_prewarm` (function, line 264) `void tab_prewarm(void)`
  - `tab_prewarmed` (function, line 270) `int tab_prewarmed(void)`
  - `tab_prewarmed_pid` (function, line 277) `int tab_prewarmed_pid(void)`
  - `tab_shutdown_spare` (function, line 284) `void tab_shutdown_spare(void)`
  - `tab_open` (function, line 293) `tab_status tab_open(tab **out)`
  - `tab_set_live_frames` (function, line 316) `void tab_set_live_frames(tab *t, int on)`
  - `tab_set_webgl` (function, line 318) `int tab_set_webgl(tab *t, int on, const char *exe)`
  - `tab_set_text` (function, line 337) `void tab_set_text(tab *t, tab_text_fn fn)`
  - `tab_set_layout` (function, line 341) `void tab_set_layout(tab *t, tab_layout_fn fn, void *ctx)`
  - `tab_set_media_decoder` (function, line 347) `void tab_set_media_decoder(tab *t, tab_media_fn fn, tab_pcm_fn pcm)`
  - `tab_set_mse` (function, line 353) `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *))`
  - `tab_set_fetcher` (function, line 361) `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)`
  - `tab_retire_batch` (function, line 367) `void tab_retire_batch(tab *t)`
  - `tab_set_async_fetcher` (function, line 378) `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))`
  - `tab_set_css_sink` (function, line 386) `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)`
  - `tab_set_op_net_budget_ms` (function, line 392) `void tab_set_op_net_budget_ms(tab *t, int ms)`
  - `tab_set_net_allowed` (function, line 396) `void tab_set_net_allowed(tab *t, int allowed)`
  - `tab_set_inline_handlers` (function, line 401) `void tab_set_inline_handlers(tab *t, int on)`
  - `tab_set_csp` (function, line 405) `int tab_set_csp(tab *t, const char *list)`
  - `tab_set_lazy_ticks` (function, line 414) `void tab_set_lazy_ticks(tab *t, int on)`
  - `tab_page_keep_view` (function, line 419) `void tab_page_keep_view(tab_page *prev, tab_page *next)`
  - `tab_set_css_allowed` (function, line 430) `void tab_set_css_allowed(tab *t, int allowed)`
  - `tab_last_subreq_stats` (function, line 435) `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)`
  - `tab_last_phases` (function, line 440) `void tab_last_phases(const tab *t, uint64_t us[TAB_PH_N])`
  - `tab_set_identity` (function, line 444) `void tab_set_identity(tab *t, const char *serialized)`
  - `tab_set_has_opener` (function, line 452) `void tab_set_has_opener(tab *t, int on)`
  - `tab_set_frame_id` (function, line 456) `void tab_set_frame_id(tab *t, int id)`
  - `tab_set_frame_names` (function, line 461) `void tab_set_frame_names(tab *t, const char *names)`
  - `tab_set_viewport_w` (function, line 467) `void tab_set_viewport_w(tab *t, int px)`
  - `tab_set_viewport` (function, line 472) `void tab_set_viewport(tab *t, int w, int h)`
  - `tab_set_extensions` (function, line 476) `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len)`
  - `tab_set_cookie_jar` (function, line 487) `void tab_set_cookie_jar(tab *t, tab_cookie_fn fn, const char *top)`
  - `tab_subreq_permitted` (function, line 494) `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)`
  - `tab_report_response_headers` (function, line 508) `void tab_report_response_headers(const char *lines)`
  - `tab_watch_response_headers` (function, line 520) `void tab_watch_response_headers(void)`
  - `tab_take_response_headers` (function, line 526) `char *tab_take_response_headers(void)`
  - `tab_report_final_url` (function, line 535) `void tab_report_final_url(const char *url)`
  - `tab_take_final_url` (function, line 540) `char *tab_take_final_url(void)`
  - `tab_inflight_request_headers` (function, line 546) `const char *tab_inflight_request_headers(void)`
  - `tab_write_reply` (function, line 552) `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,
                 ...`
  - `tab_fetch_one` (function, line 598) `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, siz...`
  - `tab_read_subreq_fields` (function, line 606) `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,
        ...`
  - `tab_op_budget_us` (function, line 617) `int64_t tab_op_budget_us(const tab *t)`
  - `tab_note_css_served` (function, line 621) `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,
 ...`
  - `tab_serve_subreq` (function, line 637) `int tab_serve_subreq(tab *t, int net_granted, int css_granted)`
  - `tab_net_fn_free` (function, line 668) `void tab_net_fn_free(void *p)`
  - `tab_batch_fill` (function, line 675) `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,
     ...`
  - `tab_write_full` (function, line 560) `&& tab_write_full(t->req_fd, &rlen, sizeof rlen) == 0 && (rlen == 0 || tab_write_full(t->req_fd, rbody, rlen) == 0)...`
  - `fn` (function, line 589) `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);`
  - `_GNU_SOURCE` (macro, line 8) `#define _GNU_SOURCE`
- Depends on: `include/file_grant.h`, `include/gpu_proc.h`, `src/tab_internal.h`

## src/tab_child.c
- Doc: child_cq_width: pv_cq_src.width: the element's laid-out border-box width from the last geometry...
- Layer: utility
- Language: c
- Symbols:
  - `child_cq_width` (function, line 17) `static int child_cq_width(void *ctx, dom_node_id node)`
  - `child_cq` (function, line 31) `pv_cq_src *child_cq(child_state *cs)`
  - `child_now_us` (function, line 57) `uint64_t child_now_us(void)`
  - `child_sheets` (function, line 61) `shc_cache *child_sheets(child_state *cs)`
  - `child_state_now` (function, line 70) `static cch_state *child_state_now(child_state *cs)`
  - `child_state_serial` (function, line 74) `static unsigned child_state_serial(child_state *cs)`
  - `child_state_drawn` (function, line 79) `void child_state_drawn(child_state *cs, double ms)`
  - `child_state_stale` (function, line 85) `int child_state_stale(child_state *cs)`
  - `child_pointer_state` (function, line 93) `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last)`
  - `child_reset_page` (function, line 110) `void child_reset_page(child_state *cs)`
  - `sig_mix` (function, line 157) `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)`
  - `computed_signature` (function, line 165) `static uint64_t computed_signature(dom_index *idx)`
  - `child_computed_style` (function, line 208) `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,
                         ...`
  - `net_reply_free` (function, line 312) `static void net_reply_free(net_reply *r)`
  - `child_write_subreq` (function, line 315) `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url,
...`
  - `child_cookie_forget` (function, line 342) `void child_cookie_forget(child_state *cs)`
  - `child_cookie` (function, line 346) `const char *child_cookie(void *vctx, const char *set)`
  - `child_read_reply` (function, line 364) `static int child_read_reply(child_state *cs, net_reply *out)`
  - `child_fetch` (function, line 393) `int child_fetch(void *vctx, const char *method, const char *url,
                       const cha...`
  - `fd_read_io` (function, line 408) `static int fd_read_io(void *c, void *buf, size_t n)`
  - `fd_write_io` (function, line 409) `int fd_write_io(void *c, void *buf, size_t n)`
  - `child_text` (function, line 412) `int child_text(void *vctx, const cvt_req *q, const char *family, const char *text, cvt_metrics *m...`
  - `send_media` (function, line 433) `static int send_media(child_state *cs, uint8_t tag, const uint8_t *bytes, size_t len)`
  - `child_media_frames` (function, line 441) `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)`
  - `child_media_pcm` (function, line 448) `int child_media_pcm(void *vctx, const uint8_t *bytes, size_t len, mpc_set *out)`
  - `child_mse` (function, line 455) `int child_mse(void *vctx, const mw_req *q, mw_rep *rep)`
  - `child_fetch_async` (function, line 489) `static int child_fetch_async(void *vctx, const char *method, const char *url,
                   ...`
  - `child_net_drain` (function, line 505) `void child_net_drain(child_state *cs, int settle_ms)`
  - `put_literal` (function, line 549) `static char *put_literal(char *w, const char *s)`
  - `child_start_parser_async` (function, line 564) `int child_start_parser_async(child_state *cs, const char *src, const char *integrity)`
  - `child_sri_ok` (function, line 588) `int child_sri_ok(child_state *cs, const char *integrity, const char *body, size_t len, const char...`
  - `prof_now_ms` (function, line 597) `double prof_now_ms(void)`
  - `prof_on` (function, line 602) `int prof_on(void)`
  - `prof_lap` (function, line 607) `void prof_lap(const char *what, double *t0)`
  - `run_js` (function, line 618) `* regardless of run_js (a no-JS load simply never records a request). */
/* Installs the page-ind...`
  - `child_load` (function, line 645) `int child_load(child_state *cs, const char *html, size_t len, int run_js,
                      i...`
  - `FB_MAX_FILE_BYTES` (function, line 760) `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify
 * the stream. ...`
  - `budget_remaining_ms` (function, line 790) `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)`
  - `ctype_is_javascript` (function, line 804) `int ctype_is_javascript(const char *ctype)`
  - `ctype_is_css` (function, line 813) `int ctype_is_css(const char *ctype)`
  - `log_external_skip` (function, line 821) `void log_external_skip(fb_buffer *log, const char *kind, const char *why,
                       ...`
  - `run` (function, line 834) `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).
 * Call after every ...`
  - `buffer` (function, line 719) `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/gl_wire.h`, `include/js_webauthn.h`, `include/sri.h`, `src/tab_internal.h`

## src/tab_child_base.c
- Layer: utility
- Language: c
- Symbols:
  - `child_base` (function, line 13) `const char *child_base(child_state *cs)`
  - `child_base_forget` (function, line 33) `void child_base_forget(child_state *cs)`
  - `child_abs` (function, line 39) `const char *child_abs(child_state *cs, const char *url, char *out, size_t cap)`
  - `child_write_view` (function, line 44) `int child_write_view(int wfd, child_state *cs, pv_view *v)`
  - `_GNU_SOURCE` (macro, line 9) `#define _GNU_SOURCE`
- Depends on: `src/tab_internal.h`

## src/tab_child_box.c
- Doc: edges_of: static int px_of(int v, int pm, int base) { if (v == CSS_LEN_UNSET || v ==...
- Layer: utility
- Language: c
- Symbols:
  - `cb_edges` (struct, line 16)
  - `bt` (type_alias, line 15) `typedef struct cb_edges { int ml, mr, pl, pr, pt, bl, br, bt;`
  - `px_of` (function, line 18) `static int px_of(int v, int pm, int base)`
  - `tag_is` (function, line 23) `static int tag_is(child_state *cs, dom_node_id h, const char *const *names, size_t n)`
  - `edges_of` (function, line 32) `static cb_edges edges_of(child_state *cs, dom_node_id h, const css_style *st, int base)`
  - `style_of` (function, line 53) `static int style_of(child_state *cs, dom_node_id h, css_style *st, char disp[32])`
  - `block_level` (function, line 60) `static int block_level(const char *d)`
  - `content_of` (function, line 65) `static void content_of(child_state *cs, dom_node_id h, const css_style *st, const jg_rect *r, int...`
  - `below_siblings` (function, line 74) `static int below_siblings(child_state *cs, dom_node_id parent, dom_node_id h, int top)`
  - `hold_item_margins` (function, line 86) `static void hold_item_margins(child_state *cs, dom_node_id h, css_style *st, jg_rect *out)`
  - `resolve` (function, line 102) `static int resolve(child_state *cs, dom_node_id h, jg_rect *out, int depth)`
  - `child_rect` (function, line 156) `int child_rect(void *ctx, dom_node_id h, jg_rect *out, int client[2])`
  - `_GNU_SOURCE` (macro, line 9) `#define _GNU_SOURCE`
  - `CB_DEPTH` (macro, line 13) `#define CB_DEPTH`
  - `CB_SIBLINGS` (macro, line 14) `#define CB_SIBLINGS`
- Depends on: `src/tab_internal.h`

## src/tab_child_csp.c
- Doc: refused: tab_child_csp -- the page's Content-Security-Policy in the worker (spec/csp.md): the...
- Layer: utility
- Language: c
- Symbols:
  - `refused` (function, line 14) `static void refused(child_state *cs, const char *what, cspm_kind k, const char *url)`
  - `child_csp_metas` (function, line 21) `int child_csp_metas(child_state *cs)`
  - `child_csp_install` (function, line 38) `int child_csp_install(child_state *cs)`
  - `child_csp_script_ok` (function, line 40) `int child_csp_script_ok(child_state *cs, const hp_script *s)`
  - `child_csp_request_ok` (function, line 55) `int child_csp_request_ok(child_state *cs, const char *url, const char *req_headers)`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
  - `SHUT` (macro, line 11) `#define SHUT`
- Depends on: `include/js_csp.h`, `src/tab_internal.h`

## src/tab_child_css.c
- Doc: child_get_sheet: GETs one stylesheet through the trusted parent (TAG_SUBREQ: the full network...
- Layer: utility
- Language: c
- Symbols:
  - `css_text_put` (function, line 16) `static int css_text_put(css_text *t, const char *s, size_t n)`
  - `css_text_emit` (function, line 33) `static int css_text_emit(void *ctx, const char *s, size_t n)`
  - `child_get_sheet` (function, line 40) `static char *child_get_sheet(child_state *cs, const char *kind, const char *url, const char *inte...`
  - `css_text_wrap` (function, line 83) `static int css_text_wrap(css_text *t, const ci_import *cond)`
  - `sheet_expand` (function, line 112) `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,
       ...`
  - `extern_append` (function, line 162) `static void extern_append(child_state *cs, const css_text *t, const char *src, int raw)`
  - `extern_css_append` (function, line 178) `static void extern_css_append(child_state *cs, const css_text *t, const char *src)`
  - `sheet_text` (function, line 183) `static int sheet_text(child_state *cs, const char *url, const char *body, size_t blen, css_text *...`
  - `ext_css_first` (function, line 195) `static void ext_css_first(child_state *cs)`
  - `adopted_last` (function, line 205) `static void adopted_last(child_state *cs)`
  - `child_ext_css_compose` (function, line 227) `void child_ext_css_compose(child_state *cs)`
  - `links_compose` (function, line 235) `static void links_compose(child_state *cs)`
  - `links_scan` (function, line 266) `static int links_scan(child_state *cs)`
  - `inline_imports_fetch` (function, line 299) `static void inline_imports_fetch(child_state *cs)`
  - `sheet_keep_source` (function, line 325) `static void sheet_keep_source(child_state *cs, uint32_t id, const char *url, const char *body, si...`
  - `link_sheet` (function, line 338) `static int link_sheet(void *vctx, dom_node_id h, int who, const char *set, size_t set_len, const ...`
  - `window` (function, line 372) `* the net window (cs->net_active). */
void child_fetch_stylesheets(child_state *cs)`
  - `child_links_free` (function, line 397) `void child_links_free(child_state *cs)`
  - `link_accept` (function, line 405) `static int link_accept(child_state *cs, uint32_t id, const char *body, size_t len)`
  - `link_reply` (function, line 421) `static int link_reply(void *vctx, uint32_t id, int status, const char *ctype,
                   ...`
  - `child_links_install` (function, line 440) `int child_links_install(child_state *cs)`
  - `child_links_sync` (function, line 446) `void child_links_sync(child_state *cs)`
  - `child_user_css` (function, line 469) `void child_user_css(child_state *cs, const char *code, size_t n, int remove)`
  - `child_js_flush` (function, line 501) `void child_js_flush(child_state *cs)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `TAB_EXT_PATH_CAP` (macro, line 324) `#define TAB_EXT_PATH_CAP`
- Depends on: `include/data_url.h`, `include/js_adopt.h`, `include/js_link.h`, `include/json_lite.h`, `include/link_sheets.h`, `include/req_meta.h`, `src/tab_internal.h`

## src/tab_child_ev.c
- Doc: child_new_faces: The @font-face blocks the page's sheets gained since the last response...
- Layer: utility
- Language: c
- Symbols:
  - `child_new_faces` (function, line 18) `static char *child_new_faces(child_state *cs, size_t *len)`
  - `write_page_op` (function, line 34) `static int write_page_op(int wfd, int32_t kind, int32_t id, const char *data, size_t len)`
  - `write_ws` (function, line 42) `int write_ws(int wfd, child_state *cs)`
  - `write_storage` (function, line 63) `int write_storage(int wfd, child_state *cs)`
  - `stored_free` (function, line 79) `static void stored_free(tab_stored *s)`
  - `read_seeds` (function, line 84) `static int read_seeds(int rfd, tab_stored *s)`
  - `write_opens` (function, line 96) `int write_opens(int wfd, child_state *cs)`
  - `child_next_timer_ms` (function, line 108) `int32_t child_next_timer_ms(child_state *cs)`
  - `child_handle_mutation` (function, line 119) `static void child_handle_mutation(int wfd, child_state *cs, int is_tick,
                        ...`
  - `child_reply_after_event` (function, line 129) `static void child_reply_after_event(int wfd, child_state *cs, int default_action)`
  - `child_handle_mutation_ex` (function, line 136) `static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,
                     ...`
  - `child_handle_click` (function, line 261) `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)`
  - `navigation` (function, line 267) `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written
 * befo...`
  - `child_handle_event` (function, line 309) `static void child_handle_event(int wfd, child_state *cs)`
  - `pointer_target` (function, line 355) `static dom_node_id pointer_target(child_state *cs, dom_node_id named, double x, double y)`
  - `child_handle_mouse` (function, line 371) `static void child_handle_mouse(int wfd, child_state *cs)`
  - `viewport_h_of` (function, line 405) `static int viewport_h_of(int vp)`
  - `child_set_viewport` (function, line 412) `static void child_set_viewport(child_state *cs, int vp)`
  - `child_handle_geom` (function, line 426) `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)`
  - `child_handle_submit` (function, line 443) `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)`
  - `child_pause` (function, line 474) `static char *child_pause(void *vcs, const char *state, size_t n)`
  - `child_debug_attach` (function, line 488) `void child_debug_attach(child_state *cs)`
  - `child_debug_op` (function, line 495) `static int child_debug_op(child_state *cs, int rfd)`
  - `child_handle_eval` (function, line 512) `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)`
  - `child_handle_decode_image` (function, line 572) `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)`
  - `child_handle_decode_image_data` (function, line 601) `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)`
  - `gen_session_key` (function, line 621) `static uint64_t gen_session_key(void)`
  - `tab_worker_run` (function, line 641) `void tab_worker_run(int rfd, int wfd)`
  - `jx_port_deliver` (function, line 755) `&& jx_port_deliver(cs.xport, (uint16_t)wid, wdata, wlen) == 0
                    && wlen > 2 && ...`
  - `here` (function, line 177) `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...`
  - `tab_write_full` (function, line 241) `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) &&...`
  - `EPIPE` (function, line 643) `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();`
  - `tzset` (function, line 659) `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);`
  - `depth` (function, line 675) `* defense in depth (seccomp already excludes open/socket/exec);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/webcrypto.h`, `src/tab_internal.h`

## src/tab_child_js.c
- Doc: tab_mod_resolve: Resolves a module specifier against the importing module's URL.
- Layer: utility
- Language: c
- Symbols:
  - `inject_msg` (struct, line 404)
  - `id` (type_alias, line 403) `typedef struct inject_msg { uint64_t id;`
  - `tab_url_resolve` (function, line 16) `int tab_url_resolve(void *ctx, const char *base, const char *ref,
                    char *out, ...`
  - `tab_mod_resolve` (function, line 30) `static int tab_mod_resolve(void *host, const char *base, const char *spec,
                      ...`
  - `tab_mod_fetch` (function, line 60) `static char *tab_mod_fetch(void *host, const char *url, size_t *len)`
  - `write_history` (function, line 82) `int write_history(int wfd, child_state *cs)`
  - `autofocus_node` (function, line 111) `static dom_node_id autofocus_node(const dom_index *idx)`
  - `write_scroll` (function, line 129) `int write_scroll(int wfd, child_state *cs)`
  - `child_prescript_view` (function, line 187) `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,
             ...`
  - `child_send_preview` (function, line 219) `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)`
  - `child_ext_decode` (function, line 241) `wx_item *child_ext_decode(child_state *cs, size_t *n)`
  - `ext_eval` (function, line 279) `static void ext_eval(child_state *cs, uint16_t ext, int world, const char *what, const char *src,...`
  - `ext_eval_in` (function, line 283) `static void ext_eval_in(child_state *cs, uint16_t ext, int world, uint32_t key, const char *what,...`
  - `ext_settle` (function, line 297) `static void ext_settle(child_state *cs)`
  - `ext_offer` (function, line 304) `static int ext_offer(child_state *cs, uint16_t ext, char *chan)`
  - `ext_boot` (function, line 310) `static void ext_boot(child_state *cs, uint16_t ext, int world, const char *what, char *src, size_...`
  - `ext_user_open` (function, line 335) `static int ext_user_open(child_state *cs, uint16_t ext, uint32_t ord, const wx_item *it)`
  - `ext_scripts` (function, line 349) `static void ext_scripts(child_state *cs, const wx_item *it, size_t n, uint16_t ext, wx_run_at at,...`
  - `child_ext_run` (function, line 373) `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at)`
  - `inject_head` (function, line 407) `static int inject_head(const char *d, size_t len, inject_msg *o)`
  - `inject_failed` (function, line 418) `static void inject_failed(child_state *cs, uint16_t ext, uint64_t id)`
  - `child_ext_inject` (function, line 424) `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len)`
  - `child_handle_load` (function, line 458) `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,
                  ...`
  - `swap` (function, line 1001) `* display:none hiding an element via class swap (CSS, not
     * DOM removal). */
    if (ok && v...`
  - `URL` (function, line 36) `* base that IS a URL (a module, a data: URL) is left alone. */ if (!url_has_scheme(base) && cs != NULL &&...`
  - `does` (function, line 574) `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js...`
  - `libraries` (function, line 612) `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...`
  - `buffer` (function, line 690) `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...`
  - `WHERE` (function, line 830) `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...`
  - `content` (function, line 911) `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...`
  - `page` (function, line 919) `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...`
  - `once` (function, line 985) `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);`
  - `tab_write_full` (function, line 1017) `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) &&...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `EXT_USER_KEY` (macro, line 272) `#define EXT_USER_KEY(ext, ord)`
- Depends on: `include/data_url.h`, `include/js_webgl.h`, `include/json_lite.h`, `src/tab_internal.h`

## src/tab_child_layout.c
- Doc: ask_parent: int child_install_geometry(child_state *cs, const int32_t *words, size_t n) { if...
- Layer: presentation
- Language: c
- Symbols:
  - `child_install_geometry` (function, line 15) `int child_install_geometry(child_state *cs, const int32_t *words, size_t n)`
  - `ask_parent` (function, line 29) `static int32_t *ask_parent(child_state *cs, pv_view *v, size_t *n)`
  - `child_layout` (function, line 39) `void child_layout(void *ctx)`
  - `_GNU_SOURCE` (macro, line 7) `#define _GNU_SOURCE`
- Depends on: `src/tab_internal.h`

## src/tab_child_motion.c
- Layer: utility
- Language: c
- Symbols:
  - `motion_event` (function, line 10) `static void motion_event(void *user, int32_t node, int ev, int anim, uint32_t what, double after_...`
  - `child_motion` (function, line 17) `void child_motion(child_state *cs, const pv_view *v)`
  - `child_motion_free` (function, line 25) `void child_motion_free(child_state *cs)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `src/tab_internal.h`

## src/tab_child_point.c
- Doc: step: The sibling after c (first child of p when c is none) as the flat tree paints them: what a...
- Layer: utility
- Language: c
- Symbols:
  - `by_handle` (function, line 14) `static int by_handle(const void *a, const void *b)`
  - `has` (function, line 19) `static int has(const dom_node_id *set, size_t n, dom_node_id h)`
  - `step` (function, line 25) `static dom_node_id step(const dom_index *ix, dom_node_id p, dom_node_id c)`
  - `next_in` (function, line 35) `static dom_node_id next_in(const dom_index *ix, const dom_node_id *set, size_t n, dom_node_id cur...`
  - `stack_inputs` (function, line 50) `static void stack_inputs(child_state *cs, hs_elem *e)`
  - `settle_blocks` (function, line 77) `static void settle_blocks(child_state *cs, double py)`
  - `child_elements_at` (function, line 88) `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap)`
  - `SETTLE_REACH` (macro, line 73) `#define SETTLE_REACH`
- Depends on: `include/hit_stack.h`, `include/js_geom.h`, `src/tab_internal.h`


Next: [KB_src_p19.md](KB_src_p19.md)
