# Subsystem: src (page 6 of 15)
Previous: [KB_src_p5.md](KB_src_p5.md)

## src/form.c
- Doc: put_char: No I/O, no global state.
- Layer: utility
- Language: c
- Symbols:
  - `put_char` (function, line 17) `static int put_char(char *out, size_t outsz, size_t *pos, char c)`
  - `enc_component` (function, line 25) `static int enc_component(const char *s, char *out, size_t outsz, size_t *pos)`
  - `fm_encode` (function, line 43) `fm_status fm_encode(const fm_field *fields, size_t n,
                    char *out, size_t outsz...`
  - `copy_fit` (function, line 66) `static int copy_fit(char *dst, size_t dstsz, const char *src)`
  - `clean_action` (function, line 75) `static int clean_action(const char *action, char *out, size_t outsz)`
  - `strip_query` (function, line 93) `static void strip_query(char *url)`
  - `resolve_target` (function, line 101) `static fm_block_reason resolve_target(const char *base, const char *act,
                        ...`
  - `fm_build` (function, line 120) `fm_status fm_build(const char *base, const char *action, fm_method method,
                   con...`
- Depends on: `include/form.h`

## src/frame_broker.c
- Layer: utility
- Language: c
- Symbols:
  - `lc` (function, line 9) `static char lc(char c)`
  - `host_char_ok` (function, line 11) `static int host_char_ok(char c)`
  - `fbk_origin_of` (function, line 15) `int fbk_origin_of(const char *url, char *out, size_t cap)`
  - `fbk_init` (function, line 54) `int fbk_init(fbk_table *t, const char *top_url)`
  - `live` (function, line 63) `static int live(const fbk_table *t, int id)`
  - `fbk_add` (function, line 67) `int fbk_add(fbk_table *t, int parent, const char *url, int *out_id)`
  - `fbk_set_url` (function, line 87) `int fbk_set_url(fbk_table *t, int id, const char *url)`
  - `fbk_remove` (function, line 92) `void fbk_remove(fbk_table *t, int id)`
  - `fbk_serial` (function, line 104) `int fbk_serial(const fbk_table *t, int id)`
  - `fbk_origin` (function, line 108) `const char *fbk_origin(const fbk_table *t, int id)`
  - `fbk_target_admits` (function, line 112) `int fbk_target_admits(const char *target, const char *snd, const char *recv)`
  - `fbk_route` (function, line 122) `fbk_verdict fbk_route(const fbk_table *t, int from, fbk_rel rel, int child,
                     ...`
- Depends on: `include/frame_broker.h`

## src/frame_clock.c
- Layer: utility
- Language: c
- Symbols:
  - `fc_set_active` (function, line 16) `void fc_set_active(fc_clock *c, int active)`
  - `fc_needs_tick` (function, line 21) `int fc_needs_tick(const fc_clock *c)`
  - `fc_interval_ms` (function, line 26) `int fc_interval_ms(const fc_clock *c)`
  - `FC_DEFAULT_INTERVAL_MS` (macro, line 8) `#define FC_DEFAULT_INTERVAL_MS`
- Depends on: `include/frame_clock.h`

