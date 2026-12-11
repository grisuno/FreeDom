# API (page 8 of 17)
Previous: [API_p7.md](API_p7.md)

## include/util.h
Imported by: `src/browser.c`, `src/disk_store.c`, `src/dom.c`, `src/hostblock.c`, `src/html_parse.c`, `src/media_decoder.c`, `src/page_view_internal.h`, `src/render_doc.c`, `src/renderer.c`, `src/tab_internal.h`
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
- `vpk_for_frame` (function) `include/video_pick.h:23` `const char *vpk_for_frame(const pv_view *frame_view, const char *top_video);` -- Video for a click on a live frame's box: the frame's own first video, else top_video (the top document's first...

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
- `wc_tick_quota` (function) `include/webcaps.h:90` `int wc_tick_quota(const wc_caps *c);` -- JS timer ticks a page load may run (the window's OP_TICK budget).

## include/webfont.h
Imported by: `fuzz/fuzz_webfont.c`, `fuzz/fuzz_webfont_register.c`, `gui/bui_window.h`, `src/css_internal.h`, `src/freedom.c`, `src/text_shape.c`, `src/webfont.c`, `src/webfont_load.c`, `tests/test_css.c`, `tests/test_page_view.c`, `tests/test_text_shape.c`, `tests/test_webfont.c`, `tests/test_webfont_load.c`
- `here` (function) `include/webfont.h:38` `* set with the decoded bytes owned here (freed by wf_list_free);`
- `wf_scan` (function) `include/webfont.h:52` `int wf_scan(const char *css, size_t len, wf_list *out);`
- `wf_list_free` (function) `include/webfont.h:53` `void wf_list_free(wf_list *l);`
- `boundaries` (function) `include/webfont.h:57` `* boundaries (scan_inline accumulation, loader collection). */ void wf_ref_move(wf_ref *dst, wf_ref *src);`
- `wf_supported_format` (function) `include/webfont.h:60` `int wf_supported_format(const char *fmt);`
- `wf_name_hash` (function) `include/webfont.h:69` `static inline unsigned wf_name_hash(const char *s, size_t n)` -- FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.

## include/webfont_load.h
Imported by: `gui/bui_window.h`, `src/freedom.c`, `src/page_load.c`, `src/webfont_load.c`, `tests/test_webfont_load.c`
- `free` (function) `include/webfont_load.h:31` `* free()), *out_status the HTTP status. Nonzero on refusal/error (fail-closed: * the face is skipped, never the...`
- `skipped` (function) `include/webfont_load.h:47` `* URLs are skipped (no base). Returns faces registered (>= 0) otherwise. */ int wf_load_document(wf_fetch_fn fetch...`
- `wf_prefetch_document` (function) `include/webfont_load.h:58` `int wf_prefetch_document(wf_fetch_fn fetch, void *fctx, const char *page_url, const wf_sheet *extern_sheets, size_t...` -- The same pass, only calling fetch for each face wf_load_document would register (nothing is * registered): the...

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
- `bh_pick` (function) `src/box_hit.c:8` `dom_node_id bh_pick(const bh_rect *r, size_t n, double px, double py)`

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
- `bx_place` (function) `src/box_style.c:271` `bx_hplace bx_place(double inset_l, double inset_r, double width_cap, int center,
                ...`
- `bx_width_cap` (function) `src/box_style.c:288` `double bx_width_cap(int w_px, int w_pct, double avail_w)`
- `take` (function) `src/box_style.c:295` `* caller has to take (Sizing 3 section 5.1), so to a resolver that only sums a * px and a percentage half they read...`
- `bx_width_cap2` (function) `src/box_style.c:313` `double bx_width_cap2(int w_px, int w_pct, int mw_px, int mw_pct, double avail_w)`
- `bx_replaced_box` (function) `src/box_style.c:321` `int bx_replaced_box(int w_px, int w_pct, int aspect_num, int aspect_den,
                    doub...`
- `bx_border_box_h` (function) `src/box_style.c:335` `double bx_border_box_h(double declared_h, int border_box,
                       double pad_t, do...`
- `bx_pct_block_size` (function) `src/box_style.c:346` `double bx_pct_block_size(int px_val, int pct_pm, double cb_h)`
- `bx_definite_content_h` (function) `src/box_style.c:352` `double bx_definite_content_h(double h, double min_h, double max_h,
                             i...`
- `bx_content_clipped` (function) `src/box_style.c:361` `int bx_content_clipped(int overflow_x, int overflow_y)`
- `rel_auto` (function) `src/box_style.c:367` `static int rel_auto(int px, int pct, double basis)`
- `bx_rel_shift` (function) `src/box_style.c:372` `double bx_rel_shift(int start_px, int start_pct, int end_px, int end_pct, double basis)`
- `bx_lp_px` (function) `src/box_style.c:378` `double bx_lp_px(int px_val, int pct_pm, double basis)`
- `bx_content_cap` (function) `src/box_style.c:389` `double bx_content_cap(double width_cap, int border_box,
                      double pad_l, doubl...`
- `bx_flex_min_clamp` (function) `src/box_style.c:400` `double bx_flex_min_clamp(double outer_basis, double min_w, int border_box,
                      ...`
- `bx_border_span` (function) `src/box_style.c:407` `double bx_border_span(double width_cap, int border_box,
                      double pad_l, doubl...`
- `bg_size_component` (function) `src/box_style.c:419` `static double bg_size_component(int px_val, int pct_pm, double area)` -- One background-size component in px, or -1 when it is `auto` (Backgrounds 3 section 3.9).
- `bx_background_layer` (function) `src/box_style.c:426` `int bx_background_layer(const bx_bg_layer *in, double *out_w, double *out_h,
                    ...`
- `bx_display_name` (function) `src/box_style.c:465` `const char *bx_display_name(bx_display d)`
- `bx_flex_max_clamp` (function) `src/box_style.c:478` `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box,
                     ...`
- `bx_place_ex` (function) `src/box_style.c:485` `bx_hplace bx_place_ex(double inset_l, double inset_r, double width_cap, int center,
             ...`
- `bx_line_height_px` (function) `src/box_style.c:495` `double bx_line_height_px(int line_scale, double font_px)`

## src/box_tree.c
Depends on: `include/box_style.h`, `include/box_tree.h`, `include/compositor.h`, `include/css.h`
- `layout_block` (function) `src/box_tree.c:40` `static bt_status layout_block(bt_node *node, bt_node *const *kids, size_t nk,
                   ...` -- Block container: stack non-none children vertically, collapsing each child's top * margin with the previous child's...
- `bt_nn` (function) `src/box_tree.c:61` `static double bt_nn(double v)` -- if (cavail < 0.0) cavail = 0.0; bt_status r = layout_node(c, cavail, depth + 1); if (r != BT_OK) return r; double...
- `height` (function) `src/box_tree.c:81` `* exactly that height (Flexbox 9.4 step 15).
 *
 * wrap_reverse (node->wrap_reverse): when node->...`
- `layout_flex` (function) `src/box_tree.c:101` `static bt_status layout_flex(bt_node *node, bt_node *const *kids, size_t nk,
                    ...`
- `layout_grid` (function) `src/box_tree.c:283` `static bt_status layout_grid(bt_node *node, bt_node *const *kids, size_t nk,
                    ...`
- `sized` (function) `src/box_tree.c:353` `* the tracks are sized (CSS Grid 1 11.5, items spanning several tracks come * last);`
- `layout_node` (function) `src/box_tree.c:423` `static bt_status layout_node(bt_node *node, double avail_w, unsigned depth)`
- `bt_layout` (function) `src/box_tree.c:468` `bt_status bt_layout(bt_node *root, double avail_w)`
- `tree_order` (function) `src/box_tree.c:510` `static void tree_order(const pv_box_def *boxes, size_t nbox, size_t *order)` -- The box tree's depth-first order: order[i] is the rank of box i, children in index order, roots (parent_id == -1)...
- `find_positioned_ancestor` (function) `src/box_tree.c:540` `static int find_positioned_ancestor(const pv_box_def *boxes, size_t nbox,
                       ...` -- Walk the parent_id chain from `start` to find the nearest ancestor with position != STATIC.
- `resolve_inset` (function) `src/box_tree.c:560` `static double resolve_inset(int v, int pct_pm, double basis)` -- Resolves an inset <length-percentage>: PV_LEN_UNSET or BT_LEN_AUTO with no percentage half → 0 (anchor at the...
- `inset_unset` (function) `src/box_tree.c:569` `static int inset_unset(int v, int pct_pm)` -- Stage 2b: an inset axis the author left undeclared (UNSET) or `auto`.
- `bt_containing_block` (function) `src/box_tree.c:573` `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i,
                        ...`
- `block` (function) `src/box_tree.c:584` `* true block (same flow neighbourhood), strictly better than zeros. NULL
     * placed keeps lega...`
- `bt_resolve_positioning` (function) `src/box_tree.c:603` `bt_status bt_resolve_positioning(const pv_box_def *boxes, size_t nbox,
                          ...`
- `box_has_transform` (function) `src/box_tree.c:632` `static int box_has_transform(const pv_box_def *b)` -- their own (layer, z, tree order) inside it.
- `sc_forms` (function) `src/box_tree.c:639` `static int sc_forms(const pv_box_def *b)`
- `sc_chain_compare` (function) `src/box_tree.c:649` `static int sc_chain_compare(const sc_chain *a, const sc_chain *b, const cx_item *by_ref)`
- `nest_in_contexts` (function) `src/box_tree.c:658` `static void nest_in_contexts(const pv_box_def *boxes, size_t nbox, const bt_positioned *tmp,
    ...`
- `bt_position_of` (function) `src/box_tree.c:728` `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i,
                   const doubl...` -- Where box i goes once it is out of (or offset in) the flow: its border-box origin.
- `bt_resolve_positioning_ex` (function) `src/box_tree.c:795` `bt_status bt_resolve_positioning_ex(const pv_box_def *boxes, size_t nbox,
                       ...`
- `oof_walk` (function) `src/box_tree.c:877` `static int oof_walk(const pv_box_def *boxes, size_t nbox, int bid, int nearest)` -- Shared walk for the Stage 2d classifiers: nearest==1 stops at the first * ABSOLUTE/FIXED box, nearest==0 remembers...
- `bt_oof_anchor` (function) `src/box_tree.c:894` `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid)`
- `bt_oof_root` (function) `src/box_tree.c:898` `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid)`
- `box_captures_fixed` (function) `src/box_tree.c:904` `static int box_captures_fixed(const pv_box_def *b)` -- A transform, a translate percentage or any filter makes a box the containing block of * its fixed descendants.
- `bt_fixed_pinned` (function) `src/box_tree.c:912` `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid)`
- `bt_box_hidden` (function) `src/box_tree.c:929` `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid)`
- `bt_in_subtree` (function) `src/box_tree.c:942` `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid)`
- `bt_oof_avail` (function) `src/box_tree.c:953` `double bt_oof_avail(int a, int a_pct, int b, int b_pct, double cb, int *both)`
- `bt_defer_roots` (function) `src/box_tree.c:961` `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox,
                      const bt_positi...`

## src/browser.c
Depends on: `include/about_page.h`, `include/browser.h`, `include/util.h`
- `free_page` (function) `src/browser.c:17` `static void free_page(browser_state *bs)`
- `clear_status` (function) `src/browser.c:27` `static void clear_status(browser_state *bs)` -- #include <stdlib.h> #include <math.h> #include <string.h> static void free_page(browser_state *bs) { if (bs == NULL)...
- `free_history` (function) `src/browser.c:32` `static void free_history(browser_state *bs)`
- `free_stash` (function) `src/browser.c:48` `static void free_stash(browser_state *bs)`
- `free_pending` (function) `src/browser.c:60` `static void free_pending(browser_state *bs)` -- enum { PENDING_NONE = 0, PENDING_NEW = 1, PENDING_MOVE = 2 }; static void free_stash(browser_state *bs) { for...
- `begin_pending` (function) `src/browser.c:73` `static void begin_pending(browser_state *bs, int kind)` -- Opens a pending navigation of kind: the committed position and page are saved * (the page moves, it is not copied)...
- `free_exceptions` (function) `src/browser.c:84` `static void free_exceptions(browser_state *bs)`
- `is_https_url` (function) `src/browser.c:93` `static int is_https_url(const char *s)`
- `is_local_path` (function) `src/browser.c:97` `static int is_local_path(const char *s)`
- `url_is_allowed` (function) `src/browser.c:102` `static int url_is_allowed(const char *url)`
- `xstrdup` (function) `src/browser.c:116` `static char *xstrdup(const char *s)`
- `cp1252_to_ucs` (function) `src/browser.c:130` `static unsigned int cp1252_to_ucs(unsigned char c)` -- Unicode scalar for a Windows-1252 byte (only meaningful for c >= 0x80).
- `utf8_encode` (function) `src/browser.c:144` `static size_t utf8_encode(unsigned int cp, char *out)` -- Encodes a BMP scalar (<= 0xFFFF) as UTF-8 into out (up to 3 bytes); returns the * byte count written.
- `browser_init` (function) `src/browser.c:198` `browser_status browser_init(browser_state *bs)`
- `browser_free` (function) `src/browser.c:209` `void browser_free(browser_state *bs)`
- `browser_set_url_bar` (function) `src/browser.c:221` `browser_status browser_set_url_bar(browser_state *bs, const char *url)`
- `browser_commit_url_bar` (function) `src/browser.c:233` `browser_status browser_commit_url_bar(browser_state *bs)`
- `browser_navigate` (function) `src/browser.c:289` `browser_status browser_navigate(browser_state *bs, const char *url)`
- `browser_push_state` (function) `src/browser.c:321` `browser_status browser_push_state(browser_state *bs, const char *url)`
- `browser_replace_state` (function) `src/browser.c:329` `browser_status browser_replace_state(browser_state *bs, const char *url)`
- `browser_set_entry_scroll` (function) `src/browser.c:342` `void browser_set_entry_scroll(browser_state *bs, double scroll)`
- `browser_entry_scroll` (function) `src/browser.c:347` `double browser_entry_scroll(const browser_state *bs)`
- `browser_entry_doc` (function) `src/browser.c:352` `int browser_entry_doc(const browser_state *bs, size_t pos)`
- `browser_doc_index` (function) `src/browser.c:357` `int browser_doc_index(const browser_state *bs)`
- `browser_back` (function) `src/browser.c:365` `browser_status browser_back(browser_state *bs)`
- `browser_forward` (function) `src/browser.c:378` `browser_status browser_forward(browser_state *bs)`
- `browser_can_back` (function) `src/browser.c:391` `int browser_can_back(const browser_state *bs)`
- `browser_can_forward` (function) `src/browser.c:395` `int browser_can_forward(const browser_state *bs)`
- `browser_current_url` (function) `src/browser.c:399` `const char *browser_current_url(const browser_state *bs)`
- `browser_url_bar_selection` (function) `src/browser.c:404` `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len)`
- `browser_url_bar_delete_selection` (function) `src/browser.c:415` `int browser_url_bar_delete_selection(browser_state *bs)`
- `browser_url_bar_insert` (function) `src/browser.c:425` `browser_status browser_url_bar_insert(browser_state *bs, char c)`
- `browser_url_bar_backspace` (function) `src/browser.c:440` `browser_status browser_url_bar_backspace(browser_state *bs)`
- `browser_url_bar_delete` (function) `src/browser.c:454` `browser_status browser_url_bar_delete(browser_state *bs)`
- `browser_url_bar_move_cursor` (function) `src/browser.c:465` `browser_status browser_url_bar_move_cursor(browser_state *bs, long delta)`
- `browser_url_bar_extend_cursor` (function) `src/browser.c:475` `browser_status browser_url_bar_extend_cursor(browser_state *bs, long delta)`
- `browser_url_bar_set_cursor` (function) `src/browser.c:484` `browser_status browser_url_bar_set_cursor(browser_state *bs, size_t pos, int extend)`
- `browser_url_bar_select_all` (function) `src/browser.c:492` `browser_status browser_url_bar_select_all(browser_state *bs)`
- `browser_url_bar_clear` (function) `src/browser.c:499` `browser_status browser_url_bar_clear(browser_state *bs)`
- `browser_set_page` (function) `src/browser.c:508` `browser_status browser_set_page(browser_state *bs, const char *title,
                           ...`
- `browser_set_status` (function) `src/browser.c:530` `browser_status browser_set_status(browser_state *bs, const char *msg, uint64_t now_ms)`
- `browser_status_text` (function) `src/browser.c:544` `const char *browser_status_text(const browser_state *bs, uint64_t now_ms)`
- `host_equal` (function) `src/browser.c:552` `static int host_equal(const char *a, const char *b)`
- `browser_is_exception` (function) `src/browser.c:563` `int browser_is_exception(const browser_state *bs, const char *host)`
- `browser_add_exception` (function) `src/browser.c:571` `browser_status browser_add_exception(browser_state *bs, const char *host)`
- `browser_closed_push` (function) `src/browser.c:589` `browser_status browser_closed_push(browser_closed *c, const char *url)`
- `browser_closed_pop` (function) `src/browser.c:604` `int browser_closed_pop(browser_closed *c, char *out, size_t cap)`
- `browser_commit_pending` (function) `src/browser.c:616` `void browser_commit_pending(browser_state *bs)`
- `browser_abort_pending` (function) `src/browser.c:621` `int browser_abort_pending(browser_state *bs)`
- `browser_has_pending` (function) `src/browser.c:651` `int browser_has_pending(const browser_state *bs)`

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

## src/canvas2d.c
Depends on: `include/canvas2d.h`, `include/css_color.h`, `include/css_values.h`
- `fin` (function) `src/canvas2d.c:72` `static int fin(double v)`
- `clampc` (function) `src/canvas2d.c:73` `static double clampc(double v)`
- `cur` (function) `src/canvas2d.c:76` `static c2d_state *cur(c2d_canvas *c)`
- `ccur` (function) `src/canvas2d.c:77` `static const c2d_state *ccur(const c2d_canvas *c)`
- `style_drop` (function) `src/canvas2d.c:79` `static void style_drop(c2d_style *s)`
- `style_ref` (function) `src/canvas2d.c:84` `static void style_ref(c2d_style *s)`
- `state_init` (function) `src/canvas2d.c:88` `static void state_init(c2d_state *s)`
- `singular` (function) `src/canvas2d.c:100` `static int singular(const cairo_matrix_t *m)` -- Degenerate (draws nothing): not invertible, or scaling past C2D_MAX_SCALE, where one CSS * pixel becomes geometry no...
- `sync_matrix` (function) `src/canvas2d.c:108` `static void sync_matrix(c2d_canvas *c)` -- Degenerate (draws nothing): not invertible, or scaling past C2D_MAX_SCALE, where one CSS * pixel becomes geometry no...
- `destroy_cr` (function) `src/canvas2d.c:114` `static void destroy_cr(c2d_canvas *c)`
- `heal` (function) `src/canvas2d.c:123` `static void heal(c2d_canvas *c)` -- A Cairo error (overflowing coordinates) is permanent for a cairo_t: start a new one on the * same pixels with the...
- `reset_state` (function) `src/canvas2d.c:131` `static void reset_state(c2d_canvas *c)`
- `alloc_surface` (function) `src/canvas2d.c:138` `static c2d_status alloc_surface(c2d_canvas *c, uint32_t w, uint32_t h)`
- `c2d_new` (function) `src/canvas2d.c:155` `c2d_status c2d_new(uint32_t w, uint32_t h, c2d_canvas **out)`
- `c2d_free` (function) `src/canvas2d.c:169` `void c2d_free(c2d_canvas *c)`
- `c2d_resize` (function) `src/canvas2d.c:177` `c2d_status c2d_resize(c2d_canvas *c, uint32_t w, uint32_t h)`
- `c2d_width` (function) `src/canvas2d.c:187` `uint32_t c2d_width(const c2d_canvas *c)`
- `c2d_height` (function) `src/canvas2d.c:188` `uint32_t c2d_height(const c2d_canvas *c)`
- `c2d_save` (function) `src/canvas2d.c:192` `void c2d_save(c2d_canvas *c)`
- `c2d_restore` (function) `src/canvas2d.c:202` `void c2d_restore(c2d_canvas *c)`
- `c2d_set_transform` (function) `src/canvas2d.c:212` `void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f)`
- `c2d_transform` (function) `src/canvas2d.c:218` `void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f)`
- `c2d_get_transform` (function) `src/canvas2d.c:229` `void c2d_get_transform(const c2d_canvas *c, double m[6])`
- `c2d_set_global_alpha` (function) `src/canvas2d.c:236` `void c2d_set_global_alpha(c2d_canvas *c, double a)`
- `c2d_global_alpha` (function) `src/canvas2d.c:240` `double c2d_global_alpha(const c2d_canvas *c)`
- `c2d_set_composite` (function) `src/canvas2d.c:242` `c2d_status c2d_set_composite(c2d_canvas *c, const char *op)`
- `c2d_composite` (function) `src/canvas2d.c:248` `const char *c2d_composite(const c2d_canvas *c)`
- `c2d_set_line_width` (function) `src/canvas2d.c:250` `void c2d_set_line_width(c2d_canvas *c, double w)`
- `c2d_set_line_cap` (function) `src/canvas2d.c:254` `void c2d_set_line_cap(c2d_canvas *c, c2d_cap cap)`
- `c2d_set_line_join` (function) `src/canvas2d.c:257` `void c2d_set_line_join(c2d_canvas *c, c2d_join join)`
- `c2d_set_miter_limit` (function) `src/canvas2d.c:260` `void c2d_set_miter_limit(c2d_canvas *c, double m)`
- `c2d_set_dash` (function) `src/canvas2d.c:265` `c2d_status c2d_set_dash(c2d_canvas *c, const double *seg, size_t n, double offset)`
- `c2d_set_smoothing` (function) `src/canvas2d.c:278` `void c2d_set_smoothing(c2d_canvas *c, int on)`
- `c2d_set_color` (function) `src/canvas2d.c:280` `void c2d_set_color(c2d_canvas *c, int which, const double rgba[4])`
- `c2d_set_gradient` (function) `src/canvas2d.c:289` `c2d_status c2d_set_gradient(c2d_canvas *c, int which, int kind, const double geo[6],
            ...`
- `c2d_set_none` (function) `src/canvas2d.c:314` `void c2d_set_none(c2d_canvas *c, int which)`
- `path_ok` (function) `src/canvas2d.c:322` `static int path_ok(c2d_canvas *c)`
- `c2d_begin_path` (function) `src/canvas2d.c:324` `void c2d_begin_path(c2d_canvas *c)`
- `c2d_move_to` (function) `src/canvas2d.c:326` `void c2d_move_to(c2d_canvas *c, double x, double y)`
- `ensure_sub` (function) `src/canvas2d.c:333` `static void ensure_sub(c2d_canvas *c, double x, double y)` -- /* --- path --- static int path_ok(c2d_canvas *c) { return c != NULL && c->cr != NULL && !singular(&cur(c)->m); }...
- `c2d_line_to` (function) `src/canvas2d.c:337` `void c2d_line_to(c2d_canvas *c, double x, double y)`
- `c2d_close_path` (function) `src/canvas2d.c:345` `void c2d_close_path(c2d_canvas *c)`
- `c2d_quad_to` (function) `src/canvas2d.c:350` `void c2d_quad_to(c2d_canvas *c, double cx, double cy, double x, double y)`
- `c2d_bezier_to` (function) `src/canvas2d.c:361` `void c2d_bezier_to(c2d_canvas *c, double c1x, double c1y, double c2x, double c2y, double x, doubl...`
- `norm_sweep` (function) `src/canvas2d.c:370` `static void norm_sweep(double *a0, double *a1, int ccw)` -- Sweep normalisation of HTML 4.12.5.1.10: a sweep of at least a full turn is exactly one turn * (and bounds Cairo's...
- `c2d_arc` (function) `src/canvas2d.c:381` `c2d_status c2d_arc(c2d_canvas *c, double x, double y, double r, double a0, double a1, int ccw)`
- `c2d_arc_to` (function) `src/canvas2d.c:393` `c2d_status c2d_arc_to(c2d_canvas *c, double x1, double y1, double x2, double y2, double r)`
- `c2d_ellipse` (function) `src/canvas2d.c:426` `c2d_status c2d_ellipse(c2d_canvas *c, double x, double y, double rx, double ry, double rot,
     ...`
- `c2d_rect` (function) `src/canvas2d.c:445` `void c2d_rect(c2d_canvas *c, double x, double y, double w, double h)`
- `path_length` (function) `src/canvas2d.c:454` `static double path_length(cairo_t *cr, double cap)` -- cairo_set_matrix(c->cr, &saved); heal(c); return C2D_OK; } void c2d_rect(c2d_canvas *c, double x, double y, double...
- `apply_line` (function) `src/canvas2d.c:475` `static void apply_line(c2d_canvas *c)`
- `set_source` (function) `src/canvas2d.c:498` `static double set_source(c2d_canvas *c, int which)` -- Sets the source for style `which`; returns the extra alpha the caller must still apply * (1 when folded into a solid...
- `paint_path` (function) `src/canvas2d.c:511` `static void paint_path(c2d_canvas *c, int which, int evenodd)` -- (1 when folded into a solid color), or a negative value when nothing would paint. static double...
- `c2d_fill` (function) `src/canvas2d.c:540` `void c2d_fill(c2d_canvas *c, int evenodd)`
- `c2d_stroke` (function) `src/canvas2d.c:545` `void c2d_stroke(c2d_canvas *c)`
- `c2d_clip` (function) `src/canvas2d.c:550` `void c2d_clip(c2d_canvas *c, int evenodd)`
- `minutes` (function) `src/canvas2d.c:559` `* of clips of huge curves ran the tessellator for minutes (fuzz-c2d). Past the bound the clip * becomes empty (fail...`
- `c2d_is_point_in_path` (function) `src/canvas2d.c:583` `int c2d_is_point_in_path(c2d_canvas *c, double x, double y, int evenodd)`
- `c2d_path_stash` (function) `src/canvas2d.c:594` `void c2d_path_stash(c2d_canvas *c)`
- `c2d_path_unstash` (function) `src/canvas2d.c:601` `void c2d_path_unstash(c2d_canvas *c)`
- `rect_op` (function) `src/canvas2d.c:613` `static void rect_op(c2d_canvas *c, double x, double y, double w, double h, int mode)` -- } void c2d_path_unstash(c2d_canvas *c) { if (c == NULL || c->cr == NULL) return; cairo_new_path(c->cr); if (c->stash...
- `c2d_fill_rect` (function) `src/canvas2d.c:636` `void c2d_fill_rect(c2d_canvas *c, double x, double y, double w, double h)`
- `c2d_stroke_rect` (function) `src/canvas2d.c:637` `void c2d_stroke_rect(c2d_canvas *c, double x, double y, double w, double h)`
- `c2d_clear_rect` (function) `src/canvas2d.c:638` `void c2d_clear_rect(c2d_canvas *c, double x, double y, double w, double h)`
- `c2d_draw_image` (function) `src/canvas2d.c:642` `c2d_status c2d_draw_image(c2d_canvas *c, const uint8_t *argb, uint32_t w, uint32_t h,
           ...`
- `c2d_get_image_data` (function) `src/canvas2d.c:735` `c2d_status c2d_get_image_data(const c2d_canvas *c, int32_t x, int32_t y, uint32_t w, uint32_t h,
...`
- `c2d_put_image_data` (function) `src/canvas2d.c:765` `c2d_status c2d_put_image_data(c2d_canvas *c, const uint8_t *rgba, uint32_t w, uint32_t h,
       ...`
- `c2d_pixels` (function) `src/canvas2d.c:802` `const uint8_t *c2d_pixels(c2d_canvas *c, uint32_t *w, uint32_t *h, uint32_t *stride)`
- `c2d_take_dirty` (function) `src/canvas2d.c:814` `int c2d_take_dirty(c2d_canvas *c)`
- `token_alpha` (function) `src/canvas2d.c:825` `static double token_alpha(const char *s)` -- Alpha of a color token, exactly: the 4th component of a function (comma or slash form) or * the hex digits; 1 when...
- `c2d_parse_color` (function) `src/canvas2d.c:863` `int c2d_parse_color(const char *s, double rgba[4])`
- `c2d_serialize_color` (function) `src/canvas2d.c:885` `size_t c2d_serialize_color(const double rgba[4], char *out, size_t cap)`

## src/chrome_layout.c
Depends on: `include/chrome_layout.h`
- `rect` (function) `src/chrome_layout.c:17` `static chl_rect rect(double x, double y, double w, double h)`
- `chl_rect_has` (function) `src/chrome_layout.c:26` `int chl_rect_has(chl_rect r, double x, double y)`
- `chl_compute` (function) `src/chrome_layout.c:30` `chl_status chl_compute(double width, int csd, int tab_count, int active, chl_layout *out)`
- `chl_tab_rect` (function) `src/chrome_layout.c:115` `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r)`
- `chl_tab_close_rect` (function) `src/chrome_layout.c:125` `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r)`
- `chl_hit` (function) `src/chrome_layout.c:135` `chl_part chl_hit(const chl_layout *l, double x, double y, int *tab)`
- `chl_tab_drop_index` (function) `src/chrome_layout.c:169` `int chl_tab_drop_index(const chl_layout *l, double x)`
- `chl_move_index` (function) `src/chrome_layout.c:179` `int chl_move_index(int i, int from, int to)`
- `chl_tab_for_digit` (function) `src/chrome_layout.c:186` `int chl_tab_for_digit(int digit, int tab_count)`
- `lower` (function) `src/chrome_layout.c:194` `static int lower(int c)`
- `has_prefix_ci` (function) `src/chrome_layout.c:197` `static int has_prefix_ci(const char *s, const char *prefix)` -- return i; } int chl_tab_for_digit(int digit, int tab_count) { if (tab_count < 1 || digit < 1 || digit > 9) return...
- `host_ends_with` (function) `src/chrome_layout.c:204` `static int host_ends_with(const char *h, size_t n, const char *suffix)` -- } /* --- identity badge --- static int lower(int c) { return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c; } /* 1 if...
- `url_host` (function) `src/chrome_layout.c:214` `static size_t url_host(const char *rest, const char **out)` -- Host of an authority-bearing URL after "scheme://": userinfo, port and one trailing * dot removed.
- `chl_identity_of` (function) `src/chrome_layout.c:232` `chl_identity chl_identity_of(const char *url, int transport_known, int downgrade,
               ...`
- `chl_identity_label` (function) `src/chrome_layout.c:256` `const char *chl_identity_label(chl_identity id)`
- `chl_findbar_compute` (function) `src/chrome_layout.c:273` `chl_status chl_findbar_compute(double width, double height, chl_findbar *out)` -- Find bar: the field at the left, prev/next right after it, the match count, and the * close button at the right edge.
- `chl_findbar_hit` (function) `src/chrome_layout.c:309` `chl_find_part chl_findbar_hit(const chl_findbar *f, double x, double y)`
- `chl_tab_fallback_title` (function) `src/chrome_layout.c:321` `void chl_tab_fallback_title(const char *url, char *out, size_t cap)`

## src/compositor.c
Depends on: `include/compositor.h`, `include/css.h`
- `cx_forms_stacking_context` (function) `src/compositor.c:19` `int cx_forms_stacking_context(const cx_style *s)`
- `cx_box_layer` (function) `src/compositor.c:37` `cx_layer cx_box_layer(const cx_style *s)`
- `eff_z` (function) `src/compositor.c:53` `static int eff_z(const cx_item *it)` -- Not a stacking context: a positioned box with z:auto still paints in the * positioned/zero layer (CSS 2.1 App E...
- `cx_item_compare` (function) `src/compositor.c:57` `int cx_item_compare(const cx_item *a, const cx_item *b)`
- `insertion` (function) `src/compositor.c:72` `* falls back to insertion (correct, only slower). */
#define CX_RUN 16u
#define CX_BUF 1024u

sta...`
- `cx_sort` (function) `src/compositor.c:88` `void cx_sort(cx_item *items, size_t n)`
- `cx_ink_reach` (function) `src/compositor.c:106` `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset)`
- `cx_span_visible` (function) `src/compositor.c:123` `int cx_span_visible(double top, double h, double reach, double view_top, double view_h)`


Next: [API_p9.md](API_p9.md)
