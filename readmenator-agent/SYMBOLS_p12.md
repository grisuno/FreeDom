# Symbols (page 12 of 33)
Previous: [SYMBOLS_p11.md](SYMBOLS_p11.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `tf_cursor` | function | `include/textfield.h:76` | `size_t tf_cursor(const tf_field *f);` |
| `tf_delete` | function | `include/textfield.h:54` | `void tf_delete(tf_field *f);` |
| `tf_edge` | function | `include/textfield.h:60` | `void tf_edge(tf_field *f, int dir, int extend);` |
| `tf_end` | function | `include/textfield.h:63` | `void tf_end(tf_field *f);` |
| `tf_field` | struct | `include/textfield.h:22` | `` |
| `tf_free` | function | `include/textfield.h:41` | `void tf_free(tf_field *f);` |
| `tf_history` | struct | `include/textfield.h:19` | `` |
| `tf_home` | function | `include/textfield.h:62` | `void tf_home(tf_field *f);` |
| `tf_init` | function | `include/textfield.h:40` | `void tf_init(tf_field *f);` |
| `tf_len` | function | `include/textfield.h:75` | `size_t tf_len(const tf_field *f);` |
| `tf_move` | function | `include/textfield.h:57` | `void tf_move(tf_field *f, long delta);` |
| `tf_pick_word` | function | `include/textfield.h:65` | `void tf_pick_word(tf_field *f, size_t pos);` |
| `tf_redo` | function | `include/textfield.h:72` | `int tf_redo(tf_field *f);` |
| `tf_select_all` | function | `include/textfield.h:64` | `void tf_select_all(tf_field *f);` |
| `tf_selection` | function | `include/textfield.h:68` | `int tf_selection(const tf_field *f, size_t *a, size_t *b);` |
| `tf_status` | enum | `include/textfield.h:33` | `` |
| `tf_step` | function | `include/textfield.h:58` | `void tf_step(tf_field *f, long delta, int extend);` |
| `tf_take` | function | `include/textfield.h:42` | `void tf_take(tf_field *dst, tf_field *src);` |
| `tf_text` | function | `include/textfield.h:74` | `const char *tf_text(const tf_field *f);` |
| `tf_to` | function | `include/textfield.h:61` | `void tf_to(tf_field *f, size_t pos, int extend);` |
| `tf_undo` | function | `include/textfield.h:71` | `int tf_undo(tf_field *f);` |
| `tf_word` | function | `include/textfield.h:59` | `void tf_word(tf_field *f, int dir, int extend);` |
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
| `URL_ERR_NOT_HTTPS` | function | `include/url.h:131` | `* URL_ERR_NOT_HTTPS (out untouched);` |
| `URL_MAX_LEN` | macro | `include/url.h:30` | `#define URL_MAX_LEN` |
| `URL_SEARCH_ENDPOINT` | macro | `include/url.h:76` | `#define URL_SEARCH_ENDPOINT` |
| `password` | function | `include/url.h:181` | `* username and password (owned, must be freed) into *username_out and * *password_out, and returns URL_OK. When...` |
| `path` | function | `include/url.h:137` | `* absolute path ("file:///..."). NULL => 0. */ int url_is_file(const char *s);` |
| `url` | function | `include/url.h:148` | `* Every field ALIASES the input url (not owned, valid while url is alive);` |
| `url_authority_len` | function | `include/url.h:51` | `size_t url_authority_len(const char *url);` |
| `url_file_path` | function | `include/url.h:143` | `const char *url_file_path(const char *s);` |
| `url_has_scheme` | function | `include/url.h:46` | `int url_has_scheme(const char *s);` |
| `url_is_extension` | function | `include/url.h:205` | `int url_is_extension(const char *s);` |
| `url_is_https` | function | `include/url.h:42` | `int url_is_https(const char *s);` |
| `url_omni_kind` | enum | `include/url.h:78` | `` |
| `url_parts` | struct | `include/url.h:151` | `` |
| `url_search_endpoint` | function | `include/url.h:117` | `const char *url_search_endpoint(url_search_engine e);` |
| `url_search_engine` | enum | `include/url.h:101` | `` |
| `url_search_engine_host` | function | `include/url.h:119` | `const char *url_search_engine_host(url_search_engine e);` |
| `url_search_engine_name` | function | `include/url.h:118` | `const char *url_search_engine_name(url_search_engine e);` |
| `url_split` | function | `include/url.h:175` | `* it for a network or storage decision: those take url_split (https-only). */ url_status url_split_location(const...` |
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
| `FREEDOM_WEB_REQUEST_H` | macro | `include/web_request.h:2` | `#define FREEDOM_WEB_REQUEST_H` |
| `WR_MAX_EXTS` | macro | `include/web_request.h:17` | `#define WR_MAX_EXTS` |
| `WR_MAX_HEADERS` | macro | `include/web_request.h:20` | `#define WR_MAX_HEADERS` |
| `WR_MAX_LISTENERS` | macro | `include/web_request.h:18` | `#define WR_MAX_LISTENERS` |
| `WR_MAX_REDIRECTS` | macro | `include/web_request.h:22` | `#define WR_MAX_REDIRECTS` |
| `WR_MAX_URL` | macro | `include/web_request.h:21` | `#define WR_MAX_URL` |
| `WR_MAX_URLS` | macro | `include/web_request.h:19` | `#define WR_MAX_URLS` |
| `url` | function | `include/web_request.h:73` | `* goes to url (cap bytes);` |
| `wr_answer_headers` | function | `include/web_request.h:80` | `int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block, size_t cap);` |
| `wr_answer_id` | function | `include/web_request.h:70` | `int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen);` |
| `wr_ext_gone` | function | `include/web_request.h:62` | `void wr_ext_gone(wr_state *s, uint16_t ext);` |
| `wr_free` | function | `include/web_request.h:48` | `void wr_free(wr_state *s);` |
| `wr_may_block` | function | `include/web_request.h:55` | `int wr_may_block(const wr_state *s, uint16_t ext);` |
| `wr_message` | function | `include/web_request.h:59` | `int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len);` |
| `wr_new` | function | `include/web_request.h:47` | `wr_state *wr_new(void);` |
| `wr_question` | function | `include/web_request.h:66` | `char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask, int *blocking...` |
| `wr_request` | struct | `include/web_request.h:31` | `` |
| `wr_set_ext` | function | `include/web_request.h:52` | `int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len);` |
| `wr_state` | type_alias | `include/web_request.h:28` | `typedef struct wr_state wr_state;` |
| `wr_type_name` | function | `include/web_request.h:83` | `const char *wr_type_name(int dest);` |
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
| `chan` | function | `include/webext.h:163` | `* channel offered as chan (taken and deleted first). json: the object of the wire message "i" *...` |
| `exclude_globs` | type_alias | `include/webext.h:47` | `typedef struct wx_cscript { wx_list matches, exclude_matches, include_globs, exclude_globs;` |
| `inconsistency` | function | `include/webext.h:151` | `* inconsistency (the bundle is then ignored whole). Every JS/CSS item's ext must have a * META item with the same...` |
| `kind` | type_alias | `include/webext.h:134` | `typedef struct wx_item { wx_item_kind kind;` |
| `manifest_version` | type_alias | `include/webext.h:53` | `typedef struct wx_manifest { int manifest_version;` |
| `page` | function | `include/webext.h:158` | `* under that global of the page (js_ext.h: an identifier, taken and deleted);` |
| `wx_buf` | struct | `include/webext.h:111` | `` |
| `wx_buf_add` | function | `include/webext.h:122` | `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, size_t len);` |
| `wx_buf_free` | function | `include/webext.h:133` | `void wx_buf_free(wx_buf *b);` |
| `wx_buf_init` | function | `include/webext.h:118` | `void wx_buf_init(wx_buf *b);` |
| `wx_buf_mark` | function | `include/webext.h:126` | `size_t wx_buf_mark(const wx_buf *b, uint32_t *count);` |
| `wx_buf_rollback` | function | `include/webext.h:127` | `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count);` |
| `wx_buf_take` | function | `include/webext.h:131` | `uint8_t *wx_buf_take(wx_buf *b, size_t *len);` |
| `wx_bundle_ext_mask` | function | `include/webext.h:148` | `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n);` |
| `wx_cscript` | struct | `include/webext.h:47` | `` |
| `wx_cscript_applies` | function | `include/webext.h:102` | `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame);` |
| `wx_empty_bundle` | function | `include/webext.h:145` | `uint8_t *wx_empty_bundle(size_t *len);` |
| `wx_ext_url` | function | `include/webext.h:87` | `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap);` |
| `wx_glob` | function | `include/webext.h:98` | `int wx_glob(const char *glob, const char *url);` |
| `wx_i18n_expand` | function | `include/webext.h:107` | `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen);` |
| `wx_item` | struct | `include/webext.h:135` | `` |
| `wx_js_program_ch` | function | `include/webext.h:170` | `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, const char *chan, size_t *len);` |
| `wx_js_world` | function | `include/webext.h:160` | `char *wx_js_world(const wx_item *meta, const char *chan, size_t *len);` |
| `wx_list` | struct | `include/webext.h:41` | `` |
| `wx_manifest` | struct | `include/webext.h:54` | `` |
| `wx_manifest_free` | function | `include/webext.h:82` | `void wx_manifest_free(wx_manifest *m);` |
| `wx_match_pattern` | function | `include/webext.h:95` | `int wx_match_pattern(const char *pattern, const char *url);` |
| `wx_path_ok` | function | `include/webext.h:91` | `int wx_path_ok(const char *rel);` |
| `FREEDOM_WEBEXT_STORE_H` | macro | `include/webext_store.h:2` | `#define FREEDOM_WEBEXT_STORE_H` |
| `WXS_DISABLED_EXT` | macro | `include/webext_store.h:30` | `#define WXS_DISABLED_EXT` |
| `make` | function | `include/webext_store.h:49` | `* parent is about to make (spec/dnr.md): dest is an rqm_dest, initiator the asking document * (NULL = the user)...` |
| `none` | function | `include/webext_store.h:135` | `* when it has none (spec/ext_background.md). Free with free(). */ uint8_t *wxs_bg_bundle(const wxs_store *s, size_t...` |
| `reach` | function | `include/webext_store.h:128` | `* its own pages reach (spec/ext_background.md "Red"). */ int wxs_host_allowed(const wxs_store *s, size_t ext, const...` |
| `wxs_apply_api` | function | `include/webext_store.h:86` | `int wxs_apply_api(wxs_store *s, const struct xa_state *api, size_t ext, const struct xa_result *res);` |
| `wxs_bg_doc` | function | `include/webext_store.h:124` | `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len);` |
| `wxs_bg_path` | function | `include/webext_store.h:118` | `const char *wxs_bg_path(const wxs_store *s, size_t ext);` |
| `wxs_bundle_for` | function | `include/webext_store.h:42` | `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len);` |
| `wxs_count` | function | `include/webext_store.h:36` | `size_t wxs_count(const wxs_store *s);` |
| `wxs_ext_applies` | function | `include/webext_store.h:106` | `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame);` |
| `wxs_ext_id` | function | `include/webext_store.h:132` | `const char *wxs_ext_id(const wxs_store *s, size_t ext);` |
| `wxs_ext_index` | function | `include/webext_store.h:139` | `size_t wxs_ext_index(const wxs_store *s, const char *id);` |
| `wxs_free` | function | `include/webext_store.h:92` | `void wxs_free(wxs_store *s);` |
| `wxs_has_action` | function | `include/webext_store.h:142` | `int wxs_has_action(const wxs_store *s, size_t ext);` |
| `wxs_hdr_ask` | struct | `include/webext_store.h:59` | `` |
| `wxs_id` | function | `include/webext_store.h:37` | `const char *wxs_id(const wxs_store *s, size_t i);` |
| `wxs_is_disabled` | function | `include/webext_store.h:31` | `int wxs_is_disabled(const char *name);` |
| `wxs_load_dirs` | function | `include/webext_store.h:34` | `wxs_store *wxs_load_dirs(const hcf_dirs *dirs);` |
| `wxs_load_root` | function | `include/webext_store.h:26` | `wxs_store *wxs_load_root(const char *root);` |
| `wxs_manifest_json` | function | `include/webext_store.h:109` | `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len);` |
| `wxs_meta` | function | `include/webext_store.h:112` | `const char *wxs_meta(const wxs_store *s, size_t ext, size_t *len);` |
| `wxs_mime_of` | function | `include/webext_store.h:72` | `const char *wxs_mime_of(const char *path);` |
| `wxs_name` | function | `include/webext_store.h:38` | `const char *wxs_name(const wxs_store *s, size_t i);` |
| `wxs_net_rule_count` | function | `include/webext_store.h:89` | `size_t wxs_net_rule_count(const wxs_store *s);` |
| `wxs_options` | function | `include/webext_store.h:144` | `const char *wxs_options(const wxs_store *s, size_t ext);` |
| `wxs_page_bundle` | function | `include/webext_store.h:148` | `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, int popup, size_t *len);` |
| `wxs_page_read` | function | `include/webext_store.h:153` | `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const char **mime);` |
| `wxs_popup` | function | `include/webext_store.h:143` | `const char *wxs_popup(const wxs_store *s, size_t ext);` |
| `wxs_read` | function | `include/webext_store.h:114` | `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len);` |
| `wxs_redirect_body` | function | `include/webext_store.h:69` | `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len);` |
| `wxs_request_headers` | function | `include/webext_store.h:62` | `size_t wxs_request_headers(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap);` |
| `wxs_response_headers` | function | `include/webext_store.h:65` | `char *wxs_response_headers(const wxs_hdr_ask *a, const char *url, const char *method, const char *lines);` |
| `wxs_set_dynamic` | function | `include/webext_store.h:102` | `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len);` |
| `wxs_set_net` | function | `include/webext_store.h:79` | `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len, const char *rules, size_t rules_len);` |
| `wxs_store` | type_alias | `include/webext_store.h:20` | `typedef struct wxs_store wxs_store;` |
| `wxs_styles` | function | `include/webext_store.h:46` | `int wxs_styles(const wxs_store *s, const char *url, int is_frame);` |
| `xa_result` | struct | `include/webext_store.h:83` | `` |
| `xa_state` | struct | `include/webext_store.h:82` | `` |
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
| `fp_product` | function | `src/anti_fp.c:65` | `const char *fp_product(void)` |
| `fp_product_sub` | function | `src/anti_fp.c:73` | `const char *fp_product_sub(void)` |
| `fp_timezone` | function | `src/anti_fp.c:35` | `const char *fp_timezone(void)` |
| `fp_user_agent` | function | `src/anti_fp.c:23` | `const char *fp_user_agent(void)` |
| `fp_vendor` | function | `src/anti_fp.c:43` | `const char *fp_vendor(void)` |
| `splitmix64` | function | `src/anti_fp.c:121` | `static uint64_t splitmix64(uint64_t *state)` |
| `AM_N` | macro | `src/app_menu.c:32` | `#define AM_N` |
| `am_compute` | function | `src/app_menu.c:55` | `void am_compute(double right, double top, double max_h, am_layout *out)` |
| `am_count` | function | `src/app_menu.c:35` | `int am_count(void)` |
| `am_hit` | function | `src/app_menu.c:110` | `int am_hit(const am_layout *l, double x, double y, am_part *part)` |
| `am_item_at` | function | `src/app_menu.c:37` | `const am_item *am_item_at(int row)` |
| `am_row_of` | function | `src/app_menu.c:41` | `int am_row_of(am_action a)` |
| `am_step` | function | `src/app_menu.c:131` | `int am_step(int row, int dir)` |
| `finite_or_zero` | function | `src/app_menu.c:47` | `static double finite_or_zero(double v)` |
| `inside` | function | `src/app_menu.c:106` | `static int inside(am_rect r, double x, double y)` |
| `natural_h` | function | `src/app_menu.c:49` | `static double natural_h(am_action a)` |
| `AUS_PLAYERS` | macro | `src/audio_sink.c:15` | `#define AUS_PLAYERS` |
| `AUS_RETRY_MS` | macro | `src/audio_sink.c:16` | `#define AUS_RETRY_MS` |
| `_GNU_SOURCE` | macro | `src/audio_sink.c:4` | `#define _GNU_SOURCE` |
| `aus_init` | function | `src/audio_sink.c:18` | `void aus_init(aus_sink *s, int pipe_bytes)` |
| `aus_play` | function | `src/audio_sink.c:82` | `void aus_play(aus_sink *s, const uint8_t *pcm, size_t len, int rate, int ch, uint64_t now_ms)` |
| `aus_stop` | function | `src/audio_sink.c:25` | `void aus_stop(aus_sink *s)` |
| `exec_player` | function | `src/audio_sink.c:41` | `static void exec_player(int idx, int rate, int ch)` |
| `spawn` | function | `src/audio_sink.c:55` | `static void spawn(aus_sink *s, int rate, int ch, uint64_t now_ms)` |
| `bf_collapse` | function | `src/block_flow.c:30` | `double bf_collapse(double a, double b)` |
| `bf_collapse_n` | function | `src/block_flow.c:15` | `double bf_collapse_n(const double *m, size_t n)` |
| `bf_margins_adjoin` | function | `src/block_flow.c:35` | `int bf_margins_adjoin(double border_px, double padding_px)` |
| `finite_or_zero` | function | `src/block_flow.c:11` | `static double finite_or_zero(double v)` |
| `bcl_resolve` | function | `src/border_collapse.c:36` | `int bcl_resolve(bcl_cell *cells, size_t n, const bcl_side *rows, int nrows, int ncols, const bcl_...` |
| `bcl_winner` | function | `src/border_collapse.c:16` | `bcl_side bcl_winner(bcl_side a, bcl_side b)` |
| `share` | function | `src/border_collapse.c:25` | `static bcl_side share(bcl_side w, int first)` |
| `style_rank` | function | `src/border_collapse.c:8` | `static int style_rank(int style)` |
| `whole` | function | `src/border_collapse.c:32` | `static bcl_side whole(bcl_side w)` |
| `BB_BOX_MAX` | macro | `src/box_blur.c:31` | `#define BB_BOX_MAX` |
| `bb_blur_a8` | function | `src/box_blur.c:82` | `int bb_blur_a8(unsigned char *buf, int w, int h, int stride, double sigma)` |
| `bb_box_sizes` | function | `src/box_blur.c:8` | `int bb_box_sizes(double sigma, int sizes[3])` |
| `bb_ink_rect` | function | `src/box_blur.c:102` | `int bb_ink_rect(const unsigned char *argb, int w, int h, int stride, double sigma, int rect[4])` |
| `box_avg` | function | `src/box_blur.c:33` | `static unsigned char box_avg(long sum, int bw, uint64_t m)` |
| `box_cols` | function | `src/box_blur.c:56` | `static void box_cols(unsigned char *buf, int w, int h, int stride, int bw,                      u...` |
| `box_line` | function | `src/box_blur.c:39` | `static void box_line(unsigned char *p, int n, int step, int bw, unsigned char *tmp)` |
| `box_recip` | function | `src/box_blur.c:32` | `static uint64_t box_recip(int bw)` |
| `variance` | function | `src/box_blur.c:11` | `* width w has variance (w^2 - 1) / 12): the ideal common width, rounded down * to an odd wl and up to wu = wl + 2...` |
| `bh_pick` | function | `src/box_hit.c:58` | `dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py)` |
| `bh_pick_rect` | function | `src/box_hit.c:40` | `const bh_rect *bh_pick_rect(const bh_rect *r, size_t n, double px, double py,                    ...` |
| `bh_pick_tree` | function | `src/box_hit.c:52` | `dom_node_id bh_pick_tree(const bh_rect *r, size_t n, double px, double py,                       ...` |
| `contains` | function | `src/box_hit.c:8` | `static int contains(const bh_rect *b, double px, double py)` |
| `inside` | function | `src/box_hit.c:16` | `static int inside(int box, int anc, const int *parent, size_t nparent)` |
| `smallest` | function | `src/box_hit.c:25` | `static const bh_rect *smallest(const bh_rect *r, size_t n, double px, double py,                 ...` |
| `BLOCK` | macro | `src/box_style.c:67` | `#define BLOCK` |
| `BX_DISPLAY_MAX` | macro | `src/box_style.c:25` | `#define BX_DISPLAY_MAX` |
| `BX_TAG_MAX` | macro | `src/box_style.c:24` | `#define BX_TAG_MAX` |
| `DISP_N` | macro | `src/box_style.c:262` | `#define DISP_N` |
| `EDG` | macro | `src/box_style.c:72` | `#define EDG(t, r, b, l)` |
| `IBLOCK` | macro | `src/box_style.c:69` | `#define IBLOCK` |
| `INLINE` | macro | `src/box_style.c:68` | `#define INLINE` |
| `LITEM` | macro | `src/box_style.c:70` | `#define LITEM` |
| `NONE` | macro | `src/box_style.c:71` | `#define NONE` |
| `TAG_N` | macro | `src/box_style.c:161` | `#define TAG_N` |
| `T_CAP` | macro | `src/box_style.c:80` | `#define T_CAP` |
| `T_CELL` | macro | `src/box_style.c:79` | `#define T_CELL` |
| `T_COL` | macro | `src/box_style.c:81` | `#define T_COL` |
| `T_GRP` | macro | `src/box_style.c:77` | `#define T_GRP` |

Next: [SYMBOLS_p13.md](SYMBOLS_p13.md)
