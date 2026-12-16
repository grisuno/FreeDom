# Symbols (page 9 of 26)
Previous: [SYMBOLS_p8.md](SYMBOLS_p8.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `view` | function | `include/tab.h:419` | `* <noscript> handling in the built view (off => fallback shown, on => suppressed) * and is where allowlisted...` |
| `width` | type_alias | `include/tab.h:185` | `typedef struct tab_image { uint32_t width;` |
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
| `URL_ERR_NOT_HTTPS` | function | `include/url.h:109` | `* URL_ERR_NOT_HTTPS (out untouched);` |
| `URL_MAX_LEN` | macro | `include/url.h:30` | `#define URL_MAX_LEN` |
| `URL_SEARCH_ENDPOINT` | macro | `include/url.h:76` | `#define URL_SEARCH_ENDPOINT` |
| `password` | function | `include/url.h:159` | `* username and password (owned, must be freed) into *username_out and * *password_out, and returns URL_OK. When...` |
| `path` | function | `include/url.h:115` | `* absolute path ("file:///..."). NULL => 0. */ int url_is_file(const char *s);` |
| `url` | function | `include/url.h:126` | `* Every field ALIASES the input url (not owned, valid while url is alive);` |
| `url_authority_len` | function | `include/url.h:51` | `size_t url_authority_len(const char *url);` |
| `url_file_path` | function | `include/url.h:121` | `const char *url_file_path(const char *s);` |
| `url_has_scheme` | function | `include/url.h:46` | `int url_has_scheme(const char *s);` |
| `url_is_https` | function | `include/url.h:42` | `int url_is_https(const char *s);` |
| `url_omni_kind` | enum | `include/url.h:78` | `` |
| `url_parts` | struct | `include/url.h:129` | `` |
| `url_split` | function | `include/url.h:153` | `* it for a network or storage decision: those take url_split (https-only). */ url_status url_split_location(const...` |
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
| `WC_TICKS_UNLIMITED` | macro | `include/webcaps.h:89` | `#define WC_TICKS_UNLIMITED` |
| `WC_TICKS_UNTRUSTED` | macro | `include/webcaps.h:88` | `#define WC_TICKS_UNTRUSTED` |
| `js` | type_alias | `include/webcaps.h:38` | `typedef struct wc_caps { /* leak-free (global): granted by user toggle or allow.conf presentation-trust. */ bool js;` |
| `js_mode` | type_alias | `include/webcaps.h:57` | `typedef struct wc_input { jsp_mode js_mode;` |
| `wc_caps` | struct | `include/webcaps.h:38` | `` |
| `wc_input` | struct | `include/webcaps.h:57` | `` |
| `wc_tick_quota` | function | `include/webcaps.h:90` | `int wc_tick_quota(const wc_caps *c);` |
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
| `FREEDOM_WEBFONT_H` | macro | `include/webfont.h:2` | `#define FREEDOM_WEBFONT_H` |
| `WF_DATA_URL_MAX` | macro | `include/webfont.h:29` | `#define WF_DATA_URL_MAX` |
| `WF_FAMILY_MAX` | macro | `include/webfont.h:20` | `#define WF_FAMILY_MAX` |
| `WF_FORMAT_MAX` | macro | `include/webfont.h:22` | `#define WF_FORMAT_MAX` |
| `WF_MAX_FACE_BYTES` | macro | `include/webfont.h:24` | `#define WF_MAX_FACE_BYTES` |
| `WF_MAX_REFS` | macro | `include/webfont.h:23` | `#define WF_MAX_REFS` |
| `WF_MAX_TOTAL_BYTES` | macro | `include/webfont.h:25` | `#define WF_MAX_TOTAL_BYTES` |
| `WF_URL_MAX` | macro | `include/webfont.h:21` | `#define WF_URL_MAX` |
| `boundaries` | function | `include/webfont.h:57` | `* boundaries (scan_inline accumulation, loader collection). */ void wf_ref_move(wf_ref *dst, wf_ref *src);` |
| `family` | type_alias | `include/webfont.h:30` | `typedef struct wf_ref { char family[WF_FAMILY_MAX];` |
| `here` | function | `include/webfont.h:38` | `* set with the decoded bytes owned here (freed by wf_list_free);` |
| `wf_list` | struct | `include/webfont.h:46` | `` |
| `wf_list_free` | function | `include/webfont.h:53` | `void wf_list_free(wf_list *l);` |
| `wf_name_hash` | function | `include/webfont.h:69` | `static inline unsigned wf_name_hash(const char *s, size_t n)` |
| `wf_ref` | struct | `include/webfont.h:31` | `` |
| `wf_scan` | function | `include/webfont.h:52` | `int wf_scan(const char *css, size_t len, wf_list *out);` |
| `wf_supported_format` | function | `include/webfont.h:60` | `int wf_supported_format(const char *fmt);` |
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
| `BB_BOX_MAX` | macro | `src/box_blur.c:31` | `#define BB_BOX_MAX` |
| `bb_blur_a8` | function | `src/box_blur.c:82` | `int bb_blur_a8(unsigned char *buf, int w, int h, int stride, double sigma)` |
| `bb_box_sizes` | function | `src/box_blur.c:8` | `int bb_box_sizes(double sigma, int sizes[3])` |
| `bb_ink_rect` | function | `src/box_blur.c:102` | `int bb_ink_rect(const unsigned char *argb, int w, int h, int stride, double sigma, int rect[4])` |
| `box_avg` | function | `src/box_blur.c:33` | `static unsigned char box_avg(long sum, int bw, uint64_t m)` |
| `box_cols` | function | `src/box_blur.c:56` | `static void box_cols(unsigned char *buf, int w, int h, int stride, int bw,                      u...` |
| `box_line` | function | `src/box_blur.c:39` | `static void box_line(unsigned char *p, int n, int step, int bw, unsigned char *tmp)` |
| `box_recip` | function | `src/box_blur.c:32` | `static uint64_t box_recip(int bw)` |
| `variance` | function | `src/box_blur.c:11` | `* width w has variance (w^2 - 1) / 12): the ideal common width, rounded down * to an odd wl and up to wu = wl + 2...` |
| `bh_pick` | function | `src/box_hit.c:52` | `dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py)` |
| `bh_pick_tree` | function | `src/box_hit.c:40` | `dom_node_id bh_pick_tree(const bh_rect *r, size_t n, double px, double py,                       ...` |
| `contains` | function | `src/box_hit.c:8` | `static int contains(const bh_rect *b, double px, double py)` |
| `inside` | function | `src/box_hit.c:16` | `static int inside(int box, int anc, const int *parent, size_t nparent)` |
| `smallest` | function | `src/box_hit.c:25` | `static const bh_rect *smallest(const bh_rect *r, size_t n, double px, double py,                 ...` |
| `BLOCK` | macro | `src/box_style.c:67` | `#define BLOCK` |
| `BX_DISPLAY_MAX` | macro | `src/box_style.c:25` | `#define BX_DISPLAY_MAX` |
| `BX_TAG_MAX` | macro | `src/box_style.c:24` | `#define BX_TAG_MAX` |
| `DISP_N` | macro | `src/box_style.c:259` | `#define DISP_N` |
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
| `T_NO` | macro | `src/box_style.c:75` | `#define T_NO` |
| `T_ROW` | macro | `src/box_style.c:78` | `#define T_ROW` |
| `T_TBL` | macro | `src/box_style.c:76` | `#define T_TBL` |
| `ZERO` | macro | `src/box_style.c:73` | `#define ZERO` |
| `bg_size_component` | function | `src/box_style.c:425` | `static double bg_size_component(int px_val, int pct_pm, double area)` |
| `bx_background_layer` | function | `src/box_style.c:432` | `int bx_background_layer(const bx_bg_layer *in, double *out_w, double *out_h,                     ...` |
| `bx_block_ua_box` | function | `src/box_style.c:225` | `bx_box bx_block_ua_box(int heading_level, int in_list, bx_ua_tag ua)` |
| `bx_border_box_h` | function | `src/box_style.c:341` | `double bx_border_box_h(double declared_h, int border_box,                        double pad_t, do...` |
| `bx_border_span` | function | `src/box_style.c:413` | `double bx_border_span(double width_cap, int border_box,                       double pad_l, doubl...` |
| `bx_content_cap` | function | `src/box_style.c:395` | `double bx_content_cap(double width_cap, int border_box,                       double pad_l, doubl...` |
| `bx_content_clipped` | function | `src/box_style.c:367` | `int bx_content_clipped(int overflow_x, int overflow_y)` |
| `bx_default_for_tag` | function | `src/box_style.c:163` | `bx_box bx_default_for_tag(const char *tag)` |
| `bx_default_for_ua` | function | `src/box_style.c:219` | `bx_box bx_default_for_ua(bx_ua_tag id)` |
| `bx_definite_content_h` | function | `src/box_style.c:358` | `double bx_definite_content_h(double h, double min_h, double max_h,                              i...` |
| `bx_display_name` | function | `src/box_style.c:471` | `const char *bx_display_name(bx_display d)` |
| `bx_flex_max_clamp` | function | `src/box_style.c:484` | `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box,                      ...` |
| `bx_flex_min_clamp` | function | `src/box_style.c:406` | `double bx_flex_min_clamp(double outer_basis, double min_w, int border_box,                       ...` |
| `bx_inset_used` | function | `src/box_style.c:273` | `static double bx_inset_used(double v)` |
| `bx_line_height_px` | function | `src/box_style.c:501` | `double bx_line_height_px(int line_scale, double font_px)` |
| `bx_lp_px` | function | `src/box_style.c:384` | `double bx_lp_px(int px_val, int pct_pm, double basis)` |
| `bx_parse_display` | function | `src/box_style.c:261` | `bx_status bx_parse_display(const char *token, bx_display *out)` |
| `bx_pct_block_size` | function | `src/box_style.c:352` | `double bx_pct_block_size(int px_val, int pct_pm, double cb_h)` |
| `bx_place` | function | `src/box_style.c:277` | `bx_hplace bx_place(double inset_l, double inset_r, double width_cap, int center,                 ...` |
| `bx_place_ex` | function | `src/box_style.c:491` | `bx_hplace bx_place_ex(double inset_l, double inset_r, double width_cap, int center,              ...` |
| `bx_rel_shift` | function | `src/box_style.c:378` | `double bx_rel_shift(int start_px, int start_pct, int end_px, int end_pct, double basis)` |
| `bx_replaced_box` | function | `src/box_style.c:327` | `int bx_replaced_box(int w_px, int w_pct, int aspect_num, int aspect_den,                     doub...` |
| `bx_table_role_of` | function | `src/box_style.c:171` | `bx_table_role bx_table_role_of(const char *tag, css_display display)` |
| `bx_ua_of_tag` | function | `src/box_style.c:210` | `bx_ua_tag bx_ua_of_tag(const char *tag)` |
| `bx_width_cap` | function | `src/box_style.c:294` | `double bx_width_cap(int w_px, int w_pct, double avail_w)` |
| `bx_width_cap2` | function | `src/box_style.c:319` | `double bx_width_cap2(int w_px, int w_pct, int mw_px, int mw_pct, double avail_w)` |
| `copy_lower_trim` | function | `src/box_style.c:37` | `static int copy_lower_trim(const char *in, char *out, size_t out_size)` |
| `disp_row` | struct | `src/box_style.c:241` | `` |
| `is_ws` | function | `src/box_style.c:31` | `static int is_ws(char c)` |
| `name_cmp` | function | `src/box_style.c:50` | `static int name_cmp(const void *key, const void *elem)` |
| `rel_auto` | function | `src/box_style.c:373` | `static int rel_auto(int px, int pct, double basis)` |
| `tag_row` | struct | `src/box_style.c:61` | `` |
| `take` | function | `src/box_style.c:301` | `* caller has to take (Sizing 3 section 5.1), so to a resolver that only sums a * px and a percentage half they read...` |
| `BT_LEN_AUTO` | macro | `src/box_tree.c:34` | `#define BT_LEN_AUTO` |
| `BT_SC_DEPTH` | macro | `src/box_tree.c:627` | `#define BT_SC_DEPTH` |
| `BT_WRAP_EPS` | macro | `src/box_tree.c:61` | `#define BT_WRAP_EPS` |
| `block` | function | `src/box_tree.c:587` | `* true block (same flow neighbourhood), strictly better than zeros. NULL      * placed keeps lega...` |
| `box_captures_fixed` | function | `src/box_tree.c:907` | `static int box_captures_fixed(const pv_box_def *b)` |
| `box_has_transform` | function | `src/box_tree.c:635` | `static int box_has_transform(const pv_box_def *b)` |
| `bt_box_hidden` | function | `src/box_tree.c:932` | `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid)` |
| `bt_containing_block` | function | `src/box_tree.c:576` | `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i,                         ...` |
| `bt_defer_roots` | function | `src/box_tree.c:964` | `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox,                       const bt_positi...` |
| `bt_fixed_pinned` | function | `src/box_tree.c:915` | `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid)` |
| `bt_in_subtree` | function | `src/box_tree.c:945` | `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid)` |
| `bt_layout` | function | `src/box_tree.c:471` | `bt_status bt_layout(bt_node *root, double avail_w)` |
| `bt_oof_anchor` | function | `src/box_tree.c:897` | `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid)` |
| `bt_oof_avail` | function | `src/box_tree.c:956` | `double bt_oof_avail(int a, int a_pct, int b, int b_pct, double cb, int *both)` |
| `bt_oof_root` | function | `src/box_tree.c:901` | `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid)` |
| `bt_position_of` | function | `src/box_tree.c:731` | `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i,                    const doubl...` |
| `bt_resolve_positioning` | function | `src/box_tree.c:606` | `bt_status bt_resolve_positioning(const pv_box_def *boxes, size_t nbox,                           ...` |
| `bt_resolve_positioning_ex` | function | `src/box_tree.c:798` | `bt_status bt_resolve_positioning_ex(const pv_box_def *boxes, size_t nbox,                        ...` |
| `find_positioned_ancestor` | function | `src/box_tree.c:543` | `static int find_positioned_ancestor(const pv_box_def *boxes, size_t nbox,                        ...` |
| `height` | function | `src/box_tree.c:77` | `* exactly that height (Flexbox 9.4 step 15).  *  * wrap_reverse (node->wrap_reverse): when node->...` |
| `hypothetical_main` | function | `src/box_tree.c:98` | `static double hypothetical_main(const bt_node *n)` |
| `inset_unset` | function | `src/box_tree.c:572` | `static int inset_unset(int v, int pct_pm)` |
| `layout_block` | function | `src/box_tree.c:40` | `static bt_status layout_block(bt_node *node, bt_node *const *kids, size_t nk,                    ...` |
| `layout_flex` | function | `src/box_tree.c:102` | `static bt_status layout_flex(bt_node *node, bt_node *const *kids, size_t nk,                     ...` |
| `layout_grid` | function | `src/box_tree.c:286` | `static bt_status layout_grid(bt_node *node, bt_node *const *kids, size_t nk,                     ...` |
| `layout_node` | function | `src/box_tree.c:426` | `static bt_status layout_node(bt_node *node, double avail_w, unsigned depth)` |
| `len` | type_alias | `src/box_tree.c:628` | `typedef struct sc_chain { uint16_t len;` |
| `nest_in_contexts` | function | `src/box_tree.c:661` | `static void nest_in_contexts(const pv_box_def *boxes, size_t nbox, const bt_positioned *tmp,     ...` |
| `oof_walk` | function | `src/box_tree.c:880` | `static int oof_walk(const pv_box_def *boxes, size_t nbox, int bid, int nearest)` |
| `resolve_inset` | function | `src/box_tree.c:563` | `static double resolve_inset(int v, int pct_pm, double basis)` |
| `sc_chain` | struct | `src/box_tree.c:629` | `` |
| `sc_chain_compare` | function | `src/box_tree.c:652` | `static int sc_chain_compare(const sc_chain *a, const sc_chain *b, const cx_item *by_ref)` |
| `sc_forms` | function | `src/box_tree.c:642` | `static int sc_forms(const pv_box_def *b)` |
| `sized` | function | `src/box_tree.c:356` | `* the tracks are sized (CSS Grid 1 11.5, items spanning several tracks come * last);` |
| `tree_order` | function | `src/box_tree.c:513` | `static void tree_order(const pv_box_def *boxes, size_t nbox, size_t *order)` |
| `_POSIX_C_SOURCE` | macro | `src/browser.c:7` | `#define _POSIX_C_SOURCE` |
| `begin_pending` | function | `src/browser.c:73` | `static void begin_pending(browser_state *bs, int kind)` |
| `browser_abort_pending` | function | `src/browser.c:621` | `int browser_abort_pending(browser_state *bs)` |
| `browser_add_exception` | function | `src/browser.c:571` | `browser_status browser_add_exception(browser_state *bs, const char *host)` |
| `browser_back` | function | `src/browser.c:365` | `browser_status browser_back(browser_state *bs)` |
| `browser_can_back` | function | `src/browser.c:391` | `int browser_can_back(const browser_state *bs)` |
| `browser_can_forward` | function | `src/browser.c:395` | `int browser_can_forward(const browser_state *bs)` |
| `browser_closed_pop` | function | `src/browser.c:604` | `int browser_closed_pop(browser_closed *c, char *out, size_t cap)` |
| `browser_closed_push` | function | `src/browser.c:589` | `browser_status browser_closed_push(browser_closed *c, const char *url)` |
| `browser_commit_pending` | function | `src/browser.c:616` | `void browser_commit_pending(browser_state *bs)` |
| `browser_commit_url_bar` | function | `src/browser.c:233` | `browser_status browser_commit_url_bar(browser_state *bs)` |
| `browser_current_url` | function | `src/browser.c:399` | `const char *browser_current_url(const browser_state *bs)` |
| `browser_doc_index` | function | `src/browser.c:357` | `int browser_doc_index(const browser_state *bs)` |
| `browser_entry_doc` | function | `src/browser.c:352` | `int browser_entry_doc(const browser_state *bs, size_t pos)` |
| `browser_entry_scroll` | function | `src/browser.c:347` | `double browser_entry_scroll(const browser_state *bs)` |
| `browser_forward` | function | `src/browser.c:378` | `browser_status browser_forward(browser_state *bs)` |
| `browser_free` | function | `src/browser.c:209` | `void browser_free(browser_state *bs)` |
| `browser_has_pending` | function | `src/browser.c:651` | `int browser_has_pending(const browser_state *bs)` |
| `browser_init` | function | `src/browser.c:198` | `browser_status browser_init(browser_state *bs)` |
| `browser_is_exception` | function | `src/browser.c:563` | `int browser_is_exception(const browser_state *bs, const char *host)` |

Next: [SYMBOLS_p10.md](SYMBOLS_p10.md)
