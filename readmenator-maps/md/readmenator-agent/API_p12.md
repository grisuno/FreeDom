# API (page 12 of 26)
Previous: [API_p11.md](API_p11.md)

## include/textfield.h
Imported by: `fuzz/fuzz_textfield.c`, `gui/bui_window.h`, `src/textfield.c`, `tests/test_textfield.c`
- `tf_init` (function) `include/textfield.h:40` `void tf_init(tf_field *f);` -- size_t             cursor;     /* byte insertion position, 0..len size_t             anchor;     /* the other end of...
- `tf_free` (function) `include/textfield.h:41` `void tf_free(tf_field *f);`
- `tf_take` (function) `include/textfield.h:42` `void tf_take(tf_field *dst, tf_field *src);`
- `tf_clear` (function) `include/textfield.h:46` `void tf_clear(tf_field *f);`
- `tf_backspace` (function) `include/textfield.h:53` `void tf_backspace(tf_field *f);` -- /* Every function is NULL-safe. tf_init is for a field that owns nothing yet. void tf_init(tf_field *f); void...
- `tf_delete` (function) `include/textfield.h:54` `void tf_delete(tf_field *f);`
- `tf_move` (function) `include/textfield.h:57` `void tf_move(tf_field *f, long delta);` -- /* Replaces the whole content: caret at the end, no history. tf_status tf_set(tf_field *f, const char *s); void...
- `tf_step` (function) `include/textfield.h:58` `void tf_step(tf_field *f, long delta, int extend);`
- `tf_word` (function) `include/textfield.h:59` `void tf_word(tf_field *f, int dir, int extend);`
- `tf_edge` (function) `include/textfield.h:60` `void tf_edge(tf_field *f, int dir, int extend);`
- `tf_to` (function) `include/textfield.h:61` `void tf_to(tf_field *f, size_t pos, int extend);` -- /* Over the selection, or at the caret: one byte as it is, or pasted text (spec 2). tf_status tf_insert(tf_field *f...
- `tf_home` (function) `include/textfield.h:62` `void tf_home(tf_field *f);` -- /* Over the selection, or at the caret: one byte as it is, or pasted text (spec 2). tf_status tf_insert(tf_field *f...
- `tf_end` (function) `include/textfield.h:63` `void tf_end(tf_field *f);` -- tf_status tf_insert(tf_field *f, char c); tf_status tf_insert_text(tf_field *f, const char *s, size_t n); /* Deletes...
- `tf_select_all` (function) `include/textfield.h:64` `void tf_select_all(tf_field *f);`
- `tf_pick_word` (function) `include/textfield.h:65` `void tf_pick_word(tf_field *f, size_t pos);`
- `tf_selection` (function) `include/textfield.h:68` `int tf_selection(const tf_field *f, size_t *a, size_t *b);` -- void tf_delete(tf_field *f); /* The caret.
- `tf_undo` (function) `include/textfield.h:71` `int tf_undo(tf_field *f);` -- void tf_move(tf_field *f, long delta); void tf_step(tf_field *f, long delta, int extend); void tf_word(tf_field *f...
- `tf_redo` (function) `include/textfield.h:72` `int tf_redo(tf_field *f);`
- `tf_text` (function) `include/textfield.h:74` `const char *tf_text(const tf_field *f);`
- `tf_len` (function) `include/textfield.h:75` `size_t tf_len(const tf_field *f);` -- void tf_to(tf_field *f, size_t pos, int extend);         /* moved back to a character's start void tf_home(tf_field...
- `tf_cursor` (function) `include/textfield.h:76` `size_t tf_cursor(const tf_field *f);`

## include/tls_impersonate.h
Imported by: `fuzz/fuzz_tls_impersonate.c`, `gui/bui_window.h`, `src/freedom.c`, `src/tls_impersonate.c`, `tests/test_tls_impersonate.c`
- `path` (function) `include/tls_impersonate.h:26` `* Zero Knowledge path (PQ-hybrid, VERIFYPEER). * * 2. ti_encode_x / ti_decode_x — the length-prefixed, fail-closed...`
- `chain` (function) `include/tls_impersonate.h:32` `* * The response carries the peer certificate chain (DER) and the negotiated group so * the TRUSTED PARENT...`
- `ti_should_impersonate` (function) `include/tls_impersonate.h:56` `int ti_should_impersonate(int host_in_allowlist, int host_js_enabled, int user_opt_in);` -- The double opt-in + user-flag gate (pure).
- `success` (function) `include/tls_impersonate.h:97` `* ti_decode_* returns 0 on success (out fully populated), <0 on any malformed, * truncated or over-cap input (out...`
- `ti_decode_req` (function) `include/tls_impersonate.h:101` `int ti_decode_req(const uint8_t *in, size_t len, ti_req *out);`
- `ti_req_free` (function) `include/tls_impersonate.h:102` `void ti_req_free(ti_req *r);`
- `ti_encode_resp` (function) `include/tls_impersonate.h:104` `size_t ti_encode_resp(const ti_resp *r, uint8_t *out, size_t out_cap);`
- `ti_decode_resp` (function) `include/tls_impersonate.h:105` `int ti_decode_resp(const uint8_t *in, size_t len, ti_resp *out);`
- `ti_resp_free` (function) `include/tls_impersonate.h:106` `void ti_resp_free(ti_resp *r);`

## include/ui.h
Depends on: `include/prefs.h`
Imported by: `gui/bui_window.h`, `gui/freedom_view.c`, `gui/ui_render.c`, `src/freedom.c`, `src/ui_layout.c`, `tests/test_ui.c`
- `space` (function) `include/ui.h:44` `* Breaks at the last fitting space (the break space is consumed), hard-breaks * words longer than max_cols, and...`
- `ui_layout_free` (function) `include/ui.h:52` `void ui_layout_free(ui_layout *lay);` -- Word-wraps text into lines of at most max_cols columns (monospace model).
- `ui_clamp_scroll` (function) `include/ui.h:55` `size_t ui_clamp_scroll(size_t desired, size_t total_lines, size_t viewport_lines);` -- Word-wraps text into lines of at most max_cols columns (monospace model).
- `shortcut` (function) `include/ui.h:71` `* from a keyboard shortcut (Ctrl+Shift+E only relaxes a weak-but-valid certificate). */ void...`
- `available` (function) `include/ui.h:91` `* cheapest artifact to inspect a render where no display is available (CI, an AI * agent): export, then read the PNG...`
- `out` (function) `include/ui.h:103` `* ui_render_png does and fills *out (jg_init'ed by the caller) with one rect per * element in document coordinates...`
- `placeholders` (function) `include/ui.h:113` `* above always draw image placeholders (no worker to decode hostile bytes);`
- `disk` (function) `include/ui.h:118` `* images are read from disk (confined to the document directory by render_doc). * top_url is the page origin (https...`
- `images` (function) `include/ui.h:120` `* fetcher loads no images (placeholders, as before). Any image that fails falls back * to its placeholder...`
- `ui_render_viewport_w` (function) `include/ui.h:156` `int ui_render_viewport_w(void);` -- The fixed canvas width (px) every headless render (ui_render_png/pdf, ui_dump_layout) lays out at.
- `ui_persisted_prefs` (function) `include/ui.h:161` `int ui_persisted_prefs(prefs_state *out);` -- The GUI's persisted choices (JS mode, images/CSS toggles, reader) from the encrypted profile, so `--as-gui` shows...

## include/url.h
Imported by: `fuzz/fuzz_anchor.c`, `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_url.c`, `gui/bui_window.h`, `include/form.h`, `include/js_dom.h`, `include/js_location.h`, `src/browser.c`, `src/frame_host.c`, `src/freedom.c`, `src/js_location.c`, `src/link_nav.c`, `src/page_load.c`, `src/prefetch.c`, `src/prefs.c`, `src/render_doc.c`, `src/secure_fetch.c`, `src/tab_internal.h`, `src/url.c`, `src/url_whatwg.c`, `src/webext_store.c`, `src/webfont_load.c`, `tests/test_js_dom.c`, `tests/test_js_event_target.c`, `tests/test_js_reflect.c`, `tests/test_tab.c`, `tests/test_url.c`
- `url_is_https` (function) `include/url.h:42` `int url_is_https(const char *s);` -- Nonzero iff s begins (case-insensitively) with "https://" and the host is * neither empty nor a leading '/'.
- `url_has_scheme` (function) `include/url.h:46` `int url_has_scheme(const char *s);` -- Nonzero iff s begins with "<scheme>:" per RFC 3986 * (ALPHA *( ALPHA / DIGIT / "+" / "-" / "." ) ":").
- `url_authority_len` (function) `include/url.h:51` `size_t url_authority_len(const char *url);` -- Length of "https://host[:port]" within a validated absolute https URL: the index of the first '/', '?' or '#' after...
- `url_search_endpoint` (function) `include/url.h:117` `const char *url_search_endpoint(url_search_engine e);` -- URL_SE_BRAVE, URL_SE_STARTPAGE, URL_SE_GOOGLE, URL_SE_COUNT } url_search_engine; /* The search of text with engine...
- `url_search_engine_name` (function) `include/url.h:118` `const char *url_search_engine_name(url_search_engine e);`
- `url_search_engine_host` (function) `include/url.h:119` `const char *url_search_engine_host(url_search_engine e);`
- `URL_ERR_NOT_HTTPS` (function) `include/url.h:131` `* URL_ERR_NOT_HTTPS (out untouched);`
- `path` (function) `include/url.h:137` `* absolute path ("file:///..."). NULL => 0. */ int url_is_file(const char *s);`
- `url_file_path` (function) `include/url.h:143` `const char *url_file_path(const char *s);` -- Returns the absolute filesystem path inside a "file:///path" URL (i.e. the "/path" part), or NULL when s is not a...
- `url` (function) `include/url.h:148` `* Every field ALIASES the input url (not owned, valid while url is alive);`
- `url_split` (function) `include/url.h:176` `* it for a network or storage decision: those take url_split (https-only). */ url_status url_split_location(const...`
- `password` (function) `include/url.h:182` `* username and password (owned, must be freed) into *username_out and * *password_out, and returns URL_OK. When...`
- `url_is_extension` (function) `include/url.h:206` `int url_is_extension(const char *s);` -- moz-extension://<id>/path (spec/ext_background.md): an extension page's own package.
- `none` (function) `include/url.h:227` `* that URL has none (Fetch 4.4). 1 = redirected, 0 = the requested document, -1 = unknown or does not * fit (*out is...`

## include/url_whatwg.h
Imported by: `fuzz/fuzz_url_whatwg.c`, `src/js_url.c`, `src/url_whatwg.c`, `tests/test_url_whatwg.c`
- `setter` (function) `include/url_whatwg.h:32` `* UW_ORIGIN has no setter (UW_ERR_INVALID). */ uw_status uw_set(uw_url *u, uw_part part, const char *value, size_t...`
- `uw_free` (function) `include/url_whatwg.h:36` `void uw_free(uw_url *u);` -- Applies one setter to the URL in `u`, replacing its components.

## include/utf8_step.h
Imported by: `gui/bui_field.c`, `gui/bui_settings.c`, `src/browser.c`, `src/ext_prompt.c`, `src/settings_page.c`, `src/textfield.c`
- `u8_prev` (function) `include/utf8_step.h:21` `static inline size_t u8_prev(const char *s, size_t pos)` -- utf8_step (u8_) -- one caret step over UTF-8 text: every editable line of the browser (page fields, omnibox...
- `u8_next` (function) `include/utf8_step.h:29` `static inline size_t u8_next(const char *s, size_t len, size_t pos)` -- #define U8_MAX 4u   /* longest UTF-8 sequence static inline int u8_cont(char c) { return ((unsigned char)c & 0xC0u)...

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

## include/web_request.h
Depends on: `include/header_ops.h`
Imported by: `fuzz/fuzz_web_request.c`, `include/ext_host.h`, `src/web_request.c`, `tests/test_web_request.c`
- `wr_new` (function) `include/web_request.h:48` `wr_state *wr_new(void);`
- `wr_free` (function) `include/web_request.h:49` `void wr_free(wr_state *s);`
- `wr_set_ext` (function) `include/web_request.h:53` `int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len);` -- Declares extension ext from its manifest: webRequest, webRequestBlocking and the host * permissions.
- `wr_may_block` (function) `include/web_request.h:56` `int wr_may_block(const wr_state *s, uint16_t ext);` -- Declares extension ext from its manifest: webRequest, webRequestBlocking and the host * permissions.
- `wr_message` (function) `include/web_request.h:60` `int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len);` -- A message of ext's background.
- `wr_ext_gone` (function) `include/web_request.h:63` `void wr_ext_gone(wr_state *s, uint16_t ext);` -- A message of ext's background.
- `wr_question` (function) `include/web_request.h:67` `char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask, int *blocking...` -- The message that asks ext about r, "w\t<ask>\t{...}", malloc'd; NULL when none of its * listeners wants it (or OOM)....
- `wr_answer_id` (function) `include/web_request.h:71` `int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen);` -- The message that asks ext about r, "w\t<ask>\t{...}", malloc'd; NULL when none of its * listeners wants it (or OOM)....
- `url` (function) `include/web_request.h:74` `* goes to url (cap bytes);`
- `wr_answer_headers` (function) `include/web_request.h:81` `int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block, size_t cap);` -- What an answer's header list ({"headers":[{"name","value"}]}) changes of lines, as a header_ops block: a header it...
- `from` (function) `include/web_request.h:84` `* permissions cover where it came from (r->url) and who asked. Forgets the request either way. */ int...`
- `wr_filter_piece` (function) `include/web_request.h:88` `int wr_filter_piece(const char *data, size_t len, uint64_t *ask, int *last, const char **b64, size_t *blen);` -- 1 when ext asked for the body of request r->id (filterResponseData, "F\t<id>\t0") and its host * permissions cover...
- `wr_type_name` (function) `include/web_request.h:91` `const char *wr_type_name(int dest);` -- 1 when ext asked for the body of request r->id (filterResponseData, "F\t<id>\t0") and its host * permissions cover...

## include/web_storage.h
Imported by: `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_web_storage.c`, `gui/bui_window.h`, `src/js_dom.c`, `src/js_trusted.c`, `src/tab_internal.h`, `src/web_storage.c`, `tests/test_js_dom.c`, `tests/test_tab.c`, `tests/test_web_storage.c`
- `wst_new` (function) `include/web_storage.h:25` `wst_db *wst_new(void);` -- web_storage — in-MEMORY localStorage for trusted hosts (owner decision: nothing persists to disk).
- `wst_free` (function) `include/web_storage.h:28` `void wst_free(wst_db *db);` -- before it may touch the database.
- `wst_encode` (function) `include/web_storage.h:33` `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len);` -- Snapshot of origin's pairs ([n:u32]([klen:u32][key][vlen:u32][val])*, little-endian) into an owned *out of *len bytes.
- `wst_decode_check` (function) `include/web_storage.h:37` `int wst_decode_check(const char *blob, size_t len);` -- Pure validation of a snapshot: 0 when it is complete and well-formed (counts and * lengths fit, total <= WST_QUOTA...
- `wst_replace` (function) `include/web_storage.h:42` `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len);` -- Replaces origin's contents with the snapshot after wst_decode_check.
- `full` (function) `include/web_storage.h:45` `* validating it in full (wst_decode_check). Returns 0, or -1 when invalid (fn is then * never called). The one...`
- `wst_origin_bytes` (function) `include/web_storage.h:59` `size_t wst_origin_bytes(const wst_db *db, const char *origin);` -- Builds a snapshot from n pairs into an owned *out.

## include/web_store.h
Imported by: `fuzz/fuzz_web_store.c`, `gui/bui_addons.c`, `src/web_store.c`, `tests/test_web_store.c`
- `cws_item_id` (function) `include/web_store.h:28` `int cws_item_id(const char *url, char out[CWS_ID_LEN + 1]);` -- #include <stddef.h> #include <stdint.h> #define CWS_ID_LEN      32u #define CWS_URL_MAX     320u #define...
- `cws_crx_url` (function) `include/web_store.h:31` `int cws_crx_url(const char *id, char *out, size_t cap);` -- #define CWS_ID_LEN      32u #define CWS_URL_MAX     320u #define CWS_MAX_PROOFS  16u     /* signatures looked at in...
- `cws_crx_id` (function) `include/web_store.h:34` `int cws_crx_id(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1]);` -- typedef enum cws_status { CWS_OK = 0, CWS_ERR_FORMAT,     /* not a CRX3 package CWS_ERR_SIGNATURE   /* no valid...

## include/webcaps.h
Depends on: `include/js_policy.h`, `include/render_policy.h`
Imported by: `gui/bui_window.h`, `src/freedom.c`, `src/webcaps.c`, `tests/test_webcaps.c`
- `wc_tick_quota` (function) `include/webcaps.h:93` `int wc_tick_quota(const wc_caps *c);` -- JS timer ticks a page load may run (the window's OP_TICK budget).

## include/webcrypto.h
Imported by: `fuzz/fuzz_webcrypto.c`, `include/webcrypto_rsa.h`, `src/js_crypto.c`, `src/tab_child_ev.c`, `src/webcrypto.c`, `tests/test_webcrypto.c`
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

## include/webcrypto_rsa.h
Depends on: `include/webcrypto.h`
Imported by: `fuzz/fuzz_webcrypto.c`, `src/js_crypto.c`, `src/webcrypto.c`, `src/webcrypto_rsa.c`, `tests/test_webcrypto.c`
- `wrs_generate` (function) `include/webcrypto_rsa.h:31` `int wrs_generate(unsigned bits, unsigned e, wrs_key *priv, wrs_key *pub);` -- #define WRS_MAX_DER   (6u * WRS_MAX_MOD)    /* PKCS#8 of the largest key fits #define WRS_PARTS     8u        /* n e...
- `wrs_import` (function) `include/webcrypto_rsa.h:33` `int wrs_import(const uint8_t *der, size_t n, int priv, wrs_key *out);` -- typedef enum { WRS_OAEP = 0, WRS_PKCS1, WRS_PSS, WRS_SCHEME_COUNT } wrs_scheme; typedef struct wrs_key { int...
- `wrs_parts` (function) `include/webcrypto_rsa.h:35` `int wrs_parts(const wrs_key *k, wrs_part out[WRS_PARTS], size_t *count);` -- typedef struct wrs_key { int     priv; size_t  len; uint8_t der[WRS_MAX_DER]; } wrs_key; typedef struct wrs_part {...
- `wrs_from_parts` (function) `include/webcrypto_rsa.h:36` `int wrs_from_parts(const wrs_part *in, size_t count, wrs_key *out);`
- `wrs_encrypt` (function) `include/webcrypto_rsa.h:38` `int wrs_encrypt(const wrs_key *pub, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *in, size_t n...` -- size_t  len; uint8_t der[WRS_MAX_DER]; } wrs_key; typedef struct wrs_part { size_t n; uint8_t b[WRS_MAX_MOD]; }...
- `wrs_decrypt` (function) `include/webcrypto_rsa.h:40` `int wrs_decrypt(const wrs_key *priv, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *in, size_t n...`
- `wrs_sign` (function) `include/webcrypto_rsa.h:43` `int wrs_sign(const wrs_key *priv, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t n, uint8_t *sig...` -- /* A pair with public exponent e (3 or 65537). int wrs_generate(unsigned bits, unsigned e, wrs_key *priv, wrs_key...
- `wrs_verify` (function) `include/webcrypto_rsa.h:46` `int wrs_verify(const wrs_key *pub, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t n, const uint8_t...` -- /* A key from DER (SPKI, or PKCS#8 when priv), checked and re-encoded. int wrs_import(const uint8_t *der, size_t n...
- `wrs_prime` (function) `include/webcrypto_rsa.h:49` `void wrs_prime(void);` -- int wrs_parts(const wrs_key *k, wrs_part out[WRS_PARTS], size_t *count); int wrs_from_parts(const wrs_part *in...

## include/webext.h
Imported by: `fuzz/fuzz_ext_action.c`, `fuzz/fuzz_webext.c`, `fuzz/fuzz_zip_read.c`, `gui/bui_window.h`, `src/ext_action.c`, `src/ext_api.c`, `src/ext_host.c`, `src/ext_install.c`, `src/ext_menu.c`, `src/tab_internal.h`, `src/web_request.c`, `src/webext.c`, `src/webext_store.c`, `src/zip_read.c`, `tests/test_ext_api.c`, `tests/test_webext.c`
- `wx_manifest_free` (function) `include/webext.h:98` `void wx_manifest_free(wx_manifest *m);` -- Scripts registered at run time: a JSON array in the content_scripts shape where a js/css entry may also be...
- `wx_ext_url` (function) `include/webext.h:103` `int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap);` -- Splits moz-extension://<id>/<path>[?q][#f] (or chrome-extension://) into id and path; the id uses only the...
- `wx_ext_canonical` (function) `include/webext.h:108` `int wx_ext_canonical(const char *url, char *out, size_t cap);` -- The one spelling of an extension address: moz-extension://<id>/<path> with its query and fragment kept, where an...
- `wx_path_ok` (function) `include/webext.h:112` `int wx_path_ok(const char *rel);` -- 1 when rel is a safe relative path inside the extension: non-empty, <= 255 bytes, no NUL, * no leading '/', no '\\'...
- `wx_match_pattern` (function) `include/webext.h:116` `int wx_match_pattern(const char *pattern, const char *url);` -- 1 when url matches the match pattern (spec/webext.md section 4); a malformed pattern * matches nothing.
- `wx_glob` (function) `include/webext.h:119` `int wx_glob(const char *glob, const char *url);` -- 1 when url matches the match pattern (spec/webext.md section 4); a malformed pattern * matches nothing.
- `wx_cscript_applies` (function) `include/webext.h:123` `int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame);` -- 1 when entry cs injects into url (matches AND include_globs AND NOT excludes), and * is_frame is 0 or the entry has...
- `wx_i18n_expand` (function) `include/webext.h:128` `char *wx_i18n_expand(const char *text, const char *messages, size_t mlen);` -- Replaces every __MSG_name__ in text with the message of that name from a messages.json document (name compared ASCII...
- `wx_buf_init` (function) `include/webext.h:139` `void wx_buf_init(wx_buf *b);` -- Replaces every __MSG_name__ in text with the message of that name from a messages.json document (name compared ASCII...
- `wx_buf_add` (function) `include/webext.h:143` `int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, size_t len);` -- Appends one item. -1 (bundle unchanged) when it would exceed WX_MAX_BUNDLE/WX_MAX_ITEMS, * kind/run_at are invalid...
- `wx_buf_mark` (function) `include/webext.h:147` `size_t wx_buf_mark(const wx_buf *b, uint32_t *count);` -- Appends one item. -1 (bundle unchanged) when it would exceed WX_MAX_BUNDLE/WX_MAX_ITEMS, * kind/run_at are invalid...
- `wx_buf_rollback` (function) `include/webext.h:148` `void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count);`
- `wx_buf_take` (function) `include/webext.h:152` `uint8_t *wx_buf_take(wx_buf *b, size_t *len);` -- Finalizes the header and hands out the bytes (malloc'd; *len their size).
- `wx_buf_free` (function) `include/webext.h:154` `void wx_buf_free(wx_buf *b);`
- `wx_empty_bundle` (function) `include/webext.h:166` `uint8_t *wx_empty_bundle(size_t *len);` -- A bundle with no item: nothing runs, but the page prepares for an injection later * (js_world_prepare...
- `wx_bundle_ext_mask` (function) `include/webext.h:169` `uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n);` -- A bundle with no item: nothing runs, but the page prepares for an injection later * (js_world_prepare...
- `inconsistency` (function) `include/webext.h:172` `* inconsistency (the bundle is then ignored whole). Every JS/CSS item's ext must have a * META item with the same...`
- `page` (function) `include/webext.h:179` `* under that global of the page (js_ext.h: an identifier, taken and deleted);`
- `wx_js_world` (function) `include/webext.h:181` `char *wx_js_world(const wx_item *meta, const char *chan, size_t *len);` -- The program that turns a fresh realm (js_world_open: the page's global is its __page) into the isolated world of the...
- `wx_js_user_world` (function) `include/webext.h:185` `char *wx_js_user_world(size_t *len);` -- The program that turns a fresh realm into the world of one user script: the page's platform names * and unsafe...
- `WX_USER_GLOBAL` (function) `include/webext.h:188` `* the user world whose global is offered there as WX_USER_GLOBAL (taken and deleted). metadata: * JSON. NULL on OOM....`
- `chan` (function) `include/webext.h:194` `* channel offered as chan (taken and deleted first). json: the object of the wire message "i" *...`
- `wx_js_program_ch` (function) `include/webext.h:202` `char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, const char *chan, size_t *len);` -- The program that opens a background (WX_RUN_BG) or the extension's own page (WX_RUN_PAGE): browser/chrome as globals.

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
- `wxs_request_headers` (function) `include/webext_store.h:62` `size_t wxs_request_headers(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap);` -- Who asks for a request whose headers the extensions may change (spec/dnr.md 2b).
- `wxs_response_headers` (function) `include/webext_store.h:65` `char *wxs_response_headers(const wxs_hdr_ask *a, const char *url, const char *method, const char *lines);` -- Who asks for a request whose headers the extensions may change (spec/dnr.md 2b).
- `wxs_redirect_body` (function) `include/webext_store.h:69` `const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len);` -- The bytes of a DNR redirect target (r->ext, r->path), preloaded at startup: borrowed, NULL * when the extension does...
- `wxs_mime_of` (function) `include/webext_store.h:72` `const char *wxs_mime_of(const char *path);` -- The bytes of a DNR redirect target (r->ext, r->path), preloaded at startup: borrowed, NULL * when the extension does...
- `wxs_set_net` (function) `include/webext_store.h:79` `int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len, const char *rules, size_t rules_len);` -- Replaces extension ext's network rules at run time (spec/dnr.md 1b): the declared rulesets whose ids are in...
- `wxs_apply_api` (function) `include/webext_store.h:86` `int wxs_apply_api(wxs_store *s, const struct xa_state *api, size_t ext, const struct xa_result *res);` -- Applies what an ext_api call changed to the store: registered content scripts (later loads * carry them) and network...
- `wxs_net_rule_count` (function) `include/webext_store.h:89` `size_t wxs_net_rule_count(const wxs_store *s);` -- Applies what an ext_api call changed to the store: registered content scripts (later loads * carry them) and network...
- `wxs_free` (function) `include/webext_store.h:92` `void wxs_free(wxs_store *s);` -- Applies what an ext_api call changed to the store: registered content scripts (later loads * carry them) and network...
- `wxs_set_dynamic` (function) `include/webext_store.h:102` `int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len);` -- Replaces extension ext's run-time content scripts (scripting.registerContentScripts) with scripts, a JSON array in...
- `wxs_ext_applies` (function) `include/webext_store.h:106` `int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame);` -- 1 when extension ext injects at least one content script (manifest or registered) into a * document at url: the...
- `wxs_manifest_json` (function) `include/webext_store.h:109` `const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len);` -- 1 when extension ext injects at least one content script (manifest or registered) into a * document at url: the...
- `wxs_meta` (function) `include/webext_store.h:112` `const char *wxs_meta(const wxs_store *s, size_t ext, size_t *len);` -- 1 when extension ext injects at least one content script (manifest or registered) into a * document at url: the...
- `wxs_read` (function) `include/webext_store.h:114` `char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len);`
- `wxs_bg_path` (function) `include/webext_store.h:118` `const char *wxs_bg_path(const wxs_store *s, size_t ext);` -- The package path of extension ext's background document (background.page, or the name of the * generated one), or...
- `wxs_bg_doc` (function) `include/webext_store.h:124` `char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len);` -- The background page of extension ext: its background.page file, or a generated blank document, plus one module...
- `reach` (function) `include/webext_store.h:128` `* its own pages reach (spec/ext_background.md "Red"). */ int wxs_host_allowed(const wxs_store *s, size_t ext, const...`
- `wxs_ext_id` (function) `include/webext_store.h:132` `const char *wxs_ext_id(const wxs_store *s, size_t ext);` -- 1 when the manifest of ext names url's host among its host permissions (MV2 `permissions`, MV3 `host_permissions`)...
- `none` (function) `include/webext_store.h:135` `* when it has none (spec/ext_background.md). Free with free(). */ uint8_t *wxs_bg_bundle(const wxs_store *s, size_t...`
- `wxs_ext_index` (function) `include/webext_store.h:139` `size_t wxs_ext_index(const wxs_store *s, const char *id);` -- The bundle that runs extension ext's background (META + its scripts at WX_RUN_BG), or NULL * when it has none...
- `wxs_has_action` (function) `include/webext_store.h:142` `int wxs_has_action(const wxs_store *s, size_t ext);` -- The bundle that runs extension ext's background (META + its scripts at WX_RUN_BG), or NULL * when it has none...
- `wxs_popup` (function) `include/webext_store.h:143` `const char *wxs_popup(const wxs_store *s, size_t ext);` -- The bundle that runs extension ext's background (META + its scripts at WX_RUN_BG), or NULL * when it has none...
- `wxs_options` (function) `include/webext_store.h:144` `const char *wxs_options(const wxs_store *s, size_t ext);`
- `wxs_page_bundle` (function) `include/webext_store.h:148` `uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, int popup, size_t *len);` -- The worker bundle of one of ext's own pages: META + the API as globals at WX_RUN_PAGE. * popup: it is shown in the...
- `wxs_page_read` (function) `include/webext_store.h:153` `char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const char **mime);` -- What the parent serves to the page at page_url when it asks for url: a file of the page's OWN extension package, and...

## include/webfont.h
Imported by: `fuzz/fuzz_webfont.c`, `fuzz/fuzz_webfont_register.c`, `gui/bui_window.h`, `src/css_internal.h`, `src/freedom.c`, `src/page_load.c`, `src/page_view.c`, `src/text_shape.c`, `src/webfont.c`, `src/webfont_load.c`, `tests/test_css.c`, `tests/test_page_view.c`, `tests/test_text_shape.c`, `tests/test_webfont.c`, `tests/test_webfont_load.c`
- `here` (function) `include/webfont.h:40` `* set with the decoded bytes owned here (freed by wf_list_free);`
- `wf_scan` (function) `include/webfont.h:54` `int wf_scan(const char *css, size_t len, wf_list *out);`
- `wf_declares_face` (function) `include/webfont.h:58` `int wf_declares_face(const char *css, size_t len);` -- 1 when css names an @font-face at all: only such a sheet is worth retaining for the font pass (a * page may link...
- `wf_list_free` (function) `include/webfont.h:59` `void wf_list_free(wf_list *l);`
- `boundaries` (function) `include/webfont.h:63` `* boundaries (scan_inline accumulation, loader collection). */ void wf_ref_move(wf_ref *dst, wf_ref *src);`
- `wf_supported_format` (function) `include/webfont.h:66` `int wf_supported_format(const char *fmt);`
- `wf_name_hash` (function) `include/webfont.h:75` `static inline unsigned wf_name_hash(const char *s, size_t n)` -- FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- `wf_weight_face` (function) `include/webfont.h:89` `static inline unsigned wf_weight_face(unsigned h, int weight)` -- The face of family `h` (a wf_name_hash) at a weight that is neither of the registry's two, 400 and * 700: another...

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
Imported by: `fuzz/fuzz_zip_read.c`, `gui/bui_addons.c`, `src/ext_install.c`, `src/webext_store.c`, `src/zip_read.c`, `tests/test_zip_read.c`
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

## src/addon_api.c
Depends on: `include/addon_api.h`
- `aap_origin_ok` (function) `src/addon_api.c:8` `int aap_origin_ok(const char *url)`
- `copy_field` (function) `src/addon_api.c:14` `static int copy_field(char *out, size_t cap, const char *s, size_t n)`
- `hash_field` (function) `src/addon_api.c:21` `static int hash_field(char out[AAP_HASH_HEX + 1], const char *s, size_t n)`
- `aap_parse` (function) `src/addon_api.c:34` `int aap_parse(const char *data, size_t len, aap_req *out)`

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

## src/blur_cache.c
Depends on: `include/blur_cache.h`, `include/box_blur.h`
- `bbc_new` (function) `src/blur_cache.c:24` `bbc_cache *bbc_new(size_t byte_budget, size_t max_entries)`
- `drop` (function) `src/blur_cache.c:35` `static void drop(bbc_cache *c, bbc_entry *e)`
- `bbc_free` (function) `src/blur_cache.c:42` `void bbc_free(bbc_cache *c)`
- `same_pixels` (function) `src/blur_cache.c:49` `static int same_pixels(const bbc_entry *e, const unsigned char *px, int stride)`
- `copy_rows` (function) `src/blur_cache.c:56` `static void copy_rows(unsigned char *to, size_t to_stride, const unsigned char *from, size_t from...`
- `make_room` (function) `src/blur_cache.c:62` `static bbc_entry *make_room(bbc_cache *c, size_t need)` -- static int same_pixels(const bbc_entry *e, const unsigned char *px, int stride) { size_t row = (size_t)e->w * 4u...
- `blur_argb` (function) `src/blur_cache.c:77` `static int blur_argb(unsigned char *px, int w, int h, int stride, double sigma)` -- for (;;) { bbc_entry *free_slot = NULL, *old = NULL; for (size_t i = 0; i < c->cap; ++i) { bbc_entry *e = &c->e[i]...
- `bbc_blur` (function) `src/blur_cache.c:96` `int bbc_blur(bbc_cache *c, unsigned char *px, int w, int h, int stride, double sigma)`
- `bbc_bytes` (function) `src/blur_cache.c:121` `size_t bbc_bytes(const bbc_cache *c)`
- `bbc_hits` (function) `src/blur_cache.c:122` `size_t bbc_hits(const bbc_cache *c)`

## src/border_collapse.c
Depends on: `include/border_collapse.h`, `include/css.h`
- `style_rank` (function) `src/border_collapse.c:8` `static int style_rank(int style)`
- `bcl_winner` (function) `src/border_collapse.c:16` `bcl_side bcl_winner(bcl_side a, bcl_side b)`
- `share` (function) `src/border_collapse.c:25` `static bcl_side share(bcl_side w, int first)` -- The share of a border two cells split: the first cell (left or upper) takes the smaller half.
- `whole` (function) `src/border_collapse.c:32` `static bcl_side whole(bcl_side w)`
- `bcl_resolve` (function) `src/border_collapse.c:36` `int bcl_resolve(bcl_cell *cells, size_t n, const bcl_side *rows, int nrows, int ncols, const bcl_...`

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
- `bh_pick_rect` (function) `src/box_hit.c:40` `const bh_rect *bh_pick_rect(const bh_rect *r, size_t n, double px, double py,
                   ...`
- `bh_pick_tree` (function) `src/box_hit.c:52` `dom_node_id bh_pick_tree(const bh_rect *r, size_t n, double px, double py,
                      ...`
- `bh_pick` (function) `src/box_hit.c:58` `dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py)`


Next: [API_p13.md](API_p13.md)
