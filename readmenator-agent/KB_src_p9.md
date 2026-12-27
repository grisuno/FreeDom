# Subsystem: src (page 9 of 22)
Previous: [KB_src_p8.md](KB_src_p8.md)

## src/frame_host.c
- Doc: fh_job: One frame load: fetch + confined worker + its first load.
- Layer: utility
- Language: c
- Symbols:
  - `fh_job` (struct, line 31)
  - `fh_slot` (struct, line 67)
  - `fh_host` (struct, line 95)
  - `fh_doc` (struct, line 321)
  - `mu` (type_alias, line 31) `typedef struct fh_job { pthread_mutex_t mu;`
  - `frame_wants` (function, line 133) `static void frame_wants(fh_slot *sl, const char *target, const char *body, size_t bl)`
  - `sandbox_page` (function, line 167) `static void sandbox_page(unsigned keeps, tab_page *pg)`
  - `frame_result` (function, line 173) `static void frame_result(fh_host *h, int id, tab_page *pg)`
  - `settle_frame` (function, line 192) `static void settle_frame(fh_host *h, int id)`
  - `fh_new` (function, line 203) `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx,
                fh_top_...`
  - `fh_set_policy` (function, line 217) `int fh_set_policy(fh_host *h, const char *csp, int rpolicy)`
  - `fh_set_extensions` (function, line 228) `void fh_set_extensions(fh_host *h, const struct wxs_store *s)`
  - `fh_set_cookie_jar` (function, line 232) `void fh_set_cookie_jar(fh_host *h, tab_cookie_fn fn)`
  - `fh_set_layout` (function, line 234) `void fh_set_layout(fh_host *h, fh_layout_fn fn, void *ctx)`
  - `fh_set_text` (function, line 240) `void fh_set_text(fh_host *h, tab_text_fn fn)`
  - `fh_set_media_decoder` (function, line 244) `void fh_set_media_decoder(fh_host *h, tab_media_fn fn, tab_pcm_fn pcm)`
  - `fh_set_media_engine` (function, line 250) `void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close)`
  - `slot_close_engine` (function, line 257) `static void slot_close_engine(fh_host *h, fh_slot *sl)`
  - `slot_release_view` (function, line 262) `static void slot_release_view(fh_slot *sl)`
  - `job_destroy` (function, line 279) `static void job_destroy(fh_job *j)`
  - `embed_ok` (function, line 297) `static int embed_ok(const fh_job *j, const char *hdrs, const char *csp)`
  - `job_layout` (function, line 306) `static int job_layout(void *ctx, const pv_view *view, jg_table *out)`
  - `job_viewport` (function, line 312) `static void job_viewport(fh_job *j)`
  - `job_written` (function, line 329) `static int job_written(fh_job *j, fh_doc *d)`
  - `job_fetch` (function, line 342) `static int job_fetch(fh_job *j, fh_doc *d)`
  - `job_run` (function, line 378) `static void job_run(fh_job *j)`
  - `job_main` (function, line 419) `static void *job_main(void *arg)`
  - `job_abandon` (function, line 431) `static void job_abandon(fh_job *j)`
  - `reap` (function, line 443) `static void reap(fh_host *h)`
  - `fh_free` (function, line 463) `void fh_free(fh_host *h)`
  - `fh_count` (function, line 480) `int fh_count(const fh_host *h)`
  - `fh_window_uids` (function, line 487) `size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap)`
  - `frame_leaves` (function, line 510) `static void frame_leaves(fh_host *h, int id)`
  - `frame_origin_url` (function, line 523) `static const char *frame_origin_url(unsigned keeps, const char *url)`
  - `integrate` (function, line 529) `static void integrate(fh_host *h, fh_job *j)`
  - `frame_names` (function, line 576) `static char *frame_names(const fh_host *h, int id)`
  - `names_changed` (function, line 603) `static void names_changed(fh_host *h)`
  - `sync_names` (function, line 607) `static void sync_names(fh_host *h, int id)`
  - `find_child` (function, line 628) `static int find_child(const fh_host *h, int parent, int token)`
  - `fh_name_url` (function, line 634) `const char *fh_name_url(const char *name)`
  - `slot_named` (function, line 641) `static int slot_named(const fh_host *h, const char *name)`
  - `frame_name` (function, line 662) `static char *frame_name(const fh_host *h, int id, const char *url)`
  - `frame_apart` (function, line 677) `static int frame_apart(const fh_host *h, int id)`
  - `load_frame` (function, line 686) `static void load_frame(fh_host *h, int id, const char *url, const char *body, const char *doc, co...`
  - `collect_jobs` (function, line 752) `static int collect_jobs(fh_host *h)`
  - `fh_set_async` (function, line 768) `void fh_set_async(fh_host *h, int on)`
  - `token_seen_by` (function, line 774) `static int token_seen_by(const fh_host *h, int dest, int from)`
  - `uid_of` (function, line 780) `static uint32_t uid_of(const fh_host *h, int id)`
  - `post_op` (function, line 801) `static void post_op(fh_host *h, int from, const tab_ws_op *op)`
  - `apply_ops` (function, line 859) `static void apply_ops(fh_host *h, int from, const tab_ws_op *ops, size_t n)`
  - `fh_apply_top` (function, line 911) `void fh_apply_top(fh_host *h, const tab_page *page)`
  - `tick_frame` (function, line 919) `static int tick_frame(fh_host *h, int i, int elapsed_ms)`
  - `fh_set_geometry` (function, line 955) `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g)`
  - `start_nav` (function, line 977) `static int start_nav(fh_host *h, int i)`
  - `fh_tick` (function, line 989) `int fh_tick(fh_host *h, int elapsed_ms)`
  - `fh_generation` (function, line 1010) `unsigned fh_generation(const fh_host *h)`
  - `fh_console` (function, line 1012) `const fb_buffer *fh_console(const fh_host *h)`
  - `fh_frame_view` (function, line 1014) `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out)`
  - `fh_engine_at` (function, line 1022) `void *fh_engine_at(const fh_host *h, int i)`
  - `fh_frame_engine` (function, line 1026) `void *fh_frame_engine(const fh_host *h, const char *url)`
  - `fh_frame_csp` (function, line 1031) `const char *fh_frame_csp(const fh_host *h, const char *url)`
  - `fh_frame_video` (function, line 1036) `const char *fh_frame_video(const fh_host *h, const char *url)`
  - `fh_set_window_hooks` (function, line 1043) `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx)`
  - `slot_of_uid` (function, line 1050) `static int slot_of_uid(const fh_host *h, uint32_t uid)`
  - `fh_frame_uid` (function, line 1057) `uint32_t fh_frame_uid(const fh_host *h, const char *url)`
  - `fh_window_url` (function, line 1062) `const char *fh_window_url(const fh_host *h, uint32_t uid)`
  - `fh_window_tab` (function, line 1067) `tab *fh_window_tab(const fh_host *h, uint32_t uid)`
  - `fh_window_click` (function, line 1072) `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node)`
  - `fh_window_click_at` (function, line 1076) `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y)`
  - `fh_window_mouse` (function, line 1089) `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types,
              ...`
  - `fh_window_key` (function, line 1103) `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text)`
  - `fh_set_port_hook` (function, line 1118) `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid)`
  - `fh_window_busy` (function, line 1125) `int fh_window_busy(fh_host *h, uint32_t uid)`
  - `fh_window_event` (function, line 1130) `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len)`
  - `thread` (function, line 29) `* thread (fh_set_async);`
  - `deliver_to` (function, line 495) `static void deliver_to(fh_host *h, int dest, const char *msg, size_t ml);`
  - `_POSIX_C_SOURCE` (macro, line 1) `#define _POSIX_C_SOURCE`
  - `FH_SERIAL_BASE` (macro, line 124) `#define FH_SERIAL_BASE`
  - `FH_SRCDOC` (macro, line 126) `#define FH_SRCDOC`
  - `FH_MAX_NAVS` (macro, line 128) `#define FH_MAX_NAVS`
