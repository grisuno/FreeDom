# API (page 10 of 22)
Previous: [API_p9.md](API_p9.md)

## include/util.h
Imported by: `src/browser.c`, `src/disk_store.c`, `src/dom.c`, `src/hostblock.c`, `src/html_parse.c`, `src/media_decoder.c`, `src/mse_player.c`, `src/page_view_internal.h`, `src/render_doc.c`, `src/renderer.c`, `src/tab_internal.h`
- `write_full` (function) `include/util.h:15` `static inline int write_full(int fd, const void *buf, size_t n)`
- `read_full` (function) `include/util.h:26` `static inline int read_full(int fd, void *buf, size_t n)`
- `mem_contains_ci` (function) `include/util.h:43` `static inline int mem_contains_ci(const void *hay, size_t hlen, const char *needle)` -- Returns 1 when the trusted lowercase-ASCII needle (letters/digits) occurs in the hostile, length-delimited haystack...
- `utf8_seq_len` (function) `include/util.h:57` `static inline size_t utf8_seq_len(unsigned char c)`
- `fnv1a` (function) `include/util.h:67` `static inline uint64_t fnv1a(const char *s, size_t n)`

## include/video_controls.h
Depends on: `include/hls.h`
Imported by: `fuzz/fuzz_video_controls.c`, `gui/browser_ui_internal.h`, `gui/bui_window.h`, `src/video_controls.c`, `tests/test_video_controls.c`
- `vcl_layout` (function) `include/video_controls.h:47` `int vcl_layout(double x, double y, double w, double h, vcl_geom *g);` -- Lays out the bar inside the video rect (x,y,w,h).
- `frac` (function) `include/video_controls.h:50` `* *frac (may be NULL) receives the track position for VCL_HIT_SEEK, else 0. */ vcl_hit_kind vcl_hit(const vcl_geom...`
- `vcl_seg_duration` (function) `include/video_controls.h:55` `double vcl_seg_duration(double d);` -- Classifies a pointer at (px,py). g may be NULL (no bar: the surface toggles). * *frac (may be NULL) receives the...
- `vcl_total` (function) `include/video_controls.h:58` `double vcl_total(const hls_playlist *pl);` -- Classifies a pointer at (px,py). g may be NULL (no bar: the surface toggles). * *frac (may be NULL) receives the...
- `start` (function) `include/video_controls.h:61` `* in *start (may be NULL). NULL/empty playlist => 0 and *start = 0. */ size_t vcl_segment_at(const hls_playlist *pl...`
- `vcl_segment_start` (function) `include/video_controls.h:65` `double vcl_segment_start(const hls_playlist *pl, size_t idx);` -- Index of the segment containing t (clamped to the playlist) and its start time * in *start (may be NULL).
- `vcl_position` (function) `include/video_controls.h:68` `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total);` -- Index of the segment containing t (clamped to the playlist) and its start time * in *start (may be NULL).
- `vcl_clamp_frac` (function) `include/video_controls.h:71` `double vcl_clamp_frac(double f);` -- Index of the segment containing t (clamped to the playlist) and its start time * in *start (may be NULL).
- `vcl_format_time` (function) `include/video_controls.h:75` `size_t vcl_format_time(double seconds, char *buf, size_t cap);` -- Writes "m:ss" (or "h:mm:ss" from one hour) into buf; returns the length, or 0 * when buf is NULL/too small (buf then...

## include/video_pick.h
Depends on: `include/page_view.h`
Imported by: `gui/bui_window.h`, `src/video_pick.c`, `tests/test_video_pick.c`
- `vpk_playable` (function) `include/video_pick.h:15` `int vpk_playable(const char *src);` -- 1 when src is an absolute http(s) URL with something after the scheme (the only * kind the decoder can fetch); 0 for...
- `vpk_first_video` (function) `include/video_pick.h:18` `const char *vpk_first_video(const pv_view *v);` -- 1 when src is an absolute http(s) URL with something after the scheme (the only * kind the decoder can fetch); 0 for...
- `page` (function) `include/video_pick.h:21` `* click belongs to the page (spec/mse.md). */ int vpk_own_player(const pv_view *v);`
- `vpk_for_frame` (function) `include/video_pick.h:27` `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video);` -- Video for a click on a live frame's box: NULL when vpk_own_player(frame_view); else the frame's own first video...

## include/video_scan.h
Imported by: `src/frame_host.c`, `src/js_embed.c`, `src/video_scan.c`, `tests/test_video_pick.c`
- `vsc_document` (function) `include/video_scan.h:15` `int vsc_document(const char *body, size_t blen, char *out, size_t outsz);` -- First `.m3u8` (else `.mp4`) URL written in a document's bytes, scripts included: a player page names its stream long...

## include/wamr_glue.h
Imported by: `fuzz/fuzz_wasm.c`, `src/js_wasm.c`, `src/tab_internal.h`, `src/wamr_glue.c`
- `wg_engine_new` (function) `include/wamr_glue.h:24` `struct wasm_engine_t *wg_engine_new(size_t budget);` -- WAMR's engine over a BUDGETED allocator: at most budget bytes live (anti-DoS: a 40-byte module can declare counts...
- `wg_heap_used` (function) `include/wamr_glue.h:27` `size_t wg_heap_used(void);` -- WAMR's engine over a BUDGETED allocator: at most budget bytes live (anti-DoS: a 40-byte module can declare counts...
- `wg_set_budget` (function) `include/wamr_glue.h:30` `int wg_set_budget(struct wasm_instance_t *inst, int instructions);` -- WAMR's engine over a BUDGETED allocator: at most budget bytes live (anti-DoS: a 40-byte module can declare counts...
- `wg_memory` (function) `include/wamr_glue.h:34` `int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size);` -- Base address and byte size of the instance's default memory; 0 when it has one, -1 otherwise. * The base may move...
- `wg_memory_grow` (function) `include/wamr_glue.h:38` `int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta);` -- Grows the default memory by delta pages.
- `wg_prime_stack` (function) `include/wamr_glue.h:42` `void wg_prime_stack(void);` -- Computes and caches this thread's stack boundary for WAMR's stack-overflow check.
- `wg_quiet` (function) `include/wamr_glue.h:45` `void wg_quiet(void);` -- Computes and caches this thread's stack boundary for WAMR's stack-overflow check.

## include/web_storage.h
Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_web_storage.c`, `gui/bui_window.h`, `src/js_dom.c`, `src/js_trusted.c`, `src/tab_internal.h`, `src/web_storage.c`, `tests/test_js_dom.c`, `tests/test_tab.c`, `tests/test_web_storage.c`
- `wst_new` (function) `include/web_storage.h:25` `wst_db *wst_new(void);` -- web_storage — in-MEMORY localStorage for trusted hosts (owner decision: nothing persists to disk).
- `wst_free` (function) `include/web_storage.h:28` `void wst_free(wst_db *db);` -- before it may touch the database.
- `wst_encode` (function) `include/web_storage.h:33` `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len);` -- Snapshot of origin's pairs ([n:u32]([klen:u32][key][vlen:u32][val])*, little-endian) into an owned *out of *len bytes.
- `wst_decode_check` (function) `include/web_storage.h:37` `int wst_decode_check(const char *blob, size_t len);` -- Pure validation of a snapshot: 0 when it is complete and well-formed (counts and * lengths fit, total <= WST_QUOTA...
- `wst_replace` (function) `include/web_storage.h:42` `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len);` -- Replaces origin's contents with the snapshot after wst_decode_check.
- `full` (function) `include/web_storage.h:45` `* validating it in full (wst_decode_check). Returns 0, or -1 when invalid (fn is then * never called). The one...`
- `wst_origin_bytes` (function) `include/web_storage.h:59` `size_t wst_origin_bytes(const wst_db *db, const char *origin);` -- Builds a snapshot from n pairs into an owned *out.

## include/webcaps.h
Depends on: `include/js_policy.h`, `include/render_policy.h`
Imported by: `gui/bui_window.h`, `src/freedom.c`, `src/webcaps.c`, `tests/test_webcaps.c`
- `wc_tick_quota` (function) `include/webcaps.h:93` `int wc_tick_quota(const wc_caps *c);` -- JS timer ticks a page load may run (the window's OP_TICK budget).

## include/webcrypto.h
Imported by: `fuzz/fuzz_webcrypto.c`, `src/js_crypto.c`, `src/tab_child_ev.c`, `src/webcrypto.c`, `tests/test_webcrypto.c`
- `wcr_scalar_len` (function) `include/webcrypto.h:19` `size_t wcr_scalar_len(wcr_curve c);`
- `wcr_point_len` (function) `include/webcrypto.h:20` `size_t wcr_point_len(wcr_curve c);` -- #error "Freedom is C-only" #endif #include <stddef.h> #include <stdint.h> typedef enum { WCR_P256 = 0, WCR_P384...
- `wcr_hash_len` (function) `include/webcrypto.h:21` `size_t wcr_hash_len(wcr_hash h);` -- #endif #include <stddef.h> #include <stdint.h> typedef enum { WCR_P256 = 0, WCR_P384, WCR_P521, WCR_CURVE_COUNT }...
- `wcr_random` (function) `include/webcrypto.h:23` `int wcr_random(uint8_t *out, size_t n);`
- `wcr_ec_generate` (function) `include/webcrypto.h:25` `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q);` -- typedef enum { WCR_P256 = 0, WCR_P384, WCR_P521, WCR_CURVE_COUNT } wcr_curve; typedef enum { WCR_SHA1 = 0...
- `wcr_ec_check` (function) `include/webcrypto.h:27` `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen);` -- #define WCR_MAX_SCALAR 66u #define WCR_MAX_POINT  133u #define WCR_MAX_DER    512u     /* SPKI / PKCS#8 of the...
- `wcr_ec_pair_check` (function) `include/webcrypto.h:29` `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q);` -- #define WCR_MAX_POINT  133u #define WCR_MAX_DER    512u     /* SPKI / PKCS#8 of the largest curve fits #define...
- `wcr_ecdh` (function) `include/webcrypto.h:31` `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z);` -- #define WCR_MAX_DIGEST 64u size_t wcr_scalar_len(wcr_curve c);   /* 32 / 48 / 66; 0 for an unknown curve size_t...
- `wcr_ecdsa_sign` (function) `include/webcrypto.h:33` `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q, const uint8_t *msg, size_t n...` -- size_t wcr_scalar_len(wcr_curve c);   /* 32 / 48 / 66; 0 for an unknown curve size_t wcr_point_len(wcr_curve c)...
- `wcr_ecdsa_verify` (function) `include/webcrypto.h:36` `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n, const uint8_t *sig...` -- int wcr_random(uint8_t *out, size_t n); /* A fresh key pair: d (scalar_len bytes) and its uncompressed point q...
- `wcr_hmac` (function) `include/webcrypto.h:39` `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *out);` -- int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q); /* q is a valid point of c (0) or not (-1). int...
- `wcr_aes_gcm` (function) `include/webcrypto.h:42` `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen, const uint8_t *aad...` -- AES-GCM. enc: out = ciphertext || tag (n + tag_len bytes); dec: in = ciphertext || tag, out = n - tag_len * bytes...
- `wcr_aes_cbc` (function) `include/webcrypto.h:46` `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, size_t n, uint8_t...` -- AES-GCM. enc: out = ciphertext || tag (n + tag_len bytes); dec: in = ciphertext || tag, out = n - tag_len * bytes...
- `wcr_aes_ctr` (function) `include/webcrypto.h:49` `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits, const uint8_t *in...` -- AES-GCM. enc: out = ciphertext || tag (n + tag_len bytes); dec: in = ciphertext || tag, out = n - tag_len * bytes...
- `wcr_hkdf` (function) `include/webcrypto.h:51` `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn, const uint8_t *info, size_t...`
- `wcr_pbkdf2` (function) `include/webcrypto.h:53` `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn, unsigned iterations...`
- `wcr_spki_encode` (function) `include/webcrypto.h:56` `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len);` -- int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen, const uint8_t *aad...
- `wcr_spki_decode` (function) `include/webcrypto.h:57` `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q);`
- `wcr_pkcs8_encode` (function) `include/webcrypto.h:58` `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, size_t *len);`
- `wcr_pkcs8_decode` (function) `include/webcrypto.h:59` `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q);`
- `wcr_prime` (function) `include/webcrypto.h:61` `void wcr_prime(void);` -- uint8_t *out, size_t cap, size_t *outlen); /* AES-CTR; the low ctr_bits (1..128) of the 16-byte counter count...

## include/webext.h
Imported by: `fuzz/fuzz_webext.c`, `fuzz/fuzz_zip_read.c`, `gui/bui_window.h`, `src/ext_api.c`, `src/ext_host.c`, `src/tab_internal.h`, `src/webext.c`, `src/webext_store.c`, `src/zip_read.c`, `tests/test_webext.c`
- `wx_manifest_free` (function) `include/webext.h:79` `void wx_manifest_free(wx_manifest *m);` -- Parses manifest.json (comments allowed). fallback_id (the directory name) is sanitized to [A-Za-z0-9._@-] and used...
- `wx_ext_url` (function) `include/webext.h:84` `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap);` -- Splits moz-extension://<id>/<path>[?q][#f] (or chrome-extension://) into id and path; the id uses only the...
- `wx_path_ok` (function) `include/webext.h:88` `int wx_path_ok(const char *rel);` -- 1 when rel is a safe relative path inside the extension: non-empty, <= 255 bytes, no NUL, * no leading '/', no '\\'...
- `wx_match_pattern` (function) `include/webext.h:92` `int wx_match_pattern(const char *pattern, const char *url);` -- 1 when url matches the match pattern (spec/webext.md section 4); a malformed pattern * matches nothing.
- `wx_glob` (function) `include/webext.h:95` `int wx_glob(const char *glob, const char *url);` -- 1 when url matches the match pattern (spec/webext.md section 4); a malformed pattern * matches nothing.
- `wx_cscript_applies` (function) `include/webext.h:99` `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame);` -- 1 when entry cs injects into url (matches AND include_globs AND NOT excludes), and * is_frame is 0 or the entry has...
- `wx_i18n_expand` (function) `include/webext.h:104` `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen);` -- Replaces every __MSG_name__ in text with the message of that name from a messages.json document (name compared ASCII...
- `wx_buf_init` (function) `include/webext.h:115` `void wx_buf_init(wx_buf *b);` -- Replaces every __MSG_name__ in text with the message of that name from a messages.json document (name compared ASCII...
- `wx_buf_add` (function) `include/webext.h:119` `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, size_t len);` -- Appends one item. -1 (bundle unchanged) when it would exceed WX_MAX_BUNDLE/WX_MAX_ITEMS, * kind/run_at are invalid...
- `wx_buf_mark` (function) `include/webext.h:123` `size_t wx_buf_mark(const wx_buf *b, uint32_t *count);` -- Appends one item. -1 (bundle unchanged) when it would exceed WX_MAX_BUNDLE/WX_MAX_ITEMS, * kind/run_at are invalid...
- `wx_buf_rollback` (function) `include/webext.h:124` `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count);`
- `wx_buf_take` (function) `include/webext.h:128` `uint8_t *wx_buf_take(wx_buf *b, size_t *len);` -- Finalizes the header and hands out the bytes (malloc'd; *len their size).
- `wx_buf_free` (function) `include/webext.h:130` `void wx_buf_free(wx_buf *b);`
- `wx_bundle_ext_mask` (function) `include/webext.h:141` `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n);` -- empty bundle or OOM.
- `inconsistency` (function) `include/webext.h:144` `* inconsistency (the bundle is then ignored whole). Every JS/CSS item's ext must have a * META item with the same...`
- `global` (function) `include/webext.h:150` `* defines no global (spec/webext.md section 6). NULL when there is nothing to run, no META, * or on OOM. */ char...`
- `wx_js_program_ch` (function) `include/webext.h:157` `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, const char *chan, size_t *len);` -- wx_js_program whose code receives the messaging channel offered under the global `chan` (js_ext.h: an identifier...

## include/webext_store.h
Depends on: `include/dnr.h`, `include/host_conf.h`
Imported by: `gui/bui_window.h`, `include/ext_host.h`, `src/ext_host.c`, `src/frame_host.c`, `src/freedom.c`, `src/webext_store.c`, `tests/test_webext.c`
- `wxs_load_root` (function) `include/webext_store.h:26` `wxs_store *wxs_load_root(const char *root);` -- Loads every extension under root (a directory whose subdirectories are extensions), in name order.
- `wxs_is_disabled` (function) `include/webext_store.h:31` `int wxs_is_disabled(const char *name);` -- An entry of the extensions directory with this suffix is installed but switched off * (about:preferences renames...
- `wxs_load_dirs` (function) `include/webext_store.h:34` `wxs_store *wxs_load_dirs(const hcf_dirs *dirs);` -- An entry of the extensions directory with this suffix is installed but switched off * (about:preferences renames...
- `wxs_count` (function) `include/webext_store.h:36` `size_t wxs_count(const wxs_store *s);`
- `wxs_id` (function) `include/webext_store.h:37` `const char *wxs_id(const wxs_store *s, size_t i);`
- `wxs_name` (function) `include/webext_store.h:38` `const char *wxs_name(const wxs_store *s, size_t i);`
- `wxs_bundle_for` (function) `include/webext_store.h:42` `uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len);` -- The bundle for a load of url (is_frame: an iframe document).
- `wxs_styles` (function) `include/webext_store.h:46` `int wxs_styles(const wxs_store *s, const char *url, int is_frame);` -- 1 when some extension has CSS for a load of url (wc_input.ext_styles): the user's own styles open * the page's...
- `make` (function) `include/webext_store.h:49` `* parent is about to make (spec/dnr.md): dest is an rqm_dest, initiator the asking document * (NULL = the user)...`
- `wxs_redirect_body` (function) `include/webext_store.h:55` `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len);` -- The bytes of a DNR redirect target (r->ext, r->path), preloaded at startup: borrowed, NULL * when the extension does...
- `wxs_mime_of` (function) `include/webext_store.h:58` `const char *wxs_mime_of(const char *path);` -- The bytes of a DNR redirect target (r->ext, r->path), preloaded at startup: borrowed, NULL * when the extension does...
- `wxs_set_net` (function) `include/webext_store.h:65` `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len, const char *rules, size_t rules_len);` -- Replaces extension ext's network rules at run time (spec/dnr.md 1b): the declared rulesets whose ids are in...
- `wxs_apply_api` (function) `include/webext_store.h:72` `int wxs_apply_api(wxs_store *s, const struct xa_state *api, size_t ext, const struct xa_result *res);` -- Applies what an ext_api call changed to the store: registered content scripts (later loads * carry them) and network...
- `wxs_net_rule_count` (function) `include/webext_store.h:75` `size_t wxs_net_rule_count(const wxs_store *s);` -- Applies what an ext_api call changed to the store: registered content scripts (later loads * carry them) and network...
- `wxs_free` (function) `include/webext_store.h:78` `void wxs_free(wxs_store *s);` -- Applies what an ext_api call changed to the store: registered content scripts (later loads * carry them) and network...
- `wxs_set_dynamic` (function) `include/webext_store.h:88` `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len);` -- Replaces extension ext's run-time content scripts (scripting.registerContentScripts) with scripts, a JSON array in...
- `wxs_ext_applies` (function) `include/webext_store.h:92` `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame);` -- 1 when extension ext injects at least one content script (manifest or registered) into a * document at url: the...
- `wxs_manifest_json` (function) `include/webext_store.h:95` `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len);` -- 1 when extension ext injects at least one content script (manifest or registered) into a * document at url: the...
- `wxs_read` (function) `include/webext_store.h:97` `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len);`
- `wxs_bg_doc` (function) `include/webext_store.h:102` `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len);` -- The generated background page of extension ext: a blank document, plus one module script per background file when...
- `wxs_ext_id` (function) `include/webext_store.h:105` `const char *wxs_ext_id(const wxs_store *s, size_t ext);` -- The generated background page of extension ext: a blank document, plus one module script per background file when...
- `none` (function) `include/webext_store.h:108` `* when it has none (spec/ext_background.md). Free with free(). */ uint8_t *wxs_bg_bundle(const wxs_store *s, size_t...`
- `wxs_ext_index` (function) `include/webext_store.h:112` `size_t wxs_ext_index(const wxs_store *s, const char *id);` -- The bundle that runs extension ext's background (META + its scripts at WX_RUN_BG), or NULL * when it has none...
- `wxs_popup` (function) `include/webext_store.h:115` `const char *wxs_popup(const wxs_store *s, size_t ext);` -- The bundle that runs extension ext's background (META + its scripts at WX_RUN_BG), or NULL * when it has none...
- `wxs_options` (function) `include/webext_store.h:116` `const char *wxs_options(const wxs_store *s, size_t ext);`
- `wxs_page_bundle` (function) `include/webext_store.h:119` `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, size_t *len);` -- The bundle that runs extension ext's background (META + its scripts at WX_RUN_BG), or NULL * when it has none...
- `wxs_page_read` (function) `include/webext_store.h:124` `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const char **mime);` -- What the parent serves to the page at page_url when it asks for url: a file of the page's OWN extension package, and...

## include/webfont.h
Imported by: `fuzz/fuzz_webfont.c`, `fuzz/fuzz_webfont_register.c`, `gui/bui_window.h`, `src/css_internal.h`, `src/freedom.c`, `src/page_view.c`, `src/text_shape.c`, `src/webfont.c`, `src/webfont_load.c`, `tests/test_css.c`, `tests/test_page_view.c`, `tests/test_text_shape.c`, `tests/test_webfont.c`, `tests/test_webfont_load.c`
- `here` (function) `include/webfont.h:40` `* set with the decoded bytes owned here (freed by wf_list_free);`
- `wf_scan` (function) `include/webfont.h:54` `int wf_scan(const char *css, size_t len, wf_list *out);`
- `wf_list_free` (function) `include/webfont.h:55` `void wf_list_free(wf_list *l);`
- `boundaries` (function) `include/webfont.h:59` `* boundaries (scan_inline accumulation, loader collection). */ void wf_ref_move(wf_ref *dst, wf_ref *src);`
- `wf_supported_format` (function) `include/webfont.h:62` `int wf_supported_format(const char *fmt);`
- `wf_name_hash` (function) `include/webfont.h:71` `static inline unsigned wf_name_hash(const char *s, size_t n)` -- FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- `wf_weight_face` (function) `include/webfont.h:85` `static inline unsigned wf_weight_face(unsigned h, int weight)` -- The face of family `h` (a wf_name_hash) at a weight that is neither of the registry's two, 400 and * 700: another...

## include/webfont_load.h
Imported by: `gui/bui_window.h`, `src/freedom.c`, `src/page_load.c`, `src/webfont_load.c`, `tests/test_webfont_load.c`
- `free` (function) `include/webfont_load.h:31` `* free()), *out_status the HTTP status. Nonzero on refusal/error (fail-closed: * the face is skipped, never the...`
- `skipped` (function) `include/webfont_load.h:47` `* URLs are skipped (no base). Returns faces registered (>= 0) otherwise. */ int wf_load_document(wf_fetch_fn fetch...`
- `wf_prefetch_document` (function) `include/webfont_load.h:58` `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url, const wf_sheet *extern_sheets, size_t...` -- The same pass, only calling fetch for each face wf_load_document would register (nothing is * registered): the...

## include/wire_identity.h
Imported by: `fuzz/fuzz_wire_identity.c`, `src/wire_h2.c`, `src/wire_identity.c`, `src/wire_tls.c`, `tests/test_wire_identity.c`
- `wid_h2_settings` (function) `include/wire_identity.h:69` `size_t wid_h2_settings(wid_h2_setting *out, size_t cap);` -- size_t         valuelen; uint8_t        flags; } wid_h2_hdr; /* Ranks in Firefox's order; anything unknown sits at...
- `wid_h2_rank` (function) `include/wire_identity.h:72` `int wid_h2_rank(const uint8_t *name, size_t len);` -- /* Ranks in Firefox's order; anything unknown sits at WID_RANK_OTHER, in its original order. enum { WID_RANK_METHOD...
- `wid_h2_order` (function) `include/wire_identity.h:77` `size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap);` -- Stable reorder of in[0..n) into out by rank; every "te" is dropped and "te: trailers" appended.
- `wid_rsl_parse` (function) `include/wire_identity.h:81` `int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment);` -- Server record_size_limit body: 1 and *fragment = largest plaintext to send when well formed * (len 2, WID_RSL_MIN <=...
- `wid_ech_grease` (function) `include/wire_identity.h:85` `size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap);` -- ECH GREASE extension body from rnd (>= WID_ECH_RANDOM bytes).

## include/wire_tls.h
Imported by: `src/secure_fetch.c`, `src/wire_tls.c`
- `closed` (function) `include/wire_tls.h:19` `* 0 when OpenSSL refused a part: the caller fails closed (no connection with a half profile). */ int wtl_apply(void...`

## include/wl_display.h
Imported by: `src/freedom.c`, `src/wl_display.c`, `tests/test_wl_display.c`
- `pure` (function) `include/wl_display.h:3` `* wd_pick is pure (no I/O);`
- `wd_pick` (function) `include/wl_display.h:16` `int wd_pick(const char *const *names, size_t n, char *out, size_t cap);` -- Choose the lowest-numbered "wayland-N" (N = digits only) from names[0..n).
- `wd_resolve_env` (function) `include/wl_display.h:20` `int wd_resolve_env(void);` -- If WAYLAND_DISPLAY is unset/empty, set it from the sockets found in XDG_RUNTIME_DIR. * Returns WD_OK if the variable...

## include/wl_guard.h
Imported by: `gui/bui_window.h`, `src/wl_guard.c`, `tests/test_wl_guard.c`
- `wlg_start` (function) `include/wl_guard.h:25` `wl_guard *wlg_start(struct wl_display *display);` -- wl_guard -- keeps the Wayland connection drained while the GUI thread is busy.
- `wlg_stop` (function) `include/wl_guard.h:28` `void wlg_stop(wl_guard *g);` -- client that does not read for a few seconds while the pointer moves gets DISCONNECTED ("libwayland: Data too big for...

## include/ws_hub.h
Depends on: `include/secure_fetch.h`
Imported by: `gui/bui_window.h`, `src/ws_hub.c`, `tests/test_ws_hub.c`
- `wh_new` (function) `include/ws_hub.h:34` `wh_hub *wh_new(void);` -- #define WH_MAX 8   /* == JD_WS_MAX: sockets per page /* Event kinds delivered to the page; values match...
- `wh_free` (function) `include/ws_hub.h:38` `void wh_free(wh_hub *h);` -- Closes every connection and frees the hub.
- `wh_notify_fd` (function) `include/ws_hub.h:41` `int wh_notify_fd(const wh_hub *h);` -- Closes every connection and frees the hub.
- `wh_open_async` (function) `include/ws_hub.h:46` `int wh_open_async(wh_hub *h, int id, const char *url, const sf_config *cfg);` -- Starts opening url for page socket id on a thread (cfg and all its strings are copied).
- `generation` (function) `include/ws_hub.h:50` `* previous generation (before wh_close_all) are closed and dropped silently. */ void wh_on_notify(wh_hub *h...`
- `wh_send` (function) `include/ws_hub.h:54` `int wh_send(wh_hub *h, int id, const void *data, size_t len, int binary);` -- Drains finished opens: success => the connection joins the hub and WH_EV_OPEN is emitted; failure => WH_EV_ERROR...
- `wh_close` (function) `include/ws_hub.h:58` `void wh_close(wh_hub *h, int id);` -- The page closed socket id: sends a close frame and frees it (also cancels a * pending open for that id: its result...
- `wh_close_all` (function) `include/ws_hub.h:61` `void wh_close_all(wh_hub *h);` -- The page closed socket id: sends a close frame and frees it (also cancels a * pending open for that id: its result...
- `wh_poll_fds` (function) `include/ws_hub.h:65` `size_t wh_poll_fds(const wh_hub *h, struct pollfd *out, int *ids, size_t cap);` -- Fills up to cap pollfds (POLLIN) and the matching page ids for the open * connections.
- `wh_on_readable` (function) `include/ws_hub.h:70` `void wh_on_readable(wh_hub *h, int id, wh_emit_fn emit, void *ctx);` -- Reads everything pending on socket id without blocking, emitting each complete message; a close frame emits...
- `wh_count` (function) `include/ws_hub.h:73` `size_t wh_count(const wh_hub *h);` -- Reads everything pending on socket id without blocking, emitting each complete message; a close frame emits...

## include/zip_read.h
Imported by: `fuzz/fuzz_zip_read.c`, `src/webext_store.c`, `src/zip_read.c`, `tests/test_zip_read.c`
- `zr_open` (function) `include/zip_read.h:27` `zr_archive *zr_open(const uint8_t *data, size_t len);` -- Parses the central directory of the ZIP in data (borrowed: it must outlive the archive). * NULL when it is not a...
- `zr_crx_payload` (function) `include/zip_read.h:32` `const uint8_t *zr_crx_payload(const uint8_t *data, size_t len, size_t *zip_len);` -- The ZIP inside a Chrome package: skips a "Cr24" v2 or v3 header and returns the payload (pointing into data) with...
- `zr_count` (function) `include/zip_read.h:34` `size_t zr_count(const zr_archive *a);`
- `zr_name` (function) `include/zip_read.h:37` `const char *zr_name(const zr_archive *a, size_t i);` -- The ZIP inside a Chrome package: skips a "Cr24" v2 or v3 header and returns the payload (pointing into data) with...
- `zr_find` (function) `include/zip_read.h:40` `long zr_find(const zr_archive *a, const char *name);` -- The ZIP inside a Chrome package: skips a "Cr24" v2 or v3 header and returns the payload (pointing into data) with...
- `out` (function) `include/zip_read.h:43` `* most cap and everything checks out (method, sizes, CRC-32, local header). NULL otherwise. */ uint8_t...`
- `zr_free` (function) `include/zip_read.h:47` `void zr_free(zr_archive *a);` -- Extracts entry i (malloc'd, NUL-terminated; *len its size) when its uncompressed size is at * most cap and...

## include/zoom.h
Imported by: `gui/bui_window.h`, `src/prefs.c`, `src/zoom.c`, `tests/test_prefs.c`, `tests/test_zoom.c`
- `zm_clamp` (function) `include/zoom.h:26` `int zm_clamp(int pct);` -- stops (50..300) so Ctrl + / Ctrl - land on predictable values, like a mainstream browser.
- `zm_zoom_in` (function) `include/zoom.h:29` `int zm_zoom_in(int pct);` -- never escape the bounds.
- `zm_zoom_out` (function) `include/zoom.h:32` `int zm_zoom_out(int pct);` -- only calls these.
- `zm_reset` (function) `include/zoom.h:35` `int zm_reset(void);` -- #define ZM_MIN_PCT     50 #define ZM_MAX_PCT     300 #define ZM_DEFAULT_PCT 100 /* Clamp pct to [ZM_MIN_PCT...
- `zm_scale` (function) `include/zoom.h:38` `double zm_scale(int pct);` -- /* Clamp pct to [ZM_MIN_PCT, ZM_MAX_PCT]. int zm_clamp(int pct); /* Smallest ladder stop strictly greater than...
- `zm_apply` (function) `include/zoom.h:42` `double zm_apply(double base_px, int pct);` -- base_px * zm_scale(pct), floored to 1.0 when base_px > 0 so a font can never * scale away to nothing. base_px <= 0...

## src/about_page.c
Depends on: `include/about_page.h`
- `lower` (function) `src/about_page.c:26` `static char lower(char c)`
- `match_ci` (function) `src/about_page.c:30` `static size_t match_ci(const char *s, const char *lit)` -- Length of the case-insensitive match of the literal lit at s, or 0 when s does not * start with it.
- `ab_classify` (function) `src/about_page.c:37` `ab_page ab_classify(const char *url, const char **query)`
- `ab_query_len` (function) `src/about_page.c:54` `unsigned long ab_query_len(const char *query)`
- `ab_canonical` (function) `src/about_page.c:61` `const char *ab_canonical(ab_page p)`

## src/anchor.c
Depends on: `include/anchor.h`
- `hex_val` (function) `src/anchor.c:8` `static int hex_val(int c)`
- `anc_percent_decode` (function) `src/anchor.c:15` `size_t anc_percent_decode(const char *in, char *out, size_t cap)`
- `first_named_a` (function) `src/anchor.c:35` `static dom_node_id first_named_a(const dom_index *idx, const char *name)` -- unsigned char b = (unsigned char)in[i]; if (b == '%') { int hi = hex_val((unsigned char)in[i + 1]); int lo = (hi >=...
- `potential_indicated` (function) `src/anchor.c:54` `static dom_node_id potential_indicated(const dom_index *idx, const char *s)` -- size_t n = dom_get_by_tag(idx, "a", ids, total); if (n > total) n = total; dom_node_id best = DOM_NODE_NONE; for...
- `is_top` (function) `src/anchor.c:59` `static int is_top(const char *s)`
- `anc_resolve` (function) `src/anchor.c:63` `anc_kind anc_resolve(const dom_index *idx, const char *fragment, dom_node_id *out)`
- `next_preorder` (function) `src/anchor.c:81` `static dom_node_id next_preorder(const dom_index *idx, dom_node_id cur, dom_node_id root,
       ...` -- if (len == 0) return ANC_TOP; dom_node_id t = potential_indicated(idx, fragment); if (t != DOM_NODE_NONE) { *out =...
- `anc_collect` (function) `src/anchor.c:93` `size_t anc_collect(const dom_index *idx, dom_node_id target, dom_node_id *out, size_t cap,
      ...`
- `anc_target_box` (function) `src/anchor.c:110` `int anc_target_box(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub,
              ...`
- `anc_target_top` (function) `src/anchor.c:134` `int anc_target_top(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub,
              ...`
- `anc_scroll_for` (function) `src/anchor.c:142` `double anc_scroll_for(double top, double max_scroll)`

## src/anti_fp.c
Depends on: `include/anti_fp.h`
- `fp_coarsen_time_ms` (function) `src/anti_fp.c:17` `uint64_t fp_coarsen_time_ms(uint64_t raw_ms)`
- `fp_user_agent` (function) `src/anti_fp.c:23` `const char *fp_user_agent(void)`
- `fp_accept_language` (function) `src/anti_fp.c:27` `const char *fp_accept_language(void)`
- `fp_accept_language_header` (function) `src/anti_fp.c:31` `const char *fp_accept_language_header(void)`
- `fp_timezone` (function) `src/anti_fp.c:35` `const char *fp_timezone(void)`
- `fp_platform` (function) `src/anti_fp.c:39` `const char *fp_platform(void)`
- `fp_vendor` (function) `src/anti_fp.c:43` `const char *fp_vendor(void)`
- `fp_hardware_concurrency` (function) `src/anti_fp.c:47` `int fp_hardware_concurrency(void)`
- `fp_device_memory_gb` (function) `src/anti_fp.c:51` `int fp_device_memory_gb(void)`
- `fp_app_version` (function) `src/anti_fp.c:57` `const char *fp_app_version(void)`
- `fp_app_code_name` (function) `src/anti_fp.c:61` `const char *fp_app_code_name(void)`
- `fp_product` (function) `src/anti_fp.c:65` `const char *fp_product(void)`
- `fp_app_name` (function) `src/anti_fp.c:69` `const char *fp_app_name(void)`
- `fp_product_sub` (function) `src/anti_fp.c:73` `const char *fp_product_sub(void)`
- `fp_oscpu` (function) `src/anti_fp.c:77` `const char *fp_oscpu(void)`
- `fp_build_id` (function) `src/anti_fp.c:81` `const char *fp_build_id(void)`
- `fp_max_touch_points` (function) `src/anti_fp.c:85` `int fp_max_touch_points(void)`
- `fp_on_line` (function) `src/anti_fp.c:89` `int fp_on_line(void)`
- `fp_cookie_enabled` (function) `src/anti_fp.c:93` `int fp_cookie_enabled(void)`
- `fp_bucket_screen` (function) `src/anti_fp.c:99` `void fp_bucket_screen(int w, int h, int *out_w, int *out_h)`
- `splitmix64` (function) `src/anti_fp.c:121` `static uint64_t splitmix64(uint64_t *state)`
- `fp_perturb` (function) `src/anti_fp.c:128` `void fp_perturb(uint8_t *buf, size_t len, uint64_t session_key)`
- `fp_origin_key` (function) `src/anti_fp.c:139` `uint64_t fp_origin_key(uint64_t session_key, const char *registrable_domain)`

## src/app_menu.c
Depends on: `include/app_menu.h`
- `am_count` (function) `src/app_menu.c:35` `int am_count(void)`
- `am_item_at` (function) `src/app_menu.c:37` `const am_item *am_item_at(int row)`
- `am_row_of` (function) `src/app_menu.c:41` `int am_row_of(am_action a)`
- `finite_or_zero` (function) `src/app_menu.c:47` `static double finite_or_zero(double v)`
- `natural_h` (function) `src/app_menu.c:49` `static double natural_h(am_action a)`
- `am_compute` (function) `src/app_menu.c:55` `void am_compute(double right, double top, double max_h, am_layout *out)`
- `inside` (function) `src/app_menu.c:106` `static int inside(am_rect r, double x, double y)`
- `am_hit` (function) `src/app_menu.c:110` `int am_hit(const am_layout *l, double x, double y, am_part *part)`
- `am_step` (function) `src/app_menu.c:131` `int am_step(int row, int dir)`

## src/audio_sink.c
Depends on: `include/audio_sink.h`
- `aus_init` (function) `src/audio_sink.c:18` `void aus_init(aus_sink *s, int pipe_bytes)`
- `aus_stop` (function) `src/audio_sink.c:25` `void aus_stop(aus_sink *s)`
- `exec_player` (function) `src/audio_sink.c:41` `static void exec_player(int idx, int rate, int ch)` -- SIGKILL + blocking reap: a raw PCM player holds no state, and it MUST have released the * device before a respawn...
- `spawn` (function) `src/audio_sink.c:55` `static void spawn(aus_sink *s, int rate, int ch, uint64_t now_ms)`
- `aus_play` (function) `src/audio_sink.c:82` `void aus_play(aus_sink *s, const uint8_t *pcm, size_t len, int rate, int ch, uint64_t now_ms)`

## src/block_flow.c
Depends on: `include/block_flow.h`
- `finite_or_zero` (function) `src/block_flow.c:11` `static double finite_or_zero(double v)` -- A margin the caller could not compute (NaN from a hostile calc(), an infinity from an overflowing unit conversion)...
- `bf_collapse_n` (function) `src/block_flow.c:15` `double bf_collapse_n(const double *m, size_t n)`
- `bf_collapse` (function) `src/block_flow.c:30` `double bf_collapse(double a, double b)`
- `bf_margins_adjoin` (function) `src/block_flow.c:35` `int bf_margins_adjoin(double border_px, double padding_px)`

## src/box_blur.c
Depends on: `include/box_blur.h`
- `bb_box_sizes` (function) `src/box_blur.c:8` `int bb_box_sizes(double sigma, int sizes[3])`
- `variance` (function) `src/box_blur.c:11` `* width w has variance (w^2 - 1) / 12): the ideal common width, rounded down * to an odd wl and up to wu = wl + 2...`
- `box_recip` (function) `src/box_blur.c:32` `static uint64_t box_recip(int bw)` -- floor((sum + bw/2) / bw) without a division: m = floor(2^32 / bw) + 1 makes (n * m) >> 32 exact for every n < 2^32 /...
- `box_avg` (function) `src/box_blur.c:33` `static unsigned char box_avg(long sum, int bw, uint64_t m)`
- `box_line` (function) `src/box_blur.c:39` `static void box_line(unsigned char *p, int n, int step, int bw, unsigned char *tmp)` -- One box pass of odd width bw over n samples spaced `step` apart, through tmp * (n bytes).
- `box_cols` (function) `src/box_blur.c:56` `static void box_cols(unsigned char *buf, int w, int h, int stride, int bw,
                     u...` -- One box pass of odd width bw down every column at once: the same running sums as box_line with step = stride, but...
- `bb_blur_a8` (function) `src/box_blur.c:82` `int bb_blur_a8(unsigned char *buf, int w, int h, int stride, double sigma)`
- `bb_ink_rect` (function) `src/box_blur.c:102` `int bb_ink_rect(const unsigned char *argb, int w, int h, int stride, double sigma, int rect[4])`

## src/box_hit.c
Depends on: `include/box_hit.h`
- `contains` (function) `src/box_hit.c:8` `static int contains(const bh_rect *b, double px, double py)`
- `inside` (function) `src/box_hit.c:16` `static int inside(int box, int anc, const int *parent, size_t nparent)` -- box_hit -- the element under the pointer when no text is (spec/box_hit.md).
- `smallest` (function) `src/box_hit.c:25` `static const bh_rect *smallest(const bh_rect *r, size_t n, double px, double py,
                ...` -- return 0; return px >= b->x && py >= b->y && px < b->x + b->w && py < b->y + b->h; } /* 1 when `box` is strictly...
- `bh_pick_tree` (function) `src/box_hit.c:40` `dom_node_id bh_pick_tree(const bh_rect *r, size_t n, double px, double py,
                      ...`
- `bh_pick` (function) `src/box_hit.c:52` `dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py)`

## src/box_style.c
Depends on: `include/box_style.h`
- `is_ws` (function) `src/box_style.c:31` `static int is_ws(char c)`
- `copy_lower_trim` (function) `src/box_style.c:37` `static int copy_lower_trim(const char *in, char *out, size_t out_size)` -- Copies in into out, trimming ASCII whitespace and lowercasing.
- `name_cmp` (function) `src/box_style.c:50` `static int name_cmp(const void *key, const void *elem)` -- Both row structs start with `const char *name`, so a pointer to a row is also a * pointer to its name field: one...
- `bx_default_for_tag` (function) `src/box_style.c:163` `bx_box bx_default_for_tag(const char *tag)`
- `bx_table_role_of` (function) `src/box_style.c:171` `bx_table_role bx_table_role_of(const char *tag, css_display display)`
- `bx_ua_of_tag` (function) `src/box_style.c:210` `bx_ua_tag bx_ua_of_tag(const char *tag)`
- `bx_default_for_ua` (function) `src/box_style.c:219` `bx_box bx_default_for_ua(bx_ua_tag id)`
- `bx_block_ua_box` (function) `src/box_style.c:225` `bx_box bx_block_ua_box(int heading_level, int in_list, bx_ua_tag ua)`
- `bx_parse_display` (function) `src/box_style.c:261` `bx_status bx_parse_display(const char *token, bx_display *out)`
- `bx_inset_used` (function) `src/box_style.c:273` `static double bx_inset_used(double v)` -- A negative inset is a negative margin and real (CSS 2.1 10.3.3: the gutters of every grid row); * only what is not a...
- `bx_place` (function) `src/box_style.c:277` `bx_hplace bx_place(double inset_l, double inset_r, double width_cap, int center,
                ...`
- `bx_width_cap` (function) `src/box_style.c:294` `double bx_width_cap(int w_px, int w_pct, double avail_w)`
- `take` (function) `src/box_style.c:301` `* caller has to take (Sizing 3 section 5.1), so to a resolver that only sums a * px and a percentage half they read...`
- `bx_width_cap2` (function) `src/box_style.c:319` `double bx_width_cap2(int w_px, int w_pct, int mw_px, int mw_pct, double avail_w)`
- `bx_replaced_box` (function) `src/box_style.c:327` `int bx_replaced_box(int w_px, int w_pct, int aspect_num, int aspect_den,
                    doub...`
- `bx_border_box_h` (function) `src/box_style.c:341` `double bx_border_box_h(double declared_h, int border_box,
                       double pad_t, do...`
- `bx_pct_block_size` (function) `src/box_style.c:352` `double bx_pct_block_size(int px_val, int pct_pm, double cb_h)`
- `bx_definite_content_h` (function) `src/box_style.c:358` `double bx_definite_content_h(double h, double min_h, double max_h,
                             i...`
- `bx_content_clipped` (function) `src/box_style.c:367` `int bx_content_clipped(int overflow_x, int overflow_y)`
- `rel_auto` (function) `src/box_style.c:373` `static int rel_auto(int px, int pct, double basis)`
- `bx_rel_shift` (function) `src/box_style.c:378` `double bx_rel_shift(int start_px, int start_pct, int end_px, int end_pct, double basis)`
- `bx_lp_px` (function) `src/box_style.c:384` `double bx_lp_px(int px_val, int pct_pm, double basis)`
- `bx_content_cap` (function) `src/box_style.c:395` `double bx_content_cap(double width_cap, int border_box,
                      double pad_l, doubl...`
- `bx_flex_min_clamp` (function) `src/box_style.c:406` `double bx_flex_min_clamp(double outer_basis, double min_w, int border_box,
                      ...`
- `bx_border_span` (function) `src/box_style.c:413` `double bx_border_span(double width_cap, int border_box,
                      double pad_l, doubl...`
- `bg_size_component` (function) `src/box_style.c:425` `static double bg_size_component(int px_val, int pct_pm, double area)` -- One background-size component in px, or -1 when it is `auto` (Backgrounds 3 section 3.9).
- `bx_background_layer` (function) `src/box_style.c:432` `int bx_background_layer(const bx_bg_layer *in, double *out_w, double *out_h,
                    ...`
- `bx_display_name` (function) `src/box_style.c:471` `const char *bx_display_name(bx_display d)`
- `bx_flex_max_clamp` (function) `src/box_style.c:484` `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box,
                     ...`
- `bx_place_ex` (function) `src/box_style.c:491` `bx_hplace bx_place_ex(double inset_l, double inset_r, double width_cap, int center,
             ...`
- `bx_line_height_px` (function) `src/box_style.c:501` `double bx_line_height_px(int line_scale, double font_px)`

## src/box_tree.c
Depends on: `include/box_style.h`, `include/box_tree.h`, `include/compositor.h`, `include/css.h`
- `layout_block` (function) `src/box_tree.c:40` `static bt_status layout_block(bt_node *node, bt_node *const *kids, size_t nk,
                   ...` -- Block container: stack non-none children vertically, collapsing each child's top * margin with the previous child's...
- `height` (function) `src/box_tree.c:77` `* exactly that height (Flexbox 9.4 step 15).
 *
 * wrap_reverse (node->wrap_reverse): when node->...`
- `hypothetical_main` (function) `src/box_tree.c:98` `static double hypothetical_main(const bt_node *n)` -- static fx_status apply_auto_margins(bt_node *const *kids, size_t ln, double cw, double gap, fx_result *res) {...
- `pack_lines` (function) `src/box_tree.c:103` `static void pack_lines(int align_content, double free_h, size_t n, double *line_h,
              ...` -- al[k] = (kids[k]->mauto & BT_MAUTO_LEFT) != 0; ar[k] = (kids[k]->mauto & BT_MAUTO_RIGHT) != 0; any |= al[k] | ar[k]...
- `layout_flex_ltr` (function) `src/box_tree.c:118` `static bt_status layout_flex_ltr(bt_node *node, bt_node *const *kids, size_t nk,
                ...`
- `swap_auto_margins` (function) `src/box_tree.c:199` `static void swap_auto_margins(bt_node *const *kids, size_t nk)`
- `layout_flex` (function) `src/box_tree.c:207` `static bt_status layout_flex(bt_node *node, bt_node *const *kids, size_t nk,
                    ...` -- at += line_h[L] + rgap + between; } node->h = pt + total + pb; return BT_OK; } static void swap_auto_margins(bt_node...
- `layout_grid` (function) `src/box_tree.c:280` `static bt_status layout_grid(bt_node *node, bt_node *const *kids, size_t nk,
                    ...`
- `sized` (function) `src/box_tree.c:350` `* the tracks are sized (CSS Grid 1 11.5, items spanning several tracks come * last);`
- `layout_node` (function) `src/box_tree.c:420` `static bt_status layout_node(bt_node *node, double avail_w, unsigned depth)`
- `bt_layout` (function) `src/box_tree.c:465` `bt_status bt_layout(bt_node *root, double avail_w)`
- `tree_order` (function) `src/box_tree.c:507` `static void tree_order(const pv_box_def *boxes, size_t nbox, size_t *order)` -- The box tree's depth-first order: order[i] is the rank of box i, children in index order, roots (parent_id == -1)...
- `find_positioned_ancestor` (function) `src/box_tree.c:537` `static int find_positioned_ancestor(const pv_box_def *boxes, size_t nbox,
                       ...` -- Walk the parent_id chain from `start` to find the nearest ancestor with position != STATIC.
- `resolve_inset` (function) `src/box_tree.c:557` `static double resolve_inset(int v, int pct_pm, double basis)` -- Resolves an inset <length-percentage>: PV_LEN_UNSET or BT_LEN_AUTO with no percentage half → 0 (anchor at the...
- `inset_unset` (function) `src/box_tree.c:566` `static int inset_unset(int v, int pct_pm)` -- Stage 2b: an inset axis the author left undeclared (UNSET) or `auto`.
- `bt_containing_block` (function) `src/box_tree.c:570` `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i,
                        ...`
- `block` (function) `src/box_tree.c:581` `* true block (same flow neighbourhood), strictly better than zeros. NULL
     * placed keeps lega...`
- `bt_resolve_positioning` (function) `src/box_tree.c:600` `bt_status bt_resolve_positioning(const pv_box_def *boxes, size_t nbox,
                          ...`
- `box_has_transform` (function) `src/box_tree.c:629` `static int box_has_transform(const pv_box_def *b)` -- their own (layer, z, tree order) inside it.
- `sc_forms` (function) `src/box_tree.c:636` `static int sc_forms(const pv_box_def *b)`
- `sc_chain_compare` (function) `src/box_tree.c:646` `static int sc_chain_compare(const sc_chain *a, const sc_chain *b, const cx_item *by_ref)`
- `nest_in_contexts` (function) `src/box_tree.c:655` `static void nest_in_contexts(const pv_box_def *boxes, size_t nbox, const bt_positioned *tmp,
    ...`
- `bt_abs_auto_shift` (function) `src/box_tree.c:723` `double bt_abs_auto_shift(double avail, double size, int horizontal)`
- `bt_position_of` (function) `src/box_tree.c:730` `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i,
                   const doubl...` -- Where box i goes once it is out of (or offset in) the flow: its border-box origin.
- `bt_resolve_positioning_ex` (function) `src/box_tree.c:797` `bt_status bt_resolve_positioning_ex(const pv_box_def *boxes, size_t nbox,
                       ...`
- `oof_walk` (function) `src/box_tree.c:879` `static int oof_walk(const pv_box_def *boxes, size_t nbox, int bid, int nearest)` -- Shared walk for the Stage 2d classifiers: nearest==1 stops at the first * ABSOLUTE/FIXED box, nearest==0 remembers...
- `bt_oof_anchor` (function) `src/box_tree.c:896` `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid)`
- `bt_oof_root` (function) `src/box_tree.c:900` `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid)`
- `box_captures_fixed` (function) `src/box_tree.c:906` `static int box_captures_fixed(const pv_box_def *b)` -- A transform, a translate percentage or any filter makes a box the containing block of * its fixed descendants.
- `bt_fixed_pinned` (function) `src/box_tree.c:914` `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid)`
- `bt_box_hidden` (function) `src/box_tree.c:931` `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid)`
- `bt_in_subtree` (function) `src/box_tree.c:944` `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid)`
- `bt_oof_avail` (function) `src/box_tree.c:955` `double bt_oof_avail(int a, int a_pct, int b, int b_pct, double cb, int *both)`
- `bt_defer_roots` (function) `src/box_tree.c:963` `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox,
                      const bt_positi...`

## src/browser.c
Depends on: `include/about_page.h`, `include/browser.h`, `include/url.h`, `include/utf8_step.h`, `include/util.h`
- `free_page` (function) `src/browser.c:20` `static void free_page(browser_state *bs)`
- `clear_status` (function) `src/browser.c:30` `static void clear_status(browser_state *bs)` -- #include <stdlib.h> #include <math.h> #include <string.h> static void free_page(browser_state *bs) { if (bs == NULL)...
- `free_history` (function) `src/browser.c:35` `static void free_history(browser_state *bs)`
- `free_stash` (function) `src/browser.c:51` `static void free_stash(browser_state *bs)`
- `free_pending` (function) `src/browser.c:63` `static void free_pending(browser_state *bs)` -- enum { PENDING_NONE = 0, PENDING_NEW = 1, PENDING_MOVE = 2 }; static void free_stash(browser_state *bs) { for...
- `begin_pending` (function) `src/browser.c:76` `static void begin_pending(browser_state *bs, int kind)` -- Opens a pending navigation of kind: the committed position and page are saved * (the page moves, it is not copied)...
- `free_exceptions` (function) `src/browser.c:87` `static void free_exceptions(browser_state *bs)`
- `is_https_url` (function) `src/browser.c:96` `static int is_https_url(const char *s)`
- `is_local_path` (function) `src/browser.c:100` `static int is_local_path(const char *s)`
- `url_is_allowed` (function) `src/browser.c:105` `static int url_is_allowed(const char *url)`
- `xstrdup` (function) `src/browser.c:120` `static char *xstrdup(const char *s)`
- `cp1252_to_ucs` (function) `src/browser.c:134` `static unsigned int cp1252_to_ucs(unsigned char c)` -- Unicode scalar for a Windows-1252 byte (only meaningful for c >= 0x80).
- `utf8_encode` (function) `src/browser.c:148` `static size_t utf8_encode(unsigned int cp, char *out)` -- Encodes a BMP scalar (<= 0xFFFF) as UTF-8 into out (up to 3 bytes); returns the * byte count written.
- `browser_init` (function) `src/browser.c:202` `browser_status browser_init(browser_state *bs)`
- `browser_free` (function) `src/browser.c:213` `void browser_free(browser_state *bs)`
- `browser_set_url_bar` (function) `src/browser.c:225` `browser_status browser_set_url_bar(browser_state *bs, const char *url)`
- `browser_commit_url_bar` (function) `src/browser.c:237` `browser_status browser_commit_url_bar(browser_state *bs)`
- `browser_navigate` (function) `src/browser.c:293` `browser_status browser_navigate(browser_state *bs, const char *url)`
- `browser_push_state` (function) `src/browser.c:325` `browser_status browser_push_state(browser_state *bs, const char *url)`
- `browser_replace_state` (function) `src/browser.c:333` `browser_status browser_replace_state(browser_state *bs, const char *url)`
- `browser_set_entry_scroll` (function) `src/browser.c:346` `void browser_set_entry_scroll(browser_state *bs, double scroll)`
- `browser_entry_scroll` (function) `src/browser.c:351` `double browser_entry_scroll(const browser_state *bs)`
- `browser_entry_doc` (function) `src/browser.c:356` `int browser_entry_doc(const browser_state *bs, size_t pos)`
- `browser_doc_index` (function) `src/browser.c:361` `int browser_doc_index(const browser_state *bs)`
- `browser_back` (function) `src/browser.c:369` `browser_status browser_back(browser_state *bs)`
- `browser_forward` (function) `src/browser.c:382` `browser_status browser_forward(browser_state *bs)`
- `browser_can_back` (function) `src/browser.c:395` `int browser_can_back(const browser_state *bs)`
- `browser_can_forward` (function) `src/browser.c:399` `int browser_can_forward(const browser_state *bs)`
- `browser_current_url` (function) `src/browser.c:403` `const char *browser_current_url(const browser_state *bs)`
- `browser_url_bar_selection` (function) `src/browser.c:408` `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len)`
- `browser_url_bar_delete_selection` (function) `src/browser.c:419` `int browser_url_bar_delete_selection(browser_state *bs)`
- `browser_url_bar_insert` (function) `src/browser.c:429` `browser_status browser_url_bar_insert(browser_state *bs, char c)`
- `browser_url_bar_backspace` (function) `src/browser.c:444` `browser_status browser_url_bar_backspace(browser_state *bs)`
- `browser_url_bar_delete` (function) `src/browser.c:457` `browser_status browser_url_bar_delete(browser_state *bs)`
- `step_cursor` (function) `src/browser.c:468` `static void step_cursor(browser_state *bs, long delta)` -- return BROWSER_OK; } browser_status browser_url_bar_delete(browser_state *bs) { if (bs == NULL) return...
- `browser_url_bar_move_cursor` (function) `src/browser.c:475` `browser_status browser_url_bar_move_cursor(browser_state *bs, long delta)`
- `browser_url_bar_extend_cursor` (function) `src/browser.c:482` `browser_status browser_url_bar_extend_cursor(browser_state *bs, long delta)`
- `browser_url_bar_set_cursor` (function) `src/browser.c:488` `browser_status browser_url_bar_set_cursor(browser_state *bs, size_t pos, int extend)`
- `browser_url_bar_select_all` (function) `src/browser.c:496` `browser_status browser_url_bar_select_all(browser_state *bs)`
- `browser_url_bar_clear` (function) `src/browser.c:503` `browser_status browser_url_bar_clear(browser_state *bs)`
- `browser_set_page` (function) `src/browser.c:512` `browser_status browser_set_page(browser_state *bs, const char *title,
                           ...`
- `browser_set_status` (function) `src/browser.c:534` `browser_status browser_set_status(browser_state *bs, const char *msg, uint64_t now_ms)`
- `browser_status_text` (function) `src/browser.c:548` `const char *browser_status_text(const browser_state *bs, uint64_t now_ms)`
- `host_equal` (function) `src/browser.c:556` `static int host_equal(const char *a, const char *b)`
- `browser_is_exception` (function) `src/browser.c:567` `int browser_is_exception(const browser_state *bs, const char *host)`
- `browser_add_exception` (function) `src/browser.c:575` `browser_status browser_add_exception(browser_state *bs, const char *host)`
- `browser_closed_push` (function) `src/browser.c:593` `browser_status browser_closed_push(browser_closed *c, const char *url)`
- `browser_closed_pop` (function) `src/browser.c:608` `int browser_closed_pop(browser_closed *c, char *out, size_t cap)`
- `browser_commit_pending` (function) `src/browser.c:620` `void browser_commit_pending(browser_state *bs)`
- `browser_abort_pending` (function) `src/browser.c:625` `int browser_abort_pending(browser_state *bs)`
- `browser_has_pending` (function) `src/browser.c:655` `int browser_has_pending(const browser_state *bs)`

## src/cached_fetch.c
Depends on: `include/cached_fetch.h`
- `trace` (function) `src/cached_fetch.c:18` `static void trace(const char *what, const char *url)` -- fetcher, and so the same policy, as an uncached request.  #define _POSIX_C_SOURCE 200809L #include "cached_fetch.h"...
- `cf_set_store` (function) `src/cached_fetch.c:22` `void cf_set_store(hc_store *store)`
- `cf_store` (function) `src/cached_fetch.c:23` `hc_store *cf_store(void)`
- `cacheable_request` (function) `src/cached_fetch.c:26` `static int cacheable_request(const sf_config *cfg, const char *url)` -- #include <stdlib.h> #include <string.h> static hc_store *g_store; /* FREEDOM_TRACE_FETCH=1: one line per cache...
- `copy_val` (function) `src/cached_fetch.c:33` `static void copy_val(char *dst, size_t cap, const char *src)`
- `meta_from_response` (function) `src/cached_fetch.c:40` `static void meta_from_response(hc_meta *m, const sf_response *r, const char *url, time_t now)`
- `response_from_cache` (function) `src/cached_fetch.c:53` `static int response_from_cache(sf_response *out, const hc_meta *m, uint8_t *body, size_t len)` -- static void meta_from_response(hc_meta *m, const sf_response *r, const char *url, time_t now) { memset(m, 0, sizeof...
- `remember` (function) `src/cached_fetch.c:77` `static void remember(hc_store *store, const char *partition, const char *url,
                   ...`
- `cf_get_with` (function) `src/cached_fetch.c:85` `sf_status cf_get_with(hc_store *store, cf_fetch_fn fetch, const char *partition, const char *url,...`
- `cf_get` (function) `src/cached_fetch.c:133` `sf_status cf_get(const char *partition, const char *url, sf_config *cfg, sf_response *out,
      ...`
- `redirect_load` (function) `src/cached_fetch.c:140` `static int redirect_load(void *ctx, const char *from, time_t now, char *out, size_t cap)` -- } trace("miss", url); sf_status st = fetch(url, cfg, out, downgraded, allowlisted); if (st == SF_OK) remember(store...
- `redirect_save` (function) `src/cached_fetch.c:144` `static void redirect_save(void *ctx, const char *from, const char *to, time_t now)`
- `cf_attach_redirect_memory` (function) `src/cached_fetch.c:148` `void cf_attach_redirect_memory(hc_store *store)`


Next: [API_p11.md](API_p11.md)