## src/frame_host.c
- Doc: fh_job: One frame load: fetch + confined worker + its first load.
- Layer: utility
- Language: c
- Symbols:
  - `fh_job` (struct, line 24)
  - `fh_slot` (struct, line 45)
  - `fh_host` (struct, line 65)
  - `mu` (type_alias, line 24) `typedef struct fh_job { pthread_mutex_t mu;`
  - `frame_result` (function, line 107) `static void frame_result(fh_host *h, int id, tab_page *pg)`
  - `settle_frame` (function, line 124) `static void settle_frame(fh_host *h, int id)`
  - `fh_new` (function, line 135) `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx,
                fh_top_...`
  - `fh_set_extensions` (function, line 148) `void fh_set_extensions(fh_host *h, const struct wxs_store *s)`
  - `fh_set_media_decoder` (function, line 152) `void fh_set_media_decoder(fh_host *h, tab_media_fn fn)`
  - `fh_set_media_engine` (function, line 156) `void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close)`
  - `slot_close_engine` (function, line 163) `static void slot_close_engine(fh_host *h, fh_slot *sl)`
  - `slot_release_view` (function, line 168) `static void slot_release_view(fh_slot *sl)`
  - `job_destroy` (function, line 182) `static void job_destroy(fh_job *j)`
  - `job_run` (function, line 195) `static void job_run(fh_job *j)`
  - `job_main` (function, line 234) `static void *job_main(void *arg)`
  - `job_abandon` (function, line 246) `static void job_abandon(fh_job *j)`
  - `reap` (function, line 258) `static void reap(fh_host *h)`
  - `fh_free` (function, line 278) `void fh_free(fh_host *h)`
  - `fh_count` (function, line 294) `int fh_count(const fh_host *h)`
  - `fh_window_uids` (function, line 301) `size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap)`
  - `integrate` (function, line 325) `static void integrate(fh_host *h, fh_job *j)`
  - `frame_names` (function, line 360) `static char *frame_names(const fh_host *h, int id)`
  - `names_changed` (function, line 387) `static void names_changed(fh_host *h)`
  - `sync_names` (function, line 391) `static void sync_names(fh_host *h, int id)`
  - `collect_jobs` (function, line 441) `static int collect_jobs(fh_host *h)`
  - `fh_set_async` (function, line 457) `void fh_set_async(fh_host *h, int on)`
  - `find_child` (function, line 461) `static int find_child(const fh_host *h, int parent, int token)`
  - `token_seen_by` (function, line 469) `static int token_seen_by(const fh_host *h, int dest, int from)`
  - `uid_of` (function, line 475) `static uint32_t uid_of(const fh_host *h, int id)`
  - `post_op` (function, line 496) `static void post_op(fh_host *h, int from, const tab_ws_op *op)`
  - `apply_ops` (function, line 554) `static void apply_ops(fh_host *h, int from, const tab_ws_op *ops, size_t n)`
  - `fh_apply_top` (function, line 585) `void fh_apply_top(fh_host *h, const tab_page *page)`
  - `tick_frame` (function, line 593) `static int tick_frame(fh_host *h, int i, int elapsed_ms)`
  - `fh_set_geometry` (function, line 628) `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g)`
  - `fh_tick` (function, line 651) `int fh_tick(fh_host *h, int elapsed_ms)`
  - `fh_generation` (function, line 671) `unsigned fh_generation(const fh_host *h)`
  - `fh_console` (function, line 673) `const fb_buffer *fh_console(const fh_host *h)`
  - `fh_frame_view` (function, line 675) `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out)`
  - `fh_engine_at` (function, line 689) `void *fh_engine_at(const fh_host *h, int i)`
  - `fh_frame_engine` (function, line 693) `void *fh_frame_engine(const fh_host *h, const char *url)`
  - `fh_frame_video` (function, line 701) `const char *fh_frame_video(const fh_host *h, const char *url)`
  - `fh_set_window_hooks` (function, line 713) `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx)`
  - `slot_of_uid` (function, line 720) `static int slot_of_uid(const fh_host *h, uint32_t uid)`
  - `fh_frame_uid` (function, line 727) `uint32_t fh_frame_uid(const fh_host *h, const char *url)`
  - `fh_window_url` (function, line 735) `const char *fh_window_url(const fh_host *h, uint32_t uid)`
  - `fh_window_click` (function, line 740) `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node)`
  - `fh_window_click_at` (function, line 744) `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y)`
  - `fh_window_mouse` (function, line 757) `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types,
              ...`
  - `fh_window_key` (function, line 771) `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text)`
  - `fh_set_port_hook` (function, line 786) `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid)`
  - `fh_window_event` (function, line 793) `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len)`
  - `thread` (function, line 22) `* thread (fh_set_async);`
  - `deliver_to` (function, line 309) `static void deliver_to(fh_host *h, int dest, const char *msg, size_t ml);`
  - `_POSIX_C_SOURCE` (macro, line 1) `#define _POSIX_C_SOURCE`
  - `FH_SERIAL_BASE` (macro, line 88) `#define FH_SERIAL_BASE`