- Depends on: `include/csp.h`, `include/csp_match.h`, `include/frame_broker.h`, `include/frame_host.h`, `include/frame_policy.h`, `include/freebug.h`, `include/link_nav.h`, `include/req_meta.h`, `include/request_policy.h`, `include/url.h`, `include/video_scan.h`, `include/webext_store.h`

## src/frame_policy.c
- Doc: xfo_ok: static span trim(span s) { while (s.n > 0 && is_ws(s.p[0])) { ++s.p; --s.n; } while (s.n...
- Layer: business_logic
- Language: c
- Symbols:
  - `trim` (function, line 9) `static span trim(span s)`
  - `same_text` (function, line 15) `static int same_text(span a, span b)`
  - `xfo_ok` (function, line 23) `static int xfo_ok(const char *hdrs, const char *self, const char *const *up, size_t n)`
  - `frp_embed_ok` (function, line 47) `int frp_embed_ok(const char *hdrs, const char *csp, const char *self, const char *const *ancestor...`
  - `frp_sandbox` (function, line 55) `unsigned frp_sandbox(const char *tokens, size_t n)`
  - `frp_sandbox_csp` (function, line 70) `unsigned frp_sandbox_csp(const char *csp)`
- Depends on: `include/csp_match.h`, `include/frame_policy.h`, `src/csp_internal.h`

## src/freebug.c
- Layer: utility
- Language: c
- Symbols:
  - `fb_buffer_init` (function, line 15) `void fb_buffer_init(fb_buffer *b)`
  - `fb_buffer_push` (function, line 19) `int fb_buffer_push(fb_buffer *b, int level, const char *text, size_t len)`
  - `fb_buffer_push_loc` (function, line 23) `int fb_buffer_push_loc(fb_buffer *b, int level, const char *text, size_t len,
                   ...`
  - `fb_buffer_reset` (function, line 78) `void fb_buffer_reset(fb_buffer *b)`
  - `fb_buffer_free` (function, line 91) `void fb_buffer_free(fb_buffer *b)`
  - `fb_buffer_count` (function, line 101) `size_t fb_buffer_count(const fb_buffer *b)`
  - `fb_buffer_at` (function, line 105) `const fb_entry *fb_buffer_at(const fb_buffer *b, size_t i)`
  - `fb_level_name` (function, line 110) `const char *fb_level_name(int level)`
  - `whole` (function, line 5) `* FB_MAX_TOTAL_BYTES is dropped whole (overflow flag raised, prior entries kept);`
- Depends on: `include/freebug.h`

## src/freedom.c
- Doc: hl_frames: Frames of a trusted page, headless: the same frame_host the window drives, so the...
- Layer: utility
- Language: c
- Symbols:
  - `hl_frames` (struct, line 226)
  - `headless_hop` (struct, line 491)
  - `hl_layout` (struct, line 765)
  - `hl_font_stash` (struct, line 695)
  - `wc` (type_alias, line 764) `typedef struct hl_layout { wc_caps wc;`
  - `print_usage` (function, line 66) `static void print_usage(FILE *fp, const char *prog)`
  - `is_https_url` (function, line 96) `static int is_https_url(const char *s)`
  - `is_http_url` (function, line 100) `static int is_http_url(const char *s)`
  - `is_overlay_http` (function, line 105) `static int is_overlay_http(const char *s)`
  - `now_us` (function, line 161) `static uint64_t now_us(void)`
  - `timings_ensure_init` (function, line 167) `static void timings_ensure_init(void)`
  - `timings_enabled` (function, line 171) `static int timings_enabled(void)`
  - `timings_dump` (function, line 175) `static void timings_dump(void)`
  - `hl_frame_top_msg` (function, line 231) `static void hl_frame_top_msg(void *ctx, const char *data, size_t len)`
  - `user_impersonate_enabled` (function, line 252) `static int user_impersonate_enabled(void)`
  - `read_file` (function, line 259) `static char *read_file(const char *path, size_t *out_len)`
  - `headless_load_hosts` (function, line 277) `static void headless_load_hosts(void)`
  - `apply_identity` (function, line 299) `static void apply_identity(sf_config *cfg)`
  - `apply_as_gui` (function, line 304) `static void apply_as_gui(const char *top_url, int flag_js, int flag_css, int flag_images)`
  - `is_blank_text` (function, line 342) `static int is_blank_text(const char *s)`
  - `print_doc` (function, line 355) `static void print_doc(const rd_doc *doc)`
  - `print_console` (function, line 444) `static void print_console(const fb_buffer *log)`
  - `print_dom` (function, line 461) `static void print_dom(const rd_doc *doc)`
  - `print_dom_css` (function, line 476) `static void print_dom_css(const rd_doc *doc)`
  - `headless_hop_ends` (function, line 493) `static int headless_hop_ends(void *ctx, const char *from, const char *to, const char *method, lon...`
  - `headless_fetch_hop` (function, line 516) `static int headless_fetch_hop(void *ctx, const char *method, const char *url,
                   ...`
  - `headless_fetch` (function, line 640) `static int headless_fetch(void *ctx, const char *method, const char *url, const char *body, size_...`
  - `print_css_drops` (function, line 658) `static void print_css_drops(const char *html, size_t len)`
  - `hl_font_stash_free` (function, line 704) `static void hl_font_stash_free(hl_font_stash *s)`
  - `hl_css_sink` (function, line 717) `static void hl_css_sink(void *vctx, const char *url,
                        const char *body, si...`
  - `hl_font_fetch` (function, line 756) `static int hl_font_fetch(void *vctx, const char *url,
                         int *out_status, c...`
  - `hl_measure` (function, line 768) `static int hl_measure(void *ctx, const pv_view *view, jg_table *out)`
  - `render_page` (function, line 803) `static int render_page(const char *html, size_t len, const char *top_url,
                       ...`
  - `first` (function, line 905) `* always cleared first (fetch_and_render may paint several pages per
     * process). A NULL top_...`
  - `sf_reason` (function, line 1103) `static const char *sf_reason(sf_status ss)`
  - `fetch_and_render_one` (function, line 1129) `static int fetch_and_render_one(const char *url, char **out_nav)`
  - `elsewhere` (function, line 1229) `* page whose script immediately forwards elsewhere (e.g. a search engine's
 * JS-capability inter...`
  - `parent` (function, line 1255) `* gated by the parent (ln_resolve: a local target stays under the document's
 * directory, a remo...`
  - `run_headless` (function, line 1298) `static int run_headless(const char *target)`
  - `video_fetch_with_fallback` (function, line 1335) `static sf_status video_fetch_with_fallback(const char *url, sf_config *cfg,
                     ...`
  - `run_dump_video` (function, line 1434) `static int run_dump_video(const char *url)`
  - `run_ext_backgrounds` (function, line 1455) `static int run_ext_backgrounds(long ms)`
  - `main` (function, line 1502) `int main(int argc, char **argv)`
  - `gets` (function, line 512) `* gate a click gets (https-only, no downgrade, no foreign scheme), so relative * subresources work. Realm-routed...`
  - `pool` (function, line 891) `* the pool (unconsumed results freed, in-flight fetches joined). */ tab_set_fetcher(t, headless_fetch, (void...`
  - `only` (function, line 972) `* styling for the local render only (no network). --images enables image loading * AND rendering, including remote...`
  - `BLOCKED` (function, line 1172) `* is BLOCKED (fail closed), never leaked over the clearnet. */ nr_route route = nr_route_for(url, global_net);`
  - `_POSIX_C_SOURCE` (macro, line 9) `#define _POSIX_C_SOURCE`
  - `_DEFAULT_SOURCE` (macro, line 10) `#define _DEFAULT_SOURCE`
  - `EXIT_OK` (macro, line 62) `#define EXIT_OK`
  - `EXIT_ERROR` (macro, line 63) `#define EXIT_ERROR`
  - `EXIT_USAGE` (macro, line 64) `#define EXIT_USAGE`
  - `CSS_DROPS_REPORT_MAX` (macro, line 186) `#define CSS_DROPS_REPORT_MAX`
  - `HL_FONT_MAX_SHEETS` (macro, line 692) `#define HL_FONT_MAX_SHEETS`
  - `HL_FONT_MAX_BYTES` (macro, line 693) `#define HL_FONT_MAX_BYTES`
  - `HL_JS_NAV_MAX` (macro, line 1125) `#define HL_JS_NAV_MAX`
- Depends on: `include/csp.h`, `include/csp_match.h`, `include/csp_request.h`, `include/dom_debug.h`, `include/download.h`, `include/ext_api.h`, `include/ext_host.h`, `include/fb_panes.h`, `include/frame_host.h`, `include/freebug.h`, `include/freedom_build.h`, `include/gpu_proc.h`, `include/hls.h`, `include/host_conf.h`, `include/hostblock.h`, `include/html_parse.h`, `include/identity.h`, `include/js_policy.h`, `include/link_nav.h`, `include/media_decoder.h`, `include/net_realm.h`, `include/page_view.h`, `include/perf_trace.h`, `include/prefetch.h`, `include/render_doc.h`, `include/render_policy.h`, `include/request_policy.h`, `include/resource_gate.h`, `include/secure_fetch.h`, `include/tab.h`, `include/text_shape.h`, `include/tls_impersonate.h`, `include/ui.h`, `include/url.h`, `include/webcaps.h`, `include/webext_store.h`, `include/webfont.h`, `include/webfont_load.h`, `include/wl_display.h`

## src/gl_wire.c
- Doc: blob_kind: Argument kinds, one char per argument: i any 32 bits   f float bits   n id 1..MAX   z...
- Layer: utility
- Language: c
- Symbols:
  - `op_def` (struct, line 18)
  - `blob_kind` (enum, line 16)
  - `any_of` (function, line 154) `static int any_of(uint32_t v, const uint32_t *set, size_t n)`
  - `glw_sized_format` (function, line 181) `int glw_sized_format(uint32_t ifmt, uint32_t *format, uint32_t *type)`
  - `in_set` (function, line 191) `static int in_set(char k, uint32_t v)`
  - `arg_ok` (function, line 243) `static glw_status arg_ok(char k, uint32_t v)`
  - `rd32` (function, line 268) `static uint32_t rd32(const uint8_t *p)`
  - `wr32` (function, line 271) `static void wr32(uint8_t *p, uint32_t v)`
  - `glw_image_bytes` (function, line 275) `size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type)`
  - `glw_volume_bytes` (function, line 303) `size_t glw_volume_bytes(uint32_t w, uint32_t h, uint32_t d, uint32_t format, uint32_t type)`
  - `glw_uniform_comps` (function, line 310) `uint32_t glw_uniform_comps(uint32_t kind)`
  - `glw_is_query` (function, line 315) `int glw_is_query(uint16_t op)`
  - `has_nul` (function, line 317) `static int has_nul(const uint8_t *b, uint32_t n)`
  - `names_ok` (function, line 323) `static int names_ok(const uint8_t *b, uint32_t n, uint32_t count)`
  - `blob_ok` (function, line 335) `static glw_status blob_ok(const glw_cmd *c)`
  - `glw_next` (function, line 369) `int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out)`
  - `glw_read_hdr` (function, line 405) `glw_status glw_read_hdr(const uint8_t *buf, size_t len, glw_hdr *out)`
  - `glw_write_hdr` (function, line 416) `void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h)`
  - `glw_check` (function, line 420) `glw_status glw_check(const uint8_t *buf, size_t len, uint32_t *queries)`
  - `grow` (function, line 436) `static int grow(uint8_t **buf, size_t *cap, size_t need)`
  - `glw_append` (function, line 447) `glw_status glw_append(uint8_t **buf, size_t *len, size_t *cap, uint16_t op,
                     ...`
  - `glw_reply_next` (function, line 468) `int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out)`
  - `glw_reply_append` (function, line 484) `glw_status glw_reply_append(uint8_t **buf, size_t *len, size_t *cap, uint32_t seq, int32_t value,...`
  - `ANY` (macro, line 158) `#define ANY(v, ...)`
- Depends on: `include/gl_wire.h`

## src/gpu_exec.c
- Doc: zero_attached: } eglMakeCurrent(x->dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT); if...
- Layer: utility
- Language: c
- Symbols:
  - `ulocation` (struct, line 35)
  - `gctx` (struct, line 37)
  - `gpu_exec` (struct, line 52)
  - `loc` (type_alias, line 34) `typedef struct ulocation { GLint loc;`
  - `live` (type_alias, line 36) `typedef struct gctx { int live;`
  - `has_ext` (function, line 57) `static int has_ext(const char *list, const char *name)`
  - `gpu_exec_open` (function, line 65) `gpu_exec *gpu_exec_open(void)`
  - `ctx_free` (function, line 84) `static void ctx_free(gpu_exec *x, gctx *c)`
  - `gpu_exec_close` (function, line 96) `void gpu_exec_close(gpu_exec *x)`
  - `zero_attached` (function, line 104) `static void zero_attached(GLbitfield mask, int integer)`
  - `integer_format` (function, line 129) `static int integer_format(GLenum f)`
  - `zero_renderbuffer` (function, line 134) `static void zero_renderbuffer(GLenum f)`
  - `canvas_storage` (function, line 156) `static int canvas_storage(gctx *c, uint32_t w, uint32_t h)`
  - `ctx_get` (function, line 181) `static gctx *ctx_get(gpu_exec *x, const glw_hdr *h)`
  - `raise_err` (function, line 215) `static void raise_err(gctx *c, GLenum e)`
  - `obj` (function, line 218) `static GLuint obj(gctx *c, int k, uint32_t id)`
  - `fbits` (function, line 224) `static float fbits(uint32_t v)`
  - `reply` (function, line 226) `static int reply(uint8_t **r, size_t *n, size_t *cap, uint32_t seq, int32_t v, const void *b, uin...`
  - `attribs_backed` (function, line 243) `static int attribs_backed(gctx *c)`
  - `elements_backed` (function, line 254) `static int elements_backed(gctx *c)`
  - `blocks_backed` (function, line 262) `static int blocks_backed(gctx *c)`
  - `bound_buffer` (function, line 275) `static GLuint bound_buffer(GLenum target)`
  - `captured` (function, line 286) `static int captured(const gctx *c, GLuint buf)`
  - `feedback_apart` (function, line 299) `static int feedback_apart(gctx *c)`
  - `drawable` (function, line 320) `static int drawable(gctx *c)`
  - `set_varyings` (function, line 323) `static void set_varyings(GLuint p, const glw_cmd *m)`
  - `read_buffer` (function, line 331) `static uint8_t *read_buffer(gctx *c, GLenum target, uint32_t off, uint32_t size)`
  - `bound_texture` (function, line 346) `static uint32_t bound_texture(const gctx *c, GLenum target)`
  - `note_size` (function, line 354) `static void note_size(gctx *c, GLenum target, uint32_t level, uint32_t w, uint32_t h)`
  - `mip` (function, line 359) `static uint32_t mip(uint32_t side, uint32_t level)`
  - `zero_storage` (function, line 362) `static void zero_storage(gctx *c, GLenum target, uint32_t levels, uint32_t ifmt, uint32_t w, uint...`
  - `read_size` (function, line 381) `static int read_size(const gctx *c, uint32_t *w, uint32_t *h)`
  - `clip_axis` (function, line 411) `static int clip_axis(int32_t *src, uint32_t *dst, uint32_t *len, uint32_t side)`
  - `copy_tex` (function, line 421) `static void copy_tex(gctx *c, GLenum target, uint32_t level, uint32_t dx, uint32_t dy, uint32_t d...`
  - `upload_pair` (function, line 432) `static int upload_pair(uint32_t ifmt, uint32_t *f, uint32_t *t)`
  - `do_uniform` (function, line 439) `static void do_uniform(gctx *c, const glw_cmd *m)`
  - `name_of` (function, line 478) `static void name_of(const glw_cmd *m, char out[GLW_MAX_NAME + 1])`
  - `read_rgba` (function, line 484) `static int read_rgba(gctx *c, GLint x0, GLint y0, uint32_t w, uint32_t h, int canvas, uint8_t **out)`
  - `present` (function, line 497) `static int present(gctx *c, uint8_t **r, size_t *rn, size_t *rcap, uint32_t seq)`
  - `fbo_target_bind` (function, line 520) `static GLenum fbo_target_bind(gctx *c, uint32_t target, uint32_t id)`
  - `take_error` (function, line 531) `static GLenum take_error(gctx *c)`
  - `gpu_exec_run` (function, line 538) `int gpu_exec_run(gpu_exec *x, const uint8_t *s, size_t len, uint8_t **r, size_t *rn, size_t *rcap)`
  - `process` (function, line 3) `* the GPU process (or in-process in its test). Page ids are never GL names: each context maps * them through its own...`
  - `_POSIX_C_SOURCE` (macro, line 19) `#define _POSIX_C_SOURCE`
  - `TFB_BUFFERS` (macro, line 33) `#define TFB_BUFFERS`
  - `CREATE` (macro, line 553) `#define CREATE(KIND, GEN)`
  - `DELETE` (macro, line 555) `#define DELETE(KIND, DEL)`
- Depends on: `include/gl_wire.h`, `include/gpu_proc.h`

## src/gpu_proc.c
- Doc: confine: Confinement before the driver loads.
- Layer: utility
- Language: c
- Symbols:
  - `gpu_client` (struct, line 108)
  - `wr_all` (function, line 24) `static int wr_all(int fd, const void *b, size_t n)`
  - `rd_all` (function, line 35) `static int rd_all(int fd, void *b, size_t n)`
  - `confine` (function, line 52) `static int confine(void)`
  - `gpu_proc_main` (function, line 75) `void gpu_proc_main(int in_fd, int out_fd)`
  - `gpu_client_new` (function, line 115) `gpu_client *gpu_client_new(const char *exe)`
  - `gpu_client_reset` (function, line 128) `void gpu_client_reset(gpu_client *g)`
  - `gpu_client_free` (function, line 140) `void gpu_client_free(gpu_client *g)`
  - `spawn` (function, line 147) `static int spawn(gpu_client *g)`
  - `now_ms` (function, line 174) `static int64_t now_ms(void)`
  - `rd_deadline` (function, line 181) `static int rd_deadline(int fd, void *b, size_t n, int64_t deadline)`
  - `gpu_client_exec` (function, line 199) `gpu_status gpu_client_exec(gpu_client *g, const uint8_t *stream, size_t len,
                    ...`
  - `denylist` (function, line 55) `* seccomp denylist (no connect, bind, listen, accept, no non-AF_UNIX socket). */ (void)os_no_dump();`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/gl_wire.h`, `include/gpu_proc.h`, `include/os_sandbox.h`

## src/grid_tracks.c
- Doc: track_reads: } else if (t == CSS_TRACK_ZERO) { r.lo = r.hi = SK_PX; } else if (t > 0 && t <=...
- Layer: utility
- Language: c
- Symbols:
  - `gtk_track` (struct, line 10)
  - `size_kind` (enum, line 8)
  - `hi` (type_alias, line 9) `typedef struct gtk_track { size_kind lo, hi;`
  - `track_of` (function, line 15) `static gtk_track track_of(gtk_mode mode, double avail, const int *track, const int *minv,
       ...`
  - `track_reads` (function, line 49) `static unsigned track_reads(gtk_mode mode, gtk_track t)`
  - `gtk_needs` (function, line 57) `unsigned gtk_needs(gtk_mode mode, const int *track, const int *minv, size_t ntrack, size_t ncols,...`
  - `min_ask` (function, line 66) `static double min_ask(const gtk_item *it, size_kind lo)`
  - `span_of` (function, line 72) `static size_t span_of(const gtk_item *it, size_t ncols)`
  - `spanning_item` (function, line 80) `static void spanning_item(const gtk_track *t, const gtk_item *it, size_t sp, double gap,
        ...`
  - `fr_size` (function, line 113) `static double fr_size(const gtk_track *t, const double *base, size_t n, double space)`
  - `grow_to_limits` (function, line 131) `static void grow_to_limits(double *base, const double *limit, size_t n, double free_px)`
  - `gtk_columns` (function, line 147) `double gtk_columns(gtk_mode mode, double avail, size_t ncols, double gap,
                   cons...`
  - `GTK_INF` (macro, line 5) `#define GTK_INF`
  - `GTK_EPS` (macro, line 6) `#define GTK_EPS`
- Depends on: `include/css.h`, `include/grid_tracks.h`

## src/group_index.c
- Doc: group_index (gi_) -- spec/group_index.md.
- Layer: utility
- Language: c
- Symbols:
  - `key_ok` (function, line 6) `static int key_ok(int k, size_t nkeys)`
  - `gi_build` (function, line 10) `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items)`
- Depends on: `include/group_index.h`

## src/header_ops.c
- Doc: line_at: while ((same_ext || q < before) && ho_next(&q, &d)) { if (!same(d.name, d.name_len...
- Layer: utility
- Language: c
- Symbols:
  - `low` (function, line 7) `static char low(char c)`
  - `same` (function, line 9) `static int same(const char *a, size_t n, const char *b, size_t m)`
  - `in_list` (function, line 15) `static int in_list(const char *const *l, size_t n, const char *name, size_t len)`
  - `name_ok` (function, line 22) `static int name_ok(const char *s, size_t n)`
  - `ho_allowed` (function, line 32) `int ho_allowed(ho_side side, char op, const char *name, size_t len)`
  - `ho_add` (function, line 44) `int ho_add(char *block, size_t cap, ho_side side, char op, const char *name, size_t nl,
         ...`
  - `ho_next` (function, line 67) `int ho_next(const char **p, ho_op *out)`
  - `ho_removes` (function, line 83) `int ho_removes(const char *block, const char *name)`
  - `ho_merge` (function, line 89) `void ho_merge(char *dst, size_t cap, const char *src, int same_ext)`
  - `line_at` (function, line 110) `static const char *line_at(const char *s, size_t *name_len)`
  - `ho_apply` (function, line 118) `char *ho_apply(const char *lines, const char *block)`
  - `ho_value` (function, line 158) `long ho_value(const char *lines, const char *name, char *out, size_t cap)`
  - `ho_cors_admits` (function, line 175) `int ho_cors_admits(const char *lines, const char *origin)`
  - `IN` (macro, line 20) `#define IN(l, name, len)`
- Depends on: `include/header_ops.h`

## src/hit_stack.c
- Doc: hs_key: hit_stack -- see include/hit_stack.h and spec/hit_stack.md.  #include "hit_stack.h"...
- Layer: utility
- Language: c
- Symbols:
  - `hs_key` (struct, line 9)
  - `hs_chain` (struct, line 12)
  - `rank` (type_alias, line 9) `typedef struct hs_key { int rank;`
  - `k` (type_alias, line 11) `typedef struct hs_chain { hs_key k[HS_MAX_CHAIN + 1];`
  - `is_layer` (function, line 14) `static int is_layer(const hs_elem *e)`
  - `chain_of` (function, line 18) `static void chain_of(const hs_elem *e, size_t i, hs_chain *c)`
  - `key_cmp` (function, line 42) `static int key_cmp(const hs_key *a, const hs_key *b)`
  - `over` (function, line 49) `static int over(const hs_chain *a, const hs_chain *b)`
  - `hs_holds` (function, line 57) `int hs_holds(double w, double h, const double radius[4], double x, double y)`
  - `inside` (function, line 72) `static int inside(const hs_elem *e)`
  - `targetable` (function, line 74) `static int targetable(const hs_elem *e, size_t i)`
  - `hs_pick` (function, line 88) `size_t hs_pick(const hs_elem *e, size_t n, dom_node_id *out, size_t cap)`
- Depends on: `include/hit_stack.h`

## src/hls.c
- Doc: last_char: Finds the last occurrence of character `c` in `s` (length `n`). * Returns NULL if not...
- Layer: utility
- Language: c
- Symbols:
  - `last_char` (function, line 43) `static const char *last_char(const char *s, size_t n, int c)`
  - `parse_attr_long` (function, line 53) `static int parse_attr_long(const char *attrs, const char *end,
                           const c...`
  - `parse_attr_resolution` (function, line 67) `static void parse_attr_resolution(const char *attrs, const char *end,
                           ...`
  - `hls_parse` (function, line 85) `hls_status hls_parse(const char *text, size_t len, hls_playlist **out)`
  - `hls_select_variant` (function, line 215) `size_t hls_select_variant(const hls_playlist *pl, int max_w, int max_h)`
  - `hls_resolve_url` (function, line 236) `size_t hls_resolve_url(const char *base_url, const char *segment_url,
                       char...`
  - `hls_playlist_free` (function, line 266) `void hls_playlist_free(hls_playlist *pl)`
  - `ts_sync_at` (function, line 281) `static int ts_sync_at(const unsigned char *b, size_t len, size_t off)`
  - `hls_segment_payload` (function, line 290) `long hls_segment_payload(long http_code, const unsigned char *body, size_t len)`
  - `https_authority` (function, line 309) `static int https_authority(const char *url, const char **a, size_t *alen)`
  - `host_parts` (function, line 321) `static int host_parts(const char *a, size_t alen, char host[HLS_HOST_MAX], char site[HLS_HOST_MAX...`
  - `authority_seen_before` (function, line 338) `static int authority_seen_before(const hls_playlist *pl, size_t i, const char *a, size_t alen)`
  - `hls_mirror_url` (function, line 348) `size_t hls_mirror_url(const hls_playlist *pl, const char *seg_abs, size_t k,
                    ...`
  - `name` (function, line 51) `* attr is the attribute name (e.g. "BANDWIDTH=");`
  - `_GNU_SOURCE` (macro, line 21) `#define _GNU_SOURCE`
  - `_POSIX_C_SOURCE` (macro, line 22) `#define _POSIX_C_SOURCE`
  - `HLS_TAG_MAX` (macro, line 32) `#define HLS_TAG_MAX`
  - `HLS_TS_PACKET` (macro, line 277) `#define HLS_TS_PACKET`
  - `HLS_TS_PROBE` (macro, line 278) `#define HLS_TS_PROBE`
  - `HLS_HOST_MAX` (macro, line 305) `#define HLS_HOST_MAX`
- Depends on: `include/hls.h`, `include/request_policy.h`

## src/host_conf.c
- Doc: read_conf: } char shipped[HCF_PATH_MAX]; if (hcf_shipped_dir(exe, shipped, sizeof shipped) == 0)...
- Layer: utility
- Language: c
- Symbols:
  - `add_dir` (function, line 15) `static void add_dir(hcf_dirs *out, const char *path)`
  - `hcf_shipped_dir` (function, line 25) `int hcf_shipped_dir(const char *exe, char *out, size_t cap)`
  - `hcf_search_dirs` (function, line 41) `void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dirs *out)`
  - `hcf_search_dirs_from_env` (function, line 54) `void hcf_search_dirs_from_env(hcf_dirs *out)`
  - `read_conf` (function, line 63) `static char *read_conf(const char *dir, const char *name)`
  - `load_into` (function, line 84) `static void load_into(hb_set *s, const char *dir, const char *name, hb_list list)`
  - `hcf_load_filter` (function, line 91) `hb_set *hcf_load_filter(const hcf_dirs *dirs)`
  - `hcf_load_allowlist` (function, line 102) `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname)`
  - `_DEFAULT_SOURCE` (macro, line 1) `#define _DEFAULT_SOURCE`
  - `HCF_USER_SUBDIR` (macro, line 9) `#define HCF_USER_SUBDIR`
  - `HCF_BIN_DIR` (macro, line 10) `#define HCF_BIN_DIR`
  - `HCF_DATA_SUBDIR` (macro, line 11) `#define HCF_DATA_SUBDIR`
  - `HCF_REPO_SUBDIR` (macro, line 12) `#define HCF_REPO_SUBDIR`
  - `HCF_SELF_EXE` (macro, line 13) `#define HCF_SELF_EXE`
- Depends on: `include/host_conf.h`

## src/hostblock.c
- Doc: table_probe: Finds the slot for key (length klen) in t, which must have a free slot.
- Layer: utility
- Language: c
- Symbols:
  - `hb_table` (struct, line 24)
  - `hb_set` (struct, line 30)
  - `table_probe` (function, line 40) `static size_t table_probe(const hb_table *t, const char *key, size_t klen)`
  - `table_grow` (function, line 51) `static int table_grow(hb_table *t, size_t newcap)`
  - `table_insert` (function, line 73) `static int table_insert(hb_table *t, const char *key, size_t klen)`
  - `table_contains` (function, line 94) `static int table_contains(const hb_table *t, const char *key)`
  - `listed` (function, line 101) `static int listed(const hb_set *s, hb_list list, const char *key)`
  - `table_free` (function, line 105) `static void table_free(hb_table *t)`
  - `lower` (function, line 114) `static char lower(char c)`
  - `is_ip_token` (function, line 120) `static int is_ip_token(const char *s, size_t n)`
  - `is_domain_char` (function, line 129) `static int is_domain_char(char c)`
  - `hb_new` (function, line 151) `hb_set *hb_new(void)`
  - `hb_free` (function, line 156) `void hb_free(hb_set *s)`
  - `hb_load` (function, line 165) `hb_status hb_load(hb_set *s, const char *text, hb_list list)`
  - `google_cmp` (function, line 216) `static int google_cmp(const void *k, const void *e)`
  - `google_country` (function, line 221) `static int google_country(const char *s)`
  - `hb_is_google` (function, line 230) `int hb_is_google(const char *host)`
  - `hb_refuse_google` (function, line 242) `void hb_refuse_google(hb_set *s, int on)`
  - `vetoed` (function, line 246) `static int vetoed(const hb_set *s, const char *host)`
  - `hb_check` (function, line 250) `hb_decision hb_check(const hb_set *s, const char *host)`
  - `hb_check_subresource` (function, line 276) `hb_decision hb_check_subresource(const hb_set *s, const char *host, int page_trusted)`
  - `hb_is_allowlisted` (function, line 281) `int hb_is_allowlisted(const hb_set *s, const char *host)`
  - `hb_each` (function, line 301) `void hb_each(const hb_set *s, hb_list list, hb_visit fn, void *ctx)`
  - `hb_lists` (function, line 309) `int hb_lists(const hb_set *s, hb_list list, const char *host)`
  - `count_one` (function, line 316) `static int count_one(void *ctx, const char *domain)`
  - `hb_count` (function, line 322) `size_t hb_count(const hb_set *s, hb_list list)`
  - `HB_MAX_HOST` (macro, line 19) `#define HB_MAX_HOST`
  - `HB_INIT_CAP` (macro, line 20) `#define HB_INIT_CAP`
- Depends on: `include/hostblock.h`, `include/util.h`

## src/hostedit.c
- Doc: valid_host: #include "hostedit.h" #include <string.h> static char he_lower(char c) { return (c...
- Layer: utility
- Language: c
- Symbols:
  - `suggest_ctx` (struct, line 191)
  - `he_lower` (function, line 12) `static char he_lower(char c)`
  - `is_label_char` (function, line 16) `static int is_label_char(char c)`
  - `valid_host` (function, line 22) `static int valid_host(const char *host, size_t n)`
  - `he_make_line` (function, line 41) `he_status he_make_line(const char *host, char *out, size_t cap)`
  - `is_ip_token` (function, line 67) `static int is_ip_token(const char *ts, const char *te)`
  - `he_scan` (function, line 80) `static int he_scan(const char *text, int (*fn)(const char *, size_t, void *), void *ctx)`
  - `has_host_cb` (function, line 106) `static int has_host_cb(const char *ts, size_t tl, void *ctx)`
  - `he_text_has_host` (function, line 110) `int he_text_has_host(const char *text, const char *host)`
  - `emit` (function, line 116) `static int emit(char *out, size_t cap, size_t *n, const char *s, size_t l)`
  - `is_blank` (function, line 124) `static int is_blank(char c)`
  - `he_rewrite` (function, line 126) `he_status he_rewrite(const char *text, const char *host, he_edit op, char *out, size_t cap)`
  - `contains_ci` (function, line 170) `static int contains_ci(const char *hs, size_t hl, const char *needle)`
  - `starts_with_ci` (function, line 183) `static int starts_with_ci(const char *hs, size_t hl, const char *pfx)`
  - `suggest_cb` (function, line 199) `static int suggest_cb(const char *ts, size_t tl, void *vctx)`
  - `he_suggest` (function, line 219) `int he_suggest(const char *text, const char *query,
               char results[][HE_MAX_HOST + 1...`
  - `he_cdn_kind` (function, line 228) `he_cdn_kind_t he_cdn_kind(const char *url)`
- Depends on: `include/hostedit.h`


Next: [KB_src_p10.md](KB_src_p10.md)
