# Subsystem: include (page 8 of 8)
Previous: [KB_include_p7.md](KB_include_p7.md)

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
- Imported by: `src/browser.c`, `src/disk_store.c`, `src/dom.c`, `src/hostblock.c`, `src/html_parse.c`, `src/media_decoder.c`, `src/page_view_internal.h`, `src/render_doc.c`, `src/renderer.c`, `src/tab_internal.h`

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
  - `vpk_for_frame` (function, line 23) `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video);`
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
  - `wc_input` (struct, line 57)
  - `js` (type_alias, line 38) `typedef struct wc_caps { /* leak-free (global): granted by user toggle or allow.conf presentation-trust. */ bool js;`
  - `js_mode` (type_alias, line 57) `typedef struct wc_input { jsp_mode js_mode;`
  - `wc_tick_quota` (function, line 90) `int wc_tick_quota(const wc_caps *c);`
  - `FREEDOM_WEBCAPS_H` (macro, line 2) `#define FREEDOM_WEBCAPS_H`
  - `WC_TICKS_UNTRUSTED` (macro, line 88) `#define WC_TICKS_UNTRUSTED`
  - `WC_TICKS_UNLIMITED` (macro, line 89) `#define WC_TICKS_UNLIMITED`
- Depends on: `include/js_policy.h`, `include/render_policy.h`
- Imported by: `gui/bui_window.h`, `src/freedom.c`, `src/webcaps.c`, `tests/test_webcaps.c`

## include/webfont.h
- Doc: wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.
- Layer: utility
- Language: h
- Symbols:
  - `wf_ref` (struct, line 31)
  - `wf_list` (struct, line 46)
  - `family` (type_alias, line 30) `typedef struct wf_ref { char family[WF_FAMILY_MAX];`
  - `wf_name_hash` (function, line 69) `static inline unsigned wf_name_hash(const char *s, size_t n)`
  - `here` (function, line 38) `* set with the decoded bytes owned here (freed by wf_list_free);`
  - `wf_scan` (function, line 52) `int wf_scan(const char *css, size_t len, wf_list *out);`
  - `wf_list_free` (function, line 53) `void wf_list_free(wf_list *l);`
  - `boundaries` (function, line 57) `* boundaries (scan_inline accumulation, loader collection). */ void wf_ref_move(wf_ref *dst, wf_ref *src);`
  - `wf_supported_format` (function, line 60) `int wf_supported_format(const char *fmt);`
  - `FREEDOM_WEBFONT_H` (macro, line 2) `#define FREEDOM_WEBFONT_H`
  - `WF_FAMILY_MAX` (macro, line 20) `#define WF_FAMILY_MAX`
  - `WF_URL_MAX` (macro, line 21) `#define WF_URL_MAX`
  - `WF_FORMAT_MAX` (macro, line 22) `#define WF_FORMAT_MAX`
  - `WF_MAX_REFS` (macro, line 23) `#define WF_MAX_REFS`
  - `WF_MAX_FACE_BYTES` (macro, line 24) `#define WF_MAX_FACE_BYTES`
  - `WF_MAX_TOTAL_BYTES` (macro, line 25) `#define WF_MAX_TOTAL_BYTES`
  - `WF_DATA_URL_MAX` (macro, line 29) `#define WF_DATA_URL_MAX`
- Imported by: `fuzz/fuzz_webfont.c`, `fuzz/fuzz_webfont_register.c`, `gui/bui_window.h`, `src/css_internal.h`, `src/freedom.c`, `src/text_shape.c`, `src/webfont.c`, `src/webfont_load.c`, `tests/test_css.c`, `tests/test_page_view.c`, `tests/test_text_shape.c`, `tests/test_webfont.c`, `tests/test_webfont_load.c`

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

