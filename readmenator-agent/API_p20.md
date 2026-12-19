# API (page 20 of 22)
Previous: [API_p19.md](API_p19.md)

## src/svg_render.c
Depends on: `include/css_color.h`, `include/svg_render.h`
- `sv_is_space` (function) `src/svg_render.c:25` `static int sv_is_space(char c)`
- `sv_is_digit` (function) `src/svg_render.c:29` `static int sv_is_digit(char c)`
- `sv_lower` (function) `src/svg_render.c:31` `static char sv_lower(char c)`
- `sv_span_eq` (function) `src/svg_render.c:36` `static int sv_span_eq(const char *s, size_t n, const char *lit)` -- /* --- small scanning helpers (no locale, no allocation) --- static int sv_is_space(char c) { return c == ' ' || c...
- `sv_sep` (function) `src/svg_render.c:86` `static void sv_sep(const char *s, size_t n, size_t *i)` -- if (ev > 300) ev = 300; double m = pow(10.0, eneg ? -(double)ev : (double)ev); v *= m; p = q; } } if (neg) v = -v...
- `sv_attr_get` (function) `src/svg_render.c:103` `static const char *sv_attr_get(const sv_attr *at, size_t nat, const char *name, size_t *len)` -- while (*i < n && sv_is_space(s[*i])) ++*i; } /* --- attribute lookup
- `sv_attr_num` (function) `src/svg_render.c:112` `static double sv_attr_num(const sv_attr *at, size_t nat, const char *name, double dflt)` -- Numeric attribute, or `dflt` when absent/malformed.
- `sv_paint` (function) `src/svg_render.c:137` `static int sv_paint(const char *v, size_t vlen, int dflt)` -- Parses a paint value ("none" | "currentColor" | any CSS colour) into the packed form the shapes carry: >= 0 RGB, -1...
- `sv_url_ref` (function) `src/svg_render.c:161` `static sv_span sv_url_ref(const char *v, size_t n)` -- if (!sv_span_copy(v, vlen, buf, sizeof buf)) return dflt; if (buf[0] == '\0') return dflt; if (sv_span_eq(buf...
- `sv_mat_identity` (function) `src/svg_render.c:197` `static void sv_mat_identity(double *m)`
- `sv_mat_mul` (function) `src/svg_render.c:202` `static void sv_mat_mul(const double *a, const double *b, double *out)` -- int    fill_even_odd; int    linecap, linejoin; double font_size; double m[6]; sv_span fill_ref, stroke_ref;    /*...
- `sv_parse_transform` (function) `src/svg_render.c:215` `static void sv_parse_transform(const char *s, size_t n, double *m)` -- Parses a `transform` list and composes it onto ctx->m.
- `sv_style_next` (function) `src/svg_render.c:274` `static int sv_style_next(const char *s, size_t n, size_t *i,
                         const char ...` -- Reads one `name:value` declaration out of a style="" attribute.
- `sv_apply_prop` (function) `src/svg_render.c:300` `static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,
                          const...` -- } ++*i; size_t vs = *i; while (*i < n && s[*i] != ';') ++*i; size_t ve = *i; while (ne > ns && sv_is_space(s[ne...
- `id` (function) `src/svg_render.c:352` `* one optional class and one optional id (comma lists split);`
- `sv_ident_ch` (function) `src/svg_render.c:371` `static int sv_ident_ch(char c)`
- `sv_rule_selector` (function) `src/svg_render.c:377` `static int sv_rule_selector(const char *s, size_t n, sv_rule *r)` -- int         spec;               /* id 100, class 10, type 1 } sv_rule; typedef struct sv_sheet { sv_rule...
- `sv_sheet_parse` (function) `src/svg_render.c:401` `static void sv_sheet_parse(sv_sheet *sh, const char *s, size_t n)` -- } while (i < n) { char k = s[i++]; size_t st = i; while (i < n && sv_ident_ch(s[i])) ++i; if (i == st) return 0; if...
- `sv_sheet_collect` (function) `src/svg_render.c:444` `static void sv_sheet_collect(sv_sheet *sh, const char *m, size_t n)` -- for (size_t k = ps; k <= pe && sh->n < SV_MAX_RULES; ++k) { if (k == pe || s[k] == ',') { sv_rule r; if...
- `sv_has_token` (function) `src/svg_render.c:461` `static int sv_has_token(const char *l, size_t ln, const char *t, size_t tl)` -- if (m[i] != '<' || !sv_span_eq(m + i + 1, 5, "style")) continue; if (sv_ident_ch(m[i + 6])) continue;           /*...
- `sv_rule_matches` (function) `src/svg_render.c:472` `static int sv_rule_matches(const sv_rule *r, const char *name, size_t nl,
                       ...`
- `sv_apply_decls` (function) `src/svg_render.c:492` `static void sv_apply_decls(sv_ctx *ctx, const char *st, size_t sl)`
- `sv_ctx_from_attrs` (function) `src/svg_render.c:504` `static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat,
                       ...` -- Folds every presentation attribute of the current tag, then the matching rules of the SVG's own <style> (ascending...
- `sv_ctx_from_inline_root` (function) `src/svg_render.c:533` `static void sv_ctx_from_inline_root(sv_ctx *ctx, const sv_attr *at, size_t nat, const sv_sheet *sh)` -- The outer <svg> of inline markup: opacity and transform declared in its `style` belong to its CSS * box, which the...
- `sv_new_shape` (function) `src/svg_render.c:566` `static sv_shape *sv_new_shape(sv_parser *P, int kind, const sv_ctx *ctx)`
- `sv_parse_points` (function) `src/svg_render.c:592` `static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n)` -- sh->stroke_opacity = ctx->stroke_opacity; sh->fill_even_odd = ctx->fill_even_odd; sh->linecap = ctx->linecap...
- `sv_new_seg` (function) `src/svg_render.c:612` `static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh)`
- `sv_seg_move` (function) `src/svg_render.c:620` `static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y)`
- `sv_seg_line` (function) `src/svg_render.c:627` `static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y)`
- `sv_seg_cubic` (function) `src/svg_render.c:634` `static int sv_seg_cubic(sv_image *im, sv_shape *sh,
                        double x1, double y1,...`
- `sv_arc_to_cubics` (function) `src/svg_render.c:648` `static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,
                            double x0, do...` -- Endpoint-parameterised elliptical arc -> up to 4 cubic segments (F.6.5 of the SVG spec).
- `sv_flag` (function) `src/svg_render.c:726` `static int sv_flag(const char *s, size_t n, size_t *i, double *out)` -- An arc flag (SVG 1.1 path grammar): exactly one '0' or '1' character, with no separator required after it -- `a5 5 0...
- `sv_parse_path` (function) `src/svg_render.c:737` `static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n)` -- Parses path data.
- `point` (function) `src/svg_render.c:816` `* current point (SVG 8.3.6). */ int had = (prev == 'C' || prev == 'c' || prev == 'S' || prev == 's');`
- `sv_scan_attrs` (function) `src/svg_render.c:905` `static void sv_scan_attrs(const char *s, size_t n, size_t *i,
                          sv_attr *...` -- Scans the attributes of a tag whose body starts at s[*i] (just past the name). * Stops at '>' and reports whether...
- `sv_skip_subtree` (function) `src/svg_render.c:951` `static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen)` -- Skips to just past the matching close tag of `name`, honouring nesting.
- `sv_collect_text` (function) `src/svg_render.c:983` `static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap)` -- Collects the literal text of the element that just opened, up to its close tag, * into a bounded buffer.
- `sv_fit` (function) `src/svg_render.c:1001` `void sv_fit(const sv_image *img, double dw, double dh,
            double *scale, double *off_x, ...`
- `sv_parse` (function) `src/svg_render.c:1025` `sv_status sv_parse(const char *markup, size_t len, sv_image *out)`
- `sv_parse_ex` (function) `src/svg_render.c:1029` `sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)`
- `sv_viewbox` (function) `src/svg_render.c:1033` `static int sv_viewbox(const sv_attr *at, size_t nat, double v[4])`
- `sv_index_ids` (function) `src/svg_render.c:1046` `static void sv_index_ids(sv_parser *P)`
- `sv_read_tag` (function) `src/svg_render.c:1071` `static void sv_read_tag(const sv_parser *P, size_t at, sv_tag *t)`
- `sv_find` (function) `src/svg_render.c:1082` `static int sv_find(sv_parser *P, sv_span ref, size_t *at, sv_tag *t)` -- sv_attr     at[SV_MAX_ATTRS]; } sv_tag; static void sv_read_tag(const sv_parser *P, size_t at, sv_tag *t) { size_t p...
- `sv_href` (function) `src/svg_render.c:1094` `static sv_span sv_href(const sv_tag *t)`
- `sv_attr_len` (function) `src/svg_render.c:1102` `static double sv_attr_len(const sv_attr *at, size_t nat, const char *name, double dflt, double ref)` -- sv_read_tag(P, *at, t); return 1; } return 0; } static sv_span sv_href(const sv_tag *t) { size_t n = 0; const char...
- `sv_vw` (function) `src/svg_render.c:1110` `static double sv_vw(const sv_image *im)`
- `sv_vh` (function) `src/svg_render.c:1111` `static double sv_vh(const sv_image *im)`
- `sv_stop_prop` (function) `src/svg_render.c:1113` `static void sv_stop_prop(sv_stop *st, const char *n, size_t nl, const char *v, size_t vl)`
- `sv_stop_decls` (function) `src/svg_render.c:1126` `static void sv_stop_decls(sv_stop *st, const char *d, size_t dl)`
- `sv_grad_stops` (function) `src/svg_render.c:1133` `static void sv_grad_stops(const sv_parser *P, const sv_tag *t, sv_grad *g)` -- if (sv_span_eq(v, vl, "transparent")) st->opacity = 0.0; } else if (sv_span_eq(n, nl, "stop-opacity") &&...
- `sv_grad_read` (function) `src/svg_render.c:1162` `static void sv_grad_read(sv_parser *P, const sv_tag *t, sv_grad *g, int depth)` -- for (size_t k = 0; k < c.nat; ++k) sv_stop_prop(&st, c.at[k].name, c.at[k].nlen, c.at[k].val, c.at[k].vlen); for...
- `sv_grad_of` (function) `src/svg_render.c:1187` `static int sv_grad_of(sv_parser *P, sv_span ref)`
- `sv_take_clip` (function) `src/svg_render.c:1220` `static void sv_take_clip(sv_parser *P, sv_ctx *ctx, int use_depth)` -- The clip of ctx's own clip-path and mask, on top of the inherited one.
- `sv_use` (function) `src/svg_render.c:1251` `static void sv_use(sv_parser *P, const sv_tag *u, const sv_ctx *ctx, int use_depth)` -- if (!t.self_close) sv_walk(P, t.body, SV_WALK_CONTENT, (sv_span){ t.name, t.nlen }, &c, 0, use_depth + 1, &seen)...
- `sv_walk` (function) `src/svg_render.c:1263` `sv_walk(P, at, SV_WALK_ONE, (sv_span)`
- `sv_walk` (function) `src/svg_render.c:1279` `static void sv_walk(sv_parser *P, size_t i, int mode, sv_span stop, const sv_ctx *base,
         ...`
- `stack` (function) `src/svg_render.c:1286` `* be able to drive the C stack (spec 2, SV_MAX_DEPTH);`
- `sv_parse_root` (function) `src/svg_render.c:1480` `static sv_status sv_parse_root(const char *markup, size_t len, sv_image *out, int root_fill,
    ...`
- `sv_walk` (function) `src/svg_render.c:1516` `sv_walk(&P, 0, SV_WALK_ALL, (sv_span)`

## src/tab.c
Depends on: `include/gpu_proc.h`, `src/tab_internal.h`
- `tab_wflush` (function) `src/tab.c:18` `int tab_wflush(void)`
- `tab_write_full` (function) `src/tab.c:29` `int tab_write_full(int fd, const void *buf, size_t n)` -- The buffered pipe I/O of the tab protocol.
- `tab_read_full` (function) `src/tab.c:41` `int tab_read_full(int fd, void *buf, size_t n)`
- `clip_pm_ok` (function) `src/tab.c:69` `static int clip_pm_ok(int32_t v)` -- A clip-edge percentage off the wire: per-mille, bounded like CSS_PCT_MAX (a hostile * worker cannot hand the painter...
- `rad_len_ok` (function) `src/tab.c:75` `static int rad_len_ok(int32_t v, int dflt)` -- A radial-gradient length off the wire (cg_radial encoding): per-mille 0..1e6, or * -(px)-1 with px <= 100000, or...
- `parse_worker_fd` (function) `src/tab.c:85` `static int parse_worker_fd(const char *s, int *out)` -- A radial-gradient length off the wire (cg_radial encoding): per-mille 0..1e6, or * -(px)-1 with px <= 100000, or...
- `tab_parse_worker_args` (function) `src/tab.c:97` `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)`
- `tab_worker_dispatch` (function) `src/tab.c:107` `void tab_worker_dispatch(int argc, char **argv)`
- `ignore_sigpipe` (function) `src/tab.c:117` `void ignore_sigpipe(void)` -- A write to a dead child must not kill the parent with SIGPIPE.
- `tab_refresh_alive` (function) `src/tab.c:124` `void tab_refresh_alive(tab *t)`
- `read_links` (function) `src/tab.c:142` `static int read_links(int fd, pv_links *l)` -- if (r == t->pid) { if (getenv("FREEDOM_DEBUG_WORKER") != NULL) { if (WIFSIGNALED(st)) fprintf(stderr, "[worker]...
- `read_field` (function) `src/tab.c:162` `int read_field(int fd, char **out, size_t *out_len)` -- Read one length-prefixed owned field from the child, capped against * amplification. *out is NUL-terminated.
- `read_view` (function) `src/tab.c:175` `int read_view(int fd, pv_view **out)`
- `read_view_raw` (function) `src/tab.c:183` `static int read_view_raw(int fd, pv_view **out)`
- `tests` (function) `src/tab.c:258` `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...`
- `layout` (function) `src/tab.c:376` `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....`
- `column` (function) `src/tab.c:387` `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...`
- `read_console` (function) `src/tab.c:775` `int read_console(int fd, fb_buffer *out)` -- Reads the console section written by write_console into out (a zero-initialised fb_buffer).
- `write_op` (function) `src/tab.c:813` `int write_op(tab *t, uint8_t op)` -- Writes the opcode of an operation answered with a view, after OP_LAZY while the last * view-carrying reply reached...
- `send_request` (function) `src/tab.c:820` `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)` -- Writes the opcode of an operation answered with a view, after OP_LAZY while the last * view-carrying reply reached...
- `io_failure` (function) `src/tab.c:830` `tab_status io_failure(tab *t)`
- `lifeline_forked` (function) `src/tab.c:840` `static void lifeline_forked(void)` -- The lifeline (spec/tab.md, tanda 117): a pipe whose only write end is this process's, so the * kernel closes it when...
- `lifeline_open` (function) `src/tab.c:844` `static void lifeline_open(void)`
- `lifeline_hold` (function) `src/tab.c:858` `static void lifeline_hold(void)` -- Child, before exec: SIGKILL me when the lifeline's writer is gone.
- `exec_worker_child` (function) `src/tab.c:873` `static void exec_worker_child(int rfd, int wfd)` -- Child half of the fork: re-exec a fresh worker image so it inherits NONE of the parent's address space (no other...
- `spawn_worker` (function) `src/tab.c:900` `static tab_status spawn_worker(tab_spawned *sp)` -- Forks and execs one confined worker WITHOUT waiting for its handshake.
- `reap_spawned` (function) `src/tab.c:931` `static void reap_spawned(const tab_spawned *sp, int kill_it)`
- `adopt_worker` (function) `src/tab.c:940` `static tab_status adopt_worker(const tab_spawned *sp, tab **out)` -- sp->resp_r = resp[0]; sp->pid = pid; return TAB_OK; } static void reap_spawned(const tab_spawned *sp, int kill_it) {...
- `tab_prewarm` (function) `src/tab.c:962` `void tab_prewarm(void)`
- `tab_prewarmed` (function) `src/tab.c:968` `int tab_prewarmed(void)`
- `tab_prewarmed_pid` (function) `src/tab.c:975` `int tab_prewarmed_pid(void)`
- `tab_shutdown_spare` (function) `src/tab.c:982` `void tab_shutdown_spare(void)`
- `tab_open` (function) `src/tab.c:991` `tab_status tab_open(tab **out)`
- `tab_set_live_frames` (function) `src/tab.c:1014` `void tab_set_live_frames(tab *t, int on)`
- `tab_set_webgl` (function) `src/tab.c:1016` `int tab_set_webgl(tab *t, int on, const char *exe)`
- `tab_set_media_decoder` (function) `src/tab.c:1035` `void tab_set_media_decoder(tab *t, tab_media_fn fn)`
- `tab_set_mse` (function) `src/tab.c:1039` `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *))`
- `tab_set_fetcher` (function) `src/tab.c:1047` `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)`
- `tab_retire_batch` (function) `src/tab.c:1053` `void tab_retire_batch(tab *t)`
- `tab_set_async_fetcher` (function) `src/tab.c:1064` `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))`
- `tab_set_css_sink` (function) `src/tab.c:1072` `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)`
- `tab_set_op_net_budget_ms` (function) `src/tab.c:1078` `void tab_set_op_net_budget_ms(tab *t, int ms)`
- `tab_set_net_allowed` (function) `src/tab.c:1082` `void tab_set_net_allowed(tab *t, int allowed)`
- `tab_set_lazy_ticks` (function) `src/tab.c:1087` `void tab_set_lazy_ticks(tab *t, int on)`
- `tab_page_keep_view` (function) `src/tab.c:1092` `void tab_page_keep_view(tab_page *prev, tab_page *next)`
- `tab_set_css_allowed` (function) `src/tab.c:1103` `void tab_set_css_allowed(tab *t, int allowed)`
- `tab_last_subreq_stats` (function) `src/tab.c:1108` `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)`
- `tab_set_identity` (function) `src/tab.c:1113` `void tab_set_identity(tab *t, const char *serialized)`
- `tab_set_has_opener` (function) `src/tab.c:1121` `void tab_set_has_opener(tab *t, int on)`
- `tab_set_frame_id` (function) `src/tab.c:1125` `void tab_set_frame_id(tab *t, int id)`
- `tab_set_frame_names` (function) `src/tab.c:1130` `void tab_set_frame_names(tab *t, const char *names)`
- `tab_set_viewport_w` (function) `src/tab.c:1136` `void tab_set_viewport_w(tab *t, int px)`
- `tab_set_viewport` (function) `src/tab.c:1141` `void tab_set_viewport(tab *t, int w, int h)`
- `tab_set_extensions` (function) `src/tab.c:1145` `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len)`
- `tab_set_cookies` (function) `src/tab.c:1156` `void tab_set_cookies(tab *t, const char *cookies)`
- `tab_subreq_permitted` (function) `src/tab.c:1162` `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)`
- `tab_report_response_headers` (function) `src/tab.c:1176` `void tab_report_response_headers(const char *lines)`
- `tab_report_final_url` (function) `src/tab.c:1190` `void tab_report_final_url(const char *url)`
- `tab_take_final_url` (function) `src/tab.c:1195` `char *tab_take_final_url(void)`
- `tab_inflight_request_headers` (function) `src/tab.c:1201` `const char *tab_inflight_request_headers(void)`
- `tab_write_reply` (function) `src/tab.c:1207` `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,
                 ...` -- Writes one reply [status:int32][body_len][body][ctype_len][ctype][hdr_len][hdrs][ms:int32] on req_fd * (the worker...
- `fn` (function) `src/tab.c:1244` `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);`
- `tab_fetch_one` (function) `src/tab.c:1253` `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, siz...`
- `tab_read_subreq_fields` (function) `src/tab.c:1261` `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,
        ...` -- g_inflight_active = 0; *out_hdrs = g_inflight_resp;      /* ownership moves to the caller g_inflight_resp = NULL...
- `tab_op_budget_us` (function) `src/tab.c:1272` `int64_t tab_op_budget_us(const tab *t)`
- `tab_note_css_served` (function) `src/tab.c:1276` `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,
 ...`
- `tab_serve_subreq` (function) `src/tab.c:1292` `int tab_serve_subreq(tab *t, int net_granted, int css_granted)` -- Handles one TAG_SUBREQ frame on the response pipe: reads the worker's subresource request, gates it on the grants...
- `tab_net_fn_free` (function) `src/tab.c:1321` `void tab_net_fn_free(void *p)`
- `tab_batch_fill` (function) `src/tab.c:1328` `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,
     ...`

## src/tab_child.c
Depends on: `include/gl_wire.h`, `include/js_webauthn.h`, `src/tab_internal.h`
- `child_cq_width` (function) `src/tab_child.c:17` `static int child_cq_width(void *ctx, dom_node_id node)` -- pv_cq_src.width: the element's laid-out border-box width from the last geometry * table the parent sent, or -1 (no...
- `child_cq` (function) `src/tab_child.c:31` `pv_cq_src *child_cq(child_state *cs)`
- `child_sheets` (function) `src/tab_child.c:57` `shc_cache *child_sheets(child_state *cs)`
- `child_state_now` (function) `src/tab_child.c:63` `static cch_state *child_state_now(child_state *cs)` -- if (w != cs->cq.used[i]) { cs->view_gen_ok = 0; ++cs->cq_rederives; return; } } } shc_cache...
- `child_state_serial` (function) `src/tab_child.c:67` `static unsigned child_state_serial(child_state *cs)`
- `child_state_drawn` (function) `src/tab_child.c:72` `void child_state_drawn(child_state *cs, double ms)`
- `child_state_stale` (function) `src/tab_child.c:78` `int child_state_stale(child_state *cs)`
- `child_pointer_state` (function) `src/tab_child.c:86` `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last)`
- `child_reset_page` (function) `src/tab_child.c:103` `void child_reset_page(child_state *cs)`
- `sig_mix` (function) `src/tab_child.c:140` `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)`
- `computed_signature` (function) `src/tab_child.c:148` `static uint64_t computed_signature(dom_index *idx)` -- What the retained cascade depends on: every <style> text plus the attributes of <html>/<body> (class/data-* theme...
- `child_computed_style` (function) `src/tab_child.c:191` `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,
                         ...` -- Element h's style from the page's CURRENT cascade (spec/js_computed_style.md).
- `net_reply_free` (function) `src/tab_child.c:269` `static void net_reply_free(net_reply *r)`
- `child_write_subreq` (function) `src/tab_child.c:272` `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url,
...` -- st.display = CSS_DISP_NONE; size_t tl = 0; const char *tag = dom_tag_name(cs->idx, h, &tl); char tagbuf[32]; if (tag...
- `child_read_reply` (function) `src/tab_child.c:297` `static int child_read_reply(child_state *cs, net_reply *out)` -- if (tab_write_full(cs->wfd, &tag, 1) != 0 || tab_write_full(cs->wfd, &mlen, sizeof mlen) != 0 || (mlen != 0 &&...
- `child_fetch` (function) `src/tab_child.c:325` `int child_fetch(void *vctx, const char *method, const char *url,
                       const cha...`
- `fd_read_io` (function) `src/tab_child.c:340` `static int fd_read_io(void *c, void *buf, size_t n)`
- `fd_write_io` (function) `src/tab_child.c:341` `int fd_write_io(void *c, void *buf, size_t n)`
- `child_media_frames` (function) `src/tab_child.c:346` `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)` -- jm_frames_fn: the media bytes go to the trusted parent, which decodes them in the isolated decoder process; the...
- `child_mse` (function) `src/tab_child.c:360` `int child_mse(void *vctx, const mw_req *q, mw_rep *rep)` -- int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out) { child_state *cs = (child_state...
- `child_fetch_async` (function) `src/tab_child.c:394` `static int child_fetch_async(void *vctx, const char *method, const char *url,
                   ...` -- uint32_t st = 0; size_t rl = 0; if (tab_read_full(cs->rfd, &st, sizeof st) != 0 || tab_read_full(cs->rfd, &rl...
- `child_net_drain` (function) `src/tab_child.c:410` `void child_net_drain(child_state *cs, int settle_ms)` -- Delivers the deferred replies that arrive within settle_ms (all rounds share it; 0 = only * what is already finished).
- `child_start_parser_async` (function) `src/tab_child.c:456` `int child_start_parser_async(child_state *cs, const char *src)` -- Hands a parser-inserted <script async src> to the page's dynamic-script loader (js_dom_ext __startParserAsync).
- `prof_now_ms` (function) `src/tab_child.c:491` `double prof_now_ms(void)` -- } } memcpy(code + w, post, sizeof post - 1); w += sizeof post - 1; js_result r; memset(&r, 0, sizeof r); int ok =...
- `prof_on` (function) `src/tab_child.c:496` `int prof_on(void)`
- `prof_lap` (function) `src/tab_child.c:501` `void prof_lap(const char *what, double *t0)`
- `run_js` (function) `src/tab_child.c:512` `* regardless of run_js (a no-JS load simply never records a request). */
/* Installs the page-ind...`
- `child_load` (function) `src/tab_child.c:539` `int child_load(child_state *cs, const char *html, size_t len, int run_js,
                      i...`
- `buffer` (function) `src/tab_child.c:608` `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...`
- `write_field` (function) `src/tab_child.c:647` `static int write_field(int fd, const char *s)` -- Writes one length-prefixed string field (the write mirror of read_field): a size_t * length then the bytes, with...
- `write_links` (function) `src/tab_child.c:654` `static int write_links(int wfd, const pv_links *l)`
- `write_view` (function) `src/tab_child.c:666` `int write_view(int wfd, const pv_view *v)`
- `write_view_raw` (function) `src/tab_child.c:678` `static int write_view_raw(int wfd, const pv_view *v)`
- `FB_MAX_FILE_BYTES` (function) `src/tab_child.c:1138` `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify
 * the stream. ...`
- `budget_remaining_ms` (function) `src/tab_child.c:1168` `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)` -- Milliseconds of `budget_ms` still left since `start` (CLOCK_MONOTONIC), 0 if spent. * Used to share one page-wide JS...
- `ctype_is_javascript` (function) `src/tab_child.c:1182` `int ctype_is_javascript(const char *ctype)` -- Content-Type gate for an external script's response (anti type-confusion, fail closed for real content types)...
- `ctype_is_css` (function) `src/tab_child.c:1191` `int ctype_is_css(const char *ctype)` -- Content-Type gate for an external stylesheet (Hito 27), same shape as the script gate: a missing/empty type is...
- `log_external_skip` (function) `src/tab_child.c:1199` `void log_external_skip(fb_buffer *log, const char *kind, const char *why,
                       ...` -- Freebug note about an external subresource (script/stylesheet) that was not used (skipped or refused).
- `run` (function) `src/tab_child.c:1212` `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).
 * Call after every ...`

## src/tab_child_css.c
Depends on: `include/data_url.h`, `include/js_adopt.h`, `include/js_link.h`, `include/json_lite.h`, `include/link_sheets.h`, `include/req_meta.h`, `src/tab_internal.h`
- `css_text_put` (function) `src/tab_child_css.c:16` `static int css_text_put(css_text *t, const char *s, size_t n)`
- `css_text_emit` (function) `src/tab_child_css.c:33` `static int css_text_emit(void *ctx, const char *s, size_t n)`
- `css_text_wrap` (function) `src/tab_child_css.c:79` `static int css_text_wrap(css_text *t, const ci_import *cond)` -- Replaces t with "<open>t\n<close>" for cond's layer/supports/media wrapper.
- `sheet_expand` (function) `src/tab_child_css.c:108` `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,
       ...` -- Writes into out the sheet's @import tree (spec/css_import.md) -- each imported sheet fetched like a <link>, expanded...
- `extern_append` (function) `src/tab_child_css.c:158` `static void extern_append(child_state *cs, const css_text *t, const char *src, int raw)` -- Appends t to the external CSS.
- `extern_css_append` (function) `src/tab_child_css.c:174` `static void extern_css_append(child_state *cs, const css_text *t, const char *src)`
- `sheet_text` (function) `src/tab_child_css.c:179` `static int sheet_text(child_state *cs, const char *url, const char *body, size_t blen, css_text *...` -- if (grown == NULL) return; cs->extern_css = grown; memcpy(cs->extern_css + cs->extern_css_len, t->p, t->n); if...
- `ext_css_first` (function) `src/tab_child_css.c:191` `static void ext_css_first(child_state *cs)` -- cs->extern_css = the applied <link> sheets in tree order, each under its media condition, then * the @import trees...
- `adopted_last` (function) `src/tab_child_css.c:201` `static void adopted_last(child_state *cs)` -- cs->extern_css = the applied <link> sheets in tree order, each under its media condition, then * the @import trees...
- `child_ext_css_compose` (function) `src/tab_child_css.c:223` `void child_ext_css_compose(child_state *cs)`
- `links_compose` (function) `src/tab_child_css.c:231` `static void links_compose(child_state *cs)`
- `links_scan` (function) `src/tab_child_css.c:262` `static int links_scan(child_state *cs)` -- extern_css_append(cs, &t, e->url); else log_external_skip(&cs->log, "stylesheet", "dropped (over budget or...
- `inline_imports_fetch` (function) `src/tab_child_css.c:295` `static void inline_imports_fetch(child_state *cs)` -- The @import trees of the document's inline <style> sheets (their own text is read from the DOM * by page_view).
- `window` (function) `src/tab_child_css.c:323` `* the net window (cs->net_active). */
void child_fetch_stylesheets(child_state *cs)`
- `child_links_free` (function) `src/tab_child_css.c:343` `void child_links_free(child_state *cs)`
- `link_accept` (function) `src/tab_child_css.c:351` `static int link_accept(child_state *cs, uint32_t id, const char *body, size_t len)` -- } inline_imports_fetch(cs); links_compose(cs); cs->links_gen = dom_mutation_count(cs->idx); } void...
- `link_reply` (function) `src/tab_child_css.c:366` `static int link_reply(void *vctx, uint32_t id, int status, const char *ctype,
                   ...` -- const lks_entry *e = NULL; for (size_t i = 0; i < lks_count(cs->links) && e == NULL; ++i) if (lks_at(cs->links...
- `child_links_install` (function) `src/tab_child_css.c:378` `int child_links_install(child_state *cs)`
- `child_links_sync` (function) `src/tab_child_css.c:384` `void child_links_sync(child_state *cs)` -- Follows what scripts did to the page's <link> elements: new sheets are requested, removed, * disabled or re-targeted...
- `child_user_css` (function) `src/tab_child_css.c:406` `int child_user_css(child_state *cs, const char *data, size_t len)`
- `child_js_flush` (function) `src/tab_child_css.c:429` `void child_js_flush(child_state *cs)`

## src/tab_child_ev.c
Depends on: `include/webcrypto.h`, `src/tab_internal.h`
- `write_ws` (function) `src/tab_child_ev.c:18` `int write_ws(int wfd, child_state *cs)` -- Writes the WebSocket block of a response: [n:int32] then per op * [kind:int32][id:int32][len][bytes] (spec/js_dom.md...
- `write_storage` (function) `src/tab_child_ev.c:45` `int write_storage(int wfd, child_state *cs)` -- } for (size_t i = 0; i < nx && rc == 0; ++i) { int32_t k = TAB_WS_EXT_MSG, id = (int32_t)xm[i].ext; size_t len =...
- `write_opens` (function) `src/tab_child_ev.c:59` `int write_opens(int wfd, child_state *cs)` -- int write_storage(int wfd, child_state *cs) { char *blob = NULL; size_t len = 0; int32_t dirty = (cs->js != NULL &&...
- `child_next_timer_ms` (function) `src/tab_child_ev.c:71` `int32_t child_next_timer_ms(child_state *cs)` -- Smallest pending JS timer delay (__nextTimerMs), or -1 when JS is absent, the * eval fails, or nothing is pending.
- `child_handle_mutation` (function) `src/tab_child_ev.c:82` `static void child_handle_mutation(int wfd, child_state *cs, int is_tick,
                        ...`
- `child_reply_after_event` (function) `src/tab_child_ev.c:92` `static void child_reply_after_event(int wfd, child_state *cs, int default_action)` -- default_action: 0 cancelled, nonzero proceeds; 2 (a host key) = taken by a focused text control, * reported as...
- `child_handle_mutation_ex` (function) `src/tab_child_ev.c:99` `static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,
                     ...` -- cs->op_lazy (the parent said OP_LAZY): when the tree still has the mutation count the last derived * view was built...
- `here` (function) `src/tab_child_ev.c:140` `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...`
- `tab_write_full` (function) `src/tab_child_ev.c:202` `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`
- `child_handle_click` (function) `src/tab_child_ev.c:222` `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)`
- `navigation` (function) `src/tab_child_ev.c:228` `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written
 * befo...`
- `child_handle_event` (function) `src/tab_child_ev.c:270` `static void child_handle_event(int wfd, child_state *cs)`
- `child_handle_mouse` (function) `src/tab_child_ev.c:316` `static void child_handle_mouse(int wfd, child_state *cs)` -- Handles a mouse DOM event (OP_MOUSE).
- `geom_parent` (function) `src/tab_child_ev.c:349` `static dom_node_id geom_parent(void *ctx, dom_node_id n)`
- `child_handle_geom` (function) `src/tab_child_ev.c:357` `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)` -- OP_GEOM (spec/js_geom.md): installs the parent's laid-out geometry into the page's JS, aggregated into ancestors...
- `child_handle_submit` (function) `src/tab_child_ev.c:384` `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)` -- Fires a submit event on the form enclosing node_id.
- `child_handle_eval` (function) `src/tab_child_ev.c:417` `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)` -- Response: [ok:int32][is_exception:int32][value_len][value]. ok==0 means a worker-level failure (no page loaded); a...
- `child_attach_canvases` (function) `src/tab_child_ev.c:459` `void child_attach_canvases(js_context *js, pv_view *v)` -- Response: [ok:int32] then, when ok, [w:u32][h:u32][stride:u32][len:size_t][data].
- `child_handle_decode_image` (function) `src/tab_child_ev.c:472` `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)`
- `child_handle_decode_image_data` (function) `src/tab_child_ev.c:499` `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)` -- data: URI images: the parent only checked the URI's shape (du_shape_ok, no interpretation); decoding the hostile...
- `gen_session_key` (function) `src/tab_child_ev.c:519` `static uint64_t gen_session_key(void)`
- `tab_worker_run` (function) `src/tab_child_ev.c:539` `void tab_worker_run(int rfd, int wfd)` -- The confined request loop.
- `EPIPE` (function) `src/tab_child_ev.c:541` `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();`
- `tzset` (function) `src/tab_child_ev.c:557` `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);`
- `depth` (function) `src/tab_child_ev.c:573` `* defense in depth (seccomp already excludes open/socket/exec);`
- `jx_port_deliver` (function) `src/tab_child_ev.c:642` `&& jx_port_deliver(cs.xport, (uint16_t)wid, wdata, wlen) == 0
                    && wlen > 2 && ...`

## src/tab_child_js.c
Depends on: `include/data_url.h`, `include/js_webgl.h`, `src/tab_internal.h`
- `tab_url_resolve` (function) `src/tab_child_js.c:15` `int tab_url_resolve(void *ctx, const char *base, const char *ref,
                    char *out, ...`
- `tab_mod_resolve` (function) `src/tab_child_js.c:29` `static int tab_mod_resolve(void *host, const char *base, const char *spec,
                      ...` -- Resolves a module specifier against the importing module's URL.
- `tab_mod_fetch` (function) `src/tab_child_js.c:59` `static char *tab_mod_fetch(void *host, const char *url, size_t *len)` -- Loads a module's source through the trusted parent (TAG_SUBREQ: the full network policy applies), only inside a...
- `write_history` (function) `src/tab_child_js.c:81` `int write_history(int wfd, child_state *cs)` -- Writes the history block of a response: [len][ops "K url\n"...][go:int32] * (spec/js_dom.md 7e).
- `autofocus_node` (function) `src/tab_child_js.c:110` `static dom_node_id autofocus_node(const dom_index *idx)` -- void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom) { top = 0.0; bottom = 0.0...
- `write_scroll` (function) `src/tab_child_js.c:128` `int write_scroll(int wfd, child_state *cs)` -- The page's pending scroll request (spec/scroll_req.md): [SRQ_WIRE_N x int32] then, for SRQ_ELEMENT, the target's...
- `child_prescript_view` (function) `src/tab_child_js.c:178` `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,
             ...` -- The pre-script view, rebuilt on demand.
- `child_send_preview` (function) `src/tab_child_js.c:210` `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)` -- } free(texts); free(lens); } hp_free_scripts(scripts, nscripts); pv_view *view = NULL; if (pv_build_cq(doc, run_js...
- `child_ext_decode` (function) `src/tab_child_js.c:232` `wx_item *child_ext_decode(child_state *cs, size_t *n)`
- `child_ext_run` (function) `src/tab_child_js.c:262` `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at)`
- `child_handle_load` (function) `src/tab_child_js.c:299` `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,
                  ...`
- `does` (function) `src/tab_child_js.c:403` `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js, net);`
- `libraries` (function) `src/tab_child_js.c:434` `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...`
- `buffer` (function) `src/tab_child_js.c:504` `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...`
- `WHERE` (function) `src/tab_child_js.c:626` `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...`
- `content` (function) `src/tab_child_js.c:706` `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...`
- `page` (function) `src/tab_child_js.c:714` `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...`
- `once` (function) `src/tab_child_js.c:772` `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);`
- `swap` (function) `src/tab_child_js.c:781` `* display:none hiding an element via class swap (CSS, not
     * DOM removal). */
    if (ok && v...`
- `tab_write_full` (function) `src/tab_child_js.c:802` `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd...`

## src/tab_internal.h
Depends on: `include/anchor.h`, `include/anti_fp.h`, `include/box_tree.h`, `include/css.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_gradient.h`, `include/css_import.h`, `include/data_url.h`, `include/dom.h`, `include/flex_layout.h`, `include/freebug.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/identity.h`, `include/image_decode.h`, `include/import_map.h`, `include/js_canvas.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_ext.h`, `include/js_media.h`, `include/js_mse.h`, `include/js_named.h`, `include/js_native.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/js_trusted.h`, `include/js_wasm.h`, `include/link_nav.h`, `include/link_sheets.h`, `include/media_frames.h`, `include/os_sandbox.h`, `include/page_view.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/sheet_cache.h`, `include/subreq_batch.h`, `include/svg_raster.h`, `include/tab.h`, `include/url.h`, `include/util.h`, `include/wamr_glue.h`, `include/web_storage.h`, `include/webext.h`
Imported by: `src/tab.c`, `src/tab_child.c`, `src/tab_child_css.c`, `src/tab_child_ev.c`, `src/tab_child_js.c`, `src/tab_parent.c`
- `unchanged` (function) `src/tab_internal.h:248` `* is unchanged (spec/sheet_cache.md);`
- `load` (function) `src/tab_internal.h:315` `* subresource requests this load (set per page: host in allow.conf AND js.conf);`
- `tab_wflush` (function) `src/tab_internal.h:400` `int tab_wflush(void);`
- `tab_write_full` (function) `src/tab_internal.h:401` `int tab_write_full(int fd, const void *buf, size_t n);`
- `tab_read_full` (function) `src/tab_internal.h:402` `int tab_read_full(int fd, void *buf, size_t n);`
- `child_cq` (function) `src/tab_internal.h:404` `pv_cq_src *child_cq(child_state *cs);`
- `child_cq_geometry_changed` (function) `src/tab_internal.h:405` `void child_cq_geometry_changed(child_state *cs);`
- `child_sheets` (function) `src/tab_internal.h:406` `shc_cache *child_sheets(child_state *cs);`
- `child_state_drawn` (function) `src/tab_internal.h:408` `void child_state_drawn(child_state *cs, double ms);` -- #define TAB_CANCEL_POLL_MS 100 /* --- functions and data one unit provides to another --- extern _Thread_local...
- `child_state_stale` (function) `src/tab_internal.h:410` `int child_state_stale(child_state *cs);` -- /* --- functions and data one unit provides to another --- extern _Thread_local tab_iobuf tl_rbuf; extern...
- `child_pointer_state` (function) `src/tab_internal.h:412` `void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last);` -- extern _Thread_local tab_iobuf tl_rbuf; extern _Thread_local tab_iobuf tl_wbuf; int tab_wflush(void); int...
- `child_reset_page` (function) `src/tab_internal.h:413` `void child_reset_page(child_state *cs);`
- `child_computed_style` (function) `src/tab_internal.h:414` `int child_computed_style(child_state *cs, dom_node_id h, css_style *st, double *font_px, int *inherited, int *item);`
- `child_computed` (function) `src/tab_internal.h:416` `int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);`
- `child_fetch` (function) `src/tab_internal.h:417` `int child_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, const char...`
- `fd_write_io` (function) `src/tab_internal.h:421` `int fd_write_io(void *c, void *buf, size_t n);`
- `child_media_frames` (function) `src/tab_internal.h:422` `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);`
- `child_mse` (function) `src/tab_internal.h:423` `int child_mse(void *vctx, const mw_req *q, mw_rep *rep);`
- `child_gl_exec` (function) `src/tab_internal.h:424` `int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);`
- `child_net_drain` (function) `src/tab_internal.h:425` `void child_net_drain(child_state *cs, int settle_ms);`
- `child_start_parser_async` (function) `src/tab_internal.h:426` `int child_start_parser_async(child_state *cs, const char *src);`
- `prof_now_ms` (function) `src/tab_internal.h:427` `double prof_now_ms(void);`
- `prof_on` (function) `src/tab_internal.h:428` `int prof_on(void);`
- `prof_lap` (function) `src/tab_internal.h:429` `void prof_lap(const char *what, double *t0);`
- `child_prepare_js` (function) `src/tab_internal.h:430` `void child_prepare_js(child_state *cs);`
- `child_load` (function) `src/tab_internal.h:431` `int child_load(child_state *cs, const char *html, size_t len, int run_js, int net_allowed, const char *page_url);`
- `write_view` (function) `src/tab_internal.h:433` `int write_view(int wfd, const pv_view *v);`
- `write_console` (function) `src/tab_internal.h:434` `int write_console(int wfd, const fb_buffer *log);`
- `budget_remaining_ms` (function) `src/tab_internal.h:435` `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);`
- `ctype_is_javascript` (function) `src/tab_internal.h:436` `int ctype_is_javascript(const char *ctype);`
- `ctype_is_css` (function) `src/tab_internal.h:437` `int ctype_is_css(const char *ctype);`
- `tab_url_resolve` (function) `src/tab_internal.h:440` `int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);` -- Plain URL resolution of ref against base (https, or a local file confined to its document's * directory). ctx is...
- `child_fetch_stylesheets` (function) `src/tab_internal.h:441` `void child_fetch_stylesheets(child_state *cs);`
- `child_links_install` (function) `src/tab_internal.h:442` `int child_links_install(child_state *cs);`
- `child_links_sync` (function) `src/tab_internal.h:443` `void child_links_sync(child_state *cs);`
- `child_links_free` (function) `src/tab_internal.h:444` `void child_links_free(child_state *cs);`
- `fetched` (function) `src/tab_internal.h:447` `* load whose author sheets are not fetched (with them, every links compose includes it). */ void...`
- `child_js_flush` (function) `src/tab_internal.h:451` `void child_js_flush(child_state *cs);` -- Flushes custom elements and shadow scoping, then takes the page's adopted sheets: a change * recomposes the sheet...
- `child_user_css` (function) `src/tab_internal.h:454` `int child_user_css(child_state *cs, const char *data, size_t len);` -- An extension's user-origin CSS from the parent ("e\t0\t{"css":2,...}"): kept for this page and * composed.
- `child_ext_decode` (function) `src/tab_internal.h:458` `wx_item *child_ext_decode(child_state *cs, size_t *n);` -- Decodes this load's bundle and keeps its sheets in cs->ext_css.
- `child_ext_run` (function) `src/tab_internal.h:461` `void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);` -- Decodes this load's bundle and keeps its sheets in cs->ext_css.
- `log_external_skip` (function) `src/tab_internal.h:462` `void log_external_skip(fb_buffer *log, const char *kind, const char *why, const char *src);`
- `inject_video_into_view` (function) `src/tab_internal.h:464` `void inject_video_into_view(child_state *cs, pv_view **vp);`
- `data_script` (function) `src/tab_internal.h:465` `char *data_script(const char *url, size_t *len);`
- `write_history` (function) `src/tab_internal.h:466` `int write_history(int wfd, child_state *cs);`
- `child_scroll_margins` (function) `src/tab_internal.h:467` `void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);`
- `write_scroll` (function) `src/tab_internal.h:468` `int write_scroll(int wfd, child_state *cs);`
- `child_handle_load` (function) `src/tab_internal.h:469` `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int...`
- `write_ws` (function) `src/tab_internal.h:473` `int write_ws(int wfd, child_state *cs);`
- `write_storage` (function) `src/tab_internal.h:474` `int write_storage(int wfd, child_state *cs);`
- `write_opens` (function) `src/tab_internal.h:475` `int write_opens(int wfd, child_state *cs);`
- `child_next_timer_ms` (function) `src/tab_internal.h:476` `int32_t child_next_timer_ms(child_state *cs);`
- `child_attach_canvases` (function) `src/tab_internal.h:477` `void child_attach_canvases(js_context *js, pv_view *v);`
- `tab_worker_run` (function) `src/tab_internal.h:478` `void tab_worker_run(int rfd, int wfd);`
- `ignore_sigpipe` (function) `src/tab_internal.h:479` `void ignore_sigpipe(void);`
- `tab_refresh_alive` (function) `src/tab_internal.h:480` `void tab_refresh_alive(tab *t);`
- `read_field` (function) `src/tab_internal.h:481` `int read_field(int fd, char **out, size_t *out_len);`
- `read_view` (function) `src/tab_internal.h:482` `int read_view(int fd, pv_view **out);`
- `read_console` (function) `src/tab_internal.h:483` `int read_console(int fd, fb_buffer *out);`
- `write_op` (function) `src/tab_internal.h:484` `int write_op(tab *t, uint8_t op);`
- `tab_retire_batch` (function) `src/tab_internal.h:487` `void tab_retire_batch(tab *t);`
- `tab_subreq_permitted` (function) `src/tab_internal.h:488` `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);`
- `tab_write_reply` (function) `src/tab_internal.h:489` `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen, const char *rctype, const char...`
- `tab_fetch_with` (function) `src/tab_internal.h:491` `int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url, const char *body...`
- `tab_fetch_one` (function) `src/tab_internal.h:494` `int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen, const...`
- `tab_read_subreq_fields` (function) `src/tab_internal.h:497` `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen, char **rawh, size_t *hlen);`
- `tab_op_budget_us` (function) `src/tab_internal.h:499` `int64_t tab_op_budget_us(const tab *t);`
- `tab_serve_subreq` (function) `src/tab_internal.h:500` `int tab_serve_subreq(tab *t, int net_granted, int css_granted);`
- `tab_net_fn_free` (function) `src/tab_internal.h:501` `void tab_net_fn_free(void *p);`
- `tab_batch_fill` (function) `src/tab_internal.h:502` `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs, sqb_res *out);`

## src/tab_parent.c
Depends on: `include/gl_wire.h`, `include/gpu_proc.h`, `src/tab_internal.h`
- `tab_async_join` (function) `src/tab_parent.c:21` `static void tab_async_join(tab *t);`
- `tab_batch_run_stable` (function) `src/tab_parent.c:28` `static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out)`
- `tab_batch_run` (function) `src/tab_parent.c:36` `static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out)`
- `tab_batch` (function) `src/tab_parent.c:46` `static sqb *tab_batch(tab *t)` -- The batch, created on first use: with a stable fetcher it owns a copy of the pair and its * requests may be...
- `tab_submit_async` (function) `src/tab_parent.c:69` `static int tab_submit_async(tab *t, int net_granted, int css_granted)` -- TAG_SUBREQ_ASYNC: reads and gates the frame like tab_serve_subreq, then starts the fetch on a batch thread and goes...
- `tab_serve_netwait` (function) `src/tab_parent.c:95` `static int tab_serve_netwait(tab *t)` -- TAG_NETWAIT [wait_ms:uint32]: waits up to wait_ms (everything, without a stable fetcher) and writes [k:uint32] plus...
- `tab_serve_media` (function) `src/tab_parent.c:126` `static int tab_serve_media(tab *t, int net_granted)` -- TAG_MEDIA: decodes the worker's media bytes only on a load the parent granted network to and * with a decoder...
- `tab_serve_gl` (function) `src/tab_parent.c:148` `static int tab_serve_gl(tab *t, int net_granted)` -- TAG_GL: a WebGL command stream, run in this tab's GPU process only on a load the parent granted network to...
- `fd_read_io` (function) `src/tab_parent.c:174` `static int fd_read_io(void *c, void *buf, size_t n)`
- `tab_serve_mse` (function) `src/tab_parent.c:177` `static int tab_serve_mse(tab *t, int net_granted)` -- if (t->in_op) t->op_net_us += (int64_t)(f1.tv_sec - f0.tv_sec) * 1000000 + (f1.tv_nsec - f0.tv_nsec) / 1000; } }...
- `tab_take_preview` (function) `src/tab_parent.c:188` `static int tab_take_preview(tab *t)`
- `tab_serve_tag` (function) `src/tab_parent.c:203` `static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted)` -- Serves the frame kinds the worker may send while it runs: 1 = served, 0 = not a subrequest * tag, -1 = pipe/protocol...
- `tab_batch_discard` (function) `src/tab_parent.c:215` `static void tab_batch_discard(tab *t)` -- Serves the frame kinds the worker may send while it runs: 1 = served, 0 = not a subrequest * tag, -1 = pipe/protocol...
- `hist_ops_free` (function) `src/tab_parent.c:223` `static void hist_ops_free(tab_hist_op *ops, size_t n)`
- `is_activation_event` (function) `src/tab_parent.c:288` `static int is_activation_event(const char *type)` -- HTML 6.4.2 activation-triggering input events: only these let a page open a * window.
- `open_urls_free` (function) `src/tab_parent.c:297` `static void open_urls_free(char **u, size_t n)`
- `read_opens` (function) `src/tab_parent.c:308` `static tab_status read_opens(tab *t, const char *page_url, int gesture,
                         ...` -- Reads the window.open block (see write_opens): "token\turl" lines.
- `ws_ops_free` (function) `src/tab_parent.c:354` `static void ws_ops_free(tab_ws_op *ops, size_t n)`
- `read_ws` (function) `src/tab_parent.c:363` `static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout)` -- Reads the WebSocket block (see write_ws), bounded by JT_WS_MAX_OPS ops and JT_WS_MAX_BYTES of payload for the page...
- `read_scroll` (function) `src/tab_parent.c:431` `static tab_status read_scroll(tab *t, tab_page *out)` -- Reads the scroll block of a response (see write_scroll) into out->scroll / out->scroll_handles.
- `gate_js_nav` (function) `src/tab_parent.c:461` `static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
       ...` -- Gates a raw JS navigation request against the page URL in the trusted parent (Zero Trust: a compromised worker...
- `tab_load` (function) `src/tab_parent.c:483` `tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out)`
- `tab_set_preview` (function) `src/tab_parent.c:487` `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx)`
- `tab_set_cancel` (function) `src/tab_parent.c:493` `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx)`
- `wait_reply` (function) `src/tab_parent.c:498` `static int wait_reply(tab *t)`
- `tab_load_ex` (function) `src/tab_parent.c:510` `tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out)`
- `tab_load_full` (function) `src/tab_parent.c:514` `tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
            ...`
- `tab_click` (function) `src/tab_parent.c:740` `tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out)`
- `do_click_at` (function) `src/tab_parent.c:744` `static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *...`
- `tab_click_at` (function) `src/tab_parent.c:759` `tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out)`
- `tab_tick` (function) `src/tab_parent.c:764` `tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out)`
- `do_submit` (function) `src/tab_parent.c:774` `static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented)` -- Dispatches a submit event on the form enclosing node_id.
- `tab_submit` (function) `src/tab_parent.c:802` `tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented)`
- `tab_dispatch_event` (function) `src/tab_parent.c:850` `tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const ch...`
- `tab_dispatch_mouse` (function) `src/tab_parent.c:894` `tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const ch...`
- `tab_read_view` (function) `src/tab_parent.c:904` `tab_status tab_read_view(tab *t, tab_page *out)` -- Reads the TAG_RESULT + TAG_VIEW response into *out (titles + view + console). * Used by tab_mutation_request...
- `tab_await_result` (function) `src/tab_parent.c:908` `static tab_status tab_await_result(tab *t)`
- `tab_await_result_inner` (function) `src/tab_parent.c:916` `static tab_status tab_await_result_inner(tab *t)`
- `tab_read_view_ex` (function) `src/tab_parent.c:925` `static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture)`
- `tab_eval` (function) `src/tab_parent.c:1047` `tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out)`
- `tab_decode_image_op` (function) `src/tab_parent.c:1088` `static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,
        ...` -- Shared by tab_decode_image and tab_decode_image_data_url: sends `bytes` under opcode `op` and parses the...
- `tab_decode_image` (function) `src/tab_parent.c:1135` `tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out)`
- `tab_decode_image_data_url` (function) `src/tab_parent.c:1142` `tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out)`
- `tab_alive` (function) `src/tab_parent.c:1156` `int tab_alive(const tab *t)`
- `tab_child_pid` (function) `src/tab_parent.c:1162` `pid_t tab_child_pid(const tab *t)`
- `tab_close` (function) `src/tab_parent.c:1166` `void tab_close(tab *t)`
- `dispose_main` (function) `src/tab_parent.c:1189` `static void *dispose_main(void *arg)`
- `tab_dispose` (function) `src/tab_parent.c:1191` `void tab_dispose(tab *t)`
- `tab_page_free` (function) `src/tab_parent.c:1199` `void tab_page_free(tab_page *p)`
- `tab_eval_result_free` (function) `src/tab_parent.c:1235` `void tab_eval_result_free(tab_eval_result *r)`
- `tab_image_free` (function) `src/tab_parent.c:1244` `void tab_image_free(tab_image *img)`
- `tab_geometry_send` (function) `src/tab_parent.c:1256` `static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words)` -- Writes one encoded geometry table and waits for its acknowledgement (serving any network the * observer callbacks it...
- `tab_write_full` (function) `src/tab_parent.c:1261` `&& tab_write_full(t->req_fd, &words, sizeof words) == 0 && tab_write_full(t->req_fd, buf, words * sizeof *buf) == 0);`
- `geometry_encode` (function) `src/tab_parent.c:1274` `static int32_t *geometry_encode(const jg_table *g, size_t *words_out)`
- `tab_set_geometry` (function) `src/tab_parent.c:1284` `tab_status tab_set_geometry(tab *t, const jg_table *g)`
- `job_discard` (function) `src/tab_parent.c:1298` `static void job_discard(tab *t)`
- `tab_async_sync` (function) `src/tab_parent.c:1311` `static void tab_async_sync(tab *t)` -- Waits for a running job and DISCARDS its result: any other worker call is about to change * the page, so the...
- `deliver_input` (function) `src/tab_parent.c:1333` `static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out)` -- One queued event, on the job's thread.
- `job_main` (function) `src/tab_parent.c:1351` `static void *job_main(void *arg)`
- `tab_async_fd` (function) `src/tab_parent.c:1370` `int tab_async_fd(tab *t)`
- `tab_async_busy` (function) `src/tab_parent.c:1379` `int tab_async_busy(const tab *t)`
- `tab_async_done` (function) `src/tab_parent.c:1383` `int tab_async_done(const tab *t)`
- `job_start` (function) `src/tab_parent.c:1390` `static tab_status job_start(tab *t)`
- `tab_tick_async` (function) `src/tab_parent.c:1403` `tab_status tab_tick_async(tab *t, int elapsed_ms)`
- `tab_input_async` (function) `src/tab_parent.c:1413` `tab_status tab_input_async(tab *t, iq_item *in)`
- `tab_geometry_async` (function) `src/tab_parent.c:1428` `tab_status tab_geometry_async(tab *t, const jg_table *g)`
- `tab_async_finish` (function) `src/tab_parent.c:1443` `tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick)`
- `tab_popstate` (function) `src/tab_parent.c:1465` `tab_status tab_popstate(tab *t, int index, tab_page *out)`
- `do_ws_event` (function) `src/tab_parent.c:1472` `static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
 ...`
- `tab_ws_event` (function) `src/tab_parent.c:1491` `tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
       ...`
- `tab_set_storage` (function) `src/tab_parent.c:1497` `void tab_set_storage(tab *t, const char *blob, size_t len)`
- `tab_anchor_free` (function) `src/tab_parent.c:1510` `void tab_anchor_free(tab_anchor *a)`
- `tab_anchor_query` (function) `src/tab_parent.c:1516` `tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                 ...`
- `tab_anchor_query_ex` (function) `src/tab_parent.c:1521` `tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
              ...`

## src/table_layout.c
Depends on: `include/table_layout.h`
- `tl_spread` (function) `src/table_layout.c:14` `static void tl_spread(double *w, const double *weight, size_t c0, size_t c1, double extra)` -- A width from the caller: non-finite or negative reads as 0, and anything past TL_WIDTH_MAX * is capped so sums over...
- `tl_measure` (function) `src/table_layout.c:23` `static void tl_measure(const tl_cell *cells, size_t n, size_t ncols, double gap,
                ...` -- if (!isfinite(v) || v <= 0.0) return 0.0; return (v > TL_WIDTH_MAX) ?
- `tl_intrinsic` (function) `src/table_layout.c:78` `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`
- `tl_distribute` (function) `src/table_layout.c:98` `static void tl_distribute(const double *minw, const double *maxw, const int *sized,
             ...` -- Shares `used` px among the columns with take[c] != 0 (CSS 2.1 17.5.2.2, css-tables-3 3.9): above the sum of their...
- `tl_columns` (function) `src/table_layout.c:134` `double tl_columns(const tl_cell *cells, size_t n, size_t ncols, double gap,
                  dou...`

## src/text_case.c
Depends on: `include/css.h`, `include/text_case.h`
- `pair_parity` (function) `src/text_case.c:8` `static int pair_parity(uint32_t cp)` -- Latin Extended-A and the Cyrillic historic block pair letters on adjacent code points, uppercase first.
- `tc_upper` (function) `src/text_case.c:18` `uint32_t tc_upper(uint32_t cp)`
- `tc_lower` (function) `src/text_case.c:37` `uint32_t tc_lower(uint32_t cp)`
- `tc_is_lower` (function) `src/text_case.c:54` `int tc_is_lower(uint32_t cp)`
- `utf8_decode` (function) `src/text_case.c:61` `static size_t utf8_decode(const unsigned char *s, size_t n, uint32_t *cp)` -- Decodes one UTF-8 code point of s[0,n) into *cp.
- `utf8_put` (function) `src/text_case.c:79` `static void utf8_put(uint32_t cp, size_t len, unsigned char *out)` -- if ((c >> 5) == 0x6) { if (n < 2 || (s[1] & 0xC0) != 0x80) return 0; cp = ((c & 0x1Fu) << 6) | (s[1] & 0x3Fu)...
- `utf8_len_of` (function) `src/text_case.c:91` `static size_t utf8_len_of(uint32_t cp)`
- `tc_transform` (function) `src/text_case.c:95` `size_t tc_transform(const char *s, size_t n, int transform, int word_start,
                    c...`
- `tc_smallcaps_runs` (function) `src/text_case.c:117` `size_t tc_smallcaps_runs(const char *s, size_t n, tc_run *out, size_t cap)`


Next: [API_p21.md](API_p21.md)