- Depends on: `include/frame_broker.h`, `include/frame_host.h`, `include/freebug.h`, `include/req_meta.h`, `include/video_scan.h`, `include/webext_store.h`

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
  - `hl_frames` (struct, line 218)
  - `hl_font_stash` (struct, line 670)
  - `print_usage` (function, line 60) `static void print_usage(FILE *fp, const char *prog)`
  - `is_https_url` (function, line 90) `static int is_https_url(const char *s)`
  - `is_http_url` (function, line 94) `static int is_http_url(const char *s)`
  - `is_overlay_http` (function, line 99) `static int is_overlay_http(const char *s)`
  - `now_us` (function, line 155) `static uint64_t now_us(void)`
  - `timings_ensure_init` (function, line 161) `static void timings_ensure_init(void)`
  - `timings_enabled` (function, line 165) `static int timings_enabled(void)`
  - `timings_dump` (function, line 169) `static void timings_dump(void)`
  - `hl_frame_top_msg` (function, line 223) `static void hl_frame_top_msg(void *ctx, const char *data, size_t len)`
  - `user_impersonate_enabled` (function, line 244) `static int user_impersonate_enabled(void)`
  - `read_file` (function, line 251) `static char *read_file(const char *path, size_t *out_len)`
  - `headless_load_hosts` (function, line 269) `static void headless_load_hosts(void)`
  - `apply_identity` (function, line 290) `static void apply_identity(sf_config *cfg)`
  - `apply_as_gui` (function, line 295) `static void apply_as_gui(const char *top_url, int flag_js, int flag_css, int flag_images)`
  - `is_blank_text` (function, line 333) `static int is_blank_text(const char *s)`
  - `print_doc` (function, line 346) `static void print_doc(const rd_doc *doc)`
  - `print_console` (function, line 439) `static void print_console(const fb_buffer *log)`
  - `print_dom` (function, line 456) `static void print_dom(const rd_doc *doc)`
  - `print_dom_css` (function, line 471) `static void print_dom_css(const rd_doc *doc)`
  - `headless_fetch` (function, line 495) `static int headless_fetch(void *ctx, const char *method, const char *url,
                       ...`
  - `foldback_cookies` (function, line 609) `static void foldback_cookies(const char *url, const char *jar)`
  - `print_css_drops` (function, line 633) `static void print_css_drops(const char *html, size_t len)`
  - `hl_font_stash_free` (function, line 678) `static void hl_font_stash_free(hl_font_stash *s)`
  - `hl_css_sink` (function, line 691) `static void hl_css_sink(void *vctx, const char *url,
                        const char *body, si...`
  - `hl_font_fetch` (function, line 728) `static int hl_font_fetch(void *vctx, const char *url,
                         int *out_status, c...`
  - `render_page` (function, line 756) `static int render_page(const char *html, size_t len, const char *top_url,
                       ...`
  - `first` (function, line 845) `* always cleared first (fetch_and_render may paint several pages per
     * process). A NULL top_...`
  - `sf_reason` (function, line 1043) `static const char *sf_reason(sf_status ss)`
  - `fetch_and_render_one` (function, line 1065) `static int fetch_and_render_one(const char *url, char **out_nav)`
  - `elsewhere` (function, line 1143) `* page whose script immediately forwards elsewhere (e.g. a search engine's
 * JS-capability inter...`
  - `parent` (function, line 1169) `* gated by the parent (ln_resolve: a local target stays under the document's
 * directory, a remo...`
  - `run_headless` (function, line 1206) `static int run_headless(const char *target)`
  - `video_fetch_with_fallback` (function, line 1243) `static sf_status video_fetch_with_fallback(const char *url, sf_config *cfg,
                     ...`
  - `run_dump_video` (function, line 1354) `static int run_dump_video(const char *url)`
  - `run_ext_backgrounds` (function, line 1375) `static int run_ext_backgrounds(long ms)`
  - `main` (function, line 1422) `int main(int argc, char **argv)`
  - `gets` (function, line 491) `* gate a click gets (https-only, no downgrade, no foreign scheme), so relative * subresources work. Realm-routed...`
  - `pool` (function, line 831) `* the pool (unconsumed results freed, in-flight fetches joined). */ tab_set_fetcher(t, headless_fetch, (void...`
  - `only` (function, line 917) `* styling for the local render only (no network). --images enables image loading * AND rendering, including remote...`
  - `BLOCKED` (function, line 1102) `* is BLOCKED (fail closed), never leaked over the clearnet. */ nr_route route = nr_route_for(url, global_net);`
  - `_POSIX_C_SOURCE` (macro, line 9) `#define _POSIX_C_SOURCE`
  - `_DEFAULT_SOURCE` (macro, line 10) `#define _DEFAULT_SOURCE`
  - `EXIT_OK` (macro, line 56) `#define EXIT_OK`
  - `EXIT_ERROR` (macro, line 57) `#define EXIT_ERROR`
  - `EXIT_USAGE` (macro, line 58) `#define EXIT_USAGE`
  - `CSS_DROPS_REPORT_MAX` (macro, line 180) `#define CSS_DROPS_REPORT_MAX`
  - `HL_FONT_MAX_SHEETS` (macro, line 667) `#define HL_FONT_MAX_SHEETS`
  - `HL_FONT_MAX_BYTES` (macro, line 668) `#define HL_FONT_MAX_BYTES`
  - `HL_JS_NAV_MAX` (macro, line 1061) `#define HL_JS_NAV_MAX`
