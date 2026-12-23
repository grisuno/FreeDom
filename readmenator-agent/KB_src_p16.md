# Subsystem: src (page 16 of 19)
Previous: [KB_src_p15.md](KB_src_p15.md)

## src/svg_render.c
- Doc: svg_render — inline <svg> markup -> a bounded list of geometric shapes.
- Layer: presentation
- Language: c
- Symbols:
  - `sv_attr` (struct, line 96)
  - `sv_span` (struct, line 176)
  - `sv_ctx` (struct, line 202)
  - `sv_rule` (struct, line 376)
  - `sv_sheet` (struct, line 384)
  - `sv_id` (struct, line 565)
  - `sv_parser` (struct, line 569)
  - `sv_tag` (struct, line 1117)
  - `stroke` (type_alias, line 202) `typedef struct sv_ctx { int fill, stroke;`
  - `r` (type_alias, line 383) `typedef struct sv_sheet { sv_rule r[SV_MAX_RULES];`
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
  - `sv_mat_identity` (function, line 215) `static void sv_mat_identity(double *m)`
  - `sv_mat_mul` (function, line 220) `static void sv_mat_mul(const double *a, const double *b, double *out)`
  - `sv_parse_transform` (function, line 233) `static void sv_parse_transform(const char *s, size_t n, double *m)`
  - `sv_style_next` (function, line 292) `static int sv_style_next(const char *s, size_t n, size_t *i,
                         const char ...`
  - `sv_apply_prop` (function, line 318) `static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,
                          const...`
  - `sv_ident_ch` (function, line 389) `static int sv_ident_ch(char c)`
  - `sv_rule_selector` (function, line 395) `static int sv_rule_selector(const char *s, size_t n, sv_rule *r)`
  - `sv_sheet_parse` (function, line 419) `static void sv_sheet_parse(sv_sheet *sh, const char *s, size_t n)`
  - `sv_sheet_collect` (function, line 462) `static void sv_sheet_collect(sv_sheet *sh, const char *m, size_t n)`
  - `sv_has_token` (function, line 479) `static int sv_has_token(const char *l, size_t ln, const char *t, size_t tl)`
  - `sv_rule_matches` (function, line 490) `static int sv_rule_matches(const sv_rule *r, const char *name, size_t nl,
                       ...`
  - `sv_apply_decls` (function, line 510) `static void sv_apply_decls(sv_ctx *ctx, const char *st, size_t sl)`
  - `sv_ctx_from_attrs` (function, line 522) `static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat,
                       ...`
  - `sv_ctx_from_inline_root` (function, line 551) `static void sv_ctx_from_inline_root(sv_ctx *ctx, const sv_attr *at, size_t nat, const sv_sheet *sh)`
  - `sv_new_shape` (function, line 584) `static sv_shape *sv_new_shape(sv_parser *P, int kind, const sv_ctx *ctx)`
  - `sv_parse_points` (function, line 610) `static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n)`
  - `sv_new_seg` (function, line 630) `static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh)`
  - `sv_seg_move` (function, line 638) `static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y)`
  - `sv_seg_line` (function, line 645) `static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y)`
  - `sv_seg_cubic` (function, line 652) `static int sv_seg_cubic(sv_image *im, sv_shape *sh,
                        double x1, double y1,...`
  - `sv_arc_to_cubics` (function, line 666) `static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,
                            double x0, do...`
  - `sv_flag` (function, line 744) `static int sv_flag(const char *s, size_t n, size_t *i, double *out)`
  - `sv_parse_path` (function, line 755) `static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n)`
  - `sv_scan_attrs` (function, line 923) `static void sv_scan_attrs(const char *s, size_t n, size_t *i,
                          sv_attr *...`
  - `sv_skip_subtree` (function, line 969) `static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen)`
  - `sv_collect_text` (function, line 1001) `static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap)`
  - `sv_fit` (function, line 1019) `void sv_fit(const sv_image *img, double dw, double dh,
            double *scale_x, double *scale...`
  - `sv_aspect` (function, line 1044) `static void sv_aspect(const sv_attr *at, size_t nat, sv_image *out)`
  - `sv_parse` (function, line 1073) `sv_status sv_parse(const char *markup, size_t len, sv_image *out)`
  - `sv_parse_ex` (function, line 1077) `sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)`
  - `sv_parse_box` (function, line 1081) `sv_status sv_parse_box(const char *markup, size_t len, sv_image *out, int root_fill,
            ...`
  - `sv_viewbox` (function, line 1086) `static int sv_viewbox(const sv_attr *at, size_t nat, double v[4])`
  - `sv_index_ids` (function, line 1099) `static void sv_index_ids(sv_parser *P)`
  - `sv_read_tag` (function, line 1124) `static void sv_read_tag(const sv_parser *P, size_t at, sv_tag *t)`
  - `sv_find` (function, line 1135) `static int sv_find(sv_parser *P, sv_span ref, size_t *at, sv_tag *t)`
  - `sv_href` (function, line 1147) `static sv_span sv_href(const sv_tag *t)`
  - `sv_attr_len` (function, line 1155) `static double sv_attr_len(const sv_attr *at, size_t nat, const char *name, double dflt, double ref)`
  - `sv_vw` (function, line 1163) `static double sv_vw(const sv_image *im)`
  - `sv_vh` (function, line 1164) `static double sv_vh(const sv_image *im)`
  - `sv_stop_prop` (function, line 1166) `static void sv_stop_prop(sv_stop *st, const char *n, size_t nl, const char *v, size_t vl)`
  - `sv_stop_decls` (function, line 1179) `static void sv_stop_decls(sv_stop *st, const char *d, size_t dl)`
  - `sv_grad_stops` (function, line 1186) `static void sv_grad_stops(const sv_parser *P, const sv_tag *t, sv_grad *g)`
  - `sv_grad_read` (function, line 1215) `static void sv_grad_read(sv_parser *P, const sv_tag *t, sv_grad *g, int depth)`
  - `sv_grad_of` (function, line 1240) `static int sv_grad_of(sv_parser *P, sv_span ref)`
  - `sv_take_clip` (function, line 1273) `static void sv_take_clip(sv_parser *P, sv_ctx *ctx, int use_depth)`
  - `sv_use` (function, line 1304) `static void sv_use(sv_parser *P, const sv_tag *u, const sv_ctx *ctx, int use_depth)`
  - `sv_walk` (function, line 1316) `sv_walk(P, at, SV_WALK_ONE, (sv_span)`
  - `sv_walk` (function, line 1332) `static void sv_walk(sv_parser *P, size_t i, int mode, sv_span stop, const sv_ctx *base,
         ...`
  - `sv_parse_root` (function, line 1535) `static sv_status sv_parse_root(const char *markup, size_t len, sv_image *out, int root_fill,
    ...`
  - `sv_walk` (function, line 1575) `sv_walk(&P, 0, SV_WALK_ALL, (sv_span)`
  - `id` (function, line 370) `* one optional class and one optional id (comma lists split);`
  - `point` (function, line 834) `* current point (SVG 8.3.6). */ int had = (prev == 'C' || prev == 'c' || prev == 'S' || prev == 's');`
  - `stack` (function, line 1339) `* be able to drive the C stack (spec 2, SV_MAX_DEPTH);`
  - `SV_MAX_ATTRS` (macro, line 101) `#define SV_MAX_ATTRS`
  - `SV_MAX_RULES` (macro, line 374) `#define SV_MAX_RULES`
