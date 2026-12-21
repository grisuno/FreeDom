# Symbols (page 10 of 29)
Previous: [SYMBOLS_p9.md](SYMBOLS_p9.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `replace` | type_alias | `include/tab.h:57` | `typedef struct tab_hist_op { int replace;` |
| `returned` | function | `include/tab.h:510` | `* returned (the page keeps its zeros). The worker re-checks the same condition. * g must be finished (jg_finish). */...` |
| `string` | function | `include/tab.h:467` | `* event_type is a JS event type string (e.g. "mouseover", "mouseout", "mousemove", * "mouseenter", "mouseleave"...` |
| `tab` | type_alias | `include/tab.h:49` | `typedef struct tab tab;` |
| `tab_alive` | function | `include/tab.h:574` | `int tab_alive(const tab *t);` |
| `tab_anchor` | struct | `include/tab.h:528` | `` |
| `tab_anchor_free` | function | `include/tab.h:543` | `void tab_anchor_free(tab_anchor *a);` |
| `tab_async_busy` | function | `include/tab.h:344` | `int tab_async_busy(const tab *t);` |
| `tab_async_done` | function | `include/tab.h:345` | `int tab_async_done(const tab *t);` |
| `tab_async_fd` | function | `include/tab.h:338` | `* the completion is signalled on tab_async_fd (readable). The pipe to the worker is a single * channel, so EVERY...` |
| `tab_child_pid` | function | `include/tab.h:577` | `pid_t tab_child_pid(const tab *t);` |
| `tab_close` | function | `include/tab.h:594` | `void tab_close(tab *t);` |
| `tab_dispose` | function | `include/tab.h:590` | `void tab_dispose(tab *t);` |
| `tab_eval_result` | struct | `include/tab.h:176` | `` |
| `tab_eval_result_free` | function | `include/tab.h:598` | `void tab_eval_result_free(tab_eval_result *r);` |
| `tab_hist_op` | struct | `include/tab.h:57` | `` |
| `tab_image` | struct | `include/tab.h:189` | `` |
| `tab_image_free` | function | `include/tab.h:599` | `void tab_image_free(tab_image *img);` |
| `tab_inflight_request_headers` | function | `include/tab.h:279` | `const char *tab_inflight_request_headers(void);` |
| `tab_last_subreq_stats` | function | `include/tab.h:415` | `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us);` |
| `tab_open` | function | `include/tab.h:206` | `* and reaches tab_open (the app and the test harness) must call this first. */ void tab_worker_dispatch(int argc...` |
| `tab_page` | struct | `include/tab.h:96` | `` |
| `tab_page_free` | function | `include/tab.h:597` | `void tab_page_free(tab_page *p);` |
| `tab_page_keep_view` | function | `include/tab.h:329` | `void tab_page_keep_view(tab_page *prev, tab_page *next);` |
| `tab_parse_worker_args` | function | `include/tab.h:213` | `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd);` |
| `tab_prewarm` | function | `include/tab.h:222` | `void tab_prewarm(void);` |
| `tab_prewarmed` | function | `include/tab.h:225` | `int tab_prewarmed(void);` |
| `tab_prewarmed_pid` | function | `include/tab.h:228` | `int tab_prewarmed_pid(void);` |
| `tab_report_final_url` | function | `include/tab.h:284` | `void tab_report_final_url(const char *url);` |
| `tab_report_response_headers` | function | `include/tab.h:290` | `void tab_report_response_headers(const char *lines);` |
| `tab_set_cancel` | function | `include/tab.h:581` | `void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx);` |
| `tab_set_cookies` | function | `include/tab.h:362` | `void tab_set_cookies(tab *t, const char *cookies);` |
| `tab_set_css_sink` | function | `include/tab.h:303` | `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx);` |
| `tab_set_extensions` | function | `include/tab.h:409` | `void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len);` |
| `tab_set_fetcher` | function | `include/tab.h:274` | `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx);` |
| `tab_set_frame_names` | function | `include/tab.h:395` | `void tab_set_frame_names(tab *t, const char *names);` |
| `tab_set_has_opener` | function | `include/tab.h:399` | `void tab_set_has_opener(tab *t, int on);` |
| `tab_set_identity` | function | `include/tab.h:404` | `void tab_set_identity(tab *t, const char *serialized);` |
| `tab_set_media_decoder` | function | `include/tab.h:253` | `void tab_set_media_decoder(tab *t, tab_media_fn fn);` |
| `tab_set_mse` | function | `include/tab.h:260` | `void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *));` |
| `tab_set_net_allowed` | function | `include/tab.h:318` | `void tab_set_net_allowed(tab *t, int allowed);` |
| `tab_set_op_net_budget_ms` | function | `include/tab.h:333` | `void tab_set_op_net_budget_ms(tab *t, int ms);` |
| `tab_set_preview` | function | `include/tab.h:586` | `void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx);` |
| `tab_set_storage` | function | `include/tab.h:367` | `void tab_set_storage(tab *t, const char *blob, size_t len);` |
| `tab_set_viewport` | function | `include/tab.h:384` | `void tab_set_viewport(tab *t, int w, int h);` |
| `tab_set_viewport_w` | function | `include/tab.h:380` | `void tab_set_viewport_w(tab *t, int px);` |
| `tab_set_webgl` | function | `include/tab.h:266` | `int tab_set_webgl(tab *t, int on, const char *exe);` |
| `tab_shutdown_spare` | function | `include/tab.h:231` | `void tab_shutdown_spare(void);` |
| `tab_status` | enum | `include/tab.h:34` | `` |
| `tab_subreq_permitted` | function | `include/tab.h:420` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);` |
| `tab_take_final_url` | function | `include/tab.h:285` | `char *tab_take_final_url(void);` |
| `tab_worker_dispatch` | function | `include/tab.h:202` | `* Call tab_worker_dispatch(argc, argv) as the FIRST thing in main(): if argv is the * internal "--tab-worker <rfd>...` |
| `tab_ws_event_kind` | enum | `include/tab.h:77` | `` |
| `tab_ws_kind` | enum | `include/tab.h:64` | `` |
| `tab_ws_op` | struct | `include/tab.h:87` | `` |
| `video` | function | `include/tab.h:269` | `* each one a second time to look for a video (a one-time frame URL would be spent twice). */ void...` |
| `view` | function | `include/tab.h:428` | `* <noscript> handling in the built view (off => fallback shown, on => suppressed) * and is where allowlisted...` |
| `width` | type_alias | `include/tab.h:189` | `typedef struct tab_image { uint32_t width;` |
| `FREEDOM_TABLE_LAYOUT_H` | macro | `include/table_layout.h:11` | `#define FREEDOM_TABLE_LAYOUT_H` |
| `TL_MAX_COLS` | macro | `include/table_layout.h:20` | `#define TL_MAX_COLS` |
| `TL_PER_MILLE` | macro | `include/table_layout.h:26` | `#define TL_PER_MILLE` |
| `TL_WIDTH_MAX` | macro | `include/table_layout.h:23` | `#define TL_WIDTH_MAX` |
| `col` | type_alias | `include/table_layout.h:27` | `typedef struct tl_cell { int col;` |
| `px` | function | `include/table_layout.h:41` | `* px (< 0 = auto: the table is as wide as its content, capped at avail). gap is the space * between adjacent...` |
| `tl_cell` | struct | `include/table_layout.h:28` | `` |
| `tl_intrinsic` | function | `include/table_layout.h:53` | `void tl_intrinsic(const tl_cell *cells, size_t n, size_t ncols, double gap, double *min_total, double *max_total);` |
| `FREEDOM_TEXT_CASE_H` | macro | `include/text_case.h:2` | `#define FREEDOM_TEXT_CASE_H` |
| `TC_SMALLCAPS_SCALE` | macro | `include/text_case.h:15` | `#define TC_SMALLCAPS_SCALE` |
| `cp` | function | `include/text_case.h:19` | `* cp (identity otherwise), so a transformed text keeps its length. */ uint32_t tc_upper(uint32_t cp);` |
| `tc_is_lower` | function | `include/text_case.h:24` | `int tc_is_lower(uint32_t cp);` |
| `tc_lower` | function | `include/text_case.h:21` | `uint32_t tc_lower(uint32_t cp);` |
| `tc_run` | struct | `include/text_case.h:33` | `` |
| `tc_smallcaps_runs` | function | `include/text_case.h:41` | `size_t tc_smallcaps_runs(const char *s, size_t n, tc_run *out, size_t cap);` |
| `tc_transform` | function | `include/text_case.h:29` | `size_t tc_transform(const char *s, size_t n, int transform, int word_start, char *out, size_t cap);` |
| `FREEDOM_TEXT_SHAPE_H` | macro | `include/text_shape.h:19` | `#define FREEDOM_TEXT_SHAPE_H` |
| `TSH_FAMILY_MAX` | macro | `include/text_shape.h:48` | `#define TSH_FAMILY_MAX` |
| `TSH_LOCAL_FAMILIES` | macro | `include/text_shape.h:47` | `#define TSH_LOCAL_FAMILIES` |
| `TSH_LOCAL_LISTS` | macro | `include/text_shape.h:46` | `#define TSH_LOCAL_LISTS` |
| `TSH_MAX_GLYPHS` | macro | `include/text_shape.h:77` | `#define TSH_MAX_GLYPHS` |
| `TSH_MAX_TEXT` | macro | `include/text_shape.h:78` | `#define TSH_MAX_TEXT` |
| `content` | function | `include/text_shape.h:11` | `* TEXT is hostile remote content (sanitised UTF-8) and is fuzzed (make fuzz-tsh);` |
| `end` | type_alias | `include/text_shape.h:138` | `typedef struct tsh_run { size_t start, end;` |
| `family` | type_alias | `include/text_shape.h:33` | `typedef struct tsh_font { int family;` |
| `origin` | function | `include/text_shape.h:92` | `* glyphs are written with positions relative to origin (0,0) on the baseline, * and *out_adv holds the total pen...` |
| `own` | function | `include/text_shape.h:142` | `* face of their own (controls, combining marks, variation selectors, ZWJ/ZWNJ) * stay in the run before them....` |
| `tsh_face` | function | `include/text_shape.h:133` | `cairo_font_face_t *tsh_face(const tsh_font *f);` |
| `tsh_face_generation` | function | `include/text_shape.h:122` | `unsigned tsh_face_generation(void);` |
| `tsh_family_is_generic` | function | `include/text_shape.h:52` | `int tsh_family_is_generic(const char *name);` |
| `tsh_font` | struct | `include/text_shape.h:33` | `` |
| `tsh_local_handle` | function | `include/text_shape.h:75` | `int tsh_local_handle(const char *list);` |
| `tsh_measure` | function | `include/text_shape.h:101` | `double tsh_measure(const tsh_font *f, double px, const char *text, size_t len);` |
| `tsh_pick_family` | function | `include/text_shape.h:68` | `const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong, size_t n, int...` |
| `tsh_ready` | function | `include/text_shape.h:89` | `int tsh_ready(void);` |
| `tsh_run` | struct | `include/text_shape.h:138` | `` |
| `tsh_shutdown` | function | `include/text_shape.h:149` | `void tsh_shutdown(void);` |
| `tsh_status` | enum | `include/text_shape.h:80` | `` |
| `tsh_webfont_clear` | function | `include/text_shape.h:126` | `void tsh_webfont_clear(void);` |
| `tsh_webfont_register` | function | `include/text_shape.h:114` | `int tsh_webfont_register(const char *name, const unsigned char *bytes, size_t nbytes, int bold, int italic);` |
| `wins` | function | `include/text_shape.h:58` | `* the first name the resolver accepts wins (returns 1, family in out). Pure: the * resolver is injected (fontconfig...` |
| `FREEDOM_TEXTFIELD_H` | macro | `include/textfield.h:2` | `#define FREEDOM_TEXTFIELD_H` |
| `TF_CAP` | macro | `include/textfield.h:23` | `#define TF_CAP` |
| `buf` | type_alias | `include/textfield.h:24` | `typedef struct tf_field { char buf[TF_CAP];` |
| `tf_backspace` | function | `include/textfield.h:53` | `void tf_backspace(tf_field *f);` |
| `tf_clear` | function | `include/textfield.h:45` | `void tf_clear(tf_field *f);` |
| `tf_cursor` | function | `include/textfield.h:68` | `size_t tf_cursor(const tf_field *f);` |
| `tf_delete` | function | `include/textfield.h:56` | `void tf_delete(tf_field *f);` |
| `tf_end` | function | `include/textfield.h:63` | `void tf_end(tf_field *f);` |
| `tf_field` | struct | `include/textfield.h:25` | `` |
| `tf_home` | function | `include/textfield.h:62` | `void tf_home(tf_field *f);` |
| `tf_init` | function | `include/textfield.h:38` | `void tf_init(tf_field *f);` |
| `tf_len` | function | `include/textfield.h:67` | `size_t tf_len(const tf_field *f);` |
| `tf_move` | function | `include/textfield.h:59` | `void tf_move(tf_field *f, long delta);` |
| `tf_status` | enum | `include/textfield.h:31` | `` |
| `tf_text` | function | `include/textfield.h:66` | `const char *tf_text(const tf_field *f);` |
| `FREEDOM_TLS_IMPERSONATE_H` | macro | `include/tls_impersonate.h:2` | `#define FREEDOM_TLS_IMPERSONATE_H` |
| `TI_MAGIC` | macro | `include/tls_impersonate.h:60` | `#define TI_MAGIC` |
| `TI_MAX_BODY` | macro | `include/tls_impersonate.h:64` | `#define TI_MAX_BODY` |
| `TI_MAX_CHAIN` | macro | `include/tls_impersonate.h:67` | `#define TI_MAX_CHAIN` |
| `TI_MAX_GROUP` | macro | `include/tls_impersonate.h:68` | `#define TI_MAX_GROUP` |
| `TI_MAX_HEADERS` | macro | `include/tls_impersonate.h:63` | `#define TI_MAX_HEADERS` |
| `TI_MAX_METHOD` | macro | `include/tls_impersonate.h:62` | `#define TI_MAX_METHOD` |
| `TI_MAX_RESP_BODY` | macro | `include/tls_impersonate.h:66` | `#define TI_MAX_RESP_BODY` |
| `TI_MAX_RESP_HDR` | macro | `include/tls_impersonate.h:65` | `#define TI_MAX_RESP_HDR` |
| `TI_MAX_URL` | macro | `include/tls_impersonate.h:61` | `#define TI_MAX_URL` |
| `chain` | function | `include/tls_impersonate.h:32` | `* * The response carries the peer certificate chain (DER) and the negotiated group so * the TRUSTED PARENT...` |
| `path` | function | `include/tls_impersonate.h:26` | `* Zero Knowledge path (PQ-hybrid, VERIFYPEER). * * 2. ti_encode_x / ti_decode_x — the length-prefixed, fail-closed...` |
| `status` | type_alias | `include/tls_impersonate.h:82` | `typedef struct ti_resp { long status;` |
| `success` | function | `include/tls_impersonate.h:97` | `* ti_decode_* returns 0 on success (out fully populated), <0 on any malformed, * truncated or over-cap input (out...` |
| `ti_decode_req` | function | `include/tls_impersonate.h:101` | `int ti_decode_req(const uint8_t *in, size_t len, ti_req *out);` |
| `ti_decode_resp` | function | `include/tls_impersonate.h:105` | `int ti_decode_resp(const uint8_t *in, size_t len, ti_resp *out);` |
| `ti_encode_resp` | function | `include/tls_impersonate.h:104` | `size_t ti_encode_resp(const ti_resp *r, uint8_t *out, size_t out_cap);` |
| `ti_profile` | enum | `include/tls_impersonate.h:41` | `` |
| `ti_req` | struct | `include/tls_impersonate.h:72` | `` |
| `ti_req_free` | function | `include/tls_impersonate.h:102` | `void ti_req_free(ti_req *r);` |
| `ti_resp` | struct | `include/tls_impersonate.h:82` | `` |
| `ti_resp_free` | function | `include/tls_impersonate.h:106` | `void ti_resp_free(ti_resp *r);` |
| `ti_should_impersonate` | function | `include/tls_impersonate.h:56` | `int ti_should_impersonate(int host_in_allowlist, int host_js_enabled, int user_opt_in);` |
| `FREEDOM_UI_H` | macro | `include/ui.h:2` | `#define FREEDOM_UI_H` |
| `available` | function | `include/ui.h:91` | `* cheapest artifact to inspect a render where no display is available (CI, an AI * agent): export, then read the PNG...` |
| `disk` | function | `include/ui.h:118` | `* images are read from disk (confined to the document directory by render_doc). * top_url is the page origin (https...` |
| `fh_host` | struct | `include/ui.h:130` | `` |
| `images` | function | `include/ui.h:120` | `* fetcher loads no images (placeholders, as before). Any image that fails falls back * to its placeholder...` |
| `jg_table` | struct | `include/ui.h:100` | `` |
| `offset` | type_alias | `include/ui.h:30` | `typedef struct ui_line { size_t offset;` |
| `out` | function | `include/ui.h:103` | `* ui_render_png does and fills *out (jg_init'ed by the caller) with one rect per * element in document coordinates...` |
| `placeholders` | function | `include/ui.h:113` | `* above always draw image placeholders (no worker to decode hostile bytes);` |
| `rd_doc` | struct | `include/ui.h:74` | `` |
| `shortcut` | function | `include/ui.h:71` | `* from a keyboard shortcut (Ctrl+Shift+E only relaxes a weak-but-valid certificate). */ void...` |
| `space` | function | `include/ui.h:44` | `* Breaks at the last fitting space (the break space is consumed), hard-breaks * words longer than max_cols, and...` |
| `tab` | struct | `include/ui.h:110` | `` |
| `ui_clamp_scroll` | function | `include/ui.h:55` | `size_t ui_clamp_scroll(size_t desired, size_t total_lines, size_t viewport_lines);` |
| `ui_layout` | struct | `include/ui.h:35` | `` |
| `ui_layout_free` | function | `include/ui.h:52` | `void ui_layout_free(ui_layout *lay);` |
| `ui_line` | struct | `include/ui.h:30` | `` |
| `ui_persisted_prefs` | function | `include/ui.h:161` | `int ui_persisted_prefs(prefs_state *out);` |
| `ui_render_viewport_w` | function | `include/ui.h:156` | `int ui_render_viewport_w(void);` |
| `ui_status` | enum | `include/ui.h:20` | `` |
| `FREEDOM_URL_H` | macro | `include/url.h:2` | `#define FREEDOM_URL_H` |
| `URL_ERR_NOT_HTTPS` | function | `include/url.h:128` | `* URL_ERR_NOT_HTTPS (out untouched);` |
| `URL_MAX_LEN` | macro | `include/url.h:30` | `#define URL_MAX_LEN` |
| `URL_SEARCH_ENDPOINT` | macro | `include/url.h:76` | `#define URL_SEARCH_ENDPOINT` |
| `password` | function | `include/url.h:178` | `* username and password (owned, must be freed) into *username_out and * *password_out, and returns URL_OK. When...` |
| `path` | function | `include/url.h:134` | `* absolute path ("file:///..."). NULL => 0. */ int url_is_file(const char *s);` |
| `url` | function | `include/url.h:145` | `* Every field ALIASES the input url (not owned, valid while url is alive);` |
| `url_authority_len` | function | `include/url.h:51` | `size_t url_authority_len(const char *url);` |
| `url_file_path` | function | `include/url.h:140` | `const char *url_file_path(const char *s);` |
| `url_has_scheme` | function | `include/url.h:46` | `int url_has_scheme(const char *s);` |
| `url_is_extension` | function | `include/url.h:202` | `int url_is_extension(const char *s);` |
| `url_is_https` | function | `include/url.h:42` | `int url_is_https(const char *s);` |
| `url_omni_kind` | enum | `include/url.h:78` | `` |
| `url_parts` | struct | `include/url.h:148` | `` |
| `url_search_endpoint` | function | `include/url.h:114` | `const char *url_search_endpoint(url_search_engine e);` |
| `url_search_engine` | enum | `include/url.h:101` | `` |
| `url_search_engine_host` | function | `include/url.h:116` | `const char *url_search_engine_host(url_search_engine e);` |
| `url_search_engine_name` | function | `include/url.h:115` | `const char *url_search_engine_name(url_search_engine e);` |
| `url_split` | function | `include/url.h:172` | `* it for a network or storage decision: those take url_split (https-only). */ url_status url_split_location(const...` |
| `url_status` | enum | `include/url.h:32` | `` |
| `FREEDOM_URL_WHATWG_H` | macro | `include/url_whatwg.h:6` | `#define FREEDOM_URL_WHATWG_H` |
| `UW_MAX_LEN` | macro | `include/url_whatwg.h:14` | `#define UW_MAX_LEN` |
| `part` | type_alias | `include/url_whatwg.h:26` | `typedef struct uw_url { uw_span part[UW_N];` |
| `setter` | function | `include/url_whatwg.h:32` | `* UW_ORIGIN has no setter (UW_ERR_INVALID). */ uw_status uw_set(uw_url *u, uw_part part, const char *value, size_t...` |
| `uw_free` | function | `include/url_whatwg.h:36` | `void uw_free(uw_url *u);` |
| `uw_part` | enum | `include/url_whatwg.h:18` | `` |
| `uw_span` | struct | `include/url_whatwg.h:23` | `` |
| `uw_status` | enum | `include/url_whatwg.h:16` | `` |
| `uw_url` | struct | `include/url_whatwg.h:26` | `` |
| `FREEDOM_UTF8_STEP_H` | macro | `include/utf8_step.h:2` | `#define FREEDOM_UTF8_STEP_H` |
| `U8_MAX` | macro | `include/utf8_step.h:16` | `#define U8_MAX` |
| `u8_next` | function | `include/utf8_step.h:29` | `static inline size_t u8_next(const char *s, size_t len, size_t pos)` |
| `u8_prev` | function | `include/utf8_step.h:21` | `static inline size_t u8_prev(const char *s, size_t pos)` |
| `UTIL_H` | macro | `include/util.h:5` | `#define UTIL_H` |
| `fnv1a` | function | `include/util.h:67` | `static inline uint64_t fnv1a(const char *s, size_t n)` |
| `mem_contains_ci` | function | `include/util.h:43` | `static inline int mem_contains_ci(const void *hay, size_t hlen, const char *needle)` |
| `read_full` | function | `include/util.h:26` | `static inline int read_full(int fd, void *buf, size_t n)` |
| `utf8_seq_len` | function | `include/util.h:57` | `static inline size_t utf8_seq_len(unsigned char c)` |
| `write_full` | function | `include/util.h:15` | `static inline int write_full(int fd, const void *buf, size_t n)` |
| `FREEDOM_VIDEO_CONTROLS_H` | macro | `include/video_controls.h:2` | `#define FREEDOM_VIDEO_CONTROLS_H` |
| `VCL_BAR_H` | macro | `include/video_controls.h:18` | `#define VCL_BAR_H` |
| `VCL_MAX_SEGMENT_S` | macro | `include/video_controls.h:24` | `#define VCL_MAX_SEGMENT_S` |
| `VCL_MIN_H` | macro | `include/video_controls.h:20` | `#define VCL_MIN_H` |
| `VCL_MIN_W` | macro | `include/video_controls.h:19` | `#define VCL_MIN_W` |
| `VCL_PAD` | macro | `include/video_controls.h:21` | `#define VCL_PAD` |
| `VCL_SEEK_STEP_S` | macro | `include/video_controls.h:25` | `#define VCL_SEEK_STEP_S` |
| `VCL_TEXT_W` | macro | `include/video_controls.h:22` | `#define VCL_TEXT_W` |
| `VCL_TRACK_H` | macro | `include/video_controls.h:23` | `#define VCL_TRACK_H` |
| `bar` | type_alias | `include/video_controls.h:28` | `typedef struct vcl_geom { vcl_rect bar;` |
| `frac` | function | `include/video_controls.h:50` | `* *frac (may be NULL) receives the track position for VCL_HIT_SEEK, else 0. */ vcl_hit_kind vcl_hit(const vcl_geom...` |
| `h` | type_alias | `include/video_controls.h:26` | `typedef struct vcl_rect { double x, y, w, h;` |
| `start` | function | `include/video_controls.h:61` | `* in *start (may be NULL). NULL/empty playlist => 0 and *start = 0. */ size_t vcl_segment_at(const hls_playlist *pl...` |
| `vcl_clamp_frac` | function | `include/video_controls.h:71` | `double vcl_clamp_frac(double f);` |
| `vcl_format_time` | function | `include/video_controls.h:75` | `size_t vcl_format_time(double seconds, char *buf, size_t cap);` |
| `vcl_geom` | struct | `include/video_controls.h:29` | `` |
| `vcl_hit_kind` | enum | `include/video_controls.h:38` | `` |
| `vcl_layout` | function | `include/video_controls.h:47` | `int vcl_layout(double x, double y, double w, double h, vcl_geom *g);` |
| `vcl_position` | function | `include/video_controls.h:68` | `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total);` |
| `vcl_rect` | struct | `include/video_controls.h:27` | `` |
| `vcl_seg_duration` | function | `include/video_controls.h:55` | `double vcl_seg_duration(double d);` |
| `vcl_segment_start` | function | `include/video_controls.h:65` | `double vcl_segment_start(const hls_playlist *pl, size_t idx);` |
| `vcl_total` | function | `include/video_controls.h:58` | `double vcl_total(const hls_playlist *pl);` |
| `FREEDOM_VIDEO_PICK_H` | macro | `include/video_pick.h:2` | `#define FREEDOM_VIDEO_PICK_H` |
| `page` | function | `include/video_pick.h:21` | `* click belongs to the page (spec/mse.md). */ int vpk_own_player(const pv_view *v);` |
| `vpk_first_video` | function | `include/video_pick.h:18` | `const char *vpk_first_video(const pv_view *v);` |
| `vpk_for_frame` | function | `include/video_pick.h:27` | `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video);` |
| `vpk_playable` | function | `include/video_pick.h:15` | `int vpk_playable(const char *src);` |
| `FREEDOM_VIDEO_SCAN_H` | macro | `include/video_scan.h:2` | `#define FREEDOM_VIDEO_SCAN_H` |
| `VSC_URL_MAX` | macro | `include/video_scan.h:10` | `#define VSC_URL_MAX` |
| `vsc_document` | function | `include/video_scan.h:15` | `int vsc_document(const char *body, size_t blen, char *out, size_t outsz);` |
| `FREEDOM_WAMR_GLUE_H` | macro | `include/wamr_glue.h:2` | `#define FREEDOM_WAMR_GLUE_H` |
| `wasm_engine_t` | struct | `include/wamr_glue.h:18` | `` |
| `wasm_instance_t` | struct | `include/wamr_glue.h:17` | `` |
| `wg_engine_new` | function | `include/wamr_glue.h:24` | `struct wasm_engine_t *wg_engine_new(size_t budget);` |
| `wg_heap_used` | function | `include/wamr_glue.h:27` | `size_t wg_heap_used(void);` |
| `wg_memory` | function | `include/wamr_glue.h:34` | `int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size);` |
| `wg_memory_grow` | function | `include/wamr_glue.h:38` | `int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta);` |
| `wg_prime_stack` | function | `include/wamr_glue.h:42` | `void wg_prime_stack(void);` |
| `wg_quiet` | function | `include/wamr_glue.h:45` | `void wg_quiet(void);` |
| `wg_set_budget` | function | `include/wamr_glue.h:30` | `int wg_set_budget(struct wasm_instance_t *inst, int instructions);` |
| `FREEDOM_WEB_STORAGE_H` | macro | `include/web_storage.h:2` | `#define FREEDOM_WEB_STORAGE_H` |
| `WST_MAX_KEYS` | macro | `include/web_storage.h:18` | `#define WST_MAX_KEYS` |
| `WST_MAX_ORIGINS` | macro | `include/web_storage.h:17` | `#define WST_MAX_ORIGINS` |
| `WST_ORIGIN_MAX` | macro | `include/web_storage.h:20` | `#define WST_ORIGIN_MAX` |
| `WST_QUOTA` | macro | `include/web_storage.h:19` | `#define WST_QUOTA` |
| `full` | function | `include/web_storage.h:45` | `* validating it in full (wst_decode_check). Returns 0, or -1 when invalid (fn is then * never called). The one...` |
| `wst_db` | type_alias | `include/web_storage.h:21` | `typedef struct wst_db wst_db;` |
| `wst_decode_check` | function | `include/web_storage.h:37` | `int wst_decode_check(const char *blob, size_t len);` |
| `wst_encode` | function | `include/web_storage.h:33` | `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len);` |
| `wst_free` | function | `include/web_storage.h:28` | `void wst_free(wst_db *db);` |
| `wst_new` | function | `include/web_storage.h:25` | `wst_db *wst_new(void);` |
| `wst_origin_bytes` | function | `include/web_storage.h:59` | `size_t wst_origin_bytes(const wst_db *db, const char *origin);` |
| `wst_replace` | function | `include/web_storage.h:42` | `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len);` |
| `FREEDOM_WEBCAPS_H` | macro | `include/webcaps.h:2` | `#define FREEDOM_WEBCAPS_H` |
| `WC_TICKS_UNLIMITED` | macro | `include/webcaps.h:92` | `#define WC_TICKS_UNLIMITED` |
| `WC_TICKS_UNTRUSTED` | macro | `include/webcaps.h:91` | `#define WC_TICKS_UNTRUSTED` |
| `js` | type_alias | `include/webcaps.h:38` | `typedef struct wc_caps { /* leak-free (global): granted by user toggle or allow.conf presentation-trust. */ bool js;` |
| `js_mode` | type_alias | `include/webcaps.h:58` | `typedef struct wc_input { jsp_mode js_mode;` |
| `wc_caps` | struct | `include/webcaps.h:38` | `` |
| `wc_input` | struct | `include/webcaps.h:58` | `` |
| `wc_tick_quota` | function | `include/webcaps.h:93` | `int wc_tick_quota(const wc_caps *c);` |
| `FREEDOM_WEBCRYPTO_H` | macro | `include/webcrypto.h:4` | `#define FREEDOM_WEBCRYPTO_H` |
| `WCR_MAX_DER` | macro | `include/webcrypto.h:16` | `#define WCR_MAX_DER` |
| `WCR_MAX_DIGEST` | macro | `include/webcrypto.h:17` | `#define WCR_MAX_DIGEST` |
| `WCR_MAX_POINT` | macro | `include/webcrypto.h:15` | `#define WCR_MAX_POINT` |
| `WCR_MAX_SCALAR` | macro | `include/webcrypto.h:14` | `#define WCR_MAX_SCALAR` |
| `wcr_aes_cbc` | function | `include/webcrypto.h:46` | `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, size_t n, uint8_t...` |
| `wcr_aes_ctr` | function | `include/webcrypto.h:49` | `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits, const uint8_t *in...` |
| `wcr_aes_gcm` | function | `include/webcrypto.h:42` | `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen, const uint8_t *aad...` |
| `wcr_ec_check` | function | `include/webcrypto.h:27` | `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen);` |
| `wcr_ec_generate` | function | `include/webcrypto.h:25` | `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q);` |
| `wcr_ec_pair_check` | function | `include/webcrypto.h:29` | `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q);` |
| `wcr_ecdh` | function | `include/webcrypto.h:31` | `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z);` |
| `wcr_ecdsa_sign` | function | `include/webcrypto.h:33` | `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q, const uint8_t *msg, size_t n...` |
| `wcr_ecdsa_verify` | function | `include/webcrypto.h:36` | `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n, const uint8_t *sig...` |
| `wcr_hash_len` | function | `include/webcrypto.h:21` | `size_t wcr_hash_len(wcr_hash h);` |
| `wcr_hkdf` | function | `include/webcrypto.h:51` | `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn, const uint8_t *info, size_t...` |
| `wcr_hmac` | function | `include/webcrypto.h:39` | `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *out);` |
| `wcr_pbkdf2` | function | `include/webcrypto.h:53` | `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn, unsigned iterations...` |
| `wcr_pkcs8_decode` | function | `include/webcrypto.h:59` | `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q);` |
| `wcr_pkcs8_encode` | function | `include/webcrypto.h:58` | `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, size_t *len);` |
| `wcr_point_len` | function | `include/webcrypto.h:20` | `size_t wcr_point_len(wcr_curve c);` |
| `wcr_prime` | function | `include/webcrypto.h:61` | `void wcr_prime(void);` |
| `wcr_random` | function | `include/webcrypto.h:23` | `int wcr_random(uint8_t *out, size_t n);` |
| `wcr_scalar_len` | function | `include/webcrypto.h:19` | `size_t wcr_scalar_len(wcr_curve c);` |
| `wcr_spki_decode` | function | `include/webcrypto.h:57` | `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q);` |
| `wcr_spki_encode` | function | `include/webcrypto.h:56` | `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len);` |
| `FREEDOM_WEBEXT_H` | macro | `include/webext.h:2` | `#define FREEDOM_WEBEXT_H` |
| `WX_MAX_BUNDLE` | macro | `include/webext.h:25` | `#define WX_MAX_BUNDLE` |
| `WX_MAX_DECLARED_RULESETS` | macro | `include/webext.h:23` | `#define WX_MAX_DECLARED_RULESETS` |
| `WX_MAX_EXTS` | macro | `include/webext.h:27` | `#define WX_MAX_EXTS` |
| `WX_MAX_FILES` | macro | `include/webext.h:21` | `#define WX_MAX_FILES` |
| `WX_MAX_FILE_BYTES` | macro | `include/webext.h:24` | `#define WX_MAX_FILE_BYTES` |
| `WX_MAX_ITEMS` | macro | `include/webext.h:26` | `#define WX_MAX_ITEMS` |
| `WX_MAX_MANIFEST` | macro | `include/webext.h:18` | `#define WX_MAX_MANIFEST` |
| `WX_MAX_PATTERNS` | macro | `include/webext.h:20` | `#define WX_MAX_PATTERNS` |
| `WX_MAX_RULESETS` | macro | `include/webext.h:22` | `#define WX_MAX_RULESETS` |
| `WX_MAX_SCRIPTS` | macro | `include/webext.h:19` | `#define WX_MAX_SCRIPTS` |
| `WX_MAX_TEXT_FIELD` | macro | `include/webext.h:28` | `#define WX_MAX_TEXT_FIELD` |
| `WX_URL_MAX` | macro | `include/webext.h:29` | `#define WX_URL_MAX` |
| `exclude_globs` | type_alias | `include/webext.h:47` | `typedef struct wx_cscript { wx_list matches, exclude_matches, include_globs, exclude_globs;` |
| `global` | function | `include/webext.h:150` | `* defines no global (spec/webext.md section 6). NULL when there is nothing to run, no META, * or on OOM. */ char...` |
| `inconsistency` | function | `include/webext.h:144` | `* inconsistency (the bundle is then ignored whole). Every JS/CSS item's ext must have a * META item with the same...` |
| `kind` | type_alias | `include/webext.h:131` | `typedef struct wx_item { wx_item_kind kind;` |
| `manifest_version` | type_alias | `include/webext.h:53` | `typedef struct wx_manifest { int manifest_version;` |
| `wx_buf` | struct | `include/webext.h:108` | `` |
| `wx_buf_add` | function | `include/webext.h:119` | `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, size_t len);` |
| `wx_buf_free` | function | `include/webext.h:130` | `void wx_buf_free(wx_buf *b);` |
| `wx_buf_init` | function | `include/webext.h:115` | `void wx_buf_init(wx_buf *b);` |
| `wx_buf_mark` | function | `include/webext.h:123` | `size_t wx_buf_mark(const wx_buf *b, uint32_t *count);` |
| `wx_buf_rollback` | function | `include/webext.h:124` | `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count);` |
| `wx_buf_take` | function | `include/webext.h:128` | `uint8_t *wx_buf_take(wx_buf *b, size_t *len);` |
| `wx_bundle_ext_mask` | function | `include/webext.h:141` | `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n);` |
| `wx_cscript` | struct | `include/webext.h:47` | `` |
| `wx_cscript_applies` | function | `include/webext.h:99` | `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame);` |
| `wx_ext_url` | function | `include/webext.h:84` | `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap);` |
| `wx_glob` | function | `include/webext.h:95` | `int wx_glob(const char *glob, const char *url);` |
| `wx_i18n_expand` | function | `include/webext.h:104` | `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen);` |
| `wx_item` | struct | `include/webext.h:132` | `` |
| `wx_js_program_ch` | function | `include/webext.h:157` | `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, const char *chan, size_t *len);` |
| `wx_list` | struct | `include/webext.h:41` | `` |
| `wx_manifest` | struct | `include/webext.h:54` | `` |
| `wx_manifest_free` | function | `include/webext.h:79` | `void wx_manifest_free(wx_manifest *m);` |
| `wx_match_pattern` | function | `include/webext.h:92` | `int wx_match_pattern(const char *pattern, const char *url);` |
| `wx_path_ok` | function | `include/webext.h:88` | `int wx_path_ok(const char *rel);` |
| `FREEDOM_WEBEXT_STORE_H` | macro | `include/webext_store.h:2` | `#define FREEDOM_WEBEXT_STORE_H` |
| `WXS_DISABLED_EXT` | macro | `include/webext_store.h:30` | `#define WXS_DISABLED_EXT` |
| `make` | function | `include/webext_store.h:49` | `* parent is about to make (spec/dnr.md): dest is an rqm_dest, initiator the asking document * (NULL = the user)...` |
| `none` | function | `include/webext_store.h:108` | `* when it has none (spec/ext_background.md). Free with free(). */ uint8_t *wxs_bg_bundle(const wxs_store *s, size_t...` |
| `wxs_apply_api` | function | `include/webext_store.h:72` | `int wxs_apply_api(wxs_store *s, const struct xa_state *api, size_t ext, const struct xa_result *res);` |
| `wxs_bg_doc` | function | `include/webext_store.h:102` | `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len);` |
| `wxs_bundle_for` | function | `include/webext_store.h:42` | `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len);` |
| `wxs_count` | function | `include/webext_store.h:36` | `size_t wxs_count(const wxs_store *s);` |
| `wxs_ext_applies` | function | `include/webext_store.h:92` | `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame);` |
| `wxs_ext_id` | function | `include/webext_store.h:105` | `const char *wxs_ext_id(const wxs_store *s, size_t ext);` |
| `wxs_ext_index` | function | `include/webext_store.h:112` | `size_t wxs_ext_index(const wxs_store *s, const char *id);` |
| `wxs_free` | function | `include/webext_store.h:78` | `void wxs_free(wxs_store *s);` |
| `wxs_id` | function | `include/webext_store.h:37` | `const char *wxs_id(const wxs_store *s, size_t i);` |
| `wxs_is_disabled` | function | `include/webext_store.h:31` | `int wxs_is_disabled(const char *name);` |
| `wxs_load_dirs` | function | `include/webext_store.h:34` | `wxs_store *wxs_load_dirs(const hcf_dirs *dirs);` |
| `wxs_load_root` | function | `include/webext_store.h:26` | `wxs_store *wxs_load_root(const char *root);` |
| `wxs_manifest_json` | function | `include/webext_store.h:95` | `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len);` |
| `wxs_mime_of` | function | `include/webext_store.h:58` | `const char *wxs_mime_of(const char *path);` |
| `wxs_name` | function | `include/webext_store.h:38` | `const char *wxs_name(const wxs_store *s, size_t i);` |
| `wxs_net_rule_count` | function | `include/webext_store.h:75` | `size_t wxs_net_rule_count(const wxs_store *s);` |
| `wxs_options` | function | `include/webext_store.h:116` | `const char *wxs_options(const wxs_store *s, size_t ext);` |
| `wxs_page_bundle` | function | `include/webext_store.h:119` | `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, size_t *len);` |
| `wxs_page_read` | function | `include/webext_store.h:124` | `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const char **mime);` |
| `wxs_popup` | function | `include/webext_store.h:115` | `const char *wxs_popup(const wxs_store *s, size_t ext);` |
| `wxs_read` | function | `include/webext_store.h:97` | `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len);` |
| `wxs_redirect_body` | function | `include/webext_store.h:55` | `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len);` |
| `wxs_set_dynamic` | function | `include/webext_store.h:88` | `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len);` |
| `wxs_set_net` | function | `include/webext_store.h:65` | `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len, const char *rules, size_t rules_len);` |
| `wxs_store` | type_alias | `include/webext_store.h:20` | `typedef struct wxs_store wxs_store;` |
| `wxs_styles` | function | `include/webext_store.h:46` | `int wxs_styles(const wxs_store *s, const char *url, int is_frame);` |
| `xa_result` | struct | `include/webext_store.h:69` | `` |
| `xa_state` | struct | `include/webext_store.h:68` | `` |
| `FREEDOM_WEBFONT_H` | macro | `include/webfont.h:2` | `#define FREEDOM_WEBFONT_H` |
| `WF_DATA_URL_MAX` | macro | `include/webfont.h:29` | `#define WF_DATA_URL_MAX` |
| `WF_FAMILY_MAX` | macro | `include/webfont.h:20` | `#define WF_FAMILY_MAX` |
| `WF_FORMAT_MAX` | macro | `include/webfont.h:22` | `#define WF_FORMAT_MAX` |
| `WF_MAX_FACE_BYTES` | macro | `include/webfont.h:24` | `#define WF_MAX_FACE_BYTES` |
| `WF_MAX_REFS` | macro | `include/webfont.h:23` | `#define WF_MAX_REFS` |
| `WF_MAX_TOTAL_BYTES` | macro | `include/webfont.h:25` | `#define WF_MAX_TOTAL_BYTES` |
| `WF_URL_MAX` | macro | `include/webfont.h:21` | `#define WF_URL_MAX` |
| `boundaries` | function | `include/webfont.h:59` | `* boundaries (scan_inline accumulation, loader collection). */ void wf_ref_move(wf_ref *dst, wf_ref *src);` |
| `family` | type_alias | `include/webfont.h:30` | `typedef struct wf_ref { char family[WF_FAMILY_MAX];` |
| `here` | function | `include/webfont.h:40` | `* set with the decoded bytes owned here (freed by wf_list_free);` |
| `wf_list` | struct | `include/webfont.h:48` | `` |
| `wf_list_free` | function | `include/webfont.h:55` | `void wf_list_free(wf_list *l);` |
| `wf_name_hash` | function | `include/webfont.h:71` | `static inline unsigned wf_name_hash(const char *s, size_t n)` |
| `wf_ref` | struct | `include/webfont.h:31` | `` |
| `wf_scan` | function | `include/webfont.h:54` | `int wf_scan(const char *css, size_t len, wf_list *out);` |
| `wf_supported_format` | function | `include/webfont.h:62` | `int wf_supported_format(const char *fmt);` |
| `wf_weight_face` | function | `include/webfont.h:85` | `static inline unsigned wf_weight_face(unsigned h, int weight)` |
| `FREEDOM_WEBFONT_LOAD_H` | macro | `include/webfont_load.h:2` | `#define FREEDOM_WEBFONT_LOAD_H` |
| `WF_LOAD_MAX_FETCHES` | macro | `include/webfont_load.h:54` | `#define WF_LOAD_MAX_FETCHES` |
| `WF_LOAD_MAX_KEYS` | macro | `include/webfont_load.h:53` | `#define WF_LOAD_MAX_KEYS` |
| `WF_LOAD_TRIES_PER_KEY` | macro | `include/webfont_load.h:52` | `#define WF_LOAD_TRIES_PER_KEY` |
| `free` | function | `include/webfont_load.h:31` | `* free()), *out_status the HTTP status. Nonzero on refusal/error (fail-closed: * the face is skipped, never the...` |
| `skipped` | function | `include/webfont_load.h:47` | `* URLs are skipped (no base). Returns faces registered (>= 0) otherwise. */ int wf_load_document(wf_fetch_fn fetch...` |
| `wf_prefetch_document` | function | `include/webfont_load.h:58` | `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url, const wf_sheet *extern_sheets, size_t...` |
| `wf_sheet` | struct | `include/webfont_load.h:24` | `` |
| `FREEDOM_WIRE_IDENTITY_H` | macro | `include/wire_identity.h:2` | `#define FREEDOM_WIRE_IDENTITY_H` |
| `WID_DC_LEN` | macro | `include/wire_identity.h:42` | `#define WID_DC_LEN` |
| `WID_ECH_ENC` | macro | `include/wire_identity.h:36` | `#define WID_ECH_ENC` |
| `WID_ECH_LEN` | macro | `include/wire_identity.h:39` | `#define WID_ECH_LEN` |
| `WID_ECH_PAYLOAD` | macro | `include/wire_identity.h:37` | `#define WID_ECH_PAYLOAD` |
| `WID_ECH_RANDOM` | macro | `include/wire_identity.h:38` | `#define WID_ECH_RANDOM` |
| `WID_EXT_DELEGATED_CRED` | macro | `include/wire_identity.h:30` | `#define WID_EXT_DELEGATED_CRED` |
| `WID_EXT_ECH` | macro | `include/wire_identity.h:31` | `#define WID_EXT_ECH` |
| `WID_EXT_RECORD_SIZE_LIMIT` | macro | `include/wire_identity.h:29` | `#define WID_EXT_RECORD_SIZE_LIMIT` |
| `WID_GROUPS` | macro | `include/wire_identity.h:22` | `#define WID_GROUPS` |
| `WID_H2_CONN_WINDOW` | macro | `include/wire_identity.h:48` | `#define WID_H2_CONN_WINDOW` |
| `WID_H2_MAX_HDRS` | macro | `include/wire_identity.h:49` | `#define WID_H2_MAX_HDRS` |
| `WID_H2_SETTINGS` | macro | `include/wire_identity.h:47` | `#define WID_H2_SETTINGS` |
| `WID_RSL_MIN` | macro | `include/wire_identity.h:33` | `#define WID_RSL_MIN` |
| `WID_RSL_VALUE` | macro | `include/wire_identity.h:32` | `#define WID_RSL_VALUE` |
| `WID_SIGALGS` | macro | `include/wire_identity.h:23` | `#define WID_SIGALGS` |
| `WID_SIGALGS_PQ` | macro | `include/wire_identity.h:27` | `#define WID_SIGALGS_PQ` |
| `WID_TLS12_CIPHERS` | macro | `include/wire_identity.h:16` | `#define WID_TLS12_CIPHERS` |
| `WID_TLS13_CIPHERS` | macro | `include/wire_identity.h:15` | `#define WID_TLS13_CIPHERS` |
| `wid_dc_body` | variable | `include/wire_identity.h:43` | `extern const uint8_t wid_dc_body[WID_DC_LEN];` |
| `wid_ech_grease` | function | `include/wire_identity.h:85` | `size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap);` |
| `wid_h2_hdr` | struct | `include/wire_identity.h:51` | `` |
| `wid_h2_order` | function | `include/wire_identity.h:77` | `size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap);` |
| `wid_h2_rank` | function | `include/wire_identity.h:72` | `int wid_h2_rank(const uint8_t *name, size_t len);` |
| `wid_h2_setting` | struct | `include/wire_identity.h:46` | `` |
| `wid_h2_settings` | function | `include/wire_identity.h:69` | `size_t wid_h2_settings(wid_h2_setting *out, size_t cap);` |
| `wid_rsl_parse` | function | `include/wire_identity.h:81` | `int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment);` |
| `FREEDOM_WIRE_TLS_H` | macro | `include/wire_tls.h:2` | `#define FREEDOM_WIRE_TLS_H` |
| `closed` | function | `include/wire_tls.h:19` | `* 0 when OpenSSL refused a part: the caller fails closed (no connection with a half profile). */ int wtl_apply(void...` |
| `wtl_opts` | struct | `include/wire_tls.h:10` | `` |
| `FREEDOM_WL_DISPLAY_H` | macro | `include/wl_display.h:6` | `#define FREEDOM_WL_DISPLAY_H` |
| `WD_NONE` | macro | `include/wl_display.h:11` | `#define WD_NONE` |
| `WD_OK` | macro | `include/wl_display.h:10` | `#define WD_OK` |
| `pure` | function | `include/wl_display.h:3` | `* wd_pick is pure (no I/O);` |
| `wd_pick` | function | `include/wl_display.h:16` | `int wd_pick(const char *const *names, size_t n, char *out, size_t cap);` |
| `wd_resolve_env` | function | `include/wl_display.h:20` | `int wd_resolve_env(void);` |
| `FREEDOM_WL_GUARD_H` | macro | `include/wl_guard.h:2` | `#define FREEDOM_WL_GUARD_H` |
| `wl_display` | struct | `include/wl_guard.h:8` | `` |
| `wl_guard` | type_alias | `include/wl_guard.h:21` | `typedef struct wl_guard wl_guard;` |
| `wlg_start` | function | `include/wl_guard.h:25` | `wl_guard *wlg_start(struct wl_display *display);` |
| `wlg_stop` | function | `include/wl_guard.h:28` | `void wlg_stop(wl_guard *g);` |
| `FREEDOM_WS_HUB_H` | macro | `include/ws_hub.h:2` | `#define FREEDOM_WS_HUB_H` |
| `WH_CLOSE_ABNORMAL` | macro | `include/ws_hub.h:27` | `#define WH_CLOSE_ABNORMAL` |
| `WH_MAX` | macro | `include/ws_hub.h:21` | `#define WH_MAX` |
| `generation` | function | `include/ws_hub.h:50` | `* previous generation (before wh_close_all) are closed and dropped silently. */ void wh_on_notify(wh_hub *h...` |
| `wh_close` | function | `include/ws_hub.h:58` | `void wh_close(wh_hub *h, int id);` |
| `wh_close_all` | function | `include/ws_hub.h:61` | `void wh_close_all(wh_hub *h);` |
| `wh_count` | function | `include/ws_hub.h:73` | `size_t wh_count(const wh_hub *h);` |
| `wh_free` | function | `include/ws_hub.h:38` | `void wh_free(wh_hub *h);` |
| `wh_hub` | type_alias | `include/ws_hub.h:30` | `typedef struct wh_hub wh_hub;` |
| `wh_new` | function | `include/ws_hub.h:34` | `wh_hub *wh_new(void);` |
| `wh_notify_fd` | function | `include/ws_hub.h:41` | `int wh_notify_fd(const wh_hub *h);` |
| `wh_on_readable` | function | `include/ws_hub.h:70` | `void wh_on_readable(wh_hub *h, int id, wh_emit_fn emit, void *ctx);` |
| `wh_open_async` | function | `include/ws_hub.h:46` | `int wh_open_async(wh_hub *h, int id, const char *url, const sf_config *cfg);` |
| `wh_poll_fds` | function | `include/ws_hub.h:65` | `size_t wh_poll_fds(const wh_hub *h, struct pollfd *out, int *ids, size_t cap);` |
| `wh_send` | function | `include/ws_hub.h:54` | `int wh_send(wh_hub *h, int id, const void *data, size_t len, int binary);` |
| `FREEDOM_XFER_LOOP_H` | macro | `include/xfer_loop.h:2` | `#define FREEDOM_XFER_LOOP_H` |
| `FREEDOM_ZIP_READ_H` | macro | `include/zip_read.h:2` | `#define FREEDOM_ZIP_READ_H` |
| `ZR_MAX_ARCHIVE` | macro | `include/zip_read.h:19` | `#define ZR_MAX_ARCHIVE` |
| `ZR_MAX_ENTRIES` | macro | `include/zip_read.h:20` | `#define ZR_MAX_ENTRIES` |
| `ZR_MAX_NAME` | macro | `include/zip_read.h:21` | `#define ZR_MAX_NAME` |
| `out` | function | `include/zip_read.h:43` | `* most cap and everything checks out (method, sizes, CRC-32, local header). NULL otherwise. */ uint8_t...` |
| `zr_archive` | type_alias | `include/zip_read.h:22` | `typedef struct zr_archive zr_archive;` |
| `zr_count` | function | `include/zip_read.h:34` | `size_t zr_count(const zr_archive *a);` |
| `zr_crx_payload` | function | `include/zip_read.h:32` | `const uint8_t *zr_crx_payload(const uint8_t *data, size_t len, size_t *zip_len);` |
| `zr_find` | function | `include/zip_read.h:40` | `long zr_find(const zr_archive *a, const char *name);` |
| `zr_free` | function | `include/zip_read.h:47` | `void zr_free(zr_archive *a);` |
| `zr_name` | function | `include/zip_read.h:37` | `const char *zr_name(const zr_archive *a, size_t i);` |
| `zr_open` | function | `include/zip_read.h:27` | `zr_archive *zr_open(const uint8_t *data, size_t len);` |
| `FREEDOM_ZOOM_H` | macro | `include/zoom.h:2` | `#define FREEDOM_ZOOM_H` |
| `ZM_DEFAULT_PCT` | macro | `include/zoom.h:23` | `#define ZM_DEFAULT_PCT` |
| `ZM_MAX_PCT` | macro | `include/zoom.h:22` | `#define ZM_MAX_PCT` |
| `ZM_MIN_PCT` | macro | `include/zoom.h:21` | `#define ZM_MIN_PCT` |
| `zm_apply` | function | `include/zoom.h:42` | `double zm_apply(double base_px, int pct);` |
| `zm_clamp` | function | `include/zoom.h:26` | `int zm_clamp(int pct);` |
| `zm_reset` | function | `include/zoom.h:35` | `int zm_reset(void);` |
| `zm_scale` | function | `include/zoom.h:38` | `double zm_scale(int pct);` |
| `zm_zoom_in` | function | `include/zoom.h:29` | `int zm_zoom_in(int pct);` |
| `zm_zoom_out` | function | `include/zoom.h:32` | `int zm_zoom_out(int pct);` |
| `ab_canonical` | function | `src/about_page.c:61` | `const char *ab_canonical(ab_page p)` |
| `ab_classify` | function | `src/about_page.c:37` | `ab_page ab_classify(const char *url, const char **query)` |
| `ab_name` | struct | `src/about_page.c:10` | `` |
| `ab_query_len` | function | `src/about_page.c:54` | `unsigned long ab_query_len(const char *query)` |
| `lower` | function | `src/about_page.c:26` | `static char lower(char c)` |
| `match_ci` | function | `src/about_page.c:30` | `static size_t match_ci(const char *s, const char *lit)` |
| `anc_collect` | function | `src/anchor.c:93` | `size_t anc_collect(const dom_index *idx, dom_node_id target, dom_node_id *out, size_t cap,       ...` |
| `anc_percent_decode` | function | `src/anchor.c:15` | `size_t anc_percent_decode(const char *in, char *out, size_t cap)` |
| `anc_resolve` | function | `src/anchor.c:63` | `anc_kind anc_resolve(const dom_index *idx, const char *fragment, dom_node_id *out)` |
| `anc_scroll_for` | function | `src/anchor.c:142` | `double anc_scroll_for(double top, double max_scroll)` |
| `anc_target_box` | function | `src/anchor.c:110` | `int anc_target_box(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub,               ...` |
| `anc_target_top` | function | `src/anchor.c:134` | `int anc_target_top(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub,               ...` |
| `first_named_a` | function | `src/anchor.c:35` | `static dom_node_id first_named_a(const dom_index *idx, const char *name)` |
| `hex_val` | function | `src/anchor.c:8` | `static int hex_val(int c)` |
| `is_top` | function | `src/anchor.c:59` | `static int is_top(const char *s)` |
| `next_preorder` | function | `src/anchor.c:81` | `static dom_node_id next_preorder(const dom_index *idx, dom_node_id cur, dom_node_id root,        ...` |
| `potential_indicated` | function | `src/anchor.c:54` | `static dom_node_id potential_indicated(const dom_index *idx, const char *s)` |
| `fp_accept_language` | function | `src/anti_fp.c:27` | `const char *fp_accept_language(void)` |
| `fp_accept_language_header` | function | `src/anti_fp.c:31` | `const char *fp_accept_language_header(void)` |
| `fp_app_code_name` | function | `src/anti_fp.c:61` | `const char *fp_app_code_name(void)` |
| `fp_app_name` | function | `src/anti_fp.c:69` | `const char *fp_app_name(void)` |
| `fp_app_version` | function | `src/anti_fp.c:57` | `const char *fp_app_version(void)` |
| `fp_bucket_screen` | function | `src/anti_fp.c:99` | `void fp_bucket_screen(int w, int h, int *out_w, int *out_h)` |
| `fp_build_id` | function | `src/anti_fp.c:81` | `const char *fp_build_id(void)` |
| `fp_coarsen_time_ms` | function | `src/anti_fp.c:17` | `uint64_t fp_coarsen_time_ms(uint64_t raw_ms)` |
| `fp_cookie_enabled` | function | `src/anti_fp.c:93` | `int fp_cookie_enabled(void)` |
| `fp_device_memory_gb` | function | `src/anti_fp.c:51` | `int fp_device_memory_gb(void)` |
| `fp_hardware_concurrency` | function | `src/anti_fp.c:47` | `int fp_hardware_concurrency(void)` |
| `fp_max_touch_points` | function | `src/anti_fp.c:85` | `int fp_max_touch_points(void)` |
| `fp_on_line` | function | `src/anti_fp.c:89` | `int fp_on_line(void)` |
| `fp_origin_key` | function | `src/anti_fp.c:139` | `uint64_t fp_origin_key(uint64_t session_key, const char *registrable_domain)` |
| `fp_oscpu` | function | `src/anti_fp.c:77` | `const char *fp_oscpu(void)` |
| `fp_perturb` | function | `src/anti_fp.c:128` | `void fp_perturb(uint8_t *buf, size_t len, uint64_t session_key)` |
| `fp_platform` | function | `src/anti_fp.c:39` | `const char *fp_platform(void)` |

Next: [SYMBOLS_p11.md](SYMBOLS_p11.md)