- Depends on: `include/dom_debug.h`, `include/ext_api.h`, `include/ext_host.h`, `include/fb_panes.h`, `include/frame_host.h`, `include/freebug.h`, `include/gpu_proc.h`, `include/hls.h`, `include/host_conf.h`, `include/hostblock.h`, `include/html_parse.h`, `include/identity.h`, `include/js_policy.h`, `include/link_nav.h`, `include/media_decoder.h`, `include/net_realm.h`, `include/page_view.h`, `include/perf_trace.h`, `include/prefetch.h`, `include/render_doc.h`, `include/render_policy.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/tab.h`, `include/text_shape.h`, `include/tls_impersonate.h`, `include/ui.h`, `include/url.h`, `include/webcaps.h`, `include/webext_store.h`, `include/webfont.h`, `include/webfont_load.h`, `include/wl_display.h`

## src/gl_wire.c
- Doc: blob_kind: Argument kinds, one char per argument: i any 32 bits   f float bits   n id 1..MAX   z...
- Layer: utility
- Language: c
- Symbols:
  - `op_def` (struct, line 16)
  - `blob_kind` (enum, line 14)
  - `any_of` (function, line 105) `static int any_of(uint32_t v, const uint32_t *set, size_t n)`
  - `in_set` (function, line 112) `static int in_set(char k, uint32_t v)`
  - `arg_ok` (function, line 155) `static glw_status arg_ok(char k, uint32_t v)`
  - `rd32` (function, line 174) `static uint32_t rd32(const uint8_t *p)`
  - `wr32` (function, line 177) `static void wr32(uint8_t *p, uint32_t v)`
  - `glw_image_bytes` (function, line 181) `size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type)`
  - `glw_uniform_comps` (function, line 206) `uint32_t glw_uniform_comps(uint32_t kind)`
  - `glw_is_query` (function, line 211) `int glw_is_query(uint16_t op)`
  - `has_nul` (function, line 213) `static int has_nul(const uint8_t *b, uint32_t n)`
  - `blob_ok` (function, line 219) `static glw_status blob_ok(const glw_cmd *c)`
  - `glw_next` (function, line 245) `int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out)`
  - `glw_read_hdr` (function, line 280) `glw_status glw_read_hdr(const uint8_t *buf, size_t len, glw_hdr *out)`
  - `glw_write_hdr` (function, line 291) `void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h)`
  - `glw_check` (function, line 295) `glw_status glw_check(const uint8_t *buf, size_t len, uint32_t *queries)`
  - `grow` (function, line 311) `static int grow(uint8_t **buf, size_t *cap, size_t need)`
  - `glw_append` (function, line 322) `glw_status glw_append(uint8_t **buf, size_t *len, size_t *cap, uint16_t op,
                     ...`
  - `glw_reply_next` (function, line 343) `int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out)`
  - `glw_reply_append` (function, line 359) `glw_status glw_reply_append(uint8_t **buf, size_t *len, size_t *cap, uint32_t seq, int32_t value,...`
  - `feedback` (function, line 115) `* transform feedback (out of scope) */ case 'T': return ANY(v, 0x8892, 0x8893, 0x8F36, 0x8F37, 0x8A11);`
  - `ANY` (macro, line 109) `#define ANY(v, ...)`