- Depends on: `include/css_color.h`, `include/css_length.h`, `include/svg_render.h`

## src/tab.c
- Doc: tab_write_full: The buffered pipe I/O of the tab protocol.
- Layer: utility
- Language: c
- Symbols:
  - `tab_wflush` (function, line 18) `int tab_wflush(void)`
  - `tab_write_full` (function, line 29) `int tab_write_full(int fd, const void *buf, size_t n)`
  - `tab_read_full` (function, line 41) `int tab_read_full(int fd, void *buf, size_t n)`
  - `clip_pm_ok` (function, line 69) `static int clip_pm_ok(int32_t v)`
  - `rad_len_ok` (function, line 75) `static int rad_len_ok(int32_t v, int dflt)`
  - `parse_worker_fd` (function, line 86) `static int parse_worker_fd(const char *s, int *out)`
  - `tab_parse_worker_args` (function, line 98) `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)`
  - `tab_worker_dispatch` (function, line 108) `void tab_worker_dispatch(int argc, char **argv)`
  - `ignore_sigpipe` (function, line 118) `void ignore_sigpipe(void)`
  - `tab_refresh_alive` (function, line 125) `void tab_refresh_alive(tab *t)`
  - `read_links` (function, line 143) `static int read_links(int fd, pv_links *l)`
  - `read_field` (function, line 168) `int read_field(int fd, char **out, size_t *out_len)`
  - `read_view` (function, line 181) `int read_view(int fd, pv_view **out)`
  - `read_view_raw` (function, line 189) `static int read_view_raw(int fd, pv_view **out)`
  - `read_console` (function, line 819) `int read_console(int fd, fb_buffer *out)`
  - `write_op` (function, line 857) `int write_op(tab *t, uint8_t op)`
  - `send_request` (function, line 864) `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)`
  - `io_failure` (function, line 874) `tab_status io_failure(tab *t)`
  - `lifeline_forked` (function, line 884) `static void lifeline_forked(void)`
  - `lifeline_open` (function, line 888) `static void lifeline_open(void)`
  - `lifeline_hold` (function, line 902) `static void lifeline_hold(void)`
  - `exec_worker_child` (function, line 917) `static void exec_worker_child(int rfd, int wfd)`
  - `spawn_worker` (function, line 944) `static tab_status spawn_worker(tab_spawned *sp)`
  - `reap_spawned` (function, line 975) `static void reap_spawned(const tab_spawned *sp, int kill_it)`
  - `adopt_worker` (function, line 984) `static tab_status adopt_worker(const tab_spawned *sp, tab **out)`
  - `tab_prewarm` (function, line 1006) `void tab_prewarm(void)`
  - `tab_prewarmed` (function, line 1012) `int tab_prewarmed(void)`
  - `tab_prewarmed_pid` (function, line 1019) `int tab_prewarmed_pid(void)`
  - `tab_shutdown_spare` (function, line 1026) `void tab_shutdown_spare(void)`
  - `tab_open` (function, line 1035) `tab_status tab_open(tab **out)`
  - `tab_set_live_frames` (function, line 1058) `void tab_set_live_frames(tab *t, int on)`
  - `tab_set_webgl` (function, line 1060) `int tab_set_webgl(tab *t, int on, const char *exe)`
  - `tab_set_media_decoder` (function, line 1079) `void tab_set_media_decoder(tab *t, tab_media_fn fn)`
  - `tab_set_mse` (function, line 1083) `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *))`
  - `tab_set_fetcher` (function, line 1091) `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)`
  - `tab_retire_batch` (function, line 1097) `void tab_retire_batch(tab *t)`
  - `tab_set_async_fetcher` (function, line 1108) `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))`
  - `tab_set_css_sink` (function, line 1116) `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)`
  - `tab_set_op_net_budget_ms` (function, line 1122) `void tab_set_op_net_budget_ms(tab *t, int ms)`
  - `tab_set_net_allowed` (function, line 1126) `void tab_set_net_allowed(tab *t, int allowed)`
  - `tab_set_lazy_ticks` (function, line 1131) `void tab_set_lazy_ticks(tab *t, int on)`
  - `tab_page_keep_view` (function, line 1136) `void tab_page_keep_view(tab_page *prev, tab_page *next)`
  - `tab_set_css_allowed` (function, line 1147) `void tab_set_css_allowed(tab *t, int allowed)`
  - `tab_last_subreq_stats` (function, line 1152) `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)`
  - `tab_set_identity` (function, line 1157) `void tab_set_identity(tab *t, const char *serialized)`
  - `tab_set_has_opener` (function, line 1165) `void tab_set_has_opener(tab *t, int on)`
  - `tab_set_frame_id` (function, line 1169) `void tab_set_frame_id(tab *t, int id)`
  - `tab_set_frame_names` (function, line 1174) `void tab_set_frame_names(tab *t, const char *names)`
  - `tab_set_viewport_w` (function, line 1180) `void tab_set_viewport_w(tab *t, int px)`
  - `tab_set_viewport` (function, line 1185) `void tab_set_viewport(tab *t, int w, int h)`
  - `tab_set_extensions` (function, line 1189) `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len)`
  - `tab_set_cookie_jar` (function, line 1200) `void tab_set_cookie_jar(tab *t, tab_cookie_fn fn)`
  - `tab_subreq_permitted` (function, line 1202) `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)`
  - `tab_report_response_headers` (function, line 1216) `void tab_report_response_headers(const char *lines)`
  - `tab_report_final_url` (function, line 1230) `void tab_report_final_url(const char *url)`
  - `tab_take_final_url` (function, line 1235) `char *tab_take_final_url(void)`
  - `tab_inflight_request_headers` (function, line 1241) `const char *tab_inflight_request_headers(void)`
  - `tab_write_reply` (function, line 1247) `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,
                 ...`
  - `tab_fetch_one` (function, line 1293) `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, siz...`
  - `tab_read_subreq_fields` (function, line 1301) `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,
        ...`
  - `tab_op_budget_us` (function, line 1312) `int64_t tab_op_budget_us(const tab *t)`
  - `tab_note_css_served` (function, line 1316) `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,
 ...`
  - `tab_serve_subreq` (function, line 1332) `int tab_serve_subreq(tab *t, int net_granted, int css_granted)`
  - `tab_net_fn_free` (function, line 1361) `void tab_net_fn_free(void *p)`
  - `tab_batch_fill` (function, line 1368) `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,
     ...`
  - `tests` (function, line 264) `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...`
  - `layout` (function, line 399) `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....`
  - `column` (function, line 410) `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...`
  - `fn` (function, line 1284) `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);`
  - `_GNU_SOURCE` (macro, line 8) `#define _GNU_SOURCE`
