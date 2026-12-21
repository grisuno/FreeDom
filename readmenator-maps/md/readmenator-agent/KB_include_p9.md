# Subsystem: include (page 9 of 9)
Previous: [KB_include_p8.md](KB_include_p8.md)

## include/ui.h
- Doc: ui_line: A laid-out line is a contiguous slice [offset, offset+len) of the source * text (no...
- Layer: presentation
- Language: h
- Symbols:
  - `ui_line` (struct, line 30)
  - `ui_layout` (struct, line 35)
  - `rd_doc` (struct, line 74)
  - `jg_table` (struct, line 100)
  - `tab` (struct, line 110)
  - `fh_host` (struct, line 130)
  - `ui_status` (enum, line 20)
  - `offset` (type_alias, line 30) `typedef struct ui_line { size_t offset;`
  - `space` (function, line 44) `* Breaks at the last fitting space (the break space is consumed), hard-breaks * words longer than max_cols, and...`
  - `ui_layout_free` (function, line 52) `void ui_layout_free(ui_layout *lay);`
  - `ui_clamp_scroll` (function, line 55) `size_t ui_clamp_scroll(size_t desired, size_t total_lines, size_t viewport_lines);`
  - `shortcut` (function, line 71) `* from a keyboard shortcut (Ctrl+Shift+E only relaxes a weak-but-valid certificate). */ void...`
  - `available` (function, line 91) `* cheapest artifact to inspect a render where no display is available (CI, an AI * agent): export, then read the PNG...`
  - `out` (function, line 103) `* ui_render_png does and fills *out (jg_init'ed by the caller) with one rect per * element in document coordinates...`
  - `placeholders` (function, line 113) `* above always draw image placeholders (no worker to decode hostile bytes);`
  - `disk` (function, line 118) `* images are read from disk (confined to the document directory by render_doc). * top_url is the page origin (https...`
  - `images` (function, line 120) `* fetcher loads no images (placeholders, as before). Any image that fails falls back * to its placeholder...`
  - `ui_render_viewport_w` (function, line 156) `int ui_render_viewport_w(void);`
  - `ui_persisted_prefs` (function, line 161) `int ui_persisted_prefs(prefs_state *out);`
  - `FREEDOM_UI_H` (macro, line 2) `#define FREEDOM_UI_H`
- Depends on: `include/prefs.h`
- Imported by: `gui/bui_window.h`, `gui/freedom_view.c`, `gui/ui_render.c`, `src/freedom.c`, `src/ui_layout.c`, `tests/test_ui.c`

## include/url.h
- Doc: url_parts: Components of a validated absolute https URL, sliced for a JS location object.
- Layer: utility
- Language: h
- Symbols:
  - `url_parts` (struct, line 148)
  - `url_status` (enum, line 32)
  - `url_omni_kind` (enum, line 78)
  - `url_search_engine` (enum, line 101)
  - `url_is_https` (function, line 42) `int url_is_https(const char *s);`
  - `url_has_scheme` (function, line 46) `int url_has_scheme(const char *s);`
  - `url_authority_len` (function, line 51) `size_t url_authority_len(const char *url);`
  - `url_search_endpoint` (function, line 114) `const char *url_search_endpoint(url_search_engine e);`
  - `url_search_engine_name` (function, line 115) `const char *url_search_engine_name(url_search_engine e);`
  - `url_search_engine_host` (function, line 116) `const char *url_search_engine_host(url_search_engine e);`
  - `URL_ERR_NOT_HTTPS` (function, line 128) `* URL_ERR_NOT_HTTPS (out untouched);`
  - `path` (function, line 134) `* absolute path ("file:///..."). NULL => 0. */ int url_is_file(const char *s);`
  - `url_file_path` (function, line 140) `const char *url_file_path(const char *s);`
  - `url` (function, line 145) `* Every field ALIASES the input url (not owned, valid while url is alive);`
  - `url_split` (function, line 172) `* it for a network or storage decision: those take url_split (https-only). */ url_status url_split_location(const...`
  - `password` (function, line 178) `* username and password (owned, must be freed) into *username_out and * *password_out, and returns URL_OK. When...`
  - `url_is_extension` (function, line 202) `int url_is_extension(const char *s);`
  - `FREEDOM_URL_H` (macro, line 2) `#define FREEDOM_URL_H`
  - `URL_MAX_LEN` (macro, line 30) `#define URL_MAX_LEN`
  - `URL_SEARCH_ENDPOINT` (macro, line 76) `#define URL_SEARCH_ENDPOINT`
- Imported by: `fuzz/fuzz_anchor.c`, `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_url.c`, `gui/bui_window.h`, `include/form.h`, `include/js_dom.h`, `include/js_location.h`, `src/browser.c`, `src/freedom.c`, `src/js_location.c`, `src/link_nav.c`, `src/page_load.c`, `src/prefetch.c`, `src/prefs.c`, `src/render_doc.c`, `src/secure_fetch.c`, `src/tab_internal.h`, `src/url.c`, `src/url_whatwg.c`, `src/webext_store.c`, `src/webfont_load.c`, `tests/test_js_dom.c`, `tests/test_js_event_target.c`, `tests/test_js_reflect.c`, `tests/test_tab.c`, `tests/test_url.c`

## include/url_whatwg.h
- Doc: uw_url: #include <stddef.h> #define UW_MAX_LEN ((size_t)32 * 1024 * 1024) typedef enum uw_status...
- Layer: utility
- Language: h
- Symbols:
  - `uw_span` (struct, line 23)
  - `uw_url` (struct, line 26)
  - `uw_status` (enum, line 16)
  - `uw_part` (enum, line 18)
  - `part` (type_alias, line 26) `typedef struct uw_url { uw_span part[UW_N];`
  - `setter` (function, line 32) `* UW_ORIGIN has no setter (UW_ERR_INVALID). */ uw_status uw_set(uw_url *u, uw_part part, const char *value, size_t...`
  - `uw_free` (function, line 36) `void uw_free(uw_url *u);`
  - `FREEDOM_URL_WHATWG_H` (macro, line 6) `#define FREEDOM_URL_WHATWG_H`
  - `UW_MAX_LEN` (macro, line 14) `#define UW_MAX_LEN`
- Imported by: `fuzz/fuzz_url_whatwg.c`, `src/js_url.c`, `src/url_whatwg.c`, `tests/test_url_whatwg.c`

## include/utf8_step.h
- Doc: u8_prev: utf8_step (u8_) -- one caret step over UTF-8 text: every editable line of the browser...
- Layer: utility
- Language: h
- Symbols:
  - `u8_prev` (function, line 21) `static inline size_t u8_prev(const char *s, size_t pos)`
  - `u8_next` (function, line 29) `static inline size_t u8_next(const char *s, size_t len, size_t pos)`
  - `FREEDOM_UTF8_STEP_H` (macro, line 2) `#define FREEDOM_UTF8_STEP_H`
  - `U8_MAX` (macro, line 16) `#define U8_MAX`
- Imported by: `gui/bui_settings.c`, `src/browser.c`, `src/settings_page.c`, `src/textfield.c`

## include/util.h
- Doc: — shared pure helpers (no I/O except where noted).
- Layer: utility
- Language: h
- Symbols:
  - `write_full` (function, line 15) `static inline int write_full(int fd, const void *buf, size_t n)`
  - `read_full` (function, line 26) `static inline int read_full(int fd, void *buf, size_t n)`
  - `mem_contains_ci` (function, line 43) `static inline int mem_contains_ci(const void *hay, size_t hlen, const char *needle)`
  - `utf8_seq_len` (function, line 57) `static inline size_t utf8_seq_len(unsigned char c)`
  - `fnv1a` (function, line 67) `static inline uint64_t fnv1a(const char *s, size_t n)`
  - `UTIL_H` (macro, line 5) `#define UTIL_H`
- Imported by: `src/browser.c`, `src/disk_store.c`, `src/dom.c`, `src/hostblock.c`, `src/html_parse.c`, `src/media_decoder.c`, `src/mse_player.c`, `src/page_view_internal.h`, `src/render_doc.c`, `src/renderer.c`, `src/tab_internal.h`

## include/video_controls.h
- Doc: vcl_layout: Lays out the bar inside the video rect (x,y,w,h).
- Layer: utility
- Language: h
- Symbols:
  - `vcl_rect` (struct, line 27)
  - `vcl_geom` (struct, line 29)
  - `vcl_hit_kind` (enum, line 38)
  - `h` (type_alias, line 26) `typedef struct vcl_rect { double x, y, w, h;`
  - `bar` (type_alias, line 28) `typedef struct vcl_geom { vcl_rect bar;`
  - `vcl_layout` (function, line 47) `int vcl_layout(double x, double y, double w, double h, vcl_geom *g);`
  - `frac` (function, line 50) `* *frac (may be NULL) receives the track position for VCL_HIT_SEEK, else 0. */ vcl_hit_kind vcl_hit(const vcl_geom...`
  - `vcl_seg_duration` (function, line 55) `double vcl_seg_duration(double d);`
  - `vcl_total` (function, line 58) `double vcl_total(const hls_playlist *pl);`
  - `start` (function, line 61) `* in *start (may be NULL). NULL/empty playlist => 0 and *start = 0. */ size_t vcl_segment_at(const hls_playlist *pl...`
  - `vcl_segment_start` (function, line 65) `double vcl_segment_start(const hls_playlist *pl, size_t idx);`
  - `vcl_position` (function, line 68) `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total);`
  - `vcl_clamp_frac` (function, line 71) `double vcl_clamp_frac(double f);`
  - `vcl_format_time` (function, line 75) `size_t vcl_format_time(double seconds, char *buf, size_t cap);`
  - `FREEDOM_VIDEO_CONTROLS_H` (macro, line 2) `#define FREEDOM_VIDEO_CONTROLS_H`
  - `VCL_BAR_H` (macro, line 18) `#define VCL_BAR_H`
  - `VCL_MIN_W` (macro, line 19) `#define VCL_MIN_W`
  - `VCL_MIN_H` (macro, line 20) `#define VCL_MIN_H`
  - `VCL_PAD` (macro, line 21) `#define VCL_PAD`
  - `VCL_TEXT_W` (macro, line 22) `#define VCL_TEXT_W`
  - `VCL_TRACK_H` (macro, line 23) `#define VCL_TRACK_H`
  - `VCL_MAX_SEGMENT_S` (macro, line 24) `#define VCL_MAX_SEGMENT_S`
  - `VCL_SEEK_STEP_S` (macro, line 25) `#define VCL_SEEK_STEP_S`
- Depends on: `include/hls.h`
- Imported by: `fuzz/fuzz_video_controls.c`, `gui/browser_ui_internal.h`, `gui/bui_window.h`, `src/video_controls.c`, `tests/test_video_controls.c`

## include/video_pick.h
- Doc: Which video a click plays (spec/video_pick.md).
- Layer: utility
- Language: h
- Symbols:
  - `vpk_playable` (function, line 15) `int vpk_playable(const char *src);`
  - `vpk_first_video` (function, line 18) `const char *vpk_first_video(const pv_view *v);`
  - `page` (function, line 21) `* click belongs to the page (spec/mse.md). */ int vpk_own_player(const pv_view *v);`
  - `vpk_for_frame` (function, line 27) `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video);`
  - `FREEDOM_VIDEO_PICK_H` (macro, line 2) `#define FREEDOM_VIDEO_PICK_H`
- Depends on: `include/page_view.h`
- Imported by: `gui/bui_window.h`, `src/video_pick.c`, `tests/test_video_pick.c`

## include/video_scan.h
- Doc: First `.m3u8` (else `.mp4`) URL written in a document's bytes, scripts included: a player page
- Layer: utility
- Language: h
- Symbols:
  - `vsc_document` (function, line 15) `int vsc_document(const char *body, size_t blen, char *out, size_t outsz);`
  - `FREEDOM_VIDEO_SCAN_H` (macro, line 2) `#define FREEDOM_VIDEO_SCAN_H`
  - `VSC_URL_MAX` (macro, line 10) `#define VSC_URL_MAX`
- Imported by: `src/frame_host.c`, `src/js_embed.c`, `src/video_scan.c`, `tests/test_video_pick.c`

## include/wamr_glue.h
- Doc: wg_engine_new: WAMR's engine over a BUDGETED allocator: at most budget bytes live (anti-DoS: a...
- Layer: utility
- Language: h
- Symbols:
  - `wasm_instance_t` (struct, line 17)
  - `wasm_engine_t` (struct, line 18)
  - `wg_engine_new` (function, line 24) `struct wasm_engine_t *wg_engine_new(size_t budget);`
  - `wg_heap_used` (function, line 27) `size_t wg_heap_used(void);`
  - `wg_set_budget` (function, line 30) `int wg_set_budget(struct wasm_instance_t *inst, int instructions);`
  - `wg_memory` (function, line 34) `int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size);`
  - `wg_memory_grow` (function, line 38) `int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta);`
  - `wg_prime_stack` (function, line 42) `void wg_prime_stack(void);`
  - `wg_quiet` (function, line 45) `void wg_quiet(void);`
  - `FREEDOM_WAMR_GLUE_H` (macro, line 2) `#define FREEDOM_WAMR_GLUE_H`
- Imported by: `fuzz/fuzz_wasm.c`, `src/js_wasm.c`, `src/tab_internal.h`, `src/wamr_glue.c`

## include/web_storage.h
- Doc: wst_new: web_storage — in-MEMORY localStorage for trusted hosts (owner decision: nothing...
- Layer: data_access
- Language: h
- Symbols:
  - `wst_db` (type_alias, line 21) `typedef struct wst_db wst_db;`
  - `wst_new` (function, line 25) `wst_db *wst_new(void);`
  - `wst_free` (function, line 28) `void wst_free(wst_db *db);`
  - `wst_encode` (function, line 33) `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len);`
  - `wst_decode_check` (function, line 37) `int wst_decode_check(const char *blob, size_t len);`
  - `wst_replace` (function, line 42) `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len);`
  - `full` (function, line 45) `* validating it in full (wst_decode_check). Returns 0, or -1 when invalid (fn is then * never called). The one...`
  - `wst_origin_bytes` (function, line 59) `size_t wst_origin_bytes(const wst_db *db, const char *origin);`
  - `FREEDOM_WEB_STORAGE_H` (macro, line 2) `#define FREEDOM_WEB_STORAGE_H`
  - `WST_MAX_ORIGINS` (macro, line 17) `#define WST_MAX_ORIGINS`
  - `WST_MAX_KEYS` (macro, line 18) `#define WST_MAX_KEYS`
  - `WST_QUOTA` (macro, line 19) `#define WST_QUOTA`
  - `WST_ORIGIN_MAX` (macro, line 20) `#define WST_ORIGIN_MAX`
- Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_web_storage.c`, `gui/bui_window.h`, `src/js_dom.c`, `src/js_trusted.c`, `src/tab_internal.h`, `src/web_storage.c`, `tests/test_js_dom.c`, `tests/test_tab.c`, `tests/test_web_storage.c`

## include/webcaps.h
- Doc: wc_caps: Full capability table for one page.
- Layer: utility
- Language: h
- Symbols:
  - `wc_caps` (struct, line 38)
  - `wc_input` (struct, line 58)
  - `js` (type_alias, line 38) `typedef struct wc_caps { /* leak-free (global): granted by user toggle or allow.conf presentation-trust. */ bool js;`
  - `js_mode` (type_alias, line 58) `typedef struct wc_input { jsp_mode js_mode;`
  - `wc_tick_quota` (function, line 93) `int wc_tick_quota(const wc_caps *c);`
  - `FREEDOM_WEBCAPS_H` (macro, line 2) `#define FREEDOM_WEBCAPS_H`
  - `WC_TICKS_UNTRUSTED` (macro, line 91) `#define WC_TICKS_UNTRUSTED`
  - `WC_TICKS_UNLIMITED` (macro, line 92) `#define WC_TICKS_UNLIMITED`
- Depends on: `include/js_policy.h`, `include/render_policy.h`
- Imported by: `gui/bui_window.h`, `src/freedom.c`, `src/webcaps.c`, `tests/test_webcaps.c`

## include/webcrypto.h
- Doc: webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes.
- Layer: utility
- Language: h
- Symbols:
  - `wcr_scalar_len` (function, line 19) `size_t wcr_scalar_len(wcr_curve c);`
  - `wcr_point_len` (function, line 20) `size_t wcr_point_len(wcr_curve c);`
  - `wcr_hash_len` (function, line 21) `size_t wcr_hash_len(wcr_hash h);`
  - `wcr_random` (function, line 23) `int wcr_random(uint8_t *out, size_t n);`
  - `wcr_ec_generate` (function, line 25) `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q);`
  - `wcr_ec_check` (function, line 27) `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen);`
  - `wcr_ec_pair_check` (function, line 29) `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q);`
  - `wcr_ecdh` (function, line 31) `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z);`
  - `wcr_ecdsa_sign` (function, line 33) `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q, const uint8_t *msg, size_t n...`
  - `wcr_ecdsa_verify` (function, line 36) `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n, const uint8_t *sig...`
  - `wcr_hmac` (function, line 39) `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *out);`
  - `wcr_aes_gcm` (function, line 42) `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen, const uint8_t *aad...`
  - `wcr_aes_cbc` (function, line 46) `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, size_t n, uint8_t...`
  - `wcr_aes_ctr` (function, line 49) `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits, const uint8_t *in...`
  - `wcr_hkdf` (function, line 51) `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn, const uint8_t *info, size_t...`
  - `wcr_pbkdf2` (function, line 53) `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn, unsigned iterations...`
  - `wcr_spki_encode` (function, line 56) `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len);`
  - `wcr_spki_decode` (function, line 57) `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q);`
  - `wcr_pkcs8_encode` (function, line 58) `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, size_t *len);`
  - `wcr_pkcs8_decode` (function, line 59) `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q);`
  - `wcr_prime` (function, line 61) `void wcr_prime(void);`
  - `FREEDOM_WEBCRYPTO_H` (macro, line 4) `#define FREEDOM_WEBCRYPTO_H`
  - `WCR_MAX_SCALAR` (macro, line 14) `#define WCR_MAX_SCALAR`
  - `WCR_MAX_POINT` (macro, line 15) `#define WCR_MAX_POINT`
  - `WCR_MAX_DER` (macro, line 16) `#define WCR_MAX_DER`
  - `WCR_MAX_DIGEST` (macro, line 17) `#define WCR_MAX_DIGEST`
- Imported by: `fuzz/fuzz_webcrypto.c`, `src/js_crypto.c`, `src/tab_child_ev.c`, `src/webcrypto.c`, `tests/test_webcrypto.c`

## include/webext.h
- Doc: wx_cscript: } wx_status; /* WX_RUN_BG: a background script (spec/ext_background.md), run in the...
- Layer: utility
- Language: h
- Symbols:
  - `wx_list` (struct, line 41)
  - `wx_cscript` (struct, line 47)
  - `wx_manifest` (struct, line 54)
  - `wx_buf` (struct, line 108)
  - `wx_item` (struct, line 132)
  - `exclude_globs` (type_alias, line 47) `typedef struct wx_cscript { wx_list matches, exclude_matches, include_globs, exclude_globs;`
  - `manifest_version` (type_alias, line 53) `typedef struct wx_manifest { int manifest_version;`
  - `kind` (type_alias, line 131) `typedef struct wx_item { wx_item_kind kind;`
  - `wx_manifest_free` (function, line 79) `void wx_manifest_free(wx_manifest *m);`
  - `wx_ext_url` (function, line 84) `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap);`
  - `wx_path_ok` (function, line 88) `int wx_path_ok(const char *rel);`
  - `wx_match_pattern` (function, line 92) `int wx_match_pattern(const char *pattern, const char *url);`
  - `wx_glob` (function, line 95) `int wx_glob(const char *glob, const char *url);`
  - `wx_cscript_applies` (function, line 99) `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame);`
  - `wx_i18n_expand` (function, line 104) `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen);`
  - `wx_buf_init` (function, line 115) `void wx_buf_init(wx_buf *b);`
  - `wx_buf_add` (function, line 119) `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, size_t len);`
  - `wx_buf_mark` (function, line 123) `size_t wx_buf_mark(const wx_buf *b, uint32_t *count);`
  - `wx_buf_rollback` (function, line 124) `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count);`
  - `wx_buf_take` (function, line 128) `uint8_t *wx_buf_take(wx_buf *b, size_t *len);`
  - `wx_buf_free` (function, line 130) `void wx_buf_free(wx_buf *b);`
  - `wx_bundle_ext_mask` (function, line 141) `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n);`
  - `inconsistency` (function, line 144) `* inconsistency (the bundle is then ignored whole). Every JS/CSS item's ext must have a * META item with the same...`
  - `global` (function, line 150) `* defines no global (spec/webext.md section 6). NULL when there is nothing to run, no META, * or on OOM. */ char...`
  - `wx_js_program_ch` (function, line 157) `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, const char *chan, size_t *len);`
  - `FREEDOM_WEBEXT_H` (macro, line 2) `#define FREEDOM_WEBEXT_H`
  - `WX_MAX_MANIFEST` (macro, line 18) `#define WX_MAX_MANIFEST`
  - `WX_MAX_SCRIPTS` (macro, line 19) `#define WX_MAX_SCRIPTS`
  - `WX_MAX_PATTERNS` (macro, line 20) `#define WX_MAX_PATTERNS`
  - `WX_MAX_FILES` (macro, line 21) `#define WX_MAX_FILES`
  - `WX_MAX_RULESETS` (macro, line 22) `#define WX_MAX_RULESETS`
  - `WX_MAX_DECLARED_RULESETS` (macro, line 23) `#define WX_MAX_DECLARED_RULESETS`
  - `WX_MAX_FILE_BYTES` (macro, line 24) `#define WX_MAX_FILE_BYTES`
  - `WX_MAX_BUNDLE` (macro, line 25) `#define WX_MAX_BUNDLE`
  - `WX_MAX_ITEMS` (macro, line 26) `#define WX_MAX_ITEMS`
  - `WX_MAX_EXTS` (macro, line 27) `#define WX_MAX_EXTS`
  - `WX_MAX_TEXT_FIELD` (macro, line 28) `#define WX_MAX_TEXT_FIELD`
  - `WX_URL_MAX` (macro, line 29) `#define WX_URL_MAX`
- Imported by: `fuzz/fuzz_webext.c`, `fuzz/fuzz_zip_read.c`, `gui/bui_window.h`, `src/ext_api.c`, `src/ext_host.c`, `src/tab_internal.h`, `src/webext.c`, `src/webext_store.c`, `src/zip_read.c`, `tests/test_webext.c`

## include/webext_store.h
- Doc: wxs_load_root: Loads every extension under root (a directory whose subdirectories are...
- Layer: data_access
- Language: h
- Symbols:
  - `xa_state` (struct, line 68)
  - `xa_result` (struct, line 69)
  - `wxs_store` (type_alias, line 20) `typedef struct wxs_store wxs_store;`
  - `wxs_load_root` (function, line 26) `wxs_store *wxs_load_root(const char *root);`
  - `wxs_is_disabled` (function, line 31) `int wxs_is_disabled(const char *name);`
  - `wxs_load_dirs` (function, line 34) `wxs_store *wxs_load_dirs(const hcf_dirs *dirs);`
  - `wxs_count` (function, line 36) `size_t wxs_count(const wxs_store *s);`
  - `wxs_id` (function, line 37) `const char *wxs_id(const wxs_store *s, size_t i);`
  - `wxs_name` (function, line 38) `const char *wxs_name(const wxs_store *s, size_t i);`
  - `wxs_bundle_for` (function, line 42) `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len);`
  - `wxs_styles` (function, line 46) `int wxs_styles(const wxs_store *s, const char *url, int is_frame);`
  - `make` (function, line 49) `* parent is about to make (spec/dnr.md): dest is an rqm_dest, initiator the asking document * (NULL = the user)...`
  - `wxs_redirect_body` (function, line 55) `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len);`
  - `wxs_mime_of` (function, line 58) `const char *wxs_mime_of(const char *path);`
  - `wxs_set_net` (function, line 65) `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len, const char *rules, size_t rules_len);`
  - `wxs_apply_api` (function, line 72) `int wxs_apply_api(wxs_store *s, const struct xa_state *api, size_t ext, const struct xa_result *res);`
  - `wxs_net_rule_count` (function, line 75) `size_t wxs_net_rule_count(const wxs_store *s);`
  - `wxs_free` (function, line 78) `void wxs_free(wxs_store *s);`
  - `wxs_set_dynamic` (function, line 88) `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len);`
  - `wxs_ext_applies` (function, line 92) `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame);`
  - `wxs_manifest_json` (function, line 95) `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len);`
  - `wxs_read` (function, line 97) `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len);`
  - `wxs_bg_doc` (function, line 102) `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len);`
  - `wxs_ext_id` (function, line 105) `const char *wxs_ext_id(const wxs_store *s, size_t ext);`
  - `none` (function, line 108) `* when it has none (spec/ext_background.md). Free with free(). */ uint8_t *wxs_bg_bundle(const wxs_store *s, size_t...`
  - `wxs_ext_index` (function, line 112) `size_t wxs_ext_index(const wxs_store *s, const char *id);`
  - `wxs_popup` (function, line 115) `const char *wxs_popup(const wxs_store *s, size_t ext);`
  - `wxs_options` (function, line 116) `const char *wxs_options(const wxs_store *s, size_t ext);`
  - `wxs_page_bundle` (function, line 119) `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, size_t *len);`
  - `wxs_page_read` (function, line 124) `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const char **mime);`
  - `FREEDOM_WEBEXT_STORE_H` (macro, line 2) `#define FREEDOM_WEBEXT_STORE_H`
  - `WXS_DISABLED_EXT` (macro, line 30) `#define WXS_DISABLED_EXT`
- Depends on: `include/dnr.h`, `include/host_conf.h`
- Imported by: `gui/bui_window.h`, `include/ext_host.h`, `src/ext_host.c`, `src/frame_host.c`, `src/freedom.c`, `src/webext_store.c`, `tests/test_webext.c`

## include/webfont.h
- Doc: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- Layer: utility
- Language: h
- Symbols:
  - `wf_ref` (struct, line 31)
  - `wf_list` (struct, line 48)
  - `family` (type_alias, line 30) `typedef struct wf_ref { char family[WF_FAMILY_MAX];`
  - `wf_name_hash` (function, line 71) `static inline unsigned wf_name_hash(const char *s, size_t n)`
  - `wf_weight_face` (function, line 85) `static inline unsigned wf_weight_face(unsigned h, int weight)`
  - `here` (function, line 40) `* set with the decoded bytes owned here (freed by wf_list_free);`
  - `wf_scan` (function, line 54) `int wf_scan(const char *css, size_t len, wf_list *out);`
  - `wf_list_free` (function, line 55) `void wf_list_free(wf_list *l);`
  - `boundaries` (function, line 59) `* boundaries (scan_inline accumulation, loader collection). */ void wf_ref_move(wf_ref *dst, wf_ref *src);`
  - `wf_supported_format` (function, line 62) `int wf_supported_format(const char *fmt);`
  - `FREEDOM_WEBFONT_H` (macro, line 2) `#define FREEDOM_WEBFONT_H`
  - `WF_FAMILY_MAX` (macro, line 20) `#define WF_FAMILY_MAX`
  - `WF_URL_MAX` (macro, line 21) `#define WF_URL_MAX`
  - `WF_FORMAT_MAX` (macro, line 22) `#define WF_FORMAT_MAX`
  - `WF_MAX_REFS` (macro, line 23) `#define WF_MAX_REFS`
  - `WF_MAX_FACE_BYTES` (macro, line 24) `#define WF_MAX_FACE_BYTES`
  - `WF_MAX_TOTAL_BYTES` (macro, line 25) `#define WF_MAX_TOTAL_BYTES`
  - `WF_DATA_URL_MAX` (macro, line 29) `#define WF_DATA_URL_MAX`
- Imported by: `fuzz/fuzz_webfont.c`, `fuzz/fuzz_webfont_register.c`, `gui/bui_window.h`, `src/css_internal.h`, `src/freedom.c`, `src/page_view.c`, `src/text_shape.c`, `src/webfont.c`, `src/webfont_load.c`, `tests/test_css.c`, `tests/test_page_view.c`, `tests/test_text_shape.c`, `tests/test_webfont.c`, `tests/test_webfont_load.c`

## include/webfont_load.h
- Doc: wf_sheet: One collected stylesheet: text plus the URL it was fetched from (the * resolution base...
- Layer: utility
- Language: h
- Symbols:
  - `wf_sheet` (struct, line 24)
  - `free` (function, line 31) `* free()), *out_status the HTTP status. Nonzero on refusal/error (fail-closed: * the face is skipped, never the...`
  - `skipped` (function, line 47) `* URLs are skipped (no base). Returns faces registered (>= 0) otherwise. */ int wf_load_document(wf_fetch_fn fetch...`
  - `wf_prefetch_document` (function, line 58) `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url, const wf_sheet *extern_sheets, size_t...`
  - `FREEDOM_WEBFONT_LOAD_H` (macro, line 2) `#define FREEDOM_WEBFONT_LOAD_H`
  - `WF_LOAD_TRIES_PER_KEY` (macro, line 52) `#define WF_LOAD_TRIES_PER_KEY`
  - `WF_LOAD_MAX_KEYS` (macro, line 53) `#define WF_LOAD_MAX_KEYS`
  - `WF_LOAD_MAX_FETCHES` (macro, line 54) `#define WF_LOAD_MAX_FETCHES`
- Imported by: `gui/bui_window.h`, `src/freedom.c`, `src/page_load.c`, `src/webfont_load.c`, `tests/test_webfont_load.c`

## include/wire_identity.h
- Doc: The connection says what the User-Agent says (spec/wire_identity.md): Firefox 153's TLS
- Layer: utility
- Language: h
- Symbols:
  - `wid_h2_setting` (struct, line 46)
  - `wid_h2_hdr` (struct, line 51)
  - `wid_h2_settings` (function, line 69) `size_t wid_h2_settings(wid_h2_setting *out, size_t cap);`
  - `wid_h2_rank` (function, line 72) `int wid_h2_rank(const uint8_t *name, size_t len);`
  - `wid_h2_order` (function, line 77) `size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap);`
  - `wid_rsl_parse` (function, line 81) `int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment);`
  - `wid_ech_grease` (function, line 85) `size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap);`
  - `wid_dc_body` (variable, line 43) `extern const uint8_t wid_dc_body[WID_DC_LEN];`
  - `FREEDOM_WIRE_IDENTITY_H` (macro, line 2) `#define FREEDOM_WIRE_IDENTITY_H`
  - `WID_TLS13_CIPHERS` (macro, line 15) `#define WID_TLS13_CIPHERS`
  - `WID_TLS12_CIPHERS` (macro, line 16) `#define WID_TLS12_CIPHERS`
  - `WID_GROUPS` (macro, line 22) `#define WID_GROUPS`
  - `WID_SIGALGS` (macro, line 23) `#define WID_SIGALGS`
  - `WID_SIGALGS_PQ` (macro, line 27) `#define WID_SIGALGS_PQ`
  - `WID_EXT_RECORD_SIZE_LIMIT` (macro, line 29) `#define WID_EXT_RECORD_SIZE_LIMIT`
  - `WID_EXT_DELEGATED_CRED` (macro, line 30) `#define WID_EXT_DELEGATED_CRED`
  - `WID_EXT_ECH` (macro, line 31) `#define WID_EXT_ECH`
  - `WID_RSL_VALUE` (macro, line 32) `#define WID_RSL_VALUE`
  - `WID_RSL_MIN` (macro, line 33) `#define WID_RSL_MIN`
  - `WID_ECH_ENC` (macro, line 36) `#define WID_ECH_ENC`
  - `WID_ECH_PAYLOAD` (macro, line 37) `#define WID_ECH_PAYLOAD`
  - `WID_ECH_RANDOM` (macro, line 38) `#define WID_ECH_RANDOM`
  - `WID_ECH_LEN` (macro, line 39) `#define WID_ECH_LEN`
  - `WID_DC_LEN` (macro, line 42) `#define WID_DC_LEN`
  - `WID_H2_SETTINGS` (macro, line 47) `#define WID_H2_SETTINGS`
  - `WID_H2_CONN_WINDOW` (macro, line 48) `#define WID_H2_CONN_WINDOW`
  - `WID_H2_MAX_HDRS` (macro, line 49) `#define WID_H2_MAX_HDRS`
- Imported by: `fuzz/fuzz_wire_identity.c`, `src/wire_h2.c`, `src/wire_identity.c`, `src/wire_tls.c`, `tests/test_wire_identity.c`

## include/wire_tls.h
- Doc: OpenSSL glue of spec/wire_identity.md section 2.1: shapes an SSL_CTX into Firefox 153's ClientHello.
- Layer: utility
- Language: h
- Symbols:
  - `wtl_opts` (struct, line 10)
  - `closed` (function, line 19) `* 0 when OpenSSL refused a part: the caller fails closed (no connection with a half profile). */ int wtl_apply(void...`
  - `FREEDOM_WIRE_TLS_H` (macro, line 2) `#define FREEDOM_WIRE_TLS_H`
- Imported by: `src/secure_fetch.c`, `src/wire_tls.c`

## include/wl_display.h
- Doc: wd_pick: Choose the lowest-numbered "wayland-N" (N = digits only) from names[0..n).
- Layer: utility
- Language: h
- Symbols:
  - `pure` (function, line 3) `* wd_pick is pure (no I/O);`
  - `wd_pick` (function, line 16) `int wd_pick(const char *const *names, size_t n, char *out, size_t cap);`
  - `wd_resolve_env` (function, line 20) `int wd_resolve_env(void);`
  - `FREEDOM_WL_DISPLAY_H` (macro, line 6) `#define FREEDOM_WL_DISPLAY_H`
  - `WD_OK` (macro, line 10) `#define WD_OK`
  - `WD_NONE` (macro, line 11) `#define WD_NONE`
- Imported by: `src/freedom.c`, `src/wl_display.c`, `tests/test_wl_display.c`

## include/wl_guard.h
- Doc: wlg_start: wl_guard -- keeps the Wayland connection drained while the GUI thread is busy.
- Layer: utility
- Language: h
- Symbols:
  - `wl_display` (struct, line 8)
  - `wl_guard` (type_alias, line 21) `typedef struct wl_guard wl_guard;`
  - `wlg_start` (function, line 25) `wl_guard *wlg_start(struct wl_display *display);`
  - `wlg_stop` (function, line 28) `void wlg_stop(wl_guard *g);`
  - `FREEDOM_WL_GUARD_H` (macro, line 2) `#define FREEDOM_WL_GUARD_H`
- Imported by: `gui/bui_window.h`, `src/wl_guard.c`, `tests/test_wl_guard.c`

## include/ws_hub.h
- Doc: wh_new: #define WH_MAX 8   /* == JD_WS_MAX: sockets per page /* Event kinds delivered to the...
- Layer: utility
- Language: h
- Symbols:
  - `wh_hub` (type_alias, line 30) `typedef struct wh_hub wh_hub;`
  - `wh_new` (function, line 34) `wh_hub *wh_new(void);`
  - `wh_free` (function, line 38) `void wh_free(wh_hub *h);`
  - `wh_notify_fd` (function, line 41) `int wh_notify_fd(const wh_hub *h);`
  - `wh_open_async` (function, line 46) `int wh_open_async(wh_hub *h, int id, const char *url, const sf_config *cfg);`
  - `generation` (function, line 50) `* previous generation (before wh_close_all) are closed and dropped silently. */ void wh_on_notify(wh_hub *h...`
  - `wh_send` (function, line 54) `int wh_send(wh_hub *h, int id, const void *data, size_t len, int binary);`
  - `wh_close` (function, line 58) `void wh_close(wh_hub *h, int id);`
  - `wh_close_all` (function, line 61) `void wh_close_all(wh_hub *h);`
  - `wh_poll_fds` (function, line 65) `size_t wh_poll_fds(const wh_hub *h, struct pollfd *out, int *ids, size_t cap);`
  - `wh_on_readable` (function, line 70) `void wh_on_readable(wh_hub *h, int id, wh_emit_fn emit, void *ctx);`
  - `wh_count` (function, line 73) `size_t wh_count(const wh_hub *h);`
  - `FREEDOM_WS_HUB_H` (macro, line 2) `#define FREEDOM_WS_HUB_H`
  - `WH_MAX` (macro, line 21) `#define WH_MAX`
  - `WH_CLOSE_ABNORMAL` (macro, line 27) `#define WH_CLOSE_ABNORMAL`
- Depends on: `include/secure_fetch.h`
- Imported by: `gui/bui_window.h`, `src/ws_hub.c`, `tests/test_ws_hub.c`

## include/xfer_loop.h
- Layer: utility
- Language: h
- Symbols:
  - `FREEDOM_XFER_LOOP_H` (macro, line 2) `#define FREEDOM_XFER_LOOP_H`
- Imported by: `src/secure_fetch.c`, `src/xfer_loop.c`, `tests/test_xfer_loop.c`

## include/zip_read.h
- Doc: zr_open: Parses the central directory of the ZIP in data (borrowed: it must outlive the...
- Layer: utility
- Language: h
- Symbols:
  - `zr_archive` (type_alias, line 22) `typedef struct zr_archive zr_archive;`
  - `zr_open` (function, line 27) `zr_archive *zr_open(const uint8_t *data, size_t len);`
  - `zr_crx_payload` (function, line 32) `const uint8_t *zr_crx_payload(const uint8_t *data, size_t len, size_t *zip_len);`
  - `zr_count` (function, line 34) `size_t zr_count(const zr_archive *a);`
  - `zr_name` (function, line 37) `const char *zr_name(const zr_archive *a, size_t i);`
  - `zr_find` (function, line 40) `long zr_find(const zr_archive *a, const char *name);`
  - `out` (function, line 43) `* most cap and everything checks out (method, sizes, CRC-32, local header). NULL otherwise. */ uint8_t...`
  - `zr_free` (function, line 47) `void zr_free(zr_archive *a);`
  - `FREEDOM_ZIP_READ_H` (macro, line 2) `#define FREEDOM_ZIP_READ_H`
  - `ZR_MAX_ARCHIVE` (macro, line 19) `#define ZR_MAX_ARCHIVE`
  - `ZR_MAX_ENTRIES` (macro, line 20) `#define ZR_MAX_ENTRIES`
  - `ZR_MAX_NAME` (macro, line 21) `#define ZR_MAX_NAME`
- Imported by: `fuzz/fuzz_zip_read.c`, `src/webext_store.c`, `src/zip_read.c`, `tests/test_zip_read.c`

## include/zoom.h
- Doc: zm_clamp: stops (50..300) so Ctrl + / Ctrl - land on predictable values, like a mainstream browser.
- Layer: utility
- Language: h
- Symbols:
  - `zm_clamp` (function, line 26) `int zm_clamp(int pct);`
  - `zm_zoom_in` (function, line 29) `int zm_zoom_in(int pct);`
  - `zm_zoom_out` (function, line 32) `int zm_zoom_out(int pct);`
  - `zm_reset` (function, line 35) `int zm_reset(void);`
  - `zm_scale` (function, line 38) `double zm_scale(int pct);`
  - `zm_apply` (function, line 42) `double zm_apply(double base_px, int pct);`
  - `FREEDOM_ZOOM_H` (macro, line 2) `#define FREEDOM_ZOOM_H`
  - `ZM_MIN_PCT` (macro, line 21) `#define ZM_MIN_PCT`
  - `ZM_MAX_PCT` (macro, line 22) `#define ZM_MAX_PCT`
  - `ZM_DEFAULT_PCT` (macro, line 23) `#define ZM_DEFAULT_PCT`
- Imported by: `gui/bui_window.h`, `src/prefs.c`, `src/zoom.c`, `tests/test_prefs.c`, `tests/test_zoom.c`