- Depends on: `include/gl_wire.h`

## src/gpu_exec.c
- Doc: canvas_storage: } eglMakeCurrent(x->dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT); if...
- Layer: utility
- Language: c
- Symbols:
  - `ulocation` (struct, line 29)
  - `gctx` (struct, line 31)
  - `gpu_exec` (struct, line 44)
  - `loc` (type_alias, line 28) `typedef struct ulocation { GLint loc;`
  - `live` (type_alias, line 30) `typedef struct gctx { int live;`
  - `has_ext` (function, line 49) `static int has_ext(const char *list, const char *name)`
  - `gpu_exec_open` (function, line 57) `gpu_exec *gpu_exec_open(void)`
  - `ctx_free` (function, line 76) `static void ctx_free(gpu_exec *x, gctx *c)`
  - `gpu_exec_close` (function, line 88) `void gpu_exec_close(gpu_exec *x)`
  - `canvas_storage` (function, line 96) `static int canvas_storage(gctx *c, uint32_t w, uint32_t h)`
  - `ctx_get` (function, line 123) `static gctx *ctx_get(gpu_exec *x, const glw_hdr *h)`
  - `raise_err` (function, line 154) `static void raise_err(gctx *c, GLenum e)`
  - `obj` (function, line 157) `static GLuint obj(gctx *c, int k, uint32_t id)`
  - `fbits` (function, line 163) `static float fbits(uint32_t v)`
  - `reply` (function, line 165) `static int reply(uint8_t **r, size_t *n, size_t *cap, uint32_t seq, int32_t v, const void *b, uin...`
  - `attribs_backed` (function, line 182) `static int attribs_backed(gctx *c)`
  - `elements_backed` (function, line 193) `static int elements_backed(gctx *c)`
  - `do_uniform` (function, line 200) `static void do_uniform(gctx *c, const glw_cmd *m)`
  - `name_of` (function, line 233) `static void name_of(const glw_cmd *m, char out[GLW_MAX_NAME + 1])`
  - `read_rgba` (function, line 239) `static int read_rgba(gctx *c, GLint x0, GLint y0, uint32_t w, uint32_t h, int canvas, uint8_t **out)`
  - `present` (function, line 252) `static int present(gctx *c, uint8_t **r, size_t *rn, size_t *rcap, uint32_t seq)`
  - `fbo_target_bind` (function, line 275) `static GLenum fbo_target_bind(gctx *c, uint32_t target, uint32_t id)`
  - `take_error` (function, line 286) `static GLenum take_error(gctx *c)`
  - `gpu_exec_run` (function, line 293) `int gpu_exec_run(gpu_exec *x, const uint8_t *s, size_t len, uint8_t **r, size_t *rn, size_t *rcap)`
  - `process` (function, line 3) `* the GPU process (or in-process in its test). Page ids are never GL names: each context maps * them through its own...`
  - `_POSIX_C_SOURCE` (macro, line 15) `#define _POSIX_C_SOURCE`
  - `CREATE` (macro, line 308) `#define CREATE(KIND, GEN)`
  - `DELETE` (macro, line 310) `#define DELETE(KIND, DEL)`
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
  - `now_ms` (function, line 173) `static int64_t now_ms(void)`
  - `rd_deadline` (function, line 180) `static int rd_deadline(int fd, void *b, size_t n, int64_t deadline)`
  - `gpu_client_exec` (function, line 198) `gpu_status gpu_client_exec(gpu_client *g, const uint8_t *stream, size_t len,
                    ...`
  - `denylist` (function, line 55) `* seccomp denylist (no connect, bind, listen, accept, no non-AF_UNIX socket). */ (void)os_no_dump();`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/gl_wire.h`, `include/gpu_proc.h`, `include/os_sandbox.h`

## src/group_index.c
- Doc: group_index (gi_) -- spec/group_index.md.
- Layer: utility
- Language: c
- Symbols:
  - `key_ok` (function, line 6) `static int key_ok(int k, size_t nkeys)`
  - `gi_build` (function, line 10) `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items)`
- Depends on: `include/group_index.h`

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
  - `table_probe` (function, line 38) `static size_t table_probe(const hb_table *t, const char *key, size_t klen)`
  - `table_grow` (function, line 49) `static int table_grow(hb_table *t, size_t newcap)`
  - `table_insert` (function, line 71) `static int table_insert(hb_table *t, const char *key, size_t klen)`
  - `table_contains` (function, line 92) `static int table_contains(const hb_table *t, const char *key)`
  - `table_free` (function, line 98) `static void table_free(hb_table *t)`
  - `lower` (function, line 107) `static char lower(char c)`
  - `is_ip_token` (function, line 113) `static int is_ip_token(const char *s, size_t n)`
  - `is_domain_char` (function, line 122) `static int is_domain_char(char c)`
  - `hb_new` (function, line 144) `hb_set *hb_new(void)`
  - `hb_free` (function, line 149) `void hb_free(hb_set *s)`
  - `hb_load` (function, line 156) `hb_status hb_load(hb_set *s, const char *text, hb_list list)`
  - `hb_check` (function, line 193) `hb_decision hb_check(const hb_set *s, const char *host)`
  - `hb_check_subresource` (function, line 218) `hb_decision hb_check_subresource(const hb_set *s, const char *host, int page_trusted)`
  - `hb_is_allowlisted` (function, line 223) `int hb_is_allowlisted(const hb_set *s, const char *host)`
  - `hb_count` (function, line 243) `size_t hb_count(const hb_set *s, hb_list list)`
  - `HB_MAX_HOST` (macro, line 19) `#define HB_MAX_HOST`
  - `HB_INIT_CAP` (macro, line 20) `#define HB_INIT_CAP`