- Depends on: `include/gpu_proc.h`, `src/tab_internal.h`

## src/tab_child.c
- Doc: child_cq_width: pv_cq_src.width: the element's laid-out border-box width from the last geometry...
- Layer: utility
- Language: c
- Symbols:
  - `child_cq_width` (function, line 17) `static int child_cq_width(void *ctx, dom_node_id node)`
  - `child_cq` (function, line 31) `pv_cq_src *child_cq(child_state *cs)`
  - `child_sheets` (function, line 57) `shc_cache *child_sheets(child_state *cs)`
  - `child_state_now` (function, line 63) `static cch_state *child_state_now(child_state *cs)`
  - `child_state_serial` (function, line 67) `static unsigned child_state_serial(child_state *cs)`
  - `child_state_drawn` (function, line 72) `void child_state_drawn(child_state *cs, double ms)`
  - `child_state_stale` (function, line 78) `int child_state_stale(child_state *cs)`
  - `child_pointer_state` (function, line 86) `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last)`
  - `child_reset_page` (function, line 103) `void child_reset_page(child_state *cs)`
  - `sig_mix` (function, line 141) `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)`
  - `computed_signature` (function, line 149) `static uint64_t computed_signature(dom_index *idx)`
  - `child_computed_style` (function, line 192) `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,
                         ...`
  - `net_reply_free` (function, line 274) `static void net_reply_free(net_reply *r)`
  - `child_write_subreq` (function, line 277) `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url,
...`
  - `child_cookie_forget` (function, line 301) `void child_cookie_forget(child_state *cs)`
  - `child_cookie` (function, line 305) `const char *child_cookie(void *vctx, const char *set)`
  - `child_read_reply` (function, line 323) `static int child_read_reply(child_state *cs, net_reply *out)`
  - `child_fetch` (function, line 352) `int child_fetch(void *vctx, const char *method, const char *url,
                       const cha...`
  - `fd_read_io` (function, line 367) `static int fd_read_io(void *c, void *buf, size_t n)`
  - `fd_write_io` (function, line 368) `int fd_write_io(void *c, void *buf, size_t n)`
  - `child_media_frames` (function, line 373) `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)`
  - `child_mse` (function, line 387) `int child_mse(void *vctx, const mw_req *q, mw_rep *rep)`
  - `child_fetch_async` (function, line 421) `static int child_fetch_async(void *vctx, const char *method, const char *url,
                   ...`
  - `child_net_drain` (function, line 437) `void child_net_drain(child_state *cs, int settle_ms)`
  - `child_start_parser_async` (function, line 483) `int child_start_parser_async(child_state *cs, const char *src)`
  - `prof_now_ms` (function, line 518) `double prof_now_ms(void)`
  - `prof_on` (function, line 523) `int prof_on(void)`
  - `prof_lap` (function, line 528) `void prof_lap(const char *what, double *t0)`
  - `run_js` (function, line 539) `* regardless of run_js (a no-JS load simply never records a request). */
/* Installs the page-ind...`
  - `child_load` (function, line 566) `int child_load(child_state *cs, const char *html, size_t len, int run_js,
                      i...`
  - `write_field` (function, line 674) `static int write_field(int fd, const char *s)`
  - `write_links` (function, line 681) `static int write_links(int wfd, const pv_links *l)`
  - `write_view` (function, line 695) `int write_view(int wfd, const pv_view *v)`
  - `write_view_raw` (function, line 707) `static int write_view_raw(int wfd, const pv_view *v)`
  - `FB_MAX_FILE_BYTES` (function, line 1183) `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify
 * the stream. ...`
  - `budget_remaining_ms` (function, line 1213) `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)`
  - `ctype_is_javascript` (function, line 1227) `int ctype_is_javascript(const char *ctype)`
  - `ctype_is_css` (function, line 1236) `int ctype_is_css(const char *ctype)`
  - `log_external_skip` (function, line 1244) `void log_external_skip(fb_buffer *log, const char *kind, const char *why,
                       ...`
  - `run` (function, line 1257) `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).
 * Call after every ...`
  - `buffer` (function, line 635) `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/gl_wire.h`, `include/js_webauthn.h`, `src/tab_internal.h`

