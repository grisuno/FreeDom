# Symbols (page 21 of 41)
Previous: [SYMBOLS_p20.md](SYMBOLS_p20.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `clean_action` | function | `src/form.c:77` | `static int clean_action(const char *action, char *out, size_t outsz)` |
| `copy_fit` | function | `src/form.c:68` | `static int copy_fit(char *dst, size_t dstsz, const char *src)` |
| `enc_component` | function | `src/form.c:27` | `static int enc_component(const char *s, char *out, size_t outsz, size_t *pos)` |
| `fm_build` | function | `src/form.c:122` | `fm_status fm_build(const char *base, const char *action, fm_method method,                    con...` |
| `fm_encode` | function | `src/form.c:45` | `fm_status fm_encode(const fm_field *fields, size_t n,                     char *out, size_t outsz...` |
| `fm_multipart` | function | `src/form.c:244` | `fm_status fm_multipart(const fm_part *parts, size_t n, const char *boundary, char **out, size_t *...` |
| `fm_multipart_type` | function | `src/form.c:280` | `fm_status fm_multipart_type(const char *body, size_t len, char *out, size_t cap)` |
| `mp_buf` | struct | `src/form.c:198` | `` |
| `mp_put` | function | `src/form.c:200` | `static void mp_put(mp_buf *b, const char *s, size_t n)` |
| `mp_str` | function | `src/form.c:215` | `static void mp_str(mp_buf *b, const char *s)` |
| `mp_text` | function | `src/form.c:218` | `static void mp_text(mp_buf *b, const char *s, int quoted)` |
| `mp_type` | function | `src/form.c:238` | `static const char *mp_type(const char *t)` |
| `put_char` | function | `src/form.c:19` | `static int put_char(char *out, size_t outsz, size_t *pos, char c)` |
| `resolve_target` | function | `src/form.c:103` | `static fm_block_reason resolve_target(const char *base, const char *act,                         ...` |
| `strip_query` | function | `src/form.c:95` | `static void strip_query(char *url)` |
| `fbk_add` | function | `src/frame_broker.c:67` | `int fbk_add(fbk_table *t, int parent, const char *url, int *out_id)` |
| `fbk_init` | function | `src/frame_broker.c:54` | `int fbk_init(fbk_table *t, const char *top_url)` |
| `fbk_origin` | function | `src/frame_broker.c:108` | `const char *fbk_origin(const fbk_table *t, int id)` |
| `fbk_origin_of` | function | `src/frame_broker.c:15` | `int fbk_origin_of(const char *url, char *out, size_t cap)` |
| `fbk_remove` | function | `src/frame_broker.c:92` | `void fbk_remove(fbk_table *t, int id)` |
| `fbk_route` | function | `src/frame_broker.c:122` | `fbk_verdict fbk_route(const fbk_table *t, int from, fbk_rel rel, int child,                      ...` |
| `fbk_serial` | function | `src/frame_broker.c:104` | `int fbk_serial(const fbk_table *t, int id)` |
| `fbk_set_url` | function | `src/frame_broker.c:87` | `int fbk_set_url(fbk_table *t, int id, const char *url)` |
| `fbk_target_admits` | function | `src/frame_broker.c:112` | `int fbk_target_admits(const char *target, const char *snd, const char *recv)` |
| `host_char_ok` | function | `src/frame_broker.c:11` | `static int host_char_ok(char c)` |
| `lc` | function | `src/frame_broker.c:9` | `static char lc(char c)` |
| `live` | function | `src/frame_broker.c:63` | `static int live(const fbk_table *t, int id)` |
| `FC_DEFAULT_INTERVAL_MS` | macro | `src/frame_clock.c:8` | `#define FC_DEFAULT_INTERVAL_MS` |
| `fc_interval_ms` | function | `src/frame_clock.c:26` | `int fc_interval_ms(const fc_clock *c)` |
| `fc_needs_tick` | function | `src/frame_clock.c:21` | `int fc_needs_tick(const fc_clock *c)` |
| `fc_set_active` | function | `src/frame_clock.c:16` | `void fc_set_active(fc_clock *c, int active)` |
| `FH_MAX_NAVS` | macro | `src/frame_host.c:118` | `#define FH_MAX_NAVS` |
| `FH_SERIAL_BASE` | macro | `src/frame_host.c:116` | `#define FH_SERIAL_BASE` |
| `_POSIX_C_SOURCE` | macro | `src/frame_host.c:1` | `#define _POSIX_C_SOURCE` |
| `apply_ops` | function | `src/frame_host.c:763` | `static void apply_ops(fh_host *h, int from, const tab_ws_op *ops, size_t n)` |
| `collect_jobs` | function | `src/frame_host.c:656` | `static int collect_jobs(fh_host *h)` |
| `deliver_to` | function | `src/frame_host.c:433` | `static void deliver_to(fh_host *h, int dest, const char *msg, size_t ml);` |
| `embed_ok` | function | `src/frame_host.c:271` | `static int embed_ok(const fh_job *j, const char *hdrs, const char *csp)` |
| `fh_apply_top` | function | `src/frame_host.c:805` | `void fh_apply_top(fh_host *h, const tab_page *page)` |
| `fh_console` | function | `src/frame_host.c:906` | `const fb_buffer *fh_console(const fh_host *h)` |
| `fh_count` | function | `src/frame_host.c:418` | `int fh_count(const fh_host *h)` |
| `fh_engine_at` | function | `src/frame_host.c:916` | `void *fh_engine_at(const fh_host *h, int i)` |
| `fh_frame_engine` | function | `src/frame_host.c:920` | `void *fh_frame_engine(const fh_host *h, const char *url)` |
| `fh_frame_uid` | function | `src/frame_host.c:946` | `uint32_t fh_frame_uid(const fh_host *h, const char *url)` |
| `fh_frame_video` | function | `src/frame_host.c:925` | `const char *fh_frame_video(const fh_host *h, const char *url)` |
| `fh_frame_view` | function | `src/frame_host.c:908` | `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out)` |
| `fh_free` | function | `src/frame_host.c:402` | `void fh_free(fh_host *h)` |
| `fh_generation` | function | `src/frame_host.c:904` | `unsigned fh_generation(const fh_host *h)` |
| `fh_host` | struct | `src/frame_host.c:88` | `` |
| `fh_job` | struct | `src/frame_host.c:30` | `` |
| `fh_name_url` | function | `src/frame_host.c:571` | `const char *fh_name_url(const char *name)` |
| `fh_new` | function | `src/frame_host.c:191` | `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx,                 fh_top_...` |
| `fh_set_async` | function | `src/frame_host.c:672` | `void fh_set_async(fh_host *h, int on)` |
| `fh_set_cookie_jar` | function | `src/frame_host.c:208` | `void fh_set_cookie_jar(fh_host *h, tab_cookie_fn fn)` |
| `fh_set_extensions` | function | `src/frame_host.c:204` | `void fh_set_extensions(fh_host *h, const struct wxs_store *s)` |
| `fh_set_geometry` | function | `src/frame_host.c:849` | `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g)` |
| `fh_set_layout` | function | `src/frame_host.c:210` | `void fh_set_layout(fh_host *h, fh_layout_fn fn, void *ctx)` |
| `fh_set_media_decoder` | function | `src/frame_host.c:220` | `void fh_set_media_decoder(fh_host *h, tab_media_fn fn, tab_pcm_fn pcm)` |
| `fh_set_media_engine` | function | `src/frame_host.c:226` | `void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close)` |
| `fh_set_port_hook` | function | `src/frame_host.c:1007` | `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid)` |
| `fh_set_text` | function | `src/frame_host.c:216` | `void fh_set_text(fh_host *h, tab_text_fn fn)` |
| `fh_set_window_hooks` | function | `src/frame_host.c:932` | `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx)` |
| `fh_slot` | struct | `src/frame_host.c:63` | `` |
| `fh_tick` | function | `src/frame_host.c:883` | `int fh_tick(fh_host *h, int elapsed_ms)` |
| `fh_window_busy` | function | `src/frame_host.c:1014` | `int fh_window_busy(fh_host *h, uint32_t uid)` |
| `fh_window_click` | function | `src/frame_host.c:961` | `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node)` |
| `fh_window_click_at` | function | `src/frame_host.c:965` | `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y)` |
| `fh_window_event` | function | `src/frame_host.c:1019` | `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len)` |
| `fh_window_key` | function | `src/frame_host.c:992` | `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text)` |
| `fh_window_mouse` | function | `src/frame_host.c:978` | `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types,               ...` |
| `fh_window_tab` | function | `src/frame_host.c:956` | `tab *fh_window_tab(const fh_host *h, uint32_t uid)` |
| `fh_window_uids` | function | `src/frame_host.c:425` | `size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap)` |
| `fh_window_url` | function | `src/frame_host.c:951` | `const char *fh_window_url(const fh_host *h, uint32_t uid)` |
| `find_child` | function | `src/frame_host.c:565` | `static int find_child(const fh_host *h, int parent, int token)` |
| `frame_leaves` | function | `src/frame_host.c:448` | `static void frame_leaves(fh_host *h, int id)` |
| `frame_name` | function | `src/frame_host.c:599` | `static char *frame_name(const fh_host *h, int id, const char *url)` |
| `frame_names` | function | `src/frame_host.c:513` | `static char *frame_names(const fh_host *h, int id)` |
| `frame_origin_url` | function | `src/frame_host.c:461` | `static const char *frame_origin_url(unsigned keeps, const char *url)` |
| `frame_result` | function | `src/frame_host.c:161` | `static void frame_result(fh_host *h, int id, tab_page *pg)` |
| `frame_wants` | function | `src/frame_host.c:123` | `static void frame_wants(fh_slot *sl, const char *target, const char *body, size_t bl)` |
| `integrate` | function | `src/frame_host.c:467` | `static void integrate(fh_host *h, fh_job *j)` |
| `job_abandon` | function | `src/frame_host.c:370` | `static void job_abandon(fh_job *j)` |
| `job_destroy` | function | `src/frame_host.c:255` | `static void job_destroy(fh_job *j)` |
| `job_layout` | function | `src/frame_host.c:280` | `static int job_layout(void *ctx, const pv_view *view, jg_table *out)` |
| `job_main` | function | `src/frame_host.c:358` | `static void *job_main(void *arg)` |
| `job_run` | function | `src/frame_host.c:295` | `static void job_run(fh_job *j)` |
| `job_viewport` | function | `src/frame_host.c:286` | `static void job_viewport(fh_job *j)` |
| `mu` | type_alias | `src/frame_host.c:30` | `typedef struct fh_job { pthread_mutex_t mu;` |
| `names_changed` | function | `src/frame_host.c:540` | `static void names_changed(fh_host *h)` |
| `post_op` | function | `src/frame_host.c:705` | `static void post_op(fh_host *h, int from, const tab_ws_op *op)` |
| `reap` | function | `src/frame_host.c:382` | `static void reap(fh_host *h)` |
| `sandbox_page` | function | `src/frame_host.c:155` | `static void sandbox_page(unsigned keeps, tab_page *pg)` |
| `settle_frame` | function | `src/frame_host.c:180` | `static void settle_frame(fh_host *h, int id)` |
| `slot_close_engine` | function | `src/frame_host.c:233` | `static void slot_close_engine(fh_host *h, fh_slot *sl)` |
| `slot_named` | function | `src/frame_host.c:578` | `static int slot_named(const fh_host *h, const char *name)` |
| `slot_of_uid` | function | `src/frame_host.c:939` | `static int slot_of_uid(const fh_host *h, uint32_t uid)` |
| `slot_release_view` | function | `src/frame_host.c:238` | `static void slot_release_view(fh_slot *sl)` |
| `start_nav` | function | `src/frame_host.c:871` | `static int start_nav(fh_host *h, int i)` |
| `sync_names` | function | `src/frame_host.c:544` | `static void sync_names(fh_host *h, int id)` |
| `thread` | function | `src/frame_host.c:28` | `* thread (fh_set_async);` |
| `tick_frame` | function | `src/frame_host.c:813` | `static int tick_frame(fh_host *h, int i, int elapsed_ms)` |
| `token_seen_by` | function | `src/frame_host.c:678` | `static int token_seen_by(const fh_host *h, int dest, int from)` |
| `uid_of` | function | `src/frame_host.c:684` | `static uint32_t uid_of(const fh_host *h, int id)` |
| `frp_embed_ok` | function | `src/frame_policy.c:47` | `int frp_embed_ok(const char *hdrs, const char *csp, const char *self, const char *const *ancestor...` |
| `frp_sandbox` | function | `src/frame_policy.c:55` | `unsigned frp_sandbox(const char *tokens, size_t n)` |
| `frp_sandbox_csp` | function | `src/frame_policy.c:70` | `unsigned frp_sandbox_csp(const char *csp)` |
| `same_text` | function | `src/frame_policy.c:15` | `static int same_text(span a, span b)` |
| `trim` | function | `src/frame_policy.c:9` | `static span trim(span s)` |
| `xfo_ok` | function | `src/frame_policy.c:23` | `static int xfo_ok(const char *hdrs, const char *self, const char *const *up, size_t n)` |
| `fb_buffer_at` | function | `src/freebug.c:105` | `const fb_entry *fb_buffer_at(const fb_buffer *b, size_t i)` |
| `fb_buffer_count` | function | `src/freebug.c:101` | `size_t fb_buffer_count(const fb_buffer *b)` |
| `fb_buffer_free` | function | `src/freebug.c:91` | `void fb_buffer_free(fb_buffer *b)` |
| `fb_buffer_init` | function | `src/freebug.c:15` | `void fb_buffer_init(fb_buffer *b)` |
| `fb_buffer_push` | function | `src/freebug.c:19` | `int fb_buffer_push(fb_buffer *b, int level, const char *text, size_t len)` |
| `fb_buffer_push_loc` | function | `src/freebug.c:23` | `int fb_buffer_push_loc(fb_buffer *b, int level, const char *text, size_t len,                    ...` |
| `fb_buffer_reset` | function | `src/freebug.c:78` | `void fb_buffer_reset(fb_buffer *b)` |
| `fb_level_name` | function | `src/freebug.c:110` | `const char *fb_level_name(int level)` |
| `whole` | function | `src/freebug.c:5` | `* FB_MAX_TOTAL_BYTES is dropped whole (overflow flag raised, prior entries kept);` |
| `BLOCKED` | function | `src/freedom.c:1151` | `* is BLOCKED (fail closed), never leaked over the clearnet. */ nr_route route = nr_route_for(url, global_net);` |
| `CSS_DROPS_REPORT_MAX` | macro | `src/freedom.c:185` | `#define CSS_DROPS_REPORT_MAX` |
| `EXIT_ERROR` | macro | `src/freedom.c:62` | `#define EXIT_ERROR` |
| `EXIT_OK` | macro | `src/freedom.c:61` | `#define EXIT_OK` |
| `EXIT_USAGE` | macro | `src/freedom.c:63` | `#define EXIT_USAGE` |
| `HL_FONT_MAX_BYTES` | macro | `src/freedom.c:683` | `#define HL_FONT_MAX_BYTES` |
| `HL_FONT_MAX_SHEETS` | macro | `src/freedom.c:682` | `#define HL_FONT_MAX_SHEETS` |
| `HL_JS_NAV_MAX` | macro | `src/freedom.c:1104` | `#define HL_JS_NAV_MAX` |
| `_DEFAULT_SOURCE` | macro | `src/freedom.c:10` | `#define _DEFAULT_SOURCE` |
| `_POSIX_C_SOURCE` | macro | `src/freedom.c:9` | `#define _POSIX_C_SOURCE` |
| `apply_as_gui` | function | `src/freedom.c:302` | `static void apply_as_gui(const char *top_url, int flag_js, int flag_css, int flag_images)` |
| `apply_identity` | function | `src/freedom.c:297` | `static void apply_identity(sf_config *cfg)` |
| `elsewhere` | function | `src/freedom.c:1208` | `* page whose script immediately forwards elsewhere (e.g. a search engine's  * JS-capability inter...` |
| `fetch_and_render_one` | function | `src/freedom.c:1108` | `static int fetch_and_render_one(const char *url, char **out_nav)` |
| `first` | function | `src/freedom.c:888` | `* always cleared first (fetch_and_render may paint several pages per      * process). A NULL top_...` |
| `gets` | function | `src/freedom.c:509` | `* gate a click gets (https-only, no downgrade, no foreign scheme), so relative * subresources work. Realm-routed...` |
| `headless_fetch` | function | `src/freedom.c:630` | `static int headless_fetch(void *ctx, const char *method, const char *url, const char *body, size_...` |
| `headless_fetch_hop` | function | `src/freedom.c:513` | `static int headless_fetch_hop(void *ctx, const char *method, const char *url,                    ...` |
| `headless_hop` | struct | `src/freedom.c:489` | `` |
| `headless_hop_ends` | function | `src/freedom.c:491` | `static int headless_hop_ends(void *ctx, const char *from, const char *to, const char *method, lon...` |
| `headless_load_hosts` | function | `src/freedom.c:276` | `static void headless_load_hosts(void)` |
| `hl_css_sink` | function | `src/freedom.c:707` | `static void hl_css_sink(void *vctx, const char *url,                         const char *body, si...` |
| `hl_font_fetch` | function | `src/freedom.c:746` | `static int hl_font_fetch(void *vctx, const char *url,                          int *out_status, c...` |
| `hl_font_stash` | struct | `src/freedom.c:685` | `` |
| `hl_font_stash_free` | function | `src/freedom.c:694` | `static void hl_font_stash_free(hl_font_stash *s)` |
| `hl_frame_top_msg` | function | `src/freedom.c:230` | `static void hl_frame_top_msg(void *ctx, const char *data, size_t len)` |
| `hl_frames` | struct | `src/freedom.c:225` | `` |
| `hl_layout` | struct | `src/freedom.c:755` | `` |
| `hl_measure` | function | `src/freedom.c:758` | `static int hl_measure(void *ctx, const pv_view *view, jg_table *out)` |
| `is_blank_text` | function | `src/freedom.c:340` | `static int is_blank_text(const char *s)` |
| `is_http_url` | function | `src/freedom.c:99` | `static int is_http_url(const char *s)` |
| `is_https_url` | function | `src/freedom.c:95` | `static int is_https_url(const char *s)` |
| `is_overlay_http` | function | `src/freedom.c:104` | `static int is_overlay_http(const char *s)` |
| `main` | function | `src/freedom.c:1493` | `int main(int argc, char **argv)` |
| `now_us` | function | `src/freedom.c:160` | `static uint64_t now_us(void)` |
| `only` | function | `src/freedom.c:955` | `* styling for the local render only (no network). --images enables image loading * AND rendering, including remote...` |
| `parent` | function | `src/freedom.c:1234` | `* gated by the parent (ln_resolve: a local target stays under the document's  * directory, a remo...` |
| `pool` | function | `src/freedom.c:874` | `* the pool (unconsumed results freed, in-flight fetches joined). */ tab_set_fetcher(t, headless_fetch, (void...` |
| `print_console` | function | `src/freedom.c:442` | `static void print_console(const fb_buffer *log)` |
| `print_css_drops` | function | `src/freedom.c:648` | `static void print_css_drops(const char *html, size_t len)` |
| `print_doc` | function | `src/freedom.c:353` | `static void print_doc(const rd_doc *doc)` |
| `print_dom` | function | `src/freedom.c:459` | `static void print_dom(const rd_doc *doc)` |
| `print_dom_css` | function | `src/freedom.c:474` | `static void print_dom_css(const rd_doc *doc)` |
| `print_usage` | function | `src/freedom.c:65` | `static void print_usage(FILE *fp, const char *prog)` |
| `read_file` | function | `src/freedom.c:258` | `static char *read_file(const char *path, size_t *out_len)` |
| `render_page` | function | `src/freedom.c:793` | `static int render_page(const char *html, size_t len, const char *top_url,                        ...` |
| `run_dump_video` | function | `src/freedom.c:1425` | `static int run_dump_video(const char *url)` |
| `run_ext_backgrounds` | function | `src/freedom.c:1446` | `static int run_ext_backgrounds(long ms)` |
| `run_headless` | function | `src/freedom.c:1277` | `static int run_headless(const char *target)` |
| `sf_reason` | function | `src/freedom.c:1086` | `static const char *sf_reason(sf_status ss)` |
| `timings_dump` | function | `src/freedom.c:174` | `static void timings_dump(void)` |
| `timings_enabled` | function | `src/freedom.c:170` | `static int timings_enabled(void)` |
| `timings_ensure_init` | function | `src/freedom.c:166` | `static void timings_ensure_init(void)` |
| `user_impersonate_enabled` | function | `src/freedom.c:251` | `static int user_impersonate_enabled(void)` |
| `video_fetch_with_fallback` | function | `src/freedom.c:1314` | `static sf_status video_fetch_with_fallback(const char *url, sf_config *cfg,                      ...` |
| `wc` | type_alias | `src/freedom.c:754` | `typedef struct hl_layout { wc_caps wc;` |
| `ANY` | macro | `src/gl_wire.c:158` | `#define ANY(v, ...)` |
| `any_of` | function | `src/gl_wire.c:154` | `static int any_of(uint32_t v, const uint32_t *set, size_t n)` |
| `arg_ok` | function | `src/gl_wire.c:243` | `static glw_status arg_ok(char k, uint32_t v)` |
| `blob_kind` | enum | `src/gl_wire.c:16` | `` |
| `blob_ok` | function | `src/gl_wire.c:335` | `static glw_status blob_ok(const glw_cmd *c)` |
| `glw_append` | function | `src/gl_wire.c:447` | `glw_status glw_append(uint8_t **buf, size_t *len, size_t *cap, uint16_t op,                      ...` |
| `glw_check` | function | `src/gl_wire.c:420` | `glw_status glw_check(const uint8_t *buf, size_t len, uint32_t *queries)` |
| `glw_image_bytes` | function | `src/gl_wire.c:275` | `size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type)` |
| `glw_is_query` | function | `src/gl_wire.c:315` | `int glw_is_query(uint16_t op)` |
| `glw_next` | function | `src/gl_wire.c:369` | `int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out)` |
| `glw_read_hdr` | function | `src/gl_wire.c:405` | `glw_status glw_read_hdr(const uint8_t *buf, size_t len, glw_hdr *out)` |
| `glw_reply_append` | function | `src/gl_wire.c:484` | `glw_status glw_reply_append(uint8_t **buf, size_t *len, size_t *cap, uint32_t seq, int32_t value,...` |
| `glw_reply_next` | function | `src/gl_wire.c:468` | `int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out)` |
| `glw_sized_format` | function | `src/gl_wire.c:181` | `int glw_sized_format(uint32_t ifmt, uint32_t *format, uint32_t *type)` |
| `glw_uniform_comps` | function | `src/gl_wire.c:310` | `uint32_t glw_uniform_comps(uint32_t kind)` |
| `glw_volume_bytes` | function | `src/gl_wire.c:303` | `size_t glw_volume_bytes(uint32_t w, uint32_t h, uint32_t d, uint32_t format, uint32_t type)` |
| `glw_write_hdr` | function | `src/gl_wire.c:416` | `void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h)` |
| `grow` | function | `src/gl_wire.c:436` | `static int grow(uint8_t **buf, size_t *cap, size_t need)` |
| `has_nul` | function | `src/gl_wire.c:317` | `static int has_nul(const uint8_t *b, uint32_t n)` |
| `in_set` | function | `src/gl_wire.c:191` | `static int in_set(char k, uint32_t v)` |
| `names_ok` | function | `src/gl_wire.c:323` | `static int names_ok(const uint8_t *b, uint32_t n, uint32_t count)` |
| `op_def` | struct | `src/gl_wire.c:18` | `` |
| `rd32` | function | `src/gl_wire.c:268` | `static uint32_t rd32(const uint8_t *p)` |
| `wr32` | function | `src/gl_wire.c:271` | `static void wr32(uint8_t *p, uint32_t v)` |
| `CREATE` | macro | `src/gpu_exec.c:553` | `#define CREATE(KIND, GEN)` |
| `DELETE` | macro | `src/gpu_exec.c:555` | `#define DELETE(KIND, DEL)` |
| `TFB_BUFFERS` | macro | `src/gpu_exec.c:33` | `#define TFB_BUFFERS` |
| `_POSIX_C_SOURCE` | macro | `src/gpu_exec.c:19` | `#define _POSIX_C_SOURCE` |
| `attribs_backed` | function | `src/gpu_exec.c:243` | `static int attribs_backed(gctx *c)` |
| `blocks_backed` | function | `src/gpu_exec.c:262` | `static int blocks_backed(gctx *c)` |
| `bound_buffer` | function | `src/gpu_exec.c:275` | `static GLuint bound_buffer(GLenum target)` |
| `bound_texture` | function | `src/gpu_exec.c:346` | `static uint32_t bound_texture(const gctx *c, GLenum target)` |
| `canvas_storage` | function | `src/gpu_exec.c:156` | `static int canvas_storage(gctx *c, uint32_t w, uint32_t h)` |
| `captured` | function | `src/gpu_exec.c:286` | `static int captured(const gctx *c, GLuint buf)` |
| `clip_axis` | function | `src/gpu_exec.c:411` | `static int clip_axis(int32_t *src, uint32_t *dst, uint32_t *len, uint32_t side)` |
| `copy_tex` | function | `src/gpu_exec.c:421` | `static void copy_tex(gctx *c, GLenum target, uint32_t level, uint32_t dx, uint32_t dy, uint32_t d...` |
| `ctx_free` | function | `src/gpu_exec.c:84` | `static void ctx_free(gpu_exec *x, gctx *c)` |
| `ctx_get` | function | `src/gpu_exec.c:181` | `static gctx *ctx_get(gpu_exec *x, const glw_hdr *h)` |
| `do_uniform` | function | `src/gpu_exec.c:439` | `static void do_uniform(gctx *c, const glw_cmd *m)` |
| `drawable` | function | `src/gpu_exec.c:320` | `static int drawable(gctx *c)` |
| `elements_backed` | function | `src/gpu_exec.c:254` | `static int elements_backed(gctx *c)` |
| `fbits` | function | `src/gpu_exec.c:224` | `static float fbits(uint32_t v)` |
| `fbo_target_bind` | function | `src/gpu_exec.c:520` | `static GLenum fbo_target_bind(gctx *c, uint32_t target, uint32_t id)` |
| `feedback_apart` | function | `src/gpu_exec.c:299` | `static int feedback_apart(gctx *c)` |
| `gctx` | struct | `src/gpu_exec.c:37` | `` |
| `gpu_exec` | struct | `src/gpu_exec.c:52` | `` |
| `gpu_exec_close` | function | `src/gpu_exec.c:96` | `void gpu_exec_close(gpu_exec *x)` |
| `gpu_exec_open` | function | `src/gpu_exec.c:65` | `gpu_exec *gpu_exec_open(void)` |
| `gpu_exec_run` | function | `src/gpu_exec.c:538` | `int gpu_exec_run(gpu_exec *x, const uint8_t *s, size_t len, uint8_t **r, size_t *rn, size_t *rcap)` |
| `has_ext` | function | `src/gpu_exec.c:57` | `static int has_ext(const char *list, const char *name)` |
| `integer_format` | function | `src/gpu_exec.c:129` | `static int integer_format(GLenum f)` |
| `live` | type_alias | `src/gpu_exec.c:36` | `typedef struct gctx { int live;` |
| `loc` | type_alias | `src/gpu_exec.c:34` | `typedef struct ulocation { GLint loc;` |
| `mip` | function | `src/gpu_exec.c:359` | `static uint32_t mip(uint32_t side, uint32_t level)` |
| `name_of` | function | `src/gpu_exec.c:478` | `static void name_of(const glw_cmd *m, char out[GLW_MAX_NAME + 1])` |
| `note_size` | function | `src/gpu_exec.c:354` | `static void note_size(gctx *c, GLenum target, uint32_t level, uint32_t w, uint32_t h)` |
| `obj` | function | `src/gpu_exec.c:218` | `static GLuint obj(gctx *c, int k, uint32_t id)` |
| `present` | function | `src/gpu_exec.c:497` | `static int present(gctx *c, uint8_t **r, size_t *rn, size_t *rcap, uint32_t seq)` |
| `process` | function | `src/gpu_exec.c:3` | `* the GPU process (or in-process in its test). Page ids are never GL names: each context maps * them through its own...` |
| `raise_err` | function | `src/gpu_exec.c:215` | `static void raise_err(gctx *c, GLenum e)` |
| `read_buffer` | function | `src/gpu_exec.c:331` | `static uint8_t *read_buffer(gctx *c, GLenum target, uint32_t off, uint32_t size)` |
| `read_rgba` | function | `src/gpu_exec.c:484` | `static int read_rgba(gctx *c, GLint x0, GLint y0, uint32_t w, uint32_t h, int canvas, uint8_t **out)` |
| `read_size` | function | `src/gpu_exec.c:381` | `static int read_size(const gctx *c, uint32_t *w, uint32_t *h)` |
| `reply` | function | `src/gpu_exec.c:226` | `static int reply(uint8_t **r, size_t *n, size_t *cap, uint32_t seq, int32_t v, const void *b, uin...` |
| `set_varyings` | function | `src/gpu_exec.c:323` | `static void set_varyings(GLuint p, const glw_cmd *m)` |
| `take_error` | function | `src/gpu_exec.c:531` | `static GLenum take_error(gctx *c)` |
| `ulocation` | struct | `src/gpu_exec.c:35` | `` |
| `upload_pair` | function | `src/gpu_exec.c:432` | `static int upload_pair(uint32_t ifmt, uint32_t *f, uint32_t *t)` |
| `zero_attached` | function | `src/gpu_exec.c:104` | `static void zero_attached(GLbitfield mask, int integer)` |
| `zero_renderbuffer` | function | `src/gpu_exec.c:134` | `static void zero_renderbuffer(GLenum f)` |
| `zero_storage` | function | `src/gpu_exec.c:362` | `static void zero_storage(gctx *c, GLenum target, uint32_t levels, uint32_t ifmt, uint32_t w, uint...` |
| `_GNU_SOURCE` | macro | `src/gpu_proc.c:6` | `#define _GNU_SOURCE` |
| `confine` | function | `src/gpu_proc.c:52` | `static int confine(void)` |
| `denylist` | function | `src/gpu_proc.c:55` | `* seccomp denylist (no connect, bind, listen, accept, no non-AF_UNIX socket). */ (void)os_no_dump();` |
| `gpu_client` | struct | `src/gpu_proc.c:108` | `` |
| `gpu_client_exec` | function | `src/gpu_proc.c:199` | `gpu_status gpu_client_exec(gpu_client *g, const uint8_t *stream, size_t len,                     ...` |
| `gpu_client_free` | function | `src/gpu_proc.c:140` | `void gpu_client_free(gpu_client *g)` |
| `gpu_client_new` | function | `src/gpu_proc.c:115` | `gpu_client *gpu_client_new(const char *exe)` |
| `gpu_client_reset` | function | `src/gpu_proc.c:128` | `void gpu_client_reset(gpu_client *g)` |
| `gpu_proc_main` | function | `src/gpu_proc.c:75` | `void gpu_proc_main(int in_fd, int out_fd)` |
| `now_ms` | function | `src/gpu_proc.c:174` | `static int64_t now_ms(void)` |
| `rd_all` | function | `src/gpu_proc.c:35` | `static int rd_all(int fd, void *b, size_t n)` |
| `rd_deadline` | function | `src/gpu_proc.c:181` | `static int rd_deadline(int fd, void *b, size_t n, int64_t deadline)` |
| `spawn` | function | `src/gpu_proc.c:147` | `static int spawn(gpu_client *g)` |
| `wr_all` | function | `src/gpu_proc.c:24` | `static int wr_all(int fd, const void *b, size_t n)` |
| `GTK_EPS` | macro | `src/grid_tracks.c:6` | `#define GTK_EPS` |
| `GTK_INF` | macro | `src/grid_tracks.c:5` | `#define GTK_INF` |
| `fr_size` | function | `src/grid_tracks.c:113` | `static double fr_size(const gtk_track *t, const double *base, size_t n, double space)` |
| `grow_to_limits` | function | `src/grid_tracks.c:131` | `static void grow_to_limits(double *base, const double *limit, size_t n, double free_px)` |
| `gtk_columns` | function | `src/grid_tracks.c:147` | `double gtk_columns(gtk_mode mode, double avail, size_t ncols, double gap,                    cons...` |
| `gtk_needs` | function | `src/grid_tracks.c:57` | `unsigned gtk_needs(gtk_mode mode, const int *track, const int *minv, size_t ntrack, size_t ncols,...` |
| `gtk_track` | struct | `src/grid_tracks.c:10` | `` |
| `hi` | type_alias | `src/grid_tracks.c:9` | `typedef struct gtk_track { size_kind lo, hi;` |
| `min_ask` | function | `src/grid_tracks.c:66` | `static double min_ask(const gtk_item *it, size_kind lo)` |
| `size_kind` | enum | `src/grid_tracks.c:8` | `` |
| `span_of` | function | `src/grid_tracks.c:72` | `static size_t span_of(const gtk_item *it, size_t ncols)` |
| `spanning_item` | function | `src/grid_tracks.c:80` | `static void spanning_item(const gtk_track *t, const gtk_item *it, size_t sp, double gap,         ...` |
| `track_of` | function | `src/grid_tracks.c:15` | `static gtk_track track_of(gtk_mode mode, double avail, const int *track, const int *minv,        ...` |
| `track_reads` | function | `src/grid_tracks.c:49` | `static unsigned track_reads(gtk_mode mode, gtk_track t)` |
| `gi_build` | function | `src/group_index.c:10` | `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items)` |
| `key_ok` | function | `src/group_index.c:6` | `static int key_ok(int k, size_t nkeys)` |
| `IN` | macro | `src/header_ops.c:20` | `#define IN(l, name, len)` |
| `ho_add` | function | `src/header_ops.c:44` | `int ho_add(char *block, size_t cap, ho_side side, char op, const char *name, size_t nl,          ...` |
| `ho_allowed` | function | `src/header_ops.c:32` | `int ho_allowed(ho_side side, char op, const char *name, size_t len)` |
| `ho_apply` | function | `src/header_ops.c:118` | `char *ho_apply(const char *lines, const char *block)` |
| `ho_cors_admits` | function | `src/header_ops.c:175` | `int ho_cors_admits(const char *lines, const char *origin)` |
| `ho_merge` | function | `src/header_ops.c:89` | `void ho_merge(char *dst, size_t cap, const char *src, int same_ext)` |
| `ho_next` | function | `src/header_ops.c:67` | `int ho_next(const char **p, ho_op *out)` |
| `ho_removes` | function | `src/header_ops.c:83` | `int ho_removes(const char *block, const char *name)` |
| `ho_value` | function | `src/header_ops.c:158` | `long ho_value(const char *lines, const char *name, char *out, size_t cap)` |
| `in_list` | function | `src/header_ops.c:15` | `static int in_list(const char *const *l, size_t n, const char *name, size_t len)` |
| `line_at` | function | `src/header_ops.c:110` | `static const char *line_at(const char *s, size_t *name_len)` |
| `low` | function | `src/header_ops.c:7` | `static char low(char c)` |
| `name_ok` | function | `src/header_ops.c:22` | `static int name_ok(const char *s, size_t n)` |
| `same` | function | `src/header_ops.c:9` | `static int same(const char *a, size_t n, const char *b, size_t m)` |
| `chain_of` | function | `src/hit_stack.c:18` | `static void chain_of(const hs_elem *e, size_t i, hs_chain *c)` |
| `hs_chain` | struct | `src/hit_stack.c:12` | `` |
| `hs_holds` | function | `src/hit_stack.c:57` | `int hs_holds(double w, double h, const double radius[4], double x, double y)` |
| `hs_key` | struct | `src/hit_stack.c:9` | `` |
| `hs_pick` | function | `src/hit_stack.c:88` | `size_t hs_pick(const hs_elem *e, size_t n, dom_node_id *out, size_t cap)` |
| `inside` | function | `src/hit_stack.c:72` | `static int inside(const hs_elem *e)` |
| `is_layer` | function | `src/hit_stack.c:14` | `static int is_layer(const hs_elem *e)` |
| `k` | type_alias | `src/hit_stack.c:11` | `typedef struct hs_chain { hs_key k[HS_MAX_CHAIN + 1];` |
| `key_cmp` | function | `src/hit_stack.c:42` | `static int key_cmp(const hs_key *a, const hs_key *b)` |
| `over` | function | `src/hit_stack.c:49` | `static int over(const hs_chain *a, const hs_chain *b)` |
| `rank` | type_alias | `src/hit_stack.c:9` | `typedef struct hs_key { int rank;` |
| `targetable` | function | `src/hit_stack.c:74` | `static int targetable(const hs_elem *e, size_t i)` |
| `HLS_HOST_MAX` | macro | `src/hls.c:305` | `#define HLS_HOST_MAX` |
| `HLS_TAG_MAX` | macro | `src/hls.c:32` | `#define HLS_TAG_MAX` |
| `HLS_TS_PACKET` | macro | `src/hls.c:277` | `#define HLS_TS_PACKET` |
| `HLS_TS_PROBE` | macro | `src/hls.c:278` | `#define HLS_TS_PROBE` |
| `_GNU_SOURCE` | macro | `src/hls.c:21` | `#define _GNU_SOURCE` |
| `_POSIX_C_SOURCE` | macro | `src/hls.c:22` | `#define _POSIX_C_SOURCE` |
| `authority_seen_before` | function | `src/hls.c:338` | `static int authority_seen_before(const hls_playlist *pl, size_t i, const char *a, size_t alen)` |
| `hls_mirror_url` | function | `src/hls.c:348` | `size_t hls_mirror_url(const hls_playlist *pl, const char *seg_abs, size_t k,                     ...` |
| `hls_parse` | function | `src/hls.c:85` | `hls_status hls_parse(const char *text, size_t len, hls_playlist **out)` |
| `hls_playlist_free` | function | `src/hls.c:266` | `void hls_playlist_free(hls_playlist *pl)` |
| `hls_resolve_url` | function | `src/hls.c:236` | `size_t hls_resolve_url(const char *base_url, const char *segment_url,                        char...` |
| `hls_segment_payload` | function | `src/hls.c:290` | `long hls_segment_payload(long http_code, const unsigned char *body, size_t len)` |
| `hls_select_variant` | function | `src/hls.c:215` | `size_t hls_select_variant(const hls_playlist *pl, int max_w, int max_h)` |
| `host_parts` | function | `src/hls.c:321` | `static int host_parts(const char *a, size_t alen, char host[HLS_HOST_MAX], char site[HLS_HOST_MAX...` |
| `https_authority` | function | `src/hls.c:309` | `static int https_authority(const char *url, const char **a, size_t *alen)` |
| `last_char` | function | `src/hls.c:43` | `static const char *last_char(const char *s, size_t n, int c)` |
| `name` | function | `src/hls.c:51` | `* attr is the attribute name (e.g. "BANDWIDTH=");` |
| `parse_attr_long` | function | `src/hls.c:53` | `static int parse_attr_long(const char *attrs, const char *end,                            const c...` |
| `parse_attr_resolution` | function | `src/hls.c:67` | `static void parse_attr_resolution(const char *attrs, const char *end,                            ...` |
| `ts_sync_at` | function | `src/hls.c:281` | `static int ts_sync_at(const unsigned char *b, size_t len, size_t off)` |
| `HCF_BIN_DIR` | macro | `src/host_conf.c:10` | `#define HCF_BIN_DIR` |
| `HCF_DATA_SUBDIR` | macro | `src/host_conf.c:11` | `#define HCF_DATA_SUBDIR` |
| `HCF_REPO_SUBDIR` | macro | `src/host_conf.c:12` | `#define HCF_REPO_SUBDIR` |
| `HCF_SELF_EXE` | macro | `src/host_conf.c:13` | `#define HCF_SELF_EXE` |
| `HCF_USER_SUBDIR` | macro | `src/host_conf.c:9` | `#define HCF_USER_SUBDIR` |
| `_DEFAULT_SOURCE` | macro | `src/host_conf.c:1` | `#define _DEFAULT_SOURCE` |
| `add_dir` | function | `src/host_conf.c:15` | `static void add_dir(hcf_dirs *out, const char *path)` |
| `hcf_load_allowlist` | function | `src/host_conf.c:102` | `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname)` |
| `hcf_load_filter` | function | `src/host_conf.c:91` | `hb_set *hcf_load_filter(const hcf_dirs *dirs)` |
| `hcf_search_dirs` | function | `src/host_conf.c:41` | `void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dirs *out)` |
| `hcf_search_dirs_from_env` | function | `src/host_conf.c:54` | `void hcf_search_dirs_from_env(hcf_dirs *out)` |
| `hcf_shipped_dir` | function | `src/host_conf.c:25` | `int hcf_shipped_dir(const char *exe, char *out, size_t cap)` |
| `load_into` | function | `src/host_conf.c:84` | `static void load_into(hb_set *s, const char *dir, const char *name, hb_list list)` |
| `read_conf` | function | `src/host_conf.c:63` | `static char *read_conf(const char *dir, const char *name)` |
| `HB_INIT_CAP` | macro | `src/hostblock.c:20` | `#define HB_INIT_CAP` |
| `HB_MAX_HOST` | macro | `src/hostblock.c:19` | `#define HB_MAX_HOST` |
| `count_one` | function | `src/hostblock.c:316` | `static int count_one(void *ctx, const char *domain)` |
| `google_cmp` | function | `src/hostblock.c:216` | `static int google_cmp(const void *k, const void *e)` |
| `google_country` | function | `src/hostblock.c:221` | `static int google_country(const char *s)` |
| `hb_check` | function | `src/hostblock.c:250` | `hb_decision hb_check(const hb_set *s, const char *host)` |
| `hb_check_subresource` | function | `src/hostblock.c:276` | `hb_decision hb_check_subresource(const hb_set *s, const char *host, int page_trusted)` |
| `hb_count` | function | `src/hostblock.c:322` | `size_t hb_count(const hb_set *s, hb_list list)` |
| `hb_each` | function | `src/hostblock.c:301` | `void hb_each(const hb_set *s, hb_list list, hb_visit fn, void *ctx)` |
| `hb_free` | function | `src/hostblock.c:156` | `void hb_free(hb_set *s)` |
| `hb_is_allowlisted` | function | `src/hostblock.c:281` | `int hb_is_allowlisted(const hb_set *s, const char *host)` |
| `hb_is_google` | function | `src/hostblock.c:230` | `int hb_is_google(const char *host)` |
| `hb_lists` | function | `src/hostblock.c:309` | `int hb_lists(const hb_set *s, hb_list list, const char *host)` |
| `hb_load` | function | `src/hostblock.c:165` | `hb_status hb_load(hb_set *s, const char *text, hb_list list)` |
| `hb_new` | function | `src/hostblock.c:151` | `hb_set *hb_new(void)` |
| `hb_refuse_google` | function | `src/hostblock.c:242` | `void hb_refuse_google(hb_set *s, int on)` |
| `hb_set` | struct | `src/hostblock.c:30` | `` |
| `hb_table` | struct | `src/hostblock.c:24` | `` |
| `is_domain_char` | function | `src/hostblock.c:129` | `static int is_domain_char(char c)` |
| `is_ip_token` | function | `src/hostblock.c:120` | `static int is_ip_token(const char *s, size_t n)` |
| `listed` | function | `src/hostblock.c:101` | `static int listed(const hb_set *s, hb_list list, const char *key)` |
| `lower` | function | `src/hostblock.c:114` | `static char lower(char c)` |
| `table_contains` | function | `src/hostblock.c:94` | `static int table_contains(const hb_table *t, const char *key)` |
| `table_free` | function | `src/hostblock.c:105` | `static void table_free(hb_table *t)` |
| `table_grow` | function | `src/hostblock.c:51` | `static int table_grow(hb_table *t, size_t newcap)` |
| `table_insert` | function | `src/hostblock.c:73` | `static int table_insert(hb_table *t, const char *key, size_t klen)` |
| `table_probe` | function | `src/hostblock.c:40` | `static size_t table_probe(const hb_table *t, const char *key, size_t klen)` |
| `vetoed` | function | `src/hostblock.c:246` | `static int vetoed(const hb_set *s, const char *host)` |
| `contains_ci` | function | `src/hostedit.c:170` | `static int contains_ci(const char *hs, size_t hl, const char *needle)` |
| `emit` | function | `src/hostedit.c:116` | `static int emit(char *out, size_t cap, size_t *n, const char *s, size_t l)` |
| `has_host_cb` | function | `src/hostedit.c:106` | `static int has_host_cb(const char *ts, size_t tl, void *ctx)` |
| `he_cdn_kind` | function | `src/hostedit.c:228` | `he_cdn_kind_t he_cdn_kind(const char *url)` |
| `he_lower` | function | `src/hostedit.c:12` | `static char he_lower(char c)` |
| `he_make_line` | function | `src/hostedit.c:41` | `he_status he_make_line(const char *host, char *out, size_t cap)` |
| `he_rewrite` | function | `src/hostedit.c:126` | `he_status he_rewrite(const char *text, const char *host, he_edit op, char *out, size_t cap)` |
| `he_scan` | function | `src/hostedit.c:80` | `static int he_scan(const char *text, int (*fn)(const char *, size_t, void *), void *ctx)` |
| `he_suggest` | function | `src/hostedit.c:219` | `int he_suggest(const char *text, const char *query,                char results[][HE_MAX_HOST + 1...` |
| `he_text_has_host` | function | `src/hostedit.c:110` | `int he_text_has_host(const char *text, const char *host)` |
| `is_blank` | function | `src/hostedit.c:124` | `static int is_blank(char c)` |
| `is_ip_token` | function | `src/hostedit.c:67` | `static int is_ip_token(const char *ts, const char *te)` |
| `is_label_char` | function | `src/hostedit.c:16` | `static int is_label_char(char c)` |
| `starts_with_ci` | function | `src/hostedit.c:183` | `static int starts_with_ci(const char *hs, size_t hl, const char *pfx)` |
| `suggest_cb` | function | `src/hostedit.c:199` | `static int suggest_cb(const char *ts, size_t tl, void *vctx)` |
| `suggest_ctx` | struct | `src/hostedit.c:191` | `` |
| `valid_host` | function | `src/hostedit.c:22` | `static int valid_host(const char *host, size_t n)` |
| `_POSIX_C_SOURCE` | macro | `src/html_parse.c:9` | `#define _POSIX_C_SOURCE` |
| `attr_has_token_ci` | function | `src/html_parse.c:285` | `static int attr_has_token_ci(const lxb_char_t *val, size_t vlen, const char *needle)` |
| `attr_is_event_handler` | function | `src/html_parse.c:49` | `static int attr_is_event_handler(const lxb_dom_attr_t *attr)` |
| `dup_bytes` | function | `src/html_parse.c:29` | `static char *dup_bytes(const lxb_char_t *src, size_t len)` |
| `hp_config_default` | function | `src/html_parse.c:427` | `hp_config hp_config_default(void)` |
| `hp_document` | struct | `src/html_parse.c:23` | `` |
| `hp_document_free` | function | `src/html_parse.c:556` | `void hp_document_free(hp_document *doc)` |
| `hp_document_root` | function | `src/html_parse.c:562` | `const void *hp_document_root(const hp_document *doc)` |
| `hp_element_count` | function | `src/html_parse.c:482` | `size_t hp_element_count(const hp_document *doc)` |
| `hp_event_handler_count` | function | `src/html_parse.c:502` | `size_t hp_event_handler_count(const hp_document *doc)` |
| `hp_extract_script_list` | function | `src/html_parse.c:182` | `hp_script *hp_extract_script_list(const hp_document *doc, size_t *out_count)` |
| `hp_extract_stylesheets` | function | `src/html_parse.c:325` | `hp_stylesheet *hp_extract_stylesheets(const hp_document *doc, size_t *out_count)` |
| `hp_extract_text` | function | `src/html_parse.c:518` | `char *hp_extract_text(const hp_document *doc, size_t *out_len)` |
| `hp_free` | function | `src/html_parse.c:552` | `void hp_free(char *buf)` |
| `hp_free_scripts` | function | `src/html_parse.c:270` | `void hp_free_scripts(hp_script *scripts, size_t count)` |
| `hp_free_stylesheets` | function | `src/html_parse.c:354` | `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count)` |
| `hp_get_title` | function | `src/html_parse.c:537` | `char *hp_get_title(const hp_document *doc, size_t *out_len)` |
| `hp_line_of` | function | `src/html_parse.c:567` | `size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from)` |
| `hp_meta_csp` | function | `src/html_parse.c:386` | `char *hp_meta_csp(const hp_document *doc, int *bad)` |
| `hp_parse` | function | `src/html_parse.c:446` | `hp_status hp_parse(const char *html, size_t len, const hp_config *cfg, hp_document **out)` |
| `hp_script_count` | function | `src/html_parse.c:492` | `size_t hp_script_count(const hp_document *doc)` |
| `hp_validate_input` | function | `src/html_parse.c:436` | `hp_status hp_validate_input(const char *html, size_t len, const hp_config *cfg)` |
| `link_is_stylesheet` | function | `src/html_parse.c:306` | `static int link_is_stylesheet(lxb_dom_element_t *el, const lxb_char_t **href, size_t *hlen,      ...` |
| `lxb_dom_element_has_attribute` | function | `src/html_parse.c:262` | `&& lxb_dom_element_has_attribute(sel, (const lxb_char_t *)"nomodule", 8);` |
| `metas_admit_handlers` | function | `src/html_parse.c:378` | `static int metas_admit_handlers(lxb_html_document_t *document)` |
| `next_meta_csp` | function | `src/html_parse.c:361` | `static const lxb_char_t *next_meta_csp(lxb_html_document_t *document, lxb_dom_node_t **at, size_t...` |
| `node_is_script` | function | `src/html_parse.c:56` | `static int node_is_script(const lxb_dom_node_t *node)` |
| `node_next` | function | `src/html_parse.c:39` | `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` |
| `script_classify` | function | `src/html_parse.c:141` | `static int script_classify(const lxb_dom_node_t *n,                            const lxb_char_t *...` |
| `strip_event_handlers` | function | `src/html_parse.c:404` | `static void strip_event_handlers(lxb_html_document_t *document)` |
| `strip_scripts` | function | `src/html_parse.c:62` | `static void strip_scripts(lxb_html_document_t *document)` |
| `type_is` | function | `src/html_parse.c:102` | `static int type_is(const lxb_char_t *t, size_t len, const char *word)` |
| `type_is_javascript` | function | `src/html_parse.c:126` | `static int type_is_javascript(const lxb_char_t *t, size_t len)` |
| `type_is_module` | function | `src/html_parse.c:119` | `static int type_is_module(const lxb_char_t *t, size_t len)` |
| `HC_EVICT_EVERY` | macro | `src/http_cache.c:34` | `#define HC_EVICT_EVERY` |
| `HC_KEY_FILE` | macro | `src/http_cache.c:31` | `#define HC_KEY_FILE` |
| `HC_MAGIC` | macro | `src/http_cache.c:32` | `#define HC_MAGIC` |
| `HC_MAX_AGE_CAP` | macro | `src/http_cache.c:35` | `#define HC_MAX_AGE_CAP` |
| `HC_NAME_HEX` | macro | `src/http_cache.c:33` | `#define HC_NAME_HEX` |
| `_POSIX_C_SOURCE` | macro | `src/http_cache.c:7` | `#define _POSIX_C_SOURCE` |
| `cc_find` | function | `src/http_cache.c:74` | `static int cc_find(const char *cc, const char *name, const char **val)` |
| `cc_max_age` | function | `src/http_cache.c:92` | `static int cc_max_age(const char *cc, long *out)` |
| `days_from_civil` | function | `src/http_cache.c:46` | `static long days_from_civil(int y, int m, int d)` |
| `days_in_month` | function | `src/http_cache.c:39` | `static int days_in_month(int y, int m)` |
| `ent` | struct | `src/http_cache.c:397` | `` |
| `entry_path` | function | `src/http_cache.c:162` | `static int entry_path(const hc_store *s, char kind, const char *partition, const char *url,      ...` |
| `evict` | function | `src/http_cache.c:396` | `static void evict(hc_store *s)` |
| `get_locked` | function | `src/http_cache.c:385` | `static hc_status get_locked(hc_store *s, const char *partition, const char *url, hc_meta *meta,  ...` |
| `has_nl` | function | `src/http_cache.c:293` | `static int has_nl(const char *s)` |
| `hc_body_free` | function | `src/http_cache.c:287` | `void hc_body_free(uint8_t *body, size_t len)` |
| `hc_classify` | function | `src/http_cache.c:136` | `hc_class hc_classify(const hc_meta *m, time_t now)` |
| `hc_clear` | function | `src/http_cache.c:473` | `void hc_clear(hc_store *s)` |
| `hc_close` | function | `src/http_cache.c:279` | `void hc_close(hc_store *s)` |
| `hc_get` | function | `src/http_cache.c:480` | `hc_status hc_get(hc_store *s, const char *partition, const char *url, hc_meta *meta,             ...` |
| `hc_lifetime` | function | `src/http_cache.c:115` | `long hc_lifetime(const hc_meta *m)` |
| `hc_open` | function | `src/http_cache.c:230` | `hc_status hc_open(hc_store **out, const char *dir, const uint8_t wrap[LS_KEY_LEN])` |
| `hc_parse_http_date` | function | `src/http_cache.c:55` | `time_t hc_parse_http_date(const char *s)` |
| `hc_put` | function | `src/http_cache.c:489` | `hc_status hc_put(hc_store *s, const char *partition, const char *url, const hc_meta *meta,       ...` |
| `hc_redirect_get` | function | `src/http_cache.c:506` | `hc_status hc_redirect_get(hc_store *s, const char *from, time_t now, char *out, size_t cap)` |
| `hc_redirect_put` | function | `src/http_cache.c:498` | `hc_status hc_redirect_put(hc_store *s, const char *from, const char *to, time_t now)` |
| `hc_storable` | function | `src/http_cache.c:107` | `int hc_storable(long http_code, const hc_meta *m, size_t body_len)` |
| `hc_store` | struct | `src/http_cache.c:146` | `` |
| `hex_of` | function | `src/http_cache.c:155` | `static void hex_of(const uint8_t *b, size_t n, char *out)` |
| `load_entry` | function | `src/http_cache.c:327` | `static hc_status load_entry(hc_store *s, const char *path, hc_meta *m, uint8_t **body,           ...` |
| `meta_ok` | function | `src/http_cache.c:295` | `static int meta_ok(const hc_meta *m)` |
| `put_locked` | function | `src/http_cache.c:434` | `static hc_status put_locked(hc_store *s, const char *partition, const char *url, const hc_meta *m...` |
| `read_file` | function | `src/http_cache.c:208` | `static uint8_t *read_file(const char *path, size_t max, size_t *len)` |
| `redirect_get_locked` | function | `src/http_cache.c:459` | `static hc_status redirect_get_locked(hc_store *s, const char *from, time_t now, char *out, size_t...` |
| `redirect_put_locked` | function | `src/http_cache.c:446` | `static hc_status redirect_put_locked(hc_store *s, const char *from, const char *to, time_t now)` |
| `remove_entries` | function | `src/http_cache.c:180` | `static void remove_entries(const char *dir)` |
| `store_entry` | function | `src/http_cache.c:302` | `static hc_status store_entry(hc_store *s, const char *path, const hc_meta *m,                    ...` |
| `write_atomic` | function | `src/http_cache.c:192` | `static int write_atomic(const char *path, const uint8_t *data, size_t len)` |
| `IDN_QUERY_FIELD_MAX` | macro | `src/identity.c:18` | `#define IDN_QUERY_FIELD_MAX` |
| `_GNU_SOURCE` | macro | `src/identity.c:7` | `#define _GNU_SOURCE` |
| `append` | function | `src/identity.c:187` | `static int append(char *buf, size_t *n, size_t cap, const char *fmt, ...)` |
| `append_pct` | function | `src/identity.c:198` | `static int append_pct(char *buf, size_t *n, size_t cap, const char *s)` |
| `hexval` | function | `src/identity.c:158` | `static int hexval(int ch)` |
| `idn_accept_language` | function | `src/identity.c:114` | `size_t idn_accept_language(const idn_config *c, char *out, size_t cap)` |
| `idn_apply_query` | function | `src/identity.c:282` | `unsigned idn_apply_query(idn_config *c, const char *query)` |
| `idn_clear_geo` | function | `src/identity.c:104` | `void idn_clear_geo(idn_config *c)` |
| `idn_defaults` | function | `src/identity.c:23` | `void idn_defaults(idn_config *c)` |
| `idn_is_default` | function | `src/identity.c:29` | `int idn_is_default(const idn_config *c)` |
| `idn_parse` | function | `src/identity.c:241` | `void idn_parse(idn_config *c, const char *text)` |
| `idn_primary_language` | function | `src/identity.c:144` | `size_t idn_primary_language(const idn_config *c, char *out, size_t cap)` |
| `idn_serialize` | function | `src/identity.c:207` | `size_t idn_serialize(const idn_config *c, char *out, size_t cap)` |
| `idn_set_geo` | function | `src/identity.c:92` | `int idn_set_geo(idn_config *c, double lat, double lon, double accuracy_m)` |
| `idn_set_languages` | function | `src/identity.c:64` | `int idn_set_languages(idn_config *c, const char *list)` |
| `idn_set_user_agent` | function | `src/identity.c:35` | `int idn_set_user_agent(idn_config *c, const char *ua)` |
| `idn_user_agent` | function | `src/identity.c:110` | `const char *idn_user_agent(const idn_config *c)` |
| `is_alnum` | function | `src/identity.c:21` | `static int is_alnum(char c)` |
| `is_alpha` | function | `src/identity.c:20` | `static int is_alpha(char c)` |
| `parse_geo` | function | `src/identity.c:228` | `static int parse_geo(const char *s, double *lat, double *lon, double *acc)` |
| `parse_number` | function | `src/identity.c:275` | `static int parse_number(const char *s, double *out)` |
| `pct_decode` | function | `src/identity.c:167` | `static long pct_decode(const char *s, size_t n, char *out, size_t cap, int plus)` |
| `tag_valid` | function | `src/identity.c:51` | `static int tag_valid(const char *s, size_t n)` |
| `GIF_LZW_MAX_CODES` | macro | `src/image_decode.c:254` | `#define GIF_LZW_MAX_CODES` |
| `PNG_IHDR_MIN` | macro | `src/image_decode.c:34` | `#define PNG_IHDR_MIN` |
| `exit` | function | `src/image_decode.c:6` | `* malformed stream fails closed instead of calling exit(). GIF uses an own pure-C * bounded LZW decoder (no giflib)....` |
| `gb_next_code` | function | `src/image_decode.c:299` | `static int gb_next_code(gif_bits *b, unsigned width, unsigned *out)` |
| `gif_bits` | struct | `src/image_decode.c:291` | `` |
| `gif_deinterlace_row` | function | `src/image_decode.c:320` | `static uint32_t gif_deinterlace_row(uint32_t r, uint32_t fh)` |
| `gif_put_pixel` | function | `src/image_decode.c:335` | `static void gif_put_pixel(uint32_t *canvas, uint32_t cw, uint32_t ch,                           u...` |
| `gif_reader` | struct | `src/image_decode.c:256` | `` |
| `gr_skip` | function | `src/image_decode.c:274` | `static int gr_skip(gif_reader *r, size_t n)` |
| `gr_skip_subblocks` | function | `src/image_decode.c:281` | `static int gr_skip_subblocks(gif_reader *r)` |
| `gr_u16le` | function | `src/image_decode.c:267` | `static int gr_u16le(gif_reader *r, uint16_t *out)` |
| `gr_u8` | function | `src/image_decode.c:261` | `static int gr_u8(gif_reader *r, uint8_t *out)` |
| `img_decode` | function | `src/image_decode.c:554` | `img_status img_decode(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `img_decode_gif` | function | `src/image_decode.c:355` | `img_status img_decode_gif(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `img_decode_jpeg` | function | `src/image_decode.c:167` | `img_status img_decode_jpeg(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `img_decode_png` | function | `src/image_decode.c:102` | `img_status img_decode_png(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `img_decode_webp` | function | `src/image_decode.c:521` | `img_status img_decode_webp(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `img_dimensions_ok` | function | `src/image_decode.c:68` | `int img_dimensions_ok(uint32_t w, uint32_t h)` |

Next: [SYMBOLS_p22.md](SYMBOLS_p22.md)