- Depends on: `include/hostblock.h`, `include/util.h`

## src/hostedit.c
- Doc: valid_host: #include "hostedit.h" #include <string.h> static char he_lower(char c) { return (c...
- Layer: utility
- Language: c
- Symbols:
  - `suggest_ctx` (struct, line 136)
  - `he_lower` (function, line 12) `static char he_lower(char c)`
  - `is_label_char` (function, line 16) `static int is_label_char(char c)`
  - `valid_host` (function, line 22) `static int valid_host(const char *host, size_t n)`
  - `he_make_line` (function, line 41) `he_status he_make_line(const char *host, char *out, size_t cap)`
  - `is_ip_token` (function, line 67) `static int is_ip_token(const char *ts, const char *te)`
  - `he_scan` (function, line 80) `static int he_scan(const char *text, int (*fn)(const char *, size_t, void *), void *ctx)`
  - `has_host_cb` (function, line 105) `static int has_host_cb(const char *ts, size_t tl, void *ctx)`
  - `he_text_has_host` (function, line 109) `int he_text_has_host(const char *text, const char *host)`
  - `contains_ci` (function, line 115) `static int contains_ci(const char *hs, size_t hl, const char *needle)`
  - `starts_with_ci` (function, line 128) `static int starts_with_ci(const char *hs, size_t hl, const char *pfx)`
  - `suggest_cb` (function, line 144) `static int suggest_cb(const char *ts, size_t tl, void *vctx)`
  - `he_suggest` (function, line 164) `int he_suggest(const char *text, const char *query,
               char results[][HE_MAX_HOST + 1...`
  - `he_cdn_kind` (function, line 173) `he_cdn_kind_t he_cdn_kind(const char *url)`
- Depends on: `include/hostedit.h`