## src/tab_child_css.c
- Doc: css_text_wrap: Replaces t with "<open>t\n<close>" for cond's layer/supports/media wrapper.
- Layer: utility
- Language: c
- Symbols:
  - `css_text_put` (function, line 16) `static int css_text_put(css_text *t, const char *s, size_t n)`
  - `css_text_emit` (function, line 33) `static int css_text_emit(void *ctx, const char *s, size_t n)`
  - `css_text_wrap` (function, line 79) `static int css_text_wrap(css_text *t, const ci_import *cond)`
  - `sheet_expand` (function, line 108) `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,
       ...`
  - `extern_append` (function, line 158) `static void extern_append(child_state *cs, const css_text *t, const char *src, int raw)`
  - `extern_css_append` (function, line 174) `static void extern_css_append(child_state *cs, const css_text *t, const char *src)`
  - `sheet_text` (function, line 179) `static int sheet_text(child_state *cs, const char *url, const char *body, size_t blen, css_text *...`
  - `ext_css_first` (function, line 191) `static void ext_css_first(child_state *cs)`
  - `adopted_last` (function, line 201) `static void adopted_last(child_state *cs)`
  - `child_ext_css_compose` (function, line 223) `void child_ext_css_compose(child_state *cs)`
  - `links_compose` (function, line 231) `static void links_compose(child_state *cs)`
  - `links_scan` (function, line 262) `static int links_scan(child_state *cs)`
  - `inline_imports_fetch` (function, line 295) `static void inline_imports_fetch(child_state *cs)`
  - `sheet_keep_source` (function, line 321) `static void sheet_keep_source(child_state *cs, uint32_t id, const char *url, const char *body, si...`
  - `link_sheet` (function, line 334) `static int link_sheet(void *vctx, dom_node_id h, const char *set, size_t set_len, const char **te...`
  - `window` (function, line 357) `* the net window (cs->net_active). */
void child_fetch_stylesheets(child_state *cs)`
  - `child_links_free` (function, line 379) `void child_links_free(child_state *cs)`
  - `link_accept` (function, line 387) `static int link_accept(child_state *cs, uint32_t id, const char *body, size_t len)`
  - `link_reply` (function, line 403) `static int link_reply(void *vctx, uint32_t id, int status, const char *ctype,
                   ...`
  - `child_links_install` (function, line 415) `int child_links_install(child_state *cs)`
  - `child_links_sync` (function, line 421) `void child_links_sync(child_state *cs)`
  - `child_user_css` (function, line 443) `void child_user_css(child_state *cs, const char *code, size_t n, int remove)`
  - `child_js_flush` (function, line 475) `void child_js_flush(child_state *cs)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `TAB_EXT_PATH_CAP` (macro, line 320) `#define TAB_EXT_PATH_CAP`
- Depends on: `include/data_url.h`, `include/js_adopt.h`, `include/js_link.h`, `include/json_lite.h`, `include/link_sheets.h`, `include/req_meta.h`, `src/tab_internal.h`

## src/tab_child_ev.c
- Doc: write_ws: Writes the WebSocket block of a response: [n:int32] then per op *...
- Layer: utility
- Language: c
- Symbols:
  - `write_ws` (function, line 18) `int write_ws(int wfd, child_state *cs)`
  - `write_storage` (function, line 45) `int write_storage(int wfd, child_state *cs)`
  - `write_opens` (function, line 59) `int write_opens(int wfd, child_state *cs)`
  - `child_next_timer_ms` (function, line 71) `int32_t child_next_timer_ms(child_state *cs)`
  - `child_handle_mutation` (function, line 82) `static void child_handle_mutation(int wfd, child_state *cs, int is_tick,
                        ...`
  - `child_reply_after_event` (function, line 92) `static void child_reply_after_event(int wfd, child_state *cs, int default_action)`
  - `child_handle_mutation_ex` (function, line 99) `static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,
                     ...`
  - `child_handle_click` (function, line 222) `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)`
  - `navigation` (function, line 228) `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written
 * befo...`
  - `child_handle_event` (function, line 270) `static void child_handle_event(int wfd, child_state *cs)`
  - `child_handle_mouse` (function, line 316) `static void child_handle_mouse(int wfd, child_state *cs)`
  - `geom_parent` (function, line 349) `static dom_node_id geom_parent(void *ctx, dom_node_id n)`
  - `child_frame_viewport` (function, line 355) `static void child_frame_viewport(child_state *cs)`
  - `child_handle_geom` (function, line 368) `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)`
  - `child_handle_submit` (function, line 396) `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)`
  - `child_handle_eval` (function, line 429) `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)`
  - `child_attach_canvases` (function, line 471) `void child_attach_canvases(js_context *js, pv_view *v)`
  - `child_handle_decode_image` (function, line 484) `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)`
  - `child_handle_decode_image_data` (function, line 511) `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)`
  - `gen_session_key` (function, line 531) `static uint64_t gen_session_key(void)`
  - `tab_worker_run` (function, line 551) `void tab_worker_run(int rfd, int wfd)`
  - `jx_port_deliver` (function, line 654) `&& jx_port_deliver(cs.xport, (uint16_t)wid, wdata, wlen) == 0
                    && wlen > 2 && ...`
  - `here` (function, line 140) `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...`
  - `tab_write_full` (function, line 202) `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`
  - `EPIPE` (function, line 553) `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();`
  - `tzset` (function, line 569) `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);`
  - `depth` (function, line 585) `* defense in depth (seccomp already excludes open/socket/exec);`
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
  - `swap` (function, line 946) `* display:none hiding an element via class swap (CSS, not
     * DOM removal). */
    if (ok && v...`
  - `does` (function, line 562) `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js, net);`
  - `libraries` (function, line 593) `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...`
  - `buffer` (function, line 666) `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...`
  - `WHERE` (function, line 789) `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...`
  - `content` (function, line 869) `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...`
  - `page` (function, line 877) `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...`
  - `once` (function, line 937) `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);`
  - `tab_write_full` (function, line 962) `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `EXT_USER_KEY` (macro, line 272) `#define EXT_USER_KEY(ext, ord)`