## src/html_parse.c
- Doc: node_next: }; /* --- helpers --- static char *dup_bytes(const lxb_char_t *src, size_t len) { if...
- Layer: utility
- Language: c
- Symbols:
  - `hp_document` (struct, line 21)
  - `dup_bytes` (function, line 27) `static char *dup_bytes(const lxb_char_t *src, size_t len)`
  - `node_next` (function, line 37) `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)`
  - `attr_is_event_handler` (function, line 47) `static int attr_is_event_handler(const lxb_dom_attr_t *attr)`
  - `node_is_script` (function, line 54) `static int node_is_script(const lxb_dom_node_t *node)`
  - `strip_scripts` (function, line 60) `static void strip_scripts(lxb_html_document_t *document)`
  - `type_is` (function, line 100) `static int type_is(const lxb_char_t *t, size_t len, const char *word)`
  - `type_is_module` (function, line 117) `static int type_is_module(const lxb_char_t *t, size_t len)`
  - `type_is_javascript` (function, line 124) `static int type_is_javascript(const lxb_char_t *t, size_t len)`
  - `script_classify` (function, line 139) `static int script_classify(const lxb_dom_node_t *n,
                           const lxb_char_t *...`
  - `hp_extract_script_list` (function, line 180) `hp_script *hp_extract_script_list(const hp_document *doc, size_t *out_count)`
  - `hp_free_scripts` (function, line 259) `void hp_free_scripts(hp_script *scripts, size_t count)`
  - `attr_has_token_ci` (function, line 272) `static int attr_has_token_ci(const lxb_char_t *val, size_t vlen, const char *needle)`
  - `link_is_stylesheet` (function, line 293) `static int link_is_stylesheet(lxb_dom_element_t *el, const lxb_char_t **href, size_t *hlen,
     ...`
  - `hp_extract_stylesheets` (function, line 312) `hp_stylesheet *hp_extract_stylesheets(const hp_document *doc, size_t *out_count)`
  - `hp_free_stylesheets` (function, line 341) `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count)`
  - `strip_event_handlers` (function, line 347) `static void strip_event_handlers(lxb_html_document_t *document)`
  - `hp_config_default` (function, line 370) `hp_config hp_config_default(void)`
  - `hp_validate_input` (function, line 379) `hp_status hp_validate_input(const char *html, size_t len, const hp_config *cfg)`
  - `hp_parse` (function, line 389) `hp_status hp_parse(const char *html, size_t len, const hp_config *cfg, hp_document **out)`
  - `hp_element_count` (function, line 425) `size_t hp_element_count(const hp_document *doc)`
  - `hp_script_count` (function, line 435) `size_t hp_script_count(const hp_document *doc)`
  - `hp_event_handler_count` (function, line 445) `size_t hp_event_handler_count(const hp_document *doc)`
  - `hp_extract_text` (function, line 461) `char *hp_extract_text(const hp_document *doc, size_t *out_len)`
  - `hp_get_title` (function, line 480) `char *hp_get_title(const hp_document *doc, size_t *out_len)`
  - `hp_free` (function, line 495) `void hp_free(char *buf)`
  - `hp_document_free` (function, line 499) `void hp_document_free(hp_document *doc)`
  - `hp_document_root` (function, line 505) `const void *hp_document_root(const hp_document *doc)`
  - `hp_line_of` (function, line 510) `size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from)`
  - `lxb_dom_element_has_attribute` (function, line 251) `&& lxb_dom_element_has_attribute(sel, (const lxb_char_t *)"nomodule", 8);`
  - `_POSIX_C_SOURCE` (macro, line 9) `#define _POSIX_C_SOURCE`
- Depends on: `include/dom.h`, `include/html_parse.h`, `include/util.h`

## src/http_cache.c
- Doc: days_from_civil: #define HC_MAGIC      "FHC1\n" #define HC_NAME_HEX   64u #define HC_EVICT_EVERY...
- Layer: presentation
- Language: c
- Symbols:
  - `hc_store` (struct, line 146)
  - `ent` (struct, line 397)
  - `days_in_month` (function, line 39) `static int days_in_month(int y, int m)`
  - `days_from_civil` (function, line 46) `static long days_from_civil(int y, int m, int d)`
  - `hc_parse_http_date` (function, line 55) `time_t hc_parse_http_date(const char *s)`
  - `cc_find` (function, line 74) `static int cc_find(const char *cc, const char *name, const char **val)`
  - `cc_max_age` (function, line 92) `static int cc_max_age(const char *cc, long *out)`
  - `hc_storable` (function, line 107) `int hc_storable(long http_code, const hc_meta *m, size_t body_len)`
  - `hc_lifetime` (function, line 115) `long hc_lifetime(const hc_meta *m)`
  - `hc_classify` (function, line 136) `hc_class hc_classify(const hc_meta *m, time_t now)`
  - `hex_of` (function, line 155) `static void hex_of(const uint8_t *b, size_t n, char *out)`
  - `entry_path` (function, line 162) `static int entry_path(const hc_store *s, char kind, const char *partition, const char *url,
     ...`
  - `remove_entries` (function, line 180) `static void remove_entries(const char *dir)`
  - `write_atomic` (function, line 192) `static int write_atomic(const char *path, const uint8_t *data, size_t len)`
  - `read_file` (function, line 208) `static uint8_t *read_file(const char *path, size_t max, size_t *len)`
  - `hc_open` (function, line 230) `hc_status hc_open(hc_store **out, const char *dir, const uint8_t wrap[LS_KEY_LEN])`
  - `hc_close` (function, line 279) `void hc_close(hc_store *s)`
  - `hc_body_free` (function, line 287) `void hc_body_free(uint8_t *body, size_t len)`
  - `has_nl` (function, line 293) `static int has_nl(const char *s)`
  - `meta_ok` (function, line 295) `static int meta_ok(const hc_meta *m)`
  - `store_entry` (function, line 302) `static hc_status store_entry(hc_store *s, const char *path, const hc_meta *m,
                   ...`
  - `load_entry` (function, line 327) `static hc_status load_entry(hc_store *s, const char *path, hc_meta *m, uint8_t **body,
          ...`
  - `get_locked` (function, line 385) `static hc_status get_locked(hc_store *s, const char *partition, const char *url, hc_meta *meta,
 ...`
  - `evict` (function, line 396) `static void evict(hc_store *s)`
  - `put_locked` (function, line 434) `static hc_status put_locked(hc_store *s, const char *partition, const char *url, const hc_meta *m...`
  - `redirect_put_locked` (function, line 446) `static hc_status redirect_put_locked(hc_store *s, const char *from, const char *to, time_t now)`
  - `redirect_get_locked` (function, line 459) `static hc_status redirect_get_locked(hc_store *s, const char *from, time_t now, char *out, size_t...`
  - `hc_clear` (function, line 473) `void hc_clear(hc_store *s)`
  - `hc_get` (function, line 480) `hc_status hc_get(hc_store *s, const char *partition, const char *url, hc_meta *meta,
            ...`
  - `hc_put` (function, line 489) `hc_status hc_put(hc_store *s, const char *partition, const char *url, const hc_meta *meta,
      ...`
  - `hc_redirect_put` (function, line 498) `hc_status hc_redirect_put(hc_store *s, const char *from, const char *to, time_t now)`
  - `hc_redirect_get` (function, line 506) `hc_status hc_redirect_get(hc_store *s, const char *from, time_t now, char *out, size_t cap)`
  - `_POSIX_C_SOURCE` (macro, line 7) `#define _POSIX_C_SOURCE`
  - `HC_KEY_FILE` (macro, line 31) `#define HC_KEY_FILE`
  - `HC_MAGIC` (macro, line 32) `#define HC_MAGIC`
  - `HC_NAME_HEX` (macro, line 33) `#define HC_NAME_HEX`
  - `HC_EVICT_EVERY` (macro, line 34) `#define HC_EVICT_EVERY`
  - `HC_MAX_AGE_CAP` (macro, line 35) `#define HC_MAX_AGE_CAP`
- Depends on: `include/disk_store.h`, `include/http_cache.h`, `include/pq_seal.h`


Next: [KB_src_p7.md](KB_src_p7.md)