- Depends on: `include/data_url.h`, `include/js_webgl.h`, `include/json_lite.h`, `src/tab_internal.h`

## src/tab_child_point.c
- Doc: next_in: #include "hit_stack.h" #include "js_geom.h" static int by_handle(const void *a, const...
- Layer: utility
- Language: c
- Symbols:
  - `by_handle` (function, line 13) `static int by_handle(const void *a, const void *b)`
  - `has` (function, line 18) `static int has(const dom_node_id *set, size_t n, dom_node_id h)`
  - `next_in` (function, line 23) `static dom_node_id next_in(const dom_index *ix, const dom_node_id *set, size_t n, dom_node_id cur...`
  - `stack_inputs` (function, line 37) `static void stack_inputs(child_state *cs, hs_elem *e)`
  - `child_elements_at` (function, line 55) `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap)`
- Depends on: `include/hit_stack.h`, `include/js_geom.h`, `src/tab_internal.h`

## src/tab_internal.h
- Doc: tab_iobuf: Batched pipe I/O for the view codec. write_view/read_view move one int32 block and...
- Layer: utility
- Language: h
- Symbols:
  - `tab_iobuf` (struct, line 73)
  - `css_text` (struct, line 193)
  - `child_state` (struct, line 199)
  - `net_reply` (struct, line 302)
  - `tab` (struct, line 314)
  - `tab_net_fn` (struct, line 398)
  - `tab_spawned` (struct, line 389)
  - `fd` (type_alias, line 73) `typedef struct tab_iobuf { int fd;`
  - `status` (type_alias, line 302) `typedef struct net_reply { int32_t status;`
  - `fn` (type_alias, line 398) `typedef struct tab_net_fn { tab_fetch_fn fn;`
  - `unchanged` (function, line 254) `* is unchanged (spec/sheet_cache.md);`
  - `load` (function, line 321) `* subresource requests this load (set per page: host in allow.conf AND js.conf);`
  - `tab_wflush` (function, line 407) `int tab_wflush(void);`
  - `tab_write_full` (function, line 408) `int tab_write_full(int fd, const void *buf, size_t n);`
  - `tab_read_full` (function, line 409) `int tab_read_full(int fd, void *buf, size_t n);`
  - `child_cq` (function, line 411) `pv_cq_src *child_cq(child_state *cs);`
  - `child_cq_geometry_changed` (function, line 412) `void child_cq_geometry_changed(child_state *cs);`
  - `child_sheets` (function, line 413) `shc_cache *child_sheets(child_state *cs);`
  - `child_state_drawn` (function, line 415) `void child_state_drawn(child_state *cs, double ms);`
  - `child_state_stale` (function, line 417) `int child_state_stale(child_state *cs);`
  - `child_pointer_state` (function, line 419) `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last);`
  - `child_reset_page` (function, line 420) `void child_reset_page(child_state *cs);`
  - `child_computed_style` (function, line 421) `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited, int *item);`
  - `child_elements_at` (function, line 423) `int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap);`
  - `child_computed` (function, line 424) `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);`
  - `child_fetch` (function, line 425) `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...`
  - `child_cookie` (function, line 429) `const char *child_cookie(void *vctx, const char *set);`
  - `child_cookie_forget` (function, line 430) `void child_cookie_forget(child_state *cs);`
  - `fd_write_io` (function, line 431) `int fd_write_io(void *c, void *buf, size_t n);`
  - `child_media_frames` (function, line 432) `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);`
  - `child_mse` (function, line 433) `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);`
  - `child_gl_exec` (function, line 434) `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);`
  - `child_net_drain` (function, line 435) `void child_net_drain(child_state *cs, int settle_ms);`
  - `child_start_parser_async` (function, line 436) `int child_start_parser_async(child_state *cs, const char *src);`
  - `prof_now_ms` (function, line 437) `double prof_now_ms(void);`
  - `prof_on` (function, line 438) `int prof_on(void);`
  - `prof_lap` (function, line 439) `void prof_lap(const char *what, double *t0);`
  - `child_prepare_js` (function, line 440) `void child_prepare_js(child_state *cs);`
  - `child_load` (function, line 441) `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);`
  - `write_view` (function, line 443) `int write_view(int wfd, const pv_view *v);`
  - `write_console` (function, line 444) `int write_console(int wfd, const fb_buffer *log);`
  - `budget_remaining_ms` (function, line 445) `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);`
  - `ctype_is_javascript` (function, line 446) `int ctype_is_javascript(const char *ctype);`
  - `ctype_is_css` (function, line 447) `int ctype_is_css(const char *ctype);`
  - `tab_url_resolve` (function, line 450) `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);`
  - `child_fetch_stylesheets` (function, line 451) `void child_fetch_stylesheets(child_state *cs);`
  - `child_links_install` (function, line 452) `int child_links_install(child_state *cs);`
  - `child_links_sync` (function, line 453) `void child_links_sync(child_state *cs);`
  - `child_links_free` (function, line 454) `void child_links_free(child_state *cs);`
  - `fetched` (function, line 457) `* load whose author sheets are not fetched (with them, every links compose includes it). */ void...`
  - `child_js_flush` (function, line 461) `void child_js_flush(child_state *cs);`
  - `child_user_css` (function, line 464) `void child_user_css(child_state *cs, const char *code, size_t n, int remove);`
  - `child_ext_decode` (function, line 468) `wx_item *child_ext_decode(child_state *cs, size_t *n);`
  - `child_ext_run` (function, line 471) `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);`
  - `child_ext_inject` (function, line 473) `void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len);`
  - `log_external_skip` (function, line 474) `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);`
  - `inject_video_into_view` (function, line 476) `void inject_video_into_view(child_state *cs, pv_view **vp);`
  - `data_script` (function, line 477) `char *data_script(const char *url, size_t *len);`
  - `write_history` (function, line 478) `int write_history(int wfd, child_state *cs);`
  - `child_scroll_margins` (function, line 479) `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);`
  - `write_scroll` (function, line 480) `int write_scroll(int wfd, child_state *cs);`
  - `child_handle_load` (function, line 481) `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...`
  - `write_ws` (function, line 485) `int write_ws(int wfd, child_state *cs);`
  - `write_storage` (function, line 486) `int write_storage(int wfd, child_state *cs);`
  - `write_opens` (function, line 487) `int write_opens(int wfd, child_state *cs);`
  - `child_next_timer_ms` (function, line 488) `int32_t child_next_timer_ms(child_state *cs);`
  - `child_attach_canvases` (function, line 489) `void child_attach_canvases(js_context *js, pv_view *v);`
  - `tab_worker_run` (function, line 490) `void tab_worker_run(int rfd, int wfd);`
  - `ignore_sigpipe` (function, line 491) `void ignore_sigpipe(void);`
  - `tab_refresh_alive` (function, line 492) `void tab_refresh_alive(tab *t);`
  - `read_field` (function, line 493) `int read_field(int fd, char **out, size_t *out_len);`
  - `read_view` (function, line 494) `int read_view(int fd, pv_view **out);`
  - `read_console` (function, line 495) `int read_console(int fd, fb_buffer *out);`
  - `write_op` (function, line 496) `int write_op(tab *t, uint8_t op);`
  - `tab_retire_batch` (function, line 499) `void tab_retire_batch(tab *t);`
  - `tab_subreq_permitted` (function, line 500) `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);`
  - `tab_write_reply` (function, line 501) `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...`
  - `tab_fetch_with` (function, line 503) `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...`
  - `tab_fetch_one` (function, line 506) `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...`
  - `tab_read_subreq_fields` (function, line 509) `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);`
  - `tab_op_budget_us` (function, line 511) `int64_t tab_op_budget_us(const tab *t);`
  - `tab_serve_subreq` (function, line 512) `int tab_serve_subreq(tab *t, int net_granted, int css_granted);`
  - `tab_net_fn_free` (function, line 513) `void tab_net_fn_free(void *p);`
  - `tab_batch_fill` (function, line 514) `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);`
  - `tl_rbuf` (variable, line 405) `extern _Thread_local tab_iobuf tl_rbuf;`
  - `tl_wbuf` (variable, line 406) `extern _Thread_local tab_iobuf tl_wbuf;`
  - `FREEDOM_TAB_INTERNAL_H` (macro, line 7) `#define FREEDOM_TAB_INTERNAL_H`
  - `TAB_IOBUF_BYTES` (macro, line 72) `#define TAB_IOBUF_BYTES`
  - `TAB_SCREEN_W` (macro, line 98) `#define TAB_SCREEN_W`
  - `TAB_SCREEN_H` (macro, line 99) `#define TAB_SCREEN_H`
  - `TAB_WIRE_HEAD_N` (macro, line 103) `#define TAB_WIRE_HEAD_N`
  - `TAB_WIRE_A_N` (macro, line 104) `#define TAB_WIRE_A_N`
  - `TAB_WIRE_B_N` (macro, line 105) `#define TAB_WIRE_B_N`
  - `TAB_WIRE_BOX_F_N` (macro, line 106) `#define TAB_WIRE_BOX_F_N`
  - `TAB_WIRE_GRID_N` (macro, line 107) `#define TAB_WIRE_GRID_N`
  - `TAB_MAX_RUNS` (macro, line 111) `#define TAB_MAX_RUNS`
  - `PV_MAX_CONTAINERS_WIRE` (macro, line 115) `#define PV_MAX_CONTAINERS_WIRE`
  - `TAB_MAX_URL` (macro, line 118) `#define TAB_MAX_URL`
  - `TAB_MAX_WS_MSG` (macro, line 132) `#define TAB_MAX_WS_MSG`
  - `TAB_MAX_STORAGE` (macro, line 136) `#define TAB_MAX_STORAGE`
  - `TAB_MAX_HIST_OPS` (macro, line 140) `#define TAB_MAX_HIST_OPS`
  - `TAB_MAX_HIST_BYTES` (macro, line 141) `#define TAB_MAX_HIST_BYTES`
  - `TAB_FRAME_OPENER_BIT` (macro, line 143) `#define TAB_FRAME_OPENER_BIT`
  - `TAB_NET_FRAMES_BIT` (macro, line 144) `#define TAB_NET_FRAMES_BIT`
  - `TAB_NET_WEBGL_BIT` (macro, line 145) `#define TAB_NET_WEBGL_BIT`
  - `TAB_MAX_OPEN_BYTES` (macro, line 146) `#define TAB_MAX_OPEN_BYTES`
  - `TAB_MAX_GEOM_WORDS` (macro, line 149) `#define TAB_MAX_GEOM_WORDS`
  - `TAB_MAX_ASYNC_PENDING` (macro, line 165) `#define TAB_MAX_ASYNC_PENDING`
  - `TAB_MAX_NET_ROUNDS` (macro, line 166) `#define TAB_MAX_NET_ROUNDS`
  - `TAB_ASYNC_THREADS` (macro, line 167) `#define TAB_ASYNC_THREADS`
  - `TAB_MAX_BATCH_BYTES` (macro, line 168) `#define TAB_MAX_BATCH_BYTES`
  - `TAB_MAX_SUBREQ` (macro, line 172) `#define TAB_MAX_SUBREQ`
  - `TAB_MAX_SUBRESOURCE` (macro, line 173) `#define TAB_MAX_SUBRESOURCE`
  - `TAB_MAX_JS_JOBS` (macro, line 174) `#define TAB_MAX_JS_JOBS`
  - `TAB_MAX_EXTERN_CSS` (macro, line 188) `#define TAB_MAX_EXTERN_CSS`
  - `TAB_MAX_USER_CSS` (macro, line 189) `#define TAB_MAX_USER_CSS`
  - `TAB_CQ_REDERIVE_MAX` (macro, line 293) `#define TAB_CQ_REDERIVE_MAX`
  - `TAB_CANCEL_POLL_MS` (macro, line 401) `#define TAB_CANCEL_POLL_MS`
- Depends on: `include/anchor.h`, `include/anti_fp.h`, `include/box_tree.h`, `include/cookie.h`, `include/css.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_gradient.h`, `include/css_import.h`, `include/data_url.h`, `include/dom.h`, `include/flex_layout.h`, `include/freebug.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/identity.h`, `include/image_decode.h`, `include/import_map.h`, `include/js_addons.h`, `include/js_canvas.h`, `include/js_clipboard.h`, `include/js_cookie.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_ext.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_named.h`, `include/js_native.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/link_nav.h`, `include/link_sheets.h`, `include/media_frames.h`, `include/os_sandbox.h`, `include/page_view.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/sheet_cache.h`, `include/subreq_batch.h`, `include/svg_raster.h`, `include/tab.h`, `include/url.h`, `include/util.h`, `include/wamr_glue.h`, `include/web_storage.h`, `include/webext.h`
- Imported by: `src/tab.c`, `src/tab_child.c`, `src/tab_child_css.c`, `src/tab_child_ev.c`, `src/tab_child_js.c`, `src/tab_child_point.c`, `src/tab_parent.c`


Next: [KB_src_p17.md](KB_src_p17.md)
